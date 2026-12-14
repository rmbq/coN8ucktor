/*
 * storage/storage.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 000038c0 Flash_IrqHandler

/* compiler fragment; callers: IRQ30_Handler */

undefined4 Flash_IrqHandler(void)

{
  undefined4 unaff_r7;
  
  if ((code *)*DAT_00003b24 == (code *)0x0) {
    return 0;
  }
  (*(code *)*DAT_00003b24)();
  return unaff_r7;
}

// ===== 000038d0 Flash_GetLockStatus

uint Flash_GetLockStatus(int param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if (param_1 == 0) {
    uVar1 = (*DAT_00003b28 & 3) >> 1;
  }
  else if (param_1 == 1) {
    return *DAT_00003b28 & 1;
  }
  return uVar1;
}

// ===== 000038ee Flash_LockSet

undefined4 Flash_LockSet(int param_1)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = DAT_00003b30;
  uVar3 = DAT_00003b1c;
  puVar1 = DAT_00003b18;
  if (param_1 == 0) {
    DAT_00003b18[1] = DAT_00003b20 | DAT_00003b18[1] & DAT_00003b30;
    puVar1[1] = uVar3 | uVar2 & puVar1[1];
    uVar2 = *puVar1;
    uVar3 = 2;
  }
  else {
    if (param_1 != 1) {
      return 1;
    }
    DAT_00003b18[1] = DAT_00003b20 | DAT_00003b18[1] & DAT_00003b30;
    puVar1[1] = uVar3 | uVar2 & puVar1[1];
    uVar2 = *puVar1;
    uVar3 = 1;
  }
  *puVar1 = uVar2 & ~uVar3;
  return 0;
}

// ===== 00003934 Flash_UnlockSet

undefined4 Flash_UnlockSet(int param_1)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = DAT_00003b30;
  puVar1 = DAT_00003b2c;
  uVar2 = DAT_00003b1c;
  if (param_1 == 0) {
    DAT_00003b2c[3] = DAT_00003b20 | DAT_00003b2c[3] & DAT_00003b30;
    puVar1[3] = uVar2 | uVar3 & puVar1[3];
    uVar2 = *puVar1;
    uVar3 = 0x40;
  }
  else {
    if (param_1 != 1) {
      return 1;
    }
    DAT_00003b2c[3] = DAT_00003b20 | DAT_00003b2c[3] & DAT_00003b30;
    puVar1[3] = uVar2 | uVar3 & puVar1[3];
    uVar2 = *puVar1;
    uVar3 = 0x20;
  }
  *puVar1 = uVar2 & ~uVar3;
  return 0;
}

// ===== 0000397e Flash_Init

/* wait states by HCLK (1..12 MHz steps) */

longlong Flash_Init(uint param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  
  puVar4 = DAT_00003b34;
  uVar3 = DAT_00003b30;
  uVar2 = DAT_00003b20;
  if ((((param_2 != 1) && (param_2 != 2)) && (param_2 != 4)) &&
     (((param_2 != 6 && (param_2 != 8)) && (param_2 != 0xc)))) {
    return CONCAT44(param_1,4);
  }
  DAT_00003b34[0xb] = DAT_00003b34[0xb] & DAT_00003b30 | DAT_00003b20;
  uVar1 = DAT_00003b1c;
  puVar4[0xb] = puVar4[0xb] & uVar3 | DAT_00003b1c;
  puVar4[8] = param_3 << 9 & (uint)puVar4 >> 0x15 | DAT_00003b38 & puVar4[8];
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar2;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar1;
  uVar5 = DAT_00003b3c;
  *puVar4 = (param_2 & 0xf) << 5 | *puVar4 & DAT_00003b3c;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar2;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar1;
  puVar4[1] = param_2 * 0x17 & 0xff | puVar4[1] & 0xffffff00;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar2;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar1;
  puVar4[2] = param_2 * 0xd800000 >> 0x17 | uVar5 & puVar4[2];
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar2;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar1;
  puVar4[3] = param_2 * DAT_00003c2c & 0x3ffff | puVar4[3] & 0xfffc0000;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar2;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar1;
  puVar4[4] = param_2 * DAT_00003c30 & 0x1fffff | puVar4[4] & 0xffe00000;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar2;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar1;
  uVar5 = DAT_00003c34;
  puVar4[5] = param_2 * 0x1800000 >> 0x14 | puVar4[5] & DAT_00003c34;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar2;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar1;
  puVar4[6] = param_2 * 0xf000000 >> 0x14 | uVar5 & puVar4[6];
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar2;
  puVar4[0xb] = puVar4[0xb] & uVar3 | uVar1;
  puVar4[7] = param_2 * 0x1f400000 >> 0x13 | puVar4[7] & 0xffffe000;
  if (param_2 == 8) {
    uVar5 = puVar4[0xb];
  }
  else {
    uVar5 = puVar4[0xb];
    if (param_2 != 0xc) {
      puVar4[0xb] = uVar2 | uVar5 & uVar3;
      puVar4[0xb] = uVar1 | uVar3 & puVar4[0xb];
      puVar4[8] = puVar4[8] & 0xfffffff3;
      goto LAB_00003b0e;
    }
  }
  puVar4[0xb] = uVar2 | uVar5 & uVar3;
  puVar4[0xb] = uVar1 | uVar3 & puVar4[0xb];
  puVar4[8] = puVar4[8] & 0xfffffff3 | 4;
LAB_00003b0e:
  *DAT_00003b24 = param_1;
  return (ulonglong)param_1 << 0x20;
}

// ===== 00003b40 Flash_WriteWord

/* address < 0x10000, word aligned */

longlong Flash_WriteWord(undefined4 *param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  
  uVar4 = DAT_00003c94;
  puVar3 = DAT_00003c90;
  uVar1 = DAT_00003c38;
  if (((undefined4 *)0xffff < param_1) || (((uint)param_1 & 3) != 0)) {
    return CONCAT44(param_1,4);
  }
  DAT_00003c90[3] = DAT_00003c90[3] & DAT_00003c94 | DAT_00003c38;
  uVar2 = DAT_00003c8c;
  puVar3[3] = puVar3[3] & uVar4 | DAT_00003c8c;
  puVar3[4] = 0xffffffff;
  do {
  } while ((*puVar3 >> 4 & 1) != 0);
  puVar3[3] = puVar3[3] & uVar4 | uVar1;
  puVar3[3] = puVar3[3] & uVar4 | uVar2;
  *puVar3 = *puVar3 & 0xfffffffc | 1;
  *param_1 = param_2;
  do {
  } while ((*puVar3 >> 4 & 1) != 0);
  puVar3[3] = uVar1 | puVar3[3] & uVar4;
  puVar3[3] = uVar2 | uVar4 & puVar3[3];
  puVar3[4] = 0;
  return ZEXT48(param_1) << 0x20;
}

// ===== 00003bb8 Flash_WriteByte

undefined4 Flash_WriteByte(undefined1 *param_1)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  
  uVar4 = DAT_00003c94;
  puVar3 = DAT_00003c90;
  uVar1 = DAT_00003c38;
  if ((undefined1 *)0xffff < param_1) {
    return 4;
  }
  DAT_00003c90[3] = DAT_00003c90[3] & DAT_00003c94 | DAT_00003c38;
  uVar2 = DAT_00003c8c;
  puVar3[3] = puVar3[3] & uVar4 | DAT_00003c8c;
  puVar3[4] = 0xffffffff;
  do {
  } while ((*puVar3 >> 4 & 1) != 0);
  puVar3[3] = puVar3[3] & uVar4 | uVar1;
  puVar3[3] = puVar3[3] & uVar4 | uVar2;
  *puVar3 = *puVar3 & 0xfffffffc | 2;
  *param_1 = 0;
  do {
  } while ((*puVar3 >> 4 & 1) != 0);
  puVar3[3] = uVar1 | puVar3[3] & uVar4;
  puVar3[3] = uVar2 | uVar4 & puVar3[3];
  puVar3[4] = 0;
  return 0;
}

// ===== 00003c3c Flash_SetWaitCycle

/* unlock 0x5A5A/0xA5A5 then set wait states */

undefined4 Flash_SetWaitCycle(int param_1)

{
  uint *puVar1;
  uint uVar2;
  
  *DAT_00003c98 = *DAT_00003c98 | 0x80000000;
  uVar2 = DAT_00003c94;
  puVar1 = DAT_00003c90;
  DAT_00003c90[3] = DAT_00003c9c | DAT_00003c90[3] & DAT_00003c94;
  puVar1[3] = DAT_00003c8c | uVar2 & puVar1[3];
  if (param_1 == 0) {
    *puVar1 = *puVar1 & 0xfffffff3;
  }
  else {
    if (param_1 == 1) {
      uVar2 = 4;
    }
    else {
      uVar2 = 8;
    }
    *puVar1 = uVar2 | *puVar1 & 0xfffffff3;
  }
  return 0;
}

// ===== 000064b8 Calib_frag_000064b8

/* compiler fragment; callers: Calib_Load,Settings_Load */

void Calib_frag_000064b8(int param_1,uint param_2,int param_3)

{
  uint uVar1;
  
  for (uVar1 = 0; uVar1 < param_2; uVar1 = uVar1 + 1) {
    *(undefined1 *)(param_1 + uVar1) = *(undefined1 *)(param_3 + uVar1);
  }
  return;
}

// ===== 000064ca Calib_Defaults

void Calib_Defaults(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_000066bc;
  *(undefined2 *)(DAT_000066bc + 2) = 0x4000;
  iVar2 = 0;
  do {
    iVar3 = iVar1 + iVar2 * 2;
    *(undefined2 *)(iVar3 + 4) = 0x4000;
    *(undefined2 *)(iVar3 + 0x14) = 0x4000;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 8);
  *(undefined2 *)(iVar1 + 0x28) = 0;
  *(undefined4 *)(iVar1 + 0x24) = 0;
  return;
}

// ===== 000064ee CalibFlash_ProgramWord

undefined4 CalibFlash_ProgramWord(int *param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 1;
  disableIRQinterrupts();
  iVar1 = Flash_WriteWord();
  enableIRQinterrupts();
  if ((iVar1 != 0) || (*param_1 != param_2)) {
    uVar2 = 0;
  }
  return uVar2;
}

// ===== 0000650e Calib_Save

undefined8 Calib_Save(int param_1,int *param_2,uint param_3)

{
  byte bVar1;
  ushort uVar2;
  uint3 uVar3;
  int *piVar4;
  byte *pbVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  undefined4 uStack_20;
  
  piVar4 = DAT_000066c0;
  uVar8 = 1;
  uVar7 = 0;
  do {
    if (param_3 <= uVar7) {
LAB_0000655a:
      return CONCAT44(uStack_20,uVar8);
    }
    pbVar5 = (byte *)(param_1 + uVar7);
    bVar1 = *pbVar5;
    piVar4[1] = (uint)bVar1;
    uVar2 = CONCAT11(pbVar5[1],bVar1);
    piVar4[1] = (uint)uVar2;
    uVar3 = CONCAT12(pbVar5[2],uVar2);
    piVar4[1] = (uint)uVar3;
    piVar4[1] = CONCAT13(pbVar5[3],uVar3);
    CalibFlash_ProgramWord(param_2);
    iVar6 = *param_2;
    *piVar4 = iVar6;
    if (piVar4[1] != iVar6) {
      uVar8 = 0;
      goto LAB_0000655a;
    }
    param_2 = param_2 + 1;
    uVar7 = uVar7 + 4 & 0xffff;
  } while( true );
}

// ===== 0000657a Calib_ClampGains

void Calib_ClampGains(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = DAT_000066c8;
  iVar2 = DAT_000066c4;
  iVar1 = DAT_000066bc;
  iVar4 = 0x4000 - (uint)*(ushort *)(DAT_000066bc + 2);
  if (iVar4 < 1) {
    iVar4 = (uint)*(ushort *)(DAT_000066bc + 2) + DAT_000066c4;
  }
  if (DAT_000066c8 <= iVar4) {
    *(undefined2 *)(DAT_000066bc + 2) = 0x4000;
  }
  iVar4 = 0;
  do {
    iVar5 = iVar1 + iVar4 * 2;
    iVar6 = 0x4000 - (uint)*(ushort *)(iVar5 + 4);
    if (iVar6 < 1) {
      iVar6 = (uint)*(ushort *)(iVar5 + 4) + iVar2;
    }
    if (iVar3 <= iVar6) {
      *(undefined2 *)(iVar5 + 4) = 0x4000;
    }
    iVar6 = 0x4000 - (uint)*(ushort *)(iVar5 + 0x14);
    if (iVar6 < 1) {
      iVar6 = (uint)*(ushort *)(iVar5 + 0x14) + iVar2;
    }
    if (iVar3 <= iVar6) {
      *(undefined2 *)(iVar5 + 0x14) = 0x4000;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 8);
  return;
}

// ===== 000065c4 Calib_Load

void Calib_Load(void)

{
  ushort *puVar1;
  uint uVar2;
  
  puVar1 = DAT_000066bc;
  Calib_frag_000064b8(DAT_000066bc,0x30,0xfc00);
  if (puVar1[0x17] == DAT_000066cc) {
    uVar2 = Calib_Checksum();
    if (*puVar1 == uVar2) goto LAB_000065ea;
  }
  Calib_Defaults();
LAB_000065ea:
  Calib_ClampGains();
  return;
}

// ===== 000065f0 Calib_Checksum

short Calib_Checksum(void)

{
  short sVar1;
  int iVar2;
  byte *pbVar3;
  
  sVar1 = 0;
  iVar2 = 0x2e;
  pbVar3 = DAT_000066d0;
  while (iVar2 != 0) {
    sVar1 = sVar1 + (ushort)*pbVar3;
    pbVar3 = pbVar3 + 1;
    iVar2 = iVar2 + -1;
  }
  return sVar1;
}

// ===== 0000660a Settings_Checksum

short Settings_Checksum(void)

{
  short sVar1;
  byte *pbVar2;
  int iVar3;
  
  sVar1 = 0;
  pbVar2 = DAT_000066d4;
  iVar3 = 0x2a;
  while (iVar3 != 0) {
    sVar1 = sVar1 + (ushort)*pbVar2;
    pbVar2 = pbVar2 + 1;
    iVar3 = iVar3 + -1;
  }
  return sVar1;
}

// ===== 00006624 frag_00006624

/* compiler fragment; callers:  */

undefined4 frag_00006624(void)

{
  undefined4 unaff_r7;
  
  Board_Init_frag_00008e62();
  disableIRQinterrupts();
  Flash_WriteByte(0xfe00);
  enableIRQinterrupts();
  return unaff_r7;
}

// ===== 00006638 Settings_frag_00006638

/* compiler fragment; callers: HostLink_HandleFrame,SelfTest_Process,Settings_Load */

void Settings_frag_00006638(void)

{
  frag_00006624();
  Calib_Save(DAT_000066d4,0xfe00,0x2c);
  return;
}

// ===== 0000664c Settings_Defaults

void Settings_Defaults(void)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  uint uVar3;
  
  puVar1 = DAT_000066d4;
  *(undefined1 *)(DAT_000066d4 + 1) = 0;
  puVar1[0x12] = (short)DAT_000066d8;
  puVar1[0x13] = 1000;
  uVar3 = 0;
  *(undefined1 *)((int)puVar1 + 3) = 0;
  *puVar1 = 0;
  do {
    puVar1[uVar3 + 2] = 0;
    puVar1[uVar3 + 10] = 0;
    uVar3 = uVar3 + 1;
  } while (uVar3 < 8);
  puVar1[0x14] = (short)DAT_000066dc;
  uVar2 = Settings_Checksum();
  puVar1[0x15] = uVar2;
  return;
}

// ===== 0000667e Settings_Load

void Settings_Load(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_000066d4;
  Calib_frag_000064b8(DAT_000066d4,0x2c,0xfe00);
  if ((*(ushort *)(iVar1 + 0x28) == DAT_000066dc) &&
     (uVar2 = Settings_Checksum(), *(ushort *)(iVar1 + 0x2a) == uVar2)) {
    return;
  }
  Settings_Defaults();
  Settings_frag_00006638();
  return;
}

// ===== 00008e34 Flash_ClearLocks

undefined4 Flash_ClearLocks(void)

{
  int iVar1;
  undefined4 unaff_r7;
  
  iVar1 = Flash_GetLockStatus(1);
  if (iVar1 == 1) {
    Flash_LockSet();
    Flash_UnlockSet(1);
  }
  iVar1 = Flash_GetLockStatus(0);
  if (iVar1 == 1) {
    Flash_LockSet(0);
    Flash_UnlockSet(0);
  }
  return unaff_r7;
}

