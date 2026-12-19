/*
 * job.h - per-slot jobs: tasks 0..4, the cycle job (6) and the target job (7), job states, end conditions from the
 * measured values, power budget split, meters, LEDs.
 * Port of the Channel_* layer of NXSLAVEP 1.2.0.7 (see config.h for each
 * constant and its source).
 */
#ifndef JOB_H
#define JOB_H

#include <stdint.h>

void job_init(void);
void job_tick100(void);                 /* every 100 ms */
void job_led_update(uint32_t now_ms);   /* every pass, cheap */

/* Settings of a D4 frame (one set for all slots). Returns 1 accepted, 0 task 5
 * (self-test, not supported: report FF), -1 out of range (task > 5, type > 9): ignored. */
int  job_settings(uint8_t task, uint8_t type, uint16_t budget_mw, uint16_t current_ma);
/* No settings for too long: abort everything, stop the stages, wait for a D4. */
void job_link_lost(void);
/* Input under-voltage happened: reduce the budget to what was delivered. */
void job_power_reset(void);
/* D5 bytes s[0..31] and s[34..37] of one slot (s holds 38 bytes; s[32..33]
 * are the caller's). s[34..37] are 0 except for a cycle job. */
void job_fill_status(unsigned slot, uint8_t *s);
/* Per-slot job (D6, own protocol extension, docs/power_board_protocol.md 11).
 * A slot with its own job ignores the task, type and current of D4 (the
 * budget still applies). task 0..4 as in D4, JOB_TASK_GLOBAL: follow D4,
 * JOB_TASK_NONE: start nothing. 0 in chg_mv, cut_mv, dv_mv: value of the type.
 * Ni types take no charge target; their charge ends on -dV, flat voltage or
 * the capacity cut-off cap_mah.
 * JOB_TASK_CYCLE (own, D6 only): cycles times discharge, rest rest_dis_s,
 * charge, rest rest_chg_s; no rest after the last charge.
 * JOB_TASK_TARGET (own, D6 only): bring the cell to the voltage chg_mv
 * (CFG_SLOT_TARGET_ROWS) and keep it there, charging at up to chg_ma or
 * discharging at up to dis_ma; it never ends by itself. Type 0 is refused. */
#define JOB_TASK_CYCLE  6u
#define JOB_TASK_TARGET 7u
#define JOB_TASK_GLOBAL 0xFEu
#define JOB_TASK_NONE   0xFFu
#define JOB_FLAG_START  0x01u           /* abort the slot's job; it starts again with the new job */
enum { JOB_CFG_OK = 0, JOB_CFG_RANGE = 1, JOB_CFG_BAD = 2 };
typedef struct {
    uint8_t  gen;                       /* 1..255, set by the screen; a repeated gen is ignored */
    uint8_t  flags;                     /* JOB_FLAG_* */
    uint8_t  task, type, dv_mv;
    uint16_t chg_mv, cut_mv, chg_ma, dis_ma;   /* target job: chg_mv is the target */
    uint16_t cap_mah;                   /* Ni charge: capacity cut-off, 0 = type limit */
    uint8_t  cycles;                    /* cycle job: 1..CFG_SLOT_CYCLES_MAX; other tasks: ignored */
    uint16_t rest_chg_s, rest_dis_s;    /* cycle job: rest after a charge / a discharge, s */
} job_slot_cfg_t;

/* Job states of the cycle job and the target job (D5 s[1], own codes).
 * JOB_ST_TGT: the target job moves the cell towards its target (or waits for the
 * voltage to settle); JOB_ST_TGT_HOLD: the cell is at its target. */
enum { JOB_ST_CYC_DIS = 17, JOB_ST_CYC_CHG = 18, JOB_ST_CYC_REST = 19, JOB_ST_CYC_DONE = 20,
       JOB_ST_TGT = 21, JOB_ST_TGT_HOLD = 22 };
/* Returns JOB_CFG_*. Takes effect at the next 100 ms tick. */
int     job_slot_config(unsigned slot, const job_slot_cfg_t *cfg);
uint8_t job_slot_gen(unsigned slot);    /* gen of the stored job, 0 = none received */

/* For tests and traces */
int  job_state(unsigned slot);
int  job_finish_code(unsigned slot);
#endif
