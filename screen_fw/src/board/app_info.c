/*
 * app_info.c - image information table, laid out like the vendor's
 * (src/common/fw_info.h). The stock image keeps it in flash and stores its
 * address in vector-table slots 7..10; scripts/vendor_header.py writes those
 * slots after linking. Whether the vendor bootloader checks this table before
 * starting the application has not been analysed, so keep it identical in
 * form to the stock one.
 */
#include <stdint.h>
#include "board_host.h"

#define FW_INFO_MAGIC 0xAA55CC33u

typedef struct {
    uint32_t AppDataCheck;
    char     DeviceID[8];
    uint8_t  HwMajorVersion, HwMinorVersion, HwRevisionVersion, HwLayoutNumber;
    uint8_t  SwMajorVersion, SwMinorVersion, SwRevisionVersion, SwBuildNumber;
    uint32_t AppStartAddress;
    uint32_t AppSize;
} TFlashInfoTable;

/* Same hardware id and region as NXHOSTP 2.2.0.4; software version 0.1.0.0 */
__attribute__((used, aligned(4)))
const TFlashInfoTable g_app_info = {
    .AppDataCheck      = FW_INFO_MAGIC,
    .DeviceID          = "NXHOSTP",
    .HwMajorVersion    = 1, .HwMinorVersion = 0, .HwRevisionVersion = 1, .HwLayoutNumber = 0,
    .SwMajorVersion    = 0, .SwMinorVersion = 1, .SwRevisionVersion = 0, .SwBuildNumber = 0,
    .AppStartAddress   = BRD_FLASH_APP_BASE,
    .AppSize           = BRD_FLASH_APP_END - BRD_FLASH_APP_BASE,
};

/* The linker drops unreferenced data; main() calls this once. */
void app_info_keep(void)
{
    __asm volatile ("" : : "r"(&g_app_info) : "memory");
}
