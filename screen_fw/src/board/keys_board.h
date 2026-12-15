/*
 * keys_board.h - decoder for the N8 front panel keys.
 *
 * All three keys (UP, DOWN, FUNC) arrive on one wire, PB4 (input, pull-up,
 * idle high), as a pulse train from the touch panel. See keys_board.c.
 */
#ifndef KEYS_BOARD_H
#define KEYS_BOARD_H

#include <stdint.h>

/* Call every 1 ms (SysTick) with the line level: 1 = high (idle). */
void    keys_board_tick(int line_high);

/* Held keys, bitmask of HAL_KEY_*. */
uint8_t keys_board_mask(void);

#endif
