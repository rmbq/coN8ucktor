/*
 * pb_client.h - screen-board side of the power board protocol
 * (docs/power_board_protocol.md): discovery with D0/D2, then D4/D5 polling,
 * and the power board update through the vendor bootloader with the
 * embedded image (pb_image.h, docs/power_board_bootloader.md section 4).
 */
#ifndef PB_CLIENT_H
#define PB_CLIENT_H

#include <stdint.h>

#define PB_MAX_BOARDS 3
#define PB_SLOTS      8

/* Task codes (D4 DATA[4]; D6 DATA[4]). This screen offers Charge, Discharge,
 * Cycle and Target. Cycle and Target are power_fw's own (D6 only, boards with
 * PB_CAP_CYCLE / PB_CAP_TARGET). */
enum { PB_TASK_CHARGE = 0, PB_TASK_DISCHARGE = 1, PB_TASK_ACTIVATION = 2,
       PB_TASK_ANALYSIS = 3, PB_TASK_CHARGE_ACTIVATION = 4, PB_TASK_SELFTEST = 5,
       PB_TASK_CYCLE = 6, PB_TASK_TARGET = 7 };

/* Job states (D5 s[1]) */
enum { PB_ST_IDLE = 0, PB_ST_CHARGING = 3, PB_ST_CHARGE_DONE = 4,
       PB_ST_DISCHARGING = 5, PB_ST_DISCHARGE_DONE = 6,
       PB_ST_ANALYSIS = 11, PB_ST_ANALYSIS_DONE = 12,
       PB_ST_ACTIVATION = 13, PB_ST_ACTIVATION_DONE = 14,
       PB_ST_CHG_ACT = 15, PB_ST_CHG_ACT_DONE = 16,
       /* cycle job (power_fw) */
       PB_ST_CYC_DIS = 17, PB_ST_CYC_CHG = 18, PB_ST_CYC_REST = 19, PB_ST_CYC_DONE = 20,
       /* target job (power_fw): moving towards the target, at the target (held there) */
       PB_ST_TGT = 21, PB_ST_TGT_HOLD = 22 };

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
    uint8_t  soc_or_code;    /* % (a rough estimate, not shown); finish code when state = CHARGE_DONE */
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
    uint8_t  fault;          /* s[31] (boards with PB_CAP_SLOT_JOBS): last stage fault, bits 0-3 the
                              * reason PB_FAULT_*, bits 4-6 faults since power-up, bit 7 in the fault
                              * cooldown now (the slot then reads as absent) */
    uint8_t  job_gen;       /* s[33]: per-slot job in use (boards with PB_CAP_SLOT_JOBS) */
    /* cycle job (boards with PB_CAP_CYCLE), 0 otherwise */
    uint8_t  cyc_n;          /* s[34]: the cycle that runs, 1..cyc_total     */
    uint8_t  cyc_total;      /* s[35]: cycles of the job                     */
    uint16_t cyc_dis_mah;    /* s[36..37]: capacity of the last discharge    */
} pb_slot_t;

typedef struct {
    uint8_t   online;
    uint8_t   in_app;         /* D3 byte 1 != 0; 0 = the board is in its bootloader */
    uint8_t   version[4];     /* from D3 (application only) */
    uint8_t   calib_ok;       /* D3 byte 24 == 0 */
    uint8_t   caps;           /* D3 byte 23: PB_CAP_* (stock: 0) */
    pb_slot_t slot[PB_SLOTS];
} pb_board_t;

/* Power board update. Started from the menu (pb_update_start), or once per
 * start-up by itself when discovery finds a board in its bootloader (an
 * update that was cut off). */
typedef enum {
    PB_UPD_NONE = 0,
    PB_UPD_ENTER,             /* F0, until every board answers from its bootloader */
    PB_UPD_ERASE,             /* F2 to each board                                  */
    PB_UPD_WRITE,             /* F4, each page to every board                      */
    PB_UPD_VERIFY,            /* F6 to each board                                  */
    PB_UPD_START,             /* FC to each board                                  */
    PB_UPD_CHECK,             /* rediscovery: every board runs the new version?    */
    PB_UPD_DONE,              /* finished, boards polled again                     */
    PB_UPD_FAILED,            /* gave up, see error                                */
} pb_upd_phase_t;

typedef enum {
    PB_UPD_OK = 0,
    PB_UPD_ERR_NO_BOOT,       /* the boards did not all reach their bootloader     */
    PB_UPD_ERR_ERASE,         /* F3 status not 0, or no F3 in 5 s                  */
    PB_UPD_ERR_WRITE,         /* F5 status not 0, or no F5 in 200 ms               */
    PB_UPD_ERR_VERIFY,        /* F7 status not 0, or no F7 in 500 ms               */
    PB_UPD_ERR_CHECK,         /* after the restart a board is missing, still in    */
                              /* its bootloader or reports another version         */
} pb_upd_err_t;

#define PB_UPD_ATTEMPTS 3     /* erase-write-verify runs before giving up */

typedef struct {
    uint8_t  phase;           /* pb_upd_phase_t */
    uint8_t  error;           /* pb_upd_err_t of the last failed run */
    uint8_t  attempt;         /* 1.. PB_UPD_ATTEMPTS */
    uint8_t  boards;          /* boards being updated */
    uint8_t  automatic;       /* started by itself (board found in its bootloader) */
    uint16_t done, total;     /* F4 frames acknowledged / to send */
    uint32_t rx_bytes0;       /* pb_state_t rx_bytes / rx_frames at the start */
    uint32_t rx_frames0;
} pb_update_t;

/* Per-slot jobs: own extension of power_fw (D6 -> D7, protocol doc 11),
 * offered by a board whose D3 byte 23 has PB_CAP_SLOT_JOBS. A slot with its
 * own job ignores the global settings of D4. The client keeps every slot's
 * job and sends it again whenever the board reports another one in D5 s[33]
 * (a board restarted, or this screen did). */
#define PB_CAP_SLOT_JOBS 0x01
#define PB_CAP_CYCLE     0x02        /* D6 task PB_TASK_CYCLE (power_fw 0.2.2.0 and later) */
#define PB_CAP_TARGET    0x04        /* D6 task PB_TASK_TARGET (power_fw 0.2.3.0 and later) */

/* pb_slot_t fault: reason in bits 0-3 (power_fw stage.h STG_FAULT_*) */
#define PB_FAULT_REASON(f)   ((f) & 0x0Fu)
#define PB_FAULT_COUNT(f)    (((f) >> 4) & 0x07u)
#define PB_FAULT_ACTIVE(f)   (((f) & 0x80u) != 0u)
enum { PB_FAULT_NONE = 0, PB_FAULT_OCP, PB_FAULT_OVERCURRENT, PB_FAULT_VMAX, PB_FAULT_VDYN,
       PB_FAULT_SENSE, PB_FAULT_ZERO };
#define PB_JOB_GLOBAL    0xFE        /* follow the global settings (D4) */
#define PB_JOB_NONE      0xFF        /* start nothing */

typedef struct {
    uint8_t  task;           /* PB_TASK_CHARGE, PB_TASK_DISCHARGE, PB_TASK_CYCLE, PB_TASK_TARGET,
                              * PB_JOB_NONE, PB_JOB_GLOBAL */
    uint8_t  type;           /* battery type code, 0 = auto                  */
    uint8_t  dv_mv;          /* -dV of a Ni charge, 0 = power board default  */
    uint16_t chg_mv;         /* charge target, 0 = type default (Ni: none)   */
    uint16_t cut_mv;         /* discharge cut-off, 0 = type default          */
    uint16_t chg_ma;         /* charge current                               */
    uint16_t dis_ma;         /* discharge current                            */
    uint16_t cap_mah;        /* Ni charge: capacity cut-off, 0 = type limit  */
    uint8_t  cycles;         /* Cycle: discharge/charge pairs, 1..100        */
    uint16_t rest_chg_s;     /* Cycle: rest after each charge, s             */
    uint16_t rest_dis_s;     /* Cycle: rest after each discharge, s          */
    uint16_t tgt_mv;         /* Target: the voltage the cell is brought to and kept at; sent in
                              * the charge target field of D6. Not 0 in a valid job. */
} pb_job_t;

/* Settings sent with every poll (global per board, see protocol doc 5.1) */
typedef struct {
    uint8_t  task;
    uint8_t  type;
    uint16_t current_ma;
    uint16_t budget_mw;       /* per board */
} pb_config_t;

typedef struct {
    pb_board_t  board[PB_MAX_BOARDS];
    uint8_t     board_count;
    uint32_t    frames_ok;
    uint32_t    timeouts;
    pb_update_t update;
    /* link diagnostics, shown on the update screen */
    uint32_t    rx_bytes;     /* raw bytes received */
    uint8_t     rx_tail[8];   /* the last raw bytes, oldest first */
    uint32_t    rx_frames;    /* valid frames for us, not from us */
    uint8_t     last_rx[8];   /* last of them: src, dst, len, DATA[0..4] */
} pb_state_t;

void              pb_init(void);
void              pb_set_config(const pb_config_t *cfg);
void              pb_step(void);          /* call often */
const pb_state_t *pb_state(void);
const char       *pb_phase_name(void);   /* "DISCOVER", "POLL", ... for the UI */

/* Flash the embedded image (pb_image.h) to every power board. Returns 0 if
 * the build has no image or an update is running. Running jobs stop: the
 * boards reset into their bootloader. */
int               pb_update_start(void);
int               pb_update_running(void);   /* ENTER .. CHECK */
const char       *pb_update_phase_name(uint8_t phase);
const char       *pb_update_error_name(uint8_t error);

/* Per-slot jobs, g = global slot (board * 8 + slot) */
int  pb_job_supported(int g);                    /* board online, runs power_fw, slot seen */
int  pb_cycle_supported(int g);                  /* pb_job_supported, and the board has the cycle job */
int  pb_target_supported(int g);                 /* pb_job_supported, and the board has the target job */
int  pb_job_get(int g, pb_job_t *out);           /* 1 if the slot has its own job (not PB_JOB_GLOBAL) */
/* Sends the job; the slot's running job stops and the new one starts (after
 * 0.5 s with a battery in). Returns 0 if the slot's board cannot take it. */
int  pb_job_start(int g, const pb_job_t *job);
/* The same with the start flag as asked. Without it (start = 0) the board
 * stores the job: what the slot runs now takes the new currents at once (same
 * task and type) and keeps its other values; the new ones apply to the slot's
 * next job (protocol doc 11.1). */
int  pb_job_set(int g, const pb_job_t *job, int start);
/* The job every slot gets that this screen knows nothing about yet (after a
 * screen restart, or a board that shows up later), instead of "follow D4".
 * Sent without the start flag. NULL: none (follow D4). Used while slots are
 * linked. */
void pb_set_link_job(const pb_job_t *job);
int  pb_job_rejected(int g);                     /* the board refused the last job (out of range) */

#endif
