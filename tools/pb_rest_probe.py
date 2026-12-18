"""Read the rest-voltage experiment of power_fw (CFG_REST_PROBE, envs
power_restprobe_nobl and power_restprobe_pa6_nobl) over SWD, without halting
the core.

While slot 1 holds a battery, the experiment firmware opens a 1 s window every
4 s and logs the raw slot voltage (AIN1) and current (AIN2) of slot 1 every
10 ms, plus the voltage of every slot just before and 50 ms into the window.
Window kinds (see power_fw/src/app/stage.c):
  0: stage off, PA6 low (the only kind without CFG_REST_PROBE_PA6)
  1: stage off, PA6 high
  2: hold drive kept, PA6 high, 200 ms at most
The script waits until each kind present has been logged once, then prints
them side by side. Voltages are raw (gain 1.0, no offset).

Use (pip install pyocd; ST-Link on the power board header):
    python tools/pb_rest_probe.py power_fw/.pio/build/power_restprobe_pa6_nobl/firmware.elf [seconds]
"""
import struct
import sys
import time

from elftools.elf.elffile import ELFFile
from pyocd.core.helpers import ConnectHelper

LOG = 101                 # CFG_REST_PROBE_LOG
SZ = 8 + 32 + 4 * LOG     # rest_probe_t
NAMES = ["off, PA6 low", "off, PA6 high", "drive, PA6 high"]


def mv(raw):
    return raw * 3300 * 4 // 4096


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    with open(sys.argv[1], "rb") as f:
        tab = ELFFile(f).get_section_by_name(".symtab")
        addr = tab.get_symbol_by_name("g_rest_probe")[0]["st_value"]
        zaddr = tab.get_symbol_by_name("s_zero")[0]["st_value"]
    wait = float(sys.argv[2]) if len(sys.argv) > 2 else 20.0

    with ConnectHelper.session_with_chosen_probe(target_override="hc32f030", connect_mode="attach",
                                                 options={"resume_on_disconnect": True}) as ses:
        t = ses.target
        zero = struct.unpack("<h", bytes(t.read_memory_block8(zaddr, 2)))[0]
        t0 = time.time()
        while True:
            raw = bytes(t.read_memory_block8(addr, 3 * SZ))
            if all(raw[k * SZ + 7] for k in range(3)) or time.time() - t0 > wait:
                break                 # every kind logged, or the wait is over (kind 0 only without PA6)
            time.sleep(0.5)

    wins = []
    for k in range(3):
        b = raw[k * SZ:(k + 1) * SZ]
        seq, cmp_, kind, n = struct.unpack_from("<IHBB", b, 0)
        wins.append(dict(seq=seq, cmp=cmp_, n=n,
                         before=struct.unpack_from("<8H", b, 8), during=struct.unpack_from("<8H", b, 24),
                         v=struct.unpack_from("<%dH" % LOG, b, 40), i=struct.unpack_from("<%dH" % LOG, b, 40 + 2 * LOG)))
    print("current zero %d counts; voltages raw mV, current mA" % zero)
    for k, w in enumerate(wins):
        if not w["n"]:
            print("kind %d (%s): not logged" % (k, NAMES[k]))
            continue
        print("kind %d (%s): window %d, hold compare %d, %d entries" % (k, NAMES[k], w["seq"], w["cmp"], w["n"]))
        print("   all slots before:    %s" % [mv(x) for x in w["before"]])
        print("   all slots at 50 ms:  %s" % [mv(x) for x in w["during"]])
    print("  t ms |" + "|".join("%22s " % NAMES[k] for k in range(3)))
    for n in list(range(0, 21)) + list(range(30, LOG, 10)):
        row = "%6d |" % (n * 10)
        for w in wins:
            if n < w["n"]:
                row += "  %12d %6.0f |" % (mv(w["v"][n]), (w["i"][n] - zero) * 3300 * 98 / 409600)
            else:
                row += "  %12s %6s |" % ("-", "-")
        print(row)


if __name__ == "__main__":
    main()
