"""Exercise first-launch quarantine handling using disposable signed fixtures."""

import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest


LAUNCHER = Path(__file__).resolve().parents[2] / "Play DOA4 macOS.command"


@unittest.skipUnless(sys.platform == "darwin", "macOS quarantine attributes")
class LauncherQuarantineTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix="doa4-launcher-test-")
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve()
        self.launcher = self.root / LAUNCHER.name
        shutil.copyfile(LAUNCHER, self.launcher)
        self.default = self.root / "out/build/mac-arm64-metal"
        self.override = self.root / "alternate build"
        # Verify fixture integrity without relying on the host's Apple trust chain.
        fixture = self.root / "fixture"
        shutil.copyfile("/usr/bin/true", fixture)
        subprocess.run(
            ["/usr/bin/codesign", "--force", "--sign", "-", str(fixture)],
            check=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )
        for runtime in (self.default, self.override):
            runtime.mkdir(parents=True)
            for name in ("dead_or_alive_4", "libfixture.dylib"):
                path = runtime / name
                shutil.copyfile(fixture, path)
                self.quarantine(path)
            (runtime / "save.dat").touch()
            self.quarantine(runtime / "save.dat")
        self.runner = self.root / "tools/run_macos.sh"
        self.runner.parent.mkdir()
        self.runner.write_text('#!/bin/bash\nprintf "launched: %s\\n" "$*"\n')
        self.runner.chmod(0o755)
        self.quarantine(self.runner)

    @staticmethod
    def quarantine(path):
        subprocess.run(
            ["/usr/bin/xattr", "-w", "com.apple.quarantine", "0083;00000000;test;", str(path)],
            check=True,
        )

    @staticmethod
    def quarantined(path):
        return subprocess.run(
            ["/usr/bin/xattr", "-p", "com.apple.quarantine", str(path)],
            capture_output=True,
        ).returncode == 0

    def run_launcher(self, override=None, answer="yes"):
        env = os.environ.copy()
        env.pop("DOA4_MAC_BUILD_DIR", None)
        if override is not None:
            env["DOA4_MAC_BUILD_DIR"] = str(override)
        return subprocess.run(
            ["/bin/bash", str(self.launcher), "--offline"],
            cwd=self.root,
            env=env,
            input=answer + "\n",
            capture_output=True,
            text=True,
            timeout=15,
        )

    def assert_runtime(self, approved, untouched):
        self.assertFalse(self.quarantined(self.runner))
        for name in ("dead_or_alive_4", "libfixture.dylib"):
            self.assertFalse(self.quarantined(approved / name))
            self.assertTrue(self.quarantined(untouched / name))
        self.assertTrue(self.quarantined(approved / "save.dat"))
        self.assertTrue(self.quarantined(untouched / "save.dat"))

    def test_default_runtime(self):
        result = self.run_launcher()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("launched: --offline", result.stdout)
        self.assert_runtime(self.default, self.override)

    def test_absolute_override(self):
        result = self.run_launcher(self.override)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assert_runtime(self.override, self.default)

    def test_relative_override_and_cancel(self):
        result = self.run_launcher("alternate build", "no")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertNotIn("launched:", result.stdout)
        self.assertTrue(self.quarantined(self.runner))
        self.assertTrue(self.quarantined(self.override / "libfixture.dylib"))
        result = self.run_launcher("alternate build")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("launched: --offline", result.stdout)
        self.assert_runtime(self.override, self.default)
        result = self.run_launcher("alternate build", "no")
        self.assertIn("launched: --offline", result.stdout)  # no second prompt

    def test_linked_override_is_not_approved(self):
        link = self.root / "linked build"
        link.symlink_to(self.override, target_is_directory=True)
        result = self.run_launcher(link)
        self.assertNotEqual(result.returncode, 0)
        self.assertTrue(self.quarantined(self.runner))
        self.assertTrue(self.quarantined(self.override / "libfixture.dylib"))


if __name__ == "__main__":
    unittest.main()
