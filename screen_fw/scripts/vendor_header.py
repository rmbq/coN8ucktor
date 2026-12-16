"""PlatformIO post-build step: put the address of g_app_info into vector-table
slots 7..10 of the application, as the stock NXHOSTP image does.

Both firmware.elf and firmware.bin are patched, so flashing either file (or
starting a debug session) gives the same image.
"""
import os
import struct
import subprocess

Import("env")  # noqa: F821  (provided by PlatformIO/SCons)

# Image base from board_upload.offset_address: 0x6000 behind the vendor
# bootloader (env screen), 0x0 without it (env screen_nobl).
APP_BASE = int(str(env.BoardConfig().get("upload.offset_address", "0x6000")), 0)  # noqa: F821
SLOTS = range(7, 11)
SYMBOL = "g_app_info"


def symbol_address(elf_path):
    nm = env.subst("$NM") or "arm-none-eabi-nm"  # noqa: F821
    out = subprocess.check_output([nm, elf_path], text=True)
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[2] == SYMBOL:
            return int(parts[0], 16)
    raise SystemExit("vendor_header.py: symbol %s not found" % SYMBOL)


def elf_file_offset(data, address):
    """File offset of a virtual address, from the ELF32 program headers."""
    if data[:4] != b"\x7fELF" or data[4] != 1:
        raise SystemExit("vendor_header.py: not an ELF32 file")
    e_phoff, = struct.unpack_from("<I", data, 0x1C)
    e_phentsize, e_phnum = struct.unpack_from("<HH", data, 0x2A)
    for i in range(e_phnum):
        p_type, p_offset, p_vaddr, p_paddr, p_filesz = struct.unpack_from(
            "<IIIII", data, e_phoff + i * e_phentsize)
        if p_type == 1 and p_paddr <= address < p_paddr + p_filesz:
            return p_offset + (address - p_paddr)
    raise SystemExit("vendor_header.py: 0x%X not in a loadable segment" % address)


def patch_words(blob, offset, value):
    for slot in SLOTS:
        struct.pack_into("<I", blob, offset + slot * 4, value)


def patch(target, source, env):  # noqa: ARG001
    build_dir = env.subst("$BUILD_DIR")
    elf_path = os.path.join(build_dir, env.subst("${PROGNAME}.elf"))
    bin_path = os.path.join(build_dir, env.subst("${PROGNAME}.bin"))
    addr = symbol_address(elf_path)

    elf = bytearray(open(elf_path, "rb").read())
    patch_words(elf, elf_file_offset(elf, APP_BASE), addr)
    open(elf_path, "wb").write(elf)

    if os.path.exists(bin_path):
        blob = bytearray(open(bin_path, "rb").read())
        patch_words(blob, 0, addr)          # the .bin starts at APP_BASE
        open(bin_path, "wb").write(blob)

    print("vendor_header.py: vector slots 7..10 = 0x%08X (%s)" % (addr, SYMBOL))


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", patch)  # noqa: F821
