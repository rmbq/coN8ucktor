/*
 * generated/third_party/emwin/wm_api.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801a830 .. 0x0801ac50
 */
#include "ghidra_types.h"

// ===== 0801a8ac Lcd_SpiWrite

/* wait TXE, write SPI1 DR */

void Lcd_SpiWrite(ushort param_1)

{
  do {
  } while (-1 < (int)((uint)*DAT_0801a8b8 << 0x1e));
  DAT_0801a8b8[2] = param_1;
  return;
}

// ===== 0801a8bc WM_GetClientRectEx

/* emWin */

void WM_GetClientRectEx(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_10;
  
  if (param_1 == 0 || param_2 == 0) {
    return;
  }
  uStack_10 = param_4;
  uStack_10 = GUI_ALLOC_LockH();
  Rect_ToClient(uStack_10,param_2);
  GUI_ALLOC_UnlockH(&uStack_10);
  return;
}

// ===== 0801a8c4 WM_GetClientRectEx_body

void WM_GetClientRectEx_body
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_10;
  
  local_10 = param_4;
  local_10 = GUI_ALLOC_LockH();
  Rect_ToClient(local_10,param_2);
  GUI_ALLOC_UnlockH(&local_10);
  return;
}

// ===== 0801a8dc WM_SendToParent

/* emWin */

void WM_SendToParent(undefined4 param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    return;
  }
  GUI_Lock();
  iVar1 = WM_GetParent(param_1);
  if (iVar1 != 0) {
    *(undefined4 *)(param_2 + 8) = param_1;
    WM__SendMessage(iVar1,param_2);
  }
  GUI_Unlock();
  return;
}

// ===== 0801a8e2 WM_SendToParent_body

void WM_SendToParent_body(undefined4 param_1,int param_2)

{
  int iVar1;
  
  GUI_Lock();
  iVar1 = WM_GetParent(param_1);
  if (iVar1 != 0) {
    *(undefined4 *)(param_2 + 8) = param_1;
    WM__SendMessage(iVar1,param_2);
  }
  GUI_Unlock();
  return;
}

// ===== 0801a904 WM_InvalidateRect

/* emWin */

void WM_InvalidateRect(int param_1,undefined4 *param_2)

{
  int iVar1;
  uint uVar2;
  short *psStack_30;
  int iStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  if (param_1 == 0) {
    return;
  }
  GUI_Lock();
  psStack_30 = (short *)GUI_ALLOC_LockH(param_1);
  uVar2 = *(uint *)(psStack_30 + 0x14);
  if ((uVar2 & 2) != 0) {
    uStack_28 = *(undefined4 *)psStack_30;
    uStack_24 = *(undefined4 *)(psStack_30 + 2);
    if ((uVar2 & 0x10000) != 0) {
      iStack_2c = GUI_ALLOC_LockH(param_1);
      if ((*(byte *)(iStack_2c + 0x28) & 2) != 0) {
        if ((*(int *)(iStack_2c + 0x24) != 0) && (*(int *)(DAT_0801a9e0 + 0x2c) != param_1)) {
          GUI_MEMDEV_Delete();
          *(undefined4 *)(iStack_2c + 0x24) = 0;
        }
        for (iVar1 = WM_GetFirstChild(param_1); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
          WM_HideWindow(iVar1);
          iVar1 = WM_H2P(iVar1);
        }
      }
      GUI_ALLOC_UnlockH(&iStack_2c);
    }
    if (param_2 != (undefined4 *)0x0) {
      uStack_1c = param_2[1];
      uStack_20 = *param_2;
      GUI_MoveRect(&uStack_20,(int)*psStack_30,(int)psStack_30[1]);
      GUI__IntersectRect(&uStack_28,&uStack_20);
    }
    iVar1 = WM__ClipAtParentBorders(&uStack_28,param_1);
    if (iVar1 != 0) {
      if ((uVar2 & 0x801) == 1) {
        WM__InvalidateRectEx
                  (&uStack_28,*(undefined4 *)(psStack_30 + 0xc),*(undefined4 *)(psStack_30 + 0x10),
                   0x20);
      }
      else {
        WM__InvalidateRect(param_1,&uStack_28,0x20);
      }
    }
  }
  GUI_ALLOC_UnlockH(&psStack_30);
  GUI_Unlock();
  return;
}

// ===== 0801a90a WM_InvalidateRect_body

void WM_InvalidateRect_body(int param_1,undefined4 *param_2)

{
  int iVar1;
  uint uVar2;
  short *local_30;
  int local_2c;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 local_20;
  undefined4 uStack_1c;
  
  GUI_Lock();
  local_30 = (short *)GUI_ALLOC_LockH(param_1);
  uVar2 = *(uint *)(local_30 + 0x14);
  if ((uVar2 & 2) != 0) {
    local_28 = *(undefined4 *)local_30;
    uStack_24 = *(undefined4 *)(local_30 + 2);
    if ((uVar2 & 0x10000) != 0) {
      local_2c = GUI_ALLOC_LockH(param_1);
      if ((*(byte *)(local_2c + 0x28) & 2) != 0) {
        if ((*(int *)(local_2c + 0x24) != 0) && (*(int *)(DAT_0801a9e0 + 0x2c) != param_1)) {
          GUI_MEMDEV_Delete();
          *(undefined4 *)(local_2c + 0x24) = 0;
        }
        for (iVar1 = WM_GetFirstChild(param_1); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
          WM_HideWindow(iVar1);
          iVar1 = WM_H2P(iVar1);
        }
      }
      GUI_ALLOC_UnlockH(&local_2c);
    }
    if (param_2 != (undefined4 *)0x0) {
      uStack_1c = param_2[1];
      local_20 = *param_2;
      GUI_MoveRect(&local_20,(int)*local_30,(int)local_30[1]);
      GUI__IntersectRect(&local_28,&local_20);
    }
    iVar1 = WM__ClipAtParentBorders(&local_28,param_1);
    if (iVar1 != 0) {
      if ((uVar2 & 0x801) == 1) {
        WM__InvalidateRectEx
                  (&local_28,*(undefined4 *)(local_30 + 0xc),*(undefined4 *)(local_30 + 0x10),0x20);
      }
      else {
        WM__InvalidateRect(param_1,&local_28,0x20);
      }
    }
  }
  GUI_ALLOC_UnlockH(&local_30);
  GUI_Unlock();
  return;
}

// ===== 0801a9e4 WM_CreateWindowAsChild

/* emWin */

int WM_CreateWindowAsChild
              (short param_1,short param_2,int param_3,int param_4,int param_5,uint param_6,
              undefined4 param_7,int param_8)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  short *local_50;
  short *local_4c [5];
  undefined4 local_38;
  int iStack_34;
  
  GUI_Lock();
  iVar1 = DAT_0801ab2c;
  param_6 = param_6 | *(uint *)(DAT_0801ab2c + 0x18);
  if (param_5 == 0) {
    if (*(short *)(DAT_0801ab2c + 2) == 0) goto LAB_0801aa5a;
    param_5 = *(int *)(DAT_0801ab34 + (uint)*(byte *)(*DAT_0801ab30 + 0x11) * 4);
  }
  bVar5 = param_5 == -1;
  if (bVar5) {
    param_5 = 0;
  }
  if (!bVar5 && param_5 != 0) {
    local_4c[0] = (short *)GUI_ALLOC_LockH(param_5);
    param_1 = param_1 + *local_4c[0];
    param_2 = param_2 + local_4c[0][1];
    if (param_3 == 0) {
      param_3 = ((int)local_4c[0][2] - (int)*local_4c[0]) + 1;
    }
    if (param_4 == 0) {
      param_4 = ((int)local_4c[0][3] - (int)local_4c[0][1]) + 1;
    }
    GUI_ALLOC_UnlockH(local_4c);
  }
LAB_0801aa5a:
  iVar2 = GUI_ALLOC_AllocZero(param_8 + 0x2c);
  if (iVar2 != 0) {
    *(short *)(iVar1 + 2) = *(short *)(iVar1 + 2) + 1;
    local_50 = (short *)GUI_ALLOC_LockH(iVar2);
    *local_50 = param_1;
    local_50[1] = param_2;
    local_50[2] = param_1 + (short)param_3 + -1;
    local_50[3] = param_2 + (short)param_4 + -1;
    *(undefined4 *)(local_50 + 8) = param_7;
    *(uint *)(local_50 + 0x14) = *(uint *)(local_50 + 0x14) | DAT_0801ab38 & param_6;
    GUI_ALLOC_UnlockH(&local_50);
    if (*(int *)(iVar1 + 0x10) == 0) {
      *(int *)(iVar1 + 0x10) = iVar2;
    }
    else {
      iVar3 = WM_H2P();
      iVar4 = WM_H2P(iVar2);
      *(undefined4 *)(iVar4 + 0x14) = *(undefined4 *)(iVar3 + 0x14);
      *(int *)(iVar3 + 0x14) = iVar2;
    }
    WM__InsertWindowIntoList(iVar2,param_5);
    if ((param_6 & 0x20) != 0) {
      WM_SelectWindow(iVar2);
    }
    if ((param_6 & 1) != 0) {
      *(int *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x24) + 1;
    }
    if ((param_6 & 0x40) != 0) {
      WM_ValidateWindow(iVar2);
    }
    if ((param_6 & 2) != 0) {
      local_50 = (short *)GUI_ALLOC_LockH(iVar2);
      *(uint *)(local_50 + 0x14) = *(uint *)(local_50 + 0x14) | 2;
      GUI_ALLOC_UnlockH(&local_50);
      WM_InvalidateRect(iVar2,0);
    }
    local_38 = 1;
    iStack_34 = iVar2;
    WM__SendMessage(iVar2,&local_38);
  }
  GUI_Unlock();
  return iVar2;
}

// ===== 0801ab3c GUI_ALLOC_AllocZero

/* emWin */

int GUI_ALLOC_AllocZero(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = param_4;
  GUI_Lock();
  iVar1 = GUI_ALLOC_AllocNoInit(param_1);
  if (iVar1 != 0) {
    local_10 = GUI_ALLOC_LockH();
    GUI__memset(local_10,0,param_1);
    GUI_ALLOC_UnlockH(&local_10);
  }
  GUI_Unlock();
  return iVar1;
}

// ===== 0801ab6a xTaskGetTickCount

undefined4 xTaskGetTickCount(void)

{
  return *(undefined4 *)(DAT_08019504 + 0x50);
}

// ===== 0801ab74 GUI_TIMER_Create

/* emWin */

int GUI_TIMER_Create(undefined4 param_1,int param_2,undefined4 param_3,undefined2 param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int local_28 [3];
  undefined4 *local_1c;
  
  GUI_Lock();
  iVar2 = GUI_ALLOC_AllocZero(0x1c);
  if (iVar2 != 0) {
    *DAT_0801ac04 = DAT_0801ac00;
    local_1c = (undefined4 *)GUI_ALLOC_LockH(iVar2);
    if (param_2 == 0) {
      param_2 = xTaskGetTickCount();
    }
    *local_1c = param_1;
    local_1c[4] = param_3;
    local_1c[5] = param_2;
    *(undefined2 *)(local_1c + 3) = param_4;
    GUI_ALLOC_UnlockH(&local_1c);
    GUI_TIMER__Insert(iVar2);
    piVar1 = DAT_0801ac08;
    if (DAT_0801ac08[2] == 0) {
      DAT_0801ac08[2] = 1;
      piVar1[3] = DAT_0801ac0c;
      WM__AddCriticalHandle(piVar1 + 3);
    }
    local_28[0] = GUI_ALLOC_LockH(iVar2);
    iVar3 = *piVar1;
    if (iVar3 != 0) {
      *(int *)(local_28[0] + 8) = iVar3;
    }
    *piVar1 = iVar2;
    if (iVar3 == 0) {
      *(undefined4 *)(local_28[0] + 8) = 0;
    }
    GUI_ALLOC_UnlockH(local_28);
  }
  GUI_Unlock();
  return iVar2;
}

// ===== 0801ac10 WM_GetParent

/* emWin */

undefined4 WM_GetParent(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if (param_1 != 0) {
    GUI_Lock();
    iVar1 = WM_H2P(param_1);
    uVar2 = *(undefined4 *)(iVar1 + 0x18);
    GUI_Unlock();
  }
  return uVar2;
}

// ===== 0801ac2a WM_IsWindowValid

/* emWin */

undefined4 WM_IsWindowValid(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = WM__IsWindow(param_1);
  GUI_Unlock();
  return uVar1;
}

