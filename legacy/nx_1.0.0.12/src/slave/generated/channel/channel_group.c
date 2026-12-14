/*
 * generated/channel/channel_group.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x080066c0 .. 0x08006c34
 */
#include "ghidra_types.h"

// ===== 080066c0 App_InitChannels

/* 8 power stages, 8 channel objects into the group */

void App_InitChannels(void)

{
  int iVar1;
  undefined4 in_r3;
  int iVar2;
  
  iVar1 = DAT_08006be4;
  PowerStage_Off(DAT_08006be4);
  PowerStage_Off(iVar1 + 0x20);
  PowerStage_Off(iVar1 + 0x40);
  PowerStage_Off(iVar1 + 0x60);
  PowerStage_Off(iVar1 + 0x80);
  PowerStage_Off(iVar1 + 0xa0);
  PowerStage_Off(iVar1 + 0xc0);
  PowerStage_Off(iVar1 + 0xe0);
  iVar2 = iVar1 + 0x880;
  ChannelGroup_Add(iVar2,iVar1 + 0x1c0);
  ChannelGroup_Add(iVar2,iVar1 + 0x298);
  ChannelGroup_Add(iVar2,iVar1 + 0x370);
  ChannelGroup_Add(iVar2,iVar1 + 0x448);
  ChannelGroup_Add(iVar2,iVar1 + 0x520);
  ChannelGroup_Add(iVar2,iVar1 + 0x5f8);
  ChannelGroup_Add(iVar2,iVar1 + 0x6d0);
  ChannelGroup_Add(iVar2,iVar1 + 0x7a8,in_r3);
  return;
}

// ===== 0800676c PowerStage_UpdateAll

void PowerStage_UpdateAll(void)

{
  int iVar1;
  
  iVar1 = DAT_08006be4;
  PowerStage_Update(DAT_08006be4);
  PowerStage_Update(iVar1 + 0x20);
  PowerStage_Update(iVar1 + 0x40);
  PowerStage_Update(iVar1 + 0x60);
  PowerStage_Update(iVar1 + 0x80);
  PowerStage_Update(iVar1 + 0xa0);
  PowerStage_Update(iVar1 + 0xc0);
  PowerStage_Update(iVar1 + 0xe0);
  return;
}

// ===== 080067b4 Channel_FillStatus

/* status record for host reply 0xD5 */

undefined4 Channel_FillStatus(undefined1 *param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  char cVar4;
  
  if (7 < param_2) {
    return 0;
  }
  iVar1 = ChannelGroup_Get(DAT_08006be8,param_2 & 0xff);
  iVar2 = Channel_GetMeter();
  cVar4 = *(char *)(iVar2 + 9);
  if (cVar4 == '\0') {
    cVar4 = *(char *)(iVar1 + 200);
  }
  *param_1 = (char)param_2;
  param_1[1] = *(char *)(iVar2 + 8);
  param_1[2] = cVar4;
  param_1[3] = *(undefined1 *)(iVar2 + 10);
  param_1[4] = *(undefined1 *)(iVar2 + 0x35);
  param_1[5] = *(undefined1 *)(iVar2 + 0x36);
  if (*(char *)(iVar2 + 8) == '\x04') {
    param_1[6] = *(undefined1 *)(iVar1 + 0x60);
  }
  else {
    param_1[6] = *(undefined1 *)(iVar2 + 0x34);
  }
  param_1[7] = (char)*(undefined4 *)(iVar2 + 0xc);
  param_1[8] = (char)((uint)*(undefined4 *)(iVar2 + 0xc) >> 8);
  param_1[9] = (char)*(undefined4 *)(iVar2 + 0x18);
  param_1[10] = (char)((uint)*(undefined4 *)(iVar2 + 0x18) >> 8);
  param_1[0xb] = (char)*(undefined4 *)(iVar2 + 0x18);
  param_1[0xc] = (char)((uint)*(undefined4 *)(iVar2 + 0x18) >> 8);
  uVar3 = *(uint *)(iVar2 + 0x24) / 1000;
  param_1[0xd] = (char)uVar3;
  param_1[0xe] = (char)(uVar3 >> 8);
  param_1[0xf] = (char)*(undefined4 *)(iVar2 + 0x20);
  param_1[0x10] = (char)((uint)*(undefined4 *)(iVar2 + 0x20) >> 8);
  param_1[0x11] = (char)*(undefined4 *)(iVar1 + 0x90);
  param_1[0x12] = (char)((uint)*(undefined4 *)(iVar1 + 0x90) >> 8);
  param_1[0x13] = (char)*(undefined4 *)(iVar1 + 0x98);
  param_1[0x14] = (char)((uint)*(undefined4 *)(iVar1 + 0x98) >> 8);
  param_1[0x15] = (char)*(undefined4 *)(iVar2 + 0x2c);
  param_1[0x16] = (char)((uint)*(undefined4 *)(iVar2 + 0x2c) >> 8);
  param_1[0x17] = (char)*(undefined4 *)(iVar2 + 0x28);
  param_1[0x18] = (char)((uint)*(undefined4 *)(iVar2 + 0x28) >> 8);
  param_1[0x19] = (char)((uint)*(undefined4 *)(iVar2 + 0x28) >> 0x10);
  param_1[0x1a] = (char)((uint)*(undefined4 *)(iVar2 + 0x28) >> 0x18);
  uVar3 = *(uint *)(iVar2 + 0x30) / 1000;
  param_1[0x1b] = (char)uVar3;
  param_1[0x1c] = (char)(uVar3 >> 8);
  param_1[0x1d] = (char)(uVar3 >> 0x10);
  param_1[0x1e] = 0;
  param_1[0x1f] = *(undefined1 *)(DAT_08006bec + 1);
  return 0x20;
}

// ===== 0800689e ChannelGroup_Init

void ChannelGroup_Init(int param_1)

{
  undefined1 *puVar1;
  uint uVar2;
  
  *(byte *)(param_1 + 0x48) = 0;
  *(undefined2 *)(param_1 + 0x4a) = 0;
  *(undefined2 *)(param_1 + 0x4e) = 30000;
  *(undefined1 *)(param_1 + 0x4c) = 0;
  *(undefined2 *)(param_1 + 0x50) = 0;
  for (uVar2 = 0; puVar1 = DAT_08006bf0, (uVar2 & 0xff) < (uint)*(byte *)(param_1 + 0x48);
      uVar2 = (uVar2 & 0xff) + 1) {
    *(undefined1 *)(param_1 + (uVar2 & 0xff) + 0x40) = 7;
  }
  *(undefined1 *)(param_1 + 0x58) = *DAT_08006bf0;
  *(undefined1 *)(param_1 + 0x59) = puVar1[1];
  *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(puVar1 + 4);
  *(undefined2 *)(param_1 + 0x5a) = *(undefined2 *)(puVar1 + 2);
  return;
}

// ===== 080068e4 ChannelGroup_Add

undefined4 ChannelGroup_Add(int param_1,undefined4 param_2)

{
  if (*(byte *)(param_1 + 0x48) < 8) {
    *(undefined4 *)(param_1 + (uint)*(byte *)(param_1 + 0x48) * 4) = param_2;
    *(char *)(param_1 + 0x48) = *(char *)(param_1 + 0x48) + '\x01';
    return 1;
  }
  return 0;
}

// ===== 08006902 ChannelGroup_Get

undefined4 ChannelGroup_Get(int param_1,uint param_2)

{
  if (param_2 < *(byte *)(param_1 + 0x48)) {
    return *(undefined4 *)(param_1 + param_2 * 4);
  }
  return 0;
}

// ===== 08006916 ChannelGroup_UpdateIndicators

/* per-channel state summary for LEDs */

undefined8 ChannelGroup_UpdateIndicators(int param_1)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  uint uVar6;
  undefined8 local_20;
  
  uVar4 = 0;
  for (uVar6 = 0; pbVar5 = (byte *)(param_1 + 0x48), uVar6 < *pbVar5; uVar6 = uVar6 + 1 & 0xff) {
    iVar3 = Channel_GetMeter(*(undefined4 *)(param_1 + uVar6 * 4));
    cVar1 = *(char *)(iVar3 + 8);
    Channel_GetMeter(*(undefined4 *)(param_1 + uVar6 * 4));
    Channel_GetMeter(*(undefined4 *)(param_1 + uVar6 * 4));
    Channel_GetFlags(*(undefined4 *)(param_1 + uVar6 * 4));
    if (cVar1 < '\x03') {
      if (((uint)*(byte *)(DAT_08006bec + 1) & 1 << uVar6) == 0) {
        *(undefined1 *)((int)&local_20 + uVar6) = 8;
        uVar4 = uVar4 + 1 & 0xff;
      }
      else {
        *(undefined1 *)((int)&local_20 + uVar6) = 3;
      }
    }
    else if ((((cVar1 == '\x04') || (cVar1 == '\x06')) || (cVar1 == '\b')) ||
            (((cVar1 == '\n' || (cVar1 == '\f')) || ((cVar1 == '\x0e' || (cVar1 == '\x10')))))) {
      *(undefined1 *)((int)&local_20 + uVar6) = 10;
    }
    else {
      *(undefined1 *)((int)&local_20 + uVar6) = 9;
    }
  }
  bVar2 = false;
  for (uVar6 = 0; uVar6 < *pbVar5; uVar6 = uVar6 + 1 & 0xff) {
    if (*(char *)((int)&local_20 + uVar6) != *(char *)(param_1 + uVar6 + 0x40)) {
      bVar2 = true;
    }
    *(char *)(param_1 + uVar6 + 0x40) = *(char *)((int)&local_20 + uVar6);
  }
  if (uVar4 == *pbVar5) {
    if (*(char *)(param_1 + 0x4c) == '\0') {
      *(undefined1 *)(param_1 + 0x4c) = 1;
      *DAT_08006bf4 = 7;
      Led_ShowSystemState();
      return local_20;
    }
  }
  else if (bVar2) {
    *(undefined1 *)(param_1 + 0x4c) = 0;
    for (uVar4 = 0; (uVar4 & 0xff) < (uint)*pbVar5; uVar4 = uVar4 + 1) {
      uVar4 = uVar4 & 0xff;
      Led_ShowChannelState(uVar4,(int)*(char *)(param_1 + uVar4 + 0x40));
    }
  }
  return local_20;
}

// ===== 08006a08 ChannelGroup_Process100ms

/* apply host mode/budget, share power between channels */

void ChannelGroup_Process100ms(int param_1,undefined4 param_2)

{
  char *pcVar1;
  undefined2 uVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int local_30;
  uint local_2c;
  
  pcVar1 = DAT_08006bf0;
  uVar8 = 0;
  local_2c = 0;
  uVar9 = 0;
  pbVar4 = (byte *)(param_1 + 0x48);
  if ((*(char *)(param_1 + 0x58) == *DAT_08006bf0) && (*(char *)(param_1 + 0x59) == DAT_08006bf0[1])
     ) {
    if (*(short *)(param_1 + 0x5c) != *(short *)(DAT_08006bf0 + 4)) {
      for (uVar6 = 0; (uVar6 & 0xff) < (uint)*pbVar4; uVar6 = (uVar6 & 0xff) + 1) {
        Channel_SetCurrentLimit
                  (*(undefined4 *)(param_1 + (uVar6 & 0xff) * 4),*(undefined2 *)(pcVar1 + 4));
      }
    }
  }
  else {
    for (uVar6 = 0; (uVar6 & 0xff) < (uint)*pbVar4; uVar6 = (uVar6 & 0xff) + 1) {
      Channel_Abort(*(undefined4 *)(param_1 + (uVar6 & 0xff) * 4));
    }
  }
  *(char *)(param_1 + 0x58) = *pcVar1;
  *(char *)(param_1 + 0x59) = pcVar1[1];
  *(undefined2 *)(param_1 + 0x5c) = *(undefined2 *)(pcVar1 + 4);
  uVar2 = *(undefined2 *)(pcVar1 + 2);
  *(undefined2 *)(param_1 + 0x5a) = uVar2;
  *(undefined2 *)(param_1 + 0x4e) = uVar2;
  iVar5 = 0;
  uVar7 = 0;
  uVar6 = 0;
  for (uVar10 = 0; (uVar10 & 0xff) < (uint)*pbVar4; uVar10 = (uVar10 & 0xff) + 1) {
    Channel_ReadMeasurements(*(undefined4 *)(param_1 + (uVar10 & 0xff) * 4));
  }
  for (uVar10 = 0; uVar10 < *pbVar4; uVar10 = uVar10 + 1 & 0xff) {
    Channel_Process(*(undefined4 *)(param_1 + uVar10 * 4),param_2);
    local_30 = param_1 + uVar10 * 2;
    uVar2 = Channel_InputPowerFromOutput(*(undefined4 *)(param_1 + uVar10 * 4));
    *(undefined2 *)(local_30 + 0x20) = uVar2;
    uVar2 = Channel_InputPowerEstimate(*(undefined4 *)(param_1 + uVar10 * 4));
    *(undefined2 *)(local_30 + 0x30) = uVar2;
    uVar6 = *(ushort *)(local_30 + 0x30) + uVar6;
    iVar3 = (int)*(short *)(local_30 + 0x20);
    if (iVar3 < 1) {
      if (iVar3 < 0) {
        uVar7 = uVar7 - iVar3;
        local_2c = local_2c + 1 & 0xff;
      }
    }
    else {
      iVar5 = iVar3 + iVar5;
    }
    if (*(ushort *)(local_30 + 0x30) != 0) {
      uVar8 = uVar8 + 1 & 0xff;
    }
    iVar3 = ChannelGroup_Get(param_1,uVar10);
    iVar3 = PowerStage_BatteryState(*(undefined4 *)(iVar3 + 0x44));
    if (iVar3 != 4) {
      uVar9 = 1 << uVar10 & 0xffU | uVar9;
    }
  }
  *(char *)(param_1 + 0x56) = (char)uVar9;
  *(short *)(param_1 + 0x52) = (short)iVar5;
  *(short *)(param_1 + 0x54) = (short)uVar7;
  uVar9 = (uint)*(ushort *)(param_1 + 0x4e);
  uVar10 = (uint)*(ushort *)(param_1 + 0x50);
  if ((uVar10 != 0) && (uVar10 < uVar9)) {
    uVar9 = uVar10;
  }
  if (uVar6 < uVar9 - 300) {
    for (uVar8 = 0; uVar8 < *pbVar4; uVar8 = uVar8 + 1 & 0xff) {
      if (*(short *)(param_1 + uVar8 * 2 + 0x30) != 0) {
        Channel_SetPowerBudget(*(undefined4 *)(param_1 + uVar8 * 4));
      }
    }
  }
  else {
    if (uVar8 == 0) {
      uVar8 = 1;
    }
    for (uVar6 = 0; uVar6 < *pbVar4; uVar6 = uVar6 + 1 & 0xff) {
      if (*(short *)(param_1 + uVar6 * 2 + 0x30) != 0) {
        Channel_SetPowerBudget(*(undefined4 *)(param_1 + uVar6 * 4),(uVar9 - 300) / uVar8);
      }
    }
  }
  if (12000 < uVar7) {
    for (uVar8 = 0; uVar8 < *pbVar4; uVar8 = uVar8 + 1 & 0xff) {
      if (*(short *)(param_1 + uVar8 * 2 + 0x20) < 0) {
        Channel_SetTargetPower(*(undefined4 *)(param_1 + uVar8 * 4),uVar7 / local_2c);
      }
    }
  }
  ChannelGroup_UpdateIndicators(param_1,local_30,local_2c,param_2);
  return;
}

// ===== 08006bf8 ChannelGroup_ResetPower

void ChannelGroup_ResetPower(int param_1)

{
  uint uVar1;
  
  *(short *)(param_1 + 0x50) = (short)(((*(ushort *)(param_1 + 0x52) + 300) * 0x5f) / 100);
  for (uVar1 = 0; uVar1 < *(byte *)(param_1 + 0x48); uVar1 = uVar1 + 1 & 0xff) {
    *(undefined1 *)(param_1 + uVar1 + 0x40) = 7;
    Channel_SetPowerBudget(*(undefined4 *)(param_1 + uVar1 * 4),0);
  }
  return;
}

