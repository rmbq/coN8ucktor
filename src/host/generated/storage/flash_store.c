/*
 * generated/storage/flash_store.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08020128 .. 0x08020384
 */
#include "ghidra_types.h"

// ===== 08020128 FlashStore_InitOnce_thunk

undefined4 FlashStore_InitOnce_thunk(undefined4 param_1)

{
  if (*DAT_080201f0 == '\0') {
    *DAT_080201f0 = '\x01';
    Eeprom_Init();
  }
  return param_1;
}

// ===== 0802012a FlashStore_BaseInit

void FlashStore_BaseInit(void)

{
  FlashStore_ctor();
  return;
}

// ===== 08020138 FlashStore_InitOnce

undefined4 FlashStore_InitOnce(undefined4 param_1)

{
  if (*DAT_080201f0 == '\0') {
    *DAT_080201f0 = '\x01';
    Eeprom_Init();
  }
  return param_1;
}

// ===== 08020150 FlashStore_Write

void FlashStore_Write(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  Eeprom_Write(param_2,param_3,param_4);
  return;
}

// ===== 0802015a FlashStore_Read

void FlashStore_Read(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  Eeprom_Read(param_2,param_3,param_4);
  return;
}

// ===== 08020164 Crc32_Calc

/* hardware CRC unit */

undefined4 Crc32_Calc(byte *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  RCC_AHBPeriphClockCmd(0x40,1,param_3,param_4,param_4);
  CRC_ResetDR();
  uVar3 = 0;
  uVar4 = 0;
  while (iVar2 = param_2 + -1, param_2 != 0) {
    pbVar1 = param_1 + 1;
    uVar3 = (uint)*param_1 | uVar3 << 8;
    uVar4 = uVar4 + 1;
    param_1 = pbVar1;
    param_2 = iVar2;
    if (3 < uVar4) {
      uVar4 = 0;
      uVar3 = 0;
      CRC_CalcCRC(0);
    }
  }
  if (uVar4 != 0) {
    CRC_CalcCRC(uVar3);
  }
  return *DAT_08022bf4;
}

// ===== 080201ae FlashStore_ctor

undefined8
FlashStore_ctor(undefined4 *param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  FlashStore_InitOnce_thunk();
  *param_1 = DAT_080201f4;
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = param_2;
  param_1[3] = param_3;
  param_1[4] = param_4;
  param_1[5] = param_5;
  if (((param_1[3] != 0) && (param_5 * param_1[4] + param_2 + 4U < 0x200)) && (param_1[5] != 0)) {
    *(undefined1 *)(param_1 + 1) = 1;
  }
  return CONCAT44(param_4,param_1);
}

// ===== 080201f8 FlashStore_Match

undefined8 FlashStore_Match(int param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  int local_20;
  undefined4 local_1c;
  
  pcVar2 = *(char **)(param_1 + 0xc);
  iVar3 = *(int *)(param_1 + 8);
  local_20 = param_3;
  local_1c = param_4;
  FlashStore_Read(param_1,iVar3,&local_20,4);
  iVar3 = iVar3 + 4;
  for (uVar4 = 0; uVar4 < *(uint *)(param_1 + 0x10); uVar4 = uVar4 + 1) {
    FlashStore_Read(param_1,iVar3,&local_1c,1);
    iVar3 = iVar3 + 1;
    if (*pcVar2 != (char)local_1c) break;
    pcVar2 = pcVar2 + 1;
  }
  uVar1 = 0;
  if ((uVar4 == *(uint *)(param_1 + 0x10)) && (local_20 == param_2)) {
    uVar1 = 1;
  }
  return CONCAT44(local_20,uVar1);
}

// ===== 0802024e FlashStore_Save

longlong FlashStore_Save(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint local_18;
  
  if (*(char *)(param_1 + 4) == '\0') {
    return (ulonglong)param_4 << 0x20;
  }
  local_18 = param_4;
  local_18 = Crc32_Calc(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10));
  for (iVar1 = 3; iVar1 != 0; iVar1 = iVar1 + -1) {
    iVar2 = *(int *)(param_1 + 8);
    for (uVar3 = 0; uVar3 < *(uint *)(param_1 + 0x14); uVar3 = uVar3 + 1) {
      FlashStore_Write(param_1,iVar2,&local_18,4);
      FlashStore_Write(param_1,iVar2 + 4,*(undefined4 *)(param_1 + 0xc),
                       *(undefined4 *)(param_1 + 0x10));
      iVar2 = *(int *)(param_1 + 0x10) + iVar2 + 4;
    }
    iVar2 = FlashStore_Match(param_1,local_18);
    if (iVar2 != 0) break;
  }
  return CONCAT44(local_18,~-(uint)(iVar1 == 0) >> 0x1f);
}

// ===== 080202b4 FlashStore_Load

longlong FlashStore_Load(int *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint local_18 [2];
  
  if ((char)param_1[1] == '\0') {
    return (ulonglong)local_18[0] << 0x20;
  }
  iVar3 = param_1[2];
  for (uVar2 = 0; uVar2 < (uint)param_1[5]; uVar2 = uVar2 + 1) {
    FlashStore_Read(param_1,iVar3,local_18,4);
    FlashStore_Read(param_1,iVar3 + 4,param_1[3],param_1[4]);
    iVar3 = param_1[4] + iVar3 + 4;
    uVar1 = Crc32_Calc(param_1[3]);
    if (local_18[0] == uVar1) break;
  }
  if (param_1[5] != uVar2) {
    (**(code **)(*param_1 + 4))(param_1);
  }
  if (param_1[5] == uVar2) {
    return (ulonglong)local_18[0] << 0x20;
  }
  return CONCAT44(local_18[0],1);
}

// ===== 08020318 __aeabi_memcpy

uint * __aeabi_memcpy(uint *param_1,uint *param_2,uint param_3)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  puVar1 = param_1;
  uVar3 = param_3;
  if (((uint)param_2 & 3) != 0) {
    puVar2 = param_2;
    if (param_3 < 4) goto LAB_08020368;
    do {
      param_2 = (uint *)((int)puVar2 + 1);
      uVar3 = *puVar2;
      param_3 = param_3 - 1;
      puVar2 = (uint *)((int)puVar1 + 1);
      *(char *)puVar1 = (char)uVar3;
      if ((char)uVar3 == '\0') goto LAB_08020378;
      puVar1 = puVar2;
      puVar2 = param_2;
      uVar3 = param_3;
    } while (((uint)param_2 & 3) != 0);
  }
  while (param_3 = uVar3 - 4, 3 < uVar3) {
    uVar3 = *param_2;
    uVar4 = uVar3 + 0xfefefeff & ~uVar3;
    uVar5 = uVar4 & 0x80808080;
    if (uVar5 != 0) {
      uVar4 = 0x18 - LZCOUNT((uVar4 & 0x80) << 0x18 | (uVar5 >> 8 & 0xff) << 0x10 |
                             (uVar5 >> 0x10 & 0xff) << 8 | uVar5 >> 0x18);
      puVar2 = puVar1 + 1;
      *puVar1 = (uVar3 << (uVar4 & 0xff)) >> (uVar4 & 0xff);
      goto LAB_08020378;
    }
    *puVar1 = uVar3;
    puVar1 = puVar1 + 1;
    param_2 = param_2 + 1;
    uVar3 = param_3;
  }
  param_3 = uVar3;
LAB_08020368:
  if (param_3 != 0) {
    do {
      uVar3 = *param_2;
      param_3 = param_3 - 1;
      puVar2 = (uint *)((int)puVar1 + 1);
      *(char *)puVar1 = (char)uVar3;
      if ((char)uVar3 == '\0') break;
      puVar1 = puVar2;
      param_2 = (uint *)((int)param_2 + 1);
    } while (param_3 != 0);
LAB_08020378:
    if (param_3 != 0) {
      __rt_memset_body(puVar2,param_3,0);
    }
  }
  return param_1;
}

