/*
 * hal_board.h - board-only part of the HAL implementation (hal_board.c).
 */
#ifndef HAL_BOARD_H
#define HAL_BOARD_H

/* Clocks, SysTick, GPIO, PWM, LCD, ADC, power board UART; the LCD is cleared
 * and switched on. Call once at the start of main(). */
void hal_board_init(void);

#endif
