"""Writes tests/host/cloth_fast_reference.inc: the recompiled text of the guest functions that src/doa4_cloth_native.h
rewrites, which cloth_fast_host_test.cpp runs beside the native versions.

  py -3 -I tests/host/make_cloth_fast_reference.py            writes the file
  py -3 -I tests/host/make_cloth_fast_reference.py --check    exits 1 when the file is not what generated/ gives now

The bodies are copied as they are from generated/default, without the disassembly comments. tests/host/cloth_fast_shim.h
gives the names they use, so the test needs no SDK. Only the standard library is used.
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
GENERATED = os.path.join(HERE, "..", "..", "generated", "default")
OUT = os.path.join(HERE, "cloth_fast_reference.inc")
# callees before their callers
FUNCTIONS = ("sub_82361E58", "sub_82366CC0", "sub_82364700", "sub_8235D4A0", "sub_82364CC0", "sub_8235E2E8",
             "sub_82366908", "sub_82366AE0", "sub_82366FA0", "sub_82367228", "__savegprlr_25", "__restgprlr_25",
             "sub_82358698")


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
    out = ["// Written by tests/host/make_cloth_fast_reference.py from generated/default. Do not edit.", ""]
    for name in FUNCTIONS:
        out.append(body(name, texts))
    return "\n".join(out)


def main():
    want = text().encode("utf-8")
    if sys.argv[1:] == ["--check"]:
        with open(OUT, "rb") as f:
            have = f.read().replace(b"\r\n", b"\n")
        if have != want:
            sys.exit("cloth_fast_reference.inc is not what generated/default gives: run make_cloth_fast_reference.py")
        print("cloth_fast_reference.inc matches generated/default")
        return
    if sys.argv[1:]:
        sys.exit(__doc__)
    with open(OUT, "wb") as f:
        f.write(want)


if __name__ == "__main__":
    main()
