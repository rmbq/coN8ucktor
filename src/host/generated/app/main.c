/*
 * app/main.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00021828 StartTask_GetTicks

/* reads the StartTask 10 ms counter */

undefined4 StartTask_GetTicks(void)

{
  return *DAT_00021b40;
}

// ===== 00021844 SystemClock_Init

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* XTAL + MPLL; PLL multiplier from bootloader flag at 0x404 */

void SystemClock_Init(void)

{
  undefined4 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  int iVar4;
  uint uVar5;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  undefined1 local_17;
  undefined1 local_16;
  undefined1 local_15;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 local_10;
  undefined1 local_f;
  undefined1 local_e;
  undefined1 local_d;
  undefined2 local_c;
  
  __aeabi_memclr(&local_18,7);
  local_20 = 0;
  local_1c = 0;
  local_17 = 1;
  local_15 = 1;
  local_14 = 2;
  local_13 = 2;
  local_28 = 0;
  local_24 = 0;
  local_12 = 1;
  local_18 = 0;
  local_16 = 0;
  CLK_SysClkConfig(&local_18);
  CLK_SetPeriClkSource(0);
  CLK_XtalCmd(1);
  do {
    iVar4 = CLK_GetFlagStatus(0);
  } while (iVar4 != 1);
  uVar5 = _DAT_00000404 & 1;
  if (uVar5 == 0) {
    local_1c._2_2_ = 2;
    uVar3 = 0x20;
  }
  else {
    local_1c._2_2_ = 1;
    uVar3 = 0x15;
  }
  local_1c = CONCAT22(local_1c._2_2_,uVar3);
  local_20 = CONCAT13(local_20._3_1_,0x20202);
  CLK_HrcCmd(1);
  CLK_MpllConfig(&local_20);
  EFM_Unlock();
  SRAM_SetWait(5);
  EFM_frag_00025b24();
  CLK_MpllCmd(1);
  do {
    iVar4 = CLK_GetFlagStatus(2);
  } while (iVar4 != 1);
  CLK_SetSysClkSource(5);
  uVar1 = local_28;
  if (uVar5 == 0) {
    local_24 = 0x20018;
    uVar2 = 5;
  }
  else {
    local_24 = 0x20024;
    uVar2 = 6;
  }
  local_28._3_1_ = SUB41(uVar1,3);
  local_28._0_3_ = CONCAT12(uVar2,CONCAT11(uVar2,uVar2));
  CLK_UpllConfig(&local_28);
  CLK_UpllCmd(1);
  do {
    iVar4 = CLK_GetFlagStatus(3);
  } while (iVar4 != 1);
  CLK_SetUsbClkSource(0xb);
  PWC_Fcg0PeriphClockCmd(1,1);
  PWC_Fcg0PeriphClockCmd(0x10,1);
  PWC_Fcg0PeriphClockCmd(0x100,1);
  PWC_Fcg0PeriphClockCmd(0x400,1);
  local_10 = 0xf;
  local_f = 4;
  local_e = 5;
  local_d = 0;
  local_c = 0;
  SRAM_Init(&local_10);
  return;
}

// ===== 0002198c User_Task

/* FreeRTOS task: PC UART link, slave update, watchdog */

void User_Task(void)

{
  PcUart_Init(0x1c200);
  do {
    vTaskDelay(2);
    PcUart_Poll();
    SlaveUpdate_Process(2);
    Wdt_Feed();
  } while( true );
}

// ===== 00021a26 Board_Init

int Board_Init(void)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 unaff_lr;
  
  uVar1 = Board_ReadBootFlag();
  *DAT_00021b50 = uVar1;
  Board_Init_frag_00023060();
  Lcd_GpioInit();
  Board_GpioInit();
  Key_GpioInit();
  Adc_Init();
  Settings_Apply();
  SlaveUart_Init(0x1c200);
  iVar2 = DAT_00026334 + 0x660;
  USBD_Init(DAT_00026334,1,DAT_0002633c,DAT_00026338,iVar2,unaff_lr);
  return iVar2;
}

// ===== 00021a58 App_CreateTasks

/* strings 1.00 from 0x080217ce */

undefined8 App_CreateTasks(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  
  puVar1 = DAT_00021b54;
  uVar2 = xTaskCreateStatic(DAT_00021b58,s_ADC_Task_00021b78,0x80,0,5,DAT_00021b54 + 0x45,
                            DAT_00021b54 + 3);
  *puVar1 = uVar2;
  uVar2 = xTaskCreateStatic(DAT_00021b5c,s_GUI_Task_00021b84,600,0,2,puVar1 + 0xc5,puVar1 + 0x19);
  puVar1[1] = uVar2;
  puVar4 = puVar1 + 0x31d;
  uVar3 = 4;
  uVar2 = xTaskCreateStatic(DAT_00021b60,s_User_Task_00021b90,200,0,4,puVar4,puVar1 + 0x2f);
  puVar1[2] = uVar2;
  return CONCAT44(puVar4,uVar3);
}

// ===== 00021ac6 StartTask

void StartTask(void)

{
  undefined4 uVar1;
  char *pcVar2;
  int *piVar3;
  int iVar4;
  
  Board_Init();
  App_CreateTasks();
  piVar3 = DAT_00021b6c;
  pcVar2 = DAT_00021b68;
  uVar1 = DAT_00021b64;
  do {
    while( true ) {
      vTaskDelay(10);
      PcLink_Poll();
      *piVar3 = *piVar3 + 1;
      if ((*pcVar2 == '\0') || (iVar4 = Charger_NoneRunning(), iVar4 != 0)) break;
      TIMERA_SetCompareValue(uVar1,1,0x640);
      TIMERA_CompareCmd(uVar1,1,1);
    }
    Led_Breathe();
  } while( true );
}

// ===== 00021b12 main

/* strings 1.00 from 0x0801e502 */

longlong main(void)

{
  uint uVar1;
  
  SystemClock_Init();
  uVar1 = 1;
  xTaskCreateStatic(DAT_00021b74,s_Start_Task_00021b9c,300,0,1,DAT_00021b70 + 0x58,DAT_00021b70);
  vTaskStartScheduler();
  return (ulonglong)uVar1 << 0x20;
}

// ===== 00023060 Board_Init_frag_00023060

/* compiler fragment; callers: Board_Init */

void Board_Init_frag_00023060(void)

{
  int iVar1;
  undefined2 uVar2;
  
  iVar1 = DAT_00023078;
  Settings_LoadFromFlash_frag_0002300c(DAT_00023078,0xc,0x7a000);
  uVar2 = Settings_Crc();
  *(undefined2 *)(iVar1 + 0xc) = uVar2;
  return;
}

