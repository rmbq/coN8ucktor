/*
 * generated/board/board_gpio.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08005e4c .. 0x080062f4
 */
#include "ghidra_types.h"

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

