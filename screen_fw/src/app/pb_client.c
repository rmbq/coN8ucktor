/*
 * pb_client.c - discovery and polling of the stock power boards, and the
 * power board update.
 *
 * Discovery and polling follow the stock screen firmware
 * (docs/power_board_protocol.md sections 4-6).
 *
 * The update follows SlaveUpdate_Process of the stock screen firmware
 * (docs/power_board_bootloader.md section 4, src/host/comm/slave_update.c):
 *   F0 broadcast, 1 s, discovery; again until every board answers D3 from
 *   its bootloader (D3 byte 1 = 0); then to each board in turn
 *   F2 erase 0x3800 / 0xB000 (5 s), F4 write 128 bytes (200 ms, each page to
 *   every board before the next page), F6 verify with the word sum (500 ms),
 *   FC CA start (500 ms).
 * Differences from the stock firmware:
 *   - it runs only when asked (menu), or by itself once per start-up when a
 *     board is found in its bootloader; never because a version differs;
 *   - a failed run is retried PB_UPD_ATTEMPTS times in all (from discovery,
 *     the boards are still in their bootloader), then it gives up and
 *     reports the error instead of retrying for ever;
 *   - after FC the screen board does not reset itself: it rediscovers the
 *     boards and checks that each one runs the image's version;
 *   - boards still in their bootloader are not polled; the others are.
 */
#include <string.h>
#include "hal.h"
#include "link_protocol.h"
#include "pb_client.h"
#include "pb_image.h"

enum { PH_RESET, PH_QUERY, PH_POLL, PH_WAIT,
       PH_BOOT, PH_ERASE, PH_WRITE, PH_VERIFY, PH_START };

#define ENTER_TRIES 10        /* F0 + discovery rounds until all boards are in the bootloader */
#define CHECK_TRIES 5         /* discovery rounds after FC until all boards run the new image */

static pb_state_t   s_st;
static pb_config_t  s_cfg;
static link_frame_t s_rx;

static uint8_t  s_phase, s_next;      /* current phase, phase after PH_WAIT */
static uint8_t  s_expect;             /* reply command we wait for, 0 = none */
static uint32_t s_deadline;           /* reply timeout or end of wait */
static uint8_t  s_board, s_slot;      /* poll / update position */
static uint16_t s_page;               /* update: page being written */
static uint8_t  s_tries;              /* update: discovery rounds in ENTER / CHECK */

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

static void expect(uint8_t cmd, uint32_t ms)
{
    s_expect   = cmd;
    s_deadline = hal_millis() + ms;
    s_phase    = PH_WAIT;
}

static uint16_t u16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }
static uint32_t u32(const uint8_t *p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }
static void put32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }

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

/* First board at or after i that runs its application; board_count if none. */
static uint8_t app_board_from(uint8_t i)
{
    while (i < s_st.board_count && !s_st.board[i].in_app) i++;
    return i;
}

/* ---- update ------------------------------------------------------------- */
static int upd_begin(uint8_t automatic)
{
    pb_update_t *u = &s_st.update;
    if (!pb_image() || pb_update_running()) return 0;
    memset(u, 0, sizeof *u);
    u->phase     = PB_UPD_ENTER;
    u->attempt   = 1;
    u->automatic = automatic;
    u->rx_bytes0 = s_st.rx_bytes;
    u->rx_frames0 = s_st.rx_frames;
    s_tries      = 0;
    s_expect     = 0;
    s_phase      = PH_BOOT;
    return 1;
}

/* An erase, write or verify step failed: start again from discovery (the
 * boards are still in their bootloader), or give up. */
static void upd_attempt_failed(uint8_t err)
{
    pb_update_t *u = &s_st.update;
    u->error = err;
    if (u->attempt < PB_UPD_ATTEMPTS) {
        u->attempt++;
        u->phase = PB_UPD_ENTER;
        u->done  = 0;
        s_tries  = 0;
    } else {
        u->phase = PB_UPD_FAILED;
    }
    wait_then(1000, PH_RESET);
}

/* FD received, or its timeout: the board was told to start. */
static void upd_started_one(void)
{
    if (++s_board < s_st.update.boards) { s_phase = PH_START; return; }
    s_st.update.phase = PB_UPD_CHECK;
    s_tries = 0;
    wait_then(1500, PH_RESET);
}

static int runs_image(const pb_board_t *b)
{
    const pb_image_t *img = pb_image();
    return b->in_app && img && memcmp(b->version, img->version, 4) == 0;
}

/* ---- discovery result ----------------------------------------------------- */
static void discovery_done(void)
{
    pb_update_t *u = &s_st.update;
    uint8_t n = s_st.board_count, in_boot = 0, good = 0;
    for (uint8_t i = 0; i < n; i++) {
        if (!s_st.board[i].in_app) in_boot++;
        if (runs_image(&s_st.board[i])) good++;
    }

    if (u->phase == PB_UPD_ENTER) {
        if (n && in_boot == n) {                      /* all in the bootloader: erase */
            u->boards = n;
            u->total  = (uint16_t)(PB_IMG_PAGES * n);
            u->done   = 0;
            u->phase  = PB_UPD_ERASE;
            s_board   = 0;
            wait_then(100, PH_ERASE);
        } else if (++s_tries < ENTER_TRIES) {
            wait_then(500, PH_BOOT);                  /* F0 again */
        } else {
            u->error = PB_UPD_ERR_NO_BOOT;
            u->phase = PB_UPD_FAILED;
            wait_then(1000, PH_RESET);
        }
        return;
    }
    if (u->phase == PB_UPD_CHECK) {
        if (n == u->boards && good == n) {
            u->phase = PB_UPD_DONE;
        } else if (++s_tries < CHECK_TRIES) {
            wait_then(1000, PH_RESET);
            return;
        } else {
            u->error = PB_UPD_ERR_CHECK;
            u->phase = PB_UPD_FAILED;
        }
    }

    /* normal operation */
    if (n == 0) { wait_then(500, PH_RESET); return; }
    if (in_boot && u->phase == PB_UPD_NONE && upd_begin(1)) return;   /* cut-off update */
#ifdef PB_UPDATE_ON_MISMATCH
    /* Opt-in build (env screen_nobl_pbupdate): like the stock firmware, update
     * by itself when a board runs another version than the image. Still once
     * per start-up at most, so a failure does not loop. */
    if (good < n && u->phase == PB_UPD_NONE && upd_begin(1)) return;
#endif
    s_board = app_board_from(0);
    s_slot  = 0;
    if (s_board >= n) { wait_then(2000, PH_RESET); return; }         /* nothing to poll */
    wait_then(100, PH_POLL);
}

/* ---- replies -------------------------------------------------------------- */
static void handle_frame(const link_frame_t *f)
{
    const uint8_t *d = f->data;
    pb_update_t *u = &s_st.update;

    if (f->len == 0) return;
    /* every frame for us, for the update screen (what did the board send?);
     * our own frames, if the bus echoes them, are not counted */
    if (f->src == LINK_ADDR_HOST) return;
    s_st.rx_frames++;
    s_st.last_rx[0] = f->src;
    s_st.last_rx[1] = f->dst;
    s_st.last_rx[2] = f->len;
    for (int i = 0; i < 5; i++) s_st.last_rx[3 + i] = i < f->len ? d[i] : 0;

    if (d[0] != s_expect) return;                         /* echo or stale */

    switch (d[0]) {
    case 0xD3:                                            /* a board took an address */
        /* Not checked: the sender. The stock screen firmware checks only the
         * command (SlaveLink_HandleReply 0x19B20), and the bootloader may
         * answer from another address than the one in D2. */
        s_st.frames_ok++;
        if (s_st.board_count < PB_MAX_BOARDS) {
            pb_board_t *b = &s_st.board[s_st.board_count++];
            memset(b, 0, sizeof *b);
            b->online = 1;
            /* The bootloader's D3 has byte 1 = 0; its other bytes are not
             * known, so only the application's version is kept. */
            b->in_app = f->len >= 2 && d[1] != 0;
            if (b->in_app && f->len >= 23) memcpy(b->version, &d[19], 4);
            b->calib_ok = b->in_app && f->len >= 25 && d[24] == 0;
        }
        if (s_st.board_count < PB_MAX_BOARDS) wait_then(100, PH_QUERY);
        else                                  discovery_done();
        break;

    case 0xD5:
        if (f->src != LINK_ADDR_SLAVE(s_board)) return;   /* not the polled board */
        s_st.frames_ok++;
        if (f->len >= 1 + 33) store_status(&s_st.board[s_board], &d[1]);
        s_board = app_board_from((uint8_t)(s_board + 1u));
        if (s_board >= s_st.board_count) {
            s_board = app_board_from(0);
            s_slot  = (uint8_t)((s_slot + 1u) & 7u);
        }
        wait_then((uint32_t)(3u - s_st.board_count) * 20u, PH_POLL);
        break;

    /* Update replies. Like the stock firmware, only the command and the
     * status byte are checked, not the sender: one board is addressed at a
     * time and the bootloader's reply format is known only from the stock
     * screen side. */
    case 0xF3:                                            /* erase: DATA[2] = 0 */
        s_st.frames_ok++;
        if (f->len < 3 || d[2] != 0) { upd_attempt_failed(PB_UPD_ERR_ERASE); break; }
        if (++s_board < u->boards) { wait_then(200, PH_ERASE); break; }
        s_board = 0;
        s_page  = 0;
        u->phase = PB_UPD_WRITE;
        wait_then(200, PH_WRITE);
        break;

    case 0xF5:                                            /* write: DATA[6] = 0 */
        s_st.frames_ok++;
        if (f->len < 7 || d[6] != 0) { upd_attempt_failed(PB_UPD_ERR_WRITE); break; }
        u->done++;
        s_phase = PH_WRITE;
        s_expect = 0;
        if (++s_board < u->boards) break;
        s_board = 0;
        if (++s_page < PB_IMG_PAGES) break;
        u->phase = PB_UPD_VERIFY;
        wait_then(200, PH_VERIFY);
        break;

    case 0xF7:                                            /* verify: DATA[2] = 0 */
        s_st.frames_ok++;
        if (f->len < 3 || d[2] != 0) { upd_attempt_failed(PB_UPD_ERR_VERIFY); break; }
        s_expect = 0;
        if (++s_board < u->boards) { s_phase = PH_VERIFY; break; }
        s_board = 0;
        u->phase = PB_UPD_START;
        wait_then(200, PH_START);
        break;

    case 0xFD:                                            /* started */
        s_st.frames_ok++;
        s_expect = 0;
        upd_started_one();
        break;
    }
}

static void on_timeout(void)
{
    uint8_t what = s_expect;
    s_expect = 0;
    if (what == 0xD3) {                         /* no more boards answer */
        discovery_done();
        return;
    }
    s_st.timeouts++;
    switch (what) {
    case 0xF3: upd_attempt_failed(PB_UPD_ERR_ERASE);  return;
    case 0xF5: upd_attempt_failed(PB_UPD_ERR_WRITE);  return;
    case 0xF7: upd_attempt_failed(PB_UPD_ERR_VERIFY); return;
    case 0xFD: upd_started_one();                     return;   /* it may have started already */
    default:   wait_then(500, PH_RESET);              return;   /* a board stopped answering */
    }
}

/* ---- interface ------------------------------------------------------------ */
void pb_init(void)
{
    memset(&s_st, 0, sizeof s_st);
    memset(&s_rx, 0, sizeof s_rx);
    s_rx.my_addr = LINK_ADDR_HOST;
    s_cfg.task = PB_TASK_CHARGE;
    s_cfg.type = 0;
    s_cfg.current_ma = 1000;
    s_cfg.budget_mw = 9500;
    s_expect = 0;
    s_phase = PH_RESET;
}

void pb_set_config(const pb_config_t *cfg) { s_cfg = *cfg; }
const pb_state_t *pb_state(void)            { return &s_st; }

int pb_update_start(void) { return upd_begin(0); }

int pb_update_running(void)
{
    return s_st.update.phase >= PB_UPD_ENTER && s_st.update.phase <= PB_UPD_CHECK;
}

const char *pb_update_phase_name(uint8_t phase)
{
    static const char *const names[] = {
        "Idle", "Entering bootloader", "Erasing", "Writing", "Verifying", "Starting",
        "Checking version", "Done", "Failed",
    };
    return phase < sizeof names / sizeof names[0] ? names[phase] : "?";
}

const char *pb_update_error_name(uint8_t error)
{
    static const char *const names[] = {
        "none", "no bootloader answer", "erase failed", "write failed", "verify failed",
        "wrong version after start",
    };
    return error < sizeof names / sizeof names[0] ? names[error] : "?";
}

const char *pb_phase_name(void)
{
    if (pb_update_running()) return "UPDATING";
    return s_st.board_count ? "ONLINE" : "SEARCHING";
}

void pb_step(void)
{
    uint8_t buf[64];
    int n;
    while ((n = hal_link_read(buf, sizeof buf)) > 0)
        for (int i = 0; i < n; i++) {
            link_frame_t *f;
            s_st.rx_bytes++;
            memmove(s_st.rx_tail, s_st.rx_tail + 1, sizeof s_st.rx_tail - 1);
            s_st.rx_tail[sizeof s_st.rx_tail - 1] = buf[i];
            f = Link_ParseByte(&s_rx, buf[i]);
            if (f) handle_frame(f);
        }

    uint32_t now = hal_millis();
    const pb_image_t *img = pb_image();
    uint8_t dst = (uint8_t)LINK_ADDR_SLAVE(s_board);
    uint8_t d[6 + PB_IMG_PAGE];

    switch (s_phase) {
    case PH_WAIT:
        if (s_expect) {
            if ((int32_t)(now - s_deadline) >= 0) on_timeout();
        } else if ((int32_t)(now - s_deadline) >= 0) {
            s_phase = s_next;
        }
        break;

    case PH_RESET:                              /* D0 broadcast, then 300 ms */
        memset(s_st.board, 0, sizeof s_st.board);
        s_st.board_count = 0;
        s_board = 0;
        s_slot  = 0;
        d[0] = 0xD0;
        send(0, d, 1);
        wait_then(300, PH_QUERY);
        break;

    case PH_QUERY:                              /* D2 <addr>, reply D3 within 200 ms */
        d[0] = 0xD2;
        d[1] = (uint8_t)LINK_ADDR_SLAVE(s_st.board_count);
        send(0, d, 2);
        expect(0xD3, 200);
        break;

    case PH_POLL:                               /* D4 to one board, reply D5 within 100 ms */
        d[0] = 0xD4;
        d[1] = s_slot;
        d[2] = (uint8_t)s_cfg.budget_mw;  d[3] = (uint8_t)(s_cfg.budget_mw >> 8);
        d[4] = s_cfg.task;
        d[5] = s_cfg.type;
        d[6] = (uint8_t)s_cfg.current_ma; d[7] = (uint8_t)(s_cfg.current_ma >> 8);
        send(dst, d, 8);
        expect(0xD5, 100);
        break;

    case PH_BOOT:                               /* F0 broadcast, no reply; boards reset */
        d[0] = 0xF0;
        send(0, d, 1);
        wait_then(1000, PH_RESET);
        break;

    case PH_ERASE:                              /* F2 00 base size */
        d[0] = 0xF2; d[1] = 0;
        put32(&d[2], PB_IMG_BASE);
        put32(&d[6], PB_IMG_SIZE);
        send(dst, d, 10);
        expect(0xF3, 5000);
        break;

    case PH_WRITE:                              /* F4 00 address 128 bytes */
        if (!img) { upd_attempt_failed(PB_UPD_ERR_WRITE); break; }
        d[0] = 0xF4; d[1] = 0;
        put32(&d[2], PB_IMG_BASE + (uint32_t)s_page * PB_IMG_PAGE);
        memcpy(&d[6], img->data + (uint32_t)s_page * PB_IMG_PAGE, PB_IMG_PAGE);
        send(dst, d, (uint8_t)(6 + PB_IMG_PAGE));
        expect(0xF5, 200);
        break;

    case PH_VERIFY: {                           /* F6 35 00 base size sum */
        uint8_t v[15];
        if (!img) { upd_attempt_failed(PB_UPD_ERR_VERIFY); break; }
        v[0] = 0xF6; v[1] = 0x35; v[2] = 0;
        put32(&v[3], PB_IMG_BASE);
        put32(&v[7], PB_IMG_SIZE);
        put32(&v[11], img->sum);
        send(dst, v, 15);
        expect(0xF7, 500);
        break;
    }

    case PH_START:                              /* FC CA */
        d[0] = 0xFC; d[1] = 0xCA;
        send(dst, d, 2);
        expect(0xFD, 500);
        break;
    }
}
