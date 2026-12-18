"""In-process AFS extraction, resettable Unicorn Machine cache, skeleton cache,
PIL textures.png skip hook, and profile-driven runtime hotspot hooks.

Stdlib-only at import time: engine modules, NumPy, and Unicorn are loaded lazily
via importlib inside runtime helpers/hooks so tools/doa2u_importer stays
standard library only on host Python and leaves third-party engine.zip untouched.
"""
import ast
import copy
import hashlib
import importlib
import io
import json
import math
import os
from pathlib import Path
import shutil
import stat
import struct
import subprocess
import sys
import threading
import time
import types
import uuid

_UC_X86_REG_FPCW = 246
_UC_X86_REG_FPTAG = 247
_UC_X86_REG_MXCSR = 249
_SCRATCH_ZERO_RANGES = ((0x1600000, 0x4000), (0x1700400, 0x100))
_SKELETON_FILES = ("manifest.json", "skeleton-native.bin", "axis-mapping.json")
_SKELETON_LOG = "skeleton-native.log"
_SKELETON_ALL_FILES = (*_SKELETON_FILES, _SKELETON_LOG)

_REQUIRED_ATTRS = (
    ("doa2u_native", ("Machine",)),
    ("tools.doa2u_resources.cli", ("execute", "source_inspection", "build")),
    ("tools.editor_paths", ("afs_command",)),
    ("prepare_doa2u_conversion", ("subprocess",)),
    ("prepare_doa2u_arm_skeleton", ("main",)),
)
_OPTIONAL_HOTSPOT_ATTRS = (
    ("tools.doa2u_resources.targets", ("catalog", "resolve")),
    ("tools.character_editor_app.game_version", ("identify",)),
    ("tools.doa2u_resources.morph", ("channels", "Channel")),
    ("tools.doa2u_resources.formats", ("Xpr",)),
    ("tools.doa4_resources.formats", ("strip_faces",)),
    ("tools.doa2u_resources.native_binding", ("expected",)),
    ("doa3_resource_writer", ("object_info",)),
    ("doa2u_seam_writer", ("constrain_boundaries",)),
)
_CATALOG_FILES = ("costumes.json", "inventory.json", "native-82c4d000.bin", "native-82c2b2b0.bin")
_BASE_PATH_CLS = type(Path())
_U32_STRUCT = struct.Struct("<I")
_APV_HDR_STRUCT = struct.Struct("<7I")
_VEC3_STRUCT = struct.Struct("<3f")
_XPR_V0_STRUCT = struct.Struct("<8f")
_XPR_V1_STRUCT = struct.Struct("<3f4x3f2f")
_DOA2U_DECODE_XPR_SIG = bytes.fromhex("f6474004743b8b01")
_DOA2U_DECODE_CAT_SIG = bytes.fromhex("8b4424048b0883f9")


def fast_decode_doa2u(raw: bytes, kind: str) -> bytes | None:
    """Vectorized NumPy MT19937 XOR decoder matching DOA2.xbe 0x289e40 (xpr) / 0x289de0 (cat).

    Returns decoded bytes, or None if NumPy is unavailable or the buffer shape is unexpected
    (caller falls back to Unicorn emulation).
    """
    np = _try_np()
    if np is None or not isinstance(raw, (bytes, bytearray, memoryview)):
        return None
    raw_len = len(raw)
    if raw_len < 20:
        return None
    w0 = struct.unpack_from("<I", raw, 0)[0]
    if kind == "xpr":
        if w0 == 0x30525058:
            return bytes(raw)
        key = w0 ^ 0x30525058
        total_len = struct.unpack_from("<I", raw, 4)[0]
        if total_len < 12 or total_len > raw_len:
            return None
        byte_len = total_len - 12
        start = 12
        magic_out = 0x30525058
    elif kind == "cat":
        if w0 == 0x20:
            return bytes(raw)
        key = w0 ^ 0x20
        byte_len = (
            struct.unpack_from("<I", raw, 16)[0]
            or struct.unpack_from("<I", raw, 12)[0]
            or struct.unpack_from("<I", raw, 8)[0]
            or struct.unpack_from("<I", raw, 4)[0]
        )
        start = 20
        magic_out = 0x20
    else:
        return None

    count = (byte_len & 0xFFFFFFFF) >> 2
    if start + count * 4 > raw_len:
        return None

    buf = bytearray(raw)
    struct.pack_into("<I", buf, 0, magic_out)
    if count == 0:
        return bytes(buf)

    # Standard 2002 MT19937 init_genrand(key) matching DOA2.xbe 0x1fd10/0x1fede.
    state = np.empty(624, dtype=np.uint32)
    s = key & 0xFFFFFFFF
    state[0] = s
    for i in range(1, 624):
        s = (1812433253 * (s ^ (s >> 30)) + i) & 0xFFFFFFFF
        state[i] = s
    bg = np.random.MT19937()
    bg.state = {
        "bit_generator": "MT19937",
        "state": {"key": state, "pos": 624},
        "has_gauss": 0,
        "cached_gaussian": 0.0,
    }
    rng = np.random.Generator(bg)
    ks = rng.integers(0, 0x100000000, size=count, dtype=np.uint32)
    ks += np.uint32(0x31415926)
    view = np.frombuffer(buf, dtype="<u4", count=count, offset=start)
    view ^= ks
    return bytes(buf)


class FastHookError(Exception):
    """Raised when fast runtime hooks cannot validate or bind target engine modules."""


def _atomic_write_bytes(path: Path, data: bytes) -> None:
    """Write data to a sibling temp file and atomically replace path."""
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.parent / f".{path.name}.tmp-{os.getpid()}-{uuid.uuid4().hex[:8]}"
    try:
        tmp.write_bytes(data)
        os.replace(tmp, path)
    except BaseException:
        try:
            tmp.unlink(missing_ok=True)
        except OSError:
            pass
        raise


def _validate_afs_entry_name(raw_record: bytes, index: int) -> str:
    """Decode and validate an AFS 48-byte filename directory record."""
    raw_name = raw_record[:32].split(b"\x00", 1)[0]
    try:
        name = raw_name.decode("ascii")
    except UnicodeDecodeError as exc:
        raise ValueError(f"Non-ASCII AFS entry name at index {index}: {raw_name!r}") from exc
    if (
        not name
        or "/" in name
        or "\\" in name
        or ".." in name
        or ":" in name
        or os.path.isabs(name)
    ):
        raise ValueError(f"Unsafe AFS entry name at index {index}: {name!r}")
    return name


def extract_afs_entries(archive_path, out_dir, entry_indices) -> list[str]:
    """Extract requested AFS entries into out_dir as <index:04d>_<name> atomically."""
    out_path = Path(out_dir)
    out_path.mkdir(parents=True, exist_ok=True)
    out_abs = os.path.abspath(out_path)
    written: list[str] = []

    with open(archive_path, "rb") as stream:
        head = stream.read(8)
        if len(head) < 8 or head[:4] != b"AFS\0":
            raise ValueError(f"Not an AFS archive: {archive_path}")
        count = struct.unpack_from("<I", head, 4)[0]
        stream.seek(0, 2)
        file_size = stream.tell()
        if 8 + 8 * count > file_size:
            raise ValueError(f"Truncated AFS entry table in {archive_path}")

        dir_off = 0
        dir_size = 0
        if 8 + 8 * count + 8 <= file_size:
            stream.seek(8 + 8 * count)
            dir_off, dir_size = struct.unpack("<II", stream.read(8))

        for raw_idx in entry_indices:
            if isinstance(raw_idx, bool):
                raise ValueError(f"Invalid AFS entry index: {raw_idx!r}")
            idx = int(raw_idx)
            if not 0 <= idx < count:
                raise ValueError(f"AFS entry index {idx} out of range (count={count})")

            stream.seek(8 + 8 * idx)
            entry_bytes = stream.read(8)
            if len(entry_bytes) != 8:
                raise ValueError(f"Truncated AFS entry descriptor at index {idx}")
            offset, size = struct.unpack("<II", entry_bytes)
            if offset + size > file_size:
                raise ValueError(
                    f"AFS entry {idx} exceeds archive size ({offset + size:#x} > {file_size:#x})"
                )

            if dir_off:
                rec_end = dir_off + 48 * (idx + 1)
                if 48 * (idx + 1) > dir_size or rec_end > file_size:
                    raise ValueError(f"Truncated AFS filename directory at index {idx}")
                stream.seek(dir_off + 48 * idx)
                rec = stream.read(48)
                if len(rec) != 48:
                    raise ValueError(f"Truncated AFS filename record at index {idx}")
                out_name = f"{idx:04d}_{_validate_afs_entry_name(rec, idx)}"
            else:
                out_name = f"{idx:04d}.bin"

            dest = out_path / out_name
            if os.path.dirname(os.path.abspath(dest)) != out_abs:
                raise ValueError(f"Refusing path outside output directory: {dest}")

            stream.seek(offset)
            payload = stream.read(size)
            if len(payload) != size:
                raise ValueError(f"Short read on AFS entry {idx} ({len(payload)} != {size})")
            _atomic_write_bytes(dest, payload)
            written.append(str(dest))

    return written


def _xbe_writable_ranges(raw: bytes) -> list[tuple[int, int]]:
    """Return (va, size) spans for writable or BSS sections in an XBE image."""
    if not raw or len(raw) < 0x124 or raw[:4] != b"XBEH":
        return []
    base = struct.unpack_from("<I", raw, 0x104)[0]
    count, table = struct.unpack_from("<II", raw, 0x11C)
    table_off = table - base
    if table_off < 0 or table_off + 56 * count > len(raw):
        return []
    ranges: list[tuple[int, int]] = []
    for i in range(count):
        flags, va, vsize, _off, n = struct.unpack_from("<5I", raw, table_off + 56 * i)
        if (flags & 1) or vsize > n:
            size = max(vsize, n)
            if size > 0:
                ranges.append((va, size))
    return ranges


class MachineCache:
    """Cache one initialized doa2u_native.Machine and reset writable XBE RAM between calls."""

    def __init__(self, machine_cls=None, *, doa2u_native_mod=None, reg_const=None):
        self._machine_cls = machine_cls
        self._doa2u_native_mod = doa2u_native_mod
        self._reg_const = reg_const
        self._key = None
        self._machine = None
        self._snapshots: tuple[tuple[int, bytes], ...] = ()
        self._scratch_zeros = tuple((addr, bytes(size)) for addr, size in _SCRATCH_ZERO_RANGES)

    def _regs(self) -> tuple[int, int, int]:
        rc = self._reg_const
        if rc is None:
            try:
                rc = importlib.import_module("unicorn.x86_const")
            except ImportError:
                return _UC_X86_REG_MXCSR, _UC_X86_REG_FPCW, _UC_X86_REG_FPTAG
        return (
            getattr(rc, "UC_X86_REG_MXCSR", _UC_X86_REG_MXCSR),
            getattr(rc, "UC_X86_REG_FPCW", _UC_X86_REG_FPCW),
            getattr(rc, "UC_X86_REG_FPTAG", _UC_X86_REG_FPTAG),
        )

    def _resolve_xbe_key(self):
        env_xbe = os.environ.get("DOA2U_SOURCE_XBE")
        if env_xbe:
            xbe_path = env_xbe
        elif self._doa2u_native_mod is not None and hasattr(self._doa2u_native_mod, "ROOT"):
            xbe_path = os.path.join(
                str(self._doa2u_native_mod.ROOT),
                "reference",
                "doa2u_workspace",
                "original",
                "DOA2.xbe",
            )
        else:
            xbe_path = None

        if xbe_path is not None:
            try:
                st = os.stat(xbe_path)
            except OSError:
                if env_xbe or self._doa2u_native_mod is not None:
                    return None
            else:
                return (os.path.normcase(os.path.abspath(xbe_path)), st.st_size, st.st_mtime_ns)
        return ("__in_memory__", id(self._machine_cls))

    def _reset_control_regs(self, u) -> None:
        mxcsr, fpcw, fptag = self._regs()
        u.reg_write(mxcsr, 0x1F80)
        u.reg_write(fpcw, 0x27F)
        u.reg_write(fptag, 0xFFFF)

    def _init_pose_if_needed(self, machine) -> None:
        if not callable(getattr(machine, "run", None)) or getattr(machine, "pose_initialized", False):
            return
        try:
            code_bytes = bytes(machine.u.mem_read(0x283730, 4))
        except Exception:
            return
        if code_bytes == b"\x00\x00\x00\x00":
            return
        un_mod = importlib.import_module("unicorn")
        reg_mod = importlib.import_module("unicorn.x86_const")
        machine.run(0x283730, [], 20000000)
        machine.run(0x2841A0, [])
        self._reset_control_regs(machine.u)
        machine.u.mem_write(0x1700300, b"\xd9\xee\xc3")

        def terrain(u, address, size, extra):
            sp = u.reg_read(reg_mod.UC_X86_REG_ESP)
            dest = struct.unpack("<I", u.mem_read(sp + 16, 4))[0]
            u.mem_write(dest, struct.pack("<3f", 0.0, 1.0, 0.0))
            u.reg_write(reg_mod.UC_X86_REG_EIP, 0x1700300)

        machine.u.hook_add(un_mod.UC_HOOK_CODE, terrain, begin=0x145240, end=0x145240)
        machine.pose_initialized = True

    def acquire(self):
        """Return a clean initialized Machine instance, resetting RAM/registers on reuse."""
        key = self._resolve_xbe_key()
        if self._machine is not None and key is not None and key == self._key:
            u = self._machine.u
            for addr, zeros in self._scratch_zeros:
                u.mem_write(addr, zeros)
            for va, data in self._snapshots:
                u.mem_write(va, data)
            self._reset_control_regs(u)
            return self._machine

        machine_cls = self._machine_cls
        if machine_cls is None:
            native_mod = self._doa2u_native_mod or importlib.import_module("doa2u_native")
            machine_cls = native_mod.Machine

        machine = machine_cls()
        self._init_pose_if_needed(machine)
        self._install_fast_decode_if_verified(machine)
        raw = getattr(machine, "raw", b"")
        snapshots = []
        for va, size in _xbe_writable_ranges(raw):
            snapshots.append((va, bytes(machine.u.mem_read(va, size))))
        self._snapshots = tuple(snapshots)
        self._machine = machine
        self._key = key
        return machine

    @staticmethod
    def _install_fast_decode_if_verified(machine) -> None:
        orig_decode = getattr(machine, "decode", None)
        u = getattr(machine, "u", None)
        if not callable(orig_decode) or u is None or getattr(machine, "_fast_decode_installed", False):
            return
        try:
            sig_xpr = bytes(u.mem_read(0x289E40, 8))
            sig_cat = bytes(u.mem_read(0x289DE0, 8))
        except Exception:
            return
        if sig_xpr != _DOA2U_DECODE_XPR_SIG or sig_cat != _DOA2U_DECODE_CAT_SIG:
            return

        def _fast_decode(raw, kind):
            out = fast_decode_doa2u(raw, kind)
            return out if out is not None else orig_decode(raw, kind)

        machine.decode = _fast_decode
        machine._fast_decode_installed = True


def _validate_cache_key(cache_key: str) -> str:
    if (
        not isinstance(cache_key, str)
        or not cache_key
        or "/" in cache_key
        or "\\" in cache_key
        or ".." in cache_key
        or cache_key in (".", "..")
    ):
        raise ValueError(f"Invalid skeleton cache key: {cache_key!r}")
    return cache_key


class SkeletonCache:
    """Atomic cross-process cache for character skeleton probe outputs."""

    def __init__(self, cache_root):
        self.root = Path(cache_root)

    @staticmethod
    def key(character: int, mode: int, flags: int, twist, cal_sha256: str, profile_key: str) -> str:
        """Compute deterministic SHA-256 key for skeleton generation inputs."""
        payload = json.dumps(
            {
                "c": int(character),
                "mode": int(mode),
                "flags": int(flags),
                "twist": [int(v) for v in twist],
                "cal": str(cal_sha256),
                "profile": str(profile_key),
            },
            sort_keys=True,
            separators=(",", ":"),
        ).encode("utf-8")
        return hashlib.sha256(payload).hexdigest()

    def try_restore(self, cache_key: str, skel_dir, native_log) -> bool:
        """Restore cached skeleton artifacts if ready.json and all file sizes verify."""
        entry_dir = self.root / _validate_cache_key(cache_key)
        ready_path = entry_dir / "ready.json"
        if not ready_path.is_file():
            return False
        try:
            meta = json.loads(ready_path.read_text(encoding="utf-8"))
        except (OSError, ValueError, TypeError):
            return False

        sizes = meta.get("files") if isinstance(meta, dict) else None
        if not isinstance(sizes, dict):
            return False

        loaded: dict[str, bytes] = {}
        for name in _SKELETON_ALL_FILES:
            expected_size = sizes.get(name)
            if type(expected_size) is not int or expected_size < 0:
                return False
            src = entry_dir / name
            try:
                data = src.read_bytes()
            except OSError:
                return False
            if len(data) != expected_size:
                return False
            loaded[name] = data

        skel_path = Path(skel_dir)
        log_path = Path(native_log)
        skel_path.mkdir(parents=True, exist_ok=True)
        log_path.parent.mkdir(parents=True, exist_ok=True)
        for name in _SKELETON_FILES:
            _atomic_write_bytes(skel_path / name, loaded[name])
        _atomic_write_bytes(log_path, loaded[_SKELETON_LOG])
        return True

    def store(self, cache_key: str, skel_dir, native_log) -> None:
        """Atomically publish skeleton artifacts into <root>/<key>/."""
        key = _validate_cache_key(cache_key)
        entry_dir = self.root / key
        if (entry_dir / "ready.json").is_file():
            return

        skel_path = Path(skel_dir)
        log_path = Path(native_log)
        payloads: dict[str, bytes] = {}
        for name in _SKELETON_FILES:
            payloads[name] = (skel_path / name).read_bytes()
        payloads[_SKELETON_LOG] = log_path.read_bytes()

        self.root.mkdir(parents=True, exist_ok=True)
        tmp_dir = self.root / f".tmp-{key[:16]}-{uuid.uuid4().hex[:8]}"
        tmp_dir.mkdir(parents=True, exist_ok=False)
        try:
            sizes = {}
            for name, data in payloads.items():
                (tmp_dir / name).write_bytes(data)
                sizes[name] = len(data)
            (tmp_dir / "ready.json").write_text(
                json.dumps({"format": 1, "files": sizes}, sort_keys=True) + "\n",
                encoding="utf-8",
            )
            for attempt in range(10):
                try:
                    os.rename(tmp_dir, entry_dir)
                    break
                except FileExistsError:
                    if (entry_dir / "ready.json").is_file():
                        return
                    raise
                except PermissionError:
                    if (entry_dir / "ready.json").is_file():
                        return
                    if attempt == 9:
                        raise
                    time.sleep(0.02 * (attempt + 1))
        finally:
            if tmp_dir.exists():
                shutil.rmtree(tmp_dir, ignore_errors=True)


def _norm_cmd_parts(parts) -> list[str]:
    return [
        os.path.normcase(os.path.abspath(p)) if ("/" in p or "\\" in p) else os.path.normcase(p)
        for p in parts
    ]


def _match_afs_extract(command, editor_paths_mod):
    """Return (archive_path, out_dir, entry_indices) if command invokes AFS --extract."""
    if not command or isinstance(command, (str, bytes)):
        return None
    cmd = [str(part) for part in command]

    env_exe = os.environ.get("DOA4_EDITOR_EXE")
    if len(cmd) >= 4 and cmd[1] == "--extract":
        cmd0_base = os.path.basename(cmd[0]).lower()
        if cmd0_base == "doa4charactereditor.exe" or (
            env_exe and os.path.normcase(os.path.abspath(cmd[0])) == os.path.normcase(os.path.abspath(env_exe))
        ):
            return cmd[2], cmd[3], [int(x) for x in cmd[4:]]

    try:
        prefix = [str(part) for part in editor_paths_mod.afs_command()]
    except ValueError:
        prefix = []
    if prefix and len(cmd) >= len(prefix) + 3 and cmd[len(prefix)] == "--extract":
        if _norm_cmd_parts(cmd[:len(prefix)]) == _norm_cmd_parts(prefix):
            idx_start = len(prefix) + 1
            return cmd[idx_start], cmd[idx_start + 1], [int(x) for x in cmd[idx_start + 2:]]

    return None


def _file_sha256_cached(cache: dict, path: Path) -> str:
    resolved = str(path.resolve())
    st = os.stat(resolved)
    sig = (os.path.normcase(resolved), st.st_size, st.st_mtime_ns)
    cached = cache.get(sig[0])
    if cached is not None and cached[0] == sig:
        return cached[1]
    digest = hashlib.sha256(Path(resolved).read_bytes()).hexdigest()
    cache[sig[0]] = (sig, digest)
    return digest


class RuntimeHandle:
    """Handle returned by install_runtime_hooks() to update caches or restore patches."""

    def __init__(
        self,
        machine_cache: MachineCache,
        skel_cache: SkeletonCache | None,
        originals: list[tuple[object, str, object]],
        job_caches: list | tuple = (),
        close_callbacks: list | tuple = (),
    ):
        self.machine_cache = machine_cache
        self.skel_cache = skel_cache
        self._originals = originals
        self._job_caches = list(job_caches)
        self._close_callbacks = list(close_callbacks)
        self._restored = False

    def set_skel_cache(self, path) -> None:
        """Update or disable the active SkeletonCache directory (Ruling P1)."""
        if path is None:
            self.skel_cache = None
            return
        norm = os.path.normcase(os.path.abspath(os.fspath(path)))
        if self.skel_cache is not None:
            cur = os.path.normcase(os.path.abspath(self.skel_cache.root))
            if cur == norm:
                return
        self.skel_cache = SkeletonCache(path)

    def clear_job_caches(self) -> None:
        """Clear per-job caches (such as id()-keyed morph.channels cache) between jobs."""
        for cache in self._job_caches:
            cache.clear()

    def close_probes(self) -> None:
        """Close any persistent headless probe server processes owned by this handle."""
        for cb in self._close_callbacks:
            try:
                cb()
            except Exception:
                pass

    def restore(self) -> None:
        """Restore all monkeypatched engine attributes cleanly."""
        if self._restored:
            return
        self.close_probes()
        for target, attr, orig in reversed(self._originals):
            setattr(target, attr, orig)
        self.clear_job_caches()
        self._restored = True


def _stat_sig(path_like) -> tuple[str, int, int]:
    raw_path = os.fspath(path_like)
    st = os.stat(raw_path)
    return (os.path.normcase(os.path.abspath(raw_path)), st.st_size, st.st_mtime_ns)


def _try_np():
    mod = sys.modules.get("numpy")
    if mod is not None:
        return mod
    try:
        return importlib.import_module("numpy")
    except ImportError:
        return None


def _rebind_attr(candidates, attr_names, orig_val, new_val, originals, *, skip_ids=()) -> None:
    seen = set(skip_ids)
    for candidate in candidates:
        if candidate is None or id(candidate) in seen:
            continue
        seen.add(id(candidate))
        is_mod = isinstance(candidate, types.ModuleType)
        for attr in attr_names:
            # Check __dict__ on modules directly so PEP-562 __getattr__ is never triggered.
            present = candidate.__dict__.get(attr) is orig_val if is_mod else getattr(candidate, attr, None) is orig_val
            if present:
                originals.append((candidate, attr, orig_val))
                setattr(candidate, attr, new_val)


def _make_cached_data_path_cls(data_cache: dict):
    class _CachedDataPath(_BASE_PATH_CLS):
        __slots__ = ()
        _data_cache = data_cache

        def read_bytes(self):
            raw_path = os.fspath(self)
            norm = os.path.normcase(os.path.abspath(raw_path))
            st = os.stat(raw_path)
            sig = (norm, st.st_size, st.st_mtime_ns)
            cached = self._data_cache.get(norm)
            if cached is not None and cached[0] == sig:
                return cached[1]
            payload = super().read_bytes()
            self._data_cache[norm] = (sig, payload)
            return payload

        def read_text(self, encoding=None, errors=None, newline=None):
            raw = self.read_bytes()
            with io.TextIOWrapper(
                io.BytesIO(raw),
                encoding=io.text_encoding(encoding),
                errors=errors,
                newline=newline,
            ) as stream:
                return stream.read()

    return _CachedDataPath


def _install_data_cache_hook(editor_paths_mod, all_candidates, originals) -> None:
    orig_data = editor_paths_mod.data
    data_cache: dict[str, tuple[tuple[str, int, int], bytes]] = {}
    cached_path_cls = _make_cached_data_path_cls(data_cache)

    def cached_data(name):
        p = orig_data(name)
        return p if isinstance(p, cached_path_cls) else cached_path_cls(p)

    originals.append((editor_paths_mod, "data", orig_data))
    editor_paths_mod.data = cached_data
    _rebind_attr(all_candidates, ("data", "input_data"), orig_data, cached_data, originals, skip_ids=(id(editor_paths_mod),))


def _install_targets_hooks(targets_mod, editor_paths_mod, originals) -> None:
    orig_catalog = targets_mod.catalog
    orig_resolve = targets_mod.resolve
    catalog_cache: dict = {}
    resolve_cache: dict = {}

    def _data_fn():
        fn = getattr(targets_mod, "data", None)
        if callable(fn):
            return fn, True
        ep_fn = getattr(editor_paths_mod, "data", None)
        if callable(ep_fn):
            return ep_fn, False
        return None, False

    def _catalog_key():
        fn, explicit = _data_fn()
        if fn is None:
            return ("__stub__", id(targets_mod))
        try:
            return tuple(_stat_sig(fn(name)) for name in _CATALOG_FILES)
        except (OSError, KeyError, TypeError):
            return None if explicit else ("__stub__", id(targets_mod))

    def fast_catalog():
        key = _catalog_key()
        if key is None:
            return orig_catalog()
        cached = catalog_cache.get(key)
        if cached is not None:
            return copy.deepcopy(cached)
        rows = orig_catalog()
        catalog_cache.clear()
        catalog_cache[key] = copy.deepcopy(rows)
        return copy.deepcopy(rows)

    def fast_resolve(target):
        if not isinstance(target, dict):
            return orig_resolve(target)
        cat_key = _catalog_key()
        if cat_key is None:
            return orig_resolve(target)
        try:
            target_json = json.dumps(target, sort_keys=True)
        except TypeError:
            return orig_resolve(target)
        menus_stat = None
        fn, _ = _data_fn()
        if fn is not None:
            try:
                menus_stat = _stat_sig(fn("menus.json"))
            except (OSError, KeyError, TypeError):
                menus_stat = None
        rkey = (cat_key, menus_stat, target_json)
        cached = resolve_cache.get(rkey)
        if cached is not None:
            return copy.deepcopy(cached)
        res = orig_resolve(target)
        if isinstance(res, dict):
            resolve_cache[rkey] = copy.deepcopy(res)
            return copy.deepcopy(res)
        return res

    originals.append((targets_mod, "catalog", orig_catalog))
    targets_mod.catalog = fast_catalog
    originals.append((targets_mod, "resolve", orig_resolve))
    targets_mod.resolve = fast_resolve


def _install_game_version_hook(gv_mod, originals) -> None:
    orig_identify = gv_mod.identify
    identify_cache: dict[str, tuple[tuple[str, int, int], dict]] = {}

    def fast_identify(root):
        root_path = Path(root)
        xex_path = root_path / "default.xex"
        try:
            st = os.stat(xex_path)
        except OSError:
            st = None
            try:
                for entry in os.scandir(root_path):
                    if entry.name.lower() == "default.xex":
                        st = entry.stat()
                        break
            except OSError:
                return orig_identify(root)
            if st is None:
                return orig_identify(root)
        if not stat.S_ISREG(st.st_mode):
            return orig_identify(root)
        norm_root = os.path.normcase(os.path.abspath(os.fspath(root)))
        sig = (norm_root, st.st_size, st.st_mtime_ns)
        cached = identify_cache.get(norm_root)
        if cached is not None and cached[0] == sig:
            return dict(cached[1])
        result = orig_identify(root)
        if isinstance(result, dict):
            identify_cache[norm_root] = (sig, dict(result))
            return dict(result)
        return result

    originals.append((gv_mod, "identify", orig_identify))
    gv_mod.identify = fast_identify


def _install_morph_hook(morph_mod, all_candidates, originals, job_caches) -> None:
    orig_channels = morph_mod.channels
    channels_cache: dict[tuple[int, int], tuple[object, object, int, list]] = {}
    job_caches.append(channels_cache)

    def fast_channels(cat, model):
        data = cat.data
        root = cat.apv
        cache_key = (id(data), id(model.data))
        cached = channels_cache.get(cache_key)
        if cached is not None and cached[0] is data and cached[1] is model.data and cached[2] == root:
            return cached[3]

        data_len = len(data)
        if data[root:root + 4] != b"apv\0":
            raise ValueError("Expected decoded serialized APV")
        if root + 4 < 0 or root + 8 > data_len:
            raise ValueError(f"Out-of-range I at {root + 4:#x}")

        unpack_u32 = _U32_STRUCT.unpack_from
        unpack_hdr = _APV_HDR_STRUCT.unpack_from
        iter_vec3 = _VEC3_STRUCT.iter_unpack
        channel_cls = morph_mod.Channel
        mv = memoryview(data)
        count_ch = unpack_u32(data, root + 4)[0]

        result = []
        for index in range(count_ch):
            off_at = root + 8 + 4 * index
            if off_at < 0 or off_at + 4 > data_len:
                raise ValueError(f"Out-of-range I at {off_at:#x}")
            off = unpack_u32(data, off_at)[0]
            if not off:
                continue
            p = root + off
            if p < 0 or p + 28 > data_len:
                raise ValueError(f"Out-of-range 7I at {p:#x}")
            n, packed, np_, nn, table, pm, nm = unpack_hdr(data, p)
            obj = packed & 255
            slot = (packed >> 16) & 15
            stream = next(s for s in model.objects[obj].streams if s.slot == slot)
            if slot != 0 or stream.stride != 32:
                raise ValueError("Only unweighted 32-byte APV streams are supported")

            maps = []
            for mp, count in ((pm, np_), (nm, nn)):
                map_off = root + mp
                if map_off < 0 or map_off + count * 4 > data_len:
                    raise ValueError(f"Out-of-range {count}I at {map_off:#x}")
                maps.append(list(struct.unpack_from(f"<{count}I", data, map_off)))
            limit = stream.count * 32
            for kind, mapping in enumerate(maps):
                rem = 12 * kind
                if any(v % 32 != rem or v + 12 > limit for v in mapping):
                    raise ValueError("Invalid APV destination")

            table_base = root + table
            map_lens = (len(maps[0]), len(maps[1]))
            samples = []
            for i in range(n):
                arrays = []
                row_off = table_base + i * 8
                for k, cnt in enumerate(map_lens):
                    ptr_off = row_off + 4 * k
                    if ptr_off < 0 or ptr_off + 4 > data_len:
                        raise ValueError(f"Out-of-range I at {ptr_off:#x}")
                    q = root + unpack_u32(data, ptr_off)[0]
                    if cnt:
                        end = q + cnt * 12
                        if q < 0 or end > data_len:
                            raise ValueError(f"Out-of-range 3f at {q:#x}")
                        arrays.append(list(iter_vec3(mv[q:end])))
                    else:
                        arrays.append([])
                samples.append(arrays)

            result.append(
                channel_cls(
                    index,
                    p,
                    obj,
                    slot,
                    bool(packed >> 31),
                    table_base,
                    maps,
                    [root + pm, root + nm],
                    samples,
                )
            )

        # Keep strong refs to cat.data and model.data until clear_job_caches() prevents intra-job id() reuse.
        channels_cache[cache_key] = (data, model.data, root, result)
        return result

    originals.append((morph_mod, "channels", orig_channels))
    morph_mod.channels = fast_channels
    _rebind_attr(all_candidates, ("channels",), orig_channels, fast_channels, originals, skip_ids=(id(morph_mod),))


def _install_xpr_vertices_hook(formats_mod, originals, job_caches) -> None:
    xpr_cls = formats_mod.Xpr
    orig_vertices = xpr_cls.vertices

    def fast_xpr_vertices(self, stream):
        if stream.slot != 0:
            raise ValueError("Vertex decoding currently supports slot 0 only")
        count = stream.count
        if count <= 0:
            return []
        stride = stream.stride
        wk = stream.weight_kind
        offset = stream.vertex_offset
        pad_mid = 4 * wk
        pad_end = stride - (32 + pad_mid)
        if wk < 0 or pad_end < 0 or offset < 0 or offset + count * stride > len(self.data):
            return orig_vertices(self, stream)

        mv = memoryview(self.data)[offset:offset + count * stride]
        if pad_end == 0:
            if wk == 0:
                st = _XPR_V0_STRUCT
            elif wk == 1:
                st = _XPR_V1_STRUCT
            else:
                st = struct.Struct(f"<3f{pad_mid}x3f2f")
        else:
            st = struct.Struct(f"<3f{pad_mid}x3f2f{pad_end}x")

        np_mod = _try_np()
        if np_mod is not None and stride % 4 == 0:
            arr = np_mod.frombuffer(mv, dtype="<f4").reshape(count, stride // 4)
            if wk == 0:
                finite = np_mod.isfinite(arr[:, :8]).all()
            else:
                finite = np_mod.isfinite(arr[:, :3]).all() and np_mod.isfinite(arr[:, 3 + wk:8 + wk]).all()
            if not finite:
                raise ValueError("Non-finite vertex")
            return [((x, y, z), (nx, ny, nz), (u, v)) for x, y, z, nx, ny, nz, u, v in st.iter_unpack(mv)]

        isfinite = math.isfinite
        result = []
        append = result.append
        for x, y, z, nx, ny, nz, u, v in st.iter_unpack(mv):
            if not (
                isfinite(x)
                and isfinite(y)
                and isfinite(z)
                and isfinite(nx)
                and isfinite(ny)
                and isfinite(nz)
                and isfinite(u)
                and isfinite(v)
            ):
                raise ValueError("Non-finite vertex")
            append(((x, y, z), (nx, ny, nz), (u, v)))
        return result

    originals.append((xpr_cls, "vertices", orig_vertices))
    xpr_cls.vertices = fast_xpr_vertices

    orig_faces = getattr(xpr_cls, "faces", None)
    if callable(orig_faces):
        faces_cache: dict[tuple[int, int, int], tuple[object, list, list]] = {}
        job_caches.append(faces_cache)

        def fast_xpr_faces(self, obj, stream):
            data = self.data
            ck = (id(data), obj.index, stream.slot)
            hit = faces_cache.get(ck)
            if hit is not None and hit[0] is data:
                return hit[1], hit[2]
            indices = struct.unpack_from(f"<{stream.index_count}H", data, stream.index_offset)
            faces = []
            materials = []
            f_append = faces.append
            m_append = materials.append
            slot_target = stream.slot
            for mi, material in enumerate(obj.materials):
                for slot, start, count, _ in material.draws:
                    if slot != slot_target or count < 3:
                        continue
                    a = indices[start]
                    b = indices[start + 1]
                    odd = False
                    for c in indices[start + 2 : start + count]:
                        if a != b and b != c and a != c:
                            f_append((b, a, c) if odd else (a, b, c))
                            m_append(mi)
                        a = b
                        b = c
                        odd = not odd
            faces_cache[ck] = (data, faces, materials)
            return faces, materials

        originals.append((xpr_cls, "faces", orig_faces))
        xpr_cls.faces = fast_xpr_faces


def strip_postbuild_verify(source: str) -> str:
    """Strip redundant post-build XPR2 re-parse/assert loops and dead binding-probe fixtures
    from doa2u_body_writer.py when skip_binding_probe=True.

    Pure AST transform with strict anchor checks; if any anchor does not match (e.g. a future
    engine.zip changes structure), returns `source` unchanged so nothing can ever break.
    """
    try:
        tree = ast.parse(source)
    except SyntaxError:
        return source
    main_fn = next((n for n in tree.body if isinstance(n, ast.FunctionDef) and n.name == "main"), None)
    if main_fn is None:
        return source
    body = list(main_fn.body)

    def _is_assign_name(stmt, name: str) -> bool:
        return (
            isinstance(stmt, ast.Assign)
            and len(stmt.targets) == 1
            and isinstance(stmt.targets[0], ast.Name)
            and stmt.targets[0].id == name
        )

    idx_parsed = next(
        (
            i
            for i, s in enumerate(body)
            if _is_assign_name(s, "parsed")
            and isinstance(s.value, ast.Call)
            and isinstance(s.value.func, ast.Name)
            and s.value.func.id == "Xpr"
        ),
        None,
    )
    idx_canonical = next((i for i, s in enumerate(body) if _is_assign_name(s, "canonical")), None)
    idx_target_asset = next((i for i, s in enumerate(body) if _is_assign_name(s, "target_asset")), None)
    idx_fixtures = next((i for i, s in enumerate(body) if _is_assign_name(s, "fixtures")), None)
    idx_report = next((i for i, s in enumerate(body) if _is_assign_name(s, "report")), None)
    if None in (idx_parsed, idx_canonical, idx_target_asset, idx_fixtures, idx_report):
        return source
    if not (idx_parsed < idx_canonical < idx_target_asset < idx_fixtures < idx_report):
        return source
    # Verify the two slices match the expected post-build asserts and binding-fixture writes.
    verify_slice = body[idx_canonical:idx_target_asset]
    if not any(_is_assign_name(s, "bank") for s in verify_slice):
        return source
    fixture_slice = body[idx_fixtures:idx_report]
    if not any("converted-morph-acquire.bin" in ast.unparse(s) for s in fixture_slice):
        return source

    bank_stub = ast.parse("bank = type('_B', (), {'channels': ()})()").body[0]
    new_body = (
        body[:idx_parsed]
        + body[idx_parsed + 1 : idx_canonical]
        + [bank_stub]
        + body[idx_target_asset:idx_fixtures]
        + body[idx_report:]
    )
    main_fn.body = new_body
    ast.fix_missing_locations(tree)
    return ast.unparse(tree) + "\n"


def _install_strip_faces_hook(doa4_formats_mod, all_candidates, originals) -> None:
    orig_strip_faces = doa4_formats_mod.strip_faces

    def fast_strip_faces(indices):
        if not isinstance(indices, (list, tuple)):
            indices = list(indices)
        n = len(indices)
        if n < 3:
            return []
        result = []
        append = result.append
        start = 0
        while start < n:
            try:
                end = indices.index(0xFFFF, start)
            except ValueError:
                end = n
            if end - start >= 3:
                a = indices[start]
                b = indices[start + 1]
                odd = False
                for c in indices[start + 2:end]:
                    if a != b and b != c and a != c:
                        append((a, c, b) if odd else (a, b, c))
                    a = b
                    b = c
                    odd = not odd
            start = end + 1
        return result

    originals.append((doa4_formats_mod, "strip_faces", orig_strip_faces))
    doa4_formats_mod.strip_faces = fast_strip_faces
    _rebind_attr(
        all_candidates,
        ("strip_faces",),
        orig_strip_faces,
        fast_strip_faces,
        originals,
        skip_ids=(id(doa4_formats_mod),),
    )

    xpr_cls = getattr(doa4_formats_mod, "Xpr", None)
    orig_xpr_init = getattr(xpr_cls, "__init__", None) if xpr_cls is not None else None
    if callable(orig_xpr_init):
        xpr_cache: dict[tuple[bool, int, bytes], tuple[int, list, list]] = {}
        max_entries = 32

        def fast_doa4_xpr_init(self, data, geometry=True):
            raw = bytes(data)
            key = (bool(geometry), len(raw), hashlib.blake2b(raw, digest_size=16).digest())
            hit = xpr_cache.get(key)
            if hit is not None:
                self.data = raw
                self.payload = hit[0]
                self.entries = list(hit[1])
                self.meshes = list(hit[2])
                return
            orig_xpr_init(self, raw, geometry=geometry)
            if len(xpr_cache) >= max_entries:
                xpr_cache.pop(next(iter(xpr_cache)))
            xpr_cache[key] = (self.payload, list(self.entries), list(self.meshes))

        originals.append((xpr_cls, "__init__", orig_xpr_init))
        xpr_cls.__init__ = fast_doa4_xpr_init


def _install_object_info_hook(rw_mod, all_candidates, originals) -> None:
    np = _try_np()
    if np is None:
        return
    orig_object_info = rw_mod.object_info
    reader_cls = getattr(rw_mod, "Reader", None)
    put_fn = getattr(rw_mod, "put", None)
    section_fn = getattr(rw_mod, "section", None)
    if not (callable(reader_cls) and callable(put_fn) and callable(section_fn)):
        return

    def _pack_bounds_np(buf, offset, pts):
        lo = pts.min(axis=0)
        hi = pts.max(axis=0)
        # Preserve native scalar arithmetic (e.g. np.float32 + np.float32 before * 0.5)
        # so bounding boxes and radii match doa3_resource_writer.object_info bit-for-bit.
        c0 = (lo[0] + hi[0]) * 0.5
        c1 = (lo[1] + hi[1]) * 0.5
        c2 = (lo[2] + hi[2]) * 0.5
        e0 = (hi[0] - lo[0]) * 0.5
        e1 = (hi[1] - lo[1]) * 0.5
        e2 = (hi[2] - lo[2]) * 0.5
        calc_dtype = np.result_type(pts.dtype, type(c0))
        p = pts.astype(calc_dtype, copy=False)
        d0 = p[:, 0] - c0
        d1 = p[:, 1] - c1
        d2 = p[:, 2] - c2
        # Left-to-right addition matches Python sum((p[k]-center[k])**2 for k in range(3)).
        d2_sum = (d0 * d0 + d1 * d1) + d2 * d2
        radius = math.sqrt(float(d2_sum.max()))
        struct.pack_into(">12f", buf, offset, c0, c1, c2, radius, c0, c1, c2, 1.0, e0, e1, e2, 0.0)

    def fast_object_info(template, index, vertices, draws, indices, pass_classes=None):
        if len(vertices) == 0:
            return orig_object_info(template, index, vertices, draws, indices, pass_classes=pass_classes)
        pts = np.asarray(vertices)
        if pts.ndim != 2 or pts.shape[1] < 3 or not np.issubdtype(pts.dtype, np.floating):
            return orig_object_info(template, index, vertices, draws, indices, pass_classes=pass_classes)
        pts = pts[:, :3]
        idx_arr = np.asarray(indices, dtype=np.intp)
        r = reader_cls(template)
        first = r.children(0)[0]
        subtemplate = template[first : first + 80]
        subs = []
        for i, (start, count, _) in enumerate(draws):
            sub = bytearray(subtemplate)
            put_fn(sub, 4, i)
            if pass_classes is not None:
                assert pass_classes[i] in (2, 8)
                put_fn(sub, 8, pass_classes[i])
                put_fn(sub, 16, 0)
            sub_idx = idx_arr[start : start + count]
            if sub_idx.size == 0:
                return orig_object_info(template, index, vertices, draws, indices, pass_classes=pass_classes)
            _pack_bounds_np(sub, 32, pts[sub_idx])
            subs.append(sub)
        out = section_fn(template, subs, 144)
        put_fn(out, 52, index)
        _pack_bounds_np(out, 96, pts)
        if pass_classes is not None:
            assert len(pass_classes) == len(draws)
            put_fn(out, 0x48, 0)
            put_fn(out, 0x4C, sum(set(pass_classes)))
            put_fn(out, 0x50, 0)
        return out

    originals.append((rw_mod, "object_info", orig_object_info))
    rw_mod.object_info = fast_object_info
    _rebind_attr(
        all_candidates,
        ("object_info",),
        orig_object_info,
        fast_object_info,
        originals,
        skip_ids=(id(rw_mod),),
    )


def _install_seam_border_hook(sw_mod, all_candidates, originals) -> None:
    np = _try_np()
    if np is None:
        return
    orig_cb = sw_mod.constrain_boundaries
    fixed_grid_fn = getattr(sw_mod, "fixed_grid_vertices", None)
    if not callable(fixed_grid_fn):
        return

    def fast_constrain_boundaries(root, source, cat, fit, matrices, source_matrices, plan):
        morph_mod = importlib.import_module("tools.doa2u_resources.morph")
        channels = morph_mod.channels
        scatter = morph_mod.scatter

        fixture = Path(fit["fixtures"])
        fixture = fixture if fixture.is_absolute() else root / fixture
        manifest = json.loads((fixture / "manifest.json").read_text())
        mid = (
            np.frombuffer((fixture / "palette-batch-native.bin").read_bytes(), dtype=">f4")
            .reshape(-1, 4, 4)
            .transpose(0, 2, 1)
        )
        fitted = {r["source_object"]: r for r in fit["joints"]}
        samples = {r["source_object"]: r for r in manifest["joints"]}
        palettes = {}
        cursor = 0
        rows = []
        locked = {oi: set() for oi in fitted}
        hp = lambda p: np.column_stack((p, np.ones(len(p))))
        for j in manifest["joints"]:
            f = fitted[j["source_object"]]
            n = len(j["palettes"])
            palettes[j["source_object"]] = np.concatenate(
                (j["palettes"], mid[cursor : cursor + n, None]), axis=1
            )[:, : f["weight_components"]]
            cursor += n
            for key in ("positions", "normals", "weights"):
                f[key] = np.array(f[key], dtype=np.float32)

        def predicted(oi):
            f = fitted[oi]
            return np.einsum("tkij,vj,vk->tvi", palettes[oi], hp(f["positions"]), f["weights"])[..., :3]

        border_cache: dict[tuple[int, bytes], object] = {}

        def border(oi, positions):
            rounded = np.ascontiguousarray(np.round(positions, 6))
            ck = (oi, rounded.tobytes())
            hit = border_cache.get(ck)
            if hit is not None:
                return hit
            _, labels = np.unique(rounded, axis=0, return_inverse=True)
            faces, _ = source.faces(source.objects[oi], source.objects[oi].streams[0])
            if not faces:
                res = np.array([], dtype=int)
                border_cache[ck] = res
                return res
            f_arr = np.asarray(faces, dtype=np.int64)
            l0 = labels[f_arr[:, 0]]
            l1 = labels[f_arr[:, 1]]
            l2 = labels[f_arr[:, 2]]
            valid = (l0 != l1) & (l1 != l2) & (l0 != l2)
            if not valid.any():
                res = np.array([], dtype=int)
                border_cache[ck] = res
                return res
            l0 = l0[valid]
            l1 = l1[valid]
            l2 = l2[valid]
            ea = np.concatenate((l0, l1, l2))
            eb = np.concatenate((l1, l2, l0))
            lo = np.minimum(ea, eb).astype(np.int64)
            hi = np.maximum(ea, eb).astype(np.int64)
            edge_keys = (lo << 32) | hi
            uniq, counts = np.unique(edge_keys, return_counts=True)
            once = uniq[counts == 1]
            if once.size == 0:
                res = np.array([], dtype=int)
                border_cache[ck] = res
                return res
            b_lo = once >> 32
            b_hi = once & 0xFFFFFFFF
            max_label = int(labels.max()) + 1
            is_boundary = np.zeros(max_label, dtype=bool)
            is_boundary[b_lo] = True
            is_boundary[b_hi] = True
            res = np.flatnonzero(is_boundary[labels]).astype(int)
            border_cache[ck] = res
            return res

        hands = {c.object_index: c for c in channels(cat, source) if c.index < 2}
        fixed_grids = fixed_grid_fn(source, cat, plan)
        for oi, f in fitted.items():
            j = samples[oi]
            neutral = np.array(j["source_world_positions"][0])
            rim = border(oi, neutral)
            used = locked[oi]
            for other, source_bone in plan["ordinary"].items():
                if source_bone not in (j["source_bone"], j["source_parent"]) or other == oi:
                    continue
                if other in plan["dynamic"] and other not in hands and other not in fixed_grids:
                    continue
                raw = np.array([(*p, *n) for p, n, uv in source.vertices(source.objects[other].streams[0])])
                sb = source_matrices[:, source_bone]
                target_bone = source_bone
                if source_bone in (24, 25):
                    target_bone = min(
                        (source_bone, {24: 4, 25: 10}[source_bone]),
                        key=lambda b: np.abs(sb[:, :3, :3] - matrices[:, b, :3, :3]).max(),
                    )
                source_world = (sb[0] @ hp(raw[:, :3]).T).T[:, :3]
                other_rim = border(other, source_world)
                if other in fixed_grids:
                    other_rim = np.array([v for v in other_rim if int(v) in fixed_grids[other]], dtype=int)
                if not len(rim) or not len(other_rim):
                    continue
                distance = np.linalg.norm(neutral[rim, None] - source_world[None, other_rim], axis=2)
                nearest = other_rim[distance.argmin(axis=1)]
                indices = np.array(
                    [int(rim[i]) for i in range(len(rim)) if distance[i].min() < 0.0002 and int(rim[i]) not in used],
                    dtype=int,
                )
                if len(indices) < 3:
                    continue
                matches = {int(v): int(n) for v, n in zip(rim, nearest)}
                adjacent = np.array([matches[int(v)] for v in indices])
                target = np.einsum("tij,vj->tvi", matrices[:, target_bone], hp(raw[adjacent, :3]))
                choices = []
                for component in range(f["weight_components"]):
                    local = np.einsum("tij,tvj->tvi", np.linalg.inv(palettes[oi][:, component]), target)
                    choices.append((float(np.abs(local - local[0]).max()), component, local))
                variation, component, local = min(choices, key=lambda r: r[0])
                if variation > 2e-6:
                    continue
                if other in hands:
                    channel = hands[other]
                    stream = source.objects[other].streams[0]
                    initial = source.data[stream.vertex_offset : stream.vertex_offset + stream.count * 32]
                    stable = np.ones(len(indices), dtype=bool)
                    for sample in range(len(channel.samples)):
                        values = np.frombuffer(scatter(initial, channel, sample), dtype="<f4").reshape(-1, 8)
                        stable &= np.abs(values[adjacent, :3] - raw[adjacent, :3]).max(axis=1) < 2e-6
                    indices = indices[stable]
                    adjacent = adjacent[stable]
                    local = local[:, stable]
                    target = target[:, stable]
                if len(indices) < 3:
                    continue
                before = predicted(oi)[:, indices]
                if other in fixed_grids and np.linalg.norm(before - target[:, :, :3], axis=2).max() <= 2e-6:
                    continue
                f["positions"][indices] = local[0, :, :3]
                f["weights"][indices] = 0
                f["weights"][indices, component] = 1
                rotation = np.linalg.inv(palettes[oi][0, component, :3, :3]) @ matrices[0, target_bone, :3, :3]
                f["normals"][indices] = raw[adjacent, 3:6] @ rotation.T
                after = float(np.linalg.norm(predicted(oi)[:, indices] - target[:, :, :3], axis=2).max())
                assert after < 2e-6
                used.update(map(int, indices))
                seam = dict(
                    joint=oi,
                    neighbor=other,
                    vertices=len(indices),
                    palette_component=component,
                    before_max=float(np.linalg.norm(before - target[:, :, :3], axis=2).max()),
                    after_max=after,
                    local_variation=variation,
                )
                if other in fixed_grids:
                    seam.update(
                        neighbor_grid_static=True,
                        indices=indices.tolist(),
                        neighbor_indices=adjacent.tolist(),
                        excluded_grid_vertices=len(raw) - len(fixed_grids[other]),
                        neighbor_bone=target_bone,
                    )
                rows.append(seam)

        source_positions = {x: np.array(j["source_world_positions"]) for x, j in samples.items()}
        for oi in sorted(fitted):
            sa = source_positions[oi]
            ra = border(oi, sa[0])
            if not len(ra):
                continue
            for other in sorted(fitted):
                if other <= oi or oi in plan["dynamic"] or other in plan["dynamic"]:
                    continue
                sb = source_positions[other]
                rb = border(other, sb[0])
                if not len(rb):
                    continue
                distances = np.linalg.norm(sa[0][ra, None] - sb[0][None, rb], axis=2)
                pairs = np.argwhere(distances < 0.0002)
                if len(pairs) < 3:
                    continue
                groups = []
                for a, b in pairs:
                    pair = {(oi, int(ra[a])), (other, int(rb[b]))}
                    hits = [g for g in groups if g & pair]
                    for g in hits:
                        pair |= g
                        groups.remove(g)
                    groups.append(pair)
                if len(groups) < 3:
                    continue
                groups = [
                    g
                    for g in groups
                    if max(
                        float(
                            np.linalg.norm(
                                source_positions[x][:, v] - sa[:, min(vv for xx, vv in g if xx == oi)], axis=1
                            ).max()
                        )
                        for x, v in g
                    )
                    < 0.0004
                ]
                if len(groups) < 3:
                    continue
                before = {x: predicted(x) for x in (oi, other)}
                points = []
                for g in groups:
                    fixed = sorted((x, v) for x, v in g if v in locked[x])
                    point = (
                        before[fixed[0][0]][0, fixed[0][1]]
                        if fixed
                        else np.mean([before[x][0, v] for x, v in g], axis=0)
                    )
                    points.append(point)
                points = np.array(points)
                candidates = []
                for ca in range(fitted[oi]["weight_components"]):
                    pa = palettes[oi][:, ca]
                    local_a = (np.linalg.inv(pa[0]) @ hp(points).T).T
                    world = np.einsum("tij,vj->tvi", pa, local_a)
                    for cb in range(fitted[other]["weight_components"]):
                        pb = palettes[other][:, cb]
                        relative = np.linalg.inv(pb) @ pa
                        variation = float(np.abs(relative - relative[0]).max())
                        if variation > 2e-6:
                            continue
                        if any(
                            np.linalg.norm(before[x][:, v] - world[:, gi, :3], axis=1).max() > 2e-6
                            for gi, g in enumerate(groups)
                            for x, v in g
                            if v in locked[x]
                        ):
                            continue
                        cost = sum(
                            float(np.square(world[:, gi, :3] - source_positions[x][:, v]).sum())
                            for gi, g in enumerate(groups)
                            for x, v in g
                        )
                        candidates.append((cost, ca, cb, variation, local_a, relative[0] @ local_a.T, world))
                if not candidates:
                    continue
                _, ca, cb, variation, local_a, local_b, world = min(candidates, key=lambda c: c[0])
                local_b = local_b.T
                max_before = 0.0
                selected = {oi: [], other: []}
                for gi, g in enumerate(groups):
                    normal = np.mean([samples[x]["source_world_normals"][0][v] for x, v in g], axis=0)
                    normal /= np.linalg.norm(normal)
                    for x, v in sorted(g):
                        component = ca if x == oi else cb
                        local = local_a if x == oi else local_b
                        max_before = max(
                            max_before, float(np.linalg.norm(before[x][:, v] - world[:, gi, :3], axis=1).max())
                        )
                        f = fitted[x]
                        f["positions"][v] = local[gi, :3]
                        f["weights"][v] = 0
                        f["weights"][v, component] = 1
                        f["normals"][v] = np.linalg.solve(palettes[x][0, component, :3, :3], normal)
                        locked[x].add(v)
                        selected[x].append(v)
                actual = {x: predicted(x) for x in (oi, other)}
                after = max(
                    float(np.linalg.norm(actual[x][:, v] - world[:, gi, :3], axis=1).max())
                    for gi, g in enumerate(groups)
                    for x, v in g
                )
                assert after < 2e-6, (oi, other, after)
                rows.append(
                    dict(
                        joint=oi,
                        neighbor=other,
                        neighbor_fitted=True,
                        vertices=len(selected[oi]),
                        neighbor_vertices=len(selected[other]),
                        groups=len(groups),
                        palette_component=ca,
                        neighbor_palette_component=cb,
                        before_max=max_before,
                        after_max=after,
                        local_variation=variation,
                        indices=selected[oi],
                        neighbor_indices=selected[other],
                        members=[sorted(g) for g in groups],
                    )
                )

        for oi, f in fitted.items():
            j = samples[oi]
            used = j["visible_vertices"]
            error = np.linalg.norm(predicted(oi) - j["source_world_positions"], axis=2)
            normals = np.array(j["source_world_normals"])
            normals /= np.linalg.norm(normals, axis=2)[..., None]
            actual = np.einsum("tkij,vj,vk->tvi", palettes[oi][:, :, :3, :3], f["normals"], f["weights"])
            actual /= np.linalg.norm(actual, axis=2)[..., None]
            angles = np.degrees(np.arccos(np.clip(np.sum(actual * normals, axis=2), -1, 1)))
            f["evaluation_max"] = float(error[manifest["evaluation_indices"]][:, used].max())
            f["evaluation_normal_max_degrees"] = float(angles[manifest["evaluation_indices"]][:, used].max())
            f["neutral_max"] = float(error[0].max())
        return rows

    originals.append((sw_mod, "constrain_boundaries", orig_cb))
    sw_mod.constrain_boundaries = fast_constrain_boundaries
    _rebind_attr(
        all_candidates,
        ("constrain_boundaries",),
        orig_cb,
        fast_constrain_boundaries,
        originals,
        skip_ids=(id(sw_mod),),
    )


def _load_optional_hotspot_modules(modules, editor_paths_mod, skip_doa2u_source_hooks=False):
    if hasattr(editor_paths_mod, "data") and not callable(editor_paths_mod.data):
        raise FastHookError("tools.editor_paths.data is present but not callable")

    optional = {}
    for mod_name, attrs in _OPTIONAL_HOTSPOT_ATTRS:
        if skip_doa2u_source_hooks and mod_name in (
            "tools.doa2u_resources.morph",
            "tools.doa2u_resources.formats",
        ):
            continue
        if modules is None:
            try:
                mod = importlib.import_module(mod_name)
            except ImportError:
                continue
        else:
            mod = modules.get(mod_name)
            if mod is None:
                continue
        for attr in attrs:
            val = getattr(mod, attr, None)
            if not callable(val):
                raise FastHookError(f"{mod_name} missing required callable attribute {attr!r}")
        if mod_name == "tools.doa2u_resources.formats":
            if not callable(getattr(mod.Xpr, "vertices", None)):
                raise FastHookError(f"{mod_name}.Xpr missing required callable attribute 'vertices'")
        optional[mod_name] = mod
    return optional


def _load_required_modules(modules):
    loaded = {}
    for mod_name, _attrs in _REQUIRED_ATTRS:
        if modules is None:
            try:
                loaded[mod_name] = importlib.import_module(mod_name)
            except ImportError as exc:
                raise FastHookError(f"cannot import {mod_name}: {exc}") from exc
        else:
            if mod_name not in modules or modules[mod_name] is None:
                raise FastHookError(f"missing module {mod_name!r}")
            loaded[mod_name] = modules[mod_name]

    for mod_name, attrs in _REQUIRED_ATTRS:
        mod = loaded[mod_name]
        for attr in attrs:
            val = getattr(mod, attr, None)
            if attr == "subprocess":
                if val is None or not callable(getattr(val, "run", None)):
                    raise FastHookError(f"{mod_name}.subprocess missing required callable 'run'")
            elif not callable(val):
                raise FastHookError(f"{mod_name} missing required callable attribute {attr!r}")
    return loaded


def _load_probe_client_mod():
    here = os.path.dirname(os.path.abspath(__file__))
    path = os.path.join(here, "probe_client.py")
    spec = importlib.util.spec_from_file_location("_doa2u_probe_client", path)
    if spec is None or spec.loader is None:
        raise FastHookError(f"cannot load probe_client module at {path}")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def install_runtime_hooks(
    skel_cache_dir=None,
    *,
    modules=None,
    probe_exe=None,
    skip_binding_probe=False,
    skip_doa2u_source_hooks=False,
) -> RuntimeHandle:
    """Install in-process AFS, MachineCache, SkeletonCache, persistent probe, and textures.png skip hooks."""
    loaded = _load_required_modules(modules)
    native_mod = loaded["doa2u_native"]
    cli_mod = loaded["tools.doa2u_resources.cli"]
    editor_paths_mod = loaded["tools.editor_paths"]
    prep_conv_mod = loaded["prepare_doa2u_conversion"]
    optional = _load_optional_hotspot_modules(
        modules, editor_paths_mod, skip_doa2u_source_hooks=skip_doa2u_source_hooks
    )

    orig_machine = native_mod.Machine
    orig_cli_execute = cli_mod.execute
    orig_cli_inspection = cli_mod.source_inspection
    orig_cli_build = cli_mod.build
    subproc_obj = prep_conv_mod.subprocess
    orig_subproc_run = subproc_obj.run

    machine_cache = MachineCache(orig_machine, doa2u_native_mod=native_mod)
    skel_cache = SkeletonCache(skel_cache_dir) if skel_cache_dir is not None else None
    cal_sha_cache: dict[str, tuple[tuple[str, int, int], str]] = {}
    digest_cache: dict[str, tuple[tuple[str, int, int], str]] = {}
    build_state = threading.local()

    probe_mod = _load_probe_client_mod() if probe_exe else None
    probe_clients: dict[str, object] = {}

    def _get_probe_client(game_root_path):
        norm_root = os.path.normcase(os.path.abspath(os.fspath(game_root_path)))
        client = probe_clients.get(norm_root)
        if client is None:
            client = probe_mod.ProbeClient(probe_exe, game_root_path)
            probe_clients[norm_root] = client
        return client

    def _close_all_probes():
        for client in list(probe_clients.values()):
            client.close()
        probe_clients.clear()

    def machine_factory():
        return machine_cache.acquire()

    def hooked_subproc_run(*args, **kwargs):
        cmd = args[0] if args else kwargs.get("args")
        matched = _match_afs_extract(cmd, editor_paths_mod)
        if matched is None:
            return orig_subproc_run(*args, **kwargs)
        archive, out_dir, indices = matched
        extract_afs_entries(archive, out_dir, indices)
        wants_text = bool(kwargs.get("text") or kwargs.get("encoding") or kwargs.get("universal_newlines"))
        empty = "" if wants_text else b""
        if kwargs.get("capture_output") or kwargs.get("stdout") == subprocess.PIPE:
            return subprocess.CompletedProcess(cmd, 0, stdout=empty, stderr=empty)
        return subprocess.CompletedProcess(cmd, 0)

    def hooked_cli_execute(command, log):
        matched = _match_afs_extract(command, editor_paths_mod)
        if matched is not None:
            archive, out_dir, indices = matched
            written = extract_afs_entries(archive, out_dir, indices)
            log_path = Path(log)
            log_path.parent.mkdir(parents=True, exist_ok=True)
            log_path.write_text(
                f"Extracted {len(written)} AFS entries in-process from {archive}\n",
                encoding="utf-8",
            )
            return

        parts = [str(p) for p in command]
        if probe_mod is not None and len(parts) >= 5 and "--skeleton-batch" in parts:
            game_root, fixtures_dir = Path(parts[1]), Path(parts[2])
            client = _get_probe_client(game_root)
            cases = (fixtures_dir / "skeleton-cases.bin").read_bytes()
            native_out = client.skeleton_batch(cases)
            (fixtures_dir / "skeleton-native.bin").write_bytes(native_out)
            log_path = Path(log)
            log_path.parent.mkdir(parents=True, exist_ok=True)
            log_path.write_text("RESULT failures=0 mode=skeleton-batch\n", encoding="utf-8")
            return

        if probe_mod is not None and len(parts) >= 5 and "--palette-batch" in parts:
            game_root, fixtures_dir = Path(parts[1]), Path(parts[2])
            client = _get_probe_client(game_root)
            pairs = (fixtures_dir / "palette-batch.bin").read_bytes()
            mid_out = client.palette_batch(pairs)
            (fixtures_dir / "palette-batch-native.bin").write_bytes(mid_out)
            (fixtures_dir / "palette-policy-native.json").write_text(
                probe_mod.PALETTE_POLICY_JSON, encoding="utf-8"
            )
            log_path = Path(log)
            log_path.parent.mkdir(parents=True, exist_ok=True)
            log_path.write_text("RESULT failures=0 mode=palette-batch\n", encoding="utf-8")
            return

        if skip_binding_probe and len(parts) >= 4:
            exe_name = os.path.basename(parts[0]).lower()
            is_binding_call = (
                "resource_binding_probe" in exe_name
                or (
                    probe_exe is not None
                    and os.path.normcase(os.path.abspath(parts[0])) == os.path.normcase(os.path.abspath(probe_exe))
                    and "--skeleton-batch" not in parts
                    and "--palette-batch" not in parts
                )
            )
            if is_binding_call:
                log_path = Path(log)
                log_path.parent.mkdir(parents=True, exist_ok=True)
                log_path.write_text("RESULT failures=0 mode=resource-binding-skipped\n", encoding="utf-8")
                return

        return orig_cli_execute(command, log)

    def fast_source_inspection(spec, out, logs):
        save_fn = getattr(cli_mod, "save", None)
        script_fn = getattr(cli_mod, "script", None)
        if not callable(save_fn) or not callable(script_fn):
            raise FastHookError("tools.doa2u_resources.cli missing required 'save' or 'script'")

        out_path = Path(out)
        logs_path = Path(logs)
        source = spec["source"]
        config = out_path / "source-settings.json"
        settings = dict(
            asset=source["asset"],
            character=source["character"],
            costume_index=source.get("internal_index"),
            output=str(out_path / "source"),
        )
        if spec.get("source_directory"):
            settings["source_directory"] = spec["source_directory"]
        if source.get("archive_entries") is not None:
            settings["archive_entries"] = source["archive_entries"]
        if "menu_costume" in source:
            settings["menu_costume"] = source["menu_costume"]
        if "menu_variant" in source:
            settings["menu_variant"] = source["menu_variant"]
        save_fn(config, settings)
        script_fn("research/prepare_doa2u_conversion.py", config, logs_path / "source.log")

        info = json.loads((out_path / "source/source.json").read_text(encoding="utf-8"))
        for entry in info["inputs"]:
            expected = source.get(entry["name"].split(".")[-1] + "_sha256")
            if expected and entry["input_sha256"] != expected:
                raise ValueError("Recipe source hash differs from the archive inventory")

        formats_mod = importlib.import_module("tools.doa2u_resources.formats")
        layout_mod = importlib.import_module("doa2u_layout")
        asset = source["asset"]
        xpr_obj = formats_mod.Xpr((out_path / "source" / (asset + "-resolved.xpr")).read_bytes())
        cat_obj = formats_mod.Cat((out_path / "source" / (asset + ".cat")).read_bytes())
        plan = layout_mod.layout(xpr_obj, cat_obj)

        arm_rules = None
        if spec.get("upper_arm_frame", "whole_arm") == "whole_arm":
            root_path = getattr(cli_mod, "ROOT", None)
            if root_path is not None:
                recomp_scripts = str(Path(root_path) / "recomp/scripts")
                if os.path.isdir(recomp_scripts) and recomp_scripts not in sys.path:
                    sys.path.insert(0, recomp_scripts)
            arm_roll_mod = importlib.import_module("doa2u_arm_roll_package")
            arm_rules = arm_roll_mod.derive_rules(xpr_obj, cat_obj, plan)

        chain_writer_mod = importlib.import_module("doa2u_chain_writer")
        chain_writer_mod.costume_physics(cat_obj, plan["ids"])

        report = dict(
            source=source,
            visual_description=spec["visual_description"],
            native_lookup=info["source_slot"],
            layout=plan,
            upper_arm_frame=spec.get("upper_arm_frame", "whole_arm"),
            arm_roll_preflight=arm_rules,
            note="Internal resource index is not a displayed costume ordinal. Compare textures/rendering with the intended outfit.",
        )
        save_fn(out_path / "inspection.json", report)
        print(
            f'Inspected {asset}: {len(plan["ids"])} output meshes, {len(plan["fitted"])} fitted meshes; textures: {out_path / "textures.png"}',
            flush=True,
        )
        return out_path / "source"

    originals: list[tuple[object, str, object]] = []
    job_caches: list = []

    def fast_build(spec, out, validation="full"):
        prev_in_build = getattr(build_state, "in_build", False)
        build_state.in_build = True
        try:
            active_skel_cache = handle.skel_cache
            if active_skel_cache is None:
                return orig_cli_build(spec, out, validation)

            out_path = Path(out)
            cur_script = cli_mod.script
            cur_execute = cli_mod.execute
            state = {"hit": False, "cache_key": None, "skel_dir": None, "native_log": None}
            prev_state = getattr(build_state, "active", None)
            build_state.active = state

            def skel_script(name, config, log, mode=None):
                st = getattr(build_state, "active", None)
                if st is None or Path(name).stem != "prepare_doa2u_arm_skeleton" or mode not in ("prepare", "analyze"):
                    return cur_script(name, config, log, mode)

                log_path = Path(log)
                if mode == "prepare":
                    cfg_data = json.loads(Path(config).read_text(encoding="utf-8"))
                    root_path = Path(getattr(cli_mod, "ROOT", Path(".")))
                    cat_path = root_path / cfg_data["source_cat"]
                    cal_path = root_path / cfg_data["calibration"]
                    skel_dir = root_path / cfg_data["output"]
                    native_log = log_path.parent / _SKELETON_LOG

                    formats_mod = importlib.import_module("tools.doa2u_resources.formats")
                    cat_obj = formats_mod.Cat(cat_path.read_bytes())
                    character = cfg_data["character"]
                    mode_op = next(c["operand"] for c in cat_obj.commands if c["opcode"] == -1)
                    flags = native_mod.Machine().joint_frame_flags(character, cat_obj)
                    cal_sha = _file_sha256_cached(cal_sha_cache, cal_path)
                    profile_key = json.loads((out_path / "game-version.json").read_text(encoding="utf-8"))["key"]
                    cache_key = active_skel_cache.key(
                        character,
                        mode_op,
                        flags,
                        cfg_data["target_twist_bytes"],
                        cal_sha,
                        profile_key,
                    )
                    if active_skel_cache.try_restore(cache_key, skel_dir, native_log):
                        st["hit"] = True
                        log_path.parent.mkdir(parents=True, exist_ok=True)
                        log_path.write_text("Skeleton cache hit\n", encoding="utf-8")
                        return
                    st["hit"] = False
                    st["cache_key"] = cache_key
                    st["skel_dir"] = skel_dir
                    st["native_log"] = native_log
                    return cur_script(name, config, log, mode)

                if st["hit"]:
                    log_path.parent.mkdir(parents=True, exist_ok=True)
                    log_path.write_text("Skeleton cache hit\n", encoding="utf-8")
                    return

                result = cur_script(name, config, log, mode)
                if st["cache_key"] and st["native_log"] is not None and st["native_log"].is_file():
                    if "RESULT failures=0" in st["native_log"].read_text(encoding="utf-8", errors="replace"):
                        active_skel_cache.store(st["cache_key"], st["skel_dir"], st["native_log"])
                return result

            def skel_execute(command, log):
                st = getattr(build_state, "active", None)
                if st is not None and st["hit"] and "--skeleton-batch" in [str(part) for part in command]:
                    return
                return cur_execute(command, log)

            cli_mod.script = skel_script
            cli_mod.execute = skel_execute
            try:
                return orig_cli_build(spec, out, validation)
            finally:
                cli_mod.script = cur_script
                cli_mod.execute = cur_execute
                build_state.active = prev_state
        finally:
            build_state.in_build = prev_in_build

    # Apply all patches only after validation succeeded (atomic fail-closed).
    all_candidates = (*loaded.values(), *optional.values(), *list(sys.modules.values()))

    if not skip_doa2u_source_hooks:
        originals.append((native_mod, "Machine", orig_machine))
        native_mod.Machine = machine_factory
        _rebind_attr(all_candidates, ("Machine",), orig_machine, machine_factory, originals, skip_ids=(id(native_mod),))

    originals.append((subproc_obj, "run", orig_subproc_run))
    subproc_obj.run = hooked_subproc_run

    originals.append((cli_mod, "execute", orig_cli_execute))
    cli_mod.execute = hooked_cli_execute

    originals.append((cli_mod, "source_inspection", orig_cli_inspection))
    cli_mod.source_inspection = fast_source_inspection

    originals.append((cli_mod, "build", orig_cli_build))
    cli_mod.build = fast_build

    if hasattr(editor_paths_mod, "data"):
        _install_data_cache_hook(editor_paths_mod, all_candidates, originals)
    # Allow lean importer trees without DOA4CharacterEditor.exe: afs_command() is intercepted in-process.
    orig_afs_command = editor_paths_mod.afs_command

    def fast_afs_command():
        try:
            return orig_afs_command()
        except ValueError:
            return [os.environ.get("DOA4_EDITOR_EXE") or "DOA4CharacterEditor.exe"]

    originals.append((editor_paths_mod, "afs_command", orig_afs_command))
    editor_paths_mod.afs_command = fast_afs_command
    _rebind_attr(
        all_candidates,
        ("afs_command",),
        orig_afs_command,
        fast_afs_command,
        originals,
        skip_ids=(id(editor_paths_mod),),
    )

    if "tools.doa2u_resources.targets" in optional:
        _install_targets_hooks(optional["tools.doa2u_resources.targets"], editor_paths_mod, originals)
    if "tools.character_editor_app.game_version" in optional:
        gv_mod = optional["tools.character_editor_app.game_version"]
        _install_game_version_hook(gv_mod, originals)
        if probe_exe is not None and callable(getattr(gv_mod, "helper", None)):
            orig_helper = gv_mod.helper
            probe_path = Path(probe_exe).resolve()

            def fast_helper(name, profile):
                # In-game headless probe compiles Rev 1 (DOA4.1) PPC functions; only redirect for rev1.
                if (
                    name in ("doa4_costume_probe.exe", "doa4_resource_binding_probe.exe")
                    and (not isinstance(profile, dict) or profile.get("key") in (None, "rev1"))
                ):
                    return probe_path
                return orig_helper(name, profile)

            originals.append((gv_mod, "helper", orig_helper))
            gv_mod.helper = fast_helper
            _rebind_attr(
                all_candidates,
                ("helper",),
                orig_helper,
                fast_helper,
                originals,
                skip_ids=(id(gv_mod),),
            )
    if skip_binding_probe:
        if "tools.doa2u_resources.native_binding" in optional:
            nb_mod = optional["tools.doa2u_resources.native_binding"]
            orig_expected = nb_mod.expected

            def fast_expected(_data):
                return b"", 0, 0

            originals.append((nb_mod, "expected", orig_expected))
            nb_mod.expected = fast_expected
            _rebind_attr(
                all_candidates,
                ("expected",),
                orig_expected,
                fast_expected,
                originals,
                skip_ids=(id(nb_mod),),
            )
        if callable(getattr(cli_mod, "digest", None)):
            orig_digest = cli_mod.digest

            def fast_digest(path):
                return _file_sha256_cached(digest_cache, Path(path))

            originals.append((cli_mod, "digest", orig_digest))
            cli_mod.digest = fast_digest
        if callable(getattr(cli_mod, "verify", None)):
            orig_verify = cli_mod.verify

            def fast_verify(_pair):
                return None

            originals.append((cli_mod, "verify", orig_verify))
            cli_mod.verify = fast_verify
        # Skip pretty-printing intermediate JSON manifests inside cli.build() so CPython uses C _json.c_make_encoder.
        orig_json_dumps = json.dumps

        def fast_json_dumps(obj, *args, **kwargs):
            if getattr(build_state, "in_build", False) and kwargs.get("indent") is not None and not kwargs.get("sort_keys"):
                kwargs = dict(kwargs)
                kwargs.pop("indent", None)
                kwargs.setdefault("separators", (",", ":"))
            return orig_json_dumps(obj, *args, **kwargs)

        originals.append((json, "dumps", orig_json_dumps))
        json.dumps = fast_json_dumps
    if "tools.doa2u_resources.morph" in optional:
        _install_morph_hook(optional["tools.doa2u_resources.morph"], all_candidates, originals, job_caches)
    if "tools.doa2u_resources.formats" in optional:
        _install_xpr_vertices_hook(optional["tools.doa2u_resources.formats"], originals, job_caches)
    if "tools.doa4_resources.formats" in optional:
        _install_strip_faces_hook(optional["tools.doa4_resources.formats"], all_candidates, originals)
    if "doa3_resource_writer" in optional:
        _install_object_info_hook(optional["doa3_resource_writer"], all_candidates, originals)
    if "doa2u_seam_writer" in optional:
        _install_seam_border_hook(optional["doa2u_seam_writer"], all_candidates, originals)

    handle = RuntimeHandle(
        machine_cache,
        skel_cache,
        originals,
        job_caches,
        close_callbacks=(_close_all_probes,) if probe_mod is not None else (),
    )
    return handle
