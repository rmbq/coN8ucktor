/*
 * app/pc_link.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001845c Boot_ShowBootMessage

/* strings 1.00 from 0x08010370 */

undefined8
Boot_ShowBootMessage(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  ushort uVar2;
  byte *pbVar3;
  uint *puVar4;
  uint *puVar5;
  int *piVar6;
  undefined4 *puVar7;
  undefined1 uVar8;
  char cVar9;
  undefined2 uVar10;
  ushort uVar11;
  short sVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  undefined4 uVar19;
  int iVar20;
  undefined1 *puVar21;
  undefined1 *puVar22;
  uint uVar23;
  uint *puVar24;
  char *pcVar25;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  undefined4 local_28;
  
  iVar14 = DAT_00018d48;
  puVar22 = DAT_00018d44;
  puVar5 = DAT_00018d2c;
  puVar4 = DAT_00018d24;
  pbVar3 = DAT_00018d20;
  puVar24 = DAT_00018cf4;
  iVar20 = DAT_00018ac0;
  local_2c = (short)param_3;
  local_2a = (short)((uint)param_3 >> 0x10);
  local_30 = (short)param_2;
  local_2e = (short)((uint)param_2 >> 0x10);
  iVar13 = *param_1;
  if ((iVar13 == 1) || (iVar13 == 0xb)) goto LAB_00018a40;
  local_28 = param_4;
  if (iVar13 == 0xe) {
    uVar19 = Ui_frag_00018dba();
    if (((undefined4 *)param_1[3])[1] != 0) {
      Key_OnEvent(*(undefined4 *)param_1[3]);
    }
    WM_TimerRestartLocked(param_1[1],0x401);
LAB_00018a34:
    WM_SelectWindow(uVar19);
    goto LAB_00018a40;
  }
  if (iVar13 == 0xf) {
    Ui_frag_00018dc0();
    puVar7 = DAT_00018d50;
    piVar6 = DAT_00018d4c;
    local_2c = 0x29;
    Ui_frag_00018a66(*DAT_00018d4c,*(undefined4 *)(*DAT_00018d4c + 4));
    Ui_frag_00018dc0();
    local_30 = 0x29;
    Boot_ShowBootMessage_frag_00018a64();
    local_30 = 0x24;
    local_2c = 0x24;
    local_2e = 0x17;
    local_2a = 0x129;
    GUI_SetColor(*(undefined4 *)*piVar6);
    GUI_SetBkColor(*(undefined4 *)(*piVar6 + 4));
    GUI_ClearRect((int)local_30,(int)local_2e,(int)local_2c,(int)local_2a);
    Ui_frag_00018dc0();
    local_2a = local_2e + 0x1d;
    local_30 = 0x29;
    Ui_frag_00018a66(*piVar6,*(undefined4 *)(*piVar6 + 0x14));
    Ui_frag_00018dc0();
    local_30 = 0x29;
    local_2e = 0x104;
    Ui_frag_00018a66(*piVar6,*(undefined4 *)(*piVar6 + 0x10));
    Ui_frag_00018dc0();
    GUI_SetColor(*(undefined4 *)(*piVar6 + 0x18));
    GUI_SetBkColor(*(undefined4 *)(*piVar6 + 0x10));
    GUI_SetFont(*puVar7);
    if (*puVar4 == 0) {
      for (uVar18 = 0; iVar14 = SlaveUpdate_GetSlaveCount(), uVar18 < (uint)(iVar14 << 3);
          uVar18 = uVar18 + 1 & 0xff) {
        uVar10 = Boot_ShowBootMessage_frag_00018a6c(iVar14,DAT_00018abc);
        *(undefined2 *)(iVar20 + uVar18 * 2) = uVar10;
        *(undefined2 *)(puVar22 + uVar18 * 2 + 4) = 0xffff;
        *(undefined2 *)(puVar22 + uVar18 * 2 + 0x34) = 0;
      }
    }
    pcVar25 = DAT_00018ab4;
    if (*DAT_00018ab4 == '\0') {
      Ui_DrawMainScreen();
      *puVar4 = 1;
    }
    else {
      *DAT_00018d54 = 0;
      *DAT_00018d58 = 0;
      Ui_DrawMainScreenCompact();
      *pcVar25 = '\0';
    }
    iVar20 = Board_IsSingle();
    uVar19 = DAT_00018d5c;
    if (iVar20 == 0) {
      iVar20 = SlaveUpdate_GetSlaveCount();
      if (iVar20 == 1) {
        GUI_SetFont(*puVar7);
        GUI_SetColor(0xffffff);
        GUI_SetBkColor(0xff);
        Ui_frag_00018dc0();
        pcVar25 = s_This_is_N16_N24_Boot__00018e28;
LAB_00018634:
        local_30 = 0x2d;
        local_2c = local_2c + -5;
        local_2e = 0x82;
        local_2a = 0xbe;
        uVar15 = sprintf(uVar19,&DAT_00018e18,s_Error__00018e20,pcVar25);
        Ui_frag_00018a66(uVar15,0xff);
        GUI_DispStringInRectWrap(uVar19,&local_30,0xe,1);
      }
    }
    else if (*DAT_00018d60 != '\0') {
      GUI_SetFont(*puVar7);
      GUI_SetColor(0xffffff);
      GUI_SetBkColor(0xff);
      Ui_frag_00018dc0();
      pcVar25 = s_This_is_N8_Boot__00018e40;
      goto LAB_00018634;
    }
    puVar22 = DAT_00018d64;
LAB_00018978:
    *puVar22 = 0;
  }
  else {
    if (iVar13 == 0x15) {
      iVar16 = 0x1802;
    }
    else {
      iVar16 = 0;
      if (iVar13 != 0x1e) {
        if (iVar13 == 0x2f) {
          uVar19 = WM_GetDesktopWindow();
          WM_TimerRestartLocked(uVar19,0x401);
          goto LAB_00018a40;
        }
        if (iVar13 == 0x113) {
          WM_RestartTimer(param_1[3],500);
          local_28 = Ui_frag_00018dba();
          Channels_SnapshotForUi();
          uVar23 = *puVar5;
          bVar1 = *DAT_00018cf0;
          for (uVar18 = 0; uVar18 < (uint)bVar1 << 3; uVar18 = uVar18 + 1 & 0xff) {
            if (((int)((uVar23 >> uVar18) << 0x1f) < 0) &&
               (iVar13 = (short)uVar18 * 0x28 + iVar14,
               *(char *)(iVar13 + 0x231) != *(char *)(iVar13 + 0x5f1))) {
              *DAT_00018d68 = 1;
              break;
            }
          }
          puVar21 = DAT_00018d6c;
          for (uVar18 = 0; uVar18 < (uint)bVar1 << 3; uVar18 = uVar18 + 1 & 0xff) {
            if ((int)((uVar23 >> uVar18) << 0x1f) < 0) {
              iVar13 = (short)uVar18 * 0x28 + iVar14;
              if (*(char *)(iVar13 + 0x232) != *(char *)(iVar13 + 0x5f2)) {
                *(char *)(iVar13 + 0x5f2) = *(char *)(iVar13 + 0x232);
                *puVar21 = 1;
                break;
              }
            }
          }
          pcVar25 = DAT_00018d70;
          for (uVar18 = 0; iVar13 = Boot_frag_00018a44(), uVar18 < (uint)(iVar13 << 3);
              uVar18 = uVar18 + 1 & 0xff) {
            iVar13 = (short)uVar18 * 0x28 + iVar14;
            if (*(char *)(iVar13 + 0x231) != *(char *)(iVar13 + 0x5f1)) {
              *puVar22 = 1;
              cVar9 = *(char *)(iVar13 + 0x231);
              if (cVar9 == '\0') {
                if ((*pcVar25 == '\0') || (uVar23 = Ui_FirstSelectedChannel(), uVar18 != uVar23)) {
                  uVar8 = 0;
                }
                else {
                  uVar8 = 1;
                }
                puVar21 = DAT_00018d74;
              }
              else {
                if ((cVar9 == '\x04' || cVar9 == '\x06') ||
                   ((cVar9 == '\f' || cVar9 == '\x0e') || cVar9 == '\x10')) {
                  uVar23 = Ui_FirstSelectedChannel();
                  if (uVar18 == uVar23) {
                    *DAT_00018d78 = 1;
                  }
                  Buzzer_PlayMelody(9);
                  goto LAB_0001870c;
                }
                uVar8 = 1;
                puVar21 = DAT_00018d7c;
              }
              *puVar21 = uVar8;
            }
LAB_0001870c:
          }
          cVar9 = Ui_AnyBoardFlagSet();
          *pcVar25 = cVar9;
          Ui_ResetChannelFlags();
          Ui_RefreshChannelMasks();
          Job_UpdateRunFlags();
          Job_DispatchStarts();
          for (uVar18 = 0; iVar13 = Ui_FirstSelectedChannel(),
              (int)uVar18 < (int)(iVar13 - (uint)*pbVar3); uVar18 = uVar18 + 1 & 0xff) {
            iVar13 = iVar14 + (short)uVar18 * 0x28;
            cVar9 = *(char *)(iVar13 + 0x231);
            if ((*(char *)(iVar13 + 0x5f1) != cVar9 && *(char *)(iVar13 + 0x5f1) != '\0') &&
               ((cVar9 == '\x04' || cVar9 == '\x06' ||
                ((cVar9 == '\x0e' || cVar9 == '\f') || cVar9 == '\x10')))) {
              Ui_SelectChannel(uVar18);
            }
            *(undefined1 *)(iVar13 + 0x5f1) = *(undefined1 *)(iVar13 + 0x231);
          }
          iVar13 = Ui_FirstSelectedChannel();
          uVar18 = (iVar13 + 8) - (uint)*pbVar3;
          while( true ) {
            iVar16 = Boot_frag_00018a44();
            iVar13 = DAT_00018cec;
            uVar23 = uVar18 & 0xff;
            if ((uint)(iVar16 << 3) <= uVar23) break;
            iVar13 = iVar14 + (short)(ushort)(byte)uVar18 * 0x28;
            cVar9 = *(char *)(iVar13 + 0x231);
            if ((*(char *)(iVar13 + 0x5f1) != cVar9 && *(char *)(iVar13 + 0x5f1) != '\0') &&
               ((cVar9 == '\x04' || cVar9 == '\x06' ||
                ((cVar9 == '\x0e' || cVar9 == '\f') || cVar9 == '\x10')))) {
              Ui_SelectChannel2(uVar23);
            }
            *(undefined1 *)(iVar13 + 0x5f1) = *(undefined1 *)(iVar13 + 0x231);
            uVar18 = uVar23 + 1;
          }
          if (*(int *)(DAT_00018cec + 0x10) != 0) {
            *(int *)(DAT_00018cec + 0x10) = *(int *)(DAT_00018cec + 0x10) + -500;
          }
          for (uVar18 = 0; iVar17 = Boot_frag_00018a44(), iVar16 = DAT_00018abc,
              uVar18 < (uint)(iVar17 << 3); uVar18 = uVar18 + 1 & 0xff) {
            iVar17 = (short)uVar18 * 0x28 + iVar14;
            cVar9 = *(char *)(iVar17 + 0x231);
            if ((cVar9 == '\x03' || cVar9 == '\x05') ||
               ((cVar9 == '\v' || cVar9 == '\r') || cVar9 == '\x0f')) {
              if (*(uint *)(iVar17 + 0x24c) < 5) {
                Boot_ShowBootMessage_frag_00018a5a();
                Filter_Reset(puVar22 + uVar18 * 0x10 + 100);
              }
              else {
                sVar12 = *(short *)(iVar20 + uVar18 * 2) + 500;
                *(short *)(iVar20 + uVar18 * 2) = sVar12;
                if (*(short *)(iVar16 + uVar18 * 2) <= sVar12) {
                  *(undefined2 *)(iVar20 + uVar18 * 2) = 0;
                  Boot_ShowBootMessage_frag_00018a5a();
                  uVar11 = Filter_Get(puVar22 + uVar18 * 0x10 + 100);
                  if (uVar11 < 100) break;
                  uVar2 = *(ushort *)(DAT_00018d40 + uVar18 * 2);
                  iVar16 = DAT_00018ac4 + (short)uVar18 * 0x2a8;
                  *(ushort *)(iVar16 + (uint)uVar2 * 2) = uVar11;
                  if (uVar11 < *(ushort *)(puVar22 + uVar18 * 2 + 4)) {
                    *(ushort *)(puVar22 + uVar18 * 2 + 4) = uVar11;
                  }
                  if (*(ushort *)(puVar22 + uVar18 * 2 + 0x34) < uVar11) {
                    *(ushort *)(puVar22 + uVar18 * 2 + 0x34) = uVar11;
                  }
                  uVar2 = uVar2 + 1;
                  *(ushort *)(DAT_00018d40 + uVar18 * 2) = uVar2;
                  if (0x153 < uVar2) {
                    uVar23 = 0;
                    do {
                      *(undefined2 *)(iVar16 + uVar23 * 2) = *(undefined2 *)(iVar16 + uVar23 * 4);
                      uVar23 = uVar23 + 1;
                    } while (uVar23 < 0xaa);
                    *(undefined2 *)(DAT_00018d40 + uVar18 * 2) = 0xaa;
                    *(short *)(DAT_00018abc + uVar18 * 2) =
                         *(short *)(DAT_00018abc + uVar18 * 2) << 1;
                  }
                }
              }
            }
          }
          *(int *)(iVar13 + 0x14) = *(int *)(iVar13 + 0x14) + 500;
          Backlight_IdleTimeout(iVar13);
          if (*DAT_00018d80 != '\0') {
            Ui_frag_00018db0();
          }
          uVar19 = local_28;
          goto LAB_00018a34;
        }
        if (iVar13 == 0x401) {
          uVar23 = *DAT_00018d2c;
          uVar18 = *DAT_00018cf4;
          if (uVar23 != uVar18) {
            *DAT_00018d84 = 1;
            *DAT_00018d88 = 1;
            *DAT_00018d8c = 1;
            *puVar4 = uVar23;
            *puVar5 = uVar18;
            bVar1 = *pbVar3;
            *DAT_00018d1c = bVar1;
            if (uVar23 < uVar18) {
              uVar19 = Ui_ChannelToRow();
              *pbVar3 = (byte)uVar19;
              Boot_ShowBootMessage_frag_00018a4a(uVar19,DAT_00018d0c);
              Ui_DrawCursorCompact();
              Ui_DrawHeader();
              iVar20 = Ui_LastActiveChannel();
              uVar23 = *puVar24;
              if (uVar23 != 1 << (iVar20 - 1U & 0xff)) {
                *DAT_00018cfc = 1;
                goto LAB_00018a40;
              }
              uVar23 = uVar23 << 1;
              puVar24 = DAT_00018cfc;
            }
            else {
              uVar19 = Ui_RowToChannel((int)(char)bVar1);
              *pbVar3 = (byte)uVar19;
              Boot_ShowBootMessage_frag_00018a4a(uVar19,DAT_00018cf8);
              Ui_DrawCursorCompact();
              Ui_DrawHeader();
              uVar18 = Ui_FirstActiveChannel();
              uVar23 = *puVar24;
              puVar24 = DAT_00018d10;
              if (uVar23 == 1 << (uVar18 & 0xff)) {
                uVar23 = uVar23 >> 1;
              }
              else {
                uVar23 = 0x800;
              }
            }
            *puVar24 = uVar23;
          }
          goto LAB_00018a40;
        }
        if (iVar13 != 0x403) {
          WM_DefaultProc(param_1);
          goto LAB_00018a40;
        }
        Ui_DrawMainScreen();
        local_30 = 0x38;
        local_2c = 0xe1;
        local_2e = 0xa5;
        local_2a = 0xf5;
        sVar12 = Ui_FirstSelectedChannel();
        Ui_DrawDetailGrid(&local_30,(int)*(char *)(sVar12 * 0x28 + iVar14 + 0x231));
        puVar22 = DAT_00018d54;
        goto LAB_00018978;
      }
    }
    param_1[3] = iVar16;
  }
LAB_00018a40:
  return CONCAT26(local_2a,CONCAT24(local_2c,CONCAT22(local_2e,local_30)));
}

// ===== 00018a44 Boot_frag_00018a44

/* compiler fragment; callers: Boot_ShowBootMessage,Job_DispatchStarts */

undefined1 Boot_frag_00018a44(void)

{
  return *DAT_00018cf0;
}

// ===== 00018a4a Boot_ShowBootMessage_frag_00018a4a

/* compiler fragment; callers: Boot_ShowBootMessage */

void Boot_ShowBootMessage_frag_00018a4a(undefined4 param_1,undefined4 *param_2)

{
  undefined4 *unaff_r6;
  undefined4 *unaff_r10;
  undefined4 *unaff_r11;
  
  *unaff_r11 = *unaff_r6;
  *param_2 = *unaff_r10;
  Ui_DrawChannelListCompact();
  return;
}

// ===== 00018a5a Boot_ShowBootMessage_frag_00018a5a

/* compiler fragment; callers: Boot_ShowBootMessage */

void Boot_ShowBootMessage_frag_00018a5a(undefined2 *param_1)

{
  int unaff_r7;
  
  Filter_Update(unaff_r7 + 100,*param_1);
  return;
}

// ===== 00018a64 Boot_ShowBootMessage_frag_00018a64

/* compiler fragment; callers: Boot_ShowBootMessage */

void Boot_ShowBootMessage_frag_00018a64(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 00018a6c Boot_ShowBootMessage_frag_00018a6c

/* compiler fragment; callers: Boot_ShowBootMessage */

void Boot_ShowBootMessage_frag_00018a6c(undefined4 param_1,int param_2)

{
  int unaff_r4;
  
  *(undefined2 *)(param_2 + unaff_r4 * 2) = 500;
  *(undefined2 *)(DAT_00018d40 + unaff_r4 * 2) = 0;
  return;
}

// ===== 000198b6 PcCmd_GetChannel

/* exact 1.00 from 0x08011a8a */

undefined4 PcCmd_GetChannel(undefined1 *param_1,int param_2)

{
  int iVar1;
  char cVar2;
  
  iVar1 = DAT_00019ea0 + param_2 * 0x28;
  cVar2 = *(char *)(iVar1 + 1);
  if (cVar2 == '\r') {
    cVar2 = '\t';
  }
  else if (cVar2 == '\x0e') {
    cVar2 = '\n';
  }
  else if (cVar2 == '\x0f') {
    cVar2 = '\x03';
  }
  else if (cVar2 == '\x10') {
    cVar2 = '\x04';
  }
  *param_1 = 0xdf;
  param_1[1] = (char)param_2;
  param_1[2] = cVar2;
  param_1[3] = *(undefined1 *)(iVar1 + 2);
  param_1[4] = *(undefined1 *)(iVar1 + 3);
  param_1[5] = *(undefined1 *)(iVar1 + 4);
  param_1[6] = *(undefined1 *)(iVar1 + 5);
  param_1[7] = *(undefined1 *)(iVar1 + 6);
  param_1[8] = (char)*(undefined2 *)(iVar1 + 8);
  param_1[9] = (char)((ushort)*(undefined2 *)(iVar1 + 8) >> 8);
  param_1[10] = (char)*(undefined2 *)(iVar1 + 0xc);
  param_1[0xb] = (char)((ushort)*(undefined2 *)(iVar1 + 0xc) >> 8);
  param_1[0xc] = (char)*(undefined2 *)(iVar1 + 0xe);
  param_1[0xd] = (char)((ushort)*(undefined2 *)(iVar1 + 0xe) >> 8);
  param_1[0xe] = (char)*(undefined2 *)(iVar1 + 0x10);
  param_1[0xf] = (char)((ushort)*(undefined2 *)(iVar1 + 0x10) >> 8);
  param_1[0x10] = (char)*(undefined2 *)(iVar1 + 0x16);
  param_1[0x11] = (char)((ushort)*(undefined2 *)(iVar1 + 0x16) >> 8);
  param_1[0x12] = (char)*(undefined4 *)(iVar1 + 0x18);
  param_1[0x13] = (char)((uint)*(undefined4 *)(iVar1 + 0x18) >> 8);
  param_1[0x14] = (char)((uint)*(undefined4 *)(iVar1 + 0x18) >> 0x10);
  param_1[0x15] = (char)((uint)*(undefined4 *)(iVar1 + 0x18) >> 0x18);
  param_1[0x16] = (char)*(undefined4 *)(iVar1 + 0x1c);
  param_1[0x17] = (char)((uint)*(undefined4 *)(iVar1 + 0x1c) >> 8);
  param_1[0x18] = (char)((uint)*(undefined4 *)(iVar1 + 0x1c) >> 0x10);
  param_1[0x19] = (char)((uint)*(undefined4 *)(iVar1 + 0x1c) >> 0x18);
  param_1[0x1a] = *(undefined1 *)(iVar1 + 0x21);
  param_1[0x1b] = *(undefined1 *)(iVar1 + 0x22);
  param_1[0x1c] = (char)*(undefined2 *)(iVar1 + 0x24);
  param_1[0x1d] = (char)((ushort)*(undefined2 *)(iVar1 + 0x24) >> 8);
  param_1[0x1e] = (char)*(undefined2 *)(iVar1 + 0x26);
  param_1[0x1f] = (char)((ushort)*(undefined2 *)(iVar1 + 0x26) >> 8);
  return 0x20;
}

// ===== 0001a2aa Boot_CheckMagic

uint Boot_CheckMagic(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  uVar2 = 0;
  do {
    if (param_1 == *(ushort *)(DAT_0001a6d0 + uVar2 * 2)) {
      uVar1 = uVar1 + 1;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 6);
  return ~-(uint)(uVar1 < 3) >> 0x1f;
}

// ===== 0001a318 PcCmd_TestLink

/* fuzzy 0.97 from 0x08012652 */

undefined4 PcCmd_TestLink(undefined1 *param_1)

{
  *param_1 = 1;
  param_1[1] = 1;
  param_1[2] = 0x4e;
  param_1[3] = 0x58;
  param_1[4] = 0x48;
  param_1[5] = 0x4f;
  param_1[6] = 0x53;
  param_1[7] = 0x54;
  param_1[8] = 0x50;
  param_1[9] = 0;
  return 10;
}

// ===== 0001a342 PcCmd_QueryDevice

/* fuzzy 0.96 from 0x0801267a */

undefined4 PcCmd_QueryDevice(undefined1 *param_1)

{
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = Board_frag_0001a284();
  *param_1 = 0xe1;
  param_1[1] = 0x4e;
  param_1[2] = 0x58;
  param_1[3] = 0x48;
  param_1[4] = 0x4f;
  param_1[5] = 0x53;
  param_1[6] = 0x54;
  param_1[7] = 0x50;
  param_1[8] = 0;
  param_1[9] = *(undefined1 *)(iVar1 + 0xc);
  param_1[10] = *(undefined1 *)(iVar1 + 0xd);
  param_1[0xb] = *(undefined1 *)(iVar1 + 0xe);
  param_1[0xc] = *(undefined1 *)(iVar1 + 0xf);
  param_1[0xd] = *(undefined1 *)(iVar1 + 0x10);
  param_1[0xe] = *(undefined1 *)(iVar1 + 0x11);
  param_1[0xf] = *(undefined1 *)(iVar1 + 0x12);
  param_1[0x10] = *(undefined1 *)(iVar1 + 0x13);
  param_1[0x11] = 2;
  param_1[0x12] = 2;
  param_1[0x13] = 0;
  param_1[0x14] = 4;
  param_1[0x15] = 0x4e;
  param_1[0x16] = 0x58;
  param_1[0x17] = 0x48;
  param_1[0x18] = 0x4f;
  param_1[0x19] = 0x53;
  param_1[0x1a] = 0x54;
  param_1[0x1b] = 0x50;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  param_1[0x1e] = 0;
  iVar1 = DAT_0001a6d8;
  if (*(short *)(DAT_0001a6d8 + 10) == -0x55ab) {
    uVar2 = 0;
  }
  else {
    uVar2 = 0xff;
  }
  param_1[0x1f] = uVar2;
  param_1[0x20] = 0;
  param_1[0x21] = *(undefined1 *)(iVar1 + 4);
  param_1[0x22] = *(undefined1 *)(iVar1 + 5);
  param_1[0x23] = *(undefined1 *)(iVar1 + 6);
  param_1[0x24] = *(undefined1 *)(iVar1 + 7);
  param_1[0x25] = *(undefined1 *)(iVar1 + 8);
  param_1[0x26] = *(undefined1 *)(iVar1 + 9);
  return 0x27;
}

// ===== 0001a3f8 PcCmd_SetFactory

/* fuzzy 0.96 from 0x08012730 */

undefined8 PcCmd_SetFactory(undefined1 *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 *puVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  int iVar4;
  
  *param_1 = 0xef;
  puVar1 = DAT_0001a6d8;
  DAT_0001a6d8[1] = (ushort)*(byte *)(param_2 + 1);
  puVar1[1] = (ushort)*(byte *)(param_2 + 2) << 8;
  uVar3 = Settings_Crc();
  *puVar1 = uVar3;
  PcCmd_frag_0002301e();
  iVar4 = Settings_ErasePageIfNeeded();
  if (iVar4 == 0) {
    uVar2 = 0xff;
  }
  else {
    uVar2 = 0;
  }
  param_1[1] = uVar2;
  return CONCAT44(param_4,2);
}

// ===== 0001a428 PcCmd_SetSerial

/* fuzzy 0.98 from 0x08012764 */

undefined8 PcCmd_SetSerial(undefined1 *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 *puVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  int iVar4;
  
  puVar1 = DAT_0001a6d8;
  DAT_0001a6d8[1] = 0;
  *(undefined1 *)(puVar1 + 2) = *(undefined1 *)(param_2 + 1);
  *(undefined1 *)((int)puVar1 + 5) = *(undefined1 *)(param_2 + 2);
  *(undefined1 *)(puVar1 + 3) = *(undefined1 *)(param_2 + 3);
  *(undefined1 *)((int)puVar1 + 7) = *(undefined1 *)(param_2 + 4);
  *(undefined1 *)(puVar1 + 4) = *(undefined1 *)(param_2 + 5);
  *(undefined1 *)((int)puVar1 + 9) = *(undefined1 *)(param_2 + 6);
  puVar1[5] = 0xaa55;
  uVar3 = Settings_Crc();
  *puVar1 = uVar3;
  PcCmd_frag_0002301e();
  iVar4 = Settings_ErasePageIfNeeded();
  if (iVar4 == 0) {
    uVar2 = 0xff;
  }
  else {
    uVar2 = 0;
  }
  param_1[1] = uVar2;
  *param_1 = 0xad;
  return CONCAT44(param_4,2);
}

// ===== 0001a470 PcCmd_Rename

/* fuzzy 0.84 from 0x080127b0 */

undefined4 PcCmd_Rename(undefined1 *param_1,int param_2)

{
  uint uVar1;
  undefined1 local_18 [16];
  
  uVar1 = 0;
  local_18[8] = 0;
  do {
    local_18[uVar1] = *(undefined1 *)(param_2 + uVar1 + 1);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 9);
  Device_Rename(local_18);
  *param_1 = 0xc1;
  param_1[1] = 0;
  return 2;
}

// ===== 0001a4a0 PcCmd_SetOption

/* fuzzy 0.83 from 0x080127e2 */

undefined4 PcCmd_SetOption(undefined1 *param_1,int param_2,int param_3)

{
  ushort uVar1;
  
  if (*(char *)(param_2 + 1) != 'Z') {
    return 0;
  }
  if (param_3 == 3) {
    uVar1 = (ushort)*(byte *)(param_2 + 2);
  }
  else {
    if (param_3 != 5) goto LAB_0001a4cc;
    uVar1 = *(ushort *)(param_2 + 2);
    *(undefined1 *)(DAT_0001a6dc + 8) = *(undefined1 *)(param_2 + 4);
  }
  Option_Set(uVar1);
LAB_0001a4cc:
  *param_1 = 0xc3;
  param_1[1] = 0;
  return 2;
}

// ===== 0001a4d8 PcCmd_GetUID

/* cmd 0xC8 */

undefined4 PcCmd_GetUID(void)

{
  return 0;
}

// ===== 0001a4dc PcCmd_AppUpdate

/* exact 1.00 from 0x08012882 */

undefined4 PcCmd_AppUpdate(undefined1 *param_1,int param_2)

{
  if (*(char *)(param_2 + 1) == -0x54) {
    *param_1 = 0xf1;
    param_1[1] = 0;
    return 2;
  }
  return 0;
}

// ===== 0001a4ea PcCmd_RebootToApp

/* exact 1.00 from 0x080128b6 */

undefined4 PcCmd_RebootToApp(undefined1 *param_1,int param_2)

{
  if (*(char *)(param_2 + 1) == -0x36) {
    *param_1 = 0xfd;
    param_1[1] = 0;
    return 2;
  }
  return 0;
}

// ===== 0001a500 PcUart_frag_0001a500

/* compiler fragment; callers: PcLink_HandleFrame,PcUart_Poll */

undefined4 PcUart_frag_0001a500(int param_1)

{
  undefined4 unaff_r7;
  
  if (*(char *)(param_1 + 1) != 'Z') {
    return unaff_r7;
  }
  vTaskDelay(100);
  vTaskDelay(100);
  Board_frag_0001a298(0x5678);
  DataSynchronizationBarrier(0xf);
  *DAT_0001a6c8 = *DAT_0001a6c8 & 0x700 | DAT_0001a6cc;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0001a50c PcCmd_AppUpdateReset

undefined4 PcCmd_AppUpdateReset(int param_1)

{
  undefined4 unaff_r7;
  
  if (*(char *)(param_1 + 1) != -0x54) {
    return unaff_r7;
  }
  *DAT_0001a6e0 = 1;
  vTaskDelay(500);
  Board_frag_0001a298(0x1234);
  DataSynchronizationBarrier(0xf);
  *DAT_0001a6c8 = *DAT_0001a6c8 & 0x700 | DAT_0001a6cc;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0001a52a PcUart_frag_0001a52a

/* compiler fragment; callers: PcLink_HandleFrame,PcUart_Poll */

undefined4 PcUart_frag_0001a52a(int param_1)

{
  undefined4 unaff_r7;
  
  if (*(char *)(param_1 + 1) != -0x54) {
    return unaff_r7;
  }
  vTaskDelay(100);
  vTaskDelay(100);
  Board_frag_0001a298(0x5678);
  DataSynchronizationBarrier(0xf);
  *DAT_0001a6c8 = *DAT_0001a6c8 & 0x700 | DAT_0001a6cc;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0001a622 PcUart_Poll

/* PC commands on the 128-byte UART ring */

undefined8 PcUart_Poll(void)

{
  char cVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined1 uVar5;
  char *pcVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 in_r3;
  
  pcVar6 = DAT_0001a6e8;
  iVar7 = (int)*DAT_0001a6e8;
  if (iVar7 == 4) {
LAB_0001a658:
    return CONCAT44(iVar7,pcVar6);
  }
  if (*DAT_0001a6e8 == '\0') {
    uVar8 = 1;
  }
  else {
    iVar7 = 1;
    if (*DAT_0001a6e8 != '\x01') {
      iVar7 = (int)*DAT_0001a6e8;
    }
    if (*DAT_0001a6e8 != '\x01' && iVar7 != 2) {
      pcVar6 = (char *)(int)*DAT_0001a6e8;
      if (pcVar6 == (char *)0x3) {
        iVar7 = PcUart_ReadRing();
        puVar3 = DAT_0001a6e4;
        puVar2 = DAT_0001a6c4;
        uVar8 = 0;
        if (iVar7 != 0) {
          cVar1 = DAT_0001a6c4[3];
          cVar4 = '\0';
          if (cVar1 == '\0') {
            cVar4 = PcCmd_TestLink(DAT_0001a6e4 + 3);
          }
          else if (cVar1 == -0x54) {
            cVar4 = PcCmd_SetSerial(DAT_0001a6e4 + 3,DAT_0001a6c4 + 3);
          }
          else if (cVar1 == -0x40) {
            cVar4 = PcCmd_Rename(DAT_0001a6e4 + 3,DAT_0001a6c4 + 3);
          }
          else if (cVar1 == -0x3e) {
            cVar4 = PcCmd_SetOption(DAT_0001a6e4 + 3,DAT_0001a6c4 + 3,DAT_0001a6c4[2]);
          }
          else if (cVar1 == -0x20) {
            cVar4 = PcCmd_QueryDevice(DAT_0001a6e4 + 3);
          }
          else if (cVar1 == -0x12) {
            cVar4 = PcCmd_SetFactory(DAT_0001a6e4 + 3,DAT_0001a6c4 + 3);
          }
          else if (cVar1 == -0x10) {
            cVar4 = PcCmd_AppUpdate(DAT_0001a6e4 + 3,DAT_0001a6c4 + 3);
          }
          else if (cVar1 == -4) {
            cVar4 = PcCmd_RebootToApp(DAT_0001a6e4 + 3,DAT_0001a6c4 + 3);
          }
          else if (cVar1 == -2) {
            DAT_0001a6e4[3] = 0xff;
            cVar4 = GuiRemote_Query1(puVar2[4],puVar3 + 4);
            cVar4 = cVar4 + '\x01';
          }
          if (cVar4 != '\0') {
            puVar3[2] = cVar4;
            puVar3[1] = *puVar2;
            *puVar3 = puVar2[1];
            uVar5 = Link_EncodeFrame(puVar2,puVar3,puVar3 + 0x104);
            PcUart_DmaSend(puVar3 + 0x104,uVar5);
          }
          if (cVar1 == -0x3e) {
            PcUart_frag_0001a500(puVar2 + 3);
          }
          else if (cVar1 == -0x10) {
            PcCmd_AppUpdateReset(puVar2 + 3);
          }
          else if (cVar1 == -4) {
            PcUart_frag_0001a52a(puVar2 + 3);
          }
          uVar8 = 1;
        }
        return CONCAT44(in_r3,uVar8);
      }
      goto LAB_0001a658;
    }
    uVar8 = 3;
  }
  *DAT_0001a6e8 = (char)uVar8;
  return CONCAT44(uVar8,pcVar6);
}

// ===== 0001a660 Device_GetInfo

void Device_GetInfo(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = Board_frag_0001a284();
  *param_1 = &DAT_0001a6b8;
  *(undefined1 *)(param_1 + 3) = *(undefined1 *)(iVar1 + 0xc);
  *(undefined1 *)((int)param_1 + 0xd) = *(undefined1 *)(iVar1 + 0xd);
  *(undefined1 *)((int)param_1 + 0xe) = *(undefined1 *)(iVar1 + 0xe);
  *(undefined1 *)((int)param_1 + 0xf) = *(undefined1 *)(iVar1 + 0xf);
  *(undefined1 *)(param_1 + 4) = 2;
  *(undefined1 *)((int)param_1 + 0x11) = 2;
  *(undefined1 *)((int)param_1 + 0x12) = 0;
  *(undefined1 *)((int)param_1 + 0x13) = 4;
  *(undefined1 *)(param_1 + 5) = *(undefined1 *)(iVar1 + 0x10);
  *(undefined1 *)((int)param_1 + 0x15) = *(undefined1 *)(iVar1 + 0x11);
  *(undefined1 *)((int)param_1 + 0x16) = *(undefined1 *)(iVar1 + 0x12);
  *(undefined1 *)((int)param_1 + 0x17) = *(undefined1 *)(iVar1 + 0x13);
  return;
}

// ===== 0001a69c Device_GetSerial

/* callgraph 0.97 from 0x0801291e */

void Device_GetSerial(undefined1 *param_1)

{
  int iVar1;
  
  iVar1 = DAT_0001a6d8;
  if (param_1 != (undefined1 *)0x0) {
    *param_1 = *(undefined1 *)(DAT_0001a6d8 + 4);
    param_1[1] = *(undefined1 *)(iVar1 + 5);
    param_1[2] = *(undefined1 *)(iVar1 + 6);
    param_1[3] = *(undefined1 *)(iVar1 + 7);
    *(undefined2 *)(param_1 + 4) = 0;
    *(undefined2 *)(param_1 + 6) = 0;
  }
  return;
}

// ===== 00021f44 Link_PutByte

/* exact 1.00 from 0x0801ae26 */

undefined1 * Link_PutByte(undefined4 param_1,int param_2,undefined1 *param_3)

{
  undefined1 *puVar1;
  
  *param_3 = (char)param_2;
  puVar1 = param_3 + 1;
  if (param_2 == 0xaa) {
    puVar1 = param_3 + 2;
    param_3[1] = 0xaa;
  }
  return puVar1;
}

// ===== 00021f56 Link_EncodeFrame

/* fuzzy 0.99 from 0x0801ae38 */

int Link_EncodeFrame(undefined4 param_1,char *param_2,undefined1 *param_3)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  byte bVar4;
  char cVar5;
  
  bVar4 = param_2[1] & 0xfU | *param_2 << 4;
  *param_3 = 0xaa;
  uVar1 = Link_PutByte(param_1,bVar4,param_3 + 1);
  uVar1 = Link_PutByte(param_1,param_2[2],uVar1);
  cVar5 = param_2[2] + bVar4;
  for (uVar3 = 0; uVar3 < (byte)param_2[2]; uVar3 = uVar3 + 1) {
    cVar5 = param_2[uVar3 + 3] + cVar5;
    uVar1 = Link_PutByte(param_1,param_2[uVar3 + 3],uVar1);
  }
  iVar2 = Link_PutByte(param_1,cVar5,uVar1);
  return iVar2 - (int)param_3;
}

// ===== 00021fb8 Link_ParseByte

/* fuzzy 0.90 from 0x0801aea4 */

undefined1 * Link_ParseByte(undefined1 *param_1,uint param_2)

{
  char cVar1;
  undefined1 *puVar2;
  undefined1 uVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  
  puVar6 = (uint *)(param_1 + 0x104);
  if (param_2 == 0xaa) {
    iVar5 = (byte)param_1[0x10a] + 1;
    param_1[0x10a] = (char)iVar5;
    if (iVar5 * -0x80000000 < 0) {
      return (undefined1 *)0x0;
    }
  }
  else {
    if ((int)((uint)(byte)param_1[0x10a] << 0x1f) < 0) {
      param_1[0x103] = 1;
    }
    param_1[0x10a] = 0;
  }
  cVar1 = (char)param_2;
  switch(param_1[0x103]) {
  case 0:
    goto switchD_00021fea_caseD_0;
  case 1:
    uVar4 = param_2 & 0xf;
    if ((uVar4 == (byte)param_1[0x109]) || (uVar4 == 0)) {
      param_1[0x103] = 2;
      param_1[1] = (char)uVar4;
      *param_1 = (char)(param_2 >> 4);
      param_1[0x108] = cVar1;
      goto switchD_00021fea_caseD_0;
    }
    break;
  case 2:
    *puVar6 = 0;
    param_1[2] = cVar1;
    param_1[0x108] = cVar1 + param_1[0x108];
    uVar3 = 3;
    goto LAB_00022044;
  case 3:
    param_1[*puVar6 + 3] = cVar1;
    param_1[0x108] = cVar1 + param_1[0x108];
    uVar4 = *puVar6;
    *puVar6 = uVar4 + 1;
    if (uVar4 + 1 < (uint)(byte)param_1[2]) goto switchD_00021fea_caseD_0;
    uVar3 = 4;
LAB_00022044:
    param_1[0x103] = uVar3;
    goto switchD_00021fea_caseD_0;
  case 4:
    if (param_2 == (byte)param_1[0x108]) {
      uVar3 = 5;
      goto LAB_00022044;
    }
  }
  param_1[0x103] = 0;
switchD_00021fea_caseD_0:
  puVar2 = (undefined1 *)0x0;
  if (param_1[0x103] == '\x05') {
    param_1[0x103] = 0;
    puVar2 = param_1;
  }
  return puVar2;
}

// ===== 000220b2 PcUart_RxIrq

/* byte into 128-byte ring */

undefined4 PcUart_RxIrq(void)

{
  byte bVar1;
  byte *pbVar2;
  undefined1 uVar3;
  undefined4 in_r3;
  
  pbVar2 = DAT_00022298;
  bVar1 = *DAT_00022298;
  *DAT_00022298 = bVar1 + 1;
  uVar3 = USART_RecData(DAT_0002229c);
  *(undefined1 *)(DAT_000222a0 + (uint)bVar1) = uVar3;
  if (0x7f < *pbVar2) {
    *pbVar2 = 0;
  }
  return in_r3;
}

// ===== 000220d2 PcUart_ErrIrq

/* WARNING: Removing unreachable block (ram,0x00026ad8) */
/* WARNING: Removing unreachable block (ram,0x00026ade) */
/* WARNING: Removing unreachable block (ram,0x00026af8) */
/* WARNING: Removing unreachable block (ram,0x00026aa4) */
/* WARNING: Removing unreachable block (ram,0x00026aa0) */
/* WARNING: Removing unreachable block (ram,0x00026ae8) */
/* WARNING: Removing unreachable block (ram,0x00026ae0) */

int PcUart_ErrIrq(void)

{
  int iVar1;
  int iVar2;
  char cVar3;
  
  iVar1 = DAT_0002229c;
  iVar2 = SlaveUart_frag_000222dc();
  if (iVar2 == 1) {
    iVar2 = SlaveUart_frag_000222d4();
  }
  iVar2 = SlaveUart_frag_000222de(iVar2,1);
  if (iVar2 == 1) {
    iVar2 = USART_ClearStatus(1,1);
  }
  iVar2 = SlaveUart_frag_000222de(iVar2,8);
  if (iVar2 != 1) {
    return iVar2;
  }
  cVar3 = '\x01';
  lit_00026c0c();
  if (cVar3 == '\0') {
    cVar3 = iVar1 == DAT_00026c98;
  }
  if (cVar3 == '\0') {
    lit_00026c14();
    if (cVar3 == '\0') {
      cVar3 = iVar1 == DAT_00026fd0;
    }
    if (cVar3 == '\0') {
      return 4;
    }
  }
  *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) | 0x80000;
  return 0;
}

// ===== 00022100 PcUart_Init

void PcUart_Init(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 extraout_r1;
  undefined8 uVar3;
  undefined1 auStack_40 [4];
  undefined4 local_3c;
  
  uVar3 = PWC_Fcg1PeriphClockCmd(0x1000000,1);
  uVar1 = PcUart_Init_frag_00022454((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0x20,0);
  PcUart_frag_00022458(uVar1,0x4000,0x21,0);
  Uart_ConfigCommon();
  iVar2 = Uart_ConfigCommon_frag1();
  if (iVar2 == 0) {
    uVar1 = PcUart_frag_0002244a();
    uVar1 = Uart_ConfigCommon_frag2(uVar1,0,1);
    Uart_ConfigCommon_frag2(uVar1,1,1);
    PcUart_frag_0002245e();
    uVar1 = DAT_000222a4;
    PcUart_frag_00022466(0x117);
    PcUart_frag_000223fa();
    NVIC_ClearPendingIRQ_frag();
    NVIC_EnableIRQ_frag();
    PcUart_frag_00022466(0x116);
    NVIC_SetPriority_frag();
    NVIC_ClearPendingIRQ_frag();
    NVIC_EnableIRQ_frag();
    PcUart_frag_0002245e();
    nop_00022402();
    local_3c = DAT_000222b0;
    nop_0002241c(DAT_000222b4,extraout_r1,0);
    PWC_Fcg0PeriphClockCmd(0x4000);
    DMA_fn_26ffc(uVar1,1);
    DMA_InitChannel(uVar1,2,auStack_40);
    DMA_SetSrcAddress(uVar1,2,0);
    DMA_ChannelCmd(uVar1,2,2);
    PcUart_frag_00022470();
    DMA_SetTransferCnt(uVar1,2,0x118);
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 000221dc PcUart_DmaSend

void PcUart_DmaSend(undefined4 param_1,int param_2)

{
  uint *puVar1;
  undefined4 *puVar2;
  uint *puVar3;
  
  puVar1 = DAT_000222b8;
  *DAT_000222b8 = *DAT_000222b8 & 0xfffffff7;
  puVar2 = DAT_000222bc;
  *DAT_000222bc = param_1;
  puVar2[2] = puVar2[2] & 0xffff | param_2 << 0x10;
  puVar3 = DAT_000222c0;
  DAT_000222c0[1] = DAT_000222c0[1] | 4;
  *puVar3 = *puVar3 | 4;
  *puVar1 = *puVar1 | 8;
  return;
}

// ===== 00022206 PcUart_ReadRing

undefined8 PcUart_ReadRing(void)

{
  undefined1 *puVar1;
  byte bVar2;
  byte *pbVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 in_r3;
  undefined4 uVar7;
  uint uVar8;
  
  uVar5 = DAT_000222c4;
  iVar4 = DAT_000222a0;
  pbVar3 = DAT_00022298;
  bVar2 = *DAT_00022298;
  uVar8 = (uint)DAT_00022298[1];
  uVar7 = 0;
  do {
    if (uVar8 == bVar2) goto LAB_00022236;
    puVar1 = (undefined1 *)(iVar4 + uVar8);
    uVar8 = uVar8 + 1;
    if (0x7f < uVar8) {
      uVar8 = 0;
    }
    iVar6 = Link_ParseByte(uVar5,*puVar1);
  } while (iVar6 == 0);
  uVar7 = 1;
LAB_00022236:
  pbVar3[1] = (byte)uVar8;
  return CONCAT44(in_r3,uVar7);
}

// ===== 000223fa PcUart_frag_000223fa

/* compiler fragment; callers: PcUart_Init,SlaveUart_Init */

void PcUart_frag_000223fa(void)

{
  uint uVar1;
  undefined4 in_stack_00000000;
  
  uVar1 = (uint)in_stack_00000000._2_2_;
  if ((int)uVar1 < 0) {
    *(undefined1 *)((uVar1 & 0xf) + DAT_00022294 + -4) = 0;
    return;
  }
  *(undefined1 *)(DAT_00022290 + uVar1) = 0;
  return;
}

// ===== 00022402 nop_00022402

/* compiler fragment; callers: PcUart_Init,SlaveUart_Init */

void nop_00022402(void)

{
  return;
}

// ===== 0002244a PcUart_frag_0002244a

/* WARNING: Removing unreachable block (ram,0x00026bfa) */
/* compiler fragment; callers: PcUart_Init,SlaveUart_Init */

undefined4 PcUart_frag_0002244a(void)

{
  int iVar1;
  undefined4 extraout_r2;
  int unaff_r5;
  undefined8 uVar2;
  
  iVar1 = DAT_00026f7c;
  if (unaff_r5 != DAT_00026f7c) {
    iVar1 = DAT_00026c98;
  }
  if (unaff_r5 != DAT_00026f7c && unaff_r5 != iVar1) {
    iVar1 = DAT_00026f80;
    if (unaff_r5 != DAT_00026f80) {
      iVar1 = DAT_00026fd0;
    }
    if (unaff_r5 != DAT_00026f80 && unaff_r5 != iVar1) {
      return 4;
    }
  }
  uVar2 = nop_00026c00();
  *(int *)((int)uVar2 + 0xc) = (int)((ulonglong)uVar2 >> 0x20);
  return extraout_r2;
}

// ===== 00022454 PcUart_Init_frag_00022454

/* compiler fragment; callers: PcUart_Init */

void PcUart_Init_frag_00022454(void)

{
  PORT_fn_L725(0,0x2000);
  return;
}

// ===== 00022458 PcUart_frag_00022458

/* compiler fragment; callers: PcUart_Init,SlaveUart_Init */

void PcUart_frag_00022458(void)

{
  PORT_fn_L725(0);
  return;
}

// ===== 0002245e PcUart_frag_0002245e

/* compiler fragment; callers: PcUart_Init,SlaveUart_Init */

void PcUart_frag_0002245e(void)

{
  undefined1 uStack00000008;
  
  __aeabi_memclr(&uStack00000008,0x30);
  return;
}

// ===== 00022466 PcUart_frag_00022466

/* compiler fragment; callers: PcUart_Init,SlaveUart_Init */

void PcUart_frag_00022466(undefined2 param_1)

{
  undefined2 uStack00000000;
  
  uStack00000000 = param_1;
  enIrqRegistration();
  return;
}

// ===== 00022470 PcUart_frag_00022470

/* compiler fragment; callers: PcUart_Init,SlaveUart_Init */

void PcUart_frag_00022470(void)

{
  PWC_Fcg0PeriphClockCmd(0x20000,1);
  return;
}

// ===== 0002263c Device_Rename

void Device_Rename(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = DAT_00022774;
  __aeabi_memcpy(DAT_00022774 + 10,param_1,8);
  *(undefined1 *)(iVar1 + 0x12) = 0;
  GUI_X_IncTick();
  *DAT_00022780 = 1;
  return;
}

// ===== 0002301e PcCmd_frag_0002301e

/* compiler fragment; callers: PcCmd_SetFactory,PcCmd_SetSerial */

void PcCmd_frag_0002301e(void)

{
  Settings_frag_0002281c(0x7a000);
  return;
}

// ===== 000262fc UsbHid_ReadReport

undefined8
UsbHid_ReadReport(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  
  uVar2 = DAT_00026344;
  piVar1 = DAT_00026340;
  iVar3 = *DAT_00026340;
  if (iVar3 == 1) {
    memcpy(param_1,DAT_00026344,param_2);
    UsbHid_ReadReport_frag_0002bf58(uVar2,0x80);
    *piVar1 = 0;
  }
  return CONCAT44(param_4,(uint)(iVar3 == 1));
}

// ===== 00026326 PcLink_HandleFrame_frag_00026326

/* compiler fragment; callers: PcLink_HandleFrame */

void PcLink_HandleFrame_frag_00026326(undefined4 param_1,undefined4 param_2)

{
  DCD_EP_Tx(DAT_00026334,0x81,param_1,param_2);
  return;
}

// ===== 00026360 PcLink_HandleFrame

void PcLink_HandleFrame(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  char cVar5;
  
  puVar4 = DAT_000264b8;
  puVar3 = DAT_000264b4;
  cVar1 = DAT_000264b4[3];
  uVar2 = DAT_000264b4[4];
  cVar5 = '\0';
  if (cVar1 == '\0') {
    cVar5 = PcCmd_TestLink(DAT_000264b8 + 3);
  }
  else if (cVar1 == -0x54) {
    cVar5 = PcCmd_SetSerial(DAT_000264b8 + 3,DAT_000264b4 + 3);
  }
  else if (cVar1 == -0x40) {
    cVar5 = PcCmd_Rename(DAT_000264b8 + 3,DAT_000264b4 + 3);
  }
  else if (cVar1 == -0x3e) {
    cVar5 = PcCmd_SetOption(DAT_000264b8 + 3,DAT_000264b4 + 3,DAT_000264b4[2]);
  }
  else if (cVar1 == -0x38) {
    cVar5 = PcCmd_GetUID(DAT_000264b8 + 3);
  }
  else if (cVar1 == -0x22) {
    cVar5 = PcCmd_GetChannel(DAT_000264b8 + 3,uVar2);
  }
  else if (cVar1 == -0x20) {
    cVar5 = PcCmd_QueryDevice(DAT_000264b8 + 3);
  }
  else if (cVar1 == -0x12) {
    cVar5 = PcCmd_SetFactory(DAT_000264b8 + 3,DAT_000264b4 + 3);
  }
  else if (cVar1 == -0x10) {
    cVar5 = PcCmd_AppUpdate(DAT_000264b8 + 3,DAT_000264b4 + 3);
  }
  else if (cVar1 == -4) {
    cVar5 = PcCmd_RebootToApp(DAT_000264b8 + 3,DAT_000264b4 + 3);
  }
  else if (cVar1 == -2) {
    DAT_000264b8[0x144] = 1;
    puVar4[3] = 0xff;
    cVar5 = Gui_Query(uVar2,puVar4 + 4);
    cVar5 = cVar5 + '\x01';
  }
  if (cVar5 != '\0') {
    puVar4[2] = cVar5;
    puVar4[1] = *puVar3;
    *puVar4 = puVar3[1];
    cVar5 = Link_EncodeFrame(puVar3,puVar4,puVar4 + 0x106);
    puVar4[0x105] = cVar5 + 2U;
    puVar4[0x104] = 2;
    if (0x40 < (byte)(cVar5 + 2U)) {
      puVar4[0x105] = 0x40;
    }
    PcLink_HandleFrame_frag_00026326(puVar4 + 0x104,0x40);
  }
  if (cVar1 == -0x3e) {
    PcUart_frag_0001a500(puVar3 + 3);
    return;
  }
  if (cVar1 == -0x10) {
    PcCmd_AppUpdateReset(puVar3 + 3);
    return;
  }
  if (cVar1 == -4) {
    PcUart_frag_0001a52a(puVar3 + 3);
    return;
  }
  return;
}

// ===== 00026476 PcLink_Poll

void PcLink_Poll(void)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined1 uStack_50;
  byte local_4f;
  undefined1 local_4e [62];
  
  iVar2 = UsbHid_ReadReport(&uStack_50,0x40);
  uVar1 = DAT_000264b4;
  if (iVar2 != 0) {
    uVar3 = (uint)local_4f;
    if (0x3e < uVar3) {
      uVar3 = 0x3e;
    }
    for (uVar4 = 0; uVar4 = uVar4 & 0xff, uVar4 < uVar3; uVar4 = uVar4 + 1) {
      iVar2 = Link_ParseByte(uVar1,local_4e[uVar4]);
      if (iVar2 != 0) {
        PcLink_HandleFrame();
        return;
      }
    }
  }
  return;
}

// ===== 0002bf58 UsbHid_ReadReport_frag_0002bf58

/* compiler fragment; callers: UsbHid_ReadReport */

void UsbHid_ReadReport_frag_0002bf58(undefined4 param_1,undefined4 param_2)

{
  __rt_memset_body(param_1,param_2,0);
  return;
}

