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

/* Which tasks the Job row offers, and with it how a new type is handled.
 *   SJ_LIST_SLOT    the slot job editor (link off): Charge, Discharge, Analysis,
 *                   Activation, Cap. Plus, Stop
 *   SJ_LIST_LINKED  the settings menu (link on): the same without Stop, and
 *                   Cap. Plus only for NiMH and NiCd; a type that is neither
 *                   turns Cap. Plus back into Charge
 * "Menu default" is never offered: with link on there are no per-slot jobs,
 * with link off there is no menu job to follow. */
typedef enum { SJ_LIST_SLOT, SJ_LIST_LINKED } sj_list_t;

/* The job the screen starts from for slot g: its own job if it has one,
 * else the linked job of the settings. Voltages that are not set get the
 * type's defaults, so every value can be shown. */
void sj_init(pb_job_t *j, int g);

/* The job of a factory-fresh charger: Charge, Auto, 1.0 A charge and
 * discharge, -dV 10 mV, capacity cut-off off. */
void sj_default(pb_job_t *j);

/* 1 if every value of the job is in the range sj_step can produce (a job as
 * stored in the settings: task 0..4, a known type, voltages of that type). */
int  sj_valid(const pb_job_t *j);

/* Rows the settings menu shows for a linked job: sj_rows() without Start and
 * Back. d4_only: no power board takes per-slot jobs, so the rows D4 cannot
 * carry (Charge to, -dV peak, Capacity, Cut-off) are left out. */
int  sj_menu_rows(const pb_job_t *j, int d4_only, uint8_t rows[SJ_ROW_COUNT]);

/* Visible rows of a job, in order; returns their number. */
int  sj_rows(const pb_job_t *j, uint8_t rows[SJ_ROW_COUNT]);

/* Change the value of a row by one step. dir +1 = UP. Numbers go up with
 * UP; the task and type lists go to the previous entry with UP, as in the
 * settings menu. A new type sets that type's voltages. */
void sj_step(pb_job_t *j, int row, int dir, sj_list_t list);

const char *sj_row_name(int row);
void        sj_row_value(const pb_job_t *j, int row, char *b, size_t n);
int         sj_row_editable(int row);
const char *sj_task_name(uint8_t task);

/* The job as sent: Auto has no voltages of its own. */
void sj_finish(pb_job_t *j);

#endif
