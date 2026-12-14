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

- [ ] **Safe state first.** Call `SBSP_PowerSafeState()` before anything else: main power off (PD1 high), PA6 low.
- [ ] **PWM off before the timers start.** `SBSP_PwmInit()` sets every stage off before and after starting the timers.
  - Charge PWM is **inverted**: compare 4800 = off.
  - Discharge PWM: compare 0 = off.
- [ ] **Verify "off" on the bench** before `SBSP_MainPower(1)`: no cells inserted, scope on the stage outputs.
- [ ] **Fast over-current trip.** Cut main power (`SBSP_MainPower(0)`) from an interrupt on over-current, as the vendor does in `DMA_Channel0_IRQHandler`. The 10 ms control loop alone is too slow for a buck stage.
- [ ] **Closed-loop charging only.** Never run a fixed charge duty: regulate on measured current and voltage, as `PowerHw_RegulateCharge` and `PowerHw_ChannelStateMachine` do.
- [ ] **Keep the vendor bootloader.** Link the app at `0x3800` and never write `0x0000`–`0x37FF`. The host can then reflash the slave over the link.
- [ ] **Keep the factory calibration.** Back up the slave flash over SWD and decode it with `tools/calib_decode.py`. Never chip-erase; keep the app below `0xFC00`; load gains with `slave_calib.h`. See `docs/calibration_readout.md`.
- [ ] **Fix DDL names in `src/bsp/slave/bsp_slave.c`** against the HC32F030 DDL; check the timer output-polarity settings on the board.

## Packaging and update

- [ ] Wrap images with `tools/fwd_tool.py encrypt` for ISD Go.
- [ ] The bootloaders' acceptance checks (version, checksum) are not analysed yet. Test recovery over SWD before relying on the USB update path.
