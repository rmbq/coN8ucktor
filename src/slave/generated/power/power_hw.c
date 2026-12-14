/*
 * generated/power/power_hw.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08004290 .. 0x080058f8
 */
#include "ghidra_types.h"

// ===== 08004290 PowerHw_Init

/* 8 channels, PWM full scale 4800 */

void PowerHw_Init(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  for (iVar2 = 0; iVar1 = DAT_08004c78, iVar2 < 8; iVar2 = iVar2 + 1) {
    iVar3 = DAT_08004c78 + iVar2 * 0x34;
    *(undefined1 *)(iVar3 + 1) = 0;
    *(undefined2 *)(iVar3 + 0x10) = 0x12c0;
    *(undefined2 *)(iVar3 + 0x1c) = 0x12c0;
    *(undefined1 *)(iVar3 + 0x32) = 0;
    *(undefined1 *)(iVar3 + 0x33) = 0;
    *(undefined1 *)(iVar1 + iVar2 * 0x34) = 0;
    *(undefined1 *)(DAT_08004c7c + iVar2 * 4) = 0;
    *(undefined1 *)(DAT_08004c80 + iVar2 * 4) = 0;
  }
  return;
}

// ===== 080042d8 PowerHw_StopAll

void PowerHw_StopAll(void)

{
  int iVar1;
  uint uVar2;
  
  for (uVar2 = 0; iVar1 = DAT_08004c78, uVar2 = uVar2 & 0xff, uVar2 < 8; uVar2 = uVar2 + 1) {
    *(undefined1 *)(DAT_08004c78 + uVar2 * 0x34 + 1) = 3;
    *(undefined1 *)(iVar1 + uVar2 * 0x34) = 0;
    PowerHw_SetChargePwm(uVar2,0x12c0);
    PowerHw_SetDischargePwm(uVar2,0);
  }
  return;
}

// ===== 08004328 PowerHw_StopChannel

void PowerHw_StopChannel(int param_1)

{
  PowerHw_SetChargePwm(param_1,0x12c0);
  PowerHw_SetDischargePwm(param_1,0);
  *(undefined1 *)(DAT_08004c78 + param_1 * 0x34 + 1) = 0;
  return;
}

// ===== 080043dc PowerHw_TrackMinDuty

/* learn minimum buck duty for regulation */

void PowerHw_TrackMinDuty(int param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  
  uVar2 = (uint)*(ushort *)(param_1 + 0x16);
  if ((int)uVar2 < param_2) {
    *(short *)(param_1 + 0x16) = (short)param_2;
    *(undefined2 *)(param_1 + 0x14) = *(undefined2 *)(param_1 + 0x10);
    *(undefined2 *)(param_1 + 0x18) = 0;
  }
  else if ((((param_2 < (int)((uVar2 * 5) / 10)) &&
            (*(ushort *)(param_1 + 0x10) <= *(ushort *)(param_1 + 0x14))) && (400 < uVar2)) &&
          (uVar1 = *(short *)(param_1 + 0x18) + 1, *(ushort *)(param_1 + 0x18) = uVar1, 1 < uVar1))
  {
    uVar1 = *(short *)(param_1 + 0x14) + 10;
    *(ushort *)(param_1 + 0x12) = uVar1;
    if (2000 < uVar1) {
      *(undefined2 *)(param_1 + 0x12) = 2000;
    }
    *(undefined2 *)(param_1 + 0x16) = 0;
    *(undefined2 *)(param_1 + 0x18) = 0;
    *(undefined2 *)(param_1 + 0x14) = 3000;
    *(undefined2 *)(param_1 + 0x10) = 3000;
  }
  return;
}

// ===== 0800443e PowerHw_RegulateCharge

/* step charge PWM toward the target current */

int PowerHw_RegulateCharge(int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = (param_3 - param_2) / 2;
  if (iVar2 < 0x12d) {
    if (iVar2 < -0x14) {
      iVar2 = -0x14;
    }
  }
  else {
    iVar2 = 300;
  }
  if (10 < iVar2 + 5U) {
    iVar3 = DAT_08004c78 + param_1 * 0x34;
    uVar1 = iVar2 + (uint)*(ushort *)(iVar3 + 0x10);
    if ((int)uVar1 < (int)(uint)*(ushort *)(iVar3 + 0x12)) {
      uVar1 = (uint)*(ushort *)(iVar3 + 0x12);
    }
    *(short *)(iVar3 + 0x10) = (short)uVar1;
    PowerHw_TrackMinDuty(iVar3);
    PowerHw_SetChargePwm(param_1,*(undefined2 *)(iVar3 + 0x10));
  }
  if (iVar2 < 0) {
    iVar2 = -iVar2;
  }
  return iVar2;
}

// ===== 08004498 PowerHw_RegulateDischarge

/* step discharge PWM toward the target current */

int PowerHw_RegulateDischarge(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = Adc_ChannelCurrent();
  param_3 = param_3 + param_2;
  iVar3 = DAT_08004c78 + param_1 * 0x34;
  uVar2 = (uint)*(ushort *)(iVar3 + 0x10) + ((param_3 * 0x12c0) / ((iVar1 * 1000) / 1000)) / 10;
  if ((int)uVar2 < 0) {
    uVar2 = 0;
  }
  else if (0x12c0 < uVar2) {
    uVar2 = 0x12c0;
  }
  *(short *)(iVar3 + 0x10) = (short)uVar2;
  PowerHw_SetDischargePwm(param_1,*(undefined2 *)(iVar3 + 0x10));
  if (param_3 < 0) {
    param_3 = -param_3;
  }
  return param_3;
}

// ===== 080044f4 PowerHw_ChannelStateMachine

/* soft start, regulate, fault states per channel */

undefined4
PowerHw_ChannelStateMachine(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  int iVar5;
  undefined4 uVar6;
  int *piVar7;
  undefined1 *puVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  
  iVar10 = DAT_08004c78 + param_1 * 0x34;
  piVar7 = (int *)(iVar10 + 4);
  *(int *)(iVar10 + 8) = *(int *)(iVar10 + 8) + param_2;
  puVar8 = (undefined1 *)(iVar10 + 1);
  iVar5 = Settings_ChannelDisabled(param_1);
  if (iVar5 != 0) {
    *puVar8 = 0;
  }
  switch(*puVar8) {
  case 0:
    *puVar8 = 1;
    *(undefined1 *)(iVar10 + 0x32) = 0;
    *(undefined1 *)(iVar10 + 0x33) = 0;
    *(undefined4 *)(iVar10 + 8) = 0;
    *piVar7 = 0;
    *(undefined2 *)(iVar10 + 0x26) = 0;
    *(undefined2 *)(iVar10 + 0x1c) = 0x12c0;
    PowerHw_SetChargePwm(param_1,0x12c0);
    uVar6 = PowerHw_SetDischargePwm(param_1,0,param_4);
    return uVar6;
  case 1:
    if (0x32 < *(int *)(iVar10 + 8)) {
      *puVar8 = 2;
      *piVar7 = 0;
      *(undefined4 *)(iVar10 + 8) = 0;
      *(undefined2 *)(iVar10 + 0x1e) = 0;
      *(undefined2 *)(iVar10 + 0x10) = 3000;
      PowerHw_SetChargePwm(param_1);
      uVar6 = PowerHw_SetDischargePwm(param_1,0,param_4);
      return uVar6;
    }
    *(undefined2 *)(DAT_08004c8c + param_1 * 2) = *(undefined2 *)(DAT_08004c88 + param_1 * 2);
    break;
  case 2:
    Filter_Update(DAT_08004c94 + param_1 * 0x10,*(undefined2 *)(DAT_08004c90 + param_1 * 2));
    uVar3 = Adc_ChannelVoltage(param_1);
    *(undefined2 *)(iVar10 + 0x28) = uVar3;
    uVar3 = Adc_ChannelDischargeCurrent(param_1);
    *(undefined2 *)(iVar10 + 0x2a) = uVar3;
    if (*(ushort *)(iVar10 + 0x28) < 0x1195) {
      if ((0x112f < *(ushort *)(iVar10 + 0x28)) || (*(short *)(iVar10 + 0x2a) < 0x33)) {
        uVar2 = *(short *)(iVar10 + 0x10) - 10;
        *(ushort *)(iVar10 + 0x10) = uVar2;
        if (uVar2 < 0x9c4) {
          *(undefined2 *)(iVar10 + 0x10) = 0x9c4;
        }
        uVar6 = PowerHw_SetChargePwm(param_1,*(undefined2 *)(iVar10 + 0x10),param_4);
        return uVar6;
      }
      iVar5 = *piVar7;
      *piVar7 = iVar5 + param_2;
      if (0x32 < iVar5 + param_2) {
        *(undefined1 *)(iVar10 + 0x32) = 1;
        *puVar8 = 3;
        *(undefined2 *)(iVar10 + 0x24) = *(undefined2 *)(iVar10 + 0x28);
      }
    }
    else {
      sVar4 = *(short *)(iVar10 + 0x10) + -10;
      *(short *)(iVar10 + 0x10) = sVar4;
      *(short *)(iVar10 + 0x1c) = sVar4;
      *puVar8 = 3;
    }
    break;
  case 3:
    if (*(int *)(iVar10 + 8) < 0x65) {
      PowerHw_SetChargePwm(param_1,0x12c0);
    }
    else {
      PowerHw_SetChargePwm(param_1,*(undefined2 *)(iVar10 + 0x10));
      Filter_Update(DAT_08004c94 + param_1 * 0x10,*(undefined2 *)(DAT_08004c90 + param_1 * 2));
      uVar3 = Adc_ChannelVoltage(param_1);
      *(undefined2 *)(iVar10 + 0x28) = uVar3;
      if ((*(ushort *)(iVar10 + 0x28) < 0x1195) || (*(char *)(iVar10 + 0x32) == '\0')) {
        if ((*(ushort *)(iVar10 + 0x28) < 0x1130) && (*(char *)(iVar10 + 0x32) == '\0')) {
          *puVar8 = 1;
        }
      }
      else {
        iVar5 = *piVar7;
        *piVar7 = iVar5 - param_2;
        if (iVar5 - param_2 < 1) {
          *(char *)(iVar10 + 0x32) = '\0';
        }
      }
    }
    uVar6 = PowerHw_SetDischargePwm(param_1,0,param_4);
    return uVar6;
  case 4:
    if (*(short *)(iVar10 + 0x30) == 0) {
      *(undefined2 *)(iVar10 + 0x2e) = 0;
      *(undefined2 *)(iVar10 + 0x20) = 0;
      *(undefined4 *)(iVar10 + 0xc) = 0;
      *(undefined2 *)(iVar10 + 0x12) = 800;
      *(undefined2 *)(iVar10 + 0x14) = 3000;
      *(undefined2 *)(iVar10 + 0x16) = 0;
      *(undefined2 *)(iVar10 + 0x18) = 0;
    }
    else {
      Filter_Update(DAT_08004c94 + param_1 * 0x10,*(undefined2 *)(DAT_08004c90 + param_1 * 2));
      uVar3 = Adc_ChannelVoltage(param_1);
      *(undefined2 *)(iVar10 + 0x22) = uVar3;
      uVar6 = Adc_ChannelDischargeCurrent(param_1);
      *(undefined4 *)(iVar10 + 0xc) = uVar6;
    }
    PowerHw_SetChargePwm(param_1,0x12c0);
    PowerHw_SetDischargePwm(param_1,0);
    *piVar7 = 0;
    *(undefined4 *)(iVar10 + 8) = 0;
    *puVar8 = 5;
    cVar1 = *(char *)(DAT_08004c80 + param_1 * 4);
    if (((cVar1 != '\x01') && (cVar1 == '\x02')) && (0x1c2 < *(ushort *)(iVar10 + 0x10))) {
      *(undefined2 *)(iVar10 + 0x10) = 0x1c2;
    }
    break;
  case 5:
    if (*(int *)(iVar10 + 8) == 0x32) {
      Filter_Reset(DAT_08004ca0 + param_1 * 0x10);
    }
    if (0x31 < *(int *)(iVar10 + 8)) {
      Filter_Update(DAT_08004c98 + param_1 * 0x10,*(undefined2 *)(DAT_08004c90 + param_1 * 2));
      uVar3 = Adc_ChannelCurrent(param_1);
      *(undefined2 *)(iVar10 + 0x28) = uVar3;
    }
    if (*(int *)(iVar10 + 8) < 100) {
      return param_4;
    }
    uVar3 = Filter_Get(DAT_08004ca0 + param_1 * 0x10);
    *(undefined2 *)(DAT_08004c8c + param_1 * 2) = uVar3;
    if (*(ushort *)(iVar10 + 0x30) < 5) {
      *(ushort *)(iVar10 + 0x30) = *(ushort *)(iVar10 + 0x30) + 1;
      Filter_Reset(DAT_08004c98 + param_1 * 0x10);
      uVar3 = Adc_ChannelCurrent(param_1);
      *(undefined2 *)(iVar10 + 0x28) = uVar3;
    }
    iVar5 = DAT_08004c80;
    if (*(char *)(DAT_08004c80 + param_1 * 4) == '\x01') {
      if (0 < *(int *)(iVar10 + 0xc)) {
        if ((uint)*(ushort *)(iVar10 + 0x28) < (uint)*(ushort *)(iVar10 + 0x22)) {
          *(short *)(iVar10 + 0x2e) =
               (short)((((uint)*(ushort *)(iVar10 + 0x22) - (uint)*(ushort *)(iVar10 + 0x28)) * 1000
                       ) / *(uint *)(iVar10 + 0xc));
          goto LAB_080048e6;
        }
      }
      Filter_Reset(DAT_08004c98 + param_1 * 0x10);
      uVar3 = Adc_ChannelCurrent(param_1);
      *(undefined2 *)(iVar10 + 0x28) = uVar3;
    }
    else {
      *(undefined2 *)(iVar10 + 0x2e) = 0;
    }
LAB_080048e6:
    *(undefined2 *)(iVar10 + 0x24) = *(undefined2 *)(iVar10 + 0x28);
    *(undefined1 *)(iVar10 + 0x33) = 1;
    *(undefined4 *)(iVar10 + 8) = 0;
    cVar1 = *(char *)(iVar5 + param_1 * 4);
    if (cVar1 == '\x01') {
      PowerHw_SetChargePwm(param_1,*(undefined2 *)(iVar10 + 0x10));
      *puVar8 = 7;
    }
    else if (cVar1 == '\x02') {
      PowerHw_SetDischargePwm(param_1,*(undefined2 *)(iVar10 + 0x10));
      *puVar8 = 7;
    }
    else {
      *puVar8 = 0;
    }
    break;
  case 6:
    uVar9 = (3000 - *(ushort *)(iVar10 + 0x10)) / 10;
    sVar4 = *(short *)(iVar10 + 0x1a) - (short)uVar9;
    *(short *)(iVar10 + 0x1a) = sVar4;
    PowerHw_SetChargePwm(param_1,sVar4);
    if ((uint)*(ushort *)(iVar10 + 0x1a) <= (uVar9 & 0xffff) + (uint)*(ushort *)(iVar10 + 0x10)) {
      *puVar8 = 7;
    }
    break;
  case 7:
    if (*(int *)(iVar10 + 8) < 100) {
      uVar6 = Filter_Reset(DAT_08004ca0 + param_1 * 0x10,param_4);
      return uVar6;
    }
    Filter_Update(DAT_08004c94 + param_1 * 0x10,*(undefined2 *)(DAT_08004c90 + param_1 * 2));
    uVar3 = Adc_ChannelVoltage(param_1);
    *(undefined2 *)(iVar10 + 0x22) = uVar3;
    uVar3 = Adc_ChannelDischargeCurrent(param_1);
    *(undefined2 *)(iVar10 + 0x2a) = uVar3;
    if (500 < *(int *)(iVar10 + 8)) {
      *(int *)(iVar10 + 0xc) = (int)*(short *)(iVar10 + 0x2a);
    }
    cVar1 = *(char *)(DAT_08004c80 + param_1 * 4);
    if (cVar1 == '\x01') {
      PowerHw_RegulateCharge
                (param_1,(int)*(short *)(DAT_08004c80 + param_1 * 4 + 2),
                 (int)*(short *)(iVar10 + 0x2a));
      if ((*(short *)(iVar10 + 0x2a) < 0x1e) && (0x1130 < *(ushort *)(iVar10 + 0x22))) {
LAB_080049fa:
        iVar5 = *piVar7;
        *piVar7 = iVar5 + param_2;
        if (iVar5 + param_2 < 0x65) {
          return param_4;
        }
        *(undefined1 *)(iVar10 + 0x32) = 0;
        return param_4;
      }
    }
    else {
      if (cVar1 != '\x02') {
        return param_4;
      }
      PowerHw_RegulateDischarge
                (param_1,(int)*(short *)(DAT_08004c80 + param_1 * 4 + 2),
                 (int)*(short *)(iVar10 + 0x2a));
      if ((-0x1e < *(short *)(iVar10 + 0x2a)) && (*(ushort *)(iVar10 + 0x22) < 600))
      goto LAB_080049fa;
    }
    *piVar7 = 0;
    *(undefined1 *)(iVar10 + 0x32) = 1;
    break;
  case 8:
    PowerHw_SetChargePwm(param_1,0x12c0);
    PowerHw_SetDischargePwm(param_1,0);
    *puVar8 = 9;
    *piVar7 = 0;
    *(undefined4 *)(iVar10 + 8) = 0;
    *(ushort *)(iVar10 + 0x20) = *(ushort *)(iVar10 + 0x24);
    if (399 < *(ushort *)(iVar10 + 0x24)) {
      return param_4;
    }
    goto LAB_08004a70;
  case 9:
    PowerHw_SetDischargePwm(param_1,0);
    if (*(int *)(DAT_08004c80 + 0x20) != 0x50) {
      return param_4;
    }
    Filter_Update(DAT_08004c98 + param_1 * 0x10,*(undefined2 *)(DAT_08004c90 + param_1 * 2));
    uVar3 = Adc_ChannelCurrent(param_1);
    *(undefined2 *)(iVar10 + 0x28) = uVar3;
    *(undefined2 *)(iVar10 + 0x24) = *(undefined2 *)(iVar10 + 0x28);
    if (((int)(*(ushort *)(iVar10 + 0x20) - 300) <= (int)(uint)*(ushort *)(iVar10 + 0x28)) &&
       (99 < *(ushort *)(iVar10 + 0x28))) {
      uVar6 = PowerHw_SetDischargePwm(param_1,10,param_4);
      return uVar6;
    }
LAB_08004a70:
    *puVar8 = 1;
    *(undefined1 *)(iVar10 + 0x32) = 0;
    break;
  case 0xb:
    PowerHw_SetChargePwm(param_1,0x12c0);
    iVar5 = DAT_08004c98 + param_1 * 0x10;
    Filter_Update(iVar5,*(undefined2 *)(DAT_08004c90 + param_1 * 2));
    uVar6 = Filter_Reset(iVar5,param_4);
    return uVar6;
  case 0xc:
    iVar11 = DAT_08004c98 + param_1 * 0x10;
    Filter_Update(iVar11,*(undefined2 *)(DAT_08004c90 + param_1 * 2));
    uVar3 = Adc_ChannelCurrent(param_1);
    *(undefined2 *)(iVar10 + 0x28) = uVar3;
    uVar3 = Adc_ChannelDischargeCurrent(param_1);
    *(undefined2 *)(iVar10 + 0x2a) = uVar3;
    iVar5 = *piVar7;
    if (iVar5 == 0) {
      *(undefined2 *)(DAT_08004c8c + param_1 * 2) = *(undefined2 *)(DAT_08004c88 + param_1 * 2);
      *piVar7 = param_2;
      *(undefined2 *)(iVar10 + 0x26) = *(undefined2 *)(iVar10 + 0x28);
      uVar6 = PowerHw_SetDischargePwm
                        (param_1,DAT_08004c9c /
                                 (int)(((uint)*(ushort *)(iVar10 + 0x28) * 1000) / 1000) & 0xffff,
                         param_4);
      return uVar6;
    }
    if (iVar5 < 0x1f) {
      *piVar7 = iVar5 + param_2;
    }
    else {
      *piVar7 = 0;
      PowerHw_SetDischargePwm(param_1,0);
      if ((*(short *)(iVar10 + 0x2a) < -10) ||
         (((uint)*(ushort *)(iVar10 + 0x26) < *(ushort *)(iVar10 + 0x28) + 0x32 &&
          (800 < *(ushort *)(iVar10 + 0x28))))) {
        *(undefined1 *)(iVar10 + 0x32) = 1;
        *puVar8 = *(undefined1 *)(iVar10 + 2);
        Filter_Reset(iVar11);
        sVar4 = Adc_ChannelCurrent(param_1);
        *(short *)(iVar10 + 0x24) = sVar4 + -0x32;
      }
      else {
        *(undefined1 *)(iVar10 + 0x32) = 0;
        *puVar8 = *(undefined1 *)(iVar10 + 3);
      }
    }
  }
  return param_4;
}

// ===== 08004a8c PowerHw_AnyChannelRamping

/* true when a channel is in state 4, 6 or 7 */

undefined4 PowerHw_AnyChannelRamping(void)

{
  char cVar1;
  uint uVar2;
  
  uVar2 = 0;
  while( true ) {
    if (7 < uVar2) {
      return 0;
    }
    cVar1 = *(char *)(DAT_08004c78 + uVar2 * 0x34 + 1);
    if (((cVar1 == '\x04') || (cVar1 == '\x06')) || (cVar1 == '\a')) break;
    uVar2 = uVar2 + 1 & 0xff;
  }
  return 1;
}

// ===== 08004ab6 PowerHw_Task10ms

/* input voltage check (>= 4.7 V), run all channel loops */

void PowerHw_Task10ms(int param_1)

{
  ushort uVar1;
  char cVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined1 *puVar8;
  char *pcVar9;
  uint uVar10;
  int iVar11;
  
  iVar4 = Out_PF1_Get();
  if (iVar4 != 0) {
    PowerHw_StopAll();
    ChannelGroup_ResetPower(DAT_08004ca4);
    Out_PF1_Set(1);
  }
  iVar4 = DAT_08004c80;
  uVar1 = *DAT_08004ca8;
  uVar10 = (uint)uVar1;
  if ((uVar10 < 0x125c) || (uVar10 + 1000 < *(uint *)(DAT_08004c80 + 0x24))) {
    uVar10 = *(int *)(DAT_08004c80 + 0x28) + 1;
    *(uint *)(DAT_08004c80 + 0x28) = uVar10;
    if (1 < uVar10) {
      *(undefined4 *)(iVar4 + 0x28) = 0;
      PowerHw_StopAll();
      ChannelGroup_ResetPower(DAT_08004ca4);
      return;
    }
  }
  else {
    *(undefined4 *)(DAT_08004c80 + 0x28) = 0;
    iVar6 = DAT_08004c7c;
    for (iVar11 = 0; iVar11 < 8; iVar11 = iVar11 + 1) {
      iVar5 = memcmp(iVar6 + iVar11 * 4,iVar4 + iVar11 * 4,4);
      cVar2 = *(char *)(iVar6 + iVar11 * 4);
      if (iVar5 == 0) {
        pcVar9 = (char *)(DAT_08004c78 + iVar11 * 0x34);
        if (cVar2 != *pcVar9) {
          if ((cVar2 == '\x01') || (cVar2 == '\x02')) {
            pcVar9[1] = '\v';
            *pcVar9 = cVar2;
            pcVar9[0x30] = '\0';
            pcVar9[0x31] = '\0';
            pcVar9[0x10] = -0x48;
            pcVar9[0x11] = '\v';
          }
          else {
            pcVar9[1] = '\b';
            *pcVar9 = '\0';
          }
        }
      }
      else {
        if (*(char *)(iVar4 + iVar11 * 4) != cVar2) {
          if (cVar2 == '\0') {
            puVar8 = (undefined1 *)(DAT_08004c78 + iVar11 * 0x34);
            puVar8[1] = 8;
            *puVar8 = 0;
          }
          else if ((cVar2 == '\x01') || (cVar2 == '\x02')) {
            pcVar9 = (char *)(DAT_08004c78 + iVar11 * 0x34);
            pcVar9[1] = '\v';
            *pcVar9 = cVar2;
            pcVar9[0x30] = '\0';
            pcVar9[0x31] = '\0';
            pcVar9[0x10] = -0x48;
            pcVar9[0x11] = '\v';
          }
        }
        *(undefined4 *)(iVar4 + iVar11 * 4) = *(undefined4 *)(iVar6 + iVar11 * 4);
      }
    }
    iVar6 = PowerHw_AnyChannelRamping();
    if (iVar6 == 0) {
      *(undefined4 *)(iVar4 + 0x20) = 0x50;
      for (iVar6 = 0; iVar6 < 8; iVar6 = iVar6 + 1) {
        iVar11 = DAT_08004c78 + iVar6 * 0x34;
        if (*(char *)(iVar11 + 1) == '\v') {
          *(undefined1 *)(iVar11 + 1) = 4;
          *(undefined4 *)(iVar4 + 0x20) = 0;
        }
      }
    }
    else {
      uVar7 = param_1 + *(int *)(iVar4 + 0x20);
      *(uint *)(iVar4 + 0x20) = uVar7;
      if (0x5db < uVar7) {
        *(undefined4 *)(iVar4 + 0x20) = 0;
        for (iVar6 = 0; iVar6 < 8; iVar6 = iVar6 + 1) {
          iVar11 = DAT_08004c78 + iVar6 * 0x34;
          *(undefined4 *)(iVar11 + 8) = 0;
          cVar2 = *(char *)(iVar11 + 1);
          if (((cVar2 == '\x06') || (cVar2 == '\a')) || (cVar2 == '\v')) {
            *(undefined1 *)(iVar11 + 1) = 4;
          }
        }
      }
    }
    if (*(int *)(iVar4 + 0x20) == 0x50) {
      *(uint *)(iVar4 + 0x24) = uVar10;
    }
    bVar3 = true;
    for (uVar10 = 0; uVar10 = uVar10 & 0xff, uVar10 < 8; uVar10 = uVar10 + 1) {
      if (*(char *)(DAT_08004c78 + uVar10 * 0x34) == '\x01') {
        bVar3 = false;
        break;
      }
    }
    if ((bVar3) || (5999 < *(uint *)(iVar4 + 0x24))) {
      *DAT_08004cac = 0;
    }
    else {
      *DAT_08004cac = uVar1 - 400;
    }
    for (iVar4 = 0; iVar4 < 8; iVar4 = iVar4 + 1) {
      PowerHw_ChannelStateMachine(iVar4,param_1);
    }
  }
  return;
}

// ===== 08004ce6 PwmPin_PA8_Release

/* pin back to alternate function after forced-off */

undefined4 PwmPin_PA8_Release(void)

{
  undefined4 unaff_r7;
  
  gpio_mode_set(&DAT_48000000,2,0,0x100);
  gpio_output_options_set(&DAT_48000000,0,3,0x100);
  *DAT_08005598 = 0;
  return unaff_r7;
}

// ===== 08004d42 PwmPin_PB6_Release

void PwmPin_PB6_Release(void)

{
  undefined4 uVar1;
  
  uVar1 = DAT_0800559c;
  gpio_mode_set(DAT_0800559c,2,0,0x40);
  gpio_output_options_set(uVar1,0,3,0x40);
  *(undefined1 *)(DAT_08005598 + 1) = 0;
  return;
}

// ===== 08004da0 PwmPin_PB13_Release

void PwmPin_PB13_Release(void)

{
  undefined4 uVar1;
  
  uVar1 = DAT_0800559c;
  gpio_mode_set(DAT_0800559c,2,0,0x2000);
  gpio_output_options_set(uVar1,0,3,0x2000);
  *(undefined1 *)(DAT_08005598 + 2) = 0;
  return;
}

// ===== 08004e02 PwmPin_PB8_Release

void PwmPin_PB8_Release(void)

{
  undefined4 uVar1;
  
  uVar1 = DAT_0800559c;
  gpio_mode_set(DAT_0800559c,2,0,0x100);
  gpio_output_options_set(uVar1,0,3,0x100);
  *(undefined1 *)(DAT_08005598 + 3) = 0;
  return;
}

// ===== 08004e2e PowerHw_SetChargePwm

/* charge PWM per channel (TIMER0/15/16 compares, forced-off pins) */

uint PowerHw_SetChargePwm(uint param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint unaff_r7;
  
  uVar1 = DAT_0800559c;
  if (0x12c0 < param_2) {
    param_2 = 0x12c0;
  }
  if (param_1 == 0) {
    param_1 = (uint)*DAT_08005598;
    if (param_2 != 0x12c0) {
      if (param_1 != 0) {
        PwmPin_PA8_Release();
      }
      uVar2 = Pwm_SetPulse(DAT_080055a8,0,param_2);
      return uVar2;
    }
    if (param_1 == 0) {
      gpio_mode_set(&DAT_48000000,1,0,0x100);
      gpio_output_options_set(&DAT_48000000,0,3,0x100);
      *DAT_08005594 = 0x100;
      *DAT_08005598 = 1;
      return unaff_r7;
    }
  }
  else {
    if (param_1 == 1) {
      uVar2 = Pwm_SetPulse(DAT_080055a8,1,0x12c0 - param_2 & 0xffff);
      return uVar2;
    }
    if (param_1 == 2) {
      param_1 = (uint)DAT_08005598[1];
      if (param_2 != 0x12c0) {
        if (param_1 != 0) {
          PwmPin_PB6_Release();
        }
        uVar2 = Pwm_SetPulse(DAT_080055ac,0,0x12c0 - param_2 & 0xffff);
        return uVar2;
      }
      if (param_1 == 0) {
        gpio_mode_set(DAT_0800559c,1,0,0x40);
        gpio_output_options_set(uVar1,0,3,0x40);
        *DAT_080055a0 = 0x40;
        DAT_08005598[1] = 1;
        return 1;
      }
    }
    else {
      if (param_1 == 3) {
        uVar2 = Pwm_SetPulse(DAT_080055a8,3,param_2);
        return uVar2;
      }
      if (param_1 == 4) {
        uVar2 = Pwm_SetPulse(0x40000000,0,param_2);
        return uVar2;
      }
      if (param_1 == 5) {
        uVar2 = Pwm_SetPulse(0x40000000,1,param_2);
        return uVar2;
      }
      if (param_1 == 6) {
        uVar2 = Pwm_SetPulse(0x40000000,2,param_2);
        return uVar2;
      }
      if (param_1 == 7) {
        uVar2 = Pwm_SetPulse(0x40000000,3,param_2);
        return uVar2;
      }
    }
  }
  return param_1;
}

// ===== 08004f22 PowerHw_SetDischargePwm

/* discharge PWM per channel */

void PowerHw_SetDischargePwm(int param_1,uint param_2)

{
  undefined4 uVar1;
  
  uVar1 = DAT_0800559c;
  if (0x12c0 < param_2) {
    param_2 = 0x12c0;
  }
  if (param_1 == 0) {
    if (param_2 != 0) {
      if (*DAT_08005598 != '\0') {
        PwmPin_PB13_Release();
      }
      Pwm_SetPulse(DAT_080055a8,0,0x12c0 - param_2 & 0xffff);
      return;
    }
    if (DAT_08005598[2] == '\0') {
      gpio_mode_set(DAT_0800559c,1,0,0x2000);
      gpio_output_options_set(uVar1,0,3,0x2000);
      *DAT_080055a4 = 0x2000;
      DAT_08005598[2] = '\x01';
      return;
    }
  }
  else {
    if (param_1 == 1) {
      Pwm_SetPulse(DAT_080055b0,0,0x12c0 - param_2 & 0xffff);
      return;
    }
    if (param_1 == 2) {
      if (param_2 != 0) {
        if (DAT_08005598[1] != '\0') {
          PwmPin_PB8_Release();
        }
        Pwm_SetPulse(DAT_080055ac,0,param_2);
        return;
      }
      if (DAT_08005598[3] == '\0') {
        gpio_mode_set(DAT_0800559c,1,0,0x100);
        gpio_output_options_set(uVar1,0,3,0x100);
        *DAT_080055a4 = 0x100;
        DAT_08005598[3] = '\x01';
        return;
      }
    }
    else {
      if (param_1 == 3) {
        Pwm_SetPulse(DAT_080055a8,2,0x12c0 - param_2 & 0xffff);
        return;
      }
      if (param_1 == 4) {
        Pwm_SetPulse(DAT_080055b4,0,param_2);
        return;
      }
      if (param_1 == 5) {
        Pwm_SetPulse(DAT_080055b4,1,param_2);
        return;
      }
      if (param_1 == 6) {
        Pwm_SetPulse(DAT_080055b4,2,param_2);
        return;
      }
      if (param_1 == 7) {
        Pwm_SetPulse(DAT_080055b4,3,param_2);
        return;
      }
    }
  }
  return;
}

// ===== 0800501a PowerHw_PwmInit

/* GPIO alternate functions and TIMER0/1/2/15/16 PWM setup */

void PowerHw_PwmInit(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined2 local_38;
  undefined2 local_36;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined2 local_28;
  int local_24;
  undefined2 local_20;
  undefined1 local_1e;
  
  rcu_periph_clock_enable(0x511);
  rcu_periph_clock_enable(0x512);
  rcu_periph_clock_enable(0x60b);
  rcu_periph_clock_enable(0x700);
  rcu_periph_clock_enable(0x701);
  rcu_periph_clock_enable(0x611);
  rcu_periph_clock_enable(0x612);
  gpio_mode_set(&DAT_48000000,2,0,1);
  gpio_output_options_set(&DAT_48000000,0,3,1);
  gpio_mode_set(&DAT_48000000,2,0,0x100);
  gpio_output_options_set(&DAT_48000000,0,3,0x100);
  gpio_mode_set(&DAT_48000000,2,0,0x800);
  gpio_output_options_set(&DAT_48000000,0,3,0x800);
  uVar1 = DAT_0800559c;
  gpio_mode_set(DAT_0800559c,2,0,8);
  gpio_output_options_set(uVar1,0,3,8);
  gpio_mode_set(uVar1,2,0,0x40);
  gpio_output_options_set(uVar1,0,3,0x40);
  gpio_mode_set(uVar1,2,0,0x400);
  gpio_output_options_set(uVar1,0,3,0x400);
  gpio_mode_set(uVar1,2,0,0x800);
  gpio_output_options_set(uVar1,0,3,0x800);
  gpio_mode_set(uVar1,2,0,0x4000);
  gpio_output_options_set(uVar1,0,3,0x4000);
  gpio_mode_set(uVar1,2,0,1);
  gpio_output_options_set(uVar1,0,3,1);
  gpio_mode_set(uVar1,2,0);
  gpio_output_options_set(uVar1,0,3,2);
  gpio_mode_set(uVar1,2,0,0x10);
  gpio_output_options_set(uVar1,0,3,0x10);
  gpio_mode_set(uVar1,2,0,0x20);
  gpio_output_options_set(uVar1,0,3,0x20);
  gpio_mode_set(uVar1,2,0,0x80);
  gpio_output_options_set(uVar1,0,3,0x80);
  gpio_mode_set(uVar1,2,0,0x100);
  gpio_output_options_set(uVar1,0,3,0x100);
  gpio_mode_set(uVar1,2,0,0x2000);
  gpio_output_options_set(uVar1,0,3,0x2000);
  gpio_mode_set(uVar1,2,0,0x8000);
  gpio_output_options_set(uVar1,0,3,0x8000);
  gpio_af_set(&DAT_48000000,2,1);
  gpio_af_set(&DAT_48000000,2,0x100);
  gpio_af_set(&DAT_48000000,2,0x800);
  gpio_af_set(uVar1,2,8);
  gpio_af_set(uVar1,2,0x40);
  gpio_af_set(uVar1,2,0x400);
  gpio_af_set(uVar1,2,0x800);
  gpio_af_set(uVar1,2,0x4000);
  gpio_af_set(uVar1,1);
  gpio_af_set(uVar1,1,2);
  gpio_af_set(uVar1,1,0x10);
  gpio_af_set(uVar1,1,0x20);
  gpio_af_set(uVar1,2,0x80);
  gpio_af_set(uVar1,2,0x100);
  gpio_af_set(uVar1,2,0x2000);
  gpio_af_set(uVar1,2,0x8000);
  uVar1 = DAT_080055a8;
  timer_deinit(DAT_080055a8);
  timer_deinit(0x40000000);
  uVar4 = DAT_080055b4;
  timer_deinit(DAT_080055b4);
  uVar2 = DAT_080055ac;
  timer_deinit(DAT_080055ac);
  uVar3 = DAT_080055b0;
  timer_deinit(DAT_080055b0);
  local_2c = 0;
  local_28 = 0;
  local_24 = *DAT_080055b8 / 10000 - 1;
  local_20 = 0;
  local_1e = 0;
  timer_init(uVar1,&local_2c);
  timer_init(0x40000000,&local_2c);
  timer_init(uVar4,&local_2c);
  timer_init(uVar2,&local_2c);
  timer_init(uVar3,&local_2c);
  local_34 = (uint)local_34._2_2_ << 0x10;
  local_38 = 1;
  timer_channel_output_config(uVar1,3,&local_38);
  timer_channel_output_config(0x40000000,0,&local_38);
  timer_channel_output_config(0x40000000,1,&local_38);
  timer_channel_output_config(0x40000000,2,&local_38);
  timer_channel_output_config(0x40000000,3,&local_38);
  timer_channel_output_config(uVar4,0,&local_38);
  timer_channel_output_config(uVar4,1,&local_38);
  timer_channel_output_config(uVar4,2,&local_38);
  timer_channel_output_config(uVar4,3,&local_38);
  local_34 = 0;
  local_38 = 1;
  local_36 = 4;
  local_30 = 0;
  timer_channel_output_config(uVar1,0,&local_38);
  timer_channel_output_config(uVar1,1,&local_38);
  timer_channel_output_config(uVar1,2,&local_38);
  timer_channel_output_config(uVar2,0,&local_38);
  timer_channel_output_config(uVar3,0,&local_38);
  timer_channel_output_mode_config(uVar1,0,0x60);
  timer_channel_output_shadow_config(uVar1,0);
  timer_channel_output_mode_config(uVar1,1,0x60);
  timer_channel_output_shadow_config(uVar1,1,0);
  timer_channel_output_mode_config(uVar2,0,0x60);
  timer_channel_output_shadow_config(uVar2,0);
  timer_channel_output_mode_config(uVar1,3,0x60);
  timer_channel_output_shadow_config(uVar1,3,0);
  timer_channel_output_mode_config(0x40000000,0,0x60);
  timer_channel_output_shadow_config(0x40000000,0);
  timer_channel_output_mode_config(0x40000000,1,0x60);
  timer_channel_output_shadow_config(0x40000000,1,0);
  timer_channel_output_mode_config(0x40000000,2,0x60);
  timer_channel_output_shadow_config(0x40000000,2,0);
  timer_channel_output_mode_config(0x40000000,3,0x60);
  timer_channel_output_shadow_config(0x40000000,3,0);
  timer_channel_output_mode_config(uVar3,0,0x60);
  timer_channel_output_shadow_config(uVar3,0);
  timer_channel_output_mode_config(uVar1,2,0x60);
  timer_channel_output_shadow_config(uVar1,2,0);
  timer_channel_output_mode_config(uVar4,0,0x60);
  timer_channel_output_shadow_config(uVar4,0);
  timer_channel_output_mode_config(uVar4,1,0x60);
  timer_channel_output_shadow_config(uVar4,1,0);
  timer_channel_output_mode_config(uVar4,2,0x60);
  timer_channel_output_shadow_config(uVar4,2,0);
  timer_channel_output_mode_config(uVar4,3,0x60);
  timer_channel_output_shadow_config(uVar4,3,0);
  for (uVar5 = 0; uVar5 < 8; uVar5 = uVar5 + 1) {
    PowerHw_SetChargePwm(uVar5 & 0xff,0x12c0);
    PowerHw_SetDischargePwm(uVar5 & 0xff,0);
  }
  timer_primary_output_config(uVar1,1);
  timer_primary_output_config(uVar2,1);
  timer_primary_output_config(uVar3,1);
  timer_auto_reload_shadow_enable(uVar1);
  timer_auto_reload_shadow_enable(0x40000000);
  timer_auto_reload_shadow_enable(uVar4);
  timer_auto_reload_shadow_enable(uVar2);
  timer_auto_reload_shadow_enable(uVar3);
  timer_enable(uVar1);
  timer_enable(0x40000000);
  timer_enable(uVar4);
  timer_enable(uVar2);
  timer_enable(uVar3);
  return;
}

