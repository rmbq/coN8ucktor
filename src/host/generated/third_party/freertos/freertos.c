/*
 * third_party/freertos/freertos.c
 *
 * Ghidra 12.2 decompiler output (not original source), grouped by function
 * name. Names were assigned during analysis (see analysis/host/); DAT_xxxxxxxx
 * are literal-pool constants in flash. Compiler-outlined fragments are named
 * <owner>_frag_<addr> and placed with their owner.
 */
#include "ghidra_types.h"

// ===== 00019644 vsprintf

/* exact 1.00 from 0x08011894 */

void vsprintf(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_8 = param_1;
  uStack_4 = param_4;
  _printf_core(&uStack_8,param_3,&uStack_4);
  return;
}

// ===== 0001fd6c xTaskCreateStatic

/* WARNING: Removing unreachable block (ram,0x0001fd98) */
/* WARNING: Removing unreachable block (ram,0x0001fd9c) */
/* WARNING: Removing unreachable block (ram,0x0001fda0) */
/* FreeRTOS (with configASSERT) */

undefined4 xTaskCreateStatic(void)

{
  bool bVar1;
  int in_stack_00000004;
  int in_stack_00000008;
  undefined4 local_18;
  
  if (in_stack_00000004 == 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xTaskIncrementTick_frag_000201b6();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (in_stack_00000008 != 0) {
    *(int *)(in_stack_00000008 + 0x30) = in_stack_00000004;
    prvInitialiseNewTask();
    prvAddNewTaskToReadyList(in_stack_00000008);
    return local_18;
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  xTaskIncrementTick_frag_000201b6();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0001fdc2 prvInitialiseNewTask

/* fuzzy 0.88 from 0x08018fd2 */

undefined4
prvInitialiseNewTask
          (undefined4 param_1,int param_2,int param_3,undefined4 param_4,uint param_5,
          undefined4 *param_6,undefined4 *param_7)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  memset(param_7[0xc],param_3 << 2,0xa5);
  iVar1 = param_7[0xc];
  uVar2 = 0;
  do {
    *(undefined1 *)((int)param_7 + uVar2 + 0x34) = *(undefined1 *)(param_2 + uVar2);
    if (*(char *)(param_2 + uVar2) == '\0') break;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 10);
  *(undefined1 *)((int)param_7 + 0x3d) = 0;
  if (9 < param_5) {
    param_5 = 9;
  }
  param_7[0xb] = param_5;
  param_7[0x12] = param_5;
  param_7[0x13] = 0;
  vListInitialiseItem(param_7 + 1);
  vListInitialiseItem(param_7 + 6);
  param_7[6] = 10 - param_5;
  param_7[4] = param_7;
  param_7[9] = param_7;
  param_7[0x14] = 0;
  *(undefined1 *)(param_7 + 0x15) = 0;
  uVar3 = pxPortInitialiseStack((iVar1 + param_3 * 4) - 4U & 0xfffffff8,param_1,param_4);
  *param_7 = uVar3;
  if (param_6 != (undefined4 *)0x0) {
    *param_6 = param_7;
  }
  return param_4;
}

// ===== 0001fe48 prvAddNewTaskToReadyList

/* fuzzy 0.84 from 0x08019050 */

void prvAddNewTaskToReadyList(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  char cVar4;
  
  vPortEnterCritical();
  iVar2 = DAT_00020404;
  iVar1 = DAT_0002036c;
  cVar4 = 0xfffffffe < *(uint *)(DAT_0002036c + 0x4c);
  *(uint *)(DAT_0002036c + 0x4c) = *(uint *)(DAT_0002036c + 0x4c) + 1;
  if (*(int *)(iVar1 + 0x28) == 0) {
    *(int *)(iVar1 + 0x28) = param_1;
    if (*(int *)(iVar1 + 0x4c) == 1) {
      uVar3 = 0;
      do {
        vListInitialise(uVar3 * 0x14 + iVar2);
        uVar3 = uVar3 + 1;
      } while (uVar3 < 10);
      vListInitialise(iVar1 + 0x74);
      vListInitialise(iVar1 + 0x88);
      vListInitialise(iVar1);
      vListInitialise(iVar1 + 0x14);
      vListInitialise(iVar1 + 0x38);
      *(int *)(iVar1 + 0x2c) = iVar1 + 0x74;
      *(int *)(iVar1 + 0x30) = iVar1 + 0x88;
    }
  }
  else if (*(int *)(iVar1 + 0x58) == 0) {
    prvAddNewTaskToReadyList_frag_0001fef2();
    if (cVar4 != '\0') {
      *(int *)(iVar1 + 0x28) = param_1;
    }
  }
  iVar2 = *(int *)(iVar1 + 0x68) + 1;
  *(int *)(iVar1 + 0x68) = iVar2;
  *(int *)(param_1 + 0x40) = iVar2;
  iVar2 = prvAddTaskToReadyList_frag();
  prvAddNewTaskToReadyList_frag_0001feea(iVar2 * 0x14);
  vPortExitCritical();
  if (*(int *)(iVar1 + 0x58) != 0) {
    if (*(uint *)(*(int *)(iVar1 + 0x28) + 0x2c) < *(uint *)(param_1 + 0x2c)) {
      vPortYield();
    }
  }
  return;
}

// ===== 0001feea prvAddNewTaskToReadyList_frag_0001feea

/* compiler fragment; callers: prvAddNewTaskToReadyList */

void prvAddNewTaskToReadyList_frag_0001feea(int param_1)

{
  int unaff_r4;
  int unaff_r8;
  
  vListInsertEnd(param_1 + unaff_r8,unaff_r4 + 4);
  return;
}

// ===== 0001feec xTaskIncrementTick_frag_0001feec

/* compiler fragment; callers: xTaskIncrementTick */

void xTaskIncrementTick_frag_0001feec(int param_1)

{
  int unaff_r8;
  
  vListInsertEnd(param_1 + unaff_r8);
  return;
}

// ===== 0001fef2 prvAddNewTaskToReadyList_frag_0001fef2

/* compiler fragment; callers: prvAddNewTaskToReadyList */

undefined8 prvAddNewTaskToReadyList_frag_0001fef2(void)

{
  int unaff_r4;
  int unaff_r5;
  
  return CONCAT44(*(undefined4 *)(*(int *)(unaff_r5 + 0x28) + 0x2c),*(undefined4 *)(unaff_r4 + 0x2c)
                 );
}

// ===== 0001fef4 nop_0001fef4

/* compiler fragment; callers: xTaskIncrementTick,xTaskResumeAll */

void nop_0001fef4(void)

{
  return;
}

// ===== 0001fefe prvAddCurrentTaskToDelayedList_frag_0001fefe

/* compiler fragment; callers: prvAddCurrentTaskToDelayedList */

void prvAddCurrentTaskToDelayedList_frag_0001fefe(uint param_1,uint param_2)

{
  int unaff_r4;
  
  *(uint *)(unaff_r4 + 0x54) = param_2 & ~(1 << (param_1 & 0xff));
  return;
}

// ===== 0001ff0c vTaskDelay

/* FreeRTOS */

void vTaskDelay(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
    if (*(int *)(DAT_0002036c + 0x70) != 0) {
      xTaskIncrementTick_frag_0001ff3c();
      xTaskIncrementTick_frag_000201b6();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    vTaskSuspendAll();
    prvAddCurrentTaskToDelayedList(param_1,0);
    iVar1 = xTaskResumeAll();
    if (iVar1 != 0) {
      return;
    }
  }
  vPortYield();
  return;
}

// ===== 0001ff3c xTaskIncrementTick_frag_0001ff3c

/* compiler fragment; callers:
   vTaskDelay,vTaskPlaceOnEventList,vTaskStartScheduler,xTaskIncrementTick,xTaskRemoveFromEventList,xTaskResumeAll
    */

undefined4 xTaskIncrementTick_frag_0001ff3c(void)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  return 0x50;
}

// ===== 0001ff44 prvAddTaskToReadyList_frag

undefined8 prvAddTaskToReadyList_frag(void)

{
  uint uVar1;
  int unaff_r4;
  int unaff_r5;
  
  uVar1 = *(uint *)(unaff_r4 + 0x2c);
  *(uint *)(unaff_r5 + 0x54) = *(uint *)(unaff_r5 + 0x54) | 1 << (uVar1 & 0xff);
  return CONCAT44(unaff_r4 + 4,uVar1 * 0x14 + DAT_00020484);
}

// ===== 0001ff5e xTaskPriorityDisinherit_frag_0001ff5e

/* compiler fragment; callers: xTaskPriorityDisinherit */

undefined4 xTaskPriorityDisinherit_frag_0001ff5e(void)

{
  return *(undefined4 *)(DAT_00020488 + 0x28);
}

// ===== 0001ff68 vTaskStartScheduler

/* fuzzy 0.92 from 0x08019138 */

void vTaskStartScheduler(void)

{
  int iVar1;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c [2];
  
  local_c[0] = 0;
  local_10 = 0;
  vTaskStartScheduler_frag_00021808(local_c,&local_10,&local_14);
  iVar1 = xTaskCreateStatic(&LAB_00020290_1,&LAB_00020498,local_14,0,0,local_10,local_c[0]);
  if (iVar1 != 0) {
    xTaskIncrementTick_frag_0001ff3c();
    xTaskIncrementTick_frag_000201b6();
    iVar1 = DAT_00020488;
    *(undefined4 *)(DAT_00020488 + 0x6c) = 0xffffffff;
    *(undefined4 *)(iVar1 + 0x58) = 1;
    *(undefined4 *)(iVar1 + 0x50) = 0;
    xPortStartScheduler();
  }
  return;
}

// ===== 0001ffbc vTaskSuspendAll

/* exact 1.00 from 0x0801919c */

void vTaskSuspendAll(void)

{
  *(int *)(DAT_00020488 + 0x70) = *(int *)(DAT_00020488 + 0x70) + 1;
  return;
}

// ===== 0001ffc8 xTaskResumeAll

/* callgraph 0.80 from 0x080191a8 */

undefined4 xTaskResumeAll(void)

{
  int iVar1;
  int iVar2;
  int extraout_r1;
  int extraout_r2;
  undefined4 uVar3;
  int *unaff_r5;
  uint uVar4;
  char cVar5;
  
  iVar1 = xTaskRemoveFromEventList_frag_0002020c();
  uVar4 = 0;
  uVar3 = 0;
  if (iVar1 == 0) {
    xTaskIncrementTick_frag_0001ff3c();
    xTaskIncrementTick_frag_000201b6();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  vPortEnterCritical();
  unaff_r5[0x1c] = unaff_r5[0x1c] + -1;
  if ((unaff_r5[0x1c] == 0) && (unaff_r5[0x13] != 0)) {
    while (*unaff_r5 != 0) {
      uVar4 = *(uint *)(unaff_r5[3] + 0xc);
      xTaskIncrementTick_frag_00020064();
      uxListRemove(uVar4 + 4);
      nop_0002006c();
      unaff_r5[0x15] = extraout_r1;
      iVar1 = xTaskResumeAll_frag_0002005a();
      cVar5 = 0xfffffffb < uVar4;
      vListInsertEnd(iVar1 + extraout_r2,uVar4 + 4);
      nop_0001fef4(*(undefined4 *)(uVar4 + 0x2c));
      if (cVar5 != '\0') {
        unaff_r5[0x18] = 1;
      }
    }
    if (uVar4 != 0) {
      prvResetNextTaskUnblockTime();
    }
    iVar1 = unaff_r5[0x17];
    if (iVar1 != 0) {
      do {
        iVar2 = xTaskIncrementTick();
        if (iVar2 != 0) {
          unaff_r5[0x18] = 1;
        }
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
      unaff_r5[0x17] = 0;
    }
    if (unaff_r5[0x18] != 0) {
      uVar3 = 1;
      xTaskResumeAll_frag_000201b4(0x10000000,DAT_0002048c);
    }
  }
  vPortExitCritical();
  return uVar3;
}

// ===== 0002005a xTaskResumeAll_frag_0002005a

/* compiler fragment; callers: xTaskResumeAll */

int xTaskResumeAll_frag_0002005a(int param_1)

{
  return param_1 * 0x14;
}

// ===== 00020064 xTaskIncrementTick_frag_00020064

/* compiler fragment; callers: xTaskIncrementTick,xTaskResumeAll */

void xTaskIncrementTick_frag_00020064(void)

{
  int unaff_r6;
  
  uxListRemove(unaff_r6 + 0x18);
  return;
}

// ===== 0002006c nop_0002006c

/* compiler fragment; callers: xTaskIncrementTick,xTaskResumeAll */

void nop_0002006c(void)

{
  return;
}

// ===== 00020080 xTaskIncrementTick

/* fuzzy 0.89 from 0x0801923c */

undefined8 xTaskIncrementTick(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 in_r3;
  undefined4 uVar4;
  int unaff_r5;
  uint uVar5;
  uint uVar6;
  char cVar7;
  undefined8 uVar8;
  
  iVar1 = xTaskRemoveFromEventList_frag_0002020c();
  uVar4 = 0;
  if (iVar1 == 0) {
    uVar6 = *(int *)(unaff_r5 + 0x50) + 1;
    *(uint *)(unaff_r5 + 0x50) = uVar6;
    if (uVar6 == 0) {
      if (**(int **)(unaff_r5 + 0x2c) != 0) {
        xTaskIncrementTick_frag_0001ff3c();
        xTaskIncrementTick_frag_000201b6();
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      uVar2 = *(undefined4 *)(unaff_r5 + 0x2c);
      *(undefined4 *)(unaff_r5 + 0x2c) = *(undefined4 *)(unaff_r5 + 0x30);
      *(undefined4 *)(unaff_r5 + 0x30) = uVar2;
      *(int *)(unaff_r5 + 100) = *(int *)(unaff_r5 + 100) + 1;
      prvResetNextTaskUnblockTime();
    }
    iVar1 = DAT_00020484;
    if (*(uint *)(unaff_r5 + 0x6c) <= uVar6) {
      while (**(int **)(unaff_r5 + 0x2c) != 0) {
        uVar5 = *(uint *)(*(int *)(*(int *)(unaff_r5 + 0x2c) + 0xc) + 0xc);
        uVar3 = *(uint *)(uVar5 + 4);
        if (uVar6 < uVar3) goto LAB_00020108;
        uxListRemove(uVar5 + 4);
        if (*(int *)(uVar5 + 0x28) != 0) {
          xTaskIncrementTick_frag_00020064();
        }
        uVar8 = nop_0002006c();
        *(int *)(unaff_r5 + 0x54) = (int)((ulonglong)uVar8 >> 0x20);
        cVar7 = 0xfffffffb < uVar5;
        xTaskIncrementTick_frag_0001feec((int)uVar8 * 0x14,uVar5 + 4);
        nop_0001fef4(*(undefined4 *)(uVar5 + 0x2c));
        if (cVar7 != '\0') {
          uVar4 = 1;
        }
      }
      uVar3 = 0xffffffff;
LAB_00020108:
      *(uint *)(unaff_r5 + 0x6c) = uVar3;
    }
    if (1 < *(uint *)(iVar1 + *(int *)(*(int *)(unaff_r5 + 0x28) + 0x2c) * 0x14)) {
      uVar4 = 1;
    }
    if (*(int *)(unaff_r5 + 0x5c) != 0) goto LAB_0002012a;
  }
  else {
    *(int *)(unaff_r5 + 0x5c) = *(int *)(unaff_r5 + 0x5c) + 1;
  }
  Buzzer_Tick();
LAB_0002012a:
  if (*(int *)(unaff_r5 + 0x60) != 0) {
    uVar4 = 1;
  }
  return CONCAT44(in_r3,uVar4);
}

// ===== 00020136 vTaskSwitchContext

/* FreeRTOS */

void vTaskSwitchContext(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = DAT_0002036c;
  if (*(int *)(DAT_0002036c + 0x70) != 0) {
    *(undefined4 *)(DAT_0002036c + 0x60) = 1;
    return;
  }
  *(undefined4 *)(DAT_0002036c + 0x60) = 0;
  iVar3 = (0x1f - LZCOUNT(*(undefined4 *)(iVar2 + 0x54))) * 0x14;
  if (*(int *)(DAT_00020484 + iVar3) != 0) {
    iVar3 = iVar3 + DAT_00020484;
    iVar4 = *(int *)(*(int *)(iVar3 + 4) + 4);
    *(int *)(iVar3 + 4) = iVar4;
    if (iVar4 == iVar3 + 8) {
      *(undefined4 *)(iVar3 + 4) = *(undefined4 *)(iVar4 + 4);
    }
    *(undefined4 *)(iVar2 + 0x28) = *(undefined4 *)(*(int *)(iVar3 + 4) + 0xc);
    return;
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 00020188 vTaskPlaceOnEventList

/* FreeRTOS */

void vTaskPlaceOnEventList(int param_1,undefined4 param_2)

{
  if (param_1 != 0) {
    vListInsert(param_1,*(int *)(DAT_0002036c + 0x28) + 0x18);
    prvAddCurrentTaskToDelayedList(param_2,1);
    return;
  }
  xTaskIncrementTick_frag_0001ff3c();
  xTaskIncrementTick_frag_000201b6();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 000201ac vPortYield

/* exact 1.00 from 0x08019124 */

void vPortYield(void)

{
  *DAT_0002048c = 0x10000000;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}

// ===== 000201b4 xTaskResumeAll_frag_000201b4

/* compiler fragment; callers: xTaskResumeAll */

void xTaskResumeAll_frag_000201b4(undefined4 param_1,undefined4 *param_2)

{
  *param_2 = param_1;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}

// ===== 000201b6 xTaskIncrementTick_frag_000201b6

/* compiler fragment; callers:
   vTaskDelay,vTaskPlaceOnEventList,vTaskStartScheduler,xTaskCheckForTimeOut,xTaskCreateStatic,xTaskIncrementTick,xTaskPrio
    */

void xTaskIncrementTick_frag_000201b6(void)

{
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}

// ===== 000201c4 xTaskRemoveFromEventList

/* FreeRTOS */

longlong xTaskRemoveFromEventList(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int unaff_r5;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0xc) + 0xc);
  if (iVar2 == 0) {
    xTaskIncrementTick_frag_0001ff3c();
    xTaskIncrementTick_frag_000201b6();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uxListRemove(iVar2 + 0x18);
  iVar1 = xTaskRemoveFromEventList_frag_0002020c();
  if (iVar1 == 0) {
    uxListRemove_frag();
    prvAddTaskToReadyList_frag();
  }
  vListInsertEnd();
  if (*(uint *)(*(int *)(unaff_r5 + 0x28) + 0x2c) < *(uint *)(iVar2 + 0x2c)) {
    *(undefined4 *)(unaff_r5 + 0x60) = 1;
    return CONCAT44(param_4,1);
  }
  return (ulonglong)param_4 << 0x20;
}

// ===== 0002020c xTaskRemoveFromEventList_frag_0002020c

/* compiler fragment; callers: xTaskIncrementTick,xTaskRemoveFromEventList,xTaskResumeAll */

undefined4 xTaskRemoveFromEventList_frag_0002020c(void)

{
  return *(undefined4 *)(DAT_00020488 + 0x70);
}

// ===== 00020214 vTaskInternalSetTimeOutState

/* exact 1.00 from 0x080193ba */

void vTaskInternalSetTimeOutState(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = DAT_00020488;
  *param_1 = *(undefined4 *)(DAT_00020488 + 100);
  param_1[1] = *(undefined4 *)(iVar1 + 0x50);
  return;
}

// ===== 00020222 xTaskCheckForTimeOut

/* FreeRTOS */

undefined8 xTaskCheckForTimeOut(int *param_1,uint *param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  
  if (param_1 == (int *)0x0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xTaskIncrementTick_frag_000201b6();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == (uint *)0x0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xTaskIncrementTick_frag_000201b6();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  vPortEnterCritical(0x50);
  uVar4 = *param_2;
  uVar2 = *(uint *)(DAT_00020488 + 0x50) - param_1[1];
  if (uVar4 == 0xffffffff) {
LAB_00020272:
    uVar3 = 0;
  }
  else {
    if ((*(int *)(DAT_00020488 + 100) == *param_1) ||
       (*(uint *)(DAT_00020488 + 0x50) < (uint)param_1[1])) {
      if (uVar2 < uVar4) {
        *param_2 = uVar4 - uVar2;
        vTaskInternalSetTimeOutState(param_1);
        goto LAB_00020272;
      }
      *param_2 = 0;
    }
    uVar3 = 1;
  }
  vPortExitCritical();
  return CONCAT44(param_4,uVar3);
}

// ===== 00020284 vTaskMissedYield

/* exact 1.00 from 0x0801940e */

void vTaskMissedYield(void)

{
  *(undefined4 *)(DAT_00020488 + 0x60) = 1;
  return;
}

// ===== 000202ca prvResetNextTaskUnblockTime

/* exact 1.00 from 0x0801947e */

void prvResetNextTaskUnblockTime(void)

{
  undefined4 uVar1;
  
  if (**(int **)(DAT_0002036c + 0x2c) == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = *(undefined4 *)(*(int *)(*(int *)(*(int *)(DAT_0002036c + 0x2c) + 0xc) + 0xc) + 4);
  }
  *(undefined4 *)(DAT_0002036c + 0x6c) = uVar1;
  return;
}

// ===== 000202e4 xTaskPriorityInherit

/* FreeRTOS (mutexes in use) */

undefined4 xTaskPriorityInherit(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int unaff_r6;
  int unaff_r7;
  char cVar4;
  bool bVar5;
  undefined8 uVar6;
  
  iVar1 = DAT_00020488;
  uVar2 = 0;
  if (param_1 != 0) {
    if (*(uint *)(param_1 + 0x2c) < *(uint *)(*(int *)(DAT_00020488 + 0x28) + 0x2c)) {
      cVar4 = *(int *)(param_1 + 0x18) == 0;
      if (-1 < *(int *)(param_1 + 0x18)) {
        *(int *)(param_1 + 0x18) = 10 - *(int *)(*(int *)(DAT_00020488 + 0x28) + 0x2c);
      }
      xTaskPriorityInherit_frag_000203f2();
      if (cVar4 == '\0') {
        *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(*(int *)(iVar1 + 0x28) + 0x2c);
      }
      else {
        uVar6 = uxListRemove_frag();
        bVar5 = (int)uVar6 == 0;
        if (bVar5) {
          uVar6 = CONCAT44(*(undefined4 *)(unaff_r6 + unaff_r7 * *(int *)(param_1 + 0x2c)),
                           *(int *)(param_1 + 0x2c));
        }
        if (bVar5 && (int)((ulonglong)uVar6 >> 0x20) == 0) {
          *(uint *)(iVar1 + 0x54) = *(uint *)(iVar1 + 0x54) & ~(1 << ((uint)uVar6 & 0xff));
        }
        uVar3 = *(uint *)(*(int *)(iVar1 + 0x28) + 0x2c);
        *(uint *)(param_1 + 0x2c) = uVar3;
        *(uint *)(iVar1 + 0x54) = *(uint *)(iVar1 + 0x54) | 1 << (uVar3 & 0xff);
        vListInsertEnd(unaff_r7 * uVar3 + unaff_r6,param_1 + 4);
      }
    }
    else if (*(uint *)(*(int *)(DAT_00020488 + 0x28) + 0x2c) <= *(uint *)(param_1 + 0x48)) {
      return 0;
    }
    uVar2 = 1;
  }
  return uVar2;
}

// ===== 00020370 uxListRemove_frag

/* fuzzy 1.00 from 0x080193b4 */

void uxListRemove_frag(void)

{
  int unaff_r4;
  
  uxListRemove(unaff_r4 + 4);
  return;
}

// ===== 00020376 xTaskPriorityDisinherit

/* FreeRTOS */

undefined4 xTaskPriorityDisinherit(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_r2;
  uint uVar3;
  int extraout_r3;
  int unaff_r5;
  int unaff_r6;
  int unaff_r7;
  char cVar4;
  bool bVar5;
  undefined8 uVar6;
  
  if (param_1 != 0) {
    if (*(int *)(param_1 + 0x4c) == 0) {
      bVar5 = (bool)isCurrentModePrivileged();
      if (bVar5) {
        setBasePriority(0x50);
      }
      xTaskIncrementTick_frag_000201b6();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    uVar3 = *(uint *)(param_1 + 0x48);
    if (*(uint *)(param_1 + 0x48) < param_2) {
      uVar3 = param_2;
    }
    if ((*(uint *)(param_1 + 0x2c) != uVar3) && (cVar4 = *(int *)(param_1 + 0x4c) == 1, (bool)cVar4)
       ) {
      xTaskPriorityDisinherit_frag_0001ff5e(1,*(uint *)(param_1 + 0x2c),0x50);
      if (cVar4 != '\0') {
        bVar5 = (bool)isCurrentModePrivileged();
        if (bVar5) {
          setBasePriority(extraout_r2);
        }
        xTaskIncrementTick_frag_000201b6();
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      *(int *)(param_1 + 0x2c) = extraout_r3;
      cVar4 = *(int *)(param_1 + 0x18) == 0;
      if (-1 < *(int *)(param_1 + 0x18)) {
        *(int *)(param_1 + 0x18) = 10 - extraout_r3;
      }
      xTaskPriorityInherit_frag_000203f2();
      if (cVar4 != '\0') {
        uVar6 = uxListRemove_frag();
        bVar5 = (int)uVar6 == 0;
        if (bVar5) {
          uVar6 = CONCAT44(*(undefined4 *)(unaff_r6 + unaff_r7 * *(int *)(param_1 + 0x2c)),
                           *(int *)(param_1 + 0x2c));
        }
        if (bVar5 && (int)((ulonglong)uVar6 >> 0x20) == 0) {
          *(uint *)(unaff_r5 + 0x54) = *(uint *)(unaff_r5 + 0x54) & ~(1 << ((uint)uVar6 & 0xff));
        }
        iVar1 = prvAddTaskToReadyList_frag();
        uVar2 = vListInsertEnd(unaff_r7 * iVar1 + unaff_r6,param_1 + 4,param_4);
        return uVar2;
      }
    }
  }
  return param_4;
}

// ===== 000203f2 xTaskPriorityInherit_frag_000203f2

/* compiler fragment; callers: xTaskPriorityDisinherit,xTaskPriorityInherit */

undefined8 xTaskPriorityInherit_frag_000203f2(undefined4 param_1,int param_2)

{
  int unaff_r4;
  
  return CONCAT44(param_2 * 0x14 + DAT_00020484,*(undefined4 *)(unaff_r4 + 0x14));
}

// ===== 00020408 prvAddTaskToReadyList_frag

/* exact 1.00 from 0x080192ea */

void prvAddTaskToReadyList_frag(void)

{
  int unaff_r4;
  int unaff_r5;
  
  *(uint *)(unaff_r5 + 0x54) = *(uint *)(unaff_r5 + 0x54) | 1 << (*(uint *)(unaff_r4 + 0x2c) & 0xff)
  ;
  return;
}

// ===== 00020416 xQueueReceive_frag_00020416

/* compiler fragment; callers: xQueueReceive */

undefined4 xQueueReceive_frag_00020416(void)

{
  int iVar1;
  
  iVar1 = DAT_00020488;
  if (*(int *)(DAT_00020488 + 0x28) != 0) {
    *(int *)(*(int *)(DAT_00020488 + 0x28) + 0x4c) =
         *(int *)(*(int *)(DAT_00020488 + 0x28) + 0x4c) + 1;
  }
  return *(undefined4 *)(iVar1 + 0x28);
}

// ===== 0002042a prvAddCurrentTaskToDelayedList

/* fuzzy 0.91 from 0x08019498 */

undefined4
prvAddCurrentTaskToDelayedList(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  
  iVar1 = DAT_00020488;
  uVar4 = *(uint *)(DAT_00020488 + 0x50);
  iVar2 = uxListRemove(*(int *)(DAT_00020488 + 0x28) + 4);
  if (iVar2 == 0) {
    prvAddCurrentTaskToDelayedList_frag_0001fefe
              (*(undefined4 *)(*(int *)(iVar1 + 0x28) + 0x2c),*(undefined4 *)(iVar1 + 0x54));
  }
  if ((param_1 == -1) && (param_2 != 0)) {
    uVar3 = vListInsertEnd(iVar1 + 0x38,*(int *)(iVar1 + 0x28) + 4,param_4);
    return uVar3;
  }
  uVar5 = param_1 + uVar4;
  *(uint *)(*(int *)(iVar1 + 0x28) + 4) = uVar5;
  if (uVar5 < uVar4) {
    uVar3 = vListInsert(*(undefined4 *)(iVar1 + 0x30),*(int *)(iVar1 + 0x28) + 4,param_4);
    return uVar3;
  }
  vListInsert(*(undefined4 *)(iVar1 + 0x2c),*(int *)(iVar1 + 0x28) + 4);
  if (uVar5 < *(uint *)(iVar1 + 0x6c)) {
    *(uint *)(iVar1 + 0x6c) = uVar5;
  }
  return param_4;
}

// ===== 00020744 pxPortInitialiseStack

/* FreeRTOS port (ARM_CM4F) */

int pxPortInitialiseStack(int param_1,uint param_2,undefined4 param_3)

{
  *(uint *)(param_1 + -8) = param_2 & 0xfffffffe;
  *(undefined4 *)(param_1 + -4) = 0x1000000;
  *(undefined4 *)(param_1 + -0x20) = param_3;
  *(undefined **)(param_1 + -0xc) = &DAT_0002076d;
  *(undefined4 *)(param_1 + -0x24) = 0xfffffffd;
  return param_1 + -0x44;
}

// ===== 00020794 xPortStartScheduler

/* FreeRTOS port */

longlong xPortStartScheduler(void)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  int *piVar4;
  byte *pbVar5;
  uint local_18;
  
  pbVar5 = DAT_00020910;
  piVar4 = DAT_00020904;
  pbVar3 = DAT_00020900;
  if (*DAT_00020904 == DAT_00020908) {
    vPortSVCHandler(0x50);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (*DAT_00020904 == DAT_0002090c) {
    vPortSVCHandler(0x50);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  bVar1 = *DAT_00020910;
  *DAT_00020910 = 0xff;
  bVar2 = *pbVar5;
  local_18 = CONCAT31(local_18._1_3_,bVar2);
  *pbVar3 = bVar2 & 0x50;
  pbVar3[8] = 7;
  pbVar3[9] = 0;
  pbVar3[10] = 0;
  pbVar3[0xb] = 0;
  while ((int)(local_18 << 0x18) < 0) {
    *(int *)(pbVar3 + 8) = *(int *)(pbVar3 + 8) + -1;
    local_18 = CONCAT31(local_18._1_3_,(char)local_18 << 1);
  }
  if (*(int *)(pbVar3 + 8) == 3) {
    pbVar3[8] = 0;
    pbVar3[9] = 3;
    pbVar3[10] = 0;
    pbVar3[0xb] = 0;
    *pbVar5 = bVar1;
    piVar4[8] = piVar4[8] | 0xf00000;
    piVar4[8] = piVar4[8] | 0xf0000000;
    vPortSetupTimerInterrupt();
    pbVar3[4] = 0;
    pbVar3[5] = 0;
    pbVar3[6] = 0;
    pbVar3[7] = 0;
    xPortStartScheduler_frag_00024fa8();
    *DAT_00020914 = *DAT_00020914 | 0xc0000000;
    prvPortStartFirstTask();
    return (ulonglong)local_18 << 0x20;
  }
  vPortSVCHandler(0x50);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0002083a vPortEnterCritical

/* FreeRTOS port */

undefined4 vPortEnterCritical(void)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  iVar2 = *(int *)(DAT_00020900 + 4) + 1;
  *(int *)(DAT_00020900 + 4) = iVar2;
  if ((iVar2 != 1) || ((*DAT_00020918 & 0xff) == 0)) {
    return 0x50;
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0002086c vPortExitCritical

/* FreeRTOS port */

int vPortExitCritical(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_00020900;
  if (*(int *)(DAT_00020900 + 4) == 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  iVar3 = *(int *)(DAT_00020900 + 4) + -1;
  *(int *)(DAT_00020900 + 4) = iVar3;
  if (iVar3 == 0) {
    iVar2 = 0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0);
    }
  }
  return iVar2;
}

// ===== 000208ae vPortSVCHandler

/* gapfill 0.54 from 0x0801ecae */

void vPortSVCHandler(undefined4 param_1)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(param_1);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}

// ===== 000208bc vPortValidateInterruptPriority

/* FreeRTOS port */

void vPortValidateInterruptPriority(void)

{
  bool bVar1;
  uint uVar2;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = getCurrentExceptionNumber();
    uVar2 = uVar2 & 0x1ff;
  }
  if ((0xf < uVar2) && (*(byte *)(DAT_0002091c + uVar2) < *DAT_00020900)) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((*DAT_00020920 & 0x700) <= *(uint *)(DAT_00020900 + 8)) {
    return;
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 00020924 vPortSetupTimerInterrupt

/* SysTick = SystemCoreClock/1000 */

void vPortSetupTimerInterrupt(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_00020944;
  *DAT_00020944 = 0;
  puVar1[2] = 0;
  puVar1[1] = *DAT_00020948 / 1000 - 1;
  *puVar1 = 7;
  return;
}

// ===== 00021808 vTaskStartScheduler_frag_00021808

/* compiler fragment; callers: vTaskStartScheduler */

void vTaskStartScheduler_frag_00021808(int *param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  
  iVar1 = DAT_00021b3c;
  *param_1 = DAT_00021b3c;
  *param_2 = iVar1 + 0x58;
  *param_3 = 0x80;
  return;
}

// ===== 00021818 vPortEnterCritical

undefined4 vPortEnterCritical(void)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  iVar2 = *(int *)(DAT_00020900 + 4) + 1;
  *(int *)(DAT_00020900 + 4) = iVar2;
  if ((iVar2 != 1) || ((*DAT_00020918 & 0xff) == 0)) {
    return 0x50;
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ===== 0002181c vPortExitCritical

int vPortExitCritical(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_00020900;
  if (*(int *)(DAT_00020900 + 4) == 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  iVar3 = *(int *)(DAT_00020900 + 4) + -1;
  *(int *)(DAT_00020900 + 4) = iVar3;
  if (iVar3 == 0) {
    iVar2 = 0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0);
    }
  }
  return iVar2;
}

// ===== 00021820 vTaskDelay

void vTaskDelay(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
    if (*(int *)(DAT_0002036c + 0x70) != 0) {
      xTaskIncrementTick_frag_0001ff3c();
      xTaskIncrementTick_frag_000201b6();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    vTaskSuspendAll();
    prvAddCurrentTaskToDelayedList(param_1,0);
    iVar1 = xTaskResumeAll();
    if (iVar1 != 0) {
      return;
    }
  }
  vPortYield();
  return;
}

// ===== 00021824 frag_00021824

/* compiler fragment; callers:  */

undefined4 frag_00021824(void)

{
  return *(undefined4 *)(DAT_00020488 + 0x50);
}

// ===== 00021e56 xTaskGetTickCount

undefined4 xTaskGetTickCount(void)

{
  return *(undefined4 *)(DAT_00020488 + 0x50);
}

// ===== 00024920 xTaskGetTickCount

/* callgraph 1.00 from 0x0801de9c */

undefined4 xTaskGetTickCount(void)

{
  return *(undefined4 *)(DAT_00020488 + 0x50);
}

// ===== 00024e74 vListInitialise

/* exact 1.00 from 0x0801e420 */

void vListInitialise(undefined4 *param_1)

{
  param_1[1] = param_1 + 2;
  param_1[2] = 0xffffffff;
  param_1[3] = param_1 + 2;
  param_1[4] = param_1 + 2;
  *param_1 = 0;
  return;
}

// ===== 00024e8e vListInitialiseItem

/* exact 1.00 from 0x0801e43a */

void vListInitialiseItem(int param_1)

{
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}

// ===== 00024e94 vListInsertEnd

/* exact 1.00 from 0x0801e440 */

void vListInsertEnd(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_1[1];
  *(int *)(param_2 + 4) = iVar1;
  *(undefined4 *)(param_2 + 8) = *(undefined4 *)(iVar1 + 8);
  *(int *)(*(int *)(iVar1 + 8) + 4) = param_2;
  *(int *)(iVar1 + 8) = param_2;
  *(int **)(param_2 + 0x10) = param_1;
  *param_1 = *param_1 + 1;
  return;
}

// ===== 00024eac vListInsert

/* exact 1.00 from 0x0801e458 */

void vListInsert(int *param_1,uint *param_2)

{
  uint uVar1;
  uint *puVar2;
  
  if (*param_2 == 0xffffffff) {
    puVar2 = (uint *)param_1[4];
  }
  else {
    puVar2 = (uint *)(param_1 + 2);
    while (*(uint *)puVar2[1] <= *param_2) {
      puVar2 = (uint *)puVar2[1];
    }
  }
  uVar1 = puVar2[1];
  param_2[1] = uVar1;
  *(uint **)(uVar1 + 8) = param_2;
  param_2[2] = (uint)puVar2;
  puVar2[1] = (uint)param_2;
  param_2[4] = (uint)param_1;
  *param_1 = *param_1 + 1;
  return;
}

// ===== 00024ede uxListRemove

/* fuzzy 0.99 from 0x0801e48a */

int uxListRemove(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x10);
  *(undefined4 *)(*(int *)(param_1 + 4) + 8) = *(undefined4 *)(param_1 + 8);
  *(undefined4 *)(*(int *)(param_1 + 8) + 4) = *(undefined4 *)(param_1 + 4);
  if (piVar1[1] == param_1) {
    piVar1[1] = *(int *)(param_1 + 8);
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  *piVar1 = *piVar1 + -1;
  return *piVar1;
}

// ===== 00024f88 prvPortStartFirstTask

/* FreeRTOS port */

void prvPortStartFirstTask(void)

{
  bool bVar1;
  char cVar2;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(*(undefined4 *)*DAT_00024fbc);
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setThreadModePrivileged(1);
    bVar1 = (bool)isThreadMode();
    if (bVar1) {
      cVar2 = isUsingMainStack();
      setStackMode(cVar2 == '\x01');
    }
  }
  enableIRQinterrupts();
  enableFIQinterrupts();
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  software_interrupt(0);
  *DAT_00024fc0 = *DAT_00024fc0 | 0xf00000;
  return;
}

// ===== 00024fa8 xPortStartScheduler_frag_00024fa8

/* compiler fragment; callers: xPortStartScheduler */

void xPortStartScheduler_frag_00024fa8(void)

{
  *DAT_00024fc0 = *DAT_00024fc0 | 0xf00000;
  return;
}

// ===== 0002b66c xQueueGenericReset

/* callgraph 0.93 from 0x08024924 */

undefined8 xQueueGenericReset(int *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  if (param_1 == (int *)0x0) {
    xQueueGenericReset_frag_0002b758();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  vPortEnterCritical();
  param_1[1] = *param_1 + param_1[0x10] * param_1[0xf];
  param_1[0xe] = 0;
  param_1[2] = *param_1;
  param_1[3] = *param_1 + param_1[0x10] * (param_1[0xf] + -1);
  *(undefined1 *)(param_1 + 0x11) = 0xff;
  *(undefined1 *)((int)param_1 + 0x45) = 0xff;
  if (param_2 == 0) {
    if ((param_1[4] != 0) && (iVar1 = xTaskRemoveFromEventList(param_1 + 4), iVar1 != 0)) {
      *DAT_0002b9dc = 0x10000000;
      xQueueGenericSendFromISR_frag_0002b7ec();
    }
  }
  else {
    vListInitialise(param_1 + 4);
    vListInitialise(param_1 + 9);
  }
  vPortExitCritical();
  return CONCAT44(param_4,1);
}

// ===== 0002b6e4 xQueueGenericCreateStatic

/* WARNING: Removing unreachable block (ram,0x0002b730) */
/* WARNING: Removing unreachable block (ram,0x0002b734) */
/* WARNING: Removing unreachable block (ram,0x0002b738) */
/* FreeRTOS */

undefined8 xQueueGenericCreateStatic(int param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  
  if (param_1 == 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xQueueGenericSendFromISR_frag_0002b7ec();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_4 == 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xQueueGenericSendFromISR_frag_0002b7ec();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_3 == 0) {
    if (param_2 != 0) {
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        setBasePriority(0x50);
      }
      xQueueGenericSendFromISR_frag_0002b7ec();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
  }
  else if (param_2 == 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xQueueGenericSendFromISR_frag_0002b7ec();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  prvInitialiseNewQueue();
  return CONCAT44(param_4,param_4);
}

// ===== 0002b73a prvInitialiseNewQueue

/* exact 1.00 from 0x080249a8 */

undefined4
prvInitialiseNewQueue
          (undefined4 param_1,int param_2,undefined4 *param_3,undefined4 param_4,undefined4 *param_5
          )

{
  if (param_2 == 0) {
    param_3 = param_5;
  }
  *param_5 = param_3;
  param_5[0xf] = param_1;
  param_5[0x10] = param_2;
  xQueueGenericReset(param_5,1);
  *(char *)(param_5 + 0x13) = (char)param_4;
  return param_4;
}

// ===== 0002b758 xQueueGenericReset_frag_0002b758

/* compiler fragment; callers: xQueueGenericReset */

undefined4 xQueueGenericReset_frag_0002b758(void)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return 0x50;
}

// ===== 0002b768 xQueueGenericSendFromISR

/* FreeRTOS */

undefined8
xQueueGenericSendFromISR(int *param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  if (param_1 == (int *)0x0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xQueueGenericSendFromISR_frag_0002b7ec();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_1[0x10] != 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xQueueGenericSendFromISR_frag_0002b7ec();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((*param_1 == 0) && (param_1[1] != 0)) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xQueueGenericSendFromISR_frag_0002b7ec();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  vPortValidateInterruptPriority();
  uVar5 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar5 = getBasePriority();
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0x50);
  }
  uVar2 = xQueueGenericSendFromISR_frag_0002b954();
  if (uVar2 < (uint)param_1[0xf]) {
    param_1[0xe] = uVar2 + 1;
    if (*(char *)((int)param_1 + 0x45) == -1) {
      if ((param_1[9] != 0) &&
         (iVar3 = xQueueGenericSendFromISR_frag_0002b94c(),
         iVar3 != 0 && param_2 != (undefined4 *)0x0)) {
        *param_2 = 1;
      }
    }
    else {
      *(char *)((int)param_1 + 0x45) = *(char *)((int)param_1 + 0x45) + '\x01';
    }
    uVar4 = 1;
  }
  else {
    uVar4 = 0;
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(uVar5);
  }
  return CONCAT44(param_4,uVar4);
}

// ===== 0002b7ec xQueueGenericSendFromISR_frag_0002b7ec

/* compiler fragment; callers:
   xQueueGenericCreateStatic,xQueueGenericReset,xQueueGenericSendFromISR,xQueueReceive */

void xQueueGenericSendFromISR_frag_0002b7ec(void)

{
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}

// ===== 0002b7f6 xQueueReceive

/* FreeRTOS */

undefined8 xQueueReceive(int *param_1,int param_2)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  undefined4 uStack_28;
  
  bVar1 = false;
  iVar6 = 0;
  cVar7 = '\0';
  if (param_1 == (int *)0x0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xQueueGenericSendFromISR_frag_0002b7ec();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_1[0x10] != 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority(0x50);
    }
    xQueueGenericSendFromISR_frag_0002b7ec();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  do {
    while( true ) {
      vPortEnterCritical();
      puVar2 = DAT_0002b9dc;
      if (param_1[0xe] != 0) {
        param_1[0xe] = param_1[0xe] + -1;
        if (*param_1 == 0) {
          iVar6 = xQueueReceive_frag_00020416();
          param_1[1] = iVar6;
        }
        if ((param_1[4] != 0) && (iVar6 = xTaskRemoveFromEventList(param_1 + 4), iVar6 != 0)) {
          *puVar2 = 0x10000000;
          xQueueGenericSendFromISR_frag_0002b7ec();
        }
        vPortExitCritical();
        uVar3 = 1;
        goto LAB_0002b914;
      }
      if (param_2 == 0) {
        if (iVar6 != 0) {
          bVar1 = (bool)isCurrentModePrivileged();
          if (bVar1) {
            setBasePriority(0x50);
          }
          xQueueGenericSendFromISR_frag_0002b7ec();
          do {
                    /* WARNING: Do nothing block with infinite loop */
          } while( true );
        }
        goto LAB_0002b90e;
      }
      if (!bVar1) {
        xQueueReceive_frag_0002b918();
        bVar1 = true;
        cVar7 = '\0';
      }
      vPortExitCritical();
      vTaskSuspendAll();
      vPortEnterCritical();
      puVar4 = (undefined1 *)nop_0002b93e();
      if (cVar7 != '\0') {
        *puVar4 = 0;
      }
      iVar5 = nop_0002b926();
      if (cVar7 != '\0') {
        *(undefined1 *)(iVar5 + 1) = 0;
      }
      vPortExitCritical();
      iVar5 = xQueueReceive_frag_0002b91e();
      if (iVar5 != 0) break;
      iVar5 = prvIsQueueEmpty();
      cVar7 = iVar5 == 0;
      if ((bool)cVar7) {
        xQueueReceive_frag_0002b930();
        xTaskResumeAll();
      }
      else {
        if (*param_1 == 0) {
          vPortEnterCritical();
          iVar6 = xTaskPriorityInherit(param_1[1]);
          vPortExitCritical();
        }
        xQueueReceive_frag_0002b934();
        xQueueReceive_frag_0002b930();
        iVar5 = xTaskResumeAll();
        cVar7 = iVar5 == 0;
        if ((bool)cVar7) {
          *puVar2 = 0x10000000;
          xQueueGenericSendFromISR_frag_0002b7ec();
        }
      }
    }
    prvUnlockQueue(param_1);
    xTaskResumeAll();
    iVar5 = prvIsQueueEmpty(param_1);
    cVar7 = '\x01';
  } while (iVar5 == 0);
  if (iVar6 != 0) {
    vPortEnterCritical();
    if (param_1[9] == 0) {
      iVar6 = 0;
    }
    else {
      iVar6 = 10 - *(int *)param_1[0xc];
    }
    xTaskPriorityDisinherit(param_1[1],iVar6);
LAB_0002b90e:
    vPortExitCritical();
  }
  uVar3 = 0;
LAB_0002b914:
  return CONCAT44(uStack_28,uVar3);
}

// ===== 0002b918 xQueueReceive_frag_0002b918

/* compiler fragment; callers: xQueueReceive */

void xQueueReceive_frag_0002b918(void)

{
  vTaskInternalSetTimeOutState();
  return;
}

// ===== 0002b91e xQueueReceive_frag_0002b91e

/* compiler fragment; callers: xQueueReceive */

void xQueueReceive_frag_0002b91e(void)

{
  xTaskCheckForTimeOut();
  return;
}

// ===== 0002b926 nop_0002b926

/* compiler fragment; callers: xQueueReceive */

void nop_0002b926(void)

{
  return;
}

// ===== 0002b930 xQueueReceive_frag_0002b930

/* compiler fragment; callers: xQueueReceive */

void xQueueReceive_frag_0002b930(void)

{
  prvUnlockQueue();
  return;
}

// ===== 0002b934 xQueueReceive_frag_0002b934

/* compiler fragment; callers: xQueueReceive */

void xQueueReceive_frag_0002b934(void)

{
  int unaff_r4;
  undefined4 in_stack_00000008;
  
  vTaskPlaceOnEventList(unaff_r4 + 0x24,in_stack_00000008);
  return;
}

// ===== 0002b93e nop_0002b93e

/* compiler fragment; callers: xQueueReceive */

void nop_0002b93e(void)

{
  return;
}

// ===== 0002b94c xQueueGenericSendFromISR_frag_0002b94c

/* compiler fragment; callers: prvUnlockQueue,xQueueGenericSendFromISR */

void xQueueGenericSendFromISR_frag_0002b94c(void)

{
  int unaff_r4;
  
  xTaskRemoveFromEventList(unaff_r4 + 0x24);
  return;
}

// ===== 0002b954 xQueueGenericSendFromISR_frag_0002b954

/* compiler fragment; callers: xQueueGenericSendFromISR */

undefined4 xQueueGenericSendFromISR_frag_0002b954(void)

{
  int unaff_r4;
  
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return *(undefined4 *)(unaff_r4 + 0x38);
}

// ===== 0002b960 prvUnlockQueue

/* fuzzy 0.90 from 0x08024bc4 */

void prvUnlockQueue(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  vPortEnterCritical();
  iVar2 = (int)*(char *)(param_1 + 0x45);
  while ((0 < (char)iVar2 && (*(int *)(param_1 + 0x24) != 0))) {
    iVar1 = xQueueGenericSendFromISR_frag_0002b94c();
    if (iVar1 != 0) {
      vTaskMissedYield();
    }
    iVar2 = (char)iVar2 + -1;
  }
  *(undefined1 *)(param_1 + 0x45) = 0xff;
  vPortExitCritical();
  vPortEnterCritical();
  iVar2 = (int)*(char *)(param_1 + 0x44);
  while ((0 < (char)iVar2 && (*(int *)(param_1 + 0x10) != 0))) {
    iVar1 = xTaskRemoveFromEventList((int *)(param_1 + 0x10));
    if (iVar1 != 0) {
      vTaskMissedYield();
    }
    iVar2 = (char)iVar2 + -1;
  }
  *(char *)(param_1 + 0x44) = -1;
  vPortExitCritical(param_4);
  return;
}

// ===== 0002b9c6 prvIsQueueEmpty

/* fuzzy 0.98 from 0x08024c30 */

uint prvIsQueueEmpty(int param_1)

{
  int iVar1;
  
  vPortEnterCritical();
  iVar1 = *(int *)(param_1 + 0x38);
  vPortExitCritical();
  return -(uint)(iVar1 == 0) >> 0x1f;
}

// ===== 0002d69c vTaskDelay

void vTaskDelay(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
    if (*(int *)(DAT_0002036c + 0x70) != 0) {
      xTaskIncrementTick_frag_0001ff3c();
      xTaskIncrementTick_frag_000201b6();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    vTaskSuspendAll();
    prvAddCurrentTaskToDelayedList(param_1,0);
    iVar1 = xTaskResumeAll();
    if (iVar1 != 0) {
      return;
    }
  }
  vPortYield();
  return;
}

// ===== 0002ee2e queue_frag_memcpy_thunk

/* callgraph 1.00 from 0x08024c44 */

undefined4 queue_frag_memcpy_thunk(undefined4 param_1)

{
  memcpy();
  return param_1;
}

// ===== 0002ee32 frag_0002ee32

/* compiler fragment; callers:  */

undefined4 frag_0002ee32(undefined4 param_1)

{
  memcpy();
  return param_1;
}

