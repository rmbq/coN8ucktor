# Halt an HC32 right after an external reset, before the stock firmware turns
# the SWD pins off (screen board: Key_GpioInit). The ST-Link V2 clone cannot
# drive NRST, so the reset comes from a wire held from NRST to GND by hand.
#
# Use: hold NRST at GND, start OpenOCD (init connects while the chip is in
# reset), then release NRST when the message appears. The loop keeps setting
# C_HALT in DHCSR, so the core stops within a few milliseconds of the release.
#
# Background polling is switched off during the loop: otherwise OpenOCD sees
# the reset, re-examines the target and loses the race. If an access fails
# (the pin reset may also reset the debug port), the DAP is initialised again.

proc hc32_catch_boot {{window_ms 10000}} {
    catch {poll off}

    # Diagnostic: can the flash be read while the chip is held in reset?
    echo "Flash read while NRST is low:"
    catch {mdw 0x0 4} out
    echo $out

    echo ">>> RILASCIA NRST ORA (finestra: $window_ms ms)"
    set t0 [ms]
    set fails 0
    while {[ms] - $t0 < $window_ms} {
        # DHCSR: DBGKEY | C_HALT | C_DEBUGEN
        if {[catch {mww 0xE000EDF0 0xA05F0003}]} {
            incr fails
            catch {dap init}
            continue
        }
        # DEMCR: TRCENA | VC_CORERESET, in case the reset clears it.
        catch {mww 0xE000EDFC 0x01000001}
        if {[catch {set dhcsr [lindex [read_memory 0xE000EDF0 32 1] 0]}]} {
            incr fails
            catch {dap init}
            continue
        }
        if {$dhcsr & 0x20000} {
            echo [format "Core halted, DHCSR = 0x%08x (failed accesses: %d)" $dhcsr $fails]
            catch {poll on}
            return 1
        }
    }
    echo "No halt within the window (failed accesses: $fails)"
    catch {poll on}
    return 0
}

# Diagnostic: print the debug state every period_ms, before and after the
# NRST release, to see whether accesses fail, return zeros or work.
proc hc32_watch {{count 32} {period_ms 250} {release_at 8}} {
    catch {poll off}
    set t0 [ms]
    for {set i 0} {$i < $count} {incr i} {
        if {$i == $release_at} { echo ">>> RILASCIA NRST ORA" }
        set ctrl err;  catch {set ctrl  [format 0x%08x [hc32.dap dpreg 4]]}
        set cpuid err; catch {set cpuid [format 0x%08x [lindex [read_memory 0xE000ED00 32 1] 0]]}
        set dhcsr err; catch {set dhcsr [format 0x%08x [lindex [read_memory 0xE000EDF0 32 1] 0]]}
        set flash err; catch {set flash [format 0x%08x [lindex [read_memory 0x00000000 32 1] 0]]}
        echo [format "t=%5d ms  CTRL/STAT=%s  CPUID=%s  DHCSR=%s  \[0x0\]=%s" \
            [expr {[ms] - $t0}] $ctrl $cpuid $dhcsr $flash]
        sleep $period_ms
    }
    catch {poll on}
}

# Protection probe (read only). hc32_watch on the screen board shows that
# CPUID and DHCSR read 0 right after the NRST release, with the DP healthy
# (CTRL/STAT 0xF0000040, no sticky error): the chip itself blocks the bus
# behind the AHB-AP once it leaves reset. This lists every access port, and
# reads the HDSC debug-control block at 0xE0042000 (MCUSTPCTL at +0x20 and
# MCUTRACECTL at +0x24 are known; the words below them are expected to hold
# the protection status and an erase request), before and after the release.
# Result on the screen board: only AP0 exists (IDR 0x24770011). The DBGC
# block stays readable while locked; 0xE0042010 (MCUSTAT) reads 0x1 in reset
# and 0x8 when locked. That led to hc32f460_unlock_erase (hc32f460_erase.tcl).
proc hc32_lock_probe {{release_wait_ms 4000}} {
    catch {poll off}
    set dump {apply {{when} {
        echo "--- $when"
        for {set ap 0} {$ap < 4} {incr ap} {
            set idr err
            catch {set idr [format 0x%08x [hc32.dap apid $ap]]}
            echo "  AP$ap IDR = $idr"
        }
        for {set off 0} {$off <= 0x24} {incr off 4} {
            set a [expr {0xE0042000 + $off}]
            set v err
            catch {set v [format 0x%08x [lindex [read_memory $a 32 1] 0]]}
            echo [format "  \[0x%08x\] = %s" $a $v]
        }
        set cpuid err
        catch {set cpuid [format 0x%08x [lindex [read_memory 0xE000ED00 32 1] 0]]}
        echo "  CPUID = $cpuid"
    }}}

    {*}$dump "NRST low"
    echo ">>> RILASCIA NRST ORA ($release_wait_ms ms)"
    sleep $release_wait_ms
    {*}$dump "after the release"
    catch {poll on}
}

# Vector-catch test. While NRST is still low, set DEMCR.VC_CORERESET and
# DHCSR.C_HALT, read them back, then wait for the release. If the core halts
# at its first instruction, no firmware has run and the flash can be dumped.
# If the reads still return zero after the release, the block does not come
# from the firmware: it is applied by the chip itself when it leaves reset.
proc hc32_vc_test {{window_ms 10000}} {
    catch {poll off}
    set rd {apply {{addr} {
        if {[catch {set v [lindex [read_memory $addr 32 1] 0]}]} { return err }
        return [format 0x%08x $v]
    }}}

    set dhcsr [{*}$rd 0xE000EDF0]
    if {$dhcsr eq "err" || !($dhcsr & 0x02000000)} {
        echo "NRST does not look held low (DHCSR = $dhcsr). Hold it and retry."
        catch {poll on}
        return 0
    }
    catch {mww 0xE000EDFC 0x01000001}
    catch {mww 0xE000EDF0 0xA05F0003}
    echo "In reset: DEMCR = [{*}$rd 0xE000EDFC]  DHCSR = [{*}$rd 0xE000EDF0]"

    echo ">>> RILASCIA NRST ORA (finestra: $window_ms ms)"
    set t0 [ms]
    set last ""
    while {[ms] - $t0 < $window_ms} {
        set dhcsr [{*}$rd 0xE000EDF0]
        set cpuid [{*}$rd 0xE000ED00]
        set flash [{*}$rd 0x00000000]
        set now "DHCSR = $dhcsr  CPUID = $cpuid  \[0x0\] = $flash"
        if {$now ne $last} {
            echo [format "t=%5d ms  %s" [expr {[ms] - $t0}] $now]
            set last $now
        }
        if {$dhcsr ne "err" && ($dhcsr & 0x00020000) && !($dhcsr & 0x02000000)} {
            echo "Core halted out of reset."
            catch {poll on}
            return 1
        }
        sleep 20
    }
    echo "No halt within the window."
    catch {poll on}
    return 0
}

# Screen board recovery test. The stock application enters the vendor
# bootloader by writing 0x1234 to six half-words of retention SRAM at
# 0x200F0000 and resetting (BSP_RebootToBootloader). This writes the same flag
# over SWD while NRST is held low. If the bootloader then stays in update mode
# after the release, a board with a broken application can be reflashed over
# USB (ISD Go) without SWD access to the flash.
# The ST-Link V2 has no 16-bit accesses: the six half-words are written as
# three 32-bit words 0x12341234 (same bytes, little-endian).
proc hc32_boot_flag {} {
    catch {poll off}
    set rd16 {apply {{} {
        if {[catch {set v [read_memory 0x200F0000 32 3]}]} { return err }
        set out {}
        foreach w $v { lappend out [format 0x%08x $w] }
        return $out
    }}}

    if {[catch {set dhcsr [lindex [read_memory 0xE000EDF0 32 1] 0]}] || !($dhcsr & 0x02000000)} {
        echo "NRST does not look held low. Hold it and retry."
        catch {poll on}
        return 0
    }
    echo "Retention SRAM before: [{*}$rd16]"
    if {[catch {write_memory 0x200F0000 32 {0x12341234 0x12341234 0x12341234}} err]} {
        echo "Write failed: $err"
    }
    set back [{*}$rd16]
    echo "Retention SRAM after:  $back"
    if {$back eq {0x12341234 0x12341234 0x12341234}} {
        echo ">>> Flag written. RILASCIA NRST ORA and watch the screen."
        catch {poll on}
        return 1
    }
    echo "The flag did not stick: the SRAM cannot be written while the chip is in reset."
    catch {poll on}
    return 0
}
