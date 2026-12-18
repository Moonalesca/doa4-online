"""Builds the release's doa2u/ folder (DOA2U one-pick plan Task 6, OP-SDD11) from the DOA4 Character Editor folder and
this repository's importer package:

  py -3 -I tools/doa2u_stage.py --editor <editor folder> --out <doa2u folder (new or empty)>
      [--importer <folder>] [--doa3-importer <folder>]

<out> then holds what the game reads (src/doa4_doa2u_import_flow.cpp: BuildRequest, PythonExe, BundledVersionFile;
src/doa4_doa3_import_flow.cpp):
  engine/DOA4CharacterEditor.exe, engine/README.txt   byte copies (README.txt carries the editor authors' credits)
  engine/_internal/...                                 the editor's _internal, minus _internal/audio/, minus the nine
                                                       derived templates at _internal/data/<name> (the importer writes
                                                       them there at run time from the player's own DOA4 copy;
                                                       tools/doa2u_importer/data/templates.json names them), minus
                                                       every __pycache__ folder
  importer/doa2u_importer/...                          the files git tracks under tools/doa2u_importer/ (or
                                                       --importer), minus every __pycache__ (OP-SDD39: an untracked or
                                                       ignored file never ships; the stage names those it left out)
  importer/doa3_importer/...                           the files git tracks under tools/doa3_importer/ (or
                                                       --doa3-importer), minus every __pycache__ (same rules)
Nothing else of the editor folder is taken. Refused (exit 1, nothing written): the exe, README.txt or
_internal/python/python.exe missing; one of the nine template names anywhere but _internal/data/ (it would ship game
data); a game-data filename (*.xex, *.xbe, *.afs, *.sfd, *.dat) in an importer folder; a symbolic link or junction
anywhere in any source (never followed); an output folder that is not empty; an importer folder git cannot list or
tracks nothing in.
The game-bytes check (tools/game_bytes_check.py) then runs over <out>, and tools/doa2u_asset.py zips <out> into the
importer release file only with that check's passing report.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IMPORTER = os.path.join(REPO, "tools", "doa2u_importer")
DOA3_IMPORTER = os.path.join(REPO, "tools", "doa3_importer")
TEMPLATES_JSON = os.path.join(IMPORTER, "data", "templates.json")
GAME_DATA = re.compile(r".*\.(xex|xbe|afs|sfd|dat)", re.IGNORECASE)
README = "README.txt"
PLATFORMS = ("windows", "linux")
PYTHON_BY_PLATFORM = {
    "windows": "_internal/python/python.exe",
    "linux": "_internal/python/bin/python3",
}
PYTHON = PYTHON_BY_PLATFORM["windows"]
TEMPLATE_DIR = "_internal/data"
SKIPPED_DIRS = ("_internal/audio", "_internal/native")
SKIPPED_DIR = SKIPPED_DIRS[0]
SKIPPED_BASENAMES = frozenset({"unicorn.lib"})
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


def plan_importer(folder, pkg_name, templates):
    """[(source path, path under out)] and left-out untracked paths for one importer package."""
    if is_link(folder):
        raise Refused(f"{folder}: a symbolic link or junction is never followed")
    if not os.path.isdir(folder):
        raise Refused(f"{folder}: the {pkg_name} folder is missing")
    present = walk(folder)  # also refuses a link anywhere in the importer folder
    tracked = tracked_files(folder)
    copies = []
    for rel in tracked:
        base = rel.rsplit("/", 1)[-1]
        if base.lower() in templates:
            raise Refused(f"importer {pkg_name}/{rel}: a template name in the importer (game data)")
        if GAME_DATA.fullmatch(base):
            raise Refused(f"importer {pkg_name}/{rel}: game data (*.xex, *.xbe, *.afs, *.sfd, *.dat) in the importer")
        path = os.path.join(folder, *rel.split("/"))
        if is_link(path) or not os.path.isfile(path):
            raise Refused(f"importer {pkg_name}/{rel}: tracked by git but not a plain file in {folder}")
        copies.append((path, f"importer/{pkg_name}/" + rel))
    left_out = [f"{pkg_name}/{r}" for r in sorted(set(present) - set(tracked))]
    return copies, left_out


def plan(editor, importer, doa3_importer=DOA3_IMPORTER, *, platform="windows", linux_python=None):
    """[(source path, path under out)], every refusal checked before anything is written."""
    if platform not in PLATFORMS:
        raise Refused(f"--platform {platform!r}: expected one of {', '.join(PLATFORMS)}")
    templates = template_names()
    python_rel = PYTHON_BY_PLATFORM[platform]
    if not os.path.isfile(os.path.join(editor, README)):
        raise Refused(f"{README}: missing in {editor}")
    if linux_python is not None:
        if platform != "linux":
            raise Refused("--linux-python is only valid with --platform linux")
        py_check = os.path.join(linux_python, *python_rel.split("/")[2:])
        if not os.path.isfile(py_check):
            raise Refused(f"{python_rel}: missing in --linux-python {linux_python}")
    else:
        if not os.path.isfile(os.path.join(editor, *python_rel.split("/"))):
            raise Refused(f"{python_rel}: missing in {editor}")
    copies = [(os.path.join(editor, README), "engine/" + README)]
    for rel in walk(os.path.join(editor, "_internal")):
        rel = "_internal/" + rel
        folder, name = rel.rsplit("/", 1)
        rel_lower = rel.lower()
        # Check template-name safety BEFORE skipping directories (a template anywhere outside _internal/data/ refuses).
        if name.lower() in templates:
            if folder == TEMPLATE_DIR:
                continue  # written by the importer at run time
            raise Refused(f"{rel}: a template name outside {TEMPLATE_DIR}/ (game data; the importer writes the nine "
                          f"templates there itself)")
        if any(rel_lower.startswith(d + "/") for d in SKIPPED_DIRS):
            continue
        if name.lower() in SKIPPED_BASENAMES:
            continue
        if linux_python is not None and rel_lower.startswith("_internal/python/"):
            continue
        copies.append((os.path.join(editor, *rel.split("/")), "engine/" + rel))
    if linux_python is not None:
        for rel in walk(linux_python):
            name = rel.rsplit("/", 1)[-1]
            if name.lower() in templates:
                raise Refused(f"_internal/python/{rel}: a template name in --linux-python (game data)")
            if name.lower() in SKIPPED_BASENAMES:
                continue
            copies.append((os.path.join(linux_python, *rel.split("/")), "engine/_internal/python/" + rel))
    imp_copies, left_out = plan_importer(importer, "doa2u_importer", templates)
    copies.extend(imp_copies)
    if doa3_importer is not None:
        d3_copies, d3_left_out = plan_importer(doa3_importer, "doa3_importer", templates)
        copies.extend(d3_copies)
        left_out.extend(d3_left_out)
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
    ap.add_argument("--doa3-importer", default=DOA3_IMPORTER, help="tests only: replaces tools/doa3_importer")
    ap.add_argument("--platform", choices=PLATFORMS, default="windows",
                    help="target platform layout (windows or linux; default windows)")
    ap.add_argument("--linux-python", default=None,
                    help="with --platform linux: directory containing relocatable Linux Python (bin/python3, lib/...) "
                         "with pinned numpy==1.26.3 pillow==10.2.0 unicorn==2.1.4 networkx==3.2.1 for cross-platform SHA-256 parity")
    a = ap.parse_args(argv)
    try:
        if os.path.exists(a.out) and (not os.path.isdir(a.out) or os.listdir(a.out)):
            raise Refused(f"{a.out}: the output folder is not empty")
        copies, left_out = plan(a.editor, a.importer, a.doa3_importer,
                                platform=a.platform, linux_python=a.linux_python)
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
        shutil.copymode(src, dst)
        total += os.path.getsize(dst)
    print(f"doa2u_stage: {len(copies)} files, {total} bytes staged in {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
