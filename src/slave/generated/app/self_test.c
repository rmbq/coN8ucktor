/*
 * app/self_test.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0000655e SelfTest_frag_0000655e

/* compiler fragment; callers: HostLink_HandleFrame,SelfTest_ChannelTest */

undefined4 SelfTest_frag_0000655e(void)

{
  undefined4 unaff_r7;
  
  Board_Init_frag_00008e62();
  disableIRQinterrupts();
  Flash_WriteByte(0xfc00);
  enableIRQinterrupts();
  return unaff_r7;
}

// ===== 0000656a SelfTest_frag_0000656a

/* compiler fragment; callers: HostLink_HandleFrame,SelfTest_ChannelTest */

void SelfTest_frag_0000656a(void)

{
  Calib_Save(DAT_000066bc,0xfc00,0x30);
  return;
}

// ===== 00009684 SelfTest_IsActive

/* fuzzy 0.80 from 0x08007bf4 */

undefined4 SelfTest_IsActive(void)

{
  undefined4 uVar1;
  
  if ((*(char *)(DAT_00009810 + 1) != '\0') || (uVar1 = 0, *(char *)(DAT_00009810 + 2) != '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}

// ===== 00009698 SelfTest_Sample_frag_00009698

/* compiler fragment; callers: SelfTest_Sample */

uint SelfTest_Sample_frag_00009698(int param_1)

{
  return ~-(uint)((uint)(param_1 + DAT_00009814) < DAT_00009980) >> 0x1f;
}

// ===== 000096a2 SelfTest_TempInRange

/* exact 1.00 from 0x08007c36 */

uint SelfTest_TempInRange(int param_1)

{
  return ~-(uint)(param_1 + 10U < 0x59) >> 0x1f;
}

// ===== 000096cc SelfTest_Command

/* fuzzy 0.87 from 0x08007cac */

uint SelfTest_Command(int param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  puVar1 = DAT_00009810;
  if (param_1 == 1) {
    DAT_00009810[2] = 0xb;
    puVar1[6] = 1;
  }
  else if (param_1 == 0x10) {
    DAT_00009810[2] = 0x1e;
  }
  else if (param_1 - 0x20U < 8) {
    DAT_00009810[5] = (char)param_1 + -0x20;
    puVar1[2] = 0x19;
    *puVar1 = 1;
  }
  else if (param_1 - 0x30U < 8) {
    DAT_00009810[5] = (char)param_1 + -0x30;
    puVar1[2] = 0x19;
    *puVar1 = 2;
  }
  *param_2 = puVar1[2];
  param_2[1] = puVar1[3];
  puVar2 = DAT_000099c0;
  param_2[2] = *DAT_000099c0;
  param_2[3] = puVar2[1];
  param_2[4] = puVar2[2];
  param_2[5] = puVar2[3];
  param_2[6] = puVar2[4];
  uVar5 = 0;
  param_2[7] = 0;
  puVar3 = DAT_000099c4;
  param_2[8] = (char)*DAT_000099c4;
  param_2[9] = (char)((ushort)*puVar3 >> 8);
  uVar4 = 10;
  uVar6 = 0;
  do {
    param_2[uVar4 & 0xff] = (char)*(undefined2 *)(puVar1 + uVar6 * 2 + 0xc);
    uVar4 = (uVar4 & 0xff) + 1 & 0xff;
    param_2[uVar4] = (char)((ushort)*(undefined2 *)(puVar1 + uVar6 * 2 + 0xc) >> 8);
    uVar4 = uVar4 + 1;
    uVar6 = uVar6 + 1;
  } while (uVar6 < 8);
  do {
    param_2[uVar4 & 0xff] = (char)*(undefined4 *)(puVar1 + uVar5 * 4 + 0x50);
    uVar4 = (uVar4 & 0xff) + 1 & 0xff;
    param_2[uVar4] = (char)((uint)*(undefined4 *)(puVar1 + uVar5 * 4 + 0x50) >> 8);
    uVar4 = uVar4 + 1;
    uVar5 = uVar5 + 1;
  } while (uVar5 < 8);
  return uVar4 & 0xff;
}

// ===== 0000977a SelfTest_Goto

/* fuzzy 0.79 from 0x08007da8 */

void SelfTest_Goto(undefined1 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = DAT_000099a0;
  *(undefined1 *)(DAT_000099a0 + 4) = param_1;
  *(undefined1 *)(iVar1 + 2) = 6;
  *(undefined4 *)(iVar1 + 0x4c) = param_2;
  return;
}

// ===== 00009786 SelfTest_Begin

/* fuzzy 0.80 from 0x08007db6 */

void SelfTest_Begin(void)

{
  uint uVar1;
  
  Out_PA6_Set(1);
  uVar1 = 0;
  do {
    PowerHw_StopChannel(uVar1 & 0xff);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  SelfTest_Goto(9,100);
  return;
}

// ===== 000097a6 SelfTest_Request

/* exact 1.00 from 0x08007dda */

void SelfTest_Request(void)

{
  *(undefined1 *)(DAT_000099a0 + 2) = 0xb;
  return;
}

// ===== 000097ae SelfTest_Cancel

/* fuzzy 1.00 from 0x08007de4 */

void SelfTest_Cancel(void)

{
  *(undefined1 *)(DAT_000099a0 + 2) = 9;
  return;
}

// ===== 000097b6 SelfTest_IsBusy

/* exact 1.00 from 0x08007dee */

undefined4 SelfTest_IsBusy(void)

{
  if ((((*(char *)(DAT_000099a0 + 2) < '\v') || ('\x18' < *(char *)(DAT_000099a0 + 2))) &&
      (*(char *)(DAT_000099a0 + 2) != '\x01')) &&
     ((*(char *)(DAT_000099a0 + 2) != '\x06' ||
      ((0xd < (int)*(char *)(DAT_000099a0 + 4) - 0xbU && (*(char *)(DAT_000099a0 + 2) != '\x01')))))
     ) {
    return 0;
  }
  return 1;
}

// ===== 000097f2 SelfTest_Result

/* exact 1.00 from 0x08007e2c */

undefined4 SelfTest_Result(void)

{
  if (*(char *)(DAT_000099a0 + 2) == '\x01') {
    return 2;
  }
  if (*(char *)(DAT_000099a0 + 2) == '\x18') {
    return 3;
  }
  return 1;
}

// ===== 00009818 SelfTest_Process

/* called every 10 ms from main */

int SelfTest_Process(int param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  byte bVar7;
  uint uVar8;
  
  iVar1 = DAT_000099a0;
  uVar6 = 0;
  if ((*(char *)(DAT_000099a0 + 2) != '\0') && (*(char *)(DAT_000099a0 + 2) != '\0')) {
    Adc_ResetFilters();
    uVar8 = 0;
    do {
      uVar2 = Adc_ChannelCurrent(uVar8 & 0xff);
      *(undefined2 *)(iVar1 + uVar8 * 2 + 0xc) = uVar2;
      uVar3 = Adc_ChannelDischargeCurrent(uVar8 & 0xff);
      *(undefined4 *)(iVar1 + uVar8 * 4 + 0x50) = uVar3;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 8);
  }
  bVar7 = *(char *)(iVar1 + 9) + 1;
  uVar2 = *DAT_000099c4;
  iVar4 = (int)*(char *)(iVar1 + 2);
  if (iVar4 == 0) {
    iVar4 = SelfTest_Sample_frag_00009698(uVar2);
    *(byte *)(iVar1 + 9) = bVar7;
    if (iVar4 == 0) {
      return param_1;
    }
    if (bVar7 < 0xb) {
      return param_1;
    }
    *(undefined1 *)(iVar1 + 9) = 0;
    *(undefined1 *)(iVar1 + 3) = 2;
    Safety_AllOff();
    Led_ShowSystemState(2);
    uVar3 = 200;
    uVar5 = 10;
    goto LAB_000098fc;
  }
  if (iVar4 == 1) {
LAB_00009944:
    SelfTest_StateMachine();
    return param_1;
  }
  if (iVar4 - 2U < 3) {
LAB_0000994a:
    SelfTest_ChannelTest(*(undefined1 *)(iVar1 + 5));
    return param_1;
  }
  if (iVar4 == 5) {
LAB_00009952:
    SelfTest_CalibStep();
    return param_1;
  }
  if (iVar4 == 6) {
    iVar4 = *(int *)(iVar1 + 0x4c) - param_1;
    *(int *)(iVar1 + 0x4c) = iVar4;
    if (iVar4 < 1) {
      *(undefined1 *)(iVar1 + 2) = *(undefined1 *)(iVar1 + 4);
      return param_1;
    }
    return param_1;
  }
  if (iVar4 == 7) {
    Safety_AllOff();
    Led_ShowSystemState(0);
    uVar5 = 8;
    uVar3 = DAT_00009b48;
  }
  else {
    if (iVar4 == 8) {
      SelfTest_Begin();
      return param_1;
    }
    if (iVar4 != 9) {
      if (iVar4 == 10) {
        SelfTest_Goto(10,200);
        iVar4 = SelfTest_Sample_frag_00009698(uVar2);
        if (iVar4 != 0) {
          *(undefined1 *)(iVar1 + 2) = 10;
          *(undefined1 *)(iVar1 + 9) = 0;
          return param_1;
        }
        *(byte *)(iVar1 + 9) = bVar7;
        if (bVar7 < 0xb) {
          return param_1;
        }
        *(undefined1 *)(iVar1 + 9) = 0;
        SelfTest_Begin();
        Led_ShowSystemState(7);
        return param_1;
      }
      if (iVar4 - 0xbU < 0xe) goto LAB_00009944;
      if (iVar4 - 0x19U < 5) goto LAB_0000994a;
      if (2 < iVar4 - 0x1eU) {
        if (iVar4 - 0x1eU != 3) {
          return param_1;
        }
        Out_PA6_Set(*(undefined1 *)(iVar1 + 10));
        Out_PD1_Set(1);
        do {
          iVar4 = iVar1 + uVar6 * 2;
          PowerHw_SetChargePwm(uVar6 & 0xff,*(undefined2 *)(iVar4 + 0x1c));
          PowerHw_SetDischargePwm(uVar6 & 0xff,*(undefined2 *)(iVar4 + 0x2c));
          uVar6 = uVar6 + 1;
        } while (uVar6 < 8);
        return param_1;
      }
      goto LAB_00009952;
    }
    Out_PA6_Set(1);
    Out_PD1_Set(1);
    PowerStage_UpdateAll();
    if (*(char *)(DAT_00009b4c + 1) != '\0') {
      Led_ShowSystemState(3);
    }
    uVar5 = 0;
    uVar3 = 200;
  }
LAB_000098fc:
  SelfTest_Goto(uVar5,uVar3);
  return param_1;
}

// ===== 00009984 SelfTest_ChargePwmMid

/* fuzzy 0.72 from 0x08007fb2 */

undefined4 SelfTest_ChargePwmMid(int param_1)

{
  undefined4 unaff_r7;
  
  *(undefined2 *)(DAT_000099a0 + param_1 * 2 + 0x1c) = 0x708;
  PowerHw_SetChargePwm();
  return unaff_r7;
}

// ===== 0000998c SelfTest_DischargePwmOn

/* fuzzy 0.77 from 0x08007fd6 */

undefined4 SelfTest_DischargePwmOn(int param_1)

{
  undefined4 unaff_r7;
  
  *(undefined2 *)(DAT_000099a0 + param_1 * 2 + 0x1c) = 0x12c0;
  PowerHw_SetChargePwm();
  return unaff_r7;
}

// ===== 000099a4 SelfTest_frag_000099a4

/* compiler fragment; callers: SelfTest_ChannelTest,SelfTest_Process */

undefined4 SelfTest_frag_000099a4(int param_1)

{
  undefined4 unaff_r7;
  
  *(undefined2 *)(DAT_00009c9c + param_1 * 2 + 0x2c) = 0x12c0;
  PowerHw_SetDischargePwm();
  return unaff_r7;
}

// ===== 000099ac SelfTest_frag_000099ac

/* compiler fragment; callers: SelfTest_ChannelTest,SelfTest_Process */

undefined4 SelfTest_frag_000099ac(int param_1)

{
  undefined4 unaff_r7;
  
  *(undefined2 *)(DAT_00009c9c + param_1 * 2 + 0x2c) = 0;
  PowerHw_SetDischargePwm();
  return unaff_r7;
}

// ===== 000099c8 SelfTest_ChannelTest

undefined8 SelfTest_ChannelTest(int param_1)

{
  ushort uVar1;
  ushort *puVar2;
  char *pcVar3;
  undefined2 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  char cVar8;
  uint uVar9;
  undefined4 local_20;
  ushort local_1c;
  undefined2 uStack_1a;
  
  pcVar3 = DAT_00009c9c;
  uVar9 = 0;
  if (DAT_00009c9c[2] == '\x19') {
    Safety_AllOff();
    puVar2 = DAT_00009ca0;
    puVar2[0x12] = 0;
    puVar2[0x13] = 0;
    pcVar3[2] = '\x1a';
  }
  if (pcVar3[2] == '\x1a') {
    Out_PA6_Set(1);
    Out_PD1_Set(1);
    uVar9 = 0;
    do {
      SelfTest_DischargePwmOn(uVar9 & 0xff);
      SelfTest_frag_000099ac(uVar9 & 0xff);
      uVar9 = uVar9 + 1;
    } while (uVar9 < 8);
    iVar5 = *(int *)(DAT_00009ca0 + 0x12);
    *(uint *)(DAT_00009ca0 + 0x12) = iVar5 + 1U;
    if (0x32 < iVar5 + 1U) {
      SelfTest_ChargePwmMid(param_1);
      SelfTest_Goto(0x1b,800);
      pcVar3[3] = '\0';
    }
    return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
  }
  iVar5 = param_1 * 2;
  cVar8 = (char)param_1;
  if (pcVar3[2] == '\x1b') {
    uVar1 = (ushort)*(uint *)(pcVar3 + param_1 * 4 + 0x50);
    uVar9 = *(uint *)(pcVar3 + param_1 * 4 + 0x50) & 0xffff;
    DAT_00009ca0[param_1 + 2] = uVar1;
    if (*pcVar3 != '\x02') {
      if (*pcVar3 == '\x01') {
        if (0xc6 < uVar9 + DAT_00009ca8) {
          Safety_AllOff();
          pcVar3[2] = '\x1d';
          cVar8 = cVar8 + '(';
          goto LAB_00009b28;
        }
        iVar6 = __aeabi_idivmod(*(undefined2 *)(pcVar3 + iVar5 + 0xc),6);
        uVar4 = __aeabi_idivmod(iVar6 << 0xe,uVar9);
        DAT_00009cac[param_1 + 10] = uVar4;
        *DAT_00009ca0 = uVar1;
        Out_PA6_Set(0);
        SelfTest_Goto(0x1c,500);
        if (param_1 == 7) {
          DAT_00009cac[0x17] = (short)DAT_00009cb0;
          uVar4 = Calib_Checksum();
          *DAT_00009cac = uVar4;
          SelfTest_frag_0000655e();
          iVar6 = SelfTest_frag_0000656a();
          if (iVar6 == 0) {
            pcVar3[2] = '\x1d';
            pcVar3[3] = 'H';
            return CONCAT26(uStack_1a,CONCAT24(local_1c,0xe));
          }
        }
      }
      goto LAB_00009b44;
    }
    if (0x18e < uVar9 + DAT_00009ca4) {
      Safety_AllOff();
      pcVar3[2] = '\x1d';
      cVar8 = cVar8 + '8';
LAB_00009b28:
      pcVar3[3] = cVar8;
      return CONCAT26(uStack_1a,CONCAT24(local_1c,iVar5));
    }
    *DAT_00009ca0 = uVar1;
    Safety_AllOff();
    cVar8 = '\x04';
  }
  else {
    if (pcVar3[2] == '\x1c') {
      uVar7 = *(uint *)(pcVar3 + param_1 * 4 + 0x50);
      local_1c = (ushort)uVar7;
      DAT_00009ca0[param_1 + 10] = local_1c;
      Safety_AllOff();
      pcVar3[2] = '\x03';
      if ((int)(*DAT_00009ca0 - 0x1e) <= (int)(uVar7 & 0xffff)) {
        pcVar3[2] = '\x1d';
        cVar8 = cVar8 + '0';
        goto LAB_00009b28;
      }
      if (6 < param_1) {
        SelfTest_Goto(2,100);
        do {
          SelfTest_frag_000099a4(uVar9 & 0xff);
          uVar9 = uVar9 + 1;
        } while (uVar9 < 8);
        goto LAB_00009b44;
      }
    }
    else {
      if (pcVar3[2] != '\x02') goto LAB_00009b44;
      do {
        SelfTest_frag_000099ac(uVar9 & 0xff);
        uVar9 = uVar9 + 1;
      } while (uVar9 < 8);
    }
    cVar8 = '\x03';
  }
  pcVar3[2] = cVar8;
LAB_00009b44:
  return CONCAT26(uStack_1a,CONCAT24(local_1c,iVar5));
}

// ===== 00009b50 SelfTest_CalibStep

int SelfTest_CalibStep(void)

{
  int iVar1;
  undefined2 uVar2;
  int in_r3;
  uint uVar3;
  int local_18;
  
  iVar1 = DAT_00009c9c;
  uVar3 = 0;
  if (*(char *)(DAT_00009c9c + 2) == '\x1e') {
    Out_PA6_Set(1);
    if (*(char *)(iVar1 + 7) == '\0') {
      Calib_Defaults();
    }
    SelfTest_Goto(0x1f,1000);
    *(undefined1 *)(iVar1 + 3) = 0;
    *(char *)(iVar1 + 7) = *(char *)(iVar1 + 7) + '\x01';
    return in_r3;
  }
  local_18 = in_r3;
  if (*(char *)(DAT_00009c9c + 2) == '\x1f') {
    if (*(char *)(DAT_00009c9c + 7) == '\x01') {
      *(undefined1 *)(DAT_00009c9c + 2) = 5;
      do {
        if (0x12a < (uint)*(ushort *)(iVar1 + uVar3 * 2 + 0xc) + DAT_00009cb4) {
          *(undefined1 *)(iVar1 + 2) = 0x20;
          *(char *)(iVar1 + 3) = (char)uVar3 + '@';
          return in_r3;
        }
        uVar2 = __aeabi_idivmod(0x4000000);
        *(undefined2 *)(DAT_00009cac + uVar3 * 2 + 4) = uVar2;
        uVar3 = uVar3 + 1;
      } while (uVar3 < 4);
      return in_r3;
    }
    if (*(char *)(DAT_00009c9c + 7) == '\x02') {
      *(undefined1 *)(DAT_00009c9c + 2) = 5;
      uVar3 = 4;
      do {
        local_18 = uVar3 * 2;
        if (0x12a < (uint)*(ushort *)(iVar1 + local_18 + 0xc) + DAT_00009cb4) {
          *(undefined1 *)(iVar1 + 2) = 0x20;
          *(char *)(iVar1 + 3) = (char)uVar3 + '@';
          break;
        }
        uVar2 = __aeabi_idivmod(0x4000000);
        *(undefined2 *)(DAT_00009cac + local_18 + 4) = uVar2;
        uVar3 = uVar3 + 1;
      } while (uVar3 < 8);
    }
    if ((*(char *)(iVar1 + 2) == '\x05') && (*(char *)(iVar1 + 7) == '\x02')) {
      *(undefined1 *)(iVar1 + 7) = 0;
    }
  }
  return local_18;
}

// ===== 00009c12 SelfTest_SetError

/* exact 1.00 from 0x08008268 */

void SelfTest_SetError(undefined1 param_1)

{
  if (*(char *)(DAT_00009c9c + 8) == '\0') {
    *(undefined1 *)(DAT_00009c9c + 8) = param_1;
  }
  return;
}

// ===== 00009c20 SelfTest_ChannelFailed

/* fuzzy 0.80 from 0x08008278 */

uint SelfTest_ChannelFailed(int param_1)

{
  return -(uint)(*(char *)(DAT_00009cb8 + param_1) == '\0') >> 0x1f;
}

// ===== 00009c2c SelfTest_AllPassed

undefined8 SelfTest_AllPassed(void)

{
  int iVar1;
  undefined4 in_r3;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 1;
  uVar3 = 0;
  do {
    iVar1 = SelfTest_ChannelFailed(uVar3 & 0xff);
    if (iVar1 != 0) {
      uVar2 = 0;
      break;
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 < 8);
  return CONCAT44(in_r3,uVar2);
}

// ===== 00009c4a SelfTest_frag_00009c4a

/* compiler fragment; callers: SelfTest_CheckDischargeCurrent,SelfTest_Process */

void SelfTest_frag_00009c4a(int param_1)

{
  *(undefined1 *)(DAT_00009cb8 + param_1) = 1;
  return;
}

// ===== 00009c52 SelfTest_Process_frag_00009c52

/* compiler fragment; callers: SelfTest_Process */

undefined4 SelfTest_Process_frag_00009c52(void)

{
  int iVar1;
  undefined4 unaff_r7;
  
  Safety_AllOff();
  Led_ShowSystemState(3);
  iVar1 = DAT_00009c9c;
  *(undefined1 *)(DAT_00009c9c + 3) = *(undefined1 *)(DAT_00009c9c + 8);
  *(undefined1 *)(iVar1 + 2) = 0x18;
  return unaff_r7;
}

// ===== 00009c6a SelfTest_CheckChargeCurrent

longlong SelfTest_CheckChargeCurrent(int param_1)

{
  int iVar1;
  uint unaff_r7;
  
  iVar1 = DAT_00009c9c + param_1 * 2;
  if ((int)((uint)*(ushort *)(iVar1 + 0x3c) + DAT_00009cbc) < (int)(uint)*(ushort *)(iVar1 + 0xc)) {
    SelfTest_frag_00009c4a();
    return CONCAT44(unaff_r7,1);
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 00009c84 SelfTest_CheckDischargeCurrent

/* fuzzy 0.84 from 0x080082f0 */

longlong SelfTest_CheckDischargeCurrent(int param_1)

{
  uint unaff_r7;
  
  if (*(ushort *)(DAT_00009c9c + param_1 * 2 + 0xc) < 0x1f5) {
    return (ulonglong)unaff_r7 << 0x20;
  }
  SelfTest_frag_00009c4a();
  return CONCAT44(unaff_r7,1);
}

// ===== 00009cc8 SelfTest_StateMachine

undefined8 SelfTest_StateMachine(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  char cVar10;
  int unaff_r7;
  bool bVar11;
  uint local_20;
  ushort local_1c;
  undefined2 uStack_1a;
  
  iVar6 = DAT_00009e88;
  iVar7 = DAT_00009e80;
  uVar8 = 0;
  if (*(char *)(DAT_00009e80 + 2) == '\v') {
    Safety_AllOff();
    Led_ShowSystemState(6);
    *(undefined4 *)(iVar7 + 0x70) = 0;
    uVar2 = 0xc;
LAB_0000a1e8:
    *(undefined1 *)(iVar7 + 2) = uVar2;
LAB_0000a1ea:
    return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
  }
  if (*(char *)(DAT_00009e80 + 2) == '\f') {
    Out_PD1_Set(1);
    uVar8 = 0;
    do {
      PowerHw_StopChannel(uVar8 & 0xff);
      uVar8 = uVar8 + 1;
    } while (uVar8 < 8);
    uVar8 = *(int *)(iVar7 + 0x70) + 1;
    *(uint *)(iVar7 + 0x70) = uVar8;
    iVar6 = DAT_00009e84;
    if (0x32 < uVar8) {
      uVar8 = 0;
      do {
        PowerHw_SetDischargePwm(uVar8 & 0xff,100);
        *(undefined1 *)(iVar6 + uVar8) = 0;
        uVar8 = uVar8 + 1;
      } while (uVar8 < 8);
      *(undefined1 *)(iVar7 + 3) = 0;
      *(undefined1 *)(iVar7 + 8) = 0;
      unaff_r7 = 0x32;
      uVar4 = 0xd;
      goto LAB_0000a10e;
    }
    goto LAB_0000a1ea;
  }
  if (*(char *)(DAT_00009e80 + 2) == '\r') {
    uVar9 = 0;
    do {
      PowerHw_SetDischargePwm(uVar9 & 0xff,0);
      if (400 < (uint)*(ushort *)(iVar6 + uVar9 * 2) + DAT_00009e8c) {
        SelfTest_SetError((int)(char)((char)uVar9 + '\b'));
        SelfTest_frag_00009c4a(uVar9 & 0xff);
      }
      uVar9 = uVar9 + 1;
    } while (uVar9 < 8);
    iVar5 = SelfTest_AllPassed();
    bVar11 = false;
    unaff_r7 = iVar6;
    if (iVar5 == 0) {
      Out_PD1_Set(1);
      do {
        iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
        if (iVar6 != 0) {
          *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0xc80;
          PowerHw_SetChargePwm(uVar8 & 0xff,0xc80);
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < 8);
      unaff_r7 = 200;
      uVar4 = 0xe;
      goto LAB_0000a10e;
    }
  }
  else if (*(char *)(DAT_00009e80 + 2) == '\x0e') {
    uVar9 = 0;
    do {
      iVar6 = iVar7 + uVar9 * 2;
      uVar1 = *(ushort *)(iVar6 + 0xc);
      *(ushort *)(iVar6 + 0x3c) = uVar1;
      if ((DAT_00009e90 <= (int)(uint)uVar1) &&
         (iVar6 = SelfTest_ChannelFailed(uVar9 & 0xff), iVar6 != 0)) {
        SelfTest_SetError((int)(char)((char)uVar9 + ' '));
        SelfTest_frag_00009c4a(uVar9 & 0xff);
      }
      uVar9 = uVar9 + 1;
    } while (uVar9 < 8);
    iVar7 = SelfTest_AllPassed();
    bVar11 = false;
    if (iVar7 == 0) {
      do {
        iVar7 = SelfTest_ChannelFailed(uVar8 & 0xff);
        if (iVar7 == 0) {
          SelfTest_DischargePwmOn(uVar8 & 0xff);
        }
        else {
          SelfTest_ChargePwmMid(uVar8 & 0xff);
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < 8);
      unaff_r7 = 200;
      uVar4 = 0x17;
      goto LAB_0000a10e;
    }
  }
  else {
    local_1c = *DAT_00009e94;
    uVar9 = 1;
    unaff_r7 = 500;
    if (*(char *)(DAT_00009e80 + 2) != '\x17') {
      if (*(char *)(DAT_00009e80 + 2) == '\x0f') {
        iVar6 = SelfTest_CheckChargeCurrent(0);
        if (iVar6 != 0) {
          SelfTest_SetError(0x10);
        }
        iVar6 = SelfTest_CheckChargeCurrent(2);
        if (iVar6 != 0) {
          SelfTest_SetError(0x12);
        }
        iVar6 = SelfTest_CheckChargeCurrent(4);
        if (iVar6 != 0) {
          SelfTest_SetError(0x14);
        }
        iVar6 = SelfTest_CheckChargeCurrent(6);
        if (iVar6 != 0) {
          SelfTest_SetError(0x16);
        }
        iVar6 = SelfTest_AllPassed();
        bVar11 = false;
        if (iVar6 == 0) {
          SelfTest_DischargePwmOn(1);
          SelfTest_DischargePwmOn(3);
          SelfTest_DischargePwmOn(5);
          SelfTest_DischargePwmOn(7);
          do {
            iVar7 = SelfTest_ChannelFailed(uVar8 & 0xff);
            if (iVar7 == 0) {
              SelfTest_DischargePwmOn(uVar8 & 0xff);
            }
            else {
              SelfTest_ChargePwmMid(uVar8 & 0xff);
            }
            uVar8 = uVar8 + 2;
          } while (uVar8 < 8);
          unaff_r7 = 500;
          uVar4 = 0x10;
          goto LAB_0000a10e;
        }
      }
      else {
        if (*(char *)(DAT_00009e80 + 2) != '\x10') {
          if (*(char *)(DAT_00009e80 + 2) == '\x12') {
            do {
              iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
              if (iVar6 != 0) {
                *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0x12c0;
                PowerHw_SetChargePwm(uVar8 & 0xff,0x12c0);
              }
              uVar8 = uVar8 + 1;
            } while (uVar8 < 8);
            unaff_r7 = 0x14;
            uVar4 = 0x11;
            goto LAB_0000a10e;
          }
          if (*(char *)(DAT_00009e80 + 2) == '\x11') {
            SelfTest_frag_000099ac(0);
            SelfTest_frag_000099ac(2);
            SelfTest_frag_000099ac(4);
            SelfTest_frag_000099ac(6);
            do {
              iVar7 = SelfTest_ChannelFailed(uVar9 & 0xff);
              if (iVar7 != 0) {
                SelfTest_frag_000099a4(uVar9 & 0xff);
              }
              uVar9 = uVar9 + 2;
            } while (uVar9 < 8);
            unaff_r7 = 300;
            uVar4 = 0x13;
            goto LAB_0000a10e;
          }
          if (*(char *)(DAT_00009e80 + 2) == '\x13') {
            iVar6 = SelfTest_CheckDischargeCurrent(1);
            if (iVar6 != 0) {
              SelfTest_SetError(0x19);
            }
            iVar6 = SelfTest_CheckDischargeCurrent(3);
            if (iVar6 != 0) {
              SelfTest_SetError(0x1b);
            }
            iVar6 = SelfTest_CheckDischargeCurrent(5);
            if (iVar6 != 0) {
              SelfTest_SetError(0x1d);
            }
            iVar6 = SelfTest_CheckDischargeCurrent(7);
            if (iVar6 != 0) {
              SelfTest_SetError(0x1f);
            }
            iVar6 = SelfTest_AllPassed();
            if (iVar6 == 0) {
              uVar9 = 0;
              do {
                SelfTest_frag_000099ac(uVar9 & 0xff);
                uVar9 = uVar9 + 1;
              } while (uVar9 < 8);
              do {
                iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
                if (iVar6 != 0) {
                  *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0x960;
                  PowerHw_SetChargePwm(uVar8 & 0xff,0x960);
                }
                uVar8 = uVar8 + 1;
              } while (uVar8 < 8);
              unaff_r7 = 200;
              uVar4 = 0x15;
              goto LAB_0000a10e;
            }
            goto LAB_0000a06e;
          }
          if (*(char *)(DAT_00009e80 + 2) == '\x15') {
            do {
              iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
              if (iVar6 != 0) {
                *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0x12c0;
                PowerHw_SetChargePwm(uVar8 & 0xff,0x12c0);
              }
              uVar8 = uVar8 + 1;
            } while (uVar8 < 8);
            unaff_r7 = 0x14;
            uVar4 = 0x14;
            goto LAB_0000a10e;
          }
          if (*(char *)(DAT_00009e80 + 2) == '\x14') {
            SelfTest_frag_000099ac(1);
            SelfTest_frag_000099ac(3);
            SelfTest_frag_000099ac(5);
            SelfTest_frag_000099ac(7);
            do {
              iVar7 = SelfTest_ChannelFailed(uVar8 & 0xff);
              if (iVar7 != 0) {
                SelfTest_frag_000099a4(uVar8 & 0xff);
              }
              uVar8 = uVar8 + 2;
            } while (uVar8 < 8);
            unaff_r7 = 300;
            uVar4 = 0x16;
            goto LAB_0000a10e;
          }
          if (*(char *)(DAT_00009e80 + 2) != '\x16') goto LAB_0000a1ea;
          iVar6 = SelfTest_CheckDischargeCurrent(0);
          if (iVar6 != 0) {
            SelfTest_SetError(0x18);
          }
          iVar6 = SelfTest_CheckDischargeCurrent(2);
          if (iVar6 != 0) {
            SelfTest_SetError(0x1a);
          }
          iVar6 = SelfTest_CheckDischargeCurrent(4);
          if (iVar6 != 0) {
            SelfTest_SetError(0x1c);
          }
          iVar6 = SelfTest_CheckDischargeCurrent(6);
          if (iVar6 != 0) {
            SelfTest_SetError(0x1e);
          }
          if (*(char *)(iVar7 + 6) != '\0') {
            *(undefined1 *)(iVar7 + 6) = 0;
            cVar10 = '\0';
            if ((uint)local_1c + DAT_0000a1ec < 0x191) {
              local_20 = 0;
              do {
                iVar6 = SelfTest_TempInRange((int)*(char *)(DAT_0000a1f0 + local_20));
                if (iVar6 != 0) {
                  cVar10 = (char)local_20 + '\x03';
                  break;
                }
                local_20 = local_20 + 1;
              } while (local_20 < 5);
            }
            else {
              cVar10 = '\x02';
            }
            SelfTest_SetError((int)cVar10);
          }
          Safety_AllOff();
          uVar9 = 0;
          do {
            iVar5 = SelfTest_ChannelFailed(uVar8 & 0xff);
            iVar6 = DAT_0000a1f4;
            if (iVar5 == 0) {
              uVar9 = 1 << (uVar8 & 0xff) | uVar9;
            }
            uVar8 = uVar8 + 1;
          } while (uVar8 < 8);
          *(char *)(DAT_0000a1f4 + 1) = (char)uVar9;
          *(short *)(iVar6 + 0x28) = (short)DAT_0000a1f8;
          uVar3 = Settings_Checksum();
          *(undefined2 *)(iVar6 + 0x2a) = uVar3;
          Settings_frag_00006638();
          *(undefined1 *)(iVar7 + 3) = *(undefined1 *)(iVar7 + 8);
          if (*(char *)(iVar7 + 3) == '\0') {
            *(undefined1 *)(iVar7 + 2) = 1;
            Led_ShowSystemState(7);
            return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
          }
          uVar2 = 0x18;
          goto LAB_0000a1e8;
        }
        iVar6 = SelfTest_CheckChargeCurrent(1);
        if (iVar6 != 0) {
          SelfTest_SetError(0x11);
        }
        iVar6 = SelfTest_CheckChargeCurrent(3);
        if (iVar6 != 0) {
          SelfTest_SetError(0x13);
        }
        iVar6 = SelfTest_CheckChargeCurrent(5);
        if (iVar6 != 0) {
          SelfTest_SetError(0x15);
        }
        iVar6 = SelfTest_CheckChargeCurrent(7);
        if (iVar6 != 0) {
          SelfTest_SetError(0x17);
        }
        iVar6 = SelfTest_AllPassed();
        bVar11 = iVar6 == 0;
      }
      if (!bVar11) goto LAB_0000a06e;
      do {
        iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff);
        if (iVar6 != 0) {
          *(undefined2 *)(iVar7 + uVar8 * 2 + 0x1c) = 0x960;
          PowerHw_SetChargePwm(uVar8 & 0xff,0x960);
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < 8);
      unaff_r7 = 200;
      uVar4 = 0x12;
      goto LAB_0000a10e;
    }
    do {
      iVar6 = iVar7 + uVar8 * 2;
      uVar1 = *(ushort *)(iVar6 + 0xc);
      *(ushort *)(iVar6 + 0x3c) = uVar1;
      if ((DAT_00009e98 <= (int)((uint)local_1c - (uint)uVar1)) &&
         (iVar6 = SelfTest_ChannelFailed(uVar8 & 0xff), iVar6 != 0)) {
        SelfTest_SetError((int)(char)((char)uVar8 + ' '));
        SelfTest_frag_00009c4a(uVar8 & 0xff);
      }
      uVar8 = uVar8 + 1;
    } while (uVar8 < 8);
    iVar7 = SelfTest_AllPassed();
    bVar11 = iVar7 == 0;
  }
  if (!bVar11) {
LAB_0000a06e:
    SelfTest_Process_frag_00009c52();
    return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
  }
  SelfTest_DischargePwmOn();
  SelfTest_DischargePwmOn(2);
  SelfTest_DischargePwmOn(4);
  SelfTest_DischargePwmOn(6);
  do {
    iVar7 = SelfTest_ChannelFailed(uVar9 & 0xff);
    if (iVar7 == 0) {
      SelfTest_DischargePwmOn(uVar9 & 0xff);
    }
    else {
      SelfTest_ChargePwmMid(uVar9 & 0xff);
    }
    uVar9 = uVar9 + 2;
  } while (uVar9 < 8);
  uVar4 = 0xf;
LAB_0000a10e:
  SelfTest_Goto(uVar4,unaff_r7);
  return CONCAT26(uStack_1a,CONCAT24(local_1c,local_20));
}

