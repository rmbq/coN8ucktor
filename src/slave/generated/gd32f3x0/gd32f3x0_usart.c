/*
 * generated/gd32f3x0/gd32f3x0_usart.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08009aa4 .. 0x08009b90
 */
#include "ghidra_types.h"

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

