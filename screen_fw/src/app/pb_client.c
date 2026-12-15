/*
 * pb_client.c - discovery and polling of the stock power boards.
 * Sequence and timing follow the stock screen firmware
 * (docs/power_board_protocol.md sections 4-6).
 */
#include <string.h>
#include "hal.h"
#include "link_protocol.h"
#include "pb_client.h"

enum { PH_RESET, PH_QUERY, PH_POLL, PH_WAIT };

static pb_state_t   s_st;
static pb_config_t  s_cfg;
static link_frame_t s_rx;

static uint8_t  s_phase, s_next;      /* current phase, phase after PH_WAIT */
static uint8_t  s_expect;             /* reply command we wait for, 0 = none */
static uint32_t s_deadline;           /* reply timeout or end of wait */
static uint8_t  s_board, s_slot;      /* poll position */

static void send(uint8_t dst, const uint8_t *data, uint8_t len)
{
    link_tx_t tx;
    uint8_t out[2 * (LINK_MAX_DATA + 4)];
    tx.src = LINK_ADDR_HOST;
    tx.dst = dst;
    tx.len = len;
    memcpy(tx.data, data, len);
    hal_link_write(out, Link_EncodeFrame(&tx, out));
}

static void wait_then(uint32_t ms, uint8_t next)
{
    s_expect   = 0;
    s_deadline = hal_millis() + ms;
    s_next     = next;
    s_phase    = PH_WAIT;
}

static uint16_t u16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }
static uint32_t u32(const uint8_t *p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

static void store_status(pb_board_t *b, const uint8_t *s)
{
    if (s[0] >= PB_SLOTS) return;
    pb_slot_t *t = &b->slot[s[0]];
    t->valid       = 1;
    t->state       = s[1];
    t->type        = s[2];
    t->presence    = s[3];
    t->temp_slot   = (int8_t)s[4];
    t->temp_board  = (int8_t)s[5];
    t->soc_or_code = s[6];
    t->v_mv        = u16(&s[7]);
    t->i_ma        = (int16_t)u16(&s[9]);
    t->r_mohm      = u16(&s[13]);
    t->p_mw        = u16(&s[15]);
    t->budget_mw   = u16(&s[17]);
    t->pin_mw      = u16(&s[19]);
    t->e_mwh       = u16(&s[21]);
    t->cap_mah     = (int32_t)u32(&s[23]);
    t->time_s      = u32(&s[27]);
    t->selftest    = s[32];
}

static void handle_frame(const link_frame_t *f)
{
    if (f->len == 0 || f->data[0] != s_expect) return;   /* echo or stale */

    switch (f->data[0]) {
    case 0xD3:                                            /* a board took an address */
        if (f->src != LINK_ADDR_SLAVE(s_st.board_count)) return;
        s_st.frames_ok++;
        if (f->len >= 25 && s_st.board_count < PB_MAX_BOARDS) {
            pb_board_t *b = &s_st.board[s_st.board_count++];
            memset(b, 0, sizeof *b);
            b->online = 1;
            memcpy(b->version, &f->data[19], 4);
            b->calib_ok = f->data[24] == 0;
        }
        if (s_st.board_count < PB_MAX_BOARDS) wait_then(100, PH_QUERY);
        else                                  wait_then(100, PH_POLL);
        break;

    case 0xD5:
        if (f->src != LINK_ADDR_SLAVE(s_board)) return;   /* not the polled board */
        s_st.frames_ok++;
        if (f->len >= 1 + 33) store_status(&s_st.board[s_board], &f->data[1]);
        if (++s_board >= s_st.board_count) {
            s_board = 0;
            s_slot  = (uint8_t)((s_slot + 1u) & 7u);
        }
        wait_then((uint32_t)(3u - s_st.board_count) * 20u, PH_POLL);
        break;
    }
}

static void on_timeout(void)
{
    if (s_expect == 0xD3) {                     /* no more boards answer */
        if (s_st.board_count == 0) wait_then(500, PH_RESET);
        else                       wait_then(100, PH_POLL);
        return;
    }
    s_st.timeouts++;                            /* a board stopped answering */
    wait_then(500, PH_RESET);
}

void pb_init(void)
{
    memset(&s_st, 0, sizeof s_st);
    memset(&s_rx, 0, sizeof s_rx);
    s_rx.my_addr = LINK_ADDR_HOST;
    s_cfg.task = PB_TASK_CHARGE;
    s_cfg.type = 0;
    s_cfg.current_ma = 1000;
    s_cfg.budget_mw = 9500;
    s_phase = PH_RESET;
}

void pb_set_config(const pb_config_t *cfg) { s_cfg = *cfg; }
const pb_state_t *pb_state(void)            { return &s_st; }

const char *pb_phase_name(void)
{
    return s_st.board_count ? "ONLINE" : "SEARCHING";
}

void pb_step(void)
{
    uint8_t buf[64];
    int n;
    while ((n = hal_link_read(buf, sizeof buf)) > 0)
        for (int i = 0; i < n; i++) {
            link_frame_t *f = Link_ParseByte(&s_rx, buf[i]);
            if (f) handle_frame(f);
        }

    uint32_t now = hal_millis();

    switch (s_phase) {
    case PH_WAIT:
        if (s_expect) {
            if ((int32_t)(now - s_deadline) >= 0) on_timeout();
        } else if ((int32_t)(now - s_deadline) >= 0) {
            s_phase = s_next;
        }
        break;

    case PH_RESET: {                            /* D0 broadcast, then 300 ms */
        static const uint8_t d0[] = { 0xD0 };
        memset(s_st.board, 0, sizeof s_st.board);
        s_st.board_count = 0;
        s_board = 0;
        s_slot  = 0;
        send(0, d0, 1);
        wait_then(300, PH_QUERY);
        break;
    }

    case PH_QUERY: {                            /* D2 <addr>, reply D3 within 200 ms */
        uint8_t d2[2] = { 0xD2, (uint8_t)LINK_ADDR_SLAVE(s_st.board_count) };
        send(0, d2, 2);
        s_expect = 0xD3; s_deadline = now + 200; s_phase = PH_WAIT;
        break;
    }

    case PH_POLL: {                             /* D4 to one board, reply D5 within 100 ms */
        uint8_t d4[8];
        d4[0] = 0xD4;
        d4[1] = s_slot;
        d4[2] = (uint8_t)s_cfg.budget_mw;  d4[3] = (uint8_t)(s_cfg.budget_mw >> 8);
        d4[4] = s_cfg.task;
        d4[5] = s_cfg.type;
        d4[6] = (uint8_t)s_cfg.current_ma; d4[7] = (uint8_t)(s_cfg.current_ma >> 8);
        send((uint8_t)LINK_ADDR_SLAVE(s_board), d4, 8);
        s_expect = 0xD5; s_deadline = now + 100; s_phase = PH_WAIT;
        break;
    }
    }
}
