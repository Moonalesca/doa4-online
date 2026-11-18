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
// From Task 11 (build rp11a) the game's rows source is StoreRows over the meeting store's stats views (below); with no
// store, or DOA4_RP_STATS=empty (the store then reads every view as none), it has no row for anything, and the reply
// is byte for byte the reply with EmptyRows.
//
// TASK 11: THE STATS WRITE (XSessionWriteStats, XGI 0xFB message 0x000B0025) AND FLUSH (XSessionFlushStats, 0x000B0026).
// The request of both is XGI_STATS_WRITE, 0x18 bytes, big-endian (fork: src/xenia/kernel/xnet.h:1591-1597): obj_ptr at
// +0, xuid (8 bytes) at +8, num_views at +16, views_ptr at +20 (the 64-bit field is 8-aligned: the struct's asserted
// size 0x18, xnet.h:1597; the game passes length 0x18). The write reads, at views_ptr, min(num_views, 64)
// (X_STATS_MAX_VIEWS, xnet.h:150) XSESSION_VIEW_PROPERTIES of 0xC bytes (view_id, properties_count, properties_ptr;
// xnet.h:591-596), and at each view's properties_ptr min(properties_count, 64) (X_STATS_MAX_PROPERTIES_IN_VIEW,
// xnet.h:151) XUSER_PROPERTY of 0x18 bytes (fork: src/xenia/kernel/xam/user_property.h:30-39): the property id at +0,
// X_USER_DATA (alignas 8, user_data.h:67-86) at +8, so its type byte at +8 and its 8-byte value union at +16. As the
// reference's write path does (fork: src/xenia/kernel/xsession.cc:1016-1024, user_data.h:171-191), a value's size comes
// from the top four bits of the id, never from the type byte: types 0, 1 and 5 (context, int32, float) the first 4
// bytes of the union; 4 and 6 (wide string, binary) are not stored (xsession.cc:1009-1014); every other type (2, 3, 7
// and the undefined 8 to 15) all 8 bytes (user_data.h:184-190).
// A decoded view becomes a record of the meeting store (rp_meet.h Record): one key per stored property, `p` and the id
// as 8 lowercase hex digits, its value the value's bytes as lowercase hex in guest order (8 or 16 digits). The store's
// merge (Store::WriteStats) then keeps the last write of each property and the values of properties a write does not
// name, which is the reference's rule (xsession.cc:1026-1028: "Only the last write to a property is kept").
//
// The read's rows from the store (RowFromRecord): kRatingProperty maps a view to the property that is its rating. H1 of
// the Task 11 brief, from the game's title data: views 0x0E and 0x0F rate by property 0x20000018 (a 64-bit integer). For
// a view in the table whose record holds that property's key with 8 or 16 hex digits, the row's rating is the value as
// a signed integer (8 bytes as they are, 4 bytes sign-extended) and its rank is 1. THE HAND KEYS: a record's own keys
// `rating` (decimal, may be negative) and `rank` (decimal), when well formed (canonical decimal: digits, no leading zero
// but the single 0, `rating` with an optional leading - before a non-zero number, each within its field's range), are
// used in place of that field for any view, in the table or not; a malformed one counts as absent. No code writes them:
// they exist so that a guess about what the game wants back can be tested between two solo runs by editing one text
// file of the store (stats/<id>/<view>.txt, a line rank=<n> or rating=<n>), without a build. A row comes from the hand
// keys alone when the derivation gives none: then the field a hand key does not give is rank 1 or rating 0.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "rp_meet.h"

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

// ---- Task 11: the read's rows from the store ----

struct RatingProperty {
  uint32_t view;
  uint32_t property;
};
// H1 (the Task 11 brief): the views whose rating is the last written value of a property.
inline constexpr std::array<RatingProperty, 2> kRatingProperty = {{{0x0000000E, 0x20000018}, {0x0000000F, 0x20000018}}};

// The row a view's record gives (the header's rule), or no value.
std::optional<StoredRow> RowFromRecord(uint32_t view, const meet::Record& record);

// A row the store gave to a read, for the read's log line.
struct StoredHit {
  uint32_t view = 0;
  uint64_t id = 0;
  StoredRow row;
};
// A view the store could not give a record for because its file is malformed or cannot be read (Task 11 fix round).
struct StoredMiss {
  uint32_t view = 0;
  uint64_t id = 0;
  meet::StatsMiss why = meet::StatsMiss::kMalformed;  // kMalformed or kUnreadable
  bool operator==(const StoredMiss&) const = default;
};
// The store's record of (id, view), or no value, and why there is none (rp_meet.h Store::ReadStats and its `miss`).
using ReadRecord = std::function<std::optional<meet::Record>(uint64_t id, uint32_t view, meet::StatsMiss* miss)>;
// The rows source over `read`: RowFromRecord of the record it gives; each row given is appended to `hits` when it is
// not null, and each asked view whose file is malformed or unreadable to `misses` when it is not null. An empty `read`
// gives no row.
RowsSource StoreRows(ReadRecord read, std::vector<StoredHit>* hits, std::vector<StoredMiss>* misses = nullptr);
// The read line's last fields: " from_store=[0x<view 8 hex>:<id 16 hex> rank=<n> rating=<n>,...]" for the rows the
// store gave, or " from_store=none" with " (<why>)" when `none_why` is not empty; then, only when `misses` is not
// empty, " bad_files=[0x<view 8 hex>:<id 16 hex> <malformed|unreadable>, ...]" in the order the views were asked.
std::string DescribeStored(const std::vector<StoredHit>& hits, std::string_view none_why,
                           const std::vector<StoredMiss>& misses = {});

// ---- Task 11: the stats write and flush ----

inline constexpr uint32_t kWriteMessage = 0x000B0025;  // XSessionWriteStats
inline constexpr uint32_t kFlushMessage = 0x000B0026;  // XSessionFlushStats
inline constexpr uint32_t kWriteRequestSize = 0x18;    // XGI_STATS_WRITE (xnet.h:1591-1597)
inline constexpr uint32_t kMaxWriteViews = 64;         // X_STATS_MAX_VIEWS (xnet.h:150)
inline constexpr uint32_t kMaxViewProperties = 64;     // X_STATS_MAX_PROPERTIES_IN_VIEW (xnet.h:151)
inline constexpr uint32_t kWriteViewSize = 0xC;        // XSESSION_VIEW_PROPERTIES (xnet.h:591-596)
inline constexpr uint32_t kPropertySize = 0x18;        // XUSER_PROPERTY (user_property.h:30-39)

struct WriteRequest {
  uint32_t obj = 0;
  uint64_t xuid = 0;
  uint32_t num_views = 0, views_ptr = 0;
};
WriteRequest DecodeWriteRequest(std::span<const uint8_t, kWriteRequestSize> bytes);

struct WriteView {
  uint32_t id = 0, properties_count = 0, properties_ptr = 0;
  bool operator==(const WriteView&) const = default;
};
// min(asked, 64): the entries the write reads.
uint32_t TakenViews(uint32_t asked);
uint32_t TakenProperties(uint32_t asked);
// TakenViews(asked) entries of 0xC bytes, fewer when `bytes` holds fewer whole entries.
std::vector<WriteView> DecodeWriteViews(std::span<const uint8_t> bytes, uint32_t asked);

struct Property {
  uint32_t id = 0;
  uint8_t type_byte = 0;       // the byte at +8 (logged nowhere; not used for the size)
  std::vector<uint8_t> value;  // ValueSize(id) bytes from +16; empty for a type that is not stored
  bool operator==(const Property&) const = default;
};
// The bytes of a property's value: 0 for types 4 and 6 (not stored), 4 for types 0, 1 and 5, otherwise 8.
uint32_t ValueSize(uint32_t id);
// TakenProperties(asked) entries of 0x18 bytes, fewer when `bytes` holds fewer whole entries.
std::vector<Property> DecodeProperties(std::span<const uint8_t> bytes, uint32_t asked);

// "p<id as 8 lowercase hex digits>"
std::string PropertyKey(uint32_t id);
// The store's record of a view's properties: one key per property with a value (types 4 and 6 have none).
meet::Record ViewRecord(const std::vector<Property>& properties);
// Why a view's record is not put into the store, or "" when it is: xuid 0 (the reference stores nothing for it,
// xsession.cc:922-932), or a record with no key.
std::string NotStoredWhy(uint64_t xuid, const meet::Record& record);

// What the store did with a view's record, for its log line.
struct StoreResult {
  enum class Kind { kStored, kRefused, kOff, kNotAttempted };
  Kind kind = Kind::kNotAttempted;
  std::string reason;  // kRefused: the store's reason; kNotAttempted: why
  bool replaced_malformed = false;  // kStored: the view's file did not parse and was replaced whole (Task 11 fix round)
};

// The log lines' text, whole from "stand-in " (rp_live.h has the shapes). `raw` is the request's 24 bytes, none when
// they could not be read (then only `started`, the code and `why` are printed); `started` is the frame of the call
// (the line's own "f=" prefix is the frame the answer ran in). A property is printed as its store key, its type
// digit and its value hex as stored, a type 1 or 2 value also as a signed decimal in parentheses; a string or binary
// as "not-stored".
std::string WriteLine(const std::optional<std::array<uint8_t, kWriteRequestSize>>& raw, uint32_t views_taken,
                      uint32_t started, uint32_t code, std::string_view why);
std::string WriteViewLine(uint64_t xuid, const WriteView& view, const std::vector<Property>& properties,
                          const StoreResult& store);
std::string FlushLine(const std::optional<std::array<uint8_t, kWriteRequestSize>>& raw, uint32_t started,
                      uint32_t code, std::string_view why);

}  // namespace doa4::rp::stats
