/*
 * generated/app/settings.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801b2f4 .. 0x0801b524
 */
#include "ghidra_types.h"

// ===== 0801b2f4 Settings_StaticInit

undefined4 Settings_StaticInit(void)

{
  Settings_ctor(DAT_0801b510 + 0x20,2,DAT_0801b510,0x20);
  return 1;
}

// ===== 0801b30a Settings_ctor

undefined8 Settings_ctor(undefined4 *param_1)

{
  int iVar1;
  undefined4 in_stack_00000000;
  
  FlashStore_BaseInit(param_1);
  *param_1 = DAT_0801b514;
  iVar1 = FlashStore_Load(param_1);
  if (iVar1 == 0) {
    if ((*(byte *)(DAT_0801b510 + 7) == 0) || (0x7f < *(byte *)(DAT_0801b510 + 7))) {
      Settings_Defaults(param_1);
    }
    FlashStore_Save(param_1);
  }
  return CONCAT44(in_stack_00000000,param_1);
}

// ===== 0801b344 Settings_Defaults

void Settings_Defaults(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_0801b510;
  *DAT_0801b510 = 3;
  puVar1[1] = 2;
  puVar1[3] = 1;
  puVar1[4] = 3;
  puVar1[4] = 0;
  puVar1[0x10] = 0;
  *(undefined2 *)(puVar1 + 0x12) = 0;
  *(undefined2 *)(puVar1 + 0x14) = 1000;
  puVar1[0x11] = 0;
  *(undefined4 *)(puVar1 + 0x18) = 48000;
  *(undefined4 *)(puVar1 + 0x1c) = 0;
  __aeabi_memcpy(puVar1 + 7,&DAT_0801b50c,8);
  return;
}

// ===== 0801b37c Settings_ResetPartial

void Settings_ResetPartial(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_0801b510;
  *DAT_0801b510 = 3;
  puVar1[1] = 2;
  puVar1[3] = 1;
  puVar1[0x10] = 0;
  *(undefined2 *)(puVar1 + 0x12) = 0;
  *(undefined2 *)(puVar1 + 0x14) = 1000;
  puVar1[0x11] = 0;
  puVar1[4] = 0;
  FlashStore_Save(puVar1 + 0x20);
  return;
}

// ===== 0801b3a2 Settings_ValidateChannelMask

void Settings_ValidateChannelMask(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = 0;
  uVar2 = 0xffffffff;
  for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1) {
    if ((((uint)*(ushort *)(param_1 + 0x16) & 1 << (uVar3 & 0xff)) != 0) &&
       (uVar1 = uVar3, uVar3 == *(byte *)(param_1 + 5))) {
      uVar2 = uVar3;
    }
  }
  if (uVar2 == 0xffffffff) {
    if ((int)((uint)*(byte *)(param_1 + 0x16) << 0x1f) < 0) {
      *(undefined1 *)(param_1 + 5) = 0;
    }
    else {
      *(char *)(param_1 + 5) = (char)uVar1;
    }
  }
  return;
}

// ===== 0801b440 Buzzer_SetVolume

void Buzzer_SetVolume(int param_1)

{
  if (param_1 == 3) {
    *DAT_0801b518 = 1;
    return;
  }
  if (param_1 == 2) {
    *DAT_0801b518 = 0x32;
    return;
  }
  if (param_1 == 1) {
    *DAT_0801b518 = 100;
    return;
  }
  *DAT_0801b518 = 10000;
  return;
}

// ===== 0801b468 Settings_Apply

/* backlight, buzzer, editor copy */

void Settings_Apply(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_0801b510;
  if (DAT_0801b510[0x13] == '\0') {
    DAT_0801b510[0x10] = 0;
  }
  Backlight_SetLevel(puVar1[1]);
  Buzzer_SetVolume(*puVar1);
  Settings_LoadToEdit();
  return;
}

// ===== 0801b48a Settings_Save

void Settings_Save(void)

{
  FlashStore_Save(DAT_0801b51c);
  return;
}

// ===== 0801b490 Device_Rename

/* store 8-character name, save settings */

void Device_Rename(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = DAT_0801b510;
  __aeabi_memcpy(DAT_0801b510 + 7,param_1,8);
  *(undefined1 *)(iVar1 + 0xf) = 0;
  FlashStore_Save(iVar1 + 0x20);
  *DAT_0801b520 = 1;
  return;
}

// ===== 0801b4b6 Option_Set

/* channel enable mask (bit 7 mirrored) */

undefined4 Option_Set(int param_1)

{
  ushort uVar1;
  int iVar2;
  
  iVar2 = DAT_0801b510;
  if (param_1 == 0) {
    return 0;
  }
  *(short *)(DAT_0801b510 + 0x16) = (short)param_1;
  uVar1 = *(ushort *)(iVar2 + 0x16);
  if ((int)((uint)uVar1 << 0x19) < 0) {
    *(ushort *)(iVar2 + 0x16) = uVar1 | 0x80;
  }
  else {
    *(ushort *)(iVar2 + 0x16) = uVar1 & 0xff7f;
  }
  Settings_ValidateChannelMask(iVar2);
  FlashStore_Save(iVar2 + 0x20);
  return 1;
}

// ===== 0801b4ec Settings_CountEnabledChannels

int Settings_CountEnabledChannels(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = 0;
  for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1) {
    if (((uint)*(ushort *)(DAT_0801b510 + 0x16) & 1 << (uVar2 & 0xff)) != 0) {
      iVar1 = iVar1 + 1;
    }
  }
  return iVar1;
}

