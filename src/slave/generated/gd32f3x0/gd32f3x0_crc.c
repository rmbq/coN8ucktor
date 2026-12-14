/*
 * generated/gd32f3x0/gd32f3x0_crc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08008a98 .. 0x08008ac0
 */
#include "ghidra_types.h"

// ===== 08008a98 crc_data_register_reset

void crc_data_register_reset(void)

{
  *DAT_08008ab8 = *DAT_08008ab8 | 1;
  return;
}

// ===== 08008aaa crc_single_data_calculate

undefined4 crc_single_data_calculate(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08008ab4;
  *DAT_08008ab4 = param_1;
  return *puVar1;
}

