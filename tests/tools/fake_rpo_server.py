"""A stand-in for tools/rpo_server.py in the rp_pair checks (tests/tools/test_np_tools.py, section rp_pair, real online
Task 18): tools/rp_pair.py runs it as `<python> -I <SERVER_TOOL> start|stop --run-dir D ...` when a check replaces the
driver's SERVER_TOOL with this file. It binds NO port and starts no server.

    py -3 -I fake_rpo_server.py start --run-dir D [--build ID ...] [--debug-delay-ms N]
    py -3 -I fake_rpo_server.py stop  --run-dir D

Contract (one sentence, checked against tools/rpo_server.py start/stop and the server's log lines,
server/internal/app/app.go:351 and server/internal/logx/logx.go:64-88): start makes D, refuses while D/server.pid names a
child of its own that still runs, makes D/server.key and D/server.pub (64 hex digits and a newline) only when server.key is
missing (so a second start on the same D keeps the key), moves an old D/server.log to D/server.prev.log, starts a hidden
long-lived child (this file with `child`) whose pid it writes to D/server.pid, waits for the child's first log line and
prints `rpo_server: pid <pid>: listening tcp 127.0.0.1:7400 udp 127.0.0.1:7400; server public key <hex>`; the child writes
`<date> <time> listening tcp 127.0.0.1:7400 udp 127.0.0.1:7400` (the log package's LstdFlags prefix, as app.go:351 writes
it) and then a `<date> <time> counts fake_t=<epoch seconds> signins=0 udp_relayed=<k>` line every FAKE_RPO_COUNTS_EVERY
seconds (default 1; the real server writes one a minute, logx Tick), and ends itself after at most 120 s; stop ends the pid
in D/server.pid when it is a running child, removes the file and prints `rpo_server: pid <pid> ended` (exit 0), or prints
the real tool's "nothing to stop" lines when there is none.
Every call appends its arguments, joined by |, as one line `<verb> <args>` to D/fake_calls.txt, and start adds a line
`child <pid>`, so a check can assert the build and delay values, the order of the calls and that the child is gone.

Differences from the real tool (a hypothesis about it): no port check (the real start refuses when TCP or UDP 7400 is
bound), no Go build, no d4ro.json, no keygen program; the child is a Python process, not a d4ro-server.exe (the real stop
checks the image name with tasklist, this one only that the pid runs; for a pid that does not run both print the same
exit-0 text "pid <pid> is not a running d4ro-server: nothing ended, server.pid removed", and for a missing server.pid
"no server.pid in <run>: nothing to stop"); counts lines come every FAKE_RPO_COUNTS_EVERY
seconds instead of every 60 s, and their fields are made up; the real stop uses taskkill /F, this one TerminateProcess.

Bad days (environment variables; set and not empty = on):
  FAKE_RPO_START_FAIL=late    the child starts (server.pid written) but start exits 1 with the real tool's text "no
                              'listening' line from pid <pid> within 15 s (it is left running; run stop)"
  FAKE_RPO_START_FAIL=bound   start exits 1 with the real tool's port refusal, nothing started, no server.pid
  FAKE_RPO_BAD_PUB            start writes a server.pub that is not 64 hex digits (and otherwise starts well)
  FAKE_RPO_NO_COUNTS          the child writes no counts line
  FAKE_RPO_COUNTS_MAX=N       the child writes at most N counts lines
  FAKE_RPO_STOP_FAIL          stop exits 1 with the real tool's text "pid <pid> still runs 10 s after taskkill" and leaves
                              the child running
  FAKE_RPO_CHILD_DIES=S       the child ends itself after S seconds (a server that died during the run); stop then
                              prints the real tool's exit-0 text for a pid that does not run, "pid <pid> is not a
                              running d4ro-server: nothing ended, server.pid removed" (rpo_server.py:145-148)
  FAKE_RPO_STOP_RM_LOG        stop removes D/server.log after ending the child (a log the driver cannot copy; the real
                              tool never does this)
"""
import os
import subprocess
import sys
import time

CREATE_NO_WINDOW = 0x08000000
LISTEN = "listening tcp 127.0.0.1:7400 udp 127.0.0.1:7400"
LIFETIME_S = 120


def stamp():
    return time.strftime("%Y/%m/%d %H:%M:%S")


def say(msg):
    print(f"rpo_server: {msg}", flush=True)


def pid_alive(pid):
    import ctypes
    from ctypes import wintypes
    k32 = ctypes.WinDLL("kernel32", use_last_error=True)
    k32.OpenProcess.restype = wintypes.HANDLE
    k32.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
    k32.GetExitCodeProcess.argtypes = [wintypes.HANDLE, ctypes.POINTER(wintypes.DWORD)]
    k32.CloseHandle.argtypes = [wintypes.HANDLE]
    h = k32.OpenProcess(0x1000, False, pid)
    if not h:
        return False
    code = wintypes.DWORD()
    k32.GetExitCodeProcess(h, ctypes.byref(code))
    k32.CloseHandle(h)
    return code.value == 259


def end_pid(pid):
    import ctypes
    from ctypes import wintypes
    k32 = ctypes.WinDLL("kernel32", use_last_error=True)
    k32.OpenProcess.restype = wintypes.HANDLE
    k32.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
    k32.TerminateProcess.argtypes = [wintypes.HANDLE, wintypes.UINT]
    k32.CloseHandle.argtypes = [wintypes.HANDLE]
    h = k32.OpenProcess(0x0001, False, pid)
    if h:
        k32.TerminateProcess(h, 1)
        k32.CloseHandle(h)


def option(args, name, many=False):
    out = []
    for i, a in enumerate(args):
        if a == name and i + 1 < len(args):
            out.append(args[i + 1])
    return out if many else (out[-1] if out else None)


def record(run, line):
    with open(os.path.join(run, "fake_calls.txt"), "a", encoding="utf-8") as f:
        f.write(line + "\n")


def child(run):
    """The stand-in server: its first line, then a counts line every FAKE_RPO_COUNTS_EVERY seconds; ends after
    LIFETIME_S seconds whatever happens (an orphan never outlives the checks by long)."""
    log_path = os.path.join(run, "server.log")
    every = float(os.environ.get("FAKE_RPO_COUNTS_EVERY") or 1)
    most = os.environ.get("FAKE_RPO_COUNTS_MAX")
    most = int(most) if most else None
    if os.environ.get("FAKE_RPO_NO_COUNTS"):
        most = 0
    with open(log_path, "a", encoding="utf-8") as f:
        f.write(f"{stamp()} {LISTEN}\n")
    t0 = time.time()
    k = 0
    nxt = t0 + every
    lifetime = float(os.environ.get("FAKE_RPO_CHILD_DIES") or LIFETIME_S)
    while time.time() - t0 < min(lifetime, LIFETIME_S):
        time.sleep(0.05)
        if time.time() >= nxt:
            nxt += every
            if most is not None and k >= most:
                continue
            k += 1
            with open(log_path, "a", encoding="utf-8") as f:
                f.write(f"{stamp()} counts fake_t={time.time():.3f} signins=0 udp_relayed={k}\n")


def start(run, args):
    os.makedirs(run, exist_ok=True)
    record(run, "start " + "|".join(args))
    pid_file = os.path.join(run, "server.pid")
    if os.path.exists(pid_file):
        with open(pid_file) as f:
            old = f.read().strip()
        if old.isdigit() and pid_alive(int(old)):
            sys.exit(f"rpo_server: a server started from {run} still runs (pid {old}); stop it first")
        os.remove(pid_file)
    fail = os.environ.get("FAKE_RPO_START_FAIL", "")
    if fail == "bound":
        sys.exit("rpo_server: refused: TCP and UDP 7400 is bound on this PC (another server or game run?)")
    key = os.path.join(run, "server.key")
    pub_file = os.path.join(run, "server.pub")
    if not os.path.exists(key):
        seed = os.urandom(32)
        with open(key, "wb") as f:
            f.write(seed)
        with open(pub_file, "w", encoding="ascii") as f:
            f.write(seed.hex() + "\n")  # (a stand-in public key: 64 hex digits; the real one is derived from the seed)
    if os.environ.get("FAKE_RPO_BAD_PUB"):
        with open(pub_file, "w", encoding="ascii") as f:
            f.write("not-a-key\n")
    if not option(args, "--build", many=True):
        say("WARNING: no --build given: the server refuses every game build")
    log_path = os.path.join(run, "server.log")
    if os.path.exists(log_path):
        os.replace(log_path, os.path.join(run, "server.prev.log"))
    p = subprocess.Popen([sys.executable, "-I", os.path.abspath(__file__), "child", "--run-dir", run], stdin=subprocess.DEVNULL,
                         stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, cwd=run, creationflags=CREATE_NO_WINDOW)
    with open(pid_file, "w", encoding="ascii") as f:
        f.write(f"{p.pid}\n")
    record(run, f"child {p.pid}")
    if fail == "late":
        sys.exit(f"rpo_server: no 'listening' line from pid {p.pid} within 15 s (it is left running; run stop)")
    deadline = time.time() + 10
    while time.time() < deadline:
        try:
            with open(log_path, encoding="utf-8") as f:
                first = f.readline()
        except OSError:
            first = ""
        if LISTEN in first:
            pub = open(pub_file).read().strip()
            say(f"pid {p.pid}: listening tcp 127.0.0.1:7400 udp 127.0.0.1:7400; server public key {pub}")
            return
        time.sleep(0.05)
    sys.exit(f"rpo_server: no 'listening' line from pid {p.pid} within 10 s (it is left running; run stop)")


def stop(run, args):
    os.makedirs(run, exist_ok=True)
    record(run, "stop " + "|".join(args))
    pid_file = os.path.join(run, "server.pid")
    if not os.path.exists(pid_file):
        say(f"no server.pid in {run}: nothing to stop")
        return
    with open(pid_file) as f:
        pid = int(f.read().strip())
    if not pid_alive(pid):
        os.remove(pid_file)
        say(f"pid {pid} is not a running d4ro-server: nothing ended, server.pid removed")
        return
    if os.environ.get("FAKE_RPO_STOP_FAIL"):
        sys.exit(f"rpo_server: pid {pid} still runs 10 s after taskkill")
    end_pid(pid)
    deadline = time.time() + 10
    while pid_alive(pid):
        if time.time() > deadline:
            sys.exit(f"rpo_server: pid {pid} still runs 10 s after taskkill")
        time.sleep(0.05)
    os.remove(pid_file)
    if os.environ.get("FAKE_RPO_STOP_RM_LOG"):
        os.remove(os.path.join(run, "server.log"))
    say(f"pid {pid} ended")


def main():
    args = sys.argv[1:]
    verb = args[0] if args else ""
    run = option(args, "--run-dir")
    if verb not in ("start", "stop", "child") or not run:
        sys.exit("usage: fake_rpo_server.py start|stop --run-dir D [--build ID ...] [--debug-delay-ms N]")
    run = os.path.abspath(run)
    if verb == "child":
        child(run)
    elif verb == "start":
        start(run, args[1:])
    else:
        stop(run, args[1:])


if __name__ == "__main__":
    main()
