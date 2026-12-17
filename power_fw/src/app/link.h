/*
 * link.h - stock screen <-> power board protocol (docs/power_board_protocol.md).
 * Commands answered: 00, D0, D2, D4, D6 (own extension: per-slot jobs), E0, F0.
 * FE and AC never do anything.
 */
#ifndef LINK_H
#define LINK_H
#include <stdint.h>

void link_init(void);
void link_poll(uint32_t now_ms);
int  link_address(void);                  /* 0 = none */
uint32_t link_last_d4_ms(void);
int  link_d4_seen(void);

/* 8 bytes of the vendor bootloader info table (docs/power_board_bootloader.md 3).
 * The simulator build returns zeros. */
void link_bootinfo(uint8_t out[8]);
#endif
