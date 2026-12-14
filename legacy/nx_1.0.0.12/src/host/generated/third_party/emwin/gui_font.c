/*
 * generated/third_party/emwin/gui_font.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802d7d4 .. 0x0802e470
 */
#include "ghidra_types.h"

// ===== 0802d7d4 GUI__DispCharMono

void GUI__DispCharMono(uint param_1)

{
  int *piVar1;
  undefined1 uVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  ushort *puVar7;
  int *piVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  bool bVar16;
  bool bVar17;
  
  iVar4 = *DAT_0802d908;
  iVar5 = (int)*(short *)(iVar4 + 0x22);
  iVar11 = (int)*(short *)(iVar4 + 0x24);
  piVar8 = *(int **)(*(int *)(iVar4 + 0x1c) + 0x1c);
  uVar6 = (uint)*(ushort *)(piVar8 + 3);
  bVar17 = param_1 <= uVar6;
  bVar16 = uVar6 == param_1;
  if (!bVar17 || bVar16) {
    bVar17 = *(ushort *)((int)piVar8 + 0xe) <= param_1;
    bVar16 = param_1 == *(ushort *)((int)piVar8 + 0xe);
  }
  if (bVar17 && !bVar16) {
    iVar10 = piVar8[1];
    puVar7 = (ushort *)piVar8[2];
    if (puVar7 == (ushort *)0x0) goto LAB_0802d8f4;
    uVar6 = (uint)*puVar7;
    bVar17 = param_1 <= uVar6;
    bVar16 = uVar6 == param_1;
    if (!bVar17 || bVar16) {
      bVar17 = puVar7[1] <= param_1;
      bVar16 = param_1 == puVar7[1];
    }
    if (bVar17 && !bVar16) goto LAB_0802d8f4;
    psVar3 = (short *)(*(int *)(puVar7 + 2) + (param_1 - uVar6 & 0xffff) * 4);
    iVar13 = (int)*psVar3;
    iVar12 = (int)psVar3[1];
  }
  else {
    iVar13 = param_1 - uVar6;
    iVar12 = -1;
    iVar10 = *piVar8;
  }
  if (iVar13 != -1) {
    uVar6 = (uint)*(byte *)(*(int *)(iVar4 + 0x1c) + 0x18);
    uVar14 = (uint)*(byte *)(piVar8 + 4);
    uVar9 = (uint)*(short *)(iVar4 + 0x2a);
    iVar15 = uVar6 * *(byte *)((int)piVar8 + 0x12);
    uVar2 = LCD__CallDriver(uVar9);
    iVar4 = *(int *)(*DAT_0802d908 + 0x1c);
    LCD_DrawBitmap(iVar5,iVar11,uVar14,uVar6,*(undefined1 *)(iVar4 + 0x1a),
                   *(undefined1 *)(iVar4 + 0x1b),1,*(undefined1 *)((int)piVar8 + 0x12),
                   iVar13 * iVar15 + iVar10,*(undefined4 *)(*DAT_0802d908 + 0x38));
    if (iVar12 != -1) {
      LCD__CallDriver(uVar9 | 2);
      iVar4 = *(int *)(*DAT_0802d908 + 0x1c);
      LCD_DrawBitmap(iVar5,iVar11,uVar14,uVar6,*(undefined1 *)(iVar4 + 0x1a),
                     *(undefined1 *)(iVar4 + 0x1b),1,*(undefined1 *)((int)piVar8 + 0x12),
                     iVar12 * iVar15 + iVar10,*(undefined4 *)(*DAT_0802d908 + 0x38));
    }
    piVar1 = DAT_0802d908;
    if ((*(byte *)(*(int *)(*DAT_0802d908 + 0x1c) + 0x18) <
         *(byte *)(*(int *)(*DAT_0802d908 + 0x1c) + 0x19)) && (uVar9 != 2)) {
      LCD__CallDriver(uVar9 ^ 4);
      iVar4 = *(int *)(*piVar1 + 0x1c);
      LCD_FillRect(iVar5,(uint)*(byte *)(iVar4 + 0x18) * (uint)*(byte *)(iVar4 + 0x1b) + iVar11,
                   uVar14 * *(byte *)(iVar4 + 0x1a) + iVar5,(uint)*(byte *)(iVar4 + 0x19) + iVar11);
    }
    LCD__CallDriver(uVar2);
  }
LAB_0802d8f4:
  *(ushort *)(*DAT_0802d908 + 0x22) =
       *(short *)(*DAT_0802d908 + 0x22) + (ushort)*(byte *)((int)piVar8 + 0x11);
  return;
}

// ===== 0802d90c GUI_MEMDEV__DrawBitLine

void GUI_MEMDEV__DrawBitLine(undefined4 param_1,int param_2,int param_3,int param_4,int param_5)

{
  uint *puVar1;
  int *piVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint *puVar9;
  int iVar10;
  int local_30;
  int *local_2c;
  undefined4 local_28;
  
  piVar2 = DAT_0802da30;
  local_2c = (int *)GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802da30 + 0x98));
  local_30 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar2 + 0x98));
  puVar9 = (uint *)((param_3 - *(short *)(local_30 + 6)) * *(int *)(local_30 + 0xc) +
                    local_30 + 0x18 + param_2 * 4 + *(short *)(local_30 + 4) * -4);
  GUI_ALLOC_UnlockH(&local_30);
  uVar8 = (param_4 - param_2) + 1;
  iVar10 = local_2c[3];
  uVar7 = **(uint **)(*piVar2 + 0x3c);
  if (local_2c[5] != 0) {
    local_28 = GUI_ALLOC_LockH();
    local_30 = (param_5 - param_3) + 1;
    GUI__DrawPixelsRepeat(local_28,param_2,param_3,uVar8);
    GUI_ALLOC_UnlockH(&local_28);
  }
  for (; param_3 <= param_5; param_3 = param_3 + 1) {
    if ((*(byte *)(*piVar2 + 0x10) & 1) == 0) {
      if (0 < (int)uVar8) {
        puVar4 = puVar9;
        uVar3 = uVar8;
        if (uVar8 < 0x80000000) {
          if ((int)uVar8 < 2) {
            uVar3 = 1;
          }
          puVar4 = puVar9 + -1;
          if ((uVar3 & 1) != 0) {
            *puVar9 = uVar7;
            puVar4 = puVar9;
          }
          for (iVar6 = (int)uVar3 >> 1; iVar6 != 0; iVar6 = iVar6 + -1) {
            puVar4[1] = uVar7;
            puVar4 = puVar4 + 2;
            *puVar4 = uVar7;
          }
        }
        else {
          do {
            *puVar4 = uVar7;
            uVar3 = uVar3 - 1;
            puVar4 = puVar4 + 1;
          } while (uVar3 != 0);
        }
      }
    }
    else {
      uVar3 = (**(code **)(*(int *)(*local_2c + 0x10) + 8))();
      if ((int)uVar8 < 2) {
        uVar5 = 1;
      }
      else {
        uVar5 = uVar8;
      }
      puVar4 = puVar9 + -1;
      if ((uVar5 & 1) != 0) {
        *puVar9 = *puVar9 ^ uVar3;
        puVar4 = puVar9;
      }
      for (iVar6 = (int)uVar5 >> 1; iVar6 != 0; iVar6 = iVar6 + -1) {
        puVar1 = puVar4 + 1;
        puVar4 = puVar4 + 2;
        *puVar1 = *puVar1 ^ uVar3;
        *puVar4 = *puVar4 ^ uVar3;
      }
    }
    puVar9 = (uint *)((int)puVar9 + iVar10);
  }
  GUI_ALLOC_UnlockH(&local_2c);
  return;
}

// ===== 0802da34 GUI_MEMDEV__FillRect

void GUI_MEMDEV__FillRect(int param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  ushort *puVar5;
  ushort *puVar6;
  int iVar7;
  int local_30;
  int local_2c;
  int local_28 [2];
  
  piVar1 = DAT_0802db48;
  local_2c = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802db48 + 0x98));
  local_30 = 0;
  if (*(int *)(local_2c + 0x14) != 0) {
    local_30 = GUI_ALLOC_LockH();
  }
  local_28[0] = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar6 = (ushort *)
           ((param_3 - *(short *)(local_28[0] + 6)) * *(int *)(local_28[0] + 0xc) +
            local_28[0] + 0x18 + param_2 * 2 + *(short *)(local_28[0] + 4) * -2);
  GUI_ALLOC_UnlockH(local_28);
  iVar7 = *(int *)(local_2c + 0xc);
  iVar3 = *piVar1;
  if ((*(byte *)(iVar3 + 0x10) & 1) == 0) {
    uVar2 = (ushort)**(undefined4 **)(iVar3 + 0x3c);
    if (local_30 == 0) {
      uVar4 = (param_4 - param_3) + 1;
      if (uVar4 < 0x80000000) {
        if ((int)uVar4 < 2) {
          uVar4 = 1;
        }
        if ((uVar4 & 1) != 0) {
          *puVar6 = uVar2;
          puVar6 = (ushort *)((int)puVar6 + iVar7);
        }
        for (iVar3 = (int)uVar4 >> 1; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar6 = uVar2;
          puVar5 = (ushort *)((int)puVar6 + iVar7);
          puVar6 = (ushort *)((int)puVar5 + iVar7);
          *puVar5 = uVar2;
        }
      }
      else {
        do {
          *puVar6 = uVar2;
          puVar6 = (ushort *)((int)puVar6 + iVar7);
          uVar4 = uVar4 - 1;
        } while (uVar4 != 0);
      }
    }
    else {
      do {
        (*(code *)**(undefined4 **)(local_30 + 8))(local_30,param_2,param_3);
        *puVar6 = uVar2;
        param_3 = param_3 + 1;
        puVar6 = (ushort *)((int)puVar6 + iVar7);
      } while (param_3 <= param_4);
    }
  }
  else {
    uVar2 = (**(code **)(*(int *)(param_1 + 0x10) + 8))();
    do {
      if (local_30 != 0) {
        (*(code *)**(undefined4 **)(local_30 + 8))(local_30,param_2,param_3);
      }
      param_3 = param_3 + 1;
      *puVar6 = *puVar6 ^ uVar2;
      puVar6 = (ushort *)((int)puVar6 + *(int *)(local_2c + 0xc));
    } while (param_3 <= param_4);
  }
  GUI_ALLOC_UnlockH(&local_2c);
  if (local_30 != 0) {
    GUI_ALLOC_UnlockH(&local_30);
  }
  return;
}

// ===== 0802db4c GUI_MEMDEV__DrawHLine

void GUI_MEMDEV__DrawHLine(int param_1,int param_2,uint param_3)

{
  int *piVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  bool bVar11;
  
  iVar4 = DAT_0802dc48;
  piVar1 = DAT_0802dc44;
  if (param_3 == 0) {
    return;
  }
  iVar3 = *DAT_0802dc44;
  iVar8 = (int)*(short *)(iVar3 + 10);
  bVar11 = SBORROW4(iVar8,param_2);
  iVar9 = iVar8 - param_2;
  if (iVar8 <= param_2) {
    iVar8 = (int)*(short *)(iVar3 + 0xe);
    bVar11 = SBORROW4(param_2,iVar8);
    iVar9 = param_2 - iVar8;
  }
  if (iVar8 != param_2 && iVar9 < 0 == bVar11) {
    return;
  }
  iVar8 = (int)*(short *)(iVar3 + 8);
  bVar11 = SBORROW4(iVar8,param_1);
  iVar9 = iVar8 - param_1;
  if (iVar8 <= param_1) {
    iVar8 = (int)*(short *)(iVar3 + 0xc);
    bVar11 = SBORROW4(param_1,iVar8);
    iVar9 = param_1 - iVar8;
  }
  if (iVar8 != param_1 && iVar9 < 0 == bVar11) {
    return;
  }
  if (0xe < param_3) {
    iVar4 = *(int *)(DAT_0802dc48 + (uint)*(byte *)(iVar3 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0802dba4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)(iVar4 + 0xc) + 0x18))
              (iVar4,param_1,param_2,**(undefined4 **)(iVar3 + 0x3c));
    return;
  }
  uVar5 = LCD_Index2Color(**(undefined4 **)(iVar3 + 0x3c));
  uVar6 = LCD_GetPixelColor(param_1,param_2);
  puVar2 = DAT_0802dc4c;
  if (uVar6 >> 0x18 == 0xff) {
    uVar10 = uVar5 >> 0x18;
    if (uVar10 == 0) {
      uVar6 = (uVar5 & 0xffffff | param_3 * -0x11000000 - 0x1000000) & *DAT_0802dc4c;
    }
    else if (uVar10 < 0xff) {
      iVar9 = param_3 * -0x11 + 0xff;
      uVar6 = (uVar5 & 0xffffff |
              (iVar9 + (uint)((ulonglong)DAT_0802dc50 * (ulonglong)((0xff - iVar9) * uVar10) >> 0x27
                             )) * 0x1000000) & *DAT_0802dc4c;
    }
  }
  else {
    uVar6 = (*(code *)*DAT_0802dc54)(uVar5,uVar6,param_3 * 0x11 & 0xff);
    uVar6 = uVar6 & *puVar2;
  }
  uVar7 = LCD__SetColorIndex(uVar6);
  iVar4 = *(int *)(iVar4 + (uint)*(byte *)(*piVar1 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0802dc40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar4 + 0xc) + 0x18))(iVar4,param_1,param_2,uVar7);
  return;
}

// ===== 0802db52 GUI_MEMDEV__DrawHLine_body

void GUI_MEMDEV__DrawHLine_body(int param_1,int param_2,uint param_3)

{
  int *piVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  uint uVar10;
  bool bVar11;
  
  iVar2 = DAT_0802dc48;
  piVar1 = DAT_0802dc44;
  iVar4 = *DAT_0802dc44;
  iVar9 = (int)*(short *)(iVar4 + 10);
  bVar11 = SBORROW4(iVar9,param_2);
  iVar5 = iVar9 - param_2;
  if (iVar9 <= param_2) {
    iVar9 = (int)*(short *)(iVar4 + 0xe);
    bVar11 = SBORROW4(param_2,iVar9);
    iVar5 = param_2 - iVar9;
  }
  if (iVar9 != param_2 && iVar5 < 0 == bVar11) {
    return;
  }
  iVar9 = (int)*(short *)(iVar4 + 8);
  bVar11 = SBORROW4(iVar9,param_1);
  iVar5 = iVar9 - param_1;
  if (iVar9 <= param_1) {
    iVar9 = (int)*(short *)(iVar4 + 0xc);
    bVar11 = SBORROW4(param_1,iVar9);
    iVar5 = param_1 - iVar9;
  }
  if (iVar9 != param_1 && iVar5 < 0 == bVar11) {
    return;
  }
  if (0xe < param_3) {
    iVar5 = *(int *)(DAT_0802dc48 + (uint)*(byte *)(iVar4 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0802dba4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)(iVar5 + 0xc) + 0x18))
              (iVar5,param_1,param_2,**(undefined4 **)(iVar4 + 0x3c));
    return;
  }
  uVar6 = LCD_Index2Color(**(undefined4 **)(iVar4 + 0x3c));
  uVar7 = LCD_GetPixelColor(param_1,param_2);
  puVar3 = DAT_0802dc4c;
  if (uVar7 >> 0x18 == 0xff) {
    uVar10 = uVar6 >> 0x18;
    if (uVar10 == 0) {
      uVar7 = (uVar6 & 0xffffff | param_3 * -0x11000000 - 0x1000000) & *DAT_0802dc4c;
    }
    else if (uVar10 < 0xff) {
      iVar5 = param_3 * -0x11 + 0xff;
      uVar7 = (uVar6 & 0xffffff |
              (iVar5 + (uint)((ulonglong)DAT_0802dc50 * (ulonglong)((0xff - iVar5) * uVar10) >> 0x27
                             )) * 0x1000000) & *DAT_0802dc4c;
    }
  }
  else {
    uVar7 = (*(code *)*DAT_0802dc54)(uVar6,uVar7,param_3 * 0x11 & 0xff);
    uVar7 = uVar7 & *puVar3;
  }
  uVar8 = LCD__SetColorIndex(uVar7);
  iVar5 = *(int *)(iVar2 + (uint)*(byte *)(*piVar1 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x0802dc40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar5 + 0xc) + 0x18))(iVar5,param_1,param_2,uVar8);
  return;
}

// ===== 0802dc58 LCD_GetPixelColor

void LCD_GetPixelColor(void)

{
  LCD_GetPixelIndex();
  LCD_Index2Color();
  return;
}

// ===== 0802dc68 LCD_GetPixelIndex

undefined4 LCD_GetPixelIndex(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  bool bVar6;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  iVar2 = DAT_0802dcc4;
  piVar1 = DAT_0802dcc0;
  iVar3 = *(int *)(DAT_0802dcc4 + (uint)*(byte *)(*DAT_0802dcc0 + 0x11) * 4);
  (**(code **)(*(int *)(iVar3 + 0xc) + 0x30))(iVar3,&local_20);
  iVar4 = (int)local_20;
  bVar6 = SBORROW4(iVar4,param_1);
  iVar3 = iVar4 - param_1;
  if (iVar4 <= param_1) {
    iVar4 = (int)local_1c;
    bVar6 = SBORROW4(param_1,iVar4);
    iVar3 = param_1 - iVar4;
  }
  if (iVar4 == param_1 || iVar3 < 0 != bVar6) {
    iVar4 = (int)local_1e;
    bVar6 = SBORROW4(iVar4,param_2);
    iVar3 = iVar4 - param_2;
    if (iVar4 <= param_2) {
      iVar4 = (int)local_1a;
      bVar6 = SBORROW4(param_2,iVar4);
      iVar3 = param_2 - iVar4;
    }
    if (iVar4 == param_2 || iVar3 < 0 != bVar6) {
      iVar3 = *(int *)(iVar2 + (uint)*(byte *)(*piVar1 + 0x11) * 4);
      uVar5 = (**(code **)(*(int *)(iVar3 + 0xc) + 0x14))(iVar3,param_1,param_2);
      return uVar5;
    }
  }
  return 0;
}

// ===== 0802dfc8 GUI_MEMDEV__DrawVLine

void GUI_MEMDEV__DrawVLine(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  uint *puVar5;
  uint uVar6;
  int iVar7;
  int iStack_28;
  int *piStack_24;
  int iStack_20;
  
  piVar1 = DAT_0802e0c4;
  piStack_24 = (int *)GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802e0c4 + 0x98));
  iStack_28 = 0;
  if (piStack_24[5] != 0) {
    iStack_28 = GUI_ALLOC_LockH();
  }
  iStack_20 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x98));
  puVar5 = (uint *)((param_3 - *(short *)(iStack_20 + 6)) * *(int *)(iStack_20 + 0xc) +
                    iStack_20 + 0x18 + param_2 * 4 + *(short *)(iStack_20 + 4) * -4);
  GUI_ALLOC_UnlockH(&iStack_20);
  iVar3 = *piVar1;
  iVar7 = piStack_24[3];
  uVar6 = **(uint **)(iVar3 + 0x3c);
  if ((*(byte *)(iVar3 + 0x10) & 1) == 0) {
    if (iStack_28 == 0) {
      uVar2 = (param_4 - param_3) + 1;
      if (uVar2 < 0x80000000) {
        if ((int)uVar2 < 2) {
          uVar2 = 1;
        }
        if ((uVar2 & 1) != 0) {
          *puVar5 = uVar6;
          puVar5 = (uint *)((int)puVar5 + iVar7);
        }
        for (iVar3 = (int)uVar2 >> 1; iVar3 != 0; iVar3 = iVar3 + -1) {
          puVar4 = (uint *)((int)puVar5 + iVar7);
          *puVar5 = uVar6;
          puVar5 = (uint *)((int)puVar4 + iVar7);
          *puVar4 = uVar6;
        }
      }
      else {
        do {
          *puVar5 = uVar6;
          puVar5 = (uint *)((int)puVar5 + iVar7);
          uVar2 = uVar2 - 1;
        } while (uVar2 != 0);
      }
    }
    else {
      do {
        (*(code *)**(undefined4 **)(iStack_28 + 8))(iStack_28,param_2,param_3);
        *puVar5 = uVar6;
        param_3 = param_3 + 1;
        puVar5 = (uint *)((int)puVar5 + iVar7);
      } while (param_3 <= param_4);
    }
  }
  else {
    uVar6 = (**(code **)(*(int *)(*piStack_24 + 0x10) + 8))();
    do {
      if (iStack_28 != 0) {
        (*(code *)**(undefined4 **)(iStack_28 + 8))(iStack_28,param_2,param_3);
      }
      param_3 = param_3 + 1;
      *puVar5 = *puVar5 ^ uVar6;
      puVar5 = (uint *)((int)puVar5 + piStack_24[3]);
    } while (param_3 <= param_4);
  }
  GUI_ALLOC_UnlockH(&piStack_24);
  if (iStack_28 != 0) {
    GUI_ALLOC_UnlockH(&iStack_28);
  }
  return;
}

// ===== 0802e0c8 GUI_MEMDEV__DrawBitmap16

void GUI_MEMDEV__DrawBitmap16(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  ushort *puVar1;
  int *piVar2;
  int *piVar3;
  ushort uVar4;
  ushort *puVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  ushort *puVar9;
  int iVar10;
  uint uVar11;
  int local_40;
  int local_3c;
  undefined4 local_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int local_28;
  
  piVar2 = DAT_0802e1bc;
  uVar11 = **(uint **)(*DAT_0802e1bc + 0x3c);
  iStack_34 = param_1;
  iStack_30 = param_2;
  iStack_2c = param_3;
  local_28 = param_4;
  local_3c = GUI_ALLOC_LockH(*(undefined4 *)(*DAT_0802e1bc + 0x98));
  local_40 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar2 + 0x98));
  puVar9 = (ushort *)
           ((param_3 - *(short *)(local_40 + 6)) * *(int *)(local_40 + 0xc) + local_40 + 0x18 +
            param_2 * 2 + *(short *)(local_40 + 4) * -2);
  GUI_ALLOC_UnlockH(&local_40);
  iVar10 = *(int *)(local_3c + 0xc);
  uVar8 = (local_28 - param_2) + 1;
  piVar2 = DAT_0802e1bc;
  if (*(int *)(local_3c + 0x14) != 0) {
    local_38 = GUI_ALLOC_LockH();
    local_40 = (param_5 - param_3) + 1;
    GUI__DrawPixelsRepeat(local_38,param_2,param_3,uVar8);
    GUI_ALLOC_UnlockH(&local_38);
    piVar2 = DAT_0802e1bc;
  }
  for (; piVar3 = DAT_0802e1bc, param_3 <= param_5; param_3 = param_3 + 1) {
    if ((*(byte *)(*DAT_0802e1bc + 0x10) & 1) == 0) {
      DAT_0802e1bc = piVar2;
      GUI__memset16(puVar9,uVar11 & 0xffff,uVar8);
    }
    else {
      DAT_0802e1bc = piVar2;
      uVar4 = (**(code **)(*(int *)(param_1 + 0x10) + 8))();
      if ((int)uVar8 < 2) {
        uVar6 = 1;
      }
      else {
        uVar6 = uVar8;
      }
      puVar5 = puVar9 + -1;
      if ((uVar6 & 1) != 0) {
        *puVar9 = *puVar9 ^ uVar4;
        puVar5 = puVar9;
      }
      for (iVar7 = (int)uVar6 >> 1; iVar7 != 0; iVar7 = iVar7 + -1) {
        puVar1 = puVar5 + 1;
        puVar5 = puVar5 + 2;
        *puVar1 = *puVar1 ^ uVar4;
        *puVar5 = *puVar5 ^ uVar4;
      }
    }
    puVar9 = (ushort *)((int)puVar9 + iVar10);
    piVar2 = DAT_0802e1bc;
    DAT_0802e1bc = piVar3;
  }
  DAT_0802e1bc = piVar2;
  GUI_ALLOC_UnlockH(&local_3c);
  return;
}

// ===== 0802e1c0 GUI__memset16

void GUI__memset16(int *param_1,int param_2,uint param_3)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  piVar2 = param_1;
  if (((uint)param_1 & 2) != 0) {
    piVar2 = (int *)((int)param_1 + 2);
    *(short *)param_1 = (short)param_2;
    param_3 = param_3 - 1;
  }
  uVar4 = param_3 >> 1;
  if (uVar4 != 0) {
    iVar1 = param_2 * 0x10001;
    piVar3 = piVar2;
    if (3 < uVar4) {
      *piVar2 = iVar1;
      uVar4 = uVar4 - 4;
      piVar2[1] = iVar1;
      piVar3 = piVar2 + 4;
      piVar2[2] = iVar1;
      piVar2[3] = iVar1;
      if (3 < (int)uVar4) {
        iVar5 = (int)(-uVar4 + ((uint)((int)-uVar4 >> 0x1f) >> 0x1e)) >> 2;
        iVar6 = -iVar5;
        piVar2 = piVar3;
        if (iVar5 != 0 && -1 < iVar6) {
          do {
            *piVar2 = iVar1;
            iVar6 = iVar6 + -1;
            piVar2[1] = iVar1;
            piVar2[2] = iVar1;
            piVar2[3] = iVar1;
            piVar2 = piVar2 + 4;
          } while (iVar6 != 0);
          piVar3 = piVar3 + iVar5 * -4;
          uVar4 = uVar4 + iVar5 * 4;
        }
      }
    }
    piVar2 = piVar3;
    if ((int)uVar4 < 1) {
      for (; uVar4 != 0; uVar4 = uVar4 - 1) {
        *piVar2 = iVar1;
        piVar2 = piVar2 + 1;
      }
    }
    else {
      piVar2 = piVar3 + -1;
      if ((uVar4 & 1) != 0) {
        *piVar3 = iVar1;
        piVar2 = piVar3;
      }
      for (iVar6 = (int)uVar4 >> 1; iVar6 != 0; iVar6 = iVar6 + -1) {
        piVar2[1] = iVar1;
        piVar2 = piVar2 + 2;
        *piVar2 = iVar1;
      }
      piVar2 = piVar3 + uVar4;
    }
  }
  if ((param_3 & 1) != 0) {
    *(short *)piVar2 = (short)param_2;
  }
  return;
}

// ===== 0802e268 GUIPROP_DispChar

/* proportional font character */

void GUIPROP_DispChar(uint param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  ushort *puVar8;
  byte *pbVar9;
  int iVar10;
  bool bVar11;
  bool bVar12;
  
  piVar4 = DAT_0802e354;
  iVar10 = (int)*(short *)(*DAT_0802e354 + 0x2a);
  puVar8 = *(ushort **)(*(int *)(*DAT_0802e354 + 0x1c) + 0x1c);
  if (puVar8 == (ushort *)0x0) {
    return;
  }
  while( true ) {
    bVar12 = param_1 <= *puVar8;
    bVar11 = *puVar8 == param_1;
    if (!bVar12 || bVar11) {
      bVar12 = puVar8[1] <= param_1;
      bVar11 = param_1 == puVar8[1];
    }
    if (!bVar12 || bVar11) break;
    puVar8 = *(ushort **)(puVar8 + 4);
    if (puVar8 == (ushort *)0x0) {
      return;
    }
  }
  if (puVar8 == (ushort *)0x0) {
    return;
  }
  pbVar9 = (byte *)(*(int *)(puVar8 + 2) + (param_1 - *puVar8) * 8);
  uVar5 = LCD__CallDriver(iVar10);
  iVar6 = *piVar4;
  LCD_DrawBitmap((int)*(short *)(iVar6 + 0x22),(int)*(short *)(iVar6 + 0x24),*pbVar9,
                 *(undefined1 *)(*(int *)(iVar6 + 0x1c) + 0x18));
  iVar6 = *(int *)(*piVar4 + 0x1c);
  bVar1 = *(byte *)(iVar6 + 0x19);
  bVar2 = *(byte *)(iVar6 + 0x18);
  if ((uint)bVar2 < (uint)bVar1) {
    bVar3 = *(byte *)(iVar6 + 0x1b);
    if (iVar10 != 2) {
      uVar7 = GUI_GetColor();
      GUI_GetBkColor();
      GUI_SetColor();
      iVar10 = *piVar4;
      LCD_FillRect((int)*(short *)(iVar10 + 0x22),
                   (int)*(short *)(iVar10 + 0x24) + (uint)bVar2 * (uint)bVar3,
                   (uint)*pbVar9 * (uint)*(byte *)(*(int *)(iVar10 + 0x1c) + 0x1b) +
                   (int)*(short *)(iVar10 + 0x22),
                   (int)*(short *)(iVar10 + 0x24) + (uint)bVar1 * (uint)bVar3);
      GUI_SetColor(uVar7);
    }
  }
  LCD__CallDriver(uVar5);
  iVar10 = *piVar4;
  *(ushort *)(iVar10 + 0x22) =
       (ushort)pbVar9[1] * (ushort)*(byte *)(*(int *)(iVar10 + 0x1c) + 0x1a) +
       *(short *)(iVar10 + 0x22);
  return;
}

// ===== 0802e358 GUI__DispCharsProp

void GUI__DispCharsProp(undefined4 param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  undefined *puVar3;
  short sVar4;
  int iVar5;
  ushort *puVar6;
  int iVar7;
  undefined4 uVar8;
  code *pcVar9;
  short sVar10;
  int iVar11;
  int iVar12;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  undefined4 uStack_20;
  int iStack_1c;
  
  puVar3 = PTR_DAT_0802e430;
  iVar11 = 0;
  sVar10 = 0;
  iVar12 = param_2 + -1;
  bVar1 = *(byte *)(*(int *)(*(int *)PTR_DAT_0802e430 + 0x1c) + 0x19);
  bVar2 = *(byte *)(*(int *)(*(int *)PTR_DAT_0802e430 + 0x1c) + 0x1b);
  uStack_20 = param_1;
  iStack_1c = param_2;
  if (-1 < iVar12) {
    do {
      iVar5 = GUI_UC__GetCharCodeInc(&uStack_20);
      puVar6 = (ushort *)
               GUIPROP__FindChar(*(undefined4 *)(*(int *)(*(int *)puVar3 + 0x1c) + 0x1c),iVar5);
      if ((puVar6 != (ushort *)0x0) &&
         (iVar7 = *(int *)(puVar6 + 2) + (iVar5 - (uint)*puVar6) * 0xc,
         iVar7 = (uint)*(byte *)(*(int *)(*(int *)puVar3 + 0x1c) + 0x1a) *
                 ((uint)*(byte *)(iVar7 + 4) + (int)*(char *)(iVar7 + 2)), 0 < iVar7)) {
        iVar11 = iVar11 + iVar7;
      }
      sVar10 = (short)iVar11;
      iVar12 = iVar12 + -1;
    } while (-1 < iVar12);
    if (iVar5 != 0) {
      sVar4 = GUI_UC__GetNumBytesDiff(iVar5);
      sVar10 = sVar10 + sVar4;
    }
  }
  local_28 = *(short *)(*(int *)puVar3 + 0x22);
  local_26 = *(short *)(*(int *)puVar3 + 0x24);
  local_24 = local_28 + sVar10 + -1;
  pcVar9 = (code *)((uint)bVar1 * (uint)bVar2 + -1);
  local_22 = local_26 + (short)pcVar9;
  iVar11 = *(int *)PTR_DAT_0802e434;
  if (iVar11 != 0) {
    pcVar9 = *(code **)(iVar11 + 8);
  }
  if (iVar11 != 0 && pcVar9 != (code *)0x0) {
    (*pcVar9)(&local_28);
  }
  uVar8 = GUI_GetColor();
  if ((*(byte *)(*(int *)puVar3 + 0x2a) & 4) == 0) {
    GUI_GetBkColor();
  }
  else {
    GUI_GetColor();
  }
  GUI_SetColor();
  LCD_FillRect((int)local_28,(int)local_26,(int)local_24,(int)local_22);
  GUI_SetColor(uVar8);
  *PTR_DAT_0802e438 = 1;
  return;
}

// ===== 0802e43c GUIPROP__FindChar

void GUIPROP__FindChar(ushort *param_1,uint param_2)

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

// ===== 0802e458 GUI_UC__GetNumBytesDiff

int GUI_UC__GetNumBytesDiff(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int local_10;
  
  iVar2 = 0;
  local_10 = 0;
  iVar1 = GUI_UC_Encode(param_1,&local_10);
  if (iVar1 < local_10) {
    iVar2 = local_10 - iVar1;
  }
  return iVar2;
}

