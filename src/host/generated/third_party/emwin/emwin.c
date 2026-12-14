/*
 * third_party/emwin/emwin.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001733c GUI_DrawWithColor

/* exact 1.00 from 0x0800ef56 */

void GUI_DrawWithColor(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = GUI_GetColor();
  GUI_SetColor(param_2);
  GUI_FillRectEx(param_1);
  GUI_SetColor(uVar1);
  return;
}

// ===== 0001748a WM_RestartTimer

/* exact 1.00 from 0x0800f0d2 */

void WM_RestartTimer(int param_1,int param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 *puStack_10;
  
  if (param_1 == 0) {
    return;
  }
  puStack_10 = param_4;
  GUI_Lock();
  puStack_10 = (undefined4 *)GUI_ALLOC_LockH(param_1);
  if (param_2 != 0) {
    GUI_TIMER_SetPeriod(*puStack_10,param_2);
  }
  GUI_TIMER_Restart(*puStack_10);
  GUI_ALLOC_UnlockH(&puStack_10);
  GUI_Unlock();
  return;
}

// ===== 00017490 WM_RestartTimer2

/* exact 1.00 from 0x0800f0d8 */

void WM_RestartTimer2(undefined4 param_1,int param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 *local_10;
  
  local_10 = param_4;
  GUI_Lock();
  local_10 = (undefined4 *)GUI_ALLOC_LockH(param_1);
  if (param_2 != 0) {
    GUI_TIMER_SetPeriod(*local_10,param_2);
  }
  GUI_TIMER_Restart(*local_10);
  GUI_ALLOC_UnlockH(&local_10);
  GUI_Unlock();
  return;
}

// ===== 000179b0 WM_DeleteWindow

/* callgraph 1.00 from 0x0800f6f0 */

void WM_DeleteWindow(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iStack_40;
  int iStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  
  if (param_1 == 0) {
    return;
  }
  GUI_Lock();
  iVar1 = DAT_00017b58;
  iVar3 = *(int *)(DAT_00017b58 + 0x10);
  while( true ) {
    if (iVar3 == 0) goto LAB_00017b4c;
    if (iVar3 == param_1) break;
    iVar3 = WM_H2P();
    iVar3 = *(int *)(iVar3 + 0x14);
  }
  iVar3 = param_1;
  do {
    iVar6 = iVar3;
    iVar4 = WM_H2P();
    iVar2 = DAT_00017b5c;
    iVar3 = *(int *)(iVar4 + 0x18);
  } while (*(int *)(iVar4 + 0x18) != 0);
  iVar3 = 0;
  do {
    if (*(int *)(DAT_00017b5c + iVar3 * 4) == iVar6) goto LAB_00017a18;
    if (*(int *)(DAT_00017b5c + iVar3 * 4 + 4) == iVar6) {
      iVar3 = iVar3 + 1;
      goto LAB_00017a18;
    }
    iVar3 = iVar3 + 2;
  } while (iVar3 < 0x10);
  iVar3 = -1;
LAB_00017a18:
  uStack_38 = 0xb;
  iStack_34 = param_1;
  WM__SendMessage(param_1,&uStack_38);
  WM_DeleteWindowTimers(param_1);
  iStack_40 = GUI_ALLOC_LockH(param_1);
  if (*(int *)(iStack_40 + 0x24) != 0) {
    GUI_MEMDEV_Delete();
  }
  iVar6 = DAT_00017b60;
  *(undefined4 *)(iVar1 + 0x34) = 0;
  iVar4 = *(int *)(iVar1 + 0xc);
  if (*(int *)(iVar6 + iVar4 * 4) == param_1) {
    *(undefined4 *)(iVar6 + iVar4 * 4) = 0;
  }
  if (*(int *)(DAT_00017b64 + iVar4 * 4) == param_1) {
    *(undefined4 *)(DAT_00017b64 + iVar4 * 4) = 0;
  }
  for (piVar5 = *(int **)(iVar1 + 0x14); piVar5 != (int *)0x0; piVar5 = (int *)*piVar5) {
    if (piVar5[1] == param_1) {
      piVar5[1] = 0;
    }
  }
  WM_NotifyParent(param_1,7);
  WM_DeleteChildren(iStack_40);
  iStack_3c = GUI_ALLOC_LockH(param_1);
  if (*(int *)(iStack_3c + 0x18) != 0) {
    WM__InvalidateRectEx
              (iStack_3c,*(int *)(iStack_3c + 0x18),*(undefined4 *)(iStack_3c + 0x20),0x20);
    iVar6 = WM_H2P(param_1);
    if (*(int *)(iVar6 + 0x18) != 0) {
      iVar4 = WM_H2P();
      iVar7 = *(int *)(iVar4 + 0x1c);
      if (iVar7 == param_1) {
        iVar6 = WM_H2P();
        *(undefined4 *)(iVar4 + 0x1c) = *(undefined4 *)(iVar6 + 0x20);
      }
      else {
        do {
          if (iVar7 == 0) goto LAB_00017ad8;
          iVar4 = WM_H2P();
          iVar7 = *(int *)(iVar4 + 0x20);
        } while (iVar7 != param_1);
        *(undefined4 *)(iVar4 + 0x20) = *(undefined4 *)(iVar6 + 0x20);
      }
    }
LAB_00017ad8:
    *(undefined4 *)(iStack_3c + 0x18) = 0;
  }
  GUI_ALLOC_UnlockH(&iStack_3c);
  iVar6 = *(int *)(iVar1 + 0x10);
  do {
    if (iVar6 == 0) goto LAB_00017b06;
    iVar4 = WM_H2P();
    iVar6 = *(int *)(iVar4 + 0x14);
  } while (iVar6 != param_1);
  iVar6 = WM_H2P(param_1);
  *(undefined4 *)(iVar4 + 0x14) = *(undefined4 *)(iVar6 + 0x14);
LAB_00017b06:
  uVar8 = *(uint *)(iStack_40 + 0x28);
  if ((uVar8 & 1) != 0) {
    *(int *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x24) + -1;
  }
  if ((uVar8 & 0x20) != 0) {
    *(short *)(iVar1 + 4) = *(short *)(iVar1 + 4) + -1;
  }
  GUI_ALLOC_UnlockH(&iStack_40);
  *(short *)(iVar1 + 2) = *(short *)(iVar1 + 2) + -1;
  GUI_ALLOC_Free(param_1);
  if (-1 < iVar3) {
    WM_SelectWindow(*(undefined4 *)(iVar2 + iVar3 * 4));
  }
LAB_00017b4c:
  GUI_Unlock();
  return;
}

// ===== 000179b6 WM_DeleteWindow_body

/* exact 1.00 from 0x0800f6f6 */

void WM_DeleteWindow_body(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int local_40;
  int local_3c;
  undefined4 local_38;
  int iStack_34;
  
  GUI_Lock();
  iVar1 = DAT_00017b58;
  iVar3 = *(int *)(DAT_00017b58 + 0x10);
  while( true ) {
    if (iVar3 == 0) goto LAB_00017b4c;
    if (iVar3 == param_1) break;
    iVar3 = WM_H2P();
    iVar3 = *(int *)(iVar3 + 0x14);
  }
  iVar3 = param_1;
  do {
    iVar6 = iVar3;
    iVar4 = WM_H2P();
    iVar2 = DAT_00017b5c;
    iVar3 = *(int *)(iVar4 + 0x18);
  } while (*(int *)(iVar4 + 0x18) != 0);
  iVar3 = 0;
  do {
    if (*(int *)(DAT_00017b5c + iVar3 * 4) == iVar6) goto LAB_00017a18;
    if (*(int *)(DAT_00017b5c + iVar3 * 4 + 4) == iVar6) {
      iVar3 = iVar3 + 1;
      goto LAB_00017a18;
    }
    iVar3 = iVar3 + 2;
  } while (iVar3 < 0x10);
  iVar3 = -1;
LAB_00017a18:
  local_38 = 0xb;
  iStack_34 = param_1;
  WM__SendMessage(param_1,&local_38);
  WM_DeleteWindowTimers(param_1);
  local_40 = GUI_ALLOC_LockH(param_1);
  if (*(int *)(local_40 + 0x24) != 0) {
    GUI_MEMDEV_Delete();
  }
  iVar6 = DAT_00017b60;
  *(undefined4 *)(iVar1 + 0x34) = 0;
  iVar4 = *(int *)(iVar1 + 0xc);
  if (*(int *)(iVar6 + iVar4 * 4) == param_1) {
    *(undefined4 *)(iVar6 + iVar4 * 4) = 0;
  }
  if (*(int *)(DAT_00017b64 + iVar4 * 4) == param_1) {
    *(undefined4 *)(DAT_00017b64 + iVar4 * 4) = 0;
  }
  for (piVar5 = *(int **)(iVar1 + 0x14); piVar5 != (int *)0x0; piVar5 = (int *)*piVar5) {
    if (piVar5[1] == param_1) {
      piVar5[1] = 0;
    }
  }
  WM_NotifyParent(param_1,7);
  WM_DeleteChildren(local_40);
  local_3c = GUI_ALLOC_LockH(param_1);
  if (*(int *)(local_3c + 0x18) != 0) {
    WM__InvalidateRectEx(local_3c,*(int *)(local_3c + 0x18),*(undefined4 *)(local_3c + 0x20),0x20);
    iVar6 = WM_H2P(param_1);
    if (*(int *)(iVar6 + 0x18) != 0) {
      iVar4 = WM_H2P();
      iVar7 = *(int *)(iVar4 + 0x1c);
      if (iVar7 == param_1) {
        iVar6 = WM_H2P();
        *(undefined4 *)(iVar4 + 0x1c) = *(undefined4 *)(iVar6 + 0x20);
      }
      else {
        do {
          if (iVar7 == 0) goto LAB_00017ad8;
          iVar4 = WM_H2P();
          iVar7 = *(int *)(iVar4 + 0x20);
        } while (iVar7 != param_1);
        *(undefined4 *)(iVar4 + 0x20) = *(undefined4 *)(iVar6 + 0x20);
      }
    }
LAB_00017ad8:
    *(undefined4 *)(local_3c + 0x18) = 0;
  }
  GUI_ALLOC_UnlockH(&local_3c);
  iVar6 = *(int *)(iVar1 + 0x10);
  do {
    if (iVar6 == 0) goto LAB_00017b06;
    iVar4 = WM_H2P();
    iVar6 = *(int *)(iVar4 + 0x14);
  } while (iVar6 != param_1);
  iVar6 = WM_H2P(param_1);
  *(undefined4 *)(iVar4 + 0x14) = *(undefined4 *)(iVar6 + 0x14);
LAB_00017b06:
  uVar8 = *(uint *)(local_40 + 0x28);
  if ((uVar8 & 1) != 0) {
    *(int *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x24) + -1;
  }
  if ((uVar8 & 0x20) != 0) {
    *(short *)(iVar1 + 4) = *(short *)(iVar1 + 4) + -1;
  }
  GUI_ALLOC_UnlockH(&local_40);
  *(short *)(iVar1 + 2) = *(short *)(iVar1 + 2) + -1;
  GUI_ALLOC_Free(param_1);
  if (-1 < iVar3) {
    WM_SelectWindow(*(undefined4 *)(iVar2 + iVar3 * 4));
  }
LAB_00017b4c:
  GUI_Unlock();
  return;
}

// ===== 00018e54 WM_GetClientRect

/* exact 1.00 from 0x08010f7c */

void WM_GetClientRect(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = param_4;
  GUI_Lock();
  iVar1 = *DAT_00018e94;
  if (iVar1 == 0) {
    iVar1 = *(int *)(*DAT_00018e98 + 0x48);
  }
  GUI_Lock();
  if (iVar1 != 0 && param_1 != 0) {
    local_10 = GUI_ALLOC_LockH();
    Rect_ToClient(local_10,param_1);
    GUI_ALLOC_UnlockH(&local_10);
  }
  GUI_Unlock();
  GUI_Unlock();
  return;
}

// ===== 0001923a Drv_frag_0001923a

/* compiler fragment; callers: Drv_DrawBitLine1BPP,Drv_DrawBitLine2BPP,Drv_DrawBitLine4BPP */

undefined4
Drv_frag_0001923a(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  Lcd_BeginWrite(param_2,param_3,param_4,param_5);
  return param_1;
}

// ===== 0001924e Drv_frag_0001924e

/* compiler fragment; callers: Drv_DrawBitLine1BPP,Drv_DrawBitLine4BPP */

undefined4 Drv_frag_0001924e(undefined4 param_1)

{
  Lcd_EndWrite();
  return param_1;
}

// ===== 000192a4 WM_DefaultProc

/* exact 1.00 from 0x080113e4 */

void WM_DefaultProc(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *param_1;
  iVar1 = param_1[1];
  if (iVar2 != 0x17) {
    if (iVar2 < 0x18) {
      if (iVar2 == 0xe) {
        WM_SendToParent(iVar1,param_1);
        return;
      }
      if (iVar2 == 0x14) {
        WM_GetClientRectEx(iVar1,param_1[3]);
      }
    }
    else {
      if (iVar2 == 0x22) {
        iVar1 = 0xfffffff;
        goto LAB_000192d2;
      }
      if (iVar2 == 0x28) {
        WM_InvalidateRect(iVar1,0);
        return;
      }
    }
    iVar1 = 0;
  }
LAB_000192d2:
  param_1[3] = iVar1;
  return;
}

// ===== 000192ea WM_CreateWindow

/* callgraph 1.00 from 0x0801142a */

void WM_CreateWindow(void)

{
  WM_CreateWindowAsChild();
  return;
}

// ===== 00019304 WM_CreateTimer

/* exact 1.00 from 0x08011444 */

int WM_CreateTimer(int param_1,int param_2,int param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  int *local_20;
  
  local_20 = param_4;
  GUI_Lock();
  iVar1 = GUI_ALLOC_AllocZero(0xc);
  if (iVar1 != 0) {
    iVar2 = xTaskGetTickCount();
    iVar2 = GUI_TIMER_Create(DAT_00019360,iVar2 + param_3,iVar1,1);
    if (iVar2 == 0) {
      GUI_ALLOC_Free(iVar1);
      iVar1 = 0;
    }
    else {
      local_20 = (int *)GUI_ALLOC_LockH();
      local_20[2] = param_2;
      *local_20 = iVar2;
      local_20[1] = param_1;
      GUI_ALLOC_UnlockH(&local_20);
      GUI_TIMER_SetPeriod(iVar2,param_3);
    }
  }
  GUI_Unlock();
  return iVar1;
}

// ===== 00019364 WM_SetFocus

/* exact 1.00 from 0x080114a4 */

undefined1 * WM_SetFocus(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  int local_30;
  int iStack_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 *local_1c;
  
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = (undefined1 *)0x0;
  GUI_Lock();
  piVar1 = DAT_00019418;
  iVar3 = DAT_00019414;
  if ((param_1 == 0) || (iVar2 = *(int *)(DAT_00019414 + *DAT_00019418 * 4), iVar2 == param_1)) {
    puVar4 = (undefined1 *)0x1;
  }
  else {
    local_1c = (undefined1 *)0x0;
    local_28 = 0x1e;
    local_30 = iVar2;
    iStack_2c = param_1;
    if (iVar2 != 0) {
      WM__SendMessage(iVar2,&local_28);
    }
    local_1c = (undefined1 *)0x1;
    WM__SendMessage(param_1,&local_28);
    puVar4 = local_1c;
    if (local_1c == (undefined1 *)0x0) {
      *(int *)(iVar3 + *piVar1 * 4) = param_1;
      iVar3 = WM_GetParent(param_1);
      iVar2 = local_30;
      while (local_30 = iVar2, iVar3 != 0) {
        local_28 = 0x20;
        local_1c = (undefined1 *)&local_30;
        WM__SendMessage(iVar3,&local_28);
        iVar3 = WM_GetParent(iVar3);
        iVar2 = local_30;
      }
      iVar3 = WM_IsWindowValid(iVar2);
      if (iVar3 != 0) {
        for (iVar3 = WM_GetParent(iVar2); iVar3 != 0; iVar3 = WM_GetParent(iVar3)) {
          local_28 = 0x20;
          local_1c = (undefined1 *)&local_30;
          WM__SendMessage(iVar3,&local_28);
        }
      }
    }
  }
  GUI_Unlock();
  return puVar4;
}

// ===== 0001a1a8 GUI_SetFont

/* exact 1.00 from 0x08012460 */

undefined4 GUI_SetFont(int param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = *(undefined4 *)(*DAT_0001a1c4 + 0x1c);
  if (param_1 != 0) {
    *(int *)(*DAT_0001a1c4 + 0x1c) = param_1;
  }
  GUI_Unlock();
  return uVar1;
}

// ===== 0001a1c8 GUI_DispStringInRect

/* exact 1.00 from 0x080124ac */

void GUI_DispStringInRect(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 auStack_20 [8];
  
  iVar1 = 0;
  if (param_1 == 0) {
    return;
  }
  GUI_Lock();
  if ((param_2 != 0) && (iVar1 = LCD_SetClipRectEx(param_2), iVar1 != 0)) {
    GUI__IntersectRects(auStack_20,param_2,iVar1);
    LCD_SetClipRectEx(auStack_20);
  }
  GUI__DispStringInRect(param_1,param_2,param_3,0x7fff);
  LCD_SetClipRectEx(iVar1);
  GUI_Unlock();
  return;
}

// ===== 0001a220 GUI_SetColor

/* callgraph 1.00 from 0x08012480 */

void GUI_SetColor(undefined4 param_1)

{
  GUI_Lock();
  LCD_SetColor(param_1);
  GUI_Unlock();
  return;
}

// ===== 0001a236 GUI_SetBkColor

/* callgraph 1.00 from 0x08012496 */

void GUI_SetBkColor(undefined4 param_1)

{
  GUI_Lock();
  LCD_SetBkColor(param_1);
  GUI_Unlock();
  return;
}

// ===== 0001a6ec GUI_ClearRect

/* exact 1.00 from 0x080129b4 */

void GUI_ClearRect(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_24 [2];
  
  GUI_Lock();
  iVar1 = *(int *)(*DAT_0001a744 + 0x4c);
  iVar3 = *(int *)(*DAT_0001a744 + 0x50);
  iVar2 = WM__InitIVRSearch(0);
  if (iVar2 != 0) {
    do {
      local_24[0] = 0;
      GUI__DrawLine(param_1 + iVar1,param_2 + iVar3,param_3 + iVar1,param_4 + iVar3,local_24);
      iVar2 = WM__GetNextIVR();
    } while (iVar2 != 0);
  }
  GUI_Unlock();
  return;
}

// ===== 0001b122 GUI_GetFontSizeY

/* exact 1.00 from 0x080135ea */

undefined4 GUI_GetFontSizeY(void)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = GUI__GetFontSizeY();
  GUI_Unlock();
  return uVar1;
}

// ===== 0001b136 GUI_GetBkColor

/* fuzzy 1.00 from 0x08013612 */

undefined4 GUI_GetBkColor(void)

{
  undefined4 uVar1;
  
  GUI_Lock();
  LCD_GetBkColor();
  uVar1 = LCD_Index2Color();
  GUI_Unlock();
  return uVar1;
}

// ===== 0001b166 GUI_GetStringDistX

/* exact 1.00 from 0x080135fe */

void GUI_GetStringDistX(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = GUI__GetNumChars();
  GUI__GetLineDistX(param_1,uVar1);
  return;
}

// ===== 0001b1a8 GUI_GotoXY

/* exact 1.00 from 0x08013688 */

undefined4 GUI_GotoXY(undefined2 param_1,undefined2 param_2)

{
  int iVar1;
  
  GUI_Lock();
  iVar1 = *DAT_0001b1c4;
  *(undefined2 *)(iVar1 + 0x22) = param_1;
  *(undefined2 *)(iVar1 + 0x24) = param_2;
  GUI_Unlock();
  return 0;
}

// ===== 0001b1c8 GUI_GetActiveWindow

/* fuzzy 1.00 from 0x080136a8 */

undefined4 GUI_GetActiveWindow(void)

{
  return *(undefined4 *)(*DAT_0001b1d0 + 0x48);
}

// ===== 0001b1d4 GUI_GetDispPosX

/* exact 1.00 from 0x080136b4 */

int GUI_GetDispPosX(void)

{
  short sVar1;
  
  GUI_Lock();
  sVar1 = *(short *)(*DAT_0001b1ec + 0x22);
  GUI_Unlock();
  return (int)sVar1;
}

// ===== 0001b1f0 GUI_GetDispPosY

/* exact 1.00 from 0x080136d0 */

int GUI_GetDispPosY(void)

{
  short sVar1;
  
  GUI_Lock();
  sVar1 = *(short *)(*DAT_0001b208 + 0x24);
  GUI_Unlock();
  return (int)sVar1;
}

// ===== 0001b20c GUI_GetYDistOfFont

/* exact 1.00 from 0x080136ec */

undefined1 GUI_GetYDistOfFont(void)

{
  undefined1 uVar1;
  
  GUI_Lock();
  uVar1 = *(undefined1 *)(*(int *)(*DAT_0001b224 + 0x1c) + 0x19);
  GUI_Unlock();
  return uVar1;
}

// ===== 0001b228 WM_GetWindowOrgY

/* exact 1.00 from 0x08013708 */

int WM_GetWindowOrgY(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != 0) {
    GUI_Lock();
    iVar1 = WM_H2P(param_1);
    iVar1 = (int)*(short *)(iVar1 + 2);
    GUI_Unlock();
  }
  return iVar1;
}

// ===== 0001b248 WM_GetWindowOrgX

/* exact 1.00 from 0x08013728 */

int WM_GetWindowOrgX(int param_1)

{
  short *psVar1;
  int iVar2;
  
  iVar2 = 0;
  if (param_1 != 0) {
    GUI_Lock();
    psVar1 = (short *)WM_H2P(param_1);
    iVar2 = (int)*psVar1;
    GUI_Unlock();
  }
  return iVar2;
}

// ===== 0001b268 GUI_DrawBitmapEx

/* exact 1.00 from 0x08013748 */

undefined4
GUI_DrawBitmapEx(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5,undefined4 param_6,int param_7)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_7 != 0) {
    GUI_Lock();
    uVar1 = GUI_MEMDEV_CreateEx(param_1,param_2,param_3,param_4,param_5,param_6,param_7);
    GUI_Unlock();
  }
  return uVar1;
}

// ===== 0001b2a4 GUI_MEMDEV_Select

/* exact 1.00 from 0x08013784 */

int GUI_MEMDEV_Select(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 *local_18;
  
  local_18 = param_4;
  GUI_Lock();
  piVar1 = DAT_0001b2f4;
  iVar2 = *(int *)(*DAT_0001b2f4 + 0x98);
  if (param_1 == 0) {
    GUI_SelectLCD();
  }
  else {
    if (iVar2 != 0) {
      GUI_SelectLCD();
    }
    GUI_MEMDEV__Begin();
    local_18 = (undefined4 *)GUI_ALLOC_LockH(param_1);
    *(int *)(*piVar1 + 0x98) = param_1;
    GUI_DEVICE_Link(*local_18);
    GUI_ALLOC_UnlockH(&local_18);
    LCD_UpdateColorIndices();
    GUI_DEVICE_Select();
  }
  GUI_Unlock();
  return iVar2;
}

// ===== 0001b2f8 GUI_FillRect

/* exact 1.00 from 0x080137d8 */

void GUI_FillRect(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  GUI_Lock();
  iVar1 = *(int *)(*DAT_0001b34c + 0x4c);
  iVar2 = *(int *)(*DAT_0001b34c + 0x50);
  param_1 = param_1 + iVar1;
  param_3 = param_3 + iVar1;
  param_2 = param_2 + iVar2;
  param_4 = param_4 + iVar2;
  local_20 = (undefined2)param_1;
  local_1c = (undefined2)param_3;
  local_1e = (undefined2)param_2;
  local_1a = (undefined2)param_4;
  iVar1 = WM__InitIVRSearch(&local_20);
  while (iVar1 != 0) {
    LCD_FillRect(param_1,param_2,param_3,param_4);
    iVar1 = WM__GetNextIVR();
  }
  GUI_Unlock();
  return;
}

// ===== 0001b350 GUI_DispString

/* exact 1.00 from 0x08013830 */

void GUI_DispString(char *param_1)

{
  undefined2 uVar1;
  int *piVar2;
  byte bVar3;
  short sVar4;
  short sVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short sStack_30;
  short sStack_2e;
  short sStack_2c;
  short sStack_2a;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  GUI_Lock();
  sVar4 = GUI_GetYDistOfFont();
  piVar2 = DAT_0001b458;
  uVar1 = *(undefined2 *)(*DAT_0001b458 + 0x22);
  sVar5 = GUI__GetBaseline();
  *(short *)(*piVar2 + 0x24) = *(short *)(*piVar2 + 0x24) - sVar5;
  if (*param_1 != '\0') {
    do {
      uVar6 = GUI__GetLineNumChars(param_1,0x7fff);
      iVar7 = GUI__GetLineDistX(param_1,uVar6);
      iVar9 = *piVar2;
      bVar3 = *(byte *)(iVar9 + 0x2c) & 3;
      iVar8 = iVar7;
      if (bVar3 != 1) {
        if (bVar3 == 2) {
          iVar8 = iVar7 / 2;
        }
        else {
          iVar8 = 0;
        }
      }
      sStack_30 = *(short *)(iVar9 + 0x22) - (short)iVar8;
      *(short *)(iVar9 + 0x22) = sStack_30;
      sStack_2c = sStack_30 + (short)iVar7 + -1;
      sStack_2e = *(short *)(iVar9 + 0x24);
      sStack_2a = sStack_2e + sVar4 + -1;
      GUI__DispLine(param_1,uVar6,&sStack_30);
      *(short *)(*piVar2 + 0x24) = sStack_2e;
      iVar8 = GUI__AdvanceChars(param_1,uVar6);
      param_1 = param_1 + iVar8;
      if (*param_1 == '\n' || *param_1 == '\r') {
        iVar8 = *piVar2;
        bVar3 = *(byte *)(iVar8 + 0x2c) & 3;
        if (bVar3 == 1 || bVar3 == 2) {
          *(undefined2 *)(iVar8 + 0x22) = uVar1;
        }
        else {
          *(undefined2 *)(iVar8 + 0x22) = *(undefined2 *)(iVar8 + 0x20);
        }
        if (*param_1 == '\n') {
          *(short *)(iVar8 + 0x24) = *(short *)(iVar8 + 0x24) + sVar4;
        }
      }
      else {
        *(short *)(*piVar2 + 0x22) = sStack_30 + (short)iVar7;
      }
    } while ((*param_1 != '\0') && (param_1 = param_1 + 1, *param_1 != '\0'));
  }
  iVar8 = *piVar2;
  *(short *)(iVar8 + 0x24) = *(short *)(iVar8 + 0x24) + sVar5;
  *(ushort *)(iVar8 + 0x2c) = *(ushort *)(iVar8 + 0x2c) & 0xfffc;
  GUI_Unlock();
  return;
}

// ===== 0001b356 GUI_DispString_body

/* exact 1.00 from 0x08013836 */

void GUI_DispString_body(char *param_1)

{
  undefined2 uVar1;
  int *piVar2;
  byte bVar3;
  short sVar4;
  short sVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  
  GUI_Lock();
  sVar4 = GUI_GetYDistOfFont();
  piVar2 = DAT_0001b458;
  uVar1 = *(undefined2 *)(*DAT_0001b458 + 0x22);
  sVar5 = GUI__GetBaseline();
  *(short *)(*piVar2 + 0x24) = *(short *)(*piVar2 + 0x24) - sVar5;
  if (*param_1 != '\0') {
    do {
      uVar6 = GUI__GetLineNumChars(param_1,0x7fff);
      iVar7 = GUI__GetLineDistX(param_1,uVar6);
      iVar9 = *piVar2;
      bVar3 = *(byte *)(iVar9 + 0x2c) & 3;
      iVar8 = iVar7;
      if (bVar3 != 1) {
        if (bVar3 == 2) {
          iVar8 = iVar7 / 2;
        }
        else {
          iVar8 = 0;
        }
      }
      local_30 = *(short *)(iVar9 + 0x22) - (short)iVar8;
      *(short *)(iVar9 + 0x22) = local_30;
      local_2c = local_30 + (short)iVar7 + -1;
      local_2e = *(short *)(iVar9 + 0x24);
      local_2a = local_2e + sVar4 + -1;
      GUI__DispLine(param_1,uVar6,&local_30);
      *(short *)(*piVar2 + 0x24) = local_2e;
      iVar8 = GUI__AdvanceChars(param_1,uVar6);
      param_1 = param_1 + iVar8;
      if (*param_1 == '\n' || *param_1 == '\r') {
        iVar8 = *piVar2;
        bVar3 = *(byte *)(iVar8 + 0x2c) & 3;
        if (bVar3 == 1 || bVar3 == 2) {
          *(undefined2 *)(iVar8 + 0x22) = uVar1;
        }
        else {
          *(undefined2 *)(iVar8 + 0x22) = *(undefined2 *)(iVar8 + 0x20);
        }
        if (*param_1 == '\n') {
          *(short *)(iVar8 + 0x24) = *(short *)(iVar8 + 0x24) + sVar4;
        }
      }
      else {
        *(short *)(*piVar2 + 0x22) = local_30 + (short)iVar7;
      }
    } while ((*param_1 != '\0') && (param_1 = param_1 + 1, *param_1 != '\0'));
  }
  iVar8 = *piVar2;
  *(short *)(iVar8 + 0x24) = *(short *)(iVar8 + 0x24) + sVar5;
  *(ushort *)(iVar8 + 0x2c) = *(ushort *)(iVar8 + 0x2c) & 0xfffc;
  GUI_Unlock();
  return;
}

// ===== 0001b45c GUI_MEMDEV_CopyToLCDAt

/* exact 1.00 from 0x0801393c */

void GUI_MEMDEV_CopyToLCDAt(int param_1,int param_2,int param_3)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int *piStack_38;
  undefined4 *puStack_34;
  short sStack_30;
  short sStack_2e;
  short sStack_2c;
  short sStack_2a;
  
  if (param_1 == 0) {
    return;
  }
  GUI_Lock();
  uVar2 = GUI_GetLayerDevice(0);
  piVar1 = DAT_0001b548;
  iVar5 = *(int *)(*DAT_0001b548 + 0x98);
  piStack_38 = (int *)GUI_ALLOC_LockH(param_1);
  uVar3 = GUI_SelectLayer(*(undefined4 *)(*piStack_38 + 0x18));
  if (param_2 == -0xfff) {
    param_2 = (int)(short)piStack_38[1];
    param_3 = (int)*(short *)((int)piStack_38 + 6);
  }
  sStack_30 = (short)param_2;
  sStack_2c = (short)piStack_38[2] + sStack_30 + -1;
  sStack_2e = (short)param_3;
  sStack_2a = *(short *)((int)piStack_38 + 10) + sStack_2e + -1;
  GUI__SetMemdevDirty();
  GUI_ALLOC_UnlockH(&piStack_38);
  iVar4 = WM__InitIVRSearch(&sStack_30);
  while (iVar4 != 0) {
    GUI_MEMDEV_WriteAt(param_1,param_2,param_3);
    iVar4 = WM__GetNextIVR();
  }
  GUI_SelectLayer(uVar3);
  GUI_Lock();
  if (iVar5 == 0) {
    GUI_SelectLCD();
  }
  else {
    if (*(int *)(*piVar1 + 0x98) != 0) {
      GUI_SelectLCD();
    }
    GUI_MEMDEV__Begin();
    puStack_34 = (undefined4 *)GUI_ALLOC_LockH(iVar5);
    *(int *)(*piVar1 + 0x98) = iVar5;
    GUI_DEVICE_Link(*puStack_34);
    GUI_ALLOC_UnlockH(&puStack_34);
    LCD_UpdateColorIndices();
    GUI_DEVICE_Select();
  }
  GUI_Unlock();
  GUI_GetLayerDevice(uVar2);
  GUI_Unlock();
  return;
}

// ===== 0001b462 GUI_MEMDEV_CopyToLCDAt_body

/* exact 1.00 from 0x08013942 */

void GUI_MEMDEV_CopyToLCDAt_body(undefined4 param_1,int param_2,int param_3)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int *local_38;
  undefined4 *local_34;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  
  GUI_Lock();
  uVar2 = GUI_GetLayerDevice(0);
  piVar1 = DAT_0001b548;
  iVar5 = *(int *)(*DAT_0001b548 + 0x98);
  local_38 = (int *)GUI_ALLOC_LockH(param_1);
  uVar3 = GUI_SelectLayer(*(undefined4 *)(*local_38 + 0x18));
  if (param_2 == -0xfff) {
    param_2 = (int)(short)local_38[1];
    param_3 = (int)*(short *)((int)local_38 + 6);
  }
  local_30 = (short)param_2;
  local_2c = (short)local_38[2] + local_30 + -1;
  local_2e = (short)param_3;
  local_2a = *(short *)((int)local_38 + 10) + local_2e + -1;
  GUI__SetMemdevDirty();
  GUI_ALLOC_UnlockH(&local_38);
  iVar4 = WM__InitIVRSearch(&local_30);
  while (iVar4 != 0) {
    GUI_MEMDEV_WriteAt(param_1,param_2,param_3);
    iVar4 = WM__GetNextIVR();
  }
  GUI_SelectLayer(uVar3);
  GUI_Lock();
  if (iVar5 == 0) {
    GUI_SelectLCD();
  }
  else {
    if (*(int *)(*piVar1 + 0x98) != 0) {
      GUI_SelectLCD();
    }
    GUI_MEMDEV__Begin();
    local_34 = (undefined4 *)GUI_ALLOC_LockH(iVar5);
    *(int *)(*piVar1 + 0x98) = iVar5;
    GUI_DEVICE_Link(*local_34);
    GUI_ALLOC_UnlockH(&local_34);
    LCD_UpdateColorIndices();
    GUI_DEVICE_Select();
  }
  GUI_Unlock();
  GUI_GetLayerDevice(uVar2);
  GUI_Unlock();
  return;
}

// ===== 0001b54c GUI_MEMDEV_Delete

/* exact 1.00 from 0x08013a2c */

void GUI_MEMDEV_Delete(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 *puStack_10;
  
  if (param_1 == 0) {
    return;
  }
  puStack_10 = param_4;
  GUI_Lock();
  if (*(int *)(*DAT_0001b598 + 0x98) == param_1) {
    GUI_SelectLCD();
  }
  puStack_10 = (undefined4 *)GUI_ALLOC_LockH(param_1);
  if (puStack_10[5] != 0) {
    GUI_MEMDEV_Release();
  }
  GUI_DEVICE_LinkFree_thunk(*puStack_10);
  GUI_ALLOC_UnlockH(&puStack_10);
  GUI_ALLOC_Free(param_1);
  GUI_Unlock();
  return;
}

// ===== 0001b552 GUI_MEMDEV_Delete_body

/* exact 1.00 from 0x08013a32 */

void GUI_MEMDEV_Delete_body(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 *local_10;
  
  local_10 = param_4;
  GUI_Lock();
  if (*(int *)(*DAT_0001b598 + 0x98) == param_1) {
    GUI_SelectLCD();
  }
  local_10 = (undefined4 *)GUI_ALLOC_LockH(param_1);
  if (local_10[5] != 0) {
    GUI_MEMDEV_Release();
  }
  GUI_DEVICE_LinkFree_thunk(*local_10);
  GUI_ALLOC_UnlockH(&local_10);
  GUI_ALLOC_Free(param_1);
  GUI_Unlock();
  return;
}

// ===== 0001b59c GUI_DispStringInRectWrap

/* exact 1.00 from 0x08013a7c */

void GUI_DispStringInRectWrap(char *param_1,uint *param_2,uint param_3,uint param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  int iVar8;
  uint uStack_50;
  uint uStack_4c;
  uint uStack_48;
  undefined4 uStack_44;
  uint uStack_40;
  uint uStack_3c;
  char *pcStack_34;
  uint *puStack_30;
  uint uStack_2c;
  uint uStack_28;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  pcStack_34 = param_1;
  puStack_30 = param_2;
  uStack_2c = param_3;
  uStack_28 = param_4;
  GUI_Lock();
  uVar5 = *param_2;
  uVar6 = param_2[1];
  uStack_48 = ((int)(short)uVar6 - (int)(short)uVar5) + 1;
  iVar2 = GUI_GetYDistOfFont();
  if ((param_3 & 0xc) != 0) {
    uStack_4c = uStack_48;
    iVar8 = 0;
    uStack_50 = uStack_28;
    GUI_Lock();
    pcVar7 = param_1;
    while( true ) {
      iVar3 = GUI__DispStringAlign(pcVar7,uStack_4c,uStack_50);
      pcVar7 = pcVar7 + iVar3;
      if (iVar3 == 0) break;
      iVar8 = iVar8 + 1;
    }
    GUI_Unlock();
    uVar4 = param_3 & 0xc;
    if (uVar4 == 4 || uVar4 == 8) {
      iVar8 = (((int)uVar6 >> 0x10) - iVar8 * iVar2) + 1;
    }
    else {
      if (uVar4 != 0xc) goto LAB_0001b62c;
      iVar8 = ((int)uVar5 >> 0x10) +
              (((((int)uVar6 >> 0x10) - ((int)uVar5 >> 0x10)) - iVar8 * iVar2) + 1) / 2;
    }
    uVar5 = uVar5 & 0xffff | iVar8 << 0x10;
  }
LAB_0001b62c:
  iVar8 = LCD_SetClipRectEx(param_2);
  if (iVar8 != 0) {
    uStack_40 = uVar5;
    uStack_3c = uVar6;
    GUI__IntersectRects(&uStack_40,param_2,iVar8);
    LCD_SetClipRectEx(&uStack_40);
  }
  do {
    uStack_44 = GUI__DispCharsAlign(param_1,uStack_48,uStack_28);
    uVar6 = uVar6 & 0xffff | (iVar2 + -1 + ((int)uVar5 >> 0x10)) * 0x10000;
    uStack_50 = uVar5;
    uStack_4c = uVar6;
    iVar3 = GUI__GetLineDistX(param_1,uStack_44);
    uVar4 = param_3 & 3;
    if (uVar4 == 0) {
      sVar1 = (short)*param_2;
LAB_0001b696:
      uStack_50 = CONCAT22(uStack_50._2_2_,sVar1);
    }
    else if (uVar4 == 1) {
      uStack_50 = CONCAT22(uStack_50._2_2_,((short)param_2[1] - (short)iVar3) + 1);
    }
    else if (uVar4 == 2) {
      sVar1 = (short)*param_2 +
              (short)((((int)(short)param_2[1] - (int)(short)*param_2) - iVar3) / 2);
      goto LAB_0001b696;
    }
    GUI__DispLine(param_1,uStack_44,&uStack_50);
    iVar3 = GUI__DispStringAlign(param_1,uStack_48,uStack_28);
    param_1 = param_1 + iVar3;
    uVar5 = uVar5 & 0xffff | (iVar2 + ((int)uVar5 >> 0x10)) * 0x10000;
    if (*param_1 == '\0') {
      LCD_SetClipRectEx(iVar8);
      GUI_Unlock();
      return;
    }
  } while( true );
}

// ===== 0001b5a2 GUI_DispStringInRectWrap_body

/* exact 1.00 from 0x08013a82 */

void GUI_DispStringInRectWrap_body(char *param_1,uint *param_2,uint param_3,uint param_4)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  int iVar8;
  uint local_50;
  uint local_4c;
  uint local_48;
  undefined4 local_44;
  uint local_40;
  uint uStack_3c;
  char *pcStack_34;
  uint *puStack_30;
  uint uStack_2c;
  uint local_28;
  
  pcStack_34 = param_1;
  puStack_30 = param_2;
  uStack_2c = param_3;
  local_28 = param_4;
  GUI_Lock();
  uVar5 = *param_2;
  uVar6 = param_2[1];
  local_48 = ((int)(short)uVar6 - (int)(short)uVar5) + 1;
  iVar2 = GUI_GetYDistOfFont();
  if ((param_3 & 0xc) != 0) {
    local_4c = local_48;
    iVar8 = 0;
    local_50 = local_28;
    GUI_Lock();
    pcVar7 = param_1;
    while( true ) {
      iVar3 = GUI__DispStringAlign(pcVar7,local_4c,local_50);
      pcVar7 = pcVar7 + iVar3;
      if (iVar3 == 0) break;
      iVar8 = iVar8 + 1;
    }
    GUI_Unlock();
    uVar4 = param_3 & 0xc;
    if (uVar4 == 4 || uVar4 == 8) {
      iVar8 = (((int)uVar6 >> 0x10) - iVar8 * iVar2) + 1;
    }
    else {
      if (uVar4 != 0xc) goto LAB_0001b62c;
      iVar8 = ((int)uVar5 >> 0x10) +
              (((((int)uVar6 >> 0x10) - ((int)uVar5 >> 0x10)) - iVar8 * iVar2) + 1) / 2;
    }
    uVar5 = uVar5 & 0xffff | iVar8 << 0x10;
  }
LAB_0001b62c:
  iVar8 = LCD_SetClipRectEx(param_2);
  if (iVar8 != 0) {
    local_40 = uVar5;
    uStack_3c = uVar6;
    GUI__IntersectRects(&local_40,param_2,iVar8);
    LCD_SetClipRectEx(&local_40);
  }
  do {
    local_44 = GUI__DispCharsAlign(param_1,local_48,local_28);
    uVar6 = uVar6 & 0xffff | (iVar2 + -1 + ((int)uVar5 >> 0x10)) * 0x10000;
    local_50 = uVar5;
    local_4c = uVar6;
    iVar3 = GUI__GetLineDistX(param_1,local_44);
    uVar4 = param_3 & 3;
    if (uVar4 == 0) {
      sVar1 = (short)*param_2;
LAB_0001b696:
      local_50 = CONCAT22(local_50._2_2_,sVar1);
    }
    else if (uVar4 == 1) {
      local_50 = CONCAT22(local_50._2_2_,((short)param_2[1] - (short)iVar3) + 1);
    }
    else if (uVar4 == 2) {
      sVar1 = (short)*param_2 +
              (short)((((int)(short)param_2[1] - (int)(short)*param_2) - iVar3) / 2);
      goto LAB_0001b696;
    }
    GUI__DispLine(param_1,local_44,&local_50);
    iVar3 = GUI__DispStringAlign(param_1,local_48,local_28);
    param_1 = param_1 + iVar3;
    uVar5 = uVar5 & 0xffff | (iVar2 + ((int)uVar5 >> 0x10)) * 0x10000;
    if (*param_1 == '\0') {
      LCD_SetClipRectEx(iVar8);
      GUI_Unlock();
      return;
    }
  } while( true );
}

// ===== 0001b6da GUI_GetColor

/* callgraph 1.00 from 0x08013bba */

undefined4 GUI_GetColor(void)

{
  undefined4 uVar1;
  
  GUI_Lock();
  LCD_GetColor();
  uVar1 = LCD_Index2Color();
  GUI_Unlock();
  return uVar1;
}

// ===== 0001b6f2 GUI_FillRectEx

/* exact 1.00 from 0x08013bd2 */

void GUI_FillRectEx(short *param_1)

{
  GUI_FillRect((int)*param_1,(int)param_1[1],(int)param_1[2],(int)param_1[3]);
  return;
}

// ===== 0001b718 GUI_DrawBitmap

/* exact 1.00 from 0x08013c14 */

void GUI_DrawBitmap(short *param_1,int param_2,int param_3)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  
  GUI_Lock();
  piVar1 = DAT_0001b804;
  param_2 = param_2 + *(int *)(*DAT_0001b804 + 0x4c);
  param_3 = param_3 + *(int *)(*DAT_0001b804 + 0x50);
  local_30 = (short)param_2;
  local_2c = *param_1 + local_30 + -1;
  local_2e = (short)param_3;
  local_2a = param_1[1] + local_2e + -1;
  iVar3 = WM__InitIVRSearch(&local_30);
  puVar2 = DAT_0001b808;
  while (iVar3 != 0) {
    iVar3 = *(int *)(param_1 + 6);
    uVar4 = GUI_GetLayerDevice(0);
    uVar5 = uVar4;
    if (iVar3 != 0) {
      uVar5 = (uint)*(byte *)(iVar3 + 4);
    }
    if (iVar3 != 0 && uVar5 != 0) {
      uVar5 = uVar4 | 2;
    }
    else {
      uVar5 = uVar4 & 0xfffffffd;
    }
    GUI_GetLayerDevice(uVar5);
    if (*(undefined4 **)(param_1 + 8) == (undefined4 *)0x0) {
      iVar3 = (*(code *)*puVar2)(*(undefined4 *)(param_1 + 6),param_1,
                                 *(undefined1 *)(*piVar1 + 0x11));
      if (iVar3 == 0) {
        if (param_1[3] == 1) {
          iVar3 = *(int *)(*piVar1 + 0x38);
        }
        else {
          iVar3 = 0;
        }
      }
      LCD_DrawBitmap(param_2,param_3,*param_1,param_1[1],1,1,param_1[3],param_1[2],
                     *(undefined4 *)(param_1 + 4),iVar3);
    }
    else {
      (*(code *)**(undefined4 **)(param_1 + 8))
                (param_2,param_3,*param_1,param_1[1],*(undefined4 *)(param_1 + 4),
                 *(undefined4 *)(param_1 + 6),1,1);
    }
    GUI_GetLayerDevice(uVar4);
    iVar3 = WM__GetNextIVR();
  }
  GUI_Unlock();
  return;
}

// ===== 0001b80c GUI_Lock

/* exact 1.00 from 0x08013d08 */

void GUI_Lock(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  piVar1 = DAT_0001b8b4;
  if (DAT_0001b8b4[3] != 0) {
    iVar2 = GUI_X_GetTaskId();
    if (iVar2 == piVar1[1]) goto LAB_0001b828;
  }
  GUI_X_Lock();
  iVar2 = GUI_X_GetTaskId();
  piVar1[1] = iVar2;
LAB_0001b828:
  iVar2 = piVar1[3];
  piVar1[3] = iVar2 + 1;
  if (iVar2 + 1 != 1) {
    return;
  }
  iVar2 = 0;
  if (0 < piVar1[2]) {
    do {
      iVar3 = GUI_X_GetTaskId();
      iVar5 = *(int *)(piVar1[4] + iVar2 * 0xb0);
      if (iVar5 == iVar3) goto LAB_0001b860;
      if (iVar5 == 0) {
        *(int *)(piVar1[4] + iVar2 * 0xb0) = iVar3;
        goto LAB_0001b860;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < piVar1[2]);
  }
  iVar2 = 0;
LAB_0001b860:
  if (iVar2 == *piVar1) {
    return;
  }
  if (-1 < *piVar1) {
    uVar4 = GUI_DEVICE__ExecAll();
    iVar3 = piVar1[4];
    *(undefined4 *)(iVar3 + *piVar1 * 0xb0 + 0xac) = uVar4;
    iVar3 = iVar3 + iVar2 * 0xb0;
    *DAT_0001b8b8 = iVar3 + 4;
    GUI_DEVICE_Delete(*(undefined4 *)(iVar3 + 0xac));
  }
  *piVar1 = iVar2;
  return;
}

// ===== 0001b8bc GUI_ALLOC_LockH

/* exact 1.00 from 0x08013db8 */

int GUI_ALLOC_LockH(int param_1)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = DAT_0001b8e4;
  *(int *)(DAT_0001b8e4 + 0x1c) = *(int *)(DAT_0001b8e4 + 0x1c) + 1;
  pcVar2 = (char *)(*(int *)(iVar1 + 0x34) + param_1 * 8);
  *pcVar2 = *pcVar2 + '\x01';
  if (param_1 == 0) {
    return 0;
  }
  return *(int *)(*(int *)(iVar1 + 0x34) + param_1 * 8 + 4) + 8;
}

// ===== 0001b8e8 GUI_TIMER_SetPeriod

/* exact 1.00 from 0x08013de4 */

void GUI_TIMER_SetPeriod(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iStack_10;
  
  if (param_1 == 0) {
    return;
  }
  iStack_10 = param_4;
  GUI_Lock();
  iStack_10 = GUI_ALLOC_LockH(param_1);
  *(undefined4 *)(iStack_10 + 0x18) = param_2;
  GUI_ALLOC_UnlockH(&iStack_10);
  GUI_Unlock();
  return;
}

// ===== 0001b8ee GUI_TIMER_SetPeriod_body

/* exact 1.00 from 0x08013dea */

void GUI_TIMER_SetPeriod_body(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int local_10;
  
  local_10 = param_4;
  GUI_Lock();
  local_10 = GUI_ALLOC_LockH(param_1);
  *(undefined4 *)(local_10 + 0x18) = param_2;
  GUI_ALLOC_UnlockH(&local_10);
  GUI_Unlock();
  return;
}

// ===== 0001b91c GUI_TIMER_Restart

/* exact 1.00 from 0x08013e1c */

void GUI_TIMER_Restart(int param_1)

{
  int iVar1;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  
  if (param_1 == 0) {
    return;
  }
  GUI_Lock();
  iStack_10 = GUI_ALLOC_LockH(param_1);
  iVar1 = xTaskGetTickCount();
  *(int *)(iStack_10 + 0x14) = iVar1 + *(int *)(iStack_10 + 0x18);
  GUI_ALLOC_UnlockH(&iStack_10);
  iStack_18 = GUI_ALLOC_LockH(param_1);
  iVar1 = *(int *)(DAT_0001b9a4 + 4);
  if (iVar1 == param_1) {
    *(undefined4 *)(DAT_0001b9a4 + 4) = *(undefined4 *)(iStack_18 + 4);
    GUI_ALLOC_UnlockH(&iStack_18);
  }
  else {
    while (iVar1 != 0) {
      iStack_14 = GUI_ALLOC_LockH(iVar1);
      iVar1 = *(int *)(iStack_14 + 4);
      if (iVar1 == param_1) {
        *(undefined4 *)(iStack_14 + 4) = *(undefined4 *)(iStack_18 + 4);
        GUI_ALLOC_UnlockH(&iStack_14);
        break;
      }
      GUI_ALLOC_UnlockH(&iStack_14);
    }
    GUI_ALLOC_UnlockH(&iStack_18);
  }
  GUI_TIMER__Insert(param_1);
  GUI_Unlock();
  return;
}

// ===== 0001b922 GUI_TIMER_Restart_body

/* exact 1.00 from 0x08013e22 */

void GUI_TIMER_Restart_body(int param_1)

{
  int iVar1;
  int local_18;
  int local_14;
  int local_10;
  
  GUI_Lock();
  local_10 = GUI_ALLOC_LockH(param_1);
  iVar1 = xTaskGetTickCount();
  *(int *)(local_10 + 0x14) = iVar1 + *(int *)(local_10 + 0x18);
  GUI_ALLOC_UnlockH(&local_10);
  local_18 = GUI_ALLOC_LockH(param_1);
  iVar1 = *(int *)(DAT_0001b9a4 + 4);
  if (iVar1 == param_1) {
    *(undefined4 *)(DAT_0001b9a4 + 4) = *(undefined4 *)(local_18 + 4);
    GUI_ALLOC_UnlockH(&local_18);
  }
  else {
    while (iVar1 != 0) {
      local_14 = GUI_ALLOC_LockH(iVar1);
      iVar1 = *(int *)(local_14 + 4);
      if (iVar1 == param_1) {
        *(undefined4 *)(local_14 + 4) = *(undefined4 *)(local_18 + 4);
        GUI_ALLOC_UnlockH(&local_14);
        break;
      }
      GUI_ALLOC_UnlockH(&local_14);
    }
    GUI_ALLOC_UnlockH(&local_18);
  }
  GUI_TIMER__Insert(param_1);
  GUI_Unlock();
  return;
}

// ===== 0001b9a8 GUI_ALLOC_UnlockH

/* exact 1.00 from 0x08013ea8 */

undefined4 GUI_ALLOC_UnlockH(int *param_1)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)(*(int *)(DAT_0001b9d4 + 0x34) + *(int *)(*param_1 + -8) * 8);
  if (1 < *pbVar1) {
    if (*(int *)(DAT_0001b9d4 + 0x1c) != 0) {
      *(int *)(DAT_0001b9d4 + 0x1c) = *(int *)(DAT_0001b9d4 + 0x1c) + -1;
    }
  }
  *pbVar1 = *pbVar1 - 1;
  *param_1 = 0;
  return 0;
}

// ===== 0001b9d8 GUI_Unlock

/* exact 1.00 from 0x08013ed8 */

void GUI_Unlock(void)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_0001b9e8 + 0xc) + -1;
  *(int *)(DAT_0001b9e8 + 0xc) = iVar1;
  if (iVar1 == 0) {
    return;
  }
  return;
}

// ===== 0001b9ec WM_GetDesktopWindow

/* exact 1.00 from 0x08013eec */

undefined4 WM_GetDesktopWindow(void)

{
  return *(undefined4 *)(DAT_0001ba00 + (uint)*(byte *)(*DAT_0001b9fc + 0x11) * 4);
}

// ===== 0001ba04 WM_GetFirstChild

/* exact 1.00 from 0x08013f04 */

undefined4 WM_GetFirstChild(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if (param_1 != 0) {
    GUI_Lock();
    iVar1 = WM_H2P(param_1);
    uVar2 = *(undefined4 *)(iVar1 + 0x1c);
    GUI_Unlock();
  }
  return uVar2;
}

// ===== 0002094c WM_H2P

/* exact 1.00 from 0x08019a48 */

int WM_H2P(int param_1)

{
  if (param_1 == 0) {
    return 0;
  }
  return *(int *)(*(int *)(DAT_00020964 + 0x34) + param_1 * 8 + 4) + 8;
}

// ===== 00020968 WM__SendMessage

/* exact 1.00 from 0x08019a64 */

void WM__SendMessage(undefined4 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  code *pcVar3;
  
  piVar1 = DAT_000209a0;
  if (0x13 < *DAT_000209a0) {
    return;
  }
  iVar2 = WM_H2P(param_1);
  pcVar3 = *(code **)(iVar2 + 0x10);
  *(undefined4 *)(param_2 + 4) = param_1;
  if (pcVar3 == (code *)0x0) {
    WM_DefaultProc(param_2);
    return;
  }
  *piVar1 = *piVar1 + 1;
  (*pcVar3)(param_2);
  *piVar1 = *piVar1 + -1;
  return;
}

// ===== 000209a4 WM_DeleteWindowTimers

/* exact 1.00 from 0x08019aa0 */

void WM_DeleteWindowTimers(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_18;
  undefined4 *local_14;
  
  GUI_Lock();
  iVar1 = GUI_TIMER__GetFirst(&local_18);
  while (iVar1 != 0) {
    iVar2 = GUI_TIMER__HasFlag(iVar1,1);
    if ((local_18 == 0 || iVar2 == 0) ||
       (iVar3 = WM_H2P(local_18), iVar2 = local_18, *(int *)(iVar3 + 4) != param_1)) {
      iVar1 = GUI_TIMER__GetNext(iVar1,&local_18);
    }
    else {
      iVar1 = GUI_TIMER__GetNext(iVar1,&local_18);
      if (iVar2 != 0) {
        GUI_Lock();
        local_14 = (undefined4 *)GUI_ALLOC_LockH(iVar2);
        GUI_TIMER_Delete(*local_14);
        GUI_ALLOC_UnlockH(&local_14);
        GUI_ALLOC_Free(iVar2);
        GUI_Unlock();
      }
    }
  }
  GUI_Unlock();
  return;
}

// ===== 00020a1e WM_NotifyParent

/* exact 1.00 from 0x08019b1a */

void WM_NotifyParent(undefined4 param_1,undefined4 param_2)

{
  undefined4 local_18 [3];
  undefined4 local_c;
  
  local_18[0] = 0x26;
  local_c = param_2;
  WM_SendToParent(param_1,local_18);
  return;
}

// ===== 00020a32 WM_DeleteChildren

/* exact 1.00 from 0x08019b2e */

void WM_DeleteChildren(int param_1)

{
  do {
    WM_DeleteWindow(*(undefined4 *)(param_1 + 0x1c));
  } while (*(int *)(param_1 + 0x1c) != 0);
  return;
}

// ===== 00020a44 WM__InvalidateRectEx

/* callgraph 1.00 from 0x08019b40 */

void WM__InvalidateRectEx(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iStack_40;
  int aiStack_3c [3];
  undefined1 auStack_30 [16];
  undefined1 auStack_20 [8];
  
  if (param_2 == 0) {
    return;
  }
  iStack_40 = GUI_ALLOC_LockH(param_2);
  uVar3 = *(uint *)(iStack_40 + 0x28);
  if (((uVar3 & 2) != 0) && (iVar1 = GUI__IntersectRects(auStack_30,param_1,iStack_40), iVar1 != 0))
  {
    if ((uVar3 & 0x801) == 1) {
      WM__InvalidateRectEx
                (auStack_30,*(undefined4 *)(iStack_40 + 0x18),*(undefined4 *)(iStack_40 + 0x20),
                 param_4);
    }
    else {
      WM__InvalidateRect(param_2,auStack_30,param_4);
    }
    for (iVar1 = *(int *)(iStack_40 + 0x1c); (iVar1 != 0 && (iVar1 != param_3));
        iVar1 = *(int *)(iVar1 + 0x20)) {
      if (iVar1 != 0) {
        aiStack_3c[0] = GUI_ALLOC_LockH(iVar1);
        if (((*(byte *)(aiStack_3c[0] + 0x28) & 2) == 0) ||
           (iVar2 = GUI__IntersectRects(auStack_20,auStack_30,aiStack_3c[0]), iVar2 == 0)) {
          GUI_ALLOC_UnlockH(aiStack_3c);
        }
        else {
          GUI_ALLOC_UnlockH(aiStack_3c);
          WM__InvalidateRect(iVar1,auStack_20,param_4);
          for (iVar2 = WM_GetFirstChild(iVar1); iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x20)) {
            WM_InvalidateArea(iVar2,auStack_20,param_4);
            iVar2 = WM_H2P(iVar2);
          }
        }
      }
      iVar1 = WM_H2P(iVar1);
    }
  }
  GUI_ALLOC_UnlockH(&iStack_40);
  return;
}

// ===== 00020a4a WM__InvalidateRectEx_body

/* fuzzy 1.00 from 0x08019b46 */

void WM__InvalidateRectEx_body(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int local_40;
  int local_3c [3];
  undefined1 auStack_30 [16];
  undefined1 auStack_20 [8];
  
  local_40 = GUI_ALLOC_LockH(param_2);
  uVar3 = *(uint *)(local_40 + 0x28);
  if (((uVar3 & 2) != 0) && (iVar1 = GUI__IntersectRects(auStack_30,param_1,local_40), iVar1 != 0))
  {
    if ((uVar3 & 0x801) == 1) {
      WM__InvalidateRectEx
                (auStack_30,*(undefined4 *)(local_40 + 0x18),*(undefined4 *)(local_40 + 0x20),
                 param_4);
    }
    else {
      WM__InvalidateRect(param_2,auStack_30,param_4);
    }
    for (iVar1 = *(int *)(local_40 + 0x1c); (iVar1 != 0 && (iVar1 != param_3));
        iVar1 = *(int *)(iVar1 + 0x20)) {
      if (iVar1 != 0) {
        local_3c[0] = GUI_ALLOC_LockH(iVar1);
        if (((*(byte *)(local_3c[0] + 0x28) & 2) == 0) ||
           (iVar2 = GUI__IntersectRects(auStack_20,auStack_30,local_3c[0]), iVar2 == 0)) {
          GUI_ALLOC_UnlockH(local_3c);
        }
        else {
          GUI_ALLOC_UnlockH(local_3c);
          WM__InvalidateRect(iVar1,auStack_20,param_4);
          for (iVar2 = WM_GetFirstChild(iVar1); iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x20)) {
            WM_InvalidateArea(iVar2,auStack_20,param_4);
            iVar2 = WM_H2P(iVar2);
          }
        }
      }
      iVar1 = WM_H2P(iVar1);
    }
  }
  GUI_ALLOC_UnlockH(&local_40);
  return;
}

// ===== 00020b1c GUI_ALLOC_Free

/* exact 1.00 from 0x08019c1c */

void GUI_ALLOC_Free(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (param_1 == 0) {
    return;
  }
  GUI_Lock();
  iVar1 = DAT_00020b68;
  if (*(char *)(*(int *)(DAT_00020b68 + 0x34) + param_1 * 8) == '\x01') {
    iVar2 = param_1 * 8 + 4;
    GUI_ALLOC__FreeBlock(*(undefined4 *)(*(int *)(*(int *)(DAT_00020b68 + 0x34) + iVar2) + 4));
    *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + 1;
    *(undefined4 *)(*(int *)(iVar1 + 0x34) + iVar2) = *(undefined4 *)(iVar1 + 0x24);
    *(undefined1 *)(*(int *)(iVar1 + 0x34) + param_1 * 8) = 0;
    *(int *)(iVar1 + 0x24) = param_1;
  }
  GUI_Unlock();
  return;
}

// ===== 00020b22 GUI_ALLOC_Free_body

/* exact 1.00 from 0x08019c22 */

void GUI_ALLOC_Free_body(int param_1)

{
  int iVar1;
  int iVar2;
  
  GUI_Lock();
  iVar1 = DAT_00020b68;
  if (*(char *)(*(int *)(DAT_00020b68 + 0x34) + param_1 * 8) == '\x01') {
    iVar2 = param_1 * 8 + 4;
    GUI_ALLOC__FreeBlock(*(undefined4 *)(*(int *)(*(int *)(DAT_00020b68 + 0x34) + iVar2) + 4));
    *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + 1;
    *(undefined4 *)(*(int *)(iVar1 + 0x34) + iVar2) = *(undefined4 *)(iVar1 + 0x24);
    *(undefined1 *)(*(int *)(iVar1 + 0x34) + param_1 * 8) = 0;
    *(int *)(iVar1 + 0x24) = param_1;
  }
  GUI_Unlock();
  return;
}

// ===== 00020b6c WM_SelectWindow

/* exact 1.00 from 0x08019c6c */

undefined4 WM_SelectWindow(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  undefined4 uVar6;
  
  GUI_Lock();
  piVar1 = DAT_00020be0;
  uVar6 = *(undefined4 *)(*DAT_00020be0 + 0x48);
  if (param_1 == 0) {
    param_1 = *(int *)(DAT_00020be4 + 0x10);
  }
  *(int *)(*DAT_00020be0 + 0x48) = param_1;
  iVar4 = param_1;
  do {
    iVar2 = iVar4;
    iVar3 = WM_H2P();
    iVar4 = *(int *)(iVar3 + 0x18);
  } while (*(int *)(iVar3 + 0x18) != 0);
  iVar4 = 0;
  do {
    if (*(int *)(DAT_00020be8 + iVar4 * 4) == iVar2) {
LAB_00020bac:
      if (-1 < iVar4) {
        GUI_SelectLayer();
      }
      break;
    }
    if (*(int *)(DAT_00020be8 + iVar4 * 4 + 4) == iVar2) {
      iVar4 = iVar4 + 1;
      goto LAB_00020bac;
    }
    iVar4 = iVar4 + 2;
  } while (iVar4 < 0x10);
  GUI_DEVICE_Select();
  psVar5 = (short *)WM_H2P(param_1);
  iVar4 = *piVar1;
  *(int *)(iVar4 + 0x4c) = (int)*psVar5;
  *(int *)(iVar4 + 0x50) = (int)psVar5[1];
  GUI_Unlock();
  return uVar6;
}

// ===== 00020c98 WM_TimerRestartLocked

/* callgraph 1.00 from 0x08019da4 */

void WM_TimerRestartLocked(undefined4 param_1,undefined4 param_2)

{
  GUI_Lock();
  WM__SendMessageToCallback(param_1,param_2);
  GUI_Unlock();
  return;
}

// ===== 00020cb2 Rect_ToClient

/* exact 1.00 from 0x08019dbe */

void Rect_ToClient(short *param_1,undefined2 *param_2)

{
  param_2[1] = 0;
  *param_2 = 0;
  param_2[2] = param_1[2] - *param_1;
  param_2[3] = param_1[3] - param_1[1];
  return;
}

// ===== 000219ac GUI_Task

/* fuzzy 0.95 from 0x0800f3ae */

void GUI_Task(void)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  
  GUI_Init();
  Gui_SetDefaultTheme();
  Gui_RemoteInit();
  Gui_ShowScreen(1,0);
  pcVar4 = DAT_00021b4c;
  pcVar3 = DAT_00021b48;
  pcVar2 = DAT_00021b44;
  do {
    Gui_KeyScan();
    Gui_Step();
    cVar1 = *pcVar3;
    if (*pcVar4 == '\0') {
      if (cVar1 == '\n') {
        Gui_GoHome();
      }
      cVar1 = *pcVar3;
      if (*pcVar2 < '\x01') {
        if (cVar1 == '\b') {
          Gui_GoHome();
        }
      }
      else {
        if (cVar1 != '\b') {
          Gui_ShowScreen(8,0);
        }
        Gui_UpdateProgress();
      }
    }
    else if (cVar1 != '\n') {
      Gui_ShowScreen(10,0);
    }
    Gui_Draw();
    GUI_Exec1();
    vTaskDelay(2);
    Settings_SaveIfDirty();
  } while( true );
}

// ===== 00021ba8 WM_GetClientRectEx

/* exact 1.00 from 0x0801a8bc */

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

// ===== 00021bb0 WM_GetClientRectEx_body

/* exact 1.00 from 0x0801a8c4 */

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

// ===== 00021bc8 WM_SendToParent

/* exact 1.00 from 0x0801a8dc */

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

// ===== 00021bce WM_SendToParent_body

/* exact 1.00 from 0x0801a8e2 */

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

// ===== 00021bf0 WM_InvalidateRect

/* callgraph 1.00 from 0x0801a904 */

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
        if ((*(int *)(iStack_2c + 0x24) != 0) && (*(int *)(DAT_00021ccc + 0x2c) != param_1)) {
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

// ===== 00021bf6 WM_InvalidateRect_body

/* fuzzy 1.00 from 0x0801a90a */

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
        if ((*(int *)(local_2c + 0x24) != 0) && (*(int *)(DAT_00021ccc + 0x2c) != param_1)) {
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

// ===== 00021cd0 WM_CreateWindowAsChild

/* exact 1.00 from 0x0801a9e4 */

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
  iVar1 = DAT_00021e18;
  param_6 = param_6 | *(uint *)(DAT_00021e18 + 0x18);
  if (param_5 == 0) {
    if (*(short *)(DAT_00021e18 + 2) == 0) goto LAB_00021d46;
    param_5 = *(int *)(DAT_00021e20 + (uint)*(byte *)(*DAT_00021e1c + 0x11) * 4);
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
LAB_00021d46:
  iVar2 = GUI_ALLOC_AllocZero(param_8 + 0x2c);
  if (iVar2 != 0) {
    *(short *)(iVar1 + 2) = *(short *)(iVar1 + 2) + 1;
    local_50 = (short *)GUI_ALLOC_LockH(iVar2);
    *local_50 = param_1;
    local_50[1] = param_2;
    local_50[2] = param_1 + (short)param_3 + -1;
    local_50[3] = param_2 + (short)param_4 + -1;
    *(undefined4 *)(local_50 + 8) = param_7;
    *(uint *)(local_50 + 0x14) = *(uint *)(local_50 + 0x14) | DAT_00021e24 & param_6;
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

// ===== 00021e28 GUI_ALLOC_AllocZero

/* exact 1.00 from 0x0801ab3c */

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

// ===== 00021e60 GUI_TIMER_Create

/* exact 1.00 from 0x0801ab74 */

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
    *DAT_00021ef0 = DAT_00021eec;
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
    piVar1 = DAT_00021ef4;
    if (DAT_00021ef4[2] == 0) {
      DAT_00021ef4[2] = 1;
      piVar1[3] = DAT_00021ef8;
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

// ===== 00021efc WM_GetParent

/* exact 1.00 from 0x0801ac10 */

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

// ===== 00021f16 WM_IsWindowValid

/* callgraph 1.00 from 0x0801ac2a */

undefined4 WM_IsWindowValid(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = WM__IsWindow(param_1);
  GUI_Unlock();
  return uVar1;
}

// ===== 00022628 GUI_X_IncTick

/* fuzzy 0.80 from 0x0801e57c */

undefined8 GUI_X_IncTick(void)

{
  undefined4 unaff_r7;
  
  vPortEnterCritical();
  *DAT_0002277c = 1;
  vPortExitCritical();
  return CONCAT44(unaff_r7,1);
}

// ===== 00022e24 LCD_SetClipRectEx

/* exact 1.00 from 0x0801c048 */

undefined4 LCD_SetClipRectEx(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = *(undefined4 *)(*DAT_00022e40 + 0x44);
  *(undefined4 *)(*DAT_00022e40 + 0x44) = param_1;
  WM__SetClipFromWindow();
  GUI_Unlock();
  return uVar1;
}

// ===== 00022e44 GUI__IntersectRects

/* exact 1.00 from 0x0801c068 */

bool GUI__IntersectRects(undefined2 *param_1,short *param_2,short *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  
  iVar3 = (int)*param_3;
  if ((int)*param_3 < (int)*param_2) {
    iVar3 = (int)*param_2;
  }
  *param_1 = (short)iVar3;
  iVar5 = (int)param_3[1];
  if ((int)param_3[1] < (int)param_2[1]) {
    iVar5 = (int)param_2[1];
  }
  param_1[1] = (short)iVar5;
  iVar4 = (int)param_3[2];
  if ((int)param_2[2] < (int)param_3[2]) {
    iVar4 = (int)param_2[2];
  }
  param_1[2] = (short)iVar4;
  iVar2 = (int)param_2[3];
  if ((int)param_3[3] <= (int)param_2[3]) {
    iVar2 = (int)param_3[3];
  }
  param_1[3] = (short)iVar2;
  bVar6 = SBORROW4(iVar4,iVar3);
  iVar1 = iVar4 - iVar3;
  if (iVar3 <= iVar4) {
    bVar6 = SBORROW4(iVar2,iVar5);
    iVar1 = iVar2 - iVar5;
  }
  return iVar1 < 0 == bVar6;
}

// ===== 00022e9c GUI__DispStringInRect

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x0801c0c0 */

void GUI__DispStringInRect(int param_1,undefined4 *param_2,uint param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 local_48;
  undefined4 uStack_44;
  short sStack_40;
  short sStack_3e;
  short sStack_3c;
  short sStack_3a;
  int local_34;
  undefined4 *puStack_30;
  uint uStack_2c;
  int iStack_28;
  
  local_34 = param_1;
  puStack_30 = param_2;
  uStack_2c = param_3;
  iStack_28 = param_4;
  iVar2 = GUI_GetYDistOfFont();
  iVar5 = local_34;
  iVar8 = 0;
  iVar6 = 0;
  if (param_2 == (undefined4 *)0x0) {
    WM_GetClientRectIfValid(&local_48);
  }
  else {
    local_48 = *param_2;
    uStack_44 = param_2[1];
  }
  if ((param_3 & 0xc) == 0) {
    iVar6 = (int)local_48._2_2_;
  }
  else {
    iVar9 = 0;
    iVar7 = param_4;
    do {
      if (iVar7 == 0) break;
      iVar9 = iVar9 + 1;
      iVar3 = GUI__GetLineNumChars(local_34,iVar7);
      iVar7 = iVar7 - iVar3;
      iVar3 = GUI__AdvanceChars(local_34,iVar3);
      local_34 = iVar3 + local_34;
      iVar3 = GUI__HandleEOLine(&local_34);
    } while (iVar3 == 0);
    uVar4 = param_3 & 0xc;
    if (uVar4 == 4 || uVar4 == 8) {
      iVar6 = ((int)uStack_44._2_2_ - iVar9 * iVar2) + 1;
    }
    else if (uVar4 == 0xc) {
      iVar6 = (int)local_48._2_2_ +
              ((((int)uStack_44._2_2_ - (int)local_48._2_2_) - iVar9 * iVar2) + 1) / 2;
    }
  }
  piVar1 = DAT_00022ff0;
  local_34 = iVar5;
  if (param_4 == 0) {
    return;
  }
  while( true ) {
    iVar5 = GUI__GetLineNumChars(local_34,param_4);
    param_4 = param_4 - iVar5;
    iVar9 = GUI__GetLineDistX(local_34,iVar5);
    uVar4 = param_3 & 3;
    if (uVar4 == 0) {
      iVar8 = (int)(short)local_48;
    }
    else if (uVar4 == 1) {
      iVar8 = ((short)uStack_44 - iVar9) + 1;
    }
    else if (uVar4 == 2) {
      iVar8 = (int)(short)local_48 + (((int)(short)uStack_44 - (int)(short)local_48) - iVar9) / 2;
    }
    iVar7 = *piVar1;
    sStack_40 = (short)iVar8;
    sStack_3c = (short)iVar9 + -1 + sStack_40;
    *(short *)(iVar7 + 0x22) = sStack_40;
    sStack_3e = (short)iVar6;
    *(short *)(iVar7 + 0x24) = sStack_3e;
    sStack_3a = sStack_3e + (short)iVar2 + -1;
    GUI__DispLine(local_34,iVar5,&sStack_40);
    iVar5 = GUI__AdvanceChars(local_34,iVar5);
    local_34 = iVar5 + local_34;
    iVar5 = GUI_GetYDistOfFont();
    iVar6 = iVar6 + iVar5;
    iVar5 = GUI__HandleEOLine(&local_34);
    if (iVar5 != 0) break;
    if (param_4 == 0) {
      return;
    }
  }
  return;
}

// ===== 00022ff4 LCD_SetColor

/* callgraph 0.70 from 0x0801c030 */

void LCD_SetColor(void)

{
                    /* WARNING: Could not recover jumptable at 0x00022ffa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)*DAT_00022ffc)();
  return;
}

// ===== 00023000 LCD_SetBkColor

/* callgraph 0.70 from 0x0801c03c */

void LCD_SetBkColor(void)

{
                    /* WARNING: Could not recover jumptable at 0x00023006. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_00023008 + 4))();
  return;
}

// ===== 0002307c WM__InitIVRSearch

/* exact 1.00 from 0x0801c638 */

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
  
  iVar2 = DAT_00023178;
  piVar1 = DAT_00023174;
  ppsVar5 = &psStack_30;
  iVar4 = *DAT_00023174;
  if (*(char *)(iVar4 + 0x54) == '\0') {
    WM__SetClipFromWindow();
    return 1;
  }
  iVar7 = *(int *)(DAT_00023178 + 0x14) + 1;
  *(int *)(DAT_00023178 + 0x14) = iVar7;
  if (1 < iVar7) {
    return 1;
  }
  psStack_30 = (short *)GUI_ALLOC_LockH(*(undefined4 *)(iVar4 + 0x48));
  pcVar3 = DAT_0002317c;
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
    iVar4 = DAT_00023180;
    if (iVar7 != 0) {
      *(undefined4 *)(DAT_00023180 + 0x100) = uStack_28;
      *(undefined4 *)(iVar4 + 0x104) = uStack_24;
      uVar6 = WM__GetNextIVR();
      return uVar6;
    }
  }
  *(int *)(iVar2 + 0x14) = *(int *)(iVar2 + 0x14) + -1;
  return 0;
}

// ===== 00023184 GUI__DrawLine

/* callgraph 0.99 from 0x0801c740 */

void GUI__DrawLine(int param_1,int param_2,int param_3,int param_4,undefined4 param_5)

{
  short sVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  bool bVar11;
  bool bVar12;
  undefined4 local_30;
  short sStack_2c;
  short sStack_2a;
  short sStack_28;
  short sStack_26;
  short sStack_24;
  short sStack_22;
  
  piVar2 = DAT_000233f4;
  if (*(byte *)(*DAT_000233f4 + 0x18) == 1) {
    local_30 = param_5;
    GUI__DrawLineEx(param_1,param_2);
    return;
  }
  iVar10 = param_1 - param_3;
  iVar9 = param_2 - param_4;
  if (iVar10 == 0 && iVar9 == 0) {
    return;
  }
  iVar7 = *(byte *)(*DAT_000233f4 + 0x18) - 1;
  bVar11 = iVar10 < 0;
  if (bVar11) {
    iVar10 = -iVar10;
  }
  bVar12 = iVar9 < 0;
  if (bVar12) {
    iVar9 = -iVar9;
  }
  iVar4 = iVar9;
  iVar3 = iVar10;
  if (iVar10 < iVar9) {
    iVar4 = iVar10;
    iVar3 = iVar9;
  }
  iVar3 = (iVar4 * 0x400 + iVar3 / 2) / iVar3;
  iVar4 = iVar3 >> 6;
  iVar3 = 0x10 - (iVar3 >> 2 & 0xfU);
  sVar1 = (short)iVar3;
  iVar8 = (int)*(short *)(DAT_000233f8 + iVar4 * 2) * (int)sVar1;
  if (iVar3 != 0x10) {
    iVar8 = (int)*(short *)(DAT_000233f8 + iVar4 * 2 + 2) * (int)(short)(0x10 - sVar1) + iVar8;
  }
  iVar4 = (int)(iVar8 + 8 + ((uint)(iVar8 + 8 >> 0x1f) >> 0x1c)) >> 4;
  if (iVar10 < iVar9) {
    iVar4 = 0x400 - iVar4;
  }
  if (bVar11) {
    iVar4 = 0x800 - iVar4;
  }
  if (bVar12) {
    iVar4 = 0x1000 - iVar4;
  }
  uVar5 = iVar4 + 0x800U & 0xfff;
  uVar6 = uVar5;
  if (0x800 < uVar5) {
    uVar6 = uVar5 - 0x800;
  }
  if (0x400 < (int)uVar6) {
    uVar6 = 0x800 - uVar6;
  }
  iVar10 = (int)uVar6 >> 6;
  iVar9 = -(uVar6 & 0x3f);
  iVar3 = iVar9 + 0x40;
  iVar8 = iVar3 * (uint)*(ushort *)(DAT_000233fc + iVar10 * 2);
  bVar11 = SBORROW4(iVar3,0x40);
  if (iVar3 != 0x40) {
    bVar11 = SBORROW4(iVar10,0x10);
    iVar9 = iVar10 + -0x10;
  }
  if (iVar9 < 0 != bVar11) {
    iVar8 = (uint)*(ushort *)(DAT_000233fc + iVar10 * 2 + 2) * (0x40 - iVar3) + iVar8;
  }
  uVar6 = iVar8 + 0x20U >> 6;
  if (0x800 < uVar5) {
    uVar6 = -uVar6;
  }
  iVar10 = uVar6 * iVar7;
  uVar5 = iVar4 + 0x400U & 0xfff;
  uVar6 = uVar5;
  if (0x800 < uVar5) {
    uVar6 = uVar5 - 0x800;
  }
  if (0x400 < (int)uVar6) {
    uVar6 = 0x800 - uVar6;
  }
  iVar3 = (int)uVar6 >> 6;
  iVar9 = -(uVar6 & 0x3f);
  iVar4 = iVar9 + 0x40;
  bVar11 = SBORROW4(iVar4,0x40);
  iVar8 = (uint)*(ushort *)(DAT_000233fc + iVar3 * 2) * iVar4;
  if (iVar4 != 0x40) {
    bVar11 = SBORROW4(iVar3,0x10);
    iVar9 = iVar3 + -0x10;
  }
  if (iVar9 < 0 != bVar11) {
    iVar8 = (uint)*(ushort *)(DAT_000233fc + iVar3 * 2 + 2) * (0x40 - iVar4) + iVar8;
  }
  uVar6 = iVar8 + 0x20U >> 6;
  if (0x800 < uVar5) {
    uVar6 = -uVar6;
  }
  iVar7 = uVar6 * iVar7;
  bVar11 = iVar10 < 0;
  if (bVar11) {
    iVar10 = -iVar10;
  }
  iVar10 = iVar10 + 0x200 >> 10;
  if (bVar11) {
    iVar10 = -iVar10;
  }
  if (iVar7 < 0) {
    iVar9 = -(0x200 - iVar7 >> 10);
  }
  else {
    iVar9 = iVar7 + 0x200 >> 10;
  }
  if (iVar10 < 1) {
    iVar7 = iVar10 - (iVar10 >> 0x1f);
    iVar10 = (iVar10 + -1) - (iVar10 + -1 >> 0x1f);
  }
  else {
    iVar7 = (iVar10 + 1) - (iVar10 + 1 >> 0x1f);
    iVar10 = iVar10 - (iVar10 >> 0x1f);
  }
  if (iVar9 < 1) {
    iVar4 = iVar9 - (iVar9 >> 0x1f);
  }
  else {
    iVar4 = (iVar9 + 1) - (iVar9 + 1 >> 0x1f);
  }
  if (iVar9 < 1) {
    iVar9 = (iVar9 + -1) - (iVar9 + -1 >> 0x1f);
  }
  else {
    iVar9 = iVar9 - (iVar9 >> 0x1f);
  }
  sStack_28 = (short)(iVar10 >> 1);
  sStack_2c = (short)param_1 - sStack_28;
  sStack_28 = (short)param_3 - sStack_28;
  sStack_24 = (short)(iVar7 >> 1) + (short)param_3;
  sStack_26 = (short)(iVar9 >> 1);
  sStack_2a = (short)param_2 - sStack_26;
  sStack_26 = (short)param_4 - sStack_26;
  sStack_22 = (short)(iVar4 >> 1) + (short)param_4;
  GUI_FillPolygon(&local_30,4,0);
  if (*(char *)(*piVar2 + 0x19) == '\0') {
    LCD_DrawPixel(param_1,param_2);
  }
  if (*(char *)(*piVar2 + 0x19) == '\0') {
    LCD_DrawPixel(param_3,param_4);
  }
  return;
}

// ===== 00023400 WM__GetNextIVR

/* exact 1.00 from 0x0801c9b8 */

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
  
  iVar4 = DAT_00023740;
  psVar3 = DAT_0002373c;
  piVar2 = DAT_00023738;
  if (*(char *)(*DAT_00023738 + 0x54) == '\0') {
    return 0;
  }
  iVar7 = *(int *)(DAT_0002373c + 10);
  if (iVar7 < 2) {
    iVar7 = *(int *)(DAT_0002373c + 8);
    *(int *)(DAT_0002373c + 8) = iVar7 + 1;
    uStack_44 = *(undefined4 *)(iVar4 + 0x10c);
    if (iVar7 + 1 == 0) {
      sVar6 = *psVar3;
      sVar5 = psVar3[1];
      goto LAB_0002347c;
    }
    uStack_48 = CONCAT22(psVar3[5],psVar3[6] + 1);
    if ((short)(psVar3[6] + 1) <= psVar3[2]) goto LAB_00023480;
    do {
      sVar6 = *psVar3;
      sVar5 = psVar3[7] + 1;
LAB_0002347c:
      uStack_48 = CONCAT22(sVar5,sVar6);
LAB_00023480:
      if (psVar3[3] < uStack_48._2_2_) goto LAB_00023730;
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
LAB_00023530:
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
            if (bVar1) goto LAB_00023530;
          }
        }
        iVar7 = WM__IsCovered(*(undefined4 *)(iStack_34 + 0x1c),&uStack_48,0);
      } while (iVar7 != 0);
      uStack_44 = CONCAT22(uStack_44._2_2_,psVar3[2]);
      if ((short)uStack_48 <= psVar3[2]) goto LAB_00023630;
      *(undefined4 *)(iVar4 + 0x108) = uStack_48;
      *(undefined4 *)(iVar4 + 0x10c) = uStack_44;
      GUI_ALLOC_UnlockH(&iStack_34);
    } while( true );
  }
LAB_00023428:
  *(int *)(psVar3 + 10) = iVar7 + -1;
  return 0;
LAB_00023630:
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
LAB_00023730:
  iVar7 = *(int *)(psVar3 + 10);
  goto LAB_00023428;
}

// ===== 00023784 GUI__GetFontSizeY

/* callgraph 0.90 from 0x0801ccfc */

int GUI__GetFontSizeY(void)

{
  return (int)(short)(ushort)*(byte *)(*(int *)(*DAT_00023794 + 0x1c) + 0x18) *
         (int)(short)(ushort)*(byte *)(*(int *)(*DAT_00023794 + 0x1c) + 0x1b);
}

// ===== 00023798 LCD_GetBkColor

/* exact 1.00 from 0x0801cda4 */

undefined4 LCD_GetBkColor(void)

{
  return **(undefined4 **)(*DAT_000237a4 + 0x38);
}

// ===== 000237a8 LCD_Index2Color

/* exact 1.00 from 0x0801cdb4 */

void LCD_Index2Color(void)

{
                    /* WARNING: Could not recover jumptable at 0x000237b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(*(int *)(DAT_000237c0 + (uint)*(byte *)(*DAT_000237bc + 0x11) * 4) + 0x10) +
              4))();
  return;
}

// ===== 000237c4 GUI__GetNumChars

/* exact 1.00 from 0x0801cd10 */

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

// ===== 000237e4 GUI__GetLineDistX

/* exact 1.00 from 0x0801cd30 */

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
  local_18 = (*(code *)*DAT_00023850)(param_1,&local_14);
  iVar4 = 0;
  if (local_18 != 0) {
    uVar5 = 0;
    puVar2 = *(undefined4 **)(*(int *)(*DAT_00023854 + 0x1c) + 0x14);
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

// ===== 00023858 GUI_MEMDEV_CreateEx

/* exact 1.00 from 0x0801cdd0 */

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
  
  piVar1 = DAT_0002395c;
  iVar8 = 0;
  local_34 = param_1;
  local_30 = param_2;
  iStack_2c = param_3;
  uStack_28 = param_4;
  iVar2 = GUI_DEVICE_Create(param_6,param_7,0,*(undefined1 *)(*DAT_0002395c + 0x11));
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

// ===== 00023960 GUI_SelectLCD

/* exact 1.00 from 0x0801ced8 */

void GUI_SelectLCD(void)

{
  GUI_Lock();
  GUI__SelectLCD();
  LCD_UpdateColorIndices();
  GUI__SetMemdevDirty();
  GUI_Unlock();
  return;
}

// ===== 0002397c GUI_MEMDEV__Begin

/* exact 1.00 from 0x0801cef8 */

void GUI_MEMDEV__Begin(void)

{
  *(undefined1 *)(*DAT_00023998 + 0x54) = 0;
  GUI_Lock();
  GUI_DEVICE_Select();
  GUI_Unlock();
  return;
}

// ===== 0002399c GUI_DEVICE_Link

/* exact 1.00 from 0x0801cf18 */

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
  piVar2 = *(int **)(DAT_00023a40 + param_3 * 4);
  if (piVar2 == (int *)0x0) {
    *(int **)(DAT_00023a40 + param_3 * 4) = param_1;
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
    *(int **)(DAT_00023a40 + param_3 * 4) = param_1;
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

// ===== 00023a44 LCD_UpdateColorIndices

/* exact 1.00 from 0x0801cfc0 */

void LCD_UpdateColorIndices(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  piVar1 = DAT_00023a64;
  LCD__SetColorIndex(*(undefined4 *)(*DAT_00023a64 + 0x30));
  LCD__SetColorIndexPtr();
  uVar2 = LCD__SetColorIndex(*(undefined4 *)(*piVar1 + 0x34));
  iVar3 = *DAT_00029e30;
  if ((*(byte *)(iVar3 + 0x10) & 4) == 0) {
    puVar4 = *(undefined4 **)(iVar3 + 0x38);
  }
  else {
    puVar4 = *(undefined4 **)(iVar3 + 0x3c);
  }
  *puVar4 = uVar2;
  return;
}

// ===== 00023a68 GUI_DEVICE_Select

/* exact 1.00 from 0x0801cfe4 */

void GUI_DEVICE_Select(void)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_00023a80 + (uint)*(byte *)(*DAT_00023a7c + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x00023a7a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x30))(iVar1,*DAT_00023a7c + 8);
  return;
}

// ===== 00023a84 LCD_FillRect

/* exact 1.00 from 0x0801d000 */

void LCD_FillRect(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = *DAT_00023ae8;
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
  iVar1 = *(int *)(DAT_00023aec + (uint)*(byte *)(iVar1 + 0x11) * 4);
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x10))(iVar1,param_1,param_2,param_3,param_4);
  return;
}

// ===== 00023af0 GUI__GetBaseline

/* exact 1.00 from 0x0801d06c */

uint GUI__GetBaseline(void)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  
  uVar3 = 0;
  GUI_Lock();
  iVar1 = *DAT_00023b28;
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

// ===== 00023b2c GUI__GetLineNumChars

/* exact 1.00 from 0x0801d0a8 */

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
    iVar2 = *(int *)(*(int *)(*DAT_00023b6c + 0x1c) + 0x14);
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

// ===== 00023b70 GUI__DispLine

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x0801d0ec */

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
  
  puVar3 = DAT_00023d08;
  piVar2 = DAT_00023d04;
  puVar1 = DAT_00023d00;
  if (*DAT_00023cfc == 0) {
    iVar4 = *DAT_00023d04;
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

// ===== 00023d0c GUI__AdvanceChars

/* exact 1.00 from 0x0801d288 */

int GUI__AdvanceChars(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = DAT_00023d34;
  iVar3 = 0;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    iVar2 = (**(code **)(*piVar1 + 4))(param_1);
    param_1 = param_1 + iVar2;
    iVar3 = iVar3 + iVar2;
  }
  return iVar3;
}

// ===== 00023d38 GUI_GetLayerDevice

/* callgraph 1.00 from 0x0801d2b4 */

undefined4 GUI_GetLayerDevice(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = LCD__CallDriver(param_1);
  GUI_Unlock();
  return uVar1;
}

// ===== 00023d50 GUI_SelectLayer

/* exact 1.00 from 0x0801d2cc */

undefined1 GUI_SelectLayer(uint param_1)

{
  undefined1 uVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = DAT_00023d80;
  uVar1 = *(undefined1 *)(*DAT_00023d80 + 0x11);
  GUI_Lock();
  if ((param_1 < 0x10) && (iVar3 = GUI_DEVICE__GetpDriver(param_1), iVar3 != 0)) {
    *(char *)(*piVar2 + 0x11) = (char)param_1;
    GUI_SelectLCD();
    *DAT_00023d84 = param_1;
  }
  GUI_Unlock();
  return uVar1;
}

// ===== 00023d88 GUI__SetMemdevDirty

/* exact 1.00 from 0x0801d304 */

void GUI__SetMemdevDirty(void)

{
  *(undefined1 *)(*DAT_00023d94 + 0x54) = 1;
  return;
}

// ===== 00023d98 GUI_MEMDEV_WriteAt

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* callgraph 1.00 from 0x0801d314 */

void GUI_MEMDEV_WriteAt(int param_1,int param_2,int param_3)

{
  short sVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  int iVar6;
  code *pcVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  int iVar11;
  int *piVar12;
  int *piVar13;
  undefined2 *puVar14;
  int iVar15;
  uint uVar16;
  int iVar17;
  code *pcVar18;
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
  iVar17 = *(int *)(iStack_44 + 0x14);
  GUI_ALLOC_UnlockH(&iStack_44);
  iVar6 = GUI_MEMDEV_GetBitsPerPixel(param_1);
  piVar12 = DAT_000241a4;
  if ((iVar6 < 9) || (iVar17 != 0)) {
    uStack_38 = *DAT_000241a8;
    uStack_34 = DAT_000241a8[1];
    iStack_54 = param_3;
    iStack_50 = param_2;
    piStack_4c = (int *)GUI_ALLOC_LockH(param_1);
    iVar6 = piStack_4c[5];
    piStack_60 = (int *)piStack_4c[3];
    iStack_58 = (int)(short)piStack_4c[2];
    uVar16 = piStack_4c[4];
    iStack_7c = (int)*(short *)((int)piStack_4c + 10);
    pcStack_64 = *(code **)(*(int *)(*piStack_4c + 0x10) + 4);
    uStack_3c = LCD_GetProp(*(undefined1 *)(*piVar12 + 0x11));
    pcVar7 = (code *)LCD_GetpPalConvTable(*(undefined1 *)(*piVar12 + 0x11));
    GUI_ALLOC_UnlockH(&piStack_4c);
    if (uVar16 < 9) {
      iStack_80 = 1;
    }
    else if (uVar16 < 0x11) {
      iStack_80 = 2;
    }
    else {
      iStack_80 = 4;
    }
    if (pcStack_64 == pcVar7) {
      GUI_MEMDEV_GetDataPtr(param_1);
      if (iVar6 != 0) {
        iStack_40 = GUI_ALLOC_LockH(iVar6);
        iVar6 = 0;
        if (0 < iStack_7c) {
          do {
            iStack_84 = 0;
            iVar17 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iVar6);
            if (iVar17 == iStack_58) {
              iVar11 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iVar6 + 1)
              ;
              iVar15 = iVar6;
              for (; iVar11 == iVar17;
                  iVar11 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))
                                     (iStack_40,&iStack_84,iVar11)) {
                iVar11 = iVar15 + 2;
                iVar15 = iVar15 + 1;
              }
              LCD_DrawBitmap(iStack_50,iStack_54 + iVar6,iStack_58,(iVar15 - iVar6) + 1);
              iVar6 = iVar15;
            }
            else if (uVar16 == 1) {
              if (iVar17 != 0) {
                iVar15 = iStack_54 + iVar6;
                do {
                  LCD_DrawBitmapLL(iStack_84 + iStack_50,iVar15,iVar17,1);
                  iStack_84 = iStack_84 + iVar17;
                  iVar17 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iVar6)
                  ;
                } while (iVar17 != 0);
              }
            }
            else if (iVar17 != 0) {
              iVar15 = iStack_54 + iVar6;
              do {
                LCD_DrawBitmap(iStack_84 + iStack_50,iVar15,iVar17,1);
                iStack_84 = iStack_84 + iVar17;
                iVar17 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iVar6);
              } while (iVar17 != 0);
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < iStack_7c);
        }
        GUI_ALLOC_UnlockH(&iStack_40);
        return;
      }
      iVar6 = iStack_50;
      param_3 = iStack_54;
      iVar17 = iStack_58;
      iVar15 = iStack_7c;
      goto LAB_00024294;
    }
    pcStack_30 = (code *)LCD_GetpColorConv(*(undefined1 *)(*piVar12 + 0x11));
    iStack_48 = GUI_ALLOC_AllocNoInit(iStack_58 << 2);
    if (iStack_48 == 0) {
      return;
    }
    puStack_88 = (undefined2 *)GUI_MEMDEV_GetDataPtr(param_1);
    if (iVar6 == 0) {
      LCD_DrawBitmap(iStack_50,iStack_54,iStack_58,iStack_7c);
    }
    else {
      iStack_40 = GUI_ALLOC_LockH(iVar6);
      iStack_74 = 0;
      if (0 < iStack_7c) {
        do {
          iStack_84 = 0;
          iVar6 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iStack_74);
          if (iVar6 == iStack_58) {
            puVar8 = (undefined4 *)GUI_ALLOC_LockH(iStack_48);
            pcVar18 = pcStack_30;
            uVar3 = uStack_3c;
            pcVar7 = pcStack_64;
            puVar10 = puVar8;
            puVar14 = puStack_88;
            iVar17 = iVar6;
            puStack_5c = puVar8;
            if (uVar16 < 9) {
              do {
                (*pcVar7)(*(undefined1 *)puVar14);
                uVar9 = (*pcVar18)();
                *puVar10 = uVar9;
                iVar17 = iVar17 + -1;
                puVar10 = puVar10 + 1;
                puVar14 = (undefined2 *)((int)puVar14 + 1);
              } while (iVar17 != 0);
            }
            else {
              do {
                (*pcVar7)(*puVar14);
                uVar9 = (*pcVar18)();
                *puVar10 = uVar9;
                iVar17 = iVar17 + -1;
                puVar10 = puVar10 + 1;
                puVar14 = puVar14 + 1;
              } while (iVar17 != 0);
            }
            if (uVar3 < 0x20) {
              GUI__CompactPixelIndices(puVar8,iVar6,uVar3);
            }
            LCD_DrawBitmap(iStack_50,iStack_74 + iStack_54,iStack_58,1);
            GUI_ALLOC_UnlockH(&puStack_5c);
          }
          else if (uVar16 == 1) {
            if (iVar6 != 0) {
              iVar17 = iStack_54 + iStack_74;
              do {
                LCD_DrawBitmapLL(iStack_84 + iStack_50,iVar17,iVar6,1);
                iStack_84 = iStack_84 + iVar6;
                iVar6 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))
                                  (iStack_40,&iStack_84,iStack_74);
              } while (iVar6 != 0);
            }
          }
          else if (iVar6 != 0) {
            iStack_2c = iStack_74 + iStack_54;
            do {
              puVar10 = (undefined4 *)GUI_ALLOC_LockH(iStack_48);
              pcVar18 = pcStack_30;
              uVar3 = uStack_3c;
              pcVar7 = pcStack_64;
              puStack_5c = puVar10;
              if (uVar16 < 9) {
                puVar8 = puVar10;
                puVar14 = (undefined2 *)(iStack_84 * iStack_80 + (int)puStack_88);
                iVar17 = iVar6;
                do {
                  (*pcVar7)(*(undefined1 *)puVar14);
                  uVar9 = (*pcVar18)();
                  *puVar8 = uVar9;
                  iVar17 = iVar17 + -1;
                  puVar8 = puVar8 + 1;
                  puVar14 = (undefined2 *)((int)puVar14 + 1);
                } while (iVar17 != 0);
              }
              else {
                puVar8 = puVar10;
                iVar17 = iVar6;
                puVar14 = (undefined2 *)(iStack_84 * iStack_80 + (int)puStack_88);
                do {
                  (*pcVar7)(*puVar14);
                  uVar9 = (*pcVar18)();
                  *puVar8 = uVar9;
                  iVar17 = iVar17 + -1;
                  puVar8 = puVar8 + 1;
                  puVar14 = puVar14 + 1;
                } while (iVar17 != 0);
              }
              if (uVar3 < 0x20) {
                GUI__CompactPixelIndices(puVar10,iVar6,uVar3);
              }
              LCD_DrawBitmap(iStack_50 + iStack_84,iStack_2c,iVar6,1);
              GUI_ALLOC_UnlockH(&puStack_5c);
              iStack_84 = iStack_84 + iVar6;
              iVar6 = (**(code **)(*(int *)(iStack_40 + 8) + 0x14))(iStack_40,&iStack_84,iStack_74);
            } while (iVar6 != 0);
          }
          puStack_88 = (undefined2 *)((int)piStack_60 + (int)puStack_88);
          iStack_74 = iStack_74 + 1;
        } while (iStack_74 < iStack_7c);
      }
      GUI_ALLOC_UnlockH(&iStack_40);
    }
    iVar6 = iStack_48;
  }
  else {
    iStack_78 = param_2;
    piStack_60 = (int *)GUI_ALLOC_LockH(param_1);
    sVar1 = (short)piStack_60[2];
    iVar17 = (int)sVar1;
    iVar15 = (int)*(short *)((int)piStack_60 + 10);
    puVar8 = *(undefined4 **)(*piStack_60 + 0x10);
    GUI_ALLOC_UnlockH(&piStack_60);
    pcVar18 = (code *)puVar8[1];
    puVar10 = *(undefined4 **)(*(int *)(DAT_000245b0 + (uint)*(byte *)(*piVar12 + 0x11) * 4) + 0x10)
    ;
    pcVar7 = (code *)*puVar10;
    uVar16 = LCD_GetProp();
    if (uVar16 < 9) {
      iVar11 = 1;
    }
    else if (uVar16 < 0x11) {
      iVar11 = 2;
    }
    else {
      iVar11 = 4;
    }
    if (puVar8 == puVar10) {
      iVar6 = iStack_78;
LAB_00024294:
      LCD_DrawBitmap(iVar6,param_3,iVar17,iVar15);
      return;
    }
    if (iVar6 == 0x20) {
      iStack_58 = GUI_ALLOC_AllocNoInit((int)(short)iVar11 * (int)sVar1);
      if (iStack_58 == 0) {
        return;
      }
      puStack_5c = (undefined4 *)GUI_ALLOC_LockH();
      piStack_60 = (int *)GUI_ALLOC_LockH(param_1);
      piVar12 = piStack_60 + 6;
      if (puVar10[4] == 0) {
        do {
          if (iVar11 == 1) {
            piVar13 = piVar12;
            iVar6 = iVar17;
            puVar10 = puStack_5c;
            do {
              piVar12 = piVar13 + 1;
              uVar4 = (*pcVar7)(*piVar13);
              *(undefined1 *)puVar10 = uVar4;
              iVar6 = iVar6 + -1;
              piVar13 = piVar12;
              puVar10 = (undefined4 *)((int)puVar10 + 1);
            } while (iVar6 != 0);
          }
          else if (iVar11 == 2) {
            piVar13 = piVar12;
            iVar6 = iVar17;
            puVar10 = puStack_5c;
            do {
              piVar12 = piVar13 + 1;
              uVar5 = (*pcVar7)(*piVar13);
              *(undefined2 *)puVar10 = uVar5;
              iVar6 = iVar6 + -1;
              piVar13 = piVar12;
              puVar10 = (undefined4 *)((int)puVar10 + 2);
            } while (iVar6 != 0);
          }
          else if (iVar11 == 4) {
            piVar13 = piVar12;
            iVar6 = iVar17;
            puVar10 = puStack_5c;
            do {
              piVar12 = piVar13 + 1;
              uVar9 = (*pcVar7)(*piVar13);
              *puVar10 = uVar9;
              iVar6 = iVar6 + -1;
              piVar13 = piVar12;
              puVar10 = puVar10 + 1;
            } while (iVar6 != 0);
          }
          LCD_DrawBitmap(iStack_78,param_3,iVar17,1);
          iVar15 = iVar15 + -1;
          param_3 = param_3 + 1;
        } while (iVar15 != 0);
      }
      else {
        do {
          if (iVar11 == 1) {
            (*(code *)puVar10[4])(piVar12,puStack_5c,iVar17,1);
            piVar12 = piVar12 + iVar17;
          }
          else if (iVar11 == 2) {
            (*(code *)puVar10[4])(piVar12,puStack_5c,iVar17,2);
            piVar12 = piVar12 + iVar17;
          }
          else if (iVar11 == 4) {
            (*(code *)puVar10[4])(piVar12,puStack_5c,iVar17,4);
            piVar12 = piVar12 + iVar17;
          }
          LCD_DrawBitmap(iStack_78,param_3,iVar17,1);
          iVar15 = iVar15 + -1;
          param_3 = param_3 + 1;
        } while (iVar15 != 0);
      }
      GUI_ALLOC_UnlockH(&piStack_60);
      GUI_ALLOC_UnlockH(&puStack_5c);
      GUI_ALLOC_Free(iStack_58);
      return;
    }
    if (iVar6 != 0x10) {
      return;
    }
    iStack_58 = GUI_ALLOC_AllocNoInit((int)(short)iVar11 * (int)sVar1);
    if (iStack_58 == 0) {
      return;
    }
    puStack_5c = (undefined4 *)GUI_ALLOC_LockH();
    piStack_60 = (int *)GUI_ALLOC_LockH(param_1);
    piVar12 = piStack_60 + 6;
    iVar6 = 0;
    if (puVar10[4] != 0) {
      iVar6 = puVar8[5];
    }
    if (puVar10[4] != 0 && iVar6 != 0) {
      iStack_70 = GUI_ALLOC_AllocNoInit((int)(short)piStack_60[2] << 2);
      if (iStack_70 == 0) {
        puStack_88 = (undefined2 *)0x0;
      }
      else {
        puStack_88 = (undefined2 *)GUI_ALLOC_LockH();
        if (puStack_88 != (undefined2 *)0x0) {
          do {
            puVar2 = puStack_5c;
            if (iVar11 == 1) {
              (*(code *)puVar8[5])(piVar12,puStack_88,iVar17,2);
              (*(code *)puVar10[4])(puStack_88,puVar2,iVar17,1);
              piVar12 = (int *)((int)piVar12 + iVar17 * 2);
            }
            else if (iVar11 == 2) {
              (*(code *)puVar8[5])(piVar12,puStack_88,iVar17,2);
              (*(code *)puVar10[4])(puStack_88,puVar2,iVar17,2);
              piVar12 = (int *)((int)piVar12 + iVar17 * 2);
            }
            else if (iVar11 == 4) {
              (*(code *)puVar8[5])(piVar12,puStack_88,iVar17,2);
              (*(code *)puVar10[4])(puStack_88,puVar2,iVar17,4);
              piVar12 = (int *)((int)piVar12 + iVar17 * 2);
            }
            LCD_DrawBitmap(iStack_78,param_3,iVar17,1);
            iVar15 = iVar15 + -1;
            param_3 = param_3 + 1;
          } while (iVar15 != 0);
          GUI_ALLOC_UnlockH(&puStack_88);
          GUI_ALLOC_Free(iStack_70);
        }
      }
    }
    else {
      iStack_68 = iVar11 << 3;
      do {
        if (iVar11 == 1) {
          piVar13 = piVar12;
          iVar6 = iVar17;
          puVar10 = puStack_5c;
          do {
            piVar12 = (int *)((int)piVar13 + 2);
            (*pcVar18)((short)*piVar13);
            uVar4 = (*pcVar7)();
            *(undefined1 *)puVar10 = uVar4;
            iVar6 = iVar6 + -1;
            piVar13 = piVar12;
            puVar10 = (undefined4 *)((int)puVar10 + 1);
          } while (iVar6 != 0);
        }
        else if (iVar11 == 2) {
          piVar13 = piVar12;
          iVar6 = iVar17;
          puVar10 = puStack_5c;
          do {
            piVar12 = (int *)((int)piVar13 + 2);
            (*pcVar18)((short)*piVar13);
            uVar5 = (*pcVar7)();
            *(undefined2 *)puVar10 = uVar5;
            iVar6 = iVar6 + -1;
            piVar13 = piVar12;
            puVar10 = (undefined4 *)((int)puVar10 + 2);
          } while (iVar6 != 0);
        }
        else if (iVar11 == 4) {
          piVar13 = piVar12;
          iVar6 = iVar17;
          puVar10 = puStack_5c;
          do {
            piVar12 = (int *)((int)piVar13 + 2);
            (*pcVar18)((short)*piVar13);
            uVar9 = (*pcVar7)();
            *puVar10 = uVar9;
            iVar6 = iVar6 + -1;
            piVar13 = piVar12;
            puVar10 = puVar10 + 1;
          } while (iVar6 != 0);
        }
        LCD_DrawBitmap(iStack_78,param_3,iVar17,1);
        iVar15 = iVar15 + -1;
        param_3 = param_3 + 1;
      } while (iVar15 != 0);
    }
    GUI_ALLOC_UnlockH(&piStack_60);
    GUI_ALLOC_UnlockH(&puStack_5c);
    iVar6 = iStack_58;
  }
  GUI_ALLOC_Free(iVar6);
  return;
}

// ===== 00023d9e GUI_MEMDEV_WriteAt_body

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* fuzzy 1.00 from 0x0801d31a */

void GUI_MEMDEV_WriteAt_body(undefined4 param_1,int param_2,int param_3)

{
  short sVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  int iVar6;
  code *pcVar7;
  undefined4 *puVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  int iVar11;
  int *piVar12;
  int *piVar13;
  undefined2 *puVar14;
  int iVar15;
  uint uVar16;
  int iVar17;
  code *pcVar18;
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
  iVar17 = *(int *)(local_44 + 0x14);
  GUI_ALLOC_UnlockH(&local_44);
  iVar6 = GUI_MEMDEV_GetBitsPerPixel(param_1);
  piVar12 = DAT_000241a4;
  if ((iVar6 < 9) || (iVar17 != 0)) {
    local_38 = *DAT_000241a8;
    uStack_34 = DAT_000241a8[1];
    local_54 = param_3;
    local_50 = param_2;
    local_4c = (int *)GUI_ALLOC_LockH(param_1);
    iVar6 = local_4c[5];
    local_60 = (int *)local_4c[3];
    local_58 = (int)(short)local_4c[2];
    uVar16 = local_4c[4];
    local_7c = (int)*(short *)((int)local_4c + 10);
    local_64 = *(code **)(*(int *)(*local_4c + 0x10) + 4);
    local_3c = LCD_GetProp(*(undefined1 *)(*piVar12 + 0x11));
    pcVar7 = (code *)LCD_GetpPalConvTable(*(undefined1 *)(*piVar12 + 0x11));
    GUI_ALLOC_UnlockH(&local_4c);
    if (uVar16 < 9) {
      local_80 = 1;
    }
    else if (uVar16 < 0x11) {
      local_80 = 2;
    }
    else {
      local_80 = 4;
    }
    if (local_64 == pcVar7) {
      GUI_MEMDEV_GetDataPtr(param_1);
      if (iVar6 != 0) {
        local_40 = GUI_ALLOC_LockH(iVar6);
        iVar6 = 0;
        if (0 < local_7c) {
          do {
            local_84 = 0;
            iVar17 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar6);
            if (iVar17 == local_58) {
              iVar11 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar6 + 1);
              iVar15 = iVar6;
              for (; iVar11 == iVar17;
                  iVar11 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar11))
              {
                iVar11 = iVar15 + 2;
                iVar15 = iVar15 + 1;
              }
              LCD_DrawBitmap(local_50,local_54 + iVar6,local_58,(iVar15 - iVar6) + 1);
              iVar6 = iVar15;
            }
            else if (uVar16 == 1) {
              if (iVar17 != 0) {
                iVar15 = local_54 + iVar6;
                do {
                  LCD_DrawBitmapLL(local_84 + local_50,iVar15,iVar17,1);
                  local_84 = local_84 + iVar17;
                  iVar17 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar6);
                } while (iVar17 != 0);
              }
            }
            else if (iVar17 != 0) {
              iVar15 = local_54 + iVar6;
              do {
                LCD_DrawBitmap(local_84 + local_50,iVar15,iVar17,1);
                local_84 = local_84 + iVar17;
                iVar17 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iVar6);
              } while (iVar17 != 0);
            }
            iVar6 = iVar6 + 1;
          } while (iVar6 < local_7c);
        }
        GUI_ALLOC_UnlockH(&local_40);
        return;
      }
      iVar6 = local_50;
      param_3 = local_54;
      iVar17 = local_58;
      iVar15 = local_7c;
      goto LAB_00024294;
    }
    local_30 = (code *)LCD_GetpColorConv(*(undefined1 *)(*piVar12 + 0x11));
    local_48 = GUI_ALLOC_AllocNoInit(local_58 << 2);
    if (local_48 == 0) {
      return;
    }
    local_88 = (undefined2 *)GUI_MEMDEV_GetDataPtr(param_1);
    if (iVar6 == 0) {
      LCD_DrawBitmap(local_50,local_54,local_58,local_7c);
    }
    else {
      local_40 = GUI_ALLOC_LockH(iVar6);
      iStack_74 = 0;
      if (0 < local_7c) {
        do {
          local_84 = 0;
          iVar6 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iStack_74);
          if (iVar6 == local_58) {
            puVar8 = (undefined4 *)GUI_ALLOC_LockH(local_48);
            pcVar18 = local_30;
            uVar3 = local_3c;
            pcVar7 = local_64;
            puVar10 = puVar8;
            puVar14 = local_88;
            iVar17 = iVar6;
            local_5c = puVar8;
            if (uVar16 < 9) {
              do {
                (*pcVar7)(*(undefined1 *)puVar14);
                uVar9 = (*pcVar18)();
                *puVar10 = uVar9;
                iVar17 = iVar17 + -1;
                puVar10 = puVar10 + 1;
                puVar14 = (undefined2 *)((int)puVar14 + 1);
              } while (iVar17 != 0);
            }
            else {
              do {
                (*pcVar7)(*puVar14);
                uVar9 = (*pcVar18)();
                *puVar10 = uVar9;
                iVar17 = iVar17 + -1;
                puVar10 = puVar10 + 1;
                puVar14 = puVar14 + 1;
              } while (iVar17 != 0);
            }
            if (uVar3 < 0x20) {
              GUI__CompactPixelIndices(puVar8,iVar6,uVar3);
            }
            LCD_DrawBitmap(local_50,iStack_74 + local_54,local_58,1);
            GUI_ALLOC_UnlockH(&local_5c);
          }
          else if (uVar16 == 1) {
            if (iVar6 != 0) {
              iVar17 = local_54 + iStack_74;
              do {
                LCD_DrawBitmapLL(local_84 + local_50,iVar17,iVar6,1);
                local_84 = local_84 + iVar6;
                iVar6 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iStack_74);
              } while (iVar6 != 0);
            }
          }
          else if (iVar6 != 0) {
            iStack_2c = iStack_74 + local_54;
            do {
              puVar10 = (undefined4 *)GUI_ALLOC_LockH(local_48);
              pcVar18 = local_30;
              uVar3 = local_3c;
              pcVar7 = local_64;
              local_5c = puVar10;
              if (uVar16 < 9) {
                puVar8 = puVar10;
                puVar14 = (undefined2 *)(local_84 * local_80 + (int)local_88);
                iVar17 = iVar6;
                do {
                  (*pcVar7)(*(undefined1 *)puVar14);
                  uVar9 = (*pcVar18)();
                  *puVar8 = uVar9;
                  iVar17 = iVar17 + -1;
                  puVar8 = puVar8 + 1;
                  puVar14 = (undefined2 *)((int)puVar14 + 1);
                } while (iVar17 != 0);
              }
              else {
                puVar8 = puVar10;
                iVar17 = iVar6;
                puVar14 = (undefined2 *)(local_84 * local_80 + (int)local_88);
                do {
                  (*pcVar7)(*puVar14);
                  uVar9 = (*pcVar18)();
                  *puVar8 = uVar9;
                  iVar17 = iVar17 + -1;
                  puVar8 = puVar8 + 1;
                  puVar14 = puVar14 + 1;
                } while (iVar17 != 0);
              }
              if (uVar3 < 0x20) {
                GUI__CompactPixelIndices(puVar10,iVar6,uVar3);
              }
              LCD_DrawBitmap(local_50 + local_84,iStack_2c,iVar6,1);
              GUI_ALLOC_UnlockH(&local_5c);
              local_84 = local_84 + iVar6;
              iVar6 = (**(code **)(*(int *)(local_40 + 8) + 0x14))(local_40,&local_84,iStack_74);
            } while (iVar6 != 0);
          }
          local_88 = (undefined2 *)((int)local_60 + (int)local_88);
          iStack_74 = iStack_74 + 1;
        } while (iStack_74 < local_7c);
      }
      GUI_ALLOC_UnlockH(&local_40);
    }
    iVar6 = local_48;
  }
  else {
    local_78 = param_2;
    local_60 = (int *)GUI_ALLOC_LockH(param_1);
    sVar1 = (short)local_60[2];
    iVar17 = (int)sVar1;
    iVar15 = (int)*(short *)((int)local_60 + 10);
    puVar8 = *(undefined4 **)(*local_60 + 0x10);
    GUI_ALLOC_UnlockH(&local_60);
    pcVar18 = (code *)puVar8[1];
    puVar10 = *(undefined4 **)(*(int *)(DAT_000245b0 + (uint)*(byte *)(*piVar12 + 0x11) * 4) + 0x10)
    ;
    pcVar7 = (code *)*puVar10;
    uVar16 = LCD_GetProp();
    if (uVar16 < 9) {
      iVar11 = 1;
    }
    else if (uVar16 < 0x11) {
      iVar11 = 2;
    }
    else {
      iVar11 = 4;
    }
    if (puVar8 == puVar10) {
      iVar6 = local_78;
LAB_00024294:
      LCD_DrawBitmap(iVar6,param_3,iVar17,iVar15);
      return;
    }
    if (iVar6 == 0x20) {
      local_58 = GUI_ALLOC_AllocNoInit((int)(short)iVar11 * (int)sVar1);
      if (local_58 == 0) {
        return;
      }
      local_5c = (undefined4 *)GUI_ALLOC_LockH();
      local_60 = (int *)GUI_ALLOC_LockH(param_1);
      piVar12 = local_60 + 6;
      if (puVar10[4] == 0) {
        do {
          if (iVar11 == 1) {
            piVar13 = piVar12;
            iVar6 = iVar17;
            puVar10 = local_5c;
            do {
              piVar12 = piVar13 + 1;
              uVar4 = (*pcVar7)(*piVar13);
              *(undefined1 *)puVar10 = uVar4;
              iVar6 = iVar6 + -1;
              piVar13 = piVar12;
              puVar10 = (undefined4 *)((int)puVar10 + 1);
            } while (iVar6 != 0);
          }
          else if (iVar11 == 2) {
            piVar13 = piVar12;
            iVar6 = iVar17;
            puVar10 = local_5c;
            do {
              piVar12 = piVar13 + 1;
              uVar5 = (*pcVar7)(*piVar13);
              *(undefined2 *)puVar10 = uVar5;
              iVar6 = iVar6 + -1;
              piVar13 = piVar12;
              puVar10 = (undefined4 *)((int)puVar10 + 2);
            } while (iVar6 != 0);
          }
          else if (iVar11 == 4) {
            piVar13 = piVar12;
            iVar6 = iVar17;
            puVar10 = local_5c;
            do {
              piVar12 = piVar13 + 1;
              uVar9 = (*pcVar7)(*piVar13);
              *puVar10 = uVar9;
              iVar6 = iVar6 + -1;
              piVar13 = piVar12;
              puVar10 = puVar10 + 1;
            } while (iVar6 != 0);
          }
          LCD_DrawBitmap(local_78,param_3,iVar17,1);
          iVar15 = iVar15 + -1;
          param_3 = param_3 + 1;
        } while (iVar15 != 0);
      }
      else {
        do {
          if (iVar11 == 1) {
            (*(code *)puVar10[4])(piVar12,local_5c,iVar17,1);
            piVar12 = piVar12 + iVar17;
          }
          else if (iVar11 == 2) {
            (*(code *)puVar10[4])(piVar12,local_5c,iVar17,2);
            piVar12 = piVar12 + iVar17;
          }
          else if (iVar11 == 4) {
            (*(code *)puVar10[4])(piVar12,local_5c,iVar17,4);
            piVar12 = piVar12 + iVar17;
          }
          LCD_DrawBitmap(local_78,param_3,iVar17,1);
          iVar15 = iVar15 + -1;
          param_3 = param_3 + 1;
        } while (iVar15 != 0);
      }
      GUI_ALLOC_UnlockH(&local_60);
      GUI_ALLOC_UnlockH(&local_5c);
      GUI_ALLOC_Free(local_58);
      return;
    }
    if (iVar6 != 0x10) {
      return;
    }
    local_58 = GUI_ALLOC_AllocNoInit((int)(short)iVar11 * (int)sVar1);
    if (local_58 == 0) {
      return;
    }
    local_5c = (undefined4 *)GUI_ALLOC_LockH();
    local_60 = (int *)GUI_ALLOC_LockH(param_1);
    piVar12 = local_60 + 6;
    iVar6 = 0;
    if (puVar10[4] != 0) {
      iVar6 = puVar8[5];
    }
    if (puVar10[4] != 0 && iVar6 != 0) {
      local_70 = GUI_ALLOC_AllocNoInit((int)(short)local_60[2] << 2);
      if (local_70 == 0) {
        local_88 = (undefined2 *)0x0;
      }
      else {
        local_88 = (undefined2 *)GUI_ALLOC_LockH();
        if (local_88 != (undefined2 *)0x0) {
          do {
            puVar2 = local_5c;
            if (iVar11 == 1) {
              (*(code *)puVar8[5])(piVar12,local_88,iVar17,2);
              (*(code *)puVar10[4])(local_88,puVar2,iVar17,1);
              piVar12 = (int *)((int)piVar12 + iVar17 * 2);
            }
            else if (iVar11 == 2) {
              (*(code *)puVar8[5])(piVar12,local_88,iVar17,2);
              (*(code *)puVar10[4])(local_88,puVar2,iVar17,2);
              piVar12 = (int *)((int)piVar12 + iVar17 * 2);
            }
            else if (iVar11 == 4) {
              (*(code *)puVar8[5])(piVar12,local_88,iVar17,2);
              (*(code *)puVar10[4])(local_88,puVar2,iVar17,4);
              piVar12 = (int *)((int)piVar12 + iVar17 * 2);
            }
            LCD_DrawBitmap(local_78,param_3,iVar17,1);
            iVar15 = iVar15 + -1;
            param_3 = param_3 + 1;
          } while (iVar15 != 0);
          GUI_ALLOC_UnlockH(&local_88);
          GUI_ALLOC_Free(local_70);
        }
      }
    }
    else {
      local_68 = iVar11 << 3;
      do {
        if (iVar11 == 1) {
          piVar13 = piVar12;
          iVar6 = iVar17;
          puVar10 = local_5c;
          do {
            piVar12 = (int *)((int)piVar13 + 2);
            (*pcVar18)((short)*piVar13);
            uVar4 = (*pcVar7)();
            *(undefined1 *)puVar10 = uVar4;
            iVar6 = iVar6 + -1;
            piVar13 = piVar12;
            puVar10 = (undefined4 *)((int)puVar10 + 1);
          } while (iVar6 != 0);
        }
        else if (iVar11 == 2) {
          piVar13 = piVar12;
          iVar6 = iVar17;
          puVar10 = local_5c;
          do {
            piVar12 = (int *)((int)piVar13 + 2);
            (*pcVar18)((short)*piVar13);
            uVar5 = (*pcVar7)();
            *(undefined2 *)puVar10 = uVar5;
            iVar6 = iVar6 + -1;
            piVar13 = piVar12;
            puVar10 = (undefined4 *)((int)puVar10 + 2);
          } while (iVar6 != 0);
        }
        else if (iVar11 == 4) {
          piVar13 = piVar12;
          iVar6 = iVar17;
          puVar10 = local_5c;
          do {
            piVar12 = (int *)((int)piVar13 + 2);
            (*pcVar18)((short)*piVar13);
            uVar9 = (*pcVar7)();
            *puVar10 = uVar9;
            iVar6 = iVar6 + -1;
            piVar13 = piVar12;
            puVar10 = puVar10 + 1;
          } while (iVar6 != 0);
        }
        LCD_DrawBitmap(local_78,param_3,iVar17,1);
        iVar15 = iVar15 + -1;
        param_3 = param_3 + 1;
      } while (iVar15 != 0);
    }
    GUI_ALLOC_UnlockH(&local_60);
    GUI_ALLOC_UnlockH(&local_5c);
    iVar6 = local_58;
  }
  GUI_ALLOC_Free(iVar6);
  return;
}

// ===== 000245b4 GUI_MEMDEV_Release

/* exact 1.00 from 0x0801db30 */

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

// ===== 000245e2 GUI_DEVICE_LinkFree_thunk

/* callgraph 1.00 from 0x0801db5e */

void GUI_DEVICE_LinkFree_thunk(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002a2a8;
  if (param_1 == (int *)0x0) {
    return;
  }
  iVar2 = *(int *)(DAT_0002a2a8 + 0x3c);
  *param_1 = iVar2;
  if (iVar2 != 0) {
    *(int **)(iVar2 + 4) = param_1;
  }
  *(int **)(iVar1 + 0x3c) = param_1;
  return;
}

// ===== 000245e8 GUI__DispStringAlign

/* exact 1.00 from 0x0801db64 */

void GUI__DispStringAlign(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_20;
  int local_1c [2];
  
  local_20 = param_1;
  if (param_3 == 1) {
    iVar1 = (*(code *)*DAT_00024668)(param_1,param_2,local_1c);
  }
  else if (param_3 == 2) {
    iVar1 = (*(code *)DAT_00024668[1])();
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

// ===== 0002466c GUI__DispCharsAlign

/* exact 1.00 from 0x0801dbe8 */

void GUI__DispCharsAlign(undefined4 param_1,undefined4 param_2,int param_3)

{
  if (param_3 == 1) {
                    /* WARNING: Could not recover jumptable at 0x00024688. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)*DAT_00024690)(param_1,param_2,0);
    return;
  }
  if (param_3 == 2) {
                    /* WARNING: Could not recover jumptable at 0x0002468e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)DAT_00024690[1])();
    return;
  }
  GUI__GetLineNumChars(param_1,0x7fff);
  return;
}

// ===== 00024694 LCD_GetColor

/* exact 1.00 from 0x0801dc10 */

undefined4 LCD_GetColor(void)

{
  return **(undefined4 **)(*DAT_000246a0 + 0x3c);
}

// ===== 000246a4 LCD_DrawBitmap

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x0801dc20 */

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
  
  piVar2 = DAT_00024918;
  if ((undefined4 *)*DAT_00024914 == (undefined4 *)0x0) {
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
                if (param_3 <= iVar7) goto LAB_000248f2;
                local_44 = pbVar3;
              } while (iVar8 != 0);
            } while( true );
          }
        }
LAB_000248f2:
        local_40 = local_40 + 1;
        param_9 = param_9 + param_8;
        local_50 = local_50 + param_6;
        if (param_4 <= local_40) {
          return;
        }
      } while( true );
    }
    iVar7 = *DAT_00024918;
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
    param_1 = *(int *)(DAT_0002491c + (uint)*(byte *)(iVar7 + 0x11) * 4);
    pcVar10 = *(code **)(*(int *)(param_1 + 0xc) + 4);
    param_2 = local_34;
    param_4 = local_2c;
  }
  else {
    pcVar10 = *(code **)*DAT_00024914;
    iVar5 = param_3;
  }
  (*pcVar10)(param_1,param_2,iVar5,param_4);
  return;
}

// ===== 0002492a GUI_X_Unlock

/* callgraph 1.00 from 0x0801deb8 */

void GUI_X_Unlock(void)

{
  return;
}

// ===== 0002492c GUI_X_Lock

/* callgraph 1.00 from 0x0801deba */

void GUI_X_Lock(void)

{
  return;
}

// ===== 00024930 GUI_X_GetTaskId

/* callgraph 1.00 from 0x0801debe */

undefined4 GUI_X_GetTaskId(void)

{
  return 0;
}

// ===== 00024934 GUI_X_InitOS

/* callgraph 1.00 from 0x0801dec2 */

void GUI_X_InitOS(void)

{
  return;
}

// ===== 00024938 GUI_DEVICE__ExecAll

/* exact 1.00 from 0x0801dec4 */

void GUI_DEVICE__ExecAll(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  
  iVar2 = DAT_00024994;
  iVar1 = DAT_00024990;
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

// ===== 00024998 GUI_DEVICE_Delete

/* exact 1.00 from 0x0801df24 */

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
  
  iVar2 = DAT_00024a28;
  if (param_1 == (int *)0x0) {
    return;
  }
LAB_000249a4:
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
        if (piVar3 == (int *)0x0) goto LAB_00024a1e;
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
            if (bVar8 && uVar4 == 1) goto LAB_000249f2;
            goto LAB_00024a04;
          }
          break;
        }
        piVar3 = (int *)*piVar3;
      } while (piVar3 != (int *)0x0);
    }
  }
  goto LAB_00024a1e;
  while (piVar3 = piVar5, (int)uVar6 <= *(int *)piVar5[3]) {
LAB_000249f2:
    piVar5 = (int *)*piVar3;
    if (piVar5 == (int *)0x0) {
      piVar5 = piVar3;
      if (piVar3 == (int *)0x0) goto LAB_00024a1e;
      break;
    }
  }
LAB_00024a04:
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
LAB_00024a1e:
  param_1 = piVar7;
  if (piVar7 == (int *)0x0) {
    return;
  }
  goto LAB_000249a4;
}

// ===== 00024a2c GUI_TIMER__Insert

/* exact 1.00 from 0x0801dfb8 */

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
  iVar2 = DAT_00024ad0;
  if (*(int *)(DAT_00024ad0 + 4) == 0) {
    *(undefined4 *)(DAT_00024ad0 + 4) = param_1;
    *(undefined4 *)(local_20 + 4) = 0;
  }
  else {
    local_18 = GUI_ALLOC_LockH(*(int *)(DAT_00024ad0 + 4));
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

// ===== 00024ad4 GUI_DrawHLine

/* exact 1.00 from 0x0801e060 */

void GUI_DrawHLine(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  GUI_Lock();
  iVar1 = *(int *)(*DAT_00024b24 + 0x50);
  param_1 = param_1 + *(int *)(*DAT_00024b24 + 0x4c);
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

// ===== 00024b28 GUI_DrawVLine

/* exact 1.00 from 0x0801e0b4 */

void GUI_DrawVLine(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  GUI_Lock();
  piVar1 = DAT_00024b7c;
  iVar2 = *(int *)(*DAT_00024b7c + 0x4c);
  param_2 = param_2 + iVar2;
  param_3 = param_3 + iVar2;
  param_1 = param_1 + *(int *)(*DAT_00024b7c + 0x50);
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

// ===== 00024b80 GUI_DrawRect

/* exact 1.00 from 0x0801e10c */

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
  iVar5 = *DAT_0002a39c;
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

// ===== 00024b94 GUI_DispStringAtTrans

/* exact 1.00 from 0x0801e120 */

void GUI_DispStringAtTrans(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = GUI_SetTextMode((int)*(short *)(*DAT_00024bc4 + 0x2c) | 2);
  GUI_DispStringAt(param_1,param_2,param_3);
  GUI_SetTextMode(uVar1);
  return;
}

// ===== 00024bc8 GUI_DispStringAt

/* exact 1.00 from 0x0801e154 */

void GUI_DispStringAt(undefined4 param_1,undefined2 param_2,undefined2 param_3)

{
  int iVar1;
  
  GUI_Lock();
  iVar1 = *DAT_00024bec;
  *(undefined2 *)(iVar1 + 0x22) = param_2;
  *(undefined2 *)(iVar1 + 0x24) = param_3;
  GUI_DispString(param_1);
  GUI_Unlock();
  return;
}

// ===== 00024f04 GUI_X_ExecIdleHook

/* callgraph 0.80 from 0x0801e59c */

void GUI_X_ExecIdleHook(void)

{
  if ((code *)*DAT_00024f10 == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00024f0e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*DAT_00024f10)();
  return;
}

// ===== 00024fc4 GUI_TIMER__GetFirst

/* exact 1.00 from 0x0801ecf0 */

int GUI_TIMER__GetFirst(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int local_10;
  
  *param_1 = 0;
  iVar1 = *DAT_00024fe8;
  if (iVar1 != 0) {
    local_10 = param_4;
    local_10 = GUI_ALLOC_LockH(iVar1);
    *param_1 = *(undefined4 *)(local_10 + 0x10);
    GUI_ALLOC_UnlockH(&local_10);
  }
  return iVar1;
}

// ===== 00024fec GUI_TIMER__HasFlag

/* exact 1.00 from 0x0801ed18 */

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

// ===== 0002501c GUI_TIMER__GetNext

/* exact 1.00 from 0x0801ed48 */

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

// ===== 00025054 GUI_TIMER_Delete

/* exact 1.00 from 0x0801ed80 */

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
  piVar1 = DAT_0002510c;
  iVar2 = *DAT_0002510c;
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

// ===== 0002505a GUI_TIMER_Delete_body

/* exact 1.00 from 0x0801ed86 */

void GUI_TIMER_Delete_body(int param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int local_20;
  int local_1c [3];
  
  piVar3 = &local_20;
  GUI_Lock();
  piVar1 = DAT_0002510c;
  iVar2 = *DAT_0002510c;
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

// ===== 00025110 WM__InvalidateRect

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x0801ee3c */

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
      *(short *)(DAT_000251c0 + 4) = *(short *)(DAT_000251c0 + 4) + 1;
      GUI_X_ExecIdleHook();
    }
    else {
      GUI__MergeRect(local_20[0] + 8,local_20[0] + 8,&uStack_18);
    }
  }
  GUI_ALLOC_UnlockH(local_20);
  return;
}

// ===== 000251c4 WM_InvalidateArea

/* exact 1.00 from 0x0801eef0 */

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

// ===== 000251ca WM_InvalidateArea_body

/* exact 1.00 from 0x0801eef6 */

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

// ===== 00025234 GUI_ALLOC__FreeBlock

/* exact 1.00 from 0x0801ef60 */

uint GUI_ALLOC__FreeBlock(uint param_1,int *param_2)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  bool bVar6;
  
  piVar1 = DAT_000252ec;
  piVar4 = (int *)((DAT_000252ec[0xe] + DAT_000252ec[3]) - 1);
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

// ===== 000252f0 WM__SendMessageToCallback

/* exact 1.00 from 0x0801f01c */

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

// ===== 00025de4 GUI_Init

/* exact 1.00 from 0x0801976c */

undefined4 GUI_Init(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  puVar1 = DAT_00025e8c;
  if (*(int *)(DAT_00025e8c + 0x18) == 0) {
    *(undefined4 *)(DAT_00025e8c + 0x18) = 1;
    GUI_X_Config();
    GUI_ALLOC_Init();
    LCD_X_Config();
    *(undefined4 *)(puVar1 + 0x1c) = DAT_00025e90;
    *(undefined4 *)(puVar1 + 0x20) = *(undefined4 *)(puVar1 + 0x14);
    *(undefined1 **)(puVar1 + 0x14) = puVar1 + 0x1c;
  }
  *puVar1 = 0x2e;
  GUI_X_InitOS();
  iVar2 = DAT_00025e94;
  iVar3 = *(int *)(puVar1 + 0xc);
  *(int *)(iVar3 + 0x38) = iVar3;
  *(int *)(iVar3 + 0x3c) = iVar3 + 4;
  *(int *)(iVar3 + 0x40) = iVar3;
  *(int *)(iVar2 + 0x14) = iVar3 + 8;
  iVar3 = *(int *)(iVar2 + 0xa8 + (uint)*(byte *)(iVar3 + 0x11) * 4);
  (**(code **)(*(int *)(iVar3 + 0xc) + 0x30))(iVar3,iVar2 + 8);
  *(undefined4 *)(iVar2 + 0x9c) = DAT_00025e98;
  *(undefined4 *)(iVar2 + 0x1c) = *(undefined4 *)(puVar1 + 8);
  *(int *)(iVar2 + 0x14) = *(int *)(puVar1 + 0xc) + 8;
  *(undefined1 *)(iVar2 + 0x18) = 1;
  uVar4 = WM_GetDesktopWindow();
  *(undefined4 *)(iVar2 + 0x48) = uVar4;
  *(undefined1 *)(iVar2 + 0xa0) = 3;
  *(undefined4 *)(iVar2 + 0x30) = 0xfffffff;
  *(undefined4 *)(iVar2 + 0x34) = 0xfffffff;
  LCD_SetBkColor(0);
  LCD_SetColor(0xffffff);
  *(undefined4 *)(puVar1 + 0x10) = DAT_00025e9c;
  uVar4 = GUI__InitLayers();
  LCD_SetOrg(0);
  WM_Init();
  GUI_ALLOC__InitBlocks();
  return uVar4;
}

// ===== 00025ebc GUI_Exec1

/* exact 1.00 from 0x08019844 */

undefined4 GUI_Exec1(void)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  
  puVar2 = DAT_00025f18;
  uVar5 = 0;
  bVar1 = false;
  if (((code *)*DAT_00025f18 != (code *)0x0) && (iVar4 = (*(code *)*DAT_00025f18)(), iVar4 != 0)) {
    bVar1 = true;
  }
  iVar4 = WM_Exec1();
  puVar3 = DAT_00025f1c;
  if (iVar4 != 0) {
    bVar1 = true;
  }
  if ((((code *)*DAT_00025f1c != (code *)0x0) && (iVar4 = (*(code *)*DAT_00025f1c)(), iVar4 != 0))
     || (bVar1)) {
    do {
      uVar5 = 1;
      bVar1 = false;
      if (((code *)*puVar2 != (code *)0x0) && (iVar4 = (*(code *)*puVar2)(), iVar4 != 0)) {
        bVar1 = true;
      }
      iVar4 = WM_Exec1();
      if (iVar4 != 0) {
        bVar1 = true;
      }
    } while ((((code *)*puVar3 != (code *)0x0) && (iVar4 = (*(code *)*puVar3)(), iVar4 != 0)) ||
            (bVar1));
  }
  return uVar5;
}

// ===== 000264bc WM_HideWindow

/* exact 1.00 from 0x0801f04c */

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
    if ((*(int *)(iStack_10 + 0x24) != 0) && (*(int *)(DAT_00026510 + 0x2c) != param_1)) {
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

// ===== 000264c2 WM_HideWindow_body

/* exact 1.00 from 0x0801f052 */

void WM_HideWindow_body(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int local_10;
  
  local_10 = param_4;
  local_10 = GUI_ALLOC_LockH();
  if ((*(byte *)(local_10 + 0x28) & 2) != 0) {
    if ((*(int *)(local_10 + 0x24) != 0) && (*(int *)(DAT_00026510 + 0x2c) != param_1)) {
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

// ===== 00026514 GUI_MoveRect

/* exact 1.00 from 0x0801f0a4 */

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

// ===== 00026534 GUI__IntersectRect

/* exact 1.00 from 0x0801f0c4 */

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

// ===== 00026578 WM__ClipAtParentBorders

/* exact 1.00 from 0x0801f108 */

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
    if (*(int *)(DAT_000265e4 + iVar1 * 4) == param_2) {
LAB_000265d0:
      if (iVar1 < 0) {
        return 0;
      }
      return 1;
    }
    if (*(int *)(DAT_000265e4 + iVar1 * 4 + 4) == param_2) {
      iVar1 = iVar1 + 1;
      goto LAB_000265d0;
    }
    iVar1 = iVar1 + 2;
    if (0xf < iVar1) {
      return 0;
    }
  } while( true );
}

// ===== 000265e8 WM__InsertWindowIntoList

/* exact 1.00 from 0x0801f178 */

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
        goto LAB_00026692;
      }
      iStack_1c = iVar2;
    }
    *(undefined4 *)(iStack_1c + 0x20) = param_1;
  }
LAB_00026692:
  GUI_ALLOC_UnlockH(piVar3);
  return;
}

// ===== 000265ee WM__InsertWindowIntoList_body

/* exact 1.00 from 0x0801f17e */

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
        goto LAB_00026692;
      }
      local_1c = iVar2;
    }
    *(undefined4 *)(local_1c + 0x20) = param_1;
  }
LAB_00026692:
  GUI_ALLOC_UnlockH(piVar3);
  return;
}

// ===== 0002669e WM_ValidateWindow

/* exact 1.00 from 0x0801f22e */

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

// ===== 0002672a GUI_ALLOC_AllocNoInit

/* exact 1.00 from 0x0801f2ba */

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

// ===== 00026730 frag_00026730

/* compiler fragment; callers:  */

undefined4 frag_00026730(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = GUI_ALLOC__AllocHandle(param_1);
  GUI_Unlock();
  return uVar1;
}

// ===== 00026748 GUI__memset

/* exact 1.00 from 0x0801f2d8 */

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

// ===== 00026818 WM__AddCriticalHandle

/* exact 1.00 from 0x0801f3a8 */

void WM__AddCriticalHandle(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00026824;
  *(undefined4 *)(param_1 + 4) = *(undefined4 *)(DAT_00026824 + 0x14);
  *(int *)(iVar1 + 0x14) = param_1;
  return;
}

// ===== 00026828 WM__IsWindow

/* exact 1.00 from 0x0801f3b8 */

undefined4 WM__IsWindow(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_00026848 + 0x10);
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

// ===== 00029240 WM__SetClipFromWindow

/* exact 1.00 from 0x08020384 */

void WM__SetClipFromWindow(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *local_30;
  short *local_2c;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  puVar4 = DAT_0002930c;
  iVar3 = DAT_00029308;
  piVar1 = DAT_00029304;
  iVar5 = *DAT_00029304;
  if (*(char *)(iVar5 + 0x54) == '\0') {
    local_30 = (undefined4 *)GUI_ALLOC_LockH(*(undefined4 *)(iVar5 + 0x48));
    local_18 = *local_30;
    local_14 = local_30[1];
    GUI_ALLOC_UnlockH(&local_30);
    if (*(int *)(iVar3 + 0x28) != 0) {
      WM__ClipAtParentBorders(&local_18);
    }
    puVar4 = &local_18;
    puVar2 = *(undefined4 **)(*piVar1 + 0x44);
    if (puVar2 != (undefined4 *)0x0) {
      local_20 = *puVar2;
      uStack_1c = puVar2[1];
      iVar3 = *(int *)(iVar3 + 0x28);
      if (iVar3 == 0) {
        iVar3 = *(int *)(*piVar1 + 0x48);
      }
      local_2c = (short *)GUI_ALLOC_LockH(iVar3);
      GUI_MoveRect(&local_20,(int)*local_2c,(int)local_2c[1]);
      GUI_ALLOC_UnlockH(&local_2c);
      GUI__IntersectRect(&local_20,puVar4);
      puVar4 = &local_20;
    }
  }
  else {
    puVar2 = *(undefined4 **)(iVar5 + 0x44);
    if (puVar2 == (undefined4 *)0x0) {
    }
    else {
      local_28 = *puVar2;
      uStack_24 = puVar2[1];
      iVar3 = *(int *)(DAT_00029308 + 0x28);
      if (iVar3 == 0) {
        iVar3 = *(int *)(iVar5 + 0x48);
      }
      local_2c = (short *)GUI_ALLOC_LockH(iVar3);
      GUI_MoveRect(&local_28,(int)*local_2c,(int)local_2c[1]);
      GUI_ALLOC_UnlockH(&local_2c);
      GUI__IntersectRect(&local_28,puVar4);
      puVar4 = &local_28;
    }
  }
  GUI__SetClipToDevice(puVar4);
  return;
}

// ===== 00029310 WM_GetClientRectIfValid

/* exact 1.00 from 0x08020454 */

void WM_GetClientRectIfValid(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  WM_GetClientRect();
  return;
}

// ===== 0002931a GUI__HandleEOLine

/* exact 1.00 from 0x0802045e */

undefined4 GUI__HandleEOLine(undefined4 *param_1)

{
  char cVar1;
  
  cVar1 = *(char *)*param_1;
  if (cVar1 == '\0') {
    return 1;
  }
  if (cVar1 == '\n') {
    *param_1 = (char *)*param_1 + 1;
  }
  return 0;
}

// ===== 00029334 GUI__DrawLineEx

/* exact 1.00 from 0x08020650 */

void GUI__DrawLineEx(int param_1,int param_2,int param_3,int param_4,int *param_5)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  code *pcVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int unaff_r11;
  int iVar12;
  bool bVar13;
  bool bVar14;
  
  iVar10 = DAT_000296c4;
  piVar2 = DAT_000296c0;
  iVar8 = param_3 - param_1;
  iVar11 = param_4 - param_2;
  iVar9 = *param_5;
  if (iVar8 == 0 && iVar11 == 0) {
    LCD_DrawPixel(param_1,param_2,param_3,param_4);
    return;
  }
  if (iVar8 < 1) {
    iVar3 = -iVar8;
  }
  else {
    iVar3 = iVar8;
  }
  if (iVar11 < 1) {
    iVar6 = -iVar11;
  }
  else {
    iVar6 = iVar11;
  }
  bVar13 = iVar3 < iVar6;
  iVar6 = param_3;
  iVar3 = iVar8;
  iVar12 = param_1;
  if (bVar13) {
    iVar6 = param_4;
    param_4 = param_3;
    iVar3 = iVar11;
    iVar12 = param_2;
    param_2 = param_1;
    iVar11 = iVar8;
  }
  if (iVar3 < 1) {
    iVar8 = -iVar3;
  }
  else {
    iVar8 = iVar3;
  }
  if (iVar8 == iVar3) {
    iVar4 = 1;
    iVar8 = iVar6;
    iVar6 = iVar12;
    param_4 = param_2;
  }
  else {
    iVar3 = -iVar3;
    iVar11 = -iVar11;
    iVar4 = -1;
    iVar8 = iVar12;
  }
  iVar12 = *DAT_000296c0;
  if (iVar11 != 0) {
    iVar8 = iVar3 - (iVar3 >> 0x1f);
    unaff_r11 = iVar3 / 2;
  }
  if (iVar11 < 0) {
    unaff_r11 = -unaff_r11;
  }
  if (iVar11 == 0) {
    if (!bVar13) {
      if (*(char *)(iVar12 + 0x1a) == '\0') {
                    /* WARNING: Could not recover jumptable at 0x00029538. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)**(undefined4 **)(iVar12 + 0x9c))(iVar6,param_4);
        return;
      }
      iVar8 = 0;
      iVar11 = iVar9;
      if (-1 < iVar3) {
        do {
          iVar11 = iVar9 + 1;
          cVar1 = *(char *)(*piVar2 + 0x1a);
          if (cVar1 == '\x01') {
            if ((iVar9 + 6) % 0x10 < 0xc) goto LAB_0002958c;
LAB_0002957e:
            (**(code **)(*(int *)(*piVar2 + 0x9c) + 4))(iVar6 + iVar8,param_4);
          }
          else {
            if (cVar1 == '\x02') {
              if (iVar9 % 4 < 2) goto LAB_0002958c;
              goto LAB_0002957e;
            }
            if (cVar1 == '\x03') {
              iVar12 = (int)((ulonglong)((longlong)iVar10 * (longlong)iVar9) >> 0x20);
              iVar9 = iVar9 + ((iVar12 >> 3) - (iVar12 >> 0x1f)) * -0x14;
              if ((iVar9 < 0xc) || (iVar9 - 0x10U < 2)) goto LAB_0002958c;
              goto LAB_0002957e;
            }
            if (cVar1 != '\x04') goto LAB_0002957e;
            iVar12 = (int)((ulonglong)((longlong)DAT_000296c8 * (longlong)iVar9) >> 0x20);
            uVar5 = iVar9 + ((iVar12 >> 2) - (iVar12 >> 0x1f)) * -0x18;
            if (0xb < (int)uVar5) {
              bVar13 = 1 < uVar5 - 0x10;
              if (bVar13) {
                uVar5 = uVar5 - 0x14;
              }
              if (bVar13 && 1 < uVar5) goto LAB_0002957e;
            }
          }
LAB_0002958c:
          iVar8 = iVar8 + 1;
          iVar9 = iVar11;
        } while (iVar8 <= iVar3);
      }
      *param_5 = iVar11 + -1;
      return;
    }
    if (*(char *)(iVar12 + 0x1a) == '\0') {
      LCD_DrawHLine(param_4,iVar6,iVar8,iVar4);
      return;
    }
    iVar11 = 0;
    iVar4 = iVar9;
    if (-1 < iVar3) {
      do {
        iVar4 = iVar9 + 1;
        cVar1 = *(char *)(*piVar2 + 0x1a);
        if (cVar1 == '\x01') {
          if ((iVar9 + 6) % 0x10 < 0xc) goto LAB_000294c0;
LAB_000294b0:
          (**(code **)(*(int *)(*piVar2 + 0x9c) + 4))(param_4,iVar6 + iVar11);
        }
        else {
          if (cVar1 == '\x02') {
            if (iVar9 % 4 < 2) goto LAB_000294c0;
            goto LAB_000294b0;
          }
          if (cVar1 == '\x03') {
            iVar8 = (int)((ulonglong)((longlong)iVar10 * (longlong)iVar9) >> 0x20);
            iVar9 = iVar9 + ((iVar8 >> 3) - (iVar8 >> 0x1f)) * -0x14;
            if ((iVar9 < 0xc) || (iVar9 - 0x10U < 2)) goto LAB_000294c0;
            goto LAB_000294b0;
          }
          if (cVar1 != '\x04') goto LAB_000294b0;
          iVar8 = (int)((ulonglong)((longlong)DAT_000296c8 * (longlong)iVar9) >> 0x20);
          uVar5 = iVar9 + ((iVar8 >> 2) - (iVar8 >> 0x1f)) * -0x18;
          if (0xb < (int)uVar5) {
            bVar13 = 1 < uVar5 - 0x10;
            if (bVar13) {
              uVar5 = uVar5 - 0x14;
            }
            if (bVar13 && 1 < uVar5) goto LAB_000294b0;
          }
        }
LAB_000294c0:
        iVar11 = iVar11 + 1;
        iVar9 = iVar4;
      } while (iVar11 <= iVar3);
    }
    iVar4 = iVar4 + -1;
  }
  else {
    if (*(char *)(iVar12 + 0x1a) == '\0') {
      iVar10 = 0;
      if (iVar3 < 0) {
        return;
      }
      do {
        iVar9 = (iVar11 * iVar10 + unaff_r11) / iVar3 + param_4;
        if (bVar13) {
          pcVar7 = *(code **)(*(int *)(*piVar2 + 0x9c) + 4);
          iVar8 = iVar9;
          iVar9 = iVar6 + iVar10;
        }
        else {
          iVar8 = iVar6 + iVar10;
          pcVar7 = *(code **)(*(int *)(*piVar2 + 0x9c) + 4);
        }
        (*pcVar7)(iVar8,iVar9);
        iVar10 = iVar10 + 1;
      } while (iVar10 <= iVar3);
      return;
    }
    if (iVar4 < 0) {
      *param_5 = iVar9 + iVar3;
    }
    iVar10 = 0;
    if (-1 < iVar3) {
      do {
        piVar2 = DAT_000296c0;
        iVar8 = (iVar11 * iVar10 + unaff_r11) / iVar3 + param_4;
        iVar9 = iVar4 + *param_5;
        *param_5 = iVar9;
        cVar1 = *(char *)(*piVar2 + 0x1a);
        if (cVar1 == '\x01') {
          if ((iVar9 + 6) % 0x10 < 0xc) goto LAB_0002966e;
LAB_00029656:
          iVar9 = iVar6 + iVar10;
          if (bVar13) {
            iVar12 = iVar8;
          }
          else {
            iVar12 = iVar9;
            iVar9 = iVar8;
          }
          (**(code **)(*(int *)(*piVar2 + 0x9c) + 4))(iVar12,iVar9);
        }
        else {
          if (cVar1 == '\x02') {
            if (iVar9 % 4 < 2) goto LAB_0002966e;
            goto LAB_00029656;
          }
          if (cVar1 == '\x03') {
            iVar12 = (int)((ulonglong)((longlong)DAT_000296c4 * (longlong)iVar9) >> 0x20);
            iVar9 = iVar9 + ((iVar12 >> 3) - (iVar12 >> 0x1f)) * -0x14;
            if ((iVar9 < 0xc) || (iVar9 - 0x10U < 2)) goto LAB_0002966e;
            goto LAB_00029656;
          }
          if (cVar1 != '\x04') goto LAB_00029656;
          iVar12 = (int)((ulonglong)((longlong)DAT_000296c8 * (longlong)iVar9) >> 0x20);
          uVar5 = iVar9 + ((iVar12 >> 2) - (iVar12 >> 0x1f)) * -0x18;
          if (0xb < (int)uVar5) {
            bVar14 = 1 < uVar5 - 0x10;
            if (bVar14) {
              uVar5 = uVar5 - 0x14;
            }
            if (bVar14 && 1 < uVar5) goto LAB_00029656;
          }
        }
LAB_0002966e:
        iVar10 = iVar10 + 1;
      } while (iVar10 <= iVar3);
    }
    if (iVar4 < 0) {
      *param_5 = *param_5 + iVar3;
    }
    iVar4 = *param_5 - iVar4;
  }
  *param_5 = iVar4;
  return;
}

// ===== 000296cc GUI_FillPolygon

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x080209e8 */

void GUI_FillPolygon(int param_1,int param_2,int param_3,int param_4)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  short *psVar8;
  int iVar9;
  short *psVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  bool bVar14;
  int local_40;
  
  iVar12 = 0x3fff;
  local_40 = -0x3fff;
  if (0 < param_2) {
    psVar7 = (short *)(param_1 + 2);
    iVar9 = param_2;
    do {
      iVar4 = (int)*psVar7;
      if (iVar4 <= iVar12) {
        iVar12 = iVar4;
      }
      if (iVar4 <= local_40) {
        iVar4 = local_40;
      }
      psVar7 = psVar7 + 2;
      iVar9 = iVar9 + -1;
      local_40 = iVar4;
    } while (iVar9 != 0);
  }
  iVar9 = *(int *)(*DAT_00029940 + 0x14);
  if (iVar9 != 0) {
    if (*(short *)(iVar9 + 6) - param_4 < local_40) {
      local_40 = *(short *)(iVar9 + 6) - param_4;
    }
    if (iVar12 < *(short *)(iVar9 + 2) - param_4) {
      iVar12 = *(short *)(iVar9 + 2) - param_4;
    }
  }
  if (local_40 < iVar12) {
    return;
  }
  iVar9 = param_2 + -1;
  do {
    iVar4 = 0;
    *DAT_00029944 = 0;
    if (0 < param_2) {
      do {
        psVar7 = DAT_00029948;
        piVar3 = DAT_00029944;
        if (iVar4 < iVar9) {
          iVar13 = iVar4 + 1;
        }
        else {
          iVar13 = 0;
        }
        psVar10 = (short *)(param_1 + iVar4 * 4);
        psVar8 = (short *)(param_1 + iVar13 * 4);
        iVar5 = (int)psVar10[1];
        iVar11 = (int)psVar8[1];
        if (iVar5 == iVar12) {
          if (iVar11 == iVar12) {
            iVar5 = *(short *)(param_1 + iVar13 * 4) + param_3;
            iVar13 = *(short *)(param_1 + iVar4 * 4) + param_3;
            if (iVar13 < iVar5) {
              iVar11 = iVar13;
              iVar13 = iVar5;
            }
            else {
              iVar11 = iVar5;
            }
            (*(code *)**(undefined4 **)(*DAT_00029940 + 0x9c))(iVar11,iVar12 + param_4,iVar13);
          }
          else {
            iVar5 = 0;
            iVar13 = iVar4;
            if (0 < iVar9) {
              do {
                if (iVar13 == 0) {
                  iVar13 = param_2;
                }
                iVar13 = iVar13 + -1;
                iVar6 = (int)*(short *)(param_1 + iVar13 * 4 + 2);
                if (iVar6 != iVar12) goto LAB_000297c6;
                iVar5 = iVar5 + 1;
              } while (iVar5 < iVar9);
            }
            iVar6 = iVar12;
LAB_000297c6:
            if (iVar6 != iVar12) {
              iVar5 = (int)*(short *)(param_1 + iVar4 * 4);
              if ((iVar6 - iVar12 ^ iVar11 - iVar12) < 0) {
                iVar11 = *DAT_00029944;
                iVar13 = iVar11;
                if (iVar11 < 0xc) {
                  while ((iVar13 != 0 && (iVar5 <= psVar7[iVar13 + -1]))) {
                    psVar7[iVar13] = psVar7[iVar13 + -1];
                    iVar13 = iVar13 + -1;
                  }
LAB_0002989c:
                  DAT_00029948[iVar13] = (short)iVar5;
                  *piVar3 = iVar11 + 1;
                }
              }
              else {
                (*(code *)**(undefined4 **)(*DAT_00029940 + 0x9c))
                          (iVar5 + param_3,iVar12 + param_4,iVar5 + param_3);
              }
            }
          }
        }
        else {
          bVar14 = SBORROW4(iVar11,iVar12);
          iVar13 = iVar11 - iVar12;
          if (iVar11 != iVar12) {
            if (iVar12 <= iVar11) {
              bVar14 = SBORROW4(iVar12,iVar5);
              iVar13 = iVar12 - iVar5;
            }
            if (iVar13 < 0 != bVar14) {
              bVar14 = SBORROW4(iVar5,iVar12);
              iVar13 = iVar5 - iVar12;
              if (iVar12 <= iVar5) {
                bVar14 = SBORROW4(iVar12,iVar11);
                iVar13 = iVar12 - iVar11;
              }
              if (iVar13 < 0 != bVar14) goto LAB_000298aa;
            }
            if (iVar11 < iVar5) {
              bVar14 = SBORROW4(iVar11,iVar12);
              iVar13 = iVar11 - iVar12;
              iVar6 = iVar11;
              if (iVar11 <= iVar12) {
                bVar14 = SBORROW4(iVar12,iVar5);
                iVar13 = iVar12 - iVar5;
                iVar6 = iVar5;
              }
              if (iVar6 == iVar12 || iVar13 < 0 != bVar14) {
                sVar1 = *psVar8;
                sVar2 = *psVar10;
                goto LAB_00029848;
              }
            }
            else {
              bVar14 = SBORROW4(iVar5,iVar12);
              iVar13 = iVar5 - iVar12;
              iVar6 = iVar5;
              if (iVar5 <= iVar12) {
                bVar14 = SBORROW4(iVar12,iVar11);
                iVar13 = iVar12 - iVar11;
                iVar6 = iVar11;
              }
              if (iVar6 == iVar12 || iVar13 < 0 != bVar14) {
                sVar1 = *psVar10;
                sVar2 = *psVar8;
                iVar5 = iVar6;
                iVar11 = iVar5;
LAB_00029848:
                iVar6 = ((int)sVar2 - (int)sVar1) * (iVar12 - iVar11);
                iVar13 = iVar5 - iVar11 >> 1;
                if (iVar6 < 1) {
                  iVar6 = (iVar6 - iVar13) + 1;
                }
                else {
                  iVar6 = iVar6 + iVar13;
                }
                iVar5 = iVar6 / (iVar5 - iVar11) + (int)sVar1;
                iVar11 = *DAT_00029944;
                iVar13 = iVar11;
                if (iVar11 < 0xc) {
                  while ((iVar13 != 0 && (iVar5 <= psVar7[iVar13 + -1]))) {
                    psVar7[iVar13] = psVar7[iVar13 + -1];
                    iVar13 = iVar13 + -1;
                  }
                  goto LAB_0002989c;
                }
              }
            }
          }
        }
LAB_000298aa:
        iVar4 = iVar4 + 1;
      } while (iVar4 < param_2);
    }
    bVar14 = false;
    iVar4 = 0;
    if (0 < *DAT_00029944) {
      iVar13 = (int)*DAT_00029948;
      while( true ) {
        iVar5 = iVar13;
        iVar4 = iVar4 + 1;
        bVar14 = (bool)(bVar14 ^ 1);
        if (*DAT_00029944 <= iVar4) break;
        iVar13 = (int)DAT_00029948[iVar4];
        if (bVar14) {
          (*(code *)**(undefined4 **)(*DAT_00029940 + 0x9c))
                    (param_3 + iVar5,param_4 + iVar12,param_3 + iVar13);
        }
      }
    }
    iVar12 = iVar12 + 1;
    if (local_40 < iVar12) {
      return;
    }
  } while( true );
}

// ===== 0002994c LCD_DrawPixel

/* exact 1.00 from 0x08020c68 */

void LCD_DrawPixel(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  piVar2 = DAT_0002cc08;
  uVar4 = (uint)*(byte *)(*DAT_0002996c + 0x18);
  if (uVar4 == 1) {
                    /* WARNING: Could not recover jumptable at 0x00029968. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)(*DAT_0002996c + 0x9c) + 4))();
    return;
  }
  iVar5 = (int)(uVar4 - 1) / 2;
  iVar7 = (iVar5 * 0x2c3) / 1000 + 1;
  iVar3 = iVar5 * iVar5;
  iVar1 = iVar5 / 2;
  (*(code *)**(undefined4 **)(*DAT_0002cc08 + 0x9c))(param_1 - iVar5,param_2,iVar5 + param_1);
  iVar6 = 1;
  if (iVar7 < 1) {
    return;
  }
  do {
    if (iVar3 + iVar1 < iVar5 * iVar5 + iVar6 * iVar6) {
      if (iVar7 < iVar5) {
        (*(code *)**(undefined4 **)(*piVar2 + 0x9c))
                  ((param_1 - iVar6) + 1,param_2 + iVar5,param_1 + iVar6 + -1);
        (*(code *)**(undefined4 **)(*piVar2 + 0x9c))
                  ((param_1 - iVar6) + 1,param_2 - iVar5,param_1 + iVar6 + -1);
      }
      iVar5 = iVar5 + -1;
    }
    (*(code *)**(undefined4 **)(*piVar2 + 0x9c))(param_1 - iVar5,param_2 + iVar6);
    (*(code *)**(undefined4 **)(*piVar2 + 0x9c))(param_1 - iVar5,param_2 - iVar6,param_1 + iVar5);
    iVar6 = iVar6 + 1;
  } while (iVar6 <= iVar7);
  return;
}

// ===== 00029970 GUI_RectsIntersect

/* exact 1.00 from 0x08020c8c */

undefined4 GUI_RectsIntersect(short *param_1,short *param_2)

{
  if ((((param_2[3] < param_1[1]) || (param_1[3] < param_2[1])) || (param_2[2] < *param_1)) ||
     (param_1[2] < *param_2)) {
    return 0;
  }
  return 1;
}

// ===== 000299a8 WM__InvalidateArea

/* exact 1.00 from 0x08020cc4 */

void WM__InvalidateArea(int param_1,int param_2,int param_3)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  undefined4 *apuStack_20 [2];
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  if (param_1 == 0) {
    return;
  }
  do {
    apuStack_20[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar3 = apuStack_20[0][10];
    if ((uVar3 & 2) != 0) {
      if (param_3 == 0) {
        uStack_18 = *apuStack_20[0];
        uStack_14 = apuStack_20[0][1];
      }
      else {
        GUI__IntersectRects(&uStack_18,apuStack_20[0],param_3);
      }
      iVar2 = GUI_RectsIntersect(param_2,&uStack_18);
      if (iVar2 != 0) {
        if ((uVar3 & 1) == 0) {
          sVar1 = *(short *)((int)apuStack_20[0] + 2);
          if ((param_3 != 0) && (sVar1 <= *(short *)(param_3 + 2))) {
            sVar1 = *(short *)(param_3 + 2);
          }
          if (*(short *)(param_2 + 2) < sVar1) {
            iVar2 = (int)*(short *)(param_2 + 6);
            if (uStack_18._2_2_ + -1 <= (int)*(short *)(param_2 + 6)) {
              iVar2 = uStack_18._2_2_ + -1;
            }
            sVar1 = (short)iVar2;
          }
          else {
            sVar1 = uStack_14._2_2_;
            if (*(short *)(param_2 + 6) < uStack_14._2_2_) {
              sVar1 = *(short *)(param_2 + 6);
            }
          }
          *(short *)(param_2 + 6) = sVar1;
        }
        else {
          for (iVar2 = apuStack_20[0][7]; iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x20)) {
            WM__InvalidateArea(iVar2,param_2,&uStack_18);
            iVar2 = WM_H2P(iVar2);
          }
        }
      }
    }
    param_1 = apuStack_20[0][8];
    GUI_ALLOC_UnlockH(apuStack_20);
  } while (param_1 != 0);
  return;
}

// ===== 000299ae WM__InvalidateArea_body

/* exact 1.00 from 0x08020cca */

void WM__InvalidateArea_body(int param_1,int param_2,int param_3)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  undefined4 *local_20 [2];
  undefined4 local_18;
  undefined4 uStack_14;
  
  do {
    local_20[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar3 = local_20[0][10];
    if ((uVar3 & 2) != 0) {
      if (param_3 == 0) {
        local_18 = *local_20[0];
        uStack_14 = local_20[0][1];
      }
      else {
        GUI__IntersectRects(&local_18,local_20[0],param_3);
      }
      iVar2 = GUI_RectsIntersect(param_2,&local_18);
      if (iVar2 != 0) {
        if ((uVar3 & 1) == 0) {
          sVar1 = *(short *)((int)local_20[0] + 2);
          if ((param_3 != 0) && (sVar1 <= *(short *)(param_3 + 2))) {
            sVar1 = *(short *)(param_3 + 2);
          }
          if (*(short *)(param_2 + 2) < sVar1) {
            iVar2 = (int)*(short *)(param_2 + 6);
            if (local_18._2_2_ + -1 <= (int)*(short *)(param_2 + 6)) {
              iVar2 = local_18._2_2_ + -1;
            }
            sVar1 = (short)iVar2;
          }
          else {
            sVar1 = uStack_14._2_2_;
            if (*(short *)(param_2 + 6) < uStack_14._2_2_) {
              sVar1 = *(short *)(param_2 + 6);
            }
          }
          *(short *)(param_2 + 6) = sVar1;
        }
        else {
          for (iVar2 = local_20[0][7]; iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x20)) {
            WM__InvalidateArea(iVar2,param_2,&local_18);
            iVar2 = WM_H2P(iVar2);
          }
        }
      }
    }
    param_1 = local_20[0][8];
    GUI_ALLOC_UnlockH(local_20);
  } while (param_1 != 0);
  return;
}

// ===== 00029a5c WM__IsCovered

/* exact 1.00 from 0x08020d78 */

undefined4 WM__IsCovered(int param_1,short *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 *local_28 [2];
  undefined4 local_20;
  undefined4 local_1c;
  
  uVar4 = 0;
  while (param_1 != 0) {
    local_28[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar3 = local_28[0][10];
    if ((uVar3 & 2) != 0) {
      if (param_3 == 0) {
        local_20 = *local_28[0];
        local_1c = local_28[0][1];
      }
      else {
        GUI__IntersectRects(&local_20,local_28[0],param_3);
      }
      iVar1 = GUI_RectsIntersect(param_2,&local_20);
      if (iVar1 != 0) {
        if ((uVar3 & 1) == 0) {
          *param_2 = (short)local_1c + 1;
          uVar4 = 1;
        }
        else {
          for (iVar1 = local_28[0][7]; iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
            iVar2 = WM__IsCovered(iVar1,param_2,&local_20);
            if (iVar2 != 0) {
              uVar4 = 1;
            }
            iVar1 = WM_H2P(iVar1);
          }
        }
      }
    }
    param_1 = local_28[0][8];
    GUI_ALLOC_UnlockH(local_28);
  }
  return uVar4;
}

// ===== 00029ae6 WM__InvalidateAreaChildren

/* exact 1.00 from 0x08020e02 */

void WM__InvalidateAreaChildren(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 *apuStack_20 [2];
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  if (param_1 == 0) {
    return;
  }
  do {
    apuStack_20[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar2 = apuStack_20[0][10];
    if ((uVar2 & 2) != 0) {
      if (param_3 == 0) {
        uStack_18 = *apuStack_20[0];
        uStack_14 = apuStack_20[0][1];
      }
      else {
        GUI__IntersectRects(&uStack_18,apuStack_20[0],param_3);
      }
      iVar1 = GUI_RectsIntersect(param_2,&uStack_18);
      if (iVar1 != 0) {
        if ((uVar2 & 1) == 0) {
          *(short *)(param_2 + 4) = (short)uStack_18 + -1;
        }
        else {
          for (iVar1 = apuStack_20[0][7]; iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
            WM__InvalidateAreaChildren(iVar1,param_2,&uStack_18);
            iVar1 = WM_H2P(iVar1);
          }
        }
      }
    }
    param_1 = apuStack_20[0][8];
    GUI_ALLOC_UnlockH(apuStack_20);
  } while (param_1 != 0);
  return;
}

// ===== 00029aec WM__InvalidateAreaChildren_body

/* exact 1.00 from 0x08020e08 */

void WM__InvalidateAreaChildren_body(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 *local_20 [2];
  undefined4 local_18;
  undefined4 uStack_14;
  
  do {
    local_20[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar2 = local_20[0][10];
    if ((uVar2 & 2) != 0) {
      if (param_3 == 0) {
        local_18 = *local_20[0];
        uStack_14 = local_20[0][1];
      }
      else {
        GUI__IntersectRects(&local_18,local_20[0],param_3);
      }
      iVar1 = GUI_RectsIntersect(param_2,&local_18);
      if (iVar1 != 0) {
        if ((uVar2 & 1) == 0) {
          *(short *)(param_2 + 4) = (short)local_18 + -1;
        }
        else {
          for (iVar1 = local_20[0][7]; iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
            WM__InvalidateAreaChildren(iVar1,param_2,&local_18);
            iVar1 = WM_H2P(iVar1);
          }
        }
      }
    }
    param_1 = local_20[0][8];
    GUI_ALLOC_UnlockH(local_20);
  } while (param_1 != 0);
  return;
}

// ===== 00029b68 GUI_UC__GetCharCodeInc

/* exact 1.00 from 0x08020e84 */

undefined4 GUI_UC__GetCharCodeInc(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  piVar1 = DAT_00029b90;
  iVar4 = *param_1;
  uVar2 = (**(code **)*DAT_00029b90)(iVar4);
  iVar3 = (**(code **)(*piVar1 + 4))(iVar4);
  *param_1 = iVar3 + iVar4;
  return uVar2;
}

// ===== 00029b94 GUI_UC_CalcSize

/* exact 1.00 from 0x08020eb0 */

undefined4 GUI_UC_CalcSize(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = (**(code **)(*(int *)(*DAT_00029bb4 + 0x1c) + 4))(param_1,0);
  GUI_Unlock();
  return uVar1;
}

// ===== 00029bb8 GUI_UC_Encode

/* exact 1.00 from 0x08020ed4 */

undefined4 GUI_UC_Encode(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = (**(code **)(*(int *)(*DAT_00029bdc + 0x1c) + 4))(param_1,param_2);
  GUI_Unlock();
  return uVar1;
}

// ===== 00029be0 GUI_DEVICE_Create

/* exact 1.00 from 0x08020efc */

void GUI_DEVICE_Create(undefined4 param_1,int param_2,undefined2 param_3,int param_4)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  
  if (0xf < param_4) {
    return;
  }
  puVar2 = (undefined4 *)GUI_ALLOC__Alloc(0x1c);
  if (puVar2 == (undefined4 *)0x0) {
    return;
  }
  if (param_2 == 0) {
    piVar3 = *(int **)(DAT_00029c34 + param_4 * 4);
    if (piVar3 != (int *)0x0) {
      for (piVar1 = (int *)*piVar3; piVar1 != (int *)0x0; piVar1 = (int *)*piVar1) {
        piVar3 = piVar1;
      }
      puVar2[4] = piVar3[4];
    }
  }
  else {
    puVar2[4] = param_2;
  }
  puVar2[6] = param_4;
  *(undefined2 *)(puVar2 + 5) = param_3;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = param_1;
  return;
}

// ===== 00029be8 GUI_DEVICE_Create_body

/* exact 1.00 from 0x08020f04 */

void GUI_DEVICE_Create_body(undefined4 param_1,int param_2,undefined2 param_3,int param_4)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  
  puVar2 = (undefined4 *)GUI_ALLOC__Alloc(0x1c);
  if (puVar2 == (undefined4 *)0x0) {
    return;
  }
  if (param_2 == 0) {
    piVar3 = *(int **)(DAT_00029c34 + param_4 * 4);
    if (piVar3 != (int *)0x0) {
      for (piVar1 = (int *)*piVar3; piVar1 != (int *)0x0; piVar1 = (int *)*piVar1) {
        piVar3 = piVar1;
      }
      puVar2[4] = piVar3[4];
    }
  }
  else {
    puVar2[4] = param_2;
  }
  puVar2[6] = param_4;
  *(undefined2 *)(puVar2 + 5) = param_3;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = param_1;
  return;
}

// ===== 00029c38 GUI__GetBitsPerPixel

/* exact 1.00 from 0x08020f54 */

undefined1 GUI__GetBitsPerPixel(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != 0) {
    if ((param_1 & 0xfffffffe) == 0) {
      return 1;
    }
    if ((param_1 & 0xfffffffc) == 0) {
      iVar1 = 2;
    }
    else if ((param_1 & 0xfffffff8) == 0) {
      iVar1 = 3;
    }
    else if ((param_1 & 0xfffffff0) == 0) {
      iVar1 = 4;
    }
    else if ((param_1 & 0xffffffe0) == 0) {
      iVar1 = 5;
    }
    else if ((param_1 & 0xffffff00) == 0) {
      iVar1 = 8;
    }
    else if ((param_1 >> 9 == 0 || param_1 >> 0xc == 0) ||
            (param_1 >> 0xf == 0 || param_1 >> 0x10 == 0)) {
      iVar1 = 0x10;
    }
    else if (param_1 >> 0x12 == 0) {
      iVar1 = 0x12;
    }
    else {
      if ((param_1 & 0xff000000) == 0) {
        return 0x20;
      }
      iVar1 = 0x20;
    }
  }
  if (iVar1 - 2U < 7) {
    return 8;
  }
  if (iVar1 - 9U < 8) {
    return 0x10;
  }
  if (iVar1 - 0x11U < 0x10) {
    return 0x20;
  }
  return 0;
}

// ===== 00029cc8 LCD_GetBitsPerPixelMax

/* exact 1.00 from 0x08020fe4 */

uint LCD_GetBitsPerPixelMax(void)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  GUI_Lock();
  uVar4 = 0;
  GUI_ALLOC__Init();
  iVar2 = 0xf;
  do {
    if (*(int *)(DAT_00029d40 + iVar2 * 8 + 0x44) != 0) {
      iVar2 = *(int *)(*(int *)(DAT_00029d40 + iVar2 * 8 + 0x44) + 8);
      if (iVar2 != 0) goto LAB_00029cee;
      break;
    }
    iVar2 = iVar2 + -1;
  } while (-1 < iVar2);
  uVar4 = 0xfffffff4;
LAB_00029d0c:
  iVar2 = (int)((ulonglong)((longlong)(int)DAT_00029d3c * (longlong)(int)uVar4) >> 0x20);
  iVar2 = (iVar2 >> 5) - (iVar2 >> 0x1f);
  lVar1 = CONCAT44(iVar2,*(int *)(DAT_00029d40 + 0x20));
  uVar4 = iVar2 * *(int *)(DAT_00029d40 + 0x20);
LAB_00029d32:
  GUI_Unlock((int)((ulonglong)lVar1 >> 0x20),(int)lVar1);
  return uVar4;
LAB_00029cee:
  do {
    if (uVar4 < *(uint *)(iVar2 + 4)) {
      uVar4 = *(uint *)(iVar2 + 4);
    }
    iVar3 = *(int *)(iVar2 + 8);
    iVar2 = 0;
    if (iVar3 != 0) {
      iVar2 = *(int *)(iVar3 + 8);
    }
  } while (iVar3 != 0 && iVar2 != 0);
  uVar4 = uVar4 - 0xc;
  if (uVar4 < 0x400001) {
    lVar1 = (ulonglong)DAT_00029d3c * (ulonglong)(*(int *)(DAT_00029d40 + 0x20) * uVar4);
    uVar4 = (uint)((ulonglong)lVar1 >> 0x25);
    goto LAB_00029d32;
  }
  goto LAB_00029d0c;
}

// ===== 00029d44 GUI_MEMDEV_CreateMono

/* exact 1.00 from 0x08021060 */

int GUI_MEMDEV_CreateMono(undefined2 param_1,undefined2 param_2,int param_3,undefined2 *param_4)

{
  int iVar1;
  int iVar2;
  undefined2 *puStack_20;
  
  iVar2 = (param_3 + 0xf >> 4) * 2;
  puStack_20 = param_4;
  iVar1 = GUI_ALLOC_AllocZero((int)param_4 * iVar2 + 0x14);
  if (iVar1 == 0) {
    return 0;
  }
  GUI_Lock();
  puStack_20 = (undefined2 *)GUI_ALLOC_LockH(iVar1);
  *puStack_20 = param_1;
  puStack_20[1] = param_2;
  puStack_20[2] = (short)param_3;
  puStack_20[3] = (short)param_4;
  *(undefined4 *)(puStack_20 + 4) = DAT_00029d9c;
  puStack_20[6] = 1;
  *(int *)(puStack_20 + 8) = iVar2;
  GUI_ALLOC_UnlockH(&puStack_20);
  GUI_Unlock();
  return iVar1;
}

// ===== 00029da0 GUI__SelectLCD

/* exact 1.00 from 0x080210bc */

void GUI__SelectLCD(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  piVar1 = DAT_00029de0;
  piVar2 = *(int **)(DAT_00029de4 + (uint)*(byte *)(*DAT_00029de0 + 0x11) * 4);
  do {
    if (piVar2 == (int *)0x0) {
LAB_00029dca:
      iVar3 = *piVar1;
      *(undefined4 *)(iVar3 + 0x98) = 0;
      *(int *)(iVar3 + 0x14) = iVar3 + 8;
      GUI_DEVICE_Select();
      return;
    }
    if (((int *)piVar2[3] != (int *)0x0) && (*(int *)piVar2[3] == 4)) {
      if (piVar2 != (int *)0x0) {
        GUI_ALLOC__RemoveFreeBlock();
      }
      goto LAB_00029dca;
    }
    piVar2 = (int *)*piVar2;
  } while( true );
}

// ===== 00029de8 LCD__SetColorIndex

/* exact 1.00 from 0x08021104 */

void LCD__SetColorIndex(void)

{
                    /* WARNING: Could not recover jumptable at 0x00029df8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)**(undefined4 **)
              (*(int *)(DAT_00029e00 + (uint)*(byte *)(*DAT_00029dfc + 0x11) * 4) + 0x10))();
  return;
}

// ===== 00029e04 LCD__SetColorIndexPtr

/* exact 1.00 from 0x08021120 */

void LCD__SetColorIndexPtr(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = *DAT_00029e18;
  if ((*(byte *)(iVar1 + 0x10) & 4) == 0) {
    puVar2 = *(undefined4 **)(iVar1 + 0x3c);
  }
  else {
    puVar2 = *(undefined4 **)(iVar1 + 0x38);
  }
  *puVar2 = param_1;
  return;
}

// ===== 00029e34 LCD_InitLayers

/* exact 1.00 from 0x08021150 */

undefined4 LCD_InitLayers(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  code *pcVar5;
  code *pcVar6;
  undefined4 uVar7;
  int local_20;
  
  iVar2 = DAT_0002d088;
  puVar1 = DAT_0002d084;
  uVar3 = (uint)*(byte *)(*DAT_00029e40 + 0x11);
  uVar7 = 1;
  if (0xf < uVar3) {
    return 1;
  }
  local_20 = param_4;
  if (param_1 == 0) {
    if (((*(int *)(DAT_0002d088 + uVar3 * 4) == 1) &&
        (local_20 = GUI_DEVICE__GetpDriver(uVar3), local_20 != 0)) &&
       (pcVar5 = (code *)(**(code **)(*(int *)(local_20 + 0xc) + 0x24))(&local_20,0xd),
       pcVar5 != (code *)0x0)) {
      pcVar6 = (code *)*puVar1;
      if (pcVar6 != (code *)0x0) {
        (*pcVar6)();
      }
      (*pcVar5)(local_20,0);
      uVar7 = 0;
    }
    iVar4 = *(int *)(iVar2 + uVar3 * 4);
    iVar4 = iVar4 - (uint)(iVar4 != 0);
  }
  else {
    if (param_1 != 1) {
      if (param_1 != 2) {
        return 1;
      }
      local_20 = GUI_DEVICE__GetpDriver();
      if (local_20 == 0) {
        return 1;
      }
      pcVar5 = (code *)(**(code **)(*(int *)(local_20 + 0xc) + 0x24))(&local_20,0xd);
      if (pcVar5 == (code *)0x0) {
        return 1;
      }
      pcVar6 = (code *)*puVar1;
      if (pcVar6 != (code *)0x0) {
        (*pcVar6)();
      }
      (*pcVar5)(local_20,2);
      return 0;
    }
    iVar4 = *(int *)(DAT_0002d088 + uVar3 * 4);
    if (iVar4 == 0) {
      local_20 = GUI_DEVICE__GetpDriver(uVar3);
      if (local_20 == 0) {
        return 1;
      }
      pcVar5 = (code *)(**(code **)(*(int *)(local_20 + 0xc) + 0x24))(&local_20,0xd);
      if (pcVar5 == (code *)0x0) {
        return 1;
      }
      (*pcVar5)(local_20,1);
      *(int *)(iVar2 + uVar3 * 4) = *(int *)(iVar2 + uVar3 * 4) + 1;
      return 0;
    }
    iVar4 = iVar4 + 1;
  }
  *(int *)(iVar2 + uVar3 * 4) = iVar4;
  return uVar7;
}

// ===== 00029e44 LCD__CallDriver

/* callgraph 0.70 from 0x08021160 */

void LCD__CallDriver(void)

{
                    /* WARNING: Could not recover jumptable at 0x00029e4a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_00029e4c + 8))();
  return;
}

// ===== 00029e50 GUI_DEVICE__GetpDriver

/* exact 1.00 from 0x0802116c */

void GUI_DEVICE__GetpDriver(int param_1)

{
  int *piVar1;
  int *piVar2;
  
  if (0xf < param_1) {
    return;
  }
  piVar2 = *(int **)(DAT_00029e74 + param_1 * 4);
  if (piVar2 == (int *)0x0) {
    return;
  }
  do {
    piVar1 = piVar2 + 3;
    if (*(int *)*piVar1 != 0) {
      piVar2 = (int *)*piVar2;
    }
  } while (*(int *)*piVar1 != 0 && piVar2 != (int *)0x0);
  return;
}

// ===== 00029e78 GUI_MEMDEV_GetBitsPerPixel

/* exact 1.00 from 0x08021194 */

undefined4
GUI_MEMDEV_GetBitsPerPixel(int param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  undefined4 uVar1;
  int *local_10;
  
  uVar1 = 0;
  if (param_1 != 0) {
    local_10 = param_4;
    GUI_Lock();
    local_10 = (int *)GUI_ALLOC_LockH(param_1);
    (**(code **)(*(int *)(*local_10 + 0x10) + 8))();
    uVar1 = GUI__GetBitsPerPixel();
    GUI_ALLOC_UnlockH(&local_10);
    GUI_Unlock();
  }
  return uVar1;
}

// ===== 00029eac LCD_GetProp

/* exact 1.00 from 0x080211c8 */

void LCD_GetProp(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_00029ebc + param_1 * 4);
                    /* WARNING: Could not recover jumptable at 0x00029eb8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,8);
  return;
}

// ===== 00029ec0 LCD_GetpPalConvTable

/* exact 1.00 from 0x080211dc */

undefined4 LCD_GetpPalConvTable(int param_1)

{
  return *(undefined4 *)(*(int *)(*(int *)(DAT_00029ecc + param_1 * 4) + 0x10) + 4);
}

// ===== 00029ed0 LCD_GetpColorConv

/* exact 1.00 from 0x080211ec */

undefined4 LCD_GetpColorConv(int param_1)

{
  return **(undefined4 **)(*(int *)(DAT_00029edc + param_1 * 4) + 0x10);
}

// ===== 00029ee0 GUI_MEMDEV_GetDataPtr

/* exact 1.00 from 0x080211fc */

int GUI_MEMDEV_GetDataPtr(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iStack_10;
  
  if (param_1 == 0) {
    return 0;
  }
  iStack_10 = param_4;
  GUI_Lock();
  iStack_10 = GUI_ALLOC_LockH(param_1);
  iVar1 = iStack_10 + 0x18;
  GUI_ALLOC_UnlockH(&iStack_10);
  GUI_Unlock();
  return iVar1;
}

// ===== 00029f06 GUI__CompactPixelIndices

/* exact 1.00 from 0x08021222 */

undefined4 GUI__CompactPixelIndices(byte *param_1,uint param_2,int param_3)

{
  undefined2 uVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  byte bVar6;
  undefined4 uVar7;
  
  if (param_3 < 9) {
    pbVar2 = param_1;
    if (param_3 == 1) {
      do {
        bVar6 = *param_1 << 7;
        uVar5 = 0;
        pbVar3 = param_1 + 4;
        if (param_2 != 1) {
          bVar6 = bVar6 | (param_1[4] & 1) << 6;
          uVar5 = 0;
          pbVar3 = param_1 + 8;
          if (param_2 != 2) {
            bVar6 = bVar6 | (param_1[8] & 1) << 5;
            uVar5 = 0;
            pbVar3 = param_1 + 0xc;
            if (param_2 != 3) {
              bVar6 = bVar6 | (param_1[0xc] & 1) << 4;
              uVar5 = 0;
              pbVar3 = param_1 + 0x10;
              if (param_2 != 4) {
                bVar6 = bVar6 | (param_1[0x10] & 1) << 3;
                uVar5 = 0;
                pbVar3 = param_1 + 0x14;
                if (param_2 != 5) {
                  bVar6 = bVar6 | (param_1[0x14] & 1) << 2;
                  uVar5 = 0;
                  pbVar3 = param_1 + 0x18;
                  if (param_2 != 6) {
                    uVar5 = param_2 - 7;
                    bVar6 = bVar6 | (param_1[0x18] & 1) << 1;
                    pbVar3 = param_1 + 0x1c;
                    if (uVar5 != 0) {
                      pbVar3 = param_1 + 0x20;
                      bVar6 = param_1[0x1c] & 1 | bVar6;
                    }
                  }
                }
              }
            }
          }
        }
        *pbVar2 = bVar6;
        param_1 = pbVar3;
        param_2 = uVar5;
        pbVar2 = pbVar2 + 1;
      } while (uVar5 != 0);
    }
    else if (param_3 == 2) {
      do {
        bVar6 = *param_1 << 6;
        uVar5 = 0;
        pbVar3 = param_1 + 4;
        if (param_2 != 1) {
          bVar6 = bVar6 | (param_1[4] & 3) << 4;
          uVar5 = 0;
          pbVar3 = param_1 + 8;
          if (param_2 != 2) {
            bVar6 = bVar6 | (param_1[8] & 3) << 2;
            uVar5 = 0;
            pbVar3 = param_1 + 0xc;
            if (param_2 != 3) {
              pbVar3 = param_1 + 0x10;
              uVar5 = param_2 - 4;
              bVar6 = param_1[0xc] & 3 | bVar6;
            }
          }
        }
        *pbVar2 = bVar6;
        param_1 = pbVar3;
        param_2 = uVar5;
        pbVar2 = pbVar2 + 1;
      } while (uVar5 != 0);
    }
    else if (param_3 == 4) {
      do {
        bVar6 = *param_1 << 4;
        uVar5 = 0;
        pbVar3 = param_1 + 4;
        if (param_2 != 1) {
          pbVar3 = param_1 + 8;
          uVar5 = param_2 - 2;
          bVar6 = param_1[4] & 0xf | bVar6;
        }
        *pbVar2 = bVar6;
        param_1 = pbVar3;
        param_2 = uVar5;
        pbVar2 = pbVar2 + 1;
      } while (uVar5 != 0);
    }
    else {
      if ((int)param_2 < 2) {
        param_2 = 1;
      }
      pbVar2 = param_1 + -4;
      pbVar3 = param_1 + -1;
      if ((param_2 & 1) != 0) {
        *param_1 = *param_1;
        pbVar2 = param_1;
        pbVar3 = param_1;
      }
      for (iVar4 = (int)param_2 >> 1; iVar4 != 0; iVar4 = iVar4 + -1) {
        pbVar3[1] = pbVar2[4];
        pbVar2 = pbVar2 + 8;
        pbVar3 = pbVar3 + 2;
        *pbVar3 = *pbVar2;
      }
    }
  }
  else {
    if (0x10 < param_3) {
      return 0;
    }
    if ((int)param_2 < 2) {
      iVar4 = 0;
    }
    else {
      if (0 < (int)(param_2 - 1)) {
        pbVar3 = param_1 + -4;
        pbVar2 = param_1 + -2;
        if ((param_2 & 1) == 0) {
          *(undefined2 *)param_1 = *(undefined2 *)param_1;
          pbVar3 = param_1;
          pbVar2 = param_1;
        }
        uVar7 = *(undefined4 *)(pbVar3 + 4);
        for (iVar4 = (int)(param_2 - 1) >> 1; iVar4 != 0; iVar4 = iVar4 + -1) {
          uVar1 = *(undefined2 *)(pbVar3 + 8);
          *(short *)(pbVar2 + 2) = (short)uVar7;
          uVar7 = *(undefined4 *)(pbVar3 + 0xc);
          pbVar2 = pbVar2 + 4;
          *(undefined2 *)pbVar2 = uVar1;
          pbVar3 = pbVar3 + 8;
        }
      }
      iVar4 = param_2 - 1;
      if (iVar4 < 0) {
        return 1;
      }
    }
    *(undefined2 *)(param_1 + iVar4 * 2) = *(undefined2 *)(param_1 + iVar4 * 4);
  }
  return 1;
}

// ===== 0002a094 LCD_DrawBitmapLL

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x080213b0 */

void LCD_DrawBitmapLL(int param_1,int param_2,int param_3,int param_4,uint param_5,uint param_6,
                     uint param_7,int param_8,byte *param_9,int param_10,int param_11)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  byte *pbVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int local_60;
  int local_48;
  byte *pbStack_3c;
  int local_2c;
  int local_28;
  
  piVar2 = DAT_0002a288;
  if ((undefined4 *)*DAT_0002a284 != (undefined4 *)0x0) {
    (**(code **)*DAT_0002a284)(param_1,param_2,param_3,param_4);
    return;
  }
  if ((param_5 | param_6) == 1) {
    iVar6 = *DAT_0002a288;
    iVar7 = *(short *)(iVar6 + 10) - param_2;
    iVar3 = param_2;
    local_28 = param_4;
    if (0 < iVar7) {
      local_28 = param_4 - iVar7;
      if (local_28 < 1) {
        return;
      }
      iVar3 = (int)*(short *)(iVar6 + 10);
    }
    iVar7 = (param_4 + param_2 + -1) - (int)*(short *)(iVar6 + 0xe);
    if ((0 < iVar7) && (local_28 - iVar7 < 1)) {
      return;
    }
    iVar7 = (param_1 + param_3 + -1) - (int)*(short *)(iVar6 + 0xc);
    local_2c = param_3;
    if (0 < iVar7) {
      local_2c = param_3 - iVar7;
    }
    param_1 = param_1 - param_11;
    if (param_1 < *(short *)(iVar6 + 8)) {
      uVar5 = *(short *)(iVar6 + 8) - param_1;
      local_2c = local_2c - uVar5;
      param_1 = param_1 + (uVar5 & 0xfffffff8);
    }
    if (local_2c < 1) {
      return;
    }
    iVar6 = *(int *)(DAT_0002a28c + (uint)*(byte *)(iVar6 + 0x11) * 4);
    (**(code **)(*(int *)(iVar6 + 0xc) + 4))(iVar6,param_1,iVar3,local_2c);
    return;
  }
  local_48 = 0;
  local_60 = param_2;
  if (param_4 < 1) {
    return;
  }
  do {
    iVar3 = local_60 + param_6 + -1;
    if ((*(short *)(*piVar2 + 10) <= iVar3) && (local_60 <= *(short *)(*piVar2 + 0xe))) {
      pbStack_3c = param_9;
      iVar7 = 0;
      iVar6 = param_1;
      if (0 < param_3) {
        do {
          iVar8 = 8;
          pbVar4 = pbStack_3c + 1;
          bVar1 = *pbStack_3c;
          do {
            uVar5 = (uint)(bVar1 >> (8 - param_7 & 0xff));
            bVar1 = bVar1 << (param_7 & 0xff);
            iVar8 = iVar8 - param_7;
            if ((uVar5 != 0) || ((*(byte *)(*piVar2 + 0x10) & 2) == 0)) {
              uVar9 = **(uint **)(*piVar2 + 0x3c);
              if (param_10 != 0) {
                uVar5 = *(uint *)(param_10 + uVar5 * 4);
              }
              **(uint **)(*piVar2 + 0x3c) = uVar5;
              LCD_FillRect(iVar6,local_60,iVar6 + param_5 + -1,iVar3);
              **(uint **)(*piVar2 + 0x3c) = uVar9;
            }
            iVar7 = iVar7 + 1;
            iVar6 = iVar6 + param_5;
            if (param_3 <= iVar7) goto LAB_0002a262;
            pbStack_3c = pbVar4;
          } while (iVar8 != 0);
        } while( true );
      }
    }
LAB_0002a262:
    local_48 = local_48 + 1;
    param_9 = param_9 + param_8;
    local_60 = local_60 + param_6;
    if (param_4 <= local_48) {
      return;
    }
  } while( true );
}

// ===== 0002a290 GUI_DEVICE_LinkFree

/* callgraph 1.00 from 0x080215ac */

void GUI_DEVICE_LinkFree(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0002a2a8;
  if (param_1 == (int *)0x0) {
    return;
  }
  iVar2 = *(int *)(DAT_0002a2a8 + 0x3c);
  *param_1 = iVar2;
  if (iVar2 != 0) {
    *(int **)(iVar2 + 4) = param_1;
  }
  *(int **)(iVar1 + 0x3c) = param_1;
  return;
}

// ===== 0002a2ac LCD_DrawHLine

/* exact 1.00 from 0x080215c8 */

void LCD_DrawHLine(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  iVar1 = *DAT_0002a308;
  iVar2 = (int)*(short *)(iVar1 + 8);
  bVar4 = SBORROW4(iVar2,param_1);
  iVar3 = iVar2 - param_1;
  if (iVar2 <= param_1) {
    iVar2 = (int)*(short *)(iVar1 + 0xc);
    bVar4 = SBORROW4(param_1,iVar2);
    iVar3 = param_1 - iVar2;
  }
  if (iVar2 != param_1 && iVar3 < 0 == bVar4) {
    return;
  }
  if (param_2 < *(short *)(iVar1 + 10)) {
    param_2 = (int)*(short *)(iVar1 + 10);
  }
  if (*(short *)(iVar1 + 0xe) < param_3) {
    param_3 = (int)*(short *)(iVar1 + 0xe);
  }
  if (param_3 < param_2) {
    return;
  }
  iVar3 = *(int *)(DAT_0002a30c + (uint)*(byte *)(iVar1 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0002a2f8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar3 + 0xc) + 0xc))(iVar3,param_1,param_2,param_3);
  return;
}

// ===== 0002a3a0 GUI_SetTextMode

/* exact 1.00 from 0x080216bc */

int GUI_SetTextMode(undefined2 param_1)

{
  short sVar1;
  
  GUI_Lock();
  sVar1 = *(short *)(*DAT_0002a3bc + 0x2c);
  *(undefined2 *)(*DAT_0002a3bc + 0x2c) = param_1;
  GUI_Unlock();
  return (int)sVar1;
}

// ===== 0002a42e GUI__MergeRect

/* exact 1.00 from 0x080225c8 */

void GUI__MergeRect(short *param_1,short *param_2,short *param_3)

{
  short *psVar1;
  undefined4 uVar2;
  short sVar3;
  
  if (param_1 == (short *)0x0) {
    return;
  }
  psVar1 = param_3;
  if (param_2 != (short *)0x0) {
    psVar1 = param_2;
  }
  if (param_2 != (short *)0x0 && param_3 != (short *)0x0) {
    sVar3 = *param_3;
    if (*psVar1 < *param_3) {
      sVar3 = *psVar1;
    }
    *param_1 = sVar3;
    sVar3 = param_3[1];
    if (psVar1[1] < param_3[1]) {
      sVar3 = psVar1[1];
    }
    param_1[1] = sVar3;
    sVar3 = param_3[2];
    if (param_3[2] < psVar1[2]) {
      sVar3 = psVar1[2];
    }
    param_1[2] = sVar3;
    sVar3 = psVar1[3];
    if (psVar1[3] <= param_3[3]) {
      sVar3 = param_3[3];
    }
    param_1[3] = sVar3;
    return;
  }
  uVar2 = *(undefined4 *)(psVar1 + 2);
  *(undefined4 *)param_1 = *(undefined4 *)psVar1;
  *(undefined4 *)(param_1 + 2) = uVar2;
  return;
}

// ===== 0002a48c GUI_ALLOC__InsertFreeBlock

/* exact 1.00 from 0x08022624 */

void GUI_ALLOC__InsertFreeBlock(int param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  
  piVar1 = DAT_0002a4e4;
  uVar5 = *(uint *)(param_1 + 4);
  uVar3 = 0xf;
  do {
    if ((uint)DAT_0002a4e4[uVar3 * 2 + 0x10] <= uVar5) break;
    if ((uint)DAT_0002a4e4[uVar3 * 2 + 0xe] <= uVar5) {
      uVar3 = uVar3 - 1;
      break;
    }
    uVar3 = uVar3 - 2;
  } while (uVar3 < 0x80000000);
  if (0xf < uVar3) {
    return;
  }
  *DAT_0002a4e4 = *DAT_0002a4e4 - uVar5;
  iVar4 = *(int *)(param_1 + 8);
  piVar2 = *(int **)(param_1 + 0xc);
  if (iVar4 != 0) {
    *(int **)(iVar4 + 4) = piVar2;
  }
  if (piVar2 == (int *)0x0) {
    piVar1[uVar3 * 2 + 0x11] = iVar4;
  }
  else {
    *piVar2 = iVar4;
  }
  return;
}

// ===== 0002a570 GUI_X_Config

/* callgraph 0.63 from 0x0801e5ac */

void GUI_X_Config(void)

{
  GUI_ALLOC_AssignMemory(0x20000000,0x8000);
  GUI_ALLOC_SetAvBlockSize(8);
  *(undefined4 *)(DAT_0002d124 + 8) = DAT_0002a590;
  return;
}

// ===== 0002a594 GUI_ALLOC_Init

/* exact 1.00 from 0x0801e5d0 */

void GUI_ALLOC_Init(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  puVar1 = DAT_0002a60c;
  *DAT_0002a60c = DAT_0002a608;
  WM__AddCriticalHandle(puVar1);
  puVar1 = DAT_0002a610;
  iVar2 = DAT_0002a610[2];
  uVar3 = GUI_ALLOC__Alloc(iVar2 * 0xb0);
  puVar1[4] = uVar3;
  GUI__memset(uVar3,0,iVar2 * 0xb0);
  *puVar1 = 0xffffffff;
  GUI_X_Unlock();
  iVar2 = 0;
  if ((int)puVar1[2] < 1) {
    return;
  }
  while( true ) {
    iVar4 = GUI_X_GetTaskId();
    iVar5 = *(int *)(puVar1[4] + iVar2 * 0xb0);
    if (iVar5 == iVar4) {
      return;
    }
    if (iVar5 == 0) break;
    iVar2 = iVar2 + 1;
    if ((int)puVar1[2] <= iVar2) {
      return;
    }
  }
  *(int *)(puVar1[4] + iVar2 * 0xb0) = iVar4;
  return;
}

// ===== 0002a614 LCD_X_Config

/* callgraph 0.99 from 0x0801e654 */

undefined4 LCD_X_Config(void)

{
  code *pcVar1;
  undefined4 uVar2;
  int local_18;
  
  GUI_DEVICE_CreateAndLink(DAT_0002a644,DAT_0002a640,0,0);
  LCD_SetSizeEx(0,0xf0,0x140);
  uVar2 = 1;
  local_18 = GUI_DEVICE__GetpDriver(0);
  if ((local_18 != 0) &&
     (pcVar1 = (code *)(**(code **)(*(int *)(local_18 + 0xc) + 0x24))(&local_18,10),
     pcVar1 != (code *)0x0)) {
    (*pcVar1)(local_18,0xf0,0x140);
    uVar2 = 0;
  }
  return uVar2;
}

// ===== 0002a648 LCD_X_DisplayDriver

/* exact 1.00 from 0x0801e688 */

longlong LCD_X_DisplayDriver(undefined4 param_1,int param_2)

{
  uint unaff_r7;
  
  if (param_2 == 1) {
    Lcd_InitController_thunk();
    return (ulonglong)unaff_r7 << 0x20;
  }
  return CONCAT44(unaff_r7,0xffffffff);
}

// ===== 0002a65c GUI__InitLayers

/* exact 1.00 from 0x0801e69c */

uint GUI__InitLayers(void)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  code *pcVar4;
  uint uVar5;
  int in_r3;
  int local_18;
  
  iVar2 = *(int *)(DAT_0002a700 + (uint)*(byte *)(*DAT_0002a6fc + 0x11) * 4);
  local_18 = in_r3;
  (**(code **)(*(int *)(iVar2 + 0xc) + 0x30))(iVar2,*DAT_0002a6fc + 8);
  uVar3 = GUI_ALLOC__InitHandleTable();
  if (uVar3 == 0) {
    iVar2 = 0;
    do {
      local_18 = GUI_DEVICE__GetpDriver(iVar2);
      if (local_18 != 0) {
        pcVar4 = (code *)(**(code **)(*(int *)(local_18 + 0xc) + 0x24))(&local_18,0xc);
        if (pcVar4 == (code *)0x0) {
          return 1;
        }
        uVar5 = (*pcVar4)(local_18);
        uVar3 = uVar3 | uVar5;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
    if (uVar3 == 0) {
      GUI__ReinitLayers();
      piVar1 = DAT_0002a704;
      iVar2 = 0xf;
      do {
        local_18 = GUI_DEVICE__GetpDriver(iVar2);
        if (local_18 != 0) {
          GUI_SelectLayer(iVar2);
          (**(code **)(*piVar1 + 8))(4);
          LCD_FillRect(0,0,0x3fff);
          (**(code **)(*piVar1 + 8))(0);
          pcVar4 = (code *)(**(code **)(*(int *)(local_18 + 0xc) + 0x24))(&local_18,0xe);
          if (pcVar4 != (code *)0x0) {
            (*pcVar4)(local_18);
          }
        }
        iVar2 = iVar2 + -1;
      } while (-1 < iVar2);
    }
  }
  return uVar3;
}

// ===== 0002a708 LCD_SetOrg

/* exact 1.00 from 0x0801e748 */

void LCD_SetOrg(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  GUI_Lock();
  *DAT_0002a738 = (short)param_1;
  *DAT_0002a73c = (short)param_2;
  iVar1 = *(int *)(DAT_0002a744 + (uint)*(byte *)(*DAT_0002a740 + 0x11) * 4);
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x20))(iVar1,param_1,param_2);
  GUI_Unlock();
  return;
}

// ===== 0002a748 WM_Init

/* exact 1.00 from 0x0801e788 */

void WM_Init(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  
  piVar1 = DAT_0002a804;
  iVar8 = DAT_0002a800;
  if (*(char *)(DAT_0002a800 + 1) != '\0') {
    return;
  }
  *(undefined4 *)(DAT_0002a800 + 0x10) = 0;
  *(undefined4 *)(iVar8 + 0x34) = 0;
  puVar3 = DAT_0002a80c;
  uVar2 = DAT_0002a808;
  *(undefined4 *)(*piVar1 + 0x44) = 0;
  *(undefined2 *)(iVar8 + 4) = 0;
  *(undefined2 *)(iVar8 + 2) = 0;
  iVar8 = 0;
  do {
    iVar6 = GUI_DEVICE__GetpDriver(iVar8);
    if (iVar6 != 0) {
      uVar7 = WM_CreateWindowAsChild(0,0,0x3fff,0x3fff,0xffffffff,2,uVar2,0);
      puVar3[iVar8] = uVar7;
      puVar3[iVar8 + 0x10] = 0xfffffff;
      WM_InvalidateRect(uVar7,0);
    }
    iVar5 = DAT_0002a818;
    iVar4 = DAT_0002a814;
    iVar6 = DAT_0002a810;
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x10);
  iVar8 = 0;
  do {
    GUI__LinkList(iVar6 + iVar8 * 8);
    GUI__LinkList(iVar4 + iVar8 * 8);
    GUI__LinkList(iVar5 + iVar8 * 8);
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x10);
  WM_SelectWindow(*puVar3);
  *(undefined1 *)(*DAT_0002a804 + 0x54) = 1;
  iVar8 = DAT_0002a800;
  *(undefined1 *)(DAT_0002a800 + 1) = 1;
  *(undefined4 *)(iVar8 + 0x3c) = DAT_0002a81c;
  WM__AddCriticalHandle((undefined4 *)(iVar8 + 0x3c));
  return;
}

// ===== 0002a752 WM_Init_body

/* exact 1.00 from 0x0801e792 */

void WM_Init_body(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  
  piVar1 = DAT_0002a804;
  iVar8 = DAT_0002a800;
  *(undefined4 *)(DAT_0002a800 + 0x10) = 0;
  *(undefined4 *)(iVar8 + 0x34) = 0;
  puVar3 = DAT_0002a80c;
  uVar2 = DAT_0002a808;
  *(undefined4 *)(*piVar1 + 0x44) = 0;
  *(undefined2 *)(iVar8 + 4) = 0;
  *(undefined2 *)(iVar8 + 2) = 0;
  iVar8 = 0;
  do {
    iVar6 = GUI_DEVICE__GetpDriver(iVar8);
    if (iVar6 != 0) {
      uVar7 = WM_CreateWindowAsChild(0,0,0x3fff,0x3fff,0xffffffff,2,uVar2,0);
      puVar3[iVar8] = uVar7;
      puVar3[iVar8 + 0x10] = 0xfffffff;
      WM_InvalidateRect(uVar7,0);
    }
    iVar5 = DAT_0002a818;
    iVar4 = DAT_0002a814;
    iVar6 = DAT_0002a810;
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x10);
  iVar8 = 0;
  do {
    GUI__LinkList(iVar6 + iVar8 * 8);
    GUI__LinkList(iVar4 + iVar8 * 8);
    GUI__LinkList(iVar5 + iVar8 * 8);
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x10);
  WM_SelectWindow(*puVar3);
  *(undefined1 *)(*DAT_0002a804 + 0x54) = 1;
  iVar8 = DAT_0002a800;
  *(undefined1 *)(DAT_0002a800 + 1) = 1;
  *(undefined4 *)(iVar8 + 0x3c) = DAT_0002a81c;
  WM__AddCriticalHandle((undefined4 *)(iVar8 + 0x3c));
  return;
}

// ===== 0002a820 GUI_ALLOC__InitBlocks

/* exact 1.00 from 0x0801e860 */

void GUI_ALLOC__InitBlocks(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  
  puVar2 = DAT_0002a89c;
  iVar1 = DAT_0002a898;
  iVar7 = *(int *)(DAT_0002a898 + 8);
  if (0 < iVar7) {
    puVar5 = *(undefined4 **)(DAT_0002a898 + 0x10);
    iVar8 = 0;
    puVar6 = puVar5;
    do {
      __aeabi_memcpy4(puVar5 + 1,*puVar2,0xa8);
      *puVar6 = 0;
      puVar4 = puVar5 + 3;
      iVar3 = *(int *)(iVar1 + 0x10) + iVar8 * 0xb0;
      puVar5 = puVar5 + 0x2c;
      *(undefined4 **)(iVar3 + 0x18) = puVar4;
      *(int *)(iVar3 + 0x3c) = iVar3 + 4;
      *(int *)(iVar3 + 0x40) = iVar3 + 8;
      *(int *)(iVar3 + 0x44) = iVar3 + 4;
      iVar7 = iVar7 + -1;
      iVar8 = iVar8 + 1;
      puVar6 = puVar6 + 0x2c;
    } while (iVar7 != 0);
  }
  GUI_Lock();
  iVar7 = *(int *)(iVar1 + 0xc) + -1;
  *(int *)(iVar1 + 0xc) = iVar7;
  if (iVar7 == 0) {
    return;
  }
  return;
}

// ===== 0002a8a0 WM_Exec1

/* callgraph 1.00 from 0x0801e8e0 */

undefined4 WM_Exec1(void)

{
  short sVar1;
  bool bVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  uint uVar10;
  int iVar11;
  uint local_108;
  int local_104;
  undefined1 auStack_100 [168];
  int local_58 [4];
  int local_48;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined4 local_30;
  undefined4 local_2c;
  
  uVar9 = 0;
  GUI_Lock();
  iVar8 = DAT_0002ac18;
  if (*(code **)(DAT_0002ac18 + 0x30) != (code *)0x0) {
    (**(code **)(DAT_0002ac18 + 0x30))();
  }
  if (*(int *)(iVar8 + 0x38) != 0) {
    GUI_Lock();
    iVar5 = *(int *)(iVar8 + 0x10);
    while (iVar5 != 0) {
      local_108 = GUI_ALLOC_LockH(iVar5);
      if ((*(ushort *)(local_108 + 0x28) & 0x8000) == 0) {
        iVar5 = *(int *)(local_108 + 0x14);
        GUI_ALLOC_UnlockH(&local_108);
      }
      else {
        iVar7 = *(int *)(local_108 + 0x14);
        GUI_ALLOC_UnlockH(&local_108);
        WM_DeleteWindow(iVar5);
        iVar5 = iVar7;
      }
    }
    *(undefined4 *)(iVar8 + 0x38) = 0;
    GUI_Unlock();
  }
  if (*(code **)(DAT_0002ac18 + 0x1c) != (code *)0x0) {
    (**(code **)(DAT_0002ac18 + 0x1c))();
  }
  piVar3 = DAT_0002ac20;
  puVar4 = DAT_0002ac1c;
  if (((code *)*DAT_0002ac1c != (code *)0x0) &&
     (iVar5 = (*(code *)*DAT_0002ac1c)(), iVar8 = DAT_0002ac18, iVar5 != 0)) goto LAB_0002a92c;
  if (*(char *)(*piVar3 + 0x54) != '\0') {
    iVar5 = GUI_GetKeyEvent();
    iVar8 = DAT_0002ac18;
    while (iVar5 != 0) {
LAB_0002a92c:
      do {
        uVar9 = 1;
        if (*(int *)(iVar8 + 0x38) != 0) {
          GUI_Lock();
          iVar5 = *(int *)(iVar8 + 0x10);
          while (iVar5 != 0) {
            local_108 = GUI_ALLOC_LockH(iVar5);
            if ((*(ushort *)(local_108 + 0x28) & 0x8000) == 0) {
              iVar5 = *(int *)(local_108 + 0x14);
              GUI_ALLOC_UnlockH(&local_108);
            }
            else {
              iVar7 = *(int *)(local_108 + 0x14);
              GUI_ALLOC_UnlockH(&local_108);
              WM_DeleteWindow(iVar5);
              iVar5 = iVar7;
            }
          }
          *(undefined4 *)(iVar8 + 0x38) = 0;
          GUI_Unlock();
        }
        if (*(code **)(iVar8 + 0x1c) != (code *)0x0) {
          (**(code **)(iVar8 + 0x1c))();
        }
      } while (((code *)*puVar4 != (code *)0x0) && (iVar5 = (*(code *)*puVar4)(), iVar5 != 0));
      if (*(char *)(*piVar3 + 0x54) == '\0') break;
      iVar5 = GUI_GetKeyEvent();
    }
  }
  if ((*(char *)(*piVar3 + 0x54) == '\0') || (*(short *)(DAT_0002ac18 + 4) == 0)) {
    local_48 = 0;
  }
  else {
    local_48 = 1;
    if (*(undefined4 **)(DAT_0002ac18 + 0x20) == (undefined4 *)0x0) {
      LCD_InitLayers(1);
    }
    else {
      (*(code *)**(undefined4 **)(DAT_0002ac18 + 0x20))();
    }
  }
  GUI_Unlock();
  iVar8 = DAT_0002ac18;
  if ((*(char *)(*piVar3 + 0x54) != '\0') && (*(short *)(DAT_0002ac18 + 4) != 0)) {
    GUI_Lock();
    iVar5 = 1;
    iVar8 = *(int *)(iVar8 + 0x34);
    if (iVar8 == 0) {
      iVar8 = *(int *)(DAT_0002ac18 + 0x10);
    }
    GUI_SaveContext(auStack_100);
    local_2c = *(undefined4 *)(*DAT_0002ac20 + 0x30);
    local_30 = *(undefined4 *)(*DAT_0002ac20 + 0x34);
    iVar7 = 0;
    if (iVar8 != 0) {
      do {
        bVar2 = false;
        local_58[0] = iVar8;
        local_104 = GUI_ALLOC_LockH(iVar8);
        local_40 = *(undefined4 *)(local_104 + 8);
        uStack_3c = *(undefined4 *)(local_104 + 0xc);
        iVar11 = *(int *)(local_104 + 0x18);
        iVar7 = *(int *)(local_104 + 0x10);
        uVar10 = *(uint *)(local_104 + 0x28);
        GUI_ALLOC_UnlockH(&local_104);
        if ((uVar10 & 0x4020) != 0) {
          if ((iVar7 != 0) && (iVar7 = WM__ClipAtParentBorders(&local_40,local_58[0]), iVar7 != 0))
          {
            WM_SelectWindow(local_58[0]);
            if ((uVar10 & 4) == 0) {
              WM__PaintWindow(local_58[0]);
              bVar2 = true;
            }
            else {
              local_108 = 1;
              if (iVar11 != 0) {
                local_108 = ~uVar10 & 1;
              }
              GUI__DrawBitmapScaled(&local_40,DAT_0002ac24,local_58,0);
            }
          }
          local_104 = GUI_ALLOC_LockH(local_58[0]);
          uVar10 = *(uint *)(local_104 + 0x28);
          uVar6 = uVar10 & 0xffffbfdf;
          *(uint *)(local_104 + 0x28) = uVar6;
          if ((uVar10 & 0x2000) != 0) {
            *(uint *)(local_104 + 0x28) = uVar6 | 4;
          }
          GUI_ALLOC_UnlockH(&local_104);
          *(short *)(DAT_0002ac18 + 4) = *(short *)(DAT_0002ac18 + 4) + -1;
          if (bVar2) {
            iVar5 = iVar5 + -1;
          }
        }
        iVar8 = WM_H2P(iVar8);
        iVar8 = *(int *)(iVar8 + 0x14);
        iVar7 = iVar8;
      } while (iVar8 != 0 && iVar5 != 0);
    }
    iVar8 = DAT_0002ac18;
    *(int *)(DAT_0002ac18 + 0x34) = iVar7;
    GUI_SetColor(local_2c);
    GUI_SetBkColor(local_30);
    GUI_RestoreContext(auStack_100);
    GUI_Unlock();
    sVar1 = *(short *)(iVar8 + 4);
    iVar8 = DAT_0002ac18;
    piVar3 = DAT_0002ac20;
    while (((DAT_0002ac18 = iVar8, DAT_0002ac20 = piVar3, sVar1 != 0 &&
            (uVar9 = 1, *(char *)(*piVar3 + 0x54) != '\0')) && (*(short *)(iVar8 + 4) != 0))) {
      GUI_Lock();
      iVar5 = 1;
      iVar8 = *(int *)(iVar8 + 0x34);
      if (iVar8 == 0) {
        iVar8 = *(int *)(DAT_0002ac18 + 0x10);
      }
      GUI_SaveContext(auStack_100);
      local_38 = *(undefined4 *)(*piVar3 + 0x30);
      local_30 = *(undefined4 *)(*piVar3 + 0x34);
      if (iVar8 == 0) {
        iVar8 = 0;
      }
      else {
        do {
          bVar2 = false;
          local_58[0] = iVar8;
          local_104 = GUI_ALLOC_LockH(iVar8);
          local_40 = *(undefined4 *)(local_104 + 8);
          uStack_3c = *(undefined4 *)(local_104 + 0xc);
          iVar11 = *(int *)(local_104 + 0x18);
          iVar7 = *(int *)(local_104 + 0x10);
          uVar10 = *(uint *)(local_104 + 0x28);
          GUI_ALLOC_UnlockH(&local_104);
          if ((uVar10 & 0x4020) != 0) {
            if ((iVar7 != 0) && (iVar7 = WM__ClipAtParentBorders(&local_40,local_58[0]), iVar7 != 0)
               ) {
              WM_SelectWindow(local_58[0]);
              if ((uVar10 & 4) == 0) {
                WM__PaintWindow(local_58[0]);
                bVar2 = true;
              }
              else {
                local_108 = 1;
                if (iVar11 != 0) {
                  local_108 = ~uVar10 & 1;
                }
                GUI__DrawBitmapScaled(&local_40,DAT_0002ac24,local_58,0);
              }
            }
            local_104 = GUI_ALLOC_LockH(local_58[0]);
            uVar10 = *(uint *)(local_104 + 0x28);
            uVar6 = uVar10 & 0xffffbfdf;
            *(uint *)(local_104 + 0x28) = uVar6;
            if ((uVar10 & 0x2000) != 0) {
              *(uint *)(local_104 + 0x28) = uVar6 | 4;
            }
            GUI_ALLOC_UnlockH(&local_104);
            *(short *)(DAT_0002ac18 + 4) = *(short *)(DAT_0002ac18 + 4) + -1;
            if (bVar2) {
              iVar5 = iVar5 + -1;
            }
          }
          iVar8 = WM_H2P(iVar8);
          iVar8 = *(int *)(iVar8 + 0x14);
        } while (iVar8 != 0 && iVar5 != 0);
      }
      iVar5 = DAT_0002ac18;
      *(int *)(DAT_0002ac18 + 0x34) = iVar8;
      GUI_SetColor(local_38);
      GUI_SetBkColor(local_30);
      GUI_RestoreContext(auStack_100);
      GUI_Unlock();
      sVar1 = *(short *)(iVar5 + 4);
      iVar8 = DAT_0002ac18;
      piVar3 = DAT_0002ac20;
    }
  }
  GUI_Lock();
  if (local_48 != 0) {
    if (*(int *)(DAT_0002ac18 + 0x20) == 0) {
      LCD_InitLayers(0);
    }
    else {
      (**(code **)(*(int *)(DAT_0002ac18 + 0x20) + 4))();
    }
  }
  GUI_Unlock();
  return uVar9;
}

// ===== 0002c180 WM__GetPrevSibling

/* exact 1.00 from 0x08022680 */

int WM__GetPrevSibling(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = WM__GetFirstSibling();
  if (iVar1 != 0) {
    do {
      if (iVar1 == param_1) {
        return 0;
      }
      iVar2 = WM_H2P();
      iVar2 = *(int *)(iVar2 + 0x20);
      if (iVar2 != param_1) {
        iVar1 = iVar2;
      }
    } while (iVar2 != param_1 && iVar2 != 0);
  }
  return iVar1;
}

// ===== 0002c1a8 WM__InvalidateRectEx_thunk

/* callgraph 1.00 from 0x080226a8 */

void WM__InvalidateRectEx_thunk(void)

{
  WM__InvalidateRectEx();
  return;
}

// ===== 0002c1b0 GUI_ALLOC__AllocHandle

/* exact 1.00 from 0x080226b0 */

uint GUI_ALLOC__AllocHandle(uint *param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  uint *puVar11;
  uint *puVar12;
  uint uVar13;
  
  GUI_ALLOC__Init();
  puVar1 = DAT_0002c390;
  puVar7 = (uint *)DAT_0002c390[0x10];
  if (puVar7 <= param_1) {
    puVar7 = (uint *)((int)param_1 + 3U & 0xfffffffc);
  }
  puVar7 = puVar7 + 3;
  if (puVar7 <= (uint *)*DAT_0002c390) {
    if (DAT_0002c390[1] <= DAT_0002c390[0xc]) {
      DAT_0002c390[0xc] = DAT_0002c390[0xc] - 1;
      iVar2 = GUI_ALLOC__CalcHandleCount();
      puVar1[0xc] = puVar1[0xc] + 1;
      if (iVar2 != 0) {
        return 0;
      }
    }
    puVar1[1] = puVar1[1] - 1;
    uVar3 = puVar1[9];
    puVar1[9] = *(uint *)(puVar1[0xd] + uVar3 * 8 + 4);
    *(undefined1 *)(puVar1[0xd] + uVar3 * 8) = 1;
    if (uVar3 != 0) {
LAB_0002c212:
      uVar8 = 0xf;
      do {
        if ((uint *)puVar1[uVar8 * 2 + 0x10] <= puVar7) break;
        if ((uint *)puVar1[uVar8 * 2 + 0xe] <= puVar7) {
          uVar8 = uVar8 - 1;
          break;
        }
        uVar8 = uVar8 - 2;
      } while (uVar8 < 0x80000000);
      for (; uVar8 < 0x10; uVar8 = uVar8 + 1) {
        uVar4 = puVar1[uVar8 * 2 + 0x11];
        if (uVar4 != 0) {
          param_1 = *(uint **)(uVar4 + 8);
        }
        if (uVar4 != 0 && param_1 != (uint *)0x0) {
          puVar11 = (uint *)param_1[1];
          while( true ) {
            if (puVar7 <= puVar11) {
              if ((uint)((int)puVar11 - (int)puVar7) < puVar1[0x10] + 0xc) {
                puVar7 = puVar11;
              }
              GUI_ALLOC__InsertFreeBlock(param_1);
              *(uint **)(puVar1[0xd] + uVar3 * 8 + 4) = param_1;
              param_1[4] = (uint)param_1;
              *param_1 = uVar3;
              param_1[1] = (uint)puVar7;
              param_1[2] = 0;
              *(uint **)((int)param_1 + (int)puVar7 + -4) = puVar7;
              if ((int)puVar7 < (int)puVar11) {
                GUI_ALLOC__FreeBlock((int)puVar11 - (int)puVar7);
              }
              return uVar3;
            }
            uVar4 = param_1[2];
            if (uVar4 != 0) {
              param_1 = *(uint **)(uVar4 + 8);
            }
            if (uVar4 == 0 || param_1 == (uint *)0x0) break;
            puVar11 = (uint *)param_1[1];
          }
        }
      }
      param_1 = (uint *)puVar1[0xe];
      puVar11 = (uint *)((int)param_1 + (puVar1[3] - 1));
      do {
        uVar8 = param_1[1];
        if ((*param_1 == 0) && (puVar12 = (uint *)((int)param_1 + uVar8), puVar12 < puVar11)) {
          uVar4 = *puVar12;
          uVar13 = puVar12[1];
          if ((uVar4 != 0) && (*(char *)(puVar1[0xd] + uVar4 * 8) == '\x01')) {
            uVar9 = puVar1[0xb];
            uVar5 = 0xf;
            do {
              if (puVar1[uVar5 * 2 + 0x10] <= uVar8) break;
              if (puVar1[uVar5 * 2 + 0xe] <= uVar8) {
                uVar5 = uVar5 - 1;
                break;
              }
              uVar5 = uVar5 - 2;
            } while (uVar5 < 0x80000000);
            if (uVar5 < 0x10) {
              *puVar1 = *puVar1 - uVar8;
              uVar6 = param_1[2];
              puVar10 = (uint *)param_1[3];
              if (uVar6 != 0) {
                *(uint **)(uVar6 + 4) = puVar10;
              }
              if (puVar10 == (uint *)0x0) {
                puVar1[uVar5 * 2 + 0x11] = uVar6;
              }
              else {
                *puVar10 = uVar6;
              }
            }
            *(uint **)(puVar1[0xd] + *puVar12 * 8 + 4) = param_1;
            memmove(param_1,puVar12,uVar13);
            if (uVar4 == uVar9) {
              puVar1[0xd] = puVar1[0xd] - ((int)puVar12 - (int)param_1);
            }
            puVar12 = (uint *)GUI_ALLOC__FreeBlock(uVar8,(int)param_1 + uVar13);
            if ((puVar7 != (uint *)0x0) && (puVar7 <= puVar12)) goto LAB_0002c212;
            uVar8 = uVar13;
          }
        }
        param_1 = (uint *)((int)param_1 + uVar8);
        if (puVar11 <= param_1) {
          puVar1[1] = puVar1[1] + 1;
          *(uint *)(puVar1[0xd] + uVar3 * 8 + 4) = puVar1[9];
          *(undefined1 *)(puVar1[0xd] + uVar3 * 8) = 0;
          puVar1[9] = uVar3;
          return 0;
        }
      } while( true );
    }
  }
  return 0;
}

// ===== 0002cb0c GUI__SetClipToDevice

/* exact 1.00 from 0x08022c60 */

void GUI__SetClipToDevice(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  undefined1 auStack_18 [12];
  
  piVar1 = DAT_0002cb38;
  iVar2 = *(int *)(DAT_0002cb3c + (uint)*(byte *)(*DAT_0002cb38 + 0x11) * 4);
  (**(code **)(*(int *)(iVar2 + 0xc) + 0x30))(iVar2,auStack_18);
  GUI__IntersectRects(*piVar1 + 8,param_1,auStack_18);
  return;
}

// ===== 0002cc0c GUI_ALLOC__Alloc

/* exact 1.00 from 0x08022094 */

uint * GUI_ALLOC__Alloc(int param_1)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  int *piVar5;
  int iVar6;
  
  GUI_ALLOC__Init();
  iVar1 = DAT_0002ccb8;
  uVar4 = (param_1 + 3U & 0xfffffffc) + 4;
  if (uVar4 < *(uint *)(DAT_0002ccb8 + 0x40)) {
    uVar4 = *(uint *)(DAT_0002ccb8 + 0x40);
  }
  puVar3 = *(uint **)(DAT_0002ccb8 + 0x3c);
  do {
    if (puVar3 == (uint *)0x0) {
LAB_0002cc5e:
      puVar3 = (uint *)0x0;
      iVar6 = *(int *)(DAT_0002ccb8 + 0x38) + *(int *)(DAT_0002ccb8 + 0xc);
      piVar5 = (int *)(iVar6 - *(int *)(iVar6 + -4));
      if (*piVar5 != 0) {
        GUI_ALLOC__Coalesce(0);
        piVar5 = (int *)(iVar6 - *(int *)(iVar6 + -4));
        if (*piVar5 != 0) {
          return (uint *)0x0;
        }
      }
      if ((int)uVar4 <= piVar5[1]) {
        puVar2 = (uint *)((int)piVar5 + (piVar5[1] - uVar4));
        puVar3 = puVar2 + 1;
        GUI_ALLOC__InsertFreeBlock(piVar5);
        *(uint *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) - uVar4;
        *(uint *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) + uVar4;
        if (piVar5[1] - uVar4 != 0) {
          GUI_ALLOC__FreeBlock(piVar5[1] - uVar4,piVar5);
        }
        *puVar2 = uVar4;
      }
      return puVar3;
    }
    if (puVar3[-1] == uVar4) {
      if (puVar3 != (uint *)0x0) {
        if (*puVar3 != 0) {
          *(uint *)(*puVar3 + 4) = puVar3[1];
        }
        if ((uint *)puVar3[1] != (uint *)0x0) {
          *(uint *)puVar3[1] = *puVar3;
        }
        if (*(uint **)(iVar1 + 0x3c) == puVar3) {
          *(uint *)(iVar1 + 0x3c) = *puVar3;
          return puVar3;
        }
        return puVar3;
      }
      goto LAB_0002cc5e;
    }
    puVar3 = (uint *)*puVar3;
  } while( true );
}

// ===== 0002ccbc GUI_ALLOC__Init

/* exact 1.00 from 0x08022d60 */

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
  
  piVar3 = DAT_0002cf68;
  iVar2 = DAT_0002cf64;
  if (*(char *)(DAT_0002cf64 + 0x28) != '\0') {
    return;
  }
  *(undefined1 *)(DAT_0002cf64 + 0x28) = 1;
  uVar7 = DAT_0002cf6c;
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
              != *(int *)puVar12) goto LAB_0002ceb4;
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
              (uint)*puVar12) goto LAB_0002ceb4;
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
              (uint)(byte)*puVar12) goto LAB_0002ceb4;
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
LAB_0002ceb4:
  if (piVar3[2] == 0) {
    piVar3[2] = (uint)piVar3[1] >> 2;
  }
  puVar4 = DAT_0002cf74;
  *DAT_0002cf74 = DAT_0002cf70;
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

// ===== 0002cf78 GUI_ALLOC__RemoveFreeBlock

/* exact 1.00 from 0x0802301c */

void GUI_ALLOC__RemoveFreeBlock(int *param_1)

{
  if (*(int **)(DAT_0002cfa8 + param_1[6] * 4) == param_1) {
    *(int *)(DAT_0002cfa8 + param_1[6] * 4) = *param_1;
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

// ===== 0002d08c LCD_DrawVLine

/* exact 1.00 from 0x08023130 */

void LCD_DrawVLine(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  iVar1 = *DAT_0002d0e8;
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
  iVar3 = *(int *)(DAT_0002d0ec + (uint)*(byte *)(iVar1 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0002d0d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar3 + 0xc) + 8))(iVar3,param_1,param_2,param_3);
  return;
}

// ===== 0002d0f0 GUI_ALLOC_AssignMemory

/* exact 1.00 from 0x0802205c */

void GUI_ALLOC_AssignMemory(undefined4 param_1,uint param_2)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0002d0fc;
  *DAT_0002d0fc = param_1;
  puVar1[1] = param_2 & 0xfffffffc;
  return;
}

// ===== 0002d100 GUI_ALLOC_SetAvBlockSize

/* exact 1.00 from 0x0802206c */

void GUI_ALLOC_SetAvBlockSize(uint param_1)

{
  if (param_1 < 0x11) {
    param_1 = 0x10;
  }
  else if (*(uint *)(DAT_0002d118 + 4) >> 1 <= param_1) {
    param_1 = *(uint *)(DAT_0002d118 + 4) >> 1;
  }
  *(uint *)(DAT_0002d118 + 8) = param_1;
  return;
}

// ===== 0002d128 GUI_DEVICE_CreateAndLink

/* exact 1.00 from 0x08022144 */

undefined4 * GUI_DEVICE_CreateAndLink(undefined4 param_1,int param_2,undefined2 param_3,int param_4)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)0x0;
  if ((param_4 < 0x10) &&
     (puVar2 = (undefined4 *)GUI_ALLOC__Alloc(0x1c), puVar2 != (undefined4 *)0x0)) {
    if (param_2 == 0) {
      piVar3 = *(int **)(DAT_0002d190 + param_4 * 4);
      if (piVar3 != (int *)0x0) {
        for (piVar1 = (int *)*piVar3; piVar1 != (int *)0x0; piVar1 = (int *)*piVar1) {
          piVar3 = piVar1;
        }
        puVar2[4] = piVar3[4];
      }
    }
    else {
      puVar2[4] = param_2;
    }
    puVar2[6] = param_4;
    *(undefined2 *)(puVar2 + 5) = param_3;
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = param_1;
    puVar4 = puVar2;
    if ((puVar2 != (undefined4 *)0x0) && (GUI_DEVICE_Link(), *(int *)puVar2[3] == 0)) {
      *(undefined4 **)(*DAT_0002d194 + param_4 * 4 + 0x58) = puVar2;
    }
  }
  return puVar4;
}

// ===== 0002d198 LCD_SetSizeEx

/* exact 1.00 from 0x080221b4 */

undefined4 LCD_SetSizeEx(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  code *pcVar1;
  undefined4 uVar2;
  int local_18;
  
  uVar2 = 1;
  local_18 = param_4;
  local_18 = GUI_DEVICE__GetpDriver();
  if ((local_18 != 0) &&
     (pcVar1 = (code *)(**(code **)(*(int *)(local_18 + 0xc) + 0x24))(&local_18,0xb),
     pcVar1 != (code *)0x0)) {
    (*pcVar1)(local_18,param_2,param_3);
    uVar2 = 0;
  }
  return uVar2;
}

// ===== 0002d1f0 GUI_ALLOC__InitHandleTable

/* exact 1.00 from 0x0802220c */

undefined4 GUI_ALLOC__InitHandleTable(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  piVar1 = DAT_0002d21c;
  if (DAT_0002d21c[1] == 0) {
    iVar3 = GUI_ALLOC__Alloc(*DAT_0002d21c << 2);
    piVar1[1] = iVar3;
    puVar2 = DAT_0002d224;
    if (iVar3 == 0) {
      return 1;
    }
    *DAT_0002d224 = DAT_0002d220;
    WM__AddCriticalHandle(puVar2);
  }
  return 0;
}

// ===== 0002d228 GUI__ReinitLayers

/* exact 1.00 from 0x08022244 */

void GUI__ReinitLayers(void)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  
  iVar5 = LCD_GetNumLayers();
  piVar4 = DAT_0002d2ac;
  iVar3 = DAT_0002d2a8;
  iVar2 = DAT_0002d2a4;
  iVar9 = 0;
  if (iVar5 < 1) {
    return;
  }
  do {
    iVar6 = GUI_DEVICE__GetpDriver(iVar9);
    if (iVar6 != 0) {
      iVar6 = *piVar4;
      uVar1 = *(undefined1 *)(iVar6 + 0x11);
      *(char *)(iVar6 + 0x11) = (char)iVar9;
      iVar6 = LCD_GetDevCap8(iVar9);
      if ((iVar6 < 9) && (*(int *)(*(int *)(iVar2 + iVar9 * 4) + 0x10) != iVar3)) {
        iVar6 = LCD_GetDevCap9(iVar9);
        uVar8 = 0;
        if (0 < iVar6) {
          do {
            uVar7 = LCD_Index2Color(uVar8 & 0xff);
            LCD_SetDevProp16(iVar9,uVar8 & 0xff,uVar7);
            uVar8 = uVar8 + 1;
          } while ((int)uVar8 < iVar6);
        }
      }
      *(undefined1 *)(*piVar4 + 0x11) = uVar1;
    }
    iVar9 = iVar9 + 1;
  } while (iVar9 < iVar5);
  return;
}

// ===== 0002d2b0 GUI__LinkList

/* exact 1.00 from 0x080222cc */

void GUI__LinkList(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0002d2bc;
  *param_1 = *DAT_0002d2bc;
  *puVar1 = param_1;
  return;
}

// ===== 0002d2c0 GUI_GetKeyEvent

/* exact 1.00 from 0x080222dc */

undefined4 GUI_GetKeyEvent(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  GUI_Lock();
  puVar2 = (undefined4 *)*DAT_0002d2f4;
  if (puVar2 != (undefined4 *)DAT_0002d2f4[1]) {
    uVar3 = *puVar2;
    uVar1 = puVar2[1];
    if (puVar2 == DAT_0002d2f8) {
      puVar2 = DAT_0002d2fc;
    }
    else {
      puVar2 = puVar2 + 2;
    }
    *DAT_0002d2f4 = puVar2;
    WM_OnKey(uVar3,uVar1);
    uVar3 = 1;
  }
  GUI_Unlock();
  return uVar3;
}

// ===== 0002d300 GUI_SaveContext

/* callgraph 1.00 from 0x0802231c */

void GUI_SaveContext(undefined4 param_1)

{
  __aeabi_memcpy4(param_1,*DAT_0002d30c,0xa8);
  return;
}

// ===== 0002d310 GUI__DrawBitmapScaled

/* exact 1.00 from 0x0802232c */

undefined4
GUI__DrawBitmapScaled
          (short *param_1,code *param_2,undefined4 param_3,int param_4,undefined4 param_5)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_3c;
  int local_38;
  short *psStack_34;
  code *pcStack_30;
  undefined4 local_2c;
  int iStack_28;
  
  uVar5 = (uint)*(byte *)(*DAT_0002d458 + 0x11);
  psStack_34 = param_1;
  pcStack_30 = param_2;
  local_2c = param_3;
  iStack_28 = param_4;
  if (*(char *)(DAT_0002d45c + uVar5) < '\x02') {
    iVar2 = LCD_GetVXSizeEx(uVar5);
    iVar3 = LCD_GetVYSizeEx(uVar5);
  }
  else {
    iVar2 = LCD_GetXSizeEx();
    iVar3 = LCD_GetYSizeEx(uVar5);
  }
  if (param_1 == (short *)0x0) {
    iVar8 = 0;
    iVar7 = 0;
  }
  else {
    GUI_GetOrg(&local_3c,&local_38);
    iVar8 = (int)*param_1;
    if (iVar8 < 0) {
      iVar8 = 0;
    }
    iVar7 = (int)param_1[1];
    if (iVar7 < 0) {
      iVar7 = 0;
    }
    iVar4 = local_3c + iVar2 + -1;
    iVar2 = (int)param_1[2];
    if (iVar4 < param_1[2]) {
      iVar2 = iVar4;
    }
    iVar4 = local_38 + iVar3 + -1;
    iVar3 = (int)param_1[3];
    if (iVar4 < param_1[3]) {
      iVar3 = iVar4;
    }
    iVar2 = (iVar2 - iVar8) + 1;
    iVar3 = (iVar3 - iVar7) + 1;
  }
  if (param_4 == 0) {
    param_4 = -iVar3;
  }
  iVar4 = iVar2;
  if (0 < iVar2) {
    iVar4 = iVar3;
  }
  if (0 < iVar4) {
    iVar2 = GUI_DEVICE__GetMemdev(iVar8,iVar7,iVar2,param_4,param_5);
    if (iVar2 == 0) {
      (*param_2)(local_2c);
      return 1;
    }
    iVar4 = GUI_MEMDEV_GetXSize();
    if ((iVar4 != iVar3) && (*(int *)(*DAT_0002d458 + 0x48) != 0)) {
      WM__SendMessageToCallback(*(int *)(*DAT_0002d458 + 0x48),0x32);
    }
    GUI_MEMDEV_Select(iVar2);
    puVar1 = DAT_0002d460;
    iVar6 = 0;
    do {
      if (iVar3 - iVar6 < iVar4) {
        GUI_MEMDEV_ReduceYSize(iVar2);
      }
      if (iVar6 != 0) {
        GUI_MEMDEV_SetOrg(iVar2,iVar8,iVar7 + iVar6);
        GUI_MEMDEV_Clear(iVar2);
      }
      (*param_2)(local_2c);
      if ((code *)*puVar1 != (code *)0x0) {
        (*(code *)*puVar1)(0);
      }
      GUI_MEMDEV_CopyToLCD(iVar2);
      iVar6 = iVar6 + iVar4;
    } while (iVar6 < iVar3);
    GUI_MEMDEV_Delete(iVar2);
    GUI_MEMDEV_Select(0);
    if ((iVar4 != iVar3) && (*(int *)(*DAT_0002d458 + 0x48) != 0)) {
      WM__SendMessageToCallback(*(int *)(*DAT_0002d458 + 0x48),0x33);
    }
  }
  return 0;
}

// ===== 0002d464 WM__PaintWindow

/* exact 1.00 from 0x08022480 */

void WM__PaintWindow(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  code *pcVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iStack_30;
  short *psStack_2c;
  int local_28;
  
  local_28 = GUI_ALLOC_LockH();
  if ((*(uint *)(local_28 + 0x28) & 0x801) != 1) {
    GUI_ALLOC_UnlockH(&local_28);
    iVar2 = WM_H2P(param_1);
    if ((*(uint *)(iVar2 + 0x28) & 0x10000) == 0) {
      pcVar5 = DAT_0002d58c;
    }
    else {
      pcVar5 = DAT_0002d590;
    }
    (*pcVar5)(param_1);
  }
  iVar2 = DAT_0002d594;
  if (*(int *)(DAT_0002d594 + 0x24) == 0) {
    return;
  }
  WM__PaintWindowAndOverlays(param_1);
  iVar3 = WM_H2P(param_1);
  piVar1 = DAT_0002d598;
  iVar6 = *(int *)(iVar3 + 0x18);
  iVar3 = *(int *)(iVar3 + 0x20);
  if (iVar6 == 0) {
    return;
  }
  do {
    for (; iVar3 != 0; iVar3 = *(int *)(iVar3 + 0x20)) {
      iVar4 = WM_H2P(iVar3);
      if ((~*(uint *)(iVar4 + 0x28) & 3) == 0) {
        iStack_30 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x48));
        psStack_2c = (short *)GUI_ALLOC_LockH(iVar3);
        iVar4 = GUI_RectsIntersect(iStack_30 + 8,psStack_2c);
        if (iVar4 == 0) {
          GUI_ALLOC_UnlockH(&iStack_30);
          GUI_ALLOC_UnlockH(&psStack_2c);
        }
        else {
          uVar8 = *(undefined4 *)(*piVar1 + 0x4c);
          uVar7 = *(undefined4 *)(*piVar1 + 0x50);
          GUI__IntersectRects(psStack_2c + 4,psStack_2c,iStack_30 + 8);
          GUI_ALLOC_UnlockH(&iStack_30);
          *(int *)(iVar2 + 0x28) = iVar3;
          iVar4 = *piVar1;
          *(int *)(iVar4 + 0x4c) = (int)*psStack_2c;
          *(int *)(iVar4 + 0x50) = (int)psStack_2c[1];
          GUI_ALLOC_UnlockH(&psStack_2c);
          iVar4 = WM_H2P(iVar3);
          if ((*(uint *)(iVar4 + 0x28) & 0x10000) == 0) {
            pcVar5 = DAT_0002d58c;
          }
          else {
            pcVar5 = DAT_0002d590;
          }
          (*pcVar5)(iVar3);
          *(undefined4 *)(iVar2 + 0x28) = 0;
          iVar4 = *piVar1;
          *(undefined4 *)(iVar4 + 0x4c) = uVar8;
          *(undefined4 *)(iVar4 + 0x50) = uVar7;
        }
      }
      WM__PaintWindowAndOverlays(iVar3);
      iVar3 = WM_H2P(iVar3);
    }
    iVar3 = WM_H2P(iVar6);
    iVar6 = *(int *)(iVar3 + 0x18);
    iVar3 = *(int *)(iVar3 + 0x20);
  } while (iVar6 != 0);
  return;
}

// ===== 0002d59c GUI_RestoreContext

/* callgraph 1.00 from 0x080225b8 */

void GUI_RestoreContext(undefined4 param_1)

{
  __aeabi_memcpy4(*DAT_0002d5a8,param_1,0xa8);
  return;
}

// ===== 0002e304 WM__GetFirstSibling

/* exact 1.00 from 0x08023db8 */

undefined4 WM__GetFirstSibling(void)

{
  int iVar1;
  
  iVar1 = WM_GetParent();
  if (iVar1 == 0) {
    return 0;
  }
  iVar1 = WM_H2P();
  return *(undefined4 *)(iVar1 + 0x1c);
}

// ===== 0002e318 GUI_ALLOC__CalcHandleCount

/* exact 1.00 from 0x08023dcc */

undefined4 GUI_ALLOC__CalcHandleCount(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = DAT_0002e3e4;
  if (*(int *)(DAT_0002e3e4 + 0x2c) == 0) {
    iVar5 = *(uint *)(DAT_0002e3e8 + 4) / (*(int *)(DAT_0002e3e8 + 8) + 8U) + 2;
  }
  else {
    iVar5 = *(uint *)(DAT_0002e3e4 + 0x10) + (*(uint *)(DAT_0002e3e4 + 0x10) >> 3) + 4;
  }
  iVar2 = GUI_ALLOC__AllocHandle(iVar5 << 3);
  if (iVar2 == 0) {
    return 1;
  }
  iVar4 = *(int *)(iVar1 + 0x2c);
  iVar6 = *(int *)(*(int *)(iVar1 + 0x34) + iVar2 * 8 + 4) + 8;
  queue_frag_memcpy_thunk(iVar6,*(int *)(iVar1 + 0x34),*(int *)(iVar1 + 0x10) << 3);
  *(int *)(iVar1 + 0x34) = iVar6;
  *(int *)(iVar1 + 0x2c) = iVar2;
  for (uVar3 = *(uint *)(iVar1 + 0x10); uVar3 < iVar5 - 1U; uVar3 = uVar3 + 1) {
    *(uint *)(*(int *)(iVar1 + 0x34) + uVar3 * 8 + 4) = uVar3 + 1;
  }
  *(undefined4 *)(*(int *)(iVar1 + 0x34) + uVar3 * 8 + 4) = 0;
  iVar2 = *(int *)(iVar1 + 0x10);
  *(int *)(iVar1 + 0x24) = iVar2;
  *(int *)(iVar1 + 0x10) = iVar5;
  *(int *)(iVar1 + 4) = (iVar5 - iVar2) + *(int *)(iVar1 + 4);
  if (iVar4 != 0) {
    GUI_Lock();
    if (*(char *)(*(int *)(iVar1 + 0x34) + iVar4 * 8) == '\x01') {
      iVar5 = iVar4 * 8 + 4;
      GUI_ALLOC__FreeBlock(*(undefined4 *)(*(int *)(*(int *)(iVar1 + 0x34) + iVar5) + 4));
      *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + 1;
      *(undefined4 *)(*(int *)(iVar1 + 0x34) + iVar5) = *(undefined4 *)(iVar1 + 0x24);
      *(undefined1 *)(*(int *)(iVar1 + 0x34) + iVar4 * 8) = 0;
      *(int *)(iVar1 + 0x24) = iVar4;
    }
    GUI_Unlock();
  }
  return 0;
}

// ===== 0002e464 GUI_ALLOC__Coalesce

/* exact 1.00 from 0x0802386c */

undefined4 GUI_ALLOC__Coalesce(uint param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  uint uVar8;
  int *piVar9;
  int *piVar10;
  uint uVar11;
  
  piVar1 = DAT_0002e530;
  piVar7 = (int *)DAT_0002e530[0xe];
  piVar10 = (int *)((int)piVar7 + DAT_0002e530[3] + -1);
  do {
    uVar8 = piVar7[1];
    if ((*piVar7 == 0) && (piVar9 = (int *)((int)piVar7 + uVar8), piVar9 < piVar10)) {
      iVar2 = *piVar9;
      uVar11 = piVar9[1];
      if ((iVar2 != 0) && (*(char *)(piVar1[0xd] + iVar2 * 8) == '\x01')) {
        iVar5 = piVar1[0xb];
        uVar3 = 0xf;
        do {
          if ((uint)piVar1[uVar3 * 2 + 0x10] <= uVar8) break;
          if ((uint)piVar1[uVar3 * 2 + 0xe] <= uVar8) {
            uVar3 = uVar3 - 1;
            break;
          }
          uVar3 = uVar3 - 2;
        } while (uVar3 < 0x80000000);
        if (uVar3 < 0x10) {
          *piVar1 = *piVar1 - uVar8;
          iVar6 = piVar7[2];
          piVar4 = (int *)piVar7[3];
          if (iVar6 != 0) {
            *(int **)(iVar6 + 4) = piVar4;
          }
          if (piVar4 == (int *)0x0) {
            piVar1[uVar3 * 2 + 0x11] = iVar6;
          }
          else {
            *piVar4 = iVar6;
          }
        }
        *(int **)(piVar1[0xd] + *piVar9 * 8 + 4) = piVar7;
        memmove(piVar7,piVar9,uVar11);
        if (iVar2 == iVar5) {
          piVar1[0xd] = piVar1[0xd] - ((int)piVar9 - (int)piVar7);
        }
        uVar8 = GUI_ALLOC__FreeBlock(uVar8,(int)piVar7 + uVar11);
        if ((param_1 != 0) && (param_1 <= uVar8)) {
          return 0;
        }
        uVar8 = uVar11;
      }
    }
    piVar7 = (int *)((int)piVar7 + uVar8);
    if (piVar10 <= piVar7) {
      return 1;
    }
  } while( true );
}

// ===== 0002e534 LCD_GetNumLayers

/* exact 1.00 from 0x0802393c */

int LCD_GetNumLayers(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = 0;
  do {
    iVar1 = GUI_DEVICE__GetpDriver(iVar2);
    if (iVar1 != 0) {
      iVar3 = iVar3 + 1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  return iVar3;
}

// ===== 0002e550 LCD_GetDevCap8

/* exact 1.00 from 0x08023958 */

undefined4 LCD_GetDevCap8(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((param_1 < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,8);
  }
  return uVar2;
}

// ===== 0002e56e LCD_GetDevCap9

/* exact 1.00 from 0x08023976 */

undefined4 LCD_GetDevCap9(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((param_1 < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,9);
  }
  return uVar2;
}

// ===== 0002e58c LCD_SetDevProp16

/* exact 1.00 from 0x08023994 */

undefined4 LCD_SetDevProp16(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  code *pcVar1;
  undefined4 uVar2;
  int local_18;
  
  uVar2 = 1;
  local_18 = param_4;
  local_18 = GUI_DEVICE__GetpDriver();
  if ((local_18 != 0) &&
     (pcVar1 = (code *)(**(code **)(*(int *)(local_18 + 0xc) + 0x24))(&local_18,0x10),
     pcVar1 != (code *)0x0)) {
    (*pcVar1)(local_18,param_2,param_3);
    uVar2 = 0;
  }
  return uVar2;
}

// ===== 0002e5b8 WM_OnKey

/* exact 1.00 from 0x080239c0 */

bool WM_OnKey(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_28 [3];
  undefined4 *local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  GUI_Lock();
  iVar1 = *(int *)(DAT_0002e5f0 + *DAT_0002e5f4 * 4);
  if (iVar1 != 0) {
    local_28[0] = 0xe;
    local_1c = &local_18;
    local_18 = param_1;
    local_14 = param_2;
    WM__SendMessage(iVar1,local_28);
  }
  GUI_Unlock();
  return iVar1 != 0;
}

// ===== 0002e5f8 LCD_GetXSizeEx

/* exact 1.00 from 0x08023a00 */

undefined4 LCD_GetXSizeEx(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((param_1 < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,1);
  }
  return uVar2;
}

// ===== 0002e616 LCD_GetYSizeEx

/* exact 1.00 from 0x08023a1e */

undefined4 LCD_GetYSizeEx(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((param_1 < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,2);
  }
  return uVar2;
}

// ===== 0002e634 LCD_GetVXSizeEx

/* exact 1.00 from 0x08023a3c */

undefined4 LCD_GetVXSizeEx(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((param_1 < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,3);
  }
  return uVar2;
}

// ===== 0002e652 LCD_GetVYSizeEx

/* exact 1.00 from 0x08023a5a */

undefined4 LCD_GetVYSizeEx(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((param_1 < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,4);
  }
  return uVar2;
}

// ===== 0002e670 GUI_GetOrg

/* exact 1.00 from 0x08023a78 */

void GUI_GetOrg(int *param_1,int *param_2)

{
  GUI_Lock();
  *param_1 = (int)*DAT_0002e694;
  *param_2 = (int)*DAT_0002e698;
  GUI_Unlock();
  return;
}

// ===== 0002e69c GUI_DEVICE__GetMemdev

/* exact 1.00 from 0x08023aa4 */

undefined4
GUI_DEVICE__GetMemdev(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  GUI_Lock();
  piVar2 = *(int **)(DAT_0002e728 + (uint)*(byte *)(*DAT_0002e724 + 0x11) * 4);
  do {
    if (*(int *)piVar2[3] == 4) {
      if (piVar2 != (int *)0x0) goto LAB_0002e6e2;
      break;
    }
    piVar2 = (int *)*piVar2;
  } while (piVar2 != (int *)0x0);
  piVar2 = (int *)GUI_DEVICE__GetpDriver((uint)*(byte *)(*DAT_0002e724 + 0x11));
  if (piVar2 == (int *)0x0) {
    return 0;
  }
LAB_0002e6e2:
  iVar1 = (**(code **)(piVar2[3] + 0x2c))(piVar2,1);
  if (iVar1 != 0) {
    (**(code **)(piVar2[4] + 8))();
    uVar3 = GUI_MEMDEV_CreateEx(param_1,param_2,param_3,param_4);
  }
  GUI_Unlock();
  return uVar3;
}

// ===== 0002e730 GUI_MEMDEV_GetXSize

/* exact 1.00 from 0x08023b38 */

int GUI_MEMDEV_GetXSize(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int local_10;
  
  iVar1 = 0;
  local_10 = param_4;
  GUI_Lock();
  if (param_1 == 0) {
    param_1 = *(int *)(*DAT_0002e760 + 0x98);
    if (param_1 == 0) goto LAB_0002e758;
  }
  local_10 = GUI_ALLOC_LockH(param_1);
  iVar1 = (int)*(short *)(local_10 + 10);
  GUI_ALLOC_UnlockH(&local_10);
LAB_0002e758:
  GUI_Unlock();
  return iVar1;
}

// ===== 0002e764 GUI_MEMDEV_ReduceYSize

/* exact 1.00 from 0x08023b6c */

void GUI_MEMDEV_ReduceYSize(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int iStack_10;
  
  if (param_1 == 0) {
    param_1 = *(int *)(*DAT_0002e7a0 + 0x98);
    if (param_1 == 0) {
      return;
    }
  }
  iStack_10 = param_4;
  GUI_Lock();
  iStack_10 = GUI_ALLOC_LockH(param_1);
  if (*(short *)(iStack_10 + 10) < param_2) {
    param_2 = (int)*(short *)(iStack_10 + 10);
  }
  *(short *)(iStack_10 + 10) = (short)param_2;
  GUI_ALLOC_UnlockH(&iStack_10);
  GUI_Unlock();
  return;
}

// ===== 0002e7a4 GUI_MEMDEV_SetOrg

/* exact 1.00 from 0x08023bac */

void GUI_MEMDEV_SetOrg(int param_1,undefined2 param_2,undefined2 param_3)

{
  short sVar1;
  short sVar2;
  int iStack_18;
  undefined2 *puStack_14;
  
  if ((param_1 == 0) && (param_1 = *(int *)(*DAT_0002e810 + 0x98), param_1 == 0)) {
    return;
  }
  GUI_Lock();
  iStack_18 = GUI_ALLOC_LockH(param_1);
  *(undefined2 *)(iStack_18 + 6) = param_3;
  *(undefined2 *)(iStack_18 + 4) = param_2;
  GUI_DEVICE_Select();
  if (*(int *)(iStack_18 + 0x14) != 0) {
    puStack_14 = (undefined2 *)GUI_ALLOC_LockH();
    sVar1 = *(short *)(iStack_18 + 8);
    puStack_14[2] = sVar1;
    sVar2 = *(short *)(iStack_18 + 10);
    puStack_14[3] = sVar2;
    if (sVar1 != 0 && sVar2 != 0) {
      *puStack_14 = param_2;
      puStack_14[1] = param_3;
    }
    GUI_ALLOC_UnlockH(&puStack_14);
  }
  GUI_ALLOC_UnlockH(&iStack_18);
  GUI_Unlock();
  return;
}

// ===== 0002e814 GUI_MEMDEV_Clear

/* exact 1.00 from 0x08023c1c */

void GUI_MEMDEV_Clear(int param_1)

{
  int iVar1;
  int iStack_10;
  int iStack_c;
  
  if ((param_1 == 0) && (param_1 = *(int *)(*DAT_0002e860 + 0x98), param_1 == 0)) {
    return;
  }
  GUI_Lock();
  iStack_10 = GUI_ALLOC_LockH(param_1);
  iVar1 = *(int *)(iStack_10 + 0x14);
  GUI_ALLOC_UnlockH(&iStack_10);
  if (iVar1 != 0) {
    iStack_c = GUI_ALLOC_LockH(iVar1);
    (**(code **)(*(int *)(iStack_c + 8) + 8))();
    GUI_ALLOC_UnlockH(&iStack_c);
  }
  GUI_Unlock();
  return;
}

// ===== 0002e864 GUI_MEMDEV_CopyToLCD

/* callgraph 1.00 from 0x08023c6c */

void GUI_MEMDEV_CopyToLCD(undefined4 param_1)

{
  GUI_MEMDEV_CopyToLCDAt(param_1,DAT_0002e86c,DAT_0002e86c);
  return;
}

// ===== 0002e870 WM__PaintWindowAndOverlays

/* exact 1.00 from 0x08023c78 */

void WM__PaintWindowAndOverlays(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  code *pcVar4;
  int unaff_r4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  bool bVar9;
  int local_40;
  int local_3c;
  int local_38;
  short *local_34;
  int local_30;
  undefined4 local_28;
  
  local_28 = param_1;
  local_40 = GUI_ALLOC_LockH(param_1);
  iVar2 = DAT_0002e9a4;
  piVar1 = DAT_0002e9a0;
  bVar9 = (*(byte *)(local_40 + 0x28) & 2) != 0;
  if (bVar9) {
    unaff_r4 = *(int *)(local_40 + 0x1c);
  }
  if (bVar9 && unaff_r4 != 0) {
    do {
      local_3c = GUI_ALLOC_LockH(unaff_r4);
      if (((~*(uint *)(local_3c + 0x28) & 3) == 0) &&
         (iVar3 = GUI_RectsIntersect(local_3c,local_40 + 8), iVar3 != 0)) {
        uVar5 = *(undefined4 *)(local_40 + 8);
        uVar6 = *(undefined4 *)(local_40 + 0xc);
        GUI_ALLOC_UnlockH(&local_40);
        GUI_ALLOC_UnlockH(&local_3c);
        local_38 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x48));
        local_34 = (short *)GUI_ALLOC_LockH(unaff_r4);
        iVar3 = GUI_RectsIntersect(local_38 + 8,local_34);
        if (iVar3 == 0) {
          GUI_ALLOC_UnlockH(&local_38);
          GUI_ALLOC_UnlockH(&local_34);
        }
        else {
          uVar8 = *(undefined4 *)(*piVar1 + 0x4c);
          uVar7 = *(undefined4 *)(*piVar1 + 0x50);
          GUI__IntersectRects(local_34 + 4,local_34,local_38 + 8);
          GUI_ALLOC_UnlockH(&local_38);
          *(int *)(iVar2 + 0x28) = unaff_r4;
          iVar3 = *piVar1;
          *(int *)(iVar3 + 0x4c) = (int)*local_34;
          *(int *)(iVar3 + 0x50) = (int)local_34[1];
          GUI_ALLOC_UnlockH(&local_34);
          local_30 = unaff_r4;
          iVar3 = WM_H2P(unaff_r4);
          if ((*(uint *)(iVar3 + 0x28) & 0x10000) == 0) {
            pcVar4 = DAT_0002e9a8;
          }
          else {
            pcVar4 = DAT_0002e9ac;
          }
          (*pcVar4)(local_30);
          *(undefined4 *)(iVar2 + 0x28) = 0;
          iVar3 = *piVar1;
          *(undefined4 *)(iVar3 + 0x4c) = uVar8;
          *(undefined4 *)(iVar3 + 0x50) = uVar7;
          local_3c = WM_H2P(unaff_r4);
          WM__PaintWindowAndOverlays(unaff_r4);
          local_3c = WM_H2P(unaff_r4);
          local_40 = WM_H2P(local_28);
        }
        local_40 = GUI_ALLOC_LockH(local_28);
        local_3c = GUI_ALLOC_LockH(unaff_r4);
        *(undefined4 *)(local_40 + 8) = uVar5;
        *(undefined4 *)(local_40 + 0xc) = uVar6;
      }
      unaff_r4 = *(int *)(local_3c + 0x20);
      GUI_ALLOC_UnlockH(&local_3c);
    } while (unaff_r4 != 0);
  }
  GUI_ALLOC_UnlockH(&local_40);
  return;
}

// ===== 0002ec10 frag_0002ec10

/* compiler fragment; callers:  */

void frag_0002ec10(undefined4 param_1,int param_2)

{
  *(undefined4 *)(param_2 + 0x14) = param_1;
  return;
}

// ===== 0002ec18 frag_0002ec18

/* compiler fragment; callers:  */

void frag_0002ec18(void)

{
  int unaff_r6;
  
  *(uint *)(*(int *)(unaff_r6 + 0xc) + 4) = *(uint *)(*(int *)(unaff_r6 + 0xc) + 4) & 0xfffffffe;
  return;
}

// ===== 000308a4 GUI_MEMDEV__DrawBitmapLL

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x08029910 */

void GUI_MEMDEV__DrawBitmapLL
               (int param_1,int param_2,int param_3,uint param_4,int param_5,int param_6,int param_7
               ,uint *param_8,uint param_9,int param_10)

{
  int *piVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  byte bVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint *puVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  bool bVar16;
  int iStack_7c;
  int iStack_78;
  int *piStack_68;
  uint *puStack_64;
  int iStack_60;
  int iStack_5c;
  int aiStack_54 [2];
  int iStack_4c;
  uint uStack_48;
  uint uStack_44;
  uint uStack_40;
  uint uStack_3c;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  uint uStack_28;
  
  piVar1 = DAT_00030e10;
  if (*(int *)(*DAT_00030e10 + 0x98) == 0) {
    return;
  }
  iStack_34 = param_1;
  iStack_30 = param_2;
  iStack_2c = param_3;
  uStack_28 = param_4;
  piStack_68 = (int *)GUI_ALLOC_LockH();
  aiStack_54[0] = 0;
  if (piStack_68[5] != 0) {
    aiStack_54[0] = GUI_ALLOC_LockH();
  }
  iStack_60 = piStack_68[3];
  GUI_ALLOC_UnlockH(&piStack_68);
  iStack_30 = param_9 + param_2;
  if ((aiStack_54[0] != 0) && ((*(byte *)(*piVar1 + 0x10) & 2) == 0)) {
    GUI__DrawPixelsRepeat(aiStack_54[0],iStack_30,iStack_2c,uStack_28);
  }
  iVar15 = iStack_2c;
  iVar13 = iStack_30;
  iStack_7c = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar8 = (uint *)((iVar15 - *(short *)(iStack_7c + 6)) * *(int *)(iStack_7c + 0xc) +
                    iStack_7c + 0x18 + iVar13 * 4 + *(short *)(iStack_7c + 4) * -4);
  GUI_ALLOC_UnlockH(&iStack_7c);
  puStack_64 = puVar8;
  if (param_6 < 0x18) {
    if (param_6 == 0x10) {
      iVar13 = 0;
      if (0 < param_5) {
        do {
          uVar11 = uStack_28;
          iVar9 = iStack_30;
          iVar15 = aiStack_54[0];
          puVar8 = puStack_64;
          iVar14 = iVar13 + iStack_2c;
          puVar12 = param_8;
          if (aiStack_54[0] != 0) {
            (**(code **)(*(int *)(aiStack_54[0] + 8) + 4))(aiStack_54[0],iStack_30,iVar14,uStack_28)
            ;
          }
          do {
            uVar2 = (**(code **)(*(int *)(param_1 + 0x10) + 4))((short)*puVar12);
            *puVar8 = uVar2;
            if (iVar15 != 0) {
              (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar9,iVar14);
            }
            uVar11 = uVar11 - 1;
            iVar9 = iVar9 + 1;
            puVar12 = (uint *)((int)puVar12 + 2);
            puVar8 = puVar8 + 1;
          } while (uVar11 != 0);
          param_8 = (uint *)((int)param_8 + param_7);
          puStack_64 = (uint *)(iStack_60 + (int)puStack_64);
          iVar13 = iVar13 + 1;
        } while (iVar13 < param_5);
      }
      if (aiStack_54[0] == 0) {
        return;
      }
    }
    else if (param_6 == 8) {
      iVar13 = 0;
      if (0 < param_5) {
        do {
          iVar15 = aiStack_54[0];
          if (param_10 == 0) {
            iVar9 = iVar13 + iStack_2c;
            if ((*(byte *)(*piVar1 + 0x10) & 3) == 0) {
              queue_frag_memcpy_thunk(puStack_64,param_8,uStack_28);
            }
            else {
              puVar8 = puStack_64;
              puVar12 = param_8;
              uVar11 = uStack_28;
              iVar14 = iStack_30;
              if ((*(byte *)(*piVar1 + 0x10) & 3) == 2) {
                do {
                  uVar2 = (uint)(byte)*puVar12;
                  if (uVar2 != 0) {
                    *puVar8 = uVar2;
                  }
                  if (uVar2 != 0 && iVar15 != 0) {
                    (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar14,iVar9);
                  }
                  puVar8 = puVar8 + 1;
                  puVar12 = (uint *)((int)puVar12 + 1);
                  uVar11 = uVar11 - 1;
                  iVar14 = iVar14 + 1;
                } while (uVar11 != 0);
              }
            }
          }
          else {
            iVar9 = iVar13 + iStack_2c;
            if ((*(byte *)(*piVar1 + 0x10) & 3) == 0) {
              uVar11 = uStack_28;
              if ((int)uStack_28 < 2) {
                uVar11 = 1;
              }
              puVar12 = puStack_64 + -1;
              puVar8 = (uint *)((int)param_8 + -1);
              if ((uVar11 & 1) != 0) {
                *puStack_64 = *(uint *)(param_10 + (uint)(byte)*param_8 * 4);
                puVar12 = puStack_64;
                puVar8 = param_8;
              }
              for (iVar15 = (int)uVar11 >> 1; iVar15 != 0; iVar15 = iVar15 + -1) {
                puVar12[1] = *(uint *)(param_10 + (uint)*(byte *)((int)puVar8 + 1) * 4);
                puVar8 = (uint *)((int)puVar8 + 2);
                puVar12 = puVar12 + 2;
                *puVar12 = *(uint *)(param_10 + (uint)*(byte *)puVar8 * 4);
              }
            }
            else {
              puVar8 = param_8;
              uVar11 = uStack_28;
              puVar12 = puStack_64;
              iVar14 = iStack_30;
              if ((*(byte *)(*piVar1 + 0x10) & 3) == 2) {
                do {
                  if (((byte)*puVar8 != 0) &&
                     (*puVar12 = *(uint *)(param_10 + (uint)(byte)*puVar8 * 4), iVar15 != 0)) {
                    (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar14,iVar9);
                  }
                  puVar8 = (uint *)((int)puVar8 + 1);
                  uVar11 = uVar11 - 1;
                  puVar12 = puVar12 + 1;
                  iVar14 = iVar14 + 1;
                } while (uVar11 != 0);
              }
            }
          }
          param_8 = (uint *)((int)param_8 + param_7);
          puStack_64 = (uint *)((int)puStack_64 + iStack_60);
          iVar13 = iVar13 + 1;
        } while (iVar13 < param_5);
      }
      if (aiStack_54[0] == 0) {
        return;
      }
    }
    else {
      if (param_10 == 0) {
        param_10 = DAT_00030e14;
      }
      iStack_4c = 0;
      if (0 < param_5) {
        uStack_3c = 4 - param_9;
        uStack_40 = param_9 << 1;
        uStack_44 = 2 - param_9;
        uStack_48 = param_9 << 2;
        do {
          uVar11 = uStack_28;
          iVar13 = iStack_30;
          iVar15 = aiStack_54[0];
          puVar8 = puStack_64;
          piVar1 = DAT_00030e10;
          if (param_6 == 1) {
            piStack_68 = (int *)GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00030e10 + 0x98));
            uVar2 = uStack_28;
            iVar15 = aiStack_54[0];
            puVar8 = puStack_64;
            iVar13 = DAT_00030e18;
            iStack_5c = iStack_2c + iStack_4c;
            uVar4 = 8 - param_9;
            uVar11 = (uint)(*(byte *)(DAT_00030e18 + (uint)(byte)*param_8) >> (param_9 & 0xff));
            bVar5 = *(byte *)(*piVar1 + 0x10) & 3;
            if ((*(byte *)(*piVar1 + 0x10) & 3) == 0) {
              puVar12 = puStack_64;
              puVar8 = param_8;
              while( true ) {
                if (uVar2 < uVar4) {
                  uVar4 = uVar2;
                }
                uVar2 = uVar2 - uVar4;
                puVar3 = puVar12;
                if (uVar4 < 0x80000000) {
                  if ((int)uVar4 < 2) {
                    uVar4 = 1;
                  }
                  puVar3 = puVar12 + -1;
                  if ((uVar4 & 1) != 0) {
                    uVar6 = uVar11 & 1;
                    uVar11 = uVar11 >> 1;
                    *puVar12 = *(uint *)(param_10 + uVar6 * 4);
                    puVar3 = puVar12;
                  }
                  for (iVar15 = (int)uVar4 >> 1; iVar15 != 0; iVar15 = iVar15 + -1) {
                    puVar3[1] = *(uint *)(param_10 + (uVar11 & 1) * 4);
                    puVar3 = puVar3 + 2;
                    *puVar3 = *(uint *)(param_10 + (uVar11 >> 1 & 1) * 4);
                    uVar11 = uVar11 >> 2;
                  }
                  puVar12 = puVar12 + uVar4;
                }
                else {
                  do {
                    uVar6 = uVar11 & 1;
                    uVar11 = uVar11 >> 1;
                    puVar12 = puVar3 + 1;
                    *puVar3 = *(uint *)(param_10 + uVar6 * 4);
                    uVar4 = uVar4 - 1;
                    puVar3 = puVar12;
                  } while (uVar4 != 0);
                }
                if (uVar2 == 0) break;
                puVar8 = (uint *)((int)puVar8 + 1);
                uVar4 = 8;
                uVar11 = (uint)*(byte *)(iVar13 + (uint)*(byte *)puVar8);
              }
            }
            else {
              if (bVar5 != 1) {
                if (bVar5 == 2) {
                  uVar6 = *(uint *)(param_10 + 4);
                  puVar12 = puStack_64;
                  puVar8 = param_8;
                  iVar13 = iStack_30;
                  do {
                    if (uVar2 < uVar4) {
                      uVar4 = uVar2;
                    }
                    uVar2 = uVar2 - uVar4;
                    if (iVar15 == 0) {
                      for (; uVar11 != 0; uVar11 = uVar11 >> 1) {
                        if ((uVar11 & 1) != 0) {
                          *puVar12 = uVar6;
                        }
                        uVar4 = uVar4 - 1;
                        puVar12 = puVar12 + 1;
                        if (uVar4 == 0) goto LAB_00030d36;
                      }
                      puVar12 = puVar12 + uVar4;
                    }
                    else {
                      for (; uVar11 != 0; uVar11 = uVar11 >> 1) {
                        if ((uVar11 & 1) != 0) {
                          (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13,iStack_5c);
                          *puVar12 = uVar6;
                        }
                        uVar4 = uVar4 - 1;
                        puVar12 = puVar12 + 1;
                        iVar13 = iVar13 + 1;
                        if (uVar4 == 0) goto LAB_00030d36;
                      }
                      puVar12 = puVar12 + uVar4;
                      iVar13 = iVar13 + uVar4;
                    }
LAB_00030d36:
                    if (uVar2 == 0) goto LAB_00030d98;
                    puVar8 = (uint *)((int)puVar8 + 1);
                    uVar4 = 8;
                    uVar11 = (uint)*(byte *)(DAT_00030e18 + (uint)*(byte *)puVar8);
                  } while( true );
                }
                if (bVar5 != 3) goto LAB_00030d98;
              }
              uVar6 = (**(code **)(*(int *)(*piStack_68 + 0x10) + 8))();
              iVar13 = DAT_00030e18;
              puVar12 = param_8;
              while( true ) {
                if (uVar2 < uVar4) {
                  uVar4 = uVar2;
                }
                uVar2 = uVar2 - uVar4;
                if (uVar4 < 0x80000000) {
                  if ((int)uVar4 < 2) {
                    uVar4 = 1;
                  }
                  puVar3 = puVar8;
                  uVar10 = uVar4;
                  do {
                    if ((uVar11 & 1) != 0) {
                      *puVar3 = *puVar3 ^ uVar6;
                    }
                    uVar11 = uVar11 >> 1;
                    puVar3 = puVar3 + 1;
                    uVar10 = uVar10 - 1;
                  } while (uVar10 != 0);
                  puVar8 = puVar8 + uVar4;
                }
                else {
                  do {
                    if ((uVar11 & 1) != 0) {
                      *puVar8 = *puVar8 ^ uVar6;
                    }
                    uVar11 = uVar11 >> 1;
                    uVar4 = uVar4 - 1;
                    puVar8 = puVar8 + 1;
                  } while (uVar4 != 0);
                }
                if (uVar2 == 0) break;
                puVar12 = (uint *)((int)puVar12 + 1);
                uVar4 = 8;
                uVar11 = (uint)*(byte *)(iVar13 + (uint)*(byte *)puVar12);
              }
            }
LAB_00030d98:
            GUI_ALLOC_UnlockH(&piStack_68);
          }
          else if (param_6 == 2) {
            iStack_78 = iStack_4c + iStack_2c;
            uVar4 = uStack_3c & 0xff;
            uVar11 = (uint)(byte)*param_8 << (uStack_40 & 0xff) & 0xff;
            bVar5 = *(byte *)(*DAT_00030e10 + 0x10) & 3;
            uVar2 = uStack_28;
            puVar12 = puStack_64;
            puVar8 = param_8;
            if ((*(byte *)(*DAT_00030e10 + 0x10) & 3) == 0) {
              while( true ) {
                if ((int)uVar2 < (int)uVar4) {
                  uVar4 = uVar2 & 0xff;
                }
                uVar2 = uVar2 - uVar4;
                if (uVar4 < 2) {
                  uVar4 = 1;
                }
                puVar3 = puVar12 + -1;
                if ((uVar4 & 1) != 0) {
                  *puVar12 = *(uint *)(param_10 + (uVar11 >> 6) * 4);
                  uVar11 = (uVar11 & 0x3f) << 2;
                  puVar3 = puVar12;
                }
                for (iVar13 = (int)uVar4 >> 1; iVar13 != 0; iVar13 = iVar13 + -1) {
                  puVar3[1] = *(uint *)(param_10 + (uVar11 >> 6) * 4);
                  uVar6 = uVar11 & 0x3f;
                  uVar11 = (uVar11 & 0xf) << 4;
                  puVar3 = puVar3 + 2;
                  *puVar3 = *(uint *)(param_10 + (uVar6 >> 4) * 4);
                }
                puVar12 = puVar12 + uVar4;
                if (uVar2 == 0) break;
                uVar4 = 4;
                puVar8 = (uint *)((int)puVar8 + 1);
                uVar11 = (uint)*(byte *)puVar8;
              }
            }
            else if (bVar5 == 1) {
              while( true ) {
                if ((int)uVar2 < (int)uVar4) {
                  uVar4 = uVar2 & 0xff;
                }
                uVar2 = uVar2 - uVar4;
                if (uVar4 < 2) {
                  uVar4 = 1;
                }
                uVar6 = uVar4;
                puVar3 = puVar12;
                do {
                  if ((uVar11 & 0xc0) != 0) {
                    *puVar3 = *puVar3 ^ 0xff;
                  }
                  uVar11 = (uVar11 & 0x3f) << 2;
                  uVar6 = uVar6 - 1;
                  puVar3 = puVar3 + 1;
                } while (uVar6 != 0);
                puVar12 = puVar12 + uVar4;
                if (uVar2 == 0) break;
                uVar4 = 4;
                puVar8 = (uint *)((int)puVar8 + 1);
                uVar11 = (uint)*(byte *)puVar8;
              }
            }
            else if (bVar5 == 2) {
              while( true ) {
                if ((int)uVar2 < (int)uVar4) {
                  uVar4 = uVar2 & 0xff;
                }
                uVar2 = uVar2 - uVar4;
                do {
                  if (((uVar11 & 0xc0) != 0) &&
                     (*puVar12 = *(uint *)(param_10 + (uVar11 >> 6) * 4), iVar15 != 0)) {
                    (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13,iStack_78);
                  }
                  uVar11 = (uVar11 & 0x3f) << 2;
                  puVar12 = puVar12 + 1;
                  iVar13 = iVar13 + 1;
                  uVar4 = uVar4 - 1 & 0xff;
                } while (uVar4 != 0);
                if (uVar2 == 0) break;
                uVar4 = 4;
                puVar8 = (uint *)((int)puVar8 + 1);
                uVar11 = (uint)*(byte *)puVar8;
              }
            }
          }
          else if (param_6 == 4) {
            iVar9 = iStack_4c + iStack_2c;
            uVar6 = uStack_44 & 0xff;
            uVar4 = (uint)(byte)*param_8 << (uStack_48 & 0xff);
            uVar2 = uVar4 & 0xff;
            bVar5 = *(byte *)(*DAT_000310c4 + 0x10) & 3;
            if ((*(byte *)(*DAT_000310c4 + 0x10) & 3) == 0) {
              puVar12 = puStack_64;
              puVar8 = param_8;
              if (param_9 != 0) {
                uVar11 = uStack_28 - 1;
                puVar12 = puStack_64 + 1;
                *puStack_64 = *(uint *)(param_10 + (uVar2 >> 4) * 4);
                puVar8 = (uint *)((int)param_8 + 1);
                uVar2 = (uint)*(byte *)puVar8;
              }
              if (1 < (int)uVar11) {
                iVar13 = (int)uVar11 >> 1;
                uVar11 = uVar11 & 1;
                if (iVar13 < 2) {
                  iVar13 = 1;
                }
                iVar15 = iVar13;
                puVar3 = puVar12;
                do {
                  puVar8 = (uint *)((int)puVar8 + 1);
                  iVar15 = iVar15 + -1;
                  puVar7 = puVar3 + 1;
                  *puVar3 = *(uint *)(param_10 + (uVar2 >> 4) * 4);
                  puVar3 = puVar3 + 2;
                  *puVar7 = *(uint *)(param_10 + (uVar2 & 0xf) * 4);
                  uVar2 = (uint)*(byte *)puVar8;
                } while (iVar15 != 0);
                puVar12 = puVar12 + iVar13 * 2;
              }
              if (uVar11 != 0) {
                *puVar12 = *(uint *)(param_10 + (uVar2 >> 4) * 4);
              }
            }
            else {
              puVar12 = param_8;
              if (bVar5 == 1) {
                while( true ) {
                  if ((int)uVar11 < (int)uVar6) {
                    uVar6 = uVar11 & 0xff;
                  }
                  uVar11 = uVar11 - uVar6;
                  if (uVar6 < 2) {
                    uVar6 = 1;
                  }
                  uVar4 = uVar6;
                  puVar3 = puVar8;
                  do {
                    if ((uVar2 & 0xc0) != 0) {
                      *puVar3 = *puVar3 ^ 0xff;
                    }
                    uVar2 = (uVar2 & 0xf) << 4;
                    uVar4 = uVar4 - 1;
                    puVar3 = puVar3 + 1;
                  } while (uVar4 != 0);
                  puVar8 = puVar8 + uVar6;
                  if (uVar11 == 0) break;
                  uVar6 = 2;
                  uVar2 = (uint)*(byte *)((int)puVar12 + 1);
                  puVar12 = (uint *)((int)puVar12 + 1);
                }
              }
              else if (bVar5 == 2) {
                uVar6 = param_9;
                if (param_9 != 0) {
                  if ((uVar4 & 0xf0) != 0) {
                    uVar6 = *(uint *)(param_10 + (uVar2 >> 4) * 4);
                    *puStack_64 = uVar6;
                    if (aiStack_54[0] != 0) {
                      uVar6 = (*(code *)**(undefined4 **)(aiStack_54[0] + 8))
                                        (aiStack_54[0],iStack_30,iVar9);
                    }
                  }
                  puVar12 = (uint *)((int)param_8 + 1);
                  uVar2 = (uint)*(byte *)puVar12;
                  puVar8 = puVar8 + 1;
                  uVar11 = uVar11 - 1;
                  iVar13 = iVar13 + 1;
                }
                for (; 1 < (int)uVar11; uVar11 = uVar11 - 2) {
                  if (((uVar2 & 0xf0) != 0) &&
                     (*puVar8 = *(uint *)(param_10 + (uVar2 >> 4) * 4), iVar15 != 0)) {
                    (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13,iVar9);
                  }
                  uVar6 = 0;
                  if ((uVar2 & 0xf) != 0) {
                    uVar6 = *(uint *)(param_10 + (uVar2 & 0xf) * 4);
                    puVar8[1] = uVar6;
                    if (iVar15 != 0) {
                      uVar6 = (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13 + 1,iVar9);
                    }
                  }
                  uVar2 = (uint)*(byte *)((int)puVar12 + 1);
                  puVar8 = puVar8 + 2;
                  puVar12 = (uint *)((int)puVar12 + 1);
                  iVar13 = iVar13 + 2;
                }
                bVar16 = uVar11 == 0;
                if (!bVar16) {
                  uVar6 = uVar2 >> 4;
                  bVar16 = uVar6 == 0;
                }
                if ((!bVar16) && (*puVar8 = *(uint *)(param_10 + uVar6 * 4), iVar15 != 0)) {
                  (*(code *)**(undefined4 **)(iVar15 + 8))(iVar15,iVar13,iVar9);
                }
              }
            }
          }
          param_8 = (uint *)((int)param_8 + param_7);
          puStack_64 = (uint *)((int)puStack_64 + iStack_60);
          iStack_4c = iStack_4c + 1;
        } while (iStack_4c < param_5);
      }
      if (aiStack_54[0] == 0) {
        return;
      }
    }
  }
  else {
    iVar13 = 0;
    if (0 < param_5) {
      iVar15 = uStack_28 << 2;
      do {
        uVar11 = uStack_28;
        puVar8 = puStack_64;
        if (aiStack_54[0] != 0) {
          (**(code **)(*(int *)(aiStack_54[0] + 8) + 4))
                    (aiStack_54[0],iStack_30,iStack_2c + iVar13,uStack_28);
        }
        if (*(int *)(*(int *)(param_1 + 0x10) + 0xc) == 0) {
          uVar2 = (**(code **)(*(int *)(param_1 + 0x10) + 4))(0);
          puVar12 = param_8;
          do {
            iVar9 = 0;
            puVar3 = puVar12;
            uVar4 = uVar11;
            do {
              uVar4 = uVar4 - 1;
              if (*puVar3 >> 0x18 != uVar2 >> 0x18) break;
              iVar9 = iVar9 + 1;
              puVar3 = puVar3 + 1;
            } while (uVar4 != 0);
            if (iVar9 == 0) {
              uVar4 = *puVar12 >> 0x18;
              if (uVar4 < 0xff) {
                uVar4 = GUI__MixColors(*puVar12,*puVar8,0xff - uVar4);
                *puVar8 = uVar4;
              }
              uVar11 = uVar11 - 1;
              puVar12 = puVar12 + 1;
              puVar8 = puVar8 + 1;
            }
            else {
              queue_frag_memcpy_thunk(puVar8,puVar12,iVar9 << 2);
              puVar8 = puVar8 + iVar9;
              puVar12 = puVar12 + iVar9;
              uVar11 = uVar11 - iVar9;
            }
          } while (uVar11 != 0);
        }
        else {
          queue_frag_memcpy_thunk(puVar8,param_8,iVar15);
        }
        param_8 = (uint *)((int)param_8 + param_7);
        puStack_64 = (uint *)(iStack_60 + (int)puStack_64);
        iVar13 = iVar13 + 1;
      } while (iVar13 < param_5);
    }
    if (aiStack_54[0] == 0) {
      return;
    }
  }
  GUI_ALLOC_UnlockH(aiStack_54);
  return;
}

// ===== 000310c8 GUI__DrawPixelsRepeat

/* exact 1.00 from 0x0802a134 */

void GUI__DrawPixelsRepeat
               (int param_1,undefined4 param_2,int param_3,undefined4 param_4,int param_5)

{
  do {
    (**(code **)(*(int *)(param_1 + 8) + 4))(param_1,param_2,param_3,param_4);
    param_5 = param_5 + -1;
    param_3 = param_3 + 1;
  } while (param_5 != 0);
  return;
}

// ===== 000310f0 GUI__MixColors

/* callgraph 0.77 from 0x0802a15c */

uint GUI__MixColors(uint param_1,uint param_2,int param_3)

{
  int iVar1;
  
  if ((~param_2 & 0xff000000) == 0) {
    return param_1;
  }
  iVar1 = 0xff - param_3;
  return ((int)(short)(ushort)(byte)(param_2 >> 0x18) * (int)(short)iVar1 +
         (int)(short)(ushort)(byte)(param_1 >> 0x18) * (int)(short)param_3) * 0x10000 & 0xff000000U
         | (param_2 & 0xff00) * iVar1 + param_3 * (param_1 & 0xff00) >> 8 & 0xff00 |
           ((int)(short)((ushort)param_2 & 0xff) * (int)(short)iVar1 +
            (int)(short)((ushort)param_1 & 0xff) * (int)(short)param_3 & 0xffffU) >> 8 |
           (param_2 & 0xff0000) * iVar1 + param_3 * (param_1 & 0xff0000) >> 8 & 0xff0000;
}

// ===== 0003115c GUI_MEMDEV__DrawBitmapAlpha

/* exact 1.00 from 0x0802a1c8 */

void GUI_MEMDEV__DrawBitmapAlpha
               (int param_1,int param_2,int param_3,uint param_4,int param_5,int param_6,int param_7
               ,byte *param_8,uint param_9,int param_10)

{
  byte bVar1;
  int *piVar2;
  ushort uVar3;
  ushort *puVar4;
  ushort *puVar5;
  byte bVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  ushort *puVar10;
  byte *pbVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  bool bVar18;
  int local_80;
  int local_7c;
  int local_78;
  int local_6c;
  ushort *local_68;
  int local_64 [2];
  int local_5c;
  int local_58;
  int local_50;
  uint local_4c;
  uint local_48;
  uint local_44;
  uint local_40;
  int local_34;
  int local_30;
  int iStack_2c;
  uint local_28;
  
  piVar2 = DAT_00031560;
  local_34 = param_1;
  local_30 = param_2;
  iStack_2c = param_3;
  local_28 = param_4;
  local_64[0] = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00031560 + 0x98));
  local_50 = 0;
  if (*(int *)(local_64[0] + 0x14) != 0) {
    local_50 = GUI_ALLOC_LockH();
  }
  local_5c = *(int *)(local_64[0] + 0xc);
  GUI_ALLOC_UnlockH(local_64);
  local_30 = param_9 + param_2;
  if ((local_50 != 0) && ((*(byte *)(*piVar2 + 0x10) & 3) == 0)) {
    GUI__DrawPixelsRepeat(local_50,local_30,iStack_2c,local_28);
  }
  iVar9 = iStack_2c;
  iVar15 = local_30;
  local_80 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar2 + 0x98));
  puVar10 = (ushort *)
            ((iVar9 - *(short *)(local_80 + 6)) * *(int *)(local_80 + 0xc) + local_80 + 0x18 +
             iVar15 * 2 + *(short *)(local_80 + 4) * -2);
  GUI_ALLOC_UnlockH(&local_80);
  local_68 = puVar10;
  if (param_6 == 0x10) {
    iVar15 = 0;
    if (0 < param_5) {
      iVar9 = local_28 << 1;
      do {
        uVar13 = local_28;
        iVar14 = local_30;
        iVar17 = local_50;
        iVar16 = iVar15 + iStack_2c;
        if ((param_8 != (byte *)0x0 && local_68 != (ushort *)0x0) &&
           (queue_frag_memcpy_thunk(local_68,param_8,iVar9), iVar17 != 0)) {
          (**(code **)(*(int *)(iVar17 + 8) + 4))(iVar17,iVar14,iVar16,uVar13);
        }
        param_8 = param_8 + param_7;
        iVar15 = iVar15 + 1;
        local_68 = (ushort *)((int)local_68 + local_5c);
      } while (iVar15 < param_5);
    }
    if (local_50 == 0) {
      return;
    }
  }
  else if (param_6 < 0x18) {
    if (param_6 == 8) {
      iVar15 = 0;
      if (0 < param_5) {
        local_6c = local_28 - 1;
        do {
          iVar9 = local_50;
          iVar17 = iVar15 + iStack_2c;
          if (param_10 == 0) {
            if ((*(byte *)(*piVar2 + 0x10) & 3) == 0) {
              queue_frag_memcpy_thunk(local_68,param_8,local_28);
            }
            else {
              puVar10 = local_68;
              pbVar11 = param_8;
              uVar13 = local_28;
              iVar14 = local_30;
              if ((*(byte *)(*piVar2 + 0x10) & 3) == 2) {
                do {
                  bVar6 = *pbVar11;
                  if (bVar6 != 0) {
                    *puVar10 = (ushort)bVar6;
                  }
                  if (bVar6 != 0 && iVar9 != 0) {
                    (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar14,iVar17);
                  }
                  puVar10 = puVar10 + 1;
                  pbVar11 = pbVar11 + 1;
                  uVar13 = uVar13 - 1;
                  iVar14 = iVar14 + 1;
                } while (uVar13 != 0);
              }
            }
          }
          else if ((*(byte *)(*piVar2 + 0x10) & 3) == 0) {
            if ((int)local_28 < 2) {
              iVar9 = 0;
            }
            else {
              if (0 < local_6c) {
                puVar10 = local_68 + -1;
                pbVar11 = param_8 + -1;
                if ((local_28 & 1) == 0) {
                  *local_68 = *(ushort *)(param_10 + (uint)*param_8 * 4);
                  puVar10 = local_68;
                  pbVar11 = param_8;
                }
                bVar6 = pbVar11[1];
                for (iVar9 = local_6c >> 1; iVar9 != 0; iVar9 = iVar9 + -1) {
                  bVar1 = pbVar11[2];
                  puVar10[1] = *(ushort *)(param_10 + (uint)bVar6 * 4);
                  bVar6 = pbVar11[3];
                  puVar10 = puVar10 + 2;
                  *puVar10 = *(ushort *)(param_10 + (uint)bVar1 * 4);
                  pbVar11 = pbVar11 + 2;
                }
              }
              iVar9 = local_28 - 1;
              if (iVar9 < 0) goto LAB_00031442;
            }
            local_68[iVar9] = *(ushort *)(param_10 + (uint)param_8[iVar9] * 4);
          }
          else {
            uVar13 = local_28;
            pbVar11 = param_8;
            puVar10 = local_68;
            iVar14 = local_30;
            if ((*(byte *)(*piVar2 + 0x10) & 3) == 2) {
              do {
                if ((*pbVar11 != 0) &&
                   (*puVar10 = *(ushort *)(param_10 + (uint)*pbVar11 * 4), iVar9 != 0)) {
                  (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar14,iVar17);
                }
                uVar13 = uVar13 - 1;
                pbVar11 = pbVar11 + 1;
                puVar10 = puVar10 + 1;
                iVar14 = iVar14 + 1;
              } while (uVar13 != 0);
            }
          }
LAB_00031442:
          param_8 = param_8 + param_7;
          iVar15 = iVar15 + 1;
          local_68 = (ushort *)((int)local_68 + local_5c);
        } while (iVar15 < param_5);
      }
      if (local_50 == 0) {
        return;
      }
    }
    else {
      if (param_10 == 0) {
        param_10 = DAT_00031564;
      }
      local_58 = 0;
      if (0 < param_5) {
        local_40 = 4 - param_9;
        local_44 = param_9 << 1;
        local_48 = 2 - param_9;
        local_4c = param_9 << 2;
        do {
          uVar13 = local_28;
          iVar15 = local_30;
          iVar9 = local_50;
          puVar10 = local_68;
          piVar2 = DAT_00031560;
          if (param_6 == 1) {
            local_64[0] = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00031560 + 0x98));
            uVar12 = local_28;
            iVar15 = local_30;
            iVar17 = local_50;
            puVar10 = local_68;
            iVar9 = DAT_00031568;
            local_7c = local_58 + iStack_2c;
            uVar7 = 8 - param_9;
            uVar13 = (uint)(*(byte *)(DAT_00031568 + (uint)*param_8) >> (param_9 & 0xff));
            bVar6 = *(byte *)(*piVar2 + 0x10) & 3;
            if ((*(byte *)(*piVar2 + 0x10) & 3) == 0) {
              pbVar11 = param_8;
              while( true ) {
                if (uVar12 < uVar7) {
                  uVar7 = uVar12;
                }
                uVar12 = uVar12 - uVar7;
                puVar4 = puVar10;
                if (uVar7 < 0x80000000) {
                  if ((int)uVar7 < 2) {
                    uVar7 = 1;
                  }
                  puVar4 = puVar10 + -1;
                  if ((uVar7 & 1) != 0) {
                    uVar8 = uVar13 & 1;
                    uVar13 = uVar13 >> 1;
                    *puVar10 = *(ushort *)(param_10 + uVar8 * 4);
                    puVar4 = puVar10;
                  }
                  for (iVar15 = (int)uVar7 >> 1; iVar15 != 0; iVar15 = iVar15 + -1) {
                    puVar4[1] = *(ushort *)(param_10 + (uVar13 & 1) * 4);
                    puVar4 = puVar4 + 2;
                    *puVar4 = *(ushort *)(param_10 + (uVar13 >> 1 & 1) * 4);
                    uVar13 = uVar13 >> 2;
                  }
                  puVar10 = puVar10 + uVar7;
                }
                else {
                  do {
                    uVar8 = uVar13 & 1;
                    uVar13 = uVar13 >> 1;
                    puVar10 = puVar4 + 1;
                    *puVar4 = *(ushort *)(param_10 + uVar8 * 4);
                    uVar7 = uVar7 - 1;
                    puVar4 = puVar10;
                  } while (uVar7 != 0);
                }
                if (uVar12 == 0) break;
                pbVar11 = pbVar11 + 1;
                uVar7 = 8;
                uVar13 = (uint)*(byte *)(iVar9 + (uint)*pbVar11);
              }
            }
            else {
              if (bVar6 != 1) {
                if (bVar6 == 2) {
                  uVar3 = *(ushort *)(param_10 + 4);
                  pbVar11 = param_8;
                  do {
                    if (uVar12 < uVar7) {
                      uVar7 = uVar12;
                    }
                    uVar12 = uVar12 - uVar7;
                    if (iVar17 == 0) {
                      for (; uVar13 != 0; uVar13 = uVar13 >> 1) {
                        if ((uVar13 & 1) != 0) {
                          *puVar10 = uVar3;
                        }
                        uVar7 = uVar7 - 1;
                        puVar10 = puVar10 + 1;
                        if (uVar7 == 0) goto LAB_000315a2;
                      }
                      puVar10 = puVar10 + uVar7;
                    }
                    else {
                      for (; uVar13 != 0; uVar13 = uVar13 >> 1) {
                        if ((uVar13 & 1) != 0) {
                          (*(code *)**(undefined4 **)(iVar17 + 8))(iVar17,iVar15,local_7c);
                          *puVar10 = uVar3;
                        }
                        uVar7 = uVar7 - 1;
                        puVar10 = puVar10 + 1;
                        iVar15 = iVar15 + 1;
                        if (uVar7 == 0) goto LAB_000315a2;
                      }
                      puVar10 = puVar10 + uVar7;
                      iVar15 = iVar15 + uVar7;
                    }
LAB_000315a2:
                    if (uVar12 == 0) goto LAB_00031638;
                    pbVar11 = pbVar11 + 1;
                    uVar7 = 8;
                    uVar13 = (uint)*(byte *)(DAT_0003195c + (uint)*pbVar11);
                  } while( true );
                }
                if (bVar6 != 3) goto LAB_00031638;
              }
              uVar3 = (**(code **)(*(int *)(local_34 + 0x10) + 8))();
              pbVar11 = param_8;
              while( true ) {
                if (uVar12 < uVar7) {
                  uVar7 = uVar12;
                }
                uVar12 = uVar12 - uVar7;
                if (iVar17 == 0) {
                  if (uVar7 < 0x80000000) {
                    if ((int)uVar7 < 2) {
                      uVar7 = 1;
                    }
                    puVar4 = puVar10;
                    uVar8 = uVar7;
                    do {
                      if ((uVar13 & 1) != 0) {
                        *puVar4 = *puVar4 ^ uVar3;
                      }
                      uVar13 = uVar13 >> 1;
                      puVar4 = puVar4 + 1;
                      uVar8 = uVar8 - 1;
                    } while (uVar8 != 0);
                    puVar10 = puVar10 + uVar7;
                  }
                  else {
                    do {
                      if ((uVar13 & 1) != 0) {
                        *puVar10 = *puVar10 ^ uVar3;
                      }
                      uVar13 = uVar13 >> 1;
                      uVar7 = uVar7 - 1;
                      puVar10 = puVar10 + 1;
                    } while (uVar7 != 0);
                  }
                }
                else {
                  do {
                    if ((uVar13 & 1) != 0) {
                      (*(code *)**(undefined4 **)(iVar17 + 8))(iVar17,iVar15,local_7c);
                      *puVar10 = *puVar10 ^ uVar3;
                    }
                    uVar13 = uVar13 >> 1;
                    uVar7 = uVar7 - 1;
                    puVar10 = puVar10 + 1;
                    iVar15 = iVar15 + 1;
                  } while (uVar7 != 0);
                }
                if (uVar12 == 0) break;
                pbVar11 = pbVar11 + 1;
                uVar7 = 8;
                uVar13 = (uint)*(byte *)(DAT_0003195c + (uint)*pbVar11);
              }
            }
LAB_00031638:
            GUI_ALLOC_UnlockH(local_64);
          }
          else if (param_6 == 2) {
            local_78 = local_58 + iStack_2c;
            uVar7 = local_40 & 0xff;
            uVar13 = (uint)*param_8 << (local_44 & 0xff) & 0xff;
            bVar6 = *(byte *)(*DAT_00031960 + 0x10) & 3;
            uVar12 = local_28;
            pbVar11 = param_8;
            if ((*(byte *)(*DAT_00031960 + 0x10) & 3) == 0) {
              while( true ) {
                if ((int)uVar12 < (int)uVar7) {
                  uVar7 = uVar12 & 0xff;
                }
                uVar12 = uVar12 - uVar7;
                if (uVar7 < 2) {
                  uVar7 = 1;
                }
                puVar4 = puVar10 + -1;
                if ((uVar7 & 1) != 0) {
                  *puVar10 = *(ushort *)(param_10 + (uVar13 >> 6) * 4);
                  uVar13 = (uVar13 & 0x3f) << 2;
                  puVar4 = puVar10;
                }
                for (iVar15 = (int)uVar7 >> 1; iVar15 != 0; iVar15 = iVar15 + -1) {
                  puVar4[1] = *(ushort *)(param_10 + (uVar13 >> 6) * 4);
                  uVar8 = uVar13 & 0x3f;
                  uVar13 = (uVar13 & 0xf) << 4;
                  puVar4 = puVar4 + 2;
                  *puVar4 = *(ushort *)(param_10 + (uVar8 >> 4) * 4);
                }
                puVar10 = puVar10 + uVar7;
                if (uVar12 == 0) break;
                uVar7 = 4;
                pbVar11 = pbVar11 + 1;
                uVar13 = (uint)*pbVar11;
              }
            }
            else if (bVar6 == 1) {
              while( true ) {
                if ((int)uVar12 < (int)uVar7) {
                  uVar7 = uVar12 & 0xff;
                }
                uVar12 = uVar12 - uVar7;
                if (uVar7 < 2) {
                  uVar7 = 1;
                }
                uVar8 = uVar7;
                puVar4 = puVar10;
                do {
                  if ((uVar13 & 0xc0) != 0) {
                    *puVar4 = *puVar4 ^ 0xff;
                  }
                  uVar13 = (uVar13 & 0x3f) << 2;
                  uVar8 = uVar8 - 1;
                  puVar4 = puVar4 + 1;
                } while (uVar8 != 0);
                puVar10 = puVar10 + uVar7;
                if (uVar12 == 0) break;
                uVar7 = 4;
                pbVar11 = pbVar11 + 1;
                uVar13 = (uint)*pbVar11;
              }
            }
            else if (bVar6 == 2) {
              while( true ) {
                if ((int)uVar12 < (int)uVar7) {
                  uVar7 = uVar12 & 0xff;
                }
                uVar12 = uVar12 - uVar7;
                do {
                  if (((uVar13 & 0xc0) != 0) &&
                     (*puVar10 = *(ushort *)(param_10 + (uVar13 >> 6) * 4), iVar9 != 0)) {
                    (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar15,local_78);
                  }
                  uVar13 = (uVar13 & 0x3f) << 2;
                  puVar10 = puVar10 + 1;
                  iVar15 = iVar15 + 1;
                  uVar7 = uVar7 - 1 & 0xff;
                } while (uVar7 != 0);
                if (uVar12 == 0) break;
                uVar7 = 4;
                pbVar11 = pbVar11 + 1;
                uVar13 = (uint)*pbVar11;
              }
            }
          }
          else if (param_6 == 4) {
            iVar17 = local_58 + iStack_2c;
            uVar8 = local_48 & 0xff;
            uVar7 = (uint)*param_8 << (local_4c & 0xff);
            uVar12 = uVar7 & 0xff;
            bVar6 = *(byte *)(*DAT_00031960 + 0x10) & 3;
            if ((*(byte *)(*DAT_00031960 + 0x10) & 3) == 0) {
              pbVar11 = param_8;
              if (param_9 != 0) {
                uVar13 = local_28 - 1;
                puVar10 = local_68 + 1;
                *local_68 = *(ushort *)(param_10 + (uVar12 >> 4) * 4);
                pbVar11 = param_8 + 1;
                uVar12 = (uint)*pbVar11;
              }
              if (1 < (int)uVar13) {
                iVar15 = (int)uVar13 >> 1;
                uVar13 = uVar13 & 1;
                if (iVar15 < 2) {
                  iVar15 = 1;
                }
                puVar4 = puVar10;
                iVar9 = iVar15;
                do {
                  pbVar11 = pbVar11 + 1;
                  iVar9 = iVar9 + -1;
                  puVar5 = puVar4 + 1;
                  *puVar4 = *(ushort *)(param_10 + (uVar12 >> 4) * 4);
                  puVar4 = puVar4 + 2;
                  *puVar5 = *(ushort *)(param_10 + (uVar12 & 0xf) * 4);
                  uVar12 = (uint)*pbVar11;
                } while (iVar9 != 0);
                puVar10 = puVar10 + iVar15 * 2;
              }
              if (uVar13 != 0) {
                *puVar10 = *(ushort *)(param_10 + (uVar12 >> 4) * 4);
              }
            }
            else {
              pbVar11 = param_8;
              if (bVar6 == 1) {
                while( true ) {
                  if ((int)uVar13 < (int)uVar8) {
                    uVar8 = uVar13 & 0xff;
                  }
                  uVar13 = uVar13 - uVar8;
                  if (uVar8 < 2) {
                    uVar8 = 1;
                  }
                  uVar7 = uVar8;
                  puVar4 = puVar10;
                  do {
                    if ((uVar12 & 0xc0) != 0) {
                      *puVar4 = *puVar4 ^ 0xff;
                    }
                    uVar12 = (uVar12 & 0xf) << 4;
                    uVar7 = uVar7 - 1;
                    puVar4 = puVar4 + 1;
                  } while (uVar7 != 0);
                  puVar10 = puVar10 + uVar8;
                  if (uVar13 == 0) break;
                  uVar8 = 2;
                  uVar12 = (uint)pbVar11[1];
                  pbVar11 = pbVar11 + 1;
                }
              }
              else if (bVar6 == 2) {
                uVar8 = param_9;
                if (param_9 != 0) {
                  if ((uVar7 & 0xf0) != 0) {
                    uVar3 = *(ushort *)(param_10 + (uVar12 >> 4) * 4);
                    uVar8 = (uint)uVar3;
                    *local_68 = uVar3;
                    if (local_50 != 0) {
                      uVar8 = (*(code *)**(undefined4 **)(local_50 + 8))(local_50,local_30,iVar17);
                    }
                  }
                  pbVar11 = param_8 + 1;
                  uVar12 = (uint)*pbVar11;
                  puVar10 = puVar10 + 1;
                  uVar13 = uVar13 - 1;
                  iVar15 = iVar15 + 1;
                }
                for (; 1 < (int)uVar13; uVar13 = uVar13 - 2) {
                  if (((uVar12 & 0xf0) != 0) &&
                     (*puVar10 = *(ushort *)(param_10 + (uVar12 >> 4) * 4), iVar9 != 0)) {
                    (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar15,iVar17);
                  }
                  uVar8 = 0;
                  if ((uVar12 & 0xf) != 0) {
                    uVar3 = *(ushort *)(param_10 + (uVar12 & 0xf) * 4);
                    uVar8 = (uint)uVar3;
                    puVar10[1] = uVar3;
                    if (iVar9 != 0) {
                      uVar8 = (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar15 + 1,iVar17);
                    }
                  }
                  uVar12 = (uint)pbVar11[1];
                  puVar10 = puVar10 + 2;
                  pbVar11 = pbVar11 + 1;
                  iVar15 = iVar15 + 2;
                }
                bVar18 = uVar13 == 0;
                if (!bVar18) {
                  uVar8 = uVar12 >> 4;
                  bVar18 = uVar8 == 0;
                }
                if ((!bVar18) && (*puVar10 = *(ushort *)(param_10 + uVar8 * 4), iVar9 != 0)) {
                  (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar15,iVar17);
                }
              }
            }
          }
          param_8 = param_8 + param_7;
          local_68 = (ushort *)(local_5c + (int)local_68);
          local_58 = local_58 + 1;
        } while (local_58 < param_5);
      }
      if (local_50 == 0) {
        return;
      }
    }
  }
  else {
    iVar15 = 0;
    if (0 < param_5) {
      do {
        uVar13 = local_28;
        iVar14 = local_30;
        iVar17 = local_34;
        iVar9 = local_50;
        puVar10 = local_68;
        iVar16 = iVar15 + iStack_2c;
        if (param_8 != (byte *)0x0 && local_68 != (ushort *)0x0) {
          pbVar11 = param_8;
          if (local_50 != 0) {
            (**(code **)(*(int *)(local_50 + 8) + 4))(local_50,local_30,iVar16,local_28);
          }
          do {
            uVar3 = (*(code *)**(undefined4 **)(iVar17 + 0x10))(*(undefined4 *)pbVar11);
            *puVar10 = uVar3;
            if (iVar9 != 0) {
              (*(code *)**(undefined4 **)(iVar9 + 8))(iVar9,iVar14,iVar16);
            }
            pbVar11 = pbVar11 + 4;
            puVar10 = puVar10 + 1;
            uVar13 = uVar13 - 1;
            iVar14 = iVar14 + 1;
          } while (uVar13 != 0);
        }
        param_8 = param_8 + param_7;
        iVar15 = iVar15 + 1;
        local_68 = (ushort *)((int)local_68 + local_5c);
      } while (iVar15 < param_5);
    }
    if (local_50 == 0) {
      return;
    }
  }
  GUI_ALLOC_UnlockH(&local_50);
  return;
}

// ===== 00031f02 Drv_XorPixel

/* fuzzy 0.81 from 0x0802a9de */

void Drv_XorPixel(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined2 uVar1;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  
  uVar1 = (**(code **)(*(int *)(param_1 + 0x10) + 8))();
  if (*DAT_000323d4 == 0) {
    Lcd_SetWindow(param_2,param_3,param_2,param_3,unaff_r4,unaff_lr);
    Lcd_WritePixels(uVar1,1);
    return;
  }
  Lcd_SpiWrite(uVar1);
  return;
}

// ===== 00031f1e Drv_FillRect

/* exact 1.00 from 0x0802aa04 */

undefined4
Drv_FillRect(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  undefined4 uVar1;
  
  uVar1 = **(undefined4 **)(*DAT_000323d8 + 0x3c);
  Lcd_FillRect(param_2,param_3,param_4,param_5);
  return uVar1;
}

// ===== 00031f3a frag_00031f3a

/* compiler fragment; callers:  */

undefined4 frag_00031f3a(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  Drv_FillRect();
  return param_3;
}

// ===== 00031f40 Drv_DrawVLine

/* fuzzy 1.00 from 0x0802aa2a */

undefined4 Drv_DrawVLine(void)

{
  undefined4 in_r3;
  
  Drv_FillRect();
  return in_r3;
}

// ===== 00031f4c Drv_DrawBitLine1BPP

/* fuzzy 0.83 from 0x0802aa36 */

undefined8
Drv_DrawBitLine1BPP(undefined4 param_1,int param_2,undefined4 param_3,byte *param_4,uint param_5,
                   int param_6,undefined4 *param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  byte *pbStack_1c;
  
  uVar2 = *param_7;
  uVar3 = param_7[1];
  pbStack_1c = param_4;
  Drv_frag_0001923a(&pbStack_1c,param_5 + param_2,param_3,param_6 + param_5 + param_2);
  do {
    if (((uint)*param_4 & 0x80U >> (param_5 & 0xff)) == 0) {
      uVar1 = uVar2;
    }
    else {
      uVar1 = uVar3;
    }
    Drv_frag_00032008((uint)*param_4,uVar1);
    param_5 = param_5 + 1;
    if (param_5 == 8) {
      param_5 = 0;
      param_4 = param_4 + 1;
    }
    param_6 = param_6 + -1;
  } while (param_6 != 0);
  Drv_frag_0001924e(&pbStack_1c);
  return CONCAT44(pbStack_1c,param_3);
}

// ===== 00031f94 Drv_DrawBitLine2BPP

undefined8
Drv_DrawBitLine2BPP(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5
                   ,int param_6,int param_7)

{
  undefined4 auStack_24 [2];
  
  Drv_frag_0001923a(auStack_24,param_5 + param_2,param_3,param_6 + param_5 + param_2);
  if (param_7 == 0) {
    do {
      nop_00031fee();
      nop_0003207e();
      Drv_frag_00032008();
      param_5 = param_5 + 1;
      if (param_5 == 4) {
        param_5 = 0;
      }
      param_6 = param_6 + -1;
    } while (param_6 != 0);
  }
  else {
    do {
      nop_00031fee();
      Drv_frag_00031ffa();
      param_5 = param_5 + 1;
      if (param_5 == 4) {
        param_5 = 0;
      }
      param_6 = param_6 + -1;
    } while (param_6 != 0);
  }
  Drv_frag_0001924e(auStack_24);
  return CONCAT44(auStack_24[0],param_3);
}

// ===== 00031fee nop_00031fee

/* compiler fragment; callers: Drv_DrawBitLine2BPP */

void nop_00031fee(void)

{
  return;
}

// ===== 00031ffa Drv_frag_00031ffa

/* compiler fragment; callers: Drv_DrawBitLine2BPP,Drv_DrawBitLine4BPP */

void Drv_frag_00031ffa(uint param_1,uint param_2)

{
  uint unaff_r4;
  int unaff_r5;
  uint unaff_r9;
  
  Lcd_SpiWrite(*(uint *)(unaff_r5 +
                        ((unaff_r4 >> (param_2 & 0xff) & unaff_r9) >> (param_1 & 0xff)) * 4) &
               0xffff);
  return;
}

// ===== 00032008 Drv_frag_00032008

/* compiler fragment; callers: Drv_DrawBitLine1BPP,Drv_DrawBitLine2BPP,Drv_DrawBitLine4BPP */

void Drv_frag_00032008(undefined4 param_1,undefined2 param_2)

{
  Lcd_SpiWrite(param_2);
  return;
}

// ===== 0003200e Drv_DrawBitLine4BPP

undefined8
Drv_DrawBitLine4BPP(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5
                   ,int param_6,int param_7)

{
  undefined4 auStack_24 [2];
  
  Drv_frag_0001923a(auStack_24,param_5 + param_2,param_3,param_6 + param_5 + param_2 + -1);
  if (param_7 == 0) {
    do {
      nop_00032072();
      nop_0003207e();
      Drv_frag_00032008();
      param_5 = param_5 + 1;
      if (param_5 == 2) {
        param_5 = 0;
      }
      param_6 = param_6 + -1;
    } while (param_6 != 0);
  }
  else {
    do {
      nop_00032072();
      Drv_frag_00031ffa();
      param_5 = param_5 + 1;
      if (param_5 == 2) {
        param_5 = 0;
      }
      param_6 = param_6 + -1;
    } while (param_6 != 0);
  }
  Drv_frag_0001924e(auStack_24);
  return CONCAT44(auStack_24[0],param_3);
}

// ===== 00032072 nop_00032072

/* compiler fragment; callers: Drv_DrawBitLine4BPP */

void nop_00032072(void)

{
  return;
}

// ===== 0003207e nop_0003207e

/* compiler fragment; callers: Drv_DrawBitLine2BPP,Drv_DrawBitLine4BPP */

void nop_0003207e(void)

{
  return;
}

// ===== 0003208a Drv_DrawBitLine8BPP

/* fuzzy 0.84 from 0x0802aba0 */

char * Drv_DrawBitLine8BPP(void)

{
  char *in_r3;
  char *pcVar1;
  int in_stack_00000000;
  int in_stack_00000004;
  
  if ((*(byte *)(*DAT_000323d8 + 0x10) & 3) == 0) {
    if (in_stack_00000004 == 0) {
      for (; 0 < in_stack_00000000; in_stack_00000000 = in_stack_00000000 + -1) {
        Drv_SetPixelIndex();
      }
    }
    else {
      for (; 0 < in_stack_00000000; in_stack_00000000 = in_stack_00000000 + -1) {
        Drv_SetPixelIndex();
      }
    }
  }
  else if ((*(byte *)(*DAT_000323d8 + 0x10) & 3) == 2) {
    pcVar1 = in_r3;
    if (in_stack_00000004 == 0) {
      for (; 0 < in_stack_00000000; in_stack_00000000 = in_stack_00000000 + -1) {
        if (*pcVar1 != '\0') {
          Drv_SetPixelIndex();
        }
        pcVar1 = pcVar1 + 1;
      }
    }
    else {
      for (; 0 < in_stack_00000000; in_stack_00000000 = in_stack_00000000 + -1) {
        if (*pcVar1 != '\0') {
          Drv_SetPixelIndex();
        }
        pcVar1 = pcVar1 + 1;
      }
    }
  }
  return in_r3;
}

// ===== 00032108 Drv_SetPixelIndex

void Drv_SetPixelIndex(void)

{
  undefined2 in_r3;
  
  if (*DAT_000323d4 == 0) {
    Lcd_SetWindow();
    Lcd_WritePixels(in_r3,1);
    return;
  }
  Lcd_SpiWrite(in_r3);
  return;
}

// ===== 00032110 Drv_DrawBitLine16BPP

void Drv_DrawBitLine16BPP(void)

{
  int unaff_r7;
  
  nop_0003214c();
  for (; 0 < unaff_r7; unaff_r7 = unaff_r7 + -1) {
    Drv_frag_00032158();
  }
  return;
}

// ===== 0003212e Drv_DrawBitLine32BPP

void Drv_DrawBitLine32BPP(void)

{
  int unaff_r7;
  
  nop_0003214c();
  for (; 0 < unaff_r7; unaff_r7 = unaff_r7 + -1) {
    Drv_frag_00032158();
  }
  return;
}

// ===== 0003214c nop_0003214c

/* compiler fragment; callers: Drv_DrawBitLine16BPP,Drv_DrawBitLine32BPP */

void nop_0003214c(void)

{
  return;
}

// ===== 00032158 Drv_frag_00032158

/* compiler fragment; callers: Drv_DrawBitLine16BPP,Drv_DrawBitLine32BPP */

void Drv_frag_00032158(void)

{
  undefined2 in_r3;
  
  if (*DAT_000323d4 == 0) {
    Lcd_SetWindow();
    Lcd_WritePixels(in_r3,1);
    return;
  }
  Lcd_SpiWrite(in_r3);
  return;
}

// ===== 00032160 Drv_DrawBitmap

/* fuzzy 0.80 from 0x0802acb6 */

undefined8
Drv_DrawBitmap(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
              int param_5,int param_6)

{
  int iVar1;
  undefined4 in_stack_00000014;
  undefined4 local_2c;
  
  local_2c = param_3;
  if (param_6 == 1) {
    for (iVar1 = 0; iVar1 < param_5; iVar1 = iVar1 + 1) {
      nop_0003221e();
      Drv_DrawBitLine1BPP();
    }
  }
  else if (param_6 == 2) {
    for (iVar1 = 0; iVar1 < param_5; iVar1 = iVar1 + 1) {
      nop_0003221e();
      Drv_DrawBitLine2BPP();
    }
  }
  else if (param_6 == 4) {
    for (iVar1 = 0; iVar1 < param_5; iVar1 = iVar1 + 1) {
      nop_0003221e();
      Drv_DrawBitLine4BPP();
    }
  }
  else if (param_6 == 8) {
    for (iVar1 = 0; iVar1 < param_5; iVar1 = iVar1 + 1) {
      local_2c = in_stack_00000014;
      nop_00032212();
      Drv_DrawBitLine8BPP();
    }
  }
  else if (param_6 == 0x10) {
    for (iVar1 = 0; iVar1 < param_5; iVar1 = iVar1 + 1) {
      nop_00032212();
      Drv_DrawBitLine16BPP();
    }
  }
  else if (param_6 == 0x20) {
    for (iVar1 = 0; iVar1 < param_5; iVar1 = iVar1 + 1) {
      nop_00032212();
      Drv_DrawBitLine32BPP();
    }
  }
  return CONCAT44(local_2c,param_2);
}

// ===== 00032212 nop_00032212

/* compiler fragment; callers: Drv_DrawBitmap */

void nop_00032212(void)

{
  return;
}

// ===== 0003221e nop_0003221e

/* compiler fragment; callers: Drv_DrawBitmap */

void nop_0003221e(void)

{
  return;
}

// ===== 00032232 Drv_InitContext

/* exact 1.00 from 0x0802adca */

longlong Drv_InitContext(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_1 + 8) == 0) {
    iVar1 = GUI_ALLOC__Alloc(0x1c);
    *(int *)(param_1 + 8) = iVar1;
    (**(code **)(*(int *)(param_1 + 0x10) + 8))();
    uVar2 = Drv_GetBitsPerPixel();
    *(undefined4 *)(iVar1 + 0x18) = uVar2;
  }
  if (*(int *)(param_1 + 8) == 0) {
    return CONCAT44(param_4,1);
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 000322ba Drv_SetOrg

/* exact 1.00 from 0x0802ae56 */

undefined8 Drv_SetOrg(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_18;
  undefined4 local_14;
  
  local_18 = param_2;
  local_14 = param_3;
  LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),3,&local_18);
  return CONCAT44(local_14,local_18);
}

// ===== 000322d6 Drv_SetVRAMAddr

/* exact 1.00 from 0x0802ae76 */

undefined4 Drv_SetVRAMAddr(int param_1,undefined4 param_2)

{
  undefined4 local_10;
  
  local_10 = DAT_00032414;
  Drv_InitContext(param_1);
  if (*(undefined4 **)(param_1 + 8) != (undefined4 *)0x0) {
    **(undefined4 **)(param_1 + 8) = param_2;
    local_10 = param_2;
    LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),2,&local_10);
  }
  return local_10;
}

// ===== 000322fe Drv_SetSize

/* exact 1.00 from 0x0802aea0 */

void Drv_SetSize(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  Drv_InitContext();
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0xc) = param_2;
    *(undefined4 *)(iVar1 + 0x10) = param_3;
    *(undefined4 *)(iVar1 + 0x14) = param_2;
  }
  return;
}

// ===== 00032316 Drv_SetVSize

/* exact 1.00 from 0x0802aeba */

undefined8 Drv_SetVSize(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int local_18;
  undefined4 local_14;
  
  local_18 = DAT_00032404;
  local_14 = DAT_00032408;
  Drv_InitContext(param_1);
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 != 0) {
    iVar2 = *(int *)(iVar1 + 0x14);
    if (*(int *)(iVar1 + 0x14) == 0) {
      iVar2 = param_2;
    }
    *(int *)(iVar1 + 0x14) = iVar2;
    *(int *)(iVar1 + 4) = param_2;
    *(undefined4 *)(iVar1 + 8) = param_3;
    local_18 = param_2;
    local_14 = param_3;
    LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),7,&local_18);
  }
  return CONCAT44(local_14,local_18);
}

// ===== 00032350 Drv_Init

/* exact 1.00 from 0x0802aef8 */

undefined8 Drv_Init(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = Drv_InitContext();
  uVar2 = LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),1,0);
  return CONCAT44(param_4,uVar2 | uVar1);
}

// ===== 0003237c Drv_SetLUTEntry

/* exact 1.00 from 0x0802af24 */

undefined8 Drv_SetLUTEntry(int param_1,undefined1 param_2,undefined4 param_3)

{
  undefined4 local_18;
  undefined4 local_14;
  
  local_14 = CONCAT31((int3)((uint)DAT_00032410 >> 8),param_2);
  local_18 = param_3;
  LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),4,&local_18);
  return CONCAT44(local_14,local_18);
}

// ===== 00032418 Drv_GetBitsPerPixel

/* exact 1.00 from 0x0802afbc */

undefined4 Drv_GetBitsPerPixel(uint param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    return 0;
  }
  if ((param_1 & 0xfffffffe) == 0) {
    return 1;
  }
  if ((param_1 & 0xfffffffc) == 0) {
    return 2;
  }
  if ((param_1 & 0xfffffff8) == 0) {
    return 3;
  }
  if ((param_1 & 0xfffffff0) == 0) {
    return 4;
  }
  if ((param_1 & 0xffffffe0) == 0) {
    return 5;
  }
  if ((param_1 & 0xffffff00) == 0) {
    return 8;
  }
  if ((param_1 >> 9 == 0 || param_1 >> 0xc == 0) || (param_1 >> 0xf == 0 || param_1 >> 0x10 == 0)) {
    return 0x10;
  }
  if (param_1 >> 0x12 == 0) {
    return 0x12;
  }
  if ((param_1 & 0xff000000) == 0) {
    uVar1 = 0x18;
  }
  else {
    uVar1 = 0x20;
  }
  return uVar1;
}

// ===== 000329a0 GUI__DrawCharAA

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GUI__DrawCharAA(int param_1,int param_2,uint param_3,int param_4,ushort *param_5,
                    undefined4 param_6,uint param_7,uint param_8,code *param_9,int param_10)

{
  int *piVar1;
  uint uVar2;
  code *pcVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 *puVar8;
  ushort *puVar9;
  undefined4 *puVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  code *pcVar14;
  int iVar15;
  ushort *local_70;
  code *local_5c;
  undefined4 *puStack_58;
  int local_54;
  int local_4c;
  undefined4 local_48;
  int local_3c;
  int local_34;
  int iStack_30;
  uint uStack_2c;
  int local_28;
  
  local_34 = param_1;
  iStack_30 = param_2;
  uStack_2c = param_3;
  local_28 = param_4;
  local_48 = GUI_GetColor();
  uVar2 = LCD_GetColor();
  piVar1 = DAT_00032c4c;
  local_70 = param_5;
  iVar11 = param_3 * 2;
  if ((param_7 | param_8) == 1) {
    pcVar3 = (code *)LCD_GetpPalConvTable(*(undefined1 *)(*DAT_00032c4c + 0x11));
    if (pcVar3 == param_9) {
      LCD_DrawBitmap(local_34,param_2,param_3,local_28);
      return;
    }
    iVar4 = local_28 + param_2 + -1;
    iVar13 = local_34 + param_3 + -1;
    iVar15 = *piVar1;
    iVar7 = (int)*(short *)(iVar15 + 10);
    if (param_2 < iVar7) {
      local_70 = (ushort *)((int)param_5 + (iVar7 - param_2) * iVar11);
      local_28 = local_28 - (iVar7 - param_2);
      param_2 = iVar7;
    }
    iVar7 = iVar4 - *(short *)(iVar15 + 0xe);
    if (0 < iVar7) {
      local_28 = local_28 - iVar7;
    }
    if (local_28 < 1) {
      return;
    }
    iVar7 = iVar13 - *(short *)(iVar15 + 0xc);
    uVar2 = param_3;
    if (0 < iVar7) {
      uVar2 = param_3 - iVar7;
    }
    if (local_34 < *(short *)(iVar15 + 8)) {
      iVar15 = *(short *)(iVar15 + 8) - local_34;
      uVar2 = uVar2 - iVar15;
      local_70 = local_70 + iVar15;
      local_34 = iVar15 + local_34;
    }
    if ((int)uVar2 < 1) {
      return;
    }
    local_5c = (code *)0x0;
    puStack_58 = (undefined4 *)0x0;
    if ((param_10 != 0) && (local_5c = *(code **)(param_10 + 0x14), local_5c != (code *)0x0)) {
      GUI__GetStreamBuffer(&puStack_58,0,0);
    }
    puVar5 = (undefined4 *)LCD__GetDevFunc();
    pcVar3 = (code *)LCD_GetpColorConv(*(undefined1 *)(*piVar1 + 0x11));
    iVar4 = (*(code *)*puVar5)(local_34,param_2,iVar13,iVar4);
    if (iVar4 == 0) {
      if (puStack_58 == (undefined4 *)0x0) {
        if (local_28 != 0) {
          iVar11 = local_28;
          while( true ) {
            iVar11 = iVar11 + -1;
            iVar4 = 0;
            puVar9 = local_70;
            if (0 < (int)uVar2) {
              do {
                (*param_9)(*puVar9);
                (*pcVar3)();
                (*(code *)puVar5[1])();
                iVar4 = iVar4 + 1;
                puVar9 = puVar9 + 1;
              } while (iVar4 < (int)uVar2);
            }
            if (iVar11 == 0) break;
            (*(code *)puVar5[2])();
            local_70 = local_70 + param_3;
          }
        }
      }
      else {
        pcVar14 = *(code **)(*(int *)(*(int *)(DAT_00032c50 + (uint)*(byte *)(*piVar1 + 0x11) * 4) +
                                     0x10) + 0x10);
        if (local_28 != 0) {
          iVar4 = local_28;
          local_54 = iVar11;
          do {
            iVar4 = iVar4 + -1;
            (*local_5c)(local_70,puStack_58,uVar2,2);
            if (pcVar14 == (code *)0x0) {
              iVar11 = 0;
              puVar8 = puStack_58;
              puVar10 = puStack_58;
              if (0 < (int)uVar2) {
                do {
                  uVar6 = (*pcVar3)(*puVar8);
                  iVar11 = iVar11 + 1;
                  *puVar10 = uVar6;
                  puVar8 = puVar8 + 1;
                  puVar10 = puVar10 + 1;
                } while (iVar11 < (int)uVar2);
              }
            }
            else {
              (*pcVar14)(puStack_58,puStack_58,uVar2,4);
            }
            iVar11 = 0;
            puVar8 = puStack_58;
            if (0 < (int)uVar2) {
              do {
                (*(code *)puVar5[1])(*puVar8);
                iVar11 = iVar11 + 1;
                puVar8 = puVar8 + 1;
              } while (iVar11 < (int)uVar2);
            }
            (*(code *)puVar5[2])();
            local_70 = (ushort *)(local_54 + (int)local_70);
          } while (iVar4 != 0);
        }
      }
      (*(code *)puVar5[3])();
    }
  }
  else {
    local_5c = (code *)0x0;
    local_4c = param_2;
    if (0 < local_28) {
      do {
        local_3c = local_4c + param_8;
        local_54 = local_4c + param_8 + -1;
        if ((*(short *)(*DAT_00032c4c + 10) <= local_54) &&
           (local_4c <= *(short *)(*DAT_00032c4c + 0xe))) {
          iVar15 = 0;
          iVar4 = local_34;
          puVar9 = local_70;
          if (0 < (int)param_3) {
            do {
              uVar12 = (uint)*puVar9;
              if (uVar12 != uVar2) {
                (*param_9)(uVar12);
                LCD_SetColor();
                uVar2 = uVar12;
              }
              LCD_FillRect(iVar4,local_4c,iVar4 + param_7 + -1,local_54);
              iVar15 = iVar15 + 1;
              iVar4 = iVar4 + param_7;
              puVar9 = puVar9 + 1;
            } while (iVar15 < (int)param_3);
          }
        }
        local_70 = (ushort *)
                   ((iVar11 + ((param_3 & 0x7fffffff) >> 0x1e) & 0xfffffffe) + (int)local_70);
        local_5c = (code *)((int)local_5c + 1);
        local_4c = local_3c;
      } while ((int)local_5c < local_28);
    }
  }
  GUI_SetColor(local_48);
  return;
}

// ===== 00032c54 GUI__GetStreamBuffer

/* exact 1.00 from 0x0802bcf0 */

undefined4 GUI__GetStreamBuffer(int *param_1,int *param_2,int *param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_00032cec;
  uVar3 = 0;
  if (*(int *)(DAT_00032cec + 0x18) == 0) {
    *(undefined4 *)(DAT_00032cec + 0x18) = 1;
    *(undefined4 *)(iVar1 + 0x20) = DAT_00032cf0;
    WM__AddCriticalHandle((undefined4 *)(iVar1 + 0x20));
  }
  iVar2 = *(int *)(iVar1 + 0x14);
  if (iVar2 == 0) {
    iVar2 = *DAT_00032cf4;
    *(int *)(iVar1 + 0x14) = iVar2;
    if (iVar2 == 0) {
      iVar2 = LCD_GetMaxBPP();
      *(int *)(iVar1 + 0x14) = iVar2;
    }
  }
  if (param_4 != (int *)0x0) {
    *param_4 = iVar2;
  }
  if (param_1 != (int *)0x0) {
    iVar2 = *(int *)(iVar1 + 8);
    if (iVar2 == 0) {
      iVar2 = GUI_ALLOC__Alloc(*(int *)(iVar1 + 0x14) << 2);
      *(int *)(iVar1 + 8) = iVar2;
      if (iVar2 == 0) {
        uVar3 = 1;
      }
    }
    *param_1 = iVar2;
  }
  if (param_2 != (int *)0x0) {
    iVar2 = *(int *)(iVar1 + 0xc);
    if (iVar2 == 0) {
      iVar2 = GUI_ALLOC__Alloc(*(int *)(iVar1 + 0x14) << 2);
      *(int *)(iVar1 + 0xc) = iVar2;
      if (iVar2 == 0) {
        uVar3 = 1;
      }
    }
    *param_2 = iVar2;
  }
  if (param_3 != (int *)0x0) {
    iVar2 = *(int *)(iVar1 + 0x10);
    if (iVar2 == 0) {
      iVar2 = GUI_ALLOC__Alloc(*(int *)(iVar1 + 0x14) << 2);
      *(int *)(iVar1 + 0x10) = iVar2;
      if (iVar2 == 0) {
        uVar3 = 1;
      }
    }
    *param_3 = iVar2;
  }
  return uVar3;
}

// ===== 00032cf8 LCD__GetDevFunc

int LCD__GetDevFunc(void)

{
  int iVar1;
  code *pcVar2;
  int local_8;
  
  local_8 = *(int *)(DAT_00032d24 + (uint)*(byte *)(*DAT_00032d20 + 0x11) * 4);
  pcVar2 = *(code **)(*(int *)(local_8 + 0xc) + 0x24);
  if ((pcVar2 == (code *)0x0) || (iVar1 = (*pcVar2)(&local_8,8), iVar1 == 0)) {
    return DAT_00032d28;
  }
  return iVar1;
}

// ===== 00032d2c LCD_GetMaxBPP

/* exact 1.00 from 0x0802bf74 */

int LCD_GetMaxBPP(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = 0;
  iVar3 = 0xf;
  do {
    iVar4 = 0;
    if ((iVar3 < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(iVar3), iVar1 != 0)) {
      iVar4 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,3);
    }
    if (iVar2 < iVar4) {
      iVar2 = iVar4;
    }
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  return iVar2;
}

// ===== 00032d60 GUI__DrawBitmapStream

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* fuzzy 0.93 from 0x0802bac4 */

int GUI__DrawBitmapStream
              (int param_1,undefined4 param_2,uint *param_3,int param_4,code *param_5,uint *param_6)

{
  code *pcVar1;
  int *piVar2;
  int iVar3;
  code *pcVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint *puVar10;
  int iVar11;
  uint uVar12;
  uint *puStack_74;
  uint *puStack_70;
  int iStack_6c;
  undefined4 uStack_68;
  int iStack_64;
  uint uStack_58;
  int iStack_54;
  int iStack_44;
  uint uStack_40;
  int local_3c;
  int iStack_34;
  undefined4 uStack_30;
  uint *puStack_2c;
  int iStack_28;
  
  local_3c = 0;
  iVar11 = 0;
  *param_6 = 0;
  iStack_34 = param_1;
  uStack_30 = param_2;
  puStack_2c = param_3;
  iStack_28 = param_4;
  iVar3 = GUI__GetStreamBuffer(&puStack_70,&puStack_74,0,&iStack_44);
  piVar2 = DAT_00032f78;
  if (iVar3 != 0) {
    return 0;
  }
  if (iStack_44 < param_4) {
    param_4 = iStack_44;
  }
  iStack_6c = *(int *)(DAT_00032f7c + (uint)*(byte *)(*DAT_00032f78 + 0x11) * 4);
  uStack_68 = *(undefined4 *)(iStack_6c + 0x10);
  iStack_64 = LCD_GetProp();
  pcVar4 = (code *)LCD_GetpPalConvTable(*(undefined1 *)(*piVar2 + 0x11));
  pcVar1 = DAT_00032f80;
  if (pcVar4 != DAT_00032f80) {
    pcVar1 = DAT_00032f84;
  }
  uStack_40 = (uint)(pcVar4 != DAT_00032f80 && pcVar4 != pcVar1);
  iStack_54 = iStack_34 + param_4;
  do {
    uVar5 = (*param_5)(*param_3);
    uVar12 = uVar5 >> 0x18;
    uVar7 = uVar5;
    uStack_58 = uVar5;
    if (uVar12 == 0) {
LAB_00032f42:
      puStack_74[iVar11] = uVar7;
      *param_6 = *param_6 | 1;
    }
    else {
      if (local_3c == 0) {
        iVar3 = iStack_34 + iVar11;
        iVar6 = (int)*(short *)(*DAT_00032f78 + 8);
        if (iVar3 < iVar6) {
          iVar9 = iVar6 - iVar3;
          iVar3 = iVar6;
        }
        else {
          iVar9 = 0;
        }
        LCD_DrawBitmapClip(iVar3,uStack_30,iStack_54 + -1);
        local_3c = 1;
        if (iStack_64 < 0x18) {
          GUI__ConvertBitmapLine(puStack_70 + iVar11 + iVar9,param_4 - iVar9,iStack_64,uStack_68);
        }
        else if (uStack_40 != 0) {
          iVar3 = iStack_54 - iVar3;
          puVar10 = puStack_70 + iVar11 + iVar9;
          do {
            uVar7 = (*pcVar4)(*puVar10);
            *puVar10 = uVar7;
            iVar3 = iVar3 + -1;
            puVar10 = puVar10 + 1;
          } while (iVar3 != 0);
        }
      }
      puVar10 = puStack_74;
      if (*(int *)(DAT_00032f88 + 0x1c) != 0) {
        puStack_70 = puStack_70 + iVar11;
        puStack_74 = puStack_74 + iVar11;
        (**(code **)(DAT_00032f88 + 0x1c))(param_3,puStack_70,puStack_74,param_4);
        do {
          if ((~*param_3 & 0xff000000) == 0) {
            *puStack_74 = *puStack_70;
          }
          else if ((~*puStack_70 & 0xff000000) == 0) {
            *puStack_74 = *param_3;
          }
          param_3 = param_3 + 1;
          puStack_70 = puStack_70 + 1;
          puStack_74 = puStack_74 + 1;
          param_4 = param_4 + -1;
        } while (param_4 != 0);
        *param_6 = *param_6 | 1;
        return (int)puVar10;
      }
      if (uVar12 != 0xff) {
        uVar8 = puStack_70[iVar11];
        iVar3 = 0xff - uVar12;
        uVar7 = uStack_58;
        if ((~uVar8 & 0xff000000) != 0) {
          iVar6 = 0xff - iVar3;
          uVar7 = (uVar8 & 0xff0000) * iVar6 + iVar3 * (uStack_58 & 0xff0000) >> 8 & 0xff0000 |
                  ((int)(short)((ushort)uVar8 & 0xff) * (int)(short)iVar6 +
                   (int)(short)((ushort)uStack_58 & 0xff) * (int)(short)iVar3 & 0xffffU) >> 8 |
                  (uVar8 & 0xff00) * iVar6 + iVar3 * (uStack_58 & 0xff00) >> 8 & 0xff00 |
                  ((int)(short)(ushort)(byte)(uVar8 >> 0x18) * (int)(short)iVar6 +
                  (int)(short)(ushort)(byte)(uVar5 >> 0x18) * (int)(short)iVar3) * 0x10000 &
                  0xff000000U;
        }
        goto LAB_00032f42;
      }
      puStack_74[iVar11] = puStack_70[iVar11];
    }
    param_4 = param_4 + -1;
    iVar11 = iVar11 + 1;
    param_3 = param_3 + 1;
    if (param_4 == 0) {
      return (int)puStack_74;
    }
  } while( true );
}

// ===== 00032f8c LCD_DrawBitmapClip

/* exact 1.00 from 0x0802bd94 */

void LCD_DrawBitmapClip(int param_1,int param_2,int param_3,int param_4,undefined4 param_5,
                       int *param_6)

{
  int iVar1;
  
  iVar1 = *DAT_00033004;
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
  do {
    if (*(int *)param_6[3] == 0 || *(int *)param_6[3] == 4) break;
    param_6 = (int *)*param_6;
  } while (param_6 != (int *)0x0);
  GUI__DrawBitmapDev();
  return;
}

// ===== 00033008 GUI__ConvertBitmapLine

/* exact 1.00 from 0x0802be10 */

void GUI__ConvertBitmapLine(int param_1,uint param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  uint uVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined4 *puVar7;
  code *pcVar8;
  uint uVar9;
  uint uVar10;
  
  if ((int)param_2 < 1) {
    return;
  }
  pcVar8 = *(code **)(param_4 + 4);
  puVar7 = (undefined4 *)(param_1 + param_2 * 4);
  if (8 < param_3) {
    if (0x10 < param_3) {
      return;
    }
    if (*(code **)(param_4 + 0x14) != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00033070. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(param_4 + 0x14))(param_1,param_1,param_2,2);
      return;
    }
    puVar4 = (undefined2 *)(param_1 + param_2 * 2);
    do {
      puVar4 = puVar4 + -1;
      uVar1 = (*pcVar8)(*puVar4);
      puVar7 = puVar7 + -1;
      *puVar7 = uVar1;
      param_2 = param_2 - 1;
    } while (param_2 != 0);
    return;
  }
  uVar2 = param_2 - 1;
  if (param_3 == 1) {
    pbVar5 = (byte *)(param_1 + ((int)uVar2 >> 3));
    uVar2 = uVar2 & 7;
    uVar10 = (uint)*pbVar5;
    uVar9 = 0x80 >> uVar2;
    pbVar5 = pbVar5 + -1;
    do {
      puVar7 = puVar7 + -1;
      uVar1 = (*pcVar8)((uVar10 & uVar9) >> (7 - uVar2 & 0xff));
      *puVar7 = uVar1;
      if (uVar2 == 0) {
        pbVar6 = pbVar5 + -1;
        uVar10 = (uint)*pbVar5;
        uVar2 = 7;
        uVar9 = 1;
      }
      else {
        uVar9 = (uVar9 & 0x7f) << 1;
        uVar2 = uVar2 - 1;
        pbVar6 = pbVar5;
      }
      param_2 = param_2 - 1;
      pbVar5 = pbVar6;
    } while (param_2 != 0);
    return;
  }
  if (param_3 == 2) {
    pbVar5 = (byte *)(param_1 + ((int)uVar2 >> 2));
    uVar2 = uVar2 & 3;
    uVar10 = (uint)*pbVar5;
    uVar9 = 0xc0 >> (uVar2 << 1);
    pbVar5 = pbVar5 + -1;
    do {
      puVar7 = puVar7 + -1;
      uVar1 = (*pcVar8)((uVar10 & uVar9) >> (uVar2 * -2 + 6 & 0xff));
      *puVar7 = uVar1;
      if (uVar2 == 0) {
        uVar2 = 3;
        pbVar6 = pbVar5 + -1;
        uVar10 = (uint)*pbVar5;
        uVar9 = 3;
      }
      else {
        uVar9 = (uVar9 & 0x3f) << 2;
        uVar2 = uVar2 - 1;
        pbVar6 = pbVar5;
      }
      param_2 = param_2 - 1;
      pbVar5 = pbVar6;
    } while (param_2 != 0);
    return;
  }
  if (param_3 == 4) {
    pbVar5 = (byte *)(param_1 + ((int)uVar2 >> 1));
    uVar2 = ~param_2 & 1;
    uVar10 = (uint)*pbVar5;
    uVar9 = 0xf0 >> (uVar2 << 2);
    pbVar5 = pbVar5 + -1;
    do {
      puVar7 = puVar7 + -1;
      uVar1 = (*pcVar8)((uVar10 & uVar9) >> (uVar2 * -4 + 4 & 0xff));
      *puVar7 = uVar1;
      if (uVar2 == 0) {
        pbVar6 = pbVar5 + -1;
        uVar10 = (uint)*pbVar5;
        uVar2 = 1;
        uVar9 = 0xf;
      }
      else {
        uVar9 = (uVar9 & 0xf) << 4;
        uVar2 = uVar2 - 1;
        pbVar6 = pbVar5;
      }
      param_2 = param_2 - 1;
      pbVar5 = pbVar6;
    } while (param_2 != 0);
    return;
  }
  if (param_3 != 8) {
    return;
  }
  puVar3 = (undefined1 *)(param_1 + param_2);
  do {
    puVar3 = puVar3 + -1;
    uVar1 = (*pcVar8)(*puVar3);
    puVar7 = puVar7 + -1;
    *puVar7 = uVar1;
    param_2 = param_2 - 1;
  } while (param_2 != 0);
  return;
}

// ===== 0003316c GUI__DrawBitmapDev

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x0802bfa8 */

void GUI__DrawBitmapDev(int param_1,int param_2,int param_3,int param_4,byte *param_5,int param_6)

{
  byte bVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  code *pcVar6;
  uint uVar7;
  code *pcVar8;
  int iVar9;
  int iVar10;
  
  pcVar8 = *(code **)(*(int *)(param_6 + 0xc) + 0x14);
  pcVar6 = *(code **)(*(int *)(param_6 + 0xc) + 0x24);
  if ((pcVar6 != (code *)0x0) && (pcVar6 = (code *)(*pcVar6)(&param_6,1), pcVar6 != (code *)0x0)) {
    (*pcVar6)(param_6,param_1,param_2,param_3);
    return;
  }
  iVar3 = LCD_GetProp(*(undefined1 *)(*DAT_0003338c + 0x11));
  if (iVar3 < 9) {
    iVar9 = 1;
  }
  else if (iVar3 < 0x11) {
    iVar9 = 2;
  }
  else {
    iVar9 = 4;
  }
  uVar7 = 0;
  if (param_4 < param_2) {
    return;
  }
  do {
    if (iVar9 == 1) {
      do {
        switch(iVar3) {
        default:
          break;
        case 1:
          do {
            while (iVar3 = param_1, param_3 < param_1) {
              param_2 = param_2 + 1;
              if (param_4 < param_2) {
                return;
              }
            }
            do {
              iVar9 = (*pcVar8)(param_6,iVar3,param_2);
              *param_5 = (byte)(iVar9 << (7 - uVar7 & 0xff)) |
                         *param_5 & (byte)(0xff7f >> (uVar7 & 0xff));
              uVar4 = uVar7 + 1;
              uVar7 = (int)uVar4 >> (uVar4 & 0xf8);
              iVar3 = iVar3 + 1;
              param_5 = param_5 + ((int)uVar4 >> 3);
            } while (iVar3 <= param_3);
            param_2 = param_2 + 1;
          } while (param_2 <= param_4);
          return;
        case 2:
          do {
            while (iVar3 = param_1, param_3 < param_1) {
              param_2 = param_2 + 1;
              if (param_4 < param_2) {
                return;
              }
            }
            do {
              iVar9 = (*pcVar8)(param_6,iVar3,param_2);
              *param_5 = (byte)(iVar9 << (uVar7 * -2 + 6 & 0xff)) |
                         (byte)(0xff3f >> ((uVar7 & 0x7f) << 1)) & *param_5;
              uVar4 = uVar7 + 1;
              uVar7 = (int)uVar4 >> (uVar4 & 0xfc);
              iVar3 = iVar3 + 1;
              param_5 = param_5 + ((int)uVar4 >> 2);
            } while (iVar3 <= param_3);
            param_2 = param_2 + 1;
          } while (param_2 <= param_4);
          return;
        case 3:
        case 4:
          for (iVar9 = param_1; iVar9 <= param_3; iVar9 = iVar9 + 1) {
            iVar10 = (*pcVar8)(param_6,iVar9,param_2);
            *param_5 = (byte)(iVar10 << (uVar7 * -4 + 4 & 0xff)) |
                       (byte)(0xf << (uVar7 << 2)) & *param_5;
            param_5 = param_5 + uVar7;
            uVar7 = uVar7 ^ 1;
          }
          break;
        case 5:
        case 6:
        case 7:
        case 8:
          for (iVar9 = param_1; iVar9 <= param_3; iVar9 = iVar9 + 1) {
            bVar1 = (*pcVar8)(param_6,iVar9,param_2);
            *param_5 = bVar1;
            param_5 = param_5 + 1;
          }
        }
        param_2 = param_2 + 1;
      } while (param_2 <= param_4);
      return;
    }
    iVar10 = param_1;
    if (iVar9 == 2) {
      for (; iVar10 <= param_3; iVar10 = iVar10 + 1) {
        uVar2 = (*pcVar8)(param_6,iVar10,param_2);
        *(undefined2 *)param_5 = uVar2;
        param_5 = param_5 + 2;
      }
    }
    else if (iVar9 == 4) {
      for (; iVar10 <= param_3; iVar10 = iVar10 + 1) {
        uVar5 = (*pcVar8)(param_6,iVar10,param_2);
        *(undefined4 *)param_5 = uVar5;
        param_5 = param_5 + 4;
      }
    }
    param_2 = param_2 + 1;
  } while (param_2 <= param_4);
  return;
}

// ===== 00033740 WM__MoveWindowEx

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* fuzzy 1.00 from 0x0802c988 */

void WM__MoveWindowEx(undefined4 param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int iVar7;
  code *pcVar8;
  int iStack_70;
  int iStack_68;
  uint local_60;
  int iStack_58;
  int local_54 [3];
  uint local_48;
  undefined4 local_30;
  int iStack_2c;
  int iStack_28;
  
  local_30 = param_1;
  iStack_2c = param_2;
  iStack_28 = param_3;
  local_54[0] = GUI_ALLOC_LockH(param_1);
  iVar7 = (int)*(short *)(local_54[0] + 8);
  iStack_58 = (int)*(short *)(local_54[0] + 10);
  GUI_ALLOC_UnlockH(local_54);
  iVar4 = DAT_000338e8;
  piVar1 = DAT_000338e4;
  iVar2 = *(int *)(DAT_000338e8 + (uint)*(byte *)(*DAT_000338e4 + 0x11) * 4);
  local_60 = (**(code **)(*(int *)(iVar2 + 0xc) + 0x28))(iVar2,8);
  if (0x17 < local_60) {
    local_60 = 0x20;
  }
  puVar3 = *(undefined4 **)(*(int *)(iVar4 + (uint)*(byte *)(*piVar1 + 0x11) * 4) + 0x10);
  pcVar8 = (code *)*puVar3;
  local_48 = (uint)(puVar3[1] != DAT_000338ec);
  iVar4 = GUI__FreeStreamBuffer(0);
  if (iVar4 != 0) {
    return;
  }
  iVar4 = *piVar1;
  iVar2 = ((param_2 + iVar7) - (int)*(short *)(iVar4 + 0xc)) + -1;
  if (iVar2 < 1) {
    iStack_70 = iVar7;
  }
  else {
    iStack_70 = iVar7 - iVar2;
  }
  if (param_2 < *(short *)(iVar4 + 8)) {
    iStack_68 = *(short *)(iVar4 + 8) - param_2;
    param_2 = param_2 + iStack_68;
    iStack_70 = iStack_70 - iStack_68;
  }
  else {
    iStack_68 = 0;
  }
  if (iStack_70 < 1) {
    return;
  }
  iVar2 = ((param_3 + iStack_58) - (int)*(short *)(iVar4 + 0xe)) + -1;
  if (0 < iVar2) {
    iStack_58 = iStack_58 - iVar2;
  }
  if (param_3 < *(short *)(iVar4 + 10)) {
    iVar4 = *(short *)(iVar4 + 10) - param_3;
    param_3 = param_3 + iVar4;
    iStack_58 = iStack_58 - iVar4;
  }
  else {
    iVar4 = 0;
  }
  if (iStack_58 < 1) {
    return;
  }
  do {
    iVar2 = GUI_MEMDEV_GetDataPtr(local_30);
    puVar5 = (undefined4 *)
             GUI__DrawBitmapStream
                       (param_2,param_3,iVar2 + iVar7 * iVar4 * 4 + iStack_68 * 4,iStack_70);
    if (puVar5 == (undefined4 *)0x0) {
      return;
    }
    if ((local_48 != 0) &&
       (iVar2 = WM__MoveWindowEx_frag_0003390a(puVar5,iStack_70,local_60,puVar3), iVar2 == 0)) {
      iVar2 = iVar7;
      if ((code *)puVar3[4] == (code *)0x0) {
        do {
          uVar6 = (*pcVar8)(*puVar5);
          *puVar5 = uVar6;
          iVar2 = iVar2 + -1;
          puVar5 = puVar5 + 1;
        } while (iVar2 != 0);
      }
      else {
        (*(code *)puVar3[4])(puVar5,puVar5,iVar7,4);
      }
    }
    LCD_DrawBitmap(param_2,param_3,iStack_70,1);
    iVar4 = iVar4 + 1;
    iStack_58 = iStack_58 + -1;
    param_3 = param_3 + 1;
  } while (iStack_58 != 0);
  return;
}

// ===== 000338f0 GUI__FreeStreamBuffer

/* exact 1.00 from 0x0802cb38 */

void GUI__FreeStreamBuffer(int param_1)

{
  undefined1 *puVar1;
  undefined1 auStack_10 [4];
  undefined1 auStack_c [4];
  undefined1 auStack_8 [4];
  
  puVar1 = auStack_8;
  if (param_1 == 0) {
    puVar1 = (undefined1 *)0x0;
  }
  GUI__GetStreamBuffer(auStack_10,auStack_c,puVar1,0);
  return;
}

// ===== 0003390a WM__MoveWindowEx_frag_0003390a

/* compiler fragment; callers: WM__MoveWindowEx */

void WM__MoveWindowEx_frag_0003390a(void)

{
  GUI__CompactPixels();
  return;
}

// ===== 0003391a GUI__CompactPixels

/* exact 1.00 from 0x0802cb62 */

undefined4
GUI__CompactPixels(byte *param_1,int param_2,int param_3,undefined4 *param_4,byte *param_5)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  byte *pbVar6;
  int iVar7;
  code *pcVar8;
  
  if (param_5 == (byte *)0x0) {
    param_5 = param_1;
  }
  pcVar8 = (code *)*param_4;
  if (param_3 < 9) {
    if (param_3 == 1) {
      do {
        cVar2 = (*pcVar8)(*(undefined4 *)param_1);
        bVar3 = cVar2 << 7;
        iVar7 = 0;
        pbVar6 = param_1 + 4;
        bVar4 = bVar3;
        if (param_2 != 1) {
          cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 4));
          bVar4 = bVar3 | cVar2 << 6;
          iVar7 = 0;
          pbVar6 = param_1 + 8;
          if (param_2 != 2) {
            cVar1 = (*pcVar8)(*(undefined4 *)(param_1 + 8));
            bVar4 = bVar3 | cVar2 << 6 | cVar1 << 5;
            iVar7 = 0;
            pbVar6 = param_1 + 0xc;
            if (param_2 != 3) {
              cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 0xc));
              bVar4 = bVar4 | cVar2 << 4;
              iVar7 = 0;
              pbVar6 = param_1 + 0x10;
              if (param_2 != 4) {
                cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 0x10));
                bVar4 = bVar4 | cVar2 << 3;
                iVar7 = 0;
                pbVar6 = param_1 + 0x14;
                if (param_2 != 5) {
                  cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 0x14));
                  bVar4 = bVar4 | cVar2 << 2;
                  iVar7 = 0;
                  pbVar6 = param_1 + 0x18;
                  if (param_2 != 6) {
                    cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 0x18));
                    bVar4 = bVar4 | cVar2 << 1;
                    iVar7 = 0;
                    pbVar6 = param_1 + 0x1c;
                    if (param_2 != 7) {
                      pbVar6 = param_1 + 0x20;
                      bVar3 = (*pcVar8)(*(undefined4 *)(param_1 + 0x1c));
                      bVar4 = bVar3 | bVar4;
                      iVar7 = param_2 + -8;
                    }
                  }
                }
              }
            }
          }
        }
        *param_5 = bVar4;
        param_1 = pbVar6;
        param_2 = iVar7;
        param_5 = param_5 + 1;
      } while (iVar7 != 0);
    }
    else if (param_3 == 2) {
      do {
        cVar2 = (*pcVar8)(*(undefined4 *)param_1);
        bVar3 = cVar2 << 6;
        iVar7 = 0;
        pbVar6 = param_1 + 4;
        bVar4 = bVar3;
        if (param_2 != 1) {
          cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 4));
          bVar4 = bVar3 | cVar2 << 4;
          iVar7 = 0;
          pbVar6 = param_1 + 8;
          if (param_2 != 2) {
            cVar1 = (*pcVar8)(*(undefined4 *)(param_1 + 8));
            bVar4 = bVar3 | cVar2 << 4 | cVar1 << 2;
            iVar7 = 0;
            pbVar6 = param_1 + 0xc;
            if (param_2 != 3) {
              pbVar6 = param_1 + 0x10;
              bVar3 = (*pcVar8)(*(undefined4 *)(param_1 + 0xc));
              bVar4 = bVar3 | bVar4;
              iVar7 = param_2 + -4;
            }
          }
        }
        *param_5 = bVar4;
        param_1 = pbVar6;
        param_2 = iVar7;
        param_5 = param_5 + 1;
      } while (iVar7 != 0);
    }
    else if (param_3 == 4) {
      do {
        cVar2 = (*pcVar8)(*(undefined4 *)param_1);
        bVar4 = cVar2 << 4;
        iVar7 = 0;
        pbVar6 = param_1 + 4;
        if (param_2 != 1) {
          pbVar6 = param_1 + 8;
          bVar3 = (*pcVar8)(*(undefined4 *)(param_1 + 4));
          bVar4 = bVar3 | bVar4;
          iVar7 = param_2 + -2;
        }
        *param_5 = bVar4;
        param_1 = pbVar6;
        param_2 = iVar7;
        param_5 = param_5 + 1;
      } while (iVar7 != 0);
    }
    else if (param_3 == 8) {
      if ((code *)param_4[4] == (code *)0x0) {
        do {
          bVar4 = (*pcVar8)(*(undefined4 *)param_1);
          *param_5 = bVar4;
          param_2 = param_2 + -1;
          param_1 = param_1 + 4;
          param_5 = param_5 + 1;
        } while (param_2 != 0);
      }
      else {
        (*(code *)param_4[4])(param_1,param_5,param_2,1);
      }
    }
  }
  else {
    if (0x10 < param_3) {
      return 0;
    }
    if ((code *)param_4[4] == (code *)0x0) {
      do {
        uVar5 = (*pcVar8)(*(undefined4 *)param_1);
        *(undefined2 *)param_5 = uVar5;
        param_2 = param_2 + -1;
        param_1 = param_1 + 4;
        param_5 = param_5 + 2;
      } while (param_2 != 0);
    }
    else {
      (*(code *)param_4[4])(param_1,param_5,param_2,2);
    }
  }
  return 1;
}

// ===== 00033ab0 WM__UpdateChildPositions

/* exact 1.00 from 0x0802ce9c */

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
        iVar14 = GUI_MEMDEV_CreateEx(iVar13,iVar14,iVar9,iVar11,1,DAT_00033c18,DAT_00033c14);
        local_2c = (int *)GUI_ALLOC_LockH(param_1);
        local_2c[9] = iVar14;
        if (iVar14 == 0) {
          GUI_ALLOC_UnlockH(&local_2c);
          WM__DetachWindow(param_1);
          goto LAB_00033bfc;
        }
        local_2c[10] = local_2c[10] | 0x10000;
        GUI_ALLOC_UnlockH(&local_2c);
        uVar7 = GUI_MEMDEV_Select(iVar14);
        WM__SetDesktopOpaque(1);
        uVar8 = GUI_MEMDEV_GetDataPtr(iVar14);
        GUI__memset(uVar8,*DAT_00033c1c,iVar9 * iVar11 * 4);
        puVar5 = DAT_00033c24;
        piVar4 = DAT_00033c20;
        *DAT_00033c20 = param_1;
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
LAB_00033bfc:
    iVar15 = iVar15 + 1;
    if (4 < iVar15) {
      return;
    }
  } while( true );
}

// ===== 00033c28 LCD_GetXSize

/* exact 1.00 from 0x0802d014 */

undefined4 LCD_GetXSize(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((*(byte *)(*DAT_00033c4c + 0x11) < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,1);
  }
  return uVar2;
}

// ===== 00033c50 LCD_GetYSize

/* exact 1.00 from 0x0802d03c */

undefined4 LCD_GetYSize(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((*(byte *)(*DAT_00033c74 + 0x11) < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,2);
  }
  return uVar2;
}

// ===== 00033c78 WM_MoveTo

/* exact 1.00 from 0x0802d064 */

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

// ===== 00033c7e WM_MoveTo_body

/* exact 1.00 from 0x0802d06a */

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

// ===== 00033cc4 WM__SetDesktopOpaque

/* exact 1.00 from 0x0802d0b0 */

undefined1 WM__SetDesktopOpaque(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  
  uVar1 = *DAT_00033ce8;
  *DAT_00033ce8 = param_1 != 0;
  if (param_1 != 0) {
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = 0xffffff;
  }
  WM_SetDesktopColor(uVar2);
  return uVar1;
}

// ===== 00033cec WM__DetachWindow

/* exact 1.00 from 0x0802d0d8 */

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
  piVar2 = DAT_00033d98;
  pcVar1 = DAT_00033d94;
  *DAT_00033d94 = *DAT_00033d94 + '\x01';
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

// ===== 00033e00 WM_MoveWindow

/* exact 1.00 from 0x0802d1ec */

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

// ===== 00033f04 WM_SetDesktopColor

/* exact 1.00 from 0x0802d2f0 */

undefined4 WM_SetDesktopColor(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = *DAT_00033f10;
  *DAT_00033f10 = param_1;
  return uVar1;
}

// ===== 00033f14 GUI_SetDefault

/* exact 1.00 from 0x0802d300 */

undefined1 GUI_SetDefault(void)

{
  undefined1 uVar1;
  
  GUI_SetBkColor(0);
  GUI_SetColor(0xffffff);
  GUI_SetPenSize(1);
  GUI_SetTextMode(0);
  GUI_SetTextAlign(0);
  GUI_GetLayerDevice(0);
  GUI_SetFont(*DAT_00033f50);
  GUI_Lock();
  uVar1 = *(undefined1 *)(*DAT_000340e0 + 0x1a);
  *(undefined1 *)(*DAT_000340e0 + 0x1a) = 0;
  GUI_Unlock();
  return uVar1;
}

// ===== 00033f54 LCD_SetLUTEntryEx

/* exact 1.00 from 0x0802d340 */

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

// ===== 00033f86 WM__ForEachChild

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x0802d372 */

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
LAB_00034018:
      uVar2 = uVar2 & 0xffff | (iVar3 + ((int)uVar2 >> 0x10)) * 0x10000;
    }
    else {
      uVar5 = uVar5 & 0xffff | (iStack_2c + ((int)uVar5 >> 0x10)) * 0x10000;
      if (uVar4 != 0x500) {
        iVar3 = iStack_2c;
        goto LAB_00034018;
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

// ===== 00034078 WM__SendMsgNoData

/* exact 1.00 from 0x0802d464 */

void WM__SendMsgNoData(undefined4 param_1,undefined4 param_2)

{
  undefined4 local_18;
  undefined4 uStack_14;
  
  local_18 = param_2;
  uStack_14 = param_1;
  WM__SendMessage(param_1,&local_18);
  return;
}

// ===== 0003408c GUI_SetPenSize

/* exact 1.00 from 0x0802d478 */

undefined1 GUI_SetPenSize(undefined1 param_1)

{
  undefined1 uVar1;
  
  GUI_Lock();
  uVar1 = *(undefined1 *)(*DAT_000340a4 + 0x18);
  *(undefined1 *)(*DAT_000340a4 + 0x18) = param_1;
  GUI_Unlock();
  return uVar1;
}

// ===== 000340a8 GUI_SetTextAlign

/* exact 1.00 from 0x0802d494 */

int GUI_SetTextAlign(undefined2 param_1)

{
  short sVar1;
  
  GUI_Lock();
  sVar1 = *(short *)(*DAT_000340c4 + 0x2a);
  *(undefined2 *)(*DAT_000340c4 + 0x2a) = param_1;
  GUI_Unlock();
  return (int)sVar1;
}

// ===== 000340e4 WM__MoveWindowLocked

/* exact 1.00 from 0x0802d4d0 */

void WM__MoveWindowLocked(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  GUI_Lock();
  WM__MoveWindow(param_1,param_2,param_3);
  GUI_Unlock();
  return;
}

// ===== 00034102 WM__MoveWindow

/* exact 1.00 from 0x0802d4ee */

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

// ===== 00034202 WM__MoveRectRecursive

/* exact 1.00 from 0x0802d5ee */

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

// ===== 0003427c WM__InvalidateParent

/* exact 1.00 from 0x0802d668 */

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

// ===== 000342a8 GUI__DispCharMono

/* fuzzy 0.96 from 0x0802d7d4 */

void GUI__DispCharMono(uint param_1)

{
  byte bVar1;
  byte bVar2;
  int *piVar3;
  undefined1 uVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  ushort *puVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  bool bVar16;
  bool bVar17;
  
  iVar6 = *DAT_000343dc;
  iVar7 = (int)*(short *)(iVar6 + 0x22);
  iVar12 = (int)*(short *)(iVar6 + 0x24);
  piVar10 = *(int **)(*(int *)(iVar6 + 0x1c) + 0x1c);
  uVar8 = (uint)*(ushort *)(piVar10 + 3);
  bVar17 = param_1 <= uVar8;
  bVar16 = uVar8 == param_1;
  if (!bVar17 || bVar16) {
    bVar17 = *(ushort *)((int)piVar10 + 0xe) <= param_1;
    bVar16 = param_1 == *(ushort *)((int)piVar10 + 0xe);
  }
  if (bVar17 && !bVar16) {
    iVar11 = piVar10[1];
    puVar9 = (ushort *)piVar10[2];
    if (puVar9 == (ushort *)0x0) goto LAB_000343c8;
    uVar8 = (uint)*puVar9;
    bVar17 = param_1 <= uVar8;
    bVar16 = uVar8 == param_1;
    if (!bVar17 || bVar16) {
      bVar17 = puVar9[1] <= param_1;
      bVar16 = param_1 == puVar9[1];
    }
    if (bVar17 && !bVar16) goto LAB_000343c8;
    psVar5 = (short *)(*(int *)(puVar9 + 2) + (param_1 - uVar8 & 0xffff) * 4);
    iVar14 = (int)*psVar5;
    iVar13 = (int)psVar5[1];
  }
  else {
    iVar14 = param_1 - uVar8;
    iVar13 = -1;
    iVar11 = *piVar10;
  }
  if (iVar14 != -1) {
    bVar1 = *(byte *)(*(int *)(iVar6 + 0x1c) + 0x18);
    iVar15 = (int)(short)(ushort)bVar1 * (int)(short)(ushort)*(byte *)((int)piVar10 + 0x12);
    bVar2 = *(byte *)(piVar10 + 4);
    uVar8 = (uint)*(short *)(iVar6 + 0x2a);
    uVar4 = LCD__CallDriver(uVar8);
    iVar6 = *(int *)(*DAT_000343dc + 0x1c);
    LCD_DrawBitmap(iVar7,iVar12,bVar2,bVar1,*(undefined1 *)(iVar6 + 0x1a),
                   *(undefined1 *)(iVar6 + 0x1b),1,*(undefined1 *)((int)piVar10 + 0x12),
                   iVar14 * iVar15 + iVar11,*(undefined4 *)(*DAT_000343dc + 0x38));
    if (iVar13 != -1) {
      LCD__CallDriver(uVar8 | 2);
      iVar6 = *(int *)(*DAT_000343dc + 0x1c);
      LCD_DrawBitmap(iVar7,iVar12,bVar2,bVar1,*(undefined1 *)(iVar6 + 0x1a),
                     *(undefined1 *)(iVar6 + 0x1b),1,*(undefined1 *)((int)piVar10 + 0x12),
                     iVar13 * iVar15 + iVar11,*(undefined4 *)(*DAT_000343dc + 0x38));
    }
    piVar3 = DAT_000343dc;
    if ((*(byte *)(*(int *)(*DAT_000343dc + 0x1c) + 0x18) <
         *(byte *)(*(int *)(*DAT_000343dc + 0x1c) + 0x19)) && (uVar8 != 2)) {
      LCD__CallDriver(uVar8 ^ 4);
      iVar6 = *(int *)(*piVar3 + 0x1c);
      LCD_FillRect(iVar7,(int)(short)(ushort)*(byte *)(iVar6 + 0x18) *
                         (int)(short)(ushort)*(byte *)(iVar6 + 0x1b) + iVar12,
                   (int)(short)(ushort)bVar2 * (int)(short)(ushort)*(byte *)(iVar6 + 0x1a) + iVar7,
                   (uint)*(byte *)(iVar6 + 0x19) + iVar12);
    }
    LCD__CallDriver(uVar4);
  }
LAB_000343c8:
  *(ushort *)(*DAT_000343dc + 0x22) =
       *(short *)(*DAT_000343dc + 0x22) + (ushort)*(byte *)((int)piVar10 + 0x11);
  return;
}

// ===== 000343e0 GUI_MEMDEV__DrawBitLine

/* exact 1.00 from 0x0802d90c */

void GUI_MEMDEV__DrawBitLine(undefined4 param_1,int param_2,int param_3,int param_4,int param_5)

{
  uint *puVar1;
  int *piVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint *puVar9;
  int iVar10;
  int local_30;
  int *local_2c;
  undefined4 local_28;
  
  piVar2 = DAT_00034504;
  local_2c = (int *)GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00034504 + 0x98));
  local_30 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar2 + 0x98));
  puVar9 = (uint *)((param_3 - *(short *)(local_30 + 6)) * *(int *)(local_30 + 0xc) +
                    local_30 + 0x18 + param_2 * 4 + *(short *)(local_30 + 4) * -4);
  GUI_ALLOC_UnlockH(&local_30);
  uVar8 = (param_4 - param_2) + 1;
  iVar10 = local_2c[3];
  uVar7 = **(uint **)(*piVar2 + 0x3c);
  if (local_2c[5] != 0) {
    local_28 = GUI_ALLOC_LockH();
    local_30 = (param_5 - param_3) + 1;
    GUI__DrawPixelsRepeat(local_28,param_2,param_3,uVar8);
    GUI_ALLOC_UnlockH(&local_28);
  }
  for (; param_3 <= param_5; param_3 = param_3 + 1) {
    if ((*(byte *)(*piVar2 + 0x10) & 1) == 0) {
      if (0 < (int)uVar8) {
        puVar4 = puVar9;
        uVar3 = uVar8;
        if (uVar8 < 0x80000000) {
          if ((int)uVar8 < 2) {
            uVar3 = 1;
          }
          puVar4 = puVar9 + -1;
          if ((uVar3 & 1) != 0) {
            *puVar9 = uVar7;
            puVar4 = puVar9;
          }
          for (iVar6 = (int)uVar3 >> 1; iVar6 != 0; iVar6 = iVar6 + -1) {
            puVar4[1] = uVar7;
            puVar4 = puVar4 + 2;
            *puVar4 = uVar7;
          }
        }
        else {
          do {
            *puVar4 = uVar7;
            uVar3 = uVar3 - 1;
            puVar4 = puVar4 + 1;
          } while (uVar3 != 0);
        }
      }
    }
    else {
      uVar3 = (**(code **)(*(int *)(*local_2c + 0x10) + 8))();
      if ((int)uVar8 < 2) {
        uVar5 = 1;
      }
      else {
        uVar5 = uVar8;
      }
      puVar4 = puVar9 + -1;
      if ((uVar5 & 1) != 0) {
        *puVar9 = *puVar9 ^ uVar3;
        puVar4 = puVar9;
      }
      for (iVar6 = (int)uVar5 >> 1; iVar6 != 0; iVar6 = iVar6 + -1) {
        puVar1 = puVar4 + 1;
        puVar4 = puVar4 + 2;
        *puVar1 = *puVar1 ^ uVar3;
        *puVar4 = *puVar4 ^ uVar3;
      }
    }
    puVar9 = (uint *)((int)puVar9 + iVar10);
  }
  GUI_ALLOC_UnlockH(&local_2c);
  return;
}

// ===== 00034508 GUI_MEMDEV__FillRect

/* exact 1.00 from 0x0802da34 */

void GUI_MEMDEV__FillRect(int param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  ushort *puVar5;
  ushort *puVar6;
  int iVar7;
  int local_30;
  int local_2c;
  int local_28 [2];
  
  piVar1 = DAT_0003461c;
  local_2c = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0003461c + 0x98));
  local_30 = 0;
  if (*(int *)(local_2c + 0x14) != 0) {
    local_30 = GUI_ALLOC_LockH();
  }
  local_28[0] = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar6 = (ushort *)
           ((param_3 - *(short *)(local_28[0] + 6)) * *(int *)(local_28[0] + 0xc) +
            local_28[0] + 0x18 + param_2 * 2 + *(short *)(local_28[0] + 4) * -2);
  GUI_ALLOC_UnlockH(local_28);
  iVar7 = *(int *)(local_2c + 0xc);
  iVar3 = *piVar1;
  if ((*(byte *)(iVar3 + 0x10) & 1) == 0) {
    uVar2 = (ushort)**(undefined4 **)(iVar3 + 0x3c);
    if (local_30 == 0) {
      uVar4 = (param_4 - param_3) + 1;
      if (uVar4 < 0x80000000) {
        if ((int)uVar4 < 2) {
          uVar4 = 1;
        }
        if ((uVar4 & 1) != 0) {
          *puVar6 = uVar2;
          puVar6 = (ushort *)((int)puVar6 + iVar7);
        }
        for (iVar3 = (int)uVar4 >> 1; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar6 = uVar2;
          puVar5 = (ushort *)((int)puVar6 + iVar7);
          puVar6 = (ushort *)((int)puVar5 + iVar7);
          *puVar5 = uVar2;
        }
      }
      else {
        do {
          *puVar6 = uVar2;
          puVar6 = (ushort *)((int)puVar6 + iVar7);
          uVar4 = uVar4 - 1;
        } while (uVar4 != 0);
      }
    }
    else {
      do {
        (*(code *)**(undefined4 **)(local_30 + 8))(local_30,param_2,param_3);
        *puVar6 = uVar2;
        param_3 = param_3 + 1;
        puVar6 = (ushort *)((int)puVar6 + iVar7);
      } while (param_3 <= param_4);
    }
  }
  else {
    uVar2 = (**(code **)(*(int *)(param_1 + 0x10) + 8))();
    do {
      if (local_30 != 0) {
        (*(code *)**(undefined4 **)(local_30 + 8))(local_30,param_2,param_3);
      }
      param_3 = param_3 + 1;
      *puVar6 = *puVar6 ^ uVar2;
      puVar6 = (ushort *)((int)puVar6 + *(int *)(local_2c + 0xc));
    } while (param_3 <= param_4);
  }
  GUI_ALLOC_UnlockH(&local_2c);
  if (local_30 != 0) {
    GUI_ALLOC_UnlockH(&local_30);
  }
  return;
}

// ===== 00034738 GUI_DEVICE__Update

void GUI_DEVICE__Update(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_00034784;
  iVar2 = *(int *)(DAT_0003478c + (uint)*(byte *)(*DAT_00034788 + 0x11) * 4);
  (**(code **)(*(int *)(iVar2 + 0xc) + 4))
            (iVar2,*(undefined4 *)(DAT_00034784 + 4),*(undefined4 *)(DAT_00034784 + 8),
             *(undefined4 *)(DAT_00034784 + 0x24),1,*(undefined4 *)(DAT_00034784 + 0x1c),0,
             *(undefined4 *)(DAT_00034784 + 0x10),0,0);
  iVar2 = *(int *)(iVar1 + 0x24);
  *(undefined4 *)(iVar1 + 0x24) = 0;
  *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + iVar2;
  *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(iVar1 + 0x10);
  return;
}

// ===== 000348a8 GUI_MEMDEV__DrawHLine

/* exact 1.00 from 0x0802db4c */

void GUI_MEMDEV__DrawHLine(int param_1,int param_2,uint param_3)

{
  int *piVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  bool bVar11;
  
  iVar4 = DAT_000349a4;
  piVar1 = DAT_000349a0;
  if (param_3 == 0) {
    return;
  }
  iVar3 = *DAT_000349a0;
  iVar8 = (int)*(short *)(iVar3 + 10);
  bVar11 = SBORROW4(iVar8,param_2);
  iVar9 = iVar8 - param_2;
  if (iVar8 <= param_2) {
    iVar8 = (int)*(short *)(iVar3 + 0xe);
    bVar11 = SBORROW4(param_2,iVar8);
    iVar9 = param_2 - iVar8;
  }
  if (iVar8 != param_2 && iVar9 < 0 == bVar11) {
    return;
  }
  iVar8 = (int)*(short *)(iVar3 + 8);
  bVar11 = SBORROW4(iVar8,param_1);
  iVar9 = iVar8 - param_1;
  if (iVar8 <= param_1) {
    iVar8 = (int)*(short *)(iVar3 + 0xc);
    bVar11 = SBORROW4(param_1,iVar8);
    iVar9 = param_1 - iVar8;
  }
  if (iVar8 != param_1 && iVar9 < 0 == bVar11) {
    return;
  }
  if (0xe < param_3) {
    iVar4 = *(int *)(DAT_000349a4 + (uint)*(byte *)(iVar3 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x00034900. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)(iVar4 + 0xc) + 0x18))
              (iVar4,param_1,param_2,**(undefined4 **)(iVar3 + 0x3c));
    return;
  }
  uVar5 = LCD_Index2Color(**(undefined4 **)(iVar3 + 0x3c));
  uVar6 = LCD_GetPixelColor(param_1,param_2);
  puVar2 = DAT_000349a8;
  if (uVar6 >> 0x18 == 0xff) {
    uVar10 = uVar5 >> 0x18;
    if (uVar10 == 0) {
      uVar6 = (uVar5 & 0xffffff | param_3 * -0x11000000 - 0x1000000) & *DAT_000349a8;
    }
    else if (uVar10 < 0xff) {
      iVar9 = param_3 * -0x11 + 0xff;
      uVar6 = (uVar5 & 0xffffff |
              (iVar9 + (uint)((ulonglong)DAT_000349ac * (ulonglong)((0xff - iVar9) * uVar10) >> 0x27
                             )) * 0x1000000) & *DAT_000349a8;
    }
  }
  else {
    uVar6 = (*(code *)*DAT_000349b0)(uVar5,uVar6,param_3 * 0x11 & 0xff);
    uVar6 = uVar6 & *puVar2;
  }
  uVar7 = LCD__SetColorIndex(uVar6);
  iVar4 = *(int *)(iVar4 + (uint)*(byte *)(*piVar1 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0003499c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar4 + 0xc) + 0x18))(iVar4,param_1,param_2,uVar7);
  return;
}

// ===== 000348ae GUI_MEMDEV__DrawHLine_body

/* exact 1.00 from 0x0802db52 */

void GUI_MEMDEV__DrawHLine_body(int param_1,int param_2,uint param_3)

{
  int *piVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  uint uVar10;
  bool bVar11;
  
  iVar2 = DAT_000349a4;
  piVar1 = DAT_000349a0;
  iVar4 = *DAT_000349a0;
  iVar9 = (int)*(short *)(iVar4 + 10);
  bVar11 = SBORROW4(iVar9,param_2);
  iVar5 = iVar9 - param_2;
  if (iVar9 <= param_2) {
    iVar9 = (int)*(short *)(iVar4 + 0xe);
    bVar11 = SBORROW4(param_2,iVar9);
    iVar5 = param_2 - iVar9;
  }
  if (iVar9 != param_2 && iVar5 < 0 == bVar11) {
    return;
  }
  iVar9 = (int)*(short *)(iVar4 + 8);
  bVar11 = SBORROW4(iVar9,param_1);
  iVar5 = iVar9 - param_1;
  if (iVar9 <= param_1) {
    iVar9 = (int)*(short *)(iVar4 + 0xc);
    bVar11 = SBORROW4(param_1,iVar9);
    iVar5 = param_1 - iVar9;
  }
  if (iVar9 != param_1 && iVar5 < 0 == bVar11) {
    return;
  }
  if (0xe < param_3) {
    iVar5 = *(int *)(DAT_000349a4 + (uint)*(byte *)(iVar4 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x00034900. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)(iVar5 + 0xc) + 0x18))
              (iVar5,param_1,param_2,**(undefined4 **)(iVar4 + 0x3c));
    return;
  }
  uVar6 = LCD_Index2Color(**(undefined4 **)(iVar4 + 0x3c));
  uVar7 = LCD_GetPixelColor(param_1,param_2);
  puVar3 = DAT_000349a8;
  if (uVar7 >> 0x18 == 0xff) {
    uVar10 = uVar6 >> 0x18;
    if (uVar10 == 0) {
      uVar7 = (uVar6 & 0xffffff | param_3 * -0x11000000 - 0x1000000) & *DAT_000349a8;
    }
    else if (uVar10 < 0xff) {
      iVar5 = param_3 * -0x11 + 0xff;
      uVar7 = (uVar6 & 0xffffff |
              (iVar5 + (uint)((ulonglong)DAT_000349ac * (ulonglong)((0xff - iVar5) * uVar10) >> 0x27
                             )) * 0x1000000) & *DAT_000349a8;
    }
  }
  else {
    uVar7 = (*(code *)*DAT_000349b0)(uVar6,uVar7,param_3 * 0x11 & 0xff);
    uVar7 = uVar7 & *puVar3;
  }
  uVar8 = LCD__SetColorIndex(uVar7);
  iVar5 = *(int *)(iVar2 + (uint)*(byte *)(*piVar1 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0003499c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar5 + 0xc) + 0x18))(iVar5,param_1,param_2,uVar8);
  return;
}

// ===== 000349b4 LCD_GetPixelColor

/* callgraph 1.00 from 0x0802dc58 */

void LCD_GetPixelColor(void)

{
  LCD_GetPixelIndex();
  LCD_Index2Color();
  return;
}

// ===== 000349c4 LCD_GetPixelIndex

/* exact 1.00 from 0x0802dc68 */

undefined4 LCD_GetPixelIndex(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  bool bVar6;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  iVar2 = DAT_00034a20;
  piVar1 = DAT_00034a1c;
  iVar3 = *(int *)(DAT_00034a20 + (uint)*(byte *)(*DAT_00034a1c + 0x11) * 4);
  (**(code **)(*(int *)(iVar3 + 0xc) + 0x30))(iVar3,&local_20);
  iVar4 = (int)local_20;
  bVar6 = SBORROW4(iVar4,param_1);
  iVar3 = iVar4 - param_1;
  if (iVar4 <= param_1) {
    iVar4 = (int)local_1c;
    bVar6 = SBORROW4(param_1,iVar4);
    iVar3 = param_1 - iVar4;
  }
  if (iVar4 == param_1 || iVar3 < 0 != bVar6) {
    iVar4 = (int)local_1e;
    bVar6 = SBORROW4(iVar4,param_2);
    iVar3 = iVar4 - param_2;
    if (iVar4 <= param_2) {
      iVar4 = (int)local_1a;
      bVar6 = SBORROW4(param_2,iVar4);
      iVar3 = param_2 - iVar4;
    }
    if (iVar4 == param_2 || iVar3 < 0 != bVar6) {
      iVar3 = *(int *)(iVar2 + (uint)*(byte *)(*piVar1 + 0x11) * 4);
      uVar5 = (**(code **)(*(int *)(iVar3 + 0xc) + 0x14))(iVar3,param_1,param_2);
      return uVar5;
    }
  }
  return 0;
}

// ===== 00034d24 GUI_MEMDEV__DrawVLine

/* exact 1.00 from 0x0802dfc8 */

void GUI_MEMDEV__DrawVLine(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  uint *puVar5;
  uint uVar6;
  int iVar7;
  int local_28;
  int *local_24;
  int local_20;
  
  piVar1 = DAT_00034e20;
  local_24 = (int *)GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00034e20 + 0x98));
  local_28 = 0;
  if (local_24[5] != 0) {
    local_28 = GUI_ALLOC_LockH();
  }
  local_20 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar5 = (uint *)((param_3 - *(short *)(local_20 + 6)) * *(int *)(local_20 + 0xc) +
                    local_20 + 0x18 + param_2 * 4 + *(short *)(local_20 + 4) * -4);
  GUI_ALLOC_UnlockH(&local_20);
  iVar3 = *piVar1;
  iVar7 = local_24[3];
  uVar6 = **(uint **)(iVar3 + 0x3c);
  if ((*(byte *)(iVar3 + 0x10) & 1) == 0) {
    if (local_28 == 0) {
      uVar2 = (param_4 - param_3) + 1;
      if (uVar2 < 0x80000000) {
        if ((int)uVar2 < 2) {
          uVar2 = 1;
        }
        if ((uVar2 & 1) != 0) {
          *puVar5 = uVar6;
          puVar5 = (uint *)((int)puVar5 + iVar7);
        }
        for (iVar3 = (int)uVar2 >> 1; iVar3 != 0; iVar3 = iVar3 + -1) {
          puVar4 = (uint *)((int)puVar5 + iVar7);
          *puVar5 = uVar6;
          puVar5 = (uint *)((int)puVar4 + iVar7);
          *puVar4 = uVar6;
        }
      }
      else {
        do {
          *puVar5 = uVar6;
          puVar5 = (uint *)((int)puVar5 + iVar7);
          uVar2 = uVar2 - 1;
        } while (uVar2 != 0);
      }
    }
    else {
      do {
        (*(code *)**(undefined4 **)(local_28 + 8))(local_28,param_2,param_3);
        *puVar5 = uVar6;
        param_3 = param_3 + 1;
        puVar5 = (uint *)((int)puVar5 + iVar7);
      } while (param_3 <= param_4);
    }
  }
  else {
    uVar6 = (**(code **)(*(int *)(*local_24 + 0x10) + 8))();
    do {
      if (local_28 != 0) {
        (*(code *)**(undefined4 **)(local_28 + 8))(local_28,param_2,param_3);
      }
      param_3 = param_3 + 1;
      *puVar5 = *puVar5 ^ uVar6;
      puVar5 = (uint *)((int)puVar5 + local_24[3]);
    } while (param_3 <= param_4);
  }
  GUI_ALLOC_UnlockH(&local_24);
  if (local_28 != 0) {
    GUI_ALLOC_UnlockH(&local_28);
  }
  return;
}

// ===== 00034e24 GUI_MEMDEV__DrawBitmap16

/* exact 1.00 from 0x0802e0c8 */

void GUI_MEMDEV__DrawBitmap16(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  ushort *puVar1;
  int *piVar2;
  int *piVar3;
  ushort uVar4;
  ushort *puVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  ushort *puVar9;
  int iVar10;
  uint uVar11;
  int local_40;
  int local_3c;
  undefined4 local_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int local_28;
  
  piVar2 = DAT_00034f18;
  uVar11 = **(uint **)(*DAT_00034f18 + 0x3c);
  iStack_34 = param_1;
  iStack_30 = param_2;
  iStack_2c = param_3;
  local_28 = param_4;
  local_3c = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00034f18 + 0x98));
  local_40 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar2 + 0x98));
  puVar9 = (ushort *)
           ((param_3 - *(short *)(local_40 + 6)) * *(int *)(local_40 + 0xc) + local_40 + 0x18 +
            param_2 * 2 + *(short *)(local_40 + 4) * -2);
  GUI_ALLOC_UnlockH(&local_40);
  iVar10 = *(int *)(local_3c + 0xc);
  uVar8 = (local_28 - param_2) + 1;
  piVar2 = DAT_00034f18;
  if (*(int *)(local_3c + 0x14) != 0) {
    local_38 = GUI_ALLOC_LockH();
    local_40 = (param_5 - param_3) + 1;
    GUI__DrawPixelsRepeat(local_38,param_2,param_3,uVar8);
    GUI_ALLOC_UnlockH(&local_38);
    piVar2 = DAT_00034f18;
  }
  for (; piVar3 = DAT_00034f18, param_3 <= param_5; param_3 = param_3 + 1) {
    if ((*(byte *)(*DAT_00034f18 + 0x10) & 1) == 0) {
      DAT_00034f18 = piVar2;
      GUI__memset16(puVar9,uVar11 & 0xffff,uVar8);
    }
    else {
      DAT_00034f18 = piVar2;
      uVar4 = (**(code **)(*(int *)(param_1 + 0x10) + 8))();
      if ((int)uVar8 < 2) {
        uVar6 = 1;
      }
      else {
        uVar6 = uVar8;
      }
      puVar5 = puVar9 + -1;
      if ((uVar6 & 1) != 0) {
        *puVar9 = *puVar9 ^ uVar4;
        puVar5 = puVar9;
      }
      for (iVar7 = (int)uVar6 >> 1; iVar7 != 0; iVar7 = iVar7 + -1) {
        puVar1 = puVar5 + 1;
        puVar5 = puVar5 + 2;
        *puVar1 = *puVar1 ^ uVar4;
        *puVar5 = *puVar5 ^ uVar4;
      }
    }
    puVar9 = (ushort *)((int)puVar9 + iVar10);
    piVar2 = DAT_00034f18;
    DAT_00034f18 = piVar3;
  }
  DAT_00034f18 = piVar2;
  GUI_ALLOC_UnlockH(&local_3c);
  return;
}

// ===== 00034f1c GUI__memset16

/* exact 1.00 from 0x0802e1c0 */

void GUI__memset16(int *param_1,int param_2,uint param_3)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  piVar2 = param_1;
  if (((uint)param_1 & 2) != 0) {
    piVar2 = (int *)((int)param_1 + 2);
    *(short *)param_1 = (short)param_2;
    param_3 = param_3 - 1;
  }
  uVar4 = param_3 >> 1;
  if (uVar4 != 0) {
    iVar1 = param_2 * 0x10001;
    piVar3 = piVar2;
    if (3 < uVar4) {
      *piVar2 = iVar1;
      uVar4 = uVar4 - 4;
      piVar2[1] = iVar1;
      piVar3 = piVar2 + 4;
      piVar2[2] = iVar1;
      piVar2[3] = iVar1;
      if (3 < (int)uVar4) {
        iVar5 = (int)(-uVar4 + ((uint)((int)-uVar4 >> 0x1f) >> 0x1e)) >> 2;
        iVar6 = -iVar5;
        piVar2 = piVar3;
        if (iVar5 != 0 && -1 < iVar6) {
          do {
            *piVar2 = iVar1;
            iVar6 = iVar6 + -1;
            piVar2[1] = iVar1;
            piVar2[2] = iVar1;
            piVar2[3] = iVar1;
            piVar2 = piVar2 + 4;
          } while (iVar6 != 0);
          piVar3 = piVar3 + iVar5 * -4;
          uVar4 = uVar4 + iVar5 * 4;
        }
      }
    }
    piVar2 = piVar3;
    if ((int)uVar4 < 1) {
      for (; uVar4 != 0; uVar4 = uVar4 - 1) {
        *piVar2 = iVar1;
        piVar2 = piVar2 + 1;
      }
    }
    else {
      piVar2 = piVar3 + -1;
      if ((uVar4 & 1) != 0) {
        *piVar3 = iVar1;
        piVar2 = piVar3;
      }
      for (iVar6 = (int)uVar4 >> 1; iVar6 != 0; iVar6 = iVar6 + -1) {
        piVar2[1] = iVar1;
        piVar2 = piVar2 + 2;
        *piVar2 = iVar1;
      }
      piVar2 = piVar3 + uVar4;
    }
  }
  if ((param_3 & 1) != 0) {
    *(short *)piVar2 = (short)param_2;
  }
  return;
}

// ===== 00034fc4 GUIPROP_DispChar

/* fuzzy 0.97 from 0x0802e268 */

void GUIPROP_DispChar(uint param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  ushort *puVar8;
  byte *pbVar9;
  int iVar10;
  bool bVar11;
  bool bVar12;
  
  piVar4 = DAT_000350b0;
  iVar10 = (int)*(short *)(*DAT_000350b0 + 0x2a);
  puVar8 = *(ushort **)(*(int *)(*DAT_000350b0 + 0x1c) + 0x1c);
  if (puVar8 == (ushort *)0x0) {
    return;
  }
  while( true ) {
    bVar12 = param_1 <= *puVar8;
    bVar11 = *puVar8 == param_1;
    if (!bVar12 || bVar11) {
      bVar12 = puVar8[1] <= param_1;
      bVar11 = param_1 == puVar8[1];
    }
    if (!bVar12 || bVar11) break;
    puVar8 = *(ushort **)(puVar8 + 4);
    if (puVar8 == (ushort *)0x0) {
      return;
    }
  }
  if (puVar8 == (ushort *)0x0) {
    return;
  }
  pbVar9 = (byte *)(*(int *)(puVar8 + 2) + (param_1 - *puVar8) * 8);
  uVar5 = LCD__CallDriver(iVar10);
  iVar6 = *piVar4;
  LCD_DrawBitmap((int)*(short *)(iVar6 + 0x22),(int)*(short *)(iVar6 + 0x24),*pbVar9,
                 *(undefined1 *)(*(int *)(iVar6 + 0x1c) + 0x18));
  iVar6 = *(int *)(*piVar4 + 0x1c);
  bVar1 = *(byte *)(iVar6 + 0x19);
  bVar2 = *(byte *)(iVar6 + 0x18);
  if (bVar2 < bVar1) {
    bVar3 = *(byte *)(iVar6 + 0x1b);
    if (iVar10 != 2) {
      uVar7 = GUI_GetColor();
      GUI_GetBkColor();
      GUI_SetColor();
      iVar10 = *piVar4;
      LCD_FillRect((int)*(short *)(iVar10 + 0x22),
                   (int)*(short *)(iVar10 + 0x24) +
                   (int)(short)(ushort)bVar2 * (int)(short)(ushort)bVar3,
                   (int)(short)(ushort)*pbVar9 *
                   (int)(short)(ushort)*(byte *)(*(int *)(iVar10 + 0x1c) + 0x1b) +
                   (int)*(short *)(iVar10 + 0x22),
                   (int)*(short *)(iVar10 + 0x24) +
                   (int)(short)(ushort)bVar1 * (int)(short)(ushort)bVar3);
      GUI_SetColor(uVar7);
    }
  }
  LCD__CallDriver(uVar5);
  iVar10 = *piVar4;
  *(ushort *)(iVar10 + 0x22) =
       (ushort)pbVar9[1] * (ushort)*(byte *)(*(int *)(iVar10 + 0x1c) + 0x1a) +
       *(short *)(iVar10 + 0x22);
  return;
}

// ===== 000350b4 GUI__DispCharsProp

/* fuzzy 0.91 from 0x0802e358 */

void GUI__DispCharsProp(undefined4 param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  int *piVar3;
  short sVar4;
  int iVar5;
  ushort *puVar6;
  int iVar7;
  undefined4 uVar8;
  code *pcVar9;
  short sVar10;
  int iVar11;
  int iVar12;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  undefined4 uStack_20;
  int iStack_1c;
  
  piVar3 = DAT_00035190;
  iVar11 = 0;
  sVar10 = 0;
  bVar1 = *(byte *)(*(int *)(*DAT_00035190 + 0x1c) + 0x19);
  bVar2 = *(byte *)(*(int *)(*DAT_00035190 + 0x1c) + 0x1b);
  iVar12 = param_2 + -1;
  uStack_20 = param_1;
  iStack_1c = param_2;
  if (-1 < iVar12) {
    do {
      iVar5 = GUI_UC__GetCharCodeInc(&uStack_20);
      puVar6 = (ushort *)GUIPROP__FindChar(*(undefined4 *)(*(int *)(*piVar3 + 0x1c) + 0x1c),iVar5);
      if ((puVar6 != (ushort *)0x0) &&
         (iVar7 = *(int *)(puVar6 + 2) + (iVar5 - (uint)*puVar6) * 0xc,
         iVar7 = (int)(short)((ushort)*(byte *)(iVar7 + 4) + (short)*(char *)(iVar7 + 2)) *
                 (int)(short)(ushort)*(byte *)(*(int *)(*piVar3 + 0x1c) + 0x1a), 0 < iVar7)) {
        iVar11 = iVar11 + iVar7;
      }
      sVar10 = (short)iVar11;
      iVar12 = iVar12 + -1;
    } while (-1 < iVar12);
    if (iVar5 != 0) {
      sVar4 = GUI_UC__GetNumBytesDiff(iVar5);
      sVar10 = sVar10 + sVar4;
    }
  }
  local_28 = *(short *)(*piVar3 + 0x22);
  local_26 = *(short *)(*piVar3 + 0x24);
  local_24 = local_28 + sVar10 + -1;
  pcVar9 = (code *)((int)(short)(ushort)bVar1 * (int)(short)(ushort)bVar2 + -1);
  local_22 = local_26 + (short)pcVar9;
  iVar11 = *DAT_00035194;
  if (iVar11 != 0) {
    pcVar9 = *(code **)(iVar11 + 8);
  }
  if (iVar11 != 0 && pcVar9 != (code *)0x0) {
    (*pcVar9)(&local_28);
  }
  uVar8 = GUI_GetColor();
  if ((*(byte *)(*piVar3 + 0x2a) & 4) == 0) {
    GUI_GetBkColor();
  }
  else {
    GUI_GetColor();
  }
  GUI_SetColor();
  LCD_FillRect((int)local_28,(int)local_26,(int)local_24,(int)local_22);
  GUI_SetColor(uVar8);
  *DAT_00035198 = 1;
  return;
}

// ===== 0003519c GUIPROP__FindChar

/* fuzzy 1.00 from 0x0802e43c */

void GUIPROP__FindChar(ushort *param_1,uint param_2)

{
  if (param_1 == (ushort *)0x0) {
    return;
  }
  while ((param_2 < *param_1 || (param_1[1] < param_2))) {
    param_1 = *(ushort **)(param_1 + 4);
    if (param_1 == (ushort *)0x0) {
      return;
    }
  }
  return;
}

// ===== 000351b8 GUI_UC__GetNumBytesDiff

/* exact 1.00 from 0x0802e458 */

int GUI_UC__GetNumBytesDiff(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int local_10;
  
  iVar2 = 0;
  local_10 = 0;
  iVar1 = GUI_UC_Encode(param_1,&local_10);
  if (iVar1 < local_10) {
    iVar2 = local_10 - iVar1;
  }
  return iVar2;
}

// ===== 000351d0 GUI__DrawBitmapCached

/* exact 1.00 from 0x0802e54c */

void GUI__DrawBitmapCached
               (undefined4 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4,
               undefined2 param_5,undefined4 param_6)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined2 *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  
  iVar10 = *DAT_00035290;
  if ((*(byte *)(iVar10 + 0x10) & 2) != 0) {
    (*(code *)*DAT_00035294)();
    return;
  }
  iVar9 = **(int **)(iVar10 + 0x38);
  iVar10 = **(int **)(iVar10 + 0x3c);
  if ((DAT_00035294[1] != iVar10) || (DAT_00035294[2] != iVar9)) {
    uVar3 = LCD_Index2Color(iVar9);
    uVar4 = LCD_Index2Color(iVar10);
    puVar1 = DAT_00035298;
    uVar8 = 1;
    *DAT_00035298 = uVar3;
    do {
      uVar5 = GUI__AlphaBlendColor(uVar4,uVar3,uVar8 & 0xff);
      puVar1[uVar8] = uVar5;
      uVar8 = uVar8 + 1;
    } while ((int)uVar8 < 0xf);
    puVar1[0xf] = uVar4;
    GUI__AllocAlphaBuffer(DAT_0003529c);
    puVar1 = DAT_00035294;
    DAT_00035294[1] = iVar10;
    puVar1[2] = iVar9;
  }
  puVar6 = DAT_000352a0;
  iVar10 = DAT_0003529c;
  *DAT_000352a0 = param_3;
  puVar6[1] = param_4;
  puVar6[2] = param_5;
  *(undefined4 *)(puVar6 + 4) = param_6;
  *(undefined1 *)(iVar10 + 4) = *DAT_000352a4;
  puVar6 = (undefined2 *)(iVar10 + 0xc);
  iVar9 = *(int *)(iVar10 + 0x18);
  uVar7 = GUI_GetLayerDevice(0);
  uVar8 = uVar7;
  if (iVar9 != 0) {
    uVar8 = (uint)*(byte *)(iVar9 + 4);
  }
  if (iVar9 != 0 && uVar8 != 0) {
    uVar8 = uVar7 | 2;
  }
  else {
    uVar8 = uVar7 & 0xfffffffd;
  }
  GUI_GetLayerDevice(uVar8);
  piVar2 = DAT_0003540c;
  if (*(undefined4 **)(iVar10 + 0x1c) == (undefined4 *)0x0) {
    iVar9 = (*(code *)*DAT_00035410)
                      (*(undefined4 *)(iVar10 + 0x18),puVar6,*(undefined1 *)(*DAT_0003540c + 0x11));
    if (iVar9 == 0) {
      if (*(short *)(iVar10 + 0x12) == 1) {
        iVar9 = *(int *)(*piVar2 + 0x38);
      }
      else {
        iVar9 = 0;
      }
    }
    LCD_DrawBitmap(param_1,param_2,*puVar6,*(undefined2 *)(iVar10 + 0xe),1,1,
                   *(undefined2 *)(iVar10 + 0x12),*(undefined2 *)(iVar10 + 0x10),
                   *(undefined4 *)(iVar10 + 0x14),iVar9);
  }
  else {
    (*(code *)**(undefined4 **)(iVar10 + 0x1c))
              (param_1,param_2,*puVar6,*(undefined2 *)(iVar10 + 0xe),*(undefined4 *)(iVar10 + 0x14),
               *(undefined4 *)(iVar10 + 0x18),1,1);
  }
  GUI_GetLayerDevice(uVar7);
  return;
}

// ===== 000352a8 GUI__AlphaBlendColor

/* exact 1.00 from 0x0802e624 */

uint GUI__AlphaBlendColor(uint param_1,uint param_2,int param_3)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  
  puVar1 = DAT_00035310;
  if (param_2 >> 0x18 != 0xff) {
    uVar3 = (*(code *)*DAT_00035318)(param_1,param_2,param_3 * 0x11 & 0xff);
    return uVar3 & *puVar1;
  }
  uVar3 = param_1 >> 0x18;
  if (uVar3 == 0) {
    uVar3 = param_1 & 0xffffff | param_3 * -0x11000000 - 0x1000000U;
  }
  else {
    if (0xfe < uVar3) {
      return param_2;
    }
    iVar2 = param_3 * -0x11 + 0xff;
    uVar3 = param_1 & 0xffffff |
            (iVar2 + (uint)((ulonglong)DAT_00035314 * (ulonglong)((0xff - iVar2) * uVar3) >> 0x27))
            * 0x1000000;
  }
  return uVar3 & *DAT_00035310;
}

// ===== 0003531c GUI__AllocAlphaBuffer

/* exact 1.00 from 0x0802e698 */

int GUI__AllocAlphaBuffer(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = DAT_0003536c;
  if (param_1 == (int *)0x0) {
    return 0;
  }
  iVar5 = param_1[2];
  if (iVar5 != 0) {
    if ((DAT_0003536c[1] != 0) && (iVar3 = *param_1, iVar3 < 0x101)) {
      if (*DAT_0003536c < iVar3) {
        iVar3 = *DAT_0003536c;
      }
      iVar4 = 0;
      if (0 < iVar3) {
        do {
          uVar2 = LCD__SetColorIndex(*(undefined4 *)(iVar5 + iVar4 * 4));
          *(undefined4 *)(piVar1[1] + iVar4 * 4) = uVar2;
          iVar4 = iVar4 + 1;
        } while (iVar4 < iVar3);
      }
      return piVar1[1];
    }
  }
  return 0;
}

// ===== 000355ac GUIPROP_DispCharEx

/* fuzzy 1.00 from 0x0802e928 */

void GUIPROP_DispCharEx(int param_1)

{
  short sVar1;
  int *piVar2;
  ushort *puVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  
  piVar2 = DAT_00035664;
  sVar1 = *(short *)(*DAT_00035664 + 0x2a);
  puVar3 = (ushort *)
           GUIPROP__FindChar(*(undefined4 *)(*(int *)(*DAT_00035664 + 0x1c) + 0x1c),param_1);
  if (puVar3 == (ushort *)0x0) {
    return;
  }
  puVar5 = (undefined1 *)(*(int *)(puVar3 + 2) + (param_1 - (uint)*puVar3) * 0xc);
  uVar4 = LCD__CallDriver((int)sVar1);
  if ((undefined4 *)*DAT_00035668 == (undefined4 *)0x0) {
    GUI__DrawBitmapCached
              ((int)*(short *)(*piVar2 + 0x22) + (int)(char)puVar5[2],
               (int)*(short *)(*piVar2 + 0x24) + (int)(char)puVar5[3],*puVar5,puVar5[1]);
  }
  else {
    (**(code **)*DAT_00035668)
              ((int)*(short *)(*piVar2 + 0x22) + (int)(char)puVar5[2],
               (int)*(short *)(*piVar2 + 0x24) + (int)(char)puVar5[3],*puVar5,puVar5[1]);
  }
  LCD__CallDriver(uVar4);
  *(ushort *)(*piVar2 + 0x22) = *(short *)(*piVar2 + 0x22) + (ushort)(byte)puVar5[4];
  return;
}

// ===== 00035724 GUI_MEMDEV__GetBitLine

/* fuzzy 1.00 from 0x0802e9e8 */

int GUI_MEMDEV__GetBitLine(int param_1,uint *param_2,int param_3)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  byte *pbVar6;
  
  uVar4 = *param_2;
  if (param_3 < *(short *)(param_1 + 6)) {
    pbVar6 = (byte *)(param_3 * *(int *)(param_1 + 0x10) + param_1 + 0x14 + ((int)uVar4 >> 3));
    if ((int)uVar4 < (int)*(short *)(param_1 + 4)) {
      iVar5 = (*(short *)(param_1 + 4) + -1 >> 3) - ((int)uVar4 >> 3);
      uVar2 = (uint)*pbVar6 << (uVar4 & 7) & 0xff;
      while (pbVar6 = pbVar6 + 1, uVar2 == 0) {
        if (iVar5 == 0) {
          return 0;
        }
        iVar5 = iVar5 + -1;
        uVar4 = uVar4 + 8 & 0xfffffff8;
        uVar2 = (uint)*pbVar6;
      }
      for (; (uVar2 & 0x80) == 0; uVar2 = (uVar2 & 0x7f) << 1) {
        uVar4 = uVar4 + 1;
      }
      uVar3 = uVar4;
      if (uVar2 == 0xff) {
        uVar3 = uVar4 + 7;
      }
      if (uVar2 != 0xff && (uVar2 & 0x40) != 0) {
        do {
          uVar2 = (uVar2 & 0x7f) << 1;
          uVar3 = uVar3 + 1;
        } while ((uVar2 & 0x40) != 0);
      }
      if ((~uVar3 & 7) == 0) {
        while (iVar5 = iVar5 + -1, -1 < iVar5) {
          bVar1 = *pbVar6;
          if (bVar1 != 0xff) goto joined_r0x000357bc;
          uVar3 = uVar3 + 8;
          pbVar6 = pbVar6 + 1;
        }
      }
      goto LAB_000357ca;
    }
  }
  return 0;
joined_r0x000357bc:
  for (; (bVar1 & 0x80) != 0; bVar1 = bVar1 << 1) {
    uVar3 = uVar3 + 1;
  }
LAB_000357ca:
  *param_2 = uVar4;
  return (uVar3 - uVar4) + 1;
}

// ===== 000357dc GUIPROP_DispChar2

/* fuzzy 1.00 from 0x0802eb50 */

void GUIPROP_DispChar2(int param_1)

{
  short sVar1;
  int *piVar2;
  ushort *puVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  int iVar6;
  
  piVar2 = DAT_00035884;
  sVar1 = *(short *)(*DAT_00035884 + 0x2a);
  puVar3 = (ushort *)
           GUIPROP__FindChar2(*(undefined4 *)(*(int *)(*DAT_00035884 + 0x1c) + 0x1c),param_1);
  if (puVar3 == (ushort *)0x0) {
    return;
  }
  puVar5 = (undefined1 *)(*(int *)(puVar3 + 2) + (param_1 - (uint)*puVar3) * 8);
  uVar4 = LCD__CallDriver((int)sVar1);
  if ((undefined4 *)*DAT_00035888 == (undefined4 *)0x0) {
    iVar6 = *piVar2;
    GUI__DrawBitmapCached
              ((int)*(short *)(iVar6 + 0x22),(int)*(short *)(iVar6 + 0x24),*puVar5,
               *(undefined1 *)(*(int *)(iVar6 + 0x1c) + 0x18));
  }
  else {
    iVar6 = *piVar2;
    (**(code **)*DAT_00035888)
              ((int)*(short *)(iVar6 + 0x22),(int)*(short *)(iVar6 + 0x24),*puVar5,
               *(undefined1 *)(*(int *)(iVar6 + 0x1c) + 0x18));
  }
  LCD__CallDriver(uVar4);
  *(ushort *)(*piVar2 + 0x22) = *(short *)(*piVar2 + 0x22) + (ushort)(byte)puVar5[1];
  return;
}

// ===== 0003588c GUIPROP__FindChar2

/* callgraph 1.00 from 0x0802ec00 */

void GUIPROP__FindChar2(ushort *param_1,uint param_2)

{
  if (param_1 == (ushort *)0x0) {
    return;
  }
  while ((param_2 < *param_1 || (param_1[1] < param_2))) {
    param_1 = *(ushort **)(param_1 + 4);
    if (param_1 == (ushort *)0x0) {
      return;
    }
  }
  return;
}

// ===== 000358a8 WM__DesktopCallback

/* exact 1.00 from 0x0802ec1c */

void WM__DesktopCallback(int *param_1)

{
  int iVar1;
  int iVar2;
  
  if (*param_1 == 0xe) {
    if (((undefined4 *)param_1[3])[1] != 1) {
      return;
    }
    if (*(int *)(DAT_00035968 + 8) == 0) {
      *(undefined4 *)(DAT_00035968 + 8) = *(undefined4 *)param_1[3];
    }
    GUI_X_ExecIdleHook();
    return;
  }
  if (*param_1 == 0xf) {
    iVar1 = 0;
    do {
      if (*(int *)(DAT_00035950 + iVar1 * 4) == param_1[1]) goto LAB_000358f8;
      if (*(int *)(DAT_00035950 + iVar1 * 4 + 4) == param_1[1]) {
        iVar1 = iVar1 + 1;
        goto LAB_000358f8;
      }
      iVar1 = iVar1 + 2;
    } while (iVar1 < 0x10);
    iVar1 = -1;
LAB_000358f8:
    if (*(int *)(DAT_00035954 + iVar1 * 4) != 0xfffffff) {
      GUI_SetBkColor();
      GUI_Clear();
    }
  }
  iVar2 = *param_1;
  iVar1 = param_1[1];
  if (iVar2 == 0x17) {
    param_1[3] = iVar1;
    return;
  }
  if (iVar2 < 0x18) {
    if (iVar2 == 0xe) {
      WM_SendToParent(iVar1,param_1);
      return;
    }
    if (iVar2 == 0x14) {
      WM_GetClientRectEx(iVar1,param_1[3]);
    }
  }
  else {
    if (iVar2 == 0x22) {
      param_1[3] = 0xfffffff;
      return;
    }
    if (iVar2 == 0x28) {
      WM_InvalidateRect(iVar1,0);
      return;
    }
  }
  param_1[3] = 0;
  return;
}

// ===== 0003596c GUI_Clear

/* exact 1.00 from 0x0802ece0 */

void GUI_Clear(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  GUI_GotoXY(0);
  GUI_Lock();
  uVar1 = LCD__CallDriver(4);
  iVar4 = *(int *)(*(int *)(DAT_000359d8 + 0xc) + 0x4c);
  iVar2 = *(int *)(*(int *)(DAT_000359d8 + 0xc) + 0x50);
  iVar6 = iVar4 + -0x3fff;
  iVar5 = iVar2 + -0x3fff;
  iVar4 = iVar4 + 0x3fff;
  iVar2 = iVar2 + 0x3fff;
  local_20 = (undefined2)iVar6;
  local_1c = (undefined2)iVar4;
  local_1e = (undefined2)iVar5;
  local_1a = (undefined2)iVar2;
  iVar3 = WM__InitIVRSearch(&local_20);
  while (iVar3 != 0) {
    LCD_FillRect(iVar6,iVar5,iVar4,iVar2);
    iVar3 = WM__GetNextIVR();
  }
  LCD__CallDriver(uVar1);
  GUI_Unlock();
  return;
}

// ===== 000359dc LCD__FillRectHook

/* exact 1.00 from 0x0802ed50 */

void LCD__FillRectHook(int param_1,int param_2,uint param_3,int param_4)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  ushort *puVar6;
  
  iVar3 = DAT_00035a80;
  iVar2 = DAT_00035a7c;
  if (*(code **)(DAT_00035a78 + 4) != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x000359f2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(DAT_00035a78 + 4))();
    return;
  }
  puVar6 = (ushort *)((param_3 - 1) * param_4 + param_1);
  puVar4 = (uint *)(param_2 + param_3 * 4 + -4);
  if (0x7fffffff < param_3) {
    do {
      uVar1 = *puVar6;
      puVar6 = (ushort *)((int)puVar6 - param_4);
      *puVar4 = (uint)CONCAT12(*(undefined1 *)(iVar2 + (uVar1 & 0x1f)),
                               CONCAT11(*(undefined1 *)(iVar3 + ((uVar1 & 0x7ff) >> 5)),
                                        *(undefined1 *)(iVar2 + (uint)(uVar1 >> 0xb))));
      param_3 = param_3 - 1;
      puVar4 = puVar4 + -1;
    } while (param_3 != 0);
    return;
  }
  if ((int)param_3 < 2) {
    param_3 = 1;
  }
  iVar5 = 0;
  do {
    param_3 = param_3 - 1;
    uVar1 = *(ushort *)((int)puVar6 - param_4 * iVar5);
    iVar5 = iVar5 + 1;
    *puVar4 = (uint)CONCAT12(*(undefined1 *)(iVar2 + (uVar1 & 0x1f)),
                             CONCAT11(*(undefined1 *)(iVar3 + ((uVar1 & 0x7ff) >> 5)),
                                      *(undefined1 *)(iVar2 + (uint)(uVar1 >> 0xb))));
    puVar4 = puVar4 + -1;
  } while (param_3 != 0);
  return;
}

// ===== 00035a84 GUI__InitColorConv

undefined4 GUI__InitColorConv(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  iVar2 = LCD_GetProp(*(undefined1 *)(*DAT_00035b18 + 0x11));
  piVar1 = DAT_00035b1c;
  DAT_00035b1c[7] = iVar2;
  if (iVar2 == 0x18) {
    iVar2 = 0x20;
  }
  piVar1[7] = iVar2;
  if (iVar2 < 9) {
    uVar5 = 1;
  }
  else if (iVar2 < 0x11) {
    uVar5 = 2;
  }
  else {
    uVar5 = 4;
  }
  uVar4 = uVar5 * ((param_3 - param_1) + 1);
  uVar3 = LCD_GetBitsPerPixelMax();
  if (uVar3 < uVar4) {
    uVar3 = uVar5 * (uVar3 / uVar5);
  }
  else {
    uVar3 = uVar4;
  }
  *piVar1 = param_1;
  piVar1[6] = uVar5;
  piVar1[8] = (int)uVar3 / (int)uVar5;
  piVar1[9] = 0;
  piVar1[1] = param_1;
  piVar1[2] = param_2;
  iVar2 = GUI_ALLOC_AllocNoInit(uVar4);
  piVar1[3] = iVar2;
  if (iVar2 == 0) {
    return 1;
  }
  iVar2 = GUI_ALLOC_LockH(iVar2);
  piVar1[4] = iVar2;
  piVar1[5] = iVar2;
  if (piVar1[7] < 8) {
    *(undefined1 *)(piVar1 + 10) = *(undefined1 *)((1 << (piVar1[7] & 0xffU)) + DAT_00035b20 + -1);
    piVar1[0xb] = 0;
  }
  return 0;
}

// ===== 00035b24 LCD_GetBitsPerPixelMax

int LCD_GetBitsPerPixelMax(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  GUI_ALLOC__Init();
  iVar1 = 0xf;
  do {
    if (*(int *)(DAT_00035b64 + iVar1 * 8 + 0x44) != 0) {
      iVar1 = *(int *)(*(int *)(DAT_00035b64 + iVar1 * 8 + 0x44) + 8);
      if (iVar1 != 0) {
        do {
          if (uVar3 < *(uint *)(iVar1 + 4)) {
            uVar3 = *(uint *)(iVar1 + 4);
          }
          iVar2 = *(int *)(iVar1 + 8);
          iVar1 = 0;
          if (iVar2 != 0) {
            iVar1 = *(int *)(iVar2 + 8);
          }
        } while (iVar2 != 0 && iVar1 != 0);
      }
      break;
    }
    iVar1 = iVar1 + -1;
  } while (-1 < iVar1);
  return uVar3 - 0xc;
}

// ===== 00035c08 LCD__DrawBitLineHook

/* fuzzy 0.93 from 0x0802ee98 */

void LCD__DrawBitLineHook(uint *param_1,short *param_2,uint param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar2 = DAT_00035c9c;
  iVar1 = DAT_00035c98;
  if ((code *)*DAT_00035c94 != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00035c1e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)*DAT_00035c94)();
    return;
  }
  if (0x7fffffff < param_3) {
    do {
      uVar3 = *param_1;
      *param_2 = (ushort)*(byte *)(iVar1 + ((uVar3 & 0xffffff) >> 0x10)) +
                 (ushort)*(byte *)(iVar2 + ((uVar3 & 0xffff) >> 8)) * 0x20 +
                 (ushort)*(byte *)(iVar1 + (uVar3 & 0xff)) * 0x800;
      param_2 = (short *)((int)param_2 + param_4);
      param_3 = param_3 - 1;
      param_1 = param_1 + 1;
    } while (param_3 != 0);
    return;
  }
  if ((int)param_3 < 2) {
    param_3 = 1;
  }
  iVar4 = 1;
  do {
    uVar3 = *param_1;
    *param_2 = (ushort)*(byte *)(iVar1 + ((uVar3 & 0xffffff) >> 0x10)) +
               (ushort)*(byte *)(iVar2 + ((uVar3 & 0xffff) >> 8)) * 0x20 +
               (ushort)*(byte *)(iVar1 + (uVar3 & 0xff)) * 0x800;
    iVar4 = iVar4 + 1;
    param_2 = (short *)((int)param_2 + param_4);
    param_1 = param_1 + 1;
  } while (iVar4 <= (int)param_3);
  return;
}

// ===== 00035d34 GUI__ConvertBuffer

void GUI__ConvertBuffer(int param_1,int param_2,uint param_3,int param_4)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  ushort *puVar6;
  
  iVar3 = DAT_00035dc0;
  iVar2 = DAT_00035dbc;
  puVar6 = (ushort *)((param_3 - 1) * param_4 + param_1);
  puVar4 = (uint *)(param_2 + param_3 * 4 + -4);
  if (0x7fffffff < param_3) {
    do {
      uVar1 = *puVar6;
      puVar6 = (ushort *)((int)puVar6 - param_4);
      *puVar4 = (uint)CONCAT12(*(undefined1 *)(iVar2 + (uint)(uVar1 >> 0xb)),
                               CONCAT11(*(undefined1 *)(iVar3 + ((uVar1 & 0x7ff) >> 5)),
                                        *(undefined1 *)(iVar2 + (uVar1 & 0x1f))));
      param_3 = param_3 - 1;
      puVar4 = puVar4 + -1;
    } while (param_3 != 0);
    return;
  }
  if ((int)param_3 < 2) {
    param_3 = 1;
  }
  iVar5 = 0;
  do {
    param_3 = param_3 - 1;
    uVar1 = *(ushort *)((int)puVar6 - param_4 * iVar5);
    iVar5 = iVar5 + 1;
    *puVar4 = (uint)CONCAT12(*(undefined1 *)(iVar2 + (uint)(uVar1 >> 0xb)),
                             CONCAT11(*(undefined1 *)(iVar3 + ((uVar1 & 0x7ff) >> 5)),
                                      *(undefined1 *)(iVar2 + (uVar1 & 0x1f))));
    puVar4 = puVar4 + -1;
  } while (param_3 != 0);
  return;
}

// ===== 00035dc4 frag_00035dc4

/* compiler fragment; callers:  */

void frag_00035dc4(uint *param_1,short *param_2,uint param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar2 = DAT_00035e40;
  iVar1 = DAT_00035e3c;
  if (0x7fffffff < param_3) {
    do {
      uVar3 = *param_1;
      *param_2 = (ushort)*(byte *)(iVar1 + (uVar3 & 0xff)) +
                 (ushort)*(byte *)(iVar2 + ((uVar3 & 0xffff) >> 8)) * 0x20 +
                 (ushort)*(byte *)(iVar1 + ((uVar3 & 0xffffff) >> 0x10)) * 0x800;
      param_2 = (short *)((int)param_2 + param_4);
      param_3 = param_3 - 1;
      param_1 = param_1 + 1;
    } while (param_3 != 0);
    return;
  }
  if ((int)param_3 < 2) {
    param_3 = 1;
  }
  iVar4 = 1;
  do {
    uVar3 = *param_1;
    *param_2 = (ushort)*(byte *)(iVar1 + (uVar3 & 0xff)) +
               (ushort)*(byte *)(iVar2 + ((uVar3 & 0xffff) >> 8)) * 0x20 +
               (ushort)*(byte *)(iVar1 + ((uVar3 & 0xffffff) >> 0x10)) * 0x800;
    iVar4 = iVar4 + 1;
    param_2 = (short *)((int)param_2 + param_4);
    param_1 = param_1 + 1;
  } while (iVar4 <= (int)param_3);
  return;
}

// ===== 00035e44 GUI_MEMDEV__XorPixel

/* exact 1.00 from 0x0802efc4 */

void GUI_MEMDEV__XorPixel(undefined4 param_1,int param_2,int param_3)

{
  int *piVar1;
  uint uVar2;
  uint *puVar3;
  int *local_20;
  int local_1c;
  int local_18 [2];
  
  piVar1 = DAT_00035ec0;
  local_20 = (int *)GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00035ec0 + 0x98));
  local_18[0] = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar3 = (uint *)((param_3 - *(short *)(local_18[0] + 6)) * *(int *)(local_18[0] + 0xc) +
                    local_18[0] + 0x18 + param_2 * 4 + *(short *)(local_18[0] + 4) * -4);
  GUI_ALLOC_UnlockH(local_18);
  uVar2 = (**(code **)(*(int *)(*local_20 + 0x10) + 8))();
  *puVar3 = uVar2 ^ *puVar3;
  if (local_20[5] != 0) {
    local_1c = GUI_ALLOC_LockH();
    (*(code *)**(undefined4 **)(local_1c + 8))(local_1c,param_2,param_3);
    GUI_ALLOC_UnlockH(&local_1c);
  }
  GUI_ALLOC_UnlockH(&local_20);
  return;
}

// ===== 00035ec4 GUI_MEMDEV__SetPixel16

/* exact 1.00 from 0x0802f044 */

void GUI_MEMDEV__SetPixel16(int param_1,int param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  ushort *puVar3;
  int local_20;
  int local_1c;
  int local_18;
  
  piVar1 = DAT_00035f3c;
  local_20 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00035f3c + 0x98));
  local_18 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar3 = (ushort *)
           ((param_3 - *(short *)(local_18 + 6)) * *(int *)(local_18 + 0xc) + local_18 + 0x18 +
            param_2 * 2 + *(short *)(local_18 + 4) * -2);
  GUI_ALLOC_UnlockH(&local_18);
  uVar2 = (**(code **)(*(int *)(param_1 + 0x10) + 8))();
  *puVar3 = uVar2 ^ *puVar3;
  if (*(int *)(local_20 + 0x14) != 0) {
    local_1c = GUI_ALLOC_LockH();
    (*(code *)**(undefined4 **)(local_1c + 8))(local_1c,param_2,param_3);
    GUI_ALLOC_UnlockH(&local_1c);
  }
  GUI_ALLOC_UnlockH(&local_20);
  return;
}

// ===== 00035f40 GUI_MEMDEV__SetUsage

/* exact 1.00 from 0x0802f0c0 */

void GUI_MEMDEV__SetUsage(short *param_1,int param_2,int param_3,int param_4)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  byte *pbVar6;
  byte *pbVar7;
  
  uVar4 = param_2 - *param_1;
  if ((int)param_1[2] <= (int)uVar4) {
    return;
  }
  pbVar6 = (byte *)((int)param_1 +
                   ((int)uVar4 >> 3) + (param_3 - param_1[1]) * *(int *)(param_1 + 8) + 0x14);
  uVar5 = (uVar4 + param_4) - 1;
  iVar3 = ((int)uVar5 >> 3) - ((int)uVar4 >> 3);
  bVar2 = (byte)(0xff << (7 - (uVar5 & 7) & 0xff));
  bVar1 = (byte)(0xff >> (uVar4 & 7));
  if (iVar3 == 0) {
    bVar2 = *pbVar6 | bVar1 & bVar2;
  }
  else {
    iVar3 = iVar3 + -1;
    pbVar7 = pbVar6 + 1;
    *pbVar6 = bVar1 | *pbVar6;
    if (0 < iVar3) {
      __rt_memset(pbVar7,iVar3,0xff);
      pbVar7 = pbVar7 + iVar3;
    }
    bVar2 = *pbVar7 | bVar2;
    pbVar6 = pbVar7;
  }
  *pbVar6 = bVar2;
  return;
}

// ===== 00035fb8 GUI__DrawBitmap4bpp

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* exact 1.00 from 0x0802f138 */

void GUI__DrawBitmap4bpp(int param_1,int param_2,int param_3,int param_4,int param_5,byte *param_6)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  if (param_4 < 1) {
    return;
  }
  do {
    iVar5 = 0;
    iVar3 = param_2 + iVar6;
    pbVar2 = param_6;
    for (iVar4 = param_3; 1 < iVar4; iVar4 = iVar4 + -2) {
      bVar1 = *pbVar2;
      GUI_MEMDEV__DrawHLine(iVar5 + param_1,iVar3,bVar1 >> 4);
      GUI_MEMDEV__DrawHLine(iVar5 + param_1 + 1,iVar3,bVar1 & 0xf);
      iVar5 = iVar5 + 2;
      pbVar2 = pbVar2 + 1;
    }
    if (iVar4 != 0) {
      GUI_MEMDEV__DrawHLine(iVar5 + param_1,iVar3,*pbVar2 >> 4);
    }
    iVar6 = iVar6 + 1;
    param_6 = param_6 + param_5;
  } while (iVar6 < param_4);
  return;
}

// ===== 00036118 GUI__WrapGetNumChars

/* exact 1.00 from 0x0802f310 */

int GUI__WrapGetNumChars(undefined4 param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  undefined4 uStack_30;
  int iStack_2c;
  int *piStack_28;
  
  iVar6 = 0;
  iVar4 = 0;
  iVar5 = 0;
  iVar7 = 0;
  uStack_30 = param_1;
  iStack_2c = param_2;
  piStack_28 = param_3;
  uVar8 = GUI_UC__GetCharCodeInc(&uStack_30);
  do {
    iVar3 = (int)uVar8;
    do {
      iVar2 = (int)uVar8;
      iVar1 = (int)((ulonglong)uVar8 >> 0x20);
      if (iVar2 != 0) {
        iVar1 = iVar2;
      }
      if (iVar2 == 0 || iVar2 == 10) {
        iVar5 = iVar4;
LAB_0003615e:
        if (iVar5 == 0) {
          iVar5 = iVar4;
        }
        if (param_3 != (int *)0x0) {
          *param_3 = iVar6 - iVar7;
        }
        return iVar5;
      }
      if (iVar2 == 0x20) {
        iVar5 = iVar4;
      }
      else if (iVar3 == 0x20) {
        iVar3 = 0;
        iVar5 = iVar4;
      }
      iVar7 = GUI_UC_CalcSize(iVar2,iVar1);
      iVar6 = iVar6 + iVar7;
      if ((param_2 < iVar6) && (iVar4 != 0)) goto LAB_0003615e;
      iVar4 = iVar4 + 1;
      uVar8 = GUI_UC__GetCharCodeInc(&uStack_30);
    } while (iVar3 != 0);
  } while( true );
}

// ===== 0003618c GUI_MEMDEV__SetPixelIndex

/* exact 1.00 from 0x0802f384 */

void GUI_MEMDEV__SetPixelIndex(undefined4 param_1,int param_2,int param_3,undefined2 param_4)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int local_20;
  int local_1c;
  int local_18;
  
  piVar3 = DAT_000361fc;
  local_20 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_000361fc + 0x98));
  local_18 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar3 + 0x98));
  sVar1 = *(short *)(local_18 + 6);
  iVar5 = *(int *)(local_18 + 0xc);
  iVar4 = local_18 + 0x18;
  sVar2 = *(short *)(local_18 + 4);
  GUI_ALLOC_UnlockH(&local_18);
  *(undefined2 *)((param_3 - sVar1) * iVar5 + iVar4 + param_2 * 2 + sVar2 * -2) = param_4;
  if (*(int *)(local_20 + 0x14) != 0) {
    local_1c = GUI_ALLOC_LockH();
    (*(code *)**(undefined4 **)(local_1c + 8))(local_1c,param_2,param_3);
    GUI_ALLOC_UnlockH(&local_1c);
  }
  GUI_ALLOC_UnlockH(&local_20);
  return;
}

// ===== 00036200 GUI_MEMDEV__SetPixelIndex_body

/* exact 1.00 from 0x0802f3f8 */

void GUI_MEMDEV__SetPixelIndex_body(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int local_20;
  int local_1c;
  int local_18;
  
  piVar3 = DAT_00036270;
  local_20 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00036270 + 0x98));
  local_18 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar3 + 0x98));
  sVar1 = *(short *)(local_18 + 6);
  iVar5 = *(int *)(local_18 + 0xc);
  iVar4 = local_18 + 0x18;
  sVar2 = *(short *)(local_18 + 4);
  GUI_ALLOC_UnlockH(&local_18);
  *(undefined4 *)((param_3 - sVar1) * iVar5 + iVar4 + param_2 * 4 + sVar2 * -4) = param_4;
  if (*(int *)(local_20 + 0x14) != 0) {
    local_1c = GUI_ALLOC_LockH();
    (*(code *)**(undefined4 **)(local_1c + 8))(local_1c,param_2,param_3);
    GUI_ALLOC_UnlockH(&local_1c);
  }
  GUI_ALLOC_UnlockH(&local_20);
  return;
}

// ===== 00036274 GUI_TIMER_Exec

/* exact 1.00 from 0x0802f46c */

undefined4 GUI_TIMER_Exec(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  code *pcVar6;
  undefined4 *local_34 [2];
  int local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  uVar3 = 0;
  GUI_Lock();
  iVar1 = DAT_000362e0;
  iVar4 = *(int *)(DAT_000362e0 + 4);
  iVar2 = iVar4;
  do {
    if (iVar2 == 0) goto LAB_000362d4;
    iVar2 = xTaskGetTickCount();
    local_34[0] = (undefined4 *)GUI_ALLOC_LockH(*(undefined4 *)(iVar1 + 4));
    if (0 < local_34[0][5] - iVar2) {
      GUI_ALLOC_UnlockH(local_34);
      goto LAB_000362d4;
    }
    local_24 = *(undefined4 *)(iVar1 + 4);
    local_28 = local_34[0][4];
    iVar5 = local_34[0][1];
    *(int *)(iVar1 + 4) = iVar5;
    pcVar6 = (code *)*local_34[0];
    local_2c = iVar2;
    GUI_ALLOC_UnlockH(local_34);
    (*pcVar6)(&local_2c);
    if (iVar5 == 0) goto LAB_000362d4;
    iVar2 = *(int *)(iVar1 + 4);
    uVar3 = 1;
  } while (iVar2 != iVar4);
  uVar3 = 0;
LAB_000362d4:
  GUI_Unlock();
  return uVar3;
}

// ===== 00036354 GUI__FindNearestColor

/* exact 1.00 from 0x0802f54c */

int GUI__FindNearestColor(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  
  iVar1 = LCD_GetNumColors();
  iVar7 = 0;
  uVar6 = 0xffffff;
  piVar2 = (int *)LCD_GetPalette();
  if (piVar2 != (int *)0x0) {
    if (*piVar2 == param_1) {
      return 0;
    }
    iVar3 = 1;
    if (1 < iVar1) {
      iVar5 = 1;
      if (0 < iVar1 + -1) {
        do {
          if (piVar2[iVar3] == param_1) {
            return iVar3;
          }
          iVar3 = iVar3 + 1;
          iVar5 = iVar5 + 1;
        } while (iVar5 <= iVar1 + -1);
      }
    }
    iVar3 = 0;
    do {
      uVar4 = GUI__CalcColorDist(param_1,piVar2[iVar3]);
      if (uVar4 < uVar6) {
        iVar7 = iVar3;
        uVar6 = uVar4;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < iVar1);
  }
  return iVar7;
}

// ===== 000363c4 LCD_GetNumColors

/* exact 1.00 from 0x0802f5bc */

undefined4 LCD_GetNumColors(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((*(byte *)(*DAT_000363e8 + 0x11) < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,9);
  }
  return uVar2;
}

// ===== 000363ec LCD_GetPalette

/* exact 1.00 from 0x0802f5e4 */

void LCD_GetPalette(void)

{
  int iVar1;
  
  iVar1 = GUI_DEVICE__GetpDriver(*(undefined1 *)(*DAT_0003640c + 0x11));
  if (iVar1 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00036408. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x2c))(iVar1,2);
  return;
}

// ===== 00036410 GUI__CalcColorDist

/* exact 1.00 from 0x0802f608 */

int GUI__CalcColorDist(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = (param_1 & 0xff) - (param_2 & 0xff);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  uVar3 = ((param_1 & 0xffff) >> 8) - ((param_2 & 0xffff) >> 8);
  if ((int)uVar3 < 0) {
    uVar3 = -uVar3;
  }
  uVar1 = (uint)(short)((short)(param_1 >> 0x10) - (short)(param_2 >> 0x10));
  if ((int)uVar1 < 0) {
    uVar1 = -uVar1;
  }
  return (uVar1 & 0xffff) * (uVar1 & 0xffff) +
         (uVar3 & 0xffff) * (uVar3 & 0xffff) + (uVar2 & 0xffff) * (uVar2 & 0xffff);
}

// ===== 0003651c GUIPROP_GetCharDistX

/* fuzzy 0.95 from 0x0802f710 */

int GUIPROP_GetCharDistX(uint param_1,int *param_2)

{
  ushort uVar1;
  int iVar2;
  ushort *puVar3;
  bool bVar4;
  bool bVar5;
  
  puVar3 = *(ushort **)(*(int *)(*DAT_00036578 + 0x1c) + 0x1c);
  while( true ) {
    if (puVar3 == (ushort *)0x0) {
      return 0;
    }
    bVar5 = param_1 <= *puVar3;
    bVar4 = *puVar3 == param_1;
    if (!bVar5 || bVar4) {
      bVar5 = puVar3[1] <= param_1;
      bVar4 = param_1 == puVar3[1];
    }
    if (!bVar5 || bVar4) break;
    puVar3 = *(ushort **)(puVar3 + 4);
  }
  if (puVar3 == (ushort *)0x0) {
    return 0;
  }
  uVar1 = (ushort)*(byte *)(*(int *)(*DAT_00036578 + 0x1c) + 0x1a);
  iVar2 = (int)(short)(ushort)*(byte *)(*(int *)(puVar3 + 2) + (param_1 - *puVar3) * 8 + 1) *
          (int)(short)uVar1;
  if (param_2 == (int *)0x0) {
    return iVar2;
  }
  *param_2 = (int)(short)(ushort)*(byte *)(*(int *)(puVar3 + 2) + (param_1 - *puVar3) * 8) *
             (int)(short)uVar1;
  return iVar2;
}

// ===== 0003657c GUI__ColorConvertBuffer

/* exact 1.00 from 0x0802f770 */

int GUI__ColorConvertBuffer(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int unaff_r6;
  
  piVar1 = DAT_000365d4;
  if (param_1 != (int *)0x0) {
    unaff_r6 = param_1[2];
  }
  if (param_1 == (int *)0x0 || unaff_r6 == 0) {
    return 0;
  }
  if (DAT_000365d4[1] == 0) {
    return 0;
  }
  iVar3 = *param_1;
  if (0x100 < iVar3) {
    return 0;
  }
  if (*DAT_000365d4 < iVar3) {
    iVar3 = *DAT_000365d4;
  }
  iVar4 = 0;
  if (0 < iVar3) {
    do {
      uVar2 = LCD__SetColorIndex(*(undefined4 *)(unaff_r6 + iVar4 * 4));
      *(undefined4 *)(piVar1[1] + iVar4 * 4) = uVar2;
      iVar4 = iVar4 + 1;
    } while (iVar4 < iVar3);
  }
  return piVar1[1];
}

// ===== 000365d8 GUI__CopyStride

/* exact 1.00 from 0x0802f7cc */

void GUI__CopyStride(undefined4 *param_1,undefined4 *param_2,uint param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  bool bVar5;
  
  if (0x7fffffff < param_3) {
    do {
      *param_2 = *param_1;
      param_1 = (undefined4 *)((int)param_1 + param_4);
      param_3 = param_3 - 1;
      param_2 = param_2 + 1;
    } while (param_3 != 0);
    return;
  }
  if ((int)param_3 < 2) {
    param_3 = 1;
  }
  bVar5 = (param_3 & 1) != 0;
  puVar4 = param_2 + -1;
  if (bVar5) {
    *param_2 = *param_1;
    puVar4 = param_2;
  }
  uVar1 = (uint)bVar5;
  iVar2 = (int)param_3 >> 1;
  if (iVar2 == 0) {
    return;
  }
  do {
    puVar4[1] = *(undefined4 *)((int)param_1 + param_4 * uVar1);
    iVar3 = uVar1 + 1;
    uVar1 = uVar1 + 2;
    puVar4 = puVar4 + 2;
    *puVar4 = *(undefined4 *)((int)param_1 + param_4 * iVar3);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

// ===== 00036634 LCD_GetBitsPerPixel

/* exact 1.00 from 0x0802f828 */

int LCD_GetBitsPerPixel(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = LCD_GetNumColors();
  if (uVar1 == 0x100) {
    iVar2 = 8;
  }
  else if (uVar1 < 0x80) {
    if (uVar1 < 0x40) {
      if (uVar1 < 0x20) {
        if (uVar1 < 0x10) {
          if (uVar1 < 8) {
            if (uVar1 < 4) {
              if (uVar1 < 2) {
                iVar2 = 0;
              }
              else {
                iVar2 = 1;
              }
            }
            else {
              iVar2 = 2;
            }
          }
          else {
            iVar2 = 3;
          }
        }
        else {
          iVar2 = 4;
        }
      }
      else {
        iVar2 = 5;
      }
    }
    else {
      iVar2 = 6;
    }
  }
  else {
    iVar2 = 7;
  }
  return (1 << iVar2) + -1;
}

// ===== 000366d8 GUI__DispCharsAligned

/* exact 1.00 from 0x0802f8cc */

void GUI__DispCharsAligned(undefined4 param_1,int param_2)

{
  ushort uVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined4 local_20;
  int iStack_1c;
  
  puVar3 = DAT_0003671c;
  piVar2 = DAT_00036718;
  uVar1 = *(ushort *)(*DAT_00036718 + 0x2a);
  local_20 = param_1;
  iStack_1c = param_2;
  if ((uVar1 & 3) == 0) {
    (**(code **)(DAT_0003671c + 4))(param_1);
  }
  while (param_2 = param_2 + -1, -1 < param_2) {
    GUI_UC__GetCharCodeInc(&local_20);
    (*(code *)**(undefined4 **)(*piVar2 + 0x1c))();
  }
  *puVar3 = 0;
  *(ushort *)(*piVar2 + 0x2a) = uVar1;
  return;
}

// ===== 00036764 GUI__GetClipRectOfWin

/* exact 1.00 from 0x0802f958 */

void GUI__GetClipRectOfWin(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int local_18;
  
  piVar1 = DAT_000367a4;
  local_18 = param_4;
  local_18 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_000367a4 + 0x48));
  iVar2 = *piVar1;
  uVar4 = *(undefined4 *)(local_18 + 8);
  uVar5 = *(undefined4 *)(local_18 + 0xc);
  uVar3 = *(undefined4 *)(iVar2 + 0xc);
  *(undefined4 *)(local_18 + 8) = *(undefined4 *)(iVar2 + 8);
  *(undefined4 *)(local_18 + 0xc) = uVar3;
  GUI_ALLOC_UnlockH(&local_18);
  WM__PaintWindow(*param_1);
  local_18 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x48));
  *(undefined4 *)(local_18 + 8) = uVar4;
  *(undefined4 *)(local_18 + 0xc) = uVar5;
  GUI_ALLOC_UnlockH(&local_18);
  return;
}

// ===== 000367e8 GUI_MEMDEV__GetPixelIndex16

/* exact 1.00 from 0x0802f9dc */

undefined2 GUI_MEMDEV__GetPixelIndex16(undefined4 param_1,int param_2,int param_3,int param_4)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int local_10;
  
  local_10 = param_4;
  local_10 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00036824 + 0x98));
  sVar1 = *(short *)(local_10 + 6);
  iVar4 = *(int *)(local_10 + 0xc);
  iVar3 = local_10 + 0x18;
  sVar2 = *(short *)(local_10 + 4);
  GUI_ALLOC_UnlockH(&local_10);
  return *(undefined2 *)((param_3 - sVar1) * iVar4 + iVar3 + param_2 * 2 + sVar2 * -2);
}

// ===== 00036828 GUI_MEMDEV__GetPixelIndex32

/* exact 1.00 from 0x0802fa1c */

undefined4 GUI_MEMDEV__GetPixelIndex32(undefined4 param_1,int param_2,int param_3,int param_4)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int local_10;
  
  local_10 = param_4;
  local_10 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_00036864 + 0x98));
  sVar1 = *(short *)(local_10 + 6);
  iVar4 = *(int *)(local_10 + 0xc);
  iVar3 = local_10 + 0x18;
  sVar2 = *(short *)(local_10 + 4);
  GUI_ALLOC_UnlockH(&local_10);
  return *(undefined4 *)((param_3 - sVar1) * iVar4 + iVar3 + param_2 * 4 + sVar2 * -4);
}

// ===== 000368a8 GUI__CopyStride2

/* exact 1.00 from 0x0802fad8 */

void GUI__CopyStride2(undefined4 *param_1,undefined4 *param_2,uint param_3,int param_4)

{
  int iVar1;
  
  if (0x7fffffff < param_3) {
    do {
      *param_2 = *param_1;
      param_2 = (undefined4 *)((int)param_2 + param_4);
      param_3 = param_3 - 1;
      param_1 = param_1 + 1;
    } while (param_3 != 0);
    return;
  }
  if ((int)param_3 < 2) {
    param_3 = 1;
  }
  iVar1 = 1;
  do {
    *param_2 = *param_1;
    iVar1 = iVar1 + 1;
    param_2 = (undefined4 *)((int)param_2 + param_4);
    param_1 = param_1 + 1;
  } while (iVar1 <= (int)param_3);
  return;
}

// ===== 000368e2 GUI__GetStringDistXEx

/* exact 1.00 from 0x0802fb12 */

int GUI__GetStringDistXEx(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  undefined4 uStack_20;
  int iStack_1c;
  
  iVar4 = 0;
  iVar3 = 0;
  uStack_20 = param_1;
  iStack_1c = param_2;
  iVar1 = GUI_UC__GetCharCodeInc(&uStack_20);
  while( true ) {
    if (iVar1 == 0) {
      return iVar3;
    }
    iVar2 = GUI_UC_CalcSize();
    iVar4 = iVar4 + iVar2;
    bVar5 = iVar3 != 0;
    iVar2 = 0;
    if (bVar5) {
      iVar2 = iVar4 - param_2;
    }
    if ((bVar5 && iVar4 != param_2) && iVar2 < 0 == (bVar5 && SBORROW4(iVar4,param_2))) break;
    if (iVar1 == 10) {
      return iVar3;
    }
    iVar3 = iVar3 + 1;
    iVar1 = GUI_UC__GetCharCodeInc(&uStack_20);
  }
  return iVar3;
}

// ===== 00036954 GUIPROP_GetCharInfo

/* fuzzy 1.00 from 0x0802fb84 */

undefined1 GUIPROP_GetCharInfo(int param_1,uint *param_2)

{
  undefined1 uVar1;
  ushort *puVar2;
  
  puVar2 = (ushort *)
           GUIPROP__FindChar2(*(undefined4 *)(*(int *)(*DAT_00036988 + 0x1c) + 0x1c),param_1);
  if (puVar2 == (ushort *)0x0) {
    return 0;
  }
  uVar1 = *(undefined1 *)(*(int *)(puVar2 + 2) + (param_1 - (uint)*puVar2) * 8 + 1);
  if (param_2 != (uint *)0x0) {
    *param_2 = (uint)*(byte *)(*(int *)(puVar2 + 2) + (param_1 - (uint)*puVar2) * 8);
  }
  return uVar1;
}

// ===== 0003698c LCD_SetBkColorIndex

/* exact 1.00 from 0x0802fbbc */

void LCD_SetBkColorIndex(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  piVar1 = DAT_000369bc;
  iVar3 = *DAT_000369bc;
  if (*(int *)(iVar3 + 0x34) == param_1) {
    return;
  }
  *(int *)(iVar3 + 0x34) = param_1;
  uVar2 = (*(code *)**(undefined4 **)
                      (*(int *)(DAT_000369c0 + (uint)*(byte *)(iVar3 + 0x11) * 4) + 0x10))();
  iVar3 = *piVar1;
  if ((*(byte *)(iVar3 + 0x10) & 4) == 0) {
    puVar4 = *(undefined4 **)(iVar3 + 0x38);
  }
  else {
    puVar4 = *(undefined4 **)(iVar3 + 0x3c);
  }
  *puVar4 = uVar2;
  return;
}

// ===== 000369c4 LCD_SetColorIndex

/* exact 1.00 from 0x0802fbf4 */

void LCD_SetColorIndex(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  piVar1 = DAT_000369f4;
  iVar3 = *DAT_000369f4;
  if (*(int *)(iVar3 + 0x30) == param_1) {
    return;
  }
  *(int *)(iVar3 + 0x30) = param_1;
  uVar2 = (*(code *)**(undefined4 **)
                      (*(int *)(DAT_000369f8 + (uint)*(byte *)(iVar3 + 0x11) * 4) + 0x10))();
  iVar3 = *piVar1;
  if ((*(byte *)(iVar3 + 0x10) & 4) == 0) {
    puVar4 = *(undefined4 **)(iVar3 + 0x3c);
  }
  else {
    puVar4 = *(undefined4 **)(iVar3 + 0x38);
  }
  *puVar4 = uVar2;
  return;
}

// ===== 00036a9c WM__ForwardTimer

/* exact 1.00 from 0x0802fd00 */

void WM__ForwardTimer(int param_1)

{
  int iVar1;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  local_c = 0;
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  iVar1 = WM_H2P();
  local_18 = 0x113;
  local_c = *(undefined4 *)(param_1 + 4);
  WM_SendMessage(*(undefined4 *)(iVar1 + 4),&local_18);
  return;
}

// ===== 00036ad0 WM_SendMessage

/* exact 1.00 from 0x0802fd34 */

void WM_SendMessage(int param_1,undefined4 param_2)

{
  if (param_1 == 0) {
    return;
  }
  GUI_Lock();
  WM__SendMessage(param_1,param_2);
  GUI_Unlock();
  return;
}

// ===== 00036ad6 WM_SendMessage_body

/* fuzzy 1.00 from 0x0802fd3a */

void WM_SendMessage_body(undefined4 param_1,undefined4 param_2)

{
  GUI_Lock();
  WM__SendMessage(param_1,param_2);
  GUI_Unlock();
  return;
}

// ===== 00036af0 GUI__GetMemdevRect

void GUI__GetMemdevRect(int param_1,undefined2 *param_2,undefined4 param_3,int param_4)

{
  int local_10;
  
  local_10 = param_4;
  local_10 = GUI_ALLOC_LockH(*(undefined4 *)(param_1 + 8));
  *param_2 = *(undefined2 *)(local_10 + 4);
  param_2[1] = *(undefined2 *)(local_10 + 6);
  param_2[2] = *(short *)(local_10 + 4) + *(short *)(local_10 + 8) + -1;
  param_2[3] = *(short *)(local_10 + 10) + *(short *)(local_10 + 6) + -1;
  GUI_ALLOC_UnlockH(&local_10);
  return;
}

// ===== 00036b20 GUI__GetMemdevRect2

void GUI__GetMemdevRect2(int param_1,undefined2 *param_2,undefined4 param_3,int param_4)

{
  int local_10;
  
  local_10 = param_4;
  local_10 = GUI_ALLOC_LockH(*(undefined4 *)(param_1 + 8));
  *param_2 = *(undefined2 *)(local_10 + 4);
  param_2[1] = *(undefined2 *)(local_10 + 6);
  param_2[2] = *(short *)(local_10 + 4) + *(short *)(local_10 + 8) + -1;
  param_2[3] = *(short *)(local_10 + 10) + *(short *)(local_10 + 6) + -1;
  GUI_ALLOC_UnlockH(&local_10);
  return;
}

// ===== 00036c00 GUI__DrawCharAA_thunk

void GUI__DrawCharAA_thunk(void)

{
  GUI__DrawCharAA();
  return;
}

// ===== 00036c58 GUI__ReleaseResources

/* exact 1.00 from 0x0802fe08 */

void GUI__ReleaseResources(void)

{
  int iVar1;
  
  iVar1 = DAT_00036c7c;
  GUI_DEVICE_LinkFree(*(undefined4 *)(DAT_00036c7c + 8));
  GUI_DEVICE_LinkFree(*(undefined4 *)(iVar1 + 0xc));
  GUI_DEVICE_LinkFree(*(undefined4 *)(iVar1 + 0x10));
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(undefined4 *)(iVar1 + 0xc) = 0;
  *(undefined4 *)(iVar1 + 8) = 0;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  return;
}

// ===== 00036d38 GUI__ReleaseResources

void GUI__ReleaseResources(void)

{
  int iVar1;
  
  iVar1 = DAT_00036d58;
  if (*(int *)(DAT_00036d58 + 0x24) != 0) {
    GUI_DEVICE__Update();
  }
  GUI_ALLOC_UnlockH(iVar1 + 0x10);
  GUI_ALLOC_Free(*(undefined4 *)(iVar1 + 0xc));
  return;
}

// ===== 00036e10 LCD_GetPaletteEntry

/* exact 1.00 from 0x0802ff64 */

undefined4 LCD_GetPaletteEntry(uint param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar1 = LCD_GetNumColors();
  iVar2 = LCD_GetPalette();
  if (uVar1 <= param_1) {
    return 0;
  }
  uVar3 = 0;
  if (iVar2 != 0) {
    uVar3 = *(undefined4 *)(iVar2 + param_1 * 4);
  }
  return uVar3;
}

// ===== 00036e30 GUI__TickFrag

void GUI__TickFrag(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_00036e4c;
  if (DAT_00036e4c[9] != 0) {
    GUI_DEVICE__Update();
  }
  puVar1[1] = *puVar1;
  puVar1[2] = puVar1[2] + 1;
  return;
}

// ===== 00036f54 GUI__FreeLink1

/* exact 1.00 from 0x080300b8 */

void GUI__FreeLink1(void)

{
  int iVar1;
  
  iVar1 = DAT_00036f64;
  GUI_DEVICE_LinkFree(*(undefined4 *)(DAT_00036f64 + 4));
  *(undefined4 *)(iVar1 + 4) = 0;
  return;
}

// ===== 00036f68 GUI__FreeLink2

/* exact 1.00 from 0x080300cc */

void GUI__FreeLink2(void)

{
  int iVar1;
  
  iVar1 = DAT_00036f78;
  GUI_DEVICE_LinkFree(*(undefined4 *)(DAT_00036f78 + 0x10));
  *(undefined4 *)(iVar1 + 0x10) = 0;
  return;
}

// ===== 00036fd0 GUIPROP__HasChar

/* exact 1.00 from 0x08030140 */

bool GUIPROP__HasChar(int param_1)

{
  int iVar1;
  
  iVar1 = GUIPROP__FindChar2(*(undefined4 *)(param_1 + 0x1c));
  return iVar1 != 0;
}

// ===== 00037064 GUI_MEMDEV__DrawBitmap16_thunk

/* exact 1.00 from 0x080301ec */

void GUI_MEMDEV__DrawBitmap16_thunk(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
  GUI_MEMDEV__DrawBitmap16();
                    /* WARNING: Could not recover jumptable at 0x0003706c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ===== 0003706e frag_0003706e

/* compiler fragment; callers:  */

void frag_0003706e(void)

{
  GUI_MEMDEV__DrawBitLine();
  return;
}

