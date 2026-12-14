/*
 * generated/app/pc_link_usb.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801ac50 .. 0x0801af78
 */
#include "ghidra_types.h"

// ===== 0801ac50 Usb_Init

/* USB FS device init (HID) */

void Usb_Init(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  Usb_GpioInit();
  Set_USBClock();
  USB_Interrupts_Config();
  iVar1 = DAT_0801f538;
  *(int *)(DAT_0801f538 + 0x1c) = DAT_0801f538;
  *(undefined1 *)(iVar1 + 8) = 2;
  puVar2 = DAT_0801f53c;
  *(undefined4 **)(iVar1 + 0x20) = DAT_0801f53c;
  *(undefined4 *)(iVar1 + 0x24) = DAT_0801f540;
                    /* WARNING: Could not recover jumptable at 0x0801f536. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*puVar2)();
  return;
}

// ===== 0801ac66 PcLink_SendReply

/* USB EP1 IN 64-byte report */

void PcLink_SendReply(void)

{
  char *pcVar1;
  
  pcVar1 = DAT_0801adf4;
  if ((*DAT_0801adf4 != '\0') && (*DAT_0801adf8 == 5)) {
    USB_SIL_Write(0x81,DAT_0801adfc,0x40);
    SetEPTxValid(1);
    *pcVar1 = '\0';
  }
  return;
}

// ===== 0801ac8e PcCmd_GuiQuery

/* cmd 0xFE -> GUI state query, reply 0xFF */

ulonglong PcCmd_GuiQuery(undefined1 *param_1,int param_2)

{
  int iVar1;
  undefined4 unaff_r7;
  
  *param_1 = 0xff;
  iVar1 = Gui_Query(*(undefined1 *)(param_2 + 1),param_1 + 1);
  return CONCAT44(unaff_r7,iVar1 + 1) & 0xffffffff000000ff;
}

// ===== 0801aca4 PcLink_HandleFrame

/* dispatch PC (ISD Go) commands received over USB HID */

undefined4 PcLink_HandleFrame(undefined1 *param_1)

{
  char cVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined1 uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 unaff_r7;
  
  iVar5 = 0;
  cVar1 = param_1[3];
  if (cVar1 == '\0') {
    iVar5 = PcCmd_TestLink(DAT_0801ae00);
  }
  else if (cVar1 == -0x54) {
    iVar5 = PcCmd_SetSerial(DAT_0801ae00,param_1 + 3);
  }
  else if (cVar1 == -0x40) {
    iVar5 = PcCmd_Rename(DAT_0801ae00,param_1 + 3);
  }
  else if (cVar1 == -0x3e) {
    iVar5 = PcCmd_SetOption(DAT_0801ae00,param_1 + 3,param_1[2]);
  }
  else if (cVar1 == -0x38) {
    iVar5 = PcCmd_GetUID(DAT_0801ae00);
  }
  else if (cVar1 == -0x22) {
    iVar5 = PcCmd_GetChannel(DAT_0801ae00,param_1[4]);
  }
  else if (cVar1 == -0x20) {
    iVar5 = PcCmd_QueryDevice(DAT_0801ae00);
  }
  else if (cVar1 == -0x12) {
    iVar5 = PcCmd_SetFactory(DAT_0801ae00,param_1 + 3);
  }
  else if (cVar1 == -0x10) {
    iVar5 = PcCmd_AppUpdate(DAT_0801ae00,param_1 + 3);
  }
  else if (cVar1 == -4) {
    iVar5 = PcCmd_RebootToApp(DAT_0801ae00,param_1 + 3);
  }
  else if (cVar1 == -2) {
    iVar5 = PcCmd_GuiQuery(DAT_0801ae00,param_1 + 3);
  }
  puVar3 = DAT_0801ae04;
  uVar6 = 0;
  if (iVar5 != 0) {
    DAT_0801ae04[2] = (char)iVar5;
    puVar3[1] = *param_1;
    *puVar3 = param_1[1];
    puVar2 = DAT_0801adfc;
    *DAT_0801adfc = 2;
    uVar4 = Link_EncodeFrame(puVar2 + 0x40,puVar3,puVar2 + 2);
    puVar2[1] = uVar4;
    uVar6 = PcLink_SendReply();
  }
  if (cVar1 == -0x3e) {
    if (param_1[4] != 'Z') {
      return unaff_r7;
    }
    vTaskDelay(100);
  }
  else {
    if (cVar1 == -0x10) {
      if (param_1[4] != -0x54) {
        return unaff_r7;
      }
      *DAT_080129a0 = 1;
      vTaskDelay(500);
      vTaskDelay(100);
      Boot_SetMagic(0x1234);
      goto LAB_08012516;
    }
    if (cVar1 != -4) {
      return uVar6;
    }
    if (param_1[4] != -0x54) {
      return unaff_r7;
    }
    vTaskDelay(100);
  }
  vTaskDelay(100);
  Boot_SetMagic(0x5678);
LAB_08012516:
  DataSynchronizationBarrier(0xf);
  *DAT_08012980 = *DAT_08012980 & 0x700 | DAT_08012984;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0801ad94 PcLink_Poll

/* drain USB HID RX buffer into Link_ParseByte */

void PcLink_Poll(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined1 auStack_50 [68];
  
  if (*DAT_0801adf8 != 5) {
    return;
  }
  if (*DAT_0801ae08 != 0) {
    disableIRQinterrupts();
    uVar3 = (uint)*(byte *)(DAT_0801ae0c + 1);
    if (0x3e < uVar3) {
      uVar3 = 0x3e;
    }
    for (uVar2 = 0; uVar2 < uVar3; uVar2 = uVar2 + 1) {
      auStack_50[uVar2] = *(undefined1 *)(DAT_0801ae0c + uVar2 + 2);
    }
    *DAT_0801ae08 = 0;
    enableIRQinterrupts();
    for (uVar2 = 0; uVar2 < uVar3; uVar2 = uVar2 + 1) {
      iVar1 = Link_ParseByte(DAT_0801adf0,auStack_50[uVar2]);
      if (iVar1 != 0) {
        PcLink_HandleFrame();
      }
    }
  }
  return;
}

// ===== 0801ad9e PcLink_Poll_body

void PcLink_Poll_body(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined1 local_50 [68];
  
  if (*DAT_0801ae08 != 0) {
    disableIRQinterrupts();
    uVar3 = (uint)*(byte *)(DAT_0801ae0c + 1);
    if (0x3e < uVar3) {
      uVar3 = 0x3e;
    }
    for (uVar2 = 0; uVar2 < uVar3; uVar2 = uVar2 + 1) {
      local_50[uVar2] = *(undefined1 *)(DAT_0801ae0c + uVar2 + 2);
    }
    *DAT_0801ae08 = 0;
    enableIRQinterrupts();
    for (uVar2 = 0; uVar2 < uVar3; uVar2 = uVar2 + 1) {
      iVar1 = Link_ParseByte(DAT_0801adf0,local_50[uVar2]);
      if (iVar1 != 0) {
        PcLink_HandleFrame();
      }
    }
  }
  return;
}

// ===== 0801ae26 Link_PutByte

/* byte-stuffing: 0xAA is sent twice */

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

// ===== 0801ae38 Link_EncodeFrame

/* 0xAA, (src<<4)|dst, len, payload, sum8 */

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
    cVar4 = param_2[uVar5 + 3] + cVar4;
    uVar1 = Link_PutByte(param_1,param_2[uVar5 + 3],uVar1);
  }
  iVar2 = Link_PutByte(param_1,cVar4,uVar1);
  return iVar2 - (int)param_3;
}

// ===== 0801aea4 Link_ParseByte

/* receive state machine (sync/addr/len/data/chk) */

undefined1 * Link_ParseByte(undefined1 *param_1,uint param_2)

{
  char cVar1;
  undefined1 *puVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  
  puVar5 = (uint *)(param_1 + 0x104);
  if (param_2 == 0xaa) {
    iVar4 = (byte)param_1[0x10a] + 1;
    param_1[0x10a] = (char)iVar4;
    if (iVar4 * -0x80000000 < 0) {
      return (undefined1 *)0x0;
    }
  }
  else {
    if ((int)((uint)(byte)param_1[0x10a] << 0x1f) < 0) {
      param_1[0x103] = 1;
    }
    param_1[0x10a] = 0;
  }
  cVar1 = (char)param_2;
  switch(param_1[0x103]) {
  case 0:
    break;
  case 1:
    uVar3 = param_2 & 0xf;
    if ((uVar3 == (byte)param_1[0x109]) || (uVar3 == 0)) {
      param_1[0x103] = 2;
      param_1[1] = (char)uVar3;
      *param_1 = (char)(param_2 >> 4);
      param_1[0x108] = cVar1;
    }
    else {
      param_1[0x103] = 0;
    }
    break;
  case 2:
    *puVar5 = 0;
    param_1[2] = cVar1;
    param_1[0x108] = cVar1 + param_1[0x108];
    param_1[0x103] = 3;
    break;
  case 3:
    param_1[*puVar5 + 3] = cVar1;
    param_1[0x108] = cVar1 + param_1[0x108];
    uVar3 = *puVar5;
    *puVar5 = uVar3 + 1;
    if ((uint)(byte)param_1[2] <= uVar3 + 1) {
      param_1[0x103] = 4;
    }
    break;
  case 4:
    if (param_2 == (byte)param_1[0x108]) {
      param_1[0x103] = 5;
    }
    else {
      param_1[0x103] = 0;
    }
    break;
  default:
    param_1[0x103] = 0;
  }
  puVar2 = (undefined1 *)0x0;
  if (param_1[0x103] == '\x05') {
    param_1[0x103] = 0;
    puVar2 = param_1;
  }
  return puVar2;
}

