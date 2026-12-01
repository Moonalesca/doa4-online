"""Build the Linux server bundle for the droplet (plan Task 7; DROPLET.md Part B).

    py -3 -I make_bundle.py --key <server.key> --out <bundle.tar.gz> [--build <id> ...] [--go <go>]

The go binary is --go, else D4RO_GO (when set and not empty), else go on PATH, else the script refuses.

Cross-builds d4ro-server (GOOS=linux GOARCH=amd64 CGO_ENABLED=0, -trimpath) and packs exactly four
files at the top of a .tar.gz: d4ro-server, d4ro.json (this folder's, with "builds" replaced when
--build is given), d4ro.service, server.key (the 32-byte seed). Its temporary files live under the
system temp folder and are removed; the only file written elsewhere is --out. The bundle holds the
server's private key: it never goes into a repository (the script refuses an --out inside this
worktree) and is handed only to the user.
"""
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tarfile
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
SERVER = os.path.dirname(HERE)
WORKTREE = os.path.dirname(SERVER)
NAMES = ["d4ro-server", "d4ro.json", "d4ro.service", "server.key"]
MODES = {"d4ro-server": 0o755, "d4ro.json": 0o644, "d4ro.service": 0o644, "server.key": 0o600}
ELF = bytes([0x7F]) + b"ELF"


def inside(path, root):
    path, root = os.path.normcase(os.path.abspath(path)), os.path.normcase(os.path.abspath(root))
    return path == root or path.startswith(root + os.sep)


def resolve_go(arg):
    """Task 26 sweep (#0881): the go binary: --go when given, else D4RO_GO when set and not empty, else go on PATH
    (shutil.which); None when none resolves."""
    return arg or os.environ.get("D4RO_GO") or shutil.which("go")


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--key", required=True, help="the server's private key file (32-byte seed)")
    ap.add_argument("--out", required=True, help="the bundle to write (.tar.gz)")
    ap.add_argument("--build", action="append", default=[], help="a build id the server serves (repeatable)")
    ap.add_argument("--go", default=None, help="the go binary (default: D4RO_GO, else go on PATH)")
    a = ap.parse_args()
    go = resolve_go(a.go)
    if not go:
        sys.exit("make_bundle: no go binary: pass --go, set D4RO_GO, or put go on PATH")

    with open(a.key, "rb") as f:
        key = f.read()
    if len(key) != 32:
        sys.exit(f"make_bundle: {a.key}: {len(key)} bytes, want the 32-byte seed")
    out = os.path.abspath(a.out)
    if inside(out, WORKTREE):
        sys.exit(f"make_bundle: --out {out} is inside the worktree {WORKTREE}; a bundle holds the private key")
    with open(os.path.join(HERE, "d4ro.json"), encoding="utf-8") as f:
        settings = json.load(f)
    if a.build:
        settings["builds"] = [{"id": b, "refuse_text": ""} for b in a.build]
    if not settings.get("builds"):
        print("make_bundle: WARNING: no build is served (builds is empty): every game sign-in will be refused", file=sys.stderr)

    tmp = tempfile.mkdtemp(prefix="d4ro-bundle-")
    try:
        env = dict(os.environ, GOOS="linux", GOARCH="amd64", CGO_ENABLED="0",
                   GOFLAGS="-mod=mod", GOTOOLCHAIN="local", GOPROXY="off", GOTELEMETRY="off")
        exe = os.path.join(tmp, "d4ro-server")
        subprocess.run([go, "build", "-trimpath", "-o", exe, "./cmd/d4ro-server"], cwd=SERVER, env=env, check=True)
        with open(exe, "rb") as f:
            if f.read(4) != ELF:
                sys.exit("make_bundle: the built program is not an ELF file")
        with open(os.path.join(tmp, "d4ro.json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(settings, f, indent=1)
            f.write("\n")
        with open(os.path.join(HERE, "d4ro.service"), "rb") as f:
            unit = f.read().replace(b"\r\n", b"\n")  # systemd reads LF
        with open(os.path.join(tmp, "d4ro.service"), "wb") as f:
            f.write(unit)
        with open(os.path.join(tmp, "server.key"), "wb") as f:
            f.write(key)

        def norm(ti):
            ti.mode = MODES[ti.name]
            ti.uid = ti.gid = 0
            ti.uname = ti.gname = "root"
            return ti

        bundle = os.path.join(tmp, "bundle.tar.gz")
        with tarfile.open(bundle, "w:gz") as tf:
            for n in NAMES:
                tf.add(os.path.join(tmp, n), arcname=n, filter=norm)
        with tarfile.open(bundle, "r:gz") as tf:
            got = tf.getnames()
        if got != NAMES:
            sys.exit(f"make_bundle: the bundle lists {got}, want {NAMES}")
        os.makedirs(os.path.dirname(out), exist_ok=True)
        shutil.copyfile(bundle, out)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    with open(out, "rb") as f:
        digest = hashlib.sha256(f.read()).hexdigest()
    print(f"make_bundle: wrote {out} ({', '.join(NAMES)}) sha256 {digest}")


if __name__ == "__main__":
    main()
