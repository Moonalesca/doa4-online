"""Writes tests/host/worker_fast_reference.inc: the recompiled text of sub_82375330 (and its GPR save/restore helpers)
that src/doa4_worker_native.h replaces, which worker_fast_host_test.cpp runs beside the native version.

  py -3 -I tests/host/make_worker_fast_reference.py            writes the file
  py -3 -I tests/host/make_worker_fast_reference.py --check    exits 1 when the file is not what generated/ gives now

The bodies are copied as they are from generated/default, without the disassembly comments. Only the standard library is used.
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
GENERATED = os.path.join(HERE, "..", "..", "generated", "default")
OUT = os.path.join(HERE, "worker_fast_reference.inc")
FUNCTIONS = (
    "__savegprlr_15",
    "__restgprlr_15",
    "__savegprlr_16",
    "__restgprlr_16",
    "__savegprlr_20",
    "__restgprlr_20",
    "sub_82375330",
    "sub_823769C0",
    "sub_82375A50",
)


def body(name, texts):
    head = f"DEFINE_REX_FUNC({name}) {{\n"
    found = [t for t in texts if head in t]
    if len(found) != 1:
        sys.exit(f"{name}: defined in {len(found)} generated files, expected 1")
    start = found[0].index(head)
    end = found[0].index("\n}\n", start) + 3
    lines = [line for line in found[0][start:end].split("\n") if not re.match(r"\s*//", line)]
    return "\n".join(lines)


def text():
    texts = []
    for path in sorted(glob.glob(os.path.join(GENERATED, "*_recomp.*.cpp"))):
        with open(path, encoding="utf-8", newline="") as f:
            texts.append(f.read().replace("\r\n", "\n"))
    out = ["// Written by tests/host/make_worker_fast_reference.py from generated/default. Do not edit.", ""]
    for name in FUNCTIONS:
        out.append(body(name, texts))
    return "\n".join(out)


def main():
    want = text().encode("utf-8")
    if sys.argv[1:] == ["--check"]:
        with open(OUT, "rb") as f:
            have = f.read().replace(b"\r\n", b"\n")
        if have != want:
            sys.exit("worker_fast_reference.inc is not what generated/default gives: run make_worker_fast_reference.py")
        print("worker_fast_reference.inc matches generated/default")
        return
    if sys.argv[1:]:
        sys.exit(__doc__)
    with open(OUT, "wb") as f:
        f.write(want)


if __name__ == "__main__":
    main()
