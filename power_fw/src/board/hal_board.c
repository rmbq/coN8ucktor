/*
 * hal_board.c - the power board (HC32F030J8TA) implementation of src/app/hal.h.
 *
 * Register level, no driver library. Register names, addresses and bit
 * positions come from the HDSC device pack header (HC32F030J8TA.h, via
 * hc32f030_regs.h). The values written and their order come from the vendor
 * firmware NXSLAVEP 1.2.0.7; every function names the vendor function (Ghidra
 * name and flash address) it follows. Pins, timers and the slot -> PWM map
 * are in src/bsp/slave/board_slave.h.
 *
 * Interrupt priorities (0 = highest): ADC 1 (fast trips), UART0 2, SysTick 3.
 * Registers that are shared between the main loop and interrupts are changed
 * under a PRIMASK critical section where a read-modify-write would race.
 */
#include <stddef.h>
#include <stdint.h>
#include "hc32f030_regs.h"
#include "board.h"
#include "board_slave.h"
#include "hal.h"

/* ------------------------------------------------------------------------- */
/* helpers                                                                   */
/* ------------------------------------------------------------------------- */

/* Busy wait of about n * 3 core cycles (subs 1 + bne 2). Flash wait states
 * only make it longer, never shorter. */
static inline void spin3(uint32_t n)
{
    __asm volatile (".syntax unified    \n"
                    "1: subs %0, %0, #1 \n"
                    "   bne  1b         \n" : "+l"(n) : : "cc");
}
#define SPIN_US(us)  spin3((us) * (SBRD_SYSCLK_HZ / 1000000u) / 3u)

static inline uint32_t irq_save(void)
{
    uint32_t pm = __get_PRIMASK();
    __disable_irq();
    return pm;
}
static inline void irq_restore(uint32_t pm)
{
    __set_PRIMASK(pm);
}

/* ---- GPIO ----------------------------------------------------------------
 * Per-pin function select: 0x40020C00 + port + 4 * pin (Gpio_SetAfMode 0x8DF8).
 * Per-port registers: 0x40020D00 + port + n * 4 (Gpio_Init 0x8D10 and
 * Gpio_WriteOutputIO 0x8DBA). The port codes are the vendor's: 0, 0x40, 0x80,
 * 0xC0. */
enum { G_DIR = 0, G_IN = 1, G_OUT = 2, G_ADS = 3, G_DR = 7, G_PU = 8, G_PD = 9, G_OD = 11 };

_Static_assert(offsetof(M0P_GPIO_TypeDef, PAIN)  - offsetof(M0P_GPIO_TypeDef, PADIR) == 4 * G_IN,  "PAIN");
_Static_assert(offsetof(M0P_GPIO_TypeDef, PAOUT) - offsetof(M0P_GPIO_TypeDef, PADIR) == 4 * G_OUT, "PAOUT");
_Static_assert(offsetof(M0P_GPIO_TypeDef, PAADS) - offsetof(M0P_GPIO_TypeDef, PADIR) == 4 * G_ADS, "PAADS");
_Static_assert(offsetof(M0P_GPIO_TypeDef, PADR)  - offsetof(M0P_GPIO_TypeDef, PADIR) == 4 * G_DR,  "PADR");
_Static_assert(offsetof(M0P_GPIO_TypeDef, PAPU)  - offsetof(M0P_GPIO_TypeDef, PADIR) == 4 * G_PU,  "PAPU");
_Static_assert(offsetof(M0P_GPIO_TypeDef, PAPD)  - offsetof(M0P_GPIO_TypeDef, PADIR) == 4 * G_PD,  "PAPD");
_Static_assert(offsetof(M0P_GPIO_TypeDef, PAOD)  - offsetof(M0P_GPIO_TypeDef, PADIR) == 4 * G_OD,  "PAOD");
_Static_assert(offsetof(M0P_GPIO_TypeDef, PBDIR) - offsetof(M0P_GPIO_TypeDef, PADIR) == 0x40,    "port stride");

static inline volatile uint32_t *port_reg(uint8_t port, unsigned idx)
{
    return (volatile uint32_t *)((uintptr_t)&M0P_GPIO->PADIR + port) + idx;
}

static inline volatile uint32_t *pin_sel(uint8_t port, unsigned pin)
{
    return (volatile uint32_t *)((uintptr_t)&M0P_GPIO->PA00_SEL + port) + pin;
}

/* Gpio_WriteOutputIO 0x8DBA: read-modify-write of the OUT register. Made
 * atomic here because SysTick, the ADC interrupt and the main loop all write
 * pins of the same ports (PD1 shares port D with the LED rows). */
static void gpio_write(uint8_t port, unsigned pin, int level)
{
    volatile uint32_t *out = port_reg(port, G_OUT);
    uint32_t pm = irq_save();
    if (level)
        *out |= (1u << pin);
    else
        *out &= ~(1u << pin);
    irq_restore(pm);
}

enum { PULL_NONE = 0, PULL_UP = 1, PULL_DOWN = 2 };  /* Gpio_Init param_3[2] */

/* Gpio_Init 0x8D10 with the struct {dir, drive, pull, open drain}: pin
 * function 0 (GPIO), direction (1 = input), drive strength (DR), pull-up
 * (PU, struct value 1) or pull-down (PD, struct value 2), open drain (OD). */
static void gpio_init(uint8_t port, unsigned pin, int input, int high_drive, int pull, int open_drain)
{
    uint32_t bit = 1u << pin;
    *pin_sel(port, pin) = 0;
    if (input) *port_reg(port, G_DIR) |= bit; else *port_reg(port, G_DIR) &= ~bit;
    if (high_drive) *port_reg(port, G_DR) |= bit; else *port_reg(port, G_DR) &= ~bit;
    if (pull == PULL_UP)        { *port_reg(port, G_PU) |= bit;  *port_reg(port, G_PD) &= ~bit; }
    else if (pull == PULL_DOWN) { *port_reg(port, G_PU) &= ~bit; *port_reg(port, G_PD) |= bit; }
    else                        { *port_reg(port, G_PU) &= ~bit; *port_reg(port, G_PD) &= ~bit; }
    if (open_drain) *port_reg(port, G_OD) |= bit; else *port_reg(port, G_OD) &= ~bit;
}

/* Pin used by a peripheral (Gpio_Init followed by Gpio_SetAfMode 0x8DF8). The
 * vendor makes the pin a GPIO output for an instant before it selects the AF;
 * here the function is selected first and the direction second, so the pin
 * goes from high impedance straight to the peripheral output. */
static void gpio_af(uint8_t port, unsigned pin, unsigned af, int input)
{
    uint32_t bit = 1u << pin;
    *port_reg(port, G_DR) &= ~bit;
    *port_reg(port, G_PU) &= ~bit;
    *port_reg(port, G_PD) &= ~bit;
    *port_reg(port, G_OD) &= ~bit;
    *pin_sel(port, pin) = af;
    if (input) *port_reg(port, G_DIR) |= bit; else *port_reg(port, G_DIR) &= ~bit;
}

/* ------------------------------------------------------------------------- */
/* clock                                                                     */
/* ------------------------------------------------------------------------- */

static void sysctrl_unlock(void)
{
    /* Sysctrl_ClkSourceEnable 0x885C: key sequence before every write of
     * SYSCTRL0 */
    M0P_SYSCTRL->SYSCTRL2 = HC32_SYSCTRL_KEY1;
    M0P_SYSCTRL->SYSCTRL2 = HC32_SYSCTRL_KEY2;
}

/* SystemClock_Init 0x8EC4: RCH 4 MHz x 12 PLL = 48 MHz, no dividers. */
void board_clock_init(void)
{
    uint32_t v;

    /* Sysctrl_SetPeripheralGate(0x1F, 1): flash clock */
    M0P_SYSCTRL->PERI_CLKEN_f.FLASH = 1;

    /* Flash_SetWaitCycle(1) 0x3C3C: key sequence, then CR.WAIT = 1 (bits 2..3
     * = 0b01). Needed above 24 MHz; done before the clock goes up. */
    M0P_FLASH->BYPASS = (M0P_FLASH->BYPASS & 0xFFFF0000u) | HC32_FLASH_KEY1;
    M0P_FLASH->BYPASS = (M0P_FLASH->BYPASS & 0xFFFF0000u) | HC32_FLASH_KEY2;
    M0P_FLASH->CR = (M0P_FLASH->CR & ~0xCu) | 0x4u;

    /* Sysctrl_GetTrim(0) 0x8B52: RCH_CR[10:0] = factory 4 MHz trim */
    v = *(volatile uint16_t *)HC32_RCH_TRIM_4MHZ_ADDR;
    M0P_SYSCTRL->RCH_CR = (M0P_SYSCTRL->RCH_CR & 0xFFFFF800u) | (v & 0x7FFu);

    /* Sysctrl_SetPLL 0x8BB8 with {FRSEL 0 (4..6 MHz in), FOSC 4, REFSEL 3
     * (RCH), DIVN 12}: PLL_CR bits 13..14 = 0, 2..4 = 4, 0..1 = 3, 5..8 = 12 */
    v = M0P_SYSCTRL->PLL_CR;
    v = (v & ~(3u << 13)) | (0u << 13);
    v = (v & ~(7u << 2))  | (4u << 2);
    v = (v & ~(0xFu << 5)) | (12u << 5);
    v = (v & ~3u)         | 3u;
    M0P_SYSCTRL->PLL_CR = v;

    /* Sysctrl_ClkInit 0x8AE0 for source 4 (PLL): PLL_CR.STARTUP = 7 (bits
     * 15..17), enable the PLL (SYSCTRL0 bit 4) and wait for STABLE (PLL_CR
     * bit 18), switch the system clock (SYSCTRL0 bits 5..7 = 4), HCLK and PCLK
     * dividers 0 (bits 8..10 and 11..12) */
    M0P_SYSCTRL->PLL_CR = (M0P_SYSCTRL->PLL_CR & ~(7u << 15)) | (7u << 15);
    sysctrl_unlock();
    M0P_SYSCTRL->SYSCTRL0 = (M0P_SYSCTRL->SYSCTRL0 & ~(1u << 4)) | (1u << 4);
    while (!(M0P_SYSCTRL->PLL_CR & (1u << 18))) {
    }
    sysctrl_unlock();
    M0P_SYSCTRL->SYSCTRL0 = (M0P_SYSCTRL->SYSCTRL0 & ~(7u << 5)) | (4u << 5);
    sysctrl_unlock();
    M0P_SYSCTRL->SYSCTRL0 = M0P_SYSCTRL->SYSCTRL0 & ~(7u << 8);
    sysctrl_unlock();
    M0P_SYSCTRL->SYSCTRL0 = M0P_SYSCTRL->SYSCTRL0 & ~(3u << 11);
}

/* ------------------------------------------------------------------------- */
/* GPIO start-up                                                             */
/* ------------------------------------------------------------------------- */

/* Main power off and PA6 low, before any stage output is driven. The OUT
 * latches are written before the pins become outputs (the order of Board_GpioInit
 * 0x6F04), so the pins never show the wrong level. */
void board_gpio_safe_init(void)
{
    M0P_SYSCTRL->PERI_CLKEN_f.GPIO = 1;               /* gate 0x1C */

    gpio_write(SBRD_MAIN_PWR_PORT, SBRD_MAIN_PWR_PIN, 1);   /* PD1 high = off */
    gpio_write(SBRD_AUX_PORT, SBRD_AUX_PIN, 0);             /* PA6 low        */
    gpio_init(SBRD_MAIN_PWR_PORT, SBRD_MAIN_PWR_PIN, 0, 0, PULL_NONE, 0);
    gpio_init(SBRD_AUX_PORT, SBRD_AUX_PIN, 0, 0, PULL_NONE, 0);
}

void hal_aux(int on)
{
    gpio_write(SBRD_AUX_PORT, SBRD_AUX_PIN, on ? 1 : 0);
}

/* The mux select pins PC13..15 hold the position of the RS2251: A = bit 0. */
static inline void mux_select(unsigned pos)
{
    volatile uint32_t *out = port_reg(SBRD_MUX_PORT, G_OUT);
    uint32_t pm = irq_save();
    *out = (*out & ~(7u << SBRD_MUX_A_PIN)) | ((pos & 7u) << SBRD_MUX_A_PIN);
    irq_restore(pm);
}

/* Board_GpioInit 0x6F04 (the pins PD1 and PA6 are done by
 * board_gpio_safe_init). */
void board_gpio_init(void)
{
    unsigned i;

    /* Gpio_Init also clears CTRL2 bit 15 (AHB_SEL) */
    M0P_GPIO->CTRL2_f.AHB_SEL = 0;

    /* Output latches first: mux 0, PA7 low, LED rows high (off), LED columns
     * low */
    mux_select(0);
    gpio_write(SBRD_CHAIN_OUT_PORT, SBRD_CHAIN_OUT_PIN, 0);
    for (i = 0; i < 4; i++) {
        gpio_write(SBRD_LED_ROWS[i].port, SBRD_LED_ROWS[i].pin, 1);
        gpio_write(SBRD_LED_COLS[i].port, SBRD_LED_COLS[i].pin, 0);
    }

    /* Push-pull outputs, normal drive: LED columns, PA7, mux select */
    for (i = 0; i < 4; i++)
        gpio_init(SBRD_LED_COLS[i].port, SBRD_LED_COLS[i].pin, 0, 0, PULL_NONE, 0);
    gpio_init(SBRD_CHAIN_OUT_PORT, SBRD_CHAIN_OUT_PIN, 0, 0, PULL_NONE, 0);
    gpio_init(SBRD_MUX_PORT, SBRD_MUX_A_PIN, 0, 0, PULL_NONE, 0);
    gpio_init(SBRD_MUX_PORT, SBRD_MUX_B_PIN, 0, 0, PULL_NONE, 0);
    gpio_init(SBRD_MUX_PORT, SBRD_MUX_C_PIN, 0, 0, PULL_NONE, 0);

    /* LED rows: high drive, open drain (struct {0, 1, 0, 1}) */
    for (i = 0; i < 4; i++)
        gpio_init(SBRD_LED_ROWS[i].port, SBRD_LED_ROWS[i].pin, 0, 1, PULL_NONE, 1);

    /* PA12 chain input: struct {dir 1, drive 1, pull 2, od 1}. Pull value 2
     * clears PU and sets PD (Gpio_Init 0x8D66): a PULL-DOWN. board_slave.h
     * says pull-up; the binary says pull-down. */
    gpio_init(SBRD_CHAIN_IN_PORT, SBRD_CHAIN_IN_PIN, 1, 1, PULL_DOWN, 1);
}

/* ------------------------------------------------------------------------- */
/* watchdog                                                                  */
/* ------------------------------------------------------------------------- */

static inline void wdt_feed(void)
{
    /* Wdt_Feed 0xA308 */
    M0P_WDT->RST = HC32_WDT_FEED1;
    M0P_WDT->RST = HC32_WDT_FEED2;
}

/* Wdt_Setup 0x8F14: clock gate 0xF, Wdt_Init with {WOV 0xB, interrupt off},
 * then the feed sequence, which also starts the counter. WOV = 0xB is the
 * 3.2 s timeout of the HC32 WDT table (from the DDL order, not measured). */
void board_wdt_init(void)
{
    M0P_SYSCTRL->PERI_CLKEN_f.WDT = 1;
    M0P_WDT->CON = (M0P_WDT->CON & ~0xFu) | 0xBu;
    M0P_WDT->CON &= ~(1u << 5);                       /* WINT_EN = 0 */
    wdt_feed();
    wdt_feed();                                       /* vendor: 0xA2FA */
}

/* ------------------------------------------------------------------------- */
/* PWM                                                                       */
/* ------------------------------------------------------------------------- */

#define PWM_PERIOD  BOARD_PWM_PERIOD

_Static_assert(48000000u % BOARD_PWM_HZ == 0u, "BOARD_PWM_HZ must divide 48 MHz");
_Static_assert(HAL_PWM_PERIOD % BOARD_PWM_PERIOD == 0u, "PWM period must divide 4800");
_Static_assert(BOARD_PWM_PERIOD <= 0xFFFFu, "PWM period must fit 16 bits");

/* App compare (0..4800) to timer compare (0..PWM_PERIOD). Each rounds toward
 * "off": the charge compare is inverted, so it rounds up; the discharge
 * compare rounds down. 4800 maps to PWM_PERIOD and 0 to 0 exactly. */
static uint32_t chg_hw(uint32_t v)
{
    return (v + BOARD_PWM_SCALE - 1u) / BOARD_PWM_SCALE;
}

static uint32_t dis_hw(uint32_t v)
{
    return v / BOARD_PWM_SCALE;
}

static M0P_TIM0_MODE23_TypeDef * const BT[3] = {
    M0P_TIM0_MODE23,
    (M0P_TIM0_MODE23_TypeDef *)M0P_TIM1_MODE23,
    (M0P_TIM0_MODE23_TypeDef *)M0P_TIM2_MODE23,
};
static M0P_TIM4_TypeDef * const ADT[3] = {
    M0P_TIM4,
    (M0P_TIM4_TypeDef *)M0P_TIM5,
    (M0P_TIM4_TypeDef *)M0P_TIM6,
};

/* Compare write of one output. Bt_M23_CCR_Set 0x7D48 (CCR0A / CCR0B),
 * Tim3_M23_CCR_Set 0x809A (CCR0A..CCR1B, consecutive), Adt_SetCompareValue
 * 0x87E4 (GCMAR / GCMBR). The 32 bit store is atomic. */
static void pwm_write(const sbrd_pwm_t *m, uint32_t v)
{
    switch (m->group) {
    case SBRD_TIM_BT:
        if (m->ch == 0) BT[m->unit]->CCR0A = v; else BT[m->unit]->CCR0B = v;
        break;
    case SBRD_TIM_TIM3:
        (&M0P_TIM3_MODE23->CCR0A)[m->ch] = v;
        break;
    default:
        if (m->ch == 0) ADT[m->unit]->GCMAR = v; else ADT[m->unit]->GCMBR = v;
        break;
    }
}

static void pwm_all_off(void)
{
    unsigned s;
    for (s = 0; s < HAL_SLOTS; s++) {
        pwm_write(&SBRD_CHARGE_PWM[s], BOARD_CHARGE_OFF_HW);
        pwm_write(&SBRD_DISCHARGE_PWM[s], BOARD_DISCHARGE_OFF_HW);
    }
}

/* PowerHw_PwmInit 0x6010. Differences from the vendor, all for safety:
 *  - the compare values are the OFF values from the first write on (the vendor
 *    writes 2000 first and the off values only after the timers run);
 *  - the timers are started before the pins are switched to the timer outputs,
 *    and the pins wait one PWM period, so that every pin is driven with an
 *    output that has run through a period already.
 * The compare buffers (BUFEA/BUFEB) are enabled after the first, direct write
 * of the compare values, as the vendor does. */
void board_pwm_init(void)
{
    unsigned u, s;

    M0P_SYSCTRL->PERI_CLKEN_f.TIM3 = 1;               /* gate 0xB */
    M0P_SYSCTRL->PERI_CLKEN_f.BASETIM = 1;            /* gate 8   */
    M0P_SYSCTRL->PERI_CLKEN_f.ADVTIM = 1;             /* gate 0xA */

    /* Bt_Mode23_Init 0x79FC / Tim3_Mode23_Init 0x7FA2 with the struct {MODE 2,
     * DIR 0, PRS 0, CT 0, COMP 0, PWM2S 1, ONESHOT 0, URS 0}:
     * M23CR = (2 << 12) | (1 << 3). Then Bt_M23_ARRSet 0x7CBC / Tim3_M23_ARRSet
     * 0x807A: the vendor sets ARR = 48 MHz / 10 kHz = 4800; here ARR =
     * BOARD_PWM_PERIOD (board.h). M23CR.BUFPEN (bit 7) = 1. */
    for (u = 0; u < 3; u++) {
        BT[u]->M23CR = (2u << 12) | (1u << 3);
        BT[u]->ARR = (BT[u]->ARR & 0xFFFF0000u) | PWM_PERIOD;
        BT[u]->M23CR |= (1u << 7);
    }
    M0P_TIM3_MODE23->M23CR = (2u << 12) | (1u << 3);
    M0P_TIM3_MODE23->ARR = (M0P_TIM3_MODE23->ARR & 0xFFFF0000u) | PWM_PERIOD;
    M0P_TIM3_MODE23->M23CR |= (1u << 7);

    /* Adt_Init 0x8718 with {count mode 0, DIR up, CKDIV 0}: GCONR = bit 8.
     * Adt_SetPeriod 0x87C8: PERAR = BOARD_PWM_PERIOD (vendor: 4800). */
    for (u = 0; u < 3; u++) {
        ADT[u]->GCONR = (ADT[u]->GCONR & ~0x7Fu) | (0u << 1) | (0u << 4);
        ADT[u]->GCONR |= (1u << 8);
        ADT[u]->PERAR = PWM_PERIOD;
    }

    /* Compare values: every charge output at the period (off), every discharge 0 (off).
     * The compare buffers are still disabled, so this reaches the compare
     * registers directly. */
    pwm_all_off();

    /* Bt_M23_PortOutput_Cfg 0x7DB4 / Tim3_M23_PortOutput_Cfg 0x812C with
     * {OCM 6, CCP 0, BUFE 1, ...} for A and B: FLTR (offset 0x1C) channel byte
     * = OCMA 6 (bits 0..2), OCMB 6 (bits 4..6); CRCHx = BUFEA (bit 6) | BUFEB
     * (bit 7), CSA/CSB (bits 4, 5) = 0. TIM3 has two channel pairs. */
    for (u = 0; u < 3; u++) {
        BT[u]->FLTR = (BT[u]->FLTR & ~0xFFu) | 0x66u;
        BT[u]->CRCH0 = (BT[u]->CRCH0 & ~0x30u) | 0xC0u;
        BT[u]->RCR = BT[u]->RCR & ~0xFFu;             /* Bt_M23_SetDeadTime 0x7E9C: 0 */
        BT[u]->CNT = (BT[u]->CNT & 0xFFFF0000u);      /* Bt_M23_Cnt16Set: 0 */
        /* Bt_M23_EnPWM_Output(u, 1, 0) 0x7C34: DTR bit 12 (MOE) = 1, bit 11 = 0 */
        BT[u]->DTR = (BT[u]->DTR & ~((1u << 12) | (1u << 11))) | (1u << 12);
    }
    M0P_TIM3_MODE23->FLTR = (M0P_TIM3_MODE23->FLTR & ~0xFFFFu) | 0x6666u;
    M0P_TIM3_MODE23->CRCH0 = (M0P_TIM3_MODE23->CRCH0 & ~0x30u) | 0xC0u;
    M0P_TIM3_MODE23->CRCH1 = (M0P_TIM3_MODE23->CRCH1 & ~0x30u) | 0xC0u;
    M0P_TIM3_MODE23->RCR = M0P_TIM3_MODE23->RCR & ~0xFFu;
    M0P_TIM3_MODE23->CNT = M0P_TIM3_MODE23->CNT & 0xFFFF0000u;
    M0P_TIM3_MODE23->DTR = (M0P_TIM3_MODE23->DTR & ~((1u << 12) | (1u << 11))) | (1u << 12);

    /* Adt_CHxXPortCfg 0x8514 with {CAPC 0, OUTEN 1, PERC 1 (high at period
     * match), CMPC 0 (low at compare match), STASTP/STA/STP 0, DISSEL/DISVAL
     * 0} for A and B: PCONR bits 8 and 6 (A), 24 and 22 (B). */
    for (u = 0; u < 3; u++)
        ADT[u]->PCONR = 0x01400140u;

    /* Compare values again, now through the (enabled) compare buffers, then
     * start every timer: Bt_M23_Run 0x7C84 (M23CR bit 0), Tim3_M23_Run 0x8078,
     * Adt_StartCount 0x87A8 (GCONR bit 0). */
    pwm_all_off();
    for (u = 0; u < 3; u++)
        BT[u]->M23CR |= 1u;
    M0P_TIM3_MODE23->M23CR |= 1u;
    for (u = 0; u < 3; u++)
        ADT[u]->GCONR |= 1u;
    pwm_all_off();                                    /* "again right after they start" */

    /* Several PWM periods (50 us at 20 kHz; 100 us at the vendor's 10 kHz):
     * every output has run a period */
    SPIN_US(150);

    /* Pins (Gpio_SetAfMode 0x8DF8, AF numbers from board_slave.h) */
    for (s = 0; s < 4; s++)
        gpio_af(SBRD_PWM_PINS_TIM3[s].port, SBRD_PWM_PINS_TIM3[s].pin, SBRD_PWM_PINS_TIM3[s].af, 0);
    for (s = 0; s < 6; s++)
        gpio_af(SBRD_PWM_PINS_BT[s].port, SBRD_PWM_PINS_BT[s].pin, SBRD_PWM_PINS_BT[s].af, 0);
    for (s = 0; s < 6; s++)
        gpio_af(SBRD_PWM_PINS_ADT[s].port, SBRD_PWM_PINS_ADT[s].pin, SBRD_PWM_PINS_ADT[s].af, 0);

    pwm_all_off();
}

/* ------------------------------------------------------------------------- */
/* ADC scan, fast trips                                                      */
/* ------------------------------------------------------------------------- */

#define ADC_POSITIONS     8u
#define ADC_PASSES        5u      /* DMA_Channel0_IRQHandler 0x681A: 5 scans per block */
#define VIN_MUX_POS       6u      /* AIN3 at mux position 6 = input voltage */
#define VIN_TRIP_SCANS    2u      /* consecutive scans below the threshold */
#define OCP_TRIP_SCANS    2u
#define MUX_SETTLE_US     1u      /* the vendor starts the next conversion about 1 us after the switch */

#define TRIP_VIN_BIT      0x100u

static volatile hal_adc_block_t s_block;       /* newest finished block */
static volatile uint8_t  s_block_new;
static uint32_t          s_sum[3][ADC_POSITIONS];
static uint8_t           s_pos;
static uint8_t           s_pass;

static volatile uint16_t s_vin_raw;            /* 0 = disarmed */
static uint8_t           s_vin_cnt;
static volatile uint16_t s_ocp_lo[HAL_SLOTS];
static volatile uint16_t s_ocp_hi[HAL_SLOTS] = { 4095, 4095, 4095, 4095, 4095, 4095, 4095, 4095 };
static uint8_t           s_ocp_cnt[HAL_SLOTS];
static volatile uint16_t s_trips;              /* latched, cleared by hal_trips_take */
static volatile uint16_t s_blocked;            /* bit n: slot n stages locked; bit 8: everything */

static void slot_off(unsigned s)
{
    pwm_write(&SBRD_CHARGE_PWM[s], BOARD_CHARGE_OFF_HW);
    pwm_write(&SBRD_DISCHARGE_PWM[s], BOARD_DISCHARGE_OFF_HW);
}

/* Adc_Init 0x690E */
void board_adc_init(void)
{
    M0P_SYSCTRL->PERI_CLKEN_f.ADC = 1;                /* gate 0x10 */

    /* PA1..PA3 analog inputs: Gpio_Init {dir 1} then Gpio_SetAnalogMode 0x8DF4
     * (ADS bit) */
    gpio_init(SBRD_ADC_PORT, SBRD_ADC_PIN0, 1, 0, PULL_NONE, 0);
    gpio_init(SBRD_ADC_PORT, SBRD_ADC_PIN1, 1, 0, PULL_NONE, 0);
    gpio_init(SBRD_ADC_PORT, SBRD_ADC_PIN2, 1, 0, PULL_NONE, 0);
    *port_reg(SBRD_ADC_PORT, G_ADS) |= (1u << SBRD_ADC_PIN0) | (1u << SBRD_ADC_PIN1) | (1u << SBRD_ADC_PIN2);

    /* frag 0x91A8: CR0.EN = 1; frag 0x9380: BGR_EN = 1, then TS_EN = 0, and
     * delay1ms(1) 0x8836 */
    M0P_ADC->CR0 |= 1u;
    M0P_BGR->CR |= 1u;
    M0P_BGR->CR &= ~2u;
    SPIN_US(1000);

    /* Adc_ConfigBasic 0x9118 with {sequence mode, CLKDIV 3, SAM 3, REF 3 (the
     * 3.3 V supply), BUF 0}: CR0 bits 2..3 = 3, 12..13 = 3, 9..10 = 3, 11 = 0;
     * CR1 bits 12, 13, 14 cleared (LTCMP, HTCMP, REGCMP) */
    M0P_ADC->CR0 = (M0P_ADC->CR0 & ~(3u << 2))  | (3u << 2);
    M0P_ADC->CR0 = (M0P_ADC->CR0 & ~(3u << 12)) | (3u << 12);
    M0P_ADC->CR0 = (M0P_ADC->CR0 & ~(3u << 9))  | (3u << 9);
    M0P_ADC->CR0 = (M0P_ADC->CR0 & ~(1u << 11));
    M0P_ADC->CR1 &= ~((1u << 14) | (1u << 13) | (1u << 12));

    /* Adc_SqrModeCfg 0x9228: sequence position 0 = AIN1, 1 = AIN2, 2 = AIN3 */
    M0P_ADC->SQR0 = (M0P_ADC->SQR0 & ~0x1Fu)         | 1u;
    M0P_ADC->SQR0 = (M0P_ADC->SQR0 & ~(0x1Fu << 5))  | (2u << 5);
    M0P_ADC->SQR0 = (M0P_ADC->SQR0 & ~(0x1Fu << 10)) | (3u << 10);

    /* Adc_ConfigTrigger 0x91B0 with {mode 1, count 3, no accumulation}: CR1
     * bit 10 (MODE) = 1, bit 15 (RACCCLR) = 0, bit 11 (RACCEN) = 0; SQR2.CNT
     * (bits 20..23) = 3 - 1 */
    M0P_ADC->CR1 = (M0P_ADC->CR1 & ~(1u << 10)) | (1u << 10);
    M0P_ADC->CR1 &= ~(1u << 15);
    M0P_ADC->CR1 &= ~(1u << 11);
    M0P_ADC->SQR2 = (M0P_ADC->SQR2 & ~(0xFu << 20)) | (2u << 20);

    /* Mux position 0 (Board_Init_frag 0x6A0A), interrupt on, start. The
     * vendor enables the NVIC line (EnableNvic(0x18, 3, 1) 0x9394) and
     * CR0.IE (frag 0x9110, bit 15) before the first start. */
    s_pos = 0;
    mux_select(0);
    NVIC_ClearPendingIRQ(ADC_IRQn);
    NVIC_SetPriority(ADC_IRQn, 1);
    NVIC_EnableIRQ(ADC_IRQn);
    M0P_ADC->CR0 |= (1u << 15);
    M0P_ADC->SQRSTART |= 1u;                          /* frag 0x919C */
}

/* ADC sequence-complete interrupt: Adc_IrqHandler 0x9020 -> Adc_ReadSequence
 * 0x68EA -> DMA_Channel0_IRQHandler 0x681A, order kept: read the three results,
 * add them into the sums of this mux position, advance the position, switch the
 * mux, start the next conversion. After 8 positions x 5 passes the sums are
 * averaged and published. The fast trips use the raw samples of this
 * conversion. */
void ADC_IRQHandler(void)
{
    uint32_t ifr = M0P_ADC->IFR;
    uint32_t r1, r2, r3;
    unsigned p, t;

    M0P_ADC->ICR &= ~ifr;                             /* flags: write 0 to clear */
    if (!(ifr & (1u << 4)))                           /* SQRIF */
        return;

    r1 = M0P_ADC->SQRRESULT0 & 0xFFFu;                /* AIN1: battery voltage  */
    r2 = M0P_ADC->SQRRESULT1 & 0xFFFu;                /* AIN2: current          */
    r3 = M0P_ADC->SQRRESULT2 & 0xFFFu;                /* AIN3: NTC / input volt */
    p = s_pos;

    /* Input under-voltage (DMA_Channel0_IRQHandler: position 6, AIN3). Main
     * power off and every stage off; the trip latches and disarms itself. */
    if (p == VIN_MUX_POS && s_vin_raw != 0) {
        if (r3 < s_vin_raw) {
            if (++s_vin_cnt >= VIN_TRIP_SCANS) {
                gpio_write(SBRD_MAIN_PWR_PORT, SBRD_MAIN_PWR_PIN, 1);
                for (t = 0; t < HAL_SLOTS; t++)
                    slot_off(t);
                s_blocked |= TRIP_VIN_BIT;
                s_trips |= TRIP_VIN_BIT;
                s_vin_raw = 0;
                s_vin_cnt = 0;
            }
        } else {
            s_vin_cnt = 0;
        }
    }

    /* Per-slot over-current window on AIN2 */
    if (s_ocp_lo[p] != 0 || s_ocp_hi[p] != 4095) {
        if (r2 < s_ocp_lo[p] || r2 > s_ocp_hi[p]) {
            if (++s_ocp_cnt[p] >= OCP_TRIP_SCANS) {
                slot_off(p);
                s_blocked |= (uint16_t)(1u << p);
                s_trips |= (uint16_t)(1u << p);
                s_ocp_cnt[p] = 0;
            }
        } else {
            s_ocp_cnt[p] = 0;
        }
    }

    s_sum[0][p] += r1;
    s_sum[1][p] += r2;
    s_sum[2][p] += r3;

    if (++p >= ADC_POSITIONS) {
        p = 0;
        if (++s_pass >= ADC_PASSES) {
            for (t = 0; t < ADC_POSITIONS; t++) {
                s_block.vsum[t] = (uint16_t)s_sum[0][t];      /* at most 5 x 4095 */
                s_block.vbat[t] = (uint16_t)(s_sum[0][t] / ADC_PASSES);
                s_block.ibat[t] = (uint16_t)(s_sum[1][t] / ADC_PASSES);
                s_block.aux[t]  = (uint16_t)(s_sum[2][t] / ADC_PASSES);
                s_sum[0][t] = s_sum[1][t] = s_sum[2][t] = 0;
            }
            s_pass = 0;
            s_block_new = 1;
        }
    }
    s_pos = (uint8_t)p;

    mux_select(p);
    SPIN_US(MUX_SETTLE_US);
    M0P_ADC->SQRSTART |= 1u;
}

int hal_adc_read(hal_adc_block_t *out)
{
    uint32_t pm;
    unsigned i;
    int fresh;

    if (!s_block_new)
        return 0;
    pm = irq_save();
    fresh = s_block_new;
    if (fresh) {
        for (i = 0; i < HAL_SLOTS; i++) {
            out->vbat[i] = s_block.vbat[i];
            out->ibat[i] = s_block.ibat[i];
            out->aux[i]  = s_block.aux[i];
            out->vsum[i] = s_block.vsum[i];
        }
        out->passes = ADC_PASSES;
        s_block_new = 0;
    }
    irq_restore(pm);
    return fresh;
}

void hal_vin_trip_arm(uint16_t raw)
{
    uint32_t pm = irq_save();
    s_vin_cnt = 0;
    s_vin_raw = raw;
    irq_restore(pm);
}

void hal_ocp_window(unsigned slot, uint16_t lo, uint16_t hi)
{
    uint32_t pm;

    if (slot >= HAL_SLOTS)
        return;
    pm = irq_save();
    s_ocp_cnt[slot] = 0;
    s_ocp_lo[slot] = lo;
    s_ocp_hi[slot] = hi;
    irq_restore(pm);
}

/* Reading clears the latch. The stage lock that the trip set (so that a stale
 * write of the main loop cannot switch the stage on again behind the trip) is
 * released for exactly the trips that are returned. */
uint16_t hal_trips_take(void)
{
    uint32_t pm = irq_save();
    uint16_t t = s_trips;
    s_trips = 0;
    s_blocked &= (uint16_t)~t;
    irq_restore(pm);
    return t;
}

/* ------------------------------------------------------------------------- */
/* power stages                                                              */
/* ------------------------------------------------------------------------- */

void hal_main_power(int on)
{
    if (on && (s_blocked & TRIP_VIN_BIT))
        return;                                        /* under-voltage trip not yet taken */
    /* Out_PD1_Set 0x6ED2: PD1 low = power on */
    gpio_write(SBRD_MAIN_PWR_PORT, SBRD_MAIN_PWR_PIN, on ? 0 : 1);
}

/* The lock test and the compare write are one critical section: the ADC trip
 * interrupt cannot run between them, so a stale ON write cannot pass a trip. */
void hal_set_charge(unsigned slot, uint16_t compare)
{
    uint32_t pm;

    if (slot >= HAL_SLOTS)
        return;
    if (compare > HAL_CHARGE_OFF)
        compare = HAL_CHARGE_OFF;                      /* PowerHw_SetChargePwm clamp */
    pm = irq_save();
    if (compare == HAL_CHARGE_OFF || !(s_blocked & (TRIP_VIN_BIT | (1u << slot))))
        pwm_write(&SBRD_CHARGE_PWM[slot], chg_hw(compare));
    irq_restore(pm);
}

void hal_set_discharge(unsigned slot, uint16_t compare)
{
    uint32_t pm;

    if (slot >= HAL_SLOTS)
        return;
    if (compare > HAL_CHARGE_OFF)
        compare = HAL_CHARGE_OFF;
    pm = irq_save();
    if (compare == HAL_DISCHARGE_OFF || !(s_blocked & (TRIP_VIN_BIT | (1u << slot))))
        pwm_write(&SBRD_DISCHARGE_PWM[slot], dis_hw(compare));
    irq_restore(pm);
}

void hal_all_stages_off(void)
{
    unsigned s;
    for (s = 0; s < HAL_SLOTS; s++)
        slot_off(s);
}

/* ------------------------------------------------------------------------- */
/* LED matrix                                                                */
/* ------------------------------------------------------------------------- */

static volatile uint8_t s_led[HAL_SLOTS];
static volatile uint32_t s_millis;

void hal_led(unsigned slot, uint8_t bits)
{
    if (slot < HAL_SLOTS)
        s_led[slot] = bits & 3u;
}

/* Board_UpdateOutputs 0x6CFE, one column per call: all columns low, rows from
 * the two slots of the column (row pin low = LED lit), then the column high.
 * Column 3 has its slots swapped (SBRD_LED_SLOT). */
static void led_scan(void)
{
    static uint8_t phase;
    unsigned c;
    uint8_t a = s_led[SBRD_LED_SLOT[phase][0]];
    uint8_t b = s_led[SBRD_LED_SLOT[phase][1]];

    for (c = 0; c < 4; c++)
        gpio_write(SBRD_LED_COLS[c].port, SBRD_LED_COLS[c].pin, 0);
    gpio_write(SBRD_LED_ROWS[0].port, SBRD_LED_ROWS[0].pin, !(a & 1u));
    gpio_write(SBRD_LED_ROWS[1].port, SBRD_LED_ROWS[1].pin, !(a & 2u));
    gpio_write(SBRD_LED_ROWS[2].port, SBRD_LED_ROWS[2].pin, !(b & 1u));
    gpio_write(SBRD_LED_ROWS[3].port, SBRD_LED_ROWS[3].pin, !(b & 2u));
    gpio_write(SBRD_LED_COLS[phase].port, SBRD_LED_COLS[phase].pin, 1);
    phase = (uint8_t)((phase + 1u) & 3u);
}

/* ------------------------------------------------------------------------- */
/* SysTick: 1 ms tick and LED scan. It does NOT feed the watchdog (the vendor's
 * SysTick_Handler 0x8E74 does): a hung main loop must reset the board. */
/* ------------------------------------------------------------------------- */

void board_systick_init(void)
{
    /* main() 0x8F68: reload = core clock / 1000 - 1, SysTick priority 3, count
     * 0, control 7 (core clock, interrupt, enable) */
    SysTick->LOAD = SBRD_SYSCLK_HZ / 1000u - 1u;
    NVIC_SetPriority(SysTick_IRQn, 3);
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
}

void SysTick_Handler(void)
{
    s_millis++;
    led_scan();
}

uint32_t hal_millis(void)
{
    return s_millis;
}

/* ------------------------------------------------------------------------- */
/* UART0                                                                     */
/* ------------------------------------------------------------------------- */

#define RX_RING  128u                                  /* power of two */
static volatile uint8_t  s_rx[RX_RING];
static volatile uint16_t s_rx_head;                    /* written by the ISR  */
static volatile uint16_t s_rx_tail;                    /* written by the main loop */

/* HostUart_Init 0xA496: PA9 TX and PA10 RX at AF1; UART0 mode 1 (8N1),
 * oversampling 8 (SCON.OVER), baud counter SCNT = 48 MHz / (8 * 115200) = 52
 * (Uart_CalScnt 0xAC74 / Uart_SetBaud 0xACDC); SCON.REN = 1 (Uart_EnableIrq(0,1)
 * sets bit 4); receive and transmit flags cleared. The vendor receives by DMA;
 * here the receive interrupt (SCON.RCIE) fills a ring buffer. */
void board_uart_init(void)
{
    M0P_SYSCTRL->PERI_CLKEN_f.UART0 = 1;              /* gate 0 */

    gpio_af(SBRD_UART_TX_PORT, SBRD_UART_TX_PIN, SBRD_UART_AF, 0);
    gpio_af(SBRD_UART_RX_PORT, SBRD_UART_RX_PIN, SBRD_UART_AF, 1);

    /* Uart_SetMode 0xAAB4: SM (bits 6..7) = 1; Uart_SetClkDiv 0xABF4: bits
     * 14..15 = 0 (STOPBIT field in the pack); Uart_SetMMDOrCk 0xAC38: bit 9 = 1 */
    M0P_UART0->SCON = (M0P_UART0->SCON & ~(3u << 6)) | (1u << 6);
    M0P_UART0->SCON &= ~(3u << 14);
    M0P_UART0->SCON |= (1u << 9);
    M0P_UART0->SCNT = SBRD_SYSCLK_HZ / (8u * SBRD_UART_BAUD);
    M0P_UART0->SCON |= (1u << 4);                     /* REN */
    M0P_UART0->ICR = ~((1u << 0) | (1u << 1) | (1u << 2) | (1u << 4) | (1u << 5));  /* clear RC, TC, FE, PE, CTSIF */

    s_rx_head = s_rx_tail = 0;
    M0P_UART0->SCON |= (1u << 0);                     /* RCIE */
    NVIC_ClearPendingIRQ(UART0_IRQn);
    NVIC_SetPriority(UART0_IRQn, 2);
    NVIC_EnableIRQ(UART0_IRQn);
}

void UART0_IRQHandler(void)
{
    uint32_t isr = M0P_UART0->ISR;

    if (isr & (1u << 0)) {                            /* RC */
        uint8_t b = (uint8_t)M0P_UART0->SBUF;
        uint16_t h = s_rx_head;
        if ((uint16_t)(h - s_rx_tail) < RX_RING) {    /* drop when full */
            s_rx[h & (RX_RING - 1u)] = b;
            s_rx_head = (uint16_t)(h + 1u);
        }
    }
    /* Clear the flags (write 0 to clear, 1 = no effect): RC, FE, PE, CTSIF */
    M0P_UART0->ICR = ~(isr & ((1u << 0) | (1u << 2) | (1u << 4) | (1u << 5)));
}

int hal_link_read(uint8_t *buf, int max)
{
    int n = 0;
    uint16_t t = s_rx_tail;

    while (n < max && t != s_rx_head) {
        buf[n++] = s_rx[t & (RX_RING - 1u)];
        t++;
    }
    s_rx_tail = t;
    return n;
}

/* Blocking transmit, one byte when the transmit buffer is empty (ISR.TXE,
 * bit 3). The wait per byte is bounded (about 1.7 ms against 87 us per byte at
 * 115200), so a wrong flag cannot hang the main loop. */
void hal_link_write(const uint8_t *data, int len)
{
    int i;

    for (i = 0; i < len; i++) {
        uint32_t guard = 20000u;
        while (!(M0P_UART0->ISR & (1u << 3)) && --guard) {
        }
        M0P_UART0->SBUF = data[i];
    }
}

/* ------------------------------------------------------------------------- */
/* address chain, calibration, system                                        */
/* ------------------------------------------------------------------------- */

int hal_chain_in(void)
{
    return (int)((*port_reg(SBRD_CHAIN_IN_PORT, G_IN) >> SBRD_CHAIN_IN_PIN) & 1u);
}

void hal_chain_out(int level)
{
    gpio_write(SBRD_CHAIN_OUT_PORT, SBRD_CHAIN_OUT_PIN, level != 0);
}

const void *hal_calib_block(void)
{
    return (const void *)0x0000FC00u;                  /* read only, never written */
}

/* Command F0, exactly like Boot_EnterBootloader 0xB2E0 after Safety_AllOff:
 * every stage off, main power off, about 100 ms, interrupts off, AIRCR =
 * 0x05FA0004 (SYSRESETREQ). The vendor bootloader then takes the update. */
void hal_reboot_bootloader(void)
{
    uint32_t t0;

    hal_all_stages_off();
    gpio_write(SBRD_AUX_PORT, SBRD_AUX_PIN, 0);
    gpio_write(SBRD_MAIN_PWR_PORT, SBRD_MAIN_PWR_PIN, 1);

    t0 = s_millis;
    while ((uint32_t)(s_millis - t0) < 100u)
        wdt_feed();                                    /* wait about 100 ms */

    __disable_irq();
    SCB->AIRCR = 0x05FA0004u;
    for (;;) {
    }
}

/* Housekeeping: the only place that feeds the watchdog. */
void hal_poll(void)
{
    wdt_feed();
}
