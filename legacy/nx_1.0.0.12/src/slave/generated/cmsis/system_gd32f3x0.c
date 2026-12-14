/*
 * generated/cmsis/system_gd32f3x0.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08009e28 .. 0x08009ee8
 */
#include "ghidra_types.h"

// ===== 08009e28 SystemInit

undefined4 SystemInit(void)

{
  uint *puVar1;
  undefined4 unaff_r7;
  
  puVar1 = DAT_08009ec8;
  *DAT_08009ec8 = *DAT_08009ec8 | 1;
  do {
  } while (-1 < (int)(*puVar1 << 0x1e));
  puVar1[1] = puVar1[1] & DAT_08009ecc;
  puVar1[1] = puVar1[1] & DAT_08009ed0;
  puVar1[1] = puVar1[1] & 0xff3fffff;
  *puVar1 = *puVar1 & DAT_08009ed4;
  puVar1[0xb] = puVar1[0xb] & 0xfffffff0;
  puVar1[0xc] = puVar1[0xc] & DAT_08009ed8;
  puVar1[0xd] = puVar1[0xd] & 0xfffffffe;
  puVar1[2] = 0;
  system_clock_config();
  *DAT_08009ee0 = DAT_08009edc;
  return unaff_r7;
}

// ===== 08009e82 system_clock_config

/* PLL from IRC8M/2 x12 = 48 MHz */

void system_clock_config(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08009ec8;
  DAT_08009ec8[1] = DAT_08009ec8[1];
  puVar1[1] = puVar1[1];
  puVar1[1] = puVar1[1];
  puVar1[1] = puVar1[1] & DAT_08009ee4;
  puVar1[1] = puVar1[1] | 0x280000;
  *puVar1 = *puVar1 | 0x1000000;
  do {
  } while (-1 < (int)(*puVar1 << 6));
  puVar1[1] = puVar1[1] & 0xfffffffc;
  puVar1[1] = puVar1[1] | 2;
  do {
  } while (-1 < (int)(puVar1[1] << 0x1c));
  return;
}

