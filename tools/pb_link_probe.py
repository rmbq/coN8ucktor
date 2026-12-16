#!/usr/bin/env python3
"""Act as the screen board on the power board link, discovery only.

Sends the stock discovery pair over and over (D0 broadcast, then D2 with
address 3) and prints every frame and every stray byte the power board
sends back, with a time stamp. Use it to see, without the screen board and
without SWD:

  * whether the application answers at all (D3 with byte 1 = 1),
  * whether the ISDT bootloader answers right after power-on or reset
    (D3 with byte 1 = 0), and for how long,
  * whether the board sends anything on its own.

It sends nothing else: no F0, no update commands.

Link: 115200 8N1, frames AA | src<<4|dst | len | data | sum8, where sum8 is
the sum of the address, length and data bytes, and any 0xAA after the sync
is sent twice (src/common/link_protocol.c). Host address 2.

Wiring (power board, HC32F030 LQFP48), charger off, screen cable unplugged:
  adapter RXD  -> pin 30 (PA9,  MCU TX)
  adapter TXD  -> pin 31 (PA10, MCU RX)
  adapter GND  -> GND
  pin 33 (PA12, chain in) -> 3.3 V through 1 kOhm. Without it the
      application ignores D2, because only the first board in the chain
      (chain in high) may take an address.
  BOOT0 (pin 44) low, so that the chip boots from flash.

Start the script, then power-cycle or reset the power board while it runs.

Use:
    python tools/pb_link_probe.py COM3 [seconds]
"""
import sys
import time

import serial

SYNC = 0xAA
HOST = 2


def encode(src, dst, data):
    addr = (src << 4) | (dst & 0x0F)
    body = [addr, len(data)] + list(data)
    out = [SYNC]
    for b in body + [sum(body) & 0xFF]:
        out.append(b)
        if b == SYNC:
            out.append(SYNC)
    return bytes(out)


class Parser:
    """Same state machine as Link_ParseByte, without the address filter."""

    def __init__(self):
        self.state = 'idle'
        self.odd_sync = False
        self.buf = []
        self.need = 0

    def feed(self, b):
        if b == SYNC:
            if not self.odd_sync:
                self.odd_sync = True
                return None
            self.odd_sync = False          # escaped data byte 0xAA
        elif self.odd_sync:
            self.odd_sync = False
            self.state = 'addr'
            self.buf = []
        if self.state == 'idle':
            return None
        self.buf.append(b)
        if self.state == 'addr':
            self.state = 'len'
        elif self.state == 'len':
            self.need = b
            self.state = 'data' if b else 'sum'
        elif self.state == 'data':
            if len(self.buf) - 2 >= self.need:
                self.state = 'sum'
        elif self.state == 'sum':
            self.state = 'idle'
            body, s = self.buf[:-1], self.buf[-1]
            ok = (sum(body) & 0xFF) == s
            return body[0] >> 4, body[0] & 0x0F, bytes(body[2:]), ok
        return None


def describe(src, dst, data):
    if data[:1] == b'\xD3' and len(data) >= 2:
        who = {0: 'BOOTLOADER', 1: 'APPLICATION'}.get(data[1], 'byte1=%d' % data[1])
        return 'D3 from %s' % who
    return ''


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    seconds = float(sys.argv[2]) if len(sys.argv) > 2 else 30.0
    s = serial.Serial(sys.argv[1], 115200, timeout=0)
    d0 = encode(HOST, 0, [0xD0])
    d2 = encode(HOST, 0, [0xD2, 0x03])
    p = Parser()
    t0 = time.time()
    next_tx = 0.0
    phase = 0
    stray = bytearray()
    total = 0
    print('Sending D0 / D2 03 every 100 ms for %.0f s. Power-cycle or reset '
          'the power board now.' % seconds)
    while time.time() - t0 < seconds:
        now = time.time() - t0
        if now >= next_tx:
            s.write(d0 if phase == 0 else d2)
            next_tx = now + (0.02 if phase == 0 else 0.08)
            phase ^= 1
        n = s.in_waiting
        if not n:
            time.sleep(0.002)
            continue
        rx = s.read(n)
        total += len(rx)
        for b in rx:
            fr = p.feed(b)
            if p.state == 'idle' and fr is None and b != SYNC:
                stray.append(b)
            if fr is None:
                continue
            src, dst, data, ok = fr
            if src == HOST:
                continue                       # our own echo, if any
            if stray:
                print('%8.3f  stray bytes: %s' % (now, stray.hex(' ')))
                stray.clear()
            print('%8.3f  %X>%X %s%s  %s' % (now, src, dst, data.hex(' '),
                  '' if ok else '  BAD SUM', describe(src, dst, data)))
    if stray:
        print('stray bytes at the end: %s' % stray.hex(' '))
    print('Received %d bytes in total (own echo included).' % total)
    s.close()
    return 0


if __name__ == '__main__':
    sys.exit(main())
