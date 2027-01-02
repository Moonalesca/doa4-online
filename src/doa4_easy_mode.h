// Offline Easy Mode for Dead or Alive 4.
//
// Retail DOA4 already contains a dormant difficulty slot 0 ("Easy", localized
// in all 8 languages at 0x821ED200 and accepted by save validation 0x82305CA0),
// hidden by a single 0 byte at 0x82C34BC0. However, retail Easy aliases
// Normal's AI behavior table (0x82E406BC[0] == 0x82E40AD0), ramps sharply in
// late Story/Time Attack bouts, and blocks Story/Time Attack unlocks.
//
// This module:
//   1. Install(): enables slot 0 in 0x82C34BC0 (all 5 offline Options -> Game
//      Settings screens), writes a dedicated 10-row x 33-byte beginner AI
//      behavior table into a persistent guest buffer and redirects 0x82E406BC[0]
//      to it, and softens the Easy (diff == 0) rows of the per-mode AI level
//      tables without touching Normal, Hard, or Very Hard.
//   2. ClampTeamBattleEasyDifficulty(): called after sub_823F6678 to clamp
//      offline Easy Team Battle AI level to 0..2.
//   3. RecordEasyClearFlag() + ScopedUnlockBypass: called by the fight-result
//      unlock hooks (sub_82407FB8 / sub_82408198 / sub_824083F0) so offline
//      Easy clears count toward Story/Time Attack unlocks and costumes without
//      mutating state across sub_82407FB8's fiber-yield loop.
//   4. ShouldBlockAchievementOnEasy(): called by the sub_82408F60 hook
//      (ach_IsAchievementEarned) to block Time Attack (0x09..0x0E) and
//      Survival (0x0F..0x16) medal/win achievements on offline Easy while
//      preserving Collect All Survival Items (0x17), Story clears (0x06/0x07),
//      All Costumes (0x08), and character/playtime achievements.

#pragma once

#include <array>
#include <cstdint>
#include <string>

#include "doa4_guest.h"

namespace doa4::easy_mode {

// Persistent read/write guest buffer size for the 10 x 33-byte Easy AI table.
inline constexpr uint32_t kGuestBufferSize = 0x200;

// Retail default.xex guest .data addresses (all writable).
inline constexpr uint32_t kDiffMenuEnableAddr = 0x82C34BC0;         // u8[4]: {0,1,1,1}
inline constexpr uint32_t kAiTablePtrsAddr = 0x82E406BC;            // be32[4]
inline constexpr uint32_t kOrigNormalAiTableAddr = 0x82E40AD0;      // 10 x 0x21 bytes
inline constexpr uint32_t kStoryTimeAttackLevelsAddr = 0x82C64E48;  // u8[4][11]
inline constexpr uint32_t kSurvivalLevelsAddr = 0x82C64EA8;         // u8[4][100]
inline constexpr uint32_t kVersusLevelsAddr = 0x82C65038;           // u8[4][3]

// Runtime fight/profile globals (guest .data/.bss).
inline constexpr uint32_t kOnlineFlagAddr = 0x8310B784;     // be32: 0 = offline
inline constexpr uint32_t kGameModeAddr = 0x83035CC0;       // u8: 3 = Story, 4 = Time Attack
inline constexpr uint32_t kAiDifficultyAddr = 0x83035CC3;   // u8: 0..7
inline constexpr uint32_t kProfilePtrAddr = 0x83035CC8;     // be32: SaveUserBlock*
inline constexpr uint32_t kMatchRuleDiffAddr = 0x82FCC8EE;   // u8: 0..3
inline constexpr uint32_t kFightModeStateAddr = 0x82FCC966;  // u8: 0 = active vs-CPU
inline constexpr uint32_t kRoundIndexAddr = 0x82FCCC43;      // u8: current bout/round
inline constexpr uint32_t kPlayedCharIdAddr = 0x830ACFCD;   // u8: 0..24
inline constexpr uint32_t kCharToProfileAddr = 0x82C59FF8;  // u8[25] -> 0..22

// SaveUserBlock offsets.
inline constexpr uint32_t kProfileStoryDiffOff = 0x00;
inline constexpr uint32_t kProfileTimeAttackDiffOff = 0x04;
inline constexpr uint32_t kProfileStoryClearedOff = 0x4007;
inline constexpr uint32_t kProfileTimeAttackClearedOff = 0x401E;

inline constexpr uint8_t kModeStory = 3;
inline constexpr uint8_t kModeTimeAttack = 4;
inline constexpr uint8_t kCharIdCount = 25;
inline constexpr uint8_t kProfileCharCount = 23;

inline constexpr size_t kAiTableRows = 10;
inline constexpr size_t kAiRowBytes = 0x21;

// Achievement IDs blocked on offline Easy mode (sub_82408F60 / ach_IsAchievementEarned):
//   0x09..0x0B: Time Attack (Single) Bronze / Silver / Gold
//   0x0C..0x0E: Time Attack (Tag) Bronze / Silver / Gold
//   0x0F..0x12: Survival (Single) Bronze (20) / Silver (50) / Gold (80) / 100 Wins
//   0x13..0x16: Survival (Tag) Bronze (20) / Silver (50) / Gold (80) / 100 Wins
// Allowed on Easy: 0x06/0x07 (Story clears), 0x08 (All Costumes), 0x17 (Collect All
// Survival Items), 0x1A..0x1F (character unlocks), 0x20..0x22 (playtime).
inline constexpr uint32_t kAchTimeAttackSingleBronze = 0x09;
inline constexpr uint32_t kAchTimeAttackTagGold = 0x0E;
inline constexpr uint32_t kAchSurvivalSingleBronze = 0x0F;
inline constexpr uint32_t kAchSurvivalTag100Wins = 0x16;

constexpr bool IsTimeAttackOrSurvivalMedalAchievement(uint32_t achievement_id) {
  return achievement_id >= kAchTimeAttackSingleBronze && achievement_id <= kAchSurvivalTag100Wins;
}

// Returns true when `achievement_id` must be blocked from unlocking on offline Easy mode.
bool ShouldBlockAchievementOnEasy(const GuestBytes& guest, uint32_t achievement_id);

// Returns the dedicated 10-row x 33-byte beginner-friendly Easy AI behavior table.
const std::array<std::array<uint8_t, kAiRowBytes>, kAiTableRows>& EasyAiTable();

// Validates retail sentinels and installs Easy mode into guest memory.
// Returns "" on success, or an error description (leaving guest memory untouched).
std::string Install(const GuestBytes& guest, uint32_t buf_addr);

// Clamps g_fight_AiDifficulty to min(round / 2, 2) for offline Easy Team Battle.
void ClampTeamBattleEasyDifficulty(const GuestBytes& guest);

// Records storyClearedNormal / timeAttackClearedNormal for offline Easy clears.
void RecordEasyClearFlag(const GuestBytes& guest, uint8_t cleared);

// Synchronous RAII bypass for vanilla difficulty == 0 unlock checks
// (sub_82408198 and sub_824083F0). Must never span a fiber yield.
class ScopedUnlockBypass {
 public:
  ScopedUnlockBypass(const GuestBytes& guest, bool include_profile_difficulty);
  ~ScopedUnlockBypass();

  ScopedUnlockBypass(const ScopedUnlockBypass&) = delete;
  ScopedUnlockBypass& operator=(const ScopedUnlockBypass&) = delete;

 private:
  GuestBytes guest_;
  bool match_rule_changed_ = false;
  uint8_t orig_match_rule_ = 0;
  bool profile_diff_changed_ = false;
  uint32_t profile_diff_addr_ = 0;
  uint8_t orig_profile_diff_ = 0;
};

}  // namespace doa4::easy_mode
