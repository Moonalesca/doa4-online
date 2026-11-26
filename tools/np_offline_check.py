"""Offline run of a build (no DOA4_NP): the game's own photo test takes photos at 20/40/60/80 s into a
run folder, then this script ends its own process. Shows that a netplay build plays as before when no
session runs: the game.log has no [NP] line and no "skipped at frame" line, and the photos show the title
and the attract demo. Startup and attract play only; shutdown is not exercised (the run ends with
TerminateProcess, which never runs the application's shutdown hook).

  py -3 -I tools/np_offline_check.py [--userdata DIR] [--seconds N] EXE NAME

EXE is a snapshot from tools/np_build.bat (np_bin/<tag>/dead_or_alive_4.exe); NAME is a new folder under
RUNS. The run copies DIR (default the pristine save) into the run's ud, uses the shared shader cache, runs the
game N seconds (default 95, at most 140: a longer call outlives a subagent's foreground limit), and only the
process started here is ended (never another game process). The game starts muted and gets
SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT=0x0000/0x0000 (SDL opens no real controller) unless this script's own
environment already sets that variable. Of the caller's DOA4_ variables only the test switches in PASS_THROUGH
reach the game (DOA4_LIBRARY_TEST_FORCE, DOA4_SUITS_PHOTOS, DOA4_SUITS_SCENE).
"""
import os
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)  # py -3 -I does not put the script's folder on the path
sys.dont_write_bytecode = True
import np_run  # noqa: E402  (hidden_startupinfo, DOA4_ROOT, GAME_DIR)

# Under DOA4_ROOT (np_run.py: the environment variable, by default this repository's parent folder).
RUNS = os.path.join(np_run.DOA4_ROOT, "np_runs")
PRISTINE = os.path.join(np_run.DOA4_ROOT, "np_phase0", "ud_pristine")
CACHE = os.path.join(RUNS, "cache_shared")
GAME = np_run.GAME_DIR
RUN_SECONDS = 95  # how long the game runs before this script ends it, without --seconds (the tools test shortens it)
MAX_SECONDS = 140  # the most --seconds takes
# The caller's DOA4_ variables that reach the game: the costume library's test switch, the photo burst and the attract
# scene force (DOA2U Task 6b; offline-only test switches).
PASS_THROUGH = ("DOA4_LIBRARY_TEST_FORCE", "DOA4_SUITS_PHOTOS", "DOA4_SUITS_SCENE")

# The runtime opens the host's game controllers through SDL even without a session, and a game running
# unattended would read the user's pad (a pad in use in another game took the attract demo into the menus). This
# allow-list matches no device, so SDL opens none. Same value and rule as np_run.py's SDL_PADS: set unless the
# caller's own environment already has the variable.
SDL_PADS = ("SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT", "0x0000/0x0000")


def child_env(environ):
    """The game's environment: the caller's without its DOA4_ variables (PASS_THROUGH aside), the photo test on, no
    real controller."""
    env = {k: v for k, v in environ.items() if not k.startswith("DOA4_") or k in PASS_THROUGH}
    env["DOA4_PHOTO_TEST"] = "hotkey"
    env.setdefault(*SDL_PADS)
    return env


def parse_args(argv):
    """(exe, name, userdata, seconds) from the command line; exits with the usage text on anything else."""
    userdata, seconds, rest = PRISTINE, RUN_SECONDS, []
    i = 1
    while i < len(argv):
        a = argv[i]
        if a in ("--userdata", "--seconds"):
            if i + 1 >= len(argv):
                sys.exit(f"{a} needs a value\n{__doc__}")
            value = argv[i + 1]
            if a == "--userdata":
                userdata = value
            else:
                if not value.isdigit() or not 1 <= int(value) <= MAX_SECONDS:
                    sys.exit(f"--seconds must be a whole number from 1 to {MAX_SECONDS}, not {value!r}")
                seconds = int(value)
            i += 2
            continue
        rest.append(a)
        i += 1
    if len(rest) != 2:
        sys.exit(__doc__)
    return rest[0], rest[1], userdata, seconds


def main(argv):
    exe, name, userdata, seconds = parse_args(argv)
    run = os.path.join(RUNS, name)
    os.makedirs(run)  # refuses an existing run folder
    ud = os.path.join(run, "ud")
    shutil.copytree(userdata, ud)
    photos = os.path.join(run, "photos")
    env = child_env(os.environ)
    args = [exe, f"--game_data_root={GAME}", f"--user_data_root={ud}",
            f"--cache_path={CACHE}", f"--log_file={os.path.join(run, 'game.log')}",
            f"--doa4_photo_dir={photos}", "--doa4_photo_format=png_full", "--audio_mute=true"]  # test runs start muted
    p = subprocess.Popen(args, env=env, cwd=os.path.dirname(exe), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                         startupinfo=np_run.hidden_startupinfo())  # minimized, no activation (as np_run.py)
    print("pid", p.pid, flush=True)
    time.sleep(seconds)
    p.terminate()
    p.wait()
    print("photos:", sorted(os.listdir(photos)) if os.path.isdir(photos) else "none")
    log = open(os.path.join(run, "game.log"), encoding="utf-8", errors="replace").read()
    print("[NP] lines:", log.count("[doa4][NP]"), "| movie skipped lines:", log.count("skipped at frame"))
    print("startup and attract play only; shutdown is not exercised (the run ends with TerminateProcess)")


if __name__ == "__main__":
    main(sys.argv)
