"""The DOA2U costume library writer (DOA2U phase 2 plan, Task 13b). Standard library only; our code (MIT).

build() turns Task 12's plans (split.plan_character / split.plan_whole as split.write_plan writes plan.json, every path
absolute) into one folder: manifest.txt in format 2 and every file it names, each copied byte for byte from the path
the plan names. The library file names are made here (ledger Q13.5 / Q13b.3), never taken from the plans' file names.

Before anything is written it mirrors what the game applies after a clean parse, in the game's order (Q13b.5, s5_check
B3): plan defects are ImportRefused naming the plan; an outfit refusal leaves that outfit (and every package and file
no kept body, part or outfit uses) out, and the report names it with the C++ text:
  - CheckCharacter (src/doa4_library.cpp:535-536), CheckOutfit's kEntryLimit and ModelBytes (CheckOutfit :677-725,
    ModelBytes :608-621), then the list order's identity duplicate ("the same costume as", Order in
    src/doa4_library_layout.cpp:222-225), then SplitWhy (src/doa4_costumes.cpp:526-552) on the outfit's ONE split
    record (Layout::SplitRecords, layout :437-470).
After writing, the check (Q13b.6): (a) manifest2.parse of the written bytes; (b) the parse compared field by field with
_expect(), which is computed from the plans, the source hashes and the left-out list (never from the written lines);
(c) every file the parse names re-read and compared with the plan / source value; (d) the outfit rules again over the
parse. Any failure raises ImportRefused(out_dir, "check (x) ...: ...") and leaves out_dir as it is.

Not mirrored (they depend on the whole library; Task 15's start-up run is the oracle, ledger Q13.2 (3)): "no file number
left" (layout :228, :256-258), Apply's limits, and identity duplicates against builtin costumes or other sources.
Stricter than the game: a role or eyes file under 16 bytes is a plan defect (ModelBytes reads model files only), and a
part on a character with no `splits` entry counts as split {0, 0}.
"""
import concurrent.futures
import hashlib
import json
import os

from . import ImportRefused, census, manifest2

DATA_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "data")
# kWholeTpr / kWholeCat (src/doa4_costumes.h:46-47) and afs::kEntryLimit (src/doa4_afs_overlay.h:44).
LIMITS = {"whole_tpr": 0x1400000, "whole_cat": 0x400000, "entry": 65535 * 2048 + 1}
NO_COSTUMES = (22, 23)                         # CheckCharacter, src/doa4_library.cpp:535-536
PLACEHOLDER = bytes([0x77]) * 16               # suits::kPlaceholderSize / kPlaceholderByte (src/doa4_suits.h:37-38)
ROUTE_TAGS = {"editor": "ed", "pivot": "pv"}
_PART, _NONE = manifest2.KIND_PART, manifest2.KIND_NONE
IO_WORKERS = min(16, os.cpu_count() or 1)
_FILE_DIGEST = getattr(hashlib, "file_digest", None)


def _norm(path):
    return os.path.normcase(os.path.abspath(path))


def _plan_path(plan):
    return os.path.join(plan["folder"], "plan.json")


def _read(path):
    with open(path, "rb") as f:
        return f.read()


_DEFAULT_READ = _read


def _write_copy(path, data):
    """The copy's write (a test seam: the Q13b.2 control flips a byte here)."""
    with open(path, "xb") as f:
        f.write(data)


_DEFAULT_WRITE_COPY = _write_copy


def _stream_sha1(path):
    """Stream-hash a file returning `(size, sha1_hex)` without loading the entire file into RAM."""
    if _read is not _DEFAULT_READ:
        data = _read(path)
        return len(data), hashlib.sha1(data).hexdigest()
    with open(path, "rb") as f:
        size = os.fstat(f.fileno()).st_size
        if _FILE_DIGEST is not None:
            digest = _FILE_DIGEST(f, "sha1").hexdigest()
        else:
            h = hashlib.sha1()
            for chunk in iter(lambda: f.read(1 << 20), b""):
                h.update(chunk)
            digest = h.hexdigest()
    return size, digest


def _after_manifest(out_dir):
    """Called once manifest.txt is renamed in, before the check (a test seam: control (iv) changes a file here)."""


def _hex(v):
    return "0x%X" % v                         # Hex, src/doa4_costumes.cpp:34-38


# --------------------------------------------------------------------------------------- plan defects and names
def _layout(plans, row_names, row_source, *, allow_part_eyes=False):
    """Every plan defect, raised before out_dir exists, and the library names: {'names': {normalised source path:
    library name}, 'sources': {name: source path}, 'records': {name: (size, sha1) the plan recorded}, 'owner': {name:
    plan path}, 'role_files': set of role and eyes file names, 'rows': {(character, part id): row name}}."""
    names, sources, folded, records, owner, role_files, rows = {}, {}, {}, {}, {}, set(), {}
    first, orphans = {}, []
    for plan in plans:
        c, pp = plan["character"], _plan_path(plan)
        if c in first:
            raise ImportRefused(pp, "a second plan of character %d (the first: %s)" % (c, first[c]))
        first[c] = pp
        assets = [p["source"] for p in plan["parts"]] + [b["recipe"] for o in plan["outfits"] for b in o["bodies"]]
        prefixes = sorted({a[:3].lower() for a in assets})
        if len(prefixes) > 1:
            raise ImportRefused(pp, "character %d's assets have more than one prefix: %s" % (c, ", ".join(prefixes)))
        ids = {p["id"] for p in plan["parts"]}
        for o in plan["outfits"]:
            for e in o["parts"]:
                if e != "none" and e not in ids:
                    raise ImportRefused(pp, "outfit %s names part '%s', which the plan does not hold"
                                        % (o["bodies"][0]["recipe"], e))
        for p in plan["parts"]:
            if p["role"] == "original":
                row = "ORIGINAL"
            else:
                key = "h%d" % p["h"] if p["role"] == "hair" else p["id"]
                row = row_names.get(str(c), {}).get(key) if p["role"] in ("hair", "glasses") else None
                if row is None:
                    raise ImportRefused(pp, "part %s has no row name for character %d in %s" % (p["id"], c, row_source))
            if not manifest2._row_name_text(row):
                raise ImportRefused(pp, "part %s: row name '%s' is not 1-24 of A-Z 0-9 _" % (p["id"], row))
            rows[(c, p["id"])] = row

        def name(path, wanted, record=None):
            key = _norm(path)
            if key in names:
                if names[key] != wanted:
                    raise ImportRefused(pp, "%s would get two library names: %s and %s" % (path, names[key], wanted))
                return wanted
            if not manifest2._safe_file_name(wanted):
                raise ImportRefused(pp, "library name '%s' is not a safe file name" % wanted)
            if wanted.casefold() in folded:
                raise ImportRefused(pp, "library name %s would hold two files: %s and %s"
                                    % (wanted, folded[wanted.casefold()], path))
            names[key], sources[wanted], folded[wanted.casefold()], owner[wanted] = wanted, path, path, pp
            if record is not None:
                records[wanted] = record
            return wanted

        tpr_owner = {}

        def model(entry, asset, cat_name):
            stem = "%s-%s" % (asset.lower(), ROUTE_TAGS[entry["route"]])
            name(entry["tpr"], stem + ".tpr", (entry["tpr_size"], entry["tpr_sha1"]))
            name(entry["cat"], cat_name, (entry["cat_size"], entry["cat_sha1"]))
            tpr_owner.setdefault(_norm(entry["tpr"]), stem)

        for p in plan["parts"]:
            model(p, p["source"], "%s-part-%s.cat" % (p["source"].lower(), p["id"]))
        for o in plan["outfits"]:
            for b in o["bodies"]:
                if b["cut"] != "default":
                    model(b, b["recipe"], "%s-%s.cat" % (b["recipe"].lower(), "whole" if b["cut"] == "whole" else "body"))
        part_tprs = {_norm(p["tpr"]): p["id"] for p in plan["parts"]}
        for pkg in plan["packages"]:
            roles, tpr = pkg["roles"], pkg["tpr"]
            for role in sorted(roles):
                if role not in manifest2.ROLES:
                    raise ImportRefused(pp, "package %s role '%s' is not one of %s" % (tpr, role,
                                                                                     ", ".join(manifest2.ROLES)))
            if "surface" not in roles:
                raise ImportRefused(pp, "package %s has no surface file" % tpr)
            if "chains" in roles and "head-chains" in roles:
                raise ImportRefused(pp, "package %s has both chains and head-chains (they are exclusive, "
                                        "doa2u_runtime.h)" % tpr)
            stem = tpr_owner.get(_norm(tpr))
            if stem is None:   # plan_character's fallback (iii) leaves a `body default` cut's package in the plan
                orphans.append(tpr)
                continue
            if not allow_part_eyes and "eyes" in roles and _norm(tpr) in part_tprs:
                raise ImportRefused(pp, "part %s: its package carries an eyes role (deferred M4 of Task 12b)"
                                    % part_tprs[_norm(tpr)])
            # eyes and neck (fix 4) are one file per character, shared by its bodies: <prefix>-<role>.bin. A part's
            # package may carry neck (P2: it moves bone 1 whoever holds it); only eyes is refused on parts above.
            for role, path in sorted(roles.items()):
                role_files.add(name(path, "%s-%s.bin" % (prefixes[0], role) if role in ("eyes", "neck") else
                                    "%s-%s.bin" % (stem, role)))
    return dict(names=names, sources=sources, records=records, owner=owner, role_files=role_files, rows=rows,
                orphans=orphans)


def _parallel_map(fn, items, max_workers=None):
    """Apply `fn` across `items` in order; run serially when one worker or item, else in a thread pool, raising the
    earliest failure in `items` order."""
    items = list(items)
    workers = IO_WORKERS if max_workers is None else max_workers
    if workers < 1:
        raise ValueError("max_workers must be greater than 0")
    if workers == 1 or len(items) <= 1:
        return [fn(item) for item in items]
    with concurrent.futures.ThreadPoolExecutor(max_workers=min(workers, len(items))) as pool:
        futures = [pool.submit(fn, item) for item in items]
        return [f.result() for f in futures]


def _hash_sources(layout):
    """{name: (size, sha1)} of every source file; a missing file, a tpr or cat whose bytes are not the plan's, and a
    role or eyes file under 16 bytes are refused by name (nothing is written yet)."""
    def hash_one(name):
        path = layout["sources"][name]
        try:
            got = _stream_sha1(path)
        except FileNotFoundError:
            raise ImportRefused(path, "missing (named by %s)" % layout["owner"][name])
        want = layout["records"].get(name)
        if want is not None and got != tuple(want):
            raise ImportRefused(path, "its sha1 %s or size %d is not the plan's (%s, %d): the cache or plan folder "
                                      "changed after planning" % (got[1], got[0], want[1], want[0]))
        if name in layout["role_files"] and got[0] < len(PLACEHOLDER):
            raise ImportRefused(layout["owner"][name], "%s is shorter than 16 bytes (role file)" % name)
        return name, got

    return dict(_parallel_map(hash_one, sorted(layout["sources"])))


# ------------------------------------------------------------------------------------------------- expectation
def _expect(plans, layout, hashes, left_out=frozenset()):
    """(parts, outfits): the manifest the plans call for, as manifest2.parse returns it (packages filled as
    Format2::Finish fills them). Made from the plans (model files: the plan's recorded size and SHA-1), the source
    hashes (role files) and the left-out (character, label) set; never from written lines."""
    names = layout["names"]
    parts, outfits = [], []
    for plan in plans:
        c = plan["character"]
        packages = {_norm(p["tpr"]): p for p in plan["packages"]}

        def pair(e):
            return manifest2.FilePair(manifest2.File(names[_norm(e["tpr"])], e["tpr_size"], e["tpr_sha1"]),
                                      manifest2.File(names[_norm(e["cat"])], e["cat_size"], e["cat_sha1"]))

        def package(model, tpr):
            p = packages.get(_norm(tpr))
            roles = []
            for role, path in sorted((p or {"roles": {}})["roles"].items()):
                n = names[_norm(path)]
                roles.append((role, manifest2.File(n, *hashes[n])))
            return manifest2.PackageRef(model, roles)

        by_id = {}
        for p in plan["parts"]:
            files = pair(p)
            part = manifest2.Part(c, p["id"], files, layout["rows"][(c, p["id"])], package(files.tpr, p["tpr"]))
            parts.append(part)
            by_id[p["id"]] = (part, p["tpr"])
        for o in plan["outfits"]:
            label = o["bodies"][0]["recipe"]
            if (c, label) in left_out:
                continue
            out = manifest2.Outfit(character=c, label=label, underwear=o["U"])
            for e in o["parts"]:
                if e == "none":
                    out.parts.append(manifest2.PartRef(kind=_NONE, row_name="NO_GLASSES" if c == manifest2.LEON
                                                       else "ORIGINAL"))
                else:
                    part = by_id[e][0]
                    out.parts.append(manifest2.PartRef(kind=_PART, id=part.id, files=part.files,
                                                       row_name=part.row_name))
            tprs = []
            for b in o["bodies"]:
                if b["cut"] == "default":
                    out.bodies.append(out.bodies[0])
                    tprs.append(tprs[0])
                else:
                    out.bodies.append(pair(b))
                    tprs.append(b["tpr"])
            for files, tpr in zip(out.bodies, tprs):
                out.packages.append(package(files.tpr, tpr))
            for ref in out.parts:
                if ref.kind == _PART:
                    out.packages.append(package(ref.files.tpr, by_id[ref.id][1]))
            outfits.append(out)
    return parts, outfits


def _files_of(parts, outfits):
    """{name: File} of every file the parts, outfits and their packages name (render's files= set)."""
    out = {}
    for p in parts:
        for f in [p.files.tpr, p.files.cat] + [f for _, f in p.package.roles]:
            out[f.name] = f
    for o in outfits:
        for b in o.bodies:
            out[b.tpr.name], out[b.cat.name] = b.tpr, b.cat
        for p in o.packages:
            out[p.model.name] = p.model
            for _, f in p.roles:
                out[f.name] = f
    return out


# --------------------------------------------------------------------------------------------- outfit rules
def _model_why(o, read16, limits):
    """CheckCharacter, then CheckOutfit's kEntryLimit pass and its ModelBytes pass over the model files (bodies in body
    order, then part rows in row order, tpr before cat); "" when they pass."""
    if o.character in NO_COSTUMES:
        return "character %d takes no costumes" % o.character
    models = list(o.bodies) + [p.files for p in o.parts if p.kind == _PART]
    for m in models:
        for f in (m.tpr, m.cat):
            if f.size >= limits["entry"]:
                return "%s is above %d bytes" % (f.name, limits["entry"] - 1)
    for m in models:
        for f in (m.tpr, m.cat):
            if f.size < len(PLACEHOLDER):
                return "%s is shorter than %d bytes" % (f.name, len(PLACEHOLDER))
            if f.size == len(PLACEHOLDER):
                data = read16(f.name)
                if data is None or data == PLACEHOLDER:   # unreadable bytes are refused too (:613-617)
                    return "%s is an empty slot's bytes" % f.name
    return ""


def _split_why(o, split, limits):
    """SplitWhy over the outfit's one record: its bodies, its part rows, "without a part" when any row is none."""
    def over(what, f, limit, tail):
        return "%s %s is %s bytes, over %s%s%s" % (what, f.name, _hex(f.size), tail, _hex(limit),
                                                    " (a head part takes the rest)" if tail == "the split " else "")
    rows = [p.files for p in o.parts if p.kind == _PART]
    if rows:
        st, sc = split
        if st == 0 and sc == 0:
            return "character %d has no room for a head part" % o.character
        for b in o.bodies:
            if b.tpr.size > st:
                return over("body tpr", b.tpr, st, "the split ")
            if b.cat.size > sc:
                return over("body cat", b.cat, sc, "the split ")
        rest_tpr = limits["whole_tpr"] - st if st < limits["whole_tpr"] else 0
        rest_cat = limits["whole_cat"] - sc if sc < limits["whole_cat"] else 0
        for p in rows:
            if p.tpr.size > rest_tpr:
                return over("head part tpr", p.tpr, rest_tpr, "the room left ")
            if p.cat.size > rest_cat:
                return over("head part cat", p.cat, rest_cat, "the room left ")
    if any(p.kind == _NONE for p in o.parts):
        for b in o.bodies:
            if b.tpr.size > limits["whole_tpr"]:
                return over("body tpr", b.tpr, limits["whole_tpr"], "the whole budget ")
            if b.cat.size > limits["whole_cat"]:
                return over("body cat", b.cat, limits["whole_cat"], "the whole budget ")
    return ""


def _refusals(outfits, read16, splits, limits):
    """[(outfit, why)] in line order: the model checks, then the identity duplicate among the outfits that passed them
    (the earlier one keeps its place even when the splits refuse it, as Order lists before CheckSplits), then SplitWhy."""
    out, listed = [], {}
    for o in outfits:
        why = _model_why(o, read16, limits)
        if not why:
            ident = manifest2.identity(o)
            if ident in listed:
                why = "the same costume as " + listed[ident]
            else:
                listed[ident] = o.label
                s = splits.get(o.character)
                why = _split_why(o, (s["tpr"], s["cat"]) if s else (0, 0), limits)
        if why:
            out.append((o, why))
    return out


# --------------------------------------------------------------------------------------------------- writing
def _kept(plans, layout, left_out):
    """(file names, package keys) the written manifest uses: every part's files, the kept outfits' bodies, and the
    packages (with their role files) of those tprs; a left-out outfit's exclusive packages and files are not kept."""
    names, packages = set(), set()
    for plan in plans:
        c = plan["character"]
        tprs = set()
        entries = list(plan["parts"])
        for o in plan["outfits"]:
            if (c, o["bodies"][0]["recipe"]) not in left_out:
                entries += [b for b in o["bodies"] if b["cut"] != "default"]
        for e in entries:
            names.update((layout["names"][_norm(e["tpr"])], layout["names"][_norm(e["cat"])]))
            tprs.add(_norm(e["tpr"]))
        for p in plan["packages"]:
            if _norm(p["tpr"]) in tprs:
                packages.add((c, _norm(p["tpr"])))
                names.update(layout["names"][_norm(path)] for path in p["roles"].values())
    return names, packages


def _lines(plans, layout, reread, left_out):
    """The manifest's lines (the line writer): header, file lines sorted by name, then per plan in character order its
    part lines, its kept outfits each with its body lines, its kept packages; each in plan order (Q13b.3)."""
    names, packages = _kept(plans, layout, left_out)

    def n(path):
        return layout["names"][_norm(path)]
    out = ["doa4-costumes 2"]
    out += ["file %s %d %s" % (name, reread[name][0], reread[name][1]) for name in sorted(names)]
    for plan in plans:
        c = plan["character"]
        for p in plan["parts"]:
            out.append("part %d %s %s %s %s" % (c, p["id"], n(p["tpr"]), n(p["cat"]), layout["rows"][(c, p["id"])]))
        for o in plan["outfits"]:
            label = o["bodies"][0]["recipe"]
            if (c, label) in left_out:
                continue
            out.append("outfit %d %s %d %s" % (c, label, o["U"], ",".join(o["parts"])))
            out += ["body default" if b["cut"] == "default" else "body %s %s" % (n(b["tpr"]), n(b["cat"]))
                    for b in o["bodies"]]
        for p in plan["packages"]:
            if (c, _norm(p["tpr"])) in packages:
                out.append("package %s %s" % (n(p["tpr"]), " ".join("%s=%s" % (role, n(path))
                                                                     for role, path in sorted(p["roles"].items()))))
    return out


def _copy(source, dest):
    """Q13b.2: stream-copy byte for byte computing (size, sha1); falls back to read/write/re-read when test seams are hooked."""
    if _write_copy is _DEFAULT_WRITE_COPY and _read is _DEFAULT_READ:
        h = hashlib.sha1()
        size = 0
        with open(source, "rb") as src, open(dest, "xb") as dst:
            for chunk in iter(lambda: src.read(1 << 20), b""):
                dst.write(chunk)
                h.update(chunk)
                size += len(chunk)
        return size, h.hexdigest()
    data = _read(source)
    _write_copy(dest, data)
    back = _read(dest)
    if back != data:
        raise ImportRefused(dest, "the copy of %s reads back other bytes" % source)
    return len(back), hashlib.sha1(back).hexdigest()


def _reader(folder_of):
    def read16(name):
        try:
            with open(folder_of(name), "rb") as f:
                return f.read(len(PLACEHOLDER))
        except OSError:
            return None
    return read16


def _first_difference(got, want):
    for field in ("character", "label", "underwear", "parts", "bodies", "packages"):
        if getattr(got, field) != getattr(want, field):
            return field
    return "?"


def _check(out_dir, plans, layout, hashes, left_out, file_lines, splits, limits):
    """Q13b.6 (s5_check B2) stages (a)-(d); returns the check's result or raises ImportRefused(out_dir, ...)."""
    def fail(text):
        raise ImportRefused(out_dir, text)
    r = manifest2.parse(_read(os.path.join(out_dir, "manifest.txt")))
    if not r.ok:
        fail("check (a) parse: " + r.error)
    parts, outfits = _expect(plans, layout, hashes, left_out)
    if len(r.outfits) != len(outfits):
        fail("check (b) plan: %d outfits written, the plans keep %d" % (len(r.outfits), len(outfits)))
    if len(r.parts) != len(parts):
        fail("check (b) plan: %d parts written, the plans hold %d" % (len(r.parts), len(parts)))
    for got, want in zip(r.parts, parts):
        if got != want:
            fail("check (b) plan: part %d %s is not the plan's" % (want.character, want.id))
    for got, want in zip(r.outfits, outfits):
        if got != want:
            fail("check (b) plan: outfit %s is not the plan's (%s differ)" % (want.label, _first_difference(got, want)))
    files = int(manifest2.render(r)[1].split("=", 1)[1])
    if files != file_lines:
        fail("check (b) plan: the parse uses %d files, %d file lines were written" % (files, file_lines))
    expected = _files_of(parts, outfits)

    def read_digest(item):
        name, _ = item
        return name, _stream_sha1(os.path.join(out_dir, name))

    for name, got in _parallel_map(read_digest, sorted(_files_of(r.parts, r.outfits).items())):
        want = expected.get(name)
        if want is None or got != (want.size, want.sha1):
            fail("check (c) re-read: %s is %d bytes, sha1 %s; the plan and source say %s" % (
                name, got[0], got[1], "nothing" if want is None else "%d bytes, sha1 %s" % (want.size, want.sha1)))
    again = _refusals(r.outfits, _reader(lambda name: os.path.join(out_dir, name)), splits, limits)
    if again:
        fail("check (d) rules: %s: %s" % (again[0][0].label, again[0][1]))
    return {"result": "ok", "files": files, "parts": len(r.parts), "outfits": len(r.outfits)}


def _file_numbers(outfits):
    """Numbers the outfits alone need (layout Order :238-255, not mixed): 2 per distinct body, 2 per part at its first
    use. Reported only: the game's count depends on the whole library."""
    n, seen = 0, set()
    for o in outfits:
        bodies = []
        for b in o.bodies:
            if (b.tpr.sha1, b.cat.sha1) not in bodies:
                bodies.append((b.tpr.sha1, b.cat.sha1))
        n += 2 * len(bodies)
        for p in o.parts:
            if p.kind == _PART and (o.character, p.id) not in seen:
                seen.add((o.character, p.id))
                n += 2
    return n


def _orphan_roles(plans, orphans):
    """{tpr: {"body0_tpr", "roles_equal_body0"}} for each package no body or part names (Task 13c Q13c.7, the m4 carry of
    the 13b review; s5_check B2). plan_character's fallback (iii) "equal to body 0" leaves such a package when an
    underwear body's cut .cat and .tpr equal body 0's (split.py, _Planner.shared's "equal to body 0" check), so its body 0 is the first outfit body 0 of
    the same plan, in plan order, with a `default` body and a tpr_sha1 equal to the orphan tpr's SHA-1 (None when none
    is). roles_equal_body0: the role names are equal and every role's file is byte-equal to body 0's package's file of
    the same role."""
    wanted = {_norm(t) for t in orphans}
    out = {}
    for plan in plans:
        packages = {_norm(p["tpr"]): p for p in plan["packages"]}
        for pkg in plan["packages"]:
            if _norm(pkg["tpr"]) not in wanted:
                continue
            sha = hashlib.sha1(_read(pkg["tpr"])).hexdigest()
            body0 = next((o["bodies"][0] for o in plan["outfits"]
                          if o["bodies"][0]["cut"] != "default" and o["bodies"][0].get("tpr_sha1") == sha
                          and any(b["cut"] == "default" for b in o["bodies"][1:])), None)
            equal = False
            if body0 is not None:
                mine, theirs = pkg["roles"], (packages.get(_norm(body0["tpr"])) or {"roles": {}})["roles"]
                equal = sorted(mine) == sorted(theirs) and all(_read(mine[r]) == _read(theirs[r]) for r in mine)
            out[pkg["tpr"]] = {"body0_tpr": None if body0 is None else body0["tpr"], "roles_equal_body0": equal}
    return out


def build(plans, out_dir, *, row_names=None, splits=None, limits=None, allow_part_eyes=False) -> dict:
    """Write the library folder `out_dir` (it must not exist) from `plans` (plan dicts as plan.json holds them) and
    check it. row_names: {character: {key: ROW_NAME}} (default data/row_names.json); splits: {character: {"tpr",
    "cat"}} (default census.SPLITS); limits: {"whole_tpr", "whole_cat", "entry"} (default LIMITS). Returns the report:
    per_character, outfits, parts, files, packages, left_out [{character, label, cos, reason}], packages_not_written
    (plan packages whose tpr no body or part names: never written, as Finish would refuse them),
    packages_not_written_roles ({tpr: {body0_tpr, roles_equal_body0}}, _orphan_roles), names {name: source},
    manifest, manifest_bytes, file_numbers, check."""
    out_dir = os.path.abspath(out_dir)
    if os.path.lexists(out_dir):
        raise ImportRefused(out_dir, "already exists (build makes it)")
    if row_names is None:
        row_source = os.path.join(DATA_DIR, "row_names.json")
        with open(row_source, encoding="utf-8") as f:
            row_names = json.load(f)
    else:
        row_source = "the row_names argument"
    splits = census.SPLITS if splits is None else splits
    limits = LIMITS if limits is None else limits
    plans = sorted(plans, key=lambda p: p["character"])
    layout = _layout(plans, row_names, row_source, allow_part_eyes=allow_part_eyes)
    hashes = _hash_sources(layout)
    parts, candidates = _expect(plans, layout, hashes)
    refused = _refusals(candidates, _reader(lambda name: layout["sources"][name]), splits, limits)
    left_out = {(o.character, o.label) for o, _ in refused}
    names, packages = _kept(plans, layout, left_out)
    os.makedirs(out_dir)
    sorted_names = sorted(names)
    reread = {}
    if sorted_names:
        # Copy the first file synchronously so an immediate _write_copy refusal fails deterministically without thread races.
        first = sorted_names[0]
        reread[first] = _copy(layout["sources"][first], os.path.join(out_dir, first))
        if len(sorted_names) > 1:
            reread.update(_parallel_map(
                lambda name: (name, _copy(layout["sources"][name], os.path.join(out_dir, name))),
                sorted_names[1:],
            ))
    lines = _lines(plans, layout, reread, left_out)
    data = ("\n".join(lines) + "\n").encode("ascii")
    why = manifest2.check_cap(len(data))
    if why:
        raise ImportRefused(out_dir, why)
    manifest = os.path.join(out_dir, "manifest.txt")
    with open(manifest + ".tmp", "wb") as f:
        f.write(data)
    os.replace(manifest + ".tmp", manifest)
    _after_manifest(out_dir)
    check = _check(out_dir, plans, layout, hashes, left_out, sum(1 for ln in lines if ln.startswith("file ")),
                   splits, limits)
    cos = {(p["character"], o["bodies"][0]["recipe"]): o["cos"] for p in plans for o in p["outfits"]}
    kept = [o for o in candidates if (o.character, o.label) not in left_out]
    per = {}
    for p in plans:
        c = p["character"]
        per[c] = {"outfits": sum(1 for o in kept if o.character == c), "parts": len(p["parts"]),
                  "left_out": sum(1 for o, _ in refused if o.character == c)}
    return {"out_dir": out_dir, "per_character": per, "outfits": len(kept), "parts": len(parts), "files": len(names),
            "packages": len(packages),
            "left_out": [{"character": o.character, "label": o.label, "cos": cos[(o.character, o.label)], "reason": w}
                         for o, w in refused],
            "packages_not_written": list(layout["orphans"]),
            "packages_not_written_roles": _orphan_roles(plans, layout["orphans"]),
            "names": {name: layout["sources"][name] for name in sorted(names)}, "manifest": manifest,
            "manifest_bytes": len(data), "file_numbers": _file_numbers(kept), "check": check}
