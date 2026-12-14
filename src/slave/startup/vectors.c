/*
 * Slave vector table (NXSLAVEP 1.2.0.7), reconstructed from 0x00003800.
 * Target: HDSC HC32F030 (Cortex-M0+). IRQ names follow the HC32F030
 * interrupt list; handlers dispatch to the HDSC DDL callbacks.
 */
#include <stdint.h>

typedef void (*vector_t)(void);

void ADC_IRQHandler(void);
void CLKTRIM_IRQHandler(void);
void DMAC_IRQHandler(void);
void FLASH_RAM_IRQHandler(void);
void HardFault_Handler(void);
void I2C0_IRQHandler(void);
void I2C1_IRQHandler(void);
void LPTIM_IRQHandler(void);
void LPUART_IRQHandler(void);
void LVD_IRQHandler(void);
void NMI_Handler(void);
void PCA_IRQHandler(void);
void PORTA_IRQHandler(void);
void PORTB_IRQHandler(void);
void PORTC_IRQHandler(void);
void PORTD_IRQHandler(void);
void PendSV_Handler(void);
void RSV25_IRQHandler(void);
void RSV29_IRQHandler(void);
void RSV9_IRQHandler(void);
void RTC_IRQHandler(void);
void Reset_Handler(void);
void SPI0_IRQHandler(void);
void SPI1_IRQHandler(void);
void SVC_Handler(void);
void SysTick_Handler(void);
void TIM0_IRQHandler(void);
void TIM1_IRQHandler(void);
void TIM2_IRQHandler(void);
void TIM3_IRQHandler(void);
void TIM4_IRQHandler(void);
void TIM5_IRQHandler(void);
void TIM6_IRQHandler(void);
void UART0_IRQHandler(void);
void UART1_IRQHandler(void);
void VC0_IRQHandler(void);
void VC1_IRQHandler(void);
void WDT_IRQHandler(void);

__attribute__((section(".isr_vector"), used))
const vector_t __Vectors[48] = {
    (vector_t)0x200008E0u, /* [0] initial MSP */
    Reset_Handler,                     /* [1] 0x0000B985 */
    NMI_Handler,                       /* [2] 0x000052D3 */
    HardFault_Handler,                 /* [3] 0x0000550B */
    0,                                /* [4] reserved */
    0,                                /* [5] reserved */
    0,                                /* [6] reserved */
    (vector_t)0x0000BA34u, /* [7] reserved slot -> image info table */
    (vector_t)0x0000BA34u, /* [8] reserved slot -> image info table */
    (vector_t)0x0000BA34u, /* [9] reserved slot -> image info table */
    (vector_t)0x0000BA34u, /* [10] reserved slot -> image info table */
    SVC_Handler,                       /* [11] 0x000055B7 */
    0,                                /* [12] reserved */
    0,                                /* [13] reserved */
    PendSV_Handler,                    /* [14] 0x0000793B */
    SysTick_Handler,                   /* [15] 0x00008E75 */
    PORTA_IRQHandler,                  /* [16] 0x00009405 */
    PORTB_IRQHandler,                  /* [17] 0x0000940F */
    PORTC_IRQHandler,                  /* [18] 0x00009419 */
    PORTD_IRQHandler,                  /* [19] 0x00009423 */
    DMAC_IRQHandler,                   /* [20] 0x0000942D */
    TIM3_IRQHandler,                   /* [21] 0x00009491 */
    UART0_IRQHandler,                  /* [22] 0x00009437 */
    UART1_IRQHandler,                  /* [23] 0x00009441 */
    LPUART_IRQHandler,                 /* [24] 0x000095E3 */
    RSV9_IRQHandler,                   /* [25] 0x000095E3 -> LPUART_IRQHandler */
    SPI0_IRQHandler,                   /* [26] 0x0000944B */
    SPI1_IRQHandler,                   /* [27] 0x00009455 */
    I2C0_IRQHandler,                   /* [28] 0x0000945F */
    I2C1_IRQHandler,                   /* [29] 0x00009469 */
    TIM0_IRQHandler,                   /* [30] 0x00009473 */
    TIM1_IRQHandler,                   /* [31] 0x0000947D */
    TIM2_IRQHandler,                   /* [32] 0x00009487 */
    LPTIM_IRQHandler,                  /* [33] 0x000095E3 -> LPUART_IRQHandler */
    TIM4_IRQHandler,                   /* [34] 0x0000949B */
    TIM5_IRQHandler,                   /* [35] 0x000094A5 */
    TIM6_IRQHandler,                   /* [36] 0x000094AF */
    PCA_IRQHandler,                    /* [37] 0x000094B9 */
    WDT_IRQHandler,                    /* [38] 0x000094C3 */
    RTC_IRQHandler,                    /* [39] 0x000095E3 -> LPUART_IRQHandler */
    ADC_IRQHandler,                    /* [40] 0x000094CD */
    RSV25_IRQHandler,                  /* [41] 0x000095E3 -> LPUART_IRQHandler */
    VC0_IRQHandler,                    /* [42] 0x000094D7 */
    VC1_IRQHandler,                    /* [43] 0x000094E1 */
    LVD_IRQHandler,                    /* [44] 0x000094EB */
    RSV29_IRQHandler,                  /* [45] 0x000095E3 -> LPUART_IRQHandler */
    FLASH_RAM_IRQHandler,              /* [46] 0x000094F5 */
    CLKTRIM_IRQHandler,                /* [47] 0x000094FF */
};
