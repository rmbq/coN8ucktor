# TODO: before running custom firmware on the N Series charger

Checklist for bringing up your own firmware on the hardware described in `docs/hardware.md`, using the board-support layer in `src/bsp/`.

## Host (screen/USB board, DT52048)

- [ ] **Keep SWD available.** The stock app disables SWD and uses PA13/PA14 as USART1 (PC serial link).
  - Call `BSP_GpioInit(1)` (keep SWD).
  - Do not call `BSP_PcUartInit()` while you need the debugger.
- [ ] **Keep the vendor bootloader.** Link the app at `0x6000` and never write `0x0000`–`0x5FFF`. This keeps USB recovery through ISD Go possible.
- [x] **DDL names in `src/bsp/host/bsp_host.c`** fixed: the host BSP builds against HC32F460 DDL 2.2.1 in the PlatformIO project `screen_fw/`.
- [ ] **First flash of `screen_fw/`** on the board: back up the flash first, then check the items in `screen_fw/README.md` (whether the bootloader starts the image, HRC/PLL, LCD colours, VIN).

## Power board (HC32F030)

The custom firmware is `power_fw/` (register level, no DDL; see `power_fw/README.md`). Items it already covers in code are ticked; each still needs the bench check.

- [ ] **Bench bring-up of `power_fw/`** on one board: no cells, current-limited supply, scope on the stage outputs; then one cell at low current. Check list in `power_fw/README.md` "Before flashing".
- [x] **Safe state first.** (`power_fw/src/board/main.c`) Call `SBSP_PowerSafeState()` before anything else: main power off (PD1 high), PA6 low.
- [x] **PWM off before the timers start.** (`power_fw/src/board/hal_board.c`) `SBSP_PwmInit()` sets every stage off before and after starting the timers.
  - Charge PWM is **inverted**: compare 4800 = off.
  - Discharge PWM: compare 0 = off.
- [ ] **Verify "off" on the bench** before `SBSP_MainPower(1)`: no cells inserted, scope on the stage outputs.
- [x] **Fast input under-voltage trip.** (`power_fw`: ADC interrupt + 10 ms software check) Cut main power (`SBSP_MainPower(0)`) from the ADC interrupt when the input voltage drops below the armed threshold, as the vendor does in `DMA_Channel0_IRQHandler` (`docs/measurement_and_control.md` section 4).
- [x] **Fast over-current trip (not in the stock firmware).** (`power_fw`: ADC interrupt window, calibrated per slot) The vendor code has no interrupt-level over-current trip; only the 10 ms regulation loops limit slot current, which is too slow for a buck stage. Add one in the ADC interrupt.
- [x] **Closed-loop charging only.** (`power_fw/src/app/stage.c`) Never run a fixed charge duty: regulate on measured current and voltage, as `PowerHw_RegulateCharge` and `PowerHw_ChannelStateMachine` do.
- [ ] **Keep the vendor bootloader.** Link the app at `0x3800`, at most `0xB000` bytes, and never write `0x0000`–`0x37FF`. The host can then reflash the slave over the link. Follow the rules in `docs/power_board_bootloader.md` section 6: set `VTOR`, keep the info table, implement `F0`.
- [x] **Screen-side updater.** (`screen_fw/src/app/pb_client.c`, menu "Power board update") `screen_fw` embeds the padded `power_fw` image and flashes it with the stock `F0`–`FC` sequence; tested against the simulated bootloader only.
- [ ] **First update on a real board** through `screen_fw`: SWD backup of the power board first, probe connected (`docs/power_board_bootloader.md` section 6, "First test"). Check that the real bootloader answers `D2` with byte 1 = 0 and accepts the sequence.
- [ ] **Get the power board bootloader image** (SWD read-out, or a dump application through the stock update path) and analyse it. Open points: `docs/power_board_bootloader.md` section 7.
- [ ] **Keep the factory calibration.** Back up the slave flash over SWD and decode it with `tools/calib_decode.py`. Never chip-erase; keep the app below `0xFC00`; load gains with `slave_calib.h`. See `docs/calibration_readout.md`.
- [ ] **Timer output polarity on the board:** confirm that compare 4800 (charge) and 0 (discharge) keep every stage off on all three timer types. `src/bsp/slave/bsp_slave.c` (DDL sketch) is superseded by `power_fw/src/board/hal_board.c`.

## Packaging and update

- [ ] Wrap images with `tools/fwd_tool.py encrypt` for ISD Go.
- [ ] The bootloaders' acceptance checks (version, checksum) are not analysed yet. Test recovery over SWD before relying on the USB update path.
