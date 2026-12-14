/*
 * generated/stdperiph/stm32f10x_rcc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08019e14 .. 0x0801a0d4
 */
#include "ghidra_types.h"

// ===== 08019e14 rcc_assert

/* assert_failed(__FILE__ stm32f10x_rcc.c) */

void rcc_assert(void)

{
  assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_0801a050);
  return;
}

// ===== 08019e1c RCC_RTCCLKCmd

/* stm32f10x_rcc.c line 865 */

void RCC_RTCCLKCmd(uint param_1)

{
  if (1 < param_1) {
    rcc_assert(param_1,0x361);
  }
  *DAT_0801a018 = param_1;
  return;
}

// ===== 08019e34 RCC_GetClocksFreq

/* stm32f10x_rcc.c */

void RCC_GetClocksFreq(uint *param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  
  puVar1 = DAT_0801a014;
  if ((*DAT_0801a014 & 0xc) == 8) {
    uVar3 = DAT_0801a01c;
    if (((int)(*DAT_0801a014 << 0xf) < 0) && (-1 < (int)(*DAT_0801a014 << 0xe))) {
      uVar3 = DAT_0801a020;
    }
  }
  else {
    uVar3 = DAT_0801a024;
  }
  *param_1 = uVar3;
  iVar2 = DAT_0801a02c;
  uVar3 = *DAT_0801a028;
  *param_1 = uVar3;
  param_1[1] = uVar3 >> *(sbyte *)(iVar2 + ((*puVar1 & 0xff) >> 4));
  param_1[2] = param_1[1] >> *(sbyte *)(iVar2 + ((*puVar1 & 0x7ff) >> 8));
  param_1[3] = param_1[1] >> *(sbyte *)(iVar2 + ((*puVar1 & 0x3fff) >> 0xb));
  param_1[4] = param_1[3] / (uint)*(byte *)(((*puVar1 & 0xffff) >> 0xe) + iVar2 + 0x10);
  return;
}

// ===== 08019e9e RCC_AHBPeriphClockCmd

/* stm32f10x_rcc.c line 1073 */

undefined4
RCC_AHBPeriphClockCmd(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  undefined4 uVar2;
  int unaff_r6;
  char in_ZR;
  
  uVar2 = rcc_frag_nop2(DAT_0801a030);
  if ((in_ZR == '\0') || (param_1 == 0)) {
    rcc_assert2(uVar2,0x431);
  }
  puVar1 = DAT_0801a034;
  if (unaff_r6 == 0) {
    param_1 = *DAT_0801a034 & ~param_1;
  }
  else {
    if (unaff_r6 != 1) {
      rcc_assert2();
    }
    param_1 = *puVar1 | param_1;
  }
  *puVar1 = param_1;
  return param_4;
}

// ===== 08019ed4 RCC_APB2PeriphClockCmd

/* stm32f10x_rcc.c line 1104 */

undefined4 RCC_APB2PeriphClockCmd(void)

{
  uint *puVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 in_r3;
  uint unaff_r5;
  int unaff_r6;
  char in_ZR;
  
  uVar2 = rcc_lit();
  if ((in_ZR == '\0') || (unaff_r5 == 0)) {
    rcc_assert2(uVar2,0x450);
  }
  puVar1 = DAT_0801a038;
  if (unaff_r6 == 0) {
    uVar3 = *DAT_0801a038 & ~unaff_r5;
  }
  else {
    if (unaff_r6 != 1) {
      rcc_assert2();
    }
    uVar3 = *puVar1 | unaff_r5;
  }
  *puVar1 = uVar3;
  return in_r3;
}

// ===== 08019f06 RCC_APB1PeriphClockCmd

/* stm32f10x_rcc.c line 1135 */

undefined4
RCC_APB1PeriphClockCmd(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  undefined4 uVar2;
  int unaff_r6;
  char in_ZR;
  
  uVar2 = rcc_frag_nop2(DAT_0801a03c);
  if ((in_ZR == '\0') || (param_1 == 0)) {
    rcc_assert2(uVar2,0x46f);
  }
  puVar1 = DAT_0801a040;
  if (unaff_r6 == 0) {
    param_1 = *DAT_0801a040 & ~param_1;
  }
  else {
    if (unaff_r6 != 1) {
      rcc_assert2();
    }
    param_1 = *puVar1 | param_1;
  }
  *puVar1 = param_1;
  return param_4;
}

// ===== 08019f3c rcc_assert2

void rcc_assert2(void)

{
  assert_failed();
  return;
}

// ===== 08019f42 RCC_APB2PeriphResetCmd

/* stm32f10x_rcc.c line 1194 */

undefined4 RCC_APB2PeriphResetCmd(void)

{
  uint *puVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 in_r3;
  uint unaff_r5;
  int unaff_r6;
  char in_ZR;
  
  uVar2 = rcc_lit();
  if ((in_ZR == '\0') || (unaff_r5 == 0)) {
    rcc_assert2(uVar2,0x4aa);
  }
  puVar1 = DAT_0801a044;
  if (unaff_r6 == 0) {
    uVar3 = *DAT_0801a044 & ~unaff_r5;
  }
  else {
    if (unaff_r6 != 1) {
      rcc_assert2();
    }
    uVar3 = *puVar1 | unaff_r5;
  }
  *puVar1 = uVar3;
  return in_r3;
}

// ===== 08019f74 RCC_APB1PeriphResetCmd

/* stm32f10x_rcc.c line 1225 */

undefined4
RCC_APB1PeriphResetCmd(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  undefined4 uVar2;
  int unaff_r6;
  char in_ZR;
  
  uVar2 = rcc_frag_nop2(DAT_0801a03c);
  if ((in_ZR == '\0') || (param_1 == 0)) {
    rcc_assert2(uVar2,0x4c9);
  }
  puVar1 = DAT_0801a048;
  if (unaff_r6 == 0) {
    param_1 = *DAT_0801a048 & ~param_1;
  }
  else {
    if (unaff_r6 != 1) {
      rcc_assert2();
    }
    param_1 = *puVar1 | param_1;
  }
  *puVar1 = param_1;
  return param_4;
}

// ===== 08019faa rcc_lit

undefined4 rcc_lit(void)

{
  return DAT_0801a04c;
}

// ===== 08019fae rcc_frag_nop2

void rcc_frag_nop2(void)

{
  return;
}

// ===== 08019fb8 RCC_GetFlagStatus

/* stm32f10x_rcc.c line 1338 */

uint RCC_GetFlagStatus(uint param_1)

{
  uint uVar1;
  
  if ((((param_1 != 0x21 && param_1 != 0x31) && (param_1 != 0x39 && param_1 != 0x41)) &&
      (param_1 != 0x61 && param_1 != 0x7a)) &&
     ((param_1 != 0x7b && param_1 != 0x7c &&
      ((param_1 != 0x7d && param_1 != 0x7e) && param_1 != 0x7f)))) {
    rcc_assert(param_1,0x53a);
  }
  if (param_1 >> 5 == 1) {
    uVar1 = *DAT_0801a010;
  }
  else if (param_1 >> 5 == 2) {
    uVar1 = DAT_0801a010[8];
  }
  else {
    uVar1 = DAT_0801a010[9];
  }
  return uVar1 >> (param_1 & 0x1f) & 1;
}

