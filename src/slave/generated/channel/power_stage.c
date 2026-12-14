/*
 * channel/power_stage.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 000051f0 PowerStage_Init

/* fuzzy 1.00 from 0x08003e6c */

void PowerStage_Init(undefined1 *param_1,undefined1 param_2)

{
  param_1[1] = param_2;
  param_1[2] = 4;
  *param_1 = 2;
  return;
}

// ===== 000051fc PowerStage_StartCharge

/* exact 1.00 from 0x08003e78 */

undefined4 PowerStage_StartCharge(char *param_1,undefined4 param_2)

{
  if (*param_1 == '\x02') {
    return 0;
  }
  PowerStage_SetCommand(param_1,1,param_2);
  param_1[2] = '\x01';
  return 1;
}

// ===== 00005214 PowerStage_TryStartDischarge

/* skips if no battery */

longlong PowerStage_TryStartDischarge
                   (char *param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  if (*param_1 == '\x02') {
    return (ulonglong)param_4 << 0x20;
  }
  PowerStage_SetCommand(param_1,2,param_2);
  param_1[2] = '\x02';
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  return CONCAT44(param_4,1);
}

// ===== 0000523a PowerStage_Off

/* callgraph 0.96 from 0x08003ebe */

void PowerStage_Off(int param_1)

{
  PowerStage_SetCommand(param_1,0,0);
  *(undefined1 *)(param_1 + 2) = 0;
  return;
}

// ===== 0000525e PowerStage_StartDischarge

/* exact 1.00 from 0x08003ee2 */

undefined8
PowerStage_StartDischarge(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  PowerStage_SetCommand(param_1,2,param_2);
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  *(undefined1 *)(param_1 + 2) = 2;
  return CONCAT44(param_4,1);
}

// ===== 00005276 PowerStage_BatteryState

/* exact 1.00 from 0x08003efa */

undefined4 PowerStage_BatteryState(char *param_1)

{
  if (*param_1 == '\x02') {
    return 4;
  }
  return 1;
}

// ===== 00005286 PowerStage_Update

/* callgraph 0.68 from 0x08003f0a */

void PowerStage_Update(int param_1)

{
  memcpy(param_1 + 0x10,param_1 + 4,0xc);
  PowerStage_Update_frag_000052c4(param_1);
  PowerStage_Update_frag_000052a2(param_1);
  return;
}

// ===== 000052a2 PowerStage_Update_frag_000052a2

/* compiler fragment; callers: PowerStage_Update */

void PowerStage_Update_frag_000052a2(undefined1 *param_1)

{
  undefined1 uVar1;
  
  if (param_1[0xf] == '\0') {
    uVar1 = 2;
  }
  else {
    uVar1 = 0;
  }
  *param_1 = uVar1;
  return;
}

// ===== 000052b8 PowerStage_SetCommand

undefined4 PowerStage_SetCommand(int param_1)

{
  undefined4 unaff_r7;
  
  PowerStage_SetCommand_frag_0000567a((int)*(char *)(param_1 + 1));
  return unaff_r7;
}

// ===== 000052c4 PowerStage_Update_frag_000052c4

/* compiler fragment; callers: PowerStage_Update */

undefined4 PowerStage_Update_frag_000052c4(int param_1)

{
  undefined4 unaff_r7;
  
  PowerStage_ReadHw((int)*(char *)(param_1 + 1),param_1 + 4);
  return unaff_r7;
}

// ===== 0000567a PowerStage_SetCommand_frag_0000567a

/* compiler fragment; callers: PowerStage_SetCommand */

undefined4 PowerStage_SetCommand_frag_0000567a(int param_1,undefined1 param_2,undefined2 param_3)

{
  undefined1 *puVar1;
  
  if (param_1 < 8) {
    puVar1 = (undefined1 *)(DAT_000057d8 + param_1 * 4);
    *puVar1 = param_2;
    *(undefined2 *)(puVar1 + 2) = param_3;
    return 0;
  }
  return 1;
}

// ===== 000056b2 PowerStage_ReadHw

void PowerStage_ReadHw(int param_1,undefined2 *param_2)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  
  if (7 < param_1) {
    return;
  }
  pcVar3 = (char *)(DAT_000057dc + param_1 * 0x34);
  pcVar4 = pcVar3 + 0xc;
  if (*pcVar3 == '\0') {
    pcVar4[0] = '\0';
    pcVar4[1] = '\0';
    pcVar4[2] = '\0';
    pcVar4[3] = '\0';
  }
  param_2[1] = *(undefined2 *)(pcVar3 + 0x22);
  param_2[2] = *(undefined2 *)(pcVar3 + 0x24);
  *param_2 = (short)*(undefined4 *)pcVar4;
  param_2[3] = *(undefined2 *)(pcVar3 + 0x2e);
  iVar1 = DAT_000057e0;
  if ((param_1 == 0) || (param_1 == 1)) {
    iVar2 = 3;
  }
  else if ((param_1 == 2) || (param_1 == 3)) {
    iVar2 = 2;
  }
  else if ((param_1 == 4) || (param_1 == 5)) {
    iVar2 = 1;
  }
  else {
    iVar2 = 0;
  }
  *(undefined1 *)(param_2 + 4) = *(undefined1 *)(DAT_000057e0 + iVar2);
  *(undefined1 *)((int)param_2 + 9) = *(undefined1 *)(iVar1 + 4);
  *(char *)(param_2 + 5) = pcVar3[0x33];
  *(char *)((int)param_2 + 0xb) = pcVar3[0x32];
  pcVar3[0x33] = '\0';
  return;
}

// ===== 0000740e PowerStage_UpdateAll

/* exact 1.00 from 0x0800676c */

void PowerStage_UpdateAll(void)

{
  int iVar1;
  
  iVar1 = DAT_00007578;
  PowerStage_Update(DAT_00007578);
  PowerStage_Update(iVar1 + 0x20);
  PowerStage_Update(iVar1 + 0x40);
  PowerStage_Update(iVar1 + 0x60);
  PowerStage_Update(iVar1 + 0x80);
  PowerStage_Update(iVar1 + 0xa0);
  PowerStage_Update(iVar1 + 0xc0);
  PowerStage_Update(iVar1 + 0xe0);
  return;
}

