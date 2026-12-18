/*
 * history.h - battery voltage curve of every slot, for the curve on the
 * working screen (N8 manual, item 10 "Battery voltage recording curve").
 *
 * Samples are taken on the job time the power board reports (D5 time_s), so
 * the curve follows the job, not the screen's clock. Each sample is the mean
 * of every reading within its interval, not a single reading, so the curve
 * does not jitter with the noise of one measurement. The first interval is
 * HIST_FIRST_S seconds; when the buffer is full, neighbouring samples are
 * averaged in pairs and the interval doubles, so a job of any length fits.
 * RAM: PB_MAX_BOARDS * PB_SLOTS * (HIST_N * 2 + 24) bytes (6.1 KB).
 */
#ifndef HISTORY_H
#define HISTORY_H

#include <stdint.h>
#include "pb_client.h"

#define HIST_N        116
#define HIST_FIRST_S  5u
#define HIST_SLOTS    (PB_MAX_BOARDS * PB_SLOTS)

typedef struct {
    uint16_t mv[HIST_N];
    uint8_t  n;
    uint8_t  running;      /* last update saw a running job */
    uint16_t gen;          /* changes whenever the curve changes */
    uint32_t interval_s;
    uint32_t next_s;
    uint32_t last_s;
    uint32_t acc_mv;       /* sum of the readings of the interval in progress */
    uint16_t acc_n;        /* their count */
} hist_t;

void          hist_clear_all(void);
void          hist_update(int idx, const pb_slot_t *s);
const hist_t *hist_get(int idx);

#endif
