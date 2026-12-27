"""Puts the recompiled game code into generated/ at the commit generated_pin.txt names.

  py -3 -I tools/fetch_generated.py [--from REPO] [--repo DIR]

generated/ is not in this repository: it is a checkout of a private one (docs/BUILDING.md section 8 says how to make the
files from your own copy of the game instead). --from takes them from another place that holds the commit, such as a local
checkout, and needs no access to the private repository.

Files already in generated/ are never overwritten: when they differ from the pinned commit the tool names one of them and
exits 1. A checkout that is clean is moved to the pinned commit.
"""
import argparse
import os
import re
import subprocess
import sys

PIN = "generated_pin.txt"
FOLDER = "generated"
TOOL_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
COMMIT_RE = re.compile(r"[0-9a-f]{40}")


class Refused(Exception):
    pass


def read_pin(repo):
    """(repo url, commit) of generated_pin.txt."""
    try:
        with open(os.path.join(repo, PIN), "r", encoding="utf-8") as f:
            text = f.read()
    except OSError as e:
        raise Refused(f"{PIN} could not be read: {e}")
    values = dict((k.strip(), v.strip()) for k, s, v in (l.partition("=") for l in text.splitlines()) if s)
    url, commit = values.get("repo", ""), values.get("commit", "")
    if not url or not COMMIT_RE.fullmatch(commit):
        raise Refused(f"{PIN} needs a repo= line and a commit= line with a full 40-digit commit id")
    return url, commit


def git(folder, *args, ok=True):
    p = subprocess.run(["git", "-C", folder, "-c", "core.quotepath=false", *args], capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    if ok and p.returncode != 0:
        msg = p.stderr.strip().splitlines()
        raise Refused(f"git {args[0]} in {folder} failed (exit {p.returncode}): {msg[-1] if msg else ''}")
    return p


def fetch(repo, source=None):
    url, commit = read_pin(repo)
    folder = os.path.join(repo, FOLDER)
    os.makedirs(folder, exist_ok=True)
    # Without a .git of its own every git call here would act on the game's repository.
    fresh = not os.path.exists(os.path.join(folder, ".git"))
    had_files = bool(os.listdir(folder))
    if fresh:
        git(folder, "init", "-q")
    elif git(folder, "status", "--porcelain").stdout.strip():
        raise Refused(f"{FOLDER}/ has changes: commit them to the private repository or undo them first")
    if git(folder, "cat-file", "-e", commit + "^{commit}", ok=False).returncode != 0:
        git(folder, "fetch", "-q", "--depth", "1", source or url, commit)
    if fresh and had_files:
        git(folder, "update-ref", "--no-deref", "HEAD", commit)
        git(folder, "reset", "-q")  # the index only; the files stay as they are
    else:
        git(folder, "checkout", "-q", "--detach", commit)
    changed = git(folder, "status", "--porcelain").stdout.splitlines()
    if changed:
        raise Refused(f"{len(changed)} files in {FOLDER}/ differ from the pinned commit, first {changed[0][3:]}; "
                      f"nothing was overwritten")
    return commit


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--from", dest="source", help="a repository or checkout that holds the commit (default: the pin's)")
    ap.add_argument("--repo", default=TOOL_REPO)
    args = ap.parse_args(argv)
    try:
        print(f"generated: {fetch(os.path.abspath(args.repo), args.source)}")
    except Refused as e:
        print(f"generated: refused: {e}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
