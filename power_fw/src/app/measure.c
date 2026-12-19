#include <string.h>
#include "config.h"
#include "hal.h"
#include "measure.h"
#include "slave_calib.h"
#include "slave_measure.h"

static sm_filt_t s_fv_fast[HAL_SLOTS];
static sm_filt_t s_fv_slow[HAL_SLOTS];
static sm_filt_t s_fi[HAL_SLOTS];
static int16_t   s_zero[HAL_SLOTS];
static uint16_t  s_raw_v[HAL_SLOTS];
static uint16_t  s_raw_aux[HAL_SLOTS];
static uint16_t  s_raw_i[HAL_SLOTS];
static uint16_t  s_vh[HAL_SLOTS][2];          /* the two raw voltages before the newest (despike) */
static uint16_t  s_v_med[HAL_SLOTS];          /* despiked raw voltage of this tick */
static uint8_t   s_vh_ok[HAL_SLOTS];
static uint16_t  s_vb[HAL_SLOTS][2];          /* the two AIN1 block sums before the newest (despike) */
static uint8_t   s_vb_ok;
static uint32_t  s_vacc[HAL_SLOTS];           /* despiked AIN1 block sums since the last tick latch */
static uint16_t  s_vacc_n;                    /* raw readings in each of them */
static uint32_t  s_vtick16[HAL_SLOTS];        /* latched mean of the last tick, mV x 16 */
static int8_t    s_temp[5];
static uint32_t  s_vin_mv;
static uint32_t  s_last_block_ms;
static scal_block_t s_cal;
static int       s_cal_ok;
static int       s_have_data;
static uint8_t   s_sat[HAL_SLOTS];
static uint8_t   s_open[5];

#if CFG_SENSE_PA6
/* PA6 high: the slot voltage is sensed on the cell side, no diode offset */
#define v_corr(n, mv) (mv)
#define v_corr16(n, mv16) (mv16)
#elif defined(CFG_CAL_FIXED)
/* Erased board: fixed per-slot offsets from config.h, 0xFC00 never read */
static const uint16_t s_v_off[HAL_SLOTS] = CFG_CAL_V_OFFSET_MV;
static uint32_t v_corr(unsigned n, uint32_t mv) { return mv > s_v_off[n] ? mv - s_v_off[n] : 0; }
static uint32_t v_corr16(unsigned n, uint32_t mv16)
{
    uint32_t o = (uint32_t)s_v_off[n] * 16u;
    return mv16 > o ? mv16 - o : 0;
}
#else
#define v_corr(n, mv) (mv)
#define v_corr16(n, mv16) (mv16)
#endif

static uint16_t med3(uint16_t a, uint16_t b, uint16_t c);

void measure_init(void)
{
    unsigned n;
    s_have_data = 0;
#ifdef CFG_CAL_FIXED
    scal_defaults(&s_cal);                       /* gains 1.0, no factory block */
    s_cal_ok = 0;
#else
    s_cal_ok = scal_load(&s_cal, hal_calib_block());
#endif
    for (n = 0; n < HAL_SLOTS; n++) {
        sm_filt_init(&s_fv_fast[n], SM_FILT_V_FAST_SHIFT, SM_FILT_V_JUMP);
        sm_filt_init(&s_fv_slow[n], SM_FILT_V_SLOW_SHIFT, SM_FILT_V_JUMP);
        sm_filt_init(&s_fi[n], SM_FILT_I_SHIFT, SM_FILT_I_JUMP);
        s_zero[n] = CFG_ZERO_DEFAULT;
        s_vh_ok[n] = 0;
        s_vacc[n] = 0;
        s_vtick16[n] = 0;
    }
    s_vb_ok = 0;
    s_vacc_n = 0;
    s_last_block_ms = hal_millis();
}

int measure_poll(void)
{
    hal_adc_block_t b;
    unsigned n;

    if (!hal_adc_read(&b)) return 0;
    for (n = 0; n < HAL_SLOTS; n++) {
        s_raw_v[n]   = b.vbat[n];
        s_raw_aux[n] = b.aux[n];
        s_raw_i[n]   = b.ibat[n];
        sm_filt_update(&s_fi[n], b.ibat[n]);
        s_sat[n] = (uint8_t)(b.ibat[n] >= CFG_ADC_SAT_HI || b.ibat[n] <= CFG_ADC_SAT_LO);
    }
    /* Every block goes into the tick mean (measure_v_tick_latch), not only the
     * newest one a tick sees. The median of three blocks in a row drops a
     * single bad block, as the despike of the loaded voltage does per tick.
     * The cap keeps the sums in range if the latch stops being called. */
    if (b.passes && s_vacc_n <= CFG_V_ACC_MAX - b.passes) {
        for (n = 0; n < HAL_SLOTS; n++) {
            uint16_t x = b.vsum[n];
            if (!s_vb_ok) { s_vb[n][0] = s_vb[n][1] = x; }
            s_vacc[n] += med3(s_vb[n][0], s_vb[n][1], x);
            s_vb[n][0] = s_vb[n][1];
            s_vb[n][1] = x;
        }
        s_vb_ok = 1;
        s_vacc_n = (uint16_t)(s_vacc_n + b.passes);
    }
    for (n = 0; n < 5; n++) s_open[n] = (uint8_t)(b.aux[n] >= CFG_NTC_OPEN_RAW);
    for (n = 0; n < 5; n++) s_temp[n] = (int8_t)sm_ntc_celsius(b.aux[n]);
    s_vin_mv = sm_vin_mv(b.aux[SM_AUX_VIN]);
    s_last_block_ms = hal_millis();
    s_have_data = 1;
    return 1;
}

uint16_t measure_raw_v(unsigned n) { return n < HAL_SLOTS ? s_raw_v[n] : 0; }
int32_t measure_i_now_ma(unsigned n)
{
    sm_filt_t f;                                 /* the newest block value, same scaling as measure_i_ma */
    if (n >= HAL_SLOTS) return 0;
    sm_filt_init(&f, 0, SM_FILT_I_JUMP);
    sm_filt_update(&f, s_raw_i[n]);
    return sm_ibat_ma(&f, s_zero[n], s_cal.gainI[n]);
}

uint32_t measure_v_now_mv(unsigned n)
{
    sm_filt_t f;                                 /* the newest block value through the same scaling */
    if (n >= HAL_SLOTS) return 0;
    sm_filt_init(&f, 0, SM_FILT_V_JUMP);
    sm_filt_update(&f, s_raw_v[n]);
    return v_corr(n, sm_vbat_mv(&f, s_cal.gainV[n]));
}
uint16_t measure_raw_i(unsigned n) { return n < HAL_SLOTS ? s_raw_i[n] : 0; }

/* Mean raw counts x 16 to mV x 16, the scaling of sm_vbat_mv without its
 * truncation to whole mV. c16 <= 65520, so c16 * 13200 fits 32 bits. */
static uint32_t counts16_mv16(uint32_t c16, uint16_t gain_q14)
{
    uint32_t t = (c16 * ((uint32_t)SM_VREF_MV * 4u)) >> 12;
    return (uint32_t)(((uint64_t)t * gain_q14) >> 14);
}

void measure_v_tick_latch(void)
{
    unsigned n;
    for (n = 0; n < HAL_SLOTS; n++) {
        uint32_t c16 = s_vacc_n ? (s_vacc[n] * 16u + s_vacc_n / 2u) / s_vacc_n
                                : (uint32_t)s_raw_v[n] * 16u;      /* no block in this tick */
        s_vtick16[n] = v_corr16(n, counts16_mv16(c16, s_cal.gainV[n]));
        s_vacc[n] = 0;
    }
    s_vacc_n = 0;
}

uint32_t measure_v_tick_mv16(unsigned n) { return n < HAL_SLOTS ? s_vtick16[n] : 0; }

uint32_t measure_age_ms(void) { return hal_millis() - s_last_block_ms; }
int measure_have_data(void) { return s_have_data; }

static uint16_t med3(uint16_t a, uint16_t b, uint16_t c)
{
    if (a > b) { uint16_t t = a; a = b; b = t; }
    if (b > c) b = c;
    return a > b ? a : b;
}

/* The filters below follow any step larger than SM_FILT_V_JUMP at once (vendor
 * filter), so a single bad reading went straight into the loaded voltage:
 * slot 7 of the first board read one-tick spikes of +100..+374 mV at a steady
 * 1.47 A, about 0.4 per second, close enough to the static ceiling near the
 * end of a NiMH charge to fault it. The median of the last three readings
 * drops such a reading and passes a real step one tick (10 ms) later [own]. */
void measure_v_fast_push(unsigned n)
{
    uint16_t x;
    if (n >= HAL_SLOTS) return;
    x = s_raw_v[n];
#if CFG_V_DESPIKE
    if (!s_vh_ok[n]) { s_vh[n][0] = s_vh[n][1] = x; s_vh_ok[n] = 1; }
    s_v_med[n] = med3(s_vh[n][0], s_vh[n][1], x);
    s_vh[n][0] = s_vh[n][1];
    s_vh[n][1] = x;
#else
    s_v_med[n] = x;
#endif
    sm_filt_update(&s_fv_fast[n], s_v_med[n]);
}
/* Called after measure_v_fast_push of the same tick: takes its despiked reading. */
void measure_v_slow_push(unsigned n) { if (n < HAL_SLOTS) sm_filt_update(&s_fv_slow[n], s_v_med[n]); }
void measure_v_slow_restart(unsigned n)
{
    if (n < HAL_SLOTS) s_fv_slow[n].acc = s_fv_slow[n].last;   /* vendor Charge_frag_000054f6 */
}

uint32_t measure_v_fast_mv(unsigned n) { return n < HAL_SLOTS ? v_corr(n, sm_vbat_mv(&s_fv_fast[n], s_cal.gainV[n])) : 0; }
uint32_t measure_v_slow_mv(unsigned n) { return n < HAL_SLOTS ? v_corr(n, sm_vbat_mv(&s_fv_slow[n], s_cal.gainV[n])) : 0; }
int32_t  measure_i_ma(unsigned n)      { return n < HAL_SLOTS ? sm_ibat_ma(&s_fi[n], s_zero[n], s_cal.gainI[n]) : 0; }

int measure_zero_capture(unsigned n)
{
    int32_t z, d;
    if (n >= HAL_SLOTS) return 0;
    z = sm_filt_value(&s_fi[n]);
    d = z - CFG_ZERO_DEFAULT;
    if (d < 0) d = -d;
    if (d > CFG_ZERO_MAX_DEV) return -1;         /* implausible: the caller faults the slot */
    d = z - s_zero[n];
    s_zero[n] = (int16_t)z;
    return d > 1 || d < -1;
}

uint16_t measure_gain_i(unsigned n) { return n < HAL_SLOTS ? s_cal.gainI[n] : SM_Q14_ONE; }
int measure_i_saturated(unsigned n) { return n < HAL_SLOTS ? s_sat[n] : 1; }
int measure_ntc_open(unsigned s) { return s < 5 ? s_open[s] : 1; }
int measure_slot_ntc_open(unsigned n) { return measure_ntc_open(sm_slot_ntc(n & 7u)) || measure_ntc_open(SM_AUX_NTC4); }

int16_t measure_zero(unsigned n) { return n < HAL_SLOTS ? s_zero[n] : CFG_ZERO_DEFAULT; }

int measure_ntc_c(unsigned s) { return s < 5 ? s_temp[s] : 120; }
int measure_temp_slot_c(unsigned slot) { return measure_ntc_c(sm_slot_ntc(slot & 7u)); }
int measure_temp_board_c(void) { return measure_ntc_c(SM_AUX_NTC4); }
uint32_t measure_vin_mv(void) { return s_vin_mv; }

int measure_calib_valid(void) { return s_cal_ok; }
#ifdef CFG_CAL_FIXED
const void *measure_calib_block(void) { return &s_cal; }      /* id bytes zero */
#else
const void *measure_calib_block(void) { return hal_calib_block(); }
#endif
