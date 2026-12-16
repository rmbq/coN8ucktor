# Full erase of the HC32F460 (screen board) flash from OpenOCD. OpenOCD has
# no HC32F460 flash driver, and pyOCD's flash algorithm needs a halted core.
#
# WARNING: both procedures erase the whole flash, vendor bootloader included.
# Only the screen_nobl build boots afterwards (screen_fw/README.md).
#
#   hc32f460_unlock_erase reset   WORKS on the protected stock chip: the
#                                 full-erase request of the debug controller,
#                                 sent while NRST is held low. Wrapped by
#                                 tools/hc32f460_unlock_erase.ps1.
#   hc32f460_mass_erase           mass erase through the flash controller
#                                 (EFM) registers. Fails on the protected
#                                 chip ("EFM unlock failed (FAPRT = 0)");
#                                 untested on an unprotected one.
#
# Use (hold NRST at GND before starting, release it at the prompt):
#   openocd -s <openocd scripts> -f tools/hc32_stlink.cfg \
#       -f tools/hc32_catch_boot.tcl -f tools/hc32f460_erase.tcl \
#       -c "init; hc32f460_unlock_erase reset; shutdown"

set HC32_EFM        0x40010400
set HC32_EFM_FAPRT  [expr {$HC32_EFM + 0x00}]
set HC32_EFM_FRMC   [expr {$HC32_EFM + 0x08}]
set HC32_EFM_FWMC   [expr {$HC32_EFM + 0x0C}]
set HC32_EFM_FSR    [expr {$HC32_EFM + 0x10}]
set HC32_EFM_FSCLR  [expr {$HC32_EFM + 0x14}]

# ---------------------------------------------------------------------------
# Erase of a protected chip through the debug controller (DBGC, 0xE0042000).
#
# On the screen board the chip locks itself when it leaves reset: CPUID,
# DHCSR, flash and peripherals read 0 over SWD, so hc32f460_mass_erase below
# cannot work. The DBGC block stays readable: hc32_lock_probe shows the word
# at 0xE0042010 going from 0x1 (NRST low) to 0x8 (locked) after the release.
#
# Register layout as in the HDSC HC32F4 debug controller (assumed the same on
# the HC32F460; MCUSTPCTL +0x20 and MCUTRACECTL +0x24 are confirmed by pyOCD):
#   +0x10 MCUSTAT  protection status (0x8 = locked here)
#   +0x18 FMCCTL   bit 0 ERASEREQ: full flash erase, which also clears the
#                  protection; bit 1 ERASEACK: erase done; bit 2 set when
#                  the request is refused
#
# Run it with NRST held low (when = "reset"), release at the prompt:
#   openocd ... -c "init; hc32f460_unlock_erase reset; shutdown"
# Then power-cycle the board and check with hc32_watch that CPUID reads
# 0x410FC241 and [0x0] reads 0xFFFFFFFF. Tested on the screen board.
set HC32_DBGC_MCUSTAT 0xE0042010
set HC32_DBGC_FMCCTL  0xE0042018

# First result on the screen board, request sent while locked (after the
# release): FMCCTL went from 0x0 to 0x4 within 1 ms (ERASEREQ cleared, bit 2
# set, no ERASEACK) and the chip stayed locked. Bit 2 is probably an error
# flag. With when = "reset" the request is sent while NRST is still held low
# (MCUSTAT reads 0x1 there), and the release is asked for afterwards. That
# works: FMCCTL stays 0x1 (pending) while in reset and reads 0x2 (ERASEACK)
# after the release. The bus stays locked until the next reset.
proc hc32f460_unlock_erase {{when locked} {timeout_ms 30000}} {
    global HC32_DBGC_MCUSTAT HC32_DBGC_FMCCTL
    catch {poll off}

    if {$when eq "locked"} {
        echo ">>> RILASCIA NRST ORA, if it is held (2000 ms)"
        sleep 2000
    } else {
        echo "Request sent with NRST held low: keep holding it."
    }

    set st [hc32_rd32 $HC32_DBGC_MCUSTAT]
    set fm [hc32_rd32 $HC32_DBGC_FMCCTL]
    echo [format "Before: MCUSTAT = 0x%08x  FMCCTL = 0x%08x" $st $fm]

    mww $HC32_DBGC_FMCCTL 0x1
    echo "Erase requested (FMCCTL.ERASEREQ = 1)..."

    set t0 [ms]
    set last ""
    set ok 0
    set told 0
    while {[ms] - $t0 < $timeout_ms} {
        if {$when ne "locked" && !$told && [ms] - $t0 > 5000} {
            echo ">>> RILASCIA NRST ORA"
            set told 1
        }
        set st err; set fm err
        catch {set st [format 0x%08x [hc32_rd32 $HC32_DBGC_MCUSTAT]]}
        catch {set fm [format 0x%08x [hc32_rd32 $HC32_DBGC_FMCCTL]]}
        set now "MCUSTAT = $st  FMCCTL = $fm"
        if {$now ne $last} {
            echo [format "t=%5d ms  %s" [expr {[ms] - $t0}] $now]
            set last $now
        }
        if {$fm ne "err" && ($fm & 0x2)} {
            set ok 1
            break
        }
        sleep 50
    }

    # Drop the request.
    catch {mww $HC32_DBGC_FMCCTL 0x0}

    # Is the bus reachable now?
    foreach {name a} {CPUID 0xE000ED00 {[0x0]} 0x00000000 {[0x400]} 0x00000400} {
        set v err
        catch {set v [format 0x%08x [hc32_rd32 $a]]}
        echo "  $name = $v"
    }
    catch {poll on}
    if {$ok} {
        echo "Erase acknowledged (ERASEACK). Power-cycle the board, then check with hc32_watch."
        return 1
    }
    echo "No ERASEACK within $timeout_ms ms."
    return 0
}

proc hc32_rd32 {addr} {
    return [lindex [read_memory $addr 32 1] 0]
}

proc hc32f460_mass_erase {{timeout_ms 10000}} {
    global HC32_EFM_FAPRT HC32_EFM_FRMC HC32_EFM_FWMC HC32_EFM_FSR HC32_EFM_FSCLR
    catch {poll off}

    if {[catch {hc32_rd32 $HC32_EFM_FSR} fsr]} {
        echo "Cannot read the EFM registers: $fsr"
        echo "The debug port does not reach the bus. Catch the boot first (hc32_catch_boot)."
        catch {poll on}
        return 0
    }

    # Unlock the EFM registers: FAPRT reads 1 when unlocked.
    mww $HC32_EFM_FAPRT 0x0123
    mww $HC32_EFM_FAPRT 0x3210
    set faprt [hc32_rd32 $HC32_EFM_FAPRT]
    if {$faprt != 1} {
        echo [format "EFM unlock failed (FAPRT = 0x%08x)" $faprt]
        catch {poll on}
        return 0
    }

    # Clear the error and end flags; turn the cache off during the erase.
    mww $HC32_EFM_FSCLR 0x3F
    set frmc [hc32_rd32 $HC32_EFM_FRMC]
    mww $HC32_EFM_FRMC [expr {$frmc & ~0x10000}]

    # PEMODE = 1, then PEMOD = 5 (mass erase); any write into flash starts it.
    mww $HC32_EFM_FWMC 0x01
    mww $HC32_EFM_FWMC [expr {0x01 | (5 << 4)}]
    mww 0x00000000 0x12345678
    echo "Mass erase started..."

    set t0 [ms]
    set ok 0
    while {[ms] - $t0 < $timeout_ms} {
        if {![catch {hc32_rd32 $HC32_EFM_FSR} fsr] && ($fsr & 0x100)} {
            set ok 1
            break
        }
        sleep 20
    }
    set fsr_end [format 0x%08x $fsr]

    # Back to read-only mode, program/erase off, cache as before, lock.
    mww $HC32_EFM_FSCLR 0x10
    mww $HC32_EFM_FWMC 0x01
    mww $HC32_EFM_FWMC 0x00
    mww $HC32_EFM_FRMC $frmc
    mww $HC32_EFM_FAPRT 0x3210
    mww $HC32_EFM_FAPRT 0x3210

    if {!$ok} {
        echo "No end of erase within $timeout_ms ms (FSR = $fsr_end)"
        catch {poll on}
        return 0
    }
    if {$fsr & 0x2F} {
        echo "Erase reported an error (FSR = $fsr_end): bit 1 = protected, bit 0 = program/erase error"
    }

    # Check: the start, the ICG and the end of the flash must read 0xFFFFFFFF.
    set bad 0
    foreach a {0x00000000 0x00000400 0x00006000 0x0007FFFC} {
        set v [hc32_rd32 $a]
        echo [format "  \[0x%08x\] = 0x%08x" $a $v]
        if {$v != 0xFFFFFFFF} { incr bad }
    }
    catch {poll on}
    if {$bad} {
        echo "Flash NOT blank."
        return 0
    }
    echo "Flash erased."
    return 1
}
