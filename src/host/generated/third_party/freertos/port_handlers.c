/*
 * generated/third_party/freertos/port_handlers.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0801ec68 .. 0x0801ecf0
 */
#include "ghidra_types.h"

// ===== 0801ec68 xPortPendSVHandler

/* PendSV vector -> context switch */

int xPortPendSVHandler(void)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  undefined4 unaff_r7;
  undefined4 unaff_r8;
  undefined4 unaff_r9;
  undefined4 unaff_r10;
  undefined4 unaff_r11;
  
  piVar2 = DAT_2000b0c8;
  iVar3 = getProcessStackPointer();
  InstructionSynchronizationBarrier(0xf);
  *(undefined4 *)(iVar3 + -4) = unaff_r11;
  *(undefined4 *)(iVar3 + -8) = unaff_r10;
  *(undefined4 *)(iVar3 + -0xc) = unaff_r9;
  *(undefined4 *)(iVar3 + -0x10) = unaff_r8;
  *(undefined4 *)(iVar3 + -0x14) = unaff_r7;
  *(undefined4 *)(iVar3 + -0x18) = unaff_r6;
  *(undefined4 *)(iVar3 + -0x1c) = unaff_r5;
  *(undefined4 *)(iVar3 + -0x20) = unaff_r4;
  *piVar2 = iVar3 + -0x20;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0xb0);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  vTaskSwitchContext(0xb0);
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0);
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(*DAT_2000b0c8 + 0x20);
  }
  InstructionSynchronizationBarrier(0xf);
  return *DAT_2000b0c8 + 0x20;
}

// ===== 0801ecae vPortSVCHandler

/* SVC vector -> start first task */

undefined4 vPortSVCHandler(void)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(*DAT_2000b0c8 + 0x20);
  }
  InstructionSynchronizationBarrier(0xf);
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0);
  }
  return 0;
}

// ===== 0801ecce prvPortStartFirstTask

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* FreeRTOS port.c */

int prvPortStartFirstTask(void)

{
  bool bVar1;
  undefined4 *puVar2;
  int in_r3;
  int iVar3;
  undefined4 unaff_r8;
  undefined4 in_cr14;
  int iStack_130;
  
  puVar2 = (undefined4 *)DAT_e000ed08;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(*puVar2);
  }
  enableIRQinterrupts();
  enableFIQinterrupts();
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  software_interrupt(0);
  coprocessor_store(0,in_cr14,unaff_r8);
  _MasterStackPointer = 0;
  iVar3 = *DAT_0801ed14;
  if (iVar3 != 0) {
    iStack_130 = in_r3;
    iStack_130 = GUI_ALLOC_LockH(iVar3);
    _MasterStackPointer = *(undefined4 *)(iStack_130 + 0x10);
    GUI_ALLOC_UnlockH(&iStack_130);
  }
  return iVar3;
}

