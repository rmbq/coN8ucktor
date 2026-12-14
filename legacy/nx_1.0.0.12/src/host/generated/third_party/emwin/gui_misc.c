/*
 * generated/third_party/emwin/gui_misc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802fa9c .. 0x0802fc98
 */
#include "ghidra_types.h"

// ===== 0802fa9c GUI__DrawBitmapAt

void GUI__DrawBitmapAt(void)

{
  undefined1 *puVar1;
  undefined4 in_stack_00000000;
  
  puVar1 = DAT_0802facc;
  *DAT_0802facc = 0;
  *(undefined4 *)(puVar1 + 4) = in_stack_00000000;
  *(undefined4 *)(puVar1 + 8) = DAT_0802fad0;
  LCD__DrawBitmapToDev();
  return;
}

// ===== 0802fad8 GUI__CopyStride2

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

// ===== 0802fb12 GUI__GetStringDistXEx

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

// ===== 0802fb84 GUIPROP_GetCharInfo

undefined1 GUIPROP_GetCharInfo(int param_1,uint *param_2)

{
  undefined1 uVar1;
  ushort *puVar2;
  
  puVar2 = (ushort *)
           GUIPROP__FindChar2(*(undefined4 *)(*(int *)(*DAT_0802fbb8 + 0x1c) + 0x1c),param_1);
  if (puVar2 == (ushort *)0x0) {
    return 0;
  }
  uVar1 = *(undefined1 *)(*(int *)(puVar2 + 2) + (param_1 - (uint)*puVar2) * 8 + 1);
  if (param_2 != (uint *)0x0) {
    *param_2 = (uint)*(byte *)(*(int *)(puVar2 + 2) + (param_1 - (uint)*puVar2) * 8);
  }
  return uVar1;
}

// ===== 0802fbbc LCD_SetBkColorIndex

/* emWin */

void LCD_SetBkColorIndex(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  piVar1 = DAT_0802fbec;
  iVar3 = *DAT_0802fbec;
  if (*(int *)(iVar3 + 0x34) == param_1) {
    return;
  }
  *(int *)(iVar3 + 0x34) = param_1;
  uVar2 = (*(code *)**(undefined4 **)
                      (*(int *)(DAT_0802fbf0 + (uint)*(byte *)(iVar3 + 0x11) * 4) + 0x10))();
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

// ===== 0802fbf4 LCD_SetColorIndex

/* emWin */

void LCD_SetColorIndex(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  piVar1 = DAT_0802fc24;
  iVar3 = *DAT_0802fc24;
  if (*(int *)(iVar3 + 0x30) == param_1) {
    return;
  }
  *(int *)(iVar3 + 0x30) = param_1;
  uVar2 = (*(code *)**(undefined4 **)
                      (*(int *)(DAT_0802fc28 + (uint)*(byte *)(iVar3 + 0x11) * 4) + 0x10))();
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

