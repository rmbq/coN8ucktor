/*
 * sim.h - the simulator side of hal_sim.c, used by the two front ends
 * (main_sdl.c: SDL3 window; main_headless.c: scripted, no window).
 */
#ifndef SIM_H
#define SIM_H

#include <stdint.h>

extern uint16_t sim_fb[240 * 320];   /* what the LCD shows, RGB565 */

void     sim_set_time(uint32_t ms);  /* hal_millis() returns this */
void     sim_set_keys(uint8_t mask); /* HAL_KEY_* held */
void     sim_set_vin(uint32_t mv);
uint32_t sim_vin(void);
uint8_t  sim_backlight(void);
uint8_t  sim_led(void);
int      sim_take_reboot(void);      /* 1 once after hal_reboot_bootloader() */
int      sim_save_bmp(const char *path);
void     sim_link_pump(void);        /* move bytes between the app and pb_sim */

#endif
