"""The conversion reuse store and the per-attempt cleanup (one-pick import Task 2; spec 4.7b, 4.7c and 11.2; plan-check
B1, S11, S12; controller rulings R1-R3). Standard library only; our code (MIT).

key(recipe, route, conversion_version, engine_hashes, input_pins, command_hash) is the SHA-256 hex of one conversion's
inputs:
  - recipe: the build_recipes record before recipe_input (no absolute path in it);
  - route: "editor" or "pivot" (B1: the two routes of one asset never share an entry);
  - conversion_version: data/version.json's (library_version is never in the key, spec 11.2);
  - engine_hashes: {"_internal": engine_fingerprint()}, every file under the editor's _internal (fix round 1, I1);
  - input_pins: {"xbe", "default.xex", "chrone.afs", "chrtwo.afs", "chrthree.afs", "datadvd.afs", "datahdd.afs",
    "datahdd2.afs"}: {"size", "sha256"}, each file hashed once per run (input_pins(), called once by the importer);
  - command_hash: the SHA-256 of the script the route's command runs (the editor route's _internal/worker.py is a
    bootstrap into engine.zip, which engine_hashes covers; the pivot route's is our pivot_worker.py); for an asset on
    data/alternate_assets.json, alternate_command_hash(<that hash>), which also covers alt_worker.py (fix 2b P6); for
    an asset on data/solid_assets.json, solid_command_hash(<that hash>), which covers solid_worker.py and alt_worker.py
    (fix 3 P4).
Store(root) keeps one folder per key, <root>/<key>/ (the import's root is <ud>/costumes_work/doa2u-reuse/), holding
copies of the outputs at their relative paths (runtime/<target>.tpr, .cat, doa2u-*.bin) and entry.json with each
output's SHA-256 and size plus the conversion's status, comparison, known-copy list and note. put() copies into a temp
folder and renames it into place; get() verifies every recorded file and returns None on any missing or changed one
(the recipe then converts and put() replaces the entry).
clean_attempt(folder, outputs) removes everything in a converted attempt folder except its outputs (Task 0's KEEP
list, np_runs/d2u2op/t0/RESULTS.md "Disk"; those are what output_files() names).
"""
import concurrent.futures
import fnmatch
import hashlib
import json
import os
import re
import shutil
import time
import uuid

from .sources import AFS_FILES, _find_entry_ci

ENTRY = "entry.json"
FORMAT = 1
ENGINE_FILES = ("package.json", "engine.zip")          # in <engine>/_internal: must exist before it is fingerprinted
# In the DOA4 folder. Fix round 1 (I1 ruling): chrone.afs and chrthree.afs too, as the editor's own conversion cache
# keys on all three (engine.zip tools/character_editor_app/catalog.py:162-169); an extra pin can cost only misses.
GAME_FILES = ("default.xex", "chrone.afs", "chrtwo.afs", "chrthree.afs")
_KEY = re.compile(r"[0-9a-f]{64}\Z")
RENAME_TRIES, RENAME_WAIT = 20, 0.25    # as importer._rename: about 5 s for a scanner's brief hold (Windows only)
HASH_WORKERS = min(16, os.cpu_count() or 1)
_FILE_DIGEST = getattr(hashlib, "file_digest", None)


def _sha256(path):
    """Every hash this module takes (a test seam: the once-per-run count is read here)."""
    with open(path, "rb") as f:
        if _FILE_DIGEST is not None:
            return _FILE_DIGEST(f, "sha256").hexdigest()
        h = hashlib.sha256()
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
        return h.hexdigest()


def _copy(src, dst):
    """Every file copy into the store (a test seam)."""
    shutil.copyfile(src, dst)


def _rename_folder(src, dst):
    """The temp folder's rename into place. On Windows a PermissionError is tried again for about 5 s (RENAME_TRIES x
    RENAME_WAIT): a scanner that opens a file just written into the folder holds it briefly, and the rename then fails
    with WinError 5 (seen in this task's own test runs on 2 of about 100 puts; importer._rename retries the same hold)."""
    for attempt in range(RENAME_TRIES):
        try:
            os.rename(src, dst)
            return
        except PermissionError:
            if os.name != "nt" or attempt == RENAME_TRIES - 1:
                raise
            time.sleep(RENAME_WAIT)


FILE_ATTRIBUTE_REPARSE_POINT = 0x400    # winnt.h: junctions, symbolic links and other reparse points


def is_link_or_junction(path):
    """True for a symbolic link, a directory junction or any other Windows reparse point (fix round 2, Minor 6): the
    sweep never enters or follows one. os.path.isjunction exists from Python 3.12; the lstat attribute covers older."""
    if os.path.islink(path):
        return True
    isjunction = getattr(os.path, "isjunction", None)
    if isjunction is not None and isjunction(path):
        return True
    try:
        st = os.lstat(path)
    except OSError:
        return False
    return bool(getattr(st, "st_file_attributes", 0) & FILE_ATTRIBUTE_REPARSE_POINT)


def remove_path(path):
    """Remove a file or a folder tree (fix round 1: the sweep's and put's removals). On Windows a PermissionError is
    tried again for about 5 s (RENAME_TRIES x RENAME_WAIT), the policy of _rename_folder and importer._rename: a scanner
    briefly holds a file it has just seen. A path already gone counts as removed; a denial that stays raises."""
    for attempt in range(RENAME_TRIES):
        try:
            if os.path.isdir(path) and not os.path.islink(path):
                shutil.rmtree(path)
            elif os.path.lexists(path):
                os.remove(path)
            return
        except FileNotFoundError:
            return
        except PermissionError:
            if os.name != "nt" or attempt == RENAME_TRIES - 1:
                raise
            time.sleep(RENAME_WAIT)


def _pin(path):
    return {"size": os.path.getsize(path), "sha256": _sha256(path)}


def _parallel_map(fn, items, max_workers=None):
    """Apply `fn` across `items` in order; run serially when one worker or item, else in a thread pool, raising the
    earliest failure in `items` order."""
    items = list(items)
    workers = HASH_WORKERS if max_workers is None else max_workers
    if workers < 1:
        raise ValueError("max_workers must be greater than 0")
    if workers == 1 or len(items) <= 1:
        return [fn(item) for item in items]
    with concurrent.futures.ThreadPoolExecutor(max_workers=min(workers, len(items))) as pool:
        futures = [pool.submit(fn, item) for item in items]
        return [f.result() for f in futures]


# ------------------------------------------------------------------------------------------------------------ the key
def _read_verified_content_id(engine_dir):
    """Return verified 64-hex `content_id` from sibling `<doa2u>/importer.json`, or None when absent/invalid."""
    parent = os.path.dirname(os.path.abspath(engine_dir))
    marker = os.path.join(parent, "importer.json")
    if not os.path.isfile(marker):
        return None
    try:
        with open(marker, encoding="utf-8") as f:
            data = json.load(f)
    except (OSError, ValueError):
        return None
    cid = data.get("content_id") if isinstance(data, dict) else None
    if isinstance(cid, str) and _KEY.match(cid.lower()):
        return cid.lower()
    return None


def _derived_template_names():
    try:
        from . import load_data
        return tuple(f["name"] for f in load_data("templates.json").get("files", ()) if "name" in f)
    except Exception:
        return ()


def engine_fingerprint(engine_dir, max_workers=None):
    """Fix round 1 (I1 ruling, over R1's two-file engine_hashes): the SHA-256 of the canonical JSON (no whitespace,
    ASCII) of the sorted list [relative path with /, size, SHA-256] of every file under <engine>/_internal, leaving out
    __pycache__ folders, *.pyc files and *.tmp* files (any case; OP-SDD39: a killed run's temp file). When sibling
    `<doa2u>/importer.json` holds a verified 64-hex `content_id`, hashes `content_id` plus `package.json`, `engine.zip`,
    and the derived template files in `_internal/data/` instead of walking all static Python runtime files."""
    internal = os.path.join(engine_dir, "_internal")
    for name in ENGINE_FILES:
        path = os.path.join(internal, name)
        if not os.path.isfile(path):
            raise FileNotFoundError(2, "not found in the editor engine folder", path)
    content_id = _read_verified_content_id(engine_dir)
    if content_id is not None:
        items = [(name, os.path.join(internal, name)) for name in ENGINE_FILES]
        data_dir = os.path.join(internal, "data")
        if os.path.isdir(data_dir):
            for tname in _derived_template_names():
                tpath = os.path.join(data_dir, tname)
                if os.path.isfile(tpath):
                    items.append((f"data/{tname}", tpath))
        for tpl_rel in ("templates", os.path.join("data", "templates")):
            tpl_root = os.path.join(internal, tpl_rel)
            if not os.path.isdir(tpl_root):
                continue
            for folder, dirs, files in os.walk(tpl_root):
                dirs[:] = [d for d in dirs if d != "__pycache__"]
                for name in files:
                    if name.endswith(".pyc") or fnmatch.fnmatchcase(name.lower(), "*.tmp*"):
                        continue
                    path = os.path.join(folder, name)
                    items.append((os.path.relpath(path, internal).replace(os.sep, "/"), path))
        items.sort(key=lambda item: item[0])
        rows = [["importer_content_id", content_id]]
        rows.extend(_parallel_map(lambda item: [item[0], os.path.getsize(item[1]), _sha256(item[1])], items,
                                  max_workers=max_workers))
        text = json.dumps(rows, separators=(",", ":"), ensure_ascii=True)
        return hashlib.sha256(text.encode("ascii")).hexdigest()
    items = []
    for folder, dirs, files in os.walk(internal):
        dirs[:] = [d for d in dirs if d != "__pycache__"]
        for name in files:
            # OP-SDD39 (final review B m4): *.tmp* is a writer's temp file (templates.py's <name>.tmp<pid>, left by a
            # killed run): never part of the engine, so a leftover cannot make every store entry miss
            if name.endswith(".pyc") or fnmatch.fnmatchcase(name.lower(), "*.tmp*"):
                continue
            path = os.path.join(folder, name)
            items.append((os.path.relpath(path, internal).replace(os.sep, "/"), path))
    items.sort(key=lambda item: item[0])
    rows = _parallel_map(lambda item: [item[0], os.path.getsize(item[1]), _sha256(item[1])], items,
                         max_workers=max_workers)
    text = json.dumps(rows, separators=(",", ":"), ensure_ascii=True)
    return hashlib.sha256(text.encode("ascii")).hexdigest()


def _resolve_ci(directory, name):
    return _find_entry_ci(directory, name.lower(), preferred=(name,)) or os.path.join(directory, name)


def _load_stat_cache(path):
    if not path or not os.path.isfile(path):
        return {}
    try:
        with open(path, encoding="utf-8") as f:
            data = json.load(f)
        return data if isinstance(data, dict) else {}
    except (OSError, ValueError):
        return {}


def _save_stat_cache(path, data):
    if not path:
        return
    try:
        os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
        tmp = "%s.tmp-%d-%s" % (path, os.getpid(), uuid.uuid4().hex[:8])
        with open(tmp, "w", encoding="utf-8") as f:
            json.dump(data, f, sort_keys=True)
        os.replace(tmp, path)
    except OSError:
        pass


def input_pins(xbe, game_dir, afs_folder, max_workers=None, *, stat_cache_path=None):
    """{name: {size, sha256}} of the restored DOA2U xbe, the DOA4 folder's default.xex, chrone.afs, chrtwo.afs and
    chrthree.afs (GAME_FILES), and the DOA2U datadvd.afs, datahdd.afs and datahdd2.afs (sources.AFS_FILES); names, not
    paths, so a moved folder keeps its entries. OSError when one cannot be read."""
    items = [("xbe", xbe)]
    items.extend((name, _resolve_ci(game_dir, name)) for name in GAME_FILES)
    items.extend((name, _resolve_ci(afs_folder, name)) for name in AFS_FILES)
    cached = _load_stat_cache(stat_cache_path) if stat_cache_path else {}

    def pin_one(item):
        key_name, path = item
        if stat_cache_path:
            st = os.stat(path)
            norm_path = os.path.normcase(os.path.abspath(path))
            rec = cached.get(norm_path)
            if (isinstance(rec, dict) and rec.get("size") == st.st_size
                    and rec.get("mtime_ns") == st.st_mtime_ns
                    and isinstance(rec.get("sha256"), str) and _KEY.match(rec["sha256"])):
                return key_name, {"size": st.st_size, "sha256": rec["sha256"]}, (norm_path, rec)
            digest = _sha256(path)
            new_rec = {"size": st.st_size, "mtime_ns": st.st_mtime_ns, "sha256": digest}
            return key_name, {"size": st.st_size, "sha256": digest}, (norm_path, new_rec)
        return key_name, _pin(path), None

    rows = _parallel_map(pin_one, items, max_workers=max_workers)
    result = {k: pin for k, pin, _ in rows}
    updated = {upd[0]: upd[1] for _, _, upd in rows if upd is not None}
    if stat_cache_path and updated:
        merged = dict(cached)
        merged.update(updated)
        _save_stat_cache(stat_cache_path, merged)
    return result


def command_hash(command):
    """The SHA-256 of the script a command prefix runs: its last element (python, -B[, -X ...], script)."""
    return _sha256(command[-1])


def alternate_command_hash(base_hash, alt_worker=None):
    """Fix 2b P6 (design D3): the command hash of a job whose asset is on data/alternate_assets.json, so its key covers
    both scripts it runs: the SHA-256 hex of "alternate/1:<SHA-256 of alt_worker.py>:<base_hash>", base_hash = the job's
    route's command_hash (never command_hash of the alternate prefix, which ends with the base word). alt_worker: the
    script's path, default the importer's alt_worker.py beside this module (convert.ALT_WORKER)."""
    if alt_worker is None:
        alt_worker = os.path.join(os.path.dirname(os.path.abspath(__file__)), "alt_worker.py")
    return hashlib.sha256(("alternate/1:%s:%s" % (_sha256(alt_worker), base_hash)).encode("ascii")).hexdigest()


def solid_command_hash(base_hash, solid_worker=None, alt_worker=None):
    """Fix 3 P4 (design D3): the command hash of a job whose asset is on data/solid_assets.json (every such asset is also
    on the alternate list, asserted by SolidWorkerTests.test_list_shape; solid_worker always composes with
    alt_worker), so its key covers the scripts it runs: the SHA-256 hex of
    "solid/1:<SHA-256 of solid_worker.py>:<SHA-256 of alt_worker.py>:<base_hash>", base_hash = the job's route's
    command_hash (never command_hash of the solid prefix, which ends with the base word). Like the alternate key it
    does not hash pivot_worker.py, whose _bootstrap every solid child runs (accepted by precedent; the SHA pin tests
    cover it). solid_worker / alt_worker: the scripts' paths, default the importer's own beside this module
    (convert.SOLID_WORKER, convert.ALT_WORKER)."""
    here = os.path.dirname(os.path.abspath(__file__))
    if solid_worker is None:
        solid_worker = os.path.join(here, "solid_worker.py")
    if alt_worker is None:
        alt_worker = os.path.join(here, "alt_worker.py")
    text = "solid/1:%s:%s:%s" % (_sha256(solid_worker), _sha256(alt_worker), base_hash)
    return hashlib.sha256(text.encode("ascii")).hexdigest()


def key(recipe, route, conversion_version, engine_hashes, input_pins, command_hash):
    """The SHA-256 hex of the six inputs (module docstring)."""
    payload = dict(format=FORMAT, recipe=recipe, route=route, conversion_version=conversion_version,
                   engine_hashes=engine_hashes, input_pins=input_pins, command_hash=command_hash)
    # Canonical serialisation: sorted keys at every level, no whitespace (separators "," and ":"), ASCII escapes, so
    # equal inputs give equal bytes whatever their dicts' insertion order or the platform.
    text = json.dumps(payload, sort_keys=True, separators=(",", ":"), ensure_ascii=True, allow_nan=False)
    return hashlib.sha256(text.encode("ascii")).hexdigest()


# ---------------------------------------------------------------------------------------------------------- the store
def _rel_parts(rel):
    parts = rel.split("/")
    if not rel or rel.startswith("/") or any(p in ("", ".", "..") or "\\" in p or ":" in p for p in parts):
        raise ValueError("not a plain relative output path: %r" % (rel,))
    return parts


class Store:
    """The reuse store at `root` (module docstring). Entries of different keys may be put from several threads."""

    def __init__(self, root):
        self.root = os.path.abspath(root)

    def is_empty(self):
        """Return True when the store folder does not exist or has no 64-hex key entries yet."""
        if not os.path.isdir(self.root):
            return True
        try:
            with os.scandir(self.root) as it:
                for entry in it:
                    if _KEY.match(entry.name) and entry.is_dir():
                        return False
        except OSError:
            return True
        return True

    def folder(self, key):
        if not isinstance(key, str) or not _KEY.match(key):
            raise ValueError("not a reuse key: %r" % (key,))
        return os.path.join(self.root, key)

    def get(self, key):
        """dict(outputs={rel: path in the store}, status, comparison, listed, note), or None when the entry is absent,
        does not parse, or any recorded output is missing or differs in size or SHA-256."""
        folder = self.folder(key)
        try:
            with open(os.path.join(folder, ENTRY), encoding="utf-8") as f:
                entry = json.load(f)
            if entry.get("format") != FORMAT or not isinstance(entry.get("outputs"), dict) or not entry["outputs"]:
                return None
            outputs = {}
            for rel, rec in sorted(entry["outputs"].items()):
                path = os.path.join(folder, *_rel_parts(rel))
                if not os.path.isfile(path) or os.path.getsize(path) != rec["size"] or _sha256(path) != rec["sha256"]:
                    return None
                outputs[rel] = path
        except (OSError, ValueError, KeyError, TypeError, AttributeError):
            return None
        return dict(outputs=outputs, status=entry.get("status"), comparison=entry.get("comparison"),
                    listed=entry.get("listed"), note=entry.get("note"))

    def put(self, key, outputs, **info):
        """Copy `outputs` ({rel: source path}) into <root>/<key>/ through a temp folder and a rename, with entry.json
        recording each copy's SHA-256 and size and `info` (status, comparison, listed, note). An entry already under
        the key (a damaged one: get gave None) is replaced. Returns what get() returns; OSError when a copy fails (no
        entry and no temp folder stay)."""
        dest = self.folder(key)
        os.makedirs(self.root, exist_ok=True)
        temp = os.path.join(self.root, ".tmp-%s-%s" % (key[:16], uuid.uuid4().hex[:8]))
        try:
            os.makedirs(temp)
            recorded = {}
            for rel, src in sorted(outputs.items()):
                dst = os.path.join(temp, *_rel_parts(rel))
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                _copy(src, dst)
                recorded[rel] = {"sha256": _sha256(dst), "size": os.path.getsize(dst)}
            with open(os.path.join(temp, ENTRY), "w", encoding="utf-8") as f:
                json.dump(dict(info, format=FORMAT, key=key, outputs=recorded), f, indent=1, sort_keys=True)
                f.write("\n")
            if os.path.lexists(dest):
                remove_path(dest)       # a damaged entry; fix round 1 (Minor 3): with the rename's retry
            _rename_folder(temp, dest)
        finally:
            if os.path.lexists(temp):
                shutil.rmtree(temp, ignore_errors=True)
        return dict(outputs={rel: os.path.join(dest, *_rel_parts(rel)) for rel in sorted(recorded)},
                    status=info.get("status"), comparison=info.get("comparison"), listed=info.get("listed"),
                    note=info.get("note"))


# -------------------------------------------------------------------------------------------------------- the cleanup
def clean_attempt(folder, outputs):
    """Remove every file under the attempt `folder` that is not one of `outputs` ({rel: path}, output_files()), then
    every folder left empty; returns the number of files removed. Only called for a converted attempt whose outputs
    are in the store (R3); a failed attempt is never passed here."""
    keep = {os.path.normcase(os.path.abspath(p)) for p in outputs.values()}
    removed = 0
    for d, dirs, files in os.walk(folder, topdown=False):
        for name in files:
            path = os.path.join(d, name)
            if os.path.normcase(os.path.abspath(path)) not in keep:
                remove_path(path)
                removed += 1
        for name in dirs:
            try:
                os.rmdir(os.path.join(d, name))
            except OSError:
                pass   # not empty: it holds a kept output
    return removed
