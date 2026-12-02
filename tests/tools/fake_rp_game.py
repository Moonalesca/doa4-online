"""A stand-in for dead_or_alive_4.exe in the rp_pair checks (tests/tools/test_np_tools.py, section rp_pair), started behind
fake_rp_game.cmd as tools/rp_pair.py starts the game.

Contract (one sentence, checked against the real copies' run folders np_runs/rp/t2/fix1/runs/rp2_d (DOA4_RP=log),
np_runs/rp/t2/runs/rp2_a (unset) and rp2_c (a refused `on`), and against src/net/np_session.cpp and src/retail/rp_log.cpp):
a record session that runs until it is asked to quit, writes the [doa4][RP] start lines into game.log in the real order and
shape (audio_mute from its own --audio_mute=true argument; switch refused, or live_calls.log not opened, or the mode line
DOA4_RP=log / DOA4_RP=on, printed only once the log is open, as rp_log.cpp AtStart of build rp5b prints it, then
live_calls.log / the DOA ONLINE block is lifted; the socket line of Task 5 under `on`), the dot-product self-test line, the title line
"[doa4][UPDATE] title: PRESS START on screen at swap N (...)" and a "[doa4][Prof]" line every 60 frames; writes
out/digest.d4d (the real header and rows, flushed when frame % 60 == 0, np_session.cpp WriteRows), out/rec.d4r (the real
header with the meta text holding fixes=<DOA4_NP_FIX>), out/np_log.txt and, with log or on, out/live_calls.log; takes
np_pad.on, np_shot.on and np_ctl.on from its out folder when frame % 15 == 0 (read, then delete: np_session.cpp Take and
PollRequests), queues pad lines behind each other, saves a shot as out/shots/fNNNNNN.png with "shot N saved", and ends on
a taken `quit` with "quit at frame N: quit frame" and exit 0 after a short tail (the real copy ends about 5 s later).

Like the real game (a GUI program, no console) it ignores console Ctrl-C / Ctrl-Break. Like the real runtime it widens its
own CPU mask at start (fake_game.process_affinity) and reports the mask it ends with.

It reports what it received into <run>/fake_report.txt (the run folder is the parent of DOA4_NP_DIR): its pid and parent
pid, arguments, cwd, every DOA4_, REX_ and SPDLOG_ variable, the SDL controller variable, the STARTUPINFO its creator passed (read from the
parent cmd.exe, which the tool started: fake_game.startup_info), whether it sits in a visible console, and its CPU mask.

Bad days (comma-separated suffixes of the run folder's name, e.g. FAKE_RP_NO_MUTE=_2 for copy 2 of a pair):
  FAKE_RP_NO_MUTE       no audio_mute line          FAKE_RP_MUTE_FALSE   audio_mute=false whatever the argument says
  FAKE_RP_NO_SOCKET     no socket line under on     FAKE_RP_NO_TITLE     never reaches the title line
  FAKE_RP_CRASH         ends at frame 30 with exit 3, no quit line
  FAKE_RP_IGNORE_QUIT   takes np_ctl.on and runs on  FAKE_RP_NEVER_TAKE   never takes a request file
  FAKE_RP_BADEXIT       a good quit, then exit 5     FAKE_RP_REFUSE       the switch is refused (one line, base build)
  FAKE_RP_NOT_OPENED    "live_calls.log not opened: ...; running as the base build"
  FAKE_RP_SHOT_FAIL     a shot request logs "shot N: no guest output yet" instead of saving
  FAKE_RP_HASH          writes out/rp_fight_hash.txt lines ("h 1 <frame> ...") every 30 frames
  FAKE_RP_HEARTBEAT     writes <run>/heartbeat.txt: one time.time() stamp a loop pass, and a line "h <stamp>" when the
                        first fight-hash line is written (match wait Task 6: a suspended process leaves a gap)
  FAKE_RP_WARN          logs the determinism layer's WARN line into np_log.txt (np_run.judge fails the run), else clean
  FAKE_RP_NO_FIXES      the recording's meta text has no fixes= line
  FAKE_RP_CHILD         starts a child process that waits 60 s (its pid goes into fake_report.txt as "child <pid>") and
                        otherwise runs and quits cleanly: a process of the copy's tree that outlives the copy
  FAKE_RP_STALL         writes no digest row after frame 60 (out/digest.d4d stops advancing) and otherwise runs on
  FAKE_RP_NO_DIAG       no "[doa4][RP] diagnostics on" line although DOA4_RP_DIAG=1
  FAKE_RP_NO_ANSWERS    no "[doa4][RP] answers: ..." line although DOA4_RP_ANSWERS names a file
  FAKE_RP_ANSWERS_OFF   the answers line counts one result line too many
  FAKE_RP_NO_MODE       no "[doa4][RP] DOA4_RP=<mode>: ..." line although the log is open
  FAKE_RP_MODE_OTHER    the mode line of the other mode (the `log` line under on, the `on` line under log)
  FAKE_RP_STATS_KEEP    the `on` mode line says "stats keep" although DOA4_RP_STATS=empty (a build that misread it)
  FAKE_RP_RPO_BUILTIN   the `online` mode line says "server built-in, key built-in" although DOA4_RPO_SERVER and
                        DOA4_RPO_KEY are set (Task 18)
  FAKE_RP_RPO_NOSHARE   rpo.log is written through ucrtbase _wfopen_s "ab" (no read sharing) and held open for the
                        copy's life, as the game opened it before review fix T1 (rp_log.cpp:181): no other program can
                        read it while the copy runs (hold_unshared)
Under DOA4_RP=online (Task 18, R181) it also writes <--user_data_root>/online/rpo.log (appended): this start's line
"1 f=0 rpo.log: start at <iso>, pid <pid>, appended" and "2 f=0 rpo start: offline: <the offline text>" (online_lines).
<pid> is the pid the driver holds, the .cmd wrapper's cmd.exe (os.getppid()): the wrapper and this script together stand
in for the game process, which writes its own pid (fix round 1, F1). Before it writes, it cuts a file over
FAKE_RP_RPO_KEEP bytes (default 1 MB, rpo_live.h kLogKeepBytes) to its last whole lines as rpo_live.cpp CutLog does, after
waiting FAKE_RP_RPO_DELAY seconds (default 0; a check uses it to let the driver read a carried file before the cut).
Task 5's lines (the build that reads these variables is Task 5's; the grammar is the driver's README): with the switch applied,
DOA4_RP_DIAG=1 prints "[doa4][RP] diagnostics on", and DOA4_RP_ANSWERS=<file> prints "[doa4][RP] answers: <s> skip, <r>
result" (a line is read without its outer spaces; blank lines and lines starting with # are nothing, a line whose first
word is skip is a skip line, every other line is a result line; an unreadable file prints "answers: not read: ...").
FAKE_RP_FIXES_TEXT (every copy): the fixes= value the meta text holds instead of DOA4_NP_FIX (the game names its fix set
itself, det::FixSetName, so the line can differ from the variable).
FAKE_RP_HASH_AFTER (seconds, every copy of FAKE_RP_HASH): the hash file is made only that long after the start, with the
real file's first line ("regions side0 side1 gen", src/retail/rp_hash.cpp WriteH) and the first h line right after it
(0 or unset: made empty at the start, its h lines from frame 0).
Pacing: FAKE_RP_FPS (default 120). FAKE_RP_LIFETIME (default 90 s): an orphan ends itself (exit 9).
"""
import datetime
import os
import signal
import struct
import sys
import threading
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # py -3 -I does not put the script's folder on the path
sys.dont_write_bytecode = True  # importing fake_game must not leave tests/tools/__pycache__ in the tree
import fake_game  # noqa: E402  (startup_info, process_affinity, console_window)

TITLE_FRAME = 20
CRASH_FRAME = 30
STALL_FRAME = 60  # FAKE_RP_STALL: the last frame whose digest row is written
AFTER_QUIT_S = 0.3
REGIONS = [("game_obj", 0x8320D110, 0x63B0), ("frame_ctr", 0x831013E4, 4)]


def arg(prefix):
    return next((a[len(prefix):] for a in sys.argv[1:] if a.startswith(prefix)), None)


OUT = os.environ["DOA4_NP_DIR"]
RUN = os.path.dirname(os.path.normpath(OUT))
NAME = os.path.basename(RUN)
GAME_LOG = arg("--log_file=")
TID = threading.get_ident() % 100000


def listed(var):
    return any(s and NAME.endswith(s) for s in os.environ.get(var, "").split(","))


def printable(value):
    """rp_switch.cpp Printable: the value's bytes (the process code page, as the game's getenv gives them) with each byte
    outside 0x20-0x7E written as \\xHH."""
    data = value.encode("mbcs" if os.name == "nt" else "utf-8", "replace")
    return "".join(chr(b) if 0x20 <= b <= 0x7E else "\\x%02X" % b for b in data)


def glog(text, level="info"):
    if not GAME_LOG:
        return
    stamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f")[:-3]
    with open(GAME_LOG, "a", encoding="utf-8") as f:
        f.write(f"[{stamp}] [{level}] [core] [t{TID}] {text}\n")


class NpLog:
    def __init__(self, path):
        self.f = open(path, "w", encoding="utf-8")

    def __call__(self, line):
        self.f.write(line + "\n")
        self.f.flush()  # np_session.cpp Log: every line is flushed


def report():
    try:
        show, flags = fake_game.startup_info(os.getppid())
        startup = f"show_window={show} flags={flags:#x}"
    except OSError as e:
        startup = f"startup unreadable: {e}"
    lines = [f"pid {os.getpid()}", f"ppid {os.getppid()}", "args " + "|".join(sys.argv[1:]), f"cwd {os.getcwd()}",
             f"startup {startup}", f"console-window {fake_game.console_window()}",
             f"affinity {fake_game.process_affinity():#x}",
             f"env SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT={os.environ.get('SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT', '(unset)')}"]
    # every DOA4_ variable, and the game's own log variables (REX_*, SPDLOG_*: sdk logging.cpp reads REX_LOG_LEVEL and
    # SPDLOG_LEVEL, which can hide the info lines the verdict needs)
    lines += [f"env {k}={v}" for k, v in sorted(os.environ.items()) if k.upper().startswith(("DOA4_", "REX_", "SPDLOG_"))]
    if listed("FAKE_RP_CHILD"):
        import subprocess
        child = subprocess.Popen([sys.executable, "-I", "-c", "import time; time.sleep(60)"], stdin=subprocess.DEVNULL,
                                 stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, creationflags=0x08000000)
        lines.append(f"child {child.pid}")
    with open(os.path.join(RUN, "fake_report.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def valid_name(name):
    return 1 <= len(name) <= 15 and all(c.isascii() and (c.isupper() or c.isdigit()) for c in name)


def switch_lines():
    """The [doa4][RP] lines of rp_log.cpp AtStart in their order; returns (lines, live_calls file or None)."""
    lines = []
    if not listed("FAKE_RP_NO_MUTE"):
        mute = "--audio_mute=true" in sys.argv[1:] and not listed("FAKE_RP_MUTE_FALSE")
        lines.append(f"[doa4][RP] audio_mute={'true' if mute else 'false'}")
    mode = os.environ.get("DOA4_RP", "")
    problems = []
    if mode not in ("", "off", "log", "on", "online"):
        problems.append(f"DOA4_RP={mode} is not off, log, on or online")
    index = os.environ.get("DOA4_RP_INDEX", "")
    name = os.environ.get("DOA4_RP_NAME", "")
    folder = os.environ.get("DOA4_RP_DIR", "")
    if mode == "on":
        if index not in ("1", "2"):
            problems.append("DOA4_RP_INDEX is missing (1 or 2)" if not index else f"DOA4_RP_INDEX={index} is not 1 or 2")
        if not valid_name(name):
            problems.append("DOA4_RP_NAME is missing (A-Z, 0-9, 1 to 15 characters)" if not name
                            else f"DOA4_RP_NAME={name} is not A-Z, 0-9, 1 to 15 characters")
        if not folder:
            problems.append("DOA4_RP_DIR is missing (a folder)")
        elif not os.path.isdir(folder):
            problems.append(f"DOA4_RP_DIR={folder} is not a folder")
    if mode and listed("FAKE_RP_REFUSE"):
        problems.append(f"DOA4_RP_DIR={folder} is not writable")
    if problems:
        lines.append(f"[doa4][RP] switch refused: {', '.join(problems)}; running as the base build")
        return lines, None
    if not mode or mode == "off":
        return lines, None
    if mode == "online":
        return online_lines(lines), None
    path = os.path.join(OUT, "live_calls.log")
    if listed("FAKE_RP_NOT_OPENED"):
        lines.append(f"[doa4][RP] live_calls.log not opened: {path}; running as the base build")
        return lines, None
    calls = open(path, "w", encoding="utf-8")
    # the mode line, only once the log is open (rp_log.cpp AtStart, N4), in the real shapes (build rp5b: line 62 of
    # np_runs/rp/t5/runs/rp5_log_1/game.log and of rp5_skipsignin_1/game.log)
    # (final review C3: the values as rp_switch.cpp Parse keeps them and rp_log.cpp prints them: ping and poke as numbers,
    # stats empty or keep, dir and answers through Printable; checked against np_runs/rp/t11/runs/rp13b_sv1_1/game.log line 63)
    ping, poke, answers = (os.environ.get(k) for k in ("DOA4_RP_PING", "DOA4_RP_POKE", "DOA4_RP_ANSWERS"))
    stats = "empty" if os.environ.get("DOA4_RP_STATS") == "empty" and not listed("FAKE_RP_STATS_KEEP") else "keep"
    on_line = (f"[doa4][RP] DOA4_RP=on: copy {index} name {name} dir {printable(folder)} ping {int(ping) if ping else 10} "
               f"poke {int(poke) if poke else 'none'} stats {stats} answers {printable(answers) if answers else 'none'}")
    log_line = "[doa4][RP] DOA4_RP=log: Live calls logged, nothing answered"
    if listed("FAKE_RP_MODE_OTHER"):
        lines.append(log_line if mode == "on" else on_line)
    elif not listed("FAKE_RP_NO_MODE"):
        lines.append(on_line if mode == "on" else log_line)
    lines.append(f"[doa4][RP] live_calls.log: {path}")
    lines.append("[doa4][RP] the DOA ONLINE block is lifted")
    if mode == "on" and not listed("FAKE_RP_NO_SOCKET"):
        n = int(index)
        lines.append(f"[doa4][RP] socket: copy {n} guest 10.99.0.{n}:1000 host 127.0.0.1:{7300 + n}")
    if os.environ.get("DOA4_RP_DIAG") == "1" and not listed("FAKE_RP_NO_DIAG"):
        lines.append("[doa4][RP] diagnostics on")
    answers = os.environ.get("DOA4_RP_ANSWERS")
    if answers and not listed("FAKE_RP_NO_ANSWERS"):
        lines.append(answers_line(answers))
    return lines, calls


def online_lines(lines):
    """Real online Task 12: the lines of DOA4_RP=online with no server answering (src/retail/rp_log.cpp AtStart and
    OnlineStart, src/retail/rpo_live.cpp AtPostSetup): the mode line once rpo.log (<user data>/online/rpo.log, the
    --user_data_root argument) is open, the offline start's line, then the lifted line. The mode line names the variables,
    never their values (rp_log.cpp:265-267: "server DOA4_RPO_SERVER" when it was given, "key DOA4_RPO_KEY" likewise).
    Task 18 (R181): rpo.log itself is written too, opened for append as rpo_live.cpp:159 / rp_log.cpp do, with this
    start's two first lines ("<seq> f=<frame> <text>", rp_log.cpp:85): "1 f=0 rpo.log: start at <ISO local>, pid <pid>,
    appended" (OnlineStartLine) and "2 f=0 rpo start: offline: <the offline text>" (the start's own line), so a wait on
    ud/online/rpo.log can be tested; nothing else is written into it. Bad days: FAKE_RP_NOT_OPENED (rpo.log not opened:
    the base build, no rpo.log), FAKE_RP_NO_MODE, FAKE_RP_MODE_OTHER (the `log` mode line instead), FAKE_RP_RPO_BUILTIN
    (Task 18: the mode line says "server built-in, key built-in" although DOA4_RPO_SERVER and DOA4_RPO_KEY are set, as a
    build that ignored them would)."""
    ud = next((a.split("=", 1)[1] for a in sys.argv[1:] if a.startswith("--user_data_root=")), "")
    path = os.path.join(ud, "online", "rpo.log")
    if listed("FAKE_RP_NOT_OPENED"):
        lines.append(f"[doa4][RP] rpo.log not opened: {printable(path)}; running as the base build")
        return lines
    offline = "DOA ONLINE is offline: the server did not answer. Restart the game to try again."
    os.makedirs(os.path.dirname(path), exist_ok=True)
    time.sleep(float(os.environ.get("FAKE_RP_RPO_DELAY") or 0))
    cut_rpo_log(path, int(os.environ.get("FAKE_RP_RPO_KEEP") or RPO_KEEP))
    # (the pid: the process the driver started and holds, the .cmd wrapper's cmd.exe, which with this script stands in
    # for the game process; the real game writes its own _getpid(), rp_log.cpp StartLine, which is the process the driver
    # started)
    start = (f"1 f=0 rpo.log: start at {datetime.datetime.now().isoformat(timespec='seconds')}, pid {os.getppid()}, "
             f"appended\n2 f=0 rpo start: offline: {offline}\n")
    if listed("FAKE_RP_RPO_NOSHARE"):
        hold_unshared(path, start.encode("utf-8"))
    else:
        with open(path, "a", encoding="utf-8", newline="\n") as f:
            f.write(start)
    server = os.environ.get("DOA4_RPO_SERVER")
    udp = os.environ.get("DOA4_RPO_UDP_PORT") or "7240"
    builtin = listed("FAKE_RP_RPO_BUILTIN")
    mode_line = (f"[doa4][RP] DOA4_RP=online: rpo.log {printable(path)}, server "
                 f"{'built-in' if builtin else 'DOA4_RPO_SERVER' if server else 'none (built-in empty)'}, key "
                 f"{'DOA4_RPO_KEY' if os.environ.get('DOA4_RPO_KEY') and not builtin else 'built-in'}, udp port {udp}")
    if listed("FAKE_RP_MODE_OTHER"):
        lines.append("[doa4][RP] DOA4_RP=log: Live calls logged, nothing answered")
    elif not listed("FAKE_RP_NO_MODE"):
        lines.append(mode_line)
    lines.append(f"[doa4][RPO] start: offline: {offline}")
    lines.append("[doa4][RP] the DOA ONLINE block is lifted")
    return lines


RPO_KEEP = 1 << 20  # rpo_live.h kLogKeepBytes: rpo.log is cut to its last 1 MB when the game opens it
HELD = []  # FAKE_RP_RPO_NOSHARE: the C runtime FILE* kept open for this process's life


def hold_unshared(path, data):
    """FAKE_RP_RPO_NOSHARE (review T1, R199): rpo.log opened the way src/retail/rp_log.cpp:181 OpenRpoLog opened it before
    review fix T1, ucrtbase _wfopen_s(&f, path, L"ab") (no read sharing: another program's open for reading is refused,
    PermissionError, while it is open), `data` written through it and flushed, and the file kept open until this process
    ends (the game keeps its rpo.log open for its whole run). The same CRT calls as reviewer T's probe
    (np_runs/ro/final_p12/reviewer_T/probe_share.py)."""
    import ctypes
    ucrt = ctypes.CDLL("ucrtbase")
    ucrt._wfopen_s.argtypes = [ctypes.POINTER(ctypes.c_void_p), ctypes.c_wchar_p, ctypes.c_wchar_p]
    ucrt._wfopen_s.restype = ctypes.c_int
    ucrt.fwrite.argtypes = [ctypes.c_char_p, ctypes.c_size_t, ctypes.c_size_t, ctypes.c_void_p]
    ucrt.fwrite.restype = ctypes.c_size_t
    ucrt.fflush.argtypes = [ctypes.c_void_p]
    fp = ctypes.c_void_p()
    rc = ucrt._wfopen_s(ctypes.byref(fp), path, "ab")
    if rc != 0 or not fp.value:
        raise OSError(f"fake_rp_game: _wfopen_s ab {path} failed: {rc}")
    if ucrt.fwrite(data, 1, len(data), fp) != len(data) or ucrt.fflush(fp) != 0:
        raise OSError(f"fake_rp_game: writing {path} through the CRT failed")
    HELD.append((ucrt, fp))


def cut_rpo_log(path, keep):
    """src/retail/rpo_live.cpp CutLog: a file over `keep` bytes keeps its last `keep` bytes from the first whole line
    in them (the byte before the kept span tells whether the span starts a line); written whole, then appended to."""
    try:
        with open(path, "rb") as f:
            data = f.read()
    except OSError:
        return
    if len(data) <= keep:
        return
    tail = data[len(data) - keep - 1:]
    tail = tail[1:] if tail[:1] == b"\n" else tail[tail.find(b"\n") + 1:] if b"\n" in tail else b""
    with open(path, "wb") as f:
        f.write(tail)


def answers_line(path):
    """The game's answers line for the file `path` (the grammar the driver's README gives)."""
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            rows = f.read().splitlines()
    except OSError as e:
        return f"[doa4][RP] answers: not read: {e}"
    skip = result = 0
    for row in rows:
        words = row.split()
        if not words or words[0].startswith("#"):
            continue
        if words[0] == "skip":
            skip += 1
        else:
            result += 1
    if listed("FAKE_RP_ANSWERS_OFF"):
        result += 1
    return f"[doa4][RP] answers: {skip} skip, {result} result"


def take(name):
    """np_session.cpp Take: the request's text, and the file deleted; None if it is not there."""
    path = os.path.join(OUT, name)
    if not os.path.exists(path):
        return None
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            text = f.read()
        os.remove(path)
    except OSError:
        return None
    return text


def pad_frames(text):
    """The frame count of pad lines (np_core.cpp ParseScript, the parts the checks use), or an error 'line N: ...'."""
    total = 0
    for n, line in enumerate(text.splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        w = line.split()
        head = w[0].upper()
        if head in ("CONNECT", "SHOT", "QUIT"):
            continue
        if head == "RANDOM" and len(w) >= 4 and w[1].isdigit():
            total += int(w[1])
            continue
        if not w[0].isdigit():
            return f"line {n}: unknown command '{w[0]}'"
        total += int(w[0])
    return total


def main():
    for sig in ("SIGINT", "SIGBREAK"):  # the real game is a GUI program: console control events never reach it
        if hasattr(signal, sig):
            signal.signal(getattr(signal, sig), signal.SIG_IGN)
    os.makedirs(OUT, exist_ok=True)
    report()
    glog("[doa4][LIFE] dot products: canonical NaN on")
    rp, calls = switch_lines()
    for line in rp:
        glog(line)
    np_log = NpLog(os.path.join(OUT, "np_log.txt"))
    script = os.environ.get("DOA4_NP_SCRIPT", "")
    np_log(f"script {script}: 0 frames")
    fixes = os.environ.get("FAKE_RP_FIXES_TEXT") or os.environ.get("DOA4_NP_FIX") or "none"
    meta = ("build=fakefakefakefake\ndata=fake\n" + ("" if listed("FAKE_RP_NO_FIXES") else f"fixes={fixes}\n")
            + "serial=default\nsweep=4\ntweaks=\n").encode()
    rec = open(os.path.join(OUT, "rec.d4r"), "wb")
    rec.write(b"D4NPREC1" + struct.pack("<IIQII", 2, 52, int(os.environ.get("DOA4_NP_SEED") or 1), 0, len(meta)) + meta)
    rec.flush()
    np_log(f"record: seed {os.environ.get('DOA4_NP_SEED')}, {len(meta)} bytes of meta")
    np_log("session on: record, sweep 4 blocks/frame, quit frame none")
    digest = open(os.path.join(OUT, "digest.d4d"), "wb")
    digest.write(b"D4NPDIG1" + struct.pack("<II", 1, len(REGIONS)))
    for rname, addr, length in REGIONS:
        digest.write(struct.pack("<II", addr, length) + rname.encode().ljust(24, bytes(1)))
    hash_path, hash_after = os.path.join(OUT, "rp_fight_hash.txt"), float(os.environ.get("FAKE_RP_HASH_AFTER") or 0)
    hashes = open(hash_path, "w", encoding="utf-8") if listed("FAKE_RP_HASH") and not hash_after else None
    heart = open(os.path.join(RUN, "heartbeat.txt"), "w", encoding="utf-8") if listed("FAKE_RP_HEARTBEAT") else None
    hash_lines = 0
    fps = float(os.environ.get("FAKE_RP_FPS") or 120)
    lifetime = float(os.environ.get("FAKE_RP_LIFETIME") or 90)
    t0 = time.time()
    seq = 0
    queued_until = 0
    quit_frame = None
    shots = []
    frame = 0

    def call(f, text):
        nonlocal seq
        if calls:
            seq += 1
            calls.write(f"{seq} f={f} {text}\n")
            calls.flush()

    while True:
        f = frame
        frame += 1
        if heart:
            heart.write(f"{time.time():.4f}\n")
            heart.flush()
        if not (listed("FAKE_RP_STALL") and f > STALL_FRAME):
            digest.write(struct.pack("<II", f, 0) + struct.pack("<2Q", 1000 + f, 2000 + f))
        rec.write(bytes(52))
        if f % 60 == 0:
            digest.flush()
            rec.flush()
        if f == 0:
            call(f, "NetDll_XNetStartup 0x1 @7018FD00 -> 0x0 sdk")
            call(f, "NetDll_WSAStartup 0x1 0x2 @7018FAF0 -> 0x0 sdk")
        if f % 30 == 0:
            call(f, "XamUserGetSigninState 0x0 -> 0x1 sdk")
            if hashes is None and hash_after and listed("FAKE_RP_HASH") and time.time() - t0 >= hash_after:
                hashes = open(hash_path, "w", encoding="utf-8")
                hashes.write("regions side0 side1 gen\n")
            if hashes:
                hashes.write(f"h 1 {f} {f * 3} 0011223344556677 8899aabbccddeeff\n")
                hashes.flush()
                if heart and hash_lines == 0:
                    heart.write(f"h {time.time():.4f}\n")
                    heart.flush()
                hash_lines += 1
        if f % 15 == 0 and not listed("FAKE_RP_NEVER_TAKE"):
            text = take("np_pad.on")
            if text is not None:
                got = pad_frames(text)
                if isinstance(got, str):
                    np_log("np_pad.on: " + got)
                else:
                    start = max(f, queued_until)
                    queued_until = start + got
                    np_log(f"np_pad.on: {got} frames from frame {start}")
            if take("np_shot.on") is not None:
                shots.append(f)
            text = take("np_ctl.on")
            if text is not None and text.startswith("quit") and not listed("FAKE_RP_IGNORE_QUIT"):
                quit_frame = f
        for s in shots:
            if listed("FAKE_RP_SHOT_FAIL"):
                np_log(f"shot {s}: no guest output yet")
            else:
                os.makedirs(os.path.join(OUT, "shots"), exist_ok=True)
                with open(os.path.join(OUT, "shots", f"f{s:06d}.png"), "wb") as png:
                    png.write(b"\x89PNG stand-in")
                np_log(f"shot {s} saved")
        shots = []
        if f == TITLE_FRAME and not listed("FAKE_RP_NO_TITLE"):
            glog(f"[doa4][INTRO] first title logo draw at swap {f} frame {f + 1} (lr 823BFCF4, main thread 0x6)")
            glog(f"[doa4][UPDATE] title: PRESS START on screen at swap {f} (last drawn at swap {f})")
        if f % 60 == 0 and f:
            glog(f"[doa4][Prof] swaps/s=720 dt_ms=1000 fibers=7 stalled>100ms=0 >500ms=0 worst_age=0ms frame={f}")
        if listed("FAKE_RP_WARN") and f == CRASH_FRAME:
            np_log(fake_game.KEEPALIVE_WARN)
        if listed("FAKE_RP_CRASH") and f == CRASH_FRAME:
            np_log("stand-in game: crashing")
            sys.exit(3)
        if quit_frame is not None and f >= quit_frame:
            np_log(f"quit at frame {f}: quit frame")
            np_log("determinism layer off: lockstep audio never held")
            digest.close()
            rec.close()
            glog(f"[doa4][NP] quit at frame {f}: quit frame")
            time.sleep(AFTER_QUIT_S)  # the real copy calls on for about 5 s (300 frames) before the process ends
            sys.exit(5 if listed("FAKE_RP_BADEXIT") else 0)
        if time.time() - t0 > lifetime:
            np_log("stand-in game: lifetime over")
            sys.exit(9)
        time.sleep(max(0.0, t0 + frame / fps - time.time()))


if __name__ == "__main__":
    main()
