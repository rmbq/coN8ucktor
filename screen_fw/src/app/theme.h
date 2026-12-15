/*
 * theme.h - colour palette, ported from the conDUCKtor project
 * (include/ui/theme.hpp).
 *
 * The conDUCKtor palette is built in OKLCH around the accent #FF69B5: the
 * neutrals are dark greys tinted with the accent hue, the state colours share
 * one lightness and chroma band (charging mint, discharging azure, warning
 * yellow, fault coral). The values are the nearest RGB565 colours.
 *
 * The ISDT N8 shows one colour per task (charge, discharge, analysis,
 * activation, done, empty). Those are mapped onto the palette:
 *   charge      -> Charging (mint)
 *   discharge   -> Discharging (azure)
 *   analysis    -> Warn (yellow)
 *   activation  -> Activate (lavender, hue ~300, added in the same band)
 *   done        -> Accent (pink) with a tick
 *   fault end   -> Fault (coral)
 *   empty slot  -> ButtonBg (tinted grey)
 */
#ifndef THEME_H
#define THEME_H

#include <stdint.h>

#define RGB(r, g, b) ((uint16_t)((((r) & 0xF8u) << 8) | (((g) & 0xFCu) << 3) | ((b) >> 3)))

/* conDUCKtor theme */
#define TH_BG           RGB(33, 28, 33)
#define TH_HEADER_BG    RGB(24, 16, 24)
#define TH_FG           RGB(247, 243, 247)
#define TH_DIM          RGB(173, 150, 156)
#define TH_SEPARATOR    RGB(57, 44, 49)
#define TH_SELECTED     RGB(82, 36, 57)
#define TH_PRESSED      RGB(140, 52, 99)
#define TH_ACCENT       RGB(0xFF, 0x69, 0xB5)
#define TH_BUTTON_BG    RGB(74, 52, 57)
#define TH_CHART_BG     RGB(16, 12, 16)
#define TH_CHART_GRID   RGB(49, 36, 41)
#define TH_CHARGING     RGB(99, 223, 156)
#define TH_DISCHARGING  RGB(90, 199, 247)
#define TH_WARN         RGB(255, 211, 82)
#define TH_FAULT        RGB(247, 93, 82)

/* Added for the N8 task colours, same lightness/chroma band as the states */
#define TH_ACTIVATE     RGB(189, 158, 255)

#endif
