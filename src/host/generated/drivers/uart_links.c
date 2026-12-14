/*
 * generated/drivers/uart_links.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801af78 .. 0x0801b2f4
 */
#include "ghidra_types.h"

// ===== 0801af78 PcUart_Init

/* USART1 + DMA init */

void PcUart_Init(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  RCC_AHBPeriphClockCmd(1);
  iVar1 = DAT_0801b2bc;
  DMA_DeInit(DAT_0801b2bc);
  uVar2 = DAT_0801b2c0;
  local_38 = DAT_0801b2c0;
  local_34 = 1;
  local_30 = 0x10;
  local_2c = 4;
  local_28 = 0;
  local_24 = 0x80;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  DMA_Init(iVar1,&local_38);
  *(undefined4 *)(iVar1 + 4) = 0;
  uVar3 = DAT_0801b2c4;
  DMA_DeInit(DAT_0801b2c4);
  local_38 = uVar2;
  local_34 = DAT_0801b2c8;
  local_30 = 0;
  local_2c = 0x100;
  local_28 = 0;
  local_24 = 0x80;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0x20;
  local_14 = 0x1000;
  local_10 = 0;
  DMA_Init(uVar3,&local_38);
  DMA_Cmd(uVar3,1);
  return;
}

// ===== 0801b004 SlaveUart_Init

/* USART3 + DMA init */

void SlaveUart_Init(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  RCC_AHBPeriphClockCmd(1);
  iVar1 = DAT_0801b2cc;
  DMA_DeInit(DAT_0801b2cc);
  uVar2 = DAT_0801b2d0;
  local_38 = DAT_0801b2d0;
  local_34 = 1;
  local_30 = 0x10;
  local_2c = 4;
  local_28 = 0;
  local_24 = 0x80;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  DMA_Init(iVar1,&local_38);
  *(undefined4 *)(iVar1 + 4) = 0;
  uVar3 = DAT_0801b2d4;
  DMA_DeInit(DAT_0801b2d4);
  local_38 = uVar2;
  local_34 = DAT_0801b2d8;
  local_30 = 0;
  local_2c = 0x100;
  local_28 = 0;
  local_24 = 0x80;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0x20;
  local_14 = 0x1000;
  local_10 = 0;
  DMA_Init(uVar3,&local_38);
  DMA_Cmd(uVar3,1);
  return;
}

// ===== 0801b090 PcUart_GpioInit

/* USART1 pins */

void PcUart_GpioInit(void)

{
  undefined4 uVar1;
  undefined2 local_20;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined4 local_1c;
  undefined4 local_18;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  
  RCC_APB2PeriphClockCmd(4,1);
  RCC_APB2PeriphClockCmd(0x4000,1);
  RCC_APB2PeriphClockCmd(1);
  uVar1 = DAT_0801b2dc;
  local_20 = 0x400;
  local_1e = 3;
  local_1d = 4;
  GPIO_Init(DAT_0801b2dc,&local_20);
  local_20 = 0x200;
  local_1e = 3;
  local_1d = 0x18;
  GPIO_Init(uVar1,&local_20);
  uVar1 = DAT_0801b2e0;
  USART_DeInit(DAT_0801b2e0);
  PcUart_Init();
  local_1c = 0x1c200;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  local_12 = 0xc;
  USART_Init(uVar1,&local_1c);
  USART_DMACmd(uVar1,0x80,1);
  USART_DMACmd(uVar1,0x40,1);
  USART_Cmd(uVar1,1);
  return;
}

// ===== 0801b134 SlaveUart_GpioInit

/* USART3 pins */

void SlaveUart_GpioInit(void)

{
  undefined4 uVar1;
  undefined2 local_20;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined4 local_1c;
  undefined4 local_18;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  
  RCC_APB2PeriphClockCmd(8,1);
  RCC_APB1PeriphClockCmd(0x40000,1);
  RCC_APB2PeriphClockCmd(1);
  uVar1 = DAT_0801b2e4;
  local_20 = 0x800;
  local_1e = 3;
  local_1d = 0x48;
  GPIO_Init(DAT_0801b2e4,&local_20);
  local_20 = 0x400;
  local_1e = 3;
  local_1d = 0x18;
  GPIO_Init(uVar1,&local_20);
  uVar1 = DAT_0801b2e8;
  USART_DeInit(DAT_0801b2e8);
  SlaveUart_Init();
  local_1c = 0x1c200;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  local_12 = 0xc;
  USART_Init(uVar1,&local_1c);
  USART_DMACmd(uVar1,0x80,1);
  USART_DMACmd(uVar1,0x40,1);
  USART_Cmd(uVar1,1);
  return;
}

// ===== 0801b1d8 SlaveLink_DmaSend

/* start USART3 TX DMA */

void SlaveLink_DmaSend(uint param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_0801b2cc;
  DMA_Cmd(DAT_0801b2cc,0);
  DMA_ClearFlag(0x10);
  puVar1[1] = param_2;
  puVar1[3] = param_1;
  *puVar1 = *puVar1 | 1;
  return;
}

// ===== 0801b1fc SlaveLink_RxReady

/* parse USART3 RX ring, returns 1 on a frame */

longlong SlaveLink_RxReady(void)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  uint in_r3;
  int iVar4;
  
  puVar1 = DAT_0801b2ec;
  if (*DAT_0801b2d4 << 0x1f < 0) {
    iVar4 = DAT_0801b2d4[1];
    if (DAT_0801b2ec[1] == iVar4) {
      while( true ) {
        puVar2 = (undefined1 *)*puVar1;
        if (puVar2 == (undefined1 *)((int)puVar1 + (0x108 - iVar4))) break;
        *puVar1 = puVar2 + 1;
        iVar3 = SlaveLink_FeedByte(*puVar2);
        if ((undefined4 *)*puVar1 == puVar1 + 0x42) {
          *puVar1 = puVar1 + 2;
        }
        if (iVar3 != 0) {
          return CONCAT44(in_r3,1);
        }
      }
    }
    else {
      DAT_0801b2ec[1] = iVar4;
    }
  }
  return (ulonglong)in_r3 << 0x20;
}

// ===== 0801b24c PcUart_DmaSend

/* start USART1 TX DMA */

void PcUart_DmaSend(uint param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_0801b2bc;
  DMA_Cmd(DAT_0801b2bc,0);
  DMA_ClearFlag(0x1000);
  puVar1[1] = param_2;
  puVar1[3] = param_1;
  *puVar1 = *puVar1 | 1;
  return;
}

// ===== 0801b272 PcUart_PollRx

/* drain USART1 RX ring (PC serial link) */

int * PcUart_PollRx(void)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int *in_r3;
  int iVar3;
  
  puVar1 = DAT_0801b2f0;
  if (-1 < *DAT_0801b2c4 << 0x1f) {
    return DAT_0801b2c4;
  }
  iVar3 = DAT_0801b2c4[1];
  if (DAT_0801b2f0[1] == iVar3) {
    while( true ) {
      puVar2 = (undefined1 *)*puVar1;
      if (puVar2 == (undefined1 *)((int)puVar1 + (0x108 - iVar3))) break;
      *puVar1 = puVar2 + 1;
      PcUart_HandleByte(*puVar2);
      if ((undefined4 *)*puVar1 == puVar1 + 0x42) {
        *puVar1 = puVar1 + 2;
      }
    }
  }
  else {
    DAT_0801b2f0[1] = iVar3;
  }
  return in_r3;
}

// ===== 0801b27c PcUart_PollRx_body

undefined4 PcUart_PollRx_body(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  
  puVar1 = DAT_0801b2f0;
  iVar3 = *(int *)(param_1 + 4);
  if (DAT_0801b2f0[1] == iVar3) {
    while( true ) {
      puVar2 = (undefined1 *)*puVar1;
      if (puVar2 == (undefined1 *)((int)puVar1 + (0x108 - iVar3))) break;
      *puVar1 = puVar2 + 1;
      PcUart_HandleByte(*puVar2);
      if ((undefined4 *)*puVar1 == puVar1 + 0x42) {
        *puVar1 = puVar1 + 2;
      }
    }
  }
  else {
    DAT_0801b2f0[1] = iVar3;
  }
  return param_4;
}

