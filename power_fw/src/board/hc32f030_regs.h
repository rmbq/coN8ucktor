/*
 * hc32f030_regs.h - register access for the power board firmware.
 *
 * All register names, addresses and bit positions come from the official
 * HDSC device pack (vendor/hdsc_hc32f030_pack/Device/Include/
 * HC32F030J8TA.h, kept unmodified). This file only adds the few constants
 * that are not in the pack. The values that are WRITTEN into the registers
 * come from the vendor firmware NXSLAVEP 1.2.0.7 (see hal_board.c); the
 * function names quoted in comments are its Ghidra names with the flash
 * address.
 */
#ifndef HC32F030_REGS_H
#define HC32F030_REGS_H

#include <stdint.h>
#include "HC32F030J8TA.h"

/* Factory RCH trim value for 4 MHz, 16 bit, in the chip's information area.
 * Sysctrl_GetTrim(0) 0x8B52 loads it from here (u16 at index 4 of the table at
 * 0x00100C00); the pack's SystemInit() does the same. */
#define HC32_RCH_TRIM_4MHZ_ADDR  0x00100C08u

/* Vector table offset register. The stock Reset_Handler 0xB984 writes 0x3800
 * here; the HC32F030 bootloader does not do it for the application. */
#define HC32_SCB_VTOR_ADDR       0xE000ED08u
#define HC32_APP_BASE            0x00003800u

/* Reset and lock keys */
#define HC32_SYSCTRL_KEY1        0x5A5Au   /* Sysctrl_ClkSourceEnable 0x885C */
#define HC32_SYSCTRL_KEY2        0xA5A5u
#define HC32_FLASH_KEY1          0x5A5Au   /* Flash_SetWaitCycle 0x3C3C */
#define HC32_FLASH_KEY2          0xA5A5u
#define HC32_WDT_FEED1           0x1Eu     /* Wdt_Feed 0xA308 */
#define HC32_WDT_FEED2           0xE1u

#endif /* HC32F030_REGS_H */
