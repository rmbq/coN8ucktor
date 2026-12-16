"""PlatformIO post-build step for the power board image.

1. Put the address of g_app_info into vector-table slots 7..10 of the
   application, as the stock NXSLAVEP image does. Both firmware.elf and
   firmware.bin are patched, so flashing either file gives the same image.
2. Check that the image fits the 0xB000 byte update region and write
   firmware_padded.bin: the image padded with 0xFF to exactly 0xB000 bytes,
   which is what the screen board writes to the power board. Print the 32 bit
   little-endian word sum of the padded image: that is the sum of the F6
   verify command (docs/power_board_bootloader.md section 4, Checksum32).
3. Write firmware_standalone.bin, for a chip without the vendor bootloader
   (erased through the HC32 ROM ISP loader, then written from address 0):
   a boot stub at 0x0 that loads MSP and the reset vector from 0x3800 and
   jumps there, 0xFF up to 0x3800, then the image. The application itself is
   the same as in firmware.bin; it still sets VTOR to 0x3800.
"""
import os
import struct
import subprocess

Import("env")  # noqa: F821  (provided by PlatformIO/SCons)

APP_BASE = 0x3800
APP_SIZE = 0xB000          # update region 0x3800..0xE7FF
SLOTS = range(7, 11)
SYMBOL = "g_app_info"

# Boot stub for address 0, assembled with arm-none-eabi-gcc 12.3.1:
#   0x00  .word 0x20002000        initial MSP (top of the 8 KB RAM)
#   0x04  .word 0x11              reset   -> 0x10 (Thumb)
#   0x08  .word 0x1D, 0x1D        NMI, HardFault -> hang
#   0x10  ldr  r0, =0x3800
#   0x12  ldr  r1, [r0]           application MSP
#   0x14  msr  msp, r1
#   0x18  ldr  r1, [r0, #4]       application reset handler
#   0x1A  bx   r1
#   0x1C  b    .                  hang
#   0x20  .word 0x3800            literal pool
BOOT_STUB = bytes.fromhex(
    "00200020" "11000000" "1d000000" "1d000000"
    "0348" "0168" "81f30888" "4168" "0847" "fee7" "0000" "00380000")
assert len(BOOT_STUB) == 0x24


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


def word_sum(blob):
    """Checksum32: sum of the little-endian 32 bit words, modulo 2**32."""
    total = 0
    for (word,) in struct.iter_unpack("<I", bytes(blob)):
        total = (total + word) & 0xFFFFFFFF
    return total


def patch(target, source, env):  # noqa: ARG001
    build_dir = env.subst("$BUILD_DIR")
    elf_path = os.path.join(build_dir, env.subst("${PROGNAME}.elf"))
    bin_path = os.path.join(build_dir, env.subst("${PROGNAME}.bin"))
    pad_path = os.path.join(build_dir, env.subst("${PROGNAME}_padded.bin"))
    addr = symbol_address(elf_path)

    elf = bytearray(open(elf_path, "rb").read())
    patch_words(elf, elf_file_offset(elf, APP_BASE), addr)
    open(elf_path, "wb").write(elf)

    blob = bytearray(open(bin_path, "rb").read())
    patch_words(blob, 0, addr)              # the .bin starts at APP_BASE
    open(bin_path, "wb").write(blob)

    print("vendor_header.py: vector slots 7..10 = 0x%08X (%s)" % (addr, SYMBOL))

    if len(blob) > APP_SIZE:
        raise SystemExit("vendor_header.py: image is %d bytes, the update region "
                         "is %d (0x%X) bytes" % (len(blob), APP_SIZE, APP_SIZE))
    padded = bytes(blob) + b"\xFF" * (APP_SIZE - len(blob))
    assert len(padded) == APP_SIZE
    open(pad_path, "wb").write(padded)
    print("vendor_header.py: %s = %d bytes (image %d + 0xFF padding), "
          "F6 word sum 0x%08X" % (os.path.basename(pad_path), len(padded),
                                  len(blob), word_sum(padded)))

    std_path = os.path.join(build_dir, env.subst("${PROGNAME}_standalone.bin"))
    std = BOOT_STUB + b"\xFF" * (APP_BASE - len(BOOT_STUB)) + bytes(blob)
    open(std_path, "wb").write(std)
    print("vendor_header.py: %s = %d bytes (boot stub at 0x0, image at 0x%X)"
          % (os.path.basename(std_path), len(std), APP_BASE))


env.AddPostAction("$BUILD_DIR/${PROGNAME}.bin", patch)  # noqa: F821
