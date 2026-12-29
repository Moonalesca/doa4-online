#!/usr/bin/env python3
"""Makes alpha152_dimensions.bin from your own decrypted copy of Dead or Alive Dimensions.

The file holds two of Alpha-152's animations in DOA4's format, for her dive attack and her back + P strike
(src/doa4_alpha_attacks.h, which also describes the layout). Put it beside the game's exe. The image is only read.
It is game data: never commit it or share it.

    python tools/alpha152_dimensions.py doad.cci alpha152_dimensions.bin
"""
import argparse
import os
import struct
import sys

MAGIC = b"A152DIM1"
ANIMATIONS = (301, 637)
CHANNELS = 44
NONE = 0xFFFFFFFF


def fail(text):
    sys.exit("error: " + text)


def read_at(f, offset, size):
    f.seek(offset)
    data = f.read(size)
    if len(data) != size:
        fail("the file ends too early (offset %#x)" % offset)
    return data


def find_in_romfs(f, wanted):
    """Offset and size of a file (a path such as /bin/alpha.mot) in the RomFS of an NCSD image's first partition."""
    def u32(data, at):
        return struct.unpack_from("<I", data, at)[0]

    head = read_at(f, 0, 0x200)
    if head[0x100:0x104] != b"NCSD":
        fail("not an NCSD (.cci/.3ds) image")
    unit = 0x200 << head[0x18E]
    ncch = u32(head, 0x120) * unit
    part = read_at(f, ncch, 0x200)
    if part[0x100:0x104] != b"NCCH":
        fail("the first partition is not an NCCH")
    if not part[0x18F] & 4:
        fail("the image is encrypted; a decrypted one is needed")
    romfs = ncch + u32(part, 0x1B0) * unit
    ivfc = read_at(f, romfs, 0x60)
    if ivfc[:4] != b"IVFC":
        fail("no readable RomFS")
    block = 1 << u32(ivfc, 0x4C)
    level3 = romfs + (0x60 + u32(ivfc, 8) + block - 1) // block * block
    h = struct.unpack("<10I", read_at(f, level3, 40))
    dirs, files = read_at(f, level3 + h[3], h[4]), read_at(f, level3 + h[7], h[8])
    parts = wanted.strip("/").split("/")
    at = 0  # the root directory
    for name in parts[:-1]:
        child = struct.unpack_from("<6I", dirs, at)[2]
        while child != NONE:
            _, sibling, _, _, _, length = struct.unpack_from("<6I", dirs, child)
            if dirs[child + 24:child + 24 + length].decode("utf-16-le") == name:
                break
            child = sibling
        if child == NONE:
            fail("no folder %s in the RomFS" % name)
        at = child
    entry = struct.unpack_from("<6I", dirs, at)[3]
    while entry != NONE:
        _, sibling, offset, size, _, length = struct.unpack_from("<IIQQII", files, entry)
        if files[entry + 32:entry + 32 + length].decode("utf-16-le") == parts[-1]:
            return level3 + h[9] + offset, size
        entry = sibling
    fail("no file %s in the RomFS" % wanted)


def convert(mot, animation):
    """One animation's block and its table's offset in it: 16-bit key data, then 44 channel offsets from the block's
    start (NONE = no such channel), all big-endian."""
    empty = struct.unpack_from("<I", mot, 0)[0]
    table = struct.unpack_from("<I", mot, 4 * animation)[0]
    if table == empty or table + 4 * CHANNELS > len(mot):
        fail("animation %d is not in this alpha.mot" % animation)
    channels = struct.unpack_from("<%dI" % CHANNELS, mot, table)
    used = [c for c in channels if c != 0]
    if not used:
        fail("animation %d has no channels" % animation)
    start = min(used)
    size = table - start
    if not 0 < size < 0x8000 or size % 4 or max(used) >= table or any((c - start) % 2 for c in used):
        fail("animation %d has an unexpected layout" % animation)
    block = struct.pack(">%dH" % (size // 2), *struct.unpack_from("<%dH" % (size // 2), mot, start))
    block += struct.pack(">%dI" % CHANNELS, *(c - start if c else NONE for c in channels))
    return block, size


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("image", help="your decrypted Dimensions image (.cci/.3ds)")
    parser.add_argument("output", help="the file to write")
    args = parser.parse_args()
    if os.path.exists(args.output) and os.path.samefile(args.image, args.output):
        fail("input and output are the same file")
    with open(args.image, "rb") as f:
        offset, size = find_in_romfs(f, "/bin/alpha.mot")
        mot = read_at(f, offset, size)
    out = bytearray(MAGIC)
    for animation in ANIMATIONS:
        block, table = convert(mot, animation)
        out += struct.pack(">3I", animation, len(block), table) + block
    with open(args.output, "wb") as f:
        f.write(out)
    print("%s: %d bytes" % (args.output, len(out)))


if __name__ == "__main__":
    main()
