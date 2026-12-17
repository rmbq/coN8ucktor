/*
 * input.h - the three front panel keys (UP, DOWN, FUNC).
 *
 *   UP / DOWN  KEY_PRESS when pressed (after debounce), then KEY_REPEAT
 *              every KEY_REPEAT_MS while held, starting after KEY_REPEAT_DELAY_MS
 *   FUNC       KEY_SHORT when released before KEY_LONG_MS,
 *              KEY_LONG once while still held for KEY_LONG_MS
 *
 * The keys are tracked from the 1 kHz tick (input_tick), not from the main
 * loop: a loop iteration can take hundreds of milliseconds (the LCD is drawn
 * over SPI without a frame buffer), and a FUNC tap is visible on the key
 * lines for only 80..150 ms, so a loop that polls the keys misses it.
 * input_tick() queues the events; input_poll() returns one per call.
 */
#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>

#define KEY_DEBOUNCE_MS      20u
#define KEY_LONG_MS          500u   /* stock: 480 ms of pulses */
#define KEY_REPEAT_DELAY_MS  500u
#define KEY_REPEAT_MS        150u

typedef enum { KEY_NONE = 0, KEY_PRESS, KEY_REPEAT, KEY_SHORT, KEY_LONG } key_kind_t;

typedef struct {
    uint8_t key;     /* HAL_KEY_UP / HAL_KEY_DOWN / HAL_KEY_FUNC, 0 = no event */
    uint8_t kind;    /* key_kind_t */
} key_event_t;

/* Call once per millisecond with the time in ms: from SysTick on the board,
 * from the simulator's clock loop in the simulator. Never from two contexts. */
void        input_tick(uint32_t now);

/* Next queued event (key = 0: none). Main loop only. */
key_event_t input_poll(void);
uint8_t     input_held(void);   /* debounced state, bitmask of HAL_KEY_* */

#endif
