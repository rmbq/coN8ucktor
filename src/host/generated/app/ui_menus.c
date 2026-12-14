/*
 * app/ui_menus.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001a87a Menu_FmtBacklight

/* exact 1.00 from 0x08012b9c */

undefined8 Menu_FmtBacklight(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = DAT_0001b0a0;
  if (2 < param_2) {
    param_2 = 2;
  }
  uVar1 = Lang_GetString((int)*(char *)((int)&local_10 + param_2));
  sprintf(param_1,&DAT_0001ab40,uVar1);
  return CONCAT44(uStack_c,local_10);
}

// ===== 0001a88e Menu_FmtBuzzer

/* exact 1.00 from 0x08012bc4 */

undefined8 Menu_FmtBuzzer(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = DAT_0001b0a4;
  if (3 < param_2) {
    param_2 = 3;
  }
  uVar1 = Lang_GetString((int)*(char *)((int)&local_10 + param_2));
  sprintf(param_1,&DAT_0001ab40,uVar1);
  return CONCAT44(uStack_c,local_10);
}

// ===== 0001a8d6 Menu_FmtLanguage

/* exact 1.00 from 0x08012c1e */

void Menu_FmtLanguage(undefined4 param_1,uint param_2)

{
  undefined4 auStack_30 [9];
  
  __aeabi_memcpy4(auStack_30,&PTR_s_English_0001b0fc,0x20);
  if (7 < param_2) {
    param_2 = 7;
  }
  sprintf(param_1,&DAT_0001ab40,auStack_30[param_2]);
  return;
}

// ===== 0001a900 Menu_FmtMode

undefined4 Menu_FmtMode(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xe;
  }
  else if (param_2 == 1) {
    uVar1 = 0xf;
  }
  else if (param_2 == 2) {
    uVar1 = 0x22;
  }
  else {
    if (param_2 != 3) {
      return param_4;
    }
    uVar1 = 0x23;
  }
  uVar1 = Lang_GetString(uVar1);
  uVar1 = sprintf(param_1,&DAT_0001ab40,uVar1,param_4);
  return uVar1;
}

// ===== 0001a92a Menu_FmtBatteryType

void Menu_FmtBatteryType(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  char *pcVar2;
  
  if (param_2 == 0) {
    uVar1 = Lang_GetString(0xc);
    sprintf(param_1,&DAT_0001ab40,uVar1);
    return;
  }
  if (param_2 == 7) {
    pcVar2 = &DAT_0001b0a8;
  }
  else if (param_2 == 4) {
    pcVar2 = s_Li_Ion_0001b0b0;
  }
  else if (param_2 == 6) {
    pcVar2 = (char *)0x1b0b8;
  }
  else if (param_2 == 1) {
    pcVar2 = (char *)0x1b0c0;
  }
  else if (param_2 == 3) {
    pcVar2 = s_Eneloop_0001b0c8;
  }
  else if (param_2 == 2) {
    pcVar2 = (char *)0x1b0d0;
  }
  else {
    if (param_2 != 5) {
      return;
    }
    pcVar2 = &DAT_0001b0d8;
  }
  sprintf(param_1,pcVar2);
  return;
}

// ===== 0001a992 Menu_FmtOnOff

/* exact 1.00 from 0x08012d3e */

undefined8 Menu_FmtOnOff(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  undefined2 local_10;
  undefined6 uStack_e;
  
  local_10 = DAT_0001b0e0;
  if (1 < param_2) {
    param_2 = 1;
  }
  uVar1 = Lang_GetString((int)*(char *)((int)&local_10 + param_2));
  sprintf(param_1,&DAT_0001ab40,uVar1);
  return CONCAT62(uStack_e,local_10);
}

// ===== 0001a9aa Menu_FmtValueUnit

/* exact 1.00 from 0x08012d68 */

void Menu_FmtValueUnit(undefined4 param_1,undefined4 param_2,int param_3)

{
  undefined *puVar1;
  
  if (param_3 == 0) {
    puVar1 = &DAT_0001abcc;
  }
  else {
    puVar1 = &DAT_0001abc8;
  }
  sprintf(param_1,&DAT_0001b0e4,param_2,puVar1);
  return;
}

// ===== 0001a9bc Menu_FmtCurrent

/* exact 1.00 from 0x08012d7c */

undefined * Menu_FmtCurrent(undefined4 param_1,uint param_2,int param_3)

{
  undefined *puVar1;
  
  if (param_3 == 0) {
    puVar1 = &DAT_0001abcc;
  }
  else {
    puVar1 = &LAB_0001abd0;
  }
  sprintf(param_1,s__d__d_s_0001b0ec,param_2 / 10,param_2 % 10);
  return puVar1;
}

// ===== 0001a9ec Menu_GetItem

undefined8 Menu_GetItem(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  uint *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 local_28;
  
  Job_CurrentGroup();
  uVar4 = DAT_0001b03c;
  puVar2 = DAT_0001b038;
  iVar1 = DAT_0001b030;
  local_28 = (undefined1)param_2;
  uVar3 = 0;
  uVar5 = 0;
  switch(local_28) {
  case 0:
    uVar3 = Lang_GetString(3);
    uVar5 = DAT_0001b054;
    Menu_FmtMode(uVar4,(char)puVar2[2]);
    break;
  case 1:
    uVar3 = Lang_GetString(0);
    uVar5 = DAT_0001b058;
    Menu_FmtBatteryType(uVar4,*(undefined1 *)((int)puVar2 + 9));
    break;
  case 2:
    uVar3 = Lang_GetString(0x1f);
    uVar5 = DAT_0001b05c;
    Menu_FmtOnOff(uVar4,*(undefined1 *)((int)puVar2 + 10));
    break;
  case 3:
    uVar3 = Lang_GetString(0x20);
    uVar5 = DAT_0001b060;
    Menu_FmtValueUnit(uVar4,*puVar2 / 1000,1);
    break;
  case 4:
    uVar3 = Lang_GetString(0x21);
    uVar5 = DAT_0001b068;
    goto LAB_0001ab22;
  case 5:
    uVar3 = Lang_GetString(1);
    uVar5 = DAT_0001b064;
    Menu_FmtCurrent(uVar4,puVar2[1] / 100,1);
    break;
  default:
    uVar4 = 0;
    break;
  case 9:
    uVar3 = Lang_GetString(2);
    uVar5 = DAT_0001b06c;
    goto LAB_0001ab22;
  case 10:
    uVar3 = Lang_GetString(0xd);
    uVar5 = DAT_0001b04c;
    Menu_FmtLanguage(uVar4,*(undefined1 *)(iVar1 + 8));
    break;
  case 0xb:
    uVar3 = Lang_GetString(6);
    uVar5 = DAT_0001b048;
    Menu_FmtBuzzer(uVar4,*(undefined1 *)(iVar1 + 3));
    break;
  case 0xc:
    uVar3 = Lang_GetString(5);
    uVar5 = DAT_0001b044;
    Menu_FmtBacklight(uVar4,*(undefined1 *)(iVar1 + 4));
    break;
  case 0xd:
    uVar3 = Lang_GetString(7);
    uVar5 = DAT_0001b050;
    goto LAB_0001ab22;
  case 0xe:
    uVar3 = Lang_GetString(0x1d);
    uVar5 = DAT_0001b040;
LAB_0001ab22:
    sprintf(uVar4,&DAT_0001b0f4);
  }
  *param_1 = uVar5;
  param_1[1] = uVar3;
  param_1[2] = uVar4;
  return CONCAT44(param_2,1);
}

// ===== 0001ab44 Menu_FormatValue

void Menu_FormatValue(undefined4 *param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  *param_1 = 0;
  uVar1 = DAT_0001b03c;
  param_1[1] = DAT_0001b03c;
  if (param_4 == 0) {
    Menu_FmtMode();
    return;
  }
  if (param_4 == 1) {
    Menu_FmtBatteryType();
    return;
  }
  if (param_4 == 2) {
    Menu_FmtOnOff(uVar1,*(undefined1 *)(DAT_0001b030 + 0x13));
    return;
  }
  if (param_4 == 3) {
    Menu_FmtValueUnit(uVar1,param_3,1);
    return;
  }
  if (param_4 == 5) {
    Menu_FmtCurrent(uVar1,param_3,1);
    return;
  }
  if (param_4 == 10) {
    Menu_FmtLanguage(uVar1,*(undefined1 *)(param_3 + DAT_0001b038 + 0x10));
    return;
  }
  if (param_4 == 0xb) {
    Menu_FmtBuzzer();
    return;
  }
  if (param_4 == 0xc) {
    Menu_FmtBacklight();
    return;
  }
  if (param_4 != 0x10 && param_4 != 0x11) {
    param_1[1] = 0;
    return;
  }
  if (param_3 == 0) {
    uVar2 = 0x11;
  }
  else {
    uVar2 = 0x12;
  }
  uVar2 = Lang_GetString(uVar2);
  sprintf(uVar1,&DAT_0001ab40,uVar2,param_4);
  return;
}

// ===== 0001abd4 Menu_SetValue

void Menu_SetValue(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  int *piVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  
  Job_CurrentGroup();
  piVar4 = DAT_0001b038;
  iVar8 = DAT_0001b030;
  iVar5 = 1000;
  uVar3 = (undefined1)param_1;
  if (param_2 == 0) {
    *(undefined1 *)(DAT_0001b038 + 2) = uVar3;
    if ((char)piVar4[2] == '\x01') {
      if (1000 < (uint)piVar4[1]) {
LAB_0001ac82:
        piVar4[1] = iVar5;
        Menu_frag_0001d794(5);
      }
    }
    else if (0x5dc < (uint)piVar4[1]) {
      iVar5 = 0x5dc;
      goto LAB_0001ac82;
    }
    if (((char)piVar4[2] != '\0') && (*(char *)((int)piVar4 + 9) == '\0')) {
      *(undefined1 *)((int)piVar4 + 9) = 1;
      Menu_frag_0001d794();
    }
    iVar8 = Settings_NeedsConfirm();
    if (iVar8 != 0) goto LAB_0001acb8;
LAB_0001aca0:
    Menu_frag_0001d75a(2);
  }
  else {
    if (param_2 != 1) {
      if (param_2 == 2) {
        *(undefined1 *)(DAT_0001b030 + 0x13) = uVar3;
      }
      else if (param_2 == 3) {
        *DAT_0001b038 = param_1 * 1000;
      }
      else if (param_2 == 5) {
        DAT_0001b038[1] = param_1 * 100;
      }
      else if (param_2 == 10) {
        bVar1 = *(byte *)((int)DAT_0001b038 + param_1 + 0x10);
        cVar2 = *(char *)(DAT_0001b030 + 8);
        uVar9 = 1 << (uint)bVar1;
        if ((*(ushort *)(DAT_0001b030 + 0x1e) & uVar9) != 0) {
          uVar6 = Menu_SetValue_frag_0002265c();
          if ((uVar6 & uVar9) != 0) {
            *(byte *)(iVar8 + 8) = bVar1;
          }
        }
        if (cVar2 != *(char *)(iVar8 + 8)) {
          Menu_RedrawAll();
          uVar7 = Lang_GetString(4);
          iVar8 = *DAT_0001b070;
          *(undefined4 *)(iVar8 + 0x54) = uVar7;
          *(undefined1 *)(iVar8 + 2) = 1;
        }
      }
      else if (param_2 == 0xb) {
        *(undefined1 *)(DAT_0001b030 + 3) = uVar3;
        Buzzer_SetVolume(*(undefined1 *)(iVar8 + 3));
      }
      else if (param_2 == 0xc) {
        *(undefined1 *)(DAT_0001b030 + 4) = uVar3;
        Backlight_SetLevel(*(undefined1 *)(iVar8 + 4));
      }
      else if (param_2 == 0x11) {
        *(undefined1 *)(DAT_0001b030 + 6) = uVar3;
      }
      goto LAB_0001acd0;
    }
    *(undefined1 *)((int)DAT_0001b038 + 9) = uVar3;
    iVar8 = Settings_NeedsConfirm();
    if (iVar8 == 0) goto LAB_0001aca0;
LAB_0001acb8:
    *(undefined1 *)((int)piVar4 + 10) = 0;
    Menu_frag_0001d722(2);
  }
  Menu_frag_0001d794(2);
LAB_0001acd0:
  GUI_X_IncTick(param_4);
  return;
}

// ===== 0001acd8 Menu_OnSelect

undefined4 Menu_OnSelect(int param_1)

{
  undefined1 uVar1;
  uint *puVar2;
  int *piVar3;
  char cVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  short sVar10;
  ushort uVar11;
  
  Job_CurrentGroup();
  piVar3 = DAT_0001b074;
  puVar2 = DAT_0001b038;
  iVar8 = DAT_0001b030;
  if (param_1 == 9) {
LAB_0001ad2a:
    Gui_GoHome();
  }
  else {
    if (param_1 == 0xd) {
      Settings_CommitIfChanged();
      uVar6 = 4;
    }
    else {
      if (param_1 != 4) {
        if (param_1 != 0xe) {
          if (param_1 == 0xb) {
            if (*(char *)(DAT_0001b030 + 3) == '\0') {
              cVar4 = '\x03';
            }
            else {
              cVar4 = *(char *)(DAT_0001b030 + 3) + -1;
            }
            *(char *)(DAT_0001b030 + 3) = cVar4;
            Buzzer_SetVolume(*(undefined1 *)(iVar8 + 3));
            uVar6 = 0xb;
LAB_0001ad7e:
            Menu_frag_0001d802(uVar6);
            return 2;
          }
          if (param_1 == 0xc) {
            if (*(char *)(DAT_0001b030 + 4) == '\0') {
              cVar4 = '\x02';
            }
            else {
              cVar4 = *(char *)(DAT_0001b030 + 4) + -1;
            }
            *(char *)(DAT_0001b030 + 4) = cVar4;
            Backlight_SetLevel(*(undefined1 *)(iVar8 + 4));
            uVar6 = 0xc;
            goto LAB_0001ad7e;
          }
          if (param_1 == 2) {
            *(byte *)((int)DAT_0001b038 + 10) =
                 (byte)(-(uint)(*(char *)((int)DAT_0001b038 + 10) == '\0') >> 0x1f);
            uVar6 = 2;
            goto LAB_0001ad7e;
          }
          iVar7 = *DAT_0001b074;
          *(undefined4 *)(iVar7 + 0x28) = DAT_0001b078;
          *(undefined4 *)(iVar7 + 0x30) = DAT_0001b07c;
          *(undefined4 *)(iVar7 + 0x2c) = DAT_0001b080;
          *(undefined2 *)(iVar7 + 0xe) = 0;
          *(undefined2 *)(iVar7 + 0x10) = 1;
          *(undefined1 *)(iVar7 + 0x12) = 6;
          if (param_1 == 0) {
            iVar8 = *piVar3;
            *(ushort *)(iVar8 + 6) = (ushort)(byte)puVar2[2];
            sVar10 = 4;
          }
          else {
            if (param_1 != 1) {
              if (param_1 == 3) {
                uVar9 = *puVar2;
                iVar8 = SlaveUpdate_GetSlaveCount();
                iVar7 = *piVar3;
                if (iVar8 < 3) {
                  uVar5 = 0x1b;
                }
                else {
                  uVar5 = 0x27;
                }
                *(undefined2 *)(iVar7 + 0xe) = 10;
                *(undefined2 *)(iVar7 + 10) = uVar5;
                *(undefined2 *)(iVar7 + 0x10) = 1;
                uVar9 = uVar9 / 1000 - 10;
LAB_0001ae12:
                *(short *)(iVar7 + 6) = (short)uVar9;
              }
              else {
                if (param_1 == 5) {
                  uVar9 = puVar2[1];
                  iVar7 = *piVar3;
                  if ((char)puVar2[2] == '\x01') {
                    uVar5 = 10;
                  }
                  else {
                    uVar5 = 0xf;
                  }
                  *(undefined2 *)(iVar7 + 0xe) = 1;
                  *(undefined2 *)(iVar7 + 10) = uVar5;
                  uVar11 = (short)(uVar9 / 100) - 1;
                }
                else {
                  if (param_1 == 10) {
                    uVar5 = Settings_CountEnabledChannels();
                    iVar7 = *piVar3;
                    *(undefined2 *)(iVar7 + 10) = uVar5;
                    for (uVar9 = 0; uVar9 = uVar9 & 0xff, uVar9 < *(ushort *)(iVar7 + 10);
                        uVar9 = uVar9 + 1) {
                      if (*(char *)(iVar8 + 8) == *(char *)((int)puVar2 + uVar9 + 0x10))
                      goto LAB_0001ae12;
                    }
                    goto LAB_0001adc8;
                  }
                  if (param_1 == 0xb) {
                    iVar7 = *piVar3;
                    *(undefined2 *)(iVar7 + 10) = 4;
                    uVar11 = (ushort)*(byte *)(iVar8 + 3);
                  }
                  else {
                    if (param_1 != 0xc) {
                      return 2;
                    }
                    iVar7 = *piVar3;
                    *(undefined2 *)(iVar7 + 10) = 3;
                    uVar11 = (ushort)*(byte *)(iVar8 + 4);
                  }
                }
                *(ushort *)(iVar7 + 6) = uVar11;
              }
              goto LAB_0001adc8;
            }
            uVar11 = (ushort)(byte)puVar2[2];
            if ((byte)puVar2[2] != 0) {
              uVar11 = 1;
            }
            iVar8 = *piVar3;
            *(ushort *)(iVar8 + 0xe) = uVar11;
            *(ushort *)(iVar8 + 6) = (ushort)*(byte *)((int)puVar2 + 9) - *(short *)(iVar8 + 0xe);
            sVar10 = 8 - *(short *)(iVar8 + 0xe);
          }
          *(short *)(iVar8 + 10) = sVar10;
LAB_0001adc8:
          iVar8 = *piVar3;
          if (*(ushort *)(iVar8 + 10) <= *(ushort *)(iVar8 + 6)) {
            *(undefined2 *)(iVar8 + 6) = 0;
          }
          if ((param_1 == 10 || param_1 == 0) || param_1 == 1) {
            uVar1 = *(undefined1 *)(DAT_0001b084 + 1);
            uVar6 = 0x12;
          }
          else {
            uVar1 = *(undefined1 *)(DAT_0001b084 + 1);
            uVar6 = 0x11;
          }
          Gui_ShowScreen(uVar6,uVar1);
          return 0;
        }
        Settings_Defaults();
        Buzzer_SetVolume(*(undefined1 *)(iVar8 + 3));
        Backlight_SetLevel(*(undefined1 *)(iVar8 + 4));
        Buzzer_PlayMelody(7);
        goto LAB_0001ad2a;
      }
      Settings_CommitIfChanged();
      Charger_SetHold(1);
      uVar6 = 9;
    }
    Gui_ShowScreen(uVar6,0);
  }
  return 1;
}

// ===== 0001ae9e Menu_IdleTimeout

/* fuzzy 0.82 from 0x0801331e */

longlong Menu_IdleTimeout(void)

{
  uint uVar1;
  uint unaff_r7;
  
  uVar1 = *(int *)(*DAT_0001b070 + 0x2c) + 500;
  *(uint *)(*DAT_0001b070 + 0x2c) = uVar1;
  if (uVar1 < 0xea61) {
    return (ulonglong)unaff_r7 << 0x20;
  }
  Gui_GoHome();
  return CONCAT44(unaff_r7,1);
}

// ===== 0001af16 Menu_BuildItems

/* fuzzy 0.91 from 0x0801339e */

void Menu_BuildItems(void)

{
  ushort uVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  byte bVar7;
  uint uVar8;
  bool bVar9;
  
  piVar3 = DAT_0001b070;
  *(undefined4 *)(*DAT_0001b070 + 0x50) = DAT_0001b088;
  uVar4 = Lang_GetString(4);
  iVar6 = *piVar3;
  *(undefined4 *)(iVar6 + 0x54) = uVar4;
  *(undefined4 *)(iVar6 + 0x58) = DAT_0001b08c;
  *(undefined4 *)(iVar6 + 0x60) = DAT_0001b090;
  *(undefined4 *)(iVar6 + 0x68) = DAT_0001b094;
  *(undefined4 *)(iVar6 + 0x5c) = DAT_0001b098;
  *(undefined4 *)(iVar6 + 0x2c) = 0;
  Settings_LoadToEdit();
  *DAT_0001b09c = 0;
  Menu_AddItem();
  Menu_AddItem(1);
  Menu_AddItem(2);
  iVar6 = Settings_NeedsConfirm();
  if (iVar6 == 0) {
    Menu_frag_0001d75a(2);
  }
  else {
    Menu_frag_0001d722(2);
  }
  iVar6 = Board_IsSingle();
  if ((iVar6 == 0) && (iVar6 = SlaveUpdate_GetSlaveCount(), 1 < iVar6)) {
    Menu_AddItem(3);
  }
  Menu_AddItem(5);
  Menu_AddItem(0xc);
  Menu_AddItem(0xb);
  iVar6 = DAT_0001b030;
  *(undefined2 *)(DAT_0001b030 + 0x1e) = 0xff;
  uVar5 = Settings_CountEnabledChannels();
  if (1 < uVar5) {
    Menu_AddItem(10);
  }
  Menu_AddItem(4);
  Menu_AddItem(0xd);
  Menu_AddItem(9);
  uVar5 = Settings_CountEnabledChannels();
  iVar2 = DAT_0001b038;
  if (1 < uVar5) {
    uVar1 = *(ushort *)(iVar6 + 0x1e);
    uVar5 = (uint)uVar1;
    bVar9 = (int)(uVar5 << 0x1f) < 0;
    if (bVar9) {
      *(undefined1 *)(DAT_0001b038 + 0x10) = 0;
    }
    uVar8 = (uint)bVar9;
    if ((int)(uVar5 << 0x1b) < 0) {
      *(undefined1 *)(iVar2 + uVar8 + 0x10) = 4;
      uVar8 = uVar8 + 1;
    }
    if ((int)(uVar5 << 0x1a) < 0) {
      *(undefined1 *)(iVar2 + uVar8 + 0x10) = 5;
      uVar8 = uVar8 + 1;
    }
    if ((int)(uVar5 << 0x19) < 0) {
      *(undefined1 *)(iVar2 + uVar8 + 0x10) = 6;
      uVar8 = uVar8 + 1;
    }
    if ((uVar1 & 0xc0) != 0) {
      *(undefined1 *)(iVar2 + uVar8 + 0x10) = 7;
      uVar8 = uVar8 + 1;
    }
    if ((int)(uVar5 << 0x1c) < 0) {
      *(undefined1 *)(iVar2 + uVar8 + 0x10) = 3;
      uVar8 = uVar8 + 1;
    }
    bVar7 = (byte)uVar8;
    if ((int)(uVar5 << 0x1e) < 0) {
      *(undefined1 *)(iVar2 + uVar8 + 0x10) = 1;
      bVar7 = bVar7 + 1;
    }
    if ((int)(uVar5 << 0x1d) < 0) {
      *(undefined1 *)(iVar2 + (uint)bVar7 + 0x10) = 2;
    }
  }
  return;
}

// ===== 0001d33e Msg_Callback_frag_0001d33e

/* compiler fragment; callers: Msg_Callback */

void Msg_Callback_frag_0001d33e(void)

{
  GUI_SetFont(*DAT_0001d5e4);
  return;
}

// ===== 0001d346 frag_0001d346

/* compiler fragment; callers:  */

void frag_0001d346(void)

{
  WM_GetClientRect();
  return;
}

// ===== 0001d3c2 frag_0001d3c2

/* compiler fragment; callers:  */

void frag_0001d3c2(int param_1)

{
  WM_RestartTimer(*(undefined4 *)(param_1 + 0xc),500);
  return;
}

// ===== 0001d3ce frag_0001d3ce

/* compiler fragment; callers:  */

void frag_0001d3ce(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 0001d442 Msg_Callback

void Msg_Callback(int *param_1)

{
  char cVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  uint uVar7;
  short local_1c;
  short local_1a;
  short local_18;
  short local_16;
  
  iVar5 = DAT_0001d5dc;
  iVar4 = *param_1;
  if (iVar4 == 1 || iVar4 == 0xb) {
    return;
  }
  if (iVar4 == 0xe) {
    if (*(int *)(param_1[3] + 4) == 0) {
      return;
    }
    cVar1 = *(char *)(DAT_0001d5dc + 1);
    if ((cVar1 == '\x04' || cVar1 == '\x05') || cVar1 == '\x06') {
      Gui_GoHome();
      return;
    }
    return;
  }
  if (iVar4 != 0xf) {
    if (iVar4 == 0x15) {
      iVar5 = 0x1802;
    }
    else {
      if (iVar4 != 0x1e) {
        if (iVar4 == 0x113) {
          return;
        }
        WM_DefaultProc();
        return;
      }
      iVar5 = 0;
    }
    param_1[3] = iVar5;
    return;
  }
  WM_GetClientRect(&local_1c);
  piVar3 = DAT_0001d5e8;
  GUI_DrawWithColor(&local_1c,*(undefined4 *)*DAT_0001d5e8);
  local_1c = local_1c + 10;
  local_18 = local_18 + -10;
  local_1a = local_1a + 0x3c;
  local_16 = local_16 + -0x3c;
  GUI_DrawWithColor(&local_1c,*(undefined4 *)(*piVar3 + 8));
  GUI_SetColor(*(undefined4 *)(*piVar3 + 0xc));
  GUI_SetBkColor(*(undefined4 *)(*piVar3 + 8));
  Msg_Callback_frag_0001d33e();
  uVar2 = DAT_0001d5e0;
  cVar1 = *(char *)(iVar5 + 1);
  if (cVar1 == '\0') {
    uVar7 = (*DAT_0001d5f4 + 0x32U) / 100;
    Ui_BuildGradient(0xffffff,*(undefined4 *)(*piVar3 + 8));
    GUI_DrawBitmap(DAT_0001d5f8,0x6e,0x82);
    local_1a = 0xa0;
    local_16 = 0xbe;
    vsprintf(uVar2,100,s__d__dV_<_d__d__d__dV>_0001d614,uVar7 / 10,uVar7 % 10,4,8,0xe,0);
  }
  else {
    pcVar6 = &DAT_0001d5d8;
    if (cVar1 != '\x01') {
      if (cVar1 == '\x02') {
        pcVar6 = s_Error__04d_0001d640;
      }
      else if (cVar1 == '\x04') {
        vsprintf(DAT_0001d5e0,100,s_Unlock_Error__0001d64c);
        goto LAB_0001d580;
      }
    }
    vsprintf(DAT_0001d5e0,100,pcVar6);
  }
LAB_0001d580:
  GUI_DispStringInRect(uVar2,&local_1c,0xe);
  return;
}

// ===== 0001d690 Menu_SetDisabled

/* exact 1.00 from 0x08016404 */

void Menu_SetDisabled(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(*(int *)(DAT_0001e1f0 + 4) + 0x20);
  if (param_1 < *(byte *)(*(int *)(DAT_0001e1f0 + 4) + 0x30)) {
    *puVar1 = 1 << (param_1 & 0xff) | *puVar1;
  }
  return;
}

// ===== 0001d69c Menu_IsDisabled

/* fuzzy 0.86 from 0x08016420 */

bool Menu_IsDisabled(uint param_1)

{
  if (param_1 < *(byte *)(*(int *)(DAT_0001e1f0 + 4) + 0x30)) {
    return (*(uint *)(*(int *)(DAT_0001e1f0 + 4) + 0x20) >> (param_1 & 0xff) & 1) != 0;
  }
  return false;
}

// ===== 0001d6bc Menu_ClrDisabled

/* exact 1.00 from 0x08016444 */

void Menu_ClrDisabled(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(*(int *)(DAT_0001e1f0 + 4) + 0x20);
  if (param_1 < *(byte *)(*(int *)(DAT_0001e1f0 + 4) + 0x30)) {
    *puVar1 = *puVar1 & ~(1 << (param_1 & 0xff));
  }
  return;
}

// ===== 0001d6c8 Menu_SetHidden

/* exact 1.00 from 0x08016462 */

void Menu_SetHidden(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(*(int *)(DAT_0001e1f0 + 4) + 0x24);
  if (param_1 < *(byte *)(*(int *)(DAT_0001e1f0 + 4) + 0x30)) {
    *puVar1 = 1 << (param_1 & 0xff) | *puVar1;
  }
  return;
}

// ===== 0001d6e4 Menu_IsHidden

/* fuzzy 0.86 from 0x0801647e */

bool Menu_IsHidden(uint param_1)

{
  if (param_1 < *(byte *)(*(int *)(DAT_0001e1f0 + 4) + 0x30)) {
    return (*(uint *)(*(int *)(DAT_0001e1f0 + 4) + 0x24) >> (param_1 & 0xff) & 1) != 0;
  }
  return false;
}

// ===== 0001d704 Menu_ClrHidden

/* exact 1.00 from 0x080164a2 */

void Menu_ClrHidden(uint param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(*(int *)(DAT_0001e1f0 + 4) + 0x24);
  if (param_1 < *(byte *)(*(int *)(DAT_0001e1f0 + 4) + 0x30)) {
    *puVar1 = *puVar1 & ~(1 << (param_1 & 0xff));
  }
  return;
}

// ===== 0001d722 Menu_frag_0001d722

/* compiler fragment; callers: MenuFactory_GetTitle,Menu_BuildItems,Menu_Callback,Menu_SetValue */

undefined4 Menu_frag_0001d722(void)

{
  uint uVar1;
  int iVar2;
  undefined4 unaff_r7;
  undefined8 uVar3;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    uVar3 = nop_0001d7ce();
    iVar2 = (int)((ulonglong)uVar3 >> 0x20);
    uVar3 = frag_0001d7ac((int)uVar3,iVar2,*(undefined4 *)(iVar2 + 0x14));
    *(int *)((int)((ulonglong)uVar3 >> 0x20) + 0x14) = (int)uVar3;
  }
  return unaff_r7;
}

// ===== 0001d73a Menu_IsChecked

longlong Menu_IsChecked(void)

{
  uint uVar1;
  uint unaff_r7;
  undefined8 uVar2;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    uVar2 = nop_0001d7ce();
    return CONCAT44(unaff_r7,(uint)((*(uint *)((int)((ulonglong)uVar2 >> 0x20) + 0x14) >>
                                     ((uint)uVar2 & 0xff) & 1) != 0));
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0001d75a Menu_frag_0001d75a

/* compiler fragment; callers: Menu_BuildItems,Menu_Callback,Menu_SetValue */

undefined4 Menu_frag_0001d75a(void)

{
  uint uVar1;
  int iVar2;
  undefined4 unaff_r7;
  undefined8 uVar3;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    uVar3 = nop_0001d7ce();
    iVar2 = (int)((ulonglong)uVar3 >> 0x20);
    uVar3 = frag_0001d7d6((int)uVar3,iVar2,*(undefined4 *)(iVar2 + 0x14));
    *(int *)((int)((ulonglong)uVar3 >> 0x20) + 0x14) = (int)uVar3;
  }
  return unaff_r7;
}

// ===== 0001d772 Menu_RedrawAll

void Menu_RedrawAll(void)

{
  int iVar1;
  uint uVar2;
  
  for (uVar2 = 0; iVar1 = *(int *)(DAT_0001e1f0 + 4), uVar2 < *(byte *)(iVar1 + 0x30);
      uVar2 = uVar2 + 1) {
    Menu_frag_0001e104(iVar1,iVar1 + uVar2);
    Menu_frag_0001d794();
  }
  return;
}

// ===== 0001d794 Menu_frag_0001d794

/* compiler fragment; callers: List_OnKey,Menu_OnKey,Menu_RedrawAll,Menu_SetValue,Value_OnKey */

undefined4 Menu_frag_0001d794(void)

{
  uint uVar1;
  int iVar2;
  undefined4 unaff_r7;
  undefined8 uVar3;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    uVar3 = nop_0001d7ce();
    iVar2 = (int)((ulonglong)uVar3 >> 0x20);
    uVar3 = frag_0001d7ac((int)uVar3,iVar2,*(undefined4 *)(iVar2 + 0x18));
    *(int *)((int)((ulonglong)uVar3 >> 0x20) + 0x18) = (int)uVar3;
  }
  return unaff_r7;
}

// ===== 0001d7ac frag_0001d7ac

/* compiler fragment; callers:  */

uint frag_0001d7ac(uint param_1,undefined4 param_2,uint param_3)

{
  return 1 << (param_1 & 0xff) | param_3;
}

// ===== 0001d7b6 Menu_Callback_frag_0001d7b6

/* compiler fragment; callers: Menu_Callback */

undefined4 Menu_Callback_frag_0001d7b6(void)

{
  uint uVar1;
  int iVar2;
  undefined4 unaff_r7;
  undefined8 uVar3;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    uVar3 = nop_0001d7ce();
    iVar2 = (int)((ulonglong)uVar3 >> 0x20);
    uVar3 = frag_0001d7d6((int)uVar3,iVar2,*(undefined4 *)(iVar2 + 0x18));
    *(int *)((int)((ulonglong)uVar3 >> 0x20) + 0x18) = (int)uVar3;
  }
  return unaff_r7;
}

// ===== 0001d7ce nop_0001d7ce

/* compiler fragment; callers: Menu_IsChanged,Menu_IsChecked,Menu_IsRedraw */

void nop_0001d7ce(void)

{
  return;
}

// ===== 0001d7d6 frag_0001d7d6

/* compiler fragment; callers:  */

uint frag_0001d7d6(uint param_1,undefined4 param_2,uint param_3)

{
  return param_3 & ~(1 << (param_1 & 0xff));
}

// ===== 0001d802 Menu_frag_0001d802

/* compiler fragment; callers: Menu_Callback,Menu_OnSelect */

undefined4 Menu_frag_0001d802(void)

{
  uint uVar1;
  int iVar2;
  undefined4 unaff_r7;
  undefined8 uVar3;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    uVar3 = nop_0001d7ce();
    iVar2 = (int)((ulonglong)uVar3 >> 0x20);
    uVar3 = frag_0001d7ac((int)uVar3,iVar2,*(undefined4 *)(iVar2 + 0x1c));
    *(int *)((int)((ulonglong)uVar3 >> 0x20) + 0x1c) = (int)uVar3;
  }
  return unaff_r7;
}

// ===== 0001d81a Menu_DrawItem_frag_0001d81a

/* compiler fragment; callers: Menu_DrawItem */

undefined4 Menu_DrawItem_frag_0001d81a(void)

{
  uint uVar1;
  int iVar2;
  undefined4 unaff_r7;
  undefined8 uVar3;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    uVar3 = nop_0001d7ce();
    iVar2 = (int)((ulonglong)uVar3 >> 0x20);
    uVar3 = frag_0001d7d6((int)uVar3,iVar2,*(undefined4 *)(iVar2 + 0x1c));
    *(int *)((int)((ulonglong)uVar3 >> 0x20) + 0x1c) = (int)uVar3;
  }
  return unaff_r7;
}

// ===== 0001d832 Menu_IsRedraw

longlong Menu_IsRedraw(void)

{
  uint uVar1;
  uint unaff_r7;
  undefined8 uVar2;
  
  uVar1 = Menu_FindItem();
  if (uVar1 < 0x20) {
    uVar2 = nop_0001d7ce();
    return CONCAT44(unaff_r7,(uint)((*(uint *)((int)((ulonglong)uVar2 >> 0x20) + 0x1c) >>
                                     ((uint)uVar2 & 0xff) & 1) != 0));
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0001d852 Menu_DrawItem

void Menu_DrawItem(uint param_1)

{
  ushort uVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  char *pcVar5;
  ushort *puVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  bool bVar15;
  short local_48;
  short local_46;
  short local_44;
  short local_42;
  undefined1 auStack_40 [2];
  short local_3e;
  undefined2 local_3c;
  short local_3a;
  int local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  undefined4 local_28;
  
  uVar10 = DAT_0001e1f8;
  uVar4 = DAT_0001e1f4;
  iVar3 = DAT_0001e1f0;
  iVar12 = *(int *)(DAT_0001e1f0 + 4);
  iVar8 = Menu_IsRedraw((int)*(char *)((uint)*(byte *)(iVar12 + param_1 + 0x31) + iVar12 + 0x37));
  Menu_DrawItem_frag_0001d81a
            ((int)*(char *)((uint)*(byte *)(iVar12 + param_1 + 0x31) + iVar12 + 0x37));
  iVar13 = *(int *)(iVar3 + 4);
  iVar14 = (int)*(char *)((uint)*(byte *)(iVar13 + param_1 + 0x31) + iVar13 + 0x37);
  iVar9 = Menu_IsChecked(iVar14);
  iVar12 = DAT_0001e204;
  if (iVar9 == 0) {
    if (*(ushort *)(iVar13 + 0xe) == param_1) {
      local_2c = 0xffffff;
      local_28 = uVar10;
      if (*(char *)(iVar13 + 1) != '\0') {
        local_28 = *(undefined4 *)(iVar13 + 0x58);
      }
      goto LAB_0001d8ca;
    }
  }
  else if (*(ushort *)(iVar13 + 0xe) == param_1) {
    local_2c = 0xffffff;
    local_28 = DAT_0001e1fc;
    goto LAB_0001d8ca;
  }
  local_2c = uVar4;
  local_28 = 0xffffff;
LAB_0001d8ca:
  if (iVar14 == 9) {
    local_38 = DAT_0001e200;
    local_34 = Lang_GetString(2);
    sprintf(iVar12,&DAT_0001e238);
    local_30 = iVar12;
  }
  else {
    (**(code **)(iVar13 + 0x5c))(&local_38,iVar14);
  }
  GUI_SetBkColor(local_28);
  GUI_SetColor(local_2c);
  Menu_frag_0001e0fc();
  local_48 = 5;
  local_44 = 0xea;
  local_42 = (short)param_1 * 0x34;
  local_46 = local_42 + 0x23;
  local_42 = local_42 + 0x56;
  iVar12 = Menu_IsDisabled(param_1);
  if (iVar12 == 1) {
    Menu_ClrDisabled(param_1);
    GUI_DrawWithColor(&local_48,local_28);
  }
  local_48 = local_48 + 5;
  if ((local_38 != 0) && (iVar8 == 0)) {
    sVar7 = local_46 + 2;
    local_42 = local_46 + 0x1b;
    local_44 = *DAT_0001e208 + local_48;
    local_46 = sVar7;
    if (*(ushort *)(*(int *)(iVar3 + 4) + 0xe) != param_1) {
      GUI_SetColor(uVar4);
    }
    Text_DrawWrapped(&local_48,local_38,0xe);
    local_46 = local_46 + -2;
  }
  if ((local_34 != 0) && (iVar8 == 0)) {
    nop_0001dadc();
    local_3c = 0xea;
    local_3e = local_46 + 1;
    local_3a = local_46 + 0x1a;
    GUI_SetBkColor(local_28);
    GUI_SetColor(local_2c);
    Text_DrawInRect(local_34,auStack_40,0xc);
  }
  uVar4 = DAT_0001e210;
  pcVar5 = DAT_0001e20c;
  if (local_30 != 0) {
    nop_0001dadc();
    local_3c = 0xe4;
    local_3e = local_46 + 0x1b;
    local_3a = local_46 + 0x33;
    if (iVar8 == 1) {
      GUI_SetColor(uVar4);
      Text_DrawGradientAligned(local_30,auStack_40,0xc);
    }
    else if (*pcVar5 == '\x10') {
      if (*(ushort *)(*(int *)(iVar3 + 4) + 0xe) == param_1) {
        uVar10 = uVar4;
      }
      GUI_SetColor(uVar10);
      Text_DrawInRect(local_30,auStack_40,0xc);
    }
  }
  puVar6 = DAT_0001e214;
  iVar12 = *(int *)(iVar3 + 4);
  uVar11 = (uint)*(byte *)(iVar12 + 1);
  bVar15 = uVar11 == 0;
  if (bVar15) {
    uVar11 = (uint)*(ushort *)(iVar12 + 0xe);
  }
  if (bVar15 && uVar11 == param_1) {
    iVar8 = (uint)*(ushort *)(iVar12 + 6) - (uint)*DAT_0001e214;
    uVar1 = DAT_0001e214[1];
    iVar12 = (int)local_42;
    if (pcVar5[1] == '\x02') {
      iVar8 = iVar8 + -0x22;
    }
    GUI_SetBkColor(DAT_0001e1fc);
    GUI_SetColor(uVar4);
    GUI_DrawBitmap(puVar6,iVar8,iVar12 + (0x1a - uVar1 >> 1));
  }
  WM_GetClientRect(&local_48);
  iVar12 = DAT_0001e218;
  local_48 = local_48 + 1;
  local_44 = local_44 + -1;
  local_42 = local_42 + -3;
  local_46 = (local_42 - *(short *)(DAT_0001e218 + 2)) + 1;
  cVar2 = *pcVar5;
  bVar15 = cVar2 != '\x10';
  if (!bVar15) {
    cVar2 = *(char *)(iVar3 + 1);
  }
  if (bVar15 || cVar2 != '\x01') {
    GUI_DrawWithColor(&local_48,0xffffff);
  }
  else {
    GUI_SetColor(DAT_0001e21c);
    GUI_SetBkColor(0xffffff);
    Text_DrawWrapped(&local_48,iVar12,0xe);
  }
  return;
}

// ===== 0001dadc nop_0001dadc

/* compiler fragment; callers: Menu_DrawItem */

void nop_0001dadc(void)

{
  return;
}

// ===== 0001daea Menu_OnKey

undefined4 Menu_OnKey(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  char cVar2;
  int *piVar3;
  undefined1 uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  ushort *puVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  bool bVar13;
  
  iVar7 = DAT_0001e1f0;
  uVar9 = *(uint *)(DAT_0001e1f0 + 4);
  *(undefined4 *)(uVar9 + 0x28) = 0;
  *(undefined4 *)(uVar9 + 0x2c) = 0;
  puVar8 = (ushort *)(uVar9 + 0xe);
  if (param_1 == 0x11) {
    uVar1 = *puVar8;
    uVar11 = 0;
    if (*(char *)(uVar9 + uVar1 + 0x31) == '\0') {
LAB_0001dc0c:
      bVar13 = false;
      uVar9 = uVar11;
      if (param_2 == 1) {
        uVar6 = Buzzer_PlayMelody(4,param_4);
        return uVar6;
      }
LAB_0001dcc4:
      if (!bVar13) {
        return param_4;
      }
      uVar11 = (uint)*(byte *)(*puVar8 + uVar9 + 0x31);
      iVar12 = Menu_OnKey_frag_0001dd66(uVar9 + uVar11);
      piVar3 = DAT_0001e220;
      if (iVar12 == 0) {
        __aeabi_memclr(*DAT_0001e220,0x34);
        *(undefined1 *)(*piVar3 + 0x14) = 6;
        iVar12 = *piVar3;
        *(undefined2 *)(iVar12 + 0x10) = 1;
        *(undefined2 *)(iVar12 + 0xe) = 0;
        *(undefined1 *)(iVar12 + 0x12) = 6;
        iVar12 = (**(code **)(*(int *)(iVar7 + 4) + 0x60))
                           ((int)*(char *)(*(int *)(iVar7 + 4) + uVar11 + 0x37));
        if (iVar12 == 0) {
          Menu_frag_0001d794((int)*(char *)(*(int *)(iVar7 + 4) + uVar11 + 0x37));
          Menu_SetDisabled(*(undefined2 *)(*(int *)(iVar7 + 4) + 0xe));
          Menu_OnKey_frag_0001dd5e();
          iVar12 = *(int *)(iVar7 + 4);
          *(ushort *)(iVar12 + 0xc) =
               (ushort)*(byte *)((uint)*(ushort *)(iVar12 + 0xe) + iVar12 + 0x31);
          *(undefined1 *)(iVar12 + 1) = 0;
          *(undefined2 *)(*(int *)(iVar7 + 4) + 6) = 0x78;
          return param_4;
        }
        if (iVar12 == 1) {
          if (*(int *)(iVar7 + 8) == 0) {
            return param_4;
          }
          uVar6 = Ui_DeleteAllWindows(param_4);
          return uVar6;
        }
      }
      iVar7 = *(int *)(iVar7 + 8);
      if (iVar7 == 0) {
        return param_4;
      }
      goto LAB_0001dd4a;
    }
    if (uVar1 == 0) {
      *(undefined1 *)(iVar7 + 1) = 1;
      for (iVar12 = 0; iVar10 = *(int *)(iVar7 + 4), iVar12 < (int)(uint)*(byte *)(iVar10 + 0x30);
          iVar12 = iVar12 + 1) {
        Menu_OnKey_frag_0001dd56(iVar10 + iVar12,*(byte *)(iVar10 + iVar12 + 0x31) - 1);
        Menu_ClrDisabled(iVar12);
      }
      iVar12 = Menu_OnKey_frag_0001dd64(*(undefined1 *)(iVar10 + 0x31));
      iVar5 = Menu_OnKey_frag_0001dd64(*(undefined1 *)(iVar10 + 0x32));
      if (iVar12 != iVar5) {
        Menu_SetDisabled(*(undefined2 *)(iVar10 + 0xe));
      }
    }
    else {
      *puVar8 = uVar1 - 1;
      Menu_SetDisabled(uVar1 - 1);
      Menu_SetDisabled(*(ushort *)(*(int *)(iVar7 + 4) + 0xe) + 1);
      Menu_OnKey_frag_0001dd5e();
      Menu_SetHidden(*(ushort *)(*(int *)(iVar7 + 4) + 0xe) + 1);
    }
    if ((*(char *)(*(int *)(iVar7 + 4) + (uint)*(ushort *)(*(int *)(iVar7 + 4) + 0xe) + 0x31) ==
         '\0') && (param_2 != 1)) {
      uVar6 = 4;
    }
    else {
      uVar6 = 2;
    }
    Buzzer_PlayMelody(uVar6);
    uVar4 = 1;
    *(undefined1 *)(*(int *)(iVar7 + 4) + 3) = 1;
  }
  else {
    if (param_1 != 0x13) {
      bVar13 = param_1 == 0xd;
      goto LAB_0001dcc4;
    }
    cVar2 = *(char *)(*(byte *)(*puVar8 + uVar9 + 0x31) + uVar9 + 0x37);
    for (uVar11 = 0; (int)(uVar11 & 0xff) < (int)(*(byte *)(uVar9 + 0x30) - 1);
        uVar11 = (uVar11 & 0xff) + 1) {
      uVar1 = *puVar8;
      if (uVar1 == 0) {
        bVar13 = cVar2 == '\v';
LAB_0001dbf2:
        if (bVar13) {
          *(undefined1 *)(iVar7 + 1) = 0;
        }
        else {
          *(undefined1 *)(iVar7 + 1) = 1;
        }
        break;
      }
      if (uVar1 == 1) {
        bVar13 = cVar2 == '\n';
        goto LAB_0001dbf2;
      }
      if (uVar1 == 2) {
        bVar13 = cVar2 == '\x04';
        goto LAB_0001dbf2;
      }
      if (uVar1 == 3) {
        bVar13 = cVar2 == '\r';
        goto LAB_0001dbf2;
      }
      if (uVar1 == 4) {
        bVar13 = cVar2 == '\t';
        goto LAB_0001dbf2;
      }
    }
    uVar1 = *puVar8;
    uVar11 = (uint)*(byte *)(uVar9 + uVar1 + 0x31);
    if (uVar11 == *(ushort *)(uVar9 + 0x10) - 1) goto LAB_0001dc0c;
    if ((int)(uint)uVar1 < (int)(*(byte *)(uVar9 + 0x30) - 1)) {
      *puVar8 = uVar1 + 1;
      Menu_SetDisabled(uVar1 + 1);
      Menu_SetDisabled(*(ushort *)(*(int *)(iVar7 + 4) + 0xe) - 1);
      Menu_OnKey_frag_0001dd5e();
      Menu_SetHidden(*(ushort *)(*(int *)(iVar7 + 4) + 0xe) - 1);
    }
    else {
      iVar12 = 0;
      while( true ) {
        iVar10 = *(int *)(iVar7 + 4);
        if ((int)(uint)*(byte *)(iVar10 + 0x30) <= iVar12) break;
        Menu_OnKey_frag_0001dd56(iVar10 + iVar12,*(byte *)(iVar10 + iVar12 + 0x31) + 1);
        Menu_ClrDisabled(iVar12);
        iVar12 = iVar12 + 1;
      }
      iVar12 = Menu_OnKey_frag_0001dd64
                         (*(undefined1 *)(iVar10 + (uint)*(byte *)(iVar10 + 0x30) + 0x30));
      iVar5 = Menu_OnKey_frag_0001dd64
                        (*(undefined1 *)(iVar10 + (uint)*(byte *)(iVar10 + 0x30) + 0x2f));
      if (iVar12 != iVar5) {
        Menu_SetDisabled(*(undefined2 *)(iVar10 + 0xe));
      }
    }
    iVar12 = *(int *)(iVar7 + 4);
    if (((uint)*(byte *)((uint)*(ushort *)(iVar12 + 0xe) + iVar12 + 0x31) ==
         *(ushort *)(iVar12 + 0x10) - 1) && (*(undefined1 *)(iVar7 + 1) = 0, param_2 != 1)) {
      uVar6 = 4;
    }
    else {
      uVar6 = 3;
    }
    Buzzer_PlayMelody(uVar6);
    *(undefined1 *)(*(int *)(iVar7 + 4) + 3) = 1;
    uVar4 = 2;
  }
  **(undefined1 **)(iVar7 + 4) = uVar4;
  iVar7 = *(int *)(iVar7 + 8);
LAB_0001dd4a:
  uVar6 = WM_TimerRestartLocked(iVar7,0x401,param_4);
  return uVar6;
}

// ===== 0001dd56 Menu_OnKey_frag_0001dd56

/* compiler fragment; callers: Menu_OnKey */

void Menu_OnKey_frag_0001dd56(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x31) = param_2;
  Menu_SetHidden();
  return;
}

// ===== 0001dd5e Menu_OnKey_frag_0001dd5e

/* compiler fragment; callers: Menu_OnKey */

void Menu_OnKey_frag_0001dd5e(void)

{
  int unaff_r6;
  
  Menu_SetHidden(*(undefined2 *)(*(int *)(unaff_r6 + 4) + 0xe));
  return;
}

// ===== 0001dd64 Menu_OnKey_frag_0001dd64

/* compiler fragment; callers: Menu_OnKey */

void Menu_OnKey_frag_0001dd64(int param_1)

{
  int unaff_r4;
  
  Menu_IsChecked((int)*(char *)(unaff_r4 + param_1 + 0x37));
  return;
}

// ===== 0001dd66 Menu_OnKey_frag_0001dd66

/* compiler fragment; callers: Menu_OnKey */

void Menu_OnKey_frag_0001dd66(int param_1)

{
  Menu_IsChecked((int)*(char *)(param_1 + 0x37));
  return;
}

// ===== 0001dd6c Menu_DrawTitle

/* fuzzy 0.98 from 0x08016c28 */

void Menu_DrawTitle(void)

{
  byte bVar1;
  short sVar2;
  ushort *puVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  GUI_SetColor(0);
  GUI_SetBkColor(0xffffff);
  uVar5 = DAT_0001e204;
  iVar8 = DAT_0001e1f0;
  GUI_SetFont(*DAT_0001e224);
  vsprintf(uVar5,100,&DAT_0001e0d8,*(undefined4 *)(*(int *)(iVar8 + 4) + 0x54));
  puVar3 = *(ushort **)(*(int *)(iVar8 + 4) + 0x50);
  iVar8 = 0x15;
  if (puVar3 != (ushort *)0x0) {
    iVar8 = *puVar3 + 0x15;
  }
  iVar4 = GUI_GetFontSizeY();
  GUI_DispStringAt(uVar5,iVar8,(0x1e - iVar4) / 2);
  iVar8 = GUI__GetBaseline();
  iVar4 = *DAT_00024c18;
  iVar8 = *(short *)(iVar4 + 0x24) - iVar8;
  bVar1 = *(byte *)(*(int *)(iVar4 + 0x1c) + 0x19);
  sVar2 = *(short *)(iVar4 + 0x22);
  GUI_Lock();
  uVar5 = LCD__CallDriver(4);
  iVar4 = *(int *)(*(int *)(DAT_0002a428 + 0xc) + 0x4c);
  iVar6 = *(int *)(*(int *)(DAT_0002a428 + 0xc) + 0x50);
  iVar9 = sVar2 + iVar4;
  iVar4 = iVar4 + 4000;
  iVar7 = iVar8 + iVar6;
  iVar6 = iVar8 + -1 + (uint)bVar1 + iVar6;
  local_20 = (undefined2)iVar9;
  local_1c = (undefined2)iVar4;
  local_1e = (undefined2)iVar7;
  local_1a = (undefined2)iVar6;
  iVar8 = WM__InitIVRSearch(&local_20);
  while (iVar8 != 0) {
    LCD_FillRect(iVar9,iVar7,iVar4,iVar6);
    iVar8 = WM__GetNextIVR();
  }
  LCD__CallDriver(uVar5);
  GUI_Unlock();
  return;
}

// ===== 0001ddc8 Menu_Callback

/* fuzzy 0.85 from 0x08016c8c */

undefined8 Menu_Callback(int *param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  code *pcVar6;
  ushort uVar7;
  uint unaff_r4;
  char cVar8;
  int iVar9;
  uint uVar10;
  int unaff_r11;
  undefined8 uVar11;
  short local_30;
  undefined2 uStack_2e;
  short local_2c;
  undefined2 uStack_2a;
  
  iVar5 = DAT_0001e1f0;
  iVar2 = *param_1;
  if (iVar2 == 1) {
    uVar11 = Menu_Callback_frag_0001e0ee();
    uVar10 = (uint)uVar11;
    cVar8 = '\0';
    if (uVar10 < unaff_r4) {
      uVar4 = (uint)*(ushort *)((int)((ulonglong)uVar11 >> 0x20) + 4);
      if ((int)unaff_r4 <= (int)(uVar10 + uVar4 + -1)) {
        uVar4 = unaff_r4 - uVar10;
      }
      cVar8 = (char)uVar4;
      unaff_r4 = uVar10;
    }
    for (uVar10 = 0; uVar10 < unaff_r4; uVar10 = uVar10 + 1) {
      *(char *)(*(int *)(iVar5 + 4) + uVar10 + 0x31) = cVar8 + (char)uVar10;
      Menu_ClrDisabled(uVar10);
      Menu_ClrHidden(uVar10);
      iVar2 = *(int *)(iVar5 + 4);
      if (*(ushort *)(iVar2 + 0xc) == (ushort)*(byte *)(iVar2 + uVar10 + 0x31)) {
        *(short *)(iVar2 + 0xe) = (short)uVar10;
        Menu_SetDisabled(uVar10);
      }
    }
  }
  else if (iVar2 == 0xb) {
    *(undefined4 *)(DAT_0001e1f0 + 8) = 0;
    *(undefined1 *)(iVar5 + 1) = 1;
  }
  else if (iVar2 == 0xe) {
    if (*(int *)(param_1[3] + 4) != 0) {
      *(undefined2 *)(*(int *)(DAT_0001e1f0 + 4) + 8) = 0;
      Menu_OnKey(*(undefined4 *)param_1[3],((undefined4 *)param_1[3])[1]);
    }
  }
  else if (iVar2 == 0xf) {
    WM_GetClientRect(&local_30);
    GUI_DrawWithColor(&local_30,0xffffff);
    GUI_SetColor(DAT_0001e1f4);
    GUI_SetBkColor(0xffffff);
    Menu_frag_0001e0fc();
    if (*(char *)(DAT_0001e20c + 1) != '\x02' && *(char *)(DAT_0001e20c + 1) != '\x01') {
      iVar2 = *(int *)(*(int *)(iVar5 + 4) + 0x50);
      if (iVar2 != 0) {
        GUI_DrawBitmap(iVar2,0xb,(0x22 - *(ushort *)(iVar2 + 2) >> 1) - 1);
      }
      Menu_DrawTitle();
    }
    GUI_SetColor(DAT_0001e228);
    WM_GetClientRect(&local_30);
    GUI_DrawVLine(0x20,local_30 + 5,local_2c + -5);
    uVar10 = (uint)*(ushort *)(*(int *)(iVar5 + 4) + 0x10);
    uVar4 = (uint)*(byte *)(*(int *)(iVar5 + 4) + 0x30);
    if (uVar4 < uVar10) {
      uVar10 = uVar4;
    }
    for (iVar2 = 0; iVar2 < (int)uVar10; iVar2 = iVar2 + 1) {
      Menu_DrawItem(iVar2);
    }
    **(undefined1 **)(iVar5 + 4) = 0;
  }
  else {
    if (iVar2 == 0x15) {
      iVar5 = 0x1800;
    }
    else {
      if (iVar2 != 0x1e) {
        if (iVar2 == 0x2f) {
          uVar10 = Menu_Callback_frag_0001e0ee();
          bVar1 = false;
          if (uVar10 < unaff_r4) {
            unaff_r4 = uVar10;
          }
          for (uVar10 = 0; iVar2 = *(int *)(iVar5 + 4), uVar10 < unaff_r4; uVar10 = uVar10 + 1) {
            iVar9 = Menu_IsChanged();
            if (iVar9 == 1) {
              Menu_Callback_frag_0001d7b6
                        ((int)*(char *)((uint)*(byte *)(unaff_r11 + 0x31) + iVar2 + 0x37));
              Menu_SetHidden(uVar10);
              if (uVar10 == *(ushort *)(*(int *)(iVar5 + 4) + 0xe)) {
                Menu_SetDisabled(uVar10);
              }
              bVar1 = true;
            }
          }
          if ((*(char *)(iVar2 + 2) == '\x01') || (bVar1)) {
            *(undefined4 *)(iVar2 + 0x1c) = 0;
            WM_TimerRestartLocked(param_1[1],0x401);
          }
          uVar3 = WM_GetDesktopWindow();
          WM_TimerRestartLocked(uVar3,0x401);
        }
        else if (iVar2 == 0x113) {
          WM_RestartTimer(param_1[3],500);
          Ui_SampleBoardFlags();
          Ui_RefreshChannelMasks();
          Job_UpdateRunFlags();
          Job_DispatchStarts();
          if (*DAT_0001e22c == '\0') {
            Menu_frag_0001d75a(4);
          }
          else {
            Menu_frag_0001d722(4);
          }
          pcVar6 = *(code **)(*(int *)(iVar5 + 4) + 0x68);
          if (pcVar6 != (code *)0x0) {
            iVar2 = (*pcVar6)();
            if (iVar2 != 0) goto LAB_0001e0d4;
            iVar2 = *(int *)(iVar5 + 4);
            if (*(char *)(iVar2 + 1) == '\x01') {
              bVar1 = false;
              uVar10 = (uint)*(ushort *)(iVar2 + 0x10);
              if ((uint)*(byte *)(iVar2 + 0x30) < (uint)*(ushort *)(iVar2 + 0x10)) {
                uVar10 = (uint)*(byte *)(iVar2 + 0x30);
              }
              for (uVar4 = 0; uVar4 < uVar10; uVar4 = uVar4 + 1) {
                iVar9 = *(int *)(iVar5 + 4);
                iVar2 = Menu_IsChanged();
                if (iVar2 == 1) {
                  bVar1 = true;
                  Menu_Callback_frag_0001d7b6
                            ((int)*(char *)((uint)*(byte *)(unaff_r11 + 0x31) + iVar9 + 0x37));
                  Menu_frag_0001e104(*(int *)(iVar5 + 4),*(int *)(iVar5 + 4) + uVar4);
                  Menu_frag_0001d802();
                  Menu_SetHidden(uVar4);
                }
              }
              if (bVar1) {
                WM_TimerRestartLocked(param_1[1],0x401);
              }
            }
          }
          iVar2 = *(int *)(iVar5 + 4);
          if ((*(ushort *)(iVar2 + 10) != 0) &&
             (uVar7 = *(short *)(iVar2 + 8) + 1, *(ushort *)(iVar2 + 8) = uVar7,
             *(ushort *)(iVar2 + 10) <= uVar7)) {
            Buzzer_PlayMelody(1);
            (**(code **)(*(int *)(iVar5 + 4) + 100))();
          }
        }
        else if (iVar2 == 0x401) {
          uVar3 = WM_SelectWindow(param_1[1]);
          if (*(char *)(*(int *)(iVar5 + 4) + 2) == '\x01') {
            *(undefined1 *)(*(int *)(iVar5 + 4) + 2) = 0;
            Menu_DrawTitle();
          }
          if (*(char *)(*(int *)(iVar5 + 4) + 3) == '\x01') {
            *(undefined1 *)(*(int *)(iVar5 + 4) + 3) = 0;
          }
          iVar9 = *(int *)(iVar5 + 4);
          iVar2 = Menu_IsRedraw((int)*(char *)((uint)*(byte *)((uint)*(ushort *)(iVar9 + 0xe) +
                                                               iVar9 + 0x31) + iVar9 + 0x37));
          if (iVar2 == 1) {
            Menu_SetHidden(*(undefined2 *)(iVar9 + 0xe));
          }
          uVar10 = (uint)*(ushort *)(*(int *)(iVar5 + 4) + 0x10);
          uVar4 = (uint)*(byte *)(*(int *)(iVar5 + 4) + 0x30);
          if (uVar4 < uVar10) {
            uVar10 = uVar4;
          }
          for (uVar4 = 0; uVar4 < uVar10; uVar4 = uVar4 + 1) {
            iVar2 = Menu_IsHidden(uVar4);
            if (iVar2 == 1) {
              Menu_ClrHidden(uVar4);
              Menu_DrawItem(uVar4);
            }
          }
          iVar5 = *(int *)(iVar5 + 4);
          *(undefined4 *)(iVar5 + 0x18) = 0;
          *(undefined4 *)(iVar5 + 0x1c) = 0;
          WM_SelectWindow(uVar3);
        }
        else {
          WM_DefaultProc(param_1);
        }
        goto LAB_0001e0d4;
      }
      *(char *)(*(int *)(DAT_0001e1f0 + 4) + 1) = (char)param_1[3];
      iVar5 = 0;
    }
    param_1[3] = iVar5;
  }
LAB_0001e0d4:
  return CONCAT26(uStack_2a,CONCAT24(local_2c,CONCAT22(uStack_2e,local_30)));
}

// ===== 0001e0dc Menu_IsChanged

longlong Menu_IsChanged(void)

{
  uint uVar1;
  uint unaff_r7;
  int unaff_r9;
  int unaff_r10;
  undefined8 uVar2;
  
  uVar1 = Menu_FindItem((int)*(char *)((uint)*(byte *)(unaff_r10 + unaff_r9 + 0x31) + unaff_r10 +
                                      0x37));
  if (uVar1 < 0x20) {
    uVar2 = nop_0001d7ce();
    return CONCAT44(unaff_r7,(uint)((*(uint *)((int)((ulonglong)uVar2 >> 0x20) + 0x18) >>
                                     ((uint)uVar2 & 0xff) & 1) != 0));
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0001e0ee Menu_Callback_frag_0001e0ee

/* compiler fragment; callers: Menu_Callback */

undefined1 Menu_Callback_frag_0001e0ee(void)

{
  int unaff_r6;
  
  return *(undefined1 *)(*(int *)(unaff_r6 + 4) + 0x30);
}

// ===== 0001e0fc Menu_frag_0001e0fc

/* compiler fragment; callers: Menu_Callback,Menu_DrawItem */

void Menu_frag_0001e0fc(void)

{
  GUI_SetFont(*DAT_0001e224);
  return;
}

// ===== 0001e104 Menu_frag_0001e104

/* compiler fragment; callers: Menu_Callback,Menu_RedrawAll */

int Menu_frag_0001e104(int param_1,int param_2)

{
  return (int)*(char *)(param_1 + (uint)*(byte *)(param_2 + 0x31) + 0x37);
}

// ===== 0001e126 Menu_AddItem

/* fuzzy 0.81 from 0x08017020 */

void Menu_AddItem(undefined1 param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_0001e1f0 + 4);
  *(undefined1 *)((uint)*(ushort *)(iVar1 + 0x10) + iVar1 + 0x37) = param_1;
  *(short *)(iVar1 + 0x10) = *(short *)(iVar1 + 0x10) + 1;
  return;
}

// ===== 0001e13a Menu_FindItem

/* exact 1.00 from 0x08017036 */

uint Menu_FindItem(int param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  while( true ) {
    if (*(ushort *)(*(int *)(DAT_0001e1f0 + 4) + 0x10) <= uVar1) {
      return 100;
    }
    if (*(char *)(*(int *)(DAT_0001e1f0 + 4) + uVar1 + 0x37) == param_1) break;
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}

// ===== 0001e240 List_SetSelected

/* exact 1.00 from 0x08017144 */

void List_SetSelected(uint param_1)

{
  int iVar1;
  
  iVar1 = *DAT_0001e7cc;
  if (param_1 < *(ushort *)(iVar1 + 0xc)) {
    *(byte *)(iVar1 + 0x15) = (byte)(1 << (param_1 & 0xff)) | *(byte *)(iVar1 + 0x15);
  }
  return;
}

// ===== 0001e25a List_IsSelected

bool List_IsSelected(uint param_1)

{
  if (param_1 < *(ushort *)(*DAT_0001e7cc + 0xc)) {
    return (1 << (param_1 & 0xff) & (uint)*(byte *)(*DAT_0001e7cc + 0x15)) != 0;
  }
  return false;
}

// ===== 0001e27a List_ClrSelected

/* exact 1.00 from 0x08017184 */

void List_ClrSelected(uint param_1)

{
  int iVar1;
  
  iVar1 = *DAT_0001e7cc;
  if (param_1 < *(ushort *)(iVar1 + 0xc)) {
    *(byte *)(iVar1 + 0x15) = *(byte *)(iVar1 + 0x15) & ~(byte)(1 << (param_1 & 0xff));
  }
  return;
}

// ===== 0001e296 List_SetMarked

/* exact 1.00 from 0x080171a0 */

void List_SetMarked(uint param_1)

{
  int iVar1;
  
  iVar1 = *DAT_0001e7cc;
  if (param_1 < *(ushort *)(iVar1 + 0xc)) {
    *(byte *)(iVar1 + 0x16) = (byte)(1 << (param_1 & 0xff)) | *(byte *)(iVar1 + 0x16);
  }
  return;
}

// ===== 0001e2b0 List_IsMarked

bool List_IsMarked(uint param_1)

{
  if (param_1 < *(ushort *)(*DAT_0001e7cc + 0xc)) {
    return (1 << (param_1 & 0xff) & (uint)*(byte *)(*DAT_0001e7cc + 0x16)) != 0;
  }
  return false;
}

// ===== 0001e2d0 List_ClrMarked

/* exact 1.00 from 0x080171e0 */

void List_ClrMarked(uint param_1)

{
  int iVar1;
  
  iVar1 = *DAT_0001e7cc;
  if (param_1 < *(ushort *)(iVar1 + 0xc)) {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & ~(byte)(1 << (param_1 & 0xff));
  }
  return;
}

// ===== 0001e2ec List_DrawItem

/* fuzzy 0.97 from 0x080171fc */

void List_DrawItem(uint param_1)

{
  char cVar1;
  short sVar2;
  short sVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  short local_40;
  short local_3e;
  undefined2 local_3c;
  short local_3a;
  int local_38;
  undefined1 *local_34;
  undefined4 local_30;
  
  iVar8 = DAT_0001e7d4;
  piVar5 = DAT_0001e7d0;
  piVar4 = DAT_0001e7cc;
  iVar6 = *DAT_0001e7d0;
  iVar10 = 0x22;
  cVar1 = *(char *)(iVar6 + (uint)*(byte *)((uint)*(ushort *)(iVar6 + 0xe) + iVar6 + 0x31) + 0x37);
  iVar6 = *DAT_0001e7cc;
  if (*(char *)(DAT_0001e7d4 + 1) == '\x01') {
    iVar10 = 0x1c;
  }
  if (*(ushort *)(iVar6 + 8) == param_1) {
    iVar6 = (**(code **)(iVar6 + 0x30))(*(undefined2 *)(iVar6 + param_1 * 2 + 0x18));
    uVar11 = 0xffffff;
    if (iVar6 == 0) {
      uVar12 = DAT_0001e7d8;
    }
    else {
      uVar12 = *(undefined4 *)(*piVar5 + 0x58);
    }
  }
  else {
    uVar11 = DAT_0001e7dc;
    uVar12 = DAT_0001e7e0;
  }
  iVar6 = *piVar4;
  local_38 = 0;
  local_34 = (undefined1 *)0x0;
  local_30 = 0;
  uVar7 = (uint)*(ushort *)(iVar6 + param_1 * 2 + 0x18);
  if (uVar7 == 0xffff) {
    local_34 = &LAB_0001e628;
  }
  else {
    iVar9 = *piVar5;
    (**(code **)(iVar6 + 0x28))
              (&local_38,param_1,
               (uint)*(ushort *)(iVar6 + 0x10) * (uVar7 + *(ushort *)(iVar6 + 0xe)),
               (int)*(char *)(iVar9 + (uint)*(byte *)((uint)*(ushort *)(iVar9 + 0xe) + iVar9 + 0x31)
                             + 0x37));
  }
  GUI_SetBkColor(uVar12);
  GUI_SetColor(uVar11);
  GUI_SetFont(*DAT_0001e7e4);
  WM_GetClientRect(&local_40);
  local_40 = local_40 + 7;
  local_3c = 0x71;
  sVar2 = (short)iVar10;
  if (*(char *)(iVar8 + 1) != '\0') {
    local_3e = (short)param_1 * sVar2;
    goto LAB_0001e3f0;
  }
  sVar3 = sVar2 * (short)param_1;
  if (cVar1 != '\n') {
    if (cVar1 == '\0') {
      local_3e = sVar3 + 100;
      goto LAB_0001e3f0;
    }
    if (cVar1 != '\x01') goto LAB_0001e3f0;
    iVar8 = Settings_IsCharge();
    if (iVar8 == 0) {
      local_3e = sVar3 + 0x28;
      goto LAB_0001e3f0;
    }
  }
  local_3e = sVar3 + 0x14;
LAB_0001e3f0:
  local_3a = sVar2 + local_3e + -1;
  iVar8 = List_IsSelected(param_1);
  if (iVar8 == 1) {
    List_ClrSelected(param_1);
    GUI_DrawWithColor(&local_40,uVar12);
  }
  if (local_34 != (undefined1 *)0x0) {
    Text_DrawInRect(local_34,&local_40,0xe);
  }
  if (local_38 != 0) {
    GUI_DrawBitmap(local_38,local_40 + 3,
                   (int)local_3e + (int)(iVar10 - (uint)*(ushort *)(local_38 + 2)) / 2);
  }
  return;
}

// ===== 0001e446 List_OnKey

/* fuzzy 0.93 from 0x0801737a */

void List_OnKey(int param_1,int param_2)

{
  ushort uVar1;
  int *piVar2;
  int *piVar3;
  char *pcVar4;
  undefined4 uVar5;
  int iVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  
  piVar3 = DAT_0001e7d0;
  piVar2 = DAT_0001e7cc;
  *(undefined4 *)(*DAT_0001e7d0 + 0x2c) = 0;
  iVar8 = *piVar2;
  if (param_1 == 0x11) {
    uVar1 = *(ushort *)(iVar8 + 8);
    if (*(short *)(iVar8 + (uint)uVar1 * 2 + 0x18) == 0) {
LAB_0001e514:
      if (param_2 == 1) {
        Buzzer_PlayMelody(4);
        return;
      }
      return;
    }
    if (uVar1 == 0) {
      *(short *)(iVar8 + 0x18) = *(short *)(iVar8 + 0x18) + -1;
      List_SetMarked(0);
      List_ClrSelected(0);
      for (iVar8 = 1; iVar9 = *piVar2, iVar8 < (int)(uint)*(ushort *)(iVar9 + 0xc);
          iVar8 = iVar8 + 1) {
        iVar6 = iVar9 + iVar8 * 2;
        if (*(short *)(iVar6 + 0x18) == -1) {
          if ((int)(uint)*(ushort *)(iVar6 + 0x16) < (int)(*(ushort *)(iVar9 + 10) - 1)) {
            sVar7 = *(ushort *)(iVar6 + 0x16) + 1;
            goto LAB_0001e4ca;
          }
        }
        else {
          sVar7 = *(short *)(iVar6 + 0x18) + -1;
LAB_0001e4ca:
          *(short *)(iVar6 + 0x18) = sVar7;
        }
        List_SetMarked(iVar8);
        List_ClrSelected(iVar8);
      }
    }
    else {
      *(ushort *)(iVar8 + 8) = uVar1 - 1;
      List_SetSelected(uVar1 - 1);
      List_SetSelected(*(ushort *)(*piVar2 + 8) + 1);
      List_SetMarked(*(undefined2 *)(*piVar2 + 8));
      List_SetMarked(*(ushort *)(*piVar2 + 8) + 1);
    }
    if (*(short *)(*piVar2 + (uint)*(ushort *)(*piVar2 + 8) * 2 + 0x18) == 0) {
      if (param_2 == 1) {
        uVar5 = 2;
      }
      else {
        uVar5 = 4;
      }
    }
    else {
      uVar5 = 2;
    }
  }
  else {
    if (param_1 != 0x13) {
      if ((param_1 == 0xd) &&
         (iVar8 = (**(code **)(iVar8 + 0x30))
                            (*(undefined2 *)(iVar8 + (uint)*(ushort *)(iVar8 + 8) * 2 + 0x18)),
         iVar8 == 1)) {
        iVar8 = *piVar3;
        iVar9 = *piVar2;
        (**(code **)(iVar9 + 0x2c))
                  ((uint)*(ushort *)(iVar9 + 0x10) *
                   ((uint)*(ushort *)(iVar9 + (uint)*(ushort *)(iVar9 + 8) * 2 + 0x18) +
                   (uint)*(ushort *)(iVar9 + 0xe)),
                   (int)*(char *)(iVar8 + (uint)*(byte *)((uint)*(ushort *)(iVar8 + 0xe) + iVar8 +
                                                         0x31) + 0x37));
        if (*DAT_0001e7ec == 0) {
          return;
        }
        Ui_RestorePrevScreen();
      }
      goto LAB_0001e59c;
    }
    uVar1 = *(ushort *)(iVar8 + 8);
    if ((uint)*(ushort *)(iVar8 + (uint)uVar1 * 2 + 0x18) == *(ushort *)(iVar8 + 10) - 1)
    goto LAB_0001e514;
    if ((int)(uint)uVar1 < (int)(*(ushort *)(iVar8 + 0xc) - 1)) {
      *(ushort *)(iVar8 + 8) = uVar1 + 1;
      List_SetSelected(uVar1 + 1);
      List_SetSelected(*(ushort *)(*piVar2 + 8) - 1);
      List_SetMarked(*(undefined2 *)(*piVar2 + 8));
      List_SetMarked(*(ushort *)(*piVar2 + 8) - 1);
    }
    else {
      for (iVar8 = 0; iVar8 < (int)(uint)*(ushort *)(*piVar2 + 0xc); iVar8 = iVar8 + 1) {
        iVar9 = *piVar2 + iVar8 * 2;
        *(short *)(iVar9 + 0x18) = *(short *)(iVar9 + 0x18) + 1;
        List_SetMarked(iVar8);
        List_ClrSelected(iVar8);
      }
    }
    iVar8 = *piVar2;
    if (((uint)*(ushort *)(iVar8 + (uint)*(ushort *)(iVar8 + 8) * 2 + 0x18) ==
         *(ushort *)(iVar8 + 10) - 1) && (param_2 != 1)) {
      uVar5 = 4;
    }
    else {
      uVar5 = 3;
    }
  }
  Buzzer_PlayMelody(uVar5);
  List_frag_0001e786(*piVar2);
LAB_0001e59c:
  pcVar4 = DAT_0001e7d4;
  if (*DAT_0001e7d4 == '\x10') {
    *(undefined1 *)(DAT_0001e7e8 + 1) = 1;
    iVar8 = *piVar3;
    Menu_frag_0001d794((int)*(char *)(iVar8 + (uint)*(byte *)((uint)*(ushort *)(iVar8 + 0xe) + iVar8
                                                             + 0x31) + 0x37));
  }
  if ((*pcVar4 == '\x12') || (WM_DeleteWindow(*(undefined4 *)*piVar2), *pcVar4 == '\x10')) {
    return;
  }
  Ui_DeleteAllWindows();
  return;
}

// ===== 0001e62c List_Callback

undefined8 List_Callback(int *param_1)

{
  int *piVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  bool bVar10;
  undefined8 uStack_20;
  
  piVar1 = DAT_0001e7cc;
  iVar7 = *param_1;
  if (iVar7 == 1) {
    iVar5 = *DAT_0001e7cc;
    uVar9 = (uint)*(ushort *)(iVar5 + 10);
    uVar4 = (uint)*(ushort *)(iVar5 + 0xc);
    iVar7 = 0;
    if (uVar4 < uVar9) {
      uVar2 = (uint)*(ushort *)(iVar5 + 6);
      uVar8 = uVar4 - 1;
      do {
        bVar10 = uVar8 < uVar2;
        if (bVar10) {
          uVar8 = uVar8 + 1;
        }
      } while (bVar10 && uVar8 < uVar9);
      iVar7 = uVar8 - (uVar4 - 1);
      uVar9 = (uint)*(ushort *)(DAT_0001e7e8 + 0xe);
      if (iVar7 == 0) {
        iVar7 = 0;
        if ((2 < uVar2) && ((int)uVar9 < (int)(uVar2 - 1))) {
          iVar7 = (uVar2 - 1) - uVar9;
        }
      }
      else {
        iVar7 = (5 - uVar9) + iVar7;
      }
      uVar9 = uVar4;
    }
    for (uVar4 = 0; uVar4 < uVar9; uVar4 = uVar4 + 1) {
      if (*(ushort *)(*piVar1 + 10) - 1 < iVar7 + uVar4) {
        sVar6 = -1;
      }
      else {
        sVar6 = (short)iVar7 + (short)uVar4;
      }
      *(short *)(*piVar1 + uVar4 * 2 + 0x18) = sVar6;
      List_ClrSelected(uVar4);
      List_ClrMarked(uVar4);
      iVar5 = *piVar1;
      if (*(short *)(iVar5 + 6) == *(short *)(iVar5 + uVar4 * 2 + 0x18)) {
        *(short *)(iVar5 + 8) = (short)uVar4;
        List_SetSelected(uVar4);
      }
    }
  }
  else {
    if (iVar7 == 0xb) {
      *(undefined4 *)*DAT_0001e7cc = 0;
      return uStack_20;
    }
    if (iVar7 == 0xe) {
      if (*(int *)(param_1[3] + 4) != 0) {
        *(undefined2 *)(*DAT_0001e7d0 + 8) = 0;
        List_OnKey(*(undefined4 *)param_1[3],((undefined4 *)param_1[3])[1]);
        return uStack_20;
      }
    }
    else {
      if (iVar7 != 0xf) {
        if (iVar7 == 0x15) {
          iVar7 = 0x1801;
        }
        else {
          if (iVar7 != 0x1e) {
            if (iVar7 == 0x2f) {
              List_frag_0001e786(DAT_0001e7ec);
              return uStack_20;
            }
            if (iVar7 == 0x113) {
              return uStack_20;
            }
            if (iVar7 != 0x401) {
              WM_DefaultProc();
              return uStack_20;
            }
            uVar3 = WM_SelectWindow(param_1[1]);
            uVar9 = (uint)*(ushort *)(*piVar1 + 10);
            uVar4 = (uint)*(ushort *)(*piVar1 + 0xc);
            if (uVar4 < uVar9) {
              uVar9 = uVar4;
            }
            for (iVar7 = 0; iVar7 < (int)uVar9; iVar7 = iVar7 + 1) {
              iVar5 = List_IsMarked(iVar7);
              if (iVar5 == 1) {
                List_ClrMarked(iVar7);
                List_DrawItem(iVar7);
              }
            }
            WM_SelectWindow(uVar3);
            return uStack_20;
          }
          iVar7 = 0;
        }
        param_1[3] = iVar7;
        return uStack_20;
      }
      WM_GetClientRect(&uStack_20);
      GUI_DrawWithColor(&uStack_20,DAT_0001e7e0);
      uVar9 = (uint)*(ushort *)(*piVar1 + 10);
      uVar4 = (uint)*(ushort *)(*piVar1 + 0xc);
      if (uVar4 < uVar9) {
        uVar9 = uVar4;
      }
      for (iVar7 = 0; iVar7 < (int)uVar9; iVar7 = iVar7 + 1) {
        List_DrawItem(iVar7);
      }
    }
  }
  return uStack_20;
}

// ===== 0001e786 List_frag_0001e786

/* compiler fragment; callers: List_Callback,List_OnKey */

void List_frag_0001e786(undefined4 *param_1)

{
  WM_TimerRestartLocked(*param_1,0x401);
  return;
}

// ===== 0001e7f4 Value_DrawItem

/* fuzzy 0.96 from 0x08017798 */

void Value_DrawItem(int param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  short local_30;
  short local_2e;
  undefined2 local_2c;
  short local_2a;
  undefined4 local_28;
  undefined *local_24;
  undefined4 local_20;
  
  piVar2 = DAT_0001ec7c;
  piVar1 = DAT_0001ec78;
  iVar6 = *DAT_0001ec78;
  local_28 = 0;
  local_24 = (undefined *)0x0;
  local_20 = 0;
  uVar3 = (uint)*(ushort *)(iVar6 + param_1 * 2 + 0x18);
  if (uVar3 == 0xffff) {
    local_24 = &DAT_0001ea9c;
  }
  else {
    iVar5 = *DAT_0001ec7c;
    (**(code **)(iVar6 + 0x28))
              (&local_28,param_1,
               (uint)*(ushort *)(iVar6 + 0x10) * (uVar3 + *(ushort *)(iVar6 + 0xe)),
               (int)*(char *)(iVar5 + (uint)*(byte *)((uint)*(ushort *)(iVar5 + 0xe) + iVar5 + 0x31)
                             + 0x37));
  }
  GUI_SetFont(*DAT_0001ec80);
  if (param_1 == 2) {
    GUI_SetColor(0xffffff);
    iVar6 = *piVar1;
    iVar6 = (**(code **)(iVar6 + 0x30))
                      ((uint)*(ushort *)(iVar6 + 0x1c) + (uint)*(ushort *)(iVar6 + 0xe));
    if (iVar6 == 0) {
      uVar4 = DAT_0001ec84;
    }
    else {
      uVar4 = *(undefined4 *)(*piVar2 + 0x58);
    }
  }
  else {
    GUI_SetColor(DAT_0001ec88);
    uVar4 = DAT_0001ec8c;
  }
  GUI_SetBkColor(uVar4);
  Value_frag_0001ec26();
  local_30 = local_30 + 7;
  local_2c = 0x71;
  local_2a = (short)param_1 * 0x1e;
  local_2e = local_2a + 0x55;
  local_2a = local_2a + 0x72;
  if (local_24 != (undefined *)0x0) {
    Text_DrawAligned(local_24,&local_30,0xe);
  }
  return;
}

// ===== 0001e8ba Value_OnKey

undefined4 Value_OnKey(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int *piVar1;
  int *piVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint extraout_r3;
  int extraout_r3_00;
  int extraout_r3_01;
  uint uVar8;
  uint uVar9;
  undefined8 uVar10;
  undefined6 uVar11;
  
  pcVar3 = DAT_0001ec90;
  piVar2 = DAT_0001ec7c;
  *(undefined4 *)(*DAT_0001ec7c + 0x2c) = 0;
  piVar1 = DAT_0001ec78;
  iVar7 = *DAT_0001ec78;
  uVar6 = param_2;
  if (param_1 == 0x11 || param_1 == 0x13) {
    if (1 < param_2) {
      uVar6 = (uint)*(byte *)(iVar7 + 0x12);
    }
    if (param_1 != 0x11) goto LAB_0001e960;
    uVar10 = Value_OnKey_frag_0001eaac();
    iVar5 = (int)((ulonglong)uVar10 >> 0x20);
    iVar7 = (int)uVar10;
    uVar6 = (uint)*(ushort *)(iVar7 + 0x18);
    param_2 = extraout_r3;
    if (uVar6 == 0) goto LAB_0001e97a;
    if (uVar6 == 1) {
      *(undefined2 *)(iVar7 + 0x16) = 0xffff;
LAB_0001e90c:
      uVar11 = nop_0001eab4();
      *(short *)((int)uVar11 + 0x1a) = (short)((uint6)uVar11 >> 0x20);
      uVar11 = nop_0001eab4();
      *(short *)((int)uVar11 + 0x18) = (short)((uint6)uVar11 >> 0x20) + -1;
    }
    else {
      if (iVar5 == 1) {
        *(short *)(iVar7 + 0x16) = *(short *)(iVar7 + 0x16) + -1;
        goto LAB_0001e90c;
      }
      if (uVar6 < iVar5 + 1U) {
        *(undefined2 *)(iVar7 + 0x16) = 0xffff;
        uVar11 = Value_OnKey_frag_0001eaac(iVar7,0);
        *(short *)((int)uVar11 + 0x18) = (short)((uint6)uVar11 >> 0x20);
        uVar11 = Value_OnKey_frag_0001eaac((int)uVar11,1);
      }
      else {
        *(ushort *)(iVar7 + 0x18) = *(ushort *)(iVar7 + 0x18) - 1;
        uVar11 = nop_0001eab4();
        *(short *)((int)uVar11 + 0x16) = (short)((uint6)uVar11 >> 0x20) + -1;
        uVar11 = nop_0001eab4();
        uVar11 = CONCAT24((short)((uint6)uVar11 >> 0x20) + 1,(int)uVar11);
      }
      *(short *)((int)uVar11 + 0x1a) = (short)((uint6)uVar11 >> 0x20);
    }
    iVar7 = Value_OnKey_frag_0001eaac();
    if (*(short *)(iVar7 + 0x18) == 0) {
      if (extraout_r3_00 == 1) {
        uVar4 = 3;
      }
      else {
        uVar4 = 4;
      }
    }
    else {
      uVar4 = 3;
    }
  }
  else {
LAB_0001e960:
    if (param_1 != 0x13) {
      if ((param_1 == 0xd) &&
         (iVar7 = (**(code **)(iVar7 + 0x30))
                            ((uint)*(ushort *)(iVar7 + (uint)*(ushort *)(iVar7 + 8) * 2 + 0x18) +
                             (uint)*(ushort *)(iVar7 + 0xe)), iVar7 == 1)) {
        iVar7 = *piVar2;
        iVar5 = *piVar1;
        (**(code **)(iVar5 + 0x2c))
                  ((uint)*(ushort *)(iVar5 + 0x10) *
                   ((uint)*(ushort *)(iVar5 + (uint)*(ushort *)(iVar5 + 8) * 2 + 0x18) +
                   (uint)*(ushort *)(iVar5 + 0xe)),
                   (int)*(char *)(iVar7 + (uint)*(byte *)((uint)*(ushort *)(iVar7 + 0xe) + iVar7 +
                                                         0x31) + 0x37));
        if (*pcVar3 == '\x11') {
          Ui_RestorePrevScreen();
        }
      }
      goto LAB_0001ea5c;
    }
    uVar9 = (uint)*(ushort *)(iVar7 + 10);
    iVar5 = iVar7 + (uint)*(ushort *)(iVar7 + 8) * 2;
    uVar8 = (uint)*(ushort *)(iVar5 + 0x18);
    if (uVar8 == uVar9 - 1) {
LAB_0001e97a:
      if (param_2 == 1) {
        uVar4 = Buzzer_PlayMelody(4,param_4);
        return uVar4;
      }
      return param_4;
    }
    if (uVar8 == uVar9 - 2) {
      *(undefined2 *)(iVar5 + 0x1a) = 0xffff;
LAB_0001e99e:
      nop_0001eab4();
      Value_OnKey_frag_0001eabe();
    }
    else {
      if (uVar6 == 0) {
        *(short *)(iVar5 + 0x1a) = *(short *)(iVar5 + 0x1a) + 1;
        goto LAB_0001e99e;
      }
      if ((uVar9 - uVar6) - 2 < uVar8) {
        *(ushort *)(iVar5 + 0x16) = *(ushort *)(iVar7 + 10) - 2;
        uVar11 = Value_OnKey_frag_0001eaa0();
        *(short *)((int)uVar11 + 0x18) = (short)((uint6)uVar11 >> 0x20);
        iVar7 = Value_OnKey_frag_0001eaac();
        *(undefined2 *)(iVar7 + 0x1a) = 0xffff;
      }
      else {
        Value_OnKey_frag_0001eabe(iVar5,*(ushort *)(iVar5 + 0x16) + 1);
        iVar7 = Value_OnKey_frag_0001eaac();
        *(short *)(iVar7 + 0x1a) = *(short *)(iVar7 + 0x1a) + 1;
      }
    }
    uVar10 = Value_OnKey_frag_0001eaa0();
    if (((uint)*(ushort *)((int)uVar10 + 0x18) == (uint)((ulonglong)uVar10 >> 0x20)) &&
       (extraout_r3_01 != 1)) {
      uVar4 = 4;
    }
    else {
      uVar4 = 2;
    }
  }
  Buzzer_PlayMelody(uVar4);
  List_SetMarked(*(ushort *)(*piVar1 + 8) - 1);
  List_SetMarked(*(undefined2 *)(*piVar1 + 8));
  List_SetMarked(*(ushort *)(*piVar1 + 8) + 1);
  Value_frag_0001ec2c(*piVar1);
LAB_0001ea5c:
  if (*pcVar3 == '\x10') {
    *(undefined1 *)(*piVar2 + 1) = 1;
    iVar7 = *piVar2;
    Menu_frag_0001d794((int)*(char *)(iVar7 + (uint)*(byte *)((uint)*(ushort *)(iVar7 + 0xe) + iVar7
                                                             + 0x31) + 0x37));
  }
  if ((*pcVar3 == '\x11') || (WM_DeleteWindow(*(undefined4 *)*piVar1), *pcVar3 == '\x10')) {
    return param_4;
  }
  uVar4 = Ui_DeleteAllWindows(param_4);
  return uVar4;
}

// ===== 0001eaa0 Value_OnKey_frag_0001eaa0

/* compiler fragment; callers: Value_OnKey */

undefined8 Value_OnKey_frag_0001eaa0(undefined4 param_1,undefined4 param_2,int param_3)

{
  return CONCAT44(*(ushort *)(param_3 + 10) - 1,param_3 + (uint)*(ushort *)(param_3 + 8) * 2);
}

// ===== 0001eaac Value_OnKey_frag_0001eaac

/* compiler fragment; callers: Value_OnKey */

int Value_OnKey_frag_0001eaac(undefined4 param_1,undefined4 param_2,int param_3)

{
  return param_3 + (uint)*(ushort *)(param_3 + 8) * 2;
}

// ===== 0001eab4 nop_0001eab4

/* compiler fragment; callers: Value_OnKey */

void nop_0001eab4(void)

{
  return;
}

// ===== 0001eabe Value_OnKey_frag_0001eabe

/* compiler fragment; callers: Value_OnKey */

void Value_OnKey_frag_0001eabe(int param_1,undefined2 param_2,int param_3)

{
  *(undefined2 *)(param_1 + 0x16) = param_2;
  param_3 = param_3 + (uint)*(ushort *)(param_3 + 8) * 2;
  *(short *)(param_3 + 0x18) = *(short *)(param_3 + 0x18) + 1;
  return;
}

// ===== 0001eace Value_Callback

undefined8 Value_Callback(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined2 local_18;
  short local_16;
  undefined2 uStack_14;
  short local_12;
  
  piVar1 = DAT_0001ec78;
  iVar5 = *param_1;
  puVar3 = (undefined4 *)*DAT_0001ec78;
  if (iVar5 == 1) {
    *(undefined2 *)(puVar3 + 2) = 2;
    *(undefined2 *)(puVar3 + 7) = *(undefined2 *)((int)puVar3 + 6);
    List_SetSelected(2);
    iVar5 = *piVar1;
    iVar4 = iVar5 + (uint)*(ushort *)(iVar5 + 8) * 2;
    if (*(short *)(iVar5 + 6) == 0) {
      *(undefined2 *)(iVar4 + 0x16) = 0xffff;
    }
    else {
      *(short *)(iVar4 + 0x16) = *(short *)(iVar5 + 6) + -1;
    }
    iVar4 = iVar5 + (uint)*(ushort *)(iVar5 + 8) * 2;
    if ((int)(*(ushort *)(iVar5 + 10) - 1) <= (int)(uint)*(ushort *)(iVar5 + 6)) {
      *(undefined2 *)(iVar4 + 0x1a) = 0xffff;
      return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,local_18)));
    }
    *(ushort *)(iVar4 + 0x1a) = *(ushort *)(iVar5 + 6) + 1;
LAB_0001eb46:
    return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,local_18)));
  }
  if (iVar5 == 0xb) {
    *puVar3 = 0;
    return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,local_18)));
  }
  if (iVar5 == 0xe) {
    if (*(int *)(param_1[3] + 4) != 0) {
      *(undefined2 *)(*DAT_0001ec7c + 8) = 0;
      Value_OnKey(*(undefined4 *)param_1[3],((undefined4 *)param_1[3])[1]);
      return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,local_18)));
    }
LAB_0001ec14:
    return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,local_18)));
  }
  if (iVar5 == 0xf) {
    Value_frag_0001ec26();
    uVar2 = DAT_0001ec8c;
    GUI_DrawWithColor(&local_18,DAT_0001ec8c);
    GUI_SetColor(DAT_0001ec94);
    GUI_SetBkColor(uVar2);
    Value_frag_0001ec26();
    nop_0001ec36(local_18,DAT_0001ec98);
    local_12 = local_16 + 0x71;
    local_16 = local_16 + 0x50;
    Text_DrawWrapped(&local_18);
    Value_frag_0001ec26();
    nop_0001ec36(local_18,DAT_0001ec9c);
    local_16 = local_12 + -0x71;
    local_12 = local_12 + -0x50;
    Text_DrawWrapped(&local_18);
    Value_Callback_frag_0001ec1e();
    Value_DrawItem(*(undefined2 *)(*piVar1 + 8));
    Value_Callback_frag_0001ec16();
    return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,local_18)));
  }
  if (iVar5 == 0x15) {
    iVar5 = 0x1801;
  }
  else {
    if (iVar5 != 0x1e) {
      if (iVar5 == 0x2f) {
        Value_frag_0001ec2c(DAT_0001eca0);
        return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,local_18)));
      }
      if (iVar5 == 0x113) goto LAB_0001eb46;
      if (iVar5 == 0x401) {
        uVar2 = WM_SelectWindow(param_1[1]);
        Value_Callback_frag_0001ec1e();
        Value_DrawItem(*(undefined2 *)(*piVar1 + 8));
        Value_Callback_frag_0001ec16();
        WM_SelectWindow(uVar2);
        return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,local_18)));
      }
      WM_DefaultProc();
      goto LAB_0001ec14;
    }
    iVar5 = 0;
  }
  param_1[3] = iVar5;
  return CONCAT26(local_12,CONCAT24(uStack_14,CONCAT22(local_16,local_18)));
}

// ===== 0001ec16 Value_Callback_frag_0001ec16

/* compiler fragment; callers: Value_Callback */

void Value_Callback_frag_0001ec16(void)

{
  int *unaff_r4;
  
  Value_DrawItem(*(ushort *)(*unaff_r4 + 8) + 1);
  return;
}

// ===== 0001ec1e Value_Callback_frag_0001ec1e

/* compiler fragment; callers: Value_Callback */

void Value_Callback_frag_0001ec1e(void)

{
  int *unaff_r4;
  
  Value_DrawItem(*(ushort *)(*unaff_r4 + 8) - 1);
  return;
}

// ===== 0001ec26 Value_frag_0001ec26

/* compiler fragment; callers: Value_Callback,Value_DrawItem */

void Value_frag_0001ec26(void)

{
  WM_GetClientRect();
  return;
}

// ===== 0001ec2c Value_frag_0001ec2c

/* compiler fragment; callers: Value_Callback,Value_OnKey */

void Value_frag_0001ec2c(undefined4 *param_1)

{
  WM_TimerRestartLocked(*param_1,0x401);
  return;
}

// ===== 0001ec36 nop_0001ec36

/* compiler fragment; callers: Value_Callback */

void nop_0001ec36(void)

{
  return;
}

// ===== 0001ecac About_Callback

/* strings 1.00 from 0x08017d4a */

void About_Callback(int *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined8 uVar4;
  uint local_38;
  uint local_34;
  uint local_30;
  uint uStack_2c;
  undefined2 local_28;
  undefined2 uStack_26;
  short local_24;
  short local_22;
  undefined8 uStack_20;
  
  puVar1 = DAT_0001ef70;
  iVar3 = *param_1;
  if (iVar3 == 1) {
    __aeabi_memclr(DAT_0001ef70,0x2c);
    Device_GetInfo(puVar1 + 3);
    Device_GetSerial(puVar1 + 9);
  }
  else if (iVar3 == 0xb) {
    *DAT_0001ef70 = 0;
  }
  else if (iVar3 == 0xe) {
    if (*(int *)(param_1[3] + 4) != 0) {
      DAT_0001ef70[2] = 0;
      Gui_GoHome();
      if (*DAT_0001ef8c != '\x04') {
        WM_DeleteWindow(*puVar1);
      }
    }
  }
  else if (iVar3 == 0xf) {
    WM_GetClientRect(&local_28);
    GUI_DrawWithColor(&local_28,0xffffff);
    local_28 = 0x1e;
    local_38 = 0xffffff;
    local_24 = *DAT_0001ef74 + 0x1b;
    local_22 = DAT_0001ef74[1] + 0x2f;
    uStack_26 = 0x32;
    local_34 = 1;
    Ui_DrawGradientTextEx(0x32001e,CONCAT22(local_22,local_24),DAT_0001ef78,DAT_0001ef78);
    iVar3 = DAT_0001ef80;
    GUI_SetColor(DAT_0001ef7c);
    GUI_SetBkColor(0xffffff);
    uVar2 = DAT_0001ef88;
    GUI_SetFont(*DAT_0001ef84);
    local_30 = (uint)*(byte *)((int)puVar1 + 0x1b);
    local_34 = (uint)*(byte *)((int)puVar1 + 0x1a);
    About_Callback_frag_0001ef14
              (*(undefined1 *)((int)puVar1 + 0x19),100,s__d__d__d__d_0001ef94,
               *(undefined1 *)(puVar1 + 6));
    uVar4 = GUI_DispStringAt(&DAT_0001ef60,0x1e,100);
    About_Callback_frag_0001ef0c((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),100);
    local_30 = (uint)*(byte *)(iVar3 + 0xc);
    local_34 = (uint)*(byte *)(iVar3 + 0xb);
    uVar4 = About_Callback_frag_0001ef14
                      (*(undefined1 *)(iVar3 + 10),100,s__d__d__d__d_0001ef94,
                       *(undefined1 *)(iVar3 + 9));
    About_Callback_frag_0001ef0c((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0x7c);
    local_30 = (uint)*(byte *)((int)puVar1 + 0x23);
    local_34 = (uint)*(byte *)((int)puVar1 + 0x22);
    About_Callback_frag_0001ef14
              (*(undefined1 *)((int)puVar1 + 0x21),100,s__d__d__d__d_0001ef94,
               *(undefined1 *)(puVar1 + 8));
    uVar4 = GUI_DispStringAt(&DAT_0001ef64,0x1e,0x94);
    About_Callback_frag_0001ef0c((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0x94);
    local_30 = (uint)*(byte *)(iVar3 + 0x10);
    local_34 = (uint)*(byte *)(iVar3 + 0xf);
    uVar4 = About_Callback_frag_0001ef14
                      (*(undefined1 *)(iVar3 + 0xe),100,s__d__d__d__d_0001ef94,
                       *(undefined1 *)(iVar3 + 0xd));
    About_Callback_frag_0001ef0c((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0xac);
    local_30 = (uint)*(byte *)((int)puVar1 + 0x1f);
    local_34 = (uint)*(byte *)((int)puVar1 + 0x1e);
    About_Callback_frag_0001ef14
              (*(undefined1 *)((int)puVar1 + 0x1d),100,s__d__d__d__d_0001ef94,
               *(undefined1 *)(puVar1 + 7));
    uVar4 = GUI_DispStringAt(&DAT_0001ef68,0x1e,0xc4);
    About_Callback_frag_0001ef0c((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0xc4);
    local_30 = (uint)*(byte *)(iVar3 + 0x14);
    local_34 = (uint)*(byte *)(iVar3 + 0x13);
    local_38 = (uint)*(byte *)(iVar3 + 0x12);
    uVar4 = vsprintf(uVar2,100,s__d__d__d__d_0001ef94,*(undefined1 *)(iVar3 + 0x11));
    About_Callback_frag_0001ef0c((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0xdc);
    uStack_2c = (uint)*(ushort *)(puVar1 + 10);
    local_30 = (uint)*(byte *)((int)puVar1 + 0x27);
    local_34 = (uint)*(byte *)((int)puVar1 + 0x26);
    local_38 = (uint)*(byte *)((int)puVar1 + 0x25);
    vsprintf(uVar2,100,s__02d_02d_02d_02d_04d_0001efa0,*(undefined1 *)(puVar1 + 9));
    uVar4 = GUI_DispStringAt(&DAT_0001ef6c,0x1e,0xf4);
    About_Callback_frag_0001ef0c((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),0xf4);
  }
  else {
    if (iVar3 == 0x15) {
      iVar3 = 0x806;
    }
    else {
      if (iVar3 != 0x1e) {
        if (iVar3 != 0x113) {
          WM_DefaultProc(param_1);
          return;
        }
        About_Callback_frag_0001ef02();
        Ui_SampleBoardFlags();
        Ui_RefreshChannelMasks();
        Job_UpdateRunFlags();
        Job_DispatchStarts();
        iVar3 = puVar1[2];
        puVar1[2] = iVar3 + 1U;
        if (0x3c < iVar3 + 1U) {
          Buzzer_PlayMelody(1);
          Gui_GoHome();
          return;
        }
        Device_GetInfo(&local_30);
        Device_GetSerial(&local_38);
        iVar3 = memcmp(&local_30,puVar1 + 3,0x18);
        if ((iVar3 == 0) && (iVar3 = memcmp(&local_38,puVar1 + 9,8), iVar3 == 0)) {
          return;
        }
        *(ulonglong *)(puVar1 + 3) = CONCAT44(uStack_2c,local_30);
        *(ulonglong *)(puVar1 + 5) =
             CONCAT26(local_22,CONCAT24(local_24,CONCAT22(uStack_26,local_28)));
        *(undefined8 *)(puVar1 + 7) = uStack_20;
        puVar1[9] = local_38;
        puVar1[10] = local_34;
        About_Callback_frag_0001ef02();
        About_Callback_frag_00024d56(param_1[1]);
        return;
      }
      iVar3 = 0;
    }
    param_1[3] = iVar3;
  }
  return;
}

// ===== 0001ef02 About_Callback_frag_0001ef02

/* compiler fragment; callers: About_Callback */

void About_Callback_frag_0001ef02(void)

{
  int unaff_r5;
  
  WM_RestartTimer(*(undefined4 *)(unaff_r5 + 0xc),1000);
  return;
}

// ===== 0001ef0c About_Callback_frag_0001ef0c

/* compiler fragment; callers: About_Callback */

void About_Callback_frag_0001ef0c(void)

{
  GUI_DispStringAt();
  return;
}

// ===== 0001ef14 About_Callback_frag_0001ef14

/* compiler fragment; callers: About_Callback */

void About_Callback_frag_0001ef14(undefined4 param_1)

{
  undefined4 uStack00000000;
  
  uStack00000000 = param_1;
  vsprintf();
  return;
}

// ===== 0001efb8 Crc16_Unlock

/* callgraph 0.79 from 0x08018090 */

uint Crc16_Unlock(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = 0xffff;
  for (iVar3 = 0; iVar3 < param_2; iVar3 = iVar3 + 1) {
    uVar4 = 0;
    do {
      uVar1 = uVar2 & 0xffff;
      uVar2 = uVar2 << 1;
      if ((int)(((uint)*(byte *)(param_1 + iVar3) << (uVar4 & 0xff) ^ uVar1 >> 8) << 0x18) < 0) {
        uVar2 = uVar2 ^ 0x1121;
      }
      uVar4 = uVar4 + 1;
    } while ((int)uVar4 < 8);
  }
  return uVar2 & 0xffff;
}

// ===== 0001efee Unlock_DrawCode

/* strings 1.00 from 0x080180d2 */

undefined8
Unlock_DrawCode(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  short local_28;
  undefined2 local_26;
  short local_24;
  short local_22;
  
  iVar3 = DAT_0001f4d4;
  uVar2 = DAT_0001f4d0;
  uVar1 = DAT_0001f4cc;
  local_24 = (short)param_4;
  local_22 = (short)((uint)param_4 >> 0x10);
  local_28 = (short)param_3;
  local_26 = (undefined2)((uint)param_3 >> 0x10);
  GUI_SetFont(*DAT_0001f4c8);
  local_22 = GUI_GetFontSizeY();
  local_22 = local_22 + 0x8d;
  local_26 = 0x8e;
  uVar5 = 0;
  do {
    if ((int)((*(uint *)(iVar3 + 0x14) >> (uVar5 & 0xff)) << 0x1f) < 0) {
      local_24 = (short)uVar5 * 0x10;
      local_28 = local_24 + 0x40;
      local_24 = local_24 + 0x4f;
      vsprintf(uVar2,100,&DAT_0001f25c,
               (int)s_0123456789ABCDEF_0001f4f4[*(byte *)(iVar3 + uVar5 + 4) & 0xf]);
      if (*(uint *)(iVar3 + 0x10) == uVar5) {
        GUI_SetColor(0xffffff);
        uVar4 = uVar1;
      }
      else {
        GUI_SetColor(uVar1);
        uVar4 = 0xffffff;
      }
      GUI_SetBkColor(uVar4);
      Text_DrawAligned(uVar2,&local_28,0xe);
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 < 0xc);
  *(undefined4 *)(iVar3 + 0x14) = 0;
  return CONCAT26(local_22,CONCAT24(local_24,CONCAT22(local_26,local_28)));
}

// ===== 0001f086 Unlock_CheckKey

/* strings 1.00 from 0x08018172 */

undefined4 Unlock_CheckKey(byte *param_1)

{
  byte bVar1;
  undefined4 uVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined4 uVar8;
  ushort uVar9;
  uint uVar10;
  undefined4 local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  ushort local_2c;
  ushort local_2a;
  byte local_28;
  byte local_27;
  undefined1 local_24;
  byte local_23;
  byte local_22;
  byte local_21;
  ushort local_20;
  ushort local_1e;
  
  Device_GetSerial(&local_24);
  uVar2 = DAT_0001f4d0;
  local_30 = (uint)local_1e;
  local_34 = (uint)local_20;
  uVar8 = 0;
  local_38 = (uint)local_21;
  local_3c = (uint)local_22;
  local_40 = (uint)local_23;
  vsprintf(DAT_0001f4d0,100,s__02d_02d_02d_02d_04d__05d_0001f508,local_24);
  __aeabi_memclr(&local_2c,6);
  local_2c = local_2c |
             (ushort)param_1[1] << 8 | (ushort)*param_1 << 0xc | (ushort)param_1[2] << 4 |
             (ushort)param_1[3];
  uVar5 = local_2a |
          (ushort)param_1[5] << 8 | (ushort)param_1[4] << 0xc | (ushort)param_1[6] << 4 |
          (ushort)param_1[7];
  bVar3 = local_28 | param_1[9] | param_1[8] << 4;
  bVar1 = local_27 | param_1[0xb] | param_1[10] << 4;
  local_3c = CONCAT31(local_3c._1_3_,bVar3);
  local_40 = CONCAT13((char)uVar5,
                      CONCAT12((char)(uVar5 >> 8),CONCAT11((char)local_2c,(char)(local_2c >> 8))));
  local_2a = uVar5;
  local_28 = bVar3;
  local_27 = bVar1;
  bVar4 = Crc16_Unlock(&local_40,5);
  if (bVar1 == bVar4) {
    uVar9 = CONCAT11(bVar3,bVar3) | 0x1100;
    local_2c = local_2c ^ uVar9;
    uVar6 = strlen(uVar2);
    uVar10 = (uint)local_2c;
    uVar7 = Crc16_Unlock(uVar2,uVar6);
    if (uVar10 == uVar7) {
      uVar8 = Option_Set(uVar9 ^ uVar5);
    }
  }
  return uVar8;
}

// ===== 0001f1a6 Unlock_OnKey

void Unlock_OnKey(int param_1)

{
  byte bVar1;
  undefined4 *puVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  puVar2 = DAT_0001f4d4;
  uVar5 = DAT_0001f4d4[4];
  if (param_1 == 0x11) {
    bVar1 = *(byte *)((int)DAT_0001f4d4 + uVar5 + 4);
    if (bVar1 < 0xf) {
      cVar3 = bVar1 + 1;
    }
    else {
      cVar3 = '\0';
    }
LAB_0001f1cc:
    *(char *)((int)DAT_0001f4d4 + uVar5 + 4) = cVar3;
  }
  else {
    if (param_1 != 0x13) {
      if (param_1 == 0xd) {
        if (uVar5 < 0xb) {
          DAT_0001f4d4[4] = uVar5 + 1;
          uVar6 = puVar2[5] | 1 << (uVar5 + 1 & 0xff);
          puVar2[5] = uVar6;
          uVar6 = 1 << (uVar5 & 0xff) | uVar6;
        }
        else {
          DAT_0001f4d4[4] = 0;
          uVar6 = puVar2[5] | 0x801;
        }
        puVar2[5] = uVar6;
      }
      else if (param_1 == 0x80) {
        if (*(char *)(DAT_0001f4d8 + 1) != '\0') {
          return;
        }
        iVar4 = Unlock_CheckKey(DAT_0001f4d4 + 1);
        if (iVar4 == 0) {
          Gui_ShowScreen(10,4);
        }
        else {
          Buzzer_PlayMelody(8);
          Gui_GoHome();
        }
        WM_DeleteWindow(*puVar2);
        return;
      }
      goto LAB_0001f1e8;
    }
    cVar3 = *(char *)((int)DAT_0001f4d4 + uVar5 + 4);
    if (cVar3 != '\0') {
      cVar3 = cVar3 + -1;
      goto LAB_0001f1cc;
    }
    *(undefined1 *)((int)DAT_0001f4d4 + DAT_0001f4d4[4] + 4) = 0xf;
  }
  puVar2[5] = puVar2[5] | 1 << (puVar2[4] & 0xff);
  Buzzer_PlayMelody(2);
LAB_0001f1e8:
  WM_TimerRestartLocked(*puVar2,0x401);
  return;
}

// ===== 0001f260 Menu_FactorySettings

/* strings 1.00 from 0x080183bc */

undefined8
Menu_FactorySettings(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  short *psVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  uint uVar8;
  char cVar9;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  iVar6 = DAT_0001f4d8;
  puVar1 = DAT_0001f4c8;
  local_1c = (undefined2)param_4;
  local_1a = (undefined2)((uint)param_4 >> 0x10);
  local_20 = (undefined2)param_3;
  local_1e = (undefined2)((uint)param_3 >> 0x10);
  iVar5 = *param_1;
  if (iVar5 == 1) goto LAB_0001f45a;
  if (iVar5 == 0xb) {
    *DAT_0001f4d4 = 0;
    goto LAB_0001f45a;
  }
  if (iVar5 == 0xe) {
    if (((undefined4 *)param_1[3])[1] != 0) {
      Unlock_OnKey(*(undefined4 *)param_1[3]);
    }
    goto LAB_0001f45a;
  }
  if (iVar5 != 0xf) {
    if (iVar5 == 0x15) {
      iVar6 = 0x1802;
    }
    else {
      if (iVar5 != 0x1e) {
        if (iVar5 == 0x113) {
          if (*(char *)(DAT_0001f4d8 + 1) == '\x02') {
            Ui_GoBack();
          }
        }
        else if (iVar5 == 0x401) {
          uVar4 = WM_SelectWindow(param_1[1]);
          GUI_SetColor(DAT_0001f4ec);
          GUI_SetBkColor(0xffffff);
          GUI_SetFont(*puVar1);
          Unlock_DrawCode();
          WM_SelectWindow(uVar4);
        }
        else {
          WM_DefaultProc();
        }
        goto LAB_0001f45a;
      }
      iVar6 = 0;
    }
    param_1[3] = iVar6;
    goto LAB_0001f45a;
  }
  GUI_SetColor(0xffffff);
  psVar2 = DAT_0001f4dc;
  uVar4 = DAT_0001f4cc;
  GUI_SetBkColor(DAT_0001f4cc);
  GUI_SetFont(*puVar1);
  Menu_FactorySettings_frag_0001f45e();
  local_1a = 0x21;
  local_1c = 3;
  GUI_DrawWithColor(&local_20,uVar4);
  Menu_FactorySettings_frag_0001f45e();
  cVar9 = '\0';
  iVar5 = nop_0001f464();
  if (cVar9 == '\0') {
    if (iVar5 == 1) {
      psVar7 = DAT_0001f4e0;
      goto LAB_0001f306;
    }
    if (iVar5 == 2) {
      psVar7 = DAT_0001f4e4;
      goto LAB_0001f306;
    }
  }
  else {
    psVar7 = psVar2;
LAB_0001f306:
    Text_DrawWrapped(&local_20,psVar7,0xc);
  }
  Menu_FactorySettings_frag_0001f45e();
  cVar9 = *psVar2 == -9;
  iVar5 = nop_0001f464();
  if (cVar9 == '\0') {
    if (iVar5 == 1) {
      pcVar3 = s_Calibration_0001f534;
      goto LAB_0001f340;
    }
    if (iVar5 == 2) {
      pcVar3 = s_Debug_0001f540;
      goto LAB_0001f340;
    }
  }
  else {
    pcVar3 = s_Language_Unlock_0001f524;
LAB_0001f340:
    Text_DrawAligned(pcVar3,&local_20,0xc);
  }
  Menu_FactorySettings_frag_0001f45e();
  local_1e = 0x22;
  GUI_DrawWithColor(&local_20,0xffffff);
  GUI_SetColor(uVar4);
  GUI_SetBkColor(0xffffff);
  GUI_SetFont(*puVar1);
  iVar5 = DAT_0001f4e8;
  cVar9 = *(char *)(iVar6 + 1);
  if (cVar9 == '\0' || cVar9 == '\x02') {
    local_20 = 0;
    local_1e = 0x50;
    local_1c = 0xef;
    local_1a = 0x6d;
    pcVar3 = s_Input_Sn_0001f548;
LAB_0001f3e8:
    GUI_DispStringInRect(pcVar3,&local_20,0xe);
  }
  else if (cVar9 == '\x01') {
    uVar8 = 0;
    do {
      iVar6 = rand();
      *(char *)(iVar5 + uVar8) =
           s_0123456789ABCDEF_0001f4f4
           [iVar6 + ((int)(iVar6 + ((uint)(iVar6 >> 3) >> 0x1c)) >> 4) * -0x10];
      pcVar3 = DAT_0001f4d0;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 0xc);
    local_20 = 0;
    local_1e = 0x3c;
    local_1c = 0xef;
    local_1a = 0x77;
    vsprintf(DAT_0001f4d0,100,s_Input_unlock_key__s_0001f554,iVar5);
    goto LAB_0001f3e8;
  }
  Unlock_DrawCode();
  local_20 = 0x3c;
  local_1e = 0x8b;
  local_1c = 0xb3;
  local_1a = 0xad;
  GUI_SetColor(uVar4);
  GUI_DrawRect(&local_20);
LAB_0001f45a:
  return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
}

// ===== 0001f45e Menu_FactorySettings_frag_0001f45e

/* compiler fragment; callers: Menu_FactorySettings */

void Menu_FactorySettings_frag_0001f45e(void)

{
  WM_GetClientRect();
  return;
}

// ===== 0001f464 nop_0001f464

/* compiler fragment; callers: Menu_FactorySettings */

void nop_0001f464(void)

{
  return;
}

// ===== 0002265c Menu_SetValue_frag_0002265c

/* compiler fragment; callers: Menu_SetValue */

undefined4 Menu_SetValue_frag_0002265c(void)

{
  return 0xff;
}

// ===== 00024c1c MenuFactory_OnBack

/* exact 1.00 from 0x0801e1b2 */

longlong MenuFactory_OnBack(void)

{
  uint unaff_r7;
  
  Gui_GoHome();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 00024c6c MenuFactory_GetTitle

/* strings 1.00 from 0x0801e1a8 */

void MenuFactory_GetTitle(void)

{
  int iVar1;
  undefined4 unaff_r7;
  
  iVar1 = *DAT_00024cb0;
  *(undefined4 *)(iVar1 + 0x50) = DAT_00024cb4;
  *(char **)(iVar1 + 0x54) = s_Factory_Setting_00024cc8;
  *(undefined4 *)(iVar1 + 0x58) = DAT_00024cb8;
  *(undefined4 *)(iVar1 + 0x60) = DAT_00024cbc;
  *(undefined4 *)(iVar1 + 100) = DAT_00024cc0;
  *(undefined4 *)(iVar1 + 0x5c) = DAT_00024cc4;
  Menu_AddItem(0x17);
  Menu_AddItem(0x18);
  Menu_AddItem(9);
  Menu_frag_0001d722(0x18,unaff_r7);
  return;
}

// ===== 00024d56 About_Callback_frag_00024d56

/* compiler fragment; callers: About_Callback */

void About_Callback_frag_00024d56(undefined4 param_1)

{
  WM_InvalidateRect(param_1,0);
  return;
}

