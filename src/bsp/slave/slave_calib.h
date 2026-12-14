/*
 * slave_calib.h - factory calibration block of the N Series power board,
 * as stored by NXSLAVEP 1.2.0.7 (Calib_Load 0x65C4, Calib_Checksum 0x65F0,
 * Calib_ClampGains 0x657A). Header-only, no driver dependency.
 *
 * The block lives in its own 512-byte flash sector at 0xFC00. The stock
 * application only reads it; it is rewritten only by the factory calibration
 * (host command FE 10 and the per-slot steps) and by host command AC.
 * Read it in place and never erase that sector.
 */
#ifndef SLAVE_CALIB_H
#define SLAVE_CALIB_H

#include <stdint.h>
#include <string.h>

#define SCAL_FLASH_ADDR    0x0000FC00u
#define SCAL_SIZE          0x30u
#define SCAL_MARKER        0xAA55u
#define SCAL_ONE_Q14       0x4000u
#define SCAL_MAX_DEV       0x0CCDu     /* gains off by >= 20 % are rejected */

/* Settings block of the stock firmware (host power budget etc.), not needed */
#define SSET_FLASH_ADDR    0x0000FE00u

typedef struct {
    uint16_t checksum;      /* 0x00: sum of bytes 0x02..0x2F, 16-bit */
    uint16_t gain_misc;     /* 0x02: Q14, use not traced */
    uint16_t gainV[8];      /* 0x04: battery voltage gain per slot, Q14 */
    uint16_t gainI[8];      /* 0x14: battery current gain per slot, Q14 */
    uint8_t  id[6];         /* 0x24: written by host command AC (unit id, inferred) */
    uint16_t reserved;      /* 0x2A..0x2D */
    uint16_t reserved2;
    uint16_t marker;        /* 0x2E: 0xAA55 */
} scal_block_t;

typedef char scal_size_check[(sizeof(scal_block_t) == SCAL_SIZE) ? 1 : -1];

static inline uint16_t scal_checksum(const scal_block_t *c)
{
    const uint8_t *p = (const uint8_t *)c + 2;
    uint16_t s = 0;
    for (unsigned i = 0; i < SCAL_SIZE - 2u; i++) s = (uint16_t)(s + p[i]);
    return s;
}

/* 1 if marker and checksum match, as Calib_Load requires */
static inline int scal_is_valid(const scal_block_t *c)
{
    return c->marker == SCAL_MARKER && c->checksum == scal_checksum(c);
}

static inline uint16_t scal_clamp_one(uint16_t g)
{
    int32_t d = (int32_t)SCAL_ONE_Q14 - (int32_t)g;
    if (d < 0) d = -d;
    return (d >= (int32_t)SCAL_MAX_DEV) ? (uint16_t)SCAL_ONE_Q14 : g;
}

/* Calib_ClampGains: any gain off by 20 % or more becomes 1.0 */
static inline void scal_clamp(scal_block_t *c)
{
    c->gain_misc = scal_clamp_one(c->gain_misc);
    for (unsigned n = 0; n < 8; n++) {
        c->gainV[n] = scal_clamp_one(c->gainV[n]);
        c->gainI[n] = scal_clamp_one(c->gainI[n]);
    }
}

static inline void scal_defaults(scal_block_t *c)
{
    memset(c, 0, sizeof *c);
    c->gain_misc = SCAL_ONE_Q14;
    for (unsigned n = 0; n < 8; n++) { c->gainV[n] = SCAL_ONE_Q14; c->gainI[n] = SCAL_ONE_Q14; }
}

/* Same behaviour as Calib_Load: copy, check, fall back to 1.0, clamp.
 * src: SCAL_FLASH_ADDR on the target, or a buffer for host-side tests.
 * Returns 1 when the stored block was valid. */
static inline int scal_load(scal_block_t *out, const void *src)
{
    memcpy(out, src, sizeof *out);
    int ok = scal_is_valid(out);
    if (!ok) scal_defaults(out);
    scal_clamp(out);
    return ok;
}

#endif /* SLAVE_CALIB_H */
