/*
 * generated/stdperiph/stm32f10x_adc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08024444 .. 0x080248a8
 */
#include "ghidra_types.h"

// ===== 08024444 ADC_Init

/* stm32f10x_adc.c */

void ADC_Init(void)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  int unaff_r4;
  char in_ZR;
  undefined8 uVar5;
  
  uVar5 = adc_lit_2();
  puVar4 = (uint *)((ulonglong)uVar5 >> 0x20);
  iVar2 = (int)uVar5;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0802488c;
    iVar2 = DAT_0802488c;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_08024890;
    iVar2 = DAT_08024890;
  }
  if (in_ZR == '\0') {
    adc_assert3(iVar2,0xdf);
  }
  uVar3 = *puVar4;
  if ((((uVar3 != 0 && uVar3 != 0x10000) && (uVar3 != 0x20000 && uVar3 != 0x30000)) &&
      (uVar3 != 0x40000 && uVar3 != 0x50000)) &&
     ((uVar3 != 0x60000 && uVar3 != 0x70000 && (uVar3 != 0x80000 && uVar3 != 0x90000)))) {
    adc_assert3(uVar3,0xe0);
  }
  if (1 < (byte)puVar4[1]) {
    adc_assert3((byte)puVar4[1],0xe1);
  }
  if (1 < *(byte *)((int)puVar4 + 5)) {
    adc_assert3(*(byte *)((int)puVar4 + 5),0xe2);
  }
  uVar3 = puVar4[2];
  if (((uVar3 != 0 && uVar3 != 0x20000) && (uVar3 != 0x40000 && uVar3 != 0x60000)) &&
     ((uVar3 != 0x80000 && uVar3 != 0xa0000 && (uVar3 != 0xc0000 && uVar3 != 0xe0000)))) {
    adc_assert3(uVar3,0xe3);
  }
  uVar3 = puVar4[3];
  if (uVar3 != 0 && uVar3 != 0x800) {
    adc_assert3(uVar3,0xe4);
  }
  bVar1 = (byte)puVar4[4];
  if ((bVar1 == 0) || (0x10 < bVar1)) {
    adc_assert3(bVar1,0xe5);
  }
  *(uint *)(unaff_r4 + 4) =
       *(uint *)(unaff_r4 + 4) & DAT_08024894 | *puVar4 | (uint)(byte)puVar4[1] << 8;
  *(uint *)(unaff_r4 + 8) =
       *(uint *)(unaff_r4 + 8) & DAT_08024898 | puVar4[3] | puVar4[2] |
       (uint)*(byte *)((int)puVar4 + 5) << 1;
  *(uint *)(unaff_r4 + 0x2c) =
       *(uint *)(unaff_r4 + 0x2c) & 0xff0fffff | (uint)(byte)((char)puVar4[4] - 1) << 0x14;
  return;
}

// ===== 0802455c ADC_Cmd

/* stm32f10x_adc.c */

void ADC_Cmd(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int unaff_r4;
  char in_ZR;
  undefined8 uVar4;
  
  uVar4 = adc_lit_2();
  iVar3 = (int)((ulonglong)uVar4 >> 0x20);
  iVar1 = (int)uVar4;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0802488c;
    iVar1 = DAT_0802488c;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_08024890;
    iVar1 = DAT_08024890;
  }
  if (in_ZR == '\0') {
    adc_assert3(iVar1,0x12e);
  }
  if (iVar3 == 0) {
    uVar2 = *(uint *)(unaff_r4 + 8) & 0xfffffffe;
  }
  else {
    if (iVar3 != 1) {
      adc_assert3(iVar3,0x12f);
    }
    uVar2 = *(uint *)(unaff_r4 + 8) | 1;
  }
  *(uint *)(unaff_r4 + 8) = uVar2;
  return;
}

// ===== 0802459e ADC_DMACmd

/* stm32f10x_adc.c line 327 */

void ADC_DMACmd(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int unaff_r4;
  char in_ZR;
  undefined8 uVar4;
  
  uVar4 = adc_lit_2();
  iVar3 = (int)((ulonglong)uVar4 >> 0x20);
  iVar1 = (int)uVar4;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_08024890;
    iVar1 = DAT_08024890;
  }
  if (in_ZR == '\0') {
    adc_assert3(iVar1,0x147);
  }
  if (iVar3 == 0) {
    uVar2 = *(uint *)(unaff_r4 + 8) & 0xfffffeff;
  }
  else {
    if (iVar3 != 1) {
      adc_assert3(iVar3,0x148);
    }
    uVar2 = *(uint *)(unaff_r4 + 8) | 0x100;
  }
  *(uint *)(unaff_r4 + 8) = uVar2;
  return;
}

// ===== 080245da ADC_ResetCalibration

/* stm32f10x_adc.c line 382 */

void ADC_ResetCalibration(void)

{
  int iVar1;
  int unaff_r4;
  char in_ZR;
  
  iVar1 = adc_lit_1();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0802488c;
    iVar1 = DAT_0802488c;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_08024890;
    iVar1 = DAT_08024890;
  }
  if (in_ZR == '\0') {
    adc_assert(iVar1,0x17e);
  }
  *(uint *)(unaff_r4 + 8) = *(uint *)(unaff_r4 + 8) | 8;
  return;
}

// ===== 08024602 ADC_GetResetCalibrationStatus

/* stm32f10x_adc.c line 396 */

uint ADC_GetResetCalibrationStatus(void)

{
  int iVar1;
  int unaff_r4;
  char in_ZR;
  
  iVar1 = adc_lit_1();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0802488c;
    iVar1 = DAT_0802488c;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_08024890;
    iVar1 = DAT_08024890;
  }
  if (in_ZR == '\0') {
    adc_assert(iVar1,0x18c);
  }
  return *(uint *)(unaff_r4 + 8) >> 3 & 1;
}

// ===== 08024626 ADC_StartCalibration

/* stm32f10x_adc.c line 420 */

void ADC_StartCalibration(void)

{
  int iVar1;
  int unaff_r4;
  char in_ZR;
  
  iVar1 = adc_lit_1();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0802488c;
    iVar1 = DAT_0802488c;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_08024890;
    iVar1 = DAT_08024890;
  }
  if (in_ZR == '\0') {
    adc_assert(iVar1,0x1a4);
  }
  *(uint *)(unaff_r4 + 8) = *(uint *)(unaff_r4 + 8) | 4;
  return;
}

// ===== 0802464e ADC_GetCalibrationStatus

/* stm32f10x_adc.c line 434 */

uint ADC_GetCalibrationStatus(void)

{
  int iVar1;
  int unaff_r4;
  char in_ZR;
  
  iVar1 = adc_lit_1();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0802488c;
    iVar1 = DAT_0802488c;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_08024890;
    iVar1 = DAT_08024890;
  }
  if (in_ZR == '\0') {
    adc_assert(iVar1,0x1b2);
  }
  return *(uint *)(unaff_r4 + 8) >> 2 & 1;
}

// ===== 08024676 adc_lit_1

undefined4 adc_lit_1(void)

{
  return DAT_08024888;
}

// ===== 08024680 ADC_SoftwareStartConvCmd

/* stm32f10x_adc.c (inferred from file order) */

void ADC_SoftwareStartConvCmd(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int unaff_r4;
  char in_ZR;
  undefined8 uVar4;
  
  uVar4 = adc_lit_2();
  iVar3 = (int)((ulonglong)uVar4 >> 0x20);
  iVar1 = (int)uVar4;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0802488c;
    iVar1 = DAT_0802488c;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_08024890;
    iVar1 = DAT_08024890;
  }
  if (in_ZR == '\0') {
    adc_assert3(iVar1,0x1cc);
  }
  if (iVar3 == 0) {
    uVar2 = *(uint *)(unaff_r4 + 8) & 0xffafffff;
  }
  else {
    if (iVar3 != 1) {
      adc_assert3(iVar3,0x1cd);
    }
    uVar2 = *(uint *)(unaff_r4 + 8) | 0x500000;
  }
  *(uint *)(unaff_r4 + 8) = uVar2;
  return;
}

// ===== 080246c2 adc_assert

void adc_assert(void)

{
  assert_failed(s__E__ISDT_Work_New_N8_16_24_Softw_0802489f + 1);
  return;
}

// ===== 080246ca ADC_RegularChannelConfig

/* stm32f10x_adc.c */

void ADC_RegularChannelConfig(int param_1,uint param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  
  bVar4 = param_1 != DAT_08024888;
  iVar2 = DAT_08024888;
  if (bVar4) {
    iVar2 = DAT_0802488c;
  }
  iVar1 = iVar2;
  if (bVar4 && param_1 != iVar2) {
    iVar1 = DAT_08024890;
  }
  if ((bVar4 && param_1 != iVar2) && param_1 != iVar1) {
    adc_assert2(iVar1,0x252);
  }
  if (((((1 < param_2) && (param_2 != 2 && param_2 != 3)) && (param_2 != 4 && param_2 != 5)) &&
      (((param_2 != 6 && param_2 != 7 && (param_2 != 8 && param_2 != 9)) &&
       ((param_2 != 10 && param_2 != 0xb &&
        ((param_2 != 0xc && param_2 != 0xd && (param_2 != 0xe && param_2 != 0xf)))))))) &&
     (param_2 != 0x10 && param_2 != 0x11)) {
    adc_assert2(param_2,0x253);
  }
  if ((param_3 == 0) || (iVar2 = param_3, 0x10 < param_3)) {
    iVar2 = adc_assert2(param_3,0x254);
  }
  if ((((1 < param_4) && (param_4 != 2 && param_4 != 3)) && (param_4 != 4 && param_4 != 5)) &&
     (param_4 != 6 && param_4 != 7)) {
    adc_assert2(iVar2,0x255);
  }
  ADC_RegularChannelConfig_smpr();
  if (param_3 < 7) {
    uVar3 = adc_frag_setfield(0x1f,(param_3 + -1) * 5,*(undefined4 *)(param_1 + 0x34));
    *(undefined4 *)(param_1 + 0x34) = uVar3;
  }
  else if (param_3 < 0xd) {
    uVar3 = adc_frag_setfield(0x1f,(param_3 + -7) * 5,*(undefined4 *)(param_1 + 0x30));
    *(undefined4 *)(param_1 + 0x30) = uVar3;
  }
  else {
    uVar3 = adc_frag_setfield(0x1f,(param_3 + -0xd) * 5,*(undefined4 *)(param_1 + 0x2c));
    *(undefined4 *)(param_1 + 0x2c) = uVar3;
  }
  return;
}

// ===== 080247c2 adc_frag_setfield

uint adc_frag_setfield(int param_1,uint param_2,uint param_3)

{
  int unaff_r5;
  
  return param_3 & ~(param_1 << (param_2 & 0xff)) | unaff_r5 << (param_2 & 0xff);
}

// ===== 080247d0 adc_assert2

void adc_assert2(void)

{
  assert_failed();
  return;
}

// ===== 080247d6 ADC_ExternalTrigConvCmd

/* stm32f10x_adc.c */

void ADC_ExternalTrigConvCmd(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int unaff_r4;
  char in_ZR;
  undefined8 uVar4;
  
  uVar4 = adc_lit_2();
  iVar3 = (int)((ulonglong)uVar4 >> 0x20);
  iVar1 = (int)uVar4;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0802488c;
    iVar1 = DAT_0802488c;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_08024890;
    iVar1 = DAT_08024890;
  }
  if (in_ZR == '\0') {
    adc_assert3(iVar1,0x2b1);
  }
  if (iVar3 == 0) {
    uVar2 = *(uint *)(unaff_r4 + 8) & 0xffefffff;
  }
  else {
    if (iVar3 != 1) {
      adc_assert3(iVar3,0x2b2);
    }
    uVar2 = *(uint *)(unaff_r4 + 8) | 0x100000;
  }
  *(uint *)(unaff_r4 + 8) = uVar2;
  return;
}

// ===== 08024818 adc_lit_2

undefined4 adc_lit_2(void)

{
  return DAT_08024888;
}

// ===== 08024826 adc_assert3

void adc_assert3(void)

{
  assert_failed();
  return;
}

// ===== 0802482c ADC_RegularChannelConfig_smpr

/* outlined SMPR update */

void ADC_RegularChannelConfig_smpr(void)

{
  uint uVar1;
  int unaff_r4;
  int unaff_r5;
  int unaff_r7;
  
  if (unaff_r5 < 10) {
    *(uint *)(unaff_r4 + 0x10) =
         *(uint *)(unaff_r4 + 0x10) & ~(7 << (unaff_r5 * 3 & 0xffU)) |
         unaff_r7 << (unaff_r5 * 3 & 0xffU);
    return;
  }
  uVar1 = (unaff_r5 + -10) * 3;
  *(uint *)(unaff_r4 + 0xc) =
       *(uint *)(unaff_r4 + 0xc) & ~(7 << (uVar1 & 0xff)) | unaff_r7 << (uVar1 & 0xff);
  return;
}

// ===== 08024862 ADC_TempSensorVrefintCmd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stm32f10x_adc.c line 1170 */

void ADC_TempSensorVrefintCmd(int param_1)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = _DAT_0802489c;
  if (param_1 == 0) {
    uVar2 = *_DAT_0802489c & 0xff7fffff;
  }
  else {
    if (param_1 != 1) {
      adc_assert(param_1,0x492);
    }
    uVar2 = *puVar1 | 0x800000;
  }
  *puVar1 = uVar2;
  return;
}

