/*
 * generated/third_party/emwin/gui_draw.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801c638 .. 0x0801e1a8
 */
#include "ghidra_types.h"

// ===== 0801c638 WM__InitIVRSearch

/* emWin clip-rectangle iteration start */

undefined4 WM__InitIVRSearch(int param_1)

{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  short **ppsVar5;
  undefined4 uVar6;
  int iVar7;
  short *psStack_30;
  short *psStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  iVar2 = DAT_0801c734;
  piVar1 = DAT_0801c730;
  ppsVar5 = &psStack_30;
  iVar4 = *DAT_0801c730;
  if (*(char *)(iVar4 + 0x54) == '\0') {
    WM__SetClipFromWindow();
    return 1;
  }
  iVar7 = *(int *)(DAT_0801c734 + 0x14) + 1;
  *(int *)(DAT_0801c734 + 0x14) = iVar7;
  if (1 < iVar7) {
    return 1;
  }
  psStack_30 = (short *)GUI_ALLOC_LockH(*(undefined4 *)(iVar4 + 0x48));
  pcVar3 = DAT_0801c738;
  *(undefined4 *)(iVar2 + 0x10) = 0xffffffff;
  if (*pcVar3 == '\0') {
    if ((*(byte *)(psStack_30 + 0x14) & 2) == 0) {
      *(int *)(iVar2 + 0x14) = *(int *)(iVar2 + 0x14) + -1;
      GUI_ALLOC_UnlockH(&psStack_30);
      return 0;
    }
    uStack_28 = *(undefined4 *)psStack_30;
    uStack_24 = *(undefined4 *)(psStack_30 + 2);
  }
  else {
    uStack_28 = *(undefined4 *)(psStack_30 + 4);
    uStack_24 = *(undefined4 *)(psStack_30 + 6);
  }
  if (param_1 != 0) {
    GUI__IntersectRect(&uStack_28,param_1);
  }
  if (*(int *)(*piVar1 + 0x44) != 0) {
    psStack_2c = psStack_30;
    uStack_20 = **(undefined4 **)(*piVar1 + 0x44);
    uStack_1c = (*(undefined4 **)(*piVar1 + 0x44))[1];
    if (*(int *)(pcVar3 + 0x28) != 0) {
      GUI_ALLOC_UnlockH(&psStack_2c);
      psStack_2c = (short *)GUI_ALLOC_LockH(*(undefined4 *)(pcVar3 + 0x28));
    }
    GUI_MoveRect(&uStack_20,(int)*psStack_2c,(int)psStack_2c[1]);
    GUI__IntersectRect(&uStack_28,&uStack_20);
    ppsVar5 = &psStack_2c;
  }
  GUI_ALLOC_UnlockH(ppsVar5);
  if ((*(int *)(pcVar3 + 0x28) == 0) || (iVar4 = WM__ClipAtParentBorders(&uStack_28), iVar4 != 0)) {
    iVar7 = WM__ClipAtParentBorders(&uStack_28,*(undefined4 *)(*piVar1 + 0x48));
    iVar4 = DAT_0801c73c;
    if (iVar7 != 0) {
      *(undefined4 *)(DAT_0801c73c + 0x100) = uStack_28;
      *(undefined4 *)(iVar4 + 0x104) = uStack_24;
      uVar6 = WM__GetNextIVR();
      return uVar6;
    }
  }
  *(int *)(iVar2 + 0x14) = *(int *)(iVar2 + 0x14) + -1;
  return 0;
}

// ===== 0801c740 GUI__DrawLine

/* emWin */

void GUI__DrawLine(int param_1,int param_2,int param_3,int param_4,undefined4 param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  bool bVar10;
  bool bVar11;
  undefined4 local_30;
  short sStack_2c;
  short sStack_2a;
  short sStack_28;
  short sStack_26;
  short sStack_24;
  short sStack_22;
  
  piVar1 = DAT_0801c9ac;
  if (*(byte *)(*DAT_0801c9ac + 0x18) == 1) {
    local_30 = param_5;
    GUI__DrawLineEx(param_1,param_2);
    return;
  }
  iVar9 = param_1 - param_3;
  iVar8 = param_2 - param_4;
  if (iVar9 == 0 && iVar8 == 0) {
    return;
  }
  iVar6 = *(byte *)(*DAT_0801c9ac + 0x18) - 1;
  bVar10 = iVar9 < 0;
  if (bVar10) {
    iVar9 = -iVar9;
  }
  bVar11 = iVar8 < 0;
  if (bVar11) {
    iVar8 = -iVar8;
  }
  iVar3 = iVar8;
  iVar2 = iVar9;
  if (iVar9 < iVar8) {
    iVar3 = iVar9;
    iVar2 = iVar8;
  }
  iVar2 = (iVar3 * 0x400 + iVar2 / 2) / iVar2;
  iVar3 = iVar2 >> 6;
  iVar2 = 0x10 - (iVar2 >> 2 & 0xfU);
  iVar7 = iVar2 * *(short *)(DAT_0801c9b0 + iVar3 * 2);
  if (iVar2 != 0x10) {
    iVar7 = (int)*(short *)(DAT_0801c9b0 + iVar3 * 2 + 2) * (0x10 - iVar2) + iVar7;
  }
  iVar3 = (int)(iVar7 + 8 + ((uint)(iVar7 + 8 >> 0x1f) >> 0x1c)) >> 4;
  if (iVar9 < iVar8) {
    iVar3 = 0x400 - iVar3;
  }
  if (bVar10) {
    iVar3 = 0x800 - iVar3;
  }
  if (bVar11) {
    iVar3 = 0x1000 - iVar3;
  }
  uVar4 = iVar3 + 0x800U & 0xfff;
  uVar5 = uVar4;
  if (0x800 < uVar4) {
    uVar5 = uVar4 - 0x800;
  }
  if (0x400 < (int)uVar5) {
    uVar5 = 0x800 - uVar5;
  }
  iVar9 = (int)uVar5 >> 6;
  iVar8 = -(uVar5 & 0x3f);
  iVar2 = iVar8 + 0x40;
  iVar7 = iVar2 * (uint)*(ushort *)(DAT_0801c9b4 + iVar9 * 2);
  bVar10 = SBORROW4(iVar2,0x40);
  if (iVar2 != 0x40) {
    bVar10 = SBORROW4(iVar9,0x10);
    iVar8 = iVar9 + -0x10;
  }
  if (iVar8 < 0 != bVar10) {
    iVar7 = (uint)*(ushort *)(DAT_0801c9b4 + iVar9 * 2 + 2) * (0x40 - iVar2) + iVar7;
  }
  uVar5 = iVar7 + 0x20U >> 6;
  if (0x800 < uVar4) {
    uVar5 = -uVar5;
  }
  iVar9 = uVar5 * iVar6;
  uVar4 = iVar3 + 0x400U & 0xfff;
  uVar5 = uVar4;
  if (0x800 < uVar4) {
    uVar5 = uVar4 - 0x800;
  }
  if (0x400 < (int)uVar5) {
    uVar5 = 0x800 - uVar5;
  }
  iVar2 = (int)uVar5 >> 6;
  iVar8 = -(uVar5 & 0x3f);
  iVar3 = iVar8 + 0x40;
  bVar10 = SBORROW4(iVar3,0x40);
  iVar7 = (uint)*(ushort *)(DAT_0801c9b4 + iVar2 * 2) * iVar3;
  if (iVar3 != 0x40) {
    bVar10 = SBORROW4(iVar2,0x10);
    iVar8 = iVar2 + -0x10;
  }
  if (iVar8 < 0 != bVar10) {
    iVar7 = (uint)*(ushort *)(DAT_0801c9b4 + iVar2 * 2 + 2) * (0x40 - iVar3) + iVar7;
  }
  uVar5 = iVar7 + 0x20U >> 6;
  if (0x800 < uVar4) {
    uVar5 = -uVar5;
  }
  iVar6 = uVar5 * iVar6;
  bVar10 = iVar9 < 0;
  if (bVar10) {
    iVar9 = -iVar9;
  }
  iVar9 = iVar9 + 0x200 >> 10;
  if (bVar10) {
    iVar9 = -iVar9;
  }
  if (iVar6 < 0) {
    iVar8 = -(0x200 - iVar6 >> 10);
  }
  else {
    iVar8 = iVar6 + 0x200 >> 10;
  }
  if (iVar9 < 1) {
    iVar6 = iVar9 - (iVar9 >> 0x1f);
    iVar9 = (iVar9 + -1) - (iVar9 + -1 >> 0x1f);
  }
  else {
    iVar6 = (iVar9 + 1) - (iVar9 + 1 >> 0x1f);
    iVar9 = iVar9 - (iVar9 >> 0x1f);
  }
  if (iVar8 < 1) {
    iVar3 = iVar8 - (iVar8 >> 0x1f);
  }
  else {
    iVar3 = (iVar8 + 1) - (iVar8 + 1 >> 0x1f);
  }
  if (iVar8 < 1) {
    iVar8 = (iVar8 + -1) - (iVar8 + -1 >> 0x1f);
  }
  else {
    iVar8 = iVar8 - (iVar8 >> 0x1f);
  }
  sStack_28 = (short)(iVar9 >> 1);
  sStack_2c = (short)param_1 - sStack_28;
  sStack_28 = (short)param_3 - sStack_28;
  sStack_24 = (short)(iVar6 >> 1) + (short)param_3;
  sStack_26 = (short)(iVar8 >> 1);
  sStack_2a = (short)param_2 - sStack_26;
  sStack_26 = (short)param_4 - sStack_26;
  sStack_22 = (short)(iVar3 >> 1) + (short)param_4;
  GUI_FillPolygon(&local_30,4,0);
  if (*(char *)(*piVar1 + 0x19) == '\0') {
    LCD_DrawPixel(param_1,param_2);
  }
  if (*(char *)(*piVar1 + 0x19) == '\0') {
    LCD_DrawPixel(param_3,param_4);
  }
  return;
}

// ===== 0801c9b8 WM__GetNextIVR

/* emWin clip-rectangle iteration next */

undefined4 WM__GetNextIVR(void)

{
  bool bVar1;
  int *piVar2;
  short *psVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 *puStack_40;
  undefined4 *puStack_3c;
  undefined4 *puStack_38;
  int iStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  
  iVar4 = DAT_0801ccf8;
  psVar3 = DAT_0801ccf4;
  piVar2 = DAT_0801ccf0;
  if (*(char *)(*DAT_0801ccf0 + 0x54) == '\0') {
    return 0;
  }
  iVar7 = *(int *)(DAT_0801ccf4 + 10);
  if (iVar7 < 2) {
    iVar7 = *(int *)(DAT_0801ccf4 + 8);
    *(int *)(DAT_0801ccf4 + 8) = iVar7 + 1;
    uStack_44 = *(undefined4 *)(iVar4 + 0x10c);
    if (iVar7 + 1 == 0) {
      sVar6 = *psVar3;
      sVar5 = psVar3[1];
      goto LAB_0801ca34;
    }
    uStack_48 = CONCAT22(psVar3[5],psVar3[6] + 1);
    if ((short)(psVar3[6] + 1) <= psVar3[2]) goto LAB_0801ca38;
    do {
      sVar6 = *psVar3;
      sVar5 = psVar3[7] + 1;
LAB_0801ca34:
      uStack_48 = CONCAT22(sVar5,sVar6);
LAB_0801ca38:
      if (psVar3[3] < uStack_48._2_2_) goto LAB_0801cce8;
      iStack_34 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar2 + 0x48));
      if ((short)uStack_48 == *psVar3) {
        uStack_44 = *(undefined4 *)(psVar3 + 2);
        iVar7 = *(int *)(*piVar2 + 0x48);
        while (iVar7 != 0) {
          iVar8 = WM_H2P();
          iVar7 = *(int *)(iVar8 + 0x20);
          while (iVar7 != 0) {
            puStack_38 = (undefined4 *)GUI_ALLOC_LockH(iVar7);
            uVar10 = puStack_38[10];
            if ((uVar10 & 2) != 0) {
              uStack_28 = *puStack_38;
              uStack_24 = puStack_38[1];
              iVar7 = GUI_RectsIntersect(&uStack_48,&uStack_28);
              if (iVar7 != 0) {
                if ((uVar10 & 1) == 0) {
                  if (uStack_48._2_2_ < *(short *)((int)puStack_38 + 2)) {
                    iVar7 = (int)uStack_44._2_2_;
                    if (uStack_28._2_2_ + -1 <= (int)uStack_44._2_2_) {
                      iVar7 = uStack_28._2_2_ + -1;
                    }
                    sVar6 = (short)iVar7;
                  }
                  else {
                    sVar6 = uStack_44._2_2_;
                    if (uStack_24._2_2_ <= uStack_44._2_2_) {
                      sVar6 = uStack_24._2_2_;
                    }
                  }
                  uStack_44 = CONCAT22(sVar6,(undefined2)uStack_44);
                }
                else {
                  for (iVar7 = puStack_38[7]; iVar7 != 0; iVar7 = *(int *)(iVar7 + 0x20)) {
                    WM__InvalidateArea(iVar7,&uStack_48,&uStack_28);
                    iVar7 = WM_H2P(iVar7);
                  }
                }
              }
            }
            iVar7 = puStack_38[8];
            GUI_ALLOC_UnlockH(&puStack_38);
          }
          iVar7 = *(int *)(iVar8 + 0x18);
        }
        WM__InvalidateArea(*(undefined4 *)(iStack_34 + 0x1c),&uStack_48,0);
      }
LAB_0801cae8:
      do {
        uStack_44 = CONCAT22(uStack_44._2_2_,(short)uStack_48);
        for (iVar7 = *(int *)(*piVar2 + 0x48); iVar7 != 0; iVar7 = *(int *)(iVar7 + 0x18)) {
          iVar7 = WM_H2P();
          bVar1 = false;
          iVar8 = *(int *)(iVar7 + 0x20);
          if (iVar8 != 0) {
            do {
              puStack_3c = (undefined4 *)GUI_ALLOC_LockH(iVar8);
              uVar10 = puStack_3c[10];
              if ((uVar10 & 2) != 0) {
                uStack_28 = *puStack_3c;
                uStack_24 = puStack_3c[1];
                iVar8 = GUI_RectsIntersect(&uStack_48,&uStack_28);
                if (iVar8 != 0) {
                  if ((uVar10 & 1) == 0) {
                    uStack_48 = CONCAT22(uStack_48._2_2_,(short)uStack_24 + 1);
                    bVar1 = true;
                  }
                  else {
                    for (iVar8 = puStack_3c[7]; iVar8 != 0; iVar8 = *(int *)(iVar8 + 0x20)) {
                      iVar9 = WM__IsCovered(iVar8,&uStack_48,&uStack_28);
                      if (iVar9 != 0) {
                        bVar1 = true;
                      }
                      iVar8 = WM_H2P(iVar8);
                    }
                  }
                }
              }
              iVar8 = puStack_3c[8];
              GUI_ALLOC_UnlockH(&puStack_3c);
            } while (iVar8 != 0);
            if (bVar1) goto LAB_0801cae8;
          }
        }
        iVar7 = WM__IsCovered(*(undefined4 *)(iStack_34 + 0x1c),&uStack_48,0);
      } while (iVar7 != 0);
      uStack_44 = CONCAT22(uStack_44._2_2_,psVar3[2]);
      if ((short)uStack_48 <= psVar3[2]) goto LAB_0801cbe8;
      *(undefined4 *)(iVar4 + 0x108) = uStack_48;
      *(undefined4 *)(iVar4 + 0x10c) = uStack_44;
      GUI_ALLOC_UnlockH(&iStack_34);
    } while( true );
  }
LAB_0801c9e0:
  *(int *)(psVar3 + 10) = iVar7 + -1;
  return 0;
LAB_0801cbe8:
  iVar7 = *(int *)(*piVar2 + 0x48);
  while (iVar7 != 0) {
    iVar8 = WM_H2P();
    iVar7 = *(int *)(iVar8 + 0x20);
    while (iVar7 != 0) {
      puStack_40 = (undefined4 *)GUI_ALLOC_LockH(iVar7);
      uVar10 = puStack_40[10];
      if ((uVar10 & 2) != 0) {
        uStack_28 = *puStack_40;
        uStack_24 = puStack_40[1];
        iVar7 = GUI_RectsIntersect(&uStack_48,&uStack_28);
        if (iVar7 != 0) {
          if ((uVar10 & 1) == 0) {
            uStack_44 = CONCAT22(uStack_44._2_2_,(short)uStack_28 + -1);
          }
          else {
            for (iVar7 = puStack_40[7]; iVar7 != 0; iVar7 = *(int *)(iVar7 + 0x20)) {
              WM__InvalidateAreaChildren(iVar7,&uStack_48,&uStack_28);
              iVar7 = WM_H2P(iVar7);
            }
          }
        }
      }
      iVar7 = puStack_40[8];
      GUI_ALLOC_UnlockH(&puStack_40);
    }
    iVar7 = *(int *)(iVar8 + 0x18);
  }
  iVar7 = *(int *)(iStack_34 + 0x1c);
  while (iVar7 != 0) {
    puStack_40 = (undefined4 *)GUI_ALLOC_LockH(iVar7);
    uVar10 = puStack_40[10];
    if ((uVar10 & 2) != 0) {
      uStack_30 = *puStack_40;
      uStack_2c = puStack_40[1];
      iVar7 = GUI_RectsIntersect(&uStack_48,&uStack_30);
      if (iVar7 != 0) {
        if ((uVar10 & 1) == 0) {
          uStack_44 = CONCAT22(uStack_44._2_2_,(short)uStack_30 + -1);
        }
        else {
          for (iVar7 = puStack_40[7]; iVar7 != 0; iVar7 = *(int *)(iVar7 + 0x20)) {
            WM__InvalidateAreaChildren(iVar7,&uStack_48,&uStack_30);
            iVar7 = WM_H2P(iVar7);
          }
        }
      }
    }
    iVar7 = puStack_40[8];
    GUI_ALLOC_UnlockH(&puStack_40);
  }
  GUI_ALLOC_UnlockH(&iStack_34);
  if (*(int *)(psVar3 + 8) < 0x4e21) {
    *(undefined4 *)(iVar4 + 0x108) = uStack_48;
    *(undefined4 *)(iVar4 + 0x10c) = uStack_44;
    WM__SetClipFromWindow();
    return 1;
  }
LAB_0801cce8:
  iVar7 = *(int *)(psVar3 + 10);
  goto LAB_0801c9e0;
}

// ===== 0801ccfc GUI__GetFontSizeY

int GUI__GetFontSizeY(void)

{
  return (uint)*(byte *)(*(int *)(*DAT_0801cd0c + 0x1c) + 0x18) *
         (uint)*(byte *)(*(int *)(*DAT_0801cd0c + 0x1c) + 0x1b);
}

// ===== 0801cd10 GUI__GetNumChars

int GUI__GetNumChars(int param_1)

{
  int iVar1;
  int iVar2;
  int local_10;
  
  iVar2 = 0;
  if (param_1 != 0) {
    local_10 = param_1;
    iVar1 = GUI_UC__GetCharCodeInc(&local_10);
    while (iVar1 != 0) {
      iVar2 = iVar2 + 1;
      iVar1 = GUI_UC__GetCharCodeInc(&local_10);
    }
  }
  return iVar2;
}

// ===== 0801cd30 GUI__GetLineDistX

int GUI__GetLineDistX(int param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  code *extraout_r2;
  code *pcVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int local_20 [2];
  int local_18;
  int local_14;
  
  local_18 = param_1;
  local_14 = param_2;
  local_18 = (*(code *)*DAT_0801cd9c)(param_1,&local_14);
  iVar4 = 0;
  if (local_18 != 0) {
    uVar5 = 0;
    puVar2 = *(undefined4 **)(*(int *)(*DAT_0801cda0 + 0x1c) + 0x14);
    pcVar3 = extraout_r2;
    if (puVar2 != (undefined4 *)0x0) {
      pcVar3 = (code *)*puVar2;
    }
    if (puVar2 != (undefined4 *)0x0 && pcVar3 != (code *)0x0) {
      iVar4 = (*pcVar3)(local_18,local_14);
      return iVar4;
    }
    while (local_14 = local_14 + -1, -1 < local_14) {
      uVar5 = GUI_UC__GetCharCodeInc(&local_18);
      iVar1 = GUI_UC_CalcSize();
      iVar4 = iVar4 + iVar1;
    }
    iVar6 = 0;
    local_20[0] = 0;
    iVar1 = GUI_UC_Encode(uVar5,local_20);
    if (iVar1 < local_20[0]) {
      iVar6 = local_20[0] - iVar1;
    }
    iVar4 = iVar4 + iVar6;
  }
  return iVar4;
}

// ===== 0801cda4 LCD_GetBkColor

undefined4 LCD_GetBkColor(void)

{
  return **(undefined4 **)(*DAT_0801cdb0 + 0x38);
}

// ===== 0801cdb4 LCD_Index2Color

/* via display driver vtable */

void LCD_Index2Color(void)

{
                    /* WARNING: Could not recover jumptable at 0x0801cdc4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(*(int *)(DAT_0801cdcc + (uint)*(byte *)(*DAT_0801cdc8 + 0x11) * 4) + 0x10) +
              4))();
  return;
}

// ===== 0801cdd0 GUI_MEMDEV_CreateEx

/* emWin */

int GUI_MEMDEV_CreateEx(undefined4 param_1,undefined4 param_2,int param_3,uint param_4,uint param_5,
                       undefined4 param_6,undefined4 param_7)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int *local_3c [2];
  undefined4 local_34;
  undefined4 local_30;
  int iStack_2c;
  uint uStack_28;
  
  piVar1 = DAT_0801ced4;
  iVar8 = 0;
  local_34 = param_1;
  local_30 = param_2;
  iStack_2c = param_3;
  uStack_28 = param_4;
  iVar2 = GUI_DEVICE_Create(param_6,param_7,0,*(undefined1 *)(*DAT_0801ced4 + 0x11));
  if (iVar2 != 0) {
    (**(code **)(*(int *)(iVar2 + 0x10) + 8))();
    iVar3 = GUI__GetBitsPerPixel();
    uVar7 = param_3 * iVar3 + 7U >> 3;
    iVar4 = LCD_GetBitsPerPixelMax();
    if ((param_5 & 1) == 0) {
      iVar4 = ((int)(iVar4 + ((uint)(iVar4 >> 0x1f) >> 0x1e)) >> 2) * 3;
    }
    uVar6 = param_4;
    if ((int)param_4 < 1) {
      if (uVar7 == 0) {
        uVar5 = 0;
      }
      else {
        uVar5 = (iVar4 - 0x18U) / uVar7;
      }
      uVar6 = -param_4;
      if ((int)uVar5 <= (int)-param_4) {
        uVar6 = uVar5;
      }
    }
    if ((param_5 & 1) == 0) {
      iVar8 = GUI_MEMDEV_CreateMono(local_34,local_30,param_3,uVar6,0);
    }
    if ((int)uVar6 < 1) {
      GUI_DEVICE_LinkFree_thunk(iVar2);
      return 0;
    }
    if ((param_5 & 1) == 0) {
      iVar4 = GUI_ALLOC_AllocZero(uVar6 * uVar7 + 0x18);
    }
    else {
      iVar4 = GUI_ALLOC_AllocNoInit();
    }
    if (iVar4 != 0) {
      local_3c[0] = (int *)GUI_ALLOC_LockH();
      *local_3c[0] = iVar2;
      *(short *)(local_3c[0] + 1) = (short)local_34;
      *(short *)((int)local_3c[0] + 6) = (short)local_30;
      *(short *)(local_3c[0] + 2) = (short)param_3;
      *(short *)((int)local_3c[0] + 10) = (short)uVar6;
      local_3c[0][5] = iVar8;
      local_3c[0][3] = uVar7;
      local_3c[0][4] = iVar3;
      GUI_ALLOC_UnlockH(local_3c);
      *(int *)(iVar2 + 8) = iVar4;
      *(undefined4 *)(iVar2 + 0x10) = param_7;
      *(uint *)(iVar2 + 0x18) = (uint)*(byte *)(*piVar1 + 0x11);
      return iVar4;
    }
    GUI_DEVICE_LinkFree_thunk(iVar2);
    if (iVar8 != 0) {
      GUI_ALLOC_Free(iVar8);
    }
  }
  return 0;
}

// ===== 0801ced8 GUI_SelectLCD

/* emWin */

void GUI_SelectLCD(void)

{
  GUI_Lock();
  GUI__SelectLCD();
  LCD_UpdateColorIndices();
  GUI__SetMemdevDirty();
  GUI_Unlock();
  return;
}

// ===== 0801cef8 GUI_MEMDEV__Begin

void GUI_MEMDEV__Begin(void)

{
  *(undefined1 *)(*DAT_0801cf14 + 0x54) = 0;
  GUI_Lock();
  GUI_DEVICE_Select();
  GUI_Unlock();
  return;
}

// ===== 0801cf18 GUI_DEVICE_Link

/* emWin */

undefined4 GUI_DEVICE_Link(int *param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  bool bVar6;
  
  iVar1 = 0;
  if (param_1 != (int *)0x0) {
    param_3 = param_1[6];
    iVar1 = param_3 + -0x10;
  }
  if (iVar1 < 0 == (param_1 != (int *)0x0 && SBORROW4(param_3,0x10))) {
    return 1;
  }
  piVar2 = *(int **)(DAT_0801cfbc + param_3 * 4);
  if (piVar2 == (int *)0x0) {
    *(int **)(DAT_0801cfbc + param_3 * 4) = param_1;
    return 0;
  }
  piVar5 = (int *)piVar2[1];
  if ((int *)piVar2[1] != (int *)0x0) {
    do {
      piVar2 = piVar5;
      piVar5 = (int *)piVar2[1];
    } while ((int *)piVar2[1] != (int *)0x0);
    if (piVar2 == (int *)0x0) {
      return 1;
    }
  }
  uVar3 = *(uint *)param_1[3];
  while ((int)uVar3 < *(int *)piVar2[3]) {
    piVar2 = (int *)*piVar2;
    if (piVar2 == (int *)0x0) {
      return 1;
    }
  }
  if (piVar2 == (int *)0x0) {
    return 1;
  }
  uVar4 = *(uint *)piVar2[3];
  bVar6 = uVar4 == uVar3;
  if (bVar6) {
    uVar4 = (uint)*(ushort *)(param_1 + 5);
  }
  piVar5 = piVar2;
  if (bVar6 && uVar4 == 1) {
    do {
      piVar5 = (int *)*piVar2;
      if (piVar5 == (int *)0x0) {
        piVar5 = piVar2;
        if (piVar2 == (int *)0x0) {
          return 1;
        }
        break;
      }
      piVar2 = piVar5;
    } while ((int)uVar3 <= *(int *)piVar5[3]);
  }
  if ((int *)piVar5[1] == (int *)0x0) {
    *(int **)(DAT_0801cfbc + param_3 * 4) = param_1;
  }
  else {
    *(int *)piVar5[1] = (int)param_1;
    param_1[1] = piVar5[1];
  }
  piVar5[1] = (int)param_1;
  if (param_1 == piVar5) {
    piVar5 = (int *)0x0;
  }
  *param_1 = (int)piVar5;
  return 0;
}

// ===== 0801cfc0 LCD_UpdateColorIndices

void LCD_UpdateColorIndices(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  piVar1 = DAT_0801cfe0;
  LCD__SetColorIndex(*(undefined4 *)(*DAT_0801cfe0 + 0x30));
  LCD__SetColorIndexPtr();
  uVar2 = LCD__SetColorIndex(*(undefined4 *)(*piVar1 + 0x34));
  iVar3 = *DAT_0802114c;
  if ((*(byte *)(iVar3 + 0x10) & 4) == 0) {
    puVar4 = *(undefined4 **)(iVar3 + 0x38);
  }
  else {
    puVar4 = *(undefined4 **)(iVar3 + 0x3c);
  }
  *puVar4 = uVar2;
  return;
}

// ===== 0801cfe4 GUI_DEVICE_Select

void GUI_DEVICE_Select(void)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_0801cffc + (uint)*(byte *)(*DAT_0801cff8 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0801cff6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x30))(iVar1,*DAT_0801cff8 + 8);
  return;
}

// ===== 0801d000 LCD_FillRect

/* clipped */

void LCD_FillRect(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = *DAT_0801d064;
  if (param_1 < *(short *)(iVar1 + 8)) {
    param_1 = (int)*(short *)(iVar1 + 8);
  }
  if (*(short *)(iVar1 + 0xc) < param_3) {
    param_3 = (int)*(short *)(iVar1 + 0xc);
  }
  if (param_3 < param_1) {
    return;
  }
  if (param_2 < *(short *)(iVar1 + 10)) {
    param_2 = (int)*(short *)(iVar1 + 10);
  }
  if (*(short *)(iVar1 + 0xe) < param_4) {
    param_4 = (int)*(short *)(iVar1 + 0xe);
  }
  if (param_4 < param_2) {
    return;
  }
  iVar1 = *(int *)(DAT_0801d068 + (uint)*(byte *)(iVar1 + 0x11) * 4);
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x10))(iVar1,param_1,param_2,param_3,param_4);
  return;
}

// ===== 0801d06c GUI__GetBaseline

uint GUI__GetBaseline(void)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  
  uVar3 = 0;
  GUI_Lock();
  iVar1 = *DAT_0801d0a4;
  bVar2 = *(byte *)(iVar1 + 0x2c) & 0xc;
  if (bVar2 == 4) {
    uVar3 = *(byte *)(*(int *)(iVar1 + 0x1c) + 0x18) - 1;
  }
  else if (bVar2 == 8 || bVar2 == 0xc) {
    uVar3 = (uint)(*(byte *)(*(int *)(iVar1 + 0x1c) + 0x18) >> 1);
  }
  GUI_Unlock();
  return uVar3;
}

// ===== 0801d0a8 GUI__GetLineNumChars

int GUI__GetLineNumChars(int param_1,int param_2,code *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  bool bVar5;
  int local_18;
  int iStack_14;
  
  iVar3 = 0;
  if (param_1 != 0) {
    iVar2 = *(int *)(*(int *)(*DAT_0801d0e8 + 0x1c) + 0x14);
    if (iVar2 != 0) {
      param_3 = *(code **)(iVar2 + 4);
    }
    local_18 = param_1;
    iStack_14 = param_2;
    if (iVar2 != 0 && param_3 != (code *)0x0) {
      iVar3 = (*param_3)(param_1,param_2);
      return iVar3;
    }
    if (0 < param_2) {
      do {
        iVar1 = GUI_UC__GetCharCodeInc(&local_18);
        bVar4 = iVar1 != 0;
        iVar2 = iVar1;
        if (bVar4) {
          iVar2 = iVar1 + -10;
        }
        bVar5 = bVar4 && SBORROW4(iVar1,10);
        if (bVar4 && iVar1 != 10) {
          iVar3 = iVar3 + 1;
          bVar5 = SBORROW4(iVar3,param_2);
          iVar2 = iVar3 - param_2;
        }
      } while (iVar2 < 0 != bVar5);
    }
  }
  return iVar3;
}

// ===== 0801d0ec GUI__DispLine

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GUI__DispLine(undefined4 param_1,int param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  code *pcVar6;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28 [2];
  int local_20;
  
  puVar3 = DAT_0801d284;
  piVar2 = DAT_0801d280;
  puVar1 = DAT_0801d27c;
  if (*DAT_0801d278 == 0) {
    iVar4 = *DAT_0801d280;
    local_30._0_2_ = (short)*param_3;
    local_30._2_2_ = (short)((uint)*param_3 >> 0x10);
    local_30 = CONCAT22(local_30._2_2_ + *(short *)(iVar4 + 0x50),
                        (short)local_30 + *(short *)(iVar4 + 0x4c));
    local_2c._0_2_ = (short)param_3[1];
    local_2c._2_2_ = (short)((uint)param_3[1] >> 0x10);
    local_2c = CONCAT22(*(short *)(iVar4 + 0x50) + local_2c._2_2_,
                        (short)local_2c + *(short *)(iVar4 + 0x4c));
    iVar4 = WM__InitIVRSearch(&local_30);
    uVar5 = local_30;
    while (iVar4 != 0) {
      iVar4 = *piVar2;
      local_30._0_2_ = (short)uVar5;
      *(short *)(iVar4 + 0x22) = (short)local_30;
      local_30._2_2_ = (short)((uint)uVar5 >> 0x10);
      *(short *)(iVar4 + 0x24) = local_30._2_2_;
      local_30 = uVar5;
      local_28[0] = param_1;
      local_20 = param_2;
      local_28[0] = (*(code *)*puVar1)(param_1,&local_20);
      if ((*(int *)(*piVar2 + 0x14) == 0) ||
         (iVar4 = GUI_RectsIntersect(*(int *)(*piVar2 + 0x14),&local_30), iVar4 != 0)) {
        LCD_InitLayers(1);
        iVar4 = *(int *)(*(int *)(*piVar2 + 0x1c) + 0x14);
        if (iVar4 == 0) {
          while (local_20 = local_20 + -1, -1 < local_20) {
            uVar5 = GUI_UC__GetCharCodeInc(local_28);
            (*(code *)**(undefined4 **)(*piVar2 + 0x1c))(uVar5);
            pcVar6 = (code *)*puVar3;
            if (pcVar6 != (code *)0x0) {
              (*pcVar6)(uVar5);
            }
          }
        }
        else {
          (**(code **)(iVar4 + 8))(local_28[0],local_20);
        }
        LCD_InitLayers(0);
      }
      iVar4 = WM__GetNextIVR();
      uVar5 = local_30;
    }
    iVar4 = *piVar2;
    *(short *)(iVar4 + 0x22) = *(short *)(iVar4 + 0x22) - *(short *)(iVar4 + 0x4c);
    *(short *)(iVar4 + 0x24) = *(short *)(iVar4 + 0x24) - *(short *)(iVar4 + 0x50);
    return;
  }
  iVar4 = WM__InitIVRSearch(0);
  if (iVar4 == 0) {
    return;
  }
  do {
    local_20 = param_2;
    local_28[0] = (*(code *)*puVar1)(param_1,&local_20);
    if ((*(int *)(*piVar2 + 0x14) == 0) ||
       (iVar4 = GUI_RectsIntersect(*(int *)(*piVar2 + 0x14),&local_30), iVar4 != 0)) {
      LCD_InitLayers(1);
      iVar4 = *(int *)(*(int *)(*piVar2 + 0x1c) + 0x14);
      if (iVar4 == 0) {
        while (local_20 = local_20 + -1, -1 < local_20) {
          uVar5 = GUI_UC__GetCharCodeInc(local_28);
          (*(code *)**(undefined4 **)(*piVar2 + 0x1c))(uVar5);
          pcVar6 = (code *)*puVar3;
          if (pcVar6 != (code *)0x0) {
            (*pcVar6)(uVar5);
          }
        }
      }
      else {
        (**(code **)(iVar4 + 8))(local_28[0],local_20);
      }
      LCD_InitLayers(0);
    }
    iVar4 = WM__GetNextIVR();
  } while (iVar4 != 0);
  return;
}

// ===== 0801d288 GUI__AdvanceChars

int GUI__AdvanceChars(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = DAT_0801d2b0;
  iVar3 = 0;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    iVar2 = (**(code **)(*piVar1 + 4))(param_1);
    param_1 = param_1 + iVar2;
    iVar3 = iVar3 + iVar2;
  }
  return iVar3;
}

// ===== 0801d2b4 GUI_GetLayerDevice

undefined4 GUI_GetLayerDevice(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = LCD__CallDriver(param_1);
  GUI_Unlock();
  return uVar1;
}

// ===== 0801d2cc GUI_SelectLayer

/* emWin */

undefined1 GUI_SelectLayer(uint param_1)

{
  undefined1 uVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = DAT_0801d2fc;
  uVar1 = *(undefined1 *)(*DAT_0801d2fc + 0x11);
  GUI_Lock();
  if ((param_1 < 0x10) && (iVar3 = GUI_DEVICE__GetpDriver(param_1), iVar3 != 0)) {
    *(char *)(*piVar2 + 0x11) = (char)param_1;
    GUI_SelectLCD();
    *DAT_0801d300 = param_1;
  }
  GUI_Unlock();
  return uVar1;
}

// ===== 0801d304 GUI__SetMemdevDirty

void GUI__SetMemdevDirty(void)

{
  *(undefined1 *)(*DAT_0801d310 + 0x54) = 1;
  return;
}

// ===== 0801d314 GUI_MEMDEV_WriteAt

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* emWin */

void GUI_MEMDEV_WriteAt(int param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  int iVar5;
  code *pcVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  int iVar10;
  int *piVar11;
  int *piVar12;
  undefined2 *puVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  code *pcVar17;
  undefined2 *puStack_88;
  int iStack_84;
  int iStack_80;
  int iStack_7c;
  int iStack_78;
  int iStack_74;
  int iStack_70;
  int iStack_68;
  code *pcStack_64;
  int *piStack_60;
  undefined4 *puStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  int *piStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  uint uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  code *pcStack_30;
  int iStack_2c;
  
  if (param_1 == 0) {
    return;
  }
  iStack_44 = GUI_ALLOC_LockH();
  iVar16 = *(int *)(iStack_44 + 0x14);
  GUI_ALLOC_UnlockH(&iStack_44);
  iVar5 = GUI_MEMDEV_GetBitsPerPixel(param_1);
  piVar11 = DAT_0801d720;
  if ((iVar5 < 9) || (iVar16 != 0)) {
    uStack_38 = *DAT_0801d724;
    uStack_34 = DAT_0801d724[1];
    iStack_54 = param_3;
    iStack_50 = param_2;
    piStack_4c = (int *)GUI_ALLOC_LockH(param_1);
    iVar5 = piStack_4c[5];
    piStack_60 = (int *)piStack_4c[3];
    iStack_58 = (int)(short)piStack_4c[2];
    uVar15 = piStack_4c[4];
    iStack_7c = (int)*(short *)((int)piStack_4c + 10);
    pcStack_64 = *(code **)(*(int *)(*piStack_4c + 0x10) + 4);
    uStack_3c = LCD_GetProp(*(undefined1 *)(*piVar11 + 0x11));
    pcVar6 = (code *)LCD_GetpPalConvTable(*(undefined1 *)(*piVar11 + 0x11));
    GUI_ALLOC_UnlockH(&piStack_4c);
    if (uVar15 < 9) {
      iStack_80 = 1;
    }
    else if (uVar15 < 0x11) {
      iStack_80 = 2;
    }
    else {
      iStack_80 = 4;
    }
    if (pcStack_64 == pcVar6) {
      GUI_MEMDEV_GetDataPtr(param_1);
      if (iVar5 != 0) {
        iStack_40 = GUI_ALLOC_LockH(iVar5);
        iVar5 = 0;
        if (0 < iStack_7c) {
          do {
            iStack_84 = 0;
            iVar16 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iVar5);
            if (iVar16 == iStack_58) {
              iVar10 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iVar5 + 1)
              ;
              iVar14 = iVar5;
              for (; iVar10 == iVar16;
                  iVar10 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))
                                     (iStack_40,&iStack_84,iVar10)) {
                iVar10 = iVar14 + 2;
                iVar14 = iVar14 + 1;
              }
              LCD_DrawBitmap(iStack_50,iStack_54 + iVar5,iStack_58,(iVar14 - iVar5) + 1);
              iVar5 = iVar14;
            }
            else if (uVar15 == 1) {
              if (iVar16 != 0) {
                iVar14 = iStack_54 + iVar5;
                do {
                  LCD_DrawBitmapLL(iStack_84 + iStack_50,iVar14,iVar16,1);
                  iStack_84 = iStack_84 + iVar16;
                  iVar16 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iVar5)
                  ;
                } while (iVar16 != 0);
              }
            }
            else if (iVar16 != 0) {
              iVar14 = iStack_54 + iVar5;
              do {
                LCD_DrawBitmap(iStack_84 + iStack_50,iVar14,iVar16,1);
                iStack_84 = iStack_84 + iVar16;
                iVar16 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iVar5);
              } while (iVar16 != 0);
            }
            iVar5 = iVar5 + 1;
          } while (iVar5 < iStack_7c);
        }
        GUI_ALLOC_UnlockH(&iStack_40);
        return;
      }
      iVar5 = iStack_50;
      param_3 = iStack_54;
      iVar16 = iStack_58;
      iVar14 = iStack_7c;
      goto LAB_0801d810;
    }
    pcStack_30 = (code *)LCD_GetpColorConv(*(undefined1 *)(*piVar11 + 0x11));
    iStack_48 = GUI_ALLOC_AllocNoInit(iStack_58 << 2);
    if (iStack_48 == 0) {
      return;
    }
    puStack_88 = (undefined2 *)GUI_MEMDEV_GetDataPtr(param_1);
    if (iVar5 == 0) {
      LCD_DrawBitmap(iStack_50,iStack_54,iStack_58,iStack_7c);
    }
    else {
      iStack_40 = GUI_ALLOC_LockH(iVar5);
      iStack_74 = 0;
      if (0 < iStack_7c) {
        do {
          iStack_84 = 0;
          iVar5 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iStack_74);
          if (iVar5 == iStack_58) {
            puVar7 = (undefined4 *)GUI_ALLOC_LockH(iStack_48);
            pcVar17 = pcStack_30;
            uVar2 = uStack_3c;
            pcVar6 = pcStack_64;
            puVar9 = puVar7;
            puVar13 = puStack_88;
            iVar16 = iVar5;
            puStack_5c = puVar7;
            if (uVar15 < 9) {
              do {
                (*pcVar6)(*(undefined1 *)puVar13);
                uVar8 = (*pcVar17)();
                *puVar9 = uVar8;
                iVar16 = iVar16 + -1;
                puVar9 = puVar9 + 1;
                puVar13 = (undefined2 *)((int)puVar13 + 1);
              } while (iVar16 != 0);
            }
            else {
              do {
                (*pcVar6)(*puVar13);
                uVar8 = (*pcVar17)();
                *puVar9 = uVar8;
                iVar16 = iVar16 + -1;
                puVar9 = puVar9 + 1;
                puVar13 = puVar13 + 1;
              } while (iVar16 != 0);
            }
            if (uVar2 < 0x20) {
              GUI__CompactPixelIndices(puVar7,iVar5,uVar2);
            }
            LCD_DrawBitmap(iStack_50,iStack_74 + iStack_54,iStack_58,1);
            GUI_ALLOC_UnlockH(&puStack_5c);
          }
          else if (uVar15 == 1) {
            if (iVar5 != 0) {
              iVar16 = iStack_54 + iStack_74;
              do {
                LCD_DrawBitmapLL(iStack_84 + iStack_50,iVar16,iVar5,1);
                iStack_84 = iStack_84 + iVar5;
                iVar5 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))
                                  (iStack_40,&iStack_84,iStack_74);
              } while (iVar5 != 0);
            }
          }
          else if (iVar5 != 0) {
            iStack_2c = iStack_74 + iStack_54;
            do {
              puVar9 = (undefined4 *)GUI_ALLOC_LockH(iStack_48);
              pcVar17 = pcStack_30;
              uVar2 = uStack_3c;
              pcVar6 = pcStack_64;
              puStack_5c = puVar9;
              if (uVar15 < 9) {
                puVar7 = puVar9;
                puVar13 = (undefined2 *)(iStack_84 * iStack_80 + (int)puStack_88);
                iVar16 = iVar5;
                do {
                  (*pcVar6)(*(undefined1 *)puVar13);
                  uVar8 = (*pcVar17)();
                  *puVar7 = uVar8;
                  iVar16 = iVar16 + -1;
                  puVar7 = puVar7 + 1;
                  puVar13 = (undefined2 *)((int)puVar13 + 1);
                } while (iVar16 != 0);
              }
              else {
                puVar7 = puVar9;
                iVar16 = iVar5;
                puVar13 = (undefined2 *)(iStack_84 * iStack_80 + (int)puStack_88);
                do {
                  (*pcVar6)(*puVar13);
                  uVar8 = (*pcVar17)();
                  *puVar7 = uVar8;
                  iVar16 = iVar16 + -1;
                  puVar7 = puVar7 + 1;
                  puVar13 = puVar13 + 1;
                } while (iVar16 != 0);
              }
              if (uVar2 < 0x20) {
                GUI__CompactPixelIndices(puVar9,iVar5,uVar2);
              }
              LCD_DrawBitmap(iStack_50 + iStack_84,iStack_2c,iVar5,1);
              GUI_ALLOC_UnlockH(&puStack_5c);
              iStack_84 = iStack_84 + iVar5;
              iVar5 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iStack_74);
            } while (iVar5 != 0);
          }
          puStack_88 = (undefined2 *)((int)piStack_60 + (int)puStack_88);
          iStack_74 = iStack_74 + 1;
        } while (iStack_74 < iStack_7c);
      }
      GUI_ALLOC_UnlockH(&iStack_40);
    }
    iVar5 = iStack_48;
  }
  else {
    iStack_78 = param_2;
    piStack_60 = (int *)GUI_ALLOC_LockH(param_1);
    iVar16 = (int)(short)piStack_60[2];
    iVar14 = (int)*(short *)((int)piStack_60 + 10);
    puVar7 = *(undefined4 **)(*piStack_60 + 0x10);
    GUI_ALLOC_UnlockH(&piStack_60);
    pcVar17 = (code *)puVar7[1];
    puVar9 = *(undefined4 **)(*(int *)(DAT_0801db2c + (uint)*(byte *)(*piVar11 + 0x11) * 4) + 0x10);
    pcVar6 = (code *)*puVar9;
    uVar15 = LCD_GetProp();
    if (uVar15 < 9) {
      iVar10 = 1;
    }
    else if (uVar15 < 0x11) {
      iVar10 = 2;
    }
    else {
      iVar10 = 4;
    }
    if (puVar7 == puVar9) {
      iVar5 = iStack_78;
LAB_0801d810:
      LCD_DrawBitmap(iVar5,param_3,iVar16,iVar14);
      return;
    }
    if (iVar5 == 0x20) {
      iStack_58 = GUI_ALLOC_AllocNoInit(iVar10 * iVar16);
      if (iStack_58 == 0) {
        return;
      }
      puStack_5c = (undefined4 *)GUI_ALLOC_LockH();
      piStack_60 = (int *)GUI_ALLOC_LockH(param_1);
      piVar11 = piStack_60 + 6;
      if (puVar9[4] == 0) {
        do {
          if (iVar10 == 1) {
            piVar12 = piVar11;
            iVar5 = iVar16;
            puVar9 = puStack_5c;
            do {
              piVar11 = piVar12 + 1;
              uVar3 = (*pcVar6)(*piVar12);
              *(undefined1 *)puVar9 = uVar3;
              iVar5 = iVar5 + -1;
              piVar12 = piVar11;
              puVar9 = (undefined4 *)((int)puVar9 + 1);
            } while (iVar5 != 0);
          }
          else if (iVar10 == 2) {
            piVar12 = piVar11;
            iVar5 = iVar16;
            puVar9 = puStack_5c;
            do {
              piVar11 = piVar12 + 1;
              uVar4 = (*pcVar6)(*piVar12);
              *(undefined2 *)puVar9 = uVar4;
              iVar5 = iVar5 + -1;
              piVar12 = piVar11;
              puVar9 = (undefined4 *)((int)puVar9 + 2);
            } while (iVar5 != 0);
          }
          else if (iVar10 == 4) {
            piVar12 = piVar11;
            iVar5 = iVar16;
            puVar9 = puStack_5c;
            do {
              piVar11 = piVar12 + 1;
              uVar8 = (*pcVar6)(*piVar12);
              *puVar9 = uVar8;
              iVar5 = iVar5 + -1;
              piVar12 = piVar11;
              puVar9 = puVar9 + 1;
            } while (iVar5 != 0);
          }
          LCD_DrawBitmap(iStack_78,param_3,iVar16,1);
          iVar14 = iVar14 + -1;
          param_3 = param_3 + 1;
        } while (iVar14 != 0);
      }
      else {
        do {
          if (iVar10 == 1) {
            (*(code *)puVar9[4])(piVar11,puStack_5c,iVar16,1);
            piVar11 = piVar11 + iVar16;
          }
          else if (iVar10 == 2) {
            (*(code *)puVar9[4])(piVar11,puStack_5c,iVar16,2);
            piVar11 = piVar11 + iVar16;
          }
          else if (iVar10 == 4) {
            (*(code *)puVar9[4])(piVar11,puStack_5c,iVar16,4);
            piVar11 = piVar11 + iVar16;
          }
          LCD_DrawBitmap(iStack_78,param_3,iVar16,1);
          iVar14 = iVar14 + -1;
          param_3 = param_3 + 1;
        } while (iVar14 != 0);
      }
      GUI_ALLOC_UnlockH(&piStack_60);
      GUI_ALLOC_UnlockH(&puStack_5c);
      GUI_ALLOC_Free(iStack_58);
      return;
    }
    if (iVar5 != 0x10) {
      return;
    }
    iStack_58 = GUI_ALLOC_AllocNoInit(iVar10 * iVar16);
    if (iStack_58 == 0) {
      return;
    }
    puStack_5c = (undefined4 *)GUI_ALLOC_LockH();
    piStack_60 = (int *)GUI_ALLOC_LockH(param_1);
    piVar11 = piStack_60 + 6;
    iVar5 = 0;
    if (puVar9[4] != 0) {
      iVar5 = puVar7[5];
    }
    if (puVar9[4] != 0 && iVar5 != 0) {
      iStack_70 = GUI_ALLOC_AllocNoInit((int)(short)piStack_60[2] << 2);
      if (iStack_70 == 0) {
        puStack_88 = (undefined2 *)0x0;
      }
      else {
        puStack_88 = (undefined2 *)GUI_ALLOC_LockH();
        if (puStack_88 != (undefined2 *)0x0) {
          do {
            puVar1 = puStack_5c;
            if (iVar10 == 1) {
              (*(code *)puVar7[5])(piVar11,puStack_88,iVar16,2);
              (*(code *)puVar9[4])(puStack_88,puVar1,iVar16,1);
              piVar11 = (int *)((int)piVar11 + iVar16 * 2);
            }
            else if (iVar10 == 2) {
              (*(code *)puVar7[5])(piVar11,puStack_88,iVar16,2);
              (*(code *)puVar9[4])(puStack_88,puVar1,iVar16,2);
              piVar11 = (int *)((int)piVar11 + iVar16 * 2);
            }
            else if (iVar10 == 4) {
              (*(code *)puVar7[5])(piVar11,puStack_88,iVar16,2);
              (*(code *)puVar9[4])(puStack_88,puVar1,iVar16,4);
              piVar11 = (int *)((int)piVar11 + iVar16 * 2);
            }
            LCD_DrawBitmap(iStack_78,param_3,iVar16,1);
            iVar14 = iVar14 + -1;
            param_3 = param_3 + 1;
          } while (iVar14 != 0);
          GUI_ALLOC_UnlockH(&puStack_88);
          GUI_ALLOC_Free(iStack_70);
        }
      }
    }
    else {
      iStack_68 = iVar10 << 3;
      do {
        if (iVar10 == 1) {
          piVar12 = piVar11;
          iVar5 = iVar16;
          puVar9 = puStack_5c;
          do {
            piVar11 = (int *)((int)piVar12 + 2);
            (*pcVar17)((short)*piVar12);
            uVar3 = (*pcVar6)();
            *(undefined1 *)puVar9 = uVar3;
            iVar5 = iVar5 + -1;
            piVar12 = piVar11;
            puVar9 = (undefined4 *)((int)puVar9 + 1);
          } while (iVar5 != 0);
        }
        else if (iVar10 == 2) {
          piVar12 = piVar11;
          iVar5 = iVar16;
          puVar9 = puStack_5c;
          do {
            piVar11 = (int *)((int)piVar12 + 2);
            (*pcVar17)((short)*piVar12);
            uVar4 = (*pcVar6)();
            *(undefined2 *)puVar9 = uVar4;
            iVar5 = iVar5 + -1;
            piVar12 = piVar11;
            puVar9 = (undefined4 *)((int)puVar9 + 2);
          } while (iVar5 != 0);
        }
        else if (iVar10 == 4) {
          piVar12 = piVar11;
          iVar5 = iVar16;
          puVar9 = puStack_5c;
          do {
            piVar11 = (int *)((int)piVar12 + 2);
            (*pcVar17)((short)*piVar12);
            uVar8 = (*pcVar6)();
            *puVar9 = uVar8;
            iVar5 = iVar5 + -1;
            piVar12 = piVar11;
            puVar9 = puVar9 + 1;
          } while (iVar5 != 0);
        }
        LCD_DrawBitmap(iStack_78,param_3,iVar16,1);
        iVar14 = iVar14 + -1;
        param_3 = param_3 + 1;
      } while (iVar14 != 0);
    }
    GUI_ALLOC_UnlockH(&piStack_60);
    GUI_ALLOC_UnlockH(&puStack_5c);
    iVar5 = iStack_58;
  }
  GUI_ALLOC_Free(iVar5);
  return;
}

// ===== 0801d31a GUI_MEMDEV_WriteAt_body

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GUI_MEMDEV_WriteAt_body(undefined4 param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  int iVar5;
  code *pcVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  undefined4 *puVar9;
  int iVar10;
  int *piVar11;
  int *piVar12;
  undefined2 *puVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  code *pcVar17;
  undefined2 *local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int iStack_74;
  int local_70;
  int local_68;
  code *local_64;
  int *local_60;
  undefined4 *local_5c;
  int local_58;
  int local_54;
  int local_50;
  int *local_4c;
  int local_48;
  int local_44;
  int local_40;
  uint local_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  code *local_30;
  int iStack_2c;
  
  local_44 = GUI_ALLOC_LockH();
  iVar16 = *(int *)(local_44 + 0x14);
  GUI_ALLOC_UnlockH(&local_44);
  iVar5 = GUI_MEMDEV_GetBitsPerPixel(param_1);
  piVar11 = DAT_0801d720;
  if ((iVar5 < 9) || (iVar16 != 0)) {
    local_38 = *DAT_0801d724;
    uStack_34 = DAT_0801d724[1];
    local_54 = param_3;
    local_50 = param_2;
    local_4c = (int *)GUI_ALLOC_LockH(param_1);
    iVar5 = local_4c[5];
    local_60 = (int *)local_4c[3];
    local_58 = (int)(short)local_4c[2];
    uVar15 = local_4c[4];
    local_7c = (int)*(short *)((int)local_4c + 10);
    local_64 = *(code **)(*(int *)(*local_4c + 0x10) + 4);
    local_3c = LCD_GetProp(*(undefined1 *)(*piVar11 + 0x11));
    pcVar6 = (code *)LCD_GetpPalConvTable(*(undefined1 *)(*piVar11 + 0x11));
    GUI_ALLOC_UnlockH(&local_4c);
    if (uVar15 < 9) {
      local_80 = 1;
    }
    else if (uVar15 < 0x11) {
      local_80 = 2;
    }
    else {
      local_80 = 4;
    }
    if (local_64 == pcVar6) {
      GUI_MEMDEV_GetDataPtr(param_1);
      if (iVar5 != 0) {
        local_40 = GUI_ALLOC_LockH(iVar5);
        iVar5 = 0;
        if (0 < local_7c) {
          do {
            local_84 = 0;
            iVar16 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar5);
            if (iVar16 == local_58) {
              iVar10 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar5 + 1);
              iVar14 = iVar5;
              for (; iVar10 == iVar16;
                  iVar10 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar10))
              {
                iVar10 = iVar14 + 2;
                iVar14 = iVar14 + 1;
              }
              LCD_DrawBitmap(local_50,local_54 + iVar5,local_58,(iVar14 - iVar5) + 1);
              iVar5 = iVar14;
            }
            else if (uVar15 == 1) {
              if (iVar16 != 0) {
                iVar14 = local_54 + iVar5;
                do {
                  LCD_DrawBitmapLL(local_84 + local_50,iVar14,iVar16,1);
                  local_84 = local_84 + iVar16;
                  iVar16 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar5);
                } while (iVar16 != 0);
              }
            }
            else if (iVar16 != 0) {
              iVar14 = local_54 + iVar5;
              do {
                LCD_DrawBitmap(local_84 + local_50,iVar14,iVar16,1);
                local_84 = local_84 + iVar16;
                iVar16 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar5);
              } while (iVar16 != 0);
            }
            iVar5 = iVar5 + 1;
          } while (iVar5 < local_7c);
        }
        GUI_ALLOC_UnlockH(&local_40);
        return;
      }
      iVar5 = local_50;
      param_3 = local_54;
      iVar16 = local_58;
      iVar14 = local_7c;
      goto LAB_0801d810;
    }
    local_30 = (code *)LCD_GetpColorConv(*(undefined1 *)(*piVar11 + 0x11));
    local_48 = GUI_ALLOC_AllocNoInit(local_58 << 2);
    if (local_48 == 0) {
      return;
    }
    local_88 = (undefined2 *)GUI_MEMDEV_GetDataPtr(param_1);
    if (iVar5 == 0) {
      LCD_DrawBitmap(local_50,local_54,local_58,local_7c);
    }
    else {
      local_40 = GUI_ALLOC_LockH(iVar5);
      iStack_74 = 0;
      if (0 < local_7c) {
        do {
          local_84 = 0;
          iVar5 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iStack_74);
          if (iVar5 == local_58) {
            puVar7 = (undefined4 *)GUI_ALLOC_LockH(local_48);
            pcVar17 = local_30;
            uVar2 = local_3c;
            pcVar6 = local_64;
            puVar9 = puVar7;
            puVar13 = local_88;
            iVar16 = iVar5;
            local_5c = puVar7;
            if (uVar15 < 9) {
              do {
                (*pcVar6)(*(undefined1 *)puVar13);
                uVar8 = (*pcVar17)();
                *puVar9 = uVar8;
                iVar16 = iVar16 + -1;
                puVar9 = puVar9 + 1;
                puVar13 = (undefined2 *)((int)puVar13 + 1);
              } while (iVar16 != 0);
            }
            else {
              do {
                (*pcVar6)(*puVar13);
                uVar8 = (*pcVar17)();
                *puVar9 = uVar8;
                iVar16 = iVar16 + -1;
                puVar9 = puVar9 + 1;
                puVar13 = puVar13 + 1;
              } while (iVar16 != 0);
            }
            if (uVar2 < 0x20) {
              GUI__CompactPixelIndices(puVar7,iVar5,uVar2);
            }
            LCD_DrawBitmap(local_50,iStack_74 + local_54,local_58,1);
            GUI_ALLOC_UnlockH(&local_5c);
          }
          else if (uVar15 == 1) {
            if (iVar5 != 0) {
              iVar16 = local_54 + iStack_74;
              do {
                LCD_DrawBitmapLL(local_84 + local_50,iVar16,iVar5,1);
                local_84 = local_84 + iVar5;
                iVar5 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iStack_74);
              } while (iVar5 != 0);
            }
          }
          else if (iVar5 != 0) {
            iStack_2c = iStack_74 + local_54;
            do {
              puVar9 = (undefined4 *)GUI_ALLOC_LockH(local_48);
              pcVar17 = local_30;
              uVar2 = local_3c;
              pcVar6 = local_64;
              local_5c = puVar9;
              if (uVar15 < 9) {
                puVar7 = puVar9;
                puVar13 = (undefined2 *)(local_84 * local_80 + (int)local_88);
                iVar16 = iVar5;
                do {
                  (*pcVar6)(*(undefined1 *)puVar13);
                  uVar8 = (*pcVar17)();
                  *puVar7 = uVar8;
                  iVar16 = iVar16 + -1;
                  puVar7 = puVar7 + 1;
                  puVar13 = (undefined2 *)((int)puVar13 + 1);
                } while (iVar16 != 0);
              }
              else {
                puVar7 = puVar9;
                iVar16 = iVar5;
                puVar13 = (undefined2 *)(local_84 * local_80 + (int)local_88);
                do {
                  (*pcVar6)(*puVar13);
                  uVar8 = (*pcVar17)();
                  *puVar7 = uVar8;
                  iVar16 = iVar16 + -1;
                  puVar7 = puVar7 + 1;
                  puVar13 = puVar13 + 1;
                } while (iVar16 != 0);
              }
              if (uVar2 < 0x20) {
                GUI__CompactPixelIndices(puVar9,iVar5,uVar2);
              }
              LCD_DrawBitmap(local_50 + local_84,iStack_2c,iVar5,1);
              GUI_ALLOC_UnlockH(&local_5c);
              local_84 = local_84 + iVar5;
              iVar5 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iStack_74);
            } while (iVar5 != 0);
          }
          local_88 = (undefined2 *)((int)local_60 + (int)local_88);
          iStack_74 = iStack_74 + 1;
        } while (iStack_74 < local_7c);
      }
      GUI_ALLOC_UnlockH(&local_40);
    }
    iVar5 = local_48;
  }
  else {
    local_78 = param_2;
    local_60 = (int *)GUI_ALLOC_LockH(param_1);
    iVar16 = (int)(short)local_60[2];
    iVar14 = (int)*(short *)((int)local_60 + 10);
    puVar7 = *(undefined4 **)(*local_60 + 0x10);
    GUI_ALLOC_UnlockH(&local_60);
    pcVar17 = (code *)puVar7[1];
    puVar9 = *(undefined4 **)(*(int *)(DAT_0801db2c + (uint)*(byte *)(*piVar11 + 0x11) * 4) + 0x10);
    pcVar6 = (code *)*puVar9;
    uVar15 = LCD_GetProp();
    if (uVar15 < 9) {
      iVar10 = 1;
    }
    else if (uVar15 < 0x11) {
      iVar10 = 2;
    }
    else {
      iVar10 = 4;
    }
    if (puVar7 == puVar9) {
      iVar5 = local_78;
LAB_0801d810:
      LCD_DrawBitmap(iVar5,param_3,iVar16,iVar14);
      return;
    }
    if (iVar5 == 0x20) {
      local_58 = GUI_ALLOC_AllocNoInit(iVar10 * iVar16);
      if (local_58 == 0) {
        return;
      }
      local_5c = (undefined4 *)GUI_ALLOC_LockH();
      local_60 = (int *)GUI_ALLOC_LockH(param_1);
      piVar11 = local_60 + 6;
      if (puVar9[4] == 0) {
        do {
          if (iVar10 == 1) {
            piVar12 = piVar11;
            iVar5 = iVar16;
            puVar9 = local_5c;
            do {
              piVar11 = piVar12 + 1;
              uVar3 = (*pcVar6)(*piVar12);
              *(undefined1 *)puVar9 = uVar3;
              iVar5 = iVar5 + -1;
              piVar12 = piVar11;
              puVar9 = (undefined4 *)((int)puVar9 + 1);
            } while (iVar5 != 0);
          }
          else if (iVar10 == 2) {
            piVar12 = piVar11;
            iVar5 = iVar16;
            puVar9 = local_5c;
            do {
              piVar11 = piVar12 + 1;
              uVar4 = (*pcVar6)(*piVar12);
              *(undefined2 *)puVar9 = uVar4;
              iVar5 = iVar5 + -1;
              piVar12 = piVar11;
              puVar9 = (undefined4 *)((int)puVar9 + 2);
            } while (iVar5 != 0);
          }
          else if (iVar10 == 4) {
            piVar12 = piVar11;
            iVar5 = iVar16;
            puVar9 = local_5c;
            do {
              piVar11 = piVar12 + 1;
              uVar8 = (*pcVar6)(*piVar12);
              *puVar9 = uVar8;
              iVar5 = iVar5 + -1;
              piVar12 = piVar11;
              puVar9 = puVar9 + 1;
            } while (iVar5 != 0);
          }
          LCD_DrawBitmap(local_78,param_3,iVar16,1);
          iVar14 = iVar14 + -1;
          param_3 = param_3 + 1;
        } while (iVar14 != 0);
      }
      else {
        do {
          if (iVar10 == 1) {
            (*(code *)puVar9[4])(piVar11,local_5c,iVar16,1);
            piVar11 = piVar11 + iVar16;
          }
          else if (iVar10 == 2) {
            (*(code *)puVar9[4])(piVar11,local_5c,iVar16,2);
            piVar11 = piVar11 + iVar16;
          }
          else if (iVar10 == 4) {
            (*(code *)puVar9[4])(piVar11,local_5c,iVar16,4);
            piVar11 = piVar11 + iVar16;
          }
          LCD_DrawBitmap(local_78,param_3,iVar16,1);
          iVar14 = iVar14 + -1;
          param_3 = param_3 + 1;
        } while (iVar14 != 0);
      }
      GUI_ALLOC_UnlockH(&local_60);
      GUI_ALLOC_UnlockH(&local_5c);
      GUI_ALLOC_Free(local_58);
      return;
    }
    if (iVar5 != 0x10) {
      return;
    }
    local_58 = GUI_ALLOC_AllocNoInit(iVar10 * iVar16);
    if (local_58 == 0) {
      return;
    }
    local_5c = (undefined4 *)GUI_ALLOC_LockH();
    local_60 = (int *)GUI_ALLOC_LockH(param_1);
    piVar11 = local_60 + 6;
    iVar5 = 0;
    if (puVar9[4] != 0) {
      iVar5 = puVar7[5];
    }
    if (puVar9[4] != 0 && iVar5 != 0) {
      local_70 = GUI_ALLOC_AllocNoInit((int)(short)local_60[2] << 2);
      if (local_70 == 0) {
        local_88 = (undefined2 *)0x0;
      }
      else {
        local_88 = (undefined2 *)GUI_ALLOC_LockH();
        if (local_88 != (undefined2 *)0x0) {
          do {
            puVar1 = local_5c;
            if (iVar10 == 1) {
              (*(code *)puVar7[5])(piVar11,local_88,iVar16,2);
              (*(code *)puVar9[4])(local_88,puVar1,iVar16,1);
              piVar11 = (int *)((int)piVar11 + iVar16 * 2);
            }
            else if (iVar10 == 2) {
              (*(code *)puVar7[5])(piVar11,local_88,iVar16,2);
              (*(code *)puVar9[4])(local_88,puVar1,iVar16,2);
              piVar11 = (int *)((int)piVar11 + iVar16 * 2);
            }
            else if (iVar10 == 4) {
              (*(code *)puVar7[5])(piVar11,local_88,iVar16,2);
              (*(code *)puVar9[4])(local_88,puVar1,iVar16,4);
              piVar11 = (int *)((int)piVar11 + iVar16 * 2);
            }
            LCD_DrawBitmap(local_78,param_3,iVar16,1);
            iVar14 = iVar14 + -1;
            param_3 = param_3 + 1;
          } while (iVar14 != 0);
          GUI_ALLOC_UnlockH(&local_88);
          GUI_ALLOC_Free(local_70);
        }
      }
    }
    else {
      local_68 = iVar10 << 3;
      do {
        if (iVar10 == 1) {
          piVar12 = piVar11;
          iVar5 = iVar16;
          puVar9 = local_5c;
          do {
            piVar11 = (int *)((int)piVar12 + 2);
            (*pcVar17)((short)*piVar12);
            uVar3 = (*pcVar6)();
            *(undefined1 *)puVar9 = uVar3;
            iVar5 = iVar5 + -1;
            piVar12 = piVar11;
            puVar9 = (undefined4 *)((int)puVar9 + 1);
          } while (iVar5 != 0);
        }
        else if (iVar10 == 2) {
          piVar12 = piVar11;
          iVar5 = iVar16;
          puVar9 = local_5c;
          do {
            piVar11 = (int *)((int)piVar12 + 2);
            (*pcVar17)((short)*piVar12);
            uVar4 = (*pcVar6)();
            *(undefined2 *)puVar9 = uVar4;
            iVar5 = iVar5 + -1;
            piVar12 = piVar11;
            puVar9 = (undefined4 *)((int)puVar9 + 2);
          } while (iVar5 != 0);
        }
        else if (iVar10 == 4) {
          piVar12 = piVar11;
          iVar5 = iVar16;
          puVar9 = local_5c;
          do {
            piVar11 = (int *)((int)piVar12 + 2);
            (*pcVar17)((short)*piVar12);
            uVar8 = (*pcVar6)();
            *puVar9 = uVar8;
            iVar5 = iVar5 + -1;
            piVar12 = piVar11;
            puVar9 = puVar9 + 1;
          } while (iVar5 != 0);
        }
        LCD_DrawBitmap(local_78,param_3,iVar16,1);
        iVar14 = iVar14 + -1;
        param_3 = param_3 + 1;
      } while (iVar14 != 0);
    }
    GUI_ALLOC_UnlockH(&local_60);
    GUI_ALLOC_UnlockH(&local_5c);
    iVar5 = local_58;
  }
  GUI_ALLOC_Free(iVar5);
  return;
}

// ===== 0801db30 GUI_MEMDEV_Release

/* reference count, frees at zero */

void GUI_MEMDEV_Release(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  short sVar1;
  int local_10;
  
  local_10 = param_4;
  GUI_Lock();
  local_10 = GUI_ALLOC_LockH(param_1);
  sVar1 = *(short *)(local_10 + 0xc) + -1;
  *(short *)(local_10 + 0xc) = sVar1;
  GUI_ALLOC_UnlockH(&local_10);
  if (sVar1 == 0) {
    GUI_ALLOC_Free(param_1);
  }
  GUI_Unlock();
  return;
}

// ===== 0801db5e GUI_DEVICE_LinkFree_thunk

void GUI_DEVICE_LinkFree_thunk(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_080215c4;
  if (param_1 == (int *)0x0) {
    return;
  }
  iVar2 = *(int *)(DAT_080215c4 + 0x3c);
  *param_1 = iVar2;
  if (iVar2 != 0) {
    *(int **)(iVar2 + 4) = param_1;
  }
  *(int **)(iVar1 + 0x3c) = param_1;
  return;
}

// ===== 0801db64 GUI__DispStringAlign

void GUI__DispStringAlign(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_20;
  int local_1c [2];
  
  local_20 = param_1;
  if (param_3 == 1) {
    iVar1 = (*(code *)*DAT_0801dbe4)(param_1,param_2,local_1c);
  }
  else if (param_3 == 2) {
    iVar1 = (*(code *)DAT_0801dbe4[1])();
  }
  else {
    iVar1 = GUI__GetLineNumChars(param_1,0x7fff);
  }
  iVar2 = GUI__AdvanceChars(local_20,iVar1);
  local_20 = iVar2 + local_20;
  iVar2 = GUI_UC__GetCharCodeInc(&local_20);
  if (iVar2 == 10) {
    iVar1 = iVar1 + 1;
  }
  else if (param_3 == 1 && iVar2 == 0x20) {
    iVar2 = GUI_UC_CalcSize();
    do {
      if (param_2 < local_1c[0]) break;
      local_1c[0] = local_1c[0] + iVar2;
      iVar1 = iVar1 + 1;
      iVar3 = GUI_UC__GetCharCodeInc(&local_20);
    } while (iVar3 == 0x20);
  }
  GUI__AdvanceChars(param_1,iVar1);
  return;
}

// ===== 0801dbe8 GUI__DispCharsAlign

void GUI__DispCharsAlign(undefined4 param_1,undefined4 param_2,int param_3)

{
  if (param_3 == 1) {
                    /* WARNING: Could not recover jumptable at 0x0801dc04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)*DAT_0801dc0c)(param_1,param_2,0);
    return;
  }
  if (param_3 == 2) {
                    /* WARNING: Could not recover jumptable at 0x0801dc0a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)DAT_0801dc0c[1])();
    return;
  }
  GUI__GetLineNumChars(param_1,0x7fff);
  return;
}

// ===== 0801dc10 LCD_GetColor

undefined4 LCD_GetColor(void)

{
  return **(undefined4 **)(*DAT_0801dc1c + 0x3c);
}

// ===== 0801dc20 LCD_DrawBitmap

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void LCD_DrawBitmap(int param_1,int param_2,int param_3,int param_4,uint param_5,uint param_6,
                   uint param_7,int param_8,byte *param_9,int param_10)

{
  byte bVar1;
  int *piVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  code *pcVar10;
  int local_50;
  byte *local_44;
  int local_40;
  int local_34;
  int local_2c;
  int local_28;
  
  piVar2 = DAT_0801de94;
  if ((undefined4 *)*DAT_0801de90 == (undefined4 *)0x0) {
    if ((param_5 | param_6) != 1) {
      local_40 = 0;
      local_50 = param_2;
      if (param_4 < 1) {
        return;
      }
      do {
        iVar5 = local_50 + param_6 + -1;
        if ((*(short *)(*piVar2 + 10) <= iVar5) && (local_50 <= *(short *)(*piVar2 + 0xe))) {
          local_44 = param_9;
          iVar7 = 0;
          iVar6 = param_1;
          if (0 < param_3) {
            do {
              iVar8 = 8;
              pbVar3 = local_44 + 1;
              bVar1 = *local_44;
              do {
                iVar8 = iVar8 - param_7;
                uVar4 = (uint)(bVar1 >> (8 - param_7 & 0xff));
                bVar1 = bVar1 << (param_7 & 0xff);
                if ((uVar4 != 0) || ((*(byte *)(*piVar2 + 0x10) & 2) == 0)) {
                  uVar9 = **(uint **)(*piVar2 + 0x3c);
                  if (param_10 != 0) {
                    uVar4 = *(uint *)(param_10 + uVar4 * 4);
                  }
                  **(uint **)(*piVar2 + 0x3c) = uVar4;
                  LCD_FillRect(iVar6,local_50,iVar6 + param_5 + -1,iVar5);
                  **(uint **)(*piVar2 + 0x3c) = uVar9;
                }
                iVar7 = iVar7 + 1;
                iVar6 = iVar6 + param_5;
                if (param_3 <= iVar7) goto LAB_0801de6e;
                local_44 = pbVar3;
              } while (iVar8 != 0);
            } while( true );
          }
        }
LAB_0801de6e:
        local_40 = local_40 + 1;
        param_9 = param_9 + param_8;
        local_50 = local_50 + param_6;
        if (param_4 <= local_40) {
          return;
        }
      } while( true );
    }
    iVar7 = *DAT_0801de94;
    iVar6 = *(short *)(iVar7 + 10) - param_2;
    iVar5 = param_2;
    local_28 = param_4;
    if (0 < iVar6) {
      local_28 = param_4 - iVar6;
      if (local_28 < 1) {
        return;
      }
      iVar5 = (int)*(short *)(iVar7 + 10);
    }
    iVar6 = (param_4 + param_2 + -1) - (int)*(short *)(iVar7 + 0xe);
    if ((0 < iVar6) && (local_28 - iVar6 < 1)) {
      return;
    }
    iVar6 = (param_1 + param_3 + -1) - (int)*(short *)(iVar7 + 0xc);
    local_2c = param_3;
    if (0 < iVar6) {
      local_2c = param_3 - iVar6;
    }
    local_34 = param_1;
    if (param_1 < *(short *)(iVar7 + 8)) {
      uVar4 = *(short *)(iVar7 + 8) - param_1;
      local_2c = local_2c - uVar4;
      if (param_7 == 8) {
        local_34 = uVar4 + param_1;
      }
      else if ((int)param_7 < 9) {
        if (param_7 == 1) {
          local_34 = param_1 + (uVar4 & 0xfffffff8);
        }
        else if (param_7 == 2) {
          local_34 = param_1 + (uVar4 & 0xfffffffc);
        }
        else if (param_7 == 4) {
          local_34 = param_1 + (uVar4 & 0xfffffffe);
        }
      }
      else if (param_7 == 0x10) {
        local_34 = uVar4 + param_1;
      }
      else if (param_7 == 0x18 || param_7 == 0x20) {
        local_34 = uVar4 + param_1;
      }
    }
    if (local_2c < 1) {
      return;
    }
    param_1 = *(int *)(DAT_0801de98 + (uint)*(byte *)(iVar7 + 0x11) * 4);
    pcVar10 = *(code **)(*(int *)(param_1 + 0xc) + 4);
    param_2 = local_34;
    param_4 = local_2c;
  }
  else {
    pcVar10 = *(code **)*DAT_0801de90;
    iVar5 = param_3;
  }
  (*pcVar10)(param_1,param_2,iVar5,param_4);
  return;
}

// ===== 0801de9c xTaskGetTickCount

undefined4 xTaskGetTickCount(void)

{
  return *(undefined4 *)(DAT_08019504 + 0x50);
}

// ===== 0801deb8 GUI_X_Unlock

/* emWin OS hook (empty) */

void GUI_X_Unlock(void)

{
  return;
}

// ===== 0801deba GUI_X_Lock

/* emWin OS hook (empty) */

void GUI_X_Lock(void)

{
  return;
}

// ===== 0801debe GUI_X_GetTaskId

/* emWin OS hook (returns 0) */

undefined4 GUI_X_GetTaskId(void)

{
  return 0;
}

// ===== 0801dec2 GUI_X_InitOS

/* emWin OS hook (empty) */

void GUI_X_InitOS(void)

{
  return;
}

// ===== 0801dec4 GUI_DEVICE__ExecAll

void GUI_DEVICE__ExecAll(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  
  iVar2 = DAT_0801df20;
  iVar1 = DAT_0801df1c;
  piVar3 = (int *)0x0;
  iVar5 = 0;
  do {
    for (piVar4 = *(int **)(iVar2 + iVar5 * 4); piVar4 != (int *)0x0; piVar4 = (int *)*piVar4) {
      if (*(char *)(iVar1 + *(int *)piVar4[3]) != '\0') {
        if ((int *)*(int *)(iVar2 + piVar4[6] * 4) == piVar4) {
          *(int *)(iVar2 + piVar4[6] * 4) = *piVar4;
        }
        if ((undefined4 *)piVar4[1] != (undefined4 *)0x0) {
          *(undefined4 *)piVar4[1] = *piVar4;
        }
        if (*piVar4 != 0) {
          *(int *)(*piVar4 + 4) = piVar4[1];
        }
        *piVar4 = (int)piVar3;
        piVar4[1] = 0;
        piVar3 = piVar4;
      }
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x10);
  return;
}

// ===== 0801df24 GUI_DEVICE_Delete

/* emWin */

void GUI_DEVICE_Delete(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  uint uVar4;
  int *piVar5;
  uint uVar6;
  int unaff_r5;
  int *piVar7;
  bool bVar8;
  
  iVar2 = DAT_0801dfb4;
  if (param_1 == (int *)0x0) {
    return;
  }
LAB_0801df30:
  piVar7 = (int *)*param_1;
  iVar1 = 0;
  if (param_1 != (int *)0x0) {
    unaff_r5 = param_1[6];
    iVar1 = unaff_r5 + -0x10;
  }
  if (iVar1 < 0 != (param_1 != (int *)0x0 && SBORROW4(unaff_r5,0x10))) {
    piVar3 = *(int **)(iVar2 + unaff_r5 * 4);
    if (piVar3 == (int *)0x0) {
      *(int **)(iVar2 + unaff_r5 * 4) = param_1;
    }
    else {
      piVar5 = (int *)piVar3[1];
      if ((int *)piVar3[1] != (int *)0x0) {
        do {
          piVar3 = piVar5;
          piVar5 = (int *)piVar3[1];
        } while ((int *)piVar3[1] != (int *)0x0);
        if (piVar3 == (int *)0x0) goto LAB_0801dfaa;
      }
      uVar6 = *(uint *)param_1[3];
      do {
        if (*(int *)piVar3[3] <= (int)uVar6) {
          if (piVar3 != (int *)0x0) {
            uVar4 = *(uint *)piVar3[3];
            bVar8 = uVar4 == uVar6;
            if (bVar8) {
              uVar4 = (uint)*(ushort *)(param_1 + 5);
            }
            piVar5 = piVar3;
            if (bVar8 && uVar4 == 1) goto LAB_0801df7e;
            goto LAB_0801df90;
          }
          break;
        }
        piVar3 = (int *)*piVar3;
      } while (piVar3 != (int *)0x0);
    }
  }
  goto LAB_0801dfaa;
  while (piVar3 = piVar5, (int)uVar6 <= *(int *)piVar5[3]) {
LAB_0801df7e:
    piVar5 = (int *)*piVar3;
    if (piVar5 == (int *)0x0) {
      piVar5 = piVar3;
      if (piVar3 == (int *)0x0) goto LAB_0801dfaa;
      break;
    }
  }
LAB_0801df90:
  if ((int *)piVar5[1] == (int *)0x0) {
    *(int **)(iVar2 + unaff_r5 * 4) = param_1;
  }
  else {
    *(int *)piVar5[1] = (int)param_1;
    param_1[1] = piVar5[1];
  }
  piVar5[1] = (int)param_1;
  if (param_1 == piVar5) {
    piVar5 = (int *)0x0;
  }
  *param_1 = (int)piVar5;
LAB_0801dfaa:
  param_1 = piVar7;
  if (piVar7 == (int *)0x0) {
    return;
  }
  goto LAB_0801df30;
}

// ===== 0801dfb8 GUI_TIMER__Insert

/* sorted timer list */

void GUI_TIMER__Insert(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  
  local_20 = GUI_ALLOC_LockH();
  iVar2 = DAT_0801e05c;
  if (*(int *)(DAT_0801e05c + 4) == 0) {
    *(undefined4 *)(DAT_0801e05c + 4) = param_1;
    *(undefined4 *)(local_20 + 4) = 0;
  }
  else {
    local_18 = GUI_ALLOC_LockH(*(int *)(DAT_0801e05c + 4));
    iVar3 = *(int *)(local_18 + 0x14);
    GUI_ALLOC_UnlockH(&local_18);
    if (*(int *)(local_20 + 0x14) - iVar3 < 1) {
      *(undefined4 *)(local_20 + 4) = *(undefined4 *)(iVar2 + 4);
      *(undefined4 *)(iVar2 + 4) = param_1;
    }
    else {
      uVar1 = *(undefined4 *)(iVar2 + 4);
      while( true ) {
        local_1c = GUI_ALLOC_LockH(uVar1);
        iVar2 = *(int *)(local_1c + 4);
        if (iVar2 == 0) break;
        local_14 = GUI_ALLOC_LockH(iVar2);
        iVar3 = *(int *)(local_14 + 0x14);
        GUI_ALLOC_UnlockH(&local_14);
        if (*(int *)(local_20 + 0x14) - iVar3 < 1) {
          *(int *)(local_20 + 4) = iVar2;
          *(undefined4 *)(local_1c + 4) = param_1;
          GUI_ALLOC_UnlockH(&local_1c);
          GUI_ALLOC_UnlockH(&local_20);
          return;
        }
        uVar1 = *(undefined4 *)(local_1c + 4);
        GUI_ALLOC_UnlockH(&local_1c);
      }
      *(undefined4 *)(local_20 + 4) = 0;
      *(undefined4 *)(local_1c + 4) = param_1;
      GUI_ALLOC_UnlockH(&local_1c);
    }
  }
  GUI_ALLOC_UnlockH(&local_20);
  return;
}

// ===== 0801e060 GUI_DrawHLine

/* emWin */

void GUI_DrawHLine(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  GUI_Lock();
  iVar1 = *(int *)(*DAT_0801e0b0 + 0x50);
  param_1 = param_1 + *(int *)(*DAT_0801e0b0 + 0x4c);
  param_2 = param_2 + iVar1;
  param_3 = param_3 + iVar1;
  local_18 = (undefined2)param_1;
  local_16 = (undefined2)param_2;
  local_12 = (undefined2)param_3;
  local_14 = local_18;
  iVar1 = WM__InitIVRSearch(&local_18);
  while (iVar1 != 0) {
    LCD_DrawHLine(param_1,param_2,param_3);
    iVar1 = WM__GetNextIVR();
  }
  GUI_Unlock();
  return;
}

// ===== 0801e0b4 GUI_DrawVLine

/* emWin */

void GUI_DrawVLine(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  GUI_Lock();
  piVar1 = DAT_0801e108;
  iVar2 = *(int *)(*DAT_0801e108 + 0x4c);
  param_2 = param_2 + iVar2;
  param_3 = param_3 + iVar2;
  param_1 = param_1 + *(int *)(*DAT_0801e108 + 0x50);
  local_20 = (undefined2)param_2;
  local_1c = (undefined2)param_3;
  local_1e = (undefined2)param_1;
  local_1a = local_1e;
  iVar2 = WM__InitIVRSearch(&local_20);
  while (iVar2 != 0) {
    (*(code *)**(undefined4 **)(*piVar1 + 0x9c))(param_2,param_1,param_3);
    iVar2 = WM__GetNextIVR();
  }
  GUI_Unlock();
  return;
}

// ===== 0801e10c GUI_DrawRect

/* emWin */

void GUI_DrawRect(short *param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  sVar1 = param_1[3];
  sVar2 = param_1[2];
  sVar3 = param_1[1];
  sVar4 = *param_1;
  GUI_Lock();
  iVar5 = *DAT_080216b8;
  local_1a = *(byte *)(iVar5 + 0x18) - 1;
  iVar7 = (int)sVar3 + *(int *)(iVar5 + 0x50);
  iVar8 = (int)sVar4 + *(int *)(iVar5 + 0x4c);
  iVar9 = (int)sVar2 + *(int *)(iVar5 + 0x4c);
  local_20 = (short)iVar8 - local_1a;
  local_1c = (short)iVar9 + local_1a;
  local_1e = (short)iVar7 - local_1a;
  iVar6 = *(int *)(iVar5 + 0x50) + (int)sVar1;
  local_1a = (short)iVar6 + local_1a;
  iVar5 = WM__InitIVRSearch(&local_20);
  while (iVar5 != 0) {
    LCD_DrawVLine(iVar8,iVar7,iVar9);
    LCD_DrawVLine(iVar8,iVar6,iVar9);
    LCD_DrawHLine(iVar8,iVar7 + 1,iVar6 + -1);
    LCD_DrawHLine(iVar9,iVar7 + 1,iVar6 + -1);
    iVar5 = WM__GetNextIVR();
  }
  GUI_Unlock();
  return;
}

// ===== 0801e120 GUI_DispStringAtTrans

/* text mode transparent, display, restore */

void GUI_DispStringAtTrans(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = GUI_SetTextMode((int)*(short *)(*DAT_0801e150 + 0x2c) | 2);
  GUI_DispStringAt(param_1,param_2,param_3);
  GUI_SetTextMode(uVar1);
  return;
}

// ===== 0801e154 GUI_DispStringAt

/* emWin */

void GUI_DispStringAt(undefined4 param_1,undefined2 param_2,undefined2 param_3)

{
  int iVar1;
  
  GUI_Lock();
  iVar1 = *DAT_0801e178;
  *(undefined2 *)(iVar1 + 0x22) = param_2;
  *(undefined2 *)(iVar1 + 0x24) = param_3;
  GUI_DispString(param_1);
  GUI_Unlock();
  return;
}

