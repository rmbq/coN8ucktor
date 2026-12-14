/*
 * startup/handlers.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00020890 SysTick_Handler

undefined4 SysTick_Handler(void)

{
  bool bVar1;
  int iVar2;
  undefined4 unaff_r7;
  
  vPortSVCHandler(0x50);
  iVar2 = xTaskIncrementTick();
  if (iVar2 != 0) {
    *DAT_00020918 = 0x10000000;
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0);
  }
  return unaff_r7;
}

// ===== 00024f14 PendSV_Handler

int PendSV_Handler(void)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  int *piVar6;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  undefined4 unaff_r7;
  undefined4 unaff_r8;
  undefined4 unaff_r9;
  undefined4 unaff_r10;
  undefined4 unaff_r11;
  uint unaff_lr;
  int iVar7;
  undefined4 unaff_s16;
  undefined4 unaff_s17;
  undefined4 unaff_s18;
  undefined4 unaff_s19;
  undefined4 unaff_s20;
  undefined4 unaff_s21;
  undefined4 unaff_s22;
  undefined4 unaff_s23;
  undefined4 unaff_s24;
  undefined4 unaff_s25;
  undefined4 unaff_s26;
  undefined4 unaff_s27;
  undefined4 unaff_s28;
  undefined4 unaff_s29;
  undefined4 unaff_s30;
  undefined4 unaff_s31;
  
  puVar2 = DAT_00024fb8;
  puVar3 = (undefined4 *)getProcessStackPointer();
  InstructionSynchronizationBarrier(0xf);
  piVar6 = (int *)*DAT_00024fb8;
  puVar4 = puVar3;
  if ((unaff_lr & 0x10) == 0) {
    puVar4 = puVar3 + -0x10;
    *puVar4 = unaff_s16;
    puVar3[-0xf] = unaff_s17;
    puVar3[-0xe] = unaff_s18;
    puVar3[-0xd] = unaff_s19;
    puVar3[-0xc] = unaff_s20;
    puVar3[-0xb] = unaff_s21;
    puVar3[-10] = unaff_s22;
    puVar3[-9] = unaff_s23;
    puVar3[-8] = unaff_s24;
    puVar3[-7] = unaff_s25;
    puVar3[-6] = unaff_s26;
    puVar3[-5] = unaff_s27;
    puVar3[-4] = unaff_s28;
    puVar3[-3] = unaff_s29;
    puVar3[-2] = unaff_s30;
    puVar3[-1] = unaff_s31;
  }
  puVar4[-1] = unaff_lr;
  puVar4[-2] = unaff_r11;
  puVar4[-3] = unaff_r10;
  puVar4[-4] = unaff_r9;
  puVar4[-5] = unaff_r8;
  puVar4[-6] = unaff_r7;
  puVar4[-7] = unaff_r6;
  puVar4[-8] = unaff_r5;
  puVar4[-9] = unaff_r4;
  *piVar6 = (int)(puVar4 + -9);
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  vTaskSwitchContext(0x50);
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0);
  }
  iVar5 = *(int *)*puVar2;
  iVar7 = iVar5 + 0x24;
  if ((*(uint *)(iVar5 + 0x20) & 0x10) == 0) {
    iVar7 = iVar5 + 100;
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(iVar7);
  }
  InstructionSynchronizationBarrier(0xf);
  return iVar7;
}

// ===== 00024f6c SVC_Handler

undefined4 SVC_Handler(void)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(*(int *)*DAT_00024fb8 + 0x24);
  }
  InstructionSynchronizationBarrier(0xf);
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0);
  }
  return 0;
}

// ===== 00027620 NMI_Handler

undefined4 NMI_Handler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 00027628 HardFault_Handler

undefined4 HardFault_Handler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 00027630 MemManage_Handler

undefined4 MemManage_Handler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 00027638 BusFault_Handler

undefined4 BusFault_Handler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 00027640 UsageFault_Handler

undefined4 UsageFault_Handler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 00027648 DebugMon_Handler

undefined4 DebugMon_Handler(void)

{
  undefined4 unaff_r7;
  
  return unaff_r7;
}

// ===== 0002a4e8 Reset_Handler_frag_0002a4e8

/* compiler fragment; callers: Reset_Handler */

void Reset_Handler_frag_0002a4e8(void)

{
  *DAT_0002a558 = 0x6000;
  PORT_DebugPortSetting(0x1c,0);
  return;
}

// ===== 00036fc0 Reset_Handler

void Reset_Handler(void)

{
  (*DAT_00036fc8)();
                    /* WARNING: Could not recover jumptable at 0x00036fc6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_00036fcc)();
  return;
}

