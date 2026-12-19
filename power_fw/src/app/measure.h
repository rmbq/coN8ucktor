/*
 * measure.h - calibrated measurements per slot from the ADC blocks.
 * Math: ../src/bsp/slave/slave_measure.h and slave_calib.h
 * (docs/measurement_and_control.md sections 1-5).
 */
#ifndef MEASURE_H
#define MEASURE_H

#include <stdint.h>

void     measure_init(void);
/* Takes the newest ADC block if there is one: updates the current filters,
 * temperatures and the input voltage. Returns 1 for a new block. */
int      measure_poll(void);
uint32_t measure_age_ms(void);               /* time since the last block */
int      measure_have_data(void);            /* 1 after the first block */

/* Voltage filters are fed by the stage code, once per 10 ms tick, with the
 * newest raw value (vendor: Filter_Update inside the state machine). */
void     measure_v_fast_push(unsigned slot);
void     measure_v_slow_push(unsigned slot);
void     measure_v_slow_restart(unsigned slot);   /* acc = last sample */
uint32_t measure_v_fast_mv(unsigned slot);
uint16_t measure_raw_v(unsigned slot);           /* newest AIN1 block value, counts */
uint32_t measure_v_now_mv(unsigned slot);        /* newest AIN1 block value, mV, unfiltered */
/* Tick mean of AIN1: every ADC block of the last stage tick (about 10 ms),
 * despiked block by block (median of three in a row), unfiltered otherwise.
 * measure_v_tick_latch closes the window: call it once at the start of every
 * stage tick. measure_v_tick_mv16 then gives the mean of the closed window in
 * mV x 16: every reading of the tick (tens of them) in place of the 5 of one
 * block, and finer than the 3.2 mV of one ADC count. */
void     measure_v_tick_latch(void);
uint32_t measure_v_tick_mv16(unsigned slot);
int32_t  measure_i_now_ma(unsigned slot);        /* newest AIN2 block value, mA, unfiltered */
uint16_t measure_raw_i(unsigned slot);           /* newest AIN2 block value, counts */
uint32_t measure_v_slow_mv(unsigned slot);
int32_t  measure_i_ma(unsigned slot);            /* signed, + = charge */

/* Auto zero of the current: call only while both stages of the slot have been
 * off for CFG_ZERO_OFF_MS. Returns 1 if the zero changed by more than 1 count. */
/* Returns 1 changed, 0 unchanged, -1 rejected (more than CFG_ZERO_MAX_DEV from CFG_ZERO_DEFAULT: slot fault). */
int      measure_zero_capture(unsigned slot);
uint16_t measure_gain_i(unsigned slot);          /* calibrated Q14 current gain */
int      measure_i_saturated(unsigned slot);     /* newest raw current block at a rail */
int      measure_ntc_open(unsigned sensor);      /* newest NTC raw at the open level */
int      measure_slot_ntc_open(unsigned slot);   /* slot pair sensor or board sensor open */
int16_t  measure_zero(unsigned slot);

int      measure_ntc_c(unsigned sensor);         /* 0..4, degC, 120 = beyond the table */
int      measure_temp_slot_c(unsigned slot);
int      measure_temp_board_c(void);
uint32_t measure_vin_mv(void);

int      measure_calib_valid(void);
const void *measure_calib_block(void);
#endif
