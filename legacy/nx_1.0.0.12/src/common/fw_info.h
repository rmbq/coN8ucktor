/*
 * fw_info.h - firmware container and image-identification structures.
 *
 * Reconstructed from:
 *   - ISD Go updater (SCU/SmartLink.cs: TFileHeadInfo, TFlashInfoTable)
 *   - host image table at 0x0802FF84 and slave image table at 0x0803DFE4
 *   - host PcCmd_QueryDevice (0x0801267A), which reports the bootloader's
 *     table found through vector slot 7 of the bootloader (address 0x0800001C).
 */
#ifndef FW_INFO_H
#define FW_INFO_H

#include <stdint.h>

/* ---- .fwd file header (32 bytes, plaintext) ------------------------------ */
typedef struct {
    uint32_t EncryptionKey;      /* Key1 */
    uint32_t FileCheckSum;       /* Key2: initial XOR key */
    uint32_t AppStorageOffset;   /* 0x08004000 */
    uint32_t DataStorageOffset;  /* 0 (no external-flash data in this file) */
    uint32_t AppSize;            /* 0x0003A200 */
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
    char     DeviceID[8];        /* "NXHOST\0\0" / "NXSLAVE\0" */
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

/* Values observed in this firmware:
 *   host : "NXHOST"  HW 1.0.1.0  SW 1.0.0.12  start 0x08004000  size 0x3A800
 *   slave: "NXSLAVE" HW 1.0.0.2  SW 1.0.0.8   start 0x08002800  size 0x0D000
 *
 * The table address is also stored in vector-table slots 7..10 (reserved in
 * the ARMv7-M architecture), so the bootloader can find it at VTOR+0x1C. */

/* ---- Flash layout (host MCU) ---------------------------------------------- */
#define HOST_BOOT_BASE        0x08000000u  /* bootloader, 16 KiB (not in .fwd)   */
#define HOST_APP_BASE         0x08004000u  /* NXHOST application                 */
#define HOST_SLAVE_IMAGE      0x08036800u  /* embedded NXSLAVE image (0x7A00 B)  */
#define HOST_APP_END          0x0803E800u  /* HOST_APP_BASE + 0x3A800            */

/* ---- Flash layout (slave MCU) --------------------------------------------- */
#define SLAVE_BOOT_BASE       0x08000000u  /* slave bootloader, 10 KiB          */
#define SLAVE_APP_BASE        0x08002800u
#define SLAVE_APP_SIZE        0x0000D000u

/* ---- Boot request magic (written to 6 backup registers before reset) ----- */
#define BOOT_MAGIC_ENTER_BOOTLOADER 0x1234u  /* PC cmd 0xF0 0xAC */
#define BOOT_MAGIC_REBOOT_TO_APP    0x5678u  /* PC cmd 0xFC 0xCA */

#endif /* FW_INFO_H */
