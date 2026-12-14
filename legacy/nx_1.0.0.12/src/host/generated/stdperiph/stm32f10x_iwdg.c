/*
 * generated/stdperiph/stm32f10x_iwdg.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08023194 .. 0x08023220
 */
#include "ghidra_types.h"

// ===== 08023194 IWDG_WriteAccessCmd

/* stm32f10x_iwdg.c */

void IWDG_WriteAccessCmd(int param_1)

{
  if ((param_1 != 0x5555) && (param_1 != 0)) {
    iwdg_assert(param_1,0x5f);
  }
  *DAT_0802320c = param_1;
  return;
}

// ===== 080231b0 IWDG_SetPrescaler

/* stm32f10x_iwdg.c */

void IWDG_SetPrescaler(uint param_1)

{
  if (((1 < param_1) && (param_1 != 2 && param_1 != 3)) &&
     ((param_1 != 4 && param_1 != 5) && param_1 != 6)) {
    iwdg_assert(param_1,0x73);
  }
  *DAT_08023210 = param_1;
  return;
}

// ===== 080231d8 IWDG_SetReload

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stm32f10x_iwdg.c */

void IWDG_SetReload(int param_1)

{
  if (0xfff < param_1) {
    iwdg_assert(param_1,0x80);
  }
  *_DAT_08023214 = param_1;
  return;
}

// ===== 080231ee iwdg_assert

void iwdg_assert(void)

{
  assert_failed(s__E__ISDT_Work_New_N8_16_24_Softw_08023217 + 1);
  return;
}

// ===== 080231f6 IWDG_ReloadCounter

/* stm32f10x_iwdg.c (watchdog kick) */

void IWDG_ReloadCounter(void)

{
  *DAT_0802320c = 0xaaaa;
  return;
}

