/*
 * generated/third_party/freertos/port.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08019980 .. 0x08019a48
 */
#include "ghidra_types.h"

// ===== 08019980 pxPortInitialiseStack

/* FreeRTOS port.c (ARM_CM3) */

int pxPortInitialiseStack(int param_1,uint param_2,undefined4 param_3)

{
  *(uint *)(param_1 + -8) = param_2 & 0xfffffffe;
  *(undefined4 *)(param_1 + -4) = 0x1000000;
  *(undefined **)(param_1 + -0xc) = &DAT_080199a1;
  *(undefined4 *)(param_1 + -0x20) = param_3;
  return param_1 + -0x40;
}

// ===== 080199b0 xPortStartScheduler

/* FreeRTOS port.c */

longlong xPortStartScheduler(void)

{
  uint *puVar1;
  uint unaff_r7;
  
  puVar1 = DAT_08019a34;
  *DAT_08019a34 = *DAT_08019a34 | 0xff0000;
  *puVar1 = *puVar1 | 0xff000000;
  vPortSetupTimerInterrupt();
  *DAT_08019a38 = 0;
  prvPortStartFirstTask();
  return (ulonglong)unaff_r7 << 0x20;
}

// ===== 080199d6 vPortEnterCritical

/* FreeRTOS port.c */

void vPortEnterCritical(void)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0xb0);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  *DAT_08019a38 = *DAT_08019a38 + 1;
  return;
}

// ===== 080199ee vPortExitCritical

/* FreeRTOS port.c */

int * vPortExitCritical(void)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = DAT_08019a38;
  iVar3 = *DAT_08019a38;
  *DAT_08019a38 = iVar3 + -1;
  if (iVar3 + -1 == 0) {
    piVar2 = (int *)0x0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0);
    }
  }
  return piVar2;
}

// ===== 08019a00 xPortSysTickHandler

/* SysTick vector -> FreeRTOS tick */

undefined4 xPortSysTickHandler(void)

{
  bool bVar1;
  int iVar2;
  undefined4 unaff_r7;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0xb0);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  iVar2 = xTaskIncrementTick(0xb0);
  if (iVar2 != 0) {
    *DAT_08019a3c = 0x10000000;
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0);
  }
  return unaff_r7;
}

// ===== 08019a26 vPortSetupTimerInterrupt

/* SysTick LOAD/CTRL=7 */

void vPortSetupTimerInterrupt(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08019a40;
  DAT_08019a40[1] = DAT_08019a44;
  *puVar1 = 7;
  return;
}

