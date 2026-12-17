# Print the measurement and slot state of the running power_fw over SWD:
# raw battery-voltage ADC counts, filtered voltage and current counts, the
# captured current zero, slot state, presence and trip count.
# Read-only apart from halting the core for a few milliseconds.
#
# Addresses are for power_fw/.pio/build/power_detect/firmware.elf
# (arm-none-eabi-nm -S). Check them after a rebuild.
#
# Slot states (stage.c): 0 init, 1 wait, 2 probe (charge stage driven gently),
# 3 no battery (stage off), 4 idle after a job, 5 pause, 6 run, 7 fault,
# 8 hold (battery found, light drive held, voltage reported).
# duty: charge compare, 4800 = off, lower = more drive.
#
# Use (from the repository root, ST-Link on the power board header):
#   openocd -s <scripts> -f tools/hc32_stlink.cfg -c "reset_config none" \
#           -f tools/pb_measure_state.tcl -c "init; pb_measure_state; shutdown"

proc pbm_u32 {a} { return [lindex [read_memory $a 32 1] 0] }

# sm_filt_t {int32 acc, jump, last; uint8 shift}: value = acc >> shift
proc pbm_filt {words n} {
    set acc   [lindex $words [expr {$n * 4}]]
    set shift [expr {[lindex $words [expr {$n * 4 + 3}]] & 0xFF}]
    if {$acc & 0x80000000} { set acc [expr {$acc - 0x100000000}] }
    return [expr {$acc >> $shift}]
}

proc pb_measure_state {} {
    halt
    set have   [pbm_u32 0x20000730]
    set calok  [pbm_u32 0x20000734]
    set vin    [pbm_u32 0x2000076c]
    set mainon [lindex [read_memory 0x20000928 8 1] 0]
    set raw    [read_memory 0x20000776 16 8]
    set zero   [read_memory 0x20000786 16 8]
    set open   [read_memory 0x20000720 8 5]
    set fast   [read_memory 0x20000898 32 32]
    set fi     [read_memory 0x20000798 32 32]
    set slots  {}
    for {set n 0} {$n < 8} {incr n} {
        lappend slots [read_memory [expr {0x20000934 + 0x44 * $n}] 8 14]
    }
    set pc [reg pc]
    resume

    echo [format "have_data %d  calib_ok %d  vin %d mV  main_on %d  NTC open %s" \
        $have $calok $vin $mainon $open]
    echo "  $pc"
    for {set n 0} {$n < 8} {incr n} {
        set s [lindex $slots $n]
        echo [format "  slot %d  raw_v %4d  v_fast %4d  i_counts %4d  zero %4d  state %d present %d trips %d duty %d" \
            $n [lindex $raw $n] [pbm_filt $fast $n] [pbm_filt $fi $n] [lindex $zero $n] \
            [lindex $s 0] [lindex $s 3] [lindex $s 7] [expr {[lindex $s 12] | ([lindex $s 13] << 8)}]]
    }
}
