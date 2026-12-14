/*
 * generated/third_party/emwin/wm_misc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802fd00 .. 0x0802fe30
 */
#include "ghidra_types.h"

// ===== 0802fd00 WM__ForwardTimer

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

// ===== 0802fd34 WM_SendMessage

/* emWin */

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

// ===== 0802fd3a WM_SendMessage_body

void WM_SendMessage_body(undefined4 param_1,undefined4 param_2)

{
  GUI_Lock();
  WM__SendMessage(param_1,param_2);
  GUI_Unlock();
  return;
}

// ===== 0802fd54 GUI__GetMemdevRect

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

// ===== 0802fd84 GUI__GetMemdevRect2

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

// ===== 0802fe08 GUI__ReleaseResources

void GUI__ReleaseResources(void)

{
  int iVar1;
  
  iVar1 = DAT_0802fe2c;
  GUI_DEVICE_LinkFree(*(undefined4 *)(DAT_0802fe2c + 8));
  GUI_DEVICE_LinkFree(*(undefined4 *)(iVar1 + 0xc));
  GUI_DEVICE_LinkFree(*(undefined4 *)(iVar1 + 0x10));
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(undefined4 *)(iVar1 + 0xc) = 0;
  *(undefined4 *)(iVar1 + 8) = 0;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  return;
}

