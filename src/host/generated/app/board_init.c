/*
 * generated/app/board_init.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802174c .. 0x080218a6
 */
#include "ghidra_types.h"

// ===== 0802174c IWDG_Setup

/* independent watchdog init */

void IWDG_Setup(void)

{
  int iVar1;
  
  RCC_RTCCLKCmd(1);
  do {
    iVar1 = RCC_GetFlagStatus(0x61);
  } while (iVar1 == 0);
  IWDG_WriteAccessCmd(0x5555);
  IWDG_SetPrescaler(5);
  IWDG_SetReload(0x3a9);
  IWDG_ReloadCounter();
  *DAT_0802320c = 0xcccc;
  return;
}

// ===== 08021780 Board_Init

/* all board peripherals */

void Board_Init(void)

{
  undefined1 uVar1;
  undefined4 unaff_r7;
  
  uVar1 = Boot_CheckRequest();
  *DAT_08021840 = uVar1;
  IWDG_Setup();
  Settings_Load();
  Lcd_Init();
  Board_GpioInit();
  Key_GpioInit();
  ADC_DMA_Init();
  Buzzer_Off_thunk();
  Settings_Apply();
  PcUart_GpioInit();
  SlaveUart_GpioInit(unaff_r7);
  return;
}

// ===== 080217b6 User_Task

/* FreeRTOS task "User Task" */

void User_Task(void)

{
  do {
    vTaskDelay(2);
    PcUart_PollRx();
    SlaveUpdate_Process(2);
    IWDG_ReloadCounter();
  } while( true );
}

// ===== 080217ce App_CreateTasks

/* Creates ADC Task (prio 11), User Task (prio 10), GUI Task (prio 4) */

undefined8 App_CreateTasks(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  
  puVar1 = DAT_08021844;
  uVar2 = xTaskCreateStatic(DAT_08021848,s_ADC_Task_08021854,300,0,0xb,DAT_08021844 + 0x42,
                            DAT_08021844 + 3);
  *puVar1 = uVar2;
  uVar2 = xTaskCreateStatic(DAT_0802184c,s_User_Task_08021860,200,0,10,puVar1 + 0x3c6,puVar1 + 0x2d)
  ;
  puVar1[2] = uVar2;
  puVar4 = puVar1 + 0x16e;
  uVar3 = 4;
  uVar2 = xTaskCreateStatic(DAT_08021850,s_GUI_Task_0802186c,600,0,4,puVar4,puVar1 + 0x18);
  puVar1[1] = uVar2;
  return CONCAT44(puVar4,uVar3);
}

// ===== 08021878 Delay_Hook_nop

void Delay_Hook_nop(void)

{
  return;
}

// ===== 0802187a Dac_SetCh1

/* WARNING: Removing unreachable block (ram,0x08023740) */
/* WARNING: Removing unreachable block (ram,0x0802371c) */
/* WARNING: Removing unreachable block (ram,0x08023726) */
/* WARNING: Removing unreachable block (ram,0x0802374e) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DAC_SetChannel1Data + software trigger */

undefined4 Dac_SetCh1(undefined4 param_1)

{
  undefined4 extraout_r3;
  
  DAC_SetChannel1Data(0,param_1);
  *_DAT_080237e4 = *_DAT_080237e4 | 1;
  return extraout_r3;
}

// ===== 08021890 Dac_SetCh2

/* WARNING: Removing unreachable block (ram,0x08023740) */
/* WARNING: Removing unreachable block (ram,0x08023726) */
/* WARNING: Removing unreachable block (ram,0x0802374e) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 Dac_SetCh2(undefined4 param_1)

{
  undefined4 extraout_r3;
  
  DAC_SetChannel2Data(0,param_1);
  *_DAT_080237e4 = *_DAT_080237e4 | 2;
  return extraout_r3;
}

