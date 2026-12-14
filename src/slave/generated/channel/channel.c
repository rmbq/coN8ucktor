/*
 * channel/channel.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00003ca0 Meter_Init

/* exact 1.00 from 0x08002974 */

void Meter_Init(int param_1)

{
  *(undefined1 *)(param_1 + 8) = 0;
  *(undefined1 *)(param_1 + 9) = 0;
  *(undefined1 *)(param_1 + 10) = 4;
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined1 *)(param_1 + 0x34) = 0;
  *(undefined1 *)(param_1 + 0x35) = 0x19;
  *(undefined4 *)(param_1 + 0x24) = 0;
  return;
}

// ===== 00003cca Meter_Reset

void Meter_Reset(int param_1)

{
  *(undefined4 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined1 *)(param_1 + 0x34) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  Meter_ResetTotals();
  return;
}

// ===== 00003ce6 Meter_ResetTotals

/* exact 1.00 from 0x080029b6 */

void Meter_ResetTotals(undefined4 *param_1)

{
  param_1[10] = 0;
  param_1[0xb] = 0;
  *param_1 = 0;
  param_1[1] = 0;
  return;
}

// ===== 00003cf2 Meter_Integrate

undefined8 Meter_Integrate(uint *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  uint extraout_r1;
  uint extraout_r1_00;
  int iVar3;
  uint uVar4;
  bool bVar5;
  uint local_1c;
  
  iVar3 = 0;
  uVar1 = param_1[6];
  bVar5 = (int)uVar1 < 0;
  if (bVar5) {
    uVar1 = -uVar1;
  }
  local_1c = (uint)bVar5;
  uVar4 = *param_1;
  iVar2 = __aeabi_idivmod(uVar1 * 0x61,100);
  uVar4 = uVar4 + param_2 * iVar2;
  if (DAT_00003e3c <= uVar4) {
    iVar3 = __aeabi_uidivmod(uVar4,DAT_00003e40);
    __aeabi_uidivmod(uVar4,DAT_00003e40);
    uVar4 = extraout_r1;
  }
  *param_1 = uVar4;
  iVar2 = iVar3;
  if (local_1c != 0) {
    iVar2 = -iVar3;
  }
  param_1[10] = param_1[10] + iVar2;
  uVar1 = param_1[8];
  bVar5 = (int)uVar1 < 0;
  if (bVar5) {
    uVar1 = -uVar1;
  }
  uVar1 = param_1[1] + param_2 * uVar1;
  if (DAT_00003e3c <= uVar1) {
    iVar3 = __aeabi_uidivmod(uVar1,DAT_00003e40);
    __aeabi_uidivmod(uVar1,DAT_00003e40);
    uVar1 = extraout_r1_00;
  }
  param_1[1] = uVar1;
  if (bVar5) {
    iVar3 = -iVar3;
  }
  param_1[0xb] = param_1[0xb] + iVar3;
  return CONCAT44(param_2,local_1c);
}

// ===== 00003d88 Channel_Construct

/* exact 1.00 from 0x08002a4c */

int Channel_Construct(int param_1,undefined4 param_2,undefined4 param_3)

{
  Channel_ctor();
  *(undefined4 *)(param_1 + 0x44) = param_2;
  *(undefined4 *)(param_1 + 0x48) = param_3;
  return param_1;
}

// ===== 00003d9c Channel_ReadMeasurements

/* fuzzy 0.85 from 0x08002a60 */

void Channel_ReadMeasurements(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  PowerStage_Update(*(undefined4 *)(param_1 + 0x44));
  iVar2 = *(int *)(param_1 + 0x44);
  *(int *)(param_1 + 0x24) = (int)*(short *)(iVar2 + 4);
  *(uint *)(param_1 + 0x18) = (uint)*(ushort *)(iVar2 + 8);
  *(int *)(param_1 + 0x1c) = (int)*(short *)(iVar2 + 6);
  *(undefined1 *)(param_1 + 0x41) = *(undefined1 *)(iVar2 + 0xc);
  *(undefined1 *)(param_1 + 0x42) = *(undefined1 *)(*(int *)(param_1 + 0x44) + 0xd);
  uVar1 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  *(undefined1 *)(param_1 + 0x16) = uVar1;
  return;
}

// ===== 00003dd4 Channel_AutoStartCheck

void Channel_AutoStartCheck(int param_1,short param_2)

{
  ushort uVar1;
  char cVar2;
  ushort *puVar3;
  
  puVar3 = (ushort *)(param_1 + 0xca);
  if ((*(char *)(param_1 + 0x16) == '\x04') || ('\x02' < *(char *)(param_1 + 0x14))) {
    *puVar3 = 0;
  }
  else {
    uVar1 = *puVar3;
    *puVar3 = uVar1 + param_2;
    if (500 < (ushort)(uVar1 + param_2)) {
      cVar2 = *DAT_00003e44;
      if (cVar2 == '\x04') {
        Channel_RequestMode4();
        return;
      }
      if (cVar2 == '\x01') {
        Channel_RequestMode1();
        return;
      }
      if (cVar2 == '\x03') {
        Channel_RequestMode3();
        return;
      }
      if (cVar2 == '\x02') {
        Channel_RequestMode2();
        return;
      }
      Channel_RequestMode0(param_1,(int)DAT_00003e44[1],*(undefined2 *)(DAT_00003e44 + 4));
      return;
    }
  }
  return;
}

// ===== 00003e48 Channel_Abort

/* exact 1.00 from 0x08002af4 */

void Channel_Abort(int param_1)

{
  Channel_Stop();
  *(undefined1 *)(param_1 + 0x14) = 0;
  return;
}

// ===== 00003e56 Channel_Start

/* fuzzy 0.75 from 0x08002b04 */

undefined4 Channel_Start(byte *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  iVar2 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  if (iVar2 == 4) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 1;
  }
  if (*(int *)(param_1 + 8) != 0) {
LAB_00003f1c:
    Channel_Stop(param_1);
    return param_4;
  }
  param_1[2] = 1;
  param_1[0xce] = 0;
  param_1[0xcf] = 0;
  param_1[100] = 0;
  param_1[0x65] = 0;
  Meter_Reset(param_1 + 0xc);
  param_1[0x15] = param_1[1];
  bVar1 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  param_1[0x16] = bVar1;
  bVar1 = Chem_VoltageToPercent((int)(char)param_1[1],*(uint *)(param_1 + 0x18) & 0xffff,0);
  param_1[0x40] = bVar1;
  bVar1 = *param_1;
  if (bVar1 == 0) {
    Channel_BeginCharge(param_1,(int)(char)param_1[0x15],100);
    bVar1 = 3;
  }
  else {
    if (bVar1 == 2) {
      Channel_BeginDischarge(param_1,(int)(char)param_1[0x15],100);
      param_1[0x14] = 0xd;
      param_1[0xd3] = 0;
      return param_4;
    }
    if (1 < bVar1) {
      if (bVar1 == 4) {
        Channel_BeginDischarge(param_1,(int)(char)param_1[0x15],100);
        param_1[0x14] = 0xf;
        param_1[0xd4] = 0;
        return param_4;
      }
      if (bVar1 < 4) {
        Channel_BeginCharge(param_1,(int)(char)param_1[0x15],100);
        param_1[0x14] = 0xb;
        param_1[0xd2] = 0;
        return param_4;
      }
      goto LAB_00003f1c;
    }
    Channel_BeginDischarge(param_1,(int)(char)param_1[0x15],100);
    bVar1 = 5;
  }
  param_1[0x14] = bVar1;
  return param_4;
}

// ===== 00003f24 Channel_ChargeStep

/* fuzzy 0.85 from 0x08002bdc */

undefined4 Channel_ChargeStep(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  char *pcVar8;
  
  pcVar8 = (char *)(param_1 + 0x40);
  puVar7 = (uint *)(param_1 + 0x18);
  switch(*(undefined1 *)(param_1 + 1)) {
  case 0:
  case 4:
    Charge_AutoChemistry(param_1,param_2);
    goto switchD_00003f3e_default;
  case 1:
    Charge_Run(param_1,0,param_2);
    uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
    uVar5 = *puVar7 & 0xffff;
    uVar4 = 1;
    break;
  case 2:
    Charge_Run(param_1,0,param_2);
    uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
    uVar5 = *puVar7 & 0xffff;
    uVar4 = 2;
    break;
  case 3:
    Charge_Run(param_1,0,param_2);
    uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
    uVar5 = *puVar7 & 0xffff;
    uVar4 = 3;
    break;
  case 5:
    Charge_Run(param_1,0,param_2);
    uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
    uVar5 = *puVar7 & 0xffff;
    uVar4 = 5;
    break;
  case 6:
  case 7:
  case 8:
  case 9:
    Charge_Run(param_1,1,param_2);
    uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
    uVar5 = *puVar7 & 0xffff;
    uVar4 = 9;
    break;
  default:
    goto switchD_00003f3e_default;
  }
  cVar2 = Chem_VoltageToPercent(uVar4,uVar5,uVar1);
  *pcVar8 = cVar2;
switchD_00003f3e_default:
  if (*(char *)(param_1 + 0x74) != '\0') {
    if (*(char *)(param_1 + 0x14) == '\x03') {
      *(undefined1 *)(param_1 + 0x14) = 4;
    }
    *(undefined4 *)(param_1 + 0x20) = 0;
    *(undefined4 *)(param_1 + 0x24) = 0;
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *(undefined4 *)(param_1 + 0x98) = 0;
    return param_4;
  }
  *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + param_2;
  if (*pcVar8 == 'd') {
    cVar2 = 'c';
  }
  else {
    if (*pcVar8 != '\0') goto LAB_00004018;
    cVar2 = '\x01';
  }
  *pcVar8 = cVar2;
LAB_00004018:
  iVar3 = (int)*(short *)(*(int *)(param_1 + 0x44) + 4);
  *(int *)(param_1 + 0x24) = iVar3;
  iVar6 = *(int *)(param_1 + 0x1c);
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  if (iVar6 < 0) {
    iVar6 = 0;
  }
  uVar4 = __aeabi_idivmod(iVar6 * iVar3,1000);
  *(undefined4 *)(param_1 + 0x2c) = uVar4;
  Meter_Integrate(param_1 + 0xc,param_2);
  return param_4;
}

// ===== 00004046 Channel_DischargeStep

/* fuzzy 0.88 from 0x08002cf4 */

int Channel_DischargeStep(int param_1,int param_2)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  
  Discharge_Regulate();
  iVar2 = Chem_GetMaxVoltage((int)*(char *)(param_1 + 0x15));
  puVar5 = (undefined1 *)(param_1 + 0x40);
  uVar3 = __aeabi_idivmod(iVar2 * 0xc,10);
  if (uVar3 < *(uint *)(param_1 + 0x18)) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 0x10;
    *(undefined1 *)(param_1 + 0x74) = 1;
    PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
  }
  if (*(char *)(param_1 + 0x74) != '\0') {
    if (*(char *)(param_1 + 0x14) == '\x05') {
      *(undefined1 *)(param_1 + 0x14) = 6;
      *puVar5 = 0;
    }
    *(undefined4 *)(param_1 + 0x20) = 0;
    *(undefined4 *)(param_1 + 0x24) = 0;
    *(undefined4 *)(param_1 + 0x2c) = 0;
    return param_2;
  }
  *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + param_2;
  iVar2 = (int)*(short *)(*(int *)(param_1 + 0x44) + 4);
  *(int *)(param_1 + 0x24) = iVar2;
  *(int *)(param_1 + 0x20) = -*(int *)(*(int *)(param_1 + 0x44) + 0x1c);
  uVar4 = __aeabi_idivmod(*(int *)(param_1 + 0x18) * iVar2,1000);
  *(undefined4 *)(param_1 + 0x2c) = uVar4;
  Meter_Integrate(param_1 + 0xc,param_2);
  uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
  iVar2 = Chem_VoltageToPercent
                    ((int)*(char *)(param_1 + 1),*(uint *)(param_1 + 0x18) & 0xffff,uVar1);
  *puVar5 = (char)iVar2;
  if (iVar2 == 0) {
    *puVar5 = 1;
    return param_2;
  }
  if (iVar2 == 100) {
    *puVar5 = 99;
  }
  return param_2;
}

// ===== 000040f8 Channel_DischargeChargeStep

int Channel_DischargeChargeStep(int param_1,int param_2)

{
  ushort uVar1;
  char cVar2;
  ushort *puVar3;
  
  if (*(char *)(param_1 + 0x14) != '\x10') {
    cVar2 = *(char *)(param_1 + 0xd4);
    puVar3 = (ushort *)(param_1 + 100);
    if (cVar2 != '\0') {
      if (cVar2 == '\x01') {
        if (*puVar3 != 0) {
          PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
          uVar1 = *puVar3;
          *puVar3 = (ushort)((uint)uVar1 - param_2);
          *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + param_2;
          if (((uint)uVar1 - param_2 & 0xffff) == 0) {
            Channel_BeginCharge(param_1,(int)*(char *)(param_1 + 0x15),100);
            return param_2;
          }
          return param_2;
        }
        Channel_ChargeStep(param_1,param_2);
        if (*(char *)(param_1 + 0x74) == '\0') {
          return param_2;
        }
      }
      else {
        PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
      }
      *(char *)(param_1 + 0x14) = '\x10';
      return param_2;
    }
    Channel_DischargeStep(param_1,param_2);
    if ((*(char *)(param_1 + 0x74) == '\0') && (*(char *)(param_1 + 0x75) == '\0')) {
      return param_2;
    }
    *puVar3 = (ushort)DAT_00004364;
    *(char *)(param_1 + 0xd4) = '\x01';
  }
  PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
  return param_2;
}

// ===== 00004184 Channel_ChargeDischargeStep

int Channel_ChargeDischargeStep(int param_1,int param_2)

{
  ushort uVar1;
  undefined1 uVar2;
  ushort *puVar3;
  
  if (*(char *)(param_1 + 0x14) != '\f') {
    puVar3 = (ushort *)(param_1 + 100);
    uVar1 = (ushort)DAT_00004364;
    if (*(char *)(param_1 + 0xd2) == '\0') {
      Channel_ChargeStep(param_1,param_2);
      if (*(char *)(param_1 + 0x74) == '\0') {
        return param_2;
      }
      *puVar3 = uVar1;
      uVar2 = 1;
    }
    else {
      if (*(char *)(param_1 + 0xd2) != '\x01') {
        if (*puVar3 == 0) {
          Channel_ChargeStep(param_1,param_2);
          if (*(char *)(param_1 + 0x74) != '\0') {
            *(char *)(param_1 + 0x14) = '\f';
          }
        }
        else {
          PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
          uVar1 = *puVar3;
          *puVar3 = (ushort)((uint)uVar1 - param_2);
          *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + param_2;
          if (((uint)uVar1 - param_2 & 0xffff) == 0) {
            Channel_BeginCharge(param_1,(int)*(char *)(param_1 + 0x15),100);
            return param_2;
          }
        }
        return param_2;
      }
      if (*puVar3 != 0) {
        PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
        uVar1 = *puVar3;
        *puVar3 = (ushort)((uint)uVar1 - param_2);
        *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + param_2;
        if (((uint)uVar1 - param_2 & 0xffff) == 0) {
          Channel_BeginDischarge(param_1,(int)*(char *)(param_1 + 0x15),100);
          return param_2;
        }
        return param_2;
      }
      Channel_DischargeStep(param_1,param_2);
      if (*(char *)(param_1 + 0x74) == '\0') {
        return param_2;
      }
      *puVar3 = uVar1;
      uVar2 = 2;
    }
    *(undefined1 *)(param_1 + 0xd2) = uVar2;
  }
  PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
  return param_2;
}

// ===== 00004248 Channel_CycleStep

/* fuzzy 0.83 from 0x08002f38 */

undefined8 Channel_CycleStep(int param_1,int param_2)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  ushort *puVar4;
  undefined4 uStack_20;
  
  if (*(char *)(param_1 + 0x14) == '\x0e') {
    PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
    return CONCAT44(param_1,uStack_20);
  }
  cVar2 = *(char *)(param_1 + 0xd3);
  puVar4 = (ushort *)(param_1 + 100);
  uVar1 = (ushort)DAT_00004364;
  if (((cVar2 == '\0') || (cVar2 == '\x02')) || (cVar2 == '\x04')) {
    if (*puVar4 == 0) {
      Channel_DischargeStep(param_1,param_2);
      if ((*(char *)(param_1 + 0x74) != '\0') || (*(char *)(param_1 + 0x75) != '\0')) {
        *puVar4 = uVar1;
        PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
        if (*(char *)(param_1 + 0xd3) == '\0') {
          uVar3 = 1;
        }
        else if (*(char *)(param_1 + 0xd3) == '\x02') {
          uVar3 = 3;
        }
        else {
          uVar3 = 5;
        }
LAB_0000434c:
        *(undefined1 *)(param_1 + 0xd3) = uVar3;
        return CONCAT44(param_1,uStack_20);
      }
    }
    else {
      PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
      uVar1 = *puVar4;
      *puVar4 = (ushort)((uint)uVar1 - param_2);
      *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + param_2;
      if (((uint)uVar1 - param_2 & 0xffff) == 0) {
        Channel_BeginDischarge(param_1,(int)*(char *)(param_1 + 0x15),100);
        return CONCAT44(param_1,uStack_20);
      }
    }
  }
  else if (((cVar2 == '\x01') || (cVar2 == '\x03')) || (cVar2 == '\x05')) {
    if (*puVar4 == 0) {
      Channel_ChargeStep(param_1,param_2);
      if ((*(char *)(param_1 + 0xd3) == '\x01') || (*(char *)(param_1 + 0xd3) == '\x03')) {
        if ((*(char *)(param_1 + 0x74) != '\0') || (*(char *)(param_1 + 0xc0) != '\0')) {
          *puVar4 = uVar1;
          PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
          if (*(char *)(param_1 + 0xd3) == '\x01') {
            uVar3 = 2;
          }
          else {
            uVar3 = 4;
          }
          goto LAB_0000434c;
        }
      }
      else if (*(char *)(param_1 + 0x74) != '\0') {
        PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
        *(char *)(param_1 + 0x14) = '\x0e';
      }
    }
    else {
      PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
      uVar1 = *puVar4;
      *puVar4 = (ushort)((uint)uVar1 - param_2);
      *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0x3c) + param_2;
      if (((uint)uVar1 - param_2 & 0xffff) == 0) {
        Channel_BeginCharge(param_1,(int)*(char *)(param_1 + 0x15),100);
        return CONCAT44(param_1,uStack_20);
      }
    }
  }
  return CONCAT44(param_1,uStack_20);
}

// ===== 00004368 Channel_Process

void Channel_Process(byte *param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  
  Channel_AutoStartCheck();
  bVar1 = param_1[2];
  if (bVar1 == 0) {
    Channel_Start(param_1);
  }
  else {
    if (bVar1 == 2) {
      param_1[0x2c] = 0;
      param_1[0x2d] = 0;
      param_1[0x2e] = 0;
      param_1[0x2f] = 0;
      param_1[0x28] = 0;
      param_1[0x29] = 0;
      param_1[0x2a] = 0;
      param_1[0x2b] = 0;
      param_1[0x24] = 0;
      param_1[0x25] = 0;
      param_1[0x26] = 0;
      param_1[0x27] = 0;
      param_1[0x98] = 0;
      param_1[0x99] = 0;
      param_1[0x9a] = 0;
      param_1[0x9b] = 0;
      iVar2 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
      if (iVar2 == 4) {
        param_1[0x14] = 0;
        param_1[8] = 0;
        param_1[9] = 0;
        param_1[10] = 0;
        param_1[0xb] = 0;
        return;
      }
      return;
    }
    if (1 < bVar1) {
      return;
    }
  }
  iVar2 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  if (iVar2 == 4) {
    param_1[0x14] = 0;
    Channel_Stop(param_1);
  }
  else {
    bVar1 = *param_1;
    if (bVar1 == 0) {
      Channel_ChargeStep(param_1,param_2);
    }
    else if (bVar1 == 2) {
      Channel_CycleStep(param_1,param_2);
    }
    else if (bVar1 < 2) {
      Channel_DischargeStep(param_1,param_2);
    }
    else if (bVar1 == 4) {
      Channel_DischargeChargeStep(param_1,param_2);
    }
    else if (bVar1 < 4) {
      Channel_ChargeDischargeStep(param_1,param_2);
    }
  }
  if (*(int *)(param_1 + 8) == 0) {
    return;
  }
  Channel_Stop(param_1);
  return;
}

// ===== 0000440c Channel_RequestMode0

/* job mode 0 (charge) */

undefined8 Channel_RequestMode0(undefined1 *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  undefined1 local_18;
  
  uVar2 = 0;
  if (param_1[2] != '\x02') {
    uVar2 = 4;
  }
  iVar1 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  if (iVar1 == 4) {
    uVar2 = uVar2 | 1;
  }
  if (uVar2 == 0) {
    *param_1 = 0;
    local_18 = (undefined1)param_2;
    param_1[1] = local_18;
    param_1[2] = 0;
    *(undefined4 *)(param_1 + 4) = param_3;
  }
  return CONCAT44(param_2,uVar2);
}

// ===== 00004444 Channel_RequestMode4

/* job mode 4 */

undefined8 Channel_RequestMode4(undefined1 *param_1,undefined1 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (param_1[2] != '\x02') {
    uVar2 = 4;
  }
  iVar1 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  if (iVar1 == 4) {
    uVar2 = uVar2 | 1;
  }
  if (uVar2 == 0) {
    *param_1 = 4;
    param_1[1] = param_2;
    param_1[2] = 0;
    *(undefined4 *)(param_1 + 4) = param_3;
  }
  return CONCAT44(param_1,uVar2);
}

// ===== 0000447e Channel_RequestMode1

/* job mode 1 (discharge) */

undefined8 Channel_RequestMode1(undefined1 *param_1,undefined1 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (param_1[2] != '\x02') {
    uVar2 = 4;
  }
  iVar1 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  if (iVar1 == 4) {
    uVar2 = uVar2 | 1;
  }
  if (uVar2 == 0) {
    *param_1 = 1;
    param_1[1] = param_2;
    param_1[2] = 0;
    *(undefined4 *)(param_1 + 4) = param_3;
  }
  return CONCAT44(param_1,uVar2);
}

// ===== 000044b4 Channel_RequestMode3

/* job mode 3 */

undefined8 Channel_RequestMode3(undefined1 *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  undefined1 local_18;
  
  uVar2 = 0;
  if (param_1[2] != '\x02') {
    uVar2 = 4;
  }
  iVar1 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  if (iVar1 == 4) {
    uVar2 = uVar2 | 1;
  }
  if (uVar2 == 0) {
    *param_1 = 3;
    local_18 = (undefined1)param_2;
    param_1[1] = local_18;
    param_1[2] = 0;
    *(undefined4 *)(param_1 + 4) = param_3;
  }
  return CONCAT44(param_2,uVar2);
}

// ===== 000044ee Channel_RequestMode2

/* job mode 2 */

undefined8 Channel_RequestMode2(undefined1 *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  undefined1 local_18;
  
  uVar2 = 0;
  if (param_1[2] != '\x02') {
    uVar2 = 4;
  }
  iVar1 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  if (iVar1 == 4) {
    uVar2 = uVar2 | 1;
  }
  if (uVar2 == 0) {
    *param_1 = 2;
    local_18 = (undefined1)param_2;
    param_1[1] = local_18;
    param_1[2] = 0;
    *(undefined4 *)(param_1 + 4) = param_3;
  }
  return CONCAT44(param_2,uVar2);
}

// ===== 00004528 Channel_SetCurrentLimit

/* fuzzy 1.00 from 0x08003238 */

void Channel_SetCurrentLimit(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  return;
}

// ===== 0000452c Channel_Stop

/* exact 1.00 from 0x0800323c */

void Channel_Stop(int param_1)

{
  PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
  Meter_Reset(param_1 + 0xc);
  *(undefined1 *)(param_1 + 2) = 2;
  *(undefined2 *)(param_1 + 0xca) = 0;
  return;
}

// ===== 0000454a ChannelGroup_frag_0000454a

/* compiler fragment; callers: ChannelGroup_UpdateIndicators,Channel_FillStatus */

int ChannelGroup_frag_0000454a(int param_1)

{
  return param_1 + 0xc;
}

// ===== 0000454e Channel_GetFlags

/* fuzzy 1.00 from 0x0800325e */

undefined4 Channel_GetFlags(int param_1)

{
  return *(undefined4 *)(param_1 + 8);
}

// ===== 00004552 ChannelBase_ctor

/* callgraph 1.00 from 0x08003262 */

undefined1 * ChannelBase_ctor(undefined1 *param_1)

{
  Meter_Init(param_1 + 0xc);
  Filter_Init(param_1 + 0x50);
  *param_1 = 0;
  param_1[2] = 2;
  *(undefined4 *)(param_1 + 8) = 0;
  return param_1;
}

// ===== 00004572 Channel_ctor

/* callgraph 0.91 from 0x08003286 */

int Channel_ctor(int param_1)

{
  ChannelDerived_ctor();
  Channel_ctor_frag_000054b0(param_1 + 0x50,3);
  Filter_SetThreshold(param_1 + 0x50,DAT_0000466c);
  *(undefined2 *)(param_1 + 0xca) = 0;
  return param_1;
}

// ===== 00004598 Charge_Run

/* 0 = Li CC/CV, 1 = Ni algorithm */

undefined4 Charge_Run(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined4 unaff_r7;
  
  if (param_2 == 0) {
    Charge_CCCV(param_1,param_3);
    return unaff_r7;
  }
  if (param_2 == 1) {
    Charge_Algorithm(param_1,param_3);
    return unaff_r7;
  }
  return unaff_r7;
}

// ===== 000045b4 Channel_UpdateSafetyTimer

/* fuzzy 0.85 from 0x080032c0 */

void Channel_UpdateSafetyTimer(int param_1,int param_2)

{
  int extraout_r1;
  int iVar1;
  
  if (*(uint *)(param_1 + 0x8c) < DAT_00004670) {
    *(uint *)(param_1 + 0x8c) = *(uint *)(param_1 + 0x8c) + param_2;
  }
  iVar1 = *(int *)(param_1 + 0x44);
  if (*(char *)(iVar1 + 0xe) != '\0') {
    if (*(int *)(param_1 + 0x30) == 0) {
      if (*(uint *)(param_1 + 0x3c) < DAT_00004674) {
        return;
      }
    }
    else {
      if (*(char *)(param_1 + 0xc0) != '\0') {
        return;
      }
      __aeabi_uidivmod(*(undefined4 *)(param_1 + 0x3c),DAT_00004678);
      if (extraout_r1 != 0) {
        return;
      }
    }
    *(int *)(param_1 + 0x30) = (uint)*(ushort *)(iVar1 + 10) * 1000;
  }
  return;
}

// ===== 000045fe Charge_LimitByPower

/* fuzzy 0.82 from 0x0800331a */

undefined8 Charge_LimitByPower(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  uVar6 = *(uint *)(param_1 + 4);
  uVar5 = DAT_0000467c;
  if ((int)(uint)*(ushort *)(param_1 + 0x80) < (int)DAT_0000467c) {
    uVar5 = (uint)(short)*(ushort *)(param_1 + 0x80);
  }
  if ((int)(uint)*(ushort *)(param_1 + 0x84) < (int)uVar5) {
    uVar5 = (uint)(short)*(ushort *)(param_1 + 0x84);
  }
  iVar1 = *(int *)(param_1 + 0x1c);
  iVar2 = __aeabi_uidivmod(uVar6 * iVar1,1000);
  uVar3 = __aeabi_uidivmod(iVar2 * 0x6e,100);
  *(undefined4 *)(param_1 + 0x98) = uVar3;
  uVar4 = __aeabi_uidivmod(*(int *)(param_1 + 0x90) * 1000,iVar1);
  if (uVar4 < uVar5) {
    uVar5 = (uint)(short)uVar4;
  }
  if ((int)uVar5 < 100) {
    uVar5 = 100;
  }
  if (uVar5 < uVar6) {
    uVar6 = uVar5;
  }
  *(short *)(param_1 + 0x86) = (short)uVar5;
  return CONCAT44(iVar1,uVar6);
}

// ===== 00004658 Channel_ConverterEfficiency

/* fuzzy 0.90 from 0x0800337e */

undefined4 Channel_ConverterEfficiency(int param_1)

{
  if (*(uint *)(param_1 + 0x1c) < DAT_00004680) {
    return 0x4e;
  }
  return 0x55;
}

// ===== 00004684 Channel_InputPowerFromOutput

/* fuzzy 0.90 from 0x0800338e */

int Channel_InputPowerFromOutput(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x2c);
  if (0 < iVar2) {
    uVar1 = Channel_ConverterEfficiency();
    iVar2 = __aeabi_uidivmod(iVar2 * 100,uVar1);
  }
  return iVar2;
}

// ===== 000046a2 Channel_InputPowerEstimate

/* fuzzy 0.86 from 0x080033a6 */

void Channel_InputPowerEstimate(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = Channel_ConverterEfficiency();
  __aeabi_uidivmod(*(int *)(param_1 + 0x98) * 100,uVar1);
  return;
}

// ===== 000046ba Channel_SetPowerBudget

/* fuzzy 0.80 from 0x080033bc */

undefined4 Channel_SetPowerBudget(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = Channel_ConverterEfficiency();
  uVar2 = __aeabi_uidivmod(param_2 * iVar1,100);
  *(undefined4 *)(param_1 + 0x90) = uVar2;
  uVar2 = Chem_GetMaxVoltage((int)*(char *)(param_1 + 0x15));
  iVar1 = __aeabi_uidivmod(*(int *)(param_1 + 0x90) * 1000,uVar2);
  uVar2 = __aeabi_idivmod(iVar1 * 0x5f,100);
  *(undefined4 *)(param_1 + 0x70) = uVar2;
  if (param_2 == 0) {
    *(undefined4 *)(param_1 + 0x20) = 100;
  }
  return param_4;
}

// ===== 000046fe Channel_SetTargetPower

/* fuzzy 0.79 from 0x08003400 */

void Channel_SetTargetPower(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  *(undefined4 *)(param_1 + 0x94) = param_2;
  uVar1 = __aeabi_uidivmod(*(int *)(param_1 + 0x90) * 1000,*(undefined4 *)(param_1 + 0x18));
  *(undefined4 *)(param_1 + 0x70) = uVar1;
  return;
}

// ===== 00004718 Charge_CCCV

/* fuzzy 0.81 from 0x08003416 */

void Charge_CCCV(int param_1,int param_2)

{
  short sVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  ushort uVar7;
  uint *puVar8;
  
  puVar8 = (uint *)(param_1 + 4);
  if (*(char *)(param_1 + 0x74) != '\0') {
    PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
    return;
  }
  if (*(char *)(param_1 + 0x4c) == '\0') {
    cVar2 = ChemDetect_Update(*(undefined4 *)(param_1 + 0x48),*(undefined4 *)(param_1 + 0x18));
    *(char *)(param_1 + 0x4c) = cVar2;
  }
  iVar6 = DAT_0000499c;
  cVar2 = *(char *)(param_1 + 0x41);
  if (cVar2 < '=') {
    if (cVar2 < '8') {
      if ((cVar2 < '2') && ((int)(uint)*(ushort *)(param_1 + 0x80) < DAT_000049a0)) {
        *(undefined1 *)(param_1 + 0x76) = 0;
        sVar1 = *(short *)(param_1 + 0x88) + (short)param_2;
        *(short *)(param_1 + 0x88) = sVar1;
        if (iVar6 <= sVar1) {
          *(undefined2 *)(param_1 + 0x88) = 0;
          *(ushort *)(param_1 + 0x80) = *(ushort *)(param_1 + 0x80) + 1;
        }
      }
    }
    else if ((DAT_0000499c <= *(short *)(param_1 + 0x88)) &&
            (*(undefined2 *)(param_1 + 0x88) = 0, *(char *)(param_1 + 0x76) <= cVar2)) {
      *(char *)(param_1 + 0x76) = cVar2;
      uVar7 = *(ushort *)(param_1 + 0x86);
      if (*(int *)(param_1 + 0x20) < (int)(uint)uVar7) {
        uVar7 = (ushort)*(undefined4 *)(param_1 + 0x20);
      }
      *(ushort *)(param_1 + 0x80) = uVar7 - 10;
      if ((ushort)(uVar7 - 10) < 100) {
        *(undefined2 *)(param_1 + 0x80) = 100;
      }
    }
  }
  else {
    sVar1 = *(short *)(param_1 + 0x88) + (short)param_2;
    *(short *)(param_1 + 0x88) = sVar1;
    *(undefined2 *)(param_1 + 0x80) = 100;
    if ((int)DAT_00004998 <= (int)sVar1) {
      *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 4;
      Channel_Finish(param_1,3);
      return;
    }
  }
  uVar3 = *(uint *)(param_1 + 0x18);
  if (uVar3 < *(ushort *)(param_1 + 0x7a)) {
    Channel_SetChargeCurrent(param_1,100);
  }
  else if (*(char *)(param_1 + 0xc0) == '\0') {
    if (uVar3 < *(ushort *)(param_1 + 0x7c)) {
      Channel_SetChargeCurrent(param_1,*(int *)(param_1 + 0x20) + 10);
      *(undefined4 *)(param_1 + 0xc4) = 0;
    }
    else {
      uVar3 = *(int *)(param_1 + 0xc4) + param_2;
      *(uint *)(param_1 + 0xc4) = uVar3;
      if (DAT_00004998 <= uVar3) {
        *(char *)(param_1 + 0xc0) = '\x01';
        *(undefined4 *)(param_1 + 0xc4) = 0;
        *(short *)(param_1 + 0x84) = (short)*(undefined4 *)(param_1 + 0x20);
      }
    }
  }
  else {
    *(int *)(param_1 + 0xc4) = *(int *)(param_1 + 0xc4) + param_2;
    if (*(char *)(*(int *)(param_1 + 0x44) + 0xe) != '\0') {
      if (*(ushort *)(param_1 + 0x7c) + 10 < uVar3) {
        if (100 < *(ushort *)(param_1 + 0x84)) {
          iVar6 = __aeabi_idivmod((uint)*(ushort *)(param_1 + 0x84) * 0xf,100);
          if (iVar6 < 100) {
            iVar6 = 100;
          }
LAB_00004848:
          uVar7 = *(short *)(param_1 + 0x84) - (short)iVar6;
          *(ushort *)(param_1 + 0x84) = uVar7;
          if (uVar7 < 100) {
            *(undefined2 *)(param_1 + 0x84) = 100;
          }
          Channel_SetChargeCurrent(param_1,*puVar8);
          *(undefined4 *)(param_1 + 0xc4) = 0;
          goto LAB_0000488e;
        }
        uVar4 = *(uint *)(param_1 + 0xc4);
        uVar3 = DAT_000049a4;
      }
      else if (*(ushort *)(param_1 + 0x7c) < uVar3) {
        if (100 < *(ushort *)(param_1 + 0x84)) {
          iVar6 = __aeabi_idivmod((uint)*(ushort *)(param_1 + 0x84) * 5,100);
          if (iVar6 < 0x19) {
            iVar6 = 0x19;
          }
          goto LAB_00004848;
        }
        uVar4 = *(uint *)(param_1 + 0xc4);
        uVar3 = DAT_00004b74;
      }
      else {
        if ((200 < *(int *)(param_1 + 0x20)) &&
           (uVar3 = __aeabi_uidivmod(*puVar8,5), uVar3 <= *(uint *)(param_1 + 0x20)))
        goto LAB_0000488e;
        uVar4 = *(uint *)(param_1 + 0xc4);
        uVar3 = DAT_00004b78;
      }
      if (uVar3 <= uVar4) {
        Channel_Finish(param_1,1);
      }
    }
LAB_0000488e:
    if (*(char *)(param_1 + 0x15) == '\x03') {
      Channel_Finish(param_1,1);
    }
  }
  uVar3 = *puVar8;
  if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7a)) {
    uVar3 = *(uint *)(param_1 + 0x20);
  }
  if ((int)(uint)*(ushort *)(param_1 + 0x80) < (int)uVar3) {
    uVar3 = (uint)*(ushort *)(param_1 + 0x80);
  }
  if ((int)(uint)*(ushort *)(param_1 + 0x84) < (int)uVar3) {
    uVar3 = (uint)*(ushort *)(param_1 + 0x84);
  }
  uVar4 = *(uint *)(param_1 + 0x70);
  if ((int)uVar3 < (int)*(uint *)(param_1 + 0x70)) {
    uVar4 = uVar3;
  }
  *(uint *)(param_1 + 0x28) = uVar4;
  uVar5 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  iVar6 = Chem_GetCurrentStep((int)*(char *)(param_1 + 1),uVar5);
  if ((iVar6 * 3) / 2 < *(int *)(param_1 + 0x34)) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 8;
    Channel_Finish(param_1,4);
  }
  iVar6 = Chem_GetMaxVoltage(9);
  uVar3 = *(uint *)(param_1 + 0x18);
  if ((iVar6 + 100U <= uVar3) || (uVar3 < DAT_00004b7c)) goto LAB_0000497c;
  if (*(ushort *)(param_1 + 0x78) < uVar3) {
    *(short *)(param_1 + 0x78) = (short)uVar3;
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)(param_1 + 0x9c);
    if (uVar3 + 0x14 <= (uint)*(ushort *)(param_1 + 0x78)) {
      *(int *)(param_1 + 0x9c) = iVar6 + param_2;
      if (DAT_00004b80 <= iVar6 + param_2) {
        *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 0x10;
        Channel_Finish(param_1,8);
      }
      goto LAB_0000497c;
    }
    if (iVar6 < 1) goto LAB_0000497c;
    iVar6 = iVar6 - param_2;
  }
  *(int *)(param_1 + 0x9c) = iVar6;
LAB_0000497c:
  if (*(char *)(param_1 + 0x74) == '\0') {
    Channel_UpdateSafetyTimer(param_1,param_2);
    Channel_SetChargeCurrent(param_1,*(undefined4 *)(param_1 + 0x20));
  }
  return;
}

// ===== 000049a8 Channel_SetChargeCurrent

/* fuzzy 0.87 from 0x080036f0 */

undefined4 Channel_SetChargeCurrent(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  
  uVar1 = Charge_LimitByPower();
  if (uVar1 < param_2) {
    param_2 = uVar1;
  }
  if ((int)param_2 < 100) {
    param_2 = 100;
  }
  *(uint *)(param_1 + 0x20) = param_2;
  Channel_SetChargeCurrent_frag_0000524c(*(undefined4 *)(param_1 + 0x44),param_2);
  return param_4;
}

// ===== 000049ca Channel_BeginCharge_frag_000049ca

/* compiler fragment; callers: Channel_BeginCharge */

undefined4 Channel_BeginCharge_frag_000049ca(int param_1,undefined4 param_2)

{
  undefined4 unaff_r7;
  
  *(undefined4 *)(param_1 + 0x20) = param_2;
  PowerStage_StartCharge(*(undefined4 *)(param_1 + 0x44));
  return unaff_r7;
}

// ===== 000049d6 Channel_BeginCharge

undefined4
Channel_BeginCharge(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = Chem_GetMaxVoltage(param_2);
  uVar2 = Chem_GetCutoffVoltage(param_2);
  Charge_Setup(param_1,param_2,uVar2,uVar1);
  Channel_BeginCharge_frag_000049ca(param_1,param_3);
  return param_4;
}

// ===== 00004a02 Charge_AutoChemistry

undefined4 Charge_AutoChemistry(int param_1,undefined4 param_2)

{
  undefined1 uVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  
  if (*(char *)(param_1 + 0x74) != '\0') {
    return param_2;
  }
  if (*(char *)(param_1 + 200) == '\0') {
    if (*(uint *)(param_1 + 0x18) < DAT_00004b84) {
      iVar3 = Chem_GetMaxVoltage(9);
      if (iVar3 + 0x14U <= *(uint *)(param_1 + 0x18)) {
        *(undefined1 *)(param_1 + 200) = 6;
        *(undefined1 *)(param_1 + 0x15) = 6;
        Channel_Finish(param_1,1);
        return param_2;
      }
      uVar1 = 9;
    }
    else {
      uVar1 = 4;
    }
    *(undefined1 *)(param_1 + 200) = uVar1;
    *(undefined2 *)(param_1 + 0xd0) = 0;
  }
  puVar6 = (undefined1 *)(param_1 + 0x40);
  iVar3 = (int)*(char *)(param_1 + 200);
  if (iVar3 == 2) {
    *(undefined1 *)(param_1 + 1) = 2;
    uVar2 = Chem_GetMaxVoltage();
    *(undefined2 *)(param_1 + 0x7c) = uVar2;
    uVar2 = Chem_GetCutoffVoltage(2);
    *(undefined2 *)(param_1 + 0x7a) = uVar2;
    uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
    uVar4 = *(uint *)(param_1 + 0x18);
    uVar5 = 2;
LAB_00004ab8:
    uVar1 = Chem_VoltageToPercent(uVar5,uVar4 & 0xffff,uVar1);
    *puVar6 = uVar1;
    uVar5 = 0;
  }
  else {
    if (iVar3 == 3) {
      *(undefined1 *)(param_1 + 1) = 3;
      uVar2 = Chem_GetMaxVoltage(3);
      *(undefined2 *)(param_1 + 0x7c) = uVar2;
      uVar2 = Chem_GetCutoffVoltage(3);
      *(undefined2 *)(param_1 + 0x7a) = uVar2;
      uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
      uVar4 = *(uint *)(param_1 + 0x18);
      uVar5 = 3;
      goto LAB_00004ab8;
    }
    if (iVar3 == 4) {
      uVar2 = Chem_GetMaxVoltage(2);
      *(undefined2 *)(param_1 + 0x7c) = uVar2;
      uVar2 = Chem_GetCutoffVoltage(3);
      *(undefined2 *)(param_1 + 0x7a) = uVar2;
      uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
      uVar1 = Chem_VoltageToPercent(2,*(uint *)(param_1 + 0x18) & 0xffff,uVar1);
      *puVar6 = uVar1;
      Charge_Run(param_1,0,param_2);
      if (*(char *)(param_1 + 0x4c) == '\x01') {
        *(undefined1 *)(param_1 + 200) = 2;
      }
      else if (*(char *)(param_1 + 0x4c) == '\x02') {
        *(undefined1 *)(param_1 + 200) = 3;
      }
      goto LAB_00004b68;
    }
    if (iVar3 == 6) {
      uVar2 = Chem_GetMaxVoltage(9);
      *(undefined2 *)(param_1 + 0x7c) = uVar2;
      uVar2 = Chem_GetCutoffVoltage(9);
      *(undefined2 *)(param_1 + 0x7a) = uVar2;
      uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
      uVar1 = Chem_VoltageToPercent(6,*(uint *)(param_1 + 0x18) & 0xffff,uVar1);
      *puVar6 = uVar1;
    }
    else {
      if (2 < iVar3 - 7U) goto LAB_00004b68;
      uVar2 = Chem_GetMaxVoltage(9);
      *(undefined2 *)(param_1 + 0x7c) = uVar2;
      uVar2 = Chem_GetCutoffVoltage(9);
      *(undefined2 *)(param_1 + 0x7a) = uVar2;
      uVar1 = Channel_frag_000052b2(*(undefined4 *)(param_1 + 0x44));
      uVar1 = Chem_VoltageToPercent(9,*(uint *)(param_1 + 0x18) & 0xffff,uVar1);
      *puVar6 = uVar1;
      *(undefined1 *)(param_1 + 0x15) = *(undefined1 *)(param_1 + 200);
    }
    uVar5 = 1;
  }
  Charge_Run(param_1,uVar5,param_2);
LAB_00004b68:
  *(undefined1 *)(param_1 + 0x15) = *(undefined1 *)(param_1 + 200);
  return param_2;
}

// ===== 00004b88 Channel_Finish

/* fuzzy 0.97 from 0x080038b0 */

undefined4 Channel_Finish(int param_1,undefined1 param_2)

{
  undefined4 unaff_r7;
  
  *(undefined1 *)(param_1 + 0x74) = 1;
  *(undefined1 *)(param_1 + 0x60) = param_2;
  PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
  return unaff_r7;
}

// ===== 00004b98 Charge_Algorithm

/* fuzzy 0.83 from 0x080032ae */

undefined8 Charge_Algorithm(int param_1,int param_2)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  uint uVar5;
  int iVar6;
  undefined2 extraout_r1;
  int extraout_r1_00;
  undefined4 uVar7;
  uint uVar8;
  uint local_20;
  undefined4 uStack_1c;
  
  if (*(char *)(param_1 + 0x74) != '\0') goto LAB_00004dbe;
  uVar5 = *(int *)(param_1 + 0xa0) + param_2;
  *(uint *)(param_1 + 0xa0) = uVar5;
  if (DAT_00004e28 <= uVar5) {
    uVar5 = (uint)*(ushort *)(param_1 + 0x78);
    uVar8 = *(uint *)(param_1 + 0x18);
    if (uVar5 < uVar8) {
      *(short *)(param_1 + 0x78) = (short)uVar8;
LAB_00004c08:
      *(undefined4 *)(param_1 + 0x9c) = 0;
    }
    else {
      iVar6 = *(int *)(param_1 + 0x9c);
      if (uVar8 < DAT_00004e2c) {
        if (uVar5 < uVar8 + 0x14) {
          if (0 < iVar6) goto LAB_00004c08;
        }
        else {
          *(int *)(param_1 + 0x9c) = iVar6 + param_2;
          if ((int)DAT_00004e28 <= iVar6 + param_2) goto LAB_00004c00;
        }
      }
      else if (uVar5 < uVar8 + 10) {
        if (0 < iVar6) {
          *(int *)(param_1 + 0x9c) = iVar6 - param_2;
        }
      }
      else {
        *(int *)(param_1 + 0x9c) = iVar6 + param_2;
        if (DAT_00004eb8 <= iVar6 + param_2) {
LAB_00004c00:
          uVar7 = 2;
          goto LAB_00004d62;
        }
      }
    }
  }
  if (*(uint *)(param_1 + 0x18) < DAT_00004ebc) {
    *(undefined4 *)(param_1 + 0xa4) = 0;
    *(undefined2 *)(param_1 + 0xa8) = 0;
    *(undefined2 *)(param_1 + 0xaa) = 0;
  }
  else {
    uVar5 = *(int *)(param_1 + 0xa4) + param_2;
    *(uint *)(param_1 + 0xa4) = uVar5;
    if (DAT_00004ec0 <= uVar5) {
      *(undefined4 *)(param_1 + 0xa4) = 0;
      *(short *)(param_1 + 0xaa) = *(short *)(param_1 + 0xaa) + 1;
      __aeabi_uidivmod(*(undefined2 *)(param_1 + 0xa8),10);
      *(undefined2 *)(param_1 + 0xa8) = extraout_r1;
      *(short *)(param_1 + (uint)*(ushort *)(param_1 + 0xa8) * 2 + 0xac) =
           (short)*(undefined4 *)(param_1 + 0x18);
      if (10 < *(ushort *)(param_1 + 0xaa)) {
        local_20 = (uint)*(ushort *)(param_1 + (uint)*(ushort *)(param_1 + 0xa8) * 2 + 0xac);
        __aeabi_uidivmod(*(ushort *)(param_1 + 0xa8) + 1,10);
        if (local_20 < *(ushort *)(param_1 + extraout_r1_00 * 2 + 0xac) + 5) {
          uVar7 = 5;
          goto LAB_00004d62;
        }
      }
      *(short *)(param_1 + 0xa8) = *(short *)(param_1 + 0xa8) + 1;
    }
  }
  iVar6 = DAT_00004ec8;
  cVar1 = *(char *)(param_1 + 0x41);
  sVar4 = 100;
  sVar2 = (short)param_2;
  if (cVar1 < '=') {
    if (cVar1 < '8') {
      if ((cVar1 < '2') && ((int)(uint)*(ushort *)(param_1 + 0x80) < DAT_00004ecc)) {
        *(undefined1 *)(param_1 + 0x76) = 0;
        sVar2 = *(short *)(param_1 + 0x88) + sVar2;
        *(short *)(param_1 + 0x88) = sVar2;
        if (iVar6 <= sVar2) {
          *(undefined2 *)(param_1 + 0x88) = 0;
          sVar4 = *(short *)(param_1 + 0x80) + 1;
LAB_00004d02:
          *(short *)(param_1 + 0x80) = sVar4;
        }
      }
    }
    else {
      sVar2 = *(short *)(param_1 + 0x88) + sVar2;
      *(short *)(param_1 + 0x88) = sVar2;
      if (iVar6 <= sVar2) {
        *(undefined2 *)(param_1 + 0x88) = 0;
        if (*(char *)(param_1 + 0x76) <= *(char *)(param_1 + 0x41)) {
          *(char *)(param_1 + 0x76) = *(char *)(param_1 + 0x41);
          iVar6 = (int)(short)*(ushort *)(param_1 + 0x86);
          if (*(int *)(param_1 + 0x20) < (int)(uint)*(ushort *)(param_1 + 0x86)) {
            iVar6 = *(int *)(param_1 + 0x20);
          }
          uVar3 = (short)iVar6 - 10;
          *(ushort *)(param_1 + 0x80) = uVar3;
          if (uVar3 < 100) goto LAB_00004d02;
        }
      }
    }
  }
  else {
    *(short *)(param_1 + 0x88) = *(short *)(param_1 + 0x88) + sVar2;
    *(undefined2 *)(param_1 + 0x80) = 100;
    if (DAT_00004ec4 <= *(short *)(param_1 + 0x88)) {
      *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 4;
      uVar7 = 3;
      goto LAB_00004d62;
    }
  }
  uVar7 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  iVar6 = Chem_GetCurrentStep((int)*(char *)(param_1 + 0x15),uVar7);
  if (iVar6 < *(int *)(param_1 + 0x34)) {
    uVar7 = 4;
  }
  else {
    if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7c)) {
      *(undefined4 *)(param_1 + 0x6c) = 0;
    }
    else {
      uVar5 = *(int *)(param_1 + 0x6c) + param_2;
      *(uint *)(param_1 + 0x6c) = uVar5;
      if (DAT_00004ed0 <= uVar5) {
        uVar7 = 1;
        goto LAB_00004d62;
      }
    }
    uVar7 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
    uVar5 = Chem_GetCurrentStep((int)*(char *)(param_1 + 0x15),uVar7);
    if ((*(int *)(param_1 + 0x34) <= (int)(uVar5 >> 2)) ||
       (uVar5 = Chem_GetCutoffVoltage((int)*(char *)(param_1 + 0x15)),
       uVar5 <= *(uint *)(param_1 + 0x18))) {
      if (*(char *)(param_1 + 0x74) == '\0') {
        Channel_UpdateSafetyTimer(param_1,param_2);
        if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7a)) {
          Channel_SetChargeCurrent(param_1,100);
          *(undefined4 *)(param_1 + 0xa0) = 0;
          *(undefined4 *)(param_1 + 0xa4) = 0;
        }
        else {
          Channel_SetChargeCurrent(param_1,*(int *)(param_1 + 0x20) + 10);
        }
        Channel_SetChargeCurrent(param_1,*(undefined4 *)(param_1 + 0x20));
      }
      uVar5 = *(uint *)(param_1 + 4);
      if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7a)) {
        uVar5 = *(uint *)(param_1 + 0x20);
      }
      if ((int)(uint)*(ushort *)(param_1 + 0x80) < (int)uVar5) {
        uVar5 = (uint)*(ushort *)(param_1 + 0x80);
      }
      uVar8 = *(uint *)(param_1 + 0x70);
      if ((int)uVar5 < (int)*(uint *)(param_1 + 0x70)) {
        uVar8 = uVar5;
      }
      *(uint *)(param_1 + 0x28) = uVar8;
LAB_00004dbe:
      return CONCAT44(uStack_1c,local_20);
    }
    uVar7 = 8;
  }
LAB_00004d62:
  Channel_Finish(param_1,uVar7);
  return CONCAT44(uStack_1c,local_20);
}

// ===== 00004dc0 Charge_Setup

/* fuzzy 0.95 from 0x08003b2a */

void Charge_Setup(int param_1,undefined1 param_2,undefined2 param_3,undefined2 param_4)

{
  undefined2 uVar1;
  
  Meter_ResetTotals(param_1 + 0xc);
  ChemDetect_Init(*(undefined4 *)(param_1 + 0x48));
  *(undefined1 *)(param_1 + 0x4c) = 0;
  *(undefined2 *)(param_1 + 0x78) = 0;
  *(undefined1 *)(param_1 + 0xc0) = 0;
  *(undefined1 *)(param_1 + 0x74) = 0;
  *(undefined1 *)(param_1 + 0x60) = 0;
  *(undefined2 *)(param_1 + 0x7c) = param_4;
  *(undefined2 *)(param_1 + 0x7a) = param_3;
  Charge_frag_000054f6(param_1 + 0x50);
  *(undefined4 *)(param_1 + 0x8c) = 0;
  uVar1 = (undefined2)DAT_00004ecc;
  *(undefined2 *)(param_1 + 0x7e) = uVar1;
  *(undefined2 *)(param_1 + 0x80) = uVar1;
  *(undefined2 *)(param_1 + 0x84) = uVar1;
  *(undefined4 *)(param_1 + 0xa4) = 0;
  *(undefined4 *)(param_1 + 0x9c) = 0;
  *(undefined4 *)(param_1 + 0xa0) = 0;
  *(undefined2 *)(param_1 + 0x88) = 0;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined1 *)(param_1 + 0x76) = 0;
  *(undefined4 *)(param_1 + 0xc4) = 0;
  *(undefined4 *)(param_1 + 0x6c) = 0;
  *(undefined1 *)(param_1 + 200) = param_2;
  *(undefined2 *)(param_1 + 0xa8) = 0;
  *(undefined2 *)(param_1 + 0xaa) = 0;
  *(undefined1 *)(param_1 + 200) = param_2;
  return;
}

// ===== 00004e30 ChannelDerived_ctor

/* callgraph 1.00 from 0x08003bba */

int ChannelDerived_ctor(int param_1)

{
  ChannelBase_ctor();
  *(undefined1 *)(param_1 + 0x74) = 0;
  return param_1;
}

// ===== 00004e42 Discharge_ComputeLimits

undefined4 Discharge_ComputeLimits(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = __aeabi_uidivmod(*(int *)(param_1 + 0x94) * 1000,*(undefined4 *)(param_1 + 0x18));
  uVar2 = __aeabi_uidivmod(DAT_000050b0 * *(int *)(param_1 + 0x18),DAT_000050b0 + 0x32);
  if (DAT_00004ec8 <= param_2) {
    param_2 = DAT_00004ec8 - 1;
  }
  if (*(ushort *)(param_1 + 0x80) < param_2) {
    param_2 = (uint)*(ushort *)(param_1 + 0x80);
  }
  if (param_2 < uVar2) {
    uVar2 = param_2;
  }
  if (uVar2 < uVar1) {
    uVar1 = uVar2;
  }
  if (*(ushort *)(param_1 + 0x82) < uVar1) {
    uVar1 = (uint)*(ushort *)(param_1 + 0x82);
  }
  if (uVar1 < 100) {
    uVar1 = 100;
  }
  if (*(uint *)(*(int *)(param_1 + 0x44) + 0x1c) != uVar1) {
    PowerStage_StartDischarge(*(int *)(param_1 + 0x44),uVar1);
  }
  *(short *)(param_1 + 0x86) = (short)uVar1;
  *(int *)(param_1 + 0x28) = -*(int *)(*(int *)(param_1 + 0x44) + 0x1c);
  return param_4;
}

// ===== 00004ed4 Discharge_Regulate

/* fuzzy 0.72 from 0x08003c34 */

undefined8 Discharge_Regulate(int param_1,int param_2)

{
  char cVar1;
  undefined2 uVar2;
  uint uVar3;
  int iVar4;
  char cVar5;
  ushort uVar6;
  short sVar7;
  undefined4 uVar8;
  char cVar9;
  char *pcVar10;
  int iVar11;
  undefined4 local_20;
  
  pcVar10 = (char *)(param_1 + 0x74);
  if (*pcVar10 != '\0') {
LAB_00004f1a:
    return CONCAT44(param_1,local_20);
  }
  cVar5 = *(char *)(param_1 + 0x41);
  sVar7 = (short)param_2;
  if ((cVar5 < 'B') && (cVar1 = *(char *)(param_1 + 0x42), cVar1 < 'B')) {
    if ((cVar5 < '8') && (cVar1 < '8')) {
      if (((cVar5 < '5') && (cVar1 < '5')) && (*(ushort *)(param_1 + 0x80) < 1000)) {
        sVar7 = *(short *)(param_1 + 0x88) + sVar7;
        *(short *)(param_1 + 0x88) = sVar7;
        *(undefined1 *)(param_1 + 0x76) = 0;
        if (DAT_00005100 <= sVar7) {
          *(undefined2 *)(param_1 + 0x88) = 0;
          sVar7 = *(ushort *)(param_1 + 0x80) + 10;
LAB_00004f9c:
          *(short *)(param_1 + 0x80) = sVar7;
        }
      }
    }
    else {
      sVar7 = *(short *)(param_1 + 0x88) + sVar7;
      *(short *)(param_1 + 0x88) = sVar7;
      if (DAT_000050fc <= sVar7) {
        *(undefined2 *)(param_1 + 0x88) = 0;
        cVar9 = *(char *)(param_1 + 0x76);
        if (cVar5 < cVar9) {
          if (cVar1 < cVar9) goto LAB_00004f9e;
        }
        else {
          if (cVar9 < cVar5) {
            cVar9 = cVar5;
          }
          *(char *)(param_1 + 0x76) = cVar9;
        }
        cVar5 = *(char *)(param_1 + 0x76);
        if (*(char *)(param_1 + 0x76) < cVar1) {
          cVar5 = cVar1;
        }
        *(char *)(param_1 + 0x76) = cVar5;
        uVar6 = -(short)*(undefined4 *)(param_1 + 0x20);
        if ((int)(uint)*(ushort *)(param_1 + 0x86) < (int)(short)uVar6) {
          uVar6 = *(ushort *)(param_1 + 0x86);
        }
        *(ushort *)(param_1 + 0x80) = uVar6 - 0x14;
        if ((ushort)(uVar6 - 0x14) < 100) {
          sVar7 = 100;
          goto LAB_00004f9c;
        }
      }
    }
  }
  else {
    sVar7 = *(short *)(param_1 + 0x88) + sVar7;
    *(short *)(param_1 + 0x88) = sVar7;
    *(undefined2 *)(param_1 + 0x80) = 100;
    if (DAT_000050f8 <= sVar7) {
      *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 4;
      Discharge_Regulate_frag_000050b4(param_1);
      goto LAB_00004f1a;
    }
  }
LAB_00004f9e:
  if (*(char *)(param_1 + 0x75) == '\0') {
    if ((uint)*(ushort *)(param_1 + 0x7a) < *(uint *)(param_1 + 0x18)) {
      *(undefined4 *)(param_1 + 0x68) = 0;
    }
    else {
      uVar3 = *(int *)(param_1 + 0x68) + param_2;
      *(uint *)(param_1 + 0x68) = uVar3;
      if (DAT_00005108 <= uVar3) {
        *(undefined4 *)(param_1 + 0x68) = 0;
        *(undefined1 *)(param_1 + 0x75) = 1;
        *(short *)(param_1 + 0x82) = (short)*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x1c);
      }
    }
    goto LAB_00005042;
  }
  iVar11 = *(int *)(param_1 + 0x44);
  if (*(char *)(iVar11 + 0xe) != '\0') {
    local_20 = *(undefined4 *)(param_1 + 4);
    if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7a)) {
      if ((*(uint *)(iVar11 + 0x1c) < 0x65) ||
         (uVar3 = __aeabi_uidivmod(local_20,5), *(uint *)(iVar11 + 0x1c) < uVar3)) {
        *pcVar10 = '\x01';
      }
      else if (100 < *(ushort *)(param_1 + 0x82)) {
        iVar4 = (uint)*(ushort *)(param_1 + 0x82) * 9;
        uVar8 = 10;
        goto LAB_00004fee;
      }
    }
    else if (*(ushort *)(param_1 + 0x7a) + 5 < *(uint *)(param_1 + 0x18)) {
      iVar4 = (uint)*(ushort *)(param_1 + 0x82) * 0x66;
      uVar8 = 100;
LAB_00004fee:
      uVar2 = __aeabi_idivmod(iVar4,uVar8);
      *(undefined2 *)(param_1 + 0x82) = uVar2;
    }
    uVar3 = __aeabi_uidivmod(local_20,5);
    if ((*(uint *)(iVar11 + 0x1c) < uVar3) && (*(int *)(param_1 + 0x68) == 0)) {
      *(int *)(param_1 + 0x68) = param_2;
    }
  }
  if ((*(int *)(param_1 + 0x68) == 0) ||
     (uVar3 = *(int *)(param_1 + 0x68) + param_2, *(uint *)(param_1 + 0x68) = uVar3,
     uVar3 < DAT_00005104)) {
    if (*pcVar10 == '\0') {
LAB_00005042:
      if (*(char *)(*(int *)(param_1 + 0x44) + 0xe) != '\0') {
        *(uint *)(param_1 + 0x30) = (uint)*(ushort *)(*(int *)(param_1 + 0x44) + 10) * 1000;
      }
      Discharge_ComputeLimits(param_1,*(undefined4 *)(param_1 + 4));
      return CONCAT44(param_1,local_20);
    }
  }
  else {
    *pcVar10 = '\x01';
  }
  PowerStage_Off(iVar11);
  return CONCAT44(param_1,local_20);
}

// ===== 00005070 Discharge_Setup

/* fuzzy 0.95 from 0x08003de4 */

undefined4 Discharge_Setup(int param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  Meter_ResetTotals(param_1 + 0xc);
  *(undefined2 *)(param_1 + 0x7a) = param_2;
  *(undefined1 *)(param_1 + 0x74) = 0;
  *(undefined1 *)(param_1 + 0x75) = 0;
  uVar1 = DAT_0000510c;
  *(undefined4 *)(param_1 + 0x94) = DAT_0000510c;
  *(undefined2 *)(param_1 + 0x7e) = 1000;
  *(undefined2 *)(param_1 + 0x80) = 1000;
  *(undefined2 *)(param_1 + 0x82) = 1000;
  *(undefined4 *)(param_1 + 0x90) = uVar1;
  *(undefined4 *)(param_1 + 0x98) = 0;
  *(undefined4 *)(param_1 + 0x8c) = 0;
  *(undefined2 *)(param_1 + 0x88) = 0;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined1 *)(param_1 + 0x76) = 0;
  *(undefined4 *)(param_1 + 0x68) = 0;
  Charge_frag_000054f6(param_1 + 0x50);
  return param_4;
}

// ===== 000050b4 Discharge_Regulate_frag_000050b4

/* compiler fragment; callers: Discharge_Regulate */

void Discharge_Regulate_frag_000050b4(int param_1)

{
  PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
  *(undefined1 *)(param_1 + 0x74) = 1;
  return;
}

// ===== 000050c6 Channel_BeginDischarge_frag_000050c6

/* compiler fragment; callers: Channel_BeginDischarge */

undefined4 Channel_BeginDischarge_frag_000050c6(int param_1)

{
  undefined4 unaff_r7;
  
  PowerStage_TryStartDischarge(*(undefined4 *)(param_1 + 0x44));
  return unaff_r7;
}

// ===== 000050d8 Channel_BeginDischarge

undefined4
Channel_BeginDischarge(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  uVar1 = Chem_GetCutoffVoltage(param_2);
  Discharge_Setup(param_1,uVar1);
  Channel_BeginDischarge_frag_000050c6(param_1,param_3);
  return param_4;
}

// ===== 0000524c Channel_SetChargeCurrent_frag_0000524c

/* compiler fragment; callers: Channel_SetChargeCurrent */

void Channel_SetChargeCurrent_frag_0000524c(int param_1,undefined4 param_2)

{
  PowerStage_SetCommand(param_1,1,param_2);
  *(undefined1 *)(param_1 + 2) = 1;
  return;
}

// ===== 000052b2 Channel_frag_000052b2

/* compiler fragment; callers: Channel_ChargeStep,Channel_DischargeStep,Charge_AutoChemistry */

int Channel_frag_000052b2(int param_1)

{
  return (int)*(char *)(param_1 + 2);
}

// ===== 000054b0 Channel_ctor_frag_000054b0

/* compiler fragment; callers: Channel_ctor */

undefined4 Channel_ctor_frag_000054b0(void)

{
  undefined4 unaff_r7;
  
  Charge_frag_000054f6();
  return unaff_r7;
}

// ===== 000054f6 Charge_frag_000054f6

/* compiler fragment; callers:
   Adc_ResetFilters,Charge_Setup,Discharge_Setup,PowerHw_ChannelStateMachine */

void Charge_frag_000054f6(undefined4 *param_1)

{
  *param_1 = param_1[2];
  return;
}

// ===== 00007452 Channel_FillStatus

/* fuzzy 0.95 from 0x080067b4 */

longlong Channel_FillStatus(undefined1 *param_1,uint param_2,undefined4 param_3,uint param_4)

{
  undefined1 uVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  char cVar6;
  
  if (7 < param_2) {
    return (ulonglong)param_4 << 0x20;
  }
  iVar3 = ChannelGroup_Get(DAT_000076ac,param_2 & 0xff);
  iVar4 = ChannelGroup_frag_0000454a();
  cVar6 = *(char *)(iVar4 + 9);
  if (cVar6 == '\0') {
    cVar6 = *(char *)(iVar3 + 200);
  }
  *param_1 = (char)param_2;
  param_1[1] = *(char *)(iVar4 + 8);
  param_1[2] = cVar6;
  param_1[3] = *(undefined1 *)(iVar4 + 10);
  param_1[4] = *(undefined1 *)(iVar4 + 0x35);
  param_1[5] = *(undefined1 *)(iVar4 + 0x36);
  if (*(char *)(iVar4 + 8) == '\x04') {
    uVar1 = *(undefined1 *)(iVar3 + 0x60);
  }
  else {
    uVar1 = *(undefined1 *)(iVar4 + 0x34);
  }
  param_1[6] = uVar1;
  param_1[7] = (char)*(undefined4 *)(iVar4 + 0xc);
  param_1[8] = (char)((uint)*(undefined4 *)(iVar4 + 0xc) >> 8);
  param_1[9] = (char)*(undefined4 *)(iVar4 + 0x18);
  param_1[10] = (char)((uint)*(undefined4 *)(iVar4 + 0x18) >> 8);
  param_1[0xb] = (char)*(undefined4 *)(iVar4 + 0x18);
  param_1[0xc] = (char)((uint)*(undefined4 *)(iVar4 + 0x18) >> 8);
  uVar2 = __aeabi_uidivmod(*(undefined4 *)(iVar4 + 0x24),1000);
  param_1[0xd] = (char)uVar2;
  param_1[0xe] = (char)((ushort)uVar2 >> 8);
  param_1[0xf] = (char)*(undefined4 *)(iVar4 + 0x20);
  param_1[0x10] = (char)((uint)*(undefined4 *)(iVar4 + 0x20) >> 8);
  param_1[0x11] = (char)*(undefined4 *)(iVar3 + 0x90);
  param_1[0x12] = (char)((uint)*(undefined4 *)(iVar3 + 0x90) >> 8);
  param_1[0x13] = (char)*(undefined4 *)(iVar3 + 0x98);
  param_1[0x14] = (char)((uint)*(undefined4 *)(iVar3 + 0x98) >> 8);
  param_1[0x15] = (char)*(undefined4 *)(iVar4 + 0x2c);
  param_1[0x16] = (char)((uint)*(undefined4 *)(iVar4 + 0x2c) >> 8);
  param_1[0x17] = (char)*(undefined4 *)(iVar4 + 0x28);
  param_1[0x18] = (char)((uint)*(undefined4 *)(iVar4 + 0x28) >> 8);
  param_1[0x19] = (char)((uint)*(undefined4 *)(iVar4 + 0x28) >> 0x10);
  param_1[0x1a] = (char)((uint)*(undefined4 *)(iVar4 + 0x28) >> 0x18);
  uVar5 = __aeabi_uidivmod(*(undefined4 *)(iVar4 + 0x30),1000);
  param_1[0x1b] = (char)uVar5;
  param_1[0x1c] = (char)((uint)uVar5 >> 8);
  param_1[0x1d] = (char)((uint)uVar5 >> 0x10);
  param_1[0x1e] = (char)((uint)uVar5 >> 0x18);
  param_1[0x1f] = *(undefined1 *)(DAT_000076b0 + 1);
  return CONCAT44(param_4,0x20);
}

// ===== 00007536 ChannelGroup_Init

/* fuzzy 0.97 from 0x0800689e */

void ChannelGroup_Init(int param_1)

{
  undefined1 *puVar1;
  uint uVar2;
  
  *(byte *)(param_1 + 0x48) = 0;
  *(undefined2 *)(param_1 + 0x4a) = 0;
  *(short *)(param_1 + 0x4e) = (short)DAT_000076b4;
  *(undefined1 *)(param_1 + 0x4c) = 0;
  *(undefined2 *)(param_1 + 0x50) = 0;
  for (uVar2 = 0; puVar1 = DAT_000076b8, (uVar2 & 0xff) < (uint)*(byte *)(param_1 + 0x48);
      uVar2 = (uVar2 & 0xff) + 1) {
    *(undefined1 *)(param_1 + (uVar2 & 0xff) + 0x40) = 7;
  }
  *(undefined1 *)(param_1 + 0x58) = *DAT_000076b8;
  *(undefined1 *)(param_1 + 0x59) = puVar1[1];
  *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(puVar1 + 4);
  *(undefined2 *)(param_1 + 0x5a) = *(undefined2 *)(puVar1 + 2);
  return;
}

// ===== 0000757c ChannelGroup_Add

/* exact 1.00 from 0x080068e4 */

undefined4 ChannelGroup_Add(int param_1,undefined4 param_2)

{
  if (*(byte *)(param_1 + 0x48) < 8) {
    *(undefined4 *)(param_1 + (uint)*(byte *)(param_1 + 0x48) * 4) = param_2;
    *(char *)(param_1 + 0x48) = *(char *)(param_1 + 0x48) + '\x01';
    return 1;
  }
  return 0;
}

// ===== 0000759a ChannelGroup_Get

/* exact 1.00 from 0x08006902 */

undefined4 ChannelGroup_Get(int param_1,uint param_2)

{
  if (param_2 < *(byte *)(param_1 + 0x48)) {
    return *(undefined4 *)(param_1 + param_2 * 4);
  }
  return 0;
}

// ===== 000075ac ChannelGroup_UpdateIndicators

void ChannelGroup_UpdateIndicators(int param_1)

{
  bool bVar1;
  byte *pbVar2;
  undefined4 *puVar3;
  int iVar4;
  char cVar5;
  uint uVar6;
  uint uVar7;
  char local_20 [8];
  int local_18;
  
  local_18 = param_1;
  uVar6 = 0;
  uVar7 = 0;
  pbVar2 = (byte *)(param_1 + 0x48);
  do {
    if (*pbVar2 <= uVar7) {
      bVar1 = false;
      for (uVar7 = 0; uVar7 < *pbVar2; uVar7 = uVar7 + 1 & 0xff) {
        if (local_20[uVar7] != *(char *)(local_18 + uVar7 + 0x40)) {
          bVar1 = true;
        }
        *(char *)(local_18 + uVar7 + 0x40) = local_20[uVar7];
      }
      if (uVar6 == *pbVar2) {
        if (*(char *)(param_1 + 0x4c) == '\0') {
          *(undefined1 *)(param_1 + 0x4c) = 1;
          Led_ShowSystemState(7);
        }
      }
      else if (bVar1) {
        *(undefined1 *)(param_1 + 0x4c) = 0;
        for (uVar6 = 0; (uVar6 & 0xff) < (uint)*pbVar2; uVar6 = uVar6 + 1) {
          uVar6 = uVar6 & 0xff;
          Led_ShowChannelState(uVar6,(int)*(char *)(local_18 + uVar6 + 0x40));
        }
      }
      return;
    }
    puVar3 = (undefined4 *)(local_18 + uVar7 * 4);
    iVar4 = ChannelGroup_frag_0000454a(*puVar3);
    cVar5 = *(char *)(iVar4 + 8);
    ChannelGroup_frag_0000454a(*puVar3);
    ChannelGroup_frag_0000454a(*puVar3);
    Channel_GetFlags(*puVar3);
    if (cVar5 < '\x03') {
      if (((uint)*(byte *)(DAT_000076b0 + 1) & 1 << uVar7) != 0) {
        cVar5 = '\x03';
        goto LAB_00007620;
      }
      local_20[uVar7] = '\b';
      uVar6 = uVar6 + 1 & 0xff;
    }
    else if ((((cVar5 == '\x04') || (cVar5 == '\x06')) || (cVar5 == '\b')) ||
            (((cVar5 == '\n' || (cVar5 == '\f')) || ((cVar5 == '\x0e' || (cVar5 == '\x10')))))) {
      cVar5 = '\n';
LAB_00007620:
      local_20[uVar7] = cVar5;
    }
    else {
      local_20[uVar7] = '\t';
    }
    uVar7 = uVar7 + 1 & 0xff;
  } while( true );
}

// ===== 000076bc ChannelGroup_Process100ms

/* fuzzy 0.86 from 0x08006a08 */

void ChannelGroup_Process100ms(int param_1,undefined4 param_2)

{
  char *pcVar1;
  undefined2 uVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  char cVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  char cVar11;
  uint local_30;
  int local_24;
  uint local_20;
  
  pcVar1 = DAT_000078c8;
  cVar11 = '\0';
  cVar6 = '\0';
  local_20 = 0;
  if ((*(char *)(param_1 + 0x58) == *DAT_000078c8) && (*(char *)(param_1 + 0x59) == DAT_000078c8[1])
     ) {
    if (*(short *)(param_1 + 0x5c) != *(short *)(DAT_000078c8 + 4)) {
      for (uVar9 = 0; (uVar9 & 0xff) < (uint)*(byte *)(param_1 + 0x48); uVar9 = (uVar9 & 0xff) + 1)
      {
        Channel_SetCurrentLimit
                  (*(undefined4 *)(param_1 + (uVar9 & 0xff) * 4),*(undefined2 *)(pcVar1 + 4));
      }
    }
  }
  else {
    for (uVar9 = 0; (uVar9 & 0xff) < (uint)*(byte *)(param_1 + 0x48); uVar9 = (uVar9 & 0xff) + 1) {
      Channel_Abort(*(undefined4 *)(param_1 + (uVar9 & 0xff) * 4));
    }
  }
  *(char *)(param_1 + 0x58) = *pcVar1;
  *(char *)(param_1 + 0x59) = pcVar1[1];
  *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(pcVar1 + 4);
  uVar2 = *(undefined2 *)(pcVar1 + 2);
  *(undefined2 *)(param_1 + 0x5a) = uVar2;
  *(undefined2 *)(param_1 + 0x4e) = uVar2;
  local_24 = 0;
  local_30 = 0;
  uVar10 = 0;
  for (uVar9 = 0; (uVar9 & 0xff) < (uint)*(byte *)(param_1 + 0x48); uVar9 = (uVar9 & 0xff) + 1) {
    Channel_ReadMeasurements(*(undefined4 *)(param_1 + (uVar9 & 0xff) * 4));
  }
  for (uVar9 = 0; uVar9 < *(byte *)(param_1 + 0x48); uVar9 = uVar9 + 1 & 0xff) {
    puVar3 = (undefined4 *)(param_1 + uVar9 * 4);
    Channel_Process(*puVar3,param_2);
    iVar4 = param_1 + uVar9 * 2;
    uVar2 = Channel_InputPowerFromOutput(*puVar3);
    *(undefined2 *)(iVar4 + 0x20) = uVar2;
    uVar2 = Channel_InputPowerEstimate(*puVar3);
    *(undefined2 *)(iVar4 + 0x30) = uVar2;
    uVar10 = uVar10 + *(ushort *)(iVar4 + 0x30);
    iVar7 = (int)*(short *)(iVar4 + 0x20);
    if (iVar7 < 1) {
      if (iVar7 < 0) {
        local_30 = local_30 - iVar7;
        cVar6 = cVar6 + '\x01';
      }
    }
    else {
      local_24 = local_24 + iVar7;
    }
    if (*(ushort *)(iVar4 + 0x30) != 0) {
      cVar11 = cVar11 + '\x01';
    }
    iVar4 = ChannelGroup_Get(param_1,uVar9);
    iVar4 = PowerStage_BatteryState(*(undefined4 *)(iVar4 + 0x44));
    if (iVar4 != 4) {
      local_20 = 1 << uVar9 & 0xffU | local_20;
    }
  }
  *(char *)(param_1 + 0x56) = (char)local_20;
  *(short *)(param_1 + 0x52) = (short)local_24;
  *(short *)(param_1 + 0x54) = (short)local_30;
  uVar9 = (uint)*(ushort *)(param_1 + 0x4e);
  uVar8 = (uint)*(ushort *)(param_1 + 0x50);
  if ((uVar8 != 0) && (uVar8 < uVar9)) {
    uVar9 = uVar8;
  }
  if (uVar10 < uVar9 + DAT_000078cc) {
    for (uVar9 = 0; uVar9 < *(byte *)(param_1 + 0x48); uVar9 = uVar9 + 1 & 0xff) {
      if (*(short *)(param_1 + uVar9 * 2 + 0x30) != 0) {
        Channel_SetPowerBudget(*(undefined4 *)(param_1 + uVar9 * 4));
      }
    }
  }
  else {
    if (cVar11 == '\0') {
      cVar11 = '\x01';
    }
    uVar5 = __aeabi_uidivmod(uVar9 + DAT_000078cc,cVar11);
    for (uVar9 = 0; uVar9 < *(byte *)(param_1 + 0x48); uVar9 = uVar9 + 1 & 0xff) {
      if (*(short *)(param_1 + uVar9 * 2 + 0x30) != 0) {
        Channel_SetPowerBudget(*(undefined4 *)(param_1 + uVar9 * 4),uVar5);
      }
    }
  }
  if (DAT_000078d0 <= local_30) {
    uVar5 = __aeabi_uidivmod(local_30,cVar6);
    for (uVar9 = 0; uVar9 < *(byte *)(param_1 + 0x48); uVar9 = uVar9 + 1 & 0xff) {
      if (*(short *)(param_1 + uVar9 * 2 + 0x20) < 0) {
        Channel_SetTargetPower(*(undefined4 *)(param_1 + uVar9 * 4),uVar5);
      }
    }
  }
  ChannelGroup_UpdateIndicators(param_1);
  return;
}

// ===== 000078d4 ChannelGroup_ResetPower

/* fuzzy 0.89 from 0x08006bf8 */

void ChannelGroup_ResetPower(int param_1)

{
  undefined2 uVar1;
  uint uVar2;
  
  uVar1 = __aeabi_idivmod((*(ushort *)(param_1 + 0x52) + 300) * 0x5f,100);
  *(undefined2 *)(param_1 + 0x50) = uVar1;
  for (uVar2 = 0; uVar2 < *(byte *)(param_1 + 0x48); uVar2 = uVar2 + 1 & 0xff) {
    *(undefined1 *)(param_1 + uVar2 + 0x40) = 7;
    Channel_SetPowerBudget(*(undefined4 *)(param_1 + uVar2 * 4),0);
  }
  return;
}

