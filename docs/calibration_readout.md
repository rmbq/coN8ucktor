# Keeping the factory calibration of the power board

Each power board (HC32F030) stores its factory calibration in flash. Your firmware can reuse it, so the unit does not need to be calibrated again. The layout and the math are in `docs/measurement_and_control.md` section 9.

## 1. Where it is

| Address | Size | Content |
|---|---|---|
| `0xFC00` | 48 bytes, in its own 512-byte sector `0xFC00`–`0xFDFF` | calibration: per-slot voltage and current gains (Q14), checksum, marker `0xAA55` |
| `0xFE00` | 44 bytes, sector `0xFE00`–`0xFFFF` | stock settings (marker `0x1234`); rebuilt by the stock firmware, not needed |

- The stock application image ends at `0xBB00`.
- The bootloader occupies `0x0000`–`0x37FF`.
- Nothing else uses the two top sectors.
- The data is not readable through the stock link protocol. The `D2` reply carries only a "calibration valid" flag and the 6 id bytes at `0xFC24`.

## 2. Things that destroy it — avoid

- **Chip (mass) erase** of the HC32F030, by any programmer. This includes "unlock" or "remove protection" prompts: removing read protection erases the whole flash.
- **Host command `FE 10`** (self-test → calibration). It resets the gains to 1.0 and starts a new calibration.
- **Host command `AC`**. It rewrites the block with new id bytes. It keeps the gains, but it erases and reprograms the sector.
- Any linker script or flash algorithm that places code or data in `0xFC00`–`0xFFFF`.

## 3. Make a backup first (SWD, read-only)

**Not possible on a stock board (found on hardware, 2026-12).** The HC32F030 leaves the factory locked: SWD does not connect at all (not even with NRST held low), and the HC32 ROM ISP loader (BOOT0, pin 44, high at reset) answers reads with zeros. Unlocking erases the whole chip, calibration included. The procedure below works only on an unlocked chip, for example one already erased and running `power_fw`.

| Signal | HC32F030 LQFP48 pin |
|---|---|
| SWDIO | PA13, pin 34 |
| SWCLK | PA14, pin 37 |
| NRST | RESETB, pin 7 |
| GND, 3.3 V reference | board ground and the MCU supply |

Power the board as usual, or power the MCU rail only. Do not connect the probe's 3.3 V output to a powered board. Read the whole flash; this also backs up the bootloader:

pyOCD with the HDSC device pack (`HDSC.HC32F030` from https://www.keil.arm.com/packs/hc32f030-hdsc/devices/; its header is in `power_fw/vendor/hdsc_hc32f030_pack/`):

```
pyocd cmd --pack HDSC.HC32F030.1.0.1.pack -t hc32f030j8ta -c "savemem 0x0 0x10000 slave_flash.bin"
```

pyOCD without the pack (generic Cortex-M target, enough for reading):

```
pyocd cmd -t cortex_m -c "savemem 0x0 0x10000 slave_flash.bin"
```

J-Link Commander:

```
JLink -device Cortex-M0+ -if SWD -speed 1000 -autoconnect 1
savebin slave_flash.bin 0x0 0x10000
exit
```

OpenOCD with any SWD adapter: use a generic Cortex-M target and run `dump_image slave_flash.bin 0x0 0x10000`.

Then decode and check the dump:

```
python tools/calib_decode.py slave_flash.bin
```

The report shows:
- marker and checksum status;
- the 6 id bytes;
- each slot's voltage and current gain;
- a `!` on any gain the firmware would reject (outside 1.0 ± 20 %).

Keep `slave_flash.bin` safe. With a multi-board unit, back up every power board: each one has its own calibration.

**If the read fails or returns all `0xFF`/zeros**, the chip may have flash read protection enabled. The HC32F030 supports it, and whether ISDT enables it is unknown. In that case:
- Do not accept any unlock or erase offer.
- Keep the stock bootloader.
- Load your application through it, so the sector at `0xFC00` stays untouched.
- Your firmware can still read the block at run time; read protection blocks only the debugger.

## 4. Flash your firmware without touching it

- Link the application below `0xFC00`, starting at `0x3800` if you keep the bootloader. For example, `FLASH (rx) : ORIGIN = 0x3800, LENGTH = 0xFC00 - 0x3800`.
- If the application will also be loaded through the bootloader (from the screen board), keep it within `0xB000` bytes: `LENGTH = 0xB000`. The stock update erases and writes only `0x3800`–`0xE7FF` (`docs/power_board_bootloader.md`).
- Program with **sector erase** (erase only the sectors the image covers), never chip erase. pyOCD and J-Link erase by sector by default; Keil and other IDEs need "Erase Sectors", not "Erase Full Chip".
- If the sector is lost anyway, write the backup back: program only `0xFC00`–`0xFC2F` from `slave_flash.bin`. Alternatively, embed the bytes from `python tools/calib_decode.py slave_flash.bin --c` in your firmware.

## 5. Use it in your firmware

`src/bsp/slave/slave_calib.h` reproduces the stock loader:

```c
#include "slave_calib.h"
#include "slave_measure.h"

static scal_block_t g_cal;

void app_init(void)
{
    if (!scal_load(&g_cal, (const void *)SCAL_FLASH_ADDR)) {
        /* no valid block: gains are 1.0, readings are uncalibrated */
    }
}

/* per slot n:
 *   V = sm_vbat_mv(&vfilt[n], g_cal.gainV[n]);
 *   I = sm_ibat_ma(&ifilt[n], zero[n], g_cal.gainI[n]);  */
```

`scal_load` does the same steps as `Calib_Load`:
- it copies the 48 bytes;
- it checks the marker and checksum, and falls back to 1.0 when they don't match;
- it replaces any gain outside 1.0 ± 20 % with 1.0.

Your firmware only needs to read this sector, never write it.
