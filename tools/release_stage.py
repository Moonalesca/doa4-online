"""Stages a Windows netplay release's assets: DOA4-<tag>-Windows-x64.zip, SHA256SUMS-windows.txt, and, while
BRIDGE_LOOSE_ASSETS is enabled (0.4.25 bridge for 0.4.24 and earlier Windows in-game updaters; remove in 0.4.26), the
loose game files, SHA256SUMS.txt and THIRD_PARTY_NOTICES.md; plus DOA4-launcher.zip when --launcher-zip is given (the
release workflow does not give one while the launcher is retired). The release workflow publishes every file of the
staging folder.

  py -3 -I tools/release_stage.py --build <out/build/win-amd64-release> --out <staging> --tag <alpha-vX.Y.Z>
      --port-commit <sha> --sdk-commit <sha> [--launcher-zip <path>] [--changelog <path>] [--recomplauncher <path>]
      [--extra <name>]

<staging> then holds exactly:
  DOA4-<tag>-Windows-x64.zip   dead_or_alive_4.exe + all GAME_FILES DLLs (picked by name from --build), inner
                               SHA256SUMS.txt ("<sha256 lower hex>  <name>" per game file, LF, in GAME_FILES order),
                               THIRD_PARTY_NOTICES.md (a byte copy of the repository's file), README-netplay.txt
                               (carrying the tag's CHANGELOG.md section), and recomplauncher.json (a byte copy of the
                               repository's file, at the top level, for RecompLauncher, issue #27; the launcher picks
                               the release file by "Windows" and "x64" in its name)
  SHA256SUMS-windows.txt       "<sha256 lower hex>  DOA4-<tag>-Windows-x64.zip\n" (verified by the 0.4.25+ in-game
                               updater before unpacking the zip)
  (0.4.25 bridge only, while BRIDGE_LOOSE_ASSETS is True: GAME_FILES, SHA256SUMS.txt, THIRD_PARTY_NOTICES.md loose so
  0.4.24 and earlier Windows builds auto-update into 0.4.25's zip-based updater; dropped in 0.4.26)
  DOA4-launcher.zip            a copy of --launcher-zip (only when given)
Never game data. Refused (exit 1, the message names the file; nothing is staged): a missing game file; a name under
a folder or matching *.xex, *.afs, *.sfd, *.dat (game data); a name that is not one of the three; a name given
twice; a staging folder that is not empty; a tag that is not <channel>-v<major>.<minor>.<patch>; a commit that is not
hex; a CHANGELOG.md without a section for the tag's <major>.<minor>.<patch> (tools/changelog_section.py); a
dead_or_alive_4.exe that holds TEST_BUILD_MARKER (the two-PC test build, DOA4_RPO_TEST_BUILD: real online Task 22,
rulings R282 and R283; it starts online by default, so a release never carries it); after that, a dead_or_alive_4.exe
that lacks RELEASE_MARKER (not the release build, DOA4_RPO_RELEASE: release plan Task 2; every release ships the
exe that starts DOA ONLINE by default).
--changelog PATH (tests only) replaces the repository's CHANGELOG.md; --recomplauncher PATH (tests only) replaces the
repository's recomplauncher.json (a missing file is refused). --extra NAME (tests only) adds one more name,
relative to --build, so the refusal rules can be exercised.
The DOA2U importer is not staged here: tools/doa2u_asset.py makes its own release file and the pin the exe is built
with (importer download plan, Task 5).
"""
import argparse
import hashlib
import os
import re
import shutil
import sys
import zipfile

sys.dont_write_bytecode = True  # the import below must not leave tools/__pycache__ in the tree
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # -I leaves the script's folder off the path
import changelog_section  # noqa: E402

GAME_FILES = (
    "dead_or_alive_4.exe",
    "dead_or_alive_4_rb.exe",
    "SDL3.dll",
    "TracyClient.dll",
    "rexapp.dll",
    "rexapu-sdl3.dll",
    "rexapu.dll",
    "rexbase.dll",
    "rexfilesystem.dll",
    "rexgpu-xenos-d3d12.dll",
    "rexgpu-xenos-null.dll",
    "rexgpu-xenos-vulkan.dll",
    "rexgpu.dll",
    "rexhid-sdl3.dll",
    "rexhid-xinput.dll",
    "rexhid.dll",
    "rexkernel.dll",
    "rexppc.dll",
    "rexui-sdl3.dll",
    "rexui.dll",
    "rexxam.dll",
    "rexxbdm.dll",
)
SUMS = "SHA256SUMS.txt"
OUTER_SUMS = "SHA256SUMS-windows.txt"
# 0.4.25 bridge release kept loose GAME_FILES + SHA256SUMS.txt + THIRD_PARTY_NOTICES.md one last time so 0.4.24 and
# earlier Windows builds could auto-update into 0.4.25's zip-based updater. Disabled in 0.4.26 (zip-only release).
BRIDGE_LOOSE_ASSETS = False
README = "README-netplay.txt"
NOTICES = "THIRD_PARTY_NOTICES.md"
REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LAUNCHER = "DOA4-launcher.zip"
RL_JSON = "recomplauncher.json"
GAME_DATA = re.compile(r".*\.(xex|afs|sfd|dat)", re.IGNORECASE)
TAG = re.compile(r"[a-z0-9]+-v(\d+\.\d+\.\d+)")
COMMIT = re.compile(r"[0-9a-f]{7,40}")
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
        "Put dead_or_alive_4.exe and all of its DLLs together in one folder (replacing older",
        "copies) and start dead_or_alive_4.exe. There is no game data in this release: on the first start the game asks",
        "for your own Dead or Alive 4 (USA, Europe) (Rev 1) disc image or extracted folder.",
        "SHA256SUMS.txt holds the SHA-256 of the release files.",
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
    for exe_name in ("dead_or_alive_4.exe", "dead_or_alive_4_rb.exe"):
        exe_path = os.path.join(a.build, exe_name)
        if holds_marker(exe_path):
            raise Refused(f"{exe_name}: the two-PC test build (it holds the DOA4_RPO_TEST_BUILD marker): a release "
                          "never carries it")
        if not holds_marker(exe_path, RELEASE_MARKER):
            raise Refused(f"{exe_name}: not the release build (it lacks the DOA4_RPO_RELEASE marker, src/retail/rpo_config.h "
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


def stage(a):
    os.makedirs(a.out, exist_ok=True)
    zip_name = f"DOA4-{a.tag}-Windows-x64.zip"
    zip_path = os.path.join(a.out, zip_name)
    inner_lines = []
    with zipfile.ZipFile(zip_path, "w", zipfile.ZIP_DEFLATED) as z:
        for name in GAME_FILES:
            src = os.path.join(a.build, name)
            with open(src, "rb") as f:
                data = f.read()
            inner_lines.append(f"{hashlib.sha256(data).hexdigest()}  {name}\n")
            z.writestr(name, data)
            if BRIDGE_LOOSE_ASSETS:
                with open(os.path.join(a.out, name), "wb") as out_f:
                    out_f.write(data)
        inner_sums_bytes = "".join(inner_lines).encode("ascii")
        z.writestr(SUMS, inner_sums_bytes)
        if BRIDGE_LOOSE_ASSETS:
            with open(os.path.join(a.out, SUMS), "wb") as out_f:
                out_f.write(inner_sums_bytes)
            shutil.copyfile(os.path.join(REPO, NOTICES), os.path.join(a.out, NOTICES))
        z.write(os.path.join(REPO, NOTICES), arcname=NOTICES)
        z.writestr(README, readme_text(a.tag, a.port_commit, a.sdk_commit, a.changes))
        z.write(a.recomplauncher, arcname=RL_JSON)
    outer_sums = f"{sha256(zip_path)}  {zip_name}\n"
    with open(os.path.join(a.out, OUTER_SUMS), "w", encoding="ascii", newline="\n") as f:
        f.write(outer_sums)
    expected = {zip_name, OUTER_SUMS}
    if BRIDGE_LOOSE_ASSETS:
        expected |= set(GAME_FILES) | {SUMS, NOTICES}
    if a.launcher_zip is not None:
        shutil.copyfile(a.launcher_zip, os.path.join(a.out, LAUNCHER))
        expected.add(LAUNCHER)
    got = set(os.listdir(a.out))
    if got != expected:  # the folder is published as a whole: it must hold exactly these
        raise Refused(f"{a.out}: holds {sorted(got)}, expected {sorted(expected)}")
    for name in sorted(got):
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
