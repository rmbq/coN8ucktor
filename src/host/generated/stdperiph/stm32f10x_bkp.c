/*
 * generated/stdperiph/stm32f10x_bkp.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801c2c0 .. 0x0801c4a0
 */
#include "ghidra_types.h"

// ===== 0801c2c0 BKP_TamperPinCmd

/* stm32f10x_bkp.c line 150 */

void BKP_TamperPinCmd(uint param_1)

{
  if (1 < param_1) {
    bkp_assert(param_1,0x96);
  }
  *DAT_0801c47c = param_1;
  return;
}

// ===== 0801c2d6 bkp_assert

void bkp_assert(void)

{
  assert_failed(s__E__ISDT_Work_New_N8_16_24_Softw_0801c487 + 1);
  return;
}

// ===== 0801c2de BKP_WriteBackupRegister

/* stm32f10x_bkp.c */

undefined4 *
BKP_WriteBackupRegister(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  
  if (((((((param_1 != 4 && param_1 != 8) && (param_1 != 0xc && param_1 != 0x10)) &&
         (param_1 != 0x14 && param_1 != 0x18)) &&
        (((param_1 != 0x1c && param_1 != 0x20 && (param_1 != 0x24 && param_1 != 0x28)) &&
         ((param_1 != 0x40 && param_1 != 0x44 &&
          ((param_1 != 0x48 && param_1 != 0x4c && (param_1 != 0x50 && param_1 != 0x54)))))))) &&
       ((param_1 != 0x58 && param_1 != 0x5c &&
        (((param_1 != 0x60 && param_1 != 100 && (param_1 != 0x68 && param_1 != 0x6c)) &&
         (param_1 != 0x70 && param_1 != 0x74)))))) &&
      (((param_1 != 0x78 && param_1 != 0x7c && (param_1 != 0x80 && param_1 != 0x84)) &&
       (((param_1 != 0x88 && param_1 != 0x8c &&
         ((param_1 != 0x90 && param_1 != 0x94 && (param_1 != 0x98 && param_1 != 0x9c)))) &&
        (param_1 != 0xa0 && param_1 != 0xa4)))))) &&
     (((param_1 != 0xa8 && param_1 != 0xac && (param_1 != 0xb0 && param_1 != 0xb4)) &&
      (param_1 != 0xb8 && param_1 != 0xbc)))) {
    bkp_assert(0,0xe3,param_3,param_4,0);
  }
  puVar1 = (undefined4 *)(param_1 + DAT_0801c480);
  *puVar1 = param_2;
  return puVar1;
}

// ===== 0801c3a6 BKP_ReadBackupRegister

/* stm32f10x_bkp.c */

undefined8
BKP_ReadBackupRegister(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  if (((((((param_1 != 4 && param_1 != 8) && (param_1 != 0xc && param_1 != 0x10)) &&
         (param_1 != 0x14 && param_1 != 0x18)) &&
        (((param_1 != 0x1c && param_1 != 0x20 && (param_1 != 0x24 && param_1 != 0x28)) &&
         ((param_1 != 0x40 && param_1 != 0x44 &&
          ((param_1 != 0x48 && param_1 != 0x4c && (param_1 != 0x50 && param_1 != 0x54)))))))) &&
       ((param_1 != 0x58 && param_1 != 0x5c &&
        (((param_1 != 0x60 && param_1 != 100 && (param_1 != 0x68 && param_1 != 0x6c)) &&
         (param_1 != 0x70 && param_1 != 0x74)))))) &&
      (((param_1 != 0x78 && param_1 != 0x7c && (param_1 != 0x80 && param_1 != 0x84)) &&
       (((param_1 != 0x88 && param_1 != 0x8c &&
         ((param_1 != 0x90 && param_1 != 0x94 && (param_1 != 0x98 && param_1 != 0x9c)))) &&
        (param_1 != 0xa0 && param_1 != 0xa4)))))) &&
     (((param_1 != 0xa8 && param_1 != 0xac && (param_1 != 0xb0 && param_1 != 0xb4)) &&
      (param_1 != 0xb8 && param_1 != 0xbc)))) {
    bkp_assert(0,0xf6,param_3,param_4,0);
  }
  return CONCAT44((ushort *)(param_1 + DAT_0801c480),(uint)*(ushort *)(param_1 + DAT_0801c480));
}

