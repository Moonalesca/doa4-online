// Local-only Easy Mode leaderboards for Dead or Alive 4 (Time Attack & Survival, Single & Tag).
//
// Easy Mode views (0x03, 0x07, 0x1B, 0x20, and Time Attack Tag All Stages 0x30) are stored
// and served 100% locally on disk (<user_data>/easy_leaderboards.bin) for the post-run ranking
// screen — never uploaded to, fetched from, or prefetched from the online d4ro server, and never
// exposed in DOA ONLINE -> World Ranking (which stays retail Normal / Hard / Very Hard only).
//
// Pure standard-library C++ (no rex/ or platform headers); covered by
// tests/host/easy_leaderboard_host_test.cpp.
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "retail/rp_meet.h"
#include "retail/rpo_wire.h"

namespace doa4::easy_lb {

// Easy Mode leaderboard view IDs (retail 0x03, 0x07, 0x1B, 0x20 + Time Attack Tag All Stages 0x30).
inline constexpr uint32_t kViewSurvivalSingle = 0x00000003u;
inline constexpr uint32_t kViewSurvivalTag = 0x00000007u;
inline constexpr uint32_t kViewTimeAttackSingle = 0x0000001Bu;
inline constexpr uint32_t kViewTimeAttackTag = 0x00000020u;
inline constexpr uint32_t kViewTimeAttackTagAll = 0x00000030u;

inline constexpr std::array<uint32_t, 5> kEasyViews = {
    kViewSurvivalSingle,
    kViewSurvivalTag,
    kViewTimeAttackSingle,
    kViewTimeAttackTag,
    kViewTimeAttackTagAll,
};

inline constexpr size_t kMaxEntriesPerView = 100u;
inline constexpr const char* kFileName = "easy_leaderboards.bin";

// Synthetic local XUID namespace for non-highlighted Easy board rows (distinct from real 0x00090000xxxxxxxx XUIDs).
inline constexpr uint64_t kSyntheticXuidBase = 0x000900EA00000000ull;

constexpr bool IsEasyView(uint32_t view_id) {
  return view_id == kViewSurvivalSingle || view_id == kViewSurvivalTag ||
         view_id == kViewTimeAttackSingle || view_id == kViewTimeAttackTag ||
         view_id == kViewTimeAttackTagAll;
}

// Wire rating prop_id (column 65534) for an Easy view: 0x2006 for Time Attack, 0x2007 for Survival, 0 otherwise.
constexpr uint16_t RatingPropForEasyView(uint32_t view_id) {
  switch (view_id) {
    case kViewTimeAttackSingle:
    case kViewTimeAttackTag:
    case kViewTimeAttackTagAll:
      return 0x2006u;
    case kViewSurvivalSingle:
    case kViewSurvivalTag:
      return 0x2007u;
    default:
      return 0u;
  }
}

// UTF-16 label for the native post-run ranking difficulty pill on Easy Mode boards.
const char16_t* EasyPillLabel(bool all_stages);

struct Entry {
  uint64_t entry_id = 0;
  int64_t rating = 0;
  std::string gamertag;
  rp::meet::Record record;
  bool operator==(const Entry&) const = default;
};

class Store {
 public:
  // Inserts a completed Easy run into `view_id`, sorted descending by rating (ties keep earlier entry first),
  // capped at kMaxEntriesPerView. Returns true if the run entered the Top 100 (and sets optional 1-based `out_rank`).
  bool RecordRun(uint32_t view_id, std::string_view gamertag, const rp::meet::Record& record,
                 uint32_t* out_rank = nullptr);

  // Answers XUserReadStats for an Easy view:
  // - `threshold_check == true` (pre-write check from sub_823DF158, columns empty): returns nullopt when
  //   fewer than kMaxEntriesPerView entries exist (rating 0 so any run qualifies), else the #100 cutoff entry.
  // - `threshold_check == false` (Friends / profile read with columns): returns #1 personal best if any.
  std::optional<rp::meet::Record> ReadForStatsRead(uint32_t view_id, bool threshold_check) const;

  // Builds a wire::BoardPage directly from the local Easy entries for XamUserCreateStatsEnumerator.
  // Returns nullopt if the view is not Easy, has 0 entries, or the requested page/type is out of range.
  std::optional<rpo::wire::BoardPage> BuildBoardPage(uint32_t view_id, uint32_t type, uint64_t pivot, uint32_t rows,
                                                     uint64_t own_xuid, bool prefer_last_written) const;

  std::vector<Entry> EntriesFor(uint32_t view_id) const;
  void Clear();

  std::vector<uint8_t> Serialize() const;
  bool Deserialize(std::span<const uint8_t> bytes);

 private:
  uint64_t next_entry_id_ = 0;
  std::map<uint32_t, std::vector<Entry>> boards_;
  std::map<uint32_t, uint64_t> last_written_;
};

// Process-wide thread-safe accessors backed by <user_data>/easy_leaderboards.bin.
void SetStorageDir(std::filesystem::path dir);
std::filesystem::path StoragePath();
bool RecordRun(uint32_t view_id, std::string_view gamertag, const rp::meet::Record& record,
               uint32_t* out_rank = nullptr);
std::optional<rp::meet::Record> ReadForStatsRead(uint32_t view_id, bool threshold_check);
std::optional<rpo::wire::BoardPage> BuildBoardPage(uint32_t view_id, uint32_t type, uint64_t pivot, uint32_t rows,
                                                   uint64_t own_xuid, bool prefer_last_written);
void ResetGlobalForTest();

}  // namespace doa4::easy_lb
