/* settings.c - see settings.h */
#include <string.h>
#include "hal.h"
#include "pb_client.h"
#include "settings.h"

/* Tasks in the N8 manual's order, with their power board codes (protocol doc 5.3).
 * Capacity Plus turns Charge into code 4 (settings_task_code). */
const option_t TASKS[] = {
    { "Charge",     PB_TASK_CHARGE     },
    { "Discharge",  PB_TASK_DISCHARGE  },
    { "Analysis",   PB_TASK_ANALYSIS   },
    { "Activation", PB_TASK_ACTIVATION },
};
const int N_TASKS = sizeof TASKS / sizeof TASKS[0];

/* Battery types in the stock screen menu order (Charger_ModeToSlaveMode) with
 * their power board codes (protocol doc 5.4). Eneloop (code 7) is not offered:
 * it is NiMH, with the same values on the power board. */
const option_t BATT_TYPES[] = {
    { "Auto",    0 }, { "NiMH",   9 }, { "NiCd",    8 },
    { "Li-Ion",  2 }, { "NiZn",   5 }, { "LiFePO4", 3 }, { "LiHv",    1 },
};
const int N_BATT_TYPES = sizeof BATT_TYPES / sizeof BATT_TYPES[0];

/* N8: charge 0.1-1.5 A, discharge 0.1-1.0 A per slot; the power board caps
 * the discharge current at 1.0 A itself. */
const option_t CURRENTS_MA[] = {
    { "0.1A", 100 }, { "0.2A", 200 }, { "0.3A", 300 }, { "0.4A", 400 }, { "0.5A", 500 },
    { "0.6A", 600 }, { "0.7A", 700 }, { "0.8A", 800 }, { "1.0A", 1000 }, { "1.2A", 1200 },
    { "1.5A", 1500 },
};
const int N_CURRENTS = sizeof CURRENTS_MA / sizeof CURRENTS_MA[0];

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
#define SETTINGS_VER   4u       /* 3: buzzer default changed to Off; 4: Eneloop removed from the types */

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
    g_set.task = 0;           /* Charge */
    g_set.type = 0;           /* Auto */
    g_set.current = 8;        /* 1.0 A */
    g_set.backlight = 0;      /* High */
    g_set.buzzer = 3;         /* Off */
}

void settings_load(void)
{
    blob_t b;
    defaults();
    if (!hal_settings_load(&b, sizeof b)) return;
    if (b.magic != SETTINGS_MAGIC || b.version != SETTINGS_VER || b.sum != sum8(&b.s)) return;
    if (b.s.task >= N_TASKS || b.s.type >= N_BATT_TYPES || b.s.current >= N_CURRENTS ||
        b.s.cap_plus >= N_ON_OFF || b.s.power_limit >= N_POWER_LIMITS ||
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

int settings_cap_plus_allowed(const settings_t *s)
{
    uint16_t t = BATT_TYPES[s->type].value;
    return TASKS[s->task].value == PB_TASK_CHARGE && (t == 9 || t == 8);
}

uint8_t settings_task_code(void)
{
    uint8_t t = (uint8_t)TASKS[g_set.task].value;
    return (g_set.cap_plus && settings_cap_plus_allowed(&g_set)) ? PB_TASK_CHARGE_ACTIVATION : t;
}

uint8_t  settings_type_code(void)  { return (uint8_t)BATT_TYPES[g_set.type].value; }
uint16_t settings_current_ma(void) { return CURRENTS_MA[g_set.current].value; }

const char *batt_type_name(uint8_t code)
{
    if (code == 4) return "Li";        /* chosen by the power board's auto-detect */
    if (code == 6) return "Ni";
    if (code == 7) return "NiMH";      /* Eneloop, set by another screen firmware */
    for (int i = 0; i < N_BATT_TYPES; i++)
        if (BATT_TYPES[i].value == code) return BATT_TYPES[i].name;
    return "?";
}
