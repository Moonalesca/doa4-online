"""Makes the DOA2U importer asset (importer download plan, Task 5; spec 2026-11-30 sections 4.1 and 4.2): the zip a
release exe downloads on the first DOA2U import, and the pin (doa2u_importer_pin.txt) that names it.

  py -3 -I tools/doa2u_asset.py --doa2u <tree> --doa2u-check <report.json> --out <new or empty folder>
      [--previous <zip>] [--min-game-bytes N]
  py -3 -I tools/doa2u_asset.py --check-pin <file>

The first form runs the game-bytes gate over <tree> (tools/doa2u_stage.py's output) and its check report
(tools/game_bytes_check.py), then writes into <out>:
  DOA2U-importer-<content_id[:12]>.zip   entries doa2u/<path> for every tree file in bytewise path order, then
                                         doa2u/importer.json (the marker); DEFLATE level 9, every entry dated
                                         1980-01-01 00:00:00, made-by system 0 (MS-DOS), external attributes 0x20
                                         (archive; zipfile cannot write 0), no extra fields,
                                         no folder entries: two runs over one tree give the same bytes (one Python and
                                         zlib; across zlib builds they may differ, which is what --previous is for)
  doa2u_importer_pin.txt                 seven key=value lines, LF, in this order (also printed):
                                         name, sha256 (of the zip), zip_bytes, unpacked_bytes and files (every entry,
                                         the marker included), content_id, library_version
content_id = SHA-256 of the lines "<path>\t<size>\t<sha256>\n" over the tree's files (paths relative to the tree, '/',
bytewise order; the marker is not a tree file). The marker is '{"content_id": "<content_id>", "library_version": N}'
and a LF, N from <tree>/importer/doa2u_importer/data/version.json (refused when missing or not an integer of at least
1). It also prints the longest entry path (the game unpacks into <game>/doa2u_new/<entry> first).
--previous <zip>: the asset an earlier release carries. When its marker has this tree's content_id and its bytes are
not the new zip's, nothing is written: upload the previous file again and keep its pin (the bytes and SHA-256 the pin
names stay the same). Any other content_id goes on. The marker is trusted only when it is the content_id of the zip's
own other entries (recomputed); else "doa2u_asset: previous zip refused: its marker does not match its files".
Refused (exit 1, the message says why; <out> is left as it was, without a zip or a pin): every rule of the gate below;
an <out> that is not a new or empty folder; a --previous that is not a zip holding a readable doa2u/importer.json; a
tree that changes while it is zipped; an entry name the game's reader refuses (EntryProblem's name rules, P5: a control
character, a backslash, a colon, an empty, . or .. part, a part ending in a dot or space, a device name such as CON or
com1.txt, two names equal in ASCII case, the marker's name included), as "doa2u_asset: entry refused: <entry>: <why>",
before any file is read.
The gate (moved from tools/release_stage.py, P12): a report whose verdict is not pass, whose game side is empty or
under 1 GiB (--min-game-bytes, tests only) or lacks one of default.xex, chrtwo.afs, datadvd.afs (base names, any case;
when importer/doa3_importer/ is present, loadfile.afs on the game side and importer/doa3_importer/__main__.py and
importer/doa3_importer/data/version.json in the tree are also required), whose third-party list is not
tools/doa2u_third_party.json or whose third_party files are not pinned there by (path, size, sha256) (a container member
<file>!<member>: its tree file, or the member itself by the report's members entry), whose (path, size, sha256) list is
not the tree's as it is now, or that lies inside the tree; a tree file named *.xex, *.xbe, *.afs, *.sfd or *.dat, or one
of the nine derived template names (doa2u_stage.template_names(), any case), or under a __pycache__ folder; a tree
without engine/_internal/python/python.exe; a link in the tree. The report is never zipped.

The second form checks a pin file: exit 0 when it is exactly the seven keys in the order above, one key=value per
line, LF or CRLF line ends; sha256 and content_id 64 lower-case hex digits; zip_bytes, unpacked_bytes and files
decimal numbers above 0 without leading zeros (zip_bytes and unpacked_bytes below 2^64, files below 2^32);
library_version a decimal number from 1 to 999999999 without leading zeros (the game reads at most nine digits); name
DOA2U-importer-<content_id[:12]>.zip. Else exit 1 with "doa2u_asset: pin refused: <why>". The release workflow runs it
before building (P1). Any other option beside --check-pin is a usage error (exit 2).
"""
import argparse
import hashlib
import json
import os
import re
import sys
import zipfile
import zlib

sys.dont_write_bytecode = True  # the import below must not leave tools/__pycache__ in the tree
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I leaves the script's folder off the path
import doa2u_stage  # noqa: E402  (template_names(): OP-SDD39 B m1)

GAME_DATA = re.compile(r".*\.(xex|xbe|afs|sfd|dat)", re.IGNORECASE)
DOA2U = "doa2u"
PLATFORMS = ("windows", "linux")
DOA2U_PYTHON_BY_PLATFORM = {
    "windows": "engine/_internal/python/python.exe",
    "linux": "engine/_internal/python/bin/python3",
}
DOA2U_PYTHON = DOA2U_PYTHON_BY_PLATFORM["windows"]
MIN_GAME_BYTES = 1 << 30  # a check report's game side must hold at least this much (the real one is about 8.3 GB)
GAME_SIDE_NAMES = ("default.xex", "chrtwo.afs", "datadvd.afs")  # a check report's game files must include these
DOA3_IMPORTER_PREFIX = "importer/doa3_importer/"
DOA3_MAIN = "importer/doa3_importer/__main__.py"
DOA3_VERSION_JSON = "importer/doa3_importer/data/version.json"
DOA3_GAME_SIDE_NAMES = ("loadfile.afs",)  # also required when importer/doa3_importer/ is staged
# the pinned third-party list a check report must have used (R2-2): the repository's, beside this script
THIRD_PARTY_LIST = os.path.join(os.path.dirname(os.path.abspath(__file__)), "doa2u_third_party.json")

MARKER = "importer.json"  # doa2u/importer.json (src/doa4_doa2u_importer_get.h kMarkerName)
VERSION_JSON = "importer/doa2u_importer/data/version.json"  # library_version, relative to the tree
PIN_FILE_BY_PLATFORM = {
    "windows": "doa2u_importer_pin.txt",
    "linux": "doa2u_importer_pin_linux.txt",
}
PIN_FILE = PIN_FILE_BY_PLATFORM["windows"]
PIN_KEYS = ("name", "sha256", "zip_bytes", "unpacked_bytes", "files", "content_id", "library_version")
ZIP_TIME = (1980, 1, 1, 0, 0, 0)
# The entries' external attributes: MS-DOS "archive" (made-by system 0 = MS-DOS). Not 0: zipfile writes 0o600 << 16
# for an entry whose attributes are 0 (ZipFile._open_to_write), so a 0 would put Python's default in the bytes.
EXTERNAL_ATTR = 0x20
HEX64 = re.compile(r"[0-9a-f]{64}")
POSITIVE = re.compile(r"[1-9][0-9]*")


class Refused(Exception):
    """A refusal; main prints "doa2u_asset: <kind>: <message>" and exits 1."""
    kind = "refused"


class EntryRefused(Refused):
    """A tree name the game's reader would refuse in the zip (entry_name_problem)."""
    kind = "entry refused"


class PreviousRefused(Refused):
    """A --previous zip whose marker is not the content_id of its own files."""
    kind = "previous zip refused"


# ---- the game's entry-name rules ------------------------------------------------------------------------------------
# EntryProblem's name rules (src/doa4_doa2u_importer_get.cpp, ruling P5) in its order and with its texts, so that an
# asset every player's unpack would refuse is refused here, before anything is zipped. The other rules of EntryProblem
# (a link, an encrypted entry, a compression, a folder entry flag) never apply: the tool writes plain DEFLATE files.
# tests/host/fixtures/doa2u_entry_names.txt holds both copies to one table (the unpack host test and this tool's test).
ENTRY_PREFIX = "doa2u/"
SUPERSCRIPT_DIGITS = (chr(0xB9), chr(0xB2), chr(0xB3))  # Windows names COM1-3 and LPT1-3 with these too


def ascii_lower(s):
    """A-Z to a-z only (EntryProblem's AsciiLower): other letters are not folded."""
    return "".join(chr(ord(c) + 32) if "A" <= c <= "Z" else c for c in s)


def reserved_device_name(part):
    """CON, PRN, AUX, NUL, COM0-9, LPT0-9 and COM/LPT with a superscript 1-3, any case, with or without an extension;
    trailing spaces before the first dot do not count (EntryProblem's IsReservedDeviceName)."""
    base = ascii_lower(part.split(".", 1)[0]).rstrip(" ")
    if base in ("con", "prn", "aux", "nul"):
        return True
    if base[:3] not in ("com", "lpt"):
        return False
    number = base[3:]
    return (len(number) == 1 and "0" <= number <= "9") or number in SUPERSCRIPT_DIGITS


def part_problem(part):
    """The rules EntryProblem applies to each '/'-separated part of a name, "" when the part passes."""
    if part == "":
        return "an empty part"
    if part == ".":
        return "a . part"
    if part == "..":
        return "a .. part"
    if part[-1] in (".", " "):
        return "a part ending in a dot or space"
    if reserved_device_name(part):
        return "a reserved name"
    return ""


def entry_name_problem(name, seen_folded=None, prefix=ENTRY_PREFIX):
    """Why the game's reader refuses the zip entry name, or "" (EntryProblem for a plain file entry). seen_folded: the
    ASCII-folded names accepted so far; an accepted name is added to it, and a name already in it is a duplicate.
    prefix: the package's folder (tools/doa2u_upscaler_asset.py has another)."""
    if any(ord(c) < 0x20 for c in name):
        return "a control character"
    if chr(92) in name:
        return "a backslash"
    if ":" in name:
        return "a colon"
    if name.startswith("/"):
        return "an absolute path"
    if not name.startswith(prefix):
        return "outside " + prefix
    rest = name[len(prefix):]
    if rest == "":
        return "an empty name"
    if rest.endswith("/"):
        return "a folder entry"
    for part in rest.split("/"):
        why = part_problem(part)
        if why:
            return why
    if seen_folded is not None:
        folded = ascii_lower(name)
        if folded in seen_folded:
            return "a duplicate name"
        seen_folded.add(folded)
    return ""


def check_entry_names(rels):
    """Refuses (EntryRefused) the first zip entry name, in the zip's order (rels bytewise, then the marker), that the
    game's reader would refuse."""
    seen = set()
    for name in [f"{DOA2U}/{r}" for r in sorted(rels, key=lambda r: r.encode("utf-8"))] + [f"{DOA2U}/{MARKER}"]:
        why = entry_name_problem(name, seen)
        if why:
            raise EntryRefused(f"{name}: {why}")


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def is_link(path):
    return os.path.islink(path) or (hasattr(os.path, "isjunction") and os.path.isjunction(path))


def doa2u_listing(tree):
    """[(path, size, sha256)] of every file under tree, '/' paths in bytewise order. A link refuses; so does a name the
    game's reader would refuse in the zip (EntryRefused): a folder's name when it is found, before it is entered, and
    every file name before any file is read (Windows reads "name." or "CON.txt" as another file or a device)."""
    rels = []
    stack = [""]
    while stack:
        rel = stack.pop()
        with os.scandir(os.path.join(tree, rel) if rel else tree) as it:
            entries = list(it)
        for e in entries:
            r = f"{rel}/{e.name}" if rel else e.name
            if e.is_symlink() or (hasattr(e, "is_junction") and e.is_junction()):
                raise Refused(f"{DOA2U}/{r}: a link in the doa2u tree is never staged")
            if e.is_dir(follow_symlinks=False):
                why = part_problem(e.name)
                if why:
                    raise EntryRefused(f"{DOA2U}/{r}: {why}")
                stack.append(r)
            elif e.is_file(follow_symlinks=False):
                rels.append(r)
    rels.sort(key=lambda r: r.encode("utf-8"))
    check_entry_names(rels)
    found = []
    for r in rels:
        p = os.path.join(tree, *r.split("/"))
        found.append((r, os.path.getsize(p), sha256(p)))
    return found


def report_inside_tree(tree, report):
    """True when report lies under tree. Paths on different drives are not inside (commonpath raises for them)."""
    rtree, rrep = os.path.normcase(os.path.abspath(tree)), os.path.normcase(os.path.abspath(report))
    try:
        return os.path.commonpath([rtree, rrep]) == rtree
    except ValueError:
        return False


def check_doa2u(tree, report, min_game_bytes=MIN_GAME_BYTES, *, platform="windows"):
    """The tree's listing, once the tree and its game-bytes check report pass every rule (OP-SDD14)."""
    if is_link(tree) or not os.path.isdir(tree):
        raise Refused(f"--doa2u {tree}: not a folder")
    if report_inside_tree(tree, report):
        raise Refused(f"--doa2u-check {report}: the check report is inside the doa2u tree (it is never staged)")
    listing = doa2u_listing(tree)
    try:
        templates = doa2u_stage.template_names()  # the nine derived template names, lower case (templates.json)
    except (OSError, ValueError, KeyError, TypeError, doa2u_stage.Refused) as e:
        raise Refused(f"the derived template names cannot be read ({e})")
    for rel, _size, _sha in listing:
        if "__pycache__" in rel.split("/"):
            raise Refused(f"{DOA2U}/{rel}: a __pycache__ file is never staged")
        if GAME_DATA.fullmatch(rel.rsplit("/", 1)[-1]):
            raise Refused(f"{DOA2U}/{rel}: game data (*.xex, *.xbe, *.afs, *.sfd, *.dat) is never staged")
        # OP-SDD39 (B m1): an installed doa2u/ holds the nine templates the importer derives from the player's DOA4
        if rel.rsplit("/", 1)[-1].lower() in templates:
            raise Refused(f"{DOA2U}/{rel}: a derived template name (game data the importer writes on the player's PC) "
                          f"is never staged")
    python_rel = DOA2U_PYTHON_BY_PLATFORM[platform]
    if not any(rel == python_rel for rel, _s, _h in listing):
        raise Refused(f"{DOA2U}/{python_rel}: missing (the game starts the DOA2U importer with it)")
    has_doa3 = (os.path.isdir(os.path.join(tree, "importer", "doa3_importer"))
                or any(rel.startswith(DOA3_IMPORTER_PREFIX) for rel, _s, _h in listing))
    if has_doa3:
        if not any(rel == DOA3_MAIN for rel, _s, _h in listing):
            raise Refused(f"{DOA2U}/{DOA3_MAIN}: missing (required when importer/doa3_importer/ is staged)")
        check_doa3_version(tree)
    try:
        with open(report, encoding="utf-8") as f:
            rep = json.load(f)
        checked = [(e["path"], e["size"], e["sha256"]) for e in rep["files"]]
        verdict = rep["verdict"]
        game = [(e["path"], int(e["size"])) for e in rep["game"]]
        stats = rep.get("stats", {})
        third = [e["path"] for e in rep.get("third_party", [])]
        third_list = rep.get("third_party_list")
        members = {e["path"]: (e["path"], int(e["size"]), str(e["sha256"])) for e in rep.get("members", [])}
    except (OSError, ValueError, KeyError, TypeError) as e:
        raise Refused(f"--doa2u-check {report}: not a readable game-bytes check report ({e})")
    if verdict != "pass":
        raise Refused(f"--doa2u-check {report}: the check's verdict is {verdict!r}, not 'pass'")
    # R2-2: the pins that let a file pass are the repository's, and each skipped file is pinned there as it was checked
    if not isinstance(third_list, str) or (os.path.normcase(os.path.realpath(third_list))
                                           != os.path.normcase(os.path.realpath(THIRD_PARTY_LIST))):
        raise Refused(f"--doa2u-check {report}: the check used the third-party list {third_list!r}, not "
                      f"{THIRD_PARTY_LIST}")
    try:
        with open(THIRD_PARTY_LIST, encoding="utf-8") as f:
            pinned = {(e["path"], int(e["size"]), e["sha256"]) for e in json.load(f)["files"]}
    except (OSError, ValueError, KeyError, TypeError) as e:
        raise Refused(f"{THIRD_PARTY_LIST}: not a readable third-party list ({e})")
    by_path = {p: (p, s, h) for p, s, h in checked}  # JSON sizes are ints; anything else is simply not pinned
    # a container member (<file>!<member>, OP-SDD39) is third-party through its tree file's pin, or through its own
    # member pin (OP-SDD41): its (path, size, sha256) as the report's members list gives them
    unpinned = sorted(p for p in third if by_path.get(p.split("!", 1)[0]) not in pinned
                      and ("!" not in p or members.get(p) not in pinned))
    if unpinned:
        raise Refused(f"--doa2u-check {report}: third_party files not pinned as checked in {THIRD_PARTY_LIST}: "
                      f"{unpinned[:10]}")
    # the report is bound to a real game side (fix round 1, Minor 3): a check against a dummy --game proves nothing
    game_bytes = sum(s for _p, s in game)
    if not game:
        raise Refused(f"--doa2u-check {report}: the check read no game file")
    # OP-SDD39 (B m2): bound by name too, not only by size: DOA4's two files the templates come from and DOA2U's main
    # archive must be among the game files read (base names, any case)
    have = {str(p).replace(chr(92), "/").rsplit("/", 1)[-1].lower() for p, _s in game}
    required_names = GAME_SIDE_NAMES + (DOA3_GAME_SIDE_NAMES if has_doa3 else ())
    lack = [n for n in required_names if n not in have]
    if lack:
        what = ("DOA4's default.xex and chrtwo.afs, DOA2U's datadvd.afs, and DOA3's loadfile.afs"
                if has_doa3 else "DOA4's default.xex and chrtwo.afs and DOA2U's datadvd.afs")
        raise Refused(f"--doa2u-check {report}: the check's game files lack {', '.join(lack)} (the check must read "
                      f"{what})")
    if game_bytes < min_game_bytes:
        raise Refused(f"--doa2u-check {report}: the check's game side is {game_bytes} bytes, under {min_game_bytes} "
                      f"(the player's DOA4 and DOA2U files)")
    reasons = ("period", "majority", "progression", "runs")
    print(f"doa2u check: game side: {len(game)} files, {game_bytes} bytes; low-information skips: game "
          + ", ".join(f"{r} {stats.get('game_low_info_' + r)}" for r in reasons)
          + "; packaged candidates dropped: " + ", ".join(f"{r} {stats.get('packaged_low_info_' + r)}" for r in reasons)
          + f"; accepted windows {stats.get('accepted_windows')}")
    for key, what in (("allow_listed", "allow-listed"), ("third_party", "third-party (pinned)")):
        entries = [e for e in rep.get(key, []) if isinstance(e, dict)]
        n_members = sum(1 for e in entries if "!" in str(e.get("path", "")))  # <file>!<member> (OP-SDD42)
        print(f"doa2u check: {what}: {len(entries) - n_members} files, {n_members} members, "
              f"{sum(e.get('matched_bytes', 0) for e in entries)} bytes matched, "
              f"{sum(e.get('run_count', 0) for e in entries)} runs")
    if checked != listing:
        have, saw = {x[0]: x for x in listing}, {x[0]: x for x in checked}
        diff = sorted(set(have) ^ set(saw)) + sorted(r for r in set(have) & set(saw) if have[r] != saw[r])
        raise Refused(f"--doa2u {tree}: the tree changed after its check (files differing: {diff[:10]})")
    return listing


# ---- the asset ------------------------------------------------------------------------------------------------------

def content_id(listing):
    """SHA-256 over "<path>\\t<size>\\t<sha256>\\n" per tree file, in the listing's (bytewise) order (spec 4.1)."""
    text = "".join(f"{path}\t{size}\t{sha}\n" for path, size, sha in listing)
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


def marker_bytes(cid, library_version):
    return ('{"content_id": "' + cid + '", "library_version": ' + str(library_version) + '}\n').encode("utf-8")


def library_version(tree):
    """version.json's library_version: an int of at least 1 (a bool or any other type is refused)."""
    path = os.path.join(tree, *VERSION_JSON.split("/"))
    try:
        with open(path, encoding="utf-8") as f:
            value = json.load(f)["library_version"]
    except (OSError, ValueError, KeyError, TypeError) as e:
        raise Refused(f"{DOA2U}/{VERSION_JSON}: no readable library_version ({type(e).__name__}: {e})")
    if type(value) is not int or value < 1:
        raise Refused(f"{DOA2U}/{VERSION_JSON}: library_version {value!r} is not an integer of at least 1")
    return value


def check_doa3_version(tree):
    """doa3_importer/data/version.json's library_version and conversion_version: positive ints (bool refused)."""
    path = os.path.join(tree, *DOA3_VERSION_JSON.split("/"))
    try:
        with open(path, encoding="utf-8") as f:
            data = json.load(f)
    except (OSError, ValueError, TypeError) as e:
        raise Refused(f"{DOA2U}/{DOA3_VERSION_JSON}: not readable ({type(e).__name__}: {e})")
    if not isinstance(data, dict):
        raise Refused(f"{DOA2U}/{DOA3_VERSION_JSON}: expected a JSON object")
    for key in ("library_version", "conversion_version"):
        if key not in data:
            raise Refused(f"{DOA2U}/{DOA3_VERSION_JSON}: missing {key}")
        value = data[key]
        if type(value) is not int or value < 1:
            raise Refused(f"{DOA2U}/{DOA3_VERSION_JSON}: {key} {value!r} is not an integer of at least 1")


def entry_names(listing):
    return [f"{DOA2U}/{rel}" for rel, _size, _sha in listing] + [f"{DOA2U}/{MARKER}"]


def longest_entry(listing):
    """(length, entry name) of the longest entry name, in characters."""
    return max((len(n), n) for n in entry_names(listing))


def zip_info(name, *, executable=False):
    info = zipfile.ZipInfo(name, date_time=ZIP_TIME)
    if executable:
        info.create_system = 3  # Unix, so unzip tools honor POSIX 0755 mode bits
        info.external_attr = (0o100755 << 16) | EXTERNAL_ATTR
    else:
        info.create_system = 0
        info.external_attr = EXTERNAL_ATTR
    return info


def _is_linux_exec(rel):
    base = rel.rsplit("/", 1)[-1]
    return rel.startswith("engine/_internal/python/bin/") or base.endswith(".so") or ".so." in base


def write_zip(path, tree, listing, marker, *, platform="windows"):
    with zipfile.ZipFile(path, "w") as z:
        for rel, _size, _sha in listing:
            with open(os.path.join(tree, *rel.split("/")), "rb") as f:
                data = f.read()
            is_exec = (platform == "linux" and _is_linux_exec(rel))
            z.writestr(zip_info(f"{DOA2U}/{rel}", executable=is_exec), data,
                       compress_type=zipfile.ZIP_DEFLATED, compresslevel=9)
        z.writestr(zip_info(f"{DOA2U}/{MARKER}"), marker, compress_type=zipfile.ZIP_DEFLATED, compresslevel=9)


def previous_content_id(previous):
    """The content_id of the --previous zip: its marker's, once the marker is shown to be the content_id of the zip's
    own other entries (recomputed like content_id(): path under doa2u/, size, SHA-256, bytewise order)."""
    marker_name = f"{DOA2U}/{MARKER}"
    try:
        with zipfile.ZipFile(previous) as z:
            text = z.read(marker_name).decode("utf-8")
            files = []
            for info in z.infolist():
                if info.filename == marker_name:
                    continue
                data = z.read(info)
                path = info.filename[len(DOA2U) + 1:] if info.filename.startswith(DOA2U + "/") else info.filename
                files.append((path, len(data), hashlib.sha256(data).hexdigest()))
        cid = json.loads(text)["content_id"]
    except (OSError, ValueError, KeyError, TypeError, zipfile.BadZipFile, zlib.error,
            RuntimeError, NotImplementedError, EOFError) as e:  # an encrypted, unknown-method or cut entry (6a n1)
        raise Refused(f"--previous {previous}: not a DOA2U importer zip with a readable {DOA2U}/{MARKER} "
                      f"({type(e).__name__}: {e})")
    if not isinstance(cid, str) or not HEX64.fullmatch(cid):
        raise Refused(f"--previous {previous}: its {DOA2U}/{MARKER} has no content_id")
    if content_id(sorted(files, key=lambda x: x[0].encode("utf-8"))) != cid:
        raise PreviousRefused("its marker does not match its files")
    return cid


def make_asset(a):
    platform = getattr(a, "platform", "windows")
    if os.path.exists(a.out) and (not os.path.isdir(a.out) or os.listdir(a.out)):
        raise Refused(f"--out {a.out}: not a new or empty folder")
    listing = check_doa2u(a.doa2u, a.doa2u_check, a.min_game_bytes, platform=platform)
    lv = library_version(a.doa2u)
    cid = content_id(listing)
    marker = marker_bytes(cid, lv)
    prev_cid = previous_content_id(a.previous) if a.previous is not None else None
    name = (f"DOA2U-importer-linux-{cid[:12]}.zip" if platform == "linux" else f"DOA2U-importer-{cid[:12]}.zip")
    pin_file = PIN_FILE_BY_PLATFORM[platform]
    made_out = not os.path.exists(a.out)
    os.makedirs(a.out, exist_ok=True)
    part = os.path.join(a.out, name + ".part")
    try:
        write_zip(part, a.doa2u, listing, marker, platform=platform)
        zip_sha = sha256(part)
        if prev_cid == cid and zip_sha != sha256(a.previous):
            raise Refused(f"same importer content as {a.previous}: upload that file again and keep its pin")
        if doa2u_listing(a.doa2u) != listing:  # a file changed while it was zipped
            raise Refused(f"--doa2u {a.doa2u}: the tree changed while it was zipped")
        os.replace(part, os.path.join(a.out, name))
    except BaseException:
        if os.path.exists(part):
            os.remove(part)
        if made_out and os.path.isdir(a.out) and not os.listdir(a.out):
            os.rmdir(a.out)
        raise
    values = (name, zip_sha, os.path.getsize(os.path.join(a.out, name)),
              sum(size for _r, size, _h in listing) + len(marker), len(listing) + 1, cid, lv)
    lines = [f"{k}={v}" for k, v in zip(PIN_KEYS, values)]
    with open(os.path.join(a.out, pin_file), "w", encoding="ascii", newline="\n") as f:
        f.write("".join(line + "\n" for line in lines))
    n, longest = longest_entry(listing)
    print(f"longest entry path: {n} chars ({longest})")
    for line in lines:
        print(line)
    print(f"doa2u_asset: {name} and {pin_file} written in {a.out}")


# ---- the pin check --------------------------------------------------------------------------------------------------

def pin_problem(path, stem="DOA2U-importer"):
    """None when the pin file is well formed, else why. stem: the start of the zip's name."""
    try:
        with open(path, "rb") as f:
            data = f.read()
    except OSError as e:
        return f"cannot read {path} ({e})"
    try:
        text = data.decode("utf-8")
    except UnicodeDecodeError:
        return "not UTF-8 text"
    lines = text.split("\n")
    if lines[-1] == "":  # the last line's end (a file without one is read the same)
        lines.pop()
    lines = [line[:-1] if line.endswith("\r") else line for line in lines]
    if len(lines) != len(PIN_KEYS):
        return f"{len(lines)} lines, expected {len(PIN_KEYS)} ({', '.join(PIN_KEYS)})"
    values = {}
    for i, (line, key) in enumerate(zip(lines, PIN_KEYS), 1):
        if not line.startswith(key + "="):
            return f"line {i} {line!r} is not {key}=<value>"
        values[key] = line[len(key) + 1:]
    for key in ("sha256", "content_id"):
        if not HEX64.fullmatch(values[key]):
            return f"{key} {values[key]!r} is not 64 lower-case hex digits"
    for key, limit in (("zip_bytes", 1 << 64), ("unpacked_bytes", 1 << 64), ("files", 1 << 32)):
        v = values[key]
        if not POSITIVE.fullmatch(v) or int(v) >= limit:
            return f"{key} {v!r} is not a decimal number above 0 without leading zeros, below {limit}"
    v = values["library_version"]
    if not POSITIVE.fullmatch(v) or len(v) > 9:
        return f"library_version {v!r} is not a decimal number from 1 to 999999999 without leading zeros"
    want_win = f"{stem}-{values['content_id'][:12]}.zip"
    want_lin = f"{stem}-linux-{values['content_id'][:12]}.zip"
    if values["name"] not in (want_win, want_lin):
        return f"name {values['name']!r} is not {want_win}"
    return None


def main(argv=None):
    # a tree name the console code page cannot encode (cp1252 on a pipe) is printed escaped, never a traceback
    sys.stdout.reconfigure(errors="backslashreplace")
    ap = argparse.ArgumentParser(description="Makes the DOA2U importer asset and its pin, or checks a pin file.")
    ap.add_argument("--doa2u", help="the doa2u/ tree (tools/doa2u_stage.py's output); needs --doa2u-check")
    ap.add_argument("--doa2u-check", help="the tree's tools/game_bytes_check.py report; needs --doa2u")
    ap.add_argument("--out", help="the folder the zip and the pin go to (new or empty)")
    ap.add_argument("--previous", help="the asset an earlier release carries (its bytes are kept for the same content)")
    ap.add_argument("--platform", choices=PLATFORMS, default=None,
                    help="target platform (windows or linux; default windows)")
    ap.add_argument("--min-game-bytes", type=int, default=None,
                    help="tests only: the least game-side total a check report must name (default 1 GiB)")
    ap.add_argument("--check-pin", metavar="FILE", help="check a pin file and do nothing else")
    a = ap.parse_args(argv)
    if a.check_pin is not None:
        if (a.doa2u is not None or a.doa2u_check is not None or a.out is not None or a.previous is not None
                or a.min_game_bytes is not None or a.platform is not None):
            ap.error("--check-pin takes no other option")
        problem = pin_problem(a.check_pin)
        if problem:
            print(f"doa2u_asset: pin refused: {problem}")
            return 1
        print(f"doa2u_asset: pin ok: {a.check_pin}")
        return 0
    if a.platform is None:
        a.platform = "windows"
    try:
        if a.doa2u is None or a.doa2u_check is None or a.out is None:
            raise Refused("--doa2u, --doa2u-check and --out: give all three (the tree is zipped only with its check's "
                          "report)")
        if a.min_game_bytes is None:
            a.min_game_bytes = MIN_GAME_BYTES
        make_asset(a)
    except Refused as e:
        print(f"doa2u_asset: {e.kind}: {e}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
