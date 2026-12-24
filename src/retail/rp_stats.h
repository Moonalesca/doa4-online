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
// carry an empty gamertag. A row without columns has num_columns 0 and columns_ptr 0 ("Rows without stats have no
// columns", :438-441). THE COLUMNS (Task 11 cols round): after all of a view's rows, for each of its rows in row order
// that has columns, one array of X_USER_STATS_COLUMN (0x18 each, xnet.h:684-688: column_id 16-bit at +0, then
// X_USER_DATA, alignas 8 (user_data.h:67-86): its type byte at +8 and its 8-byte value union at +16, a 4-byte value in
// the union's first 4 bytes) at the next multiple of 8 (:398-411); the row's num_columns at +40 and columns_ptr at +44
// point at it (:445-446). The next view's rows come after the last of these arrays.
// When the views do not fit the request is X_E_INVALIDARG and nothing is written (the reference clears the buffer
// first and then fails, :334-340); when rows do not fit, a view keeps the rows that fit and the request succeeds, as
// the reference truncates (:361-372, :462-465); when a row's column array does not fit, that row keeps no column
// (num_columns 0, columns_ptr 0) and the next row's smaller array may still fit, and the request succeeds (:405-410,
// :439-441). Reply::rows_cut and Reply::columns_cut count what was left out.
//
// Rows: for each view asked and each id asked, in that order, the rows source's row for (view, id, the view's asked
// column ids) when it has one (a row with that id, rank, rating and columns); otherwise, by the shape:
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
// merge (Store::WriteStats) keeps the values of properties a write does not name. THE SUM (Task 11 cols round): a
// written property whose (view, property) the title table (kTitleColumns, below) marks "sum" is stored as the old
// stored value plus the written value (AddHex: 8 digits add as 32-bit, 16 as 64-bit, two's complement, wrapping); every
// other property (a "last" one, one the view's table does not hold, any property of a view not in the table) is stored
// as written. With no old value (no file, no such key, a malformed file replaced whole) or an old value that is not hex
// of the written value's length, the written value is stored and the write's view line says which case it was. The
// read of the old value, the sum and the write are one step under the store's lock (SumCombine is the Store's combine,
// rp_meet.h Store::WriteStats). Stand-in: the reference's session keeps the last write of each property and the backend
// aggregates at the flush (xsession.cc:1026-1028, "Only the last write to a property is kept"); the two agree while
// every write is flushed before the same property is written again, as the game does (rp11a's run of two fights).
//
// The read's rows from the store (RowFromRecord), by the title table: a view's record gives a row when the view is in
// the table and the record holds, with 8 or 16 hex digits, at least one property of that view's table; the row's rank is
// 1 and its rating the value of the view's rating property (its column 65534) as a signed integer (8 bytes as they are,
// 4 bytes sign-extended), 0 when the record does not hold it. The row carries one column per column id the read asked
// for that the view's table holds, in the order asked: the id, the type byte of the property id's top four bits (with
// context ids, top nibble 0, emitted as INT32 = 1 because X_USER_STATS_COLUMN / DOA4's stats_GetColumnValue 0x824443F0
// only reads INT32 and INT64 and the game's own write templates tag context columns as INT32; fork:
// src/xenia/kernel/xam/user_data.h:35-45) and the stored value (a 4-byte type's value in the first 4 bytes of the
// 8, the rest zero). A property the record does not hold is given as type UNSET (0xFF) with a zero value: the
// reference's backend returns UNSET for a requested column without stats (fork:
// src/xenia/kernel/json/leaderboard_object_json.cc:191-195), and WriteResults copies the column as it comes (:456-457).
// An asked id the view's table does not hold, the system ids 65533, 65534 and 65535 (gamertag, rating, rank; the
// reference never gives them as columns, :68-80, :385-387) and a string or binary property (:389-392) are left out of
// the row and named in the read's log line (StoredRow::left_out). THE HAND KEYS: a record's own keys
// `rating` (decimal, may be negative) and `rank` (decimal), when well formed (canonical decimal: digits, no leading zero
// but the single 0, `rating` with an optional leading - before a non-zero number, each within its field's range), are
// used in place of that field for any view, in the table or not; a malformed one counts as absent. No code writes them:
// they exist so that a guess about what the game wants back can be tested between two solo runs by editing one text
// file of the store (stats/<id>/<view>.txt, a line rank=<n> or rating=<n>), without a build. A row comes from the hand
// keys alone when the derivation gives none: then the field a hand key does not give is rank 1 or rating 0.
// THE ANSWERED COLUMNS (Task 11 mark round, ruling R159): on a row the store gives (by the rule above, hand keys
// included), an asked column listed in kAnsweredColumns is given the listed value, with the type and size of the title
// table's property for it, whatever the record holds: the property absent, 0, any other value or malformed. Today one:
// view 0x0D column 1 (property 0x2000000D, type 2) = 1. Every other column, the row's rank and rating, every other view
// and a read that did not ask for that column are as above; a record that gives no row gives none (no row is made up,
// R159 (3)), with ONE exception online (M1 session identity round, R298): on DOA4_RP=online's stats READ, the player's
// own row of a view for which no record came back is read from MadeUpOwnRecord(view) (today view 0x0D only, the record
// {rank=1}: column 1 answered, every other column unset; never a board page's row, never the stats enumerator's own
// row). Nothing is written to the store: the game's own later write of the property is stored as any other
// (summed, THE SUM). The
// read's log line marks the column "(stand-in)" when its value replaced what the record holds, not when the record
// already holds the value with the property's own length (16 hex digits for type 2). Why: with column 1 unset or 0 the
// game offers to reset the player's battle stats on entering DOA ONLINE (rp11b, ledger R157 (3)); after the game's own
// write of 1 (Don't Reset, then Yes) it did not (R158 (2)); the user's word (R159): the stand-in answers that mark for
// everyone. Stand-in: decided by the user, not taken from the reference, whose backend gives what is stored. Not known:
// what a real board held for a player here, what the game's Reset choice writes, and whether the game reads the column
// anywhere but that offer.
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

// One column of a row (X_USER_STATS_COLUMN, xnet.h:684-688): the column id, the X_USER_DATA type byte and the value
// union's 8 bytes as one big-endian number (a 4-byte value in the high half: the union's first 4 bytes).
inline constexpr uint32_t kColumnSize = 0x18;
inline constexpr uint8_t kTypeUnset = 0xFF;  // X_USER_DATA_TYPE::UNSET (fork: src/xenia/kernel/xam/user_data.h:44)
struct Column {
  uint16_t id = 0;
  uint8_t type = 0;
  uint64_t value = 0;
  bool bad = false;  // UNSET because the record holds the key with a value that is not 8 or 16 hex digits (log only)
  bool answered = false;  // the stand-in's answer (kAnsweredColumns) in place of what the record holds (log only)
  bool operator==(const Column&) const = default;
};
// A row the rows source holds for (view, id): rank, rating, the columns given in the order asked, and the asked column
// ids left out (for the read's log line only).
struct StoredRow {
  uint32_t rank = 0;
  int64_t rating = 0;
  std::vector<Column> columns;
  std::vector<uint16_t> left_out;
  // Real online Task 16b (R150): the row's gamertag, written by BuildReply at +24 as ASCII, at most kMaxGamertag bytes,
  // NUL-padded to the field's 16 (a board page's row; empty, i.e. 16 zeros, for every row of the proof's own)
  std::string name;
};
inline constexpr size_t kGamertagSize = 16;  // X_USER_STATS_ROW.szGamertag, CHAR[16]
inline constexpr size_t kMaxGamertag = 15;   // so the field always ends in a NUL (names are 1-15 bytes, WIRE.md str15)
// (view id, id, the column ids the read asked for that view, in its order)
using RowsSource =
    std::function<std::optional<StoredRow>(uint32_t view, uint64_t id, const std::vector<uint16_t>& columns)>;
RowsSource EmptyRows();  // has no row for anything

enum class Shape { kRowPerId, kNoRows };
// The built-in answers (rp_answers.h): stats_read skipped gives no value (the SDK's own dispatch); otherwise
// stats_rows skipped gives kNoRows, given gives kRowPerId.
std::optional<Shape> ShapeFor(bool skip_stats_read, bool skip_stats_rows);

struct Reply {
  uint32_t code = kInvalidArg;
  std::vector<uint8_t> bytes;  // with kSuccess: exactly results_size bytes for [results_ptr, +results_size); else empty
  uint32_t rows_cut = 0;     // rows the source or the shape gave that did not fit (Task 11 cols round)
  uint32_t columns_cut = 0;  // rows written whose column array did not fit (they carry no column)
};
// The reply to a request that passed CheckRequest, with its ids and specs read.
Reply BuildReply(const Request& r, const std::vector<uint64_t>& ids, const std::vector<View>& views, Shape shape,
                 const RowsSource& rows);

// The decoded request for the log, one line, the same text for the same request:
//   title=0x<8 hex> ids=<n> [<16 hex>,...] views=<n> [0x<8 hex>:<column ids, comma separated, or ->] ... size=0x<hex>
//   at=@<8 hex>
std::string Describe(const Request& r, const std::vector<uint64_t>& ids, const std::vector<View>& views);

// " cut=[rows <n>, column arrays <m>]" when the reply left out a row or a row's columns for want of room, else "".
std::string DescribeCut(const Reply& reply);

// ---- Task 11 cols round: the title table ----

// One column of a stats view as the game's title data defines it: the view, the column id a read asks for (65534 is
// the view's rating), the property the game writes for it, and whether the backend sums the written values (title
// aggregation 0x8003; otherwise 0x8001, the last written value; fork: src/xenia/kernel/xam/xdbf/spa_info.h:68-70).
struct TitleColumn {
  uint32_t view;
  uint16_t column;
  uint32_t property;
  bool sum;
};
inline constexpr uint16_t kRatingColumn = 0xFFFE;    // RatingAttributeId (fork: xam/xdbf/spa_info.h:82)
inline constexpr uint16_t kRankColumn = 0xFFFF;      // RankAttributeId (:81)
inline constexpr uint16_t kGamertagColumn = 0xFFFD;  // GamertagAttributeId (:83)
// Every stats view of the title data (0x01 to 0x22; real online Task 16b, ruling R146: until then only the views the
// game reads or writes in the proof, 0x0B to 0x11, 0x18, 0x19, 0x1A, 0x1E, 0x1F), in the title data's order, the rank
// (65535) and gamertag (65533) columns left out: numbers only (ruling R154). Generated from the title data by a script
// kept outside the repository (the Task 11 cols round's work folder; Task 16b's copy in its own); not edited by hand.
// BEGIN GENERATED TITLE TABLE
inline constexpr std::array<TitleColumn, 555> kTitleColumns = {{
    {0x00000001, 1, 0x10000005, false}, {0x00000001, 2, 0x00000005, false}, {0x00000001, 3, 0x00000006, false},
    {0x00000001, 65534, 0x20000006, false}, {0x00000002, 1, 0x10000005, false}, {0x00000002, 2, 0x00000005, false},
    {0x00000002, 3, 0x00000006, false}, {0x00000002, 4, 0x00000007, false}, {0x00000002, 65534, 0x20000006, false},
    {0x00000003, 1, 0x10000008, false}, {0x00000003, 2, 0x00000005, false}, {0x00000003, 3, 0x00000006, false},
    {0x00000003, 65534, 0x20000007, false}, {0x00000004, 1, 0x10000008, false}, {0x00000004, 2, 0x00000005, false},
    {0x00000004, 3, 0x00000006, false}, {0x00000004, 65534, 0x20000007, false}, {0x00000005, 1, 0x10000008, false},
    {0x00000005, 2, 0x00000005, false}, {0x00000005, 3, 0x00000006, false}, {0x00000005, 65534, 0x20000007, false},
    {0x00000006, 1, 0x10000008, false}, {0x00000006, 2, 0x00000005, false}, {0x00000006, 3, 0x00000006, false},
    {0x00000006, 65534, 0x20000007, false}, {0x00000007, 1, 0x10000008, false}, {0x00000007, 2, 0x00000005, false},
    {0x00000007, 3, 0x00000006, false}, {0x00000007, 4, 0x00000007, false}, {0x00000007, 65534, 0x20000007, false},
    {0x00000008, 1, 0x10000008, false}, {0x00000008, 2, 0x00000005, false}, {0x00000008, 3, 0x00000006, false},
    {0x00000008, 4, 0x00000007, false}, {0x00000008, 65534, 0x20000007, false}, {0x00000009, 1, 0x10000008, false},
    {0x00000009, 2, 0x00000005, false}, {0x00000009, 3, 0x00000006, false}, {0x00000009, 4, 0x00000007, false},
    {0x00000009, 65534, 0x20000007, false}, {0x0000000A, 1, 0x10000008, false}, {0x0000000A, 2, 0x00000005, false},
    {0x0000000A, 3, 0x00000006, false}, {0x0000000A, 4, 0x00000007, false}, {0x0000000A, 65534, 0x20000007, false},
    {0x0000000B, 1, 0x00000005, false}, {0x0000000B, 2, 0x20000009, true}, {0x0000000B, 3, 0x2000000A, true},
    {0x0000000B, 4, 0x2000000B, true}, {0x0000000B, 65534, 0x2000000C, false}, {0x0000000C, 1, 0x00000005, false},
    {0x0000000C, 2, 0x20000009, true}, {0x0000000C, 3, 0x2000000A, true}, {0x0000000C, 4, 0x2000000B, true},
    {0x0000000C, 65534, 0x2000000C, false}, {0x0000000D, 1, 0x2000000D, true}, {0x0000000D, 2, 0x2000000E, true},
    {0x0000000D, 3, 0x2000000F, true}, {0x0000000D, 4, 0x20000011, true}, {0x0000000D, 5, 0x20000010, true},
    {0x0000000D, 6, 0x20000012, true}, {0x0000000D, 7, 0x10000013, true}, {0x0000000D, 8, 0x10000014, true},
    {0x0000000D, 65534, 0x20000015, true}, {0x0000000D, 9, 0x00000005, false}, {0x0000000E, 1, 0x00000005, false},
    {0x0000000E, 65534, 0x20000018, false}, {0x0000000E, 2, 0x20000015, false}, {0x0000000F, 1, 0x00000005, false},
    {0x0000000F, 65534, 0x20000018, false}, {0x0000000F, 2, 0x20000015, false}, {0x00000010, 1, 0x00000005, false},
    {0x00000010, 2, 0x20000009, true}, {0x00000010, 3, 0x2000000A, true}, {0x00000010, 4, 0x2000000B, true},
    {0x00000010, 65534, 0x2000000C, false}, {0x00000011, 1, 0x00000005, false}, {0x00000011, 2, 0x20000009, true},
    {0x00000011, 3, 0x2000000A, true}, {0x00000011, 4, 0x2000000B, true}, {0x00000011, 65534, 0x2000000C, false},
    {0x00000012, 1, 0x2000001A, false}, {0x00000012, 2, 0x20000019, false}, {0x00000012, 3, 0x2000001B, false},
    {0x00000012, 4, 0x2000001C, false}, {0x00000012, 5, 0x2000001D, false}, {0x00000012, 6, 0x2000001E, false},
    {0x00000012, 7, 0x2000001F, false}, {0x00000012, 8, 0x20000020, false}, {0x00000012, 9, 0x20000021, false},
    {0x00000012, 10, 0x20000022, false}, {0x00000012, 11, 0x20000023, false}, {0x00000012, 12, 0x20000024, false},
    {0x00000012, 13, 0x20000025, false}, {0x00000012, 14, 0x20000026, false}, {0x00000012, 15, 0x20000027, false},
    {0x00000012, 16, 0x20000028, false}, {0x00000012, 17, 0x20000029, false}, {0x00000012, 18, 0x2000002A, false},
    {0x00000012, 19, 0x2000002B, false}, {0x00000012, 20, 0x2000002C, false}, {0x00000012, 21, 0x2000002D, false},
    {0x00000012, 22, 0x2000002E, false}, {0x00000012, 23, 0x2000002F, false}, {0x00000012, 24, 0x20000030, false},
    {0x00000012, 25, 0x20000031, false}, {0x00000012, 26, 0x20000032, false}, {0x00000012, 27, 0x20000033, false},
    {0x00000012, 28, 0x20000034, false}, {0x00000012, 29, 0x20000035, false}, {0x00000012, 30, 0x20000036, false},
    {0x00000012, 31, 0x20000037, false}, {0x00000012, 32, 0x20000038, false}, {0x00000012, 33, 0x20000039, false},
    {0x00000012, 34, 0x2000003A, false}, {0x00000012, 35, 0x2000003B, false}, {0x00000012, 36, 0x2000003C, false},
    {0x00000012, 37, 0x2000003D, false}, {0x00000012, 38, 0x2000003E, false}, {0x00000012, 39, 0x2000003F, false},
    {0x00000012, 40, 0x20000040, false}, {0x00000012, 41, 0x20000041, false}, {0x00000012, 42, 0x20000042, false},
    {0x00000012, 43, 0x20000043, false}, {0x00000012, 44, 0x20000044, false}, {0x00000012, 45, 0x20000045, false},
    {0x00000012, 46, 0x20000046, false}, {0x00000012, 65534, 0x20000047, false}, {0x00000013, 1, 0x2000001A, false},
    {0x00000013, 2, 0x20000019, false}, {0x00000013, 3, 0x2000001B, false}, {0x00000013, 4, 0x2000001C, false},
    {0x00000013, 5, 0x2000001D, false}, {0x00000013, 6, 0x2000001E, false}, {0x00000013, 7, 0x2000001F, false},
    {0x00000013, 8, 0x20000020, false}, {0x00000013, 9, 0x20000021, false}, {0x00000013, 10, 0x20000022, false},
    {0x00000013, 11, 0x20000023, false}, {0x00000013, 12, 0x20000024, false}, {0x00000013, 13, 0x20000025, false},
    {0x00000013, 14, 0x20000026, false}, {0x00000013, 15, 0x20000027, false}, {0x00000013, 16, 0x20000028, false},
    {0x00000013, 17, 0x20000029, false}, {0x00000013, 18, 0x2000002A, false}, {0x00000013, 19, 0x2000002B, false},
    {0x00000013, 20, 0x2000002C, false}, {0x00000013, 21, 0x2000002D, false}, {0x00000013, 22, 0x2000002E, false},
    {0x00000013, 23, 0x2000002F, false}, {0x00000013, 24, 0x20000030, false}, {0x00000013, 25, 0x20000031, false},
    {0x00000013, 26, 0x20000032, false}, {0x00000013, 27, 0x20000033, false}, {0x00000013, 28, 0x20000034, false},
    {0x00000013, 29, 0x20000035, false}, {0x00000013, 30, 0x20000036, false}, {0x00000013, 31, 0x20000037, false},
    {0x00000013, 32, 0x20000038, false}, {0x00000013, 33, 0x20000039, false}, {0x00000013, 34, 0x2000003A, false},
    {0x00000013, 35, 0x2000003B, false}, {0x00000013, 36, 0x2000003C, false}, {0x00000013, 37, 0x2000003D, false},
    {0x00000013, 38, 0x2000003E, false}, {0x00000013, 39, 0x2000003F, false}, {0x00000013, 40, 0x20000040, false},
    {0x00000013, 41, 0x20000041, false}, {0x00000013, 42, 0x20000042, false}, {0x00000013, 43, 0x20000043, false},
    {0x00000013, 44, 0x20000044, false}, {0x00000013, 45, 0x20000045, false}, {0x00000013, 46, 0x20000046, false},
    {0x00000013, 65534, 0x20000047, false}, {0x00000014, 1, 0x2000001A, false}, {0x00000014, 2, 0x20000019, false},
    {0x00000014, 3, 0x2000001B, false}, {0x00000014, 4, 0x2000001C, false}, {0x00000014, 5, 0x2000001D, false},
    {0x00000014, 6, 0x2000001E, false}, {0x00000014, 7, 0x2000001F, false}, {0x00000014, 8, 0x20000020, false},
    {0x00000014, 9, 0x20000021, false}, {0x00000014, 10, 0x20000022, false}, {0x00000014, 11, 0x20000023, false},
    {0x00000014, 12, 0x20000024, false}, {0x00000014, 13, 0x20000025, false}, {0x00000014, 14, 0x20000026, false},
    {0x00000014, 15, 0x20000027, false}, {0x00000014, 16, 0x20000028, false}, {0x00000014, 17, 0x20000029, false},
    {0x00000014, 18, 0x2000002A, false}, {0x00000014, 19, 0x2000002B, false}, {0x00000014, 20, 0x2000002C, false},
    {0x00000014, 21, 0x2000002D, false}, {0x00000014, 22, 0x2000002E, false}, {0x00000014, 23, 0x2000002F, false},
    {0x00000014, 24, 0x20000030, false}, {0x00000014, 25, 0x20000031, false}, {0x00000014, 26, 0x20000032, false},
    {0x00000014, 27, 0x20000033, false}, {0x00000014, 28, 0x20000034, false}, {0x00000014, 29, 0x20000035, false},
    {0x00000014, 30, 0x20000036, false}, {0x00000014, 31, 0x20000037, false}, {0x00000014, 32, 0x20000038, false},
    {0x00000014, 33, 0x20000039, false}, {0x00000014, 34, 0x2000003A, false}, {0x00000014, 35, 0x2000003B, false},
    {0x00000014, 36, 0x2000003C, false}, {0x00000014, 37, 0x2000003D, false}, {0x00000014, 38, 0x2000003E, false},
    {0x00000014, 39, 0x2000003F, false}, {0x00000014, 40, 0x20000040, false}, {0x00000014, 41, 0x20000041, false},
    {0x00000014, 42, 0x20000042, false}, {0x00000014, 43, 0x20000043, false}, {0x00000014, 44, 0x20000044, false},
    {0x00000014, 45, 0x20000045, false}, {0x00000014, 46, 0x20000046, false}, {0x00000014, 65534, 0x20000047, false},
    {0x00000015, 1, 0x2000001A, false}, {0x00000015, 2, 0x20000019, false}, {0x00000015, 3, 0x2000001B, false},
    {0x00000015, 4, 0x2000001C, false}, {0x00000015, 5, 0x2000001D, false}, {0x00000015, 6, 0x2000001E, false},
    {0x00000015, 7, 0x2000001F, false}, {0x00000015, 8, 0x20000020, false}, {0x00000015, 9, 0x20000021, false},
    {0x00000015, 10, 0x20000022, false}, {0x00000015, 11, 0x20000023, false}, {0x00000015, 12, 0x20000024, false},
    {0x00000015, 13, 0x20000025, false}, {0x00000015, 14, 0x20000026, false}, {0x00000015, 15, 0x20000027, false},
    {0x00000015, 16, 0x20000028, false}, {0x00000015, 17, 0x20000029, false}, {0x00000015, 18, 0x2000002A, false},
    {0x00000015, 19, 0x2000002B, false}, {0x00000015, 20, 0x2000002C, false}, {0x00000015, 21, 0x2000002D, false},
    {0x00000015, 22, 0x2000002E, false}, {0x00000015, 23, 0x2000002F, false}, {0x00000015, 24, 0x20000030, false},
    {0x00000015, 25, 0x20000031, false}, {0x00000015, 26, 0x20000032, false}, {0x00000015, 27, 0x20000033, false},
    {0x00000015, 28, 0x20000034, false}, {0x00000015, 29, 0x20000035, false}, {0x00000015, 30, 0x20000036, false},
    {0x00000015, 31, 0x20000037, false}, {0x00000015, 32, 0x20000038, false}, {0x00000015, 33, 0x20000039, false},
    {0x00000015, 34, 0x2000003A, false}, {0x00000015, 35, 0x2000003B, false}, {0x00000015, 36, 0x2000003C, false},
    {0x00000015, 37, 0x2000003D, false}, {0x00000015, 38, 0x2000003E, false}, {0x00000015, 39, 0x2000003F, false},
    {0x00000015, 40, 0x20000040, false}, {0x00000015, 41, 0x20000041, false}, {0x00000015, 42, 0x20000042, false},
    {0x00000015, 43, 0x20000043, false}, {0x00000015, 44, 0x20000044, false}, {0x00000015, 45, 0x20000045, false},
    {0x00000015, 46, 0x20000046, false}, {0x00000015, 65534, 0x20000047, false}, {0x00000016, 1, 0x2000001A, true},
    {0x00000016, 2, 0x20000019, true}, {0x00000016, 3, 0x2000001B, true}, {0x00000016, 4, 0x2000001C, true},
    {0x00000016, 5, 0x2000001D, true}, {0x00000016, 6, 0x2000001E, true}, {0x00000016, 7, 0x2000001F, true},
    {0x00000016, 8, 0x20000020, true}, {0x00000016, 9, 0x20000021, true}, {0x00000016, 10, 0x20000022, true},
    {0x00000016, 11, 0x20000023, true}, {0x00000016, 12, 0x20000024, true}, {0x00000016, 13, 0x20000025, true},
    {0x00000016, 14, 0x20000026, true}, {0x00000016, 15, 0x20000027, true}, {0x00000016, 16, 0x20000028, true},
    {0x00000016, 17, 0x20000029, true}, {0x00000016, 18, 0x2000002A, true}, {0x00000016, 19, 0x2000002B, true},
    {0x00000016, 20, 0x2000002C, true}, {0x00000016, 21, 0x2000002D, true}, {0x00000016, 22, 0x2000002E, true},
    {0x00000016, 23, 0x2000002F, true}, {0x00000016, 24, 0x20000030, true}, {0x00000016, 25, 0x20000031, true},
    {0x00000016, 26, 0x20000032, true}, {0x00000016, 27, 0x20000033, true}, {0x00000016, 28, 0x20000034, true},
    {0x00000016, 29, 0x20000035, true}, {0x00000016, 30, 0x20000036, true}, {0x00000016, 31, 0x20000037, true},
    {0x00000016, 32, 0x20000038, true}, {0x00000016, 33, 0x20000039, true}, {0x00000016, 34, 0x2000003A, true},
    {0x00000016, 35, 0x2000003B, true}, {0x00000016, 36, 0x2000003C, true}, {0x00000016, 37, 0x2000003D, true},
    {0x00000016, 38, 0x2000003E, true}, {0x00000016, 39, 0x2000003F, true}, {0x00000016, 40, 0x20000040, true},
    {0x00000016, 41, 0x20000041, true}, {0x00000016, 42, 0x20000042, true}, {0x00000016, 43, 0x20000043, true},
    {0x00000016, 44, 0x20000044, true}, {0x00000016, 45, 0x20000045, true}, {0x00000016, 46, 0x20000046, true},
    {0x00000016, 65534, 0x20000047, false}, {0x00000017, 1, 0x2000001A, true}, {0x00000017, 2, 0x20000019, true},
    {0x00000017, 3, 0x2000001B, true}, {0x00000017, 4, 0x2000001C, true}, {0x00000017, 5, 0x2000001D, true},
    {0x00000017, 6, 0x2000001E, true}, {0x00000017, 7, 0x2000001F, true}, {0x00000017, 8, 0x20000020, true},
    {0x00000017, 9, 0x20000021, true}, {0x00000017, 10, 0x20000022, true}, {0x00000017, 11, 0x20000023, true},
    {0x00000017, 12, 0x20000024, true}, {0x00000017, 13, 0x20000025, true}, {0x00000017, 14, 0x20000026, true},
    {0x00000017, 15, 0x20000027, true}, {0x00000017, 16, 0x20000028, true}, {0x00000017, 17, 0x20000029, true},
    {0x00000017, 18, 0x2000002A, true}, {0x00000017, 19, 0x2000002B, true}, {0x00000017, 20, 0x2000002C, true},
    {0x00000017, 21, 0x2000002D, true}, {0x00000017, 22, 0x2000002E, true}, {0x00000017, 23, 0x2000002F, true},
    {0x00000017, 24, 0x20000030, true}, {0x00000017, 25, 0x20000031, true}, {0x00000017, 26, 0x20000032, true},
    {0x00000017, 27, 0x20000033, true}, {0x00000017, 28, 0x20000034, true}, {0x00000017, 29, 0x20000035, true},
    {0x00000017, 30, 0x20000036, true}, {0x00000017, 31, 0x20000037, true}, {0x00000017, 32, 0x20000038, true},
    {0x00000017, 33, 0x20000039, true}, {0x00000017, 34, 0x2000003A, true}, {0x00000017, 35, 0x2000003B, true},
    {0x00000017, 36, 0x2000003C, true}, {0x00000017, 37, 0x2000003D, true}, {0x00000017, 38, 0x2000003E, true},
    {0x00000017, 39, 0x2000003F, true}, {0x00000017, 40, 0x20000040, true}, {0x00000017, 41, 0x20000041, true},
    {0x00000017, 42, 0x20000042, true}, {0x00000017, 43, 0x20000043, true}, {0x00000017, 44, 0x20000044, true},
    {0x00000017, 45, 0x20000045, true}, {0x00000017, 46, 0x20000046, true}, {0x00000017, 65534, 0x20000047, false},
    {0x00000018, 1, 0x2000001A, true}, {0x00000018, 2, 0x20000019, true}, {0x00000018, 3, 0x2000001B, true},
    {0x00000018, 4, 0x2000001C, true}, {0x00000018, 5, 0x2000001D, true}, {0x00000018, 6, 0x2000001E, true},
    {0x00000018, 7, 0x2000001F, true}, {0x00000018, 8, 0x20000020, true}, {0x00000018, 9, 0x20000021, true},
    {0x00000018, 10, 0x20000022, true}, {0x00000018, 11, 0x20000023, true}, {0x00000018, 12, 0x20000024, true},
    {0x00000018, 13, 0x20000025, true}, {0x00000018, 14, 0x20000026, true}, {0x00000018, 15, 0x20000027, true},
    {0x00000018, 16, 0x20000028, true}, {0x00000018, 17, 0x20000029, true}, {0x00000018, 18, 0x2000002A, true},
    {0x00000018, 19, 0x2000002B, true}, {0x00000018, 20, 0x2000002C, true}, {0x00000018, 21, 0x2000002D, true},
    {0x00000018, 22, 0x2000002E, true}, {0x00000018, 23, 0x2000002F, true}, {0x00000018, 24, 0x20000030, true},
    {0x00000018, 25, 0x20000031, true}, {0x00000018, 26, 0x20000032, true}, {0x00000018, 27, 0x20000033, true},
    {0x00000018, 28, 0x20000034, true}, {0x00000018, 29, 0x20000035, true}, {0x00000018, 30, 0x20000036, true},
    {0x00000018, 31, 0x20000037, true}, {0x00000018, 32, 0x20000038, true}, {0x00000018, 33, 0x20000039, true},
    {0x00000018, 34, 0x2000003A, true}, {0x00000018, 35, 0x2000003B, true}, {0x00000018, 36, 0x2000003C, true},
    {0x00000018, 37, 0x2000003D, true}, {0x00000018, 38, 0x2000003E, true}, {0x00000018, 39, 0x2000003F, true},
    {0x00000018, 40, 0x20000040, true}, {0x00000018, 41, 0x20000041, true}, {0x00000018, 42, 0x20000042, true},
    {0x00000018, 43, 0x20000043, true}, {0x00000018, 44, 0x20000044, true}, {0x00000018, 45, 0x20000045, true},
    {0x00000018, 46, 0x20000046, true}, {0x00000018, 65534, 0x20000047, false}, {0x00000019, 1, 0x2000001A, true},
    {0x00000019, 2, 0x20000019, true}, {0x00000019, 3, 0x2000001B, true}, {0x00000019, 4, 0x2000001C, true},
    {0x00000019, 5, 0x2000001D, true}, {0x00000019, 6, 0x2000001E, true}, {0x00000019, 7, 0x2000001F, true},
    {0x00000019, 8, 0x20000020, true}, {0x00000019, 9, 0x20000021, true}, {0x00000019, 10, 0x20000022, true},
    {0x00000019, 11, 0x20000023, true}, {0x00000019, 12, 0x20000024, true}, {0x00000019, 13, 0x20000025, true},
    {0x00000019, 14, 0x20000026, true}, {0x00000019, 15, 0x20000027, true}, {0x00000019, 16, 0x20000028, true},
    {0x00000019, 17, 0x20000029, true}, {0x00000019, 18, 0x2000002A, true}, {0x00000019, 19, 0x2000002B, true},
    {0x00000019, 20, 0x2000002C, true}, {0x00000019, 21, 0x2000002D, true}, {0x00000019, 22, 0x2000002E, true},
    {0x00000019, 23, 0x2000002F, true}, {0x00000019, 24, 0x20000030, true}, {0x00000019, 25, 0x20000031, true},
    {0x00000019, 26, 0x20000032, true}, {0x00000019, 27, 0x20000033, true}, {0x00000019, 28, 0x20000034, true},
    {0x00000019, 29, 0x20000035, true}, {0x00000019, 30, 0x20000036, true}, {0x00000019, 31, 0x20000037, true},
    {0x00000019, 32, 0x20000038, true}, {0x00000019, 33, 0x20000039, true}, {0x00000019, 34, 0x2000003A, true},
    {0x00000019, 35, 0x2000003B, true}, {0x00000019, 36, 0x2000003C, true}, {0x00000019, 37, 0x2000003D, true},
    {0x00000019, 38, 0x2000003E, true}, {0x00000019, 39, 0x2000003F, true}, {0x00000019, 40, 0x20000040, true},
    {0x00000019, 41, 0x20000041, true}, {0x00000019, 42, 0x20000042, true}, {0x00000019, 43, 0x20000043, true},
    {0x00000019, 44, 0x20000044, true}, {0x00000019, 45, 0x20000045, true}, {0x00000019, 46, 0x20000046, true},
    {0x00000019, 65534, 0x20000047, false}, {0x0000001A, 65534, 0x20000015, false}, {0x0000001A, 1, 0x20000048, false},
    {0x0000001A, 2, 0x20000049, false}, {0x0000001A, 3, 0x2000004A, false}, {0x0000001A, 4, 0x2000004B, false},
    {0x0000001A, 5, 0x2000004C, false}, {0x0000001A, 6, 0x2000004D, false}, {0x0000001A, 7, 0x2000004E, false},
    {0x0000001A, 8, 0x2000004F, false}, {0x0000001A, 9, 0x20000050, false}, {0x0000001A, 10, 0x20000051, false},
    {0x0000001A, 11, 0x20000052, false}, {0x0000001A, 12, 0x20000053, false}, {0x0000001A, 13, 0x20000054, false},
    {0x0000001A, 14, 0x20000055, false}, {0x0000001A, 15, 0x20000056, false}, {0x0000001A, 16, 0x20000057, false},
    {0x0000001A, 17, 0x20000058, false}, {0x0000001A, 18, 0x20000059, false}, {0x0000001A, 19, 0x2000005A, false},
    {0x0000001A, 20, 0x2000005B, false}, {0x0000001A, 21, 0x2000005C, false}, {0x0000001A, 22, 0x2000005D, false},
    {0x0000001A, 23, 0x2000005E, false}, {0x0000001A, 24, 0x2000005F, false}, {0x0000001A, 25, 0x20000060, false},
    {0x0000001A, 26, 0x20000061, false}, {0x0000001A, 27, 0x20000062, false}, {0x0000001A, 28, 0x20000063, false},
    {0x0000001A, 29, 0x20000064, false}, {0x0000001A, 30, 0x20000065, false}, {0x0000001A, 31, 0x20000066, false},
    {0x0000001A, 32, 0x20000067, false}, {0x0000001A, 33, 0x20000068, false}, {0x0000001A, 34, 0x20000069, false},
    {0x0000001A, 35, 0x2000006A, false}, {0x0000001A, 36, 0x2000006B, false}, {0x0000001A, 37, 0x2000006C, false},
    {0x0000001A, 38, 0x2000006D, false}, {0x0000001A, 39, 0x2000006E, false}, {0x0000001A, 40, 0x2000006F, false},
    {0x0000001A, 41, 0x20000070, false}, {0x0000001A, 42, 0x20000071, false}, {0x0000001A, 43, 0x20000072, false},
    {0x0000001A, 44, 0x20000073, false}, {0x0000001A, 45, 0x20000074, false}, {0x0000001A, 46, 0x20000075, false},
    {0x0000001A, 47, 0x20000076, false}, {0x0000001A, 48, 0x20000077, false}, {0x0000001A, 49, 0x20000078, false},
    {0x0000001A, 50, 0x20000079, false}, {0x0000001A, 51, 0x2000007A, false}, {0x0000001A, 52, 0x2000007B, false},
    {0x0000001A, 53, 0x2000007C, false}, {0x0000001A, 54, 0x2000007D, false}, {0x0000001A, 55, 0x2000007E, false},
    {0x0000001A, 56, 0x2000007F, false}, {0x0000001A, 57, 0x20000080, false}, {0x0000001A, 58, 0x20000081, false},
    {0x0000001A, 59, 0x20000082, false}, {0x0000001A, 60, 0x20000083, false}, {0x0000001B, 1, 0x10000005, false},
    {0x0000001B, 2, 0x00000005, false}, {0x0000001B, 3, 0x00000006, false}, {0x0000001B, 65534, 0x20000006, false},
    {0x0000001C, 1, 0x10000005, false}, {0x0000001C, 2, 0x00000005, false}, {0x0000001C, 3, 0x00000006, false},
    {0x0000001C, 65534, 0x20000006, false}, {0x0000001D, 1, 0x10000005, false}, {0x0000001D, 2, 0x00000005, false},
    {0x0000001D, 3, 0x00000006, false}, {0x0000001D, 65534, 0x20000006, false}, {0x0000001E, 1, 0x00000005, false},
    {0x0000001E, 2, 0x20000009, true}, {0x0000001E, 3, 0x2000000A, true}, {0x0000001E, 4, 0x2000000B, true},
    {0x0000001E, 65534, 0x2000000C, false}, {0x0000001F, 1, 0x00000005, false}, {0x0000001F, 2, 0x20000009, true},
    {0x0000001F, 3, 0x2000000A, true}, {0x0000001F, 4, 0x2000000B, true}, {0x0000001F, 65534, 0x2000000C, false},
    {0x00000020, 1, 0x10000005, false}, {0x00000020, 2, 0x00000005, false}, {0x00000020, 3, 0x00000006, false},
    {0x00000020, 4, 0x00000007, false}, {0x00000020, 65534, 0x20000006, false}, {0x00000021, 1, 0x10000005, false},
    {0x00000021, 2, 0x00000005, false}, {0x00000021, 3, 0x00000006, false}, {0x00000021, 4, 0x00000007, false},
    {0x00000021, 65534, 0x20000006, false}, {0x00000022, 1, 0x10000005, false}, {0x00000022, 2, 0x00000005, false},
    {0x00000022, 3, 0x00000006, false}, {0x00000022, 4, 0x00000007, false}, {0x00000022, 65534, 0x20000006, false},
}};
// END GENERATED TITLE TABLE

// Custom leaderboard views added by the port (kept separate from the 555-entry retail SPA table above):
// Time Attack (Tag — All Stages): 0x30 Easy, 0x31 Normal, 0x32 Hard, 0x33 Very Hard (same 5 columns as 0x20/0x02/0x21/0x22).
inline constexpr std::array<TitleColumn, 20> kCustomTitleColumns = {{
    {0x00000030, 1, 0x10000005, false}, {0x00000030, 2, 0x00000005, false}, {0x00000030, 3, 0x00000006, false},
    {0x00000030, 4, 0x00000007, false}, {0x00000030, 65534, 0x20000006, false},
    {0x00000031, 1, 0x10000005, false}, {0x00000031, 2, 0x00000005, false}, {0x00000031, 3, 0x00000006, false},
    {0x00000031, 4, 0x00000007, false}, {0x00000031, 65534, 0x20000006, false},
    {0x00000032, 1, 0x10000005, false}, {0x00000032, 2, 0x00000005, false}, {0x00000032, 3, 0x00000006, false},
    {0x00000032, 4, 0x00000007, false}, {0x00000032, 65534, 0x20000006, false},
    {0x00000033, 1, 0x10000005, false}, {0x00000033, 2, 0x00000005, false}, {0x00000033, 3, 0x00000006, false},
    {0x00000033, 4, 0x00000007, false}, {0x00000033, 65534, 0x20000006, false},
}};

bool InTitleTable(uint32_t view);
// The view's entry for a column id, or for a property, or null.
const TitleColumn* FindTitleColumn(uint32_t view, uint16_t column);
const TitleColumn* FindTitleProperty(uint32_t view, uint32_t property);

// ---- Task 11 mark round: the columns the stand-in answers (ruling R159; the header's THE ANSWERED COLUMNS) ----

// A column whose value a read is given whatever the store holds: the view, the column id, and the value as a signed
// integer (given with the type and size of the title table's property for that column, never a second literal).
struct AnsweredColumn {
  uint32_t view;
  uint16_t column;
  int64_t value;
};
// View 0x0D column 1 (property 0x2000000D, type 2): 1, the value the game's own write leaves (rp11b, R158 (2)).
inline constexpr std::array<AnsweredColumn, 1> kAnsweredColumns = {{{0x0000000D, 1, 1}}};
// The entry for (view, column id), or null.
const AnsweredColumn* FindAnsweredColumn(uint32_t view, uint16_t column);
// M1 session identity round (R298, design D6): the record a player with NO stored row of `view` is read as on the
// online stats READ (rp_live.cpp, the player's own row only), or no value. Today only view 0x0D: the record {rank=1}
// (the hand key above), from which RowFromRecord gives rank 1, rating 0, column 1 answered (type 2, value 1) and every
// other column unset. Why: a new player's game, holding no 0x0D row with the mark, offers the reset box at its next
// entry into DOA ONLINE; the box is to come for nobody (the user's ruling, R297).
std::optional<meet::Record> MadeUpOwnRecord(uint32_t view);

// The row a view's record gives (the header's rule), or no value; `columns` the column ids asked for the view.
// `answered` false (real online Task 16b fix round 1, R159: a board page's row, another player's server data): no
// kAnsweredColumns substitution, every column as the record holds it.
std::optional<StoredRow> RowFromRecord(uint32_t view, const meet::Record& record,
                                       const std::vector<uint16_t>& columns = {}, bool answered = true);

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
// The rows source over `read`: RowFromRecord of the record it gives, with the asked columns; each row given is appended
// to `hits` when it is not null, and each asked view whose file is malformed or unreadable to `misses` when it is not
// null. An empty `read` gives no row.
// The look-around fix round (B4): when `outcome` is not null, StoreRows sets it to kAnswer at its start and to
// kUnreadableRetry once any read it makes misses with meet::StatsMiss::kUnreadable (the view's file is there but could
// not be opened or read: another copy held it past the store's budget, or the read failed); it stays so. A malformed
// file, no file, DOA4_RP_STATS=empty, a record and an empty `read` leave kAnswer: asking again would give the same.
// The caller may then ask again at a later frame (rp_live.cpp StatsRead, on the deferred route only) before it answers
// with what was read ("no row" for that view).
enum class StoreOutcome { kAnswer, kUnreadableRetry };
RowsSource StoreRows(ReadRecord read, std::vector<StoredHit>* hits, std::vector<StoredMiss>* misses = nullptr,
                     StoreOutcome* outcome = nullptr);
// The read line's last fields: " from_store=[<row>, ...]" for the rows the store gave, each
//   0x<view 8 hex>:<id 16 hex> rank=<n> rating=<n> columns=[<column>, ...][ left_out=[<id>, ...]]
// a column "<id>:<type>=<value>" (type the X_USER_DATA type number; value decimal for types 0 (unsigned), 1 and 2
// (signed), else 0x and the union's 16 hex digits), "<id>:unset" (a property the record does not hold) or "<id>:bad"
// (a property whose key the record holds with a value that is not 8 or 16 hex digits; UNSET in the reply), left_out
// (only when not empty) the asked ids not given, in the order asked; or " from_store=none" with " (<why>)" when
// `none_why` is not empty; then, only when `misses` is not empty, " bad_files=[0x<view 8 hex>:<id 16 hex>
// <malformed|unreadable>, ...]" in the order the views were asked. A column the stand-in answered in place of what the
// record holds (Column::answered) is followed by "(stand-in)", e.g. "1:2=1(stand-in)".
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

// The sum (Task 11 cols round). `old` plus `written`, both hex of one width (8 digits add as 32-bit, 16 as 64-bit, two's
// complement, wrapping; either case of digit), as lowercase hex of that width; no value when `written` is not 8 or 16
// hex digits or `old` is not hex of `written`'s length.
std::optional<std::string> AddHex(std::string_view old, std::string_view written);
// What happened to one summed property of a write: added to the old value, or stored as written because there was no
// old value (no file, no such key, a malformed file replaced whole) or the old value was not hex of the written length.
enum class SumCase { kAdded, kNoFile, kNoKey, kReplacedMalformed, kBadOld };
struct SumNote {
  uint32_t property = 0;
  std::string written;  // the written value's hex
  std::string stored;   // the value stored: the total, or the written value
  SumCase why = SumCase::kAdded;
  bool operator==(const SumNote&) const = default;
};
// The store's combine for a write to `view` (rp_meet.h Store::WriteStats; called under the Store's lock): for a key
// "p<8 hex>" whose (view, property) the title table marks sum, AddHex(old, written) when there is an old value it can
// add to, else the written value, with one note appended to `notes` (when not null) in the order the store calls it
// (key order); every other key: the written value, no note.
meet::Combine SumCombine(uint32_t view, std::vector<SumNote>* notes);

// What the store did with a view's record, for its log line. kOnline (real online Task 16a, item 12, R127): under
// DOA4_RP=online the view went to the server's write: "queued" with an empty reason, else "not kept (<reason>)".
struct StoreResult {
  enum class Kind { kStored, kRefused, kOff, kNotAttempted, kOnline };
  Kind kind = Kind::kNotAttempted;
  std::string reason;  // kRefused: the store's reason; kNotAttempted: why
  bool replaced_malformed = false;  // kStored: the view's file did not parse and was replaced whole (Task 11 fix round)
};

// The log lines' text, whole from "stand-in " (rp_live.h has the shapes). `raw` is the request's 24 bytes, none when
// they could not be read (then only `started`, the code and `why` are printed); `started` is the frame of the call
// (the line's own "f=" prefix is the frame the answer ran in). A property is printed as its store key, its type
// digit and its value hex as written, a type 1 or 2 value also as a signed decimal in parentheses; a string or binary
// as "not-stored". In the view line, when the store stored the record, a summed property (one with a note in `sums`)
// is followed by " total=<hex as stored>[ (<decimal>)]", and, when the written value was stored because there was
// nothing to add it to, " restarted (<no file|no key|replaced a malformed file|old value not <8|16> hex digits>)".
// A property id the write carries twice is stored (and summed) from its last copy only: only that copy shows total=.
std::string WriteLine(const std::optional<std::array<uint8_t, kWriteRequestSize>>& raw, uint32_t views_taken,
                      uint32_t started, uint32_t code, std::string_view why);
std::string WriteViewLine(uint64_t xuid, const WriteView& view, const std::vector<Property>& properties,
                          const StoreResult& store, const std::vector<SumNote>& sums = {});
std::string FlushLine(const std::optional<std::array<uint8_t, kWriteRequestSize>>& raw, uint32_t started,
                      uint32_t code, std::string_view why);

}  // namespace doa4::rp::stats
