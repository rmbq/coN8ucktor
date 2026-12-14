/*
 * generated/startup/keil_runtime.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08009ee8 .. 0x0800a064
 */
#include "ghidra_types.h"

// ===== 08009ee8 __scatterload_zeroinit

void __scatterload_zeroinit(uint *param_1)

{
  uint *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  int unaff_r9;
  
  while( true ) {
    puVar1 = param_1 + 1;
    uVar5 = *param_1;
    if (uVar5 == 0) break;
    param_1 = param_1 + 2;
    puVar2 = (undefined4 *)*puVar1;
    if ((int)puVar2 << 0x1f < 0) {
      puVar2 = (undefined4 *)(unaff_r9 + -1 + (int)puVar2);
    }
    do {
      uVar4 = uVar5;
      puVar3 = puVar2;
      puVar2 = puVar3 + 1;
      *puVar3 = 0;
      uVar5 = uVar4 - 4;
    } while (3 < uVar4 - 4);
    if ((int)(uVar4 << 0x1e) < 0) {
      *(undefined2 *)puVar2 = 0;
      puVar2 = (undefined4 *)((int)puVar3 + 6);
    }
    if ((int)(uVar4 << 0x1f) < 0) {
      *(undefined1 *)puVar2 = 0;
    }
  }
  return;
}

// ===== 08009f1e __scatterload_zeroinit

/* Keil */

void __scatterload_zeroinit(uint *param_1)

{
  uint *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint uVar5;
  int unaff_r9;
  
  while( true ) {
    puVar1 = param_1 + 1;
    uVar5 = *param_1;
    if (uVar5 == 0) break;
    param_1 = param_1 + 2;
    puVar2 = (undefined4 *)*puVar1;
    if ((int)puVar2 << 0x1f < 0) {
      puVar2 = (undefined4 *)(unaff_r9 + -1 + (int)puVar2);
    }
    do {
      uVar4 = uVar5;
      puVar3 = puVar2;
      puVar2 = puVar3 + 1;
      *puVar3 = 0;
      uVar5 = uVar4 - 4;
    } while (3 < uVar4 - 4);
    if ((int)(uVar4 << 0x1e) < 0) {
      *(undefined2 *)puVar2 = 0;
      puVar2 = (undefined4 *)((int)puVar3 + 6);
    }
    if ((int)(uVar4 << 0x1f) < 0) {
      *(undefined1 *)puVar2 = 0;
    }
  }
  return;
}

// ===== 08009f28 __decompress

/* Keil RLE */

int * __decompress(int *param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int unaff_r9;
  
  pcVar6 = (char *)param_1[2];
  pcVar2 = (char *)(*param_1 + (int)param_1);
  pcVar5 = pcVar2 + ((uint)param_1[1] >> 1);
  if (param_1[1] << 0x1f < 0) {
    pcVar6 = pcVar6 + unaff_r9;
  }
LAB_08009f3c:
  do {
    if (pcVar2 == pcVar5) {
      return param_1 + 3;
    }
    iVar4 = (int)*pcVar2;
    pcVar3 = pcVar2 + 1;
    do {
      pcVar2 = pcVar3 + 1;
      cVar1 = *pcVar3;
      pcVar3 = pcVar6;
      while( true ) {
        pcVar6 = pcVar3 + 1;
        *pcVar3 = cVar1;
        if (-1 < iVar4) break;
        iVar4 = iVar4 + 1;
        pcVar3 = pcVar6;
        if (iVar4 == 0) goto LAB_08009f3c;
      }
      iVar4 = iVar4 + -1;
      pcVar3 = pcVar2;
    } while (-1 < iVar4);
  } while( true );
}

// ===== 08009f60 __scatterload

/* Keil */

void __scatterload(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)((int)&DAT_08009f84 + DAT_08009f84);
  for (piVar1 = (int *)((int)&DAT_08009f80 + DAT_08009f80); piVar1 != piVar2;
      piVar1 = (int *)(*(code *)((int)piVar1 + *piVar1))(piVar1 + 1)) {
  }
  return;
}

// ===== 0800a000 __rt_entry

/* runs __scatterload then main */

undefined4 __rt_entry(void)

{
  int iVar1;
  
  iVar1 = __rt_lib_init();
  if (iVar1 != 0) {
    __scatterload();
  }
  main(0);
  exit();
  return 1;
}

// ===== 0800a01a __rt_lib_init

undefined4 __rt_lib_init(void)

{
  return 1;
}

// ===== 0800a01e exit

void exit(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}

// ===== 0800a024 exit

void exit(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}

// ===== 0800a030 _sys_exit

/* semihosting BKPT 0xAB */

void _sys_exit(void)

{
  do {
    software_bkpt(0xab);
  } while( true );
}

