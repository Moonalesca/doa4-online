"""Runs every tests/tools/test_stage_*.py with the games there, for a release (docs/RELEASE_CHECKLIST.md).

    <the importer's python> -B tests/tools/run_stage_tests.py --doa2u <folder> --doa4 <folder> [--log <file>]

Called by themselves, the stage tests skip what needs the games, numpy or Pillow, so a green run can mean that nothing was looked
at. Here that is a failure: a suite whose tests were all skipped, a suite without tests, and any test skipped for one of these.
Other reasons (the other system, a folder with an older result) are named and allowed; a skipped test whose reason is not found in
the output is a failure, as it may be one of these. The importer's Python is the one of the DOA2U importer that lies beside the game,
doa2u/_internal/python; it has numpy and Pillow.

One line for each suite; the whole output of a suite that is no pass, and with --log that of all. Exit 0 when all passed.
"""
import argparse
import glob
import importlib.util
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
NEEDED = ("numpy", "PIL")
FOLDERS = {"doa2u": "DOA2U_TEST_FOLDER", "doa4": "DOA4_TEST_FOLDER"}
NOT_ALLOWED = re.compile("|".join(FOLDERS.values()) + "|not installed")


def verdict(code, output):
    """(True, "2 tests, ...") or (False, why)."""
    found = re.findall(r"\.\.\. skipped (?:'([^'\n]*)'|\"([^\"\n]*)\")", output)
    reasons = sorted({a or b for a, b in found})
    ran = re.search(r"^Ran (\d+) tests? in ", output, re.M)
    if ran is None or (code and ran.group(1) != "0"):
        return False, f"failed, exit {code}"
    skipped = re.search(r"^OK \((?:.*, )?skipped=(\d+)", output, re.M)
    count, skipped = int(ran.group(1)), int(skipped.group(1)) if skipped else 0
    bad = [reason for reason in reasons if NOT_ALLOWED.search(reason)]
    if bad:
        return False, "not a pass, some tests were skipped: " + "; ".join(bad)
    if count == 0:
        return False, "no test ran"
    if skipped >= count:
        return False, "not a pass, every test was skipped: " + "; ".join(reasons)
    if len(found) < skipped:  # words of the test's own stand between its name and the reason
        return False, f"not a pass, the reason of {skipped - len(found)} of {skipped} skipped tests was not found"
    return True, f"{count} tests" + (f", {skipped} skipped ({'; '.join(reasons)})" if skipped else "")


def main(argv=None, folder=HERE, needed=NEEDED):
    ap = argparse.ArgumentParser(description="Runs the stage tests with both games; a test skipped for want of them is a failure.")
    ap.add_argument("--doa2u", required=True, help="the folder that holds DOA2U's datahdd.afs, or the one above it")
    ap.add_argument("--doa4", required=True, help="the folder that holds DOA4's stg.afs")
    ap.add_argument("--log", help="a file for the output of every suite")
    a = ap.parse_args(argv)
    missing = [name for name in needed if importlib.util.find_spec(name) is None]
    if missing:
        ap.error(f"{', '.join(missing)}: not installed for {sys.executable}; use the importer's Python")
    environment = {**os.environ, "PYTHONDONTWRITEBYTECODE": "1", "PYTHONIOENCODING": "utf-8"}
    for option, variable in FOLDERS.items():
        path = os.path.abspath(getattr(a, option))
        if not os.path.isdir(path):
            ap.error(f"--{option}: no folder {path}")
        environment[variable] = path
    suites = sorted(glob.glob(os.path.join(glob.escape(folder), "test_stage_*.py")))
    if not suites:
        ap.error(f"no test_stage_*.py in {folder}")
    bad, whole = 0, []
    for suite in suites:
        name = os.path.basename(suite)
        done = subprocess.run([sys.executable, "-B", suite, "-v"], env=environment, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT)
        output = done.stdout.decode("utf-8", "replace").replace("\r\n", "\n")
        whole.append(f"---- {name}\n{output}\n")
        good, text = verdict(done.returncode, output)
        bad += not good
        print(f"{name}: {'ok, ' if good else ''}{text}", flush=True)
        if not good and not a.log:
            print(output, flush=True)
    if a.log:
        with open(a.log, "w", encoding="utf-8", newline="\n") as f:
            f.write("".join(whole))
    print(f"{len(suites)} suites, {bad} not passed" + (f"; the whole output is in {a.log}" if a.log else ""))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
