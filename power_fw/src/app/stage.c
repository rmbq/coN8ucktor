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
enum { ST_INIT, ST_WAIT, ST_PROBE, ST_NOBAT, ST_IDLE, ST_PAUSE, ST_RUN, ST_FAULT, ST_HOLD };

typedef struct {
    uint8_t  state;
    uint8_t  mode;            /* commanded by the job layer */
    uint8_t  run_mode;        /* mode the stage regulates, or is about to */
    uint8_t  present;
    uint8_t  rest_new;
    uint8_t  first_pause;     /* the pause before the first regulation */
    uint8_t  reset_done;      /* slow filter restarted in this pause */
    uint8_t  trips;
    uint8_t  fb_hits;
    uint16_t target_ma;
    uint16_t duty;            /* regulation value: charge compare or discharge duty */
    uint16_t cmp_min;         /* lowest charge compare (most drive) */
    uint16_t peak_ma, peak_cmp;
    uint16_t v_load, v_rest, v_ref, v_hold, rint;
    int16_t  i_hold;
    uint32_t t_ms, cnt_ms, run_ms, off_ms, sense_ms, bleed_ms;
    uint16_t vmax, cutoff, sense_cmp, chg_max_ma;
    uint8_t  v_over, v_dyn;
} slot_t;

static slot_t   s_s[HAL_SLOTS];
static uint32_t s_pause_acc;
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

static void to_wait(unsigned n, slot_t *s)
{
    out_off(n);
    s->state = ST_WAIT;
    s->present = 0;
    s->t_ms = 0;
    s->cnt_ms = 0;
    s->rest_new = 0;
    s->rint = 0;
}

static void fault(unsigned n, slot_t *s)
{
    out_off(n);
    s->present = 0;
    s->state = ST_FAULT;
    s->t_ms = 0;
    if (s->trips < 255) s->trips++;
}

static void enter_idle(unsigned n, slot_t *s)
{
    hal_set_charge(n, HAL_CHARGE_OFF);
    hal_set_discharge(n, HAL_DISCHARGE_OFF);
    s->state = ST_IDLE;
    s->bleed_ms = 0;
    s->t_ms = 0;
    s->v_ref = 0;
    measure_v_slow_restart(n);
}

static void enter_pause(unsigned n, slot_t *s, uint8_t first)
{
    s->i_hold = (int16_t)measure_i_ma(n);
    s->v_hold = (uint16_t)measure_v_fast_mv(n);
    if (first) { s->i_hold = 0; s->v_load = s->v_hold; }
    out_off(n);
    s->state = ST_PAUSE;
    s->t_ms = 0;
    s->reset_done = 0;
    s->first_pause = first;
    s->off_ms = 0;
    if (first) s_pause_acc = 0;           /* [V Task10ms: a starting slot restarts the counter] */
}

/* A battery was found [V state 2 -> 3, present flag 0x32 = 1]: stage off for
 * CFG_HOLD_OFF_MS, then the probe compare is held. The removal countdown
 * starts at the confirmation count, as the stock firmware reuses it. */
static void enter_hold(unsigned n, slot_t *s, uint32_t vf)
{
    out_off(n);
    s->state = ST_HOLD;
    s->present = 1;
    s->t_ms = 0;
    s->cnt_ms = CFG_PROBE_CONFIRM_MS;
    s->v_rest = (uint16_t)vf;
    s->v_load = (uint16_t)vf;
    s->v_ref = (uint16_t)vf;               /* voltage at the find: hold reference */
    s->rint = 0;
    s->rest_new = 1;
}

static void hold_removed(unsigned n, slot_t *s)
{
    out_off(n);
    s->present = 0;
    s->state = ST_NOBAT;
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
    if (s->mode != STG_OFF) { s->run_mode = s->mode; enter_pause(n, s, 1); return; }
    if (s->t_ms < CFG_HOLD_OFF_MS) { out_off(n); s->sense_ms = 0; return; }
    if (i > CFG_I_ABS_MAX_MA || measure_i_saturated(n)) { fault(n, s); return; }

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
    }
}

/* ------------------------------------------------------------------------ */
static void tick_run(unsigned n, slot_t *s, uint32_t vf, int32_t i, int pause_req)
{
    s->run_ms += DT;

    if (s->mode == STG_OFF) { out_off(n); enter_idle(n, s); return; }
    if (s->mode != s->run_mode) { s->run_mode = s->mode; enter_pause(n, s, 1); return; }
    if (pause_req) { enter_pause(n, s, 0); return; }

    s->v_load = (uint16_t)vf;

    /* absolute voltage ceiling of the battery type [own] */
    if (vf > (s->vmax ? s->vmax : CFG_VMAX_DEFAULT_MV)) {
        if (++s->v_over >= CFG_VMAX_TICKS) { fault(n, s); return; }
    } else {
        s->v_over = 0;
    }
    if (s->run_mode == STG_CHARGE) {
        uint32_t rm = (uint32_t)s->rint * CFG_CEIL_RMULT;
        uint32_t ia = i > 0 ? (uint32_t)i : 0u;
        if (rm < CFG_CEIL_RMIN_MOHM) rm = CFG_CEIL_RMIN_MOHM;
        if (vf > s->v_rest + CFG_CEIL_BASE_MV + ia * rm / 1000u) {
            if (++s->v_dyn >= CFG_CEIL_TICKS) { fault(n, s); return; }
        } else {
            s->v_dyn = 0;
        }
    }
    if (measure_i_saturated(n)) { fault(n, s); return; }

    if (s->run_mode == STG_CHARGE) {
        int err;
        if (i > CFG_I_ABS_MAX_MA) { fault(n, s); return; }
        err = ((int)i - (int)s->target_ma) / CFG_CHG_ERR_DIV;
        if (err > CFG_CHG_ERR_MAX) err = CFG_CHG_ERR_MAX;
        if (err < CFG_CHG_ERR_MIN) err = CFG_CHG_ERR_MIN;
        if (err > CFG_CHG_DEADBAND || err < -CFG_CHG_DEADBAND) {
            int cmp = (int)s->duty + err;
            if (cmp < (int)s->cmp_min) cmp = (int)s->cmp_min;
            /* foldback learning [V PowerHw_RegulateCharge 0x5724] */
            if ((int)s->peak_ma < i) {
                s->peak_ma = (uint16_t)i;
                s->peak_cmp = (uint16_t)cmp;
                s->fb_hits = 0;
            } else if (i < (int)s->peak_ma * CFG_FB_PEAK_PCT / 100 && cmp <= (int)s->peak_cmp &&
                       (int)s->peak_ma > CFG_FB_PEAK_MIN_MA && ++s->fb_hits >= CFG_FB_HITS) {
                int m = (int)s->peak_cmp + CFG_FB_CMP_STEP;
                if (m > CFG_FB_CMP_MAX) m = CFG_FB_CMP_MAX;
                s->cmp_min = (uint16_t)m;
                s->peak_ma = 0;
                s->fb_hits = 0;
                s->peak_cmp = CFG_FB_RESTART_CMP;
                cmp = start_cmp(s->v_rest);
                s->sense_cmp = (uint16_t)(cmp - CFG_SENSE_CMP_DROP);
            }
            /* drive high but no current: sense broken or output open. Hold the drive, fault after a while */
            if (i < CFG_SENSE_I_MA && i > -CFG_SENSE_I_MA && cmp < (int)s->sense_cmp) cmp = (int)s->sense_cmp;
            apply_chg(n, s, cmp);
        }
        if (i < CFG_SENSE_I_MA && i > -CFG_SENSE_I_MA && s->duty <= s->sense_cmp) {
            s->sense_ms += DT;
            if (s->sense_ms >= CFG_SENSE_MS) { fault(n, s); return; }
        } else {
            s->sense_ms = 0;
        }
        if (s->run_ms >= CFG_RUN_HOLDOFF_MS) {
            if (i > CFG_REMOVE_CHG_I_MA || (int)vf < CFG_REMOVE_CHG_V_MV) s->cnt_ms = 0;
            else s->cnt_ms += DT;
        }
    } else {
        int d;
        if (i < -CFG_I_ABS_MAX_MA) { fault(n, s); return; }
        d = sm_discharge_step((int)s->duty, (int)i, (int)s->target_ma, (int)vf) - (int)s->duty;
        if (d > CFG_DIS_STEP_MAX) d = CFG_DIS_STEP_MAX;
        if (d < -CFG_DIS_STEP_MAX) d = -CFG_DIS_STEP_MAX;
        {
            int nd = (int)s->duty + d;
            if (i < CFG_SENSE_I_MA && i > -CFG_SENSE_I_MA && nd > CFG_SENSE_DIS_DUTY) {
                nd = CFG_SENSE_DIS_DUTY;
                s->sense_ms += DT;
                if (s->sense_ms >= CFG_SENSE_MS) { fault(n, s); return; }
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

static void tick_pause(unsigned n, slot_t *s)
{
    s->t_ms += DT;
    s->off_ms += DT;
    if (s->t_ms >= CFG_PAUSE_FILTER_RESET_MS && !s->reset_done) {
        measure_v_slow_restart(n);
        s->reset_done = 1;
    } else if (s->t_ms > CFG_PAUSE_FILTER_RESET_MS) {
        measure_v_slow_push(n);
    }
    if (s->t_ms < CFG_PAUSE_MS) return;

    if (s->off_ms >= CFG_ZERO_OFF_MS) {
        int z = measure_zero_capture(n);
        if (z < 0) { fault(n, s); return; }
        if (z > 0) update_ocp(n);
    }
    s->v_rest = (uint16_t)measure_v_slow_mv(n);
    if (s->run_mode == STG_CHARGE && !s->first_pause)
        s->rint = (uint16_t)sm_rint_mohm(s->v_hold, s->v_rest, s->i_hold);
    else if (s->run_mode != STG_CHARGE)
        s->rint = 0;
    s->rest_new = 1;

    if (s->mode == STG_OFF) { enter_idle(n, s); return; }
    if (s->mode != s->run_mode) { s->run_mode = s->mode; enter_pause(n, s, 1); return; }

    s->cnt_ms = 0;
    s->run_ms = 0;
    s->state = ST_RUN;
    if (s->first_pause) {
        s->first_pause = 0;
        s->cmp_min = CFG_CHG_CMP_MIN_INIT;
        s->peak_ma = 0; s->peak_cmp = CFG_FB_RESTART_CMP; s->fb_hits = 0;
        s->cnt_ms = 0; s->sense_ms = 0; s->v_over = 0; s->v_dyn = 0;
        if (s->run_mode == STG_CHARGE) {
            int c0 = start_cmp(s->v_rest);
            s->sense_cmp = (uint16_t)(c0 - CFG_SENSE_CMP_DROP);
            apply_chg(n, s, c0);
        } else {
            apply_dis(n, s, CFG_DIS_START_CMP);
        }
    } else if (s->run_mode == STG_CHARGE) {
        apply_chg(n, s, s->duty);
    } else {
        apply_dis(n, s, s->duty);
    }
}

static void tick_slot(unsigned n, slot_t *s, int pause_req)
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
            if (z < 0) { fault(n, s); break; }
            if (z > 0) update_ocp(n);
        }
        if (measure_slot_ntc_open(n)) { s->t_ms = 0; break; }      /* open NTC: never start */
        if (s->t_ms >= CFG_WAIT_MS && (int)vf >= CFG_PROBE_NOBAT_MV - CFG_PROBE_WINDOW_MV) {
            /* own: the output still holds the voltage of the last probe, so the
             * slot is empty: no new pulse (repeated pulses pump the unloaded
             * output up to 7..10 V and are audible, first board) */
            s->state = ST_NOBAT;
            s->t_ms = 0;
        } else if (s->t_ms >= CFG_WAIT_MS) {
            s->state = ST_PROBE;
            s->t_ms = 0;
            s->cnt_ms = 0;
            s->cmp_min = (uint16_t)probe_floor();
            apply_chg(n, s, start_cmp(vf));
        }
        break;

    case ST_PROBE:                                  /* [V state 2] */
        s->t_ms += DT;
        if (i > CFG_I_ABS_MAX_MA || measure_i_saturated(n)) { fault(n, s); break; }
        if (vf >= CFG_PROBE_NOBAT_MV || s->t_ms >= CFG_PROBE_TIMEOUT_MS) {
            out_off(n);
            s->state = ST_NOBAT;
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
            if (s->cnt_ms >= CFG_PROBE_CONFIRM_MS) enter_hold(n, s, vf);
        }
        break;

    case ST_NOBAT:                                  /* [V state 3, present flag 0] */
        /* The stock firmware keeps the probe drive on an empty slot and probes
         * again when the voltage falls below 4.4 V (a battery pulls it down).
         * Own: the stage stays off instead; the unloaded output holds its
         * voltage and is visible with the stage off, so a fall below 4.4 V
         * (insertion, or slow decay) starts the next probe. */
        out_off(n);
        s->present = 0;
            s->t_ms += DT;
        s->off_ms += DT;
        if (s->t_ms >= CFG_NOBAT_COOLDOWN_MS && (int)vf < CFG_PROBE_NOBAT_MV - CFG_PROBE_WINDOW_MV) {
            s->state = ST_WAIT;
            s->t_ms = 0;
        }
        break;

    case ST_IDLE: {                                 /* [V state 9] passive removal watch */
        uint32_t vs;
        s->t_ms += DT;
        measure_v_slow_push(n);
        vs = measure_v_slow_mv(n);
        s->v_rest = (uint16_t)vs;
        s->v_load = (uint16_t)vs;
        if (s->cutoff && s->bleed_ms < CFG_BLEED_MAX_MS && (int)vs > (int)s->cutoff) {
            s->bleed_ms += DT;
            hal_set_discharge(n, CFG_IDLE_BLEED_CMP);
        } else {
            hal_set_discharge(n, HAL_DISCHARGE_OFF);
        }
        if (s->t_ms >= 60) {
            if (s->v_ref == 0 || vs > s->v_ref) s->v_ref = (uint16_t)vs;
            if ((int)vs < CFG_IDLE_MIN_MV || (int)vs + CFG_IDLE_DROP_MV < (int)s->v_ref) {
                to_wait(n, s);
                break;
            }
        }
        if (s->mode != STG_OFF && s->t_ms >= 60) {
            s->run_mode = s->mode;
            enter_pause(n, s, 1);
        }
        break;
    }

    case ST_HOLD:                                   /* [V state 3, present flag 1] */
        tick_hold(n, s, vf, i);
        break;

    case ST_PAUSE:
        tick_pause(n, s);
        break;

    case ST_RUN:
        tick_run(n, s, vf, i, pause_req);
        break;

    case ST_FAULT:
        out_off(n);
        s->present = 0;
        s->t_ms += DT;
        if (s->trips >= CFG_TRIP_LATCH_COUNT) {
            if ((int)vf < CFG_IDLE_MIN_MV) { s->trips = 0; s->state = ST_WAIT; s->t_ms = 0; }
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
    s_pause_acc = 0; s_vin_ref = 0; s_vin_ref_valid = 0; s_uv_cnt = 0; s_uv_until = 0;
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
    hal_main_power(1);
    s_main_on = 1;
}

static void all_slots_off(void)
{
    unsigned n;
    hal_all_stages_off();
    for (n = 0; n < HAL_SLOTS; n++) {
        slot_t *s = &s_s[n];
        if (s->state == ST_RUN || s->state == ST_PAUSE) {
            s->state = ST_IDLE;               /* battery stays detected, the job resumes */
            s->t_ms = 0;
            s->v_ref = 0;
            s->rest_new = 0;
            s->i_hold = 0;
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
    if (mode == STG_OFF && (s->state == ST_RUN || s->state == ST_PAUSE)) {
        out_off(n);
        enter_idle(n, s);                     /* stage is off at once */
    }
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
    if (s->state == ST_PAUSE) {
        o->i_ma = s->i_hold;
        o->v_load_mv = s->v_hold;
    } else if (s->state == ST_RUN) {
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
        if ((s_s[n].state == ST_RUN || s_s[n].state == ST_PAUSE) && s_s[n].run_mode == STG_CHARGE) return 1;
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
    int running = 0, pause_req = 0;

    trips = hal_trips_take();     /* first: the HAL keeps tripped stages locked until this is read */
    if (!measure_have_data() || measure_age_ms() > CFG_MEASURE_TIMEOUT_MS) {
        /* no trustworthy measurement: nothing may stay driven */
        hal_all_stages_off();
        for (n = 0; n < HAL_SLOTS; n++) if (s_s[n].state != ST_INIT) to_wait(n, &s_s[n]);
        if (trips & 0x100u) uv_event();
        return;
    }

    if (trips & 0x100u) uv_event();
    for (n = 0; n < HAL_SLOTS; n++)
        if (trips & (1u << n)) fault(n, &s_s[n]);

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
        if (s_s[n].state == ST_RUN || s_s[n].state == ST_PAUSE) running = 1;
    if (!running || !s_vin_ref_valid) { s_vin_ref = vin; s_vin_ref_valid = 1; }
    if (vin < CFG_VIN_MIN_MV || vin + CFG_VIN_SAG_MV < s_vin_ref) {
        if (++s_uv_cnt >= CFG_VIN_UV_TICKS) uv_event();
        else hal_all_stages_off();
        return;
    }
    s_uv_cnt = 0;

    if (running) {
        s_pause_acc += DT;
        if (s_pause_acc >= CFG_PAUSE_PERIOD_MS) { s_pause_acc = 0; pause_req = 1; }
    } else {
        s_pause_acc = 0;
    }

    for (n = 0; n < HAL_SLOTS; n++) tick_slot(n, &s_s[n], pause_req);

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
