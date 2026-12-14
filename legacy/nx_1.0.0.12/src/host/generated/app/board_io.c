/*
 * generated/app/board_io.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08019518 .. 0x08019980
 */
#include "ghidra_types.h"

// ===== 08019518 Board_GpioInit

/* keys, LEDs, backlight PWM pins */

void Board_GpioInit(void)

{
  undefined4 uVar1;
  undefined2 local_30;
  undefined1 local_2e;
  undefined1 local_2d;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined2 local_18;
  undefined2 local_16;
  undefined1 local_14;
  
  RCC_APB2PeriphClockCmd(4,1);
  RCC_APB2PeriphClockCmd(8,1);
  RCC_APB1PeriphClockCmd(2,1);
  RCC_APB1PeriphClockCmd(4,1);
  RCC_APB2PeriphClockCmd(0x800,1);
  RCC_APB2PeriphClockCmd(1);
  local_30 = 0x140;
  local_2d = 0x18;
  local_2e = 1;
  GPIO_Init(DAT_080196fc,&local_30);
  local_30 = 0x80;
  local_2d = 0x18;
  local_2e = 1;
  GPIO_Init(DAT_08019700,&local_30);
  uVar1 = DAT_08019704;
  TIM_DeInit(DAT_08019704);
  local_18 = 999;
  local_16 = 0;
  local_1c = 0x30;
  local_14 = 0;
  TIM_TimeBaseInit(uVar1,&local_1c);
  local_2c = 0x60;
  local_2a = 1;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  TIM_OC1Init(uVar1,&local_2c);
  TIM_SetCompare1(uVar1,0);
  TIM_CtrlPWMOutputs(uVar1,1);
  TIM_Cmd(uVar1,1);
  uVar1 = DAT_08019708;
  TIM_DeInit(DAT_08019708);
  local_18 = 0x12bf;
  local_1c = 0;
  local_16 = 0;
  local_14 = 0;
  TIM_TimeBaseInit(uVar1,&local_1c);
  local_2c = 0x60;
  local_2a = 1;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  TIM_OC1Init(uVar1,&local_2c);
  TIM_Cmd(uVar1,1);
  uVar1 = DAT_0801970c;
  TIM_DeInit(DAT_0801970c);
  local_18 = 0x12bf;
  local_1c = 0;
  local_16 = 0;
  local_14 = 0;
  TIM_TimeBaseInit(uVar1,&local_1c);
  local_2c = 0x60;
  local_2a = 1;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  TIM_OC2Init(uVar1,&local_2c);
  TIM_Cmd(uVar1,1);
  return;
}

// ===== 08019674 Backlight_SetDuty

/* TIM3 compare */

void Backlight_SetDuty(undefined4 param_1)

{
  TIM_SetCompare1(DAT_08019708,param_1);
  return;
}

// ===== 0801967c Backlight_Default

void Backlight_Default(void)

{
  Backlight_SetDuty(0x30);
  return;
}

// ===== 08019680 Backlight_SetLevel

/* 6 brightness levels */

undefined8 Backlight_SetLevel(uint param_1)

{
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = DAT_08019714;
  uStack_c = DAT_08019718;
  if (5 < param_1) {
    param_1 = 5;
  }
  Backlight_SetDuty(*(undefined2 *)((int)&local_10 + param_1 * 2));
  return CONCAT44(uStack_c,local_10);
}

// ===== 080196a0 Led_Breathe

/* breathing LED via TIM4 compare (0..1600) */

void Led_Breathe(void)

{
  undefined2 uVar1;
  uint uVar2;
  
  uVar2 = (*DAT_08019710 + 1) % 0x12d;
  *DAT_08019710 = uVar2;
  if (uVar2 < 0x33) {
    uVar1 = 0;
  }
  else if (uVar2 < 0x97) {
    uVar1 = (undefined2)(((uVar2 - 0x32) * 0x12c0) / 300);
  }
  else if (uVar2 < 0xc9) {
    uVar1 = 0x640;
  }
  else {
    uVar1 = (undefined2)(((300 - uVar2) * 0x12c0) / 300);
  }
  TIM_SetCompare2(DAT_0801970c,uVar1);
  return;
}

// ===== 0801976c GUI_Init

/* emWin init (GUI_X_Config/LCD_X_Config) */

undefined4 GUI_Init(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  puVar1 = DAT_08019814;
  if (*(int *)(DAT_08019814 + 0x18) == 0) {
    *(undefined4 *)(DAT_08019814 + 0x18) = 1;
    GUI_X_Config();
    GUI_ALLOC_Init();
    LCD_X_Config();
    *(undefined4 *)(puVar1 + 0x1c) = DAT_08019818;
    *(undefined4 *)(puVar1 + 0x20) = *(undefined4 *)(puVar1 + 0x14);
    *(undefined1 **)(puVar1 + 0x14) = puVar1 + 0x1c;
  }
  *puVar1 = 0x2e;
  GUI_X_InitOS();
  iVar2 = DAT_0801981c;
  iVar3 = *(int *)(puVar1 + 0xc);
  *(int *)(iVar3 + 0x38) = iVar3;
  *(int *)(iVar3 + 0x3c) = iVar3 + 4;
  *(int *)(iVar3 + 0x40) = iVar3;
  *(int *)(iVar2 + 0x14) = iVar3 + 8;
  iVar3 = *(int *)(iVar2 + 0xa8 + (uint)*(byte *)(iVar3 + 0x11) * 4);
  (**(code **)(*(int *)(iVar3 + 0xc) + 0x30))(iVar3,iVar2 + 8);
  *(undefined4 *)(iVar2 + 0x9c) = DAT_08019820;
  *(undefined4 *)(iVar2 + 0x1c) = *(undefined4 *)(puVar1 + 8);
  *(int *)(iVar2 + 0x14) = *(int *)(puVar1 + 0xc) + 8;
  *(undefined1 *)(iVar2 + 0x18) = 1;
  uVar4 = WM_GetDesktopWindow();
  *(undefined4 *)(iVar2 + 0x48) = uVar4;
  *(undefined1 *)(iVar2 + 0xa0) = 3;
  *(undefined4 *)(iVar2 + 0x30) = 0xfffffff;
  *(undefined4 *)(iVar2 + 0x34) = 0xfffffff;
  LCD_SetBkColor(0);
  LCD_SetColor(0xffffff);
  *(undefined4 *)(puVar1 + 0x10) = DAT_08019824;
  uVar4 = GUI__InitLayers();
  LCD_SetOrg(0);
  WM_Init();
  GUI_ALLOC__InitBlocks();
  return uVar4;
}

// ===== 08019828 Gui_SetDefaultTheme

void Gui_SetDefaultTheme(void)

{
  GUI_Lock();
  *DAT_08019840 = DAT_0801983c;
  GUI_Unlock();
  return;
}

// ===== 08019844 GUI_Exec1

/* emWin: execute pending callbacks/redraws */

undefined4 GUI_Exec1(void)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  
  puVar2 = DAT_080198a0;
  uVar5 = 0;
  bVar1 = false;
  if (((code *)*DAT_080198a0 != (code *)0x0) && (iVar4 = (*(code *)*DAT_080198a0)(), iVar4 != 0)) {
    bVar1 = true;
  }
  iVar4 = WM_Exec1();
  puVar3 = DAT_080198a4;
  if (iVar4 != 0) {
    bVar1 = true;
  }
  if ((((code *)*DAT_080198a4 != (code *)0x0) && (iVar4 = (*(code *)*DAT_080198a4)(), iVar4 != 0))
     || (bVar1)) {
    do {
      uVar5 = 1;
      bVar1 = false;
      if (((code *)*puVar2 != (code *)0x0) && (iVar4 = (*(code *)*puVar2)(), iVar4 != 0)) {
        bVar1 = true;
      }
      iVar4 = WM_Exec1();
      if (iVar4 != 0) {
        bVar1 = true;
      }
    } while ((((code *)*puVar3 != (code *)0x0) && (iVar4 = (*(code *)*puVar3)(), iVar4 != 0)) ||
            (bVar1));
  }
  return uVar5;
}

// ===== 080198a8 Key_IsPressed

/* read key GPIO */

undefined8 Key_IsPressed(void)

{
  int iVar1;
  undefined4 unaff_r7;
  
  iVar1 = GPIO_ReadInputDataBit(DAT_08019978,0x200);
  return CONCAT44(unaff_r7,~-(uint)(iVar1 == 0) >> 0x1f);
}

// ===== 080198d2 Key_GpioInit

/* key inputs */

undefined8 Key_GpioInit(void)

{
  undefined4 uVar1;
  undefined2 local_10;
  undefined1 uStack_e;
  undefined1 local_d;
  undefined4 uStack_c;
  
  RCC_APB2PeriphClockCmd(4,1);
  RCC_APB2PeriphClockCmd(8,1);
  RCC_APB2PeriphClockCmd(0x10,1);
  RCC_APB2PeriphClockCmd(0x20,1);
  RCC_APB2PeriphClockCmd(1);
  GPIO_StructInit(&local_10);
  uVar1 = DAT_08019978;
  local_d = 4;
  local_10 = 0x200;
  GPIO_Init(DAT_08019978,&local_10);
  local_10 = 0x8000;
  GPIO_Init(DAT_0801997c,&local_10);
  local_d = 0x10;
  local_10 = 0x100;
  GPIO_Init(uVar1,&local_10);
  return CONCAT44(uStack_c,CONCAT13(local_d,CONCAT12(uStack_e,local_10)));
}

// ===== 08019944 ChainOut_Enable

/* PB6 high after slave handshake (starts slave address chain) */

undefined8 ChainOut_Enable(void)

{
  undefined4 uVar1;
  undefined2 local_10;
  undefined1 uStack_e;
  undefined1 local_d;
  undefined4 uStack_c;
  
  RCC_APB2PeriphClockCmd(8,1);
  GPIO_StructInit(&local_10);
  uVar1 = DAT_08019978;
  local_d = 0x10;
  local_10 = 0x40;
  GPIO_Init(DAT_08019978,&local_10);
  GPIO_SetBits(uVar1,0x40);
  return CONCAT44(uStack_c,CONCAT13(local_d,CONCAT12(uStack_e,local_10)));
}

