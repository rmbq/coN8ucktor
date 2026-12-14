/*
 * FreeRTOSConfig.h - values recovered from the host binary.
 *
 * Kernel: FreeRTOS V10.x, ARM_CM3 port, static allocation only
 * (xTaskCreateStatic, xQueueGenericCreateStatic, vApplicationGetIdleTaskMemory).
 * Evidence is noted per item; unlisted options are FreeRTOS defaults.
 */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#define configUSE_PREEMPTION                    1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1   /* vTaskSwitchContext uses CLZ */
#define configMAX_PRIORITIES                    10  /* prvInitialiseNewTask clamps to 9;
                                                       10 ready lists of 0x14 bytes */
#define configMAX_TASK_NAME_LEN                 16  /* name copy loop < 0x10 */
#define configSUPPORT_STATIC_ALLOCATION         1
#define configSUPPORT_DYNAMIC_ALLOCATION        0
#define configUSE_16_BIT_TICKS                  0
#define configCHECK_FOR_STACK_OVERFLOW          0   /* stack filled with 0xA5 only */
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configUSE_TIMERS                        0   /* no timer task created */

/* Cortex-M interrupt priorities: BASEPRI is set to 0xB0 */
#define configPRIO_BITS                         4
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY 15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 11
#define configKERNEL_INTERRUPT_PRIORITY  (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << 4)      /* 0xF0 */
#define configMAX_SYSCALL_INTERRUPT_PRIORITY (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << 4) /* 0xB0 */

/* xPortStartScheduler sets SHPR3 PendSV and SysTick priority to 0xFF. */

#define vPortSVCHandler     SVC_Handler
#define xPortPendSVHandler  PendSV_Handler
#define xPortSysTickHandler SysTick_Handler

#define INCLUDE_vTaskDelay  1

#endif /* FREERTOS_CONFIG_H */
