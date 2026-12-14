/*
 * generated/third_party/emwin/gui_timer_wm.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801ecf0 .. 0x0801f3dc
 */
#include "ghidra_types.h"

// ===== 0801ecf0 GUI_TIMER__GetFirst

int GUI_TIMER__GetFirst(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int local_10;
  
  *param_1 = 0;
  iVar1 = *DAT_0801ed14;
  if (iVar1 != 0) {
    local_10 = param_4;
    local_10 = GUI_ALLOC_LockH(iVar1);
    *param_1 = *(undefined4 *)(local_10 + 0x10);
    GUI_ALLOC_UnlockH(&local_10);
  }
  return iVar1;
}

// ===== 0801ed18 GUI_TIMER__HasFlag

bool GUI_TIMER__HasFlag(int param_1,ushort param_2,undefined4 param_3,int param_4)

{
  bool bVar1;
  int local_10;
  
  if (param_1 == 0) {
    bVar1 = true;
  }
  else {
    local_10 = param_4;
    GUI_Lock();
    local_10 = GUI_ALLOC_LockH(param_1);
    bVar1 = (*(ushort *)(local_10 + 0xc) & param_2) != 0;
    GUI_ALLOC_UnlockH(&local_10);
    GUI_Unlock();
  }
  return bVar1;
}

// ===== 0801ed48 GUI_TIMER__GetNext

int GUI_TIMER__GetNext(int param_1,undefined4 *param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int local_10;
  
  *param_2 = 0;
  iVar1 = 0;
  if (param_1 != 0) {
    local_10 = param_4;
    local_10 = GUI_ALLOC_LockH(param_1);
    iVar1 = *(int *)(local_10 + 8);
    if (iVar1 != 0) {
      GUI_ALLOC_UnlockH(&local_10);
      local_10 = GUI_ALLOC_LockH(iVar1);
      *param_2 = *(undefined4 *)(local_10 + 0x10);
    }
    GUI_ALLOC_UnlockH(&local_10);
  }
  return iVar1;
}

// ===== 0801ed80 GUI_TIMER_Delete

/* emWin */

void GUI_TIMER_Delete(int param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iStack_20;
  int aiStack_1c [3];
  
  if (param_1 == 0) {
    return;
  }
  piVar3 = &iStack_20;
  GUI_Lock();
  piVar1 = DAT_0801ee38;
  iVar2 = *DAT_0801ee38;
  if (iVar2 == param_1) {
    iStack_20 = GUI_ALLOC_LockH();
    *piVar1 = *(int *)(iStack_20 + 8);
  }
  else {
    while( true ) {
      aiStack_1c[0] = GUI_ALLOC_LockH(iVar2);
      iVar2 = *(int *)(aiStack_1c[0] + 8);
      if (iVar2 == param_1) break;
      GUI_ALLOC_UnlockH(aiStack_1c);
    }
    iStack_20 = GUI_ALLOC_LockH();
    *(undefined4 *)(aiStack_1c[0] + 8) = *(undefined4 *)(iStack_20 + 8);
    GUI_ALLOC_UnlockH(&iStack_20);
    piVar3 = aiStack_1c;
  }
  GUI_ALLOC_UnlockH(piVar3);
  if (param_1 != 0) {
    iStack_20 = GUI_ALLOC_LockH(param_1);
    iVar2 = piVar1[1];
    if (iVar2 == param_1) {
      piVar1[1] = *(int *)(iStack_20 + 4);
      GUI_ALLOC_UnlockH(&iStack_20);
    }
    else {
      while (iVar2 != 0) {
        aiStack_1c[0] = GUI_ALLOC_LockH(iVar2);
        iVar2 = *(int *)(aiStack_1c[0] + 4);
        if (iVar2 == param_1) {
          *(undefined4 *)(aiStack_1c[0] + 4) = *(undefined4 *)(iStack_20 + 4);
          GUI_ALLOC_UnlockH(aiStack_1c);
          break;
        }
        GUI_ALLOC_UnlockH(aiStack_1c);
      }
      GUI_ALLOC_UnlockH(&iStack_20);
    }
  }
  GUI_ALLOC_Free(param_1);
  GUI_Unlock();
  return;
}

// ===== 0801ed86 GUI_TIMER_Delete_body

void GUI_TIMER_Delete_body(int param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int local_20;
  int local_1c [3];
  
  piVar3 = &local_20;
  GUI_Lock();
  piVar1 = DAT_0801ee38;
  iVar2 = *DAT_0801ee38;
  if (iVar2 == param_1) {
    local_20 = GUI_ALLOC_LockH();
    *piVar1 = *(int *)(local_20 + 8);
  }
  else {
    while( true ) {
      local_1c[0] = GUI_ALLOC_LockH(iVar2);
      iVar2 = *(int *)(local_1c[0] + 8);
      if (iVar2 == param_1) break;
      GUI_ALLOC_UnlockH(local_1c);
    }
    local_20 = GUI_ALLOC_LockH();
    *(undefined4 *)(local_1c[0] + 8) = *(undefined4 *)(local_20 + 8);
    GUI_ALLOC_UnlockH(&local_20);
    piVar3 = local_1c;
  }
  GUI_ALLOC_UnlockH(piVar3);
  if (param_1 != 0) {
    local_20 = GUI_ALLOC_LockH(param_1);
    iVar2 = piVar1[1];
    if (iVar2 == param_1) {
      piVar1[1] = *(int *)(local_20 + 4);
      GUI_ALLOC_UnlockH(&local_20);
    }
    else {
      while (iVar2 != 0) {
        local_1c[0] = GUI_ALLOC_LockH(iVar2);
        iVar2 = *(int *)(local_1c[0] + 4);
        if (iVar2 == param_1) {
          *(undefined4 *)(local_1c[0] + 4) = *(undefined4 *)(local_20 + 4);
          GUI_ALLOC_UnlockH(local_1c);
          break;
        }
        GUI_ALLOC_UnlockH(local_1c);
      }
      GUI_ALLOC_UnlockH(&local_20);
    }
  }
  GUI_ALLOC_Free(param_1);
  GUI_Unlock();
  return;
}

// ===== 0801ee3c WM__InvalidateRect

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void WM__InvalidateRect(undefined4 param_1,short *param_2,uint param_3)

{
  int local_20 [2];
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  local_20[0] = WM_H2P();
  if ((*(uint *)(local_20[0] + 0x28) & 2) == 0) {
    return;
  }
  if (param_2[2] < *param_2) {
    return;
  }
  if (param_2[3] < param_2[1]) {
    return;
  }
  if ((*(uint *)(local_20[0] + 0x28) & 0x801) == 1) {
    return;
  }
  local_20[0] = GUI_ALLOC_LockH(param_1);
  GUI__IntersectRects(&uStack_18,param_2,local_20[0]);
  if (((short)uStack_18 <= (short)uStack_14) && (uStack_18._2_2_ <= uStack_14._2_2_)) {
    if ((*(uint *)(local_20[0] + 0x28) & 0x4020) == 0) {
      *(uint *)(local_20[0] + 0x28) = *(uint *)(local_20[0] + 0x28) | param_3;
      *(undefined4 *)(local_20[0] + 8) = uStack_18;
      *(undefined4 *)(local_20[0] + 0xc) = uStack_14;
      *(short *)(DAT_0801eeec + 4) = *(short *)(DAT_0801eeec + 4) + 1;
      GUI_X_ExecIdleHook();
    }
    else {
      GUI__MergeRect(local_20[0] + 8,local_20[0] + 8,&uStack_18);
    }
  }
  GUI_ALLOC_UnlockH(local_20);
  return;
}

// ===== 0801eef0 WM_InvalidateArea

/* emWin */

void WM_InvalidateArea(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int aiStack_20 [2];
  undefined1 auStack_18 [8];
  
  if (param_1 == 0) {
    return;
  }
  aiStack_20[0] = GUI_ALLOC_LockH();
  if (((*(byte *)(aiStack_20[0] + 0x28) & 2) == 0) ||
     (iVar1 = GUI__IntersectRects(auStack_18,param_2,aiStack_20[0]), iVar1 == 0)) {
    GUI_ALLOC_UnlockH(aiStack_20);
    return;
  }
  GUI_ALLOC_UnlockH(aiStack_20);
  WM__InvalidateRect(param_1,auStack_18,param_3);
  iVar1 = WM_GetFirstChild(param_1);
  if (iVar1 == 0) {
    return;
  }
  do {
    WM_InvalidateArea(iVar1,auStack_18,param_3);
    iVar1 = WM_H2P(iVar1);
    iVar1 = *(int *)(iVar1 + 0x20);
  } while (iVar1 != 0);
  return;
}

// ===== 0801eef6 WM_InvalidateArea_body

void WM_InvalidateArea_body(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int local_20 [2];
  undefined1 auStack_18 [8];
  
  local_20[0] = GUI_ALLOC_LockH();
  if (((*(byte *)(local_20[0] + 0x28) & 2) == 0) ||
     (iVar1 = GUI__IntersectRects(auStack_18,param_2,local_20[0]), iVar1 == 0)) {
    GUI_ALLOC_UnlockH(local_20);
    return;
  }
  GUI_ALLOC_UnlockH(local_20);
  WM__InvalidateRect(param_1,auStack_18,param_3);
  iVar1 = WM_GetFirstChild(param_1);
  if (iVar1 == 0) {
    return;
  }
  do {
    WM_InvalidateArea(iVar1,auStack_18,param_3);
    iVar1 = WM_H2P(iVar1);
    iVar1 = *(int *)(iVar1 + 0x20);
  } while (iVar1 != 0);
  return;
}

// ===== 0801ef60 GUI_ALLOC__FreeBlock

uint GUI_ALLOC__FreeBlock(uint param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  bool bVar6;
  
  piVar1 = DAT_0801f018;
  piVar4 = (int *)((DAT_0801f018[0xe] + DAT_0801f018[3]) - 1);
  piVar2 = (int *)((int)param_2 + param_1);
  bVar6 = piVar2 == piVar4;
  if (piVar2 <= piVar4) {
    bVar6 = *piVar2 == 0;
  }
  if (bVar6) {
    param_1 = param_1 + piVar2[1];
    GUI_ALLOC__InsertFreeBlock();
  }
  if (((int *)piVar1[0xe] < param_2) && (piVar2 = (int *)((int)param_2 - param_2[-1]), *piVar2 == 0)
     ) {
    param_1 = param_1 + piVar2[1];
    GUI_ALLOC__InsertFreeBlock(piVar2);
    param_2 = piVar2;
  }
  uVar3 = 0xf;
  do {
    if ((uint)piVar1[uVar3 * 2 + 0x10] <= param_1) break;
    if ((uint)piVar1[uVar3 * 2 + 0xe] <= param_1) {
      uVar3 = uVar3 - 1;
      break;
    }
    uVar3 = uVar3 - 2;
  } while (uVar3 < 0x80000000);
  if (uVar3 < 0x10) {
    piVar2 = piVar1 + uVar3 * 2 + 0x11;
    iVar5 = *piVar2;
    param_2[4] = (int)param_2;
    param_2[2] = iVar5;
    *param_2 = 0;
    param_2[1] = param_1;
    *(uint *)((int)param_2 + (param_1 - 4)) = param_1;
    iVar5 = *piVar2;
    piVar4 = param_2 + 2;
    if (iVar5 != 0) {
      *(int **)(iVar5 + 4) = piVar4;
    }
    *piVar4 = iVar5;
    param_2[3] = 0;
    *piVar2 = (int)piVar4;
    iVar5 = *piVar1;
    *piVar1 = iVar5 + param_1;
    if (*(char *)((int)piVar1 + 0x29) == '\0') {
      uVar3 = piVar1[3] - (iVar5 + param_1);
      if (uVar3 < (uint)piVar1[2]) {
        uVar3 = piVar1[2];
      }
      piVar1[2] = uVar3;
    }
  }
  return param_1;
}

// ===== 0801f01c WM__SendMessageToCallback

void WM__SendMessageToCallback(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  iVar1 = WM_H2P(param_1);
  if (*(code **)(iVar1 + 0x10) == (code *)0x0) {
    return;
  }
  local_20 = param_2;
  local_1c = param_1;
  (**(code **)(iVar1 + 0x10))(&local_20);
  return;
}

// ===== 0801f04c WM_HideWindow

/* emWin */

void WM_HideWindow(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iStack_10;
  
  if (param_1 == 0) {
    return;
  }
  iStack_10 = param_4;
  iStack_10 = GUI_ALLOC_LockH();
  if ((*(byte *)(iStack_10 + 0x28) & 2) != 0) {
    if ((*(int *)(iStack_10 + 0x24) != 0) && (*(int *)(DAT_0801f0a0 + 0x2c) != param_1)) {
      GUI_MEMDEV_Delete();
      *(undefined4 *)(iStack_10 + 0x24) = 0;
    }
    for (iVar1 = WM_GetFirstChild(param_1); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
      WM_HideWindow(iVar1);
      iVar1 = WM_H2P(iVar1);
    }
  }
  GUI_ALLOC_UnlockH(&iStack_10);
  return;
}

// ===== 0801f052 WM_HideWindow_body

void WM_HideWindow_body(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int local_10;
  
  local_10 = param_4;
  local_10 = GUI_ALLOC_LockH();
  if ((*(byte *)(local_10 + 0x28) & 2) != 0) {
    if ((*(int *)(local_10 + 0x24) != 0) && (*(int *)(DAT_0801f0a0 + 0x2c) != param_1)) {
      GUI_MEMDEV_Delete();
      *(undefined4 *)(local_10 + 0x24) = 0;
    }
    for (iVar1 = WM_GetFirstChild(param_1); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
      WM_HideWindow(iVar1);
      iVar1 = WM_H2P(iVar1);
    }
  }
  GUI_ALLOC_UnlockH(&local_10);
  return;
}

// ===== 0801f0a4 GUI_MoveRect

void GUI_MoveRect(short *param_1,short param_2,short param_3)

{
  if (param_1 == (short *)0x0) {
    return;
  }
  *param_1 = *param_1 + param_2;
  param_1[2] = param_2 + param_1[2];
  param_1[1] = param_1[1] + param_3;
  param_1[3] = param_1[3] + param_3;
  return;
}

// ===== 0801f0c4 GUI__IntersectRect

void GUI__IntersectRect(short *param_1,short *param_2)

{
  short sVar1;
  
  sVar1 = *param_2;
  if (*param_2 < *param_1) {
    sVar1 = *param_1;
  }
  *param_1 = sVar1;
  sVar1 = param_2[1];
  if (param_2[1] < param_1[1]) {
    sVar1 = param_1[1];
  }
  param_1[1] = sVar1;
  sVar1 = param_2[2];
  if (param_1[2] <= param_2[2]) {
    sVar1 = param_1[2];
  }
  param_1[2] = sVar1;
  sVar1 = param_1[3];
  if (param_2[3] < param_1[3]) {
    sVar1 = param_2[3];
  }
  param_1[3] = sVar1;
  return;
}

// ===== 0801f108 WM__ClipAtParentBorders

undefined4 WM__ClipAtParentBorders(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int local_10;
  
  local_10 = param_4;
  while( true ) {
    local_10 = GUI_ALLOC_LockH(param_2);
    if ((*(byte *)(local_10 + 0x28) & 2) == 0) {
      GUI_ALLOC_UnlockH(&local_10);
      return 0;
    }
    GUI__IntersectRect(param_1,local_10);
    iVar1 = *(int *)(local_10 + 0x18);
    if (iVar1 == 0) break;
    GUI_ALLOC_UnlockH(&local_10);
    param_2 = iVar1;
  }
  GUI_ALLOC_UnlockH(&local_10);
  iVar1 = 0;
  do {
    if (*(int *)(DAT_0801f174 + iVar1 * 4) == param_2) {
LAB_0801f160:
      if (iVar1 < 0) {
        return 0;
      }
      return 1;
    }
    if (*(int *)(DAT_0801f174 + iVar1 * 4 + 4) == param_2) {
      iVar1 = iVar1 + 1;
      goto LAB_0801f160;
    }
    iVar1 = iVar1 + 2;
    if (0xf < iVar1) {
      return 0;
    }
  } while( true );
}

// ===== 0801f178 WM__InsertWindowIntoList

void WM__InsertWindowIntoList(undefined4 param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iStack_20;
  int iStack_1c;
  int aiStack_18 [2];
  
  if (param_2 == 0) {
    return;
  }
  piVar3 = &iStack_20;
  iStack_20 = GUI_ALLOC_LockH();
  *(int *)(iStack_20 + 0x18) = param_2;
  *(undefined4 *)(iStack_20 + 0x20) = 0;
  aiStack_18[0] = GUI_ALLOC_LockH(param_2);
  iVar4 = *(int *)(aiStack_18[0] + 0x1c);
  bVar1 = *(byte *)(iStack_20 + 0x28);
  if (iVar4 == 0) {
    *(undefined4 *)(aiStack_18[0] + 0x1c) = param_1;
    GUI_ALLOC_UnlockH(&iStack_20);
    GUI_ALLOC_UnlockH(aiStack_18);
    return;
  }
  iStack_1c = GUI_ALLOC_LockH(iVar4);
  if (((bVar1 & 8) == 0) && ((*(byte *)(iStack_1c + 0x28) & 8) != 0)) {
    *(int *)(iStack_20 + 0x20) = iVar4;
    *(undefined4 *)(aiStack_18[0] + 0x1c) = param_1;
    GUI_ALLOC_UnlockH(&iStack_20);
    GUI_ALLOC_UnlockH(aiStack_18);
    piVar3 = &iStack_1c;
  }
  else {
    GUI_ALLOC_UnlockH(aiStack_18);
    GUI_ALLOC_UnlockH(&iStack_1c);
    iStack_1c = WM_H2P(iVar4);
    while (iVar4 = *(int *)(iStack_1c + 0x20), iVar4 != 0) {
      iVar2 = WM_H2P(iVar4);
      if (((bVar1 & 8) == 0) && ((*(byte *)(iVar2 + 0x28) & 8) != 0)) {
        *(undefined4 *)(iStack_1c + 0x20) = param_1;
        *(int *)(iStack_20 + 0x20) = iVar4;
        goto LAB_0801f222;
      }
      iStack_1c = iVar2;
    }
    *(undefined4 *)(iStack_1c + 0x20) = param_1;
  }
LAB_0801f222:
  GUI_ALLOC_UnlockH(piVar3);
  return;
}

// ===== 0801f17e WM__InsertWindowIntoList_body

void WM__InsertWindowIntoList_body(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int local_20;
  int local_1c;
  int local_18 [2];
  
  piVar3 = &local_20;
  local_20 = GUI_ALLOC_LockH();
  *(undefined4 *)(local_20 + 0x18) = param_2;
  *(undefined4 *)(local_20 + 0x20) = 0;
  local_18[0] = GUI_ALLOC_LockH(param_2);
  iVar4 = *(int *)(local_18[0] + 0x1c);
  bVar1 = *(byte *)(local_20 + 0x28);
  if (iVar4 == 0) {
    *(undefined4 *)(local_18[0] + 0x1c) = param_1;
    GUI_ALLOC_UnlockH(&local_20);
    GUI_ALLOC_UnlockH(local_18);
    return;
  }
  local_1c = GUI_ALLOC_LockH(iVar4);
  if (((bVar1 & 8) == 0) && ((*(byte *)(local_1c + 0x28) & 8) != 0)) {
    *(int *)(local_20 + 0x20) = iVar4;
    *(undefined4 *)(local_18[0] + 0x1c) = param_1;
    GUI_ALLOC_UnlockH(&local_20);
    GUI_ALLOC_UnlockH(local_18);
    piVar3 = &local_1c;
  }
  else {
    GUI_ALLOC_UnlockH(local_18);
    GUI_ALLOC_UnlockH(&local_1c);
    local_1c = WM_H2P(iVar4);
    while (iVar4 = *(int *)(local_1c + 0x20), iVar4 != 0) {
      iVar2 = WM_H2P(iVar4);
      if (((bVar1 & 8) == 0) && ((*(byte *)(iVar2 + 0x28) & 8) != 0)) {
        *(undefined4 *)(local_1c + 0x20) = param_1;
        *(int *)(local_20 + 0x20) = iVar4;
        goto LAB_0801f222;
      }
      local_1c = iVar2;
    }
    *(undefined4 *)(local_1c + 0x20) = param_1;
  }
LAB_0801f222:
  GUI_ALLOC_UnlockH(piVar3);
  return;
}

// ===== 0801f22e WM_ValidateWindow

void WM_ValidateWindow(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 *local_34;
  int local_30;
  int local_2c;
  undefined4 local_28;
  undefined4 uStack_24;
  
  GUI_Lock();
  if (param_1 != 0) {
    local_34 = (undefined4 *)GUI_ALLOC_LockH(param_1);
    local_28 = *local_34;
    uStack_24 = local_34[1];
    uVar4 = local_34[10];
    uVar3 = local_34[8];
    GUI_ALLOC_UnlockH(&local_34);
    iVar1 = WM__GetPrevSibling(param_1);
    if (iVar1 != 0) {
      uVar2 = WM_GetParent(param_1);
      if ((uVar4 & 2) != 0) {
        WM__InvalidateRectEx_thunk(&local_28,uVar2,uVar3);
      }
      local_34 = (undefined4 *)GUI_ALLOC_LockH(param_1);
      local_2c = GUI_ALLOC_LockH(uVar2);
      local_30 = GUI_ALLOC_LockH(iVar1);
      *(undefined4 *)(local_30 + 0x20) = uVar3;
      local_34[8] = *(undefined4 *)(local_2c + 0x1c);
      *(int *)(local_2c + 0x1c) = param_1;
      GUI_ALLOC_UnlockH(&local_34);
      GUI_ALLOC_UnlockH(&local_2c);
      GUI_ALLOC_UnlockH(&local_30);
    }
  }
  GUI_Unlock();
  return;
}

// ===== 0801f2ba GUI_ALLOC_AllocNoInit

/* emWin */

undefined4 GUI_ALLOC_AllocNoInit(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    return 0;
  }
  GUI_Lock();
  uVar1 = GUI_ALLOC__AllocHandle(param_1);
  GUI_Unlock();
  return uVar1;
}

// ===== 0801f2c0 GUI_ALLOC_AllocNoInit_body

undefined4 GUI_ALLOC_AllocNoInit_body(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = GUI_ALLOC__AllocHandle(param_1);
  GUI_Unlock();
  return uVar1;
}

// ===== 0801f2d8 GUI__memset

void GUI__memset(int *param_1,int param_2,uint param_3)

{
  undefined1 uVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  for (; uVar1 = (undefined1)param_2, param_3 != 0 && ((uint)param_1 & 3) != 0;
      param_3 = param_3 - 1) {
    *(undefined1 *)param_1 = uVar1;
    param_1 = (int *)((int)param_1 + 1);
  }
  uVar3 = param_3 >> 2;
  if (uVar3 != 0) {
    param_3 = param_3 & 3;
    param_2 = param_2 * 0x1010101;
    if (3 < uVar3) {
      iVar4 = (int)(-uVar3 + ((uint)((int)-uVar3 >> 0x1f) >> 0x1e)) >> 2;
      iVar5 = -iVar4;
      piVar2 = param_1;
      if (iVar4 != 0 && -1 < iVar5) {
        do {
          *piVar2 = param_2;
          iVar5 = iVar5 + -1;
          piVar2[1] = param_2;
          piVar2[2] = param_2;
          piVar2[3] = param_2;
          piVar2 = piVar2 + 4;
        } while (iVar5 != 0);
        param_1 = param_1 + iVar4 * -4;
        uVar3 = uVar3 + iVar4 * 4;
      }
    }
    if ((int)uVar3 < 1) {
      for (; uVar3 != 0; uVar3 = uVar3 - 1) {
        *param_1 = param_2;
        param_1 = param_1 + 1;
      }
    }
    else {
      piVar2 = param_1 + -1;
      if ((uVar3 & 1) != 0) {
        *param_1 = param_2;
        piVar2 = param_1;
      }
      for (iVar5 = (int)uVar3 >> 1; iVar5 != 0; iVar5 = iVar5 + -1) {
        piVar2[1] = param_2;
        piVar2 = piVar2 + 2;
        *piVar2 = param_2;
      }
      param_1 = param_1 + uVar3;
    }
  }
  if ((int)param_3 < 1) {
    if (param_3 == 0) {
      return;
    }
    do {
      *(undefined1 *)param_1 = uVar1;
      param_3 = param_3 - 1;
      param_1 = (int *)((int)param_1 + 1);
    } while (param_3 != 0);
    return;
  }
  piVar2 = (int *)((int)param_1 + -1);
  if ((param_3 & 1) != 0) {
    *(undefined1 *)param_1 = uVar1;
    piVar2 = param_1;
  }
  iVar5 = (int)param_3 >> 1;
  if (iVar5 == 0) {
    return;
  }
  do {
    *(undefined1 *)((int)piVar2 + 1) = uVar1;
    piVar2 = (int *)((int)piVar2 + 2);
    *(undefined1 *)piVar2 = uVar1;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return;
}

// ===== 0801f3a8 WM__AddCriticalHandle

void WM__AddCriticalHandle(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_0801f3b4;
  *(undefined4 *)(param_1 + 4) = *(undefined4 *)(DAT_0801f3b4 + 0x14);
  *(int *)(iVar1 + 0x14) = param_1;
  return;
}

// ===== 0801f3b8 WM__IsWindow

undefined4 WM__IsWindow(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_0801f3d8 + 0x10);
  while( true ) {
    if (iVar1 == 0) {
      return 0;
    }
    if (iVar1 == param_1) break;
    iVar1 = WM_H2P();
    iVar1 = *(int *)(iVar1 + 0x14);
  }
  return 1;
}

