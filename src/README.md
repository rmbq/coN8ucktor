# ISDT N Series charger firmware 2.2.0.4: reconstructed source

This is a reconstruction of the firmware that ISD Go installs on the N Series charger (N8/N16/N24) with the current hardware: the `NXHOSTP` file, version 2.2.0.4. It was rebuilt from Ghidra 12.2 analysis of the decrypted images. It is not the vendor's original source.

The earlier analysis of the `NXHOST` 1.0.0.12 file is kept in `legacy/nx_1.0.0.12/`. That file is for an older hardware generation with GigaDevice MCUs, and it does not run on this unit.

## Which firmware file

ISD Go (`SCU/Form_Update.cs`) downloads `https://www.isdt.co/down/firmwares/firmwareDownloadList.json` and picks the entry whose `model` equals the device name the charger reports. The list has three N Series entries (copy in `firmware/firmwareDownloadList.json`):

| model | version | URL | Hardware |
|---|---|---|---|
| `NXHOST` | 1.0.0.12 | `/down/firmwares/nx/Firmware.fwd` | GD32 host + GD32F3x0 power board (legacy) |
| `NX` | 1.2.0.2 | `/down/firmwares/nxx/Firmware.fwd` | not analysed |
| `NXHOSTP` | 2.2.0.4 | `/down/firmwares/nxxp/Firmware.fwd` | HC32F460 host + HC32F030 power board (this tree) |

The unit examined reports `NXHOSTP`. After the update its About screen shows OS 2.2.0.4 (host) and 1.2.0.7 (power board), matching the two info tables below.

## What is in the file

| Item | Value | Evidence |
|---|---|---|
| Container | 32-byte header, then XOR-stream payload | `tools/fwd_tool.py` (decrypt and re-encrypt are byte-identical) |
| Header | key1 `0x15F7F8F4`, key2 `0x477EC717`, app offset `0x00006000`, app size `0x3C300` | `fwd_tool.py info` |
| Host image | `NXHOSTP` HW 1.0.1.0, SW 2.2.0.4, `0x00006000`, region `0x74000` | info table at `0x00036E50` |
| Slave image | `NXSLAVEP` HW 1.0.0.2, SW 1.2.0.7, linked `0x00003800`, region `0xB000`, image 0x8300 bytes | info table at `0x00042234`; stored at host `0x0003A000` |
| Build paths | `D:\N8_16_24\Software\Host\App\driver\src\hc32f46x_*.c`, `D:\N8_16_24\Software\Slave\App\Peripherals\src\*.c` | assert strings |

## Hardware

| Board | Silkscreen | MCU | Firmware |
|---|---|---|---|
| Screen + USB | `NxHost V1.0.0.6` | `DT52048 DD02` (LQFP48) = HDSC **HC32F460**, Cortex-M4F | `NXHOSTP` |
| Power, 8 channels | `NXSla…` | HDSC **HC32F030J8TA**, Cortex-M0+, 64 KB flash, 8 KB RAM | `NXSLAVEP` |

Evidence for the host MCU:

- HDSC driver library paths (`hc32f46x_gpio.c`, `hc32f46x_clk.c`, `hc32f46x_usart.c`, ...).
- Flash from address 0; initial stack `0x1FFFD6B0` in the HC32F460 SRAM (`0x1FFF8000`..).
- 160-entry vector table; interrupts routed with `enIrqRegistration` (INTSEL), as on the HC32F460.
- Boot request magic kept in retention SRAM at `0x200F0000`.
- `SystemInit` enables the FPU (Cortex-M4F).

Evidence for the slave MCU:

- HDSC HC32F030 DDL (`Peripherals/src/uart.c`, `dmac.c`, `bt.c`, `wdt.c`) with its assert strings.
- Initial stack `0x200008E0` (fits 8 KB RAM); flash from address 0; Thumb-1 code.
- 48-entry vector table that matches the HC32F030 interrupt list (UART0/1, TIM0..6, ADC, VC0/1, LVD).

Other chips: WCH CH224K (USB-PD sink) and CH442E (analog switch), EG393 comparator on the screen board; Runic RS2251 8:1 mux, UTC LM224 op-amps, 0.1 Ω shunts and per-channel buck inductors on the power board.

## Software architecture (host, HC32F460)

```
Reset_Handler 0x36FC0 -> SystemInit (FPU on) -> __rt_entry -> main 0x21B12
  main: SystemClock_Init (XTAL + MPLL), xTaskCreateStatic("Start Task", 300, prio 1), scheduler
  StartTask: Board_Init, App_CreateTasks, then every 10 ms:
             PcLink_Poll (USB HID) and the status LED (solid or breathing)
  ADC Task  (0x80, prio 5): input voltage, one-time input power limit (10/18/36 W)
  GUI Task  (600,  prio 2): emWin UI, screens, keys; saves settings when changed
  User Task (200,  prio 4): every 2 ms: PC UART link, SlaveUpdate_Process, watchdog
```

- RTOS: FreeRTOS V10, ARM_CM4F port, static allocation, `configASSERT` on, BASEPRI 0x50 (`core/FreeRTOSConfig.h`).
- GUI: SEGGER emWin, display driver `Drv_*` over SPI (`Lcd_*`, ST7789-style command set).
- USB: HDSC USB-FS device library (`USBD_*`, `DCD_*`, `USB_OTG_*`), HID class, 64-byte reports.
- Settings: stored in flash at `0x7A000` / `0x7C000` (0x40-byte records).

Changes from 1.0.0.12 that affect behaviour:

- Different MCUs and driver library; same task structure, command set and slave-update state machine.
- The host ADC measures only the input voltage. 6.0–10.0 V selects 18 W, 10.0–13.0 V selects 36 W (or 18 W when a settings option is 1), anything else 10 W. On single-board units the decision is made once, after the input rises above 7 V or 40 s pass.
- The boot request (cmd `F0 AC`, magic `0x1234`; reboot `0x5678`) is written to retention SRAM, not backup registers.

## Link protocol and commands

Unchanged from 1.0.0.12 and identical to ISD Go `SmartLink.cs`:

```
AA  (src<<4|dst)  len  cmd data...  sum8      ; 0xAA inside a frame is doubled
```

Addresses: PC = 1, host = 2, slaves = 3/4/5, broadcast = 0. `tests/test_link.c` checks `src/common/link_protocol.c` against ISD Go framing.

PC commands (host; reply = request + 1), on USB HID and the PC UART:

| Cmd | Meaning |
|---|---|
| 00 | Test link, returns `NXHOSTP` |
| AC | Set 6-byte serial |
| C0 | Rename device |
| C2 `'Z'` | Set option, then reboot |
| C8 | 96-bit unique ID |
| DE | Channel status block |
| E0 | Device + bootloader info (`NXHOSTP`, app SW 2.2.0.4) |
| EE | Factory word |
| F0 AC | Reboot into the bootloader (magic 0x1234) |
| FC | Reply only; the reset path checks 0xAC (magic 0x5678) |
| FE | GUI query |

Slave commands (power board; reply = request + 1): `00` ping, `AC` serial, `D0` release address, `D2 addr` take address (daisy chain), `D4` power budget in / channel status out, `E0` info (`NXSLAVEP`, SW 1.2.0.7), `F0` outputs off and reboot into the bootloader, `FE` self-test.

Slave update (host): handshake, broadcast `D0`, discover with `D2`, compare each slave's SW version with the embedded NXSLAVEP image, and if any differ: `F0`, `F2` erase `0x3800`/`0xB000`, `F4` 128-byte writes, `F6` 32-bit word-sum verify, `FC CA` reboot. This is the "updating slave" screen seen during an ISD Go update.

## Software architecture (slave, HC32F030)

Bare-metal C, same structure as the GD32 version:

```
main 0x8F68: Board_Init (clock, watchdog, PWM, calibration, settings, GPIO, ADC, UART0)
  App_InitChannels, PowerHw_Init, SysTick 1 ms
  super-loop: ADC block ready -> Adc_Process
              1 ms   -> HostLink_PollRx (UART0 + DMA)
              10 ms  -> PowerHw_Task10ms, SelfTest_Process
              100 ms -> ChannelGroup_Process100ms
```

## Directory layout

| Path | Contents |
|---|---|
| `common/fw_info.h` | `.fwd` header, info table, flash map, boot magic |
| `common/link_protocol.[ch]` | Frame encoder/parser (plain C, tested) |
| `host/core/main.c`, `host/core/FreeRTOSConfig.h` | Hand-reconstructed tasks and kernel configuration |
| `host/adc/adc_task.c` | Input voltage and input power limit |
| `host/comm/pc_commands.c` | PC command handling |
| `host/comm/slave_update.c` | Slave discovery, polling and reflashing |
| `host/startup/vectors.c`, `slave/startup/vectors.c` | Vector tables with handler names |
| `host/generated/**` | Ghidra pseudocode of all 1465 host functions, by subsystem |
| `slave/generated/**` | Ghidra pseudocode of all 339 slave functions, by subsystem |
| `bsp/` | Board-support layer for your own firmware (pins, clocks, LCD driver, PWM map); see `bsp/README.md` |
| `../docs/hardware.md` | Hardware reference for both boards, with the source of every value |

## How the names were produced and how certain they are

Every function in both images has a name (`analysis/host/names_all.tsv`, `analysis/slave/names_all.tsv`).

| Source | Host | Slave | Certainty |
|---|---|---|---|
| Carried over from the 1.0.0.12 analysis (`tools/match_functions.py`, `tools/gapfill_names.py`) | 551 | 89 | Exact-body matches are certain; fuzzy and gap-fill matches were spot-checked |
| Read and named by hand (HDSC DDL from assert line numbers, USB library, FreeRTOS, app) | ~300 | ~150 | DDL/USB/RTOS names certain where an assert or string confirms; "(inferred)" marks names from file order |
| Interrupt handlers from the vector table | 144 | 30 | Host: `IRQnnn_Handler` (INTSEL-routed, so the slot does not fix the peripheral) |
| Compiler fragments (`tools/name_fragments.py`) | 469 | 69 | Named by kind and caller: `<Owner>_frag_<addr>`, `nop_`, `lit_`, `assert_` |

The Keil build outlines code heavily, so about a third of the functions are small shared fragments with no source-level name.

Library names (FreeRTOS, emWin, HDSC DDL, USB device library, Keil runtime) follow those libraries' conventions; application names describe observed behaviour and are inferred.

Only `common/` and `host/comm/` were compile-checked (host gcc, no warnings). The generated files are Ghidra output and do not compile as they are.

## Reproduce

```
python tools/fwd_tool.py decrypt firmware/nxxp_2.2.0.4/Firmware.fwd Firmware_decrypted.bin
python tools/fwd_tool.py split Firmware_decrypted.bin extracted
analyzeHeadless <proj> fw2 -import extracted/NXHOSTP_host_0x00006000.bin \
    -processor ARM:LE:32:Cortex -loader BinaryLoader -loader-baseAddr 0x6000 \
    -scriptPath tools/ghidra -preScript PrepCortexM.java 160 \
    SRAM:0x1FFF8000:0x2F000 RAM_RET:0x200F0000:0x1000 PERIPH:0x40000000:0x100000 \
    BITBAND:0x42000000:0x2000000 PPB:0xE0000000:0x100000 \
    -postScript ApplyFixups.java analysis/host/extra_entries.txt analysis/host/names_all.tsv \
    -postScript DumpAll.java analysis/host
python tools/split_by_name.py host analysis/host/all.c src/host/generated
```

For the slave use base `0x3800`, vector count 48 and `RAM:0x20000000:0x2000 PERIPH:0x40000000:0x30000 PPB:0xE0000000:0x100000`.
