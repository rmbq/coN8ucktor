/*
 * generated/startup/startup_tail.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x0802ff84 .. 0xffffffff
 */
#include "ghidra_types.h"

// ===== 0802ffa0 NMI_Handler

void NMI_Handler(void)

{
  return;
}

// ===== 0802ffa2 HardFault_Handler

void HardFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0802ffa4 MemManage_Handler

void MemManage_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0802ffa6 BusFault_Handler

void BusFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0802ffa8 UsageFault_Handler

void UsageFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0802ffaa DebugMon_Handler

void DebugMon_Handler(void)

{
  return;
}

// ===== 0802ffac USB_LP_CAN1_RX0_IRQHandler

/* USB low-priority interrupt */

void USB_LP_CAN1_RX0_IRQHandler(void)

{
  char *pcVar1;
  uint *puVar2;
  ushort *puVar3;
  int iVar4;
  uint uVar5;
  uint auStack_38 [9];
  
  pcVar1 = DAT_0802d7c0;
  puVar2 = DAT_0802d7bc;
  uVar5 = 0;
  *(short *)(DAT_0802d7c0 + 2) = (short)DAT_0802d7bc[1];
  puVar3 = DAT_0802d7c4;
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *DAT_0802d7c4) << 0x10) < 0) {
    CTR_LP();
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x15) < 0) {
    puVar2[1] = 0xfbff;
    (**(code **)(DAT_0802d7c8 + 4))();
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x12) < 0) {
    puVar2[1] = 0xdfff;
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x13) < 0) {
    puVar2[1] = 0xefff;
    Resume(0);
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x14) < 0) {
    if (*DAT_0802d7cc == '\0') {
      Resume(2);
    }
    else {
      Suspend();
    }
    puVar2[1] = 0xf7ff;
  }
  if ((int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x16) < 0) {
    puVar2[1] = 0xfdff;
    *pcVar1 = *pcVar1 + '\x01';
  }
  if (-1 < (int)((uint)(*(ushort *)(pcVar1 + 2) & *puVar3) << 0x17)) {
    return;
  }
  puVar2[1] = 0xfeff;
  if ((int)(puVar2[2] << 0x10) < 0) {
    *(int *)(pcVar1 + 4) = *(int *)(pcVar1 + 4) + 1;
    if ((*(uint *)(pcVar1 + 4) < 4) || ((int)(*puVar2 << 0x1c) < 0)) goto LAB_0802d7b0;
    *(uint *)(pcVar1 + 8) = *puVar2 & 0xffff;
    for (; uVar5 < 8; uVar5 = uVar5 + 1) {
      auStack_38[uVar5] = *(uint *)(DAT_0802d7d0 + uVar5 * 4) & 0xffff;
    }
    *(uint *)(pcVar1 + 8) = *(uint *)(pcVar1 + 8) | 1;
    *puVar2 = *(uint *)(pcVar1 + 8) & 0xffff;
    *(uint *)(pcVar1 + 8) = *(uint *)(pcVar1 + 8) & 0xfffffffe;
    *puVar2 = *(uint *)(pcVar1 + 8) & 0xffff;
    do {
    } while (-1 < (int)(puVar2[1] << 0x15));
    puVar2[1] = 0xfbff;
    iVar4 = DAT_0802d7d0;
    for (uVar5 = 0; uVar5 < 8; uVar5 = uVar5 + 1) {
      *(uint *)(iVar4 + uVar5 * 4) = auStack_38[uVar5] & 0xffff;
    }
  }
  pcVar1[4] = '\0';
  pcVar1[5] = '\0';
  pcVar1[6] = '\0';
  pcVar1[7] = '\0';
LAB_0802d7b0:
  Resume(7);
  return;
}

// ===== 0802ffb0 EXTI9_5_IRQHandler

/* vector 39 (IRQ23) */

void EXTI9_5_IRQHandler(void)

{
  return;
}

// ===== 0802ffb2 EXTI15_10_IRQHandler

/* vector 56 (IRQ40) */

void EXTI15_10_IRQHandler(void)

{
  return;
}

// ===== 0802ffb4 USBWakeUp_IRQHandler

/* vector 58 (IRQ42) */

void USBWakeUp_IRQHandler(void)

{
  EXTI_ClearITPendingBit(0x40000);
  return;
}

// ===== 0802ffbc __rt_entry

/* runs __scatterload then main */

undefined4 __rt_entry(void)

{
  int iVar1;
  
  iVar1 = __rt_lib_init();
  if (iVar1 != 0) {
    __scatterload();
  }
  main(0);
  exit_thunk();
  return 1;
}

// ===== 0802ffd6 __rt_lib_init

undefined4 __rt_lib_init(void)

{
  return 1;
}

// ===== 0802ffda exit_thunk

void exit_thunk(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}

// ===== 0802ffe0 exit

void exit(undefined4 param_1)

{
  do {
    _sys_exit(param_1);
  } while( true );
}

// ===== 0802ffec _sys_exit

/* semihosting BKPT 0xAB */

void _sys_exit(void)

{
  do {
    software_bkpt(0xab);
  } while( true );
}

// ===== 080300b8 GUI__FreeLink1

void GUI__FreeLink1(void)

{
  int iVar1;
  
  iVar1 = DAT_080300c8;
  GUI_DEVICE_LinkFree(*(undefined4 *)(DAT_080300c8 + 4));
  *(undefined4 *)(iVar1 + 4) = 0;
  return;
}

// ===== 080300cc GUI__FreeLink2

void GUI__FreeLink2(void)

{
  int iVar1;
  
  iVar1 = DAT_080300dc;
  GUI_DEVICE_LinkFree(*(undefined4 *)(DAT_080300dc + 0x10));
  *(undefined4 *)(iVar1 + 0x10) = 0;
  return;
}

// ===== 08030130 Reset_Handler

/* Keil startup: SystemInit then __main */

void Reset_Handler(void)

{
  (*DAT_08030138)();
  (*DAT_0803013c)();
  return;
}

// ===== 08030140 GUIPROP__HasChar

bool GUIPROP__HasChar(int param_1)

{
  int iVar1;
  
  iVar1 = GUIPROP__FindChar2(*(undefined4 *)(param_1 + 0x1c));
  return iVar1 != 0;
}

// ===== 080301e0 __main

/* Keil C library entry (scatter-load, then main) */

void __main(void)

{
  __rt_entry();
  GUI_MEMDEV__DrawBitmap16();
                    /* WARNING: Could not recover jumptable at 0x080301f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  GUI_MEMDEV__DrawBitmap16_thunk();
  return;
}

// ===== 080301ec GUI_MEMDEV__DrawBitmap16_thunk

void GUI_MEMDEV__DrawBitmap16_thunk(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
  GUI_MEMDEV__DrawBitmap16();
                    /* WARNING: Could not recover jumptable at 0x080301f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ===== 080301f6 GUI_MEMDEV__DrawBitLine_thunk

void GUI_MEMDEV__DrawBitLine_thunk(void)

{
  GUI_MEMDEV__DrawBitLine();
  return;
}

