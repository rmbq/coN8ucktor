/*
 * board.h - internal interface between main.c and hal_board.c (not seen by the
 * portable application, which only uses src/app/hal.h).
 */
#ifndef BOARD_H
#define BOARD_H

void board_clock_init(void);       /* 48 MHz: RCH 4 MHz x 12 PLL, flash wait 1 */
void board_gpio_safe_init(void);   /* PD1 high (main power off), PA6 low       */
void board_gpio_init(void);        /* every other pin of the board             */
void board_wdt_init(void);         /* watchdog, started as the vendor does     */
void board_pwm_init(void);         /* all 16 stage outputs, all stages off     */
void board_adc_init(void);         /* ADC scan + interrupt                     */
void board_uart_init(void);        /* UART0 115200 8N1, RX interrupt           */
void board_systick_init(void);     /* 1 ms tick, LED matrix scan               */

#endif /* BOARD_H */
