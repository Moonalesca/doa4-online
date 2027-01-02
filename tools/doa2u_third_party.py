"""Proposes the pinned third-party list of a doa2u/ tree (DOA2U one-pick plan Task 6, ruling OP-SDD18 (b)):

  py -3 -I tools/doa2u_third_party.py --tree <doa2u folder> --out <list.json>

Only native binaries (*.dll, *.pyd, *.exe, *.lib) under engine/_internal/python/ and engine/_internal/native/ are
proposed, never an ALLOW_LIST path of tools/game_bytes_check.py, and each only when one row of SOURCES (one row per
upstream project, by path pattern) matches it. The source text names the project and its version: read from the
package's *.dist-info/METADATA where the row names one, otherwise from the row's version file, otherwise the row's
fixed text. A native binary no row matches is not proposed (it stays checked) and is printed. The list holds paths,
sizes, SHA-256 hashes and source names only, never bytes of any file. game_bytes_check.py skips a listed file only
while its size and hash equal the entry, and the pin never proves that the file came from upstream.

Member pins (OP-SDD41): every packaged file that is a .NET single-file bundle (found by game_bytes_check's own bundle
reader, whatever its name) has its own *.deps.json member read; in its RID-specific target(s) (a target name with a
'/', such as ".NETCoreApp,Version=v8.0/win-x64"), every "runtime" and "native" asset of a package whose key starts
with one of RUNTIME_PACKS (the NETCore and WindowsDesktop runtime packs) is proposed as <file>!<member> with the
member's own (inflated) size and SHA-256, source "Microsoft .NET runtime pack <package key> (MIT)", when an entry of
the bundle has exactly that name (the deps.json's '\\' read as '/'). Never any other package (the app's own project
package, reference packages, NuGet packages), never a "resources" asset, never a member the deps.json does not list
(satellite resources, the json files): those stay checked. A bundle that cannot be read, with no deps.json member
(or more than one), or whose deps.json does not parse gives no member pins, and says why (the members stay checked:
fail closed). A runtime-pack asset name that any other package of the RID targets also lists (as a runtime, native
or resources asset: the project, a reference package, the other pack; OP-SDD42) is printed, not proposed, since the
one bundle entry of that name may hold either package's bytes; so is a listed asset absent from the bundle, or one
named by two bundle entries. Member pins follow the file pins in the list.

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
from game_bytes_check import (ALLOW_LIST, ContainerError, container_kind, may_be_container,  # noqa: E402
                              net_bundle_members, walk)

# OP-SDD41: the package key prefixes of the Microsoft runtime packs a self-contained .NET bundle carries
RUNTIME_PACKS = ("runtimepack.Microsoft.NETCore.App.Runtime.", "runtimepack.Microsoft.WindowsDesktop.App.Runtime.")
NATIVE = (".dll", ".pyd", ".exe", ".lib")
ROOTS = ("engine/_internal/python/", "engine/_internal/native/")
SP = "engine/_internal/python/Lib/site-packages/"
SP_LINUX = "engine/_internal/python/lib/python3.12/site-packages/"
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
    ("cpython-linux", r"engine/_internal/python/(bin/python3|lib/python3\.12/lib-dynload/_codecs_jp\.cpython-312-x86_64-linux-gnu\.so)", None, None,
     "CPython {version} (python-build-standalone Linux x86_64)", "3.12.16"),
    ("numpy-linux", SP_LINUX + r"numpy/" + _names(_NUMPY_PYD) + r"\.cpython-312-x86_64-linux-gnu\.so", "numpy",
     (SP_LINUX + "numpy/version.py", r"\bversion\s*=\s*['\"]([^'\"]+)['\"]"), "numpy {version}", "1.26.3"),
    ("pillow-libs-linux", SP_LINUX + r"pillow\.libs/lib(jpeg|lcms2)-[^/]+\.so(?:\.[0-9]+)*", "pillow",
     (SP_LINUX + "PIL/_version.py", r"__version__\s*=\s*['\"]([^'\"]+)['\"]"), "Pillow {version} (bundled native libs)", "10.2.0"),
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


def bundle_member_pins(rel, data):
    """(entries, notes) for one packaged file (OP-SDD41): when it is a .NET single-file bundle (the gate's own reader
    decides, never the name), the member pins of the runtime and native assets its own deps.json lists, in its
    RID-specific target(s), under a package whose key starts with one of RUNTIME_PACKS, matched to the bundle's entry
    names exactly; notes: [line] of what was not proposed and why. Not a bundle: ([], [])."""
    if container_kind(rel, data) != ".NET bundle":
        return [], []
    try:
        members = list(net_bundle_members(data))
    except ContainerError as e:
        return [], [f"no member pins for {rel}: the bundle cannot be read ({e})"]
    count = {}
    for name, _b in members:
        count[name] = count.get(name, 0) + 1
    deps = [(name, b) for name, b in members if "/" not in name and name.endswith(".deps.json")]
    if len(deps) != 1:
        return [], [f"no member pins for {rel}: " + ("no deps.json member" if not deps else
                                                       f"{len(deps)} deps.json members {[n for n, _ in deps]}")]
    try:
        targets = json.loads(deps[0][1].decode("utf-8-sig"))["targets"]
        # OP-SDD42: the owners of every asset name, over every package and asset kind of the RID targets, so a name a
        # runtime pack lists that the project, a reference or any other package also lists is never proposed
        owners = {}  # asset name -> {package key}
        candidates = []  # names a runtime pack lists as a runtime or native asset, in the deps.json's order
        for tname, target in targets.items():
            if "/" not in tname:  # the RID-specific targets only (".NETCoreApp,Version=v8.0/win-x64")
                continue
            for pkg, info in target.items():
                for kind in ("runtime", "native", "resources"):
                    for asset in (info.get(kind) or {}):
                        name = asset.replace(chr(92), "/")
                        owners.setdefault(name, set()).add(pkg)
                        if kind != "resources" and pkg.startswith(RUNTIME_PACKS):
                            candidates.append(name)
        listed = {name: owners[name] for name in candidates}  # asset name -> every package that lists it
    except (ValueError, KeyError, TypeError, AttributeError) as e:
        return [], [f"no member pins for {rel}: its deps.json member {deps[0][0]} does not parse ({e!r})"]
    body = dict(members)
    entries, notes = [], []
    for asset, pkgs in listed.items():
        if len(pkgs) != 1:
            notes.append(f"not proposed {rel}!{asset}: listed by {len(pkgs)} packages {sorted(pkgs)}")
        elif asset not in body:
            notes.append(f"not proposed {rel}!{asset}: listed by {next(iter(pkgs))} but not in the bundle")
        elif count[asset] != 1:
            notes.append(f"not proposed {rel}!{asset}: {count[asset]} bundle entries of that name")
        else:
            b = body[asset]
            entries.append({"path": f"{rel}!{asset}", "size": len(b), "sha256": hashlib.sha256(b).hexdigest(),
                            "source": f"Microsoft .NET runtime pack {next(iter(pkgs))} (MIT)"})
    return entries, notes


def propose_members(tree, rels):
    """(entries, notes) of bundle_member_pins over every packaged file whose first bytes may make it a container."""
    entries, notes = [], []
    for rel in rels:
        path = os.path.join(tree, *rel.split("/"))
        with open(path, "rb") as f:
            head = f.read(4)
            if not may_be_container(rel, head):
                continue
            data = head + f.read()
        e, n = bundle_member_pins(rel, data)
        entries += e
        notes += n
    return entries, notes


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
        members, member_notes = propose_members(a.tree, walk(a.tree, None))
        doc = {"comment": ("Pinned third-party native binaries of the doa2u/ tree (tools/doa2u_third_party.py), and "
                           "the Microsoft .NET runtime-pack members of its .NET single-file bundle as "
                           "<file>!<member>. Paths, sizes, SHA-256 and source names only. A pin skips the "
                           "game-bytes check of a file or member by its hash; it does not prove the file came from "
                           "upstream (the user checks that before publication)."),
               "files": entries + members}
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
    for e in members:
        print(f"proposed member {e['path']}: {e['source']}", flush=True)
    for line in member_notes:
        print(line, flush=True)
    print(f"doa2u_third_party: {len(entries)} proposed, {len(members)} member pins proposed, {len(skipped)} native "
          f"binaries not proposed", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
