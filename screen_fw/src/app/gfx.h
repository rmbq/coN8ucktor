/*
 * gfx.h - drawing on top of hal_lcd_fill / hal_lcd_blit.
 *
 * There is no frame buffer (the board has 188 KB of RAM and the screen alone
 * would take 150 KB): every call draws straight to the LCD. Text is drawn
 * glyph by glyph with its background, so a value can be overwritten in place
 * without clearing it first (no flicker). gfx_field() additionally fills the
 * rest of a fixed-width field, so a shorter new text erases the old one.
 *
 * Fonts: fonts.h (conDUCKtor supErphoniX2 fonts). Colours: theme.h.
 */
#ifndef GFX_H
#define GFX_H

#include <stdint.h>
#include "fonts.h"
#include "theme.h"

enum { ALIGN_LEFT, ALIGN_CENTER, ALIGN_RIGHT };

void gfx_fill(int x, int y, int w, int h, uint16_t color);
void gfx_frame(int x, int y, int w, int h, int t, uint16_t color);

/* Opaque text; returns the width drawn. */
int  gfx_text(int x, int y, const char *s, const FontDef *f, uint16_t fg, uint16_t bg);
int  gfx_text_w(const char *s, const FontDef *f);

/* Text aligned in a field w pixels wide and one font high; the rest of the
 * field is filled with bg. Text wider than the field is cut. */
void gfx_field(int x, int y, int w, const char *s, const FontDef *f,
               uint16_t fg, uint16_t bg, int align);

/* Two-colour picture given as strings: '#' = fg, anything else = bg. All rows
 * have the width of the first one. scale >= 1 repeats each pixel. */
void gfx_icon(int x, int y, const char *const *rows, int n_rows, int scale,
              uint16_t fg, uint16_t bg);

/* Mix of a and b, alpha 0 (= b) .. 256 (= a). */
uint16_t gfx_blend(uint16_t a, uint16_t b, unsigned alpha);

#endif
