/*
 * generated/board/leds.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x080062f4 .. 0x080066c0
 */
#include "ghidra_types.h"

// ===== 080062f4 Led_SetPattern

/* channel < 8, or 8 = all */

void Led_SetPattern(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  undefined1 *puVar3;
  
  iVar1 = DAT_080064f0;
  if (param_1 < 8) {
    puVar3 = (undefined1 *)(param_1 * 0x14 + DAT_080064f0);
    *puVar3 = 1;
    *(int *)(puVar3 + 4) = param_2;
    *(int *)(puVar3 + 8) = param_2 + 4;
  }
  else {
    for (uVar2 = 0; uVar2 = uVar2 & 0xff, uVar2 < 8; uVar2 = uVar2 + 1) {
      puVar3 = (undefined1 *)(uVar2 * 0x14 + iVar1);
      *puVar3 = 1;
      *(int *)(puVar3 + 4) = param_2;
      *(int *)(puVar3 + 8) = param_2 + 4;
    }
  }
  return;
}

// ===== 08006330 Led_ShowSystemState

void Led_ShowSystemState(undefined4 param_1)

{
  uint uVar1;
  
  switch(param_1) {
  case 0:
    Led_SetPattern(8,&LAB_0800651c);
    return;
  case 1:
    Led_SetPattern(8,&LAB_08006514);
    Led_SetPattern(0,&LAB_08006548);
    return;
  case 2:
    Led_SetPattern(8,&LAB_08006514);
    Led_SetPattern(0,&LAB_08006548);
    Led_SetPattern(1,&LAB_08006548);
    return;
  case 3:
    break;
  case 4:
    Led_SetPattern(8,&LAB_08006540);
    return;
  case 5:
    Led_SetPattern(8,&LAB_0800652c);
    return;
  case 6:
    Led_SetPattern(8,&LAB_08006554);
    return;
  case 7:
    Led_SetPattern(8,&LAB_08006514);
    return;
  default:
    return;
  }
  for (uVar1 = 0; (int)uVar1 < 8; uVar1 = uVar1 + 1) {
    if (((uint)*(byte *)(DAT_080064f4 + 1) & 1 << (uVar1 & 0xff)) == 0) {
      Led_SetPattern(uVar1,&LAB_08006514);
    }
    else {
      Led_SetPattern(uVar1,&LAB_08006548);
    }
  }
  return;
}

// ===== 080063e4 Led_ShowChannelState

void Led_ShowChannelState(undefined4 param_1,int param_2)

{
  if (param_2 == 3) {
    Led_SetPattern(param_1,&LAB_08006548);
    return;
  }
  if (param_2 == 8) {
    Led_SetPattern(param_1,&LAB_08006514);
    return;
  }
  if (param_2 == 9) {
    Led_SetPattern(param_1,&LAB_0800655c);
    return;
  }
  if (param_2 == 10) {
    Led_SetPattern(param_1,&LAB_08006564);
    return;
  }
  if (param_2 == 0xb) {
    Led_SetPattern(param_1,&LAB_0800656c);
    return;
  }
  return;
}

// ===== 08006418 Led_Tick

/* advance blink pattern (called from SysTick) */

int Led_Tick(int param_1,short param_2,undefined4 param_3,int param_4)

{
  byte bVar1;
  undefined1 uVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)(DAT_080064f0 + param_1 * 0x14);
  bVar1 = *pbVar3;
  if (bVar1 == 0) {
    return param_4;
  }
  if (bVar1 == 2) {
    if (*(short *)(pbVar3 + 0x10) != 0) {
      *(short *)(pbVar3 + 0x10) = *(short *)(pbVar3 + 0x10) - param_2;
    }
    if (*(short *)(pbVar3 + 0x10) != 0) {
      return param_4;
    }
    bVar1 = pbVar3[0xc];
    pbVar3[0xc] = bVar1 + 1;
    if ((ushort)(byte)(bVar1 + 1) < **(ushort **)(pbVar3 + 4)) {
      *(undefined2 *)(pbVar3 + 0x10) =
           *(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4 + 2);
      uVar2 = (undefined1)*(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4);
    }
    else if (*(short *)(pbVar3 + 0xe) == 0) {
      uVar2 = 0;
      *pbVar3 = 0;
    }
    else {
      pbVar3[0xc] = 0;
      *(undefined2 *)(pbVar3 + 0x10) = *(undefined2 *)(*(int *)(pbVar3 + 8) + 2);
      uVar2 = (undefined1)*(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4);
    }
  }
  else {
    if (1 < bVar1) {
      *pbVar3 = 0;
      return param_4;
    }
    pbVar3[0xc] = 0;
    *(undefined2 *)(pbVar3 + 0xe) = *(undefined2 *)(*(int *)(pbVar3 + 4) + 2);
    *pbVar3 = 2;
    *(undefined2 *)(pbVar3 + 0x10) =
         *(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4 + 2);
    uVar2 = (undefined1)*(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4);
  }
  *(undefined1 *)(DAT_080064d0 + param_1) = uVar2;
  return param_1;
}

