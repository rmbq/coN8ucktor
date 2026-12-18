# N Series hardware reference (from firmware 2.2.0.4)

Everything below was read out of the vendor firmware (`NXHOSTP` 2.2.0.4 host, `NXSLAVEP` 1.2.0.7 slave) by static analysis. Each item names the function it comes from (addresses are in `analysis/*/functions.tsv`). Pin-function names come from the HDSC datasheets: HC32F460 (ZLG copy, Table 2-1/2-2) and HC32F030 Rev1.4 (PSEL table, two independent copies agree).

Confidence marks:
- **certain**: the value is an argument or register write in the code, checked in the disassembly, and the datasheet agrees.
- **inferred**: the role or meaning is deduced from how the code uses it.
- **open**: not resolved yet; see "Open points" at the end.

Pins are given as port + pin (`PB14`) and as the LQFP48 package pin (both MCUs are LQFP48 on this unit).

---

## 1. Host board (screen + USB): DT52048 (LQFP48)

The screen board processor is marked **DT52048**. It is handled here as HC32F460-compatible (512 KB flash, LQFP48), for these reasons:
- the firmware is built with HDSC's HC32F46x driver library (`hc32f46x_*.c` assert strings);
- every peripheral address it uses matches the HC32F460;
- every pin function it sets matches the HC32F460 datasheet's LQFP48 table.

So use the HC32F460 datasheet, reference manual and driver library for it. "HC32F460" below means this register and pin model, not the chip marking.

### 1.1 Clocks (`SystemClock_Init` 0x21844) — certain

| Item | Value |
|---|---|
| XTAL | `CLK_XtalCmd(1)` is called, but the wait loop after it polls flag 0 = HRC stable (`CMU_OSCSTBSR` bit 0), not XTAL ready. **No crystal found** on the board (PH0/PH1 = pins 5/6); the XTAL is never used, so none is needed |
| HRC | enabled; frequency set by ICG1 bit 0 in flash at `0x00000404` (bootloader area): 0 = 20 MHz, 1 = 16 MHz |
| MPLL | HRC 20 MHz: M=2, N=32, P=Q=R=2 → **160 MHz**; HRC 16 MHz: M=1, N=21, P=Q=R=2 → **168 MHz** |
| UPLL | HRC 20 MHz: M=2, N=24, P=Q=R=5; HRC 16 MHz: M=2, N=36, P=Q=R=6 → **48 MHz** USB clock (`CLK_SetUsbClkSource(0xB)`) |
| System clock source | MPLL (`CLK_SetSysClkSource(5)`) |
| Bus dividers | HCLK /1, EXCLK /2, PCLK0 /1, PCLK1 /2, PCLK2 /4, PCLK3 /4, PCLK4 /2 |
| Flash / SRAM wait | `SRAM_SetWait(5)` + EFM wait set before the PLL switch; `SRAM_Init` all blocks |
| Enabled RAM clocks | FCG0: SRAMH, SRAM12, SRAM3, SRAMRET |

**Inferred:** the PLL source is HRC, not XTAL. Only HRC gives a 48 MHz UPLL with these factors. The BSP selects HRC explicitly.

### 1.2 Pin map — certain unless marked

Port functions 32–63 depend on the pin's group: group 1 pins get USART1/USART2/SPI1/SPI2, group 2 pins get USART3/USART4/SPI3/SPI4 (HC32F460 Table 2-2).

| Pin | LQFP48 | Mode | Function | Source |
|---|---|---|---|---|
| PA3 | 13 | analog | input-voltage sense, ADC1 channel 3 | `Adc_HwInit` |
| PA8 | 29 | func 37, group 1 | **USART2 RX**, link to the power board | `SlaveUart_Init` |
| PA10 | 31 | func 36, group 1 | **USART2 TX**, link to the power board | `SlaveUart_Init` |
| PA11 | 32 | func 10 | USBFS_DM | `USB_OTG_BSP_Init` |
| PA12 | 33 | func 10 | USBFS_DP | `USB_OTG_BSP_Init` |
| PA13 | 34 | func 32, group 1 | **USART1 TX**, PC serial link (also SWDIO) | `PcUart_Init` |
| PA14 | 37 | func 33, group 1 | **USART1 RX**, PC serial link (also SWCLK) | `PcUart_Init` |
| PA15 | 38 | output push-pull, starts low | `IN` (pin 1) of the CH442E USB D+/D− switch, see "USB data switch" in section 4; driven high by `ADC_Task` | `Key_GpioInit`, `ADC_Task` |
| PB1 | 19 | func 5 | **buzzer**: TIMA_3_PWM4 | `Board_GpioInit` |
| PB2 | 20 | output push-pull | LCD **D/C** (low = command, high = data) | `Lcd_GpioInit`, `Lcd_WriteCommand` |
| PB3 | 39 | func 4 | **status LED**: TIMA_2_PWM2 | `Board_GpioInit` |
| PB4 | 40 | input, pull-up | **push button** (read by `Key_Scan`) | `Key_GpioInit` |
| PB5 | 41 | output push-pull | **slave chain start**: set high after the slave handshake | `ChainOut_Enable` |
| PB10 | 21 | func 44, group 2 | **SPI4 MOSI** (LCD) | `Lcd_GpioInit` |
| PB12 | 25 | func 4 | **LCD backlight**: TIMA_1_PWM8 | `Board_GpioInit` |
| PB13 | 26 | output push-pull | LCD **RESET** (active low) | `Lcd_InitController` |
| PB14 | 27 | output push-pull | LCD **CS** (active low) | `Lcd_WriteCommand` |
| PB15 | 28 | func 47, group 2 | **SPI4 SCK** (LCD) | `Lcd_GpioInit` |

**Debug port.** Two calls release the debug pins:
- `Reset_Handler` frees TDO (PB3), TDI (PA15) and TRST (PB4) with `PORT_DebugPortSetting(0x1C, Disable)`.
- `Key_GpioInit` then disables **all** debug pins, SWD included, with `PORT_DebugPortSetting(0x1F, Disable)`. PA13/PA14 become USART1.

**Consequence:** once the stock app runs, SWD is gone. For development:
- keep `PORT_DebugPortSetting(0x03, Enable)`, and
- move the PC serial link elsewhere, or use only USB.

### 1.3 LCD — certain

- Controller: ST7789-type command set, 240 × 320, RGB565.
- Bus: SPI4 master, **3-wire mode with software CS** (PB14), transmit only, SPI mode 0 (CPOL 0, CPHA 0), MSB first, clock = PCLK1/4 (20 MHz at 160 MHz system clock, 21 MHz at 168 MHz).
- Commands are sent as 8-bit frames. Pixel data and window coordinates go as 16-bit frames: `SPI4 CFG2.DSIZE` is switched to 0xC (16-bit) by `Lcd_WritePixels` and back to 0x4 (8-bit) afterwards.

Reset and init sequence (`Lcd_InitController` 0x19058), in order:

```
RST high, 10 ms; RST low, 10 ms; RST high, 10 ms
11                      sleep out, then 120 ms
B2 0C 0C 00 33 33       porch control
B7 35                   gate control
3A 05                   16-bit RGB565
36 C0                   MADCTL: MY | MX
21                      display inversion on
BB 1C                   VCOM
C2 01                   VDV/VRH enable
C3 55                   VRH
C4 20                   VDV
C6 0F                   frame rate (60 Hz)
D0 A4 A1                power control
E0 D0 00 05 0D 0F 2B 3B 44 4A 18 0F 0B 1F 22   positive gamma
E1 D0 00 05 0D 10 2B 3D 54 50 2F 1F 1F 1F 23   negative gamma
28                      display off (display on 0x29 is sent later by the GUI)
```

Drawing (`Lcd_SetWindow` 0x19016): `2A x0 x1`, `2B y0 y1` (each value one 16-bit frame), then `2C` and the pixel stream (16-bit frames).

### 1.4 Timers, backlight, LED, buzzer — certain

The DDL channel argument is 0-based (`TimeraCh1` = 0): the vendor's `TIMERA_*(unit, 7, …)` is channel 8.

| Timer | Setup | Pin | Use | Source |
|---|---|---|---|---|
| TMRA1 (`0x40015000`) | PCLK1/1, period 4200 (≈19 kHz), channel 8 | PB12 | **LCD backlight** PWM (`Backlight_SetDuty`, 6 levels in `Backlight_SetLevel`) | `Board_GpioInit` |
| TMRA2 (`0x40015400`) | PCLK1/1, period 4200, channel 2 | PB3 | **status LED**: solid at compare 1600, breathing ramp up to 1400 (`Led_Breathe`) | `StartTask` |
| TMRA3 (`0x40015800`) | PCLK1/64, period 525, channel 4 | PB1 | **buzzer** tone (`Buzzer_Tick` changes period and compare) | `Board_GpioInit`, `Buzzer_Tick` |
| TMR0 unit 2 (`0x40024400`) | period PCLK-derived (`CLK_GetClockFreq` / 0x1900) | – | ADC trigger | `Adc_Init` |

Cross-checks for the pin assignment:
- The datasheet lists PB12 func 4 = TIMA_1_PWM8, PB3 func 4 = TIMA_2_PWM2 and PB1 func 5 = TIMA_3_PWM4 (func 4 on PB1 would be TIMA_1_PWM7).
- The Klipper HC32F460 PWM table (func 4) gives the same result.

### 1.5 Communication

| Link | Peripheral | Pins | Settings | DMA / IRQ |
|---|---|---|---|---|
| PC serial | USART1 (`0x4001D000`) | PA13 TX, PA14 RX | 115200 8N1 | RX: IRQ (src 0x117 RI, 0x116 EI), 128-byte ring; TX: DMA1 ch2, 0x118-byte buffer |
| Power board | USART2 (`0x4001D400`) | PA10 TX, PA8 RX | 115200 8N1 | RX: IRQ (src 0x11C RI, 0x11B EI), 256-byte ring; TX: DMA2 ch1, 0x11D-byte buffer. Commands: `docs/power_board_protocol.md` |
| PC USB | USBFS (`0x400C0000`) | PA11 D−, PA12 D+ | HID, EP1 IN/OUT 64 bytes | USB global IRQ |

The frame format on all three is in `src/README.md` (link protocol).

### 1.6 Analog input (`Adc_HwInit`, `Adc_DmaInit`, `ADC_Task`) — certain

- ADC1 (`0x40040000`), one channel on PA3, sequence A.
- Triggered by TMR0 unit 2 through AOS (FCG0 AOS clock on).
- DMA2 channel 3 transfers 0x1C0 results; its block-complete IRQ (source 0x2F) is registered on IRQ015, priority 0x70.
- The handler averages 4 blocks and posts to the ADC task queue.
- Conversion: `Vin_mV = ((adc * 33000 >> 12) * 43 / 10 + 5) / 10`. Reference 3.3 V; divider ratio 4.3:1 (inferred from the constant).

### 1.7 Watchdog, flash, boot

| Item | Value |
|---|---|
| Watchdog | SWDT (`0x40049400`), started by the ICG configuration; refreshed every 2 ms in `User_Task` (`Wdt_Feed` writes `0x0123`, `0x3210` to RR) |
| Flash layout | bootloader `0x00000000`–`0x5FFF`; app `0x6000`–`0x79FFF`; settings `0x7A000` and a 0x40-byte record log from `0x7C000` |
| Boot request | 6 half-words at retention SRAM `0x200F0000`: `0x1234` = stay in bootloader, `0x5678` = reboot to app; then `AIRCR = 0x05FA0004` |
| Vector table | 160 entries at `0x6000`; peripheral interrupts are routed with `enIrqRegistration` (INTSEL) |

---

## 2. Power board (8 channels): HDSC HC32F030J8TA (LQFP48)

Ports are coded as in the HC32F030 DDL: `GpioPortA = 0x00`, `B = 0x40`, `C = 0x80`, `D = 0xC0`.

### 2.1 Clocks (`SystemClock_Init` 0x8EC4) — certain

- Flash wait cycle set first (`Flash_SetWaitCycle(1)`), then RCH trim loaded.
- PLL from RCH (4 MHz) × 12 = **48 MHz**, used as system clock; HCLK = PCLK = 48 MHz.
- `SystemCoreClock / 10000 = 4800` gives the PWM period used everywhere below.

### 2.2 Pin map — certain unless marked

| Pin | LQFP48 | Mode | Function | Source |
|---|---|---|---|---|
| PA0 | 10 | AF7 | TIM0_CHA: slot 4 charge | `PowerHw_PwmInit` |
| PA1, PA2, PA3 | 11, 12, 13 | analog | ADC inputs (AIN1..AIN3), fed through the 8:1 mux | `Adc_Init` |
| PA4 | 14 | AF5 | TIM5_CHA: slot 5 discharge | `PowerHw_PwmInit` |
| PA5 | 15 | output open-drain, starts high | LED matrix row data (see 2.5) | `Board_GpioInit`, `Board_UpdateOutputs` |
| PA6 | 16 | output push-pull, starts low | self-test / calibration switch: resistor divider to a SOT-23 transistor marked "13t" (see 4) | `Board_GpioInit` |
| PA7 | 17 | output push-pull, starts low | **chain out** to the next board: low on cmd `D0`, high after taking an address with `D2` | `Board_GpioInit`, `HostLink_HandleFrame` |
| PA8 | 29 | AF6 | TIM4_CHA: slot 0 charge | `PowerHw_PwmInit` |
| PA9 | 30 | AF1 output | **UART0_TXD** to the host | `HostUart_Init` |
| PA10 | 31 | AF1 input | **UART0_RXD** from the host | `HostUart_Init` |
| PA11 | 32 | AF7 | TIM4_CHB: slot 3 charge | `PowerHw_PwmInit` |
| PA12 | 33 | input, pull-down (`Gpio_Init` pull value 2 sets the PD register, offset 0x24; confirmed by the HDSC device header) | **chain in** from the previous board / host PB5 | `Board_GpioInit` |
| PA15 | 38 | output push-pull, starts low | LED matrix column, slots 0–1 | `Board_GpioInit` |
| PB0 | 18 | AF4 | TIM5_CHB: slot 6 discharge | `PowerHw_PwmInit` |
| PB1 | 19 | AF4 | TIM6_CHB: slot 7 discharge | `PowerHw_PwmInit` |
| PB2 | 20 | output push-pull, starts low | LED matrix column, slots 6–7 | `Board_GpioInit` |
| PB3 | 39 | AF4 | TIM3_CH0A: slot 5 charge | `PowerHw_PwmInit` |
| PB4 | 40 | AF6 | TIM3_CH0B: slot 4 discharge | `PowerHw_PwmInit` |
| PB5 | 41 | output open-drain, starts high | LED matrix row data (see 2.5) | `Board_GpioInit` |
| PB6 | 42 | AF3 | TIM1_CHB: slot 2 charge | `PowerHw_PwmInit` |
| PB7 | 43 | AF3 | TIM2_CHB: slot 1 discharge | `PowerHw_PwmInit` |
| PB8 | 45 | AF4 | TIM2_CHA: slot 2 discharge | `PowerHw_PwmInit` |
| PB9 | 46 | output push-pull, starts low | LED matrix column, slots 2–3 | `Board_GpioInit` |
| PB10 | 21 | AF5 | TIM3_CH1A: slot 6 charge | `PowerHw_PwmInit` |
| PB11 | 22 | AF5 | TIM6_CHA: slot 7 charge | `PowerHw_PwmInit` |
| PB12 | 25 | output push-pull, starts low | LED matrix column, slots 4–5 | `Board_GpioInit` |
| PB13 | 26 | AF5 | TIM1_CHA: slot 0 discharge | `PowerHw_PwmInit` |
| PB14 | 27 | AF3 | TIM3_CH1B: slot 1 charge | `PowerHw_PwmInit` |
| PB15 | 28 | AF3 | TIM0_CHB: slot 3 discharge | `PowerHw_PwmInit` |
| PC13 | 2 | output | **mux select A** (bit 0) | `AnalogMux_Select` |
| PC14 | 3 | output | **mux select B** (bit 1) | `AnalogMux_Select` |
| PC15 | 4 | output | **mux select C** (bit 2) | `AnalogMux_Select` |
| PD1 | 6 | output push-pull, starts high | **main power enable, active low** (`Out_PD1_Set(on)` writes `!on`) | `Board_GpioInit` |
| PD6 | 35 | output open-drain, starts high | LED matrix row data (see 2.5) | `Board_GpioInit` |
| PD7 | 36 | output open-drain, starts high | LED matrix row data (see 2.5) | `Board_GpioInit` |

### 2.3 Power stage PWM (`PowerHw_PwmInit` 0x6010, `PowerHw_SetChargePwm` 0x5F38, `PowerHw_SetDischargePwm` 0x5F9E) — certain

All 16 outputs run at **10 kHz**: period 4800 counts at 48 MHz, PWM mode 2, buffered. The TIM3 and base-timer outputs start at compare 2000, the advanced-timer outputs at 1000. All are forced to "off" right after the timers start (see below).

| Slot | Charge PWM | Pin | Discharge PWM | Pin |
|---|---|---|---|---|
| 0 | TIM4_CHA | PA8 | TIM1_CHA | PB13 |
| 1 | TIM3_CH1B | PB14 | TIM2_CHB | PB7 |
| 2 | TIM1_CHB | PB6 | TIM2_CHA | PB8 |
| 3 | TIM4_CHB | PA11 | TIM0_CHB | PB15 |
| 4 | TIM0_CHA | PA0 | TIM3_CH0B | PB4 |
| 5 | TIM3_CH0A | PB3 | TIM5_CHA | PA4 |
| 6 | TIM3_CH1A | PB10 | TIM5_CHB | PB0 |
| 7 | TIM6_CHA | PB11 | TIM6_CHB | PB1 |

The slot → timer mapping comes from the setter code. The pin column comes from the datasheet PSEL table at the AF numbers the code sets. The 16 pins land on exactly the 16 distinct timer outputs the code uses, which cross-checks both.

Values written (both setters clamp to 0..4800):
- **Charge** is inverted: **4800 = stage off**. `PowerHw_Init` and `PowerHw_StopChannel` write 4800. The regulation loop lowers the value to deliver current.
- **Discharge**: **0 = off**.
- At the end of `PowerHw_PwmInit` every slot is set to charge 4800 and discharge 0.

### 2.4 Measurement — certain unless marked

- ADC (`0x40002400`) sequence of 3 channels: PA1, PA2, PA3. Interrupt on IRQ 24; trigger configured by `Adc_ConfigTrigger(…, 3, 0)`.
- External RS2251 8:1 mux selected by PC13/PC14/PC15 (`AnalogMux_Select(n)`, n = 0..7). 3 inputs × 8 positions = 24 readings per scan.
- **Inferred:** per slot, one battery voltage, one charge current and one discharge current (functions `Adc_ChannelVoltage`, `Adc_ChannelCurrent`).
- Full measurement math (scaling, filters, NTC table, current zero, internal resistance) and the regulation loops: `docs/measurement_and_control.md`.

### 2.5 Slot LEDs: 4 × 4 multiplexed matrix (`Board_UpdateOutputs` 0x6CFE, called every 1 ms) — certain

The 8 "indicator" outputs form a scanned matrix with two LED bits per slot:
- **Columns** (push-pull, active high, one at a time): PA15 = slots 0–1, PB9 = slots 2–3, PB12 = slots 4–5, PB2 = slots 6–7.
- **Rows** (open-drain, active low): the LED bit is lit when the pin is driven low.
- Each 1 ms step turns all columns off, sets the four rows, turns one column on, then advances the column (4 ms full frame, 250 Hz).

| Column | PB5 | PA5 | PD6 | PD7 |
|---|---|---|---|---|
| PA15 | slot 0 bit 0 | slot 0 bit 1 | slot 1 bit 0 | slot 1 bit 1 |
| PB9 | slot 2 bit 0 | slot 2 bit 1 | slot 3 bit 0 | slot 3 bit 1 |
| PB12 | slot 4 bit 0 | slot 4 bit 1 | slot 5 bit 0 | slot 5 bit 1 |
| PB2 | slot 7 bit 0 | slot 7 bit 1 | slot 6 bit 0 | slot 6 bit 1 |

Note the swap in the last column: slot 7 is on PB5/PA5 and slot 6 on PD6/PD7.

The state byte for each slot is at RAM `0x2000172C + slot`; bits 0 and 1 drive a red/green LED pair. Patterns (`Led_ShowChannelState`): state 9 = bits 3 solid, state 10 = bits 2 solid, state 11 = bits 1 solid, state 3 = bit 0 blinking (200 ms on, 800 ms off), state 8 = off.

Observed on the unit: discharging = yellow (both bits, bits 3), finished = green. **Inferred:** bit 1 = green (finished = state 10, bits 2) and bit 0 = red (the blinking state 3 is then a red error blink). Confirm with `SBSP_LedSet(slot, 1)` → red, `SBSP_LedSet(slot, 2)` → green.

### 2.6 Communication and misc

| Item | Value |
|---|---|
| Host link | UART0, PA9 TX / PA10 RX, 115200 8N1, RX by DMA ring (`HostLink_DmaInit`), polled every 1 ms |
| Daisy chain | PA12 in (pull-down), PA7 out; the host starts the chain with its PB5 |
| Watchdog | WDT (`wdt.c` line 93 config); fed in the main loop (`Wdt_Feed` writes `0x1E`, `0xE1`) |
| Tick | SysTick 1 ms; flags for 10 ms / 100 ms / 1 s tasks |
| Flash | bootloader `0x0000`–`0x37FF`; app from `0x3800` (region 0xB000); calibration and settings blocks with checksums |
| Boot request | `Boot_EnterBootloader` (cmd `F0`): all outputs off, ~100 ms, then system reset |

---

## 3. Safety notes for your own firmware

The bring-up checklist is in `docs/TODO.md`. In short:
- **Main power:** PD1 high means off.
- **Stage "off" values:** charge compare 4800, discharge compare 0. Set them before the timers start.
- **Fast trips:** cut main power from an interrupt.
  - Under-voltage: `DMA_Channel0_IRQHandler` turns main power off when the input voltage drops below an armed threshold (`docs/measurement_and_control.md` section 4). Reproduce this.
  - Over-current: the stock firmware has **no** interrupt-level over-current trip. Slot current is limited only by the 10 ms regulation loops. Add your own trip; it matters more if you raise the current limits.
- **Charging:** closed-loop only.
- **Host SWD:** keep it on during development.
- **Bootloaders:** never overwrite them.

## 4. Open points

### USB data switch (host PA15)

The board check shows PA15 driving pin 1 of a WCH CH442E, a dual 2:1 analog switch for USB signals (MSOP-10, marked "442EE52", placed next to the CH224K USB-PD sink).

CH442E pins (WCH CH440/CH442 manual, section 4.2):

| Pin | Name | Function |
|---|---|---|
| 1 | IN | select: low = S1B/S1C, high = S2B/S2C |
| 9 | EN# | enable, active low |
| 4, 6 | DB, DC | common pins |
| 2, 8 | S1B, S1C | side 1, selected when IN is low |
| 3, 7 | S2B, S2C | side 2, selected when IN is high |
| 10 / 5 | VCC / GND | supply |

Firmware behaviour:
- PA15 is low after reset.
- `ADC_Task` drives it high at once on multi-board units. On single-board units it waits up to 40 s for the input to rise above 7 V. It drives PA15 high only when the input is still at or below 7 V; otherwise PA15 stays low.

Routing:
- **Checked on the board:** CH442E pins 3 and 7 (S2B/S2C, selected when IN is high) connect to MCU pins 32 and 33 (PA11 D−, PA12 D+). So **PA15 high = USB data to the MCU**.
- **Inferred:** the common pins are the USB-C D+/D− lines, and side 1 (pins 2 and 8, PA15 low) goes to the CH224K for fast-charge negotiation. The MCU gets the data lines when there is no high-voltage charger (input ≤ 7 V, e.g. a PC port) or the unit has its own supply.
- For your firmware: drive PA15 high to use the USB device (HID) interface. While PA15 is low the PC cannot see the device.

Resolved since the first version:
- Host crystal: none found on the board, and none needed. The vendor clock setup runs from HRC only; the BSP no longer enables or waits for the XTAL.
- Host PA15 (pin 38): drives `IN` (pin 1) of a WCH CH442E (MSOP-10, marked "442EE52"), next to the CH224K. Board check, see "USB data switch" below.
- Host Timer A pins: backlight PB12, status LED PB3, buzzer PB1.
- Power board PWM pins: complete table in 2.3.
- Power board "indicator" outputs: a 4 × 4 slot-LED matrix (2.5).

### Calibration switch (power board PA6)

**Board check:** PA6 goes through a two-resistor divider (series resistor and pull-down) to a SOT-23 part marked "13t", near the LM224. The marking is not in the usual SMD code lists. The divider-to-SOT-23 layout is the usual drive for a small transistor or MOSFET switch (inferred). What the switch connects has not been traced.

**Firmware use** (`src/slave/generated/app/self_test.c`), never during normal charging:
- `SelfTest_Begin` sets PA6 high and stops all slots.
- The calibration states set PA6 high with main power on, while they drive the discharge stages.
- After the current gain `gainI[n]` of a slot is computed and stored, PA6 goes low.
- The calibration entry state sets PA6 high before it loads default gains.
- A host test command sets PA6 to a host-supplied value together with raw PWM values.
- `Safety_AllOff` sets it low.

**Measured on the first board (2026-12-18):** PA6 moves the slot voltage sense of every slot to the cell side.
- PA6 low: the sense sits on the stage side of a series element after the charge stage. It reads about one diode drop high (618 mV at 13 mA, more with current) and, with the stage off, decays from the last output voltage to 0 V (time constant about 0.55 s). It never shows the cell at rest.
- PA6 high: with the stage off it reads the cell within 10 ms and stays there (1411 mV, meter 1417 mV, no offset); under the hold drive it also reads the cell. The charge current does not change with PA6, so the switch is in the sense path only.
- Under 1 A the PA6-high reading is the cell plus the slot contacts and wiring (1620 mV against 1460 mV on the cell, about 0.16 Ω on that slot).
- With PA6 high an empty slot reads 0 V within about 100 ms after its stage stops (no stored output voltage).

`power_fw` sets PA6 high at start-up (`CFG_SENSE_PA6` in `power_fw/src/app/config.h`). Why the vendor keeps it low in normal operation is not known.

Still open (need a look at the board):
1. **Slot LED colours.** Red/green pair (yellow = both). bit 1 = green, bit 0 = red is inferred; confirm with one test write (2.5).
