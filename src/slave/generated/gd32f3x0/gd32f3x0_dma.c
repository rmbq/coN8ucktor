/*
 * generated/gd32f3x0/gd32f3x0_dma.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x080075e0 .. 0x08007744
 */
#include "ghidra_types.h"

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

