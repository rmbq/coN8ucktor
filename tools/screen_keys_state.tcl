# Print the key decoder record of the running screen_fw over SWD: the last 32
# pulses of the front panel key line (PB4), each with its high time in ms and
# what the decoder did with it (keys_board.c, g_keys_dbg). Use it to see the
# real pulse timing when a key does not react.
# Read-only apart from halting the core for a few milliseconds.
#
# The address is that of g_keys_dbg in screen_fw/.pio/build/screen_nobl/firmware.elf
# (the same in env:screen): arm-none-eabi-nm -S firmware.elf | grep g_keys_dbg
# It moves when the RAM layout changes, so check it after a rebuild and
# change KEYS_DBG below.
#
# Layout (keys_dbg_t): u8 idx (slot written next), u8 high_ms[32], u8 ev[32].
# Events: 1 pressed (first pulse), 2 confirmed (key held), 3 bad reading,
# 4 held (later pulse), 5 slide, 6 ignored (after a slide), 7 release,
# 8 tap (release of a touch too short to confirm: momentary press made),
# 9 timeout release, 10 timeout, tap.
# A key is read from the high time: level = (clamp(high - 2, 0, 30)) / 4;
# 1-2 DOWN, 3-5 FUNC, 6-7 UP, 0 release.
#
# Use (from the repository root, ST-Link on the screen board's SWD pins):
#   openocd -s <scripts> -f tools/hc32_stlink.cfg -f tools/hc32_catch_boot.tcl \
#           -f tools/screen_keys_state.tcl -c "init; screen_keys_state; shutdown"
# Touch the key a few times first, then run it.

set KEYS_DBG 0x1fffaaa6

proc ksd_name {e} {
    set names {none pressed confirmed bad held slide ignored release tap timeout timeout+tap}
    if {$e < [llength $names]} { return [lindex $names $e] }
    return "?$e"
}

proc ksd_key {high} {
    set v [expr {$high - 2}]
    if {$v < 0} { set v 0 }
    if {$v > 30} { set v 30 }
    set level [expr {$v / 4}]
    if {$level == 0} { return "-" }
    if {$level <= 2} { return "DOWN" }
    if {$level <= 5} { return "FUNC" }
    return "UP"
}

proc screen_keys_state {} {
    global KEYS_DBG
    halt
    set d [read_memory $KEYS_DBG 8 65]
    set pc [reg pc]
    resume

    set idx [expr {[lindex $d 0] & 31}]
    echo "g_keys_dbg: oldest first, next slot $idx   $pc"
    for {set n 0} {$n < 32} {incr n} {
        set i [expr {($idx + $n) % 32}]
        set high [lindex $d [expr {1 + $i}]]
        set ev   [lindex $d [expr {33 + $i}]]
        if {$ev == 0} { continue }
        echo [format "  %2d  high %3d ms  key %-4s  %s" $n $high [ksd_key $high] [ksd_name $ev]]
    }
}
