// Host test for src/rollback/rb_sfx.h / rb_sfx.cpp (M3.2 one-shot SFX journal & handle-accurate reconciler).
// Built and run by tests/host/run_rb_sfx_test.bat (clang-cl, no CMake, no SDK).
#include "../../src/rollback/rb_sfx.h"

#include <cstdio>
#include <optional>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;

#define CHECK(cond)                                                               \
  do {                                                                            \
    ++g_checks;                                                                   \
    if (!(cond)) {                                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                 \
      ++g_failures;                                                               \
    }                                                                             \
  } while (0)

namespace {

using doa4::rb::sfx::SfxJournal;
using doa4::rb::sfx::SfxStats;

// Helper mirroring REX_HOOK_RAW(sub_82543A40): try dedup, else simulate play returning next_handle.
int32_t Play(SfxJournal& j, uint32_t frame, uint32_t sound_id, int32_t play_handle, bool* played_out = nullptr) {
  if (const std::optional<int32_t> h = j.TryDedup(frame, sound_id)) {
    if (played_out) *played_out = false;
    return *h;
  }
  if (played_out) *played_out = true;
  j.RecordPlayed(frame, sound_id, play_handle);
  return play_handle;
}

void TestLiveAndExactDedup() {
  SfxJournal j;
  bool played = false;
  CHECK(Play(j, 10, 0x101, 41, &played) == 41 && played);
  CHECK(Play(j, 11, 0x202, 42, &played) == 42 && played);
  CHECK(Play(j, 12, 0x303, 43, &played) == 43 && played);
  // Failed play (-1) is not recorded
  CHECK(Play(j, 12, 0x404, -1, &played) == -1 && played);
  CHECK(j.LiveCount() == 3);
  CHECK(j.Stats() == (SfxStats{3, 0, 0, 0}));

  // Roll back to frame 11: frames 11 and 12 re-sim with exact same sounds -> deduped, original handles restored!
  j.BeginResim(11);
  CHECK(j.LiveCount() == 1);  // frame 10 preserved
  CHECK(Play(j, 11, 0x202, 99, &played) == 42 && !played);
  CHECK(Play(j, 12, 0x303, 99, &played) == 43 && !played);
  const std::vector<int32_t> cancel = j.EndResim();
  CHECK(cancel.empty());
  CHECK(j.LiveCount() == 3);
  CHECK(j.Stats() == (SfxStats{3, 2, 0, 0}));

  // Subsequent live frame plays normally
  CHECK(Play(j, 13, 0x505, 44, &played) == 44 && played);
  CHECK(j.Stats() == (SfxStats{4, 2, 0, 0}));
}

void TestPhantomCancelAndNewResimSound() {
  SfxJournal j;
  bool played = false;
  CHECK(Play(j, 20, 0x101, 10, &played) == 10 && played);  // predicted hit (voice 10)
  CHECK(Play(j, 21, 0x102, 11, &played) == 11 && played);  // predicted grunt (voice 11)

  // Roll back to 20: corrected timeline plays block (0x201 -> voice 12) instead of hit/grunt
  j.BeginResim(20);
  CHECK(Play(j, 20, 0x201, 12, &played) == 12 && played);
  const std::vector<int32_t> cancel = j.EndResim();
  CHECK(cancel == (std::vector<int32_t>{10, 11}));
  CHECK(j.LiveCount() == 1);
  CHECK(j.Stats() == (SfxStats{2, 0, 1, 2}));
}

void TestSharedSoundIdHandleSafety() {
  // Old timeline played 0x101 on frame 29 (handle 20) and twice on frame 30 (handles 21, 22).
  // Corrected timeline rolls back to 30 and plays 0x101 once -> dedups handle 21, cancels ONLY handle 22,
  // leaving both frame 29's handle 20 and frame 30's handle 21 untouched!
  SfxJournal j;
  bool played = false;
  CHECK(Play(j, 29, 0x101, 20, &played) == 20 && played);
  CHECK(Play(j, 30, 0x101, 21, &played) == 21 && played);
  CHECK(Play(j, 30, 0x101, 22, &played) == 22 && played);

  j.BeginResim(30);
  CHECK(Play(j, 30, 0x101, 99, &played) == 21 && !played);
  const std::vector<int32_t> cancel = j.EndResim();
  CHECK(cancel == (std::vector<int32_t>{22}));
  CHECK(j.LiveCount() == 2);  // frame 29 (20) and frame 30 (21)
  CHECK(j.Stats() == (SfxStats{3, 1, 0, 1}));

  // If frame 30 instead drops ALL 0x101 plays, only frame 30's handle 21 is cancelled; frame 29's handle 20 stays live!
  j.BeginResim(30);
  const std::vector<int32_t> cancel2 = j.EndResim();
  CHECK(cancel2 == (std::vector<int32_t>{21}));
  CHECK(j.LiveCount() == 1);
  CHECK(j.Stats() == (SfxStats{3, 1, 0, 2}));
}

void TestNestedBeginResim() {
  SfxJournal j;
  bool played = false;
  CHECK(Play(j, 40, 0xA, 1, &played) == 1 && played);
  CHECK(Play(j, 41, 0xB, 2, &played) == 2 && played);
  CHECK(Play(j, 42, 0xC, 3, &played) == 3 && played);

  // First rollback to 41: moves 0xB (2), 0xC (3) to prev_entries_
  j.BeginResim(41);
  CHECK(Play(j, 41, 0xD, 4, &played) == 4 && played);  // new sound on 41

  // Nested rollback to 40 before EndResim: merges 0xA (1) and 0xD (4) into prev_entries_
  j.BeginResim(40);
  CHECK(Play(j, 40, 0xA, 99, &played) == 1 && !played);  // 0xA deduped -> handle 1
  CHECK(Play(j, 42, 0xC, 99, &played) == 3 && !played);  // 0xC deduped -> handle 3
  const std::vector<int32_t> cancel = j.EndResim();
  // Remaining phantoms: 0xB (handle 2) and 0xD (handle 4)
  CHECK(cancel == (std::vector<int32_t>{2, 4}));
  CHECK(j.Stats() == (SfxStats{3, 2, 1, 2}));
}

void TestPruneClearAndCap() {
  SfxJournal j;
  bool played = false;
  CHECK(Play(j, 5, 1, 10, &played) == 10 && played);
  CHECK(Play(j, 6, 2, 11, &played) == 11 && played);
  CHECK(Play(j, 7, 3, 12, &played) == 12 && played);
  j.PruneConfirmed(-1);
  CHECK(j.LiveCount() == 3);
  j.PruneConfirmed(6);
  CHECK(j.LiveCount() == 1);  // only frame 7 remains
  j.PruneConfirmed(7);
  CHECK(j.LiveCount() == 0);

  // ClearEntries drops entries & exits re-sim while preserving stats
  CHECK(Play(j, 8, 4, 13, &played) == 13 && played);
  j.BeginResim(8);
  j.ClearEntries();
  CHECK(j.LiveCount() == 0);
  CHECK(j.EndResim().empty());
  CHECK(j.Stats() == (SfxStats{4, 0, 0, 0}));

  // Cap at kMaxEntries (256)
  j.Reset();
  for (uint32_t i = 0; i < 300; ++i) {
    CHECK(Play(j, i, 0x1000 + i, int32_t(100 + i), &played) == int32_t(100 + i) && played);
  }
  CHECK(j.LiveCount() == SfxJournal::kMaxEntries);
  CHECK(j.Stats().played_live == 300);

  // Reset clears everything including stats
  j.Reset();
  CHECK(j.LiveCount() == 0);
  CHECK(j.Stats() == SfxStats{});
  CHECK(j.EndResim().empty());
}

}  // namespace

int main() {
  TestLiveAndExactDedup();
  TestPhantomCancelAndNewResimSound();
  TestSharedSoundIdHandleSafety();
  TestNestedBeginResim();
  TestPruneClearAndCap();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
