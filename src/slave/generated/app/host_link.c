/*
 * app/host_link.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00008ac8 HostUart_Init_frag_00008ac8

/* compiler fragment; callers: HostUart_Init */

undefined8 HostUart_Init_frag_00008ac8(void)

{
  uint uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Sysctrl_GetHClkFreq();
  return CONCAT44(unaff_r7,uVar1 >> ((*DAT_00008cd8 & 0x1fff) >> 0xb));
}

// ===== 00008db6 HostLink_HandleFrame_frag_00008db6

/* compiler fragment; callers: HostLink_HandleFrame */

uint HostLink_HandleFrame_frag_00008db6(int param_1,uint param_2)

{
  return *(uint *)(param_1 + DAT_00008e28) >> (param_2 & 0xff) & 1;
}

// ===== 00008df8 HostUart_frag_00008df8

/* compiler fragment; callers: HostUart_Init,PowerHw_PwmInit */

undefined4 HostUart_frag_00008df8(int param_1,int param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + param_2 * 4 + DAT_00008e08) = param_3;
  return 0;
}

// ===== 0000a396 Uart_TxBegin

/* callgraph 1.00 from 0x08009948 */

void Uart_TxBegin(void)

{
  *DAT_0000a57c = 0;
  return;
}

// ===== 0000a39e Uart_TxFlush

/* callgraph 0.86 from 0x08009950 */

undefined4 Uart_TxFlush(void)

{
  undefined4 unaff_r7;
  
  SysTick_Config(DAT_0000a580,*DAT_0000a57c);
  return unaff_r7;
}

// ===== 0000a3ac Uart_TxPut

/* exact 1.00 from 0x08009958 */

void Uart_TxPut(undefined1 param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = DAT_0000a57c;
  bVar1 = *DAT_0000a57c;
  *(undefined1 *)(DAT_0000a580 + (uint)bVar1) = param_1;
  *pbVar2 = bVar1 + 1;
  return;
}

// ===== 0000a3ba HostLink_PollRx

/* drain UART0 RX DMA ring (main loop, 1 ms) */

undefined4 HostLink_PollRx(void)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 in_r3;
  undefined1 *puVar5;
  undefined1 *puVar6;
  
  iVar2 = DAT_0000a580;
  puVar5 = *(undefined1 **)(DAT_0000a580 + 0x40);
  puVar6 = (undefined1 *)((DAT_0000a580 - (*DAT_0000a584 & 0xffff)) + 0x83);
  *(undefined1 **)(DAT_0000a580 + 0x40) = puVar6;
  uVar3 = DAT_0000a588;
  while (puVar5 != puVar6) {
    uVar1 = *puVar5;
    puVar5 = puVar5 + 1;
    if ((undefined1 *)(iVar2 + 0x84) <= puVar5) {
      puVar5 = (undefined1 *)(iVar2 + 0x44);
    }
    iVar4 = Link_ParseByte(uVar3,uVar1);
    if (iVar4 != 0) {
      HostLink_HandleFrame();
    }
  }
  return in_r3;
}

// ===== 0000a3f6 HostLink_DmaInit

/* DMA channels on UART0 */

void HostLink_DmaInit(void)

{
  int iVar1;
  undefined1 local_30 [2];
  undefined2 local_2e;
  undefined2 local_2c;
  undefined1 local_2a;
  undefined1 local_29;
  undefined1 local_28;
  undefined1 local_27;
  undefined1 local_26;
  undefined1 local_25;
  int local_24;
  int local_20;
  undefined1 local_1c;
  undefined1 local_1b;
  
  Wdt_frag_00008824(local_30,0x18);
  Uart_EnableIrq(0,3);
  Uart_EnableIrq(0,4);
  iVar1 = DAT_0000a580;
  local_24 = 0x40000000;
  local_20 = DAT_0000a580 + 0x44;
  local_27 = 1;
  local_25 = 1;
  local_26 = 1;
  local_1c = 1;
  local_28 = 0;
  local_29 = 1;
  local_2e = 1;
  local_2c = 0x40;
  local_30[0] = 0;
  local_2a = 0;
  local_1b = 0x28;
  HostLink_DmaInit_frag_0000a888();
  Dma_InitChannel(0,local_30);
  Dma_Enable(0);
  local_24 = iVar1;
  local_20 = 0x40000000;
  local_27 = 1;
  local_25 = 0;
  local_26 = 1;
  local_1c = 0;
  local_28 = 1;
  local_29 = 0;
  local_2e = 1;
  local_2c = 2;
  local_30[0] = 0;
  local_2a = 0;
  local_1b = 0x29;
  Dma_InitChannel(1,local_30);
  return;
}

// ===== 0000a482 frag_0000a482

/* compiler fragment; callers:  */

undefined4 frag_0000a482(void)

{
  undefined4 unaff_r7;
  
  Uart_EnableFunc(0,4);
  return unaff_r7;
}

// ===== 0000a488 frag_0000a488

/* compiler fragment; callers:  */

undefined4 frag_0000a488(void)

{
  undefined4 unaff_r7;
  
  Uart_EnableFunc(0,3);
  return unaff_r7;
}

// ===== 0000a496 HostUart_Init

void HostUart_Init(void)

{
  undefined4 uVar1;
  undefined1 local_48 [8];
  undefined4 local_40;
  undefined1 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_20;
  undefined1 local_1f;
  undefined4 *local_18;
  undefined1 local_14;
  
  Wdt_frag_00008824(local_48,5);
  Wdt_frag_00008824(&local_20,0x10);
  Wdt_frag_00008824(&local_34,0x14);
  Wdt_frag_00008824(&local_40,0xc);
  Sysctrl_SetPeripheralGate(0x1c,1);
  Sysctrl_SetPeripheralGate(0,1);
  Sysctrl_SetPeripheralGate(0x1d,1);
  local_48[0] = 0;
  Gpio_Init(0,9,local_48);
  HostUart_frag_00008df8(0,9,1);
  local_48[0] = 1;
  Gpio_Init(0,10,local_48);
  HostUart_frag_00008df8(0,10,1);
  local_2c = DAT_0000a58c;
  local_34 = DAT_0000a590;
  local_30 = DAT_0000a594;
  local_24 = DAT_0000a598;
  local_28 = DAT_0000a59c;
  local_18 = &local_34;
  local_14 = 1;
  local_20 = 1;
  local_1f = 0;
  Uart_Init(0,&local_20);
  Uart_SetMMDOrCk(0,1);
  local_40 = HostUart_Init_frag_00008ac8();
  local_3c = 1;
  local_38 = 0x1c200;
  uVar1 = Uart_CalScnt(0,&local_40);
  Uart_SetBaud(0,uVar1);
  Uart_EnableIrq(0,1);
  Uart_EnableFunc(0,1);
  Uart_EnableFunc(0,2);
  HostLink_DmaInit();
  return;
}

// ===== 0000a888 HostLink_DmaInit_frag_0000a888

/* compiler fragment; callers: HostLink_DmaInit */

void HostLink_DmaInit_frag_0000a888(void)

{
  *DAT_0000a900 = *DAT_0000a900 | 0x80000000;
  return;
}

// ===== 0000b180 Link_SetMyAddr

/* exact 1.00 from 0x080097d6 */

void Link_SetMyAddr(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x3d) = param_2;
  return;
}

// ===== 0000b186 Link_GetMyAddr

/* fuzzy 1.00 from 0x080097dc */

undefined1 Link_GetMyAddr(int param_1)

{
  return *(undefined1 *)(param_1 + 0x3d);
}

// ===== 0000b18c Link_PutByte

/* fuzzy 0.90 from 0x080097e2 */

undefined1 * Link_PutByte(undefined4 param_1,int param_2,undefined1 *param_3)

{
  undefined1 *puVar1;
  
  *param_3 = (char)param_2;
  puVar1 = param_3 + 1;
  if (param_2 == 0xaa) {
    *puVar1 = 0xaa;
    puVar1 = param_3 + 2;
  }
  return puVar1;
}

// ===== 0000b19a Link_EncodeFrame

undefined8 Link_EncodeFrame(undefined4 param_1,char *param_2,undefined1 *param_3)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  char cVar5;
  
  cVar5 = *param_2;
  bVar1 = param_2[1];
  *param_3 = 0xaa;
  uVar2 = Link_PutByte(param_1,bVar1 & 0xf | cVar5 << 4,param_3 + 1);
  uVar2 = Link_PutByte(param_1,param_2[2],uVar2);
  cVar5 = (bVar1 & 0xf | cVar5 << 4) + param_2[2];
  for (uVar4 = 0; uVar4 < (byte)param_2[2]; uVar4 = uVar4 + 1) {
    cVar5 = cVar5 + param_2[uVar4 + 4];
    uVar2 = Link_PutByte(param_1,param_2[uVar4 + 4],uVar2);
  }
  iVar3 = Link_PutByte(param_1,cVar5,uVar2);
  return CONCAT44(param_3,iVar3 - (int)param_3);
}

// ===== 0000b1f8 Link_ParseByte

/* fuzzy 0.73 from 0x08009860 */

undefined8 Link_ParseByte(undefined1 *param_1,uint param_2)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  undefined1 *local_18;
  
  local_18 = (undefined1 *)0x0;
  pbVar3 = param_1 + 0x34;
  if (param_2 == 0xaa) {
    iVar4 = (byte)param_1[0x3e] + 1;
    param_1[0x3e] = (char)iVar4;
    if (iVar4 * -0x80000000 < 0) {
      return 0;
    }
  }
  else {
    if ((int)((uint)(byte)param_1[0x3e] << 0x1f) < 0) {
      *pbVar3 = 1;
    }
    param_1[0x3e] = 0;
  }
  bVar2 = *pbVar3;
  if (bVar2 == 0) goto LAB_0000b288;
  cVar1 = (char)param_2;
  if (bVar2 == 2) {
    *(undefined4 *)(param_1 + 0x38) = 0;
    param_1[2] = cVar1;
    param_1[0x3c] = param_1[0x3c] + cVar1;
    bVar2 = 3;
    goto LAB_0000b282;
  }
  if (bVar2 < 2) {
    uVar5 = param_2 & 0xf;
    if ((uVar5 == (byte)param_1[0x3d]) || (uVar5 == 0)) {
      *pbVar3 = 2;
      param_1[1] = (char)uVar5;
      *param_1 = (char)(param_2 >> 4);
      param_1[0x3c] = cVar1;
      goto LAB_0000b288;
    }
  }
  else if (bVar2 == 4) {
    if (param_2 == (byte)param_1[0x3c]) {
      bVar2 = 5;
      goto LAB_0000b282;
    }
  }
  else if (bVar2 < 4) {
    param_1[*(int *)(param_1 + 0x38) + 4] = cVar1;
    param_1[0x3c] = param_1[0x3c] + cVar1;
    iVar4 = *(int *)(param_1 + 0x38);
    *(uint *)(param_1 + 0x38) = iVar4 + 1U;
    if (iVar4 + 1U < (uint)(byte)param_1[2]) goto LAB_0000b288;
    bVar2 = 4;
LAB_0000b282:
    *pbVar3 = bVar2;
    goto LAB_0000b288;
  }
  *pbVar3 = 0;
LAB_0000b288:
  if (*pbVar3 == 5) {
    *pbVar3 = 0;
    local_18 = param_1;
  }
  return CONCAT44(local_18,local_18);
}

// ===== 0000b298 frag_0000b298

/* compiler fragment; callers:  */

undefined4 frag_0000b298(void)

{
  undefined4 unaff_r7;
  
  frag_0000b170(DAT_0000b2f4,0);
  return unaff_r7;
}

// ===== 0000b2a4 HostLink_HandleFrame_frag_0000b2a4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* compiler fragment; callers: HostLink_HandleFrame */

uint HostLink_HandleFrame_frag_0000b2a4(void)

{
  uint uVar1;
  
  if ((((_Reserved1 & 3) != 0) || ((int)_Reserved1 < 0)) ||
     (uVar1 = _Reserved1, DAT_0000b2f8 <= (int)_Reserved1)) {
    uVar1 = 0;
  }
  return uVar1;
}

// ===== 0000b2ba HostLink_Send

/* exact 1.00 from 0x08009392 */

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

// ===== 0000b2e0 Boot_EnterBootloader

/* fuzzy 0.76 from 0x080093e6 */

void Boot_EnterBootloader(void)

{
  disableIRQinterrupts();
  DataSynchronizationBarrier(0xf);
  *DAT_0000b300 = DAT_0000b2fc;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0000b304 HostLink_HandleFrame

/* fuzzy 0.83 from 0x080093f6 */

undefined4 HostLink_HandleFrame(undefined1 *param_1)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  char *pcVar5;
  undefined2 *puVar6;
  char cVar7;
  undefined1 uVar8;
  undefined2 uVar9;
  uint uVar10;
  int iVar11;
  undefined1 *puVar12;
  
  puVar3 = DAT_0000b62c;
  cVar7 = param_1[4];
  puVar12 = DAT_0000b62c + 0x21;
  DAT_0000b62c[0x34] = cVar7;
  puVar4 = DAT_0000b630;
  uVar8 = 0;
  if (cVar7 == '\0') {
    puVar3[4] = 1;
    puVar3[5] = 1;
    puVar3[2] = 2;
    goto LAB_0000b650;
  }
  if (cVar7 == -0x54) {
    *DAT_0000b630 = param_1[5];
    puVar4[1] = param_1[6];
    puVar4[2] = param_1[7];
    puVar4[3] = param_1[8];
    puVar4[4] = param_1[9];
    puVar4[5] = param_1[10];
    *(short *)(puVar4 + 8) = (short)DAT_0000b69c;
    uVar9 = Calib_Checksum();
    *DAT_0000b6b4 = uVar9;
    SelfTest_frag_0000655e();
    iVar11 = SelfTest_frag_0000656a();
    if (iVar11 == 0) {
      puVar3[5] = 0xff;
    }
    else {
      puVar3[5] = 0;
    }
    puVar3[4] = 0xad;
    puVar3[2] = 2;
    goto LAB_0000b650;
  }
  if (cVar7 == -0x30) {
    Gpio_WriteOutputIO(0,7,0);
    Link_SetMyAddr(DAT_0000b698,0);
    return 0;
  }
  if (cVar7 == -0x2e) {
    iVar11 = HostLink_HandleFrame_frag_00008db6(0,0xc);
    if (iVar11 == 0) {
      return 0;
    }
    iVar11 = Link_GetMyAddr(DAT_0000b698);
    if (iVar11 != 0) {
      return 0;
    }
    Link_SetMyAddr(DAT_0000b698,param_1[5]);
    iVar11 = HostLink_HandleFrame_frag_0000b2a4();
    puVar3[4] = 0xd3;
    puVar3[5] = 1;
    puVar3[6] = 0x4e;
    puVar3[7] = 0x4e;
    puVar3[8] = 0x58;
    puVar3[9] = 0x53;
    puVar3[10] = 0x4c;
    puVar3[0xb] = 0x41;
    puVar3[0xc] = 0x56;
    puVar3[0xd] = 0x45;
    puVar3[0xe] = 0x50;
    puVar3[0xf] = *(undefined1 *)(iVar11 + 0xc);
    puVar3[0x10] = *(undefined1 *)(iVar11 + 0xd);
    puVar3[0x11] = *(undefined1 *)(iVar11 + 0xe);
    puVar3[0x12] = *(undefined1 *)(iVar11 + 0xf);
    puVar3[0x13] = *(undefined1 *)(iVar11 + 0x10);
    puVar3[0x14] = *(undefined1 *)(iVar11 + 0x11);
    puVar3[0x15] = *(undefined1 *)(iVar11 + 0x12);
    puVar3[0x16] = *(undefined1 *)(iVar11 + 0x13);
    puVar3[0x17] = 1;
    puVar3[0x18] = 2;
    puVar3[0x19] = 0;
    puVar3[0x1a] = 7;
    puVar3[0x1b] = 0;
    if (*(ushort *)(puVar4 + 10) == DAT_0000b69c) {
      puVar3[0x1c] = 0;
    }
    else {
      puVar3[0x1c] = 0xff;
    }
    puVar3[0x1d] = *puVar4;
    puVar3[0x1e] = puVar4[1];
    puVar3[0x1f] = puVar4[2];
    puVar3[0x20] = puVar4[3];
    *puVar12 = puVar4[4];
    puVar3[0x22] = puVar4[5];
LAB_0000b49e:
    cVar7 = '\x1f';
  }
  else {
    if (cVar7 == -0x2c) {
      uVar10 = Link_GetMyAddr(DAT_0000b698);
      pcVar5 = DAT_0000b6a0;
      if (uVar10 != (byte)param_1[1]) {
        return 0;
      }
      uVar1 = param_1[5];
      *DAT_0000b6a0 = param_1[8];
      pcVar5[1] = param_1[9];
      bVar2 = param_1[0xb];
      *(ushort *)(pcVar5 + 4) = (ushort)bVar2;
      *(ushort *)(pcVar5 + 4) = CONCAT11(bVar2,param_1[10]);
      bVar2 = param_1[7];
      *(ushort *)(pcVar5 + 2) = (ushort)bVar2;
      *(ushort *)(pcVar5 + 2) = CONCAT11(bVar2,param_1[6]);
      iVar11 = DAT_0000b6a4;
      if ((((*(char *)(DAT_0000b6a4 + 2) != *pcVar5) || (*(char *)(DAT_0000b6a4 + 3) != pcVar5[1]))
          || ((int)*(short *)(DAT_0000b6a4 + 0x26) != (uint)*(ushort *)(pcVar5 + 4))) ||
         (*(short *)(DAT_0000b6a4 + 0x24) != *(short *)(pcVar5 + 2))) {
        Settings_Load();
        *(char *)(iVar11 + 2) = *pcVar5;
        *(char *)(iVar11 + 3) = pcVar5[1];
        *(undefined2 *)(iVar11 + 0x26) = *(undefined2 *)(pcVar5 + 4);
        *(undefined2 *)(iVar11 + 0x24) = *(undefined2 *)(pcVar5 + 2);
        *(short *)(iVar11 + 0x28) = (short)DAT_0000b6a8;
        uVar9 = Settings_Checksum();
        *(undefined2 *)(iVar11 + 0x2a) = uVar9;
        Settings_frag_00006638();
      }
      puVar6 = DAT_0000b6ac;
      if (*pcVar5 == '\x05') {
        iVar11 = SelfTest_IsBusy();
        if (iVar11 == 0) {
          if (*(char *)(puVar6 + 2) == '\0') {
            SelfTest_Request();
            uVar8 = 1;
          }
          else {
            uVar8 = 0xff;
          }
        }
        else {
          uVar8 = SelfTest_Result();
        }
      }
      else {
        iVar11 = SelfTest_IsBusy();
        if (iVar11 != 0) {
          SelfTest_Cancel();
        }
      }
      *puVar3 = param_1[1];
      puVar3[1] = *param_1;
      puVar3[4] = 0xd5;
      iVar11 = Channel_FillStatus(puVar3 + 5,uVar1);
      uVar10 = iVar11 + 1U & 0xff;
      puVar3[uVar10 + 4] = uVar8;
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = *(undefined1 *)(puVar6 + 2);
      uVar9 = *puVar6;
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = (char)uVar9;
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = (char)((ushort)uVar9 >> 8);
      uVar9 = puVar6[1];
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = (char)uVar9;
      uVar10 = uVar10 + 1 & 0xff;
      puVar3[uVar10 + 4] = (char)((ushort)uVar9 >> 8);
    }
    else {
      if (cVar7 == -0x20) {
        iVar11 = HostLink_HandleFrame_frag_0000b2a4();
        puVar3[4] = 0xe1;
        puVar3[5] = 0x4e;
        puVar3[6] = 0x58;
        puVar3[7] = 0x53;
        puVar3[8] = 0x4c;
        puVar3[9] = 0x41;
        puVar3[10] = 0x56;
        puVar3[0xb] = 0x45;
        puVar3[0xc] = 0x50;
        puVar3[0xd] = *(undefined1 *)(iVar11 + 0xc);
        puVar3[0xe] = *(undefined1 *)(iVar11 + 0xd);
        puVar3[0xf] = *(undefined1 *)(iVar11 + 0xe);
        puVar3[0x10] = *(undefined1 *)(iVar11 + 0xf);
        puVar3[0x11] = *(undefined1 *)(iVar11 + 0x10);
        puVar3[0x12] = *(undefined1 *)(iVar11 + 0x11);
        puVar3[0x13] = *(undefined1 *)(iVar11 + 0x12);
        puVar3[0x14] = *(undefined1 *)(iVar11 + 0x13);
        puVar3[0x15] = 1;
        puVar3[0x16] = 2;
        puVar3[0x17] = 0;
        puVar3[0x18] = 7;
        puVar3[0x19] = 0x4e;
        puVar3[0x1a] = 0x58;
        puVar3[0x1b] = 0x53;
        puVar3[0x1c] = 0x4c;
        puVar3[0x1d] = 0x41;
        puVar3[0x1e] = 0x56;
        puVar3[0x1f] = 0x45;
        puVar3[0x20] = 0x50;
        *puVar12 = 0;
        puVar3[0x22] = 0;
        goto LAB_0000b49e;
      }
      if (cVar7 == -0x10) {
        Safety_AllOff();
        do {
        } while (*DAT_0000b6b0 < *DAT_0000b6b0 + 100);
        Boot_EnterBootloader();
        return 0;
      }
      if (cVar7 != -2) {
        return 0;
      }
      puVar3[4] = 0xff;
      uVar10 = SelfTest_Command(param_1[5],puVar3 + 5);
    }
    cVar7 = (char)uVar10 + '\x01';
  }
  puVar3[2] = cVar7;
LAB_0000b650:
  puVar3[1] = *param_1;
  uVar8 = Link_GetMyAddr(DAT_0000b698);
  *puVar3 = uVar8;
  uVar8 = Link_EncodeFrame(DAT_0000b698,puVar3,puVar3 + 0x38);
  HostLink_Send(puVar3 + 0x38,uVar8);
  if (puVar3[0x34] == -0x2e) {
    do {
    } while (*DAT_0000b6b0 < *DAT_0000b6b0 + 0x32);
    Gpio_WriteOutputIO(0,7,1);
  }
  return 1;
}

