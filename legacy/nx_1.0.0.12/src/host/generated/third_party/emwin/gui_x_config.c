/*
 * generated/third_party/emwin/gui_x_config.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801e558 .. 0x0801ec68
 */
#include "ghidra_types.h"

// ===== 0801e558 Buzzer_Tick

/* 10 ms beeper sequencer and key scan */

uint Buzzer_Tick(void)

{
  int *piVar1;
  byte *pbVar2;
  char cVar3;
  ushort uVar4;
  char *pcVar5;
  uint uVar6;
  int iVar7;
  uint unaff_r7;
  
  piVar1 = DAT_0801e594;
  iVar7 = DAT_0801e594[1];
  DAT_0801e594[1] = iVar7 + 1U;
  if (9 < iVar7 + 1U) {
    piVar1[1] = 0;
  }
  *piVar1 = *piVar1 + 1;
  Key_Scan();
  pcVar5 = DAT_080122d8;
  switch(*DAT_080122d8) {
  case '\0':
    return (int)*DAT_080122d8;
  case '\x01':
    Buzzer_Off();
    *pcVar5 = '\x02';
    pcVar5[0xc] = '\0';
    uVar4 = *(ushort *)(*(int *)(pcVar5 + 4) + 4);
    *(ushort *)(pcVar5 + 0xe) = uVar4;
    return (uint)uVar4;
  case '\x02':
    pbVar2 = (byte *)(DAT_080122d8 + 0xc);
    piVar1 = (int *)(DAT_080122d8 + 8);
    uVar6 = (uint)*(ushort *)(*piVar1 + (uint)*pbVar2 * 4);
    *DAT_080122d8 = '\x03';
    *(short *)(pcVar5 + 0x10) = *(short *)(*piVar1 + (uint)*pbVar2 * 4 + 2) * 10;
    if (uVar6 == 0) {
      uVar6 = Buzzer_Off(unaff_r7);
      return uVar6;
    }
    if (uVar6 < 100) {
      uVar6 = 100;
    }
    if (5000 < uVar6) {
      uVar6 = 5000;
    }
    Buzzer_TimInit(DAT_080122d4 / uVar6 & 0xffff,*(undefined4 *)(pcVar5 + 0x14),
                   *(undefined2 *)(*(int *)(pcVar5 + 4) + 6));
    return unaff_r7;
  case '\x03':
    if (*(short *)(DAT_080122d8 + 0x10) != 0) {
      *(short *)(DAT_080122d8 + 0x10) = *(short *)(DAT_080122d8 + 0x10) + -1;
    }
    if (*(ushort *)(pcVar5 + 0x10) != 0) {
      return (uint)*(ushort *)(pcVar5 + 0x10);
    }
    cVar3 = pcVar5[0xc];
    pcVar5[0xc] = cVar3 + 1U;
    if ((ushort)(byte)(cVar3 + 1U) < **(ushort **)(pcVar5 + 4)) {
      *pcVar5 = '\x02';
      return 2;
    }
    if (*(short *)(pcVar5 + 0xe) != 0) {
      *(short *)(pcVar5 + 0xe) = *(short *)(pcVar5 + 0xe) + -1;
    }
    if (*(short *)(pcVar5 + 0xe) != 0) {
      *pcVar5 = '\x02';
      pcVar5[0xc] = '\0';
      return 0;
    }
  }
  Buzzer_Off();
  *pcVar5 = '\0';
  return 0;
}

// ===== 0801e57c GUI_X_IncTick

void GUI_X_IncTick(void)

{
  undefined4 unaff_r7;
  
  vPortEnterCritical();
  *DAT_0801e598 = *DAT_0801e598 + 1;
  vPortExitCritical(unaff_r7);
  return;
}

// ===== 0801e59c GUI_X_ExecIdleHook

void GUI_X_ExecIdleHook(void)

{
  if ((code *)*DAT_0801e5a8 == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0801e5a6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*DAT_0801e5a8)();
  return;
}

// ===== 0801e5ac GUI_X_Config

/* emWin memory pool (0x2000 bytes) */

void GUI_X_Config(void)

{
  GUI_ALLOC_AssignMemory(DAT_0801e5c8,0x2000);
  GUI_ALLOC_SetAvBlockSize(0x20);
  *(undefined4 *)(DAT_08022090 + 8) = DAT_0801e5cc;
  return;
}

// ===== 0801e5d0 GUI_ALLOC_Init

/* emWin */

void GUI_ALLOC_Init(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  puVar1 = DAT_0801e648;
  *DAT_0801e648 = DAT_0801e644;
  WM__AddCriticalHandle(puVar1);
  puVar1 = DAT_0801e64c;
  iVar2 = DAT_0801e64c[2];
  uVar3 = GUI_ALLOC__Alloc(iVar2 * 0xb0);
  puVar1[4] = uVar3;
  GUI__memset(uVar3,0,iVar2 * 0xb0);
  *puVar1 = 0xffffffff;
  GUI_X_Unlock();
  iVar2 = 0;
  if ((int)puVar1[2] < 1) {
    return;
  }
  while( true ) {
    iVar4 = GUI_X_GetTaskId();
    iVar5 = *(int *)(puVar1[4] + iVar2 * 0xb0);
    if (iVar5 == iVar4) {
      return;
    }
    if (iVar5 == 0) break;
    iVar2 = iVar2 + 1;
    if ((int)puVar1[2] <= iVar2) {
      return;
    }
  }
  *(int *)(puVar1[4] + iVar2 * 0xb0) = iVar4;
  return;
}

// ===== 0801e650 Lcd_InitController_thunk

void Lcd_InitController_thunk(void)

{
  undefined4 *puVar1;
  
  vTaskDelay(10);
  puVar1 = DAT_080113a8;
  *DAT_080113a8 = 1;
  vTaskDelay(10);
  puVar1[1] = 1;
  vTaskDelay(10);
  *puVar1 = 1;
  vTaskDelay(10);
  Lcd_WriteCommand(0x11);
  vTaskDelay(0x78);
  Lcd_WriteCommand(0xb2);
  Lcd_WriteData(0xc);
  Lcd_WriteData(0xc);
  Lcd_WriteData(0);
  Lcd_WriteData(0x33);
  Lcd_WriteData(0x33);
  Lcd_WriteCommand(0xb7);
  Lcd_WriteData(0x35);
  Lcd_WriteCommand(0x3a);
  Lcd_WriteData(5);
  Lcd_WriteCommand(0x36);
  Lcd_WriteData(0xc0);
  Lcd_WriteCommand(0x21);
  Lcd_WriteCommand(0xbb);
  Lcd_WriteData(0x1c);
  Lcd_WriteCommand(0xc2);
  Lcd_WriteData(1);
  Lcd_WriteCommand(0xc3);
  Lcd_WriteData(0x55);
  Lcd_WriteCommand(0xc4);
  Lcd_WriteData(0x20);
  Lcd_WriteCommand(0xc6);
  Lcd_WriteData(0xf);
  Lcd_WriteCommand(0xd0);
  Lcd_WriteData(0xa4);
  Lcd_WriteData(0xa1);
  Lcd_WriteCommand(0xe0);
  Lcd_WriteData(0xd0);
  Lcd_WriteData(0);
  Lcd_WriteData(5);
  Lcd_WriteData(0xd);
  Lcd_WriteData(0xf);
  Lcd_WriteData(0x2b);
  Lcd_WriteData(0x3b);
  Lcd_WriteData(0x44);
  Lcd_WriteData(0x4a);
  Lcd_WriteData(0x18);
  Lcd_WriteData(0xf);
  Lcd_WriteData(0xb);
  Lcd_WriteData(0x1f);
  Lcd_WriteData(0x22);
  Lcd_WriteCommand(0xe1);
  Lcd_WriteData(0xd0);
  Lcd_WriteData(0);
  Lcd_WriteData(5);
  Lcd_WriteData(0xd);
  Lcd_WriteData(0x10);
  Lcd_WriteData(0x2b);
  Lcd_WriteData(0x3d);
  Lcd_WriteData(0x54);
  Lcd_WriteData(0x50);
  Lcd_WriteData(0x2f);
  Lcd_WriteData(0x1f);
  Lcd_WriteData(0x1f);
  Lcd_WriteData(0x1f);
  Lcd_WriteData(0x23);
  Lcd_WriteCommand(0x28);
  return;
}

// ===== 0801e654 LCD_X_Config

/* emWin display driver, 240x320 */

undefined4 LCD_X_Config(void)

{
  code *pcVar1;
  undefined4 uVar2;
  int local_18;
  
  GUI_DEVICE_CreateAndLink(DAT_0801e684,DAT_0801e680,0);
  LCD_SetSizeEx(0,0xf0,0x140);
  uVar2 = 1;
  local_18 = GUI_DEVICE__GetpDriver(0);
  if ((local_18 != 0) &&
     (pcVar1 = (code *)(**(code **)(*(int *)(local_18 + 0xc) + 0x24))(&local_18,10),
     pcVar1 != (code *)0x0)) {
    (*pcVar1)(local_18,0xf0,0x140);
    uVar2 = 0;
  }
  return uVar2;
}

// ===== 0801e688 LCD_X_DisplayDriver

/* init command calls Lcd_InitController */

longlong LCD_X_DisplayDriver(undefined4 param_1,int param_2)

{
  uint unaff_r7;
  
  if (param_2 == 1) {
    Lcd_InitController_thunk();
    return (ulonglong)unaff_r7 << 0x20;
  }
  return CONCAT44(unaff_r7,0xffffffff);
}

// ===== 0801e69c GUI__InitLayers

uint GUI__InitLayers(void)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  code *pcVar4;
  uint uVar5;
  int in_r3;
  int local_18;
  
  iVar2 = *(int *)(DAT_0801e740 + (uint)*(byte *)(*DAT_0801e73c + 0x11) * 4);
  local_18 = in_r3;
  (**(code **)(*(int *)(iVar2 + 0xc) + 0x30))(iVar2,*DAT_0801e73c + 8);
  uVar3 = GUI_ALLOC__InitHandleTable();
  if (uVar3 == 0) {
    iVar2 = 0;
    do {
      local_18 = GUI_DEVICE__GetpDriver(iVar2);
      if (local_18 != 0) {
        pcVar4 = (code *)(**(code **)(*(int *)(local_18 + 0xc) + 0x24))(&local_18,0xc);
        if (pcVar4 == (code *)0x0) {
          return 1;
        }
        uVar5 = (*pcVar4)(local_18);
        uVar3 = uVar3 | uVar5;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
    if (uVar3 == 0) {
      GUI__ReinitLayers();
      piVar1 = DAT_0801e744;
      iVar2 = 0xf;
      do {
        local_18 = GUI_DEVICE__GetpDriver(iVar2);
        if (local_18 != 0) {
          GUI_SelectLayer(iVar2);
          (**(code **)(*piVar1 + 8))(4);
          LCD_FillRect(0,0,0x3fff);
          (**(code **)(*piVar1 + 8))(0);
          pcVar4 = (code *)(**(code **)(*(int *)(local_18 + 0xc) + 0x24))(&local_18,0xe);
          if (pcVar4 != (code *)0x0) {
            (*pcVar4)(local_18);
          }
        }
        iVar2 = iVar2 + -1;
      } while (-1 < iVar2);
    }
  }
  return uVar3;
}

// ===== 0801e748 LCD_SetOrg

void LCD_SetOrg(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  GUI_Lock();
  *DAT_0801e778 = (short)param_1;
  *DAT_0801e77c = (short)param_2;
  iVar1 = *(int *)(DAT_0801e784 + (uint)*(byte *)(*DAT_0801e780 + 0x11) * 4);
  (**(code **)(*(int *)(iVar1 + 0xc) + 0x20))(iVar1,param_1,param_2);
  GUI_Unlock();
  return;
}

// ===== 0801e788 WM_Init

/* emWin */

void WM_Init(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  
  piVar1 = DAT_0801e844;
  iVar8 = DAT_0801e840;
  if (*(char *)(DAT_0801e840 + 1) != '\0') {
    return;
  }
  *(undefined4 *)(DAT_0801e840 + 0x10) = 0;
  *(undefined4 *)(iVar8 + 0x34) = 0;
  puVar3 = DAT_0801e84c;
  uVar2 = DAT_0801e848;
  *(undefined4 *)(*piVar1 + 0x44) = 0;
  *(undefined2 *)(iVar8 + 4) = 0;
  *(undefined2 *)(iVar8 + 2) = 0;
  iVar8 = 0;
  do {
    iVar6 = GUI_DEVICE__GetpDriver(iVar8);
    if (iVar6 != 0) {
      uVar7 = WM_CreateWindowAsChild(0,0,0x3fff,0x3fff,0xffffffff,2,uVar2,0);
      puVar3[iVar8] = uVar7;
      puVar3[iVar8 + 0x10] = 0xfffffff;
      WM_InvalidateRect(uVar7,0);
    }
    iVar5 = DAT_0801e858;
    iVar4 = DAT_0801e854;
    iVar6 = DAT_0801e850;
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x10);
  iVar8 = 0;
  do {
    GUI__LinkList(iVar6 + iVar8 * 8);
    GUI__LinkList(iVar4 + iVar8 * 8);
    GUI__LinkList(iVar5 + iVar8 * 8);
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x10);
  WM_SelectWindow(*puVar3);
  *(undefined1 *)(*DAT_0801e844 + 0x54) = 1;
  iVar8 = DAT_0801e840;
  *(undefined1 *)(DAT_0801e840 + 1) = 1;
  *(undefined4 *)(iVar8 + 0x3c) = DAT_0801e85c;
  WM__AddCriticalHandle((undefined4 *)(iVar8 + 0x3c));
  return;
}

// ===== 0801e792 WM_Init_body

void WM_Init_body(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  
  piVar1 = DAT_0801e844;
  iVar8 = DAT_0801e840;
  *(undefined4 *)(DAT_0801e840 + 0x10) = 0;
  *(undefined4 *)(iVar8 + 0x34) = 0;
  puVar3 = DAT_0801e84c;
  uVar2 = DAT_0801e848;
  *(undefined4 *)(*piVar1 + 0x44) = 0;
  *(undefined2 *)(iVar8 + 4) = 0;
  *(undefined2 *)(iVar8 + 2) = 0;
  iVar8 = 0;
  do {
    iVar6 = GUI_DEVICE__GetpDriver(iVar8);
    if (iVar6 != 0) {
      uVar7 = WM_CreateWindowAsChild(0,0,0x3fff,0x3fff,0xffffffff,2,uVar2,0);
      puVar3[iVar8] = uVar7;
      puVar3[iVar8 + 0x10] = 0xfffffff;
      WM_InvalidateRect(uVar7,0);
    }
    iVar5 = DAT_0801e858;
    iVar4 = DAT_0801e854;
    iVar6 = DAT_0801e850;
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x10);
  iVar8 = 0;
  do {
    GUI__LinkList(iVar6 + iVar8 * 8);
    GUI__LinkList(iVar4 + iVar8 * 8);
    GUI__LinkList(iVar5 + iVar8 * 8);
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x10);
  WM_SelectWindow(*puVar3);
  *(undefined1 *)(*DAT_0801e844 + 0x54) = 1;
  iVar8 = DAT_0801e840;
  *(undefined1 *)(DAT_0801e840 + 1) = 1;
  *(undefined4 *)(iVar8 + 0x3c) = DAT_0801e85c;
  WM__AddCriticalHandle((undefined4 *)(iVar8 + 0x3c));
  return;
}

// ===== 0801e860 GUI_ALLOC__InitBlocks

void GUI_ALLOC__InitBlocks(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  
  puVar2 = DAT_0801e8dc;
  iVar1 = DAT_0801e8d8;
  iVar7 = *(int *)(DAT_0801e8d8 + 8);
  if (0 < iVar7) {
    puVar5 = *(undefined4 **)(DAT_0801e8d8 + 0x10);
    iVar8 = 0;
    puVar6 = puVar5;
    do {
      __aeabi_memcpy4(puVar5 + 1,*puVar2,0xa8);
      *puVar6 = 0;
      puVar4 = puVar5 + 3;
      iVar3 = *(int *)(iVar1 + 0x10) + iVar8 * 0xb0;
      puVar5 = puVar5 + 0x2c;
      *(undefined4 **)(iVar3 + 0x18) = puVar4;
      *(int *)(iVar3 + 0x3c) = iVar3 + 4;
      *(int *)(iVar3 + 0x40) = iVar3 + 8;
      *(int *)(iVar3 + 0x44) = iVar3 + 4;
      iVar7 = iVar7 + -1;
      iVar8 = iVar8 + 1;
      puVar6 = puVar6 + 0x2c;
    } while (iVar7 != 0);
  }
  GUI_Lock();
  iVar7 = *(int *)(iVar1 + 0xc) + -1;
  *(int *)(iVar1 + 0xc) = iVar7;
  if (iVar7 == 0) {
    return;
  }
  return;
}

// ===== 0801e8e0 WM_Exec1

/* emWin: one redraw/timer step */

undefined4 WM_Exec1(void)

{
  short sVar1;
  bool bVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  uint uVar10;
  int iVar11;
  uint local_108;
  int local_104;
  undefined1 auStack_100 [168];
  int local_58 [4];
  int local_48;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined4 local_30;
  undefined4 local_2c;
  
  uVar9 = 0;
  GUI_Lock();
  iVar8 = DAT_0801ec58;
  if (*(code **)(DAT_0801ec58 + 0x30) != (code *)0x0) {
    (**(code **)(DAT_0801ec58 + 0x30))();
  }
  if (*(int *)(iVar8 + 0x38) != 0) {
    GUI_Lock();
    iVar5 = *(int *)(iVar8 + 0x10);
    while (iVar5 != 0) {
      local_108 = GUI_ALLOC_LockH(iVar5);
      if ((*(ushort *)(local_108 + 0x28) & 0x8000) == 0) {
        iVar5 = *(int *)(local_108 + 0x14);
        GUI_ALLOC_UnlockH(&local_108);
      }
      else {
        iVar7 = *(int *)(local_108 + 0x14);
        GUI_ALLOC_UnlockH(&local_108);
        WM_DeleteWindow(iVar5);
        iVar5 = iVar7;
      }
    }
    *(undefined4 *)(iVar8 + 0x38) = 0;
    GUI_Unlock();
  }
  if (*(code **)(DAT_0801ec58 + 0x1c) != (code *)0x0) {
    (**(code **)(DAT_0801ec58 + 0x1c))();
  }
  piVar3 = DAT_0801ec60;
  puVar4 = DAT_0801ec5c;
  if (((code *)*DAT_0801ec5c != (code *)0x0) &&
     (iVar5 = (*(code *)*DAT_0801ec5c)(), iVar8 = DAT_0801ec58, iVar5 != 0)) goto LAB_0801e96c;
  if (*(char *)(*piVar3 + 0x54) != '\0') {
    iVar5 = GUI_GetKeyEvent();
    iVar8 = DAT_0801ec58;
    while (iVar5 != 0) {
LAB_0801e96c:
      do {
        uVar9 = 1;
        if (*(int *)(iVar8 + 0x38) != 0) {
          GUI_Lock();
          iVar5 = *(int *)(iVar8 + 0x10);
          while (iVar5 != 0) {
            local_108 = GUI_ALLOC_LockH(iVar5);
            if ((*(ushort *)(local_108 + 0x28) & 0x8000) == 0) {
              iVar5 = *(int *)(local_108 + 0x14);
              GUI_ALLOC_UnlockH(&local_108);
            }
            else {
              iVar7 = *(int *)(local_108 + 0x14);
              GUI_ALLOC_UnlockH(&local_108);
              WM_DeleteWindow(iVar5);
              iVar5 = iVar7;
            }
          }
          *(undefined4 *)(iVar8 + 0x38) = 0;
          GUI_Unlock();
        }
        if (*(code **)(iVar8 + 0x1c) != (code *)0x0) {
          (**(code **)(iVar8 + 0x1c))();
        }
      } while (((code *)*puVar4 != (code *)0x0) && (iVar5 = (*(code *)*puVar4)(), iVar5 != 0));
      if (*(char *)(*piVar3 + 0x54) == '\0') break;
      iVar5 = GUI_GetKeyEvent();
    }
  }
  if ((*(char *)(*piVar3 + 0x54) == '\0') || (*(short *)(DAT_0801ec58 + 4) == 0)) {
    local_48 = 0;
  }
  else {
    local_48 = 1;
    if (*(undefined4 **)(DAT_0801ec58 + 0x20) == (undefined4 *)0x0) {
      LCD_InitLayers(1);
    }
    else {
      (*(code *)**(undefined4 **)(DAT_0801ec58 + 0x20))();
    }
  }
  GUI_Unlock();
  iVar8 = DAT_0801ec58;
  if ((*(char *)(*piVar3 + 0x54) != '\0') && (*(short *)(DAT_0801ec58 + 4) != 0)) {
    GUI_Lock();
    iVar5 = 1;
    iVar8 = *(int *)(iVar8 + 0x34);
    if (iVar8 == 0) {
      iVar8 = *(int *)(DAT_0801ec58 + 0x10);
    }
    GUI_SaveContext(auStack_100);
    local_2c = *(undefined4 *)(*DAT_0801ec60 + 0x30);
    local_30 = *(undefined4 *)(*DAT_0801ec60 + 0x34);
    iVar7 = 0;
    if (iVar8 != 0) {
      do {
        bVar2 = false;
        local_58[0] = iVar8;
        local_104 = GUI_ALLOC_LockH(iVar8);
        local_40 = *(undefined4 *)(local_104 + 8);
        uStack_3c = *(undefined4 *)(local_104 + 0xc);
        iVar11 = *(int *)(local_104 + 0x18);
        iVar7 = *(int *)(local_104 + 0x10);
        uVar10 = *(uint *)(local_104 + 0x28);
        GUI_ALLOC_UnlockH(&local_104);
        if ((uVar10 & 0x4020) != 0) {
          if ((iVar7 != 0) && (iVar7 = WM__ClipAtParentBorders(&local_40,local_58[0]), iVar7 != 0))
          {
            WM_SelectWindow(local_58[0]);
            if ((uVar10 & 4) == 0) {
              WM__PaintWindow(local_58[0]);
              bVar2 = true;
            }
            else {
              local_108 = 1;
              if (iVar11 != 0) {
                local_108 = ~uVar10 & 1;
              }
              GUI__DrawBitmapScaled(&local_40,DAT_0801ec64,local_58,0);
            }
          }
          local_104 = GUI_ALLOC_LockH(local_58[0]);
          uVar10 = *(uint *)(local_104 + 0x28);
          uVar6 = uVar10 & 0xffffbfdf;
          *(uint *)(local_104 + 0x28) = uVar6;
          if ((uVar10 & 0x2000) != 0) {
            *(uint *)(local_104 + 0x28) = uVar6 | 4;
          }
          GUI_ALLOC_UnlockH(&local_104);
          *(short *)(DAT_0801ec58 + 4) = *(short *)(DAT_0801ec58 + 4) + -1;
          if (bVar2) {
            iVar5 = iVar5 + -1;
          }
        }
        iVar8 = WM_H2P(iVar8);
        iVar8 = *(int *)(iVar8 + 0x14);
        iVar7 = iVar8;
      } while (iVar8 != 0 && iVar5 != 0);
    }
    iVar8 = DAT_0801ec58;
    *(int *)(DAT_0801ec58 + 0x34) = iVar7;
    GUI_SetColor(local_2c);
    GUI_SetBkColor(local_30);
    GUI_RestoreContext(auStack_100);
    GUI_Unlock();
    sVar1 = *(short *)(iVar8 + 4);
    iVar8 = DAT_0801ec58;
    piVar3 = DAT_0801ec60;
    while (((DAT_0801ec58 = iVar8, DAT_0801ec60 = piVar3, sVar1 != 0 &&
            (uVar9 = 1, *(char *)(*piVar3 + 0x54) != '\0')) && (*(short *)(iVar8 + 4) != 0))) {
      GUI_Lock();
      iVar5 = 1;
      iVar8 = *(int *)(iVar8 + 0x34);
      if (iVar8 == 0) {
        iVar8 = *(int *)(DAT_0801ec58 + 0x10);
      }
      GUI_SaveContext(auStack_100);
      local_38 = *(undefined4 *)(*piVar3 + 0x30);
      local_30 = *(undefined4 *)(*piVar3 + 0x34);
      if (iVar8 == 0) {
        iVar8 = 0;
      }
      else {
        do {
          bVar2 = false;
          local_58[0] = iVar8;
          local_104 = GUI_ALLOC_LockH(iVar8);
          local_40 = *(undefined4 *)(local_104 + 8);
          uStack_3c = *(undefined4 *)(local_104 + 0xc);
          iVar11 = *(int *)(local_104 + 0x18);
          iVar7 = *(int *)(local_104 + 0x10);
          uVar10 = *(uint *)(local_104 + 0x28);
          GUI_ALLOC_UnlockH(&local_104);
          if ((uVar10 & 0x4020) != 0) {
            if ((iVar7 != 0) && (iVar7 = WM__ClipAtParentBorders(&local_40,local_58[0]), iVar7 != 0)
               ) {
              WM_SelectWindow(local_58[0]);
              if ((uVar10 & 4) == 0) {
                WM__PaintWindow(local_58[0]);
                bVar2 = true;
              }
              else {
                local_108 = 1;
                if (iVar11 != 0) {
                  local_108 = ~uVar10 & 1;
                }
                GUI__DrawBitmapScaled(&local_40,DAT_0801ec64,local_58,0);
              }
            }
            local_104 = GUI_ALLOC_LockH(local_58[0]);
            uVar10 = *(uint *)(local_104 + 0x28);
            uVar6 = uVar10 & 0xffffbfdf;
            *(uint *)(local_104 + 0x28) = uVar6;
            if ((uVar10 & 0x2000) != 0) {
              *(uint *)(local_104 + 0x28) = uVar6 | 4;
            }
            GUI_ALLOC_UnlockH(&local_104);
            *(short *)(DAT_0801ec58 + 4) = *(short *)(DAT_0801ec58 + 4) + -1;
            if (bVar2) {
              iVar5 = iVar5 + -1;
            }
          }
          iVar8 = WM_H2P(iVar8);
          iVar8 = *(int *)(iVar8 + 0x14);
        } while (iVar8 != 0 && iVar5 != 0);
      }
      iVar5 = DAT_0801ec58;
      *(int *)(DAT_0801ec58 + 0x34) = iVar8;
      GUI_SetColor(local_38);
      GUI_SetBkColor(local_30);
      GUI_RestoreContext(auStack_100);
      GUI_Unlock();
      sVar1 = *(short *)(iVar5 + 4);
      iVar8 = DAT_0801ec58;
      piVar3 = DAT_0801ec60;
    }
  }
  GUI_Lock();
  if (local_48 != 0) {
    if (*(int *)(DAT_0801ec58 + 0x20) == 0) {
      LCD_InitLayers(0);
    }
    else {
      (**(code **)(*(int *)(DAT_0801ec58 + 0x20) + 4))();
    }
  }
  GUI_Unlock();
  return uVar9;
}

