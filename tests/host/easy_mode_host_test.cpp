// Host unit tests for doa4_easy_mode.cpp.

#include "../../src/doa4_easy_mode.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <string>
#include <unordered_map>

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                                                      \
  do {                                                                                   \
    ++g_checks;                                                                          \
    if (!(cond)) {                                                                       \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);               \
      ++g_failures;                                                                      \
    }                                                                                    \
  } while (0)

struct FakeGuest {
  std::unordered_map<uint32_t, uint8_t> mem;

  doa4::GuestBytes Bytes() {
    doa4::GuestBytes g;
    g.read = [this](uint32_t addr) -> uint8_t {
      auto it = mem.find(addr);
      return it == mem.end() ? 0 : it->second;
    };
    g.write = [this](uint32_t addr, uint8_t val) { mem[addr] = val; };
    return g;
  }

  void SeedBe32(uint32_t addr, uint32_t v) {
    mem[addr + 0] = uint8_t((v >> 24) & 0xFF);
    mem[addr + 1] = uint8_t((v >> 16) & 0xFF);
    mem[addr + 2] = uint8_t((v >> 8) & 0xFF);
    mem[addr + 3] = uint8_t(v & 0xFF);
  }

  uint32_t ReadBe32(uint32_t addr) const {
    auto r = [&](uint32_t a) {
      auto it = mem.find(a);
      return it == mem.end() ? uint8_t(0) : it->second;
    };
    return (uint32_t(r(addr)) << 24) | (uint32_t(r(addr + 1)) << 16) |
           (uint32_t(r(addr + 2)) << 8) | uint32_t(r(addr + 3));
  }
};

void SeedRetailDifficultyTables(FakeGuest& fg) {
  using namespace doa4::easy_mode;

  // Menu enable table: Easy disabled (0), Normal/Hard/Very Hard enabled (1).
  fg.mem[kDiffMenuEnableAddr + 0] = 0;
  fg.mem[kDiffMenuEnableAddr + 1] = 1;
  fg.mem[kDiffMenuEnableAddr + 2] = 1;
  fg.mem[kDiffMenuEnableAddr + 3] = 1;

  // AI behavior table pointers: retail Easy aliases Normal (0x82E40AD0).
  fg.SeedBe32(kAiTablePtrsAddr + 0, kOrigNormalAiTableAddr);
  fg.SeedBe32(kAiTablePtrsAddr + 4, kOrigNormalAiTableAddr);
  fg.SeedBe32(kAiTablePtrsAddr + 8, 0x82E40C20u);
  fg.SeedBe32(kAiTablePtrsAddr + 12, 0x82E40D70u);

  // Story / Time Attack level rows (4 x 11 bytes).
  const uint8_t story_retail[4][11] = {
      {0, 0, 0, 0, 1, 1, 4, 4, 4, 4, 4},
      {1, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7},
      {7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7},
      {7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7},
  };
  for (uint32_t d = 0; d < 4; ++d) {
    for (uint32_t i = 0; i < 11; ++i) {
      fg.mem[kStoryTimeAttackLevelsAddr + d * 11 + i] = story_retail[d][i];
    }
  }

  // Survival level rows (4 x 100 bytes).
  for (uint32_t d = 0; d < 4; ++d) {
    for (uint32_t i = 0; i < 100; ++i) {
      fg.mem[kSurvivalLevelsAddr + d * 100 + i] = uint8_t(3 + d);
    }
  }

  // Versus level rows (4 x 3 bytes): {unused, level, row_idx}.
  const uint8_t versus_retail[4][3] = {
      {0, 2, 1},
      {0, 3, 3},
      {0, 4, 5},
      {0, 5, 7},
  };
  for (uint32_t d = 0; d < 4; ++d) {
    for (uint32_t i = 0; i < 3; ++i) {
      fg.mem[kVersusLevelsAddr + d * 3 + i] = versus_retail[d][i];
    }
  }
}

void TestInstallAppliesMenuTableAndLevels() {
  using namespace doa4::easy_mode;
  FakeGuest fg;
  SeedRetailDifficultyTables(fg);
  const auto guest = fg.Bytes();

  constexpr uint32_t kBuf = 0x40001000u;
  const std::string err = Install(guest, kBuf);
  CHECK(err.empty());

  // Menu enable table: Easy enabled, Normal/Hard/Very Hard untouched.
  CHECK(fg.mem[kDiffMenuEnableAddr + 0] == 1);
  CHECK(fg.mem[kDiffMenuEnableAddr + 1] == 1);
  CHECK(fg.mem[kDiffMenuEnableAddr + 2] == 1);
  CHECK(fg.mem[kDiffMenuEnableAddr + 3] == 1);

  // AI table pointer redirected for Easy only; Normal/Hard/Very Hard untouched.
  CHECK(fg.ReadBe32(kAiTablePtrsAddr + 0) == kBuf);
  CHECK(fg.ReadBe32(kAiTablePtrsAddr + 4) == kOrigNormalAiTableAddr);
  CHECK(fg.ReadBe32(kAiTablePtrsAddr + 8) == 0x82E40C20u);
  CHECK(fg.ReadBe32(kAiTablePtrsAddr + 12) == 0x82E40D70u);

  // Custom 10 x 33-byte AI behavior table copied verbatim to kBuf, plus rows
  // 10..14 padded with table[9] so post-clear round indices never hit garbage.
  const auto& table = EasyAiTable();
  for (size_t row = 0; row < kAiTableRows; ++row) {
    for (size_t col = 0; col < kAiRowBytes; ++col) {
      CHECK(fg.mem[kBuf + uint32_t(row * kAiRowBytes + col)] == table[row][col]);
    }
  }
  for (size_t row = kAiTableRows; row < kGuestBufferSize / kAiRowBytes; ++row) {
    for (size_t col = 0; col < kAiRowBytes; ++col) {
      CHECK(fg.mem[kBuf + uint32_t(row * kAiRowBytes + col)] == table[kAiTableRows - 1][col]);
    }
  }
  for (uint32_t off = uint32_t((kGuestBufferSize / kAiRowBytes) * kAiRowBytes);
       off < kGuestBufferSize; ++off) {
    CHECK(fg.mem[kBuf + off] == 0);
  }

  // Story / Time Attack Easy row softened; every Normal/Hard/Very Hard byte untouched.
  const uint8_t expected_story_easy[11] = {0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2};
  for (uint32_t i = 0; i < 11; ++i) {
    CHECK(fg.mem[kStoryTimeAttackLevelsAddr + i] == expected_story_easy[i]);
  }
  const uint8_t expected_story_normal[11] = {1, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7};
  for (uint32_t i = 0; i < 11; ++i) {
    CHECK(fg.mem[kStoryTimeAttackLevelsAddr + 11 + i] == expected_story_normal[i]);
    CHECK(fg.mem[kStoryTimeAttackLevelsAddr + 22 + i] == 7);
    CHECK(fg.mem[kStoryTimeAttackLevelsAddr + 33 + i] == 7);
  }

  // Survival Easy row capped at <= 2 with wave ramp; every Normal/Hard/Very Hard byte untouched.
  bool saw_survival_level_2 = false;
  for (uint32_t i = 0; i < 100; ++i) {
    const uint8_t lv = fg.mem[kSurvivalLevelsAddr + i];
    CHECK(lv <= 2);
    if (i < 20) CHECK(lv <= 1);
    if (lv == 2) saw_survival_level_2 = true;
  }
  CHECK(fg.mem[kSurvivalLevelsAddr + 0] == 0);
  CHECK(saw_survival_level_2);
  for (uint32_t d = 1; d < 4; ++d) {
    for (uint32_t i = 0; i < 100; ++i) {
      CHECK(fg.mem[kSurvivalLevelsAddr + d * 100 + i] == uint8_t(3 + d));
    }
  }

  // Versus Easy row softened to {0, 0, 0}; every Normal/Hard/Very Hard byte untouched.
  CHECK(fg.mem[kVersusLevelsAddr + 0] == 0);
  CHECK(fg.mem[kVersusLevelsAddr + 1] == 0);
  CHECK(fg.mem[kVersusLevelsAddr + 2] == 0);
  const uint8_t expected_versus_other[3][3] = {{0, 3, 3}, {0, 4, 5}, {0, 5, 7}};
  for (uint32_t d = 1; d < 4; ++d) {
    for (uint32_t i = 0; i < 3; ++i) {
      CHECK(fg.mem[kVersusLevelsAddr + d * 3 + i] == expected_versus_other[d - 1][i]);
    }
  }
}

void TestEasyAiTableGentlerThanNormal() {
  using namespace doa4::easy_mode;
  const auto& table = EasyAiTable();
  static_assert(kAiTableRows == 10);
  static_assert(kAiRowBytes == 0x21);
  static_assert(kAiTableRows * kAiRowBytes <= kGuestBufferSize);

  for (size_t row = 0; row < kAiTableRows; ++row) {
    const auto& r = table[row];
    // Noticeable breathing room vs Normal (0/3..2, 8..5, 20..2).
    CHECK(r[0x00] >= 6 && r[0x00] <= 14);
    CHECK(r[0x01] >= 8 && r[0x01] <= 14);
    CHECK(r[0x02] >= 10 && r[0x02] <= 18);
    CHECK(r[0x03] >= 6 && r[0x03] <= 10);
    CHECK(r[0x04] >= 16 && r[0x04] <= 28);
    CHECK(r[0x05] >= 8 && r[0x05] <= 14);
    // Gentler reaction/guard and chain/combo continuation rates.
    CHECK(r[0x09] >= 0x28 && r[0x09] <= 0x48);
    CHECK(r[0x0A] >= 0x06 && r[0x0A] <= 0x10);
    CHECK(r[0x0B] >= 0x14 && r[0x0B] <= 0x30);
    CHECK(r[0x0D] >= 0x50 && r[0x0D] <= 0x88);
    CHECK(r[0x0E] >= 0x38 && r[0x0E] <= 0x68);
    // Rare, imperfect holds/counters (Normal ramps to 0xD9 / 0xFF / 0xFF).
    CHECK(r[0x12] >= 0x0A && r[0x12] <= 0x24);
    CHECK(r[0x15] >= 0x06 && r[0x15] <= 0x1E);
    CHECK(r[0x16] >= 0x40 && r[0x16] <= 0x78);
    // Signed weight deltas preserved from retail.
    CHECK(r[0x1E] == 0xF6);
    CHECK(r[0x1F] == 0xF6);
    CHECK(r[0x20] == 0xFE);
  }
  // Row 0 is strictly gentler than row 9 on key delay/counter axes.
  CHECK(table[0][0x00] > table[9][0x00]);
  CHECK(table[0][0x04] > table[9][0x04]);
  CHECK(table[0][0x12] < table[9][0x12]);
  CHECK(table[0][0x15] < table[9][0x15]);
}

void TestInstallValidationFailureWritesNothing() {
  using namespace doa4::easy_mode;

  // Null buffer address rejected without modifying memory.
  {
    FakeGuest fg;
    SeedRetailDifficultyTables(fg);
    const std::string err = Install(fg.Bytes(), 0);
    CHECK(!err.empty());
    CHECK(fg.mem[kDiffMenuEnableAddr + 0] == 0);
    CHECK(fg.ReadBe32(kAiTablePtrsAddr + 0) == kOrigNormalAiTableAddr);
  }

  // Unexpected menu enable sentinel rejected without modifying memory.
  {
    FakeGuest fg;
    SeedRetailDifficultyTables(fg);
    fg.mem[kDiffMenuEnableAddr + 0] = 1;  // already non-stock
    const std::string err = Install(fg.Bytes(), 0x40001000u);
    CHECK(!err.empty());
    CHECK(fg.ReadBe32(kAiTablePtrsAddr + 0) == kOrigNormalAiTableAddr);
    CHECK(fg.mem[kStoryTimeAttackLevelsAddr + 6] == 4);
  }

  // Unexpected menu enable sentinel (m1..m3 corrupted) rejected without modifying memory.
  {
    FakeGuest fg;
    SeedRetailDifficultyTables(fg);
    fg.mem[kDiffMenuEnableAddr + 2] = 0;
    const std::string err = Install(fg.Bytes(), 0x40001000u);
    CHECK(!err.empty());
    CHECK(fg.mem[kDiffMenuEnableAddr + 0] == 0);
    CHECK(fg.ReadBe32(kAiTablePtrsAddr + 0) == kOrigNormalAiTableAddr);
  }

  // Unexpected AI table pointer sentinel rejected without modifying memory.
  {
    FakeGuest fg;
    SeedRetailDifficultyTables(fg);
    fg.SeedBe32(kAiTablePtrsAddr + 0, 0x82001234u);
    const std::string err = Install(fg.Bytes(), 0x40001000u);
    CHECK(!err.empty());
    CHECK(fg.mem[kDiffMenuEnableAddr + 0] == 0);
    CHECK(fg.ReadBe32(kAiTablePtrsAddr + 0) == 0x82001234u);
  }
}

void TestTeamBattleClamp() {
  using namespace doa4::easy_mode;
  FakeGuest fg;
  const auto guest = fg.Bytes();

  // Offline Easy clamps Team Battle AI difficulty to min(round / 2, 2) when
  // DAT_82fcc966 == 0 (matching retail sub_823F6678's guard).
  fg.SeedBe32(kOnlineFlagAddr, 0);
  fg.mem[kFightModeStateAddr] = 0;
  fg.mem[kMatchRuleDiffAddr] = 0;
  const uint8_t expected_by_round[8] = {0, 0, 1, 1, 2, 2, 2, 2};
  for (uint8_t round = 0; round < 8; ++round) {
    fg.mem[kRoundIndexAddr] = round;
    fg.mem[kAiDifficultyAddr] = 7;
    ClampTeamBattleEasyDifficulty(guest);
    CHECK(fg.mem[kAiDifficultyAddr] == expected_by_round[round]);
  }

  // Non-zero fight mode state (2P/demo/continue) untouched.
  fg.mem[kFightModeStateAddr] = 1;
  fg.mem[kRoundIndexAddr] = 0;
  fg.mem[kAiDifficultyAddr] = 4;
  ClampTeamBattleEasyDifficulty(guest);
  CHECK(fg.mem[kAiDifficultyAddr] == 4);
  fg.mem[kFightModeStateAddr] = 0;

  // Normal difficulty untouched.
  fg.mem[kMatchRuleDiffAddr] = 1;
  fg.mem[kRoundIndexAddr] = 0;
  fg.mem[kAiDifficultyAddr] = 6;
  ClampTeamBattleEasyDifficulty(guest);
  CHECK(fg.mem[kAiDifficultyAddr] == 6);

  // Online active untouched even if difficulty byte is 0.
  fg.SeedBe32(kOnlineFlagAddr, 1);
  fg.mem[kMatchRuleDiffAddr] = 0;
  fg.mem[kRoundIndexAddr] = 0;
  fg.mem[kAiDifficultyAddr] = 5;
  ClampTeamBattleEasyDifficulty(guest);
  CHECK(fg.mem[kAiDifficultyAddr] == 5);
}

void TestRecordEasyClearFlag() {
  using namespace doa4::easy_mode;
  FakeGuest fg;
  const auto guest = fg.Bytes();
  constexpr uint32_t kProfile = 0x831B0A40u;

  fg.SeedBe32(kOnlineFlagAddr, 0);
  fg.SeedBe32(kProfilePtrAddr, kProfile);
  fg.mem[kMatchRuleDiffAddr] = 0;
  fg.mem[kPlayedCharIdAddr] = 0x15;             // Hitomi
  fg.mem[kCharToProfileAddr + 0x15] = 12;       // profile index 12

  // Story clear on offline Easy sets storyClearedNormal[12].
  fg.mem[kGameModeAddr] = kModeStory;
  RecordEasyClearFlag(guest, 1);
  CHECK(fg.mem[kProfile + kProfileStoryClearedOff + 12] == 1);
  CHECK(fg.mem[kProfile + kProfileTimeAttackClearedOff + 12] == 0);

  // Time Attack clear on offline Easy sets timeAttackClearedNormal[12].
  fg.mem[kGameModeAddr] = kModeTimeAttack;
  RecordEasyClearFlag(guest, 1);
  CHECK(fg.mem[kProfile + kProfileTimeAttackClearedOff + 12] == 1);

  // Guard cases: none of these should write anything.
  fg.mem[kProfile + kProfileStoryClearedOff + 12] = 0;
  fg.mem[kGameModeAddr] = kModeStory;

  // cleared == 0 or cleared == 2 (anything != 1)
  RecordEasyClearFlag(guest, 0);
  CHECK(fg.mem[kProfile + kProfileStoryClearedOff + 12] == 0);
  RecordEasyClearFlag(guest, 2);
  CHECK(fg.mem[kProfile + kProfileStoryClearedOff + 12] == 0);

  // non-Easy
  fg.mem[kMatchRuleDiffAddr] = 1;
  RecordEasyClearFlag(guest, 1);
  CHECK(fg.mem[kProfile + kProfileStoryClearedOff + 12] == 0);
  fg.mem[kMatchRuleDiffAddr] = 0;

  // online active
  fg.SeedBe32(kOnlineFlagAddr, 1);
  RecordEasyClearFlag(guest, 1);
  CHECK(fg.mem[kProfile + kProfileStoryClearedOff + 12] == 0);
  fg.SeedBe32(kOnlineFlagAddr, 0);

  // Survival mode (mode 6) ignored
  fg.mem[kGameModeAddr] = 6;
  RecordEasyClearFlag(guest, 1);
  CHECK(fg.mem[kProfile + kProfileStoryClearedOff + 12] == 0);
  fg.mem[kGameModeAddr] = kModeStory;

  // Null profile pointer safely ignored
  fg.SeedBe32(kProfilePtrAddr, 0);
  RecordEasyClearFlag(guest, 1);
  fg.SeedBe32(kProfilePtrAddr, kProfile);

  // Out-of-range charId (>= 25) and profileIdx (>= 23) safely ignored
  fg.mem[kPlayedCharIdAddr] = 25;
  RecordEasyClearFlag(guest, 1);
  CHECK(fg.mem[kProfile + kProfileStoryClearedOff + 12] == 0);

  fg.mem[kPlayedCharIdAddr] = 0x15;
  fg.mem[kCharToProfileAddr + 0x15] = 23;
  RecordEasyClearFlag(guest, 1);
  CHECK(fg.mem[kProfile + kProfileStoryClearedOff + 12] == 0);
}

void TestScopedUnlockBypass() {
  using namespace doa4::easy_mode;
  FakeGuest fg;
  const auto guest = fg.Bytes();
  constexpr uint32_t kProfile = 0x831B0A40u;

  fg.SeedBe32(kOnlineFlagAddr, 0);
  fg.SeedBe32(kProfilePtrAddr, kProfile);
  fg.mem[kMatchRuleDiffAddr] = 0;
  fg.mem[kProfile + kProfileStoryDiffOff] = 0;
  fg.mem[kProfile + kProfileTimeAttackDiffOff] = 0;

  // Story + include_profile_difficulty: raises match rule + storyDifficulty, restores both.
  fg.mem[kGameModeAddr] = kModeStory;
  {
    ScopedUnlockBypass bypass(guest, true);
    CHECK(fg.mem[kMatchRuleDiffAddr] == 1);
    CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 1);
    CHECK(fg.mem[kProfile + kProfileTimeAttackDiffOff] == 0);
  }
  CHECK(fg.mem[kMatchRuleDiffAddr] == 0);
  CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 0);
  CHECK(fg.mem[kProfile + kProfileTimeAttackDiffOff] == 0);

  // Time Attack + include_profile_difficulty: raises match rule + timeAttackDifficulty, restores.
  fg.mem[kGameModeAddr] = kModeTimeAttack;
  {
    ScopedUnlockBypass bypass(guest, true);
    CHECK(fg.mem[kMatchRuleDiffAddr] == 1);
    CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 0);
    CHECK(fg.mem[kProfile + kProfileTimeAttackDiffOff] == 1);
  }
  CHECK(fg.mem[kMatchRuleDiffAddr] == 0);
  CHECK(fg.mem[kProfile + kProfileTimeAttackDiffOff] == 0);

  // include_profile_difficulty = false leaves profile difficulty untouched.
  fg.mem[kGameModeAddr] = kModeStory;
  {
    ScopedUnlockBypass bypass(guest, false);
    CHECK(fg.mem[kMatchRuleDiffAddr] == 1);
    CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 0);
  }
  CHECK(fg.mem[kMatchRuleDiffAddr] == 0);
  CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 0);

  // Pre-existing non-zero profile difficulty is preserved across scope.
  fg.mem[kProfile + kProfileStoryDiffOff] = 2;
  {
    ScopedUnlockBypass bypass(guest, true);
    CHECK(fg.mem[kMatchRuleDiffAddr] == 1);
    CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 2);
  }
  CHECK(fg.mem[kMatchRuleDiffAddr] == 0);
  CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 2);
  fg.mem[kProfile + kProfileStoryDiffOff] = 0;

  // Null profile pointer: still raises/restores match rule without faulting.
  fg.SeedBe32(kProfilePtrAddr, 0);
  {
    ScopedUnlockBypass bypass(guest, true);
    CHECK(fg.mem[kMatchRuleDiffAddr] == 1);
  }
  CHECK(fg.mem[kMatchRuleDiffAddr] == 0);
  fg.SeedBe32(kProfilePtrAddr, kProfile);

  // Non-Story/Time Attack mode leaves profile bytes untouched.
  fg.mem[kGameModeAddr] = 6;
  {
    ScopedUnlockBypass bypass(guest, true);
    CHECK(fg.mem[kMatchRuleDiffAddr] == 1);
    CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 0);
    CHECK(fg.mem[kProfile + kProfileTimeAttackDiffOff] == 0);
  }
  CHECK(fg.mem[kMatchRuleDiffAddr] == 0);
  fg.mem[kGameModeAddr] = kModeStory;

  // Online active: complete no-op.
  fg.SeedBe32(kOnlineFlagAddr, 1);
  {
    ScopedUnlockBypass bypass(guest, true);
    CHECK(fg.mem[kMatchRuleDiffAddr] == 0);
    CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 0);
  }
  fg.SeedBe32(kOnlineFlagAddr, 0);

  // Normal difficulty (1): complete no-op.
  fg.mem[kMatchRuleDiffAddr] = 1;
  {
    ScopedUnlockBypass bypass(guest, true);
    CHECK(fg.mem[kMatchRuleDiffAddr] == 1);
    CHECK(fg.mem[kProfile + kProfileStoryDiffOff] == 0);
  }
}

void TestBlockTimeAttackAndSurvivalAchievementsOnEasy() {
  using namespace doa4::easy_mode;
  FakeGuest fg;
  const auto guest = fg.Bytes();

  // Offline Easy (online == 0, diff == 0):
  // - Block Time Attack Single/Tag Bronze/Silver/Gold (0x09..0x0E)
  // - Block Survival Single/Tag Bronze/Silver/Gold/100 Wins (0x0F..0x16)
  // - Allow Story clears (0x06/0x07), All Costumes (0x08), Collect All Survival Items (0x17),
  //   character unlocks (0x1A..0x1F), playtime (0x20..0x22), online (0x23..0x34), and all others.
  fg.SeedBe32(kOnlineFlagAddr, 0);
  fg.mem[kMatchRuleDiffAddr] = 0;
  for (uint32_t id = 0; id <= 0x3Fu; ++id) {
    const bool expected_blocked = (id >= 0x09u && id <= 0x16u);
    CHECK(IsTimeAttackOrSurvivalMedalAchievement(id) == expected_blocked);
    CHECK(ShouldBlockAchievementOnEasy(guest, id) == expected_blocked);
  }
  // Explicit spot-checks on critical IDs.
  CHECK(!ShouldBlockAchievementOnEasy(guest, 0x06u));  // Story cleared (1 char)
  CHECK(!ShouldBlockAchievementOnEasy(guest, 0x07u));  // Story cleared (all chars)
  CHECK(!ShouldBlockAchievementOnEasy(guest, 0x08u));  // All costumes unlocked
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x09u));   // Time Attack Single Bronze
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x0Au));   // Time Attack Single Silver
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x0Bu));   // Time Attack Single Gold
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x0Cu));   // Time Attack Tag Bronze
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x0Du));   // Time Attack Tag Silver
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x0Eu));   // Time Attack Tag Gold
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x0Fu));   // Survival Single Bronze (20)
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x10u));   // Survival Single Silver (50)
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x11u));   // Survival Single Gold (80)
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x12u));   // Survival Single 100 Wins
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x13u));   // Survival Tag Bronze (20)
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x14u));   // Survival Tag Silver (50)
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x15u));   // Survival Tag Gold (80)
  CHECK(ShouldBlockAchievementOnEasy(guest, 0x16u));   // Survival Tag 100 Wins
  CHECK(!ShouldBlockAchievementOnEasy(guest, 0x17u));  // Survival Collect All Items (ALLOWED)
  CHECK(!ShouldBlockAchievementOnEasy(guest, 0x1Au));  // Ein unlock
  CHECK(!ShouldBlockAchievementOnEasy(guest, 0x1Fu));  // Tengu unlock

  // Normal (1), Hard (2), Very Hard (3): never block any achievement.
  for (uint8_t diff = 1; diff <= 3; ++diff) {
    fg.mem[kMatchRuleDiffAddr] = diff;
    for (uint32_t id = 0; id <= 0x3Fu; ++id) {
      CHECK(!ShouldBlockAchievementOnEasy(guest, id));
    }
  }

  // Online active: never block even if match-rule difficulty byte is 0.
  fg.SeedBe32(kOnlineFlagAddr, 1);
  fg.mem[kMatchRuleDiffAddr] = 0;
  for (uint32_t id = 0; id <= 0x3Fu; ++id) {
    CHECK(!ShouldBlockAchievementOnEasy(guest, id));
  }
}

}  // namespace

int main() {
  TestInstallAppliesMenuTableAndLevels();
  TestEasyAiTableGentlerThanNormal();
  TestInstallValidationFailureWritesNothing();
  TestTeamBattleClamp();
  TestRecordEasyClearFlag();
  TestScopedUnlockBypass();
  TestBlockTimeAttackAndSurvivalAchievementsOnEasy();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
