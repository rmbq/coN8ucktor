# conDUCKtor mini firmware: reconstructed source

This is a reconstruction of `Firmware.fwd`, the ISDT N8/N16/N24 charger firmware delivered by the ISD Go updater. It was rebuilt from Ghidra 12.2 analysis of the decrypted image. It is not the vendor's original source.

## What is in the file

| Item | Value | Evidence |
|---|---|---|
| Container | 32-byte header, then a XOR-stream-encrypted payload | `ISD Go/SCU/Form_Update.cs`, `tools/fwd_tool.py` (round-trip verified) |
| Load address | `0x08004000` (16 KiB bootloader below, not in the file) | header `AppStorageOffset`, vector table |
| Host image | `NXHOST` HW 1.0.1.0, SW 1.0.0.12, `0x08004000`–`0x08036800` | info table at `0x0802FF84` |
| Slave image | `NXSLAVE` HW 1.0.0.2, SW 1.0.0.8, linked `0x08002800`, size 0xD000 | info table at `0x0803DFE4`; stored at host `0x08036800` |
| Build path | `E:\ISDT_Work_New\N8_16_24\Software\Host\App\` | assert strings |

### Host MCU

- The code is built with STM32F10x StdPeriph V3.5.0 (high-density peripheral set: TIM8, ADC3, DAC, DMA2) for a Cortex-M3.
- The clock setup suggests a GigaDevice GD32F10x/F30x-class part rather than a genuine STM32F103:
  - `SetSysClock` programs HSE/2 × 16, and SysTick reloads 95999. That gives 96 MHz with a 12 MHz crystal, which is above the STM32F103's 72 MHz limit.
  - `RCC_CFGR` bits 22–23 are set to `11`, which is the GD32 USB prescaler /2 (48 MHz USB).
- This conclusion is inferred, not confirmed.
- On the actual screen board the only MCU is marked `DT52048 DD02` (LQFP48), a custom marking. The image's needs point to a GD32F303CC or a compatible part:
  - about 250 KB of flash (bootloader plus `0x3A800` app); the GD32F303CC has 256 KB;
  - about 46 KB of RAM (globals up to `0x2000B6C4`); it has 48 KB, while an STM32F103C8/CB has only 20 KB;
  - USB, DAC, 96 MHz and the GD32F30x USB prescaler bits all fit.

### Slave MCU

- GigaDevice GD32F3x0 (Cortex-M4), built with the GD32F3x0 firmware library. Evidence:
  - `rcu_periph_clock_enable(0x511)` is the GD32 `RCU_GPIOA` encoding: AHBEN offset 0x14, bit 17.
  - `gpio_mode_set(port, mode, pull, pin)` and `gpio_output_options_set(port, otype, speed, pin)` use the GD32 signatures.
  - Memory map: GPIO at `0x48000000`, CRC unit, FWDGT at `0x40003000`.
- The exact variant (GD32F330/F350) is not determined.
- Clock: IRC8M/2 × 12 = 48 MHz.
- Flash: 10 KiB bootloader, app at `0x08002800`.

## Hardware identified from board photos

The firmware file is the official one from `https://www.isdt.co/down/firmwares/nx/Firmware.fwd`. The unit examined has two boards, connected by a 7-wire cable.

| Board | Silkscreen | MCU | Other chips |
|---|---|---|---|
| Screen + USB | `NxHost V1.0.0.6`, `B20211104`, `NO:307NXHGS0.5` | `DT52048 DD02` (LQFP48), likely a relabelled GD32F303CC; runs `NXHOST` | WCH CH224K (USB-PD sink), WCH CH442E (analog switch, likely USB data lines), EG393 (dual comparator, likely input detection), SS54 + 4.7 µH buck input supply, 3 white backlight LEDs, buzzer, USB-C, 4-pin and 5-pin headers |
| Power (8 channels) | `NXSla…`, `B2021090B`, `307NXSLA063` | HDSC HC32F030J8TA (Cortex-M0+, LQFP48, 64 KB flash, 8 KB RAM), date code `241116` | Runic RS2251 (8:1 analog mux), UTC LM224 (quad op-amp), 0.1 Ω shunts (`R100`), 4.7 µH inductors per channel, 5-pin header next to the MCU |

### The power board does not match the NXSLAVE image

The `NXSLAVE` image cannot run on the HC32F030:

- it uses Cortex-M3/M4 instructions (`sdiv`, 32-bit `ldr.w`), which the Cortex-M0+ does not have;
- it is linked at `0x08002800` and uses GD32F3x0 peripheral addresses (GPIO `0x48000000`); the HC32F030 has flash at `0x00000000` and GPIO at `0x40020C00`.

The board design still matches what the slave code drives: 8 channels, an 8:1 mux on 3 select lines (`AnalogMux_Select`), op-amp current sensing and per-channel buck PWM.

The most likely explanation (inferred) is a later cost-down revision: the board layout dates from 2021, while the HC32F030 date code points to late 2024. ISDT would run ported HC32 firmware on these boards, while the downloadable file still carries the GD32 slave image for earlier units.

How the host treats such a board (from `SlaveUpdate_Evaluate`, not tested):

- It reflashes a slave only when the slave reports bootloader mode or a software version different from the embedded 1.0.0.8. It never checks the chip type.
- An HC32 slave reporting 1.0.0.8 is left alone, so the official update would work on these units.
- An HC32 slave reporting another version would receive the GD32 image. Its bootloader would most likely refuse the erase at `0x08002800`, and the host would cycle between "updating" and re-discovery.

The HC32F030 firmware is not in this file. It can only be obtained by reading the chip over SWD (likely the 5-pin header), if read protection is off.

## Software architecture (host)

```
Reset_Handler -> SystemInit -> __main -> main
  main: NVIC_PriorityGroup_4, xTaskCreateStatic("Start Task", prio 3), vTaskStartScheduler
  StartTask: Board_Init, App_CreateTasks, Board_DetectModel, then every 10 ms:
             PcLink_Poll (USB HID) and status LED (solid or breathing)
  ADC Task  (prio 11->9): averages of 10 ADC1 scans (7 channels) -> mV, MCU temp
  User Task (prio 10->9): every 2 ms: PC serial link RX (USART1), SlaveUpdate_Process
                          (slave link on USART3), IWDG kick
  GUI Task  (prio 4):     SEGGER emWin UI, screens, keys, 8 UI languages
```

- RTOS: FreeRTOS V10.x, ARM_CM3 port, static allocation only (`core/FreeRTOSConfig.h`).
- GUI: SEGGER emWin (`GUI_Lock`, `WM_SendMessage`, `WM_SetFocus`, …).
- Third-party code: STM32 USB-FS device library (HID), and Keil MicroLIB (`memcpy`, `sprintf`).

### Link protocol

The same protocol is used PC↔host (USB HID, and USART1 as a second PC port) and host↔slave (USART3 + DMA):

```
AA  (src<<4|dst)  len  cmd data...  sum8      ; 0xAA inside a frame is doubled
```

- Addresses: PC = 1, host = 2, slaves = 3/4/5, broadcast = 0.
- This matches `ISD Go/SCU/SmartLink.cs`.
- `tests/test_link.c` checks the encoder and parser against frames built the way ISD Go builds them.

### PC commands (host app)

The reply code is always the request code + 1.

| Cmd | Meaning | Handler |
|---|---|---|
| 00 | Test link, returns `NXHOST` | `0x08012652` |
| AC | Set 6-byte serial (stored with 0xAA55) | `0x08012764` |
| C0 | Rename device | `0x080127B0` |
| C2 `'Z'` | Set option, then reboot | `0x080127E2` |
| C8 | 96-bit unique ID | `0x08012834` |
| DE | Channel status block | `0x08011A8A` |
| E0 | Device + bootloader info | `0x0801267A` |
| EE | Factory word | `0x08012730` |
| F0 AC | Reboot into bootloader (BKP magic 0x1234) | `0x08012882` |
| FC CA | Reply only; the reset path checks 0xAC (magic 0x5678) | `0x080128B6` |
| FE | GUI query | `0x0801AC8E` |

### Slave management (host)

1. Handshake.
2. Broadcast `D0`.
3. Discover slaves with `D2 <addr>` (reply `D3`).
4. Compare each slave's SW version with the embedded NXSLAVE image.
5. If any differ:
   1. `F0` (enter boot) to all slaves.
   2. `F2` erase `0x08002800`/0xD000.
   3. `F4` writes in 128-byte chunks.
   4. `F6` 32-bit word-sum verify.
   5. `FC CA` reboot.
   6. Host `NVIC_SystemReset`.
6. Otherwise, poll each slave with `D4` (reply `D5` = 8 channels of status).

The write loop sends 0xD000 bytes starting at `0x08036800`. Only 0x7A00 of those bytes are slave image; the rest come from host flash past the image, normally erased (0xFF).

## Software architecture (slave)

The slave is bare-metal C++ (no RTOS). Each slave board drives 8 charge channels.

```
Reset_Handler -> SystemInit -> __rt_entry (Keil scatter-load) -> main (0x08009D14)
  Board_Init: watchdog, PWM power stages, calibration, GPIO, ADC + DMA, USART0 host link
  App_InitChannels, PowerHw_Init, SysTick_Config(1 ms)
  super-loop:
    ADC block ready      -> Adc_Process          (filters, NTC temperatures, faults)
    every 1 ms           -> HostLink_PollRx      (USART0 RX DMA ring -> HostLink_HandleFrame)
    every 10 ms          -> PowerHw_Task10ms     (PWM regulation of all channels)
                            SelfTest_Process
    every 100 ms         -> ChannelGroup_Process100ms (jobs, power budget sharing)
    always               -> fwdgt_counter_reload
SysTick_Handler: tick counters, LED blink patterns, status outputs
DMA_Channel0_IRQHandler: ADC scan done, fast discharge over-current trip
```

| Layer | Functions | Notes |
|---|---|---|
| Channel job | `Channel_Process`, `Channel_ChargeStep`, `Charge_CCCV`, `Charge_Algorithm`, `Discharge_Regulate`, `Channel_CycleStep` | Charge, discharge, cycle and analyze jobs. Thermal derating at 50/56/61 °C. |
| Chemistry | `Chem_GetMaxVoltage`, `Chem_GetCutoffVoltage`, `Chem_VoltageToPercent`, `Charge_AutoChemistry`, `ChemDetect_*` | 10 types. Max voltages 4.20/4.35/4.20/3.65/4.20/1.90/1.68/1.55 V. Automatic Li-ion vs LiFePO4 decision. |
| Power stage | `PowerStage_*`, `PowerHw_*` | Per channel: buck PWM for charge, PWM load for discharge. Full scale 4800 counts on TIMER0/2/15/16. |
| Measurement | `Adc_*`, `Filter_*`, `Ntc_AdcToCelsius`, `AnalogMux_Select` | ADC scan via DMA, exponential filters, NTC table from -20 to 120 °C. |
| Storage | `Calib_*` (Q14 gains, ±20 % clamp), `Settings_*` / `FlashStore_*` (hardware CRC, 3 copies), `Eeprom_*` | Emulated EEPROM uses 1 KiB pages. |
| Self test | `SelfTest_*` | Factory test driven by host command `0xFE`. |
| Host link | `HostLink_HandleFrame`, `Link_*`, `Uart_*` | USART0 at 115200 baud with DMA. Same frame format as the host. |

### Slave commands

Replies use the request code + 1.

| Cmd | Meaning |
|---|---|
| 00 | Ping |
| AC | Store 6-byte serial (0xAA55 marker) |
| D0 | Release address; drive chain-out pin PA7 low |
| D2 `addr` | Take this address, only when chain-in pin PA12 is high and the slave has no address yet (daisy-chain enumeration). Replies `NXSLAVE` plus versions. |
| D4 | Host power budget and mode in; status of the 8 channels out |
| E0 | Bootloader info |
| F0 | All outputs off, then reboot into the bootloader (magic 0x1234) |
| FE | Self-test commands: `01` full test, `10`, `2n` charge channel n, `3n` discharge channel n |

## Directory layout

| Path | Contents |
|---|---|
| `common/fw_info.h` | `.fwd` header, image info table, flash map, boot magic |
| `common/link_protocol.[ch]` | Frame encoder/parser (plain C, tested) |
| `host/core/main.c` | `main`, Start/User/GUI tasks, task creation |
| `host/core/FreeRTOSConfig.h` | Recovered kernel configuration |
| `host/adc/adc_task.c` | ADC1 + DMA averaging, unit conversion |
| `host/comm/pc_commands.c` | USB HID command handling |
| `host/comm/slave_update.c` | Slave discovery, polling and reflashing state machine |
| `host/startup/vectors.c` | Host vector table with handler names |
| `host/generated/**` | Ghidra pseudocode of every host function (1101, all named), split into app, drivers, stdperiph, usb, storage, startup and third_party (FreeRTOS, emWin, libc) modules |
| `slave/startup/vectors.c` | Slave vector table with handler names |
| `slave/generated/**` | Ghidra pseudocode of every slave function (328, all named), split into channel, power, adc, storage, board, app, gd32f3x0 and startup modules |
| `ghidra_types.h` | Type aliases for reading the generated files |

## How much is reconstructed

- **Hand-reconstructed, readable C:** the boot path, the tasks, the ADC path, the link protocol, PC commands and slave management. Field offsets and constants come from the binary. Firmware quirks are kept and commented: the lost low byte in cmd `EE`, the `FC` reset check, and the duplicate byte in the slave info copy.
- **Host: every function named** (1090 entries in `analysis/host/names_all.tsv`: written by hand, except the STM32F10x IRQ stub names, which come from the vector table; Ghidra names thunks after their targets). The rest stays as pseudocode under these names: FreeRTOS, emWin (WM, memory devices, fonts, display driver), the StdPeriph drivers, the USB-FS library, the UI screens and the charger/menu logic.
  - StdPeriph names come from assert line numbers, register offsets and file order. Order-only names are marked "inferred from file order".
  - The Keil compiler outlines code into small fragments (`*_frag_*`, `*_lit_*`, `*_assert*`); these are named by kind.
  - emWin and UI names describe observed behavior and are inferred. emWin internals follow emWin naming conventions, but no emWin symbols or headers were available to confirm them.
- **Slave: every function named** (266 by hand in `analysis/slave/names.tsv`; thunks and handlers follow). Library and runtime names are certain. Application names describe observed behavior and are inferred. Examples: `Out_PA6_Set` names the pin because its purpose is unknown; the chemistry labels come from the voltage tables.
- **Module boundaries** come from string pools, peripheral usage and the names above (`tools/split_pseudocode.py`). Keil places object files contiguously, so the boundaries follow the original files closely but are not exact.
- **Not compilable as a whole:** the generated files are Ghidra output. Only `common/` and `host/comm/` were compile-checked, with host gcc.

## Reproduce

```
python tools/fwd_tool.py decrypt Firmware.fwd Firmware_decrypted.bin
python tools/fwd_tool.py split Firmware_decrypted.bin extracted
analyzeHeadless <proj> fw -import extracted/host_0x08004000.bin -processor ARM:LE:32:Cortex \
    -loader BinaryLoader -loader-baseAddr 0x08004000 -scriptPath tools/ghidra \
    -preScript PrepCortexM.java 77 -postScript ApplyFixups.java analysis/host/extra_entries.txt \
    analysis/host/names_all.tsv -postScript DumpAll.java analysis/host
python tools/split_pseudocode.py host analysis/host/all.c src/host
```

For the slave, use base `0x08002800` and a vector count of 90.
