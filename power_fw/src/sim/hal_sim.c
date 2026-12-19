/*
 * hal_sim.c - hal.h for the PC simulator: 8 simulated cells, a buck charge
 * stage and a resistive discharge stage per slot, inverse measurement math,
 * trips with the same locking as the board HAL.
 */
#include <math.h>
#include <string.h>
#include "hal.h"
#include "sim.h"
#include "slave_calib.h"
#include "slave_measure.h"

#define R_DIS   1.0526     /* ohm, discharge path (vendor limit V * 0.95 mA) */
#define R_CONTACT 0.225    /* ohm, slot contacts and wiring between the cell and the voltage sense:
                            * 219..234 mOhm on the first board, CFG_RINT_BOARD_MOHM in the firmware */
#define TAU_I   3.0        /* ms, current response */

typedef struct {
    int    present, kind;
    double cap, q, rint, pol, temp, i, vterm, vmax, imax;
    double vout;           /* output voltage without battery */
} cell_t;

static cell_t   s_c[HAL_SLOTS];
static uint16_t s_chg[HAL_SLOTS], s_dis[HAL_SLOTS];
static uint16_t s_led[HAL_SLOTS];
static uint32_t s_now;
static int      s_vin = 12000;
static int      s_force[5];
static int      s_main;
static int      s_block_ready;
static hal_adc_block_t s_block;
static uint16_t s_ocp_lo[HAL_SLOTS], s_ocp_hi[HAL_SLOTS];
static uint8_t  s_ocp_cnt[HAL_SLOTS];
static uint16_t s_vin_arm;
static uint8_t  s_vin_cnt;
static uint16_t s_trips;
static uint16_t s_locked;      /* bit n slot, bit 8 everything */
static int      s_reboot;
static int      s_chain_in = 1, s_chain_out;
static uint32_t s_chain_rise;
static uint8_t  s_rx[8192], s_tx[8192];
static int      s_rx_h, s_rx_t, s_tx_h, s_tx_t;
static scal_block_t s_cal;
static double   s_zero[HAL_SLOTS];
static uint32_t s_rng = 12345u;
static double   s_rchg = 2.0;      /* ohm, buck output path */
static int      s_sense_drive;     /* slot voltage reads 0 while the slot is not driven (first board) */
static int      s_diode;           /* series diode after the charge stage, sense before it (first board) */
static int      s_aux;             /* PA6: with s_diode, the sense moves to the cell side */
static double   s_scale[HAL_SLOTS];
static int      s_stall, s_open[5], s_stick[HAL_SLOTS], s_trip_count;
static double   s_vnoise[HAL_SLOTS], s_spike_mv[HAL_SLOTS], s_spike_p[HAL_SLOTS];

static double noise(void)           /* -1..1 */
{
    s_rng = s_rng * 1664525u + 1013904223u;
    return ((double)((s_rng >> 8) & 0xFFFF) / 32768.0) - 1.0;
}

/* ---- cell model ------------------------------------------------------- */
static double interp(const double *t, double x)       /* t[0..10] at 0..100 % */
{
    int i;
    if (x <= 0) return t[0];
    if (x >= 1) return t[10];
    i = (int)(x * 10.0);
    return t[i] + (t[i + 1] - t[i]) * (x * 10.0 - i);
}

static double ocv_mv(const cell_t *c)
{
    static const double li[11]  = { 3000,3675,3740,3790,3820,3850,3890,3950,4020,4100,4200 };
    static const double lf[11]  = { 2900,3200,3260,3290,3300,3310,3330,3340,3350,3390,3600 };
    static const double ni[11]  = { 1000,1130,1180,1220,1240,1260,1280,1300,1320,1350,1400 };
    double x = c->q / c->cap;
    if (x < 0.0) return (c->kind == CELL_LIION ? 3000 : c->kind == CELL_LIFEPO4 ? 2900 : 1000) + 1500.0 * x;
    if (x <= 1.0) return interp(c->kind == CELL_LIION ? li : c->kind == CELL_LIFEPO4 ? lf : ni, x);
    x -= 1.0;
    if (c->kind == CELL_LIION) return 4200 + 3000 * x;
    if (c->kind == CELL_LIFEPO4) return 3600 + 6000 * x;
    return x < 0.03 ? 1400 + 1300 * x : 1439 - 700 * (x - 0.03);
}

void sim_cell_set(unsigned n, int kind, double cap, double soc, double rint)
{
    cell_t *c = &s_c[n];
    memset(c, 0, sizeof *c);
    c->present = 1; c->kind = kind; c->cap = cap; c->q = cap * soc; c->rint = rint / 1000.0;
    c->temp = 25;
    c->vterm = ocv_mv(c);
    c->vmax = c->vterm;
}
void sim_cell_remove(unsigned n) { s_c[n].present = 0; s_c[n].i = 0; }
void sim_sense_needs_drive(int on) { s_sense_drive = on; }
void sim_sense_diode(int on)
{
    unsigned n;
    s_diode = on;
    for (n = 0; n < HAL_SLOTS; n++) s_cal.gainV[n] = s_cal.gainI[n] = 0x4000;   /* the fixed-offset build uses gain 1.0 */
    s_cal.checksum = scal_checksum(&s_cal);
}

/* Stage output on the first board: far below on * Vin. At 12.09 V a 1.37 V NiMH
 * cell took about 10 mA at compare 2862 (40 % on, 4.9 V ideal), and nothing at
 * all at 3616 (live SWD readout 2026-12-18). Modelled as a fixed loss. */
#define STAGE_LOSS_MV 2900.0
static double stage_mv(double on) { double v = on * s_vin - (s_diode ? STAGE_LOSS_MV : 0.0); return on > 0 && v > 0 ? v : 0.0; }

/* Forward drop of the series diode: about 610 mV at 15 mA (first board, hold trickle), n*Vt = 47 mV */
static double diode_mv(double ma) { return ma > 0 ? 47.0 * log(1.0 + ma / 3.4e-5) : 0.0; }
double sim_cell_v_mv(unsigned n) { return s_c[n].present ? s_c[n].vterm : s_c[n].vout; }
double sim_cell_i_ma(unsigned n) { return s_c[n].i; }
double sim_cell_q_mah(unsigned n) { return s_c[n].q; }
double sim_cell_soc(unsigned n) { return s_c[n].q / s_c[n].cap; }
double sim_cell_temp(unsigned n) { return s_c[n].temp; }
double sim_max_v_mv(unsigned n) { return s_c[n].vmax; }
void sim_set_gain_i(unsigned n, unsigned q) { s_cal.gainI[n] = (uint16_t)q; s_cal.checksum = scal_checksum(&s_cal); }
void sim_scale_current(unsigned n, double f) { s_scale[n] = f; }
void sim_set_rchg(double r) { s_rchg = r; }
void sim_zero_offset(unsigned n, int c) { s_zero[n] = 1522 + 3 * n + c; }
void sim_stall_adc(int on) { s_stall = on; }
void sim_open_ntc(unsigned s, int on) { if (s < 5) s_open[s] = on; }
void sim_stick_current(unsigned n, int on) { s_stick[n] = on; }
void sim_v_noise(unsigned n, double mv, double spike_mv, double spike_p)
{
    if (n < HAL_SLOTS) { s_vnoise[n] = mv; s_spike_mv[n] = spike_mv; s_spike_p[n] = spike_p; }
}
double sim_max_i_ma(unsigned n) { return s_c[n].imax; }
int sim_trip_count(void) { return s_trip_count; }
void sim_set_vin_mv(int mv) { s_vin = mv; }
void sim_force_ntc(unsigned s, int t) { if (s < 5) s_force[s] = t; }
void sim_set_chain_in(int l) { s_chain_in = l; }
int sim_chain_out(void) { return s_chain_out; }
uint32_t sim_chain_out_rise_ms(void) { return s_chain_rise; }
int sim_chg_cmp(unsigned n) { return s_chg[n]; }
int sim_dis_cmp(unsigned n) { return s_dis[n]; }
int sim_main_on(void) { return s_main; }
int sim_reboot_count(void) { return s_reboot; }
int sim_led(unsigned n) { return s_led[n]; }
uint32_t sim_now(void) { return s_now; }

void sim_reset(void)
{
    unsigned n;
    memset(s_c, 0, sizeof s_c);
    for (n = 0; n < HAL_SLOTS; n++) {
        s_chg[n] = HAL_CHARGE_OFF; s_dis[n] = 0; s_ocp_lo[n] = 0; s_ocp_hi[n] = 4095;
        s_ocp_cnt[n] = 0; s_led[n] = 0;
        s_zero[n] = 1522 + 3 * n;           /* about the zero of the first real board */
    }
    for (n = 0; n < 5; n++) { s_force[n] = -1000; s_open[n] = 0; }
    for (n = 0; n < HAL_SLOTS; n++) { s_stick[n] = 0; s_scale[n] = 1.0; s_vnoise[n] = 0; s_spike_mv[n] = 0; s_spike_p[n] = 0; }
    s_stall = 0; s_rchg = 2.0; s_trip_count = 0; s_sense_drive = 0; s_diode = 0; s_aux = 0;
    s_now = 1000; s_vin = 12000; s_main = 0; s_block_ready = 0; s_vin_arm = 0; s_vin_cnt = 0;
    s_trips = 0; s_locked = 0; s_reboot = 0; s_chain_in = 1; s_chain_out = 0;
    s_rx_h = s_rx_t = s_tx_h = s_tx_t = 0;
    scal_defaults(&s_cal);
    for (n = 0; n < 8; n++) { s_cal.gainV[n] = (uint16_t)(0x4000 + 40 * (int)n - 120); s_cal.gainI[n] = (uint16_t)(0x4000 - 30 * (int)n + 60); }
    for (n = 0; n < 6; n++) s_cal.id[n] = (uint8_t)(0x11 * (n + 1));
    s_cal.marker = SCAL_MARKER;
    s_cal.checksum = scal_checksum(&s_cal);
}

/* ---- physics ------------------------------------------------------------ */
static void step_slot(unsigned n, double dt)       /* dt in ms */
{
    cell_t *c = &s_c[n];
    int locked = (s_locked & (1u << n)) || (s_locked & 0x100u) || !s_main;
    double on = locked ? 0 : (double)(HAL_PWM_PERIOD - s_chg[n]) / HAL_PWM_PERIOD;
    double d  = locked ? 0 : (double)s_dis[n] / HAL_PWM_PERIOD;
    double vset = stage_mv(on);
    double ek = 1.0 - exp(-dt / TAU_I);

    if (!c->present) {
        if (vset > c->vout) c->vout = vset; else c->vout *= exp(-dt / 30.0);
        c->i = 0;
        return;
    }
    {
        double e = ocv_mv(c) + c->pol, it = 0;
        double r = c->rint + R_CONTACT;          /* cell plus slot contacts */
        if (on > 0 && vset > e) it = (vset - e) / (s_rchg + r);   /* mV / ohm = mA */
        if (s_diode && it > 0) {                /* solve vset = e + I * R + Vd(I) */
            double lo = 0, hi = it, mid;
            int k;
            for (k = 0; k < 40; k++) {
                mid = 0.5 * (lo + hi);
                if (vset - e - mid * (s_rchg + r) - diode_mv(mid) > 0) lo = mid; else hi = mid;
            }
            it = lo;
        }
        else if (d > 0) it = -d * e / (R_DIS + d * r);
        c->i += (it - c->i) * ek;
        {
            double a = c->i / 1000.0;
            double rpol = c->kind == CELL_NIMH ? 0.05 : 0.15;
            c->pol += (c->i * rpol - c->pol) * (1.0 - exp(-dt / 20000.0));
            c->q += c->i * dt / 3.6e6;
            if (c->q < -0.3 * c->cap) c->q = -0.3 * c->cap;
            {
                double heat = a * a * c->rint;
                if (c->kind == CELL_NIMH && c->q > 0.95 * c->cap && a > 0) heat += a * 0.5;
                c->temp += (heat - (c->temp - 25.0) * 0.3) / 20.0 * dt / 1000.0;
            }
        }
        if (fabs(c->i) > c->imax) c->imax = fabs(c->i);
        c->vterm = ocv_mv(c) + c->pol + c->i * c->rint;
        if (c->vterm > c->vmax) c->vmax = c->vterm;
    }
}

static uint16_t clamp12(double v) { return (uint16_t)(v < 0 ? 0 : v > 4095 ? 4095 : v + 0.5); }

static uint16_t ntc_raw(int t)
{
    static const uint8_t tab[121] = {
        234,232,231,230,228,227,225,223,222,220,218,216,215,213,211,208,206,204,202,199,
        197,195,192,190,187,185,182,179,177,174,171,168,165,163,160,157,154,151,148,145,
        142,139,136,134,131,128,125,122,119,117,114,111,109,106,103,101, 98, 96, 93, 91,
         89, 86, 84, 82, 80, 78, 75, 73, 71, 69, 68, 66, 64, 62, 60, 59, 57, 55, 54, 52,
         51, 49, 48, 47, 45, 44, 43, 42, 41, 39, 38, 37, 36, 35, 34, 33, 32, 31, 30, 30,
         29, 28, 27, 27, 26, 25, 24, 24, 23, 22, 22, 21, 21, 20, 20, 19, 19, 18, 18, 17,
         17 };
    if (t < -20) t = -20;
    if (t > 100) t = 100;
    return (uint16_t)((tab[t + 20] << 4) + 8);
}

static void build_block(void)
{
    unsigned n;
    double sensor[5];
    for (n = 0; n < 5; n++) sensor[n] = 25;
    for (n = 0; n < HAL_SLOTS; n++) {
        cell_t *c = &s_c[n];
        double vc = c->vterm + c->i * R_CONTACT;   /* board side of the slot contacts */
        double v = c->present ? vc : c->vout;
        if (s_diode && c->present && s_main && s_chg[n] < HAL_CHARGE_OFF) {   /* stage side of the diode */
            double vset = stage_mv((double)(HAL_PWM_PERIOD - s_chg[n]) / HAL_PWM_PERIOD);
            double vs = vc + diode_mv(c->i);
            v = vs < vset ? vs : vset;
        }
        if (s_sense_drive && !s_aux && (!s_main || (s_chg[n] >= HAL_CHARGE_OFF && s_dis[n] == 0))) v = 0;
        if (s_diode && s_aux) v = c->present ? vc : c->vout;   /* PA6 high: cell side of the diode */
        double i = (c->present && !s_stick[n]) ? c->i * s_scale[n] : 0;
        if (s_vnoise[n] > 0) v += s_vnoise[n] * noise();
        if (s_spike_p[n] > 0 && (noise() + 1.0) * 0.5 < s_spike_p[n] && fabs(c->i) > 100) v += s_spike_mv[n];
        unsigned k = sm_slot_ntc(n);
        if (c->present && c->temp > sensor[k]) sensor[k] = c->temp;
        {   /* 5 passes per block, truncated average, as the board's ADC interrupt */
            double c = v / (3300.0 * 4.0 / 4096.0) * 16384.0 / s_cal.gainV[n];
            unsigned k, sum = 0;
            for (k = 0; k < 5; k++) sum += clamp12(c + noise() * 2.0);
            s_block.vsum[n] = (uint16_t)sum;
            s_block.vbat[n] = (uint16_t)(sum / 5u);
        }
        s_block.ibat[n] = clamp12(s_zero[n] + i / (3300.0 * 0.98 / 4096.0) * 16384.0 / s_cal.gainI[n] + noise() * 1.5);
        s_block.aux[n] = 0;
    }
    for (n = 0; n < 5; n++) {
        int t = s_force[n] > -1000 ? s_force[n] : (int)(sensor[n] + (n == 4 ? 3 : 0) + 0.5);
        s_block.aux[n] = s_open[n] ? 4095 : ntc_raw(t);
    }
    s_block.aux[SM_AUX_VIN] = clamp12(s_vin * 40960.0 / 141900.0);
    s_block.passes = 5;
    s_block_ready = 1;
}

static void evaluate_trips(void)
{
    unsigned n;
    for (n = 0; n < HAL_SLOTS; n++) {
        if (s_block.ibat[n] < s_ocp_lo[n] || s_block.ibat[n] > s_ocp_hi[n]) {
            if (++s_ocp_cnt[n] >= 2) {
                s_chg[n] = HAL_CHARGE_OFF; s_dis[n] = 0;
                s_trips |= (uint16_t)(1u << n);
                s_trip_count++;
                s_locked |= (uint16_t)(1u << n);
                s_ocp_cnt[n] = 0;
            }
        } else s_ocp_cnt[n] = 0;
    }
    if (s_vin_arm && s_block.aux[SM_AUX_VIN] < s_vin_arm) {
        if (++s_vin_cnt >= 2) {
            s_main = 0;
            for (n = 0; n < HAL_SLOTS; n++) { s_chg[n] = HAL_CHARGE_OFF; s_dis[n] = 0; }
            s_trips |= 0x100u; s_locked |= 0x100u; s_trip_count++;
            s_vin_cnt = 0;
        }
    } else s_vin_cnt = 0;
}

void sim_step_ms(uint32_t ms)
{
    unsigned n;
    s_now += ms;
    for (n = 0; n < HAL_SLOTS; n++) step_slot(n, (double)ms);
    if (s_stall) return;                       /* the ADC scan has stopped: no new block */
    build_block();
    evaluate_trips();
}

/* ---- hal.h --------------------------------------------------------------- */
uint32_t hal_millis(void) { return s_now; }

int hal_adc_read(hal_adc_block_t *out)
{
    if (!s_block_ready) return 0;
    *out = s_block;
    s_block_ready = 0;
    return 1;
}

void hal_aux(int on) { s_aux = on ? 1 : 0; }

void hal_main_power(int on)
{
    if (on && (s_locked & 0x100u)) return;     /* like the board: locked until the trip is taken */
    s_main = on ? 1 : 0;
}

static int slot_locked(unsigned n) { return ((s_locked >> n) & 1u) || (s_locked & 0x100u); }

void hal_set_charge(unsigned n, uint16_t cmp)
{
    if (n >= HAL_SLOTS) return;
    if (cmp > HAL_PWM_PERIOD) cmp = HAL_PWM_PERIOD;
    if (slot_locked(n) && cmp != HAL_CHARGE_OFF) return;
    s_chg[n] = cmp;
}

void hal_set_discharge(unsigned n, uint16_t cmp)
{
    if (n >= HAL_SLOTS) return;
    if (cmp > HAL_PWM_PERIOD) cmp = HAL_PWM_PERIOD;
    if (slot_locked(n) && cmp != 0) return;
    s_dis[n] = cmp;
}

void hal_all_stages_off(void)
{
    unsigned n;
    for (n = 0; n < HAL_SLOTS; n++) { s_chg[n] = HAL_CHARGE_OFF; s_dis[n] = 0; }
}

void hal_vin_trip_arm(uint16_t raw) { s_vin_arm = raw; }
void hal_ocp_window(unsigned n, uint16_t lo, uint16_t hi)
{
    if (n < HAL_SLOTS) { s_ocp_lo[n] = lo; s_ocp_hi[n] = hi; }
}
uint16_t hal_trips_take(void)
{
    uint16_t t = s_trips;
    s_trips = (uint16_t)(s_trips & ~t);        /* only the bits taken are cleared and unlocked */
    s_locked = (uint16_t)(s_locked & ~t);
    return t;
}

void hal_led(unsigned n, uint8_t bits) { if (n < HAL_SLOTS) s_led[n] = bits; }

void hal_link_write(const uint8_t *d, int n)
{
    int i;
    for (i = 0; i < n; i++) { s_tx[s_tx_h] = d[i]; s_tx_h = (s_tx_h + 1) % (int)sizeof s_tx; }
}
int hal_link_read(uint8_t *buf, int max)
{
    int n = 0;
    while (n < max && s_rx_t != s_rx_h) { buf[n++] = s_rx[s_rx_t]; s_rx_t = (s_rx_t + 1) % (int)sizeof s_rx; }
    return n;
}
void sim_link_send(const uint8_t *d, int n)
{
    int i;
    for (i = 0; i < n; i++) { s_rx[s_rx_h] = d[i]; s_rx_h = (s_rx_h + 1) % (int)sizeof s_rx; }
}
int sim_link_recv(uint8_t *d, int max)
{
    int n = 0;
    while (n < max && s_tx_t != s_tx_h) { d[n++] = s_tx[s_tx_t]; s_tx_t = (s_tx_t + 1) % (int)sizeof s_tx; }
    return n;
}

int hal_chain_in(void) { return s_chain_in; }
void hal_chain_out(int l)
{
    if (l && !s_chain_out) s_chain_rise = s_now;
    s_chain_out = l ? 1 : 0;
}
const void *hal_calib_block(void) { return &s_cal; }
void hal_reboot_bootloader(void) { hal_all_stages_off(); s_main = 0; s_reboot++; }
void hal_poll(void) { }
