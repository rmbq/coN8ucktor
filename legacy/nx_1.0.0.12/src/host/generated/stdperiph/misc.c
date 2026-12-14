/*
 * generated/stdperiph/misc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08021f14 .. 0x08022000
 */
#include "ghidra_types.h"

// ===== 08021f14 NVIC_PriorityGroupConfig

/* misc.c */

void NVIC_PriorityGroupConfig(uint param_1)

{
  if ((param_1 != 0x700 && param_1 != 0x600) &&
     ((param_1 != 0x500 && param_1 != 0x400) && param_1 != 0x300)) {
    assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_08021fe0,99);
  }
  *DAT_08021fd0 = DAT_08021fcc | param_1;
  return;
}

// ===== 08021f48 NVIC_Init

/* misc.c */

void NVIC_Init(byte *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if (1 < param_1[3]) {
    assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_08021fe0,0x75);
  }
  if (0xf < param_1[1]) {
    assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_08021fe0,0x76);
  }
  if (0xf < param_1[2]) {
    assert_failed(s_E__ISDT_Work_New_N8_16_24_Softwa_08021fe0,0x77);
  }
  uVar1 = (uint)*param_1;
  if (param_1[3] == 0) {
    iVar3 = DAT_08021fdc;
  }
  else {
    uVar2 = 0x700 - (*DAT_08021fd0 & 0x700) >> 8;
    *(char *)(DAT_08021fd4 + uVar1) =
         (char)((0xfU >> (uVar2 & 0xff) & (uint)param_1[2] | (uint)param_1[1] << (4 - uVar2 & 0xff))
               << 4);
    uVar1 = (uint)*param_1;
    iVar3 = DAT_08021fd8;
  }
  *(int *)(iVar3 + (uVar1 >> 5) * 4) = 1 << (uVar1 & 0x1f);
  return;
}

