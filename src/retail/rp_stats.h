// The retail online proof's answer to the game's stats read (Task 5 round 3, ruling R45): XUserReadStats, XGI message
// 0x000B0021 (application 0xFB). No SDK: the host test (tests/host/rp_stats_host_test.cpp) builds rp_stats.cpp alone;
// rp_live.cpp reads the request from guest memory, calls these functions and writes the reply.
//
// The reference (fork: src/xenia/kernel/xam/apps/xgi_app.cc:221-265, the 0x000B0021 case) checks the request in this
// order and answers the first failure with its code, writing nothing:
//   xuids_count 0 or above 101 (X_STATS_MAX_USER_COUNT, xnet.h:152)   X_E_INVALIDARG       (:229-231)
//   xuids_ptr null                                                     X_E_INVALIDARG       (:233-235)
//   specs_ptr null                                                     X_E_INVALIDARG       (:237-239)
//   specs_count 0 or above 64 (XUserMaxReadStatsSpec, xnet.h:316)     X_E_INVALIDARG       (:242-244)
//   results_ptr null                                                   X_E_INVALIDARG       (:246-248)
//   not logged on to Live                                              X_ONLINE_E_LOGON_NOT_LOGGED_ON (:251-253)
//   the result does not fit (WriteResults returns false)               X_E_INVALIDARG       (:261-263)
// and otherwise writes the result and answers X_E_SUCCESS. Here "logged on" is user 0's sign-in answer being 2 (the
// stand-in's own state); the reference asks its Live connection (user_tracker.cc:1543-1545). One check is added: a
// result address and size whose sum passes the end of the 32-bit guest space is X_E_INVALIDARG with nothing written
// (the reference would write through a translated pointer).
//
// The result's layout is WriteResults' (fork: src/xenia/kernel/json/leaderboard_object_json.cc:307-468, its bump
// allocator :25-65: each block at the next multiple of 8 from the buffer's start), every field big-endian and every
// pointer a guest address inside the buffer (structures fork: src/xenia/kernel/xnet.h:665-712):
//   offset 0                          X_USER_STATS_READ_RESULTS (0x8):  num_views, views_ptr
//   offset 8                          X_USER_STATS_VIEW[num_views] (0x10 each): view_id, total_view_rows, num_rows,
//                                     rows_ptr (0 when num_rows is 0)
//   then, view by view                X_USER_STATS_ROW[num_rows] (0x30 each): xuid (8), rank (4), 4 bytes of padding,
//                                     i64Rating (8, at +16), gamertag (16, at +24), num_columns (+40), columns_ptr (+44)
// Every byte of [results_ptr, results_ptr + results_size) is written: the result, then zeros (WriteResults first
// clears the whole buffer, :322-323). Views are written for exactly the specs the game asked for, in its order, by
// their ids (the reference writes the views its backend returns). total_view_rows is 0 (an empty leaderboard). Rows
// carry no columns (num_columns 0, columns_ptr 0) and an empty gamertag ("Rows without stats have no columns", :437).
// When the views do not fit the request is X_E_INVALIDARG and nothing is written (the reference clears the buffer
// first and then fails, :334-338); when rows do not fit, a view keeps the rows that fit and the request succeeds, as
// the reference truncates (:367-374, :460-463).
//
// Rows: for each view asked and each id asked, in that order, the rows source's row for (view, id) when it has one
// (a row with that id, rank and rating); otherwise, by the shape:
//   kRowPerId  a row with that id, rank 0 and rating 0 ("not in the leaderboard", :418) and no values (built-in answer
//              stats_rows, the default);
//   kNoRows    no row (answer stats_rows skipped): a view the source has nothing for has num_rows 0 and rows_ptr 0.
// The rows source of this build is empty (EmptyRows); Task 7's store fills it.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace doa4::rp::stats {

inline constexpr uint32_t kApp = 0xFB;           // XGI
inline constexpr uint32_t kMessage = 0x000B0021;  // XUserReadStats
inline constexpr uint32_t kRequestSize = 0x1C;   // XGI_XUSER_READ_STATS (xnet.h:665-674)
inline constexpr uint32_t kMaxIds = 101;         // X_STATS_MAX_USER_COUNT (xnet.h:152)
inline constexpr uint32_t kMaxSpecs = 64;        // XUserMaxReadStatsSpec (xnet.h:316)
inline constexpr uint32_t kMaxColumns = 64;      // X_USER_STATS_ATTRIBUTES_IN_SPEC (xnet.h:148)
inline constexpr uint32_t kSpecSize = 8 + kMaxColumns * 2;  // X_USER_STATS_SPEC, 0x88 (xnet.h:706-711)
inline constexpr uint32_t kResultsSize = 0x8, kViewSize = 0x10, kRowSize = 0x30;

inline constexpr uint32_t kSuccess = 0x00000000;        // X_E_SUCCESS
inline constexpr uint32_t kInvalidArg = 0x80070057;     // X_E_INVALIDARG
inline constexpr uint32_t kNotLoggedOn = 0x80151802;    // X_ONLINE_E_LOGON_NOT_LOGGED_ON (xnet.h:44)

// The request's seven fields (XGI_XUSER_READ_STATS), in its order.
struct Request {
  uint32_t title_id = 0, xuids_count = 0, xuids_ptr = 0, specs_count = 0, specs_ptr = 0, results_size = 0,
           results_ptr = 0;
};
// The 28 bytes of the request, big-endian.
Request DecodeRequest(std::span<const uint8_t, kRequestSize> bytes);

// The checks that need no further read (the first five of the reference and the Live check), in the reference's
// order: kSuccess when they pass, else the code of the first that fails. Only after kSuccess may the ids and the
// specs be read: their counts are then within kMaxIds and kMaxSpecs.
uint32_t CheckRequest(const Request& r, bool logged_on);

// One spec as asked: the view id and its column ids (num_column_ids clamped to kMaxColumns, as the reference reads
// them, fork: src/xenia/kernel/json/read_user_stats_object_json.cc:116-123).
struct View {
  uint32_t id = 0;
  std::vector<uint16_t> columns;
  bool operator==(const View&) const = default;
};
// `count` big-endian 64-bit ids; `count` specs of kSpecSize bytes each. Each takes exactly count * size bytes.
std::vector<uint64_t> DecodeIds(std::span<const uint8_t> bytes, uint32_t count);
std::vector<View> DecodeSpecs(std::span<const uint8_t> bytes, uint32_t count);

// A row the rows source holds for (view, id).
struct StoredRow {
  uint32_t rank = 0;
  int64_t rating = 0;
};
using RowsSource = std::function<std::optional<StoredRow>(uint32_t view, uint64_t id)>;
RowsSource EmptyRows();  // has no row for anything (this build)

enum class Shape { kRowPerId, kNoRows };
// The built-in answers (rp_answers.h): stats_read skipped gives no value (the SDK's own dispatch); otherwise
// stats_rows skipped gives kNoRows, given gives kRowPerId.
std::optional<Shape> ShapeFor(bool skip_stats_read, bool skip_stats_rows);

struct Reply {
  uint32_t code = kInvalidArg;
  std::vector<uint8_t> bytes;  // with kSuccess: exactly results_size bytes for [results_ptr, +results_size); else empty
};
// The reply to a request that passed CheckRequest, with its ids and specs read.
Reply BuildReply(const Request& r, const std::vector<uint64_t>& ids, const std::vector<View>& views, Shape shape,
                 const RowsSource& rows);

// The decoded request for the log, one line, the same text for the same request:
//   title=0x<8 hex> ids=<n> [<16 hex>,...] views=<n> [0x<8 hex>:<column ids, comma separated, or ->] ... size=0x<hex>
//   at=@<8 hex>
std::string Describe(const Request& r, const std::vector<uint64_t>& ids, const std::vector<View>& views);

}  // namespace doa4::rp::stats
