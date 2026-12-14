#!/usr/bin/env python3
"""ISDT N Series (N8/N16/N24) ".fwd" firmware container tool.

Format (reconstructed from ISD Go SCU/Form_Update.cs, SmartLink.cs and the
firmware itself):

    struct TFileHeadInfo {          // 32 bytes, little-endian, never encrypted
        uint32 EncryptionKey;       // Key1
        uint32 FileCheckSum;        // Key2 (initial XOR key)
        uint32 AppStorageOffset;    // flash address of the app (0x6000 or 0x08004000)
        uint32 DataStorageOffset;   // external-flash address of the data part
        uint32 AppSize;             // bytes of app image
        uint32 DataSize;            // bytes of data image
        uint32 OriginalBaudRate;    // 115200
        uint32 RapidBaudRate;       // 115200
    };
    uint8 payload[AppSize + DataSize];   // XOR-stream encrypted, 32-bit words

Decryption of each 32-bit word w at file offset >= 32:
    plain = w ^ key2;  key2 = (key2 + key1) ^ key1   (mod 2**32)

The scheme is symmetric, so "encrypt" is the same operation.

The decrypted app holds two images, each tagged with a 0xAA55CC33 info table.
The embedded slave image is found from its own vector table, whose reserved
slot 7 points at the slave info table. Known files:
    nxxp 2.2.0.4: host "NXHOSTP" at 0x00006000 (HC32F460),
                  slave "NXSLAVEP" linked 0x00003800 (HC32F030), stored at 0x0003A000
    nx 1.0.0.12:  host "NXHOST" at 0x08004000 (GD32F30x-class),
                  slave "NXSLAVE" linked 0x08002800 (GD32F3x0), stored at 0x08036800
"""
import argparse
import struct
import sys
from pathlib import Path

HEAD = struct.Struct("<8I")
INFO_MAGIC = 0xAA55CC33


def find_slave_offset(app: bytes, base: int):
    """Offset of the embedded slave image inside the app, or None."""
    tables = list(find_info_tables(app, base))
    if len(tables) < 2:
        return None
    tbl_addr, _, _, _, s_start, _ = tables[1]
    tbl_off = tbl_addr - base
    for off in range(0, tbl_off, 0x100):
        slot7 = struct.unpack_from("<I", app, off + 28)[0]
        if slot7 == s_start + (tbl_off - off):
            return off
    return None


def xor_stream(buf: bytearray, key1: int, key2: int, start: int, end: int) -> None:
    for i in range(start, end, 4):
        (w,) = struct.unpack_from("<I", buf, i)
        struct.pack_into("<I", buf, i, w ^ key2)
        key2 = ((key2 + key1) & 0xFFFFFFFF) ^ key1


def parse_head(buf: bytes) -> dict:
    names = ("key1", "key2", "app_offset", "data_offset", "app_size",
             "data_size", "baud", "rapid_baud")
    return dict(zip(names, HEAD.unpack_from(buf, 0)))


def find_info_tables(app: bytes, base: int):
    """Yield (address, name, hw, sw, start, size) for each info table."""
    magic = struct.pack("<I", INFO_MAGIC)
    pos = app.find(magic)
    while pos >= 0:
        name = app[pos + 4:pos + 12].split(b"\0")[0].decode("ascii", "replace")
        hw = tuple(app[pos + 12:pos + 16])
        sw = tuple(app[pos + 16:pos + 20])
        start, size = struct.unpack_from("<II", app, pos + 20)
        if name.isalnum():  # skip code that merely compares against the magic
            yield base + pos, name, hw, sw, start, size
        pos = app.find(magic, pos + 4)


def cmd_info(args):
    buf = Path(args.input).read_bytes()
    h = parse_head(buf)
    for k, v in h.items():
        print(f"{k:12s} 0x{v:08X} ({v})")
    total = HEAD.size + h["app_size"] + h["data_size"]
    print(f"expected file size {total}, actual {len(buf)}")


def cmd_crypt(args):
    buf = bytearray(Path(args.input).read_bytes())
    h = parse_head(buf)
    end = HEAD.size + h["app_size"] + h["data_size"]
    xor_stream(buf, h["key1"], h["key2"], HEAD.size, end)
    Path(args.output).write_bytes(buf)
    print(f"wrote {args.output} ({len(buf)} bytes)")


def cmd_split(args):
    buf = Path(args.input).read_bytes()
    h = parse_head(buf)
    app = buf[HEAD.size:HEAD.size + h["app_size"]]
    base = h["app_offset"]
    out = Path(args.outdir)
    out.mkdir(parents=True, exist_ok=True)
    (out / ("app_0x%08X.bin" % base)).write_bytes(app)
    tables = list(find_info_tables(app, base))
    for addr, name, hw, sw, start, size in tables:
        print(f"info @0x{addr:08X}: {name:8s} hw {'.'.join(map(str, hw))} "
              f"sw {'.'.join(map(str, sw))} start 0x{start:08X} size 0x{size:X}")
    off = find_slave_offset(app, base)
    if off is not None:
        host_name = tables[0][1]
        slave_name, slave_start = tables[1][1], tables[1][4]
        (out / ("%s_host_0x%08X.bin" % (host_name, base))).write_bytes(app[:off])
        (out / ("%s_slave_0x%08X.bin" % (slave_name, slave_start))).write_bytes(app[off:])
        print(f"slave image at app offset 0x{off:X} (host address 0x{base + off:08X})")
    print(f"split into {out}")


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("info", help="print the 32-byte header")
    s.add_argument("input")
    s.set_defaults(func=cmd_info)
    for name in ("decrypt", "encrypt"):
        s = sub.add_parser(name, help=f"{name} the payload (symmetric XOR stream)")
        s.add_argument("input")
        s.add_argument("output")
        s.set_defaults(func=cmd_crypt)
    s = sub.add_parser("split", help="split a DECRYPTED .fwd into host/slave images")
    s.add_argument("input")
    s.add_argument("outdir")
    s.set_defaults(func=cmd_split)
    args = p.parse_args(argv)
    args.func(args)


if __name__ == "__main__":
    sys.exit(main())
