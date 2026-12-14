/*
 * channel/filters.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00005494 Filter_Init

/* exact 1.00 from 0x08004104 */

void Filter_Init(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = 6;
  param_1[1] = 200;
  return;
}

// ===== 000054b8 Filter_SetThreshold

/* callgraph 1.00 from 0x08004122 */

void Filter_SetThreshold(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  return;
}

// ===== 000054c6 Filter_Update

/* fuzzy 0.98 from 0x08004132 */

void Filter_Update(int *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = Adc_frag_000054bc();
  uVar2 = param_2 - iVar1;
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  iVar1 = param_2 << (sbyte)param_1[3];
  if ((uint)param_1[1] < uVar2) {
    param_2 = iVar1;
  }
  else {
    param_2 = (*param_1 - (*param_1 >> (sbyte)param_1[3])) + param_2;
  }
  param_1[2] = iVar1;
  *param_1 = param_2;
  return;
}

// ===== 00005500 Filter_Scale

/* fuzzy 0.91 from 0x0800416c */

int Filter_Scale(int param_1)

{
  return 1 << *(sbyte *)(param_1 + 0xc);
}

