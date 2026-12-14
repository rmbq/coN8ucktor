/*
 * generated/storage/settings_store.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08005bc0 .. 0x08005e4c
 */
#include "ghidra_types.h"

// ===== 08005bc0 FlashStore_InitOnce

undefined4 FlashStore_InitOnce(undefined4 param_1)

{
  if (*DAT_08005d24 == '\0') {
    *DAT_08005d24 = '\x01';
    Eeprom_Init();
  }
  return param_1;
}

// ===== 08005bc2 FlashStore_BaseInit

void FlashStore_BaseInit(void)

{
  FlashStore_ctor();
  return;
}

// ===== 08005bd0 Settings_StaticInit

/* construct settings store (0x28 bytes) */

undefined4 Settings_StaticInit(void)

{
  Settings_ctor(DAT_08005d18 + 0x28,2,DAT_08005d18,0x28);
  return 1;
}

// ===== 08005be6 Settings_ctor

/* load or write defaults */

undefined8 Settings_ctor(undefined4 *param_1)

{
  int iVar1;
  undefined4 in_stack_00000000;
  
  FlashStore_BaseInit(param_1);
  *param_1 = DAT_08005d1c;
  iVar1 = FlashStore_Load(param_1);
  if (iVar1 == 0) {
    Settings_Defaults(param_1);
    FlashStore_Save(param_1);
  }
  return CONCAT44(in_stack_00000000,param_1);
}

// ===== 08005c14 Settings_Defaults

/* limits 10000 / 1000, channel masks cleared */

void Settings_Defaults(void)

{
  undefined2 *puVar1;
  uint uVar2;
  
  puVar1 = DAT_08005d18;
  *(undefined1 *)(DAT_08005d18 + 1) = 0;
  puVar1[0x12] = 10000;
  puVar1[0x13] = 1000;
  *(undefined1 *)((int)puVar1 + 3) = 0;
  *puVar1 = 0;
  for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1) {
    puVar1[uVar2 + 2] = 0;
    puVar1[uVar2 + 10] = 0;
  }
  return;
}

// ===== 08005c42 Settings_ChannelDisabled

/* bit test in disabled-channel mask */

uint Settings_ChannelDisabled(uint param_1)

{
  return ~-(uint)(((uint)*(byte *)(DAT_08005d18 + 1) & 1 << (param_1 & 0xff)) == 0) >> 0x1f;
}

// ===== 08005c5a Settings_Save

void Settings_Save(void)

{
  FlashStore_Save(DAT_08005d20);
  return;
}

// ===== 08005c5e FlashStore_InitOnce

/* initialise the emulated EEPROM once */

undefined4 FlashStore_InitOnce(undefined4 param_1)

{
  if (*DAT_08005d24 == '\0') {
    *DAT_08005d24 = '\x01';
    Eeprom_Init();
  }
  return param_1;
}

// ===== 08005c76 FlashStore_Write

/* -> Eeprom_Write */

void FlashStore_Write(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  Eeprom_Write(param_2,param_3,param_4);
  return;
}

// ===== 08005c80 FlashStore_Read

/* -> Eeprom_Read */

void FlashStore_Read(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  Eeprom_Read(param_2,param_3,param_4);
  return;
}

// ===== 08005c8a Crc32_Calc

/* hardware CRC unit over bytes (packed big-endian words) */

undefined4 Crc32_Calc(byte *param_1,int param_2)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  rcu_periph_clock_enable(0x506);
  crc_data_register_reset();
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
      crc_single_data_calculate(0);
    }
  }
  if (uVar4 != 0) {
    crc_single_data_calculate(uVar3);
  }
  return *DAT_08008ab4;
}

// ===== 08005cd4 FlashStore_ctor

/* (address, data, size, copies) */

undefined8
FlashStore_ctor(undefined4 *param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  FlashStore_InitOnce();
  *param_1 = DAT_08005d28;
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = param_2;
  param_1[3] = param_3;
  param_1[4] = param_4;
  param_1[5] = param_5;
  if (((param_1[3] != 0) && (param_5 * param_1[4] + param_2 + 4U < 0x100)) && (param_1[5] != 0)) {
    *(undefined1 *)(param_1 + 1) = 1;
  }
  return CONCAT44(param_4,param_1);
}

// ===== 08005d2c FlashStore_Match

/* compare stored copy with RAM image */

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

// ===== 08005d82 FlashStore_Save

/* write all copies with CRC, 3 attempts */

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

// ===== 08005de8 FlashStore_Load

/* first copy whose CRC matches */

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

