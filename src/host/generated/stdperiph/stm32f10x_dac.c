/*
 * generated/stdperiph/stm32f10x_dac.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08023604 .. 0x0802386c
 */
#include "ghidra_types.h"

// ===== 08023604 DAC_Init

/* stm32f10x_dac.c */

void DAC_Init(uint param_1,uint *param_2)

{
  uint uVar1;
  
  uVar1 = *param_2;
  if ((((uVar1 != 0 && uVar1 != 4) && (uVar1 != 0xc && uVar1 != 0x14)) &&
      (uVar1 != 0x1c && uVar1 != 0x24)) && ((uVar1 != 0x2c && uVar1 != 0x34) && uVar1 != 0x3c)) {
    dac_assert(uVar1,0x79);
  }
  uVar1 = param_2[1];
  if ((uVar1 != 0 && uVar1 != 0x40) && uVar1 != 0x80) {
    dac_assert(uVar1,0x7a);
  }
  uVar1 = param_2[2];
  if ((((uVar1 != 0 && uVar1 != 0x100) && (uVar1 != 0x200 && uVar1 != 0x300)) &&
      ((uVar1 != 0x400 && uVar1 != 0x500 &&
       ((uVar1 != 0x600 && uVar1 != 0x700 && (uVar1 != 0x800 && uVar1 != 0x900)))))) &&
     (uVar1 != 0xa00 && uVar1 != 0xb00)) {
    dac_assert(uVar1,0x7b);
  }
  uVar1 = param_2[3];
  if (uVar1 != 0 && uVar1 != 2) {
    dac_assert(uVar1,0x7c);
  }
  *DAT_080237e0 =
       *DAT_080237e0 & ~(0xffe << (param_1 & 0xff)) |
       (*param_2 | param_2[1] | param_2[2] | param_2[3]) << (param_1 & 0xff);
  return;
}

// ===== 080236ca DAC_StructInit

/* stm32f10x_dac.c */

void DAC_StructInit(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}

// ===== 080236d6 DAC_Cmd

/* stm32f10x_dac.c */

undefined4 DAC_Cmd(uint *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  uint unaff_r7;
  char cVar3;
  
  if (param_1 != (uint *)0x0 && param_1 != (uint *)&MemManage) {
    dac_assert(param_1,0xb0);
  }
  cVar3 = '\0';
  uVar1 = dac_frag_nop();
  if (cVar3 == '\0') {
    if (param_2 != 1) {
      dac_assert(uVar1,0xb1);
    }
    uVar2 = *param_1 | unaff_r7;
  }
  else {
    uVar2 = *param_1 & ~unaff_r7;
  }
  *param_1 = uVar2;
  return param_4;
}

// ===== 0802370c dac_frag_nop

void dac_frag_nop(void)

{
  return;
}

// ===== 08023756 dac_assert

void dac_assert(void)

{
  assert_failed();
  return;
}

// ===== 0802375c DAC_SetChannel1Data

/* stm32f10x_dac.c line 347 */

undefined8 DAC_SetChannel1Data(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 extraout_r2;
  undefined4 extraout_r3;
  undefined4 uVar2;
  undefined4 uStack_14;
  
  uVar2 = 0;
  if ((param_1 != 0 && param_1 != 4) && param_1 != 8) {
    dac_assert(0,0x15b,param_3,param_4,0);
    param_3 = extraout_r2;
    param_4 = extraout_r3;
  }
  if (0xfff0 < param_2) {
    dac_assert(0xfff1,0x15c,param_3,param_4,uVar2);
  }
  piVar1 = (int *)(param_1 + 8 + DAT_080237e0);
  *piVar1 = param_2;
  return CONCAT44(uStack_14,piVar1);
}

// ===== 08023798 DAC_SetChannel2Data

/* stm32f10x_dac.c line 372 */

undefined8 DAC_SetChannel2Data(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 extraout_r2;
  undefined4 extraout_r3;
  undefined4 uVar2;
  undefined4 uStack_14;
  
  uVar2 = 0;
  if ((param_1 != 0 && param_1 != 4) && param_1 != 8) {
    dac_assert(0,0x174,param_3,param_4,0);
    param_3 = extraout_r2;
    param_4 = extraout_r3;
  }
  if (0xfff0 < param_2) {
    dac_assert(0xfff1,0x175,param_3,param_4,uVar2);
  }
  piVar1 = (int *)(param_1 + 0x14 + DAT_080237e0);
  *piVar1 = param_2;
  return CONCAT44(uStack_14,piVar1);
}

