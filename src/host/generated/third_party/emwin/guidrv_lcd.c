/*
 * generated/third_party/emwin/guidrv_lcd.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802a9d0 .. 0x0802bac4
 */
#include "ghidra_types.h"

// ===== 0802a9d0 Drv_SetPixelIndex

/* one-pixel window + RGB565 write */

undefined8
Drv_SetPixelIndex(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 local_10;
  undefined1 local_f;
  undefined6 uStack_e;
  
  Lcd_SetWindow(param_2,param_3,param_2,param_3);
  local_10 = (undefined1)((uint)param_4 >> 8);
  local_f = (undefined1)param_4;
  Lcd_WriteDataBuf(&local_10,2);
  return CONCAT62(uStack_e,CONCAT11(local_f,local_10));
}

// ===== 0802a9da Drv_GetPixelIndex

/* not supported, returns 0 */

undefined4 Drv_GetPixelIndex(void)

{
  return 0;
}

// ===== 0802a9de Drv_XorPixel

void Drv_XorPixel(int param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = Drv_GetPixelIndex();
  uVar2 = (**(code **)(*(int *)(param_1 + 0x10) + 8))();
  Drv_SetPixelIndex(param_1,param_2,param_3,uVar2 ^ uVar1);
  return;
}

// ===== 0802aa04 Drv_FillRect

undefined4
Drv_FillRect(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  undefined4 uVar1;
  
  uVar1 = **(undefined4 **)(*DAT_0802af7c + 0x3c);
  Lcd_FillRect(param_2,param_3,param_4,param_5);
  return uVar1;
}

// ===== 0802aa20 Drv_DrawHLine

undefined4 Drv_DrawHLine(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  Drv_FillRect();
  return param_3;
}

// ===== 0802aa2a Drv_DrawVLine

undefined4 Drv_DrawVLine(void)

{
  undefined4 in_r3;
  
  Drv_FillRect();
  return in_r3;
}

// ===== 0802aa36 Drv_DrawBitLine1BPP

undefined8
Drv_DrawBitLine1BPP(undefined4 param_1,int param_2,undefined4 param_3,byte *param_4,uint param_5,
                   int param_6,undefined4 *param_7)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  byte *pbStack_1c;
  
  uVar2 = *param_7;
  uVar3 = param_7[1];
  pbStack_1c = param_4;
  Lcd_BeginWrite(&pbStack_1c,param_5 + param_2,param_3,param_6 + param_5 + param_2);
  do {
    if (((uint)*param_4 & 0x80 >> (param_5 & 0xff)) == 0) {
      uVar1 = uVar2;
    }
    else {
      uVar1 = uVar3;
    }
    Lcd_WritePixel(&pbStack_1c,uVar1);
    param_5 = param_5 + 1;
    if (param_5 == 8) {
      param_5 = 0;
      param_4 = param_4 + 1;
    }
    param_6 = param_6 + -1;
  } while (param_6 != 0);
  Lcd_EndWrite(&pbStack_1c);
  return CONCAT44(pbStack_1c,param_3);
}

// ===== 0802aa86 Drv_DrawBitLine2BPP

undefined8
Drv_DrawBitLine2BPP(undefined4 param_1,int param_2,undefined4 param_3,byte *param_4,int param_5,
                   int param_6,int param_7)

{
  uint uVar1;
  undefined4 auStack_24 [2];
  
  uVar1 = (uint)*param_4;
  Lcd_BeginWrite(auStack_24,param_5 + param_2,param_3,param_6 + param_5 + param_2);
  if (param_7 == 0) {
    do {
      Lcd_WritePixel(auStack_24,
                     (0xc0 >> ((3 - param_5) * -2 + 6U & 0xff) & uVar1) >>
                     ((3 - param_5) * 2 & 0xffU));
      param_5 = param_5 + 1;
      if (param_5 == 4) {
        param_5 = 0;
        param_4 = param_4 + 1;
        uVar1 = (uint)*param_4;
      }
      param_6 = param_6 + -1;
    } while (param_6 != 0);
  }
  else {
    do {
      Lcd_WritePixel(auStack_24,
                     *(undefined4 *)
                      (param_7 +
                      ((0xc0 >> ((3 - param_5) * -2 + 6U & 0xff) & uVar1) >>
                      ((3 - param_5) * 2 & 0xffU)) * 4));
      param_5 = param_5 + 1;
      if (param_5 == 4) {
        param_5 = 0;
        param_4 = param_4 + 1;
        uVar1 = (uint)*param_4;
      }
      param_6 = param_6 + -1;
    } while (param_6 != 0);
  }
  Lcd_EndWrite(auStack_24);
  return CONCAT44(auStack_24[0],param_3);
}

// ===== 0802ab12 Drv_DrawBitLine4BPP

undefined8
Drv_DrawBitLine4BPP(undefined4 param_1,int param_2,undefined4 param_3,byte *param_4,int param_5,
                   int param_6,int param_7)

{
  uint uVar1;
  undefined4 auStack_24 [2];
  
  uVar1 = (uint)*param_4;
  Lcd_BeginWrite(auStack_24,param_5 + param_2,param_3,param_6 + param_5 + param_2 + -1);
  if (param_7 == 0) {
    do {
      Lcd_WritePixel(auStack_24,
                     (0xf0 >> ((1 - param_5) * -4 + 4U & 0xff) & uVar1) >>
                     ((1 - param_5) * 4 & 0xffU));
      param_5 = param_5 + 1;
      if (param_5 == 2) {
        param_5 = 0;
        param_4 = param_4 + 1;
        uVar1 = (uint)*param_4;
      }
      param_6 = param_6 + -1;
    } while (param_6 != 0);
  }
  else {
    do {
      Lcd_WritePixel(auStack_24,
                     *(undefined4 *)
                      (param_7 +
                      ((0xf0 >> ((1 - param_5) * -4 + 4U & 0xff) & uVar1) >>
                      ((1 - param_5) * 4 & 0xffU)) * 4));
      param_5 = param_5 + 1;
      if (param_5 == 2) {
        param_5 = 0;
        param_4 = param_4 + 1;
        uVar1 = (uint)*param_4;
      }
      param_6 = param_6 + -1;
    } while (param_6 != 0);
  }
  Lcd_EndWrite(auStack_24);
  return CONCAT44(auStack_24[0],param_3);
}

// ===== 0802aba0 Drv_DrawBitLine8BPP

byte * Drv_DrawBitLine8BPP(undefined4 param_1,int param_2,undefined4 param_3,byte *param_4,
                          int param_5,int param_6)

{
  byte *pbVar1;
  
  if ((*(byte *)(*DAT_0802af7c + 0x10) & 3) == 0) {
    pbVar1 = param_4;
    if (param_6 == 0) {
      for (; 0 < param_5; param_5 = param_5 + -1) {
        Drv_SetPixelIndex(param_1,param_2,param_3,*pbVar1);
        param_2 = param_2 + 1;
        pbVar1 = pbVar1 + 1;
      }
    }
    else {
      for (; 0 < param_5; param_5 = param_5 + -1) {
        Drv_SetPixelIndex(param_1,param_2,param_3,*(undefined4 *)(param_6 + (uint)*pbVar1 * 4));
        param_2 = param_2 + 1;
        pbVar1 = pbVar1 + 1;
      }
    }
  }
  else if ((*(byte *)(*DAT_0802af7c + 0x10) & 3) == 2) {
    pbVar1 = param_4;
    if (param_6 == 0) {
      for (; 0 < param_5; param_5 = param_5 + -1) {
        if (*pbVar1 != 0) {
          Drv_SetPixelIndex(param_1,param_2,param_3);
        }
        param_2 = param_2 + 1;
        pbVar1 = pbVar1 + 1;
      }
    }
    else {
      for (; 0 < param_5; param_5 = param_5 + -1) {
        if (*pbVar1 != 0) {
          Drv_SetPixelIndex(param_1,param_2,param_3,*(undefined4 *)(param_6 + (uint)*pbVar1 * 4));
        }
        param_2 = param_2 + 1;
        pbVar1 = pbVar1 + 1;
      }
    }
  }
  return param_4;
}

// ===== 0802ac56 Drv_DrawBitLine16BPP

void Drv_DrawBitLine16BPP
               (undefined4 param_1,int param_2,undefined4 param_3,undefined2 *param_4,int param_5)

{
  for (; 0 < param_5; param_5 = param_5 + -1) {
    Drv_SetPixelIndex(param_1,param_2,param_3,*param_4);
    param_2 = param_2 + 1;
    param_4 = param_4 + 1;
  }
  return;
}

// ===== 0802ac86 Drv_DrawBitLine32BPP

void Drv_DrawBitLine32BPP
               (undefined4 param_1,int param_2,undefined4 param_3,undefined4 *param_4,int param_5)

{
  for (; 0 < param_5; param_5 = param_5 + -1) {
    Drv_SetPixelIndex(param_1,param_2,param_3,*param_4);
    param_2 = param_2 + 1;
    param_4 = param_4 + 1;
  }
  return;
}

// ===== 0802acb6 Drv_DrawBitmap

undefined8
Drv_DrawBitmap(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
              int param_7,int param_8,int param_9,int param_10)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = param_2;
  iVar4 = param_3;
  if (param_6 == 1) {
    for (iVar2 = 0; iVar2 < param_5; iVar2 = iVar2 + 1) {
      iVar3 = param_9;
      iVar4 = param_4;
      Drv_DrawBitLine1BPP(param_1,param_2,param_3 + iVar2,param_8,param_9,param_4,param_10);
      param_8 = param_8 + param_7;
    }
  }
  else if (param_6 == 2) {
    for (iVar2 = 0; iVar2 < param_5; iVar2 = iVar2 + 1) {
      iVar3 = param_9;
      iVar4 = param_4;
      Drv_DrawBitLine2BPP(param_1,param_2,param_3 + iVar2,param_8,param_9,param_4,param_10);
      param_8 = param_8 + param_7;
    }
  }
  else if (param_6 == 4) {
    for (iVar2 = 0; iVar2 < param_5; iVar2 = iVar2 + 1) {
      iVar3 = param_9;
      iVar4 = param_4;
      Drv_DrawBitLine4BPP(param_1,param_2,param_3 + iVar2,param_8,param_9,param_4,param_10);
      param_8 = param_8 + param_7;
    }
  }
  else if (param_6 == 8) {
    iVar2 = param_4;
    for (iVar1 = 0; iVar1 < param_5; iVar1 = iVar1 + 1) {
      iVar3 = param_4;
      iVar4 = param_10;
      Drv_DrawBitLine8BPP(param_1,param_2,param_3 + iVar1,param_8,param_4,param_10,iVar2);
      param_8 = param_8 + param_7;
    }
  }
  else if (param_6 == 0x10) {
    for (iVar2 = 0; iVar2 < param_5; iVar2 = iVar2 + 1) {
      iVar3 = param_4;
      Drv_DrawBitLine16BPP(param_1,param_2,param_3 + iVar2,param_8);
      param_8 = param_8 + param_7;
    }
  }
  else if (param_6 == 0x20) {
    for (iVar2 = 0; iVar2 < param_5; iVar2 = iVar2 + 1) {
      iVar3 = param_4;
      Drv_DrawBitLine32BPP(param_1,param_2,param_3 + iVar2,param_8);
      param_8 = param_8 + param_7;
    }
  }
  return CONCAT44(iVar4,iVar3);
}

// ===== 0802adca Drv_InitContext

longlong Drv_InitContext(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_1 + 8) == 0) {
    iVar1 = GUI_ALLOC__Alloc(0x1c);
    *(int *)(param_1 + 8) = iVar1;
    (**(code **)(*(int *)(param_1 + 0x10) + 8))();
    uVar2 = Drv_GetBitsPerPixel();
    *(undefined4 *)(iVar1 + 0x18) = uVar2;
  }
  if (*(int *)(param_1 + 8) == 0) {
    return CONCAT44(param_4,1);
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 0802ae56 Drv_SetOrg

/* LCD_X_SETORG */

undefined8 Drv_SetOrg(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_18;
  undefined4 local_14;
  
  local_18 = param_2;
  local_14 = param_3;
  LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),3,&local_18);
  return CONCAT44(local_14,local_18);
}

// ===== 0802ae76 Drv_SetVRAMAddr

/* LCD_X_SETVRAMADDR */

undefined4 Drv_SetVRAMAddr(int param_1,undefined4 param_2)

{
  undefined4 uStack_10;
  
  uStack_10 = DAT_0802afb8;
  Drv_InitContext(param_1);
  if (*(undefined4 **)(param_1 + 8) != (undefined4 *)0x0) {
    **(undefined4 **)(param_1 + 8) = param_2;
    uStack_10 = param_2;
    LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),2,&uStack_10);
  }
  return uStack_10;
}

// ===== 0802aea0 Drv_SetSize

void Drv_SetSize(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  Drv_InitContext();
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0xc) = param_2;
    *(undefined4 *)(iVar1 + 0x10) = param_3;
    *(undefined4 *)(iVar1 + 0x14) = param_2;
  }
  return;
}

// ===== 0802aeba Drv_SetVSize

undefined8 Drv_SetVSize(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iStack_18;
  undefined4 uStack_14;
  
  iStack_18 = DAT_0802afa8;
  uStack_14 = DAT_0802afac;
  Drv_InitContext(param_1);
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 != 0) {
    iVar2 = *(int *)(iVar1 + 0x14);
    if (*(int *)(iVar1 + 0x14) == 0) {
      iVar2 = param_2;
    }
    *(int *)(iVar1 + 0x14) = iVar2;
    *(int *)(iVar1 + 4) = param_2;
    *(undefined4 *)(iVar1 + 8) = param_3;
    iStack_18 = param_2;
    uStack_14 = param_3;
    LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),7,&iStack_18);
  }
  return CONCAT44(uStack_14,iStack_18);
}

// ===== 0802aef8 Drv_Init

/* LCD_X_INITCONTROLLER */

undefined8 Drv_Init(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = Drv_InitContext();
  uVar2 = LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),1,0);
  return CONCAT44(param_4,uVar2 | uVar1);
}

// ===== 0802af24 Drv_SetLUTEntry

/* LCD_X_SETLUTENTRY */

undefined8 Drv_SetLUTEntry(int param_1,undefined1 param_2,undefined4 param_3)

{
  undefined4 local_18;
  undefined4 local_14;
  
  local_14 = CONCAT31((int3)((uint)DAT_0802afb4 >> 8),param_2);
  local_18 = param_3;
  LCD_X_DisplayDriver(*(undefined4 *)(param_1 + 0x18),4,&local_18);
  return CONCAT44(local_14,local_18);
}

// ===== 0802afbc Drv_GetBitsPerPixel

undefined4 Drv_GetBitsPerPixel(uint param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    return 0;
  }
  if ((param_1 & 0xfffffffe) == 0) {
    return 1;
  }
  if ((param_1 & 0xfffffffc) == 0) {
    return 2;
  }
  if ((param_1 & 0xfffffff8) == 0) {
    return 3;
  }
  if ((param_1 & 0xfffffff0) == 0) {
    return 4;
  }
  if ((param_1 & 0xffffffe0) == 0) {
    return 5;
  }
  if ((param_1 & 0xffffff00) == 0) {
    return 8;
  }
  if ((param_1 >> 9 == 0 || param_1 >> 0xc == 0) || (param_1 >> 0xf == 0 || param_1 >> 0x10 == 0)) {
    return 0x10;
  }
  if (param_1 >> 0x12 == 0) {
    return 0x12;
  }
  if ((param_1 & 0xff000000) == 0) {
    uVar1 = 0x18;
  }
  else {
    uVar1 = 0x20;
  }
  return uVar1;
}

