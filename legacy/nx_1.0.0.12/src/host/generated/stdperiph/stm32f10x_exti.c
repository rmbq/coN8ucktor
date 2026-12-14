/*
 * generated/stdperiph/stm32f10x_exti.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08022894 .. 0x08022a04
 */
#include "ghidra_types.h"

// ===== 08022894 EXTI_Init

/* stm32f10x_exti.c */

void EXTI_Init(uint *param_1)

{
  char cVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  
  cVar1 = (char)param_1[1];
  if (cVar1 != '\0' && cVar1 != '\x04') {
    exti_assert(cVar1,0x6a);
  }
  cVar1 = *(char *)((int)param_1 + 5);
  if ((cVar1 != '\b' && cVar1 != '\f') && cVar1 != '\x10') {
    exti_assert(cVar1,0x6b);
  }
  uVar2 = *param_1;
  if (((uVar2 & 0xfff00000) != 0) || (uVar2 == 0)) {
    exti_assert(uVar2,0x6c);
  }
  puVar4 = DAT_08022974;
  cVar1 = *(char *)((int)param_1 + 6);
  if ((cVar1 == '\0') ||
     ((cVar1 != '\x01' && (exti_assert(cVar1,0x6d), *(char *)((int)param_1 + 6) == '\0')))) {
    puVar4 = (uint *)((int)puVar4 + (uint)(byte)param_1[1]);
    uVar2 = *puVar4 & ~*param_1;
  }
  else {
    *puVar4 = *puVar4 & ~*param_1;
    puVar4[1] = puVar4[1] & ~*param_1;
    puVar3 = (uint *)((int)puVar4 + (uint)(byte)param_1[1]);
    *puVar3 = *puVar3 | *param_1;
    puVar4[2] = puVar4[2] & ~*param_1;
    puVar4[3] = puVar4[3] & ~*param_1;
    if (*(byte *)((int)param_1 + 5) == 0x10) {
      puVar4[2] = puVar4[2] | *param_1;
      puVar4[3] = puVar4[3] | *param_1;
      return;
    }
    puVar4 = (uint *)((int)puVar4 + (uint)*(byte *)((int)param_1 + 5));
    uVar2 = *puVar4 | *param_1;
  }
  *puVar4 = uVar2;
  return;
}

// ===== 0802293e exti_assert

void exti_assert(void)

{
  assert_failed();
  return;
}

// ===== 08022944 EXTI_StructInit

/* stm32f10x_exti.c */

void EXTI_StructInit(undefined4 *param_1)

{
  *param_1 = 0;
  *(undefined1 *)(param_1 + 1) = 0;
  *(undefined1 *)((int)param_1 + 5) = 0xc;
  *(undefined1 *)((int)param_1 + 6) = 0;
  return;
}

// ===== 08022954 exti_assert2

void exti_assert2(void)

{
  assert_failed(s__E__ISDT_Work_New_N8_16_24_Softw_0802297b + 1);
  return;
}

// ===== 0802295c EXTI_ClearITPendingBit

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stm32f10x_exti.c */

void EXTI_ClearITPendingBit(uint param_1)

{
  if (((param_1 & 0xfff00000) != 0) || (param_1 == 0)) {
    exti_assert2(param_1 & 0xfff00000,0xfc);
  }
  *_DAT_08022978 = param_1;
  return;
}

