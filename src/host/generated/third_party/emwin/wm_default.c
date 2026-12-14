/*
 * generated/third_party/emwin/wm_default.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x080113e4 .. 0x0801155c
 */
#include "ghidra_types.h"

// ===== 080113e4 WM_DefaultProc

/* emWin */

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
        goto LAB_08011412;
      }
      if (iVar2 == 0x28) {
        WM_InvalidateRect(iVar1,0);
        return;
      }
    }
    iVar1 = 0;
  }
LAB_08011412:
  param_1[3] = iVar1;
  return;
}

// ===== 0801142a WM_CreateWindow

/* emWin (x, y, w, h, flags, callback, extra) */

void WM_CreateWindow(void)

{
  WM_CreateWindowAsChild();
  return;
}

// ===== 08011444 WM_CreateTimer

/* emWin (window, id, period, mode) */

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
    iVar2 = GUI_TIMER_Create(DAT_080114a0,iVar2 + param_3,iVar1,1);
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

// ===== 080114a4 WM_SetFocus

/* emWin (WM_SET_FOCUS=0x1E, WM_NOTIFY_CHILD_HAS_FOCUS=0x20) */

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
  piVar1 = DAT_08011558;
  iVar3 = DAT_08011554;
  if ((param_1 == 0) || (iVar2 = *(int *)(DAT_08011554 + *DAT_08011558 * 4), iVar2 == param_1)) {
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

