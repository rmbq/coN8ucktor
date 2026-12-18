/*
 * board.h - internal interface between main.c and hal_board.c (not seen by the
 * portable application, which only uses src/app/hal.h).
 */
#ifndef BOARD_H
#define BOARD_H

/* Stage PWM frequency. The vendor runs 10 kHz (4800 counts), which is audible
 * on the board. The application keeps its 4800-count compare scale
 * (HAL_PWM_PERIOD in hal.h); hal_board.c divides each compare by
 * BOARD_PWM_SCALE before it reaches the timers. The frequency must divide
 * 48 MHz into a period that divides 4800 evenly: 20 kHz gives 2400 counts
 * (scale 2), 30 kHz 1600 (scale 3), 50 kHz 960 (scale 5), 100 kHz 480
 * (scale 10). A higher frequency costs compare resolution and MOSFET
 * switching loss. 20 kHz was silent on the board and keeps one timer count
 * at about 5 mV of stage output (12 V in), one CFG_HOLD_STEP. */
#define BOARD_PWM_HZ          20000u
#define BOARD_PWM_PERIOD      (48000000u / BOARD_PWM_HZ)     /* timer counts */
#define BOARD_PWM_SCALE       (4800u / BOARD_PWM_PERIOD)     /* app counts per timer count */
#define BOARD_CHARGE_OFF_HW   BOARD_PWM_PERIOD               /* inverted: period = off */
#define BOARD_DISCHARGE_OFF_HW 0u

void board_clock_init(void);       /* 48 MHz: RCH 4 MHz x 12 PLL, flash wait 1 */
void board_gpio_safe_init(void);   /* PD1 high (main power off), PA6 low       */
void board_gpio_init(void);        /* every other pin of the board             */
void board_wdt_init(void);         /* watchdog, started as the vendor does     */
void board_pwm_init(void);         /* all 16 stage outputs, all stages off     */
void board_adc_init(void);         /* ADC scan + interrupt                     */
void board_uart_init(void);        /* UART0 115200 8N1, RX interrupt           */
void board_systick_init(void);     /* 1 ms tick, LED matrix scan               */

#endif /* BOARD_H */
