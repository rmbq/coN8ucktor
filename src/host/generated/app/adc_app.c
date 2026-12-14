/*
 * generated/app/adc_app.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08023220 .. 0x08023604
 */
#include "ghidra_types.h"

// ===== 080232a0 Adc_GpioInit

/* ADC clock PCLK2/8, analog pins */

undefined4 Adc_GpioInit(void)

{
  undefined4 unaff_r7;
  undefined1 auStack_88 [128];
  
  RCC_APB2PeriphClockCmd(1);
  RCC_APB2PeriphClockCmd(4,1);
  RCC_APB2PeriphClockCmd(8,1);
  RCC_APB2PeriphClockCmd(0x10,1);
  RCC_ADCCLKConfig(0xc000);
  GPIO_PinRemapConfig(DAT_080235d0,1);
  GPIO_Init(DAT_080235d4,auStack_88 + 0x80);
  GPIO_Init(DAT_080235d8,auStack_88 + 0x80);
  return CONCAT22((ushort)((uint)unaff_r7 >> 0x10) & 0xff,3);
}

// ===== 080232fc Adc_TriggerTimInit

/* TIM8 time base, TRGO = update */

undefined8 Adc_TriggerTimInit(void)

{
  undefined4 uVar1;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  undefined1 local_10;
  
  RCC_APB2PeriphClockCmd(0x2000,1);
  uVar1 = DAT_080235dc;
  local_14 = 47999;
  local_18 = 1;
  local_12 = 0;
  local_16 = 0;
  local_10 = 0;
  TIM_TimeBaseInit(DAT_080235dc,&local_18);
  TIM_SelectOutputTrigger(uVar1,0x20);
  TIM_Cmd(uVar1,1);
  return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
}

// ===== 08023506 DMA1_Channel1_IRQHandler

/* ADC DMA complete -> queue to ADC_Task */

int DMA1_Channel1_IRQHandler(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int local_18;
  int local_14 [2];
  
  iVar5 = *DAT_080235f8;
  DMA_ClearFlag(1);
  iVar1 = DAT_080235f0;
  if (iVar5 << 0x1d < 0) {
    iVar5 = DAT_080235e8;
  }
  else {
    iVar5 = iVar5 << 0x1e;
    if (-1 < iVar5) {
      return iVar5;
    }
    iVar5 = DAT_080235fc;
  }
  local_18 = 0;
  uVar2 = *(int *)(DAT_080235f0 + 0x54) + 1;
  *(uint *)(DAT_080235f0 + 0x54) = uVar2;
  for (uVar3 = 0; uVar3 < 7; uVar3 = uVar3 + 1) {
    iVar4 = iVar1 + uVar3 * 4;
    *(uint *)(iVar4 + 0x38) = (uint)*(ushort *)(iVar5 + uVar3 * 2) + *(int *)(iVar4 + 0x38);
  }
  if (9 < uVar2) {
    *(uint *)(iVar1 + 0x20) = uVar2;
    for (uVar3 = 0; uVar3 < 7; uVar3 = uVar3 + 1) {
      iVar5 = iVar1 + uVar3 * 4;
      *(uint *)(iVar5 + 4) = *(uint *)(iVar5 + 0x38) / uVar2;
      *(undefined4 *)(iVar5 + 0x38) = 0;
    }
    local_14[0] = iVar1 + 4;
    xQueueGenericSendFromISR(*(undefined4 *)(iVar1 + 0x34),local_14,&local_18,0);
    *(undefined4 *)(iVar1 + 0x54) = 0;
  }
  if (local_18 != 0) {
    *DAT_080235f4 = 0x10000000;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  return local_18;
}

// ===== 0802352c Adc_QueueCreate

/* static queue, 2 items of 4 bytes */

longlong Adc_QueueCreate(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uStack_c;
  
  iVar1 = DAT_080235f0;
  uVar2 = xQueueGenericCreateStatic(2,4,DAT_080235f0 + 0xa8,DAT_080235f0 + 0x58);
  *(undefined4 *)(iVar1 + 0x34) = uVar2;
  return (ulonglong)uStack_c << 0x20;
}

// ===== 0802354a ADC_DMA_Init

/* ADC1 + DMA1 channel 1 setup */

void ADC_DMA_Init(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 local_50;
  undefined1 local_4f;
  undefined1 local_4e;
  undefined1 local_4d;
  undefined4 local_4c;
  undefined1 local_48;
  undefined1 local_47;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  Adc_QueueCreate();
  Adc_GpioInit();
  RCC_AHBPeriphClockCmd(1);
  RCC_APB2PeriphClockCmd(0x200,1);
  uVar1 = DAT_080235e0;
  DMA_DeInit(DAT_080235e0);
  local_38 = DAT_080235e4;
  local_34 = DAT_080235e8;
  local_30 = 0;
  local_2c = 0xe;
  local_28 = 0;
  local_24 = 0x80;
  local_20 = 0x100;
  local_1c = 0x400;
  local_18 = 0x20;
  local_14 = 0x2000;
  local_10 = 0;
  DMA_Init(uVar1,&local_38);
  uVar2 = DAT_080235ec;
  local_4c = 0;
  local_48 = 1;
  local_47 = 0;
  local_44 = 0xc0000;
  local_40 = 0;
  local_3c = 7;
  ADC_Init(DAT_080235ec,&local_4c);
  ADC_RegularChannelConfig(uVar2,0,1,7);
  ADC_RegularChannelConfig(uVar2,4,2,7);
  ADC_RegularChannelConfig(uVar2,5,3,7);
  ADC_RegularChannelConfig(uVar2,10,4,7);
  ADC_RegularChannelConfig(uVar2,0xb,5,7);
  ADC_RegularChannelConfig(uVar2,0x10,6,7);
  ADC_RegularChannelConfig(uVar2,0x11,7);
  ADC_TempSensorVrefintCmd(1);
  ADC_DMACmd(uVar2,1);
  ADC_ExternalTrigConvCmd(uVar2,1);
  ADC_Cmd(uVar2,1);
  ADC_ResetCalibration(uVar2);
  do {
    iVar3 = ADC_GetResetCalibrationStatus(uVar2);
  } while (iVar3 != 0);
  ADC_StartCalibration(uVar2);
  do {
    iVar3 = ADC_GetCalibrationStatus(uVar2);
  } while (iVar3 != 0);
  Adc_TriggerTimInit();
  DMA_ClearFlag(1);
  DMA_ITConfig(uVar1,6,1);
  local_50 = 0xb;
  local_4f = 0xf;
  local_4e = 0;
  local_4d = 1;
  NVIC_Init(&local_50);
  DMA_Cmd(uVar1,1);
  return;
}

// ===== 0802355a ADC_Task

/* FreeRTOS task "ADC Task" */

void ADC_Task(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_18;
  uint local_14;
  
  pcVar1 = DAT_080235f0;
  do {
    do {
      iVar2 = xQueueReceive(*(undefined4 *)(pcVar1 + 0x34),&local_30,0xffffffff,0);
    } while (iVar2 != 1);
    __aeabi_memcpy4(&local_2c,local_30,0x20);
    if (local_14 != 0) {
      *(uint *)(pcVar1 + 0x30) = DAT_08023600 / local_14;
    }
    *pcVar1 = (char)((0x3778 - ((uint)(local_18 * 33000) >> 0xc)) / 0x2b) + '\x19';
    *(uint *)(pcVar1 + 0x24) = (uint)(*(int *)(pcVar1 + 0x30) * local_2c * 0x2b) / 10 >> 0xc;
    *(uint *)(pcVar1 + 0x28) = (uint)(*(int *)(pcVar1 + 0x30) * local_28) >> 0xc;
    *(uint *)(pcVar1 + 0x2c) = (uint)(*(int *)(pcVar1 + 0x30) * local_24) >> 0xc;
  } while( true );
}

