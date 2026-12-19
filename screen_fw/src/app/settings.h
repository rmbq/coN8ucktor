/*
 * settings.h - user settings and the option lists the settings menu offers.
 *
 * Menu items follow the ISDT N8 manual (Task, Battery Type, Input Power
 * Limit, Backlight, Buzzer, Language), with one addition: "Link slots". The
 * tasks are Charge, Discharge and Cycle (power_fw's own).
 *
 * Link slots On (default, as the stock charger): all slots run one shared
 * job, the "linked job" kept here. The menu shows its values (the rows of the
 * slot job editor: task, battery, charge target, -dV, capacity, cut-off,
 * currents, cycles and rests). Boards with power_fw get it as every slot's own job (D6), stock
 * boards get task, type and current of it in D4.
 *
 * Link slots Off: every slot has its own job, set from the slot (FUNC tap).
 * The linked job then only gives the values a slot starts from in its editor
 * and what slots without a job of their own do (D4).
 */
#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdint.h>
#include "pb_client.h"

typedef struct {
    uint8_t  link;         /* Link slots: 0 Off, 1 On                         */
    pb_job_t job;          /* the linked job: Charge, Discharge, Cycle or Target, type */
                           /* code, voltages, currents, cycles and rests, as  */
                           /* slot_job.h ranges                               */
    uint8_t power_limit;   /* index into POWER_LIMITS[]                       */
    uint8_t backlight;     /* index into BACKLIGHTS[]                         */
    uint8_t buzzer;        /* index into BUZZERS[]                            */
    uint8_t language;      /* index into LANGUAGES[]                          */
    /* Every slot's own job (Link slots Off), g = board * 8 + slot, kept so it
     * is sent again after a restart. task PB_JOB_GLOBAL: none, the slot
     * follows D4. */
    pb_job_t slot_job[PB_MAX_BOARDS * PB_SLOTS];
} settings_t;

typedef struct { const char *name; uint16_t value; } option_t;

extern const option_t BATT_TYPES[];   extern const int N_BATT_TYPES;   /* value: type code   */
extern const option_t ON_OFF[];       extern const int N_ON_OFF;
extern const option_t POWER_LIMITS[]; extern const int N_POWER_LIMITS; /* value: cap in W, 0 = auto */
extern const option_t BACKLIGHTS[];   extern const int N_BACKLIGHTS;   /* value: percent     */
extern const option_t BUZZERS[];      extern const int N_BUZZERS;      /* value: beep ms, 0 = off */
extern const option_t LANGUAGES[];    extern const int N_LANGUAGES;

extern settings_t g_set;

void settings_load(void);
void settings_save(void);

/* Link slots in effect. A stock power board has no per-slot jobs: while one
 * is online its slots always follow the settings (D4), so slots stay linked
 * and the setting cannot be switched off (settings_link_forced). */
int  settings_linked(void);
int  settings_link_forced(void);
/* No online board takes per-slot jobs: D4 carries only task, type and
 * current, so the other values of the linked job have no effect. */
int  settings_d4_only(void);
/* The power_fw tasks the linked job may be (SJ_OK_* of slot_job.h): Cycle if
 * every online board takes the cycle job (power_fw 0.2.2.0 and later), Target
 * if every online board takes the target job (0.2.3.0). With none online,
 * nothing is known: both. */
unsigned settings_task_ok(void);

/* The linked job as sent to a power_fw board (sj_finish applied) */
void settings_linked_job(pb_job_t *j);

/* Give the linked job to every slot that takes per-slot jobs (D6). With
 * start, running and finished slots stop and start it; without, they keep
 * what they run (see pb_job_set). */
void settings_apply_linked(int start);

/* Called every step: while linked, keep every slot's job equal to the linked
 * job, so a board that shows up later gets it too (no start flag). While not
 * linked, give each slot its stored own job once it shows up after a restart
 * (no start flag). */
void settings_link_sync(void);

/* Store the own job of slot g (Link Off, set from the slot job screen) */
void settings_save_slot_job(int g, const pb_job_t *j);

/* Link switched Off: store the job every slot has now, as its own job */
void settings_save_slot_jobs(void);

/* Values sent to the power boards in D4, from the linked job. The current is
 * the charge current, or the discharge current for the task Discharge. Cycle
 * and Target go as Charge (D4 has neither). */
uint8_t  settings_task_code(void);
uint8_t  settings_type_code(void);
uint16_t settings_current_ma(void);

/* Battery type name by power board type code (D5 s[2], may be a detected type) */
const char *batt_type_name(uint8_t code);

#endif
