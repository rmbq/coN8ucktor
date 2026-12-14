/*
 * generated/third_party/libc/libc2.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801e2a0 .. 0x0801e420
 */
#include "ghidra_types.h"

// ===== 0801e2a0 memcmp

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

// ===== 0801e302 WM_Invalidate

void WM_Invalidate(undefined4 param_1)

{
  WM_InvalidateRect(param_1,0);
  return;
}

// ===== 0801e308 strlen

/* word-at-a-time */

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
    if ((char)uVar4 == '\0') goto LAB_0801e33a;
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
LAB_0801e33a:
  return (int)puVar2 - (int)((int)param_1 + 1);
}

// ===== 0801e340 rand

/* ARM C library additive generator */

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
  
  iVar2 = DAT_0801e414;
  pcVar4 = (char *)__rt_static_data(DAT_0801e414);
  piVar5 = (int *)__rt_static_data(iVar2 + 4);
  pbVar6 = (byte *)__rt_static_data(iVar2 + 8);
  piVar7 = (int *)__rt_static_data(iVar2 + 0xc);
  iVar3 = DAT_0801e41c;
  iVar2 = DAT_0801e418;
  if (*pcVar4 == '\0') {
    iVar8 = DAT_0801e41c * *piVar5 + DAT_0801e418;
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

