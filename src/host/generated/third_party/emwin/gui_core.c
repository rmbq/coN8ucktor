/*
 * generated/third_party/emwin/gui_core.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08013d08 .. 0x08013f2c
 */
#include "ghidra_types.h"

// ===== 08013d08 GUI_Lock

/* emWin GUI_LOCK() */

void GUI_Lock(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  piVar1 = DAT_08013db0;
  if (DAT_08013db0[3] != 0) {
    iVar2 = GUI_X_GetTaskId();
    if (iVar2 == piVar1[1]) goto LAB_08013d24;
  }
  GUI_X_Lock();
  iVar2 = GUI_X_GetTaskId();
  piVar1[1] = iVar2;
LAB_08013d24:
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
      if (iVar5 == iVar3) goto LAB_08013d5c;
      if (iVar5 == 0) {
        *(int *)(piVar1[4] + iVar2 * 0xb0) = iVar3;
        goto LAB_08013d5c;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < piVar1[2]);
  }
  iVar2 = 0;
LAB_08013d5c:
  if (iVar2 == *piVar1) {
    return;
  }
  if (-1 < *piVar1) {
    uVar4 = GUI_DEVICE__ExecAll();
    iVar3 = piVar1[4];
    *(undefined4 *)(iVar3 + *piVar1 * 0xb0 + 0xac) = uVar4;
    iVar3 = iVar3 + iVar2 * 0xb0;
    *DAT_08013db4 = iVar3 + 4;
    GUI_DEVICE_Delete(*(undefined4 *)(iVar3 + 0xac));
  }
  *piVar1 = iVar2;
  return;
}

// ===== 08013db8 GUI_ALLOC_LockH

/* emWin handle lock */

int GUI_ALLOC_LockH(int param_1)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = DAT_08013de0;
  *(int *)(DAT_08013de0 + 0x1c) = *(int *)(DAT_08013de0 + 0x1c) + 1;
  pcVar2 = (char *)(*(int *)(iVar1 + 0x34) + param_1 * 8);
  *pcVar2 = *pcVar2 + '\x01';
  if (param_1 == 0) {
    return 0;
  }
  return *(int *)(*(int *)(iVar1 + 0x34) + param_1 * 8 + 4) + 8;
}

// ===== 08013de4 GUI_TIMER_SetPeriod

/* emWin */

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

// ===== 08013dea GUI_TIMER_SetPeriod_body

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

// ===== 08013e1c GUI_TIMER_Restart

/* emWin */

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
  iVar1 = *(int *)(DAT_08013ea4 + 4);
  if (iVar1 == param_1) {
    *(undefined4 *)(DAT_08013ea4 + 4) = *(undefined4 *)(iStack_18 + 4);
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

// ===== 08013e22 GUI_TIMER_Restart_body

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
  iVar1 = *(int *)(DAT_08013ea4 + 4);
  if (iVar1 == param_1) {
    *(undefined4 *)(DAT_08013ea4 + 4) = *(undefined4 *)(local_18 + 4);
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

// ===== 08013ea8 GUI_ALLOC_UnlockH

/* emWin handle unlock */

undefined4 GUI_ALLOC_UnlockH(int *param_1)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)(*(int *)(DAT_08013ed4 + 0x34) + *(int *)(*param_1 + -8) * 8);
  if (1 < *pbVar1) {
    if (*(int *)(DAT_08013ed4 + 0x1c) != 0) {
      *(int *)(DAT_08013ed4 + 0x1c) = *(int *)(DAT_08013ed4 + 0x1c) + -1;
    }
  }
  *pbVar1 = *pbVar1 - 1;
  *param_1 = 0;
  return 0;
}

// ===== 08013ed8 GUI_Unlock

/* emWin GUI_UNLOCK() */

void GUI_Unlock(void)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_08013ee8 + 0xc) + -1;
  *(int *)(DAT_08013ee8 + 0xc) = iVar1;
  if (iVar1 == 0) {
    return;
  }
  return;
}

// ===== 08013eec WM_GetDesktopWindow

/* emWin */

undefined4 WM_GetDesktopWindow(void)

{
  return *(undefined4 *)(DAT_08013f00 + (uint)*(byte *)(*DAT_08013efc + 0x11) * 4);
}

// ===== 08013f04 WM_GetFirstChild

/* emWin */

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

