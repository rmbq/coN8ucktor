#!/usr/bin/env python3
"""Convert the simulator's screenshots (24-bit uncompressed BMP) to PNG.

Uses only the standard library (zlib, struct). Usage:

    python scripts/bmp2png.py FILE.bmp [FILE.bmp ...]

Each FILE.bmp is written next to itself as FILE.png.
"""
import struct
import sys
import zlib


def read_bmp(path):
    data = open(path, "rb").read()
    if data[:2] != b"BM":
        raise SystemExit("%s: not a BMP file" % path)
    offset, = struct.unpack_from("<I", data, 10)
    width, height, planes, bpp, compression = struct.unpack_from("<iiHHI", data, 18)
    if bpp not in (24, 32) or compression not in (0, 3):
        raise SystemExit("%s: only 24/32-bit uncompressed BMP is supported" % path)
    step = bpp // 8
    stride = (width * step + 3) & ~3
    rows = []
    for y in range(abs(height)):
        src_y = abs(height) - 1 - y if height > 0 else y
        line = data[offset + src_y * stride: offset + src_y * stride + width * step]
        rgb = bytearray()
        for x in range(width):
            b, g, r = line[x * step: x * step + 3]
            rgb += bytes((r, g, b))
        rows.append(bytes(rgb))
    return width, abs(height), rows


def write_png(path, width, height, rows):
    def chunk(tag, payload):
        body = tag + payload
        return struct.pack(">I", len(payload)) + body + struct.pack(">I", zlib.crc32(body) & 0xFFFFFFFF)

    raw = b"".join(b"\0" + row for row in rows)
    png = b"\x89PNG\r\n\x1a\n"
    png += chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
    png += chunk(b"IDAT", zlib.compress(raw, 9))
    png += chunk(b"IEND", b"")
    open(path, "wb").write(png)


def main():
    for path in sys.argv[1:]:
        w, h, rows = read_bmp(path)
        out = path[:-4] + ".png" if path.lower().endswith(".bmp") else path + ".png"
        write_png(out, w, h, rows)
        print(out)


if __name__ == "__main__":
    main()
