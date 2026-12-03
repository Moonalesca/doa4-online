"""Builds the release's doa2u/ folder (DOA2U one-pick plan Task 6, OP-SDD11) from the DOA4 Character Editor folder and
this repository's importer package:

  py -3 -I tools/doa2u_stage.py --editor <editor folder> --out <doa2u folder (new or empty)> [--importer <folder>]

<out> then holds what the game reads (src/doa4_doa2u_import_flow.cpp: BuildRequest, PythonExe, BundledVersionFile):
  engine/DOA4CharacterEditor.exe, engine/README.txt   byte copies (README.txt carries the editor authors' credits)
  engine/_internal/...                                 the editor's _internal, minus _internal/audio/, minus the nine
                                                       derived templates at _internal/data/<name> (the importer writes
                                                       them there at run time from the player's own DOA4 copy;
                                                       tools/doa2u_importer/data/templates.json names them), minus
                                                       every __pycache__ folder
  importer/doa2u_importer/...                          the files git tracks under tools/doa2u_importer/ (or
                                                       --importer), minus every __pycache__ (OP-SDD39: an untracked or
                                                       ignored file never ships; the stage names those it left out)
Nothing else of the editor folder is taken. Refused (exit 1, nothing written): the exe, README.txt or
_internal/python/python.exe missing; one of the nine template names anywhere but _internal/data/ (it would ship game
data); a symbolic link or junction anywhere in either source (never followed); an output folder that is not empty;
an importer folder git cannot list or tracks nothing in.
The game-bytes check (tools/game_bytes_check.py) then runs over <out>, and tools/doa2u_asset.py zips <out> into the
importer release file only with that check's passing report.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IMPORTER = os.path.join(REPO, "tools", "doa2u_importer")
TEMPLATES_JSON = os.path.join(IMPORTER, "data", "templates.json")
EDITOR_EXE = "DOA4CharacterEditor.exe"
README = "README.txt"
PYTHON = "_internal/python/python.exe"
TEMPLATE_DIR = "_internal/data"
SKIPPED_DIR = "_internal/audio"
PYCACHE = "__pycache__"


class Refused(Exception):
    pass


def template_names():
    """The nine derived template names, lower case (templates.json "files"[].name)."""
    with open(TEMPLATES_JSON, encoding="utf-8") as f:
        names = [e["name"] for e in json.load(f)["files"]]
    if len(names) != 9 or len(set(n.lower() for n in names)) != 9:
        raise Refused(f"{TEMPLATES_JSON}: expected nine distinct template names, found {names}")
    return {n.lower() for n in names}


def is_link(path):
    return os.path.islink(path) or (hasattr(os.path, "isjunction") and os.path.isjunction(path))


def walk(top):
    """Relative '/' paths of every file under top, in sorted order, skipping __pycache__ folders. A link refuses."""
    if is_link(top):
        raise Refused(f"{top}: a symbolic link or junction is never followed")
    found = []
    stack = [""]
    while stack:
        rel = stack.pop()
        with os.scandir(os.path.join(top, rel) if rel else top) as it:
            entries = sorted(it, key=lambda e: e.name)
        for e in entries:
            r = f"{rel}/{e.name}" if rel else e.name
            if e.is_symlink() or (hasattr(e, "is_junction") and e.is_junction()):
                raise Refused(f"{os.path.join(top, r)}: a symbolic link or junction is never followed")
            if e.is_dir(follow_symlinks=False):
                if e.name != PYCACHE:
                    stack.append(r)
            elif e.is_file(follow_symlinks=False):
                found.append(r)
    return sorted(found)


def plan(editor, importer):
    """[(source path, path under out)], every refusal checked before anything is written."""
    templates = template_names()
    for rel in (EDITOR_EXE, README, PYTHON):
        if not os.path.isfile(os.path.join(editor, *rel.split("/"))):
            raise Refused(f"{rel}: missing in {editor}")
    if not os.path.isdir(importer):
        raise Refused(f"{importer}: the importer folder is missing")
    copies = [(os.path.join(editor, EDITOR_EXE), "engine/" + EDITOR_EXE), (os.path.join(editor, README), "engine/" + README)]
    for rel in walk(os.path.join(editor, "_internal")):
        rel = "_internal/" + rel
        folder, name = rel.rsplit("/", 1)
        if rel.lower().startswith(SKIPPED_DIR + "/"):  # case-folded: _internal/Audio/ is the same folder on Windows
            continue
        if name.lower() in templates:
            if folder == TEMPLATE_DIR:
                continue  # written by the importer at run time
            raise Refused(f"{rel}: a template name outside {TEMPLATE_DIR}/ (game data; the importer writes the nine "
                          f"templates there itself)")
        copies.append((os.path.join(editor, *rel.split("/")), "engine/" + rel))
    present = walk(importer)  # also refuses a link anywhere in the importer folder
    tracked = tracked_files(importer)
    for rel in tracked:
        if rel.rsplit("/", 1)[-1].lower() in templates:
            raise Refused(f"importer {rel}: a template name in the importer (game data)")
        path = os.path.join(importer, *rel.split("/"))
        if is_link(path) or not os.path.isfile(path):
            raise Refused(f"importer {rel}: tracked by git but not a plain file in {importer}")
        copies.append((path, "importer/doa2u_importer/" + rel))
    left_out = sorted(set(present) - set(tracked))
    return copies, left_out


def tracked_files(importer):
    """OP-SDD39 (final review B m3): the files git tracks under the importer folder ('/' paths relative to it, sorted,
    __pycache__ left out), so an untracked or ignored file there never ships. Chosen over refusing such files: the
    release is what the repository holds, and a stray local file (a log, a probe output) then neither ships nor blocks
    the stage; the stage names what it left out. Refused when git cannot list the folder or lists nothing (not in a
    work tree, no git): it fails closed."""
    try:
        r = subprocess.run(["git", "-C", importer, "ls-files", "-z", "--", "."], capture_output=True, timeout=60)
    except (OSError, subprocess.SubprocessError) as e:
        raise Refused(f"{importer}: git cannot list the tracked importer files ({e})")
    if r.returncode != 0:
        raise Refused(f"{importer}: git cannot list the tracked importer files (exit {r.returncode}: "
                      f"{r.stderr.decode('utf-8', 'replace').strip()[:200]})")
    rels = [p for p in r.stdout.decode("utf-8").split("\0") if p and PYCACHE not in p.split("/")]
    if not rels:
        raise Refused(f"{importer}: git tracks no file there")
    return sorted(rels)


def main(argv=None):
    ap = argparse.ArgumentParser(description="Builds the release's doa2u/ folder from the DOA4 Character Editor folder.")
    ap.add_argument("--editor", required=True, help="the DOA4 Character Editor folder (DOA4CharacterEditor.exe, _internal)")
    ap.add_argument("--out", required=True, help="the doa2u folder to build (new or empty)")
    ap.add_argument("--importer", default=IMPORTER, help="tests only: replaces tools/doa2u_importer")
    a = ap.parse_args(argv)
    try:
        if os.path.exists(a.out) and (not os.path.isdir(a.out) or os.listdir(a.out)):
            raise Refused(f"{a.out}: the output folder is not empty")
        copies, left_out = plan(a.editor, a.importer)
    except Refused as e:
        print(f"doa2u_stage: refused: {e}")
        return 1
    if left_out:
        print(f"doa2u_stage: {len(left_out)} files under the importer that git does not track were left out: "
              f"{', '.join(left_out[:20])}")
    total = 0
    for src, rel in copies:
        dst = os.path.join(a.out, *rel.split("/"))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copyfile(src, dst)
        total += os.path.getsize(dst)
    print(f"doa2u_stage: {len(copies)} files, {total} bytes staged in {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
