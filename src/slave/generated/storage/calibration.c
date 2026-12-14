/*
 * generated/storage/calibration.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08008ac0 .. 0x08008c58
 */
#include "ghidra_types.h"

// ===== 08008ac0 Calib_Defaults

/* all gains 0x4000 (1.0 in Q14) */

void Calib_Defaults(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_08008c48;
  *(undefined2 *)(DAT_08008c48 + 2) = 0x4000;
  for (iVar2 = 0; iVar2 < 8; iVar2 = iVar2 + 1) {
    iVar3 = iVar1 + iVar2 * 2;
    *(undefined2 *)(iVar3 + 4) = 0x4000;
    *(undefined2 *)(iVar3 + 0x14) = 0x4000;
  }
  return;
}

// ===== 08008adc CalibFlash_ReadWord

undefined4 CalibFlash_ReadWord(undefined4 *param_1)

{
  if ((uint)(DAT_08008c4c + (int)param_1) < 0x400) {
    return *param_1;
  }
  return 0;
}

// ===== 08008aee CalibFlash_ProgramWord

longlong CalibFlash_ProgramWord(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if ((uint)(DAT_08008c4c + param_1) < 0x400) {
    fmc_unlock();
    fmc_flag_clear(0x34);
    iVar1 = fmc_word_program(param_1,param_2);
    fmc_lock();
    return CONCAT44(param_4,-(uint)(iVar1 == 0) >> 0x1f);
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 08008b76 CalibFlash_ErasePage

void CalibFlash_ErasePage(void)

{
  undefined4 unaff_r7;
  
  fmc_unlock();
  fmc_flag_clear(0x34);
  fmc_page_erase(DAT_08008c50);
  fmc_lock(unaff_r7);
  return;
}

// ===== 08008b90 Calib_Save

/* program and verify 0x3C bytes */

undefined8 Calib_Save(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 in_r3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  
  iVar2 = DAT_08008c48;
  uVar4 = 1;
  uVar6 = 0;
  iVar5 = DAT_08008c50;
  do {
    if (0x3b < uVar6) {
LAB_08008b70:
      return CONCAT44(in_r3,uVar4);
    }
    iVar1 = *(int *)(iVar2 + uVar6);
    CalibFlash_ProgramWord(iVar5,iVar1);
    iVar3 = CalibFlash_ReadWord(iVar5);
    if (iVar1 != iVar3) {
      uVar4 = 0;
      goto LAB_08008b70;
    }
    iVar5 = iVar5 + 4;
    uVar6 = uVar6 + 4 & 0xffff;
  } while( true );
}

// ===== 08008bfc Calib_LoadRaw

void Calib_LoadRaw(void)

{
  __aeabi_memcpy4(DAT_08008c48,DAT_08008c50,0x3c);
  return;
}

// ===== 08008c06 Calib_Load

/* check 0xAA55 and checksum, clamp gains to +-20 % */

void Calib_Load(void)

{
  ushort *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  Calib_LoadRaw();
  puVar1 = DAT_08008c48;
  if ((DAT_08008c48[0x1c] != 0xaa55) || (uVar2 = Calib_Checksum(), *puVar1 != uVar2)) {
    Calib_Defaults();
  }
  puVar1 = DAT_08008c48;
  iVar3 = 0x4000 - (uint)DAT_08008c48[1];
  if (iVar3 < 1) {
    iVar3 = DAT_08008c48[1] - 0x4000;
  }
  if (0xccc < iVar3) {
    DAT_08008c48[1] = 0x4000;
  }
  for (iVar3 = 0; iVar3 < 8; iVar3 = iVar3 + 1) {
    iVar4 = 0x4000 - (uint)puVar1[iVar3 + 2];
    if (iVar4 < 1) {
      iVar4 = puVar1[iVar3 + 2] - 0x4000;
    }
    if (0xccc < iVar4) {
      puVar1[iVar3 + 2] = 0x4000;
    }
    iVar4 = 0x4000 - (uint)puVar1[iVar3 + 10];
    if (iVar4 < 1) {
      iVar4 = puVar1[iVar3 + 10] - 0x4000;
    }
    if (0xccc < iVar4) {
      puVar1[iVar3 + 10] = 0x4000;
    }
  }
  return;
}

// ===== 08008c2c Calib_Checksum

/* byte sum over 0x3A bytes */

short Calib_Checksum(void)

{
  short sVar1;
  int iVar2;
  byte *pbVar3;
  
  sVar1 = 0;
  iVar2 = 0x3a;
  pbVar3 = DAT_08008c54;
  while (iVar2 != 0) {
    sVar1 = (ushort)*pbVar3 + sVar1;
    iVar2 = iVar2 + -1;
    pbVar3 = pbVar3 + 1;
  }
  return sVar1;
}

