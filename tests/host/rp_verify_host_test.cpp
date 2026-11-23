// Host test for the retail online proof's XStringVerify answer (src/retail/rp_verify.h, rp_verify.cpp; look-around fix
// round Task 2, U1/U5): the string count read from the marshalled request, and the reply's bytes for the results
// buffer at their edges. Built and run by run_rp_verify_test.bat with rp_verify.cpp alone. Writes no file.
//
// Every expected byte is a literal (the layout: fork src/xenia/kernel/xnet.h:1001-1005 STRING_VERIFY_RESPONSE, u16
// num_strings then u32 string_result_ptr, 6 bytes, then the HRESULT array right after it, fork
// src/xenia/kernel/xam/apps/xlivebase_app.cc:1545-1556), never computed by the code under test.

#include "../../src/retail/rp_verify.h"

#include <cstdint>
#include <cstdio>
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

namespace v = doa4::rp::verify;

// Equal, or the first differing offset printed.
static bool Same(const std::optional<std::vector<uint8_t>>& got, const std::vector<uint8_t>& want) {
  if (!got) {
    std::printf("  no reply, want %zu bytes\n", want.size());
    return false;
  }
  if (got->size() != want.size()) {
    std::printf("  size %zu, want %zu\n", got->size(), want.size());
    return false;
  }
  for (size_t i = 0; i < want.size(); ++i) {
    if ((*got)[i] != want[i]) {
      std::printf("  first difference at 0x%zX: 0x%02X, want 0x%02X\n", i, (*got)[i], want[i]);
      return false;
    }
  }
  return true;
}

int main() {
  {  // the marshalled request as DOA4's own XLive marshaller writes it (fix round 1, LR34; rp_verify.h): title id u32,
     // flags u32, locale size u16, string count u16, every field LITTLE-endian (the marshaller's output stream swaps,
     // generated/default/dead_or_alive_4_recomp.60.cpp sub_82965598 :28717-28724 with sub_82964600's r6 = 0)
    // the 12 header bytes with every field distinct: title 0x4D53080F, flags 0x00000001, locale size 0x0006, count
    // 0x0102 (a big-endian read gives 0x0201; a read of the locale size at +8 gives 6)
    const std::vector<uint8_t> head = {0x0F, 0x08, 0x53, 0x4D, 0x01, 0x00, 0x00, 0x00, 0x06, 0x00, 0x02, 0x01};
    CHECK(v::NumStrings(head) == std::optional<uint16_t>(0x0102));
    // 11 bytes (one short of the count's second byte): no value
    CHECK(!v::NumStrings(std::span<const uint8_t>(head.data(), 11)).has_value());
    CHECK(!v::NumStrings(std::span<const uint8_t>()).has_value());
    // a whole request as the game's marshaller writes it for one comment check (sub_8244A720 -> sub_82964600(0, "en-us",
    // 1, {3, L"abc"}, 14, ...); the request program of schema index 0x0D, 82 04 / 82 00 / 91 05 / 91 06 / a0 01 / a4 ..
    // 03: title (any value here), flags 0, locale size 5 (strlen, no 0), count 1, the locale's 5 bytes, then per string
    // a u16 size and its UTF-8 bytes): the count is 1 (a big-endian read gives 256, the lr5_u1 run's "strings=256")
    const std::vector<uint8_t> whole = {0x0F, 0x08, 0x53, 0x4D, 0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x01, 0x00,
                                        'e',  'n',  '-',  'u',  's',  0x03, 0x00, 'a',  'b',  'c'};
    CHECK(v::NumStrings(whole) == std::optional<uint16_t>(1));
  }
  {  // fix round 1 (LR34): the log's request text, "<size>:<hex of at most the first 16 bytes>", lower case
    CHECK(v::RequestText({}) == "0:");
    const std::vector<uint8_t> five = {0x01, 0x02, 0x0A, 0xB0, 0xFF};
    CHECK(v::RequestText(five) == "5:01020ab0ff");
    std::vector<uint8_t> sixteen(16);
    for (size_t i = 0; i < sixteen.size(); ++i) sixteen[i] = uint8_t(i);
    CHECK(v::RequestText(sixteen) == "16:000102030405060708090a0b0c0d0e0f");
    std::vector<uint8_t> seventeen = sixteen;
    seventeen.push_back(0xEE);
    CHECK(v::RequestText(seventeen) == "17:000102030405060708090a0b0c0d0e0f");  // the size whole, the bytes cut at 16
    CHECK(v::RequestText(std::vector<uint8_t>(0x2834, 0x11)) ==
          "10292:11111111111111111111111111111111");  // the schema's request bound for index 0x0D
  }
  const uint32_t kAt = 0x70997640;  // a results pointer of the kind the game passes (its stack, recon-R1)
  {  // the reply: {u16 num_strings, u32 results_ptr + 6}, then num_strings zero HRESULTs, then zeros to results_size
    // 1 string, the game's 14 bytes: 00 01, 70 99 76 46, 00000000 (accepted), 0000
    CHECK(Same(v::BuildReply(1, kAt, 14),
               {0x00, 0x01, 0x70, 0x99, 0x76, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
    // 2 strings, 14 bytes: 6 + 8 = 14, the last size accepted
    CHECK(Same(v::BuildReply(2, kAt, 14),
               {0x00, 0x02, 0x70, 0x99, 0x76, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
    // 2 strings, 13 bytes: 14 > 13, no reply (the lower edge of the bound)
    CHECK(!v::BuildReply(2, kAt, 13).has_value());
    // 3 strings, 14 bytes: 18 > 14, no reply
    CHECK(!v::BuildReply(3, kAt, 14).has_value());
    // 0 strings, 6 bytes: the header alone
    CHECK(Same(v::BuildReply(0, kAt, 6), {0x00, 0x00, 0x70, 0x99, 0x76, 0x46}));
    CHECK(!v::BuildReply(0, kAt, 5).has_value());
    // a count above 255 (the u16's high byte) and a larger buffer: every byte past the header is zero
    std::vector<uint8_t> big(0x420, 0);
    big[0] = 0x01;
    big[1] = 0x02;
    big[2] = 0x40;
    big[3] = 0x00;
    big[4] = 0x10;
    big[5] = 0x06;
    CHECK(Same(v::BuildReply(0x0102, 0x40001000, 0x420), big));  // 6 + 4 * 258 = 1038 = 0x40E <= 0x420
    CHECK(!v::BuildReply(0x0102, 0x40001000, 0x40D).has_value());  // 0x40E > 0x40D
    // the largest count does not wrap the bound: 6 + 4 * 65535 = 262146
    CHECK(!v::BuildReply(0xFFFF, kAt, 0x40000).has_value());
    CHECK(v::BuildReply(0xFFFF, kAt, 262146).has_value() && v::BuildReply(0xFFFF, kAt, 262146)->size() == 262146u);
  }

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
