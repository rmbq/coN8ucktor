/*
 * app/ui_screens.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001487c Ui_LogoWin_Callback

undefined8
Ui_LogoWin_Callback(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  short sVar2;
  int iVar3;
  short extraout_r1;
  undefined4 extraout_r1_00;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar3 = *param_1;
  if ((iVar3 != 1) && (iVar3 != 0xb)) {
    local_10 = param_3;
    local_c = param_4;
    if (iVar3 == 0xf) {
      WM_GetClientRect(&local_10);
      GUI_DrawWithColor(&local_10,0);
      local_10 = CONCAT22(local_10._2_2_,0x39);
      sVar2 = Ui_frag_00016714(0x39,extraout_r1_00,DAT_000155f4);
      local_c = CONCAT22(sVar2 + 0x8b,extraout_r1 + 0x38);
      local_10 = CONCAT22(0x8c,(undefined2)local_10);
      Ui_frag_0001670a();
      Gui_frag_00019054();
      return 0x100000000;
    }
    if (iVar3 == 0x1e) {
      param_1[3] = 0;
      return CONCAT44(param_2,param_1);
    }
    if (iVar3 == 0x113) {
      WM_RestartTimer(param_1[3],500);
      puVar1 = DAT_000155e8;
      if (*DAT_000155e8 < 3) {
        *DAT_000155e8 = *DAT_000155e8 + 1;
      }
      if (2 < *puVar1) {
        Gui_ShowScreen(3,0);
        iVar3 = Ui_LogoWin_Callback_frag_00017770();
        if (iVar3 == 0) {
          WM_DeleteWindow(param_1[1]);
          Job_StartAll();
          *(bool *)DAT_000155f0 = *DAT_000155ec == '\x02';
          return CONCAT44(param_2,param_1);
        }
      }
    }
    else {
      WM_DefaultProc(param_1);
    }
  }
  return CONCAT44(param_2,param_1);
}

// ===== 00014932 Ui_ShowLogoScreen

/* exact 1.00 from 0x0800b9fa */

void Ui_ShowLogoScreen(void)

{
  undefined4 uVar1;
  
  Ui_ClearGradient();
  uVar1 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_000155f8,0);
  WM_CreateTimer(uVar1,0x810,500,0);
  WM_SetFocus(uVar1);
  return;
}

// ===== 000174c0 Ui_DeleteAllWindows

/* exact 1.00 from 0x0800f108 */

void Ui_DeleteAllWindows(void)

{
  int iVar1;
  
  WM_GetDesktopWindow();
  iVar1 = WM_GetFirstChild();
  while (iVar1 != 0) {
    WM_DeleteWindow(iVar1);
    WM_GetDesktopWindow();
    iVar1 = WM_GetFirstChild();
    WM_GetDesktopWindow();
    WM_SetFocus();
  }
  return;
}

// ===== 000174ec Ui_RestorePrevScreen

/* gapfill 1.00 from 0x0800f134 */

void Ui_RestorePrevScreen(void)

{
  *DAT_0001773c = *DAT_00017740;
  return;
}

// ===== 000174f6 Ui_GoBack

/* exact 1.00 from 0x0800f13e */

void Ui_GoBack(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0001773c;
  *DAT_00017740 = *DAT_0001773c;
  *puVar1 = *DAT_00017744;
  *(undefined1 *)(puVar1 + 1) = 1;
  Ui_DeleteAllWindows();
  return;
}

// ===== 0001750a Gui_ShowScreen

/* exact 1.00 from 0x0800f152 */

void Gui_ShowScreen(undefined1 param_1,undefined1 param_2)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0001773c;
  *DAT_00017740 = *DAT_0001773c;
  *(undefined1 *)puVar1 = param_1;
  *(undefined1 *)((int)puVar1 + 1) = param_2;
  *(undefined1 *)(puVar1 + 1) = 1;
  return;
}

// ===== 00017520 Gui_Draw

/* fuzzy 0.87 from 0x0800f168 */

undefined4 Gui_Draw(void)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;
  undefined4 in_r3;
  bool bVar5;
  
  pcVar4 = DAT_00017748;
  pcVar3 = DAT_0001773c;
  cVar1 = *DAT_00017748;
  bVar5 = cVar1 == *DAT_0001773c;
  if (bVar5) {
    cVar1 = DAT_0001773c[4];
  }
  if (!bVar5 || cVar1 != '\0') {
    do {
      pcVar3[4] = '\0';
      *(undefined4 *)pcVar4 = *(undefined4 *)pcVar3;
      Charger_SetHold(0);
      switch(*pcVar4) {
      case '\x01':
        Buzzer_PlayMelody(0);
        Ui_DeleteAllWindows();
        Ui_ShowLogoScreen();
        break;
      case '\x02':
      case '\x03':
        Ui_DeleteAllWindows();
        Ui_ShowBootScreen();
        break;
      case '\x04':
        Ui_DeleteAllWindows();
        Ui_ShowAboutScreen();
        break;
      case '\x05':
      case '\x06':
        Ui_DeleteAllWindows();
        Ui_ShowDetailScreen();
        break;
      case '\a':
        Ui_DeleteAllWindows();
        Ui_ShowFactoryScreen();
        break;
      case '\b':
        Ui_DeleteAllWindows();
        Ui_ShowBootScreen();
        goto LAB_000175f2;
      case '\t':
        Ui_DeleteAllWindows();
        Charger_SetHold(1);
        Ui_ShowSelfCheckScreen();
        break;
      case '\n':
        Ui_DeleteAllWindows();
        *(undefined1 *)(DAT_0001774c + 2) = 1;
        Ui_ShowErrorScreen();
LAB_000175f2:
        Gui_frag_00019054();
        break;
      case '\f':
      case '\r':
      case '\x0e':
        Ui_DeleteAllWindows();
        Ui_ShowMessageScreen();
        break;
      case '\x10':
        if (*DAT_00017750 == 0) {
          Ui_DeleteAllWindows();
          Ui_ShowSettingsMenu();
        }
        else {
          WM_SetFocus();
        }
        break;
      case '\x11':
        Ui_ShowValueEditor();
        break;
      case '\x12':
        Ui_ShowListScreen();
        break;
      case '\x13':
        Ui_DeleteAllWindows();
        Ui_ShowMainScreen();
        break;
      case '\x14':
        Ui_DeleteAllWindows();
        Ui_ShowUnlockScreen();
      }
    } while (pcVar3[4] != '\0');
  }
  cVar1 = pcVar3[1];
  cVar2 = pcVar4[1];
  bVar5 = cVar2 == cVar1;
  if (bVar5) {
    cVar2 = pcVar4[4];
  }
  if (!bVar5 || cVar2 != '\0') {
    pcVar4[1] = cVar1;
    pcVar4[4] = '\0';
  }
  return in_r3;
}

// ===== 00017622 Gui_KeyScan

/* fuzzy 0.90 from 0x0800f276 */

int Gui_KeyScan(void)

{
  byte *pbVar1;
  char *pcVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int *piVar7;
  int *piVar8;
  int in_r3;
  int iVar9;
  int local_18;
  
  local_18 = in_r3;
  iVar4 = Key_GetEvent();
  iVar5 = Gui_frag_00020078();
  pbVar1 = DAT_00017754;
  iVar9 = 1;
  *DAT_00017754 =
       (byte)~(byte)(-(uint)((uint)(iVar5 - *(int *)(DAT_00017754 + 4)) < 0x1f5) >> 0x18) >> 7;
  pcVar2 = DAT_00017758;
  if (iVar4 == 0) {
    return local_18;
  }
  if (iVar4 == 0xb) {
    Buzzer_PlayMelody(1);
LAB_00017686:
    iVar4 = 0xd;
  }
  else {
    if (iVar4 == 0xc) {
      Buzzer_PlayMelody(4);
    }
    else {
      if (iVar4 == 0x17 || iVar4 == 0x21) {
        iVar9 = 2;
      }
      if (iVar4 == 0xb) goto LAB_00017686;
      if (iVar4 != 0xc) {
        if (iVar4 == 0x15 || iVar4 == 0x17) {
          iVar4 = 0x11;
        }
        else {
          if (iVar4 != 0x1f && iVar4 != 0x21) {
            return local_18;
          }
          iVar4 = 0x13;
        }
        goto LAB_00017688;
      }
    }
    iVar4 = 0x80;
  }
LAB_00017688:
  if (*pcVar2 != '\0') {
    return local_18;
  }
  uVar6 = Gui_frag_00020078();
  *(undefined4 *)(pbVar1 + 4) = uVar6;
  Backlight_SetLevel(*(undefined1 *)(DAT_0001775c + 4));
  piVar3 = DAT_00020738;
  piVar8 = (int *)DAT_00020738[1];
  *piVar8 = iVar4;
  piVar8[1] = iVar9;
  if (piVar8 == DAT_0002073c) {
    piVar7 = DAT_00020740;
  }
  else {
    piVar7 = piVar8 + 2;
  }
  if (((int *)*piVar3 == (int *)0x0) || (piVar7 != (int *)*piVar3)) {
    piVar8 = piVar7;
  }
  piVar3[1] = (int)piVar8;
  local_18 = iVar4;
  if ((code *)piVar3[3] != (code *)0x0) {
    (*(code *)piVar3[3])(&local_18);
  }
  piVar3[2] = iVar4;
  uVar6 = GUI_X_ExecIdleHook();
  return uVar6;
}

// ===== 000176b4 Gui_UpdateProgress

/* fuzzy 0.96 from 0x0800f318 */

void Gui_UpdateProgress(void)

{
  byte *pbVar1;
  byte bVar2;
  
  pbVar1 = DAT_00017764;
  if (*DAT_00017760 < '\x01') {
    return;
  }
  if (*DAT_00017760 != '\x01') {
    if (*DAT_00017760 == '\x02') {
      if (9 < *DAT_00017764) {
        bVar2 = 10;
LAB_00017706:
        *pbVar1 = bVar2;
        return;
      }
    }
    else if (*DAT_00017760 == '\x04') {
      bVar2 = SlaveUpdate_ProgressPercent();
      *pbVar1 = bVar2;
      if (0x59 < *pbVar1) {
        bVar2 = 0x5a;
        goto LAB_00017706;
      }
    }
    else if (*DAT_00017760 == '\x06') {
      if (0x5e < *DAT_00017764) {
        bVar2 = 0x5f;
        goto LAB_00017706;
      }
    }
    else if (*DAT_00017760 == '\b') {
      *DAT_00017764 = 100;
      *DAT_00017768 = 1;
      *DAT_0001776c = 1;
    }
  }
  return;
}

// ===== 00017722 Ui_ProgressActive

/* fuzzy 0.86 from 0x0800f390 */

undefined4 Ui_ProgressActive(void)

{
  if ((*DAT_00017760 < '\x01') || (*DAT_00017760 == '\x04')) {
    return 0;
  }
  return 1;
}

// ===== 00017770 Ui_LogoWin_Callback_frag_00017770

/* compiler fragment; callers: Ui_LogoWin_Callback */

char * Ui_LogoWin_Callback_frag_00017770(void)

{
  char *pcVar1;
  
  pcVar1 = DAT_00017948;
  if (*DAT_00017948 == '\0') {
    pcVar1 = (char *)(int)DAT_00017948[1];
  }
  if (*DAT_00017948 != '\0' || pcVar1 != (char *)0x0) {
    pcVar1 = (char *)0x1;
  }
  return pcVar1;
}

// ===== 00017796 GuiRemote_Query1

/* exact 1.00 from 0x0800f4a0 */

undefined8 GuiRemote_Query1(int param_1,undefined1 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  
  vTaskSuspendAll();
  puVar2 = DAT_00017948;
  if (param_1 == 1) {
    *DAT_00017948 = 1;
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

// ===== 000177ac Gui_Query

/* exact 1.00 from 0x0800f4d6 */

undefined8 Gui_Query(int param_1,undefined1 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  
  vTaskSuspendAll();
  puVar2 = DAT_00017948;
  if (param_1 == 1) {
    *DAT_00017948 = 0x17;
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

// ===== 000177e2 Gui_RemoteInit

/* fuzzy 0.93 from 0x0800f50c */

void Gui_RemoteInit(void)

{
  *(undefined1 *)(DAT_00017948 + 1) = 5;
  return;
}

// ===== 000177ea Gui_RemoteLatch

/* exact 1.00 from 0x0800f514 */

void Gui_RemoteLatch(void)

{
  undefined4 unaff_r7;
  
  vPortEnterCritical();
  *(short *)(DAT_00017948 + 4) = (short)*DAT_00017950;
  vPortExitCritical(unaff_r7);
  return;
}

// ===== 00017800 Gui_Step

/* gapfill 0.58 from 0x0800f52c */

void Gui_Step(void)

{
  char *pcVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  uVar3 = Gui_frag_00020078();
  pcVar1 = DAT_00017948;
  if (*DAT_00017948 != '\0') {
    vPortEnterCritical();
    if (*pcVar1 == '\x01') {
      cVar2 = '\x06';
LAB_0001782a:
      pcVar1[1] = cVar2;
    }
    else if (*pcVar1 == '\x17') {
      cVar2 = '\a';
      goto LAB_0001782a;
    }
    *pcVar1 = '\0';
    vPortExitCritical();
  }
  uVar4 = *(uint *)(pcVar1 + 8);
  iVar6 = uVar3 + 200;
  switch(pcVar1[1]) {
  case '\0':
    if (uVar3 <= uVar4) {
      return;
    }
    *(int *)(pcVar1 + 8) = iVar6;
    Gui_RemoteLatch();
    iVar6 = Vin_InRange();
    if (iVar6 == 0) {
      return;
    }
    iVar6 = *(int *)(pcVar1 + 0xc);
    *(uint *)(pcVar1 + 0xc) = iVar6 + 1U;
    if (iVar6 + 1U < 0x15) {
      return;
    }
    pcVar1[0xc] = '\0';
    pcVar1[0xd] = '\0';
    pcVar1[0xe] = '\0';
    pcVar1[0xf] = '\0';
    pcVar1[1] = '\n';
    cVar2 = '\x01';
LAB_00017910:
    pcVar1[2] = cVar2;
    return;
  case '\x01':
  case '\b':
    goto joined_r0x000178a6;
  case '\x02':
  case '\x03':
    goto switchD_00017842_caseD_2;
  case '\x04':
joined_r0x000178a6:
    if (uVar3 <= uVar4) {
      return;
    }
switchD_00017842_caseD_9:
    cVar2 = '\0';
    break;
  case '\x05':
    pcVar1[0xc] = '\0';
    pcVar1[0xd] = '\0';
    pcVar1[0xe] = '\0';
    pcVar1[0xf] = '\0';
    vTaskDelay(100);
    Gui_RemoteLatch();
    pcVar1[2] = '\0';
    iVar6 = Vin_InRange();
    if (iVar6 == 0) {
      *(uint *)(pcVar1 + 8) = uVar3 + 0x708;
      cVar2 = '\x04';
    }
    else {
      pcVar1[2] = '\x01';
      cVar2 = '\n';
    }
    break;
  case '\x06':
    Gui_Step_frag_00017960();
    Gui_RemoteLatch();
    uVar4 = (uint)*(ushort *)(pcVar1 + 4);
    if (uVar4 < 0x2329) {
      uVar4 = 9000 - uVar4;
    }
    else {
      uVar4 = DAT_00017954 + uVar4;
    }
    if (uVar4 < 0xc9) {
      vTaskDelay(300);
      if (*DAT_00017958 != '\0') goto switchD_00017842_caseD_7;
      cVar2 = '\x02';
      goto LAB_00017910;
    }
    pcVar1[2] = '\x01';
    cVar2 = '\b';
    break;
  case '\a':
switchD_00017842_caseD_7:
    Gui_Step_frag_00017960();
    Gui_RemoteLatch();
    iVar6 = Vin_InRange();
    if (iVar6 != 0) {
      pcVar1[2] = '\x01';
    }
    if (pcVar1[2] == '\0') {
      cVar2 = '\x01';
    }
    else {
      cVar2 = '\b';
    }
    pcVar1[1] = cVar2;
    *(uint *)(pcVar1 + 8) = uVar3 + 5000;
    return;
  case '\t':
    goto switchD_00017842_caseD_9;
  case '\n':
    if (uVar3 <= uVar4) {
      return;
    }
    *(int *)(pcVar1 + 8) = iVar6;
    Gui_RemoteLatch();
    iVar5 = Vin_InRange();
    if (iVar5 == 0) {
      iVar5 = *(int *)(pcVar1 + 0xc);
      *(uint *)(pcVar1 + 0xc) = iVar5 + 1U;
      if (iVar5 + 1U < 0xb) {
        return;
      }
      *(int *)(pcVar1 + 8) = iVar6;
      pcVar1[1] = '\0';
      pcVar1[2] = '\0';
      vTaskDelay(0xdc);
    }
    pcVar1[0xc] = '\0';
    pcVar1[0xd] = '\0';
    pcVar1[0xe] = '\0';
    pcVar1[0xf] = '\0';
    return;
  default:
    return;
  }
  pcVar1[1] = cVar2;
switchD_00017842_caseD_2:
  return;
}

// ===== 0001795c Vin_InRange

/* fuzzy 0.83 from 0x0800f486 */

uint Vin_InRange(void)

{
  int unaff_r4;
  
  return ~-(uint)(DAT_0001794c + (uint)*(ushort *)(unaff_r4 + 4) < 0x25e5) >> 0x1f;
}

// ===== 00017960 Gui_Step_frag_00017960

/* compiler fragment; callers: Gui_Step */

void Gui_Step_frag_00017960(void)

{
  int unaff_r4;
  
  *(undefined1 *)(unaff_r4 + 2) = 0;
  vTaskDelay(100);
  return;
}

// ===== 00018072 Gui_GoHome

/* callgraph 0.56 from 0x0800feaa */

void Gui_GoHome(void)

{
  undefined1 *puVar1;
  
  Settings_CommitIfChanged();
  puVar1 = DAT_0001843c;
  *DAT_00018ab0 = 1;
  *DAT_00018ab4 = 1;
  *DAT_00018ab8 = 1;
  Gui_ShowScreen(3,0);
  *puVar1 = 1;
  puVar1[1] = 0;
  Job_FirstBusyChannel(puVar1);
  Gui_GoHome_frag_000180b2();
  Backlight_IdleTimeout(puVar1);
  return;
}

// ===== 000180b2 Gui_GoHome_frag_000180b2

/* compiler fragment; callers: Gui_GoHome */

void Gui_GoHome_frag_000180b2(undefined1 param_1)

{
  int unaff_r4;
  
  *(undefined1 *)(unaff_r4 + 0x19) = param_1;
  *DAT_000183d4 = 0;
  return;
}

// ===== 00018a7e Ui_ShowBootScreen

void Ui_ShowBootScreen(void)

{
  undefined4 uVar1;
  
  Ui_ClearGradient();
  uVar1 = Ui_ShowMainWindow(DAT_00018d90);
  WM_CreateTimer(uVar1,0,100,0);
  WM_SetFocus(uVar1);
  return;
}

// ===== 00018ad0 Ui_MainWin_Callback

undefined8
Ui_MainWin_Callback(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  ushort *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  ushort *puVar7;
  ushort uVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  ushort uVar13;
  ushort uVar14;
  uint uVar15;
  ushort uVar16;
  ushort uVar17;
  ushort local_28;
  ushort local_26;
  short local_24;
  undefined2 local_22;
  
  puVar7 = DAT_00018da4;
  puVar6 = DAT_00018d9c;
  puVar5 = DAT_00018d98;
  puVar4 = DAT_00018d94;
  local_24 = (short)param_4;
  local_22 = (undefined2)((uint)param_4 >> 0x10);
  local_28 = (ushort)param_3;
  local_26 = (ushort)((uint)param_3 >> 0x10);
  iVar9 = *param_1;
  if (iVar9 == 1) {
    Ui_frag_00020654();
    goto LAB_00018ce6;
  }
  if (iVar9 == 0xb) {
    Backlight_SetLevel(*(undefined1 *)(DAT_00018da0 + 4));
    goto LAB_00018ce6;
  }
  if (iVar9 == 0xe) {
    uVar11 = Ui_frag_00018dba();
    if (*(int *)(param_1[3] + 4) != 0) {
      Buzzer_PlayMelody(1);
      Ui_OnKeyWake();
      *DAT_00018dac = 1;
      *puVar6 = 1;
    }
    WM_TimerRestartLocked(param_1[1],0x401);
LAB_00018cda:
    WM_SelectWindow(uVar11);
  }
  else {
    if (iVar9 == 0xf) {
      uVar11 = Ui_frag_00018dc0();
      Ui_frag_00018a66(uVar11,0);
      puVar4[2] = 0x2d;
      puVar4[3] = 0;
      *puVar4 = 0x78;
      puVar4[1] = 100;
      goto LAB_00018ce6;
    }
    if (iVar9 == 0x15) {
      iVar10 = 0x1802;
    }
    else {
      iVar10 = 0;
      if (iVar9 != 0x1e) {
        if (iVar9 == 0x2f) goto LAB_00018ce6;
        if (iVar9 != 0x113) {
          if (iVar9 == 0x401) {
            *DAT_00018d98 = 1;
LAB_00018ca4:
            Gui_ShowScreen(3,0);
          }
          else {
            uVar8 = 0;
            if (iVar9 == 0x403) {
              for (; uVar8 < (ushort)((ushort)*DAT_00018cf0 << 3); uVar8 = uVar8 + 1 & 0xff) {
                iVar9 = DAT_00018d48 + (short)uVar8 * 0x28;
                cVar3 = *(char *)(iVar9 + 0x231);
                if (*(char *)(iVar9 + 0x5f1) != cVar3) {
                  if (cVar3 != '\0') {
                    *DAT_00018d7c = 1;
                  }
                  Ui_OnKeyWake();
                  *puVar5 = 1;
                  *puVar6 = 1;
                  goto LAB_00018ca4;
                }
              }
            }
            else {
              WM_DefaultProc(param_1);
            }
          }
          goto LAB_00018ce6;
        }
        WM_RestartTimer(param_1[3],1000);
        uVar11 = Ui_frag_00018dba();
        uVar8 = *puVar7;
        local_28 = *puVar4;
        uVar15 = (uint)puVar7[1];
        local_26 = puVar4[1];
        local_24 = uVar8 + local_28;
        local_22 = (undefined2)(local_26 + uVar15);
        Ui_frag_00018a66(local_26 + uVar15,0);
        iVar9 = *(int *)(puVar4 + 2);
        uVar1 = *puVar4;
        uVar2 = puVar4[1];
        uVar14 = uVar2 - 10;
        uVar17 = uVar1 + 0x14;
        uVar12 = 0x13b;
        uVar13 = uVar17;
        if (iVar9 == 0x2d) {
          uVar15 = (uint)uVar8 + (uint)uVar17;
          if (uVar2 == 10) {
            if (uVar15 < 0xdd) {
LAB_00018c0a:
              uVar12 = 0x87;
            }
            else {
LAB_00018c2a:
              uVar12 = 0xe1;
            }
          }
          else {
            uVar16 = uVar14;
            if (uVar15 < 0xdd) goto LAB_00018c2e;
          }
LAB_00018c2c:
          *(undefined4 *)(puVar4 + 2) = uVar12;
          uVar13 = uVar17;
          uVar16 = uVar14;
        }
        else {
          uVar16 = uVar2 + 10;
          if (iVar9 == 0x87) {
            if ((uint)uVar8 + (uint)uVar17 < 0xdd) {
              if (uVar15 + uVar16 < 0x136) goto LAB_00018c2e;
LAB_00018c02:
              uVar12 = 0x2d;
              uVar14 = uVar16;
            }
            else {
              uVar14 = uVar16;
              if (uVar15 + uVar16 < 0x136) goto LAB_00018c2a;
            }
            goto LAB_00018c2c;
          }
          uVar17 = uVar1 - 0x14;
          if (iVar9 == 0xe1) {
            if (0x135 < uVar15 + uVar16) {
              uVar14 = uVar16;
              if (uVar1 == 0x14) goto LAB_00018c02;
              goto LAB_00018c2c;
            }
            uVar13 = uVar17;
            uVar14 = uVar16;
            if (uVar1 == 0x14) goto LAB_00018c0a;
          }
          else {
            uVar13 = uVar1;
            uVar16 = uVar2;
            if (iVar9 == 0x13b) {
              if (uVar1 == 0x14) {
                if (uVar2 == 10) {
                  uVar12 = 0x87;
                }
                else {
                  uVar12 = 0x2d;
                }
                goto LAB_00018c2c;
              }
              uVar13 = uVar17;
              uVar16 = uVar14;
              if (uVar2 == 10) goto LAB_00018c2a;
            }
          }
        }
LAB_00018c2e:
        puVar4[1] = uVar16;
        *puVar4 = uVar13;
        GUI_SetColor(0xffffff);
        GUI_SetBkColor(0);
        GUI_SetFont(*DAT_00018d50);
        Ui_BuildGradient(DAT_00018da8,0);
        GUI_DrawBitmap(puVar7,*puVar4,puVar4[1]);
        Channels_SnapshotForUi();
        Ui_frag_00018db0();
        goto LAB_00018cda;
      }
    }
    param_1[3] = iVar10;
  }
LAB_00018ce6:
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 00018dd0 Ui_ShowMainScreen

void Ui_ShowMainScreen(void)

{
  undefined4 uVar1;
  
  Ui_ClearGradient();
  uVar1 = Ui_ShowMainWindow(DAT_00018de4);
  WM_CreateTimer(uVar1,0,1000,0);
  WM_SetFocus(uVar1);
  return;
}

// ===== 00018e06 Ui_ShowMainWindow

/* gapfill 0.42 from 0x08010e64 */

void Ui_ShowMainWindow(undefined4 param_1)

{
  undefined4 uStack00000000;
  undefined4 uStack00000004;
  
  uStack00000000 = 2;
  uStack00000004 = param_1;
  WM_CreateWindow(0,0,0xf0);
  return;
}

// ===== 00019054 Gui_frag_00019054

/* compiler fragment; callers: Gui_Draw,Ui_LogoWin_Callback */

void Gui_frag_00019054(void)

{
  Lcd_WriteCommand(0x29);
  return;
}

// ===== 0001bac8 Ui_FmtChannelState

undefined4 Ui_FmtChannelState(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 uVar2;
  
  switch(param_2) {
  case 3:
    uVar2 = 8;
    break;
  case 4:
    uVar2 = 0x24;
    break;
  case 5:
    uVar2 = 0x27;
    break;
  case 6:
    uVar2 = 0x28;
    break;
  case 7:
    uVar2 = 0x25;
    break;
  case 8:
    uVar2 = 0x26;
    break;
  default:
    cVar1 = *(char *)(DAT_0001c7d0 + (short)*(char *)(*DAT_0001c7cc + 5) * 0xc);
    if (cVar1 == '\x03') {
      uVar2 = 0x10;
    }
    else {
      if (param_2 != 9 && param_2 != 10) {
        uVar2 = sprintf(param_1,&DAT_0001c57c,param_4);
        return uVar2;
      }
      if (cVar1 != '\x05') {
        return param_4;
      }
      uVar2 = 0x22;
    }
    break;
  case 0xb:
  case 0xc:
    uVar2 = 0x23;
  }
  uVar2 = Lang_GetString(uVar2);
  uVar2 = sprintf(param_1,&DAT_0001bc64,uVar2,param_4);
  return uVar2;
}

// ===== 0001d150 Ui_ShowDetailScreen

void Ui_ShowDetailScreen(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 extraout_r1;
  undefined4 extraout_r1_00;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  undefined4 unaff_r7;
  
  Ui_ClearGradient();
  puVar1 = DAT_0001d1c8;
  *DAT_0001d1a8 = DAT_0001d1c8;
  *puVar1 = 1;
  puVar1[2] = 0;
  if (*DAT_0001d1c4 == '\x06') {
    nop_0001d1d0(DAT_0001d1cc);
    uVar5 = 0x140;
    uVar4 = 0xce;
    uVar2 = 0x22;
    uVar3 = extraout_r1;
  }
  else {
    nop_0001d1d0(DAT_0001d1cc);
    uVar5 = 0xcd;
    uVar4 = 0xf0;
    uVar2 = 0;
    uVar3 = extraout_r1_00;
  }
  uVar3 = WM_CreateWindow(uVar2,uVar3,uVar4,uVar5);
  WM_SetFocus(uVar3,unaff_r5,unaff_r6,unaff_r7);
  return;
}

// ===== 0001d1d0 nop_0001d1d0

/* compiler fragment; callers: Ui_ShowDetailScreen */

void nop_0001d1d0(void)

{
  return;
}

// ===== 0001d3d4 Ui_ShowMessageScreen

void Ui_ShowMessageScreen(void)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 unaff_r4;
  
  Ui_ClearGradient();
  cVar1 = *DAT_0001d5dc;
  if ((cVar1 == '\f' || cVar1 == '\r') || cVar1 == '\x0e') {
    uVar2 = DAT_0001d5ec;
  }
  else {
    if (cVar1 != '\x0f') goto LAB_0001d41c;
    uVar2 = DAT_0001d5f0;
  }
  if (DAT_0001d5dc[1] == '\x01') {
    nop_0001d436(1,uVar2);
    uVar4 = 0x140;
    uVar3 = 0xce;
    uVar2 = 0x22;
  }
  else {
    nop_0001d436(DAT_0001d5dc[1],uVar2);
    uVar4 = 0xcd;
    uVar3 = 0xf0;
    uVar2 = 0;
  }
  unaff_r4 = WM_CreateWindow(uVar2,0,uVar3,uVar4);
LAB_0001d41c:
  WM_CreateTimer(unaff_r4,0,3000,0);
  WM_SetFocus(unaff_r4);
  return;
}

// ===== 0001d436 nop_0001d436

/* compiler fragment; callers: Ui_ShowMessageScreen */

void nop_0001d436(void)

{
  return;
}

// ===== 0001d5ac Ui_ShowErrorScreen

/* exact 1.00 from 0x08016322 */

void Ui_ShowErrorScreen(void)

{
  undefined4 uVar1;
  
  uVar1 = DAT_0001d600;
  WM_CreateWindow(0,0,0xf0,0x140);
  WM_SetFocus();
  Buzzer_PlayMelody(6,2,uVar1,0);
  return;
}

// ===== 0001e15c Ui_ShowSettingsMenu

/* fuzzy 0.91 from 0x0801705a */

void Ui_ShowSettingsMenu(void)

{
  char *pcVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  int iVar4;
  
  Ui_ClearGradient();
  iVar4 = DAT_0001e230;
  pcVar1 = DAT_0001e1f0;
  *(int *)(DAT_0001e1f0 + 4) = DAT_0001e230;
  *(undefined1 *)(iVar4 + 5) = 0x28;
  *(undefined2 *)(iVar4 + 10) = 0;
  *(undefined1 *)(iVar4 + 5) = 6;
  *(undefined1 *)(iVar4 + 0x30) = 5;
  *(undefined4 *)(iVar4 + 0x68) = 0;
  if (*(char *)(DAT_0001e20c + 1) == '\0') {
    Menu_BuildItems();
  }
  else if (*(char *)(DAT_0001e20c + 1) == '\x03') {
    MenuFactory_GetTitle();
  }
  uVar2 = Menu_FindItem((int)*pcVar1);
  iVar4 = *(int *)(pcVar1 + 4);
  *(undefined2 *)(iVar4 + 0xc) = uVar2;
  if (*(ushort *)(iVar4 + 0x10) <= *(ushort *)(iVar4 + 0xc)) {
    *(undefined2 *)(iVar4 + 0xc) = 0;
  }
  uVar3 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_0001e234,0);
  *(undefined4 *)(pcVar1 + 8) = uVar3;
  *(undefined1 *)(*(int *)(pcVar1 + 4) + 1) = 1;
  *(undefined2 *)(*(int *)(pcVar1 + 4) + 8) = 0;
  WM_CreateTimer(*(undefined4 *)(pcVar1 + 8),0,500,0);
  WM_SetFocus(*(undefined4 *)(pcVar1 + 8));
  return;
}

// ===== 0001e790 Ui_ShowListScreen

/* fuzzy 0.97 from 0x08017730 */

void Ui_ShowListScreen(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = DAT_0001e7e8;
  piVar1 = DAT_0001e7cc;
  *DAT_0001e7cc = DAT_0001e7e8 + 0x6c;
  *(undefined2 *)(iVar2 + 0x78) = 8;
  uVar3 = WM_CreateWindow(0x78,0,0xf0,0x140,2,DAT_0001e7f0,0);
  *(undefined4 *)*piVar1 = uVar3;
  WM_SetFocus();
  return;
}

// ===== 0001ec46 Ui_ShowValueEditor

/* fuzzy 0.96 from 0x08017cc2 */

void Ui_ShowValueEditor(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = DAT_0001ec78;
  *DAT_0001ec78 = DAT_0001eca4;
  uVar2 = WM_CreateWindow(0x78,0,0xf0,0x140,2,DAT_0001eca8,0);
  *(undefined4 *)*puVar1 = uVar2;
  WM_SetFocus();
  return;
}

// ===== 0001ef1c Ui_ShowAboutScreen

void Ui_ShowAboutScreen(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  Ui_ClearGradient();
  puVar1 = DAT_0001ef70;
  DAT_0001ef70[1] = 0;
  puVar1[2] = 0;
  uVar2 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_0001ef90,0);
  *puVar1 = uVar2;
  WM_CreateTimer(uVar2,0,1000,0);
  WM_SetFocus(*puVar1);
  return;
}

// ===== 0001f474 Ui_ShowUnlockScreen

void Ui_ShowUnlockScreen(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  Ui_ClearGradient();
  puVar1 = DAT_0001f4d4;
  DAT_0001f4d4[4] = 0;
  puVar1[6] = 0;
  puVar1[5] = 0xffffffff;
  uVar3 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_0001f4f0,0);
  iVar2 = DAT_0001f4d8;
  *puVar1 = uVar3;
  if (*(char *)(iVar2 + 1) == '\x02') {
    WM_CreateTimer(uVar3,0,10000,0);
  }
  WM_SetFocus(*puVar1);
  return;
}

// ===== 0001f568 Ui_ShowFactoryScreen

/* fuzzy 0.90 from 0x080186e4 */

void Ui_ShowFactoryScreen(void)

{
  undefined4 unaff_r4;
  
  Ui_ClearGradient();
  if (*DAT_0001f69c == '\a') {
    unaff_r4 = WM_CreateWindow(0,0,0xf0,0x140,2,0x1f5b1,0);
  }
  WM_CreateTimer(unaff_r4,0,1000,0);
  WM_SetFocus(unaff_r4);
  return;
}

// ===== 0001f5b0 Ui_FactoryWin_Callback

void Ui_FactoryWin_Callback(int *param_1)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  ushort uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  iVar3 = DAT_0001f6a8;
  puVar2 = DAT_0001f6a4;
  puVar1 = DAT_0001f6a0;
  iVar6 = *param_1;
  if (iVar6 != 1) {
    if (iVar6 == 0xb) {
      *(undefined4 *)(DAT_0001f6a8 + 0x14) = 0;
      return;
    }
    if (iVar6 == 0xe) {
      if (*(int *)(param_1[3] + 4) != 0) {
        *(undefined2 *)(*DAT_0001f6b4 + 8) = 0;
        iVar7 = ((int *)param_1[3])[1];
        iVar6 = *(int *)param_1[3];
        *(undefined4 *)(iVar3 + 0x14) = 0;
        if (iVar6 == 0xd) goto LAB_0001f670;
        if (iVar7 == 1) {
          Buzzer_PlayMelody(1);
          return;
        }
      }
    }
    else {
      if (iVar6 == 0xf) {
        Ui_RedrawSummary();
        return;
      }
      if (iVar6 == 0x1e) {
        param_1[3] = 0;
        return;
      }
      if (iVar6 == 0x2f) {
        WM_TimerRestartLocked(param_1[1],0x400);
        return;
      }
      if (iVar6 != 0x113) {
        WM_DefaultProc();
        return;
      }
      WM_RestartTimer(param_1[3],1000);
      Channels_SnapshotForUi();
      for (uVar4 = 0; uVar4 < (ushort)((ushort)*DAT_0001f6ac << 3); uVar4 = uVar4 + 1 & 0xff) {
        iVar6 = DAT_0001f6b0 + (short)uVar4 * 0x28;
        if (*(char *)(iVar6 + 0x5f1) != *(char *)(iVar6 + 0x231)) {
          *puVar2 = 1;
          *puVar1 = 1;
          Gui_ShowScreen(3,0);
          break;
        }
      }
      uVar5 = *(int *)(iVar3 + 0x14) + 1000;
      *(uint *)(iVar3 + 0x14) = uVar5;
      if (9999 < uVar5) {
LAB_0001f670:
        *puVar2 = 1;
        *puVar1 = 1;
        Gui_ShowScreen(3,0);
        return;
      }
    }
  }
  return;
}

// ===== 0001f6b8 Ui_ShowBootScreen

/* fuzzy 0.89 from 0x08010af4 */

void Ui_ShowBootScreen(void)

{
  undefined4 uVar1;
  
  Ui_ClearGradient();
  uVar1 = WM_CreateWindow(0,0,0xf0,0x140,2,0x1f6f5,0);
  WM_CreateTimer(uVar1,0,100,0);
  WM_SetFocus(uVar1);
  return;
}

// ===== 0001f8bc Ui_ShowSelfCheckScreen

void Ui_ShowSelfCheckScreen(void)

{
  undefined4 unaff_r4;
  
  Ui_ClearGradient();
  if (*DAT_0001fb98 == '\t') {
    unaff_r4 = WM_CreateWindow(0,0,0xf0,0x140,2,&LAB_0001f904_1,0);
  }
  WM_CreateTimer(unaff_r4,0,100,0);
  WM_SetFocus(unaff_r4);
  return;
}

// ===== 0001fbbc frag_0001fbbc

/* compiler fragment; callers:  */

void frag_0001fbbc(void)

{
  WM_GetClientRect();
  return;
}

// ===== 0001fbc2 frag_0001fbc2

/* compiler fragment; callers:  */

int frag_0001fbc2(void)

{
  int unaff_r9;
  
  return (int)*(char *)(unaff_r9 + 0x15);
}

// ===== 0001fbca frag_0001fbca

/* compiler fragment; callers:  */

void frag_0001fbca(undefined2 param_1)

{
  undefined2 uStack00000006;
  
  uStack00000006 = param_1;
  GUI_DrawWithColor();
  return;
}

// ===== 00020078 Gui_frag_00020078

/* compiler fragment; callers: Gui_KeyScan,Gui_Step */

undefined4 Gui_frag_00020078(void)

{
  return *(undefined4 *)(DAT_00020488 + 0x50);
}

// ===== 00025ea0 Gui_SetDefaultTheme

/* fuzzy 1.00 from 0x08019828 */

void Gui_SetDefaultTheme(void)

{
  GUI_Lock();
  *DAT_00025eb8 = DAT_00025eb4;
  GUI_Unlock();
  return;
}

