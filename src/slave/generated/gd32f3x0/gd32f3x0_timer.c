/*
 * generated/gd32f3x0/gd32f3x0_timer.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08006d9c .. 0x08007254
 */
#include "ghidra_types.h"

// ===== 08006d9c timer_deinit

void timer_deinit(int param_1)

{
  uint uVar1;
  uint *puVar2;
  
  if (param_1 == 0x40000000) {
    rcu_periph_reset_enable(0x400);
    uVar1 = 0x400;
  }
  else if (param_1 == DAT_08007234) {
    rcu_periph_reset_enable(0x401);
    uVar1 = 0x401;
  }
  else if (param_1 == DAT_08007238) {
    rcu_periph_reset_enable(0x404);
    uVar1 = 0x404;
  }
  else if (param_1 == DAT_0800723c) {
    rcu_periph_reset_enable(0x408);
    uVar1 = 0x408;
  }
  else if (param_1 == DAT_08007240) {
    rcu_periph_reset_enable(0x30b);
    uVar1 = 0x30b;
  }
  else if (param_1 == DAT_08007244) {
    rcu_periph_reset_enable(0x310);
    uVar1 = 0x310;
  }
  else if (param_1 == DAT_08007248) {
    rcu_periph_reset_enable(0x311);
    uVar1 = 0x311;
  }
  else {
    if (param_1 != DAT_0800724c) {
      return;
    }
    rcu_periph_reset_enable(0x312);
    uVar1 = 0x312;
  }
  puVar2 = (uint *)((int)&DAT_40021000 + (uVar1 >> 6));
  *puVar2 = *puVar2 & ~(1 << (uVar1 & 0x1f));
  return;
}

// ===== 08006e7e timer_init

void timer_init(uint *param_1,ushort *param_2)

{
  uint *puVar1;
  
  param_1[10] = (uint)*param_2;
  puVar1 = DAT_08007240;
  if (((param_1 == DAT_08007240) || (param_1 == (uint *)&DAT_40000000)) || (param_1 == DAT_08007234)
     ) {
    *param_1 = *param_1 & 0xffffffef;
    *param_1 = *param_1 | (uint)param_2[1];
    *param_1 = *param_1 | (uint)param_2[2];
  }
  else {
    *param_1 = *param_1 & 0xffffffef;
    *param_1 = *param_1 | (uint)param_2[2];
  }
  param_1[0xb] = *(uint *)(param_2 + 4);
  if (param_1 != DAT_08007238) {
    *param_1 = *param_1 & 0xfffffcff;
    *param_1 = *param_1 | (uint)param_2[6];
  }
  if (((param_1 == puVar1) || (param_1 == DAT_08007244)) ||
     ((param_1 == DAT_08007248 || (param_1 == DAT_0800724c)))) {
    param_1[0xc] = (uint)(byte)param_2[7];
  }
  param_1[5] = param_1[5];
  return;
}

// ===== 08006f1a timer_enable

void timer_enable(uint *param_1)

{
  *param_1 = *param_1 | 1;
  return;
}

// ===== 08006f24 timer_auto_reload_shadow_enable

void timer_auto_reload_shadow_enable(uint *param_1)

{
  *param_1 = *param_1 | 0x80;
  return;
}

// ===== 08006f2e timer_primary_output_config

void timer_primary_output_config(int param_1,int param_2)

{
  uint *puVar1;
  
  puVar1 = (uint *)(param_1 + 0x44);
  if (param_2 == 0) {
    *puVar1 = *puVar1 & 0xffff7fff;
    return;
  }
  *puVar1 = *puVar1 | 0x8000;
  return;
}

// ===== 08006f48 timer_channel_output_config

void timer_channel_output_config(int param_1,undefined4 param_2,ushort *param_3)

{
  uint *puVar1;
  
  switch(param_2) {
  case 0:
    puVar1 = (uint *)(param_1 + 0x20);
    *puVar1 = *puVar1 & 0xfffffffe;
    *puVar1 = *puVar1 | (uint)*param_3;
    *puVar1 = *puVar1 & 0xfffffffd;
    *puVar1 = *puVar1 | (uint)param_3[2];
    if ((((param_1 == DAT_08007240) || (param_1 == DAT_08007244)) || (param_1 == DAT_08007248)) ||
       (param_1 == DAT_0800724c)) {
      *puVar1 = *puVar1 & 0xfffffffb;
      *puVar1 = *puVar1 | (uint)param_3[1];
      *puVar1 = *puVar1 & 0xfffffff7;
      *puVar1 = *puVar1 | (uint)param_3[3];
      puVar1 = (uint *)(param_1 + 4);
      *puVar1 = *puVar1 & 0xfffffeff;
      *puVar1 = *puVar1 | (uint)param_3[4];
      *puVar1 = *puVar1 & 0xfffffdff;
      *puVar1 = *puVar1 | (uint)param_3[5];
    }
    break;
  case 1:
    puVar1 = (uint *)(param_1 + 0x20);
    *puVar1 = *puVar1 & 0xffffffef;
    *puVar1 = *puVar1 | (uint)*param_3 << 4;
    *puVar1 = *puVar1 & 0xffffffdf;
    *puVar1 = *puVar1 | (uint)param_3[2] << 4;
    puVar1 = DAT_08007250;
    if (param_1 == DAT_08007240) {
      DAT_08007250[7] = DAT_08007250[7] & 0xffffffbf;
      puVar1[7] = puVar1[7] | (uint)param_3[1] << 4;
      puVar1[7] = puVar1[7] & 0xffffff7f;
      puVar1[7] = puVar1[7] | (uint)param_3[3] << 4;
      *puVar1 = *puVar1 & 0xfffffbff;
      *puVar1 = *puVar1 | (uint)param_3[4] << 2;
      *puVar1 = *puVar1 & 0xfffff7ff;
      *puVar1 = *puVar1 | (uint)param_3[5] << 2;
    }
    break;
  case 2:
    puVar1 = (uint *)(param_1 + 0x20);
    *puVar1 = *puVar1 & 0xfffffeff;
    *puVar1 = *puVar1 | (uint)*param_3 << 8;
    *puVar1 = *puVar1 & 0xfffffdff;
    *puVar1 = *puVar1 | (uint)param_3[2] << 8;
    puVar1 = DAT_08007250;
    if (param_1 == DAT_08007240) {
      DAT_08007250[7] = DAT_08007250[7] & 0xfffffbff;
      puVar1[7] = puVar1[7] | (uint)param_3[1] << 8;
      puVar1[7] = puVar1[7] & 0xfffff7ff;
      puVar1[7] = puVar1[7] | (uint)param_3[3] << 8;
      *puVar1 = *puVar1 & 0xffffefff;
      *puVar1 = *puVar1 | (uint)param_3[4] << 4;
      *puVar1 = *puVar1 & 0xffffdfff;
      *puVar1 = *puVar1 | (uint)param_3[5] << 4;
    }
    break;
  case 3:
    puVar1 = (uint *)(param_1 + 0x20);
    *puVar1 = *puVar1 & 0xffffefff;
    *puVar1 = *puVar1 | (uint)*param_3 << 0xc;
    *puVar1 = *puVar1 & 0xffffdfff;
    *puVar1 = *puVar1 | (uint)param_3[2] << 0xc;
    puVar1 = DAT_08007250;
    if (param_1 == DAT_08007240) {
      *DAT_08007250 = *DAT_08007250 & 0xffffbfff;
      *puVar1 = *puVar1 | (uint)param_3[4] << 6;
    }
    break;
  default:
    return;
  }
  return;
}

// ===== 08007138 timer_channel_output_mode_config

void timer_channel_output_mode_config(int param_1,undefined4 param_2,uint param_3)

{
  uint *puVar1;
  
  switch(param_2) {
  case 0:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xffffff8f;
    *puVar1 = *puVar1 | param_3;
    return;
  case 1:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xffff8fff;
    *puVar1 = *puVar1 | param_3 << 8;
    return;
  case 2:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xffffff8f;
    *puVar1 = *puVar1 | param_3;
    return;
  case 3:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xffff8fff;
    *puVar1 = *puVar1 | param_3 << 8;
  }
  return;
}

// ===== 08007194 Pwm_SetPulse

/* set CHxCV and PWM mode 0 for channel */

void Pwm_SetPulse(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  
  switch(param_2) {
  case 0:
    *(undefined4 *)(param_1 + 0x34) = param_3;
    break;
  case 1:
    *(undefined4 *)(param_1 + 0x38) = param_3;
    break;
  case 2:
    *(undefined4 *)(param_1 + 0x3c) = param_3;
    break;
  case 3:
    *(undefined4 *)(param_1 + 0x40) = param_3;
  }
  timer_channel_output_mode_config(param_1,param_2,0x60,param_4,param_4);
  switch(param_2) {
  case 0:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xfffffff7;
    *puVar1 = *puVar1;
    return;
  case 1:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xfffff7ff;
    *puVar1 = *puVar1;
    return;
  case 2:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xfffffff7;
    *puVar1 = *puVar1;
    return;
  case 3:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xfffff7ff;
    *puVar1 = *puVar1;
  }
  return;
}

// ===== 080071d8 timer_channel_output_shadow_config

void timer_channel_output_shadow_config(int param_1,undefined4 param_2,uint param_3)

{
  uint *puVar1;
  
  switch(param_2) {
  case 0:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xfffffff7;
    *puVar1 = *puVar1 | param_3;
    return;
  case 1:
    puVar1 = (uint *)(param_1 + 0x18);
    *puVar1 = *puVar1 & 0xfffff7ff;
    *puVar1 = *puVar1 | param_3 << 8;
    return;
  case 2:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xfffffff7;
    *puVar1 = *puVar1 | param_3;
    return;
  case 3:
    puVar1 = (uint *)(param_1 + 0x1c);
    *puVar1 = *puVar1 & 0xfffff7ff;
    *puVar1 = *puVar1 | param_3 << 8;
  }
  return;
}

