// Host test for the retail online proof's stats enumerator answer (src/retail/rp_enum.h, header-only; Task 13, R166):
// the arguments as the SDK hands them, the reference's checks (each with the check that refused), the size, the row id,
// the skip, the results block's bytes and the log line. Built and run by run_rp_enum_test.bat with rp_stats.cpp and
// rp_answers.cpp. Writes no file.
//
// Every expected byte is a literal at a literal offset (layout: rp_stats.h, fork src/xenia/kernel/xnet.h:676-704);
// every expected size is worked by hand from the reference's formula (fork xam_user.cc:1697-1713) in the comment
// beside it, never computed by the code under test.

#include "../../src/retail/rp_enum.h"

#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <string>
#include <tuple>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace se = doa4::rp::stats_enum;
namespace st = doa4::rp::stats;
using doa4::rp::Answers;
using doa4::rp::ParseAnswers;

// `n` zero bytes with `bytes` placed at `at` for each (at, bytes) given.
static std::vector<uint8_t> Expect(size_t n, std::initializer_list<std::pair<size_t, std::vector<uint8_t>>> parts) {
  std::vector<uint8_t> v(n, 0);
  for (const auto& [at, bytes] : parts) {
    for (size_t i = 0; i < bytes.size(); ++i) {
      if (at + i < v.size()) v[at + i] = bytes[i];
    }
  }
  return v;
}
// Equal, or the first differing offset printed.
static bool Same(const std::vector<uint8_t>& got, const std::vector<uint8_t>& want) {
  if (got.size() != want.size()) {
    std::printf("  size %zu, want %zu\n", got.size(), want.size());
    return false;
  }
  for (size_t i = 0; i < got.size(); ++i) {
    if (got[i] != want[i]) {
      std::printf("  first difference at 0x%zX: 0x%02X, want 0x%02X\n", i, got[i], want[i]);
      return false;
    }
  }
  return true;
}
static bool LineIs(const std::string& got, const std::string& want) {
  if (got != want) std::printf("  line: '%s'\n  want: '%s'\n", got.c_str(), want.c_str());
  return got == want;
}

// The request like the one logged in rp13_sv1_1 (r3=0x0 r4=0x0 r5=0x1 r6=0xa) with the spec count Q1 found (1, from
// sub_82444390) and pointers of the kind the game passes (its table, its stack, its object); every field distinct.
static se::Request Logged() {
  se::Request r;
  r.title = 0;
  r.type = 0;
  r.pivot = 0x0009000000000001ull;
  r.rows = 10;
  r.specs_count = 1;
  r.specs_ptr = 0x82C4E1E8;
  r.size_ptr = 0x7001FF50;
  r.handle_ptr = 0x8341F3C0;
  return r;
}

static bool Refused(const se::Check& c, const char* why, bool zero_handle, bool zero_size) {
  const bool ok = c.code == se::kInvalidParameter && c.why == why && c.zero_handle == zero_handle &&
                  c.zero_size == zero_size;
  if (!ok) {
    std::printf("  check: code 0x%X why '%s' zeros %d %d (want '%s' %d %d)\n", c.code, c.why.c_str(), c.zero_handle,
                c.zero_size, why, zero_handle, zero_size);
  }
  return ok;
}
static bool Passed(const se::Check& c) {
  const bool ok = c.code == se::kSuccess && c.why.empty() && c.zero_handle && c.zero_size;
  if (!ok) std::printf("  check: code 0x%X why '%s' zeros %d %d (want a pass)\n", c.code, c.why.c_str(), c.zero_handle, c.zero_size);
  return ok;
}

int main() {
  {  // the nine values the SDK gives the net hook: r3..r10 (low halves), then r5's high half
    const uint32_t args[9] = {0x0, 0x0, 0x1, 0xA, 0x1, 0x82C4E1E8, 0x7001FF50, 0x8341F3C0, 0x00090000};
    const std::optional<se::Request> r = se::DecodeArgs(args);
    CHECK(r.has_value() && *r == Logged());
    CHECK(r.has_value() && r->pivot == 0x0009000000000001ull);  // NOT 0x0000000100090000 (halves swapped)
    const uint32_t other[9] = {0x4D53080F, 0x1, 0x2, 0x64, 0x40, 0x10, 0x20, 0x30, 0x0};
    const std::optional<se::Request> o = se::DecodeArgs(other);
    CHECK(o.has_value() && o->title == 0x4D53080Fu && o->type == 1u && o->pivot == 2u && o->rows == 100u &&
          o->specs_count == 64u && o->specs_ptr == 0x10u && o->size_ptr == 0x20u && o->handle_ptr == 0x30u);
    CHECK(!se::DecodeArgs(std::span<const uint32_t>(args, 8)).has_value());  // r3..r6 only, or a short span
    const uint32_t ten[10] = {};
    CHECK(!se::DecodeArgs(ten).has_value());
    CHECK(!se::DecodeArgs(std::span<const uint32_t>()).has_value());
  }
  {  // the reference's checks (fork xam_user.cc:1643-1672), one fault at a time, each naming its check
    CHECK(Passed(se::CheckRequest(Logged(), true, true)));
    se::Request r = Logged();
    r.handle_ptr = 0;
    CHECK(Refused(se::CheckRequest(r, false, true), "handle pointer null or not writable", false, false));
    CHECK(Refused(se::CheckRequest(Logged(), false, true), "handle pointer null or not writable", false, false));
    r = Logged();
    r.size_ptr = 0;
    CHECK(Refused(se::CheckRequest(r, true, false), "size pointer null or not writable", true, false));
    CHECK(Refused(se::CheckRequest(Logged(), true, false), "size pointer null or not writable", true, false));
    // pivot 0: refused for types 0, 2 and 3, taken for type 1 (by rank: "A starting rank of 0 is accepted", :1655)
    for (const uint32_t type : {0u, 2u, 3u}) {
      r = Logged();
      r.pivot = 0;
      r.type = type;
      CHECK(Refused(se::CheckRequest(r, true, true), "pivot 0 for a type other than rank", true, true));
    }
    r = Logged();
    r.pivot = 0;
    r.type = se::kTypeRank;
    CHECK(Passed(se::CheckRequest(r, true, true)));
    r = Logged();
    r.pivot = 0x0009000000000000ull;  // only the high half: not 0 (a check of the low half would refuse it)
    CHECK(Passed(se::CheckRequest(r, true, true)));
    r = Logged();
    r.specs_ptr = 0;
    CHECK(Refused(se::CheckRequest(r, true, true), "specs pointer null", true, true));
    // rows: both edges of 1..100
    for (const uint32_t rows : {0u, 101u, 0xFFFFFFFFu}) {
      r = Logged();
      r.rows = rows;
      CHECK(Refused(se::CheckRequest(r, true, true), "rows 0 or above 100", true, true));
    }
    for (const uint32_t rows : {1u, 100u}) {
      r = Logged();
      r.rows = rows;
      CHECK(Passed(se::CheckRequest(r, true, true)));
    }
    r = Logged();
    r.specs_count = 0;
    CHECK(Refused(se::CheckRequest(r, true, true), "specs count 0", true, true));
    // type: 3 taken, 4 refused (pivot not 0, so the pivot check passes)
    r = Logged();
    r.type = 3;
    CHECK(Passed(se::CheckRequest(r, true, true)));
    for (const uint32_t type : {4u, 0xFFFFFFFFu}) {
      r = Logged();
      r.type = type;
      CHECK(Refused(se::CheckRequest(r, true, true), "type above 3", true, true));
    }
    // the added limit: 64 taken, 65 refused
    r = Logged();
    r.specs_count = 64;
    CHECK(Passed(se::CheckRequest(r, true, true)));
    for (const uint32_t specs : {65u, 0xFFFFFFFFu}) {
      r = Logged();
      r.specs_count = specs;
      CHECK(Refused(se::CheckRequest(r, true, true), "specs count above 64", true, true));
    }
    // the order: two faults, the reference's earlier check names the refusal
    r = Logged();
    r.handle_ptr = 0;
    r.size_ptr = 0;
    CHECK(Refused(se::CheckRequest(r, false, false), "handle pointer null or not writable", false, false));
    r = Logged();
    r.rows = 0;
    CHECK(Refused(se::CheckRequest(r, true, false), "size pointer null or not writable", true, false));
    r = Logged();
    r.pivot = 0;
    r.rows = 0;
    CHECK(Refused(se::CheckRequest(r, true, true), "pivot 0 for a type other than rank", true, true));
    r = Logged();
    r.rows = 0;
    r.specs_count = 0;
    CHECK(Refused(se::CheckRequest(r, true, true), "rows 0 or above 100", true, true));
    r = Logged();
    r.specs_count = 0;
    r.type = 4;
    CHECK(Refused(se::CheckRequest(r, true, true), "specs count 0", true, true));
    r = Logged();
    r.type = 4;
    r.specs_count = 65;
    CHECK(Refused(se::CheckRequest(r, true, true), "type above 3", true, true));
  }
  {  // the size: specs * (0x30 * rows + 0x10) + 8 + sum over specs of 0x1C * rows * columns
    const st::View three{0x03, {1, 2, 3}};
    // the logged request, one spec of 3 columns: 1 * (480 + 16) + 8 + 28 * 10 * 3 = 496 + 8 + 840 = 1344
    CHECK(se::BufferSize(10, {three}) == 0x540u);  // NOT 1224 (0x18 a column), NOT 588 (columns not times rows)
    // a spec of 4 columns: 496 + 8 + 28 * 10 * 4 = 1624
    CHECK(se::BufferSize(10, {st::View{0x0B, {1, 2, 3, 4}}}) == 0x658u);
    // two specs (3 and 2 columns), 1 row: 2 * (48 + 16) + 8 + 28 * 3 + 28 * 2 = 128 + 8 + 84 + 56 = 276
    CHECK(se::BufferSize(1, {three, st::View{0x0E, {1, 2}}}) == 0x114u);
    // the largest: 100 rows, 64 columns: 4800 + 16 + 8 + 28 * 100 * 64 = 4824 + 179200 = 184024
    std::vector<uint16_t> cols64;
    for (uint16_t c = 1; c <= 64; ++c) cols64.push_back(c);
    CHECK(se::BufferSize(100, {st::View{0x1A, cols64}}) == 0x2CED8u);
    CHECK(se::BufferSize(10, {}) == 8u);
  }
  {  // the row id: the pivot by id (type 0), the copy's own id otherwise
    const uint64_t own = 0x0009000000000002ull;
    se::Request r = Logged();
    CHECK(se::RowId(r, own) == 0x0009000000000001ull);
    for (const uint32_t type : {1u, 2u, 3u}) {
      r.type = type;
      CHECK(se::RowId(r, own) == own);
    }
  }
  {  // the skip: stats_enum skipped, the export is not taken; only its own name decides; the rows' shape is stats_rows'
    const Answers none = ParseAnswers("");
    CHECK(none.problem.empty() && se::Takes(se::kCreateExport, none));
    CHECK(se::Takes("XamUserCreateStatsEnumerator", none));
    CHECK(!se::Takes("XamEnumerate", none) && !se::Takes("XamUserCreateStatsEnumeratorX", none) &&
          !se::Takes("XamUserReadStats", none) && !se::Takes("", none));
    const Answers skip = ParseAnswers("skip stats_enum\n");
    CHECK(skip.problem.empty() && skip.Skipped("stats_enum"));
    CHECK(!se::Takes(se::kCreateExport, skip));
    const Answers rows = ParseAnswers("skip stats_rows\n");
    CHECK(rows.problem.empty() && se::Takes(se::kCreateExport, rows));
    CHECK(se::ShapeFor(none) == st::Shape::kRowPerId);
    CHECK(se::ShapeFor(skip) == st::Shape::kRowPerId);
    CHECK(se::ShapeFor(rows) == st::Shape::kNoRows);
  }
  const uint64_t kP = 0x0009000000000001ull;
  {  // the results block, zero rows (stats_rows skipped, a source with nothing): one view, num_rows 0, rows_ptr 0
    const st::Reply b = se::BuildResults(Logged(), kP, {st::View{0x03, {1, 2, 3}}}, 0x40001000, 0x540,
                                         st::Shape::kNoRows, st::EmptyRows());
    CHECK(b.code == se::kSuccess);
    CHECK(Same(b.bytes, Expect(0x540, {{0x00, {0x00, 0x00, 0x00, 0x01}},     // num_views 1
                                       {0x04, {0x40, 0x00, 0x10, 0x08}},     // views_ptr at +8
                                       {0x08, {0x00, 0x00, 0x00, 0x03}}})));  // view_id; total, num_rows, rows_ptr 0
  }
  {  // one row with no column (stats_rows given, nothing stored): the id, rank 0, rating 0; total_view_rows 1
    const st::Reply b = se::BuildResults(Logged(), kP, {st::View{0x03, {1, 2, 3}}}, 0x40001000, 0x540,
                                         st::Shape::kRowPerId, st::EmptyRows());
    CHECK(b.code == se::kSuccess);
    CHECK(Same(b.bytes, Expect(0x540, {{0x00, {0x00, 0x00, 0x00, 0x01}},
                                       {0x04, {0x40, 0x00, 0x10, 0x08}},
                                       {0x08, {0x00, 0x00, 0x00, 0x03}},     // view_id
                                       {0x0C, {0x00, 0x00, 0x00, 0x01}},     // total_view_rows 1 (NOT the read's 0)
                                       {0x10, {0x00, 0x00, 0x00, 0x01}},     // num_rows 1
                                       {0x14, {0x40, 0x00, 0x10, 0x18}},     // rows_ptr
                                       {0x18, {0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01}}})));  // xuid
  }
  {  // one row with two columns from the rows source, at the pivot's id, with the view's asked columns
    std::vector<std::tuple<uint32_t, uint64_t, std::vector<uint16_t>>> asked;
    const st::RowsSource source = [&asked](uint32_t view, uint64_t id,
                                           const std::vector<uint16_t>& columns) -> std::optional<st::StoredRow> {
      asked.emplace_back(view, id, columns);
      if (view != 0x0E || id != 0x0009000000000001ull) return std::nullopt;
      st::StoredRow row;
      row.rank = 1;
      row.rating = -2;
      row.columns = {st::Column{1, 2, 0x0000000000000005ull}, st::Column{2, 1, 0x0000000700000000ull}};
      return row;
    };
    // the size for this spec: 1 * (480 + 16) + 8 + 28 * 10 * 2 = 1064
    const st::Reply b = se::BuildResults(Logged(), kP, {st::View{0x0E, {1, 2}}}, 0x40002000, 0x428,
                                         st::Shape::kRowPerId, source);
    CHECK(b.code == se::kSuccess && b.rows_cut == 0 && b.columns_cut == 0);
    CHECK(asked.size() == 1 && std::get<0>(asked[0]) == 0x0Eu && std::get<1>(asked[0]) == kP &&
          std::get<2>(asked[0]) == std::vector<uint16_t>({1, 2}));
    CHECK(Same(b.bytes, Expect(0x428, {{0x00, {0x00, 0x00, 0x00, 0x01}},
                                       {0x04, {0x40, 0x00, 0x20, 0x08}},
                                       {0x08, {0x00, 0x00, 0x00, 0x0E}},
                                       {0x0C, {0x00, 0x00, 0x00, 0x01}},
                                       {0x10, {0x00, 0x00, 0x00, 0x01}},
                                       {0x14, {0x40, 0x00, 0x20, 0x18}},
                                       {0x18, {0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01}},  // xuid
                                       {0x20, {0x00, 0x00, 0x00, 0x01}},                          // rank 1
                                       {0x28, {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE}},  // rating -2
                                       {0x40, {0x00, 0x00, 0x00, 0x02}},                          // num_columns
                                       {0x44, {0x40, 0x00, 0x20, 0x48}},                          // columns_ptr
                                       {0x48, {0x00, 0x01}},                                      // column 1
                                       {0x50, {0x02}},                                            // type 2
                                       {0x58, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05}},
                                       {0x60, {0x00, 0x02}},                                      // column 2
                                       {0x68, {0x01}},                                            // type 1
                                       {0x70, {0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00}}})));
  }
  {  // two views: each view's total is its own num_rows (one from the source, one with none under kNoRows)
    const st::RowsSource source = [](uint32_t view, uint64_t, const std::vector<uint16_t>&) -> std::optional<st::StoredRow> {
      if (view != 0x0E) return std::nullopt;
      st::StoredRow row;
      row.rank = 3;
      return row;
    };
    // 2 * (48 + 16) + 8 + 28 * 1 * 1 + 28 * 1 * 2 = 128 + 8 + 28 + 56 = 220
    const st::Reply b = se::BuildResults(Logged(), kP, {st::View{0x03, {1}}, st::View{0x0E, {1, 2}}}, 0x40003000,
                                         0xDC, st::Shape::kNoRows, source);
    CHECK(b.code == se::kSuccess);
    CHECK(Same(b.bytes, Expect(0xDC, {{0x00, {0x00, 0x00, 0x00, 0x02}},
                                      {0x04, {0x40, 0x00, 0x30, 0x08}},
                                      {0x08, {0x00, 0x00, 0x00, 0x03}},  // view 0x03: total 0, num_rows 0, rows_ptr 0
                                      {0x18, {0x00, 0x00, 0x00, 0x0E}},
                                      {0x1C, {0x00, 0x00, 0x00, 0x01}},  // view 0x0E: total 1
                                      {0x20, {0x00, 0x00, 0x00, 0x01}},
                                      {0x24, {0x40, 0x00, 0x30, 0x28}},
                                      {0x28, {0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01}},
                                      {0x30, {0x00, 0x00, 0x00, 0x03}}})));
  }
  {  // the look-around fix round (U7, recon-R3 Q2): a by-rank create (type 1, 2) gives each row the store row's rank
     // when it is above 0, else 1 (the WORLD RANKING boards ask for the top page again until rows[0].rank is 1,
     // sub_824A8978); total_view_rows stays num_rows; type 0 (by id; Survival's board) and type 3 (by rating) keep rank 0
    const auto with_rank = [](uint32_t rank) {
      return st::RowsSource([rank](uint32_t, uint64_t, const std::vector<uint16_t>&) -> std::optional<st::StoredRow> {
        st::StoredRow row;
        row.rank = rank;
        return row;
      });
    };
    const auto rank_at = [](const st::Reply& b, size_t at) {
      return b.bytes.size() >= at + 4 ? uint32_t(b.bytes[at]) << 24 | uint32_t(b.bytes[at + 1]) << 16 |
                                            uint32_t(b.bytes[at + 2]) << 8 | uint32_t(b.bytes[at + 3])
                                      : 0xFFFFFFFFu;
    };
    se::Request by_rank = Logged();
    by_rank.type = 1;
    by_rank.pivot = 1;  // the board's top page (sub_824BC228)
    // type 1, nothing stored (the built-in row, rank 0): rank 1, total 1; every other byte as the type-0 reply's
    const st::Reply t1 = se::BuildResults(by_rank, kP, {st::View{0x03, {1, 2, 3}}}, 0x40001000, 0x540,
                                          st::Shape::kRowPerId, st::EmptyRows());
    CHECK(t1.code == se::kSuccess);
    CHECK(Same(t1.bytes, Expect(0x540, {{0x00, {0x00, 0x00, 0x00, 0x01}},
                                        {0x04, {0x40, 0x00, 0x10, 0x08}},
                                        {0x08, {0x00, 0x00, 0x00, 0x03}},
                                        {0x0C, {0x00, 0x00, 0x00, 0x01}},     // total_view_rows 1
                                        {0x10, {0x00, 0x00, 0x00, 0x01}},     // num_rows 1
                                        {0x14, {0x40, 0x00, 0x10, 0x18}},
                                        {0x18, {0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01}},
                                        {0x20, {0x00, 0x00, 0x00, 0x01}}})));  // rank 1 (NOT 0)
    // type 1, a stored row of rank 0: rank 1; of rank 5: rank 5 (NOT 1)
    CHECK(rank_at(se::BuildResults(by_rank, kP, {st::View{0x03, {1}}}, 0x40001000, 0x2000, st::Shape::kRowPerId,
                                   with_rank(0)),
                  0x20) == 1u);
    const st::Reply five = se::BuildResults(by_rank, kP, {st::View{0x03, {1}}}, 0x40001000, 0x2000,
                                            st::Shape::kRowPerId, with_rank(5));
    CHECK(five.code == se::kSuccess && rank_at(five, 0x20) == 5u && rank_at(five, 0x0C) == 1u);
    // type 2 (rank per spec), a stored row of rank 0: rank 1
    se::Request per_spec = by_rank;
    per_spec.type = 2;
    CHECK(rank_at(se::BuildResults(per_spec, kP, {st::View{0x03, {1}}}, 0x40001000, 0x2000, st::Shape::kRowPerId,
                                   with_rank(0)),
                  0x20) == 1u);
    // type 0 (by id) and type 3 (by rating): rank unchanged (0), with the built-in row and with a stored rank 0
    se::Request by_rating = Logged();
    by_rating.type = 3;
    for (const se::Request& r : {Logged(), by_rating}) {
      const st::Reply b = se::BuildResults(r, kP, {st::View{0x03, {1}}}, 0x40001000, 0x2000, st::Shape::kRowPerId,
                                           st::EmptyRows());
      CHECK(b.code == se::kSuccess && rank_at(b, 0x10) == 1u && rank_at(b, 0x20) == 0u);
      CHECK(rank_at(se::BuildResults(r, kP, {st::View{0x03, {1}}}, 0x40001000, 0x2000, st::Shape::kRowPerId,
                                     with_rank(0)),
                    0x20) == 0u);
    }
    // type 1, no row (stats_rows skipped, nothing stored): nothing is ranked, the bytes are the zero-row reply's
    CHECK(Same(se::BuildResults(by_rank, kP, {st::View{0x03, {1, 2, 3}}}, 0x40001000, 0x540, st::Shape::kNoRows,
                                st::EmptyRows())
                   .bytes,
               Expect(0x540, {{0x00, {0x00, 0x00, 0x00, 0x01}},
                              {0x04, {0x40, 0x00, 0x10, 0x08}},
                              {0x08, {0x00, 0x00, 0x00, 0x03}}})));
    // type 1, two views (each its built-in row): both rows ranked 1, the second view's included
    // 2 * (48 + 16) + 8 + 28 * 1 * 1 + 28 * 1 * 1 = 192; view 2's row at 0x58 (after view 1's row at 0x28)
    const st::Reply two = se::BuildResults(by_rank, kP, {st::View{0x03, {1}}, st::View{0x12, {1}}}, 0x40004000, 0xC0,
                                           st::Shape::kRowPerId, st::EmptyRows());
    CHECK(two.code == se::kSuccess && rank_at(two, 0x14) == 0x40004028u && rank_at(two, 0x24) == 0x40004058u);
    CHECK(rank_at(two, 0x28 + 8) == 1u && rank_at(two, 0x58 + 8) == 1u);
  }
  {  // refusals of the block: the range wraps, the views do not fit; the code is 0x57, NOT the read's 0x80070057
    const st::Reply wrap = se::BuildResults(Logged(), kP, {st::View{0x03, {1, 2, 3}}}, 0xFFFFFF00, 0x540,
                                            st::Shape::kRowPerId, st::EmptyRows());
    CHECK(wrap.code == se::kInvalidParameter && wrap.bytes.empty());
    const st::Reply small = se::BuildResults(Logged(), kP, {st::View{0x03, {1, 2, 3}}}, 0x40001000, 0x10,
                                             st::Shape::kRowPerId, st::EmptyRows());
    CHECK(small.code == se::kInvalidParameter && small.bytes.empty());
  }
  {  // the guest writes, in order: the check's zeros (handle, size), then for a made enumerator the size and the handle
    const se::Request r = Logged();  // handle_ptr 0x8341F3C0, size_ptr 0x7001FF50
    const se::Made made{0x40001000, kP, st::Shape::kRowPerId, 0xF8000048};
    se::Request bad = r;
    bad.handle_ptr = 0;
    CHECK(se::Writes(bad, se::CheckRequest(bad, false, true), std::nullopt, 0).empty());  // nothing at all
    bad = r;
    bad.size_ptr = 0;
    CHECK((se::Writes(bad, se::CheckRequest(bad, true, false), std::nullopt, 0) ==
           std::vector<se::Write>{{0x8341F3C0, 0}}));
    bad = r;
    bad.rows = 0;
    CHECK((se::Writes(bad, se::CheckRequest(bad, true, true), std::nullopt, 0) ==
           std::vector<se::Write>{{0x8341F3C0, 0}, {0x7001FF50, 0}}));
    // the checks passed, nothing made (specs not readable, no heap block, ...): the zeros only
    CHECK((se::Writes(r, se::CheckRequest(r, true, true), std::nullopt, 0x540) ==
           std::vector<se::Write>{{0x8341F3C0, 0}, {0x7001FF50, 0}}));
    // made: the size, then the handle
    CHECK((se::Writes(r, se::CheckRequest(r, true, true), made, 0x540) ==
           std::vector<se::Write>{{0x8341F3C0, 0}, {0x7001FF50, 0}, {0x7001FF50, 0x540}, {0x8341F3C0, 0xF8000048}}));
    // a made enumerator never writes past a refusal (a made value with a refused check is ignored)
    bad = r;
    bad.rows = 0;
    CHECK((se::Writes(bad, se::CheckRequest(bad, true, true), made, 0x540) ==
           std::vector<se::Write>{{0x8341F3C0, 0}, {0x7001FF50, 0}}));
  }
  {  // the look-around fix round (R168) and the final review's m4: the block keeper keeps the TWO most recent blocks
     // per handle pointer and returns the block of the create before last (the one to free), so the block the game may
     // still read after this create (the previous create's) stays allocated; another handle pointer has its own.
     // Re-pinned (m4): the old rows expected block 1 at the 2nd Replace and block 2 at the 3rd.
    se::BlockKeeper keeper;
    CHECK(!keeper.Replace(0x4053F4C0, 0x3016B000).has_value());                                     // 1st: nothing
    CHECK(!keeper.Replace(0x4053F4C0, 0x3016F000).has_value());                                     // 2nd: nothing
    CHECK(!keeper.Replace(0x8341F3C0, 0x30177000).has_value());                                     // another: 1st
    CHECK(keeper.Replace(0x4053F4C0, 0x30173000) == std::optional<uint32_t>(0x3016B000u));          // 3rd: block 1
    CHECK(!keeper.Replace(0x8341F3C0, 0x3017F000).has_value());                                     // another: 2nd
    CHECK(keeper.Replace(0x4053F4C0, 0x3017B000) == std::optional<uint32_t>(0x3016F000u));          // 4th: block 2
    CHECK(keeper.Replace(0x8341F3C0, 0x30183000) == std::optional<uint32_t>(0x30177000u));          // another: 3rd
    CHECK(keeper.Replace(0x4053F4C0, 0x30187000) == std::optional<uint32_t>(0x30173000u));          // 5th: block 3
  }
  {  // the log line
    se::Report ok;
    ok.request = Logged();
    ok.views = std::vector<st::View>{st::View{0x03, {1, 2, 3}}};
    ok.size = 0x540;
    ok.made = se::Made{0x40001000, kP, st::Shape::kRowPerId, 0xF8000048};
    ok.code = 0;
    CHECK(LineIs(se::Line(ok),
                 "stand-in stats_enum: title=0x00000000 type=0 pivot=0009000000000001 rows=10 specs=1 @82C4E1E8 "
                 "views=[0x00000003:1,2,3] size=0x540 results=@40001000 row=0009000000000001 shape=rows "
                 "handle=0xF8000048 -> 0x0"));
    se::Report none = ok;
    none.made->shape = st::Shape::kNoRows;
    none.request.type = 1;
    none.request.pivot = 0;
    none.made->row = 0x0009000000000002ull;
    CHECK(LineIs(se::Line(none),
                 "stand-in stats_enum: title=0x00000000 type=1 pivot=0000000000000000 rows=10 specs=1 @82C4E1E8 "
                 "views=[0x00000003:1,2,3] size=0x540 results=@40001000 row=0009000000000002 shape=none "
                 "handle=0xF8000048 -> 0x0"));
    se::Report refused;
    refused.request = Logged();
    refused.request.rows = 0;
    refused.code = se::kInvalidParameter;
    refused.why = "rows 0 or above 100";
    CHECK(LineIs(se::Line(refused),
                 "stand-in stats_enum: title=0x00000000 type=0 pivot=0009000000000001 rows=0 specs=1 @82C4E1E8 -> "
                 "0x57 (rows 0 or above 100)"));
    se::Report late;
    late.request = Logged();
    late.request.title = 0x4D53080F;
    late.request.specs_count = 2;
    late.views = std::vector<st::View>{st::View{0x0E, {1, 2}}, st::View{0x0B, {}}};
    late.size = 0x114;
    late.code = 0x8;
    late.why = "no system heap block";
    CHECK(LineIs(se::Line(late),
                 "stand-in stats_enum: title=0x4D53080F type=0 pivot=0009000000000001 rows=10 specs=2 @82C4E1E8 "
                 "views=[0x0000000E:1,2 0x0000000B:-] size=0x114 -> 0x8 (no system heap block)"));
  }

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
