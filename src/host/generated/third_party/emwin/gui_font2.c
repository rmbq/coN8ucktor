/*
 * generated/third_party/emwin/gui_font2.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802e550 .. 0x0802fa5c
 */
#include "ghidra_types.h"

// ===== 0802e624 GUI__AlphaBlendColor

uint GUI__AlphaBlendColor(uint param_1,uint param_2,int param_3)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  
  puVar1 = DAT_0802e68c;
  if (param_2 >> 0x18 != 0xff) {
    uVar3 = (*(code *)*DAT_0802e694)(param_1,param_2,param_3 * 0x11 & 0xff);
    return uVar3 & *puVar1;
  }
  uVar3 = param_1 >> 0x18;
  if (uVar3 == 0) {
    uVar3 = param_1 & 0xffffff | param_3 * -0x11000000 - 0x1000000U;
  }
  else {
    if (0xfe < uVar3) {
      return param_2;
    }
    iVar2 = param_3 * -0x11 + 0xff;
    uVar3 = param_1 & 0xffffff |
            (iVar2 + (uint)((ulonglong)DAT_0802e690 * (ulonglong)((0xff - iVar2) * uVar3) >> 0x27))
            * 0x1000000;
  }
  return uVar3 & *DAT_0802e68c;
}

// ===== 0802e698 GUI__AllocAlphaBuffer

int GUI__AllocAlphaBuffer(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = DAT_0802e6e8;
  if (param_1 == (int *)0x0) {
    return 0;
  }
  iVar5 = param_1[2];
  if (iVar5 != 0) {
    if ((DAT_0802e6e8[1] != 0) && (iVar3 = *param_1, iVar3 < 0x101)) {
      if (*DAT_0802e6e8 < iVar3) {
        iVar3 = *DAT_0802e6e8;
      }
      iVar4 = 0;
      if (0 < iVar3) {
        do {
          uVar2 = LCD__SetColorIndex(*(undefined4 *)(iVar5 + iVar4 * 4));
          *(undefined4 *)(piVar1[1] + iVar4 * 4) = uVar2;
          iVar4 = iVar4 + 1;
        } while (iVar4 < iVar3);
      }
      return piVar1[1];
    }
  }
  return 0;
}

// ===== 0802e928 GUIPROP_DispCharEx

void GUIPROP_DispCharEx(int param_1)

{
  short sVar1;
  int *piVar2;
  ushort *puVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  
  piVar2 = DAT_0802e9e0;
  sVar1 = *(short *)(*DAT_0802e9e0 + 0x2a);
  puVar3 = (ushort *)
           GUIPROP__FindChar(*(undefined4 *)(*(int *)(*DAT_0802e9e0 + 0x1c) + 0x1c),param_1);
  if (puVar3 == (ushort *)0x0) {
    return;
  }
  puVar5 = (undefined1 *)(*(int *)(puVar3 + 2) + (param_1 - (uint)*puVar3) * 0xc);
  uVar4 = LCD__CallDriver((int)sVar1);
  if ((undefined4 *)*DAT_0802e9e4 == (undefined4 *)0x0) {
    GUI__DrawBitmapCached
              ((int)*(short *)(*piVar2 + 0x22) + (int)(char)puVar5[2],
               (int)*(short *)(*piVar2 + 0x24) + (int)(char)puVar5[3],*puVar5,puVar5[1]);
  }
  else {
    (**(code **)*DAT_0802e9e4)
              ((int)*(short *)(*piVar2 + 0x22) + (int)(char)puVar5[2],
               (int)*(short *)(*piVar2 + 0x24) + (int)(char)puVar5[3],*puVar5,puVar5[1]);
  }
  LCD__CallDriver(uVar4);
  *(ushort *)(*piVar2 + 0x22) = *(short *)(*piVar2 + 0x22) + (ushort)(byte)puVar5[4];
  return;
}

// ===== 0802e9e8 GUI_MEMDEV__GetBitLine

int GUI_MEMDEV__GetBitLine(int param_1,uint *param_2,int param_3)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  byte *pbVar6;
  
  uVar4 = *param_2;
  if (param_3 < *(short *)(param_1 + 6)) {
    pbVar6 = (byte *)(param_3 * *(int *)(param_1 + 0x10) + param_1 + 0x14 + ((int)uVar4 >> 3));
    if ((int)uVar4 < (int)*(short *)(param_1 + 4)) {
      iVar5 = (*(short *)(param_1 + 4) + -1 >> 3) - ((int)uVar4 >> 3);
      uVar2 = (uint)*pbVar6 << (uVar4 & 7) & 0xff;
      while (pbVar6 = pbVar6 + 1, uVar2 == 0) {
        if (iVar5 == 0) {
          return 0;
        }
        iVar5 = iVar5 + -1;
        uVar4 = uVar4 + 8 & 0xfffffff8;
        uVar2 = (uint)*pbVar6;
      }
      for (; (uVar2 & 0x80) == 0; uVar2 = (uVar2 & 0x7f) << 1) {
        uVar4 = uVar4 + 1;
      }
      uVar3 = uVar4;
      if (uVar2 == 0xff) {
        uVar3 = uVar4 + 7;
      }
      if (uVar2 != 0xff && (uVar2 & 0x40) != 0) {
        do {
          uVar2 = (uVar2 & 0x7f) << 1;
          uVar3 = uVar3 + 1;
        } while ((uVar2 & 0x40) != 0);
      }
      if ((~uVar3 & 7) == 0) {
        while (iVar5 = iVar5 + -1, -1 < iVar5) {
          bVar1 = *pbVar6;
          if (bVar1 != 0xff) goto joined_r0x0802ea80;
          uVar3 = uVar3 + 8;
          pbVar6 = pbVar6 + 1;
        }
      }
      goto LAB_0802ea8e;
    }
  }
  return 0;
joined_r0x0802ea80:
  for (; (bVar1 & 0x80) != 0; bVar1 = bVar1 << 1) {
    uVar3 = uVar3 + 1;
  }
LAB_0802ea8e:
  *param_2 = uVar4;
  return (uVar3 - uVar4) + 1;
}

// ===== 0802eb50 GUIPROP_DispChar2

void GUIPROP_DispChar2(int param_1)

{
  short sVar1;
  int *piVar2;
  ushort *puVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  int iVar6;
  
  piVar2 = DAT_0802ebf8;
  sVar1 = *(short *)(*DAT_0802ebf8 + 0x2a);
  puVar3 = (ushort *)
           GUIPROP__FindChar2(*(undefined4 *)(*(int *)(*DAT_0802ebf8 + 0x1c) + 0x1c),param_1);
  if (puVar3 == (ushort *)0x0) {
    return;
  }
  puVar5 = (undefined1 *)(*(int *)(puVar3 + 2) + (param_1 - (uint)*puVar3) * 8);
  uVar4 = LCD__CallDriver((int)sVar1);
  if ((undefined4 *)*DAT_0802ebfc == (undefined4 *)0x0) {
    iVar6 = *piVar2;
    GUI__DrawBitmapCached
              ((int)*(short *)(iVar6 + 0x22),(int)*(short *)(iVar6 + 0x24),*puVar5,
               *(undefined1 *)(*(int *)(iVar6 + 0x1c) + 0x18));
  }
  else {
    iVar6 = *piVar2;
    (**(code **)*DAT_0802ebfc)
              ((int)*(short *)(iVar6 + 0x22),(int)*(short *)(iVar6 + 0x24),*puVar5,
               *(undefined1 *)(*(int *)(iVar6 + 0x1c) + 0x18));
  }
  LCD__CallDriver(uVar4);
  *(ushort *)(*piVar2 + 0x22) = *(short *)(*piVar2 + 0x22) + (ushort)(byte)puVar5[1];
  return;
}

// ===== 0802ec00 GUIPROP__FindChar2

void GUIPROP__FindChar2(ushort *param_1,uint param_2)

{
  if (param_1 == (ushort *)0x0) {
    return;
  }
  while ((param_2 < *param_1 || (param_1[1] < param_2))) {
    param_1 = *(ushort **)(param_1 + 4);
    if (param_1 == (ushort *)0x0) {
      return;
    }
  }
  return;
}

// ===== 0802ec1c WM__DesktopCallback

/* WM_TIMER / WM_PAINT of the desktop window */

void WM__DesktopCallback(int *param_1)

{
  int iVar1;
  int iVar2;
  
  if (*param_1 == 0xe) {
    if (((undefined4 *)param_1[3])[1] != 1) {
      return;
    }
    if (*(int *)(DAT_0802ecdc + 8) == 0) {
      *(undefined4 *)(DAT_0802ecdc + 8) = *(undefined4 *)param_1[3];
    }
    GUI_X_ExecIdleHook();
    return;
  }
  if (*param_1 == 0xf) {
    iVar1 = 0;
    do {
      if (*(int *)(DAT_0802ecc4 + iVar1 * 4) == param_1[1]) goto LAB_0802ec6c;
      if (*(int *)(DAT_0802ecc4 + iVar1 * 4 + 4) == param_1[1]) {
        iVar1 = iVar1 + 1;
        goto LAB_0802ec6c;
      }
      iVar1 = iVar1 + 2;
    } while (iVar1 < 0x10);
    iVar1 = -1;
LAB_0802ec6c:
    if (*(int *)(DAT_0802ecc8 + iVar1 * 4) != 0xfffffff) {
      GUI_SetBkColor();
      GUI_Clear();
    }
  }
  iVar2 = *param_1;
  iVar1 = param_1[1];
  if (iVar2 == 0x17) {
    param_1[3] = iVar1;
    return;
  }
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
      param_1[3] = 0xfffffff;
      return;
    }
    if (iVar2 == 0x28) {
      WM_InvalidateRect(iVar1,0);
      return;
    }
  }
  param_1[3] = 0;
  return;
}

// ===== 0802ece0 GUI_Clear

/* emWin */

void GUI_Clear(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  GUI_GotoXY(0);
  GUI_Lock();
  uVar1 = LCD__CallDriver(4);
  iVar4 = *(int *)(*(int *)(DAT_0802ed4c + 0xc) + 0x4c);
  iVar2 = *(int *)(*(int *)(DAT_0802ed4c + 0xc) + 0x50);
  iVar6 = iVar4 + -0x3fff;
  iVar5 = iVar2 + -0x3fff;
  iVar4 = iVar4 + 0x3fff;
  iVar2 = iVar2 + 0x3fff;
  local_20 = (undefined2)iVar6;
  local_1c = (undefined2)iVar4;
  local_1e = (undefined2)iVar5;
  local_1a = (undefined2)iVar2;
  iVar3 = WM__InitIVRSearch(&local_20);
  while (iVar3 != 0) {
    LCD_FillRect(iVar6,iVar5,iVar4,iVar2);
    iVar3 = WM__GetNextIVR();
  }
  LCD__CallDriver(uVar1);
  GUI_Unlock();
  return;
}

// ===== 0802ed50 LCD__FillRectHook

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void LCD__FillRectHook(int param_1,int param_2,uint param_3,int param_4)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  ushort *puVar6;
  
  iVar3 = _DAT_0802edf4;
  iVar2 = _DAT_0802edf0;
  if (*(code **)(_DAT_0802edec + 4) != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0802ed66. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(_DAT_0802edec + 4))();
    return;
  }
  puVar6 = (ushort *)((param_3 - 1) * param_4 + param_1);
  puVar4 = (uint *)(param_2 + param_3 * 4 + -4);
  if (0x7fffffff < param_3) {
    do {
      uVar1 = *puVar6;
      puVar6 = (ushort *)((int)puVar6 - param_4);
      *puVar4 = (uint)CONCAT12(*(undefined1 *)(iVar2 + (uVar1 & 0x1f)),
                               CONCAT11(*(undefined1 *)(iVar3 + ((uVar1 & 0x7ff) >> 5)),
                                        *(undefined1 *)(iVar2 + (uint)(uVar1 >> 0xb))));
      param_3 = param_3 - 1;
      puVar4 = puVar4 + -1;
    } while (param_3 != 0);
    return;
  }
  if ((int)param_3 < 2) {
    param_3 = 1;
  }
  iVar5 = 0;
  do {
    param_3 = param_3 - 1;
    uVar1 = *(ushort *)((int)puVar6 - param_4 * iVar5);
    iVar5 = iVar5 + 1;
    *puVar4 = (uint)CONCAT12(*(undefined1 *)(iVar2 + (uVar1 & 0x1f)),
                             CONCAT11(*(undefined1 *)(iVar3 + ((uVar1 & 0x7ff) >> 5)),
                                      *(undefined1 *)(iVar2 + (uint)(uVar1 >> 0xb))));
    puVar4 = puVar4 + -1;
  } while (param_3 != 0);
  return;
}

// ===== 0802ee98 LCD__DrawBitLineHook

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void LCD__DrawBitLineHook(uint *param_1,short *param_2,uint param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar2 = _DAT_0802ef2c;
  iVar1 = _DAT_0802ef28;
  if ((code *)*_DAT_0802ef24 != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0802eeae. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)*_DAT_0802ef24)();
    return;
  }
  if (0x7fffffff < param_3) {
    do {
      uVar4 = *param_1;
      param_3 = param_3 - 1;
      *param_2 = (ushort)*(byte *)(iVar1 + ((uVar4 & 0xffffff) >> 0x10)) +
                 (ushort)*(byte *)(iVar2 + ((uVar4 & 0xffff) >> 8)) * 0x20 +
                 (ushort)*(byte *)(iVar1 + (uVar4 & 0xff)) * 0x800;
      param_2 = (short *)((int)param_2 + param_4);
      param_1 = param_1 + 1;
    } while (param_3 != 0);
    return;
  }
  if ((int)param_3 < 2) {
    param_3 = 1;
  }
  iVar3 = 1;
  do {
    uVar4 = *param_1;
    iVar3 = iVar3 + 1;
    *param_2 = (ushort)*(byte *)(iVar1 + ((uVar4 & 0xffffff) >> 0x10)) +
               (ushort)*(byte *)(iVar2 + ((uVar4 & 0xffff) >> 8)) * 0x20 +
               (ushort)*(byte *)(iVar1 + (uVar4 & 0xff)) * 0x800;
    param_2 = (short *)((int)param_2 + param_4);
    param_1 = param_1 + 1;
  } while (iVar3 <= (int)param_3);
  return;
}

// ===== 0802efc4 GUI_MEMDEV__XorPixel

void GUI_MEMDEV__XorPixel(undefined4 param_1,int param_2,int param_3)

{
  int *piVar1;
  uint uVar2;
  uint *puVar3;
  int *piStack_20;
  int iStack_1c;
  int aiStack_18 [2];
  
  piVar1 = DAT_0802f040;
  piStack_20 = (int *)GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802f040 + 0x98));
  aiStack_18[0] = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar3 = (uint *)((param_3 - *(short *)(aiStack_18[0] + 6)) * *(int *)(aiStack_18[0] + 0xc) +
                    aiStack_18[0] + 0x18 + param_2 * 4 + *(short *)(aiStack_18[0] + 4) * -4);
  GUI_ALLOC_UnlockH(aiStack_18);
  uVar2 = (**(code **)(*(int *)(*piStack_20 + 0x10) + 8))();
  *puVar3 = uVar2 ^ *puVar3;
  if (piStack_20[5] != 0) {
    iStack_1c = GUI_ALLOC_LockH();
    (*(code *)**(undefined4 **)(iStack_1c + 8))(iStack_1c,param_2,param_3);
    GUI_ALLOC_UnlockH(&iStack_1c);
  }
  GUI_ALLOC_UnlockH(&piStack_20);
  return;
}

// ===== 0802f044 GUI_MEMDEV__SetPixel16

void GUI_MEMDEV__SetPixel16(int param_1,int param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  ushort *puVar3;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  
  piVar1 = DAT_0802f0bc;
  iStack_20 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802f0bc + 0x98));
  iStack_18 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar3 = (ushort *)
           ((param_3 - *(short *)(iStack_18 + 6)) * *(int *)(iStack_18 + 0xc) + iStack_18 + 0x18 +
            param_2 * 2 + *(short *)(iStack_18 + 4) * -2);
  GUI_ALLOC_UnlockH(&iStack_18);
  uVar2 = (**(code **)(*(int *)(param_1 + 0x10) + 8))();
  *puVar3 = uVar2 ^ *puVar3;
  if (*(int *)(iStack_20 + 0x14) != 0) {
    iStack_1c = GUI_ALLOC_LockH();
    (*(code *)**(undefined4 **)(iStack_1c + 8))(iStack_1c,param_2,param_3);
    GUI_ALLOC_UnlockH(&iStack_1c);
  }
  GUI_ALLOC_UnlockH(&iStack_20);
  return;
}

// ===== 0802f0c0 GUI_MEMDEV__SetUsage

void GUI_MEMDEV__SetUsage(short *param_1,int param_2,int param_3,int param_4)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  byte *pbVar6;
  byte *pbVar7;
  
  uVar4 = param_2 - *param_1;
  if ((int)param_1[2] <= (int)uVar4) {
    return;
  }
  pbVar6 = (byte *)((int)param_1 +
                   ((int)uVar4 >> 3) + (param_3 - param_1[1]) * *(int *)(param_1 + 8) + 0x14);
  uVar5 = (uVar4 + param_4) - 1;
  iVar3 = ((int)uVar5 >> 3) - ((int)uVar4 >> 3);
  bVar2 = (byte)(0xff << (7 - (uVar5 & 7) & 0xff));
  bVar1 = (byte)(0xff >> (uVar4 & 7));
  if (iVar3 == 0) {
    bVar2 = *pbVar6 | bVar1 & bVar2;
  }
  else {
    iVar3 = iVar3 + -1;
    pbVar7 = pbVar6 + 1;
    *pbVar6 = bVar1 | *pbVar6;
    if (0 < iVar3) {
      __rt_memset(pbVar7,iVar3,0xff);
      pbVar7 = pbVar7 + iVar3;
    }
    bVar2 = *pbVar7 | bVar2;
    pbVar6 = pbVar7;
  }
  *pbVar6 = bVar2;
  return;
}

// ===== 0802f138 GUI__DrawBitmap4bpp

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GUI__DrawBitmap4bpp(int param_1,int param_2,int param_3,int param_4,int param_5,byte *param_6)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  if (param_4 < 1) {
    return;
  }
  do {
    iVar5 = 0;
    iVar3 = param_2 + iVar6;
    pbVar2 = param_6;
    for (iVar4 = param_3; 1 < iVar4; iVar4 = iVar4 + -2) {
      bVar1 = *pbVar2;
      GUI_MEMDEV__DrawHLine(iVar5 + param_1,iVar3,bVar1 >> 4);
      GUI_MEMDEV__DrawHLine(iVar5 + param_1 + 1,iVar3,bVar1 & 0xf);
      iVar5 = iVar5 + 2;
      pbVar2 = pbVar2 + 1;
    }
    if (iVar4 != 0) {
      GUI_MEMDEV__DrawHLine(iVar5 + param_1,iVar3,*pbVar2 >> 4);
    }
    iVar6 = iVar6 + 1;
    param_6 = param_6 + param_5;
  } while (iVar6 < param_4);
  return;
}

// ===== 0802f310 GUI__WrapGetNumChars

int GUI__WrapGetNumChars(undefined4 param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  undefined4 uStack_30;
  int iStack_2c;
  int *piStack_28;
  
  iVar6 = 0;
  iVar4 = 0;
  iVar5 = 0;
  iVar7 = 0;
  uStack_30 = param_1;
  iStack_2c = param_2;
  piStack_28 = param_3;
  uVar8 = GUI_UC__GetCharCodeInc(&uStack_30);
  do {
    iVar3 = (int)uVar8;
    do {
      iVar2 = (int)uVar8;
      iVar1 = (int)((ulonglong)uVar8 >> 0x20);
      if (iVar2 != 0) {
        iVar1 = iVar2;
      }
      if (iVar2 == 0 || iVar2 == 10) {
        iVar5 = iVar4;
LAB_0802f356:
        if (iVar5 == 0) {
          iVar5 = iVar4;
        }
        if (param_3 != (int *)0x0) {
          *param_3 = iVar6 - iVar7;
        }
        return iVar5;
      }
      if (iVar2 == 0x20) {
        iVar5 = iVar4;
      }
      else if (iVar3 == 0x20) {
        iVar3 = 0;
        iVar5 = iVar4;
      }
      iVar7 = GUI_UC_CalcSize(iVar2,iVar1);
      iVar6 = iVar6 + iVar7;
      if ((param_2 < iVar6) && (iVar4 != 0)) goto LAB_0802f356;
      iVar4 = iVar4 + 1;
      uVar8 = GUI_UC__GetCharCodeInc(&uStack_30);
    } while (iVar3 != 0);
  } while( true );
}

// ===== 0802f384 GUI_MEMDEV__SetPixelIndex

void GUI_MEMDEV__SetPixelIndex(undefined4 param_1,int param_2,int param_3,undefined2 param_4)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  
  piVar3 = DAT_0802f3f4;
  iStack_20 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802f3f4 + 0x98));
  iStack_18 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar3 + 0x98));
  sVar1 = *(short *)(iStack_18 + 6);
  iVar5 = *(int *)(iStack_18 + 0xc);
  iVar4 = iStack_18 + 0x18;
  sVar2 = *(short *)(iStack_18 + 4);
  GUI_ALLOC_UnlockH(&iStack_18);
  *(undefined2 *)((param_3 - sVar1) * iVar5 + iVar4 + param_2 * 2 + sVar2 * -2) = param_4;
  if (*(int *)(iStack_20 + 0x14) != 0) {
    iStack_1c = GUI_ALLOC_LockH();
    (*(code *)**(undefined4 **)(iStack_1c + 8))(iStack_1c,param_2,param_3);
    GUI_ALLOC_UnlockH(&iStack_1c);
  }
  GUI_ALLOC_UnlockH(&iStack_20);
  return;
}

// ===== 0802f3f8 GUI_MEMDEV__SetPixelIndex_body

void GUI_MEMDEV__SetPixelIndex_body(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int local_20;
  int local_1c;
  int local_18;
  
  piVar3 = DAT_0802f468;
  local_20 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802f468 + 0x98));
  local_18 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar3 + 0x98));
  sVar1 = *(short *)(local_18 + 6);
  iVar5 = *(int *)(local_18 + 0xc);
  iVar4 = local_18 + 0x18;
  sVar2 = *(short *)(local_18 + 4);
  GUI_ALLOC_UnlockH(&local_18);
  *(undefined4 *)((param_3 - sVar1) * iVar5 + iVar4 + param_2 * 4 + sVar2 * -4) = param_4;
  if (*(int *)(local_20 + 0x14) != 0) {
    local_1c = GUI_ALLOC_LockH();
    (*(code *)**(undefined4 **)(local_1c + 8))(local_1c,param_2,param_3);
    GUI_ALLOC_UnlockH(&local_1c);
  }
  GUI_ALLOC_UnlockH(&local_20);
  return;
}

// ===== 0802f46c GUI_TIMER_Exec

/* emWin */

undefined4 GUI_TIMER_Exec(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  code *pcVar6;
  undefined4 *apuStack_34 [2];
  int iStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  
  uVar3 = 0;
  GUI_Lock();
  iVar1 = DAT_0802f4d8;
  iVar4 = *(int *)(DAT_0802f4d8 + 4);
  iVar2 = iVar4;
  do {
    if (iVar2 == 0) goto LAB_0802f4cc;
    iVar2 = xTaskGetTickCount();
    apuStack_34[0] = (undefined4 *)GUI_ALLOC_LockH(*(undefined4 *)(iVar1 + 4));
    if (0 < apuStack_34[0][5] - iVar2) {
      GUI_ALLOC_UnlockH(apuStack_34);
      goto LAB_0802f4cc;
    }
    uStack_24 = *(undefined4 *)(iVar1 + 4);
    uStack_28 = apuStack_34[0][4];
    iVar5 = apuStack_34[0][1];
    *(int *)(iVar1 + 4) = iVar5;
    pcVar6 = (code *)*apuStack_34[0];
    iStack_2c = iVar2;
    GUI_ALLOC_UnlockH(apuStack_34);
    (*pcVar6)(&iStack_2c);
    if (iVar5 == 0) goto LAB_0802f4cc;
    iVar2 = *(int *)(iVar1 + 4);
    uVar3 = 1;
  } while (iVar2 != iVar4);
  uVar3 = 0;
LAB_0802f4cc:
  GUI_Unlock();
  return uVar3;
}

// ===== 0802f54c GUI__FindNearestColor

int GUI__FindNearestColor(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  
  iVar1 = LCD_GetNumColors();
  iVar7 = 0;
  uVar6 = 0xffffff;
  piVar2 = (int *)LCD_GetPalette();
  if (piVar2 != (int *)0x0) {
    if (*piVar2 == param_1) {
      return 0;
    }
    iVar3 = 1;
    if (1 < iVar1) {
      iVar5 = 1;
      if (0 < iVar1 + -1) {
        do {
          if (piVar2[iVar3] == param_1) {
            return iVar3;
          }
          iVar3 = iVar3 + 1;
          iVar5 = iVar5 + 1;
        } while (iVar5 <= iVar1 + -1);
      }
    }
    iVar3 = 0;
    do {
      uVar4 = GUI__CalcColorDist(param_1,piVar2[iVar3]);
      if (uVar4 < uVar6) {
        iVar7 = iVar3;
        uVar6 = uVar4;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < iVar1);
  }
  return iVar7;
}

// ===== 0802f5bc LCD_GetNumColors

/* emWin */

undefined4 LCD_GetNumColors(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((*(byte *)(*DAT_0802f5e0 + 0x11) < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(), iVar1 != 0)) {
    uVar2 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,9);
  }
  return uVar2;
}

// ===== 0802f5e4 LCD_GetPalette

/* emWin */

void LCD_GetPalette(void)

{
  int iVar1;
  
  iVar1 = GUI_DEVICE__GetpDriver(*(undefined1 *)(*DAT_0802f604 + 0x11));
  if (iVar1 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0802f600. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x2c))(iVar1,2);
  return;
}

// ===== 0802f608 GUI__CalcColorDist

int GUI__CalcColorDist(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = (param_1 & 0xff) - (param_2 & 0xff);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  uVar3 = ((param_1 & 0xffff) >> 8) - ((param_2 & 0xffff) >> 8);
  if ((int)uVar3 < 0) {
    uVar3 = -uVar3;
  }
  uVar1 = (uint)(short)((short)(param_1 >> 0x10) - (short)(param_2 >> 0x10));
  if ((int)uVar1 < 0) {
    uVar1 = -uVar1;
  }
  return (uVar1 & 0xffff) * (uVar1 & 0xffff) +
         (uVar3 & 0xffff) * (uVar3 & 0xffff) + (uVar2 & 0xffff) * (uVar2 & 0xffff);
}

// ===== 0802f710 GUIPROP_GetCharDistX

int GUIPROP_GetCharDistX(uint param_1,int *param_2)

{
  int iVar1;
  ushort *puVar2;
  uint uVar3;
  bool bVar4;
  bool bVar5;
  
  puVar2 = *(ushort **)(*(int *)(*DAT_0802f76c + 0x1c) + 0x1c);
  while( true ) {
    if (puVar2 == (ushort *)0x0) {
      return 0;
    }
    bVar5 = param_1 <= *puVar2;
    bVar4 = *puVar2 == param_1;
    if (!bVar5 || bVar4) {
      bVar5 = puVar2[1] <= param_1;
      bVar4 = param_1 == puVar2[1];
    }
    if (!bVar5 || bVar4) break;
    puVar2 = *(ushort **)(puVar2 + 4);
  }
  if (puVar2 == (ushort *)0x0) {
    return 0;
  }
  uVar3 = (uint)*(byte *)(*(int *)(*DAT_0802f76c + 0x1c) + 0x1a);
  iVar1 = *(byte *)(*(int *)(puVar2 + 2) + (param_1 - *puVar2) * 8 + 1) * uVar3;
  if (param_2 == (int *)0x0) {
    return iVar1;
  }
  *param_2 = *(byte *)(*(int *)(puVar2 + 2) + (param_1 - *puVar2) * 8) * uVar3;
  return iVar1;
}

// ===== 0802f770 GUI__ColorConvertBuffer

int GUI__ColorConvertBuffer(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int unaff_r6;
  
  piVar1 = DAT_0802f7c8;
  if (param_1 != (int *)0x0) {
    unaff_r6 = param_1[2];
  }
  if (param_1 == (int *)0x0 || unaff_r6 == 0) {
    return 0;
  }
  if (DAT_0802f7c8[1] == 0) {
    return 0;
  }
  iVar3 = *param_1;
  if (0x100 < iVar3) {
    return 0;
  }
  if (*DAT_0802f7c8 < iVar3) {
    iVar3 = *DAT_0802f7c8;
  }
  iVar4 = 0;
  if (0 < iVar3) {
    do {
      uVar2 = LCD__SetColorIndex(*(undefined4 *)(unaff_r6 + iVar4 * 4));
      *(undefined4 *)(piVar1[1] + iVar4 * 4) = uVar2;
      iVar4 = iVar4 + 1;
    } while (iVar4 < iVar3);
  }
  return piVar1[1];
}

// ===== 0802f7cc GUI__CopyStride

void GUI__CopyStride(undefined4 *param_1,undefined4 *param_2,uint param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  bool bVar5;
  
  if (0x7fffffff < param_3) {
    do {
      *param_2 = *param_1;
      param_1 = (undefined4 *)((int)param_1 + param_4);
      param_3 = param_3 - 1;
      param_2 = param_2 + 1;
    } while (param_3 != 0);
    return;
  }
  if ((int)param_3 < 2) {
    param_3 = 1;
  }
  bVar5 = (param_3 & 1) != 0;
  puVar4 = param_2 + -1;
  if (bVar5) {
    *param_2 = *param_1;
    puVar4 = param_2;
  }
  uVar1 = (uint)bVar5;
  iVar2 = (int)param_3 >> 1;
  if (iVar2 == 0) {
    return;
  }
  do {
    puVar4[1] = *(undefined4 *)((int)param_1 + param_4 * uVar1);
    iVar3 = uVar1 + 1;
    uVar1 = uVar1 + 2;
    puVar4 = puVar4 + 2;
    *puVar4 = *(undefined4 *)((int)param_1 + param_4 * iVar3);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

// ===== 0802f828 LCD_GetBitsPerPixel

/* emWin */

int LCD_GetBitsPerPixel(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = LCD_GetNumColors();
  if (uVar1 == 0x100) {
    iVar2 = 8;
  }
  else if (uVar1 < 0x80) {
    if (uVar1 < 0x40) {
      if (uVar1 < 0x20) {
        if (uVar1 < 0x10) {
          if (uVar1 < 8) {
            if (uVar1 < 4) {
              if (uVar1 < 2) {
                iVar2 = 0;
              }
              else {
                iVar2 = 1;
              }
            }
            else {
              iVar2 = 2;
            }
          }
          else {
            iVar2 = 3;
          }
        }
        else {
          iVar2 = 4;
        }
      }
      else {
        iVar2 = 5;
      }
    }
    else {
      iVar2 = 6;
    }
  }
  else {
    iVar2 = 7;
  }
  return (1 << iVar2) + -1;
}

// ===== 0802f8cc GUI__DispCharsAligned

void GUI__DispCharsAligned(undefined4 param_1,int param_2)

{
  ushort uVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined4 local_20;
  int iStack_1c;
  
  puVar3 = DAT_0802f910;
  piVar2 = DAT_0802f90c;
  uVar1 = *(ushort *)(*DAT_0802f90c + 0x2a);
  local_20 = param_1;
  iStack_1c = param_2;
  if ((uVar1 & 3) == 0) {
    (**(code **)(DAT_0802f910 + 4))(param_1);
  }
  while (param_2 = param_2 + -1, -1 < param_2) {
    GUI_UC__GetCharCodeInc(&local_20);
    (*(code *)**(undefined4 **)(*piVar2 + 0x1c))();
  }
  *puVar3 = 0;
  *(ushort *)(*piVar2 + 0x2a) = uVar1;
  return;
}

// ===== 0802f958 GUI__GetClipRectOfWin

void GUI__GetClipRectOfWin(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iStack_18;
  
  piVar1 = DAT_0802f998;
  iStack_18 = param_4;
  iStack_18 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802f998 + 0x48));
  iVar2 = *piVar1;
  uVar4 = *(undefined4 *)(iStack_18 + 8);
  uVar5 = *(undefined4 *)(iStack_18 + 0xc);
  uVar3 = *(undefined4 *)(iVar2 + 0xc);
  *(undefined4 *)(iStack_18 + 8) = *(undefined4 *)(iVar2 + 8);
  *(undefined4 *)(iStack_18 + 0xc) = uVar3;
  GUI_ALLOC_UnlockH(&iStack_18);
  WM__PaintWindow(*param_1);
  iStack_18 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x48));
  *(undefined4 *)(iStack_18 + 8) = uVar4;
  *(undefined4 *)(iStack_18 + 0xc) = uVar5;
  GUI_ALLOC_UnlockH(&iStack_18);
  return;
}

// ===== 0802f9dc GUI_MEMDEV__GetPixelIndex16

undefined2 GUI_MEMDEV__GetPixelIndex16(undefined4 param_1,int param_2,int param_3,int param_4)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iStack_10;
  
  iStack_10 = param_4;
  iStack_10 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802fa18 + 0x98));
  sVar1 = *(short *)(iStack_10 + 6);
  iVar4 = *(int *)(iStack_10 + 0xc);
  iVar3 = iStack_10 + 0x18;
  sVar2 = *(short *)(iStack_10 + 4);
  GUI_ALLOC_UnlockH(&iStack_10);
  return *(undefined2 *)((param_3 - sVar1) * iVar4 + iVar3 + param_2 * 2 + sVar2 * -2);
}

// ===== 0802fa1c GUI_MEMDEV__GetPixelIndex32

undefined4 GUI_MEMDEV__GetPixelIndex32(undefined4 param_1,int param_2,int param_3,int param_4)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iStack_10;
  
  iStack_10 = param_4;
  iStack_10 = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802fa58 + 0x98));
  sVar1 = *(short *)(iStack_10 + 6);
  iVar4 = *(int *)(iStack_10 + 0xc);
  iVar3 = iStack_10 + 0x18;
  sVar2 = *(short *)(iStack_10 + 4);
  GUI_ALLOC_UnlockH(&iStack_10);
  return *(undefined4 *)((param_3 - sVar1) * iVar4 + iVar3 + param_2 * 4 + sVar2 * -4);
}

