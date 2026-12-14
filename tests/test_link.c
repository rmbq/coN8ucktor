/* Host-side check of src/common/link_protocol.c against frames built the way
 * ISD Go (SmartLink.ConstructTxDataFrame) builds them. Build:
 *   gcc -Wall -Wextra -I src/common tests/test_link.c src/common/link_protocol.c -o test_link
 */
#include <stdio.h>
#include <string.h>
#include "link_protocol.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static int parse_all(link_frame_t *rx, const uint8_t *b, int n, link_frame_t **out)
{
    int frames = 0;
    for (int i = 0; i < n; i++) {
        link_frame_t *f = Link_ParseByte(rx, b[i]);
        if (f) { *out = f; frames++; }
    }
    return frames;
}

int main(void)
{
    /* ISD Go TestLinker: AA 12 01 00 13 */
    link_tx_t tx = { LINK_ADDR_PC, LINK_ADDR_HOST, 1, { 0x00 } };
    uint8_t buf[600];
    int n = Link_EncodeFrame(&tx, buf);
    const uint8_t want1[] = { 0xAA, 0x12, 0x01, 0x00, 0x13 };
    CHECK(n == 5 && memcmp(buf, want1, 5) == 0);

    /* ISD Go RebootToApp: AA 12 02 FC CA, sum = 0x12+2+0xFC+0xCA = 0x1DA -> DA */
    link_tx_t tx2 = { 1, 2, 2, { 0xFC, 0xCA } };
    n = Link_EncodeFrame(&tx2, buf);
    const uint8_t want2[] = { 0xAA, 0x12, 0x02, 0xFC, 0xCA, 0xDA };
    CHECK(n == 6 && memcmp(buf, want2, 6) == 0);

    /* Payload containing 0xAA is escaped and decoded back */
    link_tx_t tx3 = { 1, 2, 3, { 0xF0, 0xAA, 0x55 } };
    n = Link_EncodeFrame(&tx3, buf);
    CHECK(n == 8);   /* AA 12 03 F0 AA AA 55 sum */
    link_frame_t rx; memset(&rx, 0, sizeof rx); rx.my_addr = LINK_ADDR_HOST;
    link_frame_t *f = 0;
    CHECK(parse_all(&rx, buf, n, &f) == 1);
    CHECK(f && f->src == 1 && f->dst == 2 && f->len == 3 &&
          f->data[0] == 0xF0 && f->data[1] == 0xAA && f->data[2] == 0x55);

    /* Frame for another address is ignored; broadcast (dst 0) is accepted */
    link_tx_t tx4 = { 2, 5, 1, { 0xD4 } };
    n = Link_EncodeFrame(&tx4, buf);
    memset(&rx, 0, sizeof rx); rx.my_addr = 3; f = 0;
    CHECK(parse_all(&rx, buf, n, &f) == 0);
    link_tx_t tx5 = { 2, 0, 1, { 0xD0 } };
    n = Link_EncodeFrame(&tx5, buf);
    CHECK(parse_all(&rx, buf, n, &f) == 1);

    /* Corrupted checksum is rejected */
    n = Link_EncodeFrame(&tx2, buf);
    buf[n - 1] ^= 1;
    memset(&rx, 0, sizeof rx); rx.my_addr = 2; f = 0;
    CHECK(parse_all(&rx, buf, n, &f) == 0);

    printf(fails ? "%d failure(s)\n" : "all link tests passed\n", fails);
    return fails != 0;
}
