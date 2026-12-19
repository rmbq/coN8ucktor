# Screen board ↔ power board protocol

How the screen board (DT52048) controls the power boards (HC32F030) running the stock firmware `NXSLAVEP` 1.2.0.7. Read from both sides of the decompiled code:
- **power board:** `HostLink_HandleFrame` 0xB304, `Channel_FillStatus` 0x7452, `Channel_AutoStartCheck` 0x3DD4, `ChannelGroup_Process100ms` 0x76BC;
- **screen board:** `SlaveUpdate_Process` / `SlaveLink_HandleReply`, reconstructed in `src/host/comm/slave_update.c`, `Channels_StoreStatus` 0x1977A, `Charger_GetStatus` 0x1A7BC.

Confidence marks follow the other documents:
- **certain:** the bytes, as both programs read and write them.
- **inferred:** names and physical meaning.

With this protocol your own screen firmware can drive the stock power boards. The stock firmware then keeps doing the regulation, the protections and the calibration.

---

## 1. Physical link

| | Screen board | Power board |
|---|---|---|
| UART | USART2 (`0x4001D400`) | UART0 |
| TX / RX | PA10 TX, PA8 RX | PA9 TX (pin 30), PA10 RX (pin 31) |
| Format | 115200 8N1 | 115200 8N1 |
| Chain out | PB5 (starts the address chain) | PA7, pin 17 (to the next board) |
| Chain in | – | PA12, pin 33, pull-down (from the screen board or the previous board) |

- All power boards hear every frame, and each one answers only frames addressed to it (or broadcasts). **Inferred:** the boards share the screen board's TX and RX lines.
- The chain lines are used only for address assignment (section 4).

## 2. Frame format — certain

```
AA  ADDR  LEN  DATA[0..LEN-1]  SUM
```

| Field | Content |
|---|---|
| `AA` | sync byte |
| `ADDR` | `(src << 4) \| dst` |
| `LEN` | number of DATA bytes, 1..255 |
| `DATA[0]` | command code; the reply uses command + 1 |
| `SUM` | `(ADDR + LEN + sum of DATA) & 0xFF` |

**Escaping:** every `0xAA` after the sync byte (in ADDR, LEN, DATA or SUM) is sent twice. A receiver counts consecutive `0xAA` bytes. An odd count followed by another byte is a new sync; an even count is a data byte `0xAA`.

**Addresses:**

| Address | Node |
|---|---|
| 0 | broadcast (accepted by every power board) |
| 1 | PC (only on the USB/PC link) |
| 2 | screen board |
| 3, 4, 5 | power boards 1, 2, 3 (assigned at run time, section 4) |

Encoder and parser: `src/common/link_protocol.[ch]`, checked by `tests/test_link.c`.

Examples (screen → power board):

| Frame | Bytes |
|---|---|
| `D0` broadcast | `AA 20 01 D0 F1` |
| `D2`, assign address 3 | `AA 20 02 D2 03 F7` |
| `D4` to board 3: report slot 0, 17500 mW, charge, Li-Ion, 1000 mA | `AA 23 08 D4 00 5C 44 00 02 E8 03 8C` |

All multi-byte values are little-endian.

## 3. Command summary

| Cmd | Reply | Addressing | Purpose | Notes |
|---|---|---|---|---|
| `00` | `01 01` | any | ping | reply DATA = `01 01` (command code `01`, then `01`) |
| `D0` | none | broadcast | forget addresses, chain out low | start of discovery |
| `D2` | `D3` | broadcast | assign the next address and identify | only the board whose chain-in is high and that has no address yet answers |
| `D4` | `D5` | own address | settings in, status of one slot out | the normal poll |
| `D6` | `D7` | own address | job of one slot | **`power_fw` only**, not in the stock firmware: section 11 |
| `E0` | `E1` | any | identify (name and version) | |
| `F0` | none | any | enter the bootloader | firmware update, section 8 |
| `FE` | `FF` | any | factory self-test / calibration | **dangerous**, section 9 |
| `AC` | `AD` | any | write the 6 id bytes of the calibration block | **rewrites flash**, section 9 |

Unknown commands get no reply.

## 4. Discovery and addressing — certain

The screen board runs this at start and whenever a power board stops answering:

1. **Loopback check.** The screen board sends command `08` to address 2 (itself) and waits for that same frame to come back, then drives its chain out (PB5) high. The power boards ignore `08`. **Inferred:** this checks that the bus echoes, i.e. the lines are connected.
2. **`D0` broadcast.** Every power board clears its address and drives its chain out (PA7) low. No reply. Wait 300 ms.
3. **`D2` broadcast**, `DATA = D2 <addr>`, with `addr` = 3 for the first board. Only a board with chain-in (PA12) high and no address takes `addr` and answers `D3`. About 50 ms after its reply it drives its chain out high, which enables the next board.
4. Repeat step 3 with `addr` = 4, then 5, until a `D2` gets no reply within 200 ms. The number of answers is the board count.

**`D3` reply** (`LEN` = 31):

| DATA | Content |
|---|---|
| 0 | `D3` |
| 1 | `01` = application running. A board in its bootloader also answers `D2`, with `00` here: the stock screen firmware starts an update on it (`docs/power_board_bootloader.md` section 4). The rest of the bootloader's reply is not known. |
| 2..10 | ASCII `NNXSLAVEP` |
| 11..18 | 8 bytes from the bootloader's information table (not analysed) |
| 19..22 | firmware version `01 02 00 07` = 1.2.0.7 |
| 23 | `00`. `power_fw` sets bit 0 here: it takes per-slot jobs (`D6`, section 11) |
| 24 | calibration block: `00` = valid marker, `FF` = missing |
| 25..30 | the 6 id bytes stored in the calibration block (`0xFC24`) |

The stock screen firmware compares bytes 19..22 with the power board image it carries, and reflashes every board when they differ (section 8). Your firmware does not have to.

**`E1` reply** (`LEN` = 31): `E1`, ASCII `NXSLAVEP`, the same 8 bootloader bytes, version `01 02 00 07`, ASCII `NXSLAVEP`, `00 00`.

## 5. The poll: `D4` → `D5`

### 5.1 `D4` request — certain

Sent to one board's own address. `LEN` = 8.

| DATA | Type | Content |
|---|---|---|
| 0 | u8 | `D4` |
| 1 | u8 | slot to report in the reply, 0..7 |
| 2..3 | u16 | power budget for this board, mW |
| 4 | u8 | task (job mode), table 5.3 |
| 5 | u8 | battery type (chemistry), table 5.4 |
| 6..7 | u16 | current setting, mA |

The power board answers only if the frame's destination equals its own address.

**The settings are global:** one task, one battery type and one current for all 8 slots of the board. The stock power board firmware offers no per-slot control. Each poll also carries the settings, so the screen board resends them every time.

What the power board does with them:
- **Task or battery type changed:** every running job on the board is aborted (`Channel_Abort`). Batteries still inserted then start again with the new settings.
- **Current changed:** the new current limit is applied to all slots without aborting.
- **Power budget:** shared between the active slots (`ChannelGroup_Process100ms`). Each slot also limits itself to `budget_mW × 1000 / V_mV`.
- **Flash write:** whenever task, type, current or budget differs from the stored copy, the power board rewrites its settings sector (`0xFE00`). Change the settings only on user action. Do not let a value jitter from poll to poll, or the flash wears out.
- **Task 5** requests the self-test instead (section 9).

**Auto start.** A slot starts a job on its own:
- the battery must be present for more than 500 ms;
- the slot must be idle (job state 0, 1 or 2);
- the job uses the current task, type and current.

There is no "stop" command. A job ends when it completes, when it fails, or when the battery is removed. After a job ends, the slot stays in its "done" state and starts nothing new until the battery is removed and inserted again.

How the stock screen firmware fills the request:
- **Slot:** counts 0..7 round-robin, so each slot is refreshed once every 8 polls.
- **Budget** = `input_power_limit_mW / board_count − 500`. The input power limit comes from the input voltage, e.g. 18000 mW for a 6–10 V input (`ADC_Task`).
- **Current** is the current set in the menu.

### 5.2 `D5` reply — certain

`LEN` = 39: `D5` followed by 38 status bytes `s[0..37]`.

| s[] | Type | Content |
|---|---|---|
| 0 | u8 | slot number, 0..7 |
| 1 | u8 | job state, table 5.5 |
| 2 | u8 | battery type in use. When the setting is "auto", the detected type |
| 3 | u8 | battery presence: `1` = present, `4` = no battery |
| 4 | s8 | slot temperature, °C (NTC of this slot pair) |
| 5 | s8 | board temperature, °C (NTC 4) |
| 6 | u8 | state 4 (charge done): finish code, table 5.6. Any other state: state of charge, % |
| 7..8 | u16 | battery voltage, mV: the **rest voltage**, not the voltage under load. See the note below the table |
| 9..10 | s16 | battery current, mA: positive = charging, negative = discharging |
| 11..12 | s16 | same value as 9..10 |
| 13..14 | u16 | internal resistance, mΩ (0 until measured) |
| 15..16 | u16 | output power, mW (`V × I / 1000`) |
| 17..18 | u16 | power budget assigned to this slot, mW |
| 19..20 | u16 | estimated input power of this slot, mW |
| 21..22 | u16 | energy since job start, mWh |
| 23..26 | s32 | capacity since job start, mAh |
| 27..30 | u32 | job time, s |
| 31 | u8 | byte 1 of the stored settings (meaning not traced). `power_fw`: last power stage fault of the slot, section 5.7 |
| 32 | u8 | self-test status, section 9 (0 when no self-test was requested) |
| 33 | u8 | byte at RAM `0x200011B6` (not traced). `power_fw`: the gen of the slot's job (section 11), 0 = none |
| 34..35 | u16 | half-word at RAM `0x200011B2` (not traced). `power_fw`, cycle job (section 11): s[34] = the cycle that runs (1..cycles), s[35] = cycles; 0 for other jobs |
| 36..37 | u16 | half-word at RAM `0x200011B4` (not traced). `power_fw`, cycle job: capacity of the last finished discharge, mAh; 0 for other jobs |

**Voltage `s[7..8]` is the rest voltage.** The value comes from offset `+0x24` of the slot record in `PowerHw_ChannelStateMachine`. The chain is: `Channel_FillStatus` ← channel meter ← `Channel_ReadMeasurements` ← `PowerStage_ReadHw`. Only two places write that field:
- battery detection (state 2): the voltage when the slot first sees a battery;
- the end of the measurement pause (state 5): the slow-filtered voltage after both stages have been off for about 1 s. This is the same `V_rest` used for the internal resistance (`docs/measurement_and_control.md` section 6).

The voltage under load (`V_load`, offset `+0x22`) is never sent. Consequences:
- During a charge the reported voltage is lower than the cell terminal voltage under current. A multimeter on a charging cell reads higher than the screen.
- The value changes only once per pause. Between pauses it stays constant.
- A NiMH cell near full flattens out at about 1.39–1.40 V in this field (observed on the bench), while under charge current a NiMH cell is typically at 1.45–1.5 V.

The stock screen firmware copies `s[0..37]` into a 40-byte record per slot (`Channels_StoreStatus`), with the same order and widths.

Measurement details (filters, calibration, how R_int is measured) are in `docs/measurement_and_control.md`.

### 5.3 Task (D4 DATA[4]) — certain codes, names from the screen menu

| Code | Screen menu (`Menu_FmtMode`) | Power board job | States while running → done |
|---|---|---|---|
| 0 | Charge | charge only (`Channel_ChargeStep`) | 3 → 4 |
| 1 | Discharge | discharge only (`Channel_DischargeStep`) | 5 → 6 |
| 2 | Activation | repeated discharge/charge steps, starting with a discharge (`Channel_CycleStep`) | 13 → 14 |
| 3 | Analysis | charge, then discharge (`Channel_ChargeDischargeStep`) | 11 → 12 |
| 4 | Charge with the "Activation Charge" option on | discharge, then charge (`Channel_DischargeChargeStep`) | 15 → 16 |
| 5 | (self-test flag) | requests the self-test (section 9) | – |
| 6 | – (`screen_fw`: Cycle) | `power_fw` only, in `D6` (section 11), never in `D4`: cycles × (discharge, rest, charge, rest), no rest after the last charge | 17 / 19 / 18 → 20 |

For the auto start, any value other than 1–4 (including 5) starts a charge, like 0.

### 5.4 Battery type (D4 DATA[5]) — certain codes, names from the screen firmware

| Code | Type | Charge to (mV) | Cut-off (mV) |
|---|---|---|---|
| 0 | Auto (detect Li or Ni) | – | – |
| 1 | LiHv | 4350 | 3300 |
| 2 | Li-Ion | 4200 | 3100 |
| 3 | LiFePO4 | 3650 | 2900 |
| 4 | Li (internal, chosen by auto-detect) | 4200 | 2900 |
| 5 | NiZn | 1900 | 1300 |
| 6 | Ni (internal, chosen by auto-detect) | 1680 | 900 |
| 7 | Eneloop | 1550 | 900 |
| 8 | NiCd | 1550 | 900 |
| 9 | NiMH | 1550 | 900 |

The screen menu index differs: `Charger_ModeToSlaveMode` maps menu 0/7/4/6/1/3/2/5/9 to types 0/1/2/3/9/7/8/5/9. Send the type code from this table.

### 5.5 Job state (D5 s[1]) — certain codes

| Code | Meaning |
|---|---|
| 0 | idle / no battery / aborted |
| 3 | charging |
| 4 | charge done (s[6] = finish code) |
| 5 | discharging |
| 6 | discharge done |
| 11, 12 | Analysis running, done |
| 13, 14 | Activation running, done |
| 15, 16 | Charge with activation running, done |
| 17, 18, 19, 20 | `power_fw` cycle job (task 6): discharging, charging, resting, done. A fault ends it in state 4 with its finish code |
| 21, 22 | `power_fw` target job (task 7): moving the cell towards its target voltage, at the target (section 11). It never ends by itself; a fault ends it in state 4 with its finish code |

The stock screen UI also has texts for states 7/8 ("Storaging", "Storage Done") and 9/10. The 1.2.0.7 power board never sets these states.

### 5.6 Finish code (D5 s[6] when s[1] = 4) — certain codes, meanings inferred

| Code | Set by | Meaning |
|---|---|---|
| 1 | `Charge_CCCV`, `Charge_AutoChemistry`, `Charge_Algorithm` | normal end: CV phase finished, LiFePO4 end, or end detected |
| 2 | `Charge_Algorithm` | Ni charge end: voltage peak / −ΔV |
| 3 | `Charge_CCCV`, `Charge_Algorithm` | over-temperature: ≥ 61 °C for 5 s |
| 4 | `Charge_CCCV`, `Charge_Algorithm` | charged capacity above 1.5 × the type's capacity limit (`Chem_GetCurrentStep` table) |
| 5 | `Charge_Algorithm` | Ni charge end: voltage flat for 10 samples |
| 8 | `Charge_CCCV`, `Charge_Algorithm` | voltage fell 20 mV below its peak during charge |
| 6 | own (`power_fw`) | capacity cut-off of a slot job reached, a normal end (section 11) |
| 9 | own (`power_fw`) | voltage too high at the start of a charge: the cell's rest voltage was already at or above the charge target + 100 mV before any current flowed. Wrong battery type or a faulty cell; nothing was charged. A fault (the screen shows "High V") |

The stock codes do not use 6 and 9. With type Auto, a cell whose voltage is above NiMH and below Li ends the stock charge with code 1 at once (`Charge_AutoChemistry`); `power_fw` ends it with code 9 instead.

### 5.7 Stage fault (D5 s[31]) — `power_fw` only

When a protection of the power stage trips, `power_fw` switches the slot off for 10 s (60 s after three faults in a row) and reports it as absent (s[3] = 4) meanwhile. Then it looks for the battery again, and a slot job starts over. s[31] tells such a fault apart from a removal:

| Bits | Meaning |
|---|---|
| 0–3 | reason of the last fault since power-up (table below), 0 = none |
| 4–6 | faults since power-up, saturates at 7 |
| 7 | 1 while the slot is off after a fault |

| Reason | Check |
|---|---|
| 1 | hardware fast trip of the current window (`CFG_OCP_CHG_MA`, `CFG_OCP_DIS_MA`) |
| 2 | software over-current: \|I\| above `CFG_I_ABS_MAX_MA`, or the current ADC saturated |
| 3 | static voltage ceiling of the battery type: loaded voltage minus I × R_int (R_int capped at `CFG_VCORR_R_MAX_MOHM`) above the charge target + 500 mV (Li) or + 300 mV (Ni) |
| 4 | dynamic voltage ceiling: loaded voltage above the last rest voltage + 150 mV + I × max(2 × R_int, 250 mΩ) |
| 5 | drive high but no current for 1 s: current sense broken or output open |
| 6 | current zero capture out of range |

The screen reads s[31] only from boards that advertise per-slot jobs (`D3` byte 23 bit 0), since the stock firmware sends a settings byte there.

## 6. Timing used by the stock screen firmware — certain

| Step | Value |
|---|---|
| Reply timeout, `D4` | 100 ms |
| Reply timeout, `D2` | 200 ms |
| Pause after `D0` | 300 ms |
| Pause after a `D5` | `(3 − board_count) × 20` ms: 40 ms with one board, 0 ms with three |
| On a missing reply | wait 500 ms, then restart discovery (section 4) |

The power board answers within its 1 ms receive task. Sending the next poll right after the reply is fine.

## 7. Minimal driver loop

```c
/* one board, address 3 */
send(D0, dst 0);              wait 300 ms;
send(D2 03, dst 0);           expect D3 within 200 ms;   /* now addressed */
for (slot = 0;; slot = (slot + 1) & 7) {
    send(D4 slot budget task type current, dst 3);
    if (no D5 within 100 ms) restart discovery;
    store status s[] for s[0];
    wait 40 ms;
}
```

Build frames with `Link_EncodeFrame` and parse with `Link_ParseByte`. For each board, keep `task`, `type`, `current` and `budget` constant unless the user changes them (see the flash-write note in 5.1).

## 8. Firmware update commands — host side certain, bootloader side not analysed

Full sequence, timeouts and the rules for a replacement power board firmware: `docs/power_board_bootloader.md`.

The stock screen firmware reflashes the power boards when their version differs from the image it carries (stored at screen flash `0x0003A000`), or when a board answers from its bootloader. `screen_fw/` does the same update from its menu, with the image of `power_fw/` (`screen_fw/README.md`, "Power board update"):

| Cmd | DATA after the command byte | Reply check |
|---|---|---|
| `F0` | none, broadcast | no reply; the board stops all outputs and resets into its bootloader after about 100 ms |
| `F2` | `00`, u32 base `0x3800`, u32 size `0xB000` | `F3`, DATA[2] = 0 → erased |
| `F4` | `00`, u32 address, 128 data bytes | `F5`, DATA[6] = 0 → written |
| `F6` | `35 00`, u32 base, u32 size, u32 sum of 32-bit words | `F7`, DATA[2] = 0 → match |
| `FC` | `CA` | `FD`; the board starts the application |

- Only `F0` is handled by the application. `F2`–`FC` are answered by the power board bootloader (`0x0000`–`0x37FF`), which is not in the update file and has not been analysed.
- The stock update erases and writes `0x3800`–`0xE7FF` only, `0x1400` bytes below the calibration sector at `0xFC00`. Which other ranges the bootloader accepts is not known: send exactly these values, and back up the calibration first (`docs/calibration_readout.md`).

## 9. Self-test, calibration and id commands — avoid in normal use

**`FE <sub>`** → `FF <status...>`:

| sub | Action |
|---|---|
| `01` | start the self-test |
| `10` | **start the factory calibration: resets all gains to 1.0** |
| `20`+n | test step on slot n (charge side) |
| `30`+n | test step on slot n (discharge side) |

The `FF` reply carries:
- the self-test state;
- the 5 temperatures;
- the input voltage;
- 8 per-slot test values (u16);
- 8 per-slot values (u16, low half of u32 fields).

Byte layout: state, sub-state, 5 temperatures, `00`, input voltage (u16 mV), the two blocks of 8 values.

**`D4` with task 5** requests the self-test without `FE`. Status `s[32]` in `D5`:

| s[32] | Meaning |
|---|---|
| 1 | self-test started or running |
| 2 | finished OK (inferred) |
| 3 | finished with failure (inferred) |
| `FF` | not started (a self-test flag was already set) |

Any other task cancels a running self-test.

**`AC <6 bytes>`** → `AD <00 = ok, FF = flash write failed>`. It stores the 6 id bytes in the calibration block and erases and reprograms the calibration sector. The gains are kept, but a power loss during the write loses them.

## 10. What the stock power board does on its own

You do not need to implement any of this when using the stock power board:
- current and voltage regulation, CC/CV and Ni end detection;
- internal resistance measurement;
- temperature derating and over-temperature stop;
- input under-voltage shutdown;
- battery insertion and removal detection;
- the slot LEDs (yellow = discharging, green = finished).

Details in `docs/measurement_and_control.md`.

## 11. Per-slot jobs: `D6` → `D7` (`power_fw` only)

An extension of our own: the stock power board firmware does not have it and gives no reply to `D6`. A board offers it when bit 0 of `D3` byte 23 is set. `screen_fw` sends it only to such boards. Bit 1 (`power_fw` 0.2.2.0 and later) means the board also takes the cycle job, task 6. Bit 2 (`power_fw` 0.2.3.0 and later): the target job, task 7.

A slot with its own job ignores the task, the battery type and the current of `D4`. It still shares the board's power budget, and it still needs `D4` polls (no `D4` for 10 s stops every job). A slot without one follows `D4` as before. `D4` task or type changes abort only the slots that follow `D4`.

### 11.1 `D6` request

Sent to the board's own address. `LEN` = 22 (17 before `power_fw` 0.2.2.0: a board reads bytes 0..16 and ignores the rest; a 17-byte `D6` has no cycle values). All values little-endian.

| DATA | Type | Content |
|---|---|---|
| 0 | u8 | `D6` |
| 1 | u8 | slot, 0..7 |
| 2 | u8 | gen, 1..255: the screen counts it up for each new job. A `D6` with the gen the slot already has is not applied again (answered with status 0) |
| 3 | u8 | flags. Bit 0 = start: the slot's running or finished job is stopped, and the new job starts 0.5 s later if a battery is in |
| 4 | u8 | task: 0..4 as in `D4` (table 5.3), 6 = cycle job (bit 1 of `D3` byte 23), 7 = target job (bit 2); `FE` = follow `D4` again; `FF` = start nothing |
| 5 | u8 | battery type, table 5.4 (0 = auto: bytes 6..7 and 9..10 are ignored) |
| 6..7 | u16 | charge target, mV; 0 = the type's value. Must be 0 for the Ni types 6..9. Target job: the target voltage (required, see below) |
| 8 | u8 | −ΔV of a Ni charge, mV, 3..20; 0 = 10 mV. The low-voltage rule (below 1.401 V) uses twice this value |
| 9..10 | u16 | discharge cut-off, mV; 0 = the type's value |
| 11..12 | u16 | charge current, 100..1500 mA |
| 13..14 | u16 | discharge current, 100..1000 mA |
| 15..16 | u16 | capacity cut-off of a Ni charge, 100..5000 mAh; 0 = off (the type's capacity limit, finish code 4) |
| 17 | u8 | cycle job: cycles, 1..100 (other tasks: ignored) |
| 18..19 | u16 | cycle job: rest after each charge, 0..3600 s (none after the last charge) |
| 20..21 | u16 | cycle job: rest after each discharge, 0..3600 s |

**Cycle job (task 6).** Cycles times: discharge to the cut-off (state 17), rest (19), charge to the normal end of the type (18), rest (19); the last charge has no rest after it, and the job ends in state 20 with a charged cell. Every phase runs to its end (the stock activation, task 2, cuts its phases short). Capacity, energy and time: the capacity and energy restart with each phase, the time runs for the whole job. `D5` s[34..37] report the cycle, the count and the capacity of the last discharge. A fault in any phase (over temperature, capacity limit, voltage drop, a cell above the type's voltage: finish codes 3, 4, 8, 9) ends the whole job in state 4 with that code. A cycle job with a count or a rest out of range, or task 6 in a 17-byte `D6`, is refused with status 1.

**Target job (task 7).** Brings the cell to the voltage in bytes 6..7 and keeps it there; it never ends by itself (bit 2 of `D3` byte 23, `power_fw` 0.2.3.0 and later). Cells above the target are discharged, cells below are charged, with a current proportional to the distance from the target (Li family 3 mA per mV, Ni family 10 mA per mV), at least 50 mA and at most the charge current (bytes 11..12) or the discharge current (bytes 13..14). The voltage it goes by is the rest voltage of the pauses while current flows. A run stops when that voltage is within 5 mV of the target, or has passed it (the cell relaxes back once the current stops). The stage then holds the cell with its own trickle of a few mA (5..30 mA), so the voltage read there, minus the trickle's I × R, is close to the open-circuit voltage. The next run starts only after 60 s in the hold, and only when the voltage is more than 15 mV from the target. State 21 while it moves the cell, 22 once the cell is within 15 mV ("at target"); 22 stays while small runs correct the trickle, and goes back to 21 only when a run starts more than 50 mV away, or when a `D6` without the start flag sets a new target (a running target job takes a new target and new currents at once). The capacity (s[23..26]) is the net charge since the start, negative when the cell lost charge. A net charge above the type's capacity limit ends the job in state 4 with finish code 4 (a cell that takes charge without reaching its target is faulty). Too hot (slot 61 °C or board 66 °C): held until both cool below 56 °C. Bytes 8..10, 15..21 are ignored. Type 0 (Auto) and a target out of the range below are refused with status 1.

Allowed targets (`CFG_SLOT_TARGET_ROWS`):

| Type | Target (mV) | Screen default |
|---|---|---|
| 1 LiHv | 3300–4350 | 3850 |
| 2 Li-Ion, 4 Li | 3100–4200 | 3800 |
| 3 LiFePO4 | 2900–3650 | 3300 |
| 5 NiZn | 1300–1900 | 1650 |
| 6 Ni, 7 Eneloop, 8 NiCd, 9 NiMH | 1000–1400 | 1300 |

The Ni maximum stays below the rest voltage of a full cell, so a charge towards it ends.

Allowed voltages (`power_fw/src/app/config.h`, `CFG_SLOT_LIMIT_ROWS`):

| Type | Charge target (mV) | Cut-off (mV) |
|---|---|---|
| 1 LiHv | 3800–4350 | 2800–3600 |
| 2 Li-Ion, 4 Li | 3600–4200 | 2500–3500 |
| 3 LiFePO4 | 3200–3650 | 2000–3000 |
| 5 NiZn | 1700–1900 | 1100–1500 |
| 6 Ni, 7 Eneloop, 8 NiCd, 9 NiMH | none | 800–1200 |

The charge target of a Li type or NiZn is never above the type's normal value. A Ni charge has no target: it ends on −ΔV (finish 2), flat voltage (5) or the capacity cut-off (finish 6, own code: a normal end). Without a cut-off the type's capacity limit stays (finish 4, a fault). As a backstop the charge also ends when the rest voltage stays at 1.65 V or more for 5 s (finish 1; `CFG_NI_VSTOP_MV`). `D4` jobs use the same 1.65 V, in place of the type's 1.55 V.

A charge that starts with the cell already at or above the charge target + 100 mV (`CFG_OVERVOLT_MV`) ends at once with finish code 9, for every task that begins a charge phase (the target of a Ni charge is `CFG_NI_VSTOP_MV`). The check runs once, on the rest voltage before any charge current flowed, so a voltage rise under load later in the charge does not trigger it; the in-charge overvoltage rules still end such a charge with code 1. The state is 4 with s[6] = 9 for every task, so the screen can show it.

**`D6` without the start flag.** The values are stored and `D5` `s[33]` shows the new gen, but a job that is running keeps the values it started with (they are copied when the job starts), with one exception: when task and type are the same as those of the running job, the new charge and discharge currents apply to it at once, without a restart (the phase that runs uses its current at the next step, a later phase of the job uses the new one too). The voltages, −ΔV and capacity do not change in a running job. A finished slot stays as it is. The new values are used the next time the slot starts a job: the next battery in that slot, or an idle slot with a battery in (for example one that was "Stop") that now has a job to run, which starts 0.5 s later. Use the start flag to make a running or finished slot take the values at once.

The job is kept until the board restarts: a `D0` or a link loss does not clear it, and a new battery in the slot gets the same job.

### 11.2 `D7` reply

`LEN` = 4: `D7`, slot, gen, status.

| Status | Meaning |
|---|---|
| 0 | taken (or already taken with this gen) |
| 1 | a value is out of range: nothing changed |
| 2 | slot above 7 or gen 0 |

### 11.3 Keeping screen and board in step

`D5` `s[33]` reports the gen of the slot's job. `screen_fw` keeps the job of every slot and sends it again (without the start flag) when `s[33]` differs:
- the board restarted (`s[33]` = 0): the job is sent again and starts by itself on an idle slot;
- the screen restarted and does not know the board's job: it sends task `FE`, so the slot follows `D4` again. What runs there keeps running. With "Link slots" on (`screen_fw`, one shared job for all slots) it sends the shared job instead, without the start flag.

With "Link slots" on, `screen_fw` sends the shared job to every slot as its own job. A change of its task or battery type goes with the start flag, any other change without it (so a running charge takes a new current at once and keeps its other values, see the note on `D6` without the start flag above). It also sends task, type and current of the shared job in `D4`, for the boards that have no `D6`.
