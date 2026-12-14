/*
 * generated/third_party/freertos/list.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801e420 .. 0x0801e4b0
 */
#include "ghidra_types.h"

// ===== 0801e420 vListInitialise

/* FreeRTOS list.c */

void vListInitialise(undefined4 *param_1)

{
  param_1[1] = param_1 + 2;
  param_1[2] = 0xffffffff;
  param_1[3] = param_1 + 2;
  param_1[4] = param_1 + 2;
  *param_1 = 0;
  return;
}

// ===== 0801e43a vListInitialiseItem

/* FreeRTOS list.c */

void vListInitialiseItem(int param_1)

{
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}

// ===== 0801e440 vListInsertEnd

/* FreeRTOS list.c */

void vListInsertEnd(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_1[1];
  *(int *)(param_2 + 4) = iVar1;
  *(undefined4 *)(param_2 + 8) = *(undefined4 *)(iVar1 + 8);
  *(int *)(*(int *)(iVar1 + 8) + 4) = param_2;
  *(int *)(iVar1 + 8) = param_2;
  *(int **)(param_2 + 0x10) = param_1;
  *param_1 = *param_1 + 1;
  return;
}

// ===== 0801e458 vListInsert

/* FreeRTOS list.c */

void vListInsert(int *param_1,uint *param_2)

{
  uint uVar1;
  uint *puVar2;
  
  if (*param_2 == 0xffffffff) {
    puVar2 = (uint *)param_1[4];
  }
  else {
    puVar2 = (uint *)(param_1 + 2);
    while (*(uint *)puVar2[1] <= *param_2) {
      puVar2 = (uint *)puVar2[1];
    }
  }
  uVar1 = puVar2[1];
  param_2[1] = uVar1;
  *(uint **)(uVar1 + 8) = param_2;
  param_2[2] = (uint)puVar2;
  puVar2[1] = (uint)param_2;
  param_2[4] = (uint)param_1;
  *param_1 = *param_1 + 1;
  return;
}

// ===== 0801e48a uxListRemove

/* FreeRTOS list.c */

void uxListRemove(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x10);
  *(undefined4 *)(*(int *)(param_1 + 4) + 8) = *(undefined4 *)(param_1 + 8);
  *(undefined4 *)(*(int *)(param_1 + 8) + 4) = *(undefined4 *)(param_1 + 4);
  if (piVar1[1] == param_1) {
    piVar1[1] = *(int *)(param_1 + 8);
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  *piVar1 = *piVar1 + -1;
  return;
}

