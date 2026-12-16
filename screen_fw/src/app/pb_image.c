/*
 * pb_image.c - access to the embedded power board image (see pb_image.h).
 *
 * The image bytes come from power_image_data.h, which scripts/power_image.py
 * writes into the build directory and which defines HAVE_POWER_IMAGE.
 */
#include <stddef.h>
#include "pb_image.h"

#ifdef HAVE_POWER_IMAGE
#include "power_image_data.h"      /* power_image_data[PB_IMG_SIZE] */
#endif

#define INFO_MAGIC 0xAA55CC33u

static uint32_t le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* The same checks as the stock screen firmware makes on its NXSLAVEP copy,
 * plus base and size: the update always uses 0x3800 / 0xB000. */
static int check(const uint8_t *img, pb_image_t *out)
{
    uint32_t table = le32(img + 7u * 4u);          /* vector slot 7 */
    uint32_t sum = 0;
    const uint8_t *t;

    if (table < PB_IMG_BASE || table > PB_IMG_BASE + PB_IMG_SIZE - 28u || (table & 3u)) return 0;
    t = img + (table - PB_IMG_BASE);
    if (le32(t) != INFO_MAGIC) return 0;
    if (le32(t + 0x14) != PB_IMG_BASE || le32(t + 0x18) != PB_IMG_SIZE) return 0;

    for (uint32_t i = 0; i < PB_IMG_SIZE; i += 4) sum += le32(img + i);
    out->data = img;
    for (int i = 0; i < 4; i++) out->version[i] = t[0x10 + i];
    out->sum = sum;
    return 1;
}

const pb_image_t *pb_image(void)
{
#ifdef HAVE_POWER_IMAGE
    static pb_image_t s_img;
    static int8_t s_state;                         /* 0 unchecked, 1 valid, -1 invalid */
    if (s_state == 0) s_state = check(power_image_data, &s_img) ? 1 : -1;
    return s_state > 0 ? &s_img : NULL;
#else
    return NULL;
#endif
}
