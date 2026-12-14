/*
 * generated/third_party/emwin/gui_clip.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08020384 .. 0x080204d4
 */
#include "ghidra_types.h"

// ===== 08020384 WM__SetClipFromWindow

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
  
  puVar4 = DAT_08020450;
  iVar3 = DAT_0802044c;
  piVar1 = DAT_08020448;
  iVar5 = *DAT_08020448;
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
      iVar3 = *(int *)(DAT_0802044c + 0x28);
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

// ===== 08020454 WM_GetClientRectIfValid

void WM_GetClientRectIfValid(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  WM_GetClientRect();
  return;
}

// ===== 0802045e GUI__HandleEOLine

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

// ===== 08020478 FLASH_Unlock

void FLASH_Unlock(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08020590;
  *DAT_08020590 = DAT_08020594;
  *puVar1 = DAT_08020598;
  return;
}

// ===== 0802047a FLASH_Unlock

/* stm32f10x_flash.c (KEY1 0x45670123) */

void FLASH_Unlock(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08020590;
  *DAT_08020590 = DAT_08020594;
  *puVar1 = DAT_08020598;
  return;
}

// ===== 0802048c FLASH_Lock

void FLASH_Lock(void)

{
  *DAT_0802059c = *DAT_0802059c | 0x80;
  return;
}

// ===== 0802048e FLASH_Lock

/* stm32f10x_flash.c */

void FLASH_Lock(void)

{
  *DAT_0802059c = *DAT_0802059c | 0x80;
  return;
}

// ===== 0802049c FLASH_ErasePage

/* stm32f10x_flash.c */

void FLASH_ErasePage(uint param_1)

{
  uint *puVar1;
  undefined4 uVar2;
  int iVar3;
  char in_CY;
  
  uVar2 = flash_frag_addr();
  if (in_CY != '\0') {
    flash_assert(uVar2,0x1a7);
  }
  iVar3 = FLASH_WaitForLastOperation();
  puVar1 = DAT_0802059c;
  if (iVar3 == 4) {
    *DAT_0802059c = *DAT_0802059c | 2;
    puVar1[1] = param_1;
    FLASH_EraseStart_frag();
    *puVar1 = *puVar1 & 0x1ffd;
  }
  return;
}

