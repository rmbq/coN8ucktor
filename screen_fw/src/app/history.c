/* history.c - see history.h */
#include <string.h>
#include "history.h"
#include "slot_info.h"

static hist_t s_h[HIST_SLOTS];

static void reset(hist_t *h)
{
    h->n = 0;
    h->interval_s = HIST_FIRST_S;
    h->next_s = HIST_FIRST_S;
    h->last_s = 0;
    h->acc_mv = 0;
    h->acc_n = 0;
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

    if (h->acc_n && s->time_s >= h->next_s) {                           /* interval over */
        if (h->n == HIST_N) {
            /* Full: neighbouring samples merge and the interval doubles. The
             * readings in the sum are the first half of the next, doubled
             * interval, so they stay there until it is over. */
            for (int i = 0; i < HIST_N / 2; i++)
                h->mv[i] = (uint16_t)(((uint32_t)h->mv[2 * i] + h->mv[2 * i + 1] + 1u) / 2u);
            h->n = HIST_N / 2;
            h->interval_s *= 2u;
        } else {
            h->mv[h->n++] = (uint16_t)((h->acc_mv + h->acc_n / 2u) / h->acc_n);
            h->acc_mv = 0;
            h->acc_n = 0;
        }
        h->next_s = (s->time_s / h->interval_s + 1u) * h->interval_s;
        h->gen++;
    }
    if (h->acc_n < 0xFFFFu) {
        h->acc_mv += s->v_mv;
        h->acc_n++;
    }
}
