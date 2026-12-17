/* slot_job.c - see slot_job.h */
#include <stdio.h>
#include <string.h>
#include "settings.h"
#include "slot_job.h"

/* Per battery type code 0..9: charge target and cut-off ranges (power_fw
 * CFG_SLOT_LIMIT_ROWS), the defaults (the power board's chemistry table)
 * and the cut-off step. Type 0 (Auto) takes no voltages. */
typedef struct {
    uint16_t chg_min, chg_max, chg_def;
    uint16_t cut_min, cut_max, cut_def, cut_step;
} lim_t;

static const lim_t LIM[10] = {
    {    0,    0,    0,    0,    0,    0,  0 },   /* 0 Auto    */
    { 3800, 4350, 4350, 2800, 3600, 3300, 50 },   /* 1 LiHv    */
    { 3600, 4200, 4200, 2500, 3500, 3100, 50 },   /* 2 Li-Ion  */
    { 3200, 3650, 3650, 2000, 3000, 2900, 50 },   /* 3 LiFePO4 */
    { 3600, 4200, 4200, 2500, 3500, 2900, 50 },   /* 4 Li      */
    { 1700, 1900, 1900, 1100, 1500, 1300, 10 },   /* 5 NiZn    */
    {    0,    0,    0,  800, 1200,  900, 10 },   /* 6 Ni: no charge target */
    {    0,    0,    0,  800, 1200,  900, 10 },   /* 7 Eneloop */
    {    0,    0,    0,  800, 1200,  900, 10 },   /* 8 NiCd    */
    {    0,    0,    0,  800, 1200,  900, 10 },   /* 9 NiMH    */
};
#define CHG_STEP 10u

static const uint8_t TASK_LIST[] = {
    PB_TASK_CHARGE, PB_TASK_DISCHARGE, PB_TASK_ANALYSIS, PB_TASK_ACTIVATION,
    PB_TASK_CHARGE_ACTIVATION, PB_JOB_NONE, PB_JOB_GLOBAL,
};
#define N_TASK_LIST ((int)(sizeof TASK_LIST / sizeof TASK_LIST[0]))

static const lim_t *lim(uint8_t type) { return &LIM[type < 10 ? type : 0]; }
static int has_chg(uint8_t t) { return t == PB_TASK_CHARGE || t == PB_TASK_ACTIVATION ||
                                       t == PB_TASK_ANALYSIS || t == PB_TASK_CHARGE_ACTIVATION; }
static int has_dis(uint8_t t) { return t == PB_TASK_DISCHARGE || t == PB_TASK_ACTIVATION ||
                                       t == PB_TASK_ANALYSIS || t == PB_TASK_CHARGE_ACTIVATION; }
static int is_ni(uint8_t type) { return type >= 6 && type <= 9; }
static int wrap(int v, int d, int n) { return ((v + d) % n + n) % n; }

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
}

void sj_init(pb_job_t *j, int g)
{
    if (!pb_job_get(g, j)) {
        uint16_t ma = settings_current_ma();
        memset(j, 0, sizeof *j);
        j->task = settings_task_code();
        j->type = settings_type_code();
        j->chg_ma = clamp(ma, SJ_CHG_MA_MIN, SJ_CHG_MA_MAX);
        j->dis_ma = clamp(ma, SJ_DIS_MA_MIN, SJ_DIS_MA_MAX);
    }
    if (!j->chg_mv) j->chg_mv = lim(j->type)->chg_def;
    if (!j->cut_mv) j->cut_mv = lim(j->type)->cut_def;
    if (!j->dv_mv) j->dv_mv = SJ_DV_DEFAULT;
    if (!j->chg_ma) j->chg_ma = SJ_CHG_MA_MIN;
    if (!j->dis_ma) j->dis_ma = SJ_DIS_MA_MIN;
}

int sj_rows(const pb_job_t *j, uint8_t rows[SJ_ROW_COUNT])
{
    int n = 0, job = j->task <= PB_TASK_CHARGE_ACTIVATION;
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
    rows[n++] = SJ_START;
    rows[n++] = SJ_BACK;
    return n;
}

void sj_step(pb_job_t *j, int row, int dir)
{
    const lim_t *l = lim(j->type);
    switch (row) {
    case SJ_TASK: {
        int i = 0;
        while (i < N_TASK_LIST && TASK_LIST[i] != j->task) i++;
        j->task = TASK_LIST[wrap(i < N_TASK_LIST ? i : 0, -dir, N_TASK_LIST)];
        break;
    }
    case SJ_TYPE: {
        int i = 0;
        while (i < N_BATT_TYPES && BATT_TYPES[i].value != j->type) i++;
        j->type = (uint8_t)BATT_TYPES[wrap(i < N_BATT_TYPES ? i : 0, -dir, N_BATT_TYPES)].value;
        type_defaults(j);
        break;
    }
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
    default: break;
    }
}

const char *sj_task_name(uint8_t task)
{
    switch (task) {
    case PB_TASK_CHARGE:            return "Charge";
    case PB_TASK_DISCHARGE:         return "Discharge";
    case PB_TASK_ANALYSIS:          return "Analysis";
    case PB_TASK_ACTIVATION:        return "Activation";
    case PB_TASK_CHARGE_ACTIVATION: return "Cap. Plus";
    case PB_JOB_NONE:               return "Stop";
    case PB_JOB_GLOBAL:             return "Menu default";
    default:                        return "?";
    }
}

const char *sj_row_name(int row)
{
    static const char *const names[SJ_ROW_COUNT] = {
        "Job", "Battery", "Charge to", "-dV peak", "Capacity", "Cut-off", "Chg current", "Dis current", "Start", "Back",
    };
    return row >= 0 && row < SJ_ROW_COUNT ? names[row] : "";
}

int sj_row_editable(int row) { return row >= SJ_TASK && row <= SJ_DIS_I; }

void sj_row_value(const pb_job_t *j, int row, char *b, size_t n)
{
    switch (row) {
    case SJ_TASK:  snprintf(b, n, "%s", sj_task_name(j->task)); break;
    case SJ_TYPE:  snprintf(b, n, "%s", batt_type_name(j->type)); break;
    case SJ_CHG_V: snprintf(b, n, "%u.%03uV", j->chg_mv / 1000u, j->chg_mv % 1000u); break;
    case SJ_CUT_V: snprintf(b, n, "%u.%03uV", j->cut_mv / 1000u, j->cut_mv % 1000u); break;
    case SJ_DV:    snprintf(b, n, "%umV", j->dv_mv); break;
    case SJ_CAP:   if (j->cap_mah) snprintf(b, n, "%umAh", j->cap_mah); else snprintf(b, n, "Off"); break;
    case SJ_CHG_I: snprintf(b, n, "%u.%02uA", j->chg_ma / 1000u, j->chg_ma % 1000u / 10u); break;
    case SJ_DIS_I: snprintf(b, n, "%u.%02uA", j->dis_ma / 1000u, j->dis_ma % 1000u / 10u); break;
    default:       b[0] = 0; break;
    }
}

void sj_finish(pb_job_t *j)
{
    if (j->type == 0) { j->chg_mv = 0; j->cut_mv = 0; }
    if (is_ni(j->type)) j->chg_mv = 0;                  /* Ni: no charge target */
    if (j->type && !is_ni(j->type)) j->cap_mah = 0;     /* the cut-off is for Ni charges */
}
