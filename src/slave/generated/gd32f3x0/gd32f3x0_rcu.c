/*
 * generated/gd32f3x0/gd32f3x0_rcu.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08007254 .. 0x080075e0
 */
#include "ghidra_types.h"

// ===== 08007254 rcu_periph_clock_enable

void rcu_periph_clock_enable(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)((int)&DAT_40021000 + (param_1 >> 6));
  *puVar1 = 1 << (param_1 & 0x1f) | *puVar1;
  return;
}

// ===== 08007270 rcu_periph_reset_enable

void rcu_periph_reset_enable(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)((int)&DAT_40021000 + (param_1 >> 6));
  *puVar1 = 1 << (param_1 & 0x1f) | *puVar1;
  return;
}

// ===== 080072ac rcu_adc_clock_config

void rcu_adc_clock_config(undefined4 param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_080075ac;
  *DAT_080075ac = *DAT_080075ac & 0xffff3fff;
  puVar1[0xb] = puVar1[0xb] & 0xfffffeff;
  switch(param_1) {
  case 0:
    puVar1[0xb] = puVar1[0xb] & 0xfffffeff;
    return;
  case 1:
    *puVar1 = *puVar1;
    puVar1[0xb] = puVar1[0xb] | 0x100;
    return;
  case 2:
    *puVar1 = *puVar1 | 0x4000;
    puVar1[0xb] = puVar1[0xb] | 0x100;
    return;
  case 3:
    *puVar1 = *puVar1 | 0x8000;
    puVar1[0xb] = puVar1[0xb] | 0x100;
    return;
  case 4:
    *puVar1 = *puVar1 | 0xc000;
    puVar1[0xb] = puVar1[0xb] | 0x100;
  }
  return;
}

// ===== 0800731c rcu_flag_get

byte rcu_flag_get(uint param_1)

{
  return (byte)~(byte)(-(uint)((*(uint *)((int)&DAT_40021000 + (param_1 >> 6)) >> (param_1 & 0x1f) &
                               1) == 0) >> 0x18) >> 7;
}

// ===== 0800733e rcu_osci_stab_wait

undefined8 rcu_osci_stab_wait(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = 0;
  uVar3 = 0;
  iVar1 = 0;
  if (param_1 == 0) {
    for (; (iVar1 == 0 && (iVar2 != 0x500)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(1);
    }
    iVar1 = rcu_flag_get(1);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0x10) {
    for (; (iVar1 == 0 && (iVar2 != 0x800)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0x11);
    }
    iVar1 = rcu_flag_get(0x11);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0x18) {
    for (; (iVar1 == 0 && (iVar2 != DAT_080075b0)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0x19);
    }
    iVar1 = rcu_flag_get(0x19);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0x800) {
    for (; (iVar1 == 0 && (iVar2 != 0x3ffffff)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0x801);
    }
    iVar1 = rcu_flag_get(0x801);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0x900) {
    for (; (iVar1 == 0 && (iVar2 != DAT_080075b0)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0x901);
    }
    iVar1 = rcu_flag_get(0x901);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  else if (param_1 == 0xd00) {
    for (; (iVar1 == 0 && (iVar2 != DAT_080075b0)); iVar2 = iVar2 + 1) {
      iVar1 = rcu_flag_get(0xd01);
    }
    iVar1 = rcu_flag_get(0xd01);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  return CONCAT44(param_4,uVar3);
}

// ===== 08007438 rcu_osci_on

void rcu_osci_on(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)((int)&DAT_40021000 + (param_1 >> 6));
  *puVar1 = 1 << (param_1 & 0x1f) | *puVar1;
  return;
}

// ===== 08007454 rcu_clock_freq_get

uint rcu_clock_freq_get(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  sbyte asStack_28 [20];
  
  uVar4 = 0;
  __aeabi_memcpy4(asStack_28,&DAT_080075c0,0x10);
  local_30 = DAT_080075d0;
  uStack_2c = DAT_080075d4;
  local_38 = DAT_080075d8;
  uStack_34 = DAT_080075dc;
  if ((*DAT_080075ac & 0xf) >> 2 == 2) {
    uVar1 = (*DAT_080075ac & 0x3fffff) >> 0x12;
    if ((int)(*DAT_080075ac << 4) < 0) {
      iVar2 = uVar1 + 0x11;
    }
    else {
      iVar2 = uVar1 + 2;
    }
    if ((int)(*DAT_080075ac << 0xf) < 0) {
      uVar1 = (DAT_080075b4 / ((DAT_080075ac[10] & 0xf) + 1)) * iVar2;
    }
    else {
      uVar1 = DAT_080075b8 * iVar2;
    }
  }
  else {
    uVar1 = DAT_080075b4;
  }
  uVar3 = uVar1 >> asStack_28[(*DAT_080075ac & 0xff) >> 4];
  uVar6 = uVar3 >> asStack_28[((*DAT_080075ac & 0x3fff) >> 0xb) - 0x10];
  uVar5 = 0;
  switch(param_1) {
  case 0:
    uVar5 = uVar1;
    break;
  case 1:
    uVar5 = uVar3;
    break;
  case 2:
    uVar5 = uVar3 >> asStack_28[((*DAT_080075ac & 0x7ff) >> 8) - 8];
    break;
  case 3:
    uVar5 = uVar6;
    break;
  case 4:
    if ((int)(DAT_080075ac[0xb] << 0x17) < 0) {
      switch((*DAT_080075ac & 0xffff) >> 0xe) {
      case 0:
        uVar4 = uVar6 >> 1;
        break;
      case 1:
        uVar4 = uVar6 >> 2;
        break;
      case 2:
        uVar4 = uVar6 / 6;
        break;
      case 3:
        uVar4 = uVar6 >> 3;
      }
    }
    else {
      uVar4 = DAT_080075bc;
    }
    uVar5 = uVar4;
    break;
  case 5:
    if ((int)(DAT_080075ac[0xb] << 0x19) < 0) {
      uVar5 = 0x8000;
    }
    else {
      uVar5 = 0x8012;
    }
    break;
  case 6:
    if ((DAT_080075ac[0xb] & 3) == 0) {
      uVar1 = uVar6;
    }
    else if ((DAT_080075ac[0xb] & 3) == 1) {
    }
    else if ((DAT_080075ac[0xb] & 3) == 2) {
      uVar1 = 0x8000;
    }
    else {
      uVar1 = 0;
      if ((DAT_080075ac[0xb] & 3) == 3) {
        uVar1 = DAT_080075b4;
      }
    }
    uVar5 = uVar1;
  }
  return uVar5;
}

