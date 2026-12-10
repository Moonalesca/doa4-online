// Host unit tests for Time Attack (Tag) — All Stages pure core module (src/doa4_ta_tag_all.h/.cpp).
#include "../../src/doa4_ta_tag_all.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <set>
#include <string>
#include <vector>

namespace ta = doa4::ta_tag_all;

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(expr) Check(static_cast<bool>(expr), #expr, __LINE__)

void PutBe32(std::vector<uint8_t>& buf, size_t at, uint32_t v) {
  buf[at] = static_cast<uint8_t>(v >> 24);
  buf[at + 1] = static_cast<uint8_t>(v >> 16);
  buf[at + 2] = static_cast<uint8_t>(v >> 8);
  buf[at + 3] = static_cast<uint8_t>(v);
}

uint32_t GetBe32(const std::vector<uint8_t>& buf, size_t at) {
  return (static_cast<uint32_t>(buf[at]) << 24) | (static_cast<uint32_t>(buf[at + 1]) << 16) |
         (static_cast<uint32_t>(buf[at + 2]) << 8) | static_cast<uint32_t>(buf[at + 3]);
}

void TestStagePool() {
  CHECK(ta::kAllStagesPool.size() == 17);
  CHECK(ta::kAllStagesPool[16] == 0xFFu);

  std::set<uint8_t> seen;
  for (size_t i = 0; i < 16; ++i) {
    const uint8_t id = ta::kAllStagesPool[i];
    CHECK(id != 0xFFu);
    CHECK(seen.insert(id).second);
  }
  CHECK(seen.size() == 16);

  // All 3 retail Tag stages
  for (uint8_t id : {uint8_t{0x14}, uint8_t{0x24}, uint8_t{0x25}}) {
    CHECK(seen.count(id) == 1);
  }
  // All 12 Time Attack Single stages
  for (uint8_t id : {uint8_t{0x0A}, uint8_t{0x0D}, uint8_t{0x0E}, uint8_t{0x0F}, uint8_t{0x10}, uint8_t{0x11},
                     uint8_t{0x14}, uint8_t{0x15}, uint8_t{0x18}, uint8_t{0x1A}, uint8_t{0x24}, uint8_t{0x25}}) {
    CHECK(seen.count(id) == 1);
  }
  // All 4 extra Versus stages (Biolab Core, Nassau Station, Tatami, Kyoto in Bloom Night)
  for (uint8_t id : {uint8_t{0x0C}, uint8_t{0x13}, uint8_t{0x17}, uint8_t{0x1F}}) {
    CHECK(seen.count(id) == 1);
  }
}

void TestViewMapping() {
  CHECK(ta::kViewEasy == 0x00000030u);
  CHECK(ta::kViewNormal == 0x00000031u);
  CHECK(ta::kViewHard == 0x00000032u);
  CHECK(ta::kViewVeryHard == 0x00000033u);

  CHECK(ta::RetailToAllStagesView(0x20u) == ta::kViewEasy);
  CHECK(ta::RetailToAllStagesView(0x02u) == ta::kViewNormal);
  CHECK(ta::RetailToAllStagesView(0x21u) == ta::kViewHard);
  CHECK(ta::RetailToAllStagesView(0x22u) == ta::kViewVeryHard);

  CHECK(ta::AllStagesToRetailView(ta::kViewEasy) == 0x20u);
  CHECK(ta::AllStagesToRetailView(ta::kViewNormal) == 0x02u);
  CHECK(ta::AllStagesToRetailView(ta::kViewHard) == 0x21u);
  CHECK(ta::AllStagesToRetailView(ta::kViewVeryHard) == 0x22u);

  // Inactive remap leaves every view unchanged
  for (uint32_t v : {0x20u, 0x02u, 0x21u, 0x22u, 0x01u, 0x0Du, 0x0Fu}) {
    CHECK(ta::MaybeRemapView(v, false) == v);
  }
  // Active remap transforms only retail Time Attack Tag views
  CHECK(ta::MaybeRemapView(0x20u, true) == ta::kViewEasy);
  CHECK(ta::MaybeRemapView(0x02u, true) == ta::kViewNormal);
  CHECK(ta::MaybeRemapView(0x21u, true) == ta::kViewHard);
  CHECK(ta::MaybeRemapView(0x22u, true) == ta::kViewVeryHard);

  // Strict allowlist: unrelated views (Single TA, Survival, GP, Reliability, vote totals, custom views) never remap
  for (uint32_t v : {0x00u, 0x01u, 0x03u, 0x07u, 0x08u, 0x0Cu, 0x0Du, 0x0Fu, 0x12u, 0x1Bu, 0x23u, 0x30u, 0x31u}) {
    CHECK(!ta::RetailToAllStagesView(v).has_value());
    CHECK(ta::MaybeRemapView(v, true) == v);
  }
  for (uint32_t v : {0x00u, 0x02u, 0x20u, 0x21u, 0x22u, 0x2Fu, 0x34u}) {
    CHECK(!ta::AllStagesToRetailView(v).has_value());
  }
}

void TestPromptState() {
  ta::PromptState p;
  CHECK(!p.open);
  CHECK(p.cursor == 0);
  // Closed prompt ignores all inputs
  CHECK(p.Step(true, false, true, true) == ta::PromptAction::kNone);
  CHECK(!p.open);

  // Open defaults to Retail Stages (cursor 0)
  p.Open();
  CHECK(p.open);
  CHECK(p.cursor == 0);

  // No input -> kNone
  CHECK(p.Step(false, false, false, false) == ta::PromptAction::kNone);
  CHECK(p.open && p.cursor == 0);

  // Simultaneous up & down -> no move
  CHECK(p.Step(true, true, false, false) == ta::PromptAction::kNone);
  CHECK(p.open && p.cursor == 0);

  // Down moves 0 -> 1, Down again wraps 1 -> 0, Up moves 0 -> 1
  CHECK(p.Step(false, true, false, false) == ta::PromptAction::kMoved);
  CHECK(p.cursor == 1);
  CHECK(p.Step(false, true, false, false) == ta::PromptAction::kMoved);
  CHECK(p.cursor == 0);
  CHECK(p.Step(true, false, false, false) == ta::PromptAction::kMoved);
  CHECK(p.cursor == 1);

  // Confirm on cursor 1 -> All Stages and closes
  CHECK(p.Step(false, false, true, false) == ta::PromptAction::kConfirmAllStages);
  CHECK(!p.open);
  // Further input after close -> kNone
  CHECK(p.Step(false, false, true, false) == ta::PromptAction::kNone);

  // Reopen resets cursor to 0; Confirm -> Retail
  p.Open();
  CHECK(p.open && p.cursor == 0);
  CHECK(p.Step(false, false, true, false) == ta::PromptAction::kConfirmRetail);
  CHECK(!p.open);

  // Cancel takes precedence over confirm when both pressed
  p.Open();
  CHECK(p.Step(false, true, false, false) == ta::PromptAction::kMoved);
  CHECK(p.Step(false, false, true, true) == ta::PromptAction::kCancel);
  CHECK(!p.open);

  // Close() resets open without returning an action
  p.Open();
  p.Close();
  CHECK(!p.open);
}

void TestModeStateLifecycle() {
  ta::ModeState m;
  CHECK(!m.AllStagesRunActive());
  CHECK(!m.InWorldRanking());
  CHECK(!m.ShouldRemapStatsWrite());
  CHECK(!m.ShouldRemapStatsRead());
  CHECK(!m.ShouldRemapStatsEnum());
  CHECK(!m.ShouldShowAllStagesLabel());

  // Confirm All Stages -> active for write, read, enum, label, and survives commit(is_tag=true) + retries
  m.OnPromptConfirmed(true);
  CHECK(m.AllStagesRunActive());
  m.OnSubMenuCommit(true);
  CHECK(m.AllStagesRunActive());
  CHECK(m.ShouldRemapStatsWrite());
  CHECK(m.ShouldRemapStatsRead());
  CHECK(m.ShouldRemapStatsEnum());
  CHECK(m.ShouldShowAllStagesLabel());

  // Single Battle commit clears all_stages_run
  m.OnSubMenuCommit(false);
  CHECK(!m.AllStagesRunActive());
  CHECK(!m.ShouldRemapStatsWrite());

  // Backing out from Character Select to Page 1 clears all_stages_run
  m.OnPromptConfirmed(true);
  CHECK(m.AllStagesRunActive());
  m.OnSubMenuEnter();
  CHECK(!m.AllStagesRunActive());

  // Main menu and DOA Online entry clear all flags
  m.OnPromptConfirmed(true);
  m.OnMainMenuEnter();
  CHECK(!m.AllStagesRunActive() && !m.InWorldRanking() && !m.WorldRankingAllStages());

  // World Ranking Cat 4 (Time Attack Tag): Y toggles read, enum, and label — never write!
  m.OnPromptConfirmed(true);
  m.OnWorldRankingEnter(4);
  CHECK(!m.AllStagesRunActive());
  CHECK(m.InWorldRanking() && m.WorldRankingCat() == 4 && !m.WorldRankingAllStages());
  CHECK(!m.ShouldRemapStatsRead() && !m.ShouldRemapStatsEnum() && !m.ShouldShowAllStagesLabel());
  CHECK(!m.ShouldRemapStatsWrite());

  CHECK(m.ToggleWorldRankingAllStages());
  CHECK(m.WorldRankingAllStages());
  CHECK(m.ShouldRemapStatsRead());
  CHECK(m.ShouldRemapStatsEnum());
  CHECK(m.ShouldShowAllStagesLabel());
  CHECK(!m.ShouldRemapStatsWrite());

  // Toggle back to Retail
  CHECK(m.ToggleWorldRankingAllStages());
  CHECK(!m.WorldRankingAllStages());
  CHECK(!m.ShouldRemapStatsRead() && !m.ShouldRemapStatsEnum() && !m.ShouldShowAllStagesLabel());

  // World Ranking non-Tag categories ignore ToggleWorldRankingAllStages
  m.OnWorldRankingEnter(3);  // Time Attack Single
  CHECK(!m.ToggleWorldRankingAllStages());
  CHECK(!m.ShouldRemapStatsRead() && !m.ShouldRemapStatsEnum());

  m.OnWorldRankingEnter(0);  // Grade Points
  CHECK(!m.ToggleWorldRankingAllStages());

  // Exit World Ranking clears in_world_ranking & world_ranking_all_stages
  m.OnWorldRankingEnter(4);
  CHECK(m.ToggleWorldRankingAllStages());
  m.OnWorldRankingExit();
  CHECK(!m.InWorldRanking() && !m.WorldRankingAllStages());
  CHECK(!m.ToggleWorldRankingAllStages());

  // Online entry clears everything
  m.OnWorldRankingEnter(4);
  CHECK(m.ToggleWorldRankingAllStages());
  m.OnOnlineEntry();
  CHECK(!m.InWorldRanking() && !m.WorldRankingAllStages() && !m.AllStagesRunActive());

  // Global wrappers smoke test
  ta::ResetGlobalForTest();
  ta::OnPromptConfirmed(true);
  CHECK(ta::AllStagesRunActive() && ta::ShouldRemapStatsWrite());
  ta::OnWorldRankingEnter(4);
  CHECK(!ta::AllStagesRunActive() && ta::InWorldRanking());
  CHECK(ta::ToggleWorldRankingAllStages());
  CHECK(ta::ShouldRemapStatsRead() && ta::ShouldRemapStatsEnum() && ta::ShouldShowAllStagesLabel());
  ta::OnWorldRankingExit();
  CHECK(!ta::InWorldRanking() && !ta::ShouldRemapStatsEnum());
  ta::ResetGlobalForTest();
}

void TestRestoreGuestViewIds() {
  // Single view buffer (8-byte header + 16-byte view + 48-byte row payload)
  std::vector<uint8_t> buf(8 + 16 + 48, 0xAA);
  PutBe32(buf, 0, 1);          // num_views = 1
  PutBe32(buf, 4, 0x40000008); // views_ptr
  PutBe32(buf, 8, 0x00000031); // dwViewId = wire view Normal (All)
  PutBe32(buf, 12, 42);        // total_view_rows
  PutBe32(buf, 16, 1);         // num_rows
  PutBe32(buf, 20, 0x40000018);// rows_ptr
  const std::vector<uint8_t> before = buf;

  const std::array<uint32_t, 1> guest = {0x00000002u};
  CHECK(ta::RestoreGuestViewIds(buf, guest));
  CHECK(GetBe32(buf, 8) == 0x00000002u);
  // Every other byte untouched
  CHECK(GetBe32(buf, 0) == 1);
  CHECK(GetBe32(buf, 4) == 0x40000008u);
  CHECK(GetBe32(buf, 12) == 42);
  CHECK(GetBe32(buf, 16) == 1);
  CHECK(GetBe32(buf, 20) == 0x40000018u);
  for (size_t i = 24; i < buf.size(); ++i) CHECK(buf[i] == 0xAAu);

  // Two-view buffer
  std::vector<uint8_t> buf2(8 + 32 + 16, 0x55);
  PutBe32(buf2, 0, 2);
  PutBe32(buf2, 8, 0x31u);
  PutBe32(buf2, 24, 0x32u);
  const std::array<uint32_t, 2> guest2 = {0x02u, 0x21u};
  CHECK(ta::RestoreGuestViewIds(buf2, guest2));
  CHECK(GetBe32(buf2, 8) == 0x02u);
  CHECK(GetBe32(buf2, 24) == 0x21u);
  CHECK(buf2[40] == 0x55u);

  // Error cases: buffer too short for header, too short for views, or guest list too short -> false, unmodified
  std::vector<uint8_t> tiny(4, 0x11);
  CHECK(!ta::RestoreGuestViewIds(tiny, guest));
  CHECK(tiny[0] == 0x11u);

  std::vector<uint8_t> short_views(8 + 12, 0x22);
  PutBe32(short_views, 0, 1);
  CHECK(!ta::RestoreGuestViewIds(short_views, guest));
  CHECK(GetBe32(short_views, 8) == 0x22222222u);

  std::vector<uint8_t> mismatch(8 + 32, 0x33);
  PutBe32(mismatch, 0, 2);
  PutBe32(mismatch, 8, 0x31u);
  CHECK(!ta::RestoreGuestViewIds(mismatch, guest));  // only 1 guest id for 2 views
  CHECK(GetBe32(mismatch, 8) == 0x31u);
}

void TestLabels() {
  CHECK(std::u16string(ta::AllStagesDifficultyLabel(0)) == u"Normal (All)");
  CHECK(std::u16string(ta::AllStagesDifficultyLabel(1)) == u"Hard (All)");
  CHECK(std::u16string(ta::AllStagesDifficultyLabel(2)) == u"Very Hard (All)");
  CHECK(std::u16string(ta::AllStagesDifficultyLabel(3)) == u"Easy (All)");
  CHECK(ta::AllStagesDifficultyLabel(4) == nullptr);
  CHECK(ta::AllStagesDifficultyLabel(99) == nullptr);

  CHECK(std::u16string(ta::WorldRankingToggleHint(false)) == u"@Y  All Stages");
  CHECK(std::u16string(ta::WorldRankingToggleHint(true)) == u"@Y  Retail Stages");
}

void TestWorldRankingTogglePillLayout() {
  // Native difficulty pill in sub_823C52F8 is cx=149, cy=75, w=200, h=34 in 720x480 virtual space,
  // which scales to x=[87.1, 442.7] px, y=[87.0, 138.0] px in 1280x720.
  const auto& pill = ta::kWorldRankingTogglePill;
  const int left = pill.cx - pill.w / 2;
  const int right = pill.cx + pill.w / 2;
  const int top = pill.cy - pill.h / 2;
  const int bottom = pill.cy + pill.h / 2;
  CHECK(left >= 463);   // >= 20 px clear of native difficulty pill right edge (442.7 px)
  CHECK(right <= 900);  // well clear of right-side ranking total counter
  CHECK(top >= 85 && bottom <= 140);
  CHECK(pill.w >= 200 && pill.h >= 38);
}

void TestStageModePromptLayout() {
  // sub_823DF010 draws a 9-slice DOA4 frame with a 12 px border inset on all 4 sides.
  // sub_823BB568 font 0 glyph base height is 32 px (16 * scale above/below center).
  constexpr float kBorder = 12.0f;
  constexpr float kGlyphBaseH = 32.0f;
  constexpr float kGlyphBaseW = 19.0f;
  const auto& l = ta::kStageModePromptLayout;

  const float outer_top = float(l.outer_cy) - float(l.outer_h) * 0.5f;
  const float outer_bottom = float(l.outer_cy) + float(l.outer_h) * 0.5f;
  const float outer_inner_top = outer_top + kBorder;
  const float outer_inner_bottom = outer_bottom - kBorder;

  // Title and footer sit comfortably inside the outer box's 12 px borders.
  const float title_top = l.title_y - 0.5f * kGlyphBaseH * l.title_scale;
  const float title_bottom = l.title_y + 0.5f * kGlyphBaseH * l.title_scale;
  CHECK(title_top >= outer_inner_top + 20.0f);

  const float footer_top = l.footer_y - 0.5f * kGlyphBaseH * l.footer_scale;
  const float footer_bottom = l.footer_y + 0.5f * kGlyphBaseH * l.footer_scale;
  CHECK(footer_bottom <= outer_inner_bottom - 20.0f);

  // Row highlight boxes sit cleanly between title and footer without overlapping each other.
  const float row0_top = float(l.row0_cy) - float(l.row_box_h) * 0.5f;
  const float row0_bottom = float(l.row0_cy) + float(l.row_box_h) * 0.5f;
  const float row1_top = float(l.row1_cy) - float(l.row_box_h) * 0.5f;
  const float row1_bottom = float(l.row1_cy) + float(l.row_box_h) * 0.5f;
  CHECK(row0_top >= title_bottom + 16.0f);
  CHECK(row1_top >= row0_bottom + 10.0f);
  CHECK(footer_top >= row1_bottom + 20.0f);

  // Both lines of row text fit cleanly inside each highlight box's 12 px top/bottom borders.
  const float row_inner_half = float(l.row_box_h) * 0.5f - kBorder;
  const float row_title_top_rel = float(l.row_title_dy) - 0.5f * kGlyphBaseH * l.row_title_scale;
  const float row_title_bot_rel = float(l.row_title_dy) + 0.5f * kGlyphBaseH * l.row_title_scale;
  const float row_sub_top_rel = float(l.row_sub_dy) - 0.5f * kGlyphBaseH * l.row_sub_scale;
  const float row_sub_bot_rel = float(l.row_sub_dy) + 0.5f * kGlyphBaseH * l.row_sub_scale;
  CHECK(row_title_top_rel >= -row_inner_half + 8.0f);
  CHECK(row_sub_top_rel >= row_title_bot_rel + 4.0f);
  CHECK(row_sub_bot_rel <= row_inner_half - 8.0f);

  // '>' cursor is smaller than the row title and sits well inside the highlight box borders.
  CHECK(l.cursor_scale > 0.4f && l.cursor_scale < l.row_title_scale);
  const float cursor_half_h = 0.5f * kGlyphBaseH * l.cursor_scale;
  const float cursor_half_w = 0.5f * kGlyphBaseW * l.cursor_scale;
  const float row_inner_left = float(l.outer_cx) - float(l.row_box_w) * 0.5f + kBorder;
  const float row_inner_right = float(l.outer_cx) + float(l.row_box_w) * 0.5f - kBorder;
  CHECK(cursor_half_h <= row_inner_half - 16.0f);
  CHECK(l.cursor_x - cursor_half_w >= row_inner_left + 16.0f);
  CHECK(l.cursor_x + cursor_half_w <= row_inner_right - 16.0f);
}

void TestMultiTierStageAudioGroup() {
  std::array<int8_t, ta::kStageTierTableSize> table{};
  table.fill(-1);
  // Retail multi-tier pairs in 0x82C59D9C: Seaside Market, Ninja Hideout, Temple on the Mountain.
  table[0x0E] = 0x16;
  table[0x16] = -2;
  table[0x0F] = 0x1D;
  table[0x1D] = -2;
  table[0x10] = 0x1E;
  table[0x1E] = -2;

  CHECK(ta::LowerTierStage(table, 0x0E) == 0x16u);
  CHECK(ta::LowerTierStage(table, 0x0F) == 0x1Du);
  CHECK(ta::LowerTierStage(table, 0x10) == 0x1Eu);
  CHECK(!ta::LowerTierStage(table, 0x16).has_value());
  CHECK(!ta::LowerTierStage(table, 0x14).has_value());
  CHECK(!ta::LowerTierStage(table, 0xFF).has_value());

  // Identical stages always match.
  CHECK(ta::SameStageAudioGroup(table, 0x14, 0x14));
  CHECK(ta::SameStageAudioGroup(table, 0x0E, 0x0E));
  CHECK(ta::SameStageAudioGroup(table, 0x16, 0x16));

  // Upper/lower tier pairs match in both directions so falling to a lower tier never evicts Slot 6.
  CHECK(ta::SameStageAudioGroup(table, 0x16, 0x0E));
  CHECK(ta::SameStageAudioGroup(table, 0x0E, 0x16));
  CHECK(ta::SameStageAudioGroup(table, 0x1D, 0x0F));
  CHECK(ta::SameStageAudioGroup(table, 0x0F, 0x1D));
  CHECK(ta::SameStageAudioGroup(table, 0x1E, 0x10));
  CHECK(ta::SameStageAudioGroup(table, 0x10, 0x1E));

  // Distinct stages and cross-pair combinations do not match.
  CHECK(!ta::SameStageAudioGroup(table, 0x16, 0x0F));
  CHECK(!ta::SameStageAudioGroup(table, 0x16, 0x1D));
  CHECK(!ta::SameStageAudioGroup(table, 0x14, 0x24));
  CHECK(!ta::SameStageAudioGroup(table, 0xFF, 0x0E));
  CHECK(!ta::SameStageAudioGroup(table, 0x0E, 0xFF));
}

void TestLocalRecordsCodecAndDisk() {
  static_assert(ta::kLocalTaTagBlockOffset == 0x0CD4u);
  static_assert(ta::kLocalTaTagBlockSize == 0x1108u);
  static_assert(ta::kLocalRecordsFileSize == 16u + 0x1108u);

  std::array<uint8_t, ta::kLocalTaTagBlockSize> block{};
  for (size_t i = 0; i < block.size(); ++i) {
    block[i] = static_cast<uint8_t>((i * 37u + 13u) & 0xFFu);
  }

  const auto encoded = ta::EncodeLocalRecordsFile(block);
  CHECK(encoded.size() == ta::kLocalRecordsFileSize);
  CHECK(encoded[0] == 'D' && encoded[1] == 'O' && encoded[2] == 'A' && encoded[3] == '4');
  CHECK(encoded[4] == 'T' && encoded[5] == 'A' && encoded[6] == 'A' && encoded[7] == '1');

  std::array<uint8_t, ta::kLocalTaTagBlockSize> decoded{};
  CHECK(ta::DecodeLocalRecordsFile(encoded, decoded));
  CHECK(decoded == block);

  // Corrupt magic / version / payload size / truncated buffer must fail and leave out_block untouched.
  std::array<uint8_t, ta::kLocalTaTagBlockSize> sentinel{};
  sentinel.fill(0x5Au);

  auto bad_magic = encoded;
  bad_magic[7] = '2';
  CHECK(!ta::DecodeLocalRecordsFile(bad_magic, sentinel));
  CHECK(sentinel[0] == 0x5Au && sentinel.back() == 0x5Au);

  auto bad_ver = encoded;
  bad_ver[8] = 2u;
  CHECK(!ta::DecodeLocalRecordsFile(bad_ver, sentinel));
  CHECK(sentinel[0] == 0x5Au);

  auto bad_len = encoded;
  bad_len[12] ^= 1u;
  CHECK(!ta::DecodeLocalRecordsFile(bad_len, sentinel));
  CHECK(sentinel[0] == 0x5Au);

  CHECK(!ta::DecodeLocalRecordsFile(std::span<const uint8_t>(encoded.data(), encoded.size() - 1), sentinel));
  CHECK(sentinel[0] == 0x5Au);

  // Disk persistence round-trip in an isolated temp directory.
  namespace fs = std::filesystem;
  std::error_code ec;
  const fs::path tmp_dir = fs::temp_directory_path(ec) / "doa4_ta_tag_all_host_test_records";
  fs::remove_all(tmp_dir, ec);
  fs::create_directories(tmp_dir, ec);

  ta::SetLocalRecordsDir(tmp_dir);
  CHECK(ta::LocalRecordsPath() == tmp_dir / "ta_tag_all_records.bin");

  std::array<uint8_t, ta::kLocalTaTagBlockSize> loaded{};
  loaded.fill(0xEEu);
  CHECK(!ta::LoadLocalRecordsFromDisk(loaded));
  CHECK(loaded[0] == 0xEEu);

  CHECK(ta::SaveLocalRecordsToDisk(block));
  CHECK(fs::exists(tmp_dir / "ta_tag_all_records.bin", ec));
  CHECK(!fs::exists(tmp_dir / "ta_tag_all_records.bin.tmp", ec));

  CHECK(ta::LoadLocalRecordsFromDisk(loaded));
  CHECK(loaded == block);

  // Empty dir refuses save/load cleanly.
  ta::SetLocalRecordsDir({});
  CHECK(ta::LocalRecordsPath().empty());
  CHECK(!ta::SaveLocalRecordsToDisk(block));
  CHECK(!ta::LoadLocalRecordsFromDisk(loaded));

  fs::remove_all(tmp_dir, ec);
}

void TestOfflineRecordsStateAndLabels() {
  ta::ModeState m;
  CHECK(!m.OfflineRecordsAllStages());
  CHECK(m.ToggleOfflineRecordsAllStages());
  CHECK(m.OfflineRecordsAllStages());
  CHECK(!m.ToggleOfflineRecordsAllStages());
  CHECK(!m.OfflineRecordsAllStages());

  // Entering Offline Records, Main Menu, or DOA Online resets the toggle to Retail.
  CHECK(m.ToggleOfflineRecordsAllStages());
  m.OnOfflineRecordsEnter();
  CHECK(!m.OfflineRecordsAllStages());

  CHECK(m.ToggleOfflineRecordsAllStages());
  m.OnMainMenuEnter();
  CHECK(!m.OfflineRecordsAllStages());

  CHECK(m.ToggleOfflineRecordsAllStages());
  m.OnOnlineEntry();
  CHECK(!m.OfflineRecordsAllStages());

  // Global wrapper smoke test.
  ta::ResetGlobalForTest();
  CHECK(!ta::OfflineRecordsAllStages());
  CHECK(ta::ToggleOfflineRecordsAllStages());
  CHECK(ta::OfflineRecordsAllStages());
  ta::OnOfflineRecordsEnter();
  CHECK(!ta::OfflineRecordsAllStages());
  ta::ResetGlobalForTest();

  // Offline Records Time Attack Tag pill labels (2=Overall Ranking, 3=Tag Team Ranking).
  CHECK(std::u16string(ta::OfflineRecordsAllStagesLabel(2)) == u"Overall (All)");
  CHECK(std::u16string(ta::OfflineRecordsAllStagesLabel(3)) == u"Tag Team (All)");
  CHECK(ta::OfflineRecordsAllStagesLabel(0) == nullptr);
  CHECK(ta::OfflineRecordsAllStagesLabel(1) == nullptr);
  CHECK(ta::OfflineRecordsAllStagesLabel(4) == nullptr);
}

void TestLocalPlayerNameHelpers() {
  static_assert(ta::kMaxLocalPlayerNameLen == 15u);

  // Empty is valid and resets to default "User".
  CHECK(ta::IsValidLocalPlayerName(""));
  CHECK(ta::EffectiveLocalPlayerName("") == "User");

  // Valid names: 1-15 letters, digits, spaces, '-', '_', '.'; no leading/trailing/double spaces.
  CHECK(ta::IsValidLocalPlayerName("A"));
  CHECK(ta::IsValidLocalPlayerName("Kasumi"));
  CHECK(ta::IsValidLocalPlayerName("Hayabusa 99"));
  CHECK(ta::IsValidLocalPlayerName("Ryu_H-1.0"));
  CHECK(ta::IsValidLocalPlayerName("123456789012345"));  // exactly 15 chars
  CHECK(ta::EffectiveLocalPlayerName("Hayabusa 99") == "Hayabusa 99");

  // Invalid names: >15 chars, leading/trailing/double spaces, control or unsupported punctuation.
  CHECK(!ta::IsValidLocalPlayerName("1234567890123456"));  // 16 chars
  CHECK(!ta::IsValidLocalPlayerName(" "));
  CHECK(!ta::IsValidLocalPlayerName(" Ryu"));
  CHECK(!ta::IsValidLocalPlayerName("Ryu "));
  CHECK(!ta::IsValidLocalPlayerName("Ryu  H"));
  CHECK(!ta::IsValidLocalPlayerName("Ryu\"H"));
  CHECK(!ta::IsValidLocalPlayerName("Ryu\\H"));
  CHECK(!ta::IsValidLocalPlayerName("Ryu\nH"));
  CHECK(!ta::IsValidLocalPlayerName("Ryu!"));
  CHECK(ta::EffectiveLocalPlayerName(" Bad ") == "User");

  // UTF-16BE 16-wchar encoding (32 bytes, NUL-padded and NUL-terminated).
  std::array<uint8_t, 32> buf{};
  buf.fill(0xAAu);
  ta::EncodeUtf16BeName16("DOA4", buf);
  CHECK(buf[0] == 0x00u && buf[1] == 'D');
  CHECK(buf[2] == 0x00u && buf[3] == 'O');
  CHECK(buf[4] == 0x00u && buf[5] == 'A');
  CHECK(buf[6] == 0x00u && buf[7] == '4');
  for (size_t i = 8; i < 32; ++i) CHECK(buf[i] == 0x00u);

  // Truncates safely at 15 chars with NUL at [15].
  ta::EncodeUtf16BeName16("ABCDEFGHIJKLMNOPQRST", buf);
  CHECK(buf[28] == 0x00u && buf[29] == 'O');
  CHECK(buf[30] == 0x00u && buf[31] == 0x00u);

  // Process-wide setter/getter sanitizes invalid input to empty (default "User").
  ta::SetLocalPlayerName("Dwreck");
  CHECK(ta::GetLocalPlayerName() == "Dwreck");
  ta::SetLocalPlayerName("  invalid  ");
  CHECK(ta::GetLocalPlayerName().empty());
  ta::SetLocalPlayerName("");
  CHECK(ta::GetLocalPlayerName().empty());
}

}  // namespace

int main() {
  TestStagePool();
  TestViewMapping();
  TestPromptState();
  TestModeStateLifecycle();
  TestRestoreGuestViewIds();
  TestLabels();
  TestWorldRankingTogglePillLayout();
  TestStageModePromptLayout();
  TestMultiTierStageAudioGroup();
  TestLocalRecordsCodecAndDisk();
  TestOfflineRecordsStateAndLabels();
  TestLocalPlayerNameHelpers();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
