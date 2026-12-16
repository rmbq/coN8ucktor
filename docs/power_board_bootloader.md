# Power board bootloader: what is known before reflashing

The power board (HC32F030) has a vendor bootloader at `0x0000`–`0x37FF`. The screen board uses it to update the power board application over the normal UART link. A replacement power board firmware has to go through it, unless every board is flashed over SWD.

**The bootloader image itself is not available.** The update file (`Firmware.fwd`) carries only the power board application, `0x3800`–`0xBAFF`. Everything below is read from the two programs that talk to the bootloader:
- **power board application** `NXSLAVEP` 1.2.0.7: `Boot_EnterBootloader` 0xB2E0, `HostLink_HandleFrame` 0xB304, `Reset_Handler` 0xB984, info table 0xBA34;
- **screen board** `NXHOSTP` 2.2.0.4: `SlaveUpdate_Process` 0x19C9A, `SlaveLink_HandleReply` 0x19B20, `Checksum32` 0x19ED8.

Confidence marks:
- **certain:** read from the code.
- **inferred:** a conclusion from the code or from how the product is used, not checked on the bootloader.
- **unknown:** needs the bootloader image (section 7).

---

## 1. Flash map — certain, except where marked

| Range | Size | Content |
|---|---|---|
| `0x0000`–`0x37FF` | 14 KB | vendor bootloader (not in the update file) |
| `0x3800`–`0xBAFF` | 33 536 bytes | stock application image |
| `0xBB00`–`0xE7FF` | 11 520 bytes | erased and written with padding by every stock update (end of the update region) |
| `0xE800`–`0xFBFF` | 5 KB | not touched by the stock update; not used by the stock application |
| `0xFC00`–`0xFDFF` | 512 bytes | factory calibration (`docs/calibration_readout.md`) |
| `0xFE00`–`0xFFFF` | 512 bytes | stock settings |

The update region `0x3800`–`0xE7FF` (`0xB000` bytes) comes from two places that agree:
- the erase, write and verify commands of the screen board (section 4);
- the size field of the application's info table (section 3).

## 2. How the application enters the bootloader (`F0`) — certain

`HostLink_HandleFrame`, command `F0`:
1. `Safety_AllOff()`: all power stages off.
2. Busy-wait 100 ticks of the system tick counter at `0x2000174C` (about 100 ms).
3. `Boot_EnterBootloader()`: disable interrupts, then write `0x05FA0004` to `AIRCR` (`0xE000ED0C`). This is a plain `NVIC_SystemReset`.

The application writes **no flag** before the reset: no RAM magic, no flash flag. So the bootloader decides by itself, after the reset, whether to stay or to start the application. **Inferred:** it either reads the reset cause (software reset = stay) or listens for update commands during a time window after every reset. The screen board waits 1000 ms after `F0`, then runs discovery again and expects every board to answer from its bootloader (section 4).

**Unknown:** which of the two it is, and whether a power-on reset also enters the bootloader. This decides how a board with a broken application can be recovered (section 6).

## 3. Info tables and vector table — certain

**Application info table** at `0xBA34`, 28 bytes. Vector table slots 7–10 (reserved on Cortex-M0+) all hold `0x0000BA34`.

| Offset | Bytes in 1.2.0.7 | Content |
|---|---|---|
| 0x00 | `33 CC 55 AA` | magic, u32 `0xAA55CC33` |
| 0x04 | `NXSLAVEP` | name, 8 ASCII bytes |
| 0x0C | `01 00 00 02` | hardware version 1.0.0.2 (inferred meaning) |
| 0x10 | `01 02 00 07` | software version 1.2.0.7 |
| 0x14 | `00 38 00 00` | application base, u32 `0x3800` |
| 0x18 | `00 B0 00 00` | application region size, u32 `0xB000` |

**Inferred:** the bootloader finds this table through vector slot 7 of the application and checks the magic before it starts the application. The application uses the same convention for the bootloader, below.

**Bootloader info table.** `HostLink_HandleFrame_frag_0000B2A4` reads the word at address `0x1C`, which is slot 7 of the bootloader's own vector table. It accepts the value only if it is word-aligned, not negative and below `0x3801`. Otherwise it uses 0. The `D2` and `E0` replies then copy 8 bytes from offsets `0x0C`..`0x13` of that table: the bootloader's hardware and software versions. These are the "8 bootloader bytes" in `docs/power_board_protocol.md` sections 4 and 5.

**Vector table relocation.** `Reset_Handler` (0xB984) writes `0x3800` to `VTOR` (`0xE000ED08`) itself, or `0x20003800` when it runs from RAM. Then it calls `SystemInit` and `__main`. The HC32F030 therefore has `VTOR`, and a replacement application must set it too. Do not count on the bootloader to set it.

## 4. Stock update sequence (screen board side) — certain

The screen board compares the version in each board's `D2` reply with the image it carries at its own flash `0x3A000`. It also starts an update when a board answers `D3` with byte 1 = 0, which means "in the bootloader" (`SlaveUpdate_Evaluate`). On a mismatch it runs this sequence (`SlaveUpdate_Process` states 7 → 8 → 9 → 10 → 11):

| Step | Frame DATA | Sent to | Timeout | Success | On failure |
|---|---|---|---|---|---|
| Enter | `F0` | broadcast | – | 1000 ms pause, then discovery (`D0`, `D2`) | – |
| Wait for the bootloader | `D0`, `D2` | broadcast | 200 ms per `D2` | every board answers `D3` with byte 1 = 0 | a board still in its application: 500 ms, then `F0` again |
| Erase | `F2 00`, u32 `0x00003800`, u32 `0x0000B000` | each board in turn | 5000 ms | `F3`, DATA[2] = 0 | update aborted, error 3 |
| Write | `F4 00`, u32 address, 128 bytes | each board, then the next page | 200 ms | `F5`, DATA[6] = 0 | update aborted, error 5 |
| Verify | `F6 35 00`, u32 `0x00003800`, u32 `0x0000B000`, u32 sum | each board in turn | 500 ms | `F7`, DATA[2] = 0 | update aborted, error 7 |
| Start | `FC CA` | each board in turn | 500 ms | `FD` | – |

- **Write:** 352 pages of 128 bytes, slave address `0x3800`..`0xE780`, from screen flash `0x3A000`..`0x44FFF`. Each page goes to every board before the address advances.
- **Verify sum:** the 32-bit sum of the `0x2C00` little-endian words of the whole `0xB000`-byte region (`Checksum32`). The bytes past the end of the image are the padding stored in the screen flash.
- **After the last `FD`** the screen board resets itself (write to `AIRCR`). Discovery then runs again.
- **The bootloader takes part in discovery** (certain from the screen side): it answers `D0` and `D2` and chains the next board like the application, and its `D3` has byte 1 = 0 (the application sends 1). The screen board copies `D3` bytes 1..29 without checking the length, so the length of the bootloader's `D3` is not known.
- The `F2`–`FC` frames are addressed to board addresses 3, 4, 5, … (index + 3): the addresses that the **bootloader** took in the discovery after `F0`.
- The screen board checks only the command and the status byte of `F3`, `F5`, `F7` and `FD`, not the sender.
- On a failure the screen board goes back to discovery. The boards are still in their bootloader, so the update starts again at the erase. It retries for ever.

The custom screen firmware `screen_fw/` runs the same sequence with three changes: it starts only from its menu, or by itself once after start-up when a board answers from its bootloader; it gives up after 3 attempts; and after `FC` it checks each board's version instead of resetting itself (`screen_fw/README.md`, "Power board update").

## 5. Is the calibration safe during an update? — inferred: yes, with the stock parameters

- The erase request covers `0x3800`–`0xE7FF`. It ends `0x1400` bytes (10 sectors) below the calibration sector at `0xFC00`.
- No step writes above `0xE7FF`.
- Every unit leaves the factory calibrated, and the stock screen firmware reflashes the power boards whenever their version differs. No recalibration follows an update. If the bootloader erased more than it was asked to, updated units would lose their calibration.

What is **not** verified: whether the bootloader honours other base and size values, or rejects them. Until the bootloader is analysed, send **exactly** the stock `F2` and `F6` parameters (`0x3800`, `0xB000`). Make a SWD backup of the calibration first (`docs/calibration_readout.md` section 3).

## 6. Rules for a replacement power board application

These keep the stock update path working. They come from sections 2–4, and they are needed until the bootloader is analysed:

1. **Link at `0x3800`, at most `0xB000` bytes.** Pad the image with `0xFF` to `0xB000` bytes, so that the `F6` sum covers known bytes. This is smaller than the `0xFC00` limit in `docs/calibration_readout.md` section 4, which applies only to SWD flashing.
2. **Set `VTOR = 0x3800`** at the very start of `Reset_Handler`.
3. **Keep the info table.** Use the same 28-byte layout, magic `0xAA55CC33`, base `0x3800` and size `0xB000`, and point vector slots 7–10 at it. Change only the name and the version.
4. **Implement `F0` exactly like the stock firmware:** outputs off, about 100 ms, then `NVIC_SystemReset()`. This is the only known way back into the bootloader without SWD. A replacement application without `F0` can be updated again only over SWD, unless power-on also enters the bootloader (unknown).
5. **Answer `D2` like the stock firmware**, including the version field, so that the stock screen firmware can still discover the board. The stock screen firmware reflashes every board whose version differs from its own image. With the stock screen firmware in place, a replacement power board firmware is therefore overwritten at the next start-up. Use it only together with a custom screen firmware, or report the stock version.
6. **The link address does not need to survive the reset.** After `F0` the screen board runs discovery again, and the bootloader takes its address from `D2` itself (section 4). Keeping the application's address in RAM at `0x200015E4` is not needed.

**First test on one board, with a SWD probe connected and a full SWD backup made:** a small application that follows rules 1–4, keeps every output off, and only answers `00`, `D2`, `E0` and `F0`. Flash it through the stock path, check that it starts, then send `F0` and flash the stock image back. This proves the round trip before any power stage is driven.

## 7. Open points — need the bootloader image

- Entry condition after reset: reset cause, time window, or both. What happens at power-on with a valid and with an invalid application.
- What it checks before it starts the application: magic, `F6` sum, a stored "valid" flag (where?), the size field.
- Whether a power loss during an update leaves the board in the bootloader (recoverable) or starts a half-written application.
- The base and size values that `F2`, `F4` and `F6` accept, and whether `F2` can erase `0xFC00`.
- The full layout of its `D3` reply, and the source address it puts in its replies.
- Any other commands (`F8`, `FA`, a read command).

**How to get the image:**
1. **SWD read-out**, as in `docs/calibration_readout.md` section 3. `savemem 0x0 0x10000` saves the bootloader and the calibration in one file. Put the file in `firmware/` as `NXSLAVEP_boot_0x00000000.bin` and analyse it like the application (`tools/ghidra/`).
2. **If flash read protection blocks SWD:** flash a small dump application through the stock update path (section 4 and rules 1–4). It answers one extra command, for example `B0` with a u32 address and a u8 length, with the flash bytes at that address. Code running on the chip can read its own flash even when the debugger cannot. Read `0x0000`–`0x37FF`, then send `F0` and reflash the stock image.
