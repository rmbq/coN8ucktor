<#
.SYNOPSIS
    Unlock and erase the screen board MCU (HC32F460) over SWD with an
    ST-Link V2, then check the result.

.DESCRIPTION
    The stock screen board chip is protected: once it leaves reset, every bus
    access over SWD reads 0. Only the debug controller at 0xE0042000 stays
    reachable. Its full-erase request (FMCCTL.ERASEREQ) clears the flash and
    the protection, but the chip accepts it only while NRST is held low.

    WARNING: this erases the whole flash, the vendor bootloader included.
    Afterwards only the screen_nobl build boots (screen_fw/README.md).

    Default (erase):
      1. Hold NRST at GND before you start the script.
      2. Keep holding it until ">>> RILASCIA NRST ORA" appears (about 5 s
         after the request), then release it.
      3. The run ends with "Erase acknowledged (ERASEACK)".
      4. Power-cycle the board (power off, then on).

    -Check: run after the power cycle, NRST not touched. Every line must show
    CPUID=0x410fc241 and [0x0]=0xffffffff. DHCSR=0x01090001 (core in
    lockup) is normal on a blank chip.

    Needs the OpenOCD of the PlatformIO package "tool-openocd" (2025 build,
    st-link driver). The older tool-openocd@3.1200.0 (0.12.0, HLA driver only)
    fails with "Debug adapter doesn't support 'swd' transport".

.EXAMPLE
    .\tools\hc32f460_unlock_erase.ps1
    .\tools\hc32f460_unlock_erase.ps1 -Check
#>
param(
    [switch]$Check
)

$ErrorActionPreference = 'Stop'

$oocd = Join-Path $env:USERPROFILE '.platformio\packages\tool-openocd'
$exe = Join-Path $oocd 'bin\openocd.exe'
$scripts = Join-Path $oocd 'openocd\scripts'
if (-not (Test-Path $exe)) {
    throw "OpenOCD not found at $exe. Install the PlatformIO package tool-openocd."
}

$cfg = Join-Path $PSScriptRoot 'hc32_stlink.cfg'
$boot = Join-Path $PSScriptRoot 'hc32_catch_boot.tcl'
$erase = Join-Path $PSScriptRoot 'hc32f460_erase.tcl'

if ($Check) {
    $cmd = 'init; hc32_watch 8 250 99; shutdown'
} else {
    Write-Host 'Hold NRST at GND now, and keep holding it until ">>> RILASCIA NRST ORA" appears.'
    Read-Host 'Press Enter when NRST is held low'
    $cmd = 'init; hc32f460_unlock_erase reset; shutdown'
}

& $exe -s $scripts -f $cfg -f $boot -f $erase -c $cmd
exit $LASTEXITCODE
