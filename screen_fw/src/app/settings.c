/* settings.c - see settings.h */
#include <string.h>
#include "hal.h"
#include "pb_client.h"
#include "settings.h"
#include "slot_job.h"

/* Battery types in the stock screen menu order (Charger_ModeToSlaveMode) with
 * their power board codes (protocol doc 5.4). Eneloop (code 7) is not offered:
 * it is NiMH, with the same values on the power board. */
const option_t BATT_TYPES[] = {
    { "Auto",    0 }, { "NiMH",   9 }, { "NiCd",    8 },
    { "Li-Ion",  2 }, { "NiZn",   5 }, { "LiFePO4", 3 }, { "LiHv",    1 },
};
const int N_BATT_TYPES = sizeof BATT_TYPES / sizeof BATT_TYPES[0];

const option_t ON_OFF[] = { { "Off", 0 }, { "On", 1 } };
const int N_ON_OFF = 2;

/* Auto: from the input voltage like the stock firmware; 18W: never more than 18 W */
const option_t POWER_LIMITS[] = { { "Auto", 0 }, { "18W", 18 } };
const int N_POWER_LIMITS = sizeof POWER_LIMITS / sizeof POWER_LIMITS[0];

const option_t BACKLIGHTS[] = { { "High", 100 }, { "Medium", 60 }, { "Low", 25 } };
const int N_BACKLIGHTS = sizeof BACKLIGHTS / sizeof BACKLIGHTS[0];

/* The buzzer has no volume control (fixed 50 % PWM): the level sets the beep length. */
const option_t BUZZERS[] = { { "High", 120 }, { "Medium", 60 }, { "Low", 25 }, { "Off", 0 } };
const int N_BUZZERS = sizeof BUZZERS / sizeof BUZZERS[0];

const option_t LANGUAGES[] = { { "English", 0 } };
const int N_LANGUAGES = sizeof LANGUAGES / sizeof LANGUAGES[0];

settings_t g_set;

#define SETTINGS_MAGIC 0x5343u   /* "CS" */
#define SETTINGS_VER   5u       /* 3: buzzer default changed to Off; 4: Eneloop removed from the types;
                                 * 5: Link slots and the linked job replace task, type, current, Capacity Plus */

typedef struct {
    uint16_t   magic;
    uint8_t    version;
    uint8_t    sum;
    settings_t s;
} blob_t;

static uint8_t sum8(const settings_t *s)
{
    const uint8_t *p = (const uint8_t *)s;
    uint8_t v = 0x5A;
    for (unsigned i = 0; i < sizeof *s; i++) v = (uint8_t)(v + p[i]);
    return v;
}

static void defaults(void)
{
    memset(&g_set, 0, sizeof g_set);
    g_set.link = 1;           /* On, like the stock charger */
    sj_default(&g_set.job);   /* Charge, Auto, 1.0 A both ways, -dV 10 mV, capacity cut-off Off */
    g_set.backlight = 0;      /* High */
    g_set.buzzer = 3;         /* Off */
}

void settings_load(void)
{
    blob_t b;
    defaults();
    if (!hal_settings_load(&b, sizeof b)) return;
    if (b.magic != SETTINGS_MAGIC || b.version != SETTINGS_VER || b.sum != sum8(&b.s)) return;
    if (b.s.link >= N_ON_OFF || !sj_valid(&b.s.job) || b.s.power_limit >= N_POWER_LIMITS ||
        b.s.backlight >= N_BACKLIGHTS || b.s.buzzer >= N_BUZZERS || b.s.language >= N_LANGUAGES)
        return;
    g_set = b.s;
}

void settings_save(void)
{
    blob_t b;
    memset(&b, 0, sizeof b);
    b.magic = SETTINGS_MAGIC;
    b.version = SETTINGS_VER;
    b.s = g_set;
    b.sum = sum8(&b.s);
    hal_settings_save(&b, sizeof b);
}

int settings_link_forced(void)
{
    const pb_state_t *st = pb_state();
    for (int i = 0; i < st->board_count; i++)
        if (st->board[i].in_app && !(st->board[i].caps & PB_CAP_SLOT_JOBS)) return 1;
    return 0;
}

int settings_linked(void) { return g_set.link || settings_link_forced(); }

int settings_d4_only(void)
{
    const pb_state_t *st = pb_state();
    int online = 0;
    for (int i = 0; i < st->board_count; i++) {
        if (!st->board[i].in_app) continue;
        if (st->board[i].caps & PB_CAP_SLOT_JOBS) return 0;
        online = 1;
    }
    return online;               /* nothing online: nothing known, show everything */
}

void settings_linked_job(pb_job_t *j)
{
    *j = g_set.job;
    sj_finish(j);
}

void settings_apply_linked(int start)
{
    pb_job_t j;
    settings_linked_job(&j);
    for (int g = 0; g < PB_MAX_BOARDS * PB_SLOTS; g++)
        if (pb_job_supported(g)) pb_job_set(g, &j, start);
}

static int job_same(const pb_job_t *a, const pb_job_t *b)      /* not memcmp: padding */
{
    return a->task == b->task && a->type == b->type && a->dv_mv == b->dv_mv && a->chg_mv == b->chg_mv &&
           a->cut_mv == b->cut_mv && a->chg_ma == b->chg_ma && a->dis_ma == b->dis_ma && a->cap_mah == b->cap_mah;
}

void settings_link_sync(void)
{
    pb_job_t j, cur;
    if (!settings_linked()) { pb_set_link_job(0); return; }
    settings_linked_job(&j);
    pb_set_link_job(&j);            /* slots the board already runs a job for, when this screen restarted */
    for (int g = 0; g < PB_MAX_BOARDS * PB_SLOTS; g++)
        if (pb_job_supported(g) && (!pb_job_get(g, &cur) || !job_same(&cur, &j)))
            pb_job_set(g, &j, 0);
}

/* D4 carries one current: the charge current, except for a plain discharge */
uint8_t  settings_task_code(void)  { return g_set.job.task; }
uint8_t  settings_type_code(void)  { return g_set.job.type; }
uint16_t settings_current_ma(void)
{
    return g_set.job.task == PB_TASK_DISCHARGE ? g_set.job.dis_ma : g_set.job.chg_ma;
}

const char *batt_type_name(uint8_t code)
{
    if (code == 4) return "Li";        /* chosen by the power board's auto-detect */
    if (code == 6) return "Ni";
    if (code == 7) return "NiMH";      /* Eneloop, set by another screen firmware */
    for (int i = 0; i < N_BATT_TYPES; i++)
        if (BATT_TYPES[i].value == code) return BATT_TYPES[i].name;
    return "?";
}
