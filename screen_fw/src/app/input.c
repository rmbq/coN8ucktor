/* input.c - see input.h */
#include "hal.h"
#include "input.h"

#define N_KEYS 3
#define QLEN   8u            /* power of two */

typedef struct {
    uint8_t  stable, raw, long_sent;
    uint32_t raw_since, down_since, next_repeat;
} key_t_;

static key_t_      s_key[N_KEYS];

/* Event queue between input_tick() (interrupt on the board, the only
 * producer) and input_poll() (main loop, the only consumer). The producer
 * writes s_head only, the consumer s_tail only, so no lock is needed. A full
 * queue drops the new event. */
static key_event_t   s_q[QLEN];
static volatile uint8_t s_head, s_tail;

static void push(uint8_t key, uint8_t kind)
{
    uint8_t h = s_head;
    if ((uint8_t)(h - s_tail) >= QLEN) return;
    s_q[h & (QLEN - 1u)].key = key;
    s_q[h & (QLEN - 1u)].kind = kind;
    s_head = (uint8_t)(h + 1u);
}

static void track(int i, uint8_t mask, int raw, uint32_t now)
{
    key_t_ *k = &s_key[i];
    const int func = mask == HAL_KEY_FUNC;

    if (raw != k->raw) { k->raw = (uint8_t)raw; k->raw_since = now; }

    if (raw != k->stable && (now - k->raw_since) >= KEY_DEBOUNCE_MS) {
        k->stable = (uint8_t)raw;                   /* debounced edge */
        if (raw) {
            k->down_since = now;
            k->long_sent = 0;
            k->next_repeat = now + KEY_REPEAT_DELAY_MS;
            if (!func) push(mask, KEY_PRESS);
        } else if (func && !k->long_sent) {
            push(mask, KEY_SHORT);
        }
        return;
    }
    if (!k->stable) return;
    if (func) {
        if (!k->long_sent && (now - k->down_since) >= KEY_LONG_MS) {
            k->long_sent = 1;
            push(mask, KEY_LONG);
        }
    } else if ((int32_t)(now - k->next_repeat) >= 0) {
        k->next_repeat = now + KEY_REPEAT_MS;
        push(mask, KEY_REPEAT);
    }
}

void input_tick(uint32_t now)
{
    static const uint8_t masks[N_KEYS] = { HAL_KEY_UP, HAL_KEY_DOWN, HAL_KEY_FUNC };
    uint8_t raw = hal_keys();

    for (int i = 0; i < N_KEYS; i++)
        track(i, masks[i], (raw & masks[i]) != 0, now);
}

key_event_t input_poll(void)
{
    key_event_t ev = { 0, KEY_NONE };
    uint8_t t = s_tail;

    if (t != s_head) {
        ev = s_q[t & (QLEN - 1u)];
        s_tail = (uint8_t)(t + 1u);
    }
    return ev;
}

uint8_t input_held(void)
{
    return (uint8_t)((s_key[0].stable ? HAL_KEY_UP : 0) | (s_key[1].stable ? HAL_KEY_DOWN : 0) |
                     (s_key[2].stable ? HAL_KEY_FUNC : 0));
}
