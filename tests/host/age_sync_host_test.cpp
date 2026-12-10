// Host test for src/doa4_age_sync.h / src/doa4_age_sync.cpp (two-way ESC <-> in-game Age sync).
#include "../../src/doa4_age_sync.h"

#include <cstdint>
#include <cstdio>
#include <unordered_map>

namespace as = doa4::age_sync;

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(expr)                                                               \
  do {                                                                            \
    ++g_checks;                                                                   \
    if (!(expr)) {                                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr);                 \
      ++g_failures;                                                               \
    }                                                                             \
  } while (0)

struct FakeGuest {
  std::unordered_map<uint32_t, uint8_t> bytes;

  void WriteBe32(uint32_t addr, uint32_t val) {
    bytes[addr + 0] = static_cast<uint8_t>(val >> 24);
    bytes[addr + 1] = static_cast<uint8_t>(val >> 16);
    bytes[addr + 2] = static_cast<uint8_t>(val >> 8);
    bytes[addr + 3] = static_cast<uint8_t>(val);
  }

  void WriteU8(uint32_t addr, uint8_t val) { bytes[addr] = val; }

  uint8_t ReadU8(uint32_t addr) const {
    const auto it = bytes.find(addr);
    return it == bytes.end() ? uint8_t(0) : it->second;
  }

  doa4::GuestBytes View() {
    return doa4::GuestBytes{[this](uint32_t a) { return ReadU8(a); },
                            [this](uint32_t a, uint8_t v) { WriteU8(a, v); }};
  }
};

constexpr uint32_t kProfileA = 0x831A90E0u;
constexpr uint32_t kProfileB = 0x831B99E0u;

void TestClampGameAge() {
  CHECK(as::ClampGameAge(-5) == 13);
  CHECK(as::ClampGameAge(0) == 13);
  for (int a = 1; a <= 12; ++a) CHECK(as::ClampGameAge(a) == 13);
  CHECK(as::ClampGameAge(13) == 13);
  CHECK(as::ClampGameAge(18) == 18);
  CHECK(as::ClampGameAge(99) == 99);
  CHECK(as::ClampGameAge(150) == 99);
}

void TestInvalidProfilePointer() {
  FakeGuest mem;
  doa4::GuestBytes g = mem.View();
  as::SyncState st;

  mem.WriteBe32(as::kProfilePtrAddr, 0u);
  CHECK(!as::ProfileAgeAddress(g).has_value());
  CHECK(!as::ReadGameAge(g).has_value());
  CHECK(!as::WriteGameAge(g, 25));
  CHECK(st.ApplyFrame(g, false, true, 25).load == as::LoadOutcome::kNone);

  mem.WriteBe32(as::kProfilePtrAddr, 0x0FFFFFFFu);
  CHECK(!as::ProfileAgeAddress(g).has_value());
  CHECK(!as::WriteGameAge(g, 25));

  mem.WriteBe32(as::kProfilePtrAddr, 0xC0000000u);
  CHECK(!as::ProfileAgeAddress(g).has_value());
  CHECK(!as::WriteGameAge(g, 25));
}

void TestProfileLoadEscOnPushesToGame() {
  FakeGuest mem;
  mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
  doa4::GuestBytes g = mem.View();

  as::SyncState st;
  const as::FrameStep step = st.ApplyFrame(g, false, true, 42);
  CHECK(step.load == as::LoadOutcome::kPushedEscToGame);
  CHECK(step.wrote_game_age == uint8_t(42));
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 42);
  CHECK(!st.TakePendingSave().has_value());
  // Opening Options without changing Age does not fire a spurious save.
  CHECK(!st.NoteOptionsAge(g, false).has_value());
  CHECK(!st.TakePendingSave().has_value());
}

void TestProfileLoadEscLowClampsWithoutLoop() {
  FakeGuest mem;
  mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
  doa4::GuestBytes g = mem.View();

  as::SyncState st;
  const as::FrameStep step = st.ApplyFrame(g, false, true, 5);
  CHECK(step.load == as::LoadOutcome::kPushedEscToGame);
  CHECK(step.wrote_game_age == uint8_t(13));
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 13);
  // Clamped 13 matches baseline: must NOT overwrite ESC's 5 with 13.
  CHECK(!st.NoteOptionsAge(g, false).has_value());
  CHECK(!st.TakePendingSave().has_value());
}

void TestProfileLoadAdoptsCustomizedSave() {
  FakeGuest mem;
  mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 65);
  doa4::GuestBytes g = mem.View();

  as::SyncState st;
  const as::FrameStep step = st.ApplyFrame(g, false, false, 0);
  CHECK(step.load == as::LoadOutcome::kAdoptedGameToEsc);
  CHECK(step.adopted_age == uint8_t(65));
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 65);
  CHECK(st.TakePendingSave() == uint8_t(65));
  CHECK(!st.TakePendingSave().has_value());
  CHECK(!st.NoteOptionsAge(g, false).has_value());
}

void TestProfileLoadDefaultAligns18() {
  // Never saved in ESC + retail default 17 in save -> aligns to 18 in memory.
  {
    FakeGuest mem;
    mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
    mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
    doa4::GuestBytes g = mem.View();
    as::SyncState st;
    const as::FrameStep step = st.ApplyFrame(g, false, false, 0);
    CHECK(step.load == as::LoadOutcome::kAlignedDefaultToGame);
    CHECK(step.wrote_game_age == uint8_t(18));
    CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 18);
    CHECK(!st.TakePendingSave().has_value());
  }
  // Explicitly turned off in ESC (raw=40, on=false) -> aligns to 18.
  {
    FakeGuest mem;
    mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
    mem.WriteU8(kProfileA + as::kProfileAgeOffset, 40);
    doa4::GuestBytes g = mem.View();
    as::SyncState st;
    const as::FrameStep step = st.ApplyFrame(g, false, false, 40);
    CHECK(step.load == as::LoadOutcome::kAlignedDefaultToGame);
    CHECK(step.wrote_game_age == uint8_t(18));
    CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 18);
    CHECK(!st.TakePendingSave().has_value());
  }
}

void TestLiveEscRequestWritesAndUpdatesBaseline() {
  FakeGuest mem;
  mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
  doa4::GuestBytes g = mem.View();

  as::SyncState st;
  st.ApplyFrame(g, false, false, 0);
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 18);

  st.RequestLiveAge(75);
  const as::FrameStep s1 = st.ApplyFrame(g, false, true, 75);
  CHECK(s1.load == as::LoadOutcome::kNone);
  CHECK(s1.wrote_game_age == uint8_t(75));
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 75);
  CHECK(!st.NoteOptionsAge(g, false).has_value());

  st.RequestLiveAge(3);
  const as::FrameStep s2 = st.ApplyFrame(g, false, true, 3);
  CHECK(s2.wrote_game_age == uint8_t(13));
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 13);
  CHECK(!st.NoteOptionsAge(g, false).has_value());
}

void TestOptionsEditQueuesSave() {
  FakeGuest mem;
  mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
  doa4::GuestBytes g = mem.View();

  as::SyncState st;
  st.ApplyFrame(g, false, false, 0);
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 18);

  // Player edits in-game Options Age to 88.
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 88);
  CHECK(st.NoteOptionsAge(g, false) == uint8_t(88));
  CHECK(st.TakePendingSave() == uint8_t(88));
  CHECK(!st.TakePendingSave().has_value());
  // Unchanged follow-up frame does not re-queue.
  CHECK(!st.NoteOptionsAge(g, false).has_value());

  // Player presses Reset Defaults in Options -> 17.
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
  CHECK(st.NoteOptionsAge(g, false) == uint8_t(17));
  CHECK(st.TakePendingSave() == uint8_t(17));
}

void TestSessionActiveIsolation() {
  FakeGuest mem;
  mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
  doa4::GuestBytes g = mem.View();

  as::SyncState st;
  st.RequestLiveAge(90);
  const as::FrameStep step = st.ApplyFrame(g, true, true, 90);
  CHECK(step.load == as::LoadOutcome::kNone);
  CHECK(!step.wrote_game_age.has_value());
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 17);

  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 55);
  CHECK(!st.NoteOptionsAge(g, true).has_value());
  CHECK(!st.TakePendingSave().has_value());
}

void TestProfilePointerChangeRetriggersLoad() {
  FakeGuest mem;
  mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
  mem.WriteU8(kProfileB + as::kProfileAgeOffset, 17);
  doa4::GuestBytes g = mem.View();

  as::SyncState st;
  CHECK(st.ApplyFrame(g, false, true, 33).load == as::LoadOutcome::kPushedEscToGame);
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 33);

  // Sign out -> 0.
  mem.WriteBe32(as::kProfilePtrAddr, 0u);
  CHECK(st.ApplyFrame(g, false, true, 33).load == as::LoadOutcome::kNone);

  // Profile B loads -> pushes ESC 33 to Profile B.
  mem.WriteBe32(as::kProfilePtrAddr, kProfileB);
  const as::FrameStep step = st.ApplyFrame(g, false, true, 33);
  CHECK(step.load == as::LoadOutcome::kPushedEscToGame);
  CHECK(mem.ReadU8(kProfileB + as::kProfileAgeOffset) == 33);
}

void TestLiveEscRequestClearsStalePendingSave() {
  FakeGuest mem;
  mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
  doa4::GuestBytes g = mem.View();

  as::SyncState st;
  st.ApplyFrame(g, false, false, 0);

  // Player edits in-game Options Age to 50 -> queues pending_save_ = 50.
  mem.WriteU8(kProfileA + as::kProfileAgeOffset, 50);
  CHECK(st.NoteOptionsAge(g, false) == uint8_t(50));

  // Before UiTick drains pending_save_, player drags ESC Age slider to 72 -> must supersede stale 50.
  st.RequestLiveAge(72);
  CHECK(!st.TakePendingSave().has_value());
  const as::FrameStep step = st.ApplyFrame(g, false, true, 72);
  CHECK(step.wrote_game_age == uint8_t(72));
  CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 72);
}

void TestSameAddressSaveLoadOverwriteRealigns() {
  // Case A: ESC has Age=60; ups.dat later overwrites the SAME profile buffer with 17 -> re-pushes 60.
  {
    FakeGuest mem;
    mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
    mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
    doa4::GuestBytes g = mem.View();
    as::SyncState st;
    CHECK(st.ApplyFrame(g, false, true, 60).load == as::LoadOutcome::kPushedEscToGame);
    CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 60);

    // Simulate ups.dat loading into the same profile slot address with 17.
    mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
    const as::FrameStep reload = st.ApplyFrame(g, false, true, 60);
    CHECK(reload.load == as::LoadOutcome::kPushedEscToGame);
    CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 60);
  }
  // Case B: ESC never saved (on=false, raw=0); boot aligned default 17 -> 18, then ups.dat loads customized 65 -> adopts 65.
  {
    FakeGuest mem;
    mem.WriteBe32(as::kProfilePtrAddr, kProfileA);
    mem.WriteU8(kProfileA + as::kProfileAgeOffset, 17);
    doa4::GuestBytes g = mem.View();
    as::SyncState st;
    CHECK(st.ApplyFrame(g, false, false, 0).load == as::LoadOutcome::kAlignedDefaultToGame);
    CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 18);

    // Simulate ups.dat loading into the same slot with player's saved Age=65.
    mem.WriteU8(kProfileA + as::kProfileAgeOffset, 65);
    const as::FrameStep reload = st.ApplyFrame(g, false, false, 0);
    CHECK(reload.load == as::LoadOutcome::kAdoptedGameToEsc);
    CHECK(reload.adopted_age == uint8_t(65));
    CHECK(st.TakePendingSave() == uint8_t(65));
    CHECK(mem.ReadU8(kProfileA + as::kProfileAgeOffset) == 65);
  }
}

}  // namespace

int main() {
  TestClampGameAge();
  TestInvalidProfilePointer();
  TestProfileLoadEscOnPushesToGame();
  TestProfileLoadEscLowClampsWithoutLoop();
  TestProfileLoadAdoptsCustomizedSave();
  TestProfileLoadDefaultAligns18();
  TestLiveEscRequestWritesAndUpdatesBaseline();
  TestOptionsEditQueuesSave();
  TestSessionActiveIsolation();
  TestProfilePointerChangeRetriggersLoad();
  TestSameAddressSaveLoadOverwriteRealigns();
  TestLiveEscRequestClearsStalePendingSave();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
