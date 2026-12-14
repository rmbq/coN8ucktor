/*
 * slave_measure.h - measurement math of the N Series power board, copied from
 * NXSLAVEP 1.2.0.7 (see docs/measurement_and_control.md for sources).
 * Header-only, no driver dependency. Raw values are 12-bit ADC averages.
 */
#ifndef SLAVE_MEASURE_H
#define SLAVE_MEASURE_H

#include <stdint.h>
#include <stdlib.h>

#define SM_VREF_MV        3300      /* AVDD, ADC reference */
#define SM_Q14_ONE        0x4000    /* calibration gain 1.0 */

/* Mux positions on AIN3 (PA3) */
#define SM_AUX_NTC0       0
#define SM_AUX_NTC4       4
#define SM_AUX_VIN        6

/* ---- Exponential filter with step reset (Filter_Update) ----------------- */
typedef struct { int32_t acc; int32_t jump; int32_t last; uint8_t shift; } sm_filt_t;

static inline void sm_filt_init(sm_filt_t *f, uint8_t shift, int32_t jump)
{
    f->acc = 0; f->last = 0; f->shift = shift; f->jump = jump;
}

static inline void sm_filt_update(sm_filt_t *f, int32_t x)
{
    int32_t avg = f->acc >> f->shift;
    if (abs(x - avg) > f->jump) f->acc = x << f->shift;
    else                        f->acc = f->acc - (f->acc >> f->shift) + x;
    f->last = x << f->shift;
}

static inline int32_t sm_filt_value(const sm_filt_t *f) { return f->acc >> f->shift; }

/* Vendor filter settings per slot */
#define SM_FILT_V_FAST_SHIFT  2
#define SM_FILT_V_SLOW_SHIFT  4
#define SM_FILT_V_JUMP        50
#define SM_FILT_I_SHIFT       3
#define SM_FILT_I_JUMP        100

/* ---- Battery voltage: 4:1 divider (Adc_ChannelVoltage) ---------------- */
static inline uint32_t sm_vbat_mv(const sm_filt_t *f, uint16_t gainV_q14)
{
    uint64_t v = (uint64_t)SM_VREF_MV * (uint32_t)f->acc * 40u / 10u / (1u << f->shift);
    v >>= 12;
    return (uint32_t)((v * gainV_q14) >> 14);
}

/* ---- Battery current, signed, + = charge (Adc_ChannelDischargeCurrent) --
 * zero = filter value captured with both stages off. 1 count = 0.7896 mA.
 * Shunt 1R00 (1 ohm) per slot, amplifier gain 1.0204: ADC sees 1.0204 mV/mA. */
static inline int32_t sm_ibat_ma(const sm_filt_t *f, int16_t zero, uint16_t gainI_q14)
{
    int64_t d = (int64_t)(sm_filt_value(f) - zero) * SM_VREF_MV;
    d = d * 98 / 4096 / 100;
    return (int32_t)(d * gainI_q14 / 16384);
}

/* ---- Input voltage: 4.3:1 divider, mux position 6 on AIN3 --------------- */
static inline uint32_t sm_vin_mv(uint16_t raw)
{
    return (uint32_t)(((uint32_t)SM_VREF_MV * raw * 43u) >> 12) / 10u;
}

/* ---- NTC (Ntc_AdcToCelsius): returns degC, -20..100, 120 if beyond ----- */
static inline int sm_ntc_celsius(uint16_t raw12)
{
    static const uint8_t t[121] = {
        234,232,231,230,228,227,225,223,222,220,218,216,215,213,211,208,206,204,202,199,
        197,195,192,190,187,185,182,179,177,174,171,168,165,163,160,157,154,151,148,145,
        142,139,136,134,131,128,125,122,119,117,114,111,109,106,103,101, 98, 96, 93, 91,
         89, 86, 84, 82, 80, 78, 75, 73, 71, 69, 68, 66, 64, 62, 60, 59, 57, 55, 54, 52,
         51, 49, 48, 47, 45, 44, 43, 42, 41, 39, 38, 37, 36, 35, 34, 33, 32, 31, 30, 30,
         29, 28, 27, 27, 26, 25, 24, 24, 23, 22, 22, 21, 21, 20, 20, 19, 19, 18, 18, 17,
         17 };
    uint8_t v = (uint8_t)((raw12 & 0xFFFu) >> 4);
    for (int i = 0; i < 121; i++)
        if (t[i] <= v) return i - 20;
    return 120;
}

/* NTC sensor used for a slot (PowerStage_ReadHw); sensor 4 = board/second */
static inline unsigned sm_slot_ntc(unsigned slot) { return 3u - (slot >> 1); }

/* ---- Internal resistance (charge pause, state 5) ------------------------ */
static inline uint32_t sm_rint_mohm(uint32_t v_load_mv, uint32_t v_rest_mv, int32_t i_load_ma)
{
    if (i_load_ma <= 0 || v_rest_mv >= v_load_mv) return 0;
    return (v_load_mv - v_rest_mv) * 1000u / (uint32_t)i_load_ma;
}

/* ---- Regulation steps (PowerHw_RegulateCharge / state 7 discharge) ------ */
/* Charge PWM is inverted (4800 = off): returns the new duty. */
static inline int32_t sm_charge_step(int32_t duty, int32_t duty_min, int32_t i_meas_ma, int32_t i_target_ma)
{
    int32_t err = (i_meas_ma - i_target_ma) / 2;
    if (err > 300) err = 300;
    if (err < -20) err = -20;
    if (err > 5 || err < -5) {
        duty += err;
        if (duty < duty_min) duty = duty_min;
    }
    return duty;
}

/* Discharge PWM (0 = off): i_meas is negative while discharging. */
static inline int32_t sm_discharge_step(int32_t duty, int32_t i_meas_ma, int32_t i_target_ma, int32_t vbat_mv)
{
    if (vbat_mv <= 0) return duty;
    duty += ((i_meas_ma + i_target_ma) * 4800 / vbat_mv) / 10;
    if (duty < 0) duty = 0;
    if (duty > 4800) duty = 4800;
    return duty;
}

#endif /* SLAVE_MEASURE_H */
