#!/usr/bin/env python3
"""Device-free regression for exact heavy-tag scheduling and dependency reuse."""
import pathlib
import subprocess
import tempfile

root = pathlib.Path(__file__).resolve().parents[2]
sdk = root / "out/sdk-source/rexglue-sdk"
tests = root / "tests/macos"
with tempfile.TemporaryDirectory(prefix="doa4-tag-stability-") as tmp:
    for name in ("blocked_map_lead", "seed_regular_continuation", "ordered_tex_dep_memo"):
        source = tests / (name + "_test.cpp")
        executable = pathlib.Path(tmp) / name
        flags = ["-std=c++20"]
        if name == "ordered_tex_dep_memo":
            flags = ["-std=c++23", "-DREX_PHYSICAL_OFFSET_IN_CODE=1",
                     "-I", str(sdk / "src"), "-I", str(root)]
        subprocess.run(["clang++", *flags, "-O2", "-I", str(sdk / "include"),
                        str(source), "-o", str(executable)], check=True)
        subprocess.run([str(executable)], check=True)
print("Tag stability regression checks passed.")
