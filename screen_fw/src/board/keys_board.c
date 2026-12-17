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
 * The key is taken when two consecutive pulses agree, so one bad reading
 * only delays it. A touch too short for that (a quick tap) still gives a
 * momentary press of the key read, on its release. A jump of two
 * or more levels during a press is a slide: it gives one momentary UP (level
 * rising) or DOWN (level falling) press, and the rest of that touch is
 * ignored. A press ends with a level-0 pulse, or when no pulse has come for
 * KEY_TIMEOUT_MS (a safety timeout the stock code does not have).
 *
 * Debounce, long press and repeat are done by the portable input.c, which
 * samples keys_board_mask() from the same 1 kHz tick (input_tick).
 *
 * g_keys_dbg keeps the last 32 decoded high times and what the decoder did
 * with each, so the real pulse timing can be read over SWD
 * (tools/screen_keys_state.tcl).
 */
#include "hal.h"
#include "keys_board.h"

#define KEY_TIMEOUT_MS  120u
#define IDLE_HIGH_MS    100u     /* longer high time: the line is idle */
#define MOMENTARY_MS    80u      /* length of a slide or tap press (> input debounce) */

enum { ST_IDLE, ST_HIGH, ST_LOW };

/* Debug record, see keys_board.h */
volatile keys_dbg_t g_keys_dbg;

static void dbg_add(uint16_t high_ms, uint8_t ev)
{
    uint8_t i = (uint8_t)(g_keys_dbg.idx & 31u);
    g_keys_dbg.high_ms[i] = high_ms > 255u ? 255u : (uint8_t)high_ms;
    g_keys_dbg.ev[i] = ev;
    g_keys_dbg.idx = (uint8_t)((i + 1u) & 31u);      /* next slot to be written */
}

static uint8_t  s_st = ST_IDLE;
static uint8_t  s_synced;        /* a complete high period has been measured */
static uint16_t s_high, s_last_high;
static uint16_t s_since_pulse = 0xFFFF;

static uint8_t  s_pressed, s_confirmed, s_ignore;
static uint8_t  s_key, s_cand, s_prev_level;
static uint8_t  s_moment_key;
static uint16_t s_moment_left;
static uint16_t s_held_ms;       /* time since the key was confirmed */

static uint8_t key_of(uint8_t level)
{
    return level <= 2 ? HAL_KEY_DOWN : level <= 5 ? HAL_KEY_FUNC : HAL_KEY_UP;
}

static void momentary(uint8_t key)
{
    s_moment_key = key;
    s_moment_left = MOMENTARY_MS;
}

/* End of a touch. A tap can be over before two pulses agreed, or right after
 * they did: report it as a momentary press anyway, so that input.c sees the
 * key for longer than its debounce. The stock decoder takes the key from the
 * first pulse and acts on the release, so it never drops a tap either. */
static int release(void)
{
    int tap = 0;
    if (s_pressed && !s_ignore) {
        if (!s_confirmed && s_cand) { momentary(s_cand); tap = 1; }
        else if (s_confirmed && s_held_ms < MOMENTARY_MS) { momentary(s_key); tap = 1; }
    }
    s_pressed = s_confirmed = s_ignore = 0;
    s_key = s_cand = 0;
    return tap;
}

static void decode(uint16_t high_ms)
{
    int v = (int)high_ms - 2;
    uint8_t level;
    if (v < 0) v = 0;
    if (v > 30) v = 30;
    level = (uint8_t)(v / 4);

    if (level == 0) { dbg_add(high_ms, release() ? KD_TAP : KD_RELEASE); return; }
    if (!s_pressed) {                               /* first pulse of a press */
        s_pressed = 1;
        s_cand = key_of(level);
        s_prev_level = level;
        dbg_add(high_ms, KD_PRESSED);
        return;
    }
    if (s_ignore) { dbg_add(high_ms, KD_IGNORED); return; }
    {
        int d = (int)level - (int)s_prev_level;
        if (d >= 2 || d <= -2) {                    /* slide */
            momentary(d > 0 ? HAL_KEY_UP : HAL_KEY_DOWN);
            s_ignore = 1;
            s_confirmed = 0;
            dbg_add(high_ms, KD_SLIDE);
            return;
        }
    }
    s_prev_level = level;
    if (s_confirmed) { dbg_add(high_ms, KD_HELD); return; }
    if (key_of(level) == s_cand) {                  /* two pulses in a row agree */
        s_confirmed = 1;
        s_key = s_cand;
        s_held_ms = 0;
        dbg_add(high_ms, KD_CONFIRMED);
    } else {
        s_cand = key_of(level);                     /* a bad reading: start over */
        dbg_add(high_ms, KD_BAD);
    }
}

void keys_board_tick(int line_high)
{
    if (s_since_pulse < 0xFFFFu) s_since_pulse++;
    if (s_moment_left) s_moment_left--;
    if (s_confirmed && s_held_ms < 0xFFFFu) s_held_ms++;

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
    if (s_pressed && s_since_pulse >= KEY_TIMEOUT_MS)
        dbg_add(0, release() ? KD_TIMEOUT_TAP : KD_TIMEOUT);
}

uint8_t keys_board_mask(void)
{
    if (s_moment_left) return s_moment_key;
    return (s_pressed && s_confirmed && !s_ignore) ? s_key : 0u;
}
