/*
 * slave_update.c - host side of the host <-> slave link (USART3, DMA).
 *
 * Reconstructed from:
 *   SlaveUpdate_Process   0x08011EFA  (called every 2 ms from User_Task)
 *   SlaveLink_HandleReply 0x08011CEE
 *   SlaveLink_Timeout     0x08011ED2
 *   SlaveUpdate_Evaluate  0x08011BBE
 *   SlaveInfo_Store       0x08011A06
 *   SlaveLink_SendFrame   0x08011B86
 *   SlaveUpdate_Wait      0x08011B78
 *   Checksum32            0x08012194
 *   NVIC_SystemReset      0x080118C2
 *
 * The host discovers up to 3 slave boards (link addresses 3, 4, 5), compares
 * each slave's software version with the NXSLAVE image embedded in host flash
 * at 0x08036800, and reflashes all slaves when they differ. The flashing
 * commands are the same ones ISD Go uses towards the host bootloader
 * (SmartLink.cs): 0xF0 enter boot, 0xF2 erase, 0xF4 write 128 B, 0xF6 verify,
 * 0xFC reboot. While idle it polls each slave with 0xD4 for channel status.
 */
#include <stdint.h>
#include <string.h>
#include "../../common/fw_info.h"
#include "../../common/link_protocol.h"

#define MAX_SLAVES          3
#define SLAVE_IMG_SRC       0x08036800u   /* host flash copy of NXSLAVE           */
#define SLAVE_IMG_SRC_END   0x08043801u   /* loop bound: 0xD000 bytes are sent    */
#define WRITE_CHUNK         0x80u

/* Commands (reply = command + 1) */
enum {
    SCMD_HANDSHAKE  = 0x08,  /* sent to addr 2; reply is 0x08 itself             */
    SCMD_RESET_ADDR = 0xD0,  /* broadcast: forget assigned addresses             */
    SCMD_QUERY      = 0xD2,  /* data[1] = address to assign; reply 0xD3 + info   */
    SCMD_POLL       = 0xD4,  /* power budget/status out, 0xD5 channel data back  */
    SCMD_ENTER_BOOT = 0xF0,  /* broadcast, no argument (PC->host uses 0xF0 0xAC)  */
    SCMD_ERASE      = 0xF2,
    SCMD_WRITE      = 0xF4,
    SCMD_CHECKSUM   = 0xF6,
    SCMD_REBOOT     = 0xFC,  /* data[1] = 0xCA                                    */
};

/* Process states (field +0x13) */
enum {
    ST_INIT = 0, ST_DISCOVER = 1, ST_QUERY = 2, ST_POLL = 3, ST_WAIT = 4,
    ST_WAIT_REPLY = 5, ST_ENTER_BOOT = 7, ST_ERASE = 8, ST_WRITE = 9,
    ST_VERIFY = 10, ST_REBOOT = 11, ST_HANDSHAKE = 12,
};

/* Update phase (field +0x0C). The GUI shows the "updating" screen while it
 * is non-zero (0x20000CFC is read by GUI_Task). Odd values are failures. */
enum {
    PH_NONE = 0, PH_BOOT = 1, PH_ERASE = 2, PH_ERASE_FAIL = 3, PH_WRITE = 4,
    PH_WRITE_FAIL = 5, PH_VERIFY = 6, PH_VERIFY_FAIL = 7, PH_REBOOT = 8,
};

typedef struct {                 /* RAM at 0x20000CF0 */
    uint32_t power;              /* +0x00 from Charger_GetStatus */
    uint32_t word1;              /* +0x04 */
    uint8_t  mode;               /* +0x08 */
    uint8_t  sub;                /* +0x09 */
    uint8_t  _pad0[2];
    uint8_t  phase;              /* +0x0C */
    uint8_t  slaveCount;         /* +0x0D */
    uint8_t  slaveIdx;           /* +0x0E */
    uint8_t  retries;            /* +0x0F */
    uint8_t  handshakeOk;        /* +0x10 */
    uint8_t  singleBoard;        /* +0x11 */
    uint8_t  chargeSummary;      /* +0x12 */
    uint8_t  state;              /* +0x13 */
    uint8_t  nextState;          /* +0x14 */
    uint8_t  expectCmd;          /* +0x15 */
    uint8_t  pollRound;          /* +0x16 */
    uint8_t  _pad1;
    const uint8_t *src;          /* +0x18 */
    uint32_t dstAddr;            /* +0x1C */
    int32_t  timerMs;            /* +0x20 */
    uint8_t  txEncoded[0x110];   /* +0x24 */
} SlaveUpd_t;

typedef struct {                 /* 0x1D bytes per slave, 0x2000xxxx table */
    uint8_t  inApp;              /* 0 = slave is in its bootloader */
    uint8_t  id[0x10];
    uint8_t  swVersion[4];       /* +0x11..+0x14 */
    uint8_t  rest[8];
} SlaveInfo_t;

extern SlaveUpd_t   g_su;
extern SlaveInfo_t  g_slaveInfo[MAX_SLAVES];
extern link_frame_t g_slaveRx;             /* 0x2000A970 */
extern link_tx_t    g_slaveTx;             /* 0x2000xxxx: {src,dst,len,data} */
extern const TFlashInfoTable *g_slaveImageInfo;  /* -> 0x0803DFE4 */

extern void Charger_GetStatus(SlaveUpd_t *s);          /* 0x08012AA4 */
extern uint8_t Board_IsSingle(void);                   /* 0x08012560 */
extern void SlaveLink_DmaSend(const uint8_t *buf, unsigned len); /* 0x0801B1D8 */
extern int  SlaveLink_RxReady(void);                   /* 0x0801B1FC */
extern void Channels_StoreStatus(const uint8_t *data); /* 0x08011936 */
extern void Settings_Save(void);                       /* 0x0801B48A */
extern void Charger_SetInputPowerLimit(uint8_t boards); /* 0x08012AEC */
extern void ChainOut_Enable(void);                     /* 0x08019944: PB6 high */
extern void NVIC_SystemReset(void);                    /* 0x080118C2 */
extern uint8_t g_savedSlaveCount;                      /* settings +4 */

uint32_t Checksum32(const uint32_t *p, uint32_t bytes)
{
    uint32_t sum = 0;
    for (uint32_t n = bytes >> 2; n; n--)
        sum += *p++;
    return sum;
}

static void SlaveUpdate_Wait(int32_t ms, uint8_t next)
{
    g_su.timerMs   = ms;
    g_su.nextState = next;
    g_su.state     = ST_WAIT;
}

static void SlaveLink_SendFrame(link_tx_t *tx, uint8_t dst, int32_t timeoutMs)
{
    tx->src = LINK_ADDR_HOST;
    tx->dst = dst;
    int n = Link_EncodeFrame(tx, g_su.txEncoded);
    SlaveLink_DmaSend(g_su.txEncoded, (unsigned)n);
    g_su.timerMs   = timeoutMs;
    g_su.state     = ST_WAIT_REPLY;
    g_su.expectCmd = (uint8_t)(tx->data[0] + 1);
}

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}

/* 0x08011BBE - decide between normal polling and a slave update */
static void SlaveUpdate_Evaluate(void)
{
    g_su.singleBoard = 0;
    if (Board_IsSingle() == 0) {
        if (g_su.slaveCount < 2) g_su.singleBoard = 1;
    } else if (g_su.slaveCount > 1) {
        g_su.singleBoard = 1;
        g_su.slaveCount  = 1;
    }

    /* A changed slave count must be seen 11 times before it is saved. */
    if (g_savedSlaveCount == 0) {
        g_savedSlaveCount = g_su.slaveCount;
        Settings_Save();
    } else if (g_savedSlaveCount != g_su.slaveCount) {
        if (++g_su.retries < 11) { SlaveUpdate_Wait(500, ST_DISCOVER); return; }
        g_su.retries = 0;
        g_savedSlaveCount = g_su.slaveCount;
        Settings_Save();
    }

    if (g_su.phase == PH_NONE) {
        /* Normal run: any slave in its bootloader, or with a SW version that
         * differs from the embedded image, triggers an update. */
        for (unsigned i = 0; i < g_su.slaveCount; i++) {
            const SlaveInfo_t *si = &g_slaveInfo[i];
            if (!si->inApp ||
                (g_slaveImageInfo->AppDataCheck == FW_INFO_MAGIC &&
                 memcmp(si->swVersion, &g_slaveImageInfo->SwMajorVersion, 4) != 0)) {
                SlaveUpdate_Wait(100, ST_ENTER_BOOT);
                return;
            }
        }
        g_su.slaveIdx  = 0;
        g_su.pollRound = 0;
        if (Board_IsSingle() == 0)
            Charger_SetInputPowerLimit(g_su.slaveCount);
        SlaveUpdate_Wait(100, ST_POLL);
    } else {
        /* Update run: wait until every slave reports bootloader mode. */
        for (unsigned i = 0; i < g_su.slaveCount; i++) {
            if (g_slaveInfo[i].inApp) { SlaveUpdate_Wait(500, ST_ENTER_BOOT); return; }
        }
        g_su.slaveIdx = 0;
        g_su.phase    = PH_ERASE;
        SlaveUpdate_Wait(100, ST_ERASE);
    }
}

/* 0x08011CEE - returns 1 when a matching reply was consumed */
static int SlaveLink_HandleReply(void)
{
    if (!SlaveLink_RxReady())
        return 0;
    const uint8_t *d = g_slaveRx.data;          /* d[0] = reply command */
    if (d[0] != g_su.expectCmd)
        return 0;

    switch (d[0]) {
    case SCMD_POLL + 1:                          /* 0xD5 */
        Channels_StoreStatus(&d[1]);
        /* (charge summary over all channels is derived here when mode == 5) */
        if (++g_su.slaveIdx >= g_su.slaveCount) {
            g_su.slaveIdx = 0;
            if (++g_su.pollRound > 7) g_su.pollRound = 0;
        }
        SlaveUpdate_Wait((3 - g_su.slaveCount) * 20, ST_POLL);
        break;

    case SCMD_QUERY + 1:                         /* 0xD3 */
        /* SlaveInfo_Store (0x08011A06) copies 0x1D bytes one by one; it writes
         * index 9 twice, so byte d[10] lands at 9 and every later byte is
         * shifted down by one (the last source byte is d[0x1D]). */
        {
            uint8_t *dst = (uint8_t *)&g_slaveInfo[g_su.slaveCount];
            for (unsigned i = 0; i < 9; i++) dst[i] = d[1 + i];
            for (unsigned i = 9; i < 0x1D; i++) dst[i] = d[2 + i];
        }
        if (++g_su.slaveCount < MAX_SLAVES) SlaveUpdate_Wait(100, ST_QUERY);
        else                                 SlaveUpdate_Evaluate();
        break;

    case SCMD_ERASE + 1:                         /* 0xF3 */
        if (d[2] == 0) {
            if (++g_su.slaveIdx < g_su.slaveCount) SlaveUpdate_Wait(200, ST_ERASE);
            else {
                g_su.slaveIdx = 0;
                g_su.phase    = PH_WRITE;
                g_su.src      = (const uint8_t *)SLAVE_IMG_SRC;
                g_su.dstAddr  = SLAVE_APP_BASE;
                SlaveUpdate_Wait(200, ST_WRITE);
            }
        } else { g_su.phase = PH_ERASE_FAIL; SlaveUpdate_Wait(1000, ST_DISCOVER); }
        break;

    case SCMD_WRITE + 1:                         /* 0xF5 */
        if (d[6] == 0) {
            g_su.state = ST_WRITE;
            if (++g_su.slaveIdx >= g_su.slaveCount) {
                g_su.slaveIdx = 0;
                g_su.src     += WRITE_CHUNK;
                g_su.dstAddr += WRITE_CHUNK;
                if ((uintptr_t)g_su.src >= SLAVE_IMG_SRC_END) {
                    g_su.phase = PH_VERIFY;
                    SlaveUpdate_Wait(200, ST_VERIFY);
                }
            }
        } else { g_su.phase = PH_WRITE_FAIL; SlaveUpdate_Wait(1000, ST_DISCOVER); }
        break;

    case SCMD_CHECKSUM + 1:                      /* 0xF7 */
        if (d[2] == 0) {
            g_su.state = ST_VERIFY;
            if (++g_su.slaveIdx >= g_su.slaveCount) {
                g_su.slaveIdx = 0;
                g_su.phase    = PH_REBOOT;
                SlaveUpdate_Wait(200, ST_REBOOT);
            }
        } else { g_su.phase = PH_VERIFY_FAIL; SlaveUpdate_Wait(1000, ST_DISCOVER); }
        break;

    case SCMD_REBOOT + 1:                        /* 0xFD */
        g_su.state = ST_REBOOT;
        if (++g_su.slaveIdx >= g_su.slaveCount) {
            NVIC_SystemReset();                  /* host restarts after update */
        }
        break;

    case SCMD_HANDSHAKE:                         /* 0x08 */
        g_su.handshakeOk = 1;
        ChainOut_Enable();
        SlaveUpdate_Wait(200, ST_DISCOVER);
        break;
    }
    return 1;
}

/* 0x08011ED2 */
static void SlaveLink_Timeout(void)
{
    if (g_su.expectCmd == SCMD_QUERY + 1) {
        if (g_su.slaveCount == 0) g_su.state = ST_DISCOVER;   /* nobody answered */
        else                      SlaveUpdate_Evaluate();      /* fewer than 3 boards */
    } else if (g_su.expectCmd == SCMD_HANDSHAKE) {
        SlaveUpdate_Wait(100, ST_HANDSHAKE);
    } else {
        SlaveUpdate_Wait(500, ST_DISCOVER);
    }
}

/* 0x08011EFA */
void SlaveUpdate_Process(int elapsedMs)
{
    extern volatile uint8_t g_slaveRestartReq;   /* 0x2000xxxx */
    extern volatile uint8_t g_slaveBusyFlag;
    link_tx_t *tx = &g_slaveTx;
    uint8_t dst = (uint8_t)LINK_ADDR_SLAVE(g_su.slaveIdx);

    if (g_slaveRestartReq) { g_slaveRestartReq = 0; g_su.state = ST_ENTER_BOOT; }

    switch (g_su.state) {
    case ST_INIT:
        g_su.phase = g_slaveBusyFlag ? PH_BOOT : PH_NONE;
        g_slaveBusyFlag = 0;
        g_su.handshakeOk = 0; g_su.slaveCount = 0; g_su.slaveIdx = 0; g_su.retries = 0;
        g_su.state = ST_HANDSHAKE;
        break;

    case ST_WAIT:
        if (g_su.timerMs < 1) g_su.state = g_su.nextState;
        break;

    case ST_HANDSHAKE:
        g_su.handshakeOk = 0;
        tx->data[0] = SCMD_HANDSHAKE; tx->len = 1;
        SlaveLink_SendFrame(tx, 2, 100);
        g_su.expectCmd = SCMD_HANDSHAKE;
        break;

    case ST_DISCOVER:
        g_su.slaveCount = 0; g_su.slaveIdx = 0;
        tx->data[0] = SCMD_RESET_ADDR; tx->len = 1;
        SlaveLink_SendFrame(tx, 0, 0);           /* broadcast, no reply */
        SlaveUpdate_Wait(300, ST_QUERY);
        break;

    case ST_QUERY:
        tx->data[0] = SCMD_QUERY;
        tx->data[1] = (uint8_t)(g_su.slaveCount + 3);   /* address to assign */
        tx->len = 2;
        SlaveLink_SendFrame(tx, 0, 200);
        break;

    case ST_ENTER_BOOT:
        g_su.phase = PH_BOOT;
        tx->data[0] = SCMD_ENTER_BOOT; tx->len = 1;   /* no 0xAC argument here */
        SlaveLink_SendFrame(tx, 0, 500);
        SlaveUpdate_Wait(1000, ST_DISCOVER);
        break;

    case ST_ERASE:
        memset(tx->data, 0, 10);
        tx->data[0] = SCMD_ERASE;
        put32(&tx->data[2], SLAVE_APP_BASE);
        put32(&tx->data[6], SLAVE_APP_SIZE);
        tx->len = 10;
        SlaveLink_SendFrame(tx, dst, 5000);
        break;

    case ST_WRITE:
        tx->data[0] = SCMD_WRITE;
        tx->data[1] = 0;
        put32(&tx->data[2], g_su.dstAddr);
        memcpy(&tx->data[6], g_su.src, WRITE_CHUNK);
        tx->len = 6 + WRITE_CHUNK;                       /* 0x86 */
        SlaveLink_SendFrame(tx, dst, 200);
        break;

    case ST_VERIFY:
        tx->data[0] = SCMD_CHECKSUM;
        tx->data[1] = 0x35;
        tx->data[2] = 0;
        put32(&tx->data[3], SLAVE_APP_BASE);
        put32(&tx->data[7], SLAVE_APP_SIZE);
        put32(&tx->data[11], Checksum32((const uint32_t *)SLAVE_IMG_SRC, SLAVE_APP_SIZE));
        tx->len = 15;
        SlaveLink_SendFrame(tx, dst, 500);
        break;

    case ST_REBOOT:
        tx->data[0] = SCMD_REBOOT; tx->data[1] = 0xCA; tx->len = 2;
        SlaveLink_SendFrame(tx, dst, 500);
        break;

    case ST_POLL: {
        Charger_GetStatus(&g_su);
        uint16_t budget = (uint16_t)(g_su.power / g_su.slaveCount - 500);
        tx->data[0] = SCMD_POLL;
        tx->data[1] = g_su.pollRound;
        tx->data[2] = (uint8_t)budget; tx->data[3] = (uint8_t)(budget >> 8);
        tx->data[4] = g_su.mode;
        tx->data[5] = g_su.sub;
        tx->data[6] = (uint8_t)g_su.word1; tx->data[7] = (uint8_t)(g_su.word1 >> 8);
        tx->len = 8;
        SlaveLink_SendFrame(tx, dst, 100);
        break;
    }

    case ST_WAIT_REPLY:
        if (!SlaveLink_HandleReply() && g_su.timerMs < 1)
            SlaveLink_Timeout();
        break;
    }

    if (g_su.timerMs > 0)
        g_su.timerMs -= elapsedMs;
}
