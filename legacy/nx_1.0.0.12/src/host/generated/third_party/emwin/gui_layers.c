/*
 * generated/third_party/emwin/gui_layers.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802386c .. 0x08023ea0
 */
#include "ghidra_types.h"

// ===== 0802386c GUI_ALLOC__Coalesce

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
  
  piVar1 = DAT_08023938;
  piVar7 = (int *)DAT_08023938[0xe];
  piVar10 = (int *)((int)piVar7 + DAT_08023938[3] + -1);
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

// ===== 0802393c LCD_GetNumLayers

/* emWin */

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

// ===== 08023958 LCD_GetDevCap8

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

// ===== 08023976 LCD_GetDevCap9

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

// ===== 08023994 LCD_SetDevProp16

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

// ===== 080239c0 WM_OnKey

/* send WM_KEY to the focused window */

bool WM_OnKey(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_28 [3];
  undefined4 *local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  GUI_Lock();
  iVar1 = *(int *)(DAT_080239f8 + *DAT_080239fc * 4);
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

// ===== 08023a00 LCD_GetXSizeEx

/* emWin */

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

// ===== 08023a1e LCD_GetYSizeEx

/* emWin */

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

// ===== 08023a3c LCD_GetVXSizeEx

/* emWin */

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

// ===== 08023a5a LCD_GetVYSizeEx

/* emWin */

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

// ===== 08023a78 GUI_GetOrg

/* emWin */

void GUI_GetOrg(int *param_1,int *param_2)

{
  GUI_Lock();
  *param_1 = (int)*DAT_08023a9c;
  *param_2 = (int)*DAT_08023aa0;
  GUI_Unlock();
  return;
}

// ===== 08023aa4 GUI_DEVICE__GetMemdev

undefined4
GUI_DEVICE__GetMemdev(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  GUI_Lock();
  piVar2 = *(int **)(DAT_08023b30 + (uint)*(byte *)(*DAT_08023b2c + 0x11) * 4);
  do {
    if (*(int *)piVar2[3] == 4) {
      if (piVar2 != (int *)0x0) goto LAB_08023aea;
      break;
    }
    piVar2 = (int *)*piVar2;
  } while (piVar2 != (int *)0x0);
  piVar2 = (int *)GUI_DEVICE__GetpDriver((uint)*(byte *)(*DAT_08023b2c + 0x11));
  if (piVar2 == (int *)0x0) {
    return 0;
  }
LAB_08023aea:
  iVar1 = (**(code **)(piVar2[3] + 0x2c))(piVar2,1);
  if (iVar1 != 0) {
    (**(code **)(piVar2[4] + 8))();
    uVar3 = GUI_MEMDEV_CreateEx(param_1,param_2,param_3,param_4);
  }
  GUI_Unlock();
  return uVar3;
}

// ===== 08023b38 GUI_MEMDEV_GetXSize

/* emWin */

int GUI_MEMDEV_GetXSize(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int local_10;
  
  iVar1 = 0;
  local_10 = param_4;
  GUI_Lock();
  if (param_1 == 0) {
    param_1 = *(int *)(*DAT_08023b68 + 0x98);
    if (param_1 == 0) goto LAB_08023b60;
  }
  local_10 = GUI_ALLOC_LockH(param_1);
  iVar1 = (int)*(short *)(local_10 + 10);
  GUI_ALLOC_UnlockH(&local_10);
LAB_08023b60:
  GUI_Unlock();
  return iVar1;
}

// ===== 08023b6c GUI_MEMDEV_ReduceYSize

/* emWin */

void GUI_MEMDEV_ReduceYSize(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int iStack_10;
  
  if (param_1 == 0) {
    param_1 = *(int *)(*DAT_08023ba8 + 0x98);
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

// ===== 08023bac GUI_MEMDEV_SetOrg

/* emWin */

void GUI_MEMDEV_SetOrg(int param_1,undefined2 param_2,undefined2 param_3)

{
  short sVar1;
  short sVar2;
  int iStack_18;
  undefined2 *puStack_14;
  
  if ((param_1 == 0) && (param_1 = *(int *)(*DAT_08023c18 + 0x98), param_1 == 0)) {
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

// ===== 08023c1c GUI_MEMDEV_Clear

/* emWin */

void GUI_MEMDEV_Clear(int param_1)

{
  int iVar1;
  int iStack_10;
  int iStack_c;
  
  if ((param_1 == 0) && (param_1 = *(int *)(*DAT_08023c68 + 0x98), param_1 == 0)) {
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

// ===== 08023c6c GUI_MEMDEV_CopyToLCD

/* emWin */

void GUI_MEMDEV_CopyToLCD(undefined4 param_1)

{
  GUI_MEMDEV_CopyToLCDAt(param_1,DAT_08023c74,DAT_08023c74);
  return;
}

// ===== 08023c78 WM__PaintWindowAndOverlays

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
  iVar2 = DAT_08023dac;
  piVar1 = DAT_08023da8;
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
            pcVar4 = DAT_08023db0;
          }
          else {
            pcVar4 = DAT_08023db4;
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

// ===== 08023db8 WM__GetFirstSibling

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

// ===== 08023dcc GUI_ALLOC__CalcHandleCount

undefined4 GUI_ALLOC__CalcHandleCount(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = DAT_08023e98;
  if (*(int *)(DAT_08023e98 + 0x2c) == 0) {
    iVar5 = *(uint *)(DAT_08023e9c + 4) / (*(int *)(DAT_08023e9c + 8) + 8U) + 2;
  }
  else {
    iVar5 = *(uint *)(DAT_08023e98 + 0x10) + (*(uint *)(DAT_08023e98 + 0x10) >> 3) + 4;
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

