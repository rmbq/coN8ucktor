/*
 * generated/app/main.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801e4b0 .. 0x0801e558
 */
#include "ghidra_types.h"

// ===== 0801e4b0 StartTask

/* Initial FreeRTOS task: board init, creates application tasks */

void StartTask(void)

{
  int iVar1;
  
  Board_Init();
  App_CreateTasks();
  vTaskDelay(500);
  Board_DetectModel();
  do {
    while( true ) {
      vTaskDelay(10);
      PcLink_Poll();
      if ((*DAT_0801e534 == '\0') || (iVar1 = Charger_NoneRunning(), iVar1 != 0)) break;
      TIM_SetCompare2(DAT_0801e538,0x640);
    }
    Led_Breathe();
  } while( true );
}

// ===== 0801e4f2 vApplicationGetIdleTaskMemory

/* static idle task TCB/stack */

void vApplicationGetIdleTaskMemory(int *param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  
  iVar1 = DAT_0801e53c;
  *param_1 = DAT_0801e53c;
  *param_2 = iVar1 + 0x54;
  *param_3 = 0x80;
  return;
}

// ===== 0801e502 main

/* SystemInit, NVIC_PriorityGroupConfig(NVIC_PriorityGroup_3), create StartTask, start scheduler */

longlong main(void)

{
  uint uVar1;
  
  SystemInit();
  NVIC_PriorityGroupConfig(0x300);
  uVar1 = 3;
  xTaskCreateStatic(DAT_0801e544,s_Start_Task_0801e54c,300,0,3,DAT_0801e540 + 0x54,DAT_0801e540);
  vTaskStartScheduler();
  return (ulonglong)uVar1 << 0x20;
}

// ===== 0801e548 assert_failed

/* StdPeriph USE_FULL_ASSERT hook (infinite loop) */

void assert_failed(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

