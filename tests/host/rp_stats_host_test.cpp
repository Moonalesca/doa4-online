// Host test for the retail online proof's stats read answer (src/retail/rp_stats.h, rp_stats.cpp): the request's
// decoding, the reference's checks in their order, and the reply's bytes in both row shapes; from Task 11 the stats
// write's and flush's decoding, the store record of a view, the read's rows from the store (H1's table and the hand
// keys) and the log lines' text; from the Task 11 cols round the title table, the sum at the write (AddHex,
// SumCombine, the view line's totals), the read's columns (RowFromRecord) and their layout in the reply (column arrays
// after each view's rows, 0x18 each: id at +0, type at +8, value at +16, fork: src/xenia/kernel/xnet.h:684-688). Built
// and run by run_rp_stats_test.bat. Writes no file.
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

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <optional>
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
namespace meet = doa4::rp::meet;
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
    const RowsSource one = [&](uint32_t view, uint64_t id, const std::vector<uint16_t>&) -> std::optional<StoredRow> {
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
    CHECK(!EmptyRows()(0x0B, id1, {}));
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

  // ---- Task 11: the stats write and flush (XGI_STATS_WRITE, fork: src/xenia/kernel/xnet.h:1591-1597: obj_ptr +0,
  // xuid +8, num_views +16, views_ptr +20; XSESSION_VIEW_PROPERTIES xnet.h:591-596, 0xC; XUSER_PROPERTY
  // xam/user_property.h:30-39, 0x18, the value union at +16 because X_USER_DATA is alignas(8), user_data.h:67) ----
  // 10100 = 0x2774; -10100 as 8 bytes = 0xFFFFFFFFFFFFD88C; -100 as 4 bytes = 0xFFFFFF9C (computed with Python).
  {  // the request: every field differs, and the four bytes at +4 (padding) are A5 so an xuid read at +4 shows
    Bytes raw(0x18, 0);
    Put32(raw, 0, 0x401DAA70);
    Put32(raw, 4, 0xA5A5A5A5);
    Put64(raw, 8, 0x0009000000000001ull);
    Put32(raw, 16, 2);
    Put32(raw, 20, 0x7018F5C0);
    const WriteRequest r = DecodeWriteRequest(std::span<const uint8_t, 0x18>(raw.data(), 0x18));
    CHECK(r.obj == 0x401DAA70u);
    CHECK(r.xuid == 0x0009000000000001ull);  // NOT 0xA5A5A5A500090000 (xuid at +4)
    CHECK(r.num_views == 2u);                 // NOT 1 (the count at +12, the xuid's low word)
    CHECK(r.views_ptr == 0x7018F5C0u);        // NOT 2 (the pointer at +16)
    CHECK(kWriteRequestSize == 0x18u && kWriteViewSize == 0xCu && kPropertySize == 0x18u && kMaxWriteViews == 64u &&
          kMaxViewProperties == 64u && kWriteMessage == 0x000B0025u && kFlushMessage == 0x000B0026u);
  }
  {  // the views: stride 0xC, two of different counts and pointers; 65 asked gives 64 taken
    Bytes raw(0x18, 0);
    Put32(raw, 0x00, 0x0000000E);
    Put32(raw, 0x04, 3);
    Put32(raw, 0x08, 0x7018F600);
    Put32(raw, 0x0C, 0x0000000F);
    Put32(raw, 0x10, 1);
    Put32(raw, 0x14, 0x7018F700);
    const std::vector<WriteView> v = DecodeWriteViews(raw, 2);
    CHECK(v.size() == 2 && v[0] == (WriteView{0x0E, 3, 0x7018F600}) && v[1] == (WriteView{0x0F, 1, 0x7018F700}));
    CHECK(DecodeWriteViews(std::span<const uint8_t>(raw.data(), 0x0C), 2).size() == 1);  // only whole entries
    CHECK(DecodeWriteViews(std::span<const uint8_t>(raw.data(), 0x17), 2).size() == 1);
    Bytes many(65 * 0xC, 0);
    for (uint32_t i = 0; i < 65; ++i) Put32(many, 0xC * i, 0x100 + i);
    const std::vector<WriteView> capped = DecodeWriteViews(many, 65);
    CHECK(capped.size() == 64 && capped.back().id == 0x13Fu);
    CHECK(TakenViews(65) == 64u && TakenViews(64) == 64u && TakenViews(63) == 63u && TakenViews(0) == 0u &&
          TakenViews(0xFFFFFFFFu) == 64u);
    CHECK(DecodeWriteViews(many, 0).empty());
  }
  // The properties of the fixture, stride 0x18, the value at +16; every type byte at +8 disagrees with the id's type,
  // and every byte of the slot the value does not use holds a filler, so a wrong offset or size shows.
  Bytes props(9 * 0x18, 0xBB);
  {
    const uint32_t ids[9] = {0x20000018, 0x10000001, 0x40000002, 0x60000003, 0x5000000A,
                             0x1000ABCD, 0x3000000B, 0x7000000C, 0x8000000D};
    const uint8_t type_bytes[9] = {0x01, 0x02, 0x01, 0x02, 0x02, 0x02, 0x01, 0x01, 0x01};
    for (size_t i = 0; i < 9; ++i) {
      Put32(props, 0x18 * i, ids[i]);
      props[0x18 * i + 8] = type_bytes[i];
    }
    Put64(props, 0x00 + 16, 0x0000000000002774ull);                   // 10100
    Put32(props, 0x18 + 16, 0xFFFFFF9Cu);                             // -100, then EE EE EE EE
    Put32(props, 0x18 + 20, 0xEEEEEEEEu);
    Put32(props, 0x30 + 16, 0x00000010u);                             // a wide string's size and pointer
    Put32(props, 0x30 + 20, 0x7018F900u);
    Put32(props, 0x48 + 16, 0x00000004u);                             // a binary's size and pointer
    Put32(props, 0x48 + 20, 0x7018FA00u);
    Put32(props, 0x60 + 16, 0x3F800000u);                             // float 1.0, then 11 11 11 11
    Put32(props, 0x60 + 20, 0x11111111u);
    Put32(props, 0x78 + 16, 0x0012AB00u);                             // first byte 0, letters, then 22 22 22 22
    Put32(props, 0x78 + 20, 0x22222222u);
    Put64(props, 0x90 + 16, 0x400921FB54442D18ull);                   // a double (pi)
    Put64(props, 0xA8 + 16, 0x01D9000000000001ull);                   // a datetime
    Put64(props, 0xC0 + 16, 0x0102030405060708ull);                   // an undefined type (8): 8 bytes
  }
  {  // the properties decoded
    const std::vector<Property> p = DecodeProperties(props, 9);
    CHECK(p.size() == 9);
    if (p.size() == 9) {
      CHECK(p[0].id == 0x20000018u && p[0].value == (Bytes{0, 0, 0, 0, 0, 0, 0x27, 0x74}));  // NOT from +8 or +12
      CHECK(p[1].id == 0x10000001u && p[1].value == (Bytes{0xFF, 0xFF, 0xFF, 0x9C}));  // 4 bytes, NOT the type byte's 8
      CHECK(p[2].id == 0x40000002u && p[2].value.empty());
      CHECK(p[3].id == 0x60000003u && p[3].value.empty());
      CHECK(p[4].id == 0x5000000Au && p[4].value == (Bytes{0x3F, 0x80, 0x00, 0x00}));
      CHECK(p[5].id == 0x1000ABCDu && p[5].value == (Bytes{0x00, 0x12, 0xAB, 0x00}));
      CHECK(p[6].value == (Bytes{0x40, 0x09, 0x21, 0xFB, 0x54, 0x44, 0x2D, 0x18}));
      CHECK(p[7].value == (Bytes{0x01, 0xD9, 0, 0, 0, 0, 0, 0x01}));
      CHECK(p[8].value == (Bytes{1, 2, 3, 4, 5, 6, 7, 8}));
      CHECK(p[0].type_byte == 0x01 && p[1].type_byte == 0x02);
    }
    // a type byte that agrees gives the same values (the size comes from the id)
    Bytes agree = props;
    agree[0x00 + 8] = 0x02;
    agree[0x18 + 8] = 0x01;
    const std::vector<Property> q = DecodeProperties(agree, 2);
    CHECK(q.size() == 2 && p.size() == 9 && q[0].value == p[0].value && q[1].value == p[1].value);
    // the size by the id's top four bits, types 0 to 15 (fork: src/xenia/kernel/xam/user_data.h:171-191)
    const uint32_t want_size[16] = {4, 4, 8, 8, 0, 4, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8};
    for (uint32_t t = 0; t < 16; ++t) CHECK(ValueSize((t << 28) | 0x0ABCDEFu) == want_size[t]);
    // 65 asked gives 64 taken; only whole entries
    Bytes many(65 * 0x18, 0);
    for (uint32_t i = 0; i < 65; ++i) Put32(many, 0x18 * i, 0x10000000u + i);
    const std::vector<Property> capped = DecodeProperties(many, 65);
    CHECK(capped.size() == 64 && capped.back().id == 0x1000003Fu);
    CHECK(TakenProperties(65) == 64u && TakenProperties(64) == 64u && TakenProperties(1) == 1u &&
          TakenProperties(0) == 0u);
    CHECK(DecodeProperties(std::span<const uint8_t>(props.data(), 0x2F), 3).size() == 1);
  }
  {  // the record: p and 8 lowercase hex digits, the value as lowercase hex in guest order; strings and binaries left out
    CHECK(PropertyKey(0x1000ABCD) == "p1000abcd");
    CHECK(PropertyKey(0x00000007) == "p00000007");  // leading zeros kept
    CHECK(PropertyKey(0x20000018) == "p20000018");
    const meet::Record rec = ViewRecord(DecodeProperties(props, 9));
    const meet::Record want = {{"p20000018", "0000000000002774"}, {"p10000001", "ffffff9c"},
                               {"p5000000a", "3f800000"},          {"p1000abcd", "0012ab00"},
                               {"p3000000b", "400921fb54442d18"},  {"p7000000c", "01d9000000000001"},
                               {"p8000000d", "0102030405060708"}};
    CHECK(rec == want);
    CHECK(rec.count("p40000002") == 0 && rec.count("p60000003") == 0);
    CHECK(NotStoredWhy(0x0009000000000001ull, want).empty());
    CHECK(NotStoredWhy(0, want).find("xuid 0") != std::string::npos);
    CHECK(NotStoredWhy(0x0009000000000001ull, {}).find("no stored property") != std::string::npos);
  }
  {  // the row of a view's record: views 0x0E and 0x0F rate by property 0x20000018 (rp11a's H1, now the title table's
     // column 65534 of each; these are rp11a's inputs, and the rows must stay as they were)
    using R = std::optional<StoredRow>;
    auto same = [](R a, uint32_t rank, int64_t rating) { return a && a->rank == rank && a->rating == rating; };
    const TitleColumn* e = FindTitleColumn(0x0E, 65534);
    const TitleColumn* f = FindTitleColumn(0x0F, 65534);
    CHECK(e && e->property == 0x20000018u && !e->sum && f && f->property == 0x20000018u && !f->sum);
    const meet::Record gp = {{"p20000018", "0000000000002774"}};
    CHECK(same(RowFromRecord(0x0E, gp), 1, 10100));
    CHECK(same(RowFromRecord(0x0F, gp), 1, 10100));
    CHECK(same(RowFromRecord(0x0E, {{"p20000018", "ffffffffffffd88c"}}), 1, -10100));
    CHECK(same(RowFromRecord(0x0E, {{"p20000018", "ffffff9c"}}), 1, -100));  // NOT 4294967196: sign-extended
    CHECK(same(RowFromRecord(0x0E, {{"p20000018", "FFFFFF9C"}}), 1, -100));  // either case of digit
    CHECK(!RowFromRecord(0x0B, gp));  // 0x0B's table does not hold 0x20000018 (rp11a: a view not in its table)
    CHECK(!RowFromRecord(0x10, gp) && !RowFromRecord(0x0D, gp));
    CHECK(!RowFromRecord(0x23, gp));  // a view not in the title table (Task 16b R154: 0x0A and 0x12 are in it now)
    CHECK(!RowFromRecord(0x0E, {}));                    // a record without the key
    CHECK(!RowFromRecord(0x0E, {{"p20000019", "0000000000002774"}, {"p10000018", "00002774"}}));  // other properties only
    CHECK(!RowFromRecord(0x0E, {{"p20000018", "2774"}}));                 // neither 8 nor 16 digits
    CHECK(!RowFromRecord(0x0E, {{"p20000018", "000000000000277g"}}));     // not hex
    CHECK(!RowFromRecord(0x0E, {{"p20000018", "00000000000027740"}}));    // 17 digits
    // the hand keys alone (a view in the title table, and one not in it), each alone, and both with the property
    // present: they take precedence
    CHECK(same(RowFromRecord(0x23, {{"rating", "500"}}), 1, 500));  // Task 16b (R154): 0x0A is in the table now
    CHECK(same(RowFromRecord(0x0B, {{"rating", "500"}}), 1, 500));
    CHECK(same(RowFromRecord(0x0B, {{"rank", "7"}}), 7, 0));
    CHECK(same(RowFromRecord(0x0B, {{"rank", "7"}, {"rating", "-500"}}), 7, -500));
    CHECK(same(RowFromRecord(0x0E, {{"p20000018", "0000000000002774"}, {"rating", "77"}}), 1, 77));
    CHECK(same(RowFromRecord(0x0E, {{"p20000018", "0000000000002774"}, {"rank", "9"}}), 9, 10100));
    CHECK(same(RowFromRecord(0x0E, {{"p20000018", "0000000000002774"}, {"rank", "3"}, {"rating", "-42"}}), 3, -42));
    // the hand keys at their ranges' edges
    CHECK(same(RowFromRecord(0x0B, {{"rating", "-9223372036854775808"}}), 1, INT64_MIN));
    CHECK(same(RowFromRecord(0x0B, {{"rating", "9223372036854775807"}}), 1, INT64_MAX));
    CHECK(same(RowFromRecord(0x0B, {{"rank", "4294967295"}}), 4294967295u, 0));
    CHECK(same(RowFromRecord(0x0B, {{"rank", "0"}}), 0, 0));
    CHECK(same(RowFromRecord(0x0B, {{"rating", "0"}}), 1, 0));
    // malformed: absent (alone: no row; with the property: the derivation's field)
    for (const char* bad : {"12a", "+5", "", "007", "-0", "-", " 5", "9223372036854775808", "-9223372036854775809",
                            "0x10", "1.0"}) {
      CHECK(!RowFromRecord(0x0B, {{"rating", bad}}));
      CHECK(same(RowFromRecord(0x0E, {{"p20000018", "0000000000002774"}, {"rating", bad}}), 1, 10100));
    }
    for (const char* bad : {"-1", "4294967296", "01", "", "x", "1 "}) {
      CHECK(!RowFromRecord(0x0B, {{"rank", bad}}));
      CHECK(same(RowFromRecord(0x0E, {{"p20000018", "0000000000002774"}, {"rank", bad}}), 1, 10100));
    }
  }
  {  // the reply with rows from the store: one record (id1, view 0x0E) in a read of three views and two ids
    std::vector<StoredHit> hits;
    const ReadRecord read = [&](uint64_t id, uint32_t view, meet::StatsMiss*) -> std::optional<meet::Record> {
      if (id == id1 && view == 0x0E) return meet::Record{{"p20000018", "0000000000002774"}, {"wins", "3"}};
      if (id == id2 && view == 0x0B) return meet::Record{{"p20000018", "0000000000002774"}};  // not a rated view
      return std::nullopt;
    };
    const Reply got = BuildReply(big, two, three, Shape::kRowPerId, StoreRows(read, &hits));
    Bytes want(0x200, 0);
    Put32(want, 0, 3);
    Put32(want, 4, 0x40001018);
    const uint32_t ids_of_view[3] = {0x0E, 0x0B, 0xFFFF0000};
    for (size_t v = 0; v < 3; ++v) {
      const size_t at = 8 + 0x10 * v;
      const uint32_t rows_at = uint32_t(0x38 + 0x60 * v);
      Put32(want, at, ids_of_view[v]);
      Put32(want, at + 8, 2);
      Put32(want, at + 12, 0x40001010 + rows_at);
      Put64(want, rows_at, id2);
      Put64(want, rows_at + 0x30, id1);
    }
    // Task 11 cols round: view 0x0E's columns 2, 3, 4 are asked; its table holds column 2 (property 0x20000015) and not
    // 3 or 4, and the record does not hold 0x20000015: the row id1 carries one column, 2, as UNSET (type 0xFF, value
    // 0), in an array after the view's two rows (0x98), so the next view's rows move from 0x98 to 0xB0
    want = Bytes(0x200, 0);
    Put32(want, 0, 3);
    Put32(want, 4, 0x40001018);
    const uint32_t rows_of_view[3] = {0x38, 0xB0, 0x110};
    for (size_t v = 0; v < 3; ++v) {
      const size_t at = 8 + 0x10 * v;
      Put32(want, at, ids_of_view[v]);
      Put32(want, at + 8, 2);
      Put32(want, at + 12, 0x40001010 + rows_of_view[v]);
      Put64(want, rows_of_view[v], id2);
      Put64(want, rows_of_view[v] + 0x30, id1);
    }
    Put32(want, 0x68 + 8, 1);       // view 0x0E's second row (id1): rank 1
    Put64(want, 0x68 + 16, 10100);  // rating 10100
    Put32(want, 0x68 + 40, 1);      // one column
    Put32(want, 0x68 + 44, 0x40001010 + 0x98);
    Put16(want, 0x98, 2);           // column 2
    want[0x98 + 8] = 0xFF;          // UNSET, value 0
    CHECK(got.code == kSuccess);
    CHECK_BYTES(got.bytes, want);
    CHECK(hits.size() == 1 && hits[0].view == 0x0Eu && hits[0].id == id1 && hits[0].row.rank == 1 &&
          hits[0].row.rating == 10100);
    CHECK(hits.size() == 1 && hits[0].row.columns == (std::vector<Column>{{2, 0xFF, 0}}) &&
          hits[0].row.left_out == (std::vector<uint16_t>{3, 4}));
    // the no-rows shape: view 0x0E gets one row (id1) at 0x38 and its column at 0x68, the others none
    hits.clear();
    const Reply none = BuildReply(big, two, three, Shape::kNoRows, StoreRows(read, &hits));
    Bytes want2(0x200, 0);
    Put32(want2, 0, 3);
    Put32(want2, 4, 0x40001018);
    Put32(want2, 8, 0x0E);
    Put32(want2, 8 + 8, 1);
    Put32(want2, 8 + 12, 0x40001010 + 0x38);
    Put32(want2, 0x18, 0x0B);
    Put32(want2, 0x28, 0xFFFF0000);
    Put64(want2, 0x38, id1);
    Put32(want2, 0x38 + 8, 1);
    Put64(want2, 0x38 + 16, 10100);
    Put32(want2, 0x38 + 40, 1);
    Put32(want2, 0x38 + 44, 0x40001010 + 0x68);
    Put16(want2, 0x68, 2);
    want2[0x68 + 8] = 0xFF;
    CHECK(none.code == kSuccess);
    CHECK_BYTES(none.bytes, want2);
    CHECK(hits.size() == 1);
    // a store with nothing, and no store at all: the reply is EmptyRows' byte for byte, and no hit
    hits.clear();
    const ReadRecord nothing = [](uint64_t, uint32_t, meet::StatsMiss*) -> std::optional<meet::Record> {
      return std::nullopt;
    };
    for (const Shape shape : {Shape::kRowPerId, Shape::kNoRows}) {
      const Reply e = BuildReply(big, two, three, shape, EmptyRows());
      const Reply n = BuildReply(big, two, three, shape, StoreRows(nothing, &hits));
      const Reply z = BuildReply(big, two, three, shape, StoreRows(ReadRecord{}, &hits));
      CHECK(e.code == kSuccess && n.code == kSuccess && z.code == kSuccess);
      CHECK_BYTES(n.bytes, e.bytes);
      CHECK_BYTES(z.bytes, e.bytes);
    }
    CHECK(hits.empty());
    CHECK(!StoreRows(read, nullptr)(0x0B, id1, {}) && StoreRows(read, nullptr)(0x0E, id1, {}).has_value());
    // the read line's field (rows with no column asked: columns=[])
    CHECK(DescribeStored({}, "") == " from_store=none");
    CHECK(DescribeStored({}, "no store") == " from_store=none (no store)");
    CHECK(DescribeStored({StoredHit{0x0E, id1, {1, 10100}}, StoredHit{0x0F, id2, {3, -42}}}, "ignored") ==
          " from_store=[0x0000000E:0009000000000001 rank=1 rating=10100 columns=[], 0x0000000F:0009000000000002 rank=3 "
          "rating=-42 columns=[]]");
  }
  {  // Task 11 fix round, S2 (R148 (1), review-stats M4): every asked view whose file is malformed or unreadable is
     // named in the read's line, whether or not other views gave rows; a view with no file, or under
     // DOA4_RP_STATS=empty, is not named (the reader's StatsMiss as the store reports it)
    using meet::StatsMiss;
    const ReadRecord read = [&](uint64_t id, uint32_t view, StatsMiss* miss) -> std::optional<meet::Record> {
      StatsMiss m = StatsMiss::kNoFile;
      std::optional<meet::Record> r;
      if (id == id1 && view == 0x0E) m = StatsMiss::kNone, r = meet::Record{{"p20000018", "0000000000002774"}};
      if (id == id1 && view == 0x0B) m = StatsMiss::kMalformed;
      if (id == id2 && view == 0x0E) m = StatsMiss::kUnreadable;
      if (id == id2 && view == 0x0F) m = StatsMiss::kEmpty;
      if (miss) *miss = m;
      return r;
    };
    std::vector<StoredHit> hits;
    std::vector<StoredMiss> misses;
    const RowsSource src = StoreRows(read, &hits, &misses);
    const bool rows[5] = {src(0x0E, id1, {}).has_value(), src(0x0B, id1, {}).has_value(),
                          src(0x0E, id2, {}).has_value(), src(0x0B, id2, {}).has_value(),
                          src(0x0F, id2, {}).has_value()};
    CHECK(rows[0] && !rows[1] && !rows[2] && !rows[3] && !rows[4] && hits.size() == 1);
    const std::vector<StoredMiss> want = {{0x0B, id1, StatsMiss::kMalformed}, {0x0E, id2, StatsMiss::kUnreadable}};
    CHECK(misses == want);
    if (misses != want) std::printf("  misses: %zu\n", misses.size());
    CHECK(DescribeStored(hits, "", misses) ==
          " from_store=[0x0000000E:0009000000000001 rank=1 rating=10100 columns=[]] bad_files=[0x0000000B:"
          "0009000000000001 malformed, 0x0000000E:0009000000000002 unreadable]");
    CHECK(DescribeStored({}, "", {{0x0E, id1, StatsMiss::kMalformed}}) ==
          " from_store=none bad_files=[0x0000000E:0009000000000001 malformed]");
    CHECK(DescribeStored({}, "", {}) == " from_store=none");
    // the same request over the same store gives the same text (the fold): a second pass, a second line
    std::vector<StoredHit> hits2;
    std::vector<StoredMiss> misses2;
    const RowsSource src2 = StoreRows(read, &hits2, &misses2);
    const std::pair<uint32_t, uint64_t> asks[] = {{0x0E, id1}, {0x0B, id1}, {0x0E, id2}, {0x0B, id2}, {0x0F, id2}};
    for (const auto& [v, id] : asks) src2(v, id, {});
    CHECK(DescribeStored(hits2, "", misses2) == DescribeStored(hits, "", misses));
    // no misses list: rows as before
    CHECK(StoreRows(read, nullptr)(0x0E, id1, {}).has_value());
  }
  {  // The look-around fix round, B4: StoreRows reports "unreadable: retry" (StoreOutcome::kUnreadableRetry) when any
     // read it made missed with kUnreadable, and kAnswer otherwise (a malformed file, no file, DOA4_RP_STATS=empty, a
     // record, no read at all). Fixtures against the likeliest wrong versions: any miss in misses counted (kMalformed
     // must not retry), the last read deciding (an unreadable read followed by a good one and by a malformed one must
     // still retry), and an outcome the caller left set from before (StoreRows sets it at its start).
    using meet::StatsMiss;
    auto one = [](StatsMiss m) {
      return ReadRecord([m](uint64_t, uint32_t, StatsMiss* miss) -> std::optional<meet::Record> {
        if (miss) *miss = m;
        if (m == StatsMiss::kNone) return meet::Record{{"p20000018", "0000000000002774"}};
        return std::nullopt;
      });
    };
    auto outcome_of = [](const ReadRecord& read, int asks, StoreOutcome start) {
      StoreOutcome o = start;
      std::vector<StoredMiss> misses;
      const RowsSource src = StoreRows(read, nullptr, &misses, &o);
      for (int i = 0; i < asks; ++i) src(0x0E, 0x0009000000000001ull + uint64_t(i), {});
      return o;
    };
    const StoreOutcome kA = StoreOutcome::kAnswer, kR = StoreOutcome::kUnreadableRetry;
    CHECK(outcome_of(one(StatsMiss::kUnreadable), 1, kA) == kR);
    CHECK(outcome_of(one(StatsMiss::kMalformed), 1, kA) == kA);  // NOT kR: a malformed file stays malformed
    CHECK(outcome_of(one(StatsMiss::kNoFile), 1, kA) == kA);
    CHECK(outcome_of(one(StatsMiss::kEmpty), 1, kA) == kA);
    CHECK(outcome_of(one(StatsMiss::kNone), 1, kA) == kA);
    CHECK(outcome_of(one(StatsMiss::kNone), 1, kR) == kA);    // set by StoreRows, NOT left from before
    CHECK(outcome_of(one(StatsMiss::kNone), 0, kR) == kA);    // no read made
    CHECK(outcome_of(ReadRecord{}, 1, kR) == kA);              // no store: no row, nothing to ask again
    // several reads: the first unreadable, then a record, then a malformed file: still retry (NOT the last read's)
    const ReadRecord mixed = [](uint64_t id, uint32_t, StatsMiss* miss) -> std::optional<meet::Record> {
      const uint64_t k = id - 0x0009000000000001ull;
      const StatsMiss m = k == 0 ? StatsMiss::kUnreadable : k == 1 ? StatsMiss::kNone : StatsMiss::kMalformed;
      if (miss) *miss = m;
      if (m == StatsMiss::kNone) return meet::Record{{"p20000018", "0000000000002774"}};
      return std::nullopt;
    };
    CHECK(outcome_of(mixed, 3, kA) == kR);
    CHECK(outcome_of(mixed, 1, kA) == kR);
    // the unreadable one last, after a malformed one: retry
    const ReadRecord late = [](uint64_t id, uint32_t, StatsMiss* miss) -> std::optional<meet::Record> {
      if (miss) *miss = id == 0x0009000000000001ull ? StatsMiss::kMalformed : StatsMiss::kUnreadable;
      return std::nullopt;
    };
    CHECK(outcome_of(late, 1, kA) == kA);
    CHECK(outcome_of(late, 2, kA) == kR);
    // the rows and misses are as without the outcome
    std::vector<StoredMiss> m1, m2;
    StoreOutcome o = kA;
    const RowsSource with = StoreRows(mixed, nullptr, &m1, &o), without = StoreRows(mixed, nullptr, &m2);
    for (int i = 0; i < 3; ++i) {
      CHECK(with(0x0E, 0x0009000000000001ull + uint64_t(i), {}).has_value() ==
            without(0x0E, 0x0009000000000001ull + uint64_t(i), {}).has_value());
    }
    CHECK(m1 == m2 && m1.size() == 2 && o == kR);
  }
  {  // the log lines (rp_live.h has their shapes)
    std::array<uint8_t, 0x18> raw{};
    Bytes b(0x18, 0);
    Put32(b, 0, 0x401DAA70);
    Put32(b, 4, 0xA5A5A5A5);
    Put64(b, 8, 0x0009000000000001ull);
    Put32(b, 16, 2);
    Put32(b, 20, 0x7018F5C0);
    std::memcpy(raw.data(), b.data(), 0x18);
    CHECK(WriteLine(raw, 2, 19940, 0, "") ==
          "stand-in stats_write: raw=401daa70a5a5a5a50009000000000001000000027018f5c0 obj=@401DAA70 "
          "xuid=0009000000000001 views=2 taken=2 at=@7018F5C0 started=19940 -> 0x0");
    // (the fix round, S3: StatsWrite hands 0 as the taken count when the views cannot be read; this pins the line maker)
    CHECK(WriteLine(raw, 0, 19940, 0, "views @7018F5C0 not readable") ==
          "stand-in stats_write: raw=401daa70a5a5a5a50009000000000001000000027018f5c0 obj=@401DAA70 "
          "xuid=0009000000000001 views=2 taken=0 at=@7018F5C0 started=19940 -> 0x0 (views @7018F5C0 not readable)");
    std::array<uint8_t, 0x18> raw65 = raw;
    raw65[19] = 0x41;  // num_views 65
    CHECK(WriteLine(raw65, 64, 7, 0, "") ==
          "stand-in stats_write: raw=401daa70a5a5a5a50009000000000001000000417018f5c0 obj=@401DAA70 "
          "xuid=0009000000000001 views=65 taken=64 at=@7018F5C0 started=7 -> 0x0");
    CHECK(WriteLine(std::nullopt, 0, 19940, 0x80070057, "request @00000000 not readable") ==
          "stand-in stats_write: raw=- started=19940 -> 0x80070057 (request @00000000 not readable)");
    const std::vector<Property> p = DecodeProperties(props, 9);
    CHECK(p.size() == 9);
    if (p.size() == 9) {
      CHECK(WriteViewLine(0x0009000000000001ull, WriteView{0x0E, 65, 0x7018F600}, {p[0]},
                          StoreResult{StoreResult::Kind::kStored, ""}) ==
            "stand-in stats_write view: xuid=0009000000000001 view=0x0000000E properties=65 taken=64 at=@7018F600 "
            "[p20000018:2=0000000000002774 (10100)] store=stored");
      CHECK(WriteViewLine(0x0009000000000002ull, WriteView{0x0F, 3, 0x7018F700}, {p[1], p[2], p[4]},
                          StoreResult{StoreResult::Kind::kRefused, "stats/0009000000000002/0000000F.txt: full"}) ==
            "stand-in stats_write view: xuid=0009000000000002 view=0x0000000F properties=3 taken=3 at=@7018F700 "
            "[p10000001:1=ffffff9c (-100), p40000002:4=not-stored, p5000000a:5=3f800000] "
            "store=refused (stats/0009000000000002/0000000F.txt: full)");
      CHECK(WriteViewLine(0x0009000000000001ull, WriteView{0x0F, 2, 0x7018F700}, {p[3], p[8]},
                          StoreResult{StoreResult::Kind::kOff, ""}) ==
            "stand-in stats_write view: xuid=0009000000000001 view=0x0000000F properties=2 taken=2 at=@7018F700 "
            "[p60000003:6=not-stored, p8000000d:8=0102030405060708] store=off (no store)");
      CHECK(WriteViewLine(0, WriteView{0x0E, 1, 0x7018F600}, {},
                          StoreResult{StoreResult::Kind::kNotAttempted, "properties @7018F600 not readable"}) ==
            "stand-in stats_write view: xuid=0000000000000000 view=0x0000000E properties=1 taken=1 at=@7018F600 [] "
            "store=not attempted (properties @7018F600 not readable)");
      // Task 11 fix round, S2: a stored view whose old file did not parse says it replaced it ("stored" stays the
      // first word)
      CHECK(WriteViewLine(0x0009000000000001ull, WriteView{0x0E, 1, 0x7018F600}, {p[0]},
                          StoreResult{StoreResult::Kind::kStored, "", true}) ==
            "stand-in stats_write view: xuid=0009000000000001 view=0x0000000E properties=1 taken=1 at=@7018F600 "
            "[p20000018:2=0000000000002774 (10100)] store=stored (replaced a malformed file)");
    }
    // Task 11 fix round, S1 (R148 (1), review-stats M1): the flush prints the raw bytes and the object only (the game
    // writes only the object into its 24-byte flush request; the other bytes are stack left-overs)
    CHECK(FlushLine(raw, 19941, 0, "") ==
          "stand-in stats_flush: raw=401daa70a5a5a5a50009000000000001000000027018f5c0 obj=@401DAA70 started=19941 -> "
          "0x0");
    CHECK(FlushLine(std::nullopt, 3, 0x80070057, "request @7018F690 not readable") ==
          "stand-in stats_flush: raw=- started=3 -> 0x80070057 (request @7018F690 not readable)");
  }

  // ---- Task 11 cols round: the title table, the sum at the write, the read's columns ----
  using meet::OldValue;
  using S = std::optional<std::string>;
  using Cols = std::vector<Column>;
  using Ids16 = std::vector<uint16_t>;
  {  // A. the title table: per view its count of sum and last columns (the controller's count over view_table.txt);
     // every view has its rating column; 201 entries in these 12 views, 555 in the table (Task 16b: every view)
    struct Count {
      uint32_t view;
      int sum, last;
    };
    const Count want[12] = {{0x0B, 3, 2}, {0x0C, 3, 2},  {0x0D, 9, 1},  {0x0E, 0, 3},  {0x0F, 0, 3},  {0x10, 3, 2},
                            {0x11, 3, 2}, {0x18, 46, 1}, {0x19, 46, 1}, {0x1A, 0, 61}, {0x1E, 3, 2}, {0x1F, 3, 2}};
    int total = 0;
    for (const Count& c : want) {
      int s = 0, l = 0;
      for (const TitleColumn& t : kTitleColumns) {
        if (t.view == c.view) ++(t.sum ? s : l);
      }
      CHECK(s == c.sum && l == c.last);
      if (s != c.sum || l != c.last) std::printf("  view 0x%X: %d sum, %d last\n", c.view, s, l);
      total += s + l;
      CHECK(InTitleTable(c.view));
      CHECK(FindTitleColumn(c.view, 65534) != nullptr);
    }
    // real online Task 16b (R146, R154): the table holds every view of the title data, 555 entries; these 12 still 201
    CHECK(total == 201 && kTitleColumns.size() == 555);
    // the whole table pinned (fix round, R156 item 2): 64-bit FNV-1a over 11 bytes per entry in order (view 4 bytes
    // big-endian, column 2, property 4, then 1 for sum or 0); the value is the controller's script over view_table.txt
    // (Task 16b, R154: re-pinned from np_runs/ro/t16b/impl/fnv_table.py over the 555-entry table, which gives the old
    // 0x975d6a9beeb1633d over the old 201-entry table)
    uint64_t fnv = 0xcbf29ce484222325ull;
    for (const TitleColumn& t : kTitleColumns) {
      Bytes e(11, 0);
      Put32(e, 0, t.view);
      Put16(e, 4, t.column);
      Put32(e, 6, t.property);
      e[10] = t.sum ? 1 : 0;
      for (const uint8_t byte : e) fnv = (fnv ^ byte) * 0x100000001b3ull;
    }
    CHECK(fnv == 0x206d5fa5bdcd12b9ull);
    if (fnv != 0x206d5fa5bdcd12b9ull) std::printf("  table FNV-1a 0x%016llx\n", static_cast<unsigned long long>(fnv));
    // no (view, column) and no (view, property) twice
    int repeats = 0;
    for (size_t i = 0; i < kTitleColumns.size(); ++i) {
      for (size_t j = i + 1; j < kTitleColumns.size(); ++j) {
        const TitleColumn& a = kTitleColumns[i];
        const TitleColumn& b = kTitleColumns[j];
        if (a.view == b.view && (a.column == b.column || a.property == b.property)) ++repeats;
      }
    }
    CHECK(repeats == 0);
    for (const uint32_t v : {0x23u, 0x24u, 0x7Fu, 0xFFFF0000u, 0u}) {  // Task 16b (R154): views outside the 555
      CHECK(!InTitleTable(v) && !FindTitleColumn(v, 1) && !FindTitleColumn(v, 65534) &&
            !FindTitleProperty(v, 0x00000005) && !FindTitleProperty(v, 0x20000009));
    }
    // Custom Time Attack (Tag — All Stages) views 0x30-0x33 mirror retail Time Attack (Tag) 0x20/0x02/0x21/0x22
    for (const uint32_t v : {0x30u, 0x31u, 0x32u, 0x33u}) {
      CHECK(InTitleTable(v));
      const TitleColumn* col1 = FindTitleColumn(v, 1);
      const TitleColumn* col2 = FindTitleColumn(v, 2);
      const TitleColumn* col3 = FindTitleColumn(v, 3);
      const TitleColumn* col4 = FindTitleColumn(v, 4);
      const TitleColumn* rate = FindTitleColumn(v, 65534);
      CHECK(col1 && col1->property == 0x10000005u && !col1->sum);
      CHECK(col2 && col2->property == 0x00000005u && !col2->sum);
      CHECK(col3 && col3->property == 0x00000006u && !col3->sum);
      CHECK(col4 && col4->property == 0x00000007u && !col4->sum);
      CHECK(rate && rate->property == 0x20000006u && !rate->sum);
      const TitleColumn* pr = FindTitleProperty(v, 0x20000006u);
      CHECK(pr && pr->column == 65534 && !pr->sum);
      const std::optional<StoredRow> row =
          RowFromRecord(v, {{"p10000005", "0000afc8"}, {"p20000006", "000fffffffff5038"}}, {1, 2, 3, 4});
      CHECK(row && row->rating == 0x000FFFFFFFFF5038ll && row->columns.size() == 4);
    }
    // property 0x20000015: summed as 0x0D's rating, last in 0x0E and 0x0F (column 2) and as 0x1A's rating
    const TitleColumn* d15 = FindTitleProperty(0x0D, 0x20000015);
    const TitleColumn* e15 = FindTitleProperty(0x0E, 0x20000015);
    const TitleColumn* f15 = FindTitleProperty(0x0F, 0x20000015);
    const TitleColumn* a15 = FindTitleProperty(0x1A, 0x20000015);
    CHECK(d15 && d15->sum && d15->column == 65534 && d15->view == 0x0Du);
    CHECK(e15 && !e15->sum && e15->column == 2 && f15 && !f15->sum && f15->column == 2);
    CHECK(a15 && !a15->sum && a15->column == 65534 && a15->view == 0x1Au);
    // view 0x0C by column id; the same column id in another view is another property
    const TitleColumn* c2 = FindTitleColumn(0x0C, 2);
    const TitleColumn* c3 = FindTitleColumn(0x0C, 3);
    const TitleColumn* c4 = FindTitleColumn(0x0C, 4);
    const TitleColumn* c1 = FindTitleColumn(0x0C, 1);
    const TitleColumn* cr = FindTitleColumn(0x0C, 65534);
    CHECK(c2 && c2->property == 0x20000009u && c2->sum && c3 && c3->property == 0x2000000Au && c3->sum && c4 &&
          c4->property == 0x2000000Bu && c4->sum);
    CHECK(c1 && c1->property == 0x00000005u && !c1->sum && cr && cr->property == 0x2000000Cu && !cr->sum);
    const TitleColumn* e2 = FindTitleColumn(0x0E, 2);
    CHECK(e2 && e2->property == 0x20000015u);  // NOT 0x20000009 (0x0B's column 2)
    CHECK(!FindTitleColumn(0x0C, 9) && !FindTitleColumn(0x0C, 0) && !FindTitleProperty(0x0C, 0x20000018));
    const TitleColumn* d8 = FindTitleColumn(0x0D, 8);
    CHECK(d8 && d8->property == 0x10000014u && d8->sum);
    const TitleColumn* x46 = FindTitleColumn(0x19, 46);
    const TitleColumn* a60 = FindTitleColumn(0x1A, 60);
    CHECK(x46 && x46->property == 0x20000046u && x46->sum && a60 && a60->property == 0x20000083u && !a60->sum);
  }
  {  // B. the sum: AddHex at each width
    CHECK(AddHex("0000000000000005", "0000000000000007") == S("000000000000000c"));  // NOT ...07 (the last write)
    CHECK(AddHex("0000000000000001", "ffffffffffffffff") == S("0000000000000000"));  // 1 then -1, 64-bit
    CHECK(AddHex("00000001", "ffffffff") == S("00000000"));                          // 1 then -1, 32-bit
    CHECK(AddHex("ffffffffffffffff", "0000000000000002") == S("0000000000000001"));  // wraps at 64 bits
    CHECK(AddHex("7fffffffffffffff", "0000000000000001") == S("8000000000000000"));
    CHECK(AddHex("ffffffff", "00000002") == S("00000001"));  // wraps at 32 bits: NOT 100000001 or 0000000100000001
    CHECK(AddHex("7fffffff", "00000001") == S("80000000"));
    CHECK(AddHex("0000000A", "0000000b") == S("00000015"));  // either case in, lowercase out
    CHECK(!AddHex("00000005", "0000000000000007") && !AddHex("0000000000000005", "00000007"));  // widths differ
    CHECK(!AddHex("0000000g", "00000001") && !AddHex("", "00000001") && !AddHex(" 0000005", "00000001"));
    CHECK(!AddHex("12", "12") && !AddHex("000000000001", "000000000001") && !AddHex("0000000x", "0000000x"));
  }
  {  // B. the sum: SumCombine for view 0x0C (2 p20000009, 3 p2000000a, 4 p2000000b summed; 1 p00000005, rating
     // p2000000c last), with each case of an old value
    std::vector<SumNote> notes;
    const meet::Combine c = SumCombine(0x0C, &notes);
    CHECK(c("p20000009", "0000000000000007", OldValue::kHeld, "0000000000000005") == "000000000000000c");  // NOT 7
    CHECK(c("p2000000c", "0000000000000001", OldValue::kHeld, "0000000000000005") == "0000000000000001");  // last
    CHECK(c("p00000005", "00000003", OldValue::kHeld, "00000004") == "00000003");                          // last
    CHECK(c("p20000018", "0000000000000001", OldValue::kHeld, "0000000000000005") == "0000000000000001");  // not 0x0C's
    CHECK(c("rating", "5", OldValue::kHeld, "7") == "5");  // a hand key: never summed
    CHECK(c("p2000000a", "0000000000000001", OldValue::kNoFile, "") == "0000000000000001");
    CHECK(c("p2000000a", "0000000000000001", OldValue::kNoKey, "") == "0000000000000001");
    CHECK(c("p2000000b", "ffffffffffffffff", OldValue::kMalformedFile, "") == "ffffffffffffffff");
    CHECK(c("p2000000b", "0000000000000001", OldValue::kHeld, "00000005") == "0000000000000001");  // old: 8 digits
    CHECK(c("p2000000b", "0000000000000001", OldValue::kHeld, "ffffffffffffffff") == "0000000000000000");  // 1, -1: 0
    const std::vector<SumNote> want = {
        {0x20000009, "0000000000000007", "000000000000000c", SumCase::kAdded},
        {0x2000000A, "0000000000000001", "0000000000000001", SumCase::kNoFile},
        {0x2000000A, "0000000000000001", "0000000000000001", SumCase::kNoKey},
        {0x2000000B, "ffffffffffffffff", "ffffffffffffffff", SumCase::kReplacedMalformed},
        {0x2000000B, "0000000000000001", "0000000000000001", SumCase::kBadOld},
        {0x2000000B, "0000000000000001", "0000000000000000", SumCase::kAdded}};
    CHECK(notes == want);
    if (notes != want) std::printf("  notes: %zu\n", notes.size());
    // the same write to a view not in the table: as written, no note
    std::vector<SumNote> none;
    const meet::Combine x = SumCombine(0x23, &none);  // Task 16b (R154): 0x0A is in the table now (no sum column)
    CHECK(x("p20000009", "0000000000000007", OldValue::kHeld, "0000000000000005") == "0000000000000007" &&
          none.empty());
    // a 32-bit summed property (0x0D column 8, p10000014): 1 then -1; 0x0D's rating p20000015 sums, 0x1A's does not
    const meet::Combine d = SumCombine(0x0D, nullptr);
    CHECK(d("p10000014", "ffffffff", OldValue::kHeld, "00000001") == "00000000");
    CHECK(d("p20000015", "0000000000000001", OldValue::kHeld, "0000000000000002") == "0000000000000003");
    const meet::Combine a = SumCombine(0x1A, nullptr);
    CHECK(a("p20000015", "0000000000000001", OldValue::kHeld, "0000000000000002") == "0000000000000001");
    // a key that is not "p" and 8 hex digits is never summed
    CHECK(SumCombine(0x0C, nullptr)("p2000000", "0000000000000001", OldValue::kHeld, "0000000000000005") ==
          "0000000000000001");
    CHECK(SumCombine(0x0C, nullptr)("p2000000a0", "0000000000000001", OldValue::kHeld, "0000000000000005") ==
          "0000000000000001");
  }
  {  // B5. the write's view line with totals: a summed property added, a last one, a summed one restarted
    const Bytes zero8(8, 0), one8 = {0, 0, 0, 0, 0, 0, 0, 1}, minus8(8, 0xFF), minus4(4, 0xFF);
    const std::vector<Property> p = {{0x2000000C, 0x02, zero8}, {0x2000000A, 0x02, one8}, {0x2000000B, 0x02, minus8}};
    const std::vector<SumNote> sums = {{0x2000000A, "0000000000000001", "0000000000000002", SumCase::kAdded},
                                       {0x2000000B, "ffffffffffffffff", "ffffffffffffffff", SumCase::kNoKey}};
    CHECK(WriteViewLine(0x0009000000000001ull, WriteView{0x0C, 3, 0x833FE358}, p,
                        StoreResult{StoreResult::Kind::kStored, ""}, sums) ==
          "stand-in stats_write view: xuid=0009000000000001 view=0x0000000C properties=3 taken=3 at=@833FE358 "
          "[p2000000c:2=0000000000000000 (0), p2000000a:2=0000000000000001 (1) total=0000000000000002 (2), "
          "p2000000b:2=ffffffffffffffff (-1) total=ffffffffffffffff (-1) restarted (no key)] store=stored");
    // the other cases' words, and a 32-bit total
    const std::vector<Property> q = {{0x2000000B, 0x02, minus8}, {0x10000014, 0x01, minus4}};
    CHECK(WriteViewLine(0x0009000000000001ull, WriteView{0x0D, 2, 0x833FE478}, q,
                        StoreResult{StoreResult::Kind::kStored, "", true},
                        {{0x2000000B, "ffffffffffffffff", "ffffffffffffffff", SumCase::kReplacedMalformed},
                         {0x10000014, "ffffffff", "00000000", SumCase::kAdded}}) ==
          "stand-in stats_write view: xuid=0009000000000001 view=0x0000000D properties=2 taken=2 at=@833FE478 "
          "[p2000000b:2=ffffffffffffffff (-1) total=ffffffffffffffff (-1) restarted (replaced a malformed file), "
          "p10000014:1=ffffffff (-1) total=00000000 (0)] store=stored (replaced a malformed file)");
    CHECK(WriteViewLine(0x0009000000000001ull, WriteView{0x0D, 2, 0x833FE478}, q,
                        StoreResult{StoreResult::Kind::kStored, ""},
                        {{0x2000000B, "ffffffffffffffff", "ffffffffffffffff", SumCase::kNoFile},
                         {0x10000014, "ffffffff", "ffffffff", SumCase::kBadOld}}) ==
          "stand-in stats_write view: xuid=0009000000000001 view=0x0000000D properties=2 taken=2 at=@833FE478 "
          "[p2000000b:2=ffffffffffffffff (-1) total=ffffffffffffffff (-1) restarted (no file), "
          "p10000014:1=ffffffff (-1) total=ffffffff (-1) restarted (old value not 8 hex digits)] store=stored");
    // fix round (R156 item 4): one property id written twice in one view: the store keeps (and sums) the last copy
    // only, so total= follows the last copy and the first shows its written value alone
    const Bytes two8 = {0, 0, 0, 0, 0, 0, 0, 2};
    const std::vector<Property> twice = {{0x2000000A, 0x02, one8}, {0x2000000A, 0x02, two8}};
    CHECK(WriteViewLine(0x0009000000000001ull, WriteView{0x0C, 2, 0x833FE358}, twice,
                        StoreResult{StoreResult::Kind::kStored, ""},
                        {{0x2000000A, "0000000000000002", "0000000000000005", SumCase::kAdded}}) ==
          "stand-in stats_write view: xuid=0009000000000001 view=0x0000000C properties=2 taken=2 at=@833FE358 "
          "[p2000000a:2=0000000000000001 (1), p2000000a:2=0000000000000002 (2) total=0000000000000005 (5)] "
          "store=stored");
    // nothing stored: no total
    CHECK(WriteViewLine(0x0009000000000001ull, WriteView{0x0C, 3, 0x833FE358}, p,
                        StoreResult{StoreResult::Kind::kRefused, "x"}, sums) ==
          "stand-in stats_write view: xuid=0009000000000001 view=0x0000000C properties=3 taken=3 at=@833FE358 "
          "[p2000000c:2=0000000000000000 (0), p2000000a:2=0000000000000001 (1), p2000000b:2=ffffffffffffffff (-1)] "
          "store=refused (x)");
  }
  {  // C. the read's columns: view 0x0C, columns 2, 3, 4 (p20000009, p2000000a, p2000000b) = 1, 1, 0 and its rating
    const meet::Record rec = {{"p20000009", "0000000000000001"}, {"p2000000a", "0000000000000001"},
                              {"p2000000b", "0000000000000000"}, {"p2000000c", "0000000000000005"},
                              {"p00000005", "00000000"}};
    std::optional<StoredRow> r = RowFromRecord(0x0C, rec, {2, 3, 4});
    CHECK(r && r->rank == 1 && r->rating == 5);
    CHECK(r && r->columns == (Cols{{2, 2, 1}, {3, 2, 1}, {4, 2, 0}}) && r->left_out.empty());
    // values that tell the columns apart (columns 2, 3, 4 = 3, 7, -2); no rating property held: rating 0
    const meet::Record rec2 = {
        {"p20000009", "0000000000000003"}, {"p2000000a", "0000000000000007"}, {"p2000000b", "fffffffffffffffe"}};
    r = RowFromRecord(0x0C, rec2, {2, 3, 4});
    CHECK(r && r->columns == (Cols{{2, 2, 3}, {3, 2, 7}, {4, 2, 0xFFFFFFFFFFFFFFFEull}}) && r->rating == 0);
    r = RowFromRecord(0x0C, rec2, {4, 2});  // in the order asked: NOT 2, 4
    CHECK(r && r->columns == (Cols{{4, 2, 0xFFFFFFFFFFFFFFFEull}, {2, 2, 3}}));
    // without p2000000b: column 4 given as UNSET, value 0 (the reference's backend; Q1)
    r = RowFromRecord(0x0C, {{"p20000009", "0000000000000001"}, {"p2000000a", "0000000000000001"}}, {2, 3, 4});
    CHECK(r && r->columns == (Cols{{2, 2, 1}, {3, 2, 1}, {4, 0xFF, 0}}));
    // asked 9 (not in 0x0C's table) and the system ids: left out and named, in the order asked
    r = RowFromRecord(0x0C, rec, {9, 2, 65535, 65534, 65533});
    CHECK(r && r->columns == (Cols{{2, 2, 1}}) && r->left_out == (Ids16{9, 65535, 65534, 65533}));
    // a 4-byte property (0x0D column 8, p10000014, type 1) with a negative value: the first 4 bytes, the rest zero
    r = RowFromRecord(0x0D, {{"p10000014", "ffffff9c"}, {"p20000015", "0000000000000003"}}, {8, 1});
    // (mark round, R159: 0x0D's column 1 is the stand-in's answer, type 2 value 1, no longer UNSET)
    CHECK(r && r->rating == 3 &&
          r->columns == (Cols{{8, 1, 0xFFFFFF9C00000000ull}, {1, 2, 1, false, true}}));  // NOT ..FFFF9C
    // a context property (top nibble 0, 4 bytes): 0x0C column 1, p00000005. Xbox Live / DOA4's stats_GetColumnValue
    // (0x824443F0) only reads X_USER_DATA_TYPE INT32 (1) and INT64 (2), returning 0 for CONTEXT (0); the game's own
    // write templates also tag 0x00000005/6/7 as INT32 (1).
    r = RowFromRecord(0x0C, {{"p00000005", "00000007"}}, {1});
    CHECK(r && r->columns == (Cols{{1, 1, 0x0000000700000000ull}}) && r->rating == 0);
    // Time Attack & Survival single/tag boards: Flag (0x00000005), Character (0x00000006) and Tag Partner
    // (0x00000007) must all carry X_USER_DATA_TYPE INT32 (1) so DOA4 reads the real characters instead of 0 (Zack /
    // 0xFD -> Spartan).
    r = RowFromRecord(0x01,
                      {{"p10000005", "00001234"},
                       {"p00000005", "00000002"},
                       {"p00000006", "0000000a"},
                       {"p20000006", "000fffffffffedcc"}},
                      {1, 2, 3});
    CHECK(r && r->columns == (Cols{{1, 1, 0x0000123400000000ull},
                                   {2, 1, 0x0000000200000000ull},
                                   {3, 1, 0x0000000A00000000ull}}));
    r = RowFromRecord(0x02,
                      {{"p10000005", "00002345"},
                       {"p00000005", "00000003"},
                       {"p00000006", "00000005"},
                       {"p00000007", "0000000e"},
                       {"p20000006", "000fffffffffdcbb"}},
                      {1, 2, 3, 4});
    CHECK(r && r->columns == (Cols{{1, 1, 0x0000234500000000ull},
                                   {2, 1, 0x0000000300000000ull},
                                   {3, 1, 0x0000000500000000ull},
                                   {4, 1, 0x0000000E00000000ull}}));
    r = RowFromRecord(0x04,
                      {{"p10000008", "00000019"},
                       {"p00000005", "00000001"},
                       {"p00000006", "00000010"},
                       {"p20000007", "00000000000f4240"}},
                      {1, 2, 3});
    CHECK(r && r->rating == 1000000 &&
          r->columns == (Cols{{1, 1, 0x0000001900000000ull},
                              {2, 1, 0x0000000100000000ull},
                              {3, 1, 0x0000001000000000ull}}));
    r = RowFromRecord(0x08,
                      {{"p10000008", "00000032"},
                       {"p00000005", "00000004"},
                       {"p00000006", "00000007"},
                       {"p00000007", "00000014"},
                       {"p20000007", "00000000001e8480"}},
                      {1, 2, 3, 4});
    CHECK(r && r->rating == 2000000 &&
          r->columns == (Cols{{1, 1, 0x0000003200000000ull},
                              {2, 1, 0x0000000400000000ull},
                              {3, 1, 0x0000000700000000ull},
                              {4, 1, 0x0000001400000000ull}}));
    // only a property outside the view's table: no row; a value that is not 8 or 16 hex digits is not held
    CHECK(!RowFromRecord(0x0C, {{"p20000018", "0000000000002774"}}, {2, 3, 4}));
    CHECK(!RowFromRecord(0x0C, {{"p2000000a", "000000000000000z"}}, {2}));
    r = RowFromRecord(0x0C, {{"p20000009", "0000000000000001"}, {"p2000000a", "zz"}}, {3, 4});
    // fix round (R156 item 5): the present-but-bad key is UNSET in the reply and marked bad for the log; the absent
    // one is UNSET and not marked
    CHECK(r && r->columns == (Cols{{3, 0xFF, 0, true}, {4, 0xFF, 0, false}}));
    // the hand keys alone: on a view in the table its asked columns as UNSET; on a view not in it all left out
    r = RowFromRecord(0x0C, {{"rank", "4"}}, {2});
    CHECK(r && r->rank == 4 && r->columns == (Cols{{2, 0xFF, 0}}));
    r = RowFromRecord(0x23, {{"rating", "1"}}, {2, 3});  // Task 16b (R154): 0x0A is in the table now
    CHECK(r && r->columns.empty() && r->left_out == (Ids16{2, 3}));
    // 0x0E: its column 2 (p20000015) when asked; the rating column 65534 is never a column
    r = RowFromRecord(0x0E, {{"p20000018", "0000000000002774"}, {"p20000015", "0000000000000009"}}, {2, 65534});
    CHECK(r && r->rating == 10100 && r->columns == (Cols{{2, 2, 9}}) && r->left_out == (Ids16{65534}));
    // 0x0E holding only 0x20000015, not its rating: a row with rating 0 (an input rp11a's tests did not cover)
    r = RowFromRecord(0x0E, {{"p20000015", "0000000000000009"}});
    CHECK(r && r->rank == 1 && r->rating == 0 && r->columns.empty());
    // the rows source passes the asked columns through and keeps them in its hit
    const ReadRecord read = [&](uint64_t, uint32_t view, meet::StatsMiss*) -> std::optional<meet::Record> {
      if (view == 0x0C) return rec;
      return std::nullopt;
    };
    std::vector<StoredHit> hits;
    const std::optional<StoredRow> row = StoreRows(read, &hits)(0x0C, id1, {4, 9});
    CHECK(row && row->columns == (Cols{{4, 2, 0}}) && row->left_out == (Ids16{9}));
    CHECK(hits.size() == 1 && hits[0].row.columns == (Cols{{4, 2, 0}}) && hits[0].row.left_out == (Ids16{9}));
  }
  {  // D. BuildReply with columns: two views, two ids (descending), rows with 0, 3, 1 and 2 columns; every byte
    Request r = Valid();
    r.xuids_count = 2;
    r.specs_count = 2;
    r.results_ptr = 0x40001010;
    r.results_size = 0x180;
    int calls = 0;
    bool asked_ok = true;
    const RowsSource src = [&](uint32_t view, uint64_t id, const std::vector<uint16_t>& asked) -> std::optional<StoredRow> {
      ++calls;
      if (asked != (view == 0x0C ? Ids16{2, 3, 4} : Ids16{8, 1, 7})) asked_ok = false;  // each view's own spec
      if (view == 0x0C && id == id1) return StoredRow{1, 5, {{2, 2, 3}, {3, 2, 7}, {4, 2, 0}}, {}};
      if (view == 0x0D && id == id2) return StoredRow{1, -2, {{8, 1, 0xFFFFFF9C00000000ull}}, {}};
      if (view == 0x0D && id == id1) return StoredRow{1, 9, {{1, 2, 0x0102030405060708ull}, {7, 0xFF, 0}}, {}};
      return std::nullopt;
    };
    const Reply got = BuildReply(r, two, {View{0x0C, {2, 3, 4}}, View{0x0D, {8, 1, 7}}}, Shape::kRowPerId, src);
    CHECK(calls == 4 && asked_ok);
    Bytes want(0x180, 0);
    Put32(want, 0, 2);
    Put32(want, 4, 0x40001018);
    Put32(want, 0x08, 0x0C);  // view 0x0C: 2 rows at 0x28
    Put32(want, 0x08 + 8, 2);
    Put32(want, 0x08 + 12, 0x40001010 + 0x28);
    Put32(want, 0x18, 0x0D);  // view 0x0D: 2 rows at 0xD0 (after 0x0C's rows and its one column array)
    Put32(want, 0x18 + 8, 2);
    Put32(want, 0x18 + 12, 0x40001010 + 0xD0);
    Put64(want, 0x28, id2);  // a blank row: no column
    Put64(want, 0x58, id1);
    Put32(want, 0x58 + 8, 1);
    Put64(want, 0x58 + 16, 5);
    Put32(want, 0x58 + 40, 3);
    Put32(want, 0x58 + 44, 0x40001010 + 0x88);
    Put16(want, 0x88, 2);  // columns at 0x88: id at +0, type at +8, value at +16
    want[0x88 + 8] = 2;
    Put64(want, 0x88 + 16, 3);
    Put16(want, 0xA0, 3);
    want[0xA0 + 8] = 2;
    Put64(want, 0xA0 + 16, 7);
    Put16(want, 0xB8, 4);
    want[0xB8 + 8] = 2;
    Put64(want, 0xB8 + 16, 0);
    Put64(want, 0xD0, id2);  // view 0x0D's rows
    Put32(want, 0xD0 + 8, 1);
    Put64(want, 0xD0 + 16, 0xFFFFFFFFFFFFFFFEull);
    Put32(want, 0xD0 + 40, 1);
    Put32(want, 0xD0 + 44, 0x40001010 + 0x130);
    Put64(want, 0x100, id1);
    Put32(want, 0x100 + 8, 1);
    Put64(want, 0x100 + 16, 9);
    Put32(want, 0x100 + 40, 2);
    Put32(want, 0x100 + 44, 0x40001010 + 0x148);
    Put16(want, 0x130, 8);  // id2's one column
    want[0x130 + 8] = 1;
    Put64(want, 0x130 + 16, 0xFFFFFF9C00000000ull);
    Put16(want, 0x148, 1);  // id1's two
    want[0x148 + 8] = 2;
    Put64(want, 0x148 + 16, 0x0102030405060708ull);
    Put16(want, 0x160, 7);
    want[0x160 + 8] = 0xFF;  // then zeros from 0x178 to 0x180
    CHECK(got.code == kSuccess);
    CHECK_BYTES(got.bytes, want);
    CHECK(got.rows_cut == 0 && got.columns_cut == 0 && DescribeCut(got).empty());
    // the no-rows shape: the blank row goes, so view 0x0C's row id1 sits at 0x28 and its columns at 0x58
    const Reply nr = BuildReply(r, two, {View{0x0C, {2, 3, 4}}, View{0x0D, {8, 1, 7}}}, Shape::kNoRows, src);
    CHECK(nr.code == kSuccess && nr.bytes.size() == 0x180);
    if (nr.bytes.size() == 0x180) {
      Bytes head(nr.bytes.begin(), nr.bytes.begin() + 0x70);
      Bytes w(0x70, 0);
      Put32(w, 0, 2);
      Put32(w, 4, 0x40001018);
      Put32(w, 0x08, 0x0C);
      Put32(w, 0x08 + 8, 1);
      Put32(w, 0x08 + 12, 0x40001010 + 0x28);
      Put32(w, 0x18, 0x0D);
      Put32(w, 0x18 + 8, 2);
      Put32(w, 0x18 + 12, 0x40001010 + 0xA0);  // 0x28 + 0x30 + 3 * 0x18
      Put64(w, 0x28, id1);
      Put32(w, 0x28 + 8, 1);
      Put64(w, 0x28 + 16, 5);
      Put32(w, 0x28 + 40, 3);
      Put32(w, 0x28 + 44, 0x40001010 + 0x58);
      Put16(w, 0x58, 2);
      w[0x58 + 8] = 2;
      Put64(w, 0x58 + 16, 3);
      CHECK_BYTES(head, w);
    }
  }
  {  // D. a result that fits the rows and not every column array: one view, ids id2 (3 columns, 0x48 bytes) and id1
     // (1 column, 0x18). Rows at 0x18 to 0x78. The reference allocates one array per row in row order, and an
     // allocation that does not fit moves nothing (fork: leaderboard_object_json.cc:33-43, :400-411): at size 0xB0 id2's
     // array (0x78 + 0x48 = 0xC0) does not fit and that row keeps no column (:439-441), id1's (0x78 to 0x90) does
    const RowsSource src = [&](uint32_t, uint64_t id, const std::vector<uint16_t>&) -> std::optional<StoredRow> {
      if (id == id2) return StoredRow{1, 5, {{2, 2, 3}, {3, 2, 7}, {4, 2, 0}}, {}};
      return StoredRow{1, 6, {{2, 2, 1}}, {}};
    };
    Request t = Valid();
    t.xuids_count = 2;
    t.results_ptr = 0x40001010;
    t.results_size = 0xB0;
    const Reply cut = BuildReply(t, two, {View{0x0C, {2, 3, 4}}}, Shape::kRowPerId, src);
    Bytes w(0xB0, 0);
    Put32(w, 0, 1);
    Put32(w, 4, 0x40001018);
    Put32(w, 8, 0x0C);
    Put32(w, 8 + 8, 2);
    Put32(w, 8 + 12, 0x40001010 + 0x18);
    Put64(w, 0x18, id2);  // no column: num_columns 0, columns_ptr 0
    Put32(w, 0x18 + 8, 1);
    Put64(w, 0x18 + 16, 5);
    Put64(w, 0x48, id1);
    Put32(w, 0x48 + 8, 1);
    Put64(w, 0x48 + 16, 6);
    Put32(w, 0x48 + 40, 1);
    Put32(w, 0x48 + 44, 0x40001010 + 0x78);
    Put16(w, 0x78, 2);
    w[0x78 + 8] = 2;
    Put64(w, 0x78 + 16, 1);
    CHECK(cut.code == kSuccess);
    CHECK_BYTES(cut.bytes, w);
    CHECK(cut.rows_cut == 0 && cut.columns_cut == 1);
    CHECK(DescribeCut(cut) == " cut=[rows 0, column arrays 1]");
    // the edges: 0xD8 holds both arrays (0x78 to 0xC0, 0xC0 to 0xD8); 0xD7 holds id2's and not id1's
    t.results_size = 0xD8;
    const Reply all = BuildReply(t, two, {View{0x0C, {2, 3, 4}}}, Shape::kRowPerId, src);
    CHECK(all.code == kSuccess && all.columns_cut == 0 && all.bytes.size() == 0xD8);
    if (all.bytes.size() == 0xD8) {
      CHECK(all.bytes[0x18 + 43] == 3 && all.bytes[0x18 + 47] == 0x88 && all.bytes[0x48 + 43] == 1 &&
            all.bytes[0x48 + 47] == 0xD0);  // 0x40001088 and 0x400010D0
    }
    t.results_size = 0xD7;
    const Reply last = BuildReply(t, two, {View{0x0C, {2, 3, 4}}}, Shape::kRowPerId, src);
    CHECK(last.code == kSuccess && last.columns_cut == 1 && last.bytes.size() == 0xD7);
    if (last.bytes.size() == 0xD7) {
      CHECK(last.bytes[0x18 + 43] == 3 && last.bytes[0x18 + 47] == 0x88 && last.bytes[0x48 + 43] == 0 &&
            last.bytes[0x48 + 47] == 0);
    }
    // rows that do not fit are counted too (the rows-truncated request above: 2 views, 2 ids, room for 3 rows)
    Request rt = big;
    rt.specs_count = 2;
    rt.results_size = 0xB8;
    const Reply rows_cut = BuildReply(rt, two, {View{0x0E, {}}, View{0x0B, {}}}, Shape::kRowPerId, EmptyRows());
    CHECK(rows_cut.rows_cut == 1 && rows_cut.columns_cut == 0);
    CHECK(DescribeCut(rows_cut) == " cut=[rows 1, column arrays 0]");
  }
  {  // E. the read line's rows with columns, with left-out ids, and with none
    const StoredHit h1{0x0C, id1, StoredRow{1, 5, {{2, 2, 1}, {3, 2, 1}, {4, 2, 0}}, {}}};
    const StoredHit h2{
        0x0D, id1, StoredRow{1, -3, {{8, 1, 0xFFFFFF9C00000000ull}, {1, 0xFF, 0}, {9, 0, 0xFFFFFFFF00000000ull}},
                             {65534, 12}}};
    const StoredHit h3{0x0E, id2, StoredRow{1, 10100, {}, {}}};
    const StoredHit h4{0x18, id2, StoredRow{2, 0, {{5, 3, 0x400921FB54442D18ull}, {6, 2, 0xFFFFFFFFFFFFFFFEull}}, {}}};
    CHECK(DescribeStored({h1, h2, h3, h4}, "") ==
          " from_store=[0x0000000C:0009000000000001 rank=1 rating=5 columns=[2:2=1, 3:2=1, 4:2=0], "
          "0x0000000D:0009000000000001 rank=1 rating=-3 columns=[8:1=-100, 1:unset, 9:0=4294967295] "
          "left_out=[65534, 12], 0x0000000E:0009000000000002 rank=1 rating=10100 columns=[], "
          "0x00000018:0009000000000002 rank=2 rating=0 columns=[5:3=0x400921fb54442d18, 6:2=-2]]");
    CHECK(DescribeStored({}, "", {}) == " from_store=none");
    // fix round (R156 item 5): a key present with a value that is not 8 or 16 hex digits reads "<id>:bad"
    const StoredHit h5{0x0C, id1, StoredRow{1, 0, {{2, 2, 1}, {3, 0xFF, 0, true}, {4, 0xFF, 0}}, {}}};
    CHECK(DescribeStored({h5}, "") ==
          " from_store=[0x0000000C:0009000000000001 rank=1 rating=0 columns=[2:2=1, 3:bad, 4:unset]]");
  }

  // ---- Task 11 mark round (R159): the stand-in answers view 0x0D's column 1 (property 0x2000000D) as type 2, value 1
  // on every row the store gives for 0x0D, whatever the record holds; the log marks the column when it replaced the
  // stored value. Expected values are literals: rp11b_two's row read (ledger R157 (3)) "1:unset, 2:2=1, 3:unset,
  // 4:unset, 5:2=1, 6:2=2, 7:unset, 8:1=1" with rating 2, and the game's own write p2000000d:2=0000000000000001
  // (R158 (2)).
  {  // F. the rule in RowFromRecord
    // the title table's entry the rule takes its property and type from (the brief: stop if it is not 0x2000000D)
    const TitleColumn* d1 = FindTitleColumn(0x0D, 1);
    CHECK(d1 && d1->property == 0x2000000Du);
    // rp11b_two's 0x0D record: columns 2 (p2000000e), 5 (p20000010), 6 (p20000012), 8 (p10000014) and the rating
    // (p20000015); nothing for column 1
    const meet::Record two_rec = {{"p2000000e", "0000000000000001"}, {"p20000010", "0000000000000001"},
                                  {"p20000012", "0000000000000002"}, {"p10000014", "00000001"},
                                  {"p20000015", "0000000000000002"}};
    const Ids16 all8 = {1, 2, 3, 4, 5, 6, 7, 8};
    // the seven other columns as today (literal), column 1 answered: type 2, value 1, marked
    const Cols seven = {{2, 2, 1}, {3, 0xFF, 0}, {4, 0xFF, 0}, {5, 2, 1}, {6, 2, 2}, {7, 0xFF, 0},
                        {8, 1, 0x0000000100000000ull}};
    auto with_first = [&](const Column& first) {
      Cols c = {first};
      c.insert(c.end(), seven.begin(), seven.end());
      return c;
    };
    const Column answered{1, 2, 1, false, true};
    std::optional<StoredRow> r = RowFromRecord(0x0D, two_rec, all8);
    CHECK(r && r->rank == 1 && r->rating == 2 && r->left_out.empty());
    CHECK(r && r->columns == with_first(answered));  // NOT {1, 0xFF, 0} (today's 1:unset)
    // the property stored as 0, as 5 and malformed: answered and marked each time; a malformed one NOT marked bad
    // "000000000000000g": the right length and not hex, the one value that reaches the parse test of the held check
    for (const char* held : {"0000000000000000", "0000000000000005", "zz", "00000000000000010", "ffffffffffffffff",
                             "000000000000000g"}) {
      meet::Record rec = two_rec;
      rec["p2000000d"] = held;
      r = RowFromRecord(0x0D, rec, all8);
      CHECK(r && r->rank == 1 && r->rating == 2 && r->columns == with_first(answered));
    }
    // 8 hex digits holding 1: the value reads 1 but not with the length of a type 2 property: answered and marked
    {
      meet::Record rec = two_rec;
      rec["p2000000d"] = "00000001";
      r = RowFromRecord(0x0D, rec, all8);
      CHECK(r && r->columns == with_first(answered));
    }
    // stored as 1 with 16 digits (the game's own write): the same column, NOT marked (nothing replaced); a control,
    // today's code gives it too
    meet::Record one_rec = two_rec;
    one_rec["p2000000d"] = "0000000000000001";
    r = RowFromRecord(0x0D, one_rec, all8);
    CHECK(r && r->columns == with_first(Column{1, 2, 1, false, false}));
    // column 1 not asked: two columns as today, no column 1 added (a control)
    r = RowFromRecord(0x0D, two_rec, {2, 5});
    CHECK(r && r->columns == (Cols{{2, 2, 1}, {5, 2, 1}}) && r->left_out.empty());
    // column 1 asked first, last, in the middle: the order asked is the order given
    r = RowFromRecord(0x0D, two_rec, {1, 2, 5});
    CHECK(r && r->columns == (Cols{answered, {2, 2, 1}, {5, 2, 1}}));
    r = RowFromRecord(0x0D, two_rec, {2, 5, 1});
    CHECK(r && r->columns == (Cols{{2, 2, 1}, {5, 2, 1}, answered}));
    r = RowFromRecord(0x0D, two_rec, {6, 1, 2});
    CHECK(r && r->columns == (Cols{{6, 2, 2}, answered, {2, 2, 1}}));
    // asked twice: answered both times (one answer per asked id, as every other column)
    r = RowFromRecord(0x0D, two_rec, {1, 1});
    CHECK(r && r->columns == (Cols{answered, answered}));
    // a row from the hand keys alone is a row the store gives: column 1 answered there too
    r = RowFromRecord(0x0D, {{"rank", "4"}}, {1, 2});
    CHECK(r && r->rank == 4 && r->columns == (Cols{answered, {2, 0xFF, 0}}));
    // views 0x0C (column 1 is p00000005, context emitted as INT32 = 1) and 0x1A (column 1 is p20000048, type 2 like
    // 0x0D's): not substituted by kAnsweredColumns (controls: they go red only under a rule applied to other views)
    r = RowFromRecord(0x0C, {{"p20000009", "0000000000000001"}}, {1, 2});
    CHECK(r && r->columns == (Cols{{1, 0xFF, 0}, {2, 2, 1}}));
    r = RowFromRecord(0x0C, {{"p00000005", "00000000"}, {"p20000009", "0000000000000001"}}, {1});
    CHECK(r && r->columns == (Cols{{1, 1, 0}}));
    r = RowFromRecord(0x1A, {{"p20000049", "0000000000000003"}}, {1, 2});
    CHECK(r && r->columns == (Cols{{1, 0xFF, 0}, {2, 2, 3}}));
    r = RowFromRecord(0x1A, {{"p20000048", "0000000000000000"}}, {1});
    CHECK(r && r->columns == (Cols{{1, 2, 0}}));
    // a 0x0D record that gives no row today gives none: only a property outside 0x0D's table; an empty record
    // (controls: R159 (3), no row is made up)
    CHECK(!RowFromRecord(0x0D, {{"p20000018", "0000000000002774"}}, all8));
    CHECK(!RowFromRecord(0x0D, {}, all8));
    CHECK(!RowFromRecord(0x0D, {{"p2000000d", "zz"}}, all8));  // only a malformed column 1: not held, no row
    // through the rows source: the hit the log line reads carries the answered column
    const ReadRecord read = [&](uint64_t, uint32_t view, meet::StatsMiss*) -> std::optional<meet::Record> {
      if (view == 0x0D) return two_rec;
      return std::nullopt;
    };
    std::vector<StoredHit> hits;
    const std::optional<StoredRow> row = StoreRows(read, &hits)(0x0D, id1, all8);
    CHECK(row && row->columns == with_first(answered));
    CHECK(hits.size() == 1 && hits[0].row.columns == with_first(answered));
  }
  {  // F. the reply's bytes for rp11b_two's record: one view 0x0D, one id, columns 1 to 8 asked. Header at 0, the view
     // at 8, the row at 0x18 (to 0x48), its column array at 0x48 (8 columns of 0x18, to 0x108)
    const meet::Record two_rec = {{"p2000000e", "0000000000000001"}, {"p20000010", "0000000000000001"},
                                  {"p20000012", "0000000000000002"}, {"p10000014", "00000001"},
                                  {"p20000015", "0000000000000002"}};
    const ReadRecord read = [&](uint64_t, uint32_t view, meet::StatsMiss*) -> std::optional<meet::Record> {
      if (view == 0x0D) return two_rec;
      return std::nullopt;
    };
    Request t = Valid();
    t.results_ptr = 0x40001010;
    t.results_size = 0x108;
    const Reply got =
        BuildReply(t, {id1}, {View{0x0D, {1, 2, 3, 4, 5, 6, 7, 8}}}, Shape::kRowPerId, StoreRows(read, nullptr));
    Bytes w(0x108, 0);
    Put32(w, 0, 1);
    Put32(w, 4, 0x40001018);
    Put32(w, 8, 0x0D);
    Put32(w, 8 + 8, 1);
    Put32(w, 8 + 12, 0x40001010 + 0x18);
    Put64(w, 0x18, id1);
    Put32(w, 0x18 + 8, 1);   // rank
    Put64(w, 0x18 + 16, 2);  // rating
    Put32(w, 0x18 + 40, 8);
    Put32(w, 0x18 + 44, 0x40001010 + 0x48);
    Put16(w, 0x48, 1);  // column 1: type 2 at +8, value 1 at +16 (NOT type 0xFF, value 0)
    w[0x48 + 8] = 2;
    Put64(w, 0x48 + 16, 1);
    Put16(w, 0x60, 2);
    w[0x60 + 8] = 2;
    Put64(w, 0x60 + 16, 1);
    Put16(w, 0x78, 3);
    w[0x78 + 8] = 0xFF;
    Put16(w, 0x90, 4);
    w[0x90 + 8] = 0xFF;
    Put16(w, 0xA8, 5);
    w[0xA8 + 8] = 2;
    Put64(w, 0xA8 + 16, 1);
    Put16(w, 0xC0, 6);
    w[0xC0 + 8] = 2;
    Put64(w, 0xC0 + 16, 2);
    Put16(w, 0xD8, 7);
    w[0xD8 + 8] = 0xFF;
    Put16(w, 0xF0, 8);
    w[0xF0 + 8] = 1;
    Put32(w, 0xF0 + 16, 1);  // a 4-byte value in the union's first 4 bytes
    CHECK(got.code == kSuccess && got.rows_cut == 0 && got.columns_cut == 0);
    CHECK_BYTES(got.bytes, w);
    CHECK(got.bytes.size() == 0x108 && got.bytes[0x48 + 8] == 2 && got.bytes[0x48 + 23] == 1);
  }
  {  // F. the read line: the answered column marked "(stand-in)"; no mark when the store held 1; other views unchanged
    const meet::Record two_rec = {{"p2000000e", "0000000000000001"}, {"p20000010", "0000000000000001"},
                                  {"p20000012", "0000000000000002"}, {"p10000014", "00000001"},
                                  {"p20000015", "0000000000000002"}};
    meet::Record one_rec = two_rec;
    one_rec["p2000000d"] = "0000000000000001";
    const meet::Record c_rec = {{"p20000009", "0000000000000001"}, {"p2000000a", "0000000000000001"}};
    const auto row = [](uint32_t view, const meet::Record& rec, const Ids16& cols) {
      return RowFromRecord(view, rec, cols).value_or(StoredRow{});
    };
    const Ids16 all8 = {1, 2, 3, 4, 5, 6, 7, 8};
    CHECK(DescribeStored({StoredHit{0x0D, id1, row(0x0D, two_rec, all8)}}, "") ==
          " from_store=[0x0000000D:0009000000000001 rank=1 rating=2 columns=[1:2=1(stand-in), 2:2=1, 3:unset, "
          "4:unset, 5:2=1, 6:2=2, 7:unset, 8:1=1]]");
    CHECK(DescribeStored({StoredHit{0x0D, id1, row(0x0D, one_rec, all8)}}, "") ==
          " from_store=[0x0000000D:0009000000000001 rank=1 rating=2 columns=[1:2=1, 2:2=1, 3:unset, 4:unset, "
          "5:2=1, 6:2=2, 7:unset, 8:1=1]]");
    // a row of another view beside it: printed exactly as today (its column 1 unset, no mark)
    CHECK(DescribeStored({StoredHit{0x0C, id2, row(0x0C, c_rec, {1, 2, 3})},
                          StoredHit{0x0D, id1, row(0x0D, two_rec, {2, 1})}},
                         "") ==
          " from_store=[0x0000000C:0009000000000002 rank=1 rating=0 columns=[1:unset, 2:2=1, 3:2=1], "
          "0x0000000D:0009000000000001 rank=1 rating=2 columns=[2:2=1, 1:2=1(stand-in)]]");
    // the mark is the flag's alone: a hand-made column with the flag set prints it, the same without does not
    CHECK(DescribeStored({StoredHit{0x0D, id1, StoredRow{1, 0, {{1, 2, 1, false, true}, {1, 2, 1}}, {}}}}, "") ==
          " from_store=[0x0000000D:0009000000000001 rank=1 rating=0 columns=[1:2=1(stand-in), 1:2=1]]");
  }
  {  // G. M1 session identity round (R298, design D6): the record a player with no 0x0D row is read as online. Asked the
     // game's columns 1..8 (proof ledger R158: columns=[1.., 8]) it gives rank 1, rating 0, column 1 answered (type 2,
     // value 1, marked) and columns 2..8 unset (each is in the title table for 0x0D, so none is left out). Wrong
     // versions excluded: no record (the base: no row is made up), a record for other views, a record that also sets
     // another column (its value would show as set), a record with a rating.
    const std::optional<meet::Record> rec = MadeUpOwnRecord(0x0D);
    CHECK(rec.has_value());
    const std::optional<StoredRow> r = rec ? RowFromRecord(0x0D, *rec, {1, 2, 3, 4, 5, 6, 7, 8}) : std::nullopt;
    CHECK(r && r->rank == 1 && r->rating == 0);
    CHECK(r && r->columns == (std::vector<Column>{{1, 2, 1, false, true}, {2, 0xFF, 0}, {3, 0xFF, 0}, {4, 0xFF, 0},
                                                  {5, 0xFF, 0}, {6, 0xFF, 0}, {7, 0xFF, 0}, {8, 0xFF, 0}}));
    CHECK(r && r->left_out.empty());
    for (const uint32_t view : {0x0Cu, 0x0Fu, 0x10u, 0x11u, 0x1Au, 0x0u}) CHECK(!MadeUpOwnRecord(view).has_value());
  }

  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
