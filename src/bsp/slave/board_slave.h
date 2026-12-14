/*
 * board_slave.h - ISDT N Series power board (8 channels, HC32F030), board
 * definitions. Every value is taken from the vendor firmware NXSLAVEP 1.2.0.7;
 * see docs/hardware.md section 2 for sources and confidence.
 * No driver-library dependency.
 */
#ifndef BOARD_SLAVE_H
#define BOARD_SLAVE_H

#include <stdint.h>

/* HC32F030 DDL port codes (en_gpio_port_t) */
#define SBRD_PA 0x00u
#define SBRD_PB 0x40u
#define SBRD_PC 0x80u
#define SBRD_PD 0xC0u

#define SBRD_SYSCLK_HZ        48000000u   /* RCH 4 MHz x 12 PLL */
#define SBRD_PWM_PERIOD       4800u       /* SYSCLK / 10 kHz */
#define SBRD_CHARGE_OFF       4800u       /* charge compare: inverted, period = off */
#define SBRD_DISCHARGE_OFF    0u
#define SBRD_SLOTS            8u

/* ---- Main power, auxiliary output -------------------------------------- */
#define SBRD_MAIN_PWR_PORT    SBRD_PD     /* PD1, ACTIVE LOW: 0 = power on */
#define SBRD_MAIN_PWR_PIN     1u
#define SBRD_AUX_PORT         SBRD_PA     /* PA6, high = on (role inferred) */
#define SBRD_AUX_PIN          6u

/* ---- Host link and daisy chain ------------------------------------------ */
#define SBRD_UART_TX_PORT     SBRD_PA     /* UART0, AF1 */
#define SBRD_UART_TX_PIN      9u
#define SBRD_UART_RX_PORT     SBRD_PA
#define SBRD_UART_RX_PIN      10u
#define SBRD_UART_AF          1u
#define SBRD_UART_BAUD        115200u
#define SBRD_CHAIN_IN_PORT    SBRD_PA     /* input, pull-up */
#define SBRD_CHAIN_IN_PIN     12u
#define SBRD_CHAIN_OUT_PORT   SBRD_PA     /* low after cmd D0, high after D2 */
#define SBRD_CHAIN_OUT_PIN    7u

/* ---- Measurement --------------------------------------------------------- */
#define SBRD_ADC_PORT         SBRD_PA     /* PA1, PA2, PA3 = AIN1..AIN3 */
#define SBRD_ADC_PIN0         1u
#define SBRD_ADC_PIN1         2u
#define SBRD_ADC_PIN2         3u
#define SBRD_MUX_PORT         SBRD_PC     /* RS2251 select: PC13=A, PC14=B, PC15=C */
#define SBRD_MUX_A_PIN        13u
#define SBRD_MUX_B_PIN        14u
#define SBRD_MUX_C_PIN        15u

/* ---- Indicator outputs (roles inferred) ---------------------------------- */
typedef struct { uint8_t port, pin, open_drain, init; } sbrd_io_t;
static const sbrd_io_t SBRD_INDICATORS[8] = {
    { SBRD_PB,  2, 0, 0 }, { SBRD_PB, 12, 0, 0 }, { SBRD_PB, 9, 0, 0 }, { SBRD_PA, 15, 0, 0 },
    { SBRD_PB,  5, 1, 1 }, { SBRD_PA,  5, 1, 1 }, { SBRD_PD, 6, 1, 1 }, { SBRD_PD,  7, 1, 1 },
};

/* ---- PWM: timer groups and pins ----------------------------------------- */
enum { SBRD_TIM_BT = 0, SBRD_TIM_TIM3 = 1, SBRD_TIM_ADT = 2 };

typedef struct { uint8_t port, pin, af; } sbrd_af_t;
/* Pins of each group, with their AF number. Which pin is which timer output
 * inside a group is open (docs/hardware.md, open point 2). */
static const sbrd_af_t SBRD_PWM_PINS_TIM3[4] = {
    { SBRD_PB, 3, 4 }, { SBRD_PB, 4, 6 }, { SBRD_PB, 10, 5 }, { SBRD_PB, 14, 3 } };
static const sbrd_af_t SBRD_PWM_PINS_BT[6] = {
    { SBRD_PA, 0, 7 }, { SBRD_PB, 15, 3 }, { SBRD_PB, 13, 5 },
    { SBRD_PB, 6, 3 }, { SBRD_PB, 7, 3 }, { SBRD_PB, 8, 4 } };
static const sbrd_af_t SBRD_PWM_PINS_ADT[6] = {
    { SBRD_PA, 4, 5 }, { SBRD_PA, 8, 6 }, { SBRD_PA, 11, 7 },
    { SBRD_PB, 0, 4 }, { SBRD_PB, 1, 4 }, { SBRD_PB, 11, 5 } };

/* Slot -> timer output. unit: BT 0..2 = TIM0..2, ADT 0..2 = TIM4..6;
 * ch: BT/ADT 0 = A, 1 = B; TIM3 0..3 = CCR0A, CCR0B, CCR1A, CCR1B.
 * Exact, from PowerHw_SetChargePwm / PowerHw_SetDischargePwm. */
typedef struct { uint8_t group, unit, ch; } sbrd_pwm_t;
static const sbrd_pwm_t SBRD_CHARGE_PWM[8] = {
    { SBRD_TIM_ADT, 0, 0 },   /* slot 0: TIM4 A    */
    { SBRD_TIM_TIM3, 0, 3 },  /* slot 1: TIM3 CH1B */
    { SBRD_TIM_BT, 1, 1 },    /* slot 2: TIM1 B    */
    { SBRD_TIM_ADT, 0, 1 },   /* slot 3: TIM4 B    */
    { SBRD_TIM_BT, 0, 0 },    /* slot 4: TIM0 A    */
    { SBRD_TIM_TIM3, 0, 0 },  /* slot 5: TIM3 CH0A */
    { SBRD_TIM_TIM3, 0, 2 },  /* slot 6: TIM3 CH1A */
    { SBRD_TIM_ADT, 2, 0 },   /* slot 7: TIM6 A    */
};
static const sbrd_pwm_t SBRD_DISCHARGE_PWM[8] = {
    { SBRD_TIM_BT, 1, 0 },    /* slot 0: TIM1 A    */
    { SBRD_TIM_BT, 2, 1 },    /* slot 1: TIM2 B    */
    { SBRD_TIM_BT, 2, 0 },    /* slot 2: TIM2 A    */
    { SBRD_TIM_BT, 0, 1 },    /* slot 3: TIM0 B    */
    { SBRD_TIM_TIM3, 0, 1 },  /* slot 4: TIM3 CH0B */
    { SBRD_TIM_ADT, 1, 0 },   /* slot 5: TIM5 A    */
    { SBRD_TIM_ADT, 1, 1 },   /* slot 6: TIM5 B    */
    { SBRD_TIM_ADT, 2, 1 },   /* slot 7: TIM6 B    */
};

/* ---- Memory map ---------------------------------------------------------- */
#define SBRD_FLASH_BOOT_END   0x00003800u   /* keep the vendor bootloader */
#define SBRD_FLASH_APP_BASE   0x00003800u
#define SBRD_FLASH_APP_SIZE   0x0000B000u

#endif /* BOARD_SLAVE_H */
