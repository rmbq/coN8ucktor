/*
 * ui.c - screens of the ISDT N8 (see ui.h for the key map), drawn with the
 * conDUCKtor fonts and palette.
 *
 * No frame buffer: a screen is drawn completely once when it is entered,
 * after that only what changed is redrawn. Every text is a fixed field whose
 * last content is remembered (field()), every slot tile has a signature, the
 * curve is redrawn when its data changes, at most once a second. Values are
 * refreshed every UI_REFRESH_MS.
 */
#include <stdio.h>
#include <string.h>
#include "hal.h"
#include "gfx.h"
#include "input.h"
#include "pb_client.h"
#include "pb_image.h"
#include "settings.h"
#include "history.h"
#include "slot_info.h"
#include "slot_job.h"
#include "app.h"
#include "ui.h"
#include "icons.h"

#define F_TITLE (&Font_16x26)
#define F_ROW   (&Font_11x18)
#define F_INFO  (&Font_9x14)
#define F_SMALL (&Font_7x10)

/* SCR_MENU .. SCR_PBCONFIRM return to the working screen after UI_MENU_TIMEOUT_MS */
enum { SCR_MAIN, SCR_OVERVIEW, SCR_MENU, SCR_JOB, SCR_SELFCHECK, SCR_ABOUT, SCR_CONFIRM, SCR_PBCONFIRM,
       SCR_REBOOT, SCR_PBUPDATE };

/* ---- state ---------------------------------------------------------------- */
static uint8_t  s_scr;
static uint8_t  s_full;          /* redraw the whole screen */
static uint8_t  s_dirty;         /* refresh the values now */
static int      s_sel;           /* slot shown on the working screen (global index) */
#ifdef UI_CHANNEL_OVERVIEW
static int      s_cursor;        /* overview cursor */
#endif
static uint32_t s_last_key;
static uint32_t s_last_activity;
static uint32_t s_last_refresh;
static uint8_t  s_standby;
static uint8_t  s_backlight = 0xFF;
static uint8_t  s_led = 0xFF;
static uint8_t  s_prev_class[HIST_SLOTS];
static uint8_t  s_beeps;         /* beeps still to sound */
static uint32_t s_beep_at;
static uint16_t s_beep_ms;
static uint8_t  s_reboot_drawn;
static uint8_t  s_upd_phase;     /* last seen power board update phase */

/* Settings menu. The list of visible items is rebuilt when link, task or
 * type change (menu_update), so there is no fixed item count. An item is a
 * MI_* id, or MI_JOB | row for a row of the linked job (sj_row_t). */
enum { MI_LINK, MI_OVERVIEW, MI_LIMIT, MI_BACKLIGHT, MI_BUZZER, MI_LANGUAGE, MI_SELFCHECK, MI_ABOUT,
       MI_PBUPDATE, MI_REBOOT, MI_BACK, MI_COUNT };
#define MI_JOB    0x80u
#define MENU_ROWS 7
#define MENU_MAX  28
static uint8_t s_mitem[MENU_MAX];        /* the visible items, in order */
static int     s_mn;
static int     s_mcur, s_mtop;           /* cursor and first visible row, as indexes into s_mitem */
static uint8_t s_editing, s_edit_val;
static pb_job_t s_mjob;                  /* the linked job while one of its rows is edited */
static int      s_mdrawn_top = -1, s_mdrawn_cur = -1;
static uint8_t s_confirm_btn;

/* slot job screen */
static int      s_jslot;                 /* global slot being edited */
static pb_job_t s_jd, s_jsave;           /* the job being edited, its value before an edit */
static uint8_t  s_jrows[SJ_ROW_COUNT];
static int      s_jn, s_jcur, s_jtop;    /* rows of the job, cursor, first row on screen */
static uint8_t  s_jedit;

static const pb_slot_t s_noslot;

/* ---- field cache ---------------------------------------------------------- */
#define N_FIELDS 64
static uint32_t s_fc[N_FIELDS];

static void invalidate(void) { memset(s_fc, 0, sizeof s_fc); }

static int field_changed(int id, const char *s, uint32_t extra)
{
    uint32_t h = 2166136261u ^ extra;
    for (; *s; s++) h = (h ^ (uint8_t)*s) * 16777619u;
    h |= 1u;                                    /* 0 = invalid */
    if (s_fc[id] == h) return 0;
    s_fc[id] = h;
    return 1;
}

static void field(int id, int x, int y, int w, const char *s, const FontDef *f,
                  uint16_t fg, uint16_t bg, int align)
{
    if (field_changed(id, s, ((uint32_t)fg << 16 | bg) ^ (uint32_t)(f->width << 8) ^ (uint32_t)x))
        gfx_field(x, y, w, s, f, fg, bg, align);
}

/* ---- helpers --------------------------------------------------------------- */
static int n_slots(void)
{
    int n = pb_state()->board_count * PB_SLOTS;
    return n ? n : PB_SLOTS;
}

static const pb_slot_t *slot_at(int g)
{
    const pb_state_t *st = pb_state();
    if (g / PB_SLOTS >= st->board_count) return &s_noslot;
    return &st->board[g / PB_SLOTS].slot[g % PB_SLOTS];
}

static void go(uint8_t scr)
{
    s_scr = scr;
    s_full = 1;
    s_editing = 0;
}

static uint16_t beep_len(void) { return BUZZERS[g_set.buzzer].value; }

static void beep(uint8_t count)
{
    if (!beep_len()) return;
    s_beeps = count;
    s_beep_ms = beep_len();
    s_beep_at = hal_millis();
}

static void click(void)
{
    if (beep_len()) hal_beep(10);
}

static void fmt_mv(char *b, size_t n, uint32_t mv, int decimals)
{
    if (decimals == 1) snprintf(b, n, "%lu.%luV", (unsigned long)(mv / 1000u), (unsigned long)(mv % 1000u / 100u));
    else snprintf(b, n, "%lu.%03luV", (unsigned long)(mv / 1000u), (unsigned long)(mv % 1000u));
}

static void fmt_version(char *b, size_t n, const uint8_t v[4])
{
    snprintf(b, n, "%u.%u.%u.%u", v[0], v[1], v[2], v[3]);
}

/* Firmware of a power board: its version, or "bootloader" */
static void fmt_board_fw(char *b, size_t n, const pb_board_t *pb)
{
    if (pb->in_app) fmt_version(b, n, pb->version);
    else            snprintf(b, n, "bootloader");
}

/* ---- slot tiles (N8 task bar, N16/N24 overview) --------------------------- */
/* Two-letter tag of a slot's job: ch charge, ds discharge, cy cycle, tg target.
 * A running slot by its state; a waiting one by the job it will start (its own,
 * else the global settings). "--": none, or a stock task. */
static const char *task_tag(uint8_t task)
{
    switch (task) {
    case PB_TASK_CHARGE:    return "ch";
    case PB_TASK_DISCHARGE: return "ds";
    case PB_TASK_CYCLE:     return "cy";
    case PB_TASK_TARGET:    return "tg";
    default:                return "--";
    }
}

static const char *job_tag(int g, const pb_slot_t *s)
{
    pb_job_t j;
    switch (s->state) {
    case PB_ST_CHARGING:    return "ch";
    case PB_ST_DISCHARGING: return "ds";
    case PB_ST_CYC_DIS: case PB_ST_CYC_CHG: case PB_ST_CYC_REST: return "cy";
    case PB_ST_TGT: case PB_ST_TGT_HOLD: return "tg";
    default: break;
    }
    if (slot_is_running(s->state)) return "--";
    return task_tag(pb_job_get(g, &j) ? j.task : settings_task_code());
}

static void tile(int x, int y, int w, int h, int g, int selected)
{
    const pb_slot_t *s = slot_at(g);
    slot_class_t c = slot_class(s);
    uint16_t bg = slot_color(s);
    uint16_t ink = (c == SC_EMPTY || c == SC_NONE) ? TH_FG : TH_HEADER_BG;
    char t[12];

    gfx_fill(x, y, w, h, bg);
    if (selected) {
        snprintf(t, sizeof t, "%02d", g + 1);
        gfx_text(x + (w - gfx_text_w(t, F_TITLE)) / 2, y + (h - F_TITLE->height) / 2, t, F_TITLE, ink, bg);
    } else if (c == SC_DONE) {
        gfx_icon(x + (w - 20) / 2, y + (h - TICK_N) / 2, IC_TICK, TICK_N, 1, ink, bg);
    } else if (c == SC_FAULT) {
        gfx_text(x + (w - F_TITLE->width) / 2, y + (h - F_TITLE->height) / 2, "!", F_TITLE, ink, bg);
    } else if (c == SC_RUN || c == SC_WAIT) {
        const char *tag = job_tag(g, s);
        gfx_text(x + (w - gfx_text_w(tag, F_ROW)) / 2, y + (h - F_ROW->height) / 2, tag, F_ROW, ink, bg);
    } else {
        for (int i = 0; i < 5; i++) gfx_fill(x + (w - 19) / 2 + i * 4, y + h / 2 - 1, 3, 2, ink);
    }
}

static uint32_t tile_sig(int g, int selected)
{
    const pb_slot_t *s = slot_at(g);
    const char *tag = job_tag(g, s);
    uint32_t th = ((uint32_t)(uint8_t)tag[0] * 31u + (uint8_t)tag[1]) & 0xFFu;
    return (uint32_t)slot_class(s) | (uint32_t)s->state << 4 | th << 12 |
           (uint32_t)selected << 20 | (uint32_t)g << 21 | 1u << 31;
}

/* ---- working screen ------------------------------------------------------ */
#define SB_W     42                  /* slot bar */
#define TILE     34
#define PX       46                  /* panel content x */
#define HDR_H    28
#define ROW_Y0   36
#define ROW_DY   28
#define GX       PX
#define GY       150
#define GW       190
#define GH       102
#define INFO_Y   258
#define BAR_Y    286

enum { FD_TYPE, FD_STATUS, FD_ROW0, FD_ROW1, FD_ROW2, FD_ROW3, FD_INFO, FD_VIN, FD_PIN };

static uint32_t s_tsig[PB_SLOTS];
static int      s_marker = -1;
static uint32_t s_graph_look;
static uint16_t s_graph_gen;
static uint32_t s_graph_at;

static void row_icon(int i, const char *const *ic, uint16_t color)
{
    int y = ROW_Y0 + i * ROW_DY + 1;
    gfx_fill(PX, y, 16, 16, color);
    gfx_fill(PX, y, 1, 1, TH_BG);                /* rounded corners */
    gfx_fill(PX + 15, y, 1, 1, TH_BG);
    gfx_fill(PX, y + 15, 1, 1, TH_BG);
    gfx_fill(PX + 15, y + 15, 1, 1, TH_BG);
    gfx_icon(PX + 2, y + 2, ic, ICON12_N, 1, TH_BG, color);
}

static void main_static(void)
{
    gfx_fill(0, 0, SB_W, HAL_LCD_H, TH_HEADER_BG);
    gfx_fill(SB_W, 0, HAL_LCD_W - SB_W, HDR_H, TH_HEADER_BG);
    gfx_fill(SB_W, HDR_H, HAL_LCD_W - SB_W, 2, TH_ACCENT);
    gfx_fill(SB_W, HDR_H + 2, HAL_LCD_W - SB_W, BAR_Y - HDR_H - 2, TH_BG);
    gfx_fill(SB_W, BAR_Y, HAL_LCD_W - SB_W, 1, TH_SEPARATOR);
    gfx_fill(SB_W, BAR_Y + 1, HAL_LCD_W - SB_W, HAL_LCD_H - BAR_Y - 1, TH_HEADER_BG);
    row_icon(0, IC_CAPACITY, TH_DISCHARGING);
    row_icon(1, IC_CLOCK, TH_ACCENT);
    row_icon(2, IC_WAVE, TH_ACTIVATE);
    row_icon(3, IC_THERMO, TH_CHARGING);
    gfx_text(236 - 5 * 7, BAR_Y + 5, "input", F_SMALL, TH_DIM, TH_HEADER_BG);
    gfx_fill(PX, BAR_Y + 8, 16, 16, TH_WARN);
    gfx_icon(PX + 2, BAR_Y + 10, IC_PLUG, ICON12_N, 1, TH_HEADER_BG, TH_WARN);
    memset(s_tsig, 0, sizeof s_tsig);
    s_marker = -1;
    s_graph_look = 0;
}

static void graph_message(const char *a, const char *b)
{
    gfx_fill(GX, GY, GW, GH, TH_CHART_BG);
    gfx_text(GX + (GW - gfx_text_w(a, F_INFO)) / 2, GY + GH / 2 - 16, a, F_INFO, TH_DIM, TH_CHART_BG);
    if (b) gfx_text(GX + (GW - gfx_text_w(b, F_SMALL)) / 2, GY + GH / 2 + 4, b, F_SMALL, TH_DIM, TH_CHART_BG);
}

static void graph(int g, const pb_slot_t *s)
{
    static uint16_t col[GH];
    const hist_t *h = hist_get(g);
    uint16_t line = slot_color(s), fillc = gfx_blend(line, TH_CHART_BG, 100);
    uint32_t vmin = 0xFFFF, vmax = 0, lo, hi, range;
    int prev_y = -1;

    if (s->valid && s->presence != PB_PRESENT && PB_FAULT_ACTIVE(s->fault)) {
        graph_message(slot_fault_text(s->fault), "slot off, then retried");
        return;
    }
    if (!s->valid || s->presence != PB_PRESENT) {
        graph_message(s->valid ? "No battery" : "No power board", s->valid ? 0 : "searching...");
        return;
    }
    if (h->n < 2) {
        graph_message(slot_is_running(s->state) ? "Recording..." : "No curve recorded", 0);
        return;
    }
    for (int i = 0; i < h->n; i++) {
        if (h->mv[i] < vmin) vmin = h->mv[i];
        if (h->mv[i] > vmax) vmax = h->mv[i];
    }
    /* a flat curve stays flat: at least 400 mV, so the small bump and sag of a
     * Ni cell in the first minute of a charge (about 20-30 mV) stays small */
    range = vmax - vmin < 400u ? 400u : vmax - vmin;
    lo = vmin > range / 6u ? vmin - range / 6u : 0u;
    hi = vmax + range / 6u;

    for (int x = 0; x < GW; x++) {
        /* position of this column among the samples, 1/16 sample steps: the
         * curve recorded so far spans the whole width */
        uint32_t pos = (uint32_t)x * (h->n - 1u) * 16u / (GW - 1);
        uint32_t i = pos / 16u, f = pos % 16u, v = h->mv[i];
        int y, y0, y1;
        if (f && i + 1u < h->n) v = (h->mv[i] * (16u - f) + h->mv[i + 1] * f) / 16u;
        y = GH - 1 - (int)((v - lo) * (uint32_t)(GH - 1) / (hi - lo));
        y0 = y1 = y;
        if (prev_y >= 0) {                           /* join steep steps */
            if (prev_y < y0) y0 = prev_y + 1;
            if (prev_y > y1) y1 = prev_y - 1;
        }
        for (int py = 0; py < GH; py++) {
            uint16_t c = (py % (GH / 4) == 0) ? TH_CHART_GRID : TH_CHART_BG;
            if (py >= y0 - 1 && py <= y1) c = line;
            else if (py > y1) c = fillc;
            col[py] = c;
        }
        hal_lcd_blit(GX + x, GY, 1, GH, col);
        prev_y = y;
    }
}

static void main_draw(uint32_t now)
{
    const pb_state_t *st = pb_state();
    const pb_slot_t *s = slot_at(s_sel);
    int board = s_sel / PB_SLOTS, online = st->board_count > 0;
    char b[40], b2[24];

    if (s_full) main_static();

    /* slot bar */
    for (int i = 0; i < PB_SLOTS; i++) {
        int g = board * PB_SLOTS + i;
        uint32_t sig = tile_sig(g, g == s_sel);
        if (sig != s_tsig[i]) {
            s_tsig[i] = sig;
            tile(3, i * 40 + 3, TILE, TILE, g, g == s_sel);
        }
    }
    if (s_marker != s_sel % PB_SLOTS) {
        if (s_marker >= 0) gfx_fill(38, s_marker * 40 + 3, 3, TILE, TH_HEADER_BG);
        s_marker = s_sel % PB_SLOTS;
        gfx_fill(38, s_marker * 40 + 3, 3, TILE, TH_FG);
    }

    /* header: battery type, operation status */
    {
        const char *status = online ? slot_status_text(s) : "Searching";
        pb_job_t jj;
        if (online && s->valid && s->presence == PB_PRESENT) {
            if (pb_job_rejected(s_sel)) status = "Refused";
            else if (pb_job_get(s_sel, &jj) && jj.task == PB_JOB_NONE &&
                     !slot_is_running(s->state) && !slot_is_done(s->state)) status = "Stopped";
        }
        uint16_t sc = online && s->valid && (s->presence == PB_PRESENT || slot_class(s) == SC_FAULT) ?
                      slot_color(s) : TH_DIM;
        const FontDef *sf = gfx_text_w(status, F_ROW) <= 108 ? F_ROW : F_INFO;
        field(FD_TYPE, PX, 5, 80, s->valid && s->presence == PB_PRESENT ? batt_type_name(s->type) : "--",
              F_ROW, TH_FG, TH_HEADER_BG, ALIGN_LEFT);
        if (field_changed(FD_STATUS, status, (uint32_t)sc << 8 ^ sf->width)) {
            gfx_fill(PX + 82, 5, 236 - PX - 82, F_ROW->height, TH_HEADER_BG);
            gfx_field(PX + 82, 5 + (F_ROW->height - sf->height) / 2, 236 - PX - 82, status, sf, sc,
                      TH_HEADER_BG, ALIGN_RIGHT);
        }
    }

    /* the four value rows */
    if (s->valid && s->presence == PB_PRESENT) {
        unsigned long t = s->time_s;
        if (s->state == PB_ST_CHARGE_DONE)
            snprintf(b, sizeof b, "%ldmAh / %s", (long)s->cap_mah, slot_class(s) == SC_FAULT ? "Err" : "Full");
        else
            snprintf(b, sizeof b, "%ldmAh", (long)s->cap_mah);
        field(FD_ROW0, PX + 22, ROW_Y0, 168, b, F_ROW, slot_class(s) == SC_FAULT ? TH_FAULT : TH_FG, TH_BG,
              ALIGN_LEFT);
        snprintf(b, sizeof b, "%02lu:%02lu:%02lu", t / 3600u, t / 60u % 60u, t % 60u);
        field(FD_ROW1, PX + 22, ROW_Y0 + ROW_DY, 168, b, F_ROW, TH_FG, TH_BG, ALIGN_LEFT);
        {
            /* rounded to 10 mA, not truncated: 199 mA reads 0.20 A */
            int ia = ((s->i_ma < 0 ? -s->i_ma : s->i_ma) + 5) / 10;
            fmt_mv(b2, sizeof b2, s->v_mv, 3);
            snprintf(b, sizeof b, "%s / %d.%02dA", b2, ia / 100, ia % 100);
        }
        field(FD_ROW2, PX + 22, ROW_Y0 + 2 * ROW_DY, 168, b, F_ROW, TH_FG, TH_BG, ALIGN_LEFT);
        if (s->r_mohm) snprintf(b, sizeof b, "%um" GLYPH_OHM " / %d" GLYPH_DEGREE "C", s->r_mohm, s->temp_slot);
        else           snprintf(b, sizeof b, "--m" GLYPH_OHM " / %d" GLYPH_DEGREE "C", s->temp_slot);
        field(FD_ROW3, PX + 22, ROW_Y0 + 3 * ROW_DY, 168, b, F_ROW, TH_FG, TH_BG, ALIGN_LEFT);
        pb_job_t jt;
        if ((s->state == PB_ST_TGT || s->state == PB_ST_TGT_HOLD) && pb_job_get(s_sel, &jt) &&
            jt.task == PB_TASK_TARGET) {
            /* a target job: its voltage; the capacity row is the net charge since the start */
            fmt_mv(b2, sizeof b2, jt.tgt_mv, 3);
            snprintf(b, sizeof b, "Target %s", b2);
            field(FD_INFO, PX, INFO_Y, GW, b, F_INFO, TH_DIM, TH_BG, ALIGN_LEFT);
        } else if (s->cyc_total && (slot_is_running(s->state) || s->state == PB_ST_CYC_DONE)) {
            /* a cycle job: its progress and the capacity of the last discharge */
            int k = snprintf(b, sizeof b, "Cycle %u/%u", s->cyc_n, s->cyc_total);
            if (s->cyc_dis_mah) {
                snprintf(b + k, sizeof b - (size_t)k, " dis %umAh", s->cyc_dis_mah);
                if ((int)strlen(b) > GW / F_INFO->width)           /* too long: without "Cycle " */
                    snprintf(b, sizeof b, "%u/%u dis %umAh", s->cyc_n, s->cyc_total, s->cyc_dis_mah);
            }
            field(FD_INFO, PX, INFO_Y, GW, b, F_INFO, TH_DIM, TH_BG, ALIGN_LEFT);
        } else {
            snprintf(b, sizeof b, "%u.%02uWh %u.%02uW PCB %d" GLYPH_DEGREE "C",
                     s->e_mwh / 1000u, s->e_mwh % 1000u / 10u, s->p_mw / 1000u, s->p_mw % 1000u / 10u,
                     s->temp_board);
            field(FD_INFO, PX, INFO_Y, GW, b, F_INFO, TH_DIM, TH_BG, ALIGN_LEFT);
        }
    } else {
        field(FD_ROW0, PX + 22, ROW_Y0, 168, "--", F_ROW, TH_DIM, TH_BG, ALIGN_LEFT);
        field(FD_ROW1, PX + 22, ROW_Y0 + ROW_DY, 168, "--:--:--", F_ROW, TH_DIM, TH_BG, ALIGN_LEFT);
        field(FD_ROW2, PX + 22, ROW_Y0 + 2 * ROW_DY, 168, "--", F_ROW, TH_DIM, TH_BG, ALIGN_LEFT);
        field(FD_ROW3, PX + 22, ROW_Y0 + 3 * ROW_DY, 168, "--", F_ROW, TH_DIM, TH_BG, ALIGN_LEFT);
        pb_job_t jj;
        if (online && pb_job_get(s_sel, &jj))      /* the slot's own job */
            snprintf(b, sizeof b, "%s, %s", jj.task == PB_JOB_NONE ? "Stopped" : sj_task_name(jj.task),
                     batt_type_name(jj.type));
        else if (online) snprintf(b, sizeof b, "Board %d  slot %d", board + 1, s_sel % PB_SLOTS + 1);
        else        snprintf(b, sizeof b, "Power board not found");
        field(FD_INFO, PX, INFO_Y, GW, b, F_INFO, TH_DIM, TH_BG, ALIGN_LEFT);
    }

    /* voltage curve: at once when the slot or its state changes, new samples at most once a second */
    {
        const hist_t *h = hist_get(s_sel);
        uint32_t look = (uint32_t)s_sel | (uint32_t)slot_class(s) << 8 | (uint32_t)slot_color(s) << 12 |
                        (online ? 1u << 28 : 0u) | 1u << 29;
        if (s_full || look != s_graph_look || (h->gen != s_graph_gen && now - s_graph_at >= 1000u)) {
            s_graph_look = look;
            s_graph_gen = h->gen;
            s_graph_at = now;
            graph(s_sel, s);
        }
    }

    /* input voltage and power limit; input power used */
    {
        uint32_t pin = 0;
        fmt_mv(b2, sizeof b2, app_vin_mv(), 1);
        snprintf(b, sizeof b, "%s / %luW", b2, (unsigned long)(app_input_limit_mw() / 1000u));
        field(FD_VIN, PX + 22, BAR_Y + 7, 122, b, F_ROW, TH_FG, TH_HEADER_BG, ALIGN_LEFT);
        for (int g = 0; g < st->board_count * PB_SLOTS; g++)
            if (slot_at(g)->valid && slot_at(g)->presence == PB_PRESENT) pin += slot_at(g)->pin_mw;
        snprintf(b, sizeof b, "%lu.%luW", (unsigned long)(pin / 1000u), (unsigned long)(pin % 1000u / 100u));
        field(FD_PIN, 236 - 6 * 7, BAR_Y + 17, 6 * 7, online ? b : "--", F_SMALL, TH_FG, TH_HEADER_BG, ALIGN_RIGHT);
    }
}

/* ---- overview (N16/N24 "Overview of channel state") --------------------- */
/* Built only with -D UI_CHANNEL_OVERVIEW: without it there is no overview
 * screen and no "Channel overview" item in the settings. */
#ifdef UI_CHANNEL_OVERVIEW
/* Four tiles per row as in the manual; with fewer boards the tiles get taller. */
#define OV_PITCH_X 60
#define OV_TW      44
#define OV_BAR_Y   300

static uint32_t s_osig[HIST_SLOTS];
static int      s_ocur_drawn = -1;
static int      s_ov_py, s_ov_th, s_ov_y0;

static void ov_layout(int n)
{
    int rows = (n + 3) / 4;
    s_ov_py = OV_BAR_Y / rows;
    if (s_ov_py > 72) s_ov_py = 72;
    s_ov_th = s_ov_py - 20;
    s_ov_y0 = (OV_BAR_Y - rows * s_ov_py) / 2 + 4;
}

static int ov_x(int g) { return (g % 4) * OV_PITCH_X + 8; }
static int ov_y(int g) { return s_ov_y0 + (g / 4) * s_ov_py; }

static void ov_frame(int g, uint16_t c)
{
    gfx_frame(ov_x(g) - 4, ov_y(g) - 4, OV_TW + 8, s_ov_th + 8, 2, c);
}

static void overview_draw(void)
{
    static int drawn_n;
    char b[32], b2[16];
    int n = n_slots();
    if (n != drawn_n && !s_full) { s_full = 1; invalidate(); }
    if (s_full) {
        drawn_n = n;
        ov_layout(n);
        gfx_fill(0, 0, HAL_LCD_W, OV_BAR_Y, TH_BG);
        gfx_fill(0, OV_BAR_Y, HAL_LCD_W, HAL_LCD_H - OV_BAR_Y, TH_HEADER_BG);
        memset(s_osig, 0, sizeof s_osig);
        s_ocur_drawn = -1;
        for (int g = 0; g < n; g++) {
            snprintf(b, sizeof b, "%02d", g + 1);
            gfx_text(ov_x(g) + (OV_TW - gfx_text_w(b, F_SMALL)) / 2, ov_y(g) + s_ov_th + 6, b, F_SMALL,
                     TH_FG, TH_BG);
        }
    }
    if (s_cursor >= n) s_cursor = n - 1;
    for (int g = 0; g < n; g++) {
        uint32_t sig = tile_sig(g, 0);
        if (sig != s_osig[g]) {
            s_osig[g] = sig;
            tile(ov_x(g), ov_y(g), OV_TW, s_ov_th, g, 0);
        }
    }
    if (s_ocur_drawn != s_cursor) {
        if (s_ocur_drawn >= 0) ov_frame(s_ocur_drawn, TH_BG);
        s_ocur_drawn = s_cursor;
        ov_frame(s_cursor, TH_FG);
    }
    fmt_mv(b2, sizeof b2, app_vin_mv(), 1);
    snprintf(b, sizeof b, "%s / %luW", b2, (unsigned long)(app_input_limit_mw() / 1000u));
    field(0, 8, OV_BAR_Y + 3, 120, b, F_INFO, TH_FG, TH_HEADER_BG, ALIGN_LEFT);
    snprintf(b, sizeof b, "%d board%s", pb_state()->board_count, pb_state()->board_count == 1 ? "" : "s");
    field(1, 132, OV_BAR_Y + 3, 100, b, F_INFO, TH_DIM, TH_HEADER_BG, ALIGN_RIGHT);
}
#endif /* UI_CHANNEL_OVERVIEW */

/* ---- settings ------------------------------------------------------------- */
#define MHDR_H  34
#define MROW_Y0 36
#define MROW_H  40

static const char *const MENU_NAMES[MI_COUNT] = {
    "Link slots", "Channel overview", "Input Power Limit", "Backlight", "Buzzer", "Language", "Self Check",
    "About", "Power board update", "Reboot to bootloader", "Back",
};
static const char *const *const MENU_ICONS[MI_COUNT] = {
    IC_PLUG, IC_GRID, IC_POWER, IC_SUN, IC_SPEAKER, IC_LANG, IC_SEARCH, IC_ABOUT, IC_REBOOT, IC_REBOOT, IC_BACK,
};

/* Icons of the linked job's rows, by sj_row_t */
static const char *const *job_row_icon(int row)
{
    switch (row) {
    case SJ_TASK:  return IC_TASK;
    case SJ_TYPE:  return IC_BATTERY;
    case SJ_DV:    return IC_WAVE;
    case SJ_CAP:   return IC_CAPACITY;
    case SJ_CYCLES: return IC_TASK;
    case SJ_REST_CHG: case SJ_REST_DIS: return IC_CLOCK;
    case SJ_TGT_V: return IC_WAVE;
    default:       return IC_BOLT;
    }
}

static int menu_is_job(int item) { return (item & (int)MI_JOB) != 0; }
static int menu_cur_item(void)   { return s_mcur < s_mn ? s_mitem[s_mcur] : -1; }

/* The linked job as the menu shows it: the working copy while a row of it is edited */
static const pb_job_t *menu_job(void)
{
    return s_editing && menu_is_job(menu_cur_item()) ? &s_mjob : &g_set.job;
}

/* Rebuild the list of visible items. The cursor stays on the same item if it
 * is still there; a row that went away leaves it at the same position. */
static void menu_update(void)
{
    uint8_t item[MENU_MAX], rows[SJ_ROW_COUNT];
    int n = 0, same, cur = menu_cur_item(), found = 0;

    item[n++] = MI_LINK;
    if (settings_linked()) {
        int r = sj_menu_rows(menu_job(), settings_d4_only(), rows);
        for (int i = 0; i < r; i++) item[n++] = (uint8_t)(MI_JOB | rows[i]);
    }
    for (int k = MI_OVERVIEW; k < MI_COUNT; k++) {
#ifndef UI_CHANNEL_OVERVIEW
        if (k == MI_OVERVIEW) continue;
#endif
        item[n++] = (uint8_t)k;
    }

    same = n == s_mn;
    for (int i = 0; same && i < n; i++) if (item[i] != s_mitem[i]) same = 0;
    if (same) return;
    memcpy(s_mitem, item, (size_t)n);
    s_mn = n;
    for (int i = 0; i < n; i++) if (item[i] == cur) { s_mcur = i; found = 1; }
    if (!found && s_mcur >= n) s_mcur = n - 1;
    s_mdrawn_top = -1;
    s_dirty = 1;
}

/* Option list of an editable item, NULL for the others */
static const option_t *menu_options(int item, int *count, uint8_t **val)
{
    switch (item) {
    case MI_LINK:      *count = N_ON_OFF;       *val = &g_set.link;        return ON_OFF;
    case MI_LIMIT:     *count = N_POWER_LIMITS; *val = &g_set.power_limit; return POWER_LIMITS;
    case MI_BACKLIGHT: *count = N_BACKLIGHTS;   *val = &g_set.backlight;   return BACKLIGHTS;
    case MI_BUZZER:    *count = N_BUZZERS;      *val = &g_set.buzzer;      return BUZZERS;
    case MI_LANGUAGE:  *count = N_LANGUAGES;    *val = &g_set.language;    return LANGUAGES;
    default:           *count = 0;              *val = 0;                  return 0;
    }
}

static void menu_value(int item, char *b, size_t n)
{
    int count;
    uint8_t *val;
    const option_t *o = menu_options(item, &count, &val);
    int v = (s_editing && item == menu_cur_item()) ? s_edit_val : (o ? *val : 0);
    if (menu_is_job(item)) { sj_row_value(menu_job(), item & 0x7F, b, n); return; }
    if (item == MI_PBUPDATE) {
        char ver[20];
        if (!pb_image()) { snprintf(b, n, "No image in this build"); return; }
        fmt_version(ver, sizeof ver, pb_image()->version);
        snprintf(b, n, "Image %s", ver);
        return;
    }
    if (item == MI_OVERVIEW) { snprintf(b, n, "All slots"); return; }
    if (!o) { snprintf(b, n, "..."); return; }
    if (item == MI_LINK && settings_link_forced()) {         /* a stock power board: cannot be unlinked */
        snprintf(b, n, "On (stock PB)");
        return;
    }
    if (item == MI_LIMIT && o[v].value == 0) {
        snprintf(b, n, "Auto (%luW now)", (unsigned long)(app_input_limit_mw() / 1000u));
        return;
    }
    snprintf(b, n, "%s", o[v].name);
}

static void menu_row(int r)
{
    int idx = s_mtop + r, y = MROW_Y0 + r * MROW_H;
    int item = idx < s_mn ? s_mitem[idx] : -1;
    int sel = idx == s_mcur;
    uint16_t bg = sel ? TH_SELECTED : TH_BG;
    char b[40];

    gfx_fill(0, y, 232, MROW_H - 1, bg);
    gfx_fill(0, y + MROW_H - 1, 232, 1, TH_SEPARATOR);
    const char *name;
    if (item < 0) return;
    name = menu_is_job(item) ? sj_row_name(item & 0x7F) : MENU_NAMES[item];
    if (sel) gfx_fill(0, y, 4, MROW_H - 1, TH_ACCENT);
    gfx_icon(12, y + 5, menu_is_job(item) ? job_row_icon(item & 0x7F) : MENU_ICONS[item], ICON12_N, 1,
             sel ? TH_FG : TH_DIM, bg);
    {
        const FontDef *nf = gfx_text_w(name, F_ROW) <= 232 - 34 ? F_ROW : F_INFO;
        gfx_text(34, y + 2 + (F_ROW->height - nf->height) / 2, name, nf, TH_FG, bg);
    }
    menu_value(item, b, sizeof b);
    if (s_editing && sel) {
        char e[44];
        snprintf(e, sizeof e, "< %s >", b);
        gfx_field(34, y + 22, 150, e, F_INFO, TH_ACCENT, bg, ALIGN_LEFT);
        gfx_field(186, y + 25, 42, "OK:FN", F_SMALL, TH_DIM, bg, ALIGN_RIGHT);
    } else {
        gfx_field(34, y + 22, 194, b, F_INFO, TH_DIM, bg, ALIGN_LEFT);
    }
}

static void menu_scrollbar(void)
{
    int track = MENU_ROWS * MROW_H - 8, th = track * MENU_ROWS / s_mn;
    int ty = MROW_Y0 + 4 + (s_mn > MENU_ROWS ? (track - th) * s_mtop / (s_mn - MENU_ROWS) : 0);
    gfx_fill(232, MROW_Y0, 8, MENU_ROWS * MROW_H, TH_BG);
    gfx_fill(234, MROW_Y0 + 4, 4, track, TH_SEPARATOR);
    gfx_fill(234, ty, 4, th, TH_ACCENT);
}

static void page_header(const char *title, const char *const *icon)
{
    gfx_fill(0, 0, HAL_LCD_W, MHDR_H - 2, TH_HEADER_BG);
    gfx_fill(0, MHDR_H - 2, HAL_LCD_W, 2, TH_ACCENT);
    if (icon) gfx_icon(10, 10, icon, ICON12_N, 1, TH_FG, TH_HEADER_BG);
    gfx_text(icon ? 30 : 10, 3, title, F_TITLE, TH_FG, TH_HEADER_BG);
}

static void menu_draw(void)
{
    menu_update();
    if (s_full) {
        page_header("Settings", IC_GRID);
        gfx_fill(0, MROW_Y0 + MENU_ROWS * MROW_H, HAL_LCD_W, HAL_LCD_H - MROW_Y0 - MENU_ROWS * MROW_H, TH_BG);
        s_mdrawn_top = -1;
    }
    if (s_mcur < s_mtop) s_mtop = s_mcur;
    if (s_mcur >= s_mtop + MENU_ROWS) s_mtop = s_mcur - MENU_ROWS + 1;
    if (s_mdrawn_top != s_mtop) {
        for (int r = 0; r < MENU_ROWS; r++) menu_row(r);
        menu_scrollbar();
    } else if (s_mdrawn_cur != s_mcur) {
        menu_row(s_mdrawn_cur - s_mtop);
        menu_row(s_mcur - s_mtop);
    } else if (s_dirty) {
        menu_row(s_mcur - s_mtop);
    } else {
        /* the limit item shows the live value */
        for (int r = 0; r < MENU_ROWS && s_mtop + r < s_mn; r++)
            if (s_mitem[s_mtop + r] == MI_LIMIT) {
                char b[40];
                menu_value(MI_LIMIT, b, sizeof b);
                if (field_changed(0, b, 0)) menu_row(r);
            }
    }
    s_mdrawn_top = s_mtop;
    s_mdrawn_cur = s_mcur;
}

/* Commit of a value of the linked job. A change of task or type restarts
 * the slots (start flag). Any other change goes without the start flag: a
 * running job takes new currents at once, the other values are stored by the
 * power boards for the slots' next job (D6 without start, see
 * power_fw/README.md). */
static void menu_commit_job(void)
{
    pb_job_t old = g_set.job;
    int start;
    g_set.job = s_mjob;
    sj_finish(&g_set.job);
    settings_save();
    s_editing = 0;
    start = old.task != g_set.job.task || old.type != g_set.job.type;
    if (start) settings_apply_linked(1);
    else       settings_link_sync();
    s_dirty = 1;
}

static void menu_commit(void)
{
    int count;
    uint8_t *val;
    if (menu_is_job(menu_cur_item())) { menu_commit_job(); return; }
    if (!menu_options(menu_cur_item(), &count, &val)) return;
    {
        int was_linked = g_set.link;
        *val = s_edit_val;
        /* Switched on: every slot gets the linked job, nobody is restarted.
         * Switched off: nothing is sent, the slots keep the job they have,
         * stored as their own jobs. */
        if (menu_cur_item() == MI_LINK && !g_set.link && was_linked) settings_save_slot_jobs();
        else settings_save();
        if (menu_cur_item() == MI_LINK && g_set.link && !was_linked) settings_apply_linked(0);
    }
    s_editing = 0;
    s_dirty = 1;
}

static void menu_activate(void)
{
    int count, item = menu_cur_item();
    uint8_t *val;
    if (item < 0) return;
    if (menu_is_job(item)) {
        s_mjob = g_set.job;
        s_editing = 1;
        s_dirty = 1;
        return;
    }
    if (menu_options(item, &count, &val)) {
        if (item == MI_LINK && settings_link_forced()) { beep(2); return; }
        s_editing = 1;
        s_edit_val = *val;
        s_dirty = 1;
        return;
    }
    switch (item) {
#ifdef UI_CHANNEL_OVERVIEW
    case MI_OVERVIEW:  s_cursor = s_sel; go(SCR_OVERVIEW); break;
#endif
    case MI_SELFCHECK: go(SCR_SELFCHECK); break;
    case MI_ABOUT:     go(SCR_ABOUT); break;
    case MI_REBOOT:    s_confirm_btn = 0; go(SCR_CONFIRM); break;
    case MI_PBUPDATE:
        if (!pb_image() || !pb_state()->board_count) { beep(2); break; }
        s_confirm_btn = 0;
        go(SCR_PBCONFIRM);
        break;
    default:           go(SCR_MAIN); break;
    }
}

static void footer(const char *s)
{
    gfx_fill(0, HAL_LCD_H - 22, HAL_LCD_W, 22, TH_HEADER_BG);
    gfx_text((HAL_LCD_W - gfx_text_w(s, F_SMALL)) / 2, HAL_LCD_H - 16, s, F_SMALL, TH_DIM, TH_HEADER_BG);
}

/* ---- slot job (FUNC on a slot) ------------------------------------------- */
#define JINFO_Y 38
#define JROW_Y0 58
#define JROW_H  26
#define JVAL_X  112
#define JVAL_W  (HAL_LCD_W - 6 - JVAL_X)
#define JROWS   9                /* rows on screen; a Cycle job has more: the list scrolls */

static void job_open(int g)
{
    s_jslot = g;
    sj_init(&s_jd, g);
    s_jn = sj_rows(&s_jd, s_jrows);
    s_jcur = 0;
    s_jtop = 0;
    go(SCR_JOB);
    s_jedit = 0;
}

/* The rows change with the task and type: keep the cursor on the same row. */
static void job_relayout(int row)
{
    s_jn = sj_rows(&s_jd, s_jrows);
    s_jcur = 0;
    for (int i = 0; i < s_jn; i++) if (s_jrows[i] == row) s_jcur = i;
}

/* Screen row i shows job row s_jtop + i */
static void job_row(int i)
{
    int k = s_jtop + i, row = k < s_jn ? s_jrows[k] : -1, y = JROW_Y0 + i * JROW_H, sel = k == s_jcur;
    uint16_t bg = sel ? TH_SELECTED : TH_BG;
    char v[24], e[32];
    const char *t;
    const FontDef *f;

    gfx_fill(0, y, HAL_LCD_W, JROW_H - 1, bg);
    gfx_fill(0, y + JROW_H - 1, HAL_LCD_W, 1, TH_SEPARATOR);
    if (row < 0) return;
    if (sel) gfx_fill(0, y, 4, JROW_H - 1, TH_ACCENT);
    if (row == SJ_START || row == SJ_BACK) {
        t = row == SJ_BACK ? "Back" : s_jd.task == PB_JOB_NONE ? "Apply" : "Start";
        gfx_text((HAL_LCD_W - gfx_text_w(t, F_ROW)) / 2, y + (JROW_H - 1 - F_ROW->height) / 2, t, F_ROW,
                 row == SJ_START ? TH_CHARGING : TH_FG, bg);
        return;
    }
    gfx_text(12, y + (JROW_H - 1 - F_INFO->height) / 2, sj_row_name(row), F_INFO, sel ? TH_FG : TH_DIM, bg);
    sj_row_value(&s_jd, row, v, sizeof v);
    t = v;
    if (s_jedit && sel) {                        /* "< value >" when it fits */
        snprintf(e, sizeof e, "< %s >", v);
        if (gfx_text_w(e, F_ROW) <= JVAL_W) t = e;
    }
    f = gfx_text_w(t, F_ROW) <= JVAL_W ? F_ROW : F_INFO;
    gfx_field(JVAL_X, y + (JROW_H - 1 - f->height) / 2, JVAL_W, t, f, s_jedit && sel ? TH_ACCENT : TH_FG, bg,
              ALIGN_RIGHT);
}

static void job_draw(void)
{
    const pb_slot_t *s = slot_at(s_jslot);
    char b[40];
    const char *foot = s_jedit ? "UP/DOWN: change  FUNC: OK" : "UP/DOWN: move  FUNC: select";
    if (s_full) {
        snprintf(b, sizeof b, "Slot %02d", s_jslot + 1);
        page_header(b, IC_TASK);
        gfx_fill(0, MHDR_H, HAL_LCD_W, HAL_LCD_H - MHDR_H - 22, TH_BG);
    }
    if (field_changed(1, foot, 0)) footer(foot);
    if (s->valid && s->presence == PB_PRESENT)
        snprintf(b, sizeof b, "Now: %s, %s", batt_type_name(s->type), slot_status_text(s));
    else
        snprintf(b, sizeof b, "Now: %s", s->valid ? "no battery" : "--");
    field(2, 12, JINFO_Y, HAL_LCD_W - 24, b, F_INFO, TH_DIM, TH_BG, ALIGN_LEFT);
    if (s_jcur < s_jtop) s_jtop = s_jcur;
    if (s_jcur >= s_jtop + JROWS) s_jtop = s_jcur - JROWS + 1;
    if (s_jtop > 0 && s_jtop > s_jn - JROWS) s_jtop = s_jn > JROWS ? s_jn - JROWS : 0;
    if (s_full || s_dirty)
        for (int i = 0; i < JROWS; i++) job_row(i);
}

/* ---- self check and about -------------------------------------------- */
#define LINE_Y0 44
#define LINE_DY 19

static void line(int id, int i, const char *label, const char *value, uint16_t vc)
{
    int y = LINE_Y0 + i * LINE_DY;
    field(id, 10, y, 9 * 8, label, F_INFO, TH_DIM, TH_BG, ALIGN_LEFT);
    field(id + 32, 10 + 9 * 9, y, 222 - 9 * 9, value, F_INFO, vc, TH_BG, ALIGN_LEFT);
}

static void selfcheck_draw(void)
{
    const pb_state_t *st = pb_state();
    char b[40], b2[16];
    int l = 0;
    if (s_full) {
        page_header("Self Check", IC_SEARCH);
        gfx_fill(0, MHDR_H, HAL_LCD_W, HAL_LCD_H - MHDR_H - 22, TH_BG);
        footer("FUNC: back");
    }
    fmt_mv(b2, sizeof b2, app_vin_mv(), 3);
    line(l, l, "Input", b2, TH_FG); l++;
    snprintf(b, sizeof b, "%lu W", (unsigned long)(app_input_limit_mw() / 1000u));
    line(l, l, "Limit", b, TH_FG); l++;
    snprintf(b, sizeof b, "%u mW/board", st->board_count ? app_budget_mw() : 0u);
    line(l, l, "Budget", b, TH_FG); l++;
    snprintf(b, sizeof b, "%u online", st->board_count);
    line(l, l, "Boards", b, st->board_count ? TH_CHARGING : TH_FAULT); l++;
    snprintf(b, sizeof b, "%lu ok, %lu lost", (unsigned long)st->frames_ok, (unsigned long)st->timeouts);
    line(l, l, "Link", b, st->timeouts ? TH_WARN : TH_FG); l++;
    for (int i = 0; i < PB_MAX_BOARDS; i++) {
        const pb_board_t *pb = &st->board[i];
        char name[12];
        snprintf(name, sizeof name, "Board %d", i + 1);
        if (i < st->board_count) {
            int tmax = -128;
            for (int k = 0; k < PB_SLOTS; k++)
                if (pb->slot[k].valid && pb->slot[k].temp_board > tmax) tmax = pb->slot[k].temp_board;
            fmt_board_fw(b2, sizeof b2, pb);
            snprintf(b, sizeof b, "fw %s", b2);
            line(l, l, name, b, pb->in_app ? TH_FG : TH_WARN); l++;
            if (tmax > -128) snprintf(b, sizeof b, "calib %s, %d" GLYPH_DEGREE "C", pb->calib_ok ? "OK" : "MISSING", tmax);
            else             snprintf(b, sizeof b, "calib %s", pb->calib_ok ? "OK" : "MISSING");
            line(l, l, "", b, pb->calib_ok ? TH_CHARGING : TH_FAULT); l++;
        } else {
            line(l, l, name, "-", TH_DIM); l++;
            line(l, l, "", "", TH_DIM); l++;
        }
    }
}

static void about_draw(void)
{
    if (!s_full) return;
    page_header("About", IC_ABOUT);
    gfx_fill(0, MHDR_H, HAL_LCD_W, HAL_LCD_H - MHDR_H - 22, TH_BG);
    footer("FUNC: back");
    gfx_text(10, 46, "conDUCKtor mini", F_ROW, TH_ACCENT, TH_BG);
    line(0 + 8, 2, "Screen", "firmware " APP_VERSION, TH_FG);
    line(1 + 8, 3, "Built", __DATE__, TH_FG);
    line(2 + 8, 4, "Model", "N8 compatible", TH_FG);
    line(3 + 8, 5, "Display", "240x320 ST7789", TH_FG);
    line(4 + 8, 6, "Link", "D0-D5 protocol", TH_FG);
    line(5 + 8, 7, "Font", "supErphoniX2", TH_FG);
    line(6 + 8, 8, "Theme", "conDUCKtor", TH_FG);
    {
        char b[20] = "none";
        if (pb_image()) fmt_version(b, sizeof b, pb_image()->version);
        line(8 + 8, 9, "PB image", b, pb_image() ? TH_FG : TH_DIM);
    }
    line(7 + 8, 10, "Settings", "kept in RAM", TH_DIM);
}

/* ---- reboot / power board update confirm --------------------------------- */
static void confirm_button(int i)
{
    const char *const names[2] = { "Cancel", s_scr == SCR_PBCONFIRM ? "Update" : "Reboot" };
    int x = i ? 128 : 16, y = 236, w = 96, h = 40, sel = s_confirm_btn == i;
    uint16_t bg = sel ? (i ? TH_FAULT : TH_ACCENT) : TH_BUTTON_BG, fg = sel ? TH_HEADER_BG : TH_FG;
    gfx_fill(x, y, w, h, bg);
    gfx_text(x + (w - gfx_text_w(names[i], F_ROW)) / 2, y + (h - F_ROW->height) / 2, names[i], F_ROW, fg, bg);
}

static void confirm_draw(void)
{
    if (s_full) {
        static const char *const text[] = {
            "The screen board restarts", "into the vendor bootloader", "to take a firmware update.",
            "", "The power boards are not", "polled until it is back.",
        };
        page_header("Bootloader", IC_REBOOT);
        gfx_fill(0, MHDR_H, HAL_LCD_W, HAL_LCD_H - MHDR_H - 22, TH_BG);
        gfx_text((HAL_LCD_W - gfx_text_w("Reboot to", F_ROW)) / 2, 52, "Reboot to", F_ROW, TH_FG, TH_BG);
        gfx_text((HAL_LCD_W - gfx_text_w("bootloader?", F_ROW)) / 2, 74, "bootloader?", F_ROW, TH_FG, TH_BG);
        for (unsigned i = 0; i < sizeof text / sizeof text[0]; i++)
            gfx_text((HAL_LCD_W - gfx_text_w(text[i], F_INFO)) / 2, 112 + (int)i * 18, text[i], F_INFO,
                     TH_DIM, TH_BG);
        footer("UP/DOWN: choose  FUNC: do it");
    }
    if (s_full || s_dirty) { confirm_button(0); confirm_button(1); }
}

static void center(int y, const char *s, const FontDef *f, uint16_t fg)
{
    gfx_text((HAL_LCD_W - gfx_text_w(s, f)) / 2, y, s, f, fg, TH_BG);
}

static void pbconfirm_draw(void)
{
    const pb_state_t *st = pb_state();
    char b[24], name[12];
    if (s_full) {
        page_header("Power boards", IC_REBOOT);
        gfx_fill(0, MHDR_H, HAL_LCD_W, HAL_LCD_H - MHDR_H - 22, TH_BG);
        center(46, "Update power boards?", F_ROW, TH_FG);
        center(168, "Running jobs stop.", F_INFO, TH_WARN);
        center(186, "Do not switch off", F_INFO, TH_WARN);
        center(204, "until it is done.", F_INFO, TH_WARN);
        footer("UP/DOWN: choose  FUNC: do it");
    }
    if (pb_image()) fmt_version(b, sizeof b, pb_image()->version);
    line(0, 2, "Image", pb_image() ? b : "none", TH_ACCENT);
    for (int i = 0; i < PB_MAX_BOARDS; i++) {
        snprintf(name, sizeof name, "Board %d", i + 1);
        if (i < st->board_count) fmt_board_fw(b, sizeof b, &st->board[i]);
        line(1 + i, 3 + i, i < st->board_count ? name : "", i < st->board_count ? b : "", TH_FG);
    }
    if (s_full || s_dirty) { confirm_button(0); confirm_button(1); }
}

/* Progress of the power board update. Shown by itself while an update runs
 * (also one started without the menu); keys do nothing until it ends. */
static void pbupdate_draw(void)
{
    const pb_update_t *u = &pb_state()->update;
    int running = pb_update_running();
    int pct = u->phase == PB_UPD_WRITE ? (u->total ? u->done * 100 / u->total : 0)
            : (u->phase >= PB_UPD_VERIFY && u->phase <= PB_UPD_DONE) ? 100 : 0;
    uint16_t pc = u->phase == PB_UPD_FAILED ? TH_FAULT : u->phase == PB_UPD_DONE ? TH_CHARGING : TH_FG;
    const char *foot = running ? "Please wait" : u->phase == PB_UPD_FAILED ? "FUNC: retry  hold FUNC: back"
                                                                            : "FUNC: continue";
    char b[40], v[20];

    if (s_full) {
        page_header("Power boards", IC_REBOOT);
        gfx_fill(0, MHDR_H, HAL_LCD_W, HAL_LCD_H - MHDR_H - 22, TH_BG);
        gfx_frame(10, 82, 220, 18, 1, TH_SEPARATOR);
    }
    if (field_changed(20, foot, 0)) footer(foot);
    field(0, 10, 48, 220, pb_update_phase_name(u->phase), F_ROW, pc, TH_BG, ALIGN_LEFT);
    if (field_changed(1, "", (uint32_t)pct + 1u + ((uint32_t)pc << 8))) {
        int w = 216 * pct / 100;
        gfx_fill(12, 84, w, 14, pc);
        gfx_fill(12 + w, 84, 216 - w, 14, TH_BG);
    }
    snprintf(b, sizeof b, "%d%%", pct);
    field(2, 10, 104, 220, b, F_INFO, TH_DIM, TH_BG, ALIGN_RIGHT);

    if (pb_image()) fmt_version(v, sizeof v, pb_image()->version);
    line(10, 5, "Image", pb_image() ? v : "none", TH_FG);
    snprintf(b, sizeof b, "%u", u->boards ? u->boards : pb_state()->board_count);
    line(11, 6, "Boards", b, TH_FG);
    snprintf(b, sizeof b, "%u of %u%s", u->attempt, PB_UPD_ATTEMPTS, u->automatic ? " (auto)" : "");
    line(12, 7, "Attempt", b, TH_FG);
    /* the error of the last failed run; after a successful retry it is history */
    line(13, 8, !u->error ? "" : u->phase == PB_UPD_DONE ? "Retried" : "Error",
         u->error ? pb_update_error_name(u->error) : "", u->phase == PB_UPD_FAILED ? TH_FAULT : TH_WARN);
    field(3, 10, 214, 220, running ? "Do not switch off" : u->phase == PB_UPD_DONE ? "Boards restarted" : "",
          F_ROW, running ? TH_WARN : TH_DIM, TH_BG, ALIGN_CENTER);

    /* Link diagnostics on failure: what came back from the boards since the
     * update started, the last frame for us and the last raw bytes. */
    if (u->phase == PB_UPD_FAILED) {
        const pb_state_t *st = pb_state();
        const uint8_t *r = st->last_rx, *t = st->rx_tail;
        snprintf(b, sizeof b, "%luB %lufr", (unsigned long)(st->rx_bytes - u->rx_bytes0),
                 (unsigned long)(st->rx_frames - u->rx_frames0));
        line(14, 10, "Rx", b, TH_DIM);
        if (st->rx_frames) snprintf(b, sizeof b, "%X>%X L%u %02X %02X", r[0], r[1], r[2], r[3], r[4]);
        else               snprintf(b, sizeof b, "none");
        line(15, 11, "Last", b, TH_DIM);
        snprintf(b, sizeof b, "raw %02X %02X %02X %02X %02X %02X %02X %02X",
                 t[0], t[1], t[2], t[3], t[4], t[5], t[6], t[7]);
        field(4, 10, 274, 220, b, F_SMALL, TH_DIM, TH_BG, ALIGN_LEFT);
    }
}

static void reboot_draw(void)
{
    if (!s_full) return;
    gfx_fill(0, 0, HAL_LCD_W, HAL_LCD_H, TH_BG);
    gfx_text((HAL_LCD_W - gfx_text_w("Rebooting...", F_ROW)) / 2, 140, "Rebooting...", F_ROW, TH_FG, TH_BG);
    gfx_text((HAL_LCD_W - gfx_text_w("bootloader mode", F_INFO)) / 2, 166, "bootloader mode", F_INFO, TH_DIM, TH_BG);
}

/* ---- keys ------------------------------------------------------------------ */
static int step_wrap(int v, int d, int n) { return ((v + d) % n + n) % n; }

/* UP/DOWN on the slots: the next slot. With UI_SKIP_EMPTY_SLOTS, the next slot
 * with a battery in, skipping empty ones; with no battery anywhere every slot
 * can still be selected. Without it, empty slots can be selected too, so a
 * job can be set before a battery goes in. */
static int step_slot(int v, int d)
{
    int n = n_slots();
#ifdef UI_SKIP_EMPTY_SLOTS
    for (int i = 1; i <= n; i++) {
        int g = step_wrap(v, d * i, n);
        if (slot_at(g)->valid && slot_at(g)->presence == PB_PRESENT) return g;
    }
#endif
    return step_wrap(v, d, n);
}

void ui_key(key_event_t ev)
{
    int up = ev.key == HAL_KEY_UP, down = ev.key == HAL_KEY_DOWN;
    int nav = (up || down) && (ev.kind == KEY_PRESS || ev.kind == KEY_REPEAT);
    int fshort = ev.key == HAL_KEY_FUNC && ev.kind == KEY_SHORT;
    int flong = ev.key == HAL_KEY_FUNC && ev.kind == KEY_LONG;
    int d = up ? -1 : 1;

    s_last_key = s_last_activity = hal_millis();
    if (s_standby) {                         /* the waking key does nothing else */
        s_standby = 0;
        return;
    }
    if (ev.kind != KEY_REPEAT) click();
    s_dirty = 1;

    switch (s_scr) {
    case SCR_MAIN:
        /* FUNC on a slot: with Link slots Off, its own job (power_fw boards).
         * Linked slots have no job of their own, and boards with the stock
         * firmware have no per-slot jobs: the overview, or two beeps when
         * it is not built in. */
        if (nav) s_sel = step_slot(s_sel, d);
        else if (fshort && !settings_linked() && pb_job_supported(s_sel)) job_open(s_sel);
#ifdef UI_CHANNEL_OVERVIEW
        else if (fshort) { s_cursor = s_sel; go(SCR_OVERVIEW); }
#else
        else if (fshort) beep(2);
#endif
        else if (flong) go(SCR_MENU);
        break;
#ifdef UI_CHANNEL_OVERVIEW
    case SCR_OVERVIEW:
        if (nav) s_cursor = step_slot(s_cursor, d);
        else if (fshort && !settings_linked() && pb_job_supported(s_cursor)) { s_sel = s_cursor; job_open(s_cursor); }
        else if (fshort) { s_sel = s_cursor; go(SCR_MAIN); }
        else if (flong) go(SCR_MENU);
        break;
#endif
    case SCR_JOB:
        if (s_jedit) {
            int row = s_jrows[s_jcur];
            if (nav) {
                unsigned ok = (pb_cycle_supported(s_jslot) ? SJ_OK_CYCLE : 0u) |
                              (pb_target_supported(s_jslot) ? SJ_OK_TARGET : 0u);
                sj_step(&s_jd, row, up ? 1 : -1, SJ_LIST_SLOT, ok);
                job_relayout(row);
            }
            else if (fshort) s_jedit = 0;
            else if (flong) { s_jd = s_jsave; s_jedit = 0; job_relayout(row); }
        } else if (nav) {
            s_jcur = step_wrap(s_jcur, d, s_jn);
        } else if (fshort) {
            int row = s_jrows[s_jcur];
            if (row == SJ_BACK) { s_sel = s_jslot; go(SCR_MAIN); }
            else if (row == SJ_START) {
                pb_job_t j = s_jd;
                sj_finish(&j);
                if (pb_job_start(s_jslot, &j)) {
                    settings_save_slot_job(s_jslot, &j);
                    beep(1);
                    s_sel = s_jslot;
                    go(SCR_MAIN);
                }
                else beep(2);
            } else {
                s_jsave = s_jd;
                s_jedit = 1;
            }
        } else if (flong) {
            s_sel = s_jslot;
            go(SCR_MAIN);
        }
        break;
    case SCR_MENU:
        menu_update();
        if (s_editing && menu_is_job(menu_cur_item())) {
            /* a row of the linked job: edit a working copy, the rows follow it */
            int row = menu_cur_item() & 0x7F;
            if (nav) { sj_step(&s_mjob, row, up ? 1 : -1, SJ_LIST_LINKED, settings_task_ok()); menu_update(); }
            else if (fshort) { menu_commit_job(); beep(1); }
            else if (flong) { s_editing = 0; menu_update(); }
        } else if (s_editing) {
            int count, item = menu_cur_item();
            uint8_t *val;
            menu_options(item, &count, &val);
            if (nav) {
                s_edit_val = (uint8_t)step_wrap(s_edit_val, d, count);
                if (item == MI_BACKLIGHT) s_backlight = 0xFF;      /* preview */
                if (item == MI_BUZZER && BUZZERS[s_edit_val].value) hal_beep(BUZZERS[s_edit_val].value);
            } else if (fshort) { menu_commit(); beep(1); }
            else if (flong) { s_editing = 0; s_backlight = 0xFF; }
        } else {
            if (nav) s_mcur = step_wrap(s_mcur, d, s_mn);
            else if (fshort) menu_activate();
            else if (flong) go(SCR_MAIN);
        }
        break;
    case SCR_SELFCHECK:
    case SCR_ABOUT:
        if (fshort || flong) go(SCR_MENU);
        break;
    case SCR_CONFIRM:
        if (nav) s_confirm_btn ^= 1u;
        else if (fshort) go(s_confirm_btn ? SCR_REBOOT : SCR_MENU);
        else if (flong) go(SCR_MENU);
        break;
    case SCR_PBCONFIRM:
        if (nav) s_confirm_btn ^= 1u;
        else if (fshort && !s_confirm_btn) go(SCR_MENU);
        else if (fshort) { if (pb_update_start()) go(SCR_PBUPDATE); else beep(2); }
        else if (flong) go(SCR_MENU);
        break;
    case SCR_PBUPDATE:
        if (pb_update_running()) break;                 /* no way out while it runs */
        if (pb_state()->update.phase == PB_UPD_FAILED && fshort) {
            if (pb_update_start()) go(SCR_PBUPDATE); else beep(2);
        } else if (fshort || flong) {
            go(SCR_MAIN);
        }
        break;
    default:
        break;
    }
}

/* ---- per-step housekeeping ----------------------------------------------- */
static void track_slots(int *running, int *done)
{
    int n = pb_state()->board_count * PB_SLOTS;
    *running = *done = 0;
    for (int g = 0; g < HIST_SLOTS; g++) {
        const pb_slot_t *s = slot_at(g);
        slot_class_t c = g < n ? slot_class(s) : SC_NONE, p = (slot_class_t)s_prev_class[g];
        hist_update(g, s);
        if (c == SC_RUN) (*running)++;
        if (c == SC_DONE || c == SC_FAULT) (*done)++;
        if (c == p) continue;
        s_prev_class[g] = (uint8_t)c;
        if (p == SC_EMPTY && (c == SC_WAIT || c == SC_RUN)) {          /* inserted */
            beep(1);
            s_last_activity = hal_millis();
            s_standby = 0;
            if (s_scr == SCR_MAIN) { s_sel = g; s_dirty = 1; }
        } else if (p == SC_RUN && (c == SC_DONE || c == SC_FAULT)) {   /* finished */
            beep(c == SC_FAULT ? 5 : 3);
        } else if (p == SC_WAIT && c == SC_FAULT) {                     /* ended at the start (high voltage) */
            beep(5);
        } else if (c == SC_EMPTY && p != SC_NONE) {                     /* removed */
            s_last_activity = hal_millis();
            s_standby = 0;
        }
    }
}

void ui_init(void)
{
    s_scr = SCR_MAIN;
    s_full = 1;
    s_sel = 0;
    s_mcur = s_mtop = 0;
    s_mn = 0;
    s_standby = 0;
    s_reboot_drawn = 0;
    s_upd_phase = PB_UPD_NONE;
    s_backlight = s_led = 0xFF;
    s_last_key = s_last_activity = s_last_refresh = hal_millis();
    memset(s_prev_class, SC_NONE, sizeof s_prev_class);
    hist_clear_all();
    invalidate();
}

void ui_step(void)
{
    uint32_t now = hal_millis();
    int running, done;
    uint8_t bl, led;

    track_slots(&running, &done);
    if (s_sel >= n_slots()) { s_sel = 0; s_dirty = 1; }

    /* beeps */
    if (s_beeps && (int32_t)(now - s_beep_at) >= 0) {
        hal_beep(s_beep_ms);
        s_beeps--;
        s_beep_at = now + s_beep_ms + 120u;
    }

    /* power board update: its screen comes up by itself (also for an update
     * started without the menu), the screen stays awake, the end beeps */
    if (pb_update_running()) {
        s_last_activity = now;
        s_standby = 0;
        if (s_scr != SCR_PBUPDATE) go(SCR_PBUPDATE);
    }
    if (pb_state()->update.phase != s_upd_phase) {
        s_upd_phase = pb_state()->update.phase;
        if (s_upd_phase == PB_UPD_DONE) beep(3);
        if (s_upd_phase == PB_UPD_FAILED) beep(5);
        s_dirty = 1;
    }

    /* timeouts and standby */
    if (s_scr >= SCR_MENU && s_scr <= SCR_PBCONFIRM && now - s_last_key >= UI_MENU_TIMEOUT_MS) go(SCR_MAIN);
    if (running) s_last_activity = now;
    if (!s_standby && now - s_last_activity >= UI_STANDBY_MS) s_standby = 1;

    bl = s_standby ? 5u : (uint8_t)BACKLIGHTS[(s_scr == SCR_MENU && s_editing && menu_cur_item() == MI_BACKLIGHT)
                                                ? s_edit_val : g_set.backlight].value;
    if (bl != s_backlight) { s_backlight = bl; hal_backlight(bl); }

    /* status LED: breathing while a job runs, on when jobs wait for removal */
    if (running) {
        uint32_t ph = now % 2000u;
        led = (uint8_t)((ph < 1000u ? ph : 2000u - ph) / 10u);
    } else {
        led = done ? 100u : 0u;
    }
    if (led != s_led) { s_led = led; hal_led(led); }

    /* drawing */
    if (s_full) invalidate();
    if (!s_full && !s_dirty && now - s_last_refresh < UI_REFRESH_MS) return;
    s_last_refresh = now;

    switch (s_scr) {
    case SCR_MAIN:      main_draw(now); break;
#ifdef UI_CHANNEL_OVERVIEW
    case SCR_OVERVIEW:  overview_draw(); break;
#endif
    case SCR_MENU:      menu_draw(); break;
    case SCR_JOB:       job_draw(); break;
    case SCR_SELFCHECK: selfcheck_draw(); break;
    case SCR_ABOUT:     about_draw(); break;
    case SCR_CONFIRM:   confirm_draw(); break;
    case SCR_PBCONFIRM: pbconfirm_draw(); break;
    case SCR_PBUPDATE:  pbupdate_draw(); break;
    case SCR_REBOOT:
        if (s_reboot_drawn) hal_reboot_bootloader();
        reboot_draw();
        s_reboot_drawn = 1;
        break;
    }
    s_full = 0;
    s_dirty = 0;
}
