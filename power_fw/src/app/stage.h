/*
 * stage.h - per-slot power stage: battery detection, soft start, current
 * loops, rest measurement, removal detection, fast-trip windows, input
 * under-voltage. Runs every 10 ms. Port of PowerHw_ChannelStateMachine
 * 0x57EC, PowerHw_RegulateCharge 0x5724, PowerHw_Task10ms 0x5D38
 * (docs/measurement_and_control.md sections 4, 6, 7).
 */
#ifndef STAGE_H
#define STAGE_H

#include <stdint.h>

enum { STG_OFF = 0, STG_CHARGE = 1, STG_DISCHARGE = 2 };

typedef struct {
    int16_t  i_ma;          /* signed, + = charge; held during a rest measurement */
    uint16_t v_load_mv;     /* voltage with the stage running */
    uint16_t v_rest_mv;     /* voltage at the last rest measurement */
    uint16_t rint_mohm;     /* internal resistance, 0 = unknown */
    int8_t   temp_slot_c;
    int8_t   temp_board_c;
    uint8_t  present;       /* battery detected */
    uint8_t  rest_new;      /* a rest measurement finished since the last read (cleared by the read) */
    uint16_t cmd_ma;        /* commanded current */
    uint8_t  mode;          /* commanded mode */
} stage_info_t;

void stage_init(void);
void stage_tick10(void);                              /* every 10 ms */
void stage_command(unsigned slot, uint8_t mode, uint16_t ma);   /* STG_OFF drops at once */
/* Voltage ceiling (fault above) and discharge cut-off (bleed stops at or below) of the battery type. */
void stage_set_limits(unsigned slot, uint16_t vmax_mv, uint16_t cutoff_mv);
uint16_t stage_vmax(unsigned slot);                   /* static voltage ceiling in use, for tests */
uint16_t stage_chg_max_ma(unsigned slot);             /* largest charge current that fits this slot's trip window */
void stage_all_off(void);                             /* every output off, all slots re-detect */
void stage_read(unsigned slot, stage_info_t *out);
int  stage_state(unsigned slot);                      /* for traces */
int  stage_charging_any(void);

/* Input under-voltage happened (task check or fast trip); job layer reduces its budget. */
int  stage_uv_event_pending(void);                    /* returns 1 once per event */
int  stage_main_power_on(void);
#endif
