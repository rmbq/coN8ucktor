/*
 * generated/usb/usb_mem.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08022a04 .. 0x08022a4c
 */
#include "ghidra_types.h"

// ===== 08022a04 UserToPMABufferCopy

/* USB library */

void UserToPMABufferCopy(undefined2 *param_1,int param_2,int param_3)

{
  undefined2 *puVar1;
  int iVar2;
  
  puVar1 = (undefined2 *)(&DAT_40006000 + param_2 * 2);
  for (iVar2 = param_3 + 1 >> 1; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = *param_1;
    param_1 = param_1 + 1;
    puVar1 = puVar1 + 2;
  }
  return;
}

// ===== 08022a2c PMAToUserBufferCopy

/* USB library */

void PMAToUserBufferCopy(undefined2 *param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)(&DAT_40006000 + param_2 * 2);
  for (iVar2 = param_3 + 1 >> 1; iVar2 != 0; iVar2 = iVar2 + -1) {
    *param_1 = (short)*puVar1;
    param_1 = param_1 + 1;
    puVar1 = puVar1 + 1;
  }
  return;
}

