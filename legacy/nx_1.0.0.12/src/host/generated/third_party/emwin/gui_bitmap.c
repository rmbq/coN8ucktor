/*
 * generated/third_party/emwin/gui_bitmap.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802bac4 .. 0x0802c466
 */
#include "ghidra_types.h"

// ===== 0802bac4 GUI__DrawBitmapStream

/* WARNING: Restarted to delay deadcode elimination for space: stack */

int GUI__DrawBitmapStream
              (int param_1,undefined4 param_2,uint *param_3,int param_4,code *param_5,uint *param_6)

{
  code *pcVar1;
  int *piVar2;
  int iVar3;
  code *pcVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  uint uVar11;
  uint *puStack_74;
  uint *puStack_70;
  int iStack_6c;
  undefined4 uStack_68;
  int iStack_64;
  uint uStack_58;
  int iStack_54;
  int iStack_44;
  uint uStack_40;
  int local_3c;
  int iStack_34;
  undefined4 uStack_30;
  uint *puStack_2c;
  int iStack_28;
  
  local_3c = 0;
  iVar10 = 0;
  *param_6 = 0;
  iStack_34 = param_1;
  uStack_30 = param_2;
  puStack_2c = param_3;
  iStack_28 = param_4;
  iVar3 = GUI__GetStreamBuffer(&puStack_70,&puStack_74,0,&iStack_44);
  piVar2 = DAT_0802bcdc;
  if (iVar3 != 0) {
    return 0;
  }
  if (iStack_44 < param_4) {
    param_4 = iStack_44;
  }
  iStack_6c = *(int *)(DAT_0802bce0 + (uint)*(byte *)(*DAT_0802bcdc + 0x11) * 4);
  uStack_68 = *(undefined4 *)(iStack_6c + 0x10);
  iStack_64 = LCD_GetProp();
  pcVar4 = (code *)LCD_GetpPalConvTable(*(undefined1 *)(*piVar2 + 0x11));
  pcVar1 = DAT_0802bce4;
  if (pcVar4 != DAT_0802bce4) {
    pcVar1 = DAT_0802bce8;
  }
  uStack_40 = (uint)(pcVar4 != DAT_0802bce4 && pcVar4 != pcVar1);
  iStack_54 = iStack_34 + param_4;
  do {
    uVar5 = (*param_5)(*param_3);
    uVar11 = uVar5 >> 0x18;
    uStack_58 = uVar5;
    if (uVar11 == 0) {
LAB_0802bca6:
      puStack_74[iVar10] = uVar5;
      *param_6 = *param_6 | 1;
    }
    else {
      if (local_3c == 0) {
        iVar3 = iStack_34 + iVar10;
        iVar6 = (int)*(short *)(*DAT_0802bcdc + 8);
        if (iVar3 < iVar6) {
          iVar8 = iVar6 - iVar3;
          iVar3 = iVar6;
        }
        else {
          iVar8 = 0;
        }
        LCD_DrawBitmapClip(iVar3,uStack_30,iStack_54 + -1);
        local_3c = 1;
        if (iStack_64 < 0x18) {
          GUI__ConvertBitmapLine(puStack_70 + iVar10 + iVar8,param_4 - iVar8,iStack_64,uStack_68);
        }
        else if (uStack_40 != 0) {
          iVar3 = iStack_54 - iVar3;
          puVar9 = puStack_70 + iVar10 + iVar8;
          do {
            uVar5 = (*pcVar4)(*puVar9);
            *puVar9 = uVar5;
            iVar3 = iVar3 + -1;
            puVar9 = puVar9 + 1;
          } while (iVar3 != 0);
        }
      }
      puVar9 = puStack_74;
      if (*(int *)(DAT_0802bcec + 0x1c) != 0) {
        puStack_70 = puStack_70 + iVar10;
        puStack_74 = puStack_74 + iVar10;
        (**(code **)(DAT_0802bcec + 0x1c))(param_3,puStack_70,puStack_74,param_4);
        do {
          if ((~*param_3 & 0xff000000) == 0) {
            *puStack_74 = *puStack_70;
          }
          else if ((~*puStack_70 & 0xff000000) == 0) {
            *puStack_74 = *param_3;
          }
          param_3 = param_3 + 1;
          puStack_70 = puStack_70 + 1;
          puStack_74 = puStack_74 + 1;
          param_4 = param_4 + -1;
        } while (param_4 != 0);
        *param_6 = *param_6 | 1;
        return (int)puVar9;
      }
      if (uVar11 != 0xff) {
        uVar7 = puStack_70[iVar10];
        iVar3 = 0xff - uVar11;
        uVar5 = uStack_58;
        if ((~uVar7 & 0xff000000) != 0) {
          iVar6 = 0xff - iVar3;
          uVar5 = (uVar7 & 0xff0000) * iVar6 + iVar3 * (uStack_58 & 0xff0000) >> 8 & 0xff0000 |
                  ((uVar7 & 0xff) * iVar6 + (uStack_58 & 0xff) * iVar3 & 0xffff) >> 8 |
                  (uVar7 & 0xff00) * iVar6 + iVar3 * (uStack_58 & 0xff00) >> 8 & 0xff00 |
                  ((uVar7 >> 0x18) * iVar6 + uVar11 * iVar3) * 0x10000 & 0xff000000;
        }
        goto LAB_0802bca6;
      }
      puStack_74[iVar10] = puStack_70[iVar10];
    }
    param_4 = param_4 + -1;
    iVar10 = iVar10 + 1;
    param_3 = param_3 + 1;
    if (param_4 == 0) {
      return (int)puStack_74;
    }
  } while( true );
}

// ===== 0802bcf0 GUI__GetStreamBuffer

undefined4 GUI__GetStreamBuffer(int *param_1,int *param_2,int *param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = DAT_0802bd88;
  uVar3 = 0;
  if (*(int *)(DAT_0802bd88 + 0x18) == 0) {
    *(undefined4 *)(DAT_0802bd88 + 0x18) = 1;
    *(undefined4 *)(iVar1 + 0x20) = DAT_0802bd8c;
    WM__AddCriticalHandle((undefined4 *)(iVar1 + 0x20));
  }
  iVar2 = *(int *)(iVar1 + 0x14);
  if (iVar2 == 0) {
    iVar2 = *DAT_0802bd90;
    *(int *)(iVar1 + 0x14) = iVar2;
    if (iVar2 == 0) {
      iVar2 = LCD_GetMaxBPP();
      *(int *)(iVar1 + 0x14) = iVar2;
    }
  }
  if (param_4 != (int *)0x0) {
    *param_4 = iVar2;
  }
  if (param_1 != (int *)0x0) {
    iVar2 = *(int *)(iVar1 + 8);
    if (iVar2 == 0) {
      iVar2 = GUI_ALLOC__Alloc(*(int *)(iVar1 + 0x14) << 2);
      *(int *)(iVar1 + 8) = iVar2;
      if (iVar2 == 0) {
        uVar3 = 1;
      }
    }
    *param_1 = iVar2;
  }
  if (param_2 != (int *)0x0) {
    iVar2 = *(int *)(iVar1 + 0xc);
    if (iVar2 == 0) {
      iVar2 = GUI_ALLOC__Alloc(*(int *)(iVar1 + 0x14) << 2);
      *(int *)(iVar1 + 0xc) = iVar2;
      if (iVar2 == 0) {
        uVar3 = 1;
      }
    }
    *param_2 = iVar2;
  }
  if (param_3 != (int *)0x0) {
    iVar2 = *(int *)(iVar1 + 0x10);
    if (iVar2 == 0) {
      iVar2 = GUI_ALLOC__Alloc(*(int *)(iVar1 + 0x14) << 2);
      *(int *)(iVar1 + 0x10) = iVar2;
      if (iVar2 == 0) {
        uVar3 = 1;
      }
    }
    *param_3 = iVar2;
  }
  return uVar3;
}

// ===== 0802bd94 LCD_DrawBitmapClip

void LCD_DrawBitmapClip(int param_1,int param_2,int param_3,int param_4,undefined4 param_5,
                       int *param_6)

{
  int iVar1;
  
  iVar1 = *DAT_0802be0c;
  if (param_1 < *(short *)(iVar1 + 8)) {
    param_1 = (int)*(short *)(iVar1 + 8);
  }
  if (*(short *)(iVar1 + 0xc) < param_3) {
    param_3 = (int)*(short *)(iVar1 + 0xc);
  }
  if (param_3 < param_1) {
    return;
  }
  if (param_2 < *(short *)(iVar1 + 10)) {
    param_2 = (int)*(short *)(iVar1 + 10);
  }
  if (*(short *)(iVar1 + 0xe) < param_4) {
    param_4 = (int)*(short *)(iVar1 + 0xe);
  }
  if (param_4 < param_2) {
    return;
  }
  do {
    if (*(int *)param_6[3] == 0 || *(int *)param_6[3] == 4) break;
    param_6 = (int *)*param_6;
  } while (param_6 != (int *)0x0);
  GUI__DrawBitmapDev();
  return;
}

// ===== 0802be10 GUI__ConvertBitmapLine

void GUI__ConvertBitmapLine(int param_1,uint param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  uint uVar2;
  undefined1 *puVar3;
  undefined2 *puVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined4 *puVar7;
  code *pcVar8;
  uint uVar9;
  uint uVar10;
  
  if ((int)param_2 < 1) {
    return;
  }
  pcVar8 = *(code **)(param_4 + 4);
  puVar7 = (undefined4 *)(param_1 + param_2 * 4);
  if (8 < param_3) {
    if (0x10 < param_3) {
      return;
    }
    if (*(code **)(param_4 + 0x14) != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0802be78. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(param_4 + 0x14))(param_1,param_1,param_2,2);
      return;
    }
    puVar4 = (undefined2 *)(param_1 + param_2 * 2);
    do {
      puVar4 = puVar4 + -1;
      uVar1 = (*pcVar8)(*puVar4);
      puVar7 = puVar7 + -1;
      *puVar7 = uVar1;
      param_2 = param_2 - 1;
    } while (param_2 != 0);
    return;
  }
  uVar2 = param_2 - 1;
  if (param_3 == 1) {
    pbVar5 = (byte *)(param_1 + ((int)uVar2 >> 3));
    uVar2 = uVar2 & 7;
    uVar10 = (uint)*pbVar5;
    uVar9 = 0x80 >> uVar2;
    pbVar5 = pbVar5 + -1;
    do {
      puVar7 = puVar7 + -1;
      uVar1 = (*pcVar8)((uVar10 & uVar9) >> (7 - uVar2 & 0xff));
      *puVar7 = uVar1;
      if (uVar2 == 0) {
        pbVar6 = pbVar5 + -1;
        uVar10 = (uint)*pbVar5;
        uVar2 = 7;
        uVar9 = 1;
      }
      else {
        uVar9 = (uVar9 & 0x7f) << 1;
        uVar2 = uVar2 - 1;
        pbVar6 = pbVar5;
      }
      param_2 = param_2 - 1;
      pbVar5 = pbVar6;
    } while (param_2 != 0);
    return;
  }
  if (param_3 == 2) {
    pbVar5 = (byte *)(param_1 + ((int)uVar2 >> 2));
    uVar2 = uVar2 & 3;
    uVar10 = (uint)*pbVar5;
    uVar9 = 0xc0 >> (uVar2 << 1);
    pbVar5 = pbVar5 + -1;
    do {
      puVar7 = puVar7 + -1;
      uVar1 = (*pcVar8)((uVar10 & uVar9) >> (uVar2 * -2 + 6 & 0xff));
      *puVar7 = uVar1;
      if (uVar2 == 0) {
        uVar2 = 3;
        pbVar6 = pbVar5 + -1;
        uVar10 = (uint)*pbVar5;
        uVar9 = 3;
      }
      else {
        uVar9 = (uVar9 & 0x3f) << 2;
        uVar2 = uVar2 - 1;
        pbVar6 = pbVar5;
      }
      param_2 = param_2 - 1;
      pbVar5 = pbVar6;
    } while (param_2 != 0);
    return;
  }
  if (param_3 == 4) {
    pbVar5 = (byte *)(param_1 + ((int)uVar2 >> 1));
    uVar2 = ~param_2 & 1;
    uVar10 = (uint)*pbVar5;
    uVar9 = 0xf0 >> (uVar2 << 2);
    pbVar5 = pbVar5 + -1;
    do {
      puVar7 = puVar7 + -1;
      uVar1 = (*pcVar8)((uVar10 & uVar9) >> (uVar2 * -4 + 4 & 0xff));
      *puVar7 = uVar1;
      if (uVar2 == 0) {
        pbVar6 = pbVar5 + -1;
        uVar10 = (uint)*pbVar5;
        uVar2 = 1;
        uVar9 = 0xf;
      }
      else {
        uVar9 = (uVar9 & 0xf) << 4;
        uVar2 = uVar2 - 1;
        pbVar6 = pbVar5;
      }
      param_2 = param_2 - 1;
      pbVar5 = pbVar6;
    } while (param_2 != 0);
    return;
  }
  if (param_3 != 8) {
    return;
  }
  puVar3 = (undefined1 *)(param_1 + param_2);
  do {
    puVar3 = puVar3 + -1;
    uVar1 = (*pcVar8)(*puVar3);
    puVar7 = puVar7 + -1;
    *puVar7 = uVar1;
    param_2 = param_2 - 1;
  } while (param_2 != 0);
  return;
}

// ===== 0802bf74 LCD_GetMaxBPP

int LCD_GetMaxBPP(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = 0;
  iVar3 = 0xf;
  do {
    iVar4 = 0;
    if ((iVar3 < 0x10) && (iVar1 = GUI_DEVICE__GetpDriver(iVar3), iVar1 != 0)) {
      iVar4 = (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,3);
    }
    if (iVar2 < iVar4) {
      iVar2 = iVar4;
    }
    iVar3 = iVar3 + -1;
  } while (-1 < iVar3);
  return iVar2;
}

// ===== 0802bfa8 GUI__DrawBitmapDev

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void GUI__DrawBitmapDev(int param_1,int param_2,int param_3,int param_4,byte *param_5,int param_6)

{
  byte bVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  code *pcVar6;
  uint uVar7;
  code *pcVar8;
  int iVar9;
  int iVar10;
  
  pcVar8 = *(code **)(*(int *)(param_6 + 0xc) + 0x14);
  pcVar6 = *(code **)(*(int *)(param_6 + 0xc) + 0x24);
  if ((pcVar6 != (code *)0x0) && (pcVar6 = (code *)(*pcVar6)(&param_6,1), pcVar6 != (code *)0x0)) {
    (*pcVar6)(param_6,param_1,param_2,param_3);
    return;
  }
  iVar3 = LCD_GetProp(*(undefined1 *)(*DAT_0802c1c8 + 0x11));
  if (iVar3 < 9) {
    iVar9 = 1;
  }
  else if (iVar3 < 0x11) {
    iVar9 = 2;
  }
  else {
    iVar9 = 4;
  }
  uVar7 = 0;
  if (param_4 < param_2) {
    return;
  }
  do {
    if (iVar9 == 1) {
      do {
        switch(iVar3) {
        default:
          break;
        case 1:
          do {
            while (iVar3 = param_1, param_3 < param_1) {
              param_2 = param_2 + 1;
              if (param_4 < param_2) {
                return;
              }
            }
            do {
              iVar9 = (*pcVar8)(param_6,iVar3,param_2);
              *param_5 = (byte)(iVar9 << (7 - uVar7 & 0xff)) |
                         *param_5 & (byte)(0xff7f >> (uVar7 & 0xff));
              uVar4 = uVar7 + 1;
              uVar7 = (int)uVar4 >> (uVar4 & 0xf8);
              iVar3 = iVar3 + 1;
              param_5 = param_5 + ((int)uVar4 >> 3);
            } while (iVar3 <= param_3);
            param_2 = param_2 + 1;
          } while (param_2 <= param_4);
          return;
        case 2:
          do {
            while (iVar3 = param_1, param_3 < param_1) {
              param_2 = param_2 + 1;
              if (param_4 < param_2) {
                return;
              }
            }
            do {
              iVar9 = (*pcVar8)(param_6,iVar3,param_2);
              *param_5 = (byte)(iVar9 << (uVar7 * -2 + 6 & 0xff)) |
                         (byte)(0xff3f >> ((uVar7 & 0x7f) << 1)) & *param_5;
              uVar4 = uVar7 + 1;
              uVar7 = (int)uVar4 >> (uVar4 & 0xfc);
              iVar3 = iVar3 + 1;
              param_5 = param_5 + ((int)uVar4 >> 2);
            } while (iVar3 <= param_3);
            param_2 = param_2 + 1;
          } while (param_2 <= param_4);
          return;
        case 3:
        case 4:
          for (iVar9 = param_1; iVar9 <= param_3; iVar9 = iVar9 + 1) {
            iVar10 = (*pcVar8)(param_6,iVar9,param_2);
            *param_5 = (byte)(iVar10 << (uVar7 * -4 + 4 & 0xff)) |
                       (byte)(0xf << (uVar7 << 2)) & *param_5;
            param_5 = param_5 + uVar7;
            uVar7 = uVar7 ^ 1;
          }
          break;
        case 5:
        case 6:
        case 7:
        case 8:
          for (iVar9 = param_1; iVar9 <= param_3; iVar9 = iVar9 + 1) {
            bVar1 = (*pcVar8)(param_6,iVar9,param_2);
            *param_5 = bVar1;
            param_5 = param_5 + 1;
          }
        }
        param_2 = param_2 + 1;
      } while (param_2 <= param_4);
      return;
    }
    iVar10 = param_1;
    if (iVar9 == 2) {
      for (; iVar10 <= param_3; iVar10 = iVar10 + 1) {
        uVar2 = (*pcVar8)(param_6,iVar10,param_2);
        *(undefined2 *)param_5 = uVar2;
        param_5 = param_5 + 2;
      }
    }
    else if (iVar9 == 4) {
      for (; iVar10 <= param_3; iVar10 = iVar10 + 1) {
        uVar5 = (*pcVar8)(param_6,iVar10,param_2);
        *(undefined4 *)param_5 = uVar5;
        param_5 = param_5 + 4;
      }
    }
    param_2 = param_2 + 1;
  } while (param_2 <= param_4);
  return;
}

// ===== 0802c1cc LCD__DrawBitmapToDev

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void LCD__DrawBitmapToDev
               (int param_1,int param_2,int param_3,int param_4,uint param_5,uint param_6,
               int *param_7)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  int iStack_28;
  
  if (*(int *)(DAT_0802c3e4 + 8) == 0) {
    return;
  }
  iVar3 = *(int *)(DAT_0802c3e4 + 4);
  bVar15 = (param_6 | param_5) == 1;
  iVar7 = *DAT_0802c3e8;
  uVar10 = **(undefined4 **)(iVar7 + 0x3c);
  iStack_28 = param_4;
  if ((param_6 == 1) && ((*(short *)(iVar7 + 0xe) - param_2) + 1 < param_4)) {
    iStack_28 = (*(short *)(iVar7 + 0xe) - param_2) + 1;
  }
  iVar11 = 0;
  iVar12 = 0;
  if (bVar15) {
    if (param_7 == (int *)0x0) goto joined_r0x0802c23e;
    if ((param_7[3] == iVar3) && (iVar8 = param_7[1], iVar8 < *(short *)(iVar7 + 10) - param_2)) {
      iVar11 = *param_7;
      *(int *)(DAT_0802c3e4 + 4) = param_7[2];
      iVar12 = iVar8;
    }
  }
  else if (param_7 == (int *)0x0) goto joined_r0x0802c23e;
  param_7[3] = iVar3;
  param_7[2] = iVar3;
  param_7[1] = 0;
  *param_7 = 0;
joined_r0x0802c23e:
  do {
    while( true ) {
      pcVar1 = DAT_0802c3e4;
      DAT_0802c3e4 = pcVar1;
      if (iStack_28 <= iVar12) {
        **(undefined4 **)(*DAT_0802c3e8 + 0x3c) = uVar10;
        return;
      }
      uVar4 = (**(code **)(pcVar1 + 8))();
      if (uVar4 == 0) break;
      uVar5 = (**(code **)(pcVar1 + 8))();
      iVar3 = (**(code **)(DAT_0802c3e4 + 8))();
      if (*DAT_0802c3e4 == '\0') {
        LCD_Index2Color_M565(uVar5 | iVar3 << 8);
      }
      else {
        LCD_Index2Color_565();
      }
      uVar6 = LCD__SetColorIndex();
      if (param_7 != (int *)0x0) {
        param_7[2] = *(int *)(DAT_0802c3e4 + 4) + -3;
        *param_7 = iVar11;
        param_7[1] = iVar12;
      }
      **(undefined4 **)(*DAT_0802c3e8 + 0x3c) = uVar6;
      do {
        iVar3 = iVar11 + uVar4;
        if (param_3 < (int)(iVar11 + uVar4)) {
          iVar3 = param_3;
        }
        uVar4 = uVar4 - (iVar3 - iVar11) & 0xff;
        if (bVar15) {
          LCD_DrawVLine(param_1 + iVar11,iVar12 + param_2,iVar3 + param_1 + -1);
        }
        else {
          iVar8 = param_6 * iVar12 + param_2;
          iVar7 = param_5 * iVar11 + param_1;
          LCD_FillRect(iVar7,iVar8,param_5 * (iVar3 - iVar11) + iVar7 + -1,iVar8 + param_6 + -1);
        }
        iVar11 = iVar3;
        if (iVar3 == param_3) {
          iVar11 = 0;
          iVar12 = iVar12 + 1;
        }
      } while (uVar4 != 0);
    }
    cVar2 = (**(code **)(pcVar1 + 8))();
    do {
      uVar4 = (**(code **)(pcVar1 + 8))();
      iVar3 = (**(code **)(pcVar1 + 8))();
      if (*pcVar1 == '\0') {
        LCD_Index2Color_M565(uVar4 | iVar3 << 8);
        uVar6 = LCD__SetColorIndex();
      }
      else {
        LCD_Index2Color_565();
        uVar6 = LCD__SetColorIndex();
      }
      iVar3 = param_1 + iVar11;
      if (bVar15) {
        iVar9 = iVar12 + param_2;
        iVar8 = *DAT_0802c3e8;
        iVar13 = (int)*(short *)(iVar8 + 10);
        bVar16 = SBORROW4(iVar9,iVar13);
        iVar7 = iVar9 - iVar13;
        if (iVar13 <= iVar9) {
          bVar16 = SBORROW4(iVar3,(int)*(short *)(iVar8 + 8));
          iVar7 = iVar3 - *(short *)(iVar8 + 8);
        }
        bVar14 = iVar7 < 0;
        if (bVar14 == bVar16) {
          bVar16 = SBORROW4((int)*(short *)(iVar8 + 0xc),iVar3);
          bVar14 = *(short *)(iVar8 + 0xc) - iVar3 < 0;
        }
        if (bVar14 == bVar16) {
          (**(code **)(*(int *)(*(int *)(DAT_0802c3ec + (uint)*(byte *)(iVar8 + 0x11) * 4) + 0xc) +
                      0x18))();
        }
      }
      else {
        LCD__SetColorIndexPtr(uVar6);
        iVar7 = param_6 * iVar12 + param_2;
        iVar3 = param_5 * iVar11 + param_1;
        LCD_FillRect(iVar3,iVar7,param_5 + iVar3 + -1,iVar7 + param_6 + -1);
      }
      iVar11 = iVar11 + 1;
      if (param_3 <= iVar11) {
        iVar11 = 0;
        iVar12 = iVar12 + 1;
        if (iStack_28 <= iVar12) break;
      }
      cVar2 = cVar2 + -1;
    } while (cVar2 != '\0');
  } while( true );
}

// ===== 0802c3f0 LCD_Index2Color_565

uint LCD_Index2Color_565(uint param_1)

{
  return (uint)CONCAT12(*(undefined1 *)(DAT_0802c414 + (param_1 & 0x1f)),
                        CONCAT11(*(undefined1 *)(DAT_0802c418 + ((param_1 & 0x7ff) >> 5)),
                                 *(undefined1 *)(DAT_0802c414 + ((param_1 & 0xffff) >> 0xb))));
}

// ===== 0802c41c LCD_Index2Color_M565

uint LCD_Index2Color_M565(uint param_1)

{
  return (uint)CONCAT12(*(undefined1 *)(DAT_0802c440 + ((param_1 & 0xffff) >> 0xb)),
                        CONCAT11(*(undefined1 *)(DAT_0802c444 + ((param_1 & 0x7ff) >> 5)),
                                 *(undefined1 *)(DAT_0802c440 + (param_1 & 0x1f))));
}

