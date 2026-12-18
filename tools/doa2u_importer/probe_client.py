"""Persistent client for dead_or_alive_4's headless `--costume-probe-server` mode.

Standard library only; our code (MIT). Replaces hundreds of 50 MB external
`doa4_costume_probe[_rev1].exe` process launches with one persistent binary-framed
RPC connection over stdin/stdout, producing bit-exact DOA4 PPC outputs on both
Windows and Linux.
"""
import atexit
from collections import deque
import os
from pathlib import Path
import signal
import struct
import subprocess
import threading
import weakref

OP_QUIT = 0
OP_SKELETON_BATCH = 1
OP_PALETTE_BATCH = 2

STATUS_OK = 0
READY_MAGIC = b"DOA4PRB1"
_HEADER_STRUCT = struct.Struct("<II")
_NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)
_CLOSE_TIMEOUT = 5.0
_START_TIMEOUT = 30.0
_RPC_TIMEOUT = 60.0
_MAX_REPLY_BYTES = 64 * 1024 * 1024
_SKELETON_RECORD_SIZE = 16 + 44 * 64 + 32 * 64 + 28 * 12  # 5216
_SKELETON_OUT_BYTES = 32 * 64  # 2048
_PALETTE_PAIR_BYTES = 128
_PALETTE_OUT_BYTES = 64

# Static DOA4 draw-palette policy (sub_8234FF08 / sub_8234FDE8, forearm_flags=0x101, hip_mode=0).
PALETTE_POLICY_JSON = (
    '{"forearm_flags":257,"policy_source":"legacy_fixture_0x101","hip_mode":0,'
    '"counts":[4,2,2,2,3,2,2,3,2,2,3,2,2,3,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2],'
    '"parents":[2,0,2,7,8,24,2,6,0,13,14,25,2,12,0,2,2,2,2,2,2,2,2,2,4,10,2,2,2,2,2,2,24,25]}\n'
)


class ProbeError(RuntimeError):
    """Raised when the headless costume probe server fails to start or returns an error."""


def resolve_probe_exe(engine_dir=None, game_dir=None):
    """Resolve `dead_or_alive_4[.exe]` for `--costume-probe-server`, or return None.

    Checks `DOA4_COSTUME_PROBE_EXE` first (set by `--probe-exe` or the game), then
    looks beside the installed `doa2u/engine` parent folder and `game_dir`.
    """
    env_exe = os.environ.get("DOA4_COSTUME_PROBE_EXE", "").strip()
    if env_exe:
        p = Path(env_exe)
        if p.is_file():
            return str(p.resolve())
        raise ProbeError(f"DOA4_COSTUME_PROBE_EXE does not exist: {env_exe}")

    exe_name = "dead_or_alive_4.exe" if os.name == "nt" else "dead_or_alive_4"
    candidates = []
    if engine_dir:
        ed = Path(engine_dir).resolve()
        # Installed layout: <exe_dir>/doa2u/engine
        if len(ed.parents) >= 2:
            candidates.append(ed.parents[1] / exe_name)
        candidates.append(ed.parent / exe_name)
    if game_dir:
        candidates.append(Path(game_dir).resolve() / exe_name)

    for cand in candidates:
        if cand.is_file():
            return str(cand)
    return None


def _kill_proc(proc, *, new_session=False):
    if proc is None:
        return
    if os.name == "nt":
        try:
            subprocess.run(
                ["taskkill", "/T", "/F", "/PID", str(proc.pid)],
                stdin=subprocess.DEVNULL,
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
                creationflags=_NO_WINDOW,
                timeout=10,
            )
        except (OSError, subprocess.SubprocessError):
            pass
    elif new_session:
        try:
            os.killpg(proc.pid, signal.SIGKILL)
        except OSError:
            pass
    if proc.poll() is None:
        try:
            proc.kill()
        except OSError:
            pass
    try:
        proc.wait(timeout=_CLOSE_TIMEOUT)
    except (OSError, subprocess.SubprocessError):
        pass


def _close_weak_client(ref):
    client = ref()
    if client is not None:
        try:
            client.close()
        except Exception:
            pass


class ProbeClient:
    """Thread-safe persistent client for one `dead_or_alive_4 --costume-probe-server` process."""

    def __init__(self, exe_path, game_root, *, start_timeout=_START_TIMEOUT, rpc_timeout=_RPC_TIMEOUT):
        self._exe = str(Path(exe_path).resolve())
        self._game_root = str(Path(game_root).resolve())
        self._start_timeout = float(start_timeout)
        self._rpc_timeout = float(rpc_timeout)
        self._lock = threading.Lock()
        self._proc = None
        self._proc_new_session = False
        self._stderr_lines = deque(maxlen=64)
        self._stderr_thread = None
        self._closed = False
        self._atexit_cb = lambda ref=weakref.ref(self): _close_weak_client(ref)
        atexit.register(self._atexit_cb)

    @property
    def exe_path(self):
        return self._exe

    @property
    def game_root(self):
        return self._game_root

    @staticmethod
    def _drain_stderr(stream, sink):
        try:
            for raw in stream:
                sink.append(raw.decode("utf-8", "replace").rstrip("\r\n"))
        except OSError:
            pass

    def _stderr_tail(self):
        return "\n".join(self._stderr_lines).strip()

    def _start_locked(self):
        if self._proc is not None and self._proc.poll() is None:
            return
        self._cleanup_proc_locked()

        env = dict(os.environ)
        # Prevent pgo-gen builds from writing .profraw files when used as a probe.
        env.setdefault("LLVM_PROFILE_FILE", os.devnull)

        kwargs = {
            "stdin": subprocess.PIPE,
            "stdout": subprocess.PIPE,
            "stderr": subprocess.PIPE,
            "env": env,
        }
        new_session = False
        if os.name == "nt":
            kwargs["creationflags"] = _NO_WINDOW
        elif os.environ.get("DOA4_CHILD_JOB") != "1":
            kwargs["start_new_session"] = True
            new_session = True

        cmd = [self._exe, "--costume-probe-server", "--game-root", self._game_root]
        try:
            proc = subprocess.Popen(cmd, **kwargs)
        except OSError as exc:
            raise ProbeError(f"failed to launch probe server {self._exe}: {exc}") from exc

        self._stderr_lines = deque(maxlen=64)
        stderr_thread = threading.Thread(
            target=self._drain_stderr, args=(proc.stderr, self._stderr_lines), daemon=True
        )
        stderr_thread.start()

        timed_out = threading.Event()

        def _on_start_timeout():
            timed_out.set()
            _kill_proc(proc, new_session=new_session)

        timer = threading.Timer(self._start_timeout, _on_start_timeout)
        timer.daemon = True
        timer.start()

        # Drain stdout until the 8-byte READY_MAGIC banner (resyncs past any early startup logs).
        buf = bytearray()
        try:
            while not buf.endswith(READY_MAGIC):
                b = proc.stdout.read(1)
                if not b:
                    if timed_out.is_set():
                        raise ProbeError(f"probe server timed out after {self._start_timeout:g}s waiting for ready banner")
                    rc = proc.wait(timeout=_CLOSE_TIMEOUT)
                    stderr_thread.join(timeout=1.0)
                    err = self._stderr_tail()
                    raise ProbeError(
                        f"probe server exited before ready (rc={rc}): {err or bytes(buf)!r}"
                    )
                buf.extend(b)
                if len(buf) > 65536:
                    raise ProbeError("probe server emitted >64 KiB without ready banner")
        except BaseException:
            timer.cancel()
            _kill_proc(proc, new_session=new_session)
            self._close_streams(proc)
            stderr_thread.join(timeout=1.0)
            raise
        finally:
            timer.cancel()

        self._proc = proc
        self._proc_new_session = new_session
        self._stderr_thread = stderr_thread

    @staticmethod
    def _close_streams(proc):
        for stream in (proc.stdin, proc.stdout, proc.stderr):
            if stream is not None:
                try:
                    stream.close()
                except OSError:
                    pass

    def _cleanup_proc_locked(self):
        proc = self._proc
        new_session = self._proc_new_session
        stderr_thread = self._stderr_thread
        self._proc = None
        self._proc_new_session = False
        self._stderr_thread = None
        if proc is None:
            return
        try:
            if proc.poll() is None and proc.stdin is not None:
                try:
                    proc.stdin.write(_HEADER_STRUCT.pack(OP_QUIT, 0))
                    proc.stdin.flush()
                except OSError:
                    pass
                try:
                    proc.wait(timeout=2.0)
                except subprocess.TimeoutExpired:
                    _kill_proc(proc, new_session=new_session)
        finally:
            if proc.poll() is None:
                _kill_proc(proc, new_session=new_session)
            self._close_streams(proc)
            if stderr_thread is not None:
                stderr_thread.join(timeout=1.0)

    def _read_exact(self, stream, n):
        if n == 0:
            return b""
        out = bytearray()
        while len(out) < n:
            chunk = stream.read(n - len(out))
            if not chunk:
                raise EOFError(f"unexpected EOF from probe server ({len(out)}/{n} bytes)")
            out.extend(chunk)
        return bytes(out)

    def _call(self, opcode, payload: bytes, expected_len=None) -> bytes:
        with self._lock:
            if self._closed:
                raise ProbeError("ProbeClient is closed")
            last_exc = None
            for attempt in range(2):
                self._start_locked()
                proc = self._proc
                new_session = self._proc_new_session
                timed_out = threading.Event()

                def _on_rpc_timeout(p=proc, ns=new_session):
                    timed_out.set()
                    _kill_proc(p, new_session=ns)

                timer = threading.Timer(self._rpc_timeout, _on_rpc_timeout)
                timer.daemon = True
                timer.start()
                try:
                    proc.stdin.write(_HEADER_STRUCT.pack(opcode, len(payload)))
                    if payload:
                        proc.stdin.write(payload)
                    proc.stdin.flush()
                    status, rlen = _HEADER_STRUCT.unpack(self._read_exact(proc.stdout, 8))
                    if rlen > _MAX_REPLY_BYTES:
                        self._cleanup_proc_locked()
                        raise ProbeError(f"probe server reply length {rlen} exceeds limit {_MAX_REPLY_BYTES}")
                    body = self._read_exact(proc.stdout, rlen)
                    if status != STATUS_OK:
                        msg = body.decode("utf-8", "replace")
                        raise ProbeError(f"probe server opcode {opcode} error: {msg}")
                    if expected_len is not None and len(body) != expected_len:
                        self._cleanup_proc_locked()
                        raise ProbeError(
                            f"probe server opcode {opcode} returned {len(body)} bytes, expected {expected_len}"
                        )
                    return body
                except (EOFError, OSError) as exc:
                    last_exc = exc
                    self._cleanup_proc_locked()
                    if timed_out.is_set():
                        raise ProbeError(
                            f"probe server opcode {opcode} timed out after {self._rpc_timeout:g}s"
                        ) from exc
                    if attempt == 1:
                        raise ProbeError(f"probe server communication failed: {exc}") from exc
                finally:
                    timer.cancel()
            raise ProbeError(f"probe server failed: {last_exc}")

    def skeleton_batch(self, cases_bytes: bytes) -> bytes:
        """Execute DOA4 skeleton solver on `skeleton-cases.bin` bytes -> `skeleton-native.bin` bytes."""
        expected_len = None
        if len(cases_bytes) >= 4:
            count = struct.unpack_from(">I", cases_bytes, 0)[0]
            if len(cases_bytes) == 4 + count * _SKELETON_RECORD_SIZE:
                expected_len = count * _SKELETON_OUT_BYTES
        return self._call(OP_SKELETON_BATCH, cases_bytes, expected_len=expected_len)

    def palette_batch(self, pairs_bytes: bytes) -> bytes:
        """Execute DOA4 palette midpoint on `palette-batch.bin` bytes -> `palette-batch-native.bin` bytes."""
        expected_len = None
        if len(pairs_bytes) % _PALETTE_PAIR_BYTES == 0:
            expected_len = (len(pairs_bytes) // _PALETTE_PAIR_BYTES) * _PALETTE_OUT_BYTES
        return self._call(OP_PALETTE_BATCH, pairs_bytes, expected_len=expected_len)

    def close(self):
        atexit.unregister(self._atexit_cb)
        with self._lock:
            self._closed = True
            self._cleanup_proc_locked()
