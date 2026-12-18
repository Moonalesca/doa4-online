"""Tests for DOA3 importer staging in tools/doa2u_stage.py and zero-game-bytes gate in tools/doa2u_asset.py.

  py -3 -I -B tests/tools/test_doa3_stage.py -v
"""
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tempfile
import unittest
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
TOOLS = os.path.join(REPO, "tools")
DSTAGE = os.path.join(TOOLS, "doa2u_stage.py")
ASSET = os.path.join(TOOLS, "doa2u_asset.py")
GBC = os.path.join(TOOLS, "game_bytes_check.py")

TEMPLATES = (
    "model-template.tpr",
    "native-8216f2a4.bin",
    "native-822a9fbc.bin",
    "native-822aab6c.bin",
    "native-82c2b2b0.bin",
    "native-82c434b0.bin",
    "native-82c44a30.bin",
    "native-82c47650.bin",
    "native-82c4d000.bin",
)


def rnd(seed, n):
    out = bytearray()
    i = 0
    while len(out) < n:
        out += hashlib.sha256(f"{seed}/{i}".encode("ascii")).digest()
        i += 1
    return bytes(out[:n])


def write(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(data)


def read(path):
    with open(path, "rb") as f:
        return f.read()


def put_tree(top, files):
    os.makedirs(top, exist_ok=True)
    for rel, data in files.items():
        write(os.path.join(top, *rel.split("/")), data)


def tree_files(top):
    got = {}
    if not os.path.isdir(top):
        return got
    for dirpath, _dirs, files in os.walk(top):
        for name in files:
            p = os.path.join(dirpath, name)
            got[os.path.relpath(p, top).replace(os.sep, "/")] = read(p)
    return got


def git_track(folder):
    if not os.path.isdir(os.path.join(folder, ".git")):
        subprocess.run(["git", "init", "-q", folder], capture_output=True, check=True)
    subprocess.run(["git", "-C", folder, "add", "-A"], capture_output=True, check=True)


def run_tool(script, *args):
    p = subprocess.run(
        [sys.executable, "-I", "-B", script, *args],
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    return p.returncode, p.stdout + p.stderr


def make_link(link, target):
    if os.name == "nt":
        subprocess.run(["cmd", "/d", "/c", "mklink", "/J", link, target], capture_output=True)
    else:
        os.symlink(target, link)
    return os.path.isdir(link)


def editor_files():
    f = {
        "DOA4CharacterEditor.exe": rnd("ed_exe", 2000),
        "README.txt": b"Synthetic editor credits\r\n",
        "_internal/python/python.exe": rnd("ed_py", 600),
        "_internal/python/Lib/os.py": b"# os\n",
        "_internal/python/Lib/__pycache__/os.cpython-312.pyc": b"pyc",
        "_internal/data/rig.json": b'{"rig": 1}\n',
        "_internal/audio/LICENSE.txt": b"audio\n",
    }
    for name in TEMPLATES:
        f["_internal/data/" + name] = rnd("tpl_" + name, 64)
    return f


def doa2u_importer_files():
    return {
        "__init__.py": b"# doa2u\n",
        "__main__.py": b"# doa2u main\n",
        "data/version.json": b'{"conversion_version": 2, "library_version": 3}\n',
    }


def doa3_importer_files():
    return {
        "__init__.py": b"# doa3\n",
        "__main__.py": b"# doa3 main\n",
        "cli.py": b"# doa3 cli\n",
        "data/version.json": b'{"conversion_version": 1, "library_version": 1}\n',
        "__pycache__/cli.cpython-314.pyc": b"pyc",
        "data/__pycache__/v.pyc": b"pyc",
    }


def make_game_files(root, names):
    paths = []
    for i, n in enumerate(names):
        p = os.path.join(root, "games", n)
        if not os.path.isfile(p):
            write(p, rnd("gameside", 5000) if i == 0 else b"")
        paths.append(p)
    return paths


def run_gbc(root, tree, game_paths, name="check.json"):
    out = os.path.join(root, name)
    args = ["--tree", tree, "--out", out, "--filter-bits-log2", "20"]
    for g in game_paths:
        args += ["--game", g]
    code, text = run_tool(GBC, *args)
    return code, text, out


class TestDoa3StageAndAsset(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="test_doa3_stage_")

    def tearDown(self):
        shutil.rmtree(self.tmp, ignore_errors=True)

    def _make_stage_sources(self, sub, doa3_extra=None, doa3_track=True):
        ed_dir = os.path.join(sub, "editor")
        imp2_repo = os.path.join(sub, "imp2_repo")
        imp2_dir = os.path.join(imp2_repo, "doa2u_importer")
        imp3_repo = os.path.join(sub, "imp3_repo")
        imp3_dir = os.path.join(imp3_repo, "doa3_importer")
        put_tree(ed_dir, editor_files())
        put_tree(imp2_dir, doa2u_importer_files())
        git_track(imp2_repo)
        d3 = dict(doa3_importer_files())
        if doa3_extra:
            d3.update(doa3_extra)
        put_tree(imp3_dir, d3)
        if doa3_track:
            git_track(imp3_repo)
        return ed_dir, imp2_dir, imp3_dir

    def test_stage_includes_doa3_importer_beside_doa2u_and_skips_pycache_and_untracked(self):
        ed_dir, imp2_dir, imp3_dir = self._make_stage_sources(self.tmp)
        write(os.path.join(self.tmp, "imp3_repo", ".gitignore"), b"*.log\n")
        git_track(os.path.join(self.tmp, "imp3_repo"))
        # Add untracked and ignored files after git_track
        write(os.path.join(imp3_dir, "stray_probe.bin"), b"untracked bytes")
        write(os.path.join(imp3_dir, "data", "debug.log"), b"ignored log")

        out = os.path.join(self.tmp, "staged")
        code, text = run_tool(
            DSTAGE,
            "--editor", ed_dir,
            "--out", out,
            "--importer", imp2_dir,
            "--doa3-importer", imp3_dir,
        )
        self.assertEqual(code, 0, f"stage failed:\n{text}")
        got = tree_files(out)

        # DOA3 importer tracked files are staged beside DOA2U importer
        self.assertIn("importer/doa3_importer/__main__.py", got)
        self.assertEqual(got["importer/doa3_importer/__main__.py"], b"# doa3 main\n")
        self.assertIn("importer/doa3_importer/data/version.json", got)
        self.assertEqual(
            got["importer/doa3_importer/data/version.json"],
            b'{"conversion_version": 1, "library_version": 1}\n',
        )
        self.assertIn("importer/doa2u_importer/__main__.py", got)
        self.assertIn("engine/_internal/python/python.exe", got)

        # __pycache__ omitted (files and directories)
        self.assertFalse(any("__pycache__" in k for k in got), f"found __pycache__: {sorted(got)}")
        pycache_dirs = [d for d, _sub, _f in os.walk(out) if os.path.basename(d) == "__pycache__"]
        self.assertEqual(pycache_dirs, [])

        # Untracked and ignored files omitted and named in output
        self.assertNotIn("importer/doa3_importer/stray_probe.bin", got)
        self.assertNotIn("importer/doa3_importer/data/debug.log", got)
        self.assertIn("left out", text)
        self.assertIn("stray_probe.bin", text)
        self.assertIn("debug.log", text)

    def test_stage_refuses_symlink_template_or_game_data_in_doa3_importer(self):
        # 1. Missing doa3_importer folder
        sub = os.path.join(self.tmp, "missing")
        ed_dir, imp2_dir, _imp3_dir = self._make_stage_sources(sub)
        missing_dir = os.path.join(sub, "does_not_exist")
        out = os.path.join(sub, "staged")
        code, text = run_tool(
            DSTAGE, "--editor", ed_dir, "--out", out, "--importer", imp2_dir, "--doa3-importer", missing_dir
        )
        self.assertEqual(code, 1, text)
        self.assertIn("missing", text.lower())
        self.assertEqual(tree_files(out), {})

        # 2. Untracked (non-git) doa3_importer folder
        sub = os.path.join(self.tmp, "nogit")
        ed_dir, imp2_dir, imp3_dir = self._make_stage_sources(sub, doa3_track=False)
        out = os.path.join(sub, "staged")
        code, text = run_tool(
            DSTAGE, "--editor", ed_dir, "--out", out, "--importer", imp2_dir, "--doa3-importer", imp3_dir
        )
        self.assertEqual(code, 1, text)
        self.assertIn("git", text.lower())
        self.assertEqual(tree_files(out), {})

        # 3. Symlink/junction anywhere under doa3_importer
        sub = os.path.join(self.tmp, "link")
        ed_dir, imp2_dir, imp3_dir = self._make_stage_sources(sub)
        target = os.path.join(sub, "outside_target")
        write(os.path.join(target, "secret.txt"), b"outside")
        link_path = os.path.join(imp3_dir, "linked_sub")
        self.assertTrue(make_link(link_path, target), "could not create junction/symlink")
        try:
            out = os.path.join(sub, "staged")
            code, text = run_tool(
                DSTAGE, "--editor", ed_dir, "--out", out, "--importer", imp2_dir, "--doa3-importer", imp3_dir
            )
            self.assertEqual(code, 1, text)
            self.assertIn("link", text.lower())
            self.assertEqual(tree_files(out), {})
        finally:
            if os.path.islink(link_path):
                os.unlink(link_path)
            elif os.path.isdir(link_path):
                os.rmdir(link_path)

        # 4. Derived template name inside doa3_importer
        for idx, rel in enumerate(("data/model-template.tpr", "NATIVE-82C4D000.BIN")):
            sub = os.path.join(self.tmp, f"tpl_{idx}")
            ed_dir, imp2_dir, imp3_dir = self._make_stage_sources(sub, doa3_extra={rel: b"template"})
            out = os.path.join(sub, "staged")
            code, text = run_tool(
                DSTAGE, "--editor", ed_dir, "--out", out, "--importer", imp2_dir, "--doa3-importer", imp3_dir
            )
            self.assertEqual(code, 1, f"{rel} should be refused:\n{text}")
            self.assertIn("template", text.lower())
            self.assertEqual(tree_files(out), {})

        # 5. Game-data filenames (.afs, .xbe, .xex, .sfd, .dat) inside doa3_importer
        for idx, rel in enumerate(("loadfile.afs", "data/Default.xbe", "data/default.xex", "m.sfd", "x.dat")):
            sub = os.path.join(self.tmp, f"gd_{idx}")
            ed_dir, imp2_dir, imp3_dir = self._make_stage_sources(sub, doa3_extra={rel: b"game data"})
            out = os.path.join(sub, "staged")
            code, text = run_tool(
                DSTAGE, "--editor", ed_dir, "--out", out, "--importer", imp2_dir, "--doa3-importer", imp3_dir
            )
            self.assertEqual(code, 1, f"{rel} should be refused:\n{text}")
            self.assertIn("game data", text.lower())
            self.assertEqual(tree_files(out), {})

    def _make_asset_tree(self, sub, extra=None, drop=()):
        tree = os.path.join(sub, "tree")
        files = {
            "engine/DOA4CharacterEditor.exe": rnd("e", 500),
            "engine/README.txt": b"credits\r\n",
            "engine/_internal/python/python.exe": rnd("p", 300),
            "importer/doa2u_importer/__init__.py": b"#\n",
            "importer/doa2u_importer/data/version.json": b'{"conversion_version": 1, "library_version": 2}\n',
            "importer/doa3_importer/__init__.py": b"# doa3\n",
            "importer/doa3_importer/__main__.py": b"# doa3 main\n",
            "importer/doa3_importer/data/version.json": b'{"conversion_version": 1, "library_version": 1}\n',
        }
        if extra:
            files.update(extra)
        for rel in drop:
            del files[rel]
        put_tree(tree, files)
        return tree, files

    def test_asset_gate_requires_loadfile_afs_and_valid_doa3_version_when_doa3_present(self):
        # 1. Missing loadfile.afs in game-bytes check report -> refused
        sub = os.path.join(self.tmp, "no_loadfile")
        tree, _ = self._make_asset_tree(sub)
        games3 = make_game_files(sub, ("default.xex", "chrtwo.afs", "datadvd.afs"))
        ccode, ctext, rp = run_gbc(sub, tree, games3)
        self.assertEqual(ccode, 0, ctext)
        out = os.path.join(sub, "out")
        code, text = run_tool(ASSET, "--doa2u", tree, "--doa2u-check", rp, "--out", out, "--min-game-bytes", "1")
        self.assertEqual(code, 1, text)
        self.assertIn("loadfile.afs", text)
        self.assertEqual(tree_files(out), {})

        # 2. Missing doa3_importer/__main__.py -> refused
        sub = os.path.join(self.tmp, "no_main")
        tree, _ = self._make_asset_tree(sub, drop=("importer/doa3_importer/__main__.py",))
        games4 = make_game_files(sub, ("default.xex", "chrtwo.afs", "datadvd.afs", "loadfile.afs"))
        ccode, ctext, rp = run_gbc(sub, tree, games4)
        self.assertEqual(ccode, 0, ctext)
        out = os.path.join(sub, "out")
        code, text = run_tool(ASSET, "--doa2u", tree, "--doa2u-check", rp, "--out", out, "--min-game-bytes", "1")
        self.assertEqual(code, 1, text)
        self.assertIn("importer/doa3_importer/__main__.py", text)
        self.assertEqual(tree_files(out), {})

        # 3. Missing or invalid doa3_importer/data/version.json -> refused
        bad_versions = [
            ("missing", None),
            ("zero_lv", b'{"conversion_version": 1, "library_version": 0}'),
            ("zero_cv", b'{"conversion_version": 0, "library_version": 1}'),
            ("bool_lv", b'{"conversion_version": 1, "library_version": true}'),
            ("missing_cv", b'{"library_version": 1}'),
            ("bad_json", b"{not json"),
        ]
        for label, body in bad_versions:
            sub = os.path.join(self.tmp, f"ver_{label}")
            extra = {"importer/doa3_importer/data/version.json": body} if body is not None else None
            drop = ("importer/doa3_importer/data/version.json",) if body is None else ()
            tree, _ = self._make_asset_tree(sub, extra=extra, drop=drop)
            games4 = make_game_files(sub, ("default.xex", "chrtwo.afs", "datadvd.afs", "loadfile.afs"))
            ccode, ctext, rp = run_gbc(sub, tree, games4)
            self.assertEqual(ccode, 0, ctext)
            out = os.path.join(sub, "out")
            code, text = run_tool(ASSET, "--doa2u", tree, "--doa2u-check", rp, "--out", out, "--min-game-bytes", "1")
            self.assertEqual(code, 1, f"{label} should be refused:\n{text}")
            self.assertIn("importer/doa3_importer/data/version.json", text)
            self.assertEqual(tree_files(out), {})

        # 4. *.xbe inside tree -> refused as game data
        sub = os.path.join(self.tmp, "has_xbe")
        tree, _ = self._make_asset_tree(sub, extra={"importer/doa3_importer/Default.xbe": b"xbe stand-in"})
        games4 = make_game_files(sub, ("default.xex", "chrtwo.afs", "datadvd.afs", "loadfile.afs"))
        ccode, ctext, rp = run_gbc(sub, tree, games4)
        self.assertEqual(ccode, 0, ctext)
        out = os.path.join(sub, "out")
        code, text = run_tool(ASSET, "--doa2u", tree, "--doa2u-check", rp, "--out", out, "--min-game-bytes", "1")
        self.assertEqual(code, 1, text)
        self.assertIn("game data", text.lower())
        self.assertIn("Default.xbe", text)
        self.assertEqual(tree_files(out), {})

        # 5. Succeeds with all 4 game files (any case for loadfile.afs), deterministic zip + pin,
        #    and content_id changes when a doa3_importer file changes
        sub = os.path.join(self.tmp, "ok")
        tree, _ = self._make_asset_tree(sub)
        games4 = make_game_files(sub, ("default.xex", "chrtwo.afs", "datadvd.afs", "LOADFILE.AFS"))
        ccode, ctext, rp = run_gbc(sub, tree, games4)
        self.assertEqual(ccode, 0, ctext)

        out1 = os.path.join(sub, "out1")
        out2 = os.path.join(sub, "out2")
        code1, text1 = run_tool(ASSET, "--doa2u", tree, "--doa2u-check", rp, "--out", out1, "--min-game-bytes", "1")
        code2, text2 = run_tool(ASSET, "--doa2u", tree, "--doa2u-check", rp, "--out", out2, "--min-game-bytes", "1")
        self.assertEqual(code1, 0, text1)
        self.assertEqual(code2, 0, text2)
        self.assertEqual(tree_files(out1), tree_files(out2), "asset output must be deterministic")

        pin_path = os.path.join(out1, "doa2u_importer_pin.txt")
        pcode, ptext = run_tool(ASSET, "--check-pin", pin_path)
        self.assertEqual(pcode, 0, ptext)

        pin1 = dict(line.split("=", 1) for line in read(pin_path).decode("ascii").strip().splitlines())
        self.assertEqual(pin1["library_version"], "2")  # still from doa2u_importer/data/version.json
        zip_path = os.path.join(out1, pin1["name"])
        with zipfile.ZipFile(zip_path) as z:
            names = set(z.namelist())
            self.assertIn("doa2u/importer/doa3_importer/__main__.py", names)
            self.assertIn("doa2u/importer/doa3_importer/data/version.json", names)
            marker1 = json.loads(z.read("doa2u/importer.json").decode("utf-8"))
            self.assertEqual(marker1["content_id"], pin1["content_id"])
            self.assertEqual(marker1["library_version"], 2)

        # Modify a doa3_importer file -> content_id changes
        write(os.path.join(tree, "importer", "doa3_importer", "__main__.py"), b"# doa3 main v2\n")
        ccode3, ctext3, rp3 = run_gbc(sub, tree, games4, name="check2.json")
        self.assertEqual(ccode3, 0, ctext3)
        out3 = os.path.join(sub, "out3")
        code3, text3 = run_tool(ASSET, "--doa2u", tree, "--doa2u-check", rp3, "--out", out3, "--min-game-bytes", "1")
        self.assertEqual(code3, 0, text3)
        pin3 = dict(
            line.split("=", 1)
            for line in read(os.path.join(out3, "doa2u_importer_pin.txt")).decode("ascii").strip().splitlines()
        )
        self.assertNotEqual(pin3["content_id"], pin1["content_id"])

    def test_lean_staging_and_linux_platform_asset(self):
        ed_dir, imp2_dir, imp3_dir = self._make_stage_sources(self.tmp)
        write(os.path.join(ed_dir, "_internal", "native", "doa4_costume_probe.exe"), rnd("probe", 500))
        write(os.path.join(ed_dir, "_internal", "python", "Lib", "site-packages", "unicorn", "lib", "unicorn.lib"),
              rnd("ulib", 500))

        # Windows lean stage strips DOA4CharacterEditor.exe, _internal/native/, and unicorn.lib.
        win_out = os.path.join(self.tmp, "staged_win")
        code, text = run_tool(
            DSTAGE, "--editor", ed_dir, "--out", win_out,
            "--importer", imp2_dir, "--doa3-importer", imp3_dir,
        )
        self.assertEqual(code, 0, text)
        win_got = tree_files(win_out)
        self.assertNotIn("engine/DOA4CharacterEditor.exe", win_got)
        self.assertFalse(any(r.startswith("engine/_internal/native/") for r in win_got))
        self.assertFalse(any(r.lower().endswith("unicorn.lib") for r in win_got))
        self.assertIn("engine/_internal/python/python.exe", win_got)

        # Linux stage with --platform linux --linux-python produces bin/python3 and valid Linux asset + pin.
        lin_py = os.path.join(self.tmp, "linux_python")
        write(os.path.join(lin_py, "bin", "python3"), rnd("elfpy", 300))
        write(os.path.join(lin_py, "lib", "libpython3.12.so.1.0"), rnd("elfso", 300))
        lin_out = os.path.join(self.tmp, "staged_linux")
        lcode, ltext = run_tool(
            DSTAGE, "--editor", ed_dir, "--out", lin_out,
            "--importer", imp2_dir, "--doa3-importer", imp3_dir,
            "--platform", "linux", "--linux-python", lin_py,
        )
        self.assertEqual(lcode, 0, ltext)
        lin_got = tree_files(lin_out)
        self.assertIn("engine/_internal/python/bin/python3", lin_got)
        self.assertNotIn("engine/_internal/python/python.exe", lin_got)

        games4 = make_game_files(self.tmp, ("default.xex", "chrtwo.afs", "datadvd.afs", "loadfile.afs"))
        ccode, ctext, rp = run_gbc(self.tmp, lin_out, games4, name="linux_check.json")
        self.assertEqual(ccode, 0, ctext)
        asset_out = os.path.join(self.tmp, "linux_asset")
        acode, atext = run_tool(
            ASSET, "--doa2u", lin_out, "--doa2u-check", rp,
            "--out", asset_out, "--platform", "linux", "--min-game-bytes", "1",
        )
        self.assertEqual(acode, 0, atext)
        pin_path = os.path.join(asset_out, "doa2u_importer_pin_linux.txt")
        self.assertTrue(os.path.isfile(pin_path))
        pcode, ptext = run_tool(ASSET, "--check-pin", pin_path)
        self.assertEqual(pcode, 0, ptext)
        pin = dict(line.split("=", 1) for line in read(pin_path).decode("ascii").strip().splitlines())
        self.assertTrue(pin["name"].startswith("DOA2U-importer-linux-"))
        with zipfile.ZipFile(os.path.join(asset_out, pin["name"])) as z:
            py_info = z.getinfo("doa2u/engine/_internal/python/bin/python3")
            self.assertNotEqual((py_info.external_attr >> 16) & 0o111, 0)


if __name__ == "__main__":
    unittest.main()
