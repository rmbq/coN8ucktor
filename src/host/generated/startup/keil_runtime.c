/*
 * generated/startup/keil_runtime.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802fe30 .. 0x0802ff84
 */
#include "ghidra_types.h"

// ===== 0802fe30 __scatterload

/* Keil */

void __scatterload(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)((int)&DAT_0802fe54 + DAT_0802fe54);
  for (piVar1 = (int *)((int)&DAT_0802fe50 + DAT_0802fe50); piVar1 != piVar2;
      piVar1 = (int *)(*(code *)((int)piVar1 + *piVar1))(piVar1 + 1)) {
  }
  return;
}

// ===== 0802ff4c __cpp_initialize__aeabi_

/* static constructors */

undefined4 __cpp_initialize__aeabi_(int *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    (*(code *)((int)param_1 + *param_1))();
  }
  return param_4;
}

// ===== 0802ff64 LCD_GetPaletteEntry

undefined4 LCD_GetPaletteEntry(uint param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar1 = LCD_GetNumColors();
  iVar2 = LCD_GetPalette();
  if (uVar1 <= param_1) {
    return 0;
  }
  uVar3 = 0;
  if (iVar2 != 0) {
    uVar3 = *(undefined4 *)(iVar2 + param_1 * 4);
  }
  return uVar3;
}

