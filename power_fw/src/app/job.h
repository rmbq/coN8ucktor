/*
 * job.h - per-slot jobs: tasks 0..4, job states, end conditions from the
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
/* D5 bytes s[0..31] of one slot. */
void job_fill_status(unsigned slot, uint8_t *s);
/* For tests and traces */
int  job_state(unsigned slot);
int  job_finish_code(unsigned slot);
#endif
