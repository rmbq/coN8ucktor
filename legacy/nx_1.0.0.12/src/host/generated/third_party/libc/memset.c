/*
 * generated/third_party/libc/memset.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x080135b0 .. 0x080135ea
 */
#include "ghidra_types.h"

// ===== 080135b0 memset

/* __aeabi_memset */

uint * memset(uint *param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  
  uVar5 = (param_3 & 0xff) << 8;
  uVar1 = param_3 & 0xff | uVar5;
  uVar5 = uVar1 | (param_3 & 0xffff00ff | uVar5) << 0x10;
  do {
    uVar4 = param_2;
    if (0xf < uVar4) {
      *param_1 = uVar5;
      param_1[1] = uVar5;
      param_1[2] = uVar5;
      param_1[3] = uVar5;
      param_1 = param_1 + 4;
    }
    param_2 = uVar4 - 0x10;
  } while (0xf < uVar4 && uVar4 - 0x10 != 0);
  if ((uVar4 & 8) != 0) {
    *param_1 = uVar5;
    param_1[1] = uVar5;
    param_1 = param_1 + 2;
  }
  puVar3 = param_1;
  if ((int)(uVar4 << 0x1d) < 0) {
    puVar3 = param_1 + 1;
    *param_1 = uVar5;
  }
  puVar2 = puVar3;
  if ((uVar4 & 2) != 0) {
    puVar2 = (uint *)((int)puVar3 + 2);
    *(short *)puVar3 = (short)uVar1;
  }
  puVar3 = puVar2;
  if ((int)(uVar4 << 0x1f) < 0) {
    puVar3 = (uint *)((int)puVar2 + 1);
    *(char *)puVar2 = (char)param_3;
  }
  return puVar3;
}

