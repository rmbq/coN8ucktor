/*
 * generated/channel/channel.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08002800 .. 0x08003e6c
 */
#include "ghidra_types.h"

// ===== 08002968 ChannelBase_ctor

undefined1 * ChannelBase_ctor(undefined1 *param_1)

{
  Meter_Init(param_1 + 0xc);
  Filter_Init(param_1 + 0x50);
  *param_1 = 0;
  param_1[2] = 2;
  *(undefined4 *)(param_1 + 8) = 0;
  return param_1;
}

// ===== 0800296c ChannelDerived_ctor

int ChannelDerived_ctor(int param_1)

{
  ChannelBase_ctor();
  *(undefined1 *)(param_1 + 0x74) = 0;
  return param_1;
}

// ===== 08002970 Channel_ctor

int Channel_ctor(int param_1)

{
  ChannelDerived_ctor();
  Filter_Reset(param_1 + 0x50,3);
  Filter_SetThreshold(param_1 + 0x50,5000);
  *(undefined2 *)(param_1 + 0xca) = 0;
  return param_1;
}

// ===== 08002974 Meter_Init

/* capacity/energy meter: zero counters, default temperature 25 C */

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

// ===== 080029a2 Meter_Reset

/* clear instantaneous values and counters */

void Meter_Reset(undefined4 *param_1)

{
  param_1[6] = 0;
  param_1[5] = 0;
  param_1[8] = 0;
  param_1[0xc] = 0;
  *(undefined1 *)(param_1 + 0xd) = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  *param_1 = 0;
  param_1[1] = 0;
  return;
}

// ===== 080029b6 Meter_ResetTotals

/* clear mAh/mWh totals */

void Meter_ResetTotals(undefined4 *param_1)

{
  param_1[10] = 0;
  param_1[0xb] = 0;
  *param_1 = 0;
  param_1[1] = 0;
  return;
}

// ===== 080029c2 Meter_Integrate

/* integrate current (97 % factor) to mAh and power to mWh over dt ms */

void Meter_Integrate(uint *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  
  uVar1 = 0;
  uVar2 = param_1[6];
  bVar4 = -1 < (int)uVar2;
  if (!bVar4) {
    uVar2 = -uVar2;
  }
  uVar3 = param_2 * ((int)(uVar2 * 0x61) / 100) + *param_1;
  *param_1 = uVar3;
  uVar2 = DAT_080036e4;
  if (DAT_080036e4 <= uVar3) {
    uVar1 = uVar3 / DAT_080036e8;
    *param_1 = uVar3 - DAT_080036e8 * uVar1;
  }
  if (bVar4) {
    param_1[10] = uVar1 + param_1[10];
  }
  else {
    param_1[10] = param_1[10] - uVar1;
  }
  uVar3 = param_1[8];
  bVar4 = -1 < (int)uVar3;
  if (!bVar4) {
    uVar3 = -uVar3;
  }
  uVar3 = param_2 * uVar3 + param_1[1];
  param_1[1] = uVar3;
  if (uVar2 <= uVar3) {
    uVar1 = uVar3 / DAT_080036e8;
    param_1[1] = uVar3 - DAT_080036e8 * uVar1;
  }
  if (bVar4) {
    param_1[0xb] = uVar1 + param_1[0xb];
  }
  else {
    param_1[0xb] = param_1[0xb] - uVar1;
  }
  return;
}

// ===== 08002a4c Channel_Construct

/* this->hw = power stage, this->chem = chemistry detector */

int Channel_Construct(int param_1,undefined4 param_2,undefined4 param_3)

{
  Channel_ctor();
  *(undefined4 *)(param_1 + 0x44) = param_2;
  *(undefined4 *)(param_1 + 0x48) = param_3;
  return param_1;
}

// ===== 08002a60 Channel_ReadMeasurements

/* copy voltage/current/temperatures from the power stage */

void Channel_ReadMeasurements(int param_1)

{
  undefined1 uVar1;
  
  PowerStage_Update(*(undefined4 *)(param_1 + 0x44));
  *(int *)(param_1 + 0x24) = (int)*(short *)(*(int *)(param_1 + 0x44) + 4);
  *(uint *)(param_1 + 0x18) = (uint)*(ushort *)(*(int *)(param_1 + 0x44) + 8);
  *(int *)(param_1 + 0x1c) = (int)*(short *)(*(int *)(param_1 + 0x44) + 6);
  *(undefined1 *)(param_1 + 0x41) = *(undefined1 *)(*(int *)(param_1 + 0x44) + 0xc);
  *(undefined1 *)(param_1 + 0x42) = *(undefined1 *)(*(int *)(param_1 + 0x44) + 0xd);
  uVar1 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  *(undefined1 *)(param_1 + 0x16) = uVar1;
  return;
}

// ===== 08002a9e Channel_AutoStartCheck

/* battery presence debounce (500 ms) before auto start */

undefined8 Channel_AutoStartCheck(undefined1 *param_1,short param_2)

{
  short sVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  
  if ((param_1[0x16] == '\x04') || ('\x02' < (char)param_1[0x14])) {
    uVar4 = 0;
    *(undefined2 *)(param_1 + 0xca) = 0;
  }
  else {
    sVar1 = *(short *)(param_1 + 0xca);
    *(short *)(param_1 + 0xca) = param_2 + sVar1;
    uVar4 = (uint)(ushort)(param_2 + sVar1);
    if (500 < uVar4) {
      uVar4 = (uint)*(ushort *)(DAT_080036ec + 4);
      cVar2 = DAT_080036ec[1];
      iVar5 = (int)*DAT_080036ec;
      if (iVar5 == 4) {
        uVar6 = 0;
        if (param_1[2] != '\x02') {
          uVar6 = 4;
        }
        iVar5 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
        if (iVar5 == 4) {
          uVar6 = uVar6 | 1;
        }
        if (uVar6 == 0) {
          *param_1 = 4;
          param_1[1] = cVar2;
          param_1[2] = 0;
          *(uint *)(param_1 + 4) = uVar4;
        }
        return CONCAT44(4,uVar6);
      }
      if (iVar5 == 1) {
        uVar6 = 0;
        if (param_1[2] != '\x02') {
          uVar6 = 4;
        }
        iVar5 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
        if (iVar5 == 4) {
          uVar6 = uVar6 | 1;
        }
        if (uVar6 == 0) {
          *param_1 = 1;
          param_1[1] = cVar2;
          param_1[2] = 0;
          *(uint *)(param_1 + 4) = uVar4;
        }
        return CONCAT44(1,uVar6);
      }
      if (iVar5 == 3) {
        uVar6 = 0;
        if (param_1[2] != '\x02') {
          uVar6 = 4;
        }
        iVar5 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
        if (iVar5 == 4) {
          uVar6 = uVar6 | 1;
        }
        if (uVar6 == 0) {
          *param_1 = 3;
          param_1[1] = cVar2;
          param_1[2] = 0;
          *(uint *)(param_1 + 4) = uVar4;
        }
        return CONCAT44(3,uVar6);
      }
      if (iVar5 == 2) {
        uVar6 = 0;
        if (param_1[2] != '\x02') {
          uVar6 = 4;
        }
        iVar5 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
        if (iVar5 == 4) {
          uVar6 = uVar6 | 1;
        }
        if (uVar6 == 0) {
          *param_1 = 2;
          param_1[1] = cVar2;
          param_1[2] = 0;
          *(uint *)(param_1 + 4) = uVar4;
        }
        return CONCAT44(2,uVar6);
      }
      uVar6 = 0;
      if (param_1[2] != '\x02') {
        uVar6 = 4;
      }
      iVar3 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
      if (iVar3 == 4) {
        uVar6 = uVar6 | 1;
      }
      if (uVar6 == 0) {
        *param_1 = 0;
        param_1[1] = cVar2;
        param_1[2] = 0;
        *(uint *)(param_1 + 4) = uVar4;
      }
      return CONCAT44(iVar5,uVar6);
    }
  }
  return CONCAT44(uVar4,param_1);
}

// ===== 08002af4 Channel_Abort

/* stop output and clear running state */

void Channel_Abort(int param_1)

{
  Channel_Stop();
  *(undefined1 *)(param_1 + 0x14) = 0;
  return;
}

// ===== 08002b04 Channel_Start

/* start job by mode (charge, discharge, storage, cycle, analyze) */

void Channel_Start(undefined1 *param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  *(undefined4 *)(param_1 + 8) = 0;
  iVar2 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  if (iVar2 == 4) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 1;
  }
  if (*(int *)(param_1 + 8) == 0) {
    param_1[2] = 1;
    *(undefined4 *)(param_1 + 8) = 0;
    *(undefined2 *)(param_1 + 0xce) = 0;
    *(undefined2 *)(param_1 + 100) = 0;
    Meter_Reset(param_1 + 0xc);
    param_1[0x15] = param_1[1];
    uVar1 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
    param_1[0x16] = uVar1;
    uVar1 = Chem_VoltageToPercent((int)(char)param_1[1],*(uint *)(param_1 + 0x18) & 0xffff);
    param_1[0x40] = uVar1;
    switch(*param_1) {
    case 0:
      Channel_BeginCharge(param_1,(int)(char)param_1[0x15],100);
      param_1[0x14] = 3;
      return;
    case 1:
      Channel_BeginDischarge(param_1,(int)(char)param_1[0x15],100);
      param_1[0x14] = 5;
      return;
    case 2:
      Channel_BeginDischarge(param_1,(int)(char)param_1[0x15],100);
      param_1[0x14] = 0xd;
      param_1[0xd3] = 0;
      return;
    case 3:
      Channel_BeginCharge(param_1,(int)(char)param_1[0x15],100);
      param_1[0x14] = 0xb;
      param_1[0xd2] = 0;
      return;
    case 4:
      Channel_BeginDischarge(param_1,(int)(char)param_1[0x15],100);
      param_1[0x14] = 0xf;
      param_1[0xd4] = 0;
      return;
    }
  }
  Channel_Stop(param_1);
  return;
}

// ===== 08002bdc Channel_ChargeStep

/* charge step per chemistry (Li CC/CV or Ni peak detection) */

void Channel_ChargeStep(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  char *pcVar5;
  
  pcVar5 = (char *)(param_1 + 0x40);
  puVar4 = (uint *)(param_1 + 0x18);
  switch(*(undefined1 *)(param_1 + 1)) {
  case 0:
  case 4:
    Charge_AutoChemistry(param_1);
    break;
  case 1:
    Charge_Algorithm(param_1,0,param_2);
    cVar1 = Chem_VoltageToPercent(1,*puVar4 & 0xffff);
    *pcVar5 = cVar1;
    break;
  case 2:
    Charge_Algorithm(param_1,0,param_2);
    cVar1 = Chem_VoltageToPercent(2,*puVar4 & 0xffff);
    *pcVar5 = cVar1;
    break;
  case 3:
    Charge_Algorithm(param_1,0,param_2);
    cVar1 = Chem_VoltageToPercent(3,*puVar4 & 0xffff);
    *pcVar5 = cVar1;
    break;
  case 5:
    Charge_Algorithm(param_1,0,param_2);
    cVar1 = Chem_VoltageToPercent(5,*puVar4 & 0xffff);
    *pcVar5 = cVar1;
    break;
  case 6:
  case 7:
  case 8:
  case 9:
    Charge_Algorithm(param_1,1,param_2);
    cVar1 = Chem_VoltageToPercent(9,*puVar4 & 0xffff);
    *pcVar5 = cVar1;
  }
  if (*(char *)(param_1 + 0x74) != '\0') {
    if (*(char *)(param_1 + 0x14) == '\x03') {
      *(undefined1 *)(param_1 + 0x14) = 4;
    }
    *(undefined4 *)(param_1 + 0x20) = 0;
    *(undefined4 *)(param_1 + 0x24) = 0;
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *(undefined4 *)(param_1 + 0x98) = 0;
    return;
  }
  *(int *)(param_1 + 0x3c) = param_2 + *(int *)(param_1 + 0x3c);
  if (*pcVar5 == 'd') {
    *pcVar5 = 'c';
  }
  else if (*pcVar5 == '\0') {
    *pcVar5 = '\x01';
  }
  iVar2 = (int)*(short *)(*(int *)(param_1 + 0x44) + 4);
  *(int *)(param_1 + 0x24) = iVar2;
  iVar3 = *(int *)(param_1 + 0x1c);
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  if (iVar3 < 0) {
    iVar3 = 0;
  }
  *(int *)(param_1 + 0x2c) = (iVar3 * iVar2) / 1000;
  Meter_Integrate(param_1 + 0xc,param_2);
  return;
}

// ===== 08002cf4 Channel_DischargeStep

/* discharge to cut-off voltage of the chemistry */

undefined4 Channel_DischargeStep(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined1 *puVar2;
  
  Discharge_Regulate();
  iVar1 = Chem_GetMaxVoltage((int)*(char *)(param_1 + 0x15));
  if ((uint)((iVar1 * 0xc) / 10) < *(uint *)(param_1 + 0x18)) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 0x10;
    *(undefined1 *)(param_1 + 0x74) = 1;
    PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
  }
  if (*(char *)(param_1 + 0x74) != '\0') {
    if (*(char *)(param_1 + 0x14) == '\x05') {
      *(undefined1 *)(param_1 + 0x14) = 6;
      *(undefined1 *)(param_1 + 0x40) = 0;
    }
    *(undefined4 *)(param_1 + 0x20) = 0;
    *(undefined4 *)(param_1 + 0x24) = 0;
    *(undefined4 *)(param_1 + 0x2c) = 0;
    return param_4;
  }
  *(int *)(param_1 + 0x3c) = param_2 + *(int *)(param_1 + 0x3c);
  puVar2 = (undefined1 *)(param_1 + 0x40);
  *(int *)(param_1 + 0x24) = (int)*(short *)(*(int *)(param_1 + 0x44) + 4);
  *(int *)(param_1 + 0x20) = -*(int *)(*(int *)(param_1 + 0x44) + 0x1c);
  *(int *)(param_1 + 0x2c) = (*(int *)(param_1 + 0x18) * *(int *)(param_1 + 0x24)) / 1000;
  Meter_Integrate(param_1 + 0xc,param_2);
  iVar1 = Chem_VoltageToPercent((int)*(char *)(param_1 + 1),*(uint *)(param_1 + 0x18) & 0xffff);
  *puVar2 = (char)iVar1;
  if (iVar1 == 0) {
    *puVar2 = 1;
    return param_4;
  }
  if (iVar1 == 100) {
    *puVar2 = 99;
  }
  return param_4;
}

// ===== 08002dae Channel_DischargeChargeStep

/* cycle job: discharge, wait 10 s, then charge */

undefined4
Channel_DischargeChargeStep(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  char *pcVar2;
  short *psVar3;
  
  pcVar2 = (char *)(param_1 + 0x14);
  if (*pcVar2 == '\x10') {
    uVar1 = PowerStage_Off(*(undefined4 *)(param_1 + 0x44),param_4);
    return uVar1;
  }
  if (*(char *)(param_1 + 0xd4) == '\0') {
    Channel_DischargeStep(param_1,param_2);
    if ((*(char *)(param_1 + 0x74) != '\0') || (*(char *)(param_1 + 0x75) != '\0')) {
      *(undefined2 *)(param_1 + 100) = 10000;
      *(undefined1 *)(param_1 + 0xd4) = 1;
      uVar1 = PowerStage_Off(*(undefined4 *)(param_1 + 0x44),param_4);
      return uVar1;
    }
  }
  else if (*(char *)(param_1 + 0xd4) == '\x01') {
    psVar3 = (short *)(param_1 + 100);
    if (*psVar3 == 0) {
      Channel_ChargeStep(param_1,param_2);
      if (*(char *)(param_1 + 0x74) != '\0') {
        *pcVar2 = '\x10';
        return param_4;
      }
    }
    else {
      PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
      *psVar3 = *psVar3 - (short)param_2;
      *(int *)(param_1 + 0x3c) = param_2 + *(int *)(param_1 + 0x3c);
      if (*psVar3 == 0) {
        uVar1 = Channel_BeginCharge(param_1,(int)*(char *)(param_1 + 0x15),100,param_4);
        return uVar1;
      }
    }
  }
  else {
    PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
    *pcVar2 = '\x10';
  }
  return param_4;
}

// ===== 08002e56 Channel_ChargeDischargeStep

/* analyze job: charge, rest, discharge */

undefined4
Channel_ChargeDischargeStep(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  short *psVar2;
  
  if (*(char *)(param_1 + 0x14) == '\f') {
    uVar1 = PowerStage_Off(*(undefined4 *)(param_1 + 0x44),param_4);
    return uVar1;
  }
  psVar2 = (short *)(param_1 + 100);
  if (*(char *)(param_1 + 0xd2) == '\0') {
    Channel_ChargeStep(param_1,param_2);
    if (*(char *)(param_1 + 0x74) != '\0') {
      *psVar2 = 10000;
      *(undefined1 *)(param_1 + 0xd2) = 1;
      uVar1 = PowerStage_Off(*(undefined4 *)(param_1 + 0x44),param_4);
      return uVar1;
    }
  }
  else if (*(char *)(param_1 + 0xd2) == '\x01') {
    if (*psVar2 == 0) {
      Channel_DischargeStep(param_1,param_2);
      if (*(char *)(param_1 + 0x74) != '\0') {
        *psVar2 = 10000;
        *(undefined1 *)(param_1 + 0xd2) = 2;
        uVar1 = PowerStage_Off(*(undefined4 *)(param_1 + 0x44),param_4);
        return uVar1;
      }
    }
    else {
      PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
      *psVar2 = *psVar2 - (short)param_2;
      *(int *)(param_1 + 0x3c) = param_2 + *(int *)(param_1 + 0x3c);
      if (*psVar2 == 0) {
        uVar1 = Channel_BeginDischarge(param_1,(int)*(char *)(param_1 + 0x15),100,param_4);
        return uVar1;
      }
    }
  }
  else if (*psVar2 == 0) {
    Channel_ChargeStep(param_1,param_2);
    if (*(char *)(param_1 + 0x74) != '\0') {
      *(char *)(param_1 + 0x14) = '\f';
    }
  }
  else {
    PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
    *psVar2 = *psVar2 - (short)param_2;
    *(int *)(param_1 + 0x3c) = param_2 + *(int *)(param_1 + 0x3c);
    if (*psVar2 == 0) {
      uVar1 = Channel_BeginCharge(param_1,(int)*(char *)(param_1 + 0x15),100,param_4);
      return uVar1;
    }
  }
  return param_4;
}

// ===== 08002f38 Channel_CycleStep

/* repeated charge/discharge cycles (counter at +0xD3) */

void Channel_CycleStep(int param_1,int param_2)

{
  char cVar1;
  short *psVar2;
  
  if (*(char *)(param_1 + 0x14) == '\x0e') {
    PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
    return;
  }
  cVar1 = *(char *)(param_1 + 0xd3);
  if (((cVar1 == '\0') || (cVar1 == '\x02')) || (cVar1 == '\x04')) {
    psVar2 = (short *)(param_1 + 100);
    if (*psVar2 == 0) {
      Channel_DischargeStep(param_1,param_2);
      if ((*(char *)(param_1 + 0x74) != '\0') || (*(char *)(param_1 + 0x75) != '\0')) {
        *psVar2 = 10000;
        PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
        if (*(char *)(param_1 + 0xd3) == '\0') {
          *(undefined1 *)(param_1 + 0xd3) = 1;
        }
        else if (*(char *)(param_1 + 0xd3) == '\x02') {
          *(undefined1 *)(param_1 + 0xd3) = 3;
        }
        else {
          *(undefined1 *)(param_1 + 0xd3) = 5;
        }
      }
    }
    else {
      PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
      *psVar2 = *psVar2 - (short)param_2;
      *(int *)(param_1 + 0x3c) = param_2 + *(int *)(param_1 + 0x3c);
      if (*psVar2 == 0) {
        Channel_BeginDischarge(param_1,(int)*(char *)(param_1 + 0x15),100);
        return;
      }
    }
  }
  else if (((cVar1 == '\x01') || (cVar1 == '\x03')) || (cVar1 == '\x05')) {
    psVar2 = (short *)(param_1 + 100);
    if (*psVar2 == 0) {
      Channel_ChargeStep(param_1,param_2);
      if ((*(char *)(param_1 + 0xd3) == '\x01') || (*(char *)(param_1 + 0xd3) == '\x03')) {
        if ((*(char *)(param_1 + 0x74) != '\0') || (*(char *)(param_1 + 0xc0) != '\0')) {
          *psVar2 = 10000;
          PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
          if (*(char *)(param_1 + 0xd3) == '\x01') {
            *(undefined1 *)(param_1 + 0xd3) = 2;
          }
          else {
            *(undefined1 *)(param_1 + 0xd3) = 4;
          }
        }
      }
      else if (*(char *)(param_1 + 0x74) != '\0') {
        PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
        *(char *)(param_1 + 0x14) = '\x0e';
      }
    }
    else {
      PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
      *psVar2 = *psVar2 - (short)param_2;
      *(int *)(param_1 + 0x3c) = param_2 + *(int *)(param_1 + 0x3c);
      if (*psVar2 == 0) {
        Channel_BeginCharge(param_1,(int)*(char *)(param_1 + 0x15),100);
        return;
      }
    }
  }
  return;
}

// ===== 08003088 Channel_Process

/* per-channel job dispatcher (called every 10 ms) */

undefined4
Channel_Process(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  Channel_AutoStartCheck();
  bVar1 = param_1[2];
  if (bVar1 == 0) {
    Channel_Start(param_1);
  }
  else {
    if (bVar1 == 2) {
      *(undefined4 *)(param_1 + 0x2c) = 0;
      *(undefined4 *)(param_1 + 0x28) = 0;
      *(undefined4 *)(param_1 + 0x24) = 0;
      *(undefined4 *)(param_1 + 0x98) = 0;
      iVar2 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
      if (iVar2 == 4) {
        param_1[0x14] = 0;
        *(undefined4 *)(param_1 + 8) = 0;
        return param_4;
      }
      return param_4;
    }
    if (1 < bVar1) {
      return param_4;
    }
  }
  iVar2 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  if (iVar2 == 4) {
    param_1[0x14] = 0;
    Channel_Stop(param_1);
  }
  else {
    switch(*param_1) {
    case 0:
      Channel_ChargeStep(param_1,param_2);
      break;
    case 1:
      Channel_DischargeStep(param_1,param_2);
      break;
    case 2:
      Channel_CycleStep(param_1,param_2);
      break;
    case 3:
      Channel_ChargeDischargeStep(param_1,param_2);
      break;
    case 4:
      Channel_DischargeChargeStep(param_1,param_2);
    }
  }
  if (*(int *)(param_1 + 8) == 0) {
    return param_4;
  }
  uVar3 = Channel_Stop(param_1,param_4);
  return uVar3;
}

// ===== 08003238 Channel_SetCurrentLimit

/* this->current = value (from host budget) */

void Channel_SetCurrentLimit(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  return;
}

// ===== 0800323c Channel_Stop

/* output off, reset meter, state idle */

void Channel_Stop(int param_1)

{
  PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
  Meter_Reset(param_1 + 0xc);
  *(undefined1 *)(param_1 + 2) = 2;
  *(undefined2 *)(param_1 + 0xca) = 0;
  return;
}

// ===== 0800325a Channel_GetMeter

/* returns &this->meter (+0x0C) */

int Channel_GetMeter(int param_1)

{
  return param_1 + 0xc;
}

// ===== 0800325e Channel_GetFlags

/* returns error/warning flags (+0x08) */

undefined4 Channel_GetFlags(int param_1)

{
  return *(undefined4 *)(param_1 + 8);
}

// ===== 08003262 ChannelBase_ctor

/* C++ base constructor */

undefined1 * ChannelBase_ctor(undefined1 *param_1)

{
  Meter_Init(param_1 + 0xc);
  Filter_Init(param_1 + 0x50);
  *param_1 = 0;
  param_1[2] = 2;
  *(undefined4 *)(param_1 + 8) = 0;
  return param_1;
}

// ===== 08003286 Channel_ctor

/* C++ constructor: filter (shift 3, threshold 5000) */

int Channel_ctor(int param_1)

{
  ChannelDerived_ctor();
  Filter_Reset(param_1 + 0x50,3);
  Filter_SetThreshold(param_1 + 0x50,5000);
  *(undefined2 *)(param_1 + 0xca) = 0;
  return param_1;
}

// ===== 080032ae Charge_Algorithm

/* 0 = Li CC/CV, 1 = NiMH/NiCd -dV and timeout */

int Charge_Algorithm(int param_1,int param_2,int param_3,int param_4)

{
  ushort uVar1;
  char cVar2;
  short sVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  
  if (param_2 == 0) {
    iVar5 = Charge_CCCV(param_1,param_3);
    return iVar5;
  }
  if (param_2 != 1) {
    return param_1;
  }
  if (*(char *)(param_1 + 0x74) != '\0') {
    return param_4;
  }
  uVar4 = param_3 + *(int *)(param_1 + 0xa0);
  *(uint *)(param_1 + 0xa0) = uVar4;
  if (60000 < uVar4) {
    uVar4 = (uint)*(ushort *)(param_1 + 0x78);
    uVar7 = *(uint *)(param_1 + 0x18);
    if (uVar4 < uVar7) {
      *(short *)(param_1 + 0x78) = (short)uVar7;
      *(undefined4 *)(param_1 + 0x9c) = 0;
    }
    else {
      if (uVar7 < 0x579) {
        if (uVar7 + 0x14 <= uVar4) {
          iVar5 = param_3 + *(int *)(param_1 + 0x9c);
          *(int *)(param_1 + 0x9c) = iVar5;
          if (60000 < iVar5) goto LAB_08003920;
          goto LAB_08003934;
        }
      }
      else if (uVar7 + 10 <= uVar4) {
        iVar5 = param_3 + *(int *)(param_1 + 0x9c);
        *(int *)(param_1 + 0x9c) = iVar5;
        if (30000 < iVar5) {
LAB_08003920:
          iVar5 = Channel_Finish(param_1,2,param_4);
          return iVar5;
        }
        goto LAB_08003934;
      }
      if (0 < *(int *)(param_1 + 0x9c)) {
        *(int *)(param_1 + 0x9c) = *(int *)(param_1 + 0x9c) - param_3;
      }
    }
  }
LAB_08003934:
  if (*(uint *)(param_1 + 0x18) < 0x5ab) {
    *(undefined4 *)(param_1 + 0xa4) = 0;
    *(undefined2 *)(param_1 + 0xa8) = 0;
    *(undefined2 *)(param_1 + 0xaa) = 0;
  }
  else {
    uVar4 = param_3 + *(int *)(param_1 + 0xa4);
    *(uint *)(param_1 + 0xa4) = uVar4;
    if (DAT_08003e64 <= uVar4) {
      *(undefined4 *)(param_1 + 0xa4) = 0;
      *(short *)(param_1 + 0xaa) = *(short *)(param_1 + 0xaa) + 1;
      *(ushort *)(param_1 + 0xa8) = *(ushort *)(param_1 + 0xa8) % 10;
      *(short *)(param_1 + (uint)*(ushort *)(param_1 + 0xa8) * 2 + 0xac) =
           (short)*(undefined4 *)(param_1 + 0x18);
      uVar1 = *(ushort *)(param_1 + 0xa8);
      if ((10 < *(ushort *)(param_1 + 0xaa)) &&
         ((uint)*(ushort *)(param_1 + (uint)uVar1 * 2 + 0xac) <
          *(ushort *)(param_1 + ((uVar1 + 1) % 10) * 2 + 0xac) + 5)) {
        iVar5 = Channel_Finish(param_1,5,param_4);
        return iVar5;
      }
      *(ushort *)(param_1 + 0xa8) = uVar1 + 1;
    }
  }
  cVar2 = *(char *)(param_1 + 0x41);
  sVar3 = (short)param_3;
  if (cVar2 < '=') {
    if (cVar2 < '8') {
      if ((cVar2 < '2') && (*(ushort *)(param_1 + 0x80) < 0x5dc)) {
        *(undefined1 *)(param_1 + 0x76) = 0;
        sVar3 = sVar3 + *(short *)(param_1 + 0x88);
        *(short *)(param_1 + 0x88) = sVar3;
        if (1000 < sVar3) {
          *(undefined2 *)(param_1 + 0x88) = 0;
          *(short *)(param_1 + 0x80) = *(short *)(param_1 + 0x80) + 1;
        }
      }
    }
    else {
      sVar3 = sVar3 + *(short *)(param_1 + 0x88);
      *(short *)(param_1 + 0x88) = sVar3;
      if (1000 < sVar3) {
        *(undefined2 *)(param_1 + 0x88) = 0;
        if (*(char *)(param_1 + 0x76) <= *(char *)(param_1 + 0x41)) {
          *(char *)(param_1 + 0x76) = *(char *)(param_1 + 0x41);
          iVar5 = (int)(short)*(ushort *)(param_1 + 0x86);
          if (*(int *)(param_1 + 0x20) < (int)(uint)*(ushort *)(param_1 + 0x86)) {
            iVar5 = *(int *)(param_1 + 0x20);
          }
          uVar1 = (short)iVar5 - 10;
          *(ushort *)(param_1 + 0x80) = uVar1;
          if (uVar1 < 100) {
            *(undefined2 *)(param_1 + 0x80) = 100;
          }
        }
      }
    }
  }
  else {
    *(short *)(param_1 + 0x88) = sVar3 + *(short *)(param_1 + 0x88);
    *(undefined2 *)(param_1 + 0x80) = 100;
    if (4000 < *(short *)(param_1 + 0x88)) {
      *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 4;
      iVar5 = Channel_Finish(param_1,3,param_4);
      return iVar5;
    }
  }
  uVar6 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  iVar5 = Chem_GetCurrentStep((int)*(char *)(param_1 + 0x15),uVar6);
  if ((iVar5 * 3) / 2 < *(int *)(param_1 + 0x34)) {
    iVar5 = Channel_Finish(param_1,4,param_4);
    return iVar5;
  }
  if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7c)) {
    *(undefined4 *)(param_1 + 0x6c) = 0;
  }
  else {
    uVar4 = param_3 + *(int *)(param_1 + 0x6c);
    *(uint *)(param_1 + 0x6c) = uVar4;
    if (5000 < uVar4) {
      iVar5 = Channel_Finish(param_1,1,param_4);
      return iVar5;
    }
  }
  uVar6 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  uVar4 = Chem_GetCurrentStep((int)*(char *)(param_1 + 0x15),uVar6);
  if (((int)(uVar4 >> 2) < *(int *)(param_1 + 0x34)) &&
     (uVar4 = Chem_GetCutoffVoltage((int)*(char *)(param_1 + 0x15)),
     *(uint *)(param_1 + 0x18) < uVar4)) {
    iVar5 = Channel_Finish(param_1,8,param_4);
    return iVar5;
  }
  if (*(char *)(param_1 + 0x74) == '\0') {
    Channel_UpdateSafetyTimer(param_1,param_3);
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
  uVar4 = *(uint *)(param_1 + 4);
  if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7a)) {
    uVar4 = *(uint *)(param_1 + 0x20);
  }
  if ((int)(uint)*(ushort *)(param_1 + 0x80) < (int)uVar4) {
    uVar4 = (uint)*(ushort *)(param_1 + 0x80);
  }
  uVar7 = *(uint *)(param_1 + 0x70);
  if ((int)uVar4 < (int)*(uint *)(param_1 + 0x70)) {
    uVar7 = uVar4;
  }
  *(uint *)(param_1 + 0x28) = uVar7;
  return param_4;
}

// ===== 080032c0 Channel_UpdateSafetyTimer

/* charge timeout bookkeeping */

void Channel_UpdateSafetyTimer(int param_1,int param_2)

{
  if (*(uint *)(param_1 + 0x8c) < DAT_08003e60) {
    *(uint *)(param_1 + 0x8c) = param_2 + *(uint *)(param_1 + 0x8c);
  }
  if (*(char *)(*(int *)(param_1 + 0x44) + 0xe) != '\0') {
    if (*(int *)(param_1 + 0x30) == 0) {
      if (*(uint *)(param_1 + 0x3c) < 0x1389) {
        return;
      }
    }
    else {
      if (*(char *)(param_1 + 0xc0) != '\0') {
        return;
      }
      if (*(uint *)(param_1 + 0x3c) % 60000 != 0) {
        return;
      }
    }
    *(int *)(param_1 + 0x30) = (uint)*(ushort *)(*(int *)(param_1 + 0x44) + 10) * 1000;
  }
  return;
}

// ===== 0800331a Charge_LimitByPower

/* clamp charge current by power budget and current limits */

uint Charge_LimitByPower(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = *(uint *)(param_1 + 4);
  uVar2 = 0x5dc;
  if (*(ushort *)(param_1 + 0x80) < 0x5dc) {
    uVar2 = (uint)(short)*(ushort *)(param_1 + 0x80);
  }
  if ((int)(uint)*(ushort *)(param_1 + 0x84) < (int)uVar2) {
    uVar2 = (uint)(short)*(ushort *)(param_1 + 0x84);
  }
  uVar3 = (*(uint *)(param_1 + 0x1c) * uVar1) / 1000;
  *(uint *)(param_1 + 0x98) = uVar3;
  *(uint *)(param_1 + 0x98) = (uVar3 * 0x6e) / 100;
  uVar3 = (uint)(*(int *)(param_1 + 0x90) * 1000) / *(uint *)(param_1 + 0x1c);
  if (uVar3 < uVar2) {
    uVar2 = (uint)(short)uVar3;
  }
  if ((int)uVar2 < 100) {
    uVar2 = 100;
  }
  if (uVar2 < uVar1) {
    uVar1 = uVar2;
  }
  *(short *)(param_1 + 0x86) = (short)uVar2;
  return uVar1;
}

// ===== 0800337e Channel_ConverterEfficiency

/* 78 % below 2.0 V, 85 % above */

undefined4 Channel_ConverterEfficiency(int param_1)

{
  if (*(uint *)(param_1 + 0x1c) < 0x7d1) {
    return 0x4e;
  }
  return 0x55;
}

// ===== 0800338e Channel_InputPowerFromOutput

/* output power / efficiency */

uint Channel_InputPowerFromOutput(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = *(uint *)(param_1 + 0x2c);
  if (0 < (int)uVar2) {
    uVar1 = Channel_ConverterEfficiency();
    uVar2 = (uVar2 * 100) / uVar1;
  }
  return uVar2;
}

// ===== 080033a6 Channel_InputPowerEstimate

/* this->power*100 / efficiency */

uint Channel_InputPowerEstimate(int param_1)

{
  uint uVar1;
  
  uVar1 = Channel_ConverterEfficiency();
  return (uint)(*(int *)(param_1 + 0x98) * 100) / uVar1;
}

// ===== 080033bc Channel_SetPowerBudget

/* derive max current from power budget (95 %) */

void Channel_SetPowerBudget(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = Channel_ConverterEfficiency();
  *(uint *)(param_1 + 0x90) = (uint)(param_2 * iVar1) / 100;
  uVar2 = Chem_GetMaxVoltage((int)*(char *)(param_1 + 0x15));
  uVar2 = (uint)(*(int *)(param_1 + 0x90) * 1000) / uVar2;
  *(uint *)(param_1 + 0x70) = uVar2;
  *(int *)(param_1 + 0x70) = (int)(uVar2 * 0x5f) / 100;
  if (param_2 == 0) {
    *(undefined4 *)(param_1 + 0x20) = 100;
  }
  return;
}

// ===== 08003400 Channel_SetTargetPower

/* recompute max current for a target power */

void Channel_SetTargetPower(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x94) = param_2;
  *(uint *)(param_1 + 0x70) = (uint)(*(int *)(param_1 + 0x90) * 1000) / *(uint *)(param_1 + 0x18);
  return;
}

// ===== 08003416 Charge_CCCV

/* lithium CC/CV with thermal derating (50/56/61 C) */

undefined4 Charge_CCCV(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  char cVar2;
  short sVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  
  puVar8 = (uint *)(param_1 + 4);
  if (*(char *)(param_1 + 0x74) != '\0') {
    uVar4 = PowerStage_Off(*(undefined4 *)(param_1 + 0x44),param_4);
    return uVar4;
  }
  if (*(char *)(param_1 + 0x4c) == '\0') {
    cVar2 = ChemDetect_Update(*(undefined4 *)(param_1 + 0x48),*(undefined4 *)(param_1 + 0x18));
    *(char *)(param_1 + 0x4c) = cVar2;
  }
  cVar2 = *(char *)(param_1 + 0x41);
  if (cVar2 < '=') {
    if (cVar2 < '8') {
      if ((cVar2 < '2') && (*(ushort *)(param_1 + 0x80) < 0x5dc)) {
        *(undefined1 *)(param_1 + 0x76) = 0;
        sVar3 = (short)param_2 + *(short *)(param_1 + 0x88);
        *(short *)(param_1 + 0x88) = sVar3;
        if (1000 < sVar3) {
          *(undefined2 *)(param_1 + 0x88) = 0;
          *(short *)(param_1 + 0x80) = *(short *)(param_1 + 0x80) + 1;
        }
      }
    }
    else if (1000 < *(short *)(param_1 + 0x88)) {
      *(undefined2 *)(param_1 + 0x88) = 0;
      if (*(char *)(param_1 + 0x76) <= *(char *)(param_1 + 0x41)) {
        *(char *)(param_1 + 0x76) = *(char *)(param_1 + 0x41);
        iVar6 = (int)(short)*(ushort *)(param_1 + 0x86);
        if (*(int *)(param_1 + 0x20) < (int)(uint)*(ushort *)(param_1 + 0x86)) {
          iVar6 = *(int *)(param_1 + 0x20);
        }
        uVar1 = (short)iVar6 - 10;
        *(ushort *)(param_1 + 0x80) = uVar1;
        if (uVar1 < 100) {
          *(undefined2 *)(param_1 + 0x80) = 100;
        }
      }
    }
  }
  else {
    *(short *)(param_1 + 0x88) = (short)param_2 + *(short *)(param_1 + 0x88);
    *(undefined2 *)(param_1 + 0x80) = 100;
    if (5000 < *(short *)(param_1 + 0x88)) {
      *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 4;
      uVar4 = Channel_Finish(param_1,3,param_4);
      return uVar4;
    }
  }
  if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7a)) {
    Channel_SetChargeCurrent(param_1,100);
    goto LAB_0800361a;
  }
  if (*(char *)(param_1 + 0xc0) == '\0') {
    if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7c)) {
      Channel_SetChargeCurrent(param_1,*(int *)(param_1 + 0x20) + 10);
      *(undefined4 *)(param_1 + 0xc4) = 0;
    }
    else {
      uVar5 = param_2 + *(int *)(param_1 + 0xc4);
      *(uint *)(param_1 + 0xc4) = uVar5;
      if (5000 < uVar5) {
        *(char *)(param_1 + 0xc0) = '\x01';
        *(undefined4 *)(param_1 + 0xc4) = 0;
        *(short *)(param_1 + 0x84) = (short)*(undefined4 *)(param_1 + 0x20);
      }
    }
    goto LAB_0800361a;
  }
  uVar5 = param_2 + *(int *)(param_1 + 0xc4);
  *(uint *)(param_1 + 0xc4) = uVar5;
  if (*(char *)(*(int *)(param_1 + 0x44) + 0xe) != '\0') {
    if (*(ushort *)(param_1 + 0x7c) + 10 < *(uint *)(param_1 + 0x18)) {
      uVar1 = *(ushort *)(param_1 + 0x84);
      if (uVar1 < 0x65) {
        if (3000 < uVar5) {
          Channel_Finish(param_1,1);
        }
      }
      else {
        uVar5 = ((uint)uVar1 * 0xf) / 100;
        sVar3 = (short)uVar5;
        if (uVar5 < 100) {
          sVar3 = 100;
        }
        *(ushort *)(param_1 + 0x84) = uVar1 - sVar3;
        if ((ushort)(uVar1 - sVar3) < 100) {
          *(undefined2 *)(param_1 + 0x84) = 100;
        }
LAB_08003588:
        Channel_SetChargeCurrent(param_1,*puVar8);
        *(undefined4 *)(param_1 + 0xc4) = 0;
      }
    }
    else if ((uint)*(ushort *)(param_1 + 0x7c) < *(uint *)(param_1 + 0x18)) {
      uVar1 = *(ushort *)(param_1 + 0x84);
      if (100 < uVar1) {
        uVar5 = ((uint)uVar1 * 5) / 100;
        sVar3 = (short)uVar5;
        if (uVar5 < 0x19) {
          sVar3 = 0x19;
        }
        *(ushort *)(param_1 + 0x84) = uVar1 - sVar3;
        if ((ushort)(uVar1 - sVar3) < 100) {
          *(undefined2 *)(param_1 + 0x84) = 100;
        }
        goto LAB_08003588;
      }
      if (30000 < uVar5) {
        Channel_Finish(param_1,1);
      }
    }
    else {
      if (200 < (int)*(uint *)(param_1 + 0x20)) {
        if (*puVar8 / 5 <= *(uint *)(param_1 + 0x20)) goto LAB_080035cc;
      }
      if (DAT_08003e64 <= uVar5) {
        Channel_Finish(param_1,1);
      }
    }
  }
LAB_080035cc:
  if (*(char *)(param_1 + 0x15) == '\x03') {
    Channel_Finish(param_1,1);
  }
LAB_0800361a:
  uVar5 = *puVar8;
  if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7a)) {
    uVar5 = *(uint *)(param_1 + 0x20);
  }
  if ((int)(uint)*(ushort *)(param_1 + 0x80) < (int)uVar5) {
    uVar5 = (uint)*(ushort *)(param_1 + 0x80);
  }
  if ((int)(uint)*(ushort *)(param_1 + 0x84) < (int)uVar5) {
    uVar5 = (uint)*(ushort *)(param_1 + 0x84);
  }
  uVar7 = *(uint *)(param_1 + 0x70);
  if ((int)uVar5 < (int)*(uint *)(param_1 + 0x70)) {
    uVar7 = uVar5;
  }
  *(uint *)(param_1 + 0x28) = uVar7;
  uVar4 = PowerStage_BatteryState(*(undefined4 *)(param_1 + 0x44));
  iVar6 = Chem_GetCurrentStep((int)*(char *)(param_1 + 1),uVar4);
  if ((iVar6 * 3) / 2 < *(int *)(param_1 + 0x34)) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 8;
    Channel_Finish(param_1,4);
  }
  iVar6 = Chem_GetMaxVoltage(9);
  uVar5 = *(uint *)(param_1 + 0x18);
  if ((uVar5 < iVar6 + 100U) && (0x546 < uVar5)) {
    if (*(ushort *)(param_1 + 0x78) < uVar5) {
      *(short *)(param_1 + 0x78) = (short)uVar5;
      *(undefined4 *)(param_1 + 0x9c) = 0;
    }
    else {
      iVar6 = *(int *)(param_1 + 0x9c);
      if ((uint)*(ushort *)(param_1 + 0x78) < uVar5 + 0x14) {
        if (0 < iVar6) {
          *(int *)(param_1 + 0x9c) = iVar6 - param_2;
        }
      }
      else {
        *(int *)(param_1 + 0x9c) = param_2 + iVar6;
        if (60000 < param_2 + iVar6) {
          *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 0x10;
          Channel_Finish(param_1,8);
        }
      }
    }
  }
  if (*(char *)(param_1 + 0x74) == '\0') {
    Channel_UpdateSafetyTimer(param_1,param_2);
    uVar4 = Channel_SetChargeCurrent(param_1,*(undefined4 *)(param_1 + 0x20),param_4);
    return uVar4;
  }
  return param_4;
}

// ===== 080036f0 Channel_SetChargeCurrent

/* clamp (>=100 mA) and send to power stage */

void Channel_SetChargeCurrent(int param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = Charge_LimitByPower();
  if (uVar1 < param_2) {
    param_2 = uVar1;
  }
  if ((int)param_2 < 100) {
    param_2 = 100;
  }
  *(uint *)(param_1 + 0x20) = param_2;
  iVar2 = *(int *)(param_1 + 0x44);
  PowerStage_SetCommand(iVar2,1,param_2);
  *(undefined1 *)(iVar2 + 2) = 1;
  return;
}

// ===== 0800371c Channel_BeginCharge

/* setup for chemistry then start power stage in charge mode */

void Channel_BeginCharge(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = Chem_GetMaxVoltage(param_2);
  uVar2 = Chem_GetCutoffVoltage(param_2);
  Charge_Setup(param_1,param_2,uVar2,uVar1);
  *(undefined4 *)(param_1 + 0x20) = param_3;
  PowerStage_StartCharge(*(undefined4 *)(param_1 + 0x44),param_3,param_4);
  return;
}

// ===== 08003748 Charge_AutoChemistry

/* automatic chemistry selection from open-circuit voltage */

undefined4
Charge_AutoChemistry(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  char *pcVar5;
  
  if (*(char *)(param_1 + 0x74) == '\0') {
    pcVar5 = (char *)(param_1 + 200);
    if (*pcVar5 == '\0') {
      if (*(uint *)(param_1 + 0x18) < 0x76c) {
        iVar3 = Chem_GetMaxVoltage(9);
        if (iVar3 + 0x14U <= *(uint *)(param_1 + 0x18)) {
          *pcVar5 = '\x06';
          *(undefined1 *)(param_1 + 0x15) = 6;
          uVar4 = Channel_Finish(param_1,1,param_4);
          return uVar4;
        }
        *pcVar5 = '\t';
      }
      else {
        *pcVar5 = '\x04';
      }
      *(undefined2 *)(param_1 + 0xd0) = 0;
    }
    switch(*pcVar5) {
    case '\x02':
      *(undefined1 *)(param_1 + 1) = 2;
      uVar2 = Chem_GetMaxVoltage();
      *(undefined2 *)(param_1 + 0x7c) = uVar2;
      uVar2 = Chem_GetCutoffVoltage(2);
      *(undefined2 *)(param_1 + 0x7a) = uVar2;
      uVar1 = Chem_VoltageToPercent(2,*(uint *)(param_1 + 0x18) & 0xffff);
      *(undefined1 *)(param_1 + 0x40) = uVar1;
      Charge_Algorithm(param_1,0,param_2);
      break;
    case '\x03':
      *(undefined1 *)(param_1 + 1) = 3;
      uVar2 = Chem_GetMaxVoltage();
      *(undefined2 *)(param_1 + 0x7c) = uVar2;
      uVar2 = Chem_GetCutoffVoltage(3);
      *(undefined2 *)(param_1 + 0x7a) = uVar2;
      uVar1 = Chem_VoltageToPercent(3,*(uint *)(param_1 + 0x18) & 0xffff);
      *(undefined1 *)(param_1 + 0x40) = uVar1;
      Charge_Algorithm(param_1,0,param_2);
      break;
    case '\x04':
      uVar2 = Chem_GetMaxVoltage(2);
      *(undefined2 *)(param_1 + 0x7c) = uVar2;
      uVar2 = Chem_GetCutoffVoltage(3);
      *(undefined2 *)(param_1 + 0x7a) = uVar2;
      uVar1 = Chem_VoltageToPercent(2,*(uint *)(param_1 + 0x18) & 0xffff);
      *(undefined1 *)(param_1 + 0x40) = uVar1;
      Charge_Algorithm(param_1,0,param_2);
      if (*(char *)(param_1 + 0x4c) == '\x01') {
        *pcVar5 = '\x02';
      }
      else if (*(char *)(param_1 + 0x4c) == '\x02') {
        *pcVar5 = '\x03';
      }
      break;
    case '\x06':
      uVar2 = Chem_GetMaxVoltage(9);
      *(undefined2 *)(param_1 + 0x7c) = uVar2;
      uVar2 = Chem_GetCutoffVoltage(9);
      *(undefined2 *)(param_1 + 0x7a) = uVar2;
      uVar1 = Chem_VoltageToPercent(6,*(uint *)(param_1 + 0x18) & 0xffff);
      *(undefined1 *)(param_1 + 0x40) = uVar1;
      Charge_Algorithm(param_1,1,param_2);
      break;
    case '\a':
    case '\b':
    case '\t':
      uVar2 = Chem_GetMaxVoltage(9);
      *(undefined2 *)(param_1 + 0x7c) = uVar2;
      uVar2 = Chem_GetCutoffVoltage(9);
      *(undefined2 *)(param_1 + 0x7a) = uVar2;
      uVar1 = Chem_VoltageToPercent(9,*(uint *)(param_1 + 0x18) & 0xffff);
      *(undefined1 *)(param_1 + 0x40) = uVar1;
      *(char *)(param_1 + 0x15) = *pcVar5;
      Charge_Algorithm(param_1,1,param_2);
    }
    *(char *)(param_1 + 0x15) = *pcVar5;
  }
  return param_4;
}

// ===== 080038b0 Channel_Finish

/* done flag, reason code, output off */

void Channel_Finish(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x74) = 1;
  *(undefined1 *)(param_1 + 0x60) = param_2;
  PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
  return;
}

// ===== 08003b2a Charge_Setup

/* reset charge state, set V limits for chemistry */

void Charge_Setup(int param_1,undefined1 param_2,undefined2 param_3,undefined2 param_4)

{
  Meter_ResetTotals(param_1 + 0xc);
  ChemDetect_Init(*(undefined4 *)(param_1 + 0x48));
  *(undefined1 *)(param_1 + 0x4c) = 0;
  *(undefined2 *)(param_1 + 0x78) = 0;
  *(undefined1 *)(param_1 + 0xc0) = 0;
  *(undefined1 *)(param_1 + 0x74) = 0;
  *(undefined1 *)(param_1 + 0x60) = 0;
  *(undefined2 *)(param_1 + 0x7c) = param_4;
  *(undefined2 *)(param_1 + 0x7a) = param_3;
  Filter_Reset(param_1 + 0x50);
  *(undefined4 *)(param_1 + 0x8c) = 0;
  *(undefined2 *)(param_1 + 0x7e) = 0x5dc;
  *(undefined2 *)(param_1 + 0x80) = 0x5dc;
  *(undefined2 *)(param_1 + 0x84) = 0x5dc;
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

// ===== 08003bba ChannelDerived_ctor

/* C++ constructor */

int ChannelDerived_ctor(int param_1)

{
  ChannelBase_ctor();
  *(undefined1 *)(param_1 + 0x74) = 0;
  return param_1;
}

// ===== 08003c34 Discharge_Regulate

/* discharge current regulation with thermal derating */

void Discharge_Regulate(int param_1,int param_2)

{
  char cVar1;
  short sVar2;
  int iVar3;
  char *pcVar4;
  char cVar5;
  ushort uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  pcVar4 = (char *)(param_1 + 0x74);
  if (*pcVar4 != '\0') {
    return;
  }
  cVar5 = *(char *)(param_1 + 0x41);
  sVar2 = (short)param_2;
  if ((cVar5 < 'B') && (cVar1 = *(char *)(param_1 + 0x42), cVar1 < 'B')) {
    if ((cVar5 < '8') && (cVar1 < '8')) {
      if (((cVar5 < '5') && (cVar1 < '5')) && (*(ushort *)(param_1 + 0x80) < 1000)) {
        *(short *)(param_1 + 0x88) = sVar2 + *(short *)(param_1 + 0x88);
        *(undefined1 *)(param_1 + 0x76) = 0;
        if (1000 < *(short *)(param_1 + 0x88)) {
          *(undefined2 *)(param_1 + 0x88) = 0;
          *(short *)(param_1 + 0x80) = *(short *)(param_1 + 0x80) + 10;
        }
      }
    }
    else {
      sVar2 = sVar2 + *(short *)(param_1 + 0x88);
      *(short *)(param_1 + 0x88) = sVar2;
      if (4000 < sVar2) {
        *(undefined2 *)(param_1 + 0x88) = 0;
        cVar5 = *(char *)(param_1 + 0x76);
        cVar1 = *(char *)(param_1 + 0x41);
        if ((cVar5 <= cVar1) || (cVar5 <= *(char *)(param_1 + 0x42))) {
          if (cVar5 < cVar1) {
            cVar5 = cVar1;
          }
          *(char *)(param_1 + 0x76) = cVar5;
          cVar5 = *(char *)(param_1 + 0x76);
          if (*(char *)(param_1 + 0x76) < *(char *)(param_1 + 0x42)) {
            cVar5 = *(char *)(param_1 + 0x42);
          }
          *(char *)(param_1 + 0x76) = cVar5;
          uVar6 = -(short)*(undefined4 *)(param_1 + 0x20);
          if ((int)(uint)*(ushort *)(param_1 + 0x86) < (int)(short)uVar6) {
            uVar6 = *(ushort *)(param_1 + 0x86);
          }
          *(ushort *)(param_1 + 0x80) = uVar6 - 0x14;
          if ((ushort)(uVar6 - 0x14) < 100) {
            *(undefined2 *)(param_1 + 0x80) = 100;
          }
        }
      }
    }
  }
  else {
    *(short *)(param_1 + 0x88) = sVar2 + *(short *)(param_1 + 0x88);
    *(undefined2 *)(param_1 + 0x80) = 100;
    if (16000 < *(short *)(param_1 + 0x88)) {
      *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 4;
      PowerStage_Off(*(undefined4 *)(param_1 + 0x44));
      *(undefined1 *)(param_1 + 0x74) = 1;
      return;
    }
  }
  if (*(char *)(param_1 + 0x75) == '\0') {
    if ((uint)*(ushort *)(param_1 + 0x7a) < *(uint *)(param_1 + 0x18)) {
      *(undefined4 *)(param_1 + 0x68) = 0;
    }
    else {
      uVar7 = param_2 + *(int *)(param_1 + 0x68);
      *(uint *)(param_1 + 0x68) = uVar7;
      if (3000 < uVar7) {
        *(undefined4 *)(param_1 + 0x68) = 0;
        *(undefined1 *)(param_1 + 0x75) = 1;
        *(short *)(param_1 + 0x82) = (short)*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x1c);
      }
    }
  }
  else {
    if (*(char *)(*(int *)(param_1 + 0x44) + 0xe) != '\0') {
      uVar7 = *(uint *)(param_1 + 4);
      if (*(uint *)(param_1 + 0x18) < (uint)*(ushort *)(param_1 + 0x7a)) {
        uVar8 = *(uint *)(*(int *)(param_1 + 0x44) + 0x1c);
        if ((uVar8 < 0x65) || (uVar8 < uVar7 / 5)) {
          *pcVar4 = '\x01';
        }
        else if (100 < *(ushort *)(param_1 + 0x82)) {
          *(short *)(param_1 + 0x82) = (short)(((uint)*(ushort *)(param_1 + 0x82) * 9) / 10);
        }
      }
      else if (*(ushort *)(param_1 + 0x7a) + 5 < *(uint *)(param_1 + 0x18)) {
        *(short *)(param_1 + 0x82) = (short)(((uint)*(ushort *)(param_1 + 0x82) * 0x66) / 100);
      }
      if ((*(uint *)(*(int *)(param_1 + 0x44) + 0x1c) < uVar7 / 5) &&
         (*(int *)(param_1 + 0x68) == 0)) {
        *(int *)(param_1 + 0x68) = param_2;
      }
    }
    if ((*(int *)(param_1 + 0x68) != 0) &&
       (uVar7 = param_2 + *(int *)(param_1 + 0x68), *(uint *)(param_1 + 0x68) = uVar7,
       DAT_08003e68 <= uVar7)) {
      *pcVar4 = '\x01';
    }
  }
  iVar3 = *(int *)(param_1 + 0x44);
  if (*pcVar4 != '\0') {
    PowerStage_Off(iVar3);
    return;
  }
  if (*(char *)(iVar3 + 0xe) != '\0') {
    *(uint *)(param_1 + 0x30) = (uint)*(ushort *)(iVar3 + 10) * 1000;
  }
  uVar7 = *(uint *)(param_1 + 4);
  uVar9 = (uint)(*(int *)(param_1 + 0x94) * 1000) / *(uint *)(param_1 + 0x18);
  uVar8 = (*(uint *)(param_1 + 0x18) * 0x3b6) / 1000;
  if (1000 < uVar7) {
    uVar7 = 1000;
  }
  if (*(ushort *)(param_1 + 0x80) < uVar7) {
    uVar7 = (uint)*(ushort *)(param_1 + 0x80);
  }
  if (uVar7 < uVar8) {
    uVar8 = uVar7;
  }
  if (uVar8 < uVar9) {
    uVar9 = uVar8;
  }
  if (*(ushort *)(param_1 + 0x82) < uVar9) {
    uVar9 = (uint)*(ushort *)(param_1 + 0x82);
  }
  if (uVar9 < 100) {
    uVar9 = 100;
  }
  if (*(uint *)(*(int *)(param_1 + 0x44) + 0x1c) != uVar9) {
    PowerStage_StartDischarge(*(int *)(param_1 + 0x44),uVar9);
  }
  *(short *)(param_1 + 0x86) = (short)uVar9;
  *(int *)(param_1 + 0x28) = -*(int *)(*(int *)(param_1 + 0x44) + 0x1c);
  return;
}

// ===== 08003de4 Discharge_Setup

/* reset discharge state (3000 mW default limit) */

void Discharge_Setup(int param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4)

{
  Meter_ResetTotals(param_1 + 0xc);
  *(undefined2 *)(param_1 + 0x7a) = param_2;
  *(undefined1 *)(param_1 + 0x74) = 0;
  *(undefined1 *)(param_1 + 0x75) = 0;
  *(undefined4 *)(param_1 + 0x94) = 3000;
  *(undefined2 *)(param_1 + 0x7e) = 1000;
  *(undefined2 *)(param_1 + 0x80) = 1000;
  *(undefined2 *)(param_1 + 0x82) = 1000;
  *(undefined4 *)(param_1 + 0x90) = 3000;
  *(undefined4 *)(param_1 + 0x98) = 0;
  *(undefined4 *)(param_1 + 0x8c) = 0;
  *(undefined2 *)(param_1 + 0x88) = 0;
  *(undefined2 *)(param_1 + 100) = 0;
  *(undefined1 *)(param_1 + 0x76) = 0;
  *(undefined4 *)(param_1 + 0x68) = 0;
  Filter_Reset(param_1 + 0x50,param_4);
  return;
}

// ===== 08003e42 Channel_BeginDischarge

/* setup and start power stage in discharge mode */

longlong Channel_BeginDischarge(int param_1,undefined4 param_2,undefined4 param_3)

{
  char *pcVar1;
  undefined4 uVar2;
  uint extraout_r3;
  
  uVar2 = Chem_GetCutoffVoltage(param_2);
  Discharge_Setup(param_1,uVar2);
  pcVar1 = *(char **)(param_1 + 0x44);
  if (*pcVar1 == '\x02') {
    return (ulonglong)extraout_r3 << 0x20;
  }
  PowerStage_SetCommand(pcVar1,2,param_3);
  pcVar1[2] = '\x02';
  *(undefined4 *)(pcVar1 + 0x1c) = param_3;
  return CONCAT44(extraout_r3,1);
}

