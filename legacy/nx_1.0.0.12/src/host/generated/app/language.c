/*
 * generated/app/language.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08012a10 .. 0x08012aa4
 */
#include "ghidra_types.h"

// ===== 08012a10 Lang_GetString

/* language string table lookup (8 languages, 58 strings) */

undefined * Lang_GetString(uint param_1)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = DAT_08012a40;
  puVar1 = &DAT_08012a3c;
  if (7 < *(byte *)(DAT_08012a40 + 5)) {
    *(undefined1 *)(DAT_08012a40 + 5) = 0;
  }
  if (((*(byte *)(iVar2 + 5) < 8) &&
      (iVar2 = *(int *)(DAT_08012a44 + (uint)*(byte *)(iVar2 + 5) * 4), iVar2 != 0)) &&
     (param_1 < 0x3a)) {
    puVar1 = *(undefined **)(iVar2 + param_1 * 4);
  }
  return puVar1;
}

// ===== 08012a5e Charger_SetHold

void Charger_SetHold(undefined1 param_1)

{
  vPortEnterCritical();
  *DAT_080134c8 = param_1;
  vPortExitCritical();
  return;
}

// ===== 08012a74 Charger_ModeToSlaveMode

undefined4 Charger_ModeToSlaveMode(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return 0;
  default:
    return 9;
  case 2:
    return 8;
  case 3:
    return 7;
  case 4:
    return 2;
  case 5:
    return 5;
  case 6:
    return 3;
  case 7:
    return 1;
  }
}

