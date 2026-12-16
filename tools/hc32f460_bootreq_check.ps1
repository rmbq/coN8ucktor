<#
.SYNOPSIS
    Check the "Reboot to bootloader" request of the screen firmware on a board
    without the vendor bootloader (screen_nobl), over SWD with an ST-Link V2.

.DESCRIPTION
    "Reboot to bootloader" writes 6 half-words 0x1234 to the retention SRAM at
    0x200F0000 and then requests a system reset (AIRCR = 0x05FA0004), exactly
    like the stock firmware (PcCmd_AppUpdateReset, 0x0001A50C). The vendor
    bootloader reads that request after the reset and stays in update mode.

    On a screen_nobl board there is no bootloader: the firmware restarts. The
    request is still written, and the retention SRAM keeps it across the
    reset. This script checks that:
      1. it clears the 6 half-words at 0x200F0000 and reads them back (0x0000);
      2. you run Settings > Reboot to bootloader > Reboot on the board;
      3. it reads them again: all 6 must be 0x1234.
    A pass shows that the request is written, that the reset happens, and that
    the firmware's own startup does not overwrite the request. That is all the
    bootloader needs from the application.

    The script connects without a reset (reset_config none) and writes only the
    12 bytes of the request area. It never touches the flash.

    Only for a board whose flash is readable over SWD (screen_nobl). A stock,
    protected chip reads 0 everywhere; the script stops in that case.

    Needs the OpenOCD of the PlatformIO package "tool-openocd" (2025 build).

.EXAMPLE
    .\tools\hc32f460_bootreq_check.ps1
    .\tools\hc32f460_bootreq_check.ps1 -ReadOnly
#>
param(
    # Only read the request area, do not clear it and do not wait for a key.
    [switch]$ReadOnly
)

$ErrorActionPreference = 'Stop'

$oocd = Join-Path $env:USERPROFILE '.platformio\packages\tool-openocd'
$exe = Join-Path $oocd 'bin\openocd.exe'
$scripts = Join-Path $oocd 'openocd\scripts'
if (-not (Test-Path $exe)) {
    throw "OpenOCD not found at $exe. Install the PlatformIO package tool-openocd."
}
$cfg = Join-Path $PSScriptRoot 'hc32_stlink.cfg'

$ReqAddr = '0x200f0000'
$Magic = 0x1234

# Run OpenOCD with one command line and return the values printed after "tag".
function Invoke-Oocd([string]$tcl, [string]$tag) {
    # OpenOCD logs to stderr; with 'Stop', PowerShell 5.1 would throw on it.
    $ErrorActionPreference = 'Continue'
    $out =& $exe -s $scripts -f $cfg -c 'reset_config none' -c "init; $tcl; shutdown" 2>&1 |
        ForEach-Object { "$_" }
    $line = $out | Where-Object { $_ -match "^$tag " } | Select-Object -Last 1
    if (-not $line) {
        $out | Select-Object -Last 8 | ForEach-Object { Write-Host "  $_" }
        throw "OpenOCD gave no result. Is the board powered and SWD wired?"
    }
    return ($line -replace "^$tag ", '').Trim() -split '\s+' |
        ForEach-Object { [Convert]::ToUInt32($_.Replace('0x', ''), 16) }
}

function Format-Words($vals) {
    ($vals | ForEach-Object { '0x{0:x4}' -f $_ }) -join ' '
}

# The flash at 0x0 holds the vector table (initial SP in RAM): a protected
# stock chip reads 0 there, an erased chip 0xFFFFFFFF.
$id = Invoke-Oocd 'echo [concat ID [read_memory 0xE000ED00 32 1] [read_memory 0x0 32 1]]' 'ID'
'CPUID = 0x{0:x8}, [0x0] = 0x{1:x8}' -f $id[0], $id[1] | Write-Host
if ($id[1] -eq 0 -or $id[1] -eq 0xFFFFFFFF -or ($id[1] -band 0xFFF00000) -ne 0x1FF00000) {
    throw 'No screen_nobl image at 0x0 (protected stock chip or blank flash). Stopped.'
}

if (-not $ReadOnly) {
    $v = Invoke-Oocd "mwh $ReqAddr 0 6; echo [concat REQ [read_memory $ReqAddr 16 6]]" 'REQ'
    Write-Host "Request area cleared: $(Format-Words $v)"
    if (($v | Where-Object { $_ -ne 0 }).Count -ne 0) {
        throw 'The request area did not clear. Retention SRAM not writable?'
    }
    Write-Host ''
    Write-Host 'On the board: FUNC long > Reboot to bootloader > FUNC > choose Reboot > FUNC.'
    Write-Host 'Wait until the screen has restarted (working screen back).'
    Read-Host 'Then press Enter here'
}

$v = Invoke-Oocd "echo [concat REQ [read_memory $ReqAddr 16 6]]" 'REQ'
Write-Host "Request area: $(Format-Words $v)"
$hits = ($v | Where-Object { $_ -eq $Magic }).Count
if ($hits -eq 6) {
    Write-Host 'PASS: 6 of 6 half-words are 0x1234 after the reset.'
    exit 0
}
Write-Host "FAIL: $hits of 6 half-words are 0x1234 (the stock code needs at least 3)."
exit 1
