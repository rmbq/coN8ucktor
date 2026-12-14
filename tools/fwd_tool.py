#!/usr/bin/env python3
"""ISDT N8/N16/N24 ".fwd" firmware container tool.

Format (reconstructed from ISD Go SCU/Form_Update.cs, SmartLink.cs and the
firmware itself):

    struct TFileHeadInfo {          // 32 bytes, little-endian, never encrypted
        uint32 EncryptionKey;       // Key1
        uint32 FileCheckSum;        // Key2 (initial XOR key)
        uint32 AppStorageOffset;    // flash address of the app (0x08004000)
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

The decrypted app holds two images, each tagged with a 0xAA55CC33 info table:
    host  "NXHOST"  linked at 0x08004000 (STM32F10x, Cortex-M3)
    slave "NXSLAVE" linked at 0x08002800, stored at host address 0x08036800
          (the host flashes it into the charger slave MCU over USART3).
"""
import argparse
import struct
import sys
from pathlib import Path

HEAD = struct.Struct("<8I")
INFO_MAGIC = 0xAA55CC33
SLAVE_OFFSET_IN_APP = 0x08036800 - 0x08004000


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
    out = Path(args.outdir)
    out.mkdir(parents=True, exist_ok=True)
    (out / ("app_0x%08X.bin" % h["app_offset"])).write_bytes(app)
    (out / ("host_0x%08X.bin" % h["app_offset"])).write_bytes(app[:SLAVE_OFFSET_IN_APP])
    (out / "slave_0x08002800.bin").write_bytes(app[SLAVE_OFFSET_IN_APP:])
    for addr, name, hw, sw, start, size in find_info_tables(app, h["app_offset"]):
        print(f"info @0x{addr:08X}: {name:8s} hw {'.'.join(map(str, hw))} "
              f"sw {'.'.join(map(str, sw))} start 0x{start:08X} size 0x{size:X}")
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
