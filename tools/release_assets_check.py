"""Compares the files of a release (a draft too) with the four pins of this repository: the importer's and the upscaler's, for Windows
and Linux. The game asks its own release for exactly these files, so none may be missing when it is published.

    py -3 -I tools/release_assets_check.py alpha-v<x.y.z>
    py -3 -I tools/release_assets_check.py --packages <folder> [<folder>]

It also opens the two importer packages: the importer in them must be the one of this commit (HEAD), every file under
tools/doa2u_importer and tools/doa3_importer and no other. A pin does not say that, as an old package has an old pin. A change that
is not committed does not count here, so a package that holds one is refused. Line ends do not count: tools/doa2u_stage.py takes the
files as they lie on its PC, where git may have given them other ones.

With a tag it only asks GitHub, through `gh release view` and `gh release download` (into a temporary folder), and changes nothing.
With --packages it looks for the two importer packages in these folders and asks nobody: for right after they are made, since a new
importer pin costs new PGO profiles. One line for each pin; exit 0 when all of them say ok.
"""
import argparse
import hashlib
import io
import json
import os
import subprocess
import sys
import tarfile
import tempfile
import zipfile

sys.dont_write_bytecode = True  # the import below must not leave tools/__pycache__ in the tree
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I leaves the script's folder off the path
import doa2u_stage  # noqa: E402

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
GITHUB = "Dwreckgg/doa4-online"
IMPORTER_PINS = ("doa2u_importer_pin.txt", "doa2u_importer_pin_linux.txt")
PINS = (*IMPORTER_PINS, "doa2u_upscaler_pin.txt", "doa2u_upscaler_pin_linux.txt")
IN_PACKAGE = "doa2u/importer/"
IMPORTERS = {"doa2u_importer": doa2u_stage.IMPORTER, "doa3_importer": doa2u_stage.DOA3_IMPORTER}
WHAT_TO_DO = ("make the package again from this commit (tools/doa2u_stage.py and what follows), commit its pin, make the PGO profiles "
              "again and upload the new file: docs/RELEASE_CHECKLIST.md, sections 2, 3 and 6")
SHOWN = 4  # names of files in one line


def pin_values(name):
    with open(os.path.join(REPO, name), encoding="utf-8") as f:
        return dict(line.split("=", 1) for line in f.read().split())


def problem(pin, assets):
    """None, or what is wrong with this pin's file. assets: {name: an entry of gh's list}."""
    asset = assets.get(pin["name"])
    if asset is None:
        return "is not in the release"
    if asset.get("size") != int(pin["zip_bytes"]):
        return f"has {asset.get('size')} bytes, not {pin['zip_bytes']}"
    if asset.get("digest") != "sha256:" + pin["sha256"]:
        return f"SHA-256 is {asset.get('digest') or 'not given by gh'}, not sha256:{pin['sha256']}"
    return None


def tree_files():
    """{path under importer/: its bytes} of the two importers as HEAD has them, whatever lies in their folders now."""
    files = {}
    for name, folder in IMPORTERS.items():
        try:
            answer = subprocess.run(["git", "-C", folder, "archive", "--format=tar", "HEAD"], capture_output=True, timeout=60)
        except (OSError, subprocess.SubprocessError) as e:
            raise doa2u_stage.Refused(f"{folder}: git cannot give the files of this commit ({e})")
        if answer.returncode:
            raise doa2u_stage.Refused(f"{folder}: git cannot give the files of this commit: {answer.stderr.decode('utf-8', 'replace').strip()}")
        with tarfile.open(fileobj=io.BytesIO(answer.stdout)) as t:
            files.update({f"{name}/{m.name}": t.extractfile(m).read() for m in t if m.isfile()})
    return files


def plain(data):
    """A text with LF line ends, anything else as it is."""
    return data if b"\0" in data else data.replace(b"\r\n", b"\n")


def package_problem(path, pin, tree):
    """None, or what is wrong with an importer package: it is not the pin's file, or the importer in it is not the commit's."""
    try:
        with open(path, "rb") as f:
            found = hashlib.sha256(f.read()).hexdigest()
        if found != pin["sha256"]:
            return f"SHA-256 is {found}, not {pin['sha256']}"
        with zipfile.ZipFile(path) as z:
            inside = {n[len(IN_PACKAGE):]: z.read(n) for n in z.namelist() if n.startswith(IN_PACKAGE) and not n.endswith("/")}
    except (OSError, zipfile.BadZipFile) as e:
        return f"cannot be read: {e}"
    faults = []
    for what, names in (("not there", tree.keys() - inside.keys()), ("not in this commit", inside.keys() - tree.keys()),
                        ("not the same", {n for n in tree.keys() & inside.keys() if plain(tree[n]) != plain(inside[n])})):
        if names:
            more = f" and {len(names) - SHOWN} more" if len(names) > SHOWN else ""
            faults.append(f"{what}: " + ", ".join(sorted(names)[:SHOWN]) + more)
    return f"the importer in it is not this commit's ({'; '.join(faults)}); {WHAT_TO_DO}" if faults else None


def download_problem(tag, pin, tree, run):
    with tempfile.TemporaryDirectory(prefix="release_assets_") as folder:
        command = ["gh", "release", "download", tag, "--repo", GITHUB, "--pattern", pin["name"], "--dir", folder]
        try:
            answer = run(command, capture_output=True, text=True, encoding="utf-8")
        except OSError as e:
            return f"gh could not be started: {e}"
        if answer.returncode:
            return f"could not be downloaded: {answer.stderr.strip()}"
        return package_problem(os.path.join(folder, pin["name"]), pin, tree)


def report(names, why):
    """One line for each pin of names, why(name, pin) says what is wrong. The exit code."""
    bad = 0
    for name in names:
        pin = pin_values(name)
        text = why(name, pin)
        bad += text is not None
        print(f"{pin['name']}: {text or 'ok'} ({name})")
    return 1 if bad else 0


def check_folders(folders, tree):
    def why(_, pin):
        for folder in folders:
            path = os.path.join(folder, pin["name"])
            if os.path.isfile(path):
                return package_problem(path, pin, tree)
        return "is not in " + " or ".join(folders)
    return report(IMPORTER_PINS, why)


def check_release(tag, tree, run):
    command = ["gh", "release", "view", tag, "--repo", GITHUB, "--json", "assets"]
    try:
        answer = run(command, capture_output=True, text=True, encoding="utf-8")
    except OSError as e:
        print(f"release_assets_check: gh could not be started: {e}")
        return 1
    if answer.returncode:
        print(f"release_assets_check: gh gave no answer: {answer.stderr.strip()}")
        return 1
    try:
        assets = {asset["name"]: asset for asset in json.loads(answer.stdout)["assets"]}
    except (ValueError, KeyError, TypeError) as e:
        print(f"release_assets_check: gh's answer cannot be read: {e!r}")
        return 1

    def why(name, pin):
        return problem(pin, assets) or (download_problem(tag, pin, tree, run) if name in IMPORTER_PINS else None)
    return report(PINS, why)


def main(argv=None, run=subprocess.run):
    ap = argparse.ArgumentParser(description="Compares a release's files with the four importer and upscaler pins, and the importer in "
                                             "the two importer packages with this commit's.")
    what = ap.add_mutually_exclusive_group(required=True)
    what.add_argument("tag", nargs="?", help="alpha-v<x.y.z>")
    what.add_argument("--packages", nargs="+", metavar="FOLDER", help="where the two importer packages lie; GitHub is not asked")
    a = ap.parse_args(argv)
    try:
        tree = tree_files()
    except (doa2u_stage.Refused, OSError) as e:
        print(f"release_assets_check: {e}")
        return 1
    return check_folders(a.packages, tree) if a.packages else check_release(a.tag, tree, run)


if __name__ == "__main__":
    sys.exit(main())
