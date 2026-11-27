"""One-entry AFS reader. Layout (little-endian): magic 'AFS\\0', u32 count, then count x (u32 offset, u32 size).
Only the entry asked for is read (by seeking), never the whole archive."""
import struct

from . import ImportRefused


def read_entry(afs_path, index):
    with open(afs_path, "rb") as f:
        head = f.read(8)
        if len(head) < 8 or head[:4] != b"AFS\0":
            raise ImportRefused(afs_path, "not an AFS archive (magic %r)" % head[:4])
        count = struct.unpack_from("<I", head, 4)[0]
        if not 0 <= index < count:
            raise ImportRefused(afs_path, "entry %d is not in the archive (%d entries)" % (index, count))
        f.seek(8 + 8 * index)
        offset, size = struct.unpack("<II", f.read(8))
        f.seek(offset)
        data = f.read(size)
    if len(data) != size:
        raise ImportRefused(afs_path, "entry %d truncated (0x%X of 0x%X bytes)" % (index, len(data), size))
    return data
