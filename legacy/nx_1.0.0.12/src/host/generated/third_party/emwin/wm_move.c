/*
 * generated/third_party/emwin/wm_move.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802c988 .. 0x0802ccf8
 */
#include "ghidra_types.h"

// ===== 0802c988 WM__MoveWindowEx

/* WARNING: Restarted to delay deadcode elimination for space: stack */

void WM__MoveWindowEx(undefined4 param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  int iVar7;
  code *pcVar8;
  int iStack_70;
  int iStack_68;
  uint uStack_60;
  int iStack_58;
  int aiStack_54 [3];
  uint uStack_48;
  undefined4 uStack_30;
  int iStack_2c;
  int iStack_28;
  
  uStack_30 = param_1;
  iStack_2c = param_2;
  iStack_28 = param_3;
  aiStack_54[0] = GUI_ALLOC_LockH(param_1);
  iVar7 = (int)*(short *)(aiStack_54[0] + 8);
  iStack_58 = (int)*(short *)(aiStack_54[0] + 10);
  GUI_ALLOC_UnlockH(aiStack_54);
  iVar4 = DAT_0802cb30;
  piVar1 = DAT_0802cb2c;
  iVar2 = *(int *)(DAT_0802cb30 + (uint)*(byte *)(*DAT_0802cb2c + 0x11) * 4);
  uStack_60 = (**(code **)(*(int *)(iVar2 + 0xc) + 0x28))(iVar2,8);
  if (0x17 < uStack_60) {
    uStack_60 = 0x20;
  }
  puVar3 = *(undefined4 **)(*(int *)(iVar4 + (uint)*(byte *)(*piVar1 + 0x11) * 4) + 0x10);
  pcVar8 = (code *)*puVar3;
  uStack_48 = (uint)(puVar3[1] != DAT_0802cb34);
  iVar4 = GUI__FreeStreamBuffer(0);
  if (iVar4 != 0) {
    return;
  }
  iVar4 = *piVar1;
  iVar2 = ((param_2 + iVar7) - (int)*(short *)(iVar4 + 0xc)) + -1;
  if (iVar2 < 1) {
    iStack_70 = iVar7;
  }
  else {
    iStack_70 = iVar7 - iVar2;
  }
  if (param_2 < *(short *)(iVar4 + 8)) {
    iStack_68 = *(short *)(iVar4 + 8) - param_2;
    param_2 = param_2 + iStack_68;
    iStack_70 = iStack_70 - iStack_68;
  }
  else {
    iStack_68 = 0;
  }
  if (iStack_70 < 1) {
    return;
  }
  iVar2 = ((param_3 + iStack_58) - (int)*(short *)(iVar4 + 0xe)) + -1;
  if (0 < iVar2) {
    iStack_58 = iStack_58 - iVar2;
  }
  if (param_3 < *(short *)(iVar4 + 10)) {
    iVar4 = *(short *)(iVar4 + 10) - param_3;
    param_3 = param_3 + iVar4;
    iStack_58 = iStack_58 - iVar4;
  }
  else {
    iVar4 = 0;
  }
  if (iStack_58 < 1) {
    return;
  }
  do {
    iVar2 = GUI_MEMDEV_GetDataPtr(uStack_30);
    puVar5 = (undefined4 *)
             GUI__DrawBitmapStream
                       (param_2,param_3,iVar2 + iVar7 * iVar4 * 4 + iStack_68 * 4,iStack_70);
    if (puVar5 == (undefined4 *)0x0) {
      return;
    }
    if ((uStack_48 != 0) &&
       (iVar2 = GUI__CompactPixels_thunk(puVar5,iStack_70,uStack_60,puVar3), iVar2 == 0)) {
      iVar2 = iVar7;
      if ((code *)puVar3[4] == (code *)0x0) {
        do {
          uVar6 = (*pcVar8)(*puVar5);
          *puVar5 = uVar6;
          iVar2 = iVar2 + -1;
          puVar5 = puVar5 + 1;
        } while (iVar2 != 0);
      }
      else {
        (*(code *)puVar3[4])(puVar5,puVar5,iVar7,4);
      }
    }
    LCD_DrawBitmap(param_2,param_3,iStack_70,1);
    iVar4 = iVar4 + 1;
    iStack_58 = iStack_58 + -1;
    param_3 = param_3 + 1;
  } while (iStack_58 != 0);
  return;
}

// ===== 0802cb38 GUI__FreeStreamBuffer

void GUI__FreeStreamBuffer(int param_1)

{
  undefined1 *puVar1;
  undefined1 auStack_10 [4];
  undefined1 auStack_c [4];
  undefined1 auStack_8 [4];
  
  puVar1 = auStack_8;
  if (param_1 == 0) {
    puVar1 = (undefined1 *)0x0;
  }
  GUI__GetStreamBuffer(auStack_10,auStack_c,puVar1,0);
  return;
}

// ===== 0802cb52 GUI__CompactPixels_thunk

void GUI__CompactPixels_thunk(void)

{
  GUI__CompactPixels();
  return;
}

// ===== 0802cb62 GUI__CompactPixels

undefined4
GUI__CompactPixels(byte *param_1,int param_2,int param_3,undefined4 *param_4,byte *param_5)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  byte *pbVar6;
  int iVar7;
  code *pcVar8;
  
  if (param_5 == (byte *)0x0) {
    param_5 = param_1;
  }
  pcVar8 = (code *)*param_4;
  if (param_3 < 9) {
    if (param_3 == 1) {
      do {
        cVar2 = (*pcVar8)(*(undefined4 *)param_1);
        bVar3 = cVar2 << 7;
        iVar7 = 0;
        pbVar6 = param_1 + 4;
        bVar4 = bVar3;
        if (param_2 != 1) {
          cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 4));
          bVar4 = bVar3 | cVar2 << 6;
          iVar7 = 0;
          pbVar6 = param_1 + 8;
          if (param_2 != 2) {
            cVar1 = (*pcVar8)(*(undefined4 *)(param_1 + 8));
            bVar4 = bVar3 | cVar2 << 6 | cVar1 << 5;
            iVar7 = 0;
            pbVar6 = param_1 + 0xc;
            if (param_2 != 3) {
              cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 0xc));
              bVar4 = bVar4 | cVar2 << 4;
              iVar7 = 0;
              pbVar6 = param_1 + 0x10;
              if (param_2 != 4) {
                cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 0x10));
                bVar4 = bVar4 | cVar2 << 3;
                iVar7 = 0;
                pbVar6 = param_1 + 0x14;
                if (param_2 != 5) {
                  cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 0x14));
                  bVar4 = bVar4 | cVar2 << 2;
                  iVar7 = 0;
                  pbVar6 = param_1 + 0x18;
                  if (param_2 != 6) {
                    cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 0x18));
                    bVar4 = bVar4 | cVar2 << 1;
                    iVar7 = 0;
                    pbVar6 = param_1 + 0x1c;
                    if (param_2 != 7) {
                      pbVar6 = param_1 + 0x20;
                      bVar3 = (*pcVar8)(*(undefined4 *)(param_1 + 0x1c));
                      bVar4 = bVar3 | bVar4;
                      iVar7 = param_2 + -8;
                    }
                  }
                }
              }
            }
          }
        }
        *param_5 = bVar4;
        param_1 = pbVar6;
        param_2 = iVar7;
        param_5 = param_5 + 1;
      } while (iVar7 != 0);
    }
    else if (param_3 == 2) {
      do {
        cVar2 = (*pcVar8)(*(undefined4 *)param_1);
        bVar3 = cVar2 << 6;
        iVar7 = 0;
        pbVar6 = param_1 + 4;
        bVar4 = bVar3;
        if (param_2 != 1) {
          cVar2 = (*pcVar8)(*(undefined4 *)(param_1 + 4));
          bVar4 = bVar3 | cVar2 << 4;
          iVar7 = 0;
          pbVar6 = param_1 + 8;
          if (param_2 != 2) {
            cVar1 = (*pcVar8)(*(undefined4 *)(param_1 + 8));
            bVar4 = bVar3 | cVar2 << 4 | cVar1 << 2;
            iVar7 = 0;
            pbVar6 = param_1 + 0xc;
            if (param_2 != 3) {
              pbVar6 = param_1 + 0x10;
              bVar3 = (*pcVar8)(*(undefined4 *)(param_1 + 0xc));
              bVar4 = bVar3 | bVar4;
              iVar7 = param_2 + -4;
            }
          }
        }
        *param_5 = bVar4;
        param_1 = pbVar6;
        param_2 = iVar7;
        param_5 = param_5 + 1;
      } while (iVar7 != 0);
    }
    else if (param_3 == 4) {
      do {
        cVar2 = (*pcVar8)(*(undefined4 *)param_1);
        bVar4 = cVar2 << 4;
        iVar7 = 0;
        pbVar6 = param_1 + 4;
        if (param_2 != 1) {
          pbVar6 = param_1 + 8;
          bVar3 = (*pcVar8)(*(undefined4 *)(param_1 + 4));
          bVar4 = bVar3 | bVar4;
          iVar7 = param_2 + -2;
        }
        *param_5 = bVar4;
        param_1 = pbVar6;
        param_2 = iVar7;
        param_5 = param_5 + 1;
      } while (iVar7 != 0);
    }
    else if (param_3 == 8) {
      if ((code *)param_4[4] == (code *)0x0) {
        do {
          bVar4 = (*pcVar8)(*(undefined4 *)param_1);
          *param_5 = bVar4;
          param_2 = param_2 + -1;
          param_1 = param_1 + 4;
          param_5 = param_5 + 1;
        } while (param_2 != 0);
      }
      else {
        (*(code *)param_4[4])(param_1,param_5,param_2,1);
      }
    }
  }
  else {
    if (0x10 < param_3) {
      return 0;
    }
    if ((code *)param_4[4] == (code *)0x0) {
      do {
        uVar5 = (*pcVar8)(*(undefined4 *)param_1);
        *(undefined2 *)param_5 = uVar5;
        param_2 = param_2 + -1;
        param_1 = param_1 + 4;
        param_5 = param_5 + 2;
      } while (param_2 != 0);
    }
    else {
      (*(code *)param_4[4])(param_1,param_5,param_2,2);
    }
  }
  return 1;
}

