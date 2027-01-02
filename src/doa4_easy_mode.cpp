// Offline Easy Mode implementation. See doa4_easy_mode.h.

#include "doa4_easy_mode.h"

#include <algorithm>
#include <format>

namespace doa4::easy_mode {

namespace {

void WriteBe32(const GuestBytes& guest, uint32_t addr, uint32_t value) {
  guest.Write(addr + 0, uint8_t((value >> 24) & 0xFF));
  guest.Write(addr + 1, uint8_t((value >> 16) & 0xFF));
  guest.Write(addr + 2, uint8_t((value >> 8) & 0xFF));
  guest.Write(addr + 3, uint8_t(value & 0xFF));
}

bool IsOfflineEasy(const GuestBytes& guest) {
  return guest.ReadBe32(kOnlineFlagAddr) == 0 && guest.Read(kMatchRuleDiffAddr) == 0;
}

// Story / Time Attack AI level curve for Easy (0..2 instead of retail 0..4).
constexpr std::array<uint8_t, 11> kEasyStoryTimeAttackLevels = {
    0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2,
};

// Survival AI level curve for Easy (100 bouts): 10-bout waves staying in 0..2.
uint8_t SurvivalEasyLevel(size_t bout) {
  const size_t wave = bout / 10;
  const size_t pos = bout % 10;
  if (wave < 2) {
    // Bouts 0..19: mostly 0, gentle step to 1 at the end of each wave.
    return pos < 7 ? 0 : 1;
  }
  if (wave < 5) {
    // Bouts 20..49: 0 early in the wave, 1 mid-wave, 2 on the final two bouts.
    if (pos < 4) return 0;
    if (pos < 8) return 1;
    return 2;
  }
  // Bouts 50..99: 0..2 wave capped at 2.
  if (pos < 2) return 0;
  if (pos < 6) return 1;
  return 2;
}

}  // namespace

const std::array<std::array<uint8_t, kAiRowBytes>, kAiTableRows>& EasyAiTable() {
  // 10 rows x 33 bytes (0x21). Byte meanings verified from r29 AI decomp:
  //   +00/+01: neutral decision timer base / jitter (Normal: 0 / 3..2)
  //   +02/+03: post-hit wait-to-react base / jitter (Normal: 8..5 / 4..3)
  //   +04/+05: chain follow-up delay base / jitter (Normal: 20..2 / 10..3)
  //   +06: approach/escape chance    +07: reaction script chance
  //   +08: waitToReact chance        +09/+0A: attack-class learning base / step
  //   +0B/+0C: guard/reaction trigger base / scale (>>5; 0x00 early, 0x20 = 1 late)
  //   +0D/+0E: chain / jittered follow-up chance (Normal: 0xFF / 0xD0..0xFF)
  //   +0F: wakeup tech-roll chance   +10/+11: stagger-escape ramp start / sustain
  //   +12/+13/+14: guess-counter arm chance / delay base / delay jitter
  //   +15/+16: seen-counter arm chance / exact-type match chance (Normal: 0x1F..0xFF / 0xFF)
  //   +17/+18: guard-hold param / mirrored stance counter chance (Normal: 0x38..40 / 0xD0)
  //   +19: wakeup attack chance      +1A/+1B: neutral / range attack roll
  //   +1C/+1D: hit-reaction request base / scale (>>4)
  //   +1E/+1F/+20: signed attack-weight deltas (retail 0xF6, 0xF6, 0xFE)
  static constexpr std::array<std::array<uint8_t, kAiRowBytes>, kAiTableRows> kTable = {{
      // row 0
      {0x0C, 0x0C, 0x10, 0x08, 0x1A, 0x0C, 0x58, 0x50, 0x30, 0x30, 0x08,
       0x18, 0x00, 0x58, 0x40, 0x20, 0x28, 0x10, 0x0C, 0x03, 0x1D, 0x08,
       0x48, 0x24, 0x40, 0x20, 0x68, 0x58, 0x18, 0x60, 0xF6, 0xF6, 0xFE},
      // row 1
      {0x0C, 0x0C, 0x10, 0x08, 0x1A, 0x0C, 0x58, 0x50, 0x30, 0x30, 0x08,
       0x18, 0x00, 0x58, 0x40, 0x20, 0x28, 0x10, 0x0C, 0x03, 0x1D, 0x08,
       0x48, 0x24, 0x40, 0x20, 0x68, 0x58, 0x18, 0x60, 0xF6, 0xF6, 0xFE},
      // row 2
      {0x0B, 0x0C, 0x0F, 0x08, 0x18, 0x0C, 0x5C, 0x54, 0x34, 0x32, 0x08,
       0x1A, 0x00, 0x5E, 0x44, 0x24, 0x2C, 0x10, 0x0E, 0x03, 0x1D, 0x0A,
       0x4C, 0x26, 0x44, 0x24, 0x6E, 0x5E, 0x1A, 0x60, 0xF6, 0xF6, 0xFE},
      // row 3
      {0x0B, 0x0B, 0x0F, 0x08, 0x18, 0x0B, 0x60, 0x58, 0x38, 0x34, 0x0A,
       0x1C, 0x00, 0x64, 0x48, 0x28, 0x30, 0x12, 0x10, 0x03, 0x1D, 0x0C,
       0x50, 0x28, 0x48, 0x26, 0x74, 0x64, 0x1C, 0x60, 0xF6, 0xF6, 0xFE},
      // row 4
      {0x0A, 0x0B, 0x0E, 0x07, 0x16, 0x0B, 0x64, 0x5C, 0x3C, 0x36, 0x0A,
       0x1E, 0x00, 0x6A, 0x4C, 0x2C, 0x34, 0x12, 0x12, 0x03, 0x1D, 0x0E,
       0x56, 0x2A, 0x4C, 0x28, 0x7A, 0x6A, 0x1E, 0x70, 0xF6, 0xF6, 0xFE},
      // row 5
      {0x09, 0x0A, 0x0D, 0x07, 0x14, 0x0A, 0x68, 0x60, 0x40, 0x38, 0x0C,
       0x22, 0x00, 0x70, 0x50, 0x30, 0x38, 0x14, 0x15, 0x02, 0x1D, 0x11,
       0x5C, 0x2C, 0x50, 0x2C, 0x80, 0x70, 0x20, 0x70, 0xF6, 0xF6, 0xFE},
      // row 6
      {0x08, 0x0A, 0x0C, 0x07, 0x13, 0x0A, 0x6C, 0x68, 0x44, 0x3C, 0x0C,
       0x24, 0x00, 0x76, 0x56, 0x34, 0x3C, 0x16, 0x18, 0x02, 0x1D, 0x14,
       0x62, 0x2E, 0x54, 0x30, 0x86, 0x76, 0x22, 0x70, 0xF6, 0xF6, 0xFE},
      // row 7
      {0x08, 0x09, 0x0C, 0x06, 0x12, 0x09, 0x70, 0x70, 0x48, 0x40, 0x0E,
       0x28, 0x20, 0x7C, 0x5C, 0x38, 0x40, 0x18, 0x1C, 0x02, 0x1D, 0x17,
       0x6A, 0x30, 0x58, 0x34, 0x8C, 0x7C, 0x24, 0x80, 0xF6, 0xF6, 0xFE},
      // row 8
      {0x07, 0x09, 0x0B, 0x06, 0x11, 0x09, 0x74, 0x74, 0x4C, 0x44, 0x0E,
       0x2C, 0x20, 0x82, 0x62, 0x3C, 0x44, 0x1C, 0x20, 0x02, 0x1D, 0x1A,
       0x70, 0x32, 0x5C, 0x38, 0x92, 0x82, 0x26, 0x80, 0xF6, 0xF6, 0xFE},
      // row 9
      {0x06, 0x08, 0x0A, 0x06, 0x10, 0x08, 0x78, 0x78, 0x50, 0x48, 0x10,
       0x30, 0x20, 0x88, 0x68, 0x40, 0x48, 0x20, 0x24, 0x02, 0x1D, 0x1E,
       0x78, 0x34, 0x60, 0x3C, 0x98, 0x88, 0x28, 0x80, 0xF6, 0xF6, 0xFE},
  }};
  return kTable;
}

std::string Install(const GuestBytes& guest, uint32_t buf_addr) {
  if (!buf_addr) return "guest buffer address is null";

  // Validate stock sentinels before modifying any guest memory.
  const uint8_t m0 = guest.Read(kDiffMenuEnableAddr + 0);
  const uint8_t m1 = guest.Read(kDiffMenuEnableAddr + 1);
  const uint8_t m2 = guest.Read(kDiffMenuEnableAddr + 2);
  const uint8_t m3 = guest.Read(kDiffMenuEnableAddr + 3);
  if (m0 != 0 || m1 != 1 || m2 != 1 || m3 != 1) {
    return std::format("unexpected menu enable table at {:#010x}: {{{},{},{},{}}}",
                       kDiffMenuEnableAddr, m0, m1, m2, m3);
  }
  const uint32_t ai_ptr0 = guest.ReadBe32(kAiTablePtrsAddr);
  if (ai_ptr0 != kOrigNormalAiTableAddr) {
    return std::format("unexpected Easy AI table ptr at {:#010x}: {:#010x} (expected {:#010x})",
                       kAiTablePtrsAddr, ai_ptr0, kOrigNormalAiTableAddr);
  }

  // 1. Zero-initialize the full persistent guest buffer, write rows 0..9, and
  //    replicate row 9 into the remaining full rows that fit in kGuestBufferSize
  //    (rows 10..14) so post-clear round indices never read uninitialized memory.
  for (uint32_t off = 0; off < kGuestBufferSize; ++off) {
    guest.Write(buf_addr + off, 0);
  }
  const auto& table = EasyAiTable();
  const size_t total_rows = kGuestBufferSize / kAiRowBytes;
  for (size_t row = 0; row < total_rows; ++row) {
    const auto& src = table[std::min(row, kAiTableRows - 1)];
    const uint32_t row_addr = buf_addr + uint32_t(row * kAiRowBytes);
    for (size_t col = 0; col < kAiRowBytes; ++col) {
      guest.Write(row_addr + uint32_t(col), src[col]);
    }
  }
  WriteBe32(guest, kAiTablePtrsAddr, buf_addr);

  // 2. Enable difficulty slot 0 ("Easy") in all 5 offline Options -> Game Settings screens.
  guest.Write(kDiffMenuEnableAddr, 1);

  // 3. Soften Easy (diff == 0) rows of the per-mode AI level tables.
  for (size_t i = 0; i < kEasyStoryTimeAttackLevels.size(); ++i) {
    guest.Write(kStoryTimeAttackLevelsAddr + uint32_t(i), kEasyStoryTimeAttackLevels[i]);
  }
  for (size_t bout = 0; bout < 100; ++bout) {
    guest.Write(kSurvivalLevelsAddr + uint32_t(bout), SurvivalEasyLevel(bout));
  }
  guest.Write(kVersusLevelsAddr + 1, 0);  // Versus Easy AI level
  guest.Write(kVersusLevelsAddr + 2, 0);  // Versus Easy behavior row index

  return {};
}

void ClampTeamBattleEasyDifficulty(const GuestBytes& guest) {
  if (!IsOfflineEasy(guest) || guest.Read(kFightModeStateAddr) != 0) return;
  const uint8_t round = guest.Read(kRoundIndexAddr);
  const uint8_t level = std::min<uint8_t>(uint8_t(round / 2), 2);
  guest.Write(kAiDifficultyAddr, level);
}

bool ShouldBlockAchievementOnEasy(const GuestBytes& guest, uint32_t achievement_id) {
  return IsOfflineEasy(guest) && IsTimeAttackOrSurvivalMedalAchievement(achievement_id);
}

void RecordEasyClearFlag(const GuestBytes& guest, uint8_t cleared) {
  if (cleared != 1 || !IsOfflineEasy(guest)) return;

  const uint8_t mode = guest.Read(kGameModeAddr);
  uint32_t flag_base = 0;
  if (mode == kModeStory) {
    flag_base = kProfileStoryClearedOff;
  } else if (mode == kModeTimeAttack) {
    flag_base = kProfileTimeAttackClearedOff;
  } else {
    return;
  }

  const uint32_t profile = guest.ReadBe32(kProfilePtrAddr);
  if (!profile) return;

  const uint8_t char_id = guest.Read(kPlayedCharIdAddr);
  if (char_id >= kCharIdCount) return;

  const uint8_t profile_idx = guest.Read(kCharToProfileAddr + char_id);
  if (profile_idx >= kProfileCharCount) return;

  guest.Write(profile + flag_base + profile_idx, 1);
}

ScopedUnlockBypass::ScopedUnlockBypass(const GuestBytes& guest, bool include_profile_difficulty)
    : guest_(guest) {
  if (!IsOfflineEasy(guest_)) return;

  orig_match_rule_ = guest_.Read(kMatchRuleDiffAddr);
  guest_.Write(kMatchRuleDiffAddr, 1);
  match_rule_changed_ = true;

  if (!include_profile_difficulty) return;
  const uint32_t profile = guest_.ReadBe32(kProfilePtrAddr);
  if (!profile) return;

  const uint8_t mode = guest_.Read(kGameModeAddr);
  uint32_t diff_off = 0;
  if (mode == kModeStory) {
    diff_off = kProfileStoryDiffOff;
  } else if (mode == kModeTimeAttack) {
    diff_off = kProfileTimeAttackDiffOff;
  } else {
    return;
  }

  const uint32_t addr = profile + diff_off;
  const uint8_t cur = guest_.Read(addr);
  if (cur == 0) {
    profile_diff_addr_ = addr;
    orig_profile_diff_ = cur;
    guest_.Write(addr, 1);
    profile_diff_changed_ = true;
  }
}

ScopedUnlockBypass::~ScopedUnlockBypass() {
  if (profile_diff_changed_) {
    guest_.Write(profile_diff_addr_, orig_profile_diff_);
  }
  if (match_rule_changed_) {
    guest_.Write(kMatchRuleDiffAddr, orig_match_rule_);
  }
}

}  // namespace doa4::easy_mode
