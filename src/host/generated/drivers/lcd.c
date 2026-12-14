/*
 * drivers/lcd.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00018e9c Lcd_WriteData_frag_00018e9c

/* compiler fragment; callers: Lcd_WriteData */

void Lcd_WriteData_frag_00018e9c(undefined4 param_1)

{
  do {
  } while (-1 < (int)(DAT_00019290[5] << 0x1a));
  *DAT_00019290 = param_1;
  return;
}

// ===== 00018e9e Lcd_SpiWrite

/* wait TX empty, write SPI data register */

void Lcd_SpiWrite(undefined4 param_1)

{
  do {
  } while (-1 < (int)(DAT_00019290[5] << 0x1a));
  *DAT_00019290 = param_1;
  return;
}

// ===== 00018ea0 frag_00018ea0

/* compiler fragment; callers:  */

void frag_00018ea0(undefined4 param_1)

{
  do {
  } while (-1 < (int)(DAT_00019290[5] << 0x1a));
  *DAT_00019290 = param_1;
  return;
}

// ===== 00018eb2 Lcd_SpiWaitIdle

void Lcd_SpiWaitIdle(void)

{
  do {
  } while (*DAT_00019294 << 0x1e < 0);
  return;
}

// ===== 00018ec2 Lcd_GpioInit

void Lcd_GpioInit(void)

{
  undefined4 uVar1;
  ushort *puVar2;
  undefined4 local_30;
  uint uStack_2c;
  undefined1 auStack_28 [11];
  undefined1 local_1d;
  undefined2 local_1c;
  undefined1 local_1a;
  undefined1 local_19;
  undefined1 local_18;
  undefined1 local_17;
  undefined1 local_16;
  undefined1 local_15;
  undefined1 local_14;
  undefined1 local_13;
  undefined2 local_12;
  undefined2 local_10;
  
  local_30 = 0;
  uStack_2c = 0;
  __aeabi_memclr(auStack_28,0x1a);
  local_30 = CONCAT31(local_30._1_3_,1);
  uStack_2c = uStack_2c & 0xff0000ff;
  PORT_Init(1,0x4000,&local_30);
  PORT_Init(1,0x2000,&local_30);
  PORT_Init(1,4,&local_30);
  puVar2 = DAT_00019298;
  uVar1 = DAT_00019290;
  *DAT_00019298 = *DAT_00019298 | 0x2000;
  *puVar2 = *puVar2 | 0x4000;
  PWC_Fcg1PeriphClockCmd(0x80000,1);
  PORT_fn_L725(1,0x400,0x2c,0);
  PORT_fn_L725(1,0x8000,0x2f,0);
  local_1a = 1;
  local_17 = 0;
  local_19 = 4;
  local_18 = 0;
  local_1c = 0;
  local_1d = 0;
  local_16 = 1;
  local_15 = 1;
  local_13 = 0;
  local_12 = 0;
  local_10 = 0;
  local_14 = 1;
  SPI_Init(uVar1,auStack_28);
  SPI_Cmd(uVar1,1);
  return;
}

// ===== 00018f96 Lcd_WriteCommand

void Lcd_WriteCommand(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_00019298;
  DAT_00019298[1] = DAT_00019298[1] | 4;
  puVar1[1] = puVar1[1] | 0x4000;
  Lcd_WriteData_frag_00018e9c();
  Lcd_SpiWaitIdle();
  *puVar1 = *puVar1 | 0x4000;
  return;
}

// ===== 00018fa4 Lcd_WritePixels

/* repeat a 16-bit colour N times */

undefined4 Lcd_WritePixels(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  ushort *puVar1;
  uint *puVar2;
  
  puVar2 = DAT_0001929c;
  puVar1 = DAT_00019298;
  *DAT_0001929c = *DAT_0001929c & 0xfffff0ff | 0xc00;
  *puVar1 = *puVar1 | 4;
  puVar1[1] = puVar1[1] | 0x4000;
  while (param_2 != 0) {
    Lcd_SpiWrite(param_1);
    param_2 = param_2 + -1;
  }
  Lcd_SpiWaitIdle();
  *puVar1 = *puVar1 | 0x4000;
  *puVar2 = *puVar2 & 0xfffff0ff | 0x400;
  return param_4;
}

// ===== 00018ff0 Lcd_WriteData

void Lcd_WriteData(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_00019298;
  *DAT_00019298 = *DAT_00019298 | 4;
  puVar1[1] = puVar1[1] | 0x4000;
  Lcd_WriteData_frag_00018e9c();
  Lcd_SpiWaitIdle();
  *puVar1 = *puVar1 | 0x4000;
  return;
}

// ===== 00019016 Lcd_SetWindow

/* column/row address set (0x2A/0x2B/0x2C) */

void Lcd_SetWindow(undefined2 param_1,undefined2 param_2,undefined2 param_3,uint param_4)

{
  Lcd_WriteCommand(0x2a);
  Lcd_WritePixels(param_1,1);
  Lcd_WritePixels(param_3,1);
  Lcd_WriteCommand(0x2b);
  Lcd_WritePixels(param_2,1);
  Lcd_WritePixels(param_4 & 0xffff,1);
  Lcd_WriteCommand(0x2c,param_4);
  return;
}

// ===== 00019058 Lcd_InitController_thunk

/* callgraph 0.91 from 0x0801e650 */

void Lcd_InitController_thunk(void)

{
  int iVar1;
  
  vTaskDelay(10);
  iVar1 = DAT_00019298;
  Lcd_InitController_thunk_frag_000191d8();
  *(ushort *)(iVar1 + 2) = *(ushort *)(iVar1 + 2) | 0x2000;
  vTaskDelay(10);
  Lcd_InitController_thunk_frag_000191d8();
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
  Lcd_InitController_thunk_frag_000191d4();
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
  Lcd_InitController_thunk_frag_000191d4();
  Lcd_InitController_thunk_frag_000191d4();
  Lcd_InitController_thunk_frag_000191d4();
  Lcd_WriteData(0x23);
  Lcd_WriteCommand(0x28);
  return;
}

// ===== 000191d4 Lcd_InitController_thunk_frag_000191d4

/* compiler fragment; callers: Lcd_InitController_thunk */

void Lcd_InitController_thunk_frag_000191d4(void)

{
  Lcd_WriteData(0x1f);
  return;
}

// ===== 000191d8 Lcd_InitController_thunk_frag_000191d8

/* compiler fragment; callers: Lcd_InitController_thunk */

void Lcd_InitController_thunk_frag_000191d8(void)

{
  ushort *unaff_r4;
  
  *unaff_r4 = *unaff_r4 | 0x2000;
  vTaskDelay(10);
  return;
}

// ===== 000191fc Lcd_BeginWrite

undefined4 Lcd_BeginWrite(void)

{
  ushort *puVar1;
  undefined4 unaff_r7;
  
  Lcd_SetWindow();
  puVar1 = DAT_00019298;
  *DAT_00019298 = *DAT_00019298 | 4;
  puVar1[1] = puVar1[1] | 0x4000;
  *DAT_0001929c = *DAT_0001929c & 0xfffff0ff | 0xc00;
  return unaff_r7;
}

// ===== 0001921c Lcd_EndWrite

undefined4 Lcd_EndWrite(void)

{
  undefined4 unaff_r7;
  
  Lcd_SpiWaitIdle();
  *DAT_00019298 = *DAT_00019298 | 0x4000;
  *DAT_0001929c = *DAT_0001929c & 0xfffff0ff | 0x400;
  return unaff_r7;
}

// ===== 0001925e Lcd_FillRect

int Lcd_FillRect(int param_1,int param_2,int param_3,int param_4,undefined2 param_5)

{
  int iVar1;
  
  if (*DAT_000192a0 == '\0') {
    Lcd_SetWindow(param_1,param_2);
    iVar1 = Lcd_WritePixels(param_5,((param_3 - param_1) + 1) * ((param_4 - param_2) + 1),param_4);
    return iVar1;
  }
  *DAT_000192a0 = '\0';
  return param_4;
}

