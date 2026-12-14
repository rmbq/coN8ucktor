/*
 * generated/app/self_test.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08007bf4 .. 0x080088c4
 */
#include "ghidra_types.h"

// ===== 08007bf4 SelfTest_IsActive

undefined4 SelfTest_IsActive(void)

{
  if ((*(char *)(DAT_0800889c + 1) == '\0') && (*(char *)(DAT_0800889c + 2) == '\0')) {
    return 0;
  }
  return 1;
}

// ===== 08007c0e SelfTest_InputInRange

uint SelfTest_InputInRange(int param_1)

{
  return ~-(uint)((uint)(DAT_080088a0 + param_1) < 0x25e5) >> 0x1f;
}

// ===== 08007c22 SelfTest_RefInRange

uint SelfTest_RefInRange(int param_1)

{
  return ~-(uint)((uint)(DAT_080088a4 + param_1) < 0x191) >> 0x1f;
}

// ===== 08007c36 SelfTest_TempInRange

uint SelfTest_TempInRange(int param_1)

{
  return ~-(uint)(param_1 + 10U < 0x59) >> 0x1f;
}

// ===== 08007c42 SelfTest_VoltInRange

uint SelfTest_VoltInRange(int param_1)

{
  return ~-(uint)(param_1 - 0x547U < 0x191) >> 0x1f;
}

// ===== 08007c54 SelfTest_CheckSensors

/* error code 2..7 */

undefined8 SelfTest_CheckSensors(void)

{
  int iVar1;
  undefined4 in_r3;
  char cVar2;
  uint uVar3;
  
  cVar2 = '\0';
  iVar1 = SelfTest_RefInRange(*DAT_080088a8);
  if (iVar1 == 0) {
    for (uVar3 = 0; uVar3 < 5; uVar3 = uVar3 + 1) {
      iVar1 = SelfTest_TempInRange((int)*(char *)(DAT_080088ac + uVar3));
      if (iVar1 != 0) {
        cVar2 = (char)uVar3 + '\x03';
        break;
      }
    }
  }
  else {
    cVar2 = '\x02';
  }
  return CONCAT44(in_r3,(int)cVar2);
}

// ===== 08007c8a Safety_AllOff

/* PA6 and PF1 off, all channels stopped */

void Safety_AllOff(void)

{
  uint uVar1;
  
  Out_PA6_Set(0);
  Out_PF1_Set(0);
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1) {
    PowerHw_StopChannel(uVar1 & 0xff);
  }
  return;
}

// ===== 08007cac SelfTest_Command

/* host cmd 0xFE: 0x01 full test, 0x10, 0x2n charge ch n, 0x3n discharge ch n */

uint SelfTest_Command(int param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  undefined2 *puVar2;
  undefined1 *puVar3;
  uint uVar4;
  uint uVar5;
  
  puVar1 = DAT_0800889c;
  if (param_1 == 1) {
    DAT_0800889c[2] = 0xb;
    puVar1[6] = 1;
  }
  else if (param_1 == 0x10) {
    DAT_0800889c[2] = 0x1e;
  }
  else if (param_1 - 0x20U < 8) {
    DAT_0800889c[5] = (char)param_1 + -0x20;
    puVar1[2] = 0x19;
    *puVar1 = 1;
  }
  else if (param_1 - 0x30U < 8) {
    DAT_0800889c[5] = (char)param_1 + -0x30;
    puVar1[2] = 0x19;
    *puVar1 = 2;
  }
  *param_2 = puVar1[2];
  param_2[1] = puVar1[3];
  puVar3 = DAT_080088ac;
  param_2[2] = *DAT_080088ac;
  param_2[3] = puVar3[1];
  param_2[4] = puVar3[2];
  param_2[5] = puVar3[3];
  param_2[6] = puVar3[4];
  param_2[7] = 0;
  puVar2 = DAT_080088a8;
  param_2[8] = (char)*DAT_080088a8;
  param_2[9] = (char)((ushort)*puVar2 >> 8);
  uVar4 = 10;
  for (uVar5 = 0; uVar5 < 8; uVar5 = uVar5 + 1) {
    param_2[uVar4 & 0xff] = (char)*(undefined2 *)(puVar1 + uVar5 * 2 + 0x14);
    uVar4 = (uVar4 & 0xff) + 1 & 0xff;
    param_2[uVar4] = (char)((ushort)*(undefined2 *)(puVar1 + uVar5 * 2 + 0x14) >> 8);
    uVar4 = uVar4 + 1;
  }
  for (uVar5 = 0; uVar5 < 8; uVar5 = uVar5 + 1) {
    param_2[uVar4 & 0xff] = (char)*(undefined4 *)(puVar1 + uVar5 * 4 + 0x48);
    uVar4 = (uVar4 & 0xff) + 1 & 0xff;
    param_2[uVar4] = (char)((uint)*(undefined4 *)(puVar1 + uVar5 * 4 + 0x48) >> 8);
    uVar4 = uVar4 + 1;
  }
  return uVar4 & 0xff;
}

// ===== 08007d6e SelfTest_Sample

undefined4 SelfTest_Sample(void)

{
  int iVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  undefined4 in_r3;
  uint uVar4;
  
  iVar1 = DAT_0800889c;
  if (*(char *)(DAT_0800889c + 2) != '\0') {
    Adc_ResetFilters();
    for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1) {
      uVar2 = Adc_ChannelCurrent(uVar4 & 0xff);
      *(undefined2 *)(iVar1 + uVar4 * 2 + 0x14) = uVar2;
      uVar3 = Adc_ChannelDischargeCurrent(uVar4 & 0xff);
      *(undefined4 *)(iVar1 + uVar4 * 4 + 0x48) = uVar3;
    }
  }
  return in_r3;
}

// ===== 08007da8 SelfTest_Goto

/* next state after delay */

void SelfTest_Goto(undefined1 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = DAT_0800889c;
  *(undefined1 *)(DAT_0800889c + 4) = param_1;
  *(undefined1 *)(iVar1 + 2) = 6;
  *(undefined4 *)(iVar1 + 0x44) = param_2;
  return;
}

// ===== 08007db6 SelfTest_Begin

void SelfTest_Begin(void)

{
  uint uVar1;
  
  Out_PA6_Set(1);
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1) {
    PowerHw_StopChannel(uVar1 & 0xff);
  }
  SelfTest_Goto(9,100);
  return;
}

// ===== 08007dda SelfTest_Request

void SelfTest_Request(void)

{
  *(undefined1 *)(DAT_0800889c + 2) = 0xb;
  return;
}

// ===== 08007de4 SelfTest_Cancel

void SelfTest_Cancel(void)

{
  *(undefined1 *)(DAT_0800889c + 2) = 9;
  return;
}

// ===== 08007dee SelfTest_IsBusy

undefined4 SelfTest_IsBusy(void)

{
  if ((((*(char *)(DAT_0800889c + 2) < '\v') || ('\x18' < *(char *)(DAT_0800889c + 2))) &&
      (*(char *)(DAT_0800889c + 2) != '\x01')) &&
     ((*(char *)(DAT_0800889c + 2) != '\x06' ||
      ((0xd < (int)*(char *)(DAT_0800889c + 4) - 0xbU && (*(char *)(DAT_0800889c + 2) != '\x01')))))
     ) {
    return 0;
  }
  return 1;
}

// ===== 08007e2c SelfTest_Result

/* 1 running, 2 pass, 3 fail */

undefined4 SelfTest_Result(void)

{
  if (*(char *)(DAT_0800889c + 2) == '\x01') {
    return 2;
  }
  if (*(char *)(DAT_0800889c + 2) == '\x18') {
    return 3;
  }
  return 1;
}

// ===== 08007e4c SelfTest_Process

/* self-test state machine (10 ms) */

uint SelfTest_Process(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort *puVar4;
  char *pcVar5;
  char *pcVar6;
  undefined2 *puVar7;
  undefined2 uVar8;
  uint uVar9;
  int iVar10;
  uint extraout_r3;
  uint uVar11;
  uint unaff_r7;
  
  pcVar6 = DAT_0800889c;
  uVar9 = param_4;
  if (DAT_0800889c[2] != '\0') {
    SelfTest_Sample();
    uVar9 = extraout_r3;
  }
  pcVar5 = DAT_0800889c;
  switch(pcVar6[2]) {
  case '\0':
    cVar1 = pcVar6[9];
    iVar10 = SelfTest_InputInRange(*DAT_080088a8);
    pcVar6[9] = cVar1 + 1U;
    if ((iVar10 != 0) && (10 < (byte)(cVar1 + 1U))) {
      pcVar6[9] = '\0';
      pcVar6[3] = '\x02';
      Safety_AllOff();
      Led_ShowSystemState(2);
      uVar9 = SelfTest_Goto(10,200,param_4);
      return uVar9;
    }
    break;
  case '\x01':
  case '\v':
  case '\f':
  case '\r':
  case '\x0e':
  case '\x0f':
  case '\x10':
  case '\x11':
  case '\x12':
  case '\x13':
  case '\x14':
  case '\x15':
  case '\x16':
  case '\x17':
  case '\x18':
    if (DAT_0800889c[2] == '\v') {
      Safety_AllOff();
      Led_ShowSystemState(6);
      pcVar5[0x68] = '\0';
      pcVar5[0x69] = '\0';
      pcVar5[0x6a] = '\0';
      pcVar5[0x6b] = '\0';
      pcVar5[2] = '\f';
      return uVar9;
    }
    if (DAT_0800889c[2] == '\f') {
      Out_PF1_Set(1);
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        PowerHw_StopChannel(uVar11 & 0xff);
      }
      iVar10 = *(int *)(pcVar5 + 0x68);
      *(uint *)(pcVar5 + 0x68) = iVar10 + 1U;
      if (iVar10 + 1U < 0x33) {
        return uVar9;
      }
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        PowerHw_SetDischargePwm(uVar11 & 0xff,100);
        pcVar5[uVar11 + 0xc] = '\0';
      }
      pcVar5[3] = '\0';
      pcVar5[8] = '\0';
      uVar9 = SelfTest_Goto(0xd,0x32,uVar9);
      return uVar9;
    }
    if (DAT_0800889c[2] == '\r') {
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        PowerHw_SetDischargePwm(uVar11 & 0xff,0);
        iVar10 = SelfTest_VoltInRange(*(undefined2 *)(DAT_080088c0 + uVar11 * 2));
        if (iVar10 != 0) {
          SelfTest_SetError((int)(char)((char)uVar11 + '\b'));
          SelfTest_MarkFailed(uVar11 & 0xff);
        }
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        Out_PF1_Set(1);
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            (pcVar5 + uVar11 * 2 + 0x24)[0] = -0x80;
            (pcVar5 + uVar11 * 2 + 0x24)[1] = '\f';
            PowerHw_SetChargePwm(uVar11 & 0xff,0xc80);
          }
        }
        uVar9 = SelfTest_Goto(0xe,200,uVar9);
        return uVar9;
      }
    }
    else if (DAT_0800889c[2] == '\x0e') {
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        *(ushort *)(pcVar5 + uVar11 * 2 + 0x34) = *(ushort *)(pcVar5 + uVar11 * 2 + 0x14);
        if ((0x4b0 < *(ushort *)(pcVar5 + uVar11 * 2 + 0x14)) &&
           (iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff), iVar10 != 0)) {
          SelfTest_SetError((int)(char)((char)uVar11 + ' '));
          SelfTest_MarkFailed(uVar11 & 0xff);
        }
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 == 0) {
            SelfTest_ChargePwmOff(uVar11 & 0xff);
          }
          else {
            SelfTest_ChargePwmMid();
          }
        }
        uVar9 = SelfTest_Goto(0x17,200,uVar9);
        return uVar9;
      }
    }
    else if (DAT_0800889c[2] == '\x17') {
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        *(ushort *)(pcVar5 + uVar11 * 2 + 0x34) = *(ushort *)(pcVar5 + uVar11 * 2 + 0x14);
        if ((0x5dc < (int)((uint)*DAT_080088a8 - (uint)*(ushort *)(pcVar5 + uVar11 * 2 + 0x14))) &&
           (iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff), iVar10 != 0)) {
          SelfTest_SetError((int)(char)((char)uVar11 + ' '));
          SelfTest_MarkFailed(uVar11 & 0xff);
        }
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        SelfTest_ChargePwmOff(0);
        SelfTest_ChargePwmOff(2);
        SelfTest_ChargePwmOff(4);
        SelfTest_ChargePwmOff(6);
        for (uVar11 = 1; uVar11 < 8; uVar11 = uVar11 + 2) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 == 0) {
            SelfTest_ChargePwmOff(uVar11 & 0xff);
          }
          else {
            SelfTest_ChargePwmMid();
          }
        }
        uVar9 = SelfTest_Goto(0xf,500,uVar9);
        return uVar9;
      }
    }
    else if (DAT_0800889c[2] == '\x0f') {
      iVar10 = SelfTest_CheckChargeCurrent(0);
      if (iVar10 != 0) {
        SelfTest_SetError(0x10);
      }
      iVar10 = SelfTest_CheckChargeCurrent(2);
      if (iVar10 != 0) {
        SelfTest_SetError(0x12);
      }
      iVar10 = SelfTest_CheckChargeCurrent(4);
      if (iVar10 != 0) {
        SelfTest_SetError(0x14);
      }
      iVar10 = SelfTest_CheckChargeCurrent(6);
      if (iVar10 != 0) {
        SelfTest_SetError(0x16);
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        SelfTest_ChargePwmOff(1);
        SelfTest_ChargePwmOff(3);
        SelfTest_ChargePwmOff(5);
        SelfTest_ChargePwmOff(7);
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 2) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 == 0) {
            SelfTest_ChargePwmOff(uVar11 & 0xff);
          }
          else {
            SelfTest_ChargePwmMid();
          }
        }
        uVar9 = SelfTest_Goto(0x10,500,uVar9);
        return uVar9;
      }
    }
    else if (DAT_0800889c[2] == '\x10') {
      iVar10 = SelfTest_CheckChargeCurrent(1);
      if (iVar10 != 0) {
        SelfTest_SetError(0x11);
      }
      iVar10 = SelfTest_CheckChargeCurrent(3);
      if (iVar10 != 0) {
        SelfTest_SetError(0x13);
      }
      iVar10 = SelfTest_CheckChargeCurrent(5);
      if (iVar10 != 0) {
        SelfTest_SetError(0x15);
      }
      iVar10 = SelfTest_CheckChargeCurrent(7);
      if (iVar10 != 0) {
        SelfTest_SetError(0x17);
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            (pcVar5 + uVar11 * 2 + 0x24)[0] = '`';
            (pcVar5 + uVar11 * 2 + 0x24)[1] = '\t';
            PowerHw_SetChargePwm(uVar11 & 0xff,0x960);
          }
        }
        uVar9 = SelfTest_Goto(0x12,200,uVar9);
        return uVar9;
      }
    }
    else {
      if (DAT_0800889c[2] == '\x12') {
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            (pcVar5 + uVar11 * 2 + 0x24)[0] = -0x40;
            (pcVar5 + uVar11 * 2 + 0x24)[1] = '\x12';
            PowerHw_SetChargePwm(uVar11 & 0xff,0x12c0);
          }
        }
        uVar9 = SelfTest_Goto(0x11,0x14,uVar9);
        return uVar9;
      }
      if (DAT_0800889c[2] == '\x11') {
        SelfTest_DischargePwmOff(0);
        SelfTest_DischargePwmOff(2);
        SelfTest_DischargePwmOff(4);
        SelfTest_DischargePwmOff(6);
        for (uVar11 = 1; uVar11 < 8; uVar11 = uVar11 + 2) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            SelfTest_DischargePwmOn(uVar11 & 0xff);
          }
        }
        uVar9 = SelfTest_Goto(0x13,300,uVar9);
        return uVar9;
      }
      if (DAT_0800889c[2] != '\x13') {
        if (DAT_0800889c[2] == '\x15') {
          for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
            iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
            if (iVar10 != 0) {
              (pcVar5 + uVar11 * 2 + 0x24)[0] = -0x40;
              (pcVar5 + uVar11 * 2 + 0x24)[1] = '\x12';
              PowerHw_SetChargePwm(uVar11 & 0xff,0x12c0);
            }
          }
          uVar9 = SelfTest_Goto(0x14,0x14,uVar9);
          return uVar9;
        }
        if (DAT_0800889c[2] == '\x14') {
          SelfTest_DischargePwmOff(1);
          SelfTest_DischargePwmOff(3);
          SelfTest_DischargePwmOff(5);
          SelfTest_DischargePwmOff(7);
          for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 2) {
            iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
            if (iVar10 != 0) {
              SelfTest_DischargePwmOn(uVar11 & 0xff);
            }
          }
          uVar9 = SelfTest_Goto(0x16,300,uVar9);
          return uVar9;
        }
        if (DAT_0800889c[2] != '\x16') {
          return uVar9;
        }
        iVar10 = SelfTest_CheckDischargeCurrent(0);
        if (iVar10 != 0) {
          SelfTest_SetError(0x18);
        }
        iVar10 = SelfTest_CheckDischargeCurrent(2);
        if (iVar10 != 0) {
          SelfTest_SetError(0x1a);
        }
        iVar10 = SelfTest_CheckDischargeCurrent(4);
        if (iVar10 != 0) {
          SelfTest_SetError(0x1c);
        }
        iVar10 = SelfTest_CheckDischargeCurrent(6);
        if (iVar10 != 0) {
          SelfTest_SetError(0x1e);
        }
        if (pcVar5[6] != '\0') {
          pcVar5[6] = '\0';
          SelfTest_CheckSensors();
          SelfTest_SetError();
        }
        Safety_AllOff();
        pcVar5[0xb] = '\0';
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 == 0) {
            pcVar5[0xb] = pcVar5[0xb] | (byte)(1 << (uVar11 & 0xff));
          }
        }
        *(char *)(DAT_080088b0 + 1) = pcVar5[0xb];
        Settings_Save();
        pcVar5[3] = pcVar5[8];
        if (pcVar5[3] == '\0') {
          pcVar5[2] = '\x01';
          uVar9 = Led_ShowSystemState(7,uVar9);
          return uVar9;
        }
        pcVar5[2] = '\x18';
        return uVar9;
      }
      iVar10 = SelfTest_CheckDischargeCurrent(1);
      if (iVar10 != 0) {
        SelfTest_SetError(0x19);
      }
      iVar10 = SelfTest_CheckDischargeCurrent(3);
      if (iVar10 != 0) {
        SelfTest_SetError(0x1b);
      }
      iVar10 = SelfTest_CheckDischargeCurrent(5);
      if (iVar10 != 0) {
        SelfTest_SetError(0x1d);
      }
      iVar10 = SelfTest_CheckDischargeCurrent(7);
      if (iVar10 != 0) {
        SelfTest_SetError(0x1f);
      }
      iVar10 = SelfTest_AllPassed();
      if (iVar10 == 0) {
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          SelfTest_DischargePwmOff(uVar11 & 0xff);
        }
        for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
          iVar10 = SelfTest_ChannelFailed(uVar11 & 0xff);
          if (iVar10 != 0) {
            (pcVar5 + uVar11 * 2 + 0x24)[0] = '`';
            (pcVar5 + uVar11 * 2 + 0x24)[1] = '\t';
            PowerHw_SetChargePwm(uVar11 & 0xff,0x960);
          }
        }
        uVar9 = SelfTest_Goto(0x15,200,uVar9);
        return uVar9;
      }
    }
    Safety_AllOff(uVar9);
    Led_ShowSystemState(3);
    pcVar6 = DAT_0800889c;
    DAT_0800889c[3] = DAT_0800889c[8];
    pcVar6[2] = '\x18';
    return unaff_r7;
  case '\x02':
  case '\x03':
  case '\x04':
  case '\x19':
  case '\x1a':
  case '\x1b':
  case '\x1c':
  case '\x1d':
    uVar9 = (uint)(byte)pcVar6[5];
    if (DAT_0800889c[2] == '\x19') {
      Safety_AllOff(0x19,param_4);
      puVar4 = DAT_080088b8;
      puVar4[0x12] = 0;
      puVar4[0x13] = 0;
      pcVar5[2] = '\x1a';
    }
    puVar4 = DAT_080088b8;
    if (pcVar5[2] == '\x1a') {
      Out_PA6_Set(1);
      Out_PF1_Set(1);
      for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
        SelfTest_ChargePwmOff(uVar11 & 0xff);
        SelfTest_DischargePwmOff(uVar11 & 0xff);
      }
      uVar11 = *(int *)(DAT_080088b8 + 0x12) + 1;
      *(uint *)(DAT_080088b8 + 0x12) = uVar11;
      if (0x32 < uVar11) {
        SelfTest_ChargePwmMid(uVar9);
        SelfTest_Goto(0x1b,800);
        uVar11 = 0;
        pcVar5[3] = '\0';
      }
    }
    else if (pcVar5[2] == '\x1b') {
      uVar3 = (ushort)*(uint *)(pcVar5 + uVar9 * 4 + 0x48);
      uVar11 = *(uint *)(pcVar5 + uVar9 * 4 + 0x48) & 0xffff;
      DAT_080088b8[uVar9 + 2] = uVar3;
      puVar7 = DAT_080088bc;
      if (*pcVar5 == '\x02') {
        if (uVar11 - 0x321 < 399) {
          *puVar4 = uVar3;
          Safety_AllOff();
          uVar11 = 4;
          pcVar5[2] = '\x04';
        }
        else {
          Safety_AllOff();
          pcVar5[2] = '\x1d';
          uVar11 = uVar9 + 0x38;
          pcVar5[3] = (char)uVar11;
        }
      }
      else if (*pcVar5 == '\x01') {
        if (uVar11 - 0x28b < 199) {
          DAT_080088bc[uVar9 + 10] =
               (short)((*(ushort *)(pcVar5 + uVar9 * 2 + 0x14) / 6 << 0xe) / uVar11);
          *puVar4 = uVar3;
          Out_PA6_Set(0);
          uVar11 = SelfTest_Goto(0x1c,500);
          if (uVar9 == 7) {
            puVar7[0x1c] = 0xaa55;
            uVar8 = Calib_Checksum();
            *puVar7 = uVar8;
            CalibFlash_ErasePage();
            uVar11 = Calib_Save();
            if (uVar11 == 0) {
              pcVar5[2] = '\x1d';
              uVar11 = 0x48;
              pcVar5[3] = 'H';
            }
          }
        }
        else {
          Safety_AllOff();
          pcVar5[2] = '\x1d';
          uVar11 = uVar9 + 0x28;
          pcVar5[3] = (char)uVar11;
        }
      }
    }
    else {
      if (pcVar5[2] == '\x1c') {
        uVar11 = *(uint *)(pcVar5 + uVar9 * 4 + 0x48);
        DAT_080088b8[uVar9 + 10] = (ushort)uVar11;
        Safety_AllOff();
        pcVar5[2] = '\x03';
        if ((int)(*puVar4 - 0x32) <= (int)(uVar11 & 0xffff)) {
          pcVar5[2] = '\x1d';
          pcVar5[3] = (char)(uVar9 + 0x30);
          return uVar9 + 0x30;
        }
        if (6 < uVar9) {
          uVar9 = SelfTest_Goto(2,100);
          for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
            uVar9 = SelfTest_DischargePwmOn(uVar11 & 0xff);
          }
          return uVar9;
        }
      }
      else {
        if ((int)pcVar5[2] != 2) {
          return (int)pcVar5[2];
        }
        for (uVar9 = 0; uVar9 < 8; uVar9 = uVar9 + 1) {
          SelfTest_DischargePwmOff(uVar9 & 0xff);
        }
      }
      uVar11 = 3;
      pcVar5[2] = '\x03';
    }
    return uVar11;
  case '\x05':
  case '\x1e':
  case '\x1f':
  case ' ':
    if (DAT_0800889c[2] == '\x1e') {
      Out_PA6_Set(1);
      if (pcVar5[7] == '\0') {
        Calib_Defaults();
      }
      SelfTest_Goto(0x1f,1000);
      pcVar5[3] = '\0';
      bVar2 = pcVar5[7];
      pcVar5[7] = (char)(bVar2 + 1);
      return bVar2 + 1;
    }
    uVar9 = (uint)DAT_0800889c[2];
    if (uVar9 == 0x1f) {
      uVar9 = (uint)(byte)DAT_0800889c[7];
      if (uVar9 == 1) {
        DAT_0800889c[2] = '\x05';
        for (uVar11 = 0; uVar11 < 4; uVar11 = uVar11 + 1) {
          if (0xc6 < *(ushort *)(pcVar5 + uVar11 * 2 + 0x14) - 0xfa1) {
            pcVar5[2] = ' ';
            pcVar5[3] = (char)uVar11 + '@';
            break;
          }
          DAT_080088bc[uVar11 + 2] = (short)(0x4000000 / *(ushort *)(pcVar5 + uVar11 * 2 + 0x14));
        }
      }
      else if (uVar9 == 2) {
        DAT_0800889c[2] = '\x05';
        for (uVar11 = 4; uVar11 < 8; uVar11 = uVar11 + 1) {
          if (0xc6 < *(ushort *)(pcVar5 + uVar11 * 2 + 0x14) - 0xfa1) {
            pcVar5[2] = ' ';
            pcVar5[3] = (char)uVar11 + '@';
            break;
          }
          DAT_080088bc[uVar11 + 2] = (short)(0x4000000 / *(ushort *)(pcVar5 + uVar11 * 2 + 0x14));
        }
      }
      if ((pcVar5[2] == '\x05') && (uVar9 == 2)) {
        uVar9 = 0;
        pcVar5[7] = '\0';
      }
    }
    return uVar9;
  case '\x06':
    iVar10 = *(int *)(pcVar6 + 0x44);
    *(int *)(pcVar6 + 0x44) = iVar10 - param_1;
    if (iVar10 - param_1 < 1) {
      pcVar6[2] = pcVar6[4];
      return param_4;
    }
    break;
  case '\a':
    Safety_AllOff();
    Led_ShowSystemState(0);
    uVar9 = SelfTest_Goto(8,0x5dc,param_4);
    return uVar9;
  case '\b':
    uVar9 = SelfTest_Begin(param_4);
    return uVar9;
  case '\t':
    Out_PA6_Set(1);
    Out_PF1_Set(1);
    PowerStage_UpdateAll();
    if (*(char *)(DAT_080088b0 + 1) != '\0') {
      Led_ShowSystemState(3);
    }
    uVar9 = SelfTest_Goto(0,200,param_4);
    return uVar9;
  case '\n':
    SelfTest_Goto(10,200);
    iVar10 = SelfTest_InputInRange(*DAT_080088a8);
    if (iVar10 != 0) {
      pcVar6[2] = '\n';
      pcVar6[9] = '\0';
      return param_4;
    }
    cVar1 = pcVar6[9];
    pcVar6[9] = cVar1 + 1U;
    if (10 < (byte)(cVar1 + 1U)) {
      pcVar6[9] = '\0';
      SelfTest_Begin();
      uVar9 = Led_ShowSystemState(7,param_4);
      return uVar9;
    }
    break;
  case '!':
    Out_PA6_Set(DAT_0800889c[10]);
    Out_PF1_Set(1);
    for (uVar11 = 0; uVar11 < 8; uVar11 = uVar11 + 1) {
      PowerHw_SetChargePwm(uVar11 & 0xff,*(undefined2 *)(pcVar5 + uVar11 * 2 + 0x24));
      PowerHw_SetDischargePwm(uVar11 & 0xff,*(undefined2 *)(DAT_080088b4 + uVar11 * 2));
    }
    return uVar9;
  }
  return param_4;
}

// ===== 08007fb2 SelfTest_ChargePwmMid

void SelfTest_ChargePwmMid(int param_1)

{
  *(undefined2 *)(DAT_0800889c + param_1 * 2 + 0x24) = 0x708;
  PowerHw_SetChargePwm();
  return;
}

// ===== 08007fc4 SelfTest_ChargePwmOff

void SelfTest_ChargePwmOff(int param_1)

{
  *(undefined2 *)(DAT_0800889c + param_1 * 2 + 0x24) = 0x12c0;
  PowerHw_SetChargePwm();
  return;
}

// ===== 08007fd6 SelfTest_DischargePwmOn

void SelfTest_DischargePwmOn(int param_1)

{
  *(undefined2 *)(DAT_080088b4 + param_1 * 2) = 0x12c0;
  PowerHw_SetDischargePwm();
  return;
}

// ===== 08007fe6 SelfTest_DischargePwmOff

void SelfTest_DischargePwmOff(int param_1)

{
  *(undefined2 *)(DAT_080088b4 + param_1 * 2) = 0;
  PowerHw_SetDischargePwm();
  return;
}

// ===== 08008268 SelfTest_SetError

void SelfTest_SetError(undefined1 param_1)

{
  if (*(char *)(DAT_0800889c + 8) == '\0') {
    *(undefined1 *)(DAT_0800889c + 8) = param_1;
  }
  return;
}

// ===== 08008278 SelfTest_ChannelFailed

uint SelfTest_ChannelFailed(int param_1)

{
  return -(uint)(*(char *)(param_1 + DAT_0800889c + 0xc) == '\0') >> 0x1f;
}

// ===== 08008288 SelfTest_AllPassed

undefined8 SelfTest_AllPassed(void)

{
  int iVar1;
  undefined4 in_r3;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 1;
  uVar3 = 0;
  do {
    if (7 < uVar3) {
LAB_080082a4:
      return CONCAT44(in_r3,uVar2);
    }
    iVar1 = SelfTest_ChannelFailed(uVar3 & 0xff);
    if (iVar1 != 0) {
      uVar2 = 0;
      goto LAB_080082a4;
    }
    uVar3 = uVar3 + 1;
  } while( true );
}

// ===== 080082a8 SelfTest_MarkFailed

void SelfTest_MarkFailed(int param_1)

{
  *(undefined1 *)(param_1 + DAT_0800889c + 0xc) = 1;
  return;
}

// ===== 080082ce SelfTest_CheckChargeCurrent

longlong SelfTest_CheckChargeCurrent(int param_1)

{
  int iVar1;
  uint unaff_r7;
  
  iVar1 = DAT_0800889c + param_1 * 2;
  if ((int)(*(ushort *)(iVar1 + 0x34) - 0x5dc) < (int)(uint)*(ushort *)(iVar1 + 0x14)) {
    SelfTest_MarkFailed();
    return CONCAT44(unaff_r7,1);
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 080082f0 SelfTest_CheckDischargeCurrent

longlong SelfTest_CheckDischargeCurrent(int param_1)

{
  uint unaff_r7;
  
  if (*(ushort *)(DAT_0800889c + param_1 * 2 + 0x14) < 0x1f5) {
    return (ulonglong)unaff_r7 << 0x20;
  }
  SelfTest_MarkFailed();
  return CONCAT44(unaff_r7,1);
}

