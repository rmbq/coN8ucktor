/*
 * app/charger_jobs.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0001581c Charger_NoneRunning

/* fuzzy 0.90 from 0x0800ce8a */

undefined4 Charger_NoneRunning(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = 0;
  while( true ) {
    if ((ushort)((ushort)*(byte *)(DAT_00015adc + 0x16) << 3) <= uVar2) {
      return 1;
    }
    cVar1 = *(char *)(DAT_0001612c + (short)uVar2 * 0x28 + 0x231);
    if (((cVar1 != '\x04' && cVar1 != '\x06') &&
        ((cVar1 != '\f' && cVar1 != '\x0e') && cVar1 != '\x10')) &&
       (((cVar1 == '\x03' || cVar1 == '\x05') || cVar1 == '\v' || (cVar1 == '\r' || cVar1 == '\x0f')
        ))) break;
    uVar2 = uVar2 + 1 & 0xff;
  }
  return 0;
}

// ===== 00017c76 Job_IsSingleMode

/* fuzzy 0.84 from 0x0800fa1e */

bool Job_IsSingleMode(void)

{
  return *(char *)(DAT_0001843c + 0x74) == '\x01';
}

// ===== 00017c86 Job_UpdateChannelState

/* fuzzy 0.91 from 0x0800fa32 */

longlong Job_UpdateChannelState(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  char cVar4;
  
  cVar4 = *param_2;
  bVar1 = *(byte *)((short)param_1 * 0x24 + DAT_0001831c + 0xe8);
  if (bVar1 == 0) {
    if (cVar4 != '\0') {
      if (cVar4 == '\x03') {
        *DAT_000183d4 = 0;
      }
      cVar4 = '\0';
LAB_00017cce:
      uVar3 = 4;
      goto LAB_00017cd0;
    }
  }
  else {
    if (bVar1 == 2) {
      if (cVar4 == '\a') goto LAB_00017d44;
      cVar4 = '\a';
      uVar3 = 6;
LAB_00017cd0:
      Buzzer_PlayMelody(uVar3);
      goto LAB_00017d44;
    }
    if (bVar1 < 2) {
      if (cVar4 == '\0') {
        cVar4 = '\x02';
        goto LAB_00017cce;
      }
      if ('\x06' < cVar4) goto LAB_00017d3c;
    }
    iVar2 = *(int *)(DAT_0001831c + param_1 * 4 + 200);
    if (iVar2 == 0) {
      if (((bVar1 == 3) || (bVar1 == 5 || bVar1 == 7)) || (bVar1 == 9 || bVar1 == 0xb)) {
        cVar4 = '\x06';
        goto LAB_00017d44;
      }
      if (cVar4 == '\x06') {
        cVar4 = '\x04';
        uVar3 = 8;
LAB_00017d34:
        Buzzer_PlayMelody(uVar3);
      }
    }
    else if (iVar2 << 0x1e < 0) {
      cVar4 = '\a';
    }
    else if (iVar2 << 0x1d < 0) {
      cVar4 = '\b';
    }
    else if (iVar2 << 0x1c < 0) {
      cVar4 = '\n';
    }
    else if (iVar2 << 0x1b < 0) {
      cVar4 = '\t';
    }
    else if (cVar4 == '\0') {
      uVar3 = 4;
      goto LAB_00017d34;
    }
    if ('\x02' < (char)bVar1) goto LAB_00017d44;
  }
LAB_00017d3c:
  if (cVar4 == '\x05' || cVar4 == '\x06') {
    cVar4 = '\x01';
  }
LAB_00017d44:
  iVar2 = DAT_0001843c;
  if (cVar4 == *param_2) {
    return (ulonglong)param_4 << 0x20;
  }
  *param_2 = cVar4;
  *(undefined1 *)(iVar2 + param_1 + 100) = 6;
  *(undefined1 *)(iVar2 + param_1 + 0x6c) = 8;
  return CONCAT44(param_4,1);
}

// ===== 00017de0 Job_ModeGroup

/* exact 1.00 from 0x0800fbd4 */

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

// ===== 00017e02 Job_CurrentGroup

/* exact 1.00 from 0x0800fbf6 */

void Job_CurrentGroup(void)

{
  Job_ModeGroup((int)*(char *)(DAT_0001843c + 0x19));
  return;
}

// ===== 00017e0c Job_AnyChannelPresent

/* gapfill 0.56 from 0x0800fc00 */

undefined4 Job_AnyChannelPresent(void)

{
  char cVar1;
  char *pcVar2;
  bool bVar3;
  
  cVar1 = *DAT_00018444;
  bVar3 = cVar1 == '\0';
  if (bVar3) {
    cVar1 = DAT_00018444[0x24];
  }
  if (!bVar3 || cVar1 != '\0') {
    pcVar2 = DAT_00018444;
    if (DAT_00018444[1] == '\0') {
      pcVar2 = (char *)(int)DAT_00018444[0x25];
    }
    if (DAT_00018444[1] != '\0' || pcVar2 != (char *)0x0) {
      return 1;
    }
  }
  return 0;
}

// ===== 00017e38 Job_FirstBusyChannel

int Job_FirstBusyChannel(int param_1)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_r2;
  int extraout_r2_00;
  int extraout_r2_01;
  int extraout_r2_02;
  int iVar5;
  int extraout_r3;
  int extraout_r3_00;
  int extraout_r3_01;
  int extraout_r3_02;
  ulonglong uVar6;
  longlong lVar7;
  undefined8 uVar8;
  
  if (*(char *)(param_1 + 0x19) == '\0') {
    uVar2 = 0;
    do {
      uVar6 = nop_00018014(uVar2);
      if (0x1ffffffff < uVar6) {
        if ((char)uVar6 != 8) {
          *(undefined1 *)(param_1 + 0x19) = *(undefined1 *)(param_1 + (char)uVar6 + 0x5c);
          goto LAB_00017e6e;
        }
        break;
      }
      uVar2 = (int)uVar6 + 1;
    } while (uVar2 < 8);
  }
  else {
    Job_ModeGroup();
LAB_00017e6e:
    lVar7 = nop_00018014();
    uVar3 = (undefined4)lVar7;
    if (lVar7 < 0x700000000) {
      uVar2 = 0;
      do {
        uVar8 = nop_00017efe(uVar3,uVar2);
        uVar3 = (undefined4)uVar8;
        iVar5 = extraout_r2;
        if (6 < extraout_r3) goto LAB_00017ebe;
        uVar2 = (int)((ulonglong)uVar8 >> 0x20) + 1;
      } while (uVar2 < 8);
      uVar8 = nop_00018014();
      iVar4 = (int)uVar8;
      if ((int)((ulonglong)uVar8 >> 0x20) != 3) {
        uVar2 = 0;
        do {
          uVar8 = nop_00017efe(iVar4,uVar2);
          iVar4 = (int)uVar8;
          iVar5 = extraout_r2_00;
          if (extraout_r3_00 == 3) goto LAB_00017ebe;
          uVar2 = (int)((ulonglong)uVar8 >> 0x20) + 1;
        } while (uVar2 < 8);
        uVar2 = 0;
        do {
          uVar8 = nop_00017efe(iVar4,uVar2);
          iVar4 = (int)uVar8;
          iVar5 = extraout_r2_01;
          if (extraout_r3_01 == 2) goto LAB_00017ebe;
          uVar2 = (int)((ulonglong)uVar8 >> 0x20) + 1;
        } while (uVar2 < 8);
        uVar2 = 0;
        do {
          uVar8 = nop_00017efe(iVar4,uVar2);
          iVar4 = (int)uVar8;
          if (extraout_r3_02 == 4) {
            *(undefined1 *)(extraout_r2_02 + 0x54) = 5;
            iVar5 = extraout_r2_02;
LAB_00017ebe:
            return (int)*(char *)(iVar5 + 0x5c);
          }
          uVar2 = (int)((ulonglong)uVar8 >> 0x20) + 1;
        } while (uVar2 < 8);
        cVar1 = *(char *)(iVar4 + param_1 + 0x54);
        if (cVar1 != '\x06' && cVar1 != '\x05') {
          uVar2 = 0;
          do {
            cVar1 = *(char *)(param_1 + uVar2 + 0x54);
            if (cVar1 == '\x06' || cVar1 == '\x05') {
              return (int)*(char *)(param_1 + uVar2 + 0x5c);
            }
            uVar2 = uVar2 + 1;
          } while (uVar2 < 8);
          return 0;
        }
      }
    }
  }
  return (int)*(char *)(param_1 + 0x19);
}

// ===== 00017efe nop_00017efe

/* compiler fragment; callers: Job_FirstBusyChannel */

void nop_00017efe(void)

{
  return;
}

// ===== 0001801c Job_StartAll

/* gapfill 0.63 from 0x0800fe9a */

void Job_StartAll(void)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  uint uVar3;
  
  Channels_SnapshotForUi();
  puVar1 = DAT_0001843c;
  *DAT_0001843c = 1;
  uVar3 = 0;
  puVar1[3] = 0;
  puVar1[1] = 0;
  *(undefined4 *)(puVar1 + 8) = 0;
  uVar2 = Job_AnyChannelPresent();
  puVar1[0x74] = uVar2;
  do {
    Job_StartAll_frag_00018062();
    Job_ModeFromSelection();
    uVar3 = uVar3 + 1;
  } while (uVar3 < 8);
  uVar2 = Job_StartAll_frag_0001806a();
  puVar1[0x19] = uVar2;
  Backlight_IdleTimeout(puVar1);
  return;
}

// ===== 0001805a Job_ModeFromSelection

undefined4 Job_ModeFromSelection(void)

{
  int iVar1;
  char *pcVar2;
  char cVar3;
  char unaff_r5;
  int unaff_r6;
  
  pcVar2 = (char *)(unaff_r6 + 0x5c);
  cVar3 = *pcVar2;
  iVar1 = Job_IsSingleMode();
  if (iVar1 == 0) {
    if (unaff_r5 == '\0') {
      if (*DAT_00018440 == '\0') {
        cVar3 = '\x05';
      }
      else {
        cVar3 = '\x01';
      }
      goto LAB_00017dcc;
    }
    if (unaff_r5 == '\x01') {
      if (*DAT_00018440 != '\0') {
        cVar3 = '\x02';
        goto LAB_00017dcc;
      }
    }
    else {
      if (unaff_r5 != '\x02') {
        if (unaff_r5 == '\x03') {
          if (DAT_00018440[0x6c] == '\0') {
            cVar3 = '\x06';
          }
          else {
            cVar3 = '\x04';
          }
        }
        goto LAB_00017dcc;
      }
      if (DAT_00018440[0x6c] != '\0') {
        cVar3 = '\x03';
        goto LAB_00017dcc;
      }
    }
  }
  else if (unaff_r5 != '\0' && unaff_r5 != '\x03') {
    if (unaff_r5 == '\x01') {
      cVar3 = '\b';
    }
    else if (unaff_r5 == '\x02') {
      cVar3 = '\a';
    }
    goto LAB_00017dcc;
  }
  cVar3 = '\0';
LAB_00017dcc:
  if (cVar3 == *pcVar2) {
    return 0;
  }
  *pcVar2 = cVar3;
  return 1;
}

// ===== 00018062 Job_StartAll_frag_00018062

/* compiler fragment; callers: Job_StartAll */

void Job_StartAll_frag_00018062(void)

{
  char unaff_r5;
  int unaff_r6;
  
  Job_UpdateChannelState((int)unaff_r5,unaff_r6 + 0x54);
  return;
}

// ===== 0001806a Job_StartAll_frag_0001806a

/* compiler fragment; callers: Job_StartAll */

void Job_StartAll_frag_0001806a(void)

{
  int unaff_r4;
  
  *(undefined1 *)(unaff_r4 + 0x19) = 0;
  Job_FirstBusyChannel();
  return;
}

// ===== 00018336 Job_DispatchStarts

/* gapfill 0.72 from 0x0801021e */

undefined4 Job_DispatchStarts(void)

{
  uint *puVar1;
  char *pcVar2;
  char *pcVar3;
  uint *puVar4;
  undefined1 *puVar5;
  uint *puVar6;
  uint *puVar7;
  char cVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  undefined4 in_r3;
  uint uVar12;
  bool bVar13;
  undefined8 uVar14;
  
  puVar7 = DAT_00018d30;
  puVar6 = DAT_00018d2c;
  puVar5 = DAT_00018d28;
  puVar4 = DAT_00018d24;
  pcVar3 = DAT_00018d20;
  pcVar2 = DAT_00018d1c;
  puVar1 = DAT_00018cf4;
  uVar12 = 0;
  do {
    iVar9 = Boot_frag_00018a44();
    if ((uint)(iVar9 << 3) <= uVar12) {
      return in_r3;
    }
    if (((int)((*DAT_00018d34 >> uVar12) << 0x1f) < 0) && ((int)((*puVar7 >> uVar12) << 0x1f) < 0))
    {
      uVar10 = 1 << uVar12;
      *puVar7 = uVar10;
      *puVar1 = uVar10;
      if (*puVar6 == 1 && uVar10 == 1) {
        *puVar5 = (char)uVar10;
      }
      uVar14 = Ui_CountActiveChannels();
      bVar13 = (int)uVar14 == 1;
      if (bVar13) {
        uVar14 = CONCAT44(*puVar1,*puVar6);
      }
      if (!bVar13 || (int)uVar14 != (int)((ulonglong)uVar14 >> 0x20)) {
        uVar11 = *puVar1;
        uVar10 = *puVar6;
        if (uVar10 == uVar11) goto LAB_00018366;
        cVar8 = *pcVar3;
        *puVar4 = uVar10;
        *puVar6 = uVar11;
        *pcVar2 = cVar8;
        if (uVar10 < uVar11) {
          cVar8 = Ui_ChannelToRow();
        }
        else {
          cVar8 = Ui_RowToChannel((int)cVar8);
        }
        *pcVar3 = cVar8;
      }
      *puVar5 = 1;
    }
LAB_00018366:
    uVar12 = uVar12 + 1 & 0xff;
  } while( true );
}

// ===== 000183d8 Job_UpdateRunFlags

void Job_UpdateRunFlags(void)

{
  int iVar1;
  undefined1 *puVar2;
  
  iVar1 = *DAT_00018d34;
  if (*DAT_00018d38 == 0) {
    if (iVar1 == 0) {
      return;
    }
    *DAT_00018d38 = iVar1;
    puVar2 = DAT_00018d3c;
  }
  else {
    if (iVar1 != 0) {
      return;
    }
    *DAT_00018d38 = 0;
    puVar2 = DAT_00018ab0;
  }
  *puVar2 = 1;
  return;
}

// ===== 00018400 Job_ResetAllChannels

/* fuzzy 0.84 from 0x08010300 */

void Job_ResetAllChannels(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = DAT_00018d40;
  iVar2 = DAT_00018ac0;
  iVar1 = DAT_00018abc;
  iVar4 = 0;
  do {
    *(undefined2 *)(iVar1 + iVar4 * 2) = 500;
    *(undefined2 *)(iVar3 + iVar4 * 2) = 0;
    *(undefined2 *)(iVar2 + iVar4 * 2) = 0;
    iVar5 = DAT_00018d44 + iVar4 * 2;
    iVar4 = iVar4 + 1;
    *(undefined2 *)(iVar5 + 4) = 0xffff;
    *(undefined2 *)(iVar5 + 0x34) = 0;
  } while (iVar4 < 0x18);
  return;
}

// ===== 0001a778 Charger_SetHold

/* fuzzy 0.92 from 0x08012a5e */

void Charger_SetHold(void)

{
  undefined1 unaff_r4;
  
  Charger_frag_0001a7fa();
  *DAT_0001b034 = unaff_r4;
  vPortExitCritical();
  return;
}

// ===== 0001a78c Charger_ModeToSlaveMode

/* exact 1.00 from 0x08012a74 */

undefined4 Charger_ModeToSlaveMode(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return 0;
  default:
    return 9;
  case 2:
    return 8;
  case 3:
    return 7;
  case 4:
    return 2;
  case 5:
    return 5;
  case 6:
    return 3;
  case 7:
    return 1;
  }
}

// ===== 0001a7bc Charger_GetStatus

void Charger_GetStatus(void)

{
  int iVar1;
  undefined1 uVar2;
  undefined4 in_r3;
  undefined4 *unaff_r4;
  
  Charger_frag_0001a7fa();
  iVar1 = DAT_0001b030;
  if (*DAT_0001b034 == '\0') {
    if ((*(char *)(DAT_0001b030 + 0x13) == '\0') || (*(char *)(DAT_0001b030 + 0x15) != '\0')) {
      uVar2 = *(undefined1 *)(DAT_0001b030 + 0x15);
    }
    else {
      uVar2 = 4;
    }
  }
  else {
    uVar2 = 5;
  }
  *(undefined1 *)(unaff_r4 + 2) = uVar2;
  uVar2 = Charger_ModeToSlaveMode(*(undefined1 *)(iVar1 + 0x16));
  *(undefined1 *)((int)unaff_r4 + 9) = uVar2;
  *unaff_r4 = *(undefined4 *)(iVar1 + 0x30);
  unaff_r4[1] = (uint)*(ushort *)(iVar1 + 0x1c);
  vPortExitCritical(in_r3);
  return;
}

// ===== 0001a7fa Charger_frag_0001a7fa

/* compiler fragment; callers: Charger_GetStatus,Charger_SetHold,Charger_SetInputPowerLimit */

void Charger_frag_0001a7fa(void)

{
  vPortEnterCritical();
  return;
}

// ===== 0001a800 Charger_SetInputPowerLimit

void Charger_SetInputPowerLimit(void)

{
  undefined *puVar1;
  undefined *puVar2;
  int unaff_r4;
  
  Charger_frag_0001a7fa();
  if (unaff_r4 == 1) {
    puVar1 = *(undefined **)(DAT_0001b030 + 0x30);
    if ((undefined *)0x4650 < puVar1) {
      puVar2 = (undefined *)0x4650;
LAB_0001a84e:
      *(undefined **)(DAT_0001b030 + 0x30) = puVar2;
      goto LAB_0001a784;
    }
    puVar2 = (undefined *)0x9c4;
  }
  else {
    puVar2 = (undefined *)0x2710;
    if (unaff_r4 == 2) {
      puVar1 = *(undefined **)(DAT_0001b030 + 0x30);
      if (&DAT_00008ca0 < puVar1) {
        puVar2 = &DAT_00008ca0;
        goto LAB_0001a84e;
      }
    }
    else {
      if (unaff_r4 != 3) goto LAB_0001a784;
      puVar1 = *(undefined **)(DAT_0001b030 + 0x30);
      if (&DAT_0000bb80 < puVar1) {
        puVar2 = &DAT_0000bb80;
        goto LAB_0001a84e;
      }
    }
  }
  if (puVar1 < puVar2) {
    *(undefined **)(DAT_0001b030 + 0x30) = puVar2;
  }
LAB_0001a784:
  vPortExitCritical();
  return;
}

