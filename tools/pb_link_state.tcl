# Print the link state of the running power board firmware (power_fw) over
# SWD, twice, one second apart. Read-only apart from halting the core for a
# few milliseconds per sample.
#
# Addresses come from power_fw/.pio/build/power/firmware.elf (arm-none-eabi-nm)
# and the HDSC device header. They change when the firmware changes: check them
# with nm after a rebuild.
#
# Use (from the repository root, ST-Link on the power board header):
#   openocd -s <scripts> -f tools/hc32_stlink.cfg -c "reset_config none" \
#           -f tools/pb_link_state.tcl -c "init; pb_link_state; shutdown"

proc pb_word {addr} { return [lindex [read_memory $addr 32 1] 0] }
proc pb_half {addr} { return [lindex [read_memory $addr 16 1] 0] }
proc pb_byte {addr} { return [lindex [read_memory $addr 8 1] 0] }

proc pb_sample {} {
    halt
    set ms      [pb_word 0x20000020]
    set head    [pb_half 0x20000b58]
    set tail    [pb_half 0x20000b56]
    set addr    [pb_byte 0x20000610]
    set pending [pb_byte 0x20000608]
    set pc      [reg pc]
    set uart    [read_memory 0x40000000 32 7]
    set sel     [read_memory 0x40020C24 32 2]
    set pain    [pb_word 0x40020D04]
    set ring    [read_memory 0x20000b5a 8 32]
    resume

    echo [format "s_ms %u  rx head %u tail %u  my_addr %u  chain_pending %u" \
        $ms $head $tail $addr $pending]
    echo "  $pc"
    echo [format "  UART0 SBUF %08x SCON %08x SADDR %08x SADEN %08x ISR %08x ICR %08x SCNT %08x" \
        {*}$uart]
    echo [format "  PA09_SEL %x PA10_SEL %x  PAIN %04x (PA12 chain in = %d, PA10 RX = %d)" \
        {*}$sel $pain [expr {($pain >> 12) & 1}] [expr {($pain >> 10) & 1}]]
    set hex ""
    foreach b $ring { append hex [format "%02x " $b] }
    echo "  rx ring \[0..31\]: $hex"
}

proc pb_link_state {} {
    pb_sample
    sleep 1000
    pb_sample
}
