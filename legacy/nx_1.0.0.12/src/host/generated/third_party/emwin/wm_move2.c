/*
 * generated/third_party/emwin/wm_move2.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802ce9c .. 0x0802d694
 */
#include "ghidra_types.h"

// ===== 0802ce9c WM__UpdateChildPositions

void WM__UpdateChildPositions(int param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  bool bVar17;
  bool bVar18;
  int *local_2c;
  undefined4 local_28;
  
  iVar15 = 0;
  do {
    local_2c = (int *)GUI_ALLOC_LockH(param_1);
    iVar14 = *local_2c;
    iVar10 = local_2c[1];
    iVar16 = local_2c[9];
    GUI_ALLOC_UnlockH(&local_2c);
    sVar3 = (short)iVar14;
    iVar13 = (int)sVar3;
    iVar9 = ((short)iVar10 - iVar13) + 1;
    iVar14 = iVar14 >> 0x10;
    iVar11 = ((iVar10 >> 0x10) - iVar14) + 1;
    iVar10 = iVar9;
    if (0 < iVar9) {
      iVar10 = iVar11;
    }
    if (0 < iVar10) {
      if (iVar16 == 0) {
        iVar10 = WM_GetDesktopWindow();
        if (param_1 == iVar10) {
          iVar16 = LCD_GetXSize();
          iVar6 = LCD_GetYSize();
          bVar18 = SBORROW4(iVar9,iVar16);
          iVar10 = iVar9 - iVar16;
          bVar17 = iVar9 == iVar16;
          if (iVar9 <= iVar16) {
            bVar18 = SBORROW4(iVar11,iVar6);
            iVar10 = iVar11 - iVar6;
            bVar17 = iVar11 == iVar6;
          }
          if (!bVar17 && iVar10 < 0 == bVar18) {
            if (iVar16 < iVar9) {
              iVar9 = iVar16;
            }
            if (iVar6 < iVar11) {
              iVar11 = iVar6;
            }
            WM_MoveTo(param_1,iVar9,iVar11);
          }
        }
        iVar14 = GUI_MEMDEV_CreateEx(iVar13,iVar14,iVar9,iVar11,1,DAT_0802d004,DAT_0802d000);
        local_2c = (int *)GUI_ALLOC_LockH(param_1);
        local_2c[9] = iVar14;
        if (iVar14 == 0) {
          GUI_ALLOC_UnlockH(&local_2c);
          WM__DetachWindow(param_1);
          goto LAB_0802cfe8;
        }
        local_2c[10] = local_2c[10] | 0x10000;
        GUI_ALLOC_UnlockH(&local_2c);
        uVar7 = GUI_MEMDEV_Select(iVar14);
        WM__SetDesktopOpaque(1);
        uVar8 = GUI_MEMDEV_GetDataPtr(iVar14);
        GUI__memset(uVar8,*DAT_0802d008,iVar9 * iVar11 * 4);
        puVar5 = DAT_0802d010;
        piVar4 = DAT_0802d00c;
        *DAT_0802d00c = param_1;
        uVar12 = *puVar5;
        uVar8 = WM_GetWindowOrgX(param_1);
        *puVar5 = uVar8;
        WM__DetachWindow(param_1);
        *puVar5 = uVar12;
        *piVar4 = 0;
        WM__SetDesktopOpaque();
        GUI_MEMDEV_Select(uVar7);
      }
      else {
        local_28 = GUI_ALLOC_LockH(iVar16);
        sVar1 = *(short *)(local_28 + 4);
        sVar2 = *(short *)(local_28 + 6);
        GUI_ALLOC_UnlockH(&local_28);
        if (sVar3 != sVar1 || iVar14 != sVar2) {
          GUI_MEMDEV_SetOrg(iVar16,iVar13,iVar14);
        }
      }
      iVar14 = WM_H2P(param_1);
      iVar14 = *(int *)(iVar14 + 0x24);
      if (iVar14 != 0) {
        if (iVar14 == 0) {
          return;
        }
        GUI_Lock();
        iVar15 = GUI_ALLOC_LockH(iVar14);
        sVar3 = *(short *)(iVar15 + 4);
        sVar1 = *(short *)(iVar15 + 6);
        GUI_ALLOC_UnlockH((int)register0x00000054 + -0x18);
        iVar15 = WM__InitIVRSearch((int)register0x00000054 + -0x20);
        while (iVar15 != 0) {
          LCD_SetLUTEntryEx(iVar14,(int)sVar3,(int)sVar1);
          iVar15 = WM__GetNextIVR();
        }
        GUI_Unlock();
        return;
      }
    }
LAB_0802cfe8:
    iVar15 = iVar15 + 1;
    if (4 < iVar15) {
      return;
    }
  } while( true );
}

// ===== 0802d014 LCD_GetXSize

/* emWin */

undefined4 LCD_GetXSize(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((*(byte *)(*DAT_0802d038 + 0x11) < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,1);
  }
  return uVar2;
}

// ===== 0802d03c LCD_GetYSize

/* emWin */

undefined4 LCD_GetYSize(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((*(byte *)(*DAT_0802d060 + 0x11) < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,2);
  }
  return uVar2;
}

// ===== 0802d064 WM_MoveTo

/* emWin */

void WM_MoveTo(int param_1,int param_2,int param_3,short *param_4)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short *psStack_18;
  
  if (param_1 == 0) {
    return;
  }
  psStack_18 = param_4;
  GUI_Lock();
  psStack_18 = (short *)GUI_ALLOC_LockH(param_1);
  sVar1 = psStack_18[2];
  sVar2 = *psStack_18;
  sVar3 = psStack_18[3];
  sVar4 = psStack_18[1];
  GUI_ALLOC_UnlockH(&psStack_18);
  WM_MoveWindow(param_1,(param_2 - ((int)sVar1 - (int)sVar2)) + -1,
                (param_3 - ((int)sVar3 - (int)sVar4)) + -1);
  GUI_Unlock();
  return;
}

// ===== 0802d06a WM_MoveTo_body

void WM_MoveTo_body(undefined4 param_1,int param_2,int param_3,short *param_4)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short *local_18;
  
  local_18 = param_4;
  GUI_Lock();
  local_18 = (short *)GUI_ALLOC_LockH(param_1);
  sVar1 = local_18[2];
  sVar2 = *local_18;
  sVar3 = local_18[3];
  sVar4 = local_18[1];
  GUI_ALLOC_UnlockH(&local_18);
  WM_MoveWindow(param_1,(param_2 - ((int)sVar1 - (int)sVar2)) + -1,
                (param_3 - ((int)sVar3 - (int)sVar4)) + -1);
  GUI_Unlock();
  return;
}

// ===== 0802d0b0 WM__SetDesktopOpaque

undefined1 WM__SetDesktopOpaque(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  
  uVar1 = *DAT_0802d0d4;
  *DAT_0802d0d4 = param_1 != 0;
  if (param_1 != 0) {
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = 0xffffff;
  }
  WM_SetDesktopColor(uVar2);
  return uVar1;
}

// ===== 0802d0d8 WM__DetachWindow

void WM__DetachWindow(undefined4 param_1)

{
  char *pcVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  int local_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 *puStack_24;
  
  local_3c = GUI_ALLOC_LockH();
  iVar4 = *(int *)(local_3c + 0x10);
  uVar3 = *(uint *)(local_3c + 0x28);
  local_38 = *(undefined4 *)(local_3c + 8);
  uStack_34 = *(undefined4 *)(local_3c + 0xc);
  GUI_ALLOC_UnlockH(&local_3c);
  if (iVar4 == 0 || (uVar3 & 2) == 0) {
    return;
  }
  WM_TimerRestartLocked(param_1,0x2e);
  piVar2 = DAT_0802d184;
  pcVar1 = DAT_0802d180;
  *DAT_0802d180 = *DAT_0802d180 + '\x01';
  if ((uVar3 & 0x1000) == 0) {
    iVar4 = WM__InitIVRSearch(&local_38);
    while (iVar4 != 0) {
      uStack_30 = 0xf;
      uStack_2c = param_1;
      puStack_24 = &local_38;
      GUI_SetDefault();
      *(undefined4 *)(*piVar2 + 0x44) = 0;
      WM__SendMessage(param_1,&uStack_30);
      iVar4 = WM__GetNextIVR();
    }
  }
  else {
    uStack_30 = 0xf;
    uStack_2c = param_1;
    puStack_24 = &local_38;
    GUI_SetDefault();
    *(undefined4 *)(*piVar2 + 0x44) = 0;
    WM__SendMessage(param_1,&uStack_30);
  }
  *pcVar1 = *pcVar1 + -1;
  WM_TimerRestartLocked(param_1,0x2f);
  return;
}

// ===== 0802d1ec WM_MoveWindow

/* emWin */

void WM_MoveWindow(int param_1,int param_2,int param_3)

{
  undefined4 *puStack_2c;
  undefined1 auStack_28 [8];
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  if (param_2 == 0 && param_3 == 0 || param_1 == 0) {
    return;
  }
  GUI_Lock();
  puStack_2c = (undefined4 *)GUI_ALLOC_LockH(param_1);
  uStack_20 = *puStack_2c;
  uStack_1c = puStack_2c[1];
  uStack_18 = uStack_20;
  uStack_14 = uStack_1c;
  if (param_2 != 0) {
    if (((puStack_2c[10] & 0x80) == 0) || ((puStack_2c[10] & 0x200) != 0)) {
      uStack_14._0_2_ = (short)uStack_1c;
      uStack_14._2_2_ = (short)((uint)uStack_1c >> 0x10);
      uStack_14 = CONCAT22(uStack_14._2_2_,(short)uStack_14 + (short)param_2);
    }
    else {
      uStack_18._0_2_ = (short)uStack_20;
      uStack_18._2_2_ = (short)((uint)uStack_20 >> 0x10);
      uStack_18 = CONCAT22(uStack_18._2_2_,(short)uStack_18 - (short)param_2);
    }
  }
  if (param_3 != 0) {
    if (((puStack_2c[10] & 0x100) == 0) || ((puStack_2c[10] & 0x400) != 0)) {
      uStack_14 = CONCAT22(uStack_14._2_2_ + (short)param_3,(short)uStack_14);
    }
    else {
      uStack_18 = CONCAT22(uStack_18._2_2_ - (short)param_3,(short)uStack_18);
    }
  }
  if ((puStack_2c[10] & 0x10000) != 0) {
    WM_HideWindow(param_1);
  }
  *puStack_2c = uStack_18;
  puStack_2c[1] = uStack_14;
  if ((*(byte *)(puStack_2c + 10) & 2) != 0) {
    GUI__MergeRect(auStack_28,&uStack_20,&uStack_18);
    WM__InvalidateRectEx_thunk(auStack_28,puStack_2c[6],puStack_2c[8]);
  }
  WM__ForEachChild(puStack_2c,(int)(short)uStack_18 - (int)(short)uStack_20,
                   (int)uStack_18._2_2_ - (int)uStack_20._2_2_,
                   (int)(short)uStack_14 - (int)(short)uStack_1c);
  GUI__IntersectRect(puStack_2c + 2);
  WM__SendMsgNoData(param_1,5);
  GUI_ALLOC_UnlockH(&puStack_2c);
  GUI_Unlock();
  return;
}

// ===== 0802d2f0 WM_SetDesktopColor

/* emWin */

undefined4 WM_SetDesktopColor(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = *DAT_0802d2fc;
  *DAT_0802d2fc = param_1;
  return uVar1;
}

// ===== 0802d300 GUI_SetDefault

/* emWin */

undefined1 GUI_SetDefault(void)

{
  undefined1 uVar1;
  
  GUI_SetBkColor(0);
  GUI_SetColor(0xffffff);
  GUI_SetPenSize(1);
  GUI_SetTextMode(0);
  GUI_SetTextAlign(0);
  GUI_GetLayerDevice(0);
  GUI_SetFont(*DAT_0802d33c);
  GUI_Lock();
  uVar1 = *(undefined1 *)(*DAT_0802d4cc + 0x1a);
  *(undefined1 *)(*DAT_0802d4cc + 0x1a) = 0;
  GUI_Unlock();
  return uVar1;
}

// ===== 0802d340 LCD_SetLUTEntryEx

void LCD_SetLUTEntryEx(undefined4 param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  code *pcVar1;
  int *local_18;
  
  local_18 = param_4;
  local_18 = (int *)GUI_ALLOC_LockH();
  pcVar1 = (code *)(**(code **)(*(int *)(*local_18 + 0xc) + 0x24))(0,0x16);
  GUI_ALLOC_UnlockH(&local_18);
  if (pcVar1 == (code *)0x0) {
    return;
  }
  (*pcVar1)(param_1,param_2,param_3);
  return;
}

// ===== 0802d372 WM__ForEachChild

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void WM__ForEachChild(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint *puStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  
  uVar7 = *(uint *)(param_1 + 0x1c);
  iStack_34 = param_1;
  iStack_30 = param_2;
  iStack_2c = param_3;
  iStack_28 = param_4;
  if (uVar7 == 0) {
    return;
  }
  do {
    puStack_38 = (uint *)GUI_ALLOC_LockH(uVar7);
    uVar1 = *puStack_38;
    uVar6 = puStack_38[1];
    uVar2 = puStack_38[10] & 0x280;
    if (uVar2 == 0x80) {
      uVar5 = uVar1 & 0xffff0000 | iStack_28 + uVar1 & 0xffff;
      uVar2 = uVar6 & 0xffff0000 | iStack_28 + uVar6 & 0xffff;
    }
    else {
      uVar5 = uVar1 & 0xffff0000 | iStack_30 + uVar1 & 0xffff;
      if (uVar2 == 0x280) {
        iVar3 = iStack_28;
      }
      else {
        iVar3 = iStack_30;
      }
      uVar2 = uVar6 & 0xffff0000 | iVar3 + uVar6 & 0xffff;
    }
    uVar4 = puStack_38[10] & 0x500;
    if (uVar4 == 0x100) {
      uVar5 = uVar5 & 0xffff | (param_5 + ((int)uVar5 >> 0x10)) * 0x10000;
      iVar3 = param_5;
LAB_0802d404:
      uVar2 = uVar2 & 0xffff | (iVar3 + ((int)uVar2 >> 0x10)) * 0x10000;
    }
    else {
      uVar5 = uVar5 & 0xffff | (iStack_2c + ((int)uVar5 >> 0x10)) * 0x10000;
      if (uVar4 != 0x500) {
        iVar3 = iStack_2c;
        goto LAB_0802d404;
      }
      uVar2 = uVar2 & 0xffff | (param_5 + ((int)uVar2 >> 0x10)) * 0x10000;
    }
    if ((int)(short)uVar5 != (int)(short)uVar1 || (int)uVar5 >> 0x10 != (int)uVar1 >> 0x10) {
      WM__MoveWindowLocked(uVar7);
    }
    if ((int)(short)uVar2 - (int)(short)uVar5 != (int)(short)uVar6 - (int)(short)uVar1 ||
        ((int)uVar2 >> 0x10) - ((int)uVar5 >> 0x10) != ((int)uVar6 >> 0x10) - ((int)uVar1 >> 0x10))
    {
      WM_MoveWindow(uVar7);
    }
    uVar7 = puStack_38[8];
    GUI_ALLOC_UnlockH(&puStack_38);
    if (uVar7 == 0) {
      return;
    }
  } while( true );
}

// ===== 0802d464 WM__SendMsgNoData

void WM__SendMsgNoData(undefined4 param_1,undefined4 param_2)

{
  undefined4 local_18;
  undefined4 uStack_14;
  
  local_18 = param_2;
  uStack_14 = param_1;
  WM__SendMessage(param_1,&local_18);
  return;
}

// ===== 0802d478 GUI_SetPenSize

/* emWin */

undefined1 GUI_SetPenSize(undefined1 param_1)

{
  undefined1 uVar1;
  
  GUI_Lock();
  uVar1 = *(undefined1 *)(*DAT_0802d490 + 0x18);
  *(undefined1 *)(*DAT_0802d490 + 0x18) = param_1;
  GUI_Unlock();
  return uVar1;
}

// ===== 0802d494 GUI_SetTextAlign

/* emWin */

int GUI_SetTextAlign(undefined2 param_1)

{
  short sVar1;
  
  GUI_Lock();
  sVar1 = *(short *)(*DAT_0802d4b0 + 0x2a);
  *(undefined2 *)(*DAT_0802d4b0 + 0x2a) = param_1;
  GUI_Unlock();
  return (int)sVar1;
}

// ===== 0802d4d0 WM__MoveWindowLocked

void WM__MoveWindowLocked(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  GUI_Lock();
  WM__MoveWindow(param_1,param_2,param_3);
  GUI_Unlock();
  return;
}

// ===== 0802d4ee WM__MoveWindow

void WM__MoveWindow(int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  bool bVar5;
  undefined4 *puStack_78;
  int aiStack_74 [4];
  int *local_64;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  int *piStack_4c;
  int iStack_48;
  int iStack_44;
  undefined4 uStack_38;
  undefined4 uStack_34;
  int iStack_30;
  int iStack_2c;
  
  aiStack_74[1] = 0;
  aiStack_74[2] = 0;
  aiStack_74[3] = 0;
  local_64 = (int *)0x0;
  if (param_1 == 0 || param_2 == 0 && param_3 == 0) {
    return;
  }
  puStack_78 = (undefined4 *)GUI_ALLOC_LockH(param_1);
  uStack_38 = *puStack_78;
  uStack_34 = puStack_78[1];
  GUI_MoveRect(puStack_78,param_2,param_3);
  GUI_MoveRect(puStack_78 + 2,param_2,param_3);
  iVar2 = puStack_78[7];
  GUI_ALLOC_UnlockH(&puStack_78);
  uStack_58 = 0;
  uStack_54 = 0;
  uStack_50 = 0;
  piStack_4c = (int *)0x0;
  if (iVar2 != 0) {
    do {
      aiStack_74[0] = GUI_ALLOC_LockH(iVar2);
      GUI_MoveRect(aiStack_74[0],param_2,param_3);
      GUI_MoveRect(aiStack_74[0] + 8,param_2,param_3);
      uVar3 = *(undefined4 *)(aiStack_74[0] + 0x1c);
      iVar4 = *(int *)(aiStack_74[0] + 0x20);
      GUI_ALLOC_UnlockH(aiStack_74);
      WM__MoveRectRecursive(uVar3,param_2,param_3);
      uStack_58 = 3;
      piStack_4c = &iStack_48;
      iStack_48 = param_2;
      iStack_44 = param_3;
      WM__SendMessage(iVar2,&uStack_58);
      iVar2 = iVar4;
    } while (iVar4 != 0);
  }
  puStack_78 = (undefined4 *)GUI_ALLOC_LockH(param_1);
  uVar1 = (uint)*(byte *)(puStack_78 + 10);
  bVar5 = (*(byte *)(puStack_78 + 10) & 2) != 0;
  if (bVar5) {
    uVar1 = puStack_78[6];
  }
  if (bVar5 && uVar1 != 0) {
    WM__InvalidateParent(puStack_78,uVar1,puStack_78[8]);
    WM__InvalidateParent(&uStack_38,puStack_78[6],puStack_78[8]);
  }
  GUI_ALLOC_UnlockH(&puStack_78);
  local_64 = &iStack_30;
  aiStack_74[1] = 3;
  iStack_30 = param_2;
  iStack_2c = param_3;
  WM__SendMessage(param_1,aiStack_74 + 1);
  return;
}

// ===== 0802d5ee WM__MoveRectRecursive

void WM__MoveRectRecursive(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int aiStack_48 [2];
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 *local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_34 = (undefined4 *)0x0;
  if (param_1 == 0) {
    return;
  }
  do {
    aiStack_48[0] = GUI_ALLOC_LockH(param_1);
    GUI_MoveRect(aiStack_48[0],param_2,param_3);
    GUI_MoveRect(aiStack_48[0] + 8,param_2,param_3);
    uVar1 = *(undefined4 *)(aiStack_48[0] + 0x1c);
    iVar2 = *(int *)(aiStack_48[0] + 0x20);
    GUI_ALLOC_UnlockH(aiStack_48);
    WM__MoveRectRecursive(uVar1,param_2,param_3);
    local_40 = 3;
    local_34 = &uStack_30;
    uStack_30 = param_2;
    uStack_2c = param_3;
    WM__SendMessage(param_1,&local_40);
    param_1 = iVar2;
  } while (iVar2 != 0);
  return;
}

// ===== 0802d668 WM__InvalidateParent

void WM__InvalidateParent(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = WM_H2P(param_2);
  if ((*(uint *)(iVar1 + 0x28) & 0x10000) == 0) {
    uVar2 = 0x20;
  }
  else {
    uVar2 = 0x4000;
  }
  WM__InvalidateRectEx(param_1,param_2,param_3,uVar2);
  return;
}

