"""The conversion reuse store and the per-attempt cleanup (one-pick import Task 2; spec 4.7b, 4.7c and 11.2; plan-check
B1, S11, S12; controller rulings R1-R3). Standard library only; our code (MIT).

key(recipe, route, conversion_version, engine_hashes, input_pins, command_hash) is the SHA-256 hex of one conversion's
inputs:
  - recipe: the build_recipes record before recipe_input (no absolute path in it);
  - route: "editor" or "pivot" (B1: the two routes of one asset never share an entry);
  - conversion_version: data/version.json's (library_version is never in the key, spec 11.2);
  - engine_hashes: {"package.json", "engine.zip"} SHA-256 of the editor's _internal files;
  - input_pins: {"xbe", "default.xex", "chrtwo.afs", "datadvd.afs", "datahdd.afs", "datahdd2.afs"}: {"size", "sha256"},
    each file hashed once per run (input_pins(), called once by the importer);
  - command_hash: the SHA-256 of the script the route's command runs (the editor route's _internal/worker.py is a
    bootstrap into engine.zip, which engine_hashes covers; the pivot route's is our pivot_worker.py).
Store(root) keeps one folder per key, <root>/<key>/ (the import's root is <ud>/costumes_work/doa2u-reuse/), holding
copies of the outputs at their relative paths (runtime/<target>.tpr, .cat, doa2u-*.bin) and entry.json with each
output's SHA-256 and size plus the conversion's status, comparison, known-copy list and note. put() copies into a temp
folder and renames it into place; get() verifies every recorded file and returns None on any missing or changed one
(the recipe then converts and put() replaces the entry).
clean_attempt(folder, outputs) removes everything in a converted attempt folder except its outputs (Task 0's KEEP
list, np_runs/d2u2op/t0/RESULTS.md "Disk"; those are what output_files() names).
"""
import hashlib
import json
import os
import re
import shutil
import time
import uuid

from .sources import AFS_FILES

ENTRY = "entry.json"
FORMAT = 1
ENGINE_FILES = ("package.json", "engine.zip")          # in <engine>/_internal
GAME_FILES = ("default.xex", "chrtwo.afs")             # in the DOA4 folder
_KEY = re.compile(r"[0-9a-f]{64}\Z")
RENAME_TRIES, RENAME_WAIT = 20, 0.25    # as importer._rename: about 5 s for a scanner's brief hold (Windows only)


def _sha256(path):
    """Every hash this module takes (a test seam: the once-per-run count is read here)."""
    h = hashlib.sha256()
    with open(path, "rb") as f:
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


def _pin(path):
    return {"size": os.path.getsize(path), "sha256": _sha256(path)}


# ------------------------------------------------------------------------------------------------------------ the key
def engine_hashes(engine_dir):
    """{name: SHA-256} of the editor's _internal/package.json and _internal/engine.zip (OSError when one is missing)."""
    return {name: _sha256(os.path.join(engine_dir, "_internal", name)) for name in ENGINE_FILES}


def input_pins(xbe, game_dir, afs_folder):
    """{name: {size, sha256}} of the xbe, default.xex, chrtwo.afs and the three DOA2U AFS files; names, not paths, so a
    moved folder keeps its entries. OSError when one cannot be read."""
    out = {"xbe": _pin(xbe)}
    for name in GAME_FILES:
        out[name] = _pin(os.path.join(game_dir, name))
    for name in AFS_FILES:
        out[name] = _pin(os.path.join(afs_folder, name))
    return out


def command_hash(command):
    """The SHA-256 of the script a command prefix runs: its last element (python, -B[, -X ...], script)."""
    return _sha256(command[-1])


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
                shutil.rmtree(dest)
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
                os.remove(path)
                removed += 1
        for name in dirs:
            try:
                os.rmdir(os.path.join(d, name))
            except OSError:
                pass   # not empty: it holds a kept output
    return removed
