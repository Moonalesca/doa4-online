"""The DOA2U and DOA4 folder checks.

DOA4 (check_doa4): default.xex whose SHA-256 is one of the editor engine's two pins (game_version.py: 'retail' =
'DOA4 original', 'rev1' = 'DOA4 Rev 1 (DOA4.1)'), and chrtwo.afs beside it.

DOA2U (check_doa2u), in this order:
1. the folder is resolved as the editor's assets.source_directory does, minus its research workspace form: `folder`
   itself, else `folder/DOA2`, whichever holds datadvd.afs; datahdd.afs and datahdd2.afs must be beside it. The xbe is
   searched as assets.source_executable does: the resolved folder, then its parent, then its grandparent, and in each
   DOA2.xbe before default.xbe;
2. SHA-256 equal to the editor's pin (doa2u_native.py XBE_SHA256): accepted, the xbe path returned as is;
3. every section digest matches (sha1(u32 size + section bytes) = the 20 bytes at section header +36): else refused
   naming the section index and name;
4. a copy with the certificate's media (cert+0x9C) and region (cert+0xA0) set to the pinned build's values is written to
   work_dir (temp file); when its SHA-256 equals the pin it is renamed to <work_dir>/DOA2.xbe and returned;
5. else the copy is removed and its header spans are compared with the span table (made from the pinned build): the
   first span that differs, in file order, is named.
Every refusal leaves work_dir as it was. A work_dir that is (or resolves to) one of the three search folders is refused
before anything else (Q10.8), so the restored copy can never replace the player's own executable. Every malformed
header is refused with a named reason (ImportRefused), never a raw struct/OS error.

XBE header layout source: the xboxdevwiki XBE page (Caustik's XBE notes); checked on the player's DOA2.xbe by media and
region at cert+0x9C/0xA0 = (0x400001FF, 7) and the certificate ending at 0x1EC (its size field).
"""
import hashlib
import os
import re
import struct

from . import DOA4_DIFFER, NO_WRITE, READ_ERROR, WRONG_DOA2U, ImportRefused, load_data
from . import afs as afs_reader

AFS_FILES = ("datadvd.afs", "datahdd.afs", "datahdd2.afs")
XBE_NAMES = ("DOA2.xbe", "default.xbe")
CERT_MEDIA = 0x9C
CERT_REGION = 0xA0

# (name, offset, size) of the XBE image header fields up to the logo size.
IMAGE_HEADER_FIELDS = [
    ("magic", 0x000, 4), ("signature", 0x004, 0x100), ("base address", 0x104, 4), ("headers size", 0x108, 4),
    ("image size", 0x10C, 4), ("image header size", 0x110, 4), ("timedate", 0x114, 4),
    ("certificate address", 0x118, 4), ("section count", 0x11C, 4), ("section headers address", 0x120, 4),
    ("init flags", 0x124, 4), ("entry point", 0x128, 4), ("TLS address", 0x12C, 4), ("PE stack commit", 0x130, 4),
    ("PE heap reserve", 0x134, 4), ("PE heap commit", 0x138, 4), ("PE base address", 0x13C, 4),
    ("PE size", 0x140, 4), ("PE checksum", 0x144, 4), ("PE timedate", 0x148, 4), ("debug path address", 0x14C, 4),
    ("debug file address", 0x150, 4), ("debug unicode file address", 0x154, 4), ("kernel thunk address", 0x158, 4),
    ("non-kernel import directory address", 0x15C, 4), ("library version count", 0x160, 4),
    ("library versions address", 0x164, 4), ("kernel library version address", 0x168, 4),
    ("XAPI library version address", 0x16C, 4), ("logo address", 0x170, 4), ("logo size", 0x174, 4),
]
# (name, offset in the certificate, size); the second group exists when the size field is above 0x1D0.
CERT_FIELDS = [
    ("size", 0x0, 4), ("timedate", 0x4, 4), ("title id", 0x8, 4), ("title name", 0xC, 0x50),
    ("alternate title ids", 0x5C, 0x40), ("media", 0x9C, 4), ("region", 0xA0, 4), ("ratings", 0xA4, 4),
    ("disc number", 0xA8, 4), ("version", 0xAC, 4), ("LAN key", 0xB0, 0x10), ("signature key", 0xC0, 0x10),
    ("alternate signature keys", 0xD0, 0x100),
    ("original certificate size", 0x1D0, 4), ("online service id", 0x1D4, 4), ("security flags", 0x1D8, 4),
    ("code encryption key", 0x1DC, 0x10),
]


def _sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def _u32(raw, off):
    return struct.unpack_from("<I", raw, off)[0]


def _find_entry_ci(directory, target_lower, *, want_dir=False, preferred=()):
    """Find an immediate child file (or directory when want_dir=True) matching target_lower ASCII case-insensitively."""
    for name in preferred:
        cand = os.path.join(directory, name)
        if os.path.isdir(cand) if want_dir else os.path.isfile(cand):
            return cand
    try:
        with os.scandir(directory) as it:
            matches = [
                entry.name for entry in it
                if entry.name.isascii() and entry.name.lower() == target_lower
                and (entry.is_dir() if want_dir else entry.is_file())
            ]
    except OSError:
        return None
    if not matches:
        return None
    matches.sort()
    return os.path.join(directory, matches[0])


# ------------------------------------------------------------------------------------------------------------- DOA4
def check_doa4(doa4_dir, pins=None):
    """dict(key, label, sha256, templates_verified, xex, afs) for a DOA4 folder, or ImportRefused."""
    if pins is None:
        pins = load_data("pins.json")["doa4_xex"]
    xex = _find_entry_ci(doa4_dir, "default.xex", preferred=("default.xex",)) or os.path.join(doa4_dir, "default.xex")
    if not os.path.isfile(xex):
        raise ImportRefused(xex, "not found (choose the DOA4 folder that holds default.xex and chrtwo.afs)",
                            code=DOA4_DIFFER)
    sha = _sha256_file(xex)
    if sha not in pins:
        raise ImportRefused(xex, "this default.xex is not a supported DOA4 version (the original DOA4 or Rev 1); "
                                 "SHA-256 " + sha, code=DOA4_DIFFER)
    afs = _find_entry_ci(doa4_dir, "chrtwo.afs", preferred=("chrtwo.afs",)) or os.path.join(doa4_dir, "chrtwo.afs")
    if not os.path.isfile(afs):
        raise ImportRefused(afs, "not found beside default.xex", code=DOA4_DIFFER)
    pin = pins[sha]
    return dict(key=pin["key"], label=pin["label"], sha256=sha, templates_verified=bool(pin["templates_verified"]),
                xex=xex, afs=afs)


# ------------------------------------------------------------------------------------------------------------ DOA2U
def resolve_doa2u_folder(folder):
    """The folder holding the three .afs files: `folder` or `folder/DOA2`, whichever holds datadvd.afs."""
    folder = os.path.abspath(folder)
    cands = [folder]
    sub = _find_entry_ci(folder, "doa2", want_dir=True, preferred=("DOA2", "doa2"))
    if sub is not None:
        cands.append(sub)
    for cand in cands:
        if _find_entry_ci(cand, AFS_FILES[0], preferred=(AFS_FILES[0],)) is not None:
            break
    else:
        raise ImportRefused(os.path.join(folder, AFS_FILES[0]),
                            "not found here or in its DOA2 subfolder (choose the DOA2U folder that holds datadvd.afs)",
                            code=WRONG_DOA2U)
    for name in AFS_FILES[1:]:
        if _find_entry_ci(cand, name, preferred=(name,)) is None:
            raise ImportRefused(os.path.join(cand, name), "not found beside datadvd.afs", code=WRONG_DOA2U)
    return cand


def find_xbe(afs_folder):
    """The folder, its parent, its grandparent; in each DOA2.xbe before default.xbe."""
    parent = os.path.dirname(afs_folder)
    for d in (afs_folder, parent, os.path.dirname(parent)):
        for name in XBE_NAMES:
            found = _find_entry_ci(d, name.lower(), preferred=(name,))
            if found is not None:
                return found
    raise ImportRefused(afs_folder, "DOA2.xbe (or default.xbe) not found in this folder, its parent or its grandparent",
                        code=WRONG_DOA2U)


def cert_offset(raw):
    """File offset of the certificate: its address minus the base address."""
    return _u32(raw, 0x118) - _u32(raw, 0x104)


def sections(raw):
    """[(index, name, header offset, raw offset, raw size, digest)] from the section headers."""
    base = _u32(raw, 0x104)
    count, table = struct.unpack_from("<II", raw, 0x11C)
    out = []
    for i in range(count):
        h = table - base + 56 * i
        _, _, _, off, size, name_addr = struct.unpack_from("<6I", raw, h)
        name = raw[name_addr - base:name_addr - base + 16].split(b"\0")[0].decode("ascii", "replace")
        out.append((i, name, h, off, size, bytes(raw[h + 36:h + 56])))
    return out


def bad_section(raw):
    """(index, name) of the first section whose digest does not match its bytes, or None."""
    for i, name, _, off, size, digest in sections(raw):
        if hashlib.sha1(struct.pack("<I", size) + bytes(raw[off:off + size])).digest() != digest:
            return i, name
    return None


def xbe_spans(raw):
    """[(name, offset, size)] covering the headers in file order with no gap: image header fields, certificate fields,
    section headers, header remainder."""
    spans = []
    ihs = _u32(raw, 0x110)
    for name, off, size in IMAGE_HEADER_FIELDS:
        if off + size <= ihs:
            spans.append(("image header " + name, off, size))
    end = max(off + size for _, off, size in spans)
    if ihs > end:
        spans.append(("image header extension", end, ihs - end))
    cert = cert_offset(raw)
    csize = _u32(raw, cert)
    end = 0
    for name, off, size in CERT_FIELDS:
        if off + size <= csize:
            spans.append(("certificate " + name, cert + off, size))
            end = off + size
    if csize > end:
        spans.append(("certificate extension", cert + end, csize - end))
    secs = sections(raw)
    for i, _, h, _, _, _ in secs:
        spans.append(("section %d" % i, h, 56))  # the name is read from the player's file at refusal time (Q10.9)
    table_end = (secs[-1][2] + 56) if secs else _u32(raw, 0x120) - _u32(raw, 0x104)
    headers = _u32(raw, 0x108)
    if headers > table_end:
        spans.append(("header remainder", table_end, headers - table_end))
    spans.sort(key=lambda s: s[1])
    out = []
    pos = 0
    for name, off, size in spans:
        if off > pos:
            out.append(("gap 0x%X" % pos, pos, off - pos))
        out.append((name, off, size))
        pos = max(pos, off + size)
    return out


def make_span_table(raw):
    """The span table of one xbe: [{name, offset, size, sha256}] in file order."""
    return [dict(name=name, offset=off, size=size, sha256=hashlib.sha256(bytes(raw[off:off + size])).hexdigest())
            for name, off, size in xbe_spans(raw)]


def first_differing_span(raw, span_table):
    for span in span_table:
        off, size = span["offset"], span["size"]
        if hashlib.sha256(bytes(raw[off:off + size])).hexdigest() != span["sha256"]:
            return span["name"]
    return None


def check_doa2u(folder, work_dir, xbe_sha256=None, span_table=None, restore=None):
    """The path of an xbe whose SHA-256 is the pin (the original, or a restored copy in work_dir), or ImportRefused."""
    if xbe_sha256 is None or restore is None:
        pin = load_data("pins.json")["doa2u_xbe"]
        xbe_sha256 = pin["sha256"] if xbe_sha256 is None else xbe_sha256
        restore = (pin["media"], pin["region"]) if restore is None else restore
    afs_folder = resolve_doa2u_folder(folder)
    for name in AFS_FILES:   # fix round 1 (Important 2): the worker subprocesses read them; fail here, by name
        path = _find_entry_ci(afs_folder, name, preferred=(name,)) or os.path.join(afs_folder, name)
        try:
            afs_reader.read_table(path)
        except OSError as e:
            raise ImportRefused(path, "could not be read (%s)" % e, code=READ_ERROR)
    xbe = find_xbe(afs_folder)
    # Q10.8 (m4): the restored copy never lands where the player's executable is searched for, nor on that file.
    parent = os.path.dirname(afs_folder)
    searched = {_norm(d) for d in (afs_folder, parent, os.path.dirname(parent))}
    if _norm(work_dir) in searched:
        raise ImportRefused(work_dir, "is a folder the DOA2U executable is searched in; choose another work folder")
    target = os.path.join(work_dir, "DOA2.xbe")
    if _norm(target) == _norm(xbe):
        raise ImportRefused(target, "is the player's own DOA2U executable; choose another work folder")
    try:   # the player's own file (an OneDrive online-only file can fail here): read-error names it (spec 5)
        if _sha256_file(xbe) == xbe_sha256:
            return xbe
        with open(xbe, "rb") as f:
            raw = bytearray(f.read())
    except OSError as e:
        raise ImportRefused(xbe, "could not be read (%s)" % e, code=READ_ERROR)
    try:
        bad = bad_section(raw)
        cert = cert_offset(raw)
        if cert < 0 or cert + CERT_REGION + 4 > len(raw):
            raise ImportRefused(xbe, "certificate at 0x%X lies outside the file (0x%X bytes)" % (cert, len(raw)),
                                code=WRONG_DOA2U)
        if bad is not None:
            raise ImportRefused(xbe, "section %d %s: digest does not match its bytes (the executable was changed)"
                                % bad, code=WRONG_DOA2U)
        struct.pack_into("<I", raw, cert + CERT_MEDIA, restore[0])
        struct.pack_into("<I", raw, cert + CERT_REGION, restore[1])
    except (struct.error, IndexError, ValueError):
        raise ImportRefused(xbe, "not a readable XBE (headers truncated)", code=WRONG_DOA2U)
    created = not os.path.isdir(work_dir)
    temp = target + ".tmp%d" % os.getpid()

    def undo():
        """Leave work_dir as it was: the temp file goes, and so does a work_dir this call created. Never raises: a
        cleanup failure comes back as text for the refusal (fix round 2, d2)."""
        problems = []
        try:
            if os.path.exists(temp):
                os.remove(temp)
        except OSError as e:
            problems.append("the temp file %s could not be removed (%s)" % (temp, e))
        try:
            if created and os.path.isdir(work_dir):
                os.rmdir(work_dir)
        except OSError as e:
            problems.append("the work folder %s could not be removed (%s)" % (work_dir, e))
        return "; also " + "; ".join(problems) if problems else ""

    try:
        os.makedirs(work_dir, exist_ok=True)
        with open(temp, "wb") as f:
            f.write(raw)
        if _sha256_file(temp) == xbe_sha256:
            os.replace(temp, target)
            return target
        with open(temp, "rb") as f:
            copy = f.read()
    except OSError as e:
        left = undo()
        raise ImportRefused(target, "could not write the restored copy (%s)%s" % (e, left), code=NO_WRITE)
    left = undo()
    if span_table is None:
        span_table = load_data("xbe_spans.json")["spans"]
    name = first_differing_span(copy, span_table)
    if name is None:
        raise ImportRefused(xbe, "differs from the supported DOA2U build outside the named fields" + left,
                            code=WRONG_DOA2U)
    m = re.match(r"section (\d+)$", name)
    if m:  # the table holds 'section <i>'; the name comes from the player's own file
        names = {i: nm for i, nm, _, _, _, _ in sections(copy)}
        name = "section %s %s" % (m.group(1), names.get(int(m.group(1)), "?"))
    raise ImportRefused(xbe, "differs from the supported DOA2U build in " + name + left, code=WRONG_DOA2U)


def _norm(path):
    return os.path.normcase(os.path.realpath(os.path.abspath(path)))
