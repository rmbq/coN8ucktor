/*
 * pb_sim.h - simulated stock power boards for the PC simulator.
 *
 * Up to three boards on one bus speak the real protocol
 * (docs/power_board_protocol.md): frames from the screen are parsed with
 * Link_ParseByte, replies built with Link_EncodeFrame. Each board has 8 slots
 * with a simple battery model (see pb_sim.c).
 *
 * Global slot numbers are 0..23: board = slot / 8.
 */
#ifndef PB_SIM_H
#define PB_SIM_H

#include <stdint.h>

#define PBSIM_MAX_BOARDS 3

void pbsim_init(int boards);
void pbsim_set_boards(int n);       /* also drops every address: the screen rediscovers */
int  pbsim_boards(void);
void pbsim_set_speed(int x);        /* model time = real time * x, 1..120 */
int  pbsim_speed(void);
void pbsim_step(uint32_t now_ms);   /* advance the battery models to now */

/* Bus: bytes from the screen board, bytes to it */
void pbsim_rx(const uint8_t *data, int len);
int  pbsim_tx_read(uint8_t *buf, int max);

/* Batteries. chem is a power board type code (1 LiHv, 2 Li-Ion, 3 LiFePO4,
 * 5 NiZn, 7 Eneloop, 8 NiCd, 9 NiMH) or 0 for "what the board is set to";
 * soc_pct < 0 picks a default. */
int  pbsim_insert(int slot, int chem, int soc_pct);
void pbsim_remove(int slot);
int  pbsim_present(int slot);
void pbsim_toggle(int slot);
void pbsim_heat(int slot);          /* push the cell temperature over the 61 C trip */
void pbsim_fault(int slot, int reason);   /* power_fw stage fault (D5 s[31] reason 1..15): off and absent for 10 s */
int  pbsim_parse_chem(const char *name);   /* "nimh", "liion", ... -> code, -1 unknown */

/* Bootloader (board 0..2). A board starts with the stock application 1.2.0.7. */
void pbsim_enter_boot(int board);           /* as after a cut-off update: erased, in the bootloader */
void pbsim_fail_writes(int board, int n);   /* the next n F4 writes answer status 1 */
int  pbsim_board_info(int board, uint8_t version[4]);  /* 1 = in bootloader, 0 = application */

/* Per-slot jobs (D6, power_fw extension): every board takes them unless set
 * to behave like the stock firmware (rediscovered). */
void pbsim_set_stock(int board, int on);

#endif
