/*
 * fonts.h - bitmap fonts of the conDUCKtor project (supErphoniX2 typeface),
 * ported to C from conDUCKtor include/gfx/fonts.h (FONT_SUPERPHONIX format).
 *
 * Fixed-width fonts, ASCII 32..126 plus two extra glyphs: 127 = Ohm sign,
 * 128 = degree sign (use GLYPH_OHM / GLYPH_DEGREE in string literals).
 *
 * Storage: every glyph row is a six-bit index into a table of row patterns
 * (rowPatterns); a glyph stores only the rows from its first to its last
 * non-blank one. The two-byte index entry of a character holds the offset of
 * its first row code (bits 0..9) and the index of its row span (bits 10..15)
 * in rowSpans (top row in bits 0..4, row count above). Read rows with
 * FontFindGlyph() and FontGlyphRow(); do not index the arrays directly.
 *
 * Roles, as in the conDUCKtor UI (include/ui/theme.hpp):
 *   Font_16x26  title font (screen titles, big numbers)
 *   Font_11x18  row font (list rows, values)
 *   Font_9x14   info font (secondary values, tables)
 *   Font_7x10   small font (notes, labels)
 */
#ifndef FONTS_H
#define FONTS_H

#include <stdint.h>

typedef struct {
    uint8_t         width;
    uint8_t         height;
    const uint8_t  *data;
    const uint8_t  *index;
    const uint16_t *rowPatterns;
    const uint16_t *rowSpans;
} FontDef;

#define FONT_FIRST_CHAR 32
#define FONT_LAST_CHAR  128

#define GLYPH_OHM    "\x7F"
#define GLYPH_DEGREE "\x80"

extern const FontDef Font_7x10;
extern const FontDef Font_9x14;
extern const FontDef Font_11x18;
extern const FontDef Font_16x26;

typedef struct {
    const uint8_t *bits;
    unsigned top;
    unsigned rows;
    unsigned first;    /* row index within the first group of four packed rows */
} FontGlyph;

/* The glyph of character code (glyph + FONT_FIRST_CHAR). */
static inline FontGlyph FontFindGlyph(const FontDef *f, unsigned glyph)
{
    const uint8_t *e = f->index + glyph * 2u;
    unsigned v = (unsigned)e[0] | (unsigned)e[1] << 8;
    unsigned span = f->rowSpans[v >> 10];
    unsigned off = v & 1023u;
    FontGlyph g;
    g.bits  = f->data + (off / 4u) * 3u;
    g.top   = span & 31u;
    g.rows  = span >> 5;
    g.first = off % 4u;
    return g;
}

/* Row y of a glyph: leftmost pixel in bit 15. Rows outside the stored ones are 0. */
static inline uint32_t FontGlyphRow(const FontDef *f, const FontGlyph *g, unsigned y)
{
    unsigned r = y - g->top;   /* wraps for y < top, so one compare covers both ends */
    unsigned bit, pair;
    const uint8_t *p;
    if (r >= g->rows) return 0;
    bit  = (g->first + r) * 6u;
    p    = g->bits + bit / 8u;
    pair = (unsigned)p[0] | (unsigned)p[1] << 8;
    return f->rowPatterns[(pair >> (bit % 8u)) & 63u];
}

#endif
