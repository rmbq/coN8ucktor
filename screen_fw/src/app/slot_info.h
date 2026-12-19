/*
 * slot_info.h - how a slot's D5 status is shown: running / done / fault,
 * the status text of the N8 header and the task colour of the N8 taskbar.
 */
#ifndef SLOT_INFO_H
#define SLOT_INFO_H

#include <stdint.h>
#include "pb_client.h"

typedef enum {
    SC_NONE = 0,     /* no data (board offline) */
    SC_EMPTY,        /* no battery */
    SC_WAIT,         /* battery present, no job yet (auto start after 0.5 s) */
    SC_RUN,          /* job running */
    SC_DONE,         /* job finished normally, waits for removal */
    SC_FAULT,        /* charge stopped by a fault (over temperature, ...), or the power stage
                      * faulted and the slot is off for its cooldown (reads as absent) */
} slot_class_t;

int          slot_is_running(uint8_t state);
int          slot_is_done(uint8_t state);
slot_class_t slot_class(const pb_slot_t *s);
const char  *slot_status_text(const pb_slot_t *s);
uint16_t     slot_color(const pb_slot_t *s);
/* Fault or end reason of a finished charge (state 4), NULL otherwise */
const char  *slot_finish_text(const pb_slot_t *s);
/* Reason of a power stage fault (pb_slot_t fault) */
const char  *slot_fault_text(uint8_t fault);

#endif
