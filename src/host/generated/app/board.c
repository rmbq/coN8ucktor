/*
 * app/board.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00017f06 Backlight_IdleTimeout

/* fuzzy 0.81 from 0x0800fd70 */

char Backlight_IdleTimeout(int param_1)

{
  undefined1 uVar1;
  char cVar2;
  char *pcVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  bool bVar8;
  undefined8 uVar9;
  
  iVar6 = DAT_00018450;
  pcVar3 = DAT_00018448;
  cVar2 = *DAT_00018448;
  if ((*DAT_0001844c == '\0') || (iVar5 = Charger_NoneRunning(), iVar5 != 0)) {
    if (DAT_00018454 <= *(uint *)(param_1 + 0x14)) {
      *pcVar3 = '\x13';
      return '\0';
    }
    if (*(uint *)(param_1 + 0x14) < DAT_00018458) {
      Backlight_SetLevel(*(undefined1 *)(iVar6 + 4));
    }
    else {
      Ui_frag_00020654();
    }
  }
  iVar5 = Charger_NoneRunning();
  if ((iVar5 == 0) || (*DAT_00018318 != '\0')) {
    *DAT_00018318 = '\0';
    *(undefined4 *)(param_1 + 0x14) = 0;
    Backlight_SetLevel(*(undefined1 *)(iVar6 + 4));
  }
  if (*(char *)(param_1 + 0x19) == '\0' || *(char *)(param_1 + 0x19) == '\t') goto LAB_00017fee;
  Job_ModeGroup();
  uVar9 = nop_00018014();
  iVar6 = (int)((ulonglong)uVar9 >> 0x20);
  if (iVar6 == 2) {
    *(undefined1 *)((int)uVar9 + param_1 + 0x54) = 3;
  }
  else if (iVar6 != 3) {
    if (iVar6 == 4) {
      iVar6 = Job_ModeGroup((int)*(char *)(param_1 + 0x19));
      *(undefined1 *)(iVar6 + param_1 + 0x54) = 5;
    }
    else if (5 < iVar6 - 5U) {
      if (*(char *)(param_1 + 0x74) == '\x01') {
        if (*pcVar3 == '\x03') goto LAB_00017fee;
        uVar1 = *(undefined1 *)(param_1 + 0x19);
        uVar7 = 3;
      }
      else {
        if (*pcVar3 == '\x02') goto LAB_00017fee;
        uVar1 = *(undefined1 *)(param_1 + 0x19);
        uVar7 = 2;
      }
      Gui_ShowScreen(uVar7,uVar1);
    }
    goto LAB_00017fee;
  }
  cVar4 = '\0';
  if (*DAT_000183d4 != 0) {
    cVar4 = pcVar3[1];
  }
  if (*DAT_000183d4 == 0 || cVar4 == '\0') {
    if (*(char *)(param_1 + 0x74) == '\x01') {
      uVar7 = 2;
    }
    else {
      uVar7 = 1;
    }
    Ui_OpenMenu(uVar7,1);
  }
LAB_00017fee:
  cVar4 = *pcVar3;
  bVar8 = cVar2 == cVar4;
  if (bVar8) {
    cVar4 = *DAT_00018aac;
  }
  if (!bVar8 || cVar4 != '\0') {
    Ui_DeleteAllWindows();
    *(bool *)(param_1 + 3) = *pcVar3 == '\x10';
    cVar4 = '\x01';
  }
  return cVar4;
}

// ===== 00018014 nop_00018014

/* compiler fragment; callers: Backlight_IdleTimeout,Job_FirstBusyChannel */

void nop_00018014(void)

{
  return;
}

// ===== 000180be Key_OnEvent

/* gapfill 0.64 from 0x0800fefc */

undefined4 Key_OnEvent(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte *pbVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  uint extraout_r1;
  int extraout_r1_00;
  uint extraout_r1_01;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  char cVar13;
  bool bVar14;
  
  iVar7 = DAT_0001843c;
  if (DAT_00018458 <= *(uint *)(DAT_0001843c + 0x14)) {
    *(undefined4 *)(DAT_0001843c + 0x14) = 0;
    return param_4;
  }
  *(undefined4 *)(DAT_0001843c + 0x14) = 0;
  puVar2 = DAT_00018cf4;
  pbVar1 = DAT_00018cf0;
  if (*DAT_0001844c == '\0') {
    if (param_1 != 0x11) {
      if (param_1 == 0x13) {
        if (param_2 != 1) {
          return param_4;
        }
        uVar8 = 3;
        goto LAB_000182d8;
      }
      if (param_1 == 0xd) {
        if (param_2 != 1) {
          return param_4;
        }
        uVar8 = 1;
        goto LAB_000182d8;
      }
      if (param_1 != 0x80) {
        return param_4;
      }
      if (param_2 == 1) {
        Buzzer_PlayMelody(4);
      }
      *(undefined1 *)(iVar7 + 1) = 1;
      uVar8 = 0xd;
      goto LAB_0001830a;
    }
    if (param_2 != 1) {
      return param_4;
    }
LAB_000182d6:
    uVar8 = 2;
    goto LAB_000182d8;
  }
  if (param_1 == 0x13) {
    iVar5 = Key_OnEvent_frag_0001832a(0x13,DAT_00018ac8,DAT_00018acc);
    if (iVar5 != 1) {
      iVar5 = Ui_LastActiveChannel();
      cVar13 = iVar5 + -1 == 0;
      Key_OnEvent_frag_00018322(iVar5 + -1,*puVar2);
      puVar3 = DAT_00018cf8;
      if (cVar13 == '\0') {
        for (uVar6 = 0; puVar4 = DAT_00018cfc, uVar6 < (uint)*pbVar1 << 3; uVar6 = uVar6 + 1 & 0xff)
        {
          uVar9 = *puVar3;
          if ((int)((extraout_r1 >> uVar6) << 0x1f) < 0) {
            for (uVar10 = 0; uVar10 = uVar10 & 0xff, uVar10 <= uVar6; uVar10 = uVar10 + 1) {
              uVar9 = uVar9 & ~(1 << uVar10);
            }
          }
          *puVar3 = uVar9;
        }
        for (uVar6 = 0; uVar6 < (uint)*pbVar1 << 3; uVar6 = uVar6 + 1 & 0xff) {
          if ((int)((*puVar3 >> uVar6) << 0x1f) < 0) {
            *puVar3 = *puVar3 & ~(1 << uVar6);
            *DAT_00018d00 = *puVar2;
            *puVar2 = 1 << uVar6;
            if (param_2 != 1) {
              *DAT_00018d04 = 1;
            }
            Buzzer_PlayMelody(3);
            break;
          }
          iVar7 = Ui_LastActiveChannel();
          if (((uint)(1 << (iVar7 - 1U & 0xff)) < *puVar4) && (param_2 == 1)) {
            Buzzer_PlayMelody(1);
          }
        }
        iVar7 = Ui_LastActiveChannel();
        uVar6 = *puVar2;
        iVar7 = iVar7 + -1;
        cVar13 = iVar7 == 0;
LAB_000182c8:
        Key_OnEvent_frag_00018322(iVar7,uVar6);
        if ((cVar13 != '\0') && (param_2 != 1)) {
          uVar8 = 4;
          goto LAB_000182d8;
        }
        goto LAB_000182d6;
      }
    }
LAB_00018202:
    bVar14 = false;
    if (param_2 == 1) {
      uVar8 = 4;
LAB_000182d8:
      uVar8 = Buzzer_PlayMelody(uVar8,param_4);
      return uVar8;
    }
  }
  else {
    if (param_1 == 0x11) {
      iVar5 = Key_OnEvent_frag_0001832a(0x11,DAT_00018ac8,DAT_00018d08);
      cVar13 = iVar5 == 1;
      if (!(bool)cVar13) {
        Ui_FirstActiveChannel();
        Key_OnEvent_frag_00018320();
        if (cVar13 == '\0') {
          cVar13 = extraout_r1_00 == 1;
          if ((bool)cVar13) {
LAB_00018218:
            cVar13 = '\0';
            if (param_2 == 1) {
LAB_000182be:
              cVar13 = '\0';
              Buzzer_PlayMelody();
            }
          }
          else {
            Ui_FirstActiveChannel();
            Key_OnEvent_frag_00018320();
            puVar3 = DAT_00018d0c;
            if (cVar13 != '\0') goto LAB_00018218;
            uVar10 = *DAT_00018d0c;
            uVar9 = (uint)*pbVar1 * 8;
            uVar11 = uVar9 - 1;
            for (uVar6 = 0; uVar6 < uVar9; uVar6 = uVar6 + 1 & 0xff) {
              if ((int)((extraout_r1_01 >> uVar6) << 0x1f) < 0) {
                for (uVar12 = uVar11; uVar12 = uVar12 & 0xff, uVar6 <= uVar12; uVar12 = uVar12 - 1)
                {
                  uVar10 = uVar10 & ~((1 << (uVar11 & 0xff)) >>
                                     (((uint)*pbVar1 * 8 + -1) - uVar12 & 0xff));
                }
              }
            }
            *DAT_00018d0c = uVar10;
            puVar4 = DAT_00018d10;
            uVar6 = 0;
            while( true ) {
              uVar9 = (uint)*pbVar1 * 8;
              cVar13 = uVar6 == uVar9;
              if (uVar9 <= uVar6) break;
              uVar10 = *puVar3;
              uVar9 = (1 << (uVar9 - 1 & 0xff)) >> uVar6;
              if ((uVar10 & uVar9) != 0) {
                *puVar3 = uVar10 & ~uVar9;
                *DAT_00018d14 = *puVar2;
                *puVar2 = uVar9;
                goto LAB_000182be;
              }
              uVar9 = Ui_FirstActiveChannel();
              if ((*puVar4 < (uint)(1 << (uVar9 & 0xff))) && (param_2 == 1)) {
                Buzzer_PlayMelody(1);
              }
              uVar6 = uVar6 + 1 & 0xff;
            }
          }
          iVar7 = Ui_FirstActiveChannel();
          uVar6 = *puVar2;
          goto LAB_000182c8;
        }
      }
      goto LAB_00018202;
    }
    if (param_1 == 0xd) {
      if (*DAT_00018cf0 < 2) {
        return param_4;
      }
      uVar8 = Gui_ShowScreen(7,0,param_4);
      return uVar8;
    }
    bVar14 = param_1 == 0x80;
  }
  if (!bVar14) {
    return param_4;
  }
  *DAT_00018d18 = 1;
  *(undefined1 *)(iVar7 + 1) = 1;
  uVar8 = 0;
LAB_0001830a:
  uVar8 = Ui_OpenMenu(0,uVar8,param_4);
  return uVar8;
}

// ===== 00018320 Key_OnEvent_frag_00018320

/* compiler fragment; callers: Key_OnEvent */

undefined8 Key_OnEvent_frag_00018320(uint param_1)

{
  undefined4 *unaff_r6;
  int unaff_r10;
  
  return CONCAT44(*unaff_r6,unaff_r10 << (param_1 & 0xff));
}

// ===== 00018322 Key_OnEvent_frag_00018322

/* compiler fragment; callers: Key_OnEvent */

int Key_OnEvent_frag_00018322(uint param_1)

{
  int unaff_r10;
  
  return unaff_r10 << (param_1 & 0xff);
}

// ===== 0001832a Key_OnEvent_frag_0001832a

/* compiler fragment; callers: Key_OnEvent */

void Key_OnEvent_frag_0001832a(undefined4 param_1,undefined1 *param_2,undefined1 *param_3)

{
  undefined1 unaff_r10;
  
  *param_3 = unaff_r10;
  *param_2 = unaff_r10;
  Ui_CountActiveChannels();
  return;
}

// ===== 00019ef0 Board_GpioInit_frag_00019ef0

/* compiler fragment; callers: Board_GpioInit */

void Board_GpioInit_frag_00019ef0(void)

{
  *DAT_0001a014 = *DAT_0001a014 & 0xfffffffe;
  return;
}

// ===== 0001a024 Buzzer_PlayMelody

/* callgraph 0.64 from 0x080122dc */

void Buzzer_PlayMelody(undefined4 param_1)

{
  undefined1 *puVar1;
  undefined *puVar2;
  
  puVar1 = DAT_0001a020;
  switch(param_1) {
  case 0:
    puVar2 = (undefined *)0x1a098;
    break;
  case 1:
    puVar2 = (undefined *)0x1a0e0;
    break;
  case 2:
  case 3:
    puVar2 = (undefined *)0x1a0d4;
    break;
  case 4:
    puVar2 = (undefined *)0x1a0ec;
    break;
  case 5:
    puVar2 = (undefined *)0x1a124;
    break;
  case 6:
    puVar2 = (undefined *)0x1a0f8;
    break;
  case 7:
    puVar2 = (undefined *)0x1a13c;
    break;
  case 8:
    puVar2 = (undefined *)0x1a148;
    break;
  case 9:
    puVar2 = (undefined *)0x1a160;
    break;
  case 10:
    puVar2 = (undefined *)0x1a188;
    break;
  case 0xb:
    puVar2 = (undefined *)0x1a198;
    break;
  case 0xc:
    puVar2 = (undefined *)0x1a08c;
    break;
  case 0xd:
    puVar2 = &DAT_0001a0c8;
    break;
  default:
    return;
  }
  *DAT_0001a020 = 1;
  *DAT_0001a014 = *DAT_0001a014 & 0xfffffffe;
  *(undefined **)(puVar1 + 4) = puVar2;
  *(undefined **)(puVar1 + 8) = puVar2 + 8;
  return;
}

// ===== 0001a284 Board_frag_0001a284

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* compiler fragment; callers: Board_ReadBootFlag,Device_GetInfo,PcCmd_QueryDevice */

uint Board_frag_0001a284(void)

{
  uint uVar1;
  
  if (((_Reserved1 & 3) != 0) || (uVar1 = _Reserved1, 0x6000 < _Reserved1)) {
    uVar1 = 0;
  }
  return uVar1;
}

// ===== 0001a298 Board_frag_0001a298

/* compiler fragment; callers: Board_ReadBootFlag,PcLink_HandleFrame */

void Board_frag_0001a298(undefined2 param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_0001a6d0;
  uVar2 = 0;
  do {
    *(undefined2 *)(iVar1 + uVar2 * 2) = param_1;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 6);
  return;
}

// ===== 0001a2ce Board_ReadBootFlag

/* fuzzy 0.88 from 0x08012568 */

bool Board_ReadBootFlag(void)

{
  int iVar1;
  
  iVar1 = Board_frag_0001a284();
  *DAT_0001a6d4 = (byte)(-(uint)(*(char *)(iVar1 + 0x11) == '\0') >> 0x1f);
  iVar1 = Boot_CheckMagic(&DAT_00009abc);
  Board_frag_0001a298(0);
  return iVar1 != 0;
}

// ===== 0001a65a Board_IsSingle

/* single-board unit flag */

undefined1 Board_IsSingle(void)

{
  return *DAT_0001a6d4;
}

// ===== 0001fc20 Key_GetEvent

undefined8 Key_GetEvent(void)

{
  int iVar1;
  undefined4 in_r3;
  undefined4 uVar2;
  
  iVar1 = DAT_0001fd64;
  uVar2 = 0;
  if (*(int *)(DAT_0001fd64 + 4) != 0) {
    vPortEnterCritical();
    uVar2 = *(undefined4 *)(iVar1 + 4);
    *(undefined4 *)(iVar1 + 4) = 0;
    vPortExitCritical();
  }
  return CONCAT44(in_r3,uVar2);
}

// ===== 0001fd04 Key_SetRepeatRate

void Key_SetRepeatRate(int param_1)

{
  char *pcVar1;
  char *pcVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  char cVar6;
  int iVar7;
  int iVar8;
  
  pcVar2 = DAT_0001fd64;
  param_1 = param_1 + -2;
  if (param_1 < 0) {
    param_1 = 0;
  }
  else if (0x1e < param_1) {
    param_1 = 0x1e;
  }
  iVar4 = (int)(param_1 + ((uint)(param_1 >> 1) >> 0x1e)) >> 2;
  if (*DAT_0001fd64 == '\0') {
    if (iVar4 == 0) {
      return;
    }
    *(int *)(DAT_0001fd64 + 8) = iVar4;
    *(int *)(pcVar2 + 0xc) = iVar4;
    *pcVar2 = '\x01';
    cVar3 = '\0';
    pcVar2[0x10] = '\0';
    pcVar2[0x11] = '\0';
    pcVar2[0x12] = '\0';
    pcVar2[0x13] = '\0';
    pcVar2[2] = '\0';
LAB_0001fd00:
    pcVar2[1] = cVar3;
    return;
  }
  cVar3 = DAT_0001fd64[1];
  iVar7 = *(int *)(DAT_0001fd64 + 8);
  pcVar1 = DAT_0001fd64 + 2;
  if (iVar4 == 0) {
    *DAT_0001fd64 = '\0';
    if (*pcVar1 != '\0' || cVar3 != '\0') {
      return;
    }
    if (iVar7 < 3) {
      uVar5 = 0x1f;
    }
    else if (iVar7 < 6) {
      uVar5 = 0xb;
    }
    else {
      uVar5 = 0x15;
    }
    *(undefined4 *)(pcVar2 + 4) = uVar5;
    return;
  }
  iVar8 = *(int *)(DAT_0001fd64 + 0x10) + 0x28;
  *(int *)(DAT_0001fd64 + 0x10) = iVar8;
  if (*pcVar1 == '\0') {
    if (iVar4 - iVar7 < 2) {
      if (-2 < iVar4 - iVar7) {
        if (iVar8 == 0x1e0) {
          if (2 < iVar7 - 3U) {
            return;
          }
          uVar5 = 0xc;
        }
        else {
          if (iVar8 < 0x1e1) {
            return;
          }
          if (iVar4 < 3) {
            uVar5 = 0x21;
          }
          else {
            if (iVar4 < 6) {
              return;
            }
            uVar5 = 0x17;
          }
        }
        *(undefined4 *)(pcVar2 + 4) = uVar5;
        cVar3 = '\x01';
        goto LAB_0001fd00;
      }
      cVar6 = '\x02';
    }
    else {
      cVar6 = '\x01';
    }
    pcVar2[2] = cVar6;
  }
  if (cVar3 != '\0') {
    return;
  }
  iVar7 = iVar4 - *(int *)(pcVar2 + 0xc);
  if (pcVar2[2] == '\x01') {
    if (iVar7 < -1) {
      pcVar2[2] = '\x02';
      goto LAB_0001fca4;
    }
    if (iVar7 < 1) {
      return;
    }
  }
  else {
    if (pcVar2[2] != '\x02') {
      return;
    }
    if (iVar7 < 2) {
      if (-1 < iVar7) {
        return;
      }
LAB_0001fca4:
      uVar5 = 0x1f;
      goto LAB_0001fca6;
    }
    pcVar2[2] = '\x01';
  }
  uVar5 = 0x15;
LAB_0001fca6:
  *(undefined4 *)(pcVar2 + 4) = uVar5;
  *(int *)(pcVar2 + 0xc) = iVar4;
  return;
}

// ===== 0001fd1c Key_Scan

void Key_Scan(void)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  
  pcVar1 = DAT_0001fd68;
  cVar2 = *DAT_0001fd68;
  if (cVar2 == '\0') {
    iVar3 = Key_Scan_frag_0002278c();
    if (iVar3 != 0) {
      return;
    }
    cVar2 = '\x02';
  }
  else {
    if (cVar2 == '\x01') {
      iVar3 = Key_Scan_frag_0002278c();
      if (iVar3 == 0) {
        *pcVar1 = '\x02';
        return;
      }
      iVar3 = *(int *)(pcVar1 + 4) + 1;
      goto LAB_0001fd5e;
    }
    if (cVar2 != '\x02') {
      return;
    }
    iVar3 = Key_Scan_frag_0002278c();
    if (iVar3 == 0) {
      return;
    }
    Key_SetRepeatRate(*(undefined4 *)(pcVar1 + 4));
    cVar2 = '\x01';
  }
  *pcVar1 = cVar2;
  iVar3 = 0;
LAB_0001fd5e:
  *(int *)(pcVar1 + 4) = iVar3;
  return;
}

// ===== 000204a0 Board_GpioInit

void Board_GpioInit(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined2 local_1c [2];
  undefined2 local_18;
  undefined2 local_14;
  undefined1 local_12;
  
  __aeabi_memclr(local_1c,6);
  local_28 = 0;
  local_24 = 0;
  uStack_20 = 0;
  __aeabi_memclr(&local_14,3);
  PWC_Fcg2PeriphClockCmd(4,1);
  PWC_Fcg2PeriphClockCmd(8,1);
  PWC_Fcg2PeriphClockCmd(0x10,1);
  PWC_Fcg0PeriphClockCmd(0x20000,1);
  PORT_fn_L725(1,2,5,0);
  PORT_fn_L725(1,8,4,0);
  PORT_fn_L725(1,0x1000,4,0);
  local_1c[0] = 0;
  nop_00020608();
  uVar3 = DAT_000206e4;
  uVar2 = DAT_000206e0;
  uVar1 = DAT_000206dc;
  local_18 = 0x1068;
  TIMERA_BaseInit(DAT_000206dc,local_1c);
  TIMERA_BaseInit(uVar2,local_1c);
  local_1c[0] = 6;
  nop_00020608(0,local_1c);
  local_18 = 0x20d;
  TIMERA_BaseInit(uVar3);
  nop_000205fa();
  local_28 = local_28 & 0xffff;
  local_24._2_2_ = (undefined2)((uint)local_24 >> 0x10);
  local_24._0_2_ = 0x100;
  nop_00020616(0,7);
  TIMERA_CompareInit(uVar1);
  TIMERA_CompareCmd(uVar1,7,1);
  TIMERA_CompareInit(uVar2,1,&local_28);
  TIMERA_CompareCmd(uVar2,1,1);
  nop_000205fa();
  local_28 = (uint)CONCAT12(1,(undefined2)local_28);
  local_24 = CONCAT22(local_24._2_2_,1);
  nop_00020616(0,3);
  TIMERA_CompareInit(uVar3);
  TIMERA_CompareCmd(uVar3,3,1);
  local_12 = 0;
  local_14 = 0;
  TIMERA_fn_22d14(uVar1,&local_14);
  TIMERA_fn_22d14(uVar2,&local_14);
  TIMERA_fn_22d14(uVar3,&local_14);
  TIMERA_IrqCmd(uVar1,1);
  TIMERA_IrqCmd(uVar2,1);
  Board_GpioInit_frag_00019ef0();
  return;
}

// ===== 000205fa nop_000205fa

/* compiler fragment; callers: Board_GpioInit */

void nop_000205fa(void)

{
  return;
}

// ===== 00020608 nop_00020608

/* compiler fragment; callers: Board_GpioInit */

void nop_00020608(void)

{
  return;
}

// ===== 00020616 nop_00020616

/* compiler fragment; callers: Board_GpioInit */

void nop_00020616(void)

{
  return;
}

// ===== 00020630 Backlight_SetDuty

/* Timer A channel 7 compare */

void Backlight_SetDuty(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = DAT_000206dc;
  if (param_1 != 0) {
    TIMERA_SetCompareValue(DAT_000206dc,7,param_1);
  }
  TIMERA_CompareCmd(uVar1,7,param_1 != 0);
  return;
}

// ===== 00020658 Backlight_SetLevel

/* exact 1.00 from 0x08019680 */

undefined8 Backlight_SetLevel(uint param_1)

{
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = DAT_000206ec;
  uStack_c = DAT_000206f0;
  if (5 < param_1) {
    param_1 = 5;
  }
  Backlight_SetDuty(*(undefined2 *)((int)&local_10 + param_1 * 2));
  return CONCAT44(uStack_c,local_10);
}

// ===== 00020676 Led_Breathe

void Led_Breathe(void)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  
  uVar1 = DAT_000206e0;
  uVar2 = (*DAT_000206e8 + 1) % 0x12d;
  *DAT_000206e8 = uVar2;
  if (uVar2 < 0x33) {
LAB_000206d6:
    uVar5 = 0;
  }
  else {
    if (uVar2 < 0x97) {
      iVar3 = uVar2 - 0x32;
LAB_000206c6:
      uVar2 = (uint)(iVar3 * 0x1068) / 300;
      uVar4 = (undefined2)uVar2;
      if ((uVar2 & 0xffff) == 0) goto LAB_000206d6;
    }
    else {
      if (200 < uVar2) {
        iVar3 = 300 - uVar2;
        goto LAB_000206c6;
      }
      uVar4 = 0x578;
    }
    TIMERA_SetCompareValue(uVar1,1,uVar4);
    uVar5 = 1;
  }
  TIMERA_CompareCmd(uVar1,1,uVar5);
  return;
}

// ===== 0002182e Buzzer_Tick

/* key scan and beeper sequencer */

void Buzzer_Tick(void)

{
  int *piVar1;
  byte *pbVar2;
  char cVar3;
  short sVar4;
  uint *puVar5;
  uint *puVar6;
  undefined1 *puVar7;
  undefined1 uVar8;
  uint uVar9;
  short sVar10;
  uint uVar11;
  
  *DAT_00021b40 = *DAT_00021b40 + 1;
  Key_Scan();
  puVar7 = DAT_0001a020;
  puVar5 = DAT_0001a014;
  switch(*DAT_0001a020) {
  case 0:
    goto switchD_00019f82_caseD_0;
  case 1:
    *DAT_0001a014 = *DAT_0001a014 & 0xfffffffe;
    *puVar7 = 2;
    puVar7[0xc] = 0;
    *(undefined2 *)(puVar7 + 0xe) = *(undefined2 *)(*(int *)(puVar7 + 4) + 4);
    return;
  case 2:
    piVar1 = (int *)(DAT_0001a020 + 8);
    pbVar2 = DAT_0001a020 + 0xc;
    uVar9 = (uint)*(ushort *)(*piVar1 + (uint)*pbVar2 * 4);
    *DAT_0001a020 = 3;
    *(short *)(puVar7 + 0x10) = *(short *)(*piVar1 + (uint)*pbVar2 * 4 + 2) * 10;
    puVar6 = DAT_0001a01c;
    puVar5 = DAT_0001a014;
    if ((uVar9 == 0) || (*(short *)(*(int *)(puVar7 + 4) + 6) == 1 && *(uint *)(puVar7 + 0x14) == 0)
       ) {
      uVar9 = *DAT_0001a014 & 0xfffffffe;
    }
    else {
      if (uVar9 < 100) {
        uVar9 = 100;
      }
      else if (5000 < uVar9) {
        uVar9 = 5000;
      }
      uVar11 = (DAT_0001a018 / uVar9 & 0xffff) >> 1;
      if (*(short *)(*(int *)(puVar7 + 4) + 6) != 0) {
        uVar11 = uVar11 / *(uint *)(puVar7 + 0x14);
      }
      TIMERA_Cmd(DAT_0001a01c,DAT_0001a018 / uVar9 & 0xffff);
      TIMERA_SetCompareValue(puVar6,3,uVar11);
      *puVar6 = *puVar6 & 0xffff0000;
      uVar9 = *puVar5 | 1;
    }
    *puVar5 = uVar9;
    return;
  case 3:
    sVar4 = *(short *)(DAT_0001a020 + 0x10);
    sVar10 = 0;
    if (sVar4 != 0) {
      *(short *)(DAT_0001a020 + 0x10) = sVar4 + -1;
      sVar10 = sVar4 + -1;
    }
    if (sVar4 != 0 && sVar10 != 0) {
      return;
    }
    cVar3 = puVar7[0xc];
    puVar7[0xc] = cVar3 + 1U;
    if (**(ushort **)(puVar7 + 4) <= (ushort)(byte)(cVar3 + 1U)) {
      sVar4 = *(short *)(puVar7 + 0xe);
      sVar10 = 0;
      if (sVar4 != 0) {
        *(short *)(puVar7 + 0xe) = sVar4 + -1;
        sVar10 = sVar4 + -1;
      }
      if (sVar4 != 0 && sVar10 != 0) {
        *puVar7 = 2;
        puVar7[0xc] = 0;
        return;
      }
      goto switchD_00019f82_default;
    }
    uVar8 = 2;
    break;
  default:
switchD_00019f82_default:
    *puVar5 = *puVar5 & 0xfffffffe;
    uVar8 = 0;
  }
  *puVar7 = uVar8;
switchD_00019f82_caseD_0:
  return;
}

// ===== 000225e4 Buzzer_SetVolume

void Buzzer_SetVolume(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 3) {
    uVar1 = 1;
  }
  else if (param_1 == 2) {
    uVar1 = 0x32;
  }
  else if (param_1 == 1) {
    uVar1 = 100;
  }
  else {
    uVar1 = 0;
  }
  *DAT_00022778 = uVar1;
  return;
}

// ===== 0002278c Key_Scan_frag_0002278c

/* compiler fragment; callers: Key_Scan */

undefined8 Key_Scan_frag_0002278c(void)

{
  int iVar1;
  undefined4 unaff_r7;
  
  iVar1 = PORT_SetFunc(1,0x10);
  return CONCAT44(unaff_r7,(uint)(iVar1 != 0));
}

// ===== 0002279e Key_GpioInit

/* also frees JTAG pins (PORT_DebugPortSetting 0x1F) */

undefined8 Key_GpioInit(void)

{
  uint local_10;
  undefined1 local_c;
  undefined1 uStack_b;
  undefined1 local_a;
  undefined1 uStack_9;
  
  local_10 = 0;
  local_c = 0;
  uStack_b = 0;
  local_a = 0;
  uStack_9 = 0;
  PORT_DebugPortSetting(0x1f);
  local_10 = local_10 & 0xffffff00;
  local_c = 1;
  PORT_Init(1,0x10,&local_10);
  local_10 = CONCAT31(local_10._1_3_,1);
  local_a = 0;
  local_c = 0;
  uStack_b = 0;
  PORT_Init(0,0x8000,&local_10);
  PORT_ResetBits(0,0x8000);
  return CONCAT17(uStack_9,CONCAT16(local_a,CONCAT15(uStack_b,CONCAT14(local_c,local_10))));
}

// ===== 00025dcc Wdt_Feed

/* write 0x0123 / 0x3210 refresh keys */

undefined4 Wdt_Feed(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_00025de0;
  *DAT_00025de0 = 0x123;
  *puVar1 = 0x3210;
  return 0;
}

