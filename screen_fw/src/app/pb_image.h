/*
 * pb_image.h - the power board application image carried by this firmware,
 * for the power board update (pb_client.c, docs/power_board_bootloader.md).
 *
 * The image is the padded power_fw build (power_fw/.pio/build/power/
 * firmware_padded.bin): the update region 0x3800..0xE7FF of the power board,
 * 0xB000 bytes. scripts/power_image.py embeds it at build time; a build
 * without it has no image and pb_image() returns NULL.
 */
#ifndef PB_IMAGE_H
#define PB_IMAGE_H

#include <stdint.h>

#define PB_IMG_BASE  0x00003800u   /* power board flash address of byte 0  */
#define PB_IMG_SIZE  0x0000B000u   /* update region, erased and written    */
#define PB_IMG_PAGE  0x80u         /* bytes per F4 write                    */
#define PB_IMG_PAGES (PB_IMG_SIZE / PB_IMG_PAGE)

typedef struct {
    const uint8_t *data;           /* PB_IMG_SIZE bytes                     */
    uint8_t        version[4];     /* software version from the info table  */
    uint32_t       sum;            /* F6 sum: 32-bit sum of the LE words    */
} pb_image_t;

/* The embedded image, or NULL when the build has none or its image
 * information table is not valid (magic 0xAA55CC33, base 0x3800, size
 * 0xB000, found through vector slot 7). */
const pb_image_t *pb_image(void);

#endif
