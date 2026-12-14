/*
 * generated/gd32f3x0/gd32f3x0_fmc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08009258 .. 0x08009366
 */
#include "ghidra_types.h"

// ===== 08009258 fmc_unlock

void fmc_unlock(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08009310;
  if ((int)(DAT_08009310[3] << 0x18) < 0) {
    *DAT_08009310 = DAT_08009314;
    *puVar1 = DAT_08009318;
  }
  return;
}

// ===== 08009270 fmc_lock

void fmc_lock(void)

{
  *DAT_0800931c = *DAT_0800931c | 0x80;
  return;
}

// ===== 0800927e fmc_page_erase

void fmc_page_erase(uint param_1)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = fmc_ready_wait(0xf0000);
  puVar1 = DAT_0800931c;
  if (iVar2 == 0) {
    *DAT_0800931c = *DAT_0800931c | 2;
    puVar1[1] = param_1;
    *puVar1 = *puVar1 | 0x40;
    fmc_ready_wait(0xf0000);
    *puVar1 = *puVar1 & 0xfffffffd;
  }
  return;
}

// ===== 080092b6 fmc_word_program

void fmc_word_program(undefined4 *param_1,undefined4 param_2)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = fmc_ready_wait(0xf0000);
  puVar1 = DAT_0800931c;
  if (iVar2 == 0) {
    *DAT_0800931c = *DAT_0800931c | 1;
    *param_1 = param_2;
    fmc_ready_wait(0xf0000);
    *puVar1 = *puVar1 & 0xfffffffe;
  }
  return;
}

// ===== 080092e6 fmc_flag_clear

void fmc_flag_clear(undefined4 param_1)

{
  *DAT_08009320 = param_1;
  return;
}

// ===== 080092ec fmc_state_get

undefined4 fmc_state_get(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (*DAT_08009320 << 0x1f < 0) {
    return 1;
  }
  if (*DAT_08009320 << 0x1b < 0) {
    return 3;
  }
  if (*DAT_08009320 << 0x1d < 0) {
    uVar1 = 2;
  }
  return uVar1;
}

// ===== 08009324 fmc_ready_wait

int fmc_ready_wait(int param_1)

{
  int iVar1;
  
  do {
    iVar1 = fmc_state_get();
    param_1 = param_1 + -1;
    if (iVar1 != 1) break;
  } while (param_1 != 0);
  if (iVar1 == 1) {
    iVar1 = 4;
  }
  return iVar1;
}

