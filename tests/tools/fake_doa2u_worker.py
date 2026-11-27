"""Stand-in for the editor engine's `_internal/worker.py --build <recipe-input.json> --output <dir>` (Task 11 tests).

Contract (mirrored from the engine copy's code, np_runs/d2u2/editor/_internal/engine.zip):
- `--output` must not exist: the real worker does `args.output.mkdir(parents=True, exist_ok=False)`
  (tools/character_editor_app/worker.py:186); here exit 3.
- `--output` must resolve strictly under DOA4_EDITOR_CACHE (tools/editor_paths.py:37-39, checked by
  prepare_doa2u_conversion.py:24-26); here exit 4.
- the recipe input must parse as JSON (cli.py:36-37); here exit 5.
- on success it leaves `<output>/recipe.json`, `<output>/logs/` (cli.py:131) and `<output>/runtime/` with
  `<target>.tpr`, `<target>.cat`, `doa2u-surface.bin`, `doa2u-chains.bin` and `package.json` holding
  upper_arm_frame "whole_arm" (doa2u_import_package.py:131-175, doa2u_arm_roll_package.py:122-136);
- a failing step prints the last lines of its log to stderr and the worker exits non-zero (cli.py:27-29).

Test controls (environment): FAKE_D2U_RECORD = a folder that gets one JSON record per run (what the process was started
with); FAKE_D2U_PLAN = a JSON file {asset: [action per attempt]} (default "ok"); FAKE_D2U_HOLD = seconds to hold
before writing. Actions: ok, differ (tpr bytes salted by the attempt number), fail (20 stderr lines, exit 1), nosurface,
nopackage, notpr, nocat, badpackage (a package.json that does not parse),
badframe (upper_arm_frame "raw"), extra (also doa2u-extra.bin), crash (exit code 0xC0000005), sleep (starts a
heartbeat grandchild, then sleeps 60 s).
"""
import hashlib
import json
import os
import subprocess
import sys
import time

BAD_PACKAGE = '{"upper_arm_frame": "whole_arm",'  # the "badpackage" action's package.json: truncated JSON
ENV_KEYS = ("DOA4_EDITOR_EXE", "DOA4_EDITOR_CACHE", "PYTHONNOUSERSITE", "PYTHONUTF8", "PYTHONPATH", "PYTHONHOME",
            "DOA4_EDITOR_AFS_OWNER", "TEMP", "TMP")


def content(asset, name, salt=""):
    """The bytes the fake writes for one runtime file (tests compute expected hashes with it)."""
    return hashlib.sha256(("%s/%s%s" % (asset, name, salt)).encode("utf-8")).digest() * 4


def runtime_names(target, extra=False):
    names = [target + ".tpr", target + ".cat", "doa2u-surface.bin", "doa2u-chains.bin"]
    return names + (["doa2u-extra.bin"] if extra else [])


def _write_json(path, value):
    tmp = path + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(value, f, indent=2)
    os.replace(tmp, path)


def _attempt(record_dir, asset):
    """This asset's attempt number, from marker files made with O_EXCL: no fake ever opens another fake's record (a
    record read while its writer renames it fails on Windows, and that error once leaked into a test's log tail)."""
    safe = asset.replace("/", "_").replace("\\", "_").replace(".", "_")
    n = 1
    while True:
        try:
            os.close(os.open(os.path.join(record_dir, "attempt-%s-%d.marker" % (safe, n)),
                             os.O_CREAT | os.O_EXCL | os.O_WRONLY))
            return n
        except FileExistsError:
            n += 1


def heartbeat(path):
    for _ in range(600):
        with open(path, "w") as f:
            f.write(repr(time.time()))
        time.sleep(0.1)


def main():
    if sys.argv[1:2] == ["--heartbeat"]:
        heartbeat(sys.argv[2])
        return 0
    args = sys.argv[1:]
    if len(args) != 4 or args[0] != "--build" or args[2] != "--output":
        print("usage: --build <recipe> --output <dir>", file=sys.stderr)
        return 2
    recipe_path, output = args[1], args[3]
    started = time.time()
    try:
        with open(recipe_path, encoding="utf-8") as f:
            spec = json.load(f)
    except (OSError, ValueError) as e:
        print("recipe input does not parse: %s" % e, file=sys.stderr)
        return 5
    asset, target = spec["source"]["asset"], spec["target"]["asset"]
    record_dir = os.environ["FAKE_D2U_RECORD"]
    attempt = _attempt(record_dir, asset)
    record = dict(asset=asset, attempt=attempt, argv=sys.argv, orig_argv=getattr(sys, "orig_argv", None),
                  cwd=os.getcwd(), env={k: os.environ.get(k) for k in ENV_KEYS}, recipe=spec, output=output,
                  flags=dict(utf8_mode=sys.flags.utf8_mode, no_user_site=sys.flags.no_user_site,
                             isolated=sys.flags.isolated, ignore_environment=sys.flags.ignore_environment,
                             dont_write_bytecode=sys.flags.dont_write_bytecode),
                  start=started, end=None, pid=os.getpid())
    rec_path = os.path.join(record_dir, "%s-%d-%d.json" % (asset.replace("/", "_").replace("\\", "_").replace(".", "_"),
                                                          attempt, os.getpid()))
    _write_json(rec_path, record)
    plan = {}
    if os.environ.get("FAKE_D2U_PLAN"):
        with open(os.environ["FAKE_D2U_PLAN"], encoding="utf-8") as f:
            plan = json.load(f)
    actions = plan.get(asset, [])
    action = actions[attempt - 1] if attempt <= len(actions) else "ok"
    time.sleep(float(os.environ.get("FAKE_D2U_HOLD", "0")))
    code = 0
    if os.path.exists(output):
        print("output exists: %s" % output, file=sys.stderr)
        code = 3
    else:
        cache = os.path.realpath(os.environ.get("DOA4_EDITOR_CACHE", ""))
        out = os.path.realpath(output)
        try:
            inside = os.path.commonpath([os.path.normcase(cache), os.path.normcase(out)]) == os.path.normcase(cache)
        except ValueError:
            inside = False
        if not os.environ.get("DOA4_EDITOR_CACHE") or not inside or os.path.normcase(out) == os.path.normcase(cache):
            print("Use a fresh recomp/tmp output", file=sys.stderr)
            code = 4
    if code == 0:
        if action == "fail":
            for i in range(1, 21):
                print("fake step line %d" % i, file=sys.stderr)
            code = 1
        elif action == "crash":
            sys.stderr.flush()
            import ctypes  # an access violation's NTSTATUS as the exit code, as a native crash leaves it
            ctypes.windll.kernel32.ExitProcess(ctypes.c_uint(0xC0000005))
        elif action == "sleep":
            subprocess.Popen([sys.executable, os.path.abspath(__file__), "--heartbeat",
                              os.path.join(record_dir, "heartbeat-%s.txt" % asset)])
            time.sleep(60)
        else:
            os.makedirs(output)
            _write_json(os.path.join(output, "recipe.json"), spec)
            os.makedirs(os.path.join(output, "logs"))
            with open(os.path.join(output, "logs", "source.log"), "w", encoding="utf-8") as f:
                f.write("fake log %s %r\n" % (output, started))
            runtime = os.path.join(output, "runtime")
            os.makedirs(runtime)
            for name in runtime_names(target, extra=(action == "extra")):
                if ((action == "nosurface" and name == "doa2u-surface.bin") or (action == "notpr" and name.endswith(".tpr"))
                        or (action == "nocat" and name.endswith(".cat"))):
                    continue
                salt = "differ%d" % attempt if (action == "differ" and name.endswith(".tpr")) else ""
                with open(os.path.join(runtime, name), "wb") as f:
                    f.write(content(asset, name, salt))
            if action == "badpackage":
                with open(os.path.join(runtime, "package.json"), "w", encoding="utf-8") as f:
                    f.write(BAD_PACKAGE)
            elif action != "nopackage":
                _write_json(os.path.join(runtime, "package.json"),
                            dict(upper_arm_frame="raw" if action == "badframe" else "whole_arm", made=started))
            print("Built and verified: %s" % output)
    record["end"] = time.time()
    record["exit"] = code
    _write_json(rec_path, record)
    return code


if __name__ == "__main__":
    sys.exit(main())
