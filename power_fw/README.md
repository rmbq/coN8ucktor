# power_fw: firmware for the power board

Custom firmware for the ISDT N Series power board: 8 battery slots, HDSC HC32F030J8TA (Cortex-M0+, 48 MHz, 64 KB flash, 8 KB RAM). It speaks the stock screen ↔ power board protocol unchanged (`../docs/power_board_protocol.md`), so both the stock screen firmware and `../screen_fw` can drive it. Inside it is our own code: it measures every slot and ends each charge and discharge from the measured voltage, current, temperature, capacity and time.

It follows the same approach as `screen_fw`: the pins and the hardware come from the analysis of the vendor firmware (`../docs/hardware.md` section 2), and a PC simulator runs the same application code against simulated cells.

**Status: not run on hardware yet.** Read "Before flashing" first.

## Project structure

| Path | Content |
|---|---|
| `src/app/` | Portable application, C99, built for the board and the simulator |
| `src/app/hal.h` | What the application needs from a platform (the contract between `app` and `board`/`sim`) |
| `src/app/config.h` | **Every threshold, limit and timing in one place**, each tagged with its source: vendor function, doc section, or own choice. The chemistry table is at the top. |
| `src/app/chem.[ch]` | Access to the chemistry table |
| `src/app/link.[ch]` | Stock protocol: `00`, `D0`/`D2` addressing and chain, `D4` → `D5`, `E0` → `E1`, `F0`; and our own `D6` → `D7` (per-slot jobs). `FE` and `AC` are never executed. |
| `src/app/measure.[ch]` | Filters, factory calibration, voltage, current, current zero, NTC temperatures, input voltage |
| `src/app/stage.[ch]` | Per-slot power stage, every 10 ms: battery detection, soft start, charge and discharge current loops, rest pauses (rest voltage and R_int), removal, protections |
| `src/app/job.[ch]` | Per-slot job, every 100 ms: tasks, auto start, auto chemistry, CC/CV and Ni end detection, discharge end, temperature and capacity stops, power budget, meters, LEDs |
| `src/app/app.[ch]` | Scheduler: `app_init()` and `app_poll()` |
| `src/board/` | HC32F030 target: `startup.c` (vector table, `VTOR` first), `main.c` (init order), `hal_board.c` (register-level HAL), `app_info.c` (image info table), `hc32f030_regs.h` |
| `src/sim/` | Simulator: `hal_sim.c` (8 slots, cell models, stages, ADC), `main_sim.c` (scenario runner) |
| `boards/hc32f030j8.json`, `ld/hc32f030_app.ld` | Board definition and linker script: application at `0x3800`, at most `0xB000` bytes |
| `scripts/vendor_header.py` | Post-build: info table address into vector slots 7–10, `firmware_padded.bin` (0xFF padding to `0xB000`), prints the `F6` verify sum, `firmware_standalone.bin` (boot stub at `0x0` + image at `0x3800`, for an erased chip) |
| `scripts/cmsis_include.py` | Adds the CMSIS core headers needed by the device header |
| `vendor/hdsc_hc32f030_pack/` | HDSC device pack `HDSC.HC32F030` 1.0.1 (Keil), unmodified: register header `HC32F030J8TA.h`, startup, SVD, flash algorithm |

Shared code from the repository: `../src/common` (link framing, `link_protocol.c`), and the header-only measurement and calibration math in `../src/bsp/slave` (`slave_measure.h`, `slave_calib.h`, `board_slave.h`).

## Toolchain

PlatformIO has no HC32F030 platform. The `power` environment uses the installed `ststm32` platform only for its arm-none-eabi toolchain and its bare-metal build, with our own board file, startup code and linker script. No framework is used. Register names and addresses come from the HDSC device header; the values written into them come from the vendor firmware (`PowerHw_PwmInit`, `HostUart_Init`, `Adc_Init`, …), each one commented in `hal_board.c`.

Pinned: `ststm32@20.0.0` and `toolchain-gccarmnoneeabi@1.120301.0` (GCC 12.3.1).

## Build and simulate

```
pio run -e power        # board image: .pio/build/power/firmware.bin and firmware_padded.bin
pio run -e sim          # simulator
.pio/build/sim/program.exe              # every scenario; exit code 0 = all passed
.pio/build/sim/program.exe --verbose li # traces, scenarios whose name contains "li"
.pio/build/sim/program.exe --board-sense # slot voltage reads 0 with the stage off (PA6 low only; no effect with CFG_SENSE_PA6)
.pio/build/sim_nobl/program.exe --diode  # first board: series diode, PA6 moves the sense to the cell side
```

**Detect-only build** (`pio run -e power_detect`, simulator `sim_detect`), for the first tests on hardware: batteries are found and reported exactly as in `power`, but no charge or discharge job is ever started, whatever the screen asks. On an erased board, flash `.pio/build/power_detect/firmware_standalone.bin`.

The scenarios cover the protocol (discovery, polling with the doc's example frame, `FE`/`AC` ignored, `F0`, task 5, out-of-range settings, per-slot jobs with `D6`, the cycle job, the target job), every charge type, discharges to cutoff, analysis and the other multi-phase tasks, task and current changes, battery removal (also on a noisy slot, whose readings scatter and spike, as slot 7 of the first board), and the protections: over-temperature, capacity limit, fast over-current trip, current-zero rejection, voltage ceiling with a stuck current sensor, open NTC, input under-voltage (slow and fast), link loss and ADC stall. They also check the peak true current and the peak terminal voltage.

## Behaviour

The `D4` settings are global per board, as in the stock protocol: one task, one battery type and one current for all 8 slots. A slot starts by itself 500 ms after a battery is detected.

**Per-slot jobs** (`D6`, our own extension, `../docs/power_board_protocol.md` section 11; advertised in `D3` byte 23): the screen can give one slot its own job: task, battery type, charge target (Li types and NiZn), −ΔV and a capacity cut-off for Ni charges (finish code 6 when reached; the voltage stop of every Ni charge, slot job or `D4`, is 1.65 V instead of the type's 1.55 V, checked on the rest voltage), discharge cut-off (0.8 V at the lowest, Ni types), charge current 0.1–1.5 A and discharge current 0.1–1.0 A. Such a slot ignores task, type and current of `D4`, and a `D4` task or type change does not abort it. A `D6` with the start flag stops what the slot runs and starts the new job 0.5 s later. A `D6` without it stores the values for the next job of that slot (next battery, or an idle slot that now has a job to run); a finished slot stays finished. A running job keeps the values it started with (they are copied at its start), except the currents: when task and type are the same as the running job's, it takes the new charge and discharge currents at once and goes on, as a `D4` current change does for the `D4` jobs. Task "none" keeps the slot idle. Task 6 is our own cycle job (`D6` only, `D3` byte 23 bit 1): a set number of cycles (1–100), each a discharge to the cut-off, a rest, a charge to the normal end, and a rest (0–3600 s each, set apart for after a charge and after a discharge); no rest after the last charge. Every phase runs to its end, and a fault in any phase ends the job with its finish code. `D5` bytes 34–37 report the cycle, the count and the capacity of the last discharge (`../docs/power_board_protocol.md` section 11). Task 7 is our own target job (`D6` only, `D3` byte 23 bit 2): it brings the cell to a set voltage and keeps it there, for storage or before a measurement. A cell above the target is discharged, one below is charged, with a current proportional to the distance (`CFG_TGT_*` in `src/app/config.h`); the decisions use the rest voltage of the pauses. Close to the target the stage holds the cell with its trickle of a few mA, so the reading is close to the open-circuit voltage, and a run starts again only after the voltage has settled for 60 s and is more than 15 mV away. The job never ends by itself; states 21 (moving) and 22 (at target). The allowed voltages per type are `CFG_SLOT_LIMIT_ROWS` in `src/app/config.h`; a Li or NiZn charge target is never above the type's normal value, and the Ni types take no charge target.

**Battery detection** (stock `PowerHw_ChannelStateMachine` states 1–3; the slot voltage sense reads nothing while both stages of a slot are off, found on the first board):
- An empty or unknown slot is probed: the charge stage is driven gently from about 0.6 V above the measured voltage, a little more every 10 ms (stock step). Above 4.5 V without current the slot is empty. The stage then stays off; the unloaded output keeps its voltage, and the next probe starts only when it falls below 4.4 V (a battery inserted, or slow decay). Own: the stock firmware keeps driving an empty slot; repeated short probes pumped the unloaded outputs to 7–10 V on the first board and were audible. At least 51 mA for 51 ms below 4.4 V is a battery.
- A found battery is held under a light drive, as the stock firmware does until its job starts 500 ms later; the screen gets its voltage. Own: the hold may last (no job in `power_detect`, or no settings from the screen), so the drive is trimmed to a trickle of 5–30 mA and backs off when the voltage rises 30 mV above where it was found. A pulled battery takes no current: the drive then rises, and 300 mV above the found voltage with no current counts as removed, within about half a second. The stock rule (4.5 V reached) is kept too.
- During a job, a pulled battery shows at the rest pause: the three readings at the end of it are a median, and the slot counts as open only when no two of them agree within 100 mV or the median moved 300 mV from the last rest voltage, so one bad reading cannot end a charge. The loaded voltage is the median of the last three readings before the filters, so a single spike does not reach the voltage ceilings (`CFG_V_DESPIKE`).

**Charge end:**
- **Li-Ion, LiHv, LiFePO4, NiZn:** pre-charge at 100 mA below the cutoff voltage, CC at the set current, CV at the charge target of the type. The voltage used for CC/CV is the rest voltage: as in the stock firmware, the stage switches off every 1.5 s, here for 40 ms (stock: 100 ms), and the cell voltage is read with no current. CV starts as soon as it reaches the target, and the charge ends when the CV current has dropped (finish code 1). The internal resistance is measured at every pause: R = (V_loaded − V_rest) / I from the last loaded reading before it. The value includes the slot contacts, as a tester's DC resistance does; it is shown from 5 s after the start, as in the stock firmware. The rest reading needs PA6 high (`CFG_SENSE_PA6`, the default): with PA6 low the sense sits on the stage side of a series diode and reads nothing with the stage off (see `docs/hardware.md`, "Calibration switch").
- **NiMH, NiCd, Eneloop:** CC. Ends on −ΔV (finish 2), flat voltage (finish 5) or a drop below the peak (finish 8). It never exceeds the charge maximum of the type.
- **Auto:** Li or Ni chosen from the measured voltage, as in the stock firmware. A cell between NiMH and Li voltage ends with finish code 9 here, where the stock firmware says code 1 ("Full"): nothing was charged.
- **Voltage too high at the start (own, finish code 9):** if the rest voltage when a charge starts is already at or above the charge target + 100 mV, the charge ends at once with code 9 and the screen shows "High V" instead of "Full". It means a wrong battery type or a faulty cell. The check runs once, before any current flows; a charge that has run still ends with code 1 on overvoltage.
- **All:** over-temperature stop at 61 °C for 5 s (finish 3), capacity limit (finish 4), temperature derating, input power budget.

**Discharge end:** at the cutoff voltage of the type, measured at the rest pauses, with the stock current taper near the end. There is also a guard on the loaded voltage, and an over-temperature stop at 66 °C.

**Change the voltages:** edit the `charge` and `cutoff` columns of `CFG_CHEM_ROWS` in `src/app/config.h`. For example, NiMH charged to 1500 mV and discharged to 1000 mV is a change in rows 6–9.

**Maximum charge current:** 1500 mA as in the stock firmware, but each slot is limited so that its over-current trip window (1650 mA, calibrated) fits below the current amplifier's saturation. With the measured current zero (about 1530 counts, not mid scale) and nominal gain that is about 1473 mA.

**Protections added over the stock firmware:**
- fast over-current trip in the ADC interrupt, set just below the point where the current amplifier saturates;
- slot fault on a saturated current reading, a rejected current zero, or drive with no current;
- over-current window computed in calibrated mA for each slot; when the factory current gain leaves too little room below the amplifier saturation, that slot's maximum charge current is lowered (shown in `D5`), instead of tripping;
- voltage ceiling while charging: the fast loaded voltage may not exceed the last 1.5 s sample + 150 mV + I × max(2 × R_int, 250 mΩ) (3 ticks), with a fixed backstop at the charge target + 500 mV for Li types and + 300 mV for Ni types (2 ticks), checked on the loaded voltage minus I × R_int (R_int capped at 600 mΩ, so the slot contact drop does not reach it); near the backstop the job lowers the current instead;
- a slot fault switches the slot off for 10 s and reports it as absent; `D5` byte 31 gives the reason of the last fault, the fault count and whether the slot is off for one now (`../docs/power_board_protocol.md` section 5.7);
- open NTC fault;
- soft start from the measured input and cell voltage (the stock firmware starts at a fixed 37.5 % duty);
- all stages off when the screen has not polled for 10 s or the ADC stops;
- fault handler that cuts main power and every stage;
- settings are never written to flash.

## Before flashing

1. **Back up the power board flash over SWD** (bootloader and factory calibration): `../docs/calibration_readout.md` section 3.
2. **Dump and analyse the bootloader**: `../docs/power_board_bootloader.md` section 7.
3. **Bench check on one board, no cells, main power supply current-limited, scope on the stage outputs:**
   - PD1 high (main power off) from reset;
   - every charge output off at compare 4800, every discharge output off at compare 0, on all three timer types (base timers, TIM3, advanced timers), and the pin level during the first milliseconds of start-up;
   - the current zero of every slot with both stages off (must be within 1530 ± 300 counts; the first board read 1507–1539), and the current at which the amplifier saturates;
   - the first-start current into a discharged 1.2 V cell at the lowest and highest input voltage.
   - then **one cell at 100–300 mA**, with a meter in series: compare the reported current with the meter on every slot (100 / 500 / 1000 mA). The firmware cannot detect a current channel that reads low (it trusts the factory gain); only the capacity limit backs it up. Raise to 1 A and several slots only after that.
4. **Load it through the stock update path** (`../docs/power_board_bootloader.md` sections 4 and 6), or over SWD with sector erase only, never chip erase. Keep `firmware_padded.bin` and the printed sum for the `F6` verify step.

**Erased boards (no vendor bootloader).** The power board MCU ships locked: SWD is off, and the HC32 ROM ISP loader (BOOT0, pin 44, high at reset; UART on PA13/PA14 or PA9/PA10, 9600 baud) reads back only zeros. Unlocking erases the whole chip, the vendor bootloader and the factory calibration included. On such a board, write `firmware_standalone.bin` from address 0. It holds a boot stub at `0x0` that jumps to the unchanged image at `0x3800`. Two ways:
- **Over SWD, once the chip is unlocked:** `pio run -e power_nobl -t upload` (or `power_detect_nobl`). It builds the image and runs `pyocd flash -t hc32f030 --base-address 0x0` on `firmware_standalone.bin` (`../tools/pio_pyocd_upload.py`), with sector erase, then resets the chip. Needs pyOCD from pip (`pip install pyocd`, looked up on the `PATH` or through the `PYOCD` environment variable) and any probe it drives, such as an ST-Link V2. With more than one probe connected, set `upload_port` to the probe's unique ID.
- **Through the HC32 ROM loader**, for example with [hc32flash](https://github.com/kicer/hc32flash): `python hc32flash.py -d HC32F030x8 -p COMx -u -w firmware_standalone.bin`. The firmware then runs with default calibration (the `D3` reply reports it as invalid), and the board can no longer be updated from the screen board: reflash it through the ROM loader, or over SWD, which works once the chip is unlocked. Release BOOT0 before the reset that should start the firmware.

**The stock screen firmware reflashes power boards with a different version.** This image reports version 0.2.2.0, so the stock screen firmware will overwrite it with the stock image at its next start. Use it with `../screen_fw`.

## Open points

These need the hardware:
- pin levels at the "off" compare values on each timer type, and while the pins are not yet switched to the timers;
- real current zero, amplifier saturation, stage resistance and current limit, and current-loop stability at low stage resistance;
- ADC settling after a mux switch;
- UART transmit timing;
- watchdog timeout (about 3.3 s, inferred);
- contact and wiring resistance: CC/CV now acts on the loaded voltage, so a high contact resistance ends the CC phase early (safe, slower);
- why the stock firmware keeps PA6 low in normal operation, although the slot voltage then reads nothing with the stage off while it relies on rest pauses (PA6 high fixes it here, see `docs/hardware.md`);
- bootloader: entry at power-on, and whether it needs the board address at RAM `0x200015E4` on multi-board units.
