/*
 * config.h - every threshold, limit and timing of the power board
 * application in one place.
 *
 * Source tags in the comments:
 *   [V fn addr]  vendor value, NXSLAVEP 1.2.0.7 (function and address, the
 *                value as shown in the decompile)
 *   [doc s]      docs/power_board_protocol.md or docs/measurement_and_control.md
 *                section s
 *   [own]        own choice, not from the vendor code
 *   [open]       vendor value could not be confirmed, a safe value is used
 *
 * All times in ms, voltages in mV, currents in mA, power in mW, temperatures
 * in degrees C. Change values here only.
 */
#ifndef CONFIG_H
#define CONFIG_H

/* ======================================================================== */
/* Chemistry table: ONE editable table. Columns of one row:                 */
/*   charge   charge target (CV level)                                      */
/*   cutoff   discharge cut-off                                             */
/*   pre      below this voltage a charge starts with the pre-charge current*/
/*   caps     capacity limit table, 4 values in mAh                         */
/*   algo     CHEM_ALGO_CCCV, CHEM_ALGO_NI or CHEM_ALGO_AUTO                */
/*   fam      CHEM_FAM_LI or CHEM_FAM_NI                                    */
/*   nom      nominal cell voltage                                          */
/*   ocv_c    open-circuit voltage at 0,10..100 % while charging            */
/*   ocv_d    the same for the discharge state of charge estimate           */
/* Rows are the battery type codes 0..9 of docs/power_board_protocol.md 5.4.*/
/* To charge NiMH to 1.5 V and stop a discharge at 1.0 V, change the three  */
/* NiMH rows (types 6..9) in the charge and cutoff columns.                 */
/* [V Chem_GetMaxVoltage 0x52F0 -> flash 0x53E8, Chem_GetCutoffVoltage      */
/*  0x5300 -> 0x53FC, Chem_GetCurrentStep 0x52D4 -> 0x5398, curves 0x5410   */
/*  read from the firmware image; pre = cutoff as in Channel_BeginCharge /   */
/*  Charge_Setup 0x4DC0]; nom is [own].                                     */
/* ======================================================================== */
#define CHEM_ALGO_CCCV  0
#define CHEM_ALGO_NI    1
#define CHEM_ALGO_AUTO  2
#define CHEM_FAM_LI     0
#define CHEM_FAM_NI     1

#define CFG_CHEM_ROWS \
 /* 0 Auto (acts as Li until detected) */ \
 { 4200, 2900, 2900, {  500, 1000, 3000, 4000 }, CHEM_ALGO_AUTO, CHEM_FAM_LI, 3700, \
   { 0,0,0,0,0,0,0,0,0,0,0 }, { 0,0,0,0,0,0,0,0,0,0,0 } }, \
 /* 1 LiHv */ \
 { 4350, 3300, 3300, { 1000, 2000, 4000, 6000 }, CHEM_ALGO_CCCV, CHEM_FAM_LI, 3800, \
   { 3300,3775,3840,3890,3920,3950,3990,4050,4120,4200,4300 }, \
   { 3300,3775,3840,3890,3920,3950,3990,4050,4120,4200,4300 } }, \
 /* 2 Li-Ion */ \
 { 4200, 3100, 3100, { 1000, 2000, 4000, 6000 }, CHEM_ALGO_CCCV, CHEM_FAM_LI, 3700, \
   { 3200,3675,3740,3790,3820,3850,3890,3950,4020,4100,4190 }, \
   { 3200,3675,3740,3790,3820,3850,3890,3950,4020,4100,4190 } }, \
 /* 3 LiFePO4 */ \
 { 3650, 2900, 2900, { 1000, 1500, 2500, 4000 }, CHEM_ALGO_CCCV, CHEM_FAM_LI, 3200, \
   { 3000,3200,3260,3290,3300,3310,3330,3340,3350,3390,3600 }, \
   { 3000,3200,3260,3290,3300,3310,3330,3340,3350,3390,3600 } }, \
 /* 4 Li (internal, chosen by auto detect) */ \
 { 4200, 2900, 2900, { 1000, 1500, 2500, 4000 }, CHEM_ALGO_CCCV, CHEM_FAM_LI, 3700, \
   { 3200,3675,3740,3790,3820,3850,3890,3950,4020,4100,4190 }, \
   { 3200,3675,3740,3790,3820,3850,3890,3950,4020,4100,4190 } }, \
 /* 5 NiZn */ \
 { 1900, 1300, 1300, { 1500, 3500, 5000, 6000 }, CHEM_ALGO_CCCV, CHEM_FAM_NI, 1650, \
   { 1300,1400,1450,1500,1550,1600,1650,1680,1720,1750,1850 }, \
   { 1300,1400,1450,1500,1550,1600,1650,1680,1720,1750,1850 } }, \
 /* 6 Ni (internal, chosen by auto detect) */ \
 { 1680,  900,  900, {  150,  400, 1000, 1500 }, CHEM_ALGO_NI, CHEM_FAM_NI, 1200, \
   { 1200,1300,1320,1340,1360,1380,1400,1420,1440,1460,1480 }, \
   {  900, 950,1000,1050,1100,1150,1200,1250,1300,1350,1400 } }, \
 /* 7 Eneloop */ \
 { 1550,  900,  900, { 2000, 3000, 5000, 6000 }, CHEM_ALGO_NI, CHEM_FAM_NI, 1200, \
   { 1200,1300,1320,1340,1360,1380,1400,1420,1440,1460,1480 }, \
   {  900, 950,1000,1050,1100,1150,1200,1250,1300,1350,1400 } }, \
 /* 8 NiCd */ \
 { 1550,  900,  900, { 1500, 3000, 5000, 6000 }, CHEM_ALGO_NI, CHEM_FAM_NI, 1200, \
   { 1200,1300,1320,1340,1360,1380,1400,1420,1440,1460,1480 }, \
   {  900, 950,1000,1050,1100,1150,1200,1250,1300,1350,1400 } }, \
 /* 9 NiMH */ \
 { 1550,  900,  900, { 1500, 3000, 5000, 6000 }, CHEM_ALGO_NI, CHEM_FAM_NI, 1200, \
   { 1200,1300,1320,1340,1360,1380,1400,1420,1440,1460,1480 }, \
   {  900, 950,1000,1050,1100,1150,1200,1250,1300,1350,1400 } }

/* Which of the 4 capacity limit values is used: the stock firmware passes the
 * battery state (1 = present) as the index. [V Charge_CCCV 0x4718, Charge_Algorithm
 * 0x4B98: Chem_GetCurrentStep(type, PowerStage_BatteryState)] */
#define CFG_CAP_LIMIT_INDEX        1u
/* Capacity limit factor in percent of the table value. Li charge: 1.5 x
 * [V Charge_CCCV 0x4718 "* 3 / 2", doc 5.6]. Ni charge: 1.0 x, no factor in
 * the decompile of Charge_Algorithm 0x4B98 (the doc says 1.5 for both; the
 * lower value is used, earlier stop). */
#define CFG_CAP_FACTOR_LI_PCT      150
#define CFG_CAP_FACTOR_NI_PCT      100

/* ======================================================================== */
/* Scheduling                                                               */
/* ======================================================================== */
#define CFG_STAGE_TICK_MS          10     /* [V main 0x8F68 PowerHw_Task10ms(10)] */
#define CFG_JOB_TICK_MS            100    /* [V main 0x8F68 ChannelGroup_Process100ms(100)] */
#define CFG_MEASURE_TIMEOUT_MS     100    /* [own] no ADC block this long: all stages off */
#define CFG_LINK_TIMEOUT_MS        10000  /* [own] no D4 this long: jobs aborted, stages off.
                                           * The stock board has no such timeout. */
#define CFG_CHAIN_OUT_DELAY_MS     50     /* [V HostLink_HandleFrame 0xB304 busy wait 0x32] */

/* ======================================================================== */
/* Measurement                                                              */
/* ======================================================================== */
#define CFG_ZERO_DEFAULT           1530   /* [measured] current zero until captured. Not mid scale (2048,
                                           * as assumed from the docs): the first board read 1507..1539
                                           * counts on all 8 slots with every stage off. The stock
                                           * firmware takes any captured zero without a check. */
#define CFG_ZERO_MAX_DEV           300    /* [own] a captured zero further than this from
                                           * CFG_ZERO_DEFAULT is rejected (counts) */
#define CFG_ZERO_OFF_MS            50     /* [V PowerHw_ChannelStateMachine state 5: filter
                                           * valid after 0x32 ms off] */

/* Slot voltage sense point. PA6 high moves the sense of every slot to the
 * cell side of the series element after the charge stage (measured on the
 * first board, 2026-12-18, NiMH cell at 1417 mV on a meter):
 *   PA6 low:  the sense sits on the stage side, about one diode drop high
 *             (618 mV at 13 mA, more with current), and with the stage off
 *             it decays to 0 V (time constant about 0.55 s): no rest reading.
 *   PA6 high: 1411 mV with the stage off, steady within 10 ms; 1408..1411 mV
 *             under the 13 mA hold trickle; no offset. The charge current
 *             path is unchanged (same current with PA6 high or low).
 * Under 1 A the PA6-high reading was 1620 mV against 1460 mV on the cell:
 * the drop across the slot contacts and wiring (about 0.16 ohm), which the
 * rest pause and CFG_VCORR_R_MAX_MOHM deal with.
 * The vendor sets PA6 high only in self-test and factory calibration
 * (docs/hardware.md). 1: PA6 high from start-up; 0: the old stage-side sense
 * with CFG_CAL_V_OFFSET_MV on erased boards. */
#ifndef CFG_SENSE_PA6
#define CFG_SENSE_PA6              1
#endif

/* Fixed calibration for a board whose factory block at 0xFC00 was erased
 * (env:power_nobl sets CFG_CAL_FIXED). The flash block is then never read:
 * the gains stay 1.0 and a per-slot offset is subtracted from the slot
 * voltage instead.
 * Measured on the first board (2026-12-18), slots idle under the hold trickle,
 * two NiMH cells at 1386 and 1281 mV (DMM): every slot read 604..635 mV high,
 * the same on both cells (slope about 1.0), so the error is an offset, not a
 * gain. It is about one diode drop: the slot voltage sense seems to sit on the
 * stage side of a diode (it reads 0 V with both stages off, docs/TODO.md).
 * A diode drop grows with current and falls with temperature, so under the
 * charge current the corrected voltage reads high (a charge ends early, the
 * safe side) and is exact again as the current tapers to the trickle.
 * Values: mean of (reading - DMM) of the two cells, slots 1..8. */
#define CFG_CAL_V_OFFSET_MV        { 618, 605, 610, 605, 622, 614, 609, 607 }

/* ======================================================================== */
/* Stage: battery detection, soft start, regulation                         */
/* ======================================================================== */
#define CFG_WAIT_MS                51     /* [V state 1: 0x33] off before probing */
#define CFG_PROBE_START_CMP        3000   /* [V state 1: DAT_00005a5c 0xBB8] vendor probe start; NOT used, see CFG_PROBE_HEADROOM_MV */
#define CFG_PROBE_HEADROOM_MV      600    /* [own] probe and run start: open-circuit drive = cell voltage + this */
#define CFG_PROBE_FAST_STEP        10     /* probe step per tick while no current flows, as the vendor. 30 (own)
                                           * overshot the unloaded output to about 10 V on the first board */
#define CFG_PROBE_FLOOR_CMP        2500   /* [V state 2: DAT_00005a68 0x9C4] most drive while probing */
#define CFG_PROBE_STEP             10     /* [V state 2: DAT_00005a60 0xFFF6] more drive per tick */
#define CFG_PROBE_NOBAT_MV         4501   /* [V state 2: DAT_00005a64 0x1195] output above: no battery */
#define CFG_PROBE_WINDOW_MV        101    /* [V state 2: 0x1195 - 0x65] 4400..4500: undecided */
#define CFG_PROBE_MIN_MA           51     /* [V state 2: 0x33] current that proves a battery */
#define CFG_PROBE_CONFIRM_MS       51     /* [V state 2: 0x33] */
#define CFG_PROBE_MAX_MA           1200   /* [own] back off the drive above this while probing */
#define CFG_PROBE_BACKOFF          60     /* [own] compare counts added per tick above that */
#define CFG_PROBE_TIMEOUT_MS       6000   /* [own] probing without a result counts as no battery. The probe starts
                                           * from about 0.6 V (the slot reads 0 with the stage off) at the stock step:
                                           * a 4.2 V cell takes about 3 s at 5.5 V input */
#define CFG_NOBAT_COOLDOWN_MS      100    /* [V state 3: 0x65] stage off after a probe pulse */
#define CFG_NOBAT_REPROBE_MS       2000   /* [own] with the cell-side sense an empty slot reads 0 within about
                                           * 100 ms of the pulse: probe it again only after this long ... */
#define CFG_NOBAT_EMPTY_MV         300    /* [own] ... or at once when it reads a steady cell voltage: at least
                                           * this, ... */
#define CFG_NOBAT_STEADY_MV        10     /* [own] ... changing by at most this ... */
#define CFG_NOBAT_STEADY_MS        100    /* [own] ... over this (an empty output keeps decaying) */
#define CFG_PROBE_LOSS_MAX_MV      6000   /* [own] stage shortfall learned at a find: plausible below this */
#define CFG_PROBE_LOSS_MARGIN_MV   300    /* [own] the next probe starts this far below the learned no-current point */

/* Hold: a found battery stays under a light drive [V state 3, present flag 1]; the slot voltage
 * sense reads nothing with both stages off (first board). Stock removal: the voltage reaches
 * CFG_PROBE_NOBAT_MV for CFG_PROBE_CONFIRM_MS. Own: the drive is trimmed to a trickle, and a pulled
 * battery (no current, voltage rising) is seen within a fraction of a second. */
#define CFG_HOLD_OFF_MS            101    /* [V state 3: 0x65] stage off after the find, then the drive is held */
#define CFG_HOLD_I_MIN_MA          5      /* [own] trickle band: less adds drive (a pulled battery takes none) */
#define CFG_HOLD_I_MAX_MA          30     /* [own] more backs off by CFG_PROBE_BACKOFF */
#define CFG_HOLD_STEP              2      /* [own] compare counts per 10 ms trim step (about 5 mV at 12 V) */
#define CFG_HOLD_RISE_MV           30     /* [own] backs off when the voltage rose this far above the find, so a
                                           * held battery is not charged up */
#define CFG_HOLD_REMOVE_MV         300    /* [own] removed: this far above the find with no current ... */
#define CFG_HOLD_REMOVE_MS         50     /* [own] ... for this long */

/* Rest pause while a job runs [V PowerHw_ChannelStateMachine states 4 and 5: stage off, then the rest
 * voltage after 100 ms, every 1.5 s]. With the cell-side sense (CFG_SENSE_PA6) the reading settles
 * within 10 ms, so the pause is shorter than the vendor's: the rest voltage comes from the
 * last CFG_REST_N ticks of CFG_REST_PAUSE_MS with both stages off. It is handed to the job layer, which
 * makes its decisions on it (CV steps, -dV, discharge taper), every CFG_SAMPLE_MS. Without
 * CFG_SENSE_PA6 there is no pause and the slow-filtered loaded voltage is used instead. */
#define CFG_SAMPLE_MS              5000   /* [own] vendor 1500 */
#define CFG_REST_PAUSE_MS          50     /* [own] stage off this long (vendor 100). The readings are tick means
                                           * (measure_v_tick_mv16), so the first tick after the stage goes off
                                           * holds the settling: the CFG_REST_N readings cover 10..40 ms */
#define CFG_REST_FIRST_MS          2000   /* [own] first pause this long after a run starts: R_int early */
#define CFG_REST_JUMP_MV           300    /* [own] rest voltage this far from the last one: the slot is open */
#define CFG_REST_DRIFT_MV          100    /* [own] no two of the CFG_REST_N readings within this: still moving,
                                           * the slot is open. A cell settles within 10 ms; an open output
                                           * decays through the rest voltage of a Ni cell at several 100 mV per
                                           * tick. The closest pair is used so that one bad reading cannot make
                                           * a cell look open: with the old test (the two last readings at most
                                           * 50 mV apart) slot 7 of the first board read 1334 and 1276 mV on a
                                           * NiMH cell at rest around 1300 mV, and the charge ended as removed */
#define CFG_REST_N                 3      /* [own] readings at the end of the pause (the code takes a median of 3) */
/* Rest voltage [own]: the mean of the CFG_REST_N tick means when they agree within this, else their
 * median. Before, it was the median of three single ADC blocks (5 readings each, truncated to whole
 * counts of 3.2 mV): on the first board it scattered by several mV from one pause to the next, and a
 * Ni charge with a -dV of 4 mV ended on that scatter with the cell half full. */
#define CFG_REST_AGREE_MV          15
/* Tick mean of the slot voltage (measure.c): at most this many raw readings are summed between two
 * latches, which keeps the sums in 32 bits. */
#define CFG_V_ACC_MAX              4096u
/* Loaded voltage: median of the last three readings before the filters, so a single bad reading
 * does not reach the ceilings (measure.c). 0: the vendor path, every reading goes to the filters. */
#ifndef CFG_V_DESPIKE
#define CFG_V_DESPIKE              1
#endif
#define CFG_REST_SETTLE_MS         50     /* [own] after the pause: no regulation step, sense or removal test */
/* Internal resistance [own]: at every rest pause, R = (V_loaded - V_rest) / I from the last loaded
 * tick before the pause. It includes the slot contacts and wiring, as a tester's DC resistance does.
 * Without CFG_SENSE_PA6: once per start, between the hold point and the run current (rint_measure). */
#define CFG_RINT_MIN_I_MA          100    /* smaller current: no result */
#define CFG_RINT_BAND_PCT          10     /* run current within this % of the target ... */
#define CFG_RINT_BAND_MIN_MA       20     /* ... or this many mA ... */
#define CFG_RINT_STABLE_MS         1000   /* ... for this long: measure */
#define CFG_RINT_MIN_DI_MA         100    /* smaller current step: no result */
#define CFG_RINT_TIMEOUT_MS        15000  /* no stable current by then: no result for this start */
/* Live voltage for the static ceiling [own]: the loaded reading minus I x R, R the R_int of the last
 * pause capped at this, so the contact drop does not trip the ceiling at high current. The cap keeps a
 * wrong R_int from hiding a real over-voltage. It covers the 0.3..0.6 ohm of cell plus slot contacts
 * measured on the first board: with the old 200 the uncorrected part of the contact drop lifted a
 * nearly full NiMH cell at 1.5 A to within 100 mV of the ceiling, and noise faulted the slot. The cell
 * itself stays guarded by the checks on the rest voltage (Ni voltage stop, overvoltage end). */
#define CFG_VCORR_R_MAX_MOHM       600
#define CFG_RUN_HOLDOFF_MS         100    /* [V state 7: 0x64] no regulation or removal test before */

/* Soft start: the first compare is computed from the measured cell voltage so that the open-circuit
 * drive is only CFG_PROBE_HEADROOM_MV above it (the vendor starts open loop at compare 3000 = 37.5 %). */
#define CFG_CHG_ERR_DIV            2      /* [V RegulateCharge 0x5724] (I - target) / 2 */
#define CFG_CHG_ERR_MAX            300    /* [V RegulateCharge: 0x12D] */
#define CFG_CHG_ERR_MIN            (-20)  /* [V RegulateCharge: -0x14] */
#define CFG_CHG_DEADBAND           1      /* [own] no step while |err| <= this, so |I - target| < 4 mA. The vendor
                                           * uses 5 [V RegulateCharge: 10 < err + 5]: the current then settles
                                           * anywhere within about 11 mA of the target, and 200 mA shows as 0.19 A */
#define CFG_CHG_CMP_MIN_INIT       800    /* [V state 4: 0x320] lowest compare (most drive) */
#define CFG_CHG_CMP_MIN_ABS        400    /* [own] never below this, whatever the foldback does */
#define CFG_FB_PEAK_MIN_MA         400    /* [V RegulateCharge: 400 < peak] */
#define CFG_FB_PEAK_PCT            50     /* [V RegulateCharge: peak * 5 / 10] */
#define CFG_FB_HITS                3      /* [own] low steps in a row (vendor: 2, counted since the last peak,
                                           * not in a row [V RegulateCharge: 1 < counter]). The current
                                           * reading has single-tick dips (first board, slot 2) */
#define CFG_FB_RELAX_MS            1000   /* [own] a foldback limit holding the current this long below the
                                           * target ... */
#define CFG_FB_RELAX_STEP          50     /* ... is lowered by this (more drive), down to CFG_CHG_CMP_MIN_INIT */
#define CFG_FB_RELAX_MARGIN_MA     20     /* "below the target": by more than this */
#define CFG_FB_CMP_STEP            10     /* [V RegulateCharge: + 10] */
#define CFG_FB_CMP_MAX             2000   /* [V RegulateCharge: DAT_000057e4 0x7D1 - 1] */
#define CFG_FB_RESTART_CMP         3000   /* [V RegulateCharge: DAT_000057e8 0xBB8] peak memory reset value only;
                                           * the restart drive itself uses the soft start rule [own] */

#define CFG_DIS_START_CMP          0      /* [own] the vendor caps the start at 450 (state 4: 0x1C2) */
#define CFG_DIS_CMP_MAX            4800   /* [V PowerHw_SetDischargePwm clamp] */
#define CFG_DIS_STEP_MAX           150    /* [own] largest compare change per 10 ms tick */

#define CFG_REMOVE_CHG_I_MA        29     /* [V state 7: 0x1D] */
#define CFG_REMOVE_CHG_V_MV        4401   /* [V state 7: DAT_00005d34 0x1131] */
#define CFG_REMOVE_DIS_I_MA        29     /* [V state 7: -0x1D] */
#define CFG_REMOVE_DIS_V_MV        599    /* [V state 7: 599 < V] */
#define CFG_REMOVE_MS              101    /* [V state 7: 0x65] */

/* ADC range around the zero (about 1530): (4095 - 1530) * 0.7896 = about 2025 mA charge, 1530 * 0.7896 =
 * about 1208 mA discharge, so all limits sit below that. */
#define CFG_I_ABS_MAX_MA           1580   /* [own] measured current above this: slot fault (software trip) */
#define CFG_ADC_SAT_HI             4085   /* [own] raw current at or above: saturated, counts as over-current */
#define CFG_ADC_SAT_LO             10     /* [own] raw current at or below: saturated, over-current */
#define CFG_OCP_RAW_MAX            4085   /* [own] upper limit of the fast trip window */
/* The trip window is computed in CALIBRATED mA (raw counts divided by gainI, which may be off by 20 %).
 * If the window top cannot fit below CFG_OCP_RAW_MAX for a slot, the slot's maximum charge current is
 * lowered to what fits: the top counts as calibrated mA / CFG_OCP_HEADROOM_PCT. */
#define CFG_OCP_CHG_MA             1650   /* [own] fast trip window, charge side (calibrated mA) */
#define CFG_OCP_DIS_MA             1300   /* [own] fast trip window, discharge side (calibrated mA) */
#define CFG_OCP_HEADROOM_PCT       112    /* [own] trip level must be at least this % of the allowed charge current */
/* Voltage ceilings [own]. Dynamic: the fast-filtered loaded voltage may exceed the last rest voltage by
 * base + I * max(mult * R_int, rmin). Static backstop: charge target of the type + margin. */
#define CFG_CEIL_BASE_MV           150
#define CFG_CEIL_RMULT             2
#define CFG_CEIL_RMIN_MOHM         250    /* lower bound of the R_int term */
#define CFG_CEIL_R_UNKNOWN_MOHM    1000   /* [own] used until R_int is measured: cell plus slot contacts read
                                           * 0.3..0.6 ohm on the first board, and a run start right after an
                                           * insertion faulted with the old 250 */
#define CFG_CEIL_TICKS             3      /* 10 ms ticks above the dynamic ceiling before the slot faults */
#define CFG_VMAX_LI_MARGIN_MV      500    /* static backstop above the target, Li types */
#define CFG_VMAX_NI_MARGIN_MV      300    /* static backstop above the target, Ni types and NiZn */
#define CFG_VMAX_DEFAULT_MV        4700   /* ceiling when the job has not set one */
#define CFG_CEIL_SOFT_MV           100    /* the job cuts the current 5 % per tick above the static ceiling minus this */
#define CFG_CEIL_SOFT_PCT          95
#define CFG_CEIL_SOFT_TICKS        2      /* [own] job ticks in a row above it before each cut (a spike lasts one) */
#define CFG_VMAX_TICKS             2      /* [own] ticks above the ceiling before the slot faults */
#define CFG_SENSE_I_MA             10     /* [own] |I| below this with the drive high: current sense broken or open */
#define CFG_SENSE_MS               1000   /* [own] ... for this long: slot fault */
#define CFG_SENSE_CMP_DROP         400    /* [own] charge drive is held at the start compare minus this while |I| < CFG_SENSE_I_MA */
#define CFG_SENSE_DIS_DUTY         600    /* [own] same for the discharge duty */
#define CFG_NTC_OPEN_RAW           4080   /* [own] NTC raw at or above: open sensor, no charge or discharge on its slots */
#define CFG_TRIP_COOLDOWN_MS       10000  /* [own] slot stays off after a fast trip */
#define CFG_TRIP_LATCH_COUNT       3      /* [own] consecutive trips: the slot stays off for CFG_TRIP_LATCH_MS */
#define CFG_TRIP_LATCH_MS          60000  /* [own] (removal cannot be seen with the stage off) */

/* ======================================================================== */
/* Input voltage                                                            */
/* ======================================================================== */
#define CFG_VIN_MIN_MV             4500   /* [V PowerHw_Task10ms: DAT_00005f1c 0x1194] everything off below */
#define CFG_VIN_SAG_MV             1000   /* [V PowerHw_Task10ms: reference - 1000] */
#define CFG_VIN_UV_TICKS           2      /* [V PowerHw_Task10ms: counter must reach 2] */
#define CFG_VIN_TRIP_MARGIN_MV     400    /* [V PowerHw_Task10ms: Vin - 400 armed in 0x200000BA] */
#define CFG_VIN_TRIP_REF_MAX_MV    6000   /* [V PowerHw_Task10ms: DAT_00005f2c 0x1770] armed only below this reference */
#define CFG_VIN_TRACK_DIV          64     /* [own] the fast trip level follows a slow average of Vin (ticks), so only a quick collapse trips it */
#define CFG_UV_OFF_MS              1000   /* [own] main power stays off this long after an under-voltage event */
#define CFG_UV_DISARM_MS           2000   /* [own] fast trip disarmed this long after main power returns */
#define CFG_UV_CAP_HOLD_MS         60000  /* [own] reduced budget after an event is released after this
                                           * (the stock firmware keeps it until reset). Power-on raises an
                                           * event with nothing charging, so the cap is 285 mW (about 0.1 A
                                           * on one Ni cell): keep the hold short */

/* ======================================================================== */
/* Job: settings, start, limits                                             */
/* ======================================================================== */
#define CFG_AUTOSTART_MS           500    /* [V Channel_AutoStartCheck 0x3DD4: 500 < timer, doc 5.1] */
#define CFG_I_START_MA             100    /* [V Channel_Start: BeginCharge(..., 100)] */
#define CFG_I_MIN_MA               100    /* [V Channel_SetChargeCurrent 0x49A8: floor 100] */
#define CFG_I_CHG_MAX_MA           1500   /* [V Charge_LimitByPower: DAT_0000467c 0x5DC, doc 8] */
#define CFG_I_DIS_MAX_MA           1000   /* [V Discharge_ComputeLimits: DAT_00004ec8 0x3E9 - 1, doc 8] */
#define CFG_I_RAMP_MA              100    /* [own] current + 100 per job tick (100 ms): full current in about
                                           * 1.5 s. Stock: + 10 per step [V Charge_CCCV, doc 8], about 15 s */
#define CFG_REST_MS                10000  /* [V Channel_ChargeDischargeStep: DAT_00004364 0x2710] rest between phases */
#define CFG_METER_PCT              97     /* [V Meter_Integrate 0x3CF2: * 0x61 / 100] */
#define CFG_METER_DIV              3600000u /* [V Meter_Integrate: 0x36EE80] mA*ms per mAh */
#define CFG_RINT_FIRST_MS          5001   /* [V Channel_UpdateSafetyTimer 0x45B4: 0x1389] first R_int reported after */
#define CFG_RINT_BOARD_MOHM        160    /* [own] slot contacts and wiring in the raw R_int, board mounted in
                                           * its chassis: slot 1 read 220..228 mOhm raw at 1 A with a cell of about
                                           * 60 mOhm (meter on the cell). The bare board read 219..234 on slots
                                           * 1..3 with weaker clip pressure, and a badly seated cell adds up to
                                           * about 65. Subtracted from the reported R_int only */
#define CFG_RINT_AVG_DIV           4      /* [own] reported R_int: filter step 1/4 per rest pause (CFG_SAMPLE_MS) */
#define CFG_SOC_MIN                1      /* [V Channel_ChargeStep 0x3F24] reported SoC while running */
#define CFG_SOC_MAX                99

/* ---- Li CC/CV ---- [V Charge_CCCV 0x4718] */
#define CFG_CV_ENTER_MS            10     /* at the target: CV mode at the next tick. Own: stock 5 s (0x1389) on the rest
                                           * voltage; on the loaded voltage the current must start falling at once */
#define CFG_CV_STEP_FAST_PCT       15     /* limit - 15 % when above target + 10 mV */
#define CFG_CV_STEP_FAST_MIN_MA    100
#define CFG_CV_STEP_SLOW_PCT       5      /* limit - 5 % when above target */
#define CFG_CV_STEP_SLOW_MIN_MA    25     /* 0x19 */
#define CFG_CV_ABOVE_MV            10     /* 0x7C + 10 */
#define CFG_CV_END_FAST_MS         3001   /* limit at its floor, above target + 10 mV (0xBB9) */
#define CFG_CV_END_SLOW_MS         30001  /* limit at its floor, above target (0x7531) */
#define CFG_CV_END_LOW_MS          120001 /* current low, at or below target (0x1D4C1) */
#define CFG_CV_END_MIN_MA          200    /* current at or below this counts as low */
#define CFG_CV_END_RATIO           5      /* or below set current / 5 */
#define CFG_CV_GUARD_MV            30     /* [own] estimated rest voltage above target + this: limit - 5 % per tick
                                           * (needs R_int, measured once per start) */
#define CFG_OVERVOLT_MV            100    /* [own] loaded voltage this far above target: charge ends (code 1) */

/* ---- Ni charge ---- [V Charge_Algorithm 0x4B98] */
#define CFG_NI_HOLDOFF_MS          60001  /* -dV detection starts after (0xEA61) */
#define CFG_NI_DV_LOW_V_MV         1401   /* below this voltage the low rule applies (0x579) */
#define CFG_NI_DV_LOW_MV           20     /* drop below the peak, low voltage rule */
#define CFG_NI_DV_LOW_MS           60001  /* ... for this long (0xEA61) */
#define CFG_NI_DV_MV               10     /* drop below the peak, normal rule */
#define CFG_NI_DV_MS               30001  /* ... for this long (0x7531) */
#define CFG_NI_DV_AVG_N            6      /* [own] -dV and the flat test run on the mean of the last this many
                                           * rest voltages (CFG_SAMPLE_MS apart: 30 s), and the peak is the peak
                                           * of that mean. On single rest voltages the peak caught the highest
                                           * scatter, and the scatter alone then stayed more than a small -dV
                                           * (4 mV) below it for the 30 s: the charge ended early */
#define CFG_NI_DV_I_PCT            10     /* [own] commanded current moved by more than this % from the one the
                                           * mean and the peak were taken at: -dV starts over */
#define CFG_NI_DV_CUT_WAIT_MS      180000 /* [own] after a cut of more than CFG_NI_DV_I_PCT, -dV waits this long:
                                           * the rest voltage went on sinking for more than 80 s after the
                                           * current settled (first board, NiMH 2000 mAh, 1 A to 0.5 A) */
#define CFG_NI_FLAT_MIN_MV         1451   /* flat test runs above this (0x5AB) */
#define CFG_NI_FLAT_PERIOD_MS      360001 /* sample period (0x57E41) */
#define CFG_NI_FLAT_SAMPLES        10     /* ring size and minimum count */
#define CFG_NI_FLAT_DELTA_MV       5      /* newest below oldest + 5: flat */
#define CFG_NI_VMAX_MS             5001   /* at the maximum voltage this long: end (0x1389) */
#define CFG_NI_VSTOP_MV            1650   /* [own] Ni charge, slot job or D4: voltage stop (finish 1), in
                                           * place of the type's 1550 mV when that is lower. Like -dV it
                                           * is checked on the rest voltage (CFG_SENSE_PA6), or on the
                                           * slow-filtered loaded voltage without it. */
#define CFG_NI_QUARTER_DIV         4      /* [V: capacity limit >> 2] below this no low-voltage fail */
#define CFG_NI_FAIL_FINISH         8      /* finish code of that low-voltage fail */

/* ---- peak drop inside Charge_CCCV (NiZn band) ---- [V Charge_CCCV] */
#define CFG_PEAKDROP_V_LO_MV       1351   /* DAT_00004b7c 0x547 */
#define CFG_PEAKDROP_V_HI_ADD_MV   100    /* maximum voltage of type 9 + 100 */
#define CFG_PEAKDROP_MV            20     /* below the peak by */
#define CFG_PEAKDROP_MS            60001  /* for this long (0xEA61) -> finish 8 */

/* ---- charge temperature rules ---- [V Charge_CCCV / Charge_Algorithm, doc 8] */
#define CFG_T_OK_C                 50     /* below: limit + 1 mA per step */
#define CFG_T_WARM_C               56     /* from here: limit - 10 mA per step */
#define CFG_T_HOT_C                61     /* from here: limit 100 mA, timer */
#define CFG_T_STEP_MS              1001   /* 0x3E9 */
#define CFG_T_UP_MA                1
#define CFG_T_DOWN_MA              10
#define CFG_T_HOT_MS_LI            5001   /* [V Charge_CCCV 0x1389] -> finish 3 */
#define CFG_T_HOT_MS_NI            4001   /* [V Charge_Algorithm 0xFA1] -> finish 3 */

/* ---- auto chemistry ---- [V Charge_AutoChemistry 0x4A02, ChemDetect_*] */
#define CFG_AUTO_LI_MIN_MV         1900   /* DAT_00004b84 0x76C: at or above: Li */
#define CFG_AUTO_NI_MARGIN_MV      20     /* NiMH maximum + 20: between: unknown, ends at once */
#define CFG_DETECT_V_LO_MV         3500   /* DAT_000055ac, read from the image */
#define CFG_DETECT_V_HI_MV         3651   /* DAT_000055b0 */
#define CFG_DETECT_RISE_MV         150    /* 0x96 */
#define CFG_DETECT_RATIO_PCT       102    /* 0x66 */
#define CFG_AUTO_DIS_LI_TYPE       4      /* [own] discharge with type Auto: Li at or above CFG_AUTO_LI_MIN_MV ... */
#define CFG_AUTO_DIS_NI_TYPE       9      /* ... else NiMH. The stock firmware uses the cut-off of type 0 (2900 mV). */

/* ---- charge power ---- [V Charge_LimitByPower 0x45FE, Channel_ConverterEfficiency 0x4658,
 *      Channel_SetPowerBudget 0x46BA, ChannelGroup_Process100ms 0x76BC] */
#define CFG_EFF_LOW_PCT            78     /* 0x4E, below CFG_EFF_V_MV */
#define CFG_EFF_HIGH_PCT           85     /* 0x55 */
#define CFG_EFF_V_MV               2001   /* 0x7D1 */
#define CFG_PWR_EST_PCT            110    /* 0x6E output power estimate margin */
#define CFG_BUDGET_RESERVE_MW      300    /* 0xFFFFFED4 = -300 */
#define CFG_BUDGET_I_PCT           95     /* 0x5F */
#define CFG_BUDGET_DEFAULT_MW      0      /* [own] before the first D4: no budget */

/* ---- discharge ---- [V Discharge_Regulate 0x4ED4, Discharge_ComputeLimits 0x4E42,
 *      Discharge_Setup 0x5070, Channel_DischargeStep 0x4046] */
#define CFG_DIS_OVERV_PCT          120    /* maximum voltage * 12 / 10: discharge ends */
#define CFG_DIS_CUTOFF_MS          3001   /* at or below cut-off this long: taper (0xBB9) */
#define CFG_DIS_TAPER_PCT          90     /* limit * 9 / 10 per rest measurement */
#define CFG_DIS_TAPER_UP_PCT       102     /* limit * 102 / 100 when above cut-off + 5 */
#define CFG_DIS_TAPER_UP_MV        5
#define CFG_DIS_END_MA             101    /* commanded current below this ends (0x65) */
#define CFG_DIS_END_RATIO          5      /* or below set current / 5 */
#define CFG_DIS_END_HOLD_MS        600001 /* low commanded current this long: ends (0x927C1) */
#define CFG_DIS_PWR_MW             3000   /* 0xBB8 power per slot */
#define CFG_DIS_GROUP_MW           12001  /* 0x2EE1 above: share the total */
#define CFG_DIS_RES_NUM            950    /* 0x3B6 current limit = V * 950 / 1000 */
#define CFG_DIS_RES_DEN            1000   /* 0x3B6 + 0x32 */
#define CFG_DIS_UNDERLOAD_MV       400    /* [own] loaded voltage this far below cut-off ... */
#define CFG_DIS_UNDERLOAD_MS       1000   /* [own] ... this long: discharge ends */
#define CFG_DT_OK_C                53     /* [V Discharge_Regulate '5'] slot and board below: limit + 10 */
#define CFG_DT_WARM_C              56     /* '8' */
#define CFG_DT_HOT_C               66     /* 'B' */
#define CFG_DT_UP_MA               10
#define CFG_DT_UP_MS               1001   /* 0x3E9 */
#define CFG_DT_DOWN_MA             20     /* 0x14 */
#define CFG_DT_DOWN_MS             4001   /* 0xFA1 */
#define CFG_DT_HOT_MS              16001  /* 0x3E81 */

/* ---- activation cycle ---- [V Channel_CycleStep 0x4248]: D C D C D C */
#define CFG_CYCLE_PHASES           6

/* ======================================================================== */
/* Per-slot jobs (D6) [own]: what the screen may set for one slot.          */
/* Rows are the type codes 0..9: charge target min, max, discharge cut-off  */
/* min, max (mV). A charge target never goes above the type's charge column.*/
/* The Ni types (6..9) take no charge target (0, 0): they end on -dV, flat  */
/* voltage or the capacity cut-off; their type voltage stays as a backstop. */
/* Type 0 (Auto) takes no voltage values.                                   */
/* Keep in step with screen_fw/src/app/slot_job.c.                          */
/* ======================================================================== */
#define CFG_SLOT_LIMIT_ROWS \
    {    0,    0,    0,    0 }, /* 0 Auto */ \
    { 3800, 4350, 2800, 3600 }, /* 1 LiHv */ \
    { 3600, 4200, 2500, 3500 }, /* 2 Li-Ion */ \
    { 3200, 3650, 2000, 3000 }, /* 3 LiFePO4 */ \
    { 3600, 4200, 2500, 3500 }, /* 4 Li */ \
    { 1700, 1900, 1100, 1500 }, /* 5 NiZn */ \
    {    0,    0,  800, 1200 }, /* 6 Ni */ \
    {    0,    0,  800, 1200 }, /* 7 Eneloop */ \
    {    0,    0,  800, 1200 }, /* 8 NiCd */ \
    {    0,    0,  800, 1200 }  /* 9 NiMH */
#define CFG_SLOT_DV_MIN_MV         3      /* -dV of a Ni charge (normal rule, CFG_NI_DV_MV); */
#define CFG_SLOT_DV_MAX_MV         20     /* the low-voltage rule scales with it */
#define CFG_SLOT_CAP_MIN_MAH       100    /* capacity cut-off of a Ni charge; 0 = the type's */
#define CFG_SLOT_CAP_MAX_MAH       5000   /* capacity limit (finish 4) as without a slot job */
#define CFG_FINISH_CAP_SET         6      /* [own] finish code: the capacity cut-off was reached
                                           * (normal end; the stock codes do not use 6) */
#define CFG_FINISH_HIGH_V          9      /* [own] finish code: the cell's voltage at the start of a charge was
                                           * already at or above the target + CFG_OVERVOLT_MV, so nothing was
                                           * charged (wrong battery type, or a fault). A fault, not "Full".
                                           * The stock codes do not use 9. */
#define CFG_SLOT_CYCLES_MAX        100    /* cycle job (task 6): discharge/charge pairs, 1..100 */
#define CFG_SLOT_REST_MAX_S        3600   /* cycle job: each rest, 0..3600 s */
/* Target job (task 7) [own]: target voltage min, max (mV) per type code 0..9.
 * Type 0 (Auto) is refused: the target needs a known chemistry. The Ni maximum
 * stays below the rest voltage of a full cell, so a charge towards it ends.
 * Keep in step with screen_fw/src/app/slot_job.c. */
#define CFG_SLOT_TARGET_ROWS \
    {    0,    0 }, /* 0 Auto: refused */ \
    { 3300, 4350 }, /* 1 LiHv */ \
    { 3100, 4200 }, /* 2 Li-Ion */ \
    { 2900, 3650 }, /* 3 LiFePO4 */ \
    { 3100, 4200 }, /* 4 Li */ \
    { 1300, 1900 }, /* 5 NiZn */ \
    { 1000, 1400 }, /* 6 Ni */ \
    { 1000, 1400 }, /* 7 Eneloop */ \
    { 1000, 1400 }, /* 8 NiCd */ \
    { 1000, 1400 }  /* 9 NiMH */
/* Target job regulation [own]. The voltage is the rest voltage of the pauses while current flows,
 * and the reading under the stage's hold trickle (5..30 mA, minus I x R_int) while it holds: close
 * to the open-circuit voltage. The current is proportional to the distance from the target. A run
 * stops when the voltage is within CFG_TGT_BAND_MV, or has passed the target (the cell relaxes back
 * once the current stops). The hold then waits CFG_TGT_SETTLE_MS for the voltage to settle before
 * it runs again, and only when the voltage is more than CFG_TGT_RESUME_MV away. */
#define CFG_TGT_BAND_MV            5      /* run ends within this of the target */
#define CFG_TGT_RESUME_MV          15     /* hold: run again when further away than this; within it the
                                           * slot reports "at target" (state 22) ... */
#define CFG_TGT_AWAY_MV            50     /* ... until a run starts further away than this. The hold trickle
                                           * slowly charges the cell, so a cell held at its target gets a
                                           * small discharge now and then: that is still "at target" */
#define CFG_TGT_SETTLE_MS          60000  /* hold this long at least before the next run */
#define CFG_TGT_KNEE_MV            5      /* the run current is (distance - this) x CFG_TGT_MA_PER_MV*, at least
                                           * CFG_TGT_I_MIN_MA. A run stops on the rest voltage of a 40 ms pause,
                                           * which the current has pushed by I x R_polarisation; after the run the
                                           * cell relaxes back by that much. The knee keeps the current small in
                                           * the last few mV, so the relaxation stays below CFG_TGT_RESUME_MV.
                                           * Without it, a NiMH cell on the board (R_pol about 45 mOhm) stopped at
                                           * 320 mA and relaxed 15..25 mV, again and again */
#define CFG_TGT_MA_PER_MV          8      /* Li: run current per mV beyond the knee (1 A down to 130 mV) */
#define CFG_TGT_MA_PER_MV_NI       40     /* the Ni family (1 A down to 30 mV, 120 mA at 8 mV) */
#define CFG_TGT_I_MIN_MA           50     /* smallest run current */
#define CFG_CAPS                   0x07   /* D3 byte 23 (stock: 0): bit 0 = D6 per-slot jobs,
                                           * bit 1 = cycle job (D6 task 6), bit 2 = target job (D6 task 7) */

/* ======================================================================== */
/* LEDs [doc hardware 2.5, V ChannelGroup_UpdateIndicators 0x75AC]          */
/* ======================================================================== */
#define CFG_LED_RUN                3      /* both colours (yellow) while a job runs */
#define CFG_LED_DONE               2      /* green when done */
#define CFG_LED_OFF                0

/* ======================================================================== */
/* Identity                                                                 */
/* ======================================================================== */
#define CFG_VERSION_BYTES          { 0x00, 0x02, 0x03, 0x00 }   /* [own] 0.2.3.0: target job (D6 task 7); 0.2.2.0: cycle job (D6 task 6); 0.2.1.0: finish code 9 (voltage too high at start); 0.2.0.0: per-slot jobs (D6) */

#endif /* CONFIG_H */
