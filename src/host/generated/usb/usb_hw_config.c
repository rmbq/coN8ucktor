/*
 * generated/usb/usb_hw_config.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801f3dc .. 0x0801f544
 */
#include "ghidra_types.h"

// ===== 0801f3dc Usb_GpioInit

/* PA11/PA12, disconnect pin PA15 (JTAG remap) */

undefined8 Usb_GpioInit(void)

{
  undefined4 uVar1;
  undefined2 local_10;
  undefined1 local_e;
  undefined1 local_d;
  undefined4 uStack_c;
  
  RCC_APB2PeriphClockCmd(4,1);
  uVar1 = DAT_0801f4e4;
  local_10 = 0x1800;
  local_e = 3;
  local_d = 0x18;
  GPIO_Init(DAT_0801f4e4,&local_10);
  RCC_APB2PeriphClockCmd(1);
  RCC_APB2PeriphClockCmd(1);
  GPIO_PinRemapConfig(DAT_0801f4e8,1);
  local_10 = 0x8000;
  local_e = 3;
  local_d = 0x10;
  GPIO_Init(uVar1,&local_10);
  RCC_APB2PeriphClockCmd(4,1);
  USB_WakeupExti_Config();
  return CONCAT44(uStack_c,CONCAT13(local_d,CONCAT12(local_e,local_10)));
}

// ===== 0801f448 Set_USBClock

/* RCC_APB1 USB clock */

void Set_USBClock(void)

{
  RCC_APB1PeriphClockCmd(0x800000,1);
  return;
}

// ===== 0801f452 USB_Interrupts_Config

undefined4 USB_Interrupts_Config(void)

{
  undefined1 auStack_88 [128];
  
  NVIC_PriorityGroupConfig(0x300);
  NVIC_Init(auStack_88 + 0x80);
  return 0x1000114;
}

// ===== 0801f47c USB_Cable_Config

/* PA15 pull-up control */

void USB_Cable_Config(int param_1)

{
  int iVar1;
  int extraout_r1;
  int unaff_r4;
  char cVar2;
  
  cVar2 = param_1 == 0;
  if ((bool)cVar2) {
    gpio_lit_3(DAT_0801f4e4,0x8000);
    if (cVar2 == '\0') {
      cVar2 = unaff_r4 == DAT_0801a780;
    }
    if (cVar2 == '\0') {
      gpio_lit_2();
      if (cVar2 == '\0') {
        cVar2 = unaff_r4 == DAT_0801a788;
      }
      if (cVar2 == '\0') {
        iVar1 = gpio_lit_1();
        if (cVar2 == '\0') {
          cVar2 = unaff_r4 == DAT_0801a790;
          iVar1 = DAT_0801a790;
        }
        if (cVar2 == '\0') {
          cVar2 = unaff_r4 == DAT_0801a794;
          iVar1 = DAT_0801a794;
        }
        if (cVar2 == '\0') {
          gpio_assert3(iVar1,0x179);
        }
      }
    }
    if (extraout_r1 == 0) {
      gpio_assert3(0,0x17a);
    }
    *(int *)(unaff_r4 + 0x14) = extraout_r1;
    return;
  }
  GPIO_SetBits();
  return;
}

// ===== 0801f490 USB_WakeupExti_Config

/* EXTI line 18 */

undefined8 USB_WakeupExti_Config(void)

{
  undefined4 local_10;
  undefined1 uStack_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 uStack_9;
  
  EXTI_StructInit(&local_10);
  EXTI_ClearITPendingBit(0x40000);
  local_10 = 0x40000;
  local_b = 8;
  local_a = 1;
  EXTI_Init(&local_10);
  return CONCAT17(uStack_9,CONCAT16(local_a,CONCAT15(local_b,CONCAT14(uStack_c,local_10))));
}

// ===== 0801f4bc Get_SerialNum

/* UID -> USB string descriptor */

undefined4 Get_SerialNum(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 in_r3;
  int iVar3;
  
  iVar1 = DAT_0801f4f0;
  iVar3 = DAT_0801f4ec[1];
  if (DAT_0801f4ec[2] + *DAT_0801f4ec == 0) {
    return in_r3;
  }
  IntToUnicode(DAT_0801f4ec[2] + *DAT_0801f4ec,DAT_0801f4f0 + 2,8);
  uVar2 = IntToUnicode(iVar3,iVar1 + 0x12,4,in_r3);
  return uVar2;
}

// ===== 0801f4f4 IntToUnicode

void IntToUnicode(uint param_1,int param_2,int param_3)

{
  byte bVar1;
  uint uVar2;
  
  for (uVar2 = 0; (int)uVar2 < param_3; uVar2 = uVar2 + 1 & 0xff) {
    bVar1 = (byte)(param_1 >> 0x18);
    if (param_1 >> 0x1c < 10) {
      *(byte *)(param_2 + uVar2 * 2) = (bVar1 >> 4) + 0x30;
    }
    else {
      *(byte *)(param_2 + uVar2 * 2) = (bVar1 >> 4) + 0x37;
    }
    param_1 = param_1 << 4;
    *(undefined1 *)(param_2 + uVar2 * 2 + 1) = 0;
  }
  return;
}

