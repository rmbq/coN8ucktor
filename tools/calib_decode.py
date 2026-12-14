#!/usr/bin/env python3
"""Decode the power board (HC32F030) factory calibration block.

Input: a raw dump that contains flash address 0xFC00. Accepted forms:
  - the 48-byte block itself (savemem 0xfc00 0x30),
  - a full 64 KiB flash dump starting at 0x0000,
  - any dump, with --base giving the flash address of its first byte.

The layout and checks follow NXSLAVEP 1.2.0.7 (Calib_Load, Calib_Checksum,
Calib_ClampGains); see docs/measurement_and_control.md section 9.

    python tools/calib_decode.py slave_flash.bin
    python tools/calib_decode.py calib.bin --c > my_calib.h
"""
import argparse
import struct
import sys

ADDR = 0xFC00
SIZE = 0x30
MARKER = 0xAA55
ONE = 0x4000
MAX_DEV = 0x0CCD


def locate(data, base):
    if base is None:
        if len(data) == SIZE:
            base = ADDR
        elif len(data) >= ADDR + SIZE:
            base = 0
        else:
            sys.exit("cannot tell where 0xFC00 is in this dump; pass --base")
    off = ADDR - base
    if off < 0 or off + SIZE > len(data):
        sys.exit("dump does not cover 0xFC00..0xFC2F")
    return data[off:off + SIZE]


def clamped(g):
    return ONE if abs(ONE - g) >= MAX_DEV else g


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("dump")
    ap.add_argument("--base", type=lambda s: int(s, 0), help="flash address of the first byte")
    ap.add_argument("--c", action="store_true", help="print a C initializer instead of a report")
    a = ap.parse_args()

    blk = locate(open(a.dump, "rb").read(), a.base)
    chk, misc = struct.unpack_from("<HH", blk, 0)
    gv = struct.unpack_from("<8H", blk, 0x04)
    gi = struct.unpack_from("<8H", blk, 0x14)
    ident = blk[0x24:0x2A]
    marker = struct.unpack_from("<H", blk, 0x2E)[0]
    calc = sum(blk[2:SIZE]) & 0xFFFF
    valid = marker == MARKER and chk == calc

    if a.c:
        if not valid:
            sys.exit("block is not valid; refusing to emit it")
        print("/* power board calibration, read from flash 0xFC00 */")
        print("static const uint8_t g_slave_calib_raw[0x30] = {")
        for i in range(0, SIZE, 12):
            print("    " + ", ".join("0x%02X" % b for b in blk[i:i + 12]) + ",")
        print("};")
        return

    print("raw     :", blk.hex(" "))
    print("marker  : 0x%04X (%s)" % (marker, "ok" if marker == MARKER else "expected 0xAA55"))
    print("checksum: stored 0x%04X, computed 0x%04X (%s)" % (chk, calc, "ok" if chk == calc else "MISMATCH"))
    if not valid:
        print("-> the stock firmware would ignore this block and use gain 1.0 everywhere")
    print("id bytes: %s" % ident.hex(" "))
    print("misc gain: 0x%04X = %.4f%s" % (misc, misc / ONE, "" if clamped(misc) == misc else "  (out of range, used as 1.0)"))
    print("slot  gainV            gainI")
    for n in range(8):
        def fmt(g):
            note = "" if clamped(g) == g else " !"
            return "0x%04X %.4f%s" % (g, g / ONE, note)
        print("  %d   %-16s %-16s" % (n, fmt(gv[n]), fmt(gi[n])))
    print("('!' = outside 1.0 +/- 20 %, the firmware replaces it with 1.0)")


if __name__ == "__main__":
    main()
