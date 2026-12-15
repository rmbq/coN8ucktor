/*
 * settings.h - user settings and the option lists the settings menu offers.
 *
 * Menu items follow the ISDT N8 manual: Task, Battery Type, Capacity Plus
 * (shown as "Activation Charge" on the stock screen), Input Power Limit,
 * Backlight, Buzzer, Language. The N8 manual does not list a current item,
 * but the power board protocol carries one (doc 5.1), so "Current" is added
 * after the battery type.
 */
#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdint.h>

typedef struct {
    uint8_t task;          /* index into TASKS[]                              */
    uint8_t type;          /* index into BATT_TYPES[]                         */
    uint8_t current;       /* index into CURRENTS_MA[]                        */
    uint8_t cap_plus;      /* Capacity Plus: charge = discharge, then charge  */
    uint8_t power_limit;   /* index into POWER_LIMITS[]                       */
    uint8_t backlight;     /* index into BACKLIGHTS[]                         */
    uint8_t buzzer;        /* index into BUZZERS[]                            */
    uint8_t language;      /* index into LANGUAGES[]                          */
} settings_t;

typedef struct { const char *name; uint16_t value; } option_t;

extern const option_t TASKS[];        extern const int N_TASKS;        /* value: task code   */
extern const option_t BATT_TYPES[];   extern const int N_BATT_TYPES;   /* value: type code   */
extern const option_t CURRENTS_MA[];  extern const int N_CURRENTS;     /* value: mA          */
extern const option_t ON_OFF[];       extern const int N_ON_OFF;
extern const option_t POWER_LIMITS[]; extern const int N_POWER_LIMITS; /* value: cap in W, 0 = auto */
extern const option_t BACKLIGHTS[];   extern const int N_BACKLIGHTS;   /* value: percent     */
extern const option_t BUZZERS[];      extern const int N_BUZZERS;      /* value: beep ms, 0 = off */
extern const option_t LANGUAGES[];    extern const int N_LANGUAGES;

extern settings_t g_set;

void settings_load(void);
void settings_save(void);

/* Capacity Plus is offered for NiMH, NiCd and Eneloop with the task Charge. */
int  settings_cap_plus_allowed(const settings_t *s);

/* Values sent to the power boards */
uint8_t  settings_task_code(void);
uint8_t  settings_type_code(void);
uint16_t settings_current_ma(void);

/* Battery type name by power board type code (D5 s[2], may be a detected type) */
const char *batt_type_name(uint8_t code);

#endif
