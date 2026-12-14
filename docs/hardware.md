# N Series hardware reference (from firmware 2.2.0.4)

Everything below was read out of the vendor firmware (`NXHOSTP` 2.2.0.4 host, `NXSLAVEP` 1.2.0.7 slave) by static analysis. Each item names the function it comes from (addresses are in `analysis/*/functions.tsv`).

Confidence marks:
- **certain**: the value is an argument or register write in the code, checked in the disassembly.
- **inferred**: the role or meaning is deduced from how the code uses it.
- **open**: not resolved yet; see "Open points" at the end.

Pin numbers below are port + pin (`PB14` = port B pin 14). Neither MCU datasheet was available for this work, so physical package pin numbers are not listed.

---

## 1. Host board (screen + USB): HDSC HC32F460 (marked DT52048)

### 1.1 Clocks (`SystemClock_Init` 0x21844) — certain

| Item | Value |
|---|---|
| XTAL | enabled and waited for (`CLK_XtalCmd(1)`); frequency not used by the PLL settings below |
| HRC | enabled; frequency set by ICG1 bit 0 in flash at `0x00000404` (bootloader area): 0 = 20 MHz, 1 = 16 MHz |
| MPLL | HRC 20 MHz: M=2, N=32, P=Q=R=2 → **160 MHz**; HRC 16 MHz: M=1, N=21, P=Q=R=2 → **168 MHz** |
| UPLL | HRC 20 MHz: M=2, N=24, P=Q=R=5; HRC 16 MHz: M=2, N=36, P=Q=R=6 → **48 MHz** USB clock (`CLK_SetUsbClkSource(0xB)`) |
| System clock source | MPLL (`CLK_SetSysClkSource(5)`) |
| Bus dividers | HCLK /1, EXCLK /2, PCLK0 /1, PCLK1 /2, PCLK2 /4, PCLK3 /4, PCLK4 /2 |
| Flash / SRAM wait | `SRAM_SetWait(5)` + EFM wait set before the PLL switch; `SRAM_Init` all blocks |
| Enabled RAM clocks | FCG0: SRAMH, SRAM12, SRAM3, SRAMRET |

**Inferred:** the PLL source is HRC, not XTAL. Only HRC gives a 48 MHz UPLL with these factors. The code that selects the PLL source was not seen; check `CMU_PLLCFGR.PLLSRC` on the hardware.

### 1.2 Pin map — certain unless marked

| Pin | Mode | Function | Source |
|---|---|---|---|
| PA3 | analog | input-voltage sense, ADC1 channel (PA3) | `Adc_HwInit` |
| PA8 | func 37 (`0x25`) | **USART2 RX** — link to the power board | `SlaveUart_Init` |
| PA10 | func 36 (`0x24`) | **USART2 TX** — link to the power board | `SlaveUart_Init` |
| PA11 | func 10 | USB FS D− | `USB_OTG_BSP_Init` |
| PA12 | func 10 | USB FS D+ | `USB_OTG_BSP_Init` |
| PA13 | func 32 (`0x20`) | **USART1 TX** — PC serial link (this is also SWDIO) | `PcUart_Init` |
| PA14 | func 33 (`0x21`) | **USART1 RX** — PC serial link (this is also SWCLK) | `PcUart_Init` |
| PA15 | output push-pull, starts low | driven high by `ADC_Task` (role inferred: input-voltage / USB-PD request, next to the CH224K) | `Key_GpioInit`, `ADC_Task` |
| PB1 | func 5 | Timer A PWM (buzzer, see 1.4; unit inferred) | `Board_GpioInit` |
| PB2 | output push-pull | LCD **D/C** (low = command, high = data) | `Lcd_GpioInit`, `Lcd_WriteCommand` |
| PB3 | func 4 | Timer A PWM (backlight or status LED, see 1.4) | `Board_GpioInit` |
| PB4 | input, pull-up | **push button** (read by `Key_Scan`) | `Key_GpioInit` |
| PB5 | output push-pull | **slave chain start**: set high after the slave handshake | `ChainOut_Enable` |
| PB10 | func 44 (`0x2C`) | **SPI4 MOSI** (LCD) | `Lcd_GpioInit` |
| PB12 | func 4 | Timer A PWM (backlight or status LED, see 1.4) | `Board_GpioInit` |
| PB13 | output push-pull | LCD **RESET** (active low) | `Lcd_InitController` |
| PB14 | output push-pull | LCD **CS** (active low) | `Lcd_WriteCommand` |
| PB15 | func 47 (`0x2F`) | **SPI4 SCK** (LCD) | `Lcd_GpioInit` |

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

### 1.4 Timers, backlight, LED, buzzer

| Timer | Setup | Use | Source |
|---|---|---|---|
| TMRA1 (`0x40015000`) | PCLK1/1, period 4200 (≈19 kHz), compare ch 7 | **LCD backlight** PWM (`Backlight_SetDuty`, 6 levels in `Backlight_SetLevel`) | `Board_GpioInit` |
| TMRA2 (`0x40015400`) | PCLK1/1, period 4200, compare ch 1 | **status LED**: solid at compare 1600, breathing ramp up to 1400 (`Led_Breathe`) | `StartTask` |
| TMRA3 (`0x40015800`) | PCLK1/64, period 525, compare ch 3; port control register toggled | **buzzer** tone (`Buzzer_Tick` changes period and compare) | `Board_GpioInit`, `Buzzer_Tick` |
| TMR0 unit 2 (`0x40024400`) | period PCLK-derived (`CLK_GetClockFreq` / 0x1900) | ADC trigger | `Adc_Init` |

**Open:** pins PB1 (func 5), PB3 (func 4) and PB12 (func 4) are the three Timer A outputs. The PB1 → TMRA3 assignment rests on func 5 being the "Timer A 3–6" group, which is from memory, not the datasheet. Which of PB3/PB12 is TMRA1 ch7 (backlight) and which is TMRA2 ch1 (LED) needs the HC32F460 pin-function table.

### 1.5 Communication

| Link | Peripheral | Pins | Settings | DMA / IRQ |
|---|---|---|---|---|
| PC serial | USART1 (`0x4001D000`) | PA13 TX, PA14 RX | 115200 8N1 | RX: IRQ (src 0x117 RI, 0x116 EI), 128-byte ring; TX: DMA1 ch2, 0x118-byte buffer |
| Power board | USART2 (`0x4001D400`) | PA10 TX, PA8 RX | 115200 8N1 | RX: IRQ (src 0x11C RI, 0x11B EI), 256-byte ring; TX: DMA2 ch1, 0x11D-byte buffer |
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

## 2. Power board (8 channels): HDSC HC32F030J8TA

Ports are coded as in the HC32F030 DDL: `GpioPortA = 0x00`, `B = 0x40`, `C = 0x80`, `D = 0xC0`.

### 2.1 Clocks (`SystemClock_Init` 0x8EC4) — certain

- Flash wait cycle set first (`Flash_SetWaitCycle(1)`), then RCH trim loaded.
- PLL from RCH (4 MHz) × 12 = **48 MHz**, used as system clock; HCLK = PCLK = 48 MHz.
- `SystemCoreClock / 10000 = 4800` gives the PWM period used everywhere below.

### 2.2 Pin map — certain unless marked

| Pin | Mode | Function | Source |
|---|---|---|---|
| PA0 | AF7 | PWM (base timer group, see 2.3) | `PowerHw_PwmInit` |
| PA1, PA2, PA3 | analog | ADC inputs AIN1..AIN3, fed through the 8:1 mux | `Adc_Init` |
| PA4 | AF5 | PWM (advanced timer group) | `PowerHw_PwmInit` |
| PA5 | output open-drain, starts high | indicator output (role inferred: slot LED) | `Board_GpioInit`, `Board_UpdateOutputs` |
| PA6 | output push-pull, starts low | auxiliary power output (`Out_PA6_Set`; role inferred: fan or power path) | `Board_GpioInit` |
| PA7 | output push-pull, starts low | **chain out** to the next board: low on cmd `D0`, high after taking an address with `D2` | `Board_GpioInit`, `HostLink_HandleFrame` |
| PA8 | AF6 | PWM (advanced timer group) | `PowerHw_PwmInit` |
| PA9 | AF1 output | **UART0 TX** to the host | `HostUart_Init` |
| PA10 | AF1 input | **UART0 RX** from the host | `HostUart_Init` |
| PA11 | AF7 | PWM (advanced timer group) | `PowerHw_PwmInit` |
| PA12 | input, pull-up | **chain in** from the previous board / host PB5 | `Board_GpioInit` |
| PA15 | output push-pull, starts low | indicator output (role inferred) | `Board_GpioInit` |
| PB0, PB1 | AF4 | PWM (advanced timer group) | `PowerHw_PwmInit` |
| PB2 | output push-pull, starts low | indicator output (role inferred) | `Board_GpioInit` |
| PB3 | AF4 | PWM (TIM3 group) | `PowerHw_PwmInit` |
| PB4 | AF6 | PWM (TIM3 group) | `PowerHw_PwmInit` |
| PB5 | output open-drain, starts high | indicator output (role inferred) | `Board_GpioInit` |
| PB6, PB7 | AF3 | PWM (base timer group) | `PowerHw_PwmInit` |
| PB8 | AF4 | PWM (base timer group) | `PowerHw_PwmInit` |
| PB9 | output push-pull, starts low | indicator output (role inferred) | `Board_GpioInit` |
| PB10 | AF5 | PWM (TIM3 group) | `PowerHw_PwmInit` |
| PB11 | AF5 | PWM (advanced timer group) | `PowerHw_PwmInit` |
| PB12 | output push-pull, starts low | indicator output (role inferred) | `Board_GpioInit` |
| PB13 | AF5 | PWM (base timer group) | `PowerHw_PwmInit` |
| PB14 | AF3 | PWM (TIM3 group) | `PowerHw_PwmInit` |
| PB15 | AF3 | PWM (base timer group) | `PowerHw_PwmInit` |
| PC13 | output | **mux select A** (bit 0) | `AnalogMux_Select` |
| PC14 | output | **mux select B** (bit 1) | `AnalogMux_Select` |
| PC15 | output | **mux select C** (bit 2) | `AnalogMux_Select` |
| PD1 | output push-pull, starts high | **main power enable, active low** (`Out_PD1_Set(on)` writes `!on`) | `Board_GpioInit` |
| PD6, PD7 | output open-drain, starts high | indicator outputs (role inferred) | `Board_GpioInit` |

### 2.3 Power stage PWM (`PowerHw_PwmInit` 0x6010, `PowerHw_SetChargePwm` 0x5F38, `PowerHw_SetDischargePwm` 0x5F9E) — certain

All 16 outputs run at **10 kHz**: period 4800 counts at 48 MHz, PWM mode 2/3, buffered.

| Timer group | Units | Pins (with AF) | Compare at start |
|---|---|---|---|
| TIM3 | TIM3 CH0A, CH0B, CH1A, CH1B | PB3 AF4, PB4 AF6, PB10 AF5, PB14 AF3 | 2000 |
| Base timers | TIM0, TIM1, TIM2 (CHA, CHB each) | PA0 AF7, PB15 AF3, PB13 AF5, PB6 AF3, PB7 AF3, PB8 AF4 | 2000 |
| Advanced timers | TIM4, TIM5, TIM6 (A, B each) | PA4 AF5, PA8 AF6, PA11 AF7, PB0 AF4, PB1 AF4, PB11 AF5 | 1000 |

Logical channel → timer output (exact, from the disassembly):

| Slot | Charge PWM | Discharge PWM |
|---|---|---|
| 0 | TIM4 A | TIM1 A |
| 1 | TIM3 CH1B | TIM2 B |
| 2 | TIM1 B | TIM2 A |
| 3 | TIM4 B | TIM0 B |
| 4 | TIM0 A | TIM3 CH0B |
| 5 | TIM3 CH0A | TIM5 A |
| 6 | TIM3 CH1A | TIM5 B |
| 7 | TIM6 A | TIM6 B |

Values written (both setters clamp to 0..4800):
- **Charge** is inverted: **4800 = stage off**. `PowerHw_Init` and `PowerHw_StopChannel` write 4800. The regulation loop lowers the value to deliver current.
- **Discharge**: **0 = off**.
- At the end of `PowerHw_PwmInit` every slot is set to charge 4800 and discharge 0.

**Open:** which pin carries which timer output inside each group needs the HC32F030 alternate-function table.

### 2.4 Measurement — certain unless marked

- ADC (`0x40002400`) sequence of 3 channels: PA1, PA2, PA3. Interrupt on IRQ 24; trigger configured by `Adc_ConfigTrigger(…, 3, 0)`.
- External RS2251 8:1 mux selected by PC13/PC14/PC15 (`AnalogMux_Select(n)`, n = 0..7). 3 inputs × 8 positions = 24 readings per scan.
- **Inferred:** per slot, one battery voltage, one charge current and one discharge current (functions `Adc_ChannelVoltage`, `Adc_ChannelCurrent`).
- Filters, NTC table and scaling are in `src/slave/generated/adc/adc.c`.

### 2.5 Communication and misc

| Item | Value |
|---|---|
| Host link | UART0, PA9 TX / PA10 RX, 115200 8N1, RX by DMA ring (`HostLink_DmaInit`), polled every 1 ms |
| Daisy chain | PA12 in (pull-up), PA7 out; the host starts the chain with its PB5 |
| Watchdog | WDT (`wdt.c` line 93 config); fed in the main loop (`Wdt_Feed` writes `0x1E`, `0xE1`) |
| Tick | SysTick 1 ms; flags for 10 ms / 100 ms / 1 s tasks |
| Flash | bootloader `0x0000`–`0x37FF`; app from `0x3800` (region 0xB000); calibration and settings blocks with checksums |
| Boot request | `Boot_EnterBootloader` (cmd `F0`): all outputs off, ~100 ms, then system reset |

---

## 3. Safety notes for your own firmware

- **Power board defaults.** Before anything else, drive:
  - PD1 high (main power off);
  - every charge compare to 4800 and every discharge compare to 0, before the timers start;
  - PA6 low.

  The stock firmware does exactly this in `Board_GpioInit` and `PowerHw_PwmInit`.
- **Fast trip.** The stock slave cuts PD1 from an interrupt handler on over-current: `DMA_Channel0_IRQHandler` calls `Out_PD1_Set(0)`. `PowerHw_Task10ms` also cuts it on low input voltage. Keep an equivalent interrupt-speed trip; the 10 ms control loop alone is too slow for a buck stage.
- **Charge regulation.** It is a closed loop on measured current and voltage (`PowerHw_RegulateCharge`, `PowerHw_ChannelStateMachine`). Writing a fixed charge compare without that loop can over-charge a cell.
- **Host SWD.** Do not reuse PA13/PA14 for USART1 while you need SWD.
- **Recovery.** Keep the vendor bootloaders (host `0x0000`–`0x5FFF`, slave `0x0000`–`0x37FF`) untouched. With them in place a bad app can still be replaced over USB (host) and over the host link (slave).

## 4. Open points

1. HC32F460: pin ↔ Timer A unit/channel for PB1, PB3, PB12 (needs the datasheet pin-function table).
2. HC32F030: pin ↔ timer output inside each PWM group (needs the datasheet AF table).
3. HC32F460: PLL source register value (HRC expected); XTAL frequency.
4. Roles of the 8 slave indicator outputs and of host PA15 / slave PA6 (check on the board).

The HDSC datasheets (HC32F460 and HC32F030, "pin function" / "alternate function" tables) resolve 1 and 2 directly. They were not reachable from this environment.
