# Power board: measurement and control (firmware NXSLAVEP 1.2.0.7)

How the HC32F030 power board measures each slot and regulates charge and discharge current. Every formula and constant below is copied from the vendor code. Function names and addresses refer to `analysis/slave/functions.tsv`; pins are in `docs/hardware.md` section 2.

Confidence marks:
- **certain**: arithmetic and constants as executed.
- **inferred**: physical meaning, e.g. which divider or amplifier the constant implies.

---

## 1. Acquisition chain — certain

**Hardware path:**
- The 8:1 mux (RS2251, select PC13/PC14/PC15 = position 0..7) feeds three ADC inputs.
- ADC: 12-bit, reference **AVDD = 3300 mV**. The constant `3300` lives at RAM `0x200000D4`, initialised from flash by the Keil scatter-load; recovered in `analysis/slave/rwdata_0x20000000.bin`.

| ADC input | Mux position = slot n (0..7) | Meaning |
|---|---|---|
| AIN1 (PA1) | slot n | battery voltage of slot n |
| AIN2 (PA2) | slot n | current of slot n (bidirectional, offset-binary) |
| AIN3 (PA3) | position 0..4 | NTC sensors 0..4 |
| AIN3 (PA3) | position 6 | input supply voltage |
| AIN3 (PA3) | positions 5, 7 | read but not used |

**Scan** (`Adc_ReadSequence` → `DMA_Channel0_IRQHandler`):
- Each ADC interrupt reads AIN1..AIN3 and adds them to per-position sums.
- It then selects the next mux position and starts the next conversion.
- After 8 positions × 5 passes, the sums are divided by the pass count and a "block ready" flag is set.

**Processing** (`Adc_Process`, main loop): copies the averages into:
- `vbat_raw[n]`, `ibat_raw[n]`, `aux_raw[n]` (AIN1/AIN2/AIN3), and
- the input-voltage value.

### 1.1 Filters (`Filter_Update` 0x54C6) — certain

Exponential filter with step reset:

```c
typedef struct { int32_t acc; int32_t jump; int32_t last; uint8_t shift; } filt_t;

void filt_update(filt_t *f, int32_t x)
{
    int32_t avg = f->acc >> f->shift;
    if (abs(x - avg) > f->jump)        /* big step: restart at the new value */
        f->acc = x << f->shift;
    else
        f->acc = f->acc - (f->acc >> f->shift) + x;
    f->last = x << f->shift;
}
/* filtered value = acc >> shift (or acc / (1 << shift) with full precision) */
```

| Filter set (per slot) | Input | shift | jump (counts) |
|---|---|---|---|
| `0x200000DC + n*16` "fast" | AIN1 voltage | 2 | 50 |
| `0x2000015C + n*16` "slow" | AIN1 voltage | 4 | 50 |
| `0x200001DC + n*16` | AIN2 current | 3 | 100 |

---

## 2. Battery voltage — certain

`Adc_ChannelVoltage` (fast filter) and the function named `Adc_ChannelCurrent` in the dump (0x6A74) compute the **same** quantity. Despite that name, 0x6A74 is the slow-filtered battery voltage. Both use the same formula:

```
V_mV = ( 3300 * acc * 40 / 10 / (1 << shift) ) >> 12      ->  3300 * avg * 4 / 4096
V_mV = V_mV * gainV[n] >> 14                               (calibration, Q14)
```

- **Inferred:** the voltage divider is 4:1 (3 : 1 resistor ratio).
- Full scale = 13.2 V.
- One count ≈ 3.22 mV before calibration.

---

## 3. Battery current — certain

`Adc_ChannelDischargeCurrent` (0x6AFE). Despite the name, it is the signed slot current in both directions:

```
I_mA = (avg_I - zero[n]) * 3300 * 98 / 4096 / 100          (signed, 64-bit math)
I_mA = I_mA * gainI[n] / 16384                             (calibration, Q14)
```

- **Sign:** positive = charging, negative = discharging. The discharge loop and stop tests compare with −29 mA; the charge tests compare with +29 mA and +51 mA.
- **`zero[n]`** (RAM `0x200000C0 + n*2`) is an auto-zero. The firmware stores the filtered AIN2 value while the stage is off: state 5 of `PowerHw_ChannelStateMachine`, and in self-test when charge = 4800 and discharge = 0.
- **Scale:** 1 count = 0.7896 mA. The constant 98/100 means the ADC sees 1.0204 mV per mA, so **R_shunt × amplifier gain = 1.0204 Ω**.
- **Shunt (checked on the board):** one 1R00 (1 Ω) per slot. Therefore:
  - the amplifier gain is 1.0204 (≈ ×1): the LM224 stage is a near-unity difference amplifier around a mid-scale offset (inferred);
  - the 0.98 factor is the firmware's correction for that gain;
  - ADC range: about ±1.6 A around the mid-scale offset (3300 mV / 2 / 1.0204 mV per mA, assuming the offset is at half scale, inferred);
  - shunt dissipation is I² × 1 Ω: 2.25 W at the 1500 mA charge maximum, 1 W at the 1000 mA discharge maximum.

---

## 4. Input voltage — certain

Mux position 6 on AIN3:

```
Vin_mV = (3300 * avg * 43 >> 12) / 10            (4.3:1 divider, inferred)
```

**Under-voltage trip:** in `DMA_Channel0_IRQHandler`, when a threshold is armed (`0x200000BA` ≠ 0) and `Vin_mV` is below it, the handler counts. When the count wraps, it turns main power off (`Out_PD1_Set(0)`).

`PowerHw_Task10ms` checks Vin every 10 ms:
- it shuts everything down below 4500 mV (`0x1194`);
- it also shuts down if Vin drops more than 1000 mV below its reference.

---

## 5. Temperature — certain

`Ntc_AdcToCelsius` (0x95E4): `T_degC = index − 20`, where `index` is the first entry of the 121-byte table at flash `0x9608` that is ≤ `raw12 >> 4`. The table ranges from −20 °C (byte 234) to +100 °C (byte 17); the function returns 120 when the value is below every entry.

```
234 232 231 230 228 227 225 223 222 220 218 216 215 213 211 208 206 204 202 199   -20..-1 °C
197 195 192 190 187 185 182 179 177 174 171 168 165 163 160 157 154 151 148 145     0..19 °C
142 139 136 134 131 128 125 122 119 117 114 111 109 106 103 101  98  96  93  91    20..39 °C
 89  86  84  82  80  78  75  73  71  69  68  66  64  62  60  59  57  55  54  52    40..59 °C
 51  49  48  47  45  44  43  42  41  39  38  37  36  35  34  33  32  31  30  30    60..79 °C
 29  28  27  27  26  25  24  24  23  22  22  21  21  20  20  19  19  18  18  17    80..99 °C
 17                                                                                100 °C
```

(Byte 128 ≈ 25 °C at half scale: consistent with a 10 kΩ NTC to ground and a 10 kΩ pull-up, inferred.)

Sensor → slot (`PowerStage_ReadHw` 0x56B2):

| Sensor (AIN3 mux pos) | Used as |
|---|---|
| 3 | slot temperature for slots 0–1 |
| 2 | slots 2–3 |
| 1 | slots 4–5 |
| 0 | slots 6–7 |
| 4 | second temperature for all slots (board/heatsink, inferred) |

---

## 6. Internal resistance — certain

Measured by `PowerHw_ChannelStateMachine` during a charge pause:

1. **State 7** (regulating): after 500 ms the loaded voltage `V_load` (fast filter) and the current `I_load` are latched.
2. **State 4**: both stages off.
3. **State 5**: wait 1 s with both stages off, then read the rest voltage `V_rest` (slow filter) and refresh `zero[n]`.
4. In charge mode, when `I_load > 0` and `V_rest < V_load`:

```
R_int_mOhm = (V_load_mV - V_rest_mV) * 1000 / I_load_mA
```

The result is stored per slot (`+0x2E`) and reported to the host in the `D5` status.

`V_rest` is also latched into `+0x24` at the end of state 5. That field is the battery voltage the host receives in `D5` `s[7..8]`; `V_load` (`+0x22`) is never reported (`docs/power_board_protocol.md` section 5.2).

---

## 7. Power stage regulation — certain

PWM: 10 kHz, 4800 counts.
- **Charge stage:** inverted. 4800 = off; a lower value means more current.
- **Discharge stage:** 0 = off; a higher value means more current.

Per-slot state (`PowerHw_ChannelStateMachine`, every 10 ms, `dt` = 10):

| State | Action |
|---|---|
| 0 | init: charge 4800, discharge 0 |
| 1 | wait 51 ms, then charge duty = 3000 (start point), go to 2 |
| 2 | **battery detect / soft start**: while I < 51 mA or V is 4400–4500 mV, duty −10 per tick (more drive, floor 2500). V ≥ 4501 mV → state 3 (no battery: output rises). V < 4400 mV with I ≥ 51 mA for 51 ms → battery present, state 3 |
| 3 | settle; on low voltage without the present-flag go back to 1 |
| 4 → 5 | pause both stages, measure rest voltage, auto-zero current, compute R_int (section 6), resume |
| 6 | ramp charge duty back toward the regulation point (steps of (3000 − duty)/10) |
| 7 | **regulate** (below); "removed" tests |
| 8, 9 | discharge-side presence check (≥ 100 mV and ≥ V_ref − 300 mV) |
| 12 | presence probe: discharge pulse of duty `480000 / V_mV` for 31 ms; battery present if I < −10 mA, or V stays within 50 mV and V ≥ 801 mV |

### 7.1 Charge current loop (`PowerHw_RegulateCharge` 0x5724, state 7)

```c
err = (I_meas_mA - I_target_mA) / 2;
err = clamp(err, -20, +300);
if (abs(err) > 5) {
    duty += err;                        /* inverted: too much current -> raise duty */
    if (duty < duty_min) duty = duty_min;
    /* foldback learning: remember the peak current and the duty at the peak;
       if current falls below 50 % of a peak > 400 mA twice while duty is at or
       below that point, raise duty_min to (that duty + 10, max 2000) and
       restart from duty 3000 */
    set_charge_pwm(duty);
}
```

- `duty_min` starts at 800 (state 4 init).
- "Battery removed" test: if I ≤ 29 mA and V ≥ 4401 mV for 100 ms, the slot is treated as open.

### 7.2 Discharge current loop (state 7, mode 2)

Proportional step scaled by battery voltage (I_target positive, I_meas negative while discharging):

```c
delta = ((I_meas_mA + I_target_mA) * 4800 / V_bat_mV) / 10;
duty  = clamp(duty + delta, 0, 4800);
set_discharge_pwm(duty);
```

- "Removed" test: if I > −29 mA and V ≤ 599 mV for 100 ms.
- The 4800 / V term makes the step independent of cell voltage: the load is a duty-controlled resistive path, so the current is proportional to duty × V.

---

## 8. Current limits and derating (channel layer) — certain

| Rule | Charge (`Charge_CCCV` 0x4718) | Discharge (`Discharge_Regulate` 0x4ED4) |
|---|---|---|
| Max current | 1500 mA (`Charge_LimitByPower`) | 1000 mA |
| Power budget | `I_max = budget_mW * 1000 / V_mV` (budget from host `D4`); output power estimate `V * I / 1000 * 110 / 100` | same structure |
| Normal (cool) | T < 50 °C: limit +1 mA per 1 s, up to the max | T < 53 °C (slot and board): limit +10 mA per 1 s |
| Warm | 56 ≤ T < 61 °C: every 1 s, limit = min(limit, current) − 10 mA, floor 100 | 56 ≤ T < 66 °C: every 4 s, limit −20 mA, floor 100 |
| Hot | T ≥ 61 °C: limit 100 mA; after 5 s → stop with error 3 | T ≥ 66 °C: limit 100 mA; after 16 s → stop with error |
| Pre-charge | V < pre-charge threshold of the chemistry: 100 mA | – |
| CC → CV | current +10 mA per step until V reaches the target; after 5 s at target → CV mode | – |

Chemistry tables (`Chem_GetMaxVoltage` 0x52F0 → flash `0x53E8`, `Chem_GetCutoffVoltage` → `0x53FC`, current steps → `0x5398`):

| Type | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|---|
| Charge target (mV) | 4200 | 4350 | 4200 | 3650 | 4200 | 1900 | 1680 | 1550 | 1550 | 1550 |
| Cut-off (mV) | 2900 | 3300 | 3100 | 2900 | 2900 | 1300 | 900 | 900 | 900 | 900 |
| Capacity limit (4 values, mAh) | 500/1000/3000/4000 | 1000/2000/4000/6000 | 1000/2000/4000/6000 | 1000/1500/2500/4000 | 1000/1500/2500/4000 | 1500/3500/5000/6000 | 150/400/1000/1500 | 2000/3000/5000/6000 | 1500/3000/5000/6000 | 1500/3000/5000/6000 |

Type names come from the host: `Ui_FmtBatteryType` gives the menu names and `Charger_ModeToSlaveMode` (0x1A78C) maps menu id → slave type:

| Slave type | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|---|
| Chemistry | auto | LiHv | Li-Ion | LiFePO4 | internal (Li, set by auto-detect) | NiZn | internal (Ni, set by auto-detect) | Eneloop | NiCd | NiMH |

Types 4 and 6 are not reachable from the menu; `Charge_AutoChemistry` selects them (inferred). The 4-value table (`Chem_GetCurrentStep`) is a capacity limit in mAh: `Charge_CCCV` stops a charge with finish code 4 when the charged capacity exceeds 1.5 × the selected value (see `docs/power_board_protocol.md` 5.6). Open-circuit-voltage curves for the state-of-charge estimate are in `src/slave/generated/channel/chemistry.c`.

---

## 9. Calibration (`Calib_Load` 0x65C4) — certain

48 bytes at flash `0xFC00`, copied to RAM `0x20001624`:

| Offset | Content |
|---|---|
| 0x00 | checksum: byte sum of offsets 0x02..0x2F |
| 0x02 | gain (Q14), purpose not traced (input voltage, inferred) |
| 0x04 + n*2 | `gainV[n]`, voltage gain slot n (Q14, 0x4000 = 1.0) |
| 0x14 + n*2 | `gainI[n]`, current gain slot n (Q14) |
| 0x24..0x29 | 6 id bytes, written by host command `AC` (unit id, inferred); cleared by defaults |
| 0x2A..0x2D | unused |
| 0x2E | marker `0xAA55` |

- Gains outside 1.0 ± 0x0CCD (±20 %) are reset to 1.0 (`Calib_ClampGains`).
- Bad marker or checksum → all gains 1.0.
- The factory calibration (host command `FE 10`, then per-slot steps) writes this block. Host command `AC` rewrites it with new id bytes.
- No stock command reads the gains back. Backup, readout and reuse: `docs/calibration_readout.md`, `src/bsp/slave/slave_calib.h`, `tools/calib_decode.py`.
