"""Drift and zero-mutation safety test for Story-mode stage variant CopyOf_ functions.

Verifies:
1. Every CopyOf_ function in src/doa4_stage_tiers_copies.cpp matches its generated body in
   generated/default/dead_or_alive_4_recomp.<n>.cpp line-for-line except for the exact lines
   ending with `  // story-stage` (which replace DAT_83035CC0 / DAT_82FCCC43 / DAT_830ACFCD
   loads with local `spoof.*` register reads).
2. src/doa4_stage_tiers_hooks.cpp never writes to DAT_83035CC0, DAT_82FCCC43, or DAT_830ACFCD
   in shared guest RAM (preventing worker-thread races with fight_FighterTask / Sparring AI).

Run: python tests/tools/test_stage_tiers_copies.py
"""
import glob
import os
import re
import sys
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.dont_write_bytecode = True  # the release suite allows no tools/__pycache__
sys.path.insert(0, os.path.join(ROOT, "tools"))
from generated_bodies import fold_register_locals  # noqa: E402

SRC = os.path.join(ROOT, "src")
GENERATED = os.path.join(ROOT, "generated", "default")
COPIES = os.path.join(SRC, "doa4_stage_tiers_copies.cpp")
HOOKS = os.path.join(SRC, "doa4_stage_tiers_hooks.cpp")
MARKER = "  // story-stage"

EXPECTED_FUNCTIONS = {
    "sub_826D4530": 2,
    "sub_825F9400": 3,
    "sub_825F9518": 3,
    "sub_82606F18": 1,
    "sub_825F4410": 1,
    "sub_825FDBA8": 3,
    "sub_825FF0A8": 3,
    "sub_825FFB30": 1,
    "sub_82600288": 2,
    "sub_82604538": 3,
    "sub_826051C0": 2,
    "sub_826056A8": 2,
    "sub_82606440": 2,
}


def load_generated_bodies(names):
    bodies = {}
    for p in sorted(glob.glob(os.path.join(GENERATED, "dead_or_alive_4_recomp.*.cpp"))):
        with open(p, "r", errors="ignore") as f:
            txt = f.read()
        for m in re.finditer(r"DEFINE_REX_FUNC\((sub_[0-9A-Fa-f]+)\)\s*\{", txt):
            fn = m.group(1)
            if fn in names:
                start = m.start()
                nxt = txt.find("\nDEFINE_REX_FUNC(", start + 10)
                bodies[fn] = fold_register_locals((txt[start:nxt] if nxt != -1 else txt[start:]).rstrip().splitlines())
    return bodies


def load_copied_bodies():
    with open(COPIES, "r", encoding="utf-8") as f:
        txt = f.read()
    bodies = {}
    matches = list(
        re.finditer(
            r"^void CopyOf_(sub_[0-9A-Fa-f]+)\(PPCContext& __restrict ctx, uint8_t\* base, "
            r"const doa4::stage_tiers::StorySpoofParams& spoof\) \{",
            txt,
            re.MULTILINE,
        )
    )
    for idx, m in enumerate(matches):
        fn = m.group(1)
        start = m.start()
        end = matches[idx + 1].start() if idx + 1 < len(matches) else txt.rfind("}  // namespace")
        bodies[fn] = txt[start:end].rstrip().splitlines()
    return bodies


class StageTiersCopiesTest(unittest.TestCase):
    def test_copies_match_generated_except_marked_spoof_loads(self):
        copied = load_copied_bodies()
        self.assertEqual(set(copied.keys()), set(EXPECTED_FUNCTIONS.keys()))
        gen = load_generated_bodies(set(EXPECTED_FUNCTIONS.keys()))
        self.assertEqual(set(gen.keys()), set(EXPECTED_FUNCTIONS.keys()))

        for fn, expected_count in EXPECTED_FUNCTIONS.items():
            c_lines = copied[fn]
            g_lines = gen[fn]
            self.assertEqual(len(c_lines), len(g_lines), f"{fn}: line count drifted")
            diff_count = 0
            for i in range(1, len(g_lines)):
                if c_lines[i] != g_lines[i]:
                    diff_count += 1
                    self.assertTrue(
                        c_lines[i].endswith(MARKER),
                        f"{fn} L{i}: unmarked diff: {c_lines[i]!r} vs {g_lines[i]!r}",
                    )
                    self.assertIn("REX_LOAD_U8(", g_lines[i], f"{fn} L{i}: replaced non-load line")
                    self.assertRegex(
                        c_lines[i],
                        r"^\tctx\.r\d+\.u64 = spoof\.(mode|bout|ch);  // story-stage$",
                        f"{fn} L{i}: unexpected replacement shape: {c_lines[i]!r}",
                    )
            self.assertEqual(diff_count, expected_count, f"{fn}: wrong diff count")

    def test_hooks_never_mutate_game_mode_globals(self):
        with open(HOOKS, "r", encoding="utf-8") as f:
            txt = f.read()
        self.assertNotIn("ScopedStorySpoof", txt)
        self.assertNotRegex(txt, r"base\s*\[\s*kGameModeAddr\s*\]\s*=(?!=)")
        self.assertNotIn("0x82FCCC43", txt)
        self.assertNotIn("0x830ACFCD", txt)
        for fn in EXPECTED_FUNCTIONS:
            if fn == "sub_825FFB30":  # its hook is written out: the danger zone needs to know when a pass is done
                hook = txt[txt.index(f"REX_HOOK_RAW({fn}) {{"):]
                hook = hook[:hook.index("\n}\n")]
                self.assertIn("if (const auto spoof = ActiveStorySpoof(base, st::kStageHeliportNormal)) {", hook)
                self.assertIn(f"doa4::stage_tiers_copy::CopyOf_{fn}(ctx, base, *spoof);", hook)
                self.assertIn(f"__imp__{fn}(ctx, base);", hook)
                continue
            self.assertIn(f"DOA4_STORY_COPY_HOOK({fn},", txt)


if __name__ == "__main__":
    unittest.main()
