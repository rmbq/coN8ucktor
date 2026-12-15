/*
 * app_info.c - image information table, laid out like the one of the stock
 * power board image NXSLAVEP 1.2.0.7 (docs/power_board_bootloader.md section 3,
 * 28 bytes). The stock image keeps it in flash at 0xBA34 and stores its
 * address in vector slots 7..10; scripts/vendor_header.py does the same after
 * linking (symbol g_app_info). The bootloader probably checks the magic before
 * it starts the application (inferred, see the document), so keep the form.
 */
#include <stdint.h>

#define FW_INFO_MAGIC 0xAA55CC33u

typedef struct {
    uint32_t AppDataCheck;
    char     DeviceID[8];
    uint8_t  HwMajorVersion, HwMinorVersion, HwRevisionVersion, HwLayoutNumber;
    uint8_t  SwMajorVersion, SwMinorVersion, SwRevisionVersion, SwBuildNumber;
    uint32_t AppStartAddress;
    uint32_t AppSize;
} TFlashInfoTable;

/* Same device id and hardware version as the stock image (01 00 00 02). The
 * software version is ours: 0.1.0.0. The linker script keeps section .app_info
 * (KEEP) although nothing references it. */
__attribute__((section(".app_info"), used, aligned(4)))
const TFlashInfoTable g_app_info = {
    .AppDataCheck      = FW_INFO_MAGIC,
    .DeviceID          = { 'N', 'X', 'S', 'L', 'A', 'V', 'E', 'P' },
    .HwMajorVersion    = 1, .HwMinorVersion = 0, .HwRevisionVersion = 0, .HwLayoutNumber = 2,
    .SwMajorVersion    = 0, .SwMinorVersion = 1, .SwRevisionVersion = 0, .SwBuildNumber = 0,
    .AppStartAddress   = 0x00003800u,
    .AppSize           = 0x0000B000u,
};
