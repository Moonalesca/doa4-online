"""DOA3 and DOA4 source folder checks and XBE pin/restore.

Reuses XBE/AFS/DOA4 helpers from sibling package `doa2u_importer` (both packages live side-by-side under `tools/`
and under `<exe>/doa2u/importer/`). Standard library only.
"""
import hashlib
import os
import re
import struct

from . import DOA4_DIFFER, NO_WRITE, OTHER, READ_ERROR, REFUSAL_CODES, WRONG_DOA3, ImportRefused, load_data

if __package__ and "." in __package__:
    from .. import doa2u_importer as _doa2u
    from ..doa2u_importer import afs as _doa2u_afs
    from ..doa2u_importer import sources as _doa2u_sources
else:
    import doa2u_importer as _doa2u
    from doa2u_importer import afs as _doa2u_afs
    from doa2u_importer import sources as _doa2u_sources

CERT_MEDIA = _doa2u_sources.CERT_MEDIA
CERT_REGION = _doa2u_sources.CERT_REGION
bad_section = _doa2u_sources.bad_section
cert_offset = _doa2u_sources.cert_offset
first_differing_span = _doa2u_sources.first_differing_span
make_span_table = _doa2u_sources.make_span_table
sections = _doa2u_sources.sections

AFS_FILE = "loadfile.afs"
AFS_ENTRY_COUNT = 1174
XBE_NAMES = ("Default.xbe", "default.xbe")


def _sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def _norm(path):
    return os.path.normcase(os.path.realpath(os.path.abspath(path)))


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


def check_doa4(doa4_dir, pins=None):
    """dict(key, label, sha256, templates_verified, xex, afs) for a DOA4 folder, or ImportRefused."""
    if pins is None:
        pins = load_data("pins.json")["doa4_xex"]
    try:
        return _doa2u_sources.check_doa4(doa4_dir, pins=pins)
    except _doa2u.ImportRefused as e:
        code = e.code if e.code in REFUSAL_CODES else OTHER
        raise ImportRefused(e.path, e.reason, code=code) from e


def resolve_doa3_folder(folder):
    """Return the absolute folder holding loadfile.afs: `folder` itself, else immediate child `DOA3` (ASCII
    case-insensitive)."""
    folder = os.path.abspath(folder)
    if _find_entry_ci(folder, AFS_FILE, preferred=(AFS_FILE,)) is not None:
        return folder
    sub = _find_entry_ci(folder, "doa3", want_dir=True, preferred=("DOA3", "doa3"))
    if sub is not None and _find_entry_ci(sub, AFS_FILE, preferred=(AFS_FILE,)) is not None:
        return sub
    raise ImportRefused(
        os.path.join(folder, AFS_FILE),
        "not found here or in its DOA3 subfolder (choose the DOA3 folder that holds loadfile.afs)",
        code=WRONG_DOA3,
    )


def find_xbe(afs_folder):
    """Search afs_folder, its parent, and its grandparent for Default.xbe (ASCII case-insensitive)."""
    parent = os.path.dirname(afs_folder)
    for d in (afs_folder, parent, os.path.dirname(parent)):
        found = _find_entry_ci(d, "default.xbe", preferred=XBE_NAMES)
        if found is not None:
            return found
    raise ImportRefused(
        afs_folder,
        "Default.xbe (or default.xbe) not found in this folder, its parent or its grandparent",
        code=WRONG_DOA3,
    )


def _check_afs(afs_path):
    try:
        _doa2u_afs.read_table(afs_path)
        with open(afs_path, "rb") as f:
            head = f.read(8)
            if len(head) < 8 or head[:4] != b"AFS\0":
                raise ImportRefused(afs_path, "not an AFS archive (magic %r)" % head[:4], code=WRONG_DOA3)
            count = struct.unpack_from("<I", head, 4)[0]
            if count != AFS_ENTRY_COUNT:
                raise ImportRefused(
                    afs_path,
                    "expected %d entries in %s, found %d" % (AFS_ENTRY_COUNT, AFS_FILE, count),
                    code=WRONG_DOA3,
                )
            table = f.read(8 * AFS_ENTRY_COUNT)
            if len(table) != 8 * AFS_ENTRY_COUNT:
                raise ImportRefused(afs_path, "AFS entry table truncated", code=WRONG_DOA3)
            f.seek(0, 2)
            file_size = f.tell()
    except OSError as e:
        raise ImportRefused(afs_path, "could not be read (%s)" % e, code=READ_ERROR) from e
    for i, (off, sz) in enumerate(struct.iter_unpack("<II", table)):
        if off + sz > file_size:
            raise ImportRefused(
                afs_path,
                "entry %d truncated (ends at 0x%X, file 0x%X bytes)" % (i, off + sz, file_size),
                code=WRONG_DOA3,
            )


def _write_restored_xbe(work_dir, target, data, expected_sha):
    created = not os.path.isdir(work_dir)
    temp = target + ".tmp%d" % os.getpid()

    def undo():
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
            f.write(data)
        if _sha256_file(temp) != expected_sha:
            raise OSError("restored XBE digest mismatch after write")
        os.replace(temp, target)
    except OSError as e:
        left = undo()
        raise ImportRefused(target, "could not write the restored copy (%s)%s" % (e, left), code=NO_WRITE) from e


def check_doa3(folder, work_dir, *, pins=None, span_table=None):
    """Validate DOA3 folder (loadfile.afs + Default.xbe), restoring cert media/region into work_dir if needed."""
    if pins is None:
        pins = load_data("pins.json")["doa3_xbe"]
    afs_folder = resolve_doa3_folder(folder)
    afs_path = _find_entry_ci(afs_folder, AFS_FILE, preferred=(AFS_FILE,))
    if afs_path is None:
        raise ImportRefused(os.path.join(afs_folder, AFS_FILE), "not found", code=WRONG_DOA3)
    _check_afs(afs_path)
    xbe = find_xbe(afs_folder)

    parent = os.path.dirname(afs_folder)
    searched = {_norm(d) for d in (afs_folder, parent, os.path.dirname(parent))}
    if _norm(work_dir) in searched:
        raise ImportRefused(work_dir, "is a folder the DOA3 executable is searched in; choose another work folder")
    target = os.path.join(work_dir, "Default.xbe")
    if _norm(target) == _norm(xbe):
        raise ImportRefused(target, "is the player's own DOA3 executable; choose another work folder")

    try:
        sha = _sha256_file(xbe)
        for build, pin in pins.items():
            if sha == pin["sha256"]:
                return {"build": build, "afs_folder": afs_folder, "afs": afs_path, "xbe": xbe}
        with open(xbe, "rb") as f:
            raw = bytearray(f.read())
    except OSError as e:
        raise ImportRefused(xbe, "could not be read (%s)" % e, code=READ_ERROR) from e

    try:
        bad = bad_section(raw)
        cert = cert_offset(raw)
        if cert < 0 or cert + CERT_REGION + 4 > len(raw):
            raise ImportRefused(
                xbe,
                "certificate at 0x%X lies outside the file (0x%X bytes)" % (cert, len(raw)),
                code=WRONG_DOA3,
            )
        if bad is not None:
            raise ImportRefused(
                xbe,
                "section %d %s: digest does not match its bytes (the executable was changed)" % bad,
                code=WRONG_DOA3,
            )
    except (struct.error, IndexError, ValueError) as e:
        raise ImportRefused(xbe, "not a readable XBE (headers truncated)", code=WRONG_DOA3) from e

    candidate = None
    for build, pin in pins.items():
        candidate = bytearray(raw)
        struct.pack_into("<I", candidate, cert + CERT_MEDIA, pin["media"])
        struct.pack_into("<I", candidate, cert + CERT_REGION, pin["region"])
        if hashlib.sha256(candidate).hexdigest() == pin["sha256"]:
            _write_restored_xbe(work_dir, target, candidate, pin["sha256"])
            return {"build": build, "afs_folder": afs_folder, "afs": afs_path, "xbe": target}

    if span_table is None:
        raw_spans = load_data("xbe_spans.json")
        span_table = raw_spans["spans"] if isinstance(raw_spans, dict) else raw_spans
    probe = candidate if candidate is not None else raw
    name = first_differing_span(probe, span_table)
    if name is None:
        raise ImportRefused(xbe, "differs from the supported DOA3 build outside the named fields", code=WRONG_DOA3)
    m = re.match(r"section (\d+)$", name)
    if m:
        names = {i: nm for i, nm, _, _, _, _ in sections(probe)}
        name = "section %s %s" % (m.group(1), names.get(int(m.group(1)), "?"))
    raise ImportRefused(xbe, "differs from the supported DOA3 build in " + name, code=WRONG_DOA3)
