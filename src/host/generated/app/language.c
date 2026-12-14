/*
 * app/language.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001a748 Lang_GetString

/* callgraph 0.62 from 0x08012a10 */

undefined * Lang_GetString(uint param_1)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = DAT_0001a770;
  if (7 < *(byte *)(DAT_0001a770 + 8)) {
    *(undefined1 *)(DAT_0001a770 + 8) = 0;
  }
  iVar2 = *(int *)(DAT_0001a774 + (uint)*(byte *)(iVar2 + 8) * 4);
  puVar1 = &DAT_0001a76c;
  if ((iVar2 != 0) && (param_1 < 0x29)) {
    puVar1 = *(undefined **)(iVar2 + param_1 * 4);
  }
  return puVar1;
}

