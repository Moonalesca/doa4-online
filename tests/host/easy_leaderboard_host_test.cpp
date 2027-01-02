// Host test for Local-Only Easy Mode Leaderboards (src/doa4_easy_leaderboard.h/.cpp).
// Pure C++ (no SDK); prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
#include "../../src/doa4_easy_leaderboard.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#if defined(_WIN32)
#include <process.h>
#else
#include <unistd.h>
#endif

namespace {

namespace ez = doa4::easy_lb;
namespace fs = std::filesystem;

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                                 \
  do {                                                              \
    ++g_checks;                                                     \
    if (!(cond)) {                                                  \
      ++g_failures;                                                 \
      std::printf("FAIL line %d: %s\n", __LINE__, #cond);           \
    }                                                               \
  } while (0)

std::string Hex64(uint64_t v) {
  char buf[20];
  std::snprintf(buf, sizeof(buf), "%016llx", static_cast<unsigned long long>(v));
  return buf;
}

std::string Hex32(uint32_t v) {
  char buf[12];
  std::snprintf(buf, sizeof(buf), "%08x", v);
  return buf;
}

doa4::rp::meet::Record MakeTaRecord(uint32_t ticks, uint32_t char1, uint32_t char2 = 0xFFFFFFFFu,
                                    uint32_t locale = 1u) {
  const uint64_t rating = 0x0010000000000000ull - uint64_t(ticks);
  doa4::rp::meet::Record rec;
  rec["p10000005"] = Hex32(ticks);
  rec["p00000005"] = Hex32(locale);
  rec["p00000006"] = Hex32(char1);
  if (char2 != 0xFFFFFFFFu) rec["p00000007"] = Hex32(char2);
  rec["p20000006"] = Hex64(rating);
  return rec;
}

doa4::rp::meet::Record MakeSurvivalRecord(uint64_t score, uint32_t wins, uint32_t char1,
                                          uint32_t char2 = 0xFFFFFFFFu, uint32_t locale = 1u) {
  doa4::rp::meet::Record rec;
  rec["p10000008"] = Hex32(wins);
  rec["p00000005"] = Hex32(locale);
  rec["p00000006"] = Hex32(char1);
  if (char2 != 0xFFFFFFFFu) rec["p00000007"] = Hex32(char2);
  rec["p20000007"] = Hex64(score);
  return rec;
}

uint64_t ReadLe64(const std::array<uint8_t, 8>& raw) {
  uint64_t v = 0;
  for (size_t i = 0; i < 8; ++i) v |= uint64_t(raw[i]) << (i * 8);
  return v;
}

uint32_t ReadLe32(const std::array<uint8_t, 8>& raw) {
  return uint32_t(raw[0]) | (uint32_t(raw[1]) << 8) | (uint32_t(raw[2]) << 16) | (uint32_t(raw[3]) << 24);
}

void TestViewClassificationAndLabels() {
  for (const uint32_t v : {0x03u, 0x07u, 0x1Bu, 0x20u, 0x30u}) {
    CHECK(ez::IsEasyView(v));
  }
  for (const uint32_t v :
       {0x00u, 0x01u, 0x02u, 0x04u, 0x05u, 0x06u, 0x08u, 0x09u, 0x0Au, 0x0Cu, 0x0Du, 0x0Eu, 0x0Fu, 0x10u, 0x11u,
        0x12u, 0x13u, 0x14u, 0x15u, 0x1Cu, 0x1Du, 0x21u, 0x22u, 0x31u, 0x32u, 0x33u}) {
    CHECK(!ez::IsEasyView(v));
    CHECK(ez::RatingPropForEasyView(v) == 0u);
  }
  CHECK(ez::RatingPropForEasyView(ez::kViewTimeAttackSingle) == 0x2006u);
  CHECK(ez::RatingPropForEasyView(ez::kViewTimeAttackTag) == 0x2006u);
  CHECK(ez::RatingPropForEasyView(ez::kViewTimeAttackTagAll) == 0x2006u);
  CHECK(ez::RatingPropForEasyView(ez::kViewSurvivalSingle) == 0x2007u);
  CHECK(ez::RatingPropForEasyView(ez::kViewSurvivalTag) == 0x2007u);

  CHECK(std::u16string(ez::EasyPillLabel(false)) == u"Easy (Local)");
  CHECK(std::u16string(ez::EasyPillLabel(true)) == u"Easy (All / Local)");
}

void TestRecordSortCapAndThreshold() {
  ez::Store s;

  // Rejects non-Easy views and records missing valid 16-hex rating property.
  CHECK(!s.RecordRun(0x01u, "Kasumi", MakeTaRecord(5000, 0)));
  CHECK(!s.RecordRun(ez::kViewTimeAttackSingle, "Kasumi", {{"p10000005", "00001000"}}));
  CHECK(!s.RecordRun(ez::kViewSurvivalSingle, "Kasumi", {{"p20000007", "badhex"}}));

  // Empty board: both threshold_check and friends read return nullopt; BuildBoardPage returns nullopt.
  CHECK(!s.ReadForStatsRead(ez::kViewTimeAttackSingle, true).has_value());
  CHECK(!s.ReadForStatsRead(ez::kViewTimeAttackSingle, false).has_value());
  CHECK(!s.BuildBoardPage(ez::kViewTimeAttackSingle, 0, 0x1111ull, 10, 0x1111ull, false).has_value());

  // Time Attack: smaller tick count = higher rating = better rank; ties keep earlier entry first.
  uint32_t r1 = 0, r2 = 0, r3 = 0, r4 = 0;
  CHECK(s.RecordRun(ez::kViewTimeAttackSingle, "  Slow\x01  ", MakeTaRecord(9000, 1), &r1));
  CHECK(r1 == 1u);
  CHECK(s.RecordRun(ez::kViewTimeAttackSingle, "FastPlayerNameExceeding15Chars", MakeTaRecord(4000, 2), &r2));
  CHECK(r2 == 1u);
  CHECK(s.RecordRun(ez::kViewTimeAttackSingle, "", MakeTaRecord(4000, 3), &r3));  // tie with Fast -> rank 2
  CHECK(r3 == 2u);
  CHECK(s.RecordRun(ez::kViewTimeAttackSingle, "Mid", MakeTaRecord(6000, 4), &r4));
  CHECK(r4 == 3u);

  const auto es = s.EntriesFor(ez::kViewTimeAttackSingle);
  CHECK(es.size() == 4u);
  if (es.size() == 4u) {
    CHECK(es[0].gamertag == "FastPlayerNameE");  // truncated to 15
    CHECK(es[1].gamertag == "Player");           // empty -> fallback
    CHECK(es[2].gamertag == "Mid");
    CHECK(es[3].gamertag == "Slow");             // control chars & surrounding spaces cleaned
    CHECK(es[0].rating == es[1].rating && es[0].entry_id < es[1].entry_id);
    CHECK(es[1].rating > es[2].rating && es[2].rating > es[3].rating);
  }

  // Under 100 entries: threshold_check returns nullopt (so any run writes); Friends read returns #1.
  CHECK(!s.ReadForStatsRead(ez::kViewTimeAttackSingle, true).has_value());
  const auto best = s.ReadForStatsRead(ez::kViewTimeAttackSingle, false);
  CHECK(best.has_value() && best->at("p00000006") == Hex32(2u));

  // Top-100 cap on Survival Single (0x03).
  for (uint64_t score = 1000; score <= 100000; score += 1000) {
    CHECK(s.RecordRun(ez::kViewSurvivalSingle, "P1", MakeSurvivalRecord(score, uint32_t(score / 1000), 0)));
  }
  CHECK(s.EntriesFor(ez::kViewSurvivalSingle).size() == 100u);
  // Now full (100 entries): threshold_check returns #100 (score 1000); Friends read returns #1 (score 100000).
  const auto cutoff = s.ReadForStatsRead(ez::kViewSurvivalSingle, true);
  const auto top = s.ReadForStatsRead(ez::kViewSurvivalSingle, false);
  CHECK(cutoff.has_value() && cutoff->at("p20000007") == Hex64(1000));
  CHECK(top.has_value() && top->at("p20000007") == Hex64(100000));

  // Score 500 (worse than #100) and score 1000 (tie with #100) do not displace #100.
  CHECK(!s.RecordRun(ez::kViewSurvivalSingle, "TooLow", MakeSurvivalRecord(500, 1, 0)));
  CHECK(!s.RecordRun(ez::kViewSurvivalSingle, "Tie100", MakeSurvivalRecord(1000, 1, 0)));
  CHECK(s.EntriesFor(ez::kViewSurvivalSingle).size() == 100u);

  // Score 50500 enters at rank 51 and pushes old #100 (score 1000) off, making #100 score 2000.
  uint32_t new_rank = 0;
  CHECK(s.RecordRun(ez::kViewSurvivalSingle, "Climber", MakeSurvivalRecord(50500, 50, 5), &new_rank));
  CHECK(new_rank == 51u);
  CHECK(s.EntriesFor(ez::kViewSurvivalSingle).size() == 100u);
  const auto new_cutoff = s.ReadForStatsRead(ez::kViewSurvivalSingle, true);
  CHECK(new_cutoff.has_value() && new_cutoff->at("p20000007") == Hex64(2000));
}

void TestPaginationHighlightingAndWireProps() {
  ez::Store s;
  constexpr uint64_t kOwnXuid = 0x0009000000000042ull;

  // Insert 25 Survival Tag (0x07) runs: scores 100, 200, ..., 2500.
  for (uint32_t i = 1; i <= 25; ++i) {
    CHECK(s.RecordRun(ez::kViewSurvivalTag, "Runner" + std::to_string(i),
                      MakeSurvivalRecord(uint64_t(i) * 100u, i, i % 20, (i + 1) % 20)));
  }
  // Now insert a 26th run with score 1350 -> lands at Rank 13 (page 11..20).
  uint32_t last_rank = 0;
  CHECK(s.RecordRun(ez::kViewSurvivalTag, "JustFinished", MakeSurvivalRecord(1350, 13, 7, 8), &last_rank));
  CHECK(last_rank == 13u);

  // 1. Post-run Screen S (type=0, prefer_last_written=true): page 11..20 with Rank 13 carrying kOwnXuid!
  const auto screen_s = s.BuildBoardPage(ez::kViewSurvivalTag, 0, kOwnXuid, 10, kOwnXuid, /*prefer_last_written=*/true);
  CHECK(screen_s.has_value());
  if (screen_s.has_value()) {
    CHECK(screen_s->view_id == ez::kViewSurvivalTag);
    CHECK(screen_s->rating_prop == 0x2007u);
    CHECK(screen_s->total == 26u);
    CHECK(screen_s->rows.size() == 10u);
    if (screen_s->rows.size() == 10u) {
      CHECK(screen_s->rows[0].rank == 11u && screen_s->rows[9].rank == 20u);
      CHECK(screen_s->rows[2].rank == 13u && screen_s->rows[2].xuid == kOwnXuid &&
            screen_s->rows[2].name == "JustFinished");
      CHECK(screen_s->rows[0].xuid != kOwnXuid && (screen_s->rows[0].xuid >> 32) == (ez::kSyntheticXuidBase >> 32));

      // Verify wire Prop encoding on Rank 13 (p10000008->0x1008 type 1, p00000005->0x0005 type 1, p00000006->0x0006 type 1,
      // p00000007->0x0007 type 1, p20000007->0x2007 type 2).
      bool saw_wins = false, saw_rating = false, saw_char1 = false, saw_char2 = false;
      for (const auto& p : screen_s->rows[2].props) {
        if (p.prop_id == 0x1008u) { saw_wins = (p.type == 1u && ReadLe32(p.raw) == 13u); }
        if (p.prop_id == 0x2007u) { saw_rating = (p.type == 2u && ReadLe64(p.raw) == 1350ull); }
        if (p.prop_id == 0x0006u) { saw_char1 = (p.type == 1u && ReadLe32(p.raw) == 7u); }
        if (p.prop_id == 0x0007u) { saw_char2 = (p.type == 1u && ReadLe32(p.raw) == 8u); }
      }
      CHECK(saw_wins && saw_rating && saw_char1 && saw_char2);
    }
  }

  // 2. World Ranking Screen W (type=0, prefer_last_written=false): page 1..10 with Rank 1 carrying kOwnXuid!
  const auto screen_w = s.BuildBoardPage(ez::kViewSurvivalTag, 0, kOwnXuid, 10, kOwnXuid, /*prefer_last_written=*/false);
  CHECK(screen_w.has_value() && screen_w->rows.size() == 10u);
  if (screen_w.has_value() && screen_w->rows.size() == 10u) {
    CHECK(screen_w->rows[0].rank == 1u && screen_w->rows[0].xuid == kOwnXuid && screen_w->rows[0].name == "Runner25");
    CHECK(screen_w->rows[1].rank == 2u && screen_w->rows[1].xuid != kOwnXuid);
  }

  // 3. By-rank pagination (type=1 & type=2): pivot 0 -> 1, pivot 21 -> 21..26 (6 rows), pivot 27 -> nullopt.
  const auto p0 = s.BuildBoardPage(ez::kViewSurvivalTag, 1, 0, 10, kOwnXuid, false);
  CHECK(p0.has_value() && p0->rows.size() == 10u && p0->rows[0].rank == 1u);
  const auto plast = s.BuildBoardPage(ez::kViewSurvivalTag, 2, 21, 10, kOwnXuid, false);
  CHECK(plast.has_value() && plast->rows.size() == 6u && plast->rows[0].rank == 21u && plast->rows[5].rank == 26u);
  CHECK(!s.BuildBoardPage(ez::kViewSurvivalTag, 1, 27, 10, kOwnXuid, false).has_value());
  CHECK(!s.BuildBoardPage(ez::kViewSurvivalTag, 3, 1, 10, kOwnXuid, false).has_value());
}

void TestSerializationAndDiskPersistence() {
  ez::Store s1;
  CHECK(s1.RecordRun(ez::kViewTimeAttackSingle, "Kasumi", MakeTaRecord(3120, 0)));
  CHECK(s1.RecordRun(ez::kViewTimeAttackTag, "Hayabusa", MakeTaRecord(4500, 1, 2)));
  CHECK(s1.RecordRun(ez::kViewTimeAttackTagAll, "Ayane", MakeTaRecord(8800, 3, 4)));
  CHECK(s1.RecordRun(ez::kViewSurvivalSingle, "Hitomi", MakeSurvivalRecord(123456, 42, 5)));
  CHECK(s1.RecordRun(ez::kViewSurvivalTag, "Tina", MakeSurvivalRecord(654321, 99, 6, 7)));

  const std::vector<uint8_t> blob = s1.Serialize();
  CHECK(blob.size() > 20u);

  ez::Store s2;
  CHECK(s2.Deserialize(blob));
  for (const uint32_t v : ez::kEasyViews) {
    CHECK(s2.EntriesFor(v) == s1.EntriesFor(v));
  }

  // Corruption / truncation checks leave s2 intact.
  const auto before = s2.EntriesFor(ez::kViewSurvivalSingle);
  if (blob.size() > 20u) {
    std::vector<uint8_t> bad_crc = blob;
    bad_crc.back() ^= 0xFFu;
    CHECK(!s2.Deserialize(bad_crc));
    CHECK(s2.EntriesFor(ez::kViewSurvivalSingle) == before);

    std::vector<uint8_t> bad_magic = blob;
    bad_magic[0] = 'X';
    CHECK(!s2.Deserialize(bad_magic));
    CHECK(s2.EntriesFor(ez::kViewSurvivalSingle) == before);

    std::vector<uint8_t> truncated(blob.begin(), blob.begin() + 16);
    CHECK(!s2.Deserialize(truncated));
    CHECK(s2.EntriesFor(ez::kViewSurvivalSingle) == before);
  }

  // Process-wide disk persistence round-trip in a temporary folder.
#if defined(_WIN32)
  const long long pid = _getpid();
#else
  const long long pid = getpid();
#endif
  const fs::path tmp = fs::temp_directory_path() / ("doa4_easy_lb_test_" + std::to_string(pid));
  std::error_code ec;
  fs::remove_all(tmp, ec);
  fs::create_directories(tmp, ec);

  ez::ResetGlobalForTest();
  ez::SetStorageDir(tmp);
  CHECK(ez::StoragePath() == tmp / ez::kFileName);
  uint32_t rank = 0;
  CHECK(ez::RecordRun(ez::kViewTimeAttackTagAll, "LocalHero", MakeTaRecord(5555, 9, 10), &rank));
  CHECK(rank == 1u);
  CHECK(fs::exists(ez::StoragePath()));

  // Reset in-memory state and reload from the persisted file.
  ez::ResetGlobalForTest();
  ez::SetStorageDir(tmp);
  const auto page = ez::BuildBoardPage(ez::kViewTimeAttackTagAll, 0, 0x99ull, 10, 0x99ull, false);
  CHECK(page.has_value() && page->total == 1u && page->rows.size() == 1u);
  if (page.has_value() && page->rows.size() == 1u) {
    CHECK(page->rows[0].name == "LocalHero" && page->rows[0].xuid == 0x99ull);
  }

  ez::ResetGlobalForTest();
  fs::remove_all(tmp, ec);
}

}  // namespace

int main() {
  TestViewClassificationAndLabels();
  TestRecordSortCapAndThreshold();
  TestPaginationHighlightingAndWireProps();
  TestSerializationAndDiskPersistence();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
