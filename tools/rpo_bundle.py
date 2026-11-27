"""Stages the two-PC test build's program files for the second PC (real online Task 22 Step 4; rulings R282, R283).

  py -3 -I tools/rpo_bundle.py --build <out/build/win-amd64-rpo-test/np_bin/<id>> --out <new or empty folder>

<out> then holds exactly:
  dead_or_alive_4.exe, rexruntime.dll, TracyClient.dll   byte copies from --build, picked by name (release_stage.GAME_FILES:
                                                          nothing else there is ever staged)
  SHA256SUMS.txt                                          "<sha256 lower hex>  <name>" per program file, LF, in that order
  REAL_ONLINE_TEST.md                                     a byte copy of docs/REAL_ONLINE_TEST.md
Never game data, never a dead_or_alive_4.toml (each player's own settings file stays theirs). Refused (exit 1, the
message names the file; nothing is staged): a missing program file; a dead_or_alive_4.exe without
release_stage.TEST_BUILD_MARKER (only the test build is bundled here; a release goes through release_stage.py, which
refuses that marker); a dead_or_alive_4.toml anywhere under --build (any case); any name under --build matching
release_stage.GAME_DATA (*.xex, *.afs, *.sfd, *.dat); an --out that is not empty, or that lies inside this worktree;
docs/REAL_ONLINE_TEST.md missing.
It prints each staged file with its size, then each one over 1 MB (1,000,000 bytes) on an "over 1 MB: " line, and last
the "no game data" rule run again over the staged folder (staged_problems: exactly the five names, no folder, no game
data, no toml, and the staged exe holds the marker) with its verdict line. A failed last check exits 1 and leaves
--out as it is, for inspection (nothing is removed).
"""
import argparse
import os
import shutil
import sys

sys.dont_write_bytecode = True  # the import below must not leave tools/__pycache__ in the tree
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I leaves the script's folder off the path
import release_stage  # noqa: E402
from release_stage import GAME_DATA, GAME_FILES, SUMS, TEST_BUILD_MARKER  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DOC_NAME = "REAL_ONLINE_TEST.md"
DOC = os.path.join(REPO, "docs", DOC_NAME)
TOML = "dead_or_alive_4.toml"
BIG = 1_000_000
STAGED = tuple(GAME_FILES) + (SUMS, DOC_NAME)


class Refused(Exception):
    pass


def inside(path, folder):
    path, folder = os.path.normcase(os.path.realpath(path)), os.path.normcase(os.path.realpath(folder))
    try:
        return os.path.commonpath([path, folder]) == folder
    except ValueError:  # another drive
        return False


def build_problem(build):
    """Why --build may not be bundled, or None: a toml or a game-data name anywhere under it."""
    for top, dirs, files in os.walk(build):
        dirs.sort()
        for name in sorted(files):
            rel = os.path.relpath(os.path.join(top, name), build)
            if name.lower() == TOML:
                return f"{TOML} (found at {rel}): a player's settings file is never bundled"
            if GAME_DATA.fullmatch(name):
                return f"{rel}: game data (*.xex, *.afs, *.sfd, *.dat) is never bundled"
    return None


def staged_problems(out):
    """The "no game data" rule over a staged folder: exactly STAGED, no folder, no game-data name, no toml."""
    problems = []
    names = sorted(os.listdir(out)) if os.path.isdir(out) else []
    for name in names:
        if os.path.isdir(os.path.join(out, name)):
            problems.append(f"{name}: a folder")
        elif name.lower() == TOML:
            problems.append(f"{name}: a settings file")
        elif GAME_DATA.fullmatch(name):
            problems.append(f"{name}: game data")
        elif name not in STAGED:
            problems.append(f"{name}: not one of {', '.join(STAGED)}")
    for name in STAGED:
        if name not in names:
            problems.append(f"{name}: missing")
    # review M4: the staged copy itself is the test build (check_args read --build's exe before the copy)
    exe = os.path.join(out, GAME_FILES[0])
    if os.path.isfile(exe) and not release_stage.holds_marker(exe, TEST_BUILD_MARKER):
        problems.append(f"{GAME_FILES[0]}: the staged copy holds no DOA4_RPO_TEST_BUILD marker")
    return problems


def check_args(a):
    for name in GAME_FILES:
        if not os.path.isfile(os.path.join(a.build, name)):
            raise Refused(f"{name}: missing in {a.build}")
    exe = os.path.join(a.build, GAME_FILES[0])
    if not release_stage.holds_marker(exe, TEST_BUILD_MARKER):
        raise Refused(f"{GAME_FILES[0]}: not the two-PC test build (no DOA4_RPO_TEST_BUILD marker in it): only the "
                      "test build is bundled here")
    problem = build_problem(a.build)
    if problem:
        raise Refused(problem)
    if not os.path.isfile(DOC):
        raise Refused(f"{DOC}: missing")
    if inside(a.out, REPO):
        raise Refused(f"{a.out}: inside the worktree {REPO}; stage outside it")
    if os.path.exists(a.out) and (not os.path.isdir(a.out) or os.listdir(a.out)):
        raise Refused(f"{a.out}: the folder is not empty")


def stage(a):
    os.makedirs(a.out, exist_ok=True)
    for name in GAME_FILES:
        shutil.copyfile(os.path.join(a.build, name), os.path.join(a.out, name))
    shutil.copyfile(DOC, os.path.join(a.out, DOC_NAME))
    sums = "".join(f"{release_stage.sha256(os.path.join(a.out, name))}  {name}\n" for name in GAME_FILES)
    with open(os.path.join(a.out, SUMS), "w", encoding="ascii", newline="\n") as f:
        f.write(sums)
    sizes = [(name, os.path.getsize(os.path.join(a.out, name))) for name in STAGED]
    for name, size in sizes:
        print(f"staged {name}  {size} bytes")
    for name, size in sizes:
        if size > BIG:
            print(f"over 1 MB: {name}  {size} bytes")


def main(argv=None):
    ap = argparse.ArgumentParser(description="Stages the two-PC test build's program files.")
    ap.add_argument("--build", required=True, help="the test build's snapshot folder (np_bin/<id>)")
    ap.add_argument("--out", required=True, help="a new or empty folder outside the worktree")
    a = ap.parse_args(argv)
    try:
        check_args(a)
        stage(a)
    except Refused as e:
        print(f"rpo_bundle: refused: {e}")
        return 1
    problems = staged_problems(a.out)
    if problems:
        print(f"rpo_bundle: no game data in {a.out}: FAILED: {'; '.join(problems)}")
        return 1
    print(f"rpo_bundle: no game data in {a.out}: ok ({len(STAGED)} files)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
