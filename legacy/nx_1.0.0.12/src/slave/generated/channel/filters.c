/*
 * generated/channel/filters.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08004104 .. 0x08004218
 */
#include "ghidra_types.h"

// ===== 08004104 Filter_Init

/* exponential filter: shift 6, jump threshold 200 */

void Filter_Init(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = 6;
  param_1[1] = 200;
  return;
}

// ===== 08004120 Filter_Reset

void Filter_Reset(undefined4 *param_1)

{
  *param_1 = param_1[2];
  return;
}

// ===== 08004122 Filter_SetThreshold

void Filter_SetThreshold(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  return;
}

// ===== 08004126 Filter_Get

/* accumulator >> shift */

int Filter_Get(int *param_1)

{
  return *param_1 >> (uint)*(byte *)(param_1 + 3);
}

// ===== 08004132 Filter_Update

/* low-pass; reloads on step larger than threshold */

void Filter_Update(int *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = Filter_Get();
  uVar2 = param_2 - iVar1;
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  iVar1 = param_2 << (sbyte)param_1[3];
  if ((uint)param_1[1] < uVar2) {
    param_2 = iVar1;
  }
  else {
    param_2 = param_2 + (*param_1 - (*param_1 >> (sbyte)param_1[3]));
  }
  param_1[2] = iVar1;
  *param_1 = param_2;
  return;
}

// ===== 08004162 Filter_Reset

void Filter_Reset(undefined4 *param_1)

{
  *param_1 = param_1[2];
  return;
}

// ===== 08004168 Filter_GetRaw

undefined4 Filter_GetRaw(undefined4 *param_1)

{
  return *param_1;
}

// ===== 0800416c Filter_Scale

/* 1 << shift */

int Filter_Scale(int param_1)

{
  return 1 << (uint)*(byte *)(param_1 + 0xc);
}

// ===== 08004178 ChemDetect_ctor

undefined4 ChemDetect_ctor(undefined4 param_1)

{
  ChemDetect_Init();
  return param_1;
}

// ===== 08004184 ChemDetect_Init

void ChemDetect_Init(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 5) = 0;
  *(undefined1 *)((int)param_1 + 0x15) = 0;
  *param_1 = 0;
  param_1[3] = 0;
  param_1[4] = 0xe42;
  return;
}

// ===== 08004196 ChemDetect_Decide

/* Li-ion vs LiFePO4 from voltage rise between 3.50 and 3.65 V */

void ChemDetect_Decide(int *param_1)

{
  if ((uint)param_1[3] < (((uint)(*param_1 * (param_1[2] - param_1[1])) >> 1) * 0x66) / 100) {
    *(undefined1 *)(param_1 + 5) = 2;
    return;
  }
  *(undefined1 *)(param_1 + 5) = 1;
  return;
}

// ===== 080041be ChemDetect_Update

/* feed voltage samples during charge, returns 1/2 when decided */

int ChemDetect_Update(int *param_1,uint param_2)

{
  if ((char)param_1[5] == '\0') {
    if (*(char *)((int)param_1 + 0x15) == '\0') {
      if (0xdab < (int)param_2) {
        if ((int)param_2 < 0xe43) {
          param_1[4] = param_2 + 0x96;
          param_1[1] = param_2;
          *(undefined1 *)((int)param_1 + 0x15) = 1;
        }
        else {
          *(undefined1 *)(param_1 + 5) = 1;
        }
      }
    }
    else {
      param_1[3] = (param_2 + param_1[3]) - param_1[1];
      *param_1 = *param_1 + 1;
      if ((uint)param_1[4] <= param_2) {
        param_1[2] = param_2;
        ChemDetect_Decide(param_1);
      }
    }
  }
  return (int)(char)param_1[5];
}

