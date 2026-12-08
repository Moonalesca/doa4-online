// Time Attack (Tag) — All Stages pure core module: 16-stage pool, view-ID remap, prompt state,
// run/World Ranking lifecycle, X_USER_STATS_VIEW restoration, and native UI labels.
// Pure standard-library C++ (no rex/ or platform headers); covered by tests/host/ta_tag_all_host_test.cpp.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>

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

  void OnPromptConfirmed(bool all_stages);
  void OnMainMenuEnter();
  void OnSubMenuEnter();
  void OnSubMenuCommit(bool is_tag);
  void OnOnlineEntry();
  void OnWorldRankingEnter(uint32_t cat);
  void OnWorldRankingExit();
  bool ToggleWorldRankingAllStages();

  bool ShouldRemapStatsWrite() const;
  bool ShouldRemapStatsRead() const;
  bool ShouldRemapStatsEnum() const;
  bool ShouldShowAllStagesLabel() const;

  bool AllStagesRunActive() const { return all_stages_run; }
  bool InWorldRanking() const { return in_world_ranking; }
  uint32_t WorldRankingCat() const { return world_ranking_cat; }
  bool WorldRankingAllStages() const { return world_ranking_all_stages; }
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

bool ShouldRemapStatsWrite();
bool ShouldRemapStatsRead();
bool ShouldRemapStatsEnum();
bool ShouldShowAllStagesLabel();

bool AllStagesRunActive();
bool InWorldRanking();
uint32_t WorldRankingCat();
bool WorldRankingAllStages();
void ResetGlobalForTest();

// Overwrites dwViewId in each X_USER_STATS_VIEW entry of a big-endian X_USER_STATS_READ_RESULTS buffer
// back to the guest's original view IDs while leaving every other byte untouched.
bool RestoreGuestViewIds(std::span<uint8_t> reply_bytes, std::span<const uint32_t> guest_view_ids);

// UTF-16 labels for difficulty sub-tabs (0=Normal, 1=Hard, 2=Very Hard, 3=Easy) and World Ranking @Y hint.
const char16_t* AllStagesDifficultyLabel(uint32_t subtab);
const char16_t* WorldRankingToggleHint(bool all_stages);

// 1280x720 layout for the World Ranking @Y toggle pill, placed cleanly to the right of sub_823C52F8's
// native difficulty pill (which scales from 720x480 cx=149, cy=75, w=200, h=34 to x=[87.1, 442.7], y=[87.0, 138.0]).
struct TogglePillLayout {
  int16_t cx = 580;
  int16_t cy = 112;
  int16_t w = 224;
  int16_t h = 50;
};
inline constexpr TogglePillLayout kWorldRankingTogglePill{};

}  // namespace doa4::ta_tag_all
