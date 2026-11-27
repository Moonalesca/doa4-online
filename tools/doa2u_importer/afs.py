"""One-entry AFS reader. Layout (little-endian): magic 'AFS\\0', u32 count, then count x (u32 offset, u32 size).
Only the entry asked for is read (by seeking), never the whole archive."""
import struct

from . import ImportRefused


def read_entry(afs_path, index, max_size=None):
    """The entry's bytes. With max_size, an entry whose table size is not exactly max_size is refused before it is
    read; an entry that runs past the end of the file is refused before it is read either way."""
    with open(afs_path, "rb") as f:
        head = f.read(8)
        if len(head) < 8 or head[:4] != b"AFS\0":
            raise ImportRefused(afs_path, "not an AFS archive (magic %r)" % head[:4])
        count = struct.unpack_from("<I", head, 4)[0]
        if not 0 <= index < count:
            raise ImportRefused(afs_path, "entry %d is not in the archive (%d entries)" % (index, count))
        f.seek(8 + 8 * index)
        entry = f.read(8)
        if len(entry) != 8:
            raise ImportRefused(afs_path, "entry table truncated at entry %d" % index)
        offset, size = struct.unpack("<II", entry)
        if max_size is not None and size != max_size:
            raise ImportRefused(afs_path, "entry %d is 0x%X bytes, expected 0x%X" % (index, size, max_size))
        f.seek(0, 2)
        if offset + size > f.tell():
            raise ImportRefused(afs_path, "entry %d truncated (ends at 0x%X, file 0x%X bytes)"
                                % (index, offset + size, f.tell()))
        f.seek(offset)
        return f.read(size)
