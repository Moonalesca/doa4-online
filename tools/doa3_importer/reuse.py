"""Content-addressed conversion reuse store and per-attempt cleanup for DOA3. Standard library only."""
import concurrent.futures
import fnmatch
import hashlib
import json
import os
import re
import shutil
import time
import uuid

from . import sources

ENTRY = "entry.json"
FORMAT = 1
ENGINE_FILES = ("package.json", "engine.zip")
GAME_FILES = ("default.xex", "chrone.afs", "chrtwo.afs", "chrthree.afs")
DOA3_FILES = (sources.AFS_FILE,)
SCRIPT = os.path.abspath(os.path.join(os.path.dirname(__file__), "doa3_worker.py"))
_HELPER_DEPS = ("doa3_native.py", "doa3_formats.py", "sources.py")
_VOLATILE_RECIPE_KEYS = ("game_directory", "source_directory", "source_executable")
_KEY = re.compile(r"[0-9a-f]{64}\Z")
RENAME_TRIES, RENAME_WAIT = 20, 0.25
HASH_WORKERS = min(16, os.cpu_count() or 1)
FILE_ATTRIBUTE_REPARSE_POINT = 0x400
_FILE_DIGEST = getattr(hashlib, "file_digest", None)


def _sha256(path):
    """Stream-hash a regular file as lowercase SHA-256 hex."""
    with open(path, "rb") as f:
        if _FILE_DIGEST is not None:
            return _FILE_DIGEST(f, "sha256").hexdigest()
        h = hashlib.sha256()
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
        return h.hexdigest()


def _copy(src, dst):
    """Copy a regular file into the store (test seam)."""
    shutil.copyfile(src, dst)


def _rename_folder(src, dst):
    """Atomically rename `src` to `dst`, retrying brief Windows `PermissionError` holds."""
    for attempt in range(RENAME_TRIES):
        try:
            os.rename(src, dst)
            return
        except PermissionError:
            if os.name != "nt" or attempt == RENAME_TRIES - 1:
                raise
            time.sleep(RENAME_WAIT)


def is_link_or_junction(path):
    """True for a symbolic link, Windows directory junction, or other reparse point."""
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
    """Remove a file or directory tree (without traversing junctions), retrying Windows holds."""
    for attempt in range(RENAME_TRIES):
        try:
            if os.path.isdir(path) and not is_link_or_junction(path):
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
    """Apply `fn` across `items` in order, threading when multiple items and workers exist."""
    items = list(items)
    workers = HASH_WORKERS if max_workers is None else max_workers
    if workers < 1:
        raise ValueError("max_workers must be greater than 0")
    if workers == 1 or len(items) <= 1:
        return [fn(item) for item in items]
    with concurrent.futures.ThreadPoolExecutor(max_workers=min(workers, len(items))) as pool:
        futures = [pool.submit(fn, item) for item in items]
        return [f.result() for f in futures]


def _read_verified_content_id(engine_dir):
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
        tpath = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "doa2u_importer", "data", "templates.json")
        with open(tpath, encoding="utf-8") as f:
            return tuple(entry["name"] for entry in json.load(f).get("files", ()) if "name" in entry)
    except Exception:
        return ()


def engine_fingerprint(engine_dir, max_workers=None):
    """Return SHA-256 hex digest over sorted `[rel, size, sha256]` of `<engine>/_internal` (or verified content_id +
    derived templates in `_internal/data/` when sibling `importer.json` is present)."""
    internal = os.path.join(os.path.abspath(engine_dir), "_internal")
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
                dirs[:] = [d for d in dirs if d != "__pycache__" and not fnmatch.fnmatchcase(d.lower(), "*.tmp*")]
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
        dirs[:] = [d for d in dirs if d != "__pycache__" and not fnmatch.fnmatchcase(d.lower(), "*.tmp*")]
        for name in files:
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
    return sources._find_entry_ci(directory, name.lower(), preferred=(name,)) or os.path.join(directory, name)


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


def input_pins(xbe, game_dir, doa3_folder, max_workers=None, *, stat_cache_path=None):
    """Return `{name: {"size", "sha256"}}` of restored DOA3 XBE, DOA4 files, and DOA3 AFS archive."""
    items = [("xbe", os.path.abspath(xbe))]
    gdir = os.path.abspath(game_dir)
    ddir = os.path.abspath(doa3_folder)
    items.extend((name, _resolve_ci(gdir, name)) for name in GAME_FILES)
    items.extend((name, _resolve_ci(ddir, name)) for name in DOA3_FILES)
    missing = [path for _, path in items if not os.path.isfile(path)]
    if missing:
        raise FileNotFoundError(f"Missing required input file(s): {', '.join(missing)}")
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
    """Hash the worker script in `command` (ignoring trailing `--flags`) plus DOA3 helper modules."""
    args = list(command)
    while len(args) > 1 and str(args[-1]).startswith("-"):
        args.pop()
    script = os.path.abspath(str(args[-1]))
    if os.path.normcase(script) == os.path.normcase(SCRIPT):
        base = os.path.dirname(SCRIPT)
        payload = {
            "worker": _sha256(SCRIPT),
            "helpers": {name: _sha256(os.path.join(base, name)) for name in _HELPER_DEPS},
        }
        text = json.dumps(payload, sort_keys=True, separators=(",", ":"), ensure_ascii=True)
        return hashlib.sha256(text.encode("ascii")).hexdigest()
    return _sha256(script)


def _canonical_recipe(recipe):
    out = dict(recipe)
    for k in _VOLATILE_RECIPE_KEYS:
        out.pop(k, None)
    return out


def key(recipe, route, conversion_version, engine_hashes, input_pins, command_hash):
    """Compute canonical SHA-256 reuse key across recipe, route, conversion_version, engine, inputs, and command."""
    payload = dict(
        format=FORMAT,
        recipe=_canonical_recipe(recipe),
        route=route,
        conversion_version=conversion_version,
        engine_hashes=engine_hashes,
        input_pins=input_pins,
        command_hash=command_hash,
    )
    text = json.dumps(payload, sort_keys=True, separators=(",", ":"), ensure_ascii=True, allow_nan=False)
    return hashlib.sha256(text.encode("ascii")).hexdigest()


def _rel_parts(rel):
    parts = rel.split("/")
    if not rel or rel.startswith("/") or any(p in ("", ".", "..") or "\\" in p or ":" in p for p in parts):
        raise ValueError("not a plain relative output path: %r" % (rel,))
    return parts


class Store:
    """Content-addressed reuse store `<root>/<key>/` holding verified outputs and `entry.json`."""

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
        """Return `dict(outputs={rel: path_in_store}, status, comparison, listed, note)` or None on miss/corruption."""
        folder = self.folder(key)
        try:
            with open(os.path.join(folder, ENTRY), encoding="utf-8") as f:
                entry = json.load(f)
            if entry.get("format") != FORMAT or not isinstance(entry.get("outputs"), dict) or not entry["outputs"]:
                return None
            outputs = {}
            for rel, rec in sorted(entry["outputs"].items()):
                path = os.path.join(folder, *_rel_parts(rel))
                if (
                    is_link_or_junction(path)
                    or not os.path.isfile(path)
                    or os.path.getsize(path) != rec["size"]
                    or _sha256(path) != rec["sha256"]
                ):
                    return None
                outputs[rel] = path
        except (OSError, ValueError, KeyError, TypeError, AttributeError):
            return None
        return dict(
            outputs=outputs,
            status=entry.get("status"),
            comparison=entry.get("comparison"),
            listed=entry.get("listed"),
            note=entry.get("note"),
        )

    def put(self, key, outputs, **info):
        """Atomically store `{rel: src_path}` outputs with size + SHA-256 verification and `entry.json`."""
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
                remove_path(dest)
            _rename_folder(temp, dest)
        finally:
            if os.path.lexists(temp):
                shutil.rmtree(temp, ignore_errors=True)
        return dict(
            outputs={rel: os.path.join(dest, *_rel_parts(rel)) for rel in sorted(recorded)},
            status=info.get("status"),
            comparison=info.get("comparison"),
            listed=info.get("listed"),
            note=info.get("note"),
        )


def clean_attempt(folder, outputs):
    """Remove every file under `folder` except those in `outputs` (`{rel: path}`), then remove empty dirs."""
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
                pass
    return removed
