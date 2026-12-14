/*
 * generated/third_party/emwin/gui_color_font.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08012460 .. 0x080124b0
 */
#include "ghidra_types.h"

// ===== 08012460 GUI_SetFont

/* emWin (returns previous font) */

undefined4 GUI_SetFont(int param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = *(undefined4 *)(*DAT_0801247c + 0x1c);
  if (param_1 != 0) {
    *(int *)(*DAT_0801247c + 0x1c) = param_1;
  }
  GUI_Unlock();
  return uVar1;
}

// ===== 08012480 GUI_SetColor

/* emWin */

void GUI_SetColor(undefined4 param_1)

{
  GUI_Lock();
  LCD_SetColor(param_1);
  GUI_Unlock();
  return;
}

// ===== 08012496 GUI_SetBkColor

/* emWin */

void GUI_SetBkColor(undefined4 param_1)

{
  GUI_Lock();
  LCD_SetBkColor(param_1);
  GUI_Unlock();
  return;
}

// ===== 080124ac GUI_DispStringInRect

/* emWin */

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

