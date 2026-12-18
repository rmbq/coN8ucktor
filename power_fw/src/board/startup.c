/*
 * startup.c - vector table and Reset_Handler of the power board application.
 *
 * The application is linked at 0x3800 behind the vendor bootloader, which
 * jumps to the reset vector found at 0x3804. The very first thing the reset
 * handler does is to point VTOR at the application's vector table: the
 * HC32F030 bootloader does not do it, and the stock application does it itself
 * (Reset_Handler 0xB984, docs/power_board_bootloader.md section 3).
 *
 * Vector order: 16 Cortex-M0+ system slots followed by 32 IRQs in the order of
 * the HDSC pack (Device/Source/ARM/startup_hc32f030.s), which is also the order
 * of the stock image (src/slave/startup/vectors.c). Slots 7..10 are reserved
 * on the Cortex-M0+; scripts/vendor_header.py writes the address of the image
 * info table (g_app_info) into them after linking, as the stock image does.
 */
#include <stddef.h>
#include <stdint.h>
#include "hc32f030_regs.h"
#include "board_slave.h"
#include "board.h"

typedef void (*vector_t)(void);

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss;
extern uint32_t __stack_top;

int main(void);
void Reset_Handler(void);
void Default_Handler(void);

/* Every handler defaults to Default_Handler; hal_board.c overrides SysTick,
 * ADC and UART0. */
#define WEAK_HANDLER(name) void name(void) __attribute__((weak, alias("Default_Handler")))

WEAK_HANDLER(NMI_Handler);
WEAK_HANDLER(HardFault_Handler);
WEAK_HANDLER(SVC_Handler);
WEAK_HANDLER(PendSV_Handler);
WEAK_HANDLER(SysTick_Handler);
WEAK_HANDLER(PORTA_IRQHandler);
WEAK_HANDLER(PORTB_IRQHandler);
WEAK_HANDLER(PORTC_IRQHandler);
WEAK_HANDLER(PORTD_IRQHandler);
WEAK_HANDLER(DMAC_IRQHandler);
WEAK_HANDLER(TIM3_IRQHandler);
WEAK_HANDLER(UART0_IRQHandler);
WEAK_HANDLER(UART1_IRQHandler);
WEAK_HANDLER(LPUART0_IRQHandler);
WEAK_HANDLER(LPUART1_IRQHandler);
WEAK_HANDLER(SPI0_IRQHandler);
WEAK_HANDLER(SPI1_IRQHandler);
WEAK_HANDLER(I2C0_IRQHandler);
WEAK_HANDLER(I2C1_IRQHandler);
WEAK_HANDLER(TIM0_IRQHandler);
WEAK_HANDLER(TIM1_IRQHandler);
WEAK_HANDLER(TIM2_IRQHandler);
WEAK_HANDLER(LPTIM_IRQHandler);
WEAK_HANDLER(TIM4_IRQHandler);
WEAK_HANDLER(TIM5_IRQHandler);
WEAK_HANDLER(TIM6_IRQHandler);
WEAK_HANDLER(PCA_IRQHandler);
WEAK_HANDLER(WDT_IRQHandler);
WEAK_HANDLER(RTC_IRQHandler);
WEAK_HANDLER(ADC_IRQHandler);
WEAK_HANDLER(PCNT_IRQHandler);
WEAK_HANDLER(VC0_IRQHandler);
WEAK_HANDLER(VC1_IRQHandler);
WEAK_HANDLER(LVD_IRQHandler);
WEAK_HANDLER(LCD_IRQHandler);
WEAK_HANDLER(EF_RAM_IRQHandler);
WEAK_HANDLER(CLKTRIM_IRQHandler);

__attribute__((section(".isr_vector"), used))
const vector_t g_vectors[48] = {
    (vector_t)&__stack_top,   /* [0]  initial MSP                          */
    Reset_Handler,            /* [1]                                       */
    NMI_Handler,              /* [2]                                       */
    HardFault_Handler,        /* [3]                                       */
    0, 0, 0,                  /* [4..6]  reserved                          */
    0, 0, 0, 0,               /* [7..10] reserved: image info table (script) */
    SVC_Handler,              /* [11]                                      */
    0, 0,                     /* [12..13] reserved                         */
    PendSV_Handler,           /* [14]                                      */
    SysTick_Handler,          /* [15]                                      */
    PORTA_IRQHandler,         /* [16] IRQ 0                                */
    PORTB_IRQHandler,         /* [17]                                      */
    PORTC_IRQHandler,         /* [18]                                      */
    PORTD_IRQHandler,         /* [19]                                      */
    DMAC_IRQHandler,          /* [20]                                      */
    TIM3_IRQHandler,          /* [21]                                      */
    UART0_IRQHandler,         /* [22] IRQ 6                                */
    UART1_IRQHandler,         /* [23]                                      */
    LPUART0_IRQHandler,       /* [24]                                      */
    LPUART1_IRQHandler,       /* [25]                                      */
    SPI0_IRQHandler,          /* [26]                                      */
    SPI1_IRQHandler,          /* [27]                                      */
    I2C0_IRQHandler,          /* [28]                                      */
    I2C1_IRQHandler,          /* [29]                                      */
    TIM0_IRQHandler,          /* [30]                                      */
    TIM1_IRQHandler,          /* [31]                                      */
    TIM2_IRQHandler,          /* [32]                                      */
    LPTIM_IRQHandler,         /* [33]                                      */
    TIM4_IRQHandler,          /* [34]                                      */
    TIM5_IRQHandler,          /* [35]                                      */
    TIM6_IRQHandler,          /* [36]                                      */
    PCA_IRQHandler,           /* [37]                                      */
    WDT_IRQHandler,           /* [38]                                      */
    RTC_IRQHandler,           /* [39]                                      */
    ADC_IRQHandler,           /* [40] IRQ 24                               */
    PCNT_IRQHandler,          /* [41]                                      */
    VC0_IRQHandler,           /* [42]                                      */
    VC1_IRQHandler,           /* [43]                                      */
    LVD_IRQHandler,           /* [44]                                      */
    LCD_IRQHandler,           /* [45]                                      */
    EF_RAM_IRQHandler,        /* [46]                                      */
    CLKTRIM_IRQHandler,       /* [47]                                      */
};

/* Second stage, called from Reset_Handler with VTOR already set: copy the
 * initialised data from flash, clear .bss, run main. */
void board_start_c(void) __attribute__((noreturn, used));
void board_start_c(void)
{
    const uint32_t *src = &_sidata;
    uint32_t *dst;

    for (dst = &_sdata; dst < &_edata; )
        *dst++ = *src++;
    for (dst = &_sbss; dst < &_ebss; )
        *dst++ = 0;

    (void)main();
    for (;;) {
    }
}

/* The first instructions write VTOR (naked: nothing, not even a stack frame,
 * runs before it). MSP was loaded from vector 0 by the bootloader's jump or by
 * the core at reset. */
__attribute__((naked, noreturn))
void Reset_Handler(void)
{
    __asm volatile (
        "ldr  r0, =%0        \n"
        "ldr  r1, =%1        \n"
        "str  r1, [r0]       \n"
        "ldr  r0, =board_start_c \n"
        "bx   r0             \n"
        :
        : "i"(HC32_SCB_VTOR_ADDR), "i"(HC32_APP_BASE)
        : "r0", "r1");
}

/* Direct compare write for the fault path: no calls, no tables in RAM, only
 * constants and the flash tables of board_slave.h. Same registers as
 * pwm_write() in hal_board.c: BT TIM0..2 at 0x40000C00 + 0x100 * n (CCR0A /
 * CCR0B), TIM3 CCR0A..CCR1B, ADT TIM4..6 at 0x40003000 + 0x400 * n (GCMAR /
 * GCMBR). */
static inline __attribute__((always_inline))
void fault_pwm_write(const sbrd_pwm_t *m, uint32_t v)
{
    if (m->group == SBRD_TIM_BT) {
        M0P_TIM0_MODE23_TypeDef *t =
            (M0P_TIM0_MODE23_TypeDef *)(0x40000C00u + 0x100u * m->unit);
        if (m->ch == 0) t->CCR0A = v; else t->CCR0B = v;
    } else if (m->group == SBRD_TIM_TIM3) {
        (&M0P_TIM3_MODE23->CCR0A)[m->ch] = v;
    } else {
        M0P_TIM4_TypeDef *t = (M0P_TIM4_TypeDef *)(0x40003000u + 0x400u * m->unit);
        if (m->ch == 0) t->GCMAR = v; else t->GCMBR = v;
    }
}

/* Second stage of the fault path, entered with a valid stack: every charge
 * compare to the PWM period (BOARD_CHARGE_OFF_HW) and every discharge compare to 0 (direct register writes,
 * nothing that could fault again), then wait for the watchdog to reset the
 * chip. */
void fault_stages_off(void) __attribute__((noreturn, used));
void fault_stages_off(void)
{
    unsigned s;

    for (s = 0; s < SBRD_SLOTS; s++) {
        fault_pwm_write(&SBRD_CHARGE_PWM[s], BOARD_CHARGE_OFF_HW);
        fault_pwm_write(&SBRD_DISCHARGE_PWM[s], BOARD_DISCHARGE_OFF_HW);
    }
    for (;;) {
    }
}

/* Unexpected interrupt or fault. Naked: no stack access before main power is
 * off. First PD1 high (active low power, PDOUT bit 1) with registers only, then
 * MSP is reloaded from word 0 of the vector table (a fault caused by a bad SP
 * cannot fault again), then the stage outputs are put in the off state. Needs
 * no initialisation. */
__attribute__((naked))
void Default_Handler(void)
{
    __asm volatile (
        ".syntax unified         \n"
        "ldr  r0, =%0            \n"
        "ldr  r1, [r0]           \n"
        "movs r2, #2             \n"
        "orrs r1, r2             \n"
        "str  r1, [r0]           \n"
        "ldr  r0, =%1            \n"
        "ldr  r0, [r0]           \n"
        "msr  msp, r0            \n"
        "ldr  r0, =fault_stages_off \n"
        "bx   r0                 \n"
        :
        : "i"(0x40020C00u + offsetof(M0P_GPIO_TypeDef, PDOUT)), "i"(HC32_APP_BASE)
        : "r0", "r1", "r2");
}
