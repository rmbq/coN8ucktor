/*
 * ui.h - screens and menus of the ISDT N8, driven by its three keys.
 *
 *   WORKING   slot bar (8 slots of one power board) + details of one slot:
 *             type, status, capacity / %, time, V / A, IR / temperature,
 *             voltage curve, input voltage / power limit
 *               UP / DOWN    previous / next slot (held: repeats). Built
 *                            with -D UI_SKIP_EMPTY_SLOTS: only slots with
 *                            a battery, empty ones skipped (all slots when
 *                            none has one)
 *               FUNC short   with Link slots Off: the slot's job (power_fw
 *                            boards). Linked, or with stock power boards:
 *                            the channel state overview (two beeps
 *                            without UI_CHANNEL_OVERVIEW)
 *               FUNC long    settings
 *   OVERVIEW  all slots of all boards as tiles (N16/N24 "Overview of
 *             channel state"); also from the settings menu. Only
 *             built with -D UI_CHANNEL_OVERVIEW (off by default)
 *               UP / DOWN    move the cursor (empty slots skipped as on
 *                            the working screen)
 *               FUNC short   with Link slots Off: that slot's job (power_fw
 *                            boards). Else show that slot on the working
 *                            screen
 *               FUNC long    settings
 *   SLOT JOB  (Link slots Off) job, battery type, charge target, -dV, cut-off, currents of
 *             one slot (only the values the job uses), Start / Back
 *               UP / DOWN    previous / next row; while editing: change
 *                            the value (numbers: UP = more)
 *               FUNC short   edit the row / confirm the value; on Start:
 *                            send the job, the slot starts it at once
 *               FUNC long    cancel the edit / back to the working screen
 *   SETTINGS  list of items with their values. First "Link slots"; with it
 *             On, the rows of the linked job follow (job, battery, charge
 *             target, -dV, capacity, cut-off, currents: only those the
 *             job uses). The list is rebuilt when they change.
 *               UP / DOWN    previous / next item
 *               FUNC short   edit the value / open the item
 *               FUNC long    back to the working screen
 *   EDIT      the value of one item
 *               UP / DOWN    previous / next value (not applied yet)
 *               FUNC short   confirm: apply and save
 *               FUNC long    cancel
 *   SELF CHECK / ABOUT       FUNC: back to the settings
 *   REBOOT CONFIRM           UP / DOWN choose Cancel / Reboot, FUNC short
 *                            does it, FUNC long cancels
 *   POWER BOARD UPDATE CONFIRM   the same, Cancel / Update
 *   POWER BOARD UPDATE       progress; comes up by itself while an update
 *                            runs, no key works until it ends. Then FUNC
 *                            short continues (failed: retries), FUNC long
 *                            goes back to the working screen
 *
 * Settings, edits and pages return to the working screen after
 * UI_MENU_TIMEOUT_MS without a key. Standby (N8 manual): when no job runs
 * and no key was touched for UI_STANDBY_MS, the backlight goes to its
 * minimum; a key, an inserted or a removed battery wakes the screen (the
 * waking key does nothing else).
 */
#ifndef UI_H
#define UI_H

#include "input.h"

#define UI_MENU_TIMEOUT_MS 30000u
#define UI_STANDBY_MS      (5u * 60u * 1000u)
#define UI_REFRESH_MS      250u

void ui_init(void);
void ui_key(key_event_t ev);
void ui_step(void);

#endif
