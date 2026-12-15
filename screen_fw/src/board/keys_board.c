/*
 * keys_board.c - decoder for the N8 front panel keys on PB4.
 *
 * Reconstructed from the stock screen firmware NXHOSTP 2.2.0.4: Key_Scan
 * (0x0001FD1C) samples PB4 from the FreeRTOS 1 kHz tick hook and the decoder
 * at 0x0001FD04 turns the pulse timing into a key.
 *
 * The line is idle high (pull-up). While a key is touched, the front panel
 * pulls the line low briefly about every 40 ms; the HIGH time between two
 * pulses encodes the key:
 *
 *   level = clamp(high_ms - 2, 0, 30) / 4          -> 0..7
 *   0     release marker
 *   1..2  DOWN
 *   3..5  FUNC
 *   6..7  UP
 *
 * The key is taken from the first pulses of a press (here: two consecutive
 * pulses of the same key, to reject a bad first measurement). A jump of two
 * or more levels during a press is a slide: it gives one momentary UP (level
 * rising) or DOWN (level falling) press, and the rest of that touch is
 * ignored. A press ends with a level-0 pulse, or when no pulse has come for
 * KEY_TIMEOUT_MS (a safety timeout the stock code does not have).
 *
 * Debounce, long press and repeat are done by the portable input.c.
 */
#include "hal.h"
#include "keys_board.h"

#define KEY_TIMEOUT_MS  120u
#define IDLE_HIGH_MS    100u     /* longer high time: the line is idle */
#define MOMENTARY_MS    80u      /* length of a slide press (> input debounce) */

enum { ST_IDLE, ST_HIGH, ST_LOW };

static uint8_t  s_st = ST_IDLE;
static uint8_t  s_synced;        /* a complete high period has been measured */
static uint16_t s_high, s_last_high;
static uint16_t s_since_pulse = 0xFFFF;

static uint8_t  s_pressed, s_confirmed, s_ignore;
static uint8_t  s_key, s_cand, s_prev_level;
static uint8_t  s_moment_key;
static uint16_t s_moment_left;

static uint8_t key_of(uint8_t level)
{
    return level <= 2 ? HAL_KEY_DOWN : level <= 5 ? HAL_KEY_FUNC : HAL_KEY_UP;
}

static void release(void)
{
    s_pressed = s_confirmed = s_ignore = 0;
    s_key = s_cand = 0;
}

static void decode(uint16_t high_ms)
{
    int v = (int)high_ms - 2;
    uint8_t level;
    if (v < 0) v = 0;
    if (v > 30) v = 30;
    level = (uint8_t)(v / 4);

    if (level == 0) { release(); return; }
    if (!s_pressed) {                               /* first pulse of a press */
        s_pressed = 1;
        s_cand = key_of(level);
        s_prev_level = level;
        return;
    }
    if (s_ignore) return;
    {
        int d = (int)level - (int)s_prev_level;
        if (d >= 2 || d <= -2) {                    /* slide */
            s_moment_key = d > 0 ? HAL_KEY_UP : HAL_KEY_DOWN;
            s_moment_left = MOMENTARY_MS;
            s_ignore = 1;
            s_confirmed = 0;
            return;
        }
    }
    s_prev_level = level;
    if (!s_confirmed && key_of(level) == s_cand) {  /* second pulse agrees */
        s_confirmed = 1;
        s_key = s_cand;
    }
}

void keys_board_tick(int line_high)
{
    if (s_since_pulse < 0xFFFFu) s_since_pulse++;
    if (s_moment_left) s_moment_left--;

    switch (s_st) {
    case ST_IDLE:                                   /* wait for the first low */
        if (!line_high) { s_st = ST_LOW; s_synced = 0; }
        break;
    case ST_HIGH:
        if (line_high) {
            if (++s_high > IDLE_HIGH_MS) s_st = ST_IDLE;
        } else {
            s_last_high = s_high;
            s_synced = 1;
            s_st = ST_LOW;
        }
        break;
    case ST_LOW:
        if (line_high) {                            /* rising edge: end of a pulse */
            if (s_synced) decode(s_last_high);
            s_since_pulse = 0;
            s_high = 1;
            s_st = ST_HIGH;
        }
        break;
    }
    if (s_pressed && s_since_pulse >= KEY_TIMEOUT_MS) release();
}

uint8_t keys_board_mask(void)
{
    if (s_moment_left) return s_moment_key;
    return (s_pressed && s_confirmed && !s_ignore) ? s_key : 0u;
}
