/*
 * generated/third_party/libc/libc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801155c .. 0x080118c2
 */
#include "ghidra_types.h"

// ===== 0801155c memcpy

/* __aeabi_memcpy */

void memcpy(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  bool bVar10;
  
  while( true ) {
    if (param_3 == 0) {
      return;
    }
    if (((uint)param_2 & 3) == 0) break;
    param_3 = param_3 - 1;
    *(undefined1 *)param_1 = *(undefined1 *)param_2;
    param_2 = (undefined4 *)((int)param_2 + 1);
    param_1 = (undefined4 *)((int)param_1 + 1);
  }
  if (((uint)param_1 & 3) == 0) {
    while (uVar5 = param_3 - 0x10, 0xf < param_3) {
      uVar6 = *param_2;
      uVar7 = param_2[1];
      uVar8 = param_2[2];
      uVar9 = param_2[3];
      param_2 = param_2 + 4;
      *param_1 = uVar6;
      param_1[1] = uVar7;
      param_1[2] = uVar8;
      param_1[3] = uVar9;
      param_1 = param_1 + 4;
      param_3 = uVar5;
    }
    bVar10 = (int)(param_3 << 0x1d) < 0;
    if ((uVar5 & 8) != 0) {
      uVar6 = *param_2;
      uVar7 = param_2[1];
      param_2 = param_2 + 2;
      *param_1 = uVar6;
      param_1[1] = uVar7;
      param_1 = param_1 + 2;
    }
  }
  else {
    while (uVar5 = param_3 - 8, 7 < param_3) {
      uVar6 = *param_2;
      uVar7 = param_2[1];
      param_2 = param_2 + 2;
      puVar3 = param_1 + 1;
      *param_1 = uVar6;
      param_1 = param_1 + 2;
      *puVar3 = uVar7;
      param_3 = uVar5;
    }
    bVar10 = (int)(param_3 << 0x1d) < 0;
  }
  puVar1 = param_1;
  puVar3 = param_2;
  if (bVar10) {
    puVar3 = param_2 + 1;
    puVar1 = param_1 + 1;
    *param_1 = *param_2;
  }
  puVar2 = puVar1;
  puVar4 = puVar3;
  if ((uVar5 & 2) != 0) {
    puVar4 = (undefined4 *)((int)puVar3 + 2);
    puVar2 = (undefined4 *)((int)puVar1 + 2);
    *(undefined2 *)puVar1 = *(undefined2 *)puVar3;
  }
  if ((int)(uVar5 << 0x1f) < 0) {
    *(undefined1 *)puVar2 = *(undefined1 *)puVar4;
  }
  return;
}

// ===== 0801157c __aeabi_memcpy4

/* word-aligned memcpy */

void __aeabi_memcpy4(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  while (uVar1 = param_3 - 0x10, 0xf < param_3) {
    uVar6 = *param_2;
    uVar7 = param_2[1];
    uVar8 = param_2[2];
    uVar9 = param_2[3];
    param_2 = param_2 + 4;
    *param_1 = uVar6;
    param_1[1] = uVar7;
    param_1[2] = uVar8;
    param_1[3] = uVar9;
    param_1 = param_1 + 4;
    param_3 = uVar1;
  }
  if ((uVar1 & 8) != 0) {
    uVar6 = *param_2;
    uVar7 = param_2[1];
    param_2 = param_2 + 2;
    *param_1 = uVar6;
    param_1[1] = uVar7;
    param_1 = param_1 + 2;
  }
  puVar2 = param_1;
  puVar4 = param_2;
  if ((int)(param_3 << 0x1d) < 0) {
    puVar4 = param_2 + 1;
    puVar2 = param_1 + 1;
    *param_1 = *param_2;
  }
  puVar3 = puVar2;
  puVar5 = puVar4;
  if ((uVar1 & 2) != 0) {
    puVar5 = (undefined4 *)((int)puVar4 + 2);
    puVar3 = (undefined4 *)((int)puVar2 + 2);
    *(undefined2 *)puVar2 = *(undefined2 *)puVar4;
  }
  if ((int)(param_3 << 0x1f) < 0) {
    *(undefined1 *)puVar3 = *(undefined1 *)puVar5;
  }
  return;
}

// ===== 08011618 _printf_putc

int * _printf_putc(int *param_1,undefined1 param_2)

{
  if (param_1 == (int *)0x0) {
    return (int *)0x0;
  }
  *(undefined1 *)*param_1 = param_2;
  *param_1 = *param_1 + 1;
  return param_1;
}

// ===== 0801162e _printf_pad

int _printf_pad(undefined4 param_1,char *param_2,int param_3,int param_4)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = 0;
  uVar4 = 0x20;
  if (0 < param_3) {
    iVar1 = 0;
    for (pcVar2 = param_2; *pcVar2 != '\0'; pcVar2 = pcVar2 + 1) {
      iVar1 = iVar1 + 1;
    }
    if (iVar1 < param_3) {
      param_3 = param_3 - iVar1;
    }
    else {
      param_3 = 0;
    }
    if (param_4 << 0x1e < 0) {
      uVar4 = 0x30;
    }
  }
  if (-1 < param_4 << 0x1f) {
    for (; 0 < param_3; param_3 = param_3 + -1) {
      _printf_putc(param_1,uVar4);
      iVar3 = iVar3 + 1;
    }
  }
  for (; *param_2 != '\0'; param_2 = param_2 + 1) {
    _printf_putc(param_1,(int)*param_2);
    iVar3 = iVar3 + 1;
  }
  for (; 0 < param_3; param_3 = param_3 + -1) {
    _printf_putc(param_1,uVar4);
    iVar3 = iVar3 + 1;
  }
  return iVar3;
}

// ===== 080116ae _printf_int

int _printf_int(undefined4 param_1,uint param_2,uint param_3,int param_4,int param_5,int param_6,
               int param_7)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  undefined1 local_28;
  undefined1 local_27;
  char local_1e [6];
  
  bVar1 = false;
  iVar3 = 0;
  if (param_2 == 0) {
    local_28 = 0x30;
    local_27 = 0;
    iVar2 = _printf_pad(param_1,&local_28,param_5,param_6);
  }
  else {
    if (((param_4 != 0) && (param_3 == 10)) && ((int)param_2 < 0)) {
      bVar1 = true;
      param_2 = -param_2;
    }
    pcVar4 = local_1e + 1;
    local_1e[1] = 0;
    while (param_2 != 0) {
      iVar2 = param_2 - param_3 * (param_2 / param_3);
      if (9 < iVar2) {
        iVar2 = iVar2 + param_7 + -0x3a;
      }
      pcVar4 = pcVar4 + -1;
      *pcVar4 = (char)iVar2 + '0';
      param_2 = param_2 / param_3;
    }
    if (bVar1) {
      if ((param_5 == 0) || (-1 < param_6 << 0x1e)) {
        pcVar4 = pcVar4 + -1;
        *pcVar4 = '-';
      }
      else {
        _printf_putc(param_1,0x2d);
        iVar3 = 1;
        param_5 = param_5 + -1;
      }
    }
    iVar2 = _printf_pad(param_1,pcVar4,param_5,param_6);
    iVar2 = iVar2 + iVar3;
  }
  return iVar2;
}

// ===== 08011756 _printf_core

/* vsprintf engine ("(null)" for NULL %s) */

int _printf_core(undefined4 *param_1,char *param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  int iVar7;
  undefined1 local_1c;
  undefined1 local_1b;
  
  iVar7 = 0;
  while (*param_2 != '\0') {
    pcVar6 = param_2;
    if (*param_2 == '%') {
      uVar5 = 0;
      iVar4 = 0;
      pcVar6 = param_2 + 1;
      cVar1 = *pcVar6;
      if (cVar1 == '\0') break;
      if (cVar1 == '%') goto LAB_08011764;
      if (cVar1 == '-') {
        pcVar6 = param_2 + 2;
        uVar5 = 1;
      }
      for (; *pcVar6 == '0'; pcVar6 = pcVar6 + 1) {
        uVar5 = uVar5 | 2;
      }
      for (; iVar2 = (int)*pcVar6, iVar2 - 0x30U < 10; pcVar6 = pcVar6 + 1) {
        iVar4 = (int)*pcVar6 + iVar4 * 10 + -0x30;
      }
      if (iVar2 == 0x73) {
        pcVar3 = (char *)*param_3;
        if (pcVar3 == (char *)0x0) {
          pcVar3 = s__null__080118a8;
        }
        iVar4 = _printf_pad(param_1,pcVar3);
        iVar7 = iVar4 + iVar7;
        param_3 = param_3 + 1;
      }
      else if (iVar2 == 100) {
        iVar4 = _printf_int(param_1,*param_3,10,1,iVar4,uVar5,0x61);
        iVar7 = iVar4 + iVar7;
        param_3 = param_3 + 1;
      }
      else if (iVar2 == 0x78) {
        iVar4 = _printf_int(param_1,*param_3,0x10,0,iVar4,uVar5,0x61);
        iVar7 = iVar4 + iVar7;
        param_3 = param_3 + 1;
      }
      else if (iVar2 == 0x58) {
        iVar4 = _printf_int(param_1,*param_3,0x10,0,iVar4,uVar5,0x41);
        iVar7 = iVar4 + iVar7;
        param_3 = param_3 + 1;
      }
      else if (iVar2 == 0x75) {
        iVar4 = _printf_int(param_1,*param_3,10,0,iVar4,uVar5,0x61);
        iVar7 = iVar4 + iVar7;
        param_3 = param_3 + 1;
      }
      else if (iVar2 == 99) {
        local_1c = (undefined1)*param_3;
        local_1b = 0;
        iVar4 = _printf_pad(param_1,&local_1c);
        iVar7 = iVar4 + iVar7;
        param_3 = param_3 + 1;
      }
    }
    else {
LAB_08011764:
      _printf_putc(param_1,(int)*pcVar6);
      iVar7 = iVar7 + 1;
    }
    param_2 = pcVar6 + 1;
  }
  if (param_1 != (undefined4 *)0x0) {
    *(undefined1 *)*param_1 = 0;
  }
  return iVar7;
}

// ===== 08011884 sprintf

/* sprintf(buf, fmt, ...) */

void sprintf(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_c = param_1;
  uStack_8 = param_3;
  uStack_4 = param_4;
  _printf_core(&uStack_c,param_2,&uStack_8);
  return;
}

// ===== 08011894 vsprintf

void vsprintf(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_8 = param_1;
  uStack_4 = param_4;
  _printf_core(&uStack_8,param_3,&uStack_4);
  return;
}

// ===== 080118b0 abs

int abs(int param_1)

{
  if (param_1 < 0) {
    param_1 = -param_1;
  }
  return param_1;
}

