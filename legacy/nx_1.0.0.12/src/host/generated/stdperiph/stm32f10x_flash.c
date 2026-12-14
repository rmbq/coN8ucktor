/*
 * generated/stdperiph/stm32f10x_flash.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x080204d4 .. 0x08020650
 */
#include "ghidra_types.h"

// ===== 080204d4 FLASH_EraseStart_frag

int FLASH_EraseStart_frag(void)

{
  int iVar1;
  uint *unaff_r4;
  int iVar2;
  
  *unaff_r4 = *unaff_r4 | 0x40;
  iVar2 = 0xb0000;
  iVar1 = FLASH_GetBank1Status();
  while (iVar1 == 1) {
    if (iVar2 == 0) goto LAB_080205c2;
    iVar1 = FLASH_GetBank1Status();
    iVar2 = iVar2 + -1;
  }
  if (iVar2 == 0) {
LAB_080205c2:
    iVar1 = 5;
  }
  return iVar1;
}

// ===== 080204dc FLASH_WaitForLastOperation

int FLASH_WaitForLastOperation(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xb0000;
  iVar1 = FLASH_GetBank1Status();
  while (iVar1 == 1) {
    if (iVar2 == 0) goto LAB_080205c2;
    iVar1 = FLASH_GetBank1Status();
    iVar2 = iVar2 + -1;
  }
  if (iVar2 == 0) {
LAB_080205c2:
    iVar1 = 5;
  }
  return iVar1;
}

// ===== 080204e2 FLASH_ProgramWord

/* stm32f10x_flash.c */

void FLASH_ProgramWord(undefined2 *param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  uint *unaff_r6;
  char in_CY;
  
  uVar1 = flash_frag_addr();
  if (in_CY != '\0') {
    flash_assert(uVar1,0x2af);
  }
  iVar2 = FLASH_WaitForProgram();
  if (iVar2 == 4) {
    flash_set_PG();
    *param_1 = (short)param_2;
    iVar2 = FLASH_WaitForProgram();
    if (iVar2 == 4) {
      FLASH_ProgramHalf_frag(param_2 >> 0x10,param_1 + 1);
    }
    *unaff_r6 = *unaff_r6 & 0x1ffe;
  }
  return;
}

// ===== 08020528 flash_frag_addr

undefined8 flash_frag_addr(void)

{
  int unaff_r5;
  
  return CONCAT44(DAT_080205a0,unaff_r5 + -0x8000000);
}

// ===== 08020532 flash_set_PG

void flash_set_PG(void)

{
  *DAT_0802059c = *DAT_0802059c | 1;
  return;
}

// ===== 0802053e flash_assert

void flash_assert(void)

{
  assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_080205c8);
  return;
}

// ===== 08020546 FLASH_ProgramHalf_frag

int FLASH_ProgramHalf_frag(undefined2 param_1,undefined2 *param_2)

{
  int iVar1;
  int iVar2;
  
  *param_2 = param_1;
  iVar2 = 0x2000;
  iVar1 = FLASH_GetBank1Status();
  while (iVar1 == 1) {
    if (iVar2 == 0) goto LAB_080205c2;
    iVar1 = FLASH_GetBank1Status();
    iVar2 = iVar2 + -1;
  }
  if (iVar2 == 0) {
LAB_080205c2:
    iVar1 = 5;
  }
  return iVar1;
}

// ===== 08020548 FLASH_WaitForProgram

int FLASH_WaitForProgram(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x2000;
  iVar1 = FLASH_GetBank1Status();
  while (iVar1 == 1) {
    if (iVar2 == 0) goto LAB_080205c2;
    iVar1 = FLASH_GetBank1Status();
    iVar2 = iVar2 + -1;
  }
  if (iVar2 == 0) {
LAB_080205c2:
    iVar1 = 5;
  }
  return iVar1;
}

// ===== 0802054e FLASH_ClearFlag

/* stm32f10x_flash.c line 1462 */

void FLASH_ClearFlag(uint param_1)

{
  if (((param_1 & 0xffffffca) != 0) || (param_1 == 0)) {
    flash_assert(0xffffffca,0x5b6);
  }
  *DAT_080205a4 = param_1;
  return;
}

// ===== 0802056a FLASH_GetBank1Status

/* stm32f10x_flash.c */

undefined4 FLASH_GetBank1Status(void)

{
  undefined4 uVar1;
  
  uVar1 = 4;
  if (*DAT_080205a4 << 0x1f < 0) {
    return 1;
  }
  if (*DAT_080205a4 << 0x1d < 0) {
    return 2;
  }
  if (*DAT_080205a4 << 0x1b < 0) {
    uVar1 = 3;
  }
  return uVar1;
}

