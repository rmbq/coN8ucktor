/*
 * generated/app/pc_commands.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x080124b0 .. 0x08012a10
 */
#include "ghidra_types.h"

// ===== 08012534 Boot_InfoTable

/* bootloader info table via vector slot 7 */

uint Boot_InfoTable(void)

{
  uint uVar1;
  
  uVar1 = *DAT_08012988;
  if ((uVar1 & 3) != 0) {
    return 0x8000000;
  }
  if (uVar1 < 0x8000000) {
    return 0x8000000;
  }
  if (DAT_0801298c <= uVar1) {
    uVar1 = 0x8000000;
  }
  return uVar1;
}

// ===== 08012560 Board_IsSingle

undefined1 Board_IsSingle(void)

{
  return *DAT_08012990;
}

// ===== 08012568 Board_ReadBootFlag

undefined4 Board_ReadBootFlag(void)

{
  int iVar1;
  undefined4 unaff_r7;
  
  iVar1 = Boot_InfoTable();
  *DAT_08012990 = (byte)(-(uint)(*(char *)(iVar1 + 0x11) == '\0') >> 0x1f);
  return unaff_r7;
}

// ===== 0801257e Bkp_Init

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* PWR/BKP clocks, backup access, tamper pin off */

void Bkp_Init(void)

{
  RCC_APB1PeriphClockCmd(0x18000000,1);
  PWR_BackupAccessCmd(1);
  BKP_TamperPinCmd(0);
  *_DAT_0801c484 = *_DAT_0801c484 | 1;
  return;
}

// ===== 0801259e Boot_SetMagic

/* write boot request magic to backup registers */

undefined8 Boot_SetMagic(undefined4 param_1)

{
  uint uVar1;
  undefined4 local_18;
  undefined4 uStack_14;
  
  local_18 = DAT_080129a4;
  uStack_14 = DAT_080129a8;
  for (uVar1 = 0; uVar1 < 6; uVar1 = uVar1 + 1) {
    BKP_WriteBackupRegister(*(undefined1 *)((int)&local_18 + uVar1),param_1);
  }
  return CONCAT44(uStack_14,local_18);
}

// ===== 080125c8 Boot_CheckMagic

/* at least 3 of 6 backup registers hold the value */

undefined8 Boot_CheckMagic(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_20;
  undefined4 uStack_1c;
  
  local_20 = DAT_080129ac;
  uStack_1c = DAT_080129b0;
  uVar2 = 0;
  for (uVar3 = 0; uVar3 < 6; uVar3 = uVar3 + 1) {
    iVar1 = BKP_ReadBackupRegister(*(undefined1 *)((int)&local_20 + uVar3));
    if (param_1 == iVar1) {
      uVar2 = uVar2 + 1;
    }
  }
  return CONCAT44(local_20,~-(uint)(uVar2 < 3) >> 0x1f);
}

// ===== 08012602 Boot_CheckRequest

/* magic 0x9ABC from the bootloader, then cleared */

bool Boot_CheckRequest(void)

{
  int iVar1;
  
  Board_ReadBootFlag();
  Bkp_Init();
  iVar1 = Boot_CheckMagic(0x9abc);
  Boot_SetMagic(0);
  return iVar1 != 0;
}

// ===== 08012652 PcCmd_TestLink

/* cmd 0x00 -> "NXHOST" id reply */

undefined4 PcCmd_TestLink(undefined1 *param_1)

{
  *param_1 = 1;
  param_1[1] = 1;
  param_1[2] = 0x4e;
  param_1[3] = 0x58;
  param_1[4] = 0x48;
  param_1[5] = 0x4f;
  param_1[6] = 0x53;
  param_1[7] = 0x54;
  param_1[8] = 0;
  param_1[9] = 0;
  return 10;
}

// ===== 0801267a PcCmd_QueryDevice

/* cmd 0xE0 -> device info ("NXHOST", versions, serial), reply 0xE1 */

undefined4 PcCmd_QueryDevice(undefined1 *param_1)

{
  int iVar1;
  
  iVar1 = Boot_InfoTable();
  *param_1 = 0xe1;
  param_1[1] = 0x4e;
  param_1[2] = 0x58;
  param_1[3] = 0x48;
  param_1[4] = 0x4f;
  param_1[5] = 0x53;
  param_1[6] = 0x54;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = *(undefined1 *)(iVar1 + 0xc);
  param_1[10] = *(undefined1 *)(iVar1 + 0xd);
  param_1[0xb] = *(undefined1 *)(iVar1 + 0xe);
  param_1[0xc] = *(undefined1 *)(iVar1 + 0xf);
  param_1[0xd] = *(undefined1 *)(iVar1 + 0x10);
  param_1[0xe] = *(undefined1 *)(iVar1 + 0x11);
  param_1[0xf] = *(undefined1 *)(iVar1 + 0x12);
  param_1[0x10] = *(undefined1 *)(iVar1 + 0x13);
  param_1[0x11] = 1;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0xc;
  param_1[0x15] = 0x4e;
  param_1[0x16] = 0x58;
  param_1[0x17] = 0x48;
  param_1[0x18] = 0x4f;
  param_1[0x19] = 0x53;
  param_1[0x1a] = 0x54;
  param_1[0x1b] = 0;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  param_1[0x1e] = 0;
  iVar1 = DAT_08012994;
  if (*(short *)(DAT_08012994 + 10) == -0x55ab) {
    param_1[0x1f] = 0;
  }
  else {
    param_1[0x1f] = 0xff;
  }
  param_1[0x20] = 0;
  param_1[0x21] = *(undefined1 *)(iVar1 + 4);
  param_1[0x22] = *(undefined1 *)(iVar1 + 5);
  param_1[0x23] = *(undefined1 *)(iVar1 + 6);
  param_1[0x24] = *(undefined1 *)(iVar1 + 7);
  param_1[0x25] = *(undefined1 *)(iVar1 + 8);
  param_1[0x26] = *(undefined1 *)(iVar1 + 9);
  return 0x27;
}

// ===== 08012730 PcCmd_SetFactory

/* cmd 0xEE -> store factory word, reply 0xEF */

undefined8 PcCmd_SetFactory(undefined1 *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  int iVar3;
  
  *param_1 = 0xef;
  puVar1 = DAT_08012994;
  DAT_08012994[1] = (ushort)*(byte *)(param_2 + 1);
  puVar1[1] = (ushort)*(byte *)(param_2 + 2) << 8;
  uVar2 = Settings_Crc();
  *puVar1 = uVar2;
  Settings_ErasePage();
  iVar3 = Settings_WriteVerify();
  if (iVar3 == 0) {
    param_1[1] = 0xff;
  }
  else {
    param_1[1] = 0;
  }
  return CONCAT44(param_4,2);
}

// ===== 08012764 PcCmd_SetSerial

/* cmd 0xAC -> store 6 bytes + 0xAA55 to settings flash, reply 0xAD */

undefined8 PcCmd_SetSerial(undefined1 *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  int iVar3;
  
  puVar1 = DAT_08012994;
  DAT_08012994[1] = 0;
  *(undefined1 *)(puVar1 + 2) = *(undefined1 *)(param_2 + 1);
  *(undefined1 *)((int)puVar1 + 5) = *(undefined1 *)(param_2 + 2);
  *(undefined1 *)(puVar1 + 3) = *(undefined1 *)(param_2 + 3);
  *(undefined1 *)((int)puVar1 + 7) = *(undefined1 *)(param_2 + 4);
  *(undefined1 *)(puVar1 + 4) = *(undefined1 *)(param_2 + 5);
  *(undefined1 *)((int)puVar1 + 9) = *(undefined1 *)(param_2 + 6);
  puVar1[5] = 0xaa55;
  uVar2 = Settings_Crc();
  *puVar1 = uVar2;
  Settings_ErasePage();
  iVar3 = Settings_WriteVerify();
  if (iVar3 == 0) {
    param_1[1] = 0xff;
  }
  else {
    param_1[1] = 0;
  }
  *param_1 = 0xad;
  return CONCAT44(param_4,2);
}

// ===== 080127b0 PcCmd_Rename

/* cmd 0xC0 -> rename device (8 chars), reply 0xC1 */

undefined4 PcCmd_Rename(undefined1 *param_1,int param_2)

{
  uint uVar1;
  undefined1 local_18 [16];
  
  local_18[8] = 0;
  for (uVar1 = 0; uVar1 < 9; uVar1 = uVar1 + 1) {
    local_18[uVar1] = *(undefined1 *)(param_2 + uVar1 + 1);
  }
  Device_Rename(local_18);
  *param_1 = 0xc1;
  param_1[1] = 0;
  return 2;
}

// ===== 080127e2 PcCmd_SetOption

/* cmd 0xC2 'Z' -> option/beeper settings, reply 0xC3 */

undefined4 PcCmd_SetOption(undefined1 *param_1,int param_2,int param_3)

{
  undefined2 uVar1;
  
  if (*(char *)(param_2 + 1) != 'Z') {
    return 0;
  }
  if (param_3 == 3) {
    Option_Set(*(undefined1 *)(param_2 + 2));
  }
  else if (param_3 == 5) {
    uVar1 = *(undefined2 *)(param_2 + 2);
    *(undefined1 *)(DAT_08012998 + 5) = *(undefined1 *)(param_2 + 4);
    Option_Set(uVar1);
  }
  *param_1 = 0xc3;
  param_1[1] = 0;
  return 2;
}

// ===== 08012834 PcCmd_GetUID

/* cmd 0xC8 -> 96-bit unique ID, reply 0xC9 */

undefined4 PcCmd_GetUID(undefined1 *param_1)

{
  undefined4 *puVar1;
  
  *param_1 = 0xc9;
  puVar1 = (undefined4 *)*DAT_0801299c;
  param_1[1] = (char)*puVar1;
  param_1[2] = (char)((uint)*puVar1 >> 8);
  param_1[3] = (char)((uint)*puVar1 >> 0x10);
  param_1[4] = (char)((uint)*puVar1 >> 0x18);
  param_1[5] = (char)puVar1[1];
  param_1[6] = (char)((uint)puVar1[1] >> 8);
  param_1[7] = (char)((uint)puVar1[1] >> 0x10);
  param_1[8] = (char)((uint)puVar1[1] >> 0x18);
  param_1[9] = (char)puVar1[2];
  param_1[10] = (char)((uint)puVar1[2] >> 8);
  param_1[0xb] = (char)((uint)puVar1[2] >> 0x10);
  param_1[0xc] = (char)((uint)puVar1[2] >> 0x18);
  return 0xd;
}

// ===== 08012882 PcCmd_AppUpdate

/* cmd 0xF0 0xAC -> reply 0xF1 then reboot into bootloader (BKP magic 0x1234) */

undefined4 PcCmd_AppUpdate(undefined1 *param_1,int param_2)

{
  if (*(char *)(param_2 + 1) == -0x54) {
    *param_1 = 0xf1;
    param_1[1] = 0;
    return 2;
  }
  return 0;
}

// ===== 080128b6 PcCmd_RebootToApp

/* cmd 0xFC 0xCA -> reply 0xFD then reboot (BKP magic 0x5678) */

undefined4 PcCmd_RebootToApp(undefined1 *param_1,int param_2)

{
  if (*(char *)(param_2 + 1) == -0x36) {
    *param_1 = 0xfd;
    param_1[1] = 0;
    return 2;
  }
  return 0;
}

// ===== 080128e2 Device_GetInfo

void Device_GetInfo(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = Boot_InfoTable();
  *param_1 = &DAT_08012974;
  *(undefined1 *)(param_1 + 1) = *(undefined1 *)(iVar1 + 0xc);
  *(undefined1 *)((int)param_1 + 5) = *(undefined1 *)(iVar1 + 0xd);
  *(undefined1 *)((int)param_1 + 6) = *(undefined1 *)(iVar1 + 0xe);
  *(undefined1 *)((int)param_1 + 7) = *(undefined1 *)(iVar1 + 0xf);
  *(undefined1 *)(param_1 + 2) = 1;
  *(undefined1 *)((int)param_1 + 9) = 0;
  *(undefined1 *)((int)param_1 + 10) = 0;
  *(undefined1 *)((int)param_1 + 0xb) = 0xc;
  *(undefined1 *)(param_1 + 3) = *(undefined1 *)(iVar1 + 0x10);
  *(undefined1 *)((int)param_1 + 0xd) = *(undefined1 *)(iVar1 + 0x11);
  *(undefined1 *)((int)param_1 + 0xe) = *(undefined1 *)(iVar1 + 0x12);
  *(undefined1 *)((int)param_1 + 0xf) = *(undefined1 *)(iVar1 + 0x13);
  return;
}

// ===== 0801291e Device_GetSerial

void Device_GetSerial(undefined1 *param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  iVar1 = DAT_08012994;
  if (param_1 != (undefined1 *)0x0) {
    *param_1 = *(undefined1 *)(DAT_08012994 + 4);
    param_1[1] = *(undefined1 *)(iVar1 + 5);
    param_1[2] = *(undefined1 *)(iVar1 + 6);
    param_1[3] = *(undefined1 *)(iVar1 + 7);
    uVar2 = Device_UidHash();
    *(undefined2 *)(param_1 + 4) = uVar2;
    *(undefined2 *)(param_1 + 6) = 0;
  }
  return;
}

// ===== 08012942 Device_UidHash

/* sum of UID halves mod 10000 */

uint Device_UidHash(void)

{
  uint *puVar1;
  
  puVar1 = (uint *)*DAT_0801299c;
  return (puVar1[2] + puVar1[1] + *puVar1 + (*puVar1 >> 0x10) + (puVar1[1] >> 0x10) +
          (puVar1[2] >> 0x10) & 0xffff) % 10000;
}

// ===== 080129b4 GUI_ClearRect

/* emWin */

void GUI_ClearRect(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_24 [2];
  
  GUI_Lock();
  iVar1 = *(int *)(*DAT_08012a0c + 0x4c);
  iVar3 = *(int *)(*DAT_08012a0c + 0x50);
  iVar2 = WM__InitIVRSearch(0);
  if (iVar2 != 0) {
    do {
      local_24[0] = 0;
      GUI__DrawLine(param_1 + iVar1,param_2 + iVar3,param_3 + iVar1,param_4 + iVar3,local_24);
      iVar2 = WM__GetNextIVR();
    } while (iVar2 != 0);
  }
  GUI_Unlock();
  return;
}

