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

/* Why a slot faulted (the stage goes off for CFG_TRIP_COOLDOWN_MS and the
 * battery counts as absent) [own]. Reported in D5 s[31], see stage_info_t. */
enum {
    STG_FAULT_NONE = 0,
    STG_FAULT_OCP = 1,         /* hardware fast trip of the current window */
    STG_FAULT_OVERCURRENT = 2, /* software: |I| above CFG_I_ABS_MAX_MA, or the current ADC saturated */
    STG_FAULT_VMAX = 3,        /* static voltage ceiling of the battery type */
    STG_FAULT_VDYN = 4,        /* dynamic ceiling: loaded voltage too far above the rest voltage */
    STG_FAULT_SENSE = 5,       /* drive high but no current: current sense broken or output open */
    STG_FAULT_ZERO = 6         /* current zero capture out of range */
};
#define STG_FAULT_COUNT_MAX 7

typedef struct {
    int16_t  i_ma;          /* signed, + = charge; held during a rest measurement; 0 outside a run */
    int16_t  hold_ma;       /* the hold trickle (a battery present, no run), 0 otherwise */
    uint16_t v_load_mv;     /* voltage with the stage running */
    uint16_t v_rest_mv;     /* voltage at the last rest measurement */
    uint16_t rint_mohm;     /* internal resistance, 0 = unknown */
    int8_t   temp_slot_c;
    int8_t   temp_board_c;
    uint8_t  present;       /* battery detected */
    uint8_t  rest_new;      /* a rest measurement finished since the last read (cleared by the read) */
    uint16_t cmd_ma;        /* commanded current */
    uint8_t  mode;          /* commanded mode */
    uint8_t  fault;         /* bits 0-3: STG_FAULT_* of the last fault since power-up, bits 4-6: faults
                             * since power-up (saturates at STG_FAULT_COUNT_MAX), bit 7: in the fault
                             * cooldown now */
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
