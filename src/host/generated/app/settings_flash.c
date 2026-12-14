/*
 * generated/app/settings_flash.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801c4a0 .. 0x0801c638
 */
#include "ghidra_types.h"

// ===== 0801c50e SettingsFlash_ReadWord

undefined4 SettingsFlash_ReadWord(undefined4 *param_1)

{
  if ((uint)(DAT_0801c62c + (int)param_1) < 0x1801) {
    return *param_1;
  }
  return 0;
}

// ===== 0801c520 SettingsFlash_ProgramWord

longlong SettingsFlash_ProgramWord(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if (0x1800 < (uint)(DAT_0801c62c + param_1)) {
    return (ulonglong)param_4 << 0x20;
  }
  FLASH_Unlock();
  FLASH_ClearFlag(0x34);
  iVar1 = FLASH_ProgramWord(param_1,param_2);
  FLASH_Lock();
  if (iVar1 == 4) {
    return CONCAT44(param_4,1);
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 0801c558 SettingsFlash_ProgramVerify

undefined8 SettingsFlash_ProgramVerify(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  uVar3 = 1;
  uVar4 = 0;
  do {
    if (param_3 <= uVar4) {
LAB_0801c5a4:
      return CONCAT44(param_4,uVar3);
    }
    iVar1 = *(int *)(param_1 + uVar4);
    SettingsFlash_ProgramWord(param_2,iVar1);
    iVar2 = SettingsFlash_ReadWord(param_2);
    if (iVar1 != iVar2) {
      uVar3 = 0;
      goto LAB_0801c5a4;
    }
    param_2 = param_2 + 4;
    uVar4 = uVar4 + 4 & 0xffff;
  } while( true );
}

// ===== 0801c5aa Settings_ErasePage

void Settings_ErasePage(void)

{
  undefined4 unaff_r7;
  
  FLASH_Unlock();
  FLASH_ClearFlag(0x34);
  FLASH_ErasePage(DAT_0801c630);
  FLASH_Lock(unaff_r7);
  return;
}

// ===== 0801c5c4 Settings_WriteVerify

/* program 0x0C bytes and read back */

undefined4 Settings_WriteVerify(void)

{
  undefined4 uVar1;
  
  vTaskSuspendAll();
  uVar1 = SettingsFlash_ProgramVerify(DAT_0801c628,DAT_0801c630,0xc);
  xTaskResumeAll();
  return uVar1;
}

// ===== 0801c5de Settings_LoadRaw

void Settings_LoadRaw(void)

{
  memcpy(DAT_0801c628,DAT_0801c630,0xc);
  return;
}

// ===== 0801c5e8 Settings_Load

undefined4 Settings_Load(void)

{
  ushort *puVar1;
  uint uVar2;
  undefined4 unaff_r7;
  
  Settings_LoadRaw();
  uVar2 = Settings_Crc();
  puVar1 = DAT_0801c628;
  DAT_0801c628[6] = (ushort)uVar2;
  if ((puVar1[5] == 0xaa55) && (*puVar1 == uVar2)) {
    return unaff_r7;
  }
  return unaff_r7;
}

// ===== 0801c60e Settings_Crc

/* byte sum over 10 bytes */

short Settings_Crc(void)

{
  short sVar1;
  int iVar2;
  byte *pbVar3;
  
  sVar1 = 0;
  iVar2 = 10;
  pbVar3 = DAT_0801c634;
  while (iVar2 != 0) {
    sVar1 = (ushort)*pbVar3 + sVar1;
    iVar2 = iVar2 + -1;
    pbVar3 = pbVar3 + 1;
  }
  return sVar1;
}

