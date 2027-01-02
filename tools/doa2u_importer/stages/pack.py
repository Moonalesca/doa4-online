"""The packed form of stage.tp and stage_dat.bin that the game unpacks when a stage loads (format: src/doa4_doa2u_stage_pack.h).

Head (28 bytes: mark, version, block size, blocks, size, CRC-32 of head and table), a table of (packed size, CRC-32, layout) per
block, and the blocks. A block is stored as it is when packing does not make it smaller.
"""
import struct
import zlib
from concurrent.futures import ThreadPoolExecutor

BLOCK = 256 * 1024
LARGEST_BLOCK = 4 << 20     # the game's reader takes no larger one
LAYOUTS = ((), (1, 1, 1, 1), (2, 2, 2, 2), (4, 4), (2, 6, 4, 4))  # kLayouts in doa4_doa2u_stage_pack.h


def columns(b, widths):
    """The block with each column of its records in one piece; the bytes after the last whole record stay last."""
    rec = sum(widths)
    n = len(b) // rec * rec
    out, at = [], 0
    for w in widths:
        col = bytearray(n // rec * w)
        for k in range(w):
            col[k::w] = b[at + k:n:rec]
        out.append(bytes(col))
        at += w
    return b"".join(out) + b[n:]


def undo(b, widths):
    rec = sum(widths)
    n = len(b) // rec * rec
    out, at, src = bytearray(b), 0, 0
    for w in widths:
        size = n // rec * w
        for k in range(w):
            out[at + k:n:rec] = b[src + k:src + size:w]
        at += w
        src += size
    return bytes(out)


def pack_block(b):
    best = (b, 0)
    for i, widths in enumerate(LAYOUTS):
        z = zlib.compress(columns(b, widths) if widths else b, 9)
        if len(z) < len(best[0]):
            best = (z, i)
    return best


def pack(data, threads=6):
    """The packed file, the same for any number of threads. It is unpacked again and compared first; ValueError when that fails or there
    is nothing to pack."""
    if not data:
        raise ValueError("nothing to pack")
    parts = [data[i:i + BLOCK] for i in range(0, len(data), BLOCK)]
    with ThreadPoolExecutor(threads) as x:
        done = list(x.map(pack_block, parts))
    table = b"".join(struct.pack("<III", len(z), zlib.crc32(p), i) for (z, i), p in zip(done, parts))
    head = struct.pack("<4sIIIQ", b"D2SP", 1, BLOCK, len(parts), len(data))
    crc = zlib.crc32(head + b"\0\0\0\0" + table)
    packed = head + struct.pack("<I", crc) + table + b"".join(z for z, _ in done)
    if unpack(packed) != data:
        raise ValueError("the packed file does not give the original back")
    return packed


def inflate(z, size):
    """The unpacked bytes of one block, never more than one over `size`."""
    d = zlib.decompressobj()
    try:
        b = d.decompress(z, size + 1)
    except zlib.error as e:
        raise ValueError("a packed block is damaged") from e
    if not d.eof or d.unused_data:
        raise ValueError("a packed block is damaged")
    return b


def unpack(p):
    """The original of a packed file; ValueError for anything that is not whole."""
    if len(p) < 0x1C or p[:4] != b"D2SP":
        raise ValueError("not a packed stage file")
    ver, block, count, size, crc = struct.unpack_from("<IIIQI", p, 4)
    if ver != 1:
        raise ValueError("packed stage file version %d, not 1" % ver)
    if not 0 < block <= LARGEST_BLOCK or not size or count != (size + block - 1) // block or len(p) < 0x1C + 12 * count:
        raise ValueError("the packed file's head is damaged")
    at, out = 0x1C + 12 * count, []
    if zlib.crc32(p[:0x18] + b"\0\0\0\0" + p[0x1C:at]) != crc:
        raise ValueError("the packed file's head is damaged")
    for i in range(count):
        n, crc, layout = struct.unpack_from("<III", p, 0x1C + 12 * i)
        want = min(block, size - i * block)
        if not 0 < n <= want or layout >= len(LAYOUTS) or at + n > len(p):
            raise ValueError("a packed block is damaged")
        b = p[at:at + n]
        at += n
        if n != want:
            b = inflate(b, want)
        if layout:
            b = undo(b, LAYOUTS[layout])
        if len(b) != want or zlib.crc32(b) != crc:
            raise ValueError("a packed block is damaged")
        out.append(b)
    if at != len(p):
        raise ValueError("bytes after the last packed block")
    return b"".join(out)
