/*
 * third_party/libc/libc.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001942a _printf_pad

int _printf_pad(undefined4 param_1,char *param_2,int param_3,int param_4)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  
  iVar3 = 0;
  if (0 < param_3) {
    iVar1 = 0;
    pcVar2 = param_2;
    while (*pcVar2 != '\0') {
      iVar1 = iVar1 + 1;
      pcVar2 = pcVar2 + 1;
    }
    if (iVar1 < param_3) {
      param_3 = param_3 - iVar1;
    }
    else {
      param_3 = 0;
    }
  }
  if (-1 < param_4 << 0x1f) {
    for (; 0 < param_3; param_3 = param_3 + -1) {
      Text_StrLen();
      iVar3 = iVar3 + 1;
    }
  }
  for (; *param_2 != 0; param_2 = param_2 + 1) {
    _printf_frag_00019528((int)*param_2,(int)*param_2);
    iVar3 = iVar3 + 1;
  }
  for (; 0 < param_3; param_3 = param_3 + -1) {
    Text_StrLen();
    iVar3 = iVar3 + 1;
  }
  return iVar3;
}

// ===== 0001948e _printf_int

/* fuzzy 0.93 from 0x080116ae */

int _printf_int(undefined4 param_1,uint param_2,uint param_3,int param_4,int param_5,int param_6,
               int param_7)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  bool bVar4;
  undefined1 local_28;
  undefined1 local_27;
  char local_1e [6];
  
  bVar4 = false;
  iVar2 = 0;
  if (param_2 == 0) {
    local_28 = 0x30;
    local_27 = 0;
    iVar1 = _printf_pad(param_1,&local_28,param_5,param_6);
  }
  else {
    if (((param_4 != 0) && (param_3 == 10)) && (bVar4 = (int)param_2 < 0, bVar4)) {
      param_2 = -param_2;
    }
    local_1e[1] = 0;
    pcVar3 = local_1e + 1;
    while (param_2 != 0) {
      iVar1 = param_2 - param_3 * (param_2 / param_3);
      if (9 < iVar1) {
        iVar1 = iVar1 + param_7 + -0x3a;
      }
      pcVar3 = pcVar3 + -1;
      *pcVar3 = (char)iVar1 + '0';
      param_2 = param_2 / param_3;
    }
    if (bVar4) {
      if ((param_5 == 0) || (-1 < param_6 << 0x1e)) {
        pcVar3 = pcVar3 + -1;
        *pcVar3 = '-';
      }
      else {
        _printf_frag_00019528(param_6 << 0x1e,0x2d);
        iVar2 = 1;
        param_5 = param_5 + -1;
      }
    }
    iVar1 = _printf_pad(param_1,pcVar3,param_5,param_6);
    iVar1 = iVar1 + iVar2;
  }
  return iVar1;
}

// ===== 00019528 _printf_frag_00019528

/* compiler fragment; callers: _printf_core,_printf_int,_printf_pad */

void _printf_frag_00019528(undefined4 param_1,undefined1 param_2)

{
  int *unaff_r4;
  
  if (unaff_r4 != (int *)0x0) {
    *(undefined1 *)*unaff_r4 = param_2;
    *unaff_r4 = *unaff_r4 + 1;
  }
  return;
}

// ===== 0001952c _printf_core

/* strings 1.00 from 0x08011756 */

int _printf_core(undefined4 *param_1,char *param_2,int *param_3,undefined4 param_4)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int extraout_r1;
  int extraout_r1_00;
  undefined4 *puVar4;
  undefined4 uVar5;
  char *pcVar6;
  int *piVar7;
  int iVar8;
  char *pcVar9;
  undefined4 *puVar10;
  char *pcVar11;
  int *piVar12;
  undefined4 local_1c;
  
  iVar8 = 0;
  puVar10 = param_1;
  pcVar11 = param_2;
  piVar12 = param_3;
  local_1c = param_4;
  while (iVar2 = (int)*param_2, iVar2 != 0) {
    pcVar9 = param_2;
    if (iVar2 == 0x25) {
      pcVar9 = param_2 + 1;
      iVar2 = (int)*pcVar9;
      pcVar6 = (char *)0x0;
      puVar4 = (undefined4 *)0x0;
      if (iVar2 == 0) break;
      if (iVar2 == 0x25) goto LAB_0001953e;
      if (iVar2 == 0x2d) {
        pcVar9 = param_2 + 2;
        pcVar6 = (char *)0x1;
      }
      for (; *pcVar9 == '0'; pcVar9 = pcVar9 + 1) {
        pcVar6 = (char *)((uint)pcVar6 | 2);
      }
      for (; (int)*pcVar9 - 0x30U < 10; pcVar9 = pcVar9 + 1) {
        puVar4 = (undefined4 *)((int)puVar4 * 10 + (int)*pcVar9 + -0x30);
      }
      cVar1 = *pcVar9;
      if (cVar1 == 's') {
        piVar7 = param_3 + 1;
        pcVar3 = (char *)*param_3;
        if (pcVar3 == (char *)0x0) {
          pcVar3 = s__null__00019658;
        }
        iVar2 = _printf_pad(param_1,pcVar3,puVar4,pcVar6,puVar10,pcVar11,piVar12);
LAB_000195ac:
        iVar8 = iVar2 + iVar8;
        param_3 = piVar7;
      }
      else {
        if (cVar1 == 'd') {
          iVar2 = *param_3;
          piVar12 = (int *)0x61;
          param_3 = param_3 + 1;
          puVar10 = puVar4;
          pcVar11 = pcVar6;
LAB_000195c2:
          uVar5 = 10;
          piVar7 = param_3;
LAB_000195c4:
          iVar2 = _printf_int(param_1,iVar2,uVar5);
          goto LAB_000195ac;
        }
        if (cVar1 == 'x') {
          nop_00019624();
          uVar5 = 0x10;
          iVar2 = extraout_r1;
          piVar7 = param_3;
          goto LAB_000195c4;
        }
        if (cVar1 == 'X') {
          piVar7 = param_3 + 1;
          iVar2 = *param_3;
          piVar12 = (int *)0x41;
          uVar5 = 0x10;
          puVar10 = puVar4;
          pcVar11 = pcVar6;
          goto LAB_000195c4;
        }
        if (cVar1 == 'u') {
          nop_00019624();
          iVar2 = extraout_r1_00;
          goto LAB_000195c2;
        }
        if (cVar1 == 'c') {
          piVar7 = param_3 + 1;
          local_1c._0_2_ = (ushort)(byte)*param_3;
          iVar2 = _printf_pad(param_1,&local_1c,puVar4,pcVar6,puVar10,pcVar11,piVar12);
          goto LAB_000195ac;
        }
      }
    }
    else {
LAB_0001953e:
      _printf_frag_00019528(iVar2,(int)*pcVar9);
      iVar8 = iVar8 + 1;
    }
    param_2 = pcVar9 + 1;
  }
  if (param_1 != (undefined4 *)0x0) {
    *(undefined1 *)*param_1 = 0;
  }
  return iVar8;
}

// ===== 00019624 nop_00019624

/* compiler fragment; callers: _printf_core */

void nop_00019624(void)

{
  return;
}

// ===== 00019634 sprintf

/* exact 1.00 from 0x08011884 */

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

// ===== 00019660 memcpy

/* exact 1.00 from 0x0801155c */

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

// ===== 00019680 __aeabi_memcpy4

/* exact 1.00 from 0x0801157c */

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

// ===== 0001b11c __aeabi_memclr

/* compiler fragment; callers:
   About_Callback,Board_GpioInit,Buzzer_TimInit,Lcd_GpioInit,Menu_OnKey,PcLink_Init,Text_DrawAligned,Ui_ClearGradient,Ui_Dr
    */

undefined4 * __aeabi_memclr(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  do {
    uVar3 = param_2;
    if (0xf < uVar3) {
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0;
      param_1 = param_1 + 4;
    }
    param_2 = uVar3 - 0x10;
  } while (0xf < uVar3 && uVar3 - 0x10 != 0);
  if ((uVar3 & 8) != 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1 = param_1 + 2;
  }
  puVar2 = param_1;
  if ((int)(uVar3 << 0x1d) < 0) {
    puVar2 = param_1 + 1;
    *param_1 = 0;
  }
  puVar1 = puVar2;
  if ((uVar3 & 2) != 0) {
    puVar1 = (undefined4 *)((int)puVar2 + 2);
    *(undefined2 *)puVar2 = 0;
  }
  puVar2 = puVar1;
  if ((int)(uVar3 << 0x1f) < 0) {
    puVar2 = (undefined4 *)((int)puVar1 + 1);
    *(undefined1 *)puVar1 = 0;
  }
  return puVar2;
}

// ===== 00023744 memset

/* exact 1.00 from 0x080135b0 */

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

// ===== 00024cf4 memcmp

/* exact 1.00 from 0x0801e2a0 */

uint memcmp(uint *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint in_r12;
  uint uVar4;
  bool bVar5;
  
  uVar1 = 0;
  while (((uint)param_1 & 3) != 0) {
    bVar5 = param_3 != 0;
    param_3 = param_3 - 1;
    uVar2 = param_3;
    if (bVar5) {
      in_r12 = (uint)(byte)*param_2;
      uVar1 = (byte)*param_1 - in_r12;
      uVar2 = uVar1;
      param_2 = (uint *)((int)param_2 + 1);
      param_1 = (uint *)((int)param_1 + 1);
    }
    if (uVar2 != 0) {
      return uVar1;
    }
  }
  do {
    uVar2 = param_3;
    param_3 = uVar2 - 4;
    bVar5 = param_3 == 0;
    if (3 < uVar2) {
      uVar1 = *param_1;
      in_r12 = *param_2;
      bVar5 = uVar1 == in_r12;
      param_2 = param_2 + 1;
      param_1 = param_1 + 1;
    }
  } while (bVar5);
  if (param_3 < 0xfffffffc) {
    uVar1 = uVar1 << 0x18 | (uVar1 >> 8 & 0xff) << 0x10 | (uVar1 >> 0x10 & 0xff) << 8 |
            uVar1 >> 0x18;
    uVar4 = in_r12 << 0x18 | (in_r12 >> 8 & 0xff) << 0x10 | (in_r12 >> 0x10 & 0xff) << 8 |
            in_r12 >> 0x18;
    uVar2 = uVar1 - uVar4;
    bVar5 = uVar2 != 0;
    if (uVar1 < uVar4) {
      uVar2 = 0xffffffff;
    }
    if (uVar1 >= uVar4 && bVar5) {
      uVar2 = 1;
    }
    return uVar2;
  }
  do {
    uVar3 = uVar2;
    uVar4 = uVar3 - 1;
    if (uVar3 != 0) {
      uVar1 = (uint)(byte)*param_1 - (uint)(byte)*param_2;
      uVar4 = uVar1;
      param_2 = (uint *)((int)param_2 + 1);
      param_1 = (uint *)((int)param_1 + 1);
    }
    uVar2 = uVar3 - 1;
  } while (uVar4 == 0);
  if (uVar3 == 0) {
    uVar1 = 0;
  }
  return uVar1;
}

// ===== 00024d5c strlen

/* exact 1.00 from 0x0801e308 */

int strlen(uint *param_1)

{
  char cVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  
  puVar3 = param_1;
  while (((uint)puVar3 & 3) != 0) {
    puVar2 = (uint *)((int)puVar3 + 1);
    uVar4 = *puVar3;
    puVar3 = puVar2;
    if ((char)uVar4 == '\0') goto LAB_00024d8e;
  }
  uVar4 = *puVar3;
  while ((uVar4 + 0xfefefeff & ~uVar4 & 0x80808080) == 0) {
    puVar3 = puVar3 + 1;
    uVar4 = *puVar3;
  }
  cVar1 = (char)*puVar3;
  puVar2 = puVar3;
  while (puVar2 = (uint *)((int)puVar2 + 1), cVar1 != '\0') {
    cVar1 = *(char *)puVar2;
  }
LAB_00024d8e:
  return (int)puVar2 - (int)((int)param_1 + 1);
}

// ===== 00024d94 rand

/* exact 1.00 from 0x0801e340 */

ulonglong rand(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int *piVar5;
  byte *pbVar6;
  int *piVar7;
  undefined4 in_r3;
  int iVar8;
  int *piVar9;
  int *piVar10;
  int iVar11;
  
  iVar2 = DAT_00024e68;
  pcVar4 = (char *)__rt_static_data(DAT_00024e68);
  piVar5 = (int *)__rt_static_data(iVar2 + 4);
  pbVar6 = (byte *)__rt_static_data(iVar2 + 8);
  piVar7 = (int *)__rt_static_data(iVar2 + 0xc);
  iVar3 = DAT_00024e70;
  iVar2 = DAT_00024e6c;
  if (*pcVar4 == '\0') {
    iVar8 = DAT_00024e70 * *piVar5 + DAT_00024e6c;
    *piVar5 = iVar8;
    iVar11 = 8;
    iVar8 = iVar3 * iVar8 + iVar2;
    *piVar5 = iVar8;
    iVar8 = iVar3 * iVar8 + iVar2;
    *piVar5 = iVar8;
    iVar8 = iVar3 * iVar8 + iVar2;
    *piVar5 = iVar8;
    iVar8 = iVar3 * iVar8 + iVar2;
    *piVar5 = iVar8;
    iVar8 = iVar3 * iVar8 + iVar2;
    *piVar5 = iVar8;
    iVar8 = iVar3 * iVar8 + iVar2;
    *piVar5 = iVar8;
    *piVar5 = iVar3 * iVar8 + iVar2;
    piVar9 = piVar7;
    do {
      iVar8 = iVar3 * *piVar5 + iVar2;
      *piVar5 = iVar8;
      *piVar9 = iVar8;
      iVar11 = iVar11 + -1;
      iVar8 = iVar3 * *piVar5 + iVar2;
      *piVar5 = iVar8;
      piVar9[1] = iVar8;
      iVar8 = iVar3 * *piVar5 + iVar2;
      *piVar5 = iVar8;
      piVar10 = piVar9 + 3;
      piVar9[2] = iVar8;
      iVar8 = iVar3 * *piVar5 + iVar2;
      *piVar5 = iVar8;
      piVar9 = piVar9 + 4;
      *piVar10 = iVar8;
    } while (iVar11 != 0);
    *(int *)pbVar6 = piVar7[0x1f];
    *pcVar4 = '\x01';
  }
  *piVar5 = iVar3 * *piVar5 + iVar2;
  bVar1 = *pbVar6;
  *(int *)pbVar6 = piVar7[bVar1 & 0x1f];
  piVar7[bVar1 & 0x1f] = *piVar5;
  return CONCAT44(in_r3,*(undefined4 *)pbVar6) & 0xffffffff3fffffff;
}

// ===== 000291d4 __aeabi_memcpy

/* exact 1.00 from 0x08020318 */

uint * __aeabi_memcpy(uint *param_1,uint *param_2,uint param_3)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  puVar1 = param_1;
  uVar3 = param_3;
  if (((uint)param_2 & 3) != 0) {
    puVar2 = param_2;
    if (param_3 < 4) goto LAB_00029224;
    do {
      param_2 = (uint *)((int)puVar2 + 1);
      uVar3 = *puVar2;
      param_3 = param_3 - 1;
      puVar2 = (uint *)((int)puVar1 + 1);
      *(char *)puVar1 = (char)uVar3;
      if ((char)uVar3 == '\0') goto LAB_00029234;
      puVar1 = puVar2;
      puVar2 = param_2;
      uVar3 = param_3;
    } while (((uint)param_2 & 3) != 0);
  }
  while (param_3 = uVar3 - 4, 3 < uVar3) {
    uVar3 = *param_2;
    uVar4 = uVar3 + 0xfefefeff & ~uVar3;
    uVar5 = uVar4 & 0x80808080;
    if (uVar5 != 0) {
      uVar4 = 0x18 - LZCOUNT((uVar4 & 0x80) << 0x18 | (uVar5 >> 8 & 0xff) << 0x10 |
                             (uVar5 >> 0x10 & 0xff) << 8 | uVar5 >> 0x18);
      puVar2 = puVar1 + 1;
      *puVar1 = (uVar3 << (uVar4 & 0xff)) >> (uVar4 & 0xff);
      goto LAB_00029234;
    }
    *puVar1 = uVar3;
    puVar1 = puVar1 + 1;
    param_2 = param_2 + 1;
    uVar3 = param_3;
  }
  param_3 = uVar3;
LAB_00029224:
  if (param_3 != 0) {
    do {
      uVar3 = *param_2;
      param_3 = param_3 - 1;
      puVar2 = (uint *)((int)puVar1 + 1);
      *(char *)puVar1 = (char)uVar3;
      if ((char)uVar3 == '\0') break;
      puVar1 = puVar2;
      param_2 = (uint *)((int)param_2 + 1);
    } while (param_3 != 0);
LAB_00029234:
    if (param_3 != 0) {
      __rt_memset_body(puVar2,param_3,0);
    }
  }
  return param_1;
}

// ===== 0002a42c __rt_static_data

/* callgraph 1.00 from 0x08021748 */

void __rt_static_data(void)

{
  return;
}

// ===== 0002bbd0 __aeabi_uldivmod

ulonglong __aeabi_uldivmod(uint param_1,uint param_2,uint param_3,uint param_4)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  bool bVar7;
  
  if (param_4 != 0) {
    if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
      return 0;
    }
    uVar3 = LZCOUNT(param_4) - LZCOUNT(param_2);
    param_4 = param_4 << (uVar3 & 0xff);
LAB_0002bc12:
    param_4 = param_4 | param_3 >> (0x20 - uVar3 & 0xff);
    param_3 = param_3 << (uVar3 & 0xff);
    uVar3 = 0x80000000 >> (uVar3 & 0xff);
    while( true ) {
      bVar1 = param_2 - param_4 < (uint)(param_3 <= param_1);
      bVar6 = param_4 < param_2 || bVar1;
      if (param_4 < param_2 || bVar1) {
        param_2 = (param_2 - param_4) - (uint)(param_3 > param_1);
        param_1 = param_1 - param_3;
      }
      uVar4 = uVar3 * 2;
      bVar1 = CARRY4(uVar3,uVar3);
      uVar3 = uVar3 * 2 + (uint)bVar6;
      if (bVar1 || CARRY4(uVar4,(uint)bVar6)) break;
      uVar4 = param_4 & 1;
      param_4 = param_4 >> 1;
      param_3 = (uint)(uVar4 != 0) << 0x1f | param_3 >> 1;
    }
    return (ulonglong)uVar3;
  }
  if (param_2 == 0) {
    if (param_3 != 0) {
      return (ulonglong)(param_1 / param_3);
    }
  }
  else {
    if (1 < param_3) {
      if (param_3 >> 0x10 == 0) {
        uVar4 = (param_2 - param_3 * (param_2 / param_3)) * 0x10000 | param_1 >> 0x10;
        uVar3 = uVar4 / param_3;
        return CONCAT44(param_2 / param_3,
                        (param_1 & 0xffff | (uVar4 - param_3 * uVar3) * 0x10000) / param_3 |
                        uVar3 << 0x10);
      }
      uVar3 = (0x20 - LZCOUNT(param_2)) + LZCOUNT(param_3);
      param_4 = 0;
      if (0x1f < uVar3) {
        param_3 = param_3 << (uVar3 - 0x20 & 0xff);
        uVar4 = 0x80000000 >> (uVar3 - 0x20 & 0xff);
        uVar5 = 0;
        uVar3 = 0;
        while( true ) {
          bVar1 = param_2 - param_3 < (uint)(uVar3 <= param_1);
          bVar6 = param_3 < param_2 || bVar1;
          if (param_3 < param_2 || bVar1) {
            param_2 = (param_2 - param_3) - (uint)(uVar3 > param_1);
            param_1 = param_1 - uVar3;
          }
          bVar7 = CARRY4(uVar4,uVar4) || CARRY4(uVar4 * 2,(uint)bVar6);
          uVar4 = uVar4 * 2 + (uint)bVar6;
          uVar2 = uVar5 * 2;
          bVar1 = CARRY4(uVar5,uVar5);
          uVar5 = uVar5 * 2 + (uint)bVar7;
          if (bVar1 || CARRY4(uVar2,(uint)bVar7)) break;
          uVar2 = param_3 & 1;
          param_3 = param_3 >> 1;
          uVar3 = (uint)(uVar2 != 0) << 0x1f | uVar3 >> 1;
        }
        return CONCAT44(uVar5,uVar4);
      }
      goto LAB_0002bc12;
    }
    if (param_3 != 0) {
      return CONCAT44(param_2,param_1);
    }
  }
  return CONCAT44(param_2,param_1);
}

// ===== 0002c394 __aeabi_ui2d

undefined8 __aeabi_ui2d(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0;
  if (param_1 != 0) {
    uVar1 = param_1 << LZCOUNT(param_1);
    iVar3 = (0x420 - (LZCOUNT(param_1) + 3)) * 0x100000 + (uVar1 >> 0xb);
    iVar2 = uVar1 << 0x15;
  }
  return CONCAT44(iVar3,iVar2);
}

// ===== 0002c3b0 __aeabi_dmul

longlong __aeabi_dmul(uint param_1,uint param_2,uint param_3,uint param_4)

{
  ulonglong uVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint unaff_r7;
  uint uVar9;
  int iVar10;
  uint uVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  
  uVar11 = (param_2 ^ param_4) & 0x80000000;
  uVar7 = param_2 >> 0x14 & 0x7ff;
  bVar12 = uVar7 == 0;
  if (!bVar12) {
    unaff_r7 = param_4 >> 0x14 & 0x7ff;
    bVar12 = unaff_r7 == 0;
  }
  if (!bVar12) {
    bVar12 = uVar7 == 0x7ff;
  }
  if (!bVar12) {
    bVar12 = unaff_r7 == 0x7ff;
  }
  if (bVar12) {
    uVar9 = param_4 >> 0x14 & 0x7ff;
    if (uVar7 == 0x7ff || uVar9 == 0x7ff) {
      bVar12 = (param_2 & 0x7fffffff) == 0;
      bVar13 = param_1 == 0 && bVar12;
      if (param_1 != 0 || !bVar12) {
        bVar13 = param_3 == 0 && (param_4 & 0x7fffffff) == 0;
      }
      if (bVar13) {
        param_2 = 0xffffffff;
      }
      uVar7 = param_4 * 2;
      if (uVar7 < 0xffe00001) {
        uVar7 = param_2 * 2;
        param_4 = param_2;
      }
      if (uVar7 < 0xffe00001) {
        return (ulonglong)(uVar11 | 0x7ff00000) << 0x20;
      }
      goto LAB_0002c45e;
    }
    bVar13 = (param_2 & 0x7fffffff) == 0;
    bVar12 = param_1 == 0 && bVar13;
    if (param_1 != 0 || !bVar13) {
      bVar12 = param_3 == 0 && (param_4 & 0x7fffffff) == 0;
    }
    if (!bVar12) {
      if (uVar7 != 0) {
        param_4 = param_4 & 0x7fffffff;
        iVar8 = LZCOUNT(param_4);
        if (param_4 == 0) {
          iVar8 = LZCOUNT(param_3) + 0x20;
        }
        uVar4 = iVar8 - 0xb;
        if (uVar4 < 0x20) {
          uVar6 = param_4 << (uVar4 & 0xff) | param_3 >> (0x20 - uVar4 & 0xff);
        }
        else {
          uVar6 = param_3 << (iVar8 - 0x2bU & 0xff);
        }
        param_3 = param_3 << (uVar4 & 0xff);
        iVar8 = ((uVar7 + uVar9) - uVar4) + 1;
        goto LAB_0002c3d8;
      }
      if (uVar9 != 0) {
        uVar7 = param_1;
        uVar6 = param_2 << 0xc;
        if (param_2 << 0xc == 0) {
          uVar7 = 0;
          uVar9 = uVar9 - 0x14;
          uVar6 = param_1;
        }
        iVar10 = LZCOUNT(uVar6);
        iVar8 = uVar9 - iVar10;
        param_1 = uVar7 << iVar10 + 0xc;
        uVar7 = uVar6 << iVar10 | uVar7 >> (0x20U - (iVar10 + 0xc) & 0xff);
        uVar6 = param_4 & 0x1fffff | 0x100000;
        goto LAB_0002c3e4;
      }
    }
  }
  else {
    iVar8 = uVar7 + unaff_r7;
    uVar6 = param_4 & 0x1fffff | 0x100000;
LAB_0002c3d8:
    uVar7 = param_2 << 0xb | 0x80000000 | param_1 >> 0x15;
    param_1 = param_1 << 0xb;
LAB_0002c3e4:
    uVar1 = (ulonglong)uVar7 * (ulonglong)param_3 +
            ((ulonglong)param_1 * (ulonglong)param_3 >> 0x20);
    uVar9 = (uint)(uVar1 >> 0x20);
    lVar2 = (ulonglong)uVar6 * (ulonglong)param_1 + (uVar1 & 0xffffffff);
    uVar5 = (uint)lVar2;
    uVar4 = (uint)((ulonglong)lVar2 >> 0x20);
    if ((int)((ulonglong)param_1 * (ulonglong)param_3) != 0) {
      uVar5 = uVar5 | 1;
    }
    uVar1 = (ulonglong)uVar6 * (ulonglong)uVar7 +
            (ulonglong)CONCAT14(CARRY4(uVar9,uVar4),uVar9 + uVar4);
    uVar7 = (uint)uVar1;
    uVar6 = (uint)(uVar1 >> 0x20);
    bVar12 = (uVar1 & 0x10000000000000) != 0;
    if (!bVar12) {
      bVar13 = (uVar5 & 0x80000000) != 0;
      uVar5 = uVar5 << 1;
      bVar14 = CARRY4(uVar7,uVar7) || CARRY4(uVar7 * 2,(uint)bVar13);
      bVar12 = CARRY4(uVar6,uVar6) || CARRY4(uVar6 * 2,(uint)bVar14);
      uVar1 = CONCAT44(uVar6 * 2 + (uint)bVar14,uVar7 * 2 + (uint)bVar13);
    }
    uVar6 = (uint)(uVar1 >> 0x20);
    uVar7 = (uint)uVar1;
    iVar10 = iVar8 + -0x3ff + (uint)bVar12;
    if (iVar10 != 0 &&
        iVar10 < 0 == (SCARRY4(iVar8 + -0x400,1) != SCARRY4(iVar8 + -0x3ff,(uint)bVar12))) {
      bVar12 = 0x80000000 < uVar5 || uVar5 + 0x80000000 < (uint)((uVar1 & 1) != 0);
      iVar8 = uVar6 + iVar10 * 0x100000 + (uint)CARRY4(uVar7,(uint)bVar12);
      if (iVar8 < 0) {
        return (ulonglong)(uVar11 | 0x7ff00000) << 0x20;
      }
      return CONCAT44(iVar8 - 0x100000U | uVar11,uVar7 + bVar12);
    }
    uVar9 = -iVar10 + 1;
    uVar4 = -iVar10 - 0x1f;
    if ((int)uVar9 < 0x20) {
      bVar12 = (uVar5 & 1) != 0;
      uVar5 = uVar5 >> 1;
      if (bVar12) {
        uVar5 = uVar5 | 1;
      }
      uVar4 = 0x20 - uVar9 & 0xff;
      bVar12 = uVar4 == 0 && bVar12 || uVar4 != 0 && (uVar7 << uVar4 - 1 & 0x80000000) != 0;
      uVar5 = uVar5 | uVar7 << uVar4;
      uVar3 = uVar7 >> (uVar9 & 0xff) | uVar6 << (0x20 - uVar9 & 0xff);
      uVar6 = uVar6 >> (uVar9 & 0xff);
LAB_0002c544:
      bVar12 = 0x80000000 < uVar5 || uVar5 + 0x80000000 < (uint)bVar12;
      return CONCAT44(uVar6 + uVar11 + CARRY4(uVar3,(uint)bVar12),uVar3 + bVar12);
    }
    if ((int)uVar9 < 0x36) {
      uVar7 = uVar7 >> (uVar4 & 0xff);
      if (uVar5 != 0 || (uVar1 & 0x7fffffff) != 0) {
        uVar7 = uVar7 | 1;
      }
      uVar5 = uVar4 & 0xff;
      uVar3 = uVar6 >> uVar5;
      uVar9 = 0x20 - uVar4 & 0xff;
      bVar12 = uVar9 == 0 &&
               (uVar5 == 0 && (bool)((byte)(uVar1 >> 0x18) >> 7) ||
               uVar5 != 0 && (uVar6 >> uVar5 - 1 & 1) != 0) ||
               uVar9 != 0 && (uVar6 << uVar9 - 1 & 0x80000000) != 0;
      uVar5 = uVar7 | uVar6 << uVar9;
      uVar6 = 0;
      goto LAB_0002c544;
    }
  }
  param_1 = 0;
  param_4 = uVar11;
LAB_0002c45e:
  return CONCAT44(param_4,param_1);
}

// ===== 0002c554 __aeabi_ddiv

ulonglong __aeabi_ddiv(uint param_1,uint param_2,uint param_3,uint param_4)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint unaff_r7;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  undefined1 in_CY;
  bool bVar14;
  
  uVar12 = (param_2 ^ param_4) & 0x80000000;
  uVar5 = param_2 >> 0x14 & 0x7ff;
  bVar14 = uVar5 == 0;
  if (!bVar14) {
    unaff_r7 = param_4 >> 0x14 & 0x7ff;
    bVar14 = unaff_r7 == 0;
  }
  if (!bVar14) {
    in_CY = 0x7fe < uVar5;
    bVar14 = uVar5 == 0x7ff;
  }
  if (!bVar14) {
    in_CY = 0x7fe < unaff_r7;
    bVar14 = unaff_r7 == 0x7ff;
  }
  if (bVar14) {
    if (uVar5 != 0x7ff) {
      unaff_r7 = param_4 >> 0x14 & 0x7ff;
    }
    if (uVar5 == 0x7ff || unaff_r7 == 0x7ff) {
      uVar5 = param_2 * 2;
      if (uVar5 < 0xffe00001) {
        uVar5 = param_4 * 2;
      }
      if (uVar5 == 0xffe00000) {
        uVar5 = param_2 << 1;
      }
      if (uVar5 < 0xffe00000) {
        if ((param_4 & 0x7fffffff) != 0x7ff00000) {
          uVar12 = uVar12 | 0x7ff00000;
        }
      }
      else {
        uVar12 = 0xffffffff;
      }
      return (ulonglong)uVar12 << 0x20;
    }
    bVar1 = (param_2 & 0x7fffffff) == 0;
    bVar14 = param_1 == 0 && bVar1;
    uVar8 = 0;
    if (param_1 != 0 || !bVar1) {
      uVar8 = param_3 | param_4 << 1;
      bVar14 = uVar8 == 0;
    }
    if (bVar14) {
      if (param_1 != 0 || (param_2 & 0x7fffffff) != 0) {
        return CONCAT44(param_2 ^ param_4,uVar8) & 0x80000000ffffffff | 0x7ff0000000000000;
      }
      if (param_3 == 0 && (param_4 & 0x7fffffff) == 0) {
        uVar12 = ~uVar8;
      }
      return CONCAT44(uVar12,uVar8);
    }
    if (unaff_r7 == 0) {
      uVar3 = param_3 * 2;
      iVar4 = param_4 * 2 + (uint)CARRY4(param_3,param_3);
      iVar11 = LZCOUNT(iVar4);
      if (iVar4 == 0) {
        iVar11 = LZCOUNT(uVar3) + 0x20;
      }
      uVar8 = iVar11 - 0xb;
      if (uVar8 < 0x20) {
        param_4 = iVar4 << (uVar8 & 0xff) | uVar3 >> (0x20 - uVar8 & 0xff);
      }
      else {
        param_4 = uVar3 << (iVar11 - 0x2bU & 0xff);
      }
      param_3 = uVar3 << (uVar8 & 0xff);
      if (uVar5 != 0) {
        iVar4 = uVar5 + uVar8 + -1;
        goto LAB_0002c576;
      }
    }
    else {
      uVar8 = -unaff_r7;
    }
    param_2 = param_2 & 0x7fffffff;
    iVar4 = LZCOUNT(param_2);
    if (param_2 == 0) {
      iVar4 = LZCOUNT(param_1) + 0x20;
    }
    uVar5 = iVar4 - 0xb;
    if (uVar5 < 0x20) {
      param_2 = param_2 << (uVar5 & 0xff) | param_1 >> (0x20 - uVar5 & 0xff);
    }
    else {
      param_2 = param_1 << (iVar4 - 0x2bU & 0xff);
    }
    param_1 = param_1 << (uVar5 & 0xff);
    iVar4 = uVar8 - uVar5;
  }
  else {
    iVar4 = (uVar5 - unaff_r7) - (uint)!(bool)in_CY;
  }
LAB_0002c576:
  param_2 = param_2 & 0xfffff;
  param_4 = param_4 & 0xfffff;
  uVar5 = param_1 - param_3;
  iVar11 = (param_2 - param_4) - (uint)(param_3 > param_1);
  uVar8 = param_4 | 0x100000;
  if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
    iVar4 = iVar4 + -1;
    uVar3 = uVar5 & 0x80000000;
    uVar2 = uVar5 * 2;
    uVar5 = uVar2 + param_3;
    iVar11 = iVar11 * 2 + (uint)(uVar3 != 0) + uVar8 + (uint)CARRY4(uVar2,param_3);
  }
  uVar2 = iVar11 << 0xb | uVar5 >> 0x15;
  uVar7 = uVar2 / uVar8;
  uVar2 = uVar2 - uVar8 * uVar7;
  uVar9 = (uint)((ulonglong)param_3 * (ulonglong)uVar7);
  uVar6 = (uint)((ulonglong)param_3 * (ulonglong)uVar7 >> 0x20);
  uVar5 = uVar5 * 0x800;
  uVar3 = uVar5 - uVar9;
  iVar11 = (uVar2 - uVar6) - (uint)(uVar9 > uVar5);
  if (uVar2 <= uVar6 && (uint)(uVar9 <= uVar5) <= uVar2 - uVar6) {
    uVar7 = uVar7 - 1;
    bVar14 = CARRY4(uVar3,param_3);
    uVar3 = uVar3 + param_3;
    iVar11 = iVar11 + uVar8 + (uint)bVar14;
  }
  uVar2 = iVar11 << 0xb | uVar3 >> 0x15;
  uVar13 = uVar2 / uVar8;
  uVar2 = uVar2 - uVar8 * uVar13;
  uVar9 = (uint)((ulonglong)param_3 * (ulonglong)uVar13);
  uVar6 = (uint)((ulonglong)param_3 * (ulonglong)uVar13 >> 0x20);
  uVar3 = uVar3 * 0x800;
  uVar5 = uVar3 - uVar9;
  iVar11 = (uVar2 - uVar6) - (uint)(uVar9 > uVar3);
  if (uVar2 <= uVar6 && (uint)(uVar9 <= uVar3) <= uVar2 - uVar6) {
    uVar13 = uVar13 - 1;
    bVar14 = CARRY4(uVar5,param_3);
    uVar5 = uVar5 + param_3;
    iVar11 = iVar11 + uVar8 + (uint)bVar14;
  }
  uVar2 = iVar11 << 10 | uVar5 >> 0x16;
  uVar9 = uVar2 / uVar8;
  uVar2 = uVar2 - uVar8 * uVar9;
  uVar10 = (uint)((ulonglong)param_3 * (ulonglong)uVar9);
  uVar6 = (uint)((ulonglong)param_3 * (ulonglong)uVar9 >> 0x20);
  uVar5 = uVar5 * 0x400;
  uVar3 = uVar5 - uVar10;
  iVar11 = (uVar2 - uVar6) - (uint)(uVar10 > uVar5);
  if (uVar2 <= uVar6 && (uint)(uVar10 <= uVar5) <= uVar2 - uVar6) {
    uVar9 = uVar9 - 1;
    bVar14 = CARRY4(uVar3,param_3);
    uVar3 = uVar3 + param_3;
    iVar11 = iVar11 + uVar8 + (uint)bVar14;
  }
  uVar2 = iVar11 << 0xb | uVar3 >> 0x15;
  uVar9 = uVar7 << 0x15 | uVar13 << 10 | uVar9;
  uVar7 = uVar2 / uVar8;
  uVar2 = uVar2 - uVar8 * uVar7;
  uVar13 = (uint)((ulonglong)param_3 * (ulonglong)uVar7);
  uVar6 = (uint)((ulonglong)param_3 * (ulonglong)uVar7 >> 0x20);
  uVar3 = uVar3 * 0x800;
  uVar5 = uVar3 - uVar13;
  iVar11 = (uVar2 - uVar6) - (uint)(uVar13 > uVar3);
  if (uVar2 <= uVar6 && (uint)(uVar13 <= uVar3) <= uVar2 - uVar6) {
    uVar7 = uVar7 - 1;
    bVar14 = CARRY4(uVar5,param_3);
    uVar5 = uVar5 + param_3;
    iVar11 = iVar11 + uVar8 + (uint)bVar14;
  }
  uVar3 = iVar11 << 0xb | uVar5 >> 0x15;
  uVar6 = uVar3 / uVar8;
  uVar3 = uVar3 - uVar8 * uVar6;
  uVar8 = (uint)((ulonglong)param_3 * (ulonglong)uVar6);
  uVar2 = (uint)((ulonglong)param_3 * (ulonglong)uVar6 >> 0x20);
  uVar5 = uVar5 * 0x800;
  uVar6 = uVar6 - (uVar3 <= uVar2 && (uint)(uVar8 <= uVar5) <= uVar3 - uVar2);
  if (uVar3 - uVar2 != (uint)(uVar8 > uVar5) || uVar5 != uVar8) {
    uVar6 = uVar6 | 1;
  }
  uVar5 = (uVar6 & 0xffc007ff | (uVar7 & 0x7ff) << 0xb) >> 2;
  iVar11 = iVar4 + 0x400;
  if (iVar11 != 0 && -0x401 < iVar4) {
    bVar14 = 0x80000000 < uVar6 * 0x40000000 ||
             uVar6 * 0x40000000 + 0x80000000 < (uint)((uVar6 & 4) != 0);
    uVar8 = uVar9 * 0x100000;
    uVar3 = (uVar9 >> 0xc) +
            iVar11 * 0x100000 + (uint)(CARRY4(uVar5,uVar8) || CARRY4(uVar5 + uVar8,(uint)bVar14));
    if ((int)(uVar3 + 0x100000) < 0) {
      return (ulonglong)(uVar12 | 0x7ff00000) << 0x20;
    }
    return CONCAT44(uVar3 | uVar12,uVar5 + uVar8 + bVar14);
  }
  uVar2 = (uVar6 & 3) << 0x1d;
  uVar5 = uVar5 | uVar9 << 0x14;
  uVar8 = uVar9 >> 0xc | 0x100000;
  uVar3 = -iVar11 + 1;
  uVar6 = -iVar11 - 0x1f;
  if ((int)uVar3 < 0x20) {
    uVar13 = uVar3 & 0xff;
    uVar10 = uVar3 & 0xff;
    uVar6 = uVar8 >> (uVar3 & 0xff);
    uVar7 = uVar5 >> (uVar3 & 0xff) | uVar8 << (0x20 - uVar3 & 0xff);
    uVar9 = 0x20 - uVar3 & 0xff;
    bVar14 = uVar9 == 0 &&
             (uVar10 == 0 &&
              (uVar13 == 0 && 0x1f < uVar3 || uVar13 != 0 && (uVar5 >> uVar13 - 1 & 1) != 0) ||
             uVar10 != 0 && (uVar8 >> uVar10 - 1 & 1) != 0) ||
             uVar9 != 0 && (uVar5 << uVar9 - 1 & 0x80000000) != 0;
    uVar2 = uVar2 | uVar5 << uVar9;
  }
  else {
    if (0x34 < (int)uVar3) {
      return (ulonglong)uVar12 << 0x20;
    }
    uVar7 = uVar8 >> (uVar6 & 0xff);
    uVar3 = 0x20 - uVar6 & 0xff;
    bVar14 = uVar3 != 0 && (uVar8 << uVar3 - 1 & 0x80000000) != 0;
    uVar2 = (uVar2 | uVar5 << 1) >> 1 | uVar5 >> (uVar6 & 0xff) | uVar8 << uVar3;
    uVar6 = 0;
  }
  bVar14 = 0x80000000 < uVar2 || uVar2 + 0x80000000 < (uint)bVar14;
  return CONCAT44(uVar6 + uVar12 + CARRY4(uVar7,(uint)bVar14),uVar7 + bVar14);
}

// ===== 0002c7ac __aeabi_d2f

ulonglong __aeabi_d2f(uint param_1,uint param_2)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar2 = param_2 >> 0x1f;
  uVar3 = uVar2 | param_2 << 1;
  uVar5 = uVar3 + 0x90000000;
  if (uVar3 < 0x70000000 || uVar5 < 0x200000) {
    uVar3 = param_2 << 0xb | param_1 >> 0x15;
    if ((param_1 & 0x1fffff) != 0) {
      uVar3 = uVar3 | 1;
    }
    uVar4 = uVar3 | 0x80000000;
    uVar5 = 9 - ((int)uVar5 >> 0x15);
    if (uVar5 < 0x21) {
      uVar5 = 0x20 - (uVar5 | uVar2 << 0x1f);
      uVar2 = uVar5 & 0xff;
      uVar5 = 0x20 - uVar5;
      return CONCAT44(uVar3,(uVar4 >> (uVar5 & 0xff)) +
                            (uVar5 & 0x80000000) +
                            (uint)(0x80000000 < uVar4 << uVar2 ||
                                  (uVar4 << uVar2) + 0x80000000 <
                                  (uint)(uVar2 != 0 && (uVar4 << uVar2 - 1 & 0x80000000) != 0))) |
             0x8000000000000000;
    }
    return CONCAT44(uVar3,uVar2 << 0x1f) | 0x8000000000000000;
  }
  if ((uVar5 & 0x80000000) == 0 && uVar5 * 2 < 0x3fc00000) {
    bVar1 = (param_1 & 0x20000000) != 0;
    uVar2 = param_1 * 8;
    return CONCAT44((uVar2 + 0x80000000) - (uint)!bVar1,
                    ((uint)((uVar5 & 1) != 0) << 0x1f | ((uVar5 & 0x7fffffff) >> 1 & 0xfffffff) << 3
                    ) + (param_1 >> 0x1d) +
                        (uint)(0x80000000 < uVar2 || uVar2 + 0x80000000 < (uint)bVar1));
  }
  param_2 = param_2 * 2;
  if (param_2 < 0xffe00001) {
    return CONCAT44(param_2,(uVar3 * 0x100 + 0xff) * 0x800000);
  }
  return CONCAT44(param_2,(int)param_2 >> 0x1f);
}

// ===== 0002c83c __aeabi_dadd

longlong __aeabi_dadd(uint param_1,uint param_2,uint param_3,uint param_4)

{
  bool bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  bool bVar11;
  
  if ((int)(param_2 ^ param_4) < 0) {
    param_4 = param_4 ^ 0x80000000;
    uVar6 = param_1 - param_3;
    iVar10 = (param_2 - param_4) - (uint)(param_3 > param_1);
    if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
      bVar11 = param_1 < uVar6;
      param_1 = param_1 - uVar6;
      param_2 = (param_2 - iVar10) - (uint)bVar11;
      bVar11 = CARRY4(param_3,uVar6);
      param_3 = param_3 + uVar6;
      param_4 = param_4 + iVar10 + (uint)bVar11;
    }
    if (param_2 << 1 < 0xffe00000 && 0x1fffff < param_4 * 2) {
      uVar6 = (param_2 >> 0x14) - (param_4 >> 0x14);
      if (0x35 < (int)uVar6) goto LAB_0002ca9c;
      param_4 = (param_4 << 0xb | 0x80000000) >> 0xb;
    }
    else {
      if (0xffdfffff < param_2 << 1) {
        return CONCAT44(param_2,param_1);
      }
      if (param_3 == 0 && (param_4 & 0x7fffffff) == 0) {
LAB_0002ca9c:
        return CONCAT44(param_2,param_1);
      }
      if (param_2 * 2 < 0x200001 && param_2 * -2 != -0x200000) {
        bVar11 = CARRY4(param_1,param_3);
        param_1 = param_1 + param_3;
        param_2 = param_2 + (param_4 & 0x7fffffff) + (uint)bVar11;
        goto LAB_0002ca9c;
      }
      param_4 = param_4 & 0x7fffffff;
      uVar6 = (param_2 >> 0x14) - 1;
      if (0x34 < (int)uVar6) goto LAB_0002ca9c;
    }
    uVar3 = (int)(param_2 << 0xb | 0x80000000) >> 0xb;
    uVar8 = uVar6 - 0x20;
    if (uVar8 == 0 || (int)uVar6 < 0x20) {
      uVar4 = param_3 >> (uVar6 & 0xff);
      uVar9 = (param_3 >> (uVar6 & 0x1f) | param_3 << 0x20 - (uVar6 & 0x1f)) ^ uVar4;
      uVar8 = param_4 >> (uVar6 & 0x1f) | param_4 << 0x20 - (uVar6 & 0x1f);
      uVar5 = (uVar8 << (uVar6 & 0xff)) >> (uVar6 & 0xff);
      uVar4 = uVar4 ^ uVar8 ^ uVar5;
      uVar6 = param_1 + uVar4;
      uVar8 = uVar3 + uVar5 + (uint)CARRY4(param_1,uVar4);
      if (!CARRY4(uVar3,uVar5) && !CARRY4(uVar3 + uVar5,(uint)CARRY4(param_1,uVar4)))
      goto LAB_0002ca50;
    }
    else {
      uVar4 = param_4 >> (uVar8 & 0xff);
      uVar9 = (param_4 >> (uVar8 & 0x1f) | param_4 << 0x20 - (uVar8 & 0x1f)) ^ uVar4;
      if (param_3 != 0) {
        uVar9 = uVar9 | 1;
      }
      uVar6 = param_1 + uVar4;
      uVar8 = uVar3 + CARRY4(param_1,uVar4);
      if (!CARRY4(uVar3,(uint)CARRY4(param_1,uVar4))) goto LAB_0002ca50;
    }
    uVar3 = uVar8 & 1;
    uVar8 = uVar8 >> 1;
    bVar2 = (byte)uVar6;
    uVar6 = (uint)(uVar3 != 0) << 0x1f | uVar6 >> 1;
    uVar3 = uVar9 & 1;
    uVar9 = (uint)(bVar2 & 1) << 0x1f | uVar9 >> 1;
    if (uVar3 != 0) {
      uVar9 = uVar9 | 1;
    }
LAB_0002ca50:
    bVar11 = 0x80000000 < uVar9 || uVar9 + 0x80000000 < (uint)((uVar6 & 1) != 0);
    uVar3 = uVar8 + 0x100000 + (param_2 & 0xfff00000) + (uint)CARRY4(uVar6,(uint)bVar11);
    if (uVar3 * 2 < 0xffe00000) {
      return CONCAT44(uVar3,uVar6 + bVar11);
    }
    return (ulonglong)(uVar3 & 0xfff00000) << 0x20;
  }
  uVar6 = param_1 - param_3;
  if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
    uVar3 = (param_2 - param_4) - (uint)(param_3 > param_1) ^ 0x80000000;
    bVar11 = param_1 < uVar6;
    param_1 = param_1 - uVar6;
    param_2 = (param_2 - uVar3) - (uint)bVar11;
    bVar11 = CARRY4(param_3,uVar6);
    param_3 = param_3 + uVar6;
    param_4 = param_4 + uVar3 + (uint)bVar11;
  }
  uVar6 = param_2;
  if (param_2 << 1 < 0xffe00000 && 0x1fffff < param_4 * 2) {
    uVar3 = param_2 >> 0x14;
    uVar8 = uVar3 - (param_4 >> 0x14);
    if (0x36 < (int)uVar8) goto LAB_0002c978;
    if ((int)uVar8 < 2) {
      uVar6 = param_4 << 0xb | 0x80000000 | param_3 >> 0x15;
      if (uVar8 == 1) {
        param_3 = param_3 << 10;
        uVar6 = uVar6 >> 1;
      }
      else {
        param_3 = param_3 << 0xb;
      }
      uVar4 = param_1 >> 0x15;
      uVar8 = param_1 * 0x800;
      param_1 = uVar8 - param_3;
      uVar8 = ((param_2 << 0xb | 0x80000000 | uVar4) - uVar6) - (uint)(uVar8 < param_3);
      uVar6 = uVar3 << 0x14;
      if (-1 < (int)uVar8) {
        if (uVar8 == 0) {
          iVar10 = LZCOUNT(param_1);
          uVar8 = param_1 << iVar10;
          uVar6 = 0;
          if (uVar8 == 0) goto LAB_0002c978;
          param_1 = 0;
          iVar10 = iVar10 + 0x20;
        }
        else {
          iVar10 = LZCOUNT(uVar8);
          uVar8 = uVar8 << iVar10 | param_1 >> (0x20U - iVar10 & 0xff);
          param_1 = param_1 << iVar10;
        }
        uVar4 = -((int)param_2 >> 0x1f) | uVar3 << 0x15;
        uVar6 = uVar4 + iVar10 * -0x200000;
        uVar5 = uVar6 & 0xfffffffe;
        uVar3 = ((int)param_2 >> 0x1f) * -0x80000000;
        uVar6 = uVar6 >> 1 | uVar3;
        if (uVar4 < (uint)(iVar10 * 0x200000) || uVar5 == 0) {
          uVar5 = 0x200000 - uVar5 >> 0x15;
          uVar6 = uVar8 >> (uVar5 & 0x1f);
          uVar4 = uVar8 << 0x20 - (uVar5 & 0x1f);
          uVar8 = uVar8 >> (uVar5 & 0xff);
          param_1 = param_1 >> (uVar5 & 0xff) ^ (uVar6 | uVar4) ^ uVar8;
          uVar6 = uVar3;
        }
      }
      uVar3 = param_1 >> 0xb | uVar8 << 0x15;
      bVar11 = (param_1 >> 10 & 1) != 0 && (param_1 >> 0xb & 1) != 0;
      param_1 = uVar3 + bVar11;
      uVar6 = uVar6 + ((uVar8 & 0x7fffffff) >> 0xb) + (uint)CARRY4(uVar3,(uint)bVar11);
      goto LAB_0002c978;
    }
    uVar3 = (param_4 << 0xb | 0x80000000) >> 0xb;
LAB_0002c90e:
    uVar4 = param_2 >> 0x14;
    uVar6 = (param_2 << 0xb | 0x80000000) >> 0xb;
    uVar5 = uVar8 - 0x20;
    if (uVar5 == 0 || (int)uVar8 < 0x20) {
      uVar5 = param_3 >> (uVar8 & 0xff);
      uVar7 = (param_3 >> (uVar8 & 0x1f) | param_3 << 0x20 - (uVar8 & 0x1f)) ^ uVar5;
      uVar9 = uVar3 >> (uVar8 & 0xff);
      uVar8 = uVar5 ^ (uVar3 >> (uVar8 & 0x1f) | uVar3 << 0x20 - (uVar8 & 0x1f)) ^ uVar9;
      uVar3 = (param_1 - uVar8) - (uint)(uVar7 != 0);
      uVar6 = (uVar6 - uVar9) - (uint)(param_1 <= uVar8 && (uint)(uVar7 == 0) <= param_1 - uVar8);
    }
    else {
      uVar8 = uVar3 >> (uVar5 & 0xff);
      uVar7 = (param_3 | param_3 << 0x10) >> 0x10 | uVar3 << (0x20 - uVar5 & 0xff);
      uVar3 = (param_1 - uVar8) - (uint)(uVar7 != 0);
      uVar6 = uVar6 - (param_1 <= uVar8 && (uint)(uVar7 == 0) <= param_1 - uVar8);
    }
    uVar8 = -uVar7;
    if (((uVar6 & 0x100000) == 0) && (uVar4 = uVar4 - 1, (uVar4 & 0x7ff) != 0)) {
      bVar1 = (uVar8 & 0x80000000) != 0;
      uVar8 = uVar7 * -2;
      uVar5 = uVar3 * 2;
      bVar11 = CARRY4(uVar3,uVar3);
      uVar3 = uVar3 * 2 + (uint)bVar1;
      uVar6 = uVar6 * 2 + (uint)(bVar11 || CARRY4(uVar5,(uint)bVar1));
    }
    bVar11 = 0x80000000 < uVar8 || uVar8 + 0x80000000 < (uint)((uVar3 & 1) != 0);
    param_1 = uVar3 + bVar11;
    uVar6 = (uVar6 & 0xffefffff) + uVar4 * 0x100000 + (uint)CARRY4(uVar3,(uint)bVar11);
  }
  else {
    if (0xffdfffff < param_2 * 2) {
      if (param_2 * 2 != 0xffe00000 || 0xffdfffff < param_4 << 1) {
        uVar6 = 0xffffffff;
      }
      goto LAB_0002c978;
    }
    uVar3 = param_4 & 0x7fffffff;
    if (param_3 != 0 || (param_4 & 0x7fffffff) != 0) {
      if (0x400000 < param_2 * 2 || param_2 * -2 == -0x400000) {
        uVar8 = (param_2 >> 0x14) - 1;
        if (0x34 < (int)uVar8) goto LAB_0002c978;
        goto LAB_0002c90e;
      }
      bVar11 = param_1 < param_3;
      param_1 = param_1 - param_3;
      uVar6 = (param_2 - uVar3) - (uint)bVar11;
    }
    if (param_1 == 0 && (uVar6 & 0x7fffffff) == 0) {
      uVar6 = 0;
    }
  }
LAB_0002c978:
  return CONCAT44(uVar6,param_1);
}

// ===== 0002caa4 __rt_memset

/* exact 1.00 from 0x08022bf8 */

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

// ===== 0002caac __rt_memset_body

/* exact 1.00 from 0x08022c00 */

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

// ===== 0002e3ec memmove

/* exact 1.00 from 0x08023ea0 */

void memmove(undefined4 *param_1,undefined4 *param_2,uint param_3,undefined4 *param_4)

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
  
  if (param_2 < param_1) {
    param_4 = (undefined4 *)(param_3 + (int)param_2);
  }
  if (!(param_2 >= param_1 || param_4 <= param_1)) {
    param_1 = (undefined4 *)((int)param_1 + param_3);
    do {
      if (((uint)param_4 & 3) == 0) {
        if (((uint)param_1 & 3) == 0) {
          for (; 0xf < param_3; param_3 = param_3 - 0x10) {
            puVar3 = param_4 + -1;
            uVar8 = param_4[-2];
            uVar7 = param_4[-3];
            uVar6 = param_4[-4];
            param_4 = param_4 + -4;
            param_1[-1] = *puVar3;
            param_1[-2] = uVar8;
            param_1[-3] = uVar7;
            param_1[-4] = uVar6;
            param_1 = param_1 + -4;
          }
          do {
            uVar5 = param_3;
            bVar10 = 3 < uVar5;
            param_3 = uVar5 - 4;
            if (bVar10) {
              param_4 = param_4 + -1;
              param_1 = param_1 + -1;
              *param_1 = *param_4;
            }
          } while (bVar10 && param_3 != 0);
          if (!bVar10) {
            param_3 = uVar5;
          }
        }
        else {
          for (; 7 < param_3; param_3 = param_3 - 8) {
            puVar3 = param_4 + -1;
            uVar6 = param_4[-2];
            param_4 = param_4 + -2;
            param_1[-1] = *puVar3;
            param_1 = param_1 + -2;
            *param_1 = uVar6;
          }
        }
        do {
          bVar10 = param_3 != 0;
          param_3 = param_3 - 1;
          if (bVar10) {
            param_4 = (undefined4 *)((int)param_4 + -1);
            param_1 = (undefined4 *)((int)param_1 + -1);
            *(undefined1 *)param_1 = *(undefined1 *)param_4;
          }
        } while (bVar10 && param_3 != 0);
        return;
      }
      bVar10 = param_3 != 0;
      param_3 = param_3 - 1;
      if (bVar10) {
        param_4 = (undefined4 *)((int)param_4 + -1);
        param_1 = (undefined4 *)((int)param_1 + -1);
        *(undefined1 *)param_1 = *(undefined1 *)param_4;
      }
    } while (bVar10 && param_3 != 0);
    return;
  }
  while( true ) {
    if (param_3 == 0) {
      return;
    }
    if (((uint)param_2 & 3) == 0) break;
    param_3 = param_3 - 1;
    *(undefined1 *)param_1 = *(undefined1 *)param_2;
    param_1 = (undefined4 *)((int)param_1 + 1);
    param_2 = (undefined4 *)((int)param_2 + 1);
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

// ===== 00033390 __decompress_frag_00033390

/* compiler fragment; callers: __decompress */

void __decompress_frag_00033390(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)*param_1;
  iVar2 = *piVar1;
  param_1[2] = iVar2 + (int)piVar1;
  param_1[3] = iVar2 + (int)piVar1 + piVar1[1];
  *param_1 = (int)(piVar1 + 2);
  return;
}

// ===== 000333a4 __decompress_getbyte

/* Keil */

undefined8 __decompress_getbyte(int *param_1)

{
  int *piVar1;
  byte *pbVar2;
  int iVar3;
  
  if (param_1[2] == param_1[3]) {
    piVar1 = (int *)*param_1;
    iVar3 = *piVar1;
    param_1[2] = iVar3 + (int)piVar1;
    param_1[3] = iVar3 + (int)piVar1 + piVar1[1];
    *param_1 = (int)(piVar1 + 2);
  }
  pbVar2 = (byte *)param_1[2];
  param_1[2] = (int)(pbVar2 + 1);
  return CONCAT44(pbVar2,(uint)*pbVar2);
}

// ===== 000333ca __decompress_refill

/* Keil */

undefined4
__decompress_refill(int *param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  int unaff_r9;
  
  if (param_1[2] == param_1[3]) {
    do {
      if (*param_1 == param_1[1]) {
        __decompress_frag_00033566();
      }
      piVar1 = (int *)*param_1;
      iVar3 = *piVar1;
      if ((char)param_1[4] != '\0') {
        iVar3 = iVar3 + unaff_r9;
      }
      param_1[2] = iVar3;
      iVar4 = piVar1[1];
      param_1[3] = iVar4 + iVar3;
      *param_1 = (int)(piVar1 + 2);
    } while (iVar3 == iVar4 + iVar3);
  }
  puVar2 = (undefined1 *)param_1[2];
  param_1[2] = (int)(puVar2 + 1);
  *puVar2 = param_2;
  return param_4;
}

// ===== 0003340a __decompress

/* Keil LZ decompressor */

uint * __decompress(uint *param_1)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  undefined1 *puVar7;
  uint *puVar9;
  uint *puVar8;
  int unaff_r9;
  uint *local_40;
  uint *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  byte local_30;
  uint *local_2c;
  uint *local_28;
  undefined1 *local_24;
  undefined1 *local_20;
  
  local_2c = param_1 + 2;
  local_28 = local_2c + (*param_1 & 0xfffffffe);
  local_24 = (undefined1 *)0x0;
  local_20 = (undefined1 *)0x0;
  local_40 = param_1 + (*param_1 & 0xfffffffe) + 2;
  local_30 = (byte)param_1[1] & 1;
  local_3c = local_40 + (param_1[1] & 0xfffffffe);
  local_38 = (undefined1 *)0x0;
  local_34 = (undefined1 *)0x0;
  while (local_2c != local_28) {
    __decompress_frag_00033390(&local_2c);
    while (local_24 != local_20) {
      uVar2 = __decompress_getbyte(&local_2c);
      uVar6 = uVar2 & 3;
      if (uVar6 == 0) {
        iVar3 = __decompress_getbyte(&local_2c);
        uVar6 = iVar3 + 3;
      }
      uVar5 = uVar2 >> 4;
      if (uVar5 == 0xf) {
        iVar3 = __decompress_getbyte(&local_2c);
        uVar5 = iVar3 + 0xf;
      }
      while (uVar6 = uVar6 - 1, uVar6 != 0) {
        if (local_24 == local_20) {
          __decompress_frag_00033390(&local_2c);
        }
        uVar1 = *local_24;
        local_24 = local_24 + 1;
        __decompress_refill(&local_40,uVar1);
      }
      if (uVar5 != 0) {
        iVar3 = __decompress_getbyte(&local_2c);
        uVar2 = uVar2 >> 2 & 3;
        if (uVar2 == 3) {
          uVar2 = __decompress_getbyte();
        }
        uVar2 = iVar3 + uVar2 * 0x100;
        puVar4 = local_38;
        puVar7 = local_34;
        puVar8 = local_40;
        while ((int)puVar4 - puVar8[-2] < uVar2) {
          uVar2 = uVar2 - ((int)puVar4 - puVar8[-2]);
          puVar4 = (undefined1 *)(puVar8[-4] + puVar8[-3]);
          puVar7 = puVar4;
          puVar8 = puVar8 + -2;
        }
        puVar4 = puVar4 + -uVar2;
        for (iVar3 = uVar5 + 2; iVar3 != 0; iVar3 = iVar3 + -1) {
          if (puVar4 == puVar7) {
            do {
              puVar9 = puVar8 + 1;
              puVar4 = (undefined1 *)*puVar8;
              puVar8 = puVar8 + 2;
              puVar7 = puVar4 + *puVar9;
            } while (puVar4 == puVar7);
          }
          uVar1 = *puVar4;
          if (local_38 == local_34) {
            do {
              if (local_40 == local_3c) {
                __decompress_frag_00033566();
              }
              local_38 = (undefined1 *)*local_40;
              if (local_30 != 0) {
                local_38 = local_38 + unaff_r9;
              }
              local_34 = local_38 + local_40[1];
              local_40 = local_40 + 2;
            } while (local_38 == local_34);
          }
          *local_38 = uVar1;
          puVar4 = puVar4 + 1;
          local_38 = local_38 + 1;
        }
      }
    }
  }
  return local_3c;
}

// ===== 00033566 __decompress_frag_00033566

/* compiler fragment; callers: __decompress,__decompress_refill */

void __decompress_frag_00033566(void)

{
  _sys_exit(1);
  return;
}

// ===== 0003356c _sys_exit

/* exact 1.00 from 0x0802ffec */

void _sys_exit(void)

{
  do {
    software_bkpt(0xab);
  } while( true );
}

// ===== 00036868 __scatterload_zeroinit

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

// ===== 0003689e __scatterload_zeroinit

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

// ===== 00036c80 __scatterload

/* exact 1.00 from 0x0802fe30 */

void __scatterload(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)((int)&DAT_00036ca4 + DAT_00036ca4);
  for (piVar1 = (int *)((int)&DAT_00036ca0 + DAT_00036ca0); piVar1 != piVar2;
      piVar1 = (int *)(*(code *)((int)piVar1 + *piVar1))(piVar1 + 1)) {
  }
  return;
}

// ===== 00036df8 __cpp_initialize__aeabi_

/* exact 1.00 from 0x0802ff4c */

undefined4 __cpp_initialize__aeabi_(int *param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    (*(code *)((int)param_1 + *param_1))();
  }
  return param_4;
}

// ===== 00036e6c __rt_entry

/* exact 1.00 from 0x0802ffbc */

undefined4 __rt_entry(void)

{
  int iVar1;
  
  iVar1 = __rt_lib_init();
  if (iVar1 != 0) {
    __scatterload();
  }
  main(0);
  exit_thunk();
  return 1;
}

// ===== 00036e86 __rt_lib_init

/* callgraph 1.00 from 0x0802ffd6 */

undefined4 __rt_lib_init(void)

{
  return 1;
}

// ===== 00036e8a exit_thunk

/* callgraph 1.00 from 0x0802ffda */

void exit_thunk(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}

// ===== 00036e90 exit

/* fuzzy 1.00 from 0x0802ffe0 */

void exit(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}

