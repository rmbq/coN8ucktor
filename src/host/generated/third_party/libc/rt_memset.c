/*
 * generated/third_party/libc/rt_memset.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08022bf8 .. 0x08022c60
 */
#include "ghidra_types.h"

// ===== 08022bf8 __rt_memset

uint * __rt_memset(int param_1,uint param_2,uint param_3)

{
  undefined1 uVar1;
  undefined2 uVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  uVar5 = (param_3 & 0xff) << 8;
  uVar4 = param_3 & 0xff | uVar5;
  uVar5 = uVar4 | (param_3 & 0xffff00ff | uVar5) << 0x10;
  puVar3 = (uint *)(param_1 + param_2);
  uVar6 = (uint)puVar3 & 3;
  uVar1 = (undefined1)param_3;
  uVar2 = (undefined2)uVar4;
  if (uVar6 != 0) {
    uVar4 = param_2 - uVar6;
    if (param_2 < uVar6) {
      if (uVar4 + uVar6 != 0) {
        puVar3 = (uint *)((int)puVar3 + -1);
        *(undefined1 *)puVar3 = uVar1;
      }
      if (((uVar4 + uVar6) * 0x40000000 & 0x80000000) != 0) {
        puVar3 = (uint *)((int)puVar3 + -1);
        *(undefined1 *)puVar3 = uVar1;
      }
      return puVar3;
    }
    uVar6 = (uint)puVar3 & 2;
    if ((int)puVar3 * -0x80000000 < 0) {
      puVar3 = (uint *)((int)puVar3 + -1);
      *(undefined1 *)puVar3 = uVar1;
    }
    param_2 = uVar4;
    if (uVar6 != 0) {
      puVar3 = (uint *)((int)puVar3 + -2);
      *(undefined2 *)puVar3 = uVar2;
    }
  }
  do {
    uVar4 = param_2;
    if (0xf < uVar4) {
      puVar3[-1] = uVar5;
      puVar3[-2] = uVar5;
      puVar3[-3] = uVar5;
      puVar3[-4] = uVar5;
      puVar3 = puVar3 + -4;
    }
    param_2 = uVar4 - 0x10;
  } while (0xf < uVar4 && uVar4 - 0x10 != 0);
  if ((uVar4 & 8) != 0) {
    puVar3[-1] = uVar5;
    puVar3[-2] = uVar5;
    puVar3 = puVar3 + -2;
  }
  if ((int)(uVar4 << 0x1d) < 0) {
    puVar3 = puVar3 + -1;
    *puVar3 = uVar5;
  }
  if ((uVar4 & 2) != 0) {
    puVar3 = (uint *)((int)puVar3 + -2);
    *(undefined2 *)puVar3 = uVar2;
  }
  if ((int)(uVar4 << 0x1f) < 0) {
    puVar3 = (uint *)((int)puVar3 + -1);
    *(undefined1 *)puVar3 = uVar1;
  }
  return puVar3;
}

// ===== 08022c00 __rt_memset_body

undefined4 * __rt_memset_body(int param_1,uint param_2,undefined4 param_3)

{
  undefined1 uVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint uVar4;
  
  puVar2 = (undefined4 *)(param_1 + param_2);
  uVar4 = (uint)puVar2 & 3;
  uVar1 = (undefined1)param_3;
  if (uVar4 != 0) {
    uVar3 = param_2 - uVar4;
    if (param_2 < uVar4) {
      if (uVar3 + uVar4 != 0) {
        puVar2 = (undefined4 *)((int)puVar2 + -1);
        *(undefined1 *)puVar2 = uVar1;
      }
      if (((uVar3 + uVar4) * 0x40000000 & 0x80000000) != 0) {
        puVar2 = (undefined4 *)((int)puVar2 + -1);
        *(undefined1 *)puVar2 = uVar1;
      }
      return puVar2;
    }
    uVar4 = (uint)puVar2 & 2;
    if ((int)puVar2 * -0x80000000 < 0) {
      puVar2 = (undefined4 *)((int)puVar2 + -1);
      *(undefined1 *)puVar2 = uVar1;
    }
    param_2 = uVar3;
    if (uVar4 != 0) {
      puVar2 = (undefined4 *)((int)puVar2 + -2);
      *(short *)puVar2 = (short)param_3;
    }
  }
  do {
    uVar4 = param_2;
    if (0xf < uVar4) {
      puVar2[-1] = param_3;
      puVar2[-2] = param_3;
      puVar2[-3] = param_3;
      puVar2[-4] = param_3;
      puVar2 = puVar2 + -4;
    }
    param_2 = uVar4 - 0x10;
  } while (0xf < uVar4 && uVar4 - 0x10 != 0);
  if ((uVar4 & 8) != 0) {
    puVar2[-1] = param_3;
    puVar2[-2] = param_3;
    puVar2 = puVar2 + -2;
  }
  if ((int)(uVar4 << 0x1d) < 0) {
    puVar2 = puVar2 + -1;
    *puVar2 = param_3;
  }
  if ((uVar4 & 2) != 0) {
    puVar2 = (undefined4 *)((int)puVar2 + -2);
    *(short *)puVar2 = (short)param_3;
  }
  if ((int)(uVar4 << 0x1f) < 0) {
    puVar2 = (undefined4 *)((int)puVar2 + -1);
    *(undefined1 *)puVar2 = uVar1;
  }
  return puVar2;
}

