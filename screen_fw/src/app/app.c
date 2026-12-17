/*
 * app.c - main loop of the application (see app.h).
 *
 * Each step: platform housekeeping, keys, power board link, the settings sent
 * to the power boards, UI.
 *
 * The power boards rewrite their settings flash sector whenever task, type,
 * current or budget change (protocol doc 5.1), so the values sent must not
 * jitter: settings change only when the user confirms them in the menu, and
 * the input power limit derived from the input voltage changes only after the
 * voltage has stayed in another band, with a margin, for VIN_SETTLE_MS.
 */
#include "hal.h"
#include "input.h"
#include "pb_client.h"
#include "settings.h"
#include "ui.h"
#include "app.h"

#define VIN_MARGIN_MV  150u
#define VIN_SETTLE_MS  1000u

static uint32_t s_vin_mv;
static uint32_t s_limit_mw;
static uint16_t s_budget_mw;
static int      s_band = -1;
static int      s_cand = -1;
static uint32_t s_cand_since;

/* Input power limit like the stock firmware (ADC_Task):
 *   6001-9999 mV -> 18 W, 10001-12999 mV -> 36 W, anything else -> 10 W */
static int band_of(uint32_t mv)
{
    if (mv >= 6001u && mv <= 9999u)   return 1;
    if (mv >= 10001u && mv <= 12999u) return 2;
    return 0;
}

static uint32_t band_limit_mw(int band)
{
    uint32_t mw = band == 1 ? 18000u : band == 2 ? 36000u : 10000u;
    uint32_t cap = (uint32_t)POWER_LIMITS[g_set.power_limit].value * 1000u;
    if (cap && mw > cap) mw = cap;
    return mw;
}

static void update_limit(uint32_t now)
{
    int lo, hi;
    s_vin_mv = hal_vin_mv();
    lo = band_of(s_vin_mv > VIN_MARGIN_MV ? s_vin_mv - VIN_MARGIN_MV : 0);
    hi = band_of(s_vin_mv + VIN_MARGIN_MV);
    if (s_band < 0) {
        s_band = band_of(s_vin_mv);                   /* first reading */
    } else if (lo == hi && lo != s_band) {            /* clearly in another band */
        if (s_cand != lo) { s_cand = lo; s_cand_since = now; }
        else if (now - s_cand_since >= VIN_SETTLE_MS) { s_band = lo; s_cand = -1; }
    } else {
        s_cand = -1;
    }
    s_limit_mw = band_limit_mw(s_band);
}

uint32_t app_input_limit_mw(void) { return s_limit_mw; }
uint16_t app_budget_mw(void)      { return s_budget_mw; }
uint32_t app_vin_mv(void)         { return s_vin_mv; }

void app_init(void)
{
    s_band = -1;
    s_cand = -1;
    settings_load();
    pb_init();
    update_limit(hal_millis());
    ui_init();
}

void app_step(void)
{
    uint32_t now;
    key_event_t ev;
    const pb_state_t *st;

    hal_poll();
    now = hal_millis();

    while ((ev = input_poll()).key) ui_key(ev);

    update_limit(now);
    st = pb_state();
    if (st->board_count) {
        pb_config_t cfg;
        uint32_t per = s_limit_mw / st->board_count;
        s_budget_mw = (uint16_t)(per > 500u ? per - 500u : 0u);
        cfg.task = settings_task_code();
        cfg.type = settings_type_code();
        cfg.current_ma = settings_current_ma();
        cfg.budget_mw = s_budget_mw;
        pb_set_config(&cfg);
    }
    settings_link_sync();            /* linked slots: every slot's job follows the linked job */
    pb_step();

    ui_step();
}
