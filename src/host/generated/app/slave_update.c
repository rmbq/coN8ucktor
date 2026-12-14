/*
 * generated/app/slave_update.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x080118c2 .. 0x080121ac
 */
#include "ghidra_types.h"

// ===== 080118c2 NVIC_SystemReset

void NVIC_SystemReset(void)

{
  DataSynchronizationBarrier(0xf);
  *DAT_08012158 = *DAT_08012158 & 0x700 | DAT_0801215c;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 080118e0 SlaveUpdate_ProgressPercent

uint SlaveUpdate_ProgressPercent(void)

{
  return (uint)(DAT_08012164 + *(int *)(DAT_08012160 + 0x18)) / 0x299 & 0xff;
}

// ===== 080118f8 Read16

undefined2 Read16(undefined2 *param_1)

{
  return *param_1;
}

// ===== 0801190e Read32

undefined4 Read32(undefined4 *param_1)

{
  return *param_1;
}

// ===== 0801192e SlaveUpdate_GetSlaveCount

undefined1 SlaveUpdate_GetSlaveCount(void)

{
  return *(undefined1 *)(DAT_08012160 + 0xd);
}

// ===== 08011936 Channels_StoreStatus

/* copy 0xD5 channel record into the channel table */

undefined4
Channels_StoreStatus(byte *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  byte *pbVar4;
  
  bVar1 = *param_1;
  if (bVar1 < 9) {
    pbVar4 = (byte *)(DAT_08012168 +
                     (((((uint)*(byte *)(DAT_08012160 + 0xd) - (uint)*(byte *)(DAT_08012160 + 0xe))
                       + -1) * 8 & 0xff) + (uint)bVar1) * 0x28);
    *pbVar4 = bVar1;
    pbVar4[1] = param_1[1];
    pbVar4[2] = param_1[2];
    pbVar4[3] = param_1[3];
    pbVar4[4] = param_1[4];
    pbVar4[5] = param_1[5];
    pbVar4[6] = param_1[6];
    uVar2 = Read16(param_1 + 7);
    *(undefined2 *)(pbVar4 + 8) = uVar2;
    uVar2 = Read16(param_1 + 9);
    *(undefined2 *)(pbVar4 + 10) = uVar2;
    uVar2 = Read16(param_1 + 0xb);
    *(undefined2 *)(pbVar4 + 0xc) = uVar2;
    uVar2 = Read16(param_1 + 0xd);
    *(undefined2 *)(pbVar4 + 0xe) = uVar2;
    uVar2 = Read16(param_1 + 0xf);
    *(undefined2 *)(pbVar4 + 0x10) = uVar2;
    uVar2 = Read16(param_1 + 0x11);
    *(undefined2 *)(pbVar4 + 0x12) = uVar2;
    uVar2 = Read16(param_1 + 0x13);
    *(undefined2 *)(pbVar4 + 0x14) = uVar2;
    uVar2 = Read16(param_1 + 0x15);
    *(undefined2 *)(pbVar4 + 0x16) = uVar2;
    uVar3 = Read32(param_1 + 0x17);
    *(undefined4 *)(pbVar4 + 0x18) = uVar3;
    uVar3 = Read32(param_1 + 0x1b);
    *(undefined4 *)(pbVar4 + 0x1c) = uVar3;
    pbVar4[0x20] = param_1[0x1f];
    pbVar4[0x21] = param_1[0x20];
    pbVar4[0x22] = param_1[0x21];
    uVar2 = Read16(param_1 + 0x22);
    *(undefined2 *)(pbVar4 + 0x24) = uVar2;
    uVar2 = Read16(param_1 + 0x24);
    *(undefined2 *)(pbVar4 + 0x26) = uVar2;
  }
  return param_4;
}

// ===== 08011a06 SlaveInfo_Store

/* copies 0x1D bytes; index 9 written twice (firmware quirk) */

void SlaveInfo_Store(undefined1 *param_1,int param_2)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)(param_2 * 0x1d + DAT_0801216c);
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

// ===== 08011a8a PcCmd_GetChannel

/* cmd 0xDE -> per-channel status block (0x28 bytes/channel), reply 0xDF */

undefined4 PcCmd_GetChannel(undefined1 *param_1,int param_2)

{
  int iVar1;
  char cVar2;
  
  iVar1 = DAT_08012168 + param_2 * 0x28;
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

// ===== 08011b5e SlaveLink_FeedByte

longlong SlaveLink_FeedByte(undefined4 param_1)

{
  int iVar1;
  uint unaff_r7;
  
  iVar1 = Link_ParseByte(DAT_08012154,param_1);
  if (iVar1 == 0) {
    return (ulonglong)unaff_r7 << 0x20;
  }
  return CONCAT44(unaff_r7,1);
}

// ===== 08011b76 nop_08011b76

void nop_08011b76(void)

{
  return;
}

// ===== 08011b78 SlaveUpdate_Wait

/* wait timeout then go to state */

void SlaveUpdate_Wait(undefined4 param_1,undefined1 param_2)

{
  int iVar1;
  
  iVar1 = DAT_08012160;
  *(undefined4 *)(DAT_08012160 + 0x20) = param_1;
  *(undefined1 *)(iVar1 + 0x14) = param_2;
  *(undefined1 *)(iVar1 + 0x13) = 4;
  return;
}

// ===== 08011b86 SlaveLink_SendFrame

/* frame[0]=2 (src), frame[1]=dst; encode + DMA send; set reply timeout */

void SlaveLink_SendFrame(undefined1 *param_1,undefined1 param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 uVar2;
  
  *param_1 = 2;
  param_1[1] = param_2;
  iVar1 = DAT_08012160;
  uVar2 = Link_EncodeFrame(DAT_08012154,param_1,DAT_08012160 + 0x24);
  SlaveLink_DmaSend(iVar1 + 0x24,uVar2);
  *(undefined4 *)(iVar1 + 0x20) = param_3;
  *(undefined1 *)(iVar1 + 0x13) = 5;
  *(char *)(iVar1 + 0x15) = param_1[3] + '\x01';
  return;
}

// ===== 08011bbe SlaveUpdate_Evaluate

/* compare slave versions, choose poll or update */

void SlaveUpdate_Evaluate(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  byte bVar5;
  uint uVar6;
  undefined4 in_r3;
  char *pcVar7;
  int *piVar8;
  
  iVar2 = DAT_08012160;
  *(undefined1 *)(DAT_08012160 + 0x11) = 0;
  iVar3 = Board_IsSingle();
  if (iVar3 == 0) {
    if (*(byte *)(iVar2 + 0xd) < 2) {
      *(undefined1 *)(iVar2 + 0x11) = 1;
    }
  }
  else if (1 < *(byte *)(iVar2 + 0xd)) {
    *(undefined1 *)(iVar2 + 0x11) = 1;
    *(undefined1 *)(iVar2 + 0xd) = 1;
  }
  iVar3 = DAT_08012170;
  cVar1 = *(char *)(iVar2 + 0xd);
  if (*(char *)(DAT_08012170 + 4) == '\0') {
    *(char *)(DAT_08012170 + 4) = cVar1;
    Settings_Save();
  }
  else if (*(char *)(DAT_08012170 + 4) != cVar1) {
    bVar5 = *(char *)(iVar2 + 0xf) + 1;
    *(byte *)(iVar2 + 0xf) = bVar5;
    if (bVar5 < 0xb) {
      SlaveUpdate_Wait(500,1,in_r3);
      return;
    }
    *(undefined1 *)(iVar2 + 0xf) = 0;
    *(char *)(iVar3 + 4) = cVar1;
    Settings_Save();
  }
  if (*(char *)(iVar2 + 0xc) == '\0') {
    bVar4 = false;
    uVar6 = 0;
    do {
      if (*(byte *)(iVar2 + 0xd) <= uVar6) {
LAB_08011cc2:
        if (bVar4) {
          SlaveUpdate_Wait(100,7,in_r3);
          return;
        }
        *(undefined1 *)(iVar2 + 0xe) = 0;
        *(undefined1 *)(iVar2 + 0x16) = 0;
        iVar3 = Board_IsSingle();
        if (iVar3 == 0) {
          Charger_SetInputPowerLimit(*(undefined1 *)(iVar2 + 0xd));
        }
        SlaveUpdate_Wait(100,3,in_r3);
        return;
      }
      pcVar7 = (char *)(DAT_0801216c + uVar6 * 0x1d);
      if ((*pcVar7 == '\0') ||
         ((piVar8 = (int *)*DAT_08012174, *piVar8 == DAT_08012178 &&
          ((((pcVar7[0x11] != (char)piVar8[4] || (pcVar7[0x12] != *(char *)((int)piVar8 + 0x11))) ||
            (pcVar7[0x13] != *(char *)((int)piVar8 + 0x12))) ||
           (pcVar7[0x14] != *(char *)((int)piVar8 + 0x13))))))) {
        bVar4 = true;
        goto LAB_08011cc2;
      }
      uVar6 = uVar6 + 1 & 0xff;
    } while( true );
  }
  bVar4 = true;
  uVar6 = 0;
  do {
    if ((uint)*(byte *)(iVar2 + 0xd) <= (uVar6 & 0xff)) {
LAB_08011c50:
      if (bVar4) {
        *(undefined1 *)(iVar2 + 0xe) = 0;
        *(undefined1 *)(iVar2 + 0xc) = 2;
        SlaveUpdate_Wait(100,8,in_r3);
        return;
      }
      SlaveUpdate_Wait(500,7,in_r3);
      return;
    }
    if (*(char *)(DAT_0801216c + (uVar6 & 0xff) * 0x1d) != '\0') {
      bVar4 = false;
      goto LAB_08011c50;
    }
    uVar6 = (uVar6 & 0xff) + 1;
  } while( true );
}

// ===== 08011cee SlaveLink_HandleReply

longlong SlaveLink_HandleReply(void)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  byte bVar6;
  uint uVar7;
  uint in_r3;
  
  iVar4 = SlaveLink_RxReady();
  iVar3 = DAT_08012160;
  if (iVar4 != 0) {
    cVar1 = *(char *)(DAT_08012154 + 3);
    if (cVar1 == *(char *)(DAT_08012160 + 0x15)) {
      if (cVar1 == -0x2b) {
        Channels_StoreStatus(DAT_08012154 + 4);
        uVar5 = (uint)*(byte *)(iVar3 + 0xd);
        if (*(char *)(iVar3 + 8) == '\x05') {
          bVar6 = 2;
          for (uVar7 = 0; uVar7 < uVar5; uVar7 = uVar7 + 1 & 0xff) {
            bVar2 = *(byte *)(DAT_08012168 + uVar7 * 0x140 + 0x21);
            if (bVar2 < 2) {
              bVar6 = 0;
              break;
            }
            if (2 < bVar2) {
              bVar6 = bVar2;
            }
          }
          *(byte *)(iVar3 + 0x12) = bVar6;
        }
        else {
          *(undefined1 *)(iVar3 + 0x12) = 0;
        }
        bVar6 = *(char *)(iVar3 + 0xe) + 1;
        *(byte *)(iVar3 + 0xe) = bVar6;
        if (uVar5 <= bVar6) {
          *(undefined1 *)(iVar3 + 0xe) = 0;
          bVar6 = *(char *)(iVar3 + 0x16) + 1;
          *(byte *)(iVar3 + 0x16) = bVar6;
          if (7 < bVar6) {
            *(undefined1 *)(iVar3 + 0x16) = 0;
          }
        }
        SlaveUpdate_Wait((3 - uVar5) * 0x14,3);
      }
      else if (cVar1 == -0x2d) {
        cVar1 = *(char *)(DAT_08012160 + 0xd);
        SlaveInfo_Store(DAT_08012154 + 4,cVar1);
        bVar6 = cVar1 + 1;
        *(byte *)(iVar3 + 0xd) = bVar6;
        if (bVar6 < 3) {
          SlaveUpdate_Wait(100,2);
        }
        else {
          SlaveUpdate_Evaluate();
        }
      }
      else if (cVar1 == -0xd) {
        if (*(char *)(DAT_08012154 + 5) == '\0') {
          bVar6 = *(char *)(DAT_08012160 + 0xe) + 1;
          *(byte *)(DAT_08012160 + 0xe) = bVar6;
          if (bVar6 < *(byte *)(iVar3 + 0xd)) {
            SlaveUpdate_Wait(200,8);
          }
          else {
            *(undefined1 *)(iVar3 + 0xe) = 0;
            *(undefined1 *)(iVar3 + 0xc) = 4;
            *(undefined4 *)(iVar3 + 0x18) = DAT_0801217c;
            *(undefined4 *)(iVar3 + 0x1c) = DAT_08012180;
            SlaveUpdate_Wait(200,9);
          }
        }
        else {
          *(undefined1 *)(DAT_08012160 + 0xc) = 3;
          SlaveUpdate_Wait(1000,1);
        }
      }
      else if (cVar1 == -0xb) {
        if (*(char *)(DAT_08012154 + 9) == '\0') {
          *(undefined1 *)(DAT_08012160 + 0x13) = 9;
          bVar6 = *(char *)(iVar3 + 0xe) + 1;
          *(byte *)(iVar3 + 0xe) = bVar6;
          if (*(byte *)(iVar3 + 0xd) <= bVar6) {
            *(undefined1 *)(iVar3 + 0xe) = 0;
            uVar5 = *(int *)(iVar3 + 0x18) + 0x80;
            *(uint *)(iVar3 + 0x18) = uVar5;
            *(int *)(iVar3 + 0x1c) = *(int *)(iVar3 + 0x1c) + 0x80;
            if (DAT_08012184 <= uVar5) {
              *(undefined1 *)(iVar3 + 0xc) = 6;
              SlaveUpdate_Wait(200,10);
            }
          }
        }
        else {
          *(undefined1 *)(DAT_08012160 + 0xc) = 5;
          SlaveUpdate_Wait(1000,1);
        }
      }
      else if (cVar1 == -9) {
        if (*(char *)(DAT_08012154 + 5) == '\0') {
          *(undefined1 *)(DAT_08012160 + 0x13) = 10;
          bVar6 = *(char *)(iVar3 + 0xe) + 1;
          *(byte *)(iVar3 + 0xe) = bVar6;
          if (*(byte *)(iVar3 + 0xd) <= bVar6) {
            *(undefined1 *)(iVar3 + 0xe) = 0;
            *(undefined1 *)(iVar3 + 0xc) = 8;
            SlaveUpdate_Wait(200,0xb);
          }
        }
        else {
          *(undefined1 *)(DAT_08012160 + 0xc) = 7;
          SlaveUpdate_Wait(1000,1);
        }
      }
      else if (cVar1 == -3) {
        *(undefined1 *)(DAT_08012160 + 0x13) = 0xb;
        bVar6 = *(char *)(iVar3 + 0xe) + 1;
        *(byte *)(iVar3 + 0xe) = bVar6;
        if (*(byte *)(iVar3 + 0xd) <= bVar6) {
          NVIC_SystemReset();
          *(undefined1 *)(iVar3 + 0xd) = 0;
          *(undefined1 *)(iVar3 + 0xe) = 0;
          *(undefined1 *)(iVar3 + 0xc) = 0;
          SlaveUpdate_Wait(500,1);
        }
      }
      else if (cVar1 == '\b') {
        *(undefined1 *)(DAT_08012160 + 0x10) = 1;
        ChainOut_Enable();
        SlaveUpdate_Wait(200,1);
      }
      return CONCAT44(in_r3,1);
    }
  }
  return (ulonglong)in_r3 << 0x20;
}

// ===== 08011ed2 SlaveLink_Timeout

void SlaveLink_Timeout(void)

{
  if (*(char *)(DAT_08012160 + 0x15) != -0x2d) {
    if (*(char *)(DAT_08012160 + 0x15) == '\b') {
      SlaveUpdate_Wait(100,0xc);
      return;
    }
    SlaveUpdate_Wait(500,1);
    return;
  }
  if (*(char *)(DAT_08012160 + 0xd) == '\0') {
    *(undefined1 *)(DAT_08012160 + 0x13) = 1;
    return;
  }
  SlaveUpdate_Evaluate();
  return;
}

// ===== 08011efa SlaveUpdate_Process

/* Host->slave firmware update state machine (cmds 0xD0,0xD2,0xF0,0xF2,0xF4,0xF6,0xFC) */

void SlaveUpdate_Process(int param_1)

{
  char cVar1;
  uint *puVar2;
  char *pcVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  
  puVar2 = DAT_08012160;
  if (*DAT_08012188 != '\0') {
    *DAT_08012188 = '\0';
    *(undefined1 *)((int)puVar2 + 0x13) = 7;
  }
  iVar6 = DAT_08012190;
  pcVar3 = DAT_0801218c;
  cVar1 = *(char *)((int)puVar2 + 0x13);
  if (cVar1 == '\0') {
    *(byte *)(puVar2 + 3) = (byte)~(byte)(-(uint)(*DAT_0801218c == '\0') >> 0x18) >> 7;
    *pcVar3 = '\0';
    *(undefined1 *)(puVar2 + 4) = 0;
    *(undefined1 *)((int)puVar2 + 0xd) = 0;
    *(undefined2 *)((int)puVar2 + 0xe) = 0;
    *(undefined1 *)((int)puVar2 + 0x13) = 0xc;
  }
  else if (cVar1 == '\x04') {
    if ((int)puVar2[8] < 1) {
      *(char *)((int)puVar2 + 0x13) = (char)puVar2[5];
    }
  }
  else if (cVar1 == '\f') {
    *(undefined1 *)(puVar2 + 4) = 0;
    iVar6 = DAT_08012190;
    *(undefined1 *)(DAT_08012190 + 3) = 8;
    *(undefined1 *)(iVar6 + 2) = 1;
    SlaveLink_SendFrame(iVar6,2,100);
    *(undefined1 *)((int)puVar2 + 0x15) = 8;
  }
  else if (cVar1 == '\x01') {
    *(undefined1 *)((int)puVar2 + 0xd) = 0;
    *(undefined1 *)((int)puVar2 + 0xe) = 0;
    iVar6 = DAT_08012190;
    *(undefined1 *)(DAT_08012190 + 3) = 0xd0;
    *(undefined1 *)(iVar6 + 2) = 1;
    SlaveLink_SendFrame(iVar6,0);
    SlaveUpdate_Wait(300,2);
  }
  else if (cVar1 == '\x02') {
    *(undefined1 *)(DAT_08012190 + 3) = 0xd2;
    *(char *)(iVar6 + 4) = *(char *)((int)puVar2 + 0xd) + '\x03';
    *(undefined1 *)(iVar6 + 2) = 2;
    SlaveLink_SendFrame(iVar6,0,200);
  }
  else if (cVar1 == '\a') {
    *(undefined1 *)(puVar2 + 3) = 1;
    iVar6 = DAT_08012190;
    *(undefined1 *)(DAT_08012190 + 3) = 0xf0;
    *(undefined1 *)(iVar6 + 2) = 1;
    SlaveLink_SendFrame(iVar6,0,500);
    SlaveUpdate_Wait(1000,1);
  }
  else if (cVar1 == '\b') {
    *(undefined1 *)(DAT_08012190 + 3) = 0xf2;
    *(undefined2 *)(iVar6 + 4) = 0;
    *(undefined1 *)(iVar6 + 6) = 0x28;
    *(undefined1 *)(iVar6 + 7) = 0;
    *(undefined1 *)(iVar6 + 8) = 8;
    *(undefined1 *)(iVar6 + 9) = 0;
    *(undefined1 *)(iVar6 + 10) = 0xd0;
    *(undefined1 *)(iVar6 + 0xb) = 0;
    *(undefined1 *)(iVar6 + 0xc) = 0;
    *(undefined1 *)(iVar6 + 2) = 10;
    SlaveLink_SendFrame(iVar6,*(char *)((int)puVar2 + 0xe) + '\x03',5000);
  }
  else if (cVar1 == '\t') {
    *(undefined1 *)(DAT_08012190 + 3) = 0xf4;
    *(undefined1 *)(iVar6 + 4) = 0;
    uVar4 = puVar2[7];
    *(char *)(iVar6 + 5) = (char)uVar4;
    *(char *)(iVar6 + 6) = (char)(uVar4 >> 8);
    *(char *)(iVar6 + 7) = (char)(uVar4 >> 0x10);
    *(char *)(iVar6 + 8) = (char)(uVar4 >> 0x18);
    for (uVar4 = 0; uVar4 < 0x80; uVar4 = uVar4 + 1) {
      *(char *)(iVar6 + uVar4 + 9) = (char)*(undefined4 *)(uVar4 + puVar2[6]);
    }
    *(undefined1 *)(iVar6 + 2) = 0x86;
    SlaveLink_SendFrame(iVar6,*(char *)((int)puVar2 + 0xe) + '\x03',200);
  }
  else if (cVar1 == '\n') {
    *(undefined1 *)(DAT_08012190 + 3) = 0xf6;
    *(undefined1 *)(iVar6 + 4) = 0x35;
    *(undefined1 *)(iVar6 + 5) = 0;
    *(undefined1 *)(iVar6 + 6) = 0;
    *(undefined1 *)(iVar6 + 7) = 0x28;
    *(undefined1 *)(iVar6 + 8) = 0;
    *(undefined1 *)(iVar6 + 9) = 8;
    *(undefined1 *)(iVar6 + 10) = 0;
    *(undefined1 *)(iVar6 + 0xb) = 0xd0;
    *(undefined2 *)(iVar6 + 0xc) = 0;
    uVar5 = Checksum32(DAT_0801217c,0xd000);
    *(char *)(iVar6 + 0xe) = (char)uVar5;
    *(char *)(iVar6 + 0xf) = (char)((uint)uVar5 >> 8);
    *(char *)(iVar6 + 0x10) = (char)((uint)uVar5 >> 0x10);
    *(char *)(iVar6 + 0x11) = (char)((uint)uVar5 >> 0x18);
    *(undefined1 *)(iVar6 + 2) = 0xf;
    SlaveLink_SendFrame(iVar6,*(char *)((int)puVar2 + 0xe) + '\x03',500);
  }
  else if (cVar1 == '\v') {
    *(undefined1 *)(DAT_08012190 + 3) = 0xfc;
    *(undefined1 *)(iVar6 + 4) = 0xca;
    *(undefined1 *)(iVar6 + 2) = 2;
    SlaveLink_SendFrame(iVar6,*(char *)((int)puVar2 + 0xe) + '\x03',500);
  }
  else if (cVar1 == '\x03') {
    Charger_GetStatus(puVar2);
    iVar6 = DAT_08012190;
    uVar4 = *puVar2 / (uint)*(byte *)((int)puVar2 + 0xd) - 500 & 0xffff;
    *(undefined1 *)(DAT_08012190 + 3) = 0xd4;
    *(undefined1 *)(iVar6 + 4) = *(undefined1 *)((int)puVar2 + 0x16);
    *(char *)(iVar6 + 5) = (char)uVar4;
    *(char *)(iVar6 + 6) = (char)(uVar4 >> 8);
    *(char *)(iVar6 + 7) = (char)puVar2[2];
    *(undefined1 *)(iVar6 + 8) = *(undefined1 *)((int)puVar2 + 9);
    uVar4 = puVar2[1];
    *(char *)(iVar6 + 9) = (char)uVar4;
    *(char *)(iVar6 + 10) = (char)(uVar4 >> 8);
    *(undefined1 *)(iVar6 + 2) = 8;
    SlaveLink_SendFrame(iVar6,*(char *)((int)puVar2 + 0xe) + '\x03',100);
  }
  else if (((cVar1 == '\x05') && (iVar6 = SlaveLink_HandleReply(), iVar6 == 0)) &&
          ((int)puVar2[8] < 1)) {
    SlaveLink_Timeout();
  }
  if (0 < (int)puVar2[8]) {
    puVar2[8] = puVar2[8] - param_1;
  }
  return;
}

// ===== 08012194 Checksum32

/* sum of 32-bit words (used for slave image verify) */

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

