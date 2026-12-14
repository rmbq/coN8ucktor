/*
 * generated/adc/adc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x080058f8 .. 0x08005bc0
 */
#include "ghidra_types.h"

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

