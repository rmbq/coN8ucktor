/*
 * generated/app/gui_task_jobs.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0800f3ae .. 0x08010370
 */
#include "ghidra_types.h"

// ===== 0800f3ae GUI_Task

/* FreeRTOS task "GUI Task" */

void GUI_Task(void)

{
  char cVar1;
  char *pcVar2;
  
  GUI_Init();
  Gui_SetDefaultTheme();
  Gui_RemoteInit();
  Gui_ShowScreen(1,0);
  pcVar2 = DAT_0800f428;
  do {
    Gui_KeyScan();
    Gui_Step();
    cVar1 = *pcVar2;
    if (*DAT_0800f45c == '\0') {
      if (cVar1 == '\n') {
        Gui_GoHome();
      }
      cVar1 = *pcVar2;
      if (*DAT_0800f44c < '\x01') {
        if (cVar1 == '\b') {
          Gui_GoHome();
        }
      }
      else {
        if (cVar1 != '\b') {
          Gui_ShowScreen(8,0);
        }
        Gui_UpdateProgress();
      }
    }
    else if (cVar1 != '\n') {
      Gui_ShowScreen(10,0);
    }
    Gui_Draw();
    GUI_Exec1();
    vTaskDelay(2);
  } while( true );
}

// ===== 0800f460 absdiff

int absdiff(uint param_1,uint param_2)

{
  if (param_2 < param_1) {
    return param_1 - param_2;
  }
  return param_2 - param_1;
}

// ===== 0800f46c GuiRemote_Active

undefined4 GuiRemote_Active(void)

{
  if ((*DAT_0800f6dc == '\0') && (DAT_0800f6dc[1] == '\0')) {
    return 0;
  }
  return 1;
}

// ===== 0800f486 Vin_InRange

uint Vin_InRange(int param_1)

{
  return ~-(uint)((uint)(DAT_0800f6e0 + param_1) < 0x25e5) >> 0x1f;
}

// ===== 0800f498 GuiRemote_GpioInit

/* WARNING: Removing unreachable block (ram,0x080198ca) */

void GuiRemote_GpioInit(void)

{
  int iVar1;
  int extraout_r1;
  int unaff_r4;
  char cVar2;
  
  cVar2 = '\x01';
  gpio_lit_3(DAT_08019978,0x100);
  if (cVar2 == '\0') {
    cVar2 = unaff_r4 == DAT_0801a780;
  }
  if (cVar2 == '\0') {
    gpio_lit_2();
    if (cVar2 == '\0') {
      cVar2 = unaff_r4 == DAT_0801a788;
    }
    if (cVar2 == '\0') {
      iVar1 = gpio_lit_1();
      if (cVar2 == '\0') {
        cVar2 = unaff_r4 == DAT_0801a790;
        iVar1 = DAT_0801a790;
      }
      if (cVar2 == '\0') {
        cVar2 = unaff_r4 == DAT_0801a794;
        iVar1 = DAT_0801a794;
      }
      if (cVar2 == '\0') {
        gpio_assert3(iVar1,0x179);
      }
    }
  }
  if (extraout_r1 == 0) {
    gpio_assert3(0,0x17a);
  }
  *(int *)(unaff_r4 + 0x14) = extraout_r1;
  return;
}

// ===== 0800f49e nop_0800f49e

void nop_0800f49e(void)

{
  return;
}

// ===== 0800f4a0 GuiRemote_Query1

undefined8 GuiRemote_Query1(int param_1,undefined1 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  
  vTaskSuspendAll();
  puVar2 = DAT_0800f6dc;
  if (param_1 == 1) {
    *DAT_0800f6dc = 1;
  }
  *param_2 = puVar2[1];
  param_2[1] = puVar2[2];
  uVar1 = *(undefined2 *)(puVar2 + 4);
  param_2[2] = (char)uVar1;
  param_2[3] = (char)((ushort)uVar1 >> 8);
  param_2[4] = 0;
  param_2[5] = 0;
  param_2[6] = 0;
  param_2[7] = 0;
  xTaskResumeAll();
  return CONCAT44(param_4,8);
}

// ===== 0800f4d6 Gui_Query

/* state snapshot for PC cmd 0xFE */

undefined8 Gui_Query(int param_1,undefined1 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  
  vTaskSuspendAll();
  puVar2 = DAT_0800f6dc;
  if (param_1 == 1) {
    *DAT_0800f6dc = 0x17;
  }
  *param_2 = puVar2[1];
  param_2[1] = puVar2[2];
  uVar1 = *(undefined2 *)(puVar2 + 4);
  param_2[2] = (char)uVar1;
  param_2[3] = (char)((ushort)uVar1 >> 8);
  param_2[4] = 0;
  param_2[5] = 0;
  param_2[6] = 0;
  param_2[7] = 0;
  xTaskResumeAll();
  return CONCAT44(param_4,8);
}

// ===== 0800f50c Gui_RemoteInit

void Gui_RemoteInit(void)

{
  *(undefined1 *)(DAT_0800f6dc + 1) = 5;
  GuiRemote_GpioInit();
  return;
}

// ===== 0800f514 Gui_RemoteLatch

void Gui_RemoteLatch(void)

{
  undefined4 unaff_r7;
  
  vPortEnterCritical();
  *(short *)(DAT_0800f6dc + 4) = (short)*DAT_0800f6e4;
  vPortExitCritical(unaff_r7);
  return;
}

// ===== 0800f52c Gui_Step

/* GUI mode state machine */

undefined4 Gui_Step(void)

{
  char *pcVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  undefined4 in_r3;
  
  uVar2 = xTaskGetTickCount();
  pcVar1 = DAT_0800f6dc;
  if (*DAT_0800f6dc != '\0') {
    vPortEnterCritical();
    if (*pcVar1 == '\x01') {
      pcVar1[1] = '\x06';
    }
    else if (*pcVar1 == '\x17') {
      pcVar1[1] = '\a';
    }
    *pcVar1 = '\0';
    vPortExitCritical();
  }
  switch(pcVar1[1]) {
  case '\0':
    if (*(uint *)(pcVar1 + 8) < uVar2) {
      *(uint *)(pcVar1 + 8) = uVar2 + 200;
      Gui_RemoteLatch();
      iVar4 = Vin_InRange(*(undefined2 *)(pcVar1 + 4));
      if ((iVar4 != 0) &&
         (iVar4 = *(int *)(pcVar1 + 0xc), *(uint *)(pcVar1 + 0xc) = iVar4 + 1U, 0x14 < iVar4 + 1U))
      {
        pcVar1[0xc] = '\0';
        pcVar1[0xd] = '\0';
        pcVar1[0xe] = '\0';
        pcVar1[0xf] = '\0';
        pcVar1[1] = '\n';
        pcVar1[2] = '\x01';
        uVar3 = GuiRemote_GpioInit(in_r3);
        return uVar3;
      }
    }
    break;
  case '\x01':
  case '\b':
    if (*(uint *)(pcVar1 + 8) < uVar2) {
      pcVar1[1] = '\0';
      return in_r3;
    }
    break;
  case '\x04':
    if (*(uint *)(pcVar1 + 8) < uVar2) {
      pcVar1[1] = '\0';
      return in_r3;
    }
    break;
  case '\x05':
    GuiRemote_GpioInit();
    pcVar1[0xc] = '\0';
    pcVar1[0xd] = '\0';
    pcVar1[0xe] = '\0';
    pcVar1[0xf] = '\0';
    vTaskDelay(100);
    Gui_RemoteLatch();
    pcVar1[2] = '\0';
    iVar4 = Vin_InRange(*(undefined2 *)(pcVar1 + 4));
    if (iVar4 == 0) {
      *(uint *)(pcVar1 + 8) = uVar2 + 0x708;
      nop_0800f49e();
      pcVar1[1] = '\x04';
      return in_r3;
    }
    pcVar1[2] = '\x01';
    pcVar1[1] = '\n';
    return in_r3;
  case '\x06':
    pcVar1[2] = '\0';
    vTaskDelay(100);
    Gui_RemoteLatch();
    uVar5 = absdiff(*(undefined2 *)(pcVar1 + 4),9000);
    if (200 < uVar5) {
      pcVar1[2] = '\x01';
      pcVar1[1] = '\b';
      return in_r3;
    }
    if (-1 < *DAT_0800f6e8 << 0xe) {
      pcVar1[2] = '\x03';
      return in_r3;
    }
    vTaskDelay(300);
    if (*DAT_0800f6ec == '\0') {
      pcVar1[2] = '\x02';
      return in_r3;
    }
  case '\a':
    pcVar1[2] = '\0';
    vTaskDelay(100);
    Gui_RemoteLatch();
    iVar4 = Vin_InRange(*(undefined2 *)(pcVar1 + 4));
    if (iVar4 != 0) {
      pcVar1[2] = '\x01';
    }
    if (pcVar1[2] == '\0') {
      pcVar1[1] = '\x01';
    }
    else {
      pcVar1[1] = '\b';
    }
    *(uint *)(pcVar1 + 8) = uVar2 + 5000;
    return in_r3;
  case '\t':
    pcVar1[1] = '\0';
    break;
  case '\n':
    if (*(uint *)(pcVar1 + 8) < uVar2) {
      *(uint *)(pcVar1 + 8) = uVar2 + 200;
      Gui_RemoteLatch();
      iVar4 = Vin_InRange(*(undefined2 *)(pcVar1 + 4));
      if (iVar4 != 0) {
        pcVar1[0xc] = '\0';
        pcVar1[0xd] = '\0';
        pcVar1[0xe] = '\0';
        pcVar1[0xf] = '\0';
        return in_r3;
      }
      iVar4 = *(int *)(pcVar1 + 0xc);
      *(uint *)(pcVar1 + 0xc) = iVar4 + 1U;
      if (10 < iVar4 + 1U) {
        *(uint *)(pcVar1 + 8) = uVar2 + 200;
        nop_0800f49e();
        pcVar1[1] = '\0';
        pcVar1[2] = '\0';
        vTaskDelay(0xdc);
        pcVar1[0xc] = '\0';
        pcVar1[0xd] = '\0';
        pcVar1[0xe] = '\0';
        pcVar1[0xf] = '\0';
        return in_r3;
      }
    }
    break;
  case '\v':
    uVar3 = GuiRemote_GpioInit(in_r3);
    return uVar3;
  }
  return in_r3;
}

// ===== 0800f6f0 WM_DeleteWindow

/* emWin */

void WM_DeleteWindow(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iStack_40;
  int iStack_3c;
  undefined4 uStack_38;
  int iStack_34;
  
  if (param_1 == 0) {
    return;
  }
  GUI_Lock();
  iVar1 = DAT_0800f898;
  iVar3 = *(int *)(DAT_0800f898 + 0x10);
  while( true ) {
    if (iVar3 == 0) goto LAB_0800f88c;
    if (iVar3 == param_1) break;
    iVar3 = WM_H2P();
    iVar3 = *(int *)(iVar3 + 0x14);
  }
  iVar3 = param_1;
  do {
    iVar6 = iVar3;
    iVar4 = WM_H2P();
    iVar2 = DAT_0800f89c;
    iVar3 = *(int *)(iVar4 + 0x18);
  } while (*(int *)(iVar4 + 0x18) != 0);
  iVar3 = 0;
  do {
    if (*(int *)(DAT_0800f89c + iVar3 * 4) == iVar6) goto LAB_0800f758;
    if (*(int *)(DAT_0800f89c + iVar3 * 4 + 4) == iVar6) {
      iVar3 = iVar3 + 1;
      goto LAB_0800f758;
    }
    iVar3 = iVar3 + 2;
  } while (iVar3 < 0x10);
  iVar3 = -1;
LAB_0800f758:
  uStack_38 = 0xb;
  iStack_34 = param_1;
  WM__SendMessage(param_1,&uStack_38);
  WM_DeleteWindowTimers(param_1);
  iStack_40 = GUI_ALLOC_LockH(param_1);
  if (*(int *)(iStack_40 + 0x24) != 0) {
    GUI_MEMDEV_Delete();
  }
  iVar6 = DAT_0800f8a0;
  *(undefined4 *)(iVar1 + 0x34) = 0;
  iVar4 = *(int *)(iVar1 + 0xc);
  if (*(int *)(iVar6 + iVar4 * 4) == param_1) {
    *(undefined4 *)(iVar6 + iVar4 * 4) = 0;
  }
  if (*(int *)(DAT_0800f8a4 + iVar4 * 4) == param_1) {
    *(undefined4 *)(DAT_0800f8a4 + iVar4 * 4) = 0;
  }
  for (piVar5 = *(int **)(iVar1 + 0x14); piVar5 != (int *)0x0; piVar5 = (int *)*piVar5) {
    if (piVar5[1] == param_1) {
      piVar5[1] = 0;
    }
  }
  WM_NotifyParent(param_1,7);
  WM_DeleteChildren(iStack_40);
  iStack_3c = GUI_ALLOC_LockH(param_1);
  if (*(int *)(iStack_3c + 0x18) != 0) {
    WM__InvalidateRectEx
              (iStack_3c,*(int *)(iStack_3c + 0x18),*(undefined4 *)(iStack_3c + 0x20),0x20);
    iVar6 = WM_H2P(param_1);
    if (*(int *)(iVar6 + 0x18) != 0) {
      iVar4 = WM_H2P();
      iVar7 = *(int *)(iVar4 + 0x1c);
      if (iVar7 == param_1) {
        iVar6 = WM_H2P();
        *(undefined4 *)(iVar4 + 0x1c) = *(undefined4 *)(iVar6 + 0x20);
      }
      else {
        do {
          if (iVar7 == 0) goto LAB_0800f818;
          iVar4 = WM_H2P();
          iVar7 = *(int *)(iVar4 + 0x20);
        } while (iVar7 != param_1);
        *(undefined4 *)(iVar4 + 0x20) = *(undefined4 *)(iVar6 + 0x20);
      }
    }
LAB_0800f818:
    *(undefined4 *)(iStack_3c + 0x18) = 0;
  }
  GUI_ALLOC_UnlockH(&iStack_3c);
  iVar6 = *(int *)(iVar1 + 0x10);
  do {
    if (iVar6 == 0) goto LAB_0800f846;
    iVar4 = WM_H2P();
    iVar6 = *(int *)(iVar4 + 0x14);
  } while (iVar6 != param_1);
  iVar6 = WM_H2P(param_1);
  *(undefined4 *)(iVar4 + 0x14) = *(undefined4 *)(iVar6 + 0x14);
LAB_0800f846:
  uVar8 = *(uint *)(iStack_40 + 0x28);
  if ((uVar8 & 1) != 0) {
    *(int *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x24) + -1;
  }
  if ((uVar8 & 0x20) != 0) {
    *(short *)(iVar1 + 4) = *(short *)(iVar1 + 4) + -1;
  }
  GUI_ALLOC_UnlockH(&iStack_40);
  *(short *)(iVar1 + 2) = *(short *)(iVar1 + 2) + -1;
  GUI_ALLOC_Free(param_1);
  if (-1 < iVar3) {
    WM_SelectWindow(*(undefined4 *)(iVar2 + iVar3 * 4));
  }
LAB_0800f88c:
  GUI_Unlock();
  return;
}

// ===== 0800f6f6 WM_DeleteWindow_body

void WM_DeleteWindow_body(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int local_40;
  int local_3c;
  undefined4 local_38;
  int iStack_34;
  
  GUI_Lock();
  iVar1 = DAT_0800f898;
  iVar3 = *(int *)(DAT_0800f898 + 0x10);
  while( true ) {
    if (iVar3 == 0) goto LAB_0800f88c;
    if (iVar3 == param_1) break;
    iVar3 = WM_H2P();
    iVar3 = *(int *)(iVar3 + 0x14);
  }
  iVar3 = param_1;
  do {
    iVar6 = iVar3;
    iVar4 = WM_H2P();
    iVar2 = DAT_0800f89c;
    iVar3 = *(int *)(iVar4 + 0x18);
  } while (*(int *)(iVar4 + 0x18) != 0);
  iVar3 = 0;
  do {
    if (*(int *)(DAT_0800f89c + iVar3 * 4) == iVar6) goto LAB_0800f758;
    if (*(int *)(DAT_0800f89c + iVar3 * 4 + 4) == iVar6) {
      iVar3 = iVar3 + 1;
      goto LAB_0800f758;
    }
    iVar3 = iVar3 + 2;
  } while (iVar3 < 0x10);
  iVar3 = -1;
LAB_0800f758:
  local_38 = 0xb;
  iStack_34 = param_1;
  WM__SendMessage(param_1,&local_38);
  WM_DeleteWindowTimers(param_1);
  local_40 = GUI_ALLOC_LockH(param_1);
  if (*(int *)(local_40 + 0x24) != 0) {
    GUI_MEMDEV_Delete();
  }
  iVar6 = DAT_0800f8a0;
  *(undefined4 *)(iVar1 + 0x34) = 0;
  iVar4 = *(int *)(iVar1 + 0xc);
  if (*(int *)(iVar6 + iVar4 * 4) == param_1) {
    *(undefined4 *)(iVar6 + iVar4 * 4) = 0;
  }
  if (*(int *)(DAT_0800f8a4 + iVar4 * 4) == param_1) {
    *(undefined4 *)(DAT_0800f8a4 + iVar4 * 4) = 0;
  }
  for (piVar5 = *(int **)(iVar1 + 0x14); piVar5 != (int *)0x0; piVar5 = (int *)*piVar5) {
    if (piVar5[1] == param_1) {
      piVar5[1] = 0;
    }
  }
  WM_NotifyParent(param_1,7);
  WM_DeleteChildren(local_40);
  local_3c = GUI_ALLOC_LockH(param_1);
  if (*(int *)(local_3c + 0x18) != 0) {
    WM__InvalidateRectEx(local_3c,*(int *)(local_3c + 0x18),*(undefined4 *)(local_3c + 0x20),0x20);
    iVar6 = WM_H2P(param_1);
    if (*(int *)(iVar6 + 0x18) != 0) {
      iVar4 = WM_H2P();
      iVar7 = *(int *)(iVar4 + 0x1c);
      if (iVar7 == param_1) {
        iVar6 = WM_H2P();
        *(undefined4 *)(iVar4 + 0x1c) = *(undefined4 *)(iVar6 + 0x20);
      }
      else {
        do {
          if (iVar7 == 0) goto LAB_0800f818;
          iVar4 = WM_H2P();
          iVar7 = *(int *)(iVar4 + 0x20);
        } while (iVar7 != param_1);
        *(undefined4 *)(iVar4 + 0x20) = *(undefined4 *)(iVar6 + 0x20);
      }
    }
LAB_0800f818:
    *(undefined4 *)(local_3c + 0x18) = 0;
  }
  GUI_ALLOC_UnlockH(&local_3c);
  iVar6 = *(int *)(iVar1 + 0x10);
  do {
    if (iVar6 == 0) goto LAB_0800f846;
    iVar4 = WM_H2P();
    iVar6 = *(int *)(iVar4 + 0x14);
  } while (iVar6 != param_1);
  iVar6 = WM_H2P(param_1);
  *(undefined4 *)(iVar4 + 0x14) = *(undefined4 *)(iVar6 + 0x14);
LAB_0800f846:
  uVar8 = *(uint *)(local_40 + 0x28);
  if ((uVar8 & 1) != 0) {
    *(int *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x24) + -1;
  }
  if ((uVar8 & 0x20) != 0) {
    *(short *)(iVar1 + 4) = *(short *)(iVar1 + 4) + -1;
  }
  GUI_ALLOC_UnlockH(&local_40);
  *(short *)(iVar1 + 2) = *(short *)(iVar1 + 2) + -1;
  GUI_ALLOC_Free(param_1);
  if (-1 < iVar3) {
    WM_SelectWindow(*(undefined4 *)(iVar2 + iVar3 * 4));
  }
LAB_0800f88c:
  GUI_Unlock();
  return;
}

// ===== 0800fa1e Job_IsSingleMode

undefined4 Job_IsSingleMode(void)

{
  if (*(char *)(DAT_0800fef0 + 0x74) == '\x01') {
    return 1;
  }
  return 0;
}

// ===== 0800fa32 Job_UpdateChannelState

/* beeps when a channel finishes (melody 4) or fails (melody 6) */

longlong Job_UpdateChannelState(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  byte bVar1;
  int iVar2;
  char cVar3;
  
  cVar3 = *param_2;
  bVar1 = *(byte *)(DAT_0800fef4 + param_1 * 0x24 + 0xe8);
  if (bVar1 == 0) {
    if (cVar3 != '\0') {
      if (cVar3 == '\x03') {
        *DAT_0800fef8 = 0;
      }
      cVar3 = '\0';
      Buzzer_PlayMelody(4);
    }
  }
  else if (bVar1 == 2) {
    if (cVar3 != '\a') {
      cVar3 = '\a';
      Buzzer_PlayMelody(6);
    }
  }
  else {
    if (bVar1 < 2) {
      if (cVar3 == '\0') {
        cVar3 = '\x02';
        Buzzer_PlayMelody(4);
        goto LAB_0800fafc;
      }
      if ('\x06' < cVar3) goto LAB_0800fafc;
    }
    iVar2 = *(int *)(DAT_0800fef4 + param_1 * 4 + 200);
    if (iVar2 == 0) {
      if ((((bVar1 == 3) || (bVar1 == 5)) || (bVar1 == 7)) || ((bVar1 == 9 || (bVar1 == 0xb)))) {
        cVar3 = '\x06';
      }
      else if (cVar3 == '\x06') {
        cVar3 = '\x04';
        Buzzer_PlayMelody(8);
      }
    }
    else {
      if (iVar2 << 0x1e < 0) {
        cVar3 = '\a';
      }
      else if (iVar2 << 0x1d < 0) {
        cVar3 = '\b';
      }
      else if (iVar2 << 0x1c < 0) {
        cVar3 = '\n';
      }
      else if (iVar2 << 0x1b < 0) {
        cVar3 = '\t';
      }
      if (cVar3 == '\0') {
        Buzzer_PlayMelody(4);
      }
    }
  }
LAB_0800fafc:
  if (((char)bVar1 < '\x03') && ((cVar3 == '\x05' || (cVar3 == '\x06')))) {
    cVar3 = '\x01';
  }
  if (cVar3 == *param_2) {
    return (ulonglong)param_4 << 0x20;
  }
  *param_2 = cVar3;
  param_1 = DAT_0800fef0 + param_1;
  *(undefined1 *)(param_1 + 100) = 6;
  *(undefined1 *)(param_1 + 0x6c) = 8;
  return CONCAT44(param_4,1);
}

// ===== 0800fb32 Job_ModeFromSelection

undefined4 Job_ModeFromSelection(int param_1,char *param_2)

{
  int iVar1;
  char cVar2;
  
  cVar2 = *param_2;
  iVar1 = Job_IsSingleMode();
  if (iVar1 == 0) {
    if (param_1 == 0) {
      if (*(char *)(DAT_0800fef4 + 0xeb) == '\0') {
        cVar2 = '\x05';
      }
      else {
        cVar2 = '\x01';
      }
    }
    else if (param_1 == 1) {
      if (*(char *)(DAT_0800fef4 + 0xeb) == '\0') {
        cVar2 = '\0';
      }
      else {
        cVar2 = '\x02';
      }
    }
    else if (param_1 == 2) {
      if (*(char *)(DAT_080102fc + 0x6c) == '\0') {
        cVar2 = '\0';
      }
      else {
        cVar2 = '\x03';
      }
    }
    else if (param_1 == 3) {
      if (*(char *)(DAT_080102fc + 0x6c) == '\0') {
        cVar2 = '\x06';
      }
      else {
        cVar2 = '\x04';
      }
    }
  }
  else if ((param_1 == 0) || (param_1 == 3)) {
    cVar2 = '\0';
  }
  else if (param_1 == 1) {
    cVar2 = '\b';
  }
  else if (param_1 == 2) {
    cVar2 = '\a';
  }
  if (cVar2 == *param_2) {
    return 0;
  }
  *param_2 = cVar2;
  return 1;
}

// ===== 0800fbd4 Job_ModeGroup

undefined4 Job_ModeGroup(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  switch(param_1) {
  case 2:
  case 8:
    uVar1 = 1;
    break;
  case 3:
  case 7:
    uVar1 = 2;
    break;
  case 4:
  case 6:
    uVar1 = 3;
  }
  return uVar1;
}

// ===== 0800fbf6 Job_CurrentGroup

void Job_CurrentGroup(void)

{
  Job_ModeGroup((int)*(char *)(DAT_08010338 + 0x19));
  return;
}

// ===== 0800fc00 Job_AnyChannelPresent

undefined4 Job_AnyChannelPresent(void)

{
  if (((*DAT_0801033c == '\0') && (DAT_0801033c[0x24] == '\0')) ||
     ((DAT_0801033c[1] == '\0' && (DAT_0801033c[0x25] == '\0')))) {
    return 0;
  }
  return 1;
}

// ===== 0800fc2c Job_FirstBusyChannel

int Job_FirstBusyChannel(int param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  if (*(char *)(param_1 + 0x19) == '\0') {
    iVar2 = 8;
    for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1) {
      cVar1 = *(char *)(param_1 + uVar3 + 0x54);
      if ((cVar1 != '\0') && (cVar1 != '\x01')) {
        iVar2 = (int)(char)uVar3;
        break;
      }
    }
    if (iVar2 == 8) goto LAB_0800fcf8;
    *(undefined1 *)(param_1 + 0x19) = *(undefined1 *)(param_1 + iVar2 + 0x5c);
  }
  else {
    iVar2 = Job_ModeGroup();
  }
  if (*(char *)(param_1 + iVar2 + 0x54) < '\a') {
    for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1) {
      if ('\x06' < *(char *)(param_1 + uVar3 + 0x54)) {
        return (int)*(char *)(param_1 + uVar3 + 0x5c);
      }
    }
    if (*(char *)(param_1 + iVar2 + 0x54) != '\x03') {
      for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1) {
        if (*(char *)(param_1 + uVar3 + 0x54) == '\x03') {
          return (int)*(char *)(param_1 + uVar3 + 0x5c);
        }
      }
      for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1) {
        if (*(char *)(param_1 + uVar3 + 0x54) == '\x02') {
          return (int)*(char *)(param_1 + uVar3 + 0x5c);
        }
      }
      for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1) {
        iVar4 = param_1 + uVar3;
        if (*(char *)(iVar4 + 0x54) == '\x04') {
          *(undefined1 *)(iVar4 + 0x54) = 5;
          return (int)*(char *)(iVar4 + 0x5c);
        }
      }
      cVar1 = *(char *)(iVar2 + param_1 + 0x54);
      if ((cVar1 != '\x06') && (cVar1 != '\x05')) {
        uVar3 = 0;
        while( true ) {
          if (7 < uVar3) {
            return 0;
          }
          cVar1 = *(char *)(param_1 + uVar3 + 0x54);
          if ((cVar1 == '\x06') || (cVar1 == '\x05')) break;
          uVar3 = uVar3 + 1;
        }
        return (int)*(char *)(param_1 + uVar3 + 0x5c);
      }
    }
  }
LAB_0800fcf8:
  return (int)*(char *)(param_1 + 0x19);
}

// ===== 0800fd70 Backlight_IdleTimeout

/* dim and switch off after inactivity */

longlong Backlight_IdleTimeout(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  
  pcVar3 = DAT_08010340;
  cVar1 = *DAT_08010340;
  if ((*DAT_08010344 == '\0') || (iVar4 = Charger_NoneRunning(), iVar4 != 0)) {
    if (DAT_08010348 <= *(uint *)(param_1 + 0x14)) {
      *pcVar3 = '\x13';
      return (ulonglong)param_4 << 0x20;
    }
    if (*(uint *)(param_1 + 0x14) < DAT_0801034c) {
      Backlight_SetLevel(*(undefined1 *)(DAT_08010350 + 1));
    }
    else {
      Backlight_Default();
    }
  }
  pcVar2 = DAT_0800feec;
  iVar4 = Charger_NoneRunning();
  if ((iVar4 == 0) || (*pcVar2 != '\0')) {
    *pcVar2 = '\0';
    *(undefined4 *)(param_1 + 0x14) = 0;
    Backlight_SetLevel(*(undefined1 *)(DAT_08010350 + 1));
  }
  if ((*(char *)(param_1 + 0x19) != '\0') && (*(char *)(param_1 + 0x19) != '\t')) {
    iVar4 = Job_ModeGroup();
    iVar5 = (int)*(char *)(param_1 + iVar4 + 0x54);
    if (iVar5 == 2) {
      *(undefined1 *)(iVar4 + param_1 + 0x54) = 3;
    }
    else if (iVar5 != 3) {
      if (iVar5 == 4) {
        iVar4 = Job_ModeGroup((int)*(char *)(param_1 + 0x19));
        *(undefined1 *)(iVar4 + param_1 + 0x54) = 5;
      }
      else if (5 < iVar5 - 5U) {
        if (*(char *)(param_1 + 0x74) == '\x01') {
          if (*pcVar3 != '\x03') {
            Gui_ShowScreen(3,*(undefined1 *)(param_1 + 0x19));
          }
        }
        else if (*pcVar3 != '\x02') {
          Gui_ShowScreen(2,*(undefined1 *)(param_1 + 0x19));
        }
      }
      goto LAB_0800fe6e;
    }
    if ((*DAT_0800fef8 == 0) || (pcVar3[1] == '\0')) {
      if (*(char *)(param_1 + 0x74) == '\x01') {
        Ui_OpenMenu(2,1);
      }
      else {
        Ui_OpenMenu(1);
      }
    }
  }
LAB_0800fe6e:
  if ((cVar1 == *pcVar3) && (*DAT_08010354 == '\0')) {
    return (ulonglong)param_4 << 0x20;
  }
  Ui_DeleteAllWindows();
  if (*pcVar3 == '\x10') {
    *(undefined1 *)(param_1 + 3) = 1;
  }
  else {
    *(undefined1 *)(param_1 + 3) = 0;
  }
  return CONCAT44(param_4,1);
}

// ===== 0800fe9a Job_StartAll

void Job_StartAll(void)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined4 unaff_r7;
  
  Channels_SnapshotForUi();
  puVar1 = DAT_08010338;
  *DAT_08010338 = 1;
  puVar1[3] = 0;
  puVar1[1] = 0;
  *(undefined4 *)(puVar1 + 8) = 0;
  uVar2 = Job_AnyChannelPresent(0,unaff_r7);
  puVar1[0x74] = uVar2;
  for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1) {
    Job_UpdateChannelState((int)(char)uVar3,puVar1 + uVar3 + 0x54);
    Job_ModeFromSelection((int)(char)uVar3,puVar1 + uVar3 + 0x5c);
  }
  puVar1[0x19] = 0;
  uVar2 = Job_FirstBusyChannel(puVar1);
  puVar1[0x19] = uVar2;
  Backlight_IdleTimeout(puVar1);
  return;
}

// ===== 0800feaa Gui_GoHome

/* back to the main screen (screen 3) */

void Gui_GoHome(void)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  
  Settings_CommitIfChanged();
  *DAT_08010358 = 1;
  *DAT_0801035c = 1;
  *DAT_08010360 = 1;
  Gui_ShowScreen(3,0);
  puVar1 = DAT_0800fef0;
  *DAT_0800fef0 = 1;
  puVar1[1] = 0;
  uVar2 = Job_FirstBusyChannel(puVar1);
  puVar1[0x19] = uVar2;
  *DAT_0800fef8 = 0;
  Backlight_IdleTimeout(puVar1);
  return;
}

// ===== 0800fefc Key_OnEvent

/* reset idle timer, beep */

undefined4 Key_OnEvent(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  uint *puVar2;
  byte *pbVar3;
  uint *puVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  
  iVar6 = DAT_08010338;
  if (DAT_0801034c <= *(uint *)(DAT_08010338 + 0x14)) {
    *(undefined4 *)(DAT_08010338 + 0x14) = 0;
    return param_4;
  }
  *(undefined4 *)(DAT_08010338 + 0x14) = 0;
  if (*DAT_08010344 == '\0') {
    if ((param_1 == 0x11) && (param_2 == 1)) {
      Buzzer_PlayMelody(2);
    }
    if ((param_1 == 0x13) && (param_2 == 1)) {
      Buzzer_PlayMelody(3);
    }
    if ((param_1 == 0xd) && (param_2 == 1)) {
      Buzzer_PlayMelody(1);
    }
    if (param_1 != 0x80) {
      return param_4;
    }
    if (param_2 == 1) {
      Buzzer_PlayMelody(4);
    }
    *(undefined1 *)(iVar6 + 1) = 1;
    uVar5 = Ui_OpenMenu(0,0xd,param_4);
    return uVar5;
  }
  if (param_1 == 0x13) {
    *DAT_08010b68 = 1;
    *DAT_08010b6c = 1;
    iVar6 = Ui_CountActiveChannels();
    if (iVar6 == 1) {
      if (param_2 == 1) {
        uVar5 = Buzzer_PlayMelody(4,param_4);
        return uVar5;
      }
      return param_4;
    }
    iVar6 = Ui_LastActiveChannel();
    puVar2 = DAT_08010b70;
    uVar7 = *DAT_08010b70;
    if (uVar7 == 1 << (iVar6 - 1U & 0xff)) {
      if (param_2 == 1) {
        uVar5 = Buzzer_PlayMelody(4,param_4);
        return uVar5;
      }
      return param_4;
    }
    for (uVar8 = 0; puVar4 = DAT_08010b78, pbVar3 = DAT_08010b74, uVar8 < (uint)*DAT_08010b74 << 3;
        uVar8 = uVar8 + 1 & 0xff) {
      if ((int)((uVar7 >> uVar8) << 0x1f) < 0) {
        for (uVar9 = 0; uVar9 = uVar9 & 0xff, uVar9 <= uVar8; uVar9 = uVar9 + 1) {
          *puVar4 = *puVar4 & ~(1 << uVar9);
        }
      }
    }
    uVar7 = 0;
    do {
      if ((uint)*pbVar3 << 3 <= uVar7) {
LAB_0801006a:
        iVar6 = Ui_LastActiveChannel();
        if (*puVar2 != 1 << (iVar6 - 1U & 0xff)) {
          uVar5 = Buzzer_PlayMelody(2,param_4);
          return uVar5;
        }
        if (param_2 == 1) {
          uVar5 = Buzzer_PlayMelody(2,param_4);
          return uVar5;
        }
        uVar5 = Buzzer_PlayMelody(4,param_4);
        return uVar5;
      }
      if ((int)((*DAT_08010b78 >> uVar7) << 0x1f) < 0) {
        *DAT_08010b78 = *DAT_08010b78 & ~(1 << uVar7);
        *DAT_08010b80 = *puVar2;
        *puVar2 = 1 << uVar7;
        if (param_2 == 1) {
          Buzzer_PlayMelody(3);
        }
        else {
          *DAT_08010b84 = 1;
          Buzzer_PlayMelody(3);
        }
        goto LAB_0801006a;
      }
      iVar6 = Ui_LastActiveChannel();
      if (((uint)(1 << (iVar6 - 1U & 0xff)) < *DAT_08010b7c) && (param_2 == 1)) {
        Buzzer_PlayMelody(1);
      }
      uVar7 = uVar7 + 1 & 0xff;
    } while( true );
  }
  if (param_1 != 0x11) {
    if (param_1 != 0xd) {
      if (param_1 == 0x80) {
        *DAT_08010ea0 = 1;
        *(undefined1 *)(iVar6 + 1) = 1;
        uVar5 = Ui_OpenMenu(0,0,param_4);
        return uVar5;
      }
      return param_4;
    }
    if (*DAT_08010b74 < 2) {
      return param_4;
    }
    uVar5 = Gui_ShowScreen(7,0,param_4);
    return uVar5;
  }
  *DAT_08010b88 = 1;
  *DAT_08010b6c = 1;
  iVar6 = Ui_CountActiveChannels();
  if (iVar6 == 1) {
    if (param_2 == 1) {
      uVar5 = Buzzer_PlayMelody(4,param_4);
      return uVar5;
    }
    return param_4;
  }
  uVar7 = Ui_FirstActiveChannel();
  puVar2 = DAT_08010b70;
  if (*DAT_08010b70 == 1 << (uVar7 & 0xff)) {
    if (param_2 == 1) {
      uVar5 = Buzzer_PlayMelody(4,param_4);
      return uVar5;
    }
    return param_4;
  }
  if (*DAT_08010b70 != 1) {
    uVar7 = Ui_FirstActiveChannel();
    uVar8 = *puVar2;
    if (uVar8 != 1 << (uVar7 & 0xff)) {
      uVar7 = 0;
      while( true ) {
        puVar4 = DAT_08010b8c;
        pbVar3 = DAT_08010b74;
        bVar1 = *DAT_08010b74;
        uVar9 = (uint)bVar1 * 8;
        if (uVar9 <= uVar7) break;
        if ((int)((uVar8 >> uVar7) << 0x1f) < 0) {
          uVar9 = uVar9 - 1;
          for (uVar10 = uVar9; uVar10 = uVar10 & 0xff, uVar7 <= uVar10; uVar10 = uVar10 - 1) {
            *puVar4 = *puVar4 & ~((1 << (uVar9 & 0xff)) >> (((uint)bVar1 * 8 + -1) - uVar10 & 0xff))
            ;
          }
        }
        uVar7 = uVar7 + 1 & 0xff;
      }
      for (uVar7 = 0; uVar7 < (uint)*pbVar3 * 8; uVar7 = uVar7 + 1 & 0xff) {
        uVar8 = (1 << ((uint)*pbVar3 * 8 - 1 & 0xff)) >> uVar7;
        if ((*DAT_08010b8c & uVar8) != 0) {
          *DAT_08010b8c = *DAT_08010b8c & ~uVar8;
          *DAT_08010b90 = *puVar2;
          *puVar2 = uVar8;
          Buzzer_PlayMelody(2);
          break;
        }
        uVar8 = Ui_FirstActiveChannel();
        if ((*DAT_08010e5c < (uint)(1 << (uVar8 & 0xff))) && (param_2 == 1)) {
          Buzzer_PlayMelody(1);
        }
      }
      goto LAB_080101b6;
    }
  }
  if (param_2 == 1) {
    Buzzer_PlayMelody(1);
  }
LAB_080101b6:
  uVar7 = Ui_FirstActiveChannel();
  if (*puVar2 != 1 << (uVar7 & 0xff)) {
    uVar5 = Buzzer_PlayMelody(2,param_4);
    return uVar5;
  }
  if (param_2 == 1) {
    uVar5 = Buzzer_PlayMelody(2,param_4);
    return uVar5;
  }
  uVar5 = Buzzer_PlayMelody(4,param_4);
  return uVar5;
}

// ===== 0801021e Job_DispatchStarts

undefined4 Job_DispatchStarts(void)

{
  uint *puVar1;
  uint *puVar2;
  char *pcVar3;
  char *pcVar4;
  char cVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  undefined4 in_r3;
  uint uVar9;
  
  pcVar3 = DAT_08010b98;
  puVar2 = DAT_08010b94;
  for (uVar9 = 0; uVar9 < (uint)*DAT_08010b74 << 3; uVar9 = uVar9 + 1 & 0xff) {
    if (((int)((*DAT_08010ba0 >> uVar9) << 0x1f) < 0) &&
       ((int)((*DAT_08010e60 >> uVar9) << 0x1f) < 0)) {
      uVar7 = 1 << uVar9;
      *DAT_08010e60 = uVar7;
      puVar1 = DAT_08010b70;
      *DAT_08010b70 = uVar7;
      if ((*puVar2 == 1) && (uVar7 == 1)) {
        *DAT_08010b9c = 1;
      }
      iVar6 = Ui_CountActiveChannels();
      if ((iVar6 == 1) && (*puVar2 == *puVar1)) {
        *DAT_08010b9c = 1;
      }
      pcVar4 = DAT_08010ea4;
      uVar8 = *puVar1;
      uVar7 = *puVar2;
      if (uVar7 != uVar8) {
        cVar5 = *pcVar3;
        *DAT_08010ea8 = uVar7;
        *puVar2 = uVar8;
        *pcVar4 = cVar5;
        if (uVar7 < uVar8) {
          cVar5 = Ui_ChannelToRow();
          *pcVar3 = cVar5;
        }
        else {
          cVar5 = Ui_RowToChannel((int)cVar5);
          *pcVar3 = cVar5;
        }
        *DAT_08010b9c = 1;
      }
    }
  }
  return in_r3;
}

// ===== 080102c2 Job_UpdateRunFlags

void Job_UpdateRunFlags(void)

{
  if ((*DAT_08010eac != 0) && (*DAT_08010ba0 == 0)) {
    *DAT_08010eac = 0;
    *DAT_08010358 = 1;
    return;
  }
  if ((*DAT_08010eac == 0) && (*DAT_08010ba0 != 0)) {
    *DAT_08010eac = *DAT_08010ba0;
    *DAT_08010eb0 = 1;
  }
  return;
}

// ===== 08010300 Job_ResetAllChannels

/* 24 channel slots */

void Job_ResetAllChannels(void)

{
  int iVar1;
  int iVar2;
  
  for (iVar1 = 0; iVar1 < 0x18; iVar1 = iVar1 + 1) {
    *(undefined2 *)(DAT_08010364 + iVar1 * 2) = 500;
    *(undefined2 *)(DAT_08010368 + iVar1 * 2) = 0;
    *(undefined2 *)(DAT_0801036c + iVar1 * 2) = 0;
    iVar2 = DAT_08010eb4 + iVar1 * 2;
    *(undefined2 *)(iVar2 + 4) = 0xffff;
    *(undefined2 *)(iVar2 + 0x34) = 0;
  }
  return;
}

