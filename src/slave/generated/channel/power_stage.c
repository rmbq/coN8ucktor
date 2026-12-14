/*
 * generated/channel/power_stage.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08003e6c .. 0x08003f4c
 */
#include "ghidra_types.h"

// ===== 08003e6c PowerStage_Init

/* stage[1] = channel index */

void PowerStage_Init(undefined1 *param_1,undefined1 param_2)

{
  param_1[1] = param_2;
  param_1[2] = 4;
  *param_1 = 2;
  return;
}

// ===== 08003e78 PowerStage_StartCharge

/* command charge with current */

undefined4 PowerStage_StartCharge(char *param_1,undefined4 param_2)

{
  if (*param_1 == '\x02') {
    return 0;
  }
  PowerStage_SetCommand(param_1,1,param_2);
  param_1[2] = '\x01';
  return 1;
}

// ===== 08003ebe PowerStage_Off

/* command off */

void PowerStage_Off(int param_1)

{
  PowerStage_SetCommand(param_1,0);
  *(undefined1 *)(param_1 + 2) = 0;
  return;
}

// ===== 08003ee2 PowerStage_StartDischarge

/* command discharge with current */

undefined8
PowerStage_StartDischarge(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  PowerStage_SetCommand(param_1,2,param_2);
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  *(undefined1 *)(param_1 + 2) = 2;
  return CONCAT44(param_4,1);
}

// ===== 08003efa PowerStage_BatteryState

/* 4 = no battery, 1 = battery present */

undefined4 PowerStage_BatteryState(char *param_1)

{
  if (*param_1 == '\x02') {
    return 4;
  }
  return 1;
}

// ===== 08003f0a PowerStage_Update

/* copy filtered measurements, detect battery presence */

void PowerStage_Update(undefined1 *param_1)

{
  memcpy(param_1 + 0x10,param_1 + 4,0xc);
  PowerStage_ReadHw(param_1);
  if (param_1[0xf] == '\0') {
    *param_1 = 2;
    return;
  }
  *param_1 = 0;
  return;
}

// ===== 08003f38 PowerStage_SetCommand

/* command table {mode, current} for the control loop */

undefined4 PowerStage_SetCommand(int param_1,undefined1 param_2,undefined2 param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_08004c7c;
  iVar2 = (int)*(char *)(param_1 + 1);
  if (iVar2 < 8) {
    *(undefined1 *)(DAT_08004c7c + iVar2 * 4) = param_2;
    *(undefined2 *)(iVar1 + iVar2 * 4 + 2) = param_3;
    return 0;
  }
  return 1;
}

// ===== 08003f40 PowerStage_ReadHw

/* voltage/current/temperature from the ADC tables */

void PowerStage_ReadHw(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)*(char *)(param_1 + 1);
  if (7 < iVar1) {
    return;
  }
  iVar2 = DAT_08004c78 + iVar1 * 0x34;
  if (*(char *)(DAT_08004c78 + iVar1 * 0x34) == '\0') {
    *(undefined4 *)(iVar2 + 0xc) = 0;
  }
  *(undefined2 *)(param_1 + 6) = *(undefined2 *)(iVar2 + 0x22);
  *(undefined2 *)(param_1 + 8) = *(undefined2 *)(iVar2 + 0x24);
  *(short *)(param_1 + 4) = (short)*(undefined4 *)(iVar2 + 0xc);
  *(undefined2 *)(param_1 + 10) = *(undefined2 *)(iVar2 + 0x2e);
  if ((iVar1 == 0) || (iVar1 == 1)) {
    *(undefined1 *)(param_1 + 0xc) = DAT_08004c84[3];
  }
  else if ((iVar1 == 2) || (iVar1 == 3)) {
    *(undefined1 *)(param_1 + 0xc) = DAT_08004c84[2];
  }
  else if ((iVar1 == 4) || (iVar1 == 5)) {
    *(undefined1 *)(param_1 + 0xc) = DAT_08004c84[1];
  }
  else {
    *(undefined1 *)(param_1 + 0xc) = *DAT_08004c84;
  }
  *(undefined1 *)(param_1 + 0xd) = DAT_08004c84[4];
  *(undefined1 *)(param_1 + 0xe) = *(undefined1 *)(iVar2 + 0x33);
  *(undefined1 *)(param_1 + 0xf) = *(undefined1 *)(iVar2 + 0x32);
  *(undefined1 *)(iVar2 + 0x33) = 0;
  return;
}

