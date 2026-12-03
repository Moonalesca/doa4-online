"""Start and stop a local d4ro-server for test runs (DOA4 real-online M1, plan Task 7).

    py -3 -I tools/rpo_server.py start --run-dir <dir> [--debug-delay-ms N] [--build ID ...] [--exe PATH] [--room-cap N] [--set KEY=N]...
    py -3 -I tools/rpo_server.py stop  --run-dir <dir>

start: refuses a --room-cap that is not a whole number from 1 to 16 (digits only, no sign or leading zero; the
server's own range, server/internal/app/app.go:183) and a --set that is not KEY=N (KEY one of SET_KEYS, N a whole
number from 1 without sign or leading zero, each key once) before anything else; refuses when TCP or UDP 7400 on
127.0.0.1 is bound; builds the Windows server into
<dir>/d4ro-server.exe unless --exe names one; makes <dir>/server.key with `d4ro-server keygen` when
missing (public key in <dir>/server.pub); writes <dir>/d4ro.json (listen_tcp and listen_udp
127.0.0.1:7400, data in <dir>/data, the --build ids served, debug_delay_ms passed through, and room_cap
only when --room-cap is given: without it the server keeps its default of 2 members a room; then each --set KEY=N
as an int, last, in the order given:
without --set no such key, so the server's own defaults); starts the
server hidden (no window), its log in <dir>/server.log; records the PID it launched in <dir>/server.pid;
waits for the server's first line and prints the addresses from it. It refuses a --run-dir inside this
checkout (the private key server.key is written there). The go binary is --go, else D4RO_GO, else go on PATH.
stop: ends the PID in <dir>/server.pid (that process only, after checking it is a d4ro-server) and
removes the file.
"""
import argparse
import json
import os
import re
import shutil
import socket
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)  # this checkout (tools/ is in it)
SERVER = os.path.join(REPO, "server")
HOST, PORT = "127.0.0.1", 7400
ADDR = f"{HOST}:{PORT}"
FIRST_LINE = re.compile(r"listening tcp (\S+) udp (\S+)")
CREATE_NO_WINDOW = 0x08000000
CREATE_NEW_PROCESS_GROUP = 0x00000200


def say(msg):
    print(f"rpo_server: {msg}", flush=True)


def port_in_use():
    """Names each of TCP/UDP 7400 that is bound: by a bind test on 127.0.0.1 and by netstat's table
    (which also shows a holder bound to 0.0.0.0)."""
    busy = []
    for kind, proto in ((socket.SOCK_STREAM, "TCP"), (socket.SOCK_DGRAM, "UDP")):
        s = socket.socket(socket.AF_INET, kind)
        try:
            if hasattr(socket, "SO_EXCLUSIVEADDRUSE"):
                s.setsockopt(socket.SOL_SOCKET, socket.SO_EXCLUSIVEADDRUSE, 1)
            s.bind((HOST, PORT))
        except OSError:
            busy.append(proto)
        finally:
            s.close()
    try:
        out = subprocess.run(["netstat", "-ano"], capture_output=True, text=True, timeout=30).stdout
        for line in out.splitlines():
            f = line.split()
            if len(f) >= 2 and f[0] in ("TCP", "UDP") and f[1].endswith(f":{PORT}") and f[0] not in busy:
                busy.append(f[0])
    except (OSError, subprocess.SubprocessError):
        pass
    return busy


def pid_is_server(pid):
    try:
        out = subprocess.run(["tasklist", "/FI", f"PID eq {pid}", "/FO", "CSV", "/NH"],
                             capture_output=True, text=True, timeout=30).stdout
    except (OSError, subprocess.SubprocessError):
        return False
    return any(line.startswith('"d4ro-server') and f'"{pid}"' in line for line in out.splitlines())


def default_go():
    """review T4: the go binary: D4RO_GO when set and not empty, else go on PATH (shutil.which); None when neither."""
    return os.environ.get("D4RO_GO") or shutil.which("go")


def inside_repo(path):
    """review T5: whether the absolute path `path` is this checkout's folder or under it, as text (case folded, '/' and
    '\\' alike, no link followed)."""
    a, r = os.path.normcase(os.path.normpath(path)), os.path.normcase(os.path.normpath(REPO))
    return a == r or a.startswith(r.rstrip("\\/") + os.sep)


def go_env():
    return dict(os.environ, GOFLAGS="-mod=mod", GOTOOLCHAIN="local", GOPROXY="off", GOTELEMETRY="off")


ROOM_CAP_RE = re.compile(r"[1-9][0-9]?")  # room-cap trial (RC-0, ruling R1): the whole text; then 1..16 (rooms.MaxCap)
ROOM_CAP_MAX = 16


def room_cap_problem(value):
    """The refusal text of a --room-cap value (a string as given), or None for one of 1..16 written without a sign, a
    leading zero or anything else (ASCII digits only: re's [0-9], not str.isdigit)."""
    if isinstance(value, str) and ROOM_CAP_RE.fullmatch(value) and int(value) <= ROOM_CAP_MAX:
        return None
    return f"rpo_server: refused: --room-cap {value} is not a whole number from 1 to {ROOM_CAP_MAX}"


# server limits Task 13 (SL-T13a): the server settings --set may write into d4ro.json (server/internal/app/app.go json
# tags); room_cap is not one of them (it has --room-cap). tools/rp_pair.py keeps equal copies of both (a check compares them).
SET_KEYS = ("tcp_conns", "tcp_conns_per_addr", "handshakes_per_addr", "handshakes", "refuse_slots",
            "new_players_per_addr_burst", "new_players_per_addr_per_h", "new_players_burst", "new_players_per_h",
            "relay_bytes_per_player_day", "max_rooms_per_addr")
SET_RE = re.compile(r"([a-z_]+)=([1-9][0-9]{0,9})")  # the whole text; at most 10 ASCII digits (fits Go's int and int64)


def set_problems(values):
    """(the refusal text of the first bad --set value, in argv order, or None; [(key, int)] in the given order). A value is
    KEY=N with KEY one of SET_KEYS and N a whole number from 1 without sign or leading zero; a key given twice is refused."""
    pairs, seen = [], set()
    for text in values or ():
        m = SET_RE.fullmatch(text) if isinstance(text, str) else None
        if not m or m.group(1) not in SET_KEYS:
            return (f"rpo_server: refused: --set {text} is not KEY=N with KEY one of {', '.join(SET_KEYS)} and N a whole "
                    "number from 1 written without sign or leading zero"), []
        if m.group(1) in seen:
            return f"rpo_server: refused: --set {m.group(1)} is given twice", []
        seen.add(m.group(1))
        pairs.append((m.group(1), int(m.group(2))))
    return None, pairs


def start(a):
    room_cap = getattr(a, "room_cap", None)  # room-cap trial: first, before the run folder or anything else is made
    if room_cap is not None:
        why = room_cap_problem(room_cap)
        if why:
            sys.exit(why)
    why, sets = set_problems(getattr(a, "set", None))  # server limits Task 13: checked with --room-cap, before anything
    if why:
        sys.exit(why)
    run = os.path.abspath(a.run_dir)
    if inside_repo(run):  # review T5: server.key (the private key) is written into the run folder
        sys.exit(f"rpo_server: refused: --run-dir {run} is inside this checkout {REPO}; the server's private key "
                 "server.key would be written there (give a folder outside the repository)")
    go = a.go or default_go()
    if not a.exe and not go:  # review T4
        sys.exit("rpo_server: no go binary: set D4RO_GO, put go on PATH, or give --go or --exe")
    os.makedirs(run, exist_ok=True)
    pid_file = os.path.join(run, "server.pid")
    if os.path.exists(pid_file):
        with open(pid_file) as f:
            old = f.read().strip()
        if old.isdigit() and pid_is_server(int(old)):
            sys.exit(f"rpo_server: a server started from {run} still runs (pid {old}); stop it first")
        os.remove(pid_file)
    busy = port_in_use()
    if busy:
        sys.exit(f"rpo_server: refused: {' and '.join(busy)} {PORT} is bound on this PC (another server or game run?)")

    exe = os.path.abspath(a.exe) if a.exe else os.path.join(run, "d4ro-server.exe")
    if not a.exe:
        subprocess.run([go, "build", "-o", exe, "./cmd/d4ro-server"], cwd=SERVER, env=go_env(), check=True)
    key = os.path.join(run, "server.key")
    pub_file = os.path.join(run, "server.pub")
    if not os.path.exists(key):
        pub = subprocess.run([exe, "keygen", "-out", run], capture_output=True, text=True, check=True).stdout.strip()
        with open(pub_file, "w", encoding="ascii") as f:
            f.write(pub + "\n")
    settings = {"listen_tcp": ADDR, "listen_udp": ADDR, "data_dir": os.path.join(run, "data"), "key_file": key,
                "builds": [{"id": b, "refuse_text": ""} for b in a.build], "debug_delay_ms": a.debug_delay_ms}
    if room_cap is not None:  # (without --room-cap no key at all: the file is as before, and the server keeps its default)
        settings["room_cap"] = int(room_cap)
    for name, value in sets:  # server limits Task 13: after every other key, in the order given (none: the file as before)
        settings[name] = value
    cfg = os.path.join(run, "d4ro.json")
    with open(cfg, "w", encoding="utf-8") as f:
        json.dump(settings, f, indent=1)
        f.write("\n")
    if not a.build:
        say("WARNING: no --build given: the server refuses every game build")

    log_path = os.path.join(run, "server.log")
    if os.path.exists(log_path):
        os.replace(log_path, os.path.join(run, "server.prev.log"))
    with open(log_path, "wb") as log:
        si = subprocess.STARTUPINFO()
        si.dwFlags |= subprocess.STARTF_USESHOWWINDOW
        si.wShowWindow = 0  # SW_HIDE
        p = subprocess.Popen([exe, "-config", cfg], stdin=subprocess.DEVNULL, stdout=log, stderr=log, cwd=run,
                             startupinfo=si, creationflags=CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP)
    with open(pid_file, "w", encoding="ascii") as f:
        f.write(f"{p.pid}\n")

    deadline = time.time() + 15
    while time.time() < deadline:
        with open(log_path, "rb") as f:
            text = f.read().decode("utf-8", "replace")
        first = text.splitlines()[0] if text else ""
        m = FIRST_LINE.search(first)
        if m:
            pub = open(pub_file).read().strip() if os.path.exists(pub_file) else "(server.pub missing)"
            say(f"pid {p.pid}: listening tcp {m.group(1)} udp {m.group(2)}; server public key {pub}")
            return
        if p.poll() is not None:
            os.remove(pid_file)
            sys.exit(f"rpo_server: the server ended (exit {p.returncode}) before its first line:\n{text[-2000:]}")
        time.sleep(0.1)
    sys.exit(f"rpo_server: no 'listening' line from pid {p.pid} within 15 s (it is left running; run stop)")


def stop(a):
    run = os.path.abspath(a.run_dir)
    pid_file = os.path.join(run, "server.pid")
    if not os.path.exists(pid_file):
        say(f"no server.pid in {run}: nothing to stop")
        return
    with open(pid_file) as f:
        pid = int(f.read().strip())
    if not pid_is_server(pid):
        os.remove(pid_file)
        say(f"pid {pid} is not a running d4ro-server: nothing ended, server.pid removed")
        return
    subprocess.run(["taskkill", "/PID", str(pid), "/F"], capture_output=True, text=True)
    deadline = time.time() + 10
    while pid_is_server(pid):
        if time.time() > deadline:
            sys.exit(f"rpo_server: pid {pid} still runs 10 s after taskkill")
        time.sleep(0.1)
    os.remove(pid_file)
    say(f"pid {pid} ended")


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("start")
    s.add_argument("--run-dir", required=True)
    s.add_argument("--debug-delay-ms", type=int, default=0)
    s.add_argument("--build", action="append", default=[], help="a build id the server serves (repeatable)")
    s.add_argument("--exe", help="a built d4ro-server.exe (default: build one into the run folder)")
    s.add_argument("--go", help="the go binary (default: D4RO_GO when set, else go on PATH)")
    s.add_argument("--room-cap", help="the members a room holds, 1 to 16, written into d4ro.json as room_cap (default: no "
                                      "room_cap key, so the server's own default of 2)")
    s.add_argument("--set", action="append", metavar="KEY=N",
                   help="a server limit written into d4ro.json as an int (repeatable; KEY one of " + ", ".join(SET_KEYS)
                        + "; N a whole number from 1; default: no key, so the server's own default)")
    t = sub.add_parser("stop")
    t.add_argument("--run-dir", required=True)
    a = ap.parse_args()
    start(a) if a.cmd == "start" else stop(a)


if __name__ == "__main__":
    main()
