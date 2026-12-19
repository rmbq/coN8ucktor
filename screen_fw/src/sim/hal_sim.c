/*
 * hal_sim.c - hal.h on the PC: a 240x320 RGB565 frame buffer behind the LCD
 * calls, keys and input voltage set by the front end, the power board link
 * connected to the simulated boards (pb_sim.c) through in-memory byte pipes,
 * settings kept in RAM.
 */
#include <stdio.h>
#include <string.h>
#include "hal.h"
#include "pb_sim.h"
#include "sim.h"

uint16_t sim_fb[HAL_LCD_W * HAL_LCD_H];

static uint32_t s_ms;
static uint8_t  s_keys;
static uint32_t s_vin = 9000;
static uint8_t  s_bl = 100, s_led;
static int      s_reboot;
static uint8_t  s_settings[1024];
static int      s_settings_len;

/* screen -> boards pipe (the boards answer at once, as within their 1 ms task) */
static uint8_t  s_up[4096];
static int      s_up_n;

void     sim_set_time(uint32_t ms)  { s_ms = ms; }
void     sim_set_keys(uint8_t mask) { s_keys = mask; }
void     sim_set_vin(uint32_t mv)   { s_vin = mv; }
uint32_t sim_vin(void)              { return s_vin; }
uint8_t  sim_backlight(void)        { return s_bl; }
uint8_t  sim_led(void)              { return s_led; }

int sim_take_reboot(void)
{
    int r = s_reboot;
    s_reboot = 0;
    return r;
}

void sim_link_pump(void)
{
    if (s_up_n) {
        pbsim_rx(s_up, s_up_n);
        s_up_n = 0;
    }
}

/* ---- hal.h ------------------------------------------------------------------ */
uint32_t hal_millis(void) { return s_ms; }

void hal_lcd_fill(int x, int y, int w, int h, uint16_t color)
{
    for (int j = y; j < y + h; j++)
        for (int i = x; i < x + w; i++)
            if (i >= 0 && i < HAL_LCD_W && j >= 0 && j < HAL_LCD_H) sim_fb[j * HAL_LCD_W + i] = color;
}

void hal_lcd_blit(int x, int y, int w, int h, const uint16_t *px)
{
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++) {
            int X = x + i, Y = y + j;
            if (X >= 0 && X < HAL_LCD_W && Y >= 0 && Y < HAL_LCD_H) sim_fb[Y * HAL_LCD_W + X] = px[j * w + i];
        }
}

uint8_t hal_keys(void)              { return s_keys; }
void    hal_backlight(uint8_t pct)  { s_bl = pct; }
void    hal_led(uint8_t pct)        { s_led = pct; }
void    hal_beep(uint16_t ms)       { (void)ms; }
uint32_t hal_vin_mv(void)           { return s_vin; }

void hal_link_write(const uint8_t *data, int len)
{
    if (s_up_n + len > (int)sizeof s_up) sim_link_pump();
    if (len > (int)sizeof s_up) len = (int)sizeof s_up;
    memcpy(s_up + s_up_n, data, (size_t)len);
    s_up_n += len;
    sim_link_pump();
}

int hal_link_read(uint8_t *buf, int max) { return pbsim_tx_read(buf, max); }

int hal_settings_load(void *blob, int len)
{
    if (s_settings_len != len) return 0;
    memcpy(blob, s_settings, (size_t)len);
    return 1;
}

void hal_settings_save(const void *blob, int len)
{
    if (len > (int)sizeof s_settings) return;
    memcpy(s_settings, blob, (size_t)len);
    s_settings_len = len;
}

void hal_reboot_bootloader(void)
{
    fprintf(stderr, "sim: reboot to bootloader requested (the simulator restarts the app)\n");
    s_reboot = 1;
}

void hal_poll(void) { }

/* ---- screenshot ------------------------------------------------------------- */
static void le32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }

int sim_save_bmp(const char *path)
{
    uint8_t hdr[54] = { 'B', 'M' };
    uint32_t row = HAL_LCD_W * 3u, size = 54u + row * HAL_LCD_H;
    FILE *f = fopen(path, "wb");
    if (!f) { fprintf(stderr, "sim: cannot write %s\n", path); return 0; }
    le32(hdr + 2, size);
    le32(hdr + 10, 54);
    le32(hdr + 14, 40);
    le32(hdr + 18, HAL_LCD_W);
    le32(hdr + 22, HAL_LCD_H);
    hdr[26] = 1;
    hdr[28] = 24;
    le32(hdr + 34, row * HAL_LCD_H);
    fwrite(hdr, 1, sizeof hdr, f);
    for (int y = HAL_LCD_H - 1; y >= 0; y--)
        for (int x = 0; x < HAL_LCD_W; x++) {
            uint16_t c = sim_fb[y * HAL_LCD_W + x];
            uint8_t px[3];
            px[2] = (uint8_t)(((c >> 11) & 31u) * 255u / 31u);
            px[1] = (uint8_t)(((c >> 5) & 63u) * 255u / 63u);
            px[0] = (uint8_t)((c & 31u) * 255u / 31u);
            fwrite(px, 1, 3, f);
        }
    fclose(f);
    return 1;
}
