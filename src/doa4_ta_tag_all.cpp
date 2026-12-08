// Time Attack (Tag) — All Stages pure core implementation (doa4_ta_tag_all.h).
#include "doa4_ta_tag_all.h"

#include <mutex>

namespace doa4::ta_tag_all {

namespace {

constexpr uint32_t kRetailEasy = 0x00000020u;
constexpr uint32_t kRetailNormal = 0x00000002u;
constexpr uint32_t kRetailHard = 0x00000021u;
constexpr uint32_t kRetailVeryHard = 0x00000022u;
constexpr uint32_t kWorldRankingTaTagCategory = 4u;

std::mutex g_mu;
ModeState g_mode;

uint32_t ReadBe32(std::span<const uint8_t> buf, size_t at) {
  return (static_cast<uint32_t>(buf[at]) << 24) | (static_cast<uint32_t>(buf[at + 1]) << 16) |
         (static_cast<uint32_t>(buf[at + 2]) << 8) | static_cast<uint32_t>(buf[at + 3]);
}

void WriteBe32(std::span<uint8_t> buf, size_t at, uint32_t v) {
  buf[at] = static_cast<uint8_t>(v >> 24);
  buf[at + 1] = static_cast<uint8_t>(v >> 16);
  buf[at + 2] = static_cast<uint8_t>(v >> 8);
  buf[at + 3] = static_cast<uint8_t>(v);
}

}  // namespace

std::optional<uint32_t> RetailToAllStagesView(uint32_t retail_view) {
  switch (retail_view) {
    case kRetailEasy:
      return kViewEasy;
    case kRetailNormal:
      return kViewNormal;
    case kRetailHard:
      return kViewHard;
    case kRetailVeryHard:
      return kViewVeryHard;
    default:
      return std::nullopt;
  }
}

std::optional<uint32_t> AllStagesToRetailView(uint32_t all_view) {
  switch (all_view) {
    case kViewEasy:
      return kRetailEasy;
    case kViewNormal:
      return kRetailNormal;
    case kViewHard:
      return kRetailHard;
    case kViewVeryHard:
      return kRetailVeryHard;
    default:
      return std::nullopt;
  }
}

uint32_t MaybeRemapView(uint32_t view, bool active) {
  if (!active) return view;
  if (const auto mapped = RetailToAllStagesView(view)) return *mapped;
  return view;
}

void PromptState::Open() {
  open = true;
  cursor = 0;
}

void PromptState::Close() { open = false; }

PromptAction PromptState::Step(bool up_edge, bool down_edge, bool confirm_edge, bool cancel_edge) {
  if (!open) return PromptAction::kNone;
  if (cancel_edge) {
    open = false;
    return PromptAction::kCancel;
  }
  if (confirm_edge) {
    open = false;
    return cursor == 1 ? PromptAction::kConfirmAllStages : PromptAction::kConfirmRetail;
  }
  if (up_edge != down_edge) {
    cursor ^= 1u;
    return PromptAction::kMoved;
  }
  return PromptAction::kNone;
}

void ModeState::OnPromptConfirmed(bool all_stages) { all_stages_run = all_stages; }

void ModeState::OnMainMenuEnter() {
  all_stages_run = false;
  in_world_ranking = false;
  world_ranking_cat = 0;
  world_ranking_all_stages = false;
}

void ModeState::OnSubMenuEnter() { all_stages_run = false; }

void ModeState::OnSubMenuCommit(bool is_tag) {
  if (!is_tag) all_stages_run = false;
}

void ModeState::OnOnlineEntry() {
  all_stages_run = false;
  in_world_ranking = false;
  world_ranking_cat = 0;
  world_ranking_all_stages = false;
}

void ModeState::OnWorldRankingEnter(uint32_t cat) {
  all_stages_run = false;
  in_world_ranking = true;
  world_ranking_cat = cat;
  world_ranking_all_stages = false;
}

void ModeState::OnWorldRankingExit() {
  in_world_ranking = false;
  world_ranking_all_stages = false;
}

bool ModeState::ToggleWorldRankingAllStages() {
  if (!in_world_ranking || world_ranking_cat != kWorldRankingTaTagCategory) return false;
  world_ranking_all_stages = !world_ranking_all_stages;
  return true;
}

bool ModeState::ShouldRemapStatsWrite() const { return all_stages_run; }

bool ModeState::ShouldRemapStatsRead() const {
  return in_world_ranking ? (world_ranking_cat == kWorldRankingTaTagCategory && world_ranking_all_stages)
                          : all_stages_run;
}

bool ModeState::ShouldRemapStatsEnum() const { return ShouldRemapStatsRead(); }

bool ModeState::ShouldShowAllStagesLabel() const { return ShouldRemapStatsEnum(); }

void OnPromptConfirmed(bool all_stages) {
  std::lock_guard<std::mutex> lock(g_mu);
  g_mode.OnPromptConfirmed(all_stages);
}

void OnMainMenuEnter() {
  std::lock_guard<std::mutex> lock(g_mu);
  g_mode.OnMainMenuEnter();
}

void OnSubMenuEnter() {
  std::lock_guard<std::mutex> lock(g_mu);
  g_mode.OnSubMenuEnter();
}

void OnSubMenuCommit(bool is_tag) {
  std::lock_guard<std::mutex> lock(g_mu);
  g_mode.OnSubMenuCommit(is_tag);
}

void OnOnlineEntry() {
  std::lock_guard<std::mutex> lock(g_mu);
  g_mode.OnOnlineEntry();
}

void OnWorldRankingEnter(uint32_t cat) {
  std::lock_guard<std::mutex> lock(g_mu);
  g_mode.OnWorldRankingEnter(cat);
}

void OnWorldRankingExit() {
  std::lock_guard<std::mutex> lock(g_mu);
  g_mode.OnWorldRankingExit();
}

bool ToggleWorldRankingAllStages() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.ToggleWorldRankingAllStages();
}

bool ShouldRemapStatsWrite() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.ShouldRemapStatsWrite();
}

bool ShouldRemapStatsRead() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.ShouldRemapStatsRead();
}

bool ShouldRemapStatsEnum() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.ShouldRemapStatsEnum();
}

bool ShouldShowAllStagesLabel() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.ShouldShowAllStagesLabel();
}

bool AllStagesRunActive() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.AllStagesRunActive();
}

bool InWorldRanking() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.InWorldRanking();
}

uint32_t WorldRankingCat() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.WorldRankingCat();
}

bool WorldRankingAllStages() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.WorldRankingAllStages();
}

void ResetGlobalForTest() {
  std::lock_guard<std::mutex> lock(g_mu);
  g_mode = ModeState{};
}

bool RestoreGuestViewIds(std::span<uint8_t> reply_bytes, std::span<const uint32_t> guest_view_ids) {
  constexpr size_t kResultsHeaderSize = 8;
  constexpr size_t kViewEntrySize = 16;
  if (reply_bytes.size() < kResultsHeaderSize) return false;
  const uint32_t num_views = ReadBe32(reply_bytes, 0);
  if (num_views > guest_view_ids.size()) return false;
  if (reply_bytes.size() < kResultsHeaderSize + static_cast<size_t>(num_views) * kViewEntrySize) return false;
  for (uint32_t v = 0; v < num_views; ++v) {
    WriteBe32(reply_bytes, kResultsHeaderSize + static_cast<size_t>(v) * kViewEntrySize, guest_view_ids[v]);
  }
  return true;
}

const char16_t* AllStagesDifficultyLabel(uint32_t subtab) {
  switch (subtab) {
    case 0:
      return u"Normal (All)";
    case 1:
      return u"Hard (All)";
    case 2:
      return u"Very Hard (All)";
    case 3:
      return u"Easy (All)";
    default:
      return nullptr;
  }
}

const char16_t* WorldRankingToggleHint(bool all_stages) {
  return all_stages ? u"@Y  Retail Stages" : u"@Y  All Stages";
}

std::optional<uint8_t> LowerTierStage(std::span<const int8_t> tier_table, uint8_t stage) {
  if (stage >= tier_table.size()) return std::nullopt;
  const int8_t lower = tier_table[stage];
  if (lower < 0) return std::nullopt;
  return static_cast<uint8_t>(lower);
}

bool SameStageAudioGroup(std::span<const int8_t> tier_table, uint8_t active_stage, uint8_t slot_stage) {
  if (active_stage == slot_stage) return true;
  if (const auto lower = LowerTierStage(tier_table, active_stage); lower && *lower == slot_stage) return true;
  if (const auto lower = LowerTierStage(tier_table, slot_stage); lower && *lower == active_stage) return true;
  return false;
}

}  // namespace doa4::ta_tag_all
