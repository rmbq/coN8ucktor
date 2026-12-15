/*
 * pb_client.h - screen-board side of the power board protocol
 * (docs/power_board_protocol.md): discovery with D0/D2, then D4/D5 polling.
 */
#ifndef PB_CLIENT_H
#define PB_CLIENT_H

#include <stdint.h>

#define PB_MAX_BOARDS 3
#define PB_SLOTS      8

/* Task codes (D4 DATA[4]) */
enum { PB_TASK_CHARGE = 0, PB_TASK_DISCHARGE = 1, PB_TASK_ACTIVATION = 2,
       PB_TASK_ANALYSIS = 3, PB_TASK_CHARGE_ACTIVATION = 4, PB_TASK_SELFTEST = 5 };

/* Job states (D5 s[1]) */
enum { PB_ST_IDLE = 0, PB_ST_CHARGING = 3, PB_ST_CHARGE_DONE = 4,
       PB_ST_DISCHARGING = 5, PB_ST_DISCHARGE_DONE = 6,
       PB_ST_ANALYSIS = 11, PB_ST_ANALYSIS_DONE = 12,
       PB_ST_ACTIVATION = 13, PB_ST_ACTIVATION_DONE = 14,
       PB_ST_CHG_ACT = 15, PB_ST_CHG_ACT_DONE = 16 };

/* Presence (D5 s[3]) */
enum { PB_PRESENT = 1, PB_ABSENT = 4 };

/* Decoded D5 status, one per slot */
typedef struct {
    uint8_t  valid;          /* at least one D5 received                  */
    uint8_t  state;          /* job state                                 */
    uint8_t  type;           /* battery type in use (detected if auto)    */
    uint8_t  presence;       /* PB_PRESENT / PB_ABSENT                    */
    int8_t   temp_slot;      /* degC                                      */
    int8_t   temp_board;     /* degC                                      */
    uint8_t  soc_or_code;    /* % ; finish code when state = CHARGE_DONE  */
    uint16_t v_mv;
    int16_t  i_ma;           /* + charge, - discharge                     */
    uint16_t r_mohm;
    uint16_t p_mw;
    uint16_t budget_mw;
    uint16_t pin_mw;
    uint16_t e_mwh;
    int32_t  cap_mah;
    uint32_t time_s;
    uint8_t  selftest;
} pb_slot_t;

typedef struct {
    uint8_t   online;
    uint8_t   version[4];     /* from D3 */
    uint8_t   calib_ok;       /* D3 byte 24 == 0 */
    pb_slot_t slot[PB_SLOTS];
} pb_board_t;

/* Settings sent with every poll (global per board, see protocol doc 5.1) */
typedef struct {
    uint8_t  task;
    uint8_t  type;
    uint16_t current_ma;
    uint16_t budget_mw;       /* per board */
} pb_config_t;

typedef struct {
    pb_board_t board[PB_MAX_BOARDS];
    uint8_t    board_count;
    uint32_t   frames_ok;
    uint32_t   timeouts;
} pb_state_t;

void              pb_init(void);
void              pb_set_config(const pb_config_t *cfg);
void              pb_step(void);          /* call often */
const pb_state_t *pb_state(void);
const char       *pb_phase_name(void);   /* "DISCOVER", "POLL", ... for the UI */

#endif
