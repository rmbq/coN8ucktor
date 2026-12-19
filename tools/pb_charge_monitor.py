"""Watch the charge jobs of the running power_fw over SWD, without halting
the core, and log every slot's rest voltage, -dV state and current limits to
a CSV file.

Reads the stage slots (s_s in stage.c) and the jobs (s_j in job.c) once per
period. The struct offsets below are for the build with CFG_NI_DV_AVG_N = 6
dv_i_ref and t_dv_wait (job_t 256 bytes, slot_t 100 bytes); the script checks both
sizes against the symbol sizes in the ELF and stops if they differ. An SWD
transfer error (the ST-Link reports them now and then) reconnects and goes on.

Printed per slot, whenever its rest voltage is new:
  rest     rest voltage of the last pause, mV (what the screen graphs)
  d        change from the previous rest voltage, mV
  set      commanded current, mA; T = slot temperature, degC
  lim      the limit that sets it: temp (lim_temp), pwr (power budget), cv
  mean     mean of the last 6 rest voltages (what -dV and flat use), mV
  peak     peak of that mean, mV;  drop = peak - mean (0 before the holdoff)
  tpk      -dV timer, s (the charge ends when it reaches 30 s)
  wait     s left before -dV runs again after a current cut

Slot numbers are the firmware's, 0..7 (the screen shows them as 01..08).

Use (pip install pyocd pyelftools; ST-Link on the power board header):
    python tools/pb_charge_monitor.py power_fw/.pio/build/power_nobl/firmware.elf
        [--slots 0,1,3,4,5,6,7] [--period 1] [--csv file.csv] [--minutes 0]
"""
import argparse
import csv
import struct
import sys
import time

from elftools.elf.elffile import ELFFile
from pyocd.core.helpers import ConnectHelper

DV_N = 6
JOB_SIZE, STG_SIZE = 256, 100
JOB = dict(type_use=(0x04, "B"), i_req=(0x0A, "H"), p_dv=(0x18, "B"), present=(0x28, "B"), temp=(0x2B, "b"),
           temp_board=(0x2C, "b"), v_rest=(0x2E, "H"), v_load=(0x30, "H"), rint_cell=(0x34, "H"), i_ma=(0x44, "i"),
           finish=(0x4B, "B"), done=(0x4C, "B"), i_set=(0x54, "i"), mah=(0x60, "i"), time_ms=(0x70, "I"),
           lim_temp=(0x80, "H"), lim_cv=(0x82, "H"), lim_pwr=(0x84, "H"),
           t_holdoff=(0xB4, "I"), t_peak=(0xBC, "I"), v_peak=(0xC0, "H"), dv_n=(0xCE, "B"),
           t_dv_wait=(0xD4, "I"))
JOB_RING = 0xC2
STG = dict(state=(0x00, "B"), run_mode=(0x02, "B"), present=(0x03, "B"), target_ma=(0x0A, "H"),
           v_load=(0x14, "H"), v_rest=(0x16, "H"), rint=(0x1A, "H"))
STATES = {0: "init", 1: "wait", 2: "probe", 3: "nobat", 6: "run", 7: "fault", 8: "hold"}


def field(buf, off, fmt):
    return struct.unpack_from("<" + fmt, buf, off)[0]


def symbols(elf):
    with open(elf, "rb") as f:
        tab = ELFFile(f).get_section_by_name(".symtab")
        out = {}
        for name in ("s_s", "s_j"):
            s = tab.get_symbol_by_name(name)[0]
            out[name] = (s["st_value"], s["st_size"])
    return out


def session():
    return ConnectHelper.session_with_chosen_probe(target_override="hc32f030", connect_mode="attach",
                                                   options={"resume_on_disconnect": True})


def limiter(jv):
    """Which limit sets the commanded current."""
    if jv["i_set"] >= jv["i_req"]:
        return "-"
    if jv["lim_temp"] <= jv["i_set"]:          # lim_pwr holds the final minimum, lim_temp included
        return "temp"
    if jv["lim_cv"] <= jv["i_set"]:
        return "cv"
    return "pwr"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("--slots", default="0,1,3,4,5,6,7")
    ap.add_argument("--period", type=float, default=1.0)
    ap.add_argument("--csv", default="charge_monitor.csv")
    ap.add_argument("--minutes", type=float, default=0, help="0 = until every watched job is done")
    ap.add_argument("--once", action="store_true", help="print the state of all 8 slots and exit")
    a = ap.parse_args()
    slots = [int(x) for x in a.slots.split(",") if x != ""]

    sym = symbols(a.elf)
    if sym["s_j"][1] != 8 * JOB_SIZE or sym["s_s"][1] != 8 * STG_SIZE:
        raise SystemExit("struct sizes in the ELF differ from this script: update the offsets")

    if a.once:
        with session() as ses:
            j = bytes(ses.target.read_memory_block8(sym["s_j"][0], 8 * JOB_SIZE))
            s = bytes(ses.target.read_memory_block8(sym["s_s"][0], 8 * STG_SIZE))
        for n in range(8):
            jb, sb = j[n * JOB_SIZE:], s[n * STG_SIZE:]
            jv = {k: field(jb, o, f) for k, (o, f) in JOB.items()}
            print("slot %d  stage %-5s present %d  v_rest %4d  v_load %4d  I %5d  set %4d (%s)  T %d  mAh %5d  "
                  "done %d finish %d  p_dv %d" % (
                      n, STATES.get(field(sb, 0, "B"), "?"), field(sb, 3, "B"), jv["v_rest"], jv["v_load"],
                      jv["i_ma"], jv["i_set"], limiter(jv), jv["temp"], jv["mah"], jv["done"], jv["finish"],
                      jv["p_dv"]))
        return

    last = {n: None for n in slots}
    t0 = time.time()
    fcsv = open(a.csv, "a", newline="")
    w = csv.writer(fcsv)
    if fcsv.tell() == 0:
        w.writerow(["unix_s", "slot", "stage", "v_rest", "v_load", "i_ma", "i_set", "limit", "lim_temp", "lim_pwr",
                    "temp_c", "temp_board_c", "mah", "job_s", "dv_n", "mean_mv", "peak_mv", "drop_mv", "t_peak_s",
                    "p_dv", "done", "finish"])
    while True:
        try:
            with session() as ses:
                t = ses.target
                while True:
                    j = bytes(t.read_memory_block8(sym["s_j"][0], 8 * JOB_SIZE))
                    s = bytes(t.read_memory_block8(sym["s_s"][0], 8 * STG_SIZE))
                    now = time.time()
                    all_done = True
                    for n in slots:
                        jb, sb = j[n * JOB_SIZE:(n + 1) * JOB_SIZE], s[n * STG_SIZE:(n + 1) * STG_SIZE]
                        jv = {k: field(jb, o, f) for k, (o, f) in JOB.items()}
                        sv = {k: field(sb, o, f) for k, (o, f) in STG.items()}
                        ring = struct.unpack_from("<%dH" % DV_N, jb, JOB_RING)
                        mean = sum(ring) / DV_N if jv["dv_n"] >= DV_N else 0.0
                        peak = jv["v_peak"] / DV_N
                        drop = peak - mean if mean and peak else 0.0
                        if not jv["done"] and sv["state"] == 6:
                            all_done = False
                        key = (jv["v_rest"], jv["time_ms"] // 5000, jv["done"])
                        if key == last[n]:
                            continue
                        prev = last[n][0] if last[n] else jv["v_rest"]
                        last[n] = key
                        lim = limiter(jv)
                        w.writerow(["%.1f" % now, n, sv["state"], jv["v_rest"], jv["v_load"], jv["i_ma"], jv["i_set"],
                                    lim, jv["lim_temp"], jv["lim_pwr"], jv["temp"], jv["temp_board"], jv["mah"],
                                    jv["time_ms"] // 1000, jv["dv_n"], "%.1f" % mean, "%.1f" % peak, "%.1f" % drop,
                                    "%.1f" % (jv["t_peak"] / 1000), jv["p_dv"], jv["done"], jv["finish"]])
                        print("%s slot %d %-5s rest %4d d%+4d  I %5d set %4d %-4s T %2d  %5d mAh  mean %7.1f  "
                              "peak %7.1f  drop %5.1f  tpk %4.1f  wait %3d  %s" % (
                                  time.strftime("%H:%M:%S"), n, STATES.get(sv["state"], "?"), jv["v_rest"],
                                  jv["v_rest"] - prev, jv["i_ma"], jv["i_set"], lim, jv["temp"], jv["mah"], mean,
                                  peak, drop, jv["t_peak"] / 1000, jv["t_dv_wait"] // 1000,
                                  ("DONE finish %d" % jv["finish"]) if jv["done"] else ""))
                    fcsv.flush()
                    sys.stdout.flush()
                    if a.minutes and now - t0 > a.minutes * 60:
                        return
                    if not a.minutes and all_done and now - t0 > 30:
                        print("every watched job is done")
                        return
                    time.sleep(a.period)
        except Exception as e:                   # SWD glitch: reconnect and go on
            print("%s SWD error, reconnecting: %r" % (time.strftime("%H:%M:%S"), e))
            sys.stdout.flush()
            time.sleep(2)


if __name__ == "__main__":
    main()
