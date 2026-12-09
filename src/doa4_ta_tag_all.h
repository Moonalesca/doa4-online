// Time Attack (Tag) — All Stages pure core module: 16-stage pool, view-ID remap, prompt state,
// run/World Ranking lifecycle, X_USER_STATS_VIEW restoration, and native UI labels.
// Pure standard-library C++ (no rex/ or platform headers); covered by tests/host/ta_tag_all_host_test.cpp.
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace doa4::ta_tag_all {

// Dedicated wire view IDs for Time Attack (Tag — All Stages), mirroring retail 0x20 / 0x02 / 0x21 / 0x22.
inline constexpr uint32_t kViewEasy = 0x00000030u;
inline constexpr uint32_t kViewNormal = 0x00000031u;
inline constexpr uint32_t kViewHard = 0x00000032u;
inline constexpr uint32_t kViewVeryHard = 0x00000033u;

// 0xFF-terminated pool of all 16 playable stages from Versus Stage Select (0x82C32AF8, excluding entry 12 0xFF Random).
inline constexpr std::array<uint8_t, 17> kAllStagesPool = {
    0x25,  // Tritower Heliport
    0x15,  // Kyoto in Bloom (Day)
    0x1F,  // Kyoto in Bloom (Night)
    0x13,  // Nassau Station
    0x17,  // Tatami
    0x0E,  // Seaside Market
    0x0F,  // Ninja Hideout
    0x14,  // The D.W.A. Coliseum
    0x24,  // The Crash Club
    0x18,  // Savannah Safari
    0x0D,  // DOATEC Great Hall
    0x10,  // Temple on the Mountain
    0x0C,  // Biolab Core
    0x1A,  // Waterfall Valley
    0x11,  // Gambler's Paradise
    0x0A,  // Experimental Playground
    0xFF,  // sentinel
};

std::optional<uint32_t> RetailToAllStagesView(uint32_t retail_view);
std::optional<uint32_t> AllStagesToRetailView(uint32_t all_view);
uint32_t MaybeRemapView(uint32_t view, bool active);

enum class PromptAction : uint8_t {
  kNone = 0,
  kMoved,
  kConfirmRetail,
  kConfirmAllStages,
  kCancel,
};

struct PromptState {
  bool open = false;
  uint8_t cursor = 0;  // 0 = Retail Stages, 1 = All Stages

  void Open();
  void Close();
  PromptAction Step(bool up_edge, bool down_edge, bool confirm_edge, bool cancel_edge);
};

struct ModeState {
  bool all_stages_run = false;
  bool in_world_ranking = false;
  uint32_t world_ranking_cat = 0;
  bool world_ranking_all_stages = false;
  bool offline_records_all_stages = false;

  void OnPromptConfirmed(bool all_stages);
  void OnMainMenuEnter();
  void OnSubMenuEnter();
  void OnSubMenuCommit(bool is_tag);
  void OnOnlineEntry();
  void OnWorldRankingEnter(uint32_t cat);
  void OnWorldRankingExit();
  bool ToggleWorldRankingAllStages();
  void OnOfflineRecordsEnter();
  bool ToggleOfflineRecordsAllStages();

  bool ShouldRemapStatsWrite() const;
  bool ShouldRemapStatsRead() const;
  bool ShouldRemapStatsEnum() const;
  bool ShouldShowAllStagesLabel() const;

  bool AllStagesRunActive() const { return all_stages_run; }
  bool InWorldRanking() const { return in_world_ranking; }
  uint32_t WorldRankingCat() const { return world_ranking_cat; }
  bool WorldRankingAllStages() const { return world_ranking_all_stages; }
  bool OfflineRecordsAllStages() const { return offline_records_all_stages; }
};

// Process-wide thread-safe accessors over a single ModeState instance.
void OnPromptConfirmed(bool all_stages);
void OnMainMenuEnter();
void OnSubMenuEnter();
void OnSubMenuCommit(bool is_tag);
void OnOnlineEntry();
void OnWorldRankingEnter(uint32_t cat);
void OnWorldRankingExit();
bool ToggleWorldRankingAllStages();
void OnOfflineRecordsEnter();
bool ToggleOfflineRecordsAllStages();

bool ShouldRemapStatsWrite();
bool ShouldRemapStatsRead();
bool ShouldRemapStatsEnum();
bool ShouldShowAllStagesLabel();

bool AllStagesRunActive();
bool InWorldRanking();
uint32_t WorldRankingCat();
bool WorldRankingAllStages();
bool OfflineRecordsAllStages();
void ResetGlobalForTest();

// Overwrites dwViewId in each X_USER_STATS_VIEW entry of a big-endian X_USER_STATS_READ_RESULTS buffer
// back to the guest's original view IDs while leaving every other byte untouched.
bool RestoreGuestViewIds(std::span<uint8_t> reply_bytes, std::span<const uint32_t> guest_view_ids);

// UTF-16 labels for difficulty sub-tabs (0=Normal, 1=Hard, 2=Very Hard, 3=Easy), World Ranking @Y hint,
// and offline Records Time Attack (Tag) sub-views (2=Overall Ranking, 3=Tag Team Ranking).
const char16_t* AllStagesDifficultyLabel(uint32_t subtab);
const char16_t* WorldRankingToggleHint(bool all_stages);
const char16_t* OfflineRecordsAllStagesLabel(uint32_t records_view);

// 1280x720 layout for the World Ranking @Y toggle pill, placed cleanly to the right of sub_823C52F8's
// native difficulty pill (which scales from 720x480 cx=149, cy=75, w=200, h=34 to x=[87.1, 442.7], y=[87.0, 138.0]).
struct TogglePillLayout {
  int16_t cx = 580;
  int16_t cy = 112;
  int16_t w = 224;
  int16_t h = 50;
};
inline constexpr TogglePillLayout kWorldRankingTogglePill{};

// 1280x720 layout for the Time Attack (Tag) Retail vs All Stages modal prompt.
// Accounts for sub_823DF010's 12 px 9-slice border inset on both the outer modal box and active row highlight box,
// and draws the '>' cursor at a smaller scale inside the highlight box so text never crowds the borders.
struct PromptLayout {
  int16_t outer_cx = 640;
  int16_t outer_cy = 360;
  int16_t outer_w = 840;
  int16_t outer_h = 396;

  float title_y = 212.0f;
  float title_scale = 0.84f;
  float title_max_w = 760.0f;

  int16_t row_box_w = 756;
  int16_t row_box_h = 92;
  int16_t row0_cy = 298;
  int16_t row1_cy = 404;

  float row_title_dy = -12.0f;
  float row_title_scale = 0.80f;
  float row_sub_dy = 16.0f;
  float row_sub_scale = 0.56f;
  float row_text_max_w = 640.0f;

  float cursor_x = 316.0f;
  float cursor_scale = 0.66f;

  float footer_y = 504.0f;
  float footer_scale = 0.74f;
  float footer_max_w = 720.0f;
};
inline constexpr PromptLayout kStageModePromptLayout{};

// Size of DOA4's guest stage lower-tier lookup table at 0x82C59D9C (0x33 entries: >=0 lower tier, -2 is lower, -1 none).
inline constexpr size_t kStageTierTableSize = 0x33u;

// Returns the lower-tier stage ID for an upper-tier stage using the guest 0x82C59D9C table, or nullopt if none.
std::optional<uint8_t> LowerTierStage(std::span<const int8_t> tier_table, uint8_t stage);

// Returns true if active_stage and slot_stage share the same stage sound bank (identical, or upper/lower tier pair).
bool SameStageAudioGroup(std::span<const int8_t> tier_table, uint8_t active_stage, uint8_t slot_stage);

// Separate offline PB leaderboard storage for Time Attack (Tag — All Stages).
// Contiguous DOA4 Time Attack (Tag) record block inside the save profile struct (*(uint32_t*)0x83035CC8):
//   +0x0CD4 .. +0x0E63 : 10 Overall Top 10 entries   (10 * 0x28 = 0x190)
//   +0x0E64 .. +0x192B : 69 Per-Character Top 3      (23 * 3 * 0x28 = 0xAC8)
//   +0x192C .. +0x1DDB : 30 Tag Pair Top 30 entries  (30 * 0x28 = 0x4B0)
// Total = 109 * 0x28 = 0x1108 (4360) bytes; initialized by sub_82305F70(base) at base + 0x0C58.
inline constexpr uint32_t kLocalTaTagBlockOffset = 0x0CD4u;
inline constexpr uint32_t kLocalTaTagInitOffset = 0x0C58u;
inline constexpr size_t kLocalTaTagBlockSize = 0x1108u;
inline constexpr size_t kLocalRecordsHeaderSize = 16u;
inline constexpr size_t kLocalRecordsFileSize = kLocalRecordsHeaderSize + kLocalTaTagBlockSize;
inline constexpr const char* kLocalRecordsFileName = "ta_tag_all_records.bin";

std::array<uint8_t, kLocalRecordsFileSize> EncodeLocalRecordsFile(std::span<const uint8_t, kLocalTaTagBlockSize> block);
bool DecodeLocalRecordsFile(std::span<const uint8_t> file_bytes, std::span<uint8_t, kLocalTaTagBlockSize> out_block);

void SetLocalRecordsDir(std::filesystem::path dir);
std::filesystem::path LocalRecordsPath();
bool LoadLocalRecordsFromDisk(std::span<uint8_t, kLocalTaTagBlockSize> out_block);
bool SaveLocalRecordsToDisk(std::span<const uint8_t, kLocalTaTagBlockSize> block);

// Offline local player name override (replaces SDK default "User" when DOA ONLINE is off).
inline constexpr size_t kMaxLocalPlayerNameLen = 15u;
inline constexpr uint32_t kGuestProfileSlot0SignedInAddr = 0x831B99D4u;
inline constexpr uint32_t kGuestProfileSlot0NameAddr = 0x831A90E0u;

bool IsValidLocalPlayerName(std::string_view name);
std::string EffectiveLocalPlayerName(std::string_view configured);
void EncodeUtf16BeName16(std::string_view name, std::span<uint8_t, 32> out);

void SetLocalPlayerName(std::string_view name);
std::string GetLocalPlayerName();

// Implemented in doa4_ta_tag_all_hooks.cpp (game runtime only; not linked by host tests).
void InstallLocalNameHook();
void ApplyLocalPlayerNameLive(std::string_view name);

}  // namespace doa4::ta_tag_all
