/*
 * generated/third_party/emwin/gui_alloc2.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08022c60 .. 0x08023194
 */
#include "ghidra_types.h"

// ===== 08022c60 GUI__SetClipToDevice

void GUI__SetClipToDevice(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  undefined1 auStack_18 [12];
  
  piVar1 = DAT_08022c8c;
  iVar2 = *(int *)(DAT_08022c90 + (uint)*(byte *)(*DAT_08022c8c + 0x11) * 4);
  (**(code **)(*(int *)(iVar2 + 0xc) + 0x30))(iVar2,auStack_18);
  GUI__IntersectRects(*piVar1 + 8,param_1,auStack_18);
  return;
}

// ===== 08022d60 GUI_ALLOC__Init

void GUI_ALLOC__Init(void)

{
  ulonglong uVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *piVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  ushort *puVar12;
  uint uVar13;
  uint uVar14;
  ushort *puVar15;
  uint uVar16;
  uint uVar17;
  bool bVar18;
  
  piVar3 = DAT_0802300c;
  iVar2 = DAT_08023008;
  if (*(char *)(DAT_08023008 + 0x28) != '\0') {
    return;
  }
  *(undefined1 *)(DAT_08023008 + 0x28) = 1;
  uVar7 = DAT_08023010;
  puVar15 = (ushort *)*piVar3;
  uVar17 = piVar3[1];
  if (0x2800 < uVar17) {
    uVar17 = 0x2800;
  }
  uVar13 = uVar17 >> 2;
  uVar9 = 0;
  do {
    if (uVar13 != 0) {
      bVar18 = (uVar13 & 1) != 0;
      puVar12 = puVar15 + -2;
      if (bVar18) {
        *(uint *)puVar15 = (uint)((ulonglong)uVar7 * (ulonglong)uVar9 >> 0x27) * -0xff + uVar9;
        puVar12 = puVar15;
      }
      uVar14 = (uint)bVar18;
      for (uVar6 = uVar17 >> 3; uVar6 != 0; uVar6 = uVar6 - 1) {
        uVar16 = uVar14 + uVar9;
        *(uint *)(puVar12 + 2) =
             (uint)((ulonglong)uVar7 * (ulonglong)uVar16 >> 0x27) * -0xff + uVar16;
        puVar12 = puVar12 + 4;
        *(uint *)puVar12 =
             uVar16 + 1 + (uint)((ulonglong)uVar7 * (ulonglong)(uVar16 + 1) >> 0x27) * -0xff;
        uVar14 = uVar14 + 2;
      }
      uVar6 = 0;
      puVar12 = puVar15;
      if (uVar13 != 0) {
        do {
          if (uVar6 + uVar9 + (uint)((ulonglong)uVar7 * (ulonglong)(uVar6 + uVar9) >> 0x27) * -0xff
              != *(int *)puVar12) goto LAB_08022f58;
          uVar6 = uVar6 + 1;
          puVar12 = puVar12 + 2;
        } while (uVar6 < uVar13);
      }
    }
    uVar9 = uVar9 + 1;
  } while (uVar9 < 2);
  uVar9 = uVar17 >> 1;
  uVar13 = 0;
  do {
    if (uVar9 != 0) {
      bVar18 = (uVar9 & 1) != 0;
      puVar12 = puVar15 + -1;
      if (bVar18) {
        uVar1 = (ulonglong)uVar7 * (ulonglong)uVar13 >> 0x27;
        *puVar15 = ((short)uVar1 - (short)((uint)uVar1 << 8)) + (short)uVar13;
        puVar12 = puVar15;
      }
      uVar14 = (uint)bVar18;
      for (uVar6 = uVar17 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        uVar16 = uVar14 + uVar13;
        uVar1 = (ulonglong)uVar7 * (ulonglong)uVar16 >> 0x27;
        puVar12[1] = ((short)uVar1 - (short)((uint)uVar1 << 8)) + (short)uVar16;
        uVar1 = (ulonglong)uVar7 * (ulonglong)(uVar16 + 1) >> 0x27;
        puVar12 = puVar12 + 2;
        *puVar12 = (short)(uVar16 + 1) + ((short)uVar1 - (short)((uint)uVar1 << 8));
        uVar14 = uVar14 + 2;
      }
      uVar6 = 0;
      puVar12 = puVar15;
      if (uVar9 != 0) {
        do {
          if (uVar6 + uVar13 +
              (uint)((ulonglong)uVar7 * (ulonglong)(uVar6 + uVar13) >> 0x27) * -0xff !=
              (uint)*puVar12) goto LAB_08022f58;
          uVar6 = uVar6 + 1;
          puVar12 = puVar12 + 1;
        } while (uVar6 < uVar9);
      }
    }
    uVar13 = uVar13 + 1;
  } while (uVar13 < 2);
  uVar13 = 0;
  do {
    if (uVar17 != 0) {
      bVar18 = (uVar17 & 1) != 0;
      puVar12 = (ushort *)((int)puVar15 + -1);
      if (bVar18) {
        *(char *)puVar15 = (char)((ulonglong)uVar7 * (ulonglong)uVar13 >> 0x27) + (char)uVar13;
        puVar12 = puVar15;
      }
      uVar14 = (uint)bVar18;
      for (uVar6 = uVar17 >> 1; uVar6 != 0; uVar6 = uVar6 - 1) {
        uVar16 = uVar14 + uVar13;
        *(char *)((int)puVar12 + 1) =
             (char)((ulonglong)uVar7 * (ulonglong)uVar16 >> 0x27) + (char)uVar16;
        puVar12 = puVar12 + 1;
        *(char *)puVar12 =
             (char)(uVar16 + 1) + (char)((ulonglong)uVar7 * (ulonglong)(uVar16 + 1) >> 0x27);
        uVar14 = uVar14 + 2;
      }
      uVar6 = 0;
      puVar12 = puVar15;
      if (uVar17 != 0) {
        do {
          if (uVar6 + uVar13 +
              (uint)((ulonglong)uVar7 * (ulonglong)(uVar6 + uVar13) >> 0x27) * -0xff !=
              (uint)(byte)*puVar12) goto LAB_08022f58;
          uVar6 = uVar6 + 1;
          puVar12 = (ushort *)((int)puVar12 + 1);
        } while (uVar6 < uVar17);
      }
    }
    uVar13 = uVar13 + 1;
  } while (uVar13 < 2);
  if (uVar17 != 0) {
    puVar12 = (ushort *)((int)puVar15 + -1);
    if ((uVar17 & 1) != 0) {
      *(byte *)puVar15 = 0;
      puVar12 = puVar15;
    }
    for (; uVar9 != 0; uVar9 = uVar9 - 1) {
      *(byte *)((int)puVar12 + 1) = 0;
      *(byte *)(puVar12 + 1) = 0;
      puVar12 = puVar12 + 1;
    }
  }
LAB_08022f58:
  if (piVar3[2] == 0) {
    piVar3[2] = (uint)piVar3[1] >> 2;
  }
  puVar4 = DAT_08023018;
  *DAT_08023018 = DAT_08023014;
  WM__AddCriticalHandle(puVar4);
  uVar7 = 0;
  *(undefined4 *)(iVar2 + 0x20) = 0x5a;
  iVar10 = 0x10;
  piVar5 = (int *)(iVar2 + 0x40);
  do {
    uVar17 = uVar7 & 0xff;
    uVar7 = uVar7 + 1;
    *piVar5 = 0x10 << uVar17;
    iVar10 = iVar10 + -1;
    piVar5 = piVar5 + 2;
  } while (iVar10 != 0);
  iVar10 = *piVar3;
  iVar11 = piVar3[1];
  iVar8 = iVar10 + iVar11;
  *(int *)(iVar2 + 0x34) = iVar8 + -0x14;
  *(int *)(iVar2 + 0x38) = iVar10;
  *(int *)(iVar2 + 0xc) = iVar11;
  *(undefined4 *)(iVar2 + 0x10) = 2;
  *(undefined4 *)(iVar8 + -0x10) = 1;
  uVar7 = 1;
  if (1 < *(int *)(iVar2 + 0x10) - 1U) {
    do {
      *(uint *)(*(int *)(iVar2 + 0x34) + uVar7 * 8 + 4) = uVar7 + 1;
      *(uint *)(*(int *)(iVar2 + 0x34) + uVar7 * 8 + 0xc) = uVar7 + 2;
      uVar7 = uVar7 + 2;
    } while (uVar7 < *(int *)(iVar2 + 0x10) - 1U);
  }
  *(undefined4 *)(iVar2 + 0x24) = 1;
  *(int *)(iVar2 + 4) = *(int *)(iVar2 + 0x10) + -1;
  GUI_ALLOC__FreeBlock(*(undefined4 *)(iVar2 + 0xc),*(undefined4 *)(iVar2 + 0x38));
  GUI_ALLOC__CalcHandleCount();
  *(undefined4 *)(iVar2 + 0x30) = 1;
  return;
}

// ===== 0802301c GUI_ALLOC__RemoveFreeBlock

void GUI_ALLOC__RemoveFreeBlock(int *param_1)

{
  if (*(int **)(DAT_0802304c + param_1[6] * 4) == param_1) {
    *(int *)(DAT_0802304c + param_1[6] * 4) = *param_1;
  }
  if ((int *)param_1[1] != (int *)0x0) {
    *(int *)param_1[1] = *param_1;
  }
  if (*param_1 != 0) {
    *(int *)(*param_1 + 4) = param_1[1];
  }
  *param_1 = 0;
  param_1[1] = 0;
  return;
}

// ===== 08023130 LCD_DrawVLine

/* clipped */

void LCD_DrawVLine(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  iVar1 = *DAT_0802318c;
  iVar2 = (int)*(short *)(iVar1 + 10);
  bVar4 = SBORROW4(iVar2,param_2);
  iVar3 = iVar2 - param_2;
  if (iVar2 <= param_2) {
    iVar2 = (int)*(short *)(iVar1 + 0xe);
    bVar4 = SBORROW4(param_2,iVar2);
    iVar3 = param_2 - iVar2;
  }
  if (iVar2 != param_2 && iVar3 < 0 == bVar4) {
    return;
  }
  if (param_1 < *(short *)(iVar1 + 8)) {
    param_1 = (int)*(short *)(iVar1 + 8);
  }
  if (*(short *)(iVar1 + 0xc) < param_3) {
    param_3 = (int)*(short *)(iVar1 + 0xc);
  }
  if (param_3 < param_1) {
    return;
  }
  iVar3 = *(int *)(DAT_08023190 + (uint)*(byte *)(iVar1 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0802317c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar3 + 0xc) + 8))(iVar3,param_1,param_2,param_3);
  return;
}

