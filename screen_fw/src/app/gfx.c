/* gfx.c - see gfx.h */
#include <string.h>
#include "hal.h"
#include "gfx.h"

/* One glyph of the largest font, or one icon row band */
static uint16_t s_buf[16 * 26 > 24 * 24 ? 16 * 26 : 24 * 24];

void gfx_fill(int x, int y, int w, int h, uint16_t color)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > HAL_LCD_W) w = HAL_LCD_W - x;
    if (y + h > HAL_LCD_H) h = HAL_LCD_H - y;
    if (w > 0 && h > 0) hal_lcd_fill(x, y, w, h, color);
}

void gfx_frame(int x, int y, int w, int h, int t, uint16_t color)
{
    gfx_fill(x, y, w, t, color);
    gfx_fill(x, y + h - t, w, t, color);
    gfx_fill(x, y + t, t, h - 2 * t, color);
    gfx_fill(x + w - t, y + t, t, h - 2 * t, color);
}

static void draw_glyph(int x, int y, unsigned char c, const FontDef *f, uint16_t fg, uint16_t bg)
{
    unsigned w = f->width, h = f->height;
    FontGlyph g;
    if (c < FONT_FIRST_CHAR || c > FONT_LAST_CHAR) c = '?';
    g = FontFindGlyph(f, (unsigned)c - FONT_FIRST_CHAR);
    for (unsigned py = 0; py < h; py++) {
        uint32_t bits = FontGlyphRow(f, &g, py);
        uint16_t *p = &s_buf[py * w];
        for (unsigned px = 0; px < w; px++)
            p[px] = ((bits << px) & 0x8000u) ? fg : bg;
    }
    hal_lcd_blit(x, y, (int)w, (int)h, s_buf);
}

int gfx_text(int x, int y, const char *s, const FontDef *f, uint16_t fg, uint16_t bg)
{
    int x0 = x;
    if (y < 0 || y + f->height > HAL_LCD_H) return 0;
    for (; *s; s++) {
        if (x + f->width > HAL_LCD_W) break;
        if (x >= 0) draw_glyph(x, y, (unsigned char)*s, f, fg, bg);
        x += f->width;
    }
    return x - x0;
}

int gfx_text_w(const char *s, const FontDef *f)
{
    return (int)strlen(s) * f->width;
}

void gfx_field(int x, int y, int w, const char *s, const FontDef *f,
               uint16_t fg, uint16_t bg, int align)
{
    char buf[48];
    int n = (int)strlen(s), max = w / f->width, tw, tx;
    if (max > (int)sizeof buf - 1) max = (int)sizeof buf - 1;
    if (n > max) n = max;
    memcpy(buf, s, (size_t)n);
    buf[n] = 0;
    tw = n * f->width;
    tx = align == ALIGN_RIGHT ? x + w - tw : align == ALIGN_CENTER ? x + (w - tw) / 2 : x;
    if (tx > x) gfx_fill(x, y, tx - x, f->height, bg);
    gfx_text(tx, y, buf, f, fg, bg);
    if (tx + tw < x + w) gfx_fill(tx + tw, y, x + w - tx - tw, f->height, bg);
}

void gfx_icon(int x, int y, const char *const *rows, int n_rows, int scale,
              uint16_t fg, uint16_t bg)
{
    int w = (int)strlen(rows[0]);
    int bw = w * scale;
    int band = (int)(sizeof s_buf / sizeof s_buf[0]) / bw;   /* screen rows per blit */
    if (band < 1) return;
    for (int y0 = 0; y0 < n_rows * scale; y0 += band) {
        int bh = n_rows * scale - y0;
        if (bh > band) bh = band;
        for (int py = 0; py < bh; py++) {
            const char *r = rows[(y0 + py) / scale];
            for (int px = 0; px < bw; px++)
                s_buf[py * bw + px] = r[px / scale] == '#' ? fg : bg;
        }
        hal_lcd_blit(x, y + y0, bw, bh, s_buf);
    }
}

uint16_t gfx_blend(uint16_t a, uint16_t b, unsigned alpha)
{
    unsigned ra = a >> 11, ga = (a >> 5) & 63u, ba = a & 31u;
    unsigned rb = b >> 11, gb = (b >> 5) & 63u, bb = b & 31u;
    unsigned r = (ra * alpha + rb * (256u - alpha)) >> 8;
    unsigned g = (ga * alpha + gb * (256u - alpha)) >> 8;
    unsigned bl = (ba * alpha + bb * (256u - alpha)) >> 8;
    return (uint16_t)((r << 11) | (g << 5) | bl);
}
