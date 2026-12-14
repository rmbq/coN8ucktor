/*
 * generated/third_party/emwin/lcd_api.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801c030 .. 0x0801c218
 */
#include "ghidra_types.h"

// ===== 0801c030 LCD_SetColor

/* via display driver vtable */

void LCD_SetColor(void)

{
                    /* WARNING: Could not recover jumptable at 0x0801c036. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)*DAT_0801c038)();
  return;
}

// ===== 0801c03c LCD_SetBkColor

/* via display driver vtable */

void LCD_SetBkColor(void)

{
                    /* WARNING: Could not recover jumptable at 0x0801c042. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_0801c044 + 4))();
  return;
}

// ===== 0801c048 LCD_SetClipRectEx

undefined4 LCD_SetClipRectEx(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = *(undefined4 *)(*DAT_0801c064 + 0x44);
  *(undefined4 *)(*DAT_0801c064 + 0x44) = param_1;
  WM__SetClipFromWindow();
  GUI_Unlock();
  return uVar1;
}

// ===== 0801c068 GUI__IntersectRects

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

// ===== 0801c0c0 GUI__DispStringInRect

/* WARNING: Restarted to delay deadcode elimination for space: stack */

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
  piVar1 = DAT_0801c214;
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

