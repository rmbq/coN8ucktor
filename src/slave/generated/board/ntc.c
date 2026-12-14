/*
 * generated/board/ntc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08007b4c .. 0x08007bf4
 */
#include "ghidra_types.h"

// ===== 08007b4c Ntc_AdcToCelsius

/* table lookup, -20 .. 120 C */

int Ntc_AdcToCelsius(uint param_1)

{
  char cVar1;
  byte *pbVar2;
  int iVar3;
  
  pbVar2 = &DAT_08007b78;
  iVar3 = 0;
  while( true ) {
    cVar1 = (char)iVar3;
    if (0x78 < cVar1) {
      return 0x78;
    }
    if (*pbVar2 <= param_1) break;
    pbVar2 = pbVar2 + 1;
    iVar3 = cVar1 + 1;
  }
  return (int)(char)(cVar1 + -0x14);
}

