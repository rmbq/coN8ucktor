/*
 * pc_commands.c - host side of the PC (ISD Go) link over USB HID.
 *
 * Reconstructed from:
 *   PcLink_Poll        0x0801AD94  (StartTask, every 10 ms)
 *   PcLink_HandleFrame 0x0801ACA4
 *   PcLink_SendReply   0x0801AC66
 *   PcCmd_*            0x08012652 .. 0x080128B6, 0x08011A8A, 0x0801AC8E
 *   Boot_SetMagic      0x0801259E
 *
 * The same command set is also served on USART1 by PcUart_HandleByte
 * (0x08020106), polled from User_Task.
 *
 * USB: STM32 USB-FS device library, HID class. A 64-byte report carries
 *   report[0] = 2, report[1] = encoded length, report[2..] = link frame.
 * Frames use link_protocol.c with PC address 1 and host address 2.
 */
#include <stdint.h>
#include <string.h>
#include "../../common/fw_info.h"
#include "../../common/link_protocol.h"

enum {                          /* request -> reply = request + 1 */
    PC_TEST_LINK    = 0x00,     /* reply 0x01 'N','X','H','O','S','T'       */
    PC_SET_SERIAL   = 0xAC,     /* 6 bytes, stored with 0xAA55 marker       */
    PC_RENAME       = 0xC0,     /* 8 characters                             */
    PC_SET_OPTION   = 0xC2,     /* 'Z' + value (len 3) or 'Z' + u16 + u8    */
    PC_GET_UID      = 0xC8,     /* 96-bit MCU unique ID                     */
    PC_GET_CHANNEL  = 0xDE,     /* channel index -> 0x20-byte status         */
    PC_QUERY_DEVICE = 0xE0,     /* device + bootloader info                  */
    PC_SET_FACTORY  = 0xEE,     /* 2 bytes stored in settings               */
    PC_APP_UPDATE   = 0xF0,     /* 0xAC: reboot into the bootloader          */
    PC_REBOOT_APP   = 0xFC,     /* 0xCA: reboot                              */
    PC_GUI_QUERY    = 0xFE,
};

typedef struct {               /* settings block in RAM, 0x2000B678 */
    uint16_t crc;              /* +0x00 */
    uint16_t factory;          /* +0x02 */
    uint8_t  serial[6];        /* +0x04 */
    uint16_t serialValid;      /* +0x0A == 0xAA55 */
} Settings_t;
extern Settings_t g_settings;

extern uint16_t Settings_Crc(void);              /* 0x0801C60E */
extern void     Settings_ErasePage(void);        /* 0x0801C5AA */
extern int      Settings_WriteVerify(void);      /* 0x0801C5C4 */
extern void     Device_Rename(const char *name); /* 0x0801B490 */
extern void     Option_Set(uint16_t v);          /* 0x0801B4B6 */
extern int      Gui_Query(uint8_t what, uint8_t *out); /* 0x0800F4D6 */
extern const uint8_t *Channel_Status(unsigned ch);     /* 0x200098EC + ch*0x28 */
extern void     BKP_WriteBackupRegister(uint16_t reg, uint16_t data);
extern void     vTaskDelay(uint32_t ms);
extern uint32_t USB_SIL_Write(uint8_t ep, const uint8_t *buf, uint32_t len); /* 0x0801F560 */
extern void     SetEPTxValid(uint8_t ep);                                     /* 0x0801F640 */
extern volatile uint8_t g_usbDeviceState;     /* 5 = CONFIGURED */
extern volatile uint8_t g_bootPending;        /* 0x2000xxxx */

#define UID_BASE 0x1FFFF7E8u

static const char kId[8] = { 'N','X','H','O','S','T',0,0 };

/* Bootloader info table: pointer stored in bootloader vector slot 7 */
static const TFlashInfoTable *Boot_InfoTable(void)       /* 0x08012534 */
{
    uint32_t p = *(const uint32_t *)0x0800001Cu;
    if ((p & 3) || p < 0x08000000u || p >= 0x08004001u)
        p = 0x08000000u;
    return (const TFlashInfoTable *)(uintptr_t)p;
}

/* Write the boot request to backup registers DR1..DR6 (offsets 4..0x18). */
static void Boot_SetMagic(uint16_t magic)                 /* 0x0801259E */
{
    static const uint8_t regs[6] = { 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18 };
    for (unsigned i = 0; i < 6; i++)
        BKP_WriteBackupRegister(regs[i], magic);
}

static int Settings_Commit(uint8_t *ok)
{
    g_settings.crc = Settings_Crc();
    Settings_ErasePage();
    *ok = Settings_WriteVerify() ? 0x00 : 0xFF;
    return 0;
}

/* Each handler writes the reply payload to r and returns its length. */
static int PcCmd_TestLink(uint8_t *r)
{
    r[0] = 0x01; r[1] = 0x01;
    memcpy(&r[2], kId, 8);
    return 10;
}

static int PcCmd_QueryDevice(uint8_t *r)
{
    const TFlashInfoTable *boot = Boot_InfoTable();
    r[0] = 0xE1;
    memcpy(&r[1], kId, 8);
    memcpy(&r[9], &boot->HwMajorVersion, 8);  /* bootloader HW + SW version */
    r[0x11] = 1; r[0x12] = 0; r[0x13] = 0; r[0x14] = 0x0C;  /* app SW 1.0.0.12 */
    memcpy(&r[0x15], kId, 8);
    r[0x1D] = 0; r[0x1E] = 0;
    r[0x1F] = (g_settings.serialValid == 0xAA55) ? 0x00 : 0xFF;
    r[0x20] = 0;
    memcpy(&r[0x21], g_settings.serial, 6);
    return 0x27;
}

static int PcCmd_SetSerial(uint8_t *r, const uint8_t *d)
{
    g_settings.factory = 0;
    memcpy(g_settings.serial, &d[1], 6);
    g_settings.serialValid = 0xAA55;
    Settings_Commit(&r[1]);
    r[0] = 0xAD;
    return 2;
}

static int PcCmd_SetFactory(uint8_t *r, const uint8_t *d)
{
    r[0] = 0xEF;
    /* The firmware stores d[1] and then overwrites it with d[2] << 8, so
     * the low byte is lost (kept as in the binary). */
    g_settings.factory = d[1];
    g_settings.factory = (uint16_t)(d[2] << 8);
    Settings_Commit(&r[1]);
    return 2;
}

static int PcCmd_Rename(uint8_t *r, const uint8_t *d)
{
    char name[9];
    name[8] = 0;
    for (unsigned i = 0; i < 9; i++) name[i] = (char)d[1 + i];  /* overwrites name[8] */
    Device_Rename(name);
    r[0] = 0xC1; r[1] = 0;
    return 2;
}

static int PcCmd_SetOption(uint8_t *r, const uint8_t *d, uint8_t len)
{
    extern uint8_t g_optionExtra;            /* settings +5 */
    if (d[1] != 'Z') return 0;
    if (len == 3)      Option_Set(d[2]);
    else if (len == 5) { g_optionExtra = d[4]; Option_Set((uint16_t)(d[2] | (d[3] << 8))); }
    r[0] = 0xC3; r[1] = 0;
    return 2;
}

static int PcCmd_GetUID(uint8_t *r)
{
    r[0] = 0xC9;
    memcpy(&r[1], (const void *)UID_BASE, 12);
    return 13;
}

static int PcCmd_GetChannel(uint8_t *r, uint8_t ch)
{
    const uint8_t *c = Channel_Status(ch);
    uint8_t st = c[1];
    /* internal states 13..16 are reported as 9, 10, 3, 4 */
    if (st == 13) st = 9; else if (st == 14) st = 10;
    else if (st == 15) st = 3; else if (st == 16) st = 4;
    r[0] = 0xDF; r[1] = ch; r[2] = st;
    memcpy(&r[3], &c[2], 5);
    memcpy(&r[8],  &c[0x08], 2);
    memcpy(&r[10], &c[0x0C], 2);
    memcpy(&r[12], &c[0x0E], 2);
    memcpy(&r[14], &c[0x10], 2);
    memcpy(&r[16], &c[0x16], 2);
    memcpy(&r[18], &c[0x18], 4);
    memcpy(&r[22], &c[0x1C], 4);
    r[26] = c[0x21]; r[27] = c[0x22];
    memcpy(&r[28], &c[0x24], 2);
    memcpy(&r[30], &c[0x26], 2);
    return 0x20;
}

static int PcCmd_AppUpdate(uint8_t *r, const uint8_t *d)
{
    if (d[1] != 0xAC) return 0;
    r[0] = 0xF1; r[1] = 0;
    return 2;
}

static int PcCmd_RebootToApp(uint8_t *r, const uint8_t *d)
{
    if (d[1] != 0xCA) return 0;
    r[0] = 0xFD; r[1] = 0;
    return 2;
}

static int PcCmd_GuiQuery(uint8_t *r, const uint8_t *d)
{
    r[0] = 0xFF;
    return (uint8_t)(Gui_Query(d[1], &r[1]) + 1);
}

static uint8_t   g_usbTx[0x40 + 0x110];    /* report buffer, 0x2000xxxx */
static link_tx_t g_reply;                  /* {src, dst, len, data} */
static volatile uint8_t g_usbTxPending;

static void PcLink_SendReply(void)                        /* 0x0801AC66 */
{
    if (g_usbTxPending && g_usbDeviceState == 5) {
        USB_SIL_Write(0x81, g_usbTx, 0x40);
        SetEPTxValid(1);
        g_usbTxPending = 0;
    }
}

static void SystemResetNow(void)
{
    __asm volatile ("dsb");
    *(volatile uint32_t *)0xE000ED0Cu = (*(volatile uint32_t *)0xE000ED0Cu & 0x700u) | 0x05FA0004u;
    __asm volatile ("dsb");
    for (;;) { }
}

/* 0x0801ACA4 */
void PcLink_HandleFrame(const link_frame_t *f)
{
    const uint8_t *d = f->data;
    uint8_t *r = g_reply.data;
    int n = 0;

    switch (d[0]) {
    case PC_TEST_LINK:    n = PcCmd_TestLink(r); break;
    case PC_SET_SERIAL:   n = PcCmd_SetSerial(r, d); break;
    case PC_RENAME:       n = PcCmd_Rename(r, d); break;
    case PC_SET_OPTION:   n = PcCmd_SetOption(r, d, f->len); break;
    case PC_GET_UID:      n = PcCmd_GetUID(r); break;
    case PC_GET_CHANNEL:  n = PcCmd_GetChannel(r, d[1]); break;
    case PC_QUERY_DEVICE: n = PcCmd_QueryDevice(r); break;
    case PC_SET_FACTORY:  n = PcCmd_SetFactory(r, d); break;
    case PC_APP_UPDATE:   n = PcCmd_AppUpdate(r, d); break;
    case PC_REBOOT_APP:   n = PcCmd_RebootToApp(r, d); break;
    case PC_GUI_QUERY:    n = PcCmd_GuiQuery(r, d); break;
    default: break;
    }

    if (n) {
        g_reply.len = (uint8_t)n;
        g_reply.src = f->dst;               /* answer from the address we were called on */
        g_reply.dst = f->src;
        g_usbTx[0] = 2;
        g_usbTx[1] = (uint8_t)Link_EncodeFrame(&g_reply, &g_usbTx[2]);
        g_usbTxPending = 1;
        PcLink_SendReply();
    }

    if (d[0] == PC_SET_OPTION && d[1] == 'Z') {
        vTaskDelay(100);
        vTaskDelay(100);
        Boot_SetMagic(BOOT_MAGIC_REBOOT_TO_APP);
        SystemResetNow();
    } else if (d[0] == PC_APP_UPDATE && d[1] == 0xAC) {
        g_bootPending = 1;
        vTaskDelay(500);
        vTaskDelay(100);
        Boot_SetMagic(BOOT_MAGIC_ENTER_BOOTLOADER);
        SystemResetNow();
    } else if (d[0] == PC_REBOOT_APP && d[1] == 0xAC) {
        /* Note: the reply needs 0xCA but the reset needs 0xAC, so ISD Go's
         * "FC CA" gets a reply and no reset while the app is running. */
        vTaskDelay(100);
        vTaskDelay(100);
        Boot_SetMagic(BOOT_MAGIC_REBOOT_TO_APP);
        SystemResetNow();
    }
}

/* 0x0801AD94 - copy the last HID OUT report and parse it */
void PcLink_Poll(void)
{
    extern volatile uint8_t g_usbRxReady;        /* set by EP1 OUT callback */
    extern volatile uint8_t g_usbRx[0x40];       /* [1] = length, [2..] = bytes */
    extern link_frame_t     g_pcRx;              /* my_addr = 2 */
    uint8_t buf[0x40];
    unsigned n;

    if (g_usbDeviceState != 5 || !g_usbRxReady)
        return;
    __asm volatile ("cpsid i");
    n = g_usbRx[1];
    if (n > 0x3E) n = 0x3E;
    for (unsigned i = 0; i < n; i++) buf[i] = g_usbRx[2 + i];
    g_usbRxReady = 0;
    __asm volatile ("cpsie i");

    for (unsigned i = 0; i < n; i++)
        if (Link_ParseByte(&g_pcRx, buf[i]))
            PcLink_HandleFrame(&g_pcRx);
}
