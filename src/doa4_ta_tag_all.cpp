// Time Attack (Tag) — All Stages pure core implementation (doa4_ta_tag_all.h).
#include "doa4_ta_tag_all.h"

#include <cstring>
#include <fstream>
#include <mutex>
#include <vector>

namespace doa4::ta_tag_all {

namespace {

constexpr uint32_t kRetailEasy = 0x00000020u;
constexpr uint32_t kRetailNormal = 0x00000002u;
constexpr uint32_t kRetailHard = 0x00000021u;
constexpr uint32_t kRetailVeryHard = 0x00000022u;
constexpr uint32_t kWorldRankingTaTagCategory = 4u;
constexpr uint8_t kLocalRecordsMagic[8] = {'D', 'O', 'A', '4', 'T', 'A', 'A', '1'};
constexpr uint32_t kLocalRecordsVersion = 1u;

std::mutex g_mu;
ModeState g_mode;
std::filesystem::path g_local_records_dir;
std::string g_local_player_name;

uint32_t ReadLe32(std::span<const uint8_t> buf, size_t at) {
  return static_cast<uint32_t>(buf[at]) | (static_cast<uint32_t>(buf[at + 1]) << 8) |
         (static_cast<uint32_t>(buf[at + 2]) << 16) | (static_cast<uint32_t>(buf[at + 3]) << 24);
}

void WriteLe32(std::span<uint8_t> buf, size_t at, uint32_t v) {
  buf[at] = static_cast<uint8_t>(v & 0xFFu);
  buf[at + 1] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  buf[at + 2] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  buf[at + 3] = static_cast<uint8_t>((v >> 24) & 0xFFu);
}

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
  offline_records_all_stages = false;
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
  offline_records_all_stages = false;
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

void ModeState::OnOfflineRecordsEnter() { offline_records_all_stages = false; }

bool ModeState::ToggleOfflineRecordsAllStages() {
  offline_records_all_stages = !offline_records_all_stages;
  return offline_records_all_stages;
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

void OnOfflineRecordsEnter() {
  std::lock_guard<std::mutex> lock(g_mu);
  g_mode.OnOfflineRecordsEnter();
}

bool ToggleOfflineRecordsAllStages() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.ToggleOfflineRecordsAllStages();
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

bool OfflineRecordsAllStages() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_mode.OfflineRecordsAllStages();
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

const char16_t* OfflineRecordsAllStagesLabel(uint32_t records_view) {
  switch (records_view) {
    case 2u:
      return u"Overall (All)";
    case 3u:
      return u"Tag Team (All)";
    default:
      return nullptr;
  }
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

std::array<uint8_t, kLocalRecordsFileSize> EncodeLocalRecordsFile(
    std::span<const uint8_t, kLocalTaTagBlockSize> block) {
  std::array<uint8_t, kLocalRecordsFileSize> out{};
  std::memcpy(out.data(), kLocalRecordsMagic, sizeof(kLocalRecordsMagic));
  WriteLe32(out, 8u, kLocalRecordsVersion);
  WriteLe32(out, 12u, static_cast<uint32_t>(kLocalTaTagBlockSize));
  std::memcpy(out.data() + kLocalRecordsHeaderSize, block.data(), kLocalTaTagBlockSize);
  return out;
}

bool DecodeLocalRecordsFile(std::span<const uint8_t> file_bytes, std::span<uint8_t, kLocalTaTagBlockSize> out_block) {
  if (file_bytes.size() != kLocalRecordsFileSize) return false;
  if (std::memcmp(file_bytes.data(), kLocalRecordsMagic, sizeof(kLocalRecordsMagic)) != 0) return false;
  if (ReadLe32(file_bytes, 8u) != kLocalRecordsVersion) return false;
  if (ReadLe32(file_bytes, 12u) != static_cast<uint32_t>(kLocalTaTagBlockSize)) return false;
  std::memcpy(out_block.data(), file_bytes.data() + kLocalRecordsHeaderSize, kLocalTaTagBlockSize);
  return true;
}

void SetLocalRecordsDir(std::filesystem::path dir) {
  std::lock_guard<std::mutex> lock(g_mu);
  g_local_records_dir = std::move(dir);
}

std::filesystem::path LocalRecordsPath() {
  std::lock_guard<std::mutex> lock(g_mu);
  if (g_local_records_dir.empty()) return {};
  return g_local_records_dir / kLocalRecordsFileName;
}

bool LoadLocalRecordsFromDisk(std::span<uint8_t, kLocalTaTagBlockSize> out_block) {
  const std::filesystem::path path = LocalRecordsPath();
  if (path.empty()) return false;
  std::ifstream in(path, std::ios::binary | std::ios::ate);
  if (!in.is_open()) return false;
  const std::streampos end = in.tellg();
  if (end != static_cast<std::streampos>(kLocalRecordsFileSize)) return false;
  in.seekg(0, std::ios::beg);
  std::array<uint8_t, kLocalRecordsFileSize> raw{};
  in.read(reinterpret_cast<char*>(raw.data()), static_cast<std::streamsize>(raw.size()));
  if (!in || in.gcount() != static_cast<std::streamsize>(raw.size())) return false;
  return DecodeLocalRecordsFile(raw, out_block);
}

bool SaveLocalRecordsToDisk(std::span<const uint8_t, kLocalTaTagBlockSize> block) {
  const std::filesystem::path path = LocalRecordsPath();
  if (path.empty()) return false;
  std::error_code ec;
  std::filesystem::create_directories(path.parent_path(), ec);
  if (ec) return false;

  const auto encoded = EncodeLocalRecordsFile(block);
  std::filesystem::path tmp = path;
  tmp += ".tmp";
  {
    std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;
    out.write(reinterpret_cast<const char*>(encoded.data()), static_cast<std::streamsize>(encoded.size()));
    out.flush();
    if (!out.good()) {
      out.close();
      std::filesystem::remove(tmp, ec);
      return false;
    }
  }
  std::filesystem::rename(tmp, path, ec);
  if (ec) {
    // Windows rename may fail if destination exists on some filesystems; replace via remove + rename.
    std::error_code rm_ec;
    std::filesystem::remove(path, rm_ec);
    ec.clear();
    std::filesystem::rename(tmp, path, ec);
    if (ec) {
      std::filesystem::remove(tmp, rm_ec);
      return false;
    }
  }
  return true;
}

bool IsValidLocalPlayerName(std::string_view name) {
  if (name.empty()) return true;
  if (name.size() > kMaxLocalPlayerNameLen) return false;
  if (name.front() == ' ' || name.back() == ' ') return false;
  bool prev_space = false;
  for (unsigned char ch : name) {
    const bool is_alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
    const bool is_digit = (ch >= '0' && ch <= '9');
    const bool is_extra = (ch == ' ' || ch == '-' || ch == '_' || ch == '.');
    if (!is_alpha && !is_digit && !is_extra) return false;
    if (ch == ' ') {
      if (prev_space) return false;
      prev_space = true;
    } else {
      prev_space = false;
    }
  }
  return true;
}

std::string EffectiveLocalPlayerName(std::string_view configured) {
  if (!configured.empty() && IsValidLocalPlayerName(configured)) {
    return std::string(configured);
  }
  return "User";
}

void EncodeUtf16BeName16(std::string_view name, std::span<uint8_t, 32> out) {
  std::memset(out.data(), 0, out.size());
  const size_t n = name.size() < kMaxLocalPlayerNameLen ? name.size() : kMaxLocalPlayerNameLen;
  for (size_t i = 0; i < n; ++i) {
    out[i * 2u] = 0u;
    out[i * 2u + 1u] = static_cast<uint8_t>(name[i]);
  }
}

void SetLocalPlayerName(std::string_view name) {
  std::lock_guard<std::mutex> lock(g_mu);
  if (!name.empty() && IsValidLocalPlayerName(name)) {
    g_local_player_name.assign(name.data(), name.size());
  } else {
    g_local_player_name.clear();
  }
}

std::string GetLocalPlayerName() {
  std::lock_guard<std::mutex> lock(g_mu);
  return g_local_player_name;
}

}  // namespace doa4::ta_tag_all
