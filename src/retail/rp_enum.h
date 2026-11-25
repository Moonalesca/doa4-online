// The retail online proof's answer to the game's Live leaderboard enumerator (Task 13, ruling R166):
// XamUserCreateStatsEnumerator, built-in answer stats_enum. No SDK, header-only (the game's CMakeLists.txt is left as it
// is): the host test (tests/host/rp_enum_host_test.cpp) builds it with rp_stats.cpp and rp_answers.cpp; rp_live.cpp
// reads the specs from guest memory, calls these functions, makes the SDK enumerator object and writes the size and
// the handle.
//
// Why: under DOA4_RP=on Survival calls the export (run rp13_sv1_1, live_calls.log line 334), the SDK's stub left the
// handle unwritten, and the game read its results through a null rows pointer (game.log: AV read 0x100000008, guest
// lr=0x824BBF84). The game's side (generated/default/dead_or_alive_4_recomp.11.cpp, sub_8243EDA8 and sub_8243EFE8;
// recomp.16.cpp sub_824BBF60): it asks with title 0, type 0 (by id: the player's id as pivot; type 1, by rank, when it
// enumerates again), 10 rows, one spec from its table at 0x82C4E0F8 (sub_82444390); the size goes into the object's
// +68 and a buffer of that size is allocated (+48); the handle (+0) is enumerated with XamEnumerate (sub_829FDE70) with
// an overlapped at +4, 997 expected; when the overlapped completes with 0 the handle is closed (sub_82308F18, NtClose)
// and sub_824BBF60 reads view 0 of the results: its total_view_rows, num_rows and the rank of row 0, at 0x824BBFD4,
// with no check of num_views or num_rows. A result whose first view has no row (rows_ptr 0) therefore crashes the
// game, so the answer gives a row (below). A failed create (any result but 0) does NOT leave the object in an error
// state the game honours (ledger line 753): the poll (sub_8243EFE8) ignores the state and, when the overlapped at +4 is
// not pending, reads its extended error (overlapped +0x18); so any nonzero first-create result would crash Survival as
// the stub did.
//
// The reference (fork: src/xenia/kernel/xam/xam_user.cc:1633-1775, XamUserCreateStatsEnumerator_entry). Its arguments
// (8): title id, type, the 64-bit pivot, rows, specs count, specs pointer, size pointer, handle pointer. The SDK's export
// gives the net hook nine values (sdk-rp live_hooks.h REX_LIVE_EXPORT_NET_STUB_ARGS with wide 0x4): r3 to r10, each its
// low 32 bits, then r5's high 32 bits. Its checks, in its order, each X_ERROR_INVALID_PARAMETER (0x57):
//   handle pointer null                                         (:1643-1645) nothing written
//   then *handle = 0;  size pointer null                         (:1647-1651) the handle's 0 written
//   then *size = 0;  pivot 0 with a type other than 1 (rank), or specs pointer null  (:1653-1660)
//   rows 0 or above 100 (X_STATS_MAX_ROW_COUNT, xnet.h:153)      (:1662-1664)
//   specs count 0                                                (:1666-1668)
//   type above 3 (BY_RATING, xnet.h:363-368)                     (:1670-1672)
// Added here: a pointer that is not null but not writable guest memory is refused as a null one (the reference would
// write through it); a specs count above 64 (XUserMaxReadStatsSpec, the stats read's limit) is refused after the
// reference's checks (the reference has no limit); specs that cannot be read are refused (rp_live.cpp, after the two
// zeros are written, as the reference writes them before it reads the specs).
// The size (:1697-1713): specs count * (0x30 * rows + 0x10) + 8, plus, for each spec, 0x1C * rows * its column count
// (the column's 0x18 and the reference's "extra 4 bytes per column"). The column count is the spec's num_column_ids
// clamped to 64 as rp_stats DecodeSpecs reads it (the reference uses the raw count).
// The enumerator (:1715-1719): one item of that size, initialized as (user 0xFF, app 0xFB, open 0x000B0023, close
// 0x000B0024, flags 0); the item is the results block (:1760-1768): the X_USER_STATS_READ_RESULTS layout of the stats
// read (rp_stats.h BuildReply) written at a block of the SDK's system heap of that size, its pointers into that block
// (the reference's results_address; the block is never freed, as the reference never frees it), so that the copy the
// SDK's XamEnumerate writes into the game's buffer points at memory that stays valid. Then the size and the handle are
// written (:1770-1772) and the result is 0. The game's XamEnumerate, its NtClose and the overlapped are the SDK's own.
//
// THE ROWS (the reference's backend gives the rows its server holds; this stand-in has no server): each view the game
// asked for gets the rows of the stats read's rule (rp_stats.h) for one id: the pivot for type 0 (by id), the copy's own
// Live id for the other types (by rank, rank per spec, by rating: the pivot is no id). The store's row for (view, id)
// when it has one (StoreRows), else, with stats_rows given (the default), a row with that id, rank 0, rating 0 and no
// column; with stats_rows skipped, no row (a view with num_rows 0, rows_ptr 0: the game crashes on it, see above). A
// view's total_view_rows is its num_rows (the stats read writes 0): the board holds the rows given.
// The look-around fix round (U7, recon-R3 Q2): for a by-rank create (type 1, RANK, or 2, RANK_PER_SPEC) each row's rank
// is the store row's rank when it is above 0, else 1: the WORLD RANKING boards (kinds 7 and 8, the results handler
// sub_824A8978) ask for the top page again (type 1, pivot 1) until rows[0].rank is 1, so a rank-0 row made the game ask
// every 32 frames for ever. Type 0 (by id; Survival's board, view 0x04, works with rank 0) and type 3 (by rating) keep
// the stats read's rank. total_view_rows stays num_rows (with one player the board's clamp, sub_824BC1C8, keeps every
// page at pivot 1).
//
// The look-around fix round (R168, recon-R3 Q3): BlockKeeper keeps, per handle pointer, the blocks of the last TWO
// creates made on it (final review m4); rp_live.cpp frees the block of the create before last at a create on the same
// handle pointer, never at the handle's close, because the game reads the rows after its NtClose (sub_824BBF60 and
// sub_824A8978 run after sub_8243EFE8 has closed the handle). Freeing only the create-before-last's block does not rest
// on sub_8243EDA8's order (create, then free its copy at obj+48, then allocate a new one; inferred, not traced in a
// run): the previous create's block, which the game's copy may still point into until that free, stays allocated, so no
// allocation between our free and the game's (a deferred message's copy) can reuse a block the board reads. So at most
// two blocks per handle pointer stay allocated (the header's "never freed" above holds until that pointer's create
// after next).
#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "rp_answers.h"
#include "rp_stats.h"

namespace doa4::rp::stats_enum {

inline constexpr std::string_view kCreateExport = "XamUserCreateStatsEnumerator";
inline constexpr size_t kArgs = 9;  // r3..r10 (low halves), then r5's high half
inline constexpr uint32_t kSuccess = 0x0;            // X_ERROR_SUCCESS
inline constexpr uint32_t kInvalidParameter = 0x57;  // X_ERROR_INVALID_PARAMETER
inline constexpr uint32_t kTypeRank = 1;             // X_STATS_ENUMERATOR_TYPE::RANK (xnet.h:365)
inline constexpr uint32_t kTypeRankPerSpec = 2;      // RANK_PER_SPEC (xnet.h:366)
inline constexpr uint32_t kMaxType = 3;              // BY_RATING (xnet.h:367)
inline constexpr uint32_t kMaxRows = 100;            // X_STATS_MAX_ROW_COUNT (xnet.h:153)
inline constexpr uint32_t kMaxSpecs = 64;            // added (rp_stats.h kMaxSpecs)
// The enumerator object's Initialize arguments (fork: xam_user.cc:1718-1719)
inline constexpr uint32_t kUserNone = 0xFF, kApp = 0xFB, kOpenMessage = 0x000B0023, kCloseMessage = 0x000B0024;

// The call's eight arguments.
struct Request {
  uint32_t title = 0, type = 0;
  uint64_t pivot = 0;
  uint32_t rows = 0, specs_count = 0, specs_ptr = 0, size_ptr = 0, handle_ptr = 0;
  bool operator==(const Request&) const = default;
};
// The net hook's nine values; no value when there are not exactly kArgs.
inline std::optional<Request> DecodeArgs(std::span<const uint32_t> args);

// The checks before the specs are read (the reference's, then the added specs limit). `handle_writable` and
// `size_writable` say whether 4 bytes at the pointer are writable guest memory (rp_live.cpp checks; a null pointer is
// never writable). zero_handle and zero_size: the 0 the reference writes there before a later check (both true when
// every check passed). why: "" when every check passed, else which check refused, one of
//   "handle pointer null or not writable", "size pointer null or not writable", "pivot 0 for a type other than rank",
//   "specs pointer null", "rows 0 or above 100", "specs count 0", "type above 3", "specs count above 64".
struct Check {
  uint32_t code = kInvalidParameter;
  bool zero_handle = false, zero_size = false;
  std::string why;
};
inline Check CheckRequest(const Request& r, bool handle_writable, bool size_writable);

// The size written to *size (the reference's formula, the header).
inline uint32_t BufferSize(uint32_t rows, const std::vector<stats::View>& views);

// The id whose rows each view gets: the pivot for type 0, `own` (the copy's Live id) for every other type.
inline uint64_t RowId(const Request& r, uint64_t own);

// stats_enum given: the net hook answers the export `export_name` (kCreateExport only). Skipped: never.
inline bool Takes(std::string_view export_name, const Answers& answers);
// The rows' shape: kRowPerId unless stats_rows is skipped (then kNoRows).
inline stats::Shape ShapeFor(const Answers& answers);

// The results block: `size` bytes for [at, at + size), the stats read's layout for the request's views with the one id
// `row`, every view's total_view_rows its num_rows, and for a by-rank type (1, 2) every row's rank 0 made 1. code kSuccess, or kInvalidParameter with no bytes when the views do
// not fit or the range wraps (rp_stats BuildReply's refusals).
inline stats::Reply BuildResults(const Request& r, uint64_t row, const std::vector<stats::View>& views, uint32_t at,
                                 uint32_t size, stats::Shape shape, const stats::RowsSource& rows);

// Real online Task 16b (R150): the results block of a real board page. The stats read's layout (BuildReply, shape
// kNoRows) for `ids`, the page's xuids in page order, from `rows` (rpo_stats.h GuestRows: each row its page rank, rating,
// columns and name, the name at +24); each view's total_view_rows is max(total, its num_rows); for a by-rank type (1, 2)
// a row's rank 0 is made 1 (R168, as BuildResults). kInvalidParameter with no bytes when `ids` is empty or a view gets
// no row (a page of no row is never answered: rows_ptr 0 crashes the game, the header), and on BuildReply's refusals.
inline stats::Reply BuildPageResults(const Request& r, const std::vector<stats::View>& views, uint32_t at,
                                     uint32_t size, const std::vector<uint64_t>& ids, uint32_t total,
                                     const stats::RowsSource& rows);

// One call's line, from "stand-in stats_enum:":
//   stand-in stats_enum: title=0x<8 hex> type=<n> pivot=<16 hex> rows=<n> specs=<n> @<8 hex>[ views=[<view>...]]
//     [ size=0x<hex>][ results=@<8 hex> row=<16 hex> shape=<rows|none> handle=0x<8 hex>] -> 0x<code>[ (<why>)]
// a view as rp_stats Describe writes it, "0x<8 hex>:<column ids, comma separated, or ->", views separated by a space;
// views when they were read, size when it was computed, the four made fields only for a success (code 0).
struct Made {
  uint32_t results = 0;
  uint64_t row = 0;
  stats::Shape shape = stats::Shape::kRowPerId;
  uint32_t handle = 0;
};
struct Report {
  Request request;
  std::optional<std::vector<stats::View>> views;
  std::optional<uint32_t> size;
  std::optional<Made> made;
  uint32_t code = kInvalidParameter;
  std::string why;
};
inline std::string Line(const Report& report);

// One 32-bit big-endian write into guest memory.
struct Write {
  uint32_t at = 0, value = 0;
  bool operator==(const Write&) const = default;
};
// The call's guest writes, in order (rp_live.cpp makes exactly these): the zeros the check names (the handle's, then
// the size's), then, when the check passed and an enumerator was made, the size and then the handle (the reference's
// order, xam_user.cc:1770-1772).
inline std::vector<Write> Writes(const Request& r, const Check& c, const std::optional<Made>& made, uint32_t size);

// The look-around fix round (R168; final review m4): the results blocks kept per handle pointer (the game's enumerator
// object's +0, e.g. 0x4053F4C0), the last two creates', so that a create frees the block of the create before last on
// the same handle pointer (see the header).
// Not thread-safe: rp_live.cpp keeps one in its State under State::mu.
class BlockKeeper {
 public:
  // Keeps `block` for `handle_ptr` beside the block of its previous create; returns the block of the create before
  // last (to free), or no value (the 1st and 2nd creates on a handle pointer).
  std::optional<uint32_t> Replace(uint32_t handle_ptr, uint32_t block) {
    Kept& k = kept_[handle_ptr];
    const std::optional<uint32_t> before_last = k.older;
    k.older = k.newer;
    k.newer = block;
    return before_last;
  }

 private:
  struct Kept {
    std::optional<uint32_t> newer;  // the last create's block
    std::optional<uint32_t> older;  // the create before it
  };
  std::map<uint32_t, Kept> kept_;
};

// ---- the definitions (header-only: the game's CMakeLists.txt lists each retail source, and this round adds none) ----

namespace detail {
inline constexpr uint32_t kRowSize = 0x30;       // X_USER_STATS_ROW (fork xnet.h:690-698)
inline constexpr uint32_t kViewSize = 0x10;      // X_USER_STATS_VIEW (xnet.h:676-682)
inline constexpr uint32_t kResultsSize = 0x8;    // X_USER_STATS_READ_RESULTS (xnet.h:700-704)
inline constexpr uint32_t kColumnInSize = 0x1C;  // X_USER_STATS_COLUMN's 0x18 plus the reference's extra 4 (:1698-1699)
inline uint32_t Be32(const std::vector<uint8_t>& b, size_t at) {
  return uint32_t(b[at]) << 24 | uint32_t(b[at + 1]) << 16 | uint32_t(b[at + 2]) << 8 | uint32_t(b[at + 3]);
}
inline void Put32(std::vector<uint8_t>& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 24);
  b[at + 1] = uint8_t(v >> 16);
  b[at + 2] = uint8_t(v >> 8);
  b[at + 3] = uint8_t(v);
}
}  // namespace detail

inline std::optional<Request> DecodeArgs(std::span<const uint32_t> args) {
  if (args.size() != kArgs) return std::nullopt;
  Request r;
  r.title = args[0];
  r.type = args[1];
  r.pivot = uint64_t(args[8]) << 32 | args[2];
  r.rows = args[3];
  r.specs_count = args[4];
  r.specs_ptr = args[5];
  r.size_ptr = args[6];
  r.handle_ptr = args[7];
  return r;
}

inline Check CheckRequest(const Request& r, bool handle_writable, bool size_writable) {
  Check c;
  if (r.handle_ptr == 0 || !handle_writable) {
    c.why = "handle pointer null or not writable";
    return c;
  }
  c.zero_handle = true;
  if (r.size_ptr == 0 || !size_writable) {
    c.why = "size pointer null or not writable";
    return c;
  }
  c.zero_size = true;
  if (r.pivot == 0 && r.type != kTypeRank) {
    c.why = "pivot 0 for a type other than rank";
    return c;
  }
  if (r.specs_ptr == 0) {
    c.why = "specs pointer null";
    return c;
  }
  if (r.rows == 0 || r.rows > kMaxRows) {
    c.why = "rows 0 or above 100";
    return c;
  }
  if (r.specs_count == 0) {
    c.why = "specs count 0";
    return c;
  }
  if (r.type > kMaxType) {
    c.why = "type above 3";
    return c;
  }
  if (r.specs_count > kMaxSpecs) {  // added after the reference's checks
    c.why = "specs count above 64";
    return c;
  }
  c.code = kSuccess;
  return c;
}

inline uint32_t BufferSize(uint32_t rows, const std::vector<stats::View>& views) {
  // at most 64 views of 64 columns and 100 rows (the checks): 184024 bytes a view, no 32-bit overflow
  uint32_t size = uint32_t(views.size()) * (detail::kRowSize * rows + detail::kViewSize) + detail::kResultsSize;
  for (const stats::View& v : views) size += detail::kColumnInSize * rows * uint32_t(v.columns.size());
  return size;
}

inline uint64_t RowId(const Request& r, uint64_t own) { return r.type == 0 ? r.pivot : own; }

inline bool Takes(std::string_view export_name, const Answers& answers) {
  return export_name == kCreateExport && !answers.Skipped("stats_enum");
}

inline stats::Shape ShapeFor(const Answers& answers) {
  return answers.Skipped("stats_rows") ? stats::Shape::kNoRows : stats::Shape::kRowPerId;
}

namespace detail {
// BuildResults and BuildPageResults: BuildReply for `ids`, then each view's total_view_rows (+4) and, for a by-rank type,
// the rank rule. `page_total` none: the own-row page (total = num_rows, the bytes of every build before Task 16b); a
// value: a real page (total = max(page total, num_rows), and a view without a row refuses the whole block).
inline stats::Reply Results(const Request& r, const std::vector<uint64_t>& ids, const std::vector<stats::View>& views,
                            uint32_t at, uint32_t size, stats::Shape shape, const stats::RowsSource& rows,
                            std::optional<uint32_t> page_total) {
  stats::Request read;
  read.title_id = r.title;
  read.xuids_count = uint32_t(ids.size());
  read.specs_count = uint32_t(views.size());
  read.results_size = size;
  read.results_ptr = at;
  stats::Reply reply = stats::BuildReply(read, ids, views, shape, rows);
  if (reply.code != stats::kSuccess) return stats::Reply{kInvalidParameter, {}, 0, 0};
  reply.code = kSuccess;
  // every view's total_view_rows (+4) is its num_rows (+8); the views start at offset 8 when there are any
  const bool by_rank = r.type == kTypeRank || r.type == kTypeRankPerSpec;
  for (size_t v = 0; v < views.size(); ++v) {
    const size_t view = detail::kResultsSize + detail::kViewSize * v;
    const uint32_t num_rows = detail::Be32(reply.bytes, view + 8);
    if (page_total && num_rows == 0) return stats::Reply{kInvalidParameter, {}, 0, 0};  // never rows_ptr 0 (Task 16b)
    detail::Put32(reply.bytes, view + 4, page_total ? std::max(*page_total, num_rows) : num_rows);
    // The look-around fix round (U7): a by-rank row's rank (+8) is the store row's when above 0, else 1. rows_ptr (+12)
    // is a guest address inside [at, at + size) whenever num_rows is not 0 (BuildReply's layout).
    if (!by_rank || num_rows == 0) continue;
    const size_t rows = size_t(detail::Be32(reply.bytes, view + 12) - at);
    for (uint32_t i = 0; i < num_rows; ++i) {
      const size_t rank = rows + detail::kRowSize * i + 8;
      if (detail::Be32(reply.bytes, rank) == 0) detail::Put32(reply.bytes, rank, 1);
    }
  }
  return reply;
}
}  // namespace detail

inline stats::Reply BuildResults(const Request& r, uint64_t row, const std::vector<stats::View>& views, uint32_t at,
                                 uint32_t size, stats::Shape shape, const stats::RowsSource& rows) {
  return detail::Results(r, {row}, views, at, size, shape, rows, std::nullopt);
}

inline stats::Reply BuildPageResults(const Request& r, const std::vector<stats::View>& views, uint32_t at,
                                     uint32_t size, const std::vector<uint64_t>& ids, uint32_t total,
                                     const stats::RowsSource& rows) {
  if (ids.empty()) return stats::Reply{kInvalidParameter, {}, 0, 0};  // never a page of no row
  return detail::Results(r, ids, views, at, size, stats::Shape::kNoRows, rows, total);
}

inline std::string Line(const Report& report) {
  const Request& r = report.request;
  char t[160];
  std::snprintf(t, sizeof t, "stand-in stats_enum: title=0x%08X type=%u pivot=%016llX rows=%u specs=%u @%08X", r.title,
                r.type, static_cast<unsigned long long>(r.pivot), r.rows, r.specs_count, r.specs_ptr);
  std::string s = t;
  if (report.views) {
    s += " views=[";
    for (size_t i = 0; i < report.views->size(); ++i) {
      const stats::View& v = (*report.views)[i];
      std::snprintf(t, sizeof t, "%s0x%08X:", i ? " " : "", v.id);
      s += t;
      if (v.columns.empty()) s += '-';
      for (size_t c = 0; c < v.columns.size(); ++c) {
        std::snprintf(t, sizeof t, "%s%u", c ? "," : "", unsigned(v.columns[c]));
        s += t;
      }
    }
    s += ']';
  }
  if (report.size) {
    std::snprintf(t, sizeof t, " size=0x%X", *report.size);
    s += t;
  }
  if (report.made && report.code == kSuccess) {
    const Made& m = *report.made;
    std::snprintf(t, sizeof t, " results=@%08X row=%016llX shape=%s handle=0x%08X", m.results,
                  static_cast<unsigned long long>(m.row), m.shape == stats::Shape::kRowPerId ? "rows" : "none",
                  m.handle);
    s += t;
  }
  std::snprintf(t, sizeof t, " -> 0x%X", report.code);
  s += t;
  if (!report.why.empty()) s += " (" + report.why + ")";
  return s;
}

inline std::vector<Write> Writes(const Request& r, const Check& c, const std::optional<Made>& made, uint32_t size) {
  std::vector<Write> w;
  if (c.zero_handle) w.push_back(Write{r.handle_ptr, 0});
  if (c.zero_size) w.push_back(Write{r.size_ptr, 0});
  if (c.code == kSuccess && made) {
    w.push_back(Write{r.size_ptr, size});
    w.push_back(Write{r.handle_ptr, made->handle});
  }
  return w;
}

}  // namespace doa4::rp::stats_enum
