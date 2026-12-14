/*
 * generated/third_party/emwin/wm_core.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08019a48 .. 0x08019e14
 */
#include "ghidra_types.h"

// ===== 08019a48 WM_H2P

/* emWin window handle to pointer */

int WM_H2P(int param_1)

{
  if (param_1 == 0) {
    return 0;
  }
  return *(int *)(*(int *)(DAT_08019a60 + 0x34) + param_1 * 8 + 4) + 8;
}

// ===== 08019a64 WM__SendMessage

/* emWin window message dispatch */

void WM__SendMessage(undefined4 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  code *pcVar3;
  
  piVar1 = DAT_08019a9c;
  if (0x13 < *DAT_08019a9c) {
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

// ===== 08019aa0 WM_DeleteWindowTimers

/* emWin */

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

// ===== 08019b1a WM_NotifyParent

/* emWin, message 0x26 */

void WM_NotifyParent(undefined4 param_1,undefined4 param_2)

{
  undefined4 local_18 [3];
  undefined4 local_c;
  
  local_18[0] = 0x26;
  local_c = param_2;
  WM_SendToParent(param_1,local_18);
  return;
}

// ===== 08019b2e WM_DeleteChildren

/* emWin */

void WM_DeleteChildren(int param_1)

{
  do {
    WM_DeleteWindow(*(undefined4 *)(param_1 + 0x1c));
  } while (*(int *)(param_1 + 0x1c) != 0);
  return;
}

// ===== 08019b40 WM__InvalidateRectEx

/* emWin */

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

// ===== 08019b46 WM__InvalidateRectEx_body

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

// ===== 08019c1c GUI_ALLOC_Free

/* emWin */

void GUI_ALLOC_Free(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (param_1 == 0) {
    return;
  }
  GUI_Lock();
  iVar1 = DAT_08019c68;
  if (*(char *)(*(int *)(DAT_08019c68 + 0x34) + param_1 * 8) == '\x01') {
    iVar2 = param_1 * 8 + 4;
    GUI_ALLOC__FreeBlock(*(undefined4 *)(*(int *)(*(int *)(DAT_08019c68 + 0x34) + iVar2) + 4));
    *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + 1;
    *(undefined4 *)(*(int *)(iVar1 + 0x34) + iVar2) = *(undefined4 *)(iVar1 + 0x24);
    *(undefined1 *)(*(int *)(iVar1 + 0x34) + param_1 * 8) = 0;
    *(int *)(iVar1 + 0x24) = param_1;
  }
  GUI_Unlock();
  return;
}

// ===== 08019c22 GUI_ALLOC_Free_body

void GUI_ALLOC_Free_body(int param_1)

{
  int iVar1;
  int iVar2;
  
  GUI_Lock();
  iVar1 = DAT_08019c68;
  if (*(char *)(*(int *)(DAT_08019c68 + 0x34) + param_1 * 8) == '\x01') {
    iVar2 = param_1 * 8 + 4;
    GUI_ALLOC__FreeBlock(*(undefined4 *)(*(int *)(*(int *)(DAT_08019c68 + 0x34) + iVar2) + 4));
    *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + 1;
    *(undefined4 *)(*(int *)(iVar1 + 0x34) + iVar2) = *(undefined4 *)(iVar1 + 0x24);
    *(undefined1 *)(*(int *)(iVar1 + 0x34) + param_1 * 8) = 0;
    *(int *)(iVar1 + 0x24) = param_1;
  }
  GUI_Unlock();
  return;
}

// ===== 08019c6c WM_SelectWindow

/* emWin */

undefined4 WM_SelectWindow(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  undefined4 uVar6;
  
  GUI_Lock();
  piVar1 = DAT_08019ce0;
  uVar6 = *(undefined4 *)(*DAT_08019ce0 + 0x48);
  if (param_1 == 0) {
    param_1 = *(int *)(DAT_08019ce4 + 0x10);
  }
  *(int *)(*DAT_08019ce0 + 0x48) = param_1;
  iVar4 = param_1;
  do {
    iVar2 = iVar4;
    iVar3 = WM_H2P();
    iVar4 = *(int *)(iVar3 + 0x18);
  } while (*(int *)(iVar3 + 0x18) != 0);
  iVar4 = 0;
  do {
    if (*(int *)(DAT_08019ce8 + iVar4 * 4) == iVar2) {
LAB_08019cac:
      if (-1 < iVar4) {
        GUI_SelectLayer();
      }
      break;
    }
    if (*(int *)(DAT_08019ce8 + iVar4 * 4 + 4) == iVar2) {
      iVar4 = iVar4 + 1;
      goto LAB_08019cac;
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

// ===== 08019cf8 Filter_Get

int Filter_Get(int *param_1)

{
  return *param_1 >> (uint)*(byte *)(param_1 + 3);
}

// ===== 08019d04 Filter_Update

void Filter_Update(int *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = Filter_Get();
  uVar2 = param_2 - iVar1;
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  iVar1 = param_2 << (sbyte)param_1[3];
  if ((uint)param_1[1] < uVar2) {
    param_2 = iVar1;
  }
  else {
    param_2 = param_2 + (*param_1 - (*param_1 >> (sbyte)param_1[3]));
  }
  param_1[2] = iVar1;
  *param_1 = param_2;
  return;
}

// ===== 08019d34 Filter_Reset

void Filter_Reset(undefined4 *param_1)

{
  *param_1 = param_1[2];
  return;
}

// ===== 08019d40 Channels_SnapshotForUi

/* copy channel table under vTaskSuspendAll */

void Channels_SnapshotForUi(void)

{
  char cVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  undefined4 in_r3;
  
  vTaskSuspendAll();
  for (uVar3 = 0; piVar2 = DAT_08019da0, iVar4 = DAT_08019d9c, uVar3 < 0x3c0; uVar3 = uVar3 + 1) {
    iVar4 = DAT_08019d9c + uVar3;
    cVar1 = *(char *)(DAT_08019d98 + uVar3);
    if (*(char *)(iVar4 + 0x230) != cVar1) {
      *(char *)(iVar4 + 0x5f0) = *(char *)(iVar4 + 0x230);
    }
    *(char *)(iVar4 + 0x230) = cVar1;
  }
  if ((*(int *)(DAT_08019d9c + 0x1c) + 0x32U) / 100 != (*DAT_08019da0 + 0x32U) / 100) {
    *(int *)(DAT_08019d9c + 0x20) = *(int *)(DAT_08019d9c + 0x1c);
    *(int *)(iVar4 + 0x1c) = *piVar2;
  }
  xTaskResumeAll(in_r3);
  return;
}

// ===== 08019da4 WM_TimerRestartLocked

void WM_TimerRestartLocked(undefined4 param_1,undefined4 param_2)

{
  GUI_Lock();
  WM__SendMessageToCallback(param_1,param_2);
  GUI_Unlock();
  return;
}

// ===== 08019dbe Rect_ToClient

void Rect_ToClient(short *param_1,undefined2 *param_2)

{
  param_2[1] = 0;
  *param_2 = 0;
  param_2[2] = param_1[2] - *param_1;
  param_2[3] = param_1[3] - param_1[1];
  return;
}

// ===== 08019de2 rcc_frag_nop

void rcc_frag_nop(void)

{
  return;
}

// ===== 08019dea RCC_ADCCLKConfig

/* stm32f10x_rcc.c line 770 */

void RCC_ADCCLKConfig(uint param_1)

{
  undefined8 uVar1;
  
  if ((param_1 != 0 && param_1 != 0x4000) && (param_1 != 0x8000 && param_1 != 0xc000)) {
    rcc_assert(param_1,0x302);
  }
  uVar1 = rcc_frag_nop();
  *(uint *)uVar1 = (uint)((ulonglong)uVar1 >> 0x20) & 0xffff3fff | param_1;
  return;
}

