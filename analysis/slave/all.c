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


// ===== 0000513c __aeabi_idivmod

undefined8 __aeabi_idivmod(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  code *UNRECOVERED_JUMPTABLE_01;
  code *UNRECOVERED_JUMPTABLE_00;
  code *UNRECOVERED_JUMPTABLE;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  undefined8 uVar10;
  
  if ((int)(param_1 | param_2) < 0) {
    if (-1 < (int)param_1) {
      iVar3 = __aeabi_uidivmod(param_1,-param_2);
                    /* WARNING: Could not recover jumptable at 0x0000511e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar10 = (*UNRECOVERED_JUMPTABLE_01)(-iVar3);
      return uVar10;
    }
    if ((int)param_2 < 0) {
      uVar10 = __aeabi_uidivmod(-param_1,-param_2);
                    /* WARNING: Could not recover jumptable at 0x0000513a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar10 = (*UNRECOVERED_JUMPTABLE)((int)uVar10,-(int)((ulonglong)uVar10 >> 0x20));
      return uVar10;
    }
    if (param_2 != 0) {
      uVar10 = __aeabi_uidivmod(-param_1);
                    /* WARNING: Could not recover jumptable at 0x00005130. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar10 = (*UNRECOVERED_JUMPTABLE_00)(-(int)uVar10,-(int)((ulonglong)uVar10 >> 0x20));
      return uVar10;
    }
LAB_000051e8:
    uVar10 = nop_000055b4();
    return uVar10;
  }
  iVar3 = 0;
  uVar4 = param_1 >> 8;
  if (uVar4 < param_2) {
    if (param_2 <= param_1 >> 4) goto LAB_00005184;
    if (param_1 >> 1 < param_2) {
      uVar4 = param_1 - param_2;
      if (param_2 > param_1) {
        uVar4 = param_1;
      }
      return CONCAT44(uVar4,(uint)(param_2 <= param_1));
    }
  }
  else {
    uVar1 = param_2 << 8;
    if (uVar1 == 0) goto LAB_000051e8;
    iVar3 = -0x1000000;
    if (uVar1 <= uVar4) {
      iVar3 = -0x10000;
      uVar1 = param_2 << 0x10;
      if (param_2 << 0x10 <= uVar4) {
        iVar3 = -0x100;
        uVar1 = param_2 << 0x18;
      }
    }
    param_2 = uVar1;
    if (param_2 <= param_1 >> 4) goto LAB_00005184;
  }
  while( true ) {
    bVar7 = param_2 <= param_1 >> 3;
    uVar4 = param_1;
    if (bVar7) {
      uVar4 = param_1 + param_2 * -8;
    }
    bVar8 = param_2 <= uVar4 >> 2;
    uVar1 = uVar4;
    if (bVar8) {
      uVar1 = uVar4 + param_2 * -4;
    }
    bVar9 = param_2 <= uVar1 >> 1;
    uVar2 = uVar1;
    if (bVar9) {
      uVar2 = uVar1 + param_2 * -2;
    }
    uVar4 = ((iVar3 * 2 + (uint)(bVar7 && param_2 * 8 <= param_1)) * 2 +
            (uint)(bVar8 && param_2 * 4 <= uVar4)) * 2 + (uint)(bVar9 && param_2 * 2 <= uVar1);
    param_1 = uVar2;
    if (param_2 <= uVar2) {
      param_1 = uVar2 - param_2;
    }
    iVar3 = uVar4 * 2 + (uint)(param_2 <= uVar2);
    if (!CARRY4(uVar4,uVar4) && !CARRY4(uVar4 * 2,(uint)(param_2 <= uVar2))) break;
    param_2 = param_2 >> 8;
LAB_00005184:
    bVar7 = param_2 <= param_1 >> 7;
    uVar4 = param_1;
    if (bVar7) {
      uVar4 = param_1 + param_2 * -0x80;
    }
    bVar8 = param_2 * 0x80 <= param_1;
    bVar9 = param_2 <= uVar4 >> 6;
    uVar1 = uVar4;
    if (bVar9) {
      uVar1 = uVar4 + param_2 * -0x40;
    }
    bVar5 = param_2 <= uVar1 >> 5;
    uVar2 = uVar1;
    if (bVar5) {
      uVar2 = uVar1 + param_2 * -0x20;
    }
    bVar6 = param_2 <= uVar2 >> 4;
    param_1 = uVar2;
    if (bVar6) {
      param_1 = uVar2 + param_2 * -0x10;
    }
    iVar3 = (((iVar3 * 2 + (uint)(bVar7 && bVar8)) * 2 + (uint)(bVar9 && param_2 * 0x40 <= uVar4)) *
             2 + (uint)(bVar5 && param_2 * 0x20 <= uVar1)) * 2 +
            (uint)(bVar6 && param_2 * 0x10 <= uVar2);
  }
  return CONCAT44(param_1,iVar3);
}


// ===== 00005142 __aeabi_uidivmod

undefined8 __aeabi_uidivmod(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  undefined8 uVar10;
  
  iVar3 = 0;
  uVar4 = param_1 >> 8;
  if (uVar4 < param_2) {
    if (param_2 <= param_1 >> 4) goto LAB_00005184;
    if (param_1 >> 1 < param_2) {
      uVar4 = param_1 - param_2;
      if (param_2 > param_1) {
        uVar4 = param_1;
      }
      return CONCAT44(uVar4,(uint)(param_2 <= param_1));
    }
  }
  else {
    uVar1 = param_2 << 8;
    if (uVar1 == 0) {
      uVar10 = nop_000055b4();
      return uVar10;
    }
    iVar3 = -0x1000000;
    if (uVar1 <= uVar4) {
      iVar3 = -0x10000;
      uVar1 = param_2 << 0x10;
      if (param_2 << 0x10 <= uVar4) {
        iVar3 = -0x100;
        uVar1 = param_2 << 0x18;
      }
    }
    param_2 = uVar1;
    if (param_2 <= param_1 >> 4) goto LAB_00005184;
  }
  while( true ) {
    bVar7 = param_2 <= param_1 >> 3;
    uVar4 = param_1;
    if (bVar7) {
      uVar4 = param_1 + param_2 * -8;
    }
    bVar8 = param_2 <= uVar4 >> 2;
    uVar1 = uVar4;
    if (bVar8) {
      uVar1 = uVar4 + param_2 * -4;
    }
    bVar9 = param_2 <= uVar1 >> 1;
    uVar2 = uVar1;
    if (bVar9) {
      uVar2 = uVar1 + param_2 * -2;
    }
    uVar4 = ((iVar3 * 2 + (uint)(bVar7 && param_2 * 8 <= param_1)) * 2 +
            (uint)(bVar8 && param_2 * 4 <= uVar4)) * 2 + (uint)(bVar9 && param_2 * 2 <= uVar1);
    param_1 = uVar2;
    if (param_2 <= uVar2) {
      param_1 = uVar2 - param_2;
    }
    iVar3 = uVar4 * 2 + (uint)(param_2 <= uVar2);
    if (!CARRY4(uVar4,uVar4) && !CARRY4(uVar4 * 2,(uint)(param_2 <= uVar2))) break;
    param_2 = param_2 >> 8;
LAB_00005184:
    bVar7 = param_2 <= param_1 >> 7;
    uVar4 = param_1;
    if (bVar7) {
      uVar4 = param_1 + param_2 * -0x80;
    }
    bVar8 = param_2 * 0x80 <= param_1;
    bVar9 = param_2 <= uVar4 >> 6;
    uVar1 = uVar4;
    if (bVar9) {
      uVar1 = uVar4 + param_2 * -0x40;
    }
    bVar5 = param_2 <= uVar1 >> 5;
    uVar2 = uVar1;
    if (bVar5) {
      uVar2 = uVar1 + param_2 * -0x20;
    }
    bVar6 = param_2 <= uVar2 >> 4;
    param_1 = uVar2;
    if (bVar6) {
      param_1 = uVar2 + param_2 * -0x10;
    }
    iVar3 = (((iVar3 * 2 + (uint)(bVar7 && bVar8)) * 2 + (uint)(bVar9 && param_2 * 0x40 <= uVar4)) *
             2 + (uint)(bVar5 && param_2 * 0x20 <= uVar1)) * 2 +
            (uint)(bVar6 && param_2 * 0x10 <= uVar2);
  }
  return CONCAT44(param_1,iVar3);
}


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


// ===== 0000524c Channel_SetChargeCurrent_frag_0000524c

/* compiler fragment; callers: Channel_SetChargeCurrent */

void Channel_SetChargeCurrent_frag_0000524c(int param_1,undefined4 param_2)

{
  PowerStage_SetCommand(param_1,1,param_2);
  *(undefined1 *)(param_1 + 2) = 1;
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


// ===== 000052b2 Channel_frag_000052b2

/* compiler fragment; callers: Channel_ChargeStep,Channel_DischargeStep,Charge_AutoChemistry */

int Channel_frag_000052b2(int param_1)

{
  return (int)*(char *)(param_1 + 2);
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


// ===== 000052d2 NMI_Handler

void NMI_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 000052d4 Chem_GetCurrentStep

undefined2 Chem_GetCurrentStep(int param_1,int param_2)

{
  if ((param_1 < 10) && (param_2 < 4)) {
    return *(undefined2 *)(param_1 * 8 + 0x5398 + param_2 * 2);
  }
  return 0;
}


// ===== 000052f0 Chem_GetMaxVoltage

/* compiler fragment; callers:
   Channel_BeginCharge,Channel_DischargeStep,Channel_SetPowerBudget,Charge_AutoChemistry,Charge_CCCV
    */

undefined2 Chem_GetMaxVoltage(int param_1)

{
  if (param_1 < 10) {
    return *(undefined2 *)(&DAT_000053e8 + param_1 * 2);
  }
  return 0;
}


// ===== 00005300 Chem_GetCutoffVoltage

/* compiler fragment; callers:
   Channel_BeginCharge,Channel_BeginDischarge,Charge_Algorithm,Charge_AutoChemistry */

undefined2 Chem_GetCutoffVoltage(int param_1)

{
  if (param_1 < 10) {
    return *(undefined2 *)(&DAT_000053fc + param_1 * 2);
  }
  return 0;
}


// ===== 00005310 Chem_VoltageToPercent

uint Chem_VoltageToPercent(int param_1,uint param_2,int param_3)

{
  int iVar1;
  short *psVar2;
  ushort *puVar3;
  int iVar4;
  
  iVar1 = 0;
  if (param_1 == 1) goto LAB_00005344;
  if (param_1 != 2) {
    if (param_1 == 3) {
      iVar1 = 0x2c;
      goto LAB_00005344;
    }
    if (param_1 != 4) {
      if (param_1 == 5) {
        iVar1 = 0x42;
      }
      else {
        if (3 < param_1 - 6U) {
          return 0;
        }
        if (param_3 == 2) {
          iVar1 = 0x58;
        }
        else {
          iVar1 = 0x6e;
        }
      }
      goto LAB_00005344;
    }
  }
  iVar1 = 0x16;
LAB_00005344:
  if (param_2 <= *(ushort *)(iVar1 + 0x5410)) {
    return 0;
  }
  if (*(ushort *)(iVar1 + 0x5424) <= param_2) {
    return 100;
  }
  iVar4 = 1;
  do {
    if (param_2 < *(ushort *)(iVar1 + 0x5410 + iVar4 * 2)) break;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0xb);
  psVar2 = (short *)(iVar1 + 0x5410 + iVar4 * 2);
  puVar3 = (ushort *)(psVar2 + -1);
  iVar1 = __aeabi_idivmod((param_2 - *puVar3 & 0xffff) * 10,*psVar2 - *puVar3);
  return iVar1 + (iVar4 + -1) * 10 & 0xff;
}


// ===== 00005494 Filter_Init

/* exact 1.00 from 0x08004104 */

void Filter_Init(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = 6;
  param_1[1] = 200;
  return;
}


// ===== 000054a4 Adc_FiltersInit_frag_000054a4

/* compiler fragment; callers: Adc_FiltersInit */

void Adc_FiltersInit_frag_000054a4(undefined4 *param_1,undefined1 param_2,undefined4 param_3)

{
  *param_1 = 0;
  param_1[2] = 0;
  *(undefined1 *)(param_1 + 3) = param_2;
  param_1[1] = param_3;
  return;
}


// ===== 000054b0 Channel_ctor_frag_000054b0

/* compiler fragment; callers: Channel_ctor */

undefined4 Channel_ctor_frag_000054b0(void)

{
  undefined4 unaff_r7;
  
  Charge_frag_000054f6();
  return unaff_r7;
}


// ===== 000054b8 Filter_SetThreshold

/* callgraph 1.00 from 0x08004122 */

void Filter_SetThreshold(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  return;
}


// ===== 000054bc Adc_frag_000054bc

/* compiler fragment; callers:
   Adc_ChannelDischargeCurrent,Adc_Process,Filter_Update,PowerHw_ChannelStateMachine */

int Adc_frag_000054bc(int *param_1)

{
  return *param_1 >> (sbyte)param_1[3];
}


// ===== 000054c6 Filter_Update

/* fuzzy 0.98 from 0x08004132 */

void Filter_Update(int *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = Adc_frag_000054bc();
  uVar2 = param_2 - iVar1;
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  iVar1 = param_2 << (sbyte)param_1[3];
  if ((uint)param_1[1] < uVar2) {
    param_2 = iVar1;
  }
  else {
    param_2 = (*param_1 - (*param_1 >> (sbyte)param_1[3])) + param_2;
  }
  param_1[2] = iVar1;
  *param_1 = param_2;
  return;
}


// ===== 000054f6 Charge_frag_000054f6

/* compiler fragment; callers:
   Adc_ResetFilters,Charge_Setup,Discharge_Setup,PowerHw_ChannelStateMachine */

void Charge_frag_000054f6(undefined4 *param_1)

{
  *param_1 = param_1[2];
  return;
}


// ===== 000054fc Adc_frag_000054fc

/* compiler fragment; callers: Adc_ChannelCurrent,Adc_ChannelVoltage */

undefined4 Adc_frag_000054fc(undefined4 *param_1)

{
  return *param_1;
}


// ===== 00005500 Filter_Scale

/* fuzzy 0.91 from 0x0800416c */

int Filter_Scale(int param_1)

{
  return 1 << *(sbyte *)(param_1 + 0xc);
}


// ===== 0000550a HardFault_Handler

void HardFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0000550c frag_0000550c

/* compiler fragment; callers:  */

undefined4 frag_0000550c(undefined4 param_1)

{
  ChemDetect_Init();
  return param_1;
}


// ===== 00005518 ChemDetect_Init

/* fuzzy 0.89 from 0x08004184 */

void ChemDetect_Init(undefined4 *param_1)

{
  *(undefined1 *)(param_1 + 5) = 0;
  *(undefined1 *)((int)param_1 + 0x15) = 0;
  *param_1 = 0;
  param_1[3] = 0;
  param_1[4] = DAT_000055a8;
  return;
}


// ===== 00005528 ChemDetect_Decide

void ChemDetect_Decide(int *param_1)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = __aeabi_uidivmod(((uint)(*param_1 * (param_1[2] - param_1[1])) >> 1) * 0x66,100);
  if ((uint)param_1[3] < uVar2) {
    uVar1 = 2;
  }
  else {
    uVar1 = 1;
  }
  *(undefined1 *)(param_1 + 5) = uVar1;
  return;
}


// ===== 00005552 ChemDetect_Update

/* fuzzy 0.91 from 0x080041be */

int ChemDetect_Update(int *param_1,uint param_2)

{
  if ((char)param_1[5] == '\0') {
    if (*(char *)((int)param_1 + 0x15) == '\0') {
      if (DAT_000055ac <= (int)param_2) {
        if ((int)param_2 < DAT_000055b0) {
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
      param_1[3] = (param_1[3] + param_2) - param_1[1];
      *param_1 = *param_1 + 1;
      if ((uint)param_1[4] <= param_2) {
        param_1[2] = param_2;
        ChemDetect_Decide(param_1);
      }
    }
  }
  return (int)(char)param_1[5];
}


// ===== 000055b4 nop_000055b4

/* compiler fragment; callers: __aeabi_uidivmod */

void nop_000055b4(void)

{
  return;
}


// ===== 000055b6 SVC_Handler

void SVC_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 000055b8 memcpy

void memcpy(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  undefined1 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  bool bVar7;
  
  if (param_3 != 0) {
    do {
      if (((uint)param_2 & 3) == 0) {
        if (((uint)param_1 & 3) != 0) {
          do {
            uVar1 = *(undefined1 *)param_2;
            param_2 = (undefined4 *)((int)param_2 + 1);
            *(undefined1 *)param_1 = uVar1;
            param_1 = (undefined4 *)((int)param_1 + 1);
            param_3 = param_3 - 1;
          } while (param_3 != 0);
          return;
        }
        while (uVar2 = param_3 - 0x10, 0xf < param_3) {
          uVar3 = *param_2;
          uVar4 = param_2[1];
          uVar5 = param_2[2];
          uVar6 = param_2[3];
          param_2 = param_2 + 4;
          *param_1 = uVar3;
          param_1[1] = uVar4;
          param_1[2] = uVar5;
          param_1[3] = uVar6;
          param_1 = param_1 + 4;
          param_3 = uVar2;
        }
        if ((uVar2 & 8) != 0) {
          uVar3 = *param_2;
          uVar4 = param_2[1];
          param_2 = param_2 + 2;
          *param_1 = uVar3;
          param_1[1] = uVar4;
          param_1 = param_1 + 2;
        }
        if ((int)(param_3 << 0x1d) < 0) {
          uVar3 = *param_2;
          param_2 = param_2 + 1;
          *param_1 = uVar3;
          param_1 = param_1 + 1;
        }
        if ((uVar2 & 2) != 0) {
          *(undefined2 *)param_1 = *(undefined2 *)param_2;
          param_2 = (undefined4 *)((int)param_2 + 2);
          param_1 = (undefined4 *)((int)param_1 + 2);
        }
        if ((int)(param_3 * -0x80000000) < 0) {
          *(undefined1 *)param_1 = *(undefined1 *)param_2;
        }
        return;
      }
      uVar1 = *(undefined1 *)param_2;
      param_2 = (undefined4 *)((int)param_2 + 1);
      *(undefined1 *)param_1 = uVar1;
      param_1 = (undefined4 *)((int)param_1 + 1);
      bVar7 = param_3 != 0;
      param_3 = param_3 - 1;
    } while (bVar7 && param_3 != 0);
  }
  return;
}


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


// ===== 00005690 PowerHw_StopChannel

/* exact 1.00 from 0x08004328 */

void PowerHw_StopChannel(int param_1)

{
  PowerHw_SetChargePwm(param_1,0x12c0);
  PowerHw_SetDischargePwm(param_1,0);
  *(undefined1 *)(DAT_000057dc + param_1 * 0x34 + 1) = 0;
  return;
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
        Tim3_M23_CCR_Set(uVar2);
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
    Tim3_M23_CCR_Set(1);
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
  
  __aeabi_memclr(&local_38,0xc);
  __aeabi_memclr(local_64,5);
  __aeabi_memclr(&uStack_44,10);
  Sysctrl_SetPeripheralGate(0x1c,1);
  Sysctrl_SetPeripheralGate(0xb,1);
  Sysctrl_SetPeripheralGate(8,1);
  Sysctrl_SetPeripheralGate(10,1);
  uVar2 = 0;
  local_64[0] = 0;
  Gpio_Init(0x40,3,local_64);
  Gpio_SetAfMode(0x40,3,4);
  Gpio_Init(0x40,4,local_64);
  Gpio_SetAfMode(0x40,4,6);
  Gpio_Init(0x40,10,local_64);
  Gpio_SetAfMode(0x40,10,5);
  Gpio_Init(0x40,0xe,local_64);
  Gpio_SetAfMode(0x40,0xe,3);
  local_38 = 2;
  local_36 = 0;
  local_37 = 0;
  local_34 = 0;
  local_33 = 1;
  local_32 = 0;
  local_30 = 0;
  Tim3_Mode23_Init();
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Tim3_M23_ARRSet(uVar1,1);
  Tim3_M23_CCR_Set(0,2000);
  Tim3_M23_CCR_Set(1,2000);
  Tim3_M23_CCR_Set(2,2000);
  Tim3_M23_CCR_Set(3,2000);
  local_43 = 6;
  local_42 = 0;
  local_41 = 1;
  local_40 = 0;
  local_3e = 6;
  local_3d = 0;
  local_3c = 1;
  local_3b = 0;
  Tim3_M23_PortOutput_Cfg(0,&uStack_44);
  Tim3_M23_PortOutput_Cfg(1,&uStack_44);
  Tim3_M23_SetDeadTime(0);
  Tim3_M23_Cnt16Set(0);
  Tim3_ClearIntFlags();
  Tim3_M23_EnPWM_Output(1,0);
  Tim3_M23_Run();
  __aeabi_memclr(&uStack_50,10);
  __aeabi_memclr(&local_2c,0x14);
  __aeabi_memclr(local_6c,5);
  local_6c[0] = 0;
  Gpio_Init(0,0,local_6c);
  Gpio_SetAfMode(0,0,7);
  Gpio_Init(0x40,0xf,local_6c);
  Gpio_SetAfMode(0x40,0xf,3);
  Gpio_Init(0x40,0xd,local_6c);
  Gpio_SetAfMode(0x40,0xd,5);
  Gpio_Init(0x40,6,local_6c);
  Gpio_SetAfMode(0x40,6,3);
  Gpio_Init(0x40,7,local_6c);
  Gpio_SetAfMode(0x40,7,3);
  Gpio_Init(0x40,8,local_6c);
  Gpio_SetAfMode(0x40,8,4);
  local_2c = 2;
  local_2a = 0;
  local_2b = 0;
  local_28 = 0;
  local_27 = 1;
  local_26 = 0;
  Bt_Mode23_Init(0,&local_2c);
  Bt_Mode23_Init(1,&local_2c);
  Bt_Mode23_Init(2,&local_2c);
  local_78 = 1;
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Bt_M23_ARRSet(0,uVar1,1);
  local_78 = 1;
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Bt_M23_ARRSet(1,uVar1,1);
  local_78 = 1;
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Bt_M23_ARRSet(2,uVar1,1);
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
  Bt_M23_PortOutput_Cfg(0,&uStack_50);
  Bt_M23_PortOutput_Cfg(1,&uStack_50);
  Bt_M23_PortOutput_Cfg(2,&uStack_50);
  Bt_M23_SetDeadTime(0,0);
  Bt_M23_SetDeadTime(1,0);
  Bt_M23_SetDeadTime(2,0);
  Bt_M23_Cnt16Set(0,0);
  Bt_M23_Cnt16Set(1,0);
  Bt_M23_Cnt16Set(2,0);
  Bt_ClearAllIntFlag(0);
  Bt_ClearAllIntFlag(1);
  Bt_ClearAllIntFlag(2);
  Bt_M23_EnPWM_Output(0,1,0);
  Bt_M23_EnPWM_Output(1,1,0);
  Bt_M23_EnPWM_Output(2,1,0);
  Bt_M23_Run(0);
  Bt_M23_Run(1);
  Bt_M23_Run(2);
  __aeabi_memclr(local_74,5);
  __aeabi_memclr(&local_78,3);
  __aeabi_memclr(&local_5c,0xb);
  local_74[0] = 0;
  Gpio_Init(0,4,local_74);
  Gpio_SetAfMode(0,4,5);
  Gpio_Init(0,8,local_74);
  Gpio_SetAfMode(0,8,6);
  Gpio_Init(0,0xb,local_74);
  Gpio_SetAfMode(0,0xb,7);
  Gpio_Init(0x40,0,local_74);
  Gpio_SetAfMode(0x40,0,4);
  Gpio_Init(0x40,1,local_74);
  Gpio_SetAfMode(0x40,1,4);
  Gpio_Init(0x40,0xb,local_74);
  Gpio_SetAfMode(0x40,0xb,5);
  local_78 = CONCAT13((char)((uint)local_78 >> 0x18),0x100);
  Adt_Init(0,&local_78);
  Adt_Init(1,&local_78);
  Adt_Init(2,&local_78);
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Adt_SetPeriod(0,uVar1);
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000063e8);
  Adt_SetPeriod(1,uVar1);
  uVar1 = __aeabi_uidivmod(*DAT_000063e4,DAT_000064b4);
  Adt_SetPeriod(2,uVar1);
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
  Adt_CHxXPortCfg(0,0,&local_5c);
  Adt_CHxXPortCfg(0,1,&local_5c);
  Adt_CHxXPortCfg(1,0,&local_5c);
  Adt_CHxXPortCfg(1,1,&local_5c);
  Adt_CHxXPortCfg(2,0,&local_5c);
  Adt_CHxXPortCfg(2,1,&local_5c);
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


// ===== 0000655e SelfTest_frag_0000655e

/* compiler fragment; callers: HostLink_HandleFrame,SelfTest_ChannelTest */

undefined4 SelfTest_frag_0000655e(void)

{
  undefined4 unaff_r7;
  
  Board_Init_frag_00008e62();
  disableIRQinterrupts();
  Flash_WriteByte(0xfc00);
  enableIRQinterrupts();
  return unaff_r7;
}


// ===== 0000656a SelfTest_frag_0000656a

/* compiler fragment; callers: HostLink_HandleFrame,SelfTest_ChannelTest */

void SelfTest_frag_0000656a(void)

{
  Calib_Save(DAT_000066bc,0xfc00,0x30);
  return;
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


// ===== 000066aa PowerHw_ChannelStateMachine_frag_000066aa

/* compiler fragment; callers: PowerHw_ChannelStateMachine */

bool PowerHw_ChannelStateMachine_frag_000066aa(uint param_1)

{
  return (1 << (param_1 & 0xff) & (uint)*(byte *)(DAT_000066d4 + 1)) != 0;
}


// ===== 000066e0 Adc_FiltersInit

void Adc_FiltersInit(void)

{
  int iVar1;
  
  iVar1 = DAT_00006a70;
  Adc_FiltersInit_frag_000054a4(DAT_00006a70 + 0x24,2,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x34,2,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x44,2,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x54,2,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 100,2,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x74,2,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x84,2,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x94,2,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0xa4,4,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0xb4,4,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0xc4,4,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0xd4,4,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0xe4,4,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0xf4,4,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x104,4,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x114,4,0x32);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x124,3,100);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x134,3,100);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x144,3,100);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x154,3,100);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x164,3,100);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x174,3,100);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x184,3,100);
  Adc_FiltersInit_frag_000054a4(iVar1 + 0x194,3,100);
  return;
}


// ===== 0000681a DMA_Channel0_IRQHandler

/* fuzzy 0.78 from 0x080058f8 */

undefined4
DMA_Channel0_IRQHandler(ushort *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  
  pbVar2 = DAT_00006a70;
  if ((*DAT_00006a70 == 6) && (*(short *)(DAT_00006a70 + 2) != 0)) {
    uVar3 = __aeabi_uidivmod(*(int *)(DAT_00006a70 + 0x1c) * (uint)param_1[2] * 0x2b >> 0xc,10);
    *(uint *)(pbVar2 + 0x20) = uVar3;
    if (uVar3 < *(ushort *)(pbVar2 + 2)) {
      sVar1 = *(short *)(pbVar2 + 4);
      *(short *)(pbVar2 + 4) = sVar1 + 1;
      if (sVar1 == -1) goto LAB_0000685c;
      Out_PD1_Set(0);
      pbVar2[2] = 0;
      pbVar2[3] = 0;
    }
    pbVar2[4] = 0;
    pbVar2[5] = 0;
  }
LAB_0000685c:
  iVar4 = DAT_00006b60 + (uint)*pbVar2 * 4;
  *(uint *)(iVar4 + 0x20) = *(int *)(iVar4 + 0x20) + (uint)*param_1;
  piVar5 = (int *)(DAT_00006b60 + (uint)*pbVar2 * 4);
  *piVar5 = *piVar5 + (uint)param_1[1];
  iVar4 = DAT_00006b60 + (uint)*pbVar2 * 4;
  *(uint *)(iVar4 + 0x40) = *(int *)(iVar4 + 0x40) + (uint)param_1[2];
  *pbVar2 = *pbVar2 + 1;
  if (7 < *pbVar2) {
    *pbVar2 = 0;
    *(int *)(pbVar2 + 0x18) = *(int *)(pbVar2 + 0x18) + 1;
    if (4 < *(uint *)(pbVar2 + 0x18)) {
      uVar3 = 0;
      do {
        puVar7 = (undefined4 *)(DAT_00006b60 + uVar3 * 4);
        uVar6 = __aeabi_uidivmod(puVar7[8],*(undefined4 *)(pbVar2 + 0x18));
        puVar7[8] = uVar6;
        uVar6 = __aeabi_uidivmod(*puVar7,*(undefined4 *)(pbVar2 + 0x18));
        *puVar7 = uVar6;
        uVar6 = __aeabi_uidivmod(puVar7[0x10],*(undefined4 *)(pbVar2 + 0x18));
        puVar7[0x10] = uVar6;
        uVar3 = uVar3 + 1;
      } while (uVar3 < 8);
      pbVar2[0x18] = 0;
      pbVar2[0x19] = 0;
      pbVar2[0x1a] = 0;
      pbVar2[0x1b] = 0;
      pbVar2[1] = 1;
    }
  }
  AnalogMux_Select(*pbVar2);
  if (pbVar2[1] == 0) {
    Adc_frag_0000919c();
  }
  return param_4;
}


// ===== 000068ea Adc_ReadSequence

undefined4 Adc_ReadSequence(void)

{
  int iVar1;
  undefined4 in_r3;
  uint uVar2;
  undefined4 local_10;
  
  iVar1 = DAT_00006c54;
  uVar2 = 0;
  local_10 = in_r3;
  do {
    Adc_GetSqrResult(&local_10,uVar2 & 0xff);
    *(undefined2 *)(iVar1 + uVar2 * 2) = (undefined2)local_10;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 3);
  DMA_Channel0_IRQHandler(iVar1);
  return local_10;
}


// ===== 0000690e Adc_Init

/* ADC scan with DMA */

void Adc_Init(void)

{
  undefined1 local_58 [8];
  undefined1 local_50;
  undefined1 local_4f;
  undefined1 local_4e;
  undefined1 local_4d;
  undefined1 local_4c;
  undefined1 auStack_48 [4];
  undefined1 auStack_44 [4];
  undefined1 uStack_40;
  undefined1 local_3f;
  undefined1 auStack_38 [4];
  undefined4 local_34;
  undefined1 auStack_20 [24];
  
  __aeabi_memclr(auStack_20,0x14);
  __aeabi_memclr(&local_50,5);
  __aeabi_memclr(&uStack_40,6);
  __aeabi_memclr(auStack_38,0x18);
  __aeabi_memclr(auStack_44,3);
  __aeabi_memclr(auStack_48,4);
  __aeabi_memclr(local_58,5);
  Sysctrl_SetPeripheralGate(0x1c,1);
  Sysctrl_SetPeripheralGate(0x10,1);
  local_58[0] = 1;
  Gpio_Init(0,1,local_58);
  Gpio_SetAnalogMode(0,1);
  Gpio_Init(0,2,local_58);
  Gpio_SetAnalogMode(0,2);
  Gpio_Init(0,3,local_58);
  Gpio_SetAnalogMode(0,3);
  Adc_Init_frag_000091a8();
  Adc_Init_frag_00009380();
  *DAT_00006c58 = *DAT_00006c58 & 0xfffffffd;
  delay1ms(1);
  local_50 = 1;
  local_4f = 3;
  local_4e = 3;
  local_4d = 3;
  local_4c = 0;
  Adc_ConfigBasic();
  Adc_SqrModeCfg(0,1);
  Adc_SqrModeCfg(1,2);
  Adc_SqrModeCfg(2,3);
  EnableNvic(0x18,3,1);
  Adc_Init_frag_00009110();
  local_3f = 1;
  local_34 = DAT_00006c5c;
  Adc_RegisterCallbacks(&uStack_40,auStack_38);
  Adc_ConfigTrigger(&local_50,3,0);
  Adc_frag_0000919c();
  return;
}


// ===== 00006a0a Board_Init_frag_00006a0a

/* compiler fragment; callers: Board_Init */

undefined4 Board_Init_frag_00006a0a(void)

{
  undefined1 *puVar1;
  undefined4 unaff_r7;
  
  puVar1 = DAT_00006b64;
  *DAT_00006b64 = 0;
  AnalogMux_Select(*puVar1);
  Adc_Init();
  return unaff_r7;
}


// ===== 00006a1e Adc_ChannelVoltage

undefined8 Adc_ChannelVoltage(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  
  iVar1 = DAT_00006a70;
  iVar3 = DAT_00006a70 + param_1 * 0x10;
  iVar2 = Adc_frag_000054fc(iVar3 + 0x24);
  iVar3 = Filter_Scale(iVar3 + 0x24);
  uVar4 = __aeabi_lmul(*(undefined4 *)(iVar1 + 0x1c),0,iVar2,iVar2 >> 0x1f);
  uVar4 = __aeabi_lmul((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0x28,0);
  uVar4 = __aeabi_uldivmod((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),10,0);
  uVar5 = __aeabi_uldivmod((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),iVar3,iVar3 >> 0x1f);
  uVar4 = __aeabi_lmul((int)(uVar5 >> 0xc),(int)((uVar5 >> 0xc) >> 0x20),
                       *(undefined2 *)(DAT_00006c60 + param_1 * 2 + 4),0);
  return CONCAT44(param_4,(uint)uVar4 >> 0xe | (int)((ulonglong)uVar4 >> 0x20) << 0x12);
}


// ===== 00006a74 Adc_ChannelCurrent

undefined8 Adc_ChannelCurrent(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  
  iVar1 = DAT_00006b64;
  iVar3 = DAT_00006b64 + param_1 * 0x10 + 0xa4;
  iVar2 = Adc_frag_000054fc(iVar3);
  iVar3 = Filter_Scale(iVar3);
  uVar4 = __aeabi_lmul(*(undefined4 *)(iVar1 + 0x1c),0,iVar2,iVar2 >> 0x1f);
  uVar4 = __aeabi_lmul((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0x28,0);
  uVar4 = __aeabi_uldivmod((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),10,0);
  uVar5 = __aeabi_uldivmod((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),iVar3,iVar3 >> 0x1f);
  uVar4 = __aeabi_lmul((int)(uVar5 >> 0xc),(int)((uVar5 >> 0xc) >> 0x20),
                       *(undefined2 *)(DAT_00006c60 + param_1 * 2 + 4),0);
  return CONCAT44(param_4,(uint)uVar4 >> 0xe | (int)((ulonglong)uVar4 >> 0x20) << 0x12);
}


// ===== 00006ad2 Adc_ResetFilters

/* fuzzy 0.85 from 0x080059f8 */

undefined4 Adc_ResetFilters(void)

{
  undefined4 in_r3;
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  do {
    iVar2 = DAT_00006b64 + uVar1 * 0x10;
    Charge_frag_000054f6(iVar2 + 0x24);
    Charge_frag_000054f6(iVar2 + 0xa4);
    Charge_frag_000054f6(iVar2 + 0x124);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  return in_r3;
}


// ===== 00006afe Adc_ChannelDischargeCurrent

/* fuzzy 0.77 from 0x08005a26 */

undefined8
Adc_ChannelDischargeCurrent(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  undefined8 uVar5;
  
  iVar1 = DAT_00006b64;
  uVar3 = Adc_frag_000054bc(DAT_00006b64 + param_1 * 0x10 + 0x124);
  uVar4 = (uint)*(short *)(iVar1 + param_1 * 2 + 8);
  uVar5 = __aeabi_lmul(uVar3 - uVar4,
                       (((int)uVar3 >> 0x1f) - ((int)uVar4 >> 0x1f)) - (uint)(uVar3 < uVar4),
                       *(undefined4 *)(iVar1 + 0x1c),0);
  uVar5 = __aeabi_lmul((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x62,0);
  uVar5 = __aeabi_ldivmod((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x1000,0);
  uVar5 = __aeabi_ldivmod((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),100,0);
  uVar5 = __aeabi_lmul((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),
                       *(undefined2 *)(DAT_00006c60 + param_1 * 2 + 0x14),0);
  sVar2 = __aeabi_ldivmod((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x4000,0);
  return CONCAT44(param_4,(int)sVar2);
}


// ===== 00006b68 Adc_Process

/* fuzzy 0.80 from 0x08005a94 */

undefined4 Adc_Process(void)

{
  int iVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 in_r3;
  int iVar7;
  
  iVar1 = DAT_00006c64;
  uVar4 = 0;
  do {
    iVar5 = iVar1 + uVar4 * 2;
    puVar6 = (undefined4 *)(DAT_00006c68 + uVar4 * 4);
    *(short *)(iVar5 + 0x1c) = (short)puVar6[8];
    *(short *)(iVar5 + 0x2c) = (short)*puVar6;
    *(short *)(iVar5 + 8) = (short)puVar6[0x10];
    puVar6[8] = 0;
    *puVar6 = 0;
    puVar6[0x10] = 0;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 8);
  uVar4 = 0;
  do {
    Filter_Update(DAT_00006c6c + uVar4 * 0x10 + 0x124,*(undefined2 *)(iVar1 + uVar4 * 2 + 0x2c));
    uVar4 = uVar4 + 1;
  } while (uVar4 < 8);
  uVar4 = 0;
  do {
    uVar2 = Ntc_AdcToCelsius((*(ushort *)(iVar1 + uVar4 * 2 + 8) & 0xfff) >> 4);
    *(undefined1 *)(iVar1 + uVar4) = uVar2;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 5);
  uVar3 = __aeabi_uidivmod(*(int *)(DAT_00006c6c + 0x1c) * (uint)*(ushort *)(iVar1 + 0x14) * 0x2b >>
                           0xc,10);
  *(undefined2 *)(iVar1 + 0x18) = uVar3;
  iVar5 = SelfTest_IsActive();
  if (iVar5 != 0) {
    uVar4 = 0;
    do {
      iVar7 = DAT_00006c6c + uVar4 * 0x10;
      iVar5 = iVar1 + uVar4 * 2;
      Filter_Update(iVar7 + 0x24,*(undefined2 *)(iVar5 + 0x1c));
      Filter_Update(iVar7 + 0xa4,*(undefined2 *)(iVar5 + 0x1c));
      uVar4 = uVar4 + 1;
    } while (uVar4 < 8);
    uVar4 = 0;
    do {
      iVar5 = uVar4 * 2;
      if ((*(short *)(DAT_00006c70 + iVar5) == 0x12c0) && (*(short *)(DAT_00006c74 + iVar5) == 0)) {
        uVar3 = Adc_frag_000054bc(DAT_00006c6c + uVar4 * 0x10 + 0x124);
        *(undefined2 *)(DAT_00006c6c + iVar5 + 8) = uVar3;
        uVar3 = 0;
      }
      else {
        uVar3 = Adc_ChannelDischargeCurrent(uVar4 & 0xff);
      }
      *(undefined2 *)(iVar1 + iVar5 + 0x3c) = uVar3;
      uVar4 = uVar4 + 1;
    } while (uVar4 < 8);
  }
  Adc_frag_0000919c();
  return in_r3;
}


// ===== 00006c78 AnalogMux_Select

undefined4 AnalogMux_Select(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  switch(param_1) {
  case 0:
    Gpio_WriteOutputIO(0x80,0xd,0);
    uVar1 = 0;
    break;
  case 1:
    Gpio_WriteOutputIO(0x80,0xd,1);
    uVar1 = 0;
    break;
  case 2:
    uVar1 = 0;
    goto LAB_00006cb2;
  case 3:
    uVar1 = 1;
LAB_00006cb2:
    Gpio_WriteOutputIO(0x80,0xd,uVar1);
    uVar1 = 1;
    break;
  case 4:
    uVar1 = 0;
    goto LAB_00006cce;
  case 5:
    uVar1 = 1;
LAB_00006cce:
    Gpio_WriteOutputIO(0x80,0xd,uVar1);
    uVar1 = 0;
LAB_00006cea:
    Gpio_WriteOutputIO(0x80,0xe,uVar1);
    uVar1 = 1;
    goto LAB_00006cf4;
  case 6:
    uVar1 = 0;
    goto LAB_00006ce0;
  case 7:
    uVar1 = 1;
LAB_00006ce0:
    Gpio_WriteOutputIO(0x80,0xd,uVar1);
    uVar1 = 1;
    goto LAB_00006cea;
  default:
    return param_1;
  }
  Gpio_WriteOutputIO(0x80,0xe,uVar1);
  uVar1 = 0;
LAB_00006cf4:
  Gpio_WriteOutputIO(0x80,0xf,uVar1);
  return unaff_r7;
}


// ===== 00006cfe Board_UpdateOutputs

undefined4 Board_UpdateOutputs(void)

{
  byte *pbVar1;
  byte bVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 in_r3;
  
  Gpio_WriteOutputIO(0x40,2,0);
  Gpio_WriteOutputIO(0x40,0xc,0);
  Gpio_WriteOutputIO(0x40,9,0);
  Gpio_WriteOutputIO(0,0xf,0);
  pbVar1 = DAT_00006ef4;
  bVar2 = DAT_00006ef4[8];
  if (bVar2 == 0) {
    Gpio_WriteOutputIO(0x40,5,-1 < (int)((uint)*DAT_00006ef4 << 0x1f));
    Gpio_WriteOutputIO(0,5,(*pbVar1 & 2) == 0);
    Gpio_WriteOutputIO(0xc0,6,-1 < (int)((uint)pbVar1[1] << 0x1f));
    Gpio_WriteOutputIO(0xc0,7,(pbVar1[1] & 2) == 0);
    uVar4 = 0xf;
    uVar3 = 0;
  }
  else {
    if (bVar2 == 1) {
      Gpio_WriteOutputIO(0x40,5,-1 < (int)((uint)DAT_00006ef4[2] << 0x1f));
      Gpio_WriteOutputIO(0,5,(pbVar1[2] & 2) == 0);
      Gpio_WriteOutputIO(0xc0,6,-1 < (int)((uint)pbVar1[3] << 0x1f));
      Gpio_WriteOutputIO(0xc0,7,(pbVar1[3] & 2) == 0);
      uVar4 = 9;
    }
    else if (bVar2 == 2) {
      Gpio_WriteOutputIO(0x40,5,-1 < (int)((uint)DAT_00006ef4[4] << 0x1f));
      Gpio_WriteOutputIO(0,5,(pbVar1[4] & 2) == 0);
      Gpio_WriteOutputIO(0xc0,6,-1 < (int)((uint)pbVar1[5] << 0x1f));
      Gpio_WriteOutputIO(0xc0,7,(pbVar1[5] & 2) == 0);
      uVar4 = 0xc;
    }
    else {
      Gpio_WriteOutputIO(0xc0,6,-1 < (int)((uint)DAT_00006ef4[6] << 0x1f));
      Gpio_WriteOutputIO(0xc0,7,(pbVar1[6] & 2) == 0);
      Gpio_WriteOutputIO(0x40,5,-1 < (int)((uint)pbVar1[7] << 0x1f));
      Gpio_WriteOutputIO(0,5,(pbVar1[7] & 2) == 0);
      uVar4 = 2;
    }
    uVar3 = 0x40;
  }
  Gpio_WriteOutputIO(uVar3,uVar4,1);
  bVar2 = pbVar1[8] + 1;
  if (3 < bVar2) {
    bVar2 = 0;
  }
  pbVar1[8] = bVar2;
  return in_r3;
}


// ===== 00006ea8 Led_Tick_frag_00006ea8

/* compiler fragment; callers: Led_Tick */

void Led_Tick_frag_00006ea8(int param_1,undefined1 param_2)

{
  *(undefined1 *)(DAT_00006ef4 + param_1) = param_2;
  return;
}


// ===== 00006eae Out_PA6_Set

undefined4 Out_PA6_Set(int param_1)

{
  undefined1 uVar1;
  undefined4 unaff_r7;
  
  Gpio_WriteOutputIO(0,6,param_1 != 0);
  uVar1 = Out_frag_00008dd6(0,6);
  *DAT_00007198 = uVar1;
  return unaff_r7;
}


// ===== 00006ed2 Out_PD1_Set

/* main power enable */

undefined4 Out_PD1_Set(int param_1)

{
  undefined1 uVar1;
  undefined4 unaff_r7;
  
  Gpio_WriteOutputIO(0xc0,1,param_1 == 0);
  uVar1 = Out_frag_00008dd6(0xc0,1);
  *DAT_0000719c = uVar1;
  return unaff_r7;
}


// ===== 00006ef8 PowerHw_Task10ms_frag_00006ef8

/* compiler fragment; callers: PowerHw_Task10ms */

void PowerHw_Task10ms_frag_00006ef8(void)

{
  Out_frag_00008dd6(0xc0,1);
  return;
}


// ===== 00006f04 Board_GpioInit

undefined8 Board_GpioInit(void)

{
  undefined1 local_18;
  undefined1 uStack_17;
  undefined1 uStack_16;
  undefined1 uStack_15;
  undefined4 uStack_14;
  
  __aeabi_memclr(&local_18,5);
  Sysctrl_SetPeripheralGate(0x1c,1);
  AnalogMux_Select(0);
  Gpio_WriteOutputIO(0,6,0);
  Gpio_WriteOutputIO(0,7,0);
  Gpio_WriteOutputIO(0xc0,1,1);
  Gpio_WriteOutputIO(0xc0,7,1);
  Gpio_WriteOutputIO(0xc0,6,1);
  Gpio_WriteOutputIO(0,5,1);
  Gpio_WriteOutputIO(0x40,5,1);
  Gpio_WriteOutputIO(0x40,2,0);
  Gpio_WriteOutputIO(0x40,0xc,0);
  Gpio_WriteOutputIO(0x40,9,0);
  Gpio_WriteOutputIO(0,0xf,0);
  local_18 = 0;
  uStack_17 = 0;
  uStack_16 = 0;
  uStack_15 = 0;
  Gpio_Init(0x40,2,&local_18);
  Gpio_Init(0x40,0xc,&local_18);
  Gpio_Init(0x40,9,&local_18);
  Gpio_Init(0,0xf,&local_18);
  Gpio_Init(0,6,&local_18);
  Gpio_Init(0,7,&local_18);
  Gpio_Init(0xc0,1,&local_18);
  Gpio_Init(0x80,0xd,&local_18);
  Gpio_Init(0x80,0xe,&local_18);
  Gpio_Init(0x80,0xf,&local_18);
  uStack_17 = 1;
  uStack_15 = 1;
  Gpio_Init(0xc0,7,&local_18);
  Gpio_Init(0xc0,6,&local_18);
  Gpio_Init(0,5,&local_18);
  Gpio_Init(0x40,5,&local_18);
  local_18 = 1;
  uStack_16 = 2;
  Gpio_Init(0,0xc,&local_18);
  return CONCAT44(uStack_14,CONCAT13(uStack_15,CONCAT12(uStack_16,CONCAT11(uStack_17,local_18))));
}


// ===== 00007036 Led_SetPattern

/* fuzzy 0.80 from 0x080062f4 */

void Led_SetPattern(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  
  iVar1 = DAT_000071a0;
  if (param_1 < 8) {
    puVar3 = (undefined1 *)(DAT_000071a0 + param_1 * 0x14);
    *puVar3 = 1;
    *(int *)(puVar3 + 4) = param_2;
    *(int *)(puVar3 + 8) = param_2 + 4;
  }
  else {
    iVar2 = 0;
    do {
      puVar3 = (undefined1 *)(iVar1 + iVar2 * 0x14);
      *puVar3 = 1;
      *(int *)(puVar3 + 4) = param_2;
      *(int *)(puVar3 + 8) = param_2 + 4;
      iVar2 = iVar2 + 1;
    } while (iVar2 < 8);
  }
  return;
}


// ===== 00007068 Led_ShowSystemState

undefined4
Led_ShowSystemState(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  uint uVar4;
  
  iVar1 = DAT_000071a4;
  switch(param_1) {
  case 0:
    puVar3 = &LAB_000071cc;
    break;
  case 1:
    Led_SetPattern(8,&LAB_000071c4);
    puVar3 = &LAB_000071f8;
    uVar2 = 0;
    goto LAB_000070e0;
  case 2:
    Led_SetPattern(8,&LAB_000071c4);
    Led_SetPattern(0,&LAB_000071f8);
    puVar3 = &LAB_000071f8;
    uVar2 = 1;
    goto LAB_000070e0;
  case 3:
    uVar4 = 0;
    do {
      if (((uint)*(byte *)(iVar1 + 1) & 1 << (uVar4 & 0xff)) == 0) {
        puVar3 = &LAB_000071c4;
      }
      else {
        puVar3 = &LAB_000071f8;
      }
      Led_SetPattern(uVar4,puVar3);
      uVar4 = uVar4 + 1;
    } while ((int)uVar4 < 8);
    return param_4;
  case 4:
    puVar3 = &LAB_000071f0;
    break;
  case 5:
    puVar3 = &LAB_000071dc;
    break;
  case 6:
    puVar3 = &LAB_00007204;
    break;
  case 7:
    puVar3 = &LAB_000071c4;
    break;
  default:
    goto switchD_0000707a_default;
  }
  uVar2 = 8;
LAB_000070e0:
  Led_SetPattern(uVar2,puVar3);
switchD_0000707a_default:
  return param_4;
}


// ===== 000070e8 Led_ShowChannelState

undefined4 Led_ShowChannelState(undefined4 param_1,int param_2)

{
  undefined1 *puVar1;
  undefined4 unaff_r7;
  
  if (param_2 == 3) {
    puVar1 = &LAB_000071f8;
  }
  else if (param_2 == 8) {
    puVar1 = &LAB_000071c4;
  }
  else if (param_2 == 9) {
    puVar1 = &LAB_0000720c;
  }
  else if (param_2 == 10) {
    puVar1 = &LAB_00007214;
  }
  else {
    if (param_2 != 0xb) {
      return unaff_r7;
    }
    puVar1 = &LAB_0000721c;
  }
  Led_SetPattern(param_1,puVar1);
  return unaff_r7;
}


// ===== 00007118 Led_Tick

/* fuzzy 0.80 from 0x08006418 */

undefined4 Led_Tick(int param_1,short param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined1 uVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)(DAT_000071a0 + param_1 * 0x14);
  bVar1 = *pbVar3;
  if (bVar1 == 0) {
    return param_4;
  }
  if (bVar1 == 2) {
    if ((*(short *)(pbVar3 + 0x10) != 0) &&
       (param_2 = *(short *)(pbVar3 + 0x10) - param_2, *(short *)(pbVar3 + 0x10) = param_2,
       param_2 != 0)) {
      return param_4;
    }
    bVar1 = pbVar3[0xc];
    pbVar3[0xc] = bVar1 + 1;
    if ((ushort)(byte)(bVar1 + 1) < **(ushort **)(pbVar3 + 4)) {
      *(undefined2 *)(pbVar3 + 0x10) =
           *(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4 + 2);
      uVar2 = (undefined1)*(undefined2 *)(*(int *)(pbVar3 + 8) + (uint)pbVar3[0xc] * 4);
      goto LAB_0000718c;
    }
    if (*(short *)(pbVar3 + 0xe) == 0) {
      *pbVar3 = 0;
      uVar2 = 0;
      goto LAB_0000718c;
    }
    pbVar3[0xc] = 0;
  }
  else {
    if (1 < bVar1) {
      *pbVar3 = 0;
      return param_4;
    }
    pbVar3[0xc] = 0;
    *(undefined2 *)(pbVar3 + 0xe) = *(undefined2 *)(*(int *)(pbVar3 + 4) + 2);
    *pbVar3 = 2;
  }
  *(undefined2 *)(pbVar3 + 0x10) = *(undefined2 *)(*(int *)(pbVar3 + 8) + 2);
  uVar2 = (undefined1)**(undefined2 **)(pbVar3 + 8);
LAB_0000718c:
  Led_Tick_frag_00006ea8(param_1,uVar2);
  return param_4;
}


// ===== 000071a8 Leds_Tick

undefined4 Leds_Tick(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    Led_Tick(iVar1,param_1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 8);
  Board_UpdateOutputs();
  return param_4;
}


// ===== 00007364 App_InitChannels

/* fuzzy 0.99 from 0x080066c0 */

undefined4 App_InitChannels(void)

{
  int iVar1;
  undefined4 in_r3;
  int iVar2;
  
  iVar1 = DAT_00007578;
  PowerStage_Off(DAT_00007578);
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
  ChannelGroup_Add(iVar2,iVar1 + 0x7a8);
  return in_r3;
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


// ===== 00007912 memcmp

undefined4 memcmp(byte *param_1,byte *param_2,int param_3)

{
  while( true ) {
    if (param_3 == 0) {
      return 0;
    }
    if (*param_1 != *param_2) break;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    param_3 = param_3 + -1;
  }
  if (*param_1 < *param_2) {
    return 0xffffffff;
  }
  return 1;
}


// ===== 0000793a PendSV_Handler

void PendSV_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0000793c Bt_ClearAllIntFlag

/* bt.c line 154 */

undefined4 Bt_ClearAllIntFlag(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_0000799c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_000079a4,DAT_000079a0,0x9a);
  }
  *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) & 0xfffffffe;
  *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) & 0xfffffffb;
  *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) & 0xffffffdf;
  *(uint *)(iVar1 + 0x14) = DAT_000079a8 & *(uint *)(iVar1 + 0x14);
  *(uint *)(iVar1 + 0x14) = DAT_000079d8 & *(uint *)(iVar1 + 0x14);
  *(uint *)(iVar1 + 0x14) = DAT_000079dc & *(uint *)(iVar1 + 0x14);
  *(uint *)(iVar1 + 0x14) = DAT_000079e0 & *(uint *)(iVar1 + 0x14);
  return 0;
}


// ===== 000079ac Bt_IrqDispatch

/* bt.c */

undefined4 Bt_IrqDispatch(uint param_1)

{
  code *pcVar1;
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    pcVar1 = (code *)*DAT_000079e4;
  }
  else if (param_1 == 2) {
    pcVar1 = (code *)DAT_000079e4[2];
  }
  else if (param_1 < 2) {
    pcVar1 = (code *)DAT_000079e4[1];
  }
  else {
    if (param_1 != 3) {
      return unaff_r7;
    }
    pcVar1 = (code *)DAT_000079e4[3];
  }
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)();
  }
  return unaff_r7;
}


// ===== 000079fc Bt_Mode23_Init

/* BT units 0..2 (TIM0..2) PWM mode */

undefined8 Bt_Mode23_Init(byte param_1,char *param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint *puVar4;
  uint local_20;
  
  uVar3 = DAT_00007cac;
  puVar2 = DAT_00007ca8;
  uVar1 = local_20 >> 8;
  local_20 = local_20 & 0xffffff00;
  if (param_1 == 0) {
LAB_00007a38:
    puVar4 = DAT_00007cb8;
    if (param_1 == 0) {
      *DAT_00007cb8 = ((int)*param_2 & 3U) << 0xc | DAT_00007d04 & *DAT_00007cb8;
      *puVar4 = ((int)param_2[2] & 7U) << 4 | *puVar4 & 0xffffff8f;
      *puVar4 = ((int)param_2[3] & 1U) << 2 | *puVar4 & 0xfffffffb;
      *puVar4 = ((int)param_2[4] & 1U) << 1 | *puVar4 & 0xfffffffd;
      *puVar4 = ((int)param_2[5] & 1U) << 3 | *puVar4 & 0xfffffff7;
      *puVar4 = (uint)(byte)param_2[6] << 0xe & (uint)puVar4 >> 0x10 | DAT_00007d3c & *puVar4;
      *puVar4 = (uint)(byte)param_2[7] << 0x11 & (uint)puVar4 >> 0xd | DAT_00007d98 & *puVar4;
      *puVar4 = ((int)param_2[1] & 1U) << 0x1b | uVar3 & *puVar4;
      *puVar2 = *(undefined4 *)(param_2 + 8);
      goto LAB_000079e8;
    }
LAB_00007a44:
    puVar4 = DAT_00007d44;
    if (param_1 == 2) {
      *DAT_00007d44 = ((int)*param_2 & 3U) << 0xc | DAT_00007d04 & *DAT_00007d44;
      *puVar4 = ((int)param_2[2] & 7U) << 4 | *puVar4 & 0xffffff8f;
      *puVar4 = ((int)param_2[3] & 1U) << 2 | *puVar4 & 0xfffffffb;
      *puVar4 = ((int)param_2[4] & 1U) << 1 | *puVar4 & 0xfffffffd;
      *puVar4 = ((int)param_2[5] & 1U) << 3 | *puVar4 & 0xfffffff7;
      *puVar4 = (uint)(byte)param_2[6] << 0xe & (uint)puVar4 >> 0x10 | DAT_00007d3c & *puVar4;
      *puVar4 = (uint)(byte)param_2[7] << 0x11 & (uint)puVar4 >> 0xd | DAT_00007d98 & *puVar4;
      *puVar4 = ((int)param_2[1] & 1U) << 0x1b | uVar3 & *puVar4;
      puVar2[2] = *(undefined4 *)(param_2 + 0x10);
      goto LAB_000079e8;
    }
    if (1 < param_1) {
      local_20 = CONCAT31((int3)uVar1,1);
      goto LAB_000079e8;
    }
  }
  else if (param_1 != 1) {
    if (param_1 != 2) {
      DDL_AssertHook(DAT_00007cb4,DAT_00007cb0,0x3d8);
      goto LAB_00007a38;
    }
    goto LAB_00007a44;
  }
  puVar4 = DAT_00007d40;
  *DAT_00007d40 = ((int)*param_2 & 3U) << 0xc | DAT_00007d04 & *DAT_00007d40;
  *puVar4 = ((int)param_2[2] & 7U) << 4 | *puVar4 & 0xffffff8f;
  *puVar4 = ((int)param_2[3] & 1U) << 2 | *puVar4 & 0xfffffffb;
  *puVar4 = ((int)param_2[4] & 1U) << 1 | *puVar4 & 0xfffffffd;
  *puVar4 = ((int)param_2[5] & 1U) << 3 | *puVar4 & 0xfffffff7;
  *puVar4 = (uint)(byte)param_2[6] << 0xe & (uint)puVar4 >> 0x10 | DAT_00007d3c & *puVar4;
  *puVar4 = (uint)(byte)param_2[7] << 0x11 & (uint)puVar4 >> 0xd | DAT_00007d98 & *puVar4;
  *puVar4 = ((int)param_2[1] & 1U) << 0x1b | uVar3 & *puVar4;
  puVar2[1] = *(undefined4 *)(param_2 + 0xc);
LAB_000079e8:
  return CONCAT44(local_20,(int)(char)local_20);
}


// ===== 00007c34 Bt_M23_EnPWM_Output

/* bt.c line 1056 */

undefined4 Bt_M23_EnPWM_Output(int param_1,uint param_2,uint param_3)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007d9c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007cb4,DAT_00007cb0,0x420);
  }
  *(uint *)(iVar1 + 0x30) = (param_2 & 1) << 0xc | DAT_00007da0 & *(uint *)(iVar1 + 0x30);
  *(uint *)(iVar1 + 0x30) = (param_3 & 1) << 0xb | DAT_00007da8 & *(uint *)(iVar1 + 0x30);
  return 0;
}


// ===== 00007c84 Bt_M23_Run

/* bt.c */

undefined4 Bt_M23_Run(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007d9c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007cb4,DAT_00007cb0,DAT_00007da4);
  }
  *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) | 1;
  return 0;
}


// ===== 00007cbc Bt_M23_ARRSet

/* bt.c line 1120 */

undefined4 Bt_M23_ARRSet(int param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  
  puVar1 = (uint *)(param_1 * 0x100 + DAT_00007d9c);
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007e84,DAT_00007dac,0x460);
  }
  *puVar1 = *puVar1 & 0xffff0000 | param_2;
  puVar1[3] = (param_3 & 1) << 7 | puVar1[3] & 0xffffff7f;
  return 0;
}


// ===== 00007d08 Bt_M23_Cnt16Set

/* bt.c */

longlong Bt_M23_Cnt16Set(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007d9c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007e84,DAT_00007dac,DAT_00007db0);
  }
  *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) & 0xffff0000 | param_2;
  return (ulonglong)param_4 << 0x20;
}


// ===== 00007d48 Bt_M23_CCR_Set

/* bt.c line 1184 (PWM compare value) */

undefined8 Bt_M23_CCR_Set(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  iVar1 = param_1 * 0x100 + DAT_00007d9c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007e84,DAT_00007dac,0x4a0);
  }
  if (param_2 == 0) {
    *(uint *)(iVar1 + 0x3c) = param_3 | DAT_00007e88 & *(uint *)(iVar1 + 0x3c);
  }
  else if (param_2 == 1) {
    *(uint *)(iVar1 + 0x40) = param_3 | DAT_00007e88 & *(uint *)(iVar1 + 0x40);
  }
  else {
    uVar2 = 1;
  }
  return CONCAT44(param_4,uVar2);
}


// ===== 00007db4 Bt_M23_PortOutput_Cfg

/* bt.c */

longlong Bt_M23_PortOutput_Cfg(int param_1,int param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007e8c;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007e84,DAT_00007e94,DAT_00007e90);
  }
  *(uint *)(iVar1 + 0x24) = *(uint *)(iVar1 + 0x24) & 0xffffffef;
  *(uint *)(iVar1 + 0x1c) = (int)*(char *)(param_2 + 1) & 7U | *(uint *)(iVar1 + 0x1c) & 0xfffffff8;
  *(uint *)(iVar1 + 0x1c) =
       ((int)*(char *)(param_2 + 2) & 1U) << 3 | *(uint *)(iVar1 + 0x1c) & 0xfffffff7;
  *(uint *)(iVar1 + 0x24) = (*(byte *)(param_2 + 3) & 1) << 6 | *(uint *)(iVar1 + 0x24) & 0xffffffbf
  ;
  *(uint *)(iVar1 + 0xc) =
       ((int)*(char *)(param_2 + 4) & 3U) << 0x15 | DAT_00007e98 & *(uint *)(iVar1 + 0xc);
  *(uint *)(iVar1 + 0x24) = *(uint *)(iVar1 + 0x24) & 0xffffffdf;
  *(uint *)(iVar1 + 0x1c) =
       ((int)*(char *)(param_2 + 6) & 7U) << 4 | *(uint *)(iVar1 + 0x1c) & 0xffffff8f;
  *(uint *)(iVar1 + 0x1c) =
       ((int)*(char *)(param_2 + 7) & 1U) << 7 | *(uint *)(iVar1 + 0x1c) & 0xffffff7f;
  *(uint *)(iVar1 + 0x24) = (*(byte *)(param_2 + 8) & 1) << 7 | *(uint *)(iVar1 + 0x24) & 0xffffff7f
  ;
  *(uint *)(iVar1 + 0x24) =
       ((int)*(char *)(param_2 + 9) & 3U) << 0xc | DAT_00007ed0 & *(uint *)(iVar1 + 0x24);
  return (ulonglong)param_4 << 0x20;
}


// ===== 00007e9c Bt_M23_SetDeadTime

/* (inferred) */

longlong Bt_M23_SetDeadTime(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = param_1 * 0x100 + DAT_00007ed4;
  if (((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) {
    DDL_AssertHook(DAT_00007edc,DAT_00007ed8,DAT_00007ee0);
  }
  *(uint *)(iVar1 + 0x34) = param_2 | *(uint *)(iVar1 + 0x34) & 0xffffff00;
  return (ulonglong)param_4 << 0x20;
}


// ===== 00007ee4 Tim3_ClearIntFlags

/* TIM3 0x40005814 */

undefined4 Tim3_ClearIntFlags(void)

{
  uint *puVar1;
  
  puVar1 = DAT_00007f60;
  *DAT_00007f60 = *DAT_00007f60 & 0xfffffffe;
  *puVar1 = *puVar1 & 0xfffffffb;
  *puVar1 = *puVar1 & 0xfffffff7;
  *puVar1 = *puVar1 & 0xffffffef;
  *puVar1 = *puVar1 & 0xffffffdf;
  *puVar1 = *puVar1 & 0xffffffbf;
  *puVar1 = *puVar1 & 0xffffff7f;
  *puVar1 = DAT_00007f64 & *puVar1;
  *puVar1 = DAT_00007f68 & *puVar1;
  *puVar1 = DAT_00007f6c & *puVar1;
  *puVar1 = DAT_00007f70 & *puVar1;
  *puVar1 = DAT_00007f74 & *puVar1;
  *puVar1 = DAT_00007f78 & *puVar1;
  *puVar1 = DAT_00007f7c & *puVar1;
  *puVar1 = DAT_00007f80 & *puVar1;
  return 0;
}


// ===== 00007f84 frag_00007f84

/* compiler fragment; callers:  */

undefined4 frag_00007f84(void)

{
  *DAT_0000810c = *DAT_0000810c | 1;
  return 0;
}


// ===== 00007f92 frag_00007f92

/* compiler fragment; callers:  */

undefined4 frag_00007f92(uint param_1)

{
  *DAT_00008110 = *DAT_00008110 & 0xffff0000 | param_1;
  return 0;
}


// ===== 00007fa2 Tim3_Mode23_Init

/* TIM3 M23CR 0x4000580C */

undefined4 Tim3_Mode23_Init(char *param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_0000810c;
  *DAT_0000810c = ((int)*param_1 & 3U) << 0xc | DAT_00008118 & *DAT_0000810c;
  *puVar1 = ((int)param_1[2] & 7U) << 4 | *puVar1 & 0xffffff8f;
  *puVar1 = ((int)param_1[3] & 1U) << 2 | *puVar1 & 0xfffffffb;
  *puVar1 = ((int)param_1[4] & 1U) << 1 | *puVar1 & 0xfffffffd;
  *puVar1 = ((int)param_1[5] & 1U) << 3 | *puVar1 & 0xfffffff7;
  *puVar1 = (uint)(byte)param_1[6] << 0xe & (uint)puVar1 >> 0x10 | DAT_00008104 & *puVar1;
  *puVar1 = ((byte)param_1[7] & 1) << 0x11 | DAT_0000811c & *puVar1;
  *puVar1 = ((int)param_1[1] & 1U) << 0x1b | DAT_00008120 & *puVar1;
  *DAT_00008124 = *(undefined4 *)(param_1 + 8);
  return 0;
}


// ===== 0000804a Tim3_M23_EnPWM_Output

/* TIM3 0x40005830 bits 11/12 (inferred) */

undefined4 Tim3_M23_EnPWM_Output(int param_1,int param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_00008074;
  *DAT_00008074 = param_1 << 0xc & (uint)DAT_00008074 >> 0x12 | DAT_00008108 & *DAT_00008074;
  *puVar1 = param_2 << 0xb & (uint)puVar1 >> 0x13 | DAT_00008100 & *puVar1;
  return 0;
}


// ===== 00008078 Tim3_M23_Run

/* TIM3 M23CR.CTEN */

undefined4 Tim3_M23_Run(void)

{
  *DAT_0000810c = *DAT_0000810c | 1;
  return 0;
}


// ===== 0000807a Tim3_M23_ARRSet

/* TIM3 ARR 0x40005800, buffer bit (inferred) */

undefined4 Tim3_M23_ARRSet(uint param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_000080fc;
  *DAT_000080fc = *DAT_000080fc & 0xffff0000 | param_1;
  puVar1[3] = (param_2 & 1) << 7 | puVar1[3] & 0xffffff7f;
  return 0;
}


// ===== 00008098 Tim3_M23_Cnt16Set

/* TIM3 CNT 0x40005804 */

undefined4 Tim3_M23_Cnt16Set(uint param_1)

{
  *DAT_00008110 = *DAT_00008110 & 0xffff0000 | param_1;
  return 0;
}


// ===== 0000809a Tim3_M23_CCR_Set

/* TIM3 CCR0A..CCR2B at 0x4000583C */

undefined4 Tim3_M23_CCR_Set(int param_1,uint param_2)

{
  if (param_1 == 0) {
    *DAT_00008114 = param_2 | DAT_00008128 & *DAT_00008114;
    return 0;
  }
  if (param_1 == 1) {
    DAT_00008114[1] = param_2 | DAT_00008128 & DAT_00008114[1];
    return 0;
  }
  if (param_1 == 2) {
    DAT_00008114[2] = param_2 | DAT_00008128 & DAT_00008114[2];
    return 0;
  }
  if (param_1 == 3) {
    DAT_00008114[3] = param_2 | DAT_00008128 & DAT_00008114[3];
    return 0;
  }
  if (param_1 == 4) {
    DAT_00008114[4] = param_2 | DAT_00008128 & DAT_00008114[4];
    return 0;
  }
  if (param_1 == 5) {
    DAT_00008114[5] = param_2 | DAT_00008128 & DAT_00008114[5];
    return 0;
  }
  return 1;
}


// ===== 0000812c Tim3_M23_PortOutput_Cfg

/* (inferred) */

undefined8 Tim3_M23_PortOutput_Cfg(uint param_1,int param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  uint *puVar2;
  uint local_18;
  
  puVar2 = DAT_0000839c;
  uVar1 = DAT_00008398;
  local_18 = param_4 & 0xffffff00;
  if (param_1 == 0) {
    DAT_0000839c[6] = DAT_0000839c[6] & 0xffffffef;
    puVar2[4] = *(byte *)(param_2 + 1) & 7 | puVar2[4] & 0xfffffff8;
    puVar2[4] = ((int)*(char *)(param_2 + 2) & 1U) << 3 | puVar2[4] & 0xfffffff7;
    puVar2[6] = (*(byte *)(param_2 + 3) & 1) << 6 | puVar2[6] & 0xffffffbf;
    *puVar2 = ((int)*(char *)(param_2 + 4) & 3U) << 0x15 | DAT_000083a0 & *puVar2;
    puVar2[6] = puVar2[6] & 0xffffffdf;
    puVar2[4] = ((int)*(char *)(param_2 + 6) & 7U) << 4 | puVar2[4] & 0xffffff8f;
    puVar2[4] = ((int)*(char *)(param_2 + 7) & 1U) << 7 | puVar2[4] & 0xffffff7f;
    puVar2[6] = (*(byte *)(param_2 + 8) & 1) << 7 | puVar2[6] & 0xffffff7f;
    puVar2[6] = ((int)*(char *)(param_2 + 9) & 3U) << 0xc | uVar1 & puVar2[6];
  }
  else if (param_1 == 2) {
    DAT_0000839c[8] = DAT_0000839c[8] & 0xffffffef;
    puVar2[4] = ((int)*(char *)(param_2 + 1) & 7U) << 0x10 | DAT_000083ac & puVar2[4];
    puVar2[4] = ((int)*(char *)(param_2 + 2) & 1U) << 0x13 | DAT_000083b0 & puVar2[4];
    puVar2[8] = (*(byte *)(param_2 + 3) & 1) << 6 | puVar2[8] & 0xffffffbf;
    *puVar2 = ((int)*(char *)(param_2 + 4) & 3U) << 0x15 | DAT_000083a0 & *puVar2;
    puVar2[8] = puVar2[8] & 0xffffffdf;
    puVar2[4] = ((int)*(char *)(param_2 + 6) & 7U) << 0x14 | DAT_000083b4 & puVar2[4];
    puVar2[4] = ((int)*(char *)(param_2 + 7) & 1U) << 0x17 | DAT_000083b8 & puVar2[4];
    puVar2[8] = (*(byte *)(param_2 + 8) & 1) << 7 | puVar2[8] & 0xffffff7f;
    puVar2[8] = ((int)*(char *)(param_2 + 9) & 3U) << 0xc | uVar1 & puVar2[8];
  }
  else if (param_1 < 2) {
    DAT_0000839c[7] = DAT_0000839c[7] & 0xffffffef;
    puVar2[4] = ((int)*(char *)(param_2 + 1) & 7U) << 8 | DAT_00008394 & puVar2[4];
    puVar2[4] = ((int)*(char *)(param_2 + 2) & 1U) << 0xb | DAT_000083a4 & puVar2[4];
    puVar2[7] = (*(byte *)(param_2 + 3) & 1) << 6 | puVar2[7] & 0xffffffbf;
    *puVar2 = ((int)*(char *)(param_2 + 4) & 3U) << 0x15 | DAT_000083a0 & *puVar2;
    puVar2[7] = puVar2[7] & 0xffffffdf;
    puVar2[4] = ((int)*(char *)(param_2 + 6) & 7U) << 0xc | DAT_000083a8 & puVar2[4];
    puVar2[4] = ((int)*(char *)(param_2 + 7) & 1U) << 0xf | DAT_00008390 & puVar2[4];
    puVar2[7] = (*(byte *)(param_2 + 8) & 1) << 7 | puVar2[7] & 0xffffff7f;
    puVar2[7] = ((int)*(char *)(param_2 + 9) & 3U) << 0xc | uVar1 & puVar2[7];
  }
  else {
    local_18 = CONCAT31((int3)(param_4 >> 8),1);
  }
  return CONCAT44(local_18,(int)(char)local_18);
}


// ===== 000083bc Tim3_M23_SetDeadTime

/* TIM3 0x40005834 low byte (inferred) */

undefined4 Tim3_M23_SetDeadTime(uint param_1)

{
  *DAT_000083d0 = param_1 | *DAT_000083d0 & 0xffffff00;
  return 0;
}


// ===== 000083d4 Adt_ConfigPwm_frag_000083d4

/* compiler fragment */

void Adt_ConfigPwm_frag_000083d4(uint param_1)

{
  if (-1 < (int)param_1) {
    *DAT_000084f4 = 1 << (param_1 & 0x1f);
  }
  return;
}


// ===== 000083e6 NVIC_SetPriority

/* CMSIS */

void NVIC_SetPriority(uint param_1,uint param_2)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = (param_1 & 3) << 3;
  if ((int)param_1 < 0) {
    param_1 = (param_1 & 0xf) - 8;
    iVar3 = DAT_000084fc;
  }
  else {
    iVar3 = DAT_000084f8;
  }
  puVar1 = (uint *)(iVar3 + (param_1 & 0xfffffffc));
  *puVar1 = ((param_2 & 3) << 6) << iVar2 | ~(0xff << iVar2) & *puVar1;
  return;
}


// ===== 0000841a Adt_IrqChannel

/* advanced timers TIM4..6 */

void Adt_IrqChannel(char param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint *puVar3;
  
  iVar1 = (uint)(byte)(param_1 - 4) * 0x400 + DAT_00008500;
  puVar2 = (undefined4 *)(DAT_00008504 + (uint)(byte)(param_1 - 4) * 0x40);
  puVar3 = (uint *)(iVar1 + 0x100);
  if ((*puVar3 & 1) != 0) {
    if ((code *)*puVar2 != (code *)0x0) {
      (*(code *)*puVar2)();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xfffffffe;
  }
  if ((*puVar3 >> 1 & 1) != 0) {
    if ((code *)puVar2[1] != (code *)0x0) {
      (*(code *)puVar2[1])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xfffffffd;
  }
  if ((*puVar3 >> 2 & 1) != 0) {
    if ((code *)puVar2[2] != (code *)0x0) {
      (*(code *)puVar2[2])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xfffffffb;
  }
  if ((*puVar3 >> 3 & 1) != 0) {
    if ((code *)puVar2[3] != (code *)0x0) {
      (*(code *)puVar2[3])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xfffffff7;
  }
  if ((*puVar3 >> 6 & 1) != 0) {
    if ((code *)puVar2[6] != (code *)0x0) {
      (*(code *)puVar2[6])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xffffffbf;
  }
  if ((*puVar3 >> 7 & 1) != 0) {
    if ((code *)puVar2[7] != (code *)0x0) {
      (*(code *)puVar2[7])();
    }
    *(undefined4 *)(iVar1 + 0x104) = 0xffffff7f;
  }
  if ((*puVar3 >> 8 & 1) != 0) {
    if ((code *)puVar2[8] != (code *)0x0) {
      (*(code *)puVar2[8])();
    }
    *(undefined4 *)(iVar1 + 0x104) = DAT_00008508;
  }
  if ((*puVar3 >> 0xe & 1) != 0) {
    if ((code *)puVar2[0xe] != (code *)0x0) {
      (*(code *)puVar2[0xe])();
    }
    *(undefined4 *)(iVar1 + 0x104) = DAT_0000850c;
  }
  if ((*puVar3 >> 0xf & 1) != 0) {
    if ((code *)puVar2[0xf] != (code *)0x0) {
      (*(code *)puVar2[0xf])();
    }
    *(undefined4 *)(iVar1 + 0x104) = DAT_00008510;
  }
  return;
}


// ===== 00008514 Adt_CHxXPortCfg

/* per-channel output config (inferred) */

undefined4 Adt_CHxXPortCfg(int param_1,int param_2,char *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = param_1 * 0x400 + DAT_000086f0;
  if ((2 < param_1) || (param_3 == (char *)0x0)) {
    return 4;
  }
  if (param_2 == 0) {
    *(uint *)(iVar3 + 0x58) = (int)*param_3 & 1U | *(uint *)(iVar3 + 0x58) & 0xfffffffe;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[5] & 1U) << 1 | *(uint *)(iVar3 + 0x58) & 0xfffffffd;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[6] & 1U) << 2 | *(uint *)(iVar3 + 0x58) & 0xfffffffb;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[4] & 1U) << 3 | *(uint *)(iVar3 + 0x58) & 0xfffffff7;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[3] & 3U) << 4 | *(uint *)(iVar3 + 0x58) & 0xffffffcf;
    *(uint *)(iVar3 + 0x58) = ((int)param_3[2] & 3U) << 6 | *(uint *)(iVar3 + 0x58) & 0xffffff3f;
    *(uint *)(iVar3 + 0x58) = ((byte)param_3[1] & 1) << 8 | DAT_000086f4 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) = ((int)param_3[8] & 3U) << 9 | DAT_000086f8 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) = ((int)param_3[7] & 3U) << 0xb | DAT_000086fc & *(uint *)(iVar3 + 0x58)
    ;
    *(uint *)(iVar3 + 0x68) = (byte)param_3[9] & 1 | *(uint *)(iVar3 + 0x68) & 0xfffffffe;
    uVar4 = *(uint *)(iVar3 + 0x68) & 0xfffffff9;
    uVar1 = (int)param_3[10] << 1;
    uVar2 = 6;
  }
  else {
    if (param_2 != 1) {
      return 4;
    }
    uVar4 = DAT_000086f0 >> 0xe;
    *(uint *)(iVar3 + 0x58) = (int)*param_3 << 0x10 & uVar4 | DAT_00008700 & *(uint *)(iVar3 + 0x58)
    ;
    *(uint *)(iVar3 + 0x58) =
         (int)param_3[5] << 0x11 & uVar4 << 1 | DAT_00008704 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         (int)param_3[6] << 0x12 & uVar4 << 2 | DAT_00008708 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         (int)param_3[4] << 0x13 & uVar4 << 3 | DAT_0000870c & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((int)param_3[3] & 3U) << 0x14 | DAT_00008710 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((int)param_3[2] & 3U) << 0x16 | DAT_00008714 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((byte)param_3[1] & 1) << 0x18 | DAT_000086e8 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((int)param_3[8] & 3U) << 0x19 | DAT_000086ec & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x58) =
         ((int)param_3[7] & 3U) << 0x1b | DAT_000087c4 & *(uint *)(iVar3 + 0x58);
    *(uint *)(iVar3 + 0x68) = ((byte)param_3[9] & 1) << 4 | *(uint *)(iVar3 + 0x68) & 0xffffffef;
    uVar4 = *(uint *)(iVar3 + 0x68) & 0xffffff9f;
    uVar1 = (int)param_3[10] << 5;
    uVar2 = 0x60;
  }
  *(uint *)(iVar3 + 0x68) = uVar2 & uVar1 | uVar4;
  return 0;
}


// ===== 00008718 Adt_Init

/* ADT units 0..2 (TIM4..6), count mode */

undefined4 Adt_Init(int param_1,char *param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = param_1 * 0x400 + DAT_000087dc;
  if (((2 < param_1) || (param_2 == (char *)0x0)) || (5 < *param_2)) {
    return 4;
  }
  *(uint *)(iVar2 + 0x50) = ((int)*param_2 & 7U) << 1 | *(uint *)(iVar2 + 0x50) & 0xfffffff1;
  *(uint *)(iVar2 + 0x50) = ((int)param_2[1] & 1U) << 8 | DAT_000087e0 & *(uint *)(iVar2 + 0x50);
  *(uint *)(iVar2 + 0x50) = ((int)param_2[2] & 7U) << 4 | *(uint *)(iVar2 + 0x50) & 0xffffff8f;
  iVar2 = 0;
  do {
    *(undefined4 *)(DAT_00008818 + param_1 * 0x40 + iVar2 * 4) = 0;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  cVar1 = (char)param_1 + '\x12';
  Adt_ConfigPwm_frag_000083d4((int)cVar1);
  uVar3 = (uint)cVar1;
  if (-1 < (int)uVar3) {
    *DAT_0000881c = 1 << (uVar3 & 0x1f);
  }
  NVIC_SetPriority(uVar3,3);
  return 0;
}


// ===== 000087a8 Adt_StartCount

undefined4 Adt_StartCount(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 * 0x400 + DAT_000087dc;
  if (param_1 < 3) {
    *(uint *)(iVar1 + 0x50) = *(uint *)(iVar1 + 0x50) | 1;
    return 0;
  }
  return 4;
}


// ===== 000087c8 Adt_SetPeriod

/* compiler fragment; callers: PowerHw_PwmInit */

undefined4 Adt_SetPeriod(int param_1,undefined4 param_2)

{
  if (param_1 < 3) {
    *(undefined4 *)(param_1 * 0x400 + DAT_00008820 + 4) = param_2;
    return 0;
  }
  return 4;
}


// ===== 000087e4 Adt_SetCompareValue

undefined4 Adt_SetCompareValue(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = param_1 * 0x400 + DAT_00008820;
  if (2 < param_1) {
    return 4;
  }
  if (param_2 == 0) {
    *(undefined4 *)(iVar1 + 0x10) = param_3;
  }
  else if (param_2 == 1) {
    *(undefined4 *)(iVar1 + 0x14) = param_3;
  }
  else if (param_2 == 2) {
    *(undefined4 *)(iVar1 + 0x18) = param_3;
  }
  else {
    if (param_2 != 3) {
      return 4;
    }
    *(undefined4 *)(iVar1 + 0x1c) = param_3;
  }
  return 0;
}


// ===== 00008824 __aeabi_memclr

/* DDL_ZERO_STRUCT */

undefined4 __aeabi_memclr(int param_1,int param_2)

{
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    return 0;
  }
  if (param_2 != 0) {
    __aeabi_memclr();
  }
  return unaff_r7;
}


// ===== 00008836 delay1ms

void delay1ms(int param_1)

{
  uint uVar1;
  int iVar2;
  
  while (iVar2 = param_1 + -1, param_1 != 0) {
    uVar1 = __aeabi_uidivmod(*DAT_00008858,1000);
    uVar1 = uVar1 >> 1;
    do {
      uVar1 = uVar1 - 1;
      param_1 = iVar2;
    } while (uVar1 != 0);
  }
  return;
}


// ===== 0000885c Sysctrl_ClkSourceEnable

undefined4 Sysctrl_ClkSourceEnable(uint param_1,int param_2)

{
  uint *puVar1;
  uint *puVar2;
  undefined4 uVar3;
  uint uVar4;
  
  puVar1 = DAT_00008abc;
  uVar3 = 0;
  DAT_00008abc[2] = DAT_00008ac0;
  puVar1[2] = DAT_00008ac4;
  puVar2 = DAT_00008adc;
  uVar4 = (uint)(param_2 != 0);
  if (param_1 == 0) {
    *puVar1 = uVar4 | *puVar1 & 0xfffffffe;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[3] >> 0xb & 1) == 0);
    }
  }
  else if (param_1 == 2) {
    *puVar1 = uVar4 << 2 | *puVar1 & 0xfffffffb;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[5] >> 0xc & 1) == 0);
    }
  }
  else if (param_1 < 2) {
    DAT_00008adc[0x10] = DAT_00008adc[0x10] | 1;
    puVar2[0x10] = puVar2[0x10] | 2;
    *puVar1 = uVar4 << 1 | *puVar1 & 0xfffffffd;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[4] >> 6 & 1) == 0);
    }
  }
  else if (param_1 == 4) {
    *puVar1 = uVar4 << 4 | *puVar1 & 0xffffffef;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[0xf] >> 0x12 & 1) == 0);
    }
  }
  else if (param_1 < 4) {
    *DAT_00008adc = (uint)puVar1 >> 0x10 | *DAT_00008adc;
    *puVar2 = (uint)puVar1 >> 0xf | *puVar2;
    *puVar1 = uVar4 << 3 | *puVar1 & 0xfffffff7;
    if (uVar4 != 0) {
      do {
      } while ((puVar1[6] >> 6 & 1) == 0);
    }
  }
  else {
    uVar3 = 4;
  }
  return uVar3;
}


// ===== 0000892a Sysctrl_ClkInit_frag_0000892a

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_0000892a(uint param_1)

{
  *DAT_00008b8c = param_1 & 3 | *DAT_00008b8c & 0xfffffffc;
  return 0;
}


// ===== 0000893e Sysctrl_SetDivider

undefined4 Sysctrl_SetDivider(uint param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_00008b90;
  *DAT_00008b90 = (param_1 & 3) << 2 | *DAT_00008b90 & 0xfffffff3;
  *puVar1 = param_2 & 3 | *puVar1 & 0xfffffffc;
  return 0;
}


// ===== 00008962 Sysctrl_ClkInit_frag_00008962

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008962(uint param_1)

{
  *DAT_00008b8c = (param_1 & 3) << 4 | *DAT_00008b8c & 0xffffffcf;
  return 0;
}


// ===== 00008966 Sysctrl_ClkInit_frag_00008966

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008966(uint param_1)

{
  *DAT_00008b94 = (param_1 & 3) << 10 | DAT_00008b98 & *DAT_00008b94;
  return 0;
}


// ===== 00008976 Sysctrl_ClkInit_frag_00008976

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008976(uint param_1)

{
  *DAT_00008b90 = (param_1 & 3) << 4 | *DAT_00008b90 & 0xffffffcf;
  return 0;
}


// ===== 0000898a Sysctrl_ClkInit_frag_0000898a

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_0000898a(uint param_1)

{
  *DAT_00008b9c = (param_1 & 7) << 0xf | DAT_00008ba0 & *DAT_00008b9c;
  return 0;
}


// ===== 000089a2 Sysctrl_SysClkSwitch

longlong Sysctrl_SysClkSwitch(uint param_1)

{
  uint *puVar1;
  uint unaff_r7;
  
  puVar1 = DAT_00008abc;
  DAT_00008abc[2] = DAT_00008ac0;
  puVar1[2] = DAT_00008ac4;
  *puVar1 = (param_1 & 7) << 5 | *puVar1 & 0xffffff1f;
  Sysctrl_frag_0000a268();
  return (ulonglong)unaff_r7 << 0x20;
}


// ===== 000089c4 Sysctrl_GetHClkFreq

uint Sysctrl_GetHClkFreq(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  uVar2 = (*DAT_00008abc & 0xff) >> 5;
  if (uVar2 == 0) {
    if ((DAT_00008abc[3] & DAT_00008bb4) == (uint)*DAT_00008ba4) {
      uVar1 = DAT_00008bb0;
    }
    else if ((DAT_00008abc[3] & DAT_00008bb4) == (uint)DAT_00008ba4[1]) {
      uVar1 = DAT_00008bac;
    }
    else if ((DAT_00008abc[3] & DAT_00008bb4) == (uint)DAT_00008ba4[2]) {
      uVar1 = DAT_00008ba8;
    }
    else if ((DAT_00008bb4 & DAT_00008abc[3]) == (uint)DAT_00008ba4[3]) {
      uVar1 = DAT_00008ba8 >> 1;
    }
    else {
      uVar1 = DAT_00008ba8 >> 2;
    }
    goto LAB_00008aae;
  }
  if (uVar2 == 2) {
    if ((uint)DAT_00008ba4[0x10] == (DAT_00008abc[5] & 0x3ff)) {
      uVar1 = 0x9600;
      goto LAB_00008aae;
    }
  }
  else {
    if (uVar2 < 2) {
      uVar1 = DAT_00008ba8 << 1;
      goto LAB_00008aae;
    }
    if (uVar2 == 4) {
      if ((DAT_00008abc[0xf] & 3) == 3) {
        if ((uint)*DAT_00008ba4 == (DAT_00008abc[3] & DAT_00008bb4)) {
          uVar1 = DAT_00008bb0;
        }
        else if ((uint)DAT_00008ba4[1] == (DAT_00008abc[3] & DAT_00008bb4)) {
          uVar1 = DAT_00008bac;
        }
        else if ((uint)DAT_00008ba4[2] == (DAT_00008abc[3] & DAT_00008bb4)) {
          uVar1 = DAT_00008ba8;
        }
        else if ((uint)DAT_00008ba4[3] == (DAT_00008bb4 & DAT_00008abc[3])) {
          uVar1 = DAT_00008c9c;
        }
        else {
          uVar1 = DAT_00008cd4;
        }
      }
      else {
        uVar1 = DAT_00008ba8 << 1;
      }
      uVar1 = ((DAT_00008abc[0xf] & 0x1ff) >> 5) * uVar1;
      goto LAB_00008aae;
    }
    if (3 < uVar2) goto LAB_00008aae;
  }
  uVar1 = (uint)DAT_00008abc >> 0xf;
LAB_00008aae:
  return uVar1 >> ((*DAT_00008abc & 0x7ff) >> 8);
}


// ===== 00008ac8 HostUart_Init_frag_00008ac8

/* compiler fragment; callers: HostUart_Init */

undefined8 HostUart_Init_frag_00008ac8(void)

{
  uint uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Sysctrl_GetHClkFreq();
  return CONCAT44(unaff_r7,uVar1 >> ((*DAT_00008cd8 & 0x1fff) >> 0xb));
}


// ===== 00008ae0 Sysctrl_ClkInit

undefined8 Sysctrl_ClkInit(byte *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  bVar1 = *param_1;
  if (bVar1 != 0) {
    if (bVar1 == 2) {
      Sysctrl_ClkInit_frag_00008966(3);
    }
    else if (bVar1 < 2) {
      Sysctrl_ClkInit_frag_0000892a(3);
      Sysctrl_ClkInit_frag_00008962(3);
    }
    else if (bVar1 == 4) {
      Sysctrl_ClkInit_frag_0000898a(7);
    }
    else if (bVar1 < 4) {
      Sysctrl_SetDivider(3,3);
      Sysctrl_ClkInit_frag_00008976(3);
    }
    else {
      uVar2 = 4;
    }
  }
  Sysctrl_ClkSourceEnable((int)(char)*param_1,1);
  Sysctrl_SysClkSwitch((int)(char)*param_1);
  Sysctrl_ClkInit_frag_00008c82((int)(char)param_1[1]);
  Sysctrl_ClkInit_frag_00008ca0((int)(char)param_1[2]);
  return CONCAT44(param_4,uVar2);
}


// ===== 00008b52 Sysctrl_GetTrim

undefined4 Sysctrl_GetTrim(uint param_1)

{
  uint uVar1;
  
  if (param_1 == 0) {
    uVar1 = (uint)DAT_00008ce4[4];
  }
  else if (param_1 == 2) {
    uVar1 = (uint)DAT_00008ce4[2];
  }
  else if (param_1 < 2) {
    uVar1 = (uint)DAT_00008ce4[3];
  }
  else if (param_1 == 4) {
    uVar1 = (uint)*DAT_00008ce4;
  }
  else {
    if (3 < param_1) {
      return 4;
    }
    uVar1 = (uint)DAT_00008ce4[1];
  }
  *DAT_00008ce0 = DAT_00008bb4 & uVar1 | DAT_00008cdc & *DAT_00008ce0;
  return 0;
}


// ===== 00008bb8 Sysctrl_SetPLL

undefined4 Sysctrl_SetPLL(char *param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_00008ce0;
  if (param_1[2] == '\x03') {
    if ((((((uint)*DAT_00008ce4 == (*DAT_00008ce0 & DAT_00008ce8)) && ('\x02' < param_1[3])) ||
         (((uint)DAT_00008ce4[1] == (*DAT_00008ce0 & DAT_00008ce8) && ('\x02' < param_1[3])))) ||
        (((uint)DAT_00008ce4[2] == (*DAT_00008ce0 & DAT_00008ce8) && ('\x03' < param_1[3])))) ||
       (((uint)DAT_00008ce4[3] == (DAT_00008ce8 & *DAT_00008ce0) && ('\x06' < param_1[3])))) {
      return 6;
    }
  }
  else if (DAT_00008cf8 <= (uint)(DAT_00008cf4 * param_1[3])) {
    return 6;
  }
  DAT_00008ce0[0xc] = ((int)*param_1 & 3U) << 0xd | DAT_00008cec & DAT_00008ce0[0xc];
  puVar1[0xc] = ((int)param_1[1] & 7U) << 2 | puVar1[0xc] & 0xffffffe3;
  puVar1[0xc] = ((int)param_1[3] & 0xfU) << 5 | DAT_00008cf0 & puVar1[0xc];
  puVar1[0xc] = (byte)param_1[2] & 3 | puVar1[0xc] & 0xfffffffc;
  return 0;
}


// ===== 00008c82 Sysctrl_ClkInit_frag_00008c82

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008c82(uint param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_00008cd8;
  DAT_00008cd8[2] = DAT_00008cfc;
  puVar1[2] = DAT_00008d00;
  *puVar1 = (param_1 & 7) << 8 | DAT_00008d04 & *puVar1;
  return 0;
}


// ===== 00008ca0 Sysctrl_ClkInit_frag_00008ca0

/* compiler fragment; callers: Sysctrl_ClkInit */

undefined4 Sysctrl_ClkInit_frag_00008ca0(uint param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_00008cd8;
  DAT_00008cd8[2] = DAT_00008cfc;
  puVar1[2] = DAT_00008d00;
  *puVar1 = (param_1 & 3) << 0xb | DAT_00008d08 & *puVar1;
  return 0;
}


// ===== 00008cb8 Sysctrl_SetPeripheralGate

undefined4 Sysctrl_SetPeripheralGate(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 1 << (param_1 & 0xff);
  if (param_2 == 0) {
    *DAT_00008d0c = *DAT_00008d0c & ~uVar1;
  }
  else {
    *DAT_00008d0c = uVar1 | *DAT_00008d0c;
  }
  return 0;
}


// ===== 00008d10 Gpio_Init

undefined4 Gpio_Init(int param_1,uint param_2,char *param_3)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  uint *puVar5;
  
  *(undefined4 *)(param_1 + param_2 * 4 + DAT_00008e08) = 0;
  uVar2 = 1 << (param_2 & 0xff);
  uVar1 = ~uVar2;
  uVar4 = *(uint *)(param_1 + DAT_00008e0c);
  if (*param_3 == '\x01') {
    uVar4 = uVar4 | uVar2;
  }
  else {
    uVar4 = uVar4 & uVar1;
  }
  *(uint *)(param_1 + DAT_00008e0c) = uVar4;
  uVar4 = *(uint *)(param_1 + DAT_00008e10);
  if (param_3[1] == '\0') {
    uVar4 = uVar4 & uVar1;
  }
  else {
    uVar4 = uVar4 | uVar2;
  }
  *(uint *)(param_1 + DAT_00008e10) = uVar4;
  puVar3 = (uint *)(param_1 + DAT_00008e14);
  puVar5 = (uint *)(param_1 + DAT_00008e18);
  if (param_3[2] == '\x01') {
    uVar4 = *puVar5 | uVar2;
  }
  else {
    if (param_3[2] == '\x02') {
      *puVar5 = *puVar5 & uVar1;
      uVar4 = *puVar3 | uVar2;
      goto LAB_00008d7e;
    }
    uVar4 = *puVar5 & uVar1;
  }
  *puVar5 = uVar4;
  uVar4 = *puVar3 & uVar1;
LAB_00008d7e:
  *puVar3 = uVar4;
  puVar3 = (uint *)(param_1 + DAT_00008e1c);
  if (param_3[3] == '\0') {
    *puVar3 = uVar1 & *puVar3;
  }
  else {
    *puVar3 = uVar2 | *puVar3;
  }
  *DAT_00008e20 = ((int)param_3[4] & 1U) << 0xf | DAT_00008e24 & *DAT_00008e20;
  return 0;
}


// ===== 00008db6 HostLink_HandleFrame_frag_00008db6

/* compiler fragment; callers: HostLink_HandleFrame */

uint HostLink_HandleFrame_frag_00008db6(int param_1,uint param_2)

{
  return *(uint *)(param_1 + DAT_00008e28) >> (param_2 & 0xff) & 1;
}


// ===== 00008dba Gpio_WriteOutputIO

undefined4 Gpio_WriteOutputIO(int param_1,uint param_2,int param_3)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = (uint *)(param_1 + DAT_00008e2c);
  uVar2 = 1 << (param_2 & 0xff);
  if (param_3 == 0) {
    *puVar1 = *puVar1 & ~uVar2;
  }
  else {
    *puVar1 = uVar2 | *puVar1;
  }
  return 0;
}


// ===== 00008dd6 Out_frag_00008dd6

/* compiler fragment; callers: Out_PA6_Set,Out_PD1_Set */

uint Out_frag_00008dd6(int param_1,uint param_2)

{
  return *(uint *)(param_1 + DAT_00008e2c) >> (param_2 & 0xff) & 1;
}


// ===== 00008df4 Gpio_SetAnalogMode

/* compiler fragment; callers: Adc_Init */

undefined4 Gpio_SetAnalogMode(int param_1,uint param_2)

{
  *(uint *)(param_1 + DAT_00008e30) = 1 << (param_2 & 0xff) | *(uint *)(param_1 + DAT_00008e30);
  return 0;
}


// ===== 00008df8 Gpio_SetAfMode

/* compiler fragment; callers: HostUart_Init,PowerHw_PwmInit */

undefined4 Gpio_SetAfMode(int param_1,int param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + param_2 * 4 + DAT_00008e08) = param_3;
  return 0;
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


// ===== 00008e62 Board_Init_frag_00008e62

/* compiler fragment; callers: Board_Init */

undefined4 Board_Init_frag_00008e62(void)

{
  undefined4 unaff_r7;
  
  disableIRQinterrupts();
  Flash_Init(DAT_00009000,0xc,1);
  enableIRQinterrupts();
  return unaff_r7;
}


// ===== 00008e74 SysTick_Handler

undefined4 SysTick_Handler(void)

{
  char *pcVar1;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  undefined4 in_r3;
  
  pcVar1 = DAT_00009004;
  *(int *)(DAT_00009004 + 4) = *(int *)(DAT_00009004 + 4) + 1;
  pcVar1[3] = '\x01';
  __aeabi_uidivmod(*(undefined4 *)(pcVar1 + 4),10);
  if (extraout_r1 == 0) {
    pcVar1[2] = '\x01';
  }
  __aeabi_uidivmod(*(undefined4 *)(pcVar1 + 4),100);
  if (extraout_r1_00 == 0) {
    pcVar1[1] = '\x01';
  }
  __aeabi_uidivmod(*(undefined4 *)(pcVar1 + 4),1000);
  if (extraout_r1_01 == 0) {
    *pcVar1 = '\x01';
  }
  Leds_Tick(1);
  if (*pcVar1 != '\0') {
    *pcVar1 = '\0';
    Wdt_Feed();
  }
  return in_r3;
}


// ===== 00008ec4 SystemClock_Init

/* PLL setup */

undefined8 SystemClock_Init(void)

{
  undefined1 local_18;
  undefined1 local_17;
  undefined1 local_16;
  undefined1 local_15;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 uStack_11;
  
  __aeabi_memclr(&local_14,3);
  __aeabi_memclr(&local_18,4);
  Sysctrl_SetPeripheralGate(0x1f,1);
  Flash_SetWaitCycle(1);
  Sysctrl_GetTrim(0);
  local_18 = 0;
  local_17 = 4;
  local_16 = 3;
  local_15 = 0xc;
  Sysctrl_SetPLL();
  local_14 = 4;
  local_13 = 0;
  local_12 = 0;
  Sysctrl_ClkInit();
  Sysctrl_frag_0000a268();
  return CONCAT17(uStack_11,
                  CONCAT16(local_12,CONCAT15(local_13,CONCAT14(local_14,CONCAT13(local_15,CONCAT12(
                                                  local_16,CONCAT11(local_17,local_18)))))));
}


// ===== 00008f14 Wdt_Setup

undefined8 Wdt_Setup(void)

{
  undefined1 local_10;
  undefined1 local_f;
  undefined6 uStack_e;
  
  __aeabi_memclr(&local_10,8);
  Sysctrl_SetPeripheralGate(0xf,1);
  local_10 = 0xb;
  local_f = 0;
  Wdt_Init();
  Wdt_Feed();
  Wdt_Setup_frag_0000a2fa();
  return CONCAT62(uStack_e,CONCAT11(local_f,local_10));
}


// ===== 00008f40 Board_Init

undefined4 Board_Init(void)

{
  undefined4 unaff_r7;
  
  SystemClock_Init();
  Wdt_Setup();
  PowerHw_PwmInit();
  Calib_Load();
  Settings_Load();
  Board_GpioInit();
  Board_Init_frag_00006a0a();
  HostUart_Init();
  Board_Init_frag_00008e62();
  return unaff_r7;
}


// ===== 00008f68 main

/* callgraph 0.77 from 0x08009d14 */

void main(void)

{
  bool bVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(DAT_00009008);
  }
  Board_Init(DAT_00009008);
  App_InitChannels();
  PowerHw_Init();
  iVar3 = __aeabi_uidivmod(*DAT_0000900c,1000);
  puVar2 = DAT_00009010;
  if (iVar3 - 1U < 0x1000000) {
    DAT_00009010[1] = iVar3 - 1U;
    *DAT_00009014 = *DAT_00009014 & 0xffffff | 0xc0000000;
    puVar2[2] = 0;
    *puVar2 = 7;
  }
  do {
    if (*DAT_00009018 != '\0') {
      *DAT_00009018 = '\0';
      Adc_Process();
    }
    iVar3 = DAT_00009004;
    if (*(char *)(DAT_00009004 + 3) != '\0') {
      *(undefined1 *)(DAT_00009004 + 3) = 0;
      HostLink_PollRx();
    }
    if (*(char *)(iVar3 + 2) != '\0') {
      *(undefined1 *)(iVar3 + 2) = 0;
      iVar4 = SelfTest_IsActive();
      if (iVar4 == 0) {
        PowerHw_Task10ms(10);
      }
      SelfTest_Process(10);
    }
    if (*(char *)(iVar3 + 1) != '\0') {
      *(undefined1 *)(iVar3 + 1) = 0;
      iVar3 = SelfTest_IsActive();
      if (iVar3 == 0) {
        ChannelGroup_Process100ms(DAT_0000901c,100);
      }
    }
  } while( true );
}


// ===== 00009020 Adc_IrqHandler

void Adc_IrqHandler(void)

{
  undefined4 *puVar1;
  uint *puVar2;
  
  puVar2 = DAT_00009198;
  puVar1 = DAT_00009194;
  if ((*DAT_00009198 >> 3 & 1) != 0) {
    if ((code *)DAT_00009194[2] != (code *)0x0) {
      (*(code *)DAT_00009194[2])();
    }
    puVar2[1] = puVar2[1] & 0xfffffff7;
  }
  if ((*puVar2 >> 2 & 1) != 0) {
    if ((code *)puVar1[3] != (code *)0x0) {
      (*(code *)puVar1[3])();
    }
    puVar2[1] = puVar2[1] & 0xfffffffb;
  }
  if ((*puVar2 >> 1 & 1) != 0) {
    if ((code *)puVar1[4] != (code *)0x0) {
      (*(code *)puVar1[4])();
    }
    puVar2[1] = puVar2[1] & 0xfffffffd;
  }
  if ((*puVar2 & 1) != 0) {
    if ((code *)puVar1[5] != (code *)0x0) {
      (*(code *)puVar1[5])();
    }
    puVar2[1] = puVar2[1] & 0xfffffffe;
  }
  if ((*puVar2 >> 4 & 1) != 0) {
    if ((code *)puVar1[1] != (code *)0x0) {
      (*(code *)puVar1[1])();
    }
    puVar2[1] = puVar2[1] & 0xffffffef;
  }
  if ((*puVar2 >> 5 & 1) != 0) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
    puVar2[1] = puVar2[1] & 0xffffffdf;
  }
  return;
}


// ===== 000090b6 Adc_RegisterCallbacks

void Adc_RegisterCallbacks(char *param_1,int *param_2)

{
  int *piVar1;
  
  piVar1 = DAT_00009194;
  if ((param_1[5] == '\x01') && (param_2[5] != 0)) {
    DAT_00009194[5] = param_2[5];
  }
  if ((*param_1 == '\x01') && (*param_2 != 0)) {
    *piVar1 = *param_2;
  }
  if ((param_1[1] == '\x01') && (param_2[1] != 0)) {
    piVar1[1] = param_2[1];
  }
  if ((param_1[2] == '\x01') && (param_2[2] != 0)) {
    piVar1[2] = param_2[2];
  }
  if ((param_1[3] == '\x01') && (param_2[3] != 0)) {
    piVar1[3] = param_2[3];
  }
  if ((param_1[4] == '\x01') && (param_2[4] != 0)) {
    piVar1[4] = param_2[4];
  }
  return;
}


// ===== 00009110 Adc_Init_frag_00009110

/* compiler fragment; callers: Adc_Init */

void Adc_Init_frag_00009110(void)

{
  *DAT_0000920c = (uint)DAT_0000920c >> 0xf | *DAT_0000920c;
  return;
}


// ===== 00009118 Adc_ConfigBasic

undefined4 Adc_ConfigBasic(int param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_0000920c;
  if (param_1 == 0) {
    return 4;
  }
  *DAT_0000920c = ((int)*(char *)(param_1 + 1) & 3U) << 2 | *DAT_0000920c & 0xfffffff3;
  *puVar1 = ((int)*(char *)(param_1 + 2) & 3U) << 0xc | DAT_0000921c & *puVar1;
  *puVar1 = ((int)*(char *)(param_1 + 3) & 3U) << 9 | DAT_00009220 & *puVar1;
  *puVar1 = (uint)*(byte *)(param_1 + 4) << 0xb & (uint)puVar1 >> 0x13 | DAT_00009224 & *puVar1;
  puVar1[1] = DAT_000091ac & puVar1[1];
  puVar1[1] = DAT_00009210 & puVar1[1];
  puVar1[1] = DAT_00009218 & puVar1[1];
  return 0;
}


// ===== 0000919c Adc_frag_0000919c

/* compiler fragment; callers: Adc_Init,Adc_Process,DMA_Channel0_IRQHandler */

void Adc_frag_0000919c(void)

{
  *DAT_00009338 = *DAT_00009338 | 1;
  return;
}


// ===== 000091a8 Adc_Init_frag_000091a8

/* compiler fragment; callers: Adc_Init */

void Adc_Init_frag_000091a8(void)

{
  *DAT_0000920c = *DAT_0000920c | 1;
  return;
}


// ===== 000091b0 Adc_ConfigTrigger

undefined4 Adc_ConfigTrigger(char *param_1,int param_2,int param_3)

{
  uint *puVar1;
  
  puVar1 = DAT_0000933c;
  if (param_1 == (char *)0x0) {
    return 4;
  }
  *DAT_0000933c = (int)*param_1 << 10 & (uint)DAT_0000933c >> 0x14 | DAT_00009350 & *DAT_0000933c;
  *puVar1 = DAT_00009214 & *puVar1;
  *puVar1 = param_3 << 0xb & (uint)puVar1 >> 0x13 | DAT_00009224 & *puVar1;
  if (param_3 != 0) {
    *puVar1 = (uint)puVar1 >> 0xf | *puVar1;
  }
  puVar1[0x10] = (param_2 + -1) * 0x100000 & 0xf00000U | DAT_00009360 & puVar1[0x10];
  return 0;
}


// ===== 00009228 Adc_SqrModeCfg

undefined4 Adc_SqrModeCfg(undefined4 param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar1 = (param_2 & 0x1f) << 0x14;
  uVar2 = (param_2 & 0x1f) << 0x19;
  uVar3 = (param_2 & 0x1f) << 5;
  uVar4 = (param_2 & 0x1f) << 10;
  uVar5 = (param_2 & 0x1f) << 0xf;
  param_2 = param_2 & 0x1f;
  switch(param_1) {
  case 0:
    *DAT_00009364 = param_2 | *DAT_00009364 & 0xffffffe0;
    break;
  case 1:
    uVar1 = uVar3 | DAT_00009368 & *DAT_00009364;
    goto LAB_000092c4;
  case 2:
    uVar1 = uVar4 | DAT_0000936c & *DAT_00009364;
    goto LAB_000092c4;
  case 3:
    uVar1 = uVar5 | DAT_00009370 & *DAT_00009364;
    goto LAB_000092c4;
  case 4:
    uVar5 = DAT_00009374 & *DAT_00009364;
    goto LAB_000092c2;
  case 5:
    uVar5 = DAT_00009378 & *DAT_00009364;
    uVar1 = uVar2;
LAB_000092c2:
    uVar1 = uVar1 | uVar5;
LAB_000092c4:
    *DAT_00009364 = uVar1;
    break;
  case 6:
    DAT_00009364[1] = param_2 | DAT_00009364[1] & 0xffffffe0;
    break;
  case 7:
    uVar1 = uVar3 | DAT_00009368 & DAT_00009364[1];
    goto LAB_00009304;
  case 8:
    uVar1 = uVar4 | DAT_0000936c & DAT_00009364[1];
    goto LAB_00009304;
  case 9:
    uVar1 = uVar5 | DAT_00009370 & DAT_00009364[1];
    goto LAB_00009304;
  case 10:
    uVar5 = DAT_00009374 & DAT_00009364[1];
    goto LAB_00009302;
  case 0xb:
    uVar5 = DAT_00009378 & DAT_00009364[1];
    uVar1 = uVar2;
LAB_00009302:
    uVar1 = uVar1 | uVar5;
LAB_00009304:
    DAT_00009364[1] = uVar1;
    break;
  case 0xc:
    DAT_00009364[2] = param_2 | DAT_00009364[2] & 0xffffffe0;
    break;
  case 0xd:
    uVar5 = uVar3 | DAT_00009368 & DAT_00009364[2];
    goto LAB_0000932e;
  case 0xe:
    uVar5 = uVar4 | DAT_0000936c & DAT_00009364[2];
    goto LAB_0000932e;
  case 0xf:
    uVar5 = uVar5 | DAT_00009370 & DAT_00009364[2];
LAB_0000932e:
    DAT_00009364[2] = uVar5;
  }
  return 0;
}


// ===== 00009340 Adc_GetSqrResult

undefined4 Adc_GetSqrResult(undefined2 *param_1,int param_2)

{
  if ((param_1 == (undefined2 *)0x0) || (0xf < param_2)) {
    return 4;
  }
  *param_1 = (short)*(undefined4 *)(DAT_0000937c + param_2 * 4);
  return 0;
}


// ===== 00009380 Adc_Init_frag_00009380

/* compiler fragment; callers: Adc_Init */

undefined4 Adc_Init_frag_00009380(void)

{
  *DAT_00009390 = *DAT_00009390 | 1;
  return 0;
}


// ===== 00009394 EnableNvic

void EnableNvic(uint param_1,uint param_2,int param_3)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = (param_1 & 3) << 3;
  iVar4 = 1 << (param_1 & 0x1f);
  if ((int)param_1 < 0) {
    puVar1 = (uint *)(DAT_000093f8 + ((param_1 & 0xf) - 8 & 0xfffffffc));
  }
  else {
    *DAT_000093f0 = iVar4;
    puVar1 = (uint *)(DAT_000093f4 + (param_1 & 0xfffffffc));
  }
  *puVar1 = ((param_2 & 3) << 6) << iVar3 | ~(0xff << iVar3) & *puVar1;
  if (param_3 == 1) {
    if ((int)param_1 < 0) {
      return;
    }
    piVar2 = DAT_000093fc;
  }
  else {
    if ((int)param_1 < 0) {
      return;
    }
    piVar2 = DAT_00009400;
  }
  *piVar2 = iVar4;
  return;
}


// ===== 00009404 PORTA_IRQHandler

/* vector 16 */

undefined4 PORTA_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}


// ===== 0000940e PORTB_IRQHandler

/* vector 17 */

undefined4 PORTB_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}


// ===== 00009418 PORTC_IRQHandler

/* vector 18 */

undefined4 PORTC_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}


// ===== 00009422 PORTD_IRQHandler

/* vector 19 */

undefined4 PORTD_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}


// ===== 0000942c DMAC_IRQHandler

/* vector 20 */

undefined4 DMAC_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Dma_IrqHandler(0);
  return unaff_r7;
}


// ===== 00009436 UART0_IRQHandler

/* vector 22 */

undefined4 UART0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Uart_IrqHandler(0);
  return unaff_r7;
}


// ===== 00009440 UART1_IRQHandler

/* vector 23 */

undefined4 UART1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Uart_IrqHandler(1);
  return unaff_r7;
}


// ===== 0000944a SPI0_IRQHandler

/* vector 26 */

undefined4 SPI0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}


// ===== 00009454 SPI1_IRQHandler

/* vector 27 */

undefined4 SPI1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}


// ===== 0000945e I2C0_IRQHandler

/* vector 28 */

undefined4 I2C0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  I2c_IrqHandler(0);
  return unaff_r7;
}


// ===== 00009468 I2C1_IRQHandler

/* vector 29 */

undefined4 I2C1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  I2c_IrqHandler(1);
  return unaff_r7;
}


// ===== 00009472 TIM0_IRQHandler

/* vector 30 */

undefined4 TIM0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Bt_IrqDispatch(0);
  return unaff_r7;
}


// ===== 0000947c TIM1_IRQHandler

/* vector 31 */

undefined4 TIM1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Bt_IrqDispatch(1);
  return unaff_r7;
}


// ===== 00009486 TIM2_IRQHandler

/* vector 32 */

undefined4 TIM2_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Bt_IrqDispatch(2);
  return unaff_r7;
}


// ===== 00009490 TIM3_IRQHandler

/* vector 21 */

undefined4 TIM3_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Bt_IrqDispatch(3);
  return unaff_r7;
}


// ===== 0000949a TIM4_IRQHandler

/* vector 34 */

undefined4 TIM4_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Adt_IrqChannel(4);
  return unaff_r7;
}


// ===== 000094a4 TIM5_IRQHandler

/* vector 35 */

undefined4 TIM5_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Adt_IrqChannel(5);
  return unaff_r7;
}


// ===== 000094ae TIM6_IRQHandler

/* vector 36 */

undefined4 TIM6_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Adt_IrqChannel(6);
  return unaff_r7;
}


// ===== 000094b8 PCA_IRQHandler

/* vector 37 */

undefined4 PCA_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}


// ===== 000094c2 WDT_IRQHandler

/* vector 38 */

undefined4 WDT_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}


// ===== 000094cc ADC_IRQHandler

/* vector 40 */

undefined4 ADC_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Adc_IrqHandler(0);
  return unaff_r7;
}


// ===== 000094d6 VC0_IRQHandler

/* vector 42 */

undefined4 VC0_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Vc_IrqHandler(0);
  return unaff_r7;
}


// ===== 000094e0 VC1_IRQHandler

/* vector 43 */

undefined4 VC1_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Vc_IrqHandler(1);
  return unaff_r7;
}


// ===== 000094ea LVD_IRQHandler

/* vector 44 */

undefined4 LVD_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Lvd_IrqHandler(0);
  return unaff_r7;
}


// ===== 000094f4 FLASH_RAM_IRQHandler

/* vector 46 */

undefined4 FLASH_RAM_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  Flash_IrqHandler(0);
  return unaff_r7;
}


// ===== 000094fe CLKTRIM_IRQHandler

/* vector 47 */

undefined4 CLKTRIM_IRQHandler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}


// ===== 00009508 __aeabi_lmul

undefined8 __aeabi_lmul(uint param_1,int param_2,uint param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar4 = (param_1 & 0xffff) * (param_3 >> 0x10);
  uVar2 = (param_3 & 0xffff) * (param_1 >> 0x10);
  uVar3 = uVar2 + uVar4;
  uVar5 = uVar3 * 0x10000;
  uVar1 = (param_3 & 0xffff) * (param_1 & 0xffff);
  return CONCAT44((uVar3 >> 0x10) + (uint)CARRY4(uVar2,uVar4) * 0x10000 +
                  param_1 * param_4 + param_3 * param_2 + (param_3 >> 0x10) * (param_1 >> 0x10) +
                  (uint)CARRY4(uVar1,uVar5),uVar1 + uVar5);
}


// ===== 0000953a __aeabi_ldivmod

undefined8 __aeabi_ldivmod(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  code *UNRECOVERED_JUMPTABLE;
  bool bVar8;
  undefined8 uVar9;
  
  iVar5 = (int)param_4 >> 0x1f;
  if (-iVar5 != 0) {
    param_4 = -param_4;
    bVar8 = param_3 != 0;
    param_3 = -param_3;
    if (bVar8) {
      param_4 = param_4 - 1;
    }
  }
  uVar3 = -iVar5 ^ (int)param_2 >> 0x20;
  if (uVar3 != 0) {
    if (((int)param_2 >> 0x1f & 1U) != 0) {
      bVar8 = param_1 != 0;
      param_1 = -param_1;
      param_2 = -(uint)bVar8 - param_2;
    }
    uVar9 = __aeabi_uldivmod(param_1,param_2);
    if ((int)(uVar3 << 0x1f) < 0) {
      uVar9 = CONCAT44(-(uint)((int)uVar9 != 0) - (int)((ulonglong)uVar9 >> 0x20),-(int)uVar9);
    }
                    /* WARNING: Could not recover jumptable at 0x00009574. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar9 = (*UNRECOVERED_JUMPTABLE)((int)uVar9,(int)((ulonglong)uVar9 >> 0x20));
    return uVar9;
  }
  if ((param_3 == 0) && (param_4 == 0)) {
    uVar9 = nop_0000b164();
    return uVar9;
  }
  if ((param_2 <= param_4) && ((param_2 != param_4 || (param_1 < param_3)))) {
    return 0;
  }
  iVar5 = 0;
  if (param_4 == 0) {
    uVar3 = 0;
    uVar2 = 1;
    do {
      bVar8 = CARRY4(param_2,param_2);
      param_2 = param_2 * 2;
      uVar7 = uVar3 * 2 + (uint)bVar8;
      uVar3 = uVar7;
      if (param_3 <= uVar7) {
        uVar3 = uVar7 - param_3;
      }
      uVar4 = uVar2 * 2;
      bVar8 = CARRY4(uVar2,uVar2);
      uVar2 = uVar2 * 2 + (uint)(param_3 <= uVar7);
    } while (!bVar8 && !CARRY4(uVar4,(uint)(param_3 <= uVar7)));
  }
  else {
    uVar2 = 0;
    uVar3 = param_2;
  }
  uVar7 = 1;
  do {
    while( true ) {
      bVar8 = CARRY4(param_1,param_1);
      param_1 = param_1 * 2;
      uVar4 = uVar3 * 2 + (uint)bVar8;
      uVar6 = iVar5 * 2 + (uint)(CARRY4(uVar3,uVar3) || CARRY4(uVar3 * 2,(uint)bVar8));
      uVar3 = uVar4 - param_3;
      iVar5 = (uVar6 - param_4) - (uint)(param_3 > uVar4);
      if (param_4 < uVar6 || uVar6 - param_4 < (uint)(param_3 <= uVar4)) break;
      bVar8 = CARRY4(uVar3,param_3);
      uVar3 = uVar3 + param_3;
      iVar5 = iVar5 + param_4 + (uint)bVar8;
      bVar8 = CARRY4(uVar7,uVar7);
      uVar7 = uVar7 * 2;
      if (bVar8) goto LAB_000095be;
    }
    iVar1 = uVar7 * 2;
    bVar8 = CARRY4(uVar7,uVar7);
    uVar7 = uVar7 * 2 + 1;
  } while (!bVar8 && iVar1 != -1);
LAB_000095be:
  return CONCAT44(uVar2,uVar7);
}


// ===== 00009578 __aeabi_uldivmod

undefined8 __aeabi_uldivmod(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  undefined8 uVar9;
  
  if ((param_3 == 0) && (param_4 == 0)) {
    uVar9 = nop_0000b164();
    return uVar9;
  }
  if ((param_2 <= param_4) && ((param_2 != param_4 || (param_1 < param_3)))) {
    return 0;
  }
  iVar5 = 0;
  if (param_4 == 0) {
    uVar4 = 0;
    uVar2 = 1;
    do {
      bVar8 = CARRY4(param_2,param_2);
      param_2 = param_2 * 2;
      uVar7 = uVar4 * 2 + (uint)bVar8;
      uVar4 = uVar7;
      if (param_3 <= uVar7) {
        uVar4 = uVar7 - param_3;
      }
      uVar3 = uVar2 * 2;
      bVar8 = CARRY4(uVar2,uVar2);
      uVar2 = uVar2 * 2 + (uint)(param_3 <= uVar7);
    } while (!bVar8 && !CARRY4(uVar3,(uint)(param_3 <= uVar7)));
  }
  else {
    uVar2 = 0;
    uVar4 = param_2;
  }
  uVar7 = 1;
  do {
    while( true ) {
      bVar8 = CARRY4(param_1,param_1);
      param_1 = param_1 * 2;
      uVar3 = uVar4 * 2 + (uint)bVar8;
      uVar6 = iVar5 * 2 + (uint)(CARRY4(uVar4,uVar4) || CARRY4(uVar4 * 2,(uint)bVar8));
      uVar4 = uVar3 - param_3;
      iVar5 = (uVar6 - param_4) - (uint)(param_3 > uVar3);
      if (param_4 < uVar6 || uVar6 - param_4 < (uint)(param_3 <= uVar3)) break;
      bVar8 = CARRY4(uVar4,param_3);
      uVar4 = uVar4 + param_3;
      iVar5 = iVar5 + param_4 + (uint)bVar8;
      bVar8 = CARRY4(uVar7,uVar7);
      uVar7 = uVar7 * 2;
      if (bVar8) goto LAB_000095be;
    }
    iVar1 = uVar7 * 2;
    bVar8 = CARRY4(uVar7,uVar7);
    uVar7 = uVar7 * 2 + 1;
  } while (!bVar8 && iVar1 != -1);
LAB_000095be:
  return CONCAT44(uVar2,uVar7);
}


// ===== 000095e2 LPUART_IRQHandler

/* vector 24 */

void LPUART_IRQHandler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 000095e4 Ntc_AdcToCelsius

int Ntc_AdcToCelsius(uint param_1)

{
  byte *pbVar1;
  char cVar2;
  
  pbVar1 = &DAT_00009608;
  cVar2 = '\0';
  do {
    if (*pbVar1 <= param_1) {
      return (int)(char)(cVar2 + -0x14);
    }
    pbVar1 = pbVar1 + 1;
    cVar2 = cVar2 + '\x01';
  } while (cVar2 < 'y');
  return 0x78;
}


// ===== 00009684 SelfTest_IsActive

/* fuzzy 0.80 from 0x08007bf4 */

undefined4 SelfTest_IsActive(void)

{
  undefined4 uVar1;
  
  if ((*(char *)(DAT_00009810 + 1) != '\0') || (uVar1 = 0, *(char *)(DAT_00009810 + 2) != '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}


// ===== 00009698 SelfTest_Sample_frag_00009698

/* compiler fragment; callers: SelfTest_Sample */

uint SelfTest_Sample_frag_00009698(int param_1)

{
  return ~-(uint)((uint)(param_1 + DAT_00009814) < DAT_00009980) >> 0x1f;
}


// ===== 000096a2 SelfTest_TempInRange

/* exact 1.00 from 0x08007c36 */

uint SelfTest_TempInRange(int param_1)

{
  return ~-(uint)(param_1 + 10U < 0x59) >> 0x1f;
}


// ===== 000096ae Safety_AllOff

/* fuzzy 0.79 from 0x08007c8a */

void Safety_AllOff(void)

{
  uint uVar1;
  
  Out_PA6_Set(0);
  Out_PD1_Set(0);
  uVar1 = 0;
  do {
    PowerHw_StopChannel(uVar1 & 0xff);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  return;
}


// ===== 000096cc SelfTest_Command

/* fuzzy 0.87 from 0x08007cac */

uint SelfTest_Command(int param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  puVar1 = DAT_00009810;
  if (param_1 == 1) {
    DAT_00009810[2] = 0xb;
    puVar1[6] = 1;
  }
  else if (param_1 == 0x10) {
    DAT_00009810[2] = 0x1e;
  }
  else if (param_1 - 0x20U < 8) {
    DAT_00009810[5] = (char)param_1 + -0x20;
    puVar1[2] = 0x19;
    *puVar1 = 1;
  }
  else if (param_1 - 0x30U < 8) {
    DAT_00009810[5] = (char)param_1 + -0x30;
    puVar1[2] = 0x19;
    *puVar1 = 2;
  }
  *param_2 = puVar1[2];
  param_2[1] = puVar1[3];
  puVar2 = DAT_000099c0;
  param_2[2] = *DAT_000099c0;
  param_2[3] = puVar2[1];
  param_2[4] = puVar2[2];
  param_2[5] = puVar2[3];
  param_2[6] = puVar2[4];
  uVar5 = 0;
  param_2[7] = 0;
  puVar3 = DAT_000099c4;
  param_2[8] = (char)*DAT_000099c4;
  param_2[9] = (char)((ushort)*puVar3 >> 8);
  uVar4 = 10;
  uVar6 = 0;
  do {
    param_2[uVar4 & 0xff] = (char)*(undefined2 *)(puVar1 + uVar6 * 2 + 0xc);
    uVar4 = (uVar4 & 0xff) + 1 & 0xff;
    param_2[uVar4] = (char)((ushort)*(undefined2 *)(puVar1 + uVar6 * 2 + 0xc) >> 8);
    uVar4 = uVar4 + 1;
    uVar6 = uVar6 + 1;
  } while (uVar6 < 8);
  do {
    param_2[uVar4 & 0xff] = (char)*(undefined4 *)(puVar1 + uVar5 * 4 + 0x50);
    uVar4 = (uVar4 & 0xff) + 1 & 0xff;
    param_2[uVar4] = (char)((uint)*(undefined4 *)(puVar1 + uVar5 * 4 + 0x50) >> 8);
    uVar4 = uVar4 + 1;
    uVar5 = uVar5 + 1;
  } while (uVar5 < 8);
  return uVar4 & 0xff;
}


// ===== 0000977a SelfTest_Goto

/* fuzzy 0.79 from 0x08007da8 */

void SelfTest_Goto(undefined1 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = DAT_000099a0;
  *(undefined1 *)(DAT_000099a0 + 4) = param_1;
  *(undefined1 *)(iVar1 + 2) = 6;
  *(undefined4 *)(iVar1 + 0x4c) = param_2;
  return;
}


// ===== 00009786 SelfTest_Begin

/* fuzzy 0.80 from 0x08007db6 */

void SelfTest_Begin(void)

{
  uint uVar1;
  
  Out_PA6_Set(1);
  uVar1 = 0;
  do {
    PowerHw_StopChannel(uVar1 & 0xff);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  SelfTest_Goto(9,100);
  return;
}


// ===== 000097a6 SelfTest_Request

/* exact 1.00 from 0x08007dda */

void SelfTest_Request(void)

{
  *(undefined1 *)(DAT_000099a0 + 2) = 0xb;
  return;
}


// ===== 000097ae SelfTest_Cancel

/* fuzzy 1.00 from 0x08007de4 */

void SelfTest_Cancel(void)

{
  *(undefined1 *)(DAT_000099a0 + 2) = 9;
  return;
}


// ===== 000097b6 SelfTest_IsBusy

/* exact 1.00 from 0x08007dee */

undefined4 SelfTest_IsBusy(void)

{
  if ((((*(char *)(DAT_000099a0 + 2) < '\v') || ('\x18' < *(char *)(DAT_000099a0 + 2))) &&
      (*(char *)(DAT_000099a0 + 2) != '\x01')) &&
     ((*(char *)(DAT_000099a0 + 2) != '\x06' ||
      ((0xd < (int)*(char *)(DAT_000099a0 + 4) - 0xbU && (*(char *)(DAT_000099a0 + 2) != '\x01')))))
     ) {
    return 0;
  }
  return 1;
}


// ===== 000097f2 SelfTest_Result

/* exact 1.00 from 0x08007e2c */

undefined4 SelfTest_Result(void)

{
  if (*(char *)(DAT_000099a0 + 2) == '\x01') {
    return 2;
  }
  if (*(char *)(DAT_000099a0 + 2) == '\x18') {
    return 3;
  }
  return 1;
}


// ===== 00009818 SelfTest_Process

/* called every 10 ms from main */

int SelfTest_Process(int param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  byte bVar7;
  uint uVar8;
  
  iVar1 = DAT_000099a0;
  uVar6 = 0;
  if ((*(char *)(DAT_000099a0 + 2) != '\0') && (*(char *)(DAT_000099a0 + 2) != '\0')) {
    Adc_ResetFilters();
    uVar8 = 0;
    do {
      uVar2 = Adc_ChannelCurrent(uVar8 & 0xff);
      *(undefined2 *)(iVar1 + uVar8 * 2 + 0xc) = uVar2;
      uVar3 = Adc_ChannelDischargeCurrent(uVar8 & 0xff);
      *(undefined4 *)(iVar1 + uVar8 * 4 + 0x50) = uVar3;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 8);
  }
  bVar7 = *(char *)(iVar1 + 9) + 1;
  uVar2 = *DAT_000099c4;
  iVar4 = (int)*(char *)(iVar1 + 2);
  if (iVar4 == 0) {
    iVar4 = SelfTest_Sample_frag_00009698(uVar2);
    *(byte *)(iVar1 + 9) = bVar7;
    if (iVar4 == 0) {
      return param_1;
    }
    if (bVar7 < 0xb) {
      return param_1;
    }
    *(undefined1 *)(iVar1 + 9) = 0;
    *(undefined1 *)(iVar1 + 3) = 2;
    Safety_AllOff();
    Led_ShowSystemState(2);
    uVar3 = 200;
    uVar5 = 10;
    goto LAB_000098fc;
  }
  if (iVar4 == 1) {
LAB_00009944:
    SelfTest_StateMachine();
    return param_1;
  }
  if (iVar4 - 2U < 3) {
LAB_0000994a:
    SelfTest_ChannelTest(*(undefined1 *)(iVar1 + 5));
    return param_1;
  }
  if (iVar4 == 5) {
LAB_00009952:
    SelfTest_CalibStep();
    return param_1;
  }
  if (iVar4 == 6) {
    iVar4 = *(int *)(iVar1 + 0x4c) - param_1;
    *(int *)(iVar1 + 0x4c) = iVar4;
    if (iVar4 < 1) {
      *(undefined1 *)(iVar1 + 2) = *(undefined1 *)(iVar1 + 4);
      return param_1;
    }
    return param_1;
  }
  if (iVar4 == 7) {
    Safety_AllOff();
    Led_ShowSystemState(0);
    uVar5 = 8;
    uVar3 = DAT_00009b48;
  }
  else {
    if (iVar4 == 8) {
      SelfTest_Begin();
      return param_1;
    }
    if (iVar4 != 9) {
      if (iVar4 == 10) {
        SelfTest_Goto(10,200);
        iVar4 = SelfTest_Sample_frag_00009698(uVar2);
        if (iVar4 != 0) {
          *(undefined1 *)(iVar1 + 2) = 10;
          *(undefined1 *)(iVar1 + 9) = 0;
          return param_1;
        }
        *(byte *)(iVar1 + 9) = bVar7;
        if (bVar7 < 0xb) {
          return param_1;
        }
        *(undefined1 *)(iVar1 + 9) = 0;
        SelfTest_Begin();
        Led_ShowSystemState(7);
        return param_1;
      }
      if (iVar4 - 0xbU < 0xe) goto LAB_00009944;
      if (iVar4 - 0x19U < 5) goto LAB_0000994a;
      if (2 < iVar4 - 0x1eU) {
        if (iVar4 - 0x1eU != 3) {
          return param_1;
        }
        Out_PA6_Set(*(undefined1 *)(iVar1 + 10));
        Out_PD1_Set(1);
        do {
          iVar4 = iVar1 + uVar6 * 2;
          PowerHw_SetChargePwm(uVar6 & 0xff,*(undefined2 *)(iVar4 + 0x1c));
          PowerHw_SetDischargePwm(uVar6 & 0xff,*(undefined2 *)(iVar4 + 0x2c));
          uVar6 = uVar6 + 1;
        } while (uVar6 < 8);
        return param_1;
      }
      goto LAB_00009952;
    }
    Out_PA6_Set(1);
    Out_PD1_Set(1);
    PowerStage_UpdateAll();
    if (*(char *)(DAT_00009b4c + 1) != '\0') {
      Led_ShowSystemState(3);
    }
    uVar5 = 0;
    uVar3 = 200;
  }
LAB_000098fc:
  SelfTest_Goto(uVar5,uVar3);
  return param_1;
}


// ===== 00009984 SelfTest_ChargePwmMid

/* fuzzy 0.72 from 0x08007fb2 */

undefined4 SelfTest_ChargePwmMid(int param_1)

{
  undefined4 unaff_r7;
  
  *(undefined2 *)(DAT_000099a0 + param_1 * 2 + 0x1c) = 0x708;
  PowerHw_SetChargePwm();
  return unaff_r7;
}


// ===== 0000998c SelfTest_DischargePwmOn

/* fuzzy 0.77 from 0x08007fd6 */

undefined4 SelfTest_DischargePwmOn(int param_1)

{
  undefined4 unaff_r7;
  
  *(undefined2 *)(DAT_000099a0 + param_1 * 2 + 0x1c) = 0x12c0;
  PowerHw_SetChargePwm();
  return unaff_r7;
}


// ===== 000099a4 SelfTest_frag_000099a4

/* compiler fragment; callers: SelfTest_ChannelTest,SelfTest_Process */

undefined4 SelfTest_frag_000099a4(int param_1)

{
  undefined4 unaff_r7;
  
  *(undefined2 *)(DAT_00009c9c + param_1 * 2 + 0x2c) = 0x12c0;
  PowerHw_SetDischargePwm();
  return unaff_r7;
}


// ===== 000099ac SelfTest_frag_000099ac

/* compiler fragment; callers: SelfTest_ChannelTest,SelfTest_Process */

undefined4 SelfTest_frag_000099ac(int param_1)

{
  undefined4 unaff_r7;
  
  *(undefined2 *)(DAT_00009c9c + param_1 * 2 + 0x2c) = 0;
  PowerHw_SetDischargePwm();
  return unaff_r7;
}


// ===== 000099c8 SelfTest_ChannelTest

undefined8 SelfTest_ChannelTest(int param_1)

{
  ushort uVar1;
  ushort *puVar2;
  char *pcVar3;
  undefined2 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  char cVar8;
  uint uVar9;
  undefined4 local_20;
  ushort local_1c;
  undefined2 uStack_1a;
  
  pcVar3 = DAT_00009c9c;
  uVar9 = 0;
  if (DAT_00009c9c[2] == '\x19') {
    Safety_AllOff();
    puVar2 = DAT_00009ca0;
    puVar2[0x12] = 0;
    puVar2[0x13] = 0;
    pcVar3[2] = '\x1a';
  }
  if (pcVar3[2] == '\x1a') {
    Out_PA6_Set(1);
    Out_PD1_Set(1);
    uVar9 = 0;
    do {
      SelfTest_DischargePwmOn(uVar9 & 0xff);
      SelfTest_frag_000099ac(uVar9 & 0xff);
      uVar9 = uVar9 + 1;
    } while (uVar9 < 8);
    iVar5 = *(int *)(DAT_00009ca0 + 0x12);
    *(uint *)(DAT_00009ca0 + 0x12) = iVar5 + 1U;
    if (0x32 < iVar5 + 1U) {
      SelfTest_ChargePwmMid(param_1);
      SelfTest_Goto(0x1b,800);
      pcVar3[3] = '\0';
    }
    return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
  }
  iVar5 = param_1 * 2;
  cVar8 = (char)param_1;
  if (pcVar3[2] == '\x1b') {
    uVar1 = (ushort)*(uint *)(pcVar3 + param_1 * 4 + 0x50);
    uVar9 = *(uint *)(pcVar3 + param_1 * 4 + 0x50) & 0xffff;
    DAT_00009ca0[param_1 + 2] = uVar1;
    if (*pcVar3 != '\x02') {
      if (*pcVar3 == '\x01') {
        if (0xc6 < uVar9 + DAT_00009ca8) {
          Safety_AllOff();
          pcVar3[2] = '\x1d';
          cVar8 = cVar8 + '(';
          goto LAB_00009b28;
        }
        iVar6 = __aeabi_idivmod(*(undefined2 *)(pcVar3 + iVar5 + 0xc),6);
        uVar4 = __aeabi_idivmod(iVar6 << 0xe,uVar9);
        DAT_00009cac[param_1 + 10] = uVar4;
        *DAT_00009ca0 = uVar1;
        Out_PA6_Set(0);
        SelfTest_Goto(0x1c,500);
        if (param_1 == 7) {
          DAT_00009cac[0x17] = (short)DAT_00009cb0;
          uVar4 = Calib_Checksum();
          *DAT_00009cac = uVar4;
          SelfTest_frag_0000655e();
          iVar6 = SelfTest_frag_0000656a();
          if (iVar6 == 0) {
            pcVar3[2] = '\x1d';
            pcVar3[3] = 'H';
            return CONCAT26(uStack_1a,CONCAT24(local_1c,0xe));
          }
        }
      }
      goto LAB_00009b44;
    }
    if (0x18e < uVar9 + DAT_00009ca4) {
      Safety_AllOff();
      pcVar3[2] = '\x1d';
      cVar8 = cVar8 + '8';
LAB_00009b28:
      pcVar3[3] = cVar8;
      return CONCAT26(uStack_1a,CONCAT24(local_1c,iVar5));
    }
    *DAT_00009ca0 = uVar1;
    Safety_AllOff();
    cVar8 = '\x04';
  }
  else {
    if (pcVar3[2] == '\x1c') {
      uVar7 = *(uint *)(pcVar3 + param_1 * 4 + 0x50);
      local_1c = (ushort)uVar7;
      DAT_00009ca0[param_1 + 10] = local_1c;
      Safety_AllOff();
      pcVar3[2] = '\x03';
      if ((int)(*DAT_00009ca0 - 0x1e) <= (int)(uVar7 & 0xffff)) {
        pcVar3[2] = '\x1d';
        cVar8 = cVar8 + '0';
        goto LAB_00009b28;
      }
      if (6 < param_1) {
        SelfTest_Goto(2,100);
        do {
          SelfTest_frag_000099a4(uVar9 & 0xff);
          uVar9 = uVar9 + 1;
        } while (uVar9 < 8);
        goto LAB_00009b44;
      }
    }
    else {
      if (pcVar3[2] != '\x02') goto LAB_00009b44;
      do {
        SelfTest_frag_000099ac(uVar9 & 0xff);
        uVar9 = uVar9 + 1;
      } while (uVar9 < 8);
    }
    cVar8 = '\x03';
  }
  pcVar3[2] = cVar8;
LAB_00009b44:
  return CONCAT26(uStack_1a,CONCAT24(local_1c,iVar5));
}


// ===== 00009b50 SelfTest_CalibStep

int SelfTest_CalibStep(void)

{
  int iVar1;
  undefined2 uVar2;
  int in_r3;
  uint uVar3;
  int local_18;
  
  iVar1 = DAT_00009c9c;
  uVar3 = 0;
  if (*(char *)(DAT_00009c9c + 2) == '\x1e') {
    Out_PA6_Set(1);
    if (*(char *)(iVar1 + 7) == '\0') {
      Calib_Defaults();
    }
    SelfTest_Goto(0x1f,1000);
    *(undefined1 *)(iVar1 + 3) = 0;
    *(char *)(iVar1 + 7) = *(char *)(iVar1 + 7) + '\x01';
    return in_r3;
  }
  local_18 = in_r3;
  if (*(char *)(DAT_00009c9c + 2) == '\x1f') {
    if (*(char *)(DAT_00009c9c + 7) == '\x01') {
      *(undefined1 *)(DAT_00009c9c + 2) = 5;
      do {
        if (0x12a < (uint)*(ushort *)(iVar1 + uVar3 * 2 + 0xc) + DAT_00009cb4) {
          *(undefined1 *)(iVar1 + 2) = 0x20;
          *(char *)(iVar1 + 3) = (char)uVar3 + '@';
          return in_r3;
        }
        uVar2 = __aeabi_idivmod(0x4000000);
        *(undefined2 *)(DAT_00009cac + uVar3 * 2 + 4) = uVar2;
        uVar3 = uVar3 + 1;
      } while (uVar3 < 4);
      return in_r3;
    }
    if (*(char *)(DAT_00009c9c + 7) == '\x02') {
      *(undefined1 *)(DAT_00009c9c + 2) = 5;
      uVar3 = 4;
      do {
        local_18 = uVar3 * 2;
        if (0x12a < (uint)*(ushort *)(iVar1 + local_18 + 0xc) + DAT_00009cb4) {
          *(undefined1 *)(iVar1 + 2) = 0x20;
          *(char *)(iVar1 + 3) = (char)uVar3 + '@';
          break;
        }
        uVar2 = __aeabi_idivmod(0x4000000);
        *(undefined2 *)(DAT_00009cac + local_18 + 4) = uVar2;
        uVar3 = uVar3 + 1;
      } while (uVar3 < 8);
    }
    if ((*(char *)(iVar1 + 2) == '\x05') && (*(char *)(iVar1 + 7) == '\x02')) {
      *(undefined1 *)(iVar1 + 7) = 0;
    }
  }
  return local_18;
}


// ===== 00009c12 SelfTest_SetError

/* exact 1.00 from 0x08008268 */

void SelfTest_SetError(undefined1 param_1)

{
  if (*(char *)(DAT_00009c9c + 8) == '\0') {
    *(undefined1 *)(DAT_00009c9c + 8) = param_1;
  }
  return;
}


// ===== 00009c20 SelfTest_ChannelFailed

/* fuzzy 0.80 from 0x08008278 */

uint SelfTest_ChannelFailed(int param_1)

{
  return -(uint)(*(char *)(DAT_00009cb8 + param_1) == '\0') >> 0x1f;
}


// ===== 00009c2c SelfTest_AllPassed

undefined8 SelfTest_AllPassed(void)

{
  int iVar1;
  undefined4 in_r3;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 1;
  uVar3 = 0;
  do {
    iVar1 = SelfTest_ChannelFailed(uVar3 & 0xff);
    if (iVar1 != 0) {
      uVar2 = 0;
      break;
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 < 8);
  return CONCAT44(in_r3,uVar2);
}


// ===== 00009c4a SelfTest_frag_00009c4a

/* compiler fragment; callers: SelfTest_CheckDischargeCurrent,SelfTest_Process */

void SelfTest_frag_00009c4a(int param_1)

{
  *(undefined1 *)(DAT_00009cb8 + param_1) = 1;
  return;
}


// ===== 00009c52 SelfTest_Process_frag_00009c52

/* compiler fragment; callers: SelfTest_Process */

undefined4 SelfTest_Process_frag_00009c52(void)

{
  int iVar1;
  undefined4 unaff_r7;
  
  Safety_AllOff();
  Led_ShowSystemState(3);
  iVar1 = DAT_00009c9c;
  *(undefined1 *)(DAT_00009c9c + 3) = *(undefined1 *)(DAT_00009c9c + 8);
  *(undefined1 *)(iVar1 + 2) = 0x18;
  return unaff_r7;
}


// ===== 00009c6a SelfTest_CheckChargeCurrent

longlong SelfTest_CheckChargeCurrent(int param_1)

{
  int iVar1;
  uint unaff_r7;
  
  iVar1 = DAT_00009c9c + param_1 * 2;
  if ((int)((uint)*(ushort *)(iVar1 + 0x3c) + DAT_00009cbc) < (int)(uint)*(ushort *)(iVar1 + 0xc)) {
    SelfTest_frag_00009c4a();
    return CONCAT44(unaff_r7,1);
  }
  return (ulonglong)unaff_r7 << 0x20;
}


// ===== 00009c84 SelfTest_CheckDischargeCurrent

/* fuzzy 0.84 from 0x080082f0 */

longlong SelfTest_CheckDischargeCurrent(int param_1)

{
  uint unaff_r7;
  
  if (*(ushort *)(DAT_00009c9c + param_1 * 2 + 0xc) < 0x1f5) {
    return (ulonglong)unaff_r7 << 0x20;
  }
  SelfTest_frag_00009c4a();
  return CONCAT44(unaff_r7,1);
}


// ===== 00009cc8 SelfTest_StateMachine

undefined8 SelfTest_StateMachine(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  char cVar10;
  int unaff_r7;
  bool bVar11;
  uint local_20;
  ushort local_1c;
  undefined2 uStack_1a;
  
  iVar6 = DAT_00009e88;
  iVar7 = DAT_00009e80;
  uVar8 = 0;
  if (*(char *)(DAT_00009e80 + 2) == '\v') {
    Safety_AllOff();
    Led_ShowSystemState(6);
    *(undefined4 *)(iVar7 + 0x70) = 0;
    uVar2 = 0xc;
LAB_0000a1e8:
    *(undefined1 *)(iVar7 + 2) = uVar2;
LAB_0000a1ea:
    return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
  }
  if (*(char *)(DAT_00009e80 + 2) == '\f') {
    Out_PD1_Set(1);
    uVar8 = 0;
    do {
      PowerHw_StopChannel(uVar8 & 0xff);
      uVar8 = uVar8 + 1;
    } while (uVar8 < 8);
    uVar8 = *(int *)(iVar7 + 0x70) + 1;
    *(uint *)(iVar7 + 0x70) = uVar8;
    iVar6 = DAT_00009e84;
    if (0x32 < uVar8) {
      uVar8 = 0;
      do {
        PowerHw_SetDischargePwm(uVar8 & 0xff,100);
        *(undefined1 *)(iVar6 + uVar8) = 0;
        uVar8 = uVar8 + 1;
      } while (uVar8 < 8);
      *(undefined1 *)(iVar7 + 3) = 0;
      *(undefined1 *)(iVar7 + 8) = 0;
      unaff_r7 = 0x32;
      uVar4 = 0xd;
      goto LAB_0000a10e;
    }
    goto LAB_0000a1ea;
  }
  if (*(char *)(DAT_00009e80 + 2) == '\r') {
    uVar9 = 0;
    do {
      PowerHw_SetDischargePwm(uVar9 & 0xff,0);
      if (400 < (uint)*(ushort *)(iVar6 + uVar9 * 2) + DAT_00009e8c) {
        SelfTest_SetError((int)(char)((char)uVar9 + '\b'));
        SelfTest_frag_00009c4a(uVar9 & 0xff);
      }
      uVar9 = uVar9 + 1;
    } while (uVar9 < 8);
    iVar5 = SelfTest_AllPassed();
    bVar11 = false;
    unaff_r7 = iVar6;
    if (iVar5 == 0) {
      Out_PD1_Set(1);
      do {
        iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
        if (iVar6 != 0) {
          *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0xc80;
          PowerHw_SetChargePwm(uVar8 & 0xff,0xc80);
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < 8);
      unaff_r7 = 200;
      uVar4 = 0xe;
      goto LAB_0000a10e;
    }
  }
  else if (*(char *)(DAT_00009e80 + 2) == '\x0e') {
    uVar9 = 0;
    do {
      iVar6 = iVar7 + uVar9 * 2;
      uVar1 = *(ushort *)(iVar6 + 0xc);
      *(ushort *)(iVar6 + 0x3c) = uVar1;
      if ((DAT_00009e90 <= (int)(uint)uVar1) &&
         (iVar6 = SelfTest_ChannelFailed(uVar9 & 0xff), iVar6 != 0)) {
        SelfTest_SetError((int)(char)((char)uVar9 + ' '));
        SelfTest_frag_00009c4a(uVar9 & 0xff);
      }
      uVar9 = uVar9 + 1;
    } while (uVar9 < 8);
    iVar7 = SelfTest_AllPassed();
    bVar11 = false;
    if (iVar7 == 0) {
      do {
        iVar7 = SelfTest_ChannelFailed(uVar8 & 0xff);
        if (iVar7 == 0) {
          SelfTest_DischargePwmOn(uVar8 & 0xff);
        }
        else {
          SelfTest_ChargePwmMid(uVar8 & 0xff);
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < 8);
      unaff_r7 = 200;
      uVar4 = 0x17;
      goto LAB_0000a10e;
    }
  }
  else {
    local_1c = *DAT_00009e94;
    uVar9 = 1;
    unaff_r7 = 500;
    if (*(char *)(DAT_00009e80 + 2) != '\x17') {
      if (*(char *)(DAT_00009e80 + 2) == '\x0f') {
        iVar6 = SelfTest_CheckChargeCurrent(0);
        if (iVar6 != 0) {
          SelfTest_SetError(0x10);
        }
        iVar6 = SelfTest_CheckChargeCurrent(2);
        if (iVar6 != 0) {
          SelfTest_SetError(0x12);
        }
        iVar6 = SelfTest_CheckChargeCurrent(4);
        if (iVar6 != 0) {
          SelfTest_SetError(0x14);
        }
        iVar6 = SelfTest_CheckChargeCurrent(6);
        if (iVar6 != 0) {
          SelfTest_SetError(0x16);
        }
        iVar6 = SelfTest_AllPassed();
        bVar11 = false;
        if (iVar6 == 0) {
          SelfTest_DischargePwmOn(1);
          SelfTest_DischargePwmOn(3);
          SelfTest_DischargePwmOn(5);
          SelfTest_DischargePwmOn(7);
          do {
            iVar7 = SelfTest_ChannelFailed(uVar8 & 0xff);
            if (iVar7 == 0) {
              SelfTest_DischargePwmOn(uVar8 & 0xff);
            }
            else {
              SelfTest_ChargePwmMid(uVar8 & 0xff);
            }
            uVar8 = uVar8 + 2;
          } while (uVar8 < 8);
          unaff_r7 = 500;
          uVar4 = 0x10;
          goto LAB_0000a10e;
        }
      }
      else {
        if (*(char *)(DAT_00009e80 + 2) != '\x10') {
          if (*(char *)(DAT_00009e80 + 2) == '\x12') {
            do {
              iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
              if (iVar6 != 0) {
                *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0x12c0;
                PowerHw_SetChargePwm(uVar8 & 0xff,0x12c0);
              }
              uVar8 = uVar8 + 1;
            } while (uVar8 < 8);
            unaff_r7 = 0x14;
            uVar4 = 0x11;
            goto LAB_0000a10e;
          }
          if (*(char *)(DAT_00009e80 + 2) == '\x11') {
            SelfTest_frag_000099ac(0);
            SelfTest_frag_000099ac(2);
            SelfTest_frag_000099ac(4);
            SelfTest_frag_000099ac(6);
            do {
              iVar7 = SelfTest_ChannelFailed(uVar9 & 0xff);
              if (iVar7 != 0) {
                SelfTest_frag_000099a4(uVar9 & 0xff);
              }
              uVar9 = uVar9 + 2;
            } while (uVar9 < 8);
            unaff_r7 = 300;
            uVar4 = 0x13;
            goto LAB_0000a10e;
          }
          if (*(char *)(DAT_00009e80 + 2) == '\x13') {
            iVar6 = SelfTest_CheckDischargeCurrent(1);
            if (iVar6 != 0) {
              SelfTest_SetError(0x19);
            }
            iVar6 = SelfTest_CheckDischargeCurrent(3);
            if (iVar6 != 0) {
              SelfTest_SetError(0x1b);
            }
            iVar6 = SelfTest_CheckDischargeCurrent(5);
            if (iVar6 != 0) {
              SelfTest_SetError(0x1d);
            }
            iVar6 = SelfTest_CheckDischargeCurrent(7);
            if (iVar6 != 0) {
              SelfTest_SetError(0x1f);
            }
            iVar6 = SelfTest_AllPassed();
            if (iVar6 == 0) {
              uVar9 = 0;
              do {
                SelfTest_frag_000099ac(uVar9 & 0xff);
                uVar9 = uVar9 + 1;
              } while (uVar9 < 8);
              do {
                iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
                if (iVar6 != 0) {
                  *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0x960;
                  PowerHw_SetChargePwm(uVar8 & 0xff,0x960);
                }
                uVar8 = uVar8 + 1;
              } while (uVar8 < 8);
              unaff_r7 = 200;
              uVar4 = 0x15;
              goto LAB_0000a10e;
            }
            goto LAB_0000a06e;
          }
          if (*(char *)(DAT_00009e80 + 2) == '\x15') {
            do {
              iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
              if (iVar6 != 0) {
                *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0x12c0;
                PowerHw_SetChargePwm(uVar8 & 0xff,0x12c0);
              }
              uVar8 = uVar8 + 1;
            } while (uVar8 < 8);
            unaff_r7 = 0x14;
            uVar4 = 0x14;
            goto LAB_0000a10e;
          }
          if (*(char *)(DAT_00009e80 + 2) == '\x14') {
            SelfTest_frag_000099ac(1);
            SelfTest_frag_000099ac(3);
            SelfTest_frag_000099ac(5);
            SelfTest_frag_000099ac(7);
            do {
              iVar7 = SelfTest_ChannelFailed(uVar8 & 0xff);
              if (iVar7 != 0) {
                SelfTest_frag_000099a4(uVar8 & 0xff);
              }
              uVar8 = uVar8 + 2;
            } while (uVar8 < 8);
            unaff_r7 = 300;
            uVar4 = 0x16;
            goto LAB_0000a10e;
          }
          if (*(char *)(DAT_00009e80 + 2) != '\x16') goto LAB_0000a1ea;
          iVar6 = SelfTest_CheckDischargeCurrent(0);
          if (iVar6 != 0) {
            SelfTest_SetError(0x18);
          }
          iVar6 = SelfTest_CheckDischargeCurrent(2);
          if (iVar6 != 0) {
            SelfTest_SetError(0x1a);
          }
          iVar6 = SelfTest_CheckDischargeCurrent(4);
          if (iVar6 != 0) {
            SelfTest_SetError(0x1c);
          }
          iVar6 = SelfTest_CheckDischargeCurrent(6);
          if (iVar6 != 0) {
            SelfTest_SetError(0x1e);
          }
          if (*(char *)(iVar7 + 6) != '\0') {
            *(undefined1 *)(iVar7 + 6) = 0;
            cVar10 = '\0';
            if ((uint)local_1c + DAT_0000a1ec < 0x191) {
              local_20 = 0;
              do {
                iVar6 = SelfTest_TempInRange((int)*(char *)(DAT_0000a1f0 + local_20));
                if (iVar6 != 0) {
                  cVar10 = (char)local_20 + '\x03';
                  break;
                }
                local_20 = local_20 + 1;
              } while (local_20 < 5);
            }
            else {
              cVar10 = '\x02';
            }
            SelfTest_SetError((int)cVar10);
          }
          Safety_AllOff();
          uVar9 = 0;
          do {
            iVar5 = SelfTest_ChannelFailed(uVar8 & 0xff);
            iVar6 = DAT_0000a1f4;
            if (iVar5 == 0) {
              uVar9 = 1 << (uVar8 & 0xff) | uVar9;
            }
            uVar8 = uVar8 + 1;
          } while (uVar8 < 8);
          *(char *)(DAT_0000a1f4 + 1) = (char)uVar9;
          *(short *)(iVar6 + 0x28) = (short)DAT_0000a1f8;
          uVar3 = Settings_Checksum();
          *(undefined2 *)(iVar6 + 0x2a) = uVar3;
          Settings_frag_00006638();
          *(undefined1 *)(iVar7 + 3) = *(undefined1 *)(iVar7 + 8);
          if (*(char *)(iVar7 + 3) == '\0') {
            *(undefined1 *)(iVar7 + 2) = 1;
            Led_ShowSystemState(7);
            return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
          }
          uVar2 = 0x18;
          goto LAB_0000a1e8;
        }
        iVar6 = SelfTest_CheckChargeCurrent(1);
        if (iVar6 != 0) {
          SelfTest_SetError(0x11);
        }
        iVar6 = SelfTest_CheckChargeCurrent(3);
        if (iVar6 != 0) {
          SelfTest_SetError(0x13);
        }
        iVar6 = SelfTest_CheckChargeCurrent(5);
        if (iVar6 != 0) {
          SelfTest_SetError(0x15);
        }
        iVar6 = SelfTest_CheckChargeCurrent(7);
        if (iVar6 != 0) {
          SelfTest_SetError(0x17);
        }
        iVar6 = SelfTest_AllPassed();
        bVar11 = iVar6 == 0;
      }
      if (!bVar11) goto LAB_0000a06e;
      do {
        iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
        if (iVar6 != 0) {
          *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0x960;
          PowerHw_SetChargePwm(uVar8 & 0xff,0x960);
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < 8);
      unaff_r7 = 200;
      uVar4 = 0x12;
      goto LAB_0000a10e;
    }
    do {
      iVar6 = iVar7 + uVar8 * 2;
      uVar1 = *(ushort *)(iVar6 + 0xc);
      *(ushort *)(iVar6 + 0x3c) = uVar1;
      if ((DAT_00009e98 <= (int)((uint)local_1c - (uint)uVar1)) &&
         (iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff), iVar6 != 0)) {
        SelfTest_SetError((int)(char)((char)uVar8 + ' '));
        SelfTest_frag_00009c4a(uVar8 & 0xff);
      }
      uVar8 = uVar8 + 1;
    } while (uVar8 < 8);
    iVar7 = SelfTest_AllPassed();
    bVar11 = iVar7 == 0;
  }
  if (!bVar11) {
LAB_0000a06e:
    SelfTest_Process_frag_00009c52();
    return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
  }
  SelfTest_DischargePwmOn();
  SelfTest_DischargePwmOn(2);
  SelfTest_DischargePwmOn(4);
  SelfTest_DischargePwmOn(6);
  do {
    iVar7 = SelfTest_ChannelFailed(uVar9 & 0xff);
    if (iVar7 == 0) {
      SelfTest_DischargePwmOn(uVar9 & 0xff);
    }
    else {
      SelfTest_ChargePwmMid(uVar9 & 0xff);
    }
    uVar9 = uVar9 + 2;
  } while (uVar9 < 8);
  uVar4 = 0xf;
LAB_0000a10e:
  SelfTest_Goto(uVar4,unaff_r7);
  return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
}


// ===== 0000a1fc DDL_AssertHook

/* WARNING: Removing unreachable block (ram,0x0000a212) */
/* semihosting BKPT 0xAB */

void DDL_AssertHook(void)

{
  software_bkpt(0xab);
  return;
}


// ===== 0000a264 __aeabi_memclr

void __aeabi_memclr(undefined4 *param_1,uint param_2)

{
  uint uVar1;
  
  while( true ) {
    if (param_2 == 0) {
      return;
    }
    if (((uint)param_1 & 3) == 0) break;
    *(undefined1 *)param_1 = 0;
    param_1 = (undefined4 *)((int)param_1 + 1);
    param_2 = param_2 - 1;
  }
  while (uVar1 = param_2 - 0x10, 0xf < param_2) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1 = param_1 + 4;
    param_2 = uVar1;
  }
  if ((uVar1 & 8) != 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1 = param_1 + 2;
  }
  if ((int)(param_2 << 0x1d) < 0) {
    *param_1 = 0;
    param_1 = param_1 + 1;
  }
  if ((uVar1 & 2) != 0) {
    *(undefined2 *)param_1 = 0;
    param_1 = (undefined4 *)((int)param_1 + 2);
  }
  if ((int)(param_2 * -0x80000000) < 0) {
    *(undefined1 *)param_1 = 0;
  }
  return;
}


// ===== 0000a268 Sysctrl_frag_0000a268

/* compiler fragment; callers: Sysctrl_SysClkSwitch,SystemClock_Init */

undefined4 Sysctrl_frag_0000a268(void)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Sysctrl_GetHClkFreq();
  *DAT_0000a294 = uVar1;
  return unaff_r7;
}


// ===== 0000a26c SystemCoreClockUpdate

undefined4 SystemCoreClockUpdate(void)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  *DAT_0000a290 = *DAT_0000a28c & 0x7ff | *DAT_0000a290 & 0xfffff800;
  uVar1 = Sysctrl_GetHClkFreq();
  *DAT_0000a294 = uVar1;
  return unaff_r7;
}


// ===== 0000a298 Wdt_Init_frag_0000a298

/* compiler fragment; callers: Wdt_Init */

void Wdt_Init_frag_0000a298(uint param_1)

{
  *DAT_0000a314 = param_1 & 0xf | *DAT_0000a314 & 0xfffffff0;
  return;
}


// ===== 0000a2ac Wdt_Init

/* wdt.c line 93 */

undefined4 Wdt_Init(undefined1 *param_1)

{
  if (param_1 == (undefined1 *)0x0) {
    DDL_AssertHook(s___0____pstcConfig_>_0u_0000a31f + 1,s_D__N8_16_24_Software_Slave_App_P_0000a338
                   ,0x5d);
  }
  Wdt_Init_frag_0000a298(*param_1);
  *DAT_0000a318 = *(undefined4 *)(param_1 + 4);
  *DAT_0000a314 = ((int)(char)param_1[1] & 1U) << 5 | *DAT_0000a314 & 0xffffffdf;
  if (param_1[1] != '\0') {
    EnableNvic(0x16,3,1);
  }
  return 0;
}


// ===== 0000a2fa Wdt_Setup_frag_0000a2fa

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* compiler fragment; callers: Wdt_Setup */

undefined4 Wdt_Setup_frag_0000a2fa(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_0000a31c;
  *_DAT_0000a31c = 0x1e;
  *puVar1 = 0xe1;
  return 0;
}


// ===== 0000a308 Wdt_Feed

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* write 0x1E, 0xE1 */

void Wdt_Feed(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_0000a31c;
  *_DAT_0000a31c = 0x1e;
  *puVar1 = 0xe1;
  return;
}


// ===== 0000a370 SysTick_Config

void SysTick_Config(uint param_1,short param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_0000a578;
  *DAT_0000a578 = *DAT_0000a578 & 0x7fffffff;
  puVar1[2] = param_1;
  *puVar1 = (uint)(ushort)(param_2 - 1) | *puVar1 & 0xffff0000;
  *puVar1 = *puVar1 | 0x80000000;
  return;
}


// ===== 0000a396 Uart_TxBegin

/* callgraph 1.00 from 0x08009948 */

void Uart_TxBegin(void)

{
  *DAT_0000a57c = 0;
  return;
}


// ===== 0000a39e Uart_TxFlush

/* callgraph 0.86 from 0x08009950 */

undefined4 Uart_TxFlush(void)

{
  undefined4 unaff_r7;
  
  SysTick_Config(DAT_0000a580,*DAT_0000a57c);
  return unaff_r7;
}


// ===== 0000a3ac Uart_TxPut

/* exact 1.00 from 0x08009958 */

void Uart_TxPut(undefined1 param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = DAT_0000a57c;
  bVar1 = *DAT_0000a57c;
  *(undefined1 *)(DAT_0000a580 + (uint)bVar1) = param_1;
  *pbVar2 = bVar1 + 1;
  return;
}


// ===== 0000a3ba HostLink_PollRx

/* drain UART0 RX DMA ring (main loop, 1 ms) */

undefined4 HostLink_PollRx(void)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 in_r3;
  undefined1 *puVar5;
  undefined1 *puVar6;
  
  iVar2 = DAT_0000a580;
  puVar5 = *(undefined1 **)(DAT_0000a580 + 0x40);
  puVar6 = (undefined1 *)((DAT_0000a580 - (*DAT_0000a584 & 0xffff)) + 0x83);
  *(undefined1 **)(DAT_0000a580 + 0x40) = puVar6;
  uVar3 = DAT_0000a588;
  while (puVar5 != puVar6) {
    uVar1 = *puVar5;
    puVar5 = puVar5 + 1;
    if ((undefined1 *)(iVar2 + 0x84) <= puVar5) {
      puVar5 = (undefined1 *)(iVar2 + 0x44);
    }
    iVar4 = Link_ParseByte(uVar3,uVar1);
    if (iVar4 != 0) {
      HostLink_HandleFrame();
    }
  }
  return in_r3;
}


// ===== 0000a3f6 HostLink_DmaInit

/* DMA channels on UART0 */

void HostLink_DmaInit(void)

{
  int iVar1;
  undefined1 local_30 [2];
  undefined2 local_2e;
  undefined2 local_2c;
  undefined1 local_2a;
  undefined1 local_29;
  undefined1 local_28;
  undefined1 local_27;
  undefined1 local_26;
  undefined1 local_25;
  int local_24;
  int local_20;
  undefined1 local_1c;
  undefined1 local_1b;
  
  __aeabi_memclr(local_30,0x18);
  Uart_EnableIrq(0,3);
  Uart_EnableIrq(0,4);
  iVar1 = DAT_0000a580;
  local_24 = 0x40000000;
  local_20 = DAT_0000a580 + 0x44;
  local_27 = 1;
  local_25 = 1;
  local_26 = 1;
  local_1c = 1;
  local_28 = 0;
  local_29 = 1;
  local_2e = 1;
  local_2c = 0x40;
  local_30[0] = 0;
  local_2a = 0;
  local_1b = 0x28;
  HostLink_DmaInit_frag_0000a888();
  Dma_InitChannel(0,local_30);
  Dma_Enable(0);
  local_24 = iVar1;
  local_20 = 0x40000000;
  local_27 = 1;
  local_25 = 0;
  local_26 = 1;
  local_1c = 0;
  local_28 = 1;
  local_29 = 0;
  local_2e = 1;
  local_2c = 2;
  local_30[0] = 0;
  local_2a = 0;
  local_1b = 0x29;
  Dma_InitChannel(1,local_30);
  return;
}


// ===== 0000a482 frag_0000a482

/* compiler fragment; callers:  */

undefined4 frag_0000a482(void)

{
  undefined4 unaff_r7;
  
  Uart_EnableFunc(0,4);
  return unaff_r7;
}


// ===== 0000a488 frag_0000a488

/* compiler fragment; callers:  */

undefined4 frag_0000a488(void)

{
  undefined4 unaff_r7;
  
  Uart_EnableFunc(0,3);
  return unaff_r7;
}


// ===== 0000a496 HostUart_Init

void HostUart_Init(void)

{
  undefined4 uVar1;
  undefined1 local_48 [8];
  undefined4 local_40;
  undefined1 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_20;
  undefined1 local_1f;
  undefined4 *local_18;
  undefined1 local_14;
  
  __aeabi_memclr(local_48,5);
  __aeabi_memclr(&local_20,0x10);
  __aeabi_memclr(&local_34,0x14);
  __aeabi_memclr(&local_40,0xc);
  Sysctrl_SetPeripheralGate(0x1c,1);
  Sysctrl_SetPeripheralGate(0,1);
  Sysctrl_SetPeripheralGate(0x1d,1);
  local_48[0] = 0;
  Gpio_Init(0,9,local_48);
  Gpio_SetAfMode(0,9,1);
  local_48[0] = 1;
  Gpio_Init(0,10,local_48);
  Gpio_SetAfMode(0,10,1);
  local_2c = DAT_0000a58c;
  local_34 = DAT_0000a590;
  local_30 = DAT_0000a594;
  local_24 = DAT_0000a598;
  local_28 = DAT_0000a59c;
  local_18 = &local_34;
  local_14 = 1;
  local_20 = 1;
  local_1f = 0;
  Uart_Init(0,&local_20);
  Uart_SetMMDOrCk(0,1);
  local_40 = HostUart_Init_frag_00008ac8();
  local_3c = 1;
  local_38 = 0x1c200;
  uVar1 = Uart_CalScnt(0,&local_40);
  Uart_SetBaud(0,uVar1);
  Uart_EnableIrq(0,1);
  Uart_EnableFunc(0,1);
  Uart_EnableFunc(0,2);
  HostLink_DmaInit();
  return;
}


// ===== 0000a5a0 Dma_InitChannel

/* dmac.c line 261 */

longlong Dma_InitChannel(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  uint *puVar4;
  
  uVar2 = DAT_0000a87c;
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000a880,DAT_0000a87c,0x105);
  }
  if (param_2 == (char *)0x0) {
    DDL_AssertHook(DAT_0000a884,uVar2,0x106);
  }
  if ((*(ushort *)(param_2 + 2) & 0xfc00) != 0) {
    DDL_AssertHook(DAT_0000a898,uVar2,0x107);
  }
  cVar1 = param_2[6];
  if (((cVar1 != '\0') && (cVar1 != '\x01')) && (cVar1 != '\x02')) {
    DDL_AssertHook(DAT_0000a89c,uVar2,0x109);
  }
  if ((param_2[7] != '\x01') && (param_2[7] != '\0')) {
    DDL_AssertHook(DAT_0000a8a0,uVar2,0x10a);
  }
  if ((param_2[8] != '\x01') && (param_2[8] != '\0')) {
    DDL_AssertHook(DAT_0000a8a4,uVar2,0x10b);
  }
  puVar4 = DAT_0000a8ac;
  uVar3 = DAT_0000a8a8;
  if (((param_1 != 0) && (param_1 != 1)) || (param_2 == (char *)0x0)) {
    return CONCAT44(param_4,4);
  }
  if (param_1 == 0) {
    DAT_0000a8ac[1] = DAT_0000a8b0 & DAT_0000a8ac[1];
    puVar4[1] = DAT_0000a8b4 & puVar4[1];
    puVar4[1] = ((int)*param_2 & 3U) << 0x1c | DAT_0000a8b8 & puVar4[1];
    *puVar4 = ((int)param_2[0x15] & 0x3fU) << 0x17 | DAT_0000a8bc & *puVar4;
    *puVar4 = (*(ushort *)(param_2 + 2) - 1) * 0x10000 & 0xf0000 | DAT_0000a8c0 & *puVar4;
    *puVar4 = (uint)(ushort)(*(short *)(param_2 + 4) - 1) | *puVar4 & 0xffff0000;
    puVar4[1] = ((int)param_2[6] & 3U) << 0x1a | DAT_0000a8c4 & puVar4[1];
    puVar4[1] = ((int)param_2[7] & 1U) << 0x19 | DAT_0000a8c8 & puVar4[1];
    puVar4[2] = *(uint *)(param_2 + 0xc);
    puVar4[1] = ((int)param_2[8] & 1U) << 0x18 | DAT_0000a8cc & puVar4[1];
    puVar4[3] = *(uint *)(param_2 + 0x10);
    puVar4[1] = ((byte)param_2[9] & 1) << 0x16 | DAT_0000a8f8 & puVar4[1];
    puVar4[1] = ((byte)param_2[10] & 1) << 0x15 | DAT_0000a8fc & puVar4[1];
    puVar4[1] = ((byte)param_2[0xb] & 1) << 0x17 | uVar3 & puVar4[1];
    puVar4[1] = (byte)param_2[0x14] & 1 | puVar4[1] & 0xfffffffe;
  }
  else {
    DAT_0000a8ac[5] = DAT_0000a8b0 & DAT_0000a8ac[5];
    puVar4[5] = DAT_0000a8b4 & puVar4[5];
    puVar4[5] = ((int)*param_2 & 3U) << 0x1c | DAT_0000a8b8 & puVar4[5];
    puVar4[4] = ((int)param_2[0x15] & 0x3fU) << 0x17 | DAT_0000a8bc & puVar4[4];
    puVar4[4] = (*(ushort *)(param_2 + 2) - 1) * 0x10000 & 0xf0000 | DAT_0000a8c0 & puVar4[4];
    puVar4[4] = (uint)(ushort)(*(short *)(param_2 + 4) - 1) | puVar4[4] & 0xffff0000;
    puVar4[5] = ((int)param_2[6] & 3U) << 0x1a | DAT_0000a8c4 & puVar4[5];
    puVar4[5] = ((int)param_2[7] & 1U) << 0x19 | DAT_0000a8c8 & puVar4[5];
    puVar4[6] = *(uint *)(param_2 + 0xc);
    puVar4[5] = ((int)param_2[8] & 1U) << 0x18 | DAT_0000a8cc & puVar4[5];
    puVar4[7] = *(uint *)(param_2 + 0x10);
    puVar4[5] = ((byte)param_2[9] & 1) << 0x16 | DAT_0000a8f8 & puVar4[5];
    puVar4[5] = ((byte)param_2[10] & 1) << 0x15 | DAT_0000a8fc & puVar4[5];
    puVar4[5] = ((byte)param_2[0xb] & 1) << 0x17 | uVar3 & puVar4[5];
    puVar4[5] = (byte)param_2[0x14] & 1 | puVar4[5] & 0xfffffffe;
  }
  return (ulonglong)param_4 << 0x20;
}


// ===== 0000a888 HostLink_DmaInit_frag_0000a888

/* compiler fragment; callers: HostLink_DmaInit */

void HostLink_DmaInit_frag_0000a888(void)

{
  *DAT_0000a900 = *DAT_0000a900 | 0x80000000;
  return;
}


// ===== 0000a8d0 Dma_Enable

/* dmac.c */

longlong Dma_Enable(int param_1)

{
  uint unaff_r7;
  
  if (param_1 == 0) {
    *DAT_0000a918 = *DAT_0000a918 | 0x80000000;
  }
  else {
    if (param_1 != 1) {
      DDL_AssertHook(DAT_0000a924,DAT_0000a920,DAT_0000a91c);
      return CONCAT44(unaff_r7,4);
    }
    DAT_0000a918[4] = DAT_0000a918[4] | 0x80000000;
  }
  return (ulonglong)unaff_r7 << 0x20;
}


// ===== 0000a928 Dma_IrqHandler

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* dmac.c */

undefined4 Dma_IrqHandler(void)

{
  uint *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 in_r3;
  
  puVar3 = _DAT_0000a9dc;
  uVar2 = DAT_0000a9d8;
  puVar1 = DAT_0000a9d4;
  if (((((*DAT_0000a9d4 >> 0x10 & 7) == 1) || ((*DAT_0000a9d4 >> 0x10 & 7) == 2)) ||
      ((*DAT_0000a9d4 >> 0x10 & 7) == 3)) || ((*DAT_0000a9d4 >> 0x10 & 7) == 4)) {
    if (_DAT_0000a9dc[2] != 0) {
      (*(code *)*_DAT_0000a9dc)();
    }
    *puVar1 = *puVar1 & uVar2;
  }
  if ((((puVar1[4] >> 0x10 & 7) == 1) || ((puVar1[4] >> 0x10 & 7) == 2)) ||
     (((puVar1[4] >> 0x10 & 7) == 3 || ((puVar1[4] >> 0x10 & 7) == 4)))) {
    if (puVar3[3] != 0) {
      (*(code *)puVar3[1])();
    }
    puVar1[4] = puVar1[4] & uVar2;
  }
  if ((*puVar1 >> 0x10 & 7) == 5) {
    if ((code *)*puVar3 != (code *)0x0) {
      (*(code *)*puVar3)();
    }
    *puVar1 = *puVar1 & uVar2;
  }
  if ((puVar1[4] >> 0x10 & 7) == 5) {
    if ((code *)puVar3[1] != (code *)0x0) {
      (*(code *)puVar3[1])();
    }
    puVar1[4] = uVar2 & puVar1[4];
  }
  return in_r3;
}


// ===== 0000aa4c Uart_Init_frag_0000aa4c

/* compiler fragment; callers: Uart_Init */

void Uart_Init_frag_0000aa4c(uint param_1)

{
  if (-1 < (int)param_1) {
    *DAT_0000ab18 = 1 << (param_1 & 0x1f);
  }
  return;
}


// ===== 0000aa5e NVIC_SetPriority2

void NVIC_SetPriority2(uint param_1,uint param_2)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = (param_1 & 3) << 3;
  if ((int)param_1 < 0) {
    param_1 = (param_1 & 0xf) - 8;
    iVar3 = DAT_0000ab20;
  }
  else {
    iVar3 = DAT_0000ab1c;
  }
  puVar1 = (uint *)(iVar3 + (param_1 & 0xfffffffc));
  *puVar1 = ((param_2 & 3) << 6) << iVar2 | ~(0xff << iVar2) & *puVar1;
  return;
}


// ===== 0000aa92 Uart_GetInstance

/* uart.c */

int * Uart_GetInstance(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if ((param_1 == *DAT_0000ab24) || (iVar1 = 1, param_1 == DAT_0000ab24[7])) {
    return DAT_0000ab24 + iVar1 * 7;
  }
  return (int *)0x0;
}


// ===== 0000aab4 Uart_SetMode

/* uart.c line 238 */

undefined4 Uart_SetMode(int param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = DAT_0000ab28;
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000abf0,DAT_0000ab28,0xee);
  }
  if ((((param_2 != 0) && (param_2 != 1)) && (param_2 != 2)) && (param_2 != 3)) {
    DDL_AssertHook(s____UartMode0___enMode______UartM_0000ab2c,uVar1,0xef);
  }
  iVar2 = Uart_GetInstance(param_1);
  if (iVar2 == 0) {
    return 4;
  }
  *(uint *)(*(int *)(iVar2 + 4) + 4) =
       (param_2 & 3) << 6 | *(uint *)(*(int *)(iVar2 + 4) + 4) & 0xffffff3f;
  return 0;
}


// ===== 0000ab94 Uart_SetMultiMode

/* uart.c line 260 */

longlong Uart_SetMultiMode(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000abf0,DAT_0000ad08,0x104);
  }
  iVar1 = Uart_GetInstance(param_1);
  if (iVar1 == 0) {
    return CONCAT44(param_4,4);
  }
  if (param_2 != (char *)0x0) {
    iVar1 = *(int *)(iVar1 + 4);
    *(uint *)(iVar1 + 4) = ((int)*param_2 & 1U) << 5 | *(uint *)(iVar1 + 4) & 0xffffffdf;
    if (*param_2 == '\x01') {
      *(uint *)(iVar1 + 8) = (uint)(byte)param_2[1];
      *(uint *)(iVar1 + 0xc) = (uint)(byte)param_2[2];
    }
  }
  return (ulonglong)param_4 << 0x20;
}


// ===== 0000abf4 Uart_SetClkDiv

/* uart.c line 372 */

longlong Uart_SetClkDiv(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad08,0x174);
  }
  iVar1 = Uart_GetInstance(param_1);
  if (param_2 < 3) {
    *(uint *)(*(int *)(iVar1 + 4) + 4) =
         (param_2 & 3) << 0xe | DAT_0000ad84 & *(uint *)(*(int *)(iVar1 + 4) + 4);
    return (ulonglong)param_4 << 0x20;
  }
  return CONCAT44(param_4,4);
}


// ===== 0000ac38 Uart_SetMMDOrCk

/* uart.c line 397 */

longlong Uart_SetMMDOrCk(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad08,0x18d);
  }
  iVar1 = Uart_GetInstance(param_1);
  *(uint *)(*(int *)(iVar1 + 4) + 4) =
       (param_2 & 1) << 9 | DAT_0000ad88 & *(uint *)(*(int *)(iVar1 + 4) + 4);
  return (ulonglong)param_4 << 0x20;
}


// ===== 0000ac74 Uart_CalScnt

/* uart.c line 416 */

longlong Uart_CalScnt(int param_1,undefined4 *param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  ushort uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad08,0x1a0);
  }
  iVar3 = Uart_GetInstance(param_1);
  uVar5 = (*(uint *)(*(int *)(iVar3 + 4) + 4) & 0x3ff) >> 9;
  cVar1 = *(char *)(param_2 + 1);
  if (cVar1 == '\0') {
    return (ulonglong)param_4 << 0x20;
  }
  if ((cVar1 == '\x01') || (cVar1 == '\x03')) {
    if (uVar5 == 0) {
      iVar3 = 0x10;
    }
    else {
      iVar3 = 8;
    }
    uVar4 = *param_2;
    iVar3 = iVar3 * param_2[2];
  }
  else {
    if (uVar5 == 0) {
      iVar3 = 0x20;
    }
    else {
      iVar3 = 0x10;
    }
    uVar4 = *param_2;
  }
  uVar2 = __aeabi_uidivmod(uVar4,iVar3);
  return CONCAT44(param_4,(uint)uVar2);
}


// ===== 0000acdc Uart_SetBaud

/* uart.c line 463 */

longlong Uart_SetBaud(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad08,0x1cf);
  }
  iVar1 = Uart_GetInstance(param_1);
  *(undefined4 *)(*(int *)(iVar1 + 4) + 0x18) = param_2;
  return (ulonglong)param_4 << 0x20;
}


// ===== 0000ad0c Uart_EnableIrq

/* uart.c line 532 */

longlong Uart_EnableIrq(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000ad80,DAT_0000ad8c,0x214);
  }
  iVar1 = Uart_GetInstance(param_1);
  if (iVar1 == 0) {
LAB_0000ad7c:
    return CONCAT44(param_4,4);
  }
  if (param_2 < 2) {
    iVar1 = *(int *)(iVar1 + 4);
    uVar2 = *(uint *)(iVar1 + 4);
    uVar3 = 0x10;
  }
  else if (param_2 == 3) {
    iVar1 = *(int *)(iVar1 + 4);
    uVar2 = *(uint *)(iVar1 + 4);
    uVar3 = 0x20000;
  }
  else if (param_2 == 4) {
    iVar1 = *(int *)(iVar1 + 4);
    uVar2 = *(uint *)(iVar1 + 4);
    uVar3 = 0x10000;
  }
  else {
    if (param_2 != 5) goto LAB_0000ad7c;
    iVar1 = *(int *)(iVar1 + 4);
    *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) | 0x80000;
    uVar2 = *(uint *)(iVar1 + 4);
    uVar3 = 0x40000;
  }
  *(uint *)(iVar1 + 4) = uVar3 | uVar2;
  return (ulonglong)param_4 << 0x20;
}


// ===== 0000ad90 Uart_EnableFunc

/* uart.c */

undefined4 Uart_EnableFunc(int param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar1 = DAT_0000aee8;
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(DAT_0000aee4,DAT_0000aee8,DAT_0000aeec);
  }
  if ((((param_2 != 0) && (param_2 != 1)) && (param_2 != 2)) &&
     (((param_2 != 3 && (param_2 != 5)) && ((param_2 != 6 && (param_2 != 4)))))) {
    DDL_AssertHook(s____UartCts_____enStatus______Uar_0000ae28,uVar1,DAT_0000aef0);
  }
  iVar2 = Uart_GetInstance(param_1);
  if (iVar2 == 0) {
    return 4;
  }
  if (param_2 == 0) {
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 0x20;
  }
  else if (param_2 == 2) {
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 2;
  }
  else if (param_2 < 2) {
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 1;
  }
  else if (param_2 == 4) {
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 4;
  }
  else {
    if (3 < param_2) {
      return 0;
    }
    iVar2 = *(int *)(iVar2 + 4);
    uVar3 = *(uint *)(iVar2 + 0x14);
    uVar4 = 0x10;
  }
  *(uint *)(iVar2 + 0x14) = uVar3 & ~uVar4;
  return 0;
}


// ===== 0000aef4 Uart_IrqHandler

/* uart.c */

void Uart_IrqHandler(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  code *pcVar3;
  
  iVar1 = Uart_GetInstance();
  if (iVar1 != 0) {
    iVar2 = *(int *)(iVar1 + 4);
    if ((*(uint *)(iVar2 + 0x10) >> 2 & 1) == 0) {
      if ((*(uint *)(iVar2 + 0x10) >> 4 & 1) == 0) {
        if ((*(uint *)(iVar2 + 0x10) >> 5 & 1) != 0) {
          Uart_EnableFunc(param_1);
          if (*(code **)(iVar1 + 0x14) != (code *)0x0) {
            (**(code **)(iVar1 + 0x14))();
          }
        }
        if ((*(uint *)(*(int *)(iVar1 + 4) + 0x10) & 1) != 0) {
          Uart_EnableFunc(param_1,1);
          if (*(code **)(iVar1 + 0x10) != (code *)0x0) {
            (**(code **)(iVar1 + 0x10))();
          }
        }
        if ((*(uint *)(*(int *)(iVar1 + 4) + 0x10) >> 1 & 1) == 0) {
          return;
        }
        Uart_EnableFunc(param_1,2);
        pcVar3 = *(code **)(iVar1 + 8);
      }
      else {
        Uart_EnableFunc(param_1,3);
        pcVar3 = *(code **)(iVar1 + 0x18);
      }
    }
    else {
      Uart_EnableFunc(param_1,4);
      pcVar3 = *(code **)(iVar1 + 0xc);
    }
    if (pcVar3 != (code *)0x0) {
      (*pcVar3)();
    }
  }
  return;
}


// ===== 0000af78 Uart_Init

/* uart.c line 872 */

longlong Uart_Init(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  if ((param_1 != 0) && (param_1 != 1)) {
    DDL_AssertHook(s____UARTCH0_____u8Idx_______UARTC_0000b06c,
                   s_D__N8_16_24_Software_Slave_App_P_0000b0a4,0x368);
  }
  iVar2 = Uart_GetInstance(param_1);
  if ((iVar2 == 0) || (param_2 == (char *)0x0)) {
    return CONCAT44(param_4,4);
  }
  Uart_SetMode(param_1,(int)*param_2);
  Uart_SetClkDiv(param_1,param_2[1]);
  if (*(int *)(param_2 + 4) != 0) {
    Uart_SetMultiMode(param_1);
  }
  puVar3 = *(undefined4 **)(param_2 + 8);
  if (puVar3 != (undefined4 *)0x0) {
    *(undefined4 *)(iVar2 + 0xc) = puVar3[1];
    *(undefined4 *)(iVar2 + 0x10) = puVar3[2];
    *(undefined4 *)(iVar2 + 8) = *puVar3;
    *(undefined4 *)(iVar2 + 0x14) = puVar3[3];
    *(undefined4 *)(iVar2 + 0x18) = puVar3[4];
  }
  cVar1 = (char)param_1 + '\x06';
  if (param_2[0xc] == '\x01') {
    if ((param_1 != 0) && (param_1 != 1)) {
      DDL_AssertHook(s____UARTCH0_____u8Idx_______UARTC_0000b06c,
                     s_D__N8_16_24_Software_Slave_App_P_0000b0a4,0x340);
    }
    Uart_Init_frag_0000aa4c((int)cVar1);
    NVIC_SetPriority2((int)cVar1,3);
    if (cVar1 < '\0') goto LAB_0000b060;
    piVar4 = DAT_0000b064;
  }
  else {
    if ((param_1 != 0) && (param_1 != 1)) {
      DDL_AssertHook(s____UARTCH0_____u8Idx_______UARTC_0000b06c,
                     s_D__N8_16_24_Software_Slave_App_P_0000b0a4,0x354);
    }
    Uart_Init_frag_0000aa4c((int)cVar1);
    NVIC_SetPriority2((int)cVar1,3);
    if (cVar1 < '\0') goto LAB_0000b060;
    piVar4 = DAT_0000b068;
  }
  *piVar4 = 1 << ((int)cVar1 & 0x1fU);
LAB_0000b060:
  return (ulonglong)param_4 << 0x20;
}


// ===== 0000b0dc I2c_IrqHandler

/* compiler fragment; callers: IRQ12_Handler,IRQ13_Handler */

undefined4 I2c_IrqHandler(int param_1)

{
  code *pcVar1;
  undefined4 unaff_r7;
  
  if (param_1 == 0) {
    pcVar1 = (code *)*DAT_0000b0f4;
  }
  else {
    pcVar1 = (code *)DAT_0000b0f4[1];
  }
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)();
  }
  return unaff_r7;
}


// ===== 0000b0f8 Vc_IrqHandler

/* voltage comparators VC0/VC1 */

void Vc_IrqHandler(int param_1)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  
  puVar1 = DAT_0000b13c;
  if (param_1 == 0) {
    if ((*DAT_0000b13c & 1) == 0) {
      return;
    }
    if ((code *)*DAT_0000b138 != (code *)0x0) {
      (*(code *)*DAT_0000b138)();
    }
    uVar2 = *puVar1;
    uVar3 = 1;
  }
  else {
    if (param_1 != 1) {
      return;
    }
    if ((*DAT_0000b13c >> 1 & 1) == 0) {
      return;
    }
    if ((code *)DAT_0000b138[1] != (code *)0x0) {
      (*(code *)DAT_0000b138[1])();
    }
    uVar2 = *puVar1;
    uVar3 = 2;
  }
  *puVar1 = uVar2 & ~uVar3;
  return;
}


// ===== 0000b140 Lvd_IrqHandler

undefined4 Lvd_IrqHandler(void)

{
  undefined4 unaff_r7;
  
  *DAT_0000b15c = *DAT_0000b15c & 0xfffffffe;
  if ((code *)*DAT_0000b160 == (code *)0x0) {
    return 0;
  }
  (*(code *)*DAT_0000b160)();
  return unaff_r7;
}


// ===== 0000b164 nop_0000b164

/* compiler fragment; callers: __aeabi_uldivmod */

void nop_0000b164(void)

{
  return;
}


// ===== 0000b166 DDL_AssertHook_frag_0000b166

/* compiler fragment; callers: DDL_AssertHook */

undefined4 DDL_AssertHook_frag_0000b166(void)

{
  undefined4 unaff_r7;
  
  _sys_exit(1);
  return unaff_r7;
}


// ===== 0000b170 frag_0000b170

/* compiler fragment; callers:  */

void frag_0000b170(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x34) = 0;
  *(undefined1 *)(param_1 + 0x3c) = 0;
  *(undefined1 *)(param_1 + 0x3d) = param_2;
  *(undefined1 *)(param_1 + 0x3e) = 0;
  return;
}


// ===== 0000b180 Link_SetMyAddr

/* exact 1.00 from 0x080097d6 */

void Link_SetMyAddr(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x3d) = param_2;
  return;
}


// ===== 0000b186 Link_GetMyAddr

/* fuzzy 1.00 from 0x080097dc */

undefined1 Link_GetMyAddr(int param_1)

{
  return *(undefined1 *)(param_1 + 0x3d);
}


// ===== 0000b18c Link_PutByte

/* fuzzy 0.90 from 0x080097e2 */

undefined1 * Link_PutByte(undefined4 param_1,int param_2,undefined1 *param_3)

{
  undefined1 *puVar1;
  
  *param_3 = (char)param_2;
  puVar1 = param_3 + 1;
  if (param_2 == 0xaa) {
    *puVar1 = 0xaa;
    puVar1 = param_3 + 2;
  }
  return puVar1;
}


// ===== 0000b19a Link_EncodeFrame

undefined8 Link_EncodeFrame(undefined4 param_1,char *param_2,undefined1 *param_3)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  char cVar5;
  
  cVar5 = *param_2;
  bVar1 = param_2[1];
  *param_3 = 0xaa;
  uVar2 = Link_PutByte(param_1,bVar1 & 0xf | cVar5 << 4,param_3 + 1);
  uVar2 = Link_PutByte(param_1,param_2[2],uVar2);
  cVar5 = (bVar1 & 0xf | cVar5 << 4) + param_2[2];
  for (uVar4 = 0; uVar4 < (byte)param_2[2]; uVar4 = uVar4 + 1) {
    cVar5 = cVar5 + param_2[uVar4 + 4];
    uVar2 = Link_PutByte(param_1,param_2[uVar4 + 4],uVar2);
  }
  iVar3 = Link_PutByte(param_1,cVar5,uVar2);
  return CONCAT44(param_3,iVar3 - (int)param_3);
}


// ===== 0000b1f8 Link_ParseByte

/* fuzzy 0.73 from 0x08009860 */

undefined8 Link_ParseByte(undefined1 *param_1,uint param_2)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  undefined1 *local_18;
  
  local_18 = (undefined1 *)0x0;
  pbVar3 = param_1 + 0x34;
  if (param_2 == 0xaa) {
    iVar4 = (byte)param_1[0x3e] + 1;
    param_1[0x3e] = (char)iVar4;
    if (iVar4 * -0x80000000 < 0) {
      return 0;
    }
  }
  else {
    if ((int)((uint)(byte)param_1[0x3e] << 0x1f) < 0) {
      *pbVar3 = 1;
    }
    param_1[0x3e] = 0;
  }
  bVar2 = *pbVar3;
  if (bVar2 == 0) goto LAB_0000b288;
  cVar1 = (char)param_2;
  if (bVar2 == 2) {
    *(undefined4 *)(param_1 + 0x38) = 0;
    param_1[2] = cVar1;
    param_1[0x3c] = param_1[0x3c] + cVar1;
    bVar2 = 3;
    goto LAB_0000b282;
  }
  if (bVar2 < 2) {
    uVar5 = param_2 & 0xf;
    if ((uVar5 == (byte)param_1[0x3d]) || (uVar5 == 0)) {
      *pbVar3 = 2;
      param_1[1] = (char)uVar5;
      *param_1 = (char)(param_2 >> 4);
      param_1[0x3c] = cVar1;
      goto LAB_0000b288;
    }
  }
  else if (bVar2 == 4) {
    if (param_2 == (byte)param_1[0x3c]) {
      bVar2 = 5;
      goto LAB_0000b282;
    }
  }
  else if (bVar2 < 4) {
    param_1[*(int *)(param_1 + 0x38) + 4] = cVar1;
    param_1[0x3c] = param_1[0x3c] + cVar1;
    iVar4 = *(int *)(param_1 + 0x38);
    *(uint *)(param_1 + 0x38) = iVar4 + 1U;
    if (iVar4 + 1U < (uint)(byte)param_1[2]) goto LAB_0000b288;
    bVar2 = 4;
LAB_0000b282:
    *pbVar3 = bVar2;
    goto LAB_0000b288;
  }
  *pbVar3 = 0;
LAB_0000b288:
  if (*pbVar3 == 5) {
    *pbVar3 = 0;
    local_18 = param_1;
  }
  return CONCAT44(local_18,local_18);
}


// ===== 0000b298 frag_0000b298

/* compiler fragment; callers:  */

undefined4 frag_0000b298(void)

{
  undefined4 unaff_r7;
  
  frag_0000b170(DAT_0000b2f4,0);
  return unaff_r7;
}


// ===== 0000b2a4 HostLink_HandleFrame_frag_0000b2a4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* compiler fragment; callers: HostLink_HandleFrame */

uint HostLink_HandleFrame_frag_0000b2a4(void)

{
  uint uVar1;
  
  if ((((_Reserved1 & 3) != 0) || ((int)_Reserved1 < 0)) ||
     (uVar1 = _Reserved1, DAT_0000b2f8 <= (int)_Reserved1)) {
    uVar1 = 0;
  }
  return uVar1;
}


// ===== 0000b2ba HostLink_Send

/* exact 1.00 from 0x08009392 */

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


// ===== 0000b2e0 Boot_EnterBootloader

/* fuzzy 0.76 from 0x080093e6 */

void Boot_EnterBootloader(void)

{
  disableIRQinterrupts();
  DataSynchronizationBarrier(0xf);
  *DAT_0000b300 = DAT_0000b2fc;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


// ===== 0000b304 HostLink_HandleFrame

/* fuzzy 0.83 from 0x080093f6 */

undefined4 HostLink_HandleFrame(undefined1 *param_1)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  char *pcVar5;
  undefined2 *puVar6;
  char cVar7;
  undefined1 uVar8;
  undefined2 uVar9;
  uint uVar10;
  int iVar11;
  undefined1 *puVar12;
  
  puVar3 = DAT_0000b62c;
  cVar7 = param_1[4];
  puVar12 = DAT_0000b62c + 0x21;
  DAT_0000b62c[0x34] = cVar7;
  puVar4 = DAT_0000b630;
  uVar8 = 0;
  if (cVar7 == '\0') {
    puVar3[4] = 1;
    puVar3[5] = 1;
    puVar3[2] = 2;
    goto LAB_0000b650;
  }
  if (cVar7 == -0x54) {
    *DAT_0000b630 = param_1[5];
    puVar4[1] = param_1[6];
    puVar4[2] = param_1[7];
    puVar4[3] = param_1[8];
    puVar4[4] = param_1[9];
    puVar4[5] = param_1[10];
    *(short *)(puVar4 + 8) = (short)DAT_0000b69c;
    uVar9 = Calib_Checksum();
    *DAT_0000b6b4 = uVar9;
    SelfTest_frag_0000655e();
    iVar11 = SelfTest_frag_0000656a();
    if (iVar11 == 0) {
      puVar3[5] = 0xff;
    }
    else {
      puVar3[5] = 0;
    }
    puVar3[4] = 0xad;
    puVar3[2] = 2;
    goto LAB_0000b650;
  }
  if (cVar7 == -0x30) {
    Gpio_WriteOutputIO(0,7,0);
    Link_SetMyAddr(DAT_0000b698,0);
    return 0;
  }
  if (cVar7 == -0x2e) {
    iVar11 = HostLink_HandleFrame_frag_00008db6(0,0xc);
    if (iVar11 == 0) {
      return 0;
    }
    iVar11 = Link_GetMyAddr(DAT_0000b698);
    if (iVar11 != 0) {
      return 0;
    }
    Link_SetMyAddr(DAT_0000b698,param_1[5]);
    iVar11 = HostLink_HandleFrame_frag_0000b2a4();
    puVar3[4] = 0xd3;
    puVar3[5] = 1;
    puVar3[6] = 0x4e;
    puVar3[7] = 0x4e;
    puVar3[8] = 0x58;
    puVar3[9] = 0x53;
    puVar3[10] = 0x4c;
    puVar3[0xb] = 0x41;
    puVar3[0xc] = 0x56;
    puVar3[0xd] = 0x45;
    puVar3[0xe] = 0x50;
    puVar3[0xf] = *(undefined1 *)(iVar11 + 0xc);
    puVar3[0x10] = *(undefined1 *)(iVar11 + 0xd);
    puVar3[0x11] = *(undefined1 *)(iVar11 + 0xe);
    puVar3[0x12] = *(undefined1 *)(iVar11 + 0xf);
    puVar3[0x13] = *(undefined1 *)(iVar11 + 0x10);
    puVar3[0x14] = *(undefined1 *)(iVar11 + 0x11);
    puVar3[0x15] = *(undefined1 *)(iVar11 + 0x12);
    puVar3[0x16] = *(undefined1 *)(iVar11 + 0x13);
    puVar3[0x17] = 1;
    puVar3[0x18] = 2;
    puVar3[0x19] = 0;
    puVar3[0x1a] = 7;
    puVar3[0x1b] = 0;
    if (*(ushort *)(puVar4 + 10) == DAT_0000b69c) {
      puVar3[0x1c] = 0;
    }
    else {
      puVar3[0x1c] = 0xff;
    }
    puVar3[0x1d] = *puVar4;
    puVar3[0x1e] = puVar4[1];
    puVar3[0x1f] = puVar4[2];
    puVar3[0x20] = puVar4[3];
    *puVar12 = puVar4[4];
    puVar3[0x22] = puVar4[5];
LAB_0000b49e:
    cVar7 = '\x1f';
  }
  else {
    if (cVar7 == -0x2c) {
      uVar10 = Link_GetMyAddr(DAT_0000b698);
      pcVar5 = DAT_0000b6a0;
      if (uVar10 != (byte)param_1[1]) {
        return 0;
      }
      uVar1 = param_1[5];
      *DAT_0000b6a0 = param_1[8];
      pcVar5[1] = param_1[9];
      bVar2 = param_1[0xb];
      *(ushort *)(pcVar5 + 4) = (ushort)bVar2;
      *(ushort *)(pcVar5 + 4) = CONCAT11(bVar2,param_1[10]);
      bVar2 = param_1[7];
      *(ushort *)(pcVar5 + 2) = (ushort)bVar2;
      *(ushort *)(pcVar5 + 2) = CONCAT11(bVar2,param_1[6]);
      iVar11 = DAT_0000b6a4;
      if ((((*(char *)(DAT_0000b6a4 + 2) != *pcVar5) || (*(char *)(DAT_0000b6a4 + 3) != pcVar5[1]))
          || ((int)*(short *)(DAT_0000b6a4 + 0x26) != (uint)*(ushort *)(pcVar5 + 4))) ||
         (*(short *)(DAT_0000b6a4 + 0x24) != *(short *)(pcVar5 + 2))) {
        Settings_Load();
        *(char *)(iVar11 + 2) = *pcVar5;
        *(char *)(iVar11 + 3) = pcVar5[1];
        *(undefined2 *)(iVar11 + 0x26) = *(undefined2 *)(pcVar5 + 4);
        *(undefined2 *)(iVar11 + 0x24) = *(undefined2 *)(pcVar5 + 2);
        *(short *)(iVar11 + 0x28) = (short)DAT_0000b6a8;
        uVar9 = Settings_Checksum();
        *(undefined2 *)(iVar11 + 0x2a) = uVar9;
        Settings_frag_00006638();
      }
      puVar6 = DAT_0000b6ac;
      if (*pcVar5 == '\x05') {
        iVar11 = SelfTest_IsBusy();
        if (iVar11 == 0) {
          if (*(char *)(puVar6 + 2) == '\0') {
            SelfTest_Request();
            uVar8 = 1;
          }
          else {
            uVar8 = 0xff;
          }
        }
        else {
          uVar8 = SelfTest_Result();
        }
      }
      else {
        iVar11 = SelfTest_IsBusy();
        if (iVar11 != 0) {
          SelfTest_Cancel();
        }
      }
      *puVar3 = param_1[1];
      puVar3[1] = *param_1;
      puVar3[4] = 0xd5;
      iVar11 = Channel_FillStatus(puVar3 + 5,uVar1);
      uVar10 = iVar11 + 1U & 0xff;
      puVar3[uVar10 + 4] = uVar8;
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = *(undefined1 *)(puVar6 + 2);
      uVar9 = *puVar6;
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = (char)uVar9;
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = (char)((ushort)uVar9 >> 8);
      uVar9 = puVar6[1];
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = (char)uVar9;
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = (char)((ushort)uVar9 >> 8);
    }
    else {
      if (cVar7 == -0x20) {
        iVar11 = HostLink_HandleFrame_frag_0000b2a4();
        puVar3[4] = 0xe1;
        puVar3[5] = 0x4e;
        puVar3[6] = 0x58;
        puVar3[7] = 0x53;
        puVar3[8] = 0x4c;
        puVar3[9] = 0x41;
        puVar3[10] = 0x56;
        puVar3[0xb] = 0x45;
        puVar3[0xc] = 0x50;
        puVar3[0xd] = *(undefined1 *)(iVar11 + 0xc);
        puVar3[0xe] = *(undefined1 *)(iVar11 + 0xd);
        puVar3[0xf] = *(undefined1 *)(iVar11 + 0xe);
        puVar3[0x10] = *(undefined1 *)(iVar11 + 0xf);
        puVar3[0x11] = *(undefined1 *)(iVar11 + 0x10);
        puVar3[0x12] = *(undefined1 *)(iVar11 + 0x11);
        puVar3[0x13] = *(undefined1 *)(iVar11 + 0x12);
        puVar3[0x14] = *(undefined1 *)(iVar11 + 0x13);
        puVar3[0x15] = 1;
        puVar3[0x16] = 2;
        puVar3[0x17] = 0;
        puVar3[0x18] = 7;
        puVar3[0x19] = 0x4e;
        puVar3[0x1a] = 0x58;
        puVar3[0x1b] = 0x53;
        puVar3[0x1c] = 0x4c;
        puVar3[0x1d] = 0x41;
        puVar3[0x1e] = 0x56;
        puVar3[0x1f] = 0x45;
        puVar3[0x20] = 0x50;
        *puVar12 = 0;
        puVar3[0x22] = 0;
        goto LAB_0000b49e;
      }
      if (cVar7 == -0x10) {
        Safety_AllOff();
        do {
        } while (*DAT_0000b6b0 < *DAT_0000b6b0 + 100);
        Boot_EnterBootloader();
        return 0;
      }
      if (cVar7 != -2) {
        return 0;
      }
      puVar3[4] = 0xff;
      uVar10 = SelfTest_Command(param_1[5],puVar3 + 5);
    }
    cVar7 = (char)uVar10 + '\x01';
  }
  puVar3[2] = cVar7;
LAB_0000b650:
  puVar3[1] = *param_1;
  uVar8 = Link_GetMyAddr(DAT_0000b698);
  *puVar3 = uVar8;
  uVar8 = Link_EncodeFrame(DAT_0000b698,puVar3,puVar3 + 0x38);
  HostLink_Send(puVar3 + 0x38,uVar8);
  if (puVar3[0x34] == -0x2e) {
    do {
    } while (*DAT_0000b6b0 < *DAT_0000b6b0 + 0x32);
    Gpio_WriteOutputIO(0,7,1);
  }
  return 1;
}


// ===== 0000b6b8 _sys_exit

/* exact 1.00 from 0x0800a030 */

void _sys_exit(void)

{
  do {
    software_bkpt(0xab);
  } while( true );
}


// ===== 0000b90c __scatterload_zeroinit

/* Keil */

void __scatterload_zeroinit(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int unaff_r9;
  
  while( true ) {
    uVar2 = *param_1;
    if (uVar2 == 0) break;
    puVar3 = (undefined4 *)param_1[1];
    param_1 = param_1 + 2;
    if (((uint)puVar3 & 1) != 0) {
      puVar3 = (undefined4 *)((int)puVar3 + unaff_r9 + -1);
    }
    do {
      puVar4 = puVar3;
      uVar1 = uVar2;
      *puVar4 = 0;
      puVar3 = puVar4 + 1;
      uVar2 = uVar1 - 4;
    } while (3 < uVar2);
    if ((int)(uVar1 << 0x1e) < 0) {
      *(undefined2 *)puVar3 = 0;
      puVar3 = (undefined4 *)((int)puVar4 + 6);
    }
    if ((uVar2 & 1) != 0) {
      *(undefined1 *)puVar3 = 0;
    }
  }
  return;
}


// ===== 0000b948 __decompress

/* fuzzy 0.89 from 0x08009f28 */

int * __decompress(int *param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  int unaff_r9;
  
  pcVar2 = (char *)((int)param_1 + *param_1);
  pcVar3 = pcVar2 + ((uint)param_1[1] >> 1);
  pcVar4 = (char *)param_1[2];
  if (param_1[1] << 0x1f < 0) {
    pcVar4 = pcVar4 + unaff_r9;
  }
LAB_0000b95e:
  do {
    if (pcVar2 == pcVar3) {
      return param_1 + 3;
    }
    iVar5 = (int)*pcVar2;
    pcVar2 = pcVar2 + 1;
    do {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      while( true ) {
        *pcVar4 = cVar1;
        pcVar4 = pcVar4 + 1;
        if (-1 < iVar5) break;
        iVar5 = iVar5 + 1;
        if (iVar5 == 0) goto LAB_0000b95e;
      }
      iVar5 = iVar5 + -1;
    } while (-1 < iVar5);
  } while( true );
}


// ===== 0000b984 Reset_Handler

void Reset_Handler(void)

{
  int iVar1;
  
  iVar1 = DAT_0000b9a0;
  if (DAT_0000b99c < 0xb98c) {
    iVar1 = DAT_0000b9a0 + DAT_0000b99c;
  }
  *DAT_0000b9a4 = iVar1;
  (*DAT_0000b9a8)();
                    /* WARNING: Could not recover jumptable at 0x0000b998. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_0000b9ac)();
  return;
}


// ===== 0000b9b0 __scatterload

/* exact 1.00 from 0x08009f60 */

void __scatterload(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)((int)&DAT_0000b9d4 + DAT_0000b9d4);
  for (piVar1 = (int *)((int)&DAT_0000b9d0 + DAT_0000b9d0); piVar1 != piVar2;
      piVar1 = (int *)(*(code *)((int)piVar1 + *piVar1))(piVar1 + 1)) {
  }
  return;
}


// ===== 0000ba50 __rt_entry

/* exact 1.00 from 0x0800a000 */

undefined4 __rt_entry(void)

{
  int iVar1;
  
  iVar1 = __rt_lib_init();
  if (iVar1 != 0) {
    __scatterload();
  }
  main(0);
  __rt_entry_frag_0000ba6e();
  return 1;
}


// ===== 0000ba6a __rt_lib_init

/* callgraph 1.00 from 0x0800a01a */

undefined4 __rt_lib_init(void)

{
  return 1;
}


// ===== 0000ba6e __rt_entry_frag_0000ba6e

/* compiler fragment; callers: __rt_entry */

undefined4 __rt_entry_frag_0000ba6e(void)

{
  undefined4 unaff_r7;
  
  frag_0000ba78();
  return unaff_r7;
}


// ===== 0000ba78 frag_0000ba78

/* compiler fragment; callers:  */

void frag_0000ba78(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}


