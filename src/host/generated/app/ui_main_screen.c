/*
 * generated/app/ui_main_screen.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08004000 .. 0x0800f3ae
 */
#include "ghidra_types.h"

// ===== 0800b8e8 Ui_DrawGradientText

/* text with 15-step colour gradient */

undefined8
Ui_DrawGradientText(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                   undefined4 param_5)

{
  int iVar1;
  undefined2 uStack_18;
  short local_16;
  undefined2 uStack_14;
  short local_12;
  
  uStack_14 = (undefined2)param_2;
  local_12 = (short)((uint)param_2 >> 0x10);
  uStack_18 = (undefined2)param_1;
  local_16 = (short)((uint)param_1 >> 0x10);
  Ui_BuildGradient(param_3,param_5);
  Text_DrawWrapped(&uStack_18,DAT_0800c65c,0xe);
  iVar1 = DAT_0800c660;
  local_16 = local_12 + 2;
  local_12 = *(short *)(DAT_0800c660 + 2) + local_16 + -3;
  Ui_BuildGradient(param_4,param_5);
  Text_DrawWrapped(&uStack_18,iVar1,0xe);
  return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,uStack_18)));
}

// ===== 0800b930 Ui_LogoWin_Callback

/* emWin window callback of the start-up logo */

longlong Ui_LogoWin_Callback(int *param_1)

{
  uint *puVar1;
  int iVar2;
  undefined4 local_18;
  undefined2 local_14;
  undefined2 uStack_12;
  undefined4 local_10;
  
  iVar2 = *param_1;
  if ((iVar2 != 1) && (iVar2 != 0xb)) {
    if (iVar2 == 0xf) {
      WM_GetClientRect(&local_14);
      GUI_DrawWithColor(&local_14,0);
      local_14 = 0x46;
      uStack_12 = 0x8c;
      local_10 = CONCAT22(DAT_0800c65c[1] + 0x8c,*DAT_0800c65c + 0x45);
      Ui_DrawGradientText(0x8c0046,local_10,DAT_0800c670,0xffffff);
      Lcd_DisplayOn();
      return (ulonglong)CONCAT22(uStack_12,local_14) << 0x20;
    }
    if (iVar2 == 0x1e) {
      param_1[3] = 0;
      return CONCAT26(uStack_12,CONCAT24(local_14,local_18));
    }
    if (iVar2 == 0x113) {
      WM_RestartTimer(param_1[3],500);
      puVar1 = DAT_0800c664;
      if (*DAT_0800c664 < 3) {
        *DAT_0800c664 = *DAT_0800c664 + 1;
      }
      if (2 < *puVar1) {
        Gui_ShowScreen(3,0);
        iVar2 = GuiRemote_Active();
        if (iVar2 == 0) {
          WM_DeleteWindow(param_1[1]);
          Job_StartAll();
          if (*DAT_0800c66c == '\x02') {
            *DAT_0800c668 = 1;
            return CONCAT26(uStack_12,CONCAT24(local_14,local_18));
          }
          *DAT_0800c668 = 0;
          return CONCAT26(uStack_12,CONCAT24(local_14,local_18));
        }
      }
    }
    else {
      WM_DefaultProc(param_1);
    }
  }
  return CONCAT26(uStack_12,CONCAT24(local_14,local_18));
}

// ===== 0800b9fa Ui_ShowLogoScreen

/* create 240x320 window and 500 ms timer */

void Ui_ShowLogoScreen(void)

{
  undefined4 uVar1;
  
  Ui_ClearGradient();
  uVar1 = WM_CreateWindow(0,0,0xf0,0x140,2,DAT_0800c674,0);
  WM_CreateTimer(uVar1,0x810,500,0);
  WM_SetFocus(uVar1);
  return;
}

// ===== 0800ba3a Ui_DrawElapsedTime

/* h:mm:ss of a channel */

undefined8 Ui_DrawElapsedTime(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  uVar2 = *(uint *)(DAT_0800c678 + param_1 * 0x28 + 0x24c);
  uVar3 = uVar2 / 0xe10 & 0xff;
  uVar2 = uVar2 % 0xe10;
  uVar4 = uVar2 / 0x3c;
  uVar2 = uVar2 % 0x3c;
  uStack_1c = param_3;
  uStack_18 = param_4;
  memcpy(&uStack_1c,param_2,8,0xe10,param_2);
  uVar1 = DAT_0800c67c;
  if (9 < uVar3) {
    if (9 < uVar4) {
      if (uVar2 < 10) {
        sprintf(DAT_0800c67c,s__d__d_0_d_0800bbac,uVar3,uVar4);
        Text_DrawAligned(uVar1,&uStack_1c,0xc);
        return CONCAT44(uStack_1c,uVar2);
      }
      sprintf(DAT_0800c67c,s__d__d__d_0800bbb8,uVar3,uVar4);
      Text_DrawAligned(uVar1,&uStack_1c,0xc);
      return CONCAT44(uStack_1c,uVar2);
    }
    if (uVar2 < 10) {
      sprintf(DAT_0800c67c,s__d_0_d_0_d_0800bb94,uVar3,uVar4);
      Text_DrawAligned(uVar1,&uStack_1c,0xc);
      return CONCAT44(uStack_1c,uVar2);
    }
    sprintf(DAT_0800c67c,s__d_0_d__d_0800bba0,uVar3,uVar4);
    Text_DrawAligned(uVar1,&uStack_1c,0xc);
    return CONCAT44(uStack_1c,uVar2);
  }
  if (9 < uVar4) {
    if (uVar2 < 10) {
      sprintf(DAT_0800c67c,s_0_d__d_0_d_0800bb7c,uVar3,uVar4);
      Text_DrawAligned(uVar1,&uStack_1c,0xc);
      return CONCAT44(uStack_1c,uVar2);
    }
    sprintf(DAT_0800c67c,s_0_d__d__d_0800bb88,uVar3,uVar4);
    Text_DrawAligned(uVar1,&uStack_1c,0xc);
    return CONCAT44(uStack_1c,uVar2);
  }
  if (uVar2 < 10) {
    sprintf(DAT_0800c67c,s_0_d_0_d_0_d_0800bb64,uVar3,uVar4);
    Text_DrawAligned(uVar1,&uStack_1c,0xc);
    return CONCAT44(uStack_1c,uVar2);
  }
  sprintf(DAT_0800c67c,s_0_d_0_d__d_0800bb70,uVar3,uVar4);
  Text_DrawAligned(uVar1,&uStack_1c,0xc);
  return CONCAT44(uStack_1c,uVar2);
}

// ===== 0800bbc4 Ui_DrawVoltage

/* animated voltage text of a channel */

undefined8 Ui_DrawVoltage(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  ushort uVar3;
  uint uVar4;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_14 = param_3;
  uStack_10 = param_4;
  memcpy(&uStack_14,param_2,8);
  iVar2 = DAT_0800c678 + param_1 * 0x28;
  uVar3 = *(short *)(iVar2 + 0x238) + 5;
  *(ushort *)(iVar2 + 0x238) = uVar3;
  uVar1 = DAT_0800c67c;
  uVar4 = (uint)uVar3;
  if (uVar4 < 100) {
    sprintf(DAT_0800c67c,s_0_0_dV_0800bc74,uVar4 / 10);
    Text_DrawAligned(uVar1,&uStack_14,0xc);
    return CONCAT44(uStack_14,param_2);
  }
  if (uVar4 - 100 < 900) {
    sprintf(DAT_0800c67c,s_0__d_dV_0800bc7c,uVar4 / 100,(uVar4 % 100) / 10);
    Text_DrawAligned(uVar1,&uStack_14,0xc);
    return CONCAT44(uStack_14,param_2);
  }
  sprintf(DAT_0800c67c,s__d__d_dV_0800bc84);
  Text_DrawAligned(uVar1,&uStack_14,0xc);
  return CONCAT44(uStack_14,((uVar4 % 1000) % 100) / 10);
}

// ===== 0800bc90 Ui_DrawVoltageCurrent

/* "V / A" text of a channel */

void Ui_DrawVoltageCurrent(int param_1,undefined4 param_2)

{
  ushort uVar1;
  undefined4 uVar2;
  short sVar3;
  int iVar4;
  ushort *puVar5;
  undefined1 auStack_1c [8];
  
  memcpy(auStack_1c,param_2,8);
  iVar4 = DAT_0800c678 + param_1 * 0x28;
  puVar5 = (ushort *)(iVar4 + 0x238);
  uVar1 = *puVar5;
  *puVar5 = uVar1 + 5;
  uVar2 = DAT_0800c67c;
  sVar3 = *(short *)(iVar4 + 0x23a);
  if ((ushort)(uVar1 + 5) < 100) {
    if (sVar3 < 0) {
      sVar3 = abs();
      *(short *)(iVar4 + 0x23a) = sVar3 + 0x32;
      iVar4 = (int)*(short *)(iVar4 + 0x23a);
      if (iVar4 < 100) {
        sprintf(uVar2,s_0_0_dV____0_0_dA_0800c218,*puVar5 / 10,iVar4 / 10);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
      else if (iVar4 - 100U < 900) {
        sprintf(uVar2,s_0_0_dV____0__dA_0800c22c,*puVar5 / 10,iVar4 / 100);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
      else {
        sprintf(uVar2,s_0_0_dV_____d__dA_0800c23c,*puVar5 / 10,iVar4 / 1000,(iVar4 % 1000) / 100);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
    }
    else {
      sVar3 = abs();
      *(short *)(iVar4 + 0x23a) = sVar3 + 0x32;
      iVar4 = (int)*(short *)(iVar4 + 0x23a);
      if (iVar4 < 100) {
        sprintf(uVar2,s_0_0_dV___0_0_dA_0800c1e8,*puVar5 / 10,iVar4 / 10);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
      else if (iVar4 - 100U < 900) {
        sprintf(uVar2,s_0_0_dV___0__dA_0800c1f8,*puVar5 / 10,iVar4 / 100);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
      else {
        sprintf(uVar2,s_0_0_dV____d__dA_0800c208,*puVar5 / 10,iVar4 / 1000,(iVar4 % 1000) / 100);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
    }
  }
  else if (*puVar5 - 100 < 900) {
    if (sVar3 < 0) {
      sVar3 = abs();
      *(short *)(iVar4 + 0x23a) = sVar3 + 0x32;
      if (*(short *)(iVar4 + 0x23a) < 100) {
        sprintf(uVar2,s_0__d_dV____0_0_dA_0800c288,*puVar5 / 100,((uint)*puVar5 % 100) / 10,
                (int)*(short *)(iVar4 + 0x23a) / 10);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
      else if ((int)*(short *)(iVar4 + 0x23a) - 100U < 900) {
        sprintf(uVar2,s_0__d_dV____0__dA_0800c29c,*puVar5 / 100,((uint)*puVar5 % 100) / 10,
                (int)*(short *)(iVar4 + 0x23a) / 100);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
      else {
        sprintf(uVar2,s_0__d_dV_____d__dA_0800c2b0,*puVar5 / 100,((uint)*puVar5 % 100) / 10,
                (int)*(short *)(iVar4 + 0x23a) / 1000,((int)*(short *)(iVar4 + 0x23a) % 1000) / 100)
        ;
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
    }
    else {
      sVar3 = abs();
      *(short *)(iVar4 + 0x23a) = sVar3 + 0x32;
      if (*(short *)(iVar4 + 0x23a) < 100) {
        sprintf(uVar2,s_0__d_dV___0_0_dA_0800c250,*puVar5 / 100,((uint)*puVar5 % 100) / 10,
                (int)*(short *)(iVar4 + 0x23a) / 10);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
      else if ((int)*(short *)(iVar4 + 0x23a) - 100U < 900) {
        sprintf(uVar2,s_0__d_dV___0__dA_0800c264,*puVar5 / 100,((uint)*puVar5 % 100) / 10,
                (int)*(short *)(iVar4 + 0x23a) / 100);
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
      else {
        sprintf(uVar2,s_0__d_dV____d__dA_0800c274,*puVar5 / 100,((uint)*puVar5 % 100) / 10,
                (int)*(short *)(iVar4 + 0x23a) / 1000,((int)*(short *)(iVar4 + 0x23a) % 1000) / 100)
        ;
        Text_DrawAligned(uVar2,auStack_1c,0xc);
      }
    }
  }
  else if (sVar3 < 0) {
    sVar3 = abs();
    *(short *)(iVar4 + 0x23a) = sVar3 + 0x32;
    if (*(short *)(iVar4 + 0x23a) < 100) {
      sprintf(uVar2,s__d__d_dV____0_0_dA_0800c300,*puVar5 / 1000,((uint)*puVar5 % 1000) / 100,
              (((uint)*puVar5 % 1000) % 100) / 10,(int)*(short *)(iVar4 + 0x23a) / 10);
      Text_DrawAligned(uVar2,auStack_1c,0xc);
    }
    else if ((int)*(short *)(iVar4 + 0x23a) - 100U < 900) {
      sprintf(uVar2,s__d__d_dV____0__dA_0800c314,*puVar5 / 1000,((uint)*puVar5 % 1000) / 100,
              (((uint)*puVar5 % 1000) % 100) / 10,(int)*(short *)(iVar4 + 0x23a) / 100);
      Text_DrawAligned(uVar2,auStack_1c,0xc);
    }
    else {
      sprintf(uVar2,s__d__d_dV_____d__dA_0800c328,*puVar5 / 1000,((uint)*puVar5 % 1000) / 100,
              (((uint)*puVar5 % 1000) % 100) / 10,(int)*(short *)(iVar4 + 0x23a) / 1000,
              ((int)*(short *)(iVar4 + 0x23a) % 1000) / 100);
      Text_DrawAligned(uVar2,auStack_1c,0xc);
    }
  }
  else {
    sVar3 = abs();
    *(short *)(iVar4 + 0x23a) = sVar3 + 0x32;
    if (*(short *)(iVar4 + 0x23a) < 100) {
      sprintf(uVar2,s__d__d_dV___0_0_dA_0800c2c4,*puVar5 / 1000,((uint)*puVar5 % 1000) / 100,
              (((uint)*puVar5 % 1000) % 100) / 10,(int)*(short *)(iVar4 + 0x23a) / 10);
      Text_DrawAligned(uVar2,auStack_1c,0xc);
    }
    else if ((int)*(short *)(iVar4 + 0x23a) - 100U < 900) {
      sprintf(uVar2,s__d__d_dV___0__dA_0800c2d8,*puVar5 / 1000,((uint)*puVar5 % 1000) / 100,
              (((uint)*puVar5 % 1000) % 100) / 10,(int)*(short *)(iVar4 + 0x23a) / 100);
      Text_DrawAligned(uVar2,auStack_1c,0xc);
    }
    else {
      sprintf(uVar2,s__d__d_dV____d__dA_0800c2ec,*puVar5 / 1000,((uint)*puVar5 % 1000) / 100,
              (((uint)*puVar5 % 1000) % 100) / 10,(int)*(short *)(iVar4 + 0x23a) / 1000,
              ((int)*(short *)(iVar4 + 0x23a) % 1000) / 100);
      Text_DrawAligned(uVar2,auStack_1c,0xc);
    }
  }
  return;
}

// ===== 0800c33c Ui_AnyBoardFlagSet

undefined4 Ui_AnyBoardFlagSet(void)

{
  if (((*(char *)(DAT_0800c678 + 0x252) == '\0') && (*(char *)(DAT_0800c678 + 0x392) == '\0')) &&
     (*(char *)(DAT_0800c678 + 0x4d2) == '\0')) {
    return 0;
  }
  return 1;
}

// ===== 0800c35e Ui_CountSelectedChannels

char Ui_CountSelectedChannels(void)

{
  char cVar1;
  uint uVar2;
  
  cVar1 = '\0';
  for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1) {
    if (((uint)*(byte *)(DAT_0800cedc + 0x12) & 1 << (uVar2 & 0xff)) != 0) {
      cVar1 = cVar1 + '\x01';
    }
  }
  return cVar1;
}

// ===== 0800c37e Ui_CountActiveChannels

char Ui_CountActiveChannels(void)

{
  char cVar1;
  uint uVar2;
  
  cVar1 = '\0';
  uVar2 = 0;
  while( true ) {
    uVar2 = uVar2 & 0xff;
    if ((uint)*(byte *)(DAT_0800cedc + 0x16) << 3 <= uVar2) break;
    if ((int)((*(uint *)(DAT_0800cedc + 0x38) >> uVar2) << 0x1f) < 0) {
      cVar1 = cVar1 + '\x01';
    }
    uVar2 = uVar2 + 1;
  }
  return cVar1;
}

// ===== 0800c3a2 Ui_RefreshChannelMasks

undefined4 Ui_RefreshChannelMasks(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 unaff_r7;
  
  Ui_SyncChannelLayout();
  iVar1 = DAT_0800cf30;
  uVar2 = *(uint *)(DAT_0800cf30 + 0x38);
  if (uVar2 == 0) {
    *(undefined4 *)(DAT_0800cf30 + 0x48) = 1;
    *(undefined4 *)(iVar1 + 0x4c) = 1;
  }
  uVar4 = 0;
  while( true ) {
    if ((uint)*(byte *)(iVar1 + 0x16) << 3 <= uVar4) {
      return unaff_r7;
    }
    if ((*(int *)(iVar1 + 0x50) == 0) && ((int)((uVar2 >> uVar4) << 0x1f) < 0)) break;
    uVar4 = uVar4 + 1 & 0xff;
  }
  iVar3 = 1 << uVar4;
  *(int *)(iVar1 + 0x54) = iVar3;
  *(int *)(iVar1 + 0x4c) = iVar3;
  if (*(int *)(iVar1 + 0x48) != iVar3) {
    *(int *)(iVar1 + 0x50) = *(int *)(iVar1 + 0x48);
    *(undefined1 *)(iVar1 + 6) = 1;
  }
  *(int *)(iVar1 + 0x48) = iVar3;
  return unaff_r7;
}

// ===== 0800c3ee Ui_ResetChannelFlags

void Ui_ResetChannelFlags(void)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_0800cedc;
  bVar1 = *(byte *)(DAT_0800cedc + 0x16);
  if (*(char *)(DAT_0800cedc + 1) == '\0') {
    *(undefined1 *)(DAT_0800cedc + 8) = 0;
    *(undefined1 *)(iVar3 + 7) = 0;
    for (uVar2 = 0; uVar2 < (uint)bVar1 << 3; uVar2 = uVar2 + 1 & 0xff) {
      iVar3 = uVar2 * 0x28 + DAT_0800c678;
      *(undefined1 *)(iVar3 + 0x5f1) = 0;
      *(undefined1 *)(iVar3 + 0x5f6) = 0;
    }
  }
  else {
    for (uVar2 = 0; uVar2 < (uint)bVar1 << 3; uVar2 = uVar2 + 1 & 0xff) {
      if (-1 < (int)((*(uint *)(iVar3 + 0x38) >> uVar2) << 0x1f)) {
        iVar4 = uVar2 * 0x28 + DAT_0800c678;
        *(undefined1 *)(iVar4 + 0x5f1) = 0;
        *(undefined1 *)(iVar4 + 0x5f6) = 0;
      }
    }
  }
  return;
}

// ===== 0800c44e Ui_FirstSelectedChannel

uint Ui_FirstSelectedChannel(void)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    uVar1 = uVar1 & 0xff;
    if ((uint)*(byte *)(DAT_0800cf30 + 0x16) << 3 <= uVar1) {
      return 0;
    }
    if ((int)((*(uint *)(DAT_0800cf30 + 0x48) >> uVar1) << 0x1f) < 0) break;
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}

// ===== 0800c470 Ui_FirstCursorChannel

uint Ui_FirstCursorChannel(void)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    uVar1 = uVar1 & 0xff;
    if ((uint)*(byte *)(DAT_0800cf30 + 0x16) << 3 <= uVar1) {
      return 0;
    }
    if ((int)((*(uint *)(DAT_0800cf30 + 0x50) >> uVar1) << 0x1f) < 0) break;
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}

// ===== 0800c492 Ui_FirstActiveChannel

uint Ui_FirstActiveChannel(void)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    uVar1 = uVar1 & 0xff;
    if ((uint)*(byte *)(DAT_0800cf30 + 0x16) << 3 <= uVar1) {
      return 0;
    }
    if ((int)((*(uint *)(DAT_0800cf30 + 0x38) >> uVar1) << 0x1f) < 0) break;
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}

// ===== 0800c4b4 Ui_LastActiveChannel

uint Ui_LastActiveChannel(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  while( true ) {
    uVar2 = (uint)*(byte *)(DAT_0800cf30 + 0x16) * 8;
    uVar1 = uVar1 & 0xff;
    if (uVar2 <= uVar1) {
      return 0;
    }
    if ((*(uint *)(DAT_0800cf30 + 0x38) & (1 << (uVar2 - 1 & 0xff)) >> uVar1) != 0) break;
    uVar1 = uVar1 + 1;
  }
  return uVar2 - uVar1 & 0xff;
}

// ===== 0800c4e6 Ui_ActiveMaskFrom

uint Ui_ActiveMaskFrom(int param_1)

{
  return *(uint *)(DAT_0800cf30 + 0x38) >> (param_1 - 7U & 0xff) & 0xff;
}

// ===== 0800c4f6 Ui_SelectedMaskFrom

uint Ui_SelectedMaskFrom(int param_1)

{
  return *(uint *)(DAT_0800cf30 + 0x48) >> (param_1 - 7U & 0xff) & 0xff;
}

// ===== 0800c506 Ui_ChannelToRow

char Ui_ChannelToRow(char param_1)

{
  char cVar1;
  char cVar2;
  
  cVar1 = Ui_FirstSelectedChannel();
  cVar2 = Ui_FirstCursorChannel();
  cVar2 = (cVar1 + param_1) - cVar2;
  if ('\a' < cVar2) {
    cVar2 = '\a';
  }
  return cVar2;
}

// ===== 0800c522 Ui_RowToChannel

char Ui_RowToChannel(char param_1)

{
  char cVar1;
  char cVar2;
  
  cVar1 = Ui_FirstCursorChannel();
  cVar2 = Ui_FirstSelectedChannel();
  cVar2 = cVar2 + (param_1 - cVar1);
  if (cVar2 < '\x01') {
    cVar2 = '\0';
  }
  return cVar2;
}

// ===== 0800c53e Ui_UpdateScroll

undefined4 Ui_UpdateScroll(void)

{
  int iVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 in_r3;
  uint uVar7;
  
  iVar1 = DAT_0800cf30;
  iVar3 = Ui_CountSelectedChannels();
  if (iVar3 < 2) {
    for (uVar7 = 0; uVar7 = uVar7 & 0xff, uVar7 < (uint)*(byte *)(iVar1 + 0x16) << 3;
        uVar7 = uVar7 + 1) {
      if ((int)((*(uint *)(iVar1 + 0x38) >> uVar7) << 0x1f) < 0) {
        uVar4 = Ui_FirstSelectedChannel();
        if (uVar7 < uVar4) {
          *(undefined1 *)(iVar1 + 0x10) = 1;
        }
        else {
          *(undefined1 *)(iVar1 + 0x11) = 1;
        }
        break;
      }
    }
  }
  else {
    cVar2 = Ui_FirstSelectedChannel();
    uVar5 = Ui_SelectedMaskFrom((cVar2 + '\a') - *(char *)(iVar1 + 0xb));
    *(undefined4 *)(iVar1 + 0x54) = uVar5;
    uVar5 = Ui_NextActiveChannel();
    *(undefined4 *)(iVar1 + 0x54) = uVar5;
  }
  if (*(char *)(iVar1 + 0x11) == '\0' && *(char *)(iVar1 + 0x10) == '\0') {
    for (uVar7 = 0; uVar7 < (uint)*(byte *)(iVar1 + 0x16) << 3; uVar7 = uVar7 + 1 & 0xff) {
      if ((int)((*(uint *)(iVar1 + 0x54) >> uVar7) << 0x1f) < 0) {
        *(undefined1 *)(iVar1 + 0xc) = *(undefined1 *)(iVar1 + 0xb);
        *(char *)(iVar1 + 0xb) = (char)uVar7;
      }
    }
    iVar3 = (int)*(char *)(iVar1 + 0xc);
    iVar6 = (int)*(char *)(iVar1 + 0xb);
    if (iVar3 != iVar6) {
      *(undefined1 *)(iVar1 + 6) = 1;
      if (iVar6 < iVar3) {
        uVar7 = *(uint *)(iVar1 + 0x4c) >> (iVar3 - iVar6 & 0xffU);
        *(uint *)(iVar1 + 0x4c) = uVar7;
        *(undefined4 *)(iVar1 + 0x50) = *(undefined4 *)(iVar1 + 0x48);
        *(uint *)(iVar1 + 0x48) = uVar7;
      }
      else if (iVar3 < iVar6) {
        iVar3 = *(int *)(iVar1 + 0x4c) << (iVar6 - iVar3 & 0xffU);
        *(int *)(iVar1 + 0x4c) = iVar3;
        *(undefined4 *)(iVar1 + 0x50) = *(undefined4 *)(iVar1 + 0x48);
        *(int *)(iVar1 + 0x48) = iVar3;
      }
    }
  }
  else if (*(char *)(iVar1 + 0x10) == '\0') {
    if (*(char *)(iVar1 + 0x11) != '\0') {
      *(undefined1 *)(iVar1 + 0x11) = 0;
      *(undefined1 *)(iVar1 + 0xc) = *(undefined1 *)(iVar1 + 0xb);
      *(undefined1 *)(iVar1 + 0xb) = 7;
      *(undefined1 *)(iVar1 + 6) = 1;
      iVar3 = Ui_LastActiveChannel();
      *(int *)(iVar1 + 0x4c) = 1 << (iVar3 - 1U & 0xff);
      *(undefined4 *)(iVar1 + 0x50) = *(undefined4 *)(iVar1 + 0x48);
      *(undefined4 *)(iVar1 + 0x48) = *(undefined4 *)(iVar1 + 0x4c);
    }
  }
  else {
    *(undefined1 *)(iVar1 + 0x10) = 0;
    *(undefined1 *)(iVar1 + 0xc) = *(undefined1 *)(iVar1 + 0xb);
    *(undefined1 *)(iVar1 + 0xb) = 0;
    *(undefined1 *)(iVar1 + 6) = 1;
    uVar7 = Ui_FirstActiveChannel();
    *(int *)(iVar1 + 0x4c) = 1 << (uVar7 & 0xff);
    *(undefined4 *)(iVar1 + 0x50) = *(undefined4 *)(iVar1 + 0x48);
    *(undefined4 *)(iVar1 + 0x48) = *(undefined4 *)(iVar1 + 0x4c);
  }
  *(undefined4 *)(iVar1 + 0x54) = *(undefined4 *)(iVar1 + 0x48);
  return in_r3;
}

// ===== 0800c680 Ui_SyncChannelLayout

/* channel count = boards * 8 */

void Ui_SyncChannelLayout(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  char cVar5;
  undefined1 uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  undefined4 uVar12;
  uint uVar13;
  uint uVar14;
  
  iVar7 = SlaveUpdate_GetSlaveCount();
  iVar4 = DAT_0800cf30;
  *(char *)(DAT_0800cf30 + 0x16) = (char)iVar7;
  iVar9 = DAT_0800d0b4;
  bVar1 = *(byte *)(DAT_0800d0b4 + 0x252);
  uVar14 = (uint)bVar1;
  uVar13 = *(uint *)(iVar4 + 0x38);
  if (iVar7 < 2) {
    *(undefined1 *)(iVar4 + 0x16) = 1;
    if (uVar13 == uVar14) {
      return;
    }
    *(undefined1 *)(iVar4 + 2) = 1;
    *(undefined1 *)(iVar4 + 3) = 1;
    *(undefined1 *)(iVar4 + 4) = 1;
    *(undefined1 *)(iVar4 + 8) = 1;
    *(undefined1 *)(iVar4 + 0xd) = 1;
    for (uVar8 = 0; uVar8 < 8; uVar8 = uVar8 + 1) {
      *(byte *)(iVar4 + uVar8 + 0x20) =
           (byte)~(byte)(-(uint)((1 << (uVar8 & 0xff) & uVar14) == 0) >> 0x18) >> 7;
    }
    if (uVar13 < uVar14) {
      *(undefined1 *)(iVar4 + 5) = 1;
      Buzzer_PlayMelody(4);
      iVar7 = *(int *)(iVar4 + 0x38);
      *(int *)(iVar4 + 0x3c) = iVar7;
      uVar14 = (uint)*(byte *)(iVar9 + 0x252);
      *(uint *)(iVar4 + 0x38) = uVar14;
      *(uint *)(iVar4 + 0x54) = uVar14 - iVar7;
      *(uint *)(iVar4 + 0x40) = uVar14;
      *(uint *)(iVar4 + 0x44) = uVar14;
      return;
    }
    if (uVar13 <= uVar14) {
      return;
    }
    *(undefined1 *)(iVar4 + 5) = 1;
    Buzzer_PlayMelody(4);
    iVar7 = *(int *)(iVar4 + 0x38);
    *(int *)(iVar4 + 0x3c) = iVar7;
    uVar14 = (uint)*(byte *)(iVar9 + 0x252);
    *(uint *)(iVar4 + 0x38) = uVar14;
    uVar13 = iVar7 - uVar14;
    *(uint *)(iVar4 + 0x54) = uVar13;
    uVar8 = *(uint *)(iVar4 + 0x48);
    if (uVar13 == uVar8) {
      uVar12 = Ui_PrevActiveChannel(uVar13 & 0xff);
      *(undefined4 *)(iVar4 + 0x54) = uVar12;
    }
    else {
      iVar9 = Ui_LastActiveChannel();
      iVar7 = Ui_FirstSelectedChannel();
      if (iVar9 + -1 < iVar7) {
        iVar9 = Ui_LastActiveChannel();
        *(int *)(iVar4 + 0x54) = 1 << (iVar9 - 1U & 0xff);
      }
      else {
        uVar10 = Ui_FirstSelectedChannel();
        uVar11 = Ui_FirstActiveChannel();
        if (uVar10 < uVar11) {
          uVar14 = Ui_FirstActiveChannel();
          *(int *)(iVar4 + 0x54) = 1 << (uVar14 & 0xff);
        }
        else if ((uVar8 & uVar14) == 0) {
          uVar12 = Ui_PrevActiveChannel(uVar13 & 0xff);
          *(undefined4 *)(iVar4 + 0x54) = uVar12;
        }
        else {
          *(uint *)(iVar4 + 0x54) = uVar8;
        }
      }
    }
  }
  else {
    bVar2 = *(byte *)(DAT_0800d0b4 + 0x392);
    if (iVar7 == 2) {
      *(byte *)(iVar4 + 0x14) = bVar2;
      *(byte *)(iVar4 + 0x13) = bVar1;
      uVar14 = (uint)CONCAT11(bVar2,bVar1);
      if (uVar13 == uVar14) {
        return;
      }
      *(undefined1 *)(iVar4 + 2) = 1;
      *(undefined1 *)(iVar4 + 3) = 1;
      *(undefined1 *)(iVar4 + 4) = 1;
      *(undefined1 *)(iVar4 + 8) = 1;
      *(undefined1 *)(iVar4 + 0xd) = 1;
      for (uVar8 = 0; uVar8 < 0x10; uVar8 = uVar8 + 1 & 0xff) {
        *(byte *)(iVar4 + uVar8 + 0x20) =
             (byte)~(byte)(-(uint)((CONCAT11(bVar2,bVar1) >> uVar8 & 1) == 0) >> 0x18) >> 7;
      }
      if (uVar13 < uVar14) {
        *(undefined1 *)(iVar4 + 5) = 1;
        Buzzer_PlayMelody(4);
        iVar9 = *(int *)(iVar4 + 0x38);
        *(int *)(iVar4 + 0x3c) = iVar9;
        uVar14 = (uint)*(ushort *)(iVar4 + 0x13);
        *(uint *)(iVar4 + 0x38) = uVar14;
        *(uint *)(iVar4 + 0x54) = uVar14 - iVar9;
        *(uint *)(iVar4 + 0x40) = uVar14;
        *(uint *)(iVar4 + 0x44) = uVar14;
        return;
      }
      if (uVar13 <= uVar14) {
        return;
      }
      *(undefined1 *)(iVar4 + 5) = 1;
      Buzzer_PlayMelody(4);
      iVar9 = *(int *)(iVar4 + 0x38);
      *(int *)(iVar4 + 0x3c) = iVar9;
      uVar13 = (uint)*(ushort *)(iVar4 + 0x13);
      *(uint *)(iVar4 + 0x38) = uVar13;
      uVar14 = iVar9 - uVar13;
      *(uint *)(iVar4 + 0x54) = uVar14;
      uVar8 = *(uint *)(iVar4 + 0x48);
      if (uVar14 == uVar8) {
        if (*(char *)(iVar4 + 1) == '\0') {
          return;
        }
        iVar9 = Ui_LastActiveChannel();
        iVar7 = Ui_FirstSelectedChannel();
        if (iVar9 + -1 < iVar7) {
          iVar9 = Ui_LastActiveChannel();
          *(int *)(iVar4 + 0x54) = 1 << (iVar9 - 1U & 0xff);
        }
        else {
          uVar14 = Ui_FirstSelectedChannel();
          uVar13 = Ui_FirstActiveChannel();
          if (uVar14 < uVar13) {
            uVar14 = Ui_FirstActiveChannel();
            *(int *)(iVar4 + 0x54) = 1 << (uVar14 & 0xff);
          }
          else {
            Ui_UpdateScroll();
          }
        }
      }
      else {
        iVar9 = Ui_LastActiveChannel();
        iVar7 = Ui_FirstSelectedChannel();
        if (iVar9 + -1 < iVar7) {
          iVar9 = Ui_LastActiveChannel();
          *(int *)(iVar4 + 0x54) = 1 << (iVar9 - 1U & 0xff);
        }
        else {
          uVar14 = Ui_FirstSelectedChannel();
          uVar10 = Ui_FirstActiveChannel();
          if (uVar14 < uVar10) {
            uVar14 = Ui_FirstActiveChannel();
            *(int *)(iVar4 + 0x54) = 1 << (uVar14 & 0xff);
          }
          else if ((uVar8 & uVar13) == 0) {
            cVar5 = Ui_FirstSelectedChannel();
            uVar6 = Ui_ActiveMaskFrom((cVar5 + '\a') - *(char *)(iVar4 + 0xb));
            *(undefined1 *)(iVar4 + 0x12) = uVar6;
            Ui_UpdateScroll();
          }
          else {
            *(uint *)(iVar4 + 0x54) = uVar8;
          }
        }
      }
    }
    else {
      *(undefined1 *)(iVar4 + 0x16) = 3;
      bVar3 = *(byte *)(iVar9 + 0x4d2);
      *(byte *)(iVar4 + 0x15) = bVar3;
      *(byte *)(iVar4 + 0x14) = bVar2;
      *(byte *)(iVar4 + 0x13) = bVar1;
      uVar14 = uVar14 + (uint)bVar2 * 0x100 + (uint)bVar3 * 0x10000;
      if (uVar13 == uVar14) {
        return;
      }
      *(undefined1 *)(iVar4 + 2) = 1;
      *(undefined1 *)(iVar4 + 3) = 1;
      *(undefined1 *)(iVar4 + 4) = 1;
      *(undefined1 *)(iVar4 + 8) = 1;
      *(undefined1 *)(iVar4 + 0xd) = 1;
      for (uVar8 = 0; uVar8 < 0x18; uVar8 = uVar8 + 1) {
        *(byte *)(iVar4 + uVar8 + 0x20) =
             (byte)~(byte)(-(uint)((uVar14 >> (uVar8 & 0xff) & 1) == 0) >> 0x18) >> 7;
      }
      if (uVar13 < uVar14) {
        *(undefined1 *)(iVar4 + 5) = 1;
        Buzzer_PlayMelody(4);
        iVar9 = *(int *)(iVar4 + 0x38);
        *(int *)(iVar4 + 0x3c) = iVar9;
        iVar7 = (uint)*(byte *)(iVar4 + 0x13) +
                (uint)*(byte *)(iVar4 + 0x14) * 0x100 + (uint)*(byte *)(iVar4 + 0x15) * 0x10000;
        *(int *)(iVar4 + 0x38) = iVar7;
        *(int *)(iVar4 + 0x54) = iVar7 - iVar9;
        *(int *)(iVar4 + 0x40) = iVar7;
        *(int *)(iVar4 + 0x44) = iVar7;
        return;
      }
      if (uVar13 <= uVar14) {
        return;
      }
      *(undefined1 *)(iVar4 + 5) = 1;
      Buzzer_PlayMelody(4);
      iVar9 = *(int *)(iVar4 + 0x38);
      *(int *)(iVar4 + 0x3c) = iVar9;
      uVar13 = (uint)*(byte *)(iVar4 + 0x13) +
               (uint)*(byte *)(iVar4 + 0x14) * 0x100 + (uint)*(byte *)(iVar4 + 0x15) * 0x10000;
      *(uint *)(iVar4 + 0x38) = uVar13;
      uVar14 = iVar9 - uVar13;
      *(uint *)(iVar4 + 0x54) = uVar14;
      uVar8 = *(uint *)(iVar4 + 0x48);
      if (uVar14 == uVar8) {
        if (*(char *)(iVar4 + 1) == '\0') {
          return;
        }
        iVar9 = Ui_LastActiveChannel();
        iVar7 = Ui_FirstSelectedChannel();
        if (iVar9 + -1 < iVar7) {
          iVar9 = Ui_LastActiveChannel();
          *(int *)(iVar4 + 0x54) = 1 << (iVar9 - 1U & 0xff);
        }
        else {
          uVar14 = Ui_FirstSelectedChannel();
          uVar13 = Ui_FirstActiveChannel();
          if (uVar14 < uVar13) {
            uVar14 = Ui_FirstActiveChannel();
            *(int *)(iVar4 + 0x54) = 1 << (uVar14 & 0xff);
          }
          else {
            Ui_UpdateScroll();
          }
        }
      }
      else {
        iVar9 = Ui_LastActiveChannel();
        iVar7 = Ui_FirstSelectedChannel();
        if (iVar9 + -1 < iVar7) {
          iVar9 = Ui_LastActiveChannel();
          *(int *)(iVar4 + 0x54) = 1 << (iVar9 - 1U & 0xff);
        }
        else {
          uVar14 = Ui_FirstSelectedChannel();
          uVar10 = Ui_FirstActiveChannel();
          if (uVar14 < uVar10) {
            uVar14 = Ui_FirstActiveChannel();
            *(int *)(iVar4 + 0x54) = 1 << (uVar14 & 0xff);
          }
          else if ((uVar8 & uVar13) == 0) {
            cVar5 = Ui_FirstSelectedChannel();
            uVar6 = Ui_ActiveMaskFrom((cVar5 + '\a') - *(char *)(iVar4 + 0xb));
            *(undefined1 *)(iVar4 + 0x12) = uVar6;
            Ui_UpdateScroll();
          }
          else {
            *(uint *)(iVar4 + 0x54) = uVar8;
          }
        }
      }
    }
  }
  *(undefined4 *)(iVar4 + 0x40) = *(undefined4 *)(iVar4 + 0x38);
  *(undefined4 *)(iVar4 + 0x44) = *(undefined4 *)(iVar4 + 0x38);
  return;
}

// ===== 0800ca06 Ui_PrevActiveChannel

uint Ui_PrevActiveChannel(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar1 = 0;
  do {
    if (7 < uVar1) {
      return 0;
    }
    if ((param_1 & 1 << uVar1) != 0) {
      uVar2 = 7 - uVar1 & 0xff;
      if (uVar1 < 4) {
        for (uVar3 = 0; uVar3 < uVar1; uVar3 = uVar3 + 1 & 0xff) {
          uVar4 = (uVar1 - uVar3) - 1;
          if ((int)((*(uint *)(DAT_0800cf30 + 0x38) >> (uVar4 & 0xff)) << 0x1f) < 0) {
            return 1 << (uVar4 & 0xff) & 0xff;
          }
          uVar4 = uVar3 + uVar1 + 1;
          if ((int)((*(uint *)(DAT_0800cf30 + 0x38) >> (uVar4 & 0xff)) << 0x1f) < 0) {
            return 1 << (uVar4 & 0xff) & 0xff;
          }
        }
        for (uVar2 = uVar1 + (8 - uVar2); uVar2 = uVar2 & 0xff, uVar2 < 8; uVar2 = uVar2 + 1) {
          if ((int)((*(uint *)(DAT_0800cf30 + 0x38) >> uVar2) << 0x1f) < 0) {
            return 1 << uVar2 & 0xff;
          }
        }
      }
      else {
        for (uVar3 = 0; uVar3 < uVar2; uVar3 = uVar3 + 1 & 0xff) {
          uVar4 = uVar3 + uVar1 + 1;
          if ((int)((*(uint *)(DAT_0800cf30 + 0x38) >> (uVar4 & 0xff)) << 0x1f) < 0) {
            return 1 << (uVar4 & 0xff) & 0xff;
          }
          uVar4 = (uVar1 - uVar3) - 1;
          if ((int)((*(uint *)(DAT_0800cf30 + 0x38) >> (uVar4 & 0xff)) << 0x1f) < 0) {
            return 1 << (uVar4 & 0xff) & 0xff;
          }
        }
        uVar2 = uVar1 - uVar2;
        while ((uVar2 & 0xff) != 0) {
          uVar2 = uVar2 - 1;
          if ((int)((*(uint *)(DAT_0800cf30 + 0x38) >> (uVar2 & 0xff)) << 0x1f) < 0) {
            return 1 << (uVar2 & 0xff) & 0xff;
          }
        }
      }
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while( true );
}

// ===== 0800caee Ui_NextActiveChannel

undefined8
Ui_NextActiveChannel(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  uVar3 = 0;
  do {
    if (7 < uVar3) {
      uVar1 = 0;
LAB_0800cbe0:
      return CONCAT44(param_4,uVar1);
    }
    if ((int)((param_1 >> uVar3) << 0x1f) < 0) {
      uVar4 = 7 - uVar3 & 0xff;
      uVar6 = 0;
      uVar5 = (uint)*(byte *)(DAT_0800cf30 + 0x12);
      if (uVar3 < 4) {
        while( true ) {
          if (uVar3 <= uVar6) {
            uVar3 = uVar3 + (8 - uVar4);
            while( true ) {
              uVar3 = uVar3 & 0xff;
              if (7 < uVar3) {
                *(undefined1 *)(DAT_0800cf30 + 0x10) = 1;
                uVar3 = Ui_FirstActiveChannel();
                return CONCAT44(param_4,1 << (uVar3 & 0xff));
              }
              if ((uVar5 & 1 << uVar3) != 0) break;
              uVar3 = uVar3 + 1;
            }
            return CONCAT44(param_4,1 << uVar3);
          }
          uVar1 = 1 << ((uVar3 - uVar6) - 1 & 0xff);
          if ((uVar5 & uVar1) != 0) break;
          uVar1 = 1 << (uVar6 + uVar3 + 1 & 0xff);
          if ((uVar5 & uVar1) != 0) {
            return CONCAT44(param_4,uVar1);
          }
          uVar6 = uVar6 + 1 & 0xff;
        }
      }
      else {
        while( true ) {
          if (uVar4 <= uVar6) {
            uVar3 = uVar3 - uVar4;
            do {
              if ((uVar3 & 0xff) == 0) {
                *(undefined1 *)(DAT_0800cf30 + 0x10) = 1;
                iVar2 = Ui_LastActiveChannel();
                return CONCAT44(param_4,1 << (iVar2 - 1U & 0xff));
              }
              uVar3 = uVar3 - 1;
              uVar1 = 1 << (uVar3 & 0xff);
            } while ((uVar5 & uVar1) == 0);
            return CONCAT44(param_4,uVar1);
          }
          uVar1 = 1 << (uVar6 + uVar3 + 1 & 0xff);
          if ((uVar5 & uVar1) != 0) break;
          uVar1 = 1 << ((uVar3 - uVar6) - 1 & 0xff);
          if ((uVar5 & uVar1) != 0) {
            return CONCAT44(param_4,uVar1);
          }
          uVar6 = uVar6 + 1 & 0xff;
        }
      }
      goto LAB_0800cbe0;
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while( true );
}

// ===== 0800cbe2 Ui_DrawPercentText

undefined8 Ui_DrawPercentText(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  undefined4 uVar1;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_14 = param_2;
  uStack_10 = param_3;
  GUI_SetFont(*DAT_0800d534);
  GUI_SetColor(0xffffff);
  GUI_SetBkColor(param_1);
  uVar1 = DAT_0800d538;
  sprintf(DAT_0800d538,&DAT_0800cd84,*(undefined1 *)(DAT_0800d0b4 + (param_4 & 0xff) * 0x28 + 0x236)
         );
  Text_DrawInRect(uVar1,&uStack_14,0xe);
  return CONCAT44(uStack_14,param_1);
}

// ===== 0800cc2a Ui_DrawBatteryGauge

/* gauge bars at 20/45/70/95 % */

void Ui_DrawBatteryGauge(undefined4 param_1,undefined4 param_2,undefined4 param_3,byte param_4,
                        char param_5)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  bool bVar5;
  undefined4 local_20;
  uint local_1c;
  short local_14;
  short local_12;
  undefined4 local_10;
  
  local_20 = 0;
  local_1c = 0;
  bVar1 = *(byte *)(DAT_0800d53c + (uint)param_4 * 0x28 + 0x236);
  bVar5 = bVar1 != 0;
  if (bVar5) {
    local_20 = 1;
  }
  local_20 = (uint)bVar5;
  if (0x14 < bVar1) {
    local_20._0_2_ = CONCAT11(1,bVar5);
    local_20 = (uint)(ushort)local_20;
  }
  if (0x2d < bVar1) {
    local_20._0_3_ = CONCAT12(1,(ushort)local_20);
    local_20 = (uint)(uint3)local_20;
  }
  if (0x4b < bVar1) {
    local_20 = CONCAT13(1,(uint3)local_20);
  }
  if (0x5f < bVar1) {
    local_1c = 1;
  }
  local_1c = (uint)(0x5f < bVar1);
  local_10 = param_3;
  for (iVar4 = 0; iVar4 < 5; iVar4 = iVar4 + 1) {
    sVar3 = (short)iVar4 * 5;
    sVar2 = sVar3 + 5;
    local_10 = CONCAT22(local_10._2_2_,sVar3 + 8);
    if (*(char *)((int)&local_20 + iVar4) == '\0') {
      _local_14 = CONCAT22(param_5 * 0x23 + 0x21,sVar2);
      GUI_DrawWithColor(&local_14,0xffffff);
    }
    else {
      _local_14 = CONCAT22(param_5 * 0x23 + 0x1d,sVar2);
      GUI_DrawWithColor(&local_14,0xffffff);
    }
  }
  return;
}

// ===== 0800ccca Ui_DrawEmptyRow

undefined8 Ui_DrawEmptyRow(undefined4 param_1,short param_2)

{
  int iVar1;
  short local_10;
  short local_e;
  short local_c;
  short local_a;
  
  local_10 = 2;
  local_c = 0x1f;
  local_e = param_2 * 0x23 + 0x17;
  local_a = param_2 * 0x23 + 0x34;
  GUI_DrawWithColor(&local_10,param_1);
  local_a = local_e + 0xc;
  local_e = local_e + 10;
  for (iVar1 = 0; iVar1 < 5; iVar1 = iVar1 + 1) {
    local_c = (short)iVar1 * 5;
    local_10 = local_c + 5;
    local_c = local_c + 8;
    GUI_DrawWithColor(&local_10,0xffffff);
  }
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800cd2a Ui_DrawRowLabel

undefined8 Ui_DrawRowLabel(undefined4 param_1,short param_2)

{
  int iVar1;
  undefined2 local_10;
  short local_e;
  undefined2 local_c;
  short local_a;
  
  local_10 = 2;
  local_c = 0x1f;
  local_e = param_2 * 0x23 + 0x17;
  local_a = param_2 * 0x23 + 0x34;
  GUI_DrawWithColor(&local_10,param_1);
  GUI_SetColor(0xffffff);
  GUI_SetBkColor(param_1);
  GUI_SetFont(*DAT_0800d7c0);
  iVar1 = Ui_FirstSelectedChannel();
  GUI_DispStringInRect(*(undefined4 *)(DAT_0800d984 + iVar1 * 4),&local_10,0xe);
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800cd88 Ui_DrawChannelRow

undefined8 Ui_DrawChannelRow(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  short sVar1;
  undefined4 uVar2;
  short sVar3;
  int iVar4;
  undefined2 local_1c;
  short sStack_1a;
  undefined4 local_18;
  
  local_1c = 2;
  sVar1 = (short)param_2 * 0x23;
  sStack_1a = sVar1 + 0x17;
  local_18 = CONCAT22(sVar1 + 0x34,0x1f);
  GUI_DrawWithColor(&local_1c,param_1,param_3,param_4,param_2);
  sVar3 = sStack_1a + 10;
  local_18 = CONCAT22(sStack_1a + 0xc,(undefined2)local_18);
  iVar4 = (int)(char)param_2;
  sStack_1a = sVar3;
  Ui_DrawBatteryGauge(param_1,CONCAT22(sVar3,local_1c),local_18,param_3);
  GUI_SetFont(*DAT_0800d534);
  GUI_SetColor(0xffffff);
  GUI_SetBkColor(param_1);
  uVar2 = DAT_0800d538;
  local_1c = 2;
  sStack_1a = local_18._2_2_ + 5;
  local_18 = CONCAT22(sVar1 + 0x33,0x1f);
  sprintf(DAT_0800d538,&DAT_0800d0b0,*(undefined1 *)(DAT_0800d0b4 + param_3 * 0x28 + 0x236));
  Text_DrawInRect(uVar2,&local_1c,0xe);
  return CONCAT26(sStack_1a,CONCAT24(local_1c,iVar4));
}

// ===== 0800ce3a Ui_DrawRowNoBattery

undefined8 Ui_DrawRowNoBattery(undefined4 param_1,short param_2)

{
  short local_10;
  short local_e;
  undefined2 local_c;
  short local_a;
  
  local_10 = 2;
  local_c = 0x1f;
  local_e = param_2 * 0x23 + 0x17;
  local_a = param_2 * 0x23 + 0x34;
  GUI_DrawWithColor(&local_10,param_1);
  local_10 = local_10 + 1;
  GUI_SetColor(0xffffff);
  GUI_SetBkColor(param_1);
  Text_DrawWrapped(&local_10,DAT_0800da08,0xe);
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800ce8a Charger_NoneRunning

/* 1 when no channel is charging/discharging */

undefined4 Charger_NoneRunning(void)

{
  char cVar1;
  uint uVar2;
  
  uVar2 = 0;
  while( true ) {
    if ((uint)*(byte *)(DAT_0800cedc + 0x16) << 3 <= uVar2) {
      return 1;
    }
    cVar1 = *(char *)(DAT_0800d53c + uVar2 * 0x28 + 0x231);
    if (((((cVar1 != '\x04') && (cVar1 != '\x06')) && (cVar1 != '\f')) &&
        ((cVar1 != '\x0e' && (cVar1 != '\x10')))) &&
       ((((cVar1 == '\x03' || ((cVar1 == '\x05' || (cVar1 == '\v')))) || (cVar1 == '\r')) ||
        (cVar1 == '\x0f')))) break;
    uVar2 = uVar2 + 1 & 0xff;
  }
  return 0;
}

// ===== 0800cee0 Ui_CountFinishedChannels

undefined4 Ui_CountFinishedChannels(void)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 0;
  if (*(char *)(DAT_0800cf30 + 1) == '\0') {
    return 0;
  }
  uVar3 = 0;
  do {
    if ((uint)*(byte *)(DAT_0800cf30 + 0x16) << 3 <= uVar3) {
      return uVar2;
    }
    if ((int)((*(uint *)(DAT_0800cf30 + 0x38) >> uVar3) << 0x1f) < 0) {
      cVar1 = *(char *)(DAT_0800d53c + uVar3 * 0x28 + 0x231);
      if ((cVar1 == '\x04') || (cVar1 == '\x10')) {
        uVar2 = 1;
      }
      else if ((cVar1 == '\x03') || (cVar1 == '\x0f')) {
        return 0;
      }
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while( true );
}

// ===== 0800cf34 Ui_SelectChannel

void Ui_SelectChannel(uint param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined1 uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined4 auStack_270 [126];
  undefined4 local_78 [25];
  
  GUI_SetFont(*DAT_0800d534);
  iVar3 = DAT_0800da10;
  uVar5 = 0;
  do {
    uVar7 = *(uint *)(DAT_0800da10 + 0x38);
    if ((uint)*(byte *)(DAT_0800da10 + 0x16) << 3 <= uVar5) {
      iVar6 = 1 << (param_1 & 0xff);
      *(int *)(DAT_0800da10 + 0x54) = iVar6;
      *(int *)(iVar3 + 0x4c) = iVar6;
      *(undefined4 *)(iVar3 + 0x50) = *(undefined4 *)(iVar3 + 0x48);
      *(int *)(iVar3 + 0x48) = iVar6;
      *(undefined1 *)(iVar3 + 0xc) = *(undefined1 *)(iVar3 + 0xb);
      *(undefined1 *)(iVar3 + 0xb) = 0;
      *(undefined1 *)(iVar3 + 6) = 1;
      *(undefined1 *)(iVar3 + 5) = 1;
      *(undefined1 *)(iVar3 + 0xf) = 1;
      *(uint *)(iVar3 + 0x44) = uVar7;
      *(uint *)(iVar3 + 0x40) = uVar7;
      uVar4 = Ui_FirstSelectedChannel();
      *(undefined1 *)(iVar3 + 0x17) = uVar4;
      Ui_DrawRowLabel(local_78[param_1],0);
      uVar4 = Ui_ActiveMaskFrom((*(char *)(iVar3 + 0x17) + '\a') - *(char *)(iVar3 + 0xb));
      *(undefined1 *)(iVar3 + 0x12) = uVar4;
      for (uVar5 = 1; uVar5 < 8; uVar5 = uVar5 + 1) {
        if (((uint)*(byte *)(iVar3 + 0x12) & 1 << (uVar5 & 0xff)) == 0) {
          Ui_DrawEmptyRow(*(undefined4 *)(*(int *)(iVar3 + 0x80) + 8),(int)(char)uVar5);
        }
        else {
          iVar6 = (*(byte *)(iVar3 + 0x17) + uVar5) - (int)*(char *)(iVar3 + 0xb);
          cVar1 = *(char *)(DAT_0800d53c + iVar6 * 0x28 + 0x231);
          if ((((cVar1 == '\x04') || (cVar1 == '\x06')) || (cVar1 == '\f')) ||
             ((cVar1 == '\x0e' || (cVar1 == '\x10')))) {
            Ui_DrawRowNoBattery(local_78[iVar6],uVar5);
          }
          else if (((cVar1 == '\x03') || (cVar1 == '\x05')) ||
                  ((cVar1 == '\v' || ((cVar1 == '\r' || (cVar1 == '\x0f')))))) {
            Ui_DrawChannelRow(local_78[iVar6],uVar5,
                              (*(byte *)(iVar3 + 0x17) + uVar5) - (int)*(char *)(iVar3 + 0xb) & 0xff
                             );
          }
        }
      }
      return;
    }
    if ((int)((uVar7 >> uVar5) << 0x1f) < 0) {
      cVar1 = *(char *)(DAT_0800d7c4 + 0x12);
      if (cVar1 == '\x03') {
        local_78[uVar5] = DAT_0800da14;
      }
      else if (cVar1 == '\x02') {
        local_78[uVar5] = DAT_0800da18;
      }
      else if (cVar1 == '\x01') {
        local_78[uVar5] = DAT_0800da1c;
      }
      else {
        cVar2 = *(char *)(DAT_0800d53c + uVar5 * 0x28 + 0x231);
        if ((cVar2 == '\x04') || (cVar2 == '\x10')) {
          local_78[uVar5] = 0xcc00;
        }
        else {
          if ((cVar1 != '\0') && (cVar1 != '\x04')) {
            return;
          }
          local_78[uVar5] = DAT_0800da20;
        }
      }
    }
    else {
      local_78[uVar5] = DAT_0800da0c;
    }
    uVar5 = uVar5 + 1 & 0xff;
  } while( true );
}

// ===== 0800d0b8 Ui_SelectChannel2

void Ui_SelectChannel2(uint param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined1 uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined4 auStack_274 [127];
  undefined4 local_78 [25];
  
  GUI_SetFont(*DAT_0800d534);
  iVar3 = DAT_0800da10;
  uVar5 = 0;
  do {
    uVar7 = *(uint *)(DAT_0800da10 + 0x38);
    if ((uint)*(byte *)(DAT_0800da10 + 0x16) << 3 <= uVar5) {
      iVar6 = 1 << (param_1 & 0xff);
      *(int *)(DAT_0800da10 + 0x54) = iVar6;
      *(int *)(iVar3 + 0x4c) = iVar6;
      *(undefined4 *)(iVar3 + 0x50) = *(undefined4 *)(iVar3 + 0x48);
      *(int *)(iVar3 + 0x48) = iVar6;
      *(undefined1 *)(iVar3 + 0xc) = *(undefined1 *)(iVar3 + 0xb);
      *(undefined1 *)(iVar3 + 0xb) = 7;
      *(undefined1 *)(iVar3 + 6) = 1;
      *(undefined1 *)(iVar3 + 5) = 1;
      *(undefined1 *)(iVar3 + 0xf) = 1;
      *(uint *)(iVar3 + 0x44) = uVar7;
      *(uint *)(iVar3 + 0x40) = uVar7;
      uVar4 = Ui_FirstSelectedChannel();
      *(undefined1 *)(iVar3 + 0x18) = uVar4;
      Ui_DrawRowLabel(local_78[param_1],7);
      uVar4 = Ui_ActiveMaskFrom((*(char *)(iVar3 + 0x18) + '\a') - *(char *)(iVar3 + 0xb));
      *(undefined1 *)(iVar3 + 0x12) = uVar4;
      for (uVar5 = 0; uVar5 < 7; uVar5 = uVar5 + 1) {
        if (((uint)*(byte *)(iVar3 + 0x12) & 1 << (uVar5 & 0xff)) == 0) {
          Ui_DrawEmptyRow(*(undefined4 *)(*(int *)(iVar3 + 0x80) + 8),(int)(char)uVar5);
        }
        else {
          iVar6 = (*(byte *)(iVar3 + 0x18) + uVar5) - (int)*(char *)(iVar3 + 0xb);
          cVar1 = *(char *)(DAT_0800d53c + iVar6 * 0x28 + 0x231);
          if ((((cVar1 == '\x04') || (cVar1 == '\x06')) || (cVar1 == '\f')) ||
             ((cVar1 == '\x0e' || (cVar1 == '\x10')))) {
            Ui_DrawRowNoBattery(local_78[iVar6],uVar5);
          }
          else if (((cVar1 == '\x03') || (cVar1 == '\x05')) ||
                  ((cVar1 == '\v' || ((cVar1 == '\r' || (cVar1 == '\x0f')))))) {
            Ui_DrawChannelRow(local_78[iVar6],uVar5,
                              (*(byte *)(iVar3 + 0x18) + uVar5) - (int)*(char *)(iVar3 + 0xb) & 0xff
                             );
          }
        }
      }
      return;
    }
    if ((int)((uVar7 >> uVar5) << 0x1f) < 0) {
      cVar1 = *(char *)(DAT_0800d7c4 + 0x12);
      if (cVar1 == '\x03') {
        local_78[uVar5] = DAT_0800da14;
      }
      else if (cVar1 == '\x02') {
        local_78[uVar5] = DAT_0800da18;
      }
      else if (cVar1 == '\x01') {
        local_78[uVar5] = DAT_0800da1c;
      }
      else {
        cVar2 = *(char *)(DAT_0800d53c + uVar5 * 0x28 + 0x231);
        if ((cVar2 == '\x04') || (cVar2 == '\x10')) {
          local_78[uVar5] = 0xcc00;
        }
        else {
          if ((cVar1 != '\0') && (cVar1 != '\x04')) {
            return;
          }
          local_78[uVar5] = DAT_0800da20;
        }
      }
    }
    else {
      local_78[uVar5] = DAT_0800da0c;
    }
    uVar5 = uVar5 + 1 & 0xff;
  } while( true );
}

// ===== 0800d232 Ui_DrawChannelList

void Ui_DrawChannelList(void)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined1 uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  char *pcVar10;
  int iVar11;
  char *pcVar12;
  undefined4 auStack_284 [127];
  undefined4 local_88 [25];
  
  GUI_SetFont(*DAT_0800d534);
  iVar3 = DAT_0800da10;
  uVar4 = Ui_FirstSelectedChannel();
  *(undefined1 *)(iVar3 + 0x19) = uVar4;
  Ui_DrawScrollArrows();
  for (uVar5 = 0; uVar5 < (uint)*(byte *)(iVar3 + 0x16) << 3; uVar5 = uVar5 + 1 & 0xff) {
    if ((int)((*(uint *)(iVar3 + 0x38) >> uVar5) << 0x1f) < 0) {
      cVar1 = *(char *)(DAT_0800d7c4 + 0x12);
      if (cVar1 == '\x03') {
        local_88[uVar5] = DAT_0800da14;
      }
      else if (cVar1 == '\x02') {
        local_88[uVar5] = DAT_0800da18;
      }
      else if (cVar1 == '\x01') {
        local_88[uVar5] = DAT_0800da1c;
      }
      else {
        cVar2 = *(char *)(uVar5 * 0x28 + DAT_0800d53c + 0x231);
        if ((cVar2 == '\x04') || (cVar2 == '\x10')) {
          local_88[uVar5] = 0xcc00;
        }
        else {
          if ((cVar1 != '\0') && (cVar1 != '\x04')) {
            return;
          }
          local_88[uVar5] = DAT_0800da20;
        }
      }
    }
    else {
      local_88[uVar5] = DAT_0800da0c;
    }
  }
  uVar4 = Ui_ActiveMaskFrom((*(char *)(iVar3 + 0x19) + '\a') - *(char *)(iVar3 + 0xb));
  *(undefined1 *)(iVar3 + 0x12) = uVar4;
  if (*(char *)(iVar3 + 1) == '\0') {
    if (((*(int *)(iVar3 + 0x50) == 0) || (*(char *)(iVar3 + 2) != '\0')) ||
       ((*(char *)(DAT_0800d53c + 0x610) == '\0' && (*(char *)(DAT_0800d53c + 0x250) != '\0')))) {
      *(undefined1 *)(DAT_0800d53c + 0x610) = *(undefined1 *)(DAT_0800d53c + 0x250);
      for (iVar7 = 0; iVar7 < 8; iVar7 = iVar7 + 1) {
        Ui_DrawEmptyRow(*(undefined4 *)(*(int *)(iVar3 + 0x80) + 8),(int)(char)iVar7);
        *(undefined1 *)(iVar3 + iVar7 + 0x20) = 0;
      }
    }
  }
  else {
    for (uVar5 = 0; iVar7 = DAT_0800d53c, uVar5 < 8; uVar5 = uVar5 + 1 & 0xff) {
      if (((uint)*(byte *)(iVar3 + 0x12) & 1 << uVar5) == 0) {
        if (*(char *)(iVar3 + 0xd) != '\0') {
          Ui_DrawEmptyRow(*(undefined4 *)(*(int *)(iVar3 + 0x80) + 8),(int)(char)uVar5);
        }
      }
      else {
        uVar6 = (uint)*(byte *)(iVar3 + 0x19);
        cVar1 = *(char *)(iVar3 + 0xb);
        uVar8 = (uint)cVar1;
        if (uVar5 == uVar8) {
          cVar1 = *(char *)(iVar3 + uVar6 + 0x20);
          iVar7 = uVar6 * 0x28 + DAT_0800d53c;
          if ((cVar1 != '\0') || (*(char *)(iVar7 + 0x231) != *(char *)(iVar7 + 0x5f1))) {
            if (*(char *)(iVar7 + 0x231) != *(char *)(iVar7 + 0x5f1)) {
              *(char *)(iVar7 + 0x5f1) = *(char *)(iVar7 + 0x231);
            }
            if (cVar1 != '\0') {
              *(undefined1 *)(iVar3 + uVar6 + 0x20) = 0;
            }
            Ui_DrawRowLabel(local_88[uVar6],uVar5);
          }
        }
        else {
          iVar11 = (uVar6 + uVar5) - uVar8;
          iVar9 = DAT_0800d53c + iVar11 * 0x28;
          pcVar12 = (char *)(iVar9 + 0x5f1);
          pcVar10 = (char *)(iVar9 + 0x231);
          if (((*(char *)(iVar9 + 0x236) != *(char *)(iVar9 + 0x5f6)) || (*pcVar10 != *pcVar12)) ||
             (*(char *)(iVar3 + iVar11 + 0x20) != '\0')) {
            if (*(char *)(iVar9 + 0x236) != *(char *)(iVar9 + 0x5f6)) {
              *(char *)(iVar9 + 0x5f6) = *(char *)(iVar9 + 0x236);
            }
            cVar2 = *pcVar10;
            if (cVar2 != *pcVar12) {
              if ((*pcVar12 != '\0') &&
                 (((cVar2 == '\x04' || (cVar2 == '\x06')) ||
                  ((cVar2 == '\x0e' || ((cVar2 == '\f' || (cVar2 == '\x10')))))))) {
                *pcVar12 = cVar2;
                cVar2 = *(char *)(uVar6 * 0x28 + iVar7 + 0x231);
                if ((cVar2 == '\x04') ||
                   ((((cVar2 == '\x06' || (cVar2 == '\f')) || (cVar2 == '\x0e')) ||
                    (cVar2 == '\x10')))) {
                  Ui_DrawRowNoBattery(local_88[uVar6],cVar1);
                }
                else {
                  Ui_DrawChannelRow(local_88[uVar6],cVar1);
                }
                iVar7 = 1 << ((*(byte *)(iVar3 + 0x19) + uVar5) - (int)*(char *)(iVar3 + 0xb) & 0xff
                             );
                *(int *)(iVar3 + 0x54) = iVar7;
                *(int *)(iVar3 + 0x4c) = iVar7;
                *(undefined4 *)(iVar3 + 0x50) = *(undefined4 *)(iVar3 + 0x48);
                *(int *)(iVar3 + 0x48) = iVar7;
                Ui_DrawRowLabel(local_88[(*(byte *)(iVar3 + 0x19) + uVar5) -
                                         (int)*(char *)(iVar3 + 0xb)],uVar5);
                *(char *)(iVar3 + 0xb) = (char)uVar5;
                *(undefined1 *)(iVar3 + 6) = 1;
                *(undefined1 *)(iVar3 + 5) = 1;
                *(undefined1 *)(iVar3 + 0xf) = 1;
                *(undefined4 *)(iVar3 + 0x44) = *(undefined4 *)(iVar3 + 0x38);
                *(undefined4 *)(iVar3 + 0x40) = *(undefined4 *)(iVar3 + 0x38);
                return;
              }
              *pcVar12 = cVar2;
            }
            if (*(char *)(iVar3 + iVar11 + 0x20) != '\0') {
              *(undefined1 *)(iVar3 + iVar11 + 0x20) = 0;
            }
            cVar1 = *pcVar10;
            if (((cVar1 == '\x04') || (cVar1 == '\x06')) ||
               ((cVar1 == '\f' || ((cVar1 == '\x0e' || (cVar1 == '\x10')))))) {
              Ui_DrawRowNoBattery(local_88[iVar11],uVar5);
            }
            else if ((((cVar1 == '\x03') || (cVar1 == '\x05')) || (cVar1 == '\v')) ||
                    ((cVar1 == '\r' || (cVar1 == '\x0f')))) {
              Ui_DrawChannelRow(local_88[iVar11],uVar5,(uVar6 + uVar5) - uVar8 & 0xff);
            }
          }
        }
      }
    }
    *(undefined1 *)(iVar3 + 0xd) = 0;
  }
  return;
}

// ===== 0800d540 Ui_DrawChannelListCompact

void Ui_DrawChannelListCompact(void)

{
  char cVar1;
  char *pcVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined4 auStack_26c [127];
  undefined4 local_70 [24];
  
  pcVar2 = DAT_0800da10;
  if (DAT_0800da10[1] == '\0') {
    if (*DAT_0800da10 != '\0') {
      for (uVar7 = 0; uVar7 < 8; uVar7 = uVar7 + 1) {
        Ui_DrawEmptyRow(*(undefined4 *)(*(int *)(pcVar2 + 0x80) + 8),(int)(char)uVar7);
      }
    }
  }
  else {
    GUI_SetFont(*DAT_0800e208);
    cVar3 = Ui_FirstSelectedChannel();
    pcVar2[0x1a] = cVar3;
    cVar3 = Ui_FirstCursorChannel();
    pcVar2[0x1b] = cVar3;
    Ui_DrawScrollArrows();
    for (uVar7 = 0; uVar7 < (uint)(byte)pcVar2[0x16] << 3; uVar7 = uVar7 + 1 & 0xff) {
      if ((int)((*(uint *)(pcVar2 + 0x38) >> uVar7) << 0x1f) < 0) {
        cVar3 = *(char *)(DAT_0800d7c4 + 0x12);
        if (cVar3 == '\x03') {
          local_70[uVar7] = DAT_0800da14;
        }
        else if (cVar3 == '\x02') {
          local_70[uVar7] = DAT_0800da18;
        }
        else if (cVar3 == '\x01') {
          local_70[uVar7] = DAT_0800da1c;
        }
        else {
          cVar1 = *(char *)(DAT_0800e20c + uVar7 * 0x28 + 0x231);
          if ((cVar1 == '\x04') || (cVar1 == '\x10')) {
            local_70[uVar7] = 0xcc00;
          }
          else {
            if ((cVar3 != '\0') && (cVar3 != '\x04')) {
              return;
            }
            local_70[uVar7] = DAT_0800da20;
          }
        }
      }
      else {
        local_70[uVar7] = DAT_0800da0c;
      }
    }
    cVar3 = Ui_ActiveMaskFrom((pcVar2[0x1a] + '\a') - pcVar2[0xb]);
    pcVar2[0x12] = cVar3;
    for (uVar7 = 0; uVar7 < 8; uVar7 = uVar7 + 1 & 0xff) {
      if (((uint)(byte)pcVar2[0x12] & 1 << uVar7) == 0) {
        Ui_DrawEmptyRow(*(undefined4 *)(*(int *)(pcVar2 + 0x80) + 8),(int)(char)uVar7);
      }
      else {
        iVar4 = Board_IsSingle();
        if ((iVar4 == 0) || (iVar4 = SlaveUpdate_GetSlaveCount(), 1 < iVar4)) {
          if (((int)pcVar2[0xb] - 1U < 6) && (*pcVar2 == '\0')) {
            Ui_DrawRowLabel(local_70[(byte)pcVar2[0x1a]],pcVar2[0xb]);
            pcVar2[(byte)pcVar2[0x1a] + 0x20] = '\0';
            cVar3 = *(char *)(DAT_0800e20c + (uint)(byte)pcVar2[0x1b] * 0x28 + 0x231);
            goto joined_r0x0800d6da;
          }
        }
        else if (((byte)pcVar2[0xb] < 8) && (*pcVar2 == '\0')) {
          Ui_DrawRowLabel(local_70[(byte)pcVar2[0x1a]],pcVar2[0xb]);
          cVar3 = *(char *)(DAT_0800e20c + (uint)(byte)pcVar2[0x1b] * 0x28 + 0x231);
joined_r0x0800d6da:
          if (cVar3 != '\x04') {
            cVar3 = *(char *)(DAT_0800e20c + (uint)(byte)pcVar2[0x1b] * 0x28 + 0x231);
            if ((((cVar3 != '\x06') && (cVar3 != '\f')) && (cVar3 != '\x0e')) && (cVar3 != '\x10'))
            {
              Ui_DrawChannelRow(local_70[(byte)pcVar2[0x1b]],pcVar2[0xc]);
              goto LAB_0800d71e;
            }
          }
          Ui_DrawRowNoBattery(local_70[(byte)pcVar2[0x1b]],pcVar2[0xc]);
LAB_0800d71e:
          pcVar2[(byte)pcVar2[0x1b] + 0x20] = '\0';
          return;
        }
        uVar5 = (uint)(byte)pcVar2[0x1a];
        uVar6 = (uint)pcVar2[0xb];
        if (uVar7 == uVar6) {
          Ui_DrawRowLabel(local_70[uVar5],uVar7);
          pcVar2[(byte)pcVar2[0x1a] + 0x20] = '\0';
        }
        else {
          iVar4 = (uVar5 + uVar7) - uVar6;
          cVar3 = *(char *)(DAT_0800e20c + iVar4 * 0x28 + 0x231);
          if (((cVar3 == '\x04') || (cVar3 == '\x06')) ||
             ((cVar3 == '\f' || ((cVar3 == '\x0e' || (cVar3 == '\x10')))))) {
            Ui_DrawRowNoBattery(local_70[iVar4],uVar7);
            pcVar2[(((byte)pcVar2[0x1a] + uVar7) - (int)pcVar2[0xb]) + 0x20] = '\0';
          }
          else {
            Ui_DrawChannelRow(local_70[iVar4],uVar7,(uVar5 + uVar7) - uVar6 & 0xff);
            pcVar2[(((byte)pcVar2[0x1a] + uVar7) - (int)pcVar2[0xb]) + 0x20] = '\0';
          }
        }
      }
    }
  }
  return;
}

// ===== 0800d7c8 Ui_DrawCursor

undefined8
Ui_DrawCursor(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  short local_10;
  short local_e;
  short local_c;
  short local_a;
  
  local_a = (short)((uint)param_4 >> 0x10);
  local_e = (short)((uint)param_3 >> 0x10);
  local_10 = 0x22;
  local_c = 0x26;
  Ui_DrawScrollArrows();
  iVar1 = DAT_0800da10;
  if (*(char *)(DAT_0800da10 + 1) == '\0') {
    local_e = 0x17;
    local_a = *(char *)(DAT_0800da10 + 0xb) * 0x23 + 0x34;
    GUI_DrawWithColor(&local_10,*(undefined4 *)(*(int *)(DAT_0800da10 + 0x80) + 4));
    local_10 = local_10 + 2;
    local_c = local_c + -2;
    GUI_SetColor(**(undefined4 **)(iVar1 + 0x80));
    GUI_SetBkColor(*(undefined4 *)(*(int *)(iVar1 + 0x80) + 4));
    GUI_ClearRect((int)local_10,(int)local_e,(int)local_c,(int)local_a);
    return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
  }
  if ((*(char *)(DAT_0800da10 + 5) != '\0') && (*(char *)(DAT_0800da10 + 6) != '\0')) {
    local_e = 0x17;
    local_a = 0x129;
    GUI_DrawWithColor(&local_10,*(undefined4 *)(*(int *)(DAT_0800da10 + 0x80) + 4));
    local_10 = local_10 + 2;
    local_c = local_c + -2;
    GUI_SetColor(**(undefined4 **)(iVar1 + 0x80));
    GUI_SetBkColor(*(undefined4 *)(*(int *)(iVar1 + 0x80) + 4));
    GUI_ClearRect((int)local_10,(int)local_e,(int)local_c,(int)local_a);
    local_10 = local_10 + -2;
    local_c = local_c + 2;
    local_a = *(char *)(iVar1 + 0xb) * 0x23;
    local_e = local_a + 0x17;
    local_a = local_a + 0x34;
    GUI_DrawWithColor(&local_10,DAT_0800e6c0);
    *(undefined1 *)(iVar1 + 5) = 0;
    *(undefined1 *)(iVar1 + 6) = 0;
  }
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800d8de Ui_DrawCursorCompact

undefined8
Ui_DrawCursorCompact(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  short local_10;
  short local_e;
  short local_c;
  short local_a;
  
  local_a = (short)((uint)param_4 >> 0x10);
  local_e = (short)((uint)param_3 >> 0x10);
  local_10 = 0x22;
  local_c = 0x26;
  Ui_DrawScrollArrows();
  iVar1 = DAT_0800da10;
  if (*(char *)(DAT_0800da10 + 1) != '\0') {
    local_e = 0x17;
    local_a = 0x129;
    GUI_DrawWithColor(&local_10,*(undefined4 *)(*(int *)(DAT_0800da10 + 0x80) + 4));
    local_10 = local_10 + 2;
    local_c = local_c + -2;
    GUI_SetColor(**(undefined4 **)(iVar1 + 0x80));
    GUI_SetBkColor(*(undefined4 *)(*(int *)(iVar1 + 0x80) + 4));
    GUI_ClearRect((int)local_10,(int)local_e,(int)local_c,(int)local_a);
    local_10 = local_10 + -2;
    local_c = local_c + 2;
    local_a = *(char *)(iVar1 + 0xb) * 0x23;
    local_e = local_a + 0x17;
    local_a = local_a + 0x34;
    GUI_DrawWithColor(&local_10,DAT_0800e6c0);
  }
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800d988 Ui_DrawHeader

undefined8 Ui_DrawHeader(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  
  GUI_SetFont(*DAT_0800e624);
  local_14 = 0xf0;
  local_16 = 0;
  local_12 = 0x1d;
  GUI_SetColor(DAT_0800e628);
  iVar1 = DAT_0800da10;
  GUI_SetBkColor(*(undefined4 *)(*(int *)(DAT_0800da10 + 0x80) + 0x14));
  iVar2 = Ui_FirstCursorChannel();
  *(char *)(iVar1 + 0x1c) = (char)iVar2;
  iVar3 = Ui_FirstSelectedChannel();
  *(char *)(iVar1 + 0x1d) = (char)iVar3;
  if ((*(char *)(iVar1 + 1) != '\0') &&
     (uVar4 = (uint)*(byte *)(iVar3 * 0x28 + DAT_0800e7a0 + 0x232),
     *(byte *)(iVar2 * 0x28 + DAT_0800e7a0 + 0x232) != uVar4)) {
    local_18 = 0x33;
    local_14 = 0x7e;
    Text_DrawInRect(*(undefined4 *)(iVar1 + uVar4 * 4 + 0x58),&local_18,0xc);
  }
  return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
}

// ===== 0800da24 Ui_DrawStatusBar

undefined8
Ui_DrawStatusBar(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  char *pcVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined2 local_18;
  short local_16;
  undefined2 local_14;
  short local_12;
  
  local_14 = (undefined2)param_4;
  local_12 = (short)((uint)param_4 >> 0x10);
  local_18 = (undefined2)param_3;
  local_16 = (short)((uint)param_3 >> 0x10);
  WM_GetClientRect(&local_18);
  GUI_SetFont(*DAT_0800e624);
  local_12 = local_16 + 0x1d;
  GUI_SetColor(DAT_0800e628);
  pcVar2 = DAT_0800e6f4;
  GUI_SetBkColor(*(undefined4 *)(*(int *)(DAT_0800e6f4 + 0x80) + 0x14));
  iVar5 = DAT_0800e6f8;
  if (pcVar2[1] == '\0') {
    if (((*pcVar2 != '\0') || (*(int *)(pcVar2 + 0x50) == 0)) || (pcVar2[2] != '\0')) {
      if (pcVar2[2] == '\0') {
        local_18 = 0x29;
        local_14 = 0x7e;
        GUI_DrawWithColor(&local_18,*(undefined4 *)(*(int *)(pcVar2 + 0x80) + 0x14));
        local_18 = 0x33;
        local_14 = 0x7e;
        if (*(char *)(iVar5 + 0x13) != '\0') {
          iVar5 = Charger_ModeToSlaveMode();
          Text_DrawInRect(*(undefined4 *)(pcVar2 + iVar5 * 4 + 0x58),&local_18,0xc);
          return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
        }
        uVar4 = Lang_GetString(0xd);
        uVar3 = DAT_0800e6fc;
        sprintf(DAT_0800e6fc,&DAT_0800dd84,uVar4);
        Text_DrawInRect(uVar3,&local_18,0xc);
      }
      else if (*(char *)(DAT_0800e6f8 + 0x13) == '\0') {
        local_18 = 0x29;
        local_14 = 0x7e;
        GUI_DrawWithColor(&local_18,*(undefined4 *)(*(int *)(pcVar2 + 0x80) + 0x14));
        local_18 = 0x33;
        local_14 = 0x7e;
        uVar4 = Lang_GetString(0xd);
        uVar3 = DAT_0800e6fc;
        sprintf(DAT_0800e6fc,&DAT_0800dd84,uVar4);
        Text_DrawAligned(uVar3,&local_18,0xc);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
    }
  }
  else {
    for (uVar7 = 0; uVar7 < (uint)(byte)pcVar2[0x16] << 3; uVar7 = uVar7 + 1 & 0xff) {
      if ((int)((*(uint *)(pcVar2 + 0x48) >> uVar7) << 0x1f) < 0) {
        cVar1 = *(char *)(iVar5 + 0x12);
        if (cVar1 == '\x03') {
          if ((*pcVar2 != '\0') || (*(int *)(pcVar2 + 0x50) == 0)) {
            pcVar2[8] = '\0';
            pcVar2[7] = '\0';
            local_18 = 0x29;
            local_14 = 0x7e;
            GUI_DrawWithColor(&local_18,*(undefined4 *)(*(int *)(pcVar2 + 0x80) + 0x14));
            local_18 = 0x33;
            local_14 = 0x7e;
            if (*(char *)(iVar5 + 0x13) == '\0') {
LAB_0800dd24:
              local_14 = 0x7e;
              local_18 = 0x33;
              Text_DrawAligned(*(undefined4 *)
                                (pcVar2 + (uint)*(byte *)(DAT_0800e7a0 + uVar7 * 0x28 + 0x232) * 4 +
                                          0x58),&local_18,0xc);
            }
            else {
              iVar6 = Charger_ModeToSlaveMode();
              Text_DrawAligned(*(undefined4 *)(pcVar2 + iVar6 * 4 + 0x58),&local_18,0xc);
            }
          }
        }
        else if (cVar1 == '\x02') {
          if ((*pcVar2 != '\0') || (*(int *)(pcVar2 + 0x50) == 0)) {
            pcVar2[8] = '\0';
            pcVar2[7] = '\0';
            local_18 = 0x29;
            local_14 = 0x7e;
            GUI_DrawWithColor(&local_18,*(undefined4 *)(*(int *)(pcVar2 + 0x80) + 0x14));
            local_18 = 0x33;
            local_14 = 0x7e;
            if (*(char *)(iVar5 + 0x13) == '\0') goto LAB_0800dd24;
            iVar6 = Charger_ModeToSlaveMode();
            Text_DrawAligned(*(undefined4 *)(pcVar2 + iVar6 * 4 + 0x58),&local_18,0xc);
          }
        }
        else if ((cVar1 == '\0') || (cVar1 == '\x04')) {
          if (((*pcVar2 != '\0') || (*(int *)(pcVar2 + 0x50) == 0)) ||
             (pcVar2[8] != '\0' || pcVar2[0xe] != '\0')) {
            if (*pcVar2 == '\0') {
              if (pcVar2[8] != '\0' || pcVar2[0xe] != '\0') {
                pcVar2[8] = '\0';
                pcVar2[7] = '\0';
                pcVar2[0xe] = '\0';
                if (*(char *)(iVar5 + 0x13) == '\0') {
                  local_18 = 0x29;
                  local_14 = 0x7e;
                  GUI_DrawWithColor(&local_18,*(undefined4 *)(*(int *)(pcVar2 + 0x80) + 0x14));
                  local_18 = 0x33;
                  local_14 = 0x7e;
                  uVar7 = (uint)*(byte *)(DAT_0800e7a0 + uVar7 * 0x28 + 0x232);
                  if (uVar7 == 0) {
                    uVar4 = Lang_GetString(0xd);
                    uVar3 = DAT_0800e6fc;
                    sprintf(DAT_0800e6fc,&DAT_0800dd84,uVar4);
                    Text_DrawInRect(uVar3,&local_18,0xc);
                    return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
                  }
                  Text_DrawAligned(*(undefined4 *)(pcVar2 + uVar7 * 4 + 0x58),&local_18,0xc);
                  return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
                }
                break;
              }
            }
            else {
              local_18 = 0x29;
              local_14 = 0x7e;
              GUI_DrawWithColor(&local_18,*(undefined4 *)(*(int *)(pcVar2 + 0x80) + 0x14));
              local_18 = 0x33;
              local_14 = 0x7e;
              if (*(char *)(iVar5 + 0x13) == '\0') goto LAB_0800dd24;
              iVar6 = Charger_ModeToSlaveMode();
              Text_DrawAligned(*(undefined4 *)(pcVar2 + iVar6 * 4 + 0x58),&local_18,0xc);
            }
          }
        }
        else if ((cVar1 == '\x01') && ((*pcVar2 != '\0' || (*(int *)(pcVar2 + 0x50) == 0)))) {
          pcVar2[8] = '\0';
          pcVar2[7] = '\0';
          local_18 = 0x29;
          local_14 = 0x7e;
          GUI_DrawWithColor(&local_18,*(undefined4 *)(*(int *)(pcVar2 + 0x80) + 0x14));
          local_18 = 0x33;
          local_14 = 0x7e;
          if (*(char *)(iVar5 + 0x13) == '\0') goto LAB_0800dd24;
          iVar6 = Charger_ModeToSlaveMode();
          Text_DrawAligned(*(undefined4 *)(pcVar2 + iVar6 * 4 + 0x58),&local_18,0xc);
        }
      }
    }
  }
  return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
}

// ===== 0800dd44 Ui_ClearValueBox

undefined8 Ui_ClearValueBox(void)

{
  undefined2 local_10;
  undefined2 local_e;
  short local_c;
  short local_a;
  
  local_10 = 0x5a;
  local_c = *DAT_0800e7a4 + 0x5a;
  local_e = 0x8c;
  local_a = *(short *)(DAT_0800e7a8 + 2) + DAT_0800e7a4[1] + 0x8e;
  GUI_DrawWithColor(&local_10,0xffffff);
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800dd88 Ui_DrawChannelDetail

/* capacity, energy, power texts */

void Ui_DrawChannelDetail(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  char *pcVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  short sVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  undefined4 uVar12;
  uint uVar13;
  int iVar14;
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 auStack_38 [24];
  
  GUI_SetFont(*DAT_0800e624);
  uVar7 = DAT_0800e7cc;
  uVar6 = DAT_0800e7c4;
  uVar9 = DAT_0800e7bc;
  uVar5 = DAT_0800e7b0;
  iVar11 = DAT_0800e6f8;
  sVar8 = *DAT_0800e7ac;
  local_40 = 0x10e0038;
  sVar1 = DAT_0800e7ac[1];
  local_3c = CONCAT22(sVar1 + 0x10d,sVar8 + 0x37);
  switch(*(undefined1 *)(DAT_0800e6f8 + 0x12)) {
  case 0:
    iVar14 = Ui_CountFinishedChannels();
    if (iVar14 == 0) {
      uVar9 = DAT_0800e7b0;
    }
    else {
      uVar9 = 0xcc00;
    }
    if (*(char *)(iVar11 + 0x10) == '\0') {
      __aeabi_memcpy4(auStack_38,DAT_0800e7b8,0x14);
      uVar12 = 0x10;
    }
    else {
      __aeabi_memcpy4(auStack_38,DAT_0800e7b4,0x14);
      uVar12 = 0x10;
    }
    break;
  case 1:
    __aeabi_memcpy4(auStack_38,DAT_0800e7c0,0x14);
    uVar12 = 0x12;
    break;
  case 2:
    __aeabi_memcpy4(auStack_38,DAT_0800e7c8,0x14);
    uVar12 = 0x31;
    uVar9 = uVar6;
    break;
  case 3:
    __aeabi_memcpy4(auStack_38,DAT_0800e7d0,0x14);
    uVar12 = 0x32;
    uVar9 = uVar7;
    break;
  default:
    __aeabi_memcpy4(auStack_38,DAT_0800e7b8,0x14);
    uVar12 = 0x10;
    uVar9 = uVar5;
  }
  uVar5 = DAT_0800e7d4;
  Ui_BuildGradient(uVar9,DAT_0800e7d4);
  Text_DrawWrapped(&local_40,auStack_38,0xc);
  local_40 = CONCAT22(local_3c._2_2_ + 10,(undefined2)local_40);
  local_3c = CONCAT22(sVar1 + local_3c._2_2_ + 10 + -1,(short)local_3c);
  Ui_BuildGradient(DAT_0800e7d8,uVar5);
  Text_DrawWrapped(&local_40,DAT_0800e7dc,0xc);
  pcVar4 = DAT_0800e6f4;
  GUI_SetColor(*(undefined4 *)(*(int *)(DAT_0800e6f4 + 0x80) + 0x18));
  GUI_SetBkColor(*(undefined4 *)(*(int *)(pcVar4 + 0x80) + 0x10));
  local_40 = 0x10e0051;
  local_3c._2_2_ = sVar1 + 0x10f;
  local_3c._0_2_ = 0xf0;
  uVar3 = *(ushort *)(iVar11 + 0x14);
  uVar9 = Lang_GetString(uVar12);
  uVar5 = DAT_0800e6fc;
  sprintf(DAT_0800e6fc,s__s____d__dA_0800e83c,uVar9,*(ushort *)(iVar11 + 0x14) / 1000,
          ((uint)uVar3 % 1000) / 100);
  Text_DrawAligned(uVar5,&local_40,0xc);
  iVar14 = DAT_0800e20c;
  local_40 = CONCAT22(local_3c._2_2_ + 8,(undefined2)local_40);
  local_3c = CONCAT22(sVar1 + local_3c._2_2_ + 8 + -1,(short)local_3c + -0x28);
  iVar10 = *(int *)(DAT_0800e20c + 0x1c);
  if ((*(int *)(DAT_0800e20c + 0x20) != iVar10) || (*pcVar4 != '\0')) {
    *(int *)(DAT_0800e20c + 0x20) = iVar10;
    sprintf(uVar5,s__d__dV____d__dW_0800e848,(iVar10 + 0x32U) / 1000,((iVar10 + 0x32U) % 1000) / 100
            ,*(uint *)(iVar11 + 0x18) / 1000,(*(uint *)(iVar11 + 0x18) % 1000) / 100);
    Text_DrawAligned(uVar5,&local_40,0xc);
  }
  if (pcVar4[1] == '\0') {
    WM_GetClientRect(&local_40);
    local_40 = 0x1e0029;
    if (pcVar4[9] != '\0') {
      local_3c = CONCAT22(0x104,(short)local_3c);
      GUI_DrawWithColor(&local_40,0xffffff);
      pcVar4[9] = '\0';
      local_40 = 0x8c005a;
      local_3c = CONCAT22(DAT_0800e7a4[1] + 0x89,*DAT_0800e7a4 + 0x57);
      Ui_DrawGradientText(0x8c005a,local_3c,*(undefined4 *)(*(int *)(pcVar4 + 0x80) + 0x10),
                          *(undefined4 *)(*(int *)(pcVar4 + 0x80) + 0x10),0xffffff);
    }
  }
  else {
    if (pcVar4[10] != '\0') {
      pcVar4[10] = '\0';
      Ui_ClearValueBox();
    }
    for (uVar13 = 0; uVar13 < (uint)(byte)pcVar4[0x16] << 3; uVar13 = uVar13 + 1 & 0xff) {
      if ((int)((*(uint *)(pcVar4 + 0x48) >> uVar13) << 0x1f) < 0) {
        local_40 = 0x2d0038;
        local_3c = CONCAT22(sVar1 + 0x2c,sVar8 + 0x37);
        Ui_BuildGradient(DAT_0800e7e0,0xffffff);
        Text_DrawWrapped(&local_40,DAT_0800e7e4,0xc);
        local_3c = CONCAT22(sVar1 + local_40._2_2_ + 0x1e + -1,(short)local_3c);
        local_40._2_2_ = local_40._2_2_ + 0x1e;
        Ui_BuildGradient(DAT_0800e7e8,0xffffff);
        Text_DrawWrapped(&local_40,DAT_0800e7ec,0xc);
        local_40._2_2_ = local_40._2_2_ + 0x1e;
        local_3c = CONCAT22(sVar1 + local_40._2_2_ + -1,(short)local_3c);
        Ui_BuildGradient(DAT_0800e7f0,0xffffff);
        Text_DrawWrapped(&local_40,DAT_0800e7f4,0xc);
        local_40._2_2_ = local_40._2_2_ + 0x1e;
        local_3c = CONCAT22(sVar1 + local_40._2_2_ + -1,(short)local_3c);
        Ui_BuildGradient(DAT_0800e7f8,0xffffff);
        Text_DrawWrapped(&local_40,DAT_0800e7fc,0xc);
        GUI_SetBkColor(0xffffff);
        local_40 = 0x2d0051;
        local_3c = CONCAT22(sVar1 + 0x2c,0xf0);
        iVar14 = iVar14 + uVar13 * 0x28;
        if (*(int *)(iVar14 + 0x248) < 0) {
          if (*(char *)(iVar14 + 0x231) != '\x06') {
            uVar9 = abs(*(undefined4 *)(iVar14 + 0x248));
            sprintf(uVar5,s___dmAh____d___0800e870,uVar9,*(undefined1 *)(iVar14 + 0x236));
            goto LAB_0800e15c;
          }
        }
        else {
          cVar2 = *(char *)(iVar14 + 0x231);
          if ((((cVar2 != '\x04') && (cVar2 != '\f')) && (cVar2 != '\x0e')) && (cVar2 != '\x10')) {
            sprintf(uVar5,s__dmAh____d___0800e860,*(undefined4 *)(iVar14 + 0x248),
                    *(undefined1 *)(iVar14 + 0x236));
            goto LAB_0800e15c;
          }
        }
        sprintf(uVar5,s__dmAh_0800e858,*(undefined4 *)(iVar14 + 0x248));
LAB_0800e15c:
        Text_DrawAligned(uVar5,&local_40,0xc);
        local_3c = CONCAT22(sVar1 + local_40._2_2_ + 0x1e + -1,(short)local_3c);
        local_40._2_2_ = local_40._2_2_ + 0x1e;
        Ui_DrawElapsedTime(uVar13,&local_40);
        local_40._2_2_ = local_40._2_2_ + 0x1e;
        local_3c = CONCAT22(sVar1 + local_40._2_2_ + -1,(short)local_3c);
        iVar11 = abs((int)*(short *)(iVar14 + 0x23a));
        if (iVar11 < 0x32) {
          Ui_DrawVoltage(uVar13,&local_40);
        }
        else {
          Ui_DrawVoltageCurrent();
        }
        sVar8 = local_40._2_2_ + 0x1e;
        local_40 = CONCAT22(sVar8,(undefined2)local_40);
        local_3c = CONCAT22(sVar1 + sVar8 + -1,(short)local_3c);
        if (*(short *)(iVar14 + 0x23e) == 0) {
          sprintf(uVar5,&DAT_0800e88c,*(undefined1 *)(iVar14 + 0x234));
        }
        else {
          sprintf(uVar5,s__dm_s___d_s_0800e880,*(undefined2 *)(iVar14 + 0x23e),&DAT_0800e214,
                  *(undefined1 *)(iVar14 + 0x234),&DAT_0800e210);
        }
        Text_DrawAligned(uVar5,&local_40,0xc);
        return;
      }
    }
  }
  return;
}

// ===== 0800e218 Ui_DrawSummaryBars

void Ui_DrawSummaryBars(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  ushort uVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  undefined4 uVar12;
  undefined4 local_98;
  undefined4 local_94;
  char local_90 [4];
  uint local_8c;
  undefined4 local_88 [25];
  
  local_90[0] = '\0';
  local_90[1] = '\0';
  local_90[2] = '\0';
  local_90[3] = '\0';
  local_8c = 0;
  GUI_SetFont(*DAT_0800e800);
  iVar9 = DAT_0800e6f4;
  uVar10 = 0;
  do {
    if ((uint)*(byte *)(DAT_0800e6f4 + 0x16) << 3 <= uVar10) {
      for (uVar10 = 0; uVar10 < (uint)*(byte *)(iVar9 + 0x16) << 3; uVar10 = uVar10 + 1 & 0xff) {
        sVar6 = (short)((int)uVar10 >> 2);
        if ((int)((*(uint *)(iVar9 + 0x38) >> uVar10) << 0x1f) < 0) {
          uVar8 = (short)uVar10 + sVar6 * -4 & 0xff;
          iVar11 = uVar10 * 0x28 + DAT_0800e7a0;
          cVar2 = *(char *)(iVar11 + 0x231);
          if (((cVar2 == '\x04') || (cVar2 == '\x06')) ||
             ((cVar2 == '\f' || ((cVar2 == '\x0e' || (cVar2 == '\x10')))))) {
            sVar5 = uVar8 * 0x37;
            local_94._0_2_ = sVar5 + 0x34;
            sVar6 = sVar6 * 0x32;
            local_98 = CONCAT22(sVar6 + 0x13,sVar5 + 0x17);
            local_94._2_2_ = sVar6 + 0x30;
            uVar12 = local_88[uVar10];
            GUI_DrawWithColor(&local_98,uVar12);
            GUI_SetColor(0xffffff);
            GUI_SetBkColor(uVar12);
            Text_DrawWrapped(&local_98,DAT_0800e808,0xe);
            GUI_SetColor(0xffffff);
            GUI_SetBkColor(DAT_0800e80c);
            local_98 = CONCAT22(local_94._2_2_,(undefined2)local_98);
            local_94 = CONCAT22(sVar6 + 0x45,(short)local_94);
            GUI_DispStringInRect(*(undefined4 *)(DAT_0800e810 + uVar10 * 4),&local_98,0xe);
          }
          else {
            sVar5 = uVar8 * 0x37;
            local_94._0_2_ = sVar5 + 0x34;
            sVar6 = sVar6 * 0x32;
            local_98 = CONCAT22(sVar6 + 0x13,sVar5 + 0x17);
            local_94._2_2_ = sVar6 + 0x30;
            uVar12 = local_88[uVar10];
            GUI_DrawWithColor(&local_98,uVar12);
            GUI_SetColor(0xffffff);
            GUI_SetBkColor(DAT_0800e80c);
            local_98 = CONCAT22(local_94._2_2_,(undefined2)local_98);
            local_94 = CONCAT22(sVar6 + 0x45,(short)local_94);
            GUI_DispStringInRect(*(undefined4 *)(DAT_0800e810 + uVar10 * 4),&local_98,0xe);
            bVar3 = *(byte *)(iVar11 + 0x236);
            if (bVar3 != 0) {
              local_90[0] = 1;
            }
            if (0x14 < bVar3) {
              local_90[1] = 1;
            }
            if (0x2d < bVar3) {
              local_90[2] = 1;
            }
            if (0x4b < bVar3) {
              local_90[3] = 1;
            }
            if (0x5f < bVar3) {
              local_8c = CONCAT31(local_8c._1_3_,1);
            }
            for (iVar11 = 0; iVar11 < 5; iVar11 = iVar11 + 1) {
              sVar7 = (short)iVar11 * 5 + sVar5;
              sVar4 = sVar7 + 0x1a;
              sVar7 = sVar7 + 0x1d;
              if (local_90[iVar11] == '\0') {
                local_98 = CONCAT22(sVar6 + 0x1d,sVar4);
                local_94 = CONCAT22(sVar6 + 0x1f,sVar7);
                GUI_DrawWithColor(&local_98,0xffffff);
              }
              else {
                local_98 = CONCAT22(sVar6 + 0x19,sVar4);
                local_94 = CONCAT22(sVar6 + 0x1f,sVar7);
                GUI_DrawWithColor(&local_98,0xffffff);
              }
            }
            local_90[0] = '\0';
            local_90[1] = '\0';
            local_90[2] = '\0';
            local_90[3] = '\0';
            local_8c = local_8c & 0xffffff00;
            local_98 = CONCAT22(local_94._2_2_ + 5,sVar5 + 0x17);
            local_94 = CONCAT22(sVar6 + 0x2f,sVar5 + 0x34);
            Ui_DrawPercentText(uVar12,local_98,local_94,uVar10);
          }
        }
        else {
          sVar5 = ((short)uVar10 + sVar6 * -4 & 0xffU) * 0x37;
          local_94._0_2_ = sVar5 + 0x34;
          sVar6 = sVar6 * 0x32;
          local_98 = CONCAT22(sVar6 + 0x13,sVar5 + 0x17);
          local_94._2_2_ = sVar6 + 0x30;
          GUI_DrawWithColor(&local_98,DAT_0800e804);
          GUI_SetColor(0xffffff);
          GUI_SetBkColor(DAT_0800e80c);
          local_98 = CONCAT22(local_94._2_2_,(undefined2)local_98);
          local_94 = CONCAT22(sVar6 + 0x45,(short)local_94);
          GUI_DispStringInRect(*(undefined4 *)(DAT_0800e810 + uVar10 * 4),&local_98,0xe);
          for (iVar11 = 0; iVar11 < 5; iVar11 = iVar11 + 1) {
            sVar4 = (short)iVar11 * 5 + sVar5;
            local_98 = CONCAT22(sVar6 + 0x1d,sVar4 + 0x1a);
            local_94 = CONCAT22(sVar6 + 0x1f,sVar4 + 0x1d);
            GUI_DrawWithColor(&local_98,0xffffff);
          }
        }
      }
      return;
    }
    if ((int)((*(uint *)(DAT_0800e6f4 + 0x38) >> uVar10) << 0x1f) < 0) {
      cVar2 = *(char *)(uVar10 * 0x28 + DAT_0800e7a0 + 0x231);
      if (((cVar2 == '\v') || (cVar2 == '\f')) ||
         (cVar1 = *(char *)(DAT_0800e6f8 + 0x12), cVar1 == '\x03')) {
        local_88[uVar10] = DAT_0800e7cc;
      }
      else if (((cVar2 == '\r') || (cVar2 == '\x0e')) || (cVar1 == '\x02')) {
        local_88[uVar10] = DAT_0800e7c4;
      }
      else if ((cVar2 == '\x04') || (cVar2 == '\x10')) {
        local_88[uVar10] = 0xcc00;
      }
      else if ((((cVar2 == '\x03') || (cVar1 == '\0')) || (cVar1 == '\x04')) || (cVar2 == '\x0f')) {
        local_88[uVar10] = DAT_0800e7b0;
      }
      else {
        if (((cVar2 != '\x05') && (cVar2 != '\x06')) && (cVar1 != '\x01')) {
          return;
        }
        local_88[uVar10] = DAT_0800e7bc;
      }
    }
    else {
      local_88[uVar10] = DAT_0800e804;
    }
    uVar10 = uVar10 + 1 & 0xff;
  } while( true );
}

// ===== 0800e5b2 Ui_RedrawSummary

undefined8 Ui_RedrawSummary(void)

{
  undefined8 uStack_10;
  
  WM_GetClientRect(&uStack_10);
  GUI_DrawWithColor(&uStack_10,DAT_0800e80c);
  Ui_DrawSummaryBars();
  return uStack_10;
}

// ===== 0800e5ca Ui_DrawTitle

undefined8 Ui_DrawTitle(void)

{
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  local_10 = 3;
  local_c = 0x1f;
  local_e = 1;
  local_a = 0x16;
  GUI_SetColor(DAT_0800e814);
  GUI_SetBkColor(DAT_0800e80c);
  Text_DrawWrapped(&local_10,DAT_0800e818,0xe);
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800e5fe Ui_ClearTitle

undefined8 Ui_ClearTitle(void)

{
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  local_10 = 3;
  local_c = 0x1f;
  local_e = 1;
  local_a = 0x16;
  GUI_DrawWithColor(&local_10,DAT_0800e80c);
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800e666 Ui_ClearFooter

undefined8 Ui_ClearFooter(void)

{
  undefined2 local_10;
  short local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  local_10 = 3;
  local_c = 0x1f;
  local_a = 0x13b;
  local_e = 0x13b - *(short *)(DAT_0800e81c + 2);
  GUI_DrawWithColor(&local_10,DAT_0800e80c);
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800e694 Ui_HasActiveAbove

longlong Ui_HasActiveAbove(void)

{
  int iVar1;
  int iVar2;
  uint in_r3;
  uint uVar3;
  
  iVar1 = DAT_0800e6f4;
  uVar3 = 0;
  while( true ) {
    iVar2 = Ui_FirstSelectedChannel();
    uVar3 = uVar3 & 0xff;
    if (iVar2 - *(char *)(iVar1 + 0xb) <= (int)uVar3) {
      return (ulonglong)in_r3 << 0x20;
    }
    if ((int)((*(uint *)(iVar1 + 0x38) >> uVar3) << 0x1f) < 0) break;
    uVar3 = uVar3 + 1;
  }
  return CONCAT44(in_r3,1);
}

// ===== 0800e6c4 Ui_HasActiveBelow

undefined4 Ui_HasActiveBelow(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = DAT_0800e6f4;
  iVar2 = Ui_FirstSelectedChannel();
  uVar3 = (iVar2 + 8) - (int)*(char *)(iVar1 + 0xb);
  while( true ) {
    uVar3 = uVar3 & 0xff;
    if ((uint)*(byte *)(iVar1 + 0x16) << 3 <= uVar3) {
      return 0;
    }
    if ((int)((*(uint *)(iVar1 + 0x38) >> uVar3) << 0x1f) < 0) break;
    uVar3 = uVar3 + 1;
  }
  return 1;
}

// ===== 0800e700 Ui_DrawScrollArrows

ulonglong Ui_DrawScrollArrows(void)

{
  int iVar1;
  uint uVar2;
  undefined4 unaff_r7;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined2 local_10;
  short local_e;
  undefined2 local_c;
  undefined2 local_a;
  
  uVar2 = (uint)*(byte *)(DAT_0800e820 + 1);
  if (uVar2 == 0) {
    return (ulonglong)CONCAT14(*(byte *)(DAT_0800e820 + 1),DAT_0800e820);
  }
  if (*(byte *)(DAT_0800e820 + 0x16) < 2) {
LAB_0800e77a:
    return CONCAT44(uVar2,unaff_r7);
  }
  iVar1 = Ui_HasActiveAbove();
  if ((iVar1 == 0) || (iVar1 = Ui_HasActiveBelow(), iVar1 == 0)) {
    iVar1 = Ui_HasActiveAbove();
    if ((iVar1 != 0) || (iVar1 = Ui_HasActiveBelow(), iVar1 == 0)) {
      iVar1 = Ui_HasActiveAbove();
      if ((iVar1 != 0) && (iVar1 = Ui_HasActiveBelow(), iVar1 == 0)) {
        Ui_ClearFooter();
        uVar3 = Ui_DrawTitle(unaff_r7);
        return uVar3;
      }
      uVar4 = Ui_HasActiveAbove();
      uVar2 = (uint)((ulonglong)uVar4 >> 0x20);
      if (((int)uVar4 == 0) &&
         (uVar4 = Ui_HasActiveBelow(), uVar2 = (uint)((ulonglong)uVar4 >> 0x20), (int)uVar4 == 0)) {
        Ui_ClearFooter();
        uVar3 = Ui_ClearTitle(unaff_r7);
        return uVar3;
      }
      goto LAB_0800e77a;
    }
    Ui_ClearTitle();
  }
  else {
    Ui_DrawTitle();
  }
  iVar1 = DAT_0800e81c;
  local_10 = 3;
  local_c = 0x1f;
  local_a = 0x13b;
  local_e = 0x13b - *(short *)(DAT_0800e81c + 2);
  GUI_SetColor(DAT_0800e814);
  GUI_SetBkColor(DAT_0800e80c);
  Text_DrawWrapped(&local_10,iVar1,0xe);
  return CONCAT26(local_a,CONCAT24(local_c,CONCAT22(local_e,local_10)));
}

// ===== 0800e77c Ui_DrawMainScreen

undefined4 Ui_DrawMainScreen(void)

{
  int iVar1;
  undefined4 unaff_r7;
  
  Ui_DrawChannelList();
  Ui_DrawChannelDetail();
  Ui_DrawCursor();
  Ui_DrawStatusBar();
  iVar1 = DAT_0800e820;
  if (*(char *)(DAT_0800e820 + 1) == '\0') {
    *(undefined1 *)(DAT_0800e820 + 0xb) = 0;
    *(undefined1 *)(iVar1 + 0xc) = 0;
  }
  return unaff_r7;
}

// ===== 0800e824 Ui_DrawMainScreenCompact

void Ui_DrawMainScreenCompact(void)

{
  undefined4 unaff_r7;
  
  Ui_DrawChannelListCompact();
  Ui_DrawChannelDetail();
  Ui_DrawCursorCompact();
  Ui_DrawStatusBar(unaff_r7);
  return;
}

// ===== 0800e894 Ui_ClearGradient

void Ui_ClearGradient(void)

{
  memset(DAT_0800ed7c,0xa0,0);
  return;
}

// ===== 0800e8a0 Ui_BuildGradient

/* 15-step palette between two colours */

void Ui_BuildGradient(uint param_1,uint param_2)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  puVar1 = DAT_0800ed80;
  uVar3 = param_2 >> 8 & 0xff;
  uVar4 = param_2 >> 0x10 & 0xff;
  DAT_0800ed80[0xf] = param_2;
  for (iVar2 = 0xe; 0 < iVar2; iVar2 = iVar2 + -1) {
    iVar5 = 0xf - iVar2;
    puVar1[iVar2] =
         (iVar5 * ((int)((param_1 >> 0x10 & 0xff) - uVar4) / 0xf & 0xffU) + uVar4) * 0x10000 &
         0xff0000 |
         (iVar5 * ((int)((param_1 >> 8 & 0xff) - uVar3) / 0xf & 0xffU) + uVar3) * 0x100 & 0xff00 |
         iVar5 * ((int)((param_1 & 0xff) - (param_2 & 0xff)) / 0xf & 0xffU) + (param_2 & 0xff) &
         0xff;
  }
  *puVar1 = param_1;
  return;
}

// ===== 0800e926 Text_GetHeight

/* lines * font height */

longlong Text_GetHeight(char *param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  
  if (param_1 == (char *)0x0) {
    return (ulonglong)param_4 << 0x20;
  }
  iVar2 = GUI_GetFontSizeY();
  while( true ) {
    pcVar4 = param_1 + 1;
    cVar1 = *param_1;
    if (cVar1 == '\0') break;
    param_1 = pcVar4;
    if ((cVar1 == '\n') && (*pcVar4 != '\0')) {
      iVar3 = GUI_GetFontSizeY();
      iVar2 = iVar3 + iVar2;
    }
  }
  return CONCAT44(param_4,iVar2);
}

// ===== 0800e956 Text_StrLen

int Text_StrLen(char *param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != (char *)0x0) {
    while (*param_1 != '\0') {
      iVar1 = iVar1 + 1;
      param_1 = param_1 + 1;
    }
  }
  return iVar1;
}

// ===== 0800e96c Text_DrawInRect

undefined8 Text_DrawInRect(undefined4 param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  short sVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  undefined4 local_20;
  undefined4 local_1c;
  
  local_24 = (short)param_2;
  local_22 = (short)((uint)param_2 >> 0x10);
  local_28 = (short)param_1;
  local_26 = (short)((uint)param_1 >> 0x10);
  local_20 = param_3;
  local_1c = param_4;
  memcpy(&local_28,param_2,8);
  sVar2 = local_24;
  if ((int)(param_3 << 0x1e) < 0) {
    sVar2 = local_28 + (short)(((int)local_24 - (int)local_28) / 2);
    iVar3 = GUI_GetStringDistX(param_1);
    sVar2 = sVar2 - (short)(iVar3 / 2);
  }
  else if ((int)(param_3 << 0x1f) < 0) {
    sVar1 = GUI_GetStringDistX(param_1);
    sVar2 = sVar2 - sVar1;
  }
  else {
    sVar2 = local_28;
  }
  sVar1 = local_22;
  if ((param_3 & 0xc) == 0xc) {
    sVar1 = local_26 + (short)(((int)local_22 - (int)local_26) / 2);
    uVar4 = Text_GetHeight(param_1);
    local_26 = sVar1 - (short)(uVar4 >> 1);
  }
  else if ((int)(param_3 << 0x1d) < 0) {
    local_26 = Text_GetHeight(param_1);
    local_26 = sVar1 - local_26;
  }
  local_28 = sVar2;
  sVar2 = GUI_GetStringDistX(param_1);
  local_24 = sVar2 + local_28 + -1;
  sVar2 = Text_GetHeight(param_1);
  local_22 = sVar2 + local_26 + -1;
  GUI_DispStringInRect(param_1,&local_28,param_3);
  memcpy(&local_20,param_2,8);
  sVar2 = local_28 + -1;
  local_1c._0_2_ = sVar2;
  if (((short)local_20 <= sVar2) && (local_20._2_2_ <= local_1c._2_2_)) {
    uVar5 = GUI_GetBkColor();
    GUI_DrawWithColor(&local_20,uVar5);
  }
  memcpy(&local_20,param_2,8);
  local_20 = CONCAT22(local_20._2_2_,local_24 + 1);
  if (((short)(local_24 + 1) <= (short)local_1c) && (local_20._2_2_ <= local_1c._2_2_)) {
    uVar5 = GUI_GetBkColor();
    GUI_DrawWithColor(&local_20,uVar5);
  }
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 0800eaa0 Text_DrawAligned

void Text_DrawAligned(byte *param_1,short *param_2,uint param_3)

{
  short sVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  byte *pbVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  short local_4c;
  short local_4a;
  short local_48;
  short local_46;
  undefined4 local_44;
  byte local_40;
  byte local_3f;
  byte local_3e;
  byte local_3d;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  iVar9 = 0;
  if ((*param_2 <= param_2[2]) && (param_2[1] <= param_2[3])) {
    GUI_SetClipRect(param_2);
    iVar11 = (int)*param_2;
    iVar7 = (int)param_2[1];
    sVar2 = param_2[2];
    sVar1 = param_2[3];
    if ((int)(param_3 << 0x1e) < 0) {
      iVar3 = GUI_GetStringDistX(param_1);
      iVar11 = (iVar11 + (sVar2 - iVar11) / 2) - iVar3 / 2;
    }
    else if ((int)(param_3 << 0x1f) < 0) {
      iVar11 = GUI_GetStringDistX(param_1);
      iVar11 = sVar2 - iVar11;
    }
    if ((param_3 & 0xc) == 0xc) {
      uVar4 = Text_GetHeight(param_1);
      iVar7 = (iVar7 + (sVar1 - iVar7) / 2) - (uVar4 >> 1);
    }
    else if ((int)(param_3 << 0x1d) < 0) {
      iVar7 = Text_GetHeight(param_1);
      iVar7 = sVar1 - iVar7;
    }
    local_30 = (int)(short)iVar11;
    local_34 = (int)(short)iVar7;
    GUI_GetStringDistX(param_1);
    iVar3 = local_34;
    sVar2 = Text_GetHeight(param_1);
    local_2c = (int)(short)(sVar2 + (short)iVar3 + -1);
    GUI_GotoXY(iVar11,iVar7);
    local_44 = GUI_GetActiveWindow();
    iVar11 = Text_StrLen(param_1);
    for (; 0 < iVar11; iVar11 = iVar11 + -1) {
      memset(&local_40,5,0);
      pbVar8 = param_1 + 1;
      local_40 = *param_1;
      uVar4 = (uint)local_40;
      if ((int)(uVar4 << 0x18) < 0) {
        if ((int)uVar4 >> 5 == 6) {
          local_3f = *pbVar8;
          iVar11 = iVar11 + -1;
          pbVar8 = param_1 + 2;
        }
        else if ((int)uVar4 >> 4 == 0xe) {
          local_3f = *pbVar8;
          local_3e = param_1[2];
          pbVar8 = param_1 + 3;
          iVar11 = iVar11 + -2;
        }
        else if ((int)uVar4 >> 3 == 0x1e) {
          local_3f = *pbVar8;
          local_3e = param_1[2];
          local_3d = param_1[3];
          pbVar8 = param_1 + 4;
          iVar11 = iVar11 + -3;
        }
      }
      iVar7 = GUI_GetStringDistX(&local_40);
      iVar9 = iVar9 + iVar7;
      if (iVar7 != 0) {
        sVar2 = GUI_GetDispPosX();
        iVar10 = (int)sVar2;
        sVar2 = GUI_GetDispPosY();
        iVar12 = (int)sVar2;
        local_38 = (int)(short)iVar7;
        sVar2 = GUI_GetYDistOfFont();
        iVar7 = WM_GetWindowOrgY(local_44);
        iVar3 = WM_GetWindowOrgX(local_44);
        iVar7 = GUI_DrawBitmapEx(iVar3 + iVar10,iVar7 + iVar12,local_38,(int)sVar2,0,DAT_0800ed88,
                                 DAT_0800ed84);
        if (iVar7 != 0) {
          GUI_MEMDEV_Select();
          GUI_FillRect(iVar10,iVar12,local_38 + iVar10 + -1,iVar12 + sVar2 + -1);
        }
        GUI_DispString(&local_40);
        if (iVar7 != 0) {
          iVar3 = WM_GetWindowOrgX(local_44);
          iVar5 = WM_GetWindowOrgY(local_44);
          GUI_MEMDEV_CopyToLCDAt(iVar7,iVar10 + iVar3,iVar12 + iVar5);
          GUI_MEMDEV_Delete(iVar7);
          GUI_MEMDEV_Select(0);
        }
      }
      param_1 = pbVar8;
    }
    sVar2 = (short)iVar9 + (short)local_30;
    memcpy(&local_4c,param_2,8);
    local_48 = (short)local_30 + -1;
    if (local_4c <= local_48) {
      if (local_4a <= local_46) {
        uVar6 = GUI_GetBkColor();
        GUI_DrawWithColor(&local_4c,uVar6);
      }
    }
    memcpy(&local_4c,param_2,8);
    local_4c = sVar2;
    if (sVar2 <= local_48) {
      if (local_4a <= local_46) {
        uVar6 = GUI_GetBkColor();
        GUI_DrawWithColor(&local_4c,uVar6);
      }
    }
    memcpy(&local_4c,param_2,8);
    local_46 = (short)local_34 + -1;
    if (local_4c <= local_48) {
      if (local_4a <= local_46) {
        uVar6 = GUI_GetBkColor();
        GUI_DrawWithColor(&local_4c,uVar6);
      }
    }
    memcpy(&local_4c,param_2,8);
    local_4a = (short)local_2c + 1;
    if (local_4c <= local_48) {
      if (local_4a <= local_46) {
        uVar6 = GUI_GetBkColor();
        GUI_DrawWithColor(&local_4c,uVar6);
      }
    }
    GUI_SetClipRect(0);
  }
  return;
}

// ===== 0800ed8c Text_DrawGradientAligned

undefined8
Text_DrawGradientAligned(undefined4 param_1,short *param_2,uint param_3,undefined4 param_4)

{
  short sVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  short local_28;
  short local_26;
  short local_24;
  short local_22;
  undefined4 local_20;
  undefined4 local_1c;
  
  local_24 = (short)param_2;
  local_22 = (short)((uint)param_2 >> 0x10);
  local_28 = (short)param_1;
  local_26 = (short)((uint)param_1 >> 0x10);
  if ((*param_2 <= param_2[2]) && (param_2[1] <= param_2[3])) {
    local_20 = param_3;
    local_1c = param_4;
    GUI_SetClipRect(param_2);
    memcpy(&local_20,param_2,8);
    sVar2 = (short)local_1c;
    if ((int)(param_3 << 0x1e) < 0) {
      sVar2 = (short)local_20 + (short)(((int)(short)local_1c - (int)(short)local_20) / 2);
      iVar3 = GUI_GetStringDistX(param_1);
      sVar2 = sVar2 - (short)(iVar3 / 2);
    }
    else if ((int)(param_3 << 0x1f) < 0) {
      sVar1 = GUI_GetStringDistX(param_1);
      sVar2 = sVar2 - sVar1;
    }
    else {
      sVar2 = (short)local_20;
    }
    sVar1 = local_1c._2_2_;
    if ((param_3 & 0xc) == 0) {
      if ((int)(param_3 << 0x1d) < 0) {
        local_20._2_2_ = Text_GetHeight(param_1);
        local_20._2_2_ = sVar1 - local_20._2_2_;
      }
    }
    else {
      sVar1 = local_20._2_2_ + (short)(((int)local_1c._2_2_ - (int)local_20._2_2_) / 2);
      uVar4 = Text_GetHeight(param_1);
      local_20._2_2_ = sVar1 - (short)(uVar4 >> 1);
    }
    local_20._0_2_ = sVar2;
    sVar2 = GUI_GetStringDistX(param_1);
    local_1c = CONCAT22(local_1c._2_2_,sVar2 + (short)local_20 + -1);
    sVar2 = Text_GetHeight(param_1);
    local_1c = CONCAT22(sVar2 + local_20._2_2_ + -1,(short)local_1c);
    GUI_DispStringInRectWrap(param_1,&local_20,param_3,1);
    memcpy(&local_28,param_2,8);
    local_24 = (short)local_20 + -1;
    if ((local_28 <= local_24) && (local_26 <= local_22)) {
      uVar5 = GUI_GetBkColor();
      GUI_DrawWithColor(&local_28,uVar5);
    }
    memcpy(&local_28,param_2,8);
    local_28 = (short)local_1c + 1;
    if ((local_28 <= local_24) && (local_26 <= local_22)) {
      uVar5 = GUI_GetBkColor();
      GUI_DrawWithColor(&local_28,uVar5);
    }
    memcpy(&local_28,param_2,8);
    local_22 = local_20._2_2_ + -1;
    if ((local_28 <= local_24) && (local_26 <= local_22)) {
      uVar5 = GUI_GetBkColor();
      GUI_DrawWithColor(&local_28,uVar5);
    }
    memcpy(&local_28,param_2,8);
    local_26 = local_1c._2_2_ + 1;
    if ((local_28 <= local_24) && (local_26 <= local_22)) {
      uVar5 = GUI_GetBkColor();
      GUI_DrawWithColor(&local_28,uVar5);
    }
    GUI_SetClipRect(0);
  }
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 0800ef56 GUI_DrawWithColor

/* sets color, draws, restores */

void GUI_DrawWithColor(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  uVar1 = GUI_GetColor();
  GUI_SetColor(param_2);
  GUI_FillRectEx(param_1);
  GUI_SetColor(uVar1);
  return;
}

// ===== 0800ef78 Text_DrawWrapped

undefined8 Text_DrawWrapped(short *param_1,ushort *param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  local_1c = (short)param_4;
  local_1a = (short)((uint)param_4 >> 0x10);
  local_20 = (short)param_3;
  local_1e = (short)((uint)param_3 >> 0x10);
  iVar7 = (int)param_1[2];
  iVar2 = (int)*param_1;
  if (iVar2 <= iVar7) {
    iVar5 = (int)param_1[1];
    iVar6 = (int)param_1[3];
    if (iVar5 <= iVar6) {
      if (param_3 << 0x1e < 0) {
        iVar2 = (iVar2 + (iVar7 - iVar2) / 2) - (uint)(*param_2 >> 1);
      }
      else if (param_3 << 0x1f < 0) {
        iVar2 = iVar7 - (uint)*param_2;
      }
      if (param_3 << 0x1c < 0) {
        iVar5 = (iVar5 + (iVar6 - iVar5) / 2) - (uint)(param_2[1] >> 1);
      }
      else if (param_3 << 0x1d < 0) {
        iVar5 = iVar6 - (uint)param_2[1];
      }
      sVar3 = *param_2 + (short)iVar2;
      sVar4 = param_2[1] + (short)iVar5;
      GUI_DrawBitmap(param_2,iVar2,iVar5);
      memcpy(&local_20,param_1,8);
      local_1c = (short)iVar2 + -1;
      if (local_20 <= local_1c) {
        if (local_1e <= local_1a) {
          uVar1 = GUI_GetBkColor();
          GUI_DrawWithColor(&local_20,uVar1);
        }
      }
      memcpy(&local_20,param_1,8);
      local_20 = sVar3;
      if (sVar3 <= local_1c) {
        if (local_1e <= local_1a) {
          uVar1 = GUI_GetBkColor();
          GUI_DrawWithColor(&local_20,uVar1);
        }
      }
      memcpy(&local_20,param_1,8);
      local_1a = (short)iVar5 + -1;
      if (local_20 <= local_1c) {
        if (local_1e <= local_1a) {
          uVar1 = GUI_GetBkColor();
          GUI_DrawWithColor(&local_20,uVar1);
        }
      }
      memcpy(&local_20,param_1,8);
      local_1e = sVar4;
      if (local_20 <= local_1c) {
        if (sVar4 <= local_1a) {
          uVar1 = GUI_GetBkColor();
          GUI_DrawWithColor(&local_20,uVar1);
        }
      }
      GUI_SetClipRect(0);
    }
  }
  return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
}

// ===== 0800f0d2 WM_RestartTimer

/* set period and restart an emWin timer */

void WM_RestartTimer(int param_1,int param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 *puStack_10;
  
  if (param_1 == 0) {
    return;
  }
  puStack_10 = param_4;
  GUI_Lock();
  puStack_10 = (undefined4 *)GUI_ALLOC_LockH(param_1);
  if (param_2 != 0) {
    GUI_TIMER_SetPeriod(*puStack_10,param_2);
  }
  GUI_TIMER_Restart(*puStack_10);
  GUI_ALLOC_UnlockH(&puStack_10);
  GUI_Unlock();
  return;
}

// ===== 0800f0d8 WM_RestartTimer2

void WM_RestartTimer2(undefined4 param_1,int param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined4 *local_10;
  
  local_10 = param_4;
  GUI_Lock();
  local_10 = (undefined4 *)GUI_ALLOC_LockH(param_1);
  if (param_2 != 0) {
    GUI_TIMER_SetPeriod(*local_10,param_2);
  }
  GUI_TIMER_Restart(*local_10);
  GUI_ALLOC_UnlockH(&local_10);
  GUI_Unlock();
  return;
}

// ===== 0800f108 Ui_DeleteAllWindows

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

// ===== 0800f134 Ui_RestorePrevScreen

void Ui_RestorePrevScreen(void)

{
  *DAT_0800f428 = *DAT_0800f42c;
  return;
}

// ===== 0800f13e Ui_GoBack

void Ui_GoBack(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800f428;
  *DAT_0800f42c = *DAT_0800f428;
  *puVar1 = *DAT_0800f430;
  *(undefined1 *)(puVar1 + 1) = 1;
  Ui_DeleteAllWindows();
  return;
}

// ===== 0800f152 Gui_ShowScreen

/* request screen change (id, arg) */

void Gui_ShowScreen(undefined1 param_1,undefined1 param_2)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800f428;
  *DAT_0800f42c = *DAT_0800f428;
  *(undefined1 *)puVar1 = param_1;
  *(undefined1 *)((int)puVar1 + 1) = param_2;
  *(undefined1 *)(puVar1 + 1) = 1;
  return;
}

// ===== 0800f168 Gui_Draw

/* perform pending screen change, create screen windows */

undefined4 Gui_Draw(void)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  undefined4 in_r3;
  
  pcVar3 = DAT_0800f434;
  pcVar2 = DAT_0800f428;
  if (*DAT_0800f434 != *DAT_0800f428) goto LAB_0800f17e;
  cVar1 = DAT_0800f428[4];
  while (cVar1 != '\0') {
LAB_0800f17e:
    pcVar2[4] = '\0';
    *(undefined4 *)pcVar3 = *(undefined4 *)pcVar2;
    Charger_SetHold(0);
    switch(*pcVar3) {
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
      Ui_ShowSlaveUpdatingScreen();
      Lcd_DisplayOn();
      break;
    case '\t':
      Ui_DeleteAllWindows();
      Charger_SetHold(1);
      Ui_ShowSelfCheckScreen();
      break;
    case '\n':
      Ui_DeleteAllWindows();
      *(undefined1 *)(DAT_0800f438 + 2) = 1;
      Ui_ShowErrorScreen();
      Lcd_DisplayOn();
      break;
    case '\f':
    case '\r':
    case '\x0e':
      Ui_DeleteAllWindows();
      Ui_ShowMessageScreen();
      break;
    case '\x10':
      if (*DAT_0800f43c == 0) {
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
      Ui_ShowMainWindow();
      break;
    case '\x14':
      Ui_DeleteAllWindows();
      Ui_ShowUnlockScreen();
    }
    cVar1 = pcVar2[4];
  }
  if ((pcVar3[1] != pcVar2[1]) || (pcVar3[4] != '\0')) {
    pcVar3[1] = pcVar2[1];
    pcVar3[4] = '\0';
  }
  return in_r3;
}

// ===== 0800f276 Gui_KeyScan

/* key events -> beeps and window messages */

void Gui_KeyScan(void)

{
  byte *pbVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  int local_18;
  int local_14;
  
  iVar3 = Key_GetEvent();
  iVar8 = 1;
  iVar4 = xTaskGetTickCount();
  pbVar1 = DAT_0800f440;
  *DAT_0800f440 =
       (byte)~(byte)(-(uint)((uint)(iVar4 - *(int *)(DAT_0800f440 + 4)) < 0x1f5) >> 0x18) >> 7;
  if (iVar3 != 0) {
    if (iVar3 == 0xb) {
      Buzzer_PlayMelody(1);
    }
    else if (iVar3 == 0xc) {
      Buzzer_PlayMelody(4);
    }
    if ((iVar3 == 0x17) || (iVar3 == 0x21)) {
      iVar8 = 2;
    }
    if (iVar3 == 0xb) {
      iVar3 = 0xd;
    }
    else if (iVar3 == 0xc) {
      iVar3 = 0x80;
    }
    else if ((iVar3 == 0x15) || (iVar3 == 0x17)) {
      iVar3 = 0x11;
    }
    else if ((iVar3 == 0x1f) || (iVar3 == 0x21)) {
      iVar3 = 0x13;
    }
    else {
      iVar3 = 0;
    }
    if (*DAT_0800f444 != '\0') {
      iVar3 = 0;
    }
    if (iVar3 != 0) {
      uVar5 = xTaskGetTickCount();
      *(undefined4 *)(pbVar1 + 4) = uVar5;
      Backlight_SetLevel(*(undefined1 *)(DAT_0800f448 + 1));
      piVar2 = DAT_08019760;
      piVar7 = (int *)DAT_08019760[1];
      *piVar7 = iVar3;
      piVar7[1] = iVar8;
      if (piVar7 == DAT_08019764) {
        piVar6 = DAT_08019768;
      }
      else {
        piVar6 = piVar7 + 2;
      }
      if (((int *)*piVar2 == (int *)0x0) || (piVar6 != (int *)*piVar2)) {
        piVar7 = piVar6;
      }
      piVar2[1] = (int)piVar7;
      local_18 = iVar3;
      local_14 = iVar8;
      if ((code *)piVar2[3] != (code *)0x0) {
        (*(code *)piVar2[3])(&local_18);
      }
      piVar2[2] = iVar3;
      GUI_X_ExecIdleHook();
      return;
    }
  }
  return;
}

// ===== 0800f318 Gui_UpdateProgress

/* slave update progress value */

void Gui_UpdateProgress(void)

{
  byte *pbVar1;
  byte bVar2;
  
  pbVar1 = DAT_0800f450;
  if (*DAT_0800f44c < '\x01') {
    return;
  }
  if (*DAT_0800f44c != '\x01') {
    if (*DAT_0800f44c == '\x02') {
      if (9 < *DAT_0800f450) {
        *DAT_0800f450 = 10;
        return;
      }
    }
    else if (*DAT_0800f44c == '\x04') {
      bVar2 = SlaveUpdate_ProgressPercent();
      *pbVar1 = bVar2;
      if (0x59 < *pbVar1) {
        *pbVar1 = 0x5a;
        return;
      }
    }
    else if (*DAT_0800f44c == '\x06') {
      if (0x5e < *DAT_0800f450) {
        *DAT_0800f450 = 0x5f;
        return;
      }
    }
    else if (*DAT_0800f44c == '\b') {
      *DAT_0800f450 = 100;
      *DAT_0800f454 = 1;
      *DAT_0800f458 = 1;
    }
  }
  return;
}

// ===== 0800f390 Ui_ProgressActive

undefined4 Ui_ProgressActive(void)

{
  if (*DAT_0800f44c < '\x01') {
    return 0;
  }
  if (*DAT_0800f44c == '\x04') {
    return 0;
  }
  return 1;
}

