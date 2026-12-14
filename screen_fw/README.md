# screen_fw: base firmware for the screen board

A minimal PlatformIO project for the ISDT N Series screen board (DT52048, HC32F460-compatible). It uses the board support code in `../src/bsp/host` and talks to nothing else: no power board traffic, no USB.

It is a bring-up test. It shows:

| Item | What it does |
|---|---|
| Screen | title, input voltage, uptime, key counter, backlight level, colour bars |
| Button (PB4) | beeps, then steps the backlight 25 → 50 → 100 % |
| Status LED | breathes with a 2 s period |
| Watchdog | fed in every loop and every wait |
| SWD | stays enabled, so the probe keeps working |

## Toolchain

- PlatformIO Core 6.x (VS Code extension or CLI).
- Platform `hc32f46x` 1.1.1 and framework `framework-hc32f46x-ddl` 2.2.1 by shadow578, pinned in `platformio.ini`. This is HDSC's HC32F460 driver library (DDL 2.2) packaged for PlatformIO.
- GCC ARM 12.3 (installed by PlatformIO).

Build:

```
cd screen_fw
pio run
```

The build prints `vendor_header.py: vector slots 7..10 = 0x....`. That step writes the address of the image info table into the vector table, as the stock firmware does (section "Image layout").

## Image layout

| Address | Content |
|---|---|
| `0x00000000`–`0x00005FFF` | vendor bootloader, with the chip's ICG configuration at `0x400`. **Never written** |
| `0x00006000` | this application: vector table, code, data |
| up to `0x00079FFF` | application limit, `board_build.ld_args.flash_size = 488K` |
| `0x0007A000`–`0x0007FFFF` | stock settings pages, not used here |

- **Boot mode `secondary`:** the image has no ICG block, so the bootloader's ICG (watchdog, HRC frequency) stays in force.
- **VTOR:** `main()` sets `SCB->VTOR = 0x6000`, as the stock `Reset_Handler` does.
- **Info table:** `src/app_info.c` holds the image information table in the stock format: magic `0xAA55CC33`, `"NXHOSTP"`, HW 1.0.1.0, SW 0.1.0.0. Its address goes in vector slots 7..10.
  - It is unknown whether the bootloader checks this table before it starts the application. It is kept identical in form to be safe.

## First flash: back up first

You need an SWD probe; pyOCD drives it.
- A CMSIS-DAP probe is the default.
- J-Link also works: set `upload_protocol = jlink`.
- Recent ST-Link firmware refuses non-ST chips.

Wiring to the DT52048:

| Signal | Pin |
|---|---|
| SWDIO | PA13, pin 34 |
| SWCLK | PA14, pin 37 |
| NRST | pin 7 |
| GND | any ground |

**The stock firmware switches SWD off a few milliseconds after reset.** Connect under reset, i.e. with NRST wired; pyOCD does this with `-O connect_mode=under-reset`.

1. In `platformio.ini`, un-comment `upload_protocol = cmsis-dap` and `debug_tool = cmsis-dap`. Then run `pio pkg install` once; it installs pyOCD (`tool-pyocd`).
2. Back up the whole flash, bootloader included:
   ```
   %USERPROFILE%\.platformio\penv\Scripts\python.exe %USERPROFILE%\.platformio\packages\tool-pyocd\pyocd.py cmd -t hc32f460xe -O connect_mode=under-reset -c "savemem 0x0 0x80000 screen_flash_backup.bin"
   ```
   Keep this file. It is the way back to the stock firmware: program it at `0x0` with pyOCD's `load --base-address 0x0`.
3. Flash:
   ```
   pio run -t upload
   ```
   - pyOCD writes `firmware.bin` at `0x6000` with sector erase. The bootloader and the settings pages are not touched.
   - If the probe cannot connect while the stock app runs, keep the board in reset during the connect, or use the under-reset option shown above.

## What to check on the first run

1. The screen shows the title and colour bars. The bar order from the left is red, green, blue, yellow, cyan, magenta. If red and blue are swapped, the LCD colour order needs a fix: `MADCTL` bit 3 in `lcd_st7789.c`.
2. VIN matches the input voltage within a few percent.
3. The button beeps and changes the backlight.
4. The LED breathes. This is the place to check the slot-LED question too, once the power board is involved.

If the screen stays dark or shows the stock firmware:
- the bootloader may refuse the image;
- or the HRC/PLL setting may be wrong for this chip.

Attach the debugger (`pio debug`, or the VS Code "PIO Debug" launch) and check whether `main()` is reached. Restore the backup if needed.

## Changing the code

- `src/main.c`: the demo. Replace it with your interface.
- `../src/bsp/host/*`: pins, clocks, LCD, PWM. Shared with the documentation in `docs/hardware.md`.
- Power board link: `docs/power_board_protocol.md` and `../src/common/link_protocol.[ch]`. Not built into this project yet.
- **Interrupts:** none are used yet. The DDL's interrupt manager (`enIrqRegistration`) is compiled in (`board_build.ddl.interrupts = true`) for when you need one.
