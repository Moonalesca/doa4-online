// Host test for the retail online proof's stats read answer (src/retail/rp_stats.h, rp_stats.cpp): the request's
// decoding, the reference's checks in their order, and the reply's bytes in both row shapes. Built and run by
// run_rp_stats_test.bat. Writes no file.
//
// Every expected reply is a byte string written out here from the offsets in the reference's structures (fork:
// src/xenia/kernel/xnet.h:665-712): the results header at 0 (num_views, views_ptr), the views at 8 (view_id,
// total_view_rows, num_rows, rows_ptr; 0x10 each), the rows after them view by view (xuid at +0, rank at +8, i64Rating
// at +16, gamertag at +24, num_columns at +40, columns_ptr at +44; 0x30 each), big-endian. Small cases are literal byte
// arrays; larger ones are built with this file's own Put32/Put64 at literal offsets, never through rp_stats.
//
// Fixtures chosen against the likeliest wrong versions: view ids asked out of numeric order (a sorted or by-id writer
// fails), ids asked in descending order, values whose bytes are not their own reverse (a little-endian slip fails),
// a results address that is not a multiple of 0x100 (an offset written in place of an address fails), sizes exactly
// large enough and one byte short, counts at each limit and one above it, and a stored row that tells the two shapes
// apart from a blank one.

#include "../../src/retail/rp_stats.h"

#include <cstdio>
#include <cstring>
#include <string>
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

using namespace doa4::rp::stats;
using Bytes = std::vector<uint8_t>;

static void Put32(Bytes& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 24);
  b[at + 1] = uint8_t(v >> 16);
  b[at + 2] = uint8_t(v >> 8);
  b[at + 3] = uint8_t(v);
}
static void Put64(Bytes& b, size_t at, uint64_t v) {
  Put32(b, at, uint32_t(v >> 32));
  Put32(b, at + 4, uint32_t(v));
}
static void Put16(Bytes& b, size_t at, uint16_t v) {
  b[at] = uint8_t(v >> 8);
  b[at + 1] = uint8_t(v);
}

// The first differing offset, or -1 (printed on a failure so a wrong offset is named).
static long FirstDiff(const Bytes& a, const Bytes& b) {
  const size_t n = a.size() < b.size() ? a.size() : b.size();
  for (size_t i = 0; i < n; ++i) {
    if (a[i] != b[i]) return long(i);
  }
  return a.size() == b.size() ? -1 : long(n);
}
#define CHECK_BYTES(got, want)                                                                     \
  do {                                                                                             \
    const long d_ = FirstDiff(got, want);                                                          \
    if (d_ >= 0) std::printf("  bytes differ at 0x%lx (sizes %zu, %zu)\n", d_, (got).size(), (want).size()); \
    CHECK(d_ < 0);                                                                                 \
  } while (0)

static Request Valid() {
  Request r;
  r.title_id = 0x4D53080F;
  r.xuids_count = 1;
  r.xuids_ptr = 0x7018F600;
  r.specs_count = 1;
  r.specs_ptr = 0x7018F700;
  r.results_size = 0x48;
  r.results_ptr = 0x7018F800;
  return r;
}

int main() {
  const uint64_t id1 = 0x0009000000000001ull, id2 = 0x0009000000000002ull;

  {  // the request's 28 bytes, big-endian, fields in the order of xnet.h:665-674
    const uint8_t raw[28] = {0x4D, 0x53, 0x08, 0x0F, 0x00, 0x00, 0x00, 0x02, 0x70, 0x18, 0xF6, 0x00, 0x00, 0x00,
                             0x00, 0x03, 0x70, 0x18, 0xF7, 0x00, 0x00, 0x00, 0x01, 0xA8, 0x70, 0x18, 0xF8, 0x10};
    const Request r = DecodeRequest(std::span<const uint8_t, 28>(raw, 28));
    CHECK(r.title_id == 0x4D53080Fu);
    CHECK(r.xuids_count == 2u);
    CHECK(r.xuids_ptr == 0x7018F600u);
    CHECK(r.specs_count == 3u);
    CHECK(r.specs_ptr == 0x7018F700u);
    CHECK(r.results_size == 0x1A8u);
    CHECK(r.results_ptr == 0x7018F810u);
    CHECK(kRequestSize == 0x1Cu && kSpecSize == 0x88u && kRowSize == 0x30u && kViewSize == 0x10u &&
          kResultsSize == 0x8u);
  }
  {  // ids: big-endian 64-bit, in the order given
    const uint8_t raw[16] = {0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02,
                             0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01};
    const std::vector<uint64_t> ids = DecodeIds(std::span<const uint8_t>(raw, 16), 2);
    CHECK(ids.size() == 2 && ids[0] == id2 && ids[1] == id1);
    CHECK(DecodeIds(std::span<const uint8_t>(raw, 16), 1).size() == 1);
  }
  {  // specs: 0x88 bytes each; view id, num_column_ids, then 64 column ids; a count above 64 reads 64
    Bytes raw(3 * 0x88, 0);
    Put32(raw, 0, 0x0000000E);  // spec 0: view 14, columns 2, 3, 4
    Put32(raw, 4, 3);
    Put16(raw, 8, 2);
    Put16(raw, 10, 3);
    Put16(raw, 12, 4);
    Put16(raw, 14, 0x0505);  // past num_column_ids: not read
    Put32(raw, 0x88, 0xFFFF0000);  // spec 1: no columns
    Put32(raw, 0x88 + 4, 0);
    Put32(raw, 0x110, 0x0000000B);  // spec 2: 65 columns asked, ids 1..64 present
    Put32(raw, 0x110 + 4, 65);
    for (uint16_t c = 0; c < 64; ++c) Put16(raw, 0x110 + 8 + 2 * c, uint16_t(0x0100 + c + 1));
    const std::vector<View> v = DecodeSpecs(raw, 3);
    CHECK(v.size() == 3);
    if (v.size() == 3) {
      CHECK(v[0].id == 0x0Eu && v[0].columns == (std::vector<uint16_t>{2, 3, 4}));
      CHECK(v[1].id == 0xFFFF0000u && v[1].columns.empty());
      CHECK(v[2].id == 0x0Bu && v[2].columns.size() == 64 && v[2].columns.front() == 0x0101 &&
            v[2].columns.back() == 0x0140);
    }
  }
  {  // the reference's checks, in its order
    CHECK(CheckRequest(Valid(), true) == kSuccess);
    Request r = Valid();
    r.xuids_count = 0;
    CHECK(CheckRequest(r, true) == kInvalidArg);
    r.xuids_count = 101;
    CHECK(CheckRequest(r, true) == kSuccess);
    r.xuids_count = 102;
    CHECK(CheckRequest(r, true) == kInvalidArg);
    r = Valid();
    r.xuids_ptr = 0;
    CHECK(CheckRequest(r, true) == kInvalidArg);
    r = Valid();
    r.specs_ptr = 0;
    CHECK(CheckRequest(r, true) == kInvalidArg);
    r = Valid();
    r.specs_count = 0;
    CHECK(CheckRequest(r, true) == kInvalidArg);
    r.specs_count = 64;
    CHECK(CheckRequest(r, true) == kSuccess);
    r.specs_count = 65;
    CHECK(CheckRequest(r, true) == kInvalidArg);
    r = Valid();
    r.results_ptr = 0;
    CHECK(CheckRequest(r, true) == kInvalidArg);
    CHECK(CheckRequest(Valid(), false) == kNotLoggedOn);
    CHECK(kNotLoggedOn == 0x80151802u && kInvalidArg == 0x80070057u);
    // order: a bad argument is reported before "not logged on" (the reference checks the arguments first)
    r = Valid();
    r.results_ptr = 0;
    CHECK(CheckRequest(r, false) == kInvalidArg);
    r = Valid();
    r.xuids_count = 0;
    CHECK(CheckRequest(r, false) == kInvalidArg);
    // a size too small is not a CheckRequest failure: the reference fails it in WriteResults
    r = Valid();
    r.results_size = 0;
    CHECK(CheckRequest(r, true) == kSuccess);
  }
  {  // one view, one id, rows shape, buffer exactly large enough: 8 + 0x10 + 0x30 = 0x48
    const Bytes want = {
        0x00, 0x00, 0x00, 0x01, 0x70, 0x18, 0xF8, 0x08,                          // 1 view at +8
        0x00, 0x00, 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,  // view 11, total 0, 1 row
        0x70, 0x18, 0xF8, 0x18,                                                  // rows at +0x18
        0x00, 0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,                          // xuid
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,                          // rank 0, padding
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,                          // i64Rating 0
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // gamertag
        0x00, 0x00, 0x00, 0x00,                                                  //
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};                         // no columns
    CHECK(want.size() == 0x48);
    const Reply got = BuildReply(Valid(), {id1}, {View{0x0B, {2, 3}}}, Shape::kRowPerId, EmptyRows());
    CHECK(got.code == kSuccess);
    CHECK_BYTES(got.bytes, want);
  }
  {  // the same in the no-rows shape: 8 + 0x10 = 0x18 is exactly large enough
    Request r = Valid();
    r.results_size = 0x18;
    const Bytes want = {0x00, 0x00, 0x00, 0x01, 0x70, 0x18, 0xF8, 0x08, 0x00, 0x00, 0x00, 0x0B,
                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const Reply got = BuildReply(r, {id1}, {View{0x0B, {}}}, Shape::kNoRows, EmptyRows());
    CHECK(got.code == kSuccess);
    CHECK_BYTES(got.bytes, want);
    // one byte short: the views do not fit; the reference's code and nothing written
    r.results_size = 0x17;
    const Reply shorter = BuildReply(r, {id1}, {View{0x0B, {}}}, Shape::kNoRows, EmptyRows());
    CHECK(shorter.code == kInvalidArg && shorter.bytes.empty());
    // the rows shape with the same short buffer fails the same way (the views come first)
    const Reply shorter_rows = BuildReply(r, {id1}, {View{0x0B, {}}}, Shape::kRowPerId, EmptyRows());
    CHECK(shorter_rows.code == kInvalidArg && shorter_rows.bytes.empty());
    // below the header's 8 bytes, and 0
    r.results_size = 7;
    CHECK(BuildReply(r, {id1}, {View{0x0B, {}}}, Shape::kNoRows, EmptyRows()).code == kInvalidArg);
    r.results_size = 0;
    const Reply none = BuildReply(r, {id1}, {View{0x0B, {}}}, Shape::kNoRows, EmptyRows());
    CHECK(none.code == kInvalidArg && none.bytes.empty());
  }
  {  // rows shape one byte short (0x47): the views fit, the row does not; the reference truncates the rows and
     // succeeds, so the view is present with 0 rows and every byte up to 0x47 is written
    Request r = Valid();
    r.results_size = 0x47;
    Bytes want(0x47, 0);
    Put32(want, 0, 1);
    Put32(want, 4, 0x7018F808);
    Put32(want, 8, 0x0B);
    const Reply got = BuildReply(r, {id1}, {View{0x0B, {}}}, Shape::kRowPerId, EmptyRows());
    CHECK(got.code == kSuccess);
    CHECK_BYTES(got.bytes, want);
  }
  // Three views asked out of numeric order, two ids in descending order, a buffer larger than the result.
  const std::vector<View> three = {View{0x0E, {2, 3, 4}}, View{0x0B, {}}, View{0xFFFF0000, {61, 62, 63, 64}}};
  const std::vector<uint64_t> two = {id2, id1};
  Request big = Valid();
  big.xuids_count = 2;
  big.specs_count = 3;
  big.results_ptr = 0x40001010;
  big.results_size = 0x200;
  {  // rows shape: header, 3 views at +8, rows at +0x38, +0x98, +0xF8 (2 each), zeros to 0x200
    Bytes want(0x200, 0);
    Put32(want, 0, 3);
    Put32(want, 4, 0x40001018);
    const uint32_t ids_of_view[3] = {0x0E, 0x0B, 0xFFFF0000};
    for (size_t v = 0; v < 3; ++v) {
      const size_t at = 8 + 0x10 * v;
      const uint32_t rows_at = uint32_t(0x38 + 0x60 * v);
      Put32(want, at, ids_of_view[v]);
      Put32(want, at + 4, 0);
      Put32(want, at + 8, 2);
      Put32(want, at + 12, 0x40001010 + rows_at);
      Put64(want, rows_at, id2);
      Put64(want, rows_at + 0x30, id1);
    }
    const Reply got = BuildReply(big, two, three, Shape::kRowPerId, EmptyRows());
    CHECK(got.code == kSuccess);
    CHECK_BYTES(got.bytes, want);
    CHECK(got.bytes.size() == 0x200);
  }
  {  // no-rows shape: the same header and views with 0 rows and null row pointers, then zeros
    Bytes want(0x200, 0);
    Put32(want, 0, 3);
    Put32(want, 4, 0x40001018);
    Put32(want, 8, 0x0E);
    Put32(want, 0x18, 0x0B);
    Put32(want, 0x28, 0xFFFF0000);
    const Reply got = BuildReply(big, two, three, Shape::kNoRows, EmptyRows());
    CHECK(got.code == kSuccess);
    CHECK_BYTES(got.bytes, want);
  }
  {  // a stored row (view 11, id1: rank 5, rating 1234): taken in both shapes, the others blank or absent
    const RowsSource one = [&](uint32_t view, uint64_t id) -> std::optional<StoredRow> {
      if (view == 0x0B && id == id1) return StoredRow{5, 1234};
      return std::nullopt;
    };
    const Reply none = BuildReply(big, two, three, Shape::kNoRows, one);
    Bytes want(0x200, 0);
    Put32(want, 0, 3);
    Put32(want, 4, 0x40001018);
    Put32(want, 8, 0x0E);
    Put32(want, 0x18, 0x0B);
    Put32(want, 0x18 + 8, 1);
    Put32(want, 0x18 + 12, 0x40001010 + 0x38);
    Put32(want, 0x28, 0xFFFF0000);
    Put64(want, 0x38, id1);
    Put32(want, 0x38 + 8, 5);
    Put64(want, 0x38 + 16, 1234);
    CHECK(none.code == kSuccess);
    CHECK_BYTES(none.bytes, want);
    const Reply rows = BuildReply(big, two, three, Shape::kRowPerId, one);
    CHECK(rows.code == kSuccess && rows.bytes.size() == 0x200);
    if (rows.bytes.size() == 0x200) {
      // view 11 is the second view: its rows at 0x98; id2 blank, then id1 with rank 5 and rating 1234
      Bytes row1(rows.bytes.begin() + 0x98 + 0x30, rows.bytes.begin() + 0x98 + 0x60);
      Bytes want1(0x30, 0);
      Put64(want1, 0, id1);
      Put32(want1, 8, 5);
      Put64(want1, 16, 1234);
      CHECK_BYTES(row1, want1);
      Bytes row0(rows.bytes.begin() + 0x98, rows.bytes.begin() + 0x98 + 0x30);
      Bytes want0(0x30, 0);
      Put64(want0, 0, id2);
      CHECK_BYTES(row0, want0);
    }
    CHECK(!EmptyRows()(0x0B, id1));
  }
  {  // rows truncated: 2 views, 2 ids, room for 3 rows (8 + 0x20 + 0x90 = 0xB8): view 0 keeps 2, view 1 keeps 1
    Request r = big;
    r.specs_count = 2;
    r.results_size = 0xB8;
    const Reply got = BuildReply(r, two, {View{0x0E, {}}, View{0x0B, {}}}, Shape::kRowPerId, EmptyRows());
    Bytes want(0xB8, 0);
    Put32(want, 0, 2);
    Put32(want, 4, 0x40001018);
    Put32(want, 8, 0x0E);
    Put32(want, 8 + 8, 2);
    Put32(want, 8 + 12, 0x40001010 + 0x28);
    Put32(want, 0x18, 0x0B);
    Put32(want, 0x18 + 8, 1);
    Put32(want, 0x18 + 12, 0x40001010 + 0x88);
    Put64(want, 0x28, id2);
    Put64(want, 0x58, id1);
    Put64(want, 0x88, id2);
    CHECK(got.code == kSuccess);
    CHECK_BYTES(got.bytes, want);
  }
  {  // a result address and size whose sum passes the end of the guest space: nothing written
    Request r = Valid();
    r.results_ptr = 0xFFFFFFB8;  // + 0x48 ends exactly at 2^32: the last byte is 0xFFFFFFFF, allowed
    const Reply edge = BuildReply(r, {id1}, {View{0x0B, {}}}, Shape::kRowPerId, EmptyRows());
    CHECK(edge.code == kSuccess && edge.bytes.size() == 0x48);
    r.results_ptr = 0xFFFFFFB9;  // one further: wraps
    const Reply wrap = BuildReply(r, {id1}, {View{0x0B, {}}}, Shape::kRowPerId, EmptyRows());
    CHECK(wrap.code == kInvalidArg && wrap.bytes.empty());
    r.results_ptr = 0x10;
    r.results_size = 0xFFFFFFF8;  // sum wraps with a small address
    const Reply wrap2 = BuildReply(r, {id1}, {View{0x0B, {}}}, Shape::kNoRows, EmptyRows());
    CHECK(wrap2.code == kInvalidArg && wrap2.bytes.empty());
  }
  {  // the two built-in names: stats_read answers at all, stats_rows picks the shape; skip stats_read is the old path
    CHECK(ShapeFor(false, false) == Shape::kRowPerId);
    CHECK(ShapeFor(false, true) == Shape::kNoRows);
    CHECK(!ShapeFor(true, false));
    CHECK(!ShapeFor(true, true));
  }
  {  // the log's text
    Request r = big;
    const std::string d = Describe(r, two, three);
    CHECK(d == "title=0x4D53080F ids=2 [0009000000000002,0009000000000001] views=3 [0x0000000E:2,3,4] "
               "[0x0000000B:-] [0xFFFF0000:61,62,63,64] size=0x200 at=@40001010");
    std::printf("%s\n", d.c_str());
  }

  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
