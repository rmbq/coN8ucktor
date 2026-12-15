#include "app.h"
#include "config.h"
#include "hal.h"
#include "job.h"
#include "link.h"
#include "measure.h"
#include "stage.h"

static uint32_t s_next10, s_next100;
static uint8_t  s_lost;

void app_init(void)
{
    hal_all_stages_off();
    measure_init();
    job_init();
    link_init();
    stage_init();
    s_lost = 0;
    s_next10 = hal_millis() + CFG_STAGE_TICK_MS;
    s_next100 = hal_millis() + CFG_JOB_TICK_MS;
}

void app_poll(void)
{
    uint32_t now = hal_millis();

    hal_poll();
    measure_poll();
    link_poll(now);

    if ((int32_t)(now - s_next10) >= 0) {
        s_next10 += CFG_STAGE_TICK_MS;
        if ((int32_t)(now - s_next10) >= 0) s_next10 = now + CFG_STAGE_TICK_MS;
        stage_tick10();
    }
    if ((int32_t)(now - s_next100) >= 0) {
        s_next100 += CFG_JOB_TICK_MS;
        if ((int32_t)(now - s_next100) >= 0) s_next100 = now + CFG_JOB_TICK_MS;
        /* link watchdog [own] */
        if (link_d4_seen() && now - link_last_d4_ms() > CFG_LINK_TIMEOUT_MS) {
            if (!s_lost) { job_link_lost(); s_lost = 1; }
        } else if (link_d4_seen()) {
            s_lost = 0;
        }
        job_tick100();
    }
    job_led_update(now);
}
