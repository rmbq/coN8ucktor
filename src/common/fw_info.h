/*
 * fw_info.h - firmware container and image-identification structures,
 * ISDT N Series firmware 2.2.0.4 ("NXHOSTP", downloaded by ISD Go from
 * https://www.isdt.co/down/firmwares/nxxp/Firmware.fwd).
 *
 * Sources: ISD Go (SCU/SmartLink.cs, Form_Update.cs), the info tables in the
 * images, and the host/slave reconstruction in src/.
 */
#ifndef FW_INFO_H
#define FW_INFO_H

#include <stdint.h>

/* ---- .fwd file header (32 bytes, plaintext) ------------------------------ */
typedef struct {
    uint32_t EncryptionKey;      /* Key1 */
    uint32_t FileCheckSum;       /* Key2: initial XOR key */
    uint32_t AppStorageOffset;   /* 0x00006000 for NXHOSTP */
    uint32_t DataStorageOffset;  /* 0 */
    uint32_t AppSize;            /* 0x0003C300 */
    uint32_t DataSize;           /* 0 */
    uint32_t OriginalBaudRate;   /* 115200 */
    uint32_t RapidBaudRate;      /* 115200 */
} TFileHeadInfo;

/* Payload decryption (per 32-bit word, starting after the header):
 *     plain = cipher ^ key2;  key2 = (key2 + key1) ^ key1;
 * See tools/fwd_tool.py. */

/* ---- Image info table (inside each flash image) -------------------------- */
#define FW_INFO_MAGIC 0xAA55CC33u

typedef struct {
    uint32_t AppDataCheck;       /* FW_INFO_MAGIC */
    char     DeviceID[8];        /* "NXHOSTP\0" / "NXSLAVEP" */
    uint8_t  HwMajorVersion;
    uint8_t  HwMinorVersion;
    uint8_t  HwRevisionVersion;
    uint8_t  HwLayoutNumber;
    uint8_t  SwMajorVersion;
    uint8_t  SwMinorVersion;
    uint8_t  SwRevisionVersion;
    uint8_t  SwBuildNumber;
    uint32_t AppStartAddress;
    uint32_t AppSize;            /* size of the flash region reserved for the app */
} TFlashInfoTable;

/* Values in firmware 2.2.0.4:
 *   host : "NXHOSTP"  HW 1.0.1.0  SW 2.2.0.4  start 0x00006000  region 0x74000
 *   slave: "NXSLAVEP" HW 1.0.0.2  SW 1.2.0.7  start 0x00003800  region 0x0B000
 * The table address is also stored in vector-table slots 7..10. */

/* ---- Host MCU: HDSC HC32F460 (marked DT52048) ---------------------------- */
#define HOST_BOOT_BASE        0x00000000u  /* bootloader, 24 KiB (not in .fwd)  */
#define HOST_APP_BASE         0x00006000u  /* NXHOSTP application               */
#define HOST_SLAVE_IMAGE      0x0003A000u  /* embedded NXSLAVEP image (0x8300 B) */
#define HOST_APP_END          0x0007A000u  /* HOST_APP_BASE + 0x74000           */
#define HOST_SETTINGS_FLASH   0x0007A000u  /* settings page                     */
#define HOST_SETTINGS_LOG     0x0007C000u  /* 0x40-byte settings records        */

/* ---- Slave MCU: HDSC HC32F030 -------------------------------------------- */
#define SLAVE_BOOT_BASE       0x00000000u  /* slave bootloader, 14 KiB          */
#define SLAVE_APP_BASE        0x00003800u
#define SLAVE_APP_SIZE        0x0000B000u

/* ---- Boot request magic --------------------------------------------------- */
/* The host writes the value to 6 half-words of retention SRAM at 0x200F0000
 * and resets (the 1.0.0.12 GD32 build used backup registers instead). */
#define BOOT_MAGIC_ADDR             0x200F0000u
#define BOOT_MAGIC_ENTER_BOOTLOADER 0x1234u  /* PC cmd 0xF0 0xAC */
#define BOOT_MAGIC_REBOOT_TO_APP    0x5678u  /* PC cmd 0xFC */

#endif /* FW_INFO_H */
