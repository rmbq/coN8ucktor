# Board support for your own N Series firmware

This folder gives you the hardware layer of the charger, taken from the vendor firmware, so you can write your own application and GUI on top of it. The full hardware reference, with the source of every value, is in `docs/hardware.md`.

| File | Contents | Dependencies |
|---|---|---|
| `host/board_host.h` | Screen/USB board (DT52048, HC32F460-compatible): every pin, peripheral base, PWM period, memory map | none |
| `host/lcd_st7789.[ch]` | LCD driver: reset, the vendor init sequence, window, fill, pixel streaming over SPI4 | `board_host.h`, a `lcd_delay_ms()` you provide |
| `host/bsp_host.[ch]` | Clock, GPIO, SPI4, Timer A (backlight, LED, buzzer), USART1/USART2, USB pins, input-voltage ADC, boot request, watchdog feed | HC32F460 DDL 2.2.1 (builds in `screen_fw/`) |
| `slave/board_slave.h` | Power board (HC32F030): pins, PWM slot map with pins, mux, LED matrix, memory map | none |
| `slave/slave_measure.h` | Measurement math: battery voltage, signed current, input voltage, NTC temperature, internal resistance, charge/discharge regulation steps (see `docs/measurement_and_control.md`) | none |
| (docs) | Talking to the stock power board firmware from your screen firmware: `docs/power_board_protocol.md` (framing in `src/common/link_protocol.[ch]`) | – |
| `slave/slave_calib.h` | Factory calibration block at flash `0xFC00`: layout, checksum, clamp, loader (see `docs/calibration_readout.md`) | none |
| `slave/bsp_slave.[ch]` | Clock, safe power-off state, GPIO, slot LED matrix scan, 16 PWM outputs, UART0, ADC pins | HDSC HC32F030 DDL |

## What is exact and what you must check

- **Exact:**
  - pin numbers, port functions and AF numbers;
  - peripheral units;
  - clock factors, PWM periods, start values;
  - LCD register accesses and init sequence;
  - the slot → timer-output map.

  All of these are copied from call arguments in the vendor binary and checked in the disassembly.
- **Written by hand on top of those values:**
  - the DDL struct field names and enum names in `bsp_host.c` / `bsp_slave.c`;
  - some output-polarity settings for the timers.

  `bsp_host.c` compiles against HC32F460 DDL 2.2.1 (`screen_fw/`); it has not run on the board yet. `bsp_slave.c` was **not compiled**: expect to fix names against your HC32F030 DDL version. The values are what matter.
- **Resolved from the HDSC datasheets** (and cross-checked against the code):
  - every PWM pin on both boards (backlight PB12, status LED PB3, buzzer PB1; full slot table in `docs/hardware.md` 2.3);
  - the slot LEDs: a 4 × 4 scanned matrix, driven by `SBSP_LedSet()` / `SBSP_LedScan()`.
- **Still open** (`docs/hardware.md` section 4): which LED colour is bit 0/bit 1.

`lcd_st7789.c` does not use the DDL at all: it writes the same SPI4 and port B registers the vendor code writes. It is the most direct starting point for your GUI.

## Getting the DDLs

- Host (DT52048, HC32F460-compatible): HDSC/XHSC **HC32F460** DDL. The vendor used the early `hc32f46x_ddl` (file names `hc32f46x_*.c`). The PlatformIO project `screen_fw/` pulls DDL 2.2.1 automatically, and the host BSP compiles against it.
- Slave: HDSC **HC32F030** DDL (`gpio.c`, `bt.c`, `adt.c`, `timer3.c`, `uart.c`, `dmac.c`, `wdt.c`).

Both are published by XHSC (formerly HDSC) on its website and in the Keil device family packs (`HDSC.HC32F460`, `HDSC.HC32F030`).

## Before running your own code

1. **Keep the bootloaders.**
   - Host app starts at `0x6000`; slave app at `0x3800`.
   - Link your images there and leave the first 24 KB / 14 KB alone.
   - Then a broken app can still be replaced: the host over USB, the slave by the host over the link (`docs/hardware.md` 1.7, 2.5).
2. **Keep SWD on the host.**
   - The vendor app disables SWD and uses PA13/PA14 as USART1.
   - Call `BSP_GpioInit(1)` and do not call `BSP_PcUartInit()` while debugging.
3. **Power board first moves.**
   - Run `SBSP_PowerSafeState()` before anything else.
   - Run `SBSP_PwmInit()`, which leaves every stage off.
   - Verify on the board, with no cells and a scope, that "off" is really off before enabling `SBSP_MainPower(1)`.
   - The charge PWM is inverted: 4800 = off.
4. **Implement fast trips** that cut main power from an interrupt: input under-voltage, as the vendor does, and over-current, which the vendor firmware lacks (`docs/hardware.md` section 3). Never run a fixed charge duty without the current and voltage loop.
5. **Packaging your image for ISD Go.** Use `tools/fwd_tool.py encrypt` to wrap a plain image. The bootloader's acceptance checks (version, checksum) have not been analysed. Test recovery over SWD before relying on the USB update path.
