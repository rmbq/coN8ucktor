/*
 * hal.h - what the portable application needs from a platform.
 *
 * Two implementations:
 *   src/board/hal_board.c  the real screen board (DT52048, src/bsp/host)
 *   src/sim/hal_sim.c      the PC simulator (SDL3 window or headless)
 *
 * The application never touches hardware directly; everything in src/app/
 * builds unchanged for both.
 */
#ifndef HAL_H
#define HAL_H

#include <stdint.h>

#define HAL_LCD_W 240
#define HAL_LCD_H 320

/* ---- time ---------------------------------------------------------------- */
uint32_t hal_millis(void);

/* ---- display: RGB565, origin top left ---------------------------------- */
void hal_lcd_fill(int x, int y, int w, int h, uint16_t color);
void hal_lcd_blit(int x, int y, int w, int h, const uint16_t *pixels);   /* row-major */

/* ---- user I/O ------------------------------------------------------------ */
/* The N8 front panel has three keys: UP, DOWN and FUNC. */
#define HAL_KEY_UP   1u
#define HAL_KEY_DOWN 2u
#define HAL_KEY_FUNC 4u
uint8_t hal_keys(void);                  /* raw state, bitmask of HAL_KEY_*     */
void hal_backlight(uint8_t percent);     /* 0..100                              */
void hal_led(uint8_t percent);           /* status LED brightness 0..100        */
void hal_beep(uint16_t ms);              /* start a beep; ends by itself        */

/* ---- input supply ------------------------------------------------------- */
uint32_t hal_vin_mv(void);

/* ---- power board link (115200 8N1 byte stream) ------------------------- */
void hal_link_write(const uint8_t *data, int len);
int  hal_link_read(uint8_t *buf, int max);   /* non-blocking, returns count */

/* ---- persistent settings ------------------------------------------------ */
int  hal_settings_load(void *blob, int len); /* returns 1 if valid data was read */
void hal_settings_save(const void *blob, int len);

/* ---- system -------------------------------------------------------------- */
void hal_reboot_bootloader(void);            /* does not return on the board */

/* ---- housekeeping (watchdog, beep timer, ...); called every loop ------- */
void hal_poll(void);

#endif
