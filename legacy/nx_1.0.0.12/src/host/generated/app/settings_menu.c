/*
 * generated/app/settings_menu.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08012aa4 .. 0x080135b0
 */
#include "ghidra_types.h"

// ===== 08012aa4 Charger_GetStatus

/* snapshot of charger status for UI */

void Charger_GetStatus(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined1 uVar2;
  
  vPortEnterCritical();
  iVar1 = DAT_080134c4;
  if (*DAT_080134c8 == '\0') {
    if ((*(char *)(DAT_080134c4 + 0x10) == '\0') || (*(char *)(DAT_080134c4 + 0x12) != '\0')) {
      *(char *)(param_1 + 2) = *(char *)(DAT_080134c4 + 0x12);
    }
    else {
      *(undefined1 *)(param_1 + 2) = 4;
    }
  }
  else {
    *(undefined1 *)(param_1 + 2) = 5;
  }
  uVar2 = Charger_ModeToSlaveMode(*(undefined1 *)(iVar1 + 0x13));
  *(undefined1 *)((int)param_1 + 9) = uVar2;
  *param_1 = *(undefined4 *)(iVar1 + 0x18);
  param_1[1] = (uint)*(ushort *)(iVar1 + 0x14);
  vPortExitCritical(param_4);
  return;
}

// ===== 08012aec Charger_SetInputPowerLimit

/* 2500 .. 18000 mW by board count */

void Charger_SetInputPowerLimit(int param_1)

{
  vPortEnterCritical();
  if (param_1 == 1) {
    if (*(uint *)(DAT_080134c4 + 0x18) < 0x4651) {
      if (*(uint *)(DAT_080134c4 + 0x18) < 0x9c4) {
        *(undefined4 *)(DAT_080134c4 + 0x18) = 0x9c4;
      }
    }
    else {
      *(undefined4 *)(DAT_080134c4 + 0x18) = 18000;
    }
  }
  else if (param_1 == 2) {
    if (*(uint *)(DAT_080134c4 + 0x18) < 0x8ca1) {
      if (*(uint *)(DAT_080134c4 + 0x18) < 10000) {
        *(undefined4 *)(DAT_080134c4 + 0x18) = 10000;
      }
    }
    else {
      *(undefined4 *)(DAT_080134c4 + 0x18) = 36000;
    }
  }
  else if (param_1 == 3) {
    if (*(uint *)(DAT_080134c4 + 0x18) < 0xbb81) {
      if (*(uint *)(DAT_080134c4 + 0x18) < 10000) {
        *(undefined4 *)(DAT_080134c4 + 0x18) = 10000;
      }
    }
    else {
      *(undefined4 *)(DAT_080134c4 + 0x18) = 48000;
    }
  }
  vPortExitCritical();
  return;
}

// ===== 08012b6c Settings_NeedsConfirm

undefined4 Settings_NeedsConfirm(void)

{
  char cVar1;
  
  if ((*(char *)(DAT_080134cc + 8) == '\0') &&
     (((cVar1 = *(char *)(DAT_080134cc + 9), cVar1 == '\x03' || (cVar1 == '\x01')) ||
      (cVar1 == '\x02')))) {
    return 0;
  }
  return 1;
}

// ===== 08012b8c Lang_String5

void Lang_String5(void)

{
  Lang_GetString(5);
  return;
}

// ===== 08012b92 Settings_GetPtr

undefined4 Settings_GetPtr(void)

{
  return DAT_080134d0;
}

// ===== 08012b9c Menu_FmtBacklight

undefined8 Menu_FmtBacklight(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = DAT_08013534;
  if (2 < param_2) {
    param_2 = 2;
  }
  uVar1 = Lang_GetString((int)*(char *)((int)&local_10 + param_2));
  sprintf(param_1,&DAT_08012db0,uVar1);
  return CONCAT44(uStack_c,local_10);
}

// ===== 08012bc4 Menu_FmtBuzzer

undefined8 Menu_FmtBuzzer(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = DAT_08013538;
  if (3 < param_2) {
    param_2 = 3;
  }
  uVar1 = Lang_GetString((int)*(char *)((int)&local_10 + param_2));
  sprintf(param_1,&DAT_08012db0,uVar1);
  return CONCAT44(uStack_c,local_10);
}

// ===== 08012c1e Menu_FmtLanguage

/* 8 languages */

void Menu_FmtLanguage(undefined4 param_1,uint param_2)

{
  undefined4 auStack_30 [9];
  
  __aeabi_memcpy4(auStack_30,&PTR_s_English_08013590,0x20);
  if (7 < param_2) {
    param_2 = 7;
  }
  sprintf(param_1,&DAT_08012db0,auStack_30[param_2]);
  return;
}

// ===== 08012c4a Menu_FmtMode

void Menu_FmtMode(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    uVar1 = Lang_GetString(0x10);
    sprintf(param_1,&DAT_08012db0,uVar1);
    return;
  }
  if (param_2 == 1) {
    uVar1 = Lang_GetString(0x12);
    sprintf(param_1,&DAT_08012db0,uVar1);
    return;
  }
  if (param_2 == 2) {
    uVar1 = Lang_GetString(0x31);
    sprintf(param_1,&DAT_08012db0,uVar1);
    return;
  }
  if (param_2 == 3) {
    uVar1 = Lang_GetString(0x32);
    sprintf(param_1,&DAT_08012db0,uVar1);
    return;
  }
  return;
}

// ===== 08012cb0 Menu_FmtBatteryType

void Menu_FmtBatteryType(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    uVar1 = Lang_GetString(0xd);
    sprintf(param_1,&DAT_08012db0,uVar1);
    return;
  }
  if (param_2 == 7) {
    sprintf(param_1,&DAT_0801353c);
    return;
  }
  if (param_2 == 4) {
    sprintf(param_1,s_Li_Ion_08013544);
    return;
  }
  if (param_2 == 6) {
    sprintf(param_1,s_LiFePO4_0801354c);
    return;
  }
  if (param_2 == 1) {
    sprintf(param_1,&DAT_08013554);
    return;
  }
  if (param_2 == 3) {
    sprintf(param_1,s_Eneloop_0801355c);
    return;
  }
  if (param_2 == 2) {
    sprintf(param_1,&DAT_08013564);
    return;
  }
  if (param_2 == 5) {
    sprintf(param_1,&DAT_0801356c);
    return;
  }
  return;
}

// ===== 08012d3e Menu_FmtOnOff

undefined8 Menu_FmtOnOff(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  undefined2 local_10;
  undefined6 uStack_e;
  
  local_10 = DAT_08013574;
  if (1 < param_2) {
    param_2 = 1;
  }
  uVar1 = Lang_GetString((int)*(char *)((int)&local_10 + param_2));
  sprintf(param_1,&DAT_08012db0,uVar1);
  return CONCAT62(uStack_e,local_10);
}

// ===== 08012d68 Menu_FmtValueUnit

void Menu_FmtValueUnit(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined *puVar1;
  
  if (param_3 == 0) {
    puVar1 = &DAT_08012fa4;
  }
  else {
    puVar1 = &DAT_08012fa0;
  }
  sprintf(param_1,&DAT_08013578,param_2,puVar1);
  return;
}

// ===== 08012d7c Menu_FmtCurrent

undefined * Menu_FmtCurrent(undefined4 param_1,uint param_2,int param_3)

{
  undefined *puVar1;
  
  if (param_3 == 0) {
    puVar1 = &DAT_08012fa4;
  }
  else {
    puVar1 = &DAT_08012fa8;
  }
  sprintf(param_1,s__d__d_s_08013580,param_2 / 10,param_2 % 10);
  return puVar1;
}

// ===== 08012da2 Settings_IsCharge

uint Settings_IsCharge(void)

{
  return -(uint)(*(char *)(DAT_080134cc + 8) == '\0') >> 0x1f;
}

// ===== 08012db4 Menu_GetItem

undefined8
Menu_GetItem(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  Job_CurrentGroup();
  uVar1 = DAT_080134d4;
  uVar2 = 0;
  uVar3 = 0;
  switch(param_2) {
  case 0:
    uVar2 = Lang_GetString(4);
    uVar3 = DAT_080134ec;
    Menu_FmtMode(uVar1,(char)DAT_080134cc[2]);
    break;
  case 1:
    uVar2 = Lang_GetString(0);
    uVar3 = DAT_080134f0;
    Menu_FmtBatteryType(uVar1,*(undefined1 *)((int)DAT_080134cc + 9));
    break;
  case 2:
    uVar2 = Lang_GetString(0x2b);
    uVar3 = DAT_080134f4;
    Menu_FmtOnOff(uVar1,*(undefined1 *)((int)DAT_080134cc + 10));
    break;
  case 3:
    uVar2 = Lang_GetString(0x2c);
    uVar3 = DAT_080134f8;
    Menu_FmtValueUnit(uVar1,*DAT_080134cc / 1000,1);
    break;
  case 4:
    uVar2 = Lang_GetString(0x2d);
    uVar3 = DAT_08013500;
    sprintf(uVar1,&DAT_08013588);
    break;
  case 5:
    uVar2 = Lang_GetString(1);
    uVar3 = DAT_080134fc;
    Menu_FmtCurrent(uVar1,DAT_080134cc[1] / 100,1);
    break;
  default:
    uVar1 = 0;
    break;
  case 9:
    uVar2 = Lang_GetString(3);
    uVar3 = DAT_08013504;
    sprintf(uVar1,&DAT_08013588);
    break;
  case 10:
    uVar2 = Lang_GetString(0xf);
    uVar3 = DAT_080134e4;
    Menu_FmtLanguage(uVar1,DAT_080134c4[5]);
    break;
  case 0xb:
    uVar2 = Lang_GetString(7);
    uVar3 = DAT_080134e0;
    Menu_FmtBuzzer(uVar1,*DAT_080134c4);
    break;
  case 0xc:
    uVar2 = Lang_GetString(6);
    uVar3 = DAT_080134dc;
    Menu_FmtBacklight(uVar1,DAT_080134c4[1]);
    break;
  case 0xd:
    uVar2 = Lang_GetString(8);
    uVar3 = DAT_080134e8;
    sprintf(uVar1,&DAT_08013588);
    break;
  case 0xe:
    uVar2 = Lang_GetString(0x28);
    uVar3 = DAT_080134d8;
    sprintf(uVar1,&DAT_08013588);
  }
  *param_1 = uVar3;
  param_1[1] = uVar2;
  param_1[2] = uVar1;
  return CONCAT44(param_4,1);
}

// ===== 08012f38 Menu_FormatValue

undefined4 Menu_FormatValue(undefined4 *param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  *param_1 = 0;
  uVar2 = DAT_080134d4;
  param_1[1] = DAT_080134d4;
  switch(param_4) {
  case 0:
    uVar2 = Menu_FmtMode(uVar2,param_3,param_4);
    return uVar2;
  case 1:
    uVar2 = Menu_FmtBatteryType(uVar2,param_3,param_4);
    return uVar2;
  case 2:
    uVar2 = Menu_FmtOnOff(uVar2,*(undefined1 *)(DAT_080134c4 + 0x10),param_4);
    return uVar2;
  case 3:
    uVar2 = Menu_FmtValueUnit(uVar2,param_3,1,param_4);
    return uVar2;
  default:
    param_1[1] = 0;
    return param_4;
  case 5:
    uVar2 = Menu_FmtCurrent(uVar2,param_3,1,param_4);
    return uVar2;
  case 10:
    uVar2 = Menu_FmtLanguage(uVar2,*(undefined1 *)(param_3 + DAT_080134cc + 0x10),param_4);
    return uVar2;
  case 0xb:
    uVar2 = Menu_FmtBuzzer(uVar2,param_3,param_4);
    return uVar2;
  case 0xc:
    uVar2 = Menu_FmtBacklight(uVar2,param_3,param_4);
    return uVar2;
  case 0x10:
  case 0x11:
    break;
  }
  if (param_3 == 0) {
    uVar1 = Lang_GetString(0x16,0,param_4);
    uVar2 = sprintf(uVar2,&DAT_08012db0,uVar1,param_4);
    return uVar2;
  }
  uVar1 = Lang_GetString(0x17,param_3,param_4);
  uVar2 = sprintf(uVar2,&DAT_08012db0,uVar1,param_4);
  return uVar2;
}

// ===== 08012fac Menu_SetValue

void Menu_SetValue(int param_1,undefined4 param_2)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  int *piVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  
  Job_CurrentGroup();
  piVar5 = DAT_080134cc;
  puVar4 = DAT_080134c4;
  uVar3 = (undefined1)param_1;
  switch(param_2) {
  case 0:
    *(undefined1 *)(DAT_080134cc + 2) = uVar3;
    if ((char)piVar5[2] == '\x01') {
      if (1000 < (uint)piVar5[1]) {
        piVar5[1] = 1000;
        Menu_SetChanged(5);
      }
    }
    else if (0x5dc < (uint)piVar5[1]) {
      piVar5[1] = 0x5dc;
      Menu_SetChanged(5);
    }
    if (((char)piVar5[2] != '\0') && (*(char *)((int)piVar5 + 9) == '\0')) {
      *(undefined1 *)((int)piVar5 + 9) = 1;
      Menu_SetChanged();
    }
    iVar8 = Settings_NeedsConfirm();
    if (iVar8 != 0) goto code_r0x080130ae;
code_r0x08013092:
    Menu_ClrChecked(2);
    goto code_r0x08013098;
  case 1:
    *(undefined1 *)((int)DAT_080134cc + 9) = uVar3;
    iVar8 = Settings_NeedsConfirm();
    if (iVar8 == 0) goto code_r0x08013092;
code_r0x080130ae:
    *(undefined1 *)((int)DAT_080134cc + 10) = 0;
    Menu_SetChecked(2);
code_r0x08013098:
    Menu_SetChanged(2);
    break;
  case 2:
    DAT_080134c4[0x10] = uVar3;
    break;
  case 3:
    *DAT_080134cc = param_1 * 1000;
    break;
  case 5:
    DAT_080134cc[1] = param_1 * 100;
    break;
  case 10:
    cVar1 = DAT_080134c4[5];
    bVar2 = *(byte *)((int)DAT_080134cc + param_1 + 0x10);
    uVar9 = 1 << (uint)bVar2;
    if (((*(ushort *)(DAT_080134c4 + 0x16) & uVar9) != 0) &&
       (uVar6 = func_0x0801b4b2(), (uVar6 & uVar9) != 0)) {
      puVar4[5] = bVar2;
    }
    if (cVar1 != puVar4[5]) {
      func_0x08016524();
      uVar7 = Lang_String5();
      piVar5 = DAT_08013508;
      *(undefined4 *)(*DAT_08013508 + 0x54) = uVar7;
      *(undefined1 *)(*piVar5 + 2) = 1;
    }
    break;
  case 0xb:
    *DAT_080134c4 = uVar3;
    Buzzer_SetVolume(*puVar4);
    break;
  case 0xc:
    DAT_080134c4[1] = uVar3;
    Backlight_SetLevel(puVar4[1]);
    break;
  case 0x11:
    DAT_080134c4[3] = uVar3;
  }
  FlashStore_Save(DAT_0801b51c);
  return;
}

// ===== 080130e0 Menu_OnSelect

int Menu_OnSelect(int param_1)

{
  byte *pbVar1;
  uint *puVar2;
  int *piVar3;
  undefined2 uVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = 2;
  Job_CurrentGroup();
  piVar3 = DAT_0801350c;
  pbVar1 = DAT_080134c4;
  if (param_1 == 9) {
    Gui_GoHome();
    iVar8 = 1;
  }
  else if (param_1 == 0xd) {
    Settings_CommitIfChanged();
    Gui_ShowScreen(4,0);
    iVar8 = 1;
  }
  else if (param_1 == 4) {
    Settings_CommitIfChanged();
    Charger_SetHold(1);
    Gui_ShowScreen(9,0);
    iVar8 = 1;
  }
  else if (param_1 == 0xe) {
    Settings_ResetPartial();
    pbVar1 = DAT_080134c4;
    Buzzer_SetVolume(*DAT_080134c4);
    Backlight_SetLevel(pbVar1[1]);
    Buzzer_PlayMelody(7);
    Gui_GoHome();
    iVar8 = 1;
  }
  else if (param_1 == 0xb) {
    if (*DAT_080134c4 == 0) {
      *DAT_080134c4 = 3;
    }
    else {
      *DAT_080134c4 = *DAT_080134c4 - 1;
    }
    Buzzer_SetVolume(*pbVar1);
    Menu_SetRedraw(0xb);
  }
  else if (param_1 == 0xc) {
    if (DAT_080134c4[1] == 0) {
      DAT_080134c4[1] = 2;
    }
    else {
      DAT_080134c4[1] = DAT_080134c4[1] - 1;
    }
    Backlight_SetLevel(pbVar1[1]);
    Menu_SetRedraw(0xc);
  }
  else if (param_1 == 2) {
    *(byte *)((int)DAT_080134cc + 10) =
         (byte)(-(uint)(*(char *)((int)DAT_080134cc + 10) == '\0') >> 0x1f);
    Menu_SetRedraw(2);
  }
  else {
    *(undefined4 *)(*DAT_0801350c + 0x28) = DAT_08013510;
    *(undefined4 *)(*piVar3 + 0x30) = DAT_08013514;
    *(undefined4 *)(*piVar3 + 0x2c) = DAT_08013518;
    *(undefined2 *)(*piVar3 + 0xe) = 0;
    *(undefined2 *)(*piVar3 + 0x10) = 1;
    *(undefined1 *)(*piVar3 + 0x12) = 6;
    puVar2 = DAT_080134cc;
    iVar8 = 0;
    switch(param_1) {
    case 0:
      *(ushort *)(*piVar3 + 6) = (ushort)(byte)DAT_080134cc[2];
      *(undefined2 *)(*piVar3 + 10) = 4;
      break;
    case 1:
      *(ushort *)(*piVar3 + 0xe) =
           (ushort)~(ushort)(-(uint)((char)DAT_080134cc[2] == '\0') >> 0x10) >> 0xf;
      *(ushort *)(*piVar3 + 6) = (ushort)*(byte *)((int)puVar2 + 9) - *(short *)(*piVar3 + 0xe);
      *(short *)(*piVar3 + 10) = 8 - *(short *)(*piVar3 + 0xe);
      break;
    default:
      iVar8 = 2;
      break;
    case 3:
      uVar6 = *DAT_080134cc;
      iVar7 = SlaveUpdate_GetSlaveCount();
      if (iVar7 < 3) {
        sVar5 = 0x24;
      }
      else {
        sVar5 = 0x30;
      }
      *(undefined2 *)(*piVar3 + 0xe) = 10;
      *(undefined2 *)(*piVar3 + 0x10) = 1;
      *(short *)(*piVar3 + 10) = sVar5 + -9;
      *(short *)(*piVar3 + 6) = (short)(uVar6 / 1000) + -10;
      break;
    case 5:
      uVar6 = DAT_080134cc[1];
      if ((char)DAT_080134cc[2] == '\x01') {
        uVar4 = 10;
      }
      else {
        uVar4 = 0xf;
      }
      *(undefined2 *)(*piVar3 + 0xe) = 1;
      *(undefined2 *)(*piVar3 + 10) = uVar4;
      *(short *)(*piVar3 + 6) = (short)(uVar6 / 100) + -1;
      break;
    case 10:
      uVar4 = Settings_CountEnabledChannels();
      *(undefined2 *)(*piVar3 + 10) = uVar4;
      for (uVar6 = 0; uVar6 = uVar6 & 0xff, uVar6 < *(ushort *)(*piVar3 + 10); uVar6 = uVar6 + 1) {
        if (DAT_080134c4[5] == *(byte *)((int)DAT_080134cc + uVar6 + 0x10)) {
          *(short *)(*piVar3 + 6) = (short)uVar6;
          break;
        }
      }
      break;
    case 0xb:
      *(undefined2 *)(*piVar3 + 10) = 4;
      *(ushort *)(*piVar3 + 6) = (ushort)*DAT_080134c4;
      break;
    case 0xc:
      *(undefined2 *)(*piVar3 + 10) = 3;
      *(ushort *)(*piVar3 + 6) = (ushort)DAT_080134c4[1];
    }
    if (iVar8 == 0) {
      iVar7 = *piVar3;
      if (*(ushort *)(iVar7 + 10) <= *(ushort *)(iVar7 + 6)) {
        *(undefined2 *)(iVar7 + 6) = 0;
      }
      if (((param_1 == 10) || (param_1 == 0)) || (param_1 == 1)) {
        Gui_ShowScreen(0x12,*(undefined1 *)(DAT_0801351c + 1));
      }
      else {
        Gui_ShowScreen(0x11,*(undefined1 *)(DAT_0801351c + 1));
      }
    }
  }
  return iVar8;
}

// ===== 0801331e Menu_IdleTimeout

/* 60 s without keys -> home screen */

longlong Menu_IdleTimeout(void)

{
  int *piVar1;
  uint unaff_r7;
  
  piVar1 = DAT_08013508;
  *(int *)(*DAT_08013508 + 0x2c) = *(int *)(*DAT_08013508 + 0x2c) + 500;
  if (*(uint *)(*piVar1 + 0x2c) < 0xea61) {
    return (ulonglong)unaff_r7 << 0x20;
  }
  Gui_GoHome();
  return CONCAT44(unaff_r7,1);
}

// ===== 08013344 Menu_GetTable

undefined4 Menu_GetTable(void)

{
  return DAT_08013520;
}

// ===== 08013348 Settings_CommitIfChanged

void Settings_CommitIfChanged(void)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 in_r3;
  
  puVar3 = DAT_080134cc;
  iVar2 = DAT_080134c4;
  pcVar1 = (char *)(DAT_080134cc + 2);
  if (((*(char *)(DAT_080134c4 + 0x12) != *pcVar1) ||
      (*(char *)(DAT_080134c4 + 0x13) != *(char *)((int)DAT_080134cc + 9))) ||
     (*(char *)(DAT_080134c4 + 0x10) != *(char *)((int)DAT_080134cc + 10))) {
    *(undefined1 *)(DAT_080134cc + 3) = 1;
  }
  *(char *)(iVar2 + 0x12) = *pcVar1;
  *(undefined1 *)(iVar2 + 0x13) = *(undefined1 *)((int)puVar3 + 9);
  *(short *)(iVar2 + 0x14) = (short)puVar3[1];
  *(undefined4 *)(iVar2 + 0x18) = *puVar3;
  *(undefined1 *)(iVar2 + 0x10) = *(undefined1 *)((int)puVar3 + 10);
  Settings_Save(in_r3);
  return;
}

// ===== 08013384 Settings_LoadToEdit

void Settings_LoadToEdit(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = DAT_080134cc;
  iVar1 = DAT_080134c4;
  *(undefined1 *)(DAT_080134cc + 2) = *(undefined1 *)(DAT_080134c4 + 0x12);
  *(undefined1 *)((int)puVar2 + 9) = *(undefined1 *)(iVar1 + 0x13);
  puVar2[1] = (uint)*(ushort *)(iVar1 + 0x14);
  *puVar2 = *(undefined4 *)(iVar1 + 0x18);
  *(undefined1 *)((int)puVar2 + 10) = *(undefined1 *)(iVar1 + 0x10);
  return;
}

// ===== 0801339e Menu_BuildItems

void Menu_BuildItems(void)

{
  ushort uVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  byte bVar6;
  uint uVar7;
  bool bVar8;
  
  piVar2 = DAT_08013508;
  uVar3 = Settings_GetPtr();
  *(undefined4 *)(*piVar2 + 0x50) = uVar3;
  uVar3 = Lang_String5();
  *(undefined4 *)(*piVar2 + 0x54) = uVar3;
  uVar3 = Menu_GetTable();
  *(undefined4 *)(*piVar2 + 0x58) = uVar3;
  *(undefined4 *)(*piVar2 + 0x60) = DAT_08013524;
  *(undefined4 *)(*piVar2 + 0x68) = DAT_08013528;
  *(undefined4 *)(*piVar2 + 0x5c) = DAT_0801352c;
  *(undefined4 *)(*piVar2 + 0x2c) = 0;
  Settings_LoadToEdit();
  *DAT_08013530 = 0;
  Menu_AddItem();
  Menu_AddItem(1);
  Menu_AddItem(2);
  iVar4 = Settings_NeedsConfirm();
  if (iVar4 == 0) {
    Menu_ClrChecked(2);
  }
  else {
    Menu_SetChecked(2);
  }
  iVar4 = Board_IsSingle();
  if ((iVar4 == 0) && (iVar4 = SlaveUpdate_GetSlaveCount(), 1 < iVar4)) {
    Menu_AddItem(3);
  }
  Menu_AddItem(5);
  Menu_AddItem(0xc);
  Menu_AddItem(0xb);
  uVar5 = Settings_CountEnabledChannels();
  if (1 < uVar5) {
    Menu_AddItem(10);
  }
  Menu_AddItem(4);
  Menu_AddItem(0xd);
  Menu_AddItem(9);
  uVar5 = Settings_CountEnabledChannels();
  iVar4 = DAT_080134cc;
  if (1 < uVar5) {
    uVar1 = *(ushort *)(DAT_080134c4 + 0x16);
    uVar5 = (uint)uVar1;
    bVar8 = (int)(uVar5 << 0x1f) < 0;
    if (bVar8) {
      *(undefined1 *)(DAT_080134cc + 0x10) = 0;
    }
    uVar7 = (uint)bVar8;
    if ((int)(uVar5 << 0x1b) < 0) {
      *(undefined1 *)(iVar4 + uVar7 + 0x10) = 4;
      uVar7 = uVar7 + 1;
    }
    if ((int)(uVar5 << 0x1a) < 0) {
      *(undefined1 *)(iVar4 + uVar7 + 0x10) = 5;
      uVar7 = uVar7 + 1;
    }
    if ((int)(uVar5 << 0x19) < 0) {
      *(undefined1 *)(iVar4 + uVar7 + 0x10) = 6;
      uVar7 = uVar7 + 1;
    }
    if ((uVar1 & 0xc0) != 0) {
      *(undefined1 *)(iVar4 + uVar7 + 0x10) = 7;
      uVar7 = uVar7 + 1;
    }
    if ((int)(uVar5 << 0x1c) < 0) {
      *(undefined1 *)(iVar4 + uVar7 + 0x10) = 3;
      uVar7 = uVar7 + 1;
    }
    bVar6 = (byte)uVar7;
    if ((int)(uVar5 << 0x1e) < 0) {
      *(undefined1 *)(iVar4 + uVar7 + 0x10) = 1;
      bVar6 = bVar6 + 1;
    }
    if ((int)(uVar5 << 0x1d) < 0) {
      *(undefined1 *)(iVar4 + (uint)bVar6 + 0x10) = 2;
    }
  }
  return;
}

