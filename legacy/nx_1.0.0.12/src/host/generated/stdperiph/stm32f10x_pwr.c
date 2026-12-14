/*
 * generated/stdperiph/stm32f10x_pwr.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801c218 .. 0x0801c2c0
 */
#include "ghidra_types.h"

// ===== 0801c218 PWR_BackupAccessCmd

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stm32f10x_pwr.c line 127 */

void PWR_BackupAccessCmd(uint param_1)

{
  if (1 < param_1) {
    pwr_assert(param_1,0x7f);
  }
  *_DAT_0801c238 = param_1;
  return;
}

// ===== 0801c22e pwr_assert

void pwr_assert(void)

{
  assert_failed(s_BE__ISDT_Work_New_N8_16_24_Softw_0801c23b + 1);
  return;
}

