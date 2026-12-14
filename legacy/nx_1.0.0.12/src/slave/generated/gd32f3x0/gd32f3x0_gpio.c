/*
 * generated/gd32f3x0/gd32f3x0_gpio.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08006c98 .. 0x08006d9c
 */
#include "ghidra_types.h"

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

