/*
 * generated/stdperiph/stm32f10x_usart.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801fc78 .. 0x0801ff80
 */
#include "ghidra_types.h"

// ===== 0801fc78 USART_DeInit

/* stm32f10x_usart.c */

void USART_DeInit(int param_1)

{
  undefined4 uVar1;
  undefined4 unaff_r7;
  
  if (param_1 == DAT_0801ff60) {
    RCC_APB2PeriphResetCmd(0x4000,1);
    RCC_APB2PeriphResetCmd(0x4000,0,unaff_r7);
    return;
  }
  if (param_1 == DAT_0801ff64) {
    RCC_APB1PeriphResetCmd(0x20000,1);
    uVar1 = 0x20000;
  }
  else if (param_1 == DAT_0801ff68) {
    RCC_APB1PeriphResetCmd(0x40000,1);
    uVar1 = 0x40000;
  }
  else if (param_1 == DAT_0801ff6c) {
    RCC_APB1PeriphResetCmd(0x80000,1);
    uVar1 = 0x80000;
  }
  else {
    if (param_1 != DAT_0801ff70) {
      assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_0801ff78,0x85,unaff_r7);
      return;
    }
    RCC_APB1PeriphResetCmd(0x100000,1);
    uVar1 = 0x100000;
  }
  RCC_APB1PeriphResetCmd(uVar1,0,unaff_r7);
  return;
}

// ===== 0801fd16 USART_Init

/* stm32f10x_usart.c */

void USART_Init(void)

{
  int iVar1;
  int iVar2;
  short sVar3;
  uint uVar4;
  ushort uVar5;
  uint *puVar6;
  uint uVar7;
  int unaff_r4;
  int unaff_r7;
  int unaff_r8;
  int unaff_r9;
  char in_ZR;
  bool bVar8;
  undefined8 uVar9;
  undefined1 auStack_30 [8];
  int local_28;
  int local_24;
  
  uVar9 = usart_frag_nop();
  puVar6 = (uint *)((ulonglong)uVar9 >> 0x20);
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == unaff_r8;
  }
  if (in_ZR == '\0') {
    bVar8 = unaff_r4 != unaff_r7;
    iVar1 = (int)uVar9;
    if (bVar8) {
      iVar1 = DAT_0801ff6c;
    }
    iVar2 = iVar1;
    if (bVar8 && unaff_r4 != iVar1) {
      iVar2 = DAT_0801ff70;
    }
    if ((bVar8 && unaff_r4 != iVar1) && unaff_r4 != iVar2) {
      usart_assert(iVar2,0xb8);
    }
  }
  uVar4 = *puVar6;
  if ((uVar4 == 0) || (DAT_0801ff74 <= uVar4)) {
    usart_assert(uVar4,0xb9);
  }
  sVar3 = (short)puVar6[1];
  if (sVar3 != 0 && sVar3 != 0x1000) {
    usart_assert(sVar3,0xba);
  }
  sVar3 = *(short *)((int)puVar6 + 6);
  if ((sVar3 != 0 && sVar3 != 0x1000) && (sVar3 != 0x2000 && sVar3 != 0x3000)) {
    usart_assert(sVar3,0xbb);
  }
  uVar4 = (uint)(ushort)puVar6[2];
  if ((uVar4 != 0 && uVar4 != 0x400) && uVar4 != 0x600) {
    uVar4 = usart_assert(uVar4,0xbc);
  }
  if (((*(ushort *)((int)puVar6 + 10) & 0xfff3) != 0) || (*(ushort *)((int)puVar6 + 10) == 0)) {
    usart_assert(uVar4,0xbd);
  }
  sVar3 = (short)puVar6[3];
  if (sVar3 != 0) {
    if ((sVar3 != 0x100 && sVar3 != 0x200) && sVar3 != 0x300) {
      usart_assert(sVar3,0xbe);
      sVar3 = (short)puVar6[3];
      if (sVar3 == 0) goto LAB_0801fdda;
    }
    if ((unaff_r4 != unaff_r9 && unaff_r4 != unaff_r8) && unaff_r4 != unaff_r7) {
      usart_assert(sVar3,0xc2);
    }
  }
LAB_0801fdda:
  *(ushort *)(unaff_r4 + 0x10) =
       *(ushort *)(unaff_r4 + 0x10) & 0xcfff | *(ushort *)((int)puVar6 + 6);
  *(ushort *)(unaff_r4 + 0xc) =
       *(ushort *)(unaff_r4 + 0xc) & 0xe9f3 | (ushort)puVar6[1] | (ushort)puVar6[2] |
       *(ushort *)((int)puVar6 + 10);
  *(ushort *)(unaff_r4 + 0x14) = *(ushort *)(unaff_r4 + 0x14) & 0xfcff | (ushort)puVar6[3];
  RCC_GetClocksFreq(auStack_30);
  if (unaff_r4 != unaff_r9) {
    local_24 = local_28;
  }
  if ((int)((uint)*(ushort *)(unaff_r4 + 0xc) << 0x10) < 0) {
    uVar4 = *puVar6 << 1;
  }
  else {
    uVar4 = *puVar6 << 2;
  }
  uVar4 = (uint)(local_24 * 0x19) / uVar4;
  uVar7 = uVar4 % 100;
  if ((int)((uint)*(ushort *)(unaff_r4 + 0xc) << 0x10) < 0) {
    uVar5 = (ushort)((uVar7 * 8 + 0x32) / 100) & 7;
  }
  else {
    uVar5 = (ushort)((uVar7 * 0x10 + 0x32) / 100) & 0xf;
  }
  *(ushort *)(unaff_r4 + 8) = (ushort)(uVar4 / 100 << 4) | uVar5;
  return;
}

// ===== 0801fe68 USART_Cmd

/* stm32f10x_usart.c (inferred from file order) */

void USART_Cmd(void)

{
  ushort uVar1;
  int iVar2;
  int extraout_r1;
  int unaff_r4;
  char in_ZR;
  
  usart_lit_2();
  if (in_ZR == '\0') {
    in_ZR = unaff_r4 == DAT_0801ff64;
  }
  if (in_ZR == '\0') {
    iVar2 = usart_lit_1();
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801ff6c;
      iVar2 = DAT_0801ff6c;
    }
    if (in_ZR == '\0') {
      in_ZR = unaff_r4 == DAT_0801ff70;
      iVar2 = DAT_0801ff70;
    }
    if (in_ZR == '\0') {
      usart_assert2(iVar2,0x162);
    }
  }
  if (extraout_r1 == 0) {
    uVar1 = *(ushort *)(unaff_r4 + 0xc) & 0xdfff;
  }
  else {
    if (extraout_r1 != 1) {
      usart_assert2(extraout_r1,0x163);
    }
    uVar1 = *(ushort *)(unaff_r4 + 0xc) | 0x2000;
  }
  *(ushort *)(unaff_r4 + 0xc) = uVar1;
  return;
}

// ===== 0801feba USART_DMACmd

/* stm32f10x_usart.c (inferred from file order) */

undefined4 USART_DMACmd(int param_1,uint param_2,int param_3,undefined4 param_4)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  char cVar5;
  
  bVar4 = param_1 == DAT_0801ff60;
  iVar2 = DAT_0801ff60;
  if (!bVar4) {
    iVar2 = DAT_0801ff64;
  }
  cVar5 = bVar4 || param_1 == iVar2;
  if (!bVar4 && param_1 != iVar2) {
    iVar2 = usart_lit_1();
    if (cVar5 == '\0') {
      cVar5 = param_1 == DAT_0801ff6c;
      iVar2 = DAT_0801ff6c;
    }
    if (cVar5 == '\0') {
      cVar5 = param_1 == DAT_0801ff70;
      iVar2 = DAT_0801ff70;
    }
    if (cVar5 == '\0') {
      usart_assert3(iVar2,0x1c3);
    }
  }
  uVar3 = 0xff3f;
  if (((param_2 & 0xff3f) != 0) || (uVar3 = 0, param_2 == 0)) {
    usart_assert3(uVar3,0x1c4);
  }
  if (param_3 == 0) {
    uVar1 = *(ushort *)(param_1 + 0x14) & ~(ushort)param_2;
  }
  else {
    if (param_3 != 1) {
      usart_assert3(param_3,0x1c5);
    }
    uVar1 = *(ushort *)(param_1 + 0x14) | (ushort)param_2;
  }
  *(ushort *)(param_1 + 0x14) = uVar1;
  return param_4;
}

// ===== 0801ff24 usart_lit_1

undefined4 usart_lit_1(void)

{
  return DAT_0801ff68;
}

// ===== 0801ff2c usart_assert

void usart_assert(void)

{
  assert_failed();
  return;
}

// ===== 0801ff32 usart_assert2

void usart_assert2(void)

{
  assert_failed();
  return;
}

// ===== 0801ff38 usart_lit_2

undefined4 usart_lit_2(void)

{
  return DAT_0801ff60;
}

// ===== 0801ff44 usart_assert3

void usart_assert3(void)

{
  assert_failed();
  return;
}

// ===== 0801ff4a usart_frag_nop

void usart_frag_nop(void)

{
  return;
}

