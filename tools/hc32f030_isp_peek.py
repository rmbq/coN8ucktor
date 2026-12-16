#!/usr/bin/env python3
"""Probe the HC32F030 ROM ISP loader with read requests only.

hc32flash (https://github.com/kicer/hc32flash) checks the lock state with one
ROM request:

    01 | addr u32 LE (0x00000BFC) | len u16 LE (2) | 00 00 | sum8

and the ROM answers 01 02 d0 d1 sum8. A locked chip makes hc32flash stop,
because its RAM loader would need an unlock, and the unlock erases the chip.

This script sends the same kind of request (command 01) to other addresses,
to find out whether the ROM still reads memory on a locked chip. It never
sends anything else: no unlock (B5 ...), no RAM code, no erase, no write.

Reference: the bytes at 0x3800 are known, because they are our own image
(power_fw/.pio/build/power/firmware_padded.bin, flashed through the ISDT
bootloader). If the ROM answers with those bytes, reads work and a full
dump is possible.

Wiring as for hc32flash: BOOT0 (pin 44) high, MCU TX PA14 (or PA9) to the
adapter RXD, MCU RX PA13 (or PA10) to the adapter TXD. Start the script,
then reset the MCU while it prints dots.

Use:
    python tools/hc32f030_isp_peek.py COM3
"""
import os
import sys
import time

import serial

HERE = os.path.dirname(os.path.abspath(__file__))
IMAGE = os.path.join(HERE, '..', 'power_fw', '.pio', 'build', 'power',
                     'firmware_padded.bin')
APP_BASE = 0x3800


def frame(addr, length):
    body = bytes([0x01]) + addr.to_bytes(4, 'little') + \
        length.to_bytes(2, 'little') + b'\x00\x00'
    return body + bytes([sum(body) & 0xFF])


def wait_rom(s, seconds=30):
    sys.stdout.write('Waiting for the ROM loader, reset the MCU now ')
    sys.stdout.flush()
    t0 = time.time()
    while time.time() - t0 < seconds:
        s.reset_input_buffer()
        s.write(b'\x18\xFF' * 50)
        time.sleep(0.1)
        if s.in_waiting:
            ack = s.read(s.in_waiting)
            if ack[-3:] == b'\x11' * 3:
                time.sleep(0.2)
                s.reset_input_buffer()
                print(' ok')
                return True
        sys.stdout.write('.')
        sys.stdout.flush()
    print(' no answer')
    return False


def request(s, addr, length):
    s.reset_input_buffer()
    s.write(frame(addr, length))
    s.flush()
    time.sleep(0.05 + length * 0.0012)
    deadline = time.time() + 1.0
    out = b''
    while time.time() < deadline:
        n = s.in_waiting
        if n:
            out += s.read(n)
            deadline = time.time() + 0.2
        else:
            time.sleep(0.02)
    return out


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    ref = None
    if os.path.exists(IMAGE):
        with open(IMAGE, 'rb') as f:
            ref = f.read()
    s = serial.Serial(sys.argv[1], 9600, timeout=1)
    if not wait_rom(s):
        return 1

    probes = [
        (0x0BFC, 2, 'lock word (same request as hc32flash)'),
        (APP_BASE, 2, 'our image, 2 bytes'),
        (APP_BASE, 16, 'our image, 16 bytes'),
        (0x0000, 16, 'ISDT bootloader vector table'),
        (0xFC00, 16, 'factory calibration'),
    ]
    for addr, length, what in probes:
        rx = request(s, addr, length)
        print('\n0x%05X len %-3d %s' % (addr, length, what))
        print('  tx', frame(addr, length).hex(' '))
        print('  rx', rx.hex(' ') if rx else '(nothing)')
        if ref and APP_BASE <= addr < APP_BASE + len(ref):
            exp = ref[addr - APP_BASE:addr - APP_BASE + length]
            print('  expected data', exp.hex(' '))
    s.close()
    return 0


if __name__ == '__main__':
    sys.exit(main())
