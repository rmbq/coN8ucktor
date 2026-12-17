/*
 * keys_board.h - decoder for the N8 front panel keys.
 *
 * All three keys (UP, DOWN, FUNC) arrive on one wire, PB4 (input, pull-up,
 * idle high), as a pulse train from the touch panel. See keys_board.c.
 */
#ifndef KEYS_BOARD_H
#define KEYS_BOARD_H

#include <stdint.h>

/* Debug record of the decoder: the last 32 pulses, read over SWD
 * (tools/screen_keys_state.tcl). high_ms[i] is the high time before a pulse in
 * ms (saturated at 255; 0 for a timeout), ev[i] what the decoder did with it
 * (KD_*). idx is the slot written next, so the newest entry is idx - 1. */
enum {
    KD_NONE = 0,
    KD_PRESSED,        /* first pulse of a touch: key candidate                 */
    KD_CONFIRMED,      /* second pulse agreed: key held                         */
    KD_BAD,            /* second pulse disagreed: new candidate                 */
    KD_HELD,           /* later pulse of a confirmed press                      */
    KD_SLIDE,          /* jump of two levels: one momentary UP / DOWN           */
    KD_IGNORED,        /* pulse of a touch that is ignored after a slide        */
    KD_RELEASE,        /* level 0 pulse: release                                */
    KD_TAP,            /* level 0 pulse that ended a tap: momentary press made  */
    KD_TIMEOUT,        /* no pulse for KEY_TIMEOUT_MS: release                  */
    KD_TIMEOUT_TAP     /* the same, ending a tap: momentary press made          */
};

typedef struct {
    uint8_t idx;
    uint8_t high_ms[32];
    uint8_t ev[32];
} keys_dbg_t;

extern volatile keys_dbg_t g_keys_dbg;

/* Call every 1 ms (SysTick) with the line level: 1 = high (idle). */
void    keys_board_tick(int line_high);

/* Held keys, bitmask of HAL_KEY_*. */
uint8_t keys_board_mask(void);

#endif
