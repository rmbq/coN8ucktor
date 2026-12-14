/*
 * app/adc.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00020bf8 Filter_Get

/* exact 1.00 from 0x08019cf8 */

int Filter_Get(int *param_1)

{
  return *param_1 >> (uint)*(byte *)(param_1 + 3);
}

// ===== 00020c04 Filter_Update

/* fuzzy 0.91 from 0x08019d04 */

void Filter_Update(int *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = Filter_Get();
  uVar2 = param_2 - iVar1;
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  iVar3 = param_2 << (sbyte)param_1[3];
  iVar1 = iVar3;
  if (uVar2 <= (uint)param_1[1]) {
    iVar1 = param_2 + (*param_1 - (*param_1 >> (sbyte)param_1[3]));
  }
  param_1[2] = iVar3;
  *param_1 = iVar1;
  return;
}

// ===== 00020c32 Filter_Reset

/* fuzzy 1.00 from 0x08019d34 */

void Filter_Reset(undefined4 *param_1)

{
  *param_1 = param_1[2];
  return;
}

// ===== 00025f2a Adc_HwInit

/* ADC1 channels and analog pin */

void Adc_HwInit(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 local_30 [2];
  undefined1 local_28;
  undefined1 local_27;
  undefined2 local_26;
  undefined4 local_20;
  uint local_1c;
  undefined4 local_18;
  uint local_14;
  int local_10;
  
  local_20 = 0;
  local_1c = 0;
  __aeabi_memclr(local_30,5);
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  __aeabi_memclr(&local_28,6);
  local_30[0] = 0;
  PWC_Fcg3PeriphClockCmd(1,1);
  uVar1 = DAT_000262a8;
  ADC_Init(DAT_000262a8,local_30);
  ADC_fn_L1849(uVar1,1,3);
  local_20 = CONCAT31(local_20._1_3_,2);
  local_1c = local_1c & 0xffffff00;
  PORT_Init(0,8,&local_20);
  iVar2 = DAT_000262ac;
  local_18 = 1;
  local_14 = local_14 & 0xffffff00;
  local_10 = DAT_000262ac + 0x18;
  ADC_ConfigChannel(uVar1,&local_18);
  ADC_StartConvert(uVar1,4);
  ADC_fn_L899(uVar1,1);
  Adc_frag_0002611e();
  local_28 = 0;
  local_27 = 1;
  local_26 = 0x42;
  ADC_AddAdcChannel(uVar1,&local_28);
  ADC_ChannelCmd(uVar1,0,1);
  *(undefined2 *)(iVar2 + 6) = 0;
  return;
}

// ===== 00025fde Adc_DmaIrqHandler

/* WARNING: Removing unreachable block (ram,0x00026020) */
/* accumulate 4 blocks, post to ADC queue */

undefined4 Adc_DmaIrqHandler(void)

{
  short *psVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 auStack_88 [128];
  
  *DAT_000262b0 = *DAT_000262b0 | 0x80000;
  iVar2 = DAT_000262ac;
  uVar3 = *(short *)(DAT_000262ac + 2) + *(short *)(DAT_000262ac + 6);
  psVar1 = (short *)(DAT_000262ac + 8);
  *(ushort *)(DAT_000262ac + 6) = uVar3;
  uVar4 = *psVar1 + 1;
  if (3 < uVar4) {
    *(ushort *)(iVar2 + 4) = uVar3 >> 2;
    uVar4 = 0;
    *(undefined2 *)(iVar2 + 6) = 0;
  }
  *(ushort *)(iVar2 + 8) = uVar4;
  if (*(short *)(iVar2 + 8) == 0) {
    xQueueGenericSendFromISR(*(undefined4 *)(iVar2 + 0xc),auStack_88 + 0x80);
  }
  return 0;
}

// ===== 00026032 Adc_DmaInit

/* DMA channel 3, 0x1C0 transfers, interrupt */

void Adc_DmaInit(void)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined2 local_40;
  short local_3e;
  undefined4 local_3c;
  undefined2 local_38;
  undefined2 local_36;
  undefined4 local_34;
  undefined4 local_30;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined4 local_28;
  undefined4 local_24;
  undefined2 local_20;
  undefined4 local_1c;
  undefined2 local_18;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 local_11;
  undefined2 local_10;
  undefined1 local_e;
  undefined1 local_d;
  undefined1 local_b;
  
  __aeabi_memclr(&local_38,0x30);
  uVar1 = DAT_000262c0;
  local_38 = 1;
  local_36 = 0;
  local_34 = DAT_000262bc;
  local_30 = DAT_000262b8;
  local_2a = 1;
  local_2c = 1;
  local_28 = 0;
  local_20 = 0;
  local_24 = 0;
  local_18 = 0;
  local_1c = 0;
  local_14 = 1;
  local_13 = 1;
  local_12 = 1;
  local_11 = 1;
  local_10 = 0;
  local_e = 1;
  local_d = 0;
  local_b = 1;
  PWC_Fcg0PeriphClockCmd(0x8000);
  DMA_InitChannel(uVar1,3,&local_38);
  DMA_fn_26ffc(uVar1,1);
  DMA_SetSrcAddress(uVar1,3,1);
  DMA_ChannelCmd(uVar1,3,2);
  Adc_frag_0002611e();
  DMA_SetTransferCnt(uVar1,3,0x1c0);
  local_40 = 0x2f;
  local_3e = 0xf;
  local_3c = DAT_000262c4;
  enIrqRegistration(&local_40);
  uVar2 = (uint)local_3e;
  if ((int)uVar2 < 0) {
    *(undefined1 *)((uVar2 & 0xf) + DAT_000262cc + -4) = 0x70;
  }
  else {
    *(undefined1 *)(DAT_000262c8 + uVar2) = 0x70;
  }
  uVar2 = (uint)local_3e;
  iVar3 = 1 << (uVar2 & 0x1f);
  if (-1 < (int)uVar2) {
    *(int *)(DAT_000262d0 + (uVar2 >> 5) * 4) = iVar3;
    *(int *)(DAT_000262d4 + (uVar2 >> 5) * 4) = iVar3;
  }
  return;
}

// ===== 0002611e Adc_frag_0002611e

/* compiler fragment */

void Adc_frag_0002611e(void)

{
  PWC_Fcg0PeriphClockCmd(0x20000,1);
  return;
}

// ===== 00026128 Adc_TimerStart

undefined4 Adc_TimerStart(undefined4 param_1)

{
  byte *pbVar1;
  byte *pbVar2;
  undefined4 unaff_r7;
  char cVar3;
  
  TIMER0_BaseInit(DAT_000262d8,0,param_1);
  pbVar1 = DAT_000262dc;
  cVar3 = DAT_000262dc == (byte *)0x0;
  if ((bool)cVar3) {
    return 4;
  }
  pbVar2 = (byte *)lit_0002b43a(DAT_000262dc,unaff_r7);
  if (cVar3 == '\0') {
    cVar3 = pbVar1 == DAT_0002b640;
    pbVar2 = DAT_0002b640;
  }
  if (cVar3 == '\0') {
    assert_0002b3cc(pbVar2,0x51d);
  }
  *pbVar1 = *pbVar1 | 1;
  return 0;
}

// ===== 0002613e Adc_Init

/* queue, Timer0 trigger, DMA */

void Adc_Init(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_30;
  short local_2c;
  undefined1 auStack_28 [16];
  uint local_18;
  
  iVar1 = DAT_000262ac;
  local_30 = 3;
  uVar2 = xQueueGenericCreateStatic(1,0,0,DAT_000262ac + 0x1c);
  *(undefined4 *)(iVar1 + 0xc) = uVar2;
  Adc_HwInit();
  __aeabi_memclr(&local_30,6);
  CLK_GetClockFreq(auStack_28);
  PWC_Fcg2PeriphClockCmd(2,1);
  uVar2 = DAT_000262d8;
  local_30._2_2_ = (ushort)((uint)local_30 >> 0x10) & 0xff;
  local_30 = (uint)local_30._2_2_ << 0x10;
  local_30 = CONCAT31(local_30._1_3_,4);
  local_2c = (short)(local_18 / 0x1900) + -1;
  TIMER0_Cmd(DAT_000262d8,0,&local_30);
  TIMER0_BaseInit(uVar2,0,0);
  Adc_DmaInit();
  Adc_TimerStart(1);
  return;
}

