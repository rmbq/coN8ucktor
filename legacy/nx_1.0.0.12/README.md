# Legacy: NXHOST firmware 1.0.0.12

This folder holds the first analysis, of `https://www.isdt.co/down/firmwares/nx/Firmware.fwd`
(model `NXHOST`, host SW 1.0.0.12, slave `NXSLAVE` 1.0.0.8).

That file targets an older N Series hardware generation (GigaDevice GD32F30x-class host,
GD32F3x0 power board). It does not match the unit examined, which reports `NXHOSTP` and runs
firmware 2.2.0.4 on HDSC HC32F460 / HC32F030 MCUs. The current reconstruction is in `src/`
at the repository root.

Its hand-assigned names were used to seed the 2.2.0.4 analysis (`tools/match_functions.py`).
`tools/split_pseudocode.py` regenerates `src/*/generated` in this folder from `analysis/`.
