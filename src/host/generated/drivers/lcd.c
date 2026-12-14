/*
 * generated/drivers/lcd.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08010f00 .. 0x080113e4
 */
#include "ghidra_types.h"

// ===== 08010f7c WM_GetClientRect

/* emWin */

void WM_GetClientRect(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = param_4;
  GUI_Lock();
  iVar1 = *DAT_08010fbc;
  if (iVar1 == 0) {
    iVar1 = *(int *)(*DAT_08010fc0 + 0x48);
  }
  GUI_Lock();
  if (iVar1 != 0 && param_1 != 0) {
    local_10 = GUI_ALLOC_LockH();
    Rect_ToClient(local_10,param_1);
    GUI_ALLOC_UnlockH(&local_10);
  }
  GUI_Unlock();
  GUI_Unlock();
  return;
}

// ===== 08010fc4 Lcd_Init

/* SPI1 LCD controller init */

void Lcd_Init(void)

{
  undefined4 uVar1;
  uint *puVar2;
  int iVar3;
  undefined2 local_28;
  undefined1 local_26;
  undefined1 local_25;
  undefined2 local_24;
  undefined2 local_22;
  undefined4 local_20;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  
  *DAT_08011390 = *DAT_08011390 | 0x1000000;
  puVar2 = DAT_08011394;
  DAT_08011394[1] = 0;
  *puVar2 = *puVar2 | 1;
  RCC_APB2PeriphClockCmd(0x3c,1);
  RCC_APB2PeriphClockCmd(0x1000,1);
  RCC_APB2PeriphClockCmd(1);
  uVar1 = DAT_0801138c;
  SPI_I2S_DeInit(DAT_0801138c);
  GPIO_PinRemapConfig(1);
  GPIO_PinRemapConfig(DAT_08011398,1);
  iVar3 = DAT_0801139c;
  local_28 = 0x28;
  local_26 = 3;
  local_25 = 0x18;
  GPIO_Init(DAT_0801139c,&local_28);
  local_28 = 0x10;
  local_26 = 3;
  local_25 = 0x10;
  GPIO_Init(iVar3,&local_28);
  local_28 = 2;
  GPIO_Init(iVar3,&local_28);
  local_28 = 1;
  GPIO_Init(iVar3,&local_28);
  *(undefined4 *)(iVar3 + 0x10) = 1;
  *(undefined4 *)(iVar3 + 0x10) = 2;
  SPI_StructInit(&local_24);
  local_24 = 0xc000;
  local_22 = 0x104;
  local_20 = 0;
  local_1c = 0;
  local_1a = 0x200;
  local_18 = 8;
  local_16 = 0;
  SPI_Init(uVar1,&local_24);
  SPI_Cmd(uVar1,1);
  return;
}

// ===== 080110ba Lcd_Delay

void Lcd_Delay(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = DAT_080113a0;
  iVar2 = *DAT_080113a0;
  *DAT_080113a4 = iVar2;
  do {
  } while ((uint)(*piVar1 - iVar2) < 0x30);
  return;
}

// ===== 080110cc Lcd_WriteCommand

void Lcd_WriteCommand(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_080113a8;
  DAT_080113a8[1] = 0x10;
  puVar1[1] = 2;
  Lcd_SpiWrite();
  Lcd_Delay();
  *puVar1 = 2;
  return;
}

// ===== 080110e6 Lcd_WriteDataBuf

void Lcd_WriteDataBuf(undefined1 *param_1,int param_2)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_080113a8;
  *DAT_080113a8 = 0x10;
  puVar1[1] = 2;
  while (param_2 != 0) {
    Lcd_SpiWrite(*param_1);
    param_1 = param_1 + 1;
    param_2 = param_2 + -1;
  }
  Lcd_Delay();
  *puVar1 = 2;
  return;
}

// ===== 08011148 Lcd_WriteData

void Lcd_WriteData(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_080113a8;
  *DAT_080113a8 = 0x10;
  puVar1[1] = 2;
  Lcd_SpiWrite();
  Lcd_Delay();
  *puVar1 = 2;
  return;
}

// ===== 08011162 Lcd_SetWindow

/* column/row address set */

undefined8
Lcd_SetWindow(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 local_10;
  undefined1 local_f;
  undefined1 local_e;
  undefined1 local_d;
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_9;
  
  local_c = (undefined1)((uint)param_1 >> 8);
  local_b = (undefined1)param_1;
  local_a = (undefined1)((uint)param_3 >> 8);
  local_9 = (undefined1)param_3;
  local_10 = (undefined1)((uint)param_2 >> 8);
  local_f = (undefined1)param_2;
  local_e = (undefined1)((uint)param_4 >> 8);
  local_d = (undefined1)param_4;
  Lcd_WriteCommand(0x2a);
  Lcd_WriteDataBuf(&local_c,4);
  Lcd_WriteCommand(0x2b);
  Lcd_WriteDataBuf(&local_10,4);
  Lcd_WriteCommand(0x2c);
  return CONCAT17(local_9,CONCAT16(local_a,CONCAT15(local_b,CONCAT14(local_c,CONCAT13(local_d,
                                                  CONCAT12(local_e,CONCAT11(local_f,local_10)))))));
}

// ===== 080111a8 Lcd_DisplayOn

/* command 0x29 */

void Lcd_DisplayOn(void)

{
  Lcd_WriteCommand(0x29);
  return;
}

// ===== 080111b0 Lcd_InitController

/* sleep-out 0x11, porch 0xB2, ... (ST7789-style command set) */

void Lcd_InitController(void)

{
  undefined4 *puVar1;
  
  vTaskDelay(10);
  puVar1 = DAT_080113a8;
  *DAT_080113a8 = 1;
  vTaskDelay(10);
  puVar1[1] = 1;
  vTaskDelay(10);
  *puVar1 = 1;
  vTaskDelay(10);
  Lcd_WriteCommand(0x11);
  vTaskDelay(0x78);
  Lcd_WriteCommand(0xb2);
  Lcd_WriteData(0xc);
  Lcd_WriteData(0xc);
  Lcd_WriteData(0);
  Lcd_WriteData(0x33);
  Lcd_WriteData(0x33);
  Lcd_WriteCommand(0xb7);
  Lcd_WriteData(0x35);
  Lcd_WriteCommand(0x3a);
  Lcd_WriteData(5);
  Lcd_WriteCommand(0x36);
  Lcd_WriteData(0xc0);
  Lcd_WriteCommand(0x21);
  Lcd_WriteCommand(0xbb);
  Lcd_WriteData(0x1c);
  Lcd_WriteCommand(0xc2);
  Lcd_WriteData(1);
  Lcd_WriteCommand(0xc3);
  Lcd_WriteData(0x55);
  Lcd_WriteCommand(0xc4);
  Lcd_WriteData(0x20);
  Lcd_WriteCommand(0xc6);
  Lcd_WriteData(0xf);
  Lcd_WriteCommand(0xd0);
  Lcd_WriteData(0xa4);
  Lcd_WriteData(0xa1);
  Lcd_WriteCommand(0xe0);
  Lcd_WriteData(0xd0);
  Lcd_WriteData(0);
  Lcd_WriteData(5);
  Lcd_WriteData(0xd);
  Lcd_WriteData(0xf);
  Lcd_WriteData(0x2b);
  Lcd_WriteData(0x3b);
  Lcd_WriteData(0x44);
  Lcd_WriteData(0x4a);
  Lcd_WriteData(0x18);
  Lcd_WriteData(0xf);
  Lcd_WriteData(0xb);
  Lcd_WriteData(0x1f);
  Lcd_WriteData(0x22);
  Lcd_WriteCommand(0xe1);
  Lcd_WriteData(0xd0);
  Lcd_WriteData(0);
  Lcd_WriteData(5);
  Lcd_WriteData(0xd);
  Lcd_WriteData(0x10);
  Lcd_WriteData(0x2b);
  Lcd_WriteData(0x3d);
  Lcd_WriteData(0x54);
  Lcd_WriteData(0x50);
  Lcd_WriteData(0x2f);
  Lcd_WriteData(0x1f);
  Lcd_WriteData(0x1f);
  Lcd_WriteData(0x1f);
  Lcd_WriteData(0x23);
  Lcd_WriteCommand(0x28);
  return;
}

// ===== 0801135c Lcd_BeginWrite

undefined4
Lcd_BeginWrite(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
              undefined4 param_5)

{
  undefined4 *puVar1;
  
  Lcd_SetWindow(param_2,param_3,param_4,param_5);
  puVar1 = DAT_080113a8;
  *DAT_080113a8 = 0x10;
  puVar1[1] = 2;
  return param_1;
}

// ===== 0801137a Lcd_EndWrite

undefined4 Lcd_EndWrite(undefined4 param_1)

{
  Lcd_Delay();
  *DAT_080113a8 = 2;
  return param_1;
}

// ===== 080113ac Lcd_WritePixel

/* RGB565 */

void Lcd_WritePixel(undefined4 param_1,uint param_2)

{
  Lcd_SpiWrite(param_2 >> 8 & 0xff);
  Lcd_SpiWrite(param_2 & 0xff);
  return;
}

// ===== 080113c4 Lcd_FillRect

undefined4 Lcd_FillRect(int param_1,int param_2,int param_3,int param_4,uint param_5)

{
  undefined4 *puVar1;
  undefined4 extraout_r3;
  int iVar2;
  
  Lcd_SetWindow();
  puVar1 = DAT_080113a8;
  *DAT_080113a8 = 0x10;
  puVar1[1] = 2;
  iVar2 = ((param_3 - param_1) + 1) * ((param_4 - param_2) + 1);
  while (iVar2 != 0) {
    Lcd_SpiWrite(param_5 >> 8 & 0xff);
    Lcd_SpiWrite(param_5 & 0xff);
    iVar2 = iVar2 + -1;
  }
  Lcd_Delay();
  *puVar1 = 2;
  return extraout_r3;
}

