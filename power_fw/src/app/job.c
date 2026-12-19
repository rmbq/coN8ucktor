#include <stdlib.h>
#include <string.h>
#include "chem.h"
#include "config.h"
#include "hal.h"
#include "job.h"
#include "stage.h"

#define DT CFG_JOB_TICK_MS

enum { RUN_START = 0, RUN_ON = 1, RUN_STOP = 2 };
enum { FLAG_NOBAT = 1, FLAG_TEMP = 4, FLAG_CAP = 8, FLAG_PEAK = 0x10, FLAG_HIGHV = 0x20 };

typedef struct {
    uint32_t count;
    int32_t  sum;
    uint16_t v0, v1, target;
    uint8_t  started, result;
} detect_t;

typedef struct {
    /* request */
    uint8_t  task, type_sel, run, jstate, type_use, auto_det;
    uint8_t  phase;
    uint8_t  own;             /* the running job came from a D6 slot job, not from D4 */
    uint16_t flags;
    uint16_t i_req;           /* current of the running phase */
    uint8_t  dis;             /* the running phase discharges: i_req comes from p_idis, else p_ichg */
    /* job values, fixed at the start: 0 in p_vchg / p_vcut = value of the type */
    uint16_t p_vchg, p_vcut, p_ichg, p_idis;
    uint16_t p_cap;           /* Ni charge: capacity cut-off, 0 = type limit */
    uint8_t  p_dv;
    uint8_t  p_cycles;        /* cycle job: discharge/charge pairs */
    uint16_t p_rest_chg, p_rest_dis;  /* cycle job: rests, s */
    uint8_t  cyc_n;           /* cycle job: the cycle that runs, 1..p_cycles */
    uint16_t cyc_dis_mah;     /* cycle job: capacity of the last finished discharge */
    uint8_t  tg_hold;         /* target job: stage off (its hold trickle), waiting or at the target */
    uint8_t  tg_hot;          /* target job: too hot, held until it cools */
    uint32_t t_tg;            /* target job: time in the hold, ms (up to CFG_TGT_SETTLE_MS) */
    /* measurements */
    uint8_t  present, rest_new;
    uint8_t  fault;           /* stage_info_t fault, reported in D5 s[31] */
    int8_t   temp_slot, temp_board;
    uint16_t v_rest, v_load, rint;    /* rint: last raw R_int, slot contacts included */
    uint16_t rint_cell;       /* reported R_int: filtered, minus CFG_RINT_BOARD_MOHM; 0 = not measured */
    uint16_t rint_hist[3];    /* last raw values, for the median */
    uint8_t  rint_n;          /* raw values in rint_hist, up to 3 */
    uint32_t rint_f;          /* filtered R_int x 16 */
    int32_t  i_ma;
    int16_t  hold_ma;         /* the stage's hold trickle */
    /* outputs */
    uint8_t  soc, finish, done, taper, cv, chem_det, ratchet;
    uint8_t  chg_new;         /* a charge phase began and its first step has not run yet */
    int32_t  i_set;           /* commanded current, negative = discharge */
    uint16_t cmd_ma;
    int32_t  p_mw;
    int32_t  mah, mwh;
    uint32_t acc_a, acc_e;
    uint32_t time_ms;
    uint32_t auto_ms;
    /* limits */
    uint16_t v_pre, v_tgt, cutoff, v_ceil;
    uint16_t lim_temp, lim_cv, lim_pwr, lim_taper;
    uint32_t budget_out, pwr_target, pout_est, i_budget_max;
    /* timers */
    uint32_t t_derate, t_cv, t_rest, t_dis, t_low, t_ul, t_vmax, t_holdoff, t_flat, t_peak;
    uint16_t v_peak;          /* Ni charge: peak of the sum of the dv_ring (mV x CFG_NI_DV_AVG_N) */
    uint16_t dv_ring[CFG_NI_DV_AVG_N];   /* Ni charge: the last rest voltages, for -dV and flat */
    uint8_t  dv_n, dv_i;      /* readings in dv_ring (up to CFG_NI_DV_AVG_N), next index */
    uint16_t dv_i_ref;        /* Ni charge: commanded current the dv_ring and the peak belong to */
    uint32_t t_dv_wait;       /* Ni charge: ms left before -dV runs again after a current cut */
    uint8_t  flat_n, flat_i;
    uint8_t  ceil_n;          /* job ticks in a row near the static ceiling */
    uint16_t flat[CFG_NI_FLAT_SAMPLES];
    detect_t det;
} job_t;

static job_t   s_j[HAL_SLOTS];
static struct {
    uint8_t  valid, task, type;
    uint16_t budget, current;
    uint8_t  prev_valid, prev_task, prev_type;
    uint16_t prev_current;
} s_set;
/* per-slot jobs from D6; task JOB_TASK_GLOBAL = follow the D4 settings */
typedef struct {
    uint8_t  gen, task, type, dv, restart, cycles;
    uint16_t chg_mv, cut_mv, chg_ma, dis_ma, cap_mah, rest_chg_s, rest_dis_s;
} slot_cfg_t;
static slot_cfg_t s_cfg[HAL_SLOTS];
static const uint16_t s_slot_lim[CHEM_TYPES][4] = { CFG_SLOT_LIMIT_ROWS };
static const uint16_t s_tgt_lim[CHEM_TYPES][2] = { CFG_SLOT_TARGET_ROWS };
static uint32_t s_budget_cap;
static uint32_t s_cap_until;
static uint32_t s_sum_chg_in;
static uint32_t s_ms;

/* ------------------------------------------------------------------------ */
static uint32_t efficiency(const job_t *c)
{
    return c->v_load < CFG_EFF_V_MV ? CFG_EFF_LOW_PCT : CFG_EFF_HIGH_PCT;     /* [V 0x4658] */
}

static void meter_reset(job_t *c)
{
    c->mah = c->mwh = 0;
    c->acc_a = c->acc_e = 0;
}

static void meter_integrate(job_t *c)
{
    uint32_t a = (uint32_t)abs(c->i_ma) * CFG_METER_PCT / 100u;
    uint32_t e = (uint32_t)abs(c->p_mw);
    c->acc_a += (uint32_t)DT * a;
    c->acc_e += (uint32_t)DT * e;
    if (c->acc_a >= CFG_METER_DIV) {
        int32_t k = (int32_t)(c->acc_a / CFG_METER_DIV);
        c->acc_a %= CFG_METER_DIV;
        c->mah += c->i_ma < 0 ? -k : k;
    }
    if (c->acc_e >= CFG_METER_DIV) {
        int32_t k = (int32_t)(c->acc_e / CFG_METER_DIV);
        c->acc_e %= CFG_METER_DIV;
        c->mwh += c->p_mw < 0 ? -k : k;
    }
}

static void finish(job_t *c, unsigned slot, uint8_t code)
{
    c->done = 1;
    c->finish = code;
    stage_command(slot, STG_OFF, 0);
}

/* ---- charge limits ---------------------------------------------------- */
/* [V Charge_LimitByPower 0x45FE] returns the allowed current for the request */
static uint32_t limit_by_power(job_t *c, unsigned slot)
{
    uint32_t lim = stage_chg_max_ma(slot), v = c->v_load, req = c->i_req, ib;
    if (c->lim_temp < lim) lim = c->lim_temp;
    if (c->lim_cv < lim) lim = c->lim_cv;
    c->pout_est = (req * v / 1000u) * CFG_PWR_EST_PCT / 100u;
    ib = v ? c->budget_out * 1000u / v : 0u;
    if (ib < lim) lim = ib;
    if (lim < CFG_I_MIN_MA) lim = CFG_I_MIN_MA;
    c->lim_pwr = (uint16_t)lim;
    return lim < req ? lim : req;
}

static void set_charge_current(job_t *c, unsigned slot, uint32_t v)
{
    uint32_t l = limit_by_power(c, slot);
    if (l < v) v = l;
    if (v < CFG_I_MIN_MA) v = CFG_I_MIN_MA;
    c->i_set = (int32_t)v;
    c->cmd_ma = (uint16_t)v;
    stage_command(slot, STG_CHARGE, (uint16_t)v);
}

static void set_power_budget(job_t *c, uint32_t mw)
{
    c->budget_out = mw * efficiency(c) / 100u;                         /* [V 0x46BA] */
    c->i_budget_max = c->budget_out * 1000u / chem_get(c->type_use)->charge_mv * CFG_BUDGET_I_PCT / 100u;
    if (mw == 0) c->i_set = CFG_I_MIN_MA;
}

/* Static voltage ceiling of a type [own], told to the stage whenever the type in use changes. */
static void apply_limits(job_t *c, unsigned slot, uint8_t type)
{
    const chem_t *ch = chem_get(type);
    uint16_t base = ch->charge_mv, cut = ch->cutoff_mv;
    if (type == c->type_sel && c->p_vchg > base) base = c->p_vchg;
    if (ch->algo == CHEM_ALGO_NI && base < CFG_NI_VSTOP_MV) base = CFG_NI_VSTOP_MV;
    if (type == c->type_sel && c->p_vcut) cut = c->p_vcut;
    c->v_ceil = (uint16_t)(base + (ch->fam == CHEM_FAM_NI ? CFG_VMAX_NI_MARGIN_MV : CFG_VMAX_LI_MARGIN_MV));
    stage_set_limits(slot, c->v_ceil, cut);
}

/* Cut the current when the loaded voltage nears the static ceiling (before the stage has to fault).
 * The voltage is the one the stage checks against that ceiling: the loaded reading minus I x R_int,
 * R_int capped at CFG_VCORR_R_MAX_MOHM. The raw loaded reading carries the slot contact drop (about
 * 0.23 ohm, 0.35 V at 1.5 A on the first board), so a Ni cell at 1.40 V already tripped the guard and
 * the current ratcheted down for the rest of the charge. The reading also has single-tick spikes of
 * about +0.3 V (first board), so the cut needs CFG_CEIL_SOFT_TICKS job ticks in a row, as the stage's
 * own ceilings need several ticks. */
static void ceiling_guard(job_t *c)
{
    uint32_t r, d, v;
    if (c->i_ma <= 0) { c->ceil_n = 0; return; }
    r = c->rint < CFG_VCORR_R_MAX_MOHM ? c->rint : CFG_VCORR_R_MAX_MOHM;
    d = (uint32_t)c->i_ma * r / 1000u;
    v = c->v_load > d ? c->v_load - d : 0u;
    if (v + CFG_CEIL_SOFT_MV <= c->v_ceil) { c->ceil_n = 0; return; }
    if (c->ceil_n < CFG_CEIL_SOFT_TICKS) c->ceil_n++;
    if (c->ceil_n >= CFG_CEIL_SOFT_TICKS) {
        uint32_t base = c->lim_cv < c->i_set ? c->lim_cv : (uint32_t)c->i_set;
        uint32_t n = base * CFG_CEIL_SOFT_PCT / 100u;
        c->lim_cv = (uint16_t)(n < CFG_I_MIN_MA ? CFG_I_MIN_MA : n);
    }
}

/* ---- begin phases ------------------------------------------------------ */
static void begin_charge(job_t *c, unsigned slot, uint8_t type)
{
    const chem_t *ch = chem_get(type);
    c->type_use = type;
    c->v_tgt = ch->charge_mv;                  /* [V Charge_Setup 0x4DC0] */
    if (c->p_vchg && type == c->type_sel) c->v_tgt = c->p_vchg;         /* slot job */
    if (ch->algo == CHEM_ALGO_NI && c->v_tgt < CFG_NI_VSTOP_MV) c->v_tgt = CFG_NI_VSTOP_MV;
    c->v_pre = ch->pre_mv;
    c->i_req = c->p_ichg;
    c->dis = 0;
    meter_reset(c);
    memset(&c->det, 0, sizeof c->det);
    c->chem_det = 0;
    c->v_peak = 0;
    c->dv_n = c->dv_i = 0;
    c->dv_i_ref = 0;
    c->t_dv_wait = 0;
    c->cv = 0; c->done = 0; c->finish = 0; c->taper = 0;
    c->chg_new = 1;
    c->lim_temp = c->lim_cv = CFG_I_CHG_MAX_MA;
    c->t_derate = c->t_cv = c->t_peak = c->t_vmax = c->t_holdoff = c->t_flat = 0;
    c->ceil_n = 0;
    c->flat_n = c->flat_i = 0;
    c->ratchet = 0;
    c->t_rest = 0;
    c->auto_det = type;
    c->i_set = CFG_I_START_MA;
    c->cmd_ma = CFG_I_START_MA;
    apply_limits(c, slot, type);
    stage_command(slot, STG_CHARGE, CFG_I_START_MA);
}

static void begin_discharge(job_t *c, unsigned slot, uint8_t type)
{
    if (type == 0)                              /* [own] Auto: decide by the voltage */
        type = c->v_rest >= CFG_AUTO_LI_MIN_MV ? CFG_AUTO_DIS_LI_TYPE : CFG_AUTO_DIS_NI_TYPE;
    c->cutoff = chem_get(type)->cutoff_mv;      /* [V Discharge_Setup 0x5070] */
    if (c->p_vcut && type == c->type_sel) c->cutoff = c->p_vcut;        /* slot job */
    c->type_use = type;
    c->i_req = c->p_idis;
    c->dis = 1;
    meter_reset(c);
    c->done = 0; c->taper = 0; c->finish = 0;
    c->pwr_target = CFG_DIS_PWR_MW;
    c->budget_out = CFG_DIS_PWR_MW;
    c->lim_temp = c->lim_taper = CFG_I_DIS_MAX_MA;
    c->pout_est = 0;
    c->t_derate = c->t_dis = c->t_low = c->t_ul = 0;
    c->ratchet = 0;
    c->t_rest = 0;
    c->i_set = -(int32_t)CFG_I_START_MA;
    c->cmd_ma = CFG_I_START_MA;
    apply_limits(c, slot, type);
    stage_command(slot, STG_DISCHARGE, CFG_I_START_MA);
}

/* ---- chemistry detection (Li-ion or LiFePO4) --------------------------- */
static uint8_t detect_update(detect_t *d, uint16_t v)
{
    if (d->result) return d->result;
    if (!d->started) {
        if (v >= CFG_DETECT_V_LO_MV) {
            if (v < CFG_DETECT_V_HI_MV) {
                d->target = (uint16_t)(v + CFG_DETECT_RISE_MV);
                d->v0 = v;
                d->started = 1;
            } else {
                d->result = 1;
            }
        }
    } else {
        d->sum += (int32_t)v - (int32_t)d->v0;
        d->count++;
        if (v >= d->target) {
            int32_t area = (int32_t)((((int32_t)d->count * ((int32_t)v - (int32_t)d->v0)) >> 1) * CFG_DETECT_RATIO_PCT / 100);
            d->v1 = v;
            d->result = d->sum < area ? 2 : 1;
        }
    }
    return d->result;
}

/* ---- charge temperature rules ------------------------------------------ */
static void charge_derate(job_t *c, unsigned slot, uint32_t hot_ms)
{
    int t = c->temp_slot;
    if (t < CFG_T_HOT_C) {
        if (t < CFG_T_WARM_C) {
            if (t < CFG_T_OK_C && c->lim_temp < CFG_I_CHG_MAX_MA) {
                c->ratchet = 0;
                c->t_derate += DT;
                if (c->t_derate >= CFG_T_STEP_MS) { c->t_derate = 0; c->lim_temp = (uint16_t)(c->lim_temp + CFG_T_UP_MA); }
            }
        } else {
            c->t_derate += DT;
            if (c->t_derate >= CFG_T_STEP_MS) {
                c->t_derate = 0;
                if (c->ratchet <= t) {
                    int cur = (int)c->i_set < (int)c->lim_pwr ? (int)c->i_set : (int)c->lim_pwr;
                    cur -= CFG_T_DOWN_MA;
                    c->ratchet = (uint8_t)t;
                    c->lim_temp = (uint16_t)(cur < CFG_I_MIN_MA ? CFG_I_MIN_MA : cur);
                }
            }
        }
    } else {
        c->t_derate += DT;
        c->lim_temp = CFG_I_MIN_MA;
        if (c->t_derate >= hot_ms) { c->flags |= FLAG_TEMP; finish(c, slot, 3); }
    }
}

static int cap_exceeded(const job_t *c, unsigned pct)
{
    uint32_t lim = chem_get(c->type_use)->cap_mah[CFG_CAP_LIMIT_INDEX];
    return (int32_t)(lim * pct / 100u) < c->mah;
}

/* [own] A cell whose voltage is above anything this chemistry can reach was
 * never charged: it is the wrong type, or faulty. Checked once, on the first
 * step of a charge phase, with the rest voltage measured before any charge
 * current flowed (the stage is only just commanded), so a voltage rise under
 * load later in the charge cannot trip it. Ends with finish code 9, not 1:
 * "Full" would claim a charge that never happened. The in-charge overvoltage
 * rules below (finish 1) are for a charge that has run. */
static int high_at_start(job_t *c, unsigned slot, uint32_t v)
{
    /* Measured against the chemistry's own maximum, not a lower target a slot
     * job may set: a cell already above a chosen lower target is simply full
     * (the rules below end it with code 1). */
    uint32_t max = chem_get(c->type_use)->charge_mv;
    if (c->v_tgt > max) max = c->v_tgt;
    if (!c->chg_new) return 0;
    c->chg_new = 0;
    if (v < max + CFG_OVERVOLT_MV) return 0;
    c->flags |= FLAG_HIGHV;
    finish(c, slot, CFG_FINISH_HIGH_V);
    return 1;
}

/* ---- Li CC/CV [V Charge_CCCV 0x4718] ------------------------------------ */
static void charge_cccv(job_t *c, unsigned slot)
{
    uint32_t v = c->v_rest;

    if (c->done) { stage_command(slot, STG_OFF, 0); return; }
    if (high_at_start(c, slot, v)) return;
    if (!c->chem_det) c->chem_det = detect_update(&c->det, c->v_rest);

    charge_derate(c, slot, CFG_T_HOT_MS_LI);
    if (c->done) return;
    ceiling_guard(c);

    if (v >= (uint32_t)c->v_tgt + CFG_OVERVOLT_MV) {          /* [own] never exceed the target */
        finish(c, slot, 1);
        return;
    }
    if (v < c->v_pre) {
        set_charge_current(c, slot, CFG_I_MIN_MA);
    } else if (!c->cv) {
        if (v < c->v_tgt) {
            set_charge_current(c, slot, (uint32_t)c->i_set + CFG_I_RAMP_MA);
            c->t_cv = 0;
        } else {
            c->t_cv += DT;
            if (c->t_cv >= CFG_CV_ENTER_MS) { c->cv = 1; c->t_cv = 0; c->lim_cv = (uint16_t)c->i_set; }
        }
    } else {
        c->t_cv += DT;
        if (c->rest_new) {
            uint32_t need = 0;
            int reduce = 0;
            if (v > (uint32_t)c->v_tgt + CFG_CV_ABOVE_MV) {
                if (c->lim_cv > CFG_I_MIN_MA) {
                    uint32_t d = (uint32_t)c->lim_cv * CFG_CV_STEP_FAST_PCT / 100u;
                    if (d < CFG_CV_STEP_FAST_MIN_MA) d = CFG_CV_STEP_FAST_MIN_MA;
                    c->lim_cv = (uint16_t)(c->lim_cv > d + CFG_I_MIN_MA ? c->lim_cv - d : CFG_I_MIN_MA);
                    reduce = 1;
                } else need = CFG_CV_END_FAST_MS;
            } else if (v > c->v_tgt) {
                if (c->lim_cv > CFG_I_MIN_MA) {
                    uint32_t d = (uint32_t)c->lim_cv * CFG_CV_STEP_SLOW_PCT / 100u;
                    if (d < CFG_CV_STEP_SLOW_MIN_MA) d = CFG_CV_STEP_SLOW_MIN_MA;
                    c->lim_cv = (uint16_t)(c->lim_cv > d + CFG_I_MIN_MA ? c->lim_cv - d : CFG_I_MIN_MA);
                    reduce = 1;
                } else need = CFG_CV_END_SLOW_MS;
            } else if (!((uint32_t)c->i_set > CFG_CV_END_MIN_MA && c->i_req / CFG_CV_END_RATIO <= (uint32_t)c->i_set)) {
                need = CFG_CV_END_LOW_MS;
            }
            if (reduce) { set_charge_current(c, slot, c->i_req); c->t_cv = 0; }
            else if (need && c->t_cv >= need) finish(c, slot, 1);
        }
        if (c->type_use == 3) finish(c, slot, 1);              /* LiFePO4 ends on reaching CV */
        /* [own] fast guard between rest measurements: estimated rest voltage above target */
        if (!c->done && c->rint && c->i_ma > 0) {
            int32_t est = (int32_t)c->v_load - (int32_t)((uint32_t)c->i_ma * c->rint / 1000u);
            if (est > (int32_t)c->v_tgt + CFG_CV_GUARD_MV && c->lim_cv > CFG_I_MIN_MA) {
                uint32_t d = (uint32_t)c->lim_cv * CFG_CV_STEP_SLOW_PCT / 100u;
                c->lim_cv = (uint16_t)(c->lim_cv > d + CFG_I_MIN_MA ? c->lim_cv - d : CFG_I_MIN_MA);
            }
        }
    }
    if (c->done) return;

    if (cap_exceeded(c, CFG_CAP_FACTOR_LI_PCT)) { c->flags |= FLAG_CAP; finish(c, slot, 4); return; }

    /* voltage peak drop inside the Ni voltage band */
    {
        uint32_t hi = chem_get(9)->charge_mv + CFG_PEAKDROP_V_HI_ADD_MV;
        if (v < hi && v >= CFG_PEAKDROP_V_LO_MV) {
            if (c->v_peak < v) { c->v_peak = (uint16_t)v; c->t_peak = 0; }
            else if ((uint32_t)c->v_peak >= v + CFG_PEAKDROP_MV) {
                c->t_peak += DT;
                if (c->t_peak >= CFG_PEAKDROP_MS) { c->flags |= FLAG_PEAK; finish(c, slot, 8); return; }
            } else if (c->t_peak > 0) {
                c->t_peak -= c->t_peak > DT ? DT : c->t_peak;
            }
        }
    }
    set_charge_current(c, slot, (uint32_t)c->i_set);
}

/* ---- Ni charge [V Charge_Algorithm 0x4B98] ------------------------------ */
static void charge_ni(job_t *c, unsigned slot)
{
    uint32_t v = c->v_rest, vs = 0, vm, k;
    /* -dV in units of the ring sum (mV x CFG_NI_DV_AVG_N) */
    uint32_t dv = (uint32_t)(c->p_dv ? c->p_dv : CFG_NI_DV_MV) * CFG_NI_DV_AVG_N;
    uint32_t dv_low = CFG_NI_DV_LOW_MV * dv / CFG_NI_DV_MV;   /* the low-voltage rule scales with it */
    if (c->done) return;
    {   /* [own] the rest voltage follows the current (the cell's polarization has not decayed after
         * the pause): a lower current lowers it by several mV. A peak taken at another current
         * means nothing, so -dV starts over, ring and peak, when the current moves by more than
         * CFG_NI_DV_I_PCT. After a cut the rest voltage goes on sinking for minutes at the new
         * current, so -dV then also waits CFG_NI_DV_CUT_WAIT_MS. A rise lifts the rest voltage,
         * which cannot look like -dV: no wait. On the first board the temperature rule cut all
         * slots from 1 A to 0.2..0.6 A two to four minutes into a charge, and -dV ended 2000 mAh
         * cells at 43..74 mAh: first on the peak from 1 A, then, with only the ring restarted, on
         * the rest voltage still sinking (about 6 mV in the 80 s after the cut). */
        uint32_t ia = (uint32_t)c->i_set, ref = c->dv_i_ref;
        uint32_t d = ia > ref ? ia - ref : ref - ia;
        if (!ref || d * 100u > ref * CFG_NI_DV_I_PCT) {
            if (ref && ia < ref) c->t_dv_wait = CFG_NI_DV_CUT_WAIT_MS;
            c->dv_i_ref = (uint16_t)ia;
            c->dv_n = c->dv_i = 0;
            c->v_peak = 0;
            c->t_peak = 0;
        }
        if (c->t_dv_wait) c->t_dv_wait -= c->t_dv_wait > DT ? DT : c->t_dv_wait;
    }
    if (c->rest_new) {                                       /* [own] mean of the last rest voltages */
        c->dv_ring[c->dv_i] = (uint16_t)v;
        c->dv_i = (uint8_t)((c->dv_i + 1u) % CFG_NI_DV_AVG_N);
        if (c->dv_n < CFG_NI_DV_AVG_N) c->dv_n++;
    }
    if (c->dv_n >= CFG_NI_DV_AVG_N)
        for (k = 0; k < CFG_NI_DV_AVG_N; k++) vs += c->dv_ring[k];
    vm = vs ? (vs + CFG_NI_DV_AVG_N / 2u) / CFG_NI_DV_AVG_N : v;
    if (high_at_start(c, slot, v)) return;

    c->t_holdoff += DT;
    if (c->t_holdoff >= CFG_NI_HOLDOFF_MS && vs && !c->t_dv_wait) {
        if (c->v_peak < vs) { c->v_peak = (uint16_t)vs; c->t_peak = 0; }
        else if (vs < CFG_NI_DV_LOW_V_MV * CFG_NI_DV_AVG_N) {
            if (c->v_peak < vs + dv_low) { if (c->t_peak) c->t_peak = 0; }
            else {
                c->t_peak += DT;
                if (c->t_peak >= CFG_NI_DV_LOW_MS) { finish(c, slot, 2); return; }
            }
        } else if (c->v_peak < vs + dv) {
            if (c->t_peak) c->t_peak -= c->t_peak > DT ? DT : c->t_peak;
        } else {
            c->t_peak += DT;
            if (c->t_peak >= CFG_NI_DV_MS) { finish(c, slot, 2); return; }
        }
    }
    /* voltage flat: one sample per period, newest against the oldest of the ring,
     * on the mean of the last rest voltages [own] */
    if (vm < CFG_NI_FLAT_MIN_MV) {
        c->t_flat = 0; c->flat_n = 0; c->flat_i = 0;
    } else {
        c->t_flat += DT;
        if (c->t_flat >= CFG_NI_FLAT_PERIOD_MS) {
            c->t_flat = 0;
            c->flat_n++;
            c->flat_i = (uint8_t)(c->flat_i % CFG_NI_FLAT_SAMPLES);
            c->flat[c->flat_i] = (uint16_t)vm;
            if (c->flat_n > CFG_NI_FLAT_SAMPLES) {
                uint16_t oldest = c->flat[(c->flat_i + 1u) % CFG_NI_FLAT_SAMPLES];
                if (vm < (uint32_t)oldest + CFG_NI_FLAT_DELTA_MV) { finish(c, slot, 5); return; }
            }
            c->flat_i++;
        }
    }

    charge_derate(c, slot, CFG_T_HOT_MS_NI);
    if (c->done) return;
    ceiling_guard(c);

    if (c->p_cap) {                                          /* slot job: capacity cut-off, a normal end */
        if (c->mah >= (int32_t)c->p_cap) { finish(c, slot, CFG_FINISH_CAP_SET); return; }
    } else if (cap_exceeded(c, CFG_CAP_FACTOR_NI_PCT)) { c->flags |= FLAG_CAP; finish(c, slot, 4); return; }

    if (v < c->v_tgt) c->t_vmax = 0;
    else {
        c->t_vmax += DT;
        if (c->t_vmax >= CFG_NI_VMAX_MS) { finish(c, slot, 1); return; }
    }
    if (v >= (uint32_t)c->v_tgt + CFG_OVERVOLT_MV) { finish(c, slot, 1); return; }   /* [own] */

    {
        uint32_t cap = chem_get(c->type_use)->cap_mah[CFG_CAP_LIMIT_INDEX];
        if (!((int32_t)(cap / CFG_NI_QUARTER_DIV) >= c->mah || v >= chem_get(c->type_use)->cutoff_mv)) {
            finish(c, slot, CFG_NI_FAIL_FINISH);
            return;
        }
    }
    if (v < c->v_pre) {
        set_charge_current(c, slot, CFG_I_MIN_MA);
        c->t_holdoff = 0; c->t_flat = 0;
    } else {
        set_charge_current(c, slot, (uint32_t)c->i_set + CFG_I_RAMP_MA);
    }
}

/* ---- auto chemistry [V Charge_AutoChemistry 0x4A02] --------------------- */
static void charge_auto(job_t *c, unsigned slot)
{
    if (c->done) return;
    if (c->auto_det == 0) {
        if (c->v_rest < CFG_AUTO_LI_MIN_MV) {
            if (c->v_rest >= chem_get(9)->charge_mv + CFG_AUTO_NI_MARGIN_MV) {
                /* Unknown: above any NiMH, below any Li cell. The stock firmware ends
                 * this with code 1 ("Full"). Here it is code 9 on purpose: nothing
                 * was charged, and "Full" would be wrong. */
                c->auto_det = 6; c->type_use = 6;
                c->chg_new = 0;
                c->flags |= FLAG_HIGHV;
                finish(c, slot, CFG_FINISH_HIGH_V);
                return;
            }
            c->auto_det = 9;
        } else {
            c->auto_det = 4;
        }
    }
    if (c->type_use != c->auto_det) apply_limits(c, slot, c->auto_det);   /* ceiling follows the detected type */
    c->type_use = c->auto_det;
    switch (c->auto_det) {
    case 2: case 3:
        c->type_sel = c->auto_det;
        c->v_tgt = chem_get(c->auto_det)->charge_mv;
        c->v_pre = chem_get(c->auto_det)->cutoff_mv;
        charge_cccv(c, slot);
        break;
    case 4:
        c->v_tgt = chem_get(2)->charge_mv;
        c->v_pre = chem_get(3)->cutoff_mv;
        charge_cccv(c, slot);
        if (c->chem_det == 1) c->auto_det = 2;
        else if (c->chem_det == 2) c->auto_det = 3;
        break;
    default:
        c->v_tgt = chem_get(9)->charge_mv;
        if (c->v_tgt < CFG_NI_VSTOP_MV) c->v_tgt = CFG_NI_VSTOP_MV;
        c->v_pre = chem_get(9)->cutoff_mv;
        charge_ni(c, slot);
        break;
    }
    c->type_use = c->auto_det;
}

/* ---- charge step [V Channel_ChargeStep 0x3F24] -------------------------- */
static void charge_step(job_t *c, unsigned slot)
{
    switch (c->type_sel) {
    case 0: case 4: charge_auto(c, slot); break;
    default:
        if (chem_get(c->type_sel)->algo == CHEM_ALGO_NI) charge_ni(c, slot);
        else charge_cccv(c, slot);
        break;
    }
    c->soc = chem_soc(c->type_use, c->v_rest, 0);
    if (c->done) {
        if (c->jstate == 3) c->jstate = 4;
        c->i_set = 0; c->i_ma = 0; c->p_mw = 0; c->pout_est = 0;
        return;
    }
    c->time_ms += DT;
    if (c->soc >= 100) c->soc = CFG_SOC_MAX;
    else if (c->soc == 0) c->soc = CFG_SOC_MIN;
    c->p_mw = (int32_t)((c->i_ma > 0 ? (uint32_t)c->i_ma : 0u) * c->v_load / 1000u);
    meter_integrate(c);
}

/* ---- discharge ---------------------------------------------------------- */
static void discharge_limits(job_t *c, unsigned slot)
{
    uint32_t v = c->v_rest;
    uint32_t ipow = v ? c->pwr_target * 1000u / v : 0u;
    uint32_t ires = v * CFG_DIS_RES_NUM / CFG_DIS_RES_DEN;
    uint32_t req = c->i_req;
    if (req > CFG_I_DIS_MAX_MA) req = CFG_I_DIS_MAX_MA;
    if (c->lim_temp < req) req = c->lim_temp;
    if (req < ires) ires = req;
    if (ires < ipow) ipow = ires;
    if (c->lim_taper < ipow) ipow = c->lim_taper;
    if (ipow < CFG_I_MIN_MA) ipow = CFG_I_MIN_MA;
    c->lim_pwr = (uint16_t)ipow;
    c->cmd_ma = (uint16_t)ipow;
    c->i_set = -(int32_t)ipow;
    stage_command(slot, STG_DISCHARGE, (uint16_t)ipow);
}

static void discharge_regulate(job_t *c, unsigned slot)
{
    int t = c->temp_slot, tb = c->temp_board;
    if (c->done) return;

    if (t < CFG_DT_HOT_C && tb < CFG_DT_HOT_C) {
        if (t < CFG_DT_WARM_C && tb < CFG_DT_WARM_C) {
            if (t < CFG_DT_OK_C && tb < CFG_DT_OK_C && c->lim_temp < CFG_I_DIS_MAX_MA) {
                c->t_derate += DT;
                c->ratchet = 0;
                if (c->t_derate >= CFG_DT_UP_MS) { c->t_derate = 0; c->lim_temp = (uint16_t)(c->lim_temp + CFG_DT_UP_MA); }
            }
        } else {
            c->t_derate += DT;
            if (c->t_derate >= CFG_DT_DOWN_MS) {
                c->t_derate = 0;
                if (!(t < c->ratchet && tb < c->ratchet)) {
                    int m = t > tb ? t : tb;
                    int cur;
                    if (m > c->ratchet) c->ratchet = (uint8_t)m;
                    cur = -(int)c->i_set;
                    if ((int)c->lim_pwr < cur) cur = (int)c->lim_pwr;
                    cur -= CFG_DT_DOWN_MA;
                    c->lim_temp = (uint16_t)(cur < CFG_I_MIN_MA ? CFG_I_MIN_MA : cur);
                }
            }
        }
    } else {
        c->t_derate += DT;
        c->lim_temp = CFG_I_MIN_MA;
        if (c->t_derate >= CFG_DT_HOT_MS) {
            c->flags |= FLAG_TEMP;
            c->done = 1;
            stage_command(slot, STG_OFF, 0);
            return;
        }
    }

    /* [own] loaded voltage far below the cut-off */
    if (c->v_load && (int)c->v_load + CFG_DIS_UNDERLOAD_MV < (int)c->cutoff && c->i_ma < 0) {
        c->t_ul += DT;
        if (c->t_ul >= CFG_DIS_UNDERLOAD_MS) { c->done = 1; stage_command(slot, STG_OFF, 0); return; }
    } else {
        c->t_ul = 0;
    }

    if (!c->taper) {
        if (c->cutoff < c->v_rest) {
            c->t_dis = 0;
        } else {
            c->t_dis += DT;
            if (c->t_dis >= CFG_DIS_CUTOFF_MS) { c->t_dis = 0; c->taper = 1; c->lim_taper = c->cmd_ma; }
        }
    } else {
        uint32_t req5 = c->i_req / CFG_DIS_END_RATIO;
        if (c->rest_new) {
            if (c->v_rest < c->cutoff) {
                if (c->cmd_ma < CFG_DIS_END_MA || c->cmd_ma < req5) c->done = 1;
                else if (c->lim_taper > CFG_I_MIN_MA) c->lim_taper = (uint16_t)(c->lim_taper * CFG_DIS_TAPER_PCT / 100u);
            } else if (c->v_rest > c->cutoff + CFG_DIS_TAPER_UP_MV) {
                uint32_t n = (uint32_t)c->lim_taper * CFG_DIS_TAPER_UP_PCT / 100u;
                c->lim_taper = (uint16_t)(n > CFG_I_DIS_MAX_MA ? CFG_I_DIS_MAX_MA : n);
            }
            if (c->cmd_ma < req5 && c->t_low == 0) c->t_low = DT;
        }
        if (c->t_low) {
            c->t_low += DT;
            if (c->t_low >= CFG_DIS_END_HOLD_MS) c->done = 1;
        }
        if (c->done) { stage_command(slot, STG_OFF, 0); return; }
    }
    discharge_limits(c, slot);
}

static void discharge_step(job_t *c, unsigned slot)
{
    uint32_t over = (uint32_t)chem_get(c->type_use)->charge_mv * CFG_DIS_OVERV_PCT / 100u;
    discharge_regulate(c, slot);
    if (over < c->v_rest) {                              /* wrong chemistry selected */
        c->flags |= FLAG_PEAK;
        c->done = 1;
        stage_command(slot, STG_OFF, 0);
    }
    if (c->done) {
        if (c->jstate == 5) { c->jstate = 6; c->soc = 0; }
        c->i_set = 0; c->i_ma = 0; c->p_mw = 0;
        return;
    }
    c->time_ms += DT;
    c->p_mw = (int32_t)((int32_t)c->v_rest * c->i_ma / 1000);
    meter_integrate(c);
    c->soc = chem_soc(c->type_use, c->v_rest, 1);
    if (c->soc == 0) c->soc = CFG_SOC_MIN;
    else if (c->soc == 100) c->soc = CFG_SOC_MAX;
}

/* ---- multi-phase tasks -------------------------------------------------- */
static int rest_wait(job_t *c, unsigned slot)       /* returns 1 while resting */
{
    if (!c->t_rest) return 0;
    stage_command(slot, STG_OFF, 0);
    c->time_ms += DT;
    c->t_rest = c->t_rest > DT ? c->t_rest - DT : 0;
    return 1;
}

static void step_analysis(job_t *c, unsigned slot)   /* task 3: charge, discharge, charge */
{
    if (c->jstate == 12) { stage_command(slot, STG_OFF, 0); return; }
    switch (c->phase) {
    case 0:
        charge_step(c, slot);
        if (c->done) { c->t_rest = CFG_REST_MS; c->phase = 1; }
        break;
    case 1:
        if (c->t_rest) { if (rest_wait(c, slot) && !c->t_rest) begin_discharge(c, slot, c->type_use); }
        else { discharge_step(c, slot); if (c->done) { c->t_rest = CFG_REST_MS; c->phase = 2; } }
        break;
    default:
        if (c->t_rest) { if (rest_wait(c, slot) && !c->t_rest) begin_charge(c, slot, c->type_use); }
        else { charge_step(c, slot); if (c->done) c->jstate = 12; }
        break;
    }
}

static void step_discharge_charge(job_t *c, unsigned slot)   /* task 4 */
{
    if (c->jstate == 16) { stage_command(slot, STG_OFF, 0); return; }
    if (c->phase == 0) {
        discharge_step(c, slot);
        if (c->done || c->taper) { c->t_rest = CFG_REST_MS; c->phase = 1; stage_command(slot, STG_OFF, 0); }
    } else if (c->t_rest) {
        if (rest_wait(c, slot) && !c->t_rest) begin_charge(c, slot, c->type_use);
    } else {
        charge_step(c, slot);
        if (c->done) c->jstate = 16;
    }
}

static void step_cycle(job_t *c, unsigned slot)              /* task 2: D C D C D C */
{
    if (c->jstate == 14) { stage_command(slot, STG_OFF, 0); return; }
    if ((c->phase & 1u) == 0) {
        if (!c->t_rest) {
            discharge_step(c, slot);
            if (c->done || c->taper) { c->t_rest = CFG_REST_MS; stage_command(slot, STG_OFF, 0); c->phase++; }
        } else if (rest_wait(c, slot) && !c->t_rest) {
            begin_discharge(c, slot, c->type_use);
        }
    } else {
        if (!c->t_rest) {
            charge_step(c, slot);
            if (c->phase < CFG_CYCLE_PHASES - 1u) {
                if (c->done || c->cv) { c->t_rest = CFG_REST_MS; stage_command(slot, STG_OFF, 0); c->phase++; }
            } else if (c->done) {
                stage_command(slot, STG_OFF, 0);
                c->jstate = 14;
            }
        } else if (rest_wait(c, slot) && !c->t_rest) {
            begin_charge(c, slot, c->type_use);
        }
    }
}

/* [own] Cycle job (task 6, D6 only): p_cycles times discharge, rest
 * p_rest_dis, charge, rest p_rest_chg; no rest after the last charge. Every
 * phase runs to its normal end (the stock activation cut its phases short at
 * the taper or CV). A fault ends the job in state 4 with its finish code. */
enum { CYC_DIS = 0, CYC_REST_DIS = 1, CYC_CHG = 2, CYC_REST_CHG = 3 };

static int fault_code(uint8_t f) { return f == 3 || f == 4 || f == 8 || f == CFG_FINISH_HIGH_V; }

static void step_cycles(job_t *c, unsigned slot)
{
    if (c->jstate == JOB_ST_CYC_DONE || c->jstate == 4) { stage_command(slot, STG_OFF, 0); return; }
    switch (c->phase) {
    case CYC_DIS:
        discharge_step(c, slot);
        if (c->done) {
            int32_t m = c->mah < 0 ? -c->mah : c->mah;
            c->cyc_dis_mah = (uint16_t)(m > 0xFFFF ? 0xFFFF : m);
            c->t_rest = (uint32_t)c->p_rest_dis * 1000u;
            c->phase = CYC_REST_DIS;
            c->jstate = JOB_ST_CYC_REST;
            stage_command(slot, STG_OFF, 0);
        }
        break;
    case CYC_CHG:
        charge_step(c, slot);
        if (!c->done) break;
        stage_command(slot, STG_OFF, 0);
        if (fault_code(c->finish)) c->jstate = 4;
        else if (c->cyc_n >= c->p_cycles) c->jstate = JOB_ST_CYC_DONE;
        else {
            c->t_rest = (uint32_t)c->p_rest_chg * 1000u;
            c->phase = CYC_REST_CHG;
            c->jstate = JOB_ST_CYC_REST;
        }
        break;
    default:                                    /* a rest; a rest of 0 s ends at once */
        if (rest_wait(c, slot) && c->t_rest) break;
        if (c->phase == CYC_REST_DIS) {
            begin_charge(c, slot, c->type_use);
            c->phase = CYC_CHG;
            c->jstate = JOB_ST_CYC_CHG;
        } else {
            c->cyc_n++;
            begin_discharge(c, slot, c->type_use);
            c->phase = CYC_DIS;
            c->jstate = JOB_ST_CYC_DIS;
        }
        break;
    }
}

/* [own] Target job (task 7, D6 only): bring the cell to the voltage p_vchg and keep it
 * there (CFG_TGT_* in config.h). It runs a charge or a discharge with a current
 * proportional to the distance from the target, up to p_ichg / p_idis, and stops
 * within CFG_TGT_BAND_MV or once past the target. Between runs the stage holds
 * the cell with its own trickle of a few mA, so the voltage read there is close
 * to the open-circuit voltage. The job never ends by itself; a net charge above
 * the type's capacity limit ends it as a fault (finish 4). */
static void begin_target(job_t *c, unsigned slot)
{
    const chem_t *ch = chem_get(c->type_sel);
    c->type_use = c->type_sel;
    c->v_tgt = c->p_vchg;
    c->v_pre = ch->pre_mv;
    c->i_req = 0;
    c->dis = 0;
    c->done = 0; c->finish = 0; c->taper = 0; c->cv = 0;
    c->lim_temp = c->lim_cv = CFG_I_CHG_MAX_MA;
    c->ceil_n = 0;
    c->pwr_target = CFG_DIS_PWR_MW;
    c->pout_est = 0;
    c->tg_hold = 1;
    c->tg_hot = 0;
    c->t_tg = CFG_TGT_SETTLE_MS;            /* the first decision at once, on the hold's reading */
    c->i_set = 0;
    c->cmd_ma = 0;
    apply_limits(c, slot, c->type_sel);
    stage_command(slot, STG_OFF, 0);
}

/* The voltage the target job goes by: the rest voltage of the pauses while it
 * runs; in the hold the reading under the trickle, minus I x R_int (the raw
 * R_int, slot contacts included, capped). */
static uint32_t target_v(const job_t *c)
{
    uint32_t v = c->v_rest;
    if (c->tg_hold && c->hold_ma > 0 && c->rint) {
        uint32_t r = c->rint < CFG_VCORR_R_MAX_MOHM ? c->rint : CFG_VCORR_R_MAX_MOHM;
        uint32_t d = (uint32_t)c->hold_ma * r / 1000u;
        v = v > d ? v - d : 0u;
    }
    return v;
}

static void target_hold(job_t *c, unsigned slot)
{
    c->tg_hold = 1;
    c->t_tg = 0;
    c->i_set = 0;
    c->cmd_ma = 0;
    c->pout_est = 0;
    stage_command(slot, STG_OFF, 0);
}

static void step_target(job_t *c, unsigned slot)
{
    const chem_t *ch = chem_get(c->type_use);
    uint32_t v = target_v(c), a, i;
    int32_t err = (int32_t)v - (int32_t)c->v_tgt;
    int fresh = c->rest_new;                    /* a new rest voltage this tick */
    int t = c->temp_slot, tb = c->temp_board;

    if (c->done) { stage_command(slot, STG_OFF, 0); return; }
    a = (uint32_t)(err < 0 ? -err : err);
    c->time_ms += DT;
    c->soc = chem_soc(c->type_use, (uint16_t)v, 0);

    /* charged far more than the cell holds, and still below the target: a fault */
    if (cap_exceeded(c, ch->fam == CHEM_FAM_NI ? CFG_CAP_FACTOR_NI_PCT : CFG_CAP_FACTOR_LI_PCT)) {
        c->flags |= FLAG_CAP;
        finish(c, slot, 4);
        return;
    }
    if (t >= CFG_T_HOT_C || tb >= CFG_DT_HOT_C) c->tg_hot = 1;
    else if (t < CFG_T_WARM_C && tb < CFG_DT_WARM_C) c->tg_hot = 0;

    if (c->tg_hold) {
        /* "at target" once within CFG_TGT_RESUME_MV; it stays so until a run starts */
        if (c->t_tg < CFG_TGT_SETTLE_MS) c->t_tg += DT;
        if (a <= CFG_TGT_RESUME_MV) c->jstate = JOB_ST_TGT_HOLD;
        c->i_ma = c->hold_ma;                   /* reported and metered: the trickle */
        if (c->tg_hot || c->t_tg < CFG_TGT_SETTLE_MS || a <= CFG_TGT_RESUME_MV) {
            stage_command(slot, STG_OFF, 0);
            goto meter;
        }
        c->tg_hold = 0;                         /* run towards the target */
        c->dis = err > 0;
        if (a > CFG_TGT_AWAY_MV) c->jstate = JOB_ST_TGT;
        c->ceil_n = 0;
        c->lim_cv = CFG_I_CHG_MAX_MA;
        fresh = 1;
    } else if (c->tg_hot || (fresh && (a <= CFG_TGT_BAND_MV || (err > 0) != (c->dis != 0)))) {
        target_hold(c, slot);                   /* there, past it, or too hot */
        if (a <= CFG_TGT_RESUME_MV) c->jstate = JOB_ST_TGT_HOLD;
        goto meter;
    }

    if (fresh) {
        /* [own] proportional to the distance beyond the knee: full current far away, the
         * smallest current close in, so a run ends with little polarisation to relax */
        i = a > CFG_TGT_KNEE_MV ? (a - CFG_TGT_KNEE_MV) * (ch->fam == CHEM_FAM_NI ? CFG_TGT_MA_PER_MV_NI
                                                                                  : CFG_TGT_MA_PER_MV) : 0u;
        if (i > 0xFFFFu) i = 0xFFFFu;
        c->i_req = (uint16_t)i;
    }
    i = c->i_req;
    if (c->dis) {
        uint32_t ipow = c->v_rest ? c->pwr_target * 1000u / c->v_rest : 0u;
        if (i > c->p_idis) i = c->p_idis;
        if (i > CFG_I_DIS_MAX_MA) i = CFG_I_DIS_MAX_MA;
        if (ipow && i > ipow) i = ipow;
        if (i < CFG_TGT_I_MIN_MA) i = CFG_TGT_I_MIN_MA;
        c->pout_est = 0;
        c->lim_pwr = (uint16_t)i;
        c->cmd_ma = (uint16_t)i;
        c->i_set = -(int32_t)i;
        stage_command(slot, STG_DISCHARGE, (uint16_t)i);
    } else {
        if (i > c->p_ichg) i = c->p_ichg;
        if (v < c->v_pre && i > CFG_I_MIN_MA) i = CFG_I_MIN_MA;     /* deeply discharged: pre-charge */
        c->i_req = (uint16_t)i;
        ceiling_guard(c);
        i = limit_by_power(c, slot);
        if (i < CFG_TGT_I_MIN_MA) i = CFG_TGT_I_MIN_MA;
        c->cmd_ma = (uint16_t)i;
        c->i_set = (int32_t)i;
        stage_command(slot, STG_CHARGE, (uint16_t)i);
    }
meter:
    c->p_mw = (int32_t)(c->i_ma * (int32_t)(c->i_ma > 0 ? c->v_load : c->v_rest) / 1000);
    meter_integrate(c);
}

/* ---- start / stop ------------------------------------------------------- */
static void job_stop(job_t *c, unsigned slot)
{
    stage_command(slot, STG_OFF, 0);
    c->run = RUN_STOP;
    c->auto_ms = 0;
}

static void job_start(job_t *c, unsigned slot)
{
    c->flags = 0;
    if (!c->present) c->flags |= FLAG_NOBAT;
    if (c->flags) { job_stop(c, slot); return; }
    c->run = RUN_ON;
    c->phase = 0;
    c->time_ms = 0;
    meter_reset(c);
    c->type_use = c->type_sel;
    c->soc = chem_soc(c->type_sel, c->v_rest, 0);
    c->done = 0;
    c->finish = 0;
    switch (c->task) {
    case 0: begin_charge(c, slot, c->type_sel); c->jstate = 3; break;
    case 1: begin_discharge(c, slot, c->type_sel); c->jstate = 5; break;
    case 2: begin_discharge(c, slot, c->type_sel); c->jstate = 13; break;
    case 3: begin_charge(c, slot, c->type_sel); c->jstate = 11; break;
    case 4: begin_discharge(c, slot, c->type_sel); c->jstate = 15; break;
    case JOB_TASK_CYCLE:
        c->cyc_n = 1;
        c->cyc_dis_mah = 0;
        c->phase = CYC_DIS;
        begin_discharge(c, slot, c->type_sel);
        c->jstate = JOB_ST_CYC_DIS;
        break;
    case JOB_TASK_TARGET:
        begin_target(c, slot);
        c->jstate = JOB_ST_TGT;
        break;
    default: job_stop(c, slot); break;
    }
}

static void abort_job(job_t *c, unsigned slot)
{
    job_stop(c, slot);
    c->jstate = 0;
    c->done = 0;
}

/* Reported R_int [own]. The raw value of a rest pause includes the slot contacts and wiring, about
 * 0.22 ohm on every slot measured (CFG_RINT_BOARD_MOHM), and one value scatters by about +-20 mOhm
 * with single outliers far above. The report is the median of the last 3 raw values, filtered
 * (1/CFG_RINT_AVG_DIV per pause), minus the board part. The voltage guards keep the raw value: they
 * need the whole drop between the sense and the cell. */
static void rint_reset(job_t *c)
{
    c->rint = 0; c->rint_cell = 0; c->rint_n = 0; c->rint_f = 0;
}

static void rint_update(job_t *c, uint16_t raw)
{
    uint16_t a, b, m, r;
    c->rint_hist[2] = c->rint_hist[1];
    c->rint_hist[1] = c->rint_hist[0];
    c->rint_hist[0] = raw;
    if (c->rint_n < 3) c->rint_n++;
    if (c->rint_n < 3) {
        m = raw;
    } else {
        a = c->rint_hist[0]; b = c->rint_hist[1]; m = c->rint_hist[2];
        if (a > b) { r = a; a = b; b = r; }        /* a <= b */
        if (m < a) m = a; else if (m > b) m = b;   /* median of the three */
    }
    if (c->rint_f == 0) c->rint_f = (uint32_t)m * 16u;
    else c->rint_f = c->rint_f + (uint32_t)m * 16u / CFG_RINT_AVG_DIV - c->rint_f / CFG_RINT_AVG_DIV;
    r = (uint16_t)((c->rint_f + 8u) / 16u);
    c->rint_cell = r > CFG_RINT_BOARD_MOHM + 1u ? (uint16_t)(r - CFG_RINT_BOARD_MOHM) : 1u;
}

static void read_stage(job_t *c, unsigned slot)
{
    stage_info_t r;
    stage_read(slot, &r);
    c->present = r.present;
    c->i_ma = r.i_ma;
    c->hold_ma = r.hold_ma;
    c->v_load = r.v_load_mv;
    c->v_rest = r.v_rest_mv;
    c->temp_slot = r.temp_slot_c;
    c->temp_board = r.temp_board_c;
    c->rest_new = r.rest_new;
    c->fault = r.fault;
    if (r.rint_mohm && c->time_ms >= CFG_RINT_FIRST_MS) {
        c->rint = r.rint_mohm;
        if (r.rest_new) rint_update(c, r.rint_mohm);
    }
}

static void process_slot(job_t *c, unsigned slot)
{
    const slot_cfg_t *k = &s_cfg[slot];
    const int own = k->task != JOB_TASK_GLOBAL;
    /* budget 0 or current 0: nothing may be driven [own]. The detect-only
     * build never starts a job. */
#ifdef CFG_DETECT_ONLY
    const int link_ok = 0;
#else
    const int link_ok = s_set.valid && s_set.budget > 0;
#endif
    const int may_start = link_ok && (own ? k->task != JOB_TASK_NONE : s_set.current > 0);
    const int allowed = link_ok && (c->own || s_set.current > 0);

    /* auto start [V Channel_AutoStartCheck 0x3DD4]; a slot job uses its own values */
    if (!c->present || c->jstate > 2 || !may_start) {
        c->auto_ms = 0;
    } else {
        c->auto_ms += DT;
        if (c->auto_ms > CFG_AUTOSTART_MS && c->run == RUN_STOP) {
            c->own = (uint8_t)own;
            if (own) {
                c->task = k->task;
                c->type_sel = k->type;
                c->p_ichg = k->chg_ma;
                c->p_idis = k->dis_ma;
                c->p_vchg = k->chg_mv;
                c->p_vcut = k->cut_mv;
                c->p_dv = k->dv;
                c->p_cap = k->cap_mah;
                c->p_cycles = k->cycles;
                c->p_rest_chg = k->rest_chg_s;
                c->p_rest_dis = k->rest_dis_s;
            } else {
                c->task = s_set.task > 4 ? 0 : s_set.task;
                c->type_sel = s_set.type;
                c->p_ichg = c->p_idis = s_set.current;
                c->p_vchg = c->p_vcut = 0;
                c->p_dv = 0;
                c->p_cap = 0;
                c->p_cycles = 0;
            }
            c->i_req = c->p_ichg;
            c->run = RUN_START;
        }
    }

    if (c->run == RUN_START) job_start(c, slot);
    else if (c->run == RUN_STOP) {
        c->i_ma = 0; c->p_mw = 0; c->i_set = 0;
        if (!c->present) {
            c->jstate = 0; c->flags = 0; rint_reset(c); c->soc = 0; c->mah = 0; c->mwh = 0; c->time_ms = 0;
            c->finish = 0; c->done = 0; c->pout_est = 0;
        }
        return;
    }
    if (c->run != RUN_ON) return;

    if (c->present && !allowed) {
        stage_command(slot, STG_OFF, 0);
        c->i_set = 0; c->i_ma = 0; c->p_mw = 0;
        return;
    }
    if (!c->present) {
        c->jstate = 0;
        job_stop(c, slot);
        c->mah = 0; c->mwh = 0; c->time_ms = 0; c->soc = 0; rint_reset(c); c->flags = 0; c->done = 0;
        return;
    }
    switch (c->task) {
    case 0: charge_step(c, slot); break;
    case 1: discharge_step(c, slot); break;
    case 2: step_cycle(c, slot); break;
    case 3: step_analysis(c, slot); break;
    case 4: step_discharge_charge(c, slot); break;
    case JOB_TASK_CYCLE: step_cycles(c, slot); break;
    case JOB_TASK_TARGET: step_target(c, slot); break;
    default: break;
    }
    if (c->flags) {
        if (c->flags & FLAG_HIGHV) c->jstate = 4;   /* [own] the finish code shows only in state 4, for every task */
        else if (c->task == 2) c->jstate = 14;           /* [own] the stock job stays "running" forever */
        else if (c->task == 3) c->jstate = 12;
        else if (c->task == 4) c->jstate = 16;
        else if (c->task == JOB_TASK_CYCLE || c->task == JOB_TASK_TARGET) {   /* [own] a stopped cycle or
                                                         * target job is a fault: show its code */
            if (!c->finish) c->finish = (c->flags & FLAG_TEMP) ? 3 : CFG_FINISH_HIGH_V;
            c->jstate = 4;
        }
        else if (c->task == 1 && c->jstate == 5) c->jstate = 6;
        job_stop(c, slot);
    }
}

/* ------------------------------------------------------------------------ */
void job_init(void)
{
    unsigned n;
    memset(s_j, 0, sizeof s_j);
    memset(&s_set, 0, sizeof s_set);
    memset(s_cfg, 0, sizeof s_cfg);
    for (n = 0; n < HAL_SLOTS; n++) {
        s_j[n].run = RUN_STOP;
        s_j[n].lim_temp = s_j[n].lim_cv = CFG_I_CHG_MAX_MA;
        s_cfg[n].task = JOB_TASK_GLOBAL;
    }
    s_budget_cap = 0;
}

int job_settings(uint8_t task, uint8_t type, uint16_t budget_mw, uint16_t current_ma)
{
    if (task == 5) return 0;                    /* self-test: not supported */
    if (task > 5 || type > 9) return -1;        /* out of range: settings ignored */
    s_set.task = task;
    s_set.type = type;
    s_set.budget = budget_mw;
    s_set.current = current_ma;
    s_set.valid = 1;
    return 1;
}

int job_slot_config(unsigned slot, const job_slot_cfg_t *k)
{
    slot_cfg_t *d;
    if (slot >= HAL_SLOTS || k->gen == 0) return JOB_CFG_BAD;
    d = &s_cfg[slot];
    if (k->gen == d->gen) return JOB_CFG_OK;            /* repeated frame: already applied */
    if (k->task <= 4 || k->task == JOB_TASK_CYCLE) {
        const uint16_t *l;
        if (k->type >= CHEM_TYPES) return JOB_CFG_RANGE;
        l = s_slot_lim[k->type];
        if (k->type != 0) {                             /* l[1] = 0: no charge target (Ni types) */
            if (k->chg_mv && (k->chg_mv < l[0] || k->chg_mv > l[1])) return JOB_CFG_RANGE;
            if (k->cut_mv && (k->cut_mv < l[2] || k->cut_mv > l[3])) return JOB_CFG_RANGE;
        }
        if (k->dv_mv && (k->dv_mv < CFG_SLOT_DV_MIN_MV || k->dv_mv > CFG_SLOT_DV_MAX_MV)) return JOB_CFG_RANGE;
        if (k->cap_mah && (k->cap_mah < CFG_SLOT_CAP_MIN_MAH || k->cap_mah > CFG_SLOT_CAP_MAX_MAH)) return JOB_CFG_RANGE;
        if (k->chg_ma < CFG_I_MIN_MA || k->chg_ma > CFG_I_CHG_MAX_MA) return JOB_CFG_RANGE;
        if (k->dis_ma < CFG_I_MIN_MA || k->dis_ma > CFG_I_DIS_MAX_MA) return JOB_CFG_RANGE;
        if (k->task == JOB_TASK_CYCLE &&
            (k->cycles < 1 || k->cycles > CFG_SLOT_CYCLES_MAX ||
             k->rest_chg_s > CFG_SLOT_REST_MAX_S || k->rest_dis_s > CFG_SLOT_REST_MAX_S)) return JOB_CFG_RANGE;
    } else if (k->task == JOB_TASK_TARGET) {
        if (k->type == 0 || k->type >= CHEM_TYPES) return JOB_CFG_RANGE;
        if (k->chg_mv < s_tgt_lim[k->type][0] || k->chg_mv > s_tgt_lim[k->type][1]) return JOB_CFG_RANGE;
        if (k->chg_ma < CFG_I_MIN_MA || k->chg_ma > CFG_I_CHG_MAX_MA) return JOB_CFG_RANGE;
        if (k->dis_ma < CFG_I_MIN_MA || k->dis_ma > CFG_I_DIS_MAX_MA) return JOB_CFG_RANGE;
    } else if (k->task != JOB_TASK_GLOBAL && k->task != JOB_TASK_NONE) {
        return JOB_CFG_RANGE;
    }
    d->gen = k->gen;
    d->task = k->task;
    d->type = k->type;
    d->dv = k->dv_mv;
    d->chg_mv = k->type ? k->chg_mv : 0;                /* Auto: the detected type's values */
    d->cut_mv = k->type ? k->cut_mv : 0;
    d->chg_ma = k->chg_ma;
    d->dis_ma = k->dis_ma;
    d->cap_mah = k->cap_mah;
    d->cycles = k->cycles;
    d->rest_chg_s = k->rest_chg_s;
    d->rest_dis_s = k->rest_dis_s;
    if (k->flags & JOB_FLAG_START) d->restart = 1;
    else {
        /* [own] Without the start flag, a running slot job of the same task
         * and type takes the new currents at once, as a D4 current change
         * does for the D4 jobs, and a target job its new target. Everything
         * else stays as the job started. */
        job_t *c = &s_j[slot];
        if (c->own && c->run != RUN_STOP && c->task == k->task && c->type_sel == k->type) {
            c->p_ichg = k->chg_ma;
            c->p_idis = k->dis_ma;
            if (c->task == JOB_TASK_TARGET && c->v_tgt != k->chg_mv) {
                c->p_vchg = c->v_tgt = k->chg_mv;   /* the current follows at the next rest voltage */
                c->t_tg = CFG_TGT_SETTLE_MS;        /* a holding job decides at once */
                c->jstate = JOB_ST_TGT;
            } else {
                c->i_req = c->dis ? c->p_idis : c->p_ichg;
            }
        }
    }
    return JOB_CFG_OK;
}

uint8_t job_slot_gen(unsigned slot) { return slot < HAL_SLOTS ? s_cfg[slot].gen : 0; }

void job_link_lost(void)
{
    unsigned n;
    if (!s_set.valid) return;
    s_set.valid = 0;
    s_set.prev_valid = 0;
    for (n = 0; n < HAL_SLOTS; n++) abort_job(&s_j[n], n);
}

void job_power_reset(void)
{
    unsigned n;
    s_budget_cap = (s_sum_chg_in + CFG_BUDGET_RESERVE_MW) * CFG_BUDGET_I_PCT / 100u;
    s_cap_until = s_ms + CFG_UV_CAP_HOLD_MS;
    for (n = 0; n < HAL_SLOTS; n++) set_power_budget(&s_j[n], 0);
}

void job_tick100(void)
{
    unsigned n;
    uint32_t plan_sum = 0, chg_in = 0, dis_sum = 0, n_plan = 0, n_dis = 0;
    uint32_t in_pw[HAL_SLOTS], plan[HAL_SLOTS];
    uint32_t budget;

    s_ms += DT;

    if (stage_uv_event_pending()) job_power_reset();
    if (s_budget_cap && (int32_t)(s_ms - s_cap_until) >= 0) s_budget_cap = 0;

    /* settings changes [V ChannelGroup_Process100ms 0x76BC] */
    if (s_set.valid) {
        if (s_set.prev_valid) {
            /* slots with their own job (D6) keep it */
            if (s_set.task != s_set.prev_task || s_set.type != s_set.prev_type) {
                for (n = 0; n < HAL_SLOTS; n++)
                    if (s_cfg[n].task == JOB_TASK_GLOBAL) abort_job(&s_j[n], n);
            } else if (s_set.current != s_set.prev_current) {
                for (n = 0; n < HAL_SLOTS; n++)
                    if (!s_j[n].own) s_j[n].i_req = s_j[n].p_ichg = s_j[n].p_idis = s_set.current;
            }
        }
        s_set.prev_valid = 1;
        s_set.prev_task = s_set.task;
        s_set.prev_type = s_set.type;
        s_set.prev_current = s_set.current;
    }

    for (n = 0; n < HAL_SLOTS; n++)                 /* D6 with the start flag */
        if (s_cfg[n].restart) { s_cfg[n].restart = 0; abort_job(&s_j[n], n); }

    for (n = 0; n < HAL_SLOTS; n++) read_stage(&s_j[n], n);

    for (n = 0; n < HAL_SLOTS; n++) {
        job_t *c = &s_j[n];
        uint32_t eff;
        process_slot(c, n);
        eff = efficiency(c);
        if (c->p_mw > 0) in_pw[n] = (uint32_t)c->p_mw * 100u / eff; else in_pw[n] = 0;
        plan[n] = c->pout_est * 100u / eff;
        plan_sum += plan[n];
        if (plan[n]) n_plan++;
        chg_in += in_pw[n];
        if (c->p_mw < 0) { dis_sum += (uint32_t)(-c->p_mw); n_dis++; }
    }
    s_sum_chg_in = chg_in;

    budget = s_set.valid ? s_set.budget : CFG_BUDGET_DEFAULT_MW;
    if (s_budget_cap && s_budget_cap < budget) budget = s_budget_cap;
    {
        uint32_t per = budget > CFG_BUDGET_RESERVE_MW ? budget - CFG_BUDGET_RESERVE_MW : 0u;
        if (plan_sum >= per && n_plan) per /= n_plan;
        for (n = 0; n < HAL_SLOTS; n++) if (plan[n]) set_power_budget(&s_j[n], per);
    }
    if (dis_sum >= CFG_DIS_GROUP_MW && n_dis) {
        for (n = 0; n < HAL_SLOTS; n++) if (s_j[n].p_mw < 0) s_j[n].pwr_target = dis_sum / n_dis;
    }
}

/* ------------------------------------------------------------------------ */
void job_led_update(uint32_t now)
{
    static uint32_t last;
    unsigned n;
    if (now - last < 50u) return;
    last = now;
    for (n = 0; n < HAL_SLOTS; n++) {
        uint8_t st = s_j[n].jstate, bits = CFG_LED_OFF;
        if (st == 4 || st == 6 || st == 12 || st == 14 || st == 16 || st == JOB_ST_CYC_DONE || st == JOB_ST_TGT_HOLD)
            bits = CFG_LED_DONE;
        else if (st >= 3) bits = CFG_LED_RUN;
        hal_led(n, bits);
    }
}

void job_fill_status(unsigned slot, uint8_t *s)
{
    const job_t *c;
    uint32_t t;
    memset(s, 0, 32);
    if (slot >= HAL_SLOTS) return;
    c = &s_j[slot];
    s[0] = (uint8_t)slot;
    s[1] = c->jstate;
    s[2] = c->type_use ? c->type_use : c->auto_det;
    s[3] = c->present ? 1 : 4;
    s[4] = (uint8_t)c->temp_slot;
    s[5] = (uint8_t)c->temp_board;
    s[6] = c->jstate == 4 ? c->finish : c->soc;
    s[7] = (uint8_t)c->v_rest;  s[8] = (uint8_t)(c->v_rest >> 8);
    s[9] = s[11] = (uint8_t)c->i_ma;  s[10] = s[12] = (uint8_t)((uint32_t)c->i_ma >> 8);
    s[13] = (uint8_t)c->rint_cell;  s[14] = (uint8_t)(c->rint_cell >> 8);
    s[15] = (uint8_t)c->p_mw;  s[16] = (uint8_t)((uint32_t)c->p_mw >> 8);
    s[17] = (uint8_t)c->budget_out;  s[18] = (uint8_t)(c->budget_out >> 8);
    s[19] = (uint8_t)c->pout_est;  s[20] = (uint8_t)(c->pout_est >> 8);
    s[21] = (uint8_t)c->mwh;  s[22] = (uint8_t)((uint32_t)c->mwh >> 8);
    s[23] = (uint8_t)c->mah;  s[24] = (uint8_t)((uint32_t)c->mah >> 8);
    s[25] = (uint8_t)((uint32_t)c->mah >> 16);  s[26] = (uint8_t)((uint32_t)c->mah >> 24);
    t = c->time_ms / 1000u;
    s[27] = (uint8_t)t;  s[28] = (uint8_t)(t >> 8);  s[29] = (uint8_t)(t >> 16);  s[30] = (uint8_t)(t >> 24);
    s[31] = c->fault;                                    /* own: last stage fault, see stage_info_t */
    if (c->task == JOB_TASK_CYCLE && c->jstate >= 3) {      /* own: progress of a cycle job */
        s[34] = c->cyc_n;
        s[35] = c->p_cycles;
        s[36] = (uint8_t)c->cyc_dis_mah;  s[37] = (uint8_t)(c->cyc_dis_mah >> 8);
    } else {
        s[34] = s[35] = s[36] = s[37] = 0;
    }
}

int job_state(unsigned slot) { return slot < HAL_SLOTS ? s_j[slot].jstate : -1; }
int job_finish_code(unsigned slot) { return slot < HAL_SLOTS ? s_j[slot].finish : -1; }
