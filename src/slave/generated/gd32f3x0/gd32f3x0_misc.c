/*
 * generated/gd32f3x0/gd32f3x0_misc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08007744 .. 0x080077d8
 */
#include "ghidra_types.h"

// ===== 08007744 nvic_irq_enable

void nvic_irq_enable(uint param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 0;
  if ((*DAT_080077cc & 0x700) == 0x700) {
    iVar2 = 4;
  }
  else if ((*DAT_080077cc & 0x700) == 0x600) {
    iVar1 = 1;
    iVar2 = 3;
  }
  else if ((*DAT_080077cc & 0x700) == 0x500) {
    iVar1 = 2;
    iVar2 = 2;
  }
  else if ((*DAT_080077cc & 0x700) == 0x400) {
    iVar1 = 3;
    iVar2 = 1;
  }
  else if ((*DAT_080077cc & 0x700) == 0x300) {
    iVar1 = 4;
  }
  *(char *)(DAT_080077d0 + param_1) =
       (char)((param_2 << (4U - iVar1 & 0xff) | param_3 & 0xfU >> (4U - iVar2 & 0xff)) << 4);
  *(int *)(DAT_080077d4 + ((int)param_1 >> 5) * 4) = 1 << (param_1 & 0x1f);
  return;
}

