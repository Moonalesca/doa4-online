"""Content-addressed conversion reuse store and input/worker fingerprinting for DOA3.

Keys each conversion by DOA3 worker/native/format script hashes, read-only engine
package/zip digests, DOA3 source folder (`loadfile.afs` + `Default.xbe`) + DOA4 game
archive digests, route (`editor` or `pivot`), and canonicalized recipe fields.
"""
from concurrent.futures import ThreadPoolExecutor
import fnmatch
import hashlib
import json
import os
import shutil
import stat
import threading

from . import sources

KEY_VERSION = 1
ENGINE_FILES = ("package.json", "engine.zip")
GAME_FILES = ("default.xex", "chrone.afs", "chrtwo.afs", "chrthree.afs")
DOA3_FILES = (sources.AFS_FILE,)
RUNTIME_REQUIRED = ("doa2u-surface.bin", "package.json")
SCRIPT = os.path.abspath(os.path.join(os.path.dirname(__file__), "doa3_worker.py"))
_HELPER_DEPS = ("doa3_native.py", "doa3_formats.py")
_VOLATILE_RECIPE_KEYS = ("game_directory", "source_directory", "source_executable")
_BUF = 1 << 20


def _sha256(path):
    """Stream-hash a regular file as lowercase SHA-256 hex."""
    h = hashlib.sha256()
    with open(path, "rb") as stream:
        while True:
            chunk = stream.read(_BUF)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()


def _hash_map(items, max_workers=None):
    """Hash `(key, path)` entries cleanly, threading when multiple files exist."""
    pairs = list(items)
    if not pairs:
        return {}
    workers = min(max_workers or len(pairs), len(pairs), 8)
    if workers <= 1:
        return {k: _sha256(p) for k, p in pairs}
    with ThreadPoolExecutor(max_workers=workers) as pool:
        futs = {k: pool.submit(_sha256, p) for k, p in pairs}
        return {k: fut.result() for k, fut in futs.items()}


def is_link_or_junction(path):
    """Return True if `path` is a symlink or Windows NTFS reparse point / junction."""
    try:
        st = os.lstat(path)
    except OSError:
        return False
    if stat.S_ISLNK(st.st_mode):
        return True
    reparse = getattr(stat, "FILE_ATTRIBUTE_REPARSE_POINT", 0)
    attrs = getattr(st, "st_file_attributes", 0)
    return bool(reparse and (attrs & reparse))


def remove_path(path):
    """Remove a file, symlink/junction, or directory tree without traversing junctions."""
    if not os.path.lexists(path):
        return
    if is_link_or_junction(path) or not os.path.isdir(path):
        try:
            os.chmod(path, 0o666)
        except OSError:
            pass
        if os.path.isdir(path):
            os.rmdir(path)
        else:
            os.unlink(path)
        return
    for name in os.listdir(path):
        remove_path(os.path.join(path, name))
    try:
        os.chmod(path, 0o777)
    except OSError:
        pass
    os.rmdir(path)


def clean_attempt(path):
    """Ensure `path` does not exist prior to a fresh worker attempt."""
    if os.path.lexists(path):
        remove_path(path)


def engine_fingerprint(engine_dir, max_workers=None):
    """Digest the read-only conversion engine (`_internal/package.json`, `engine.zip`, internal files)."""
    root = os.path.abspath(engine_dir)
    internal = os.path.join(root, "_internal")
    for name in ENGINE_FILES:
        path = os.path.join(internal, name)
        if not os.path.isfile(path):
            raise FileNotFoundError(f"Engine bundle missing _internal/{name} in {root}")

    items = []
    for cur, dirs, files in os.walk(internal):
        dirs[:] = sorted(d for d in dirs if d != "__pycache__" and not fnmatch.fnmatchcase(d.lower(), "*.tmp*"))
        for fname in sorted(files):
            if fname.endswith(".pyc") or fnmatch.fnmatchcase(fname.lower(), "*.tmp*"):
                continue
            full = os.path.join(cur, fname)
            rel = os.path.relpath(full, internal).replace("\\", "/")
            items.append((rel, full))
    return _hash_map(items, max_workers=max_workers)


def input_pins(xbe, game_dir, doa3_folder, max_workers=None):
    """Hash DOA3 `Default.xbe` + `loadfile.afs` and DOA4 game files."""
    items = [("xbe", os.path.abspath(xbe))]
    gdir = os.path.abspath(game_dir)
    ddir = os.path.abspath(doa3_folder)
    for name in GAME_FILES:
        items.append((name, os.path.join(gdir, name)))
    for name in DOA3_FILES:
        items.append((name, os.path.join(ddir, name)))
    missing = [path for _, path in items if not os.path.isfile(path)]
    if missing:
        raise FileNotFoundError(f"Missing required input file(s): {', '.join(missing)}")
    return _hash_map(items, max_workers=max_workers)


def command_hash(command):
    """Hash worker script, ignoring trailing CLI option flags such as `--pivot`.

    When targeting `doa3_worker.py`, also folds in `doa3_native.py` and `doa3_formats.py`
    so shim or parser updates invalidate previously cached conversions.
    """
    args = list(command)
    while len(args) > 1 and str(args[-1]).startswith("-"):
        args.pop()
    script = os.path.abspath(str(args[-1]))
    if os.path.normcase(script) == os.path.normcase(SCRIPT):
        base = os.path.dirname(SCRIPT)
        payload = {
            "worker": _sha256(SCRIPT),
            "helpers": {
                name: _sha256(os.path.join(base, name))
                for name in _HELPER_DEPS
            },
        }
        raw = json.dumps(payload, sort_keys=True, separators=(",", ":")).encode("utf-8")
        return hashlib.sha256(raw).hexdigest()
    return _sha256(script)


def _canonical_recipe(recipe):
    out = dict(recipe)
    for key_name in _VOLATILE_RECIPE_KEYS:
        out.pop(key_name, None)
    return out


def key(recipe, *, route, engine_pins, game_pins, cmd_hash):
    """Compute a deterministic content-addressed reuse key hex digest."""
    payload = {
        "version": KEY_VERSION,
        "route": route,
        "engine": engine_pins,
        "game": game_pins,
        "command": cmd_hash,
        "recipe": _canonical_recipe(recipe),
    }
    blob = json.dumps(payload, sort_keys=True, separators=(",", ":")).encode("utf-8")
    return hashlib.sha256(blob).hexdigest()


class Store:
    """Thread-safe on-disk reuse cache storing verified conversion `runtime/` trees."""

    def __init__(self, root):
        self.root = os.path.abspath(root)
        os.makedirs(self.root, exist_ok=True)
        self._lock = threading.Lock()

    def entry_dir(self, key_hex):
        return os.path.join(self.root, key_hex)

    def _valid_runtime(self, runtime_dir, target_asset):
        if not os.path.isdir(runtime_dir) or is_link_or_junction(runtime_dir):
            return False
        required = (f"{target_asset}.tpr", f"{target_asset}.cat", *RUNTIME_REQUIRED)
        for name in required:
            p = os.path.join(runtime_dir, name)
            if is_link_or_junction(p) or not os.path.isfile(p) or os.path.getsize(p) <= 0:
                return False
        try:
            with open(os.path.join(runtime_dir, "package.json"), "r", encoding="utf-8") as fh:
                json.loads(fh.read())
        except Exception:
            return False
        return True

    def get(self, key_hex, target_asset, dest_dir):
        """Materialize a valid cached `runtime/` directory into `dest_dir`, or return None."""
        entry = self.entry_dir(key_hex)
        meta_path = os.path.join(entry, "entry.json")
        cached_rt = os.path.join(entry, "runtime")
        with self._lock:
            if not os.path.isfile(meta_path) or not self._valid_runtime(cached_rt, target_asset):
                return None
            try:
                with open(meta_path, "r", encoding="utf-8") as fh:
                    meta = json.loads(fh.read())
            except Exception:
                return None
            dest_rt = os.path.join(dest_dir, "runtime")
            clean_attempt(dest_rt)
            os.makedirs(dest_rt, exist_ok=True)
            for name in sorted(os.listdir(cached_rt)):
                src = os.path.join(cached_rt, name)
                if is_link_or_junction(src) or not os.path.isfile(src):
                    continue
                shutil.copy2(src, os.path.join(dest_rt, name))
            if not self._valid_runtime(dest_rt, target_asset):
                clean_attempt(dest_dir)
                return None
            return meta

    def put(self, key_hex, attempt_dir, target_asset, metadata=None):
        """Verify and atomically publish `attempt_dir/runtime` into the reuse store."""
        src_rt = os.path.join(attempt_dir, "runtime")
        if not self._valid_runtime(src_rt, target_asset):
            return False
        entry = self.entry_dir(key_hex)
        stage = os.path.join(self.root, f".tmp_{key_hex}_{os.getpid()}_{threading.get_ident()}")
        with self._lock:
            if os.path.isfile(os.path.join(entry, "entry.json")) and self._valid_runtime(os.path.join(entry, "runtime"), target_asset):
                return True
            clean_attempt(stage)
            stage_rt = os.path.join(stage, "runtime")
            os.makedirs(stage_rt, exist_ok=True)
            for name in sorted(os.listdir(src_rt)):
                src = os.path.join(src_rt, name)
                if is_link_or_junction(src) or not os.path.isfile(src):
                    continue
                shutil.copy2(src, os.path.join(stage_rt, name))
            meta = {"key": key_hex, "target_asset": target_asset}
            if metadata:
                meta.update(metadata)
            with open(os.path.join(stage, "entry.json"), "w", encoding="utf-8") as fh:
                json.dump(meta, fh, indent=2, sort_keys=True)
                fh.write("\n")
            clean_attempt(entry)
            os.replace(stage, entry)
        return True
