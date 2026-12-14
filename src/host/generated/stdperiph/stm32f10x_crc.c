/*
 * generated/stdperiph/stm32f10x_crc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08022bd8 .. 0x08022bf8
 */
#include "ghidra_types.h"

// ===== 08022bd8 CRC_ResetDR

/* stm32f10x_crc.c */

void CRC_ResetDR(void)

{
  *DAT_08022bf0 = 1;
  return;
}

// ===== 08022be0 CRC_CalcCRC

/* stm32f10x_crc.c */

undefined4 CRC_CalcCRC(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08022bf4;
  *DAT_08022bf4 = param_1;
  return *puVar1;
}

