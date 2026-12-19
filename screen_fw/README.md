# screen_fw: firmware for the screen board

Firmware for the ISDT N Series screen board (DT52048, HC32F460-compatible). It recreates the user interface of the ISDT N8 charger, as described in its instruction manual, drawn with the fonts and the colour palette of the conDUCKtor project. It controls up to three stock power boards over their serial protocol (`../docs/power_board_protocol.md`).

A PC simulator runs the same application code against simulated power boards, in an SDL3 window or headless from a script.

## Project structure

| Path | Content |
|---|---|
| `src/app/` | Portable application, C99, built for the board and the simulator |
| `src/app/app.[ch]` | Main loop: keys, power board client, settings sent to the boards, UI |
| `src/app/ui.[ch]` | Screens, menus, key handling, redraw of changed fields only |
| `src/app/pb_client.[ch]` | Power board discovery (D0/D2) and polling (D4/D5), stock timing; power board update (F0–FC) |
| `src/app/pb_image.[ch]` | The power board image embedded by `scripts/power_image.py` |
| `src/app/settings.[ch]` | Settings (including the linked job) and the option lists of the menu; keeps linked slots in step with the linked job |
| `src/app/slot_job.[ch]` | A job: values, ranges and defaults per battery type, as the slot job screen and the settings menu edit them |
| `src/app/history.[ch]` | Voltage curve of every slot |
| `src/app/slot_info.[ch]` | Status texts and colours of a slot |
| `src/app/input.[ch]` | UP / DOWN / FUNC: debounce, long press, auto repeat, run from the 1 kHz tick into an event queue |
| `src/app/gfx.[ch]`, `icons.h` | Drawing straight to the LCD (no frame buffer), icons |
| `src/app/fonts.[ch]`, `theme.h` | conDUCKtor fonts (supErphoniX2) and palette, ported to C |
| `src/app/hal.h` | What the application needs from a platform |
| `src/board/` | Board target: `main.c`, `hal_board.c` (HAL on `../src/bsp/host`), `keys_board.c` (key decoder and its debug record), `app_info.c` (vendor image info table) |
| `src/sim/` | Simulator: `hal_sim.c`, `pb_sim.c` (power boards and batteries), `main_sdl.c`, `main_headless.c` |
| `scripts/` | `power_image.py` (pre-build, embeds the power board image), `vendor_header.py` (post-build), `sdl3.py` (SDL3 paths), `bmp2png.py`, `screenshots.sim` |

Shared code from the repository comes in as PlatformIO libraries: `symlink://../src/bsp/host` (board support) and `symlink://../src/common` (link framing, `link_protocol.c` only, see its `library.json`).

## User interface

The N8 has three front panel keys: UP, DOWN and FUNC. FUNC short is "enter/confirm", FUNC long opens the settings. A FUNC long press is 0.5 s (stock: about 0.5 s); UP and DOWN repeat while held.

### Screens and keys

| Screen | Shows | UP / DOWN | FUNC short | FUNC long |
|---|---|---|---|---|
| Working screen | Slot bar (the 8 slots of one power board, the shown slot marked on the right), battery type, status, capacity (no state of charge: an estimate from the voltage has no meaning during a job), job time, V / A, internal resistance / temperature, voltage curve, energy / power / board temperature, input voltage / power limit, input power | previous / next slot | channel overview, or two beeps without it (Link slots Off, power_fw boards: the slot's job) | settings |
| Channel overview | All slots of all boards as tiles, 4 per row (N16/N24 "Overview of channel state"); opened from the working screen or the settings menu. Only built with `-D UI_CHANNEL_OVERVIEW` (off in the firmware environments, on in the simulator) | move the cursor | show that slot on the working screen (Link slots Off, power_fw boards: that slot's job) | settings |
| Slot job (Link slots Off) | Job, battery, charge target, −ΔV, cut-off, charge and discharge current (only the rows the job uses), Start, Back | previous / next row | edit the row; on Start: send the job | back to the working screen |
| Slot job, editing | `< value >` | change the value (numbers: UP = more) | confirm | cancel the edit |
| Settings | Item list with values; with Link slots On, the rows of the linked job after it | previous / next item | edit the value, or open the item | back to the working screen |
| Settings, editing | `< value >` | previous / next value (not applied yet) | confirm: apply and save | cancel |
| Self Check, About | Information | – | back to settings | back to settings |
| Reboot confirm | Cancel / Reboot buttons | choose | do it | cancel |
| Power board update confirm | Image version, each board's version, Cancel / Update buttons | choose | do it | cancel |
| Power board update | Phase, progress, boards, attempt, error | – | when finished: continue; when failed: retry | when finished or failed: back |

- Settings, edits and pages return to the working screen after 30 s without a key; an edit in progress is dropped.
- When a battery is inserted the working screen jumps to its slot and the charger beeps; a finished job beeps three times, a fault five times. When the power board switches a slot off after a stage fault (power_fw boards), the slot shows the fault and its reason ("Fault Vmax", "Fault OCP", ...) instead of "Empty" until the board tries it again.
- Standby (N8 manual): when no job runs and nothing happened for 5 minutes, the backlight drops to 5 %. A key, an inserted or a removed battery wakes it; the waking key does nothing else.
- Status LED: breathing while a job runs, on while finished batteries wait for removal, off otherwise.

### Link slots, linked job and slot jobs

**Link slots** is the first item of the settings menu. Default On, as on the stock charger.

- **On:** all slots run one shared job, the *linked job*. The menu shows its values as rows right after "Link slots", the same rows the slot job editor has (the table below, without Start and Back). Rows come and go with the job and the type: Charge with NiMH shows −dV peak and Capacity, Charge with Li-Ion shows Charge to. Task list: Charge, Discharge, Cycle (Cycle only while every online board takes it, see "Slot jobs"). A FUNC tap on a slot does not open a job screen: on the working screen it opens the channel overview, on the overview it returns to the working screen on that slot.
- **Off:** the job rows are hidden. Every slot has its own job, set by a FUNC tap on the slot (power_fw boards, below). In that editor the task list has no "Menu default" (there is no menu job to follow); "Stop" stays. A slot that has no job of its own yet starts from the linked job's values and runs them (D4).
- **Stock power boards** have no per-slot jobs. While one is online its slots always follow the settings (D4), so Link slots shows `On (stock PB)` and cannot be changed (FUNC beeps twice). If no online board takes per-slot jobs, the rows that D4 cannot carry (Charge to, −dV peak, Capacity, Cut-off, Cycles and the rests) are hidden: D4 has task, battery type and one current only. D4 has no Cycle or Target: a stored linked job Cycle or Target goes to such boards as Charge, and neither is offered while such a board is online.

Editing a job row: FUNC edits a working copy (UP / DOWN change it, the rows follow), FUNC short confirms, FUNC long cancels. A confirmed value is saved and sent at once; nothing is sent while it is being chosen.

What reaches the power boards:
- **D4 (every board, also stock ones):** task, battery type and current of the linked job (Cycle and Target as Charge). The current is the charge current, or the discharge current for the task Discharge. It changes only when a value is confirmed.
- **D6 (power_fw boards), while linked:** the linked job goes to every slot as its own job. A confirmed change of the task or the battery type is sent with the start flag: running and finished slots stop and start the new job 0.5 s later (like a D4 task change). Any other change (currents, voltages, −dV, capacity, cycles, rests) is sent without the start flag. Switching Link On sends the job to every slot without the start flag. Switching Off sends nothing: slots keep the job they have. A slot that shows up later (a board coming online, or after a screen restart) gets the linked job without the start flag, and the screen compares every slot's job with the linked one in each step.
- **What a D6 without the start flag does** (`power_fw/src/app/job.c`, `job_slot_config`): the power board stores the values and reports the new gen in `D5` `s[33]`. A running job of the same task and type takes the new charge and discharge currents at once and goes on. Its other values (voltages, −dV, capacity, cycles, rests) stay as the job started, because they are copied when the job starts. A finished slot stays finished. The new values are used by the slot's next job: the next battery in that slot, or a slot that is idle with a battery in and has now a job to run (it starts 0.5 s later). So a changed current applies to a running charge at once, a changed voltage only to the next job, and a changed task or type restarts the slot, because it is sent with the start flag.

**Slot jobs** (Link slots Off, `power_fw` on the power boards: it sets bit 0 of `D3` byte 23). A FUNC tap on the working screen, or on a tile of the overview, opens the job of that slot:

| Row | Values | Shown for |
|---|---|---|
| Job | Charge, Discharge, Cycle, Target, Stop (Cycle only on power boards with power_fw 0.2.2.0 or later: bit 1 of `D3` byte 23; Target with 0.2.3.0 or later: bit 2) | always |
| Battery | the types of the settings menu (Target: not Auto) | every job |
| Target | Li-Ion 3.100–4.200 V (default 3.800 V), LiHv 3.300–4.350 V (3.850 V), LiFePO4 2.900–3.650 V (3.300 V), NiZn 1.300–1.900 V (1.650 V), NiMH/NiCd 1.000–1.400 V (1.300 V); 10 mV steps | Target |
| Charge to | Li-Ion 3.600–4.200 V, LiHv 3.800–4.350 V, LiFePO4 3.200–3.650 V, NiZn 1.700–1.900 V; 10 mV steps | jobs with a charge, Li types and NiZn |
| −dV peak | 3–20 mV, default 10 mV | jobs with a charge, NiMH/NiCd and Auto |
| Capacity | Off, 100–5000 mAh, 100 mAh steps: the charge ends when this much went in (header "Full (mAh)") | jobs with a charge, NiMH/NiCd and Auto |
| Cut-off | Li-Ion 2.50–3.50 V, LiHv 2.80–3.60 V, LiFePO4 2.00–3.00 V (50 mV steps), NiZn 1.100–1.500 V, NiMH/NiCd 0.800–1.200 V (10 mV steps) | jobs with a discharge, not with Auto |
| Chg current | 0.10–1.50 A, 50 mA steps | jobs with a charge; Target: the most it charges with |
| Dis current | 0.10–1.00 A, 50 mA steps (the power board's limit) | jobs with a discharge; Target: the most it discharges with |
| Cycles | 1–100, default 3: discharge/charge pairs | Cycle |
| Chg rest | 0–3600 s, default 300 s: the rest after each charge (none after the last one) | Cycle |
| Dis rest | 0–3600 s, default 300 s: the rest after each discharge | Cycle |

Rests change in steps of 5 s up to 1 min, 30 s up to 10 min, then 60 s. The editor shows 9 rows; a Cycle job has more, and the list scrolls with the cursor.

- **Cycle** (task 6, power_fw's own, `D6` only): Cycles times discharge to the cut-off, rest, charge to the normal end of the type (−ΔV, CV end, capacity cut-off), rest; no rest after the last charge, so the job ends with a charged cell. Every phase runs to its end. The header shows the phase (`Discharge`, `Rest`, `Charge`, then `Cycled`); the info line below the curve shows the cycle and the capacity of the last discharge, `Cycle 2/3 dis 1890mAh`. A fault (over temperature, over capacity, voltage drop, a cell above the type's voltage) ends the whole job with its finish code.

- **Target** (task 7, power_fw's own, `D6` only): brings the cell to the Target voltage and keeps it there, for storage or to measure it at a known voltage. A cell above it is discharged, one below it is charged, with a current that gets smaller as the cell comes close (at most the Chg / Dis current). At the target the power board holds the cell with a trickle of a few mA, so the voltage shown is close to the voltage of the cell on its own; when it drifts more than 15 mV away (after settling for a minute), a small run brings it back. It never ends: the header shows `Target chg`, `Target dis` or `Target` while it moves the cell, then `At target` (pink). The capacity row is the net charge since the start (negative: the cell gave charge), the info line shows the target. Choosing Target with Auto sets NiMH; the Battery row skips Auto. A new Target voltage or new currents confirmed in the settings menu (Link On) apply to the running job at once. A cell that takes much more charge than its type holds without reaching the target ends the job as a fault (`Over cap.`).

- A NiMH or NiCd charge has no target voltage: it ends on −ΔV, flat voltage or the capacity cut-off. With the capacity Off, the power board's capacity limit of the type stays. As a backstop the power board also ends it when the rest voltage stays at 1.65 V for 5 s (slots that follow D4 too).
- A charge that starts with the cell above the type's voltage ends at once with finish code 9, "High V" (see "Slot tiles").
- The screen opens with the slot's job, or, if it has none, with the linked job.
- **Start** sends the job (`D6`, protocol doc section 11) with the start flag: the slot stops what it was doing and starts the new job 0.5 s later. It also restarts a finished slot with the same battery.
- The job stays with the slot: the next battery in that slot gets it too. **Stop** keeps the slot idle (header "Stopped").
- Slots with their own job ignore D4 and keep running when it changes.
- The screen keeps the jobs and sends them again after a power board restart. Each slot's own job is also stored with the settings (on Start, and for every slot when Link is switched Off), so after a restart of the screen or of the whole charger, with Link Off, every slot gets its stored job back without the start flag (a running job goes on; the stored one is the slot's next job). With Link On the slots get the linked job.

### Slot tiles (task colours)

Every tile shows the slot number on top and the job below it, in the slot bar and in the overview.

| Tile | Meaning |
|---|---|
| mint, `ch` | charging |
| azure, `ds` | discharging |
| `cy` | cycle job: azure while it discharges, mint while it charges, lavender while it rests |
| `tg` | target job: lavender while it moves the cell, pink once at the target |
| pink with a tick | finished, waits for removal |
| coral with `!` | charge stopped by a fault (over temperature, over capacity, voltage drop) |
| grey-pink with the tag of its job | battery present, job not started yet (`--`: Stop) |
| dark with dashes | no battery |

The header shows the end reason of a finished charge: `Full`, `Full -dV`, `Full flat`, `Full (mAh)`, `Over temp`, `Over cap.`, `V drop`, `High V` (finish codes, protocol doc 5.6). `High V` (finish code 9, power_fw) means the cell's voltage was already above what the chosen battery type can reach when the charge started, so it was never charged: wrong battery type or a faulty cell. It counts as a fault: the working screen shows `0mAh / Err` in the fault colour and the tile is coral with `!`.

### Menu tree

```
Settings
  Link slots         Off | On   (default On; "On (stock PB)" and fixed while a stock power board is online)
  -- only with Link slots On: the linked job, only the rows its task and type use --
  Job                Charge | Discharge | Cycle   (Cycle only while every online board takes it)
  Battery            Auto | NiMH | NiCd | Li-Ion | NiZn | LiFePO4 | LiHv   (no Eneloop: it is NiMH)
  Charge to          Li-Ion, LiHv, LiFePO4, NiZn
  -dV peak           NiMH, NiCd, Auto
  Capacity           NiMH, NiCd, Auto: Off | 100 ... 5000 mAh
  Cut-off            jobs with a discharge
  Chg current        0.10A ... 1.50A (50 mA steps), jobs with a charge
  Dis current        0.10A ... 1.00A (the power board caps discharge at 1.0A), jobs with a discharge
  Cycles             1 ... 100, Cycle
  Chg rest           0 ... 3600 s, Cycle
  Dis rest           0 ... 3600 s, Cycle
  --
  Channel overview   all slots of all boards (only with -D UI_CHANNEL_OVERVIEW)
  Input Power Limit  Auto (from the input voltage) | 18W
  Backlight          High | Medium | Low
  Buzzer             High | Medium | Low | Off   (no volume control: the level sets the beep length; default Off)
  Language           English
  Self Check         input, power limit, budget, boards, link counters, board versions, calibration, temperature
  About              firmware version and build, version of the embedded power board image
  Power board update     confirm screen, then the power boards are flashed with the embedded image
  Reboot to bootloader   confirm screen, then the screen board restarts into the vendor bootloader
  Back
```

- **Settings reach the power boards only when confirmed** (FUNC short in the edit). The power boards rewrite their settings flash on every change of task, type, current or budget, so nothing is sent while a value is being chosen.
- Changing task or battery type aborts the running jobs on every board (power board behaviour); batteries still inserted start again with the new settings. See "Link slots" for what a change of another value does.
- The linked job is global: with Link slots On it is every slot's job; with Off it is the job of the slots that have none of their own.
- The task Cycle is task code 6, power_fw's own; it reaches the power boards only in `D6` (protocol doc 11). The stock tasks Analysis, Activation and Charge with activation (codes 2–4) are not offered.
- The settings blob has version 7 (Cycle and its values); an older or invalid blob gives the defaults: Link On, Charge, NiMH (cut-off 0.900 V), 1.0 A charge and discharge, −dV 10 mV, capacity Off, 3 cycles, 300 s rests.
- Self Check does not start the power board self-test (`FE` / task 5, protocol doc 9); it only shows what the screen board knows.
- Input power limit, like the stock firmware: 6.0–10.0 V input 18 W, 10.0–13.0 V 36 W (18 W with the 18W option), anything else 10 W. The band changes only after the voltage has been clearly inside another band (±150 mV) for 1 s, so the budget does not jitter. Budget per board = limit / boards − 500 mW.
- Self Check shows "fw bootloader" for a power board that answers from its bootloader. Such a board is not polled; the others are.
- **Settings persistence:** the settings (menu values, the linked job and every slot's own job) are stored in the flash sector at `0x7A000` (8 KB, the stock settings page) as a log of records (`hal_board.c`). Each change appends one record and the last one is in force; the sector is erased only when full (about 22 saves per erase), and an unchanged record is not written again. A save cut short by a reset is ignored: the previous settings, or the defaults, are used. The sector is outside the application area, so a firmware update keeps the settings unless the record layout changes (`SETTINGS_VER` in `settings.c`), which brings back the defaults. The simulator keeps them in RAM (they survive its simulated reboot, `restart` and `powercycle`).

## Power board update

The firmware carries a power board image and flashes it through the vendor bootloader of the power boards, over the normal link. The sequence is the one of the stock screen firmware (`../docs/power_board_bootloader.md` section 4, `src/app/pb_client.c`):

1. `F0` broadcast: every board turns its outputs off and resets into its bootloader. After 1 s the boards are discovered again (`D0`, `D2`). `F0` is repeated, up to 10 times, until every board answers `D3` from its bootloader (byte 1 = 0).
2. To each board in turn: `F2` erase `0x3800`, size `0xB000` (5 s timeout).
3. `F4`: 352 pages of 128 bytes. Each page goes to every board before the next page (200 ms timeout per frame).
4. To each board: `F6` verify with the 32-bit sum of the image words (500 ms), then `FC CA` start (500 ms).
5. The boards are discovered again. The update is done when every board runs the image's version.

It differs from the stock firmware in these points:
- **It never starts because a version differs.** It starts from the menu ("Power board update", confirm screen), or by itself once after start-up when a board answers from its bootloader (an update that was cut off).
- A failed erase, write or verify is retried from step 2, in 3 attempts in all. After that the update stops and shows the error; FUNC retries. The stock firmware retries for ever.
- After `FC` the screen board does not reset itself. It checks the versions instead (step 5).

While the update runs, its screen comes up by itself and no key leaves it. Running jobs stop, because the boards reset. With the simulated boards an update of 2 boards takes about 3 s of simulated time. On the board it is slower: one `F4` frame takes 12 ms at 115200 baud, plus the board's flash write.

**The image** is the padded build of `../power_fw`: `power_fw/.pio/build/power/firmware_padded.bin`, exactly `0xB000` bytes. `scripts/power_image.py` checks it like the stock firmware checks its copy (vector slot 7 points at the info table, magic `0xAA55CC33`, base `0x3800`, size `0xB000`) and embeds it as a C array (`$BUILD_DIR/gen/power_image_data.h`, about 45 KB of flash). **Build `power_fw` first.** Without the file the build goes on, prints a warning, and the menu item says "No image in this build". Another file can be set with `custom_power_image` in `platformio.ini`, or `none`.

**Before the first update on real boards**, follow `../docs/power_board_bootloader.md` sections 5–6: SWD backup of the power board flash (calibration at `0xFC00`), SWD probe connected. The bootloader itself is not analysed. Its `D3` reply, its reply source address and its `F3`/`F5`/`F7` layouts are known only from what the stock screen firmware reads.

## Toolchain

- PlatformIO Core 6.x (VS Code extension or CLI).
- Platform `hc32f46x` 1.1.1 and framework `framework-hc32f46x-ddl` 2.2.1 by shadow578, pinned in `platformio.ini`. This is HDSC's HC32F460 driver library (DDL 2.2) packaged for PlatformIO.
- GCC ARM 12.3 (installed by PlatformIO).
- Simulator: a native gcc on the PATH (MinGW-w64 on Windows) and, for the window, the SDL3 MinGW development package with the `SDL3_DIR` environment variable pointing at it.

Build:

```
cd power_fw
pio run -e power           # power board image, embedded by the screen build
cd ../screen_fw
pio run -e screen          # board firmware
pio run -e sim             # simulator with a window (SDL3)
pio run -e sim_headless    # simulator without a window
```

The board build prints `vendor_header.py: vector slots 7..10 = 0x....`. That step writes the address of the image info table into the vector table, as the stock firmware does (section "Image layout").

## Simulator

Run `.pio/build/sim/program.exe` from `screen_fw` (SDL3.dll is copied next to it). The window shows the LCD at 2x; the backlight level dims it. The simulated power boards answer the real protocol, so discovery, polling, settings and job states go through the same code as on the board. Every settings flash write of a simulated board is logged on stderr. The simulated boards start with the stock application 1.2.0.7 and have a simulated bootloader (`F0`–`FC`, `src/sim/pb_sim.c`), so the power board update runs end to end; after it they report the version of the written image. They also take per-slot jobs (`D6`) as `power_fw` does, unless `pbstock` makes a board behave like the stock firmware; each job taken is logged on stderr.

| Key | Action |
|---|---|
| Up / Down | UP / DOWN keys |
| Enter or Space | FUNC key (hold for a long press) |
| 1–8 | insert / remove a battery in slot 1–8 of board 1 |
| Shift + 1–8 | the same on board 2; Ctrl + 1–8 on board 3 |
| + / − | battery model speed x1, x2, x5, x10, x30, x60, x120 |
| B | number of power boards 1 → 2 → 3 (they are rediscovered) |
| V | input voltage 5 → 9 → 12 → 15 → 20 V |
| H | overheat the battery in slot 1 (over-temperature stop) |
| S | screenshot `sim_out/shot_NNN.bmp` |
| Esc | quit |

An inserted battery has the chemistry the board is set to (Auto: NiMH) and a state of charge that depends on the slot. Battery model: open-circuit voltage curve per chemistry, internal resistance, CC/CV charge for Li types and NiZn (ends when the current falls to a tenth of the set current), constant current charge for Ni types (ends when full, "-dV"), discharge to the cut-off voltage, analysis / activation / Capacity Plus as phase sequences (D4), the cycle job with its rests (D6 task 6), the target job (D6 task 7, proportional current, at target within 5 mV), shared power budget, temperature, capacity / energy / time counters.

### Headless scripts

```
.pio/build/sim_headless/program.exe --script "wait 2000; key long; wait 500; screenshot sim_out/menu.bmp"
.pio/build/sim_headless/program.exe --script-file scripts/screenshots.sim
python scripts/bmp2png.py sim_out/*.bmp
```

Commands are separated by `;` or new lines; `#` starts a comment. The clock is virtual (one loop = 1 ms), so runs are repeatable.

| Command | Action |
|---|---|
| `wait MS` | run for MS milliseconds |
| `key up` / `key down` / `key func` | press and release a key (FUNC: short press) |
| `key short` / `key long` | FUNC short / long press (long: held 1 s) |
| `hold up\|down\|func MS` | hold a key for MS milliseconds |
| `insert N [CHEM] [SOC]` | battery in slot N (1–24); CHEM `nimh`, `nicd`, `eneloop`, `liion`, `lihv`, `lifepo4`, `nizn` |
| `remove N` | remove the battery from slot N |
| `hot N` | overheat the cell in slot N |
| `fault N REASON` | power stage fault in slot N (REASON 1–6 as `D5` byte 31): the slot is off and reads as absent for 10 s, then its job starts over |
| `speed X` | battery model speed, 1–120 |
| `boards N` | number of power boards, 1–3 |
| `vin MV` | input voltage in mV |
| `screenshot FILE` | save the screen as a 24-bit BMP |
| `status` | print time, backlight, LED, boards, speed |
| `pbboot N` | power board N (1–3) into its bootloader with an erased application, as after a cut-off update |
| `pbfail N [COUNT]` | the next COUNT (default 1) `F4` writes to board N fail |
| `pbstock N [0\|1]` | power board N (1–3) behaves like the stock firmware, without per-slot jobs (1, the default) or takes them again (0); the board is rediscovered |
| `pbinfo` | each simulated board (application version or bootloader) and the screen's update state |
| `restart` | restart the screen firmware; the power boards run on |
| `powercycle` | restart the screen and the power boards (batteries out), as after a power cut |
| `echo TEXT` | print TEXT |

`scripts/screenshots.sim` captures every screen into `sim_out/` (ignored by git).

## Board target

- `main()` sets `SCB->VTOR = 0x6000` before anything else, then `hal_board_init()`, `app_init()` and loops on `app_step()`.
- Time: 1 kHz SysTick (`SysTick_Handler` in `hal_board.c` overrides the DDL's weak one).
- LCD: drawn directly, glyph by glyph and field by field; no frame buffer (it would need 150 KB of the 188 KB RAM).
- Power board link: USART2 (PA10 TX, PA8 RX, 115200 8N1). RX by interrupt (`INT_USART2_RI` on `Int000_IRQn`, errors `INT_USART2_EI` on `Int001_IRQn`) into a 512-byte ring buffer; TX polled. The chain output (PB5) is driven high at start.
- Watchdog fed in every loop; beeps are timed in `hal_poll()`; input voltage averaged over 8 samples, one every 10 ms.
- SWD stays enabled (`BSP_GpioInit(1)`).

### Keys on PB4

All three keys come in on one wire, PB4 (input, pull-up, idle high), as a pulse train from the front panel, as in the stock firmware (`Key_Scan` at `0x0001FD1C`, decoder at `0x0001FD04`, run from the 1 kHz tick). While a key is touched, the panel pulls the line low briefly about every 40 ms; the high time between pulses encodes the key. `keys_board.c` samples PB4 from the SysTick:

- `level = clamp(high_ms − 2, 0, 30) / 4` → 0..7: 0 = release marker, 1–2 DOWN, 3–5 FUNC, 6–7 UP.
- The key is taken when two consecutive pulses agree (a bad reading only delays it). A tap too short for that still gives a momentary press of the key read, on its release, like the stock decoder. A jump of two or more levels during a press is a slide: one momentary UP (rising) or DOWN (falling) press, the rest of that touch is ignored.
- The key is released by a level-0 pulse, or when no pulse has come for 120 ms (a safety timeout the stock code does not have).
- Debounce, long press and repeat are then done by `src/app/input.c`, like in the simulator.
- **`input.c` runs from the same 1 kHz tick** (`input_tick()`, called right after `keys_board_tick()` in `SysTick_Handler`), not from the main loop. The main loop draws the LCD straight over SPI, so one iteration can take tens to hundreds of ms, while a FUNC tap is visible on the key lines for only about 80–150 ms: a loop that polls the keys misses it (UP / DOWN are usually held, so they survived). `input_tick()` puts the events into an 8-entry queue (the interrupt writes the head, the main loop's `input_poll()` the tail; a full queue drops the new event) and `app_step()` only takes them out. The simulator calls `input_tick()` once per simulated millisecond, from its single thread.
- **Debug record:** `g_keys_dbg` (`keys_board.h`) holds the last 32 pulses, each with its high time in ms and what the decoder did with it (pressed, confirmed, bad reading, slide, release, tap, timeout). It shows the real pulse timing of a key that does not react. Read it over SWD while the firmware runs: `tools/screen_keys_state.tcl` (usage in the file; it uses the symbol address of the ELF, `arm-none-eabi-nm -S firmware.elf | grep g_keys_dbg`, written into the script, so check it after a rebuild).

## Image layout

| Address | Content |
|---|---|
| `0x00000000`–`0x00005FFF` | vendor bootloader, with the chip's ICG configuration at `0x400`. **Never written** (except by the `screen_nobl` variant, below) |
| `0x00006000` | this application: vector table, code, data |
| up to `0x00079FFF` | application limit, `board_build.ld_args.flash_size = 488K` |
| `0x0007A000`–`0x0007FFFF` | stock settings pages, not used here |

- **Boot mode `secondary`:** the image has no ICG block, so the bootloader's ICG (watchdog, HRC frequency) stays in force.
- **VTOR:** `main()` sets `SCB->VTOR = BRD_FLASH_APP_BASE` (`0x6000`), as the stock `Reset_Handler` does.
- **Info table:** `src/board/app_info.c` holds the image information table in the stock format: magic `0xAA55CC33`, `"NXHOSTP"`, HW 1.0.1.0, SW 0.1.0.0. Its address goes in vector slots 7..10.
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
   pio run -e screen -t upload
   ```
   - pyOCD writes `firmware.bin` at `0x6000` with sector erase. The bootloader and the settings pages are not touched.
   - If the probe cannot connect while the stock app runs, keep the board in reset during the connect, or use the under-reset option shown above.

## Variant without the vendor bootloader

Two build environments make the same firmware:

| Environment | Base | Boot mode | Use |
|---|---|---|---|
| `screen` | `0x6000` | secondary | stock bootloader kept; program with sector erase only |
| `screen_nobl` | `0x0` | primary, own ICG at `0x400` | chip erased; the image replaces the bootloader |

`screen_nobl` defines `NO_BOOTLOADER`. That sets `BRD_FLASH_APP_BASE` to `0x0` (`src/bsp/host/board_host.h`), so `main()` sets `VTOR = 0`, and the info table and `scripts/vendor_header.py` follow the new base. Its ICG block comes from the DDL defaults: neither watchdog is started by hardware, and HRC is 16 MHz. The clock setup reads the HRC frequency from `0x404`, so it adapts.

Without the bootloader, two things stop working: the USB update path (ISD Go) and the "Reboot to bootloader" item. That item only restarts the firmware.

### Check "Reboot to bootloader" on a screen_nobl board

The item writes 6 half-words `0x1234` to the retention SRAM at `0x200F0000`, then resets with `AIRCR = 0x05FA0004`: the same request, address and reset as the stock `PcCmd_AppUpdateReset` (`0x0001A50C`). On a screen_nobl board the firmware restarts, but the request stays in the retention SRAM, so it can be read back over SWD:

```
.\tools\hc32f460_bootreq_check.ps1
```

The script clears the request area, waits while you run the item on the board, and reads it again: all 6 half-words must be `0x1234`. It connects without a reset and writes only those 12 bytes, never the flash.

### Unlock and erase the stock chip

The stock chip is protected. While NRST is held low, the debugger reaches the core (CPUID `0x410FC241`), but the flash already reads 0. Once the chip leaves reset, every bus access over SWD reads 0 and writes are ignored, with no SWD error. Neither the halt nor the flash controller can be reached, so these all fail:
- `pyocd erase --chip`, with "cannot write registers … because core #0 is not halted";
- a mass erase through the flash controller (EFM) registers;
- any read-out: a flash backup is not possible on a protected chip.

Only the debug controller at `0xE0042000` stays reachable. `MCUSTAT` (`+0x10`) reads `0x1` in reset and `0x8` when locked. Its full-erase request `FMCCTL.ERASEREQ` (`+0x18`, bit 0) erases the flash and removes the protection, but only when it is sent **while NRST is held low**:

| Request sent | `FMCCTL` | Result |
|---|---|---|
| after the release (locked) | `0x4` within 1 ms | refused, chip stays locked |
| with NRST low | `0x1` (pending), then `0x2` (ERASEACK) after the release | flash erased, unlocked after a power cycle |

Tested on the screen board with an ST-Link V2 clone. The clone cannot drive NRST, so a wire from NRST to GND is held by hand. Tools: `tools/hc32_stlink.cfg`, `tools/hc32_catch_boot.tcl`, `tools/hc32f460_erase.tcl`, wrapped by `tools/hc32f460_unlock_erase.ps1`. The script needs the OpenOCD of the PlatformIO package `tool-openocd` (2025 build). The older `tool-openocd@3.1200.0` fails with "Debug adapter doesn't support 'swd' transport".

**This deletes the stock firmware and the vendor bootloader for good:** a protected chip cannot be backed up first.

Run from the repository root:

1. Hold NRST at GND, start the script, press Enter, and keep holding until `>>> RILASCIA NRST ORA` appears (about 5 s). Then release. The run ends with `Erase acknowledged (ERASEACK)`.
   ```
   .\tools\hc32f460_unlock_erase.ps1
   ```
2. Power-cycle the board (off, then on). Then check, without touching NRST: every line must show `CPUID=0x410fc241` and `[0x0]=0xffffffff`. `DHCSR=0x01090001` (core in lockup) is normal on a blank chip.
   ```
   .\tools\hc32f460_unlock_erase.ps1 -Check
   ```
3. Build and flash (pyOCD from pip: `pip install pyocd`):
   ```
   cd screen_fw
   pio run -e screen_nobl -t upload
   ```
   - "Upload" runs `pyocd flash -t hc32f460xe --base-address 0x0` on `firmware.bin` (`../tools/pio_pyocd_upload.py`), with sector erase, then resets the chip. The settings pages at `0x7A000` are kept. `screen_nobl_pbupdate` uploads the same way.
   - Any probe pyOCD drives works, such as an ST-Link V2. With more than one probe connected, set `upload_port` to the probe's unique ID.
   - pyOCD is looked up on the `PATH`; set the `PYOCD` environment variable to the full path of `pyocd.exe` if it is not there.

Once the stock firmware is gone, SWD stays on. Later flashes need only step 3, with neither the erase nor NRST.

The same steps by hand, without the script:
```
openocd -s <tool-openocd>/openocd/scripts -f tools/hc32_stlink.cfg -f tools/hc32_catch_boot.tcl -f tools/hc32f460_erase.tcl -c "init; hc32f460_unlock_erase reset; shutdown"
openocd -s <tool-openocd>/openocd/scripts -f tools/hc32_stlink.cfg -f tools/hc32_catch_boot.tcl -c "init; hc32_watch 8 250 99; shutdown"
```

## What to check on the first run

1. The screen shows the working screen with the slot bar on the left. If red and blue look swapped (the pink accent looks blue), the LCD colour order needs a fix: `MADCTL` bit 3 in `lcd_st7789.c`.
2. The bottom bar shows the input voltage within a few percent, and the power limit for it.
3. The keys: UP / DOWN change the slot, FUNC long opens the settings. If they do not react, check the pulse timing on PB4 against the decoder (`keys_board.c`).
4. With a power board connected, Self Check shows "1 online" and the board's firmware version; the link counter counts up and "lost" stays at 0.
   - A board that shows "fw bootloader" here, or a power board update that starts by itself, means a board is in its bootloader. Section "Power board update".
5. Insert a battery: the charger beeps, the slot starts after about 0.5 s.

If the screen stays dark or shows the stock firmware:
- the bootloader may refuse the image;
- or the HRC/PLL setting may be wrong for this chip.

Attach the debugger (`pio debug`, or the VS Code "PIO Debug" launch) and check whether `main()` is reached. Restore the backup if needed.
