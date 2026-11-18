// Host test for the retail online proof's stats read answer (src/retail/rp_stats.h, rp_stats.cpp): the request's
// decoding, the reference's checks in their order, and the reply's bytes in both row shapes; from Task 11 the stats
// write's and flush's decoding, the store record of a view, the read's rows from the store (H1's table and the hand
// keys) and the log lines' text. Built and run by run_rp_stats_test.bat. Writes no file.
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
  {  // the row of a view's record (H1: views 0x0E and 0x0F rate by property 0x20000018)
    using R = std::optional<StoredRow>;
    auto same = [](R a, uint32_t rank, int64_t rating) { return a && a->rank == rank && a->rating == rating; };
    CHECK(kRatingProperty.size() == 2 && kRatingProperty[0].view == 0x0Eu && kRatingProperty[0].property == 0x20000018u &&
          kRatingProperty[1].view == 0x0Fu && kRatingProperty[1].property == 0x20000018u);
    const meet::Record gp = {{"p20000018", "0000000000002774"}};
    CHECK(same(RowFromRecord(0x0E, gp), 1, 10100));
    CHECK(same(RowFromRecord(0x0F, gp), 1, 10100));
    CHECK(same(RowFromRecord(0x0E, {{"p20000018", "ffffffffffffd88c"}}), 1, -10100));
    CHECK(same(RowFromRecord(0x0E, {{"p20000018", "ffffff9c"}}), 1, -100));  // NOT 4294967196: sign-extended
    CHECK(same(RowFromRecord(0x0E, {{"p20000018", "FFFFFF9C"}}), 1, -100));  // either case of digit
    CHECK(!RowFromRecord(0x0B, gp));                    // a view not in the table
    CHECK(!RowFromRecord(0x10, gp) && !RowFromRecord(0x0D, gp));
    CHECK(!RowFromRecord(0x0E, {}));                    // a record without the key
    CHECK(!RowFromRecord(0x0E, {{"p20000019", "0000000000002774"}, {"p10000018", "00002774"}}));  // other properties only
    CHECK(!RowFromRecord(0x0E, {{"p20000018", "2774"}}));                 // neither 8 nor 16 digits
    CHECK(!RowFromRecord(0x0E, {{"p20000018", "000000000000277g"}}));     // not hex
    CHECK(!RowFromRecord(0x0E, {{"p20000018", "00000000000027740"}}));    // 17 digits
    // the hand keys alone (a view not in the table), each alone, and both with the property present: they win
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
    Put32(want, 0x68 + 8, 1);       // view 0x0E's second row (id1): rank 1
    Put64(want, 0x68 + 16, 10100);  // rating 10100
    CHECK(got.code == kSuccess);
    CHECK_BYTES(got.bytes, want);
    CHECK(hits.size() == 1 && hits[0].view == 0x0Eu && hits[0].id == id1 && hits[0].row.rank == 1 &&
          hits[0].row.rating == 10100);
    // the no-rows shape: view 0x0E gets one row (id1) at 0x38, the others none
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
    CHECK(!StoreRows(read, nullptr)(0x0B, id1) && StoreRows(read, nullptr)(0x0E, id1).has_value());
    // the read line's field
    CHECK(DescribeStored({}, "") == " from_store=none");
    CHECK(DescribeStored({}, "no store") == " from_store=none (no store)");
    CHECK(DescribeStored({StoredHit{0x0E, id1, {1, 10100}}, StoredHit{0x0F, id2, {3, -42}}}, "ignored") ==
          " from_store=[0x0000000E:0009000000000001 rank=1 rating=10100, 0x0000000F:0009000000000002 rank=3 "
          "rating=-42]");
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
    const bool rows[5] = {src(0x0E, id1).has_value(), src(0x0B, id1).has_value(), src(0x0E, id2).has_value(),
                          src(0x0B, id2).has_value(), src(0x0F, id2).has_value()};
    CHECK(rows[0] && !rows[1] && !rows[2] && !rows[3] && !rows[4] && hits.size() == 1);
    const std::vector<StoredMiss> want = {{0x0B, id1, StatsMiss::kMalformed}, {0x0E, id2, StatsMiss::kUnreadable}};
    CHECK(misses == want);
    if (misses != want) std::printf("  misses: %zu\n", misses.size());
    CHECK(DescribeStored(hits, "", misses) ==
          " from_store=[0x0000000E:0009000000000001 rank=1 rating=10100] bad_files=[0x0000000B:0009000000000001 "
          "malformed, 0x0000000E:0009000000000002 unreadable]");
    CHECK(DescribeStored({}, "", {{0x0E, id1, StatsMiss::kMalformed}}) ==
          " from_store=none bad_files=[0x0000000E:0009000000000001 malformed]");
    CHECK(DescribeStored({}, "", {}) == " from_store=none");
    // the same request over the same store gives the same text (the fold): a second pass, a second line
    std::vector<StoredHit> hits2;
    std::vector<StoredMiss> misses2;
    const RowsSource src2 = StoreRows(read, &hits2, &misses2);
    const std::pair<uint32_t, uint64_t> asks[] = {{0x0E, id1}, {0x0B, id1}, {0x0E, id2}, {0x0B, id2}, {0x0F, id2}};
    for (const auto& [v, id] : asks) src2(v, id);
    CHECK(DescribeStored(hits2, "", misses2) == DescribeStored(hits, "", misses));
    // no misses list: rows as before
    CHECK(StoreRows(read, nullptr)(0x0E, id1).has_value());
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

  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
