/*
 * main.c - power board start-up sequence, then the application loop.
 *
 * Order follows the vendor's Board_Init 0x8F40 with two safety changes:
 * main power is switched off (PD1 high) before any stage output is driven, and
 * the stage outputs are put in the off state before the timers start.
 */
#include "board.h"
#include "hal.h"
#include "app.h"

int main(void)
{
    /* SystemClock_Init 0x8EC4: 48 MHz */
    board_clock_init();

    /* Main power off and PA6 low before anything else drives a stage */
    board_gpio_safe_init();

    /* Board_GpioInit 0x6F04: LED matrix, chain, mux select */
    board_gpio_init();

    /* Wdt_Setup 0x8F14. The vendor starts the watchdog right after the clock;
     * so do we, so that a hang in the rest of the start-up also resets. Only
     * hal_poll() feeds it, the SysTick interrupt does not. */
    board_wdt_init();

    /* PowerHw_PwmInit 0x6010: all 16 outputs, all stages off */
    board_pwm_init();

    /* Adc_Init 0x690E: scan and interrupt */
    board_adc_init();

    /* HostUart_Init 0xA496 */
    board_uart_init();

    /* main() 0x8F68: SysTick 1 ms; the LED matrix scan runs from it */
    board_systick_init();

    app_init();
    for (;;) {
        app_poll();
        hal_poll();
    }
}
