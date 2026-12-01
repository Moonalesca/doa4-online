"""Stages a netplay release's assets (plan 1b Task 2): the three game files, their checksums, one zip for a manual
download and, when given, the launcher zip (the release workflow does not give one while the launcher is retired). The release workflow publishes every file of the staging folder.

  py -3 -I tools/release_stage.py --build <out/build/win-amd64-release> --out <staging> --tag <alpha-vX.Y.Z>
      --port-commit <sha> --sdk-commit <sha> [--launcher-zip <path>] [--changelog <path>] [--recomplauncher <path>]
      [--extra <name>]

<staging> then holds exactly (with --doa2u, also the doa2u/ tree: see "Optional" below):
  dead_or_alive_4.exe, rexruntime.dll, TracyClient.dll   byte copies from --build (picked by name: nothing else there
                                                          is ever staged; loose, because the in-game updater fetches them)
  SHA256SUMS.txt                                          "<sha256 lower hex>  <name>" per game file, LF, in that order
  THIRD_PARTY_NOTICES.md                                  a byte copy of the repository's file (the BSD notice duty)
  DOA4-<tag>-Windows-x64.zip                              the three, SHA256SUMS.txt, THIRD_PARTY_NOTICES.md, README-netplay.txt
                                                          and recomplauncher.json (a byte copy of the repository's file,
                                                          at the top level, for RecompLauncher, issue #27; the launcher
                                                          picks the release file by "Windows" and "x64" in its name)
                                                          (README-netplay.txt carries the tag's CHANGELOG.md section)
  DOA4-launcher.zip                                       a copy of --launcher-zip (only when given)
Never game data. Refused (exit 1, the message names the file; nothing is staged): a missing game file; a name under
a folder or matching *.xex, *.afs, *.sfd, *.dat (game data); a name that is not one of the three; a name given
twice; a staging folder that is not empty; a tag that is not <channel>-v<major>.<minor>.<patch>; a commit that is not
hex; a CHANGELOG.md without a section for the tag's <major>.<minor>.<patch> (tools/changelog_section.py); a
dead_or_alive_4.exe that holds TEST_BUILD_MARKER (the two-PC test build, DOA4_RPO_TEST_BUILD: real online Task 22,
rulings R282 and R283; it starts online by default, so a release never carries it); after that, a dead_or_alive_4.exe
that lacks RELEASE_MARKER (not the release build, DOA4_RPO_RELEASE: release plan Task 2; every release, --doa2u
included, ships the exe that starts DOA ONLINE by default).
--changelog PATH (tests only) replaces the repository's CHANGELOG.md; --recomplauncher PATH (tests only) replaces the
repository's recomplauncher.json (a missing file is refused). --extra NAME (tests only) adds one more name,
relative to --build, so the refusal rules can be exercised.

Optional, both or neither (DOA2U one-pick Task 6, OP-SDD14): --doa2u <tree> --doa2u-check <report.json> also stages
the doa2u/ tree (tools/doa2u_stage.py's output) as <staging>/doa2u/ and, in the zip, under doa2u/; SHA256SUMS.txt then
lists every tree file after the three, as "doa2u/<path>" in bytewise path order. Refused besides: a report
(tools/game_bytes_check.py) whose verdict is not pass, whose game side is empty or under 1 GiB (--min-game-bytes,
tests only) or lacks one of default.xex, chrtwo.afs, datadvd.afs (base names, any case), whose third-party list is not tools/doa2u_third_party.json or whose third_party files are not pinned
there by (path, size, sha256) (a container member <file>!<member>: its tree file, or the member itself by the
report's members entry, OP-SDD41), whose (path, size, sha256) list is not the tree's as it is now
(a file changed, added, removed or renamed after the check), or that lies inside the tree; a tree file named *.xex,
*.afs, *.sfd or *.dat, or one of the nine derived template names (doa2u_stage.template_names(), any case), or under a
__pycache__ folder; a tree without engine/_internal/python/python.exe; a link in
the tree. The report itself is never staged. Without the two options the staged files are the same bytes as before.
"""
import argparse
import hashlib
import json
import os
import re
import shutil
import sys
import zipfile

sys.dont_write_bytecode = True  # the import below must not leave tools/__pycache__ in the tree
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I leaves the script's folder off the path
import changelog_section  # noqa: E402
import doa2u_stage  # noqa: E402  (template_names(): OP-SDD39 B m1)

GAME_FILES = ("dead_or_alive_4.exe", "rexruntime.dll", "TracyClient.dll")
SUMS = "SHA256SUMS.txt"
README = "README-netplay.txt"
NOTICES = "THIRD_PARTY_NOTICES.md"
REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LAUNCHER = "DOA4-launcher.zip"
RL_JSON = "recomplauncher.json"
GAME_DATA = re.compile(r".*\.(xex|afs|sfd|dat)", re.IGNORECASE)
TAG = re.compile(r"[a-z0-9]+-v(\d+\.\d+\.\d+)")
COMMIT = re.compile(r"[0-9a-f]{7,40}")
DOA2U = "doa2u"
DOA2U_PYTHON = "engine/_internal/python/python.exe"  # the game starts the importer with it (doa4_doa2u_import_flow.cpp)
MIN_GAME_BYTES = 1 << 30  # a check report's game side must hold at least this much (the real one is about 8.3 GB)
GAME_SIDE_NAMES = ("default.xex", "chrtwo.afs", "datadvd.afs")  # a check report's game files must include these
# the pinned third-party list a check report must have used (R2-2): the repository's, beside this script
THIRD_PARTY_LIST = os.path.join(os.path.dirname(os.path.abspath(__file__)), "doa2u_third_party.json")
# The text the two-PC test build logs at start and so holds in its exe (src/retail/rpo_config.h kTestBuildMarker, defined
# under DOA4_RPO_TEST_BUILD only; tests/tools/test_release_tools.py compares the two). tools/rpo_bundle.py requires it.
TEST_BUILD_MARKER = b"DOA4_RPO_TEST_BUILD: the two-PC test build (unset DOA4_RP is online, built-in server)"
# The text the release build logs at start and so holds in its exe (src/retail/rpo_config.h kReleaseMarker, defined under
# DOA4_RPO_RELEASE only; tests/tools/test_release_tools.py compares the two). A release exe must hold it (release plan
# Task 2); tools/np_bundle.py refuses an exe that holds it.
RELEASE_MARKER = b"DOA4_RPO_RELEASE: the release build (unset DOA4_RP is online, built-in server)"


class Refused(Exception):
    pass


def holds_marker(path, marker=TEST_BUILD_MARKER):
    """True when the file's bytes hold `marker` anywhere (read in 1 MiB blocks, each searched with the previous block's
    last len(marker) - 1 bytes in front, so a marker across a block boundary is found)."""
    keep = len(marker) - 1
    tail = b""
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            window = tail + block
            if marker in window:
                return True
            tail = window[-keep:] if keep else b""
    return False


def name_problem(name):
    """Why `name` may never be staged by pattern, or None. Checked before the list rule, so its own reason shows."""
    if "/" in name or "\\" in name:
        return f"{name}: a name under a folder is never staged"
    if GAME_DATA.fullmatch(name):
        return f"{name}: game data (*.xex, *.afs, *.sfd, *.dat) is never staged"
    return None


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def is_link(path):
    return os.path.islink(path) or (hasattr(os.path, "isjunction") and os.path.isjunction(path))


def doa2u_listing(tree):
    """[(path, size, sha256)] of every file under tree, '/' paths in bytewise order. A link refuses."""
    found = []
    stack = [""]
    while stack:
        rel = stack.pop()
        with os.scandir(os.path.join(tree, rel) if rel else tree) as it:
            entries = list(it)
        for e in entries:
            r = f"{rel}/{e.name}" if rel else e.name
            if e.is_symlink() or (hasattr(e, "is_junction") and e.is_junction()):
                raise Refused(f"{DOA2U}/{r}: a link in the doa2u tree is never staged")
            if e.is_dir(follow_symlinks=False):
                stack.append(r)
            elif e.is_file(follow_symlinks=False):
                p = os.path.join(tree, *r.split("/"))
                found.append((r, os.path.getsize(p), sha256(p)))
    return sorted(found, key=lambda x: x[0].encode("utf-8"))


def report_inside_tree(tree, report):
    """True when report lies under tree. Paths on different drives are not inside (commonpath raises for them)."""
    rtree, rrep = os.path.normcase(os.path.abspath(tree)), os.path.normcase(os.path.abspath(report))
    try:
        return os.path.commonpath([rtree, rrep]) == rtree
    except ValueError:
        return False


def check_doa2u(tree, report, min_game_bytes=MIN_GAME_BYTES):
    """The tree's listing, once the tree and its game-bytes check report pass every rule (OP-SDD14)."""
    if is_link(tree) or not os.path.isdir(tree):
        raise Refused(f"--doa2u {tree}: not a folder")
    if report_inside_tree(tree, report):
        raise Refused(f"--doa2u-check {report}: the check report is inside the doa2u tree (it is never staged)")
    listing = doa2u_listing(tree)
    try:
        templates = doa2u_stage.template_names()  # the nine derived template names, lower case (templates.json)
    except (OSError, ValueError, KeyError, TypeError, doa2u_stage.Refused) as e:
        raise Refused(f"the derived template names cannot be read ({e})")
    for rel, _size, _sha in listing:
        if "__pycache__" in rel.split("/"):
            raise Refused(f"{DOA2U}/{rel}: a __pycache__ file is never staged")
        if GAME_DATA.fullmatch(rel.rsplit("/", 1)[-1]):
            raise Refused(f"{DOA2U}/{rel}: game data (*.xex, *.afs, *.sfd, *.dat) is never staged")
        # OP-SDD39 (B m1): an installed doa2u/ holds the nine templates the importer derives from the player's DOA4
        if rel.rsplit("/", 1)[-1].lower() in templates:
            raise Refused(f"{DOA2U}/{rel}: a derived template name (game data the importer writes on the player's PC) "
                          f"is never staged")
    if not any(rel == DOA2U_PYTHON for rel, _s, _h in listing):
        raise Refused(f"{DOA2U}/{DOA2U_PYTHON}: missing (the game starts the DOA2U importer with it)")
    try:
        with open(report, encoding="utf-8") as f:
            rep = json.load(f)
        checked = [(e["path"], e["size"], e["sha256"]) for e in rep["files"]]
        verdict = rep["verdict"]
        game = [(e["path"], int(e["size"])) for e in rep["game"]]
        stats = rep.get("stats", {})
        third = [e["path"] for e in rep.get("third_party", [])]
        third_list = rep.get("third_party_list")
        members = {e["path"]: (e["path"], int(e["size"]), str(e["sha256"])) for e in rep.get("members", [])}
    except (OSError, ValueError, KeyError, TypeError) as e:
        raise Refused(f"--doa2u-check {report}: not a readable game-bytes check report ({e})")
    if verdict != "pass":
        raise Refused(f"--doa2u-check {report}: the check's verdict is {verdict!r}, not 'pass'")
    # R2-2: the pins that let a file pass are the repository's, and each skipped file is pinned there as it was checked
    if not isinstance(third_list, str) or (os.path.normcase(os.path.realpath(third_list))
                                           != os.path.normcase(os.path.realpath(THIRD_PARTY_LIST))):
        raise Refused(f"--doa2u-check {report}: the check used the third-party list {third_list!r}, not "
                      f"{THIRD_PARTY_LIST}")
    try:
        with open(THIRD_PARTY_LIST, encoding="utf-8") as f:
            pinned = {(e["path"], int(e["size"]), e["sha256"]) for e in json.load(f)["files"]}
    except (OSError, ValueError, KeyError, TypeError) as e:
        raise Refused(f"{THIRD_PARTY_LIST}: not a readable third-party list ({e})")
    by_path = {p: (p, s, h) for p, s, h in checked}  # JSON sizes are ints; anything else is simply not pinned
    # a container member (<file>!<member>, OP-SDD39) is third-party through its tree file's pin, or through its own
    # member pin (OP-SDD41): its (path, size, sha256) as the report's members list gives them
    unpinned = sorted(p for p in third if by_path.get(p.split("!", 1)[0]) not in pinned
                      and ("!" not in p or members.get(p) not in pinned))
    if unpinned:
        raise Refused(f"--doa2u-check {report}: third_party files not pinned as checked in {THIRD_PARTY_LIST}: "
                      f"{unpinned[:10]}")
    # the report is bound to a real game side (fix round 1, Minor 3): a check against a dummy --game proves nothing
    game_bytes = sum(s for _p, s in game)
    if not game:
        raise Refused(f"--doa2u-check {report}: the check read no game file")
    # OP-SDD39 (B m2): bound by name too, not only by size: DOA4's two files the templates come from and DOA2U's main
    # archive must be among the game files read (base names, any case)
    have = {str(p).replace(chr(92), "/").rsplit("/", 1)[-1].lower() for p, _s in game}
    lack = [n for n in GAME_SIDE_NAMES if n not in have]
    if lack:
        raise Refused(f"--doa2u-check {report}: the check's game files lack {', '.join(lack)} (the check must read "
                      f"DOA4's default.xex and chrtwo.afs and DOA2U's datadvd.afs)")
    if game_bytes < min_game_bytes:
        raise Refused(f"--doa2u-check {report}: the check's game side is {game_bytes} bytes, under {min_game_bytes} "
                      f"(the player's DOA4 and DOA2U files)")
    reasons = ("period", "majority", "progression", "runs")
    print(f"doa2u check: game side: {len(game)} files, {game_bytes} bytes; low-information skips: game "
          + ", ".join(f"{r} {stats.get('game_low_info_' + r)}" for r in reasons)
          + "; packaged candidates dropped: " + ", ".join(f"{r} {stats.get('packaged_low_info_' + r)}" for r in reasons)
          + f"; accepted windows {stats.get('accepted_windows')}")
    for key, what in (("allow_listed", "allow-listed"), ("third_party", "third-party (pinned)")):
        entries = [e for e in rep.get(key, []) if isinstance(e, dict)]
        n_members = sum(1 for e in entries if "!" in str(e.get("path", "")))  # <file>!<member> (OP-SDD42)
        print(f"doa2u check: {what}: {len(entries) - n_members} files, {n_members} members, "
              f"{sum(e.get('matched_bytes', 0) for e in entries)} bytes matched, "
              f"{sum(e.get('run_count', 0) for e in entries)} runs")
    if checked != listing:
        have, saw = {x[0]: x for x in listing}, {x[0]: x for x in checked}
        diff = sorted(set(have) ^ set(saw)) + sorted(r for r in set(have) & set(saw) if have[r] != saw[r])
        raise Refused(f"--doa2u {tree}: the tree changed after its check (files differing: {diff[:10]})")
    return listing


def readme_text(tag, port_commit, sdk_commit, changes):
    """changes: the tag's CHANGELOG.md section (changelog_section.section), placed under the build lines."""
    lines = [
        f"Dead or Alive 4 Online {tag}",
        f"Built from the port commit {port_commit} with the SDK commit {sdk_commit} (LLVM 23.1.4).",
        "",
        f"What's new in {TAG.fullmatch(tag).group(1)}:",
        "",
        *changes.rstrip("\n").split("\n"),
        "",
        "Both players need this same release: the online handshake compares the compiled code.",
        "Put dead_or_alive_4.exe, rexruntime.dll and TracyClient.dll together in one folder (replacing older",
        "copies) and start dead_or_alive_4.exe. There is no game data in this release: on the first start the game asks",
        "for your own Dead or Alive 4 (USA, Europe) (Rev 1) disc image or extracted folder.",
        "SHA256SUMS.txt holds the SHA-256 of the three files.",
        "Optional: the DOAX2 swimsuits, built on your PC from your own USA copy of Dead or Alive Xtreme 2 (on the first",
        "start, or Esc menu, Extras tab). No DOAX2 data is in this release.",
        "",
        "Needs Windows 10/11 64-bit, a CPU with SSE4.2 (Intel Core from 2008 (Nehalem) / AMD FX from 2011 (Bulldozer) or newer) and at least two cores, and the Microsoft Visual C++ 2015-2022 x64",
        "runtime. Online play: Esc menu, Online tab (Host, or Join with the other player's code).",
        "",
        "Firewall: the first time you host or join, Windows asks whether to allow the game through the firewall. This",
        "happens on both players' PCs. Tick both Private and Public networks (Public is unticked by default, and a",
        "Public network then blocks the connection), then Allow. The prompt can hide behind the fullscreen game: press",
        "Alt+Tab. If the other player still cannot connect, turn on UPnP or NAT-PMP in the host's router, or forward UDP 7200 to",
        "the host PC.",
    ]
    return "\r\n".join(lines) + "\r\n"


def check_args(a):
    if not TAG.fullmatch(a.tag or ""):
        raise Refused(f"--tag {a.tag!r}: not <channel>-v<major>.<minor>.<patch> (for example alpha-v0.3.0)")
    for opt, value in (("--port-commit", a.port_commit), ("--sdk-commit", a.sdk_commit)):
        if not COMMIT.fullmatch(value or ""):
            raise Refused(f"{opt} {value!r}: not a commit id (7 to 40 lower-case hex digits)")
    version = TAG.fullmatch(a.tag).group(1)
    if not os.path.isfile(a.changelog):
        raise Refused(f"{a.changelog}: not found, so there is no section for {version}")
    with open(a.changelog, encoding="utf-8-sig") as f:
        try:
            a.changes = changelog_section.section(f.read(), version)
        except changelog_section.NoSection as e:
            raise Refused(f"{a.changelog}: {e}: add the release's notes first")
    names = list(GAME_FILES) + ([a.extra] if a.extra is not None else [])
    for name in names:
        problem = name_problem(name)
        if problem:
            raise Refused(problem)
    for name in names:
        if name not in GAME_FILES:
            raise Refused(f"{name}: not one of the release files ({', '.join(GAME_FILES)})")
    seen = set()
    for name in names:
        if name.lower() in seen:
            raise Refused(f"{name}: named twice")
        seen.add(name.lower())
    for name in GAME_FILES:
        if not os.path.isfile(os.path.join(a.build, name)):
            raise Refused(f"{name}: missing in {a.build}")
    if holds_marker(os.path.join(a.build, GAME_FILES[0])):
        raise Refused(f"{GAME_FILES[0]}: the two-PC test build (it holds the DOA4_RPO_TEST_BUILD marker): a release "
                      "never carries it")
    if not holds_marker(os.path.join(a.build, GAME_FILES[0]), RELEASE_MARKER):
        raise Refused(f"{GAME_FILES[0]}: not the release build (it lacks the DOA4_RPO_RELEASE marker, src/retail/rpo_config.h "
                      "kReleaseMarker): a release carries only the exe configured with -DDOA4_RPO_RELEASE=ON, which starts "
                      "DOA ONLINE by default")
    if not os.path.isfile(os.path.join(REPO, NOTICES)):
        raise Refused(f"{NOTICES}: missing in {REPO}")
    if not os.path.isfile(a.recomplauncher):
        raise Refused(f"{a.recomplauncher}: the RecompLauncher file is missing")
    if a.launcher_zip is not None and not os.path.isfile(a.launcher_zip):
        raise Refused(f"{a.launcher_zip}: the launcher zip is missing")
    if os.path.exists(a.out) and (not os.path.isdir(a.out) or os.listdir(a.out)):
        raise Refused(f"{a.out}: the staging folder is not empty")
    if (a.doa2u is None) != (a.doa2u_check is None):
        raise Refused("--doa2u and --doa2u-check: give both or neither (the tree is staged only with its check's report)")
    a.doa2u_files = check_doa2u(a.doa2u, a.doa2u_check, a.min_game_bytes) if a.doa2u is not None else None


def stage(a):
    os.makedirs(a.out, exist_ok=True)
    for name in GAME_FILES:
        shutil.copyfile(os.path.join(a.build, name), os.path.join(a.out, name))
    shutil.copyfile(os.path.join(REPO, NOTICES), os.path.join(a.out, NOTICES))
    # the checksums are of the staged copies, the bytes that are published
    sums = "".join(f"{sha256(os.path.join(a.out, name))}  {name}\n" for name in GAME_FILES)
    tree_names = []
    if a.doa2u_files is not None:
        for rel, _size, _sha in a.doa2u_files:  # only the checked files: an empty folder is never staged
            dst = os.path.join(a.out, DOA2U, *rel.split("/"))
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copyfile(os.path.join(a.doa2u, *rel.split("/")), dst)
        staged = doa2u_listing(os.path.join(a.out, DOA2U))
        if staged != a.doa2u_files:  # a file changed while it was copied
            raise Refused(f"{a.out}/{DOA2U}: the staged copy differs from the checked tree")
        tree_names = [rel for rel, _size, _sha in staged]
        sums += "".join(f"{sha}  {DOA2U}/{rel}\n" for rel, _size, sha in staged)
    with open(os.path.join(a.out, SUMS), "w", encoding="utf-8", newline="\n") as f:
        f.write(sums)
    zip_name = f"DOA4-{a.tag}-Windows-x64.zip"
    with zipfile.ZipFile(os.path.join(a.out, zip_name), "w", zipfile.ZIP_DEFLATED) as z:
        for name in GAME_FILES + (SUMS,):
            z.write(os.path.join(a.out, name), arcname=name)
        z.write(os.path.join(a.out, NOTICES), arcname=NOTICES)
        z.writestr(README, readme_text(a.tag, a.port_commit, a.sdk_commit, a.changes))
        z.write(a.recomplauncher, arcname=RL_JSON)  # in the zip only: never a loose staged file
        for rel in tree_names:
            z.write(os.path.join(a.out, DOA2U, *rel.split("/")), arcname=f"{DOA2U}/{rel}")
    expected = set(GAME_FILES) | {SUMS, NOTICES, zip_name} | ({DOA2U} if a.doa2u_files is not None else set())
    if a.launcher_zip is not None:
        shutil.copyfile(a.launcher_zip, os.path.join(a.out, LAUNCHER))
        expected.add(LAUNCHER)
    got = set(os.listdir(a.out))
    if got != expected:  # the folder is published as a whole: it must hold exactly these
        raise Refused(f"{a.out}: holds {sorted(got)}, expected {sorted(expected)}")
    for name in sorted(got):
        if name == DOA2U:
            print(f"staged {DOA2U}/  {len(a.doa2u_files)} files, {sum(s for _r, s, _h in a.doa2u_files)} bytes")
            continue
        print(f"staged {name}  {os.path.getsize(os.path.join(a.out, name))} bytes")


def main(argv=None):
    ap = argparse.ArgumentParser(description="Stages a netplay release's assets.")
    ap.add_argument("--build", required=True, help="the build folder (out/build/win-amd64-release)")
    ap.add_argument("--out", required=True, help="the staging folder (new or empty)")
    ap.add_argument("--tag", required=True)
    ap.add_argument("--port-commit", required=True)
    ap.add_argument("--sdk-commit", required=True)
    ap.add_argument("--launcher-zip")
    ap.add_argument("--changelog", default=changelog_section.DEFAULT, help="tests only: replaces the repository's CHANGELOG.md")
    ap.add_argument("--recomplauncher", default=os.path.join(REPO, RL_JSON),
                    help="tests only: replaces the repository's recomplauncher.json")
    ap.add_argument("--extra", help="tests only: one more name, relative to --build, to exercise the refusal rules")
    ap.add_argument("--doa2u", help="the doa2u/ tree (tools/doa2u_stage.py's output); needs --doa2u-check")
    ap.add_argument("--doa2u-check", help="the tree's tools/game_bytes_check.py report; needs --doa2u")
    ap.add_argument("--min-game-bytes", type=int, default=MIN_GAME_BYTES,
                    help="tests only: the least game-side total a check report must name (default 1 GiB)")
    a = ap.parse_args(argv)
    try:
        check_args(a)
        stage(a)
    except Refused as e:
        print(f"release_stage: refused: {e}")
        return 1
    print(f"release_stage: {a.tag} staged in {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
