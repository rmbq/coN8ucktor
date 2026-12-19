/*
 * main_sim.c - headless scenario runner for the power board application.
 * The test plays the screen board over the loopback link. Exit code 0 only
 * if every scenario passes. --verbose prints traces, name filters scenarios.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "app.h"
#include "config.h"
#include "hal.h"
#include "job.h"
#include "stage.h"
#include "link_protocol.h"
#include "sim.h"

static int g_verbose;
static int g_board_sense;           /* --board-sense: slot voltage reads 0 with the stage off */
static int g_diode;                 /* --diode: series diode, sense on the stage side (with --board-sense) */
static int g_step = 1;
static int g_fail;

/* ---- host (screen) emulation ------------------------------------------ */
static link_frame_t g_rx;
static struct { int valid; uint8_t s[38]; } g_st[8];
static int g_polling, g_task, g_type, g_cur, g_budget, g_slot;
static uint32_t g_last_poll;
static int g_d3_count, g_other_frames;
static uint8_t g_d3[40];
static uint32_t g_d3_ms;
static int g_rx_bytes;
static uint8_t g_d7[4];
static int g_d7_count;

static void host_send(uint8_t dst, const uint8_t *d, int len)
{
    link_tx_t tx;
    uint8_t out[600];
    tx.src = 2; tx.dst = dst; tx.len = (uint8_t)len;
    memcpy(tx.data, d, (size_t)len);
    sim_link_send(out, Link_EncodeFrame(&tx, out));
}

static void host_rx(void)
{
    uint8_t b[64];
    int n, i;
    while ((n = sim_link_recv(b, sizeof b)) > 0)
        for (i = 0; i < n; i++) {
            link_frame_t *f;
            g_rx_bytes++;
            f = Link_ParseByte(&g_rx, b[i]);
            if (!f) continue;
            if (f->data[0] == 0xD5 && f->len == 39) {
                int slot = f->data[1];
                if (slot < 8) { g_st[slot].valid = 1; memcpy(g_st[slot].s, &f->data[1], 38); }
            } else if (f->data[0] == 0xD3) {
                g_d3_count++; memcpy(g_d3, f->data, f->len); g_d3_ms = sim_now();
            } else if (f->data[0] == 0xD7 && f->len >= 4) {
                g_d7_count++; memcpy(g_d7, f->data, 4);
            } else g_other_frames++;
        }
}

static void host_poll_tick(void)
{
    uint8_t d[8];
    if (!g_polling || sim_now() - g_last_poll < 20) return;
    g_last_poll = sim_now();
    d[0] = 0xD4; d[1] = (uint8_t)g_slot; d[2] = (uint8_t)g_budget; d[3] = (uint8_t)(g_budget >> 8);
    d[4] = (uint8_t)g_task; d[5] = (uint8_t)g_type; d[6] = (uint8_t)g_cur; d[7] = (uint8_t)(g_cur >> 8);
    host_send(3, d, 8);
    g_slot = (g_slot + 1) & 7;
}

static void run_ms(uint32_t ms)
{
    uint32_t t;
    for (t = 0; t < ms; t += (uint32_t)g_step) {
        sim_step_ms((uint32_t)g_step);
        app_poll();
        host_rx();
        host_poll_tick();
    }
}

#define S(slot, i) (g_st[slot].s[i])
static int u16(int slot, int i) { return S(slot, i) | (S(slot, i + 1) << 8); }
static int s16(int slot, int i) { return (int16_t)u16(slot, i); }
static int s32(int slot, int i) { return (int32_t)((uint32_t)u16(slot, i) | ((uint32_t)u16(slot, i + 2) << 16)); }

static void (*g_pre)(void);          /* runs after sim_reset, before app_init */

static void begin(void)
{
    sim_reset();
    if (g_board_sense) sim_sense_needs_drive(1);
    if (g_diode) sim_sense_diode(1);
    if (g_pre) g_pre();
    app_init();
    memset(g_st, 0, sizeof g_st);
    memset(&g_rx, 0, sizeof g_rx);
    g_rx.my_addr = 2;
    g_polling = 0; g_slot = 0; g_step = 1; g_d3_count = 0; g_other_frames = 0; g_rx_bytes = 0;
    g_task = 0; g_type = 2; g_cur = 1000; g_budget = 17500;
    run_ms(200);
    {   /* discovery as the screen does it */
        uint8_t d0[1] = { 0xD0 }, d2[2] = { 0xD2, 3 };
        host_send(0, d0, 1); run_ms(300);
        host_send(0, d2, 2); run_ms(100);
    }
    g_polling = 1;
}

static void trace(const char *tag, int slot)
{
    if (!g_verbose) return;
    printf("    %-10s t=%7.1fs st=%2d pres=%d type=%d V=%4d I=%5d R=%3d P=%5d cap=%5d t=%3us soc/fin=%3d T=%d | cell V=%6.1f I=%7.1f soc=%.3f\n",
           tag, sim_now() / 1000.0, S(slot, 1), S(slot, 3), S(slot, 2), u16(slot, 7), s16(slot, 9), u16(slot, 13),
           s16(slot, 15), s32(slot, 23), (unsigned)u16(slot, 27), S(slot, 6), (int8_t)S(slot, 4),
           sim_cell_v_mv(slot), sim_cell_i_ma(slot), sim_cell_soc(slot));
}

/* run until the state byte of a slot equals one of the wanted values */
static int until_state(int slot, int a, int b, uint32_t max_ms)
{
    uint32_t t, tr = 0;
    for (t = 0; t < max_ms; t += 100) {
        run_ms(100);
        tr += 100;
        if (tr >= 60000) { tr = 0; trace("...", slot); }
        if (g_st[slot].valid && (S(slot, 1) == a || S(slot, 1) == b)) return 1;
    }
    return 0;
}

static void report(const char *name, int ok, const char *fmt, ...) __attribute__((format(printf, 3, 4)));
#include <stdarg.h>
static void report(const char *name, int ok, const char *fmt, ...)
{
    va_list ap;
    printf("%-34s %s  ", name, ok ? "PASS" : "FAIL");
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n");
    if (!ok) g_fail++;
}

/* ---- scenarios ----------------------------------------------------------- */
static void sc_discovery(void)
{
    uint8_t d0[1] = { 0xD0 }, d2[2] = { 0xD2, 3 }, d2b[2] = { 0xD2, 4 };
    int ok;
    uint32_t reply_ms, rise;
    sim_reset(); app_init(); memset(&g_rx, 0, sizeof g_rx); g_rx.my_addr = 2; g_polling = 0; g_step = 1;
    g_d3_count = 0;
    run_ms(100);
    host_send(0, d0, 1); run_ms(300);
    sim_set_chain_in(0);
    host_send(0, d2, 2); run_ms(100);
    ok = (g_d3_count == 0);                              /* chain in low: silent */
    sim_set_chain_in(1);
    host_send(0, d2, 2); run_ms(30);
    reply_ms = g_d3_ms;
    ok = ok && g_d3_count == 1 && g_d3[1] == 1 && memcmp(&g_d3[2], "NNXSLAVEP", 9) == 0 &&
         g_d3[19] == 0 && g_d3[20] == 2 && g_d3[23] == CFG_CAPS && g_d3[24] == 0;
    ok = ok && sim_chain_out() == 0;
    run_ms(100);
    rise = sim_chain_out_rise_ms();
    ok = ok && sim_chain_out() == 1 && rise - reply_ms >= 45 && rise - reply_ms <= 80;
    host_send(0, d2b, 2); run_ms(100);
    ok = ok && g_d3_count == 1;                          /* already addressed */
    report("discovery D0/D2/D3 chain", ok, "D3 len31 ver=%d.%d.%d.%d chain out %u ms after reply, calib=%02X",
           g_d3[19], g_d3[20], g_d3[21], g_d3[22], (unsigned)(rise - reply_ms), g_d3[24]);
}

static void sc_d4_exact(void)
{
    static const uint8_t frame[] = { 0xAA, 0x23, 0x08, 0xD4, 0x00, 0x5C, 0x44, 0x00, 0x02, 0xE8, 0x03, 0x8C };
    int ok;
    begin();
    g_polling = 0;
    memset(g_st, 0, sizeof g_st);
    sim_link_send(frame, sizeof frame);
    run_ms(50);
    ok = g_st[0].valid && S(0, 0) == 0 && S(0, 1) == 0 && S(0, 3) == 4 && S(0, 32) == 0;
    /* check reply length through a fresh raw read */
    report("D4 -> D5 exact doc frame", ok, "slot0 state=%d presence=%d s[32]=%d", S(0, 1), S(0, 3), S(0, 32));
}

static void sc_nobattery(void)
{
    int ok = 1, i;
    begin();
    run_ms(3000);
    for (i = 0; i < 8; i++) ok = ok && g_st[i].valid && S(i, 1) == 0 && S(i, 3) == 4;
    report("no battery -> idle, no job", ok, "all 8 slots state 0 presence 4");
}

static int charge_run(const char *name, int type, int kind, double cap, double soc, double rint, int cur, int want_a, int want_b, uint32_t max_s, double vterm_lim)
{
    int ok, slot = 2, fin;
    double vmax_rep = 0, vtmax;
    uint32_t t;
    int last_i = 0, imax = 0;
    begin();
    g_type = type; g_cur = cur; g_step = 5;
    sim_cell_set((unsigned)slot, kind, cap, soc, rint);
    for (t = 0; t < max_s * 1000u; t += 100) {
        run_ms(100);
        if (g_st[slot].valid) {
            if (S(slot, 1) == 3 && u16(slot, 7) > vmax_rep) vmax_rep = u16(slot, 7);
            if (S(slot, 1) == 3) last_i = s16(slot, 9);
            if (s16(slot, 9) > imax) imax = s16(slot, 9);
            if (S(slot, 1) == 4) break;
        }
        if (g_verbose && t % 120000 == 0) trace("chg", slot);
    }
    fin = S(slot, 1) == 4 ? S(slot, 6) : -1;
    vtmax = sim_max_v_mv((unsigned)slot);
    ok = (S(slot, 1) == 4) && (fin == want_a || fin == want_b) && vtmax <= vterm_lim && sim_max_i_ma((unsigned)slot) < 1600.0;
    trace("end", slot);
    report(name, ok, "finish=%d  V_end=%d mV (max reported %.0f, max cell terminal %.0f <= %.0f)  I_peak=%d (true max %.0f mA) I_before_end=%d cap=%d mAh  t=%us",
           fin, u16(slot, 7), vmax_rep, vtmax, vterm_lim, imax, sim_max_i_ma((unsigned)slot), last_i, s32(slot, 23), (unsigned)(sim_now() / 1000));
    return ok;
}

static void sc_charges(void)
{
    int ok;
    ok = charge_run("Li-Ion charge 1000 mA", 2, CELL_LIION, 500, 0.3, 100, 1000, 1, 1, 7200, 4550);
    if (ok) { int v = u16(2, 7); if (v > 4250) { printf("    FAIL: end voltage above target\n"); g_fail++; } }
    charge_run("LiFePO4 charge 500 mA", 3, CELL_LIFEPO4, 300, 0.4, 80, 500, 1, 1, 7200, 4000);
    charge_run("NiMH charge 1000 mA (-dV / flat)", 9, CELL_NIMH, 500, 0.5, 60, 1000, 2, 5, 7200, 1800);
    charge_run("auto chemistry (Li-ion cell)", 0, CELL_LIION, 400, 0.4, 100, 800, 1, 1, 7200, 4550);
}

static void sc_discharge(const char *name, int type, int kind, double cap, double soc, double rint, int cur, int cutoff)
{
    int ok, slot = 4;
    begin();
    g_task = 1; g_type = type; g_cur = cur; g_step = 5;
    sim_cell_set((unsigned)slot, kind, cap, soc, rint);
    ok = until_state(slot, 6, 6, 5400000);
    trace("end", slot);
    {
        int vrep = u16(slot, 7);
        report(name, ok && vrep < cutoff + 150 && vrep > cutoff - 250, "state=%d V_end(reported)=%d mV cutoff=%d  cell OCV-ish V=%.0f cap=%d mAh t=%us",
               S(slot, 1), vrep, cutoff, sim_cell_v_mv((unsigned)slot), s32(slot, 23), (unsigned)(sim_now() / 1000));
    }
}

static void sc_analysis(void)
{
    int ok, slot = 1;
    begin();
    g_task = 3; g_type = 2; g_cur = 500; g_step = 5;
    sim_cell_set((unsigned)slot, CELL_LIION, 100, 0.5, 100);
    ok = until_state(slot, 12, 12, 10800000);
    trace("end", slot);
    report("analysis (C, D, C) completes", ok, "state=%d cap=%d mAh t=%us", S(slot, 1), s32(slot, 23), (unsigned)(sim_now() / 1000));
}

static void sc_cycle(void)
{
    int ok, slot = 6;
    begin();
    g_task = 4; g_type = 9; g_cur = 400; g_step = 5;
    sim_cell_set((unsigned)slot, CELL_NIMH, 60, 0.7, 80);
    ok = until_state(slot, 16, 16, 14400000);
    report("discharge then charge (task 4)", ok, "state=%d t=%us", S(slot, 1), (unsigned)(sim_now() / 1000));
}

static void sc_task_change(void)
{
    int ok, slot = 3, charging, restarted, aborted = 0;
    uint32_t t;
    begin();
    sim_cell_set((unsigned)slot, CELL_LIION, 2000, 0.5, 100);
    run_ms(8000);
    charging = S(slot, 1) == 3;
    g_task = 1;
    for (t = 0; t < 1500; t += 20) { run_ms(20); if (S(slot, 1) == 0) aborted = 1; }
    run_ms(500);
    restarted = S(slot, 1) == 5;
    ok = charging && aborted && restarted;
    report("task change aborts and restarts", ok, "charging=%d aborted=%d now state=%d", charging, aborted, S(slot, 1));
}

static void sc_current_change(void)
{
    int ok, slot = 5, i1, i2, seen0 = 0;
    uint32_t t;
    begin();
    sim_cell_set((unsigned)slot, CELL_LIION, 2000, 0.5, 100);
    run_ms(12000);
    i1 = s16(slot, 9);
    g_cur = 500;
    for (t = 0; t < 6000; t += 20) { run_ms(20); if (S(slot, 1) == 0) seen0 = 1; }
    i2 = s16(slot, 9);
    ok = !seen0 && S(slot, 1) == 3 && i1 > 800 && i2 > 430 && i2 < 570;
    report("current change keeps the job", ok, "I %d -> %d mA, state=%d aborted=%d", i1, i2, S(slot, 1), seen0);
}

static void sc_removal(void)
{
    int ok, slot = 7;
    begin();
    sim_cell_set((unsigned)slot, CELL_LIION, 2000, 0.5, 100);
    run_ms(8000);
    ok = S(slot, 1) == 3;
    sim_cell_remove((unsigned)slot);
    {
        uint32_t t;
        int faulted = 0;
        for (t = 0; t < 1500; t += 10) {
            run_ms(10);
            if (stage_state((unsigned)slot) == 7) faulted = 1;
            if (g_verbose && t < 200) {
                stage_info_t r;
                stage_read((unsigned)slot, &r);
                printf("    DBG t=%u st=%d vload=%u vrest=%u i=%d rint=%u chg=%d\n", (unsigned)t, stage_state((unsigned)slot),
                       r.v_load_mv, r.v_rest_mv, r.i_ma, r.rint_mohm, sim_chg_cmp((unsigned)slot));
            }
        }
        ok = ok && S(slot, 1) == 0 && S(slot, 3) == 4 && !faulted;
        report("battery removed mid-charge", ok, "state=%d presence=%d slot fault=%d", S(slot, 1), S(slot, 3), faulted);
    }
    {   /* put back while the empty slot waits: found without the full re-probe wait */
        uint32_t t;
        sim_cell_set((unsigned)slot, CELL_LIION, 2000, 0.5, 100);
        for (t = 0; t < 5000 && stage_state((unsigned)slot) != 8 && stage_state((unsigned)slot) != 6; t += 10) run_ms(10);
        report("battery put back is found quickly", t < 1500, "found after %u ms (state %d)", (unsigned)t, stage_state((unsigned)slot));
    }
}

/* A noisy slot, as slot 7 of the first board: the voltage reading scatters by
 * +-40 mV, and under current single readings jump by +350 mV. A NiMH charge
 * at 1.5 A runs on without a removal or a fault, and a pull is still seen. */
static void sc_noisy_slot(void)
{
    uint32_t t;
    int lost = 0, faulted = 0, ran = 0, st;
    begin();
    g_type = 9;
    g_cur = 1500;
    sim_v_noise(7, 40.0, 350.0, 0.02);
    sim_cell_set(7, CELL_NIMH, 2000, 0.3, 100);
    for (t = 0; t < 180000; t += 10) {
        run_ms(10);
        st = stage_state(7);
        if (st == 6) ran = 1;
        else if (ran && st == 1) lost++;
        if (st == 7) faulted++;
    }
    report("noisy slot: charge runs on", ran && !lost && !faulted && stage_state(7) == 6,
           "removals %d, fault ticks %d, state %d", lost, faulted, stage_state(7));
    sim_cell_remove(7);
    faulted = 0;
    for (t = 0; t < 1500; t += 10) { run_ms(10); if (stage_state(7) == 7) faulted = 1; }
    report("noisy slot: pull still seen", !faulted && S(7, 1) == 0, "state=%d job=%d faulted=%d",
           stage_state(7), S(7, 1), faulted);
}

/* A battery pulled mid-charge at any point of the rest-pause cycle, Li-ion
 * and NiMH: the slot counts as removed, never as a fault. */
static void sc_removal_phase(void)
{
    int k, kind, bad = 0, tot = 0;
    for (kind = 0; kind < 2; kind++) {
        for (k = 0; k < 14; k++) {
            uint32_t t;
            int faulted = 0;
            begin();
            if (kind) g_type = 9;
            sim_cell_set(7, kind ? CELL_NIMH : CELL_LIION, 2000, 0.5, 100);
            run_ms(8000 + 370u * (unsigned)k);  /* 14 points over a CFG_SAMPLE_MS cycle */
            tot++;
            if (S(7, 1) != 3) { bad++; continue; }
            sim_cell_remove(7);
            for (t = 0; t < 1500; t += 10) { run_ms(10); if (stage_state(7) == 7) faulted = 1; }
            if (faulted || S(7, 1) != 0) bad++;
        }
    }
    report("battery removed at any pause phase", bad == 0, "%d of %d faulted or not removed", bad, tot);
}

static void sc_overtemp(void)
{
    int ok, slot = 0;
    uint32_t t0;
    begin();
    sim_cell_set((unsigned)slot, CELL_LIION, 2000, 0.5, 100);
    run_ms(6000);
    ok = S(slot, 1) == 3;
    sim_force_ntc(3, 70);
    t0 = sim_now();
    ok = ok && until_state(slot, 4, 4, 15000);
    report("over-temperature stop finish 3", ok && S(slot, 6) == 3, "state=%d finish=%d after %u ms (T=%d)", S(slot, 1), S(slot, 6),
           (unsigned)(sim_now() - t0), (int8_t)S(slot, 4));
}

/* A cell far above the type's voltage at the start of a charge was never
 * charged: finish code 9 (voltage too high), not 1 ("Full"), with nothing
 * counted. Here a Li-Ion cell (3.7 V) under a NiMH charge, with D4 and with a
 * slot job. */
static int send_d6(int slot, int gen, int flags, int task, int type, int chg, int dv, int cut, int ichg, int idis);

static void sc_high_v_start(void)
{
    int ok, slot = 2, st;
    begin();
    g_type = 9;
    sim_cell_set((unsigned)slot, CELL_LIION, 2000, 0.5, 100);
    ok = until_state(slot, 4, 4, 10000);
    trace("D4", slot);
    report("high voltage at start (D4) finish 9", ok && S(slot, 6) == 9 && s32(slot, 23) == 0,
           "state=%d finish=%d cap=%d mAh V=%d", S(slot, 1), S(slot, 6), s32(slot, 23), u16(slot, 7));
    begin();
    g_type = 2;
    st = send_d6(3, 1, JOB_FLAG_START, 0, 9, 0, 10, 0, 1000, 500);
    sim_cell_set(3, CELL_LIION, 2000, 0.5, 100);
    ok = until_state(3, 4, 4, 10000);
    trace("slot job", 3);
    report("high voltage at start (slot job)", st == 0 && ok && S(3, 6) == 9 && s32(3, 23) == 0,
           "D7 %d state=%d finish=%d cap=%d mAh", st, S(3, 1), S(3, 6), s32(3, 23));
}

static void sc_caplimit(void)
{
    int ok, slot = 6;
    begin();
    g_type = 6; g_cur = 1000; g_step = 5;
    sim_cell_set((unsigned)slot, CELL_NIMH, 20000, 0.5, 60);
    ok = until_state(slot, 4, 4, 7200000);
    report("capacity limit finish 4", ok && S(slot, 6) == 4, "state=%d finish=%d cap=%d mAh (limit 400)", S(slot, 1), S(slot, 6), s32(slot, 23));
}

static void sc_undervoltage(void)
{
    int ok, i, off = 1;
    begin();
    sim_cell_set(1, CELL_LIION, 2000, 0.5, 100);
    sim_cell_set(2, CELL_NIMH, 2000, 0.5, 100);
    run_ms(8000);
    ok = S(1, 1) == 3 && S(2, 1) == 3 && sim_main_on();
    sim_set_vin_mv(3000);
    run_ms(100);
    for (i = 0; i < 8; i++) off = off && sim_chg_cmp((unsigned)i) == 4800 && sim_dis_cmp((unsigned)i) == 0;
    ok = ok && off;
    run_ms(300);
    for (i = 0; i < 8; i++) off = off && sim_chg_cmp((unsigned)i) == 4800 && sim_dis_cmp((unsigned)i) == 0;
    ok = ok && off;
    sim_set_vin_mv(12000);
    run_ms(8000);
    report("input under-voltage shuts all", ok, "all stages off=%d, main power back=%d, slot1 state after recovery=%d", off, sim_main_on(), S(1, 1));
}

static int tx_after(const uint8_t *frame, int n)
{
    int before;
    host_rx();
    before = g_rx_bytes;
    g_polling = 0;
    sim_link_send(frame, n);
    run_ms(100);
    return g_rx_bytes - before;
}

static void sc_fe_ac_f0(void)
{
    link_tx_t tx;
    uint8_t out[300];
    int ok, st_before, n1, n2, n3, rb;
    begin();
    sim_cell_set(0, CELL_LIION, 2000, 0.5, 100);
    run_ms(5000);
    st_before = S(0, 1);
    g_polling = 0;
    tx.src = 2; tx.dst = 3; tx.len = 2; tx.data[0] = 0xFE; tx.data[1] = 0x10;
    n1 = tx_after(out, Link_EncodeFrame(&tx, out));
    tx.len = 7; tx.data[0] = 0xAC; memset(&tx.data[1], 0x55, 6);
    n2 = tx_after(out, Link_EncodeFrame(&tx, out));
    tx.dst = 0; tx.len = 2; tx.data[0] = 0xFE; tx.data[1] = 0x01;
    n3 = tx_after(out, Link_EncodeFrame(&tx, out));
    g_polling = 1; run_ms(500);
    ok = n1 == 0 && n2 == 0 && n3 == 0 && S(0, 1) == st_before && sim_reboot_count() == 0;
    report("FE and AC get no reply, no effect", ok, "reply bytes %d/%d/%d, state %d -> %d", n1, n2, n3, st_before, S(0, 1));
    tx.dst = 0; tx.len = 1; tx.data[0] = 0xF0;
    g_polling = 0;
    sim_link_send(out, Link_EncodeFrame(&tx, out));
    run_ms(50);
    rb = sim_reboot_count();
    report("F0 calls hal_reboot_bootloader", rb == 1, "reboot calls=%d", rb);
}

static void sc_task5(void)
{
    int ok, slot = 0;
    begin();
    sim_cell_set((unsigned)slot, CELL_LIION, 2000, 0.5, 100);
    run_ms(6000);
    g_task = 5;
    run_ms(2000);
    ok = S(slot, 1) == 3 && S(slot, 32) == 0xFF;
    report("task 5 not supported (FF, jobs kept)", ok, "state=%d s[32]=%02X", S(slot, 1), S(slot, 32));
}


/* ---- protection scenarios ------------------------------------------------ */
static void send_d4(int slot, int budget, int task, int type, int cur)
{
    uint8_t d[8];
    d[0] = 0xD4; d[1] = (uint8_t)slot; d[2] = (uint8_t)budget; d[3] = (uint8_t)(budget >> 8);
    d[4] = (uint8_t)task; d[5] = (uint8_t)type; d[6] = (uint8_t)cur; d[7] = (uint8_t)(cur >> 8);
    host_send(3, d, 8);
}

static double run_sample_imax(uint32_t ms, int slot)
{
    uint32_t t;
    double m = 0;
    for (t = 0; t < ms; t += 10) { run_ms(10); if (fabs(sim_cell_i_ma((unsigned)slot)) > m) m = fabs(sim_cell_i_ma((unsigned)slot)); }
    return m;
}

static void pre_ocp(void) { sim_set_rchg(0.035); sim_cell_set(2, CELL_NIMH, 2000, 0.5, 60); }   /* path 0.32 ohm with the slot contacts */
static void sc_ocp(void)
{
    int ok;
    g_pre = pre_ocp;
    begin();
    g_pre = 0;
    run_ms(4000);
    ok = S(2, 1) == 0 && S(2, 3) == 4 && sim_trip_count() >= 1 && sim_max_i_ma(2) < 2000.0 &&
         (S(2, 31) & 0x0F) == STG_FAULT_OCP && (S(2, 31) & 0x80) && (S(2, 31) >> 4 & 7) >= 1;
    report("fast OCP trip (low stage R)", ok, "state=%d presence=%d trips=%d true I peak %.0f mA, fault byte 0x%02X",
           S(2, 1), S(2, 3), sim_trip_count(), sim_max_i_ma(2), S(2, 31));
}

static void pre_zero(void) { sim_zero_offset(3, 500); }
static void sc_zero_reject(void)
{
    int ok;
    g_pre = pre_zero;
    begin();
    g_pre = 0;
    sim_cell_set(3, CELL_LIION, 2000, 0.5, 100);
    sim_cell_set(4, CELL_LIION, 2000, 0.5, 100);
    run_ms(6000);
    ok = S(3, 1) == 0 && S(3, 3) == 4 && sim_max_i_ma(3) < 1.0 + 0 && S(4, 1) == 3;
    report("zero capture rejected -> slot fault", ok, "slot3 state=%d presence=%d I peak %.0f, slot4 state=%d", S(3, 1), S(3, 3), sim_max_i_ma(3), S(4, 1));
}

static void sc_d4_range(void)
{
    int ok = 1, i, st0;
    double cur_before, cur_bad = 0, cur_zero = 0;
    uint32_t t;
    begin();
    sim_cell_set(5, CELL_LIION, 2000, 0.5, 100);
    run_ms(10000);
    st0 = S(5, 1);
    cur_before = sim_cell_i_ma(5);
    ok = st0 == 3 && cur_before > 800;
    g_polling = 0;
    for (i = 0; i < 2; i++) {
        for (t = 0; t < 3000; t += 100) {
            if (i == 0) send_d4(5, 17500, 0, 15, 300); else send_d4(5, 17500, 9, 2, 300);
            run_ms(100);
            if (t > 1500 && sim_cell_i_ma(5) < cur_bad) cur_bad = sim_cell_i_ma(5);
        }
        ok = ok && S(5, 1) == 3 && sim_cell_i_ma(5) > 800 && S(5, 32) == 0;
    }
    for (t = 0; t < 2500; t += 100) { send_d4(5, 17500, 0, 2, 0); run_ms(100); }
    cur_zero = fabs(sim_cell_i_ma(5));
    ok = ok && cur_zero <= CFG_HOLD_I_MAX_MA + 10;     /* no job: hold trickle only */
    for (t = 0; t < 14000; t += 100) { send_d4(5, 17500, 0, 2, 1000); run_ms(100); }
    ok = ok && S(5, 1) == 3 && sim_cell_i_ma(5) > 800;
    for (t = 0; t < 2500; t += 100) { send_d4(5, 0, 0, 2, 1000); run_ms(100); }
    ok = ok && fabs(sim_cell_i_ma(5)) <= CFG_HOLD_I_MAX_MA + 10;
    report("D4 out of range / current 0 / budget 0", ok, "type15 and task9 ignored, current 0 -> %.0f mA, budget 0 -> %.0f mA", cur_zero, fabs(sim_cell_i_ma(5)));
}

static void pre_vin(void) { sim_set_vin_mv(5500); }
static void sc_vin_fast(void)
{
    int ok, i, off = 1;
    g_pre = pre_vin;
    begin();
    g_pre = 0;
    g_cur = 300;
    sim_cell_set(2, CELL_LIION, 2000, 0.5, 100);
    ok = until_state(2, 3, 3, 15000) && sim_main_on();    /* the probe is slower at 5.5 V input */
    run_ms(1000);
    sim_set_vin_mv(4800);                     /* above 4500 and less than 1 V sag: only the armed fast trip can act */
    run_ms(15);
    ok = ok && !sim_main_on() && sim_trip_count() >= 1;
    for (i = 0; i < 8; i++) off = off && sim_chg_cmp((unsigned)i) == 4800 && sim_dis_cmp((unsigned)i) == 0;
    report("fast Vin trip with armed threshold", ok && off, "main power on=%d stages off=%d trips=%d", sim_main_on(), off, sim_trip_count());
}

static void sc_link_loss(void)
{
    int ok;
    begin();
    sim_cell_set(2, CELL_LIION, 2000, 0.5, 100);
    run_ms(8000);
    ok = job_state(2) == 3;
    g_polling = 0;
    run_ms(9000);
    ok = ok && job_state(2) == 3;
    run_ms(3000);
    ok = ok && job_state(2) == 0 && fabs(sim_cell_i_ma(2)) <= CFG_HOLD_I_MAX_MA + 10;   /* hold trickle only */
    g_polling = 1;
    run_ms(6000);
    ok = ok && S(2, 1) == 3;
    report("link loss 10 s stops, D4 restarts", ok, "after loss state 0 and hold trickle only, restarted state=%d", S(2, 1));
}

static void sc_adc_stall(void)
{
    int ok, i, off = 1;
    begin();
    sim_cell_set(2, CELL_LIION, 2000, 0.5, 100);
    run_ms(8000);
    ok = S(2, 1) == 3;
    sim_stall_adc(1);
    run_ms(300);
    for (i = 0; i < 8; i++) off = off && sim_chg_cmp((unsigned)i) == 4800 && sim_dis_cmp((unsigned)i) == 0;
    run_ms(1000);
    sim_stall_adc(0);
    run_ms(8000);
    ok = ok && off && S(2, 1) == 3;
    report("ADC stall -> all stages off, recovers", ok, "stages off=%d, state after recovery=%d", off, S(2, 1));
}

static void sc_open_ntc(void)
{
    int ok;
    begin();
    sim_open_ntc(3, 1);                      /* sensor of slots 0 and 1 */
    sim_cell_set(0, CELL_LIION, 2000, 0.5, 100);
    sim_cell_set(7, CELL_LIION, 2000, 0.5, 100);
    run_ms(8000);
    ok = S(0, 1) == 0 && fabs(sim_cell_i_ma(0)) < 20.0 && sim_max_i_ma(0) < 1000.0 && S(7, 1) == 3;
    sim_open_ntc(4, 1);                      /* board sensor: everything */
    run_ms(2000);
    ok = ok && S(7, 1) == 0 && fabs(sim_cell_i_ma(7)) < 20.0;
    report("open NTC -> no charge on its slots", ok, "slot0 state=%d peak I %.0f; after sensor 4: slot7 state=%d", S(0, 1), sim_max_i_ma(0), S(7, 1));
}

static void sc_stuck_sense(void)
{
    int ok;
    double im;
    begin();
    sim_cell_set(1, CELL_LIION, 2000, 0.5, 100);
    run_ms(8000);
    ok = S(1, 1) == 3;
    sim_stick_current(1, 1);
    im = run_sample_imax(4000, 1);
    ok = ok && S(1, 1) == 0 && S(1, 3) == 4 && im < 1500.0 && sim_max_v_mv(1) < 4200.0 + 450.0 && sim_chg_cmp(1) == 4800 &&
         (S(1, 31) & 0x80) && (S(1, 31) & 0x0F) != STG_FAULT_NONE;
    report("stuck current sense -> slot fault", ok, "state=%d peak true I %.0f mA, peak V %.0f mV, fault byte 0x%02X", S(1, 1), im,
           sim_max_v_mv(1), S(1, 31));
}

static unsigned g_gain;
static void pre_gain(void) { sim_set_gain_i(2, g_gain); }
static void sc_gain(void)
{
    static const unsigned gains[2] = { 13926u, 18842u };      /* 0.85 and 1.15 in Q14 */
    /* With the current zero at about 1530 counts (measured on the first board)
     * the charge side has room for 1500 mA at both gains. */
    static const double lo[2] = { 1400.0, 1440.0 }, hi[2] = { 1550.0, 1580.0 };
    int k;
    for (k = 0; k < 2; k++) {
        int ok;
        double im;
        g_gain = gains[k];
        g_pre = pre_gain;
        begin();
        g_pre = 0;
        g_cur = 1500; g_step = 5;
        sim_cell_set(2, CELL_LIION, 4000, 0.3, 100);
        run_ms(200000);
        {   /* not inside a rest pause (stage off, no current by design) */
            int w;
            for (w = 0; w < 40 && sim_cell_i_ma(2) < 100.0; w++) run_ms(5);
            if (w) run_ms(300);                                 /* back at the run current */
        }
        im = sim_cell_i_ma(2);
        ok = S(2, 1) == 3 && sim_trip_count() == 0 && im > lo[k] && im < hi[k] && sim_max_i_ma(2) < 1650.0 &&
             abs(s16(2, 9) - (int)im) < 60 && stage_chg_max_ma(2) > 0;
        report(k ? "gainI 1.15, 1500 mA, no trip" : "gainI 0.85, 1500 mA, no trip", ok,
               "state=%d trips=%d true I %.0f mA, reported %d, slot max %u mA, peak %.0f", S(2, 1), sim_trip_count(), im, s16(2, 9),
               (unsigned)stage_chg_max_ma(2), sim_max_i_ma(2));
    }
}

static void sc_rint_high(void)
{
    charge_run("Li-ion R_int 400 mOhm, 1 A", 2, CELL_LIION, 300, 0.4, 400, 1000, 1, 1, 7200, 4800);
    charge_run("Li-ion R_int 500 mOhm, 1 A", 2, CELL_LIION, 300, 0.4, 500, 1000, 1, 1, 7200, 4800);
}

static void sc_auto_ceiling(void)
{
    int ok;
    unsigned v_ni, v_li;
    begin();
    g_type = 0;
    sim_cell_set(3, CELL_NIMH, 500, 0.5, 60);
    sim_cell_set(4, CELL_LIION, 500, 0.5, 100);
    run_ms(10000);
    v_ni = stage_vmax(3);
    v_li = stage_vmax(4);
    ok = S(3, 1) == 3 && S(3, 2) == 9 && v_ni == CFG_NI_VSTOP_MV + CFG_VMAX_NI_MARGIN_MV && S(4, 1) == 3 &&
         (S(4, 2) == 2 || S(4, 2) == 3 || S(4, 2) == 4) && v_li == 4700;
    report("auto chemistry: ceiling follows type", ok, "NiMH slot type=%d ceiling=%u mV (want %u), Li slot type=%d ceiling=%u", S(3, 2), v_ni,
           CFG_NI_VSTOP_MV + CFG_VMAX_NI_MARGIN_MV, S(4, 2), v_li);
}

static void sc_runaway(void)
{
    int ok;
    double im;
    begin();
    g_cur = 500; g_step = 1;
    sim_cell_set(1, CELL_LIION, 300, 0.95, 100);
    run_ms(6000);
    sim_scale_current(1, 0.3);                /* the current channel under-reads: the loop over-drives */
    im = run_sample_imax(60000, 1);
    ok = sim_max_v_mv(1) <= 4750.0 && im < 2200.0;
    report("current under-read (runaway) bounded", ok, "state=%d peak true I %.0f mA, peak terminal V %.0f mV", S(1, 1), im, sim_max_v_mv(1));
}

/* Internal resistance, measured once at the start of a charge and of a
 * discharge (hold point against the run current), reported in D5. */
static void sc_rint_start(void)
{
    static const struct { int kind, task; double rint; } c[3] = {
        { CELL_LIION, 0, 150 }, { CELL_NIMH, 0, 60 }, { CELL_LIION, 1, 150 } };
    int k, ok = 1, r[3];
    for (k = 0; k < 3; k++) {
        begin();
        g_task = c[k].task; g_type = c[k].kind == CELL_NIMH ? 9 : 2; g_cur = c[k].task ? 500 : 1000;
        sim_cell_set(4, c[k].kind, 2000, 0.5, c[k].rint);
        run_ms(12000);
        r[k] = u16(4, 13);
        ok = ok && r[k] >= (int)(c[k].rint * 0.8) && r[k] <= (int)(c[k].rint * 1.6) + 20;
    }
    report("R_int once at the start", ok, "Li charge %d (cell 150), NiMH charge %d (cell 60), Li discharge %d (cell 150) mOhm",
           r[0], r[1], r[2]);
}
#ifdef CFG_DETECT_ONLY
/* ---- detect-only build -------------------------------------------------- *
 * The simulated slot voltage sense reads 0 while a slot is not driven, as on
 * the first real board (sim_sense_needs_drive). */
static void begin_detect(void)
{
    begin();                                   /* polls with task 0 (charge), 1000 mA */
    sim_sense_needs_drive(1);
}

/* Two cells are found within about 1.5 s and stay present for 30 s; their
 * voltage is reported; the charge settings the screen sends start no job; the
 * drive stays light and the average current is small. */
static void sc_detect_hold(void)
{
    int ok, i, others = 1, lost = 0;
    uint32_t t, t_found = 0;
    double imax = 0, qsum = 0;
    begin_detect();
    sim_cell_set(2, CELL_LIION, 2000, 0.5, 100);
    sim_cell_set(5, CELL_NIMH, 2000, 0.5, 60);
    for (t = 0; t < 30000; t += 10) {
        run_ms(10);
        if (!t_found && S(2, 3) == 1 && S(5, 3) == 1) t_found = t;
        if (t_found && (S(2, 3) != 1 || S(5, 3) != 1)) lost++;
        if (fabs(sim_cell_i_ma(2)) > imax) imax = fabs(sim_cell_i_ma(2));
        qsum += fabs(sim_cell_i_ma(2)) * 10.0;
    }
    ok = t_found && t_found <= 1500 && !lost && S(2, 1) == 0 && S(5, 1) == 0 &&
         abs(u16(2, 7) - (int)sim_cell_v_mv(2)) <= 60 && abs(u16(5, 7) - (int)sim_cell_v_mv(5)) <= 60 &&
         imax < 500.0 && qsum / 30000.0 < 20.0;      /* probe peak; small average */
    for (i = 0; i < 8; i++) if (i != 2 && i != 5) others = others && S(i, 3) == 4;
    report("detect: find, hold, report V", ok && others,
           "found after %u ms, lost %d  slot2 V=%d (cell %.0f)  slot5 V=%d (cell %.0f)  states %d/%d  I max %.0f avg %.1f mA",
           (unsigned)t_found, lost, u16(2, 7), sim_cell_v_mv(2), u16(5, 7), sim_cell_v_mv(5), S(2, 1), S(5, 1),
           imax, qsum / 30000.0);
}

/* Empty slots are never reported present; the probe output stays bounded. */
static void sc_detect_empty(void)
{
    int ok = 1, i;
    uint32_t t;
    double vmax = 0;
    begin_detect();
    run_ms(500);                               /* every slot polled once */
    for (t = 0; t < 10000; t += 10) {
        run_ms(10);
        for (i = 0; i < 8; i++) {
            ok = ok && g_st[i].valid && S(i, 3) == 4;
            if (sim_cell_v_mv((unsigned)i) > vmax) vmax = sim_cell_v_mv((unsigned)i);
        }
    }
    report("detect: empty slots stay empty", ok && vmax < 6000.0, "highest empty output %.0f mV", vmax);
}

/* A held battery that is pulled out is reported absent, and the slot does not
 * report a battery again. */
static void sc_detect_removal(void)
{
    int ok, flaps = 0, gone = 0;
    uint32_t t, t_gone = 0;
    begin_detect();
    sim_cell_set(4, CELL_LIION, 2000, 0.8, 100);
    run_ms(3000);
    ok = S(4, 3) == 1;
    sim_cell_remove(4);
    for (t = 0; t < 20000; t += 10) {
        run_ms(10);
        if (!gone && S(4, 3) == 4) { gone = 1; t_gone = t; }
        else if (gone && S(4, 3) == 1) flaps++;
    }
    ok = ok && gone && flaps == 0 && t_gone < 500;
    report("detect: removal seen", ok, "empty after %u ms, false finds %d", (unsigned)t_gone, flaps);
}

/* A nearly full Li-ion cell held for 30 minutes is not charged up. */
static void sc_detect_no_charge(void)
{
    int ok;
    double v0;
    begin_detect();
    g_step = 5;
    sim_cell_set(3, CELL_LIION, 500, 0.97, 100);
    run_ms(3000);
    v0 = sim_cell_v_mv(3);
    run_ms(1800000);
    ok = S(3, 3) == 1 && S(3, 1) == 0 && sim_max_v_mv(3) < 4250.0 && sim_cell_v_mv(3) < v0 + 60.0;
    report("detect: 30 min hold does not charge", ok, "V %.0f -> %.0f mV, peak %.0f mV, soc %.3f",
           v0, sim_cell_v_mv(3), sim_max_v_mv(3), sim_cell_soc(3));
}
#endif
/* ---- per-slot jobs (D6) ---------------------------------------------------- */
/* Sends D6 and returns the D7 status, -1 without a reply. */
static int send_d6c(int slot, int gen, int flags, int task, int type, int chg, int dv, int cut, int ichg, int idis, int cap)
{
    uint8_t d[17];
    int before = g_d7_count;
    d[0] = 0xD6; d[1] = (uint8_t)slot; d[2] = (uint8_t)gen; d[3] = (uint8_t)flags;
    d[4] = (uint8_t)task; d[5] = (uint8_t)type;
    d[6] = (uint8_t)chg; d[7] = (uint8_t)(chg >> 8); d[8] = (uint8_t)dv;
    d[9] = (uint8_t)cut; d[10] = (uint8_t)(cut >> 8);
    d[11] = (uint8_t)ichg; d[12] = (uint8_t)(ichg >> 8);
    d[13] = (uint8_t)idis; d[14] = (uint8_t)(idis >> 8);
    d[15] = (uint8_t)cap; d[16] = (uint8_t)(cap >> 8);
    host_send(3, d, 17);
    run_ms(30);
    return g_d7_count > before && g_d7[1] == slot && g_d7[2] == gen ? g_d7[3] : -1;
}

static int send_d6(int slot, int gen, int flags, int task, int type, int chg, int dv, int cut, int ichg, int idis)
{
    return send_d6c(slot, gen, flags, task, type, chg, dv, cut, ichg, idis, 0);
}

/* D6 of a cycle job (task 6, 22 bytes): cycles, rest after a charge, rest after a discharge */
static int send_d6y(int slot, int gen, int type, int ichg, int idis, int cycles, int rest_chg, int rest_dis)
{
    uint8_t d[22];
    int before = g_d7_count;
    memset(d, 0, sizeof d);
    d[0] = 0xD6; d[1] = (uint8_t)slot; d[2] = (uint8_t)gen; d[3] = JOB_FLAG_START;
    d[4] = JOB_TASK_CYCLE; d[5] = (uint8_t)type;
    d[11] = (uint8_t)ichg; d[12] = (uint8_t)(ichg >> 8);
    d[13] = (uint8_t)idis; d[14] = (uint8_t)(idis >> 8);
    d[17] = (uint8_t)cycles;
    d[18] = (uint8_t)rest_chg; d[19] = (uint8_t)(rest_chg >> 8);
    d[20] = (uint8_t)rest_dis; d[21] = (uint8_t)(rest_dis >> 8);
    host_send(3, d, 22);
    run_ms(30);
    return g_d7_count > before && g_d7[1] == slot && g_d7[2] == gen ? g_d7[3] : -1;
}

/* Cycle job: 2 x (discharge, rest 20 s, charge, rest 30 s), no rest after the
 * last charge. Every phase runs to its end; s[34..37] report the cycle, the
 * count and the last discharge capacity. Out-of-range values, and task 6 in a
 * 17-byte D6 (no cycle values), are refused. */
static void sc_slot_cycle(void)
{
    const int s = 3;
    int bad0, bad_n, bad_r, bad_len, ok, st, prev = -1, n_dis = 0, n_chg = 0, n_rest = 0, max_cyc = 0, dis_mah = 0;
    uint32_t t, rest_from = 0, rest_ms[4] = { 0 }, nr = 0;
    begin();
    g_step = 5;
    bad0 = send_d6y(s, 1, 2, 500, 500, 0, 30, 20);
    bad_n = send_d6y(s, 2, 2, 500, 500, CFG_SLOT_CYCLES_MAX + 1, 30, 20);
    bad_r = send_d6y(s, 3, 2, 500, 500, 2, CFG_SLOT_REST_MAX_S + 1, 20);
    bad_len = send_d6(s, 4, JOB_FLAG_START, JOB_TASK_CYCLE, 2, 0, 0, 0, 500, 500);
    st = send_d6y(s, 5, 2, 500, 500, 2, 30, 20);
    sim_cell_set((unsigned)s, CELL_LIION, 100, 0.5, 100);
    for (t = 0; t < 14400000; t += 100) {
        run_ms(100);
        if (!g_st[s].valid) continue;
        if (S(s, 1) != prev) {
            if (prev == JOB_ST_CYC_REST && nr < 4) rest_ms[nr++] = t - rest_from;
            if (S(s, 1) == JOB_ST_CYC_DIS) n_dis++;
            if (S(s, 1) == JOB_ST_CYC_CHG) n_chg++;
            if (S(s, 1) == JOB_ST_CYC_REST) { n_rest++; rest_from = t; }
            prev = S(s, 1);
            trace("phase", s);
        }
        if (S(s, 34) > max_cyc) max_cyc = S(s, 34);
        if (S(s, 1) == JOB_ST_CYC_DONE || S(s, 1) == 4) break;
    }
    dis_mah = u16(s, 36);
    trace("end", s);
    ok = bad0 == 1 && bad_n == 1 && bad_r == 1 && bad_len == 1 && st == 0;
    report("cycle job: out of range refused", ok, "D7 %d %d %d %d, ok %d", bad0, bad_n, bad_r, bad_len, st);
    ok = S(s, 1) == JOB_ST_CYC_DONE && n_dis == 2 && n_chg == 2 && n_rest == 3 && max_cyc == 2 && S(s, 35) == 2 &&
         dis_mah > 50 && dis_mah < 120 &&
         rest_ms[0] >= 19500 && rest_ms[0] <= 20500 && rest_ms[1] >= 29500 && rest_ms[1] <= 30500 &&
         rest_ms[2] >= 19500 && rest_ms[2] <= 20500;
    report("cycle job: 2 x D, rest, C, rest", ok,
           "state=%d dis=%d chg=%d rests=%d (%u/%u/%u ms) cycle %d/%d last dis %d mAh t=%us",
           S(s, 1), n_dis, n_chg, n_rest, (unsigned)rest_ms[0], (unsigned)rest_ms[1], (unsigned)rest_ms[2],
           max_cyc, S(s, 35), dis_mah, (unsigned)(sim_now() / 1000));

    /* NiMH, one cycle, no rests: ends on -dV, done without a rest after the charge */
    begin();
    g_step = 5;
    st = send_d6y(6, 1, 9, 400, 400, 1, 0, 0);
    sim_cell_set(6, CELL_NIMH, 60, 0.7, 80);
    n_rest = 0; prev = -1;
    for (t = 0; t < 14400000; t += 100) {
        run_ms(100);
        if (!g_st[6].valid) continue;
        if (S(6, 1) != prev && S(6, 1) == JOB_ST_CYC_REST) n_rest++;
        prev = S(6, 1);
        if (S(6, 1) == JOB_ST_CYC_DONE || S(6, 1) == 4) break;
    }
    trace("end", 6);
    report("cycle job: NiMH 1 cycle, no rest", st == 0 && S(6, 1) == JOB_ST_CYC_DONE && n_rest <= 1 && S(6, 34) == 1 &&
           u16(6, 36) > 20, "state=%d finish/soc=%d rests seen=%d cycle %d/%d last dis %d mAh t=%us", S(6, 1), S(6, 6), n_rest,
           S(6, 34), S(6, 35), u16(6, 36), (unsigned)(sim_now() / 1000));
}

/* Target job (task 7): the cell is brought to the target from above
 * (discharge) or below (charge) and held there. "At target" (state 22) must
 * come, and 30 min later the cell, under the hold trickle only, must still be
 * within tol of the target, the job running and never faulted. */
static void target_run(const char *name, int slot, int kind, double cap, double soc, int type, int tgt,
                       int ichg, int idis, double tol)
{
    int st, ok, reached = 0, faulted = 0, prev = -1;
    uint32_t t, t_at = 0;
    double vmax = 0, vmin = 1e9, v;
    uint32_t n_away = 0;            /* left "at target" after reaching it */
    begin();
    g_step = 5;
    st = send_d6(slot, 1, JOB_FLAG_START, JOB_TASK_TARGET, type, tgt, 0, 0, ichg, idis);
    sim_cell_set((unsigned)slot, kind, cap, soc, 80);
    for (t = 0; t < 4 * 3600000u; t += 100) {
        run_ms(100);
        if (!g_st[slot].valid) continue;
        if (S(slot, 1) != prev || t % 30000u == 0) {
            if (reached && S(slot, 1) == JOB_ST_TGT) n_away++;
            prev = S(slot, 1);
            trace("state", slot);
        }
        if (S(slot, 1) == 4) { faulted = 1; break; }
        if (!reached && S(slot, 1) == JOB_ST_TGT_HOLD) { reached = 1; t_at = t; trace("at target", slot); }
        if (reached && t - t_at >= 1800000u) break;
        if (reached && t - t_at >= 600000u && fabs(sim_cell_i_ma((unsigned)slot)) < 40.0) {
            /* after 10 min at the target, while the stage holds (no run) */
            v = sim_cell_v_mv((unsigned)slot);
            if (v > vmax) vmax = v;
            if (v < vmin) vmin = v;
        }
    }
    v = sim_cell_v_mv((unsigned)slot);
    trace("end", slot);
    ok = st == 0 && reached && !faulted && S(slot, 1) == JOB_ST_TGT_HOLD && n_away == 0 &&
         vmin > tgt - tol && vmax < tgt + tol;
    report(name, ok, "D7 %d, at target after %us, then cell %.0f..%.0f mV in the hold (target %d), left it %u x, state %d",
           st, (unsigned)(t_at / 1000u), vmin, vmax, tgt, (unsigned)n_away, S(slot, 1));
}

static void sc_slot_target(void)
{
    int bad_auto, bad_lo, bad_hi, bad_i;
    begin();
    bad_auto = send_d6(2, 1, JOB_FLAG_START, JOB_TASK_TARGET, 0, 3800, 0, 0, 1000, 1000);
    bad_lo = send_d6(2, 2, JOB_FLAG_START, JOB_TASK_TARGET, 2, 3000, 0, 0, 1000, 1000);
    bad_hi = send_d6(2, 3, JOB_FLAG_START, JOB_TASK_TARGET, 9, 1500, 0, 0, 1000, 1000);
    bad_i = send_d6(2, 4, JOB_FLAG_START, JOB_TASK_TARGET, 2, 3800, 0, 0, 1000, 1500);
    report("target job: out of range refused", bad_auto == 1 && bad_lo == 1 && bad_hi == 1 && bad_i == 1,
           "D7 %d %d %d %d", bad_auto, bad_lo, bad_hi, bad_i);
    target_run("target job: Li-ion down to 3.80 V", 3, CELL_LIION, 500, 0.95, 2, 3800, 1000, 1000, 25.0);
    target_run("target job: Li-ion up to 3.80 V", 5, CELL_LIION, 500, 0.10, 2, 3800, 1000, 1000, 25.0);
    target_run("target job: LiFePO4 up to 3.30 V", 1, CELL_LIFEPO4, 500, 0.05, 3, 3300, 1000, 1000, 25.0);
    target_run("target job: NiMH up to 1.30 V", 6, CELL_NIMH, 500, 0.05, 9, 1300, 1000, 1000, 25.0);

    /* a new target without the start flag: the running job moves the cell, no restart */
    {
        int st2, left = 0, restarted = 0;
        uint32_t t;
        run_ms(5000);
        st2 = send_d6(6, 2, 0, JOB_TASK_TARGET, 9, 1250, 0, 0, 1000, 1000);
        for (t = 0; t < 4 * 3600000u; t += 100) {
            run_ms(100);
            if (S(6, 1) == JOB_ST_TGT) left = 1;
            if (S(6, 1) < 3) restarted = 1;
            if (left && S(6, 1) == JOB_ST_TGT_HOLD) break;
        }
        run_ms(600000);
        trace("end", 6);
        report("target job: new target, no restart", st2 == 0 && left && !restarted && S(6, 1) == JOB_ST_TGT_HOLD &&
               fabs(sim_cell_v_mv(6) - 1250.0) < 25.0, "D7 %d, left at-target %d, restarted %d, cell %.0f mV, state %d",
               st2, left, restarted, sim_cell_v_mv(6), S(6, 1));
    }
    target_run("target job: NiMH down to 1.30 V", 4, CELL_NIMH, 2000, 0.95, 9, 1300, 1000, 1000, 25.0);
}

/* NiMH charge with a capacity cut-off: ends at the set mAh, finish 6. A charge
 * target for a Ni type, or a capacity out of range, is refused. */
static void sc_slot_ni_cap(void)
{
    const int s = 1;
    int st, bad_v, bad_c, cap;
    begin();
    g_step = 5;
    bad_v = send_d6c(s, 1, JOB_FLAG_START, 0, 9, 1600, 10, 0, 1000, 500, 300);
    bad_c = send_d6c(s, 2, JOB_FLAG_START, 0, 9, 0, 10, 0, 1000, 500, 6000);
    st = send_d6c(s, 3, JOB_FLAG_START, 0, 9, 0, 10, 0, 1000, 500, 300);
    sim_cell_set((unsigned)s, CELL_NIMH, 2000, 0.2, 60);           /* far from full: no -dV before 300 mAh */
    until_state(s, 4, 4, 3600000);
    cap = s32(s, 23);
    trace("end", s);
    report("slot job: NiMH capacity cut-off 300 mAh", bad_v == 1 && bad_c == 1 && st == 0 && S(s, 1) == 4 &&
           S(s, 6) == CFG_FINISH_CAP_SET && cap >= 300 && cap <= 310,
           "D7 %d/%d/%d state=%d finish=%d cap=%d mAh t=%us", bad_v, bad_c, st, S(s, 1), S(s, 6), cap,
           (unsigned)(sim_now() / 1000));
}

/* Ni voltage stop: 1650 mV instead of the type's 1550, for a slot job and a D4
 * job alike, checked on the rest voltage. A cell whose loaded voltage sits at
 * about 1.6 V keeps charging under either job. */
static void sc_slot_ni_vstop(void)
{
    const int s = 6;
    int fin_own, fin_d4, cap_own, cap_d4;
    double vmax_own;
    begin();
    g_step = 5; g_type = 9; g_cur = 1000;
    send_d6c(s, 1, JOB_FLAG_START, 0, 9, 0, 10, 0, 1000, 500, 600);
    sim_cell_set((unsigned)s, CELL_NIMH, 2000, 0.3, 250);               /* about 1.6 V at 1 A */
    until_state(s, 4, 4, 3600000);
    fin_own = S(s, 6); cap_own = s32(s, 23); vmax_own = sim_max_v_mv((unsigned)s);
    begin();
    g_step = 5; g_type = 9; g_cur = 1000;
    sim_cell_set((unsigned)s, CELL_NIMH, 2000, 0.3, 250);
    until_state(s, 4, 4, 3600000);
    fin_d4 = S(s, 1) == 4 ? S(s, 6) : 0; cap_d4 = s32(s, 23);
    report("Ni voltage stop 1.65 V, slot job and D4", fin_own == CFG_FINISH_CAP_SET && cap_own >= 600 && vmax_own < 1750 &&
           fin_d4 != 1 && cap_d4 >= 600,
           "slot job finish=%d at %d mAh (max terminal %.0f mV); D4 job finish=%d at %d mAh", fin_own, cap_own, vmax_own,
           fin_d4, cap_d4);
}

/* A small -dV on a noisy slot: slot job NiMH, -dV 4 mV, the voltage reading
 * scattering by +-12 mV. Before the tick means and the mean of the last rest
 * voltages, the peak caught the highest scatter and the charge ended on -dV
 * with the cell about half full (first board). It must now run until the cell
 * is nearly full. */
static void sc_slot_ni_small_dv(void)
{
    const int s = 1;
    int st, fin, cap;
    double soc;
    begin();
    g_step = 5;
    sim_v_noise((unsigned)s, 12.0, 0.0, 0.0);
    st = send_d6(s, 1, JOB_FLAG_START, 0, 9, 0, 4, 0, 1000, 500);
    sim_cell_set((unsigned)s, CELL_NIMH, 2000, 0.2, 60);
    until_state(s, 4, 4, 3 * 3600000);
    fin = S(s, 1) == 4 ? S(s, 6) : -1;
    cap = s32(s, 23);
    soc = sim_cell_soc((unsigned)s);
    trace("end", s);
    report("slot job: NiMH -dV 4 mV on a noisy slot", st == 0 && fin >= 0 && soc > 0.85,
           "D7 %d finish=%d cap=%d mAh cell soc=%.2f t=%us", st, fin, cap, soc, (unsigned)(sim_now() / 1000));
}

/* The power budget cuts a running NiMH charge from 1 A to a fraction of it
 * after the -dV holdoff. The rest voltage falls with the current; -dV must
 * start over at the new current instead of ending the charge (first board:
 * every slot cut to about 0.2 A, one 2000 mAh cell ended at 54 mAh). */
static void sc_ni_current_cut(void)
{
    const int s = 5;
    int ran, fin, cap;
    uint32_t t;
    begin();
    g_step = 5; g_type = 9; g_cur = 1000;
    sim_cell_set((unsigned)s, CELL_NIMH, 2000, 0.2, 60);
    run_ms(150000);
    ran = S(s, 1) == 3 && s16(s, 9) > 900;
    g_budget = 700;                                             /* 400 mW after the reserve: about 0.2 A */
    for (t = 0; t < 900000 && S(s, 1) == 3; t += 1000) run_ms(1000);
    fin = S(s, 1) == 4 ? S(s, 6) : -1;
    cap = s32(s, 23);
    report("NiMH: a current cut does not end the charge on -dV", ran && S(s, 1) == 3,
           "ran at 1 A %d, then state=%d finish=%d I=%d mA cap=%d mAh", ran, S(s, 1), fin, s16(s, 9), cap);
}

static void sc_slot_jobs(void)
{
    const int sd = 2, sc = 3, sn = 4, sg = 5;
    int okp, st_d, st_c, st_n, bad1, bad2, bad3, rep, aborted_own = 0, aborted_glob = 0, n_started = 0;
    int imax_d = 0, imax_c = 0, left_done = 0, vend_d;
    uint32_t t;
    begin();                                             /* D4: charge, Li-Ion, 1000 mA */
    g_step = 5;
    st_d = send_d6(sd, 1, JOB_FLAG_START, 1, 9, 0, 0, 1000, 1000, 500);           /* NiMH discharge to 1.000 V, 500 mA */
    st_c = send_d6(sc, 7, JOB_FLAG_START, 0, 2, 4000, 0, 0, 800, 500);            /* Li-Ion charge to 4.000 V, 800 mA */
    st_n = send_d6(sn, 3, 0, JOB_TASK_NONE, 0, 0, 0, 0, 0, 0);                    /* no job */
    bad1 = send_d6(6, 9, JOB_FLAG_START, 0, 2, 4300, 0, 0, 1000, 500);            /* above the Li-Ion target */
    bad2 = send_d6(6, 9, JOB_FLAG_START, 1, 9, 0, 0, 700, 1000, 500);             /* cut-off below 0.8 V */
    bad3 = send_d6(6, 9, JOB_FLAG_START, 1, 9, 0, 25, 0, 1000, 1200);             /* -dV and discharge current */
    okp = st_d == 0 && st_c == 0 && st_n == 0 && bad1 == 1 && bad2 == 1 && bad3 == 1;
    report("D6 accepted / out of range rejected", okp, "D7 status %d %d %d, bad %d %d %d", st_d, st_c, st_n, bad1, bad2, bad3);

    sim_cell_set(sd, CELL_NIMH, 150, 0.6, 80);
    sim_cell_set(sc, CELL_LIION, 300, 0.4, 100);
    sim_cell_set(sn, CELL_LIION, 2000, 0.5, 100);
    sim_cell_set(sg, CELL_LIION, 2000, 0.5, 100);
    for (t = 0; t < 7200000; t += 100) {
        run_ms(100);
        if (t == 30000) g_task = 1;                      /* D4 task change: only slot sg follows */
        if (t >= 30000 && t < 33000) {
            if (S(sd, 1) == 0 || S(sc, 1) == 0) aborted_own = 1;
            if (S(sg, 1) == 0) aborted_glob = 1;
        }
        if (t > 2000 && S(sn, 1) != 0) n_started = 1;
        if (S(sd, 1) == 5 && -s16(sd, 9) > imax_d) imax_d = -s16(sd, 9);
        if (S(sc, 1) == 3 && s16(sc, 9) > imax_c) imax_c = s16(sc, 9);
        if (S(sd, 1) == 6 && S(sc, 1) == 4) break;
    }
    trace("dis", sd);
    trace("chg", sc);
    vend_d = u16(sd, 7);
    report("slot job: NiMH discharge to 1.000 V", S(sd, 1) == 6 && vend_d < 1150 && vend_d > 750 && imax_d > 440 && imax_d < 540,
           "state=%d V_end=%d mV I_max=%d mA cap=%d mAh", S(sd, 1), vend_d, imax_d, s32(sd, 23));
    report("slot job: Li-Ion charge to 4.000 V", S(sc, 1) == 4 && S(sc, 6) == 1 && sim_max_v_mv(sc) <= 4110 && imax_c > 700 && imax_c < 850,
           "state=%d finish=%d V_end=%d mV max terminal %.0f mV I_max=%d mA", S(sc, 1), S(sc, 6), u16(sc, 7), sim_max_v_mv(sc), imax_c);
    report("slot jobs kept on D4 task change", !aborted_own && aborted_glob && S(sg, 1) == 5,
           "own aborted=%d, D4 slot aborted=%d now state %d", aborted_own, aborted_glob, S(sg, 1));
    report("slot job 'none' starts nothing", !n_started && S(sn, 1) == 0 && S(sn, 3) == 1 && S(sn, 33) == 3 && S(sc, 33) == 7,
           "state=%d presence=%d gen s[33]=%d / %d", S(sn, 1), S(sn, 3), S(sn, 33), S(sc, 33));

    rep = send_d6(sc, 7, JOB_FLAG_START, 0, 2, 4000, 0, 0, 800, 500);             /* repeated frame */
    run_ms(1500);
    okp = rep == 0 && S(sc, 1) == 4;
    rep = send_d6(sc, 8, JOB_FLAG_START, 0, 2, 4100, 0, 0, 800, 500);             /* new job: starts again */
    for (t = 0; t < 2000; t += 100) { run_ms(100); if (S(sc, 1) != 4) left_done = 1; }
    report("slot job: repeat ignored, new gen restarts", okp && rep == 0 && left_done, "repeat kept state 4, new gen left done=%d", left_done);
}

/* D6 without the start flag, same task and type: a running slot job takes
 * the new current at once and goes on (no restart, capacity kept). A
 * discharge slot follows its new discharge current the same way. */
static void sc_slot_current_change(void)
{
    const int sc = 2, sd = 6;
    int st1, st2, st3, st4, ic1, ic2, id1, id2, cap1, cap2, restarted = 0;
    uint32_t t;
    begin();
    g_step = 5;
    st1 = send_d6(sc, 1, JOB_FLAG_START, 0, 2, 0, 0, 0, 800, 500);       /* Li-Ion charge, 800 mA */
    st2 = send_d6(sd, 1, JOB_FLAG_START, 1, 2, 0, 0, 0, 1000, 400);      /* Li-Ion discharge, 400 mA */
    sim_cell_set(sc, CELL_LIION, 3000, 0.3, 100);
    sim_cell_set(sd, CELL_LIION, 3000, 0.7, 100);
    run_ms(15000);
    ic1 = s16(sc, 9); id1 = -s16(sd, 9); cap1 = s32(sc, 23);
    st3 = send_d6(sc, 2, 0, 0, 2, 0, 0, 0, 1200, 500);
    st4 = send_d6(sd, 2, 0, 1, 2, 0, 0, 0, 1000, 700);
    for (t = 0; t < 8000; t += 20) {
        run_ms(20);
        if (S(sc, 1) != 3 || S(sd, 1) != 5) restarted = 1;
    }
    ic2 = s16(sc, 9); id2 = -s16(sd, 9); cap2 = s32(sc, 23);
    report("slot job: current change without restart", st1 == 0 && st2 == 0 && st3 == 0 && st4 == 0 && !restarted &&
           ic1 > 700 && ic1 < 850 && ic2 > 1100 && ic2 < 1260 && id1 > 340 && id1 < 450 && id2 > 620 && id2 < 760 &&
           cap2 > cap1,
           "charge %d -> %d mA, discharge %d -> %d mA, cap %d -> %d mAh, restarted=%d", ic1, ic2, id1, id2, cap1, cap2,
           restarted);
}

/* A NiMH cell stays present from the find through the start of the charge
 * (first board: a cell showed for about a second, then the slot read empty). */
static void sc_present_stays(void)
{
    static const int cur[3] = { 300, 1000, 1500 };
    int k;
    for (k = 0; k < 3; k++) {
        int slot = 2, seen = 0, lost = 0, st_max = 0;
        uint32_t t;
        begin();
        g_type = 9; g_cur = cur[k];
        sim_cell_set((unsigned)slot, CELL_NIMH, 2000, 0.5, 60);
        for (t = 0; t < 40000; t += 100) {
            run_ms(100);
            if (!g_st[slot].valid) continue;
            if (S(slot, 3) == 1) seen = 1;
            else if (seen) lost = 1;
            if (S(slot, 1) > st_max) st_max = S(slot, 1);
            if (g_verbose && (t % 1000 == 0 || (seen && S(slot, 3) != 1))) trace("present", slot);
        }
        report("NiMH cell stays present through the charge start", seen && !lost && (S(slot, 1) == 3 || S(slot, 1) == 4),
               "I=%d mA: seen=%d lost=%d state=%d V=%d I=%d cell I=%.0f", cur[k], seen, lost, S(slot, 1), u16(slot, 7), s16(slot, 9), sim_cell_i_ma((unsigned)slot));
    }
}

int main(int argc, char **argv)
{
    int i;
    const char *filter = 0;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--verbose")) g_verbose = 1;
        else if (!strcmp(argv[i], "--board-sense")) g_board_sense = 1;
        else if (!strcmp(argv[i], "--diode")) { g_board_sense = 1; g_diode = 1; }
        else filter = argv[i];
    }
#define RUN(f) do { if (!filter || strstr(#f, filter)) f(); } while (0)
    RUN(sc_discovery);
    RUN(sc_d4_exact);
    RUN(sc_nobattery);
#ifdef CFG_DETECT_ONLY
    RUN(sc_detect_hold);
    RUN(sc_detect_empty);
    RUN(sc_detect_removal);
    RUN(sc_detect_no_charge);
    RUN(sc_fe_ac_f0);
    printf("%s (%d failed)\n", g_fail ? "FAILED" : "ALL PASSED", g_fail);
    return g_fail ? 1 : 0;
#endif
    RUN(sc_present_stays);
    RUN(sc_charges);
    if (!filter || strstr("sc_discharge", filter)) {
        sc_discharge("NiMH discharge to cutoff", 9, CELL_NIMH, 100, 0.7, 80, 400, 900);
        sc_discharge("Li-ion discharge to cutoff", 2, CELL_LIION, 100, 0.5, 100, 500, 3100);
    }
    RUN(sc_analysis);
    RUN(sc_cycle);
    RUN(sc_task_change);
    RUN(sc_current_change);
    RUN(sc_slot_current_change);
    RUN(sc_removal);
    RUN(sc_removal_phase);
    RUN(sc_noisy_slot);
    RUN(sc_overtemp);
    RUN(sc_caplimit);
    RUN(sc_high_v_start);
    RUN(sc_undervoltage);
    RUN(sc_fe_ac_f0);
    RUN(sc_task5);
    RUN(sc_ocp);
    RUN(sc_zero_reject);
    RUN(sc_d4_range);
    RUN(sc_vin_fast);
    RUN(sc_link_loss);
    RUN(sc_adc_stall);
    RUN(sc_open_ntc);
    RUN(sc_stuck_sense);
    RUN(sc_gain);
    RUN(sc_rint_high);
    RUN(sc_auto_ceiling);
    RUN(sc_runaway);
    RUN(sc_rint_start);
    RUN(sc_slot_jobs);
    RUN(sc_slot_ni_cap);
    RUN(sc_slot_ni_vstop);
    RUN(sc_slot_ni_small_dv);
    RUN(sc_ni_current_cut);
    RUN(sc_slot_cycle);
    RUN(sc_slot_target);
    printf("%s (%d failed)\n", g_fail ? "FAILED" : "ALL PASSED", g_fail);
    return g_fail ? 1 : 0;
}
