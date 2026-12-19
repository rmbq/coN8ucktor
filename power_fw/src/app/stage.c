#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "hal.h"
#include "measure.h"
#include "slave_measure.h"
#include "stage.h"

#define DT CFG_STAGE_TICK_MS

/* Slot states. WAIT, PROBE, NOBAT and HOLD follow the stock states 1, 2 and 3
 * of PowerHw_ChannelStateMachine (0x57EC): a battery is found by driving the
 * charge stage gently (PROBE), and a found battery stays under that light
 * drive (HOLD, stock state 3 with the present flag set), because the slot
 * voltage sense reads nothing with both stages off (first board). IDLE is
 * stock state 9, the watch after a job. */
enum { ST_INIT, ST_WAIT, ST_PROBE, ST_NOBAT, ST_IDLE_UNUSED, ST_PAUSE_UNUSED, ST_RUN, ST_FAULT, ST_HOLD };
/* 4 and 5 were the stock idle watch (state 9) and rest pause (state 5); both
 * read the voltage with the stage off, which reads nothing on the first board.
 * The numbers stay free so the SWD readout keeps its meaning. */

typedef struct {
    uint8_t  state;
    uint8_t  mode;            /* commanded by the job layer */
    uint8_t  run_mode;        /* mode the stage regulates, or is about to */
    uint8_t  present;
    uint8_t  rest_new;
    uint8_t  trips;
    uint8_t  fault_why;       /* STG_FAULT_* of the last fault, kept until the next one */
    uint8_t  fault_n;         /* faults since power-up, saturates at STG_FAULT_COUNT_MAX */
    uint8_t  fb_hits;         /* foldback: low regulation steps in a row */
    uint16_t target_ma;
    uint16_t duty;            /* regulation value: charge compare or discharge duty */
    uint16_t cmp_min;         /* lowest charge compare (most drive) */
    uint16_t peak_ma, peak_cmp;
    uint16_t v_load, v_rest, v_ref, rint;
    uint32_t t_ms, cnt_ms, run_ms, off_ms, sense_ms;
    uint16_t vmax, cutoff, sense_cmp, chg_max_ma;
    uint8_t  v_over, v_dyn;
    int16_t  i_ref;           /* hold current that goes with v_ref: first R_int point */
    uint8_t  rint_wait;       /* 1 while the R_int measurement of this start is pending */
    uint32_t rint_ms;         /* time the current has been at the target */
    uint16_t cmp_hold;        /* charge compare that last pushed the hold trickle; 0 unknown */
    uint16_t pause_ms;        /* rest pause: ms since the stage went off, 0 = none */
    uint16_t settle_ms;       /* after a pause: ms left before regulation resumes */
    uint8_t  early_used;      /* 1 once an early pause (suspected removal) ran since the last timed one */
    uint16_t v_pre;           /* loaded voltage and current of the tick before the pause */
    int16_t  i_pre;
    uint16_t rest_v[CFG_REST_N]; /* rest readings at the end of the pause (tick means, mV) */
    uint8_t  rest_n;          /* how many of them are taken */
    uint32_t rest_acc16;      /* sum of the same readings, mV x 16 */
    uint16_t nobat_v;         /* no battery: the reading 100 ms ago (insertion test) */
    uint16_t loss_mv;         /* how far the stage output fell short of ideal at the last find; 0 unknown */
    uint16_t fb_relax_ms;     /* foldback limit holding the current below the target this long */
#ifdef CFG_REST_PROBE
    uint32_t rp_ms;           /* time in the hold since the last experiment window */
    uint16_t rp_t;            /* ms into the window, 0 = no window */
#endif
} slot_t;

#ifdef CFG_REST_PROBE
/* Rest-voltage experiment (debug build only, read over SWD). In the hold of
 * slot CFG_REST_PROBE_SLOT, every CFG_REST_PROBE_EVERY_MS both stages go off
 * for CFG_REST_PROBE_LOG * 10 ms and the raw AIN1 / AIN2 values are logged
 * every 10 ms tick, the first entry just before the window. Without
 * CFG_REST_PROBE_PA6 every window is kind 0. With it, windows cycle through
 *   kind 0: stage off, PA6 low
 *   kind 1: stage off, PA6 high
 *   kind 2: hold drive kept (fixed compare), PA6 high, at most
 *           CFG_REST_PROBE_DRIVE_TICKS ticks; ended at once above
 *           CFG_REST_PROBE_DRIVE_MAX_MA
 * and log[kind] keeps the newest window of each kind. Question: does the
 * slot voltage read the cell with the stage off, as the stock rest pause
 * (state 5) assumes, and what does PA6 change? Results (2026-12-18, NiMH
 * cell at 1417 mV on a meter): PA6 low, the reading decays from the hold
 * value to 0 with a time constant of about 0.55 s; PA6 high, it settles
 * within 10 ms at 1411 mV with no offset. */
#define CFG_REST_PROBE_SLOT      0u
#define CFG_REST_PROBE_EVERY_MS  4000u
#define CFG_REST_PROBE_LOG       101u
#define CFG_REST_PROBE_DRIVE_TICKS  21u
#define CFG_REST_PROBE_DRIVE_MAX_MA 300
#ifndef CFG_REST_PROBE_PA6
#define CFG_REST_PROBE_PA6       0        /* 1: PA6 high in odd windows. Off by default: the first run with it
                                           * lost the SWD link (cause not known, 2026-12-18) */
#endif
typedef struct {
    uint32_t seq;             /* window number */
    uint16_t cmp;             /* hold compare before the window */
    uint8_t  kind;
    uint8_t  len;             /* entries logged */
    uint16_t all_before[HAL_SLOTS];   /* raw AIN1 of every slot just before the window */
    uint16_t all_during[HAL_SLOTS];   /* ... and 50 ms into it */
    uint16_t v[CFG_REST_PROBE_LOG];
    uint16_t i[CFG_REST_PROBE_LOG];
} rest_probe_t;
volatile rest_probe_t g_rest_probe[3];
static uint32_t s_rp_seq;
#endif

static slot_t   s_s[HAL_SLOTS];
static uint32_t s_vin_ref;
static uint8_t  s_vin_ref_valid;
static uint8_t  s_uv_cnt;
static uint8_t  s_main_on;
static uint32_t s_uv_until;       /* main power off until */
static uint32_t s_disarm_until;   /* fast trip disarmed until */
static uint8_t  s_uv_pending;
static uint16_t s_armed_raw;
static uint32_t s_vin_slow;

/* ------------------------------------------------------------------------ */
static void out_off(unsigned n)
{
    hal_set_charge(n, HAL_CHARGE_OFF);
    hal_set_discharge(n, HAL_DISCHARGE_OFF);
}

static void apply_chg(unsigned n, slot_t *s, int cmp)
{
    if (cmp < (int)s->cmp_min) cmp = (int)s->cmp_min;
    if (cmp > (int)HAL_CHARGE_OFF) cmp = (int)HAL_CHARGE_OFF;
    s->duty = (uint16_t)cmp;
    s->off_ms = 0;
    hal_set_discharge(n, HAL_DISCHARGE_OFF);
    hal_set_charge(n, (uint16_t)cmp);
}

static void apply_dis(unsigned n, slot_t *s, int cmp)
{
    if (cmp < 0) cmp = 0;
    if (cmp > CFG_DIS_CMP_MAX) cmp = CFG_DIS_CMP_MAX;
    s->duty = (uint16_t)cmp;
    if (cmp != 0) s->off_ms = 0;
    hal_set_charge(n, HAL_CHARGE_OFF);
    hal_set_discharge(n, (uint16_t)cmp);
}

static void update_ocp(unsigned n)
{
    int z = measure_zero(n);
    uint64_t g = measure_gain_i(n);
    /* counts = mA * 4096 * 100 / (3300 * 98) * 16384 / gainI, the inverse of sm_ibat_ma */
    int hi = z + (int)(((uint64_t)CFG_OCP_CHG_MA * 409600ull * 16384ull) / (323400ull * g));
    int lo = z - (int)(((uint64_t)CFG_OCP_DIS_MA * 409600ull * 16384ull) / (323400ull * g));
    if (hi > CFG_OCP_RAW_MAX) hi = CFG_OCP_RAW_MAX;
    {
        uint32_t fit = (uint32_t)(((uint64_t)(hi - z) * 323400ull * g) / (409600ull * 16384ull)) * 100u / CFG_OCP_HEADROOM_PCT;
        s_s[n].chg_max_ma = (uint16_t)(fit > CFG_I_CHG_MAX_MA ? CFG_I_CHG_MAX_MA : fit);
    }
    if (lo < CFG_ADC_SAT_LO + 1) lo = CFG_ADC_SAT_LO + 1;
    hal_ocp_window(n, (uint16_t)lo, (uint16_t)hi);
}

/* Soft start compare: open-circuit drive = reference voltage + headroom (never from a fixed 37.5 %). */
static int start_cmp(uint32_t vref)
{
    uint32_t vin = measure_vin_mv();
    int c;
    if (vin < 1000u) return (int)HAL_CHARGE_OFF;
    c = (int)HAL_CHARGE_OFF - (int)(((vref + CFG_PROBE_HEADROOM_MV) * (uint32_t)HAL_CHARGE_OFF) / vin);
    if (c < CFG_CHG_CMP_MIN_INIT) c = CFG_CHG_CMP_MIN_INIT;
    if (c > (int)HAL_CHARGE_OFF) c = (int)HAL_CHARGE_OFF;
    return c;
}

/* most drive while probing: open-circuit voltage about 5.75 V at most (vendor 2500 at 12 V) */
static int probe_floor(void)
{
    uint32_t vin = measure_vin_mv();
    int f = vin ? (int)HAL_CHARGE_OFF - (int)((5750u * (uint32_t)HAL_CHARGE_OFF) / vin) : CFG_PROBE_FLOOR_CMP;
    if (f < CFG_CHG_CMP_MIN_INIT) f = CFG_CHG_CMP_MIN_INIT;
    if (f > CFG_PROBE_FLOOR_CMP) f = CFG_PROBE_FLOOR_CMP;
    return f;
}

static int hold_cmp(uint32_t v);

/* Probe start: the soft start rule; with the cell-side sense and a cell
 * visible, at the compare whose ideal output is the cell voltage plus the
 * shortfall learned at the last find, minus CFG_PROBE_LOSS_MARGIN_MV, when
 * that gives more drive (the probe then needs a few steps, not 1 s) [own]. */
static int probe_start_cmp(const slot_t *s, uint32_t vf)
{
    int c = start_cmp(vf);
#if CFG_SENSE_PA6
    if (s->loss_mv > CFG_PROBE_LOSS_MARGIN_MV && (int)vf >= CFG_NOBAT_EMPTY_MV) {
        int l = hold_cmp(vf + s->loss_mv - CFG_PROBE_LOSS_MARGIN_MV);
        if (l < c) c = l;
    }
#else
    (void)s;
#endif
    return c;
}

static void to_wait(unsigned n, slot_t *s)
{
    out_off(n);
    s->state = ST_WAIT;
    s->present = 0;
    s->t_ms = 0;
    s->cnt_ms = 0;
    s->rest_new = 0;
    s->rint = 0;
    s->cmp_hold = 0;
}

static void fault(unsigned n, slot_t *s, uint8_t why)
{
    out_off(n);
    s->present = 0;
    s->state = ST_FAULT;
    s->t_ms = 0;
    if (s->trips < 255) s->trips++;
    s->fault_why = why;
    if (s->fault_n < STG_FAULT_COUNT_MAX) s->fault_n++;
}

/* Charge compare whose open-circuit output is v (no current into a battery
 * at that voltage): where the hold starts after a job. */
static int hold_cmp(uint32_t v)
{
    uint32_t vin = measure_vin_mv();
    int c;
    if (vin < 1000u) return (int)HAL_CHARGE_OFF;
    c = (int)HAL_CHARGE_OFF - (int)((v * (uint32_t)HAL_CHARGE_OFF) / vin);
    if (c < CFG_CHG_CMP_MIN_INIT) c = CFG_CHG_CMP_MIN_INIT;
    if (c > (int)HAL_CHARGE_OFF) c = (int)HAL_CHARGE_OFF;
    return c;
}

/* First charge compare of a run: the soft start rule, or the compare that
 * last pushed the hold trickle when that gives more drive. On the first board
 * the stage gives far less than the ideal output: a 1.37 V cell took 10 mA
 * at compare 2862 (12 V), while the rule gave 4016 and nothing flowed, so the
 * run hit the sense fault after CFG_SENSE_MS (live readout, 2026-12-18). The
 * hold compare is safe: it is where only the trickle flowed. */
static int run_start_cmp(const slot_t *s)
{
    int c = start_cmp(s->v_rest);
    if (s->cmp_hold && (int)s->cmp_hold < c) c = (int)s->cmp_hold;
    return c;
}

/* Start regulating in s->mode, straight from the voltage known so far (the
 * hold, or the run before). With the cell-side sense (CFG_SENSE_PA6) the run
 * pauses every CFG_SAMPLE_MS for the rest voltage and R_int (rest_pause);
 * without it the voltage is the live, loaded one and R_int is measured once
 * per start (rint_measure). */
static void start_run(unsigned n, slot_t *s)
{
    s->rint_wait = (uint8_t)(!CFG_SENSE_PA6 && s->state == ST_HOLD);   /* once per start from the hold */
    s->pause_ms = 0;
    s->settle_ms = 0;
    s->early_used = 0;
    s->v_ref = s->v_rest;                   /* first R_int point: last hold reading ... */
                                            /* ... with its current, s->i_ref */
    s->rint_ms = 0;
    s->run_mode = s->mode;
    s->state = ST_RUN;
    s->t_ms = CFG_SENSE_PA6 ? CFG_SAMPLE_MS - CFG_REST_FIRST_MS : 0;   /* first rest pause early: R_int known soon */
    s->cnt_ms = 0;
    s->run_ms = 0;
    s->sense_ms = 0;
    s->v_over = 0;
    s->v_dyn = 0;
    s->cmp_min = CFG_CHG_CMP_MIN_INIT;
    s->peak_ma = 0; s->peak_cmp = CFG_FB_RESTART_CMP; s->fb_hits = 0; s->fb_relax_ms = 0;
    measure_v_slow_push(n);
    measure_v_slow_restart(n);              /* slow filter from the present reading */
    if (s->run_mode == STG_CHARGE) {
        int c0 = run_start_cmp(s);
        s->sense_cmp = (uint16_t)(c0 - CFG_SENSE_CMP_DROP);
        apply_chg(n, s, c0);
    } else {
        apply_dis(n, s, CFG_DIS_START_CMP);
    }
}

/* A battery was found [V state 2 -> 3, present flag 0x32 = 1]: stage off for
 * CFG_HOLD_OFF_MS, then the probe compare is held. The removal countdown
 * starts at the confirmation count, as the stock firmware reuses it. */
static void enter_hold(unsigned n, slot_t *s, uint32_t vf, int32_t i)
{
    out_off(n);
    s->state = ST_HOLD;
    s->present = 1;
    s->t_ms = 0;
    s->cnt_ms = CFG_PROBE_CONFIRM_MS;
    s->v_rest = (uint16_t)vf;
    s->v_load = (uint16_t)vf;
    s->v_ref = (uint16_t)vf;               /* voltage at the find: hold reference */
    s->i_ref = (int16_t)i;
    s->rint = 0;
    s->rest_new = 1;
    s->cmp_hold = s->duty;                 /* from the probe: the compare at the find */
    s->pause_ms = 0;
    s->settle_ms = 0;
}

/* After a job (or an input under-voltage stop): back to the hold, the battery
 * stays present. The drive restarts at the compare whose open-circuit output
 * is the last voltage (no current), and the hold trim takes it from there.
 * Own: the stock idle watch (state 9) reads the voltage with the stage off. */
static void hold_after_run(unsigned n, slot_t *s)
{
    uint32_t v = s->v_rest;
    uint16_t known = s->cmp_hold;          /* s->duty is the run's (maybe a discharge duty) */
    enter_hold(n, s, v, measure_i_ma(n));
    s->cmp_hold = known;
    s->duty = (uint16_t)hold_cmp(v);
    if (known && known < s->duty) s->duty = known;   /* the trim backs off if it is too much */
    s->sense_ms = 0;
}

static void hold_removed(unsigned n, slot_t *s)
{
    out_off(n);
    s->present = 0;
    s->cmp_hold = 0;
    s->state = ST_NOBAT;
    s->nobat_v = 0;
    s->t_ms = 0;
    s->off_ms = 0;
}

/* Stock state 3 with a battery: the drive stays on and the loaded voltage is
 * reported. Stock removal: the voltage reaches the no-battery level
 * (CFG_PROBE_NOBAT_MV); the countdown runs only while it is there [V].
 * Own: the stock firmware holds only until its job starts; here the hold may
 * last, so the drive is trimmed to keep a trickle of CFG_HOLD_I_MIN_MA ..
 * CFG_HOLD_I_MAX_MA, and backs off when the voltage has risen CFG_HOLD_RISE_MV
 * above the find. A pulled battery leaves no current: the trim then adds
 * drive, the unloaded output rises, and CFG_HOLD_REMOVE_MV above the find
 * with no current for CFG_HOLD_REMOVE_MS counts as removed (well before the
 * stock 4.5 V on low-voltage cells). Fault on the absolute current limits. */
static void tick_hold(unsigned n, slot_t *s, uint32_t vf, int32_t i)
{
    int cmp = (int)s->duty;

    s->t_ms += DT;
    if (s->mode != STG_OFF) {
#ifdef CFG_REST_PROBE
        if (s->rp_t) { hal_aux(CFG_SENSE_PA6); s->rp_t = 0; s->rp_ms = 0; }
#endif
        start_run(n, s);
        return;
    }
#ifdef CFG_REST_PROBE
    if (n == CFG_REST_PROBE_SLOT && s->t_ms >= CFG_HOLD_OFF_MS) {
#if CFG_REST_PROBE_PA6
        unsigned kind = s_rp_seq % 3u;
#else
        unsigned kind = 0;
#endif
        volatile rest_probe_t *l = &g_rest_probe[kind];
        if (s->rp_t) {
            unsigned k = s->rp_t / DT;
            unsigned last = kind == 2u ? CFG_REST_PROBE_DRIVE_TICKS : CFG_REST_PROBE_LOG;
            if (k < CFG_REST_PROBE_LOG) { l->v[k] = measure_raw_v(n); l->i[k] = measure_raw_i(n); l->len = (uint8_t)(k + 1u); }
            if (k == 5u) { unsigned m; for (m = 0; m < HAL_SLOTS; m++) l->all_during[m] = measure_raw_v(m); }
            s->rp_t = (uint16_t)(s->rp_t + DT);
            if (kind == 2u && i > CFG_REST_PROBE_DRIVE_MAX_MA) last = 0;      /* too much current: end now */
            if (s->rp_t / DT < last) {
                if (kind == 2u) apply_chg(n, s, (int)l->cmp); else out_off(n);
                return;
            }
            hal_aux(CFG_SENSE_PA6);             /* window over: the hold drive returns */
            l->kind = (uint8_t)kind;
            l->seq = s_rp_seq;
            s_rp_seq++;
            s->rp_t = 0;
            s->rp_ms = 0;
            s->sense_ms = 0;
            s->cnt_ms = CFG_PROBE_CONFIRM_MS;
            apply_chg(n, s, (int)l->cmp);
            return;
        }
        s->rp_ms += DT;
        if (s->rp_ms >= CFG_REST_PROBE_EVERY_MS && i >= CFG_HOLD_I_MIN_MA) {
            l->cmp = s->duty;
            l->v[0] = measure_raw_v(n);
            l->i[0] = measure_raw_i(n);
            l->len = 1;
            { unsigned m; for (m = 0; m < HAL_SLOTS; m++) l->all_before[m] = measure_raw_v(m); }
            hal_aux(kind != 0u);
            if (kind == 2u) apply_chg(n, s, (int)l->cmp); else out_off(n);
            s->rp_t = DT;
            return;
        }
    }
#endif
    if (s->t_ms < CFG_HOLD_OFF_MS) { out_off(n); s->sense_ms = 0; return; }
    if (i > CFG_I_ABS_MAX_MA || measure_i_saturated(n)) { fault(n, s, STG_FAULT_OVERCURRENT); return; }

    if ((int)vf >= CFG_PROBE_NOBAT_MV) {
        if (s->cnt_ms <= DT) { hold_removed(n, s); return; }
        s->cnt_ms -= DT;
    }
    if (i < CFG_HOLD_I_MIN_MA && (int)vf > (int)s->v_ref + CFG_HOLD_REMOVE_MV) {
        s->sense_ms += DT;
        if (s->sense_ms >= CFG_HOLD_REMOVE_MS) { hold_removed(n, s); return; }
    } else {
        s->sense_ms = 0;
    }

    if (i >= CFG_HOLD_I_MIN_MA) s->cmp_hold = s->duty;   /* this drive pushes a trickle */
    if (i > CFG_HOLD_I_MAX_MA)
        cmp += CFG_PROBE_BACKOFF;
    else if (i < CFG_HOLD_I_MIN_MA)            /* too little current: more drive; none at all */
        cmp -= i < 1 ? CFG_PROBE_STEP : CFG_HOLD_STEP;   /* (battery gone?): faster */
    else if ((int)vf > (int)s->v_ref + CFG_HOLD_RISE_MV)
        cmp += CFG_HOLD_STEP;
    if (cmp < (int)probe_floor()) cmp = probe_floor();
    apply_chg(n, s, cmp);
    if (i >= CFG_HOLD_I_MIN_MA) {              /* the reading is the battery's */
        s->v_load = (uint16_t)vf;
        s->v_rest = (uint16_t)vf;
        s->i_ref = (int16_t)i;
    }
}

#if !CFG_SENSE_PA6
/* Internal resistance, once per start from the hold (own; the stock firmware
 * takes it from the rest pauses, which read nothing on the first board):
 * R = |V_run - V_hold| / |I_run - I_hold|, between the hold point (a few mA)
 * and the run current once it has stayed within CFG_RINT_BAND_PCT of the
 * target for CFG_RINT_STABLE_MS. Both are loaded voltages, so the result
 * includes the contacts, as a tester's DC resistance does. Given up after
 * CFG_RINT_TIMEOUT_MS, or when the two currents are less than
 * CFG_RINT_MIN_DI_MA apart. */
static void rint_measure(unsigned n, slot_t *s, int32_t i)
{
    int32_t di, dv, band = (int32_t)s->target_ma * CFG_RINT_BAND_PCT / 100;
    int32_t ia = i < 0 ? -i : i;
    if (band < CFG_RINT_BAND_MIN_MA) band = CFG_RINT_BAND_MIN_MA;
    if (s->run_ms >= CFG_RINT_TIMEOUT_MS) { s->rint_wait = 0; return; }
    if (s->run_ms < CFG_RUN_HOLDOFF_MS || ia < (int32_t)s->target_ma - band || ia > (int32_t)s->target_ma + band) {
        s->rint_ms = 0;
        return;
    }
    s->rint_ms += DT;
    if (s->rint_ms < CFG_RINT_STABLE_MS) return;
    s->rint_wait = 0;
    di = i - s->i_ref;
    dv = (int32_t)measure_v_slow_mv(n) - (int32_t)s->v_ref;
    if (di < 0) { di = -di; dv = -dv; }
    if (di < CFG_RINT_MIN_DI_MA || dv <= 0) return;
    dv = dv * 1000 / di;
    s->rint = (uint16_t)(dv > 65535 ? 65535 : dv);
}
#endif

#if CFG_SENSE_PA6
#if CFG_REST_N != 3
#error "rest_pause takes the median of exactly 3 readings"
#endif
static int32_t med3_mv(int32_t a, int32_t b, int32_t c)
{
    if (a > b) { int32_t t = a; a = b; b = t; }
    if (b > c) b = c;
    return a > b ? a : b;
}

static int32_t dist_mv(int32_t a, int32_t b) { return a > b ? a - b : b - a; }

/* Distance of the closest two of three readings. */
static int32_t closest_mv(int32_t a, int32_t b, int32_t c)
{
    int32_t m = dist_mv(a, b), x = dist_mv(b, c), y = dist_mv(a, c);
    if (x < m) m = x;
    if (y < m) m = y;
    return m;
}

/* Distance of the farthest two of three readings. */
static int32_t spread_mv(int32_t a, int32_t b, int32_t c)
{
    int32_t m = dist_mv(a, b), x = dist_mv(b, c), y = dist_mv(a, c);
    if (x > m) m = x;
    if (y > m) m = y;
    return m;
}

/* Rest pause [V states 4 and 5]: both stages off for CFG_REST_PAUSE_MS, the
 * rest voltage comes from the tick means of the last CFG_REST_N ticks (every
 * ADC block of those ticks): their mean when they agree within
 * CFG_REST_AGREE_MV, else their median. R_int follows from the loaded tick
 * before the pause. Then the drive returns at the value it had, and
 * regulation waits CFG_REST_SETTLE_MS. */
static void rest_pause(unsigned n, slot_t *s)
{
    out_off(n);                               /* keeps s->duty for the restart */
    s->pause_ms = (uint16_t)(s->pause_ms + DT);
    if (s->pause_ms > CFG_REST_PAUSE_MS - CFG_REST_N * DT && s->rest_n < CFG_REST_N) {
        uint32_t m16 = measure_v_tick_mv16(n);
        s->rest_v[s->rest_n++] = (uint16_t)((m16 + 8u) >> 4);
        s->rest_acc16 += m16;
    }
    if (s->pause_ms < CFG_REST_PAUSE_MS) return;

    {
        /* Pulled during the run: the reading is at the stock no-battery level,
         * or it jumped far from the last rest voltage (an empty output
         * decaying), or no two of the readings agree (an empty output
         * passing through the rest voltage); a cell's rest voltage moves slowly. A cell still in place
         * is found again by the next probe, without a fault [own]. The median
         * and the closest pair leave out one bad reading. */
        int32_t v = med3_mv(s->rest_v[0], s->rest_v[1], s->rest_v[2]);
        int32_t d = v - (int32_t)s->v_rest;
        if (v >= CFG_PROBE_NOBAT_MV || d > CFG_REST_JUMP_MV || d < -CFG_REST_JUMP_MV ||
            closest_mv(s->rest_v[0], s->rest_v[1], s->rest_v[2]) > CFG_REST_DRIFT_MV) {
            to_wait(n, s);
            return;
        }
        if (spread_mv(s->rest_v[0], s->rest_v[1], s->rest_v[2]) <= CFG_REST_AGREE_MV)
            v = (int32_t)((s->rest_acc16 + 8u * CFG_REST_N) / (16u * CFG_REST_N));
        s->v_rest = (uint16_t)v;
    }
    s->rest_new = 1;
    {
        int32_t ia = s->i_pre < 0 ? -(int32_t)s->i_pre : (int32_t)s->i_pre;
        int32_t dv = (int32_t)s->v_pre - (int32_t)s->v_rest;
        if (s->i_pre < 0) dv = -dv;            /* discharge: the loaded voltage is below the rest */
        if (ia >= CFG_RINT_MIN_I_MA && dv > 0) {
            dv = dv * 1000 / ia;
            s->rint = (uint16_t)(dv > 65535 ? 65535 : dv);
        }
    }
    s->pause_ms = 0;
    s->settle_ms = CFG_REST_SETTLE_MS;
    s->sense_ms = 0;
    s->cnt_ms = 0;
    if (s->run_mode == STG_CHARGE) apply_chg(n, s, (int)s->duty);
    else apply_dis(n, s, (int)s->duty);
}

/* Starts a rest pause from the loaded reading of this tick. */
static void pause_start(unsigned n, slot_t *s, uint32_t vf, int32_t i)
{
    s->t_ms = 0;
    s->v_pre = (uint16_t)vf;
    s->i_pre = (int16_t)i;
    s->rest_n = 0;
    s->rest_acc16 = 0;
    s->pause_ms = DT;
    out_off(n);
}
#endif

/* ------------------------------------------------------------------------ */
static void tick_run(unsigned n, slot_t *s, uint32_t vf, int32_t i)
{
    uint32_t vc = vf;                         /* live voltage for the static ceiling */

    s->run_ms += DT;

    if (s->mode == STG_OFF) { hold_after_run(n, s); return; }
    if (s->mode != s->run_mode) { start_run(n, s); return; }

#if CFG_SENSE_PA6
    if (s->pause_ms) { rest_pause(n, s); return; }
    if (s->settle_ms) s->settle_ms = (uint16_t)(s->settle_ms > DT ? s->settle_ms - DT : 0);
    s->v_load = (uint16_t)vf;
    s->t_ms += DT;
    if (s->t_ms >= CFG_SAMPLE_MS && s->run_ms >= CFG_RUN_HOLDOFF_MS && !s->settle_ms) {
        s->early_used = 0;
        pause_start(n, s, vf, i);
        return;
    }
    /* Suspected removal: charging, no current, and the output already well
     * above the last rest voltage. A pulled battery leaves the output between
     * the rest voltage and CFG_REMOVE_CHG_V_MV for a few ticks, where the
     * ceilings below would fault it. A rest pause now tells the two apart:
     * an open output decays and the pause sends the slot to the wait, a cell
     * in place gives its rest voltage and the run goes on. At most one such
     * pause between two timed ones, so a cell whose current reads 0 still
     * meets the ceilings and the sense test [own]. */
    if (s->run_mode == STG_CHARGE && !s->early_used && s->run_ms >= CFG_RUN_HOLDOFF_MS && !s->settle_ms &&
        vf > (uint32_t)s->v_rest + CFG_CEIL_BASE_MV &&
        (i <= CFG_REMOVE_CHG_I_MA || measure_i_now_ma(n) <= CFG_REMOVE_CHG_I_MA)) {
        s->early_used = 1;
        pause_start(n, s, vf, i);
        return;
    }
    if (i > 0) {                              /* minus the drop of the last R_int, capped */
        uint32_t r = s->rint < CFG_VCORR_R_MAX_MOHM ? s->rint : CFG_VCORR_R_MAX_MOHM;
        uint32_t d = (uint32_t)i * r / 1000u;
        vc = vf > d ? vf - d : 0;
    }
#else
    s->v_load = (uint16_t)vf;
    /* live voltage sample for the job layer (own: no rest pause) */
    measure_v_slow_push(n);
    s->t_ms += DT;
    if (s->t_ms >= CFG_SAMPLE_MS) {
        s->t_ms = 0;
        s->v_rest = (uint16_t)measure_v_slow_mv(n);
        s->rest_new = 1;
    }
    if (s->rint_wait) rint_measure(n, s, i);
#endif

    /* An open slot (battery pulled while charging): no current and the output
     * at the stock no-battery level. The ceilings below would fault it within
     * 20 ms, before the removal test (CFG_REMOVE_MS) sees it; nothing can be
     * overcharged without current, so they wait and the slot counts as
     * removed, not as a fault with its cooldown [own]. The current is also
     * taken unfiltered, from the same ADC block as the voltage: the filtered
     * one still showed 1 A for the first ticks after a pull (first board). */
    if (s->run_mode == STG_CHARGE && (int)vf >= CFG_REMOVE_CHG_V_MV &&
        (i <= CFG_REMOVE_CHG_I_MA || measure_i_now_ma(n) <= CFG_REMOVE_CHG_I_MA)) {
        s->v_over = 0;
        s->v_dyn = 0;
    } else {
        /* absolute voltage ceiling of the battery type [own] */
        if (vc > (s->vmax ? s->vmax : CFG_VMAX_DEFAULT_MV)) {
            if (++s->v_over >= CFG_VMAX_TICKS) { fault(n, s, STG_FAULT_VMAX); return; }
        } else {
            s->v_over = 0;
        }
        /* dynamic ceiling: the rise above the rest voltage must fit the current.
         * Not in the first CFG_RUN_HOLDOFF_MS (the current is still ramping),
         * and with the larger of the filtered and the unfiltered current: the
         * filtered one lags the voltage (a start right after an insertion
         * faulted on the first board) [own] */
        if (s->run_mode == STG_CHARGE && s->run_ms >= CFG_RUN_HOLDOFF_MS) {
            uint32_t rm = s->rint ? (uint32_t)s->rint * CFG_CEIL_RMULT : CFG_CEIL_R_UNKNOWN_MOHM;
            int32_t  inow = measure_i_now_ma(n);
            uint32_t ia = (inow > i ? inow : i) > 0 ? (uint32_t)(inow > i ? inow : i) : 0u;
            if (rm < CFG_CEIL_RMIN_MOHM) rm = CFG_CEIL_RMIN_MOHM;
            if (vf > s->v_rest + CFG_CEIL_BASE_MV + ia * rm / 1000u) {
                if (++s->v_dyn >= CFG_CEIL_TICKS) { fault(n, s, STG_FAULT_VDYN); return; }
            } else {
                s->v_dyn = 0;
            }
        }
    }
    if (measure_i_saturated(n)) { fault(n, s, STG_FAULT_OVERCURRENT); return; }
    if (s->settle_ms) {                       /* just back from a rest pause */
        if (i > CFG_I_ABS_MAX_MA || i < -CFG_I_ABS_MAX_MA) fault(n, s, STG_FAULT_OVERCURRENT);
        return;
    }

    if (s->run_mode == STG_CHARGE) {
        int err;
        if (i > CFG_I_ABS_MAX_MA) { fault(n, s, STG_FAULT_OVERCURRENT); return; }
        err = ((int)i - (int)s->target_ma) / CFG_CHG_ERR_DIV;
        if (err > CFG_CHG_ERR_MAX) err = CFG_CHG_ERR_MAX;
        if (err < CFG_CHG_ERR_MIN) err = CFG_CHG_ERR_MIN;
        if (err > CFG_CHG_DEADBAND || err < -CFG_CHG_DEADBAND) {
            int cmp = (int)s->duty + err;
            if (cmp < (int)s->cmp_min) cmp = (int)s->cmp_min;
            /* foldback learning [V PowerHw_RegulateCharge 0x5724]. Only steps in a row count [own]: the
             * vendor counted every low step since the last peak, so on the first board two single-tick
             * dips of the current reading, 0.2 s apart at a steady 1 A, fired it; the limit then sat
             * just short of the drive 1 A needs, and each restart ramp fired it again (slot 2 averaged
             * about 0.4 A, live readout 2026-12-19). A real foldback keeps the current down. */
            if ((int)s->peak_ma < i) {
                s->peak_ma = (uint16_t)i;
                s->peak_cmp = (uint16_t)cmp;
                s->fb_hits = 0;
            } else if (i < (int)s->peak_ma * CFG_FB_PEAK_PCT / 100 && cmp <= (int)s->peak_cmp &&
                       (int)s->peak_ma > CFG_FB_PEAK_MIN_MA) {
                if (++s->fb_hits >= CFG_FB_HITS) {
                    int m = (int)s->peak_cmp + CFG_FB_CMP_STEP;
                    if (m > CFG_FB_CMP_MAX) m = CFG_FB_CMP_MAX;
                    s->cmp_min = (uint16_t)m;
                    s->peak_ma = 0;
                    s->fb_hits = 0;
                    s->fb_relax_ms = 0;
                    s->peak_cmp = CFG_FB_RESTART_CMP;
                    cmp = run_start_cmp(s);
                    s->sense_cmp = (uint16_t)(cmp - CFG_SENSE_CMP_DROP);
                }
            } else {
                s->fb_hits = 0;
            }
            /* drive high but no current: sense broken or output open. Hold the drive, fault after a while */
            if (i < CFG_SENSE_I_MA && i > -CFG_SENSE_I_MA && cmp < (int)s->sense_cmp) cmp = (int)s->sense_cmp;
            apply_chg(n, s, cmp);
        }
        /* [own] a foldback limit that holds the current below the target is given back step by step;
         * a real foldback fires again and sets it anew. Without this one false trigger capped the slot
         * for the rest of the run. */
        if (s->cmp_min > CFG_CHG_CMP_MIN_INIT && s->duty <= s->cmp_min &&
            i < (int)s->target_ma - CFG_FB_RELAX_MARGIN_MA) {
            s->fb_relax_ms = (uint16_t)(s->fb_relax_ms + DT);
            if (s->fb_relax_ms >= CFG_FB_RELAX_MS) {
                int m = (int)s->cmp_min - CFG_FB_RELAX_STEP;
                s->fb_relax_ms = 0;
                s->cmp_min = (uint16_t)(m < CFG_CHG_CMP_MIN_INIT ? CFG_CHG_CMP_MIN_INIT : m);
            }
        } else {
            s->fb_relax_ms = 0;
        }
        if (i < CFG_SENSE_I_MA && i > -CFG_SENSE_I_MA && s->duty <= s->sense_cmp) {
            s->sense_ms += DT;
            if (s->sense_ms >= CFG_SENSE_MS) { fault(n, s, STG_FAULT_SENSE); return; }
        } else {
            s->sense_ms = 0;
        }
        if (s->run_ms >= CFG_RUN_HOLDOFF_MS) {
            if (i > CFG_REMOVE_CHG_I_MA || (int)vf < CFG_REMOVE_CHG_V_MV) s->cnt_ms = 0;
            else s->cnt_ms += DT;
        }
    } else {
        int d;
        if (i < -CFG_I_ABS_MAX_MA) { fault(n, s, STG_FAULT_OVERCURRENT); return; }
        d = sm_discharge_step((int)s->duty, (int)i, (int)s->target_ma, (int)vf) - (int)s->duty;
        if (d > CFG_DIS_STEP_MAX) d = CFG_DIS_STEP_MAX;
        if (d < -CFG_DIS_STEP_MAX) d = -CFG_DIS_STEP_MAX;
        {
            int nd = (int)s->duty + d;
            if (i < CFG_SENSE_I_MA && i > -CFG_SENSE_I_MA && nd > CFG_SENSE_DIS_DUTY) {
                nd = CFG_SENSE_DIS_DUTY;
                s->sense_ms += DT;
                if (s->sense_ms >= CFG_SENSE_MS) { fault(n, s, STG_FAULT_SENSE); return; }
            } else {
                s->sense_ms = 0;
            }
            apply_dis(n, s, nd);
        }
        if (s->run_ms >= CFG_RUN_HOLDOFF_MS) {
            if (i < -CFG_REMOVE_DIS_I_MA || (int)vf > CFG_REMOVE_DIS_V_MV) s->cnt_ms = 0;
            else s->cnt_ms += DT;
        }
    }
    if (s->cnt_ms >= CFG_REMOVE_MS) to_wait(n, s);      /* battery removed */
}

static void tick_slot(unsigned n, slot_t *s)
{
    uint32_t vf;
    int32_t  i;

    measure_v_fast_push(n);
    vf = measure_v_fast_mv(n);
    i  = measure_i_ma(n);

    if (measure_slot_ntc_open(n) &&
        s->state != ST_WAIT && s->state != ST_INIT && s->state != ST_FAULT) {
        to_wait(n, s);                         /* open NTC: off, no job; WAIT does not probe */
        return;
    }

    switch (s->state) {
    case ST_INIT:
        to_wait(n, s);
        break;

    case ST_WAIT:                                   /* [V state 1] */
        out_off(n);
        s->t_ms += DT;
        s->off_ms += DT;
        if (s->off_ms >= CFG_ZERO_OFF_MS) {
            int z = measure_zero_capture(n);
            if (z < 0) { fault(n, s, STG_FAULT_ZERO); break; }
            if (z > 0) update_ocp(n);
        }
        if (measure_slot_ntc_open(n)) { s->t_ms = 0; break; }      /* open NTC: never start */
        if (s->t_ms >= CFG_WAIT_MS && (int)vf >= CFG_PROBE_NOBAT_MV - CFG_PROBE_WINDOW_MV) {
            /* own: the output still holds the voltage of the last probe, so the
             * slot is empty: no new pulse (repeated pulses pump the unloaded
             * output up to 7..10 V and are audible, first board) */
            s->state = ST_NOBAT;
            s->nobat_v = 0;
            s->t_ms = 0;
        } else if (s->t_ms >= CFG_WAIT_MS) {
            s->state = ST_PROBE;
            s->t_ms = 0;
            s->cnt_ms = 0;
            s->cmp_min = (uint16_t)probe_floor();
            apply_chg(n, s, probe_start_cmp(s, vf));
        }
        break;

    case ST_PROBE:                                  /* [V state 2] */
        s->t_ms += DT;
        if (i > CFG_I_ABS_MAX_MA || measure_i_saturated(n)) { fault(n, s, STG_FAULT_OVERCURRENT); break; }
        if (vf >= CFG_PROBE_NOBAT_MV || s->t_ms >= CFG_PROBE_TIMEOUT_MS) {
            out_off(n);
            s->state = ST_NOBAT;
            s->nobat_v = 0;
            s->t_ms = 0;
            s->off_ms = 0;
            break;
        }
        if (i > CFG_PROBE_MAX_MA) {
            s->cnt_ms = 0;
            apply_chg(n, s, (int)s->duty + CFG_PROBE_BACKOFF);
        } else if ((int)vf >= CFG_PROBE_NOBAT_MV - CFG_PROBE_WINDOW_MV || i < CFG_PROBE_MIN_MA) {
            s->cnt_ms = 0;
            apply_chg(n, s, (int)s->duty - (i < 5 ? CFG_PROBE_FAST_STEP : CFG_PROBE_STEP));
        } else {
            s->cnt_ms += DT;
            if (s->cnt_ms >= CFG_PROBE_CONFIRM_MS) {
                /* learn the stage shortfall at this compare for the next probe [own] */
                uint32_t ideal = measure_vin_mv() * (uint32_t)(HAL_CHARGE_OFF - s->duty) / HAL_CHARGE_OFF;
                s->loss_mv = (uint16_t)(ideal > vf && ideal - vf < CFG_PROBE_LOSS_MAX_MV ? ideal - vf : 0);
                enter_hold(n, s, vf, i);
            }
        }
        break;

    case ST_NOBAT:                                  /* [V state 3, present flag 0] */
        /* The stock firmware keeps the probe drive on an empty slot and probes
         * again when the voltage falls below 4.4 V (a battery pulls it down).
         * Own: the stage stays off instead. With the stage-side sense the
         * unloaded output holds its voltage, so a fall below 4.4 V (insertion,
         * or slow decay) starts the next probe. With the cell-side sense
         * (CFG_SENSE_PA6) an empty slot decays towards 0 V (about 1.5 s from
         * a pulse), so the next probe waits CFG_NOBAT_REPROBE_MS; but a cell
         * is visible with the stage off there: a reading in the cell range
         * that holds within CFG_NOBAT_STEADY_MV over CFG_NOBAT_STEADY_MS (an
         * empty output keeps falling) is an insertion: probe now. */
        out_off(n);
        s->present = 0;
        s->t_ms += DT;
        s->off_ms += DT;
#if CFG_SENSE_PA6
        if (s->t_ms % CFG_NOBAT_STEADY_MS == 0u) {
            int d = (int)vf - (int)s->nobat_v;
            if (s->t_ms >= 2u * CFG_NOBAT_STEADY_MS && (int)vf >= CFG_NOBAT_EMPTY_MV &&
                (int)vf < CFG_PROBE_NOBAT_MV - CFG_PROBE_WINDOW_MV &&
                d <= CFG_NOBAT_STEADY_MV && d >= -CFG_NOBAT_STEADY_MV) {
                s->state = ST_WAIT;           /* a steady cell voltage: a cell was put in */
                s->t_ms = 0;
                break;
            }
            s->nobat_v = (uint16_t)vf;
        }
#endif
        if (s->t_ms >= (CFG_SENSE_PA6 ? CFG_NOBAT_REPROBE_MS : CFG_NOBAT_COOLDOWN_MS) &&
            (int)vf < CFG_PROBE_NOBAT_MV - CFG_PROBE_WINDOW_MV) {
            s->state = ST_WAIT;
            s->t_ms = 0;
        }
        break;

    case ST_HOLD:                                   /* [V state 3, present flag 1] */
        tick_hold(n, s, vf, i);
        break;

    case ST_RUN:
        tick_run(n, s, vf, i);
        break;

    case ST_FAULT:
        out_off(n);
        s->present = 0;
        s->t_ms += DT;
        if (s->trips >= CFG_TRIP_LATCH_COUNT) {
            if (s->t_ms >= CFG_TRIP_LATCH_MS) { s->trips = 0; s->state = ST_WAIT; s->t_ms = 0; }
        } else if (s->t_ms >= CFG_TRIP_COOLDOWN_MS) {
            s->state = ST_WAIT;
            s->t_ms = 0;
        }
        break;

    default:
        to_wait(n, s);
        break;
    }
}

/* ------------------------------------------------------------------------ */
void stage_init(void)
{
    unsigned n;
    hal_all_stages_off();
    memset(s_s, 0, sizeof s_s);
    s_vin_ref = 0; s_vin_ref_valid = 0; s_uv_cnt = 0; s_uv_until = 0;
    s_disarm_until = 0; s_uv_pending = 0; s_armed_raw = 0; s_vin_slow = 0;
    for (n = 0; n < HAL_SLOTS; n++) {
        slot_t *s = &s_s[n];
        s->state = ST_INIT;
        s->mode = STG_OFF;
        s->run_mode = STG_OFF;
        s->cmp_min = CFG_CHG_CMP_MIN_INIT;
        update_ocp(n);
    }
    s_main_on = 0;
    hal_vin_trip_arm(0);
    hal_aux(CFG_SENSE_PA6);           /* PA6 high: slot voltage sensed on the cell side (config.h) */
    hal_main_power(1);
    s_main_on = 1;
}

static void all_slots_off(void)
{
    unsigned n;
    hal_all_stages_off();
    for (n = 0; n < HAL_SLOTS; n++) {
        slot_t *s = &s_s[n];
        if (s->state == ST_RUN) {
            hold_after_run(n, s);             /* battery stays detected, the job resumes */
            s->rest_new = 0;
        } else if (s->state == ST_PROBE) {
            s->state = ST_WAIT;
            s->present = 0;
            s->t_ms = 0;
        } else if (s->state == ST_HOLD) {
            s->t_ms = 0;                      /* battery stays present; drive returns after the off time */
        }
    }
}

void stage_all_off(void)
{
    unsigned n;
    hal_all_stages_off();
    for (n = 0; n < HAL_SLOTS; n++) {
        s_s[n].mode = STG_OFF;
        s_s[n].run_mode = STG_OFF;
        to_wait(n, &s_s[n]);
    }
}

static void uv_event(void)
{
    hal_all_stages_off();
    hal_main_power(0);
    s_main_on = 0;
    s_uv_until = hal_millis() + CFG_UV_OFF_MS;
    s_uv_pending = 1;
    s_uv_cnt = 0;
    s_armed_raw = 0;
    hal_vin_trip_arm(0);
    all_slots_off();
}

int stage_uv_event_pending(void)
{
    int p = s_uv_pending;
    s_uv_pending = 0;
    return p;
}

int stage_main_power_on(void) { return s_main_on; }

void stage_command(unsigned n, uint8_t mode, uint16_t ma)
{
    slot_t *s;
    if (n >= HAL_SLOTS) return;
    s = &s_s[n];
    if (mode > STG_DISCHARGE) mode = STG_OFF;
    if (mode == STG_CHARGE && ma > s->chg_max_ma) ma = s->chg_max_ma;
    if (mode == STG_DISCHARGE && ma > CFG_I_DIS_MAX_MA) ma = CFG_I_DIS_MAX_MA;
    s->target_ma = ma;
    s->mode = mode;
    if (mode == STG_OFF && s->state == ST_RUN)
        hold_after_run(n, s);                 /* stage is off at once, then the hold */
}

uint16_t stage_vmax(unsigned n) { return n < HAL_SLOTS ? s_s[n].vmax : 0; }
uint16_t stage_chg_max_ma(unsigned n) { return n < HAL_SLOTS ? s_s[n].chg_max_ma : 0; }

void stage_set_limits(unsigned n, uint16_t vmax_mv, uint16_t cutoff_mv)
{
    if (n >= HAL_SLOTS) return;
    s_s[n].vmax = vmax_mv;
    s_s[n].cutoff = cutoff_mv;
}

void stage_read(unsigned n, stage_info_t *o)
{
    slot_t *s;
    if (n >= HAL_SLOTS) return;
    s = &s_s[n];
    o->present = s->present;
    o->mode = s->mode;
    o->cmd_ma = s->target_ma;
    o->temp_slot_c = (int8_t)measure_temp_slot_c(n);
    o->temp_board_c = (int8_t)measure_temp_board_c();
    o->rint_mohm = s->rint;
    o->v_rest_mv = s->v_rest;
    o->rest_new = s->rest_new;
    s->rest_new = 0;
    o->fault = (uint8_t)((s->fault_why & 0x0Fu) | (s->fault_n << 4) | (s->state == ST_FAULT ? 0x80u : 0u));
    o->hold_ma = s->state == ST_HOLD && s->t_ms >= CFG_HOLD_OFF_MS ? (int16_t)measure_i_ma(n) : 0;
    if (s->state == ST_RUN) {
        o->i_ma = (int16_t)measure_i_ma(n);
        o->v_load_mv = s->v_load;
    } else {
        o->i_ma = 0;
        o->v_load_mv = s->present ? s->v_load : (uint16_t)measure_v_fast_mv(n);
    }
}

int stage_state(unsigned n) { return n < HAL_SLOTS ? s_s[n].state : -1; }

int stage_charging_any(void)
{
    unsigned n;
    for (n = 0; n < HAL_SLOTS; n++)
        if (s_s[n].state == ST_RUN && s_s[n].run_mode == STG_CHARGE) return 1;
    return 0;
}

static uint16_t vin_raw(uint32_t mv)
{
    /* inverse of sm_vin_mv: mv = raw * 3300 * 43 / 4096 / 10 */
    uint32_t r = (mv * 40960u) / 141900u;
    return (uint16_t)(r > 4095u ? 4095u : r);
}

void stage_tick10(void)
{
    unsigned n;
    uint16_t trips;
    uint32_t now = hal_millis();
    uint32_t vin;
    int running = 0;

    trips = hal_trips_take();     /* first: the HAL keeps tripped stages locked until this is read */
    measure_v_tick_latch();       /* closes the voltage window of the tick that ended */
    if (!measure_have_data() || measure_age_ms() > CFG_MEASURE_TIMEOUT_MS) {
        /* no trustworthy measurement: nothing may stay driven */
        hal_all_stages_off();
        for (n = 0; n < HAL_SLOTS; n++) if (s_s[n].state != ST_INIT) to_wait(n, &s_s[n]);
        if (trips & 0x100u) uv_event();
        return;
    }

    if (trips & 0x100u) uv_event();
    for (n = 0; n < HAL_SLOTS; n++)
        if (trips & (1u << n)) fault(n, &s_s[n], STG_FAULT_OCP);

    /* main power returns after the hold time */
    if (!s_main_on) {
        if ((int32_t)(now - s_uv_until) < 0) return;
        hal_main_power(1);
        s_main_on = 1;
        s_disarm_until = now + CFG_UV_DISARM_MS;
        s_vin_ref_valid = 0;
    }

    /* input voltage [V PowerHw_Task10ms 0x5D38] */
    vin = measure_vin_mv();
    if (s_vin_slow == 0 || !s_vin_ref_valid) s_vin_slow = vin;
    else s_vin_slow = s_vin_slow + (vin > s_vin_slow ? (vin - s_vin_slow) / CFG_VIN_TRACK_DIV : 0) - (vin < s_vin_slow ? (s_vin_slow - vin) / CFG_VIN_TRACK_DIV : 0);
    for (n = 0; n < HAL_SLOTS; n++)
        if (s_s[n].state == ST_RUN) running = 1;
    if (!running || !s_vin_ref_valid) { s_vin_ref = vin; s_vin_ref_valid = 1; }
    if (vin < CFG_VIN_MIN_MV || vin + CFG_VIN_SAG_MV < s_vin_ref) {
        if (++s_uv_cnt >= CFG_VIN_UV_TICKS) uv_event();
        else hal_all_stages_off();
        return;
    }
    s_uv_cnt = 0;

    for (n = 0; n < HAL_SLOTS; n++) tick_slot(n, &s_s[n]);

    /* fast under-voltage trip, armed while charging from a low reference */
    {
        uint16_t want = 0;
        if (stage_charging_any() && s_vin_ref < CFG_VIN_TRIP_REF_MAX_MV && (int32_t)(now - s_disarm_until) >= 0 &&
            s_vin_slow > CFG_VIN_TRIP_MARGIN_MV)
            want = vin_raw(s_vin_slow - CFG_VIN_TRIP_MARGIN_MV);
        if (want != s_armed_raw && (want == 0 || s_armed_raw == 0 || want > s_armed_raw + 3u || want + 3u < s_armed_raw)) {
            hal_vin_trip_arm(want);
            s_armed_raw = want;
        }
    }
}
