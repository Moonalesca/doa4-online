"""Makes the PGO profile (docs/PGO.md): a persistent instrumented build, parallel headless training fights, merge, pgo/ written.

  py -3 -I tools/pgo_recipe.py --worktree W --sdk S --out DIR --tag-prefix P --toml FILE --userdata UD [--cache C]
                               [--jobs 4] [--vsync] [--platform windows|linux]
                               [--timeout 1800] [--llvm-bin "C:/Program Files/LLVM/bin"]

Steps, each one line with its time in DIR/recipe.log, which ends with 'recipe done' or 'recipe stopped: <why>':
  1. refusals before anything runs: FILE has the line 'audio_mute = true' (training runs are muted), DIR is fresh (no
     DIR/runs, no .profraw anywhere under DIR/prof), no dead_or_alive_4 runs, and W's game tree equals its HEAD
     (pgo_source_id.py compute);
  2. the persistent instrumented build <P>I in out/build/<platform>-amd64-pgo-gen using path-free -fprofile-generate
     (Windows: np_build.bat configure-pgo-gen / build-pgo-gen <P>I; Linux: cmake --preset linux-amd64-pgo-gen with
     clang-23 + libc++), FILE copied into its snapshot;
  3. the training records tag, single, single_c, single_savanna run in parallel (--jobs 4, --headless=true,
     --vsync=false unless --vsync) with per-script LLVM_PROFILE_FILE=DIR/prof/<script>/%p_%m.profraw. A run is good
     only if np_run.py exits 0, its run_result.txt starts with 'status ok', its np_log.txt has
     'pgo dump: exe 0, dlls N/N' (N > 0) and exact 1+N .profraw files in DIR/prof/<script>/. On timeout or failure,
     all active sibling process trees and snapshot games are killed cleanly;
  4. llvm-profdata merge into DIR/<profdata>, llvm-profdata show (and the --covered count) into DIR/profile_summary.txt;
  5. W's game tree is still the one of step 1; DIR/<profdata> and source file are written to W/pgo/. Nothing is committed.
"""
import argparse
import concurrent.futures
import datetime
import glob
import os
import re
import shutil
import signal
import subprocess
import sys
import threading

HERE = os.path.dirname(os.path.abspath(__file__))
SCRIPTS = ("tag", "single", "single_c", "single_savanna")
DUMP_RE = re.compile(r"pgo dump: exe 0, dlls (\d+)/(\d+)\s*$")
# names=portable: the instrumented build always passes the path-free naming flags
# (pgo_source_id.NAMES_FLAG and the MACRO_ROOTS maps), so a source id naming another mode is not one this recipe made.
# Accepts both Windows (23.1.4) and Linux (23) LLVM version lines from pgo_source_id.py compute.
SOURCE_RE = re.compile(r"game=[0-9a-f]{64}\nsdk=[0-9a-f]{40}\nllvm=\d+(?:\.\d+)*\nnames=portable\n")
NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)
LINUX_SDK_TARGETS = (
    "rexbase", "rexppc", "rexkernel", "rexapp", "rexfilesystem", "rexapu", "rexhid", "rexui",
    "rexgpu", "rexxam", "rexxbdm", "rexgpu-xenos-null", "rexgpu-xenos-vulkan",
    "rexapu-sdl3", "rexhid-sdl3", "rexui-sdl3",
)


class Stop(Exception):
    pass


# ---- pure parts (tests/tools/test_release_tools.py) -----------------------------------------------------------------

def judge_run(exit_code, run_result, np_log, profraw_count, *, platform="windows", min_linux_profraw=16):
    """(good, why) for one training run. run_result / np_log: the files' text, or None when missing."""
    if exit_code != 0:
        return False, f"np_run.py exit {exit_code}"
    first = run_result.splitlines()[0].strip() if run_result and run_result.splitlines() else None
    if first != "status ok":
        return False, f"run_result.txt status line is {first!r}, not 'status ok'"
    dump = [l for l in (np_log or "").splitlines() if "pgo dump:" in l]
    matched = [DUMP_RE.search(l) for l in dump]
    if platform == "linux":
        good_dump = next((m for m in matched if m and m.group(1) == m.group(2)), None)
        if not good_dump:
            return False, f"np_log.txt has no 'pgo dump: exe 0, dlls N/N' line (pgo dump lines: {dump})"
        total = int(good_dump.group(2))
        if total > 0:
            want_raw = 1 + total
            if profraw_count != want_raw:
                return False, f"{profraw_count} .profraw files came, not {want_raw} (the exe's and {total} runtime .so's)"
        elif profraw_count < min_linux_profraw:
            return False, f"{profraw_count} .profraw files came, expected >={min_linux_profraw} (exe + ELF runtime .so destructors)"
        return True, "good"
    good_dump = next((m for m in matched if m and int(m.group(2)) > 0 and m.group(1) == m.group(2)), None)
    if not good_dump:
        return False, f"np_log.txt has no 'pgo dump: exe 0, dlls N/N' line (pgo dump lines: {dump})"
    want_raw = 1 + int(good_dump.group(2))
    if profraw_count != want_raw:
        return False, f"{profraw_count} .profraw files came, not {want_raw} (the exe's and {good_dump.group(2)} runtime DLLs')"
    return True, "good"


def stray_profraw(folder):
    """The .profraw files directly in folder (not those moved into a script's subfolder), sorted."""
    if not os.path.isdir(folder):
        return []
    return sorted(n for n in os.listdir(folder) if n.endswith(".profraw") and os.path.isfile(os.path.join(folder, n)))


def reused_out(out):
    """Why the --out folder is not fresh (an earlier recipe's runs/ or a .profraw anywhere under prof/), or None."""
    runs = os.path.join(out, "runs")
    if os.path.exists(runs):
        return f"{runs} exists (an earlier recipe's runs): give a new --out"
    for dirpath, _dirs, names in os.walk(os.path.join(out, "prof")):
        for n in sorted(names):
            if n.endswith(".profraw"):
                return f"{os.path.join(dirpath, n)} is left from an earlier run: give a new --out"
    return None


def parse_procs(text):
    """[(pid, image path or None)] from lines 'pid|path' (the PowerShell query in Recipe.game_processes)."""
    procs = []
    for line in text.splitlines():
        pid, sep, path = line.strip().partition("|")
        if sep and pid.isdigit():
            procs.append((int(pid), path.strip() or None))
    return procs


def games_in_snapshot(procs, snapshot, exe_name="dead_or_alive_4.exe"):
    """The pids of game processes whose image is inside the snapshot folder. A game started from
    anywhere else (another session's worktree, a player's copy) or with no readable path is never listed."""
    snap = os.path.normcase(os.path.normpath(os.path.realpath(snapshot))).rstrip(os.sep) + os.sep
    want = os.path.normcase(exe_name)
    pids = []
    for pid, path in procs:
        if not path:
            continue
        p = os.path.normcase(os.path.normpath(os.path.realpath(path)))
        if os.path.basename(p) == want and p.startswith(snap):
            pids.append(pid)
    return pids


def toml_muted(text):
    return any(line.strip() == "audio_mute = true" for line in text.splitlines())


def source_text(compute_output):
    """pgo/source*.txt's text from pgo_source_id.py compute's output: its four lines, LF; ValueError otherwise."""
    text = compute_output.replace("\r\n", "\n")
    if not SOURCE_RE.fullmatch(text):
        raise ValueError(f"not the four lines of a source id: {compute_output!r}")
    return text


def profile_env(prof_dir, script):
    """Forward-slash LLVM_PROFILE_FILE pattern isolated to one training script's subfolder."""
    base = os.path.abspath(os.path.join(prof_dir, script)).replace("\\", "/").rstrip("/")
    return f"{base}/%p_%m.profraw"


def train_args(script, exe, userdata, runs, prof_dir, timeout, cache=None, vsync=False, gpu_driver=None):
    """Command-line argv for tools/np_run.py record for one training script."""
    cmd = [
        sys.executable, "-I", "-B", os.path.join("tools", "np_run.py"),
        "record", f"train_{script}",
        "--script", os.path.join("tools", "np_scripts", f"{script}.txt"),
        "--exe", exe,
        "--userdata", userdata,
        "--runs", runs,
        "--arg=--headless=true",
    ]
    if gpu_driver:
        cmd.append(f"--arg=--gpu.driver={gpu_driver}")
    if not vsync:
        # Uncap headless training: disable 60 Hz vblank and real-time 48 kHz lockstep audio wait (audio still mixes).
        cmd += ["--arg=--vsync=false", "--env", "DOA4_NP_FIX=all-audio"]
    cmd += ["--env", f"LLVM_PROFILE_FILE={profile_env(prof_dir, script)}", "--timeout", str(timeout)]
    if cache:
        cmd += ["--cache", cache]
    return cmd


# ---- the run --------------------------------------------------------------------------------------------------------

class Recipe:
    def __init__(self, args):
        self.a = args
        self.out = os.path.abspath(args.out)
        self.wt = os.path.abspath(args.worktree)
        self.sdk = os.path.abspath(args.sdk)
        self.prof = os.path.join(self.out, "prof")
        self.tag = args.tag_prefix + "I"
        self.log_path = os.path.join(self.out, "recipe.log")
        self.instrumented = False  # set only if a shared build dir is instrumented (legacy / configure_off compat)
        self.platform = getattr(args, "platform", None) or ("windows" if sys.platform == "win32" else "linux")
        self.jobs = max(1, int(getattr(args, "jobs", 4)))
        self.vsync = bool(getattr(args, "vsync", False))
        gpu_drv = getattr(args, "gpu_driver", None)
        self.gpu_driver = ("null" if self.platform == "linux" else None) if gpu_drv is None else (gpu_drv or None)
        self.clang = getattr(args, "clang", "clang-23")
        self.clangxx = getattr(args, "clangxx", "clang++-23")
        self._log_lock = threading.Lock()
        self._proc_lock = threading.Lock()
        self._active_procs = set()
        self._abort = threading.Event()

    def profile_dest_names(self):
        if self.platform == "linux":
            return ("doa4-linux.profdata", "source-linux.txt")
        return ("doa4.profdata", "source.txt")

    def log(self, text):
        with self._log_lock:
            os.makedirs(self.out, exist_ok=True)
            with open(self.log_path, "a", encoding="utf-8", newline="\n") as f:
                f.write(f"{datetime.datetime.now():%Y-%m-%d %H:%M:%S} {text}\n")

    def compute(self, sdk_head):
        cmd = [sys.executable, "-I", "-B", os.path.join(self.wt, "tools", "pgo_source_id.py"), "compute",
               "--repo", self.wt, "--sdk", sdk_head, "--platform", self.platform]
        kw = {"capture_output": True, "text": True}
        if sys.platform == "win32":
            kw["creationflags"] = NO_WINDOW
        p = subprocess.run(cmd, **kw)
        if p.returncode != 0:
            raise Stop(f"pgo_source_id.py compute: exit {p.returncode}: {(p.stdout + p.stderr).strip()}")
        try:
            return source_text(p.stdout)
        except ValueError as e:
            raise Stop(f"pgo_source_id.py compute: {e}")

    def _kill_proc_tree(self, p):
        if p.poll() is not None:
            return "exit 0 (already exited)"
        if sys.platform == "win32":
            return self.quiet(["taskkill", "/PID", str(p.pid), "/T", "/F"])
        try:
            os.killpg(p.pid, signal.SIGTERM)
            try:
                p.wait(timeout=0.5)
                return "exit 0 (SIGTERM)"
            except subprocess.TimeoutExpired:
                pass
            if p.poll() is None:
                os.killpg(p.pid, signal.SIGKILL)
            return "exit 0"
        except ProcessLookupError:
            return "exit 0 (already exited)"
        except OSError as e:
            try:
                if p.poll() is None:
                    p.kill()
            except OSError:
                pass
            return f"killpg failed: {e}"

    def _abort_active(self, snapshot=None):
        with self._proc_lock:
            self._abort.set()
            procs = list(self._active_procs)
        for p in procs:
            self._kill_proc_tree(p)
        if snapshot:
            self.kill_snapshot_games(snapshot)

    def to_log(self, name, cmd, env=None, cwd=None, timeout=None):
        """Runs cmd with its output in DIR/<name>, an 'exit N' line appended; returns the exit code."""
        path = os.path.join(self.out, name)
        os.makedirs(self.out, exist_ok=True)
        with open(path, "wb") as f:
            if self._abort.is_set():
                f.write(b"aborted before launch\n")
                code = "aborted"
                p = None
            else:
                popen_kw = {"stdout": f, "stderr": subprocess.STDOUT, "env": env, "cwd": cwd}
                if sys.platform == "win32":
                    popen_kw["creationflags"] = NO_WINDOW
                else:
                    popen_kw["start_new_session"] = True
                try:
                    p = subprocess.Popen(cmd, **popen_kw)
                except OSError as e:
                    f.write(f"could not start: {e}\n".encode("utf-8"))
                    p = None
                    code = "not started"
            if p is not None:
                aborted_now = False
                with self._proc_lock:
                    if self._abort.is_set():
                        aborted_now = True
                    else:
                        self._active_procs.add(p)
                if aborted_now:
                    self._kill_proc_tree(p)
                    try:
                        p.wait(timeout=60)
                    except subprocess.TimeoutExpired:
                        p.kill()
                    code = "aborted"
                else:
                    try:
                        code = p.wait(timeout=timeout)
                    except subprocess.TimeoutExpired:
                        code = "timeout"
                        k = self._kill_proc_tree(p)
                        verb = "taskkill /T /F" if sys.platform == "win32" else "killpg SIGKILL"
                        self.log(f"{name}: timeout after {timeout} s: {verb} of pid {p.pid}: {k}")
                        try:
                            p.wait(timeout=60)
                        except subprocess.TimeoutExpired:
                            p.kill()
                    finally:
                        with self._proc_lock:
                            self._active_procs.discard(p)
        with open(path, "ab") as f:
            f.write(f"exit {code}\n".encode("ascii"))
        return code

    def quiet(self, cmd, timeout=120):
        """Runs a short helper hidden; returns 'exit N' with its output's first line, or why it did not run."""
        kw = {"capture_output": True, "text": True, "errors": "replace", "timeout": timeout}
        if sys.platform == "win32":
            kw["creationflags"] = NO_WINDOW
        try:
            p = subprocess.run(cmd, **kw)
        except (OSError, subprocess.TimeoutExpired) as e:
            return f"did not run: {e}"
        first = (p.stdout + p.stderr).strip().splitlines()
        return f"exit {p.returncode}" + (f" ({first[0]})" if first else "")

    def game_processes(self):
        """[(pid, image path or None)] of every running game process."""
        if sys.platform == "win32":
            q = ("Get-CimInstance Win32_Process | Where-Object { $_.Name -eq 'dead_or_alive_4.exe' } | "
                 "ForEach-Object { [string]$_.ProcessId + '|' + [string]$_.ExecutablePath }")
            try:
                p = subprocess.run(["powershell", "-NoProfile", "-NonInteractive", "-Command", q], capture_output=True,
                                   text=True, errors="replace", timeout=120, creationflags=NO_WINDOW)
            except (OSError, subprocess.TimeoutExpired) as e:
                self.log(f"game process query did not run: {e}")
                return []
            return parse_procs(p.stdout)
        procs = []
        if os.path.isdir("/proc"):
            for entry in os.listdir("/proc"):
                if not entry.isdigit():
                    continue
                try:
                    exe = os.readlink(f"/proc/{entry}/exe")
                except OSError:
                    continue
                if os.path.basename(exe) == "dead_or_alive_4":
                    procs.append((int(entry), exe))
        return procs

    def kill_snapshot_games(self, snapshot):
        """After a timed-out/aborted run: kills, by pid, any game still running from the instrumented snapshot."""
        exe_name = "dead_or_alive_4.exe" if sys.platform == "win32" else "dead_or_alive_4"
        for pid in games_in_snapshot(self.game_processes(), snapshot, exe_name=exe_name):
            if sys.platform == "win32":
                k = self.quiet(["taskkill", "/PID", str(pid), "/F"])
                self.log(f"killed {exe_name} pid {pid} started from {snapshot}: taskkill {k}")
            else:
                try:
                    os.kill(pid, signal.SIGKILL)
                    self.log(f"killed {exe_name} pid {pid} started from {snapshot}: SIGKILL")
                except OSError as e:
                    self.log(f"kill {exe_name} pid {pid} failed: {e}")

    def configure_off(self):
        """np_build.bat configure with DOA4_PGO=off, so the shared build tree is plain again; its exit goes into recipe.log."""
        env = dict(os.environ, DOA4_SDK=self.sdk.replace("\\", "/"), DOA4_PGO="off")
        bat = os.path.join(self.wt, "tools", "np_build.bat")
        code = self.to_log("configure_off.log", ["cmd", "/d", "/c", bat, "configure"], env=env, cwd=self.wt, timeout=1800)
        if code == 0:
            self.log("configure off: exit 0 (the build tree is plain again)")
        else:
            self.log(f"configure off: exit {code}: the build tree may still be instrumented; pgo/ is kept; "
                     f"run DOA4_PGO=off tools\\np_build.bat configure before any other build (see configure_off.log)")

    def end(self, reason):
        """The last steps: the off configure if a shared build dir was instrumented, then 'recipe done' or 'recipe stopped'."""
        if self.instrumented:
            try:
                self.configure_off()
            except Exception as e:  # the off configure never hides the recipe's own outcome
                self.log(f"configure off: {type(e).__name__}: {e}")
        self.log("recipe done" if reason is None else f"recipe stopped: {reason}")

    def game_running(self):
        if sys.platform == "win32":
            p = subprocess.run(["tasklist", "/FI", "IMAGENAME eq dead_or_alive_4.exe", "/NH"], capture_output=True,
                               text=True, creationflags=NO_WINDOW)
            return "dead_or_alive_4.exe" in p.stdout.lower()
        return bool(self.game_processes())

    def _find_llvm_profdata(self):
        if self.platform == "windows":
            cand = os.path.join(self.a.llvm_bin, "llvm-profdata.exe")
            if os.path.isfile(cand):
                return cand
            raise Stop(f"{cand} not found (--llvm-bin)")
        candidates = []
        if getattr(self.a, "llvm_bin", None):
            candidates += [
                os.path.join(self.a.llvm_bin, "llvm-profdata-23"),
                os.path.join(self.a.llvm_bin, "llvm-profdata"),
            ]
        for tool in ("llvm-profdata-23", "llvm-profdata"):
            found = shutil.which(tool)
            if found:
                candidates.append(found)
        for c in candidates:
            if os.path.isfile(c):
                return c
        raise Stop("llvm-profdata-23 / llvm-profdata not found (--llvm-bin or PATH)")

    def preflight(self):
        try:
            with open(self.a.toml, "r", encoding="utf-8", errors="replace") as f:
                muted = toml_muted(f.read())
        except OSError as e:
            raise Stop(f"--toml {self.a.toml} could not be read: {e}")
        if not muted:
            raise Stop(f"--toml {self.a.toml} has no line 'audio_mute = true' (training runs are muted)")
        reused = reused_out(self.out)
        if reused:
            raise Stop(reused)
        wt_marker = os.path.join(self.wt, "tools", "np_build.bat") if self.platform == "windows" else os.path.join(self.wt, "CMakePresets.json")
        for what, path in (("--worktree", wt_marker), ("--userdata", self.a.userdata), ("--sdk", self.sdk)):
            if not os.path.exists(path):
                raise Stop(f"{what}: {path} not found")
        llvm_profdata = self._find_llvm_profdata()
        if self.game_running():
            raise Stop("a dead_or_alive_4 process is already running (would contend with training runs): close it first")
        kw = {"capture_output": True, "text": True}
        if sys.platform == "win32":
            kw["creationflags"] = NO_WINDOW
        p = subprocess.run(["git", "-C", self.sdk, "rev-parse", "HEAD"], **kw)
        if p.returncode != 0:
            raise Stop(f"git rev-parse HEAD in {self.sdk}: exit {p.returncode}")
        return p.stdout.strip(), llvm_profdata

    def _build_windows(self):
        env = dict(os.environ, DOA4_SDK=self.sdk.replace("\\", "/"), LLVM_PROFILE_FILE=os.devnull)
        env.pop("DOA4_PGO", None)
        bat = os.path.join(self.wt, "tools", "np_build.bat")
        code = self.to_log(f"{self.tag}_configure.log", ["cmd", "/d", "/c", bat, "configure-pgo-gen"], env=env, cwd=self.wt)
        with open(os.path.join(self.out, f"{self.tag}_configure.log"), encoding="utf-8", errors="replace") as f:
            pgo_line = next((l.strip() for l in f if l.startswith("pgo: ")), None)
        self.log(f"configure {self.tag}: exit {code}, {pgo_line}")
        if code != 0 or not (pgo_line or "").startswith("pgo: gen "):
            raise Stop(f"configure of {self.tag} failed (exit {code}, {pgo_line}); see {self.tag}_configure.log")
        code = self.to_log(f"{self.tag}_build.log", ["cmd", "/d", "/c", bat, "build-pgo-gen", self.tag], env=env, cwd=self.wt)
        self.log(f"build {self.tag}: exit {code}")
        if code != 0:
            raise Stop(f"build of {self.tag} failed (exit {code}); see {self.tag}_build.log")
        snap = os.path.join(self.wt, "out", "build", "win-amd64-pgo-gen", "np_bin", self.tag)
        shutil.copyfile(self.a.toml, os.path.join(snap, "dead_or_alive_4.toml"))
        self.log(f"toml copied into {snap}")
        return os.path.join(snap, "dead_or_alive_4.exe")

    def _build_linux(self):
        wt_root = self.wt.replace("\\", "/").rstrip("/")
        sdk_root = self.sdk.replace("\\", "/").rstrip("/")
        pgo_flags = (
            "-fprofile-generate -DDOA4_PGO_DUMP "
            "-mllvm -static-func-full-module-prefix=false "
            f"-fmacro-prefix-map={wt_root}=/doa4 -fmacro-prefix-map={sdk_root}=/rexglue-sdk"
        )
        cfg_cmd = [
            "cmake", "--preset", "linux-amd64-pgo-gen",
            f"-DCMAKE_C_COMPILER={self.clang}",
            f"-DCMAKE_CXX_COMPILER={self.clangxx}",
            f"-DCMAKE_C_FLAGS=-march=x86-64-v2 {pgo_flags}",
            f"-DCMAKE_CXX_FLAGS=-march=x86-64-v2 -stdlib=libc++ {pgo_flags}",
            "-DCMAKE_EXE_LINKER_FLAGS=-stdlib=libc++ -lc++abi",
            "-DCMAKE_SHARED_LINKER_FLAGS=-stdlib=libc++ -lc++abi -Wl,--export-dynamic-symbol=__llvm_profile_dump",
            f"-DREXSDK_DIR={sdk_root}",
            "-DREXGLUE_SKIP_CODEGEN=ON",
            "-DREXGLUE_ENABLE_TRACY=OFF",
            "-DDOA4_RPO_TEST_BUILD=OFF",
            "-DDOA4_RPO_RELEASE=OFF",
            "-DDOA4_DOA2U_TEST_NP=OFF",
            "-DDOA4_DOA2U_EYE_COUNTERS=OFF",
            "-DDOA4_DOA2U_PORTRAIT_TEST=OFF",
            "-DDOA4_STAGES_TEST_NP=OFF",
            "-DDOA4_RELEASE_CHANNEL=alpha",
            "-DDOA4_ROLLBACK_TARGET=OFF",
        ]
        env = dict(os.environ, LLVM_PROFILE_FILE=os.devnull)
        code = self.to_log(f"{self.tag}_configure.log", cfg_cmd, env=env, cwd=self.wt)
        self.log(f"configure {self.tag} (linux): exit {code}")
        if code != 0:
            raise Stop(f"configure of {self.tag} failed (exit {code}); see {self.tag}_configure.log")
        ncpu = max(2, os.cpu_count() or 4)
        bld_sdk = ["cmake", "--build", "--preset", "linux-amd64-pgo-gen", "--target", *LINUX_SDK_TARGETS, "--", f"-j{ncpu}"]
        code = self.to_log(f"{self.tag}_build_sdk.log", bld_sdk, env=env, cwd=self.wt)
        self.log(f"build sdk {self.tag} (linux): exit {code}")
        if code != 0:
            raise Stop(f"SDK build of {self.tag} failed (exit {code}); see {self.tag}_build_sdk.log")
        bld_game = ["cmake", "--build", "--preset", "linux-amd64-pgo-gen", "--target", "dead_or_alive_4", "--", f"-j{ncpu}"]
        code = self.to_log(f"{self.tag}_build.log", bld_game, env=env, cwd=self.wt)
        self.log(f"build {self.tag} (linux): exit {code}")
        if code != 0:
            raise Stop(f"build of {self.tag} failed (exit {code}); see {self.tag}_build.log")
        build_dir = os.path.join(self.wt, "out", "build", "linux-amd64-pgo-gen")
        snap = os.path.join(build_dir, "np_bin", self.tag)
        if os.path.exists(snap):
            raise Stop(f"snapshot {snap} already exists")
        os.makedirs(snap, exist_ok=True)
        shutil.copy2(os.path.join(build_dir, "dead_or_alive_4"), os.path.join(snap, "dead_or_alive_4"))
        for pat in ("librex*.so*", "libSDL3.so*"):
            for src in sorted(glob.glob(os.path.join(build_dir, pat))):
                dst = os.path.join(snap, os.path.basename(src))
                if os.path.islink(src):
                    if os.path.lexists(dst):
                        os.unlink(dst)
                    os.symlink(os.readlink(src), dst)
                elif os.path.isfile(src):
                    shutil.copy2(src, dst)
        for lib in ("libc++.so.1", "libc++abi.so.1"):
            p = subprocess.run([self.clangxx, "-stdlib=libc++", f"-print-file-name={lib}"],
                               capture_output=True, text=True)
            src = p.stdout.strip()
            if p.returncode != 0 or not os.path.isfile(src):
                raise Stop(f"missing {lib} ({src})")
            shutil.copy2(src, os.path.join(snap, lib))
            os.chmod(os.path.join(snap, lib), 0o755)
        shutil.copyfile(self.a.toml, os.path.join(snap, "dead_or_alive_4.toml"))
        self.log(f"staged linux snapshot + toml into {snap}")
        return os.path.join(snap, "dead_or_alive_4")

    def build(self):
        return self._build_linux() if self.platform == "linux" else self._build_windows()

    def _run_one_train(self, script, exe, runs):
        if self._abort.is_set():
            return script, False, "aborted after sibling failure"
        dest = os.path.join(self.prof, script)
        os.makedirs(dest, exist_ok=True)
        self.log(f"{script} start (vsync={'on' if self.vsync else 'off'})")
        cmd = train_args(script, exe, self.a.userdata, runs, self.prof, self.a.timeout,
                         cache=self.a.cache, vsync=self.vsync, gpu_driver=self.gpu_driver)
        code = self.to_log(f"train_{script}.stdout.log", cmd, cwd=self.wt, timeout=self.a.timeout + 300)
        if code == "timeout":
            self._abort_active(os.path.dirname(exe))
        run_out = os.path.join(runs, f"train_{script}", "out")
        texts = []
        for name in ("run_result.txt", "np_log.txt"):
            try:
                with open(os.path.join(run_out, name), "r", encoding="utf-8", errors="replace") as f:
                    texts.append(f.read())
            except OSError:
                texts.append(None)
        raws = stray_profraw(dest)
        good, why = judge_run(code, texts[0], texts[1], len(raws), platform=self.platform)
        self.log(f"{script} end: exit {code}, profraw {len(raws)} in prof/{script}, {why}")
        return script, good, why

    def train(self, exe):
        runs = os.path.join(self.out, "runs")
        stray = stray_profraw(self.prof)
        if stray:
            raise Stop(f"stray .profraw in {self.prof} before training: {', '.join(stray)}")
        reused = reused_out(self.out)
        if reused:
            raise Stop(reused)
        if self.game_running():
            raise Stop("a dead_or_alive_4 process is running before training")
        for s in SCRIPTS:
            os.makedirs(os.path.join(self.prof, s), exist_ok=True)
        self._abort.clear()
        workers = min(self.jobs, len(SCRIPTS))
        self.log(f"train start: {len(SCRIPTS)} scripts, jobs={workers}, vsync={'on' if self.vsync else 'off'}")
        first_error = None
        with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as pool:
            futs = [pool.submit(self._run_one_train, s, exe, runs) for s in SCRIPTS]
            for fut in concurrent.futures.as_completed(futs):
                try:
                    script, good, why = fut.result()
                except Exception as e:
                    if first_error is None:
                        first_error = f"training worker raised {type(e).__name__}: {e}"
                    self._abort_active(os.path.dirname(exe))
                    continue
                if not good:
                    if first_error is None:
                        first_error = f"{script}: not a good training run: {why}"
                    self._abort_active(os.path.dirname(exe))
        if first_error is not None:
            raise Stop(first_error)
        stray_after = stray_profraw(self.prof)
        if stray_after:
            raise Stop(f"unexpected stray .profraw in {self.prof} after training: {', '.join(stray_after)}")

    def merge(self, llvm_profdata):
        raws = sorted(glob.glob(os.path.join(self.prof, "*", "*.profraw")))
        if len(raws) < 2 * len(SCRIPTS):
            raise Stop(f"{len(raws)} .profraw files under {self.prof}, expected at least {2 * len(SCRIPTS)}")
        prof_name, _ = self.profile_dest_names()
        merged = os.path.join(self.out, prof_name)
        code = self.to_log("merge.log", [llvm_profdata, "merge", "-o", merged, *raws])
        self.log(f"merge of {len(raws)} .profraw: exit {code}")
        if code != 0 or not os.path.isfile(merged):
            raise Stop(f"llvm-profdata merge failed (exit {code}); see merge.log")
        summary = os.path.join(self.out, "profile_summary.txt")
        code = self.to_log("profile_summary.txt", [llvm_profdata, "show", merged])
        kw = {"capture_output": True, "text": True, "errors": "replace"}
        if sys.platform == "win32":
            kw["creationflags"] = NO_WINDOW
        covered = subprocess.run([llvm_profdata, "show", "--covered", merged], **kw)
        n = len([l for l in covered.stdout.splitlines() if l.strip()])
        with open(summary, "a", encoding="utf-8", newline="\n") as f:
            f.write(f"functions with a non-zero count (show --covered): {n} (exit {covered.returncode})\n")
        self.log(f"show: exit {code}, covered functions {n}, {os.path.getsize(merged)} bytes")
        if code != 0 or covered.returncode != 0 or n == 0:
            raise Stop("llvm-profdata show failed or the profile covers no function; see profile_summary.txt")
        return merged

    def run(self):
        sdk_head, llvm_profdata = self.preflight()
        before = self.compute(sdk_head)
        self.log(f"preflight ok ({self.platform}): worktree {self.wt}, sdk {self.sdk} at {sdk_head}, {before.splitlines()[0]}")
        exe = self.build()
        self.train(exe)
        merged = self.merge(llvm_profdata)
        after = self.compute(sdk_head)
        if after != before:
            raise Stop(f"the worktree's game tree changed during the recipe ({before.splitlines()[0]} -> {after.splitlines()[0]})")
        pgo = os.path.join(self.wt, "pgo")
        os.makedirs(pgo, exist_ok=True)
        prof_name, src_name = self.profile_dest_names()
        shutil.copyfile(merged, os.path.join(pgo, prof_name + ".tmp"))
        os.replace(os.path.join(pgo, prof_name + ".tmp"), os.path.join(pgo, prof_name))
        with open(os.path.join(pgo, src_name + ".tmp"), "w", encoding="ascii", newline="\n") as f:
            f.write(after)
        os.replace(os.path.join(pgo, src_name + ".tmp"), os.path.join(pgo, src_name))
        self.log(f"wrote {pgo}/{prof_name} and {src_name} ({after.splitlines()[0]}, sdk={sdk_head})")


def main(argv=None):
    default_plat = "windows" if sys.platform == "win32" else "linux"
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--worktree", required=True, help="the checkout to build and to write pgo/ into")
    ap.add_argument("--sdk", required=True, help="the SDK checkout it builds against (DOA4_SDK)")
    ap.add_argument("--out", required=True, help="the recipe's folder: logs, prof/, runs/, the merged profile")
    ap.add_argument("--tag-prefix", required=True, help="the instrumented snapshot is <prefix>I")
    ap.add_argument("--toml", required=True, help="dead_or_alive_4.toml for the snapshot; must say audio_mute = true")
    ap.add_argument("--userdata", required=True, help="pristine user data (np_run.py copies it, never writes it)")
    ap.add_argument("--cache", help="shared shader cache folder for np_run.py")
    ap.add_argument("--jobs", type=int, default=4, help="parallel training fights (default 4)")
    ap.add_argument("--vsync", action="store_true", help="keep 60 Hz vsync pacing during headless training (default: --vsync=false)")
    ap.add_argument("--gpu-driver", default=None, help="override --gpu.driver (default: null on Linux, auto on Windows; pass '' to force auto)")
    ap.add_argument("--platform", choices=("windows", "linux"), default=default_plat, help="target PGO platform")
    ap.add_argument("--clang", default="clang-23", help="Linux C compiler (default clang-23)")
    ap.add_argument("--clangxx", default="clang++-23", help="Linux C++ compiler (default clang++-23)")
    ap.add_argument("--timeout", type=float, default=1800, help="seconds per training run (np_run.py --timeout)")
    ap.add_argument("--llvm-bin", default="C:/Program Files/LLVM/bin" if default_plat == "windows" else "/usr/bin",
                    help="folder with llvm-profdata")
    args = ap.parse_args(argv)
    r = Recipe(args)
    try:
        r.log(f"recipe start: {' '.join(sys.argv[1:])}")
        r.run()
    except Stop as e:
        r.end(str(e))
        print(f"recipe stopped: {e}")
        return 1
    except Exception as e:  # anything unforeseen still ends the log with its reason
        r.end(f"{type(e).__name__}: {e}")
        raise
    r.end(None)
    print("recipe done")
    return 0


if __name__ == "__main__":
    sys.exit(main())
