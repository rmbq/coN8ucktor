/*
 * slot_job.h - the job of one slot, as the slot job screen edits it: which
 * values a job has, their ranges, steps and defaults per battery type, and
 * how they are shown.
 *
 * A Ni charge (NiMH, NiCd) has no charge target: it ends on -dV, flat
 * voltage or the capacity cut-off (or the power board's 1.65 V stop). Li types and NiZn have a target.
 *
 * The ranges match the power board's (power_fw/src/app/config.h,
 * CFG_SLOT_LIMIT_ROWS, CFG_SLOT_DV_*): a job outside them is refused (D7
 * status 1).
 */
#ifndef SLOT_JOB_H
#define SLOT_JOB_H

#include <stddef.h>
#include <stdint.h>
#include "pb_client.h"

/* Rows of the slot job screen */
typedef enum {
    SJ_TASK, SJ_TYPE, SJ_CHG_V, SJ_DV, SJ_CAP, SJ_CUT_V, SJ_CHG_I, SJ_DIS_I, SJ_START, SJ_BACK, SJ_ROW_COUNT
} sj_row_t;

#define SJ_CHG_MA_MIN  100u
#define SJ_CHG_MA_MAX  1500u
#define SJ_DIS_MA_MIN  100u
#define SJ_DIS_MA_MAX  1000u      /* the power board discharges at 1.0 A at most */
#define SJ_MA_STEP     50u
#define SJ_DV_MIN      3u
#define SJ_DV_MAX      20u
#define SJ_DV_DEFAULT  10u        /* the power board's normal -dV rule */
#define SJ_CAP_MIN     100u       /* capacity cut-off of a Ni charge, mAh; */
#define SJ_CAP_MAX     5000u      /* 0 = off (the power board's capacity limit) */
#define SJ_CAP_STEP    100u
#define SJ_ROWS_MAX    9          /* most rows one job shows */

/* The job the screen starts from for slot g: its own job if it has one,
 * else one made from the settings menu (task, type, current). Voltages that
 * are not set get the type's defaults, so every value can be shown. */
void sj_init(pb_job_t *j, int g);

/* Visible rows of a job, in order; returns their number. */
int  sj_rows(const pb_job_t *j, uint8_t rows[SJ_ROW_COUNT]);

/* Change the value of a row by one step. dir +1 = UP. Numbers go up with
 * UP; the task and type lists go to the previous entry with UP, as in the
 * settings menu. A new type sets that type's voltages. */
void sj_step(pb_job_t *j, int row, int dir);

const char *sj_row_name(int row);
void        sj_row_value(const pb_job_t *j, int row, char *b, size_t n);
int         sj_row_editable(int row);
const char *sj_task_name(uint8_t task);

/* The job as sent: Auto has no voltages of its own. */
void sj_finish(pb_job_t *j);

#endif
