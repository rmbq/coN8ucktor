/*
 * generated/usb/usb_pwr.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802c466 .. 0x0802c988
 */
#include "ghidra_types.h"

// ===== 0802c466 HID_Reset

/* endpoint setup after USB reset */

undefined4 HID_Reset(void)

{
  int *piVar1;
  undefined4 unaff_r7;
  
  piVar1 = DAT_0802c634;
  *(undefined1 *)(*DAT_0802c634 + 10) = 0;
  *(undefined1 *)(*piVar1 + 0xb) = 0;
  *(undefined1 *)(*piVar1 + 9) = *(undefined1 *)(DAT_0802c63c + 7);
  SetBTABLE(0);
  SetEPType(0,0x200);
  SetEPTxStatus(0,0x10);
  SetEPRxAddr(0,0x18);
  SetEPTxAddr(0,0x58);
  ClearEP_KIND(0);
  SetEPRxCount(0,*(undefined1 *)(DAT_0802c640 + 0x2c));
  SetEPRxValid(0);
  SetEPType(1,0x600);
  SetEPTxAddr(1,0x100);
  SetEPRxAddr(1,0x104);
  SetEPTxCount(1,0x40);
  SetEPRxCount(1,0x40);
  SetEPRxStatus(1,0x3000);
  SetEPTxStatus(1,0x20);
  SetDeviceAddress(0);
  *DAT_0802c638 = 1;
  return unaff_r7;
}

// ===== 0802c668 PowerOn

/* usb_pwr.c */

longlong PowerOn(void)

{
  undefined4 *puVar1;
  undefined2 *puVar2;
  uint in_r3;
  
  USB_Cable_Config(1);
  puVar1 = DAT_0802c7b4;
  *DAT_0802c7b4 = 1;
  puVar2 = DAT_0802c7b8;
  *DAT_0802c7b8 = 0;
  *puVar1 = 0;
  SetISTR(0);
  *puVar2 = 0x1c00;
  *puVar1 = 0x1c00;
  return (ulonglong)in_r3 << 0x20;
}

// ===== 0802c692 Suspend

/* usb_pwr.c */

void Suspend(void)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  iVar2 = DAT_0802c7bc;
  puVar1 = DAT_0802c7b4;
  uVar4 = *DAT_0802c7b4;
  for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1) {
    *(uint *)(iVar2 + uVar3 * 4) = *(uint *)(DAT_0802c7c0 + uVar3 * 4) & 0xffff;
  }
  *puVar1 = uVar4 & 0xffff | 0x400;
  uVar3 = uVar4 & 0xffff | 0x401;
  *puVar1 = uVar3;
  uVar3 = uVar3 & 0xfffe;
  *puVar1 = uVar3;
  do {
  } while (-1 < (int)(puVar1[1] << 0x15));
  puVar1[1] = 0xfbff;
  iVar2 = DAT_0802c7c0;
  for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1) {
    *(uint *)(iVar2 + uVar4 * 4) = *(uint *)(DAT_0802c7bc + uVar4 * 4) & 0xffff;
  }
  *puVar1 = uVar3 | 8;
  *puVar1 = *puVar1 & 0xffff | 4;
  return;
}

// ===== 0802c702 Resume_Init

/* usb_pwr.c */

void Resume_Init(void)

{
  uint *puVar1;
  
  puVar1 = DAT_0802c7b4;
  *DAT_0802c7b4 = *DAT_0802c7b4 & 0xfffb;
  *puVar1 = 0xbf00;
  return;
}

// ===== 0802c718 Resume

/* usb_pwr.c state machine */

void Resume(int param_1)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_0802c7c4;
  if (param_1 != 7) {
    *DAT_0802c7c4 = (char)param_1;
  }
  switch(*puVar1) {
  case 0:
    if (*(int *)(puVar1 + 4) == 0) {
      Resume_Init();
      *puVar1 = 6;
      return;
    }
    *puVar1 = 5;
    return;
  case 1:
    Resume_Init();
    *puVar1 = 4;
    *(undefined4 *)(puVar1 + 4) = 1;
    return;
  case 2:
    puVar1[1] = 2;
    *puVar1 = 3;
    return;
  case 3:
    puVar1[1] = puVar1[1] + -1;
    if (puVar1[1] == '\0') {
      *puVar1 = 4;
      return;
    }
    break;
  case 4:
    *DAT_0802c7b4 = *DAT_0802c7b4 & 0xffff | 0x10;
    *puVar1 = 5;
    puVar1[1] = 10;
    return;
  case 5:
    puVar1[1] = puVar1[1] + -1;
    if (puVar1[1] == '\0') {
      *DAT_0802c7b4 = *DAT_0802c7b4 & 0xffef;
      *puVar1 = 6;
      *(undefined4 *)(puVar1 + 4) = 0;
      return;
    }
    break;
  default:
    *puVar1 = 6;
  }
  return;
}

