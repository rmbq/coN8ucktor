#include <stdint.h>
#include <string.h>
#include "config.h"
#include "hal.h"
#include "job.h"
#include "link.h"
#include "link_protocol.h"
#include "measure.h"
#include "slave_calib.h"

static link_frame_t s_rx;
static uint8_t  s_my_addr;
static uint32_t s_chain_at;
static uint8_t  s_chain_pending;
static uint32_t s_d4_ms;
static uint8_t  s_d4_seen;

void link_bootinfo(uint8_t out[8])
{
#ifdef SIM
    memset(out, 0, 8);
#else
    volatile uintptr_t where = 0x1Cu;          /* variable: the compiler must not see a null base */
    uint32_t a = *(const volatile uint32_t *)where;
    uintptr_t base = ((a & 3u) == 0u && a < 0x3801u) ? (uintptr_t)a : 0u;
    unsigned i;
    for (i = 0; i < 8; i++) {
        volatile uintptr_t q = base + 0x0Cu + i;
        out[i] = *(const volatile uint8_t *)q;
    }
#endif
}

void link_init(void)
{
    memset(&s_rx, 0, sizeof s_rx);
    s_rx.my_addr = 0;
    s_my_addr = 0;
    s_chain_pending = 0;
    s_d4_seen = 0;
    s_d4_ms = 0;
    hal_chain_out(0);
}

int link_address(void) { return s_my_addr; }
uint32_t link_last_d4_ms(void) { return s_d4_ms; }
int link_d4_seen(void) { return s_d4_seen; }

static void send(uint8_t dst, const uint8_t *data, uint8_t len)
{
    link_tx_t tx;
    uint8_t out[2 * (48 + 4) + 2];
    tx.src = s_my_addr;
    tx.dst = dst;
    tx.len = len;
    memcpy(tx.data, data, len);
    hal_link_write(out, Link_EncodeFrame(&tx, out));
}

static void handle(const link_frame_t *f, uint32_t now)
{
    uint8_t r[40];
    const uint8_t *d = f->data;
    uint8_t bi[8];
    if (f->len == 0) return;

    switch (d[0]) {
    case 0x00:
        r[0] = 0x01; r[1] = 0x01;
        send(f->src, r, 2);
        break;

    case 0xD0:                                  /* forget the address, chain out low */
        hal_chain_out(0);
        s_chain_pending = 0;
        s_my_addr = 0;
        s_rx.my_addr = 0;
        break;

    case 0xD2:
        if (f->len < 2 || !hal_chain_in() || s_my_addr != 0 || d[1] == 0 || d[1] > 15) break;
        s_my_addr = d[1];
        s_rx.my_addr = d[1];
        link_bootinfo(bi);
        {
            static const uint8_t ver[4] = CFG_VERSION_BYTES;
            memset(r, 0, 31);
            r[0] = 0xD3; r[1] = 1;
            memcpy(&r[2], "NNXSLAVEP", 9);
            memcpy(&r[11], bi, 8);
            memcpy(&r[19], ver, 4);
            r[23] = CFG_CAPS;                    /* stock: 0; bit 0 = D6 per-slot jobs, bit 1 = cycle job */
            r[24] = measure_calib_valid() ? 0x00 : 0xFF;
            memcpy(&r[25], (const uint8_t *)measure_calib_block() + 0x24, 6);
        }
        send(f->src, r, 31);
        s_chain_at = now + CFG_CHAIN_OUT_DELAY_MS;
        s_chain_pending = 1;
        break;

    case 0xD4: {
        uint8_t s[38];
        if (f->len < 8 || f->dst != s_my_addr || s_my_addr == 0) break;
        {
            uint8_t task = d[4];
            int ok = job_settings(task, d[5], (uint16_t)(d[2] | (d[3] << 8)), (uint16_t)(d[6] | (d[7] << 8)));
            s_d4_ms = now;
            s_d4_seen = 1;
            memset(s, 0, sizeof s);
            job_fill_status(d[1] & 7u, s);
            s[32] = ok == 0 ? 0xFF : 0;              /* task 5 (self-test): not supported */
            s[33] = job_slot_gen(d[1] & 7u);         /* per-slot job in use (stock: a RAM byte) */
        }
        r[0] = 0xD5;
        memcpy(&r[1], s, 38);
        send(f->src, r, 39);
        break;
    }

    case 0xD6: {                                /* per-slot job (own extension, protocol doc 11) */
        job_slot_cfg_t k;
        if (f->len < 17 || f->dst != s_my_addr || s_my_addr == 0) break;
        k.gen    = d[2];
        k.flags  = d[3];
        k.task   = d[4];
        k.type   = d[5];
        k.chg_mv = (uint16_t)(d[6] | (d[7] << 8));
        k.dv_mv  = d[8];
        k.cut_mv = (uint16_t)(d[9] | (d[10] << 8));
        k.chg_ma = (uint16_t)(d[11] | (d[12] << 8));
        k.dis_ma = (uint16_t)(d[13] | (d[14] << 8));
        k.cap_mah = (uint16_t)(d[15] | (d[16] << 8));
        if (f->len >= 22) {                     /* cycle job values; a 17-byte D6 has none */
            k.cycles     = d[17];
            k.rest_chg_s = (uint16_t)(d[18] | (d[19] << 8));
            k.rest_dis_s = (uint16_t)(d[20] | (d[21] << 8));
        } else {
            k.cycles = 0;
            k.rest_chg_s = k.rest_dis_s = 0;
        }
        r[0] = 0xD7;
        r[1] = d[1];
        r[2] = d[2];
        r[3] = (uint8_t)job_slot_config(d[1], &k);
        send(f->src, r, 4);
        break;
    }

    case 0xE0: {
        static const uint8_t ver[4] = CFG_VERSION_BYTES;
        link_bootinfo(bi);
        memset(r, 0, 31);
        r[0] = 0xE1;
        memcpy(&r[1], "NXSLAVEP", 8);
        memcpy(&r[9], bi, 8);
        memcpy(&r[17], ver, 4);
        memcpy(&r[21], "NXSLAVEP", 8);
        send(f->src, r, 31);
        break;
    }

    case 0xF0:
        hal_reboot_bootloader();
        break;

    default:                                    /* FE, AC and unknown: no reply, no action */
        break;
    }
}

void link_poll(uint32_t now)
{
    uint8_t buf[32];
    int n, i;

    if (s_chain_pending && (int32_t)(now - s_chain_at) >= 0) {
        hal_chain_out(1);
        s_chain_pending = 0;
    }
    while ((n = hal_link_read(buf, sizeof buf)) > 0)
        for (i = 0; i < n; i++) {
            link_frame_t *f = Link_ParseByte(&s_rx, buf[i]);
            if (f) handle(f, now);
        }
}
