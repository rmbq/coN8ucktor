/*
 * generated/cmsis/system_stm32f10x.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08021db4 .. 0x08021f14
 */
#include "ghidra_types.h"

// ===== 08021db4 SystemInit

/* CMSIS SystemInit (RCC clock setup) */

undefined4 SystemInit(void)

{
  uint *puVar1;
  undefined4 unaff_r7;
  
  puVar1 = DAT_08021ef8;
  *DAT_08021ef8 = *DAT_08021ef8 | 1;
  puVar1[1] = puVar1[1] & DAT_08021efc;
  *puVar1 = *puVar1 & DAT_08021f00;
  *puVar1 = *puVar1 & 0xfffbffff;
  puVar1[1] = puVar1[1] & 0xff80ffff;
  puVar1[2] = 0x9f0000;
  SetSysClock();
  *DAT_08021f08 = DAT_08021f04;
  return unaff_r7;
}

// ===== 08021df2 SetSysClock

/* PLL configuration */

void SetSysClock(void)

{
  uint *puVar1;
  uint *puVar2;
  uint *puVar3;
  int local_4;
  
  puVar1 = DAT_08021ef8;
  local_4 = 0;
  *DAT_08021ef8 = *DAT_08021ef8 | 0x10000;
  puVar3 = DAT_08021f0c;
  puVar2 = DAT_08021ef8;
  do {
    local_4 = local_4 + 1;
    if ((*puVar1 & 0x20000) != 0) break;
  } while (local_4 != 0xffff);
  if ((*puVar1 >> 0x11 & 1) == 1) {
    *DAT_08021f0c = *DAT_08021f0c | 0x10;
    *puVar3 = *puVar3 & 0xfffffffc;
    *puVar3 = *puVar3 | 2;
    puVar1[1] = puVar1[1];
    puVar1[1] = puVar1[1];
    puVar1[1] = puVar1[1] | 0x400;
    puVar1[1] = puVar1[1] & 0xff00ffff;
    puVar1[1] = puVar1[1] | 0xfb0000;
    *puVar1 = *puVar1 | 0x1000000;
    do {
    } while (-1 < (int)(*puVar1 << 6));
    puVar1[1] = puVar1[1] & 0xfffffffc;
    puVar1[1] = puVar1[1] | 2;
    do {
    } while ((puVar1[1] & 0xc) != 8);
    return;
  }
  DAT_08021ef8[1] = DAT_08021ef8[1];
  puVar2[1] = puVar2[1];
  puVar2[1] = puVar2[1] | 0x400;
  puVar2[1] = puVar2[1] & 0xff00ffff;
  puVar2[1] = puVar2[1] | DAT_08021f10;
  *puVar2 = *puVar2 | 0x1000000;
  do {
  } while (-1 < (int)(*puVar2 << 6));
  puVar2[1] = puVar2[1] & 0xfffffffc;
  puVar2[1] = puVar2[1] | 2;
  do {
  } while ((puVar2[1] & 0xc) != 8);
  return;
}

