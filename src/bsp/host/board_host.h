/*
 * board_host.h - ISDT N Series screen/USB board (DT52048, HC32F460-compatible),
 * board definitions.
 *
 * Every value is taken from the vendor firmware NXHOSTP 2.2.0.4; see
 * docs/hardware.md for the source function of each item and its confidence.
 * This header has no driver-library dependency.
 */
#ifndef BOARD_HOST_H
#define BOARD_HOST_H

#include <stdint.h>

/* HDSC DDL port numbering (en_port_t) and pin masks (en_pin_t) */
#define BRD_PORTA 0u
#define BRD_PORTB 1u
#define BRD_PIN(n) ((uint16_t)(1u << (n)))

/* ---- Clocks -------------------------------------------------------------- */
/* ICG1 bit 0 (flash 0x404, in the bootloader) selects the HRC frequency:
 * 0 = 20 MHz -> MPLL 160 MHz, 1 = 16 MHz -> MPLL 168 MHz. USB is 48 MHz in both. */
#define BRD_ICG1_ADDR          0x00000404u
/* Read through inline asm: GCC flags plain pointer reads below 4 KiB */
static inline uint32_t brd_read_low32(uint32_t addr)
{
    uint32_t v;
    __asm volatile ("ldr %0, [%1]" : "=r"(v) : "r"(addr) : "memory");
    return v;
}
#define BRD_HRC_IS_16MHZ()     (brd_read_low32(BRD_ICG1_ADDR) & 1u)

/* ---- LCD (ST7789-type, 240x320, RGB565) on SPI4 ------------------------- */
#define BRD_LCD_SPI_BASE       0x40020400u     /* SPI4 */
#define BRD_LCD_SPI_FCG1       (1u << 19)      /* PWC FCG1 bit for SPI4 */
#define BRD_LCD_MOSI_PORT      BRD_PORTB
#define BRD_LCD_MOSI_PIN       BRD_PIN(10)
#define BRD_LCD_MOSI_FUNC      44u             /* port function number */
#define BRD_LCD_SCK_PORT       BRD_PORTB
#define BRD_LCD_SCK_PIN        BRD_PIN(15)
#define BRD_LCD_SCK_FUNC       47u
#define BRD_LCD_CS_PORT        BRD_PORTB       /* active low, software CS */
#define BRD_LCD_CS_PIN         BRD_PIN(14)
#define BRD_LCD_DC_PORT        BRD_PORTB       /* low = command, high = data */
#define BRD_LCD_DC_PIN         BRD_PIN(2)
#define BRD_LCD_RST_PORT       BRD_PORTB       /* active low */
#define BRD_LCD_RST_PIN        BRD_PIN(13)
#define BRD_LCD_WIDTH          240u
#define BRD_LCD_HEIGHT         320u

/* ---- Backlight, status LED, buzzer: Timer A PWM ------------------------- */
#define BRD_TMRA1_BASE         0x40015000u
#define BRD_TMRA2_BASE         0x40015400u
#define BRD_TMRA3_BASE         0x40015800u
#define BRD_BACKLIGHT_TMRA     BRD_TMRA1_BASE
#define BRD_BACKLIGHT_CH       8u              /* TIMA_1_PWM8 (DDL index 7) */
#define BRD_LED_TMRA           BRD_TMRA2_BASE
#define BRD_LED_CH             2u              /* TIMA_2_PWM2 (DDL index 1) */
#define BRD_BUZZER_TMRA        BRD_TMRA3_BASE
#define BRD_BUZZER_CH          4u              /* TIMA_3_PWM4 (DDL index 3) */
#define BRD_PWM_PERIOD         4200u           /* TMRA1/2: PCLK1/1, ~19 kHz */
#define BRD_LED_ON_COMPARE     1600u           /* stock "solid" LED level */
#define BRD_BUZZER_PERIOD      525u            /* TMRA3: PCLK1/64 */
#define BRD_BACKLIGHT_PORT     BRD_PORTB       /* PB12, LQFP48 pin 25 */
#define BRD_BACKLIGHT_PIN      BRD_PIN(12)
#define BRD_BACKLIGHT_FUNC     4u
#define BRD_LED_PORT           BRD_PORTB       /* PB3, LQFP48 pin 39 */
#define BRD_LED_PIN            BRD_PIN(3)
#define BRD_LED_FUNC           4u
#define BRD_BUZZER_PIN_PORT    BRD_PORTB       /* PB1, LQFP48 pin 19 */
#define BRD_BUZZER_PIN         BRD_PIN(1)
#define BRD_BUZZER_PIN_FUNC    5u

/* ---- Button ------------------------------------------------------------- */
#define BRD_KEY_PORT           BRD_PORTB       /* input, pull-up, pressed = low */
#define BRD_KEY_PIN            BRD_PIN(4)

/* ---- Misc outputs -------------------------------------------------------- */
#define BRD_CHAIN_OUT_PORT     BRD_PORTB       /* high: start slave address chain */
#define BRD_CHAIN_OUT_PIN      BRD_PIN(5)
/* PA15, pin 38: IN of the CH442E USB D+/D- switch. High = USB data lines to
 * the MCU USB (PA11/PA12, board-checked); low = to the CH224K (inferred). */
#define BRD_USB_SEL_PORT       BRD_PORTA
#define BRD_USB_SEL_PIN        BRD_PIN(15)

/* ---- Input voltage sense ------------------------------------------------- */
#define BRD_VIN_ADC_BASE       0x40040000u     /* ADC1 */
#define BRD_VIN_PORT           BRD_PORTA
#define BRD_VIN_PIN            BRD_PIN(3)
/* mV from a 12-bit sample: 3.3 V reference, 4.3:1 divider */
#define BRD_VIN_MV(raw)        ((uint32_t)(((((uint64_t)(raw) * 33000u) >> 12) * 43u / 10u + 5u) / 10u))

/* ---- Serial links ------------------------------------------------------- */
#define BRD_PC_UART_BASE       0x4001D000u     /* USART1, 115200 8N1 */
#define BRD_PC_UART_FCG1       (1u << 24)
#define BRD_PC_TX_PORT         BRD_PORTA       /* PA13 = SWDIO! */
#define BRD_PC_TX_PIN          BRD_PIN(13)
#define BRD_PC_TX_FUNC         32u
#define BRD_PC_RX_PORT         BRD_PORTA       /* PA14 = SWCLK! */
#define BRD_PC_RX_PIN          BRD_PIN(14)
#define BRD_PC_RX_FUNC         33u

#define BRD_SLAVE_UART_BASE    0x4001D400u     /* USART2, 115200 8N1 */
#define BRD_SLAVE_UART_FCG1    (1u << 25)
#define BRD_SLAVE_TX_PORT      BRD_PORTA
#define BRD_SLAVE_TX_PIN       BRD_PIN(10)
#define BRD_SLAVE_TX_FUNC      36u
#define BRD_SLAVE_RX_PORT      BRD_PORTA
#define BRD_SLAVE_RX_PIN       BRD_PIN(8)
#define BRD_SLAVE_RX_FUNC      37u
#define BRD_UART_BAUD          115200u

#define BRD_USB_DM_PORT        BRD_PORTA
#define BRD_USB_DM_PIN         BRD_PIN(11)
#define BRD_USB_DP_PORT        BRD_PORTA
#define BRD_USB_DP_PIN         BRD_PIN(12)
#define BRD_USB_FUNC           10u

/* ---- Memory map ---------------------------------------------------------- */
#ifdef NO_BOOTLOADER
/* Build without the vendor bootloader (env screen_nobl): the application
 * starts at 0x0 in primary boot mode, with its own ICG block at 0x400. */
#define BRD_FLASH_BOOT_END     0x00000000u
#define BRD_FLASH_APP_BASE     0x00000000u
#else
#define BRD_FLASH_BOOT_END     0x00006000u     /* keep the vendor bootloader */
#define BRD_FLASH_APP_BASE     0x00006000u
#endif
#define BRD_FLASH_APP_END      0x0007A000u
#define BRD_FLASH_SETTINGS     0x0007A000u
#define BRD_FLASH_SETTINGS_LOG 0x0007C000u
#define BRD_BOOT_MAGIC_ADDR    0x200F0000u     /* retention SRAM, 6 x uint16 */
#define BRD_BOOT_MAGIC_ENTER_BOOTLOADER 0x1234u
#define BRD_BOOT_MAGIC_REBOOT_TO_APP    0x5678u

#endif /* BOARD_HOST_H */
