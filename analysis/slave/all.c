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


// ===== 08003f4c Chem_GetCurrentStep

/* 4 selectable currents per chemistry */

undefined2 Chem_GetCurrentStep(int param_1,int param_2)

{
  if (9 < param_1) {
    return 0;
  }
  if (param_2 < 4) {
    return *(undefined2 *)(param_1 * 8 + 0x800401c + param_2 * 2);
  }
  return 0;
}


// ===== 08003f6a Chem_GetMaxVoltage

/* 4200,4350,4200,3650,4200,1900,1680,1550,1550,1550 mV */

undefined2 Chem_GetMaxVoltage(int param_1)

{
  if (param_1 < 10) {
    return *(undefined2 *)(&DAT_0800406c + param_1 * 2);
  }
  return 0;
}


// ===== 08003f7c Chem_GetCutoffVoltage

/* 2900,3300,3100,2900,2900,1300,900,900,900,900 mV */

undefined2 Chem_GetCutoffVoltage(int param_1)

{
  if (param_1 < 10) {
    return *(undefined2 *)(&DAT_08004080 + param_1 * 2);
  }
  return 0;
}


// ===== 08003f90 Chem_VoltageToPercent

/* 11-point open-circuit-voltage curves (LiHV, Li-ion, LiFePO4, NiZn, NiMH) */

uint Chem_VoltageToPercent(undefined4 param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  switch(param_1) {
  case 1:
    iVar1 = 0;
    break;
  case 2:
  case 4:
    iVar1 = 1;
    break;
  case 3:
    iVar1 = 2;
    break;
  case 5:
    iVar1 = 3;
    break;
  case 6:
  case 7:
  case 8:
  case 9:
    iVar1 = 4;
    break;
  default:
    goto switchD_08003f98_default;
  }
  if ((ushort)(&DAT_08004094)[iVar1 * 0xb] < param_2) {
    if (param_2 < *(ushort *)(iVar1 * 0x16 + 0x80040a8)) {
      uVar2 = 1;
      while ((uVar2 < 0xb && ((ushort)(&DAT_08004094)[iVar1 * 0xb + uVar2] <= param_2))) {
        uVar2 = uVar2 + 1 & 0xff;
      }
      uVar3 = (uint)(ushort)(&DAT_08004094)[iVar1 * 0xb + (uVar2 - 1)];
      uVar2 = (uVar2 - 1) * 10 +
              ((param_2 - uVar3 & 0xffff) * 10) /
              ((ushort)(&DAT_08004094)[iVar1 * 0xb + uVar2] - uVar3 & 0xffff) & 0xff;
    }
    else {
      uVar2 = 100;
    }
  }
  else {
switchD_08003f98_default:
    uVar2 = 0;
  }
  return uVar2;
}


// ===== 08004104 Filter_Init

/* exponential filter: shift 6, jump threshold 200 */

void Filter_Init(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = 6;
  param_1[1] = 200;
  return;
}


// ===== 08004120 Filter_Reset

void Filter_Reset(undefined4 *param_1)

{
  *param_1 = param_1[2];
  return;
}


// ===== 08004122 Filter_SetThreshold

void Filter_SetThreshold(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  return;
}


// ===== 08004126 Filter_Get

/* accumulator >> shift */

int Filter_Get(int *param_1)

{
  return *param_1 >> (uint)*(byte *)(param_1 + 3);
}


// ===== 08004132 Filter_Update

/* low-pass; reloads on step larger than threshold */

void Filter_Update(int *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = Filter_Get();
  uVar2 = param_2 - iVar1;
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  iVar1 = param_2 << (sbyte)param_1[3];
  if ((uint)param_1[1] < uVar2) {
    param_2 = iVar1;
  }
  else {
    param_2 = param_2 + (*param_1 - (*param_1 >> (sbyte)param_1[3]));
  }
  param_1[2] = iVar1;
  *param_1 = param_2;
  return;
}


// ===== 08004162 Filter_Reset

void Filter_Reset(undefined4 *param_1)

{
  *param_1 = param_1[2];
  return;
}


// ===== 08004168 Filter_GetRaw

undefined4 Filter_GetRaw(undefined4 *param_1)

{
  return *param_1;
}


// ===== 0800416c Filter_Scale

/* 1 << shift */

int Filter_Scale(int param_1)

{
  return 1 << (uint)*(byte *)(param_1 + 0xc);
}


// ===== 08004178 ChemDetect_ctor

undefined4 ChemDetect_ctor(undefined4 param_1)

{
  ChemDetect_Init();
  return param_1;
}


// ===== 08004184 ChemDetect_Init

void ChemDetect_Init(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 5) = 0;
  *(undefined1 *)((int)param_1 + 0x15) = 0;
  *param_1 = 0;
  param_1[3] = 0;
  param_1[4] = 0xe42;
  return;
}


// ===== 08004196 ChemDetect_Decide

/* Li-ion vs LiFePO4 from voltage rise between 3.50 and 3.65 V */

void ChemDetect_Decide(int *param_1)

{
  if ((uint)param_1[3] < (((uint)(*param_1 * (param_1[2] - param_1[1])) >> 1) * 0x66) / 100) {
    *(undefined1 *)(param_1 + 5) = 2;
    return;
  }
  *(undefined1 *)(param_1 + 5) = 1;
  return;
}


// ===== 080041be ChemDetect_Update

/* feed voltage samples during charge, returns 1/2 when decided */

int ChemDetect_Update(int *param_1,uint param_2)

{
  if ((char)param_1[5] == '\0') {
    if (*(char *)((int)param_1 + 0x15) == '\0') {
      if (0xdab < (int)param_2) {
        if ((int)param_2 < 0xe43) {
          param_1[4] = param_2 + 0x96;
          param_1[1] = param_2;
          *(undefined1 *)((int)param_1 + 0x15) = 1;
        }
        else {
          *(undefined1 *)(param_1 + 5) = 1;
        }
      }
    }
    else {
      param_1[3] = (param_2 + param_1[3]) - param_1[1];
      *param_1 = *param_1 + 1;
      if ((uint)param_1[4] <= param_2) {
        param_1[2] = param_2;
        ChemDetect_Decide(param_1);
      }
    }
  }
  return (int)(char)param_1[5];
}


// ===== 08004218 memcpy

/* __aeabi_memcpy */

void memcpy(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  bool bVar10;
  
  while( true ) {
    if (param_3 == 0) {
      return;
    }
    if (((uint)param_2 & 3) == 0) break;
    param_3 = param_3 - 1;
    *(undefined1 *)param_1 = *(undefined1 *)param_2;
    param_2 = (undefined4 *)((int)param_2 + 1);
    param_1 = (undefined4 *)((int)param_1 + 1);
  }
  if (((uint)param_1 & 3) == 0) {
    while (uVar5 = param_3 - 0x10, 0xf < param_3) {
      uVar6 = *param_2;
      uVar7 = param_2[1];
      uVar8 = param_2[2];
      uVar9 = param_2[3];
      param_2 = param_2 + 4;
      *param_1 = uVar6;
      param_1[1] = uVar7;
      param_1[2] = uVar8;
      param_1[3] = uVar9;
      param_1 = param_1 + 4;
      param_3 = uVar5;
    }
    bVar10 = (int)(param_3 << 0x1d) < 0;
    if ((uVar5 & 8) != 0) {
      uVar6 = *param_2;
      uVar7 = param_2[1];
      param_2 = param_2 + 2;
      *param_1 = uVar6;
      param_1[1] = uVar7;
      param_1 = param_1 + 2;
    }
  }
  else {
    while (uVar5 = param_3 - 8, 7 < param_3) {
      uVar6 = *param_2;
      uVar7 = param_2[1];
      param_2 = param_2 + 2;
      puVar3 = param_1 + 1;
      *param_1 = uVar6;
      param_1 = param_1 + 2;
      *puVar3 = uVar7;
      param_3 = uVar5;
    }
    bVar10 = (int)(param_3 << 0x1d) < 0;
  }
  puVar1 = param_1;
  puVar3 = param_2;
  if (bVar10) {
    puVar3 = param_2 + 1;
    puVar1 = param_1 + 1;
    *param_1 = *param_2;
  }
  puVar2 = puVar1;
  puVar4 = puVar3;
  if ((uVar5 & 2) != 0) {
    puVar4 = (undefined4 *)((int)puVar3 + 2);
    puVar2 = (undefined4 *)((int)puVar1 + 2);
    *(undefined2 *)puVar1 = *(undefined2 *)puVar3;
  }
  if ((int)(uVar5 << 0x1f) < 0) {
    *(undefined1 *)puVar2 = *(undefined1 *)puVar4;
  }
  return;
}


// ===== 08004238 __aeabi_memcpy4

void __aeabi_memcpy4(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  while (uVar1 = param_3 - 0x10, 0xf < param_3) {
    uVar6 = *param_2;
    uVar7 = param_2[1];
    uVar8 = param_2[2];
    uVar9 = param_2[3];
    param_2 = param_2 + 4;
    *param_1 = uVar6;
    param_1[1] = uVar7;
    param_1[2] = uVar8;
    param_1[3] = uVar9;
    param_1 = param_1 + 4;
    param_3 = uVar1;
  }
  if ((uVar1 & 8) != 0) {
    uVar6 = *param_2;
    uVar7 = param_2[1];
    param_2 = param_2 + 2;
    *param_1 = uVar6;
    param_1[1] = uVar7;
    param_1 = param_1 + 2;
  }
  puVar2 = param_1;
  puVar4 = param_2;
  if ((int)(param_3 << 0x1d) < 0) {
    puVar4 = param_2 + 1;
    puVar2 = param_1 + 1;
    *param_1 = *param_2;
  }
  puVar3 = puVar2;
  puVar5 = puVar4;
  if ((uVar1 & 2) != 0) {
    puVar5 = (undefined4 *)((int)puVar4 + 2);
    puVar3 = (undefined4 *)((int)puVar2 + 2);
    *(undefined2 *)puVar2 = *(undefined2 *)puVar4;
  }
  if ((int)(param_3 << 0x1f) < 0) {
    *(undefined1 *)puVar3 = *(undefined1 *)puVar5;
  }
  return;
}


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


// ===== 080058f8 DMA_Channel0_IRQHandler

/* ADC block done: accumulate, fast over-current trip */

int DMA_Channel0_IRQHandler(void)

{
  short sVar1;
  byte *pbVar2;
  ushort *puVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  int extraout_r3;
  int iVar7;
  
  iVar7 = *DAT_08005bac;
  dma_interrupt_flag_clear(0,1);
  puVar3 = DAT_08005ba0;
  pbVar2 = DAT_08005b9c;
  if (-1 < iVar7 << 0x1e) {
    return iVar7 << 0x1e;
  }
  if ((*DAT_08005b9c == 6) && (*(short *)(DAT_08005b9c + 2) != 0)) {
    uVar4 = (*(int *)(DAT_08005b9c + 0x1c) * (uint)DAT_08005ba0[2] * 0x2b) / 0xa000;
    *(uint *)(DAT_08005b9c + 0x20) = uVar4;
    if (uVar4 < *(ushort *)(pbVar2 + 2)) {
      sVar1 = *(short *)(pbVar2 + 4);
      *(short *)(pbVar2 + 4) = sVar1 + 1;
      if ((short)(sVar1 + 1) != 0) {
        Out_PF1_Set(0);
        pbVar2[2] = 0;
        pbVar2[3] = 0;
        pbVar2[4] = 0;
        pbVar2[5] = 0;
      }
    }
    else {
      pbVar2[4] = 0;
      pbVar2[5] = 0;
    }
  }
  iVar7 = DAT_08005ba8;
  iVar5 = DAT_08005ba8 + (uint)*pbVar2 * 4;
  *(uint *)(iVar5 + 0x20) = (uint)*puVar3 + *(int *)(iVar5 + 0x20);
  *(uint *)(iVar7 + (uint)*pbVar2 * 4) = (uint)puVar3[1] + *(int *)(iVar7 + (uint)*pbVar2 * 4);
  iVar5 = iVar7 + (uint)*pbVar2 * 4;
  *(uint *)(iVar5 + 0x40) = (uint)puVar3[2] + *(int *)(iVar5 + 0x40);
  *pbVar2 = *pbVar2 + 1;
  if (7 < *pbVar2) {
    *pbVar2 = 0;
    *(int *)(pbVar2 + 0x18) = *(int *)(pbVar2 + 0x18) + 1;
    if (4 < *(uint *)(pbVar2 + 0x18)) {
      for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1) {
        puVar6 = (uint *)(iVar7 + uVar4 * 4);
        puVar6[8] = puVar6[8] / *(uint *)(pbVar2 + 0x18);
        *puVar6 = *puVar6 / *(uint *)(pbVar2 + 0x18);
        puVar6[0x10] = puVar6[0x10] / *(uint *)(pbVar2 + 0x18);
      }
      pbVar2[0x18] = 0;
      pbVar2[0x19] = 0;
      pbVar2[0x1a] = 0;
      pbVar2[0x1b] = 0;
      pbVar2[1] = 1;
    }
  }
  AnalogMux_Select(*pbVar2);
  if (pbVar2[1] == 0) {
    iVar7 = adc_software_trigger_enable(1,extraout_r3);
    return iVar7;
  }
  return extraout_r3;
}


// ===== 08005914 Adc_Init

/* ADC scan with DMA channel 0 (circular) and interrupt */

void Adc_Init(void)

{
  undefined1 *puVar1;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  puVar1 = DAT_08005b9c;
  *DAT_08005b9c = 0;
  AnalogMux_Select(*puVar1);
  rcu_periph_clock_enable(0x511);
  rcu_periph_clock_enable(0x500);
  rcu_periph_clock_enable(0x609);
  rcu_adc_clock_config(3);
  gpio_mode_set(&DAT_48000000,3,0,2);
  gpio_mode_set(&DAT_48000000,3,0,4);
  gpio_mode_set(&DAT_48000000,3,0,8);
  dma_deinit(0);
  local_10 = 0;
  local_1c = DAT_08005ba0;
  local_14 = 0;
  local_18 = 0x400;
  local_c = 3;
  local_28 = DAT_08005ba4;
  local_20 = 1;
  local_24 = 0x100;
  __aeabi_memcpy4(&uStack_4c,&local_28,0x24);
  dma_init(0,uStack_4c,uStack_48,uStack_44);
  dma_circulation_enable(0);
  dma_memory_to_memory_disable(0);
  dma_interrupt_flag_clear(0,1);
  nvic_irq_enable(9,3,0);
  dma_interrupt_enable(0,2);
  dma_channel_enable(0);
  adc_channel_length_config(1,3);
  adc_regular_channel_config(0,1,7);
  adc_regular_channel_config(1,2,7);
  adc_regular_channel_config(2,3,7);
  adc_external_trigger_config(1);
  adc_external_trigger_source_config(1,0xe0000);
  adc_data_alignment_config(0);
  adc_special_function_config(0x100,1);
  adc_enable();
  adc_calibration_enable();
  adc_dma_mode_enable();
  adc_software_trigger_enable(1);
  return;
}


// ===== 08005928 Adc_ChannelVoltage

/* filtered voltage in mV (VREF scaled) */

undefined8 Adc_ChannelVoltage(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  longlong lVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  
  iVar2 = DAT_08005b9c;
  iVar4 = DAT_08005b9c + param_1 * 0x10;
  uVar3 = Filter_GetRaw(iVar4 + 0x24);
  iVar4 = Filter_Scale(iVar4 + 0x24);
  uVar6 = (ulonglong)uVar3 * (ulonglong)*(uint *)(iVar2 + 0x1c);
  lVar1 = (uVar6 & 0xffffffff) * 0x28;
  uVar5 = __aeabi_uldivmod((int)lVar1,
                           (((int)uVar3 >> 0x1f) * *(uint *)(iVar2 + 0x1c) + (int)(uVar6 >> 0x20)) *
                           0x28 + (int)((ulonglong)lVar1 >> 0x20),10,0);
  uVar6 = __aeabi_uldivmod((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),iVar4,iVar4 >> 0x1f);
  uVar3 = (uint)*(ushort *)(DAT_08005bb0 + param_1 * 2 + 4);
  lVar1 = (ulonglong)uVar3 * (uVar6 >> 0xc & 0xffffffff);
  return CONCAT44(param_4,(uint)lVar1 >> 0xe |
                          (uVar3 * (int)((uVar6 >> 0xc) >> 0x20) + (int)((ulonglong)lVar1 >> 0x20))
                          * 0x40000);
}


// ===== 08005990 Adc_ChannelCurrent

/* filtered charge current */

undefined8 Adc_ChannelCurrent(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  longlong lVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  
  iVar2 = DAT_08005b9c;
  iVar4 = DAT_08005b9c + param_1 * 0x10 + 0xa4;
  uVar3 = Filter_GetRaw(iVar4);
  iVar4 = Filter_Scale(iVar4);
  uVar6 = (ulonglong)uVar3 * (ulonglong)*(uint *)(iVar2 + 0x1c);
  lVar1 = (uVar6 & 0xffffffff) * 0x28;
  uVar5 = __aeabi_uldivmod((int)lVar1,
                           (((int)uVar3 >> 0x1f) * *(uint *)(iVar2 + 0x1c) + (int)(uVar6 >> 0x20)) *
                           0x28 + (int)((ulonglong)lVar1 >> 0x20),10,0);
  uVar6 = __aeabi_uldivmod((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),iVar4,iVar4 >> 0x1f);
  uVar3 = (uint)*(ushort *)(DAT_08005bb0 + param_1 * 2 + 4);
  lVar1 = (ulonglong)uVar3 * (uVar6 >> 0xc & 0xffffffff);
  return CONCAT44(param_4,(uint)lVar1 >> 0xe |
                          (uVar3 * (int)((uVar6 >> 0xc) >> 0x20) + (int)((ulonglong)lVar1 >> 0x20))
                          * 0x40000);
}


// ===== 080059f8 Adc_ResetFilters

undefined4 Adc_ResetFilters(void)

{
  undefined4 in_r3;
  uint uVar1;
  int iVar2;
  
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1) {
    iVar2 = DAT_08005b9c + uVar1 * 0x10;
    Filter_Reset(iVar2 + 0x24);
    Filter_Reset(iVar2 + 0xa4);
    Filter_Reset(iVar2 + 0x124);
  }
  return in_r3;
}


// ===== 08005a26 Adc_ChannelDischargeCurrent

/* filtered discharge current minus offset */

undefined8
Adc_ChannelDischargeCurrent(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  longlong lVar1;
  int iVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined8 uVar7;
  ulonglong uVar8;
  
  iVar2 = DAT_08005b9c;
  uVar4 = Filter_Get(DAT_08005b9c + param_1 * 0x10 + 0x124);
  uVar6 = (uint)*(short *)(iVar2 + param_1 * 2 + 8);
  uVar5 = *(uint *)(iVar2 + 0x1c);
  uVar8 = (ulonglong)uVar5 * (ulonglong)(uVar4 - uVar6);
  lVar1 = (uVar8 & 0xffffffff) * 0x62;
  uVar7 = __aeabi_ldivmod((int)lVar1,
                          (uVar5 * ((((int)uVar4 >> 0x1f) - ((int)uVar6 >> 0x1f)) -
                                   (uint)(uVar4 < uVar6)) + (int)(uVar8 >> 0x20)) * 0x62 +
                          (int)((ulonglong)lVar1 >> 0x20),0x1000,0);
  uVar8 = __aeabi_ldivmod((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),100,0);
  uVar4 = (uint)*(ushort *)(DAT_08005bb0 + param_1 * 2 + 0x14);
  lVar1 = (ulonglong)uVar4 * (uVar8 & 0xffffffff);
  sVar3 = __aeabi_ldivmod((int)lVar1,uVar4 * (int)(uVar8 >> 0x20) + (int)((ulonglong)lVar1 >> 0x20),
                          0x4000,0);
  return CONCAT44(param_4,(int)sVar3);
}


// ===== 08005a94 Adc_Process

/* move sums into filters, NTC temperatures, fault check */

void Adc_Process(void)

{
  int iVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  
  iVar1 = DAT_08005bb4;
  for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1) {
    iVar6 = iVar1 + uVar4 * 2;
    puVar7 = (undefined4 *)(DAT_08005ba8 + uVar4 * 4);
    *(short *)(iVar6 + 0x1c) = (short)puVar7[8];
    *(short *)(iVar6 + 0x2c) = (short)*puVar7;
    *(short *)(iVar6 + 8) = (short)puVar7[0x10];
    puVar7[8] = 0;
    *puVar7 = 0;
    puVar7[0x10] = 0;
  }
  adc_software_trigger_enable(1);
  for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1) {
    Filter_Update(DAT_08005b9c + uVar4 * 0x10 + 0x124,*(undefined2 *)(iVar1 + uVar4 * 2 + 0x2c));
  }
  for (uVar4 = 0; iVar6 = DAT_08005b9c, uVar4 < 5; uVar4 = uVar4 + 1) {
    uVar2 = Ntc_AdcToCelsius((char)(*(ushort *)(iVar1 + uVar4 * 2 + 8) >> 4));
    *(undefined1 *)(iVar1 + uVar4) = uVar2;
  }
  *(short *)(iVar1 + 0x18) =
       (short)((*(int *)(DAT_08005b9c + 0x1c) * (uint)*(ushort *)(iVar1 + 0x14) * 0x2b) / 0xa000);
  iVar5 = SelfTest_IsActive();
  if (iVar5 != 0) {
    for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1) {
      iVar5 = iVar6 + uVar4 * 0x10;
      iVar8 = iVar1 + uVar4 * 2;
      Filter_Update(iVar5 + 0x24,*(undefined2 *)(iVar8 + 0x1c));
      Filter_Update(iVar5 + 0xa4,*(undefined2 *)(iVar8 + 0x1c));
    }
    for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1) {
      if ((*(short *)(DAT_08005bb8 + uVar4 * 2) == 0x12c0) &&
         (*(short *)(DAT_08005bbc + uVar4 * 2) == 0)) {
        uVar3 = Filter_Get(iVar6 + uVar4 * 0x10 + 0x124);
        *(undefined2 *)(iVar6 + uVar4 * 2 + 8) = uVar3;
        *(undefined2 *)(iVar1 + uVar4 * 2 + 0x3c) = 0;
      }
      else {
        uVar3 = Adc_ChannelDischargeCurrent(uVar4 & 0xff);
        *(undefined2 *)(iVar1 + uVar4 * 2 + 0x3c) = uVar3;
      }
    }
  }
  return;
}


// ===== 08005bc0 FlashStore_InitOnce

undefined4 FlashStore_InitOnce(undefined4 param_1)

{
  if (*DAT_08005d24 == '\0') {
    *DAT_08005d24 = '\x01';
    Eeprom_Init();
  }
  return param_1;
}


// ===== 08005bc2 FlashStore_BaseInit

void FlashStore_BaseInit(void)

{
  FlashStore_ctor();
  return;
}


// ===== 08005bd0 Settings_StaticInit

/* construct settings store (0x28 bytes) */

undefined4 Settings_StaticInit(void)

{
  Settings_ctor(DAT_08005d18 + 0x28,2,DAT_08005d18,0x28);
  return 1;
}


// ===== 08005be6 Settings_ctor

/* load or write defaults */

undefined8 Settings_ctor(undefined4 *param_1)

{
  int iVar1;
  undefined4 in_stack_00000000;
  
  FlashStore_BaseInit(param_1);
  *param_1 = DAT_08005d1c;
  iVar1 = FlashStore_Load(param_1);
  if (iVar1 == 0) {
    Settings_Defaults(param_1);
    FlashStore_Save(param_1);
  }
  return CONCAT44(in_stack_00000000,param_1);
}


// ===== 08005c14 Settings_Defaults

/* limits 10000 / 1000, channel masks cleared */

void Settings_Defaults(void)

{
  undefined2 *puVar1;
  uint uVar2;
  
  puVar1 = DAT_08005d18;
  *(undefined1 *)(DAT_08005d18 + 1) = 0;
  puVar1[0x12] = 10000;
  puVar1[0x13] = 1000;
  *(undefined1 *)((int)puVar1 + 3) = 0;
  *puVar1 = 0;
  for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1) {
    puVar1[uVar2 + 2] = 0;
    puVar1[uVar2 + 10] = 0;
  }
  return;
}


// ===== 08005c42 Settings_ChannelDisabled

/* bit test in disabled-channel mask */

uint Settings_ChannelDisabled(uint param_1)

{
  return ~-(uint)(((uint)*(byte *)(DAT_08005d18 + 1) & 1 << (param_1 & 0xff)) == 0) >> 0x1f;
}


// ===== 08005c5a Settings_Save

void Settings_Save(void)

{
  FlashStore_Save(DAT_08005d20);
  return;
}


// ===== 08005c5e FlashStore_InitOnce

/* initialise the emulated EEPROM once */

undefined4 FlashStore_InitOnce(undefined4 param_1)

{
  if (*DAT_08005d24 == '\0') {
    *DAT_08005d24 = '\x01';
    Eeprom_Init();
  }
  return param_1;
}


// ===== 08005c76 FlashStore_Write

/* -> Eeprom_Write */

void FlashStore_Write(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  Eeprom_Write(param_2,param_3,param_4);
  return;
}


// ===== 08005c80 FlashStore_Read

/* -> Eeprom_Read */

void FlashStore_Read(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  Eeprom_Read(param_2,param_3,param_4);
  return;
}


// ===== 08005c8a Crc32_Calc

/* hardware CRC unit over bytes (packed big-endian words) */

undefined4 Crc32_Calc(byte *param_1,int param_2)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  rcu_periph_clock_enable(0x506);
  crc_data_register_reset();
  uVar3 = 0;
  uVar4 = 0;
  while (iVar2 = param_2 + -1, param_2 != 0) {
    pbVar1 = param_1 + 1;
    uVar3 = (uint)*param_1 | uVar3 << 8;
    uVar4 = uVar4 + 1;
    param_1 = pbVar1;
    param_2 = iVar2;
    if (3 < uVar4) {
      uVar4 = 0;
      uVar3 = 0;
      crc_single_data_calculate(0);
    }
  }
  if (uVar4 != 0) {
    crc_single_data_calculate(uVar3);
  }
  return *DAT_08008ab4;
}


// ===== 08005cd4 FlashStore_ctor

/* (address, data, size, copies) */

undefined8
FlashStore_ctor(undefined4 *param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  FlashStore_InitOnce();
  *param_1 = DAT_08005d28;
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[2] = param_2;
  param_1[3] = param_3;
  param_1[4] = param_4;
  param_1[5] = param_5;
  if (((param_1[3] != 0) && (param_5 * param_1[4] + param_2 + 4U < 0x100)) && (param_1[5] != 0)) {
    *(undefined1 *)(param_1 + 1) = 1;
  }
  return CONCAT44(param_4,param_1);
}


// ===== 08005d2c FlashStore_Match

/* compare stored copy with RAM image */

undefined8 FlashStore_Match(int param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  int local_20;
  undefined4 local_1c;
  
  pcVar2 = *(char **)(param_1 + 0xc);
  iVar3 = *(int *)(param_1 + 8);
  local_20 = param_3;
  local_1c = param_4;
  FlashStore_Read(param_1,iVar3,&local_20,4);
  iVar3 = iVar3 + 4;
  for (uVar4 = 0; uVar4 < *(uint *)(param_1 + 0x10); uVar4 = uVar4 + 1) {
    FlashStore_Read(param_1,iVar3,&local_1c,1);
    iVar3 = iVar3 + 1;
    if (*pcVar2 != (char)local_1c) break;
    pcVar2 = pcVar2 + 1;
  }
  uVar1 = 0;
  if ((uVar4 == *(uint *)(param_1 + 0x10)) && (local_20 == param_2)) {
    uVar1 = 1;
  }
  return CONCAT44(local_20,uVar1);
}


// ===== 08005d82 FlashStore_Save

/* write all copies with CRC, 3 attempts */

longlong FlashStore_Save(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint local_18;
  
  if (*(char *)(param_1 + 4) == '\0') {
    return (ulonglong)param_4 << 0x20;
  }
  local_18 = param_4;
  local_18 = Crc32_Calc(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10));
  for (iVar1 = 3; iVar1 != 0; iVar1 = iVar1 + -1) {
    iVar2 = *(int *)(param_1 + 8);
    for (uVar3 = 0; uVar3 < *(uint *)(param_1 + 0x14); uVar3 = uVar3 + 1) {
      FlashStore_Write(param_1,iVar2,&local_18,4);
      FlashStore_Write(param_1,iVar2 + 4,*(undefined4 *)(param_1 + 0xc),
                       *(undefined4 *)(param_1 + 0x10));
      iVar2 = *(int *)(param_1 + 0x10) + iVar2 + 4;
    }
    iVar2 = FlashStore_Match(param_1,local_18);
    if (iVar2 != 0) break;
  }
  return CONCAT44(local_18,~-(uint)(iVar1 == 0) >> 0x1f);
}


// ===== 08005de8 FlashStore_Load

/* first copy whose CRC matches */

longlong FlashStore_Load(int *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint local_18 [2];
  
  if ((char)param_1[1] == '\0') {
    return (ulonglong)local_18[0] << 0x20;
  }
  iVar3 = param_1[2];
  for (uVar2 = 0; uVar2 < (uint)param_1[5]; uVar2 = uVar2 + 1) {
    FlashStore_Read(param_1,iVar3,local_18,4);
    FlashStore_Read(param_1,iVar3 + 4,param_1[3],param_1[4]);
    iVar3 = param_1[4] + iVar3 + 4;
    uVar1 = Crc32_Calc(param_1[3]);
    if (local_18[0] == uVar1) break;
  }
  if (param_1[5] != uVar2) {
    (**(code **)(*param_1 + 4))(param_1);
  }
  if (param_1[5] == uVar2) {
    return (ulonglong)local_18[0] << 0x20;
  }
  return CONCAT44(local_18[0],1);
}


// ===== 08005e4c AnalogMux_Select

/* PC13/PC14/PC15 select lines */

void AnalogMux_Select(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_080064c4;
  switch(param_1) {
  case 0:
    DAT_080064c4[4] = 0x2000;
    puVar1[4] = 0x4000;
    puVar1[4] = 0x8000;
    return;
  case 1:
    *DAT_080064c4 = 0x2000;
    puVar1[4] = 0x4000;
    puVar1[4] = 0x8000;
    return;
  case 2:
    DAT_080064c4[4] = 0x2000;
    *puVar1 = 0x4000;
    puVar1[4] = 0x8000;
    return;
  case 3:
    *DAT_080064c4 = 0x2000;
    *puVar1 = 0x4000;
    puVar1[4] = 0x8000;
    return;
  case 4:
    DAT_080064c4[4] = 0x2000;
    puVar1[4] = 0x4000;
    *puVar1 = 0x8000;
    return;
  case 5:
    *DAT_080064c4 = 0x2000;
    puVar1[4] = 0x4000;
    *puVar1 = 0x8000;
    return;
  case 6:
    DAT_080064c4[4] = 0x2000;
    *puVar1 = 0x4000;
    *puVar1 = 0x8000;
    return;
  case 7:
    *DAT_080064c4 = 0x2000;
    *puVar1 = 0x4000;
    *puVar1 = 0x8000;
  }
  return;
}


// ===== 0800608a Out_PA6_Set

/* output PA6 (fan or power-path enable), returns state */

undefined4 Out_PA6_Set(int param_1)

{
  undefined1 uVar1;
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    DAT_080064cc[4] = 0x40;
  }
  else {
    *DAT_080064cc = 0x40;
  }
  uVar1 = gpio_output_bit_get(&DAT_48000000,0x40);
  *DAT_080064d8 = uVar1;
  return unaff_r7;
}


// ===== 080060b0 Out_PF1_Set

/* output PF1 (main power enable), cleared on over-current */

undefined4 Out_PF1_Set(int param_1)

{
  undefined1 uVar1;
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    *DAT_080064d4 = 2;
  }
  else {
    DAT_080064d4[4] = 2;
  }
  uVar1 = gpio_output_bit_get(DAT_080064dc,2);
  *DAT_080064e0 = uVar1;
  return unaff_r7;
}


// ===== 080060d6 Out_PF1_Get

undefined8 Out_PF1_Get(void)

{
  byte bVar1;
  undefined4 unaff_r7;
  
  bVar1 = gpio_output_bit_get(DAT_080064dc,2);
  return CONCAT44(unaff_r7,(uint)bVar1);
}


// ===== 080060e6 Board_GpioInit

void Board_GpioInit(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  rcu_periph_clock_enable(0x511);
  rcu_periph_clock_enable(0x512);
  rcu_periph_clock_enable(0x513);
  rcu_periph_clock_enable(0x516);
  AnalogMux_Select(0);
  puVar1 = DAT_080064cc;
  DAT_080064cc[4] = 0x40;
  puVar1[4] = 0x80;
  puVar2 = DAT_080064d4;
  *DAT_080064d4 = 2;
  *puVar2 = 0x80;
  *puVar2 = 0x40;
  *puVar1 = 0x20;
  *puVar1 = 0x10;
  puVar2 = DAT_080064e4;
  *DAT_080064e4 = 4;
  *puVar2 = 0x1000;
  *puVar2 = 0x200;
  puVar1[4] = 0x8000;
  uVar3 = DAT_080064e8;
  gpio_mode_set(DAT_080064e8,1,0,4);
  gpio_output_options_set(uVar3,0,3,4);
  gpio_mode_set(uVar3,1,0,0x1000);
  gpio_output_options_set(uVar3,0,3,0x1000);
  gpio_mode_set(uVar3,1,0,0x200);
  gpio_output_options_set(uVar3,0,3,0x200);
  gpio_mode_set(&DAT_48000000,1,0,0x8000);
  gpio_output_options_set(&DAT_48000000,0,3,0x8000);
  gpio_mode_set(&DAT_48000000,1,0,0x40);
  gpio_output_options_set(&DAT_48000000,0,3,0x40);
  gpio_mode_set(&DAT_48000000,1,0,0x80);
  gpio_output_options_set(&DAT_48000000,0,3,0x80);
  uVar3 = DAT_080064dc;
  gpio_mode_set(DAT_080064dc,1,0,2);
  gpio_output_options_set(uVar3,0,3,2);
  uVar4 = DAT_080064ec;
  gpio_mode_set(DAT_080064ec,1,0,0x2000);
  gpio_output_options_set(uVar4,0,3,0x2000);
  gpio_mode_set(uVar4,1,0,0x4000);
  gpio_output_options_set(uVar4,0,3,0x4000);
  gpio_mode_set(uVar4,1,0,0x8000);
  gpio_output_options_set(uVar4,0,3,0x8000);
  gpio_mode_set(uVar3,1,0,0x80);
  gpio_output_options_set(uVar3,1,3,0x80);
  gpio_mode_set(uVar3,1,0,0x40);
  gpio_output_options_set(uVar3,1,3,0x40);
  gpio_mode_set(&DAT_48000000,1,0,0x20);
  gpio_output_options_set(&DAT_48000000,1,3,0x20);
  gpio_mode_set(&DAT_48000000,1,0,0x10);
  gpio_output_options_set(&DAT_48000000,1,3,0x10);
  gpio_mode_set(&DAT_48000000,0,2,0x1000);
  gpio_output_options_set(&DAT_48000000,1,3,0x1000);
  return;
}


// ===== 080062f4 Led_SetPattern

/* channel < 8, or 8 = all */

void Led_SetPattern(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  undefined1 *puVar3;
  
  iVar1 = DAT_080064f0;
  if (param_1 < 8) {
    puVar3 = (undefined1 *)(param_1 * 0x14 + DAT_080064f0);
    *puVar3 = 1;
    *(int *)(puVar3 + 4) = param_2;
    *(int *)(puVar3 + 8) = param_2 + 4;
  }
  else {
    for (uVar2 = 0; uVar2 = uVar2 & 0xff, uVar2 < 8; uVar2 = uVar2 + 1) {
      puVar3 = (undefined1 *)(uVar2 * 0x14 + iVar1);
      *puVar3 = 1;
      *(int *)(puVar3 + 4) = param_2;
      *(int *)(puVar3 + 8) = param_2 + 4;
    }
  }
  return;
}


// ===== 08006330 Led_ShowSystemState

void Led_ShowSystemState(undefined4 param_1)

{
  uint uVar1;
  
  switch(param_1) {
  case 0:
    Led_SetPattern(8,&LAB_0800651c);
    return;
  case 1:
    Led_SetPattern(8,&LAB_08006514);
    Led_SetPattern(0,&LAB_08006548);
    return;
  case 2:
    Led_SetPattern(8,&LAB_08006514);
    Led_SetPattern(0,&LAB_08006548);
    Led_SetPattern(1,&LAB_08006548);
    return;
  case 3:
    break;
  case 4:
    Led_SetPattern(8,&LAB_08006540);
    return;
  case 5:
    Led_SetPattern(8,&LAB_0800652c);
    return;
  case 6:
    Led_SetPattern(8,&LAB_08006554);
    return;
  case 7:
    Led_SetPattern(8,&LAB_08006514);
    return;
  default:
    return;
  }
  for (uVar1 = 0; (int)uVar1 < 8; uVar1 = uVar1 + 1) {
    if (((uint)*(byte *)(DAT_080064f4 + 1) & 1 << (uVar1 & 0xff)) == 0) {
      Led_SetPattern(uVar1,&LAB_08006514);
    }
    else {
      Led_SetPattern(uVar1,&LAB_08006548);
    }
  }
  return;
}


// ===== 080063e4 Led_ShowChannelState

void Led_ShowChannelState(undefined4 param_1,int param_2)

{
  if (param_2 == 3) {
    Led_SetPattern(param_1,&LAB_08006548);
    return;
  }
  if (param_2 == 8) {
    Led_SetPattern(param_1,&LAB_08006514);
    return;
  }
  if (param_2 == 9) {
    Led_SetPattern(param_1,&LAB_0800655c);
    return;
  }
  if (param_2 == 10) {
    Led_SetPattern(param_1,&LAB_08006564);
    return;
  }
  if (param_2 == 0xb) {
    Led_SetPattern(param_1,&LAB_0800656c);
    return;
  }
  return;
}


// ===== 08006418 Led_Tick

/* advance blink pattern (called from SysTick) */

int Led_Tick(int param_1,short param_2,undefined4 param_3,int param_4)

{
  byte bVar1;
  undefined1 uVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)(DAT_080064f0 + param_1 * 0x14);
  bVar1 = *pbVar3;
  if (bVar1 == 0) {
    return param_4;
  }
  if (bVar1 == 2) {
    if (*(short *)(pbVar3 + 0x10) != 0) {
      *(short *)(pbVar3 + 0x10) = *(short *)(pbVar3 + 0x10) - param_2;
    }
    if (*(short *)(pbVar3 + 0x10) != 0) {
      return param_4;
    }
    bVar1 = pbVar3[0xc];
    pbVar3[0xc] = bVar1 + 1;
    if ((ushort)(byte)(bVar1 + 1) < **(ushort **)(pbVar3 + 4)) {
      *(undefined2 *)(pbVar3 + 0x10) =
           *(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4 + 2);
      uVar2 = (undefined1)*(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4);
    }
    else if (*(short *)(pbVar3 + 0xe) == 0) {
      uVar2 = 0;
      *pbVar3 = 0;
    }
    else {
      pbVar3[0xc] = 0;
      *(undefined2 *)(pbVar3 + 0x10) = *(undefined2 *)(*(int *)(pbVar3 + 8) + 2);
      uVar2 = (undefined1)*(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4);
    }
  }
  else {
    if (1 < bVar1) {
      *pbVar3 = 0;
      return param_4;
    }
    pbVar3[0xc] = 0;
    *(undefined2 *)(pbVar3 + 0xe) = *(undefined2 *)(*(int *)(pbVar3 + 4) + 2);
    *pbVar3 = 2;
    *(undefined2 *)(pbVar3 + 0x10) =
         *(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4 + 2);
    uVar2 = (undefined1)*(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4);
  }
  *(undefined1 *)(DAT_080064d0 + param_1) = uVar2;
  return param_1;
}


// ===== 080066c0 App_InitChannels

/* 8 power stages, 8 channel objects into the group */

void App_InitChannels(void)

{
  int iVar1;
  undefined4 in_r3;
  int iVar2;
  
  iVar1 = DAT_08006be4;
  PowerStage_Off(DAT_08006be4);
  PowerStage_Off(iVar1 + 0x20);
  PowerStage_Off(iVar1 + 0x40);
  PowerStage_Off(iVar1 + 0x60);
  PowerStage_Off(iVar1 + 0x80);
  PowerStage_Off(iVar1 + 0xa0);
  PowerStage_Off(iVar1 + 0xc0);
  PowerStage_Off(iVar1 + 0xe0);
  iVar2 = iVar1 + 0x880;
  ChannelGroup_Add(iVar2,iVar1 + 0x1c0);
  ChannelGroup_Add(iVar2,iVar1 + 0x298);
  ChannelGroup_Add(iVar2,iVar1 + 0x370);
  ChannelGroup_Add(iVar2,iVar1 + 0x448);
  ChannelGroup_Add(iVar2,iVar1 + 0x520);
  ChannelGroup_Add(iVar2,iVar1 + 0x5f8);
  ChannelGroup_Add(iVar2,iVar1 + 0x6d0);
  ChannelGroup_Add(iVar2,iVar1 + 0x7a8,in_r3);
  return;
}


// ===== 0800676c PowerStage_UpdateAll

void PowerStage_UpdateAll(void)

{
  int iVar1;
  
  iVar1 = DAT_08006be4;
  PowerStage_Update(DAT_08006be4);
  PowerStage_Update(iVar1 + 0x20);
  PowerStage_Update(iVar1 + 0x40);
  PowerStage_Update(iVar1 + 0x60);
  PowerStage_Update(iVar1 + 0x80);
  PowerStage_Update(iVar1 + 0xa0);
  PowerStage_Update(iVar1 + 0xc0);
  PowerStage_Update(iVar1 + 0xe0);
  return;
}


// ===== 080067b4 Channel_FillStatus

/* status record for host reply 0xD5 */

undefined4 Channel_FillStatus(undefined1 *param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  char cVar4;
  
  if (7 < param_2) {
    return 0;
  }
  iVar1 = ChannelGroup_Get(DAT_08006be8,param_2 & 0xff);
  iVar2 = Channel_GetMeter();
  cVar4 = *(char *)(iVar2 + 9);
  if (cVar4 == '\0') {
    cVar4 = *(char *)(iVar1 + 200);
  }
  *param_1 = (char)param_2;
  param_1[1] = *(char *)(iVar2 + 8);
  param_1[2] = cVar4;
  param_1[3] = *(undefined1 *)(iVar2 + 10);
  param_1[4] = *(undefined1 *)(iVar2 + 0x35);
  param_1[5] = *(undefined1 *)(iVar2 + 0x36);
  if (*(char *)(iVar2 + 8) == '\x04') {
    param_1[6] = *(undefined1 *)(iVar1 + 0x60);
  }
  else {
    param_1[6] = *(undefined1 *)(iVar2 + 0x34);
  }
  param_1[7] = (char)*(undefined4 *)(iVar2 + 0xc);
  param_1[8] = (char)((uint)*(undefined4 *)(iVar2 + 0xc) >> 8);
  param_1[9] = (char)*(undefined4 *)(iVar2 + 0x18);
  param_1[10] = (char)((uint)*(undefined4 *)(iVar2 + 0x18) >> 8);
  param_1[0xb] = (char)*(undefined4 *)(iVar2 + 0x18);
  param_1[0xc] = (char)((uint)*(undefined4 *)(iVar2 + 0x18) >> 8);
  uVar3 = *(uint *)(iVar2 + 0x24) / 1000;
  param_1[0xd] = (char)uVar3;
  param_1[0xe] = (char)(uVar3 >> 8);
  param_1[0xf] = (char)*(undefined4 *)(iVar2 + 0x20);
  param_1[0x10] = (char)((uint)*(undefined4 *)(iVar2 + 0x20) >> 8);
  param_1[0x11] = (char)*(undefined4 *)(iVar1 + 0x90);
  param_1[0x12] = (char)((uint)*(undefined4 *)(iVar1 + 0x90) >> 8);
  param_1[0x13] = (char)*(undefined4 *)(iVar1 + 0x98);
  param_1[0x14] = (char)((uint)*(undefined4 *)(iVar1 + 0x98) >> 8);
  param_1[0x15] = (char)*(undefined4 *)(iVar2 + 0x2c);
  param_1[0x16] = (char)((uint)*(undefined4 *)(iVar2 + 0x2c) >> 8);
  param_1[0x17] = (char)*(undefined4 *)(iVar2 + 0x28);
  param_1[0x18] = (char)((uint)*(undefined4 *)(iVar2 + 0x28) >> 8);
  param_1[0x19] = (char)((uint)*(undefined4 *)(iVar2 + 0x28) >> 0x10);
  param_1[0x1a] = (char)((uint)*(undefined4 *)(iVar2 + 0x28) >> 0x18);
  uVar3 = *(uint *)(iVar2 + 0x30) / 1000;
  param_1[0x1b] = (char)uVar3;
  param_1[0x1c] = (char)(uVar3 >> 8);
  param_1[0x1d] = (char)(uVar3 >> 0x10);
  param_1[0x1e] = 0;
  param_1[0x1f] = *(undefined1 *)(DAT_08006bec + 1);
  return 0x20;
}


// ===== 0800689e ChannelGroup_Init

void ChannelGroup_Init(int param_1)

{
  undefined1 *puVar1;
  uint uVar2;
  
  *(byte *)(param_1 + 0x48) = 0;
  *(undefined2 *)(param_1 + 0x4a) = 0;
  *(undefined2 *)(param_1 + 0x4e) = 30000;
  *(undefined1 *)(param_1 + 0x4c) = 0;
  *(undefined2 *)(param_1 + 0x50) = 0;
  for (uVar2 = 0; puVar1 = DAT_08006bf0, (uVar2 & 0xff) < (uint)*(byte *)(param_1 + 0x48);
      uVar2 = (uVar2 & 0xff) + 1) {
    *(undefined1 *)(param_1 + (uVar2 & 0xff) + 0x40) = 7;
  }
  *(undefined1 *)(param_1 + 0x58) = *DAT_08006bf0;
  *(undefined1 *)(param_1 + 0x59) = puVar1[1];
  *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(puVar1 + 4);
  *(undefined2 *)(param_1 + 0x5a) = *(undefined2 *)(puVar1 + 2);
  return;
}


// ===== 080068e4 ChannelGroup_Add

undefined4 ChannelGroup_Add(int param_1,undefined4 param_2)

{
  if (*(byte *)(param_1 + 0x48) < 8) {
    *(undefined4 *)(param_1 + (uint)*(byte *)(param_1 + 0x48) * 4) = param_2;
    *(char *)(param_1 + 0x48) = *(char *)(param_1 + 0x48) + '\x01';
    return 1;
  }
  return 0;
}


// ===== 08006902 ChannelGroup_Get

undefined4 ChannelGroup_Get(int param_1,uint param_2)

{
  if (param_2 < *(byte *)(param_1 + 0x48)) {
    return *(undefined4 *)(param_1 + param_2 * 4);
  }
  return 0;
}


// ===== 08006916 ChannelGroup_UpdateIndicators

/* per-channel state summary for LEDs */

undefined8 ChannelGroup_UpdateIndicators(int param_1)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  uint uVar6;
  undefined8 local_20;
  
  uVar4 = 0;
  for (uVar6 = 0; pbVar5 = (byte *)(param_1 + 0x48), uVar6 < *pbVar5; uVar6 = uVar6 + 1 & 0xff) {
    iVar3 = Channel_GetMeter(*(undefined4 *)(param_1 + uVar6 * 4));
    cVar1 = *(char *)(iVar3 + 8);
    Channel_GetMeter(*(undefined4 *)(param_1 + uVar6 * 4));
    Channel_GetMeter(*(undefined4 *)(param_1 + uVar6 * 4));
    Channel_GetFlags(*(undefined4 *)(param_1 + uVar6 * 4));
    if (cVar1 < '\x03') {
      if (((uint)*(byte *)(DAT_08006bec + 1) & 1 << uVar6) == 0) {
        *(undefined1 *)((int)&local_20 + uVar6) = 8;
        uVar4 = uVar4 + 1 & 0xff;
      }
      else {
        *(undefined1 *)((int)&local_20 + uVar6) = 3;
      }
    }
    else if ((((cVar1 == '\x04') || (cVar1 == '\x06')) || (cVar1 == '\b')) ||
            (((cVar1 == '\n' || (cVar1 == '\f')) || ((cVar1 == '\x0e' || (cVar1 == '\x10')))))) {
      *(undefined1 *)((int)&local_20 + uVar6) = 10;
    }
    else {
      *(undefined1 *)((int)&local_20 + uVar6) = 9;
    }
  }
  bVar2 = false;
  for (uVar6 = 0; uVar6 < *pbVar5; uVar6 = uVar6 + 1 & 0xff) {
    if (*(char *)((int)&local_20 + uVar6) != *(char *)(param_1 + uVar6 + 0x40)) {
      bVar2 = true;
    }
    *(char *)(param_1 + uVar6 + 0x40) = *(char *)((int)&local_20 + uVar6);
  }
  if (uVar4 == *pbVar5) {
    if (*(char *)(param_1 + 0x4c) == '\0') {
      *(undefined1 *)(param_1 + 0x4c) = 1;
      *DAT_08006bf4 = 7;
      Led_ShowSystemState();
      return local_20;
    }
  }
  else if (bVar2) {
    *(undefined1 *)(param_1 + 0x4c) = 0;
    for (uVar4 = 0; (uVar4 & 0xff) < (uint)*pbVar5; uVar4 = uVar4 + 1) {
      uVar4 = uVar4 & 0xff;
      Led_ShowChannelState(uVar4,(int)*(char *)(param_1 + uVar4 + 0x40));
    }
  }
  return local_20;
}


// ===== 08006a08 ChannelGroup_Process100ms

/* apply host mode/budget, share power between channels */

void ChannelGroup_Process100ms(int param_1,undefined4 param_2)

{
  char *pcVar1;
  undefined2 uVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int local_30;
  uint local_2c;
  
  pcVar1 = DAT_08006bf0;
  uVar8 = 0;
  local_2c = 0;
  uVar9 = 0;
  pbVar4 = (byte *)(param_1 + 0x48);
  if ((*(char *)(param_1 + 0x58) == *DAT_08006bf0) && (*(char *)(param_1 + 0x59) == DAT_08006bf0[1])
     ) {
    if (*(short *)(param_1 + 0x5c) != *(short *)(DAT_08006bf0 + 4)) {
      for (uVar6 = 0; (uVar6 & 0xff) < (uint)*pbVar4; uVar6 = (uVar6 & 0xff) + 1) {
        Channel_SetCurrentLimit
                  (*(undefined4 *)(param_1 + (uVar6 & 0xff) * 4),*(undefined2 *)(pcVar1 + 4));
      }
    }
  }
  else {
    for (uVar6 = 0; (uVar6 & 0xff) < (uint)*pbVar4; uVar6 = (uVar6 & 0xff) + 1) {
      Channel_Abort(*(undefined4 *)(param_1 + (uVar6 & 0xff) * 4));
    }
  }
  *(char *)(param_1 + 0x58) = *pcVar1;
  *(char *)(param_1 + 0x59) = pcVar1[1];
  *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(pcVar1 + 4);
  uVar2 = *(undefined2 *)(pcVar1 + 2);
  *(undefined2 *)(param_1 + 0x5a) = uVar2;
  *(undefined2 *)(param_1 + 0x4e) = uVar2;
  iVar5 = 0;
  uVar7 = 0;
  uVar6 = 0;
  for (uVar10 = 0; (uVar10 & 0xff) < (uint)*pbVar4; uVar10 = (uVar10 & 0xff) + 1) {
    Channel_ReadMeasurements(*(undefined4 *)(param_1 + (uVar10 & 0xff) * 4));
  }
  for (uVar10 = 0; uVar10 < *pbVar4; uVar10 = uVar10 + 1 & 0xff) {
    Channel_Process(*(undefined4 *)(param_1 + uVar10 * 4),param_2);
    local_30 = param_1 + uVar10 * 2;
    uVar2 = Channel_InputPowerFromOutput(*(undefined4 *)(param_1 + uVar10 * 4));
    *(undefined2 *)(local_30 + 0x20) = uVar2;
    uVar2 = Channel_InputPowerEstimate(*(undefined4 *)(param_1 + uVar10 * 4));
    *(undefined2 *)(local_30 + 0x30) = uVar2;
    uVar6 = *(ushort *)(local_30 + 0x30) + uVar6;
    iVar3 = (int)*(short *)(local_30 + 0x20);
    if (iVar3 < 1) {
      if (iVar3 < 0) {
        uVar7 = uVar7 - iVar3;
        local_2c = local_2c + 1 & 0xff;
      }
    }
    else {
      iVar5 = iVar3 + iVar5;
    }
    if (*(ushort *)(local_30 + 0x30) != 0) {
      uVar8 = uVar8 + 1 & 0xff;
    }
    iVar3 = ChannelGroup_Get(param_1,uVar10);
    iVar3 = PowerStage_BatteryState(*(undefined4 *)(iVar3 + 0x44));
    if (iVar3 != 4) {
      uVar9 = 1 << uVar10 & 0xffU | uVar9;
    }
  }
  *(char *)(param_1 + 0x56) = (char)uVar9;
  *(short *)(param_1 + 0x52) = (short)iVar5;
  *(short *)(param_1 + 0x54) = (short)uVar7;
  uVar9 = (uint)*(ushort *)(param_1 + 0x4e);
  uVar10 = (uint)*(ushort *)(param_1 + 0x50);
  if ((uVar10 != 0) && (uVar10 < uVar9)) {
    uVar9 = uVar10;
  }
  if (uVar6 < uVar9 - 300) {
    for (uVar8 = 0; uVar8 < *pbVar4; uVar8 = uVar8 + 1 & 0xff) {
      if (*(short *)(param_1 + uVar8 * 2 + 0x30) != 0) {
        Channel_SetPowerBudget(*(undefined4 *)(param_1 + uVar8 * 4));
      }
    }
  }
  else {
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    for (uVar6 = 0; uVar6 < *pbVar4; uVar6 = uVar6 + 1 & 0xff) {
      if (*(short *)(param_1 + uVar6 * 2 + 0x30) != 0) {
        Channel_SetPowerBudget(*(undefined4 *)(param_1 + uVar6 * 4),(uVar9 - 300) / uVar8);
      }
    }
  }
  if (12000 < uVar7) {
    for (uVar8 = 0; uVar8 < *pbVar4; uVar8 = uVar8 + 1 & 0xff) {
      if (*(short *)(param_1 + uVar8 * 2 + 0x20) < 0) {
        Channel_SetTargetPower(*(undefined4 *)(param_1 + uVar8 * 4),uVar7 / local_2c);
      }
    }
  }
  ChannelGroup_UpdateIndicators(param_1,local_30,local_2c,param_2);
  return;
}


// ===== 08006bf8 ChannelGroup_ResetPower

void ChannelGroup_ResetPower(int param_1)

{
  uint uVar1;
  
  *(short *)(param_1 + 0x50) = (short)(((*(ushort *)(param_1 + 0x52) + 300) * 0x5f) / 100);
  for (uVar1 = 0; uVar1 < *(byte *)(param_1 + 0x48); uVar1 = uVar1 + 1 & 0xff) {
    *(undefined1 *)(param_1 + uVar1 + 0x40) = 7;
    Channel_SetPowerBudget(*(undefined4 *)(param_1 + uVar1 * 4),0);
  }
  return;
}


// ===== 08006c34 memcmp

uint memcmp(uint *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint in_r12;
  uint uVar4;
  bool bVar5;
  
  uVar1 = 0;
  while (((uint)param_1 & 3) != 0) {
    bVar5 = param_3 != 0;
    param_3 = param_3 - 1;
    uVar2 = param_3;
    if (bVar5) {
      in_r12 = (uint)(byte)*param_2;
      uVar1 = (byte)*param_1 - in_r12;
      uVar2 = uVar1;
      param_2 = (uint *)((int)param_2 + 1);
      param_1 = (uint *)((int)param_1 + 1);
    }
    if (uVar2 != 0) {
      return uVar1;
    }
  }
  do {
    uVar2 = param_3;
    param_3 = uVar2 - 4;
    bVar5 = param_3 == 0;
    if (3 < uVar2) {
      uVar1 = *param_1;
      in_r12 = *param_2;
      bVar5 = uVar1 == in_r12;
      param_2 = param_2 + 1;
      param_1 = param_1 + 1;
    }
  } while (bVar5);
  if (param_3 < 0xfffffffc) {
    uVar1 = uVar1 << 0x18 | (uVar1 >> 8 & 0xff) << 0x10 | (uVar1 >> 0x10 & 0xff) << 8 |
            uVar1 >> 0x18;
    uVar4 = in_r12 << 0x18 | (in_r12 >> 8 & 0xff) << 0x10 | (in_r12 >> 0x10 & 0xff) << 8 |
            in_r12 >> 0x18;
    uVar2 = uVar1 - uVar4;
    bVar5 = uVar2 != 0;
    if (uVar1 < uVar4) {
      uVar2 = 0xffffffff;
    }
    if (uVar1 >= uVar4 && bVar5) {
      uVar2 = 1;
    }
    return uVar2;
  }
  do {
    uVar3 = uVar2;
    uVar4 = uVar3 - 1;
    if (uVar3 != 0) {
      uVar1 = (uint)(byte)*param_1 - (uint)(byte)*param_2;
      uVar4 = uVar1;
      param_2 = (uint *)((int)param_2 + 1);
      param_1 = (uint *)((int)param_1 + 1);
    }
    uVar2 = uVar3 - 1;
  } while (uVar4 == 0);
  if (uVar3 == 0) {
    uVar1 = 0;
  }
  return uVar1;
}


// ===== 08006c98 gpio_mode_set

void gpio_mode_set(uint *param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar4 = *param_1;
  uVar1 = param_1[3];
  for (uVar2 = 0; uVar2 < 0x10; uVar2 = uVar2 + 1) {
    if ((int)((param_4 >> (uVar2 & 0xff)) << 0x1f) < 0) {
      uVar3 = uVar2 << 1;
      uVar5 = ~(3 << (uVar3 & 0xff));
      uVar4 = param_2 << (uVar3 & 0xff) | uVar5 & uVar4;
      uVar1 = uVar5 & uVar1 | param_3 << (uVar3 & 0xff);
    }
  }
  *param_1 = uVar4;
  param_1[3] = uVar1;
  return;
}


// ===== 08006ce6 gpio_output_options_set

void gpio_output_options_set(int param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  
  puVar2 = (uint *)(param_1 + 4);
  if (param_2 == 1) {
    *puVar2 = *puVar2 | param_4;
  }
  else {
    *puVar2 = *puVar2 & ~param_4;
  }
  uVar1 = *(uint *)(param_1 + 8);
  for (uVar3 = 0; uVar3 < 0x10; uVar3 = uVar3 + 1) {
    if ((int)((param_4 >> (uVar3 & 0xff)) << 0x1f) < 0) {
      uVar1 = uVar1 & ~(3 << (uVar3 << 1 & 0xff)) | param_3 << (uVar3 << 1 & 0xff);
    }
  }
  *(uint *)(param_1 + 8) = uVar1;
  return;
}


// ===== 08006d24 gpio_output_bit_get

byte gpio_output_bit_get(int param_1,uint param_2)

{
  return (byte)~(byte)(-(uint)((*(uint *)(param_1 + 0x14) & param_2) == 0) >> 0x18) >> 7;
}


// ===== 08006d36 gpio_af_set

void gpio_af_set(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar1 = *(uint *)(param_1 + 0x20);
  uVar2 = *(uint *)(param_1 + 0x24);
  for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1) {
    if ((int)((param_3 >> (uVar3 & 0xff)) << 0x1f) < 0) {
      uVar1 = uVar1 & ~(0xf << (uVar3 << 2 & 0xff)) | param_2 << (uVar3 << 2 & 0xff);
    }
  }
  for (uVar3 = 8; uVar3 < 0x10; uVar3 = uVar3 + 1) {
    if ((int)((param_3 >> (uVar3 & 0xff)) << 0x1f) < 0) {
      uVar4 = (uVar3 - 8) * 4;
      uVar2 = uVar2 & ~(0xf << (uVar4 & 0xff)) | param_2 << (uVar4 & 0xff);
    }
  }
  *(uint *)(param_1 + 0x20) = uVar1;
  *(uint *)(param_1 + 0x24) = uVar2;
  return;
}


// ===== 08006d9c timer_deinit

void timer_deinit(int param_1)

{
  uint uVar1;
  uint *puVar2;
  
  if (param_1 == 0x40000000) {
    rcu_periph_reset_enable(0x400);
    uVar1 = 0x400;
  }
  else if (param_1 == DAT_08007234) {
    rcu_periph_reset_enable(0x401);
    uVar1 = 0x401;
  }
  else if (param_1 == DAT_08007238) {
    rcu_periph_reset_enable(0x404);
    uVar1 = 0x404;
  }
  else if (param_1 == DAT_0800723c) {
    rcu_periph_reset_enable(0x408);
    uVar1 = 0x408;
  }
  else if (param_1 == DAT_08007240) {
    rcu_periph_reset_enable(0x30b);
    uVar1 = 0x30b;
  }
  else if (param_1 == DAT_08007244) {
    rcu_periph_reset_enable(0x310);
    uVar1 = 0x310;
  }
  else if (param_1 == DAT_08007248) {
    rcu_periph_reset_enable(0x311);
    uVar1 = 0x311;
  }
  else {
    if (param_1 != DAT_0800724c) {
      return;
    }
    rcu_periph_reset_enable(0x312);
    uVar1 = 0x312;
  }
  puVar2 = (uint *)((int)&DAT_40021000 + (uVar1 >> 6));
  *puVar2 = *puVar2 & ~(1 << (uVar1 & 0x1f));
  return;
}


// ===== 08006e7e timer_init

void timer_init(uint *param_1,ushort *param_2)

{
  uint *puVar1;
  
  param_1[10] = (uint)*param_2;
  puVar1 = DAT_08007240;
  if (((param_1 == DAT_08007240) || (param_1 == (uint *)&DAT_40000000)) || (param_1 == DAT_08007234)
     ) {
    *param_1 = *param_1 & 0xffffffef;
    *param_1 = *param_1 | (uint)param_2[1];
    *param_1 = *param_1 | (uint)param_2[2];
  }
  else {
    *param_1 = *param_1 & 0xffffffef;
    *param_1 = *param_1 | (uint)param_2[2];
  }
  param_1[0xb] = *(uint *)(param_2 + 4);
  if (param_1 != DAT_08007238) {
    *param_1 = *param_1 & 0xfffffcff;
    *param_1 = *param_1 | (uint)param_2[6];
  }
  if (((param_1 == puVar1) || (param_1 == DAT_08007244)) ||
     ((param_1 == DAT_08007248 || (param_1 == DAT_0800724c)))) {
    param_1[0xc] = (uint)(byte)param_2[7];
  }
  param_1[5] = param_1[5];
  return;
}


// ===== 08006f1a timer_enable

void timer_enable(uint *param_1)

{
  *param_1 = *param_1 | 1;
  return;
}


// ===== 08006f24 timer_auto_reload_shadow_enable

void timer_auto_reload_shadow_enable(uint *param_1)

{
  *param_1 = *param_1 | 0x80;
  return;
}


// ===== 08006f2e timer_primary_output_config

void timer_primary_output_config(int param_1,int param_2)

{
  uint *puVar1;
  
  puVar1 = (uint *)(param_1 + 0x44);
  if (param_2 == 0) {
    *puVar1 = *puVar1 & 0xffff7fff;
    return;
  }
  *puVar1 = *puVar1 | 0x8000;
  return;
}


// ===== 08006f48 timer_channel_output_config

void timer_channel_output_config(int param_1,undefined4 param_2,ushort *param_3)

{
  uint *puVar1;
  
  switch(param_2) {
  case 0:
    puVar1 = (uint *)(param_1 + 0x20);
    *puVar1 = *puVar1 & 0xfffffffe;
    *puVar1 = *puVar1 | (uint)*param_3;
    *puVar1 = *puVar1 & 0xfffffffd;
    *puVar1 = *puVar1 | (uint)param_3[2];
    if ((((param_1 == DAT_08007240) || (param_1 == DAT_08007244)) || (param_1 == DAT_08007248)) ||
       (param_1 == DAT_0800724c)) {
      *puVar1 = *puVar1 & 0xfffffffb;
      *puVar1 = *puVar1 | (uint)param_3[1];
      *puVar1 = *puVar1 & 0xfffffff7;
      *puVar1 = *puVar1 | (uint)param_3[3];
      puVar1 = (uint *)(param_1 + 4);
      *puVar1 = *puVar1 & 0xfffffeff;
      *puVar1 = *puVar1 | (uint)param_3[4];
      *puVar1 = *puVar1 & 0xfffffdff;
      *puVar1 = *puVar1 | (uint)param_3[5];
    }
    break;
  case 1:
    puVar1 = (uint *)(param_1 + 0x20);
    *puVar1 = *puVar1 & 0xffffffef;
    *puVar1 = *puVar1 | (uint)*param_3 << 4;
    *puVar1 = *puVar1 & 0xffffffdf;
    *puVar1 = *puVar1 | (uint)param_3[2] << 4;
    puVar1 = DAT_08007250;
    if (param_1 == DAT_08007240) {
      DAT_08007250[7] = DAT_08007250[7] & 0xffffffbf;
      puVar1[7] = puVar1[7] | (uint)param_3[1] << 4;
      puVar1[7] = puVar1[7] & 0xffffff7f;
      puVar1[7] = puVar1[7] | (uint)param_3[3] << 4;
      *puVar1 = *puVar1 & 0xfffffbff;
      *puVar1 = *puVar1 | (uint)param_3[4] << 2;
      *puVar1 = *puVar1 & 0xfffff7ff;
      *puVar1 = *puVar1 | (uint)param_3[5] << 2;
    }
    break;
  case 2:
    puVar1 = (uint *)(param_1 + 0x20);
    *puVar1 = *puVar1 & 0xfffffeff;
    *puVar1 = *puVar1 | (uint)*param_3 << 8;
    *puVar1 = *puVar1 & 0xfffffdff;
    *puVar1 = *puVar1 | (uint)param_3[2] << 8;
    puVar1 = DAT_08007250;
    if (param_1 == DAT_08007240) {
      DAT_08007250[7] = DAT_08007250[7] & 0xfffffbff;
      puVar1[7] = puVar1[7] | (uint)param_3[1] << 8;
      puVar1[7] = puVar1[7] & 0xfffff7ff;
      puVar1[7] = puVar1[7] | (uint)param_3[3] << 8;
      *puVar1 = *puVar1 & 0xffffefff;
      *puVar1 = *puVar1 | (uint)param_3[4] << 4;
      *puVar1 = *puVar1 & 0xffffdfff;
      *puVar1 = *puVar1 | (uint)param_3[5] << 4;
    }
    break;
  case 3:
    puVar1 = (uint *)(param_1 + 0x20);
    *puVar1 = *puVar1 & 0xffffefff;
    *puVar1 = *puVar1 | (uint)*param_3 << 0xc;
    *puVar1 = *puVar1 & 0xffffdfff;
    *puVar1 = *puVar1 | (uint)param_3[2] << 0xc;
    puVar1 = DAT_08007250;
    if (param_1 == DAT_08007240) {
      *DAT_08007250 = *DAT_08007250 & 0xffffbfff;
      *puVar1 = *puVar1 | (uint)param_3[4] << 6;
    }
    break;
  default:
    return;
  }
  return;
}


// ===== 08007138 timer_channel_output_mode_config

void timer_channel_output_mode_config(int param_1,undefined4 param_2,uint param_3)

{
  uint *puVar1;
  
  switch(param_2) {
  case 0:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xffffff8f;
    *puVar1 = *puVar1 | param_3;
    return;
  case 1:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xffff8fff;
    *puVar1 = *puVar1 | param_3 << 8;
    return;
  case 2:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xffffff8f;
    *puVar1 = *puVar1 | param_3;
    return;
  case 3:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xffff8fff;
    *puVar1 = *puVar1 | param_3 << 8;
  }
  return;
}


// ===== 08007194 Pwm_SetPulse

/* set CHxCV and PWM mode 0 for channel */

void Pwm_SetPulse(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  
  switch(param_2) {
  case 0:
    *(undefined4 *)(param_1 + 0x34) = param_3;
    break;
  case 1:
    *(undefined4 *)(param_1 + 0x38) = param_3;
    break;
  case 2:
    *(undefined4 *)(param_1 + 0x3c) = param_3;
    break;
  case 3:
    *(undefined4 *)(param_1 + 0x40) = param_3;
  }
  timer_channel_output_mode_config(param_1,param_2,0x60,param_4,param_4);
  switch(param_2) {
  case 0:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xfffffff7;
    *puVar1 = *puVar1;
    return;
  case 1:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xfffff7ff;
    *puVar1 = *puVar1;
    return;
  case 2:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xfffffff7;
    *puVar1 = *puVar1;
    return;
  case 3:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xfffff7ff;
    *puVar1 = *puVar1;
  }
  return;
}


// ===== 080071d8 timer_channel_output_shadow_config

void timer_channel_output_shadow_config(int param_1,undefined4 param_2,uint param_3)

{
  uint *puVar1;
  
  switch(param_2) {
  case 0:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xfffffff7;
    *puVar1 = *puVar1 | param_3;
    return;
  case 1:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xfffff7ff;
    *puVar1 = *puVar1 | param_3 << 8;
    return;
  case 2:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xfffffff7;
    *puVar1 = *puVar1 | param_3;
    return;
  case 3:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xfffff7ff;
    *puVar1 = *puVar1 | param_3 << 8;
  }
  return;
}


// ===== 08007254 rcu_periph_clock_enable

void rcu_periph_clock_enable(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)((int)&DAT_40021000 + (param_1 >> 6));
  *puVar1 = 1 << (param_1 & 0x1f) | *puVar1;
  return;
}


// ===== 08007270 rcu_periph_reset_enable

void rcu_periph_reset_enable(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)((int)&DAT_40021000 + (param_1 >> 6));
  *puVar1 = 1 << (param_1 & 0x1f) | *puVar1;
  return;
}


// ===== 080072ac rcu_adc_clock_config

void rcu_adc_clock_config(undefined4 param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_080075ac;
  *DAT_080075ac = *DAT_080075ac & 0xffff3fff;
  puVar1[0xb] = puVar1[0xb] & 0xfffffeff;
  switch(param_1) {
  case 0:
    puVar1[0xb] = puVar1[0xb] & 0xfffffeff;
    return;
  case 1:
    *puVar1 = *puVar1;
    puVar1[0xb] = puVar1[0xb] | 0x100;
    return;
  case 2:
    *puVar1 = *puVar1 | 0x4000;
    puVar1[0xb] = puVar1[0xb] | 0x100;
    return;
  case 3:
    *puVar1 = *puVar1 | 0x8000;
    puVar1[0xb] = puVar1[0xb] | 0x100;
    return;
  case 4:
    *puVar1 = *puVar1 | 0xc000;
    puVar1[0xb] = puVar1[0xb] | 0x100;
  }
  return;
}


// ===== 0800731c rcu_flag_get

byte rcu_flag_get(uint param_1)

{
  return (byte)~(byte)(-(uint)((*(uint *)((int)&DAT_40021000 + (param_1 >> 6)) >> (param_1 & 0x1f) &
                               1) == 0) >> 0x18) >> 7;
}


// ===== 0800733e rcu_osci_stab_wait

undefined8 rcu_osci_stab_wait(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = 0;
  uVar3 = 0;
  iVar1 = 0;
  if (param_1 == 0) {
    for (; (iVar1 == 0 && (iVar2 != 0x500)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(1);
    }
    iVar1 = rcu_flag_get(1);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0x10) {
    for (; (iVar1 == 0 && (iVar2 != 0x800)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0x11);
    }
    iVar1 = rcu_flag_get(0x11);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0x18) {
    for (; (iVar1 == 0 && (iVar2 != DAT_080075b0)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0x19);
    }
    iVar1 = rcu_flag_get(0x19);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0x800) {
    for (; (iVar1 == 0 && (iVar2 != 0x3ffffff)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0x801);
    }
    iVar1 = rcu_flag_get(0x801);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0x900) {
    for (; (iVar1 == 0 && (iVar2 != DAT_080075b0)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0x901);
    }
    iVar1 = rcu_flag_get(0x901);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0xd00) {
    for (; (iVar1 == 0 && (iVar2 != DAT_080075b0)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0xd01);
    }
    iVar1 = rcu_flag_get(0xd01);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  return CONCAT44(param_4,uVar3);
}


// ===== 08007438 rcu_osci_on

void rcu_osci_on(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)((int)&DAT_40021000 + (param_1 >> 6));
  *puVar1 = 1 << (param_1 & 0x1f) | *puVar1;
  return;
}


// ===== 08007454 rcu_clock_freq_get

uint rcu_clock_freq_get(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  sbyte asStack_28 [20];
  
  uVar4 = 0;
  __aeabi_memcpy4(asStack_28,&DAT_080075c0,0x10);
  local_30 = DAT_080075d0;
  uStack_2c = DAT_080075d4;
  local_38 = DAT_080075d8;
  uStack_34 = DAT_080075dc;
  if ((*DAT_080075ac & 0xf) >> 2 == 2) {
    uVar1 = (*DAT_080075ac & 0x3fffff) >> 0x12;
    if ((int)(*DAT_080075ac << 4) < 0) {
      iVar2 = uVar1 + 0x11;
    }
    else {
      iVar2 = uVar1 + 2;
    }
    if ((int)(*DAT_080075ac << 0xf) < 0) {
      uVar1 = (DAT_080075b4 / ((DAT_080075ac[10] & 0xf) + 1)) * iVar2;
    }
    else {
      uVar1 = DAT_080075b8 * iVar2;
    }
  }
  else {
    uVar1 = DAT_080075b4;
  }
  uVar3 = uVar1 >> asStack_28[(*DAT_080075ac & 0xff) >> 4];
  uVar6 = uVar3 >> asStack_28[((*DAT_080075ac & 0x3fff) >> 0xb) - 0x10];
  uVar5 = 0;
  switch(param_1) {
  case 0:
    uVar5 = uVar1;
    break;
  case 1:
    uVar5 = uVar3;
    break;
  case 2:
    uVar5 = uVar3 >> asStack_28[((*DAT_080075ac & 0x7ff) >> 8) - 8];
    break;
  case 3:
    uVar5 = uVar6;
    break;
  case 4:
    if ((int)(DAT_080075ac[0xb] << 0x17) < 0) {
      switch((*DAT_080075ac & 0xffff) >> 0xe) {
      case 0:
        uVar4 = uVar6 >> 1;
        break;
      case 1:
        uVar4 = uVar6 >> 2;
        break;
      case 2:
        uVar4 = uVar6 / 6;
        break;
      case 3:
        uVar4 = uVar6 >> 3;
      }
    }
    else {
      uVar4 = DAT_080075bc;
    }
    uVar5 = uVar4;
    break;
  case 5:
    if ((int)(DAT_080075ac[0xb] << 0x19) < 0) {
      uVar5 = 0x8000;
    }
    else {
      uVar5 = 0x8012;
    }
    break;
  case 6:
    if ((DAT_080075ac[0xb] & 3) == 0) {
      uVar1 = uVar6;
    }
    else if ((DAT_080075ac[0xb] & 3) == 1) {
    }
    else if ((DAT_080075ac[0xb] & 3) == 2) {
      uVar1 = 0x8000;
    }
    else {
      uVar1 = 0;
      if ((DAT_080075ac[0xb] & 3) == 3) {
        uVar1 = DAT_080075b4;
      }
    }
    uVar5 = uVar1;
  }
  return uVar5;
}


// ===== 080075e0 dma_deinit

void dma_deinit(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(DAT_08007730 + param_1 * 0x14);
  *puVar1 = *puVar1 & 0xfffffffe;
  *puVar1 = 0;
  *(undefined4 *)(DAT_08007734 + param_1 * 0x14) = 0;
  *(undefined4 *)(DAT_08007738 + param_1 * 0x14) = 0;
  *(undefined4 *)(DAT_0800773c + param_1 * 0x14) = 0;
  *DAT_08007740 = 0xf << ((param_1 & 0x3f) << 2) | *DAT_08007740;
  return;
}


// ===== 08007622 dma_init

void dma_init(int param_1,undefined4 param_2,uint param_3,int param_4,undefined4 param_5,
             uint param_6,int param_7,int param_8,undefined4 param_9,uint param_10)

{
  uint *puVar1;
  
  param_1 = param_1 * 0x14;
  *(undefined4 *)(DAT_08007738 + param_1) = param_2;
  *(undefined4 *)(DAT_0800773c + param_1) = param_5;
  *(undefined4 *)(DAT_08007734 + param_1) = param_9;
  puVar1 = (uint *)(DAT_08007730 + param_1);
  *puVar1 = *puVar1 & 0xffffc0ff | param_3 | param_6 | param_10;
  if (param_4 == 0) {
    *puVar1 = *puVar1 | 0x40;
  }
  else {
    *puVar1 = *puVar1 & 0xffffffbf;
  }
  if (param_7 == 0) {
    *puVar1 = *puVar1 | 0x80;
  }
  else {
    *puVar1 = *puVar1 & 0xffffff7f;
  }
  if (param_8 == 0) {
    *puVar1 = *puVar1 & 0xffffffef;
  }
  else {
    *puVar1 = *puVar1 | 0x10;
  }
  return;
}


// ===== 080076a6 dma_circulation_enable

void dma_circulation_enable(int param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(DAT_08007730 + param_1 * 0x14);
  *puVar1 = *puVar1 | 0x20;
  return;
}


// ===== 080076ba dma_circulation_disable

void dma_circulation_disable(int param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(DAT_08007730 + param_1 * 0x14);
  *puVar1 = *puVar1 & 0xffffffdf;
  return;
}


// ===== 080076d0 dma_memory_to_memory_disable

void dma_memory_to_memory_disable(int param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(DAT_08007730 + param_1 * 0x14);
  *puVar1 = *puVar1 & 0xffffbfff;
  return;
}


// ===== 080076e4 dma_channel_enable

void dma_channel_enable(int param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(DAT_08007730 + param_1 * 0x14);
  *puVar1 = *puVar1 | 1;
  return;
}


// ===== 080076f8 dma_channel_disable

void dma_channel_disable(int param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(DAT_08007730 + param_1 * 0x14);
  *puVar1 = *puVar1 & 0xfffffffe;
  return;
}


// ===== 0800770c dma_interrupt_flag_clear

void dma_interrupt_flag_clear(uint param_1,int param_2)

{
  *DAT_08007740 = param_2 << ((param_1 & 0x3f) << 2) | *DAT_08007740;
  return;
}


// ===== 0800771c dma_interrupt_enable

void dma_interrupt_enable(int param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = (uint *)(DAT_08007730 + param_1 * 0x14);
  *puVar1 = param_2 | *puVar1;
  return;
}


// ===== 08007744 nvic_irq_enable

void nvic_irq_enable(uint param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 0;
  if ((*DAT_080077cc & 0x700) == 0x700) {
    iVar2 = 4;
  }
  else if ((*DAT_080077cc & 0x700) == 0x600) {
    iVar1 = 1;
    iVar2 = 3;
  }
  else if ((*DAT_080077cc & 0x700) == 0x500) {
    iVar1 = 2;
    iVar2 = 2;
  }
  else if ((*DAT_080077cc & 0x700) == 0x400) {
    iVar1 = 3;
    iVar2 = 1;
  }
  else if ((*DAT_080077cc & 0x700) == 0x300) {
    iVar1 = 4;
  }
  *(char *)(DAT_080077d0 + param_1) =
       (char)((param_2 << (4U - iVar1 & 0xff) | param_3 & 0xfU >> (4U - iVar2 & 0xff)) << 4);
  *(int *)(DAT_080077d4 + ((int)param_1 >> 5) * 4) = 1 << (param_1 & 0x1f);
  return;
}


// ===== 080077d8 adc_enable

void adc_enable(void)

{
  if (-1 < (int)(*DAT_08007a08 << 0x1f)) {
    *DAT_08007a08 = *DAT_08007a08 | 1;
  }
  return;
}


// ===== 080077ec adc_calibration_enable

void adc_calibration_enable(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08007a08;
  *DAT_08007a08 = *DAT_08007a08 | 8;
  do {
  } while ((int)(*puVar1 << 0x1c) < 0);
  *puVar1 = *puVar1 | 4;
  do {
  } while ((int)(*puVar1 << 0x1d) < 0);
  return;
}


// ===== 0800780e adc_dma_mode_enable

void adc_dma_mode_enable(void)

{
  *DAT_08007a08 = *DAT_08007a08 | 0x100;
  return;
}


// ===== 0800781c adc_special_function_config

void adc_special_function_config(int param_1,int param_2)

{
  if (param_2 == 0) {
    if (param_1 << 0x17 < 0) {
      *DAT_08007a0c = *DAT_08007a0c & 0xfffffeff;
    }
    if (param_1 << 0x15 < 0) {
      *DAT_08007a0c = *DAT_08007a0c & 0xfffffbff;
    }
    if (param_1 << 0x1e < 0) {
      DAT_08007a0c[1] = DAT_08007a0c[1] & 0xfffffffd;
    }
  }
  else {
    if (param_1 << 0x17 < 0) {
      *DAT_08007a0c = *DAT_08007a0c | 0x100;
    }
    if (param_1 << 0x15 < 0) {
      *DAT_08007a0c = *DAT_08007a0c | 0x400;
    }
    if (param_1 << 0x1e < 0) {
      DAT_08007a0c[1] = DAT_08007a0c[1] | 2;
      return;
    }
  }
  return;
}


// ===== 08007886 adc_data_alignment_config

void adc_data_alignment_config(int param_1)

{
  if (param_1 == 0) {
    *DAT_08007a08 = *DAT_08007a08 & 0xfffff7ff;
    return;
  }
  *DAT_08007a08 = *DAT_08007a08 | 0x800;
  return;
}


// ===== 080078a0 adc_channel_length_config

void adc_channel_length_config(int param_1,int param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_08007a10;
  if (param_1 == 1) {
    *DAT_08007a10 = *DAT_08007a10 & ~((param_2 + -1) * 0x100000);
    *puVar1 = *puVar1 | (param_2 + -1) * 0x100000;
    return;
  }
  if (param_1 == 2) {
    DAT_08007a10[3] = DAT_08007a10[3] & ~((param_2 + -1) * 0x100000);
    puVar1[3] = puVar1[3] | (param_2 + -1) * 0x100000;
    return;
  }
  return;
}


// ===== 080078da adc_regular_channel_config

void adc_regular_channel_config(uint param_1,uint param_2,int param_3)

{
  uint uVar1;
  
  if (param_2 == 0x12) {
    param_2 = 0;
  }
  if (param_1 < 6) {
    DAT_08007a14[10] =
         param_2 << (param_1 * 5 & 0xff) | DAT_08007a14[10] & ~(0x1f << (param_1 * 5 & 0xff));
  }
  else if (param_1 < 0xc) {
    uVar1 = (param_1 - 6) * 5;
    DAT_08007a14[9] = param_2 << (uVar1 & 0xff) | DAT_08007a14[9] & ~(0x1f << (uVar1 & 0xff));
  }
  else if (param_1 < 0x10) {
    uVar1 = (param_1 - 0xc) * 5;
    DAT_08007a14[8] = param_2 << (uVar1 & 0xff) | DAT_08007a14[8] & ~(0x1f << (uVar1 & 0xff));
  }
  if (param_2 < 10) {
    DAT_08007a14[1] =
         DAT_08007a14[1] & ~(7 << (param_2 * 3 & 0xff)) | param_3 << (param_2 * 3 & 0xff);
  }
  else if (param_2 < 0x12) {
    uVar1 = (param_2 - 10) * 3;
    *DAT_08007a14 = *DAT_08007a14 & ~(7 << (uVar1 & 0xff)) | param_3 << (uVar1 & 0xff);
  }
  return;
}


// ===== 0800797a adc_external_trigger_config

void adc_external_trigger_config(int param_1,int param_2)

{
  if (param_2 == 0) {
    if (param_1 << 0x1f < 0) {
      *DAT_08007a08 = *DAT_08007a08 & 0xffefffff;
    }
    if (param_1 << 0x1e < 0) {
      *DAT_08007a08 = *DAT_08007a08 & 0xffff7fff;
    }
  }
  else {
    if (param_1 << 0x1f < 0) {
      *DAT_08007a08 = *DAT_08007a08 | 0x100000;
    }
    if (param_1 << 0x1e < 0) {
      *DAT_08007a08 = *DAT_08007a08 | 0x8000;
      return;
    }
  }
  return;
}


// ===== 080079ba adc_external_trigger_source_config

void adc_external_trigger_source_config(int param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_08007a08;
  if (param_1 == 1) {
    *DAT_08007a08 = *DAT_08007a08 & 0xfff1ffff;
    *puVar1 = param_2 | *puVar1;
    return;
  }
  if (param_1 == 2) {
    *DAT_08007a08 = *DAT_08007a08 & 0xffff8fff;
    *puVar1 = param_2 | *puVar1;
    return;
  }
  return;
}


// ===== 080079e8 adc_software_trigger_enable

void adc_software_trigger_enable(int param_1)

{
  if (param_1 << 0x1f < 0) {
    *DAT_08007a08 = *DAT_08007a08 | 0x400000;
  }
  if (param_1 << 0x1e < 0) {
    *DAT_08007a08 = *DAT_08007a08 | 0x200000;
  }
  return;
}


// ===== 08007a18 __aeabi_ldivmod

uint __aeabi_ldivmod(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  
  uVar4 = param_4 & 0x80000000;
  if ((int)uVar4 < 0) {
    bVar5 = param_3 != 0;
    param_3 = -param_3;
    param_4 = -(uint)bVar5 - param_4;
  }
  uVar4 = uVar4 ^ (int)param_2 >> 0x20;
  if (uVar4 != 0) {
    if ((int)param_2 < 0) {
      bVar5 = param_1 != 0;
      param_1 = -param_1;
      param_2 = -(uint)bVar5 - param_2;
    }
    uVar2 = __aeabi_uldivmod(param_1,param_2);
    if ((uVar4 & 0x80000000) != 0) {
      uVar2 = -uVar2;
    }
    return uVar2;
  }
  if (param_4 != 0) {
    if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
      return 0;
    }
    uVar4 = LZCOUNT(param_4) - LZCOUNT(param_2);
    param_4 = param_4 << (uVar4 & 0xff);
LAB_08007a9e:
    param_4 = param_4 | param_3 >> (0x20 - uVar4 & 0xff);
    param_3 = param_3 << (uVar4 & 0xff);
    uVar4 = 0x80000000 >> (uVar4 & 0xff);
    while( true ) {
      bVar5 = param_2 - param_4 < (uint)(param_3 <= param_1);
      bVar6 = param_4 < param_2 || bVar5;
      if (param_4 < param_2 || bVar5) {
        param_2 = (param_2 - param_4) - (uint)(param_3 > param_1);
        param_1 = param_1 - param_3;
      }
      uVar2 = uVar4 * 2;
      bVar5 = CARRY4(uVar4,uVar4);
      uVar4 = uVar4 * 2 + (uint)bVar6;
      if (bVar5 || CARRY4(uVar2,(uint)bVar6)) break;
      uVar2 = param_4 & 1;
      param_4 = param_4 >> 1;
      param_3 = (uint)(uVar2 != 0) << 0x1f | param_3 >> 1;
    }
    return uVar4;
  }
  if (param_2 == 0) {
    if (param_3 != 0) {
      return param_1 / param_3;
    }
  }
  else {
    if (1 < param_3) {
      if (param_3 >> 0x10 == 0) {
        uVar2 = (param_2 - param_3 * (param_2 / param_3)) * 0x10000 | param_1 >> 0x10;
        uVar4 = uVar2 / param_3;
        return (param_1 & 0xffff | (uVar2 - param_3 * uVar4) * 0x10000) / param_3 | uVar4 << 0x10;
      }
      uVar4 = (0x20 - LZCOUNT(param_2)) + LZCOUNT(param_3);
      param_4 = 0;
      if (0x1f < uVar4) {
        param_3 = param_3 << (uVar4 - 0x20 & 0xff);
        uVar2 = 0x80000000 >> (uVar4 - 0x20 & 0xff);
        uVar3 = 0;
        uVar4 = 0;
        while( true ) {
          bVar5 = param_2 - param_3 < (uint)(uVar4 <= param_1);
          bVar6 = param_3 < param_2 || bVar5;
          if (param_3 < param_2 || bVar5) {
            param_2 = (param_2 - param_3) - (uint)(uVar4 > param_1);
            param_1 = param_1 - uVar4;
          }
          bVar7 = CARRY4(uVar2,uVar2) || CARRY4(uVar2 * 2,(uint)bVar6);
          uVar2 = uVar2 * 2 + (uint)bVar6;
          uVar1 = uVar3 * 2;
          bVar5 = CARRY4(uVar3,uVar3);
          uVar3 = uVar3 * 2 + (uint)bVar7;
          if (bVar5 || CARRY4(uVar1,(uint)bVar7)) break;
          uVar1 = param_3 & 1;
          param_3 = param_3 >> 1;
          uVar4 = (uint)(uVar1 != 0) << 0x1f | uVar4 >> 1;
        }
        return uVar2;
      }
      goto LAB_08007a9e;
    }
    if (param_3 != 0) {
      return param_1;
    }
  }
  return param_1;
}


// ===== 08007a5c __aeabi_uldivmod

ulonglong __aeabi_uldivmod(uint param_1,uint param_2,uint param_3,uint param_4)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  bool bVar7;
  
  if (param_4 != 0) {
    if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
      return 0;
    }
    uVar3 = LZCOUNT(param_4) - LZCOUNT(param_2);
    param_4 = param_4 << (uVar3 & 0xff);
LAB_08007a9e:
    param_4 = param_4 | param_3 >> (0x20 - uVar3 & 0xff);
    param_3 = param_3 << (uVar3 & 0xff);
    uVar3 = 0x80000000 >> (uVar3 & 0xff);
    while( true ) {
      bVar1 = param_2 - param_4 < (uint)(param_3 <= param_1);
      bVar6 = param_4 < param_2 || bVar1;
      if (param_4 < param_2 || bVar1) {
        param_2 = (param_2 - param_4) - (uint)(param_3 > param_1);
        param_1 = param_1 - param_3;
      }
      uVar4 = uVar3 * 2;
      bVar1 = CARRY4(uVar3,uVar3);
      uVar3 = uVar3 * 2 + (uint)bVar6;
      if (bVar1 || CARRY4(uVar4,(uint)bVar6)) break;
      uVar4 = param_4 & 1;
      param_4 = param_4 >> 1;
      param_3 = (uint)(uVar4 != 0) << 0x1f | param_3 >> 1;
    }
    return (ulonglong)uVar3;
  }
  if (param_2 == 0) {
    if (param_3 != 0) {
      return (ulonglong)(param_1 / param_3);
    }
  }
  else {
    if (1 < param_3) {
      if (param_3 >> 0x10 == 0) {
        uVar4 = (param_2 - param_3 * (param_2 / param_3)) * 0x10000 | param_1 >> 0x10;
        uVar3 = uVar4 / param_3;
        return CONCAT44(param_2 / param_3,
                        (param_1 & 0xffff | (uVar4 - param_3 * uVar3) * 0x10000) / param_3 |
                        uVar3 << 0x10);
      }
      uVar3 = (0x20 - LZCOUNT(param_2)) + LZCOUNT(param_3);
      param_4 = 0;
      if (0x1f < uVar3) {
        param_3 = param_3 << (uVar3 - 0x20 & 0xff);
        uVar4 = 0x80000000 >> (uVar3 - 0x20 & 0xff);
        uVar5 = 0;
        uVar3 = 0;
        while( true ) {
          bVar1 = param_2 - param_3 < (uint)(uVar3 <= param_1);
          bVar6 = param_3 < param_2 || bVar1;
          if (param_3 < param_2 || bVar1) {
            param_2 = (param_2 - param_3) - (uint)(uVar3 > param_1);
            param_1 = param_1 - uVar3;
          }
          bVar7 = CARRY4(uVar4,uVar4) || CARRY4(uVar4 * 2,(uint)bVar6);
          uVar4 = uVar4 * 2 + (uint)bVar6;
          uVar2 = uVar5 * 2;
          bVar1 = CARRY4(uVar5,uVar5);
          uVar5 = uVar5 * 2 + (uint)bVar7;
          if (bVar1 || CARRY4(uVar2,(uint)bVar7)) break;
          uVar2 = param_3 & 1;
          param_3 = param_3 >> 1;
          uVar3 = (uint)(uVar2 != 0) << 0x1f | uVar3 >> 1;
        }
        return CONCAT44(uVar5,uVar4);
      }
      goto LAB_08007a9e;
    }
    if (param_3 != 0) {
      return CONCAT44(param_2,param_1);
    }
  }
  return CONCAT44(param_2,param_1);
}


// ===== 08007b4c Ntc_AdcToCelsius

/* table lookup, -20 .. 120 C */

int Ntc_AdcToCelsius(uint param_1)

{
  char cVar1;
  byte *pbVar2;
  int iVar3;
  
  pbVar2 = &DAT_08007b78;
  iVar3 = 0;
  while( true ) {
    cVar1 = (char)iVar3;
    if (0x78 < cVar1) {
      return 0x78;
    }
    if (*pbVar2 <= param_1) break;
    pbVar2 = pbVar2 + 1;
    iVar3 = cVar1 + 1;
  }
  return (int)(char)(cVar1 + -0x14);
}


// ===== 08007bf4 SelfTest_IsActive

undefined4 SelfTest_IsActive(void)

{
  if ((*(char *)(DAT_0800889c + 1) == '\0') && (*(char *)(DAT_0800889c + 2) == '\0')) {
    return 0;
  }
  return 1;
}


// ===== 08007c0e SelfTest_InputInRange

uint SelfTest_InputInRange(int param_1)

{
  return ~-(uint)((uint)(DAT_080088a0 + param_1) < 0x25e5) >> 0x1f;
}


// ===== 08007c22 SelfTest_RefInRange

uint SelfTest_RefInRange(int param_1)

{
  return ~-(uint)((uint)(DAT_080088a4 + param_1) < 0x191) >> 0x1f;
}


// ===== 08007c36 SelfTest_TempInRange

uint SelfTest_TempInRange(int param_1)

{
  return ~-(uint)(param_1 + 10U < 0x59) >> 0x1f;
}


// ===== 08007c42 SelfTest_VoltInRange

uint SelfTest_VoltInRange(int param_1)

{
  return ~-(uint)(param_1 - 0x547U < 0x191) >> 0x1f;
}


// ===== 08007c54 SelfTest_CheckSensors

/* error code 2..7 */

undefined8 SelfTest_CheckSensors(void)

{
  int iVar1;
  undefined4 in_r3;
  char cVar2;
  uint uVar3;
  
  cVar2 = '\0';
  iVar1 = SelfTest_RefInRange(*DAT_080088a8);
  if (iVar1 == 0) {
    for (uVar3 = 0; uVar3 < 5; uVar3 = uVar3 + 1) {
      iVar1 = SelfTest_TempInRange((int)*(char *)(DAT_080088ac + uVar3));
      if (iVar1 != 0) {
        cVar2 = (char)uVar3 + '\x03';
        break;
      }
    }
  }
  else {
    cVar2 = '\x02';
  }
  return CONCAT44(in_r3,(int)cVar2);
}


// ===== 08007c8a Safety_AllOff

/* PA6 and PF1 off, all channels stopped */

void Safety_AllOff(void)

{
  uint uVar1;
  
  Out_PA6_Set(0);
  Out_PF1_Set(0);
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1) {
    PowerHw_StopChannel(uVar1 & 0xff);
  }
  return;
}


// ===== 08007cac SelfTest_Command

/* host cmd 0xFE: 0x01 full test, 0x10, 0x2n charge ch n, 0x3n discharge ch n */

uint SelfTest_Command(int param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  undefined2 *puVar2;
  undefined1 *puVar3;
  uint uVar4;
  uint uVar5;
  
  puVar1 = DAT_0800889c;
  if (param_1 == 1) {
    DAT_0800889c[2] = 0xb;
    puVar1[6] = 1;
  }
  else if (param_1 == 0x10) {
    DAT_0800889c[2] = 0x1e;
  }
  else if (param_1 - 0x20U < 8) {
    DAT_0800889c[5] = (char)param_1 + -0x20;
    puVar1[2] = 0x19;
    *puVar1 = 1;
  }
  else if (param_1 - 0x30U < 8) {
    DAT_0800889c[5] = (char)param_1 + -0x30;
    puVar1[2] = 0x19;
    *puVar1 = 2;
  }
  *param_2 = puVar1[2];
  param_2[1] = puVar1[3];
  puVar3 = DAT_080088ac;
  param_2[2] = *DAT_080088ac;
  param_2[3] = puVar3[1];
  param_2[4] = puVar3[2];
  param_2[5] = puVar3[3];
  param_2[6] = puVar3[4];
  param_2[7] = 0;
  puVar2 = DAT_080088a8;
  param_2[8] = (char)*DAT_080088a8;
  param_2[9] = (char)((ushort)*puVar2 >> 8);
  uVar4 = 10;
  for (uVar5 = 0; uVar5 < 8; uVar5 = uVar5 + 1) {
    param_2[uVar4 & 0xff] = (char)*(undefined2 *)(puVar1 + uVar5 * 2 + 0x14);
    uVar4 = (uVar4 & 0xff) + 1 & 0xff;
    param_2[uVar4] = (char)((ushort)*(undefined2 *)(puVar1 + uVar5 * 2 + 0x14) >> 8);
    uVar4 = uVar4 + 1;
  }
  for (uVar5 = 0; uVar5 < 8; uVar5 = uVar5 + 1) {
    param_2[uVar4 & 0xff] = (char)*(undefined4 *)(puVar1 + uVar5 * 4 + 0x48);
    uVar4 = (uVar4 & 0xff) + 1 & 0xff;
    param_2[uVar4] = (char)((uint)*(undefined4 *)(puVar1 + uVar5 * 4 + 0x48) >> 8);
    uVar4 = uVar4 + 1;
  }
  return uVar4 & 0xff;
}


// ===== 08007d6e SelfTest_Sample

undefined4 SelfTest_Sample(void)

{
  int iVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  undefined4 in_r3;
  uint uVar4;
  
  iVar1 = DAT_0800889c;
  if (*(char *)(DAT_0800889c + 2) != '\0') {
    Adc_ResetFilters();
    for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1) {
      uVar2 = Adc_ChannelCurrent(uVar4 & 0xff);
      *(undefined2 *)(iVar1 + uVar4 * 2 + 0x14) = uVar2;
      uVar3 = Adc_ChannelDischargeCurrent(uVar4 & 0xff);
      *(undefined4 *)(iVar1 + uVar4 * 4 + 0x48) = uVar3;
    }
  }
  return in_r3;
}


// ===== 08007da8 SelfTest_Goto

/* next state after delay */

void SelfTest_Goto(undefined1 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = DAT_0800889c;
  *(undefined1 *)(DAT_0800889c + 4) = param_1;
  *(undefined1 *)(iVar1 + 2) = 6;
  *(undefined4 *)(iVar1 + 0x44) = param_2;
  return;
}


// ===== 08007db6 SelfTest_Begin

void SelfTest_Begin(void)

{
  uint uVar1;
  
  Out_PA6_Set(1);
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1) {
    PowerHw_StopChannel(uVar1 & 0xff);
  }
  SelfTest_Goto(9,100);
  return;
}


// ===== 08007dda SelfTest_Request

void SelfTest_Request(void)

{
  *(undefined1 *)(DAT_0800889c + 2) = 0xb;
  return;
}


// ===== 08007de4 SelfTest_Cancel

void SelfTest_Cancel(void)

{
  *(undefined1 *)(DAT_0800889c + 2) = 9;
  return;
}


// ===== 08007dee SelfTest_IsBusy

undefined4 SelfTest_IsBusy(void)

{
  if ((((*(char *)(DAT_0800889c + 2) < '\v') || ('\x18' < *(char *)(DAT_0800889c + 2))) &&
      (*(char *)(DAT_0800889c + 2) != '\x01')) &&
     ((*(char *)(DAT_0800889c + 2) != '\x06' ||
      ((0xd < (int)*(char *)(DAT_0800889c + 4) - 0xbU && (*(char *)(DAT_0800889c + 2) != '\x01')))))
     ) {
    return 0;
  }
  return 1;
}


// ===== 08007e2c SelfTest_Result

/* 1 running, 2 pass, 3 fail */

undefined4 SelfTest_Result(void)

{
  if (*(char *)(DAT_0800889c + 2) == '\x01') {
    return 2;
  }
  if (*(char *)(DAT_0800889c + 2) == '\x18') {
    return 3;
  }
  return 1;
}


// ===== 08007e4c SelfTest_Process

/* self-test state machine (10 ms) */

uint SelfTest_Process(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort *puVar4;
  char *pcVar5;
  char *pcVar6;
  undefined2 *puVar7;
  undefined2 uVar8;
  uint uVar9;
  int iVar10;
  uint extraout_r3;
  uint uVar11;
  uint unaff_r7;
  
  pcVar6 = DAT_0800889c;
  uVar9 = param_4;
  if (DAT_0800889c[2] != '\0') {
    SelfTest_Sample();
    uVar9 = extraout_r3;
  }
  pcVar5 = DAT_0800889c;
  switch(pcVar6[2]) {
  case '\0':
    cVar1 = pcVar6[9];
    iVar10 = SelfTest_InputInRange(*DAT_080088a8);
    pcVar6[9] = cVar1 + 1U;
    if ((iVar10 != 0) && (10 < (byte)(cVar1 + 1U))) {
      pcVar6[9] = '\0';
      pcVar6[3] = '\x02';
      Safety_AllOff();
      Led_ShowSystemState(2);
      uVar9 = SelfTest_Goto(10,200,param_4);
      return uVar9;
    }
    break;
  case '\x01':
  case '\v':
  case '\f':
  case '\r':
  case '\x0e':
  case '\x0f':
  case '\x10':
  case '\x11':
  case '\x12':
  case '\x13':
  case '\x14':
  case '\x15':
  case '\x16':
  case '\x17':
  case '\x18':
    if (DAT_0800889c[2] == '\v') {
      Safety_AllOff();
      Led_ShowSystemState(6);
      pcVar5[0x68] = '\0';
      pcVar5[0x69] = '\0';
      pcVar5[0x6a] = '\0';
      pcVar5[0x6b] = '\0';
      pcVar5[2] = '\f';
      return uVar9;
    }
    if (DAT_0800889c[2] == '\f') {
      Out_PF1_Set(1);
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        PowerHw_StopChannel(uVar11 & 0xff);
      }
      iVar10 = *(int *)(pcVar5 + 0x68);
      *(uint *)(pcVar5 + 0x68) = iVar10 + 1U;
      if (iVar10 + 1U < 0x33) {
        return uVar9;
      }
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        PowerHw_SetDischargePwm(uVar11 & 0xff,100);
        pcVar5[uVar11 + 0xc] = '\0';
      }
      pcVar5[3] = '\0';
      pcVar5[8] = '\0';
      uVar9 = SelfTest_Goto(0xd,0x32,uVar9);
      return uVar9;
    }
    if (DAT_0800889c[2] == '\r') {
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        PowerHw_SetDischargePwm(uVar11 & 0xff,0);
        iVar10 = SelfTest_VoltInRange(*(undefined2 *)(DAT_080088c0 + uVar11 * 2));
        if (iVar10 != 0) {
          SelfTest_SetError((int)(char)((char)uVar11 + '\b'));
          SelfTest_MarkFailed(uVar11 & 0xff);
        }
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        Out_PF1_Set(1);
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            (pcVar5 + uVar11 * 2 + 0x24)[0] = -0x80;
            (pcVar5 + uVar11 * 2 + 0x24)[1] = '\f';
            PowerHw_SetChargePwm(uVar11 & 0xff,0xc80);
          }
        }
        uVar9 = SelfTest_Goto(0xe,200,uVar9);
        return uVar9;
      }
    }
    else if (DAT_0800889c[2] == '\x0e') {
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        *(ushort *)(pcVar5 + uVar11 * 2 + 0x34) = *(ushort *)(pcVar5 + uVar11 * 2 + 0x14);
        if ((0x4b0 < *(ushort *)(pcVar5 + uVar11 * 2 + 0x14)) &&
           (iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff), iVar10 != 0)) {
          SelfTest_SetError((int)(char)((char)uVar11 + ' '));
          SelfTest_MarkFailed(uVar11 & 0xff);
        }
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 == 0) {
            SelfTest_ChargePwmOff(uVar11 & 0xff);
          }
          else {
            SelfTest_ChargePwmMid();
          }
        }
        uVar9 = SelfTest_Goto(0x17,200,uVar9);
        return uVar9;
      }
    }
    else if (DAT_0800889c[2] == '\x17') {
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        *(ushort *)(pcVar5 + uVar11 * 2 + 0x34) = *(ushort *)(pcVar5 + uVar11 * 2 + 0x14);
        if ((0x5dc < (int)((uint)*DAT_080088a8 - (uint)*(ushort *)(pcVar5 + uVar11 * 2 + 0x14))) &&
           (iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff), iVar10 != 0)) {
          SelfTest_SetError((int)(char)((char)uVar11 + ' '));
          SelfTest_MarkFailed(uVar11 & 0xff);
        }
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        SelfTest_ChargePwmOff(0);
        SelfTest_ChargePwmOff(2);
        SelfTest_ChargePwmOff(4);
        SelfTest_ChargePwmOff(6);
        for (uVar11 = 1; uVar11 < 8; uVar11 = uVar11 + 2) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 == 0) {
            SelfTest_ChargePwmOff(uVar11 & 0xff);
          }
          else {
            SelfTest_ChargePwmMid();
          }
        }
        uVar9 = SelfTest_Goto(0xf,500,uVar9);
        return uVar9;
      }
    }
    else if (DAT_0800889c[2] == '\x0f') {
      iVar10 = SelfTest_CheckChargeCurrent(0);
      if (iVar10 != 0) {
        SelfTest_SetError(0x10);
      }
      iVar10 = SelfTest_CheckChargeCurrent(2);
      if (iVar10 != 0) {
        SelfTest_SetError(0x12);
      }
      iVar10 = SelfTest_CheckChargeCurrent(4);
      if (iVar10 != 0) {
        SelfTest_SetError(0x14);
      }
      iVar10 = SelfTest_CheckChargeCurrent(6);
      if (iVar10 != 0) {
        SelfTest_SetError(0x16);
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        SelfTest_ChargePwmOff(1);
        SelfTest_ChargePwmOff(3);
        SelfTest_ChargePwmOff(5);
        SelfTest_ChargePwmOff(7);
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 2) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 == 0) {
            SelfTest_ChargePwmOff(uVar11 & 0xff);
          }
          else {
            SelfTest_ChargePwmMid();
          }
        }
        uVar9 = SelfTest_Goto(0x10,500,uVar9);
        return uVar9;
      }
    }
    else if (DAT_0800889c[2] == '\x10') {
      iVar10 = SelfTest_CheckChargeCurrent(1);
      if (iVar10 != 0) {
        SelfTest_SetError(0x11);
      }
      iVar10 = SelfTest_CheckChargeCurrent(3);
      if (iVar10 != 0) {
        SelfTest_SetError(0x13);
      }
      iVar10 = SelfTest_CheckChargeCurrent(5);
      if (iVar10 != 0) {
        SelfTest_SetError(0x15);
      }
      iVar10 = SelfTest_CheckChargeCurrent(7);
      if (iVar10 != 0) {
        SelfTest_SetError(0x17);
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            (pcVar5 + uVar11 * 2 + 0x24)[0] = '`';
            (pcVar5 + uVar11 * 2 + 0x24)[1] = '\t';
            PowerHw_SetChargePwm(uVar11 & 0xff,0x960);
          }
        }
        uVar9 = SelfTest_Goto(0x12,200,uVar9);
        return uVar9;
      }
    }
    else {
      if (DAT_0800889c[2] == '\x12') {
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            (pcVar5 + uVar11 * 2 + 0x24)[0] = -0x40;
            (pcVar5 + uVar11 * 2 + 0x24)[1] = '\x12';
            PowerHw_SetChargePwm(uVar11 & 0xff,0x12c0);
          }
        }
        uVar9 = SelfTest_Goto(0x11,0x14,uVar9);
        return uVar9;
      }
      if (DAT_0800889c[2] == '\x11') {
        SelfTest_DischargePwmOff(0);
        SelfTest_DischargePwmOff(2);
        SelfTest_DischargePwmOff(4);
        SelfTest_DischargePwmOff(6);
        for (uVar11 = 1; uVar11 < 8; uVar11 = uVar11 + 2) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            SelfTest_DischargePwmOn(uVar11 & 0xff);
          }
        }
        uVar9 = SelfTest_Goto(0x13,300,uVar9);
        return uVar9;
      }
      if (DAT_0800889c[2] != '\x13') {
        if (DAT_0800889c[2] == '\x15') {
          for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
            iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
            if (iVar10 != 0) {
              (pcVar5 + uVar11 * 2 + 0x24)[0] = -0x40;
              (pcVar5 + uVar11 * 2 + 0x24)[1] = '\x12';
              PowerHw_SetChargePwm(uVar11 & 0xff,0x12c0);
            }
          }
          uVar9 = SelfTest_Goto(0x14,0x14,uVar9);
          return uVar9;
        }
        if (DAT_0800889c[2] == '\x14') {
          SelfTest_DischargePwmOff(1);
          SelfTest_DischargePwmOff(3);
          SelfTest_DischargePwmOff(5);
          SelfTest_DischargePwmOff(7);
          for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 2) {
            iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
            if (iVar10 != 0) {
              SelfTest_DischargePwmOn(uVar11 & 0xff);
            }
          }
          uVar9 = SelfTest_Goto(0x16,300,uVar9);
          return uVar9;
        }
        if (DAT_0800889c[2] != '\x16') {
          return uVar9;
        }
        iVar10 = SelfTest_CheckDischargeCurrent(0);
        if (iVar10 != 0) {
          SelfTest_SetError(0x18);
        }
        iVar10 = SelfTest_CheckDischargeCurrent(2);
        if (iVar10 != 0) {
          SelfTest_SetError(0x1a);
        }
        iVar10 = SelfTest_CheckDischargeCurrent(4);
        if (iVar10 != 0) {
          SelfTest_SetError(0x1c);
        }
        iVar10 = SelfTest_CheckDischargeCurrent(6);
        if (iVar10 != 0) {
          SelfTest_SetError(0x1e);
        }
        if (pcVar5[6] != '\0') {
          pcVar5[6] = '\0';
          SelfTest_CheckSensors();
          SelfTest_SetError();
        }
        Safety_AllOff();
        pcVar5[0xb] = '\0';
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 == 0) {
            pcVar5[0xb] = pcVar5[0xb] | (byte)(1 << (uVar11 & 0xff));
          }
        }
        *(char *)(DAT_080088b0 + 1) = pcVar5[0xb];
        Settings_Save();
        pcVar5[3] = pcVar5[8];
        if (pcVar5[3] == '\0') {
          pcVar5[2] = '\x01';
          uVar9 = Led_ShowSystemState(7,uVar9);
          return uVar9;
        }
        pcVar5[2] = '\x18';
        return uVar9;
      }
      iVar10 = SelfTest_CheckDischargeCurrent(1);
      if (iVar10 != 0) {
        SelfTest_SetError(0x19);
      }
      iVar10 = SelfTest_CheckDischargeCurrent(3);
      if (iVar10 != 0) {
        SelfTest_SetError(0x1b);
      }
      iVar10 = SelfTest_CheckDischargeCurrent(5);
      if (iVar10 != 0) {
        SelfTest_SetError(0x1d);
      }
      iVar10 = SelfTest_CheckDischargeCurrent(7);
      if (iVar10 != 0) {
        SelfTest_SetError(0x1f);
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          SelfTest_DischargePwmOff(uVar11 & 0xff);
        }
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            (pcVar5 + uVar11 * 2 + 0x24)[0] = '`';
            (pcVar5 + uVar11 * 2 + 0x24)[1] = '\t';
            PowerHw_SetChargePwm(uVar11 & 0xff,0x960);
          }
        }
        uVar9 = SelfTest_Goto(0x15,200,uVar9);
        return uVar9;
      }
    }
    Safety_AllOff(uVar9);
    Led_ShowSystemState(3);
    pcVar6 = DAT_0800889c;
    DAT_0800889c[3] = DAT_0800889c[8];
    pcVar6[2] = '\x18';
    return unaff_r7;
  case '\x02':
  case '\x03':
  case '\x04':
  case '\x19':
  case '\x1a':
  case '\x1b':
  case '\x1c':
  case '\x1d':
    uVar9 = (uint)(byte)pcVar6[5];
    if (DAT_0800889c[2] == '\x19') {
      Safety_AllOff(0x19,param_4);
      puVar4 = DAT_080088b8;
      puVar4[0x12] = 0;
      puVar4[0x13] = 0;
      pcVar5[2] = '\x1a';
    }
    puVar4 = DAT_080088b8;
    if (pcVar5[2] == '\x1a') {
      Out_PA6_Set(1);
      Out_PF1_Set(1);
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        SelfTest_ChargePwmOff(uVar11 & 0xff);
        SelfTest_DischargePwmOff(uVar11 & 0xff);
      }
      uVar11 = *(int *)(DAT_080088b8 + 0x12) + 1;
      *(uint *)(DAT_080088b8 + 0x12) = uVar11;
      if (0x32 < uVar11) {
        SelfTest_ChargePwmMid(uVar9);
        SelfTest_Goto(0x1b,800);
        uVar11 = 0;
        pcVar5[3] = '\0';
      }
    }
    else if (pcVar5[2] == '\x1b') {
      uVar3 = (ushort)*(uint *)(pcVar5 + uVar9 * 4 + 0x48);
      uVar11 = *(uint *)(pcVar5 + uVar9 * 4 + 0x48) & 0xffff;
      DAT_080088b8[uVar9 + 2] = uVar3;
      puVar7 = DAT_080088bc;
      if (*pcVar5 == '\x02') {
        if (uVar11 - 0x321 < 399) {
          *puVar4 = uVar3;
          Safety_AllOff();
          uVar11 = 4;
          pcVar5[2] = '\x04';
        }
        else {
          Safety_AllOff();
          pcVar5[2] = '\x1d';
          uVar11 = uVar9 + 0x38;
          pcVar5[3] = (char)uVar11;
        }
      }
      else if (*pcVar5 == '\x01') {
        if (uVar11 - 0x28b < 199) {
          DAT_080088bc[uVar9 + 10] =
               (short)((*(ushort *)(pcVar5 + uVar9 * 2 + 0x14) / 6 << 0xe) / uVar11);
          *puVar4 = uVar3;
          Out_PA6_Set(0);
          uVar11 = SelfTest_Goto(0x1c,500);
          if (uVar9 == 7) {
            puVar7[0x1c] = 0xaa55;
            uVar8 = Calib_Checksum();
            *puVar7 = uVar8;
            CalibFlash_ErasePage();
            uVar11 = Calib_Save();
            if (uVar11 == 0) {
              pcVar5[2] = '\x1d';
              uVar11 = 0x48;
              pcVar5[3] = 'H';
            }
          }
        }
        else {
          Safety_AllOff();
          pcVar5[2] = '\x1d';
          uVar11 = uVar9 + 0x28;
          pcVar5[3] = (char)uVar11;
        }
      }
    }
    else {
      if (pcVar5[2] == '\x1c') {
        uVar11 = *(uint *)(pcVar5 + uVar9 * 4 + 0x48);
        DAT_080088b8[uVar9 + 10] = (ushort)uVar11;
        Safety_AllOff();
        pcVar5[2] = '\x03';
        if ((int)(*puVar4 - 0x32) <= (int)(uVar11 & 0xffff)) {
          pcVar5[2] = '\x1d';
          pcVar5[3] = (char)(uVar9 + 0x30);
          return uVar9 + 0x30;
        }
        if (6 < uVar9) {
          uVar9 = SelfTest_Goto(2,100);
          for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
            uVar9 = SelfTest_DischargePwmOn(uVar11 & 0xff);
          }
          return uVar9;
        }
      }
      else {
        if ((int)pcVar5[2] != 2) {
          return (int)pcVar5[2];
        }
        for (uVar9 = 0; uVar9 < 8; uVar9 = uVar9 + 1) {
          SelfTest_DischargePwmOff(uVar9 & 0xff);
        }
      }
      uVar11 = 3;
      pcVar5[2] = '\x03';
    }
    return uVar11;
  case '\x05':
  case '\x1e':
  case '\x1f':
  case ' ':
    if (DAT_0800889c[2] == '\x1e') {
      Out_PA6_Set(1);
      if (pcVar5[7] == '\0') {
        Calib_Defaults();
      }
      SelfTest_Goto(0x1f,1000);
      pcVar5[3] = '\0';
      bVar2 = pcVar5[7];
      pcVar5[7] = (char)(bVar2 + 1);
      return bVar2 + 1;
    }
    uVar9 = (uint)DAT_0800889c[2];
    if (uVar9 == 0x1f) {
      uVar9 = (uint)(byte)DAT_0800889c[7];
      if (uVar9 == 1) {
        DAT_0800889c[2] = '\x05';
        for (uVar11 = 0; uVar11 < 4; uVar11 = uVar11 + 1) {
          if (0xc6 < *(ushort *)(pcVar5 + uVar11 * 2 + 0x14) - 0xfa1) {
            pcVar5[2] = ' ';
            pcVar5[3] = (char)uVar11 + '@';
            break;
          }
          DAT_080088bc[uVar11 + 2] = (short)(0x4000000 / *(ushort *)(pcVar5 + uVar11 * 2 + 0x14));
        }
      }
      else if (uVar9 == 2) {
        DAT_0800889c[2] = '\x05';
        for (uVar11 = 4; uVar11 < 8; uVar11 = uVar11 + 1) {
          if (0xc6 < *(ushort *)(pcVar5 + uVar11 * 2 + 0x14) - 0xfa1) {
            pcVar5[2] = ' ';
            pcVar5[3] = (char)uVar11 + '@';
            break;
          }
          DAT_080088bc[uVar11 + 2] = (short)(0x4000000 / *(ushort *)(pcVar5 + uVar11 * 2 + 0x14));
        }
      }
      if ((pcVar5[2] == '\x05') && (uVar9 == 2)) {
        uVar9 = 0;
        pcVar5[7] = '\0';
      }
    }
    return uVar9;
  case '\x06':
    iVar10 = *(int *)(pcVar6 + 0x44);
    *(int *)(pcVar6 + 0x44) = iVar10 - param_1;
    if (iVar10 - param_1 < 1) {
      pcVar6[2] = pcVar6[4];
      return param_4;
    }
    break;
  case '\a':
    Safety_AllOff();
    Led_ShowSystemState(0);
    uVar9 = SelfTest_Goto(8,0x5dc,param_4);
    return uVar9;
  case '\b':
    uVar9 = SelfTest_Begin(param_4);
    return uVar9;
  case '\t':
    Out_PA6_Set(1);
    Out_PF1_Set(1);
    PowerStage_UpdateAll();
    if (*(char *)(DAT_080088b0 + 1) != '\0') {
      Led_ShowSystemState(3);
    }
    uVar9 = SelfTest_Goto(0,200,param_4);
    return uVar9;
  case '\n':
    SelfTest_Goto(10,200);
    iVar10 = SelfTest_InputInRange(*DAT_080088a8);
    if (iVar10 != 0) {
      pcVar6[2] = '\n';
      pcVar6[9] = '\0';
      return param_4;
    }
    cVar1 = pcVar6[9];
    pcVar6[9] = cVar1 + 1U;
    if (10 < (byte)(cVar1 + 1U)) {
      pcVar6[9] = '\0';
      SelfTest_Begin();
      uVar9 = Led_ShowSystemState(7,param_4);
      return uVar9;
    }
    break;
  case '!':
    Out_PA6_Set(DAT_0800889c[10]);
    Out_PF1_Set(1);
    for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
      PowerHw_SetChargePwm(uVar11 & 0xff,*(undefined2 *)(pcVar5 + uVar11 * 2 + 0x24));
      PowerHw_SetDischargePwm(uVar11 & 0xff,*(undefined2 *)(DAT_080088b4 + uVar11 * 2));
    }
    return uVar9;
  }
  return param_4;
}


// ===== 08007fb2 SelfTest_ChargePwmMid

void SelfTest_ChargePwmMid(int param_1)

{
  *(undefined2 *)(DAT_0800889c + param_1 * 2 + 0x24) = 0x708;
  PowerHw_SetChargePwm();
  return;
}


// ===== 08007fc4 SelfTest_ChargePwmOff

void SelfTest_ChargePwmOff(int param_1)

{
  *(undefined2 *)(DAT_0800889c + param_1 * 2 + 0x24) = 0x12c0;
  PowerHw_SetChargePwm();
  return;
}


// ===== 08007fd6 SelfTest_DischargePwmOn

void SelfTest_DischargePwmOn(int param_1)

{
  *(undefined2 *)(DAT_080088b4 + param_1 * 2) = 0x12c0;
  PowerHw_SetDischargePwm();
  return;
}


// ===== 08007fe6 SelfTest_DischargePwmOff

void SelfTest_DischargePwmOff(int param_1)

{
  *(undefined2 *)(DAT_080088b4 + param_1 * 2) = 0;
  PowerHw_SetDischargePwm();
  return;
}


// ===== 08008268 SelfTest_SetError

void SelfTest_SetError(undefined1 param_1)

{
  if (*(char *)(DAT_0800889c + 8) == '\0') {
    *(undefined1 *)(DAT_0800889c + 8) = param_1;
  }
  return;
}


// ===== 08008278 SelfTest_ChannelFailed

uint SelfTest_ChannelFailed(int param_1)

{
  return -(uint)(*(char *)(param_1 + DAT_0800889c + 0xc) == '\0') >> 0x1f;
}


// ===== 08008288 SelfTest_AllPassed

undefined8 SelfTest_AllPassed(void)

{
  int iVar1;
  undefined4 in_r3;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 1;
  uVar3 = 0;
  do {
    if (7 < uVar3) {
LAB_080082a4:
      return CONCAT44(in_r3,uVar2);
    }
    iVar1 = SelfTest_ChannelFailed(uVar3 & 0xff);
    if (iVar1 != 0) {
      uVar2 = 0;
      goto LAB_080082a4;
    }
    uVar3 = uVar3 + 1;
  } while( true );
}


// ===== 080082a8 SelfTest_MarkFailed

void SelfTest_MarkFailed(int param_1)

{
  *(undefined1 *)(param_1 + DAT_0800889c + 0xc) = 1;
  return;
}


// ===== 080082ce SelfTest_CheckChargeCurrent

longlong SelfTest_CheckChargeCurrent(int param_1)

{
  int iVar1;
  uint unaff_r7;
  
  iVar1 = DAT_0800889c + param_1 * 2;
  if ((int)(*(ushort *)(iVar1 + 0x34) - 0x5dc) < (int)(uint)*(ushort *)(iVar1 + 0x14)) {
    SelfTest_MarkFailed();
    return CONCAT44(unaff_r7,1);
  }
  return (ulonglong)unaff_r7 << 0x20;
}


// ===== 080082f0 SelfTest_CheckDischargeCurrent

longlong SelfTest_CheckDischargeCurrent(int param_1)

{
  uint unaff_r7;
  
  if (*(ushort *)(DAT_0800889c + param_1 * 2 + 0x14) < 0x1f5) {
    return (ulonglong)unaff_r7 << 0x20;
  }
  SelfTest_MarkFailed();
  return CONCAT44(unaff_r7,1);
}


// ===== 080088c4 Eeprom_WriteHalfword

/* write only when the value changed */

undefined8 Eeprom_WriteHalfword(uint param_1,uint param_2)

{
  ushort uVar1;
  undefined4 local_18;
  
  uVar1 = 0;
  Eeprom_ReadVar(param_1 & 0xff,&local_18,(int)&local_18 + 2);
  if ((local_18._2_1_ == '\0') || ((local_18 & 0xffff) != param_2)) {
    uVar1 = Eeprom_WriteVar(param_1,param_2);
  }
  return CONCAT44(local_18,(uint)uVar1);
}


// ===== 080088fc Eeprom_Write

/* byte buffer to 16-bit variables */

longlong Eeprom_Write(uint param_1,byte *param_2,uint param_3,uint param_4)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined4 local_18;
  
  local_18 = param_4;
  if (param_3 == 0) {
LAB_080089ae:
    return CONCAT44(local_18,1);
  }
  uVar4 = param_1 >> 1;
  if ((int)(param_1 << 0x1f) < 0) {
    Eeprom_ReadVar(uVar4 & 0xff,&local_18,(int)&local_18 + 2);
    uVar1 = (ushort)local_18 & 0xff | (ushort)*param_2 << 8;
    local_18 = CONCAT22((short)(local_18 >> 0x10),uVar1);
    iVar2 = Eeprom_WriteHalfword(uVar4 & 0xffff,uVar1);
    if (iVar2 != 0) goto LAB_080089ae;
    param_3 = param_3 - 1;
    param_2 = param_2 + 1;
    uVar4 = uVar4 + 1;
  }
  uVar3 = param_3 >> 1;
  while (uVar3 != 0) {
    local_18 = CONCAT22((short)(local_18 >> 0x10),*(undefined2 *)param_2);
    iVar2 = Eeprom_WriteHalfword(uVar4 & 0xffff,*(undefined2 *)param_2);
    if (iVar2 != 0) goto LAB_080089ae;
    uVar4 = uVar4 + 1;
    param_2 = param_2 + 2;
    uVar3 = uVar3 - 1;
  }
  if ((param_3 & 1) != 0) {
    Eeprom_ReadVar(uVar4 & 0xff,&local_18,(int)&local_18 + 2);
    uVar3 = local_18 & 0xff00 | (uint)*param_2;
    local_18 = CONCAT22((short)(local_18 >> 0x10),(short)uVar3);
    iVar2 = Eeprom_WriteHalfword(uVar4 & 0xffff,uVar3);
    if (iVar2 != 0) goto LAB_080089ae;
  }
  return (ulonglong)local_18 << 0x20;
}


// ===== 080089b6 Eeprom_Read

longlong Eeprom_Read(uint param_1,undefined1 *param_2,uint param_3,uint param_4)

{
  undefined1 *puVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_18;
  
  if (param_3 == 0) {
    return CONCAT44(param_4,1);
  }
  uVar2 = param_1 >> 1;
  puVar1 = param_2;
  local_18 = param_4;
  if ((int)(param_1 << 0x1f) < 0) {
    Eeprom_ReadVar(uVar2 & 0xff,&local_18,(int)&local_18 + 2);
    puVar1 = param_2 + 1;
    *param_2 = (char)(local_18 >> 8);
    param_3 = param_3 - 1;
    uVar2 = uVar2 + 1;
  }
  uVar3 = param_3 >> 1;
  while (uVar3 != 0) {
    Eeprom_ReadVar(uVar2 & 0xff,&local_18,(int)&local_18 + 2);
    *puVar1 = (char)local_18;
    puVar1[1] = (char)(local_18 >> 8);
    puVar1 = puVar1 + 2;
    uVar2 = uVar2 + 1;
    uVar3 = uVar3 - 1;
  }
  if ((param_3 & 1) != 0) {
    Eeprom_ReadVar(uVar2 & 0xff,&local_18,(int)&local_18 + 2);
    *puVar1 = (char)local_18;
  }
  return (ulonglong)local_18 << 0x20;
}


// ===== 08008a30 Eeprom_Init

/* format when the 0x55AA marker is missing */

uint Eeprom_Init(void)

{
  uint uVar1;
  uint in_r3;
  uint uVar2;
  undefined4 local_10;
  
  uVar1 = DAT_08008a94;
  uVar2 = DAT_08008a90;
  local_10 = in_r3 & 0xffff0000;
  Eeprom_Setup(DAT_08008a90,DAT_08008a94,0x400);
  Eeprom_Read(0,&local_10,2);
  if (((local_10 & 0xff) != 0xaa) || (local_10._1_1_ != 'U')) {
    for (; uVar2 < uVar1; uVar2 = uVar2 + 0x400) {
      Flash_ErasePage(uVar2);
    }
    Eeprom_StartNewPage();
    local_10 = CONCAT22(local_10._2_2_,0x55aa);
    Eeprom_Write(0,&local_10,2);
  }
  return local_10;
}


// ===== 08008a98 crc_data_register_reset

void crc_data_register_reset(void)

{
  *DAT_08008ab8 = *DAT_08008ab8 | 1;
  return;
}


// ===== 08008aaa crc_single_data_calculate

undefined4 crc_single_data_calculate(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08008ab4;
  *DAT_08008ab4 = param_1;
  return *puVar1;
}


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


// ===== 08008c58 Eeprom_ErasePage

longlong Eeprom_ErasePage(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  
  for (uVar2 = param_1; uVar2 < *(int *)(DAT_080091b0 + 0xc) + param_1; uVar2 = uVar2 + 0x400) {
    iVar1 = Flash_ErasePage();
    if (iVar1 != 0) goto LAB_08008c94;
  }
  iVar1 = Flash_ReadWord(param_1);
  if ((iVar1 == -1) && (iVar1 = Flash_ReadWord(param_1 + 4), iVar1 == -1)) {
    return (ulonglong)param_4 << 0x20;
  }
LAB_08008c94:
  return CONCAT44(param_4,0xffffffff);
}


// ===== 08008c9e Eeprom_ProgramVerify

longlong Eeprom_ProgramVerify(int *param_1,int param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = Flash_ProgramWords();
  if (iVar1 == 0) {
    uVar2 = 0;
    while( true ) {
      if (param_3 <= uVar2) {
        return (ulonglong)param_4 << 0x20;
      }
      iVar1 = Flash_ReadWord(param_2);
      if (iVar1 != *param_1) break;
      param_2 = param_2 + 4;
      param_1 = param_1 + 1;
      uVar2 = uVar2 + 4 & 0xff;
    }
  }
  return CONCAT44(param_4,0xffffffff);
}


// ===== 08008cd8 Eeprom_PageTransfer

/* copy live variables to a fresh page (0x8003 on error) */

undefined4 Eeprom_PageTransfer(int param_1)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint local_50;
  byte local_48 [32];
  int local_28;
  
  iVar2 = DAT_080091b0;
  local_28 = param_1;
  for (uVar11 = 0; uVar11 = uVar11 & 0xffff, uVar11 < 0x20; uVar11 = uVar11 + 1) {
    local_48[uVar11] = 0;
  }
  local_50 = local_28 + *(int *)(DAT_080091b0 + 0xc);
  if (*(uint *)(DAT_080091b0 + 8) <= local_50) {
    local_50 = *(uint *)(DAT_080091b0 + 4);
  }
  iVar4 = Eeprom_ErasePage(local_50);
  piVar3 = DAT_080091b4;
  if (iVar4 != 0) {
    return 0x8003;
  }
  uVar11 = *(uint *)(iVar2 + 0xc);
  iVar4 = local_28 + uVar11;
  uVar8 = local_50 + 8;
  iVar9 = 0x20 - (uVar8 & 0x7f);
  uVar10 = 0;
  uVar12 = 0;
  do {
    iVar4 = iVar4 + -4;
    if (((uVar11 >> 2) - 2 & 0xffff) <= (uVar12 & 0xffff)) {
      if (uVar10 != 0) {
        iVar4 = Eeprom_ProgramVerify(piVar3,uVar8,(uVar10 & 0x3f) << 2);
        if (iVar4 != 0) {
          return 0x8004;
        }
        uVar8 = uVar8 + uVar10 * 4;
      }
      iVar4 = Flash_ReadWord(local_28);
      *piVar3 = iVar4 + 1;
      iVar4 = Eeprom_ProgramVerify(piVar3,local_50,4);
      if (iVar4 == 0) {
        *piVar3 = 0;
        iVar4 = Eeprom_ProgramVerify(piVar3,local_28 + 4,4);
        if (iVar4 == 0) {
          *(uint *)(iVar2 + 0x10) = local_50;
          *(uint *)(iVar2 + 0x14) = uVar8;
          if (uVar8 < (uint)(*(int *)(iVar2 + 0x10) + *(int *)(iVar2 + 0xc))) {
            return 0;
          }
          return 0x8007;
        }
      }
      return 0x8004;
    }
    uVar5 = Flash_ReadWord(iVar4);
    uVar6 = uVar5 >> 0x18;
    iVar7 = (int)uVar6 >> 3;
    uVar13 = 1 << (uVar6 + iVar7 * -8 & 0xff);
    bVar1 = local_48[iVar7];
    if (((bVar1 & uVar13) == 0) && (uVar6 != 0xff)) {
      piVar3[uVar10] = uVar5;
      uVar10 = uVar10 + 1;
      local_48[iVar7] = (byte)uVar13 | bVar1;
      iVar9 = iVar9 + -4;
      if (iVar9 == 0) {
        iVar9 = Eeprom_ProgramVerify(piVar3,uVar8,uVar10 * 4 & 0xff);
        if (iVar9 != 0) {
          return 0x8004;
        }
        uVar8 = uVar8 + uVar10 * 4;
        iVar9 = 0x80;
        uVar10 = 0;
      }
    }
    uVar12 = (uVar12 & 0xffff) + 1;
  } while( true );
}


// ===== 08008e28 Eeprom_PageIsReceiving

undefined4 Eeprom_PageIsReceiving(int param_1)

{
  int iVar1;
  
  iVar1 = Flash_ReadWord();
  if ((iVar1 == -1) || (iVar1 = Flash_ReadWord(param_1 + 4), iVar1 != -1)) {
    return 0;
  }
  return 1;
}


// ===== 08008e4a Eeprom_PageIsValid

undefined4 Eeprom_PageIsValid(int param_1)

{
  int iVar1;
  
  iVar1 = Flash_ReadWord();
  if ((iVar1 == -1) || (iVar1 = Flash_ReadWord(param_1 + 4), iVar1 == -1)) {
    return 0;
  }
  return 1;
}


// ===== 08008e6c Eeprom_CountReceivingPages

char Eeprom_CountReceivingPages(void)

{
  int iVar1;
  int iVar2;
  char cVar3;
  uint uVar4;
  
  iVar1 = DAT_080091b0;
  cVar3 = '\0';
  for (uVar4 = *(uint *)(DAT_080091b0 + 4); uVar4 < *(uint *)(iVar1 + 8);
      uVar4 = uVar4 + *(int *)(iVar1 + 0xc)) {
    iVar2 = Eeprom_PageIsReceiving(uVar4);
    if (iVar2 != 0) {
      cVar3 = cVar3 + '\x01';
    }
  }
  return cVar3;
}


// ===== 08008e92 Eeprom_CountValidPages

char Eeprom_CountValidPages(void)

{
  int iVar1;
  int iVar2;
  char cVar3;
  uint uVar4;
  
  iVar1 = DAT_080091b0;
  cVar3 = '\0';
  for (uVar4 = *(uint *)(DAT_080091b0 + 4); uVar4 < *(uint *)(iVar1 + 8);
      uVar4 = uVar4 + *(int *)(iVar1 + 0xc)) {
    iVar2 = Eeprom_PageIsValid(uVar4);
    if (iVar2 != 0) {
      cVar3 = cVar3 + '\x01';
    }
  }
  return cVar3;
}


// ===== 08008eb8 Eeprom_FindFreeSlot

int Eeprom_FindFreeSlot(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = *(uint *)(DAT_080091b0 + 0xc);
  iVar3 = *(int *)(DAT_080091b0 + 0x10) + 8;
  uVar4 = 0;
  while (((uVar4 & 0xffff) < ((uVar2 >> 2) - 2 & 0xffff) &&
         (iVar1 = Flash_ReadWord(iVar3), iVar1 != -1))) {
    iVar3 = iVar3 + 4;
    uVar4 = (uVar4 & 0xffff) + 1;
  }
  return iVar3;
}


// ===== 08008ee8 Eeprom_FindNewestPage

uint Eeprom_FindNewestPage(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  iVar1 = DAT_080091b0;
  uVar5 = 0;
  uVar6 = 0xffffffff;
  for (uVar4 = *(uint *)(DAT_080091b0 + 4); uVar4 < *(uint *)(iVar1 + 8);
      uVar4 = uVar4 + *(int *)(iVar1 + 0xc)) {
    iVar2 = Eeprom_PageIsValid(uVar4);
    if ((iVar2 != 0) && (uVar3 = Flash_ReadWord(uVar4), uVar5 < uVar3)) {
      uVar5 = Flash_ReadWord(uVar4);
      uVar6 = uVar4;
    }
  }
  return uVar6;
}


// ===== 08008f28 Eeprom_Setup

/* (start, end, page size 0x400) */

undefined8 Eeprom_Setup(uint param_1,uint param_2,undefined4 param_3)

{
  uint uVar1;
  bool bVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int local_20 [2];
  
  puVar3 = DAT_080091b0;
  *(uint *)(DAT_080091b0 + 4) = param_1 & 0xfffff800;
  *(uint *)(puVar3 + 8) = param_2 & 0xfffff800;
  *(undefined4 *)(puVar3 + 0xc) = param_3;
  iVar4 = Eeprom_CountReceivingPages();
  if (iVar4 == 0) {
    iVar4 = Eeprom_CountValidPages();
    if (iVar4 == 0) {
      iVar4 = Eeprom_ErasePage(*(undefined4 *)(puVar3 + 4));
      if (iVar4 != 0) {
LAB_0800901a:
        uVar5 = 3;
        goto LAB_08008f78;
      }
      local_20[0] = 0;
      iVar4 = Eeprom_ProgramVerify(local_20,*(undefined4 *)(puVar3 + 4),4);
      if (iVar4 != 0) {
LAB_08009036:
        uVar5 = 4;
        goto LAB_08008f78;
      }
      *(int *)(puVar3 + 0x10) = *(int *)(puVar3 + 4);
      *(int *)(puVar3 + 0x14) = *(int *)(puVar3 + 4) + 8;
    }
    else {
      iVar4 = Eeprom_FindNewestPage();
      local_20[0] = Flash_ReadWord();
      local_20[0] = local_20[0] + 1;
      uVar7 = iVar4 + *(int *)(puVar3 + 0xc);
      if (*(uint *)(puVar3 + 8) <= uVar7) {
        uVar7 = *(uint *)(puVar3 + 4);
      }
      iVar4 = Eeprom_ErasePage(uVar7);
      if (iVar4 != 0) goto LAB_0800901a;
      iVar4 = Eeprom_ProgramVerify(local_20,uVar7,4);
      if (iVar4 != 0) goto LAB_08009036;
      *(uint *)(puVar3 + 0x10) = uVar7;
      *(uint *)(puVar3 + 0x14) = uVar7 + 8;
    }
  }
  else if (iVar4 == 1) {
    uVar7 = *(uint *)(puVar3 + 4);
    while ((uVar7 < *(uint *)(puVar3 + 8) && (iVar4 = Eeprom_PageIsReceiving(uVar7), iVar4 == 0))) {
      uVar7 = uVar7 + *(int *)(puVar3 + 0xc);
    }
    uVar1 = uVar7;
    if (uVar7 == *(uint *)(puVar3 + 4)) {
      uVar1 = *(uint *)(puVar3 + 8);
    }
    iVar8 = uVar1 - *(int *)(puVar3 + 0xc);
    iVar4 = Eeprom_PageIsValid(iVar8);
    if (iVar4 == 0) {
      *(uint *)(puVar3 + 0x10) = uVar7;
      uVar5 = Eeprom_FindFreeSlot();
      *(undefined4 *)(puVar3 + 0x14) = uVar5;
    }
    else {
      iVar4 = Flash_ReadWord(iVar8);
      iVar6 = Flash_ReadWord(uVar7);
      if (iVar4 == iVar6 + -1) {
        *(uint *)(puVar3 + 0x10) = uVar7;
        uVar5 = Eeprom_FindFreeSlot();
        *(undefined4 *)(puVar3 + 0x14) = uVar5;
      }
      else {
        iVar4 = Eeprom_ErasePage(uVar7);
        if (iVar4 != 0) goto LAB_0800901a;
        local_20[0] = Flash_ReadWord(iVar8);
        local_20[0] = local_20[0] + 1;
        iVar4 = Eeprom_ProgramVerify(local_20,uVar7,4);
        if (iVar4 != 0) goto LAB_08009036;
        *(uint *)(puVar3 + 0x10) = uVar7;
        *(uint *)(puVar3 + 0x14) = uVar7 + 8;
      }
    }
  }
  else {
    if (iVar4 != 2) {
      uVar5 = 5;
      goto LAB_08008f78;
    }
    bVar2 = false;
    for (uVar7 = *(uint *)(puVar3 + 4); uVar7 < *(uint *)(puVar3 + 8);
        uVar7 = uVar7 + *(int *)(puVar3 + 0xc)) {
      iVar4 = Eeprom_PageIsReceiving(uVar7);
      if ((iVar4 != 0) && (iVar4 = Flash_ReadWord(*(int *)(puVar3 + 0xc) + uVar7 + -4), iVar4 != -1)
         ) {
        bVar2 = true;
        break;
      }
    }
    if (!bVar2) {
      uVar5 = 8;
      goto LAB_08008f78;
    }
    *(uint *)(puVar3 + 0x10) = uVar7;
    *(uint *)(puVar3 + 0x14) = *(int *)(puVar3 + 0xc) + uVar7;
  }
  *puVar3 = 1;
  uVar5 = 0;
LAB_08008f78:
  return CONCAT44(local_20[0],uVar5);
}


// ===== 08009096 Eeprom_WriteVar

/* (id << 24) | value records */

undefined8 Eeprom_WriteVar(int param_1,uint param_2)

{
  char *pcVar1;
  int iVar2;
  uint local_18 [2];
  
  pcVar1 = DAT_080091b0;
  if (*DAT_080091b0 == '\0') {
    return CONCAT44(local_18[0],1);
  }
  if (0xfe < param_1) {
    return CONCAT44(local_18[0],2);
  }
  if ((*(uint *)(DAT_080091b0 + 0x14) <
       (uint)(*(int *)(DAT_080091b0 + 0xc) + *(int *)(DAT_080091b0 + 0x10))) ||
     (iVar2 = Eeprom_PageTransfer(), iVar2 == 0)) {
    local_18[0] = param_2 | param_1 << 0x18;
    iVar2 = Eeprom_ProgramVerify(local_18,*(undefined4 *)(pcVar1 + 0x14),4);
    if (iVar2 != 0) {
      return CONCAT44(local_18[0],4);
    }
    *(int *)(pcVar1 + 0x14) = *(int *)(pcVar1 + 0x14) + 4;
    iVar2 = 0;
  }
  return CONCAT44(local_18[0],iVar2);
}


// ===== 080090e8 Eeprom_ReadVar

undefined8 Eeprom_ReadVar(uint param_1,undefined2 *param_2,undefined1 *param_3,undefined4 param_4)

{
  char *pcVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  
  pcVar1 = DAT_080091b0;
  if (*DAT_080091b0 == '\0') {
    uVar3 = 1;
  }
  else if (param_1 == 0xff) {
    uVar3 = 2;
  }
  else {
    *param_3 = 0;
    *param_2 = 0xffff;
    uVar4 = *(uint *)(pcVar1 + 0x14);
    do {
      uVar4 = uVar4 - 4;
      if (uVar4 < *(int *)(pcVar1 + 0x10) + 8U) goto LAB_0800913e;
      uVar5 = Flash_ReadWord(uVar4);
    } while (uVar5 >> 0x18 != param_1);
    uVar2 = Flash_ReadWord(uVar4);
    *param_2 = uVar2;
    *param_3 = 1;
LAB_0800913e:
    uVar3 = 0;
  }
  return CONCAT44(param_4,uVar3);
}


// ===== 08009144 Eeprom_StartNewPage

longlong Eeprom_StartNewPage(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 in_r3;
  uint uVar3;
  uint local_10;
  
  pcVar1 = DAT_080091b0;
  if (*DAT_080091b0 == '\0') {
    return CONCAT44(in_r3,1);
  }
  local_10 = 0;
  iVar2 = Eeprom_ProgramVerify(&local_10,*(int *)(DAT_080091b0 + 0x10) + 4,4);
  if (iVar2 != 0) {
    return CONCAT44(local_10,4);
  }
  uVar3 = *(int *)(pcVar1 + 0x10) + *(int *)(pcVar1 + 0xc);
  if (*(uint *)(pcVar1 + 8) <= uVar3) {
    uVar3 = *(uint *)(pcVar1 + 4);
  }
  iVar2 = Eeprom_ErasePage(uVar3);
  if (iVar2 != 0) {
    return CONCAT44(local_10,3);
  }
  iVar2 = Flash_ReadWord(*(undefined4 *)(pcVar1 + 0x10));
  local_10 = iVar2 + 1;
  iVar2 = Eeprom_ProgramVerify(&local_10,uVar3,4);
  if (iVar2 == 0) {
    *(uint *)(pcVar1 + 0x10) = uVar3;
    *(uint *)(pcVar1 + 0x14) = uVar3 + 8;
    return (ulonglong)local_10 << 0x20;
  }
  return CONCAT44(local_10,4);
}


// ===== 080091b8 Flash_ErasePage

uint Flash_ErasePage(int param_1)

{
  int iVar1;
  
  if ((uint)(DAT_08009254 + param_1) < 0x801) {
    fmc_unlock();
    fmc_flag_clear(0x34);
    iVar1 = fmc_page_erase(param_1);
    fmc_lock();
    return ~-(uint)(iVar1 == 0) >> 0x1f;
  }
  return 1;
}


// ===== 080091ec Flash_ReadWord

undefined4 Flash_ReadWord(undefined4 *param_1)

{
  if ((uint)(DAT_08009254 + (int)param_1) < 0x801) {
    return *param_1;
  }
  return 0;
}


// ===== 080091fe Flash_ProgramWords

undefined8 Flash_ProgramWords(undefined4 *param_1,int param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((uint)(DAT_08009254 + param_2) < 0x801) {
    if ((DAT_08009254 + param_3 + param_2 < 0x801) && ((param_3 & 3) == 0)) {
      fmc_unlock();
      fmc_flag_clear(0x34);
      do {
        if (param_3 == 0) {
LAB_0800924a:
          fmc_lock();
          return CONCAT44(param_4,uVar2);
        }
        iVar1 = fmc_word_program(param_2,*param_1);
        if (iVar1 != 0) {
          uVar2 = 1;
          goto LAB_0800924a;
        }
        param_1 = param_1 + 1;
        param_2 = param_2 + 4;
        param_3 = param_3 - 4;
      } while( true );
    }
  }
  return CONCAT44(param_4,1);
}


// ===== 08009258 fmc_unlock

void fmc_unlock(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08009310;
  if ((int)(DAT_08009310[3] << 0x18) < 0) {
    *DAT_08009310 = DAT_08009314;
    *puVar1 = DAT_08009318;
  }
  return;
}


// ===== 08009270 fmc_lock

void fmc_lock(void)

{
  *DAT_0800931c = *DAT_0800931c | 0x80;
  return;
}


// ===== 0800927e fmc_page_erase

void fmc_page_erase(uint param_1)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = fmc_ready_wait(0xf0000);
  puVar1 = DAT_0800931c;
  if (iVar2 == 0) {
    *DAT_0800931c = *DAT_0800931c | 2;
    puVar1[1] = param_1;
    *puVar1 = *puVar1 | 0x40;
    fmc_ready_wait(0xf0000);
    *puVar1 = *puVar1 & 0xfffffffd;
  }
  return;
}


// ===== 080092b6 fmc_word_program

void fmc_word_program(undefined4 *param_1,undefined4 param_2)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = fmc_ready_wait(0xf0000);
  puVar1 = DAT_0800931c;
  if (iVar2 == 0) {
    *DAT_0800931c = *DAT_0800931c | 1;
    *param_1 = param_2;
    fmc_ready_wait(0xf0000);
    *puVar1 = *puVar1 & 0xfffffffe;
  }
  return;
}


// ===== 080092e6 fmc_flag_clear

void fmc_flag_clear(undefined4 param_1)

{
  *DAT_08009320 = param_1;
  return;
}


// ===== 080092ec fmc_state_get

undefined4 fmc_state_get(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (*DAT_08009320 << 0x1f < 0) {
    return 1;
  }
  if (*DAT_08009320 << 0x1b < 0) {
    return 3;
  }
  if (*DAT_08009320 << 0x1d < 0) {
    uVar1 = 2;
  }
  return uVar1;
}


// ===== 08009324 fmc_ready_wait

int fmc_ready_wait(int param_1)

{
  int iVar1;
  
  do {
    iVar1 = fmc_state_get();
    param_1 = param_1 + -1;
    if (iVar1 != 1) break;
  } while (param_1 != 0);
  if (iVar1 == 1) {
    iVar1 = 4;
  }
  return iVar1;
}


// ===== 08009366 Boot_InfoTable

/* bootloader info table via vector slot 7 */

uint Boot_InfoTable(void)

{
  uint uVar1;
  
  uVar1 = *DAT_0800979c;
  if ((uVar1 & 3) != 0) {
    return 0x8000000;
  }
  if (uVar1 < 0x8000000) {
    return 0x8000000;
  }
  if (DAT_080097a0 <= uVar1) {
    uVar1 = 0x8000000;
  }
  return uVar1;
}


// ===== 08009392 HostLink_Send

undefined4 HostLink_Send(int param_1,uint param_2)

{
  uint uVar1;
  
  Uart_TxBegin();
  for (uVar1 = 0; (uVar1 & 0xff) < param_2; uVar1 = (uVar1 & 0xff) + 1) {
    Uart_TxPut(*(undefined1 *)(param_1 + (uVar1 & 0xff)));
  }
  Uart_TxFlush();
  return 1;
}


// ===== 080093d6 Boot_SetMagic

/* 5 backup registers */

void Boot_SetMagic(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_080097a4;
  *DAT_080097a4 = param_1;
  puVar1[1] = param_1;
  puVar1[2] = param_1;
  puVar1[3] = param_1;
  puVar1[4] = param_1;
  return;
}


// ===== 080093e6 Boot_EnterBootloader

/* magic 0x1234, NVIC_SystemReset */

void Boot_EnterBootloader(void)

{
  Boot_SetMagic(0x1234);
  DataSynchronizationBarrier(0xf);
  *DAT_08009794 = *DAT_08009794 & 0x700 | DAT_08009798;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 080093f6 HostLink_HandleFrame

/* commands 00, AC, D0, D2, D4, E0, F0, FE */

int HostLink_HandleFrame(undefined1 *param_1)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  char *pcVar7;
  char cVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  int iVar11;
  undefined2 *puVar12;
  uint uVar13;
  undefined1 *puVar14;
  int iVar15;
  undefined1 unaff_r10;
  
  puVar5 = DAT_080097a8;
  cVar8 = param_1[4];
  puVar14 = DAT_080097a8 + 0x21;
  DAT_080097a8[0x34] = cVar8;
  puVar6 = DAT_080097b0;
  uVar4 = DAT_08009790;
  iVar15 = 0;
  uVar9 = 0;
  bVar3 = false;
  bVar2 = false;
  if (cVar8 == '\0') {
    puVar5[4] = 1;
    puVar5[5] = 1;
    puVar5[2] = 2;
    iVar15 = 1;
  }
  else if (cVar8 == -0x54) {
    *(undefined1 *)(DAT_080097b0 + 0x18) = param_1[5];
    *(undefined1 *)((int)puVar6 + 0x31) = param_1[6];
    *(undefined1 *)(puVar6 + 0x19) = param_1[7];
    *(undefined1 *)((int)puVar6 + 0x33) = param_1[8];
    *(undefined1 *)(puVar6 + 0x1a) = param_1[9];
    *(undefined1 *)((int)puVar6 + 0x35) = param_1[10];
    puVar6[0x1b] = 0xaa55;
    uVar10 = Calib_Checksum();
    *puVar6 = uVar10;
    CalibFlash_ErasePage();
    iVar15 = Calib_Save();
    if (iVar15 == 0) {
      puVar5[5] = 0xff;
    }
    else {
      puVar5[5] = 0;
    }
    puVar5[4] = 0xad;
    puVar5[2] = 2;
    iVar15 = 1;
  }
  else if (cVar8 == -0x30) {
    DAT_080097ac[6] = 0x80;
    Link_SetMyAddr(DAT_08009790,0);
  }
  else if (cVar8 == -0x2e) {
    if ((*DAT_080097ac << 0x13 < 0) && (iVar11 = Link_GetMyAddr(DAT_08009790), iVar11 == 0)) {
      Link_SetMyAddr(uVar4,param_1[5]);
      iVar15 = Boot_InfoTable();
      puVar5[4] = 0xd3;
      puVar5[5] = 1;
      puVar5[6] = 0x4e;
      puVar5[7] = 0x4e;
      puVar5[8] = 0x58;
      puVar5[9] = 0x53;
      puVar5[10] = 0x4c;
      puVar5[0xb] = 0x41;
      puVar5[0xc] = 0x56;
      puVar5[0xd] = 0x45;
      puVar5[0xe] = 0;
      puVar5[0xf] = *(undefined1 *)(iVar15 + 0xc);
      puVar5[0x10] = *(undefined1 *)(iVar15 + 0xd);
      puVar5[0x11] = *(undefined1 *)(iVar15 + 0xe);
      puVar5[0x12] = *(undefined1 *)(iVar15 + 0xf);
      puVar5[0x13] = *(undefined1 *)(iVar15 + 0x10);
      puVar5[0x14] = *(undefined1 *)(iVar15 + 0x11);
      puVar5[0x15] = *(undefined1 *)(iVar15 + 0x12);
      puVar5[0x16] = *(undefined1 *)(iVar15 + 0x13);
      puVar5[0x17] = 1;
      *(undefined2 *)(puVar5 + 0x18) = 0;
      puVar5[0x1a] = 8;
      puVar5[0x1b] = 0;
      puVar6 = DAT_080097b0;
      puVar12 = DAT_080097b0 + 0x18;
      if (DAT_080097b0[0x1c] == -0x55ab) {
        puVar5[0x1c] = 0;
      }
      else {
        puVar5[0x1c] = 0xff;
      }
      puVar5[0x1d] = *(undefined1 *)puVar12;
      puVar5[0x1e] = *(undefined1 *)((int)puVar6 + 0x31);
      puVar5[0x1f] = *(undefined1 *)(puVar6 + 0x19);
      puVar5[0x20] = *(undefined1 *)((int)puVar6 + 0x33);
      *puVar14 = *(undefined1 *)(puVar6 + 0x1a);
      puVar5[0x22] = *(undefined1 *)((int)puVar6 + 0x35);
      puVar5[2] = 0x1f;
      iVar15 = 1;
    }
  }
  else if (cVar8 == -0x2c) {
    uVar13 = Link_GetMyAddr(DAT_08009790);
    pcVar7 = DAT_080097b4;
    if (uVar13 == (byte)param_1[1]) {
      bVar2 = true;
      unaff_r10 = param_1[5];
      *DAT_080097b4 = param_1[8];
      pcVar7[1] = param_1[9];
      bVar1 = param_1[0xb];
      *(ushort *)(pcVar7 + 4) = (ushort)bVar1;
      *(ushort *)(pcVar7 + 4) = CONCAT11(bVar1,param_1[10]);
      bVar1 = param_1[7];
      *(ushort *)(pcVar7 + 2) = (ushort)bVar1;
      *(ushort *)(pcVar7 + 2) = CONCAT11(bVar1,param_1[6]);
      iVar11 = DAT_080097b8;
      cVar8 = pcVar7[1];
      if ((((*(char *)(DAT_080097b8 + 2) != *pcVar7) || (*(char *)(DAT_080097b8 + 3) != cVar8)) ||
          ((int)*(short *)(DAT_080097b8 + 0x26) != (uint)*(ushort *)(pcVar7 + 4))) ||
         (*(short *)(DAT_080097b8 + 0x24) != *(short *)(pcVar7 + 2))) {
        *(char *)(DAT_080097b8 + 2) = *pcVar7;
        *(char *)(iVar11 + 3) = cVar8;
        *(undefined2 *)(iVar11 + 0x26) = *(undefined2 *)(pcVar7 + 4);
        *(undefined2 *)(iVar11 + 0x24) = *(undefined2 *)(pcVar7 + 2);
        Settings_Save();
      }
    }
    if (bVar2) {
      if (*DAT_080097b4 == '\x05') {
        iVar15 = SelfTest_IsBusy();
        if (iVar15 == 0) {
          if (*(char *)(DAT_080097bc + 2) == '\0') {
            SelfTest_Request();
            uVar9 = 1;
          }
          else {
            uVar9 = 0xff;
          }
        }
        else {
          uVar9 = SelfTest_Result();
        }
      }
      else {
        iVar15 = SelfTest_IsBusy();
        if (iVar15 != 0) {
          SelfTest_Cancel();
        }
      }
      *puVar5 = param_1[1];
      puVar5[1] = *param_1;
      puVar5[4] = 0xd5;
      iVar15 = Channel_FillStatus(puVar5 + 5,unaff_r10);
      uVar13 = iVar15 + 1U & 0xff;
      puVar5[uVar13 + 4] = uVar9;
      puVar6 = DAT_080097bc;
      uVar13 = uVar13 + 1 & 0xff;
      puVar5[uVar13 + 4] = *(undefined1 *)(DAT_080097bc + 2);
      uVar10 = *puVar6;
      uVar13 = uVar13 + 1 & 0xff;
      puVar5[uVar13 + 4] = (char)uVar10;
      uVar13 = uVar13 + 1 & 0xff;
      puVar5[uVar13 + 4] = (char)((ushort)uVar10 >> 8);
      uVar10 = puVar6[1];
      uVar13 = uVar13 + 1 & 0xff;
      puVar5[uVar13 + 4] = (char)uVar10;
      uVar13 = uVar13 + 1;
      puVar5[(uVar13 & 0xff) + 4] = (char)((ushort)uVar10 >> 8);
      puVar5[2] = (char)uVar13 + '\x01';
      iVar15 = 1;
    }
  }
  else if (cVar8 == -0x20) {
    iVar15 = Boot_InfoTable();
    puVar5[4] = 0xe1;
    puVar5[5] = 0x4e;
    puVar5[6] = 0x58;
    puVar5[7] = 0x53;
    puVar5[8] = 0x4c;
    puVar5[9] = 0x41;
    puVar5[10] = 0x56;
    puVar5[0xb] = 0x45;
    puVar5[0xc] = 0;
    puVar5[0xd] = *(undefined1 *)(iVar15 + 0xc);
    puVar5[0xe] = *(undefined1 *)(iVar15 + 0xd);
    puVar5[0xf] = *(undefined1 *)(iVar15 + 0xe);
    puVar5[0x10] = *(undefined1 *)(iVar15 + 0xf);
    puVar5[0x11] = *(undefined1 *)(iVar15 + 0x10);
    puVar5[0x12] = *(undefined1 *)(iVar15 + 0x11);
    puVar5[0x13] = *(undefined1 *)(iVar15 + 0x12);
    puVar5[0x14] = *(undefined1 *)(iVar15 + 0x13);
    puVar5[0x15] = 1;
    *(undefined2 *)(puVar5 + 0x16) = 0;
    puVar5[0x18] = 8;
    puVar5[0x19] = 0x4e;
    puVar5[0x1a] = 0x58;
    puVar5[0x1b] = 0x53;
    puVar5[0x1c] = 0x4c;
    puVar5[0x1d] = 0x41;
    puVar5[0x1e] = 0x56;
    puVar5[0x1f] = 0x45;
    *(undefined2 *)(puVar5 + 0x20) = 0;
    puVar5[0x22] = 0;
    puVar5[2] = 0x1f;
    iVar15 = 1;
  }
  else if (cVar8 == -0x10) {
    Safety_AllOff();
    bVar3 = true;
  }
  else if (cVar8 == -2) {
    puVar5[4] = 0xff;
    cVar8 = SelfTest_Command(param_1[5],puVar5 + 5);
    puVar5[2] = cVar8 + '\x01';
    iVar15 = 1;
  }
  if (iVar15 != 0) {
    puVar5[1] = *param_1;
    uVar4 = DAT_08009790;
    uVar9 = Link_GetMyAddr(DAT_08009790);
    *puVar5 = uVar9;
    uVar9 = Link_EncodeFrame(uVar4,puVar5,puVar5 + 0x38);
    HostLink_Send(puVar5 + 0x38,uVar9);
    if (puVar5[0x34] == -0x2e) {
      do {
      } while (*DAT_080097c0 < *DAT_080097c0 + 0x32);
      DAT_080097ac[2] = 0x80;
    }
  }
  if (bVar3) {
    do {
    } while (*DAT_080097c0 < *DAT_080097c0 + 100);
    Boot_EnterBootloader();
  }
  return iVar15;
}


// ===== 080097d6 Link_SetMyAddr

void Link_SetMyAddr(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x3d) = param_2;
  return;
}


// ===== 080097dc Link_GetMyAddr

undefined1 Link_GetMyAddr(int param_1)

{
  return *(undefined1 *)(param_1 + 0x3d);
}


// ===== 080097e2 Link_PutByte

undefined1 * Link_PutByte(undefined4 param_1,int param_2,undefined1 *param_3)

{
  undefined1 *puVar1;
  
  *param_3 = (char)param_2;
  puVar1 = param_3 + 1;
  if (param_2 == 0xaa) {
    puVar1 = param_3 + 2;
    param_3[1] = 0xaa;
  }
  return puVar1;
}


// ===== 080097f4 Link_EncodeFrame

int Link_EncodeFrame(undefined4 param_1,char *param_2,undefined1 *param_3)

{
  undefined4 uVar1;
  int iVar2;
  byte bVar3;
  char cVar4;
  uint uVar5;
  
  bVar3 = param_2[1] & 0xfU | *param_2 << 4;
  *param_3 = 0xaa;
  uVar1 = Link_PutByte(param_1,bVar3,param_3 + 1);
  uVar1 = Link_PutByte(param_1,param_2[2],uVar1);
  cVar4 = param_2[2] + bVar3;
  for (uVar5 = 0; uVar5 < (byte)param_2[2]; uVar5 = uVar5 + 1) {
    cVar4 = param_2[uVar5 + 4] + cVar4;
    uVar1 = Link_PutByte(param_1,param_2[uVar5 + 4],uVar1);
  }
  iVar2 = Link_PutByte(param_1,cVar4,uVar1);
  return iVar2 - (int)param_3;
}


// ===== 08009860 Link_ParseByte

undefined1 * Link_ParseByte(undefined1 *param_1,uint param_2)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  
  pcVar4 = param_1 + 0x34;
  if (param_2 == 0xaa) {
    iVar3 = (byte)param_1[0x3e] + 1;
    param_1[0x3e] = (char)iVar3;
    if (iVar3 * -0x80000000 < 0) {
      return (undefined1 *)0x0;
    }
  }
  else {
    if ((int)((uint)(byte)param_1[0x3e] << 0x1f) < 0) {
      *pcVar4 = '\x01';
    }
    param_1[0x3e] = 0;
  }
  cVar1 = (char)param_2;
  switch(*pcVar4) {
  case '\0':
    break;
  case '\x01':
    uVar5 = param_2 & 0xf;
    if ((uVar5 == (byte)param_1[0x3d]) || (uVar5 == 0)) {
      *pcVar4 = '\x02';
      param_1[1] = (char)uVar5;
      *param_1 = (char)(param_2 >> 4);
      param_1[0x3c] = cVar1;
    }
    else {
      *pcVar4 = '\0';
    }
    break;
  case '\x02':
    *(undefined4 *)(param_1 + 0x38) = 0;
    param_1[2] = cVar1;
    param_1[0x3c] = cVar1 + param_1[0x3c];
    *pcVar4 = '\x03';
    break;
  case '\x03':
    param_1[*(int *)(param_1 + 0x38) + 4] = cVar1;
    param_1[0x3c] = cVar1 + param_1[0x3c];
    iVar3 = *(int *)(param_1 + 0x38);
    *(uint *)(param_1 + 0x38) = iVar3 + 1U;
    if ((uint)(byte)param_1[2] <= iVar3 + 1U) {
      *pcVar4 = '\x04';
    }
    break;
  case '\x04':
    if (param_2 == (byte)param_1[0x3c]) {
      *pcVar4 = '\x05';
    }
    else {
      *pcVar4 = '\0';
    }
    break;
  default:
    *pcVar4 = '\0';
  }
  puVar2 = (undefined1 *)0x0;
  if (*pcVar4 == '\x05') {
    *pcVar4 = '\0';
    puVar2 = param_1;
  }
  return puVar2;
}


// ===== 0800991c Uart_DmaSend

/* DMA channel 1 -> USART0 TX */

void Uart_DmaSend(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  uint *puVar2;
  
  dma_channel_disable(1);
  dma_interrupt_flag_clear(1);
  puVar1 = DAT_08009a6c;
  *DAT_08009a6c = param_2;
  puVar1[2] = param_1;
  dma_channel_enable(1);
  puVar2 = (uint *)(DAT_08009a70 + 8);
  *puVar2 = *puVar2 & 0xffffff7f;
  *puVar2 = *puVar2 | 0x80;
  return;
}


// ===== 08009948 Uart_TxBegin

void Uart_TxBegin(void)

{
  *DAT_08009a74 = 0;
  return;
}


// ===== 08009950 Uart_TxFlush

void Uart_TxFlush(void)

{
  Uart_DmaSend(DAT_08009a78,*DAT_08009a74);
  return;
}


// ===== 08009958 Uart_TxPut

void Uart_TxPut(undefined1 param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = DAT_08009a74;
  bVar1 = *DAT_08009a74;
  *(undefined1 *)(DAT_08009a78 + (uint)bVar1) = param_1;
  *pbVar2 = bVar1 + 1;
  return;
}


// ===== 08009966 HostLink_PollRx

/* drain RX DMA ring (main loop, 1 ms) */

int * HostLink_PollRx(void)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  int *in_r3;
  int iVar4;
  
  puVar1 = DAT_08009a80;
  if (-1 < *DAT_08009a7c << 0x1f) {
    return DAT_08009a7c;
  }
  iVar4 = DAT_08009a7c[1];
  if (DAT_08009a80[1] == iVar4) {
    while (puVar2 = (undefined1 *)*puVar1, puVar2 != (undefined1 *)((int)puVar1 + (0x48 - iVar4))) {
      *puVar1 = puVar2 + 1;
      iVar3 = Link_ParseByte(DAT_08009a84,*puVar2);
      if (iVar3 != 0) {
        HostLink_HandleFrame();
      }
      if ((undefined4 *)*puVar1 == puVar1 + 0x12) {
        *puVar1 = puVar1 + 2;
      }
    }
  }
  else {
    DAT_08009a80[1] = iVar4;
  }
  return in_r3;
}


// ===== 08009970 HostLink_PollRx2

undefined4 HostLink_PollRx2(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  
  puVar1 = DAT_08009a80;
  iVar4 = *(int *)(param_1 + 4);
  if (DAT_08009a80[1] == iVar4) {
    while (puVar2 = (undefined1 *)*puVar1, puVar2 != (undefined1 *)((int)puVar1 + (0x48 - iVar4))) {
      *puVar1 = puVar2 + 1;
      iVar3 = Link_ParseByte(DAT_08009a84,*puVar2);
      if (iVar3 != 0) {
        HostLink_HandleFrame();
      }
      if ((undefined4 *)*puVar1 == puVar1 + 0x12) {
        *puVar1 = puVar1 + 2;
      }
    }
  }
  else {
    DAT_08009a80[1] = iVar4;
  }
  return param_4;
}


// ===== 080099b4 HostLink_DmaInit

void HostLink_DmaInit(void)

{
  uint *puVar1;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  rcu_periph_clock_enable(0x500);
  dma_deinit(1);
  local_10 = 1;
  local_1c = 1;
  local_14 = 0;
  local_18 = 0;
  local_c = 4;
  local_28 = DAT_08009a88;
  local_20 = 1;
  local_24 = 0;
  local_8 = 0;
  __aeabi_memcpy4(&uStack_4c,&local_28,0x24);
  dma_init(1,uStack_4c,uStack_48,uStack_44);
  dma_circulation_disable(1);
  dma_memory_to_memory_disable(1);
  *DAT_08009a6c = 0;
  dma_deinit(2);
  local_10 = 0;
  local_1c = DAT_08009a8c;
  local_c = 0x40;
  local_28 = DAT_08009a90;
  __aeabi_memcpy4(&uStack_4c,&local_28,0x24);
  dma_init(2,uStack_4c,uStack_48,uStack_44);
  dma_circulation_enable(2);
  dma_memory_to_memory_disable(2);
  dma_channel_enable(2);
  puVar1 = (uint *)(DAT_08009a70 + 8);
  *puVar1 = *puVar1 & 0xffffffbf;
  *puVar1 = *puVar1 | 0x40;
  return;
}


// ===== 08009a54 HostLink_Init

void HostLink_Init(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08009a70;
  HostUart_Init(DAT_08009a70);
  HostLink_DmaInit();
  *puVar1 = *puVar1 | 1;
  return;
}


// ===== 08009aa4 usart_deinit

void usart_deinit(int param_1)

{
  uint uVar1;
  uint *puVar2;
  
  if (param_1 == DAT_08009b30) {
    rcu_periph_reset_enable(0x411);
    uVar1 = 0x411;
  }
  else {
    if (param_1 != DAT_08009b34) {
      return;
    }
    rcu_periph_reset_enable(0x30e);
    uVar1 = 0x30e;
  }
  puVar2 = (uint *)((int)&DAT_40021000 + (uVar1 >> 6));
  *puVar2 = *puVar2 & ~(1 << (uVar1 & 0x1f));
  return;
}


// ===== 08009adc usart_baudrate_set

undefined4 usart_baudrate_set(int *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 == DAT_08009b30) {
    iVar1 = rcu_clock_freq_get(2);
  }
  else if (param_1 == DAT_08009b34) {
    iVar1 = rcu_clock_freq_get(6);
  }
  if (*param_1 << 0x10 < 0) {
    param_2 = ((param_2 >> 1) + iVar1 * 2) / param_2;
    param_1[3] = (param_2 & 0xf) >> 1 | param_2 & 0xfff0;
    return param_4;
  }
  param_1[3] = ((param_2 >> 1) + iVar1) / param_2 & 0xffff;
  return param_4;
}


// ===== 08009b42 usart_transmit_config

void usart_transmit_config(uint *param_1,uint param_2)

{
  *param_1 = *param_1 & 0xfffffff7;
  *param_1 = param_2 | *param_1;
  return;
}


// ===== 08009b54 usart_receive_config

void usart_receive_config(uint *param_1,uint param_2)

{
  *param_1 = *param_1 & 0xfffffffb;
  *param_1 = param_2 | *param_1;
  return;
}


// ===== 08009b90 HostUart_Init

/* USART0 PA9/PA10 AF1, 115200 baud */

void HostUart_Init(uint *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short *psVar1;
  
  rcu_periph_clock_enable(0x511);
  psVar1 = DAT_08009c24;
  rcu_periph_clock_enable((int)*DAT_08009c24);
  gpio_af_set(&DAT_48000000,1,*(undefined4 *)(psVar1 + 2));
  gpio_af_set(&DAT_48000000,1,*(undefined4 *)(psVar1 + 4));
  gpio_mode_set(&DAT_48000000,2,1,*(undefined4 *)(psVar1 + 2),param_4);
  gpio_output_options_set(&DAT_48000000,0,1,*(undefined4 *)(psVar1 + 2));
  gpio_mode_set(&DAT_48000000,2,1,*(undefined4 *)(psVar1 + 4));
  gpio_output_options_set(&DAT_48000000,0,1,*(undefined4 *)(psVar1 + 4));
  usart_deinit(param_1);
  usart_baudrate_set(param_1,0x1c200);
  usart_transmit_config(param_1,8);
  usart_receive_config(param_1,4);
  *param_1 = *param_1 | 1;
  return;
}


// ===== 08009c28 NVIC_SetPriority

/* CMSIS */

void NVIC_SetPriority(uint param_1,char param_2)

{
  if ((int)param_1 < 0) {
    *(char *)(DAT_08009d98 + (param_1 & 0xf) + -4) = param_2 << 4;
    return;
  }
  *(char *)(DAT_08009d9c + param_1) = param_2 << 4;
  return;
}


// ===== 08009c42 SysTick_Config

/* CMSIS */

undefined4 SysTick_Config(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08009da0;
  if (param_1 - 1U < 0x1000000) {
    DAT_08009da0[1] = param_1 - 1U;
    NVIC_SetPriority(0xffffffff,0xf);
    puVar1[2] = 0;
    *puVar1 = 7;
    return 0;
  }
  return 1;
}


// ===== 08009c6a SysTick_Handler

/* 1 ms tick: 10/100/1000 ms flags, LED patterns, output pins */

void SysTick_Handler(void)

{
  byte bVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  byte *pbVar4;
  undefined4 *puVar5;
  undefined1 *puVar6;
  uint extraout_r2;
  uint uVar7;
  undefined4 extraout_r3;
  undefined4 uVar8;
  int iVar9;
  undefined4 uVar10;
  
  puVar6 = DAT_08009da4;
  *(int *)(DAT_08009da4 + 4) = *(int *)(DAT_08009da4 + 4) + 1;
  puVar6[3] = 1;
  if (*(uint *)(puVar6 + 4) == (*(uint *)(puVar6 + 4) / 10) * 10) {
    puVar6[2] = 1;
  }
  if (*(uint *)(puVar6 + 4) % 100 == 0) {
    puVar6[1] = 1;
  }
  uVar7 = *(uint *)(puVar6 + 4) / 1000;
  uVar8 = 1000;
  if (*(uint *)(puVar6 + 4) % 1000 == 0) {
    *puVar6 = 1;
  }
  uVar10 = 1000;
  for (iVar9 = 0; puVar2 = DAT_080064c8, iVar9 < 8; iVar9 = iVar9 + 1) {
    Led_Tick(iVar9,1,uVar7,uVar8,uVar10);
    uVar7 = extraout_r2;
    uVar8 = extraout_r3;
  }
  DAT_080064c8[4] = 4;
  puVar2[4] = 0x1000;
  puVar2[4] = 0x200;
  puVar3 = DAT_080064cc;
  DAT_080064cc[4] = 0x8000;
  puVar5 = DAT_080064d4;
  pbVar4 = DAT_080064d0;
  bVar1 = DAT_080064d0[8];
  if (bVar1 == 0) {
    if ((int)((uint)*DAT_080064d0 << 0x1f) < 0) {
      puVar3[4] = 0x10;
    }
    else {
      *puVar3 = 0x10;
    }
    if ((int)((uint)*pbVar4 << 0x1e) < 0) {
      puVar3[4] = 0x20;
    }
    else {
      *puVar3 = 0x20;
    }
    puVar2 = DAT_080064d4;
    if ((int)((uint)pbVar4[1] << 0x1f) < 0) {
      DAT_080064d4[4] = 0x40;
    }
    else {
      *DAT_080064d4 = 0x40;
    }
    if ((int)((uint)pbVar4[1] << 0x1e) < 0) {
      puVar2[4] = 0x80;
    }
    else {
      *puVar2 = 0x80;
    }
    *puVar3 = 0x8000;
  }
  else if (bVar1 == 1) {
    if ((int)((uint)DAT_080064d0[2] << 0x1f) < 0) {
      puVar3[4] = 0x10;
    }
    else {
      *puVar3 = 0x10;
    }
    if ((int)((uint)pbVar4[2] << 0x1e) < 0) {
      puVar3[4] = 0x20;
    }
    else {
      *puVar3 = 0x20;
    }
    puVar3 = DAT_080064d4;
    if ((int)((uint)pbVar4[3] << 0x1f) < 0) {
      DAT_080064d4[4] = 0x40;
    }
    else {
      *DAT_080064d4 = 0x40;
    }
    if ((int)((uint)pbVar4[3] << 0x1e) < 0) {
      puVar3[4] = 0x80;
    }
    else {
      *puVar3 = 0x80;
    }
    *puVar2 = 0x200;
  }
  else if (bVar1 == 2) {
    if ((int)((uint)DAT_080064d0[4] << 0x1f) < 0) {
      puVar3[4] = 0x10;
    }
    else {
      *puVar3 = 0x10;
    }
    if ((int)((uint)pbVar4[4] << 0x1e) < 0) {
      puVar3[4] = 0x20;
    }
    else {
      *puVar3 = 0x20;
    }
    puVar3 = DAT_080064d4;
    if ((int)((uint)pbVar4[5] << 0x1f) < 0) {
      DAT_080064d4[4] = 0x40;
    }
    else {
      *DAT_080064d4 = 0x40;
    }
    if ((int)((uint)pbVar4[5] << 0x1e) < 0) {
      puVar3[4] = 0x80;
    }
    else {
      *puVar3 = 0x80;
    }
    *puVar2 = 0x1000;
  }
  else {
    if ((int)((uint)DAT_080064d0[6] << 0x1f) < 0) {
      DAT_080064d4[4] = 0x40;
    }
    else {
      *DAT_080064d4 = 0x40;
    }
    if ((int)((uint)pbVar4[6] << 0x1e) < 0) {
      puVar5[4] = 0x80;
    }
    else {
      *puVar5 = 0x80;
    }
    if ((int)((uint)pbVar4[7] << 0x1f) < 0) {
      puVar3[4] = 0x10;
    }
    else {
      *puVar3 = 0x10;
    }
    if ((int)((uint)pbVar4[7] << 0x1e) < 0) {
      puVar3[4] = 0x20;
    }
    else {
      *puVar3 = 0x20;
    }
    *puVar2 = 4;
  }
  pbVar4[8] = bVar1 + 1;
  if (3 < (byte)(bVar1 + 1)) {
    pbVar4[8] = 0;
  }
  return;
}


// ===== 08009cc2 Watchdog_Init

/* IRC40K, FWDGT reload 0x753, prescaler /64 */

void Watchdog_Init(void)

{
  rcu_osci_on(0x900);
  rcu_osci_stab_wait(0x900);
  *DAT_08009da8 = 0x5555;
  fwdgt_config(0x753,4);
  fwdgt_counter_reload();
  *DAT_08009e20 = 0xcccc;
  return;
}


// ===== 08009cf2 Board_Init

void Board_Init(void)

{
  Watchdog_Init();
  PowerHw_PwmInit();
  Calib_Load();
  Board_GpioInit();
  Adc_Init();
  HostLink_Init();
  rcu_periph_clock_enable(0x80f);
  rcu_periph_clock_enable(0x71c);
  *DAT_08009aa0 = *DAT_08009aa0 | 0x100;
  return;
}


// ===== 08009d14 main

/* bare-metal super-loop */

void main(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(DAT_08009dac);
  }
  Board_Init(DAT_08009dac);
  App_InitChannels();
  PowerHw_Init();
  SysTick_Config(*DAT_08009db0 / 1000);
  iVar2 = DAT_08009da4;
  do {
    if (*DAT_08009db4 != '\0') {
      *DAT_08009db4 = '\0';
      Adc_Process();
    }
    if (*(char *)(iVar2 + 3) != '\0') {
      *(undefined1 *)(iVar2 + 3) = 0;
      HostLink_PollRx();
    }
    if (*(char *)(iVar2 + 2) != '\0') {
      *(undefined1 *)(iVar2 + 2) = 0;
      iVar3 = SelfTest_IsActive();
      if (iVar3 == 0) {
        PowerHw_Task10ms(10);
      }
      SelfTest_Process(10);
    }
    if (*(char *)(iVar2 + 1) != '\0') {
      *(undefined1 *)(iVar2 + 1) = 0;
      iVar3 = SelfTest_IsActive();
      if (iVar3 == 0) {
        ChannelGroup_Process100ms(DAT_08009db8,100);
      }
    }
    fwdgt_counter_reload();
  } while( true );
}


// ===== 08009dbc fwdgt_counter_reload

void fwdgt_counter_reload(void)

{
  *DAT_08009e20 = 0xaaaa;
  return;
}


// ===== 08009dd0 fwdgt_config

undefined4 fwdgt_config(uint param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = DAT_08009e24;
  puVar1 = DAT_08009e20;
  *DAT_08009e20 = 0x5555;
  iVar3 = iVar4;
  do {
    iVar3 = iVar3 + -1;
    if (iVar3 == 0) break;
  } while ((puVar1[3] & 1) != 0);
  if ((puVar1[3] & 1) == 0) {
    puVar1[1] = param_2;
    do {
      iVar4 = iVar4 + -1;
      if (iVar4 == 0) break;
    } while ((puVar1[3] & 2) != 0);
    if ((puVar1[3] & 2) == 0) {
      puVar1[2] = param_1 & 0xfff;
      *puVar1 = 0xaaaa;
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ===== 08009e28 SystemInit

undefined4 SystemInit(void)

{
  uint *puVar1;
  undefined4 unaff_r7;
  
  puVar1 = DAT_08009ec8;
  *DAT_08009ec8 = *DAT_08009ec8 | 1;
  do {
  } while (-1 < (int)(*puVar1 << 0x1e));
  puVar1[1] = puVar1[1] & DAT_08009ecc;
  puVar1[1] = puVar1[1] & DAT_08009ed0;
  puVar1[1] = puVar1[1] & 0xff3fffff;
  *puVar1 = *puVar1 & DAT_08009ed4;
  puVar1[0xb] = puVar1[0xb] & 0xfffffff0;
  puVar1[0xc] = puVar1[0xc] & DAT_08009ed8;
  puVar1[0xd] = puVar1[0xd] & 0xfffffffe;
  puVar1[2] = 0;
  system_clock_config();
  *DAT_08009ee0 = DAT_08009edc;
  return unaff_r7;
}


// ===== 08009e82 system_clock_config

/* PLL from IRC8M/2 x12 = 48 MHz */

void system_clock_config(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08009ec8;
  DAT_08009ec8[1] = DAT_08009ec8[1];
  puVar1[1] = puVar1[1];
  puVar1[1] = puVar1[1];
  puVar1[1] = puVar1[1] & DAT_08009ee4;
  puVar1[1] = puVar1[1] | 0x280000;
  *puVar1 = *puVar1 | 0x1000000;
  do {
  } while (-1 < (int)(*puVar1 << 6));
  puVar1[1] = puVar1[1] & 0xfffffffc;
  puVar1[1] = puVar1[1] | 2;
  do {
  } while (-1 < (int)(puVar1[1] << 0x1c));
  return;
}


// ===== 08009ee8 __scatterload_zeroinit

void __scatterload_zeroinit(uint *param_1)

{
  uint *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  int unaff_r9;
  
  while( true ) {
    puVar1 = param_1 + 1;
    uVar5 = *param_1;
    if (uVar5 == 0) break;
    param_1 = param_1 + 2;
    puVar2 = (undefined4 *)*puVar1;
    if ((int)puVar2 << 0x1f < 0) {
      puVar2 = (undefined4 *)(unaff_r9 + -1 + (int)puVar2);
    }
    do {
      uVar4 = uVar5;
      puVar3 = puVar2;
      puVar2 = puVar3 + 1;
      *puVar3 = 0;
      uVar5 = uVar4 - 4;
    } while (3 < uVar4 - 4);
    if ((int)(uVar4 << 0x1e) < 0) {
      *(undefined2 *)puVar2 = 0;
      puVar2 = (undefined4 *)((int)puVar3 + 6);
    }
    if ((int)(uVar4 << 0x1f) < 0) {
      *(undefined1 *)puVar2 = 0;
    }
  }
  return;
}


// ===== 08009f1e __scatterload_zeroinit

/* Keil */

void __scatterload_zeroinit(uint *param_1)

{
  uint *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  int unaff_r9;
  
  while( true ) {
    puVar1 = param_1 + 1;
    uVar5 = *param_1;
    if (uVar5 == 0) break;
    param_1 = param_1 + 2;
    puVar2 = (undefined4 *)*puVar1;
    if ((int)puVar2 << 0x1f < 0) {
      puVar2 = (undefined4 *)(unaff_r9 + -1 + (int)puVar2);
    }
    do {
      uVar4 = uVar5;
      puVar3 = puVar2;
      puVar2 = puVar3 + 1;
      *puVar3 = 0;
      uVar5 = uVar4 - 4;
    } while (3 < uVar4 - 4);
    if ((int)(uVar4 << 0x1e) < 0) {
      *(undefined2 *)puVar2 = 0;
      puVar2 = (undefined4 *)((int)puVar3 + 6);
    }
    if ((int)(uVar4 << 0x1f) < 0) {
      *(undefined1 *)puVar2 = 0;
    }
  }
  return;
}


// ===== 08009f28 __decompress

/* Keil RLE */

int * __decompress(int *param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int unaff_r9;
  
  pcVar6 = (char *)param_1[2];
  pcVar2 = (char *)(*param_1 + (int)param_1);
  pcVar5 = pcVar2 + ((uint)param_1[1] >> 1);
  if (param_1[1] << 0x1f < 0) {
    pcVar6 = pcVar6 + unaff_r9;
  }
LAB_08009f3c:
  do {
    if (pcVar2 == pcVar5) {
      return param_1 + 3;
    }
    iVar4 = (int)*pcVar2;
    pcVar3 = pcVar2 + 1;
    do {
      pcVar2 = pcVar3 + 1;
      cVar1 = *pcVar3;
      pcVar3 = pcVar6;
      while( true ) {
        pcVar6 = pcVar3 + 1;
        *pcVar3 = cVar1;
        if (-1 < iVar4) break;
        iVar4 = iVar4 + 1;
        pcVar3 = pcVar6;
        if (iVar4 == 0) goto LAB_08009f3c;
      }
      iVar4 = iVar4 + -1;
      pcVar3 = pcVar2;
    } while (-1 < iVar4);
  } while( true );
}


// ===== 08009f60 __scatterload

/* Keil */

void __scatterload(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)((int)&DAT_08009f84 + DAT_08009f84);
  for (piVar1 = (int *)((int)&DAT_08009f80 + DAT_08009f80); piVar1 != piVar2;
      piVar1 = (int *)(*(code *)((int)piVar1 + *piVar1))(piVar1 + 1)) {
  }
  return;
}


// ===== 0800a000 __rt_entry

/* runs __scatterload then main */

undefined4 __rt_entry(void)

{
  int iVar1;
  
  iVar1 = __rt_lib_init();
  if (iVar1 != 0) {
    __scatterload();
  }
  main(0);
  exit();
  return 1;
}


// ===== 0800a01a __rt_lib_init

undefined4 __rt_lib_init(void)

{
  return 1;
}


// ===== 0800a01e exit

void exit(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}


// ===== 0800a024 exit

void exit(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}


// ===== 0800a030 _sys_exit

/* semihosting BKPT 0xAB */

void _sys_exit(void)

{
  do {
    software_bkpt(0xab);
  } while( true );
}


// ===== 0800a064 Reset_Handler

void Reset_Handler(void)

{
  (*DAT_0800a06c)();
                    /* WARNING: Could not recover jumptable at 0x0800a06a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_0800a070)();
  return;
}


// ===== 0800a096 NMI_Handler

void NMI_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a09a HardFault_Handler

void HardFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a09e MemManage_Handler

void MemManage_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0a2 BusFault_Handler

void BusFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0a6 UsageFault_Handler

void UsageFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0aa SVC_Handler

void SVC_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0ae DebugMon_Handler

void DebugMon_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0b2 PendSV_Handler

void PendSV_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0b6 IRQ0_Handler

void IRQ0_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0ba IRQ1_Handler

void IRQ1_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0be IRQ2_Handler

void IRQ2_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0c2 IRQ3_Handler

void IRQ3_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0c6 IRQ4_Handler

void IRQ4_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0ca IRQ5_Handler

void IRQ5_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0ce IRQ6_Handler

void IRQ6_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0d2 IRQ7_Handler

void IRQ7_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0d6 IRQ8_Handler

void IRQ8_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0da IRQ10_Handler

void IRQ10_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0de IRQ11_Handler

void IRQ11_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0e2 IRQ12_Handler

void IRQ12_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0e6 IRQ13_Handler

void IRQ13_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0ea IRQ14_Handler

void IRQ14_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0ee IRQ15_Handler

void IRQ15_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0f2 IRQ16_Handler

void IRQ16_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0f6 IRQ17_Handler

void IRQ17_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0fa IRQ19_Handler

void IRQ19_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a0fe IRQ20_Handler

void IRQ20_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a102 IRQ21_Handler

void IRQ21_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a106 IRQ22_Handler

void IRQ22_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a10a IRQ23_Handler

void IRQ23_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a10e IRQ24_Handler

void IRQ24_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a112 IRQ25_Handler

void IRQ25_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a116 IRQ26_Handler

void IRQ26_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a11a IRQ27_Handler

void IRQ27_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a11e IRQ28_Handler

void IRQ28_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a122 IRQ30_Handler

void IRQ30_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a126 IRQ32_Handler

void IRQ32_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a12a IRQ34_Handler

void IRQ34_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a12e IRQ35_Handler

void IRQ35_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a132 IRQ36_Handler

void IRQ36_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a136 IRQ37_Handler

void IRQ37_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a13a IRQ38_Handler

void IRQ38_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a13e IRQ42_Handler

void IRQ42_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a142 IRQ43_Handler

void IRQ43_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a146 IRQ44_Handler

void IRQ44_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a14a IRQ45_Handler

void IRQ45_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a14e IRQ46_Handler

void IRQ46_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a152 IRQ47_Handler

void IRQ47_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a156 IRQ48_Handler

void IRQ48_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a15a IRQ51_Handler

void IRQ51_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a15e IRQ70_Handler

void IRQ70_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a162 IRQ71_Handler

void IRQ71_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a166 IRQ72_Handler

void IRQ72_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0800a16a IRQ73_Handler

void IRQ73_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


