/* history.c - see history.h */
#include <string.h>
#include "history.h"
#include "slot_info.h"

static hist_t s_h[HIST_SLOTS];

static void reset(hist_t *h)
{
    h->n = 0;
    h->interval_s = HIST_FIRST_S;
    h->next_s = 0;
    h->last_s = 0;
    h->gen++;
}

void hist_clear_all(void)
{
    memset(s_h, 0, sizeof s_h);
    for (int i = 0; i < HIST_SLOTS; i++) reset(&s_h[i]);
}

const hist_t *hist_get(int idx) { return &s_h[idx]; }

void hist_update(int idx, const pb_slot_t *s)
{
    hist_t *h = &s_h[idx];
    int running;

    if (!s->valid) return;                       /* board offline: keep the curve */
    if (s->presence != PB_PRESENT) {
        if (h->n) reset(h);
        h->running = 0;
        return;
    }
    running = slot_is_running(s->state);
    if (running && (!h->running || s->time_s < h->last_s)) reset(h);   /* a new job */
    h->running = (uint8_t)running;
    h->last_s = s->time_s;
    if (!running) return;                                               /* keep a finished curve */

    if (h->n == 0 || s->time_s >= h->next_s) {
        if (h->n == HIST_N) {                                           /* full: halve */
            for (int i = 0; i < HIST_N / 2; i++) h->mv[i] = h->mv[2 * i];
            h->n = HIST_N / 2;
            h->interval_s *= 2u;
        }
        h->mv[h->n++] = s->v_mv;
        h->next_s = s->time_s - (s->time_s % h->interval_s) + h->interval_s;
        h->gen++;
    }
}
