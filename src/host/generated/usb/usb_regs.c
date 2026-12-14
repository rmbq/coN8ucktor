/*
 * generated/usb/usb_regs.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801f544 .. 0x0801f7e4
 */
#include "ghidra_types.h"

// ===== 0801f544 USB_SIL_Init

/* ISTR = 0, CNTR = 0xBF00 */

undefined4 USB_SIL_Init(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0801f558;
  DAT_0801f558[1] = 0;
  *DAT_0801f55c = 0xbf00;
  *puVar1 = 0xbf00;
  return 0;
}

// ===== 0801f560 USB_SIL_Write

undefined4 USB_SIL_Write(uint param_1,undefined4 param_2,undefined2 param_3)

{
  undefined4 uVar1;
  
  uVar1 = GetEPTxAddr(param_1 & 0x7f);
  UserToPMABufferCopy(param_2,uVar1,param_3);
  SetEPTxCount(param_1 & 0x7f,param_3);
  return 0;
}

// ===== 0801f58a USB_SIL_Read

undefined4 USB_SIL_Read(uint param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = GetEPRxCount(param_1 & 0x7f);
  uVar2 = GetEPRxAddr(param_1 & 0x7f);
  PMAToUserBufferCopy(param_2,uVar2,uVar1);
  return uVar1;
}

// ===== 0801f5b0 SetISTR

void SetISTR(undefined4 param_1)

{
  *DAT_0801f7c0 = param_1;
  return;
}

// ===== 0801f5b8 SetBTABLE

void SetBTABLE(uint param_1)

{
  *DAT_0801f7c4 = param_1 & 0xfff8;
  return;
}

// ===== 0801f5c6 SetEPType

void SetEPType(int param_1,uint param_2)

{
  *(uint *)(DAT_0801f7c8 + param_1 * 4) = param_2 | *(uint *)(DAT_0801f7c8 + param_1 * 4) & 0x898f;
  return;
}

// ===== 0801f5e0 SetEPTxStatus

void SetEPTxStatus(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(uint *)(DAT_0801f7c8 + param_1 * 4) & 0x8fbf;
  if (param_2 << 0x1b < 0) {
    uVar1 = uVar1 ^ 0x10;
  }
  if (param_2 << 0x1a < 0) {
    uVar1 = uVar1 ^ 0x20;
  }
  *(uint *)(DAT_0801f7c8 + param_1 * 4) = uVar1 | 0x8080;
  return;
}

// ===== 0801f610 SetEPRxStatus

void SetEPRxStatus(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(uint *)(DAT_0801f7c8 + param_1 * 4) & 0xbf8f;
  if (param_2 << 0x13 < 0) {
    uVar1 = uVar1 ^ 0x1000;
  }
  if (param_2 << 0x12 < 0) {
    uVar1 = uVar1 ^ 0x2000;
  }
  *(uint *)(DAT_0801f7c8 + param_1 * 4) = uVar1 | 0x8080;
  return;
}

// ===== 0801f640 SetEPTxValid

void SetEPTxValid(int param_1)

{
  *(uint *)(DAT_0801f7c8 + param_1 * 4) =
       *(uint *)(DAT_0801f7c8 + param_1 * 4) & 0x8fbf ^ 0x30 | 0x8080;
  return;
}

// ===== 0801f660 SetEPRxValid

void SetEPRxValid(int param_1)

{
  *(uint *)(DAT_0801f7c8 + param_1 * 4) =
       *(uint *)(DAT_0801f7c8 + param_1 * 4) & 0xbf8f ^ 0x3000 | 0x8080;
  return;
}

// ===== 0801f680 ClearEP_KIND

void ClearEP_KIND(int param_1)

{
  *(uint *)(DAT_0801f7c8 + param_1 * 4) = *(uint *)(DAT_0801f7c8 + param_1 * 4) & 0x8e8f | 0x8080;
  return;
}

// ===== 0801f69c ClearDTOG_RX

void ClearDTOG_RX(int param_1)

{
  if (*(int *)(DAT_0801f7c8 + param_1 * 4) << 0x11 < 0) {
    *(uint *)(DAT_0801f7c8 + param_1 * 4) = *(uint *)(DAT_0801f7c8 + param_1 * 4) & 0x8f8f | 0xc080;
  }
  return;
}

// ===== 0801f6c0 ClearDTOG_TX

void ClearDTOG_TX(int param_1)

{
  if (*(int *)(DAT_0801f7c8 + param_1 * 4) << 0x19 < 0) {
    *(uint *)(DAT_0801f7c8 + param_1 * 4) = *(uint *)(DAT_0801f7c8 + param_1 * 4) & 0x8f8f | 0x80c0;
  }
  return;
}

// ===== 0801f6e4 SetEPTxAddr

void SetEPTxAddr(int param_1,uint param_2)

{
  *(uint *)(&DAT_40006000 + ((*DAT_0801f7c4 & 0xffff) + param_1 * 8) * 2) = param_2 & 0xfffffffe;
  return;
}

// ===== 0801f702 SetEPRxAddr

void SetEPRxAddr(int param_1,uint param_2)

{
  *(uint *)(DAT_0801f7cc + ((*DAT_0801f7c4 & 0xffff) + param_1 * 8) * 2) = param_2 & 0xfffffffe;
  return;
}

// ===== 0801f71e GetEPTxAddr

uint GetEPTxAddr(int param_1)

{
  return *(uint *)(&DAT_40006000 + ((*DAT_0801f7c4 & 0xffff) + param_1 * 8) * 2) & 0xffff;
}

// ===== 0801f73a GetEPRxAddr

uint GetEPRxAddr(int param_1)

{
  return *(uint *)(DAT_0801f7cc + ((*DAT_0801f7c4 & 0xffff) + param_1 * 8) * 2) & 0xffff;
}

// ===== 0801f754 SetEPTxCount

void SetEPTxCount(int param_1,undefined4 param_2)

{
  *(undefined4 *)(DAT_0801f7d0 + ((*DAT_0801f7c4 & 0xffff) + param_1 * 8) * 2) = param_2;
  return;
}

// ===== 0801f76c SetEPRxCount

void SetEPRxCount(int param_1,uint param_2)

{
  ushort uVar1;
  uint *puVar2;
  
  puVar2 = (uint *)(DAT_0801f7d4 + ((*DAT_0801f7c4 & 0xffff) + param_1 * 8) * 2);
  if ((int)param_2 < 0x3f) {
    uVar1 = (ushort)(param_2 >> 1);
    if ((int)(param_2 << 0x1f) < 0) {
      uVar1 = uVar1 + 1;
    }
    *puVar2 = (uint)uVar1 << 10;
    return;
  }
  uVar1 = (ushort)(param_2 >> 5);
  if ((param_2 & 0x1f) == 0) {
    uVar1 = uVar1 - 1;
  }
  *puVar2 = (uint)uVar1 << 10 | 0x8000;
  return;
}

// ===== 0801f7a8 GetEPRxCount

uint GetEPRxCount(int param_1)

{
  return *(uint *)(DAT_0801f7d4 + ((*DAT_0801f7c4 & 0xffff) + param_1 * 8) * 2) & 0x3ff;
}

// ===== 0801f7d8 ByteSwap

uint ByteSwap(uint param_1)

{
  return (param_1 & 0xff) << 8 | param_1 >> 8;
}

