/*
 * generated/third_party/emwin/gui_api.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x080135ea .. 0x08013d08
 */
#include "ghidra_types.h"

// ===== 080135ea GUI_GetFontSizeY

/* emWin */

undefined4 GUI_GetFontSizeY(void)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = GUI__GetFontSizeY();
  GUI_Unlock();
  return uVar1;
}

// ===== 080135fe GUI_GetStringDistX

/* emWin */

void GUI_GetStringDistX(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = GUI__GetNumChars();
  GUI__GetLineDistX(param_1,uVar1);
  return;
}

// ===== 08013612 GUI_GetBkColor

/* emWin */

undefined4 GUI_GetBkColor(void)

{
  undefined4 uVar1;
  
  GUI_Lock();
  LCD_GetBkColor();
  uVar1 = LCD_Index2Color();
  GUI_Unlock();
  return uVar1;
}

// ===== 0801362a GUI_SetClipRect

/* emWin */

undefined4 GUI_SetClipRect(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = LCD_SetClipRectEx(param_1);
  GUI_Unlock();
  return uVar1;
}

// ===== 08013688 GUI_GotoXY

/* emWin */

undefined4 GUI_GotoXY(undefined2 param_1,undefined2 param_2)

{
  int iVar1;
  
  GUI_Lock();
  iVar1 = *DAT_080136a4;
  *(undefined2 *)(iVar1 + 0x22) = param_1;
  *(undefined2 *)(iVar1 + 0x24) = param_2;
  GUI_Unlock();
  return 0;
}

// ===== 080136a8 GUI_GetActiveWindow

/* emWin */

undefined4 GUI_GetActiveWindow(void)

{
  return *(undefined4 *)(*DAT_080136b0 + 0x48);
}

// ===== 080136b4 GUI_GetDispPosX

/* emWin */

int GUI_GetDispPosX(void)

{
  short sVar1;
  
  GUI_Lock();
  sVar1 = *(short *)(*DAT_080136cc + 0x22);
  GUI_Unlock();
  return (int)sVar1;
}

// ===== 080136d0 GUI_GetDispPosY

/* emWin */

int GUI_GetDispPosY(void)

{
  short sVar1;
  
  GUI_Lock();
  sVar1 = *(short *)(*DAT_080136e8 + 0x24);
  GUI_Unlock();
  return (int)sVar1;
}

// ===== 080136ec GUI_GetYDistOfFont

/* emWin */

undefined1 GUI_GetYDistOfFont(void)

{
  undefined1 uVar1;
  
  GUI_Lock();
  uVar1 = *(undefined1 *)(*(int *)(*DAT_08013704 + 0x1c) + 0x19);
  GUI_Unlock();
  return uVar1;
}

// ===== 08013708 WM_GetWindowOrgY

/* emWin */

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

// ===== 08013728 WM_GetWindowOrgX

/* emWin */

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

// ===== 08013748 GUI_DrawBitmapEx

/* emWin */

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

// ===== 08013784 GUI_MEMDEV_Select

/* emWin */

int GUI_MEMDEV_Select(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 *local_18;
  
  local_18 = param_4;
  GUI_Lock();
  piVar1 = DAT_080137d4;
  iVar2 = *(int *)(*DAT_080137d4 + 0x98);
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

// ===== 080137d8 GUI_FillRect

/* emWin */

void GUI_FillRect(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  GUI_Lock();
  iVar1 = *(int *)(*DAT_0801382c + 0x4c);
  iVar2 = *(int *)(*DAT_0801382c + 0x50);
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

// ===== 08013830 GUI_DispString

/* emWin */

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
  piVar2 = DAT_08013938;
  uVar1 = *(undefined2 *)(*DAT_08013938 + 0x22);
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

// ===== 08013836 GUI_DispString_body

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
  piVar2 = DAT_08013938;
  uVar1 = *(undefined2 *)(*DAT_08013938 + 0x22);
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

// ===== 0801393c GUI_MEMDEV_CopyToLCDAt

/* emWin */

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
  piVar1 = DAT_08013a28;
  iVar5 = *(int *)(*DAT_08013a28 + 0x98);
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

// ===== 08013942 GUI_MEMDEV_CopyToLCDAt_body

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
  piVar1 = DAT_08013a28;
  iVar5 = *(int *)(*DAT_08013a28 + 0x98);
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

// ===== 08013a2c GUI_MEMDEV_Delete

/* emWin */

void GUI_MEMDEV_Delete(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 *puStack_10;
  
  if (param_1 == 0) {
    return;
  }
  puStack_10 = param_4;
  GUI_Lock();
  if (*(int *)(*DAT_08013a78 + 0x98) == param_1) {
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

// ===== 08013a32 GUI_MEMDEV_Delete_body

void GUI_MEMDEV_Delete_body(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 *local_10;
  
  local_10 = param_4;
  GUI_Lock();
  if (*(int *)(*DAT_08013a78 + 0x98) == param_1) {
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

// ===== 08013a7c GUI_DispStringInRectWrap

/* emWin */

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
      if (uVar4 != 0xc) goto LAB_08013b0c;
      iVar8 = ((int)uVar5 >> 0x10) +
              (((((int)uVar6 >> 0x10) - ((int)uVar5 >> 0x10)) - iVar8 * iVar2) + 1) / 2;
    }
    uVar5 = uVar5 & 0xffff | iVar8 << 0x10;
  }
LAB_08013b0c:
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
LAB_08013b76:
      uStack_50 = CONCAT22(uStack_50._2_2_,sVar1);
    }
    else if (uVar4 == 1) {
      uStack_50 = CONCAT22(uStack_50._2_2_,((short)param_2[1] - (short)iVar3) + 1);
    }
    else if (uVar4 == 2) {
      sVar1 = (short)*param_2 +
              (short)((((int)(short)param_2[1] - (int)(short)*param_2) - iVar3) / 2);
      goto LAB_08013b76;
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

// ===== 08013a82 GUI_DispStringInRectWrap_body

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
      if (uVar4 != 0xc) goto LAB_08013b0c;
      iVar8 = ((int)uVar5 >> 0x10) +
              (((((int)uVar6 >> 0x10) - ((int)uVar5 >> 0x10)) - iVar8 * iVar2) + 1) / 2;
    }
    uVar5 = uVar5 & 0xffff | iVar8 << 0x10;
  }
LAB_08013b0c:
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
LAB_08013b76:
      local_50 = CONCAT22(local_50._2_2_,sVar1);
    }
    else if (uVar4 == 1) {
      local_50 = CONCAT22(local_50._2_2_,((short)param_2[1] - (short)iVar3) + 1);
    }
    else if (uVar4 == 2) {
      sVar1 = (short)*param_2 +
              (short)((((int)(short)param_2[1] - (int)(short)*param_2) - iVar3) / 2);
      goto LAB_08013b76;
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

// ===== 08013bba GUI_GetColor

/* emWin */

undefined4 GUI_GetColor(void)

{
  undefined4 uVar1;
  
  GUI_Lock();
  LCD_GetColor();
  uVar1 = LCD_Index2Color();
  GUI_Unlock();
  return uVar1;
}

// ===== 08013bd2 GUI_FillRectEx

/* emWin */

void GUI_FillRectEx(short *param_1)

{
  GUI_FillRect((int)*param_1,(int)param_1[1],(int)param_1[2],(int)param_1[3]);
  return;
}

// ===== 08013c14 GUI_DrawBitmap

/* emWin */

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
  piVar1 = DAT_08013d00;
  param_2 = param_2 + *(int *)(*DAT_08013d00 + 0x4c);
  param_3 = param_3 + *(int *)(*DAT_08013d00 + 0x50);
  local_30 = (short)param_2;
  local_2c = *param_1 + local_30 + -1;
  local_2e = (short)param_3;
  local_2a = param_1[1] + local_2e + -1;
  iVar3 = WM__InitIVRSearch(&local_30);
  puVar2 = DAT_08013d04;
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

