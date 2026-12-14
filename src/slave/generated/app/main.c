/*
 * app/main.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/slave/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00007364 App_InitChannels

/* fuzzy 0.99 from 0x080066c0 */

undefined4 App_InitChannels(void)

{
  int iVar1;
  undefined4 in_r3;
  int iVar2;
  
  iVar1 = DAT_00007578;
  PowerStage_Off(DAT_00007578);
  PowerStage_Off(iVar1 + 0x20);
  PowerStage_Off(iVar1 + 0x40);
  PowerStage_Off(iVar1 + 0x60);
  PowerStage_Off(iVar1 + 0x80);
  PowerStage_Off(iVar1 + 0xa0);
  PowerStage_Off(iVar1 + 0xc0);
  PowerStage_Off(iVar1 + 0xe0);
  iVar2 = iVar1 + 0x880;
  ChannelGroup_Add(iVar2,iVar1 + 0x1c0);
  ChannelGroup_Add(iVar2,iVar1 + 0x298);
  ChannelGroup_Add(iVar2,iVar1 + 0x370);
  ChannelGroup_Add(iVar2,iVar1 + 0x448);
  ChannelGroup_Add(iVar2,iVar1 + 0x520);
  ChannelGroup_Add(iVar2,iVar1 + 0x5f8);
  ChannelGroup_Add(iVar2,iVar1 + 0x6d0);
  ChannelGroup_Add(iVar2,iVar1 + 0x7a8);
  return in_r3;
}

// ===== 00008836 delay1ms

void delay1ms(int param_1)

{
  uint uVar1;
  int iVar2;
  
  while (iVar2 = param_1 + -1, param_1 != 0) {
    uVar1 = __aeabi_uidivmod(*DAT_00008858,1000);
    uVar1 = uVar1 >> 1;
    do {
      uVar1 = uVar1 - 1;
      param_1 = iVar2;
    } while (uVar1 != 0);
  }
  return;
}

// ===== 00008e74 SysTick_Handler

undefined4 SysTick_Handler(void)

{
  char *pcVar1;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  undefined4 in_r3;
  
  pcVar1 = DAT_00009004;
  *(int *)(DAT_00009004 + 4) = *(int *)(DAT_00009004 + 4) + 1;
  pcVar1[3] = '\x01';
  __aeabi_uidivmod(*(undefined4 *)(pcVar1 + 4),10);
  if (extraout_r1 == 0) {
    pcVar1[2] = '\x01';
  }
  __aeabi_uidivmod(*(undefined4 *)(pcVar1 + 4),100);
  if (extraout_r1_00 == 0) {
    pcVar1[1] = '\x01';
  }
  __aeabi_uidivmod(*(undefined4 *)(pcVar1 + 4),1000);
  if (extraout_r1_01 == 0) {
    *pcVar1 = '\x01';
  }
  Leds_Tick(1);
  if (*pcVar1 != '\0') {
    *pcVar1 = '\0';
    Wdt_Feed();
  }
  return in_r3;
}

// ===== 00008ec4 SystemClock_Init

/* PLL setup */

undefined8 SystemClock_Init(void)

{
  undefined1 local_18;
  undefined1 local_17;
  undefined1 local_16;
  undefined1 local_15;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 uStack_11;
  
  Wdt_frag_00008824(&local_14,3);
  Wdt_frag_00008824(&local_18,4);
  Sysctrl_SetPeripheralGate(0x1f,1);
  Flash_SectorErase(1);
  Sysctrl_GetTrim(0);
  local_18 = 0;
  local_17 = 4;
  local_16 = 3;
  local_15 = 0xc;
  Sysctrl_SetPLL();
  local_14 = 4;
  local_13 = 0;
  local_12 = 0;
  Sysctrl_ClkInit();
  Sysctrl_frag_0000a268();
  return CONCAT17(uStack_11,
                  CONCAT16(local_12,CONCAT15(local_13,CONCAT14(local_14,CONCAT13(local_15,CONCAT12(
                                                  local_16,CONCAT11(local_17,local_18)))))));
}

// ===== 00008f68 main

/* callgraph 0.77 from 0x08009d14 */

void main(void)

{
  bool bVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(DAT_00009008);
  }
  Board_Init(DAT_00009008);
  App_InitChannels();
  PowerHw_Init();
  iVar3 = __aeabi_uidivmod(*DAT_0000900c,1000);
  puVar2 = DAT_00009010;
  if (iVar3 - 1U < 0x1000000) {
    DAT_00009010[1] = iVar3 - 1U;
    *DAT_00009014 = *DAT_00009014 & 0xffffff | 0xc0000000;
    puVar2[2] = 0;
    *puVar2 = 7;
  }
  do {
    if (*DAT_00009018 != '\0') {
      *DAT_00009018 = '\0';
      Adc_Process();
    }
    iVar3 = DAT_00009004;
    if (*(char *)(DAT_00009004 + 3) != '\0') {
      *(undefined1 *)(DAT_00009004 + 3) = 0;
      HostLink_PollRx();
    }
    if (*(char *)(iVar3 + 2) != '\0') {
      *(undefined1 *)(iVar3 + 2) = 0;
      iVar4 = SelfTest_IsActive();
      if (iVar4 == 0) {
        PowerHw_Task10ms(10);
      }
      SelfTest_Process(10);
    }
    if (*(char *)(iVar3 + 1) != '\0') {
      *(undefined1 *)(iVar3 + 1) = 0;
      iVar3 = SelfTest_IsActive();
      if (iVar3 == 0) {
        ChannelGroup_Process100ms(DAT_0000901c,100);
      }
    }
  } while( true );
}

