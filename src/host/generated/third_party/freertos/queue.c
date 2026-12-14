/*
 * generated/third_party/freertos/queue.c
 *
 * Ghidra 12.2 decompiler output (not original source). Function names were
 * assigned during analysis; FUN_xxxxxxxx are still unidentified. DAT_xxxxxxxx
 * are literal-pool constants in flash; see analysis/host/functions.tsv.
 * Address range: 0x080248a8 .. 0x08024c60
 */
#include "ghidra_types.h"

// ===== 08024924 xQueueGenericReset

/* FreeRTOS queue.c */

undefined8 xQueueGenericReset(int *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  vPortEnterCritical();
  param_1[1] = *param_1 + param_1[0x10] * param_1[0xf];
  param_1[0xe] = 0;
  param_1[2] = *param_1;
  param_1[3] = *param_1 + param_1[0x10] * (param_1[0xf] + -1);
  *(undefined1 *)(param_1 + 0x11) = 0xff;
  *(undefined1 *)((int)param_1 + 0x45) = 0xff;
  if (param_2 == 0) {
    if ((param_1[4] != 0) && (iVar1 = xTaskRemoveFromEventList(param_1 + 4), iVar1 != 0)) {
      *DAT_080249c8 = 0x10000000;
      queue_frag_barrier();
    }
  }
  else {
    vListInitialise(param_1 + 4);
    vListInitialise(param_1 + 9);
  }
  vPortExitCritical();
  return CONCAT44(param_4,1);
}

// ===== 08024994 xQueueGenericCreateStatic

/* FreeRTOS queue.c */

undefined8 xQueueGenericCreateStatic(void)

{
  int in_r3;
  int local_10;
  
  if (in_r3 != 0) {
    prvInitialiseNewQueue();
    local_10 = in_r3;
  }
  return CONCAT44(local_10,in_r3);
}

// ===== 080249a8 prvInitialiseNewQueue

/* FreeRTOS queue.c */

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

// ===== 080249cc xQueueGenericSendFromISR

/* FreeRTOS queue.c */

undefined4
xQueueGenericSendFromISR(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 param_4)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  int extraout_r2;
  undefined4 unaff_r5;
  
  portSET_INTERRUPT_MASK_FROM_ISR(param_1,param_2,param_4);
  if ((*(uint *)(param_1 + 0x38) < *(uint *)(param_1 + 0x3c)) || (extraout_r2 == 2)) {
    cVar1 = *(char *)(param_1 + 0x45);
    prvCopyDataToQueue(param_1);
    if (cVar1 == -1) {
      if ((*(int *)(param_1 + 0x24) != 0) &&
         (iVar3 = queue_frag_RemoveFromEventList(), iVar3 != 0 && param_3 != (undefined4 *)0x0)) {
        *param_3 = 1;
      }
    }
    else {
      *(char *)(param_1 + 0x45) = cVar1 + '\x01';
    }
    uVar4 = 1;
  }
  else {
    uVar4 = 0;
  }
  bVar2 = (bool)isCurrentModePrivileged();
  if (bVar2) {
    setBasePriority(unaff_r5);
  }
  return uVar4;
}

// ===== 08024a24 xQueueReceive

/* FreeRTOS queue.c */

undefined4 xQueueReceive(int param_1,undefined4 param_2,int param_3,int param_4)

{
  bool bVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 auStack_38 [12];
  undefined4 local_2c;
  int local_28;
  
  puVar2 = DAT_08024a44;
  bVar1 = false;
  local_2c = param_2;
  local_28 = param_3;
  while( true ) {
    vPortEnterCritical();
    iVar3 = *(int *)(param_1 + 0x38);
    if (iVar3 != 0) break;
    if (local_28 == 0) {
      vPortExitCritical();
      return 0;
    }
    if (!bVar1) {
      vTaskInternalSetTimeOutState(auStack_38);
      bVar1 = true;
    }
    vPortExitCritical();
    vTaskSuspendAll();
    vPortEnterCritical();
    if (*(char *)(param_1 + 0x44) == -1) {
      *(char *)(param_1 + 0x44) = '\0';
    }
    if (*(char *)(param_1 + 0x45) == -1) {
      *(undefined1 *)(param_1 + 0x45) = 0;
    }
    vPortExitCritical();
    iVar3 = xTaskCheckForTimeOut(auStack_38,&local_28);
    if (iVar3 == 0) {
      iVar3 = prvIsQueueEmpty();
      if (iVar3 == 0) {
        prvUnlockQueue(param_1);
        xTaskResumeAll();
      }
      else {
        vTaskPlaceOnEventList(param_1 + 0x24,local_28);
        prvUnlockQueue(param_1);
        iVar3 = xTaskResumeAll();
        if (iVar3 == 0) {
          *puVar2 = 0x10000000;
          queue_frag_barrier();
        }
      }
    }
    else {
      prvUnlockQueue(param_1);
      xTaskResumeAll();
      iVar3 = prvIsQueueEmpty(param_1);
      if (iVar3 != 0) {
        return 0;
      }
    }
  }
  uVar4 = *(undefined4 *)(param_1 + 0xc);
  prvCopyDataFromQueue(param_1,local_2c);
  if (param_4 == 0) {
    *(int *)(param_1 + 0x38) = iVar3 + -1;
    if (*(int *)(param_1 + 0x10) == 0) goto LAB_08024a96;
    iVar3 = xTaskRemoveFromEventList(param_1 + 0x10);
  }
  else {
    *(undefined4 *)(param_1 + 0xc) = uVar4;
    if (*(int *)(param_1 + 0x24) == 0) goto LAB_08024a96;
    iVar3 = xTaskRemoveFromEventList(param_1 + 0x24);
  }
  if (iVar3 != 0) {
    *puVar2 = 0x10000000;
    queue_frag_barrier();
  }
LAB_08024a96:
  vPortExitCritical();
  return 1;
}

// ===== 08024b30 portSET_INTERRUPT_MASK_FROM_ISR

undefined4 portSET_INTERRUPT_MASK_FROM_ISR(void)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    getBasePriority();
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setBasePriority(0xb0);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return 0xb0;
}

// ===== 08024b3a queue_frag_barrier

void queue_frag_barrier(void)

{
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}

// ===== 08024b44 queue_frag_RemoveFromEventList

void queue_frag_RemoveFromEventList(void)

{
  xTaskRemoveFromEventList();
  return;
}

// ===== 08024b4a prvCopyDataToQueue

/* FreeRTOS queue.c */

undefined4 prvCopyDataToQueue(uint *param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = param_1[0xe];
  if (param_1[0x10] != 0) {
    if (param_3 == 0) {
      memcpy(param_1[2]);
      uVar1 = param_1[2];
      param_1[2] = uVar1 + param_1[0x10];
      if (param_1[1] <= uVar1 + param_1[0x10]) {
        param_1[2] = *param_1;
      }
    }
    else {
      memcpy(param_1[3]);
      uVar1 = param_1[3] + -param_1[0x10];
      param_1[3] = uVar1;
      if (uVar1 < *param_1) {
        param_1[3] = -param_1[0x10] + param_1[1];
      }
      if ((param_3 == 2) && (uVar2 != 0)) {
        uVar2 = uVar2 - 1;
      }
    }
  }
  param_1[0xe] = uVar2 + 1;
  return 0;
}

// ===== 08024b9e prvCopyDataFromQueue

/* FreeRTOS queue.c */

void prvCopyDataFromQueue(undefined4 *param_1,undefined4 param_2)

{
  uint uVar1;
  
  if (param_1[0x10] == 0) {
    return;
  }
  uVar1 = param_1[3] + param_1[0x10];
  param_1[3] = uVar1;
  if ((uint)param_1[1] <= uVar1) {
    param_1[3] = *param_1;
  }
  memcpy(param_2,param_1[3]);
  return;
}

// ===== 08024bc4 prvUnlockQueue

/* FreeRTOS queue.c */

void prvUnlockQueue(void)

{
  int iVar1;
  undefined4 in_r3;
  int unaff_r4;
  int iVar2;
  
  taskENTER_CRITICAL_frag();
  iVar2 = (int)*(char *)(unaff_r4 + 0x45);
  while ((0 < (char)iVar2 && (*(int *)(unaff_r4 + 0x24) != 0))) {
    iVar1 = xTaskRemoveFromEventList(unaff_r4 + 0x24);
    if (iVar1 != 0) {
      vTaskMissedYield();
    }
    iVar2 = (char)iVar2 + -1;
  }
  *(undefined1 *)(unaff_r4 + 0x45) = 0xff;
  vPortExitCritical();
  vPortEnterCritical();
  iVar2 = (int)*(char *)(unaff_r4 + 0x44);
  while ((0 < (char)iVar2 && (*(int *)(unaff_r4 + 0x10) != 0))) {
    iVar1 = queue_frag_RemoveFromEventList();
    if (iVar1 != 0) {
      vTaskMissedYield();
    }
    iVar2 = (char)iVar2 + -1;
  }
  *(char *)(unaff_r4 + 0x44) = -1;
  vPortExitCritical(in_r3);
  return;
}

// ===== 08024c2a taskENTER_CRITICAL_frag

void taskENTER_CRITICAL_frag(void)

{
  vPortEnterCritical();
  return;
}

// ===== 08024c30 prvIsQueueEmpty

/* FreeRTOS queue.c */

uint prvIsQueueEmpty(void)

{
  int iVar1;
  int unaff_r4;
  
  taskENTER_CRITICAL_frag();
  iVar1 = *(int *)(unaff_r4 + 0x38);
  vPortExitCritical();
  return -(uint)(iVar1 == 0) >> 0x1f;
}

// ===== 08024c44 queue_frag_memcpy_thunk

undefined4 queue_frag_memcpy_thunk(undefined4 param_1)

{
  memcpy();
  return param_1;
}

// ===== 08024c48 queue_frag_memcpy

undefined4 queue_frag_memcpy(undefined4 param_1)

{
  memcpy();
  return param_1;
}

