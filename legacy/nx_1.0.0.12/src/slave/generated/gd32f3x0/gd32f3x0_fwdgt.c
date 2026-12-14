/*
 * generated/gd32f3x0/gd32f3x0_fwdgt.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08009dbc .. 0x08009e28
 */
#include "ghidra_types.h"

// ===== 08009dbc fwdgt_counter_reload

void fwdgt_counter_reload(void)

{
  *DAT_08009e20 = 0xaaaa;
  return;
}

// ===== 08009dd0 fwdgt_config

undefined4 fwdgt_config(uint param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = DAT_08009e24;
  puVar1 = DAT_08009e20;
  *DAT_08009e20 = 0x5555;
  iVar3 = iVar4;
  do {
    iVar3 = iVar3 + -1;
    if (iVar3 == 0) break;
  } while ((puVar1[3] & 1) != 0);
  if ((puVar1[3] & 1) == 0) {
    puVar1[1] = param_2;
    do {
      iVar4 = iVar4 + -1;
      if (iVar4 == 0) break;
    } while ((puVar1[3] & 2) != 0);
    if ((puVar1[3] & 2) == 0) {
      puVar1[2] = param_1 & 0xfff;
      *puVar1 = 0xaaaa;
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

