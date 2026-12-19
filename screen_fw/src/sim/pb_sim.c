/*
 * pb_sim.c - simulated stock power boards (see pb_sim.h).
 *
 * Protocol behaviour (docs/power_board_protocol.md):
 *   D0  every board forgets its address
 *   D2  the first board without an address whose chain input is high takes
 *       the address and answers D3; its chain output goes high 50 ms later
 *   D4  to the board's own address: settings in, D5 status of one slot out.
 *       A changed task or battery type aborts the running jobs, a changed
 *       current applies at once; any change counts as a settings flash write
 *       (logged on stderr, so jittering settings are easy to spot)
 *   auto start 500 ms after insertion; a finished slot waits for removal
 *   D6  per-slot job, as power_fw answers it (protocol doc 11): D7 status,
 *       the slot's job in D5 s[33], D3 byte 23 = 1. A slot with its own job
 *       ignores the D4 task, type and current. pbsim_set_stock() makes a
 *       board behave like the stock firmware (no D6, D3 byte 23 = 0).
 *       Task 6 (cycle job, power_fw 0.2.2.0: D3 byte 23 bit 1): cycles x
 *       (discharge, rest, charge, rest), no rest after the last charge;
 *       states 17/18/19 (discharge, charge, rest), 20 done; D5 s[34] cycle,
 *       s[35] cycles, s[36..37] capacity of the last discharge.
 *       Task 7 (target job, power_fw 0.2.3.0: D3 byte 23 bit 2): charge or
 *       discharge to the voltage in the charge target field with a current
 *       proportional to the distance, state 21; within 5 mV state 22 (at
 *       target), back to 21 only beyond 50 mV. It never ends.
 *
 * Battery model, per slot: chemistry, capacity, state of charge, internal
 * resistance, open-circuit voltage curve, temperature.
 *   charge     Li types and NiZn: constant current up to the type's charge
 *              voltage, then constant voltage until the current falls to a
 *              tenth of the set current (finish code 1). Ni types: constant
 *              current until full (finish code 2, "-dV").
 *   discharge  constant current (at most 1 A) down to the cut-off voltage
 *   analysis   charge, then discharge; activation: discharge, charge,
 *              discharge, charge; Capacity Plus: discharge, then charge.
 *              Capacity and energy restart at each phase.
 *   power      the board budget is shared by the running slots; each slot
 *              also limits its current to budget / voltage
 *   over-temperature (>= 61 C) stops a charge with finish code 3
 *   a cell whose voltage is already above the type's charge voltage + 100 mV
 *              when a charge starts is not charged: finish code 9 (power_fw
 *              CFG_FINISH_HIGH_V). With type Auto a cell between NiMH and Li
 *              voltage ends the same way (the stock board says code 1).
 *
 * Bootloader (docs/power_board_bootloader.md; the real one is not analysed,
 * so this follows what the stock screen firmware expects of it):
 *   F0  the application stops every job and resets into the bootloader: the
 *       address is lost, the board is rediscovered
 *   D2  answered like the application, but D3 is only "D3 00" (byte 1 = 0
 *       means bootloader; the rest of the real reply is unknown)
 *   F2  00 base size        erase, F3 00 <status>
 *   F4  00 address 128 B    write, F5 00 <address> <status>
 *   F6  35 00 base size sum verify, F7 35 <status>
 *   FC  CA                  FD, then the board starts the written image if
 *                           its info table is valid (its version is taken
 *                           from there); otherwise it stays in the bootloader
 *   Status 0 = ok. pbsim_fail_writes() makes the next writes fail.
 */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "link_protocol.h"
#include "pb_sim.h"

#define SLOTS 8
#define APP_BASE 0x3800u
#define APP_SIZE 0xB000u

typedef struct {
    int    present, chem, state, phase, cv, finish, type_used, hot;
    int    cyc_n, cyc_dis_mah;              /* cycle job: cycle that runs, last discharge */
    double rest_s;                          /* cycle job: rest left */
    double cap_mah, soc, r_ohm, temp;
    double idle_ms, v_mv, i_ma, cap_ctr, e_ctr, job_s, budget_mw, pin_mw;
    double fault_ms;                        /* stage fault: off and reported absent this long */
} cell_t;

typedef struct {                        /* per-slot job (D6); task 0xFE = follow D4 */
    uint8_t  gen, task, type, dv, cycles;
    uint16_t chg_mv, cut_mv, chg_ma, dis_ma, cap, rest_chg, rest_dis;
} sjob_t;

typedef struct {
    int          addressed;
    uint8_t      addr;
    uint32_t     addr_ms;
    link_frame_t rx;
    uint8_t      task, type;
    uint16_t     current, budget;
    int          flash_writes;
    double       temp;
    cell_t       c[SLOTS];
    int          in_boot;               /* running the bootloader */
    uint8_t      version[4];            /* of the application */
    int          fail_writes;           /* F4 frames still to fail */
    uint8_t      flash[APP_SIZE];       /* update region 0x3800..0xE7FF */
    int          stock;                 /* no per-slot jobs */
    sjob_t       sj[SLOTS];
    uint8_t      fault[SLOTS];          /* D5 s[31] of power_fw: reason, count, bit 7 set while off */
} board_t;

static board_t  s_b[PBSIM_MAX_BOARDS];
static int      s_nb = 1;
static int      s_speed = 1;
static uint32_t s_now, s_last;
static uint8_t  s_tx[16384];
static int      s_tx_head, s_tx_tail;

/* ---- chemistry ---------------------------------------------------------- */
static int is_li(int type) { return type >= 1 && type <= 4; }

static void limits(int type, double *full, double *cut)
{
    static const int f[10] = { 4200, 4350, 4200, 3650, 4200, 1900, 1680, 1550, 1550, 1550 };
    static const int c[10] = { 3100, 3300, 3100, 2900, 2900, 1300, 900, 900, 900, 900 };
    if (type < 0 || type > 9) type = 0;
    *full = f[type];
    *cut = c[type];
}

static double ocv(int chem, double soc)
{
    static const double li[11]   = { 3000, 3450, 3550, 3620, 3680, 3740, 3820, 3900, 3980, 4070, 4170 };
    static const double lihv[11] = { 3000, 3480, 3580, 3660, 3730, 3800, 3890, 3980, 4080, 4180, 4300 };
    static const double lfp[11]  = { 2800, 3100, 3200, 3240, 3260, 3280, 3290, 3300, 3320, 3350, 3450 };
    static const double ni[11]   = { 1000, 1170, 1210, 1230, 1250, 1270, 1290, 1310, 1340, 1380, 1420 };
    static const double nizn[11] = { 1400, 1580, 1620, 1650, 1680, 1700, 1720, 1750, 1780, 1820, 1850 };
    const double *t = chem == 1 ? lihv : chem == 2 ? li : chem == 3 ? lfp : chem == 5 ? nizn : ni;
    double x = soc * 10.0;
    int i;
    if (x <= 0) return t[0] - (chem >= 5 ? 150 : 400) * (x < -0.5 ? 1 : -x * 2);
    if (x >= 10) return t[10] + (chem >= 6 ? 20 : 0);
    i = (int)x;
    return t[i] + (t[i + 1] - t[i]) * (x - i);
}

/* ---- jobs ---------------------------------------------------------------- */
typedef struct { const char *phases; int run, done; } job_t;

static job_t job_of(int task)
{
    job_t j;
    switch (task) {
    case 1:  j.phases = "D";    j.run = 5;  j.done = 6;  break;
    case 2:  j.phases = "DCDC"; j.run = 13; j.done = 14; break;
    case 3:  j.phases = "CD";   j.run = 11; j.done = 12; break;
    case 4:  j.phases = "DC";   j.run = 15; j.done = 16; break;
    case 6:  j.phases = "DC";   j.run = 17; j.done = 20; break;    /* cycle job: see cycle_end */
    case 7:  j.phases = "T";    j.run = 21; j.done = 22; break;    /* target job: see target_step */
    default: j.phases = "C";    j.run = 3;  j.done = 4;  break;
    }
    return j;
}

static int running(int st)
{
    return st == 3 || st == 5 || st == 11 || st == 13 || st == 15 || (st >= 17 && st <= 19) || st == 21 || st == 22;
}

/* What a slot runs: its own job, or the board's D4 settings */
static const sjob_t *own(const board_t *b, const cell_t *c)
{
    const sjob_t *j = &b->sj[c - b->c];
    return j->task != 0xFE ? j : 0;
}
static int eff_task(const board_t *b, const cell_t *c) { return own(b, c) ? own(b, c)->task : b->task; }
static int eff_type(const board_t *b, const cell_t *c) { return own(b, c) ? own(b, c)->type : b->type; }
static double eff_chg_ma(const board_t *b, const cell_t *c) { return own(b, c) ? own(b, c)->chg_ma : b->current; }
static double eff_dis_ma(const board_t *b, const cell_t *c) { return own(b, c) ? own(b, c)->dis_ma : b->current; }

static void reset_job(cell_t *c)
{
    c->state = 0;
    c->phase = 0;
    c->cv = 0;
    c->finish = 0;
    c->idle_ms = 0;
    c->i_ma = 0;
    c->cap_ctr = c->e_ctr = c->job_s = 0;
    c->cyc_n = c->cyc_dis_mah = 0;
    c->rest_s = 0;
}

/* power_fw: the rest voltage at the start of a charge phase is already at or
 * above the target + 100 mV (CFG_OVERVOLT_MV): nothing was ever charged, so
 * the end is code 9, not "Full" */
static int high_at_start(const board_t *b, const cell_t *c)
{
    double o = ocv(c->chem, c->soc), full, cut;
    limits(c->type_used, &full, &cut);
    if (!eff_type(b, c) && !is_li(c->chem)) return o >= 1570.0;      /* Auto: unknown band */
    if (c->type_used >= 6 && full < 1650.0) full = 1650.0;   /* power_fw Ni voltage stop (CFG_NI_VSTOP_MV) */
    return o >= full + 100.0;
}

static void high_end(cell_t *c, int done_state)
{
    c->state = done_state;
    c->finish = 9;
    c->i_ma = 0;
    c->cv = 0;
}

static void start_job(board_t *b, cell_t *c)
{
    job_t j;
    reset_job(c);
    j = job_of(eff_task(b, c));
    c->state = j.run;
    if (eff_task(b, c) == 6) c->cyc_n = 1;
    c->type_used = eff_type(b, c) ? eff_type(b, c) : (is_li(c->chem) ? 4 : 6);
    if (j.phases[0] == 'C' && high_at_start(b, c)) high_end(c, 4);
}

/* Cycle job: a phase ended. Discharge: rest, then charge. Charge: the job is
 * done after the last cycle, else rest, then the next discharge. */
static void cycle_end(board_t *b, cell_t *c, int finish)
{
    const sjob_t *o = own(b, c);
    c->cv = 0;
    c->i_ma = 0;
    if (c->state == 17) {
        c->cyc_dis_mah = (int)lround(c->cap_ctr);
        c->phase = 1;
        c->state = 19;
        c->rest_s = o->rest_dis;
    } else if (c->cyc_n >= o->cycles) {
        c->state = 20;
        c->finish = finish;
    } else {
        c->phase = 0;
        c->state = 19;
        c->rest_s = o->rest_chg;
    }
}

static void end_phase(board_t *b, cell_t *c, int finish)
{
    job_t j = job_of(eff_task(b, c));
    if (eff_task(b, c) == 6) { cycle_end(b, c, finish); return; }
    c->cv = 0;
    c->i_ma = 0;
    if (c->state == j.run && j.phases[c->phase + 1]) {
        c->phase++;
        c->cap_ctr = c->e_ctr = 0;
        if (j.phases[c->phase] == 'C' && high_at_start(b, c)) high_end(c, 4);
        return;
    }
    c->state = j.done;
    c->finish = finish;
}

static void cell_step(board_t *b, cell_t *c, double dt, double slot_budget)
{
    double full, cut, o, i;
    c->budget_mw = 0;
    c->pin_mw = 0;
    if (!c->present) return;
    if (c->fault_ms > 0) {                                  /* power_fw stage fault: off, then found again */
        c->fault_ms -= dt * 1000.0;
        c->i_ma = 0;
        if (c->fault_ms > 0) return;
        c->fault_ms = 0;
        b->fault[c - b->c] &= 0x7F;
        c->idle_ms = 0;                                     /* the job starts over */
    }

    if (c->state == 0) {
        c->idle_ms += dt * 1000.0;
        if (c->idle_ms > 500.0 && eff_task(b, c) != 0xFF) start_job(b, c);
    }
    o = ocv(c->chem, c->soc);
    limits(c->type_used, &full, &cut);
    if (own(b, c) && own(b, c)->type == c->type_used) {     /* the slot job's voltages */
        if (own(b, c)->chg_mv) full = own(b, c)->chg_mv;
        if (own(b, c)->cut_mv) cut = own(b, c)->cut_mv;
    }

    if (c->state == 21 || c->state == 22) {                 /* target job */
        double tgt = own(b, c) ? own(b, c)->chg_mv : o, err = o - tgt, a = fabs(err);
        double k = c->type_used >= 6 ? 10.0 : 3.0;
        c->job_s += dt;
        c->budget_mw = slot_budget;
        if (a <= 5.0) {
            c->state = 22;
            c->i_ma = 0;
        } else {
            i = a * k;
            if (i < 50.0) i = 50.0;
            if (err > 0) { if (i > eff_dis_ma(b, c)) i = eff_dis_ma(b, c); c->i_ma = -i; }
            else         { if (i > eff_chg_ma(b, c)) i = eff_chg_ma(b, c); c->i_ma = i; }
            if (a > 50.0) c->state = 21;
        }
        c->v_mv = o + c->i_ma * c->r_ohm;
        c->soc += c->i_ma * dt / 3600.0 / c->cap_mah;
        if (c->i_ma > 0) c->pin_mw = c->v_mv * c->i_ma / 1000.0 / 0.88;
        c->cap_ctr += c->i_ma * dt / 3600.0;                /* net: + charged, - discharged */
        c->e_ctr += c->v_mv * fabs(c->i_ma) / 1e6 * dt / 3600.0 * 1000.0;
    } else if (c->state == 19) {                            /* cycle job: rest */
        c->job_s += dt;
        c->i_ma = 0;
        c->v_mv = o;
        c->rest_s -= dt;
        if (c->rest_s <= 0) {
            c->cap_ctr = c->e_ctr = 0;
            if (c->phase == 1) {
                c->state = 18;
                if (high_at_start(b, c)) high_end(c, 4);
            } else {
                c->cyc_n++;
                c->state = 17;
            }
        }
    } else if (running(c->state)) {
        char ph = eff_task(b, c) == 6 ? (c->state == 17 ? 'D' : 'C') : job_of(eff_task(b, c)).phases[c->phase];
        c->job_s += dt;
        c->budget_mw = slot_budget;
        if (ph == 'C') {
            double iset = eff_chg_ma(b, c), ipow = slot_budget * 1000.0 / (c->v_mv > 500 ? c->v_mv : 500);
            double imax = iset < ipow ? iset : ipow;
            if (c->type_used <= 5) {                         /* CC/CV: Li types and NiZn */
                i = imax;
                if (!c->cv && o + i * c->r_ohm >= full) c->cv = 1;
                if (c->cv) {
                    i = (full - o) / c->r_ohm;
                    if (i > imax) i = imax;
                    if (i < 0) i = 0;
                }
                c->i_ma = i;
                c->v_mv = o + i * c->r_ohm;
                if (c->cv && i < iset / 10.0) end_phase(b, c, 1);
            } else {                                          /* Ni: CC until -dV */
                c->i_ma = imax;
                c->v_mv = o + imax * c->r_ohm;
                if (own(b, c) && own(b, c)->cap && c->cap_ctr >= own(b, c)->cap) end_phase(b, c, 6);
                else if (c->soc >= 1.0) end_phase(b, c, 2);
                else if (c->v_mv > full) end_phase(b, c, 1);
            }
            c->soc += c->i_ma * dt / 3600.0 / c->cap_mah;
            c->pin_mw = c->v_mv * c->i_ma / 1000.0 / 0.88;
        } else {
            i = eff_dis_ma(b, c) > 1000 ? 1000 : eff_dis_ma(b, c);
            c->i_ma = -i;
            c->v_mv = o - i * c->r_ohm;
            c->soc -= i * dt / 3600.0 / c->cap_mah;
            if (c->v_mv <= cut) end_phase(b, c, 0);
        }
        c->cap_ctr += fabs(c->i_ma) * dt / 3600.0;
        c->e_ctr += c->v_mv * fabs(c->i_ma) / 1e6 * dt / 3600.0 * 1000.0;
    } else {
        c->i_ma = 0;
        c->v_mv = o;
    }

    /* temperature: I^2 heating, 90 s time constant */
    {
        double a = fabs(c->i_ma) / 1000.0, target = 26.0 + 14.0 * a * a, k = dt / 90.0;
        if (k > 1) k = 1;
        c->temp += (target - c->temp) * k;
        if (c->hot) c->temp = 70.0;
    }
    if (running(c->state) && c->temp >= 61.0) {
        c->state = 4;                                    /* over temperature */
        c->finish = 3;
        c->i_ma = 0;
    }
}

static void board_step(board_t *b, double dt)
{
    int active = 0;
    double total = 0;
    for (int k = 0; k < SLOTS; k++)
        if (b->c[k].present && running(b->c[k].state)) active++;
    for (int k = 0; k < SLOTS; k++) {
        cell_step(b, &b->c[k], dt, (double)b->budget / (active ? active : 1));
        total += b->c[k].pin_mw;
    }
    {
        double target = 27.0 + total / 1000.0 * 0.8, k = dt / 120.0;
        if (k > 1) k = 1;
        b->temp += (target - b->temp) * k;
    }
}

void pbsim_step(uint32_t now_ms)
{
    double dt;
    s_now = now_ms;
    if (!s_last) s_last = now_ms;
    dt = (double)(now_ms - s_last) / 1000.0 * s_speed;
    s_last = now_ms;
    while (dt > 0) {
        double d = dt > 0.25 ? 0.25 : dt;
        for (int i = 0; i < s_nb; i++) board_step(&s_b[i], d);
        dt -= d;
    }
}

/* ---- bus ------------------------------------------------------------------- */
static void send(uint8_t src, const uint8_t *data, int len)
{
    link_tx_t tx;
    uint8_t out[2 * (LINK_MAX_DATA + 4)];
    int n;
    tx.src = src;
    tx.dst = LINK_ADDR_HOST;
    tx.len = (uint8_t)len;
    memcpy(tx.data, data, (size_t)len);
    n = Link_EncodeFrame(&tx, out);
    for (int i = 0; i < n; i++) {
        int next = (s_tx_head + 1) % (int)sizeof s_tx;
        if (next == s_tx_tail) break;                /* full: drop */
        s_tx[s_tx_head] = out[i];
        s_tx_head = next;
    }
}

int pbsim_tx_read(uint8_t *buf, int max)
{
    int n = 0;
    while (n < max && s_tx_tail != s_tx_head) {
        buf[n++] = s_tx[s_tx_tail];
        s_tx_tail = (s_tx_tail + 1) % (int)sizeof s_tx;
    }
    return n;
}

static void put16(uint8_t *p, int v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void put32(uint8_t *p, long v) { put16(p, (int)(v & 0xFFFF)); put16(p + 2, (int)((v >> 16) & 0xFFFF)); }

static void reply_d5(board_t *b, int slot)
{
    uint8_t d[39];
    cell_t *c = &b->c[slot & 7];
    double soc = c->soc < 0 ? 0 : c->soc > 1 ? 1 : c->soc;
    int seen = c->present && !(c->fault_ms > 0);
    memset(d, 0, sizeof d);
    d[0] = 0xD5;
    d[1] = (uint8_t)(slot & 7);
    d[2] = (uint8_t)c->state;
    d[3] = (uint8_t)(seen ? eff_type(b, c) ? eff_type(b, c) : c->type_used : eff_type(b, c));
    d[4] = (uint8_t)(seen ? 1 : 4);
    d[5] = (uint8_t)(int8_t)lround(seen ? c->temp : b->temp - 2);
    d[6] = (uint8_t)(int8_t)lround(b->temp);
    d[7] = (uint8_t)(c->state == 4 ? c->finish : lround(soc * 100));
    if (seen) {
        put16(&d[8], (int)lround(c->v_mv));
        put16(&d[10], (int)lround(c->i_ma));
        put16(&d[12], (int)lround(c->i_ma));
        put16(&d[14], c->job_s >= 5 || !running(c->state) ? (int)lround(c->r_ohm * 1000) : 0);
        put16(&d[16], (int)lround(c->v_mv * fabs(c->i_ma) / 1000));
        put16(&d[18], (int)lround(c->budget_mw));
        put16(&d[20], (int)lround(c->pin_mw));
        put16(&d[22], (int)lround(c->e_ctr));
        put32(&d[24], lround(c->cap_ctr));
        put32(&d[28], lround(c->job_s));
    }
    if (!b->stock) d[32] = b->fault[slot & 7];           /* s[31]: last stage fault */
    if (!b->stock) d[34] = b->sj[slot & 7].gen;          /* s[33]: the slot's job */
    if (!b->stock && seen && c->cyc_n && eff_task(b, c) == 6) {   /* s[34..37]: cycle job */
        d[35] = (uint8_t)c->cyc_n;
        d[36] = own(b, c)->cycles;
        put16(&d[37], c->cyc_dis_mah);
    }
    send(b->addr, d, sizeof d);
}

static uint32_t get32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }

/* A reset: the address is lost (RAM), the chain output goes low. */
static void board_reset(board_t *b)
{
    b->addressed = 0;
    b->addr = 0;
    b->rx.my_addr = 0;
}

/* The info table of the written image, found like the stock firmware does
 * (vector slot 7); its software version, or 0 if the table is not valid. */
static int image_version(const board_t *b, uint8_t ver[4])
{
    uint32_t t = get32(&b->flash[7 * 4]);
    const uint8_t *p;
    if (t < APP_BASE || t > APP_BASE + APP_SIZE - 28u || (t & 3u)) return 0;
    p = &b->flash[t - APP_BASE];
    if (get32(p) != 0xAA55CC33u || get32(p + 0x14) != APP_BASE || get32(p + 0x18) != APP_SIZE) return 0;
    memcpy(ver, p + 0x10, 4);
    return 1;
}

/* Bootloader commands to this board's address; 1 if handled. */
static int boot_handle(int k, const link_frame_t *f)
{
    board_t *b = &s_b[k];
    const uint8_t *d = f->data;
    uint8_t r[8];
    if (!b->in_boot || !b->addressed || f->dst != b->addr) return 0;

    switch (d[0]) {
    case 0xF2:                                             /* erase */
        memset(r, 0, sizeof r);
        r[0] = 0xF3;
        if (f->len < 10 || get32(&d[2]) != APP_BASE || get32(&d[6]) != APP_SIZE) r[2] = 1;
        else memset(b->flash, 0xFF, sizeof b->flash);
        send(b->addr, r, 3);
        return 1;
    case 0xF4: {                                           /* write 128 bytes */
        uint32_t a = f->len >= 6 ? get32(&d[2]) : 0;
        memset(r, 0, sizeof r);
        r[0] = 0xF5;
        memcpy(&r[2], &d[2], 4);
        if (f->len != 6 + 128 || a < APP_BASE || a + 128u > APP_BASE + APP_SIZE || (a & 127u)) r[6] = 1;
        else if (b->fail_writes > 0) { b->fail_writes--; r[6] = 1; }
        else memcpy(&b->flash[a - APP_BASE], &d[6], 128);
        send(b->addr, r, 7);
        return 1;
    }
    case 0xF6: {                                           /* verify the word sum */
        uint32_t sum = 0;
        for (uint32_t i = 0; i < APP_SIZE; i += 4) sum += get32(&b->flash[i]);
        r[0] = 0xF7;
        r[1] = 0x35;
        r[2] = (f->len >= 15 && get32(&d[3]) == APP_BASE && get32(&d[7]) == APP_SIZE && get32(&d[11]) == sum) ? 0 : 1;
        send(b->addr, r, 3);
        return 1;
    }
    case 0xFC: {                                           /* start the application */
        uint8_t ver[4];
        r[0] = 0xFD;
        send(b->addr, r, 1);
        if (f->len >= 2 && d[1] == 0xCA && image_version(b, ver)) {
            memcpy(b->version, ver, 4);
            b->in_boot = 0;
            fprintf(stderr, "pbsim: board %d starts application %u.%u.%u.%u\n", k + 1, ver[0], ver[1], ver[2], ver[3]);
        }
        board_reset(b);
        return 1;
    }
    }
    return 0;
}

static void handle(int k, const link_frame_t *f)
{
    board_t *b = &s_b[k];
    if (boot_handle(k, f)) return;
    switch (f->data[0]) {
    case 0xF0:                                             /* reset into the bootloader */
        if (!b->in_boot) {
            for (int i = 0; i < SLOTS; i++) reset_job(&b->c[i]);
            fprintf(stderr, "pbsim: board %d enters its bootloader\n", k + 1);
        }
        b->in_boot = 1;
        board_reset(b);
        break;
    case 0x00: {
        static const uint8_t pong[2] = { 0x01, 0x01 };
        if (b->addressed && !b->in_boot) send(b->addr, pong, 2);
        break;
    }
    case 0xD0:
        board_reset(b);
        break;
    case 0xD2: {
        int chain_in = k == 0 || (s_b[k - 1].addressed && s_now - s_b[k - 1].addr_ms >= 50u);
        uint8_t d[31];
        if (b->addressed || !chain_in || f->len < 2) break;
        b->addressed = 1;
        b->addr = f->data[1];
        b->addr_ms = s_now;
        b->rx.my_addr = b->addr;
        memset(d, 0, sizeof d);
        d[0] = 0xD3;
        if (b->in_boot) {                                     /* bootloader: "D3 00" */
            send(b->addr, d, 2);
            break;
        }
        d[1] = 0x01;
        memcpy(&d[2], "NNXSLAVEP", 9);
        memcpy(&d[19], b->version, 4);
        d[23] = (uint8_t)(b->stock ? 0x00 : 0x07);            /* per-slot jobs (D6), cycle job, target job */
        d[24] = 0x00;                                         /* calibration valid */
        d[25] = 0x53; d[26] = 0x49; d[27] = 0x4D; d[28] = (uint8_t)('0' + k);
        send(b->addr, d, sizeof d);
        break;
    }
    case 0xD4: {
        uint8_t task, type;
        uint16_t budget, current;
        if (b->in_boot || !b->addressed || f->dst != b->addr || f->len < 8) break;
        budget = (uint16_t)(f->data[2] | f->data[3] << 8);
        task = f->data[4];
        type = f->data[5];
        current = (uint16_t)(f->data[6] | f->data[7] << 8);
        if (task != b->task || type != b->type) {
            for (int i = 0; i < SLOTS; i++)                /* slots with their own job keep it */
                if (running(b->c[i].state) && b->sj[i].task == 0xFE) reset_job(&b->c[i]);
        }
        if (task != b->task || type != b->type || current != b->current || budget != b->budget) {
            b->flash_writes++;
            fprintf(stderr, "pbsim: board %d settings write #%d: task %u type %u current %u mA budget %u mW\n",
                    k + 1, b->flash_writes, task, type, current, budget);
        }
        b->task = task; b->type = type; b->current = current; b->budget = budget;
        reply_d5(b, f->data[1]);
        break;
    }
    case 0xD6: {                                              /* per-slot job, as power_fw */
        const uint8_t *d = f->data;
        uint8_t r[4];
        int k2 = d[1], task;
        sjob_t *j;
        if (b->stock || b->in_boot || !b->addressed || f->dst != b->addr || f->len < 17) break;
        r[0] = 0xD7; r[1] = d[1]; r[2] = d[2]; r[3] = 0;
        task = d[4];
        if (k2 >= SLOTS || d[2] == 0) r[3] = 2;
        else if (d[2] != b->sj[k2].gen) {
            uint16_t chg = (uint16_t)(d[6] | d[7] << 8), cut = (uint16_t)(d[9] | d[10] << 8);
            uint16_t ic = (uint16_t)(d[11] | d[12] << 8), id = (uint16_t)(d[13] | d[14] << 8);
            uint16_t cap = (uint16_t)(d[15] | d[16] << 8);
            int cyc = f->len >= 22 ? d[17] : 0;
            uint16_t rc = f->len >= 22 ? (uint16_t)(d[18] | d[19] << 8) : 0;
            uint16_t rd = f->len >= 22 ? (uint16_t)(d[20] | d[21] << 8) : 0;
            if (task == 6 && (cyc < 1 || cyc > 100 || rc > 3600 || rd > 3600)) r[3] = 1;
            else if (task == 7 && (d[5] == 0 || d[5] > 9 || chg < 1000 || chg > 4350 || ic < 100 || ic > 1500 ||
                                   id < 100 || id > 1000)) r[3] = 1;
            else if ((task <= 4 || task == 6) && (d[5] > 9 || ic < 100 || ic > 1500 || id < 100 || id > 1000 ||
                              (cap && (cap < 100 || cap > 5000)) || (chg && d[5] >= 6) ||
                              (d[8] && (d[8] < 3 || d[8] > 20)) || (cut && cut < 800))) r[3] = 1;
            else if (task > 4 && task != 6 && task != 7 && task != 0xFE && task != 0xFF) r[3] = 1;
            else {
                j = &b->sj[k2];
                j->gen = d[2]; j->task = (uint8_t)task; j->type = d[5]; j->dv = d[8];
                j->chg_mv = chg; j->cut_mv = cut; j->chg_ma = ic; j->dis_ma = id; j->cap = cap;
                j->cycles = (uint8_t)cyc; j->rest_chg = rc; j->rest_dis = rd;
                if (d[3] & 1) reset_job(&b->c[k2]);
                fprintf(stderr, "pbsim: board %d slot %d job %u: task %u type %u %u/%u mV %u/%u mA cycles %d rests %u/%u s%s\n",
                        k + 1, k2 + 1, j->gen, j->task, j->type, chg, cut, ic, id, cyc, rc, rd,
                        (d[3] & 1) ? " (start)" : "");
            }
        }
        send(b->addr, r, 4);
        break;
    }
    default:
        break;
    }
}

void pbsim_rx(const uint8_t *data, int len)
{
    for (int i = 0; i < len; i++)
        for (int k = 0; k < s_nb; k++) {
            link_frame_t *f = Link_ParseByte(&s_b[k].rx, data[i]);
            if (f && f->len) handle(k, f);
        }
}

/* ---- control --------------------------------------------------------------- */
void pbsim_init(int boards)
{
    memset(s_b, 0, sizeof s_b);
    for (int k = 0; k < PBSIM_MAX_BOARDS; k++) {
        s_b[k].task = 0;            /* the settings stored in the board's flash */
        s_b[k].type = 0;
        s_b[k].current = 1000;
        s_b[k].budget = 17500;
        s_b[k].temp = 27.0;
        s_b[k].version[0] = 1;      /* stock application 1.2.0.7 */
        s_b[k].version[1] = 2;
        s_b[k].version[2] = 0;
        s_b[k].version[3] = 7;
        memset(s_b[k].flash, 0xFF, sizeof s_b[k].flash);
        for (int i = 0; i < SLOTS; i++) s_b[k].sj[i].task = 0xFE;
    }
    s_tx_head = s_tx_tail = 0;
    s_last = 0;
    pbsim_set_boards(boards);
}

void pbsim_set_boards(int n)
{
    if (n < 1) n = 1;
    if (n > PBSIM_MAX_BOARDS) n = PBSIM_MAX_BOARDS;
    s_nb = n;
    for (int k = 0; k < PBSIM_MAX_BOARDS; k++) {
        s_b[k].addressed = 0;
        s_b[k].addr = 0;
        memset(&s_b[k].rx, 0, sizeof s_b[k].rx);
    }
}

void pbsim_enter_boot(int board)
{
    if (board < 0 || board >= PBSIM_MAX_BOARDS) return;
    for (int i = 0; i < SLOTS; i++) reset_job(&s_b[board].c[i]);
    memset(s_b[board].flash, 0xFF, sizeof s_b[board].flash);
    s_b[board].in_boot = 1;
    board_reset(&s_b[board]);
}

void pbsim_fail_writes(int board, int n)
{
    if (board >= 0 && board < PBSIM_MAX_BOARDS) s_b[board].fail_writes = n;
}

void pbsim_set_stock(int board, int on)
{
    if (board < 0 || board >= PBSIM_MAX_BOARDS) return;
    s_b[board].stock = on;
    for (int i = 0; i < SLOTS; i++) memset(&s_b[board].sj[i], 0, sizeof(sjob_t)), s_b[board].sj[i].task = 0xFE;
    board_reset(&s_b[board]);
}

int pbsim_board_info(int board, uint8_t version[4])
{
    if (board < 0 || board >= PBSIM_MAX_BOARDS) return -1;
    memcpy(version, s_b[board].version, 4);
    return s_b[board].in_boot;
}

int  pbsim_boards(void)    { return s_nb; }
int  pbsim_speed(void)     { return s_speed; }
void pbsim_set_speed(int x) { s_speed = x < 1 ? 1 : x > 120 ? 120 : x; }

int pbsim_insert(int slot, int chem, int soc_pct)
{
    board_t *b;
    cell_t *c;
    if (slot < 0 || slot >= PBSIM_MAX_BOARDS * SLOTS) return 0;
    b = &s_b[slot / SLOTS];
    c = &b->c[slot % SLOTS];
    if (chem <= 0) chem = (b->type == 0 || b->type == 6) ? 9 : b->type == 4 ? 2 : b->type;
    memset(c, 0, sizeof *c);
    c->present = 1;
    c->chem = chem;
    switch (chem) {
    case 1:  c->cap_mah = 900;  c->r_ohm = 0.11; break;
    case 2:  c->cap_mah = 800;  c->r_ohm = 0.11; break;
    case 3:  c->cap_mah = 600;  c->r_ohm = 0.08; break;
    case 5:  c->cap_mah = 1500; c->r_ohm = 0.07; break;
    case 7:  c->cap_mah = 1900; c->r_ohm = 0.06; break;
    case 8:  c->cap_mah = 1000; c->r_ohm = 0.07; break;
    default: c->cap_mah = 2000; c->r_ohm = 0.06; break;
    }
    c->r_ohm *= 1.0 + 0.04 * (slot % SLOTS);
    if (soc_pct >= 0) c->soc = soc_pct / 100.0;
    else if (b->task == 1 || b->task == 2 || b->task == 4) c->soc = 0.92;
    else c->soc = 0.10 + ((slot * 37) % 50) / 100.0;
    c->temp = b->temp - 2;
    c->type_used = eff_type(b, c) ? eff_type(b, c) : (is_li(chem) ? 4 : 6);
    c->v_mv = ocv(chem, c->soc);
    return 1;
}

void pbsim_remove(int slot)
{
    if (slot < 0 || slot >= PBSIM_MAX_BOARDS * SLOTS) return;
    memset(&s_b[slot / SLOTS].c[slot % SLOTS], 0, sizeof(cell_t));
}

int pbsim_present(int slot)
{
    if (slot < 0 || slot >= PBSIM_MAX_BOARDS * SLOTS) return 0;
    return s_b[slot / SLOTS].c[slot % SLOTS].present;
}

void pbsim_toggle(int slot)
{
    if (pbsim_present(slot)) pbsim_remove(slot);
    else pbsim_insert(slot, 0, -1);
}

void pbsim_heat(int slot)
{
    if (pbsim_present(slot)) s_b[slot / SLOTS].c[slot % SLOTS].hot = 1;
}

void pbsim_fault(int slot, int reason)
{
    board_t *b;
    cell_t *c;
    int n;
    if (!pbsim_present(slot) || reason < 1 || reason > 15) return;
    b = &s_b[slot / SLOTS];
    c = &b->c[slot % SLOTS];
    n = (b->fault[slot % SLOTS] >> 4 & 7) + 1;
    if (n > 7) n = 7;
    b->fault[slot % SLOTS] = (uint8_t)(0x80 | n << 4 | reason);
    c->state = 0;
    c->i_ma = 0;
    c->fault_ms = 10000.0;
}

int pbsim_parse_chem(const char *name)
{
    static const struct { const char *n; int code; } t[] = {
        { "lihv", 1 }, { "liion", 2 }, { "li-ion", 2 }, { "li", 2 }, { "lifepo4", 3 }, { "lfp", 3 },
        { "nizn", 5 }, { "eneloop", 7 }, { "nicd", 8 }, { "nimh", 9 }, { "ni", 9 },
    };
    char low[16];
    int i;
    for (i = 0; name[i] && i < 15; i++) low[i] = (char)tolower((unsigned char)name[i]);
    low[i] = 0;
    for (unsigned k = 0; k < sizeof t / sizeof t[0]; k++)
        if (!strcmp(low, t[k].n)) return t[k].code;
    return -1;
}
