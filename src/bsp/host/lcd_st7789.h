#ifndef LCD_ST7789_H
#define LCD_ST7789_H

#include <stdint.h>

void lcd_init(void);
void lcd_display_on(void);
void lcd_cmd(uint8_t c);
void lcd_data(uint8_t d);
void lcd_repeat16(uint16_t v, uint32_t n);
void lcd_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void lcd_fill_rect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t rgb565);
void lcd_write_pixels(const uint16_t *px, uint32_t n);

#endif
