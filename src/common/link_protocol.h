/*
 * link_protocol.h - framed byte link used between PC <-> host (USB HID) and
 * host <-> slave (USART2 on the 2.2.0.4 host, USART3 on the old GD32 build).
 * The same code is in both images. Command set: docs/power_board_protocol.md.
 *
 * Wire format:
 *     0xAA                      sync
 *     (src << 4) | (dst & 0xF)  address byte
 *     len                       payload length
 *     payload[len]              payload[0] is the command code
 *     sum8                      (addr + len + sum(payload)) & 0xFF
 * Every 0xAA after the sync byte (address, length, payload, checksum) is sent
 * twice. The receiver counts consecutive 0xAA bytes: an odd count followed by
 * another byte starts a new frame; an even count is one data byte 0xAA.
 *
 * Addresses: PC = 1, host = 2 (PC frames carry 0x12), slaves = 3 + index,
 * 0 = broadcast (accepted by every node).
 */
#ifndef LINK_PROTOCOL_H
#define LINK_PROTOCOL_H

#include <stdint.h>

#define LINK_SYNC      0xAAu
#define LINK_ADDR_PC   1u
#define LINK_ADDR_HOST 2u
#define LINK_ADDR_SLAVE(i) (3u + (i))
#define LINK_MAX_DATA  0x100u

/* Decoded frame. Field order matches the firmware's RAM layout. */
typedef struct {
    uint8_t  src;                 /* +0x000 high nibble of address byte */
    uint8_t  dst;                 /* +0x001 low nibble                  */
    uint8_t  len;                 /* +0x002                             */
    uint8_t  data[LINK_MAX_DATA]; /* +0x003 data[0] = command           */
    uint8_t  state;               /* +0x103 parser state                */
    uint32_t index;               /* +0x104                             */
    uint8_t  sum;                 /* +0x108                             */
    uint8_t  my_addr;             /* +0x109                             */
    uint8_t  sync_count;          /* +0x10A                             */
} link_frame_t;

/* Outgoing frame description: {src, dst, len, data...} */
typedef struct {
    uint8_t src;
    uint8_t dst;
    uint8_t len;
    uint8_t data[LINK_MAX_DATA];
} link_tx_t;

int            Link_EncodeFrame(const link_tx_t *tx, uint8_t *out);
link_frame_t  *Link_ParseByte(link_frame_t *rx, uint8_t byte);

#endif /* LINK_PROTOCOL_H */
