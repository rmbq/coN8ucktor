/*
 * power/power_hw.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00005614 PowerHw_Init

void PowerHw_Init(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  
  iVar2 = DAT_000057d8;
  iVar1 = DAT_000057d4;
  iVar3 = 0;
  do {
    puVar4 = (undefined1 *)(DAT_000057dc + iVar3 * 0x34);
    puVar4[1] = 0;
    *(undefined2 *)(puVar4 + 0x10) = 0x12c0;
    *(undefined2 *)(puVar4 + 0x1c) = 0x12c0;
    puVar4[0x32] = 0;
    puVar4[0x33] = 0;
    *puVar4 = 0;
    *(undefined1 *)(iVar2 + iVar3 * 4) = 0;
    *(undefined1 *)(iVar1 + iVar3 * 4) = 0;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 8);
  return;
}

// ===== 0000564c PowerHw_StopAll

undefined4 PowerHw_StopAll(void)

{
  undefined1 *puVar1;
  undefined4 in_r3;
  int iVar2;
  
  iVar2 = 0;
  do {
    puVar1 = (undefined1 *)(DAT_000057dc + iVar2 * 0x34);
    puVar1[1] = 3;
    *puVar1 = 0;
    PowerHw_SetChargePwm(iVar2,0x12c0);
    PowerHw_SetDischargePwm(iVar2,0);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 8);
  return in_r3;
}

// ===== 00005690 PowerHw_StopChannel

/* exact 1.00 from 0x08004328 */

void PowerHw_StopChannel(int param_1)

{
  PowerHw_SetChargePwm(param_1,0x12c0);
  PowerHw_SetDischargePwm(param_1,0);
  *(undefined1 *)(DAT_000057dc + param_1 * 0x34 + 1) = 0;
  return;
}

// ===== 00005724 PowerHw_RegulateCharge

undefined8 PowerHw_RegulateCharge(uint param_1,int param_2,int param_3)

{
  undefined2 uVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = (param_3 - param_2) / 2;
  if (iVar5 < 0x12d) {
    if (iVar5 < -0x14) {
      iVar5 = -0x14;
    }
  }
  else {
    iVar5 = 300;
  }
  if (10 < iVar5 + 5U) {
    iVar6 = DAT_000057dc + (param_1 & 0xff) * 0x34;
    uVar3 = (uint)*(ushort *)(iVar6 + 0x10) + iVar5;
    if ((int)uVar3 < (int)(uint)*(ushort *)(iVar6 + 0x12)) {
      uVar3 = (uint)*(ushort *)(iVar6 + 0x12);
    }
    *(short *)(iVar6 + 0x10) = (short)uVar3;
    if ((int)(uint)*(ushort *)(iVar6 + 0x16) < param_3) {
      *(short *)(iVar6 + 0x16) = (short)param_3;
      *(undefined2 *)(iVar6 + 0x14) = *(undefined2 *)(iVar6 + 0x10);
      *(undefined2 *)(iVar6 + 0x18) = 0;
    }
    else {
      iVar4 = __aeabi_idivmod((uint)*(ushort *)(iVar6 + 0x16) * 5,10);
      if ((((param_3 < iVar4) && (*(ushort *)(iVar6 + 0x10) <= *(ushort *)(iVar6 + 0x14))) &&
          (400 < *(ushort *)(iVar6 + 0x16))) &&
         (uVar2 = *(short *)(iVar6 + 0x18) + 1, *(ushort *)(iVar6 + 0x18) = uVar2, 1 < uVar2)) {
        uVar2 = *(short *)(iVar6 + 0x14) + 10;
        *(ushort *)(iVar6 + 0x12) = uVar2;
        if (DAT_000057e4 <= (int)(uint)uVar2) {
          *(short *)(iVar6 + 0x12) = (short)DAT_000057e4 + -1;
        }
        *(undefined2 *)(iVar6 + 0x16) = 0;
        *(undefined2 *)(iVar6 + 0x18) = 0;
        uVar1 = (undefined2)DAT_000057e8;
        *(undefined2 *)(iVar6 + 0x14) = uVar1;
        *(undefined2 *)(iVar6 + 0x10) = uVar1;
      }
    }
    PowerHw_SetChargePwm(param_1 & 0xff,*(undefined2 *)(iVar6 + 0x10));
  }
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  return CONCAT44(param_1,iVar5);
}

// ===== 000057ec PowerHw_ChannelStateMachine

/* fuzzy 0.76 from 0x080044f4 */

void PowerHw_ChannelStateMachine(int param_1,int param_2)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  int iVar6;
  int iVar7;
  undefined2 *puVar8;
  undefined4 uVar9;
  uint uVar10;
  undefined2 *puVar11;
  undefined2 *puVar12;
  char *pcVar13;
  int iVar14;
  int iVar15;
  int *piVar16;
  int iVar17;
  
  iVar17 = DAT_00005a3c + param_1 * 0x34;
  piVar16 = (int *)(iVar17 + 4);
  *(int *)(iVar17 + 8) = *(int *)(iVar17 + 8) + param_2;
  iVar6 = PowerHw_ChannelStateMachine_frag_000066aa(param_1);
  if (iVar6 != 0) {
    *(undefined1 *)(iVar17 + 1) = 0;
  }
  iVar7 = param_1 * 2;
  puVar11 = (undefined2 *)(DAT_00005a40 + iVar7);
  puVar12 = (undefined2 *)(DAT_00005a44 + iVar7);
  pcVar13 = (char *)(DAT_00005a48 + param_1 * 4);
  iVar14 = param_1 * 0x10;
  iVar15 = DAT_00005a4c + iVar14;
  iVar6 = DAT_00005a50 + iVar14;
  iVar14 = DAT_00005a54 + iVar14;
  puVar8 = (undefined2 *)(DAT_00005a58 + iVar7);
  uVar3 = (undefined2)DAT_00005a5c;
  switch(*(undefined1 *)(iVar17 + 1)) {
  case 0:
    *(undefined1 *)(iVar17 + 1) = 1;
    *(undefined1 *)(iVar17 + 0x32) = 0;
    *(undefined1 *)(iVar17 + 0x33) = 0;
    *(undefined4 *)(iVar17 + 8) = 0;
    *piVar16 = 0;
    *(undefined2 *)(iVar17 + 0x26) = 0;
    *(undefined2 *)(iVar17 + 0x1c) = 0x12c0;
    PowerHw_SetChargePwm(param_1,0x12c0);
    goto LAB_00005988;
  case 1:
    if (*(int *)(iVar17 + 8) < 0x33) {
      *puVar12 = *puVar11;
      return;
    }
    *(undefined1 *)(iVar17 + 1) = 2;
    *piVar16 = 0;
    *(undefined4 *)(iVar17 + 8) = 0;
    *(undefined2 *)(iVar17 + 0x1e) = 0;
    *(undefined2 *)(iVar17 + 0x10) = uVar3;
    PowerHw_SetChargePwm(param_1);
    goto LAB_00005988;
  case 2:
    Filter_Update(iVar15,*puVar8);
    uVar3 = Adc_ChannelVoltage(param_1);
    *(undefined2 *)(iVar17 + 0x28) = uVar3;
    uVar3 = Adc_ChannelDischargeCurrent(param_1);
    *(undefined2 *)(iVar17 + 0x2a) = uVar3;
    uVar2 = 3;
    if ((int)(uint)*(ushort *)(iVar17 + 0x28) < DAT_00005a64) {
      if ((DAT_00005a64 + -0x65 <= (int)(uint)*(ushort *)(iVar17 + 0x28)) ||
         (*(short *)(iVar17 + 0x2a) < 0x33)) {
        uVar5 = *(short *)(iVar17 + 0x10) + (short)DAT_00005a60;
        *(ushort *)(iVar17 + 0x10) = uVar5;
        if ((int)(uint)uVar5 < DAT_00005a68) {
          *(short *)(iVar17 + 0x10) = (short)DAT_00005a68;
        }
        PowerHw_SetChargePwm(param_1,*(undefined2 *)(iVar17 + 0x10));
        return;
      }
      iVar6 = *piVar16;
      *piVar16 = iVar6 + param_2;
      if (iVar6 + param_2 < 0x33) {
        return;
      }
      *(undefined1 *)(iVar17 + 0x32) = 1;
      *(undefined1 *)(iVar17 + 1) = 3;
      sVar4 = *(short *)(iVar17 + 0x28);
LAB_00005a36:
      *(short *)(iVar17 + 0x24) = sVar4;
      return;
    }
    sVar4 = *(short *)(iVar17 + 0x10) + (short)DAT_00005a60;
    *(short *)(iVar17 + 0x10) = sVar4;
    *(short *)(iVar17 + 0x1c) = sVar4;
    goto LAB_00005bcc;
  case 3:
    if (*(int *)(iVar17 + 8) < 0x65) {
      PowerHw_SetChargePwm(param_1,0x12c0);
    }
    else {
      PowerHw_SetChargePwm(param_1,*(undefined2 *)(iVar17 + 0x10));
      Filter_Update(iVar15,*puVar8);
      uVar3 = Adc_ChannelVoltage(param_1);
      *(undefined2 *)(iVar17 + 0x28) = uVar3;
      if (((int)(uint)*(ushort *)(iVar17 + 0x28) < DAT_00005a64) ||
         (*(char *)(iVar17 + 0x32) == '\0')) {
        if (((int)(uint)*(ushort *)(iVar17 + 0x28) < DAT_00005a64 + -0x65) &&
           (*(char *)(iVar17 + 0x32) == '\0')) {
          *(undefined1 *)(iVar17 + 1) = 1;
        }
      }
      else {
        iVar6 = *piVar16;
        *piVar16 = iVar6 - param_2;
        if (iVar6 - param_2 < 1) {
          *(undefined1 *)(iVar17 + 0x32) = 0;
        }
      }
    }
LAB_00005988:
    uVar3 = 0;
LAB_00005d26:
    PowerHw_SetDischargePwm(param_1,uVar3);
    break;
  case 4:
    if (*(short *)(iVar17 + 0x30) == 0) {
      *(undefined2 *)(iVar17 + 0x2e) = 0;
      *(undefined2 *)(iVar17 + 0x20) = 0;
      *(undefined4 *)(iVar17 + 0xc) = 0;
      *(undefined2 *)(iVar17 + 0x12) = 800;
      *(undefined2 *)(iVar17 + 0x14) = uVar3;
      *(undefined2 *)(iVar17 + 0x16) = 0;
      *(undefined2 *)(iVar17 + 0x18) = 0;
    }
    else {
      Filter_Update(iVar15,*puVar8);
      uVar3 = Adc_ChannelVoltage(param_1);
      *(undefined2 *)(iVar17 + 0x22) = uVar3;
      uVar9 = Adc_ChannelDischargeCurrent(param_1);
      *(undefined4 *)(iVar17 + 0xc) = uVar9;
    }
    PowerHw_SetChargePwm(param_1,0x12c0);
    PowerHw_SetDischargePwm(param_1,0);
    *piVar16 = 0;
    *(undefined4 *)(iVar17 + 8) = 0;
    *(undefined1 *)(iVar17 + 1) = 5;
    if (((*pcVar13 != '\x01') && (*pcVar13 == '\x02')) && (0x1c2 < *(ushort *)(iVar17 + 0x10))) {
      *(undefined2 *)(iVar17 + 0x10) = 0x1c2;
    }
    break;
  case 5:
    if (*(int *)(iVar17 + 8) == 0x32) {
      Charge_frag_000054f6(iVar6);
    }
    if (0x31 < *(int *)(iVar17 + 8)) {
      Filter_Update(iVar14,*puVar8);
      uVar3 = Adc_ChannelCurrent(param_1);
      *(undefined2 *)(iVar17 + 0x28) = uVar3;
    }
    if (*(int *)(iVar17 + 8) < 100) {
      return;
    }
    uVar3 = Adc_frag_000054bc(iVar6);
    *puVar12 = uVar3;
    if (*(ushort *)(iVar17 + 0x30) < 5) {
      *(ushort *)(iVar17 + 0x30) = *(ushort *)(iVar17 + 0x30) + 1;
      Charge_frag_000054f6(iVar14);
      uVar3 = Adc_ChannelCurrent(param_1);
      *(undefined2 *)(iVar17 + 0x28) = uVar3;
    }
    if (*pcVar13 == '\x01') {
      if (0 < *(int *)(iVar17 + 0xc)) {
        if ((uint)*(ushort *)(iVar17 + 0x28) < (uint)*(ushort *)(iVar17 + 0x22)) {
          uVar3 = __aeabi_uidivmod(((uint)*(ushort *)(iVar17 + 0x22) -
                                   (uint)*(ushort *)(iVar17 + 0x28)) * 1000,
                                   *(undefined4 *)(iVar17 + 0xc));
          *(undefined2 *)(iVar17 + 0x2e) = uVar3;
          goto LAB_00005b72;
        }
      }
      Charge_frag_000054f6(iVar14);
      uVar3 = Adc_ChannelCurrent(param_1);
      *(undefined2 *)(iVar17 + 0x28) = uVar3;
    }
    else {
      *(undefined2 *)(iVar17 + 0x2e) = 0;
    }
LAB_00005b72:
    *(undefined2 *)(iVar17 + 0x24) = *(undefined2 *)(iVar17 + 0x28);
    *(undefined1 *)(iVar17 + 0x33) = 1;
    *(undefined4 *)(iVar17 + 8) = 0;
    if (*pcVar13 == '\x01') {
      PowerHw_SetChargePwm(param_1,*(undefined2 *)(iVar17 + 0x10));
    }
    else {
      if (*pcVar13 != '\x02') {
        *(undefined1 *)(iVar17 + 1) = 0;
        return;
      }
      PowerHw_SetDischargePwm(param_1,*(undefined2 *)(iVar17 + 0x10));
    }
    goto LAB_00005bca;
  case 6:
    uVar5 = __aeabi_uidivmod(DAT_00005a5c - (uint)*(ushort *)(iVar17 + 0x10),10);
    sVar4 = *(short *)(iVar17 + 0x1a) - uVar5;
    *(short *)(iVar17 + 0x1a) = sVar4;
    PowerHw_SetChargePwm(param_1,sVar4);
    if ((uint)*(ushort *)(iVar17 + 0x10) + (uint)uVar5 < (uint)*(ushort *)(iVar17 + 0x1a)) {
      return;
    }
LAB_00005bca:
    uVar2 = 7;
    goto LAB_00005bcc;
  case 7:
    if (*(int *)(iVar17 + 8) < 100) goto LAB_00005bd8;
    Filter_Update(iVar15,*puVar8);
    uVar3 = Adc_ChannelVoltage(param_1);
    *(undefined2 *)(iVar17 + 0x22) = uVar3;
    uVar3 = Adc_ChannelDischargeCurrent(param_1);
    *(undefined2 *)(iVar17 + 0x2a) = uVar3;
    if (500 < *(int *)(iVar17 + 8)) {
      *(int *)(iVar17 + 0xc) = (int)*(short *)(iVar17 + 0x2a);
    }
    if (*pcVar13 == '\x01') {
      PowerHw_RegulateCharge(param_1,(int)*(short *)(pcVar13 + 2),(int)*(short *)(iVar17 + 0x2a));
      if ((0x1d < *(short *)(iVar17 + 0x2a)) ||
         ((int)(uint)*(ushort *)(iVar17 + 0x22) < DAT_00005d34)) goto LAB_00005c32;
    }
    else {
      if (*pcVar13 != '\x02') {
        return;
      }
      sVar4 = *(short *)(iVar17 + 0x2a);
      sVar1 = *(short *)(pcVar13 + 2);
      iVar6 = Adc_ChannelCurrent(param_1);
      uVar9 = __aeabi_idivmod(iVar6 * 1000);
      uVar9 = __aeabi_idivmod(((int)sVar4 + (int)sVar1) * 0x12c0,uVar9);
      iVar6 = __aeabi_idivmod(uVar9,10);
      uVar10 = iVar6 + (uint)*(ushort *)(iVar17 + 0x10);
      if ((int)uVar10 < 0) {
        uVar10 = 0;
      }
      else if (DAT_00005f08 <= uVar10) {
        uVar10 = DAT_00005f08 - 1;
      }
      *(short *)(iVar17 + 0x10) = (short)uVar10;
      PowerHw_SetDischargePwm(param_1,*(undefined2 *)(iVar17 + 0x10));
      if ((*(short *)(iVar17 + 0x2a) < -0x1d) || (599 < *(ushort *)(iVar17 + 0x22))) {
LAB_00005c32:
        *piVar16 = 0;
        *(undefined1 *)(iVar17 + 0x32) = 1;
        return;
      }
    }
    iVar6 = *piVar16;
    *piVar16 = iVar6 + param_2;
    if (iVar6 + param_2 < 0x65) {
      return;
    }
    goto LAB_00005cb4;
  case 8:
    PowerHw_SetChargePwm(param_1,0x12c0);
    PowerHw_SetDischargePwm(param_1,0);
    *(undefined1 *)(iVar17 + 1) = 9;
    *piVar16 = 0;
    *(undefined4 *)(iVar17 + 8) = 0;
    *(ushort *)(iVar17 + 0x20) = *(ushort *)(iVar17 + 0x24);
    if (399 < *(ushort *)(iVar17 + 0x24)) {
      return;
    }
LAB_00005d1e:
    *(undefined1 *)(iVar17 + 1) = 1;
LAB_00005cb4:
    *(undefined1 *)(iVar17 + 0x32) = 0;
    break;
  case 9:
    PowerHw_SetDischargePwm(param_1,0);
    if (*(int *)(DAT_00005f0c + 0x20) != 0x50) {
      return;
    }
    Filter_Update(iVar14,*puVar8);
    uVar3 = Adc_ChannelCurrent(param_1);
    *(undefined2 *)(iVar17 + 0x28) = uVar3;
    *(undefined2 *)(iVar17 + 0x24) = *(undefined2 *)(iVar17 + 0x28);
    if (((int)(uint)*(ushort *)(iVar17 + 0x28) <
         (int)((uint)*(ushort *)(iVar17 + 0x20) + DAT_00005f10)) ||
       (*(ushort *)(iVar17 + 0x28) < 100)) goto LAB_00005d1e;
    uVar3 = 10;
    goto LAB_00005d26;
  case 0xb:
    PowerHw_SetChargePwm(param_1,0x12c0);
    Filter_Update(iVar14,*puVar8);
    iVar6 = iVar14;
LAB_00005bd8:
    Charge_frag_000054f6(iVar6);
    break;
  case 0xc:
    Filter_Update(iVar14,*puVar8);
    uVar3 = Adc_ChannelCurrent(param_1);
    *(undefined2 *)(iVar17 + 0x28) = uVar3;
    uVar3 = Adc_ChannelDischargeCurrent(param_1);
    *(undefined2 *)(iVar17 + 0x2a) = uVar3;
    iVar6 = *piVar16;
    if (iVar6 == 0) {
      *puVar12 = *puVar11;
      *piVar16 = param_2;
      *(undefined2 *)(iVar17 + 0x26) = *(undefined2 *)(iVar17 + 0x28);
      uVar9 = __aeabi_idivmod((uint)*(ushort *)(iVar17 + 0x28) * 1000,1000);
      uVar3 = __aeabi_idivmod(DAT_00005cbc,uVar9);
      goto LAB_00005d26;
    }
    if (iVar6 < 0x1f) {
      *piVar16 = iVar6 + param_2;
      return;
    }
    *piVar16 = 0;
    PowerHw_SetDischargePwm(param_1,0);
    if ((*(short *)(iVar17 + 0x2a) < -10) ||
       (((uint)*(ushort *)(iVar17 + 0x26) < *(ushort *)(iVar17 + 0x28) + 0x32 &&
        (DAT_00005d30 <= (int)(uint)*(ushort *)(iVar17 + 0x28))))) {
      *(undefined1 *)(iVar17 + 0x32) = 1;
      *(undefined1 *)(iVar17 + 1) = *(undefined1 *)(iVar17 + 2);
      Charge_frag_000054f6(iVar14);
      sVar4 = Adc_ChannelCurrent(param_1);
      sVar4 = sVar4 + -0x32;
      goto LAB_00005a36;
    }
    *(undefined1 *)(iVar17 + 0x32) = 0;
    uVar2 = *(undefined1 *)(iVar17 + 3);
LAB_00005bcc:
    *(undefined1 *)(iVar17 + 1) = uVar2;
  }
  return;
}

// ===== 00005d38 PowerHw_Task10ms

void PowerHw_Task10ms(int param_1)

{
  ushort uVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  char *pcVar9;
  int iVar10;
  int local_28;
  
  uVar3 = DAT_00005f14;
  iVar4 = PowerHw_Task10ms_frag_00006ef8();
  if (iVar4 != 0) {
    PowerHw_StopAll();
    ChannelGroup_ResetPower(uVar3);
    Out_PD1_Set(1);
  }
  iVar4 = DAT_00005f0c;
  uVar1 = *DAT_00005f18;
  iVar10 = 0;
  if (((int)(uint)uVar1 < DAT_00005f1c) || (uVar1 + 1000 < *(uint *)(DAT_00005f0c + 0x24))) {
    uVar5 = *(int *)(DAT_00005f0c + 0x28) + 1;
    *(uint *)(DAT_00005f0c + 0x28) = uVar5;
    if (uVar5 < 2) {
      return;
    }
    *(undefined4 *)(iVar4 + 0x28) = 0;
    PowerHw_StopAll();
    ChannelGroup_ResetPower(uVar3);
    return;
  }
  *(undefined4 *)(DAT_00005f0c + 0x28) = 0;
  local_28 = 0;
  do {
    pcVar9 = (char *)(DAT_00005f20 + local_28 * 0x34);
    pcVar7 = (char *)(DAT_00005f24 + local_28 * 4);
    pcVar6 = (char *)(DAT_00005f0c + local_28 * 4);
    iVar4 = memcmp(pcVar7,pcVar6,4);
    if (iVar4 == 0) {
      cVar2 = *pcVar7;
      if (cVar2 != *pcVar9) {
        if ((cVar2 == '\x01') || (cVar2 == '\x02')) {
          pcVar9[1] = '\v';
          *pcVar9 = cVar2;
          pcVar9[0x30] = '\0';
          pcVar9[0x31] = '\0';
          *(short *)(pcVar9 + 0x10) = (short)DAT_00005f28;
        }
        else {
          pcVar9[1] = '\b';
          *pcVar9 = '\0';
        }
      }
    }
    else {
      cVar2 = *pcVar7;
      if (*pcVar6 != cVar2) {
        if (cVar2 == '\0') {
          pcVar9[1] = '\b';
          *pcVar9 = '\0';
        }
        else if ((cVar2 == '\x01') || (cVar2 == '\x02')) {
          pcVar9[1] = '\v';
          *pcVar9 = cVar2;
          pcVar9[0x30] = '\0';
          pcVar9[0x31] = '\0';
          *(short *)(pcVar9 + 0x10) = (short)DAT_00005f28;
        }
      }
      *(undefined2 *)pcVar6 = *(undefined2 *)pcVar7;
      *(undefined2 *)(pcVar6 + 2) = *(undefined2 *)(pcVar7 + 2);
    }
    local_28 = local_28 + 1;
  } while (local_28 < 8);
  iVar4 = 0;
LAB_00005e30:
  cVar2 = *(char *)(DAT_00005f20 + iVar4 * 0x34 + 1);
  if (((cVar2 != '\x04') && (cVar2 != '\x06')) && (cVar2 != '\a')) goto code_r0x00005e4a;
  uVar5 = *(int *)(DAT_00005f0c + 0x20) + param_1;
  *(uint *)(DAT_00005f0c + 0x20) = uVar5;
  if (DAT_00005f34 <= uVar5) {
    *(undefined4 *)(DAT_00005f0c + 0x20) = 0;
    iVar4 = 0;
    do {
      iVar8 = DAT_00005f20 + iVar4 * 0x34;
      *(undefined4 *)(iVar8 + 8) = 0;
      cVar2 = *(char *)(iVar8 + 1);
      if (((cVar2 == '\x06') || (cVar2 == '\a')) || (cVar2 == '\v')) {
        *(undefined1 *)(iVar8 + 1) = 4;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 8);
    goto LAB_00005e84;
  }
  goto LAB_00005e74;
code_r0x00005e4a:
  iVar4 = iVar4 + 1;
  if (7 < iVar4) goto code_r0x00005e50;
  goto LAB_00005e30;
code_r0x00005e50:
  *(undefined4 *)(DAT_00005f0c + 0x20) = 0x50;
  iVar4 = 0;
  do {
    iVar8 = DAT_00005f20 + iVar4 * 0x34;
    if (*(char *)(iVar8 + 1) == '\v') {
      *(undefined1 *)(iVar8 + 1) = 4;
      *(undefined4 *)(DAT_00005f0c + 0x20) = 0;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 8);
LAB_00005e74:
  if (*(int *)(DAT_00005f0c + 0x20) == 0x50) {
    *(uint *)(DAT_00005f0c + 0x24) = (uint)uVar1;
  }
LAB_00005e84:
  uVar5 = 0;
  do {
    if (*(char *)(DAT_00005f20 + uVar5 * 0x34) == '\x01') {
      if (*(uint *)(DAT_00005f0c + 0x24) < DAT_00005f2c) {
        *DAT_00005f30 = uVar1 - 400;
        goto LAB_00005ef4;
      }
      break;
    }
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 8);
  *DAT_00005f30 = 0;
LAB_00005ef4:
  do {
    PowerHw_ChannelStateMachine(iVar10,param_1);
    iVar10 = iVar10 + 1;
  } while (iVar10 < 8);
  return;
}

// ===== 00005f38 PowerHw_SetChargePwm

undefined4 PowerHw_SetChargePwm(int param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 unaff_r7;
  
  if (DAT_0000600c <= param_2) {
    param_2 = DAT_0000600c - 1;
  }
  if (param_1 == 0) {
    uVar2 = 0;
  }
  else {
    if (param_1 == 1) {
      uVar2 = 3;
      goto LAB_00005f88;
    }
    if (param_1 == 2) {
      uVar2 = 1;
LAB_00005f72:
      Bt_M23_CCR_Set(uVar2,uVar2,param_2);
      return unaff_r7;
    }
    if (param_1 != 3) {
      if (param_1 == 4) {
        uVar2 = 0;
        goto LAB_00005f72;
      }
      if (param_1 == 5) {
        uVar2 = 0;
LAB_00005f88:
        Adc_SetSqrChannel(uVar2);
        return unaff_r7;
      }
      if (param_1 == 6) {
        uVar2 = 2;
        goto LAB_00005f88;
      }
      if (param_1 != 7) {
        return unaff_r7;
      }
      uVar2 = 0;
      uVar1 = 2;
      goto LAB_00005f98;
    }
    uVar2 = 1;
  }
  uVar1 = 0;
LAB_00005f98:
  Adt_SetCompareValue(uVar1,uVar2,param_2);
  return unaff_r7;
}

// ===== 00005f9e PowerHw_SetDischargePwm

undefined4 PowerHw_SetDischargePwm(int param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 unaff_r7;
  
  if (DAT_0000600c <= param_2) {
    param_2 = DAT_0000600c - 1;
  }
  if (param_1 == 0) {
    uVar2 = 0;
    uVar1 = 1;
LAB_00005fd4:
    Bt_M23_CCR_Set(uVar1,uVar2,param_2);
    return unaff_r7;
  }
  if (param_1 == 1) {
    uVar2 = 1;
    uVar1 = 2;
    goto LAB_00005fd4;
  }
  if (param_1 == 2) {
    uVar2 = 0;
    uVar1 = 2;
    goto LAB_00005fd4;
  }
  if (param_1 == 3) {
    uVar2 = 1;
    uVar1 = 0;
    goto LAB_00005fd4;
  }
  if (param_1 == 4) {
    Adc_SetSqrChannel(1);
    return unaff_r7;
  }
  if (param_1 == 5) {
    uVar1 = 0;
  }
  else {
    if (param_1 != 6) {
      if (param_1 != 7) {
        return unaff_r7;
      }
      uVar1 = 1;
      uVar2 = 2;
      goto LAB_00006006;
    }
    uVar1 = 1;
  }
  uVar2 = 1;
LAB_00006006:
  Adt_SetCompareValue(uVar2,uVar1,param_2);
  return unaff_r7;
}

// ===== 00006010 PowerHw_PwmInit

void PowerHw_PwmInit(void)

{
  undefined2 uVar1;
  uint uVar2;
  undefined4 local_78;
  undefined1 local_74 [8];
  undefined1 local_6c [8];
  undefined1 local_64 [8];
  undefined1 local_5c;
  undefined1 local_5b;
  undefined1 local_5a;
  undefined1 local_59;
  undefined2 local_58;
  undefined1 local_56;
  undefined1 uStack_50;
  undefined1 local_4f;
  undefined1 local_4e;
  undefined1 local_4d;
  undefined1 local_4c;
  undefined1 local_4a;
  undefined1 local_49;
  undefined1 local_48;
  undefined1 local_47;
  undefined1 uStack_44;
  undefined1 local_43;
  undefined1 local_42;
  undefined1 local_41;
  undefined1 local_40;
  undefined1 local_3e;
  undefined1 local_3d;
  undefined1 local_3c;
  undefined1 local_3b;
  undefined1 local_38;
  undefined1 local_37;
  undefined2 local_36;
  undefined1 local_34;
  undefined1 local_33;
  undefined2 local_32;
  undefined4 local_30;
  undefined1 local_2c;
  undefined1 local_2b;
  undefined2 local_2a;
  undefined1 local_28;
  undefined1 local_27;
  undefined2 local_26;
  
  Wdt_frag_00008824(&local_38,0xc);
  Wdt_frag_00008824(local_64,5);
  Wdt_frag_00008824(&uStack_44,10);
  Sysctrl_SetPeripheralGate(0x1c,1);
  Sysctrl_SetPeripheralGate(0xb,1);
  Sysctrl_SetPeripheralGate(8,1);
  Sysctrl_SetPeripheralGate(10,1);
  uVar2 = 0;
  local_64[0] = 0;
  Gpio_Init(0x40,3,local_64);
  HostUart_frag_00008df8(0x40,3,4);
  Gpio_Init(0x40,4,local_64);
  HostUart_frag_00008df8(0x40,4,6);
  Gpio_Init(0x40,10,local_64);
  HostUart_frag_00008df8(0x40,10,5);
  Gpio_Init(0x40,0xe,local_64);
  HostUart_frag_00008df8(0x40,0xe,3);
  local_38 = 2;
  local_36 = 0;
  local_37 = 0;
  local_34 = 0;
  local_33 = 1;
  local_32 = 0;
  local_30 = 0;
  Adc_Init_Ddl();
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Adc_ConfigDma(uVar1,1);
  Adc_SetSqrChannel(0,2000);
  Adc_SetSqrChannel(1,2000);
  Adc_SetSqrChannel(2,2000);
  Adc_SetSqrChannel(3,2000);
  local_43 = 6;
  local_42 = 0;
  local_41 = 1;
  local_40 = 0;
  local_3e = 6;
  local_3d = 0;
  local_3c = 1;
  local_3b = 0;
  Adc_ConfigSequence(0,&uStack_44);
  Adc_ConfigSequence(1,&uStack_44);
  PowerHw_PwmInit_frag_000083bc(0);
  PowerHw_PwmInit_frag_00008098(0);
  Adc_Disable();
  Adc_SetRef(1,0);
  PowerHw_PwmInit_frag_00008078();
  Wdt_frag_00008824(&uStack_50,10);
  Wdt_frag_00008824(&local_2c,0x14);
  Wdt_frag_00008824(local_6c,5);
  local_6c[0] = 0;
  Gpio_Init(0,0,local_6c);
  HostUart_frag_00008df8(0,0,7);
  Gpio_Init(0x40,0xf,local_6c);
  HostUart_frag_00008df8(0x40,0xf,3);
  Gpio_Init(0x40,0xd,local_6c);
  HostUart_frag_00008df8(0x40,0xd,5);
  Gpio_Init(0x40,6,local_6c);
  HostUart_frag_00008df8(0x40,6,3);
  Gpio_Init(0x40,7,local_6c);
  HostUart_frag_00008df8(0x40,7,3);
  Gpio_Init(0x40,8,local_6c);
  HostUart_frag_00008df8(0x40,8,4);
  local_2c = 2;
  local_2a = 0;
  local_2b = 0;
  local_28 = 0;
  local_27 = 1;
  local_26 = 0;
  Bt_Mode0_Init(0,&local_2c);
  Bt_Mode0_Init(1,&local_2c);
  Bt_Mode0_Init(2,&local_2c);
  local_78 = 1;
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Bt_fn_L1120(0,uVar1,1);
  local_78 = 1;
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Bt_fn_L1120(1,uVar1,1);
  local_78 = 1;
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Bt_fn_L1120(2,uVar1,1);
  Bt_M23_CCR_Set(0,0,2000);
  Bt_M23_CCR_Set(0,1,2000);
  Bt_M23_CCR_Set(1,0,2000);
  Bt_M23_CCR_Set(1,1,2000);
  Bt_M23_CCR_Set(2,0,2000);
  Bt_M23_CCR_Set(2,1,2000);
  local_4f = 6;
  local_4e = 0;
  local_4d = 1;
  local_4c = 0;
  local_4a = 6;
  local_49 = 0;
  local_48 = 1;
  local_47 = 0;
  Bt_fn_7db4(0,&uStack_50);
  Bt_fn_7db4(1,&uStack_50);
  Bt_fn_7db4(2,&uStack_50);
  Bt_fn_7e9c(0,0);
  Bt_fn_7e9c(1,0);
  Bt_fn_7e9c(2,0);
  Bt_fn_7d08(0,0);
  Bt_fn_7d08(1,0);
  Bt_fn_7d08(2,0);
  Bt_fn_L154(0);
  Bt_fn_L154(1);
  Bt_fn_L154(2);
  Bt_fn_L1056(0,1,0);
  Bt_fn_L1056(1,1,0);
  Bt_fn_L1056(2,1,0);
  Bt_fn_7c84(0);
  Bt_fn_7c84(1);
  Bt_fn_7c84(2);
  Wdt_frag_00008824(local_74,5);
  Wdt_frag_00008824(&local_78,3);
  Wdt_frag_00008824(&local_5c,0xb);
  local_74[0] = 0;
  Gpio_Init(0,4,local_74);
  HostUart_frag_00008df8(0,4,5);
  Gpio_Init(0,8,local_74);
  HostUart_frag_00008df8(0,8,6);
  Gpio_Init(0,0xb,local_74);
  HostUart_frag_00008df8(0,0xb,7);
  Gpio_Init(0x40,0,local_74);
  HostUart_frag_00008df8(0x40,0,4);
  Gpio_Init(0x40,1,local_74);
  HostUart_frag_00008df8(0x40,1,4);
  Gpio_Init(0x40,0xb,local_74);
  HostUart_frag_00008df8(0x40,0xb,5);
  local_78 = CONCAT13((char)((uint)local_78 >> 0x18),0x100);
  Adt_ConfigPwm(0,&local_78);
  Adt_ConfigPwm(1,&local_78);
  Adt_ConfigPwm(2,&local_78);
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  PowerHw_PwmInit_frag_000087c8(0,uVar1);
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  PowerHw_PwmInit_frag_000087c8(1,uVar1);
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000064b4);
  PowerHw_PwmInit_frag_000087c8(2,uVar1);
  Adt_SetCompareValue(0,0,1000);
  Adt_SetCompareValue(0,1,1000);
  Adt_SetCompareValue(1,0,1000);
  Adt_SetCompareValue(1,1,1000);
  Adt_SetCompareValue(2,0,1000);
  Adt_SetCompareValue(2,1,1000);
  local_5c = 0;
  local_5b = 1;
  local_5a = 1;
  local_59 = 0;
  local_58 = 0;
  local_56 = 0;
  Adt_Init(0,0,&local_5c);
  Adt_Init(0,1,&local_5c);
  Adt_Init(1,0,&local_5c);
  Adt_Init(1,1,&local_5c);
  Adt_Init(2,0,&local_5c);
  Adt_Init(2,1,&local_5c);
  Adt_StartCount(0);
  Adt_StartCount(1);
  Adt_StartCount(2);
  do {
    PowerHw_SetChargePwm(uVar2 & 0xff,0x12c0);
    PowerHw_SetDischargePwm(uVar2 & 0xff,0);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 8);
  return;
}

// ===== 000066aa PowerHw_ChannelStateMachine_frag_000066aa

/* compiler fragment; callers: PowerHw_ChannelStateMachine */

bool PowerHw_ChannelStateMachine_frag_000066aa(uint param_1)

{
  return (1 << (param_1 & 0xff) & (uint)*(byte *)(DAT_000066d4 + 1)) != 0;
}

// ===== 00006ef8 PowerHw_Task10ms_frag_00006ef8

/* compiler fragment; callers: PowerHw_Task10ms */

void PowerHw_Task10ms_frag_00006ef8(void)

{
  Out_frag_00008dd6(0xc0,1);
  return;
}

// ===== 00008078 PowerHw_PwmInit_frag_00008078

/* compiler fragment; callers: PowerHw_PwmInit */

undefined4 PowerHw_PwmInit_frag_00008078(void)

{
  *DAT_0000810c = *DAT_0000810c | 1;
  return 0;
}

// ===== 00008098 PowerHw_PwmInit_frag_00008098

/* compiler fragment; callers: PowerHw_PwmInit */

undefined4 PowerHw_PwmInit_frag_00008098(uint param_1)

{
  *DAT_00008110 = *DAT_00008110 & 0xffff0000 | param_1;
  return 0;
}

// ===== 000083bc PowerHw_PwmInit_frag_000083bc

/* compiler fragment; callers: PowerHw_PwmInit */

undefined4 PowerHw_PwmInit_frag_000083bc(uint param_1)

{
  *DAT_000083d0 = param_1 | *DAT_000083d0 & 0xffffff00;
  return 0;
}

// ===== 000087c8 PowerHw_PwmInit_frag_000087c8

/* compiler fragment; callers: PowerHw_PwmInit */

undefined4 PowerHw_PwmInit_frag_000087c8(int param_1,undefined4 param_2)

{
  if (param_1 < 3) {
    *(undefined4 *)(param_1 * 0x400 + DAT_00008820 + 4) = param_2;
    return 0;
  }
  return 4;
}

