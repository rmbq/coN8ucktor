/*
 * usb/usb_device.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 0002bcc0 USBD_Init

/* USB device library */

undefined8
USBD_Init(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 unaff_r4;
  undefined2 local_18;
  short local_16;
  
  local_18 = (undefined2)unaff_r4;
  local_16 = (short)((uint)unaff_r4 >> 0x10);
  USB_OTG_BSP_Init();
  *(undefined4 *)(param_1 + 0x644) = param_4;
  *(undefined4 *)(param_1 + 0x648) = param_5;
  *(undefined4 *)(param_1 + 0x64c) = param_3;
  DCD_Init(param_1,param_2);
  (*(code *)**(undefined4 **)(param_1 + 0x648))();
  *(undefined1 *)(param_1 + 0x121) = 0;
  uVar1 = DAT_0002d680;
  local_16 = 0x1e;
  local_18 = 0x113;
  enIrqRegistration(&local_18);
  uVar2 = (uint)local_16;
  if ((int)uVar2 < 0) {
    *(undefined1 *)((uVar2 & 0xf) + DAT_0002d68c + -4) = 0xf0;
  }
  else {
    *(int *)(DAT_0002d684 + (uVar2 >> 5) * 4) = 1 << (uVar2 & 0x1f);
    *(undefined1 *)(DAT_0002d688 + uVar2) = 0xf0;
  }
  uVar2 = (uint)local_16;
  if (-1 < (int)uVar2) {
    *(int *)(DAT_0002d690 + (uVar2 >> 5) * 4) = 1 << (uVar2 & 0x1f);
  }
  return CONCAT44(uVar1,CONCAT22(local_16,local_18));
}

// ===== 0002bcf8 USBD_SetupStage

/* USB device library */

longlong USBD_SetupStage(undefined4 param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  uint local_10;
  undefined4 uStack_c;
  
  local_10 = param_3;
  uStack_c = param_4;
  USBD_ParseSetupRequest(param_1,&local_10);
  if ((local_10 & 0x1f) == 0) {
    USBD_StdDevReq(param_1,&local_10);
  }
  else if ((local_10 & 0x1f) == 2) {
    USBD_StdEPReq(param_1,&local_10);
  }
  else if ((local_10 & 0x1f) < 2) {
    USBD_StdItfReq(param_1,&local_10);
  }
  else {
    USBD_frag_0002c0d6(param_1,local_10 & 0x80);
  }
  return (ulonglong)local_10 << 0x20;
}

// ===== 0002bd44 USBD_DataOutStage

/* USB device library */

undefined4 USBD_DataOutStage(int param_1,int param_2)

{
  uint uVar1;
  code *pcVar2;
  uint uVar3;
  
  if (param_2 == 0) {
    if (*(char *)(param_1 + 0x121) == '\x03') {
      uVar3 = *(uint *)(param_1 + 0x3b4);
      if (uVar3 < *(uint *)(param_1 + 0x3c8)) {
        uVar1 = *(uint *)(param_1 + 0x3c8) - uVar3;
        *(uint *)(param_1 + 0x3c8) = uVar1;
        if (*(char *)(param_1 + 3) == '\x01') {
          *(uint *)(param_1 + 0x3b8) = *(int *)(param_1 + 0x3b8) + uVar3;
        }
        if (uVar1 < uVar3) {
          uVar3 = uVar1;
        }
        USBD_DataOutStage_frag_0002db00(param_1,*(undefined4 *)(param_1 + 0x3b8),uVar3 & 0xffff);
      }
      else {
        *(undefined4 *)(param_1 + 0x3c8) = 0;
        pcVar2 = *(code **)(*(int *)(param_1 + 0x644) + 0x10);
        if ((pcVar2 != (code *)0x0) && (*(char *)(param_1 + 0x122) == '\x03')) {
          (*pcVar2)(param_1);
        }
        USBD_frag_0002db10(param_1);
      }
    }
  }
  else {
    pcVar2 = *(code **)(*(int *)(param_1 + 0x644) + 0x18);
    if ((pcVar2 != (code *)0x0) && (*(char *)(param_1 + 0x122) == '\x03')) {
      (*pcVar2)(param_1);
    }
  }
  return 0;
}

// ===== 0002bdbe USBD_DataInStage

/* USB device library */

undefined4 USBD_DataInStage(int param_1,int param_2)

{
  uint uVar1;
  code *pcVar2;
  uint uVar3;
  
  if (param_2 == 0) {
    if (*(char *)(param_1 + 0x121) == '\x02') {
      uVar1 = *(uint *)(param_1 + 0x134);
      if (uVar1 < *(uint *)(param_1 + 0x148)) {
        uVar3 = *(uint *)(param_1 + 0x148) - uVar1;
        *(uint *)(param_1 + 0x148) = uVar3;
        if (*(char *)(param_1 + 3) == '\x01') {
          *(uint *)(param_1 + 0x138) = *(int *)(param_1 + 0x138) + uVar1;
        }
        USBD_DataInStage_frag_0002daf0(param_1,*(undefined4 *)(param_1 + 0x138),uVar3 & 0xffff);
      }
      else {
        uVar3 = *(uint *)(param_1 + 0x14c);
        if (((uVar3 == uVar1 * (uVar3 / uVar1)) && (uVar1 <= uVar3)) &&
           (uVar3 < *(uint *)(param_1 + 0x150))) {
          USBD_DataInStage_frag_0002daf0(param_1,0);
          *(undefined4 *)(param_1 + 0x150) = 0;
        }
        else {
          pcVar2 = *(code **)(*(int *)(param_1 + 0x644) + 0xc);
          if ((pcVar2 != (code *)0x0) && (*(char *)(param_1 + 0x122) == '\x03')) {
            (*pcVar2)(param_1);
          }
          USBD_DataInStage_frag_0002db1a(param_1);
        }
      }
    }
    if (*(char *)(param_1 + 0x126) == '\x01') {
      *(undefined4 *)(*(int *)(param_1 + 0x10) + 4) = *DAT_0002be64;
      *(undefined1 *)(param_1 + 0x126) = 0;
    }
  }
  else {
    pcVar2 = *(code **)(*(int *)(param_1 + 0x644) + 0x14);
    if ((pcVar2 != (code *)0x0) && (*(char *)(param_1 + 0x122) == '\x03')) {
      (*pcVar2)(param_1);
    }
  }
  return 0;
}

// ===== 0002be68 USBD_Reset

/* USB device library */

undefined4 USBD_Reset(int param_1)

{
  DCD_EP_Open(param_1,0,0x40,0);
  DCD_EP_Open(param_1,0x80,0x40,0);
  *(undefined1 *)(param_1 + 0x122) = 1;
  (**(code **)(*(int *)(param_1 + 0x648) + 4))(*(undefined1 *)(param_1 + 2));
  return 0;
}

// ===== 0002be96 USBD_Suspend

/* USB device library */

undefined4 USBD_Suspend(int param_1)

{
  (**(code **)(*(int *)(param_1 + 0x648) + 0x10))();
  *(undefined1 *)(param_1 + 0x122) = *(undefined1 *)(param_1 + 0x123);
  *(undefined1 *)(param_1 + 0x122) = 3;
  return 0;
}

// ===== 0002beb4 USBD_Resume

/* USB device library */

longlong USBD_Resume(int param_1)

{
  uint unaff_r7;
  
  *(undefined1 *)(param_1 + 0x123) = *(undefined1 *)(param_1 + 0x122);
  *(undefined1 *)(param_1 + 0x122) = 4;
  (**(code **)(*(int *)(param_1 + 0x648) + 0xc))();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002bee2 USBD_StdDevReq_frag_0002bee2

/* compiler fragment; callers: USBD_StdDevReq */

undefined4 USBD_StdDevReq_frag_0002bee2(int param_1)

{
  (*(code *)**(undefined4 **)(param_1 + 0x644))();
  (**(code **)(*(int *)(param_1 + 0x648) + 8))();
  return 0;
}

// ===== 0002bef8 USBD_StdDevReq_frag_0002bef8

/* compiler fragment; callers: USBD_StdDevReq */

longlong USBD_StdDevReq_frag_0002bef8(int param_1)

{
  uint unaff_r7;
  
  (**(code **)(*(int *)(param_1 + 0x644) + 4))();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002bf06 frag_0002bf06

/* compiler fragment; callers:  */

longlong frag_0002bf06(int param_1)

{
  uint unaff_r7;
  
  (**(code **)(*(int *)(param_1 + 0x644) + 0x20))();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002bf14 frag_0002bf14

/* compiler fragment; callers:  */

longlong frag_0002bf14(int param_1)

{
  uint unaff_r7;
  
  (**(code **)(*(int *)(param_1 + 0x644) + 0x24))();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002bf22 frag_0002bf22

/* compiler fragment; callers:  */

undefined4 frag_0002bf22(int param_1)

{
  (**(code **)(*(int *)(param_1 + 0x648) + 0x14))();
  *(undefined1 *)(param_1 + 0x125) = 1;
  return 0;
}

// ===== 0002bf38 USBD_DevDisconnected

/* USB device library */

void USBD_DevDisconnected(int param_1)

{
  (**(code **)(*(int *)(param_1 + 0x648) + 0x18))();
  (**(code **)(*(int *)(param_1 + 0x644) + 4))(param_1,0);
  *(undefined1 *)(param_1 + 0x125) = 0;
  return;
}

// ===== 0002bf5e DCD_Init

/* USB device library */

undefined4 DCD_Init(int param_1)

{
  int iVar1;
  uint uVar2;
  
  USB_OTG_SelectCore();
  *(undefined1 *)(param_1 + 0x122) = 1;
  *(undefined1 *)(param_1 + 0x124) = 0;
  for (uVar2 = 0; uVar2 < *(byte *)(param_1 + 1); uVar2 = uVar2 + 1) {
    iVar1 = uVar2 * 0x28 + param_1;
    *(undefined1 *)(iVar1 + 0x12d) = 1;
    *(char *)(iVar1 + 300) = (char)uVar2;
    *(undefined1 *)(iVar1 + 0x12f) = 0;
    *(short *)(iVar1 + 0x132) = (short)uVar2;
    *(undefined4 *)(iVar1 + 0x134) = 0x40;
    *(undefined4 *)(iVar1 + 0x138) = 0;
    *(undefined4 *)(iVar1 + 0x140) = 0;
  }
  for (uVar2 = 0; uVar2 < *(byte *)(param_1 + 1); uVar2 = uVar2 + 1) {
    iVar1 = uVar2 * 0x28 + param_1;
    *(undefined1 *)(iVar1 + 0x3ad) = 0;
    *(undefined1 *)(iVar1 + 0x3af) = 0;
    *(char *)(iVar1 + 0x3ac) = (char)uVar2;
    *(undefined4 *)(iVar1 + 0x3b4) = 0x40;
    *(short *)(iVar1 + 0x3b2) = (short)uVar2;
    *(undefined4 *)(iVar1 + 0x3b8) = 0;
    *(undefined4 *)(iVar1 + 0x3c0) = 0;
  }
  DCD_Init_frag_0002dd4c(param_1);
  USB_OTG_CoreInit(param_1);
  USB_OTG_SetCurrentMode(param_1,0);
  USB_OTG_CoreInitDev(param_1);
  *(uint *)(*(int *)(param_1 + 0xc) + 8) = *(uint *)(*(int *)(param_1 + 0xc) + 8) | 1;
  return 0;
}

// ===== 0002bff4 DCD_EP_Open

/* USB device library */

longlong DCD_EP_Open(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  byte *pbVar1;
  int iVar2;
  
  if ((int)(param_2 << 0x18) < 0) {
    iVar2 = 300;
  }
  else {
    iVar2 = 0x3ac;
  }
  pbVar1 = (byte *)((param_2 & 0x7f) * 0x28 + param_1 + iVar2);
  *pbVar1 = (byte)param_2 & 0x7f;
  pbVar1[1] = (byte)(param_2 >> 7);
  *(undefined4 *)(pbVar1 + 8) = param_3;
  pbVar1[3] = (byte)param_4;
  if (pbVar1[1] != 0) {
    *(ushort *)(pbVar1 + 6) = (ushort)*pbVar1;
  }
  if (param_4 == 2) {
    pbVar1[4] = 0;
  }
  USB_OTG_EPActivate(param_1,pbVar1);
  return (ulonglong)param_4 << 0x20;
}

// ===== 0002c05c DCD_EP_PrepareRx

/* USB device library */

longlong DCD_EP_PrepareRx(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = (param_2 & 0x7f) * 0x28 + param_1;
  *(uint *)(iVar1 + 0x3c0) = param_4;
  *(undefined4 *)(iVar1 + 0x3c4) = 0;
  *(undefined1 *)(iVar1 + 0x3ad) = 0;
  *(undefined4 *)(iVar1 + 0x3b8) = param_3;
  *(byte *)(iVar1 + 0x3ac) = (byte)param_2 & 0x7f;
  if (*(char *)(param_1 + 3) == '\x01') {
    *(undefined4 *)(iVar1 + 0x3bc) = param_3;
  }
  if (*(byte *)(iVar1 + 0x3ac) == 0) {
    USB_OTG_EP0StartXfer();
  }
  else {
    USB_OTG_EPStartXfer();
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 0002c09a DCD_EP_Tx

/* USB device library */

longlong DCD_EP_Tx(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  byte *pbVar2;
  
  iVar1 = (param_2 & 0x7f) * 0x28 + param_1;
  pbVar2 = (byte *)(iVar1 + 300);
  *pbVar2 = (byte)param_2 & 0x7f;
  *(undefined1 *)(iVar1 + 0x12d) = 1;
  *(undefined4 *)(iVar1 + 0x144) = 0;
  *(undefined4 *)(iVar1 + 0x138) = param_3;
  *(undefined4 *)(iVar1 + 0x13c) = param_3;
  *(uint *)(iVar1 + 0x140) = param_4;
  if (*pbVar2 == 0) {
    USB_OTG_EP0StartXfer();
  }
  else {
    USB_OTG_EPStartXfer(param_1,pbVar2);
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 0002c0d6 USBD_frag_0002c0d6

/* compiler fragment; callers: USBD_CtlError,USBD_SetupStage */

undefined4 USBD_frag_0002c0d6(void)

{
  nop_0002c10e();
  frag_0002c0ea();
  USB_OTG_EPSetStall();
  return 0;
}

// ===== 0002c0ea frag_0002c0ea

/* compiler fragment; callers:  */

void frag_0002c0ea(undefined4 param_1,uint param_2,byte *param_3,byte param_4)

{
  param_3[2] = param_4;
  *param_3 = (byte)param_2 & 0x7f;
  param_3[1] = (byte)(param_2 >> 7);
  return;
}

// ===== 0002c0ec frag_0002c0ec

/* compiler fragment; callers:  */

void frag_0002c0ec(undefined4 param_1,uint param_2,byte *param_3)

{
  *param_3 = (byte)param_2 & 0x7f;
  param_3[1] = (byte)(param_2 >> 7);
  return;
}

// ===== 0002c0fa USBD_StdEPReq_frag_0002c0fa

/* compiler fragment; callers: USBD_StdEPReq */

undefined4 USBD_StdEPReq_frag_0002c0fa(void)

{
  nop_0002c10e();
  frag_0002c0ea();
  USB_OTG_EPClearStall();
  return 0;
}

// ===== 0002c10e nop_0002c10e

/* compiler fragment; callers:  */

void nop_0002c10e(void)

{
  return;
}

// ===== 0002c130 frag_0002c130

/* compiler fragment; callers:  */

longlong frag_0002c130(undefined4 param_1,uint param_2)

{
  uint unaff_r7;
  
  if ((int)(param_2 << 0x18) < 0) {
    USB_OTG_FlushTxFifo(param_1,param_2 & 0x7f);
  }
  else {
    USB_OTG_FlushRxFifo();
  }
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002c148 USBD_StdDevReq_frag_0002c148

/* compiler fragment; callers: USBD_StdDevReq */

void USBD_StdDevReq_frag_0002c148(int param_1,uint param_2)

{
  **(uint **)(param_1 + 0x10) = (param_2 & 0x7f) << 4 | **(uint **)(param_1 + 0x10);
  return;
}

// ===== 0002c158 DCD_SetEPStatus

/* USB device library */

void DCD_SetEPStatus(int param_1,uint param_2,int param_3)

{
  byte *pbVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  
  if ((int)(param_2 << 0x18) < 0) {
    param_2 = param_2 & 0x7f;
    iVar2 = 300;
  }
  else {
    iVar2 = 0x3ac;
  }
  pbVar1 = (byte *)(param_2 * 0x28 + param_1 + iVar2);
  param_1 = param_1 + (uint)*pbVar1 * 4;
  if (pbVar1[1] == 1) {
    puVar3 = *(uint **)(param_1 + 0x18);
    uVar4 = *puVar3;
    if (param_3 == 0x10) {
      USB_OTG_EPSetStall();
      return;
    }
    if (param_3 == 0x20) {
LAB_0002e2d4:
      uVar4 = uVar4 | 0x8000000;
      goto LAB_0002e300;
    }
    if (param_3 == 0x30) {
LAB_0002e2e0:
      if ((int)(uVar4 << 10) < 0) {
        pbVar1[5] = 0;
        USB_OTG_EPClearStall();
        return;
      }
      uVar4 = uVar4 | 0x84008000;
      goto LAB_0002e300;
    }
  }
  else {
    puVar3 = *(uint **)(param_1 + 0x58);
    uVar4 = *puVar3;
    if (param_3 == 0x1000) {
      uVar4 = uVar4 | 0x200000;
      goto LAB_0002e300;
    }
    if (param_3 == 0x2000) goto LAB_0002e2d4;
    if (param_3 == 0x3000) goto LAB_0002e2e0;
  }
  if (param_3 == 0) {
    uVar4 = uVar4 & 0xffff7fff;
  }
LAB_0002e300:
  *puVar3 = uVar4;
  return;
}

// ===== 0002d5b6 USB_OTG_BSP_Init

/* USB pins and clock */

undefined4 USB_OTG_BSP_Init(undefined4 param_1,undefined4 param_2)

{
  uint *puVar1;
  undefined4 unaff_r7;
  
  USB_OTG_BSP_Init_frag_0002d5ec(param_1,param_2,10,0);
  PORT_fn_L725(0,0x1000,10,0);
  PWC_Fcg1PeriphClockCmd(0x100,1);
  puVar1 = DAT_0002d67c;
  *DAT_0002d67c = *DAT_0002d67c | 0x40;
  *puVar1 = *puVar1 | 0x80;
  return unaff_r7;
}

// ===== 0002d5ec USB_OTG_BSP_Init_frag_0002d5ec

/* compiler fragment; callers: USB_OTG_BSP_Init */

void USB_OTG_BSP_Init_frag_0002d5ec(void)

{
  PORT_fn_L725(0,0x800);
  return;
}

// ===== 0002d660 USB_frag_0002d660

/* compiler fragment; callers: USB_OTG_CoreReset,USB_OTG_FlushRxFifo */

void USB_frag_0002d660(int param_1)

{
  uint uVar1;
  
  for (uVar1 = 0; uVar1 < (*DAT_0002d694 / DAT_0002d698) * param_1; uVar1 = uVar1 + 1) {
  }
  return;
}

// ===== 0002d6a0 USBD_StdDevReq

/* USB device library */

longlong USBD_StdDevReq(int param_1,uint param_2,undefined4 param_3,uint param_4)

{
  byte bVar1;
  byte *pbVar2;
  undefined1 uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  byte *pbVar8;
  byte bVar9;
  bool bVar10;
  bool bVar11;
  
  if ((int)((uint)*(byte *)(param_2 + 1) << 0x18) < 0) {
    uVar3 = 2;
  }
  else {
    uVar3 = 3;
  }
  *(undefined1 *)(param_1 + 0x654) = uVar3;
  pbVar2 = DAT_0002da34;
  pbVar8 = (byte *)(param_1 + 0x120);
  switch(*(undefined1 *)(param_2 + 1)) {
  case 0:
    USBD_GetStatus(param_1);
    goto LAB_0002d80c;
  case 1:
    uVar6 = *(byte *)(param_1 + 0x122) - 2;
    if (1 < uVar6) break;
    if (*(short *)(param_2 + 2) != 1) goto LAB_0002d80c;
    uVar5 = 0;
LAB_0002d7ea:
    *(undefined4 *)(param_1 + 0x128) = uVar5;
    (**(code **)(*(int *)(param_1 + 0x644) + 8))(param_1);
    goto LAB_0002d7f6;
  default:
    uVar6 = (**(code **)(*(int *)(param_1 + 0x644) + 8))(param_1);
    if (uVar6 == 0) goto LAB_0002d80c;
    break;
  case 3:
    uVar6 = (uint)*(ushort *)(param_2 + 2);
    uVar5 = 1;
    if (uVar6 == 1) goto LAB_0002d7ea;
    bVar11 = uVar6 != 2;
    if (!bVar11) {
      uVar6 = (uint)*(ushort *)(param_2 + 4);
      param_2 = uVar6 & 0xff;
    }
    if (bVar11 || param_2 != 0) goto LAB_0002d80c;
    uVar7 = *(uint *)(*(int *)(param_1 + 0x10) + 4);
    switch(uVar6 >> 8) {
    case 1:
      iVar4 = 1;
      break;
    case 2:
      iVar4 = 2;
      break;
    case 3:
      iVar4 = 3;
      break;
    case 4:
      iVar4 = 4;
      break;
    case 5:
      iVar4 = 5;
      break;
    default:
      goto switchD_0002d7b0_default;
    }
    uVar7 = uVar7 & 0xffffff8f | iVar4 << 4;
switchD_0002d7b0_default:
    *DAT_0002da38 = uVar7;
    *(undefined1 *)(param_1 + 0x126) = 1;
LAB_0002d7f6:
    USBD_frag_0002db10(param_1);
    goto LAB_0002d80c;
  case 5:
    uVar6 = (uint)*(ushort *)(param_2 + 4);
    bVar10 = uVar6 == 0;
    if (bVar10) {
      uVar6 = (uint)*(ushort *)(param_2 + 6);
    }
    bVar11 = bVar10 && uVar6 == 0;
    if (!bVar10 || uVar6 != 0) goto LAB_0002d76c;
    bVar1 = *(byte *)(param_2 + 2);
    bVar9 = bVar1 & 0x7f;
    uVar6 = (uint)*(byte *)(param_1 + 0x122);
    if (uVar6 != 3) {
      *(byte *)(param_1 + 0x124) = bVar9;
      USBD_StdDevReq_frag_0002c148(param_1,bVar9);
      USBD_frag_0002db10(param_1);
      if ((bVar1 & 0x7f) == 0) {
        uVar3 = 1;
      }
      else {
        uVar3 = 2;
      }
      *(undefined1 *)(param_1 + 0x122) = uVar3;
      goto LAB_0002d80c;
    }
    break;
  case 6:
    USBD_GetDescriptor(param_1);
    goto LAB_0002d80c;
  case 8:
    uVar6 = (uint)*(ushort *)(param_2 + 6);
    bVar11 = uVar6 == 1;
LAB_0002d76c:
    if (bVar11) {
      uVar6 = (uint)*(byte *)(param_1 + 0x122);
      if (uVar6 == 2) {
        pbVar8 = DAT_0002da34 + 4;
      }
      else if (uVar6 != 3) break;
      USBD_frag_0002dadc(param_1,pbVar8,1);
      goto LAB_0002d80c;
    }
    break;
  case 9:
    *DAT_0002da34 = (byte)*(undefined2 *)(param_2 + 2);
    bVar1 = *pbVar2;
    uVar6 = (uint)bVar1;
    if (uVar6 < 2) {
      bVar9 = *(byte *)(param_1 + 0x122);
      if (bVar9 == 2) {
        if (uVar6 != 0) {
          *(undefined1 *)(param_1 + 0x122) = 3;
          *pbVar8 = bVar1;
LAB_0002d760:
          USBD_StdDevReq_frag_0002bee2(param_1,uVar6);
        }
        goto LAB_0002d7f6;
      }
      if (1 < bVar9) {
        if (bVar9 == 4) goto LAB_0002d80c;
        if (bVar9 < 4) {
          if (uVar6 == 0) {
            *(undefined1 *)(param_1 + 0x122) = 2;
            *pbVar8 = 0;
            USBD_StdDevReq_frag_0002bef8(param_1,0);
          }
          else if (uVar6 != *pbVar8) {
            USBD_StdDevReq_frag_0002bef8(param_1);
            bVar1 = *pbVar2;
            uVar6 = (uint)bVar1;
            *pbVar8 = bVar1;
            goto LAB_0002d760;
          }
          goto LAB_0002d7f6;
        }
      }
    }
  }
  USBD_StdDevReq_frag_0002da02(uVar6,param_2);
LAB_0002d80c:
  return (ulonglong)param_4 << 0x20;
}

// ===== 0002d810 USBD_StdItfReq

/* USB device library */

longlong USBD_StdItfReq(int param_1,char *param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  
  cVar1 = param_2[1];
  if (cVar1 == '\0') {
    USBD_GetStatus(param_1,param_2);
    goto LAB_0002d860;
  }
  if (cVar1 == '\n') {
    if (*param_2 != '!') {
LAB_0002d852:
      USBD_StdItfReq_frag_0002da28(param_1,param_2);
      goto LAB_0002d860;
    }
  }
  else if (cVar1 == -2) goto LAB_0002d852;
  if ((*(char *)(param_1 + 0x122) == '\x03') && ((byte)param_2[4] < 2)) {
    USBD_frag_0002d920();
    if (*(short *)(param_2 + 6) == 0) {
      USBD_frag_0002db10(param_1);
    }
  }
  else {
    USBD_frag_0002da00();
  }
LAB_0002d860:
  return (ulonglong)param_4 << 0x20;
}

// ===== 0002d864 USBD_StdEPReq

/* USB device library */

longlong USBD_StdEPReq(int param_1,int param_2,undefined4 param_3,uint param_4)

{
  char cVar1;
  uint *puVar2;
  uint uVar3;
  
  puVar2 = DAT_0002da3c;
  cVar1 = *(char *)(param_2 + 1);
  uVar3 = (uint)*(byte *)(param_2 + 4);
  if (cVar1 == '\0') {
    if (*(char *)(param_1 + 0x122) != '\x02') {
      if (*(char *)(param_1 + 0x122) == '\x03') {
        if ((int)(uVar3 << 0x18) < 0) {
          cVar1 = *(char *)((uVar3 & 0x7f) * 0x28 + param_1 + 0x12e);
        }
        else {
          cVar1 = *(char *)(uVar3 * 0x28 + param_1 + 0x3ae);
        }
        *DAT_0002da3c = (uint)(cVar1 != '\0');
        USBD_frag_0002dadc(param_1,puVar2,2);
        goto LAB_0002d914;
      }
LAB_0002d910:
      USBD_frag_0002da00();
      goto LAB_0002d914;
    }
LAB_0002d8d4:
    if (uVar3 != 0 && uVar3 != 0x80) {
      USBD_StdEPReq_frag_0002d918();
    }
  }
  else {
    if (cVar1 == '\x01') {
      if (*(char *)(param_1 + 0x122) == '\x02') goto LAB_0002d8d4;
      if (*(char *)(param_1 + 0x122) != '\x03') goto LAB_0002d910;
      if (*(short *)(param_2 + 2) != 0) goto LAB_0002d914;
      if (uVar3 != 0 && uVar3 != 0x80) {
        USBD_StdEPReq_frag_0002c0fa(param_1,uVar3);
        goto LAB_0002d8ba;
      }
    }
    else {
      if (cVar1 != '\x03') goto LAB_0002d914;
      if (*(char *)(param_1 + 0x122) == '\x02') goto LAB_0002d8d4;
      if (*(char *)(param_1 + 0x122) != '\x03') goto LAB_0002d910;
      if ((*(short *)(param_2 + 2) == 0) && (uVar3 != 0 && uVar3 != 0x80)) {
        USBD_StdEPReq_frag_0002d918();
      }
LAB_0002d8ba:
      USBD_frag_0002d920();
    }
    USBD_frag_0002db10(param_1);
  }
LAB_0002d914:
  return (ulonglong)param_4 << 0x20;
}

// ===== 0002d918 USBD_StdEPReq_frag_0002d918

/* compiler fragment; callers: USBD_StdEPReq */

void USBD_StdEPReq_frag_0002d918(void)

{
  USBD_frag_0002c0d6();
  return;
}

// ===== 0002d91a USBD_CtlError_frag_0002d91a

/* compiler fragment; callers: USBD_CtlError */

void USBD_CtlError_frag_0002d91a(void)

{
  USBD_frag_0002c0d6();
  return;
}

// ===== 0002d920 USBD_frag_0002d920

/* compiler fragment; callers: USBD_StdEPReq,USBD_StdItfReq */

void USBD_frag_0002d920(void)

{
  int unaff_r4;
  
                    /* WARNING: Could not recover jumptable at 0x0002d92a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(unaff_r4 + 0x644) + 8))();
  return;
}

// ===== 0002d92c USBD_GetDescriptor

/* USB device library */

undefined8 USBD_GetDescriptor(int param_1,int param_2)

{
  int iVar1;
  ushort uVar2;
  bool bVar3;
  ushort local_18;
  undefined6 uStack_16;
  
  uVar2 = *(ushort *)(param_2 + 2) >> 8;
  if (uVar2 == 1) {
    iVar1 = (*(code *)**(undefined4 **)(param_1 + 0x64c))(*(undefined1 *)(param_1 + 2),&local_18);
    uVar2 = *(ushort *)(param_2 + 6);
    bVar3 = uVar2 != 0x40;
    if (bVar3) {
      uVar2 = (ushort)*(byte *)(param_1 + 0x122);
    }
    if (bVar3 && uVar2 != 1) goto LAB_0002d97a;
    local_18 = 8;
  }
  else {
    if (uVar2 == 0) {
switchD_0002d9a8_default:
      USBD_frag_0002da00();
      return CONCAT62(uStack_16,local_18);
    }
    if (uVar2 == 3) {
      switch((char)*(ushort *)(param_2 + 2)) {
      case '\0':
        iVar1 = (**(code **)(*(int *)(param_1 + 0x64c) + 4))(*(undefined1 *)(param_1 + 2),&local_18)
        ;
        break;
      case '\x01':
        iVar1 = (**(code **)(*(int *)(param_1 + 0x64c) + 8))(*(undefined1 *)(param_1 + 2),&local_18)
        ;
        break;
      case '\x02':
        iVar1 = (**(code **)(*(int *)(param_1 + 0x64c) + 0xc))
                          (*(undefined1 *)(param_1 + 2),&local_18);
        break;
      case '\x03':
        iVar1 = (**(code **)(*(int *)(param_1 + 0x64c) + 0x10))
                          (*(undefined1 *)(param_1 + 2),&local_18);
        break;
      case '\x04':
        iVar1 = (**(code **)(*(int *)(param_1 + 0x64c) + 0x14))
                          (*(undefined1 *)(param_1 + 2),&local_18);
        break;
      case '\x05':
        iVar1 = (**(code **)(*(int *)(param_1 + 0x64c) + 0x18))
                          (*(undefined1 *)(param_1 + 2),&local_18);
        break;
      default:
        goto switchD_0002d9a8_default;
      }
    }
    else {
      if (2 < uVar2) goto switchD_0002d9a8_default;
      iVar1 = (**(code **)(*(int *)(param_1 + 0x644) + 0x28))
                        (*(undefined1 *)(param_1 + 2),&local_18);
      *(undefined1 *)(iVar1 + 1) = 2;
      *(int *)(param_1 + 0x650) = iVar1;
    }
LAB_0002d97a:
    if (local_18 == 0) goto LAB_0002d9a0;
  }
  uVar2 = *(ushort *)(param_2 + 6);
  if (uVar2 != 0) {
    if (uVar2 < local_18) {
      local_18 = uVar2;
    }
    USBD_frag_0002dadc(param_1,iVar1,local_18);
  }
LAB_0002d9a0:
  return CONCAT62(uStack_16,local_18);
}

// ===== 0002da00 USBD_frag_0002da00

/* compiler fragment; callers: USBD_GetDescriptor,USBD_StdEPReq,USBD_StdItfReq */

void USBD_frag_0002da00(void)

{
  USBD_CtlError();
  return;
}

// ===== 0002da02 USBD_StdDevReq_frag_0002da02

/* compiler fragment; callers: USBD_StdDevReq */

void USBD_StdDevReq_frag_0002da02(void)

{
  USBD_CtlError();
  return;
}

// ===== 0002da06 USBD_GetStatus

/* USB device library */

void USBD_GetStatus(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0002da40;
  if (1 < *(byte *)(param_1 + 0x122) - 2) {
    USBD_CtlError();
    return;
  }
  *DAT_0002da40 = 1;
  if (*(int *)(param_1 + 0x128) != 0) {
    *puVar1 = 3;
  }
  USBD_frag_0002dadc(param_1,puVar1,2);
  return;
}

// ===== 0002da28 USBD_StdItfReq_frag_0002da28

/* compiler fragment; callers: USBD_StdItfReq */

void USBD_StdItfReq_frag_0002da28(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0002da40;
  *DAT_0002da40 = 0;
  USBD_frag_0002dadc(param_1,puVar1,1);
  return;
}

// ===== 0002da44 USBD_ParseSetupRequest

/* USB device library */

void USBD_ParseSetupRequest(int param_1,undefined1 *param_2)

{
  *param_2 = *(undefined1 *)(param_1 + 0x62c);
  param_2[1] = *(undefined1 *)(param_1 + 0x62d);
  *(undefined2 *)(param_2 + 2) = *(undefined2 *)(param_1 + 0x62e);
  *(undefined2 *)(param_2 + 4) = *(undefined2 *)(param_1 + 0x630);
  *(undefined2 *)(param_2 + 6) = *(undefined2 *)(param_1 + 0x632);
  *(uint *)(param_1 + 0x150) = (uint)*(ushort *)(param_2 + 6);
  *(undefined1 *)(param_1 + 0x121) = 1;
  return;
}

// ===== 0002da7e USBD_CtlError

/* USB device library */

void USBD_CtlError(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = USBD_frag_0002c0d6(param_1,0x80);
  USBD_CtlError_frag_0002d91a(uVar1,0);
  USB_OTG_EP0_OutStart(param_1);
  return;
}

// ===== 0002da9c USBD_GetString

/* USB device library */

void USBD_GetString(char *param_1,undefined1 *param_2,short *param_3)

{
  uint uVar1;
  char *pcVar2;
  ushort uVar3;
  
  uVar3 = 0;
  pcVar2 = param_1;
  while (*pcVar2 != '\0') {
    uVar3 = uVar3 + 1;
    pcVar2 = pcVar2 + 1;
  }
  *param_3 = (uVar3 & 0xff) * 2 + 2;
  *param_2 = (char)*param_3;
  param_2[1] = 3;
  uVar1 = 2;
  for (; *param_1 != '\0'; param_1 = param_1 + 1) {
    param_2[uVar1 & 0xff] = *param_1;
    uVar1 = (uVar1 & 0xff) + 1 & 0xff;
    param_2[uVar1] = 0;
    uVar1 = uVar1 + 1;
  }
  return;
}

// ===== 0002dadc USBD_frag_0002dadc

/* compiler fragment; callers: USBD_GetDescriptor,USBD_GetStatus,USBD_StdDevReq,USBD_StdEPReq */

longlong USBD_frag_0002dadc(int param_1,undefined4 param_2,undefined4 param_3)

{
  uint unaff_r7;
  
  *(undefined4 *)(param_1 + 0x14c) = param_3;
  *(undefined4 *)(param_1 + 0x148) = param_3;
  *(undefined1 *)(param_1 + 0x121) = 2;
  DCD_EP_Tx(param_1,0,param_2,param_3);
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002daf0 USBD_DataInStage_frag_0002daf0

/* compiler fragment; callers: USBD_DataInStage */

longlong USBD_DataInStage_frag_0002daf0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint unaff_r7;
  
  DCD_EP_Tx(param_1,0,param_2,param_3);
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002db00 USBD_DataOutStage_frag_0002db00

/* compiler fragment; callers: USBD_DataOutStage */

longlong USBD_DataOutStage_frag_0002db00(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint unaff_r7;
  
  DCD_EP_PrepareRx(param_1,0,param_2,param_3);
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002db10 USBD_frag_0002db10

/* compiler fragment; callers: USBD_DataOutStage,USBD_StdDevReq,USBD_StdEPReq,USBD_StdItfReq */

longlong USBD_frag_0002db10(undefined4 param_1)

{
  undefined4 uVar1;
  uint unaff_r7;
  
  uVar1 = frag_0002db24(param_1,4);
  DCD_EP_Tx(uVar1,0);
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002db1a USBD_DataInStage_frag_0002db1a

/* compiler fragment; callers: USBD_DataInStage */

longlong USBD_DataInStage_frag_0002db1a(undefined4 param_1)

{
  undefined4 uVar1;
  uint unaff_r7;
  
  uVar1 = frag_0002db24(param_1,5);
  DCD_EP_PrepareRx(uVar1,0);
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002db24 frag_0002db24

/* compiler fragment; callers:  */

void frag_0002db24(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x121) = param_2;
  return;
}

// ===== 0002db30 USB_OTG_CoreReset

/* USB core driver */

longlong USB_OTG_CoreReset(int param_1)

{
  int iVar1;
  int iVar2;
  uint local_18;
  
  iVar1 = DAT_0002e26c;
  iVar2 = DAT_0002e26c;
  do {
    USB_frag_0002d660(1);
    local_18 = *(uint *)(*(int *)(param_1 + 0xc) + 0x10);
    iVar2 = iVar2 + -1;
    if (iVar2 == 0) goto LAB_0002db7e;
  } while (-1 < (int)local_18);
  *(uint *)(*(int *)(param_1 + 0xc) + 0x10) = local_18 | 1;
  do {
    local_18 = *(uint *)(*(int *)(param_1 + 0xc) + 0x10);
    iVar1 = iVar1 + -1;
    if (iVar1 == 0) break;
    USB_frag_0002d660(1);
  } while ((int)(local_18 << 0x1f) < 0);
  USB_frag_0002d660(3);
LAB_0002db7e:
  return (ulonglong)local_18 << 0x20;
}

// ===== 0002db82 USB_OTG_WritePacket

/* USB core driver */

undefined4 USB_OTG_WritePacket(int param_1,undefined4 *param_2,int param_3,int param_4)

{
  undefined4 *puVar1;
  uint uVar2;
  
  if (*(char *)(param_1 + 3) == '\0') {
    puVar1 = *(undefined4 **)(param_1 + param_3 * 4 + 0xdc);
    for (uVar2 = 0; uVar2 < (uint)((int)(param_4 + 3 + ((uint)(param_4 + 3 >> 1) >> 0x1e)) >> 2);
        uVar2 = uVar2 + 1) {
      *puVar1 = *param_2;
      param_2 = param_2 + 1;
    }
  }
  return 0;
}

// ===== 0002dbac USB_OTG_ReadPacket

/* USB core driver */

undefined4 * USB_OTG_ReadPacket(int param_1,undefined4 *param_2,int param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  
  puVar1 = *(undefined4 **)(param_1 + 0xdc);
  for (uVar2 = 0; uVar2 < (uint)((int)(param_3 + 3 + ((uint)(param_3 + 3 >> 1) >> 0x1e)) >> 2);
      uVar2 = uVar2 + 1) {
    *param_2 = *puVar1;
    param_2 = param_2 + 1;
  }
  return param_2;
}

// ===== 0002dbd0 USB_OTG_GetDeviceSpeed

/* USB core driver */

undefined4 USB_OTG_GetDeviceSpeed(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  switch(*(uint *)(*(int *)(param_1 + 0x10) + 8) >> 1 & 3) {
  case 0:
    uVar1 = 3;
    break;
  case 1:
  case 3:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 1;
  }
  return uVar1;
}

// ===== 0002dc1c USB_OTG_SelectCore

/* USB core driver */

undefined4 USB_OTG_SelectCore(byte *param_1,int param_2)

{
  undefined2 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  param_1[2] = 1;
  iVar3 = 0;
  param_1[3] = 0;
  param_1[4] = 0x40;
  param_1[5] = 0;
  if (param_2 == 1) {
    param_1[0xb] = 1;
    *param_1 = 0xc;
    param_1[1] = 5;
    uVar1 = 0x140;
    iVar3 = DAT_0002e270;
  }
  else {
    if (param_2 != 0) goto LAB_0002dc5c;
    param_1[0xb] = 0;
    *param_1 = 0x10;
    param_1[1] = 7;
    uVar1 = 0x3f0;
    iVar3 = DAT_0002e274;
  }
  *(undefined2 *)(param_1 + 6) = uVar1;
  param_1[8] = 2;
LAB_0002dc5c:
  *(int *)(param_1 + 0x10) = iVar3 + 0x800;
  *(int *)(param_1 + 0xc) = iVar3;
  for (uVar2 = 0; uVar2 < param_1[1]; uVar2 = uVar2 + 1) {
    iVar4 = iVar3 + uVar2 * 0x20;
    *(int *)(param_1 + uVar2 * 4 + 0x18) = iVar4 + 0x900;
    *(int *)(param_1 + uVar2 * 4 + 0x58) = iVar4 + 0xb00;
  }
  *(int *)(param_1 + 0x14) = iVar3 + 0x400;
  *(int *)(param_1 + 0xd8) = iVar3 + 0x440;
  for (uVar2 = 0; uVar2 < *param_1; uVar2 = uVar2 + 1) {
    *(uint *)(param_1 + uVar2 * 4 + 0x98) = iVar3 + uVar2 * 0x20 + 0x500;
  }
  for (uVar2 = 0; uVar2 < *param_1; uVar2 = uVar2 + 1) {
    *(uint *)(param_1 + uVar2 * 4 + 0xdc) = iVar3 + uVar2 * 0x1000 + 0x1000;
  }
  *(int *)(param_1 + 0x11c) = iVar3 + 0xe00;
  return 0;
}

// ===== 0002dcd6 USB_OTG_CoreInitDev_frag_0002dcd6

/* compiler fragment; callers: USB_OTG_CoreInitDev */

void USB_OTG_CoreInitDev_frag_0002dcd6(int param_1,uint param_2)

{
  **(uint **)(param_1 + 0x10) = param_2 & 3 | **(uint **)(param_1 + 0x10) & 0xfffffffc;
  return;
}

// ===== 0002dce8 USB_OTG_CoreInit

/* USB core driver */

undefined4 USB_OTG_CoreInit(int param_1)

{
  int iVar1;
  
  USB_OTG_CoreReset();
  iVar1 = *(int *)(param_1 + 0xc);
  if (*(char *)(param_1 + 8) == '\x01') {
    *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) & 0xffffffbf | 0x10;
    USB_OTG_CoreReset(param_1);
    if (*(char *)(param_1 + 3) == '\x01') {
      *(undefined4 *)(*(int *)(param_1 + 0xc) + 8) = 0x2a;
    }
  }
  else {
    *(uint *)(iVar1 + 0xc) = *(uint *)(iVar1 + 0xc) | 0x40;
    USB_OTG_CoreReset(param_1);
    vTaskDelay(0x14);
  }
  if (*(char *)(param_1 + 3) == '\x01') {
    *(uint *)(*(int *)(param_1 + 0xc) + 8) =
         *(uint *)(*(int *)(param_1 + 0xc) + 8) & 0xffffffe1 | 0x2a;
  }
  return 0;
}

// ===== 0002dd4c DCD_Init_frag_0002dd4c

/* compiler fragment; callers: DCD_Init */

undefined4 DCD_Init_frag_0002dd4c(int param_1)

{
  *(uint *)(*(int *)(param_1 + 0xc) + 8) = *(uint *)(*(int *)(param_1 + 0xc) + 8) & 0xfffffffe;
  return 0;
}

// ===== 0002dd5a USB_OTG_FlushTxFifo

/* WARNING: Removing unreachable block (ram,0x0002dd88) */
/* USB core driver */

void USB_OTG_FlushTxFifo(int param_1,uint param_2)

{
  *(uint *)(*(int *)(param_1 + 0xc) + 0x10) = (param_2 & 0x1f) << 6 | 0x20;
  do {
    USB_frag_0002ddba();
  } while( true );
}

// ===== 0002dd8a USB_OTG_FlushRxFifo

/* WARNING: Removing unreachable block (ram,0x0002ddb0) */
/* USB core driver */

void USB_OTG_FlushRxFifo(int param_1)

{
  *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x10) = 0x10;
  do {
    USB_frag_0002ddba();
  } while( true );
}

// ===== 0002ddba USB_frag_0002ddba

/* compiler fragment; callers: USB_OTG_FlushRxFifo,USB_OTG_FlushTxFifo */

void USB_frag_0002ddba(void)

{
  int unaff_r4;
  undefined4 uStack00000000;
  
  uStack00000000 = *(undefined4 *)(*(int *)(unaff_r4 + 0xc) + 0x10);
  USB_frag_0002d660(1);
  return;
}

// ===== 0002ddc6 USB_OTG_SetCurrentMode

/* USB core driver */

longlong USB_OTG_SetCurrentMode(int param_1,int param_2)

{
  uint uVar1;
  uint unaff_r7;
  
  uVar1 = *(uint *)(*(int *)(param_1 + 0xc) + 0xc) & 0x9fffffff;
  if (param_2 == 1) {
    uVar1 = uVar1 | 0x20000000;
  }
  else if (param_2 == 0) {
    uVar1 = uVar1 | 0x40000000;
  }
  *(uint *)(*(int *)(param_1 + 0xc) + 0xc) = uVar1;
  vTaskDelay(0x32);
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 0002ddec USB_OTG_CoreInitDev

/* USB core driver */

undefined4 USB_OTG_CoreInitDev(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  **(uint **)(param_1 + 0x10) = **(uint **)(param_1 + 0x10) & 0xffffe7ff;
  if (*(char *)(param_1 + 0xb) == '\x01') {
    USB_OTG_CoreInitDev_frag_0002dcd6(param_1,3);
    *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x24) = 0x80;
    *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x28) = DAT_0002e278;
    *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x108) = 0;
    *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x10c) = 0;
    *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x110) = 0;
    *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x114) = 0;
    *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x118) = 0;
    *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x11c) = 0;
  }
  *(undefined4 *)(*(int *)(param_1 + 0x10) + 0x10) = 0;
  *(undefined4 *)(*(int *)(param_1 + 0x10) + 0x14) = 0;
  *(undefined4 *)(*(int *)(param_1 + 0x10) + 0x18) = 0xffffffff;
  *(undefined4 *)(*(int *)(param_1 + 0x10) + 0x1c) = 0;
  for (uVar1 = 0; uVar1 < *(byte *)(param_1 + 1); uVar1 = uVar1 + 1) {
    iVar3 = param_1 + uVar1 * 4;
    iVar2 = 0;
    if (**(int **)(iVar3 + 0x18) < 0) {
      iVar2 = 0x48000000;
    }
    **(int **)(iVar3 + 0x18) = iVar2;
    *(undefined4 *)(*(int *)(iVar3 + 0x18) + 0x10) = 0;
    *(undefined4 *)(*(int *)(iVar3 + 0x18) + 8) = 0xff;
  }
  for (uVar1 = 0; uVar1 < *(byte *)(param_1 + 1); uVar1 = uVar1 + 1) {
    iVar3 = param_1 + uVar1 * 4;
    iVar2 = 0;
    if (**(int **)(iVar3 + 0x58) < 0) {
      iVar2 = 0x48000000;
    }
    **(int **)(iVar3 + 0x58) = iVar2;
    *(undefined4 *)(*(int *)(iVar3 + 0x58) + 0x10) = 0;
    *(undefined4 *)(*(int *)(iVar3 + 0x58) + 8) = 0xff;
  }
  *(uint *)(*(int *)(param_1 + 0x10) + 4) = *(uint *)(*(int *)(param_1 + 0x10) + 4) & 0xfffffffd;
  USB_OTG_EnableDevInt(param_1);
  return 0;
}

// ===== 0002debe USB_OTG_EnableDevInt

/* USB core driver */

undefined4 USB_OTG_EnableDevInt(int param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = DAT_0002e27c;
  iVar2 = *(int *)(param_1 + 0xc);
  *(undefined4 *)(iVar2 + 0x18) = 0;
  *(undefined4 *)(iVar2 + 0x14) = 0xbfffffff;
  *(undefined4 *)(iVar2 + 4) = 0xffffffff;
  *(undefined4 *)(iVar2 + 0x14) = 0xbfffffff;
  *(undefined4 *)(iVar2 + 0x18) = DAT_0002e280;
  if (*(char *)(param_1 + 3) == '\0') {
    uVar1 = DAT_0002e284;
  }
  *(uint *)(iVar2 + 0x18) = *(uint *)(iVar2 + 0x18) & ~uVar1 | uVar1;
  return 0;
}

// ===== 0002def4 USB_OTG_EP0Activate

/* USB core driver */

undefined4 USB_OTG_EP0Activate(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *(int *)(param_1 + 0x10);
  uVar2 = **(uint **)(param_1 + 0x18);
  switch(*(uint *)(iVar1 + 8) >> 1 & 3) {
  case 0:
  case 1:
  case 3:
    uVar2 = uVar2 & 0xfffff800;
    break;
  case 2:
    uVar2 = uVar2 & 0xfffff800 | 3;
  }
  **(uint **)(param_1 + 0x18) = uVar2;
  *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) | 0x100;
  return 0;
}

// ===== 0002df28 USB_OTG_EPActivate

/* USB core driver */

undefined4 USB_OTG_EPActivate(int param_1,byte *param_2)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  
  uVar3 = (uint)*param_2;
  iVar1 = param_1 + uVar3 * 4;
  if (param_2[1] == 1) {
    puVar2 = *(uint **)(iVar1 + 0x18);
    uVar3 = 1 << uVar3 & 0xffff;
  }
  else {
    puVar2 = *(uint **)(iVar1 + 0x58);
    uVar3 = (1 << uVar3) << 0x10;
  }
  if (-1 < (int)(*puVar2 << 0x10)) {
    *puVar2 = (*(ushort *)(param_2 + 6) & 0xf) << 0x16 |
              *puVar2 & DAT_0002e288 | *(uint *)(param_2 + 8) & 0x7ff | (param_2[3] & 3) << 0x12 |
              0x10008000;
  }
  *(uint *)(*(int *)(param_1 + 0x10) + 0x1c) = *(uint *)(*(int *)(param_1 + 0x10) + 0x1c) | uVar3;
  return 0;
}

// ===== 0002df8a USB_OTG_EPDeactivate

/* USB core driver */

undefined4 USB_OTG_EPDeactivate(int param_1,byte *param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = param_1 + (uint)*param_2 * 4;
  uVar2 = 1 << (uint)*param_2;
  if (param_2[1] == 1) {
    puVar1 = *(undefined4 **)(iVar3 + 0x18);
    uVar2 = uVar2 & 0xffff;
  }
  else {
    puVar1 = *(undefined4 **)(iVar3 + 0x58);
    uVar2 = uVar2 << 0x10;
  }
  *puVar1 = 0;
  *(uint *)(*(int *)(param_1 + 0x10) + 0x1c) = *(uint *)(*(int *)(param_1 + 0x10) + 0x1c) & ~uVar2;
  return 0;
}

// ===== 0002dfb6 USB_OTG_EPStartXfer

/* USB core driver */

longlong USB_OTG_EPStartXfer(int param_1,byte *param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  uVar3 = *(uint *)(param_2 + 0x14);
  iVar2 = param_1 + (uint)*param_2 * 4;
  if (param_2[1] != 1) {
    uVar1 = **(uint **)(iVar2 + 0x58);
    uVar6 = (*(uint **)(iVar2 + 0x58))[4];
    uVar5 = *(uint *)(param_2 + 8);
    if (uVar3 == 0) {
      uVar5 = uVar6 & 0xe0000000 | uVar5 & 0x7ffff | 0x80000;
    }
    else {
      uVar4 = DAT_0002e28c & ((uVar5 + uVar3) - 1) / uVar5 << 0x13;
      uVar3 = ((uVar4 & 0x1fffffff) >> 0x13) * uVar5 & 0x7ffff;
      uVar5 = uVar4 | uVar6 & 0xe0000000 | uVar3;
      *(uint *)(param_2 + 0x14) = uVar3;
    }
    *(uint *)(*(int *)(iVar2 + 0x58) + 0x10) = uVar5;
    if (*(char *)(param_1 + 3) == '\x01') {
      *(undefined4 *)(*(int *)(param_1 + (uint)*param_2 * 4 + 0x58) + 0x14) =
           *(undefined4 *)(param_2 + 0x10);
    }
    if (param_2[3] == 1) {
      if (param_2[5] == 0) {
        uVar1 = uVar1 | 0x10000000;
      }
      else {
        uVar1 = uVar1 | 0x20000000;
      }
    }
    **(uint **)(param_1 + (uint)*param_2 * 4 + 0x58) = uVar1 | 0x84000000;
    goto LAB_0002e0da;
  }
  uVar1 = **(uint **)(iVar2 + 0x18);
  uVar5 = (*(uint **)(iVar2 + 0x18))[4] & 0xe0000000;
  if (uVar3 == 0) {
    uVar5 = uVar5 | 0x80000;
  }
  else {
    uVar5 = DAT_0002e28c & ((*(uint *)(param_2 + 8) + uVar3) - 1) / *(uint *)(param_2 + 8) << 0x13 |
            uVar5 | uVar3 & 0x7ffff;
    if (param_2[3] == 1) {
      uVar5 = uVar5 & 0x9fffffff | 0x20000000;
    }
  }
  *(uint *)(*(int *)(iVar2 + 0x18) + 0x10) = uVar5;
  if (*(char *)(param_1 + 3) == '\x01') {
    *(undefined4 *)(*(int *)(param_1 + (uint)*param_2 * 4 + 0x18) + 0x14) =
         *(undefined4 *)(param_2 + 0x10);
LAB_0002e02c:
    if (param_2[3] == 1) goto LAB_0002e032;
  }
  else {
    if (param_2[3] != 1) {
      if (*(int *)(param_2 + 0x14) != 0) {
        *(uint *)(*(int *)(param_1 + 0x10) + 0x34) =
             *(uint *)(*(int *)(param_1 + 0x10) + 0x34) | 1 << (uint)*param_2;
      }
      goto LAB_0002e02c;
    }
LAB_0002e032:
    if (*(int *)(*(int *)(param_1 + 0x10) + 8) << 0x17 < 0) {
      uVar1 = uVar1 | 0x10000000;
    }
    else {
      uVar1 = uVar1 | 0x20000000;
    }
  }
  **(uint **)(param_1 + (uint)*param_2 * 4 + 0x18) = uVar1 | 0x84000000;
  if (param_2[3] == 1) {
    USB_OTG_WritePacket(param_1,*(undefined4 *)(param_2 + 0xc),*param_2,
                        *(uint *)(param_2 + 0x14) & 0xffff);
  }
LAB_0002e0da:
  return (ulonglong)param_4 << 0x20;
}

// ===== 0002e0de USB_OTG_EP0StartXfer

/* USB core driver */

longlong USB_OTG_EP0StartXfer(int param_1,byte *param_2)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint local_18;
  
  uVar1 = *(uint *)(param_2 + 0x14);
  if (param_2[1] == 1) {
    puVar2 = *(uint **)(param_1 + 0x18);
    uVar4 = *puVar2;
    local_18 = puVar2[4];
    if (uVar1 == 0) {
      local_18 = DAT_0002e290 & local_18;
    }
    else {
      uVar5 = *(uint *)(param_2 + 8);
      if (uVar5 < uVar1) {
        *(uint *)(param_2 + 0x14) = uVar5;
        local_18 = local_18 & 0xffffff80 | uVar5 & 0x7f;
      }
      else {
        local_18 = local_18 & 0xffffff80 | uVar1 & 0x7f;
      }
      local_18 = local_18 & 0xffe7ffff;
    }
    local_18 = local_18 | 0x80000;
    puVar2[4] = local_18;
    if (*(char *)(param_1 + 3) == '\x01') {
      *(undefined4 *)(*(int *)(param_1 + (uint)*param_2 * 4 + 0x18) + 0x14) =
           *(undefined4 *)(param_2 + 0x10);
    }
    *puVar2 = uVar4 | 0x84000000;
    if ((*(char *)(param_1 + 3) == '\0') && (*(int *)(param_2 + 0x14) != 0)) {
      *(uint *)(*(int *)(param_1 + 0x10) + 0x34) =
           1 << (uint)*param_2 | *(uint *)(*(int *)(param_1 + 0x10) + 0x34);
    }
  }
  else {
    iVar3 = param_1 + (uint)*param_2 * 4;
    puVar2 = *(uint **)(iVar3 + 0x58);
    uVar4 = *puVar2;
    local_18 = DAT_0002e290 & puVar2[4];
    if (uVar1 != 0) {
      uVar1 = *(uint *)(param_2 + 0x1c);
      if (*(uint *)(param_2 + 8) < *(uint *)(param_2 + 0x1c)) {
        uVar1 = *(uint *)(param_2 + 8);
      }
      *(uint *)(param_2 + 0x14) = uVar1;
      local_18 = param_2[0x14] & 0x7f | local_18;
    }
    local_18 = local_18 | 0x80000;
    *(uint *)(*(int *)(iVar3 + 0x58) + 0x10) = local_18;
    if (*(char *)(param_1 + 3) == '\x01') {
      *(undefined4 *)(*(int *)(param_1 + (uint)*param_2 * 4 + 0x58) + 0x14) =
           *(undefined4 *)(param_2 + 0x10);
    }
    **(uint **)(param_1 + (uint)*param_2 * 4 + 0x58) = uVar4 | 0x84000000;
  }
  return (ulonglong)local_18 << 0x20;
}

// ===== 0002e1be USB_OTG_EPSetStall

/* USB core driver */

undefined4 USB_OTG_EPSetStall(int param_1,byte *param_2)

{
  uint *puVar1;
  uint uVar2;
  
  param_1 = param_1 + (uint)*param_2 * 4;
  if (param_2[1] == 1) {
    puVar1 = *(uint **)(param_1 + 0x18);
    uVar2 = *puVar1;
    if ((int)uVar2 < 0) {
      uVar2 = uVar2 | 0x40000000;
    }
  }
  else {
    puVar1 = *(uint **)(param_1 + 0x58);
    uVar2 = *puVar1;
  }
  *puVar1 = uVar2 | 0x200000;
  return 0;
}

// ===== 0002e1e6 USB_OTG_EPClearStall

/* USB core driver */

undefined4 USB_OTG_EPClearStall(int param_1,byte *param_2)

{
  uint *puVar1;
  uint uVar2;
  
  param_1 = param_1 + (uint)*param_2 * 4;
  if (param_2[1] == 1) {
    puVar1 = *(uint **)(param_1 + 0x18);
  }
  else {
    puVar1 = *(uint **)(param_1 + 0x58);
  }
  uVar2 = *puVar1 & 0xffdfffff;
  if (param_2[3] == 3 || param_2[3] == 2) {
    uVar2 = uVar2 | 0x10000000;
  }
  *puVar1 = uVar2;
  return 0;
}

// ===== 0002e20e DCD_HandleOutEP_ISR_frag_0002e20e

/* compiler fragment; callers: DCD_HandleOutEP_ISR */

uint DCD_HandleOutEP_ISR_frag_0002e20e(int param_1)

{
  return (*(uint *)(*(int *)(param_1 + 0x10) + 0x1c) & *(uint *)(*(int *)(param_1 + 0x10) + 0x18))
         >> 0x10;
}

// ===== 0002e21a DCD_HandleOutEP_ISR_frag_0002e21a

/* compiler fragment; callers: DCD_HandleOutEP_ISR */

uint DCD_HandleOutEP_ISR_frag_0002e21a(int param_1,int param_2)

{
  return *(uint *)(*(int *)(param_1 + 0x10) + 0x14) &
         *(uint *)(*(int *)(param_1 + param_2 * 4 + 0x58) + 8);
}

// ===== 0002e22a DCD_HandleInEP_ISR_frag_0002e22a

/* compiler fragment; callers: DCD_HandleInEP_ISR */

uint DCD_HandleInEP_ISR_frag_0002e22a(int param_1)

{
  return *(uint *)(*(int *)(param_1 + 0x10) + 0x1c) & *(uint *)(*(int *)(param_1 + 0x10) + 0x18) &
         0xffff;
}

// ===== 0002e236 USB_OTG_EP0_OutStart

/* USB core driver */

void USB_OTG_EP0_OutStart(int param_1)

{
  *(undefined4 *)(param_1 + 0x3c0) = 0x40;
  *(undefined4 *)(param_1 + 0x3c8) = 0x40;
  *(undefined4 *)(param_1 + 0x3cc) = 0x40;
  *(undefined4 *)(*(int *)(param_1 + 0x58) + 0x10) = DAT_0002e294;
  *(undefined1 *)(param_1 + 0x654) = 0;
  if (*(char *)(param_1 + 3) == '\x01') {
    *(int *)(*(int *)(param_1 + 0x58) + 0x14) = param_1 + 0x62c;
    **(undefined4 **)(param_1 + 0x58) = 0x80008000;
  }
  return;
}

// ===== 0002ec26 DCD_HandleInEP_ISR

/* USB device interrupt */

undefined8 DCD_HandleInEP_ISR(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint unaff_r5;
  int iVar2;
  uint uVar3;
  uint unaff_r8;
  int *unaff_r9;
  char in_ZR;
  bool bVar4;
  bool bVar5;
  
  DCD_HandleInEP_ISR_frag_0002e22a();
  nop_0002eda8();
  while (in_ZR == '\0') {
    if ((int)(unaff_r8 << 0x1f) < 0) {
      iVar1 = *(int *)(param_1 + 0x10);
      uVar3 = ((*(uint *)(iVar1 + 0x34) >> (unaff_r5 & 0xff) & 1) << 7 | *(uint *)(iVar1 + 0x10)) &
              *(uint *)(*(int *)(param_1 + (unaff_r5 & 0xff) * 4 + 0x18) + 8);
      iVar2 = param_1 + unaff_r5 * 4;
      if ((int)(uVar3 << 0x1f) < 0) {
        *(uint *)(iVar1 + 0x34) = *(uint *)(iVar1 + 0x34) & ~(1 << (unaff_r5 & 0xff));
        uVar3 = 1;
        *(undefined4 *)(*(int *)(iVar2 + 0x18) + 8) = 1;
        (**(code **)(*unaff_r9 + 4))(param_1,unaff_r5 & 0xff);
        bVar4 = *(char *)(param_1 + 3) == '\x01';
        bVar5 = bVar4 && unaff_r5 == 0;
        if (bVar4 && unaff_r5 == 0) {
          bVar5 = *(char *)(param_1 + 0x121) == '\x04';
        }
        if (bVar5) {
          USB_OTG_EP0_OutStart(param_1);
          *(undefined1 *)(param_1 + 0x121) = 0;
        }
      }
      if ((int)(uVar3 << 0x1c) < 0) {
        uVar3 = 8;
        *(undefined4 *)(*(int *)(iVar2 + 0x18) + 8) = 8;
      }
      if ((int)(uVar3 << 0x1b) < 0) {
        uVar3 = 0x10;
        *(undefined4 *)(*(int *)(iVar2 + 0x18) + 8) = 0x10;
      }
      if ((int)(uVar3 << 0x19) < 0) {
        uVar3 = 0x40;
        *(undefined4 *)(*(int *)(iVar2 + 0x18) + 8) = 0x40;
      }
      if ((int)(uVar3 << 0x1e) < 0) {
        uVar3 = 2;
        *(undefined4 *)(*(int *)(iVar2 + 0x18) + 8) = 2;
      }
      if ((int)(uVar3 << 0x18) < 0) {
        DCD_WriteEmptyTxFifo(param_1,unaff_r5);
        *(undefined4 *)(*(int *)(iVar2 + 0x18) + 8) = 0x80;
      }
    }
    unaff_r5 = unaff_r5 + 1;
    unaff_r8 = unaff_r8 >> 1;
    in_ZR = unaff_r8 == 0;
  }
  return CONCAT44(param_4,1);
}

// ===== 0002ece8 DCD_HandleOutEP_ISR

/* USB device interrupt */

undefined8 DCD_HandleOutEP_ISR(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint unaff_r5;
  int iVar5;
  uint unaff_r8;
  int *unaff_r9;
  char in_ZR;
  bool bVar6;
  bool bVar7;
  
  DCD_HandleOutEP_ISR_frag_0002e20e();
  nop_0002eda8();
  while (in_ZR == '\0') {
    if ((int)(unaff_r8 << 0x1f) < 0) {
      iVar1 = DCD_HandleOutEP_ISR_frag_0002e21a(param_1,unaff_r5 & 0xff);
      iVar5 = param_1 + unaff_r5 * 4;
      if (iVar1 << 0x1f < 0) {
        iVar1 = 1;
        *(undefined4 *)(*(int *)(iVar5 + 0x58) + 8) = 1;
        if (*(char *)(param_1 + 3) == '\x01') {
          iVar2 = unaff_r5 * 0x28 + param_1;
          uVar3 = *(uint *)(iVar2 + 0x3b4);
          if (*(uint *)(iVar2 + 0x3c0) <= *(uint *)(iVar2 + 0x3b4)) {
            uVar3 = *(uint *)(iVar2 + 0x3c0);
          }
          uVar4 = *(uint *)(*(int *)(iVar5 + 0x58) + 0x10) & 0x7ffff;
          *(uint *)(iVar2 + 0x3c4) = uVar3 - uVar4;
          if (unaff_r5 != 0) {
            *(uint *)(iVar2 + 0x3c4) = *(int *)(iVar2 + 0x3c0) - uVar4;
          }
        }
        (**(code **)*unaff_r9)(param_1,unaff_r5 & 0xff);
        bVar6 = *(char *)(param_1 + 3) == '\x01';
        bVar7 = bVar6 && unaff_r5 == 0;
        if (bVar6 && unaff_r5 == 0) {
          bVar7 = *(char *)(param_1 + 0x121) == '\x05';
        }
        if (bVar7) {
          USB_OTG_EP0_OutStart(param_1);
          *(undefined1 *)(param_1 + 0x121) = 0;
        }
      }
      if (iVar1 << 0x1e < 0) {
        *(undefined4 *)(*(int *)(iVar5 + 0x58) + 8) = 2;
      }
      iVar1 = DCD_HandleOutEP_ISR_frag_0002e21a(param_1,unaff_r5 & 0xff);
      if (iVar1 << 0x1c < 0) {
        (**(code **)(*unaff_r9 + 8))(param_1);
        *(undefined4 *)(*(int *)(iVar5 + 0x58) + 8) = 8;
      }
    }
    unaff_r5 = unaff_r5 + 1;
    unaff_r8 = unaff_r8 >> 1;
    in_ZR = unaff_r8 == 0;
  }
  return CONCAT44(param_4,1);
}

// ===== 0002eda8 nop_0002eda8

/* compiler fragment; callers: DCD_HandleInEP_ISR,DCD_HandleOutEP_ISR */

void nop_0002eda8(void)

{
  return;
}

// ===== 0002edc0 DCD_WriteEmptyTxFifo

/* USB device interrupt */

undefined8 DCD_WriteEmptyTxFifo(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint extraout_r1;
  uint uVar4;
  bool bVar5;
  
  iVar1 = param_2 * 0x28 + param_1;
  uVar3 = *(uint *)(iVar1 + 0x144);
  uVar2 = *(int *)(iVar1 + 0x140) - uVar3;
  uVar4 = *(uint *)(iVar1 + 0x134);
  if (uVar2 < *(uint *)(iVar1 + 0x134)) {
    uVar4 = uVar2;
  }
  while( true ) {
    uVar2 = *(uint *)(*(int *)(param_1 + param_2 * 4 + 0x18) + 0x18) & 0xffff;
    bVar5 = uVar2 <= uVar4 + 3 >> 2;
    if (!bVar5) {
      uVar2 = *(uint *)(iVar1 + 0x140);
      uVar3 = *(uint *)(iVar1 + 0x144);
    }
    if ((bVar5 || uVar2 <= uVar3) || (uVar2 == 0)) break;
    uVar4 = *(uint *)(iVar1 + 0x134);
    if (uVar2 - uVar3 < *(uint *)(iVar1 + 0x134)) {
      uVar4 = uVar2 - uVar3;
    }
    USB_OTG_WritePacket(param_1,*(undefined4 *)(iVar1 + 0x138),param_2 & 0xff,uVar4 & 0xffff);
    *(uint *)(iVar1 + 0x138) = *(int *)(iVar1 + 0x138) + uVar4;
    *(uint *)(iVar1 + 0x144) = uVar4 + *(int *)(iVar1 + 0x144);
    uVar3 = extraout_r1;
  }
  return CONCAT44(param_4,1);
}

// ===== 00034790 USBD_HID_Init

/* EP 0x81/0x01, 64 bytes */

undefined4 USBD_HID_Init(undefined4 param_1)

{
  DCD_EP_Open(param_1,0x81,0x40,3);
  DCD_EP_Open(param_1,1,0x40,3);
  DCD_EP_PrepareRx(param_1,1,PTR_DAT_00034868,4);
  DCD_SetEPStatus(param_1,1,0x3000);
  return 0;
}

// ===== 00034880 USBD_HID_DataOut

/* re-arm OUT endpoint */

undefined4 USBD_HID_DataOut(undefined4 param_1)

{
  DCD_EP_PrepareRx(param_1,1,DAT_0003488c,4);
  DCD_SetEPStatus(param_1,1,0x3000);
  return 0;
}

