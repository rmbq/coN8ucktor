/*
 * generated/app/main.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/slave/functions.tsv.
 * Address range: 0x08009c28 .. 0x08009dbc
 */
#include "ghidra_types.h"

// ===== 08009c28 NVIC_SetPriority

/* CMSIS */

void NVIC_SetPriority(uint param_1,char param_2)

{
  if ((int)param_1 < 0) {
    *(char *)(DAT_08009d98 + (param_1 & 0xf) + -4) = param_2 << 4;
    return;
  }
  *(char *)(DAT_08009d9c + param_1) = param_2 << 4;
  return;
}

// ===== 08009c42 SysTick_Config

/* CMSIS */

undefined4 SysTick_Config(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08009da0;
  if (param_1 - 1U < 0x1000000) {
    DAT_08009da0[1] = param_1 - 1U;
    NVIC_SetPriority(0xffffffff,0xf);
    puVar1[2] = 0;
    *puVar1 = 7;
    return 0;
  }
  return 1;
}

// ===== 08009c6a SysTick_Handler

/* 1 ms tick: 10/100/1000 ms flags, LED patterns, output pins */

void SysTick_Handler(void)

{
  byte bVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  byte *pbVar4;
  undefined4 *puVar5;
  undefined1 *puVar6;
  uint extraout_r2;
  uint uVar7;
  undefined4 extraout_r3;
  undefined4 uVar8;
  int iVar9;
  undefined4 uVar10;
  
  puVar6 = DAT_08009da4;
  *(int *)(DAT_08009da4 + 4) = *(int *)(DAT_08009da4 + 4) + 1;
  puVar6[3] = 1;
  if (*(uint *)(puVar6 + 4) == (*(uint *)(puVar6 + 4) / 10) * 10) {
    puVar6[2] = 1;
  }
  if (*(uint *)(puVar6 + 4) % 100 == 0) {
    puVar6[1] = 1;
  }
  uVar7 = *(uint *)(puVar6 + 4) / 1000;
  uVar8 = 1000;
  if (*(uint *)(puVar6 + 4) % 1000 == 0) {
    *puVar6 = 1;
  }
  uVar10 = 1000;
  for (iVar9 = 0; puVar2 = DAT_080064c8, iVar9 < 8; iVar9 = iVar9 + 1) {
    Led_Tick(iVar9,1,uVar7,uVar8,uVar10);
    uVar7 = extraout_r2;
    uVar8 = extraout_r3;
  }
  DAT_080064c8[4] = 4;
  puVar2[4] = 0x1000;
  puVar2[4] = 0x200;
  puVar3 = DAT_080064cc;
  DAT_080064cc[4] = 0x8000;
  puVar5 = DAT_080064d4;
  pbVar4 = DAT_080064d0;
  bVar1 = DAT_080064d0[8];
  if (bVar1 == 0) {
    if ((int)((uint)*DAT_080064d0 << 0x1f) < 0) {
      puVar3[4] = 0x10;
    }
    else {
      *puVar3 = 0x10;
    }
    if ((int)((uint)*pbVar4 << 0x1e) < 0) {
      puVar3[4] = 0x20;
    }
    else {
      *puVar3 = 0x20;
    }
    puVar2 = DAT_080064d4;
    if ((int)((uint)pbVar4[1] << 0x1f) < 0) {
      DAT_080064d4[4] = 0x40;
    }
    else {
      *DAT_080064d4 = 0x40;
    }
    if ((int)((uint)pbVar4[1] << 0x1e) < 0) {
      puVar2[4] = 0x80;
    }
    else {
      *puVar2 = 0x80;
    }
    *puVar3 = 0x8000;
  }
  else if (bVar1 == 1) {
    if ((int)((uint)DAT_080064d0[2] << 0x1f) < 0) {
      puVar3[4] = 0x10;
    }
    else {
      *puVar3 = 0x10;
    }
    if ((int)((uint)pbVar4[2] << 0x1e) < 0) {
      puVar3[4] = 0x20;
    }
    else {
      *puVar3 = 0x20;
    }
    puVar3 = DAT_080064d4;
    if ((int)((uint)pbVar4[3] << 0x1f) < 0) {
      DAT_080064d4[4] = 0x40;
    }
    else {
      *DAT_080064d4 = 0x40;
    }
    if ((int)((uint)pbVar4[3] << 0x1e) < 0) {
      puVar3[4] = 0x80;
    }
    else {
      *puVar3 = 0x80;
    }
    *puVar2 = 0x200;
  }
  else if (bVar1 == 2) {
    if ((int)((uint)DAT_080064d0[4] << 0x1f) < 0) {
      puVar3[4] = 0x10;
    }
    else {
      *puVar3 = 0x10;
    }
    if ((int)((uint)pbVar4[4] << 0x1e) < 0) {
      puVar3[4] = 0x20;
    }
    else {
      *puVar3 = 0x20;
    }
    puVar3 = DAT_080064d4;
    if ((int)((uint)pbVar4[5] << 0x1f) < 0) {
      DAT_080064d4[4] = 0x40;
    }
    else {
      *DAT_080064d4 = 0x40;
    }
    if ((int)((uint)pbVar4[5] << 0x1e) < 0) {
      puVar3[4] = 0x80;
    }
    else {
      *puVar3 = 0x80;
    }
    *puVar2 = 0x1000;
  }
  else {
    if ((int)((uint)DAT_080064d0[6] << 0x1f) < 0) {
      DAT_080064d4[4] = 0x40;
    }
    else {
      *DAT_080064d4 = 0x40;
    }
    if ((int)((uint)pbVar4[6] << 0x1e) < 0) {
      puVar5[4] = 0x80;
    }
    else {
      *puVar5 = 0x80;
    }
    if ((int)((uint)pbVar4[7] << 0x1f) < 0) {
      puVar3[4] = 0x10;
    }
    else {
      *puVar3 = 0x10;
    }
    if ((int)((uint)pbVar4[7] << 0x1e) < 0) {
      puVar3[4] = 0x20;
    }
    else {
      *puVar3 = 0x20;
    }
    *puVar2 = 4;
  }
  pbVar4[8] = bVar1 + 1;
  if (3 < (byte)(bVar1 + 1)) {
    pbVar4[8] = 0;
  }
  return;
}

// ===== 08009cc2 Watchdog_Init

/* IRC40K, FWDGT reload 0x753, prescaler /64 */

void Watchdog_Init(void)

{
  rcu_osci_on(0x900);
  rcu_osci_stab_wait(0x900);
  *DAT_08009da8 = 0x5555;
  fwdgt_config(0x753,4);
  fwdgt_counter_reload();
  *DAT_08009e20 = 0xcccc;
  return;
}

// ===== 08009cf2 Board_Init

void Board_Init(void)

{
  Watchdog_Init();
  PowerHw_PwmInit();
  Calib_Load();
  Board_GpioInit();
  Adc_Init();
  HostLink_Init();
  rcu_periph_clock_enable(0x80f);
  rcu_periph_clock_enable(0x71c);
  *DAT_08009aa0 = *DAT_08009aa0 | 0x100;
  return;
}

// ===== 08009d14 main

/* bare-metal super-loop */

void main(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(DAT_08009dac);
  }
  Board_Init(DAT_08009dac);
  App_InitChannels();
  PowerHw_Init();
  SysTick_Config(*DAT_08009db0 / 1000);
  iVar2 = DAT_08009da4;
  do {
    if (*DAT_08009db4 != '\0') {
      *DAT_08009db4 = '\0';
      Adc_Process();
    }
    if (*(char *)(iVar2 + 3) != '\0') {
      *(undefined1 *)(iVar2 + 3) = 0;
      HostLink_PollRx();
    }
    if (*(char *)(iVar2 + 2) != '\0') {
      *(undefined1 *)(iVar2 + 2) = 0;
      iVar3 = SelfTest_IsActive();
      if (iVar3 == 0) {
        PowerHw_Task10ms(10);
      }
      SelfTest_Process(10);
    }
    if (*(char *)(iVar2 + 1) != '\0') {
      *(undefined1 *)(iVar2 + 1) = 0;
      iVar3 = SelfTest_IsActive();
      if (iVar3 == 0) {
        ChannelGroup_Process100ms(DAT_08009db8,100);
      }
    }
    fwdgt_counter_reload();
  } while( true );
}

