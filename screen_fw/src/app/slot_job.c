/* slot_job.c - see slot_job.h */
#include <stdio.h>
#include <string.h>
#include "settings.h"
#include "slot_job.h"

/* Per battery type code 0..9: charge target and cut-off ranges (power_fw
 * CFG_SLOT_LIMIT_ROWS), the defaults (the power board's chemistry table)
 * and the cut-off step; the voltage range of the Target job (power_fw
 * CFG_SLOT_TARGET_ROWS) and its default (a storage voltage). Type 0 (Auto)
 * takes no voltages. */
typedef struct {
    uint16_t chg_min, chg_max, chg_def;
    uint16_t cut_min, cut_max, cut_def, cut_step;
    uint16_t tgt_min, tgt_max, tgt_def;
} lim_t;

static const lim_t LIM[10] = {
    {    0,    0,    0,    0,    0,    0,  0,    0,    0,    0 },   /* 0 Auto    */
    { 3800, 4350, 4350, 2800, 3600, 3300, 50, 3300, 4350, 3850 },   /* 1 LiHv    */
    { 3600, 4200, 4200, 2500, 3500, 3100, 50, 3100, 4200, 3800 },   /* 2 Li-Ion  */
    { 3200, 3650, 3650, 2000, 3000, 2900, 50, 2900, 3650, 3300 },   /* 3 LiFePO4 */
    { 3600, 4200, 4200, 2500, 3500, 2900, 50, 3100, 4200, 3800 },   /* 4 Li      */
    { 1700, 1900, 1900, 1100, 1500, 1300, 10, 1300, 1900, 1650 },   /* 5 NiZn    */
    {    0,    0,    0,  800, 1200,  900, 10, 1000, 1400, 1300 },   /* 6 Ni: no charge target */
    {    0,    0,    0,  800, 1200,  900, 10, 1000, 1400, 1300 },   /* 7 Eneloop */
    {    0,    0,    0,  800, 1200,  900, 10, 1000, 1400, 1300 },   /* 8 NiCd    */
    {    0,    0,    0,  800, 1200,  900, 10, 1000, 1400, 1300 },   /* 9 NiMH    */
};
#define TGT_TYPE_DEFAULT 9u      /* Target with Auto chosen: NiMH */
#define CHG_STEP 10u

static const uint8_t TASK_LIST[] = { PB_TASK_CHARGE, PB_TASK_DISCHARGE, PB_TASK_CYCLE, PB_TASK_TARGET, PB_JOB_NONE };
#define N_TASK_LIST ((int)(sizeof TASK_LIST / sizeof TASK_LIST[0]))

static const lim_t *lim(uint8_t type) { return &LIM[type < 10 ? type : 0]; }
static int is_task(uint8_t t)
{
    return t == PB_TASK_CHARGE || t == PB_TASK_DISCHARGE || t == PB_TASK_CYCLE || t == PB_TASK_TARGET;
}
static int has_chg(uint8_t t) { return t == PB_TASK_CHARGE || t == PB_TASK_CYCLE; }
static int has_dis(uint8_t t) { return t == PB_TASK_DISCHARGE || t == PB_TASK_CYCLE; }
static int is_ni(uint8_t type) { return type >= 6 && type <= 9; }
static int wrap(int v, int d, int n) { return ((v + d) % n + n) % n; }

/* Is the task on offer in the Job row of this list? */
static int task_offered(uint8_t task, sj_list_t list, unsigned ok)
{
    if (task == PB_JOB_NONE) return list == SJ_LIST_SLOT;
    if (task == PB_TASK_CYCLE) return (ok & SJ_OK_CYCLE) != 0;
    if (task == PB_TASK_TARGET) return (ok & SJ_OK_TARGET) != 0;
    return 1;
}

/* Rest steps: 5 s up to 1 min, 30 s up to 10 min, 60 s above */
static uint16_t rest_step(uint16_t v, int dir)
{
    unsigned at = dir > 0 ? v : (v ? v - 1u : 0u), st = at < 60u ? 5u : at < 600u ? 30u : 60u;
    int n = (int)v + dir * (int)st;
    if (n < 0) n = 0;
    if (n > (int)SJ_REST_MAX_S) n = (int)SJ_REST_MAX_S;
    return (uint16_t)n;
}

static uint16_t clamp(int v, unsigned lo, unsigned hi)
{
    if (v < (int)lo) return (uint16_t)lo;
    if (v > (int)hi) return (uint16_t)hi;
    return (uint16_t)v;
}

static void type_defaults(pb_job_t *j)
{
    j->chg_mv = lim(j->type)->chg_def;
    j->cut_mv = lim(j->type)->cut_def;
    j->tgt_mv = lim(j->type)->tgt_def;
}

void sj_default(pb_job_t *j)
{
    memset(j, 0, sizeof *j);
    j->task = PB_TASK_CHARGE;
    j->type = 9;                             /* NiMH */
    type_defaults(j);                        /* no charge target, cut-off 0.900 V, Target 1.300 V */
    j->dv_mv = SJ_DV_DEFAULT;
    j->chg_ma = 1000;
    j->dis_ma = 1000;
    j->cycles = SJ_CYCLES_DEFAULT;
    j->rest_chg_s = SJ_REST_DEFAULT_S;
    j->rest_dis_s = SJ_REST_DEFAULT_S;
}

int sj_valid(const pb_job_t *j)
{
    const lim_t *l;
    int known = 0;
    for (int i = 0; i < N_BATT_TYPES; i++) if (BATT_TYPES[i].value == j->type) known = 1;
    if (!is_task(j->task) || !known) return 0;
    l = lim(j->type);
    if (l->chg_max ? (j->chg_mv < l->chg_min || j->chg_mv > l->chg_max) : j->chg_mv != 0) return 0;
    if (l->cut_max ? (j->cut_mv < l->cut_min || j->cut_mv > l->cut_max) : j->cut_mv != 0) return 0;
    if (l->tgt_max ? (j->tgt_mv < l->tgt_min || j->tgt_mv > l->tgt_max) : j->tgt_mv != 0) return 0;
    if (j->task == PB_TASK_TARGET && j->type == 0) return 0;
    if (j->dv_mv < SJ_DV_MIN || j->dv_mv > SJ_DV_MAX) return 0;
    if (j->cap_mah && (j->cap_mah < SJ_CAP_MIN || j->cap_mah > SJ_CAP_MAX)) return 0;
    if (j->chg_ma < SJ_CHG_MA_MIN || j->chg_ma > SJ_CHG_MA_MAX) return 0;
    if (j->dis_ma < SJ_DIS_MA_MIN || j->dis_ma > SJ_DIS_MA_MAX) return 0;
    if (j->cycles < SJ_CYCLES_MIN || j->cycles > SJ_CYCLES_MAX) return 0;
    if (j->rest_chg_s > SJ_REST_MAX_S || j->rest_dis_s > SJ_REST_MAX_S) return 0;
    return 1;
}

void sj_init(pb_job_t *j, int g)
{
    if (!pb_job_get(g, j)) *j = g_set.job;
    if (!j->chg_mv) j->chg_mv = lim(j->type)->chg_def;
    if (!j->cut_mv) j->cut_mv = lim(j->type)->cut_def;
    if (!j->tgt_mv) j->tgt_mv = lim(j->type)->tgt_def;
    if (!j->dv_mv) j->dv_mv = SJ_DV_DEFAULT;
    if (!j->chg_ma) j->chg_ma = SJ_CHG_MA_MIN;
    if (!j->dis_ma) j->dis_ma = SJ_DIS_MA_MIN;
    if (!j->cycles) {                         /* a job without Cycle values */
        j->cycles = SJ_CYCLES_DEFAULT;
        j->rest_chg_s = SJ_REST_DEFAULT_S;
        j->rest_dis_s = SJ_REST_DEFAULT_S;
    }
}

int sj_rows(const pb_job_t *j, uint8_t rows[SJ_ROW_COUNT])
{
    int n = 0, job = is_task(j->task);
    rows[n++] = SJ_TASK;
    if (job) rows[n++] = SJ_TYPE;
    if (has_chg(j->task) && j->type && !is_ni(j->type)) rows[n++] = SJ_CHG_V;
    if (has_chg(j->task) && (j->type == 0 || is_ni(j->type))) {                    /* Auto may find Ni */
        rows[n++] = SJ_DV;
        rows[n++] = SJ_CAP;
    }
    if (has_dis(j->task) && j->type) rows[n++] = SJ_CUT_V;
    if (has_chg(j->task)) rows[n++] = SJ_CHG_I;
    if (has_dis(j->task)) rows[n++] = SJ_DIS_I;
    if (j->task == PB_TASK_CYCLE) {
        rows[n++] = SJ_CYCLES;
        rows[n++] = SJ_REST_CHG;
        rows[n++] = SJ_REST_DIS;
    }
    if (j->task == PB_TASK_TARGET) {          /* the voltage, then the most it may charge or discharge with */
        rows[n++] = SJ_TGT_V;
        rows[n++] = SJ_CHG_I;
        rows[n++] = SJ_DIS_I;
    }
    rows[n++] = SJ_START;
    rows[n++] = SJ_BACK;
    return n;
}

int sj_menu_rows(const pb_job_t *j, int d4_only, uint8_t rows[SJ_ROW_COUNT])
{
    uint8_t all[SJ_ROW_COUNT];
    int n = 0, total = sj_rows(j, all);
    for (int i = 0; i < total; i++) {
        uint8_t r = all[i];
        if (r == SJ_START || r == SJ_BACK) continue;
        if (d4_only && (r == SJ_CHG_V || r == SJ_DV || r == SJ_CAP || r == SJ_CUT_V ||
                        r == SJ_CYCLES || r == SJ_REST_CHG || r == SJ_REST_DIS || r == SJ_TGT_V)) continue;
        rows[n++] = r;
    }
    return n;
}

void sj_step(pb_job_t *j, int row, int dir, sj_list_t list, unsigned ok)
{
    const lim_t *l = lim(j->type);
    switch (row) {
    case SJ_TASK: {
        int i = 0;
        while (i < N_TASK_LIST && TASK_LIST[i] != j->task) i++;
        if (i >= N_TASK_LIST) i = 0;
        for (int n = 0; n < N_TASK_LIST; n++) {          /* the next task that is on offer */
            i = wrap(i, -dir, N_TASK_LIST);
            if (task_offered(TASK_LIST[i], list, ok)) break;
        }
        j->task = TASK_LIST[i];
        if (j->task == PB_TASK_TARGET && j->type == 0) {     /* Target needs a known chemistry */
            j->type = TGT_TYPE_DEFAULT;
            type_defaults(j);
        }
        break;
    }
    case SJ_TYPE: {
        int i = 0;
        while (i < N_BATT_TYPES && BATT_TYPES[i].value != j->type) i++;
        if (i >= N_BATT_TYPES) i = 0;
        do i = wrap(i, -dir, N_BATT_TYPES);                  /* Target: Auto is skipped */
        while (j->task == PB_TASK_TARGET && BATT_TYPES[i].value == 0);
        j->type = (uint8_t)BATT_TYPES[i].value;
        type_defaults(j);
        break;
    }
    case SJ_TGT_V: j->tgt_mv = clamp(j->tgt_mv + dir * (int)CHG_STEP, l->tgt_min, l->tgt_max); break;
    case SJ_CHG_V: j->chg_mv = clamp(j->chg_mv + dir * (int)CHG_STEP, l->chg_min, l->chg_max); break;
    case SJ_CUT_V: j->cut_mv = clamp(j->cut_mv + dir * (int)l->cut_step, l->cut_min, l->cut_max); break;
    case SJ_DV:    j->dv_mv = (uint8_t)clamp(j->dv_mv + dir, SJ_DV_MIN, SJ_DV_MAX); break;
    case SJ_CAP:                                         /* Off below the minimum */
        if (j->cap_mah == 0) j->cap_mah = dir > 0 ? (uint16_t)SJ_CAP_MIN : 0;
        else if (dir < 0 && j->cap_mah <= SJ_CAP_MIN) j->cap_mah = 0;
        else j->cap_mah = clamp(j->cap_mah + dir * (int)SJ_CAP_STEP, SJ_CAP_MIN, SJ_CAP_MAX);
        break;
    case SJ_CHG_I: j->chg_ma = clamp(j->chg_ma + dir * (int)SJ_MA_STEP, SJ_CHG_MA_MIN, SJ_CHG_MA_MAX); break;
    case SJ_DIS_I: j->dis_ma = clamp(j->dis_ma + dir * (int)SJ_MA_STEP, SJ_DIS_MA_MIN, SJ_DIS_MA_MAX); break;
    case SJ_CYCLES: j->cycles = (uint8_t)clamp(j->cycles + dir, SJ_CYCLES_MIN, SJ_CYCLES_MAX); break;
    case SJ_REST_CHG: j->rest_chg_s = rest_step(j->rest_chg_s, dir); break;
    case SJ_REST_DIS: j->rest_dis_s = rest_step(j->rest_dis_s, dir); break;
    default: break;
    }
}

const char *sj_task_name(uint8_t task)
{
    switch (task) {
    case PB_TASK_CHARGE:            return "Charge";
    case PB_TASK_DISCHARGE:         return "Discharge";
    case PB_TASK_CYCLE:             return "Cycle";
    case PB_TASK_TARGET:            return "Target";
    case PB_JOB_NONE:               return "Stop";
    default:                        return "?";
    }
}

const char *sj_row_name(int row)
{
    static const char *const names[SJ_ROW_COUNT] = {
        "Job", "Battery", "Charge to", "-dV peak", "Capacity", "Cut-off", "Chg current", "Dis current",
        "Cycles", "Chg rest", "Dis rest", "Target", "Start", "Back",
    };
    return row >= 0 && row < SJ_ROW_COUNT ? names[row] : "";
}

int sj_row_editable(int row) { return row >= SJ_TASK && row <= SJ_TGT_V; }

void sj_row_value(const pb_job_t *j, int row, char *b, size_t n)
{
    switch (row) {
    case SJ_TASK:  snprintf(b, n, "%s", sj_task_name(j->task)); break;
    case SJ_TYPE:  snprintf(b, n, "%s", batt_type_name(j->type)); break;
    case SJ_CHG_V: snprintf(b, n, "%u.%03uV", j->chg_mv / 1000u, j->chg_mv % 1000u); break;
    case SJ_CUT_V: snprintf(b, n, "%u.%03uV", j->cut_mv / 1000u, j->cut_mv % 1000u); break;
    case SJ_TGT_V: snprintf(b, n, "%u.%03uV", j->tgt_mv / 1000u, j->tgt_mv % 1000u); break;
    case SJ_DV:    snprintf(b, n, "%umV", j->dv_mv); break;
    case SJ_CAP:   if (j->cap_mah) snprintf(b, n, "%umAh", j->cap_mah); else snprintf(b, n, "Off"); break;
    case SJ_CHG_I: snprintf(b, n, "%u.%02uA", j->chg_ma / 1000u, j->chg_ma % 1000u / 10u); break;
    case SJ_DIS_I: snprintf(b, n, "%u.%02uA", j->dis_ma / 1000u, j->dis_ma % 1000u / 10u); break;
    case SJ_CYCLES: snprintf(b, n, "%u", j->cycles); break;
    case SJ_REST_CHG: snprintf(b, n, "%us", j->rest_chg_s); break;
    case SJ_REST_DIS: snprintf(b, n, "%us", j->rest_dis_s); break;
    default:       b[0] = 0; break;
    }
}

void sj_finish(pb_job_t *j)
{
    if (j->type == 0) { j->chg_mv = 0; j->cut_mv = 0; }
    if (is_ni(j->type)) j->chg_mv = 0;                  /* Ni: no charge target */
    if (j->type && !is_ni(j->type)) j->cap_mah = 0;     /* the cut-off is for Ni charges */
}
