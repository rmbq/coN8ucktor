/*
 * generated/third_party/freertos/tasks.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x08018f9c .. 0x08019518
 */
#include "ghidra_types.h"

// ===== 08018f9c xTaskCreateStatic

/* FreeRTOS */

undefined4 xTaskCreateStatic(void)

{
  int unaff_r4;
  int in_stack_00000004;
  int in_stack_00000008;
  undefined4 local_10;
  
  if (in_stack_00000008 != 0) {
    unaff_r4 = in_stack_00000004;
  }
  if (in_stack_00000008 == 0 || unaff_r4 == 0) {
    local_10 = 0;
  }
  else {
    *(int *)(in_stack_00000008 + 0x30) = unaff_r4;
    prvInitialiseNewTask();
    prvAddNewTaskToReadyList(in_stack_00000008);
  }
  return local_10;
}

// ===== 08018fd2 prvInitialiseNewTask

/* FreeRTOS tasks.c */

void prvInitialiseNewTask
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
  } while (uVar2 < 0x10);
  *(undefined1 *)((int)param_7 + 0x43) = 0;
  if (9 < param_5) {
    param_5 = 9;
  }
  param_7[0xb] = param_5;
  vListInitialiseItem(param_7 + 1);
  vListInitialiseItem(param_7 + 6);
  param_7[6] = 10 - param_5;
  param_7[4] = param_7;
  param_7[9] = param_7;
  param_7[0x13] = 0;
  *(undefined1 *)(param_7 + 0x14) = 0;
  uVar3 = pxPortInitialiseStack((iVar1 + param_3 * 4) - 4U & 0xfffffff8,param_1,param_4);
  *param_7 = uVar3;
  if (param_6 != (undefined4 *)0x0) {
    *param_6 = param_7;
  }
  return;
}

// ===== 08019050 prvAddNewTaskToReadyList

/* FreeRTOS tasks.c */

void prvAddNewTaskToReadyList(uint param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  char cVar5;
  
  vPortEnterCritical();
  iVar2 = DAT_08019508;
  iVar1 = DAT_08019504;
  cVar5 = 0xfffffffe < *(uint *)(DAT_08019504 + 0x4c);
  *(uint *)(DAT_08019504 + 0x4c) = *(uint *)(DAT_08019504 + 0x4c) + 1;
  if (*(int *)(iVar1 + 0x28) == 0) {
    *(uint *)(iVar1 + 0x28) = param_1;
    if (*(int *)(iVar1 + 0x4c) == 1) {
      uVar4 = 0;
      do {
        vListInitialise(uVar4 * 0x14 + iVar2);
        uVar4 = uVar4 + 1;
      } while (uVar4 < 10);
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
    tasks_frag_priorities();
    if (cVar5 != '\0') {
      *(uint *)(iVar1 + 0x28) = param_1;
    }
  }
  iVar3 = *(int *)(iVar1 + 0x68) + 1;
  *(int *)(iVar1 + 0x68) = iVar3;
  *(int *)(param_1 + 0x44) = iVar3;
  *(uint *)(iVar1 + 0x54) = *(uint *)(iVar1 + 0x54) | 1 << (*(uint *)(param_1 + 0x2c) & 0xff);
  cVar5 = 0xfffffffb < param_1;
  vListInsertEnd(*(int *)(param_1 + 0x2c) * 0x14 + iVar2,param_1 + 4);
  vPortExitCritical();
  if ((*(int *)(iVar1 + 0x58) != 0) && (tasks_frag_priorities2(), cVar5 == '\0')) {
    vPortYield();
  }
  return;
}

// ===== 080190fc tasks_frag_priorities

/* compiler-outlined fragment of tasks.c */

undefined8 tasks_frag_priorities(void)

{
  int unaff_r4;
  int unaff_r5;
  
  return CONCAT44(*(undefined4 *)(*(int *)(unaff_r5 + 0x28) + 0x2c),*(undefined4 *)(unaff_r4 + 0x2c)
                 );
}

// ===== 080190fe traceTASK_nop

void traceTASK_nop(void)

{
  return;
}

// ===== 08019106 vTaskDelay

/* FreeRTOS tasks.c */

void vTaskDelay(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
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

// ===== 08019124 vPortYield

/* portYIELD(): set PENDSVSET in ICSR */

void vPortYield(void)

{
  *DAT_0801950c = 0x10000000;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}

// ===== 08019138 vTaskStartScheduler

/* FreeRTOS */

void vTaskStartScheduler(void)

{
  int iVar1;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c [2];
  
  local_c[0] = 0;
  local_10 = 0;
  vApplicationGetIdleTaskMemory(local_c,&local_10,&local_14);
  iVar1 = xTaskCreateStatic(0x8019419,&LAB_08019510,local_14,0,0,local_10,local_c[0]);
  if (iVar1 != 0) {
    ulPortRaiseBASEPRI();
    iVar1 = DAT_08019504;
    *(undefined4 *)(DAT_08019504 + 0x6c) = 0xffffffff;
    *(undefined4 *)(iVar1 + 0x58) = 1;
    *(undefined4 *)(iVar1 + 0x50) = 0;
    xPortStartScheduler();
  }
  return;
}

// ===== 0801918c ulPortRaiseBASEPRI

/* BASEPRI = configMAX_SYSCALL_INTERRUPT_PRIORITY (0xB0) */

undefined4 ulPortRaiseBASEPRI(void)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0xb0);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return 0xb0;
}

// ===== 08019192 portMEMORY_BARRIER

/* DSB + ISB */

void portMEMORY_BARRIER(void)

{
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}

// ===== 0801919c vTaskSuspendAll

/* FreeRTOS tasks.c */

void vTaskSuspendAll(void)

{
  *(int *)(DAT_08019504 + 0x70) = *(int *)(DAT_08019504 + 0x70) + 1;
  return;
}

// ===== 080191a8 xTaskResumeAll

/* FreeRTOS tasks.c */

undefined4 xTaskResumeAll(void)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  char cVar6;
  
  vPortEnterCritical();
  piVar1 = DAT_08019504;
  DAT_08019504[0x1c] = DAT_08019504[0x1c] + -1;
  uVar4 = 0;
  uVar3 = 0;
  if ((piVar1[0x1c] == 0) && (piVar1[0x13] != 0)) {
    while (*piVar1 != 0) {
      uVar4 = *(uint *)(piVar1[3] + 0xc);
      uxListRemove(uVar4 + 0x18);
      uxListRemove(uVar4 + 4);
      prvAddTaskToReadyList_frag();
      cVar6 = 0xfffffffb < uVar4;
      vListInsertEnd(DAT_08019508 + *(int *)(uVar4 + 0x2c) * 0x14,uVar4 + 4);
      traceTASK_nop(*(undefined4 *)(uVar4 + 0x2c));
      if (cVar6 != '\0') {
        piVar1[0x18] = 1;
      }
    }
    if (uVar4 != 0) {
      prvResetNextTaskUnblockTime();
    }
    iVar5 = piVar1[0x17];
    if (iVar5 != 0) {
      do {
        iVar2 = xTaskIncrementTick();
        if (iVar2 != 0) {
          piVar1[0x18] = 1;
        }
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      piVar1[0x17] = 0;
    }
    if (piVar1[0x18] != 0) {
      uVar3 = 1;
      *DAT_0801950c = 0x10000000;
      portMEMORY_BARRIER();
    }
  }
  vPortExitCritical();
  return uVar3;
}

// ===== 08019232 xTaskGetTickCount

undefined4 xTaskGetTickCount(void)

{
  return *(undefined4 *)(DAT_08019504 + 0x50);
}

// ===== 08019234 xTaskGetTickCount

/* FreeRTOS tasks.c */

undefined4 xTaskGetTickCount(void)

{
  return *(undefined4 *)(DAT_08019504 + 0x50);
}

// ===== 0801923c xTaskIncrementTick

/* FreeRTOS tasks.c */

undefined8 xTaskIncrementTick(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 in_r3;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  char cVar8;
  
  iVar1 = DAT_08019504;
  uVar5 = 0;
  if (*(int *)(DAT_08019504 + 0x70) == 0) {
    uVar7 = *(int *)(DAT_08019504 + 0x50) + 1;
    *(uint *)(DAT_08019504 + 0x50) = uVar7;
    if (uVar7 == 0) {
      uVar3 = *(undefined4 *)(iVar1 + 0x2c);
      *(undefined4 *)(iVar1 + 0x2c) = *(undefined4 *)(iVar1 + 0x30);
      *(undefined4 *)(iVar1 + 0x30) = uVar3;
      *(int *)(iVar1 + 100) = *(int *)(iVar1 + 100) + 1;
      prvResetNextTaskUnblockTime();
    }
    iVar2 = DAT_08019508;
    if (*(uint *)(iVar1 + 0x6c) <= uVar7) {
      while (**(int **)(iVar1 + 0x2c) != 0) {
        uVar6 = *(uint *)(*(int *)(*(int *)(iVar1 + 0x2c) + 0xc) + 0xc);
        uVar4 = *(uint *)(uVar6 + 4);
        if (uVar7 < uVar4) goto LAB_080192bc;
        uxListRemove(uVar6 + 4);
        if (*(int *)(uVar6 + 0x28) != 0) {
          uxListRemove(uVar6 + 0x18);
        }
        prvAddTaskToReadyList_frag();
        cVar8 = 0xfffffffb < uVar6;
        vListInsertEnd(*(int *)(uVar6 + 0x2c) * 0x14 + iVar2,uVar6 + 4);
        traceTASK_nop(*(undefined4 *)(uVar6 + 0x2c));
        if (cVar8 != '\0') {
          uVar5 = 1;
        }
      }
      uVar4 = 0xffffffff;
LAB_080192bc:
      *(uint *)(iVar1 + 0x6c) = uVar4;
    }
    if (1 < *(uint *)(iVar2 + *(int *)(*(int *)(iVar1 + 0x28) + 0x2c) * 0x14)) {
      uVar5 = 1;
    }
    if (*(int *)(iVar1 + 0x5c) != 0) goto LAB_080192de;
  }
  else {
    *(int *)(DAT_08019504 + 0x5c) = *(int *)(DAT_08019504 + 0x5c) + 1;
  }
  Buzzer_Tick();
LAB_080192de:
  if (*(int *)(iVar1 + 0x60) != 0) {
    uVar5 = 1;
  }
  return CONCAT44(in_r3,uVar5);
}

// ===== 080192ea prvAddTaskToReadyList_frag

void prvAddTaskToReadyList_frag(void)

{
  int unaff_r5;
  int unaff_r6;
  
  *(uint *)(unaff_r5 + 0x54) = *(uint *)(unaff_r5 + 0x54) | 1 << (*(uint *)(unaff_r6 + 0x2c) & 0xff)
  ;
  return;
}

// ===== 080192f8 vTaskSwitchContext

/* FreeRTOS tasks.c (port-optimised task selection, CLZ) */

void vTaskSwitchContext(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_08019504;
  if (*(int *)(DAT_08019504 + 0x70) != 0) {
    *(undefined4 *)(DAT_08019504 + 0x60) = 1;
    return;
  }
  *(undefined4 *)(DAT_08019504 + 0x60) = 0;
  iVar2 = DAT_08019508 + LZCOUNT(*(undefined4 *)(iVar1 + 0x54)) * -0x14;
  iVar3 = *(int *)(*(int *)(iVar2 + 0x270) + 4);
  *(int *)(iVar2 + 0x270) = iVar3;
  if (iVar3 == iVar2 + 0x274) {
    *(undefined4 *)(iVar2 + 0x270) = *(undefined4 *)(iVar3 + 4);
  }
  *(undefined4 *)(iVar1 + 0x28) = *(undefined4 *)(*(int *)(iVar2 + 0x270) + 0xc);
  return;
}

// ===== 0801933a vTaskPlaceOnEventList

/* FreeRTOS tasks.c */

void vTaskPlaceOnEventList(undefined4 param_1,undefined4 param_2)

{
  vListInsert(param_1,*(int *)(DAT_08019504 + 0x28) + 0x18);
  prvAddCurrentTaskToDelayedList(param_2,1);
  return;
}

// ===== 08019356 xTaskRemoveFromEventList

/* FreeRTOS tasks.c */

undefined8
xTaskRemoveFromEventList(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char in_CY;
  undefined8 uVar4;
  
  iVar1 = DAT_08019504;
  iVar3 = *(int *)(*(int *)(param_1 + 0xc) + 0xc);
  uxListRemove(iVar3 + 0x18);
  if (*(int *)(iVar1 + 0x70) == 0) {
    uxListRemove_frag();
    uVar4 = prvAddTaskToReadyList_frag2();
    iVar3 = (int)((ulonglong)uVar4 >> 0x20);
    iVar2 = (int)uVar4;
  }
  else {
    iVar3 = iVar3 + 0x18;
    iVar2 = iVar1;
  }
  vListInsertEnd(iVar2,iVar3);
  tasks_frag_priorities2();
  if (in_CY == '\0') {
    *(undefined4 *)(iVar1 + 0x60) = 1;
  }
  return CONCAT44(param_4,(uint)(in_CY == '\0'));
}

// ===== 0801938e tasks_frag_priorities2

undefined8 tasks_frag_priorities2(void)

{
  int unaff_r4;
  int unaff_r5;
  
  return CONCAT44(*(undefined4 *)(unaff_r4 + 0x2c),*(undefined4 *)(*(int *)(unaff_r5 + 0x28) + 0x2c)
                 );
}

// ===== 08019398 prvAddTaskToReadyList_frag2

undefined8 prvAddTaskToReadyList_frag2(void)

{
  int unaff_r4;
  int unaff_r5;
  
  *(uint *)(unaff_r5 + 0x54) = *(uint *)(unaff_r5 + 0x54) | 1 << (*(uint *)(unaff_r4 + 0x2c) & 0xff)
  ;
  return CONCAT44(unaff_r4 + 4,DAT_08019508 + *(int *)(unaff_r4 + 0x2c) * 0x14);
}

// ===== 080193b4 uxListRemove_frag

void uxListRemove_frag(void)

{
  int unaff_r4;
  
  uxListRemove(unaff_r4 + 4);
  return;
}

// ===== 080193ba vTaskInternalSetTimeOutState

/* FreeRTOS tasks.c */

void vTaskInternalSetTimeOutState(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = DAT_08019504;
  *param_1 = *(undefined4 *)(DAT_08019504 + 100);
  param_1[1] = *(undefined4 *)(iVar1 + 0x50);
  return;
}

// ===== 080193c8 xTaskCheckForTimeOut

/* FreeRTOS tasks.c */

undefined4 xTaskCheckForTimeOut(int *param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  
  vPortEnterCritical();
  uVar1 = *(uint *)(DAT_08019504 + 0x50);
  uVar2 = *param_2;
  if (uVar2 != 0xffffffff) {
    uVar3 = param_1[1];
    if (((*(int *)(DAT_08019504 + 100) != *param_1) && (uVar3 <= uVar1)) || (uVar2 <= uVar1 - uVar3)
       ) {
      uVar4 = 1;
      goto LAB_08019406;
    }
    *param_2 = uVar3 + (uVar2 - uVar1);
    vTaskInternalSetTimeOutState(param_1);
  }
  uVar4 = 0;
LAB_08019406:
  vPortExitCritical();
  return uVar4;
}

// ===== 0801940e vTaskMissedYield

/* FreeRTOS tasks.c */

void vTaskMissedYield(void)

{
  *(undefined4 *)(DAT_08019504 + 0x60) = 1;
  return;
}

// ===== 08019418 prvIdleTask

/* FreeRTOS tasks.c */

void prvIdleTask(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  puVar2 = DAT_08019508;
  iVar1 = DAT_08019504;
  do {
    do {
      while (*(int *)(iVar1 + 0x34) == 0) {
        portYIELD_WITHIN_API_frag(*puVar2);
        GUI_X_IncTick();
      }
      vTaskSuspendAll();
      iVar3 = *(int *)(iVar1 + 0x14);
      xTaskResumeAll();
    } while ((int)-(uint)(iVar3 == 0) < 0);
    vPortEnterCritical();
    uxListRemove(*(int *)(*(int *)(iVar1 + 0x20) + 0xc) + 4);
    *(int *)(iVar1 + 0x4c) = *(int *)(iVar1 + 0x4c) + -1;
    *(int *)(iVar1 + 0x34) = *(int *)(iVar1 + 0x34) + -1;
    vPortExitCritical();
  } while( true );
}

// ===== 08019468 portYIELD_WITHIN_API_frag

void portYIELD_WITHIN_API_frag(void)

{
  char in_CY;
  
  if (in_CY != '\0') {
    *DAT_0801950c = 0x10000000;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  return;
}

// ===== 0801947e prvResetNextTaskUnblockTime

/* FreeRTOS tasks.c */

void prvResetNextTaskUnblockTime(void)

{
  undefined4 uVar1;
  
  if (**(int **)(DAT_08019504 + 0x2c) == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = *(undefined4 *)(*(int *)(*(int *)(*(int *)(DAT_08019504 + 0x2c) + 0xc) + 0xc) + 4);
  }
  *(undefined4 *)(DAT_08019504 + 0x6c) = uVar1;
  return;
}

// ===== 08019498 prvAddCurrentTaskToDelayedList

/* FreeRTOS tasks.c */

undefined4
prvAddCurrentTaskToDelayedList(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  
  iVar1 = DAT_08019504;
  uVar4 = *(uint *)(DAT_08019504 + 0x50);
  iVar2 = uxListRemove(*(int *)(DAT_08019504 + 0x28) + 4);
  if (iVar2 == 0) {
    *(uint *)(iVar1 + 0x54) =
         *(uint *)(iVar1 + 0x54) & ~(1 << (*(uint *)(*(int *)(iVar1 + 0x28) + 0x2c) & 0xff));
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

