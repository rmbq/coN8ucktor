/*
 * generated/third_party/emwin/gui_draw2.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08020650 .. 0x08021748
 */
#include "ghidra_types.h"

// ===== 08020650 GUI__DrawLineEx

void GUI__DrawLineEx(int param_1,int param_2,int param_3,int param_4,int *param_5)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  code *pcVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int unaff_r11;
  int iVar12;
  bool bVar13;
  bool bVar14;
  
  iVar10 = DAT_080209e0;
  piVar2 = DAT_080209dc;
  iVar8 = param_3 - param_1;
  iVar11 = param_4 - param_2;
  iVar9 = *param_5;
  if (iVar8 == 0 && iVar11 == 0) {
    LCD_DrawPixel(param_1,param_2,param_3,param_4);
    return;
  }
  if (iVar8 < 1) {
    iVar3 = -iVar8;
  }
  else {
    iVar3 = iVar8;
  }
  if (iVar11 < 1) {
    iVar6 = -iVar11;
  }
  else {
    iVar6 = iVar11;
  }
  bVar13 = iVar3 < iVar6;
  iVar6 = param_3;
  iVar3 = iVar8;
  iVar12 = param_1;
  if (bVar13) {
    iVar6 = param_4;
    param_4 = param_3;
    iVar3 = iVar11;
    iVar12 = param_2;
    param_2 = param_1;
    iVar11 = iVar8;
  }
  if (iVar3 < 1) {
    iVar8 = -iVar3;
  }
  else {
    iVar8 = iVar3;
  }
  if (iVar8 == iVar3) {
    iVar4 = 1;
    iVar8 = iVar6;
    iVar6 = iVar12;
    param_4 = param_2;
  }
  else {
    iVar3 = -iVar3;
    iVar11 = -iVar11;
    iVar4 = -1;
    iVar8 = iVar12;
  }
  iVar12 = *DAT_080209dc;
  if (iVar11 != 0) {
    iVar8 = iVar3 - (iVar3 >> 0x1f);
    unaff_r11 = iVar3 / 2;
  }
  if (iVar11 < 0) {
    unaff_r11 = -unaff_r11;
  }
  if (iVar11 == 0) {
    if (!bVar13) {
      if (*(char *)(iVar12 + 0x1a) == '\0') {
                    /* WARNING: Could not recover jumptable at 0x08020854. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)**(undefined4 **)(iVar12 + 0x9c))(iVar6,param_4);
        return;
      }
      iVar8 = 0;
      iVar11 = iVar9;
      if (-1 < iVar3) {
        do {
          iVar11 = iVar9 + 1;
          cVar1 = *(char *)(*piVar2 + 0x1a);
          if (cVar1 == '\x01') {
            if ((iVar9 + 6) % 0x10 < 0xc) goto LAB_080208a8;
LAB_0802089a:
            (**(code **)(*(int *)(*piVar2 + 0x9c) + 4))(iVar6 + iVar8,param_4);
          }
          else {
            if (cVar1 == '\x02') {
              if (iVar9 % 4 < 2) goto LAB_080208a8;
              goto LAB_0802089a;
            }
            if (cVar1 == '\x03') {
              iVar12 = (int)((ulonglong)((longlong)iVar10 * (longlong)iVar9) >> 0x20);
              iVar9 = iVar9 + ((iVar12 >> 3) - (iVar12 >> 0x1f)) * -0x14;
              if ((iVar9 < 0xc) || (iVar9 - 0x10U < 2)) goto LAB_080208a8;
              goto LAB_0802089a;
            }
            if (cVar1 != '\x04') goto LAB_0802089a;
            iVar12 = (int)((ulonglong)((longlong)DAT_080209e4 * (longlong)iVar9) >> 0x20);
            uVar5 = iVar9 + ((iVar12 >> 2) - (iVar12 >> 0x1f)) * -0x18;
            if (0xb < (int)uVar5) {
              bVar13 = 1 < uVar5 - 0x10;
              if (bVar13) {
                uVar5 = uVar5 - 0x14;
              }
              if (bVar13 && 1 < uVar5) goto LAB_0802089a;
            }
          }
LAB_080208a8:
          iVar8 = iVar8 + 1;
          iVar9 = iVar11;
        } while (iVar8 <= iVar3);
      }
      *param_5 = iVar11 + -1;
      return;
    }
    if (*(char *)(iVar12 + 0x1a) == '\0') {
      LCD_DrawHLine(param_4,iVar6,iVar8,iVar4);
      return;
    }
    iVar11 = 0;
    iVar4 = iVar9;
    if (-1 < iVar3) {
      do {
        iVar4 = iVar9 + 1;
        cVar1 = *(char *)(*piVar2 + 0x1a);
        if (cVar1 == '\x01') {
          if ((iVar9 + 6) % 0x10 < 0xc) goto LAB_080207dc;
LAB_080207cc:
          (**(code **)(*(int *)(*piVar2 + 0x9c) + 4))(param_4,iVar6 + iVar11);
        }
        else {
          if (cVar1 == '\x02') {
            if (iVar9 % 4 < 2) goto LAB_080207dc;
            goto LAB_080207cc;
          }
          if (cVar1 == '\x03') {
            iVar8 = (int)((ulonglong)((longlong)iVar10 * (longlong)iVar9) >> 0x20);
            iVar9 = iVar9 + ((iVar8 >> 3) - (iVar8 >> 0x1f)) * -0x14;
            if ((iVar9 < 0xc) || (iVar9 - 0x10U < 2)) goto LAB_080207dc;
            goto LAB_080207cc;
          }
          if (cVar1 != '\x04') goto LAB_080207cc;
          iVar8 = (int)((ulonglong)((longlong)DAT_080209e4 * (longlong)iVar9) >> 0x20);
          uVar5 = iVar9 + ((iVar8 >> 2) - (iVar8 >> 0x1f)) * -0x18;
          if (0xb < (int)uVar5) {
            bVar13 = 1 < uVar5 - 0x10;
            if (bVar13) {
              uVar5 = uVar5 - 0x14;
            }
            if (bVar13 && 1 < uVar5) goto LAB_080207cc;
          }
        }
LAB_080207dc:
        iVar11 = iVar11 + 1;
        iVar9 = iVar4;
      } while (iVar11 <= iVar3);
    }
    iVar4 = iVar4 + -1;
  }
  else {
    if (*(char *)(iVar12 + 0x1a) == '\0') {
      iVar10 = 0;
      if (iVar3 < 0) {
        return;
      }
      do {
        iVar9 = (iVar11 * iVar10 + unaff_r11) / iVar3 + param_4;
        if (bVar13) {
          pcVar7 = *(code **)(*(int *)(*piVar2 + 0x9c) + 4);
          iVar8 = iVar9;
          iVar9 = iVar6 + iVar10;
        }
        else {
          iVar8 = iVar6 + iVar10;
          pcVar7 = *(code **)(*(int *)(*piVar2 + 0x9c) + 4);
        }
        (*pcVar7)(iVar8,iVar9);
        iVar10 = iVar10 + 1;
      } while (iVar10 <= iVar3);
      return;
    }
    if (iVar4 < 0) {
      *param_5 = iVar9 + iVar3;
    }
    iVar10 = 0;
    if (-1 < iVar3) {
      do {
        piVar2 = DAT_080209dc;
        iVar8 = (iVar11 * iVar10 + unaff_r11) / iVar3 + param_4;
        iVar9 = iVar4 + *param_5;
        *param_5 = iVar9;
        cVar1 = *(char *)(*piVar2 + 0x1a);
        if (cVar1 == '\x01') {
          if ((iVar9 + 6) % 0x10 < 0xc) goto LAB_0802098a;
LAB_08020972:
          iVar9 = iVar6 + iVar10;
          if (bVar13) {
            iVar12 = iVar8;
          }
          else {
            iVar12 = iVar9;
            iVar9 = iVar8;
          }
          (**(code **)(*(int *)(*piVar2 + 0x9c) + 4))(iVar12,iVar9);
        }
        else {
          if (cVar1 == '\x02') {
            if (iVar9 % 4 < 2) goto LAB_0802098a;
            goto LAB_08020972;
          }
          if (cVar1 == '\x03') {
            iVar12 = (int)((ulonglong)((longlong)DAT_080209e0 * (longlong)iVar9) >> 0x20);
            iVar9 = iVar9 + ((iVar12 >> 3) - (iVar12 >> 0x1f)) * -0x14;
            if ((iVar9 < 0xc) || (iVar9 - 0x10U < 2)) goto LAB_0802098a;
            goto LAB_08020972;
          }
          if (cVar1 != '\x04') goto LAB_08020972;
          iVar12 = (int)((ulonglong)((longlong)DAT_080209e4 * (longlong)iVar9) >> 0x20);
          uVar5 = iVar9 + ((iVar12 >> 2) - (iVar12 >> 0x1f)) * -0x18;
          if (0xb < (int)uVar5) {
            bVar14 = 1 < uVar5 - 0x10;
            if (bVar14) {
              uVar5 = uVar5 - 0x14;
            }
            if (bVar14 && 1 < uVar5) goto LAB_08020972;
          }
        }
LAB_0802098a:
        iVar10 = iVar10 + 1;
      } while (iVar10 <= iVar3);
    }
    if (iVar4 < 0) {
      *param_5 = *param_5 + iVar3;
    }
    iVar4 = *param_5 - iVar4;
  }
  *param_5 = iVar4;
  return;
}

// ===== 080209e8 GUI_FillPolygon

/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* emWin */

void GUI_FillPolygon(int param_1,int param_2,int param_3,int param_4)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  short *psVar8;
  int iVar9;
  short *psVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  bool bVar14;
  int local_40;
  
  iVar12 = 0x3fff;
  local_40 = -0x3fff;
  if (0 < param_2) {
    psVar7 = (short *)(param_1 + 2);
    iVar9 = param_2;
    do {
      iVar4 = (int)*psVar7;
      if (iVar4 <= iVar12) {
        iVar12 = iVar4;
      }
      if (iVar4 <= local_40) {
        iVar4 = local_40;
      }
      psVar7 = psVar7 + 2;
      iVar9 = iVar9 + -1;
      local_40 = iVar4;
    } while (iVar9 != 0);
  }
  iVar9 = *(int *)(*DAT_08020c5c + 0x14);
  if (iVar9 != 0) {
    if (*(short *)(iVar9 + 6) - param_4 < local_40) {
      local_40 = *(short *)(iVar9 + 6) - param_4;
    }
    if (iVar12 < *(short *)(iVar9 + 2) - param_4) {
      iVar12 = *(short *)(iVar9 + 2) - param_4;
    }
  }
  if (local_40 < iVar12) {
    return;
  }
  iVar9 = param_2 + -1;
  do {
    iVar4 = 0;
    *DAT_08020c60 = 0;
    if (0 < param_2) {
      do {
        psVar7 = DAT_08020c64;
        piVar3 = DAT_08020c60;
        if (iVar4 < iVar9) {
          iVar13 = iVar4 + 1;
        }
        else {
          iVar13 = 0;
        }
        psVar10 = (short *)(param_1 + iVar4 * 4);
        psVar8 = (short *)(param_1 + iVar13 * 4);
        iVar5 = (int)psVar10[1];
        iVar11 = (int)psVar8[1];
        if (iVar5 == iVar12) {
          if (iVar11 == iVar12) {
            iVar5 = *(short *)(param_1 + iVar13 * 4) + param_3;
            iVar13 = *(short *)(param_1 + iVar4 * 4) + param_3;
            if (iVar13 < iVar5) {
              iVar11 = iVar13;
              iVar13 = iVar5;
            }
            else {
              iVar11 = iVar5;
            }
            (*(code *)**(undefined4 **)(*DAT_08020c5c + 0x9c))(iVar11,iVar12 + param_4,iVar13);
          }
          else {
            iVar5 = 0;
            iVar13 = iVar4;
            if (0 < iVar9) {
              do {
                if (iVar13 == 0) {
                  iVar13 = param_2;
                }
                iVar13 = iVar13 + -1;
                iVar6 = (int)*(short *)(param_1 + iVar13 * 4 + 2);
                if (iVar6 != iVar12) goto LAB_08020ae2;
                iVar5 = iVar5 + 1;
              } while (iVar5 < iVar9);
            }
            iVar6 = iVar12;
LAB_08020ae2:
            if (iVar6 != iVar12) {
              iVar5 = (int)*(short *)(param_1 + iVar4 * 4);
              if ((iVar6 - iVar12 ^ iVar11 - iVar12) < 0) {
                iVar11 = *DAT_08020c60;
                iVar13 = iVar11;
                if (iVar11 < 0xc) {
                  while ((iVar13 != 0 && (iVar5 <= psVar7[iVar13 + -1]))) {
                    psVar7[iVar13] = psVar7[iVar13 + -1];
                    iVar13 = iVar13 + -1;
                  }
LAB_08020bb8:
                  DAT_08020c64[iVar13] = (short)iVar5;
                  *piVar3 = iVar11 + 1;
                }
              }
              else {
                (*(code *)**(undefined4 **)(*DAT_08020c5c + 0x9c))
                          (iVar5 + param_3,iVar12 + param_4,iVar5 + param_3);
              }
            }
          }
        }
        else {
          bVar14 = SBORROW4(iVar11,iVar12);
          iVar13 = iVar11 - iVar12;
          if (iVar11 != iVar12) {
            if (iVar12 <= iVar11) {
              bVar14 = SBORROW4(iVar12,iVar5);
              iVar13 = iVar12 - iVar5;
            }
            if (iVar13 < 0 != bVar14) {
              bVar14 = SBORROW4(iVar5,iVar12);
              iVar13 = iVar5 - iVar12;
              if (iVar12 <= iVar5) {
                bVar14 = SBORROW4(iVar12,iVar11);
                iVar13 = iVar12 - iVar11;
              }
              if (iVar13 < 0 != bVar14) goto LAB_08020bc6;
            }
            if (iVar11 < iVar5) {
              bVar14 = SBORROW4(iVar11,iVar12);
              iVar13 = iVar11 - iVar12;
              iVar6 = iVar11;
              if (iVar11 <= iVar12) {
                bVar14 = SBORROW4(iVar12,iVar5);
                iVar13 = iVar12 - iVar5;
                iVar6 = iVar5;
              }
              if (iVar6 == iVar12 || iVar13 < 0 != bVar14) {
                sVar1 = *psVar8;
                sVar2 = *psVar10;
                goto LAB_08020b64;
              }
            }
            else {
              bVar14 = SBORROW4(iVar5,iVar12);
              iVar13 = iVar5 - iVar12;
              iVar6 = iVar5;
              if (iVar5 <= iVar12) {
                bVar14 = SBORROW4(iVar12,iVar11);
                iVar13 = iVar12 - iVar11;
                iVar6 = iVar11;
              }
              if (iVar6 == iVar12 || iVar13 < 0 != bVar14) {
                sVar1 = *psVar10;
                sVar2 = *psVar8;
                iVar5 = iVar6;
                iVar11 = iVar5;
LAB_08020b64:
                iVar6 = ((int)sVar2 - (int)sVar1) * (iVar12 - iVar11);
                iVar13 = iVar5 - iVar11 >> 1;
                if (iVar6 < 1) {
                  iVar6 = (iVar6 - iVar13) + 1;
                }
                else {
                  iVar6 = iVar6 + iVar13;
                }
                iVar5 = iVar6 / (iVar5 - iVar11) + (int)sVar1;
                iVar11 = *DAT_08020c60;
                iVar13 = iVar11;
                if (iVar11 < 0xc) {
                  while ((iVar13 != 0 && (iVar5 <= psVar7[iVar13 + -1]))) {
                    psVar7[iVar13] = psVar7[iVar13 + -1];
                    iVar13 = iVar13 + -1;
                  }
                  goto LAB_08020bb8;
                }
              }
            }
          }
        }
LAB_08020bc6:
        iVar4 = iVar4 + 1;
      } while (iVar4 < param_2);
    }
    bVar14 = false;
    iVar4 = 0;
    if (0 < *DAT_08020c60) {
      iVar13 = (int)*DAT_08020c64;
      while( true ) {
        iVar5 = iVar13;
        iVar4 = iVar4 + 1;
        bVar14 = (bool)(bVar14 ^ 1);
        if (*DAT_08020c60 <= iVar4) break;
        iVar13 = (int)DAT_08020c64[iVar4];
        if (bVar14) {
          (*(code *)**(undefined4 **)(*DAT_08020c5c + 0x9c))
                    (param_3 + iVar5,param_4 + iVar12,param_3 + iVar13);
        }
      }
    }
    iVar12 = iVar12 + 1;
    if (local_40 < iVar12) {
      return;
    }
  } while( true );
}

// ===== 08020c68 LCD_DrawPixel

void LCD_DrawPixel(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  piVar2 = DAT_08022d5c;
  uVar4 = (uint)*(byte *)(*DAT_08020c88 + 0x18);
  if (uVar4 == 1) {
                    /* WARNING: Could not recover jumptable at 0x08020c84. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(int *)(*DAT_08020c88 + 0x9c) + 4))();
    return;
  }
  iVar5 = (int)(uVar4 - 1) / 2;
  iVar7 = (iVar5 * 0x2c3) / 1000 + 1;
  iVar3 = iVar5 * iVar5;
  iVar1 = iVar5 / 2;
  (*(code *)**(undefined4 **)(*DAT_08022d5c + 0x9c))(param_1 - iVar5,param_2,iVar5 + param_1);
  iVar6 = 1;
  if (iVar7 < 1) {
    return;
  }
  do {
    if (iVar3 + iVar1 < iVar5 * iVar5 + iVar6 * iVar6) {
      if (iVar7 < iVar5) {
        (*(code *)**(undefined4 **)(*piVar2 + 0x9c))
                  ((param_1 - iVar6) + 1,param_2 + iVar5,param_1 + iVar6 + -1);
        (*(code *)**(undefined4 **)(*piVar2 + 0x9c))
                  ((param_1 - iVar6) + 1,param_2 - iVar5,param_1 + iVar6 + -1);
      }
      iVar5 = iVar5 + -1;
    }
    (*(code *)**(undefined4 **)(*piVar2 + 0x9c))(param_1 - iVar5,param_2 + iVar6);
    (*(code *)**(undefined4 **)(*piVar2 + 0x9c))(param_1 - iVar5,param_2 - iVar6,param_1 + iVar5);
    iVar6 = iVar6 + 1;
  } while (iVar6 <= iVar7);
  return;
}

// ===== 08020c8c GUI_RectsIntersect

undefined4 GUI_RectsIntersect(short *param_1,short *param_2)

{
  if ((((param_2[3] < param_1[1]) || (param_1[3] < param_2[1])) || (param_2[2] < *param_1)) ||
     (param_1[2] < *param_2)) {
    return 0;
  }
  return 1;
}

// ===== 08020cc4 WM__InvalidateArea

void WM__InvalidateArea(int param_1,int param_2,int param_3)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  undefined4 *apuStack_20 [2];
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  if (param_1 == 0) {
    return;
  }
  do {
    apuStack_20[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar3 = apuStack_20[0][10];
    if ((uVar3 & 2) != 0) {
      if (param_3 == 0) {
        uStack_18 = *apuStack_20[0];
        uStack_14 = apuStack_20[0][1];
      }
      else {
        GUI__IntersectRects(&uStack_18,apuStack_20[0],param_3);
      }
      iVar2 = GUI_RectsIntersect(param_2,&uStack_18);
      if (iVar2 != 0) {
        if ((uVar3 & 1) == 0) {
          sVar1 = *(short *)((int)apuStack_20[0] + 2);
          if ((param_3 != 0) && (sVar1 <= *(short *)(param_3 + 2))) {
            sVar1 = *(short *)(param_3 + 2);
          }
          if (*(short *)(param_2 + 2) < sVar1) {
            iVar2 = (int)*(short *)(param_2 + 6);
            if (uStack_18._2_2_ + -1 <= (int)*(short *)(param_2 + 6)) {
              iVar2 = uStack_18._2_2_ + -1;
            }
            sVar1 = (short)iVar2;
          }
          else {
            sVar1 = uStack_14._2_2_;
            if (*(short *)(param_2 + 6) < uStack_14._2_2_) {
              sVar1 = *(short *)(param_2 + 6);
            }
          }
          *(short *)(param_2 + 6) = sVar1;
        }
        else {
          for (iVar2 = apuStack_20[0][7]; iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x20)) {
            WM__InvalidateArea(iVar2,param_2,&uStack_18);
            iVar2 = WM_H2P(iVar2);
          }
        }
      }
    }
    param_1 = apuStack_20[0][8];
    GUI_ALLOC_UnlockH(apuStack_20);
  } while (param_1 != 0);
  return;
}

// ===== 08020cca WM__InvalidateArea_body

void WM__InvalidateArea_body(int param_1,int param_2,int param_3)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  undefined4 *local_20 [2];
  undefined4 local_18;
  undefined4 uStack_14;
  
  do {
    local_20[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar3 = local_20[0][10];
    if ((uVar3 & 2) != 0) {
      if (param_3 == 0) {
        local_18 = *local_20[0];
        uStack_14 = local_20[0][1];
      }
      else {
        GUI__IntersectRects(&local_18,local_20[0],param_3);
      }
      iVar2 = GUI_RectsIntersect(param_2,&local_18);
      if (iVar2 != 0) {
        if ((uVar3 & 1) == 0) {
          sVar1 = *(short *)((int)local_20[0] + 2);
          if ((param_3 != 0) && (sVar1 <= *(short *)(param_3 + 2))) {
            sVar1 = *(short *)(param_3 + 2);
          }
          if (*(short *)(param_2 + 2) < sVar1) {
            iVar2 = (int)*(short *)(param_2 + 6);
            if (local_18._2_2_ + -1 <= (int)*(short *)(param_2 + 6)) {
              iVar2 = local_18._2_2_ + -1;
            }
            sVar1 = (short)iVar2;
          }
          else {
            sVar1 = uStack_14._2_2_;
            if (*(short *)(param_2 + 6) < uStack_14._2_2_) {
              sVar1 = *(short *)(param_2 + 6);
            }
          }
          *(short *)(param_2 + 6) = sVar1;
        }
        else {
          for (iVar2 = local_20[0][7]; iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x20)) {
            WM__InvalidateArea(iVar2,param_2,&local_18);
            iVar2 = WM_H2P(iVar2);
          }
        }
      }
    }
    param_1 = local_20[0][8];
    GUI_ALLOC_UnlockH(local_20);
  } while (param_1 != 0);
  return;
}

// ===== 08020d78 WM__IsCovered

undefined4 WM__IsCovered(int param_1,short *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 *local_28 [2];
  undefined4 local_20;
  undefined4 local_1c;
  
  uVar4 = 0;
  while (param_1 != 0) {
    local_28[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar3 = local_28[0][10];
    if ((uVar3 & 2) != 0) {
      if (param_3 == 0) {
        local_20 = *local_28[0];
        local_1c = local_28[0][1];
      }
      else {
        GUI__IntersectRects(&local_20,local_28[0],param_3);
      }
      iVar1 = GUI_RectsIntersect(param_2,&local_20);
      if (iVar1 != 0) {
        if ((uVar3 & 1) == 0) {
          *param_2 = (short)local_1c + 1;
          uVar4 = 1;
        }
        else {
          for (iVar1 = local_28[0][7]; iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
            iVar2 = WM__IsCovered(iVar1,param_2,&local_20);
            if (iVar2 != 0) {
              uVar4 = 1;
            }
            iVar1 = WM_H2P(iVar1);
          }
        }
      }
    }
    param_1 = local_28[0][8];
    GUI_ALLOC_UnlockH(local_28);
  }
  return uVar4;
}

// ===== 08020e02 WM__InvalidateAreaChildren

void WM__InvalidateAreaChildren(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 *apuStack_20 [2];
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  if (param_1 == 0) {
    return;
  }
  do {
    apuStack_20[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar2 = apuStack_20[0][10];
    if ((uVar2 & 2) != 0) {
      if (param_3 == 0) {
        uStack_18 = *apuStack_20[0];
        uStack_14 = apuStack_20[0][1];
      }
      else {
        GUI__IntersectRects(&uStack_18,apuStack_20[0],param_3);
      }
      iVar1 = GUI_RectsIntersect(param_2,&uStack_18);
      if (iVar1 != 0) {
        if ((uVar2 & 1) == 0) {
          *(short *)(param_2 + 4) = (short)uStack_18 + -1;
        }
        else {
          for (iVar1 = apuStack_20[0][7]; iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
            WM__InvalidateAreaChildren(iVar1,param_2,&uStack_18);
            iVar1 = WM_H2P(iVar1);
          }
        }
      }
    }
    param_1 = apuStack_20[0][8];
    GUI_ALLOC_UnlockH(apuStack_20);
  } while (param_1 != 0);
  return;
}

// ===== 08020e08 WM__InvalidateAreaChildren_body

void WM__InvalidateAreaChildren_body(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 *local_20 [2];
  undefined4 local_18;
  undefined4 uStack_14;
  
  do {
    local_20[0] = (undefined4 *)GUI_ALLOC_LockH(param_1);
    uVar2 = local_20[0][10];
    if ((uVar2 & 2) != 0) {
      if (param_3 == 0) {
        local_18 = *local_20[0];
        uStack_14 = local_20[0][1];
      }
      else {
        GUI__IntersectRects(&local_18,local_20[0],param_3);
      }
      iVar1 = GUI_RectsIntersect(param_2,&local_18);
      if (iVar1 != 0) {
        if ((uVar2 & 1) == 0) {
          *(short *)(param_2 + 4) = (short)local_18 + -1;
        }
        else {
          for (iVar1 = local_20[0][7]; iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x20)) {
            WM__InvalidateAreaChildren(iVar1,param_2,&local_18);
            iVar1 = WM_H2P(iVar1);
          }
        }
      }
    }
    param_1 = local_20[0][8];
    GUI_ALLOC_UnlockH(local_20);
  } while (param_1 != 0);
  return;
}

// ===== 08020e84 GUI_UC__GetCharCodeInc

undefined4 GUI_UC__GetCharCodeInc(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  piVar1 = DAT_08020eac;
  iVar4 = *param_1;
  uVar2 = (**(code **)*DAT_08020eac)(iVar4);
  iVar3 = (**(code **)(*piVar1 + 4))(iVar4);
  *param_1 = iVar3 + iVar4;
  return uVar2;
}

// ===== 08020eb0 GUI_UC_CalcSize

undefined4 GUI_UC_CalcSize(undefined4 param_1)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = (**(code **)(*(int *)(*DAT_08020ed0 + 0x1c) + 4))(param_1,0);
  GUI_Unlock();
  return uVar1;
}

// ===== 08020ed4 GUI_UC_Encode

undefined4 GUI_UC_Encode(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  GUI_Lock();
  uVar1 = (**(code **)(*(int *)(*DAT_08020ef8 + 0x1c) + 4))(param_1,param_2);
  GUI_Unlock();
  return uVar1;
}

// ===== 08020efc GUI_DEVICE_Create

/* emWin */

void GUI_DEVICE_Create(undefined4 param_1,int param_2,undefined2 param_3,int param_4)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  
  if (0xf < param_4) {
    return;
  }
  puVar2 = (undefined4 *)GUI_ALLOC__Alloc(0x1c);
  if (puVar2 == (undefined4 *)0x0) {
    return;
  }
  if (param_2 == 0) {
    piVar3 = *(int **)(DAT_08020f50 + param_4 * 4);
    if (piVar3 != (int *)0x0) {
      for (piVar1 = (int *)*piVar3; piVar1 != (int *)0x0; piVar1 = (int *)*piVar1) {
        piVar3 = piVar1;
      }
      puVar2[4] = piVar3[4];
    }
  }
  else {
    puVar2[4] = param_2;
  }
  puVar2[6] = param_4;
  *(undefined2 *)(puVar2 + 5) = param_3;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = param_1;
  return;
}

// ===== 08020f04 GUI_DEVICE_Create_body

void GUI_DEVICE_Create_body(undefined4 param_1,int param_2,undefined2 param_3,int param_4)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  
  puVar2 = (undefined4 *)GUI_ALLOC__Alloc(0x1c);
  if (puVar2 == (undefined4 *)0x0) {
    return;
  }
  if (param_2 == 0) {
    piVar3 = *(int **)(DAT_08020f50 + param_4 * 4);
    if (piVar3 != (int *)0x0) {
      for (piVar1 = (int *)*piVar3; piVar1 != (int *)0x0; piVar1 = (int *)*piVar1) {
        piVar3 = piVar1;
      }
      puVar2[4] = piVar3[4];
    }
  }
  else {
    puVar2[4] = param_2;
  }
  puVar2[6] = param_4;
  *(undefined2 *)(puVar2 + 5) = param_3;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = param_1;
  return;
}

// ===== 08020f54 GUI__GetBitsPerPixel

undefined1 GUI__GetBitsPerPixel(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != 0) {
    if ((param_1 & 0xfffffffe) == 0) {
      return 1;
    }
    if ((param_1 & 0xfffffffc) == 0) {
      iVar1 = 2;
    }
    else if ((param_1 & 0xfffffff8) == 0) {
      iVar1 = 3;
    }
    else if ((param_1 & 0xfffffff0) == 0) {
      iVar1 = 4;
    }
    else if ((param_1 & 0xffffffe0) == 0) {
      iVar1 = 5;
    }
    else if ((param_1 & 0xffffff00) == 0) {
      iVar1 = 8;
    }
    else if ((param_1 >> 9 == 0 || param_1 >> 0xc == 0) ||
            (param_1 >> 0xf == 0 || param_1 >> 0x10 == 0)) {
      iVar1 = 0x10;
    }
    else if (param_1 >> 0x12 == 0) {
      iVar1 = 0x12;
    }
    else {
      if ((param_1 & 0xff000000) == 0) {
        return 0x20;
      }
      iVar1 = 0x20;
    }
  }
  if (iVar1 - 2U < 7) {
    return 8;
  }
  if (iVar1 - 9U < 8) {
    return 0x10;
  }
  if (iVar1 - 0x11U < 0x10) {
    return 0x20;
  }
  return 0;
}

// ===== 08020fe4 LCD_GetBitsPerPixelMax

uint LCD_GetBitsPerPixelMax(void)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  GUI_Lock();
  uVar4 = 0;
  GUI_ALLOC__Init();
  iVar2 = 0xf;
  do {
    if (*(int *)(DAT_0802105c + iVar2 * 8 + 0x44) != 0) {
      iVar2 = *(int *)(*(int *)(DAT_0802105c + iVar2 * 8 + 0x44) + 8);
      if (iVar2 != 0) goto LAB_0802100a;
      break;
    }
    iVar2 = iVar2 + -1;
  } while (-1 < iVar2);
  uVar4 = 0xfffffff4;
LAB_08021028:
  iVar2 = (int)((ulonglong)((longlong)(int)DAT_08021058 * (longlong)(int)uVar4) >> 0x20);
  iVar2 = (iVar2 >> 5) - (iVar2 >> 0x1f);
  lVar1 = CONCAT44(iVar2,*(int *)(DAT_0802105c + 0x20));
  uVar4 = iVar2 * *(int *)(DAT_0802105c + 0x20);
LAB_0802104e:
  GUI_Unlock((int)((ulonglong)lVar1 >> 0x20),(int)lVar1);
  return uVar4;
LAB_0802100a:
  do {
    if (uVar4 < *(uint *)(iVar2 + 4)) {
      uVar4 = *(uint *)(iVar2 + 4);
    }
    iVar3 = *(int *)(iVar2 + 8);
    iVar2 = 0;
    if (iVar3 != 0) {
      iVar2 = *(int *)(iVar3 + 8);
    }
  } while (iVar3 != 0 && iVar2 != 0);
  uVar4 = uVar4 - 0xc;
  if (uVar4 < 0x400001) {
    lVar1 = (ulonglong)DAT_08021058 * (ulonglong)(*(int *)(DAT_0802105c + 0x20) * uVar4);
    uVar4 = (uint)((ulonglong)lVar1 >> 0x25);
    goto LAB_0802104e;
  }
  goto LAB_08021028;
}

// ===== 08021060 GUI_MEMDEV_CreateMono

int GUI_MEMDEV_CreateMono(undefined2 param_1,undefined2 param_2,int param_3,undefined2 *param_4)

{
  int iVar1;
  int iVar2;
  undefined2 *puStack_20;
  
  iVar2 = (param_3 + 0xf >> 4) * 2;
  puStack_20 = param_4;
  iVar1 = GUI_ALLOC_AllocZero((int)param_4 * iVar2 + 0x14);
  if (iVar1 == 0) {
    return 0;
  }
  GUI_Lock();
  puStack_20 = (undefined2 *)GUI_ALLOC_LockH(iVar1);
  *puStack_20 = param_1;
  puStack_20[1] = param_2;
  puStack_20[2] = (short)param_3;
  puStack_20[3] = (short)param_4;
  *(undefined4 *)(puStack_20 + 4) = DAT_080210b8;
  puStack_20[6] = 1;
  *(int *)(puStack_20 + 8) = iVar2;
  GUI_ALLOC_UnlockH(&puStack_20);
  GUI_Unlock();
  return iVar1;
}

// ===== 080210bc GUI__SelectLCD

void GUI__SelectLCD(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  piVar1 = DAT_080210fc;
  piVar2 = *(int **)(DAT_08021100 + (uint)*(byte *)(*DAT_080210fc + 0x11) * 4);
  do {
    if (piVar2 == (int *)0x0) {
LAB_080210e6:
      iVar3 = *piVar1;
      *(undefined4 *)(iVar3 + 0x98) = 0;
      *(int *)(iVar3 + 0x14) = iVar3 + 8;
      GUI_DEVICE_Select();
      return;
    }
    if (((int *)piVar2[3] != (int *)0x0) && (*(int *)piVar2[3] == 4)) {
      if (piVar2 != (int *)0x0) {
        GUI_ALLOC__RemoveFreeBlock();
      }
      goto LAB_080210e6;
    }
    piVar2 = (int *)*piVar2;
  } while( true );
}

// ===== 08021104 LCD__SetColorIndex

void LCD__SetColorIndex(void)

{
                    /* WARNING: Could not recover jumptable at 0x08021114. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)**(undefined4 **)
              (*(int *)(DAT_0802111c + (uint)*(byte *)(*DAT_08021118 + 0x11) * 4) + 0x10))();
  return;
}

// ===== 08021120 LCD__SetColorIndexPtr

void LCD__SetColorIndexPtr(undefined4 param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = *DAT_08021134;
  if ((*(byte *)(iVar1 + 0x10) & 4) == 0) {
    puVar2 = *(undefined4 **)(iVar1 + 0x3c);
  }
  else {
    puVar2 = *(undefined4 **)(iVar1 + 0x38);
  }
  *puVar2 = param_1;
  return;
}

// ===== 08021150 LCD_InitLayers

undefined4 LCD_InitLayers(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  code *pcVar5;
  code *pcVar6;
  undefined4 uVar7;
  int local_20;
  
  iVar2 = DAT_0802312c;
  puVar1 = DAT_08023128;
  uVar3 = (uint)*(byte *)(*DAT_0802115c + 0x11);
  uVar7 = 1;
  if (0xf < uVar3) {
    return 1;
  }
  local_20 = param_4;
  if (param_1 == 0) {
    if (((*(int *)(DAT_0802312c + uVar3 * 4) == 1) &&
        (local_20 = GUI_DEVICE__GetpDriver(uVar3), local_20 != 0)) &&
       (pcVar5 = (code *)(**(code **)(*(int *)(local_20 + 0xc) + 0x24))(&local_20,0xd),
       pcVar5 != (code *)0x0)) {
      pcVar6 = (code *)*puVar1;
      if (pcVar6 != (code *)0x0) {
        (*pcVar6)();
      }
      (*pcVar5)(local_20,0);
      uVar7 = 0;
    }
    iVar4 = *(int *)(iVar2 + uVar3 * 4);
    iVar4 = iVar4 - (uint)(iVar4 != 0);
  }
  else {
    if (param_1 != 1) {
      if (param_1 != 2) {
        return 1;
      }
      local_20 = GUI_DEVICE__GetpDriver();
      if (local_20 == 0) {
        return 1;
      }
      pcVar5 = (code *)(**(code **)(*(int *)(local_20 + 0xc) + 0x24))(&local_20,0xd);
      if (pcVar5 == (code *)0x0) {
        return 1;
      }
      pcVar6 = (code *)*puVar1;
      if (pcVar6 != (code *)0x0) {
        (*pcVar6)();
      }
      (*pcVar5)(local_20,2);
      return 0;
    }
    iVar4 = *(int *)(DAT_0802312c + uVar3 * 4);
    if (iVar4 == 0) {
      local_20 = GUI_DEVICE__GetpDriver(uVar3);
      if (local_20 == 0) {
        return 1;
      }
      pcVar5 = (code *)(**(code **)(*(int *)(local_20 + 0xc) + 0x24))(&local_20,0xd);
      if (pcVar5 == (code *)0x0) {
        return 1;
      }
      (*pcVar5)(local_20,1);
      *(int *)(iVar2 + uVar3 * 4) = *(int *)(iVar2 + uVar3 * 4) + 1;
      return 0;
    }
    iVar4 = iVar4 + 1;
  }
  *(int *)(iVar2 + uVar3 * 4) = iVar4;
  return uVar7;
}

// ===== 08021160 LCD__CallDriver

void LCD__CallDriver(void)

{
                    /* WARNING: Could not recover jumptable at 0x08021166. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*DAT_08021168 + 8))();
  return;
}

// ===== 0802116c GUI_DEVICE__GetpDriver

void GUI_DEVICE__GetpDriver(int param_1)

{
  int *piVar1;
  int *piVar2;
  
  if (0xf < param_1) {
    return;
  }
  piVar2 = *(int **)(DAT_08021190 + param_1 * 4);
  if (piVar2 == (int *)0x0) {
    return;
  }
  do {
    piVar1 = piVar2 + 3;
    if (*(int *)*piVar1 != 0) {
      piVar2 = (int *)*piVar2;
    }
  } while (*(int *)*piVar1 != 0 && piVar2 != (int *)0x0);
  return;
}

// ===== 08021194 GUI_MEMDEV_GetBitsPerPixel

/* emWin */

undefined4
GUI_MEMDEV_GetBitsPerPixel(int param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  undefined4 uVar1;
  int *local_10;
  
  uVar1 = 0;
  if (param_1 != 0) {
    local_10 = param_4;
    GUI_Lock();
    local_10 = (int *)GUI_ALLOC_LockH(param_1);
    (**(code **)(*(int *)(*local_10 + 0x10) + 8))();
    uVar1 = GUI__GetBitsPerPixel();
    GUI_ALLOC_UnlockH(&local_10);
    GUI_Unlock();
  }
  return uVar1;
}

// ===== 080211c8 LCD_GetProp

void LCD_GetProp(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_080211d8 + param_1 * 4);
                    /* WARNING: Could not recover jumptable at 0x080211d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x28))(iVar1,8);
  return;
}

// ===== 080211dc LCD_GetpPalConvTable

undefined4 LCD_GetpPalConvTable(int param_1)

{
  return *(undefined4 *)(*(int *)(*(int *)(DAT_080211e8 + param_1 * 4) + 0x10) + 4);
}

// ===== 080211ec LCD_GetpColorConv

undefined4 LCD_GetpColorConv(int param_1)

{
  return **(undefined4 **)(*(int *)(DAT_080211f8 + param_1 * 4) + 0x10);
}

// ===== 080211fc GUI_MEMDEV_GetDataPtr

/* emWin */

int GUI_MEMDEV_GetDataPtr(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iStack_10;
  
  if (param_1 == 0) {
    return 0;
  }
  iStack_10 = param_4;
  GUI_Lock();
  iStack_10 = GUI_ALLOC_LockH(param_1);
  iVar1 = iStack_10 + 0x18;
  GUI_ALLOC_UnlockH(&iStack_10);
  GUI_Unlock();
  return iVar1;
}

// ===== 08021222 GUI__CompactPixelIndices

undefined4 GUI__CompactPixelIndices(byte *param_1,uint param_2,int param_3)

{
  undefined2 uVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  byte bVar6;
  undefined4 uVar7;
  
  if (param_3 < 9) {
    pbVar2 = param_1;
    if (param_3 == 1) {
      do {
        bVar6 = *param_1 << 7;
        uVar5 = 0;
        pbVar3 = param_1 + 4;
        if (param_2 != 1) {
          bVar6 = bVar6 | (param_1[4] & 1) << 6;
          uVar5 = 0;
          pbVar3 = param_1 + 8;
          if (param_2 != 2) {
            bVar6 = bVar6 | (param_1[8] & 1) << 5;
            uVar5 = 0;
            pbVar3 = param_1 + 0xc;
            if (param_2 != 3) {
              bVar6 = bVar6 | (param_1[0xc] & 1) << 4;
              uVar5 = 0;
              pbVar3 = param_1 + 0x10;
              if (param_2 != 4) {
                bVar6 = bVar6 | (param_1[0x10] & 1) << 3;
                uVar5 = 0;
                pbVar3 = param_1 + 0x14;
                if (param_2 != 5) {
                  bVar6 = bVar6 | (param_1[0x14] & 1) << 2;
                  uVar5 = 0;
                  pbVar3 = param_1 + 0x18;
                  if (param_2 != 6) {
                    uVar5 = param_2 - 7;
                    bVar6 = bVar6 | (param_1[0x18] & 1) << 1;
                    pbVar3 = param_1 + 0x1c;
                    if (uVar5 != 0) {
                      pbVar3 = param_1 + 0x20;
                      bVar6 = param_1[0x1c] & 1 | bVar6;
                    }
                  }
                }
              }
            }
          }
        }
        *pbVar2 = bVar6;
        param_1 = pbVar3;
        param_2 = uVar5;
        pbVar2 = pbVar2 + 1;
      } while (uVar5 != 0);
    }
    else if (param_3 == 2) {
      do {
        bVar6 = *param_1 << 6;
        uVar5 = 0;
        pbVar3 = param_1 + 4;
        if (param_2 != 1) {
          bVar6 = bVar6 | (param_1[4] & 3) << 4;
          uVar5 = 0;
          pbVar3 = param_1 + 8;
          if (param_2 != 2) {
            bVar6 = bVar6 | (param_1[8] & 3) << 2;
            uVar5 = 0;
            pbVar3 = param_1 + 0xc;
            if (param_2 != 3) {
              pbVar3 = param_1 + 0x10;
              uVar5 = param_2 - 4;
              bVar6 = param_1[0xc] & 3 | bVar6;
            }
          }
        }
        *pbVar2 = bVar6;
        param_1 = pbVar3;
        param_2 = uVar5;
        pbVar2 = pbVar2 + 1;
      } while (uVar5 != 0);
    }
    else if (param_3 == 4) {
      do {
        bVar6 = *param_1 << 4;
        uVar5 = 0;
        pbVar3 = param_1 + 4;
        if (param_2 != 1) {
          pbVar3 = param_1 + 8;
          uVar5 = param_2 - 2;
          bVar6 = param_1[4] & 0xf | bVar6;
        }
        *pbVar2 = bVar6;
        param_1 = pbVar3;
        param_2 = uVar5;
        pbVar2 = pbVar2 + 1;
      } while (uVar5 != 0);
    }
    else {
      if ((int)param_2 < 2) {
        param_2 = 1;
      }
      pbVar2 = param_1 + -4;
      pbVar3 = param_1 + -1;
      if ((param_2 & 1) != 0) {
        *param_1 = *param_1;
        pbVar2 = param_1;
        pbVar3 = param_1;
      }
      for (iVar4 = (int)param_2 >> 1; iVar4 != 0; iVar4 = iVar4 + -1) {
        pbVar3[1] = pbVar2[4];
        pbVar2 = pbVar2 + 8;
        pbVar3 = pbVar3 + 2;
        *pbVar3 = *pbVar2;
      }
    }
  }
  else {
    if (0x10 < param_3) {
      return 0;
    }
    if ((int)param_2 < 2) {
      iVar4 = 0;
    }
    else {
      if (0 < (int)(param_2 - 1)) {
        pbVar3 = param_1 + -4;
        pbVar2 = param_1 + -2;
        if ((param_2 & 1) == 0) {
          *(undefined2 *)param_1 = *(undefined2 *)param_1;
          pbVar3 = param_1;
          pbVar2 = param_1;
        }
        uVar7 = *(undefined4 *)(pbVar3 + 4);
        for (iVar4 = (int)(param_2 - 1) >> 1; iVar4 != 0; iVar4 = iVar4 + -1) {
          uVar1 = *(undefined2 *)(pbVar3 + 8);
          *(short *)(pbVar2 + 2) = (short)uVar7;
          uVar7 = *(undefined4 *)(pbVar3 + 0xc);
          pbVar2 = pbVar2 + 4;
          *(undefined2 *)pbVar2 = uVar1;
          pbVar3 = pbVar3 + 8;
        }
      }
      iVar4 = param_2 - 1;
      if (iVar4 < 0) {
        return 1;
      }
    }
    *(undefined2 *)(param_1 + iVar4 * 2) = *(undefined2 *)(param_1 + iVar4 * 4);
  }
  return 1;
}

// ===== 080213b0 LCD_DrawBitmapLL

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void LCD_DrawBitmapLL(int param_1,int param_2,int param_3,int param_4,uint param_5,uint param_6,
                     uint param_7,int param_8,byte *param_9,int param_10,int param_11)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  byte *pbVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int local_60;
  int local_48;
  byte *pbStack_3c;
  int local_2c;
  int local_28;
  
  piVar2 = DAT_080215a4;
  if ((undefined4 *)*DAT_080215a0 != (undefined4 *)0x0) {
    (**(code **)*DAT_080215a0)(param_1,param_2,param_3,param_4);
    return;
  }
  if ((param_5 | param_6) == 1) {
    iVar6 = *DAT_080215a4;
    iVar7 = *(short *)(iVar6 + 10) - param_2;
    iVar3 = param_2;
    local_28 = param_4;
    if (0 < iVar7) {
      local_28 = param_4 - iVar7;
      if (local_28 < 1) {
        return;
      }
      iVar3 = (int)*(short *)(iVar6 + 10);
    }
    iVar7 = (param_4 + param_2 + -1) - (int)*(short *)(iVar6 + 0xe);
    if ((0 < iVar7) && (local_28 - iVar7 < 1)) {
      return;
    }
    iVar7 = (param_1 + param_3 + -1) - (int)*(short *)(iVar6 + 0xc);
    local_2c = param_3;
    if (0 < iVar7) {
      local_2c = param_3 - iVar7;
    }
    param_1 = param_1 - param_11;
    if (param_1 < *(short *)(iVar6 + 8)) {
      uVar5 = *(short *)(iVar6 + 8) - param_1;
      local_2c = local_2c - uVar5;
      param_1 = param_1 + (uVar5 & 0xfffffff8);
    }
    if (local_2c < 1) {
      return;
    }
    iVar6 = *(int *)(DAT_080215a8 + (uint)*(byte *)(iVar6 + 0x11) * 4);
    (**(code **)(*(int *)(iVar6 + 0xc) + 4))(iVar6,param_1,iVar3,local_2c);
    return;
  }
  local_48 = 0;
  local_60 = param_2;
  if (param_4 < 1) {
    return;
  }
  do {
    iVar3 = local_60 + param_6 + -1;
    if ((*(short *)(*piVar2 + 10) <= iVar3) && (local_60 <= *(short *)(*piVar2 + 0xe))) {
      pbStack_3c = param_9;
      iVar7 = 0;
      iVar6 = param_1;
      if (0 < param_3) {
        do {
          iVar8 = 8;
          pbVar4 = pbStack_3c + 1;
          bVar1 = *pbStack_3c;
          do {
            uVar5 = (uint)(bVar1 >> (8 - param_7 & 0xff));
            bVar1 = bVar1 << (param_7 & 0xff);
            iVar8 = iVar8 - param_7;
            if ((uVar5 != 0) || ((*(byte *)(*piVar2 + 0x10) & 2) == 0)) {
              uVar9 = **(uint **)(*piVar2 + 0x3c);
              if (param_10 != 0) {
                uVar5 = *(uint *)(param_10 + uVar5 * 4);
              }
              **(uint **)(*piVar2 + 0x3c) = uVar5;
              LCD_FillRect(iVar6,local_60,iVar6 + param_5 + -1,iVar3);
              **(uint **)(*piVar2 + 0x3c) = uVar9;
            }
            iVar7 = iVar7 + 1;
            iVar6 = iVar6 + param_5;
            if (param_3 <= iVar7) goto LAB_0802157e;
            pbStack_3c = pbVar4;
          } while (iVar8 != 0);
        } while( true );
      }
    }
LAB_0802157e:
    local_48 = local_48 + 1;
    param_9 = param_9 + param_8;
    local_60 = local_60 + param_6;
    if (param_4 <= local_48) {
      return;
    }
  } while( true );
}

// ===== 080215ac GUI_DEVICE_LinkFree

void GUI_DEVICE_LinkFree(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_080215c4;
  if (param_1 == (int *)0x0) {
    return;
  }
  iVar2 = *(int *)(DAT_080215c4 + 0x3c);
  *param_1 = iVar2;
  if (iVar2 != 0) {
    *(int **)(iVar2 + 4) = param_1;
  }
  *(int **)(iVar1 + 0x3c) = param_1;
  return;
}

// ===== 080215c8 LCD_DrawHLine

/* clipped */

void LCD_DrawHLine(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  iVar1 = *DAT_08021624;
  iVar2 = (int)*(short *)(iVar1 + 8);
  bVar4 = SBORROW4(iVar2,param_1);
  iVar3 = iVar2 - param_1;
  if (iVar2 <= param_1) {
    iVar2 = (int)*(short *)(iVar1 + 0xc);
    bVar4 = SBORROW4(param_1,iVar2);
    iVar3 = param_1 - iVar2;
  }
  if (iVar2 != param_1 && iVar3 < 0 == bVar4) {
    return;
  }
  if (param_2 < *(short *)(iVar1 + 10)) {
    param_2 = (int)*(short *)(iVar1 + 10);
  }
  if (*(short *)(iVar1 + 0xe) < param_3) {
    param_3 = (int)*(short *)(iVar1 + 0xe);
  }
  if (param_3 < param_2) {
    return;
  }
  iVar3 = *(int *)(DAT_08021628 + (uint)*(byte *)(iVar1 + 0x11) * 4);
                    /* WARNING: Could not recover jumptable at 0x08021614. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(iVar3 + 0xc) + 0xc))(iVar3,param_1,param_2,param_3);
  return;
}

// ===== 080216bc GUI_SetTextMode

/* emWin */

int GUI_SetTextMode(undefined2 param_1)

{
  short sVar1;
  
  GUI_Lock();
  sVar1 = *(short *)(*DAT_080216d8 + 0x2c);
  *(undefined2 *)(*DAT_080216d8 + 0x2c) = param_1;
  GUI_Unlock();
  return (int)sVar1;
}

