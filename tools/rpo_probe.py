"""Sign in to a real-online server once, through the server's own client code (DOA4 real-online M1, plan Task 10).

    py -3 -I tools/rpo_probe.py --host <ip> --port <port> --key <64 hex> [--build ID] [--timeout S] [--go PATH]

Runs `go run ./cmd/d4ro-probe` in server/ (the Go server's wire and handshake code, a throwaway identity made in
memory; it writes no file) and prints its one line: "probe ok number=<n>" (exit 0) or "probe failed: <reason>"
(exit 1). --key is the server's Ed25519 public key (server.pub, 64 hex digits); it verifies CHALLENGE. Go runs with
GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off GOTELEMETRY=off (the server never fetches a module). Plan Task 22
Step 2 uses this against the deployed server. Each run makes one new player record on that server.
"""
import argparse
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SERVER = os.path.join(os.path.dirname(HERE), "server")
DEFAULT_GO = r"C:/Users/fsop1/tools/go/bin/go.exe"
LINE = re.compile(r"probe (ok number=\d+|failed: .*)")


def main(argv=None):
    ap = argparse.ArgumentParser(description="Sign in to a real-online server once (go run ./cmd/d4ro-probe).")
    ap.add_argument("--host", required=True, help="server address: an IPv4 literal or a name resolved to IPv4")
    ap.add_argument("--port", required=True, type=int, help="server TCP port (7400 on a deployed server)")
    ap.add_argument("--key", required=True, help="the server's Ed25519 public key, 64 hex digits")
    ap.add_argument("--build", default="m1-dev", help="build id sent in HELLO (default m1-dev, rpo_config.h's kBuildId)")
    ap.add_argument("--timeout", type=float, default=5.0, help="seconds for the sign-in (default 5)")
    ap.add_argument("--go", default=DEFAULT_GO, help="the go binary (default %(default)s)")
    a = ap.parse_args(argv)
    if not re.fullmatch(r"[0-9a-fA-F]{64}", a.key):
        print("probe failed: --key must be 64 hex digits", flush=True)
        return 1
    env = dict(os.environ)
    env.update({"GOFLAGS": "-mod=mod", "GOTOOLCHAIN": "local", "GOPROXY": "off", "GOTELEMETRY": "off"})
    cmd = [a.go, "run", "./cmd/d4ro-probe", "-host", a.host, "-port", str(a.port), "-key", a.key, "-build", a.build,
           "-timeout", f"{a.timeout}s"]
    flags = subprocess.CREATE_NO_WINDOW if os.name == "nt" else 0
    try:
        p = subprocess.run(cmd, cwd=SERVER, env=env, capture_output=True, text=True, timeout=a.timeout + 120,
                           creationflags=flags)
    except (OSError, subprocess.SubprocessError) as e:
        print(f"probe failed: could not run go ({type(e).__name__})", flush=True)
        return 1
    lines = [l for l in p.stdout.splitlines() if LINE.fullmatch(l.strip())]
    if lines:
        print(lines[-1].strip(), flush=True)
        return 0 if lines[-1].startswith("probe ok") and p.returncode == 0 else 1
    # go itself failed (a build error): say so in the probe's form, with go's own last lines on stderr
    sys.stderr.write(p.stderr[-2000:])
    print(f"probe failed: go run exited {p.returncode} with no probe line", flush=True)
    return 1


if __name__ == "__main__":
    sys.exit(main())
