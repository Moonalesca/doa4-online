"""The game-bytes check (DOA2U one-pick plan Task 6; spec 4.9 and 11.5; plan-check S1, S2; rulings OP-SDD12, OP-SDD13):
proves that no file of a doa2u/ tree equals or contains bytes of the player's game files, before the tree is staged.

  py -3 -I tools/game_bytes_check.py --tree <doa2u folder> --game <file or folder> [--game ...] --out <report.json>

The game side is every file named by --game, and every file under a --game folder (never above it; a symbolic link
or junction under a folder is skipped and named, one given as --game is an error). Every game file is opened
read-only. Standard library only.

Two searches, per packaged file:
- Whole file: the SHA-256 of every packaged file of 1 byte or more against every game file and every entry of every
  game *.afs (read with tools/doa2u_importer/afs.py; only entries and files of a packaged file's size are hashed).
- Contained bytes: every 64-byte chunk of every game file at offsets 0, 64, 128, ... (raw bytes: archives are read as
  files, so entry boundaries do not matter), plus the file's last 64 bytes when its size is not a multiple of 64, is
  put in a Bloom filter (2^33 bits = 1 GiB, 3 probes by double hashing) under the hash int.from_bytes(chunk) % P,
  P = 2^61 - 1. Then a window of 64 bytes slides by 1 byte over every packaged file of 64 bytes or more, its hash
  rolled in base 256. Any copy of 127 bytes or more covers one whole aligned game chunk, so it is found at every
  offset on both sides. A window whose probes are all set is a candidate; a second pass over the game side compares
  each candidate's hash, then its SHA-256, with every game chunk, so a filter or hash coincidence never refuses.
- Low-information chunks are never indexed, slid into candidates or confirmed, on either side (low_info(); OP-SDD13,
  OP-SDD17, OP-SDD18 deviations): a 64-byte chunk that repeats with a period of 1, 2, 4 or 8 bytes ("period"), whose
  most frequent byte fills 48 or more of its bytes ("majority": zero padding, sparse fill), that is a constant-step
  sequence of 1-, 2- or 4-byte words in either byte order at any phase ("progression": counting ramps), or that is at
  most 3 runs of equal bytes ("runs"), which carries no game content. The report counts the skips per reason and side
  (on the packaged side: filter candidates dropped). An empty packaged file has no bytes and is not compared.
- A confirmed window whose SHA-256 is in ACCEPTED_WINDOWS (named public windows, such as the linker's MS-DOS stub), or
  is any 64-byte window of a public table computed at load (computed_tables(): the CRC-32 table of polynomial
  0xEDB88320, zlib's static Huffman trees and its _dist_code / _length_code, the NFKC half-width katakana map; the
  u16 and u32 tables in both byte orders), is not a hit in any file; the report's stats count them per name
  (OP-SDD18 (c), OP-SDD20, OP-SDD21).
- Each packaged file is read once: that read is hashed for the listing and the whole-file search, and slid.
- Containers (OP-SDD39, final review B I1): compressed bytes hide a copy from the slide, so every packaged file that is
  a container is also opened, and each member's inflated bytes are checked with the same two searches as a file,
  named <container>!<member> (nested containers too, <a>!<b>!<c>, at most CONTAINER_DEPTH deep). The kinds, by
  content or by name: a zip (it starts with a zip local header or end record, or is named *.zip: every member,
  stored or compressed), a gzip stream (it starts with 1F 8B, or is named *.gz: its content, named after the file
  less .gz), and a .NET single-file bundle (it starts with MZ and holds the bundle signature after a non-zero
  header offset: every entry, compressed or stored, by the manifest of format 1, 2 or 6). A container of one of these
  kinds that cannot be read (truncated, malformed, a bundle format or zip method this check does not read, a member
  that does not inflate) refuses by name, its reason in "container_error": it fails closed. Members are listed under
  "members" (path, size, sha256: of the member's own inflated bytes), never under "files". A member takes its tree
  file's class: a member of an allow-listed file or of a file pinned as third-party is reported there (with the pin's
  source), not refused; a container that cannot be read refuses whatever its class. Other compressed forms (bzip2,
  xz, 7z, cab, PNG's zlib streams, a zip appended to another file) are slid as stored bytes only.
- Member pins (OP-SDD41): a third-party list entry whose path is <tree path>!<member> (the member's name exactly as
  listed under "members") pins that member alone. When the member's own size and SHA-256 equal the entry, the member
  is third-party with the entry's source whatever its tree file's class, and is listed under "third_party" as a
  pinned file is; but a member of an ALLOW_LIST file stays allow-listed (the allow-list wins). A member pin whose size
  or hash differs is named in the notes ("pin mismatch: <path>!<member>") and the member keeps its tree file's class
  (checked like any member). A member pin covers neither its bundle's other members nor members nested inside it
  (each of those is classed by its own member pin or its tree file). The editor exe's bundled Microsoft .NET runtime
  is pinned this way (tools/doa2u_third_party.py proposes the members its own deps.json lists), while the exe itself
  and its other members (the editor authors' code) stay checked. The stats key "third_party_pins" counts every entry
  of the list, file pins and member pins together (its name is kept for its readers).

Adjacent confirmed windows merge into runs (packaged offset, length, game file, game offset). A packaged file at one
of the eight ALLOW_LIST paths (the editor authors' own builds and data, OP-SDD12) is reported with its run count and
matched byte total. A packaged file whose path, size and SHA-256 equal an entry of the pinned third-party list
(tools/doa2u_third_party.json, OP-SDD18 (b)) is reported under "third_party" with its source the same way; a listed
path whose size or hash differs is checked like any file and named in the notes ("pin mismatch: <path>"); a listed
path that is neither a tree file nor a member present is named too ("pin unused: <path>"). A hit in
any other file refuses. A refused file lists every run; allow-listed and third-party files list the first RUN_CAP
runs (all are counted). run_count and matched_bytes are lower bounds: each confirmed window keeps its first
MATCHES_KEPT game places, so a run can split where its continuation was not kept. The report (--out, JSON, never
overwritten, its folder must exist) lists every tree file as (path, size, sha256), which release_stage.py --doa2u
compares with the tree it stages.

Exit 0 = pass, 1 = refused (a hit outside the allow-list and the pins, or a container that cannot be read), 2 = a usage or read error (a report that
cannot be written included), or any other error with its traceback (no report written).
--filter-bits-log2, --prime and --third-party are for tests only.
"""
import argparse
import ctypes
import gzip
import hashlib
import io
import json
import math
import os
import struct
import sys
import time
import traceback
import unicodedata
import zipfile
import zlib

sys.dont_write_bytecode = True  # the import below must not leave tools/__pycache__ in the tree
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I leaves the script's folder off the path
from doa2u_importer import afs  # noqa: E402

PRIME = (1 << 61) - 1
CHUNK = 64
FILTER_BITS_LOG2 = 33
PROBES = 3
RUN_CAP = 50
MATCHES_KEPT = 4       # game places kept per confirmed window (all are counted)
BLOCK = CHUNK << 20    # game files are read 64 MiB at a time, a multiple of CHUNK
ALLOW_LIST = tuple("engine/_internal/" + p for p in (
    "native/doa4_costume_probe.exe", "native/doa4_costume_probe_rev1.exe",
    "native/doa4_resource_binding_probe.exe", "native/doa4_resource_binding_probe_rev1.exe",
    "native/rexruntime.dll", "native/rexgpu-xenos.dll", "data/rig.json", "data/source-inventory.json"))
# OP-SDD18 (c): 64-byte windows accepted in any file, by the SHA-256 of the window (hashes only, no bytes here). A
# confirmed window listed here is not a hit; the report's stats count them per name.
ACCEPTED_WINDOWS = {
    # the 64 bytes at offset 0x40 of the staged engine/DOA4CharacterEditor.exe, the same in every PE file the
    # Microsoft linker writes (the "This program cannot be run in DOS mode." stub and its padding)
    "7764e7022dcac1b5779d1f96fc05af5c1fee394aaff8a3a7e9a881e1a1b163a3": "MS-DOS stub (linker standard)",
}
CRC32_NAME = "CRC-32 table (poly 0xEDB88320)"


def crc32_tables():
    """The CRC-32 lookup table of polynomial 0xEDB88320 (256 u32 entries, as zlib builds it), little- and
    big-endian: 1 KiB each (OP-SDD20)."""
    t = []
    for n in range(256):
        c = n
        for _ in range(8):
            c = (c >> 1) ^ 0xEDB88320 if c & 1 else c >> 1
        t.append(c)
    return [b"".join(x.to_bytes(4, order) for x in t) for order in ("little", "big")]


ZLIB_TREES_NAME = "zlib static Huffman trees (RFC 1951)"
ZLIB_CODES_NAME = "zlib _dist_code / _length_code (RFC 1951)"
KANA_NAME = "half-width to full-width katakana (Unicode NFKC U+FF61-U+FF9F)"
_EXTRA_LBITS = (0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0)
_EXTRA_DBITS = (0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13)


def _bi_reverse(code, n):
    return int(format(code, f"0{n}b")[::-1], 2)


def zlib_static_trees():
    """(static_ltree, static_dtree) as lists of (code, len), the way zlib's tr_static_init() (trees.c) builds them
    (OP-SDD21): literal/length lengths 8 for 0-143, 9 for 144-255, 7 for 256-279, 8 for 280-287, each code the
    canonical Huffman code (gen_codes) bit-reversed over its length; distance codes bi_reverse(n, 5), length 5."""
    lens = [8] * 144 + [9] * 112 + [7] * 24 + [8] * 8
    bl_count = [0] * 16
    for n in lens:
        bl_count[n] += 1
    next_code, code = [0] * 16, 0
    for bits in range(1, 16):
        code = (code + bl_count[bits - 1]) << 1
        next_code[bits] = code
    ltree = []
    for n in lens:
        ltree.append((_bi_reverse(next_code[n], n), n))
        next_code[n] += 1
    return ltree, [(_bi_reverse(n, 5), 5) for n in range(30)]


def zlib_code_tables():
    """(_dist_code, _length_code), 512 and 256 bytes, the way zlib's tr_static_init() builds them (OP-SDD21)."""
    length_code = bytearray(256)
    length = 0
    for code in range(28):
        for _ in range(1 << _EXTRA_LBITS[code]):
            length_code[length] = code
            length += 1
    length_code[length - 1] = 28  # length 258 has code 28 (285), overwriting the last slot of code 27
    dist_code = bytearray(512)
    dist = 0
    for code in range(16):
        for _ in range(1 << _EXTRA_DBITS[code]):
            dist_code[dist] = code
            dist += 1
    dist >>= 7
    for code in range(16, 30):
        for _ in range(1 << (_EXTRA_DBITS[code] - 7)):
            dist_code[256 + dist] = code
            dist += 1
    return bytes(dist_code), bytes(length_code)


def kana_table():
    """The 63 code points NFKC gives U+FF61..U+FF9F (half-width katakana and its punctuation), each exactly one
    character (checked here, at load; OP-SDD21)."""
    out = []
    for c in range(0xFF61, 0xFFA0):
        s = unicodedata.normalize("NFKC", chr(c))
        if len(s) != 1:
            raise RuntimeError(f"NFKC of U+{c:04X} is {len(s)} characters, not 1: the katakana table is not defined")
        out.append(ord(s))
    return out


def computed_tables():
    """[(name, bytes)] of every computed public table form whose 64-byte windows are accepted (OP-SDD20, OP-SDD21):
    the u32 and u16 tables in both byte orders, the u8 tables as they are."""
    ltree, dtree = zlib_static_trees()
    dist_code, length_code = zlib_code_tables()
    kana = kana_table()
    out = [(CRC32_NAME, t) for t in crc32_tables()]
    for order in ("little", "big"):
        for tree in (ltree, dtree):
            out.append((ZLIB_TREES_NAME, b"".join(c.to_bytes(2, order) + n.to_bytes(2, order) for c, n in tree)))
    out += [(ZLIB_CODES_NAME, dist_code), (ZLIB_CODES_NAME, length_code)]
    out += [(KANA_NAME, b"".join(v.to_bytes(2, order) for v in kana)) for order in ("little", "big")]
    return out


def computed_windows():
    """SHA-256 digest -> name of every 64-byte window at any offset inside a computed public table (OP-SDD20,
    OP-SDD21): computed here at load, never stored."""
    out = {}
    for name, table in computed_tables():
        for i in range(len(table) - CHUNK + 1):
            out[hashlib.sha256(table[i:i + CHUNK]).digest()] = name
    return out


_ACCEPTED = {bytes.fromhex(k): v for k, v in ACCEPTED_WINDOWS.items()}
_ACCEPTED.update(computed_windows())
ACCEPTED_NAMES = tuple(sorted(set(ACCEPTED_WINDOWS.values()) | {CRC32_NAME, ZLIB_TREES_NAME, ZLIB_CODES_NAME,
                                                                 KANA_NAME}))
# OP-SDD18 (b): the pinned third-party list (tools/doa2u_third_party.py proposes it); --third-party is for tests only
THIRD_PARTY = os.path.join(os.path.dirname(os.path.abspath(__file__)), "doa2u_third_party.json")
PIN_NOTE = ("a third-party pin skips a file, or a container member pinned as <file>!<member>, by its size and "
            "SHA-256; it does not prove the file came from upstream (that check is the user's, before publication)")
CONTAINER_NOTE = ("zip members, gzip content and .NET single-file bundle entries are inflated and checked as files, "
                  "named <container>!<member> and listed under members with their own size and sha256; a member "
                  "takes its tree file's class (allow-listed or pinned: reported there when it holds a hit) unless a "
                  "member pin <file>!<member> matches it (third-party with the pin's source; the allow-list still "
                  "wins); a container that cannot be read refuses (container_error)")


class UsageError(Exception):
    pass


def load_pins(path):
    """{path: entry} of the third-party list at path (a JSON object whose "files" is a list of
    {"path", "size", "sha256", "source"}); a missing or malformed list is a usage error."""
    try:
        with open(path, encoding="utf-8") as f:
            files = json.load(f)["files"]
        pins = {}
        for e in files:
            entry = {"path": e["path"], "size": int(e["size"]), "sha256": e["sha256"], "source": e["source"]}
            if not all(isinstance(entry[k], str) and entry[k] for k in ("path", "sha256", "source")):
                raise ValueError(f"an empty or non-text field in {e}")
            if entry["path"] in pins:
                raise ValueError(f"{entry['path']} is listed twice")
            pins[entry["path"]] = entry
    except (OSError, ValueError, KeyError, TypeError) as e:
        raise UsageError(f"{path}: not a readable third-party list ({e})")
    return pins


# ---- containers (OP-SDD39, final review B I1) ----------------------------------------------------------------------
CONTAINER_DEPTH = 4  # a container nested inside this many others fails closed
# the .NET single-file bundle signature: the 32 bytes the .NET host's bundler places after the 8-byte header offset in
# an apphost (the SHA-256 of ".net core bundle"); a header offset of 0 is an apphost that was not bundled
NET_BUNDLE_SIG = bytes([0x8b, 0x12, 0x02, 0xb9, 0x6a, 0x61, 0x20, 0x38, 0x72, 0x7b, 0x93, 0x02, 0x14, 0xd7, 0xa0, 0x32,
                        0x13, 0xf5, 0xb9, 0xe6, 0xef, 0xae, 0x33, 0x18, 0xee, 0x3b, 0x2d, 0xce, 0x24, 0xb3, 0x6a, 0xae])
NET_BUNDLE_VERSIONS = (1, 2, 6)  # the manifest formats read (6: per-entry compressed size)
ZIP_MAGICS = (b"PK\x03\x04", b"PK\x05\x06")
GZIP_MAGIC = b"\x1f\x8b"


class ContainerError(Exception):
    pass


def container_kind(name, data):
    """'zip', 'gzip', '.NET bundle' or None for data (name: its path, or <container>!<member>)."""
    low = name.lower()
    if data[:4] in ZIP_MAGICS or low.endswith(".zip"):
        return "zip"
    if data[:2] == GZIP_MAGIC or low.endswith(".gz"):
        return "gzip"
    if data[:2] == b"MZ":
        p = data.find(NET_BUNDLE_SIG)
        if p >= 8 and struct.unpack_from("<q", data, p - 8)[0] != 0:
            return ".NET bundle"
    return None


def zip_members(data):
    """(name, bytes) of every member of a zip but a folder entry; ContainerError when it cannot be read."""
    try:
        zf = zipfile.ZipFile(io.BytesIO(data))
        infos = zf.infolist()
    except Exception as e:  # any failure of the reader fails closed
        raise ContainerError(f"not a readable zip ({e!r})")
    for info in infos:
        if info.filename.endswith("/") and info.file_size == 0:
            continue
        try:
            b = zf.read(info)
        except Exception as e:
            raise ContainerError(f"member {info.filename!r} cannot be read ({e!r})")
        yield info.filename, b


def gzip_members(name, data):
    """The one member of a gzip file (every gzip member concatenated), named after the file less .gz."""
    try:
        b = gzip.decompress(data)
    except Exception as e:
        raise ContainerError(f"not a readable gzip stream ({e!r})")
    base = name.rsplit("!", 1)[-1].rsplit("/", 1)[-1]
    yield (base[:-3] if base.lower().endswith(".gz") and len(base) > 3 else base + ".content"), b


def net_bundle_members(data):
    """(name, bytes) of every entry of a .NET single-file bundle: the manifest at the header offset (major, minor,
    count, bundle id; from format 2 the deps.json and runtimeconfig.json locations and flags, 40 bytes; per entry
    offset, size, from format 6 the compressed size (0 = stored), type, name), each entry raw deflate when compressed.
    ContainerError on any read past the end, a format not in NET_BUNDLE_VERSIONS, or an entry that does not inflate to
    its size."""
    n = len(data)
    pos = [struct.unpack_from("<q", data, data.find(NET_BUNDLE_SIG) - 8)[0]]

    def take(fmt):
        k = struct.calcsize(fmt)
        if pos[0] < 0 or pos[0] + k > n:
            raise ContainerError(f"the manifest runs past the end of the file (offset {pos[0]}, file {n} bytes)")
        v = struct.unpack_from(fmt, data, pos[0])
        pos[0] += k
        return v

    def text():
        length, shift = 0, 0
        while True:
            (b,) = take("<B")
            length |= (b & 0x7F) << shift
            if not b & 0x80:
                break
            shift += 7
            if shift > 28:
                raise ContainerError("a malformed string length in the manifest")
        if pos[0] + length > n:
            raise ContainerError("the manifest runs past the end of the file (a name)")
        try:
            s = data[pos[0]:pos[0] + length].decode("utf-8")
        except UnicodeDecodeError:
            raise ContainerError("a manifest name that is not UTF-8")
        pos[0] += length
        return s

    major, minor, count = take("<IIi")
    if major not in NET_BUNDLE_VERSIONS:
        raise ContainerError(f"bundle format {major}.{minor} is not one this check reads {NET_BUNDLE_VERSIONS}")
    if not 0 <= count <= 1 << 16:
        raise ContainerError(f"a manifest of {count} entries")
    text()  # the bundle id
    if major >= 2:
        take("<qqqqq")
    entries = []
    for _ in range(count):
        off, size = take("<qq")
        csize = take("<q")[0] if major >= 6 else 0
        take("<B")  # the entry type
        name = text()
        if off < 0 or size < 0 or csize < 0 or off + (csize or size) > n:
            raise ContainerError(f"entry {name!r} lies outside the file")
        entries.append((name, off, size, csize))
    for name, off, size, csize in entries:
        raw = data[off:off + (csize or size)]
        if csize:
            d = zlib.decompressobj(-15)
            try:
                b = d.decompress(raw) + d.flush()
            except zlib.error as e:
                raise ContainerError(f"entry {name!r} does not inflate ({e})")
            if not d.eof or len(b) != size:
                raise ContainerError(f"entry {name!r} inflates to {len(b)} bytes, not {size}")
        else:
            b = raw
        yield name.replace(chr(92), "/"), b


def units(name, data, depth=0):
    """(name, bytes, None, kind) for data itself (kind: container_kind, or None), then the same for each member of a
    container, recursively, named name!member; a container that cannot be read gives (name, None, reason, kind) after
    the members read before the failure."""
    kind = container_kind(name, data)
    yield name, data, None, kind
    if kind is None:
        return
    if depth >= CONTAINER_DEPTH:
        yield name, None, f"{kind}: nested inside {CONTAINER_DEPTH} containers (not opened)", kind
        return
    it = (zip_members(data) if kind == "zip" else gzip_members(name, data) if kind == "gzip"
          else net_bundle_members(data))
    while True:
        try:
            member, b = next(it)
        except StopIteration:
            return
        except ContainerError as e:
            yield name, None, f"{kind}: {e}", kind
            return
        yield from units(f"{name}!{member}", b, depth + 1)


def may_be_container(rel, head):
    """A cheap test on a file's first bytes and name: False only when container_kind is None for it."""
    return head[:2] in (b"PK", GZIP_MAGIC, b"MZ") or rel.lower().endswith((".zip", ".gz"))


LOW_INFO_MAJORITY = 48  # OP-SDD17: a 64-byte chunk whose most frequent byte fills this many bytes is skipped
LOW_INFO_RUNS = 3       # OP-SDD18: a 64-byte chunk of at most this many runs of equal bytes is skipped
PROGRESSION_WIDTHS = (1, 2, 4)  # OP-SDD18: word widths of the constant-step rule
# The pre-checks below count zero bytes of z = (a ^ (a >> 8)).to_bytes(64, "big"), a = the chunk as a big-endian
# integer: z[0] = c[0] and z[i] = c[i] ^ c[i-1] for i = 1..63, so the count is the number of equal neighbour pairs, plus
# 1 when c[0] == 0; a count of at least N is therefore necessary for N equal pairs.
# "majority": >= LOW_INFO_MAJORITY equal bytes leave at most 64 - LOW_INFO_MAJORITY others, each breaking at most 2 of
# the 63 neighbour pairs, so at least this many neighbour pairs are equal: a cheap necessary condition before the count
_EQUAL_PAIRS_MIN = 63 - 2 * (CHUNK - LOW_INFO_MAJORITY)
# "runs": at most LOW_INFO_RUNS runs have at most LOW_INFO_RUNS - 1 unequal neighbour pairs, so at least this many
# equal ones
_RUN_PAIRS_MIN = 63 - (LOW_INFO_RUNS - 1)
# "progression" pre-check, _maybe_progression(): for one class r in 0..3, the bytes c[r::4] less their first and last
# (positions r+4 .. r+56) step by one constant mod 256. Proof that it is necessary for _progression(): let the n words
# of width w (1, 2 or 4) start at phase p (0 <= p <= w-1), x_k = x_0 + k*d mod 2^(8w). The low byte of word k (offset
# o = 0 little-endian, w-1 big-endian) is x_k mod 256 = x_0 + k*d mod 256, at position q_k = q_0 + k*w, q_0 = p + o.
# Take r = q_0 mod 4. Since w divides 4, every position of class r between q_0 and q_{n-1} is some q_k, and those step
# by (4/w)*d mod 256. Lower end: q_0 <= 2w - 2 <= 6, so q_0 is r or r + 4, and r + 4 >= q_0. Upper end: at most w-1
# free bytes follow the words, so p + n*w >= 65 - w and q_{n-1} >= p + (n-1)*w >= 65 - 2w >= 57; r + 56 is the one
# value of class r in 56..59, and q_{n-1} (of class r, >= 57 > 55) is at least it. So c[r::4][1:-1] lies inside the
# low bytes and steps by a constant. Checked equal to the full rule on 200,000 random chunks and every row's chunk
# (np_runs/d2u2op/t6/probe_f2.py).


def _step_table(d):
    return bytes((i + d) & 255 for i in range(256))


_ADD = [_step_table(d) for d in range(256)]  # _ADD[d]: bytes.translate table adding d mod 256 to every byte


def _u8_constant_step(s):
    """True when the bytes s (2 or more) step by one constant mod 256."""
    return s[1:] == s[:-1].translate(_ADD[(s[1] - s[0]) & 255])


def _maybe_progression(c):
    """A cheap necessary condition for _progression(c) (proof in the comment above _step_table)."""
    return (_u8_constant_step(c[0::4][1:-1]) or _u8_constant_step(c[1::4][1:-1])
            or _u8_constant_step(c[2::4][1:-1]) or _u8_constant_step(c[3::4][1:-1]))


def _progression(c):
    """The full "progression" rule (OP-SDD18): for some width w in PROGRESSION_WIDTHS, byte order and phase p in
    0..w-1, the whole words read from c[p:] (at least 3) step by one constant mod 2^(8w). Step 0 is allowed."""
    for w in PROGRESSION_WIDTHS:
        mod = 1 << (8 * w)
        for order in (("little",) if w == 1 else ("little", "big")):
            for p in range(w):
                n = (len(c) - p) // w
                if n < 3:
                    continue
                words = [int.from_bytes(c[p + k * w:p + k * w + w], order) for k in range(n)]
                d = (words[1] - words[0]) % mod
                if all((words[k + 1] - words[k]) % mod == d for k in range(1, n - 1)):
                    return True
    return False


def _runs(c):
    """The full "runs" rule (OP-SDD18): c is at most LOW_INFO_RUNS runs of equal bytes."""
    return sum(1 for i in range(1, len(c)) if c[i] != c[i - 1]) <= LOW_INFO_RUNS - 1


def low_info(c):
    """Why a 64-byte chunk is low-information, or None (OP-SDD13, OP-SDD17, OP-SDD18). The reasons, tested in this
    fixed order and the first that holds returned:
    1. "period": it repeats with a period of 1, 2, 4 or 8 bytes (period 8 covers 1, 2 and 4, which divide it);
    2. "majority": its most frequent byte value fills at least LOW_INFO_MAJORITY bytes (then at most 16 bytes differ
       from the fill, under the 127-byte copy the check is built to find);
    3. "progression": a constant-step sequence of 1-, 2- or 4-byte words, little- or big-endian, at any phase, step 0
       allowed (counting ramps and index tables; a step-0 chunk is already "period");
    4. "runs": at most LOW_INFO_RUNS runs of equal bytes (for example 32 x FF then 32 x 00).
    Each of 2-4 runs a cheap necessary pre-check first (proofs above). The one rule for the game index, the packaged
    candidates and the confirm pass."""
    if c == c[:8] * 8:
        return "period"
    a = int.from_bytes(c, "big")
    zeros = (a ^ (a >> 8)).to_bytes(CHUNK, "big").count(0)
    if zeros >= _EQUAL_PAIRS_MIN:
        if max(c.count(v) for v in set(c)) >= LOW_INFO_MAJORITY:
            return "majority"
    if _maybe_progression(c) and _progression(c):
        return "progression"
    if zeros >= _RUN_PAIRS_MIN and _runs(c):
        return "runs"
    return None


def chunk_hash(c, prime=PRIME):
    return int.from_bytes(c, "big") % prime


def probe_bits(h, mask, probes):
    step = (h >> 29) | 1
    return [(h + i * step) & mask for i in range(probes)]


def slide(data, bits, mask, probes, prime, on_hit):
    """Call on_hit(pos, h) for every 64-byte window of data whose probes are all set in bits, with
    h = int.from_bytes(data[pos:pos + 64], "big") % prime, rolled: h' = h * 256 - out * 256^64 + in (mod prime)."""
    if len(data) < CHUNK:
        return
    w = pow(256, CHUNK, prime)

    def rest(h):  # probes 2.. of probe_bits, the bits the game index set (the first is h & mask, tested inline)
        for j in probe_bits(h, mask, probes)[1:]:
            if not bits[j >> 3] >> (j & 7) & 1:
                return False
        return True

    h = int.from_bytes(data[:CHUNK], "big") % prime
    j = h & mask
    if bits[j >> 3] >> (j & 7) & 1 and rest(h):
        on_hit(0, h)
    for pos, (o, i) in enumerate(zip(data, memoryview(data)[CHUNK:]), 1):
        h = (h * 256 - o * w + i) % prime
        j = h & mask
        if bits[j >> 3] >> (j & 7) & 1 and (probes == 1 or rest(h)):
            on_hit(pos, h)


def game_chunks(path):
    """(offset, chunk) of every aligned 64-byte chunk, then the last 64 bytes when the size is not a multiple of 64;
    also feeds a SHA-256 of the whole file. Returns (generator, hasher); the hash is complete once the generator ends."""
    sha = hashlib.sha256()

    def gen():
        with open(path, "rb") as f:
            base = 0
            tail = b""
            while True:
                block = f.read(BLOCK)
                if not block:
                    break
                sha.update(block)
                n = len(block) - len(block) % CHUNK
                for off in range(0, n, CHUNK):
                    yield base + off, block[off:off + CHUNK]
                tail = block[-CHUNK:] if len(block) >= CHUNK else (tail + block)[-CHUNK:]
                base += len(block)
            if base % CHUNK and base > CHUNK:
                yield base - CHUNK, tail

    return gen(), sha


def peak_mb():
    if os.name != "nt":
        return "n/a"

    class PMC(ctypes.Structure):
        _fields_ = [("cb", ctypes.c_ulong), ("PageFaultCount", ctypes.c_ulong)] + [
            (n, ctypes.c_size_t) for n in ("PeakWorkingSetSize", "WorkingSetSize", "QuotaPeakPagedPoolUsage",
                                           "QuotaPagedPoolUsage", "QuotaPeakNonPagedPoolUsage",
                                           "QuotaNonPagedPoolUsage", "PagefileUsage", "PeakPagefileUsage")]

    try:
        k32 = ctypes.WinDLL("kernel32")
        k32.GetCurrentProcess.restype = ctypes.c_void_p
        k32.K32GetProcessMemoryInfo.argtypes = [ctypes.c_void_p, ctypes.POINTER(PMC), ctypes.c_ulong]
        pmc = PMC()
        pmc.cb = ctypes.sizeof(PMC)
        if not k32.K32GetProcessMemoryInfo(k32.GetCurrentProcess(), ctypes.byref(pmc), pmc.cb):
            return "n/a"
        return f"{pmc.PeakWorkingSetSize / (1 << 20):.0f}"
    except (OSError, AttributeError):
        return "n/a"


def is_link(path):
    return os.path.islink(path) or (hasattr(os.path, "isjunction") and os.path.isjunction(path))


def walk(top, links):
    """Sorted '/' relative paths of the files under top. A link found is appended to links (None: a link is an error)."""
    found = []
    stack = [""]
    while stack:
        rel = stack.pop()
        with os.scandir(os.path.join(top, rel) if rel else top) as it:
            entries = sorted(it, key=lambda e: e.name)
        for e in entries:
            r = f"{rel}/{e.name}" if rel else e.name
            if e.is_symlink() or (hasattr(e, "is_junction") and e.is_junction()):
                if links is None:
                    raise UsageError(f"{os.path.join(top, r)}: a link in the tree (never followed, never staged)")
                links.append(os.path.normpath(os.path.join(top, r)))
            elif e.is_dir(follow_symlinks=False):
                stack.append(r)
            elif e.is_file(follow_symlinks=False):
                found.append(r)
    return sorted(found, key=lambda r: r.encode("utf-8"))


def game_files(paths, links):
    out = []
    for p in paths:
        if is_link(p):
            raise UsageError(f"{p}: a link given as game input is never followed")
        if os.path.isfile(p):
            out.append(os.path.normpath(p))
        elif os.path.isdir(p):
            out += [os.path.normpath(os.path.join(p, *r.split("/"))) for r in walk(p, links)]
        else:
            raise UsageError(f"{p}: no such game file or folder")
    if not out:
        raise UsageError("no game file given (--game)")
    if len(set(os.path.normcase(p) for p in out)) != len(out):
        raise UsageError("a game file is given twice")
    return out


def afs_table(path):
    """[(index, size)] of a game *.afs, or [] when it is not an AFS (the magic is checked)."""
    afs.read_table(path)  # an unreadable file fails here, as in the importer
    with open(path, "rb") as f:
        head = f.read(8)
        if len(head) < 8 or head[:4] != b"AFS\0":
            return []
        count = min(struct.unpack_from("<I", head, 4)[0], afs.TABLE_CAP)
        table = f.read(8 * count)
    return [(i, struct.unpack_from("<II", table, 8 * i)[1]) for i in range(len(table) // 8)]


class Check:
    def __init__(self, tree, games, bits_log2, prime, pins=None, pins_path=None):
        self.t0 = time.perf_counter()
        self.pins = pins or {}
        self.pins_path = pins_path
        self.tree = os.path.normpath(tree)
        self.prime = prime
        self.mask = (1 << bits_log2) - 1
        self.bits_log2 = bits_log2
        self.bits = bytearray(max(1, 1 << max(0, bits_log2 - 3)))
        self.links = []
        if is_link(tree) or not os.path.isdir(tree):
            raise UsageError(f"{tree}: not a folder (or a link)")
        self.rels = walk(tree, None)
        self.games = game_files(games, self.links)
        self.stats = {"filter_bits_log2": bits_log2, "probes": PROBES, "prime": prime, "low_info_majority":
                      LOW_INFO_MAJORITY, "game_files": len(self.games), "game_bytes": 0, "game_chunks_indexed": 0,
                      "game_low_info_period": 0, "game_low_info_majority": 0, "game_low_info_progression": 0,
                      "game_low_info_runs": 0, "packaged_files": len(self.rels), "packaged_bytes": 0,
                      "packaged_positions": 0, "candidates": 0, "packaged_low_info_period": 0,
                      "packaged_low_info_majority": 0, "packaged_low_info_progression": 0,
                      "packaged_low_info_runs": 0, "confirmed_windows": 0,
                      "accepted_windows": {name: 0 for name in ACCEPTED_NAMES},
                      "third_party_pins": len(self.pins), "containers": 0, "container_members": 0,
                      "container_member_bytes": 0, "container_errors": 0}

    def say(self, what):
        print(f"{what}  {time.perf_counter() - self.t0:.1f}s  peak {peak_mb()} MB", flush=True)

    def run(self):
        st = self.stats
        # the tree's sizes now (the listed size and SHA-256 come later, from the one read that is also slid)
        stat_sizes = [os.path.getsize(os.path.join(self.tree, *rel.split("/"))) for rel in self.rels]
        sizes = {s for s in stat_sizes if s}
        st["packaged_positions"] = sum(max(0, s - CHUNK + 1) for s in stat_sizes)
        # containers (OP-SDD39): their members' sizes join `sizes` before pass 1, so an AFS entry a member copies is
        # hashed; pass 2 refuses a member size not seen here (the file changed between the two reads)
        for fi, rel in enumerate(self.rels):
            path = os.path.join(self.tree, *rel.split("/"))
            with open(path, "rb") as f:
                head = f.read(4)
                if not may_be_container(rel, head):
                    continue
                data = head + f.read()
            for name, b, _err, _kind in units(rel, data):
                if b is not None and name != rel:
                    if b:
                        sizes.add(len(b))
                    st["packaged_positions"] += max(0, len(b) - CHUNK + 1)
            data = None
        game_digests = {}  # sha256 hex -> [game file names and AFS entries "<file>#<index>"] of a packaged size

        # pass 1: index the game side, hash whole game files and the AFS entries of a packaged size
        self.game_report = []
        bits, mask, prime = self.bits, self.mask, self.prime
        for gi, g in enumerate(self.games):
            gen, sha = game_chunks(g)
            for _off, c in gen:
                why = low_info(c)
                if why:
                    st["game_low_info_" + why] += 1
                    continue
                for j in probe_bits(chunk_hash(c, prime), mask, PROBES):
                    bits[j >> 3] |= 1 << (j & 7)
                st["game_chunks_indexed"] += 1
            size = os.path.getsize(g)
            st["game_bytes"] += size
            game_digests.setdefault(sha.hexdigest(), []).append(g)
            self.game_report.append({"path": g, "size": size, "sha256": sha.hexdigest()})
            if g.lower().endswith(".afs"):
                for idx, esize in afs_table(g):
                    if esize in sizes:
                        try:
                            digest = hashlib.sha256(afs.read_entry(g, idx)).hexdigest()
                            game_digests.setdefault(digest, []).append(f"{g}#{idx}")
                        except afs.ImportRefused as e:
                            print(f"note: {e} (entry not compared)", flush=True)
            self.say(f"game {gi + 1}/{len(self.games)} indexed {g} {size} bytes")
        n = st["game_chunks_indexed"]
        m = mask + 1
        rate = (1 - math.exp(-PROBES * n / m)) ** PROBES if n else 0.0
        st["expected_false_candidates"] = round(rate * st["packaged_positions"], 1)
        self.say(f"filter: {n} chunks in 2^{self.bits_log2} bits, {PROBES} probes: expected false candidates "
                 f"{st['expected_false_candidates']} over {st['packaged_positions']} positions")

        # pass 2: read each packaged file once; that one read gives its listed size and SHA-256 and is what is slid,
        # with every member of a container it is (OP-SDD39): each slid unit is an item (name, tree file index)
        cand = {}  # h -> [(item index, pos, sha256 digest)]
        self.files = []    # the tree's files: the listing release_stage.py compares
        self.members = []  # container members, as <container>!<member>
        self.items = []    # (name, tree file index, size, sha256) of every unit slid: a tree file, then its members
        self.container_errors = []  # (tree file index, container name, reason)
        self.whole = {}  # item index -> [game names]
        for fi, rel in enumerate(self.rels):
            with open(os.path.join(self.tree, *rel.split("/")), "rb") as f:
                data = f.read()
            if len(data) != stat_sizes[fi]:
                raise UsageError(f"{rel}: changed size during the check ({stat_sizes[fi]} then {len(data)} bytes)")
            for name, unit, err, kind in units(rel, data):
                if err is not None:
                    st["container_errors"] += 1
                    self.container_errors.append((fi, name, err))
                    continue
                if kind is not None:
                    st["containers"] += 1
                digest = hashlib.sha256(unit).hexdigest()
                if name == rel:
                    self.files.append({"path": rel, "size": len(unit), "sha256": digest})
                    st["packaged_bytes"] += len(unit)
                else:
                    if unit and len(unit) not in sizes:
                        raise UsageError(f"{rel}: changed during the check (member {name}, {len(unit)} bytes)")
                    self.members.append({"path": name, "size": len(unit), "sha256": digest})
                    st["container_members"] += 1
                    st["container_member_bytes"] += len(unit)
                ii = len(self.items)
                self.items.append((name, fi, len(unit), digest))
                if unit and digest in game_digests:  # an empty file holds no bytes and is not compared
                    self.whole[ii] = list(game_digests[digest])
                if len(unit) < CHUNK:
                    continue

                def on_hit(pos, h, data=unit, ii=ii):
                    st["candidates"] += 1
                    w = data[pos:pos + CHUNK]
                    why = low_info(w)
                    if why:
                        st["packaged_low_info_" + why] += 1
                        return
                    cand.setdefault(h, []).append((ii, pos, hashlib.sha256(w).digest()))

                slide(unit, bits, mask, PROBES, prime, on_hit)
            self.say(f"packaged {fi + 1}/{len(self.rels)} slid {rel} {len(data)} bytes, candidates {st['candidates']}")
        self.bits = bits = None  # 1 GiB back before the confirm pass

        # pass 3: confirm each candidate against the game side, by hash then SHA-256
        self.matches = {}  # (file index, pos) -> [count, [(game index, offset)]]
        accepted = set()  # (file index, pos, name) of confirmed accepted windows, each counted once
        if cand:
            for gi, g in enumerate(self.games):
                gen, _sha = game_chunks(g)
                for off, c in gen:
                    h = chunk_hash(c, prime)
                    if h in cand and not low_info(c):
                        d = hashlib.sha256(c).digest()
                        for fi, pos, dg in cand[h]:
                            if dg == d:
                                if d in _ACCEPTED:  # an accepted window (OP-SDD18 (c)) is not a hit
                                    accepted.add((fi, pos, _ACCEPTED[d]))
                                    continue
                                rec = self.matches.setdefault((fi, pos), [0, []])
                                rec[0] += 1
                                if len(rec[1]) < MATCHES_KEPT:
                                    rec[1].append((gi, off))
                self.say(f"confirm {gi + 1}/{len(self.games)} {g}, confirmed windows {len(self.matches)}")
        st["confirmed_windows"] = len(self.matches)
        for _fi, _pos, name in accepted:
            st["accepted_windows"][name] += 1
        return self.report()

    def report(self):
        per_file = {}  # item index -> [(pos, places)]
        for (fi, pos), (_count, places) in sorted(self.matches.items()):
            per_file.setdefault(fi, []).append((pos, places))
        refused, allowed, third = [], [], []
        mismatched = []
        klass = []  # per tree file: ("allow", None), ("pin", its pin) or (None, None); a member takes its file's
        for e in self.files:
            pin = self.pins.get(e["path"])
            if pin is not None and (pin["size"], pin["sha256"]) != (e["size"], e["sha256"]):
                mismatched.append(e["path"])
                pin = None
            klass.append(("allow", None) if e["path"] in ALLOW_LIST else ("pin", pin) if pin is not None else (None, None))
        for fi, (name, tree_index, size, digest) in enumerate(self.items):
            runs = []
            covered = 0
            last_end = -1
            for pos, places in per_file.get(fi, []):
                # bytes matched: the union of the confirmed windows
                covered += CHUNK - max(0, min(CHUNK, last_end - pos))
                last_end = max(last_end, pos + CHUNK)
                cur = runs[-1] if runs else None
                cont = None
                if cur is not None and pos <= cur["offset"] + cur["length"]:
                    for gi, off in places:
                        if gi == cur["_g"] and off - cur["game_offset"] == pos - cur["offset"]:
                            cont = True
                            break
                if cont:
                    cur["length"] = pos + CHUNK - cur["offset"]
                else:
                    gi, off = places[0]
                    runs.append({"offset": pos, "length": CHUNK, "game": self.games[gi], "game_offset": off, "_g": gi})
            for r in runs:
                del r["_g"]
            whole = self.whole.get(fi, [])
            entry = {"path": name, "whole_file": whole, "run_count": len(runs), "matched_bytes": covered,
                     "runs": runs}
            how, pin = klass[tree_index]
            listed = name == self.files[tree_index]["path"]  # a tree file is always listed; a member when it holds a hit
            mpin = None if listed else self.pins.get(name)
            if mpin is not None:  # OP-SDD41: a member pin, by the member's own (inflated) size and SHA-256
                if (mpin["size"], mpin["sha256"]) != (size, digest):
                    mismatched.append(name)  # the member keeps its tree file's class
                elif how != "allow":  # the allow-list wins over a member pin
                    how, pin, listed = "pin", mpin, True  # whatever its tree file's class; listed as a pinned file is
            if how == "allow":
                if listed or whole or runs:
                    entry["runs"] = runs[:RUN_CAP]
                    allowed.append(entry)
            elif how == "pin":
                if listed or whole or runs:
                    entry["runs"] = runs[:RUN_CAP]
                    third.append({"path": name, "source": pin["source"], **{k: v for k, v in entry.items()
                                                                             if k != "path"}})
            elif whole or runs:
                refused.append(entry)  # a refused file lists every run (OP-SDD18 (d))
        for _fi, name, err in self.container_errors:  # fails closed whatever the file's class (OP-SDD39)
            refused.append({"path": name, "container_error": err, "whole_file": [], "run_count": 0,
                            "matched_bytes": 0, "runs": []})
        self.stats["seconds"] = round(time.perf_counter() - self.t0, 1)
        self.stats["peak_working_set_mb"] = peak_mb()
        notes = [("run_count and matched_bytes are lower bounds: each confirmed window keeps its first "
                  f"{MATCHES_KEPT} game places, so a run can split where its continuation was not kept"),
                 ("packaged_low_info_<reason> count filter candidates dropped as low-information, not the tree's "
                  "low-information windows (a window the filter never raised is not counted)"),
                 PIN_NOTE, CONTAINER_NOTE] + [f"pin mismatch: {p}" for p in dict.fromkeys(mismatched)]
        # R2-3, OP-SDD41: a pin naming neither a tree file nor a member present is unused
        present = {e["path"] for e in self.files} | {e["path"] for e in self.members}
        notes += [f"pin unused: {p}" for p in sorted(self.pins) if p not in present]
        return {"verdict": "refused" if refused else "pass", "notes": notes, "tree": self.tree, "files": self.files,
                "members": self.members, "refused": refused, "allow_listed": allowed, "third_party": third,
                "third_party_list": self.pins_path, "game": self.game_report,
                "game_links_skipped": self.links, "stats": self.stats}


def main(argv=None):
    ap = argparse.ArgumentParser(description="Proves no file of a doa2u/ tree equals or contains game bytes.")
    ap.add_argument("--tree", required=True, help="the doa2u folder (tools/doa2u_stage.py's output)")
    ap.add_argument("--game", action="append", default=[], help="a game file or folder (read-only); repeat")
    ap.add_argument("--out", required=True, help="the JSON report (must not exist)")
    ap.add_argument("--filter-bits-log2", type=int, default=FILTER_BITS_LOG2, help="tests only")
    ap.add_argument("--prime", type=int, default=PRIME, help="tests only")
    ap.add_argument("--third-party", default=THIRD_PARTY, help="the pinned third-party list (tests only)")
    a = ap.parse_args(argv)
    try:
        if os.path.exists(a.out):
            raise UsageError(f"{a.out}: the report already exists (a fresh path each run)")
        if not os.path.isdir(os.path.dirname(os.path.abspath(a.out))):
            raise UsageError(f"{a.out}: the report's folder does not exist")
        if not 0 <= a.filter_bits_log2 <= 36 or a.prime < 2:
            raise UsageError("--filter-bits-log2 must be 0..36 and --prime at least 2")
        pins = load_pins(a.third_party)
        rep = Check(a.tree, a.game, a.filter_bits_log2, a.prime, pins, os.path.normpath(a.third_party)).run()
    except (UsageError, OSError) as e:
        print(f"game_bytes_check: error: {e}", flush=True)
        return 2
    except Exception:  # never exit 1 (the refused code) on a fault of the check itself
        traceback.print_exc(file=sys.stdout)
        print("game_bytes_check: error: the check stopped on the exception above (no report written)", flush=True)
        return 2
    tmp = a.out + ".tmp"
    try:
        with open(tmp, "w", encoding="utf-8", newline="\n") as f:
            json.dump(rep, f, indent=1, ensure_ascii=False)
            f.write("\n")
        os.replace(tmp, a.out)
    except Exception as e:  # R2-5: any failure of the write is exit 2, and the temp file is removed
        try:
            os.remove(tmp)
        except OSError:
            pass
        print(f"game_bytes_check: error: cannot write the report: {e!r}", flush=True)
        return 2
    for e in rep["allow_listed"]:
        print(f"allow-listed {e['path']}: {e['run_count']} runs, {e['matched_bytes']} bytes matched, "
              f"{len(e['whole_file'])} whole-file", flush=True)
    for e in rep["third_party"]:
        print(f"third-party {e['path']} ({e['source']}): {e['run_count']} runs, {e['matched_bytes']} bytes matched, "
              f"{len(e['whole_file'])} whole-file", flush=True)
    for n in rep["notes"]:
        if n.startswith("pin mismatch: "):
            print(n, flush=True)
    for e in rep["refused"]:
        if e.get("container_error"):
            print(f"REFUSED {e['path']}: a container this check cannot read ({e['container_error']})", flush=True)
            continue
        print(f"REFUSED {e['path']}: {e['run_count']} runs, {e['matched_bytes']} bytes matched, "
              f"whole-file {e['whole_file'][:3]}", flush=True)
    for p in rep["game_links_skipped"]:
        print(f"skipped link (not followed): {p}", flush=True)
    print(f"game_bytes_check: {rep['verdict']} ({len(rep['refused'])} refused, stats {rep['stats']})", flush=True)
    return 1 if rep["refused"] else 0


if __name__ == "__main__":
    sys.exit(main())
