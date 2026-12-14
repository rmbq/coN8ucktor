/*
 * adc/adc.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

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

// ===== 000054bc Adc_frag_000054bc

/* compiler fragment; callers:
   Adc_ChannelDischargeCurrent,Adc_Process,Filter_Update,PowerHw_ChannelStateMachine */

int Adc_frag_000054bc(int *param_1)

{
  return *param_1 >> (sbyte)param_1[3];
}

// ===== 000054fc Adc_frag_000054fc

/* compiler fragment; callers: Adc_ChannelCurrent,Adc_ChannelVoltage */

undefined4 Adc_frag_000054fc(undefined4 *param_1)

{
  return *param_1;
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

