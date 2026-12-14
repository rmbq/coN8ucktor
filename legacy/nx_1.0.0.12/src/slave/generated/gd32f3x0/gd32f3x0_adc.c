/*
 * generated/gd32f3x0/gd32f3x0_adc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x080077d8 .. 0x08007a18
 */
#include "ghidra_types.h"

// ===== 080077d8 adc_enable

void adc_enable(void)

{
  if (-1 < (int)(*DAT_08007a08 << 0x1f)) {
    *DAT_08007a08 = *DAT_08007a08 | 1;
  }
  return;
}

// ===== 080077ec adc_calibration_enable

void adc_calibration_enable(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08007a08;
  *DAT_08007a08 = *DAT_08007a08 | 8;
  do {
  } while ((int)(*puVar1 << 0x1c) < 0);
  *puVar1 = *puVar1 | 4;
  do {
  } while ((int)(*puVar1 << 0x1d) < 0);
  return;
}

// ===== 0800780e adc_dma_mode_enable

void adc_dma_mode_enable(void)

{
  *DAT_08007a08 = *DAT_08007a08 | 0x100;
  return;
}

// ===== 0800781c adc_special_function_config

void adc_special_function_config(int param_1,int param_2)

{
  if (param_2 == 0) {
    if (param_1 << 0x17 < 0) {
      *DAT_08007a0c = *DAT_08007a0c & 0xfffffeff;
    }
    if (param_1 << 0x15 < 0) {
      *DAT_08007a0c = *DAT_08007a0c & 0xfffffbff;
    }
    if (param_1 << 0x1e < 0) {
      DAT_08007a0c[1] = DAT_08007a0c[1] & 0xfffffffd;
    }
  }
  else {
    if (param_1 << 0x17 < 0) {
      *DAT_08007a0c = *DAT_08007a0c | 0x100;
    }
    if (param_1 << 0x15 < 0) {
      *DAT_08007a0c = *DAT_08007a0c | 0x400;
    }
    if (param_1 << 0x1e < 0) {
      DAT_08007a0c[1] = DAT_08007a0c[1] | 2;
      return;
    }
  }
  return;
}

// ===== 08007886 adc_data_alignment_config

void adc_data_alignment_config(int param_1)

{
  if (param_1 == 0) {
    *DAT_08007a08 = *DAT_08007a08 & 0xfffff7ff;
    return;
  }
  *DAT_08007a08 = *DAT_08007a08 | 0x800;
  return;
}

// ===== 080078a0 adc_channel_length_config

void adc_channel_length_config(int param_1,int param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_08007a10;
  if (param_1 == 1) {
    *DAT_08007a10 = *DAT_08007a10 & ~((param_2 + -1) * 0x100000);
    *puVar1 = *puVar1 | (param_2 + -1) * 0x100000;
    return;
  }
  if (param_1 == 2) {
    DAT_08007a10[3] = DAT_08007a10[3] & ~((param_2 + -1) * 0x100000);
    puVar1[3] = puVar1[3] | (param_2 + -1) * 0x100000;
    return;
  }
  return;
}

// ===== 080078da adc_regular_channel_config

void adc_regular_channel_config(uint param_1,uint param_2,int param_3)

{
  uint uVar1;
  
  if (param_2 == 0x12) {
    param_2 = 0;
  }
  if (param_1 < 6) {
    DAT_08007a14[10] =
         param_2 << (param_1 * 5 & 0xff) | DAT_08007a14[10] & ~(0x1f << (param_1 * 5 & 0xff));
  }
  else if (param_1 < 0xc) {
    uVar1 = (param_1 - 6) * 5;
    DAT_08007a14[9] = param_2 << (uVar1 & 0xff) | DAT_08007a14[9] & ~(0x1f << (uVar1 & 0xff));
  }
  else if (param_1 < 0x10) {
    uVar1 = (param_1 - 0xc) * 5;
    DAT_08007a14[8] = param_2 << (uVar1 & 0xff) | DAT_08007a14[8] & ~(0x1f << (uVar1 & 0xff));
  }
  if (param_2 < 10) {
    DAT_08007a14[1] =
         DAT_08007a14[1] & ~(7 << (param_2 * 3 & 0xff)) | param_3 << (param_2 * 3 & 0xff);
  }
  else if (param_2 < 0x12) {
    uVar1 = (param_2 - 10) * 3;
    *DAT_08007a14 = *DAT_08007a14 & ~(7 << (uVar1 & 0xff)) | param_3 << (uVar1 & 0xff);
  }
  return;
}

// ===== 0800797a adc_external_trigger_config

void adc_external_trigger_config(int param_1,int param_2)

{
  if (param_2 == 0) {
    if (param_1 << 0x1f < 0) {
      *DAT_08007a08 = *DAT_08007a08 & 0xffefffff;
    }
    if (param_1 << 0x1e < 0) {
      *DAT_08007a08 = *DAT_08007a08 & 0xffff7fff;
    }
  }
  else {
    if (param_1 << 0x1f < 0) {
      *DAT_08007a08 = *DAT_08007a08 | 0x100000;
    }
    if (param_1 << 0x1e < 0) {
      *DAT_08007a08 = *DAT_08007a08 | 0x8000;
      return;
    }
  }
  return;
}

// ===== 080079ba adc_external_trigger_source_config

void adc_external_trigger_source_config(int param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_08007a08;
  if (param_1 == 1) {
    *DAT_08007a08 = *DAT_08007a08 & 0xfff1ffff;
    *puVar1 = param_2 | *puVar1;
    return;
  }
  if (param_1 == 2) {
    *DAT_08007a08 = *DAT_08007a08 & 0xffff8fff;
    *puVar1 = param_2 | *puVar1;
    return;
  }
  return;
}

// ===== 080079e8 adc_software_trigger_enable

void adc_software_trigger_enable(int param_1)

{
  if (param_1 << 0x1f < 0) {
    *DAT_08007a08 = *DAT_08007a08 | 0x400000;
  }
  if (param_1 << 0x1e < 0) {
    *DAT_08007a08 = *DAT_08007a08 | 0x200000;
  }
  return;
}

