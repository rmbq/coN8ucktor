/*
 * generated/third_party/emwin/gui_alloc.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08022000 .. 0x08022894
 */
#include "ghidra_types.h"

// ===== 0802205c GUI_ALLOC_AssignMemory

/* emWin */

void GUI_ALLOC_AssignMemory(undefined4 param_1,uint param_2)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08022068;
  *DAT_08022068 = param_1;
  puVar1[1] = param_2 & 0xfffffffc;
  return;
}

// ===== 0802206c GUI_ALLOC_SetAvBlockSize

/* emWin */

void GUI_ALLOC_SetAvBlockSize(uint param_1)

{
  if (param_1 < 0x11) {
    param_1 = 0x10;
  }
  else if (*(uint *)(DAT_08022084 + 4) >> 1 <= param_1) {
    param_1 = *(uint *)(DAT_08022084 + 4) >> 1;
  }
  *(uint *)(DAT_08022084 + 8) = param_1;
  return;
}

// ===== 08022094 GUI_ALLOC__Alloc

uint * GUI_ALLOC__Alloc(int param_1)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  int *piVar5;
  int iVar6;
  
  GUI_ALLOC__Init();
  iVar1 = DAT_08022140;
  uVar4 = (param_1 + 3U & 0xfffffffc) + 4;
  if (uVar4 < *(uint *)(DAT_08022140 + 0x40)) {
    uVar4 = *(uint *)(DAT_08022140 + 0x40);
  }
  puVar3 = *(uint **)(DAT_08022140 + 0x3c);
  do {
    if (puVar3 == (uint *)0x0) {
LAB_080220e6:
      puVar3 = (uint *)0x0;
      iVar6 = *(int *)(DAT_08022140 + 0x38) + *(int *)(DAT_08022140 + 0xc);
      piVar5 = (int *)(iVar6 - *(int *)(iVar6 + -4));
      if (*piVar5 != 0) {
        GUI_ALLOC__Coalesce(0);
        piVar5 = (int *)(iVar6 - *(int *)(iVar6 + -4));
        if (*piVar5 != 0) {
          return (uint *)0x0;
        }
      }
      if ((int)uVar4 <= piVar5[1]) {
        puVar2 = (uint *)((int)piVar5 + (piVar5[1] - uVar4));
        puVar3 = puVar2 + 1;
        GUI_ALLOC__InsertFreeBlock(piVar5);
        *(uint *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) - uVar4;
        *(uint *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) + uVar4;
        if (piVar5[1] - uVar4 != 0) {
          GUI_ALLOC__FreeBlock(piVar5[1] - uVar4,piVar5);
        }
        *puVar2 = uVar4;
      }
      return puVar3;
    }
    if (puVar3[-1] == uVar4) {
      if (puVar3 != (uint *)0x0) {
        if (*puVar3 != 0) {
          *(uint *)(*puVar3 + 4) = puVar3[1];
        }
        if ((uint *)puVar3[1] != (uint *)0x0) {
          *(uint *)puVar3[1] = *puVar3;
        }
        if (*(uint **)(iVar1 + 0x3c) == puVar3) {
          *(uint *)(iVar1 + 0x3c) = *puVar3;
          return puVar3;
        }
        return puVar3;
      }
      goto LAB_080220e6;
    }
    puVar3 = (uint *)*puVar3;
  } while( true );
}

// ===== 08022144 GUI_DEVICE_CreateAndLink

/* emWin */

undefined4 * GUI_DEVICE_CreateAndLink(undefined4 param_1,int param_2,undefined2 param_3,int param_4)

{
  int *piVar1;
  undefined4 *puVar2;
  int *piVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)0x0;
  if ((param_4 < 0x10) &&
     (puVar2 = (undefined4 *)GUI_ALLOC__Alloc(0x1c), puVar2 != (undefined4 *)0x0)) {
    if (param_2 == 0) {
      piVar3 = *(int **)(DAT_080221ac + param_4 * 4);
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
    puVar4 = puVar2;
    if ((puVar2 != (undefined4 *)0x0) && (GUI_DEVICE_Link(), *(int *)puVar2[3] == 0)) {
      *(undefined4 **)(*DAT_080221b0 + param_4 * 4 + 0x58) = puVar2;
    }
  }
  return puVar4;
}

// ===== 080221b4 LCD_SetSizeEx

/* emWin */

undefined4 LCD_SetSizeEx(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  code *pcVar1;
  undefined4 uVar2;
  int local_18;
  
  uVar2 = 1;
  local_18 = param_4;
  local_18 = GUI_DEVICE__GetpDriver();
  if ((local_18 != 0) &&
     (pcVar1 = (code *)(**(code **)(*(int *)(local_18 + 0xc) + 0x24))(&local_18,0xb),
     pcVar1 != (code *)0x0)) {
    (*pcVar1)(local_18,param_2,param_3);
    uVar2 = 0;
  }
  return uVar2;
}

// ===== 0802220c GUI_ALLOC__InitHandleTable

undefined4 GUI_ALLOC__InitHandleTable(void)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  
  piVar1 = DAT_08022238;
  if (DAT_08022238[1] == 0) {
    iVar3 = GUI_ALLOC__Alloc(*DAT_08022238 << 2);
    piVar1[1] = iVar3;
    puVar2 = DAT_08022240;
    if (iVar3 == 0) {
      return 1;
    }
    *DAT_08022240 = DAT_0802223c;
    WM__AddCriticalHandle(puVar2);
  }
  return 0;
}

// ===== 08022244 GUI__ReinitLayers

void GUI__ReinitLayers(void)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  
  iVar5 = LCD_GetNumLayers();
  piVar4 = DAT_080222c8;
  iVar3 = DAT_080222c4;
  iVar2 = DAT_080222c0;
  iVar9 = 0;
  if (iVar5 < 1) {
    return;
  }
  do {
    iVar6 = GUI_DEVICE__GetpDriver(iVar9);
    if (iVar6 != 0) {
      iVar6 = *piVar4;
      uVar1 = *(undefined1 *)(iVar6 + 0x11);
      *(char *)(iVar6 + 0x11) = (char)iVar9;
      iVar6 = LCD_GetDevCap8(iVar9);
      if ((iVar6 < 9) && (*(int *)(*(int *)(iVar2 + iVar9 * 4) + 0x10) != iVar3)) {
        iVar6 = LCD_GetDevCap9(iVar9);
        uVar8 = 0;
        if (0 < iVar6) {
          do {
            uVar7 = LCD_Index2Color(uVar8 & 0xff);
            LCD_SetDevProp16(iVar9,uVar8 & 0xff,uVar7);
            uVar8 = uVar8 + 1;
          } while ((int)uVar8 < iVar6);
        }
      }
      *(undefined1 *)(*piVar4 + 0x11) = uVar1;
    }
    iVar9 = iVar9 + 1;
  } while (iVar9 < iVar5);
  return;
}

// ===== 080222cc GUI__LinkList

void GUI__LinkList(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_080222d8;
  *param_1 = *DAT_080222d8;
  *puVar1 = param_1;
  return;
}

// ===== 080222dc GUI_GetKeyEvent

/* key queue */

undefined4 GUI_GetKeyEvent(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  GUI_Lock();
  puVar2 = (undefined4 *)*DAT_08022310;
  if (puVar2 != (undefined4 *)DAT_08022310[1]) {
    uVar3 = *puVar2;
    uVar1 = puVar2[1];
    if (puVar2 == DAT_08022314) {
      puVar2 = DAT_08022318;
    }
    else {
      puVar2 = puVar2 + 2;
    }
    *DAT_08022310 = puVar2;
    WM_OnKey(uVar3,uVar1);
    uVar3 = 1;
  }
  GUI_Unlock();
  return uVar3;
}

// ===== 0802231c GUI_SaveContext

/* emWin */

void GUI_SaveContext(undefined4 param_1)

{
  __aeabi_memcpy4(param_1,*DAT_08022328,0xa8);
  return;
}

// ===== 0802232c GUI__DrawBitmapScaled

undefined4
GUI__DrawBitmapScaled
          (short *param_1,code *param_2,undefined4 param_3,int param_4,undefined4 param_5)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_3c;
  int local_38;
  short *psStack_34;
  code *pcStack_30;
  undefined4 local_2c;
  int iStack_28;
  
  uVar5 = (uint)*(byte *)(*DAT_08022474 + 0x11);
  psStack_34 = param_1;
  pcStack_30 = param_2;
  local_2c = param_3;
  iStack_28 = param_4;
  if (*(char *)(DAT_08022478 + uVar5) < '\x02') {
    iVar2 = LCD_GetVXSizeEx(uVar5);
    iVar3 = LCD_GetVYSizeEx(uVar5);
  }
  else {
    iVar2 = LCD_GetXSizeEx();
    iVar3 = LCD_GetYSizeEx(uVar5);
  }
  if (param_1 == (short *)0x0) {
    iVar8 = 0;
    iVar7 = 0;
  }
  else {
    GUI_GetOrg(&local_3c,&local_38);
    iVar8 = (int)*param_1;
    if (iVar8 < 0) {
      iVar8 = 0;
    }
    iVar7 = (int)param_1[1];
    if (iVar7 < 0) {
      iVar7 = 0;
    }
    iVar4 = local_3c + iVar2 + -1;
    iVar2 = (int)param_1[2];
    if (iVar4 < param_1[2]) {
      iVar2 = iVar4;
    }
    iVar4 = local_38 + iVar3 + -1;
    iVar3 = (int)param_1[3];
    if (iVar4 < param_1[3]) {
      iVar3 = iVar4;
    }
    iVar2 = (iVar2 - iVar8) + 1;
    iVar3 = (iVar3 - iVar7) + 1;
  }
  if (param_4 == 0) {
    param_4 = -iVar3;
  }
  iVar4 = iVar2;
  if (0 < iVar2) {
    iVar4 = iVar3;
  }
  if (0 < iVar4) {
    iVar2 = GUI_DEVICE__GetMemdev(iVar8,iVar7,iVar2,param_4,param_5);
    if (iVar2 == 0) {
      (*param_2)(local_2c);
      return 1;
    }
    iVar4 = GUI_MEMDEV_GetXSize();
    if ((iVar4 != iVar3) && (*(int *)(*DAT_08022474 + 0x48) != 0)) {
      WM__SendMessageToCallback(*(int *)(*DAT_08022474 + 0x48),0x32);
    }
    GUI_MEMDEV_Select(iVar2);
    puVar1 = DAT_0802247c;
    iVar6 = 0;
    do {
      if (iVar3 - iVar6 < iVar4) {
        GUI_MEMDEV_ReduceYSize(iVar2);
      }
      if (iVar6 != 0) {
        GUI_MEMDEV_SetOrg(iVar2,iVar8,iVar7 + iVar6);
        GUI_MEMDEV_Clear(iVar2);
      }
      (*param_2)(local_2c);
      if ((code *)*puVar1 != (code *)0x0) {
        (*(code *)*puVar1)(0);
      }
      GUI_MEMDEV_CopyToLCD(iVar2);
      iVar6 = iVar6 + iVar4;
    } while (iVar6 < iVar3);
    GUI_MEMDEV_Delete(iVar2);
    GUI_MEMDEV_Select(0);
    if ((iVar4 != iVar3) && (*(int *)(*DAT_08022474 + 0x48) != 0)) {
      WM__SendMessageToCallback(*(int *)(*DAT_08022474 + 0x48),0x33);
    }
  }
  return 0;
}

// ===== 08022480 WM__PaintWindow

/* sends WM_PAINT */

void WM__PaintWindow(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  code *pcVar5;
  int iVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  int iStack_30;
  short *psStack_2c;
  int local_28;
  
  local_28 = GUI_ALLOC_LockH();
  if ((*(uint *)(local_28 + 0x28) & 0x801) != 1) {
    GUI_ALLOC_UnlockH(&local_28);
    iVar2 = WM_H2P(param_1);
    if ((*(uint *)(iVar2 + 0x28) & 0x10000) == 0) {
      pcVar5 = DAT_080225a8;
    }
    else {
      pcVar5 = DAT_080225ac;
    }
    (*pcVar5)(param_1);
  }
  iVar2 = DAT_080225b0;
  if (*(int *)(DAT_080225b0 + 0x24) == 0) {
    return;
  }
  WM__PaintWindowAndOverlays(param_1);
  iVar3 = WM_H2P(param_1);
  piVar1 = DAT_080225b4;
  iVar6 = *(int *)(iVar3 + 0x18);
  iVar3 = *(int *)(iVar3 + 0x20);
  if (iVar6 == 0) {
    return;
  }
  do {
    for (; iVar3 != 0; iVar3 = *(int *)(iVar3 + 0x20)) {
      iVar4 = WM_H2P(iVar3);
      if ((~*(uint *)(iVar4 + 0x28) & 3) == 0) {
        iStack_30 = GUI_ALLOC_LockH(*(undefined4 *)(*piVar1 + 0x48));
        psStack_2c = (short *)GUI_ALLOC_LockH(iVar3);
        iVar4 = GUI_RectsIntersect(iStack_30 + 8,psStack_2c);
        if (iVar4 == 0) {
          GUI_ALLOC_UnlockH(&iStack_30);
          GUI_ALLOC_UnlockH(&psStack_2c);
        }
        else {
          uVar8 = *(undefined4 *)(*piVar1 + 0x4c);
          uVar7 = *(undefined4 *)(*piVar1 + 0x50);
          GUI__IntersectRects(psStack_2c + 4,psStack_2c,iStack_30 + 8);
          GUI_ALLOC_UnlockH(&iStack_30);
          *(int *)(iVar2 + 0x28) = iVar3;
          iVar4 = *piVar1;
          *(int *)(iVar4 + 0x4c) = (int)*psStack_2c;
          *(int *)(iVar4 + 0x50) = (int)psStack_2c[1];
          GUI_ALLOC_UnlockH(&psStack_2c);
          iVar4 = WM_H2P(iVar3);
          if ((*(uint *)(iVar4 + 0x28) & 0x10000) == 0) {
            pcVar5 = DAT_080225a8;
          }
          else {
            pcVar5 = DAT_080225ac;
          }
          (*pcVar5)(iVar3);
          *(undefined4 *)(iVar2 + 0x28) = 0;
          iVar4 = *piVar1;
          *(undefined4 *)(iVar4 + 0x4c) = uVar8;
          *(undefined4 *)(iVar4 + 0x50) = uVar7;
        }
      }
      WM__PaintWindowAndOverlays(iVar3);
      iVar3 = WM_H2P(iVar3);
    }
    iVar3 = WM_H2P(iVar6);
    iVar6 = *(int *)(iVar3 + 0x18);
    iVar3 = *(int *)(iVar3 + 0x20);
  } while (iVar6 != 0);
  return;
}

// ===== 080225b8 GUI_RestoreContext

/* emWin */

void GUI_RestoreContext(undefined4 param_1)

{
  __aeabi_memcpy4(*DAT_080225c4,param_1,0xa8);
  return;
}

// ===== 080225c8 GUI__MergeRect

void GUI__MergeRect(short *param_1,short *param_2,short *param_3)

{
  short *psVar1;
  undefined4 uVar2;
  short sVar3;
  
  if (param_1 == (short *)0x0) {
    return;
  }
  psVar1 = param_3;
  if (param_2 != (short *)0x0) {
    psVar1 = param_2;
  }
  if (param_2 != (short *)0x0 && param_3 != (short *)0x0) {
    sVar3 = *param_3;
    if (*psVar1 < *param_3) {
      sVar3 = *psVar1;
    }
    *param_1 = sVar3;
    sVar3 = param_3[1];
    if (psVar1[1] < param_3[1]) {
      sVar3 = psVar1[1];
    }
    param_1[1] = sVar3;
    sVar3 = param_3[2];
    if (param_3[2] < psVar1[2]) {
      sVar3 = psVar1[2];
    }
    param_1[2] = sVar3;
    sVar3 = psVar1[3];
    if (psVar1[3] <= param_3[3]) {
      sVar3 = param_3[3];
    }
    param_1[3] = sVar3;
    return;
  }
  uVar2 = *(undefined4 *)(psVar1 + 2);
  *(undefined4 *)param_1 = *(undefined4 *)psVar1;
  *(undefined4 *)(param_1 + 2) = uVar2;
  return;
}

// ===== 08022624 GUI_ALLOC__InsertFreeBlock

void GUI_ALLOC__InsertFreeBlock(int param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  
  piVar1 = DAT_0802267c;
  uVar5 = *(uint *)(param_1 + 4);
  uVar3 = 0xf;
  do {
    if ((uint)DAT_0802267c[uVar3 * 2 + 0x10] <= uVar5) break;
    if ((uint)DAT_0802267c[uVar3 * 2 + 0xe] <= uVar5) {
      uVar3 = uVar3 - 1;
      break;
    }
    uVar3 = uVar3 - 2;
  } while (uVar3 < 0x80000000);
  if (0xf < uVar3) {
    return;
  }
  *DAT_0802267c = *DAT_0802267c - uVar5;
  iVar4 = *(int *)(param_1 + 8);
  piVar2 = *(int **)(param_1 + 0xc);
  if (iVar4 != 0) {
    *(int **)(iVar4 + 4) = piVar2;
  }
  if (piVar2 == (int *)0x0) {
    piVar1[uVar3 * 2 + 0x11] = iVar4;
  }
  else {
    *piVar2 = iVar4;
  }
  return;
}

// ===== 08022680 WM__GetPrevSibling

int WM__GetPrevSibling(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = WM__GetFirstSibling();
  if (iVar1 != 0) {
    do {
      if (iVar1 == param_1) {
        return 0;
      }
      iVar2 = WM_H2P();
      iVar2 = *(int *)(iVar2 + 0x20);
      if (iVar2 != param_1) {
        iVar1 = iVar2;
      }
    } while (iVar2 != param_1 && iVar2 != 0);
  }
  return iVar1;
}

// ===== 080226a8 WM__InvalidateRectEx_thunk

void WM__InvalidateRectEx_thunk(void)

{
  WM__InvalidateRectEx();
  return;
}

// ===== 080226b0 GUI_ALLOC__AllocHandle

uint GUI_ALLOC__AllocHandle(uint *param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  uint *puVar11;
  uint *puVar12;
  uint uVar13;
  
  GUI_ALLOC__Init();
  puVar1 = DAT_08022890;
  puVar7 = (uint *)DAT_08022890[0x10];
  if (puVar7 <= param_1) {
    puVar7 = (uint *)((int)param_1 + 3U & 0xfffffffc);
  }
  puVar7 = puVar7 + 3;
  if (puVar7 <= (uint *)*DAT_08022890) {
    if (DAT_08022890[1] <= DAT_08022890[0xc]) {
      DAT_08022890[0xc] = DAT_08022890[0xc] - 1;
      iVar2 = GUI_ALLOC__CalcHandleCount();
      puVar1[0xc] = puVar1[0xc] + 1;
      if (iVar2 != 0) {
        return 0;
      }
    }
    puVar1[1] = puVar1[1] - 1;
    uVar3 = puVar1[9];
    puVar1[9] = *(uint *)(puVar1[0xd] + uVar3 * 8 + 4);
    *(undefined1 *)(puVar1[0xd] + uVar3 * 8) = 1;
    if (uVar3 != 0) {
LAB_08022712:
      uVar8 = 0xf;
      do {
        if ((uint *)puVar1[uVar8 * 2 + 0x10] <= puVar7) break;
        if ((uint *)puVar1[uVar8 * 2 + 0xe] <= puVar7) {
          uVar8 = uVar8 - 1;
          break;
        }
        uVar8 = uVar8 - 2;
      } while (uVar8 < 0x80000000);
      for (; uVar8 < 0x10; uVar8 = uVar8 + 1) {
        uVar4 = puVar1[uVar8 * 2 + 0x11];
        if (uVar4 != 0) {
          param_1 = *(uint **)(uVar4 + 8);
        }
        if (uVar4 != 0 && param_1 != (uint *)0x0) {
          puVar11 = (uint *)param_1[1];
          while( true ) {
            if (puVar7 <= puVar11) {
              if ((uint)((int)puVar11 - (int)puVar7) < puVar1[0x10] + 0xc) {
                puVar7 = puVar11;
              }
              GUI_ALLOC__InsertFreeBlock(param_1);
              *(uint **)(puVar1[0xd] + uVar3 * 8 + 4) = param_1;
              param_1[4] = (uint)param_1;
              *param_1 = uVar3;
              param_1[1] = (uint)puVar7;
              param_1[2] = 0;
              *(uint **)((int)param_1 + (int)puVar7 + -4) = puVar7;
              if ((int)puVar7 < (int)puVar11) {
                GUI_ALLOC__FreeBlock((int)puVar11 - (int)puVar7);
              }
              return uVar3;
            }
            uVar4 = param_1[2];
            if (uVar4 != 0) {
              param_1 = *(uint **)(uVar4 + 8);
            }
            if (uVar4 == 0 || param_1 == (uint *)0x0) break;
            puVar11 = (uint *)param_1[1];
          }
        }
      }
      param_1 = (uint *)puVar1[0xe];
      puVar11 = (uint *)((int)param_1 + (puVar1[3] - 1));
      do {
        uVar8 = param_1[1];
        if ((*param_1 == 0) && (puVar12 = (uint *)((int)param_1 + uVar8), puVar12 < puVar11)) {
          uVar4 = *puVar12;
          uVar13 = puVar12[1];
          if ((uVar4 != 0) && (*(char *)(puVar1[0xd] + uVar4 * 8) == '\x01')) {
            uVar9 = puVar1[0xb];
            uVar5 = 0xf;
            do {
              if (puVar1[uVar5 * 2 + 0x10] <= uVar8) break;
              if (puVar1[uVar5 * 2 + 0xe] <= uVar8) {
                uVar5 = uVar5 - 1;
                break;
              }
              uVar5 = uVar5 - 2;
            } while (uVar5 < 0x80000000);
            if (uVar5 < 0x10) {
              *puVar1 = *puVar1 - uVar8;
              uVar6 = param_1[2];
              puVar10 = (uint *)param_1[3];
              if (uVar6 != 0) {
                *(uint **)(uVar6 + 4) = puVar10;
              }
              if (puVar10 == (uint *)0x0) {
                puVar1[uVar5 * 2 + 0x11] = uVar6;
              }
              else {
                *puVar10 = uVar6;
              }
            }
            *(uint **)(puVar1[0xd] + *puVar12 * 8 + 4) = param_1;
            memmove(param_1,puVar12,uVar13);
            if (uVar4 == uVar9) {
              puVar1[0xd] = puVar1[0xd] - ((int)puVar12 - (int)param_1);
            }
            puVar12 = (uint *)GUI_ALLOC__FreeBlock(uVar8,(int)param_1 + uVar13);
            if ((puVar7 != (uint *)0x0) && (puVar7 <= puVar12)) goto LAB_08022712;
            uVar8 = uVar13;
          }
        }
        param_1 = (uint *)((int)param_1 + uVar8);
        if (puVar11 <= param_1) {
          puVar1[1] = puVar1[1] + 1;
          *(uint *)(puVar1[0xd] + uVar3 * 8 + 4) = puVar1[9];
          *(undefined1 *)(puVar1[0xd] + uVar3 * 8) = 0;
          puVar1[9] = uVar3;
          return 0;
        }
      } while( true );
    }
  }
  return 0;
}

