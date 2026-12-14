/*
 * generated/app/host_uart.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08009b90 .. 0x08009c28
 */
#include "ghidra_types.h"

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

