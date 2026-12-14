/*
 * main.c - base application for the ISDT N Series screen board.
 *
 * Bring-up test, no power board traffic:
 *   - clocks, GPIO (SWD kept on), PWM, LCD
 *   - screen: title, input voltage, uptime, key counter, colour bars
 *   - button (PB4): beep, next backlight level
 *   - status LED breathes
 *   - watchdog fed in every wait (the SWDT may already run, see README)
 *
 * No interrupts are used: timing comes from the DWT cycle counter.
 */
#include <stdint.h>
#include <stdio.h>
#include "hc32_ddl.h"
#include "board_host.h"
#include "bsp_host.h"
#include "lcd_st7789.h"
#include "font5x7.h"

extern void app_info_keep(void);

#define RGB565(r, g, b) ((uint16_t)((((r) & 0xF8u) << 8) | (((g) & 0xFCu) << 3) | ((b) >> 3)))
#define C_BLACK   RGB565(0, 0, 0)
#define C_WHITE   RGB565(255, 255, 255)
#define C_YELLOW  RGB565(255, 220, 0)
#define C_GREY    RGB565(90, 90, 90)

/* ---- time base: DWT cycle counter ------------------------------------- */
static uint32_t s_cycles_per_ms;
static uint32_t s_last_cyc;
static uint32_t s_ms;

static void time_init(void)
{
    s_cycles_per_ms = (BRD_HRC_IS_16MHZ() ? 168000000u : 160000000u) / 1000u;
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    s_last_cyc = DWT->CYCCNT;
}

/* Call at least every few seconds (wrap of CYCCNT at ~25 s) */
static uint32_t millis(void)
{
    uint32_t now = DWT->CYCCNT;
    uint32_t elapsed = (now - s_last_cyc) / s_cycles_per_ms;
    s_ms += elapsed;
    s_last_cyc += elapsed * s_cycles_per_ms;
    return s_ms;
}

static void delay_ms(uint32_t ms)
{
    uint32_t t0 = millis();
    while ((millis() - t0) < ms)
        BSP_WatchdogFeed();
}

/* required by lcd_st7789.c */
void lcd_delay_ms(uint32_t ms) { delay_ms(ms); }

/* ---- text ---------------------------------------------------------------- */
static void draw_char(uint16_t x, uint16_t y, char c, uint8_t s, uint16_t fg, uint16_t bg)
{
    static uint16_t buf[6 * 4 * 8 * 4];          /* up to scale 4 */
    const uint8_t *g = font5x7_glyph(c);
    uint16_t w = (uint16_t)(6u * s), h = (uint16_t)(8u * s);
    if (s > 4u) return;
    for (uint16_t py = 0; py < h; py++)
        for (uint16_t px = 0; px < w; px++) {
            uint16_t col = (uint16_t)(px / s), row = (uint16_t)(py / s);
            int on = col < 5u && row < 7u && ((g[col] >> row) & 1u);
            buf[py * w + px] = on ? fg : bg;
        }
    lcd_set_window(x, y, (uint16_t)(x + w - 1u), (uint16_t)(y + h - 1u));
    lcd_write_pixels(buf, (uint32_t)w * h);
}

static void draw_text(uint16_t x, uint16_t y, const char *t, uint8_t s, uint16_t fg, uint16_t bg)
{
    for (; *t; t++, x = (uint16_t)(x + 6u * s)) {
        if (x + 6u * s > BRD_LCD_WIDTH) break;
        draw_char(x, y, *t, s, fg, bg);
    }
}

/* ---- screen ---------------------------------------------------------------- */
static void draw_static(void)
{
    static const uint16_t bars[] = {
        RGB565(255, 0, 0), RGB565(0, 255, 0), RGB565(0, 0, 255),
        RGB565(255, 255, 0), RGB565(0, 255, 255), RGB565(255, 0, 255),
    };
    lcd_fill_rect(0, 0, BRD_LCD_WIDTH - 1u, BRD_LCD_HEIGHT - 1u, C_BLACK);
    draw_text(12, 16, "CONDUCKTOR", 3, C_YELLOW, C_BLACK);
    draw_text(12, 48, "SCREEN BASE 0.1", 2, C_GREY, C_BLACK);
    for (unsigned i = 0; i < 6u; i++)
        lcd_fill_rect((uint16_t)(i * 40u), 260, (uint16_t)(i * 40u + 39u), 319, bars[i]);
}

static void draw_values(uint32_t vin_mv, uint32_t up_s, uint32_t keys, unsigned bl)
{
    char line[24];
    snprintf(line, sizeof line, "VIN %2lu.%02lu V  ", (unsigned long)(vin_mv / 1000u),
             (unsigned long)((vin_mv % 1000u) / 10u));
    draw_text(12, 100, line, 2, C_WHITE, C_BLACK);
    snprintf(line, sizeof line, "UP  %lu S   ", (unsigned long)up_s);
    draw_text(12, 130, line, 2, C_WHITE, C_BLACK);
    snprintf(line, sizeof line, "KEY %lu   ", (unsigned long)keys);
    draw_text(12, 160, line, 2, C_WHITE, C_BLACK);
    snprintf(line, sizeof line, "BL  %u%%  ", bl);
    draw_text(12, 190, line, 2, C_WHITE, C_BLACK);
}

int main(void)
{
    static const uint8_t bl_levels[] = { 25, 50, 100 };
    unsigned bl_idx = 2;
    uint32_t keys = 0, last_draw = 0, last_key_ms = 0;
    int key_prev = 0;

    SCB->VTOR = 0x00006000u;           /* as the stock Reset_Handler does */
    app_info_keep();                   /* keep the image info table in the link */

    BSP_ClockInit();
    time_init();
    BSP_WatchdogFeed();
    BSP_GpioInit(1);                   /* keep SWD for the debug probe */
    BSP_PwmInit();
    BSP_LcdSpiInit();
    BSP_VinInit();

    lcd_init();
    draw_static();
    lcd_display_on();
    BSP_BacklightSet((uint16_t)(BRD_PWM_PERIOD * bl_levels[bl_idx] / 100u));

    for (;;) {
        uint32_t now = millis();
        BSP_WatchdogFeed();

        /* button: debounced edge */
        int key = BSP_KeyPressed();
        if (key && !key_prev && (now - last_key_ms) > 50u) {
            keys++;
            bl_idx = (bl_idx + 1u) % 3u;
            BSP_BacklightSet((uint16_t)(BRD_PWM_PERIOD * bl_levels[bl_idx] / 100u));
            BSP_Buzzer(BRD_BUZZER_PERIOD, 1);
            delay_ms(60);
            BSP_Buzzer(BRD_BUZZER_PERIOD, 0);
            last_key_ms = now;
        }
        key_prev = key;

        /* LED: triangle wave, 2 s period */
        uint32_t ph = now % 2000u;
        uint32_t lvl = ph < 1000u ? ph : 2000u - ph;
        BSP_LedSet((uint16_t)(lvl * BRD_LED_ON_COMPARE / 1000u));

        if ((now - last_draw) >= 250u) {
            last_draw = now;
            draw_values(BSP_VinRead_mV(), now / 1000u, keys, bl_levels[bl_idx]);
        }
    }
}
