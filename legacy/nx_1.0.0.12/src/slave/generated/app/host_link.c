/*
 * generated/app/host_link.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08009366 .. 0x08009aa4
 */
#include "ghidra_types.h"

// ===== 08009366 Boot_InfoTable

/* bootloader info table via vector slot 7 */

uint Boot_InfoTable(void)

{
  uint uVar1;
  
  uVar1 = *DAT_0800979c;
  if ((uVar1 & 3) != 0) {
    return 0x8000000;
  }
  if (uVar1 < 0x8000000) {
    return 0x8000000;
  }
  if (DAT_080097a0 <= uVar1) {
    uVar1 = 0x8000000;
  }
  return uVar1;
}

// ===== 08009392 HostLink_Send

undefined4 HostLink_Send(int param_1,uint param_2)

{
  uint uVar1;
  
  Uart_TxBegin();
  for (uVar1 = 0; (uVar1 & 0xff) < param_2; uVar1 = (uVar1 & 0xff) + 1) {
    Uart_TxPut(*(undefined1 *)(param_1 + (uVar1 & 0xff)));
  }
  Uart_TxFlush();
  return 1;
}

// ===== 080093d6 Boot_SetMagic

/* 5 backup registers */

void Boot_SetMagic(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_080097a4;
  *DAT_080097a4 = param_1;
  puVar1[1] = param_1;
  puVar1[2] = param_1;
  puVar1[3] = param_1;
  puVar1[4] = param_1;
  return;
}

// ===== 080093e6 Boot_EnterBootloader

/* magic 0x1234, NVIC_SystemReset */

void Boot_EnterBootloader(void)

{
  Boot_SetMagic(0x1234);
  DataSynchronizationBarrier(0xf);
  *DAT_08009794 = *DAT_08009794 & 0x700 | DAT_08009798;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 080093f6 HostLink_HandleFrame

/* commands 00, AC, D0, D2, D4, E0, F0, FE */

int HostLink_HandleFrame(undefined1 *param_1)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  char *pcVar7;
  char cVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  int iVar11;
  undefined2 *puVar12;
  uint uVar13;
  undefined1 *puVar14;
  int iVar15;
  undefined1 unaff_r10;
  
  puVar5 = DAT_080097a8;
  cVar8 = param_1[4];
  puVar14 = DAT_080097a8 + 0x21;
  DAT_080097a8[0x34] = cVar8;
  puVar6 = DAT_080097b0;
  uVar4 = DAT_08009790;
  iVar15 = 0;
  uVar9 = 0;
  bVar3 = false;
  bVar2 = false;
  if (cVar8 == '\0') {
    puVar5[4] = 1;
    puVar5[5] = 1;
    puVar5[2] = 2;
    iVar15 = 1;
  }
  else if (cVar8 == -0x54) {
    *(undefined1 *)(DAT_080097b0 + 0x18) = param_1[5];
    *(undefined1 *)((int)puVar6 + 0x31) = param_1[6];
    *(undefined1 *)(puVar6 + 0x19) = param_1[7];
    *(undefined1 *)((int)puVar6 + 0x33) = param_1[8];
    *(undefined1 *)(puVar6 + 0x1a) = param_1[9];
    *(undefined1 *)((int)puVar6 + 0x35) = param_1[10];
    puVar6[0x1b] = 0xaa55;
    uVar10 = Calib_Checksum();
    *puVar6 = uVar10;
    CalibFlash_ErasePage();
    iVar15 = Calib_Save();
    if (iVar15 == 0) {
      puVar5[5] = 0xff;
    }
    else {
      puVar5[5] = 0;
    }
    puVar5[4] = 0xad;
    puVar5[2] = 2;
    iVar15 = 1;
  }
  else if (cVar8 == -0x30) {
    DAT_080097ac[6] = 0x80;
    Link_SetMyAddr(DAT_08009790,0);
  }
  else if (cVar8 == -0x2e) {
    if ((*DAT_080097ac << 0x13 < 0) && (iVar11 = Link_GetMyAddr(DAT_08009790), iVar11 == 0)) {
      Link_SetMyAddr(uVar4,param_1[5]);
      iVar15 = Boot_InfoTable();
      puVar5[4] = 0xd3;
      puVar5[5] = 1;
      puVar5[6] = 0x4e;
      puVar5[7] = 0x4e;
      puVar5[8] = 0x58;
      puVar5[9] = 0x53;
      puVar5[10] = 0x4c;
      puVar5[0xb] = 0x41;
      puVar5[0xc] = 0x56;
      puVar5[0xd] = 0x45;
      puVar5[0xe] = 0;
      puVar5[0xf] = *(undefined1 *)(iVar15 + 0xc);
      puVar5[0x10] = *(undefined1 *)(iVar15 + 0xd);
      puVar5[0x11] = *(undefined1 *)(iVar15 + 0xe);
      puVar5[0x12] = *(undefined1 *)(iVar15 + 0xf);
      puVar5[0x13] = *(undefined1 *)(iVar15 + 0x10);
      puVar5[0x14] = *(undefined1 *)(iVar15 + 0x11);
      puVar5[0x15] = *(undefined1 *)(iVar15 + 0x12);
      puVar5[0x16] = *(undefined1 *)(iVar15 + 0x13);
      puVar5[0x17] = 1;
      *(undefined2 *)(puVar5 + 0x18) = 0;
      puVar5[0x1a] = 8;
      puVar5[0x1b] = 0;
      puVar6 = DAT_080097b0;
      puVar12 = DAT_080097b0 + 0x18;
      if (DAT_080097b0[0x1c] == -0x55ab) {
        puVar5[0x1c] = 0;
      }
      else {
        puVar5[0x1c] = 0xff;
      }
      puVar5[0x1d] = *(undefined1 *)puVar12;
      puVar5[0x1e] = *(undefined1 *)((int)puVar6 + 0x31);
      puVar5[0x1f] = *(undefined1 *)(puVar6 + 0x19);
      puVar5[0x20] = *(undefined1 *)((int)puVar6 + 0x33);
      *puVar14 = *(undefined1 *)(puVar6 + 0x1a);
      puVar5[0x22] = *(undefined1 *)((int)puVar6 + 0x35);
      puVar5[2] = 0x1f;
      iVar15 = 1;
    }
  }
  else if (cVar8 == -0x2c) {
    uVar13 = Link_GetMyAddr(DAT_08009790);
    pcVar7 = DAT_080097b4;
    if (uVar13 == (byte)param_1[1]) {
      bVar2 = true;
      unaff_r10 = param_1[5];
      *DAT_080097b4 = param_1[8];
      pcVar7[1] = param_1[9];
      bVar1 = param_1[0xb];
      *(ushort *)(pcVar7 + 4) = (ushort)bVar1;
      *(ushort *)(pcVar7 + 4) = CONCAT11(bVar1,param_1[10]);
      bVar1 = param_1[7];
      *(ushort *)(pcVar7 + 2) = (ushort)bVar1;
      *(ushort *)(pcVar7 + 2) = CONCAT11(bVar1,param_1[6]);
      iVar11 = DAT_080097b8;
      cVar8 = pcVar7[1];
      if ((((*(char *)(DAT_080097b8 + 2) != *pcVar7) || (*(char *)(DAT_080097b8 + 3) != cVar8)) ||
          ((int)*(short *)(DAT_080097b8 + 0x26) != (uint)*(ushort *)(pcVar7 + 4))) ||
         (*(short *)(DAT_080097b8 + 0x24) != *(short *)(pcVar7 + 2))) {
        *(char *)(DAT_080097b8 + 2) = *pcVar7;
        *(char *)(iVar11 + 3) = cVar8;
        *(undefined2 *)(iVar11 + 0x26) = *(undefined2 *)(pcVar7 + 4);
        *(undefined2 *)(iVar11 + 0x24) = *(undefined2 *)(pcVar7 + 2);
        Settings_Save();
      }
    }
    if (bVar2) {
      if (*DAT_080097b4 == '\x05') {
        iVar15 = SelfTest_IsBusy();
        if (iVar15 == 0) {
          if (*(char *)(DAT_080097bc + 2) == '\0') {
            SelfTest_Request();
            uVar9 = 1;
          }
          else {
            uVar9 = 0xff;
          }
        }
        else {
          uVar9 = SelfTest_Result();
        }
      }
      else {
        iVar15 = SelfTest_IsBusy();
        if (iVar15 != 0) {
          SelfTest_Cancel();
        }
      }
      *puVar5 = param_1[1];
      puVar5[1] = *param_1;
      puVar5[4] = 0xd5;
      iVar15 = Channel_FillStatus(puVar5 + 5,unaff_r10);
      uVar13 = iVar15 + 1U & 0xff;
      puVar5[uVar13 + 4] = uVar9;
      puVar6 = DAT_080097bc;
      uVar13 = uVar13 + 1 & 0xff;
      puVar5[uVar13 + 4] = *(undefined1 *)(DAT_080097bc + 2);
      uVar10 = *puVar6;
      uVar13 = uVar13 + 1 & 0xff;
      puVar5[uVar13 + 4] = (char)uVar10;
      uVar13 = uVar13 + 1 & 0xff;
      puVar5[uVar13 + 4] = (char)((ushort)uVar10 >> 8);
      uVar10 = puVar6[1];
      uVar13 = uVar13 + 1 & 0xff;
      puVar5[uVar13 + 4] = (char)uVar10;
      uVar13 = uVar13 + 1;
      puVar5[(uVar13 & 0xff) + 4] = (char)((ushort)uVar10 >> 8);
      puVar5[2] = (char)uVar13 + '\x01';
      iVar15 = 1;
    }
  }
  else if (cVar8 == -0x20) {
    iVar15 = Boot_InfoTable();
    puVar5[4] = 0xe1;
    puVar5[5] = 0x4e;
    puVar5[6] = 0x58;
    puVar5[7] = 0x53;
    puVar5[8] = 0x4c;
    puVar5[9] = 0x41;
    puVar5[10] = 0x56;
    puVar5[0xb] = 0x45;
    puVar5[0xc] = 0;
    puVar5[0xd] = *(undefined1 *)(iVar15 + 0xc);
    puVar5[0xe] = *(undefined1 *)(iVar15 + 0xd);
    puVar5[0xf] = *(undefined1 *)(iVar15 + 0xe);
    puVar5[0x10] = *(undefined1 *)(iVar15 + 0xf);
    puVar5[0x11] = *(undefined1 *)(iVar15 + 0x10);
    puVar5[0x12] = *(undefined1 *)(iVar15 + 0x11);
    puVar5[0x13] = *(undefined1 *)(iVar15 + 0x12);
    puVar5[0x14] = *(undefined1 *)(iVar15 + 0x13);
    puVar5[0x15] = 1;
    *(undefined2 *)(puVar5 + 0x16) = 0;
    puVar5[0x18] = 8;
    puVar5[0x19] = 0x4e;
    puVar5[0x1a] = 0x58;
    puVar5[0x1b] = 0x53;
    puVar5[0x1c] = 0x4c;
    puVar5[0x1d] = 0x41;
    puVar5[0x1e] = 0x56;
    puVar5[0x1f] = 0x45;
    *(undefined2 *)(puVar5 + 0x20) = 0;
    puVar5[0x22] = 0;
    puVar5[2] = 0x1f;
    iVar15 = 1;
  }
  else if (cVar8 == -0x10) {
    Safety_AllOff();
    bVar3 = true;
  }
  else if (cVar8 == -2) {
    puVar5[4] = 0xff;
    cVar8 = SelfTest_Command(param_1[5],puVar5 + 5);
    puVar5[2] = cVar8 + '\x01';
    iVar15 = 1;
  }
  if (iVar15 != 0) {
    puVar5[1] = *param_1;
    uVar4 = DAT_08009790;
    uVar9 = Link_GetMyAddr(DAT_08009790);
    *puVar5 = uVar9;
    uVar9 = Link_EncodeFrame(uVar4,puVar5,puVar5 + 0x38);
    HostLink_Send(puVar5 + 0x38,uVar9);
    if (puVar5[0x34] == -0x2e) {
      do {
      } while (*DAT_080097c0 < *DAT_080097c0 + 0x32);
      DAT_080097ac[2] = 0x80;
    }
  }
  if (bVar3) {
    do {
    } while (*DAT_080097c0 < *DAT_080097c0 + 100);
    Boot_EnterBootloader();
  }
  return iVar15;
}

// ===== 080097d6 Link_SetMyAddr

void Link_SetMyAddr(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x3d) = param_2;
  return;
}

// ===== 080097dc Link_GetMyAddr

undefined1 Link_GetMyAddr(int param_1)

{
  return *(undefined1 *)(param_1 + 0x3d);
}

// ===== 080097e2 Link_PutByte

undefined1 * Link_PutByte(undefined4 param_1,int param_2,undefined1 *param_3)

{
  undefined1 *puVar1;
  
  *param_3 = (char)param_2;
  puVar1 = param_3 + 1;
  if (param_2 == 0xaa) {
    puVar1 = param_3 + 2;
    param_3[1] = 0xaa;
  }
  return puVar1;
}

// ===== 080097f4 Link_EncodeFrame

int Link_EncodeFrame(undefined4 param_1,char *param_2,undefined1 *param_3)

{
  undefined4 uVar1;
  int iVar2;
  byte bVar3;
  char cVar4;
  uint uVar5;
  
  bVar3 = param_2[1] & 0xfU | *param_2 << 4;
  *param_3 = 0xaa;
  uVar1 = Link_PutByte(param_1,bVar3,param_3 + 1);
  uVar1 = Link_PutByte(param_1,param_2[2],uVar1);
  cVar4 = param_2[2] + bVar3;
  for (uVar5 = 0; uVar5 < (byte)param_2[2]; uVar5 = uVar5 + 1) {
    cVar4 = param_2[uVar5 + 4] + cVar4;
    uVar1 = Link_PutByte(param_1,param_2[uVar5 + 4],uVar1);
  }
  iVar2 = Link_PutByte(param_1,cVar4,uVar1);
  return iVar2 - (int)param_3;
}

// ===== 08009860 Link_ParseByte

undefined1 * Link_ParseByte(undefined1 *param_1,uint param_2)

{
  char cVar1;
  undefined1 *puVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  
  pcVar4 = param_1 + 0x34;
  if (param_2 == 0xaa) {
    iVar3 = (byte)param_1[0x3e] + 1;
    param_1[0x3e] = (char)iVar3;
    if (iVar3 * -0x80000000 < 0) {
      return (undefined1 *)0x0;
    }
  }
  else {
    if ((int)((uint)(byte)param_1[0x3e] << 0x1f) < 0) {
      *pcVar4 = '\x01';
    }
    param_1[0x3e] = 0;
  }
  cVar1 = (char)param_2;
  switch(*pcVar4) {
  case '\0':
    break;
  case '\x01':
    uVar5 = param_2 & 0xf;
    if ((uVar5 == (byte)param_1[0x3d]) || (uVar5 == 0)) {
      *pcVar4 = '\x02';
      param_1[1] = (char)uVar5;
      *param_1 = (char)(param_2 >> 4);
      param_1[0x3c] = cVar1;
    }
    else {
      *pcVar4 = '\0';
    }
    break;
  case '\x02':
    *(undefined4 *)(param_1 + 0x38) = 0;
    param_1[2] = cVar1;
    param_1[0x3c] = cVar1 + param_1[0x3c];
    *pcVar4 = '\x03';
    break;
  case '\x03':
    param_1[*(int *)(param_1 + 0x38) + 4] = cVar1;
    param_1[0x3c] = cVar1 + param_1[0x3c];
    iVar3 = *(int *)(param_1 + 0x38);
    *(uint *)(param_1 + 0x38) = iVar3 + 1U;
    if ((uint)(byte)param_1[2] <= iVar3 + 1U) {
      *pcVar4 = '\x04';
    }
    break;
  case '\x04':
    if (param_2 == (byte)param_1[0x3c]) {
      *pcVar4 = '\x05';
    }
    else {
      *pcVar4 = '\0';
    }
    break;
  default:
    *pcVar4 = '\0';
  }
  puVar2 = (undefined1 *)0x0;
  if (*pcVar4 == '\x05') {
    *pcVar4 = '\0';
    puVar2 = param_1;
  }
  return puVar2;
}

// ===== 0800991c Uart_DmaSend

/* DMA channel 1 -> USART0 TX */

void Uart_DmaSend(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  uint *puVar2;
  
  dma_channel_disable(1);
  dma_interrupt_flag_clear(1);
  puVar1 = DAT_08009a6c;
  *DAT_08009a6c = param_2;
  puVar1[2] = param_1;
  dma_channel_enable(1);
  puVar2 = (uint *)(DAT_08009a70 + 8);
  *puVar2 = *puVar2 & 0xffffff7f;
  *puVar2 = *puVar2 | 0x80;
  return;
}

// ===== 08009948 Uart_TxBegin

void Uart_TxBegin(void)

{
  *DAT_08009a74 = 0;
  return;
}

// ===== 08009950 Uart_TxFlush

void Uart_TxFlush(void)

{
  Uart_DmaSend(DAT_08009a78,*DAT_08009a74);
  return;
}

// ===== 08009958 Uart_TxPut

void Uart_TxPut(undefined1 param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = DAT_08009a74;
  bVar1 = *DAT_08009a74;
  *(undefined1 *)(DAT_08009a78 + (uint)bVar1) = param_1;
  *pbVar2 = bVar1 + 1;
  return;
}

// ===== 08009966 HostLink_PollRx

/* drain RX DMA ring (main loop, 1 ms) */

int * HostLink_PollRx(void)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  int *in_r3;
  int iVar4;
  
  puVar1 = DAT_08009a80;
  if (-1 < *DAT_08009a7c << 0x1f) {
    return DAT_08009a7c;
  }
  iVar4 = DAT_08009a7c[1];
  if (DAT_08009a80[1] == iVar4) {
    while (puVar2 = (undefined1 *)*puVar1, puVar2 != (undefined1 *)((int)puVar1 + (0x48 - iVar4))) {
      *puVar1 = puVar2 + 1;
      iVar3 = Link_ParseByte(DAT_08009a84,*puVar2);
      if (iVar3 != 0) {
        HostLink_HandleFrame();
      }
      if ((undefined4 *)*puVar1 == puVar1 + 0x12) {
        *puVar1 = puVar1 + 2;
      }
    }
  }
  else {
    DAT_08009a80[1] = iVar4;
  }
  return in_r3;
}

// ===== 08009970 HostLink_PollRx2

undefined4 HostLink_PollRx2(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  
  puVar1 = DAT_08009a80;
  iVar4 = *(int *)(param_1 + 4);
  if (DAT_08009a80[1] == iVar4) {
    while (puVar2 = (undefined1 *)*puVar1, puVar2 != (undefined1 *)((int)puVar1 + (0x48 - iVar4))) {
      *puVar1 = puVar2 + 1;
      iVar3 = Link_ParseByte(DAT_08009a84,*puVar2);
      if (iVar3 != 0) {
        HostLink_HandleFrame();
      }
      if ((undefined4 *)*puVar1 == puVar1 + 0x12) {
        *puVar1 = puVar1 + 2;
      }
    }
  }
  else {
    DAT_08009a80[1] = iVar4;
  }
  return param_4;
}

// ===== 080099b4 HostLink_DmaInit

void HostLink_DmaInit(void)

{
  uint *puVar1;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  rcu_periph_clock_enable(0x500);
  dma_deinit(1);
  local_10 = 1;
  local_1c = 1;
  local_14 = 0;
  local_18 = 0;
  local_c = 4;
  local_28 = DAT_08009a88;
  local_20 = 1;
  local_24 = 0;
  local_8 = 0;
  __aeabi_memcpy4(&uStack_4c,&local_28,0x24);
  dma_init(1,uStack_4c,uStack_48,uStack_44);
  dma_circulation_disable(1);
  dma_memory_to_memory_disable(1);
  *DAT_08009a6c = 0;
  dma_deinit(2);
  local_10 = 0;
  local_1c = DAT_08009a8c;
  local_c = 0x40;
  local_28 = DAT_08009a90;
  __aeabi_memcpy4(&uStack_4c,&local_28,0x24);
  dma_init(2,uStack_4c,uStack_48,uStack_44);
  dma_circulation_enable(2);
  dma_memory_to_memory_disable(2);
  dma_channel_enable(2);
  puVar1 = (uint *)(DAT_08009a70 + 8);
  *puVar1 = *puVar1 & 0xffffffbf;
  *puVar1 = *puVar1 | 0x40;
  return;
}

// ===== 08009a54 HostLink_Init

void HostLink_Init(void)

{
  uint *puVar1;
  
  puVar1 = DAT_08009a70;
  HostUart_Init(DAT_08009a70);
  HostLink_DmaInit();
  *puVar1 = *puVar1 | 1;
  return;
}

