/*
 * lcd_st7789.c - LCD driver for the N Series screen board, register level.
 *
 * Mirrors the vendor functions Lcd_WriteCommand/Lcd_WriteData/Lcd_WritePixels/
 * Lcd_SetWindow/Lcd_InitController (0x18F96..0x19058) exactly: same pins,
 * same SPI4 register accesses, same init sequence. Call BSP_GpioInit() and
 * BSP_LcdSpiInit() first. Only depends on board_host.h and a ms delay.
 */
#include <stdint.h>
#include "board_host.h"
#include "lcd_st7789.h"

/* HC32F460-compatible register addresses (DT52048) used by the vendor code */
#define SPI4_DR     (*(volatile uint32_t *)(BRD_LCD_SPI_BASE + 0x00u))
#define SPI4_SR     (*(volatile uint32_t *)(BRD_LCD_SPI_BASE + 0x14u))
#define SPI4_CFG2   (*(volatile uint32_t *)(BRD_LCD_SPI_BASE + 0x18u))
#define SPI_SR_IDLNF  (1u << 1)     /* busy (not idle) */
#define SPI_SR_TDEF   (1u << 5)     /* TX buffer empty */
#define SPI_DSIZE_MSK (0xFu << 8)
#define SPI_DSIZE_8   (0x4u << 8)
#define SPI_DSIZE_16  (0xCu << 8)

#define PORTB_POSR  (*(volatile uint16_t *)0x40053818u)   /* set bits   */
#define PORTB_PORR  (*(volatile uint16_t *)0x4005381Au)   /* reset bits */

#define CS_LOW()    (PORTB_PORR = BRD_LCD_CS_PIN)
#define CS_HIGH()   (PORTB_POSR = BRD_LCD_CS_PIN)
#define DC_CMD()    (PORTB_PORR = BRD_LCD_DC_PIN)
#define DC_DATA()   (PORTB_POSR = BRD_LCD_DC_PIN)
#define RST_LOW()   (PORTB_PORR = BRD_LCD_RST_PIN)
#define RST_HIGH()  (PORTB_POSR = BRD_LCD_RST_PIN)

extern void lcd_delay_ms(uint32_t ms);    /* provide (vTaskDelay or busy wait) */

static void spi_put(uint16_t v)
{
    while (!(SPI4_SR & SPI_SR_TDEF)) { }
    SPI4_DR = v;
}

static void spi_wait_idle(void)
{
    while (SPI4_SR & SPI_SR_IDLNF) { }
}

static void spi_width(uint32_t dsize)
{
    SPI4_CFG2 = (SPI4_CFG2 & ~SPI_DSIZE_MSK) | dsize;
}

void lcd_cmd(uint8_t c)
{
    DC_CMD();
    CS_LOW();
    spi_put(c);
    spi_wait_idle();
    CS_HIGH();
}

void lcd_data(uint8_t d)
{
    DC_DATA();
    CS_LOW();
    spi_put(d);
    spi_wait_idle();
    CS_HIGH();
}

/* Send the same 16-bit value n times (window coordinates and fills). */
void lcd_repeat16(uint16_t v, uint32_t n)
{
    spi_width(SPI_DSIZE_16);
    DC_DATA();
    CS_LOW();
    while (n--)
        spi_put(v);
    spi_wait_idle();
    CS_HIGH();
    spi_width(SPI_DSIZE_8);
}

void lcd_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    lcd_cmd(0x2A);
    lcd_repeat16(x0, 1);
    lcd_repeat16(x1, 1);
    lcd_cmd(0x2B);
    lcd_repeat16(y0, 1);
    lcd_repeat16(y1, 1);
    lcd_cmd(0x2C);
}

void lcd_fill_rect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t rgb565)
{
    lcd_set_window(x0, y0, x1, y1);
    lcd_repeat16(rgb565, (uint32_t)(x1 - x0 + 1u) * (uint32_t)(y1 - y0 + 1u));
}

/* Stream a buffer of RGB565 pixels into the current window. */
void lcd_write_pixels(const uint16_t *px, uint32_t n)
{
    spi_width(SPI_DSIZE_16);
    DC_DATA();
    CS_LOW();
    while (n--)
        spi_put(*px++);
    spi_wait_idle();
    CS_HIGH();
    spi_width(SPI_DSIZE_8);
}

static void seq(uint8_t cmd, const uint8_t *d, unsigned n)
{
    lcd_cmd(cmd);
    for (unsigned i = 0; i < n; i++)
        lcd_data(d[i]);
}

void lcd_init(void)
{
    static const uint8_t porch[] = { 0x0C, 0x0C, 0x00, 0x33, 0x33 };
    static const uint8_t gamma_p[] = { 0xD0, 0x00, 0x05, 0x0D, 0x0F, 0x2B, 0x3B,
                                       0x44, 0x4A, 0x18, 0x0F, 0x0B, 0x1F, 0x22 };
    static const uint8_t gamma_n[] = { 0xD0, 0x00, 0x05, 0x0D, 0x10, 0x2B, 0x3D,
                                       0x54, 0x50, 0x2F, 0x1F, 0x1F, 0x1F, 0x23 };
    static const uint8_t pwr[] = { 0xA4, 0xA1 };

    lcd_delay_ms(10);
    RST_HIGH(); lcd_delay_ms(10);
    RST_LOW();  lcd_delay_ms(10);
    RST_HIGH(); lcd_delay_ms(10);

    lcd_cmd(0x11);                       /* sleep out */
    lcd_delay_ms(120);
    seq(0xB2, porch, sizeof porch);
    lcd_cmd(0xB7); lcd_data(0x35);
    lcd_cmd(0x3A); lcd_data(0x05);       /* RGB565 */
    lcd_cmd(0x36); lcd_data(0xC0);       /* MADCTL MY|MX, portrait 240x320 */
    lcd_cmd(0x21);                       /* inversion on */
    lcd_cmd(0xBB); lcd_data(0x1C);
    lcd_cmd(0xC2); lcd_data(0x01);
    lcd_cmd(0xC3); lcd_data(0x55);
    lcd_cmd(0xC4); lcd_data(0x20);
    lcd_cmd(0xC6); lcd_data(0x0F);
    seq(0xD0, pwr, sizeof pwr);
    seq(0xE0, gamma_p, sizeof gamma_p);
    seq(0xE1, gamma_n, sizeof gamma_n);
    lcd_cmd(0x28);                       /* display off, as the vendor leaves it */
}

void lcd_display_on(void)
{
    lcd_cmd(0x29);
}
