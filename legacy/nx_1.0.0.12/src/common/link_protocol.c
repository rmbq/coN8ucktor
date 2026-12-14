/*
 * link_protocol.c - reconstructed from host functions
 *   Link_PutByte     0x0801AE26
 *   Link_EncodeFrame 0x0801AE38
 *   Link_ParseByte   0x0801AEA4
 * and cross-checked against ISD Go SmartLink.ConstructTxDataFrame /
 * RxDataProcess. The slave image contains the same parser.
 */
#include "link_protocol.h"

enum {
    RX_IDLE = 0,     /* rbpsWaitSync   */
    RX_ADDR = 1,     /* rbpsWaitAddres */
    RX_LEN  = 2,     /* rbpsWaitLength */
    RX_DATA = 3,     /* rbpsWaitData   */
    RX_SUM  = 4,     /* rbpsWaitChkSum */
    RX_DONE = 5,
};

/* Write one byte; 0xAA is doubled so it cannot be taken for a sync byte. */
static uint8_t *Link_PutByte(uint8_t value, uint8_t *p)
{
    *p++ = value;
    if (value == LINK_SYNC)
        *p++ = LINK_SYNC;
    return p;
}

/* Returns the number of bytes written to out. */
int Link_EncodeFrame(const link_tx_t *tx, uint8_t *out)
{
    uint8_t addr = (uint8_t)((tx->src << 4) | (tx->dst & 0x0F));
    uint8_t sum  = (uint8_t)(addr + tx->len);
    uint8_t *p   = out;

    *p++ = LINK_SYNC;
    p = Link_PutByte(addr, p);
    p = Link_PutByte(tx->len, p);
    for (unsigned i = 0; i < tx->len; i++) {
        sum = (uint8_t)(sum + tx->data[i]);
        p = Link_PutByte(tx->data[i], p);
    }
    p = Link_PutByte(sum, p);
    return (int)(p - out);
}

/* Feed one received byte. Returns rx when a complete, valid frame addressed
 * to this node (or broadcast) is available, otherwise NULL. */
link_frame_t *Link_ParseByte(link_frame_t *rx, uint8_t byte)
{
    if (byte == LINK_SYNC) {
        rx->sync_count++;
        if (rx->sync_count & 1)          /* odd: wait for the next byte */
            return 0;
        /* even: escaped data byte 0xAA, fall through */
    } else {
        if (rx->sync_count & 1)          /* lone 0xAA was a sync */
            rx->state = RX_ADDR;
        rx->sync_count = 0;
    }

    switch (rx->state) {
    case RX_IDLE:
        break;
    case RX_ADDR: {
        uint8_t dst = byte & 0x0F;
        if (dst == rx->my_addr || dst == 0) {
            rx->state = RX_LEN;
            rx->dst   = dst;
            rx->src   = byte >> 4;
            rx->sum   = byte;
        } else {
            rx->state = RX_IDLE;
        }
        break;
    }
    case RX_LEN:
        rx->index = 0;
        rx->len   = byte;
        rx->sum   = (uint8_t)(rx->sum + byte);
        rx->state = RX_DATA;
        break;
    case RX_DATA:
        rx->data[rx->index] = byte;
        rx->sum = (uint8_t)(rx->sum + byte);
        if (++rx->index >= rx->len)
            rx->state = RX_SUM;
        break;
    case RX_SUM:
        rx->state = (byte == rx->sum) ? RX_DONE : RX_IDLE;
        break;
    default:
        rx->state = RX_IDLE;
        break;
    }

    if (rx->state == RX_DONE) {
        rx->state = RX_IDLE;
        return rx;
    }
    return 0;
}
