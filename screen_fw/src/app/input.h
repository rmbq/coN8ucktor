/*
 * input.h - the three front panel keys (UP, DOWN, FUNC).
 *
 *   UP / DOWN  KEY_PRESS when pressed (after debounce), then KEY_REPEAT
 *              every KEY_REPEAT_MS while held, starting after KEY_REPEAT_DELAY_MS
 *   FUNC       KEY_SHORT when released before KEY_LONG_MS,
 *              KEY_LONG once while still held for KEY_LONG_MS
 *
 * input_poll() returns one event per call (a short queue keeps events of
 * keys pressed together).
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

key_event_t input_poll(void);
uint8_t     input_held(void);   /* debounced state, bitmask of HAL_KEY_* */

#endif
