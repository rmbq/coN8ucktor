/*
 * app/slave_update.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00019726 SlaveUpdate_ProgressPercent

/* fuzzy 0.90 from 0x080118e0 */

uint SlaveUpdate_ProgressPercent(void)

{
  return (*(int *)(DAT_00019e9c + 0x18) - 0x3a000U) / 0x299 & 0xff;
}

// ===== 0001973c Channels_StoreStatus_frag_0001973c

/* compiler fragment; callers: Channels_StoreStatus */

undefined2 Channels_StoreStatus_frag_0001973c(undefined2 *param_1)

{
  return *param_1;
}

// ===== 00019752 Channels_StoreStatus_frag_00019752

/* compiler fragment; callers: Channels_StoreStatus */

undefined4 Channels_StoreStatus_frag_00019752(undefined4 *param_1)

{
  return *param_1;
}

// ===== 00019772 SlaveUpdate_GetSlaveCount

/* fuzzy 1.00 from 0x0801192e */

undefined1 SlaveUpdate_GetSlaveCount(void)

{
  return *(undefined1 *)(DAT_00019e9c + 0xd);
}

// ===== 0001977a Channels_StoreStatus

/* fuzzy 0.87 from 0x08011936 */

byte * Channels_StoreStatus(byte *param_1,undefined4 param_2,undefined4 param_3,byte *param_4)

{
  byte bVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  byte *pbVar4;
  
  bVar1 = *param_1;
  if (bVar1 < 9) {
    pbVar4 = (byte *)(DAT_00019ea0 +
                     ((uint)bVar1 +
                     ((((uint)*(byte *)(DAT_00019e9c + 0xd) - (uint)*(byte *)(DAT_00019e9c + 0xe)) +
                      -1) * 8 & 0xff)) * 0x28);
    *pbVar4 = bVar1;
    pbVar4[1] = param_1[1];
    pbVar4[2] = param_1[2];
    pbVar4[3] = param_1[3];
    pbVar4[4] = param_1[4];
    pbVar4[5] = param_1[5];
    pbVar4[6] = param_1[6];
    uVar2 = Channels_StoreStatus_frag_0001973c(param_1 + 7);
    *(undefined2 *)(pbVar4 + 8) = uVar2;
    uVar2 = Channels_StoreStatus_frag_0001982c();
    *(undefined2 *)(pbVar4 + 10) = uVar2;
    uVar2 = Channels_StoreStatus_frag_0001982c();
    *(undefined2 *)(pbVar4 + 0xc) = uVar2;
    uVar2 = Channels_StoreStatus_frag_0001982c();
    *(undefined2 *)(pbVar4 + 0xe) = uVar2;
    uVar2 = Channels_StoreStatus_frag_0001982c();
    *(undefined2 *)(pbVar4 + 0x10) = uVar2;
    uVar2 = Channels_StoreStatus_frag_0001982c();
    *(undefined2 *)(pbVar4 + 0x12) = uVar2;
    uVar2 = Channels_StoreStatus_frag_0001982c();
    *(undefined2 *)(pbVar4 + 0x14) = uVar2;
    uVar2 = Channels_StoreStatus_frag_0001982c();
    *(undefined2 *)(pbVar4 + 0x16) = uVar2;
    uVar3 = Channels_StoreStatus_frag_00019752(param_1 + 9);
    *(undefined4 *)(pbVar4 + 0x18) = uVar3;
    uVar3 = Channels_StoreStatus_frag_00019752(param_1 + 0xd);
    *(undefined4 *)(pbVar4 + 0x1c) = uVar3;
    pbVar4[0x20] = param_1[0x11];
    pbVar4[0x21] = param_1[0x12];
    pbVar4[0x22] = param_1[0x13];
    uVar2 = Channels_StoreStatus_frag_0001973c(param_1 + 0x14);
    *(undefined2 *)(pbVar4 + 0x24) = uVar2;
    uVar2 = Channels_StoreStatus_frag_0001973c(param_1 + 0x16);
    *(undefined2 *)(pbVar4 + 0x26) = uVar2;
    return param_4;
  }
  return param_1;
}

// ===== 0001982c Channels_StoreStatus_frag_0001982c

/* compiler fragment; callers: Channels_StoreStatus */

void Channels_StoreStatus_frag_0001982c(void)

{
  int unaff_r5;
  
  Channels_StoreStatus_frag_0001973c(unaff_r5 + 2);
  return;
}

// ===== 00019832 SlaveInfo_Store

/* exact 1.00 from 0x08011a06 */

void SlaveInfo_Store(undefined1 *param_1,int param_2)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)(param_2 * 0x1d + DAT_00019ea4);
  *puVar1 = *param_1;
  puVar1[1] = param_1[1];
  puVar1[2] = param_1[2];
  puVar1[3] = param_1[3];
  puVar1[4] = param_1[4];
  puVar1[5] = param_1[5];
  puVar1[6] = param_1[6];
  puVar1[7] = param_1[7];
  puVar1[8] = param_1[8];
  puVar1[9] = param_1[9];
  puVar1[9] = param_1[10];
  puVar1[10] = param_1[0xb];
  puVar1[0xb] = param_1[0xc];
  puVar1[0xc] = param_1[0xd];
  puVar1[0xd] = param_1[0xe];
  puVar1[0xe] = param_1[0xf];
  puVar1[0xf] = param_1[0x10];
  puVar1[0x10] = param_1[0x11];
  puVar1[0x11] = param_1[0x12];
  puVar1[0x12] = param_1[0x13];
  puVar1[0x13] = param_1[0x14];
  puVar1[0x14] = param_1[0x15];
  puVar1[0x15] = param_1[0x16];
  puVar1[0x16] = param_1[0x17];
  puVar1[0x17] = param_1[0x18];
  puVar1[0x18] = param_1[0x19];
  puVar1[0x19] = param_1[0x1a];
  puVar1[0x1a] = param_1[0x1b];
  puVar1[0x1b] = param_1[0x1c];
  puVar1[0x1c] = param_1[0x1d];
  return;
}

// ===== 00019988 SlaveUpdate_Wait

/* exact 1.00 from 0x08011b78 */

void SlaveUpdate_Wait(undefined4 param_1,undefined1 param_2)

{
  int iVar1;
  
  iVar1 = DAT_00019e9c;
  *(undefined4 *)(DAT_00019e9c + 0x20) = param_1;
  *(undefined1 *)(iVar1 + 0x14) = param_2;
  *(undefined1 *)(iVar1 + 0x13) = 4;
  return;
}

// ===== 00019996 SlaveLink_SendFrame

/* fuzzy 0.90 from 0x08011b86 */

void SlaveLink_SendFrame(undefined1 *param_1,undefined1 param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 uVar2;
  
  *param_1 = 2;
  param_1[1] = param_2;
  iVar1 = DAT_00019e9c;
  uVar2 = Link_EncodeFrame(DAT_00019e98,param_1,DAT_00019e9c + 0x24);
  SlaveUart_DmaSend(iVar1 + 0x24,uVar2);
  *(undefined1 *)(iVar1 + 0x13) = 5;
  *(undefined4 *)(iVar1 + 0x20) = param_3;
  *(char *)(iVar1 + 0x15) = param_1[3] + '\x01';
  return;
}

// ===== 000199cc SlaveUpdate_Evaluate

void SlaveUpdate_Evaluate(void)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined *puVar6;
  byte bVar7;
  undefined4 uVar8;
  undefined4 in_r3;
  uint uVar9;
  int iVar10;
  int *piVar11;
  char *pcVar12;
  bool bVar13;
  bool bVar14;
  
  iVar3 = DAT_00019e9c;
  *(undefined1 *)(DAT_00019e9c + 0x11) = 0;
  iVar4 = Board_IsSingle();
  if (iVar4 == 0) {
    if (*(byte *)(iVar3 + 0xd) < 2) {
      *(undefined1 *)(iVar3 + 0x11) = 1;
    }
  }
  else if (2 < *(byte *)(iVar3 + 0xd)) {
    *(undefined1 *)(iVar3 + 0x11) = 1;
    *(undefined1 *)(iVar3 + 0xd) = 2;
  }
  iVar4 = DAT_00019ea8;
  if (*(char *)(DAT_00019ea8 + 7) == '\0') {
LAB_00019a02:
    *(char *)(iVar4 + 7) = *(char *)(iVar3 + 0xd);
    GUI_X_IncTick();
  }
  else if (*(char *)(DAT_00019ea8 + 7) != *(char *)(iVar3 + 0xd)) {
    bVar7 = *(char *)(iVar3 + 0xf) + 1;
    *(byte *)(iVar3 + 0xf) = bVar7;
    if (bVar7 < 0xb) {
      uVar8 = 1;
LAB_00019a4a:
      uVar5 = 500;
      goto LAB_00019b1a;
    }
    *(undefined1 *)(iVar3 + 0xf) = 0;
    goto LAB_00019a02;
  }
  if (*(char *)(iVar3 + 0xc) == '\0') {
    piVar11 = (int *)*DAT_00019eac;
    for (iVar10 = 0; iVar10 < (int)(uint)*(byte *)(iVar3 + 0xd); iVar10 = iVar10 + 1) {
      pcVar12 = (char *)(iVar10 * 0x1d + DAT_00019ea4);
      if (*pcVar12 == '\0') {
LAB_00019ab4:
        uVar8 = 7;
        goto LAB_00019b18;
      }
      if (*piVar11 == DAT_00019eb0) {
        cVar1 = pcVar12[0x11];
        cVar2 = (char)piVar11[4];
        bVar13 = cVar1 == cVar2;
        if (bVar13) {
          cVar1 = pcVar12[0x12];
          cVar2 = *(char *)((int)piVar11 + 0x11);
        }
        bVar14 = bVar13 && cVar1 == cVar2;
        if (bVar13 && cVar1 == cVar2) {
          bVar14 = pcVar12[0x13] == *(char *)((int)piVar11 + 0x12);
        }
        bVar13 = false;
        if (bVar14) {
          bVar13 = pcVar12[0x14] == *(char *)((int)piVar11 + 0x13);
        }
        if (!bVar13) goto LAB_00019ab4;
      }
    }
    *(undefined1 *)(iVar3 + 0xe) = 0;
    *(undefined1 *)(iVar3 + 0x16) = 0;
    iVar10 = Board_IsSingle();
    if (iVar10 == 0) {
      Charger_SetInputPowerLimit(*(undefined1 *)(iVar3 + 0xd));
    }
    else {
      puVar6 = (undefined *)0x2710;
      if (5999 < *DAT_00019eb4) {
        if ((6000 < *DAT_00019eb4) && (*DAT_00019eb4 < 10000)) {
LAB_00019b0c:
          *(undefined4 *)(iVar4 + 0x30) = 18000;
          goto LAB_00019b16;
        }
        if ((10000 < *DAT_00019eb4) && (*DAT_00019eb4 < 13000)) {
          if (*(char *)(iVar3 + 0xd) == '\x01') goto LAB_00019b0c;
          puVar6 = &DAT_00008ca0;
        }
      }
      *(undefined **)(iVar4 + 0x30) = puVar6;
    }
LAB_00019b16:
    uVar8 = 3;
  }
  else {
    for (uVar9 = 0; (uVar9 & 0xff) < (uint)*(byte *)(iVar3 + 0xd); uVar9 = (uVar9 & 0xff) + 1) {
      if (*(char *)(DAT_00019ea4 + (short)(uVar9 & 0xff) * 0x1d) != '\0') {
        uVar8 = 7;
        goto LAB_00019a4a;
      }
    }
    *(undefined1 *)(iVar3 + 0xe) = 0;
    uVar8 = 8;
    *(undefined1 *)(iVar3 + 0xc) = 2;
  }
LAB_00019b18:
  uVar5 = 100;
LAB_00019b1a:
  SlaveUpdate_Wait(uVar5,uVar8,in_r3);
  return;
}

// ===== 00019b20 SlaveLink_HandleReply

undefined4 SlaveLink_HandleReply(void)

{
  char cVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  byte bVar8;
  byte bVar9;
  char cVar10;
  
  iVar4 = SlaveUart_ReadRing();
  iVar5 = DAT_00019e9c;
  if (iVar4 == 0) {
    return 0;
  }
  cVar1 = *(char *)(DAT_00019e98 + 3);
  if (cVar1 != *(char *)(DAT_00019e9c + 0x15)) {
    return 0;
  }
  if (cVar1 == -0x2b) {
    Channels_StoreStatus(DAT_00019e98 + 4);
    uVar6 = (uint)*(byte *)(iVar5 + 0xd);
    if (*(char *)(iVar5 + 8) == '\x05') {
      bVar8 = 2;
      for (iVar4 = 0; iVar4 < (int)uVar6; iVar4 = iVar4 + 1) {
        bVar9 = *(byte *)(DAT_00019ea0 + iVar4 * 0x140 + 0x21);
        if (bVar9 < 2) goto LAB_00019b74;
        if (2 < bVar9) {
          bVar8 = bVar9;
        }
      }
    }
    else {
LAB_00019b74:
      bVar8 = 0;
    }
    *(byte *)(iVar5 + 0x12) = bVar8;
    bVar8 = *(byte *)(iVar5 + 0x16);
    bVar9 = *(char *)(iVar5 + 0xe) + 1;
    if (uVar6 <= bVar9) {
      bVar9 = 0;
      bVar8 = bVar8 + 1;
      if (7 < bVar8) {
        bVar8 = 0;
      }
    }
    *(byte *)(iVar5 + 0xe) = bVar9;
    *(byte *)(iVar5 + 0x16) = bVar8;
    uVar7 = 3;
    iVar5 = (3 - uVar6) * 0x14;
    goto LAB_00019c92;
  }
  bVar8 = *(byte *)(DAT_00019e9c + 0xd);
  if (cVar1 == -0x2d) {
    SlaveInfo_Store(DAT_00019e98 + 4,bVar8);
    *(byte *)(iVar5 + 0xd) = bVar8 + 1;
    if (2 < (byte)(bVar8 + 1)) {
      SlaveUpdate_Evaluate();
      return 1;
    }
    uVar7 = 2;
    iVar5 = 100;
    goto LAB_00019c92;
  }
  cVar2 = *(char *)(DAT_00019e9c + 0xe);
  cVar10 = cVar2 + '\x01';
  if (cVar1 == -0xd) {
    if (*(char *)(DAT_00019e98 + 5) != '\0') {
      uVar3 = 3;
LAB_00019c4e:
      *(undefined1 *)(DAT_00019e9c + 0xc) = uVar3;
      uVar7 = 1;
      iVar5 = 1000;
      goto LAB_00019c92;
    }
    *(char *)(DAT_00019e9c + 0xe) = cVar10;
    if ((byte)(cVar2 + 1U) < bVar8) {
      uVar7 = 8;
    }
    else {
      *(undefined1 *)(iVar5 + 0xe) = 0;
      uVar7 = 9;
      *(undefined1 *)(iVar5 + 0xc) = 4;
      *(undefined4 *)(iVar5 + 0x18) = 0x3a000;
      *(undefined4 *)(iVar5 + 0x1c) = 0x3800;
    }
  }
  else if (cVar1 == -0xb) {
    if (*(char *)(DAT_00019e98 + 9) != '\0') {
      uVar3 = 5;
      goto LAB_00019c4e;
    }
    *(char *)(DAT_00019e9c + 0xe) = cVar10;
    *(undefined1 *)(iVar5 + 0x13) = 9;
    if ((byte)(cVar2 + 1U) < bVar8) {
      return 1;
    }
    *(undefined1 *)(iVar5 + 0xe) = 0;
    uVar6 = *(int *)(iVar5 + 0x18) + 0x80;
    *(uint *)(iVar5 + 0x18) = uVar6;
    *(int *)(iVar5 + 0x1c) = *(int *)(iVar5 + 0x1c) + 0x80;
    if (uVar6 < 0x45001) {
      return 1;
    }
    *(undefined1 *)(iVar5 + 0xc) = 6;
    uVar7 = 10;
  }
  else if (cVar1 == -9) {
    if (*(char *)(DAT_00019e98 + 5) != '\0') {
      uVar3 = 7;
      goto LAB_00019c4e;
    }
    *(char *)(DAT_00019e9c + 0xe) = cVar10;
    *(undefined1 *)(iVar5 + 0x13) = 10;
    if ((byte)(cVar2 + 1U) < bVar8) {
      return 1;
    }
    *(undefined1 *)(iVar5 + 0xe) = 0;
    uVar7 = 0xb;
    *(undefined1 *)(iVar5 + 0xc) = 8;
  }
  else {
    if (cVar1 == -3) {
      *(char *)(DAT_00019e9c + 0xe) = cVar10;
      *(undefined1 *)(iVar5 + 0x13) = 0xb;
      if ((byte)(cVar2 + 1U) < bVar8) {
        return 1;
      }
      DataSynchronizationBarrier(0xf);
      *DAT_00019eb8 = *DAT_00019eb8 & 0x700 | DAT_00019ebc;
      DataSynchronizationBarrier(0xf);
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    if (cVar1 != '\b') {
      return 1;
    }
    *(undefined1 *)(DAT_00019e9c + 0x10) = 1;
    ChainOut_Enable();
    uVar7 = 1;
  }
  iVar5 = 200;
LAB_00019c92:
  SlaveUpdate_Wait(iVar5,uVar7);
  return 1;
}

// ===== 00019c9a SlaveUpdate_Process

undefined4 SlaveUpdate_Process(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  char *pcVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  char cVar7;
  int iVar8;
  undefined4 uVar9;
  
  pcVar2 = DAT_00019ec8;
  iVar6 = DAT_00019ec4;
  puVar1 = DAT_00019e9c;
  if (*DAT_00019ec0 != '\0') {
    iVar8 = 0;
    *DAT_00019ec0 = '\0';
    *(undefined1 *)((int)puVar1 + 0x13) = 7;
LAB_00019d2e:
    *(undefined1 *)(puVar1 + 3) = 1;
    SlaveUpdate_Process_frag_00019ecc(0xf0,iVar8,500);
    uVar9 = 1;
    uVar4 = 1000;
LAB_00019e88:
    SlaveUpdate_Wait(uVar4,uVar9);
    goto LAB_00019e8c;
  }
  iVar8 = (int)*(char *)((int)DAT_00019e9c + 0x13);
  if (iVar8 == 0) {
    *(bool *)(DAT_00019e9c + 3) = *DAT_00019ec8 != '\0';
    *pcVar2 = '\0';
    *(undefined1 *)(puVar1 + 4) = 0;
    *(undefined1 *)((int)puVar1 + 0xd) = 0;
    *(undefined2 *)((int)puVar1 + 0xe) = 0;
    *(undefined1 *)((int)puVar1 + 0x13) = 0xc;
    goto LAB_00019e8c;
  }
  if (iVar8 == 4) {
    if ((int)DAT_00019e9c[8] < 1) {
      uVar3 = (undefined1)DAT_00019e9c[5];
LAB_00019e70:
      *(undefined1 *)((int)puVar1 + 0x13) = uVar3;
      return param_4;
    }
    goto LAB_00019e8c;
  }
  if (iVar8 == 0xc) {
    *(undefined1 *)(DAT_00019e9c + 4) = 0;
    *(undefined1 *)(iVar6 + 3) = 8;
    SlaveUpdate_Process_frag_00019ed0(8,2,100);
    *(undefined1 *)((int)puVar1 + 0x15) = 8;
    goto LAB_00019e8c;
  }
  if (iVar8 == 1) {
    *(undefined1 *)((int)DAT_00019e9c + 0xd) = 0;
    *(undefined1 *)((int)puVar1 + 0xe) = 0;
    SlaveUpdate_Process_frag_00019ecc(0xd0,1,0);
    uVar9 = 2;
    uVar4 = 300;
    goto LAB_00019e88;
  }
  if (iVar8 == 2) {
    *(undefined1 *)(DAT_00019ec4 + 3) = 0xd2;
    uVar4 = 200;
    *(char *)(iVar6 + 4) = *(char *)((int)puVar1 + 0xd) + '\x03';
    cVar7 = '\0';
LAB_00019e04:
    uVar3 = 2;
LAB_00019e06:
    *(undefined1 *)(iVar6 + 2) = uVar3;
  }
  else {
    if (iVar8 == 7) goto LAB_00019d2e;
    cVar7 = *(char *)((int)DAT_00019e9c + 0xe);
    if (iVar8 == 8) {
      *(undefined1 *)(DAT_00019ec4 + 3) = 0xf2;
      uVar4 = 5000;
      *(undefined2 *)(iVar6 + 4) = 0;
      cVar7 = cVar7 + '\x03';
      *(undefined1 *)(iVar6 + 6) = 0x38;
      *(undefined1 *)(iVar6 + 7) = 0;
      *(undefined2 *)(iVar6 + 8) = 0;
      *(undefined1 *)(iVar6 + 10) = 0xb0;
      *(undefined1 *)(iVar6 + 0xb) = 0;
      *(undefined1 *)(iVar6 + 0xc) = 0;
      uVar3 = 10;
      goto LAB_00019e06;
    }
    if (iVar8 == 9) {
      *(undefined1 *)(DAT_00019ec4 + 3) = 0xf4;
      *(undefined1 *)(iVar6 + 4) = 0;
      uVar5 = puVar1[7];
      *(char *)(iVar6 + 5) = (char)uVar5;
      *(char *)(iVar6 + 6) = (char)(uVar5 >> 8);
      *(char *)(iVar6 + 8) = (char)(uVar5 >> 0x18);
      *(char *)(iVar6 + 7) = (char)(uVar5 >> 0x10);
      uVar5 = 0;
      do {
        *(char *)(iVar6 + uVar5 + 9) = (char)*(undefined4 *)(uVar5 + puVar1[6]);
        uVar5 = uVar5 + 1;
      } while (uVar5 < 0x80);
      *(undefined1 *)(iVar6 + 2) = 0x86;
      uVar4 = 200;
    }
    else {
      if (iVar8 != 10) {
        if (iVar8 == 0xb) {
          *(undefined1 *)(DAT_00019ec4 + 3) = 0xfc;
          uVar4 = 500;
          *(undefined1 *)(iVar6 + 4) = 0xca;
          cVar7 = cVar7 + '\x03';
          goto LAB_00019e04;
        }
        if (iVar8 != 3) {
          if (((iVar8 != 5) || (iVar6 = SlaveLink_HandleReply(), iVar6 != 0)) ||
             (0 < (int)puVar1[8])) goto LAB_00019e8c;
          if (*(char *)((int)puVar1 + 0x15) == -0x2d) {
            if (*(char *)((int)puVar1 + 0xd) == '\0') {
              uVar3 = 1;
              goto LAB_00019e70;
            }
            SlaveUpdate_Evaluate();
            goto LAB_00019e8c;
          }
          if (*(char *)((int)puVar1 + 0x15) == '\b') {
            uVar9 = 0xc;
            uVar4 = 100;
          }
          else {
            uVar9 = 1;
            uVar4 = 500;
          }
          goto LAB_00019e88;
        }
        Charger_GetStatus(DAT_00019e9c);
        uVar5 = *puVar1 / (uint)*(byte *)((int)puVar1 + 0xd) - 500 & 0xffff;
        *(undefined1 *)(iVar6 + 3) = 0xd4;
        uVar4 = 100;
        uVar3 = *(undefined1 *)((int)puVar1 + 0x16);
        *(char *)(iVar6 + 5) = (char)uVar5;
        *(undefined1 *)(iVar6 + 4) = uVar3;
        *(char *)(iVar6 + 6) = (char)(uVar5 >> 8);
        *(char *)(iVar6 + 7) = (char)puVar1[2];
        *(undefined1 *)(iVar6 + 8) = *(undefined1 *)((int)puVar1 + 9);
        uVar5 = puVar1[1];
        *(char *)(iVar6 + 9) = (char)uVar5;
        *(char *)(iVar6 + 10) = (char)(uVar5 >> 8);
        *(undefined1 *)(iVar6 + 2) = 8;
        cVar7 = *(char *)((int)puVar1 + 0xe) + '\x03';
        goto LAB_00019e4c;
      }
      *(undefined1 *)(DAT_00019ec4 + 3) = 0xf6;
      *(undefined1 *)(iVar6 + 4) = 0x35;
      *(undefined1 *)(iVar6 + 5) = 0;
      *(undefined1 *)(iVar6 + 6) = 0;
      *(undefined1 *)(iVar6 + 7) = 0x38;
      *(undefined2 *)(iVar6 + 8) = 0;
      *(undefined1 *)(iVar6 + 10) = 0;
      *(undefined1 *)(iVar6 + 0xb) = 0xb0;
      *(undefined2 *)(iVar6 + 0xc) = 0;
      uVar9 = Checksum32(0x3a000,&DAT_0000b000);
      *(char *)(iVar6 + 0xe) = (char)uVar9;
      *(char *)(iVar6 + 0xf) = (char)((uint)uVar9 >> 8);
      uVar4 = 500;
      *(char *)(iVar6 + 0x11) = (char)((uint)uVar9 >> 0x18);
      *(char *)(iVar6 + 0x10) = (char)((uint)uVar9 >> 0x10);
      *(undefined1 *)(iVar6 + 2) = 0xf;
    }
    cVar7 = cVar7 + '\x03';
  }
LAB_00019e4c:
  SlaveLink_SendFrame(iVar6,cVar7,uVar4);
LAB_00019e8c:
  if (0 < (int)puVar1[8]) {
    puVar1[8] = puVar1[8] - param_1;
  }
  return param_4;
}

// ===== 00019ecc SlaveUpdate_Process_frag_00019ecc

/* compiler fragment; callers: SlaveUpdate_Process */

void SlaveUpdate_Process_frag_00019ecc(undefined1 param_1)

{
  int unaff_r6;
  
  *(undefined1 *)(unaff_r6 + 3) = param_1;
  *(undefined1 *)(unaff_r6 + 2) = 1;
  SlaveLink_SendFrame();
  return;
}

// ===== 00019ed0 SlaveUpdate_Process_frag_00019ed0

/* compiler fragment; callers: SlaveUpdate_Process */

void SlaveUpdate_Process_frag_00019ed0(void)

{
  int unaff_r6;
  
  *(undefined1 *)(unaff_r6 + 2) = 1;
  SlaveLink_SendFrame();
  return;
}

// ===== 00019ed8 Checksum32

/* exact 1.00 from 0x08012194 */

int Checksum32(int *param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  uVar1 = param_2 >> 2;
  while (uVar1 != 0) {
    iVar2 = *param_1 + iVar2;
    param_1 = param_1 + 1;
    uVar1 = uVar1 - 1;
  }
  return iVar2;
}

// ===== 0001f6f4 SlaveUpdating_Screen

/* strings 1.00 from 0x08018890 */

undefined8
SlaveUpdating_Screen(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte *pbVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  short local_18;
  ushort local_16;
  short local_14;
  short local_12;
  
  uVar2 = DAT_0001f870;
  pbVar1 = DAT_0001f86c;
  local_14 = (short)param_4;
  local_12 = (short)((uint)param_4 >> 0x10);
  local_18 = (short)param_3;
  local_16 = (ushort)((uint)param_3 >> 0x10);
  iVar3 = *param_1;
  if (iVar3 != 1) {
    if (iVar3 == 0xb) {
      *DAT_0001f86c = 0;
      return CONCAT26(local_12,CONCAT24(local_14,param_3));
    }
    if (iVar3 != 0xe) {
      if (iVar3 == 0xf) {
        uVar4 = SlaveUpdating_Screen_frag_0001f88a();
        SlaveUpdating_Screen_frag_0001f884(uVar4,0xffffff);
        SlaveUpdating_Screen_frag_0001f88a();
        local_16 = 100;
        local_12 = 0x82;
        GUI_SetColor(0);
        GUI_SetBkColor(0xffffff);
        GUI_SetFont(*DAT_0001f87c);
        Text_DrawInRect(s_Slave_is_Updating_0001f890,&local_18,0xe);
        local_16 = local_12;
        local_12 = local_12 + 0x1e;
        Text_DrawInRect(s_Don_t_Insert_Battery_0001f8a4,&local_18,0xe);
        SlaveUpdating_Screen_frag_0001f88a();
        local_16 = 200;
        SlaveUpdating_Screen_frag_0001f884(200,uVar2);
        local_18 = 0x44;
        local_14 = 0xac;
        local_16 = 0x100;
        SlaveUpdating_Screen_frag_0001f880(0x108,0);
        local_14 = local_18 + 0x67;
        uVar5 = (uint)local_16;
        local_16 = local_16 + 1;
        local_18 = local_18 + 1;
        SlaveUpdating_Screen_frag_0001f880(uVar5 + 7,0xffffff);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      if (iVar3 != 0x1e) {
        if (iVar3 == 0x2f) {
          WM_TimerRestartLocked(param_1[1],0x400);
          return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
        }
        if (iVar3 != 0x113) {
          WM_DefaultProc(param_1);
          return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
        }
        WM_RestartTimer(param_1[3],100);
        uVar4 = WM_SelectWindow(param_1[1]);
        iVar3 = Ui_ProgressActive();
        if (iVar3 != 0) {
          *pbVar1 = *pbVar1 + 1;
        }
        GUI_SetColor(*(undefined4 *)(*DAT_0001f874 + 0x60));
        GUI_SetBkColor(uVar2);
        GUI_SetFont(*DAT_0001f878);
        SlaveUpdating_Screen_frag_0001f88a();
        local_16 = local_12 + -0x1e;
        SlaveUpdating_Screen_frag_0001f88a();
        if (99 < *pbVar1) {
          *pbVar1 = 100;
        }
        local_16 = 0x102;
        local_12 = 0x106;
        local_18 = 0x46;
        local_14 = *pbVar1 + 0x46;
        SlaveUpdating_Screen_frag_0001f884(local_14,0);
        WM_SelectWindow(uVar4);
        return CONCAT26(local_12,CONCAT24(local_14,CONCAT22(local_16,local_18)));
      }
      param_1[3] = 0;
    }
  }
  return CONCAT26(local_12,CONCAT24(local_14,param_3));
}

// ===== 0001f880 SlaveUpdating_Screen_frag_0001f880

/* compiler fragment; callers: SlaveUpdating_Screen */

void SlaveUpdating_Screen_frag_0001f880(undefined2 param_1)

{
  undefined2 uStack00000006;
  
  uStack00000006 = param_1;
  GUI_DrawWithColor();
  return;
}

// ===== 0001f884 SlaveUpdating_Screen_frag_0001f884

/* compiler fragment; callers: SlaveUpdating_Screen */

void SlaveUpdating_Screen_frag_0001f884(void)

{
  GUI_DrawWithColor();
  return;
}

// ===== 0001f88a SlaveUpdating_Screen_frag_0001f88a

/* compiler fragment; callers: SlaveUpdating_Screen */

void SlaveUpdating_Screen_frag_0001f88a(void)

{
  WM_GetClientRect();
  return;
}

// ===== 00020c38 Channels_SnapshotForUi

/* callgraph 0.88 from 0x08019d40 */

void Channels_SnapshotForUi(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  undefined4 in_r3;
  int iVar6;
  
  vTaskSuspendAll();
  iVar3 = DAT_00020c90;
  iVar2 = DAT_00020c8c;
  uVar5 = 0;
  do {
    iVar6 = iVar3 + uVar5;
    cVar1 = *(char *)(iVar2 + uVar5);
    if (*(char *)(iVar6 + 0x230) != cVar1) {
      *(char *)(iVar6 + 0x5f0) = *(char *)(iVar6 + 0x230);
    }
    uVar5 = uVar5 + 1;
    *(char *)(iVar6 + 0x230) = cVar1;
    piVar4 = DAT_00020c94;
  } while (uVar5 < 0x3c0);
  if ((*(int *)(iVar3 + 0x1c) + 0x32U) / 100 != (*DAT_00020c94 + 0x32U) / 100) {
    *(int *)(iVar3 + 0x20) = *(int *)(iVar3 + 0x1c);
    *(int *)(iVar3 + 0x1c) = *piVar4;
  }
  xTaskResumeAll(in_r3);
  return;
}

// ===== 0002223a SlaveUart_RxIrq

/* byte into 256-byte ring */

undefined4 SlaveUart_RxIrq(void)

{
  ushort uVar1;
  ushort *puVar2;
  undefined1 uVar3;
  undefined4 in_r3;
  
  puVar2 = DAT_000222cc;
  uVar1 = *DAT_000222cc;
  *DAT_000222cc = uVar1 + 1;
  uVar3 = USART_RecData(DAT_000222c8);
  *(undefined1 *)(DAT_000222d0 + (uint)uVar1) = uVar3;
  if (0xff < *puVar2) {
    *puVar2 = 0;
  }
  return in_r3;
}

// ===== 0002225a SlaveUart_ErrIrq

/* WARNING: Removing unreachable block (ram,0x00026ad8) */
/* WARNING: Removing unreachable block (ram,0x00026ade) */
/* WARNING: Removing unreachable block (ram,0x00026af8) */
/* WARNING: Removing unreachable block (ram,0x00026aa4) */
/* WARNING: Removing unreachable block (ram,0x00026aa0) */
/* WARNING: Removing unreachable block (ram,0x00026ae8) */
/* WARNING: Removing unreachable block (ram,0x00026ae0) */

int SlaveUart_ErrIrq(void)

{
  int iVar1;
  int iVar2;
  char cVar3;
  
  iVar1 = DAT_000222c8;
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

// ===== 000222d4 SlaveUart_frag_000222d4

/* WARNING: Removing unreachable block (ram,0x00026ad4) */
/* WARNING: Removing unreachable block (ram,0x00026af0) */
/* WARNING: Removing unreachable block (ram,0x00026ad8) */
/* WARNING: Removing unreachable block (ram,0x00026ade) */
/* WARNING: Removing unreachable block (ram,0x00026af8) */
/* WARNING: Removing unreachable block (ram,0x00026a8e) */
/* WARNING: Removing unreachable block (ram,0x00026a92) */
/* WARNING: Removing unreachable block (ram,0x00026a98) */
/* WARNING: Removing unreachable block (ram,0x00026a9a) */
/* WARNING: Removing unreachable block (ram,0x00026a9c) */
/* WARNING: Removing unreachable block (ram,0x00026aa0) */
/* WARNING: Removing unreachable block (ram,0x00026aa2) */
/* WARNING: Removing unreachable block (ram,0x00026aa4) */
/* WARNING: Removing unreachable block (ram,0x00026ae0) */
/* compiler fragment; callers: PcUart_ErrIrq,SlaveUart_ErrIrq */

undefined4 SlaveUart_frag_000222d4(void)

{
  int unaff_r4;
  char cVar1;
  
  cVar1 = '\x01';
  lit_00026c0c();
  if (cVar1 == '\0') {
    cVar1 = unaff_r4 == DAT_00026c98;
  }
  if (cVar1 == '\0') {
    lit_00026c14();
    if (cVar1 == '\0') {
      cVar1 = unaff_r4 == DAT_00026fd0;
    }
    if (cVar1 == '\0') {
      return 4;
    }
  }
  *(uint *)(unaff_r4 + 0xc) = *(uint *)(unaff_r4 + 0xc) | 0x20000;
  return 0;
}

// ===== 000222dc SlaveUart_frag_000222dc

/* compiler fragment; callers: PcUart_ErrIrq,SlaveUart_ErrIrq */

void SlaveUart_frag_000222dc(void)

{
  USART_FuncCmd();
  return;
}

// ===== 000222de SlaveUart_frag_000222de

/* compiler fragment; callers: PcUart_ErrIrq,SlaveUart_ErrIrq */

void SlaveUart_frag_000222de(void)

{
  USART_FuncCmd();
  return;
}

// ===== 000222f0 SlaveUart_Init

void SlaveUart_Init(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 extraout_r1;
  undefined1 auStack_40 [4];
  undefined4 local_3c;
  
  uVar1 = PWC_Fcg1PeriphClockCmd(0x2000000,1);
  uVar1 = PcUart_frag_00022458(uVar1,0x400,0x24,0);
  PcUart_frag_00022458(uVar1,0x100,0x25,0);
  Uart_ConfigCommon();
  iVar2 = Uart_ConfigCommon_frag1();
  if (iVar2 == 0) {
    uVar1 = PcUart_frag_0002244a();
    uVar1 = Uart_ConfigCommon_frag2(uVar1,0,1);
    Uart_ConfigCommon_frag2(uVar1,1,1);
    PcUart_frag_0002245e();
    uVar1 = DAT_0002239c;
    PcUart_frag_00022466(0x11c);
    PcUart_frag_000223fa();
    NVIC_ClearPendingIRQ_frag();
    NVIC_EnableIRQ_frag();
    PcUart_frag_00022466(0x11b);
    NVIC_SetPriority_frag();
    NVIC_ClearPendingIRQ_frag();
    NVIC_EnableIRQ_frag();
    PcUart_frag_0002245e();
    nop_00022402();
    local_3c = DAT_000223a4;
    nop_0002241c(DAT_000223a8,extraout_r1,0);
    PWC_Fcg0PeriphClockCmd(0x8000);
    DMA_fn_26ffc(uVar1,1);
    DMA_InitChannel(uVar1,1,auStack_40);
    DMA_SetSrcAddress(uVar1,1,0);
    DMA_ChannelCmd(uVar1,1,2);
    PcUart_frag_00022470();
    DMA_SetTransferCnt(uVar1,1,0x11d);
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0002247c SlaveUart_DmaSend

void SlaveUart_DmaSend(uint param_1,int param_2)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar1 = DAT_0002248c;
  *DAT_0002248c = *DAT_0002248c & 0xfffffff7;
  puVar2 = DAT_00022490;
  DAT_00022490[0x1a] = param_1;
  puVar2[0x1c] = puVar2[0x1c] & 0xffff | param_2 << 0x10;
  puVar2[1] = puVar2[1] | 2;
  *puVar2 = *puVar2 | 2;
  *puVar1 = *puVar1 | 8;
  return;
}

// ===== 000224b8 SlaveUart_ReadRing

undefined8 SlaveUart_ReadRing(void)

{
  undefined1 *puVar1;
  ushort uVar2;
  ushort *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined4 in_r3;
  undefined4 uVar7;
  uint uVar8;
  
  iVar5 = DAT_000224d4;
  uVar4 = DAT_000224d0;
  puVar3 = DAT_000224cc;
  uVar2 = *DAT_000224cc;
  uVar8 = (uint)DAT_000224cc[1];
  uVar7 = 0;
  do {
    if (uVar8 == uVar2) goto LAB_000224f6;
    puVar1 = (undefined1 *)(iVar5 + uVar8);
    uVar8 = uVar8 + 1;
    if (0xff < uVar8) {
      uVar8 = 0;
    }
    iVar6 = Link_ParseByte(uVar4,*puVar1);
  } while (iVar6 == 0);
  uVar7 = 1;
LAB_000224f6:
  puVar3[1] = (ushort)uVar8;
  return CONCAT44(in_r3,uVar7);
}

// ===== 000227e8 ChainOut_Enable

/* set port 1 pin 5 after slave handshake */

undefined8 ChainOut_Enable(void)

{
  undefined4 local_10;
  undefined2 local_c;
  undefined1 local_a;
  undefined1 uStack_9;
  
  uStack_9 = 0;
  local_a = 0;
  local_c = 0;
  local_10 = 1;
  PORT_Init(1,0x20,&local_10);
  PORT_SetBits(1,0x20);
  return CONCAT17(uStack_9,CONCAT16(local_a,CONCAT24(local_c,local_10)));
}

// ===== 0002dbf6 SlaveLink_FeedByte_frag_0002dbf6

/* compiler fragment; callers: SlaveLink_FeedByte */

uint SlaveLink_FeedByte_frag_0002dbf6(int param_1)

{
  return *(uint *)(*(int *)(param_1 + 0xc) + 0x14) & 1;
}

// ===== 0002dc00 SlaveLink_FeedByte

/* fuzzy 0.96 from 0x08011b5e */

longlong SlaveLink_FeedByte(void)

{
  int iVar1;
  uint unaff_r7;
  
  iVar1 = SlaveLink_FeedByte_frag_0002dbf6();
  if (iVar1 == 1) {
    return (ulonglong)unaff_r7 << 0x20;
  }
  return CONCAT44(unaff_r7,1);
}

// ===== 0002dc12 frag_0002dc12

/* compiler fragment; callers:  */

uint frag_0002dc12(int param_1)

{
  return *(uint *)(*(int *)(param_1 + 0xc) + 0x18) & *(uint *)(*(int *)(param_1 + 0xc) + 0x14);
}

