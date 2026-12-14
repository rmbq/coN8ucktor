/*
 * Host vector table (NXHOST application), reconstructed from 0x08004000.
 * Target: STM32F10x high-density peripheral set (StdPeriph V3.5.0), Cortex-M3;
 * clock setup suggests a GD32F10x/F30x-class part (see README).
 * "-> name" shows the Ghidra name of the handler body when it differs:
 * SysTick/PendSV/SVC are the FreeRTOS port handlers. IRQs without a body
 * are separate Keil startup stubs (B .).
 */
#include <stdint.h>

typedef void (*vector_t)(void);

void ADC1_2_IRQHandler(void);
void ADC3_IRQHandler(void);
void BusFault_Handler(void);
void CAN1_RX1_IRQHandler(void);
void CAN1_SCE_IRQHandler(void);
void DMA1_Channel1_IRQHandler(void);
void DMA1_Channel2_IRQHandler(void);
void DMA1_Channel3_IRQHandler(void);
void DMA1_Channel4_IRQHandler(void);
void DMA1_Channel5_IRQHandler(void);
void DMA1_Channel6_IRQHandler(void);
void DMA1_Channel7_IRQHandler(void);
void DMA2_Channel1_IRQHandler(void);
void DMA2_Channel2_IRQHandler(void);
void DMA2_Channel3_IRQHandler(void);
void DMA2_Channel4_5_IRQHandler(void);
void DebugMon_Handler(void);
void EXTI0_IRQHandler(void);
void EXTI15_10_IRQHandler(void);
void EXTI1_IRQHandler(void);
void EXTI2_IRQHandler(void);
void EXTI3_IRQHandler(void);
void EXTI4_IRQHandler(void);
void EXTI9_5_IRQHandler(void);
void FLASH_IRQHandler(void);
void FSMC_IRQHandler(void);
void HardFault_Handler(void);
void I2C1_ER_IRQHandler(void);
void I2C1_EV_IRQHandler(void);
void I2C2_ER_IRQHandler(void);
void I2C2_EV_IRQHandler(void);
void MemManage_Handler(void);
void NMI_Handler(void);
void PVD_IRQHandler(void);
void PendSV_Handler(void);
void RCC_IRQHandler(void);
void RTCAlarm_IRQHandler(void);
void RTC_IRQHandler(void);
void Reset_Handler(void);
void SDIO_IRQHandler(void);
void SPI1_IRQHandler(void);
void SPI2_IRQHandler(void);
void SPI3_IRQHandler(void);
void SVC_Handler(void);
void SysTick_Handler(void);
void TAMPER_IRQHandler(void);
void TIM1_BRK_IRQHandler(void);
void TIM1_CC_IRQHandler(void);
void TIM1_TRG_COM_IRQHandler(void);
void TIM1_UP_IRQHandler(void);
void TIM2_IRQHandler(void);
void TIM3_IRQHandler(void);
void TIM4_IRQHandler(void);
void TIM5_IRQHandler(void);
void TIM6_IRQHandler(void);
void TIM7_IRQHandler(void);
void TIM8_BRK_IRQHandler(void);
void TIM8_CC_IRQHandler(void);
void TIM8_TRG_COM_IRQHandler(void);
void TIM8_UP_IRQHandler(void);
void UART4_IRQHandler(void);
void UART5_IRQHandler(void);
void USART1_IRQHandler(void);
void USART2_IRQHandler(void);
void USART3_IRQHandler(void);
void USBWakeUp_IRQHandler(void);
void USB_HP_CAN1_TX_IRQHandler(void);
void USB_LP_CAN1_RX0_IRQHandler(void);
void UsageFault_Handler(void);
void WWDG_IRQHandler(void);

__attribute__((section(".isr_vector"), used))
const vector_t __Vectors[76] = {
    (vector_t)0x20001840u, /* [0] initial MSP */
    Reset_Handler,                    /* [1] 0x08030131 */
    NMI_Handler,                      /* [2] 0x0802FFA1 */
    HardFault_Handler,                /* [3] 0x0802FFA3 */
    MemManage_Handler,                /* [4] 0x0802FFA5 */
    BusFault_Handler,                 /* [5] 0x0802FFA7 */
    UsageFault_Handler,               /* [6] 0x0802FFA9 */
    (vector_t)0x0802FF84u, /* [7] reserved slot -> NXHOST info table */
    (vector_t)0x0802FF84u, /* [8] reserved slot -> NXHOST info table */
    (vector_t)0x0802FF84u, /* [9] reserved slot -> NXHOST info table */
    (vector_t)0x0802FF84u, /* [10] reserved slot -> NXHOST info table */
    SVC_Handler,                      /* [11] 0x0801ECAF -> vPortSVCHandler */
    DebugMon_Handler,                 /* [12] 0x0802FFAB */
    0,                              /* [13] reserved */
    PendSV_Handler,                   /* [14] 0x0801EC69 -> xPortPendSVHandler */
    SysTick_Handler,                  /* [15] 0x08019A01 -> xPortSysTickHandler */
    WWDG_IRQHandler,                  /* [16] 0x0802E471 */
    PVD_IRQHandler,                   /* [17] 0x0802E475 */
    TAMPER_IRQHandler,                /* [18] 0x0802E479 */
    RTC_IRQHandler,                   /* [19] 0x0802E47D */
    FLASH_IRQHandler,                 /* [20] 0x0802E481 */
    RCC_IRQHandler,                   /* [21] 0x0802E485 */
    EXTI0_IRQHandler,                 /* [22] 0x0802E489 */
    EXTI1_IRQHandler,                 /* [23] 0x0802E48D */
    EXTI2_IRQHandler,                 /* [24] 0x0802E491 */
    EXTI3_IRQHandler,                 /* [25] 0x0802E495 */
    EXTI4_IRQHandler,                 /* [26] 0x0802E499 */
    DMA1_Channel1_IRQHandler,         /* [27] 0x08023507 */
    DMA1_Channel2_IRQHandler,         /* [28] 0x0802E49D */
    DMA1_Channel3_IRQHandler,         /* [29] 0x0802E4A1 */
    DMA1_Channel4_IRQHandler,         /* [30] 0x0802E4A5 */
    DMA1_Channel5_IRQHandler,         /* [31] 0x0802E4A9 */
    DMA1_Channel6_IRQHandler,         /* [32] 0x0802E4AD */
    DMA1_Channel7_IRQHandler,         /* [33] 0x0802E4B1 */
    ADC1_2_IRQHandler,                /* [34] 0x0802E4B5 */
    USB_HP_CAN1_TX_IRQHandler,        /* [35] 0x0802E4B9 */
    USB_LP_CAN1_RX0_IRQHandler,       /* [36] 0x0802FFAD */
    CAN1_RX1_IRQHandler,              /* [37] 0x0802E4BD */
    CAN1_SCE_IRQHandler,              /* [38] 0x0802E4C1 */
    EXTI9_5_IRQHandler,               /* [39] 0x0802FFB1 */
    TIM1_BRK_IRQHandler,              /* [40] 0x0802E4C5 */
    TIM1_UP_IRQHandler,               /* [41] 0x0802E4C9 */
    TIM1_TRG_COM_IRQHandler,          /* [42] 0x0802E4CD */
    TIM1_CC_IRQHandler,               /* [43] 0x0802E4D1 */
    TIM2_IRQHandler,                  /* [44] 0x0802E4D5 */
    TIM3_IRQHandler,                  /* [45] 0x0802E4D9 */
    TIM4_IRQHandler,                  /* [46] 0x0802E4DD */
    I2C1_EV_IRQHandler,               /* [47] 0x0802E4E1 */
    I2C1_ER_IRQHandler,               /* [48] 0x0802E4E5 */
    I2C2_EV_IRQHandler,               /* [49] 0x0802E4E9 */
    I2C2_ER_IRQHandler,               /* [50] 0x0802E4ED */
    SPI1_IRQHandler,                  /* [51] 0x0802E4F1 */
    SPI2_IRQHandler,                  /* [52] 0x0802E4F5 */
    USART1_IRQHandler,                /* [53] 0x0802E4F9 */
    USART2_IRQHandler,                /* [54] 0x0802E4FD */
    USART3_IRQHandler,                /* [55] 0x0802E501 */
    EXTI15_10_IRQHandler,             /* [56] 0x0802FFB3 */
    RTCAlarm_IRQHandler,              /* [57] 0x0802E505 */
    USBWakeUp_IRQHandler,             /* [58] 0x0802FFB5 */
    TIM8_BRK_IRQHandler,              /* [59] 0x0802E509 */
    TIM8_UP_IRQHandler,               /* [60] 0x0802E50D */
    TIM8_TRG_COM_IRQHandler,          /* [61] 0x0802E511 */
    TIM8_CC_IRQHandler,               /* [62] 0x0802E515 */
    ADC3_IRQHandler,                  /* [63] 0x0802E519 */
    FSMC_IRQHandler,                  /* [64] 0x0802E51D */
    SDIO_IRQHandler,                  /* [65] 0x0802E521 */
    TIM5_IRQHandler,                  /* [66] 0x0802E525 */
    SPI3_IRQHandler,                  /* [67] 0x0802E529 */
    UART4_IRQHandler,                 /* [68] 0x0802E52D */
    UART5_IRQHandler,                 /* [69] 0x0802E531 */
    TIM6_IRQHandler,                  /* [70] 0x0802E535 */
    TIM7_IRQHandler,                  /* [71] 0x0802E539 */
    DMA2_Channel1_IRQHandler,         /* [72] 0x0802E53D */
    DMA2_Channel2_IRQHandler,         /* [73] 0x0802E541 */
    DMA2_Channel3_IRQHandler,         /* [74] 0x0802E545 */
    DMA2_Channel4_5_IRQHandler,       /* [75] 0x0802E549 */
};
