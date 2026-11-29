"""Proposes the pinned third-party list of a doa2u/ tree (DOA2U one-pick plan Task 6, ruling OP-SDD18 (b)):

  py -3 -I tools/doa2u_third_party.py --tree <doa2u folder> --out <list.json>

Only native binaries (*.dll, *.pyd, *.exe, *.lib) under engine/_internal/python/ and engine/_internal/native/ are
proposed, never an ALLOW_LIST path of tools/game_bytes_check.py, and each only when one row of SOURCES (one row per
upstream project, by path pattern) matches it. The source text names the project and its version: read from the
package's *.dist-info/METADATA where the row names one, otherwise from the row's version file, otherwise the row's
fixed text. A native binary no row matches is not proposed (it stays checked) and is printed. The list holds paths,
sizes, SHA-256 hashes and source names only, never bytes of any file. game_bytes_check.py skips a listed file only
while its size and hash equal the entry, and the pin never proves that the file came from upstream.

Exit 0 = written, 2 = a usage or read error (--out must not exist).
"""
import argparse
import hashlib
import json
import os
import re
import sys

sys.dont_write_bytecode = True  # the import below must not leave tools/__pycache__ in the tree
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I leaves the script's folder off the path
from game_bytes_check import ALLOW_LIST, walk  # noqa: E402

NATIVE = (".dll", ".pyd", ".exe", ".lib")
ROOTS = ("engine/_internal/python/", "engine/_internal/native/")
SP = "engine/_internal/python/Lib/site-packages/"
# R2-4: the extension modules by name (the bundle's own today), never a folder pattern: a new .pyd is not proposed
_CPYTHON_PYD = ("_asyncio", "_bz2", "_ctypes", "_ctypes_test", "_decimal", "_elementtree", "_hashlib", "_lzma", "_msi",
                "_multiprocessing", "_overlapped", "_queue", "_socket", "_sqlite3", "_ssl", "_testbuffer", "_testcapi",
                "_testclinic", "_testconsole", "_testimportmultiple", "_testinternalcapi", "_testmultiphase",
                "_testsinglephase", "_uuid", "_wmi", "_zoneinfo", "pyexpat", "select", "unicodedata", "winsound")
_PIL_PYD = ("_imaging", "_imagingcms", "_imagingft", "_imagingmath", "_imagingmorph", "_imagingtk", "_webp")
_NUMPY_PYD = ("core/_multiarray_tests", "core/_multiarray_umath", "core/_operand_flag_tests", "core/_rational_tests",
              "core/_simd", "core/_struct_ufunc_tests", "core/_umath_tests", "fft/_pocketfft_internal",
              "linalg/_umath_linalg", "linalg/lapack_lite", "random/_bounded_integers", "random/_common",
              "random/_generator", "random/_mt19937", "random/_pcg64", "random/_philox", "random/_sfc64",
              "random/bit_generator", "random/mtrand")


def _names(names):
    return "(" + "|".join(re.escape(n) for n in names) + ")"
# (name, path pattern (full match, '/' separators, relative to the doa2u folder), METADATA distribution or None,
#  (version file, regex with the version as group 1) or None, text with {version}, fixed version text)
SOURCES = (
    ("cpython", r"engine/_internal/python/(python\.exe|python3\.dll|python3\d+\.dll|DLLs/" + _names(_CPYTHON_PYD)
     + r"\.pyd)",
     None, None, "CPython {version}", "3.12.x"),
    ("openssl", r"engine/_internal/python/DLLs/lib(crypto|ssl)-3\.dll", None, None,
     "OpenSSL {version} (the CPython Windows build)", "3.x"),
    ("sqlite", r"engine/_internal/python/DLLs/sqlite3\.dll", None, None,
     "SQLite {version} (the CPython Windows build)", "3.x"),
    ("libffi", r"engine/_internal/python/DLLs/libffi-8\.dll", None, None,
     "libffi {version} (the CPython Windows build)", "3.4.x"),
    ("zlib", r"engine/_internal/python/DLLs/zlib1\.dll", None, None, "zlib {version}", "1.x"),
    ("msvc", r"engine/_internal/(python/vcruntime140(_1)?\.dll|native/(vcruntime140(_1)?|msvcp140(_1|_2)?|concrt140)\.dll)",
     None, None, "Microsoft Visual C++ Redistributable {version}", "14.x"),
    ("pillow", SP + r"PIL/" + _names(_PIL_PYD) + r"\.cp312-win_amd64\.pyd", "pillow", (SP + "PIL/_version.py", r"__version__\s*=\s*['\"]([^'\"]+)['\"]"),
     "Pillow {version}", "10.x"),
    ("numpy", SP + r"numpy/" + _names(_NUMPY_PYD) + r"\.cp312-win_amd64\.pyd", "numpy", (SP + "numpy/version.py", r"\bversion\s*=\s*['\"]([^'\"]+)['\"]"),
     "numpy {version}", "1.26.x"),
    ("openblas", SP + r"numpy\.libs/libopenblas[^/]*\.dll", "numpy",
     (SP + "numpy/version.py", r"\bversion\s*=\s*['\"]([^'\"]+)['\"]"), "numpy {version} (OpenBLAS)", "1.26.x"),
    ("unicorn", SP + r"unicorn/lib/unicorn\.(dll|lib)", "unicorn", None, "unicorn {version}", "2.x"),
)


class UsageError(Exception):
    pass


def read_text(tree, rel):
    try:
        with open(os.path.join(tree, *rel.split("/")), encoding="utf-8", errors="replace") as f:
            return f.read()
    except OSError:
        return None


def metadata_version(tree, rels, dist):
    """The Version: line of site-packages/<dist>-*.dist-info/METADATA (the name compared case-folded), or None."""
    pat = re.compile(re.escape(SP) + re.escape(dist) + r"-[^/]+\.dist-info/METADATA", re.IGNORECASE)
    for rel in rels:
        if pat.fullmatch(rel):
            m = re.search(r"(?m)^Version:\s*(\S+)\s*$", read_text(tree, rel) or "")
            if m:
                return m.group(1)
    return None


def version_of(tree, rels, row):
    _name, _pat, dist, vfile, _text, fixed = row
    if dist:
        v = metadata_version(tree, rels, dist)
        if v:
            return v
    if vfile and vfile[0] in rels:
        m = re.search(vfile[1], read_text(tree, vfile[0]) or "")
        if m:
            return m.group(1)
    return fixed


def propose(tree):
    """(entries, not_proposed): the proposed list, and [(path, reason)] of every native binary not proposed."""
    rels = walk(tree, None)
    entries, skipped = [], []
    for rel in rels:
        if not rel.lower().endswith(NATIVE):
            continue
        if not rel.startswith(ROOTS):
            skipped.append((rel, "outside engine/_internal/python/ and engine/_internal/native/"))
            continue
        if rel in ALLOW_LIST:
            skipped.append((rel, "allow-listed (the editor authors' own build)"))
            continue
        rows = [r for r in SOURCES if re.fullmatch(r[1], rel)]
        if len(rows) != 1:
            skipped.append((rel, "no source rule matches" if not rows else f"{len(rows)} source rules match"))
            continue
        with open(os.path.join(tree, *rel.split("/")), "rb") as f:
            data = f.read()
        entries.append({"path": rel, "size": len(data), "sha256": hashlib.sha256(data).hexdigest(),
                        "source": rows[0][4].format(version=version_of(tree, rels, rows[0]))})
    return entries, skipped


def main(argv=None):
    ap = argparse.ArgumentParser(description="Proposes the pinned third-party list of a doa2u/ tree.")
    ap.add_argument("--tree", required=True, help="the doa2u folder (tools/doa2u_stage.py's output)")
    ap.add_argument("--out", required=True, help="the JSON list to write (must not exist)")
    a = ap.parse_args(argv)
    try:
        if os.path.exists(a.out):
            raise UsageError(f"{a.out}: already exists")
        if not os.path.isdir(a.tree):
            raise UsageError(f"{a.tree}: not a folder")
        entries, skipped = propose(a.tree)
        doc = {"comment": ("Pinned third-party native binaries of the doa2u/ tree (tools/doa2u_third_party.py). "
                           "Paths, sizes, SHA-256 and source names only. A pin skips the game-bytes check of a file "
                           "by its hash; it does not prove the file came from upstream (the user checks that "
                           "before publication)."),
               "files": entries}
        tmp = a.out + ".tmp"
        with open(tmp, "w", encoding="utf-8", newline="\n") as f:
            json.dump(doc, f, indent=1)
            f.write("\n")
        os.replace(tmp, a.out)
    except Exception as e:  # a usage error, a read error or any other: exit 2, nothing written
        print(f"doa2u_third_party: error: {e}", flush=True)
        return 2
    for e in entries:
        print(f"proposed {e['path']}: {e['source']}", flush=True)
    for rel, why in skipped:
        print(f"not proposed {rel}: {why}", flush=True)
    print(f"doa2u_third_party: {len(entries)} proposed, {len(skipped)} native binaries not proposed", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
