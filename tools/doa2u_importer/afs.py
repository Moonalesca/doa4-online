"""One-entry AFS reader. Layout (little-endian): magic 'AFS\\0', u32 count, then count x (u32 offset, u32 size).
Only the entry asked for is read (by seeking), never the whole archive."""
import struct

from . import ImportRefused

TABLE_CAP = 65536   # entries read by read_table at most (512 KiB of table); the real DOA2U archives hold far fewer


def read_table(afs_path):
    """Read the header and the entry table (never an entry body), so a file that cannot be read fails here with an
    OSError (one-pick fix round 1, Important 2: an online-only file that fails to fetch). Content is not judged: a
    file without the AFS magic stops after its first 8 bytes and is left to the later steps, as before."""
    with open(afs_path, "rb") as f:
        head = f.read(8)
        if len(head) == 8 and head[:4] == b"AFS\0":
            f.read(8 * min(struct.unpack_from("<I", head, 4)[0], TABLE_CAP))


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
