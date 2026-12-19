/*
 * hal.h - what the portable power board application needs from a platform.
 *
 * Two implementations:
 *   src/board/hal_board.c  the real power board (HC32F030, register level)
 *   src/sim/hal_sim.c      the PC simulator (8 simulated cells)
 *
 * The application never touches hardware directly; everything in src/app/
 * builds unchanged for both. Pins, timers and scaling come from
 * docs/hardware.md section 2 and docs/measurement_and_control.md.
 */
#ifndef HAL_H
#define HAL_H

#include <stdint.h>

#define HAL_SLOTS        8u
#define HAL_PWM_PERIOD   4800u   /* compare scale; the board timer period may be shorter (board.h) */
#define HAL_CHARGE_OFF   4800u   /* charge compare is inverted: 4800 = off */
#define HAL_DISCHARGE_OFF   0u   /* discharge compare: 0 = off             */

/* ---- time ---------------------------------------------------------------- */
uint32_t hal_millis(void);              /* 1 ms tick, wraps after 49 days     */

/* ---- measurement --------------------------------------------------------- */
/* One complete scan of the 8 mux positions on the 3 ADC inputs, averaged
 * over several passes. 12-bit raw values, reference 3300 mV.
 *   vbat[n]  AIN1 (PA1) at mux position n: battery voltage of slot n
 *   ibat[n]  AIN2 (PA2) at mux position n: current of slot n, offset binary
 *   aux[n]   AIN3 (PA3) at mux position n: 0..4 NTC sensors, 6 input voltage
 *   vsum[n]  sum of the `passes` raw AIN1 readings behind vbat[n], before the
 *            division: vbat is truncated to whole counts (about 3.2 mV), the
 *            sum keeps what the averaging gained for the rest voltage */
typedef struct {
    uint16_t vbat[HAL_SLOTS];
    uint16_t ibat[HAL_SLOTS];
    uint16_t aux[HAL_SLOTS];
    uint16_t vsum[HAL_SLOTS];
    uint8_t  passes;
} hal_adc_block_t;

/* Copies the newest complete block into *out. Returns 1 if a block finished
 * since the previous call, 0 otherwise (out is then left unchanged). */
int hal_adc_read(hal_adc_block_t *out);

/* ---- power stages -------------------------------------------------------- */
void hal_main_power(int on);            /* PD1, active low on the board      */
void hal_set_charge(unsigned slot, uint16_t compare);     /* clamped 0..4800, 4800 = off */
void hal_set_discharge(unsigned slot, uint16_t compare);  /* clamped 0..4800, 0 = off    */
void hal_all_stages_off(void);          /* every charge 4800, discharge 0    */

/* ---- fast trips, evaluated in the ADC interrupt -------------------------- */
/* Input under-voltage: when armed (raw > 0) and AIN3 at mux position 6 reads
 * below raw for several consecutive scans, the interrupt turns main power off
 * and every stage off, and latches the trip. raw = 0 disarms. */
void hal_vin_trip_arm(uint16_t raw);
/* Per-slot over-current window on AIN2 raw counts: when a reading of slot n is
 * outside [lo, hi] for 2 consecutive scans, the interrupt turns both stages of
 * that slot off and latches the slot's trip bit. lo = 0, hi = 4095 disables. */
void hal_ocp_window(unsigned slot, uint16_t lo, uint16_t hi);
/* Latched trips: bit n = slot n over-current, bit 8 = input under-voltage.
 * Reading clears the latch. */
uint16_t hal_trips_take(void);

/* PA6: the switch the vendor sets only in self-test and factory calibration
 * (docs/hardware.md, "Calibration switch"). Low in normal operation; the
 * rest-voltage experiment (CFG_REST_PROBE) sets it high for a short window. */
void hal_aux(int on);

/* ---- slot LEDs ------------------------------------------------------------ */
/* bit 0 and bit 1 = the two LED colours of the slot (lit when set). */
void hal_led(unsigned slot, uint8_t bits);

/* ---- link to the screen board (UART0, 115200 8N1 byte stream) ---------- */
void hal_link_write(const uint8_t *data, int len);
int  hal_link_read(uint8_t *buf, int max);   /* non-blocking, returns count */

/* ---- address chain -------------------------------------------------------- */
int  hal_chain_in(void);                /* PA12: 1 = previous board/host enables us */
void hal_chain_out(int level);          /* PA7 */

/* ---- factory calibration ------------------------------------------------ */
/* The 48-byte block at flash 0xFC00 (read only, never written by this
 * firmware). Layout: src/bsp/slave/slave_calib.h. */
const void *hal_calib_block(void);

/* ---- system -------------------------------------------------------------- */
/* Command F0: every stage off, main power off, about 100 ms, system reset
 * (the vendor bootloader then takes the update). Does not return. */
void hal_reboot_bootloader(void);

/* Housekeeping (watchdog); called every main loop pass. */
void hal_poll(void);

#endif /* HAL_H */
