"""Persistent subprocess worker pool using newline-delimited JSON over stdin/stdout (Task 5).

Standard library only; our code (MIT). Each pooled worker runs with isolated Python flags
and receives one JSON request per line, returning one JSON response line per job.
"""
import collections
import json
import os
import queue
import subprocess
import threading
import time

NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)
_STDERR_TAIL_LINES = 15
_CLOSE_GRACE_SECONDS = 2.0


def _default_end_tree(proc):
    from . import convert
    convert._end_tree(proc)


def _close_stream(stream):
    if stream is None:
        return
    try:
        stream.close()
    except (OSError, ValueError):
        pass


def _close_pipes(proc):
    _close_stream(proc.stdin)
    _close_stream(proc.stdout)
    _close_stream(proc.stderr)


class _Slot:
    """One persistent worker subprocess and its stdout/stderr reader threads."""

    def __init__(self, proc):
        self.proc = proc
        self.lines = queue.Queue()
        self.stderr_tail = collections.deque(maxlen=_STDERR_TAIL_LINES)
        self.stdout_thread = threading.Thread(target=self._read_stdout, daemon=True)
        self.stderr_thread = threading.Thread(target=self._read_stderr, daemon=True)

    def start_readers(self):
        self.stdout_thread.start()
        self.stderr_thread.start()

    def _read_stdout(self):
        try:
            stream = self.proc.stdout
            if stream is None:
                return
            for raw in iter(stream.readline, b""):
                self.lines.put(raw.decode("utf-8", "replace"))
        except (OSError, ValueError):
            pass
        finally:
            self.lines.put(None)

    def _read_stderr(self):
        try:
            stream = self.proc.stderr
            if stream is None:
                return
            for raw in iter(lambda: stream.readline(65536), b""):
                self.stderr_tail.append(raw.decode("utf-8", "replace").rstrip("\r\n"))
        except (OSError, ValueError):
            pass


class WorkerPool:
    """Bounded pool of persistent line-JSON worker subprocesses with tree-kill on timeout/crash."""

    def __init__(self, command, *, cwd=None, env=None, max_workers=1, end_tree=None):
        if max_workers < 1:
            raise ValueError("max_workers must be >= 1 (got %r)" % (max_workers,))
        self._command = list(command)
        self._cwd = cwd
        self._env = env
        self._max_workers = max_workers
        self._end_tree = _default_end_tree if end_tree is None else end_tree
        self._sem = threading.Semaphore(max_workers)
        self._idle = queue.LifoQueue()
        self._lock = threading.Lock()
        self._close_lock = threading.Lock()
        self._slots = set()
        self._closed = False

    def __enter__(self):
        return self

    def __exit__(self, exc_type, exc_val, exc_tb):
        self.close()
        return False

    def _spawn_slot(self):
        if os.name == "nt":
            extra = {"creationflags": NO_WINDOW}
        elif os.environ.get("DOA4_CHILD_JOB") == "1":
            extra = {}
        else:
            extra = {"start_new_session": True}
        proc = subprocess.Popen(
            self._command,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            cwd=self._cwd,
            env=self._env,
            **extra,
        )
        slot = _Slot(proc)
        with self._lock:
            if self._closed:
                _close_stream(proc.stdin)
                self._end_tree(proc)
                _close_pipes(proc)
                raise RuntimeError("WorkerPool is closed")
            self._slots.add(slot)
        slot.start_readers()
        return slot

    def _acquire_slot(self):
        while True:
            try:
                slot = self._idle.get_nowait()
            except queue.Empty:
                return self._spawn_slot()
            if slot.proc.poll() is None:
                return slot
            self._discard_slot(slot, kill=False)

    def _discard_slot(self, slot, *, kill=False):
        with self._lock:
            self._slots.discard(slot)
        _close_stream(slot.proc.stdin)
        if kill:
            self._end_tree(slot.proc)
        elif slot.proc.poll() is None:
            try:
                slot.proc.wait(timeout=_CLOSE_GRACE_SECONDS)
            except subprocess.TimeoutExpired:
                self._end_tree(slot.proc)
        slot.stdout_thread.join(timeout=1.0)
        slot.stderr_thread.join(timeout=1.0)
        _close_pipes(slot.proc)

    def run(self, request: dict, timeout: float) -> tuple[int | None, str | None]:
        """Execute one request dict on an idle or freshly spawned worker, returning (exit_code, error)."""
        if self._closed:
            raise RuntimeError("WorkerPool is closed")
        payload = (json.dumps(request) + "\n").encode("utf-8")
        self._sem.acquire()
        try:
            if self._closed:
                raise RuntimeError("WorkerPool is closed")
            try:
                slot = self._acquire_slot()
            except OSError as e:
                return None, "could not start the worker (%s)" % e

            try:
                slot.proc.stdin.write(payload)
                slot.proc.stdin.flush()
            except (BrokenPipeError, OSError, ValueError) as e:
                self._discard_slot(slot, kill=False)
                rc = slot.proc.returncode
                tail = "\n".join(slot.stderr_tail)
                reason = "worker pipe closed (%s)" % e
                return rc, ("%s: %s" % (reason, tail)) if tail else reason

            try:
                line = slot.lines.get(timeout=timeout)
            except queue.Empty:
                self._discard_slot(slot, kill=True)
                return None, "timeout after %g s" % timeout

            if line is None:
                self._discard_slot(slot, kill=False)
                rc = slot.proc.returncode
                tail = "\n".join(slot.stderr_tail)
                reason = ("worker exited before replying (exit code %d)" % rc
                          if rc is not None else "worker exited before replying")
                return rc, ("%s: %s" % (reason, tail)) if tail else reason

            try:
                resp = json.loads(line)
            except ValueError as e:
                self._discard_slot(slot, kill=True)
                return slot.proc.returncode, "malformed worker response (%s): %s" % (e, line.strip()[:200])

            if not isinstance(resp, dict) or "exit_code" not in resp or type(resp["exit_code"]) is not int:
                self._discard_slot(slot, kill=True)
                return slot.proc.returncode, "invalid worker response: %s" % line.strip()[:200]

            rc = resp["exit_code"]
            err = resp.get("error")
            if err is not None and not isinstance(err, str):
                err = str(err)

            with self._lock:
                can_reuse = not self._closed and slot.proc.poll() is None
                if can_reuse:
                    self._idle.put(slot)
            if not can_reuse:
                self._discard_slot(slot, kill=False)
            return rc, err
        finally:
            self._sem.release()

    def close(self):
        """Shut down all pooled worker processes cleanly, killing any stubborn process trees."""
        with self._close_lock:
            with self._lock:
                if self._closed:
                    return
                self._closed = True
                slots = list(self._slots)
                self._slots.clear()

            while True:
                try:
                    self._idle.get_nowait()
                except queue.Empty:
                    break

            for slot in slots:
                _close_stream(slot.proc.stdin)

            deadline = time.monotonic() + _CLOSE_GRACE_SECONDS
            for slot in slots:
                if slot.proc.poll() is None:
                    rem = max(0.0, deadline - time.monotonic())
                    try:
                        slot.proc.wait(timeout=rem)
                    except subprocess.TimeoutExpired:
                        pass

            for slot in slots:
                if slot.proc.poll() is None:
                    self._end_tree(slot.proc)
                slot.stdout_thread.join(timeout=1.0)
                slot.stderr_thread.join(timeout=1.0)
                _close_pipes(slot.proc)
