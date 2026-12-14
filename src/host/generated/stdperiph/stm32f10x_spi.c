/*
 * generated/stdperiph/stm32f10x_spi.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801a0d4 .. 0x0801a348
 */
#include "ghidra_types.h"

// ===== 0801a0d4 SPI_I2S_DeInit

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stm32f10x_spi.c */

void SPI_I2S_DeInit(int param_1)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  if (param_1 == DAT_0801a2b8) {
    RCC_APB2PeriphResetCmd(0x1000,1);
    RCC_APB2PeriphResetCmd(0x1000,0,unaff_r7);
    return;
  }
  if (param_1 == DAT_0801a2bc) {
    RCC_APB1PeriphResetCmd(0x4000,1);
    uVar1 = 0x4000;
  }
  else {
    if (param_1 != _DAT_0801a2c0) {
      assert_failed(s__E__ISDT_Work_New_N8_16_24_Softw_0801a2c3 + 1,0x7a,unaff_r7);
      return;
    }
    RCC_APB1PeriphResetCmd(0x8000,1);
    uVar1 = 0x8000;
  }
  RCC_APB1PeriphResetCmd(uVar1,0,unaff_r7);
  return;
}

// ===== 0801a13e SPI_Init

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stm32f10x_spi.c */

void SPI_Init(void)

{
  ushort uVar1;
  ushort *puVar2;
  ushort *puVar3;
  ushort *unaff_r4;
  char in_ZR;
  undefined8 uVar4;
  
  uVar4 = spi_lit_SPI1();
  puVar3 = (ushort *)((ulonglong)uVar4 >> 0x20);
  puVar2 = (ushort *)uVar4;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0801a2bc;
    puVar2 = DAT_0801a2bc;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == _DAT_0801a2c0;
    puVar2 = _DAT_0801a2c0;
  }
  if (in_ZR == '\0') {
    spi_assert(puVar2,0xa3);
  }
  uVar1 = *puVar3;
  if ((uVar1 != 0 && uVar1 != 0x400) && (uVar1 != 0x8000 && uVar1 != 0xc000)) {
    spi_assert(uVar1,0xa6);
  }
  uVar1 = puVar3[1];
  if (uVar1 != 0x104 && uVar1 != 0) {
    spi_assert(uVar1,0xa7);
  }
  uVar1 = puVar3[2];
  if (uVar1 != 0x800 && uVar1 != 0) {
    spi_assert(uVar1,0xa8);
  }
  uVar1 = puVar3[3];
  if (uVar1 != 0 && uVar1 != 2) {
    spi_assert(uVar1,0xa9);
  }
  if (1 < puVar3[4]) {
    spi_assert(puVar3[4],0xaa);
  }
  uVar1 = puVar3[5];
  if (uVar1 != 0x200 && uVar1 != 0) {
    spi_assert(uVar1,0xab);
  }
  uVar1 = puVar3[6];
  if ((((uVar1 != 0 && uVar1 != 8) && (uVar1 != 0x10 && uVar1 != 0x18)) &&
      (uVar1 != 0x20 && uVar1 != 0x28)) && (uVar1 != 0x30 && uVar1 != 0x38)) {
    spi_assert(uVar1,0xac);
  }
  uVar1 = puVar3[7];
  if (uVar1 != 0 && uVar1 != 0x80) {
    spi_assert(uVar1,0xad);
  }
  if (puVar3[8] == 0) {
    spi_assert(0,0xae);
  }
  *unaff_r4 = *unaff_r4 & 0x3040 | *puVar3 | puVar3[1] | puVar3[2] | puVar3[3] | puVar3[4] |
              puVar3[5] | puVar3[6] | puVar3[7];
  unaff_r4[0xe] = unaff_r4[0xe] & 0xf7ff;
  unaff_r4[8] = puVar3[8];
  return;
}

// ===== 0801a24a SPI_StructInit

/* stm32f10x_spi.c */

void SPI_StructInit(undefined2 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 7;
  return;
}

// ===== 0801a262 SPI_Cmd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stm32f10x_spi.c */

void SPI_Cmd(void)

{
  ushort *puVar1;
  ushort uVar2;
  int iVar3;
  ushort *unaff_r4;
  char in_ZR;
  undefined8 uVar4;
  
  uVar4 = spi_lit_SPI1();
  iVar3 = (int)((ulonglong)uVar4 >> 0x20);
  puVar1 = (ushort *)uVar4;
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0801a2bc;
    puVar1 = DAT_0801a2bc;
  }
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == _DAT_0801a2c0;
    puVar1 = _DAT_0801a2c0;
  }
  if (in_ZR == '\0') {
    spi_assert(puVar1,0x1ae);
  }
  if (iVar3 == 0) {
    uVar2 = *unaff_r4 & 0xffbf;
  }
  else {
    if (iVar3 != 1) {
      spi_assert(iVar3,0x1af);
    }
    uVar2 = *unaff_r4 | 0x40;
  }
  *unaff_r4 = uVar2;
  return;
}

// ===== 0801a2a6 spi_assert

void spi_assert(void)

{
  assert_failed();
  return;
}

// ===== 0801a2ac spi_lit_SPI1

undefined4 spi_lit_SPI1(void)

{
  return DAT_0801a2b8;
}

