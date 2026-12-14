/*
 * generated/app/ui_boot.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08010370 .. 0x08010f00
 */
#include "ghidra_types.h"

// ===== 08010370 Boot_ShowBootMessage

/* Prints "This is N8 Boot!" / "This is N16/N24 Boot!" */

undefined8 Boot_ShowBootMessage(int *param_1)

{
  ushort uVar1;
  uint *puVar2;
  byte *pbVar3;
  uint *puVar4;
  byte *pbVar5;
  undefined4 *puVar6;
  uint *puVar7;
  undefined1 *puVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  char *pcVar12;
  char cVar13;
  byte bVar14;
  ushort uVar15;
  int iVar16;
  undefined4 uVar17;
  int iVar18;
  uint uVar19;
  uint uVar20;
  short sVar21;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  
  puVar4 = DAT_08010b94;
  puVar2 = DAT_08010b70;
  iVar16 = *param_1;
  if ((iVar16 != 1) && (iVar16 != 0xb)) {
    if (iVar16 == 0xe) {
      uVar17 = WM_SelectWindow(param_1[1]);
      if (((undefined4 *)param_1[3])[1] != 0) {
        Key_OnEvent(*(undefined4 *)param_1[3]);
      }
      WM_TimerRestartLocked(param_1[1],0x401);
      WM_SelectWindow(uVar17);
    }
    else if (iVar16 == 0xf) {
      WM_GetClientRect(&local_30);
      piVar9 = DAT_08010eb8;
      local_2c = 0x29;
      GUI_DrawWithColor(&local_30,*(undefined4 *)(*DAT_08010eb8 + 4));
      WM_GetClientRect(&local_30);
      local_30 = 0x29;
      GUI_DrawWithColor(&local_30,0xffffff);
      local_30 = 0x24;
      local_2c = 0x24;
      local_2e = 0x17;
      local_2a = 0x129;
      GUI_SetColor(*(undefined4 *)*piVar9);
      GUI_SetBkColor(*(undefined4 *)(*piVar9 + 4));
      GUI_ClearRect((int)local_30,(int)local_2e,(int)local_2c,(int)local_2a);
      WM_GetClientRect(&local_30);
      local_2a = local_2e + 0x1d;
      local_30 = 0x29;
      GUI_DrawWithColor(&local_30,*(undefined4 *)(*piVar9 + 0x14));
      WM_GetClientRect(&local_30);
      local_30 = 0x29;
      local_2e = 0x104;
      GUI_DrawWithColor(&local_30,*(undefined4 *)(*piVar9 + 0x10));
      WM_GetClientRect(&local_30);
      GUI_SetColor(*(undefined4 *)(*piVar9 + 0x18));
      GUI_SetBkColor(*(undefined4 *)(*piVar9 + 0x10));
      puVar6 = DAT_08010ebc;
      GUI_SetFont(*DAT_08010ebc);
      puVar8 = DAT_08010eb4;
      puVar2 = DAT_08010ea8;
      if (*DAT_08010ea8 == 0) {
        for (uVar19 = 0; iVar16 = SlaveUpdate_GetSlaveCount(), uVar19 < (uint)(iVar16 << 3);
            uVar19 = uVar19 + 1 & 0xff) {
          *(undefined2 *)(DAT_08010ec0 + uVar19 * 2) = 500;
          *(undefined2 *)(DAT_08010ec4 + uVar19 * 2) = 0;
          *(undefined2 *)(DAT_08010ec8 + uVar19 * 2) = 0;
          *(undefined2 *)(puVar8 + uVar19 * 2 + 4) = 0xffff;
          *(undefined2 *)(puVar8 + uVar19 * 2 + 0x34) = 0;
        }
      }
      pcVar12 = DAT_08010ecc;
      if (*DAT_08010ecc == '\0') {
        Ui_DrawMainScreen();
        *puVar2 = 1;
      }
      else {
        *DAT_08010ed0 = 0;
        *DAT_08010ed4 = 0;
        Ui_DrawMainScreenCompact();
        *pcVar12 = '\0';
      }
      iVar16 = SlaveUpdate_GetSlaveCount();
      if (iVar16 != 0) {
        GUI_SetFont(*puVar6);
        GUI_SetColor(DAT_08010ed8);
        GUI_SetBkColor(*(undefined4 *)(*piVar9 + 0x14));
        WM_GetClientRect(&local_30);
        local_30 = local_2c + -0x28;
        local_2a = 0x1d;
        iVar16 = SlaveUpdate_GetSlaveCount();
        uVar17 = DAT_08010edc;
        sprintf(DAT_08010edc,&DAT_08010880,iVar16 << 3);
        Text_DrawAligned(uVar17,&local_30,0xd);
      }
      iVar16 = Board_IsSingle();
      if (iVar16 == 0) {
        iVar16 = SlaveUpdate_GetSlaveCount();
        if (iVar16 == 1) {
          GUI_SetFont(*puVar6);
          GUI_SetColor(0xffffff);
          GUI_SetBkColor(0xff);
          WM_GetClientRect(&local_30);
          uVar17 = DAT_08010edc;
          local_30 = 0x2d;
          local_2c = local_2c + -5;
          local_2e = 0x82;
          local_2a = *(short *)(DAT_08010ee0 + 2) * 2 + 0x8c;
          sprintf(DAT_08010edc,&DAT_08010f40,s_Error__08010f48,s_This_is_N16_N24_Boot__08010f50);
          GUI_DrawWithColor(&local_30,0xff);
          GUI_DispStringInRectWrap(uVar17,&local_30,0xe,1);
        }
      }
      else if (*DAT_08010ee4 != '\0') {
        GUI_SetFont(*puVar6);
        GUI_SetColor(0xffffff);
        GUI_SetBkColor(0xff);
        WM_GetClientRect(&local_30);
        uVar17 = DAT_08010edc;
        local_30 = 0x2d;
        local_2c = local_2c + -5;
        local_2e = 0x82;
        local_2a = *(short *)(DAT_08010ee0 + 2) * 2 + 0x8c;
        sprintf(DAT_08010edc,&DAT_08010f40,s_Error__08010f48,s_This_is_N8_Boot__08010f68);
        GUI_DrawWithColor(&local_30,0xff);
        GUI_DispStringInRectWrap(uVar17,&local_30,0xe,1);
      }
      *DAT_08010ee8 = 0;
    }
    else if (iVar16 == 0x15) {
      param_1[3] = 0x1802;
    }
    else if (iVar16 == 0x1e) {
      param_1[3] = 0;
    }
    else if (iVar16 == 0x2f) {
      uVar17 = WM_GetDesktopWindow();
      WM_TimerRestartLocked(uVar17,0x401);
    }
    else if (iVar16 == 0x113) {
      WM_RestartTimer(param_1[3],500);
      uVar17 = WM_SelectWindow(param_1[1]);
      Channels_SnapshotForUi();
      pbVar3 = DAT_08010b74;
      for (uVar19 = 0; bVar14 = *DAT_08010b74, uVar19 < (uint)bVar14 << 3;
          uVar19 = uVar19 + 1 & 0xff) {
        if (((int)((*DAT_08010b94 >> uVar19) << 0x1f) < 0) &&
           (iVar16 = DAT_08010eec + uVar19 * 0x28,
           *(char *)(iVar16 + 0x231) != *(char *)(iVar16 + 0x5f1))) {
          *DAT_08010ef0 = 1;
          break;
        }
      }
      for (uVar19 = 0; uVar19 < (uint)bVar14 << 3; uVar19 = uVar19 + 1 & 0xff) {
        if ((int)((*DAT_08010b94 >> uVar19) << 0x1f) < 0) {
          iVar16 = DAT_08010eec + uVar19 * 0x28;
          if (*(char *)(iVar16 + 0x232) != *(char *)(iVar16 + 0x5f2)) {
            *(char *)(iVar16 + 0x5f2) = *(char *)(iVar16 + 0x232);
            *DAT_08010ef4 = 1;
            break;
          }
        }
      }
      for (uVar19 = 0; uVar19 < (uint)*pbVar3 << 3; uVar19 = uVar19 + 1 & 0xff) {
        iVar16 = uVar19 * 0x28 + DAT_08010eec;
        if (*(char *)(iVar16 + 0x231) != *(char *)(iVar16 + 0x5f1)) {
          *DAT_08010eb4 = 1;
          cVar13 = *(char *)(iVar16 + 0x231);
          if (cVar13 == '\0') {
            if ((*DAT_08010f04 == '\0') || (uVar20 = Ui_FirstSelectedChannel(), uVar19 != uVar20)) {
              *DAT_08010ef8 = 0;
            }
            else {
              *DAT_08010ef8 = 1;
            }
          }
          else if ((((cVar13 == '\x04') || (cVar13 == '\x06')) || (cVar13 == '\f')) ||
                  ((cVar13 == '\x0e' || (cVar13 == '\x10')))) {
            uVar20 = Ui_FirstSelectedChannel();
            if (uVar19 == uVar20) {
              *DAT_08010efc = 1;
            }
            Buzzer_PlayMelody(9);
          }
          else {
            *DAT_08010f00 = 1;
          }
        }
      }
      cVar13 = Ui_AnyBoardFlagSet();
      *DAT_08010f04 = cVar13;
      Ui_ResetChannelFlags();
      Ui_RefreshChannelMasks();
      Job_UpdateRunFlags();
      Job_DispatchStarts();
      uVar19 = 0;
      while( true ) {
        iVar16 = Ui_FirstSelectedChannel();
        pbVar5 = DAT_08010b98;
        if ((int)(iVar16 - (uint)*DAT_08010b98) <= (int)uVar19) break;
        iVar16 = DAT_08010eec + uVar19 * 0x28;
        cVar13 = *(char *)(iVar16 + 0x231);
        if (((*(char *)(iVar16 + 0x5f1) != cVar13) && (*(char *)(iVar16 + 0x5f1) != '\0')) &&
           (((cVar13 == '\x04' || (((cVar13 == '\x06' || (cVar13 == '\x0e')) || (cVar13 == '\f'))))
            || (cVar13 == '\x10')))) {
          Ui_SelectChannel(uVar19);
        }
        *(undefined1 *)(iVar16 + 0x5f1) = *(undefined1 *)(iVar16 + 0x231);
        uVar19 = uVar19 + 1 & 0xff;
      }
      iVar16 = Ui_FirstSelectedChannel();
      for (uVar19 = (iVar16 + 8) - (uint)*pbVar5; iVar16 = DAT_08010f08, uVar19 = uVar19 & 0xff,
          uVar19 < (uint)*pbVar3 << 3; uVar19 = uVar19 + 1) {
        iVar16 = DAT_08010eec + uVar19 * 0x28;
        cVar13 = *(char *)(iVar16 + 0x231);
        if (((*(char *)(iVar16 + 0x5f1) != cVar13) && (*(char *)(iVar16 + 0x5f1) != '\0')) &&
           ((((cVar13 == '\x04' || ((cVar13 == '\x06' || (cVar13 == '\x0e')))) || (cVar13 == '\f'))
            || (cVar13 == '\x10')))) {
          Ui_SelectChannel2(uVar19);
        }
        *(undefined1 *)(iVar16 + 0x5f1) = *(undefined1 *)(iVar16 + 0x231);
      }
      if (*(int *)(DAT_08010f08 + 0x10) != 0) {
        *(int *)(DAT_08010f08 + 0x10) = *(int *)(DAT_08010f08 + 0x10) + -500;
      }
      iVar10 = DAT_08010ec0;
      for (uVar19 = 0; iVar11 = DAT_08010ec8, puVar8 = DAT_08010eb4, uVar19 < (uint)*pbVar3 << 3;
          uVar19 = uVar19 + 1 & 0xff) {
        iVar18 = uVar19 * 0x28 + DAT_08010eec;
        cVar13 = *(char *)(iVar18 + 0x231);
        if ((((cVar13 == '\x03') || (cVar13 == '\x05')) || (cVar13 == '\v')) ||
           ((cVar13 == '\r' || (cVar13 == '\x0f')))) {
          if (*(uint *)(iVar18 + 0x24c) < 5) {
            Filter_Update(DAT_08010eb4 + uVar19 * 0x10 + 100,*(undefined2 *)(iVar18 + 0x238));
            Filter_Reset(puVar8 + uVar19 * 0x10 + 100);
          }
          else {
            sVar21 = *(short *)(DAT_08010ec8 + uVar19 * 2) + 500;
            *(short *)(DAT_08010ec8 + uVar19 * 2) = sVar21;
            if (*(short *)(iVar10 + uVar19 * 2) <= sVar21) {
              *(undefined2 *)(iVar11 + uVar19 * 2) = 0;
              puVar8 = DAT_08010eb4;
              Filter_Update(DAT_08010eb4 + uVar19 * 0x10 + 100,*(undefined2 *)(iVar18 + 0x238));
              uVar15 = Filter_Get(puVar8 + uVar19 * 0x10 + 100);
              iVar11 = DAT_08010ec4;
              if (uVar15 < 100) break;
              uVar1 = *(ushort *)(DAT_08010ec4 + uVar19 * 2);
              iVar18 = DAT_08010f0c + uVar19 * 0x2a8;
              *(ushort *)(iVar18 + (uint)uVar1 * 2) = uVar15;
              if (uVar15 < *(ushort *)(puVar8 + uVar19 * 2 + 4)) {
                *(ushort *)(puVar8 + uVar19 * 2 + 4) = uVar15;
              }
              if (*(ushort *)(puVar8 + uVar19 * 2 + 0x34) < uVar15) {
                *(ushort *)(puVar8 + uVar19 * 2 + 0x34) = uVar15;
              }
              uVar1 = uVar1 + 1;
              *(ushort *)(iVar11 + uVar19 * 2) = uVar1;
              if (0x153 < uVar1) {
                for (uVar20 = 0; uVar20 < 0xaa; uVar20 = uVar20 + 1) {
                  *(undefined2 *)(iVar18 + uVar20 * 2) = *(undefined2 *)(iVar18 + uVar20 * 4);
                }
                *(undefined2 *)(iVar11 + uVar19 * 2) = 0xaa;
                *(short *)(iVar10 + uVar19 * 2) = *(short *)(iVar10 + uVar19 * 2) << 1;
              }
            }
          }
        }
      }
      *(int *)(iVar16 + 0x14) = *(int *)(iVar16 + 0x14) + 500;
      Backlight_IdleTimeout(iVar16);
      if (*DAT_08010f10 != '\0') {
        WM_TimerRestartLocked(param_1[1],0x403);
      }
      WM_SelectWindow(uVar17);
    }
    else if (iVar16 == 0x401) {
      uVar19 = *DAT_08010b70;
      uVar20 = *DAT_08010b94;
      if (uVar20 != uVar19) {
        *DAT_08010f14 = 1;
        *DAT_08010f18 = 1;
        *DAT_08010f1c = 1;
        pbVar5 = DAT_08010ea4;
        puVar7 = DAT_08010e60;
        puVar6 = DAT_08010ba0;
        pbVar3 = DAT_08010b98;
        bVar14 = *DAT_08010b98;
        *DAT_08010ea8 = uVar20;
        *puVar4 = uVar19;
        *pbVar5 = bVar14;
        if (uVar20 < uVar19) {
          bVar14 = Ui_ChannelToRow();
          *pbVar3 = bVar14;
          *puVar7 = *puVar4;
          *DAT_08010b8c = *puVar6;
          Ui_DrawChannelListCompact();
          Ui_DrawCursorCompact();
          Ui_DrawHeader();
          iVar16 = Ui_LastActiveChannel();
          uVar19 = *puVar2;
          if (uVar19 == 1 << (iVar16 - 1U & 0xff)) {
            *DAT_08010b7c = uVar19 << 1;
          }
          else {
            *DAT_08010b7c = 1;
          }
        }
        else {
          bVar14 = Ui_RowToChannel((int)(char)bVar14);
          *pbVar3 = bVar14;
          *puVar7 = *puVar4;
          *DAT_08010b78 = *puVar6;
          Ui_DrawChannelListCompact();
          Ui_DrawCursorCompact();
          Ui_DrawHeader();
          uVar19 = Ui_FirstActiveChannel();
          uVar20 = *puVar2;
          if (uVar20 == 1 << (uVar19 & 0xff)) {
            *DAT_08010e5c = uVar20 >> 1;
          }
          else {
            *DAT_08010e5c = 0x800;
          }
        }
      }
    }
    else if (iVar16 == 0x403) {
      Ui_DrawMainScreen();
      local_30 = 0x38;
      local_2c = 0xe1;
      local_2e = 0xa5;
      local_2a = 0xf5;
      iVar16 = Ui_FirstSelectedChannel();
      Ui_DrawDetailGrid(&local_30,(int)*(char *)(DAT_08010eec + iVar16 * 0x28 + 0x231));
      *DAT_08010ed0 = 0;
    }
    else {
      WM_DefaultProc(param_1);
    }
  }
  return CONCAT26(local_2a,CONCAT24(local_2c,CONCAT22(local_2e,local_30)));
}

// ===== 08010af4 Ui_ShowBootScreen

void Ui_ShowBootScreen(void)

{
  undefined4 uVar1;
  
  Ui_ClearGradient();
  uVar1 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_08010f20,0);
  WM_CreateTimer(uVar1,0,100);
  WM_SetFocus(uVar1);
  return;
}

// ===== 08010b30 Ui_SampleBoardFlags

undefined4 Ui_SampleBoardFlags(void)

{
  undefined1 uVar1;
  undefined4 unaff_r7;
  
  Channels_SnapshotForUi();
  uVar1 = Ui_AnyBoardFlagSet();
  *DAT_08010f04 = uVar1;
  return unaff_r7;
}

// ===== 08010b42 Ui_OnKeyWake

undefined4 Ui_OnKeyWake(void)

{
  undefined4 unaff_r7;
  
  Buzzer_PlayMelody(1);
  *(undefined4 *)(DAT_08010f08 + 0x14) = 0;
  Backlight_IdleTimeout();
  *DAT_08010f24 = 1;
  *DAT_08010f28 = 1;
  return unaff_r7;
}

// ===== 08010ba4 Ui_MainWin_Callback

undefined8 Ui_MainWin_Callback(int *param_1)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort *puVar6;
  ushort *puVar7;
  int iVar8;
  undefined4 uVar9;
  uint uVar10;
  ushort local_28;
  ushort local_26;
  short local_24;
  short local_22;
  
  iVar8 = *param_1;
  if (iVar8 == 1) {
    Backlight_Default();
  }
  else if (iVar8 == 0xb) {
    Backlight_SetLevel(*(undefined1 *)(DAT_08010f2c + 1));
  }
  else if (iVar8 == 0xe) {
    uVar9 = WM_SelectWindow(param_1[1]);
    if (((undefined4 *)param_1[3])[1] != 0) {
      Ui_OnKeyWake(*(undefined4 *)param_1[3]);
    }
    WM_TimerRestartLocked(param_1[1],0x401);
    WM_SelectWindow(uVar9);
  }
  else if (iVar8 == 0xf) {
    WM_GetClientRect(&local_28);
    GUI_DrawWithColor(&local_28,0);
    puVar6 = DAT_08010f30;
    puVar6[2] = 0x2d;
    puVar6[3] = 0;
    *puVar6 = 0x78;
    puVar6[1] = 100;
  }
  else if (iVar8 == 0x15) {
    param_1[3] = 0x1802;
  }
  else if (iVar8 == 0x1e) {
    param_1[3] = 0;
  }
  else if (iVar8 != 0x2f) {
    if (iVar8 == 0x113) {
      WM_RestartTimer(param_1[3],1000);
      uVar9 = WM_SelectWindow(param_1[1]);
      puVar7 = DAT_08010f34;
      puVar6 = DAT_08010f30;
      uVar1 = *DAT_08010f34;
      uVar3 = DAT_08010f34[1];
      local_28 = *DAT_08010f30;
      local_26 = DAT_08010f30[1];
      local_24 = uVar1 + local_28;
      local_22 = local_26 + uVar3;
      GUI_DrawWithColor(&local_28,0);
      iVar8 = *(int *)(puVar6 + 2);
      if (iVar8 == 0x2d) {
        uVar3 = *puVar6;
        *puVar6 = uVar3 + 0x14;
        uVar4 = puVar6[1];
        puVar6[1] = uVar4 - 10;
        uVar10 = (uint)uVar1 + (uint)(ushort)(uVar3 + 0x14);
        if ((ushort)(uVar4 - 10) == 0) {
          if (uVar10 < 0xf0) {
            puVar6[2] = 0x87;
            puVar6[3] = 0;
          }
          else {
            puVar6[2] = 0xe1;
            puVar6[3] = 0;
          }
        }
        else if (0xef < uVar10) {
          puVar6[2] = 0x13b;
          puVar6[3] = 0;
        }
      }
      else if (iVar8 == 0x87) {
        uVar4 = *puVar6;
        *puVar6 = uVar4 + 0x14;
        uVar5 = puVar6[1];
        puVar6[1] = uVar5 + 10;
        uVar10 = (uint)(ushort)(uVar5 + 10) + (uint)uVar3;
        if ((uint)uVar1 + (uint)(ushort)(uVar4 + 0x14) < 0xf0) {
          if (0x13f < uVar10) {
            puVar6[2] = 0x2d;
            puVar6[3] = 0;
          }
        }
        else if (uVar10 < 0x140) {
          puVar6[2] = 0xe1;
          puVar6[3] = 0;
        }
        else {
          puVar6[2] = 0x13b;
          puVar6[3] = 0;
        }
      }
      else if (iVar8 == 0xe1) {
        uVar4 = *puVar6 - 0x14;
        *puVar6 = uVar4;
        uVar1 = puVar6[1];
        puVar6[1] = uVar1 + 10;
        if ((uint)(ushort)(uVar1 + 10) + (uint)uVar3 < 0x140) {
          if (uVar4 == 0) {
            puVar6[2] = 0x87;
            puVar6[3] = 0;
          }
        }
        else if (uVar4 == 0) {
          puVar6[2] = 0x2d;
          puVar6[3] = 0;
        }
        else {
          puVar6[2] = 0x13b;
          puVar6[3] = 0;
        }
      }
      else if (iVar8 == 0x13b) {
        uVar1 = *puVar6;
        *puVar6 = uVar1 - 0x14;
        uVar3 = puVar6[1] - 10;
        puVar6[1] = uVar3;
        if ((ushort)(uVar1 - 0x14) == 0) {
          if (uVar3 == 0) {
            puVar6[2] = 0x87;
            puVar6[3] = 0;
          }
          else {
            puVar6[2] = 0x2d;
            puVar6[3] = 0;
          }
        }
        else if (uVar3 == 0) {
          puVar6[2] = 0xe1;
          puVar6[3] = 0;
        }
      }
      GUI_SetColor(0xffffff);
      GUI_SetBkColor(0);
      GUI_SetFont(*DAT_08010ebc);
      GUI_DrawBitmap(puVar7,*puVar6,puVar6[1]);
      Channels_SnapshotForUi();
      WM_TimerRestartLocked(param_1[1],0x403);
      WM_SelectWindow(uVar9);
    }
    else if (iVar8 == 0x401) {
      *DAT_08010ecc = 1;
      Gui_ShowScreen(3,0);
    }
    else if (iVar8 == 0x403) {
      for (uVar10 = 0; uVar10 < (uint)*DAT_08010f38 << 3; uVar10 = uVar10 + 1 & 0xff) {
        iVar8 = DAT_08010eec + uVar10 * 0x28;
        cVar2 = *(char *)(iVar8 + 0x231);
        if (*(char *)(iVar8 + 0x5f1) != cVar2) {
          if (cVar2 != '\0') {
            *DAT_08010f00 = 1;
          }
          *(undefined4 *)(DAT_08010f08 + 0x14) = 0;
          Backlight_IdleTimeout();
          *DAT_08010ecc = 1;
          *DAT_08010f28 = 1;
          Gui_ShowScreen(3,0);
          break;
        }
      }
    }
    else {
      WM_DefaultProc(param_1);
    }
  }
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 08010e64 Ui_ShowMainWindow

void Ui_ShowMainWindow(void)

{
  undefined4 uVar1;
  
  Ui_ClearGradient();
  uVar1 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_08010f3c,0);
  WM_CreateTimer(uVar1,0,1000);
  WM_SetFocus(uVar1);
  return;
}

