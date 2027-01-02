// Host tests for custom Xbox 360 stage/lobby motto core (src/doa4_motto.h, src/doa4_motto.cpp).
#include "../../src/doa4_motto.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <string>

namespace {
int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::printf("FAIL line %d: %s\n", line, expr);
  }
}
#define CHECK(e) Check((e), #e, __LINE__)

using namespace doa4::motto;

void TestValidation() {
  CHECK(IsValidMotto(""));
  CHECK(IsValidMotto("DOA4 LIVES!"));
  CHECK(IsValidMotto("123456789012345678901"));   // exact 21 ASCII chars
  CHECK(!IsValidMotto("1234567890123456789012")); // 22 ASCII chars -> too long
  CHECK(!IsValidMotto("bad\nline"));
  CHECK(!IsValidMotto("bad\rline"));
  CHECK(!IsValidMotto("bad\ttab"));
  CHECK(!IsValidMotto(std::string("bad\x7F", 4)));
  CHECK(!IsValidMotto(std::string("bad\x00", 4)));
  // Valid Japanese BMP (6 UTF-16 code units, 18 UTF-8 bytes)
  CHECK(IsValidMotto("\xE3\x83\x87\xE3\x83\x83\xE3\x83\x89\xE3\x82\xAA\xE3\x82\xA2"));
  // Non-BMP emoji (U+1F525, 4-byte UTF-8) rejected (DOA4 font table is BMP-only)
  CHECK(!IsValidMotto("\xF0\x9F\x94\xA5"));
  // Malformed UTF-8 rejected
  CHECK(!IsValidMotto("\xFF\xFE"));
  CHECK(!IsValidMotto("\xC0\xAF"));  // overlong '/'
}

void TestEncodeUtf16Be() {
  std::array<uint8_t, kMottoUtf16BufBytes> buf{};
  // Empty string zeroes whole 44-byte buffer (restores retail Xbox 360 launch motto & prevents stack leak).
  buf.fill(0xAAu);
  EncodeMottoUtf16Be("", buf);
  for (uint8_t b : buf) CHECK(b == 0u);

  // ASCII string encodes as big-endian UTF-16 + NUL + zero tail.
  buf.fill(0xBBu);
  EncodeMottoUtf16Be("DOA4", buf);
  CHECK(buf[0] == 0x00u && buf[1] == 'D');
  CHECK(buf[2] == 0x00u && buf[3] == 'O');
  CHECK(buf[4] == 0x00u && buf[5] == 'A');
  CHECK(buf[6] == 0x00u && buf[7] == '4');
  for (size_t i = 8; i < buf.size(); ++i) CHECK(buf[i] == 0u);

  // Max-length 21-char string keeps NUL terminator in slot 21 (bytes 42..43).
  buf.fill(0xCCu);
  EncodeMottoUtf16Be("ABCDEFGHIJKLMNOPQRSTU", buf);
  CHECK(buf[0] == 0x00u && buf[1] == 'A');
  CHECK(buf[40] == 0x00u && buf[41] == 'U');
  CHECK(buf[42] == 0x00u && buf[43] == 0x00u);

  // Japanese BMP U+3042 ('あ' = E3 81 82) -> 0x30 0x42 BE.
  buf.fill(0xDDu);
  EncodeMottoUtf16Be("\xE3\x81\x82", buf);
  CHECK(buf[0] == 0x30u && buf[1] == 0x42u);
  CHECK(buf[2] == 0x00u && buf[3] == 0x00u);

  // Invalid input produces all zeros.
  buf.fill(0xEEu);
  EncodeMottoUtf16Be("1234567890123456789012", buf);
  for (uint8_t b : buf) CHECK(b == 0u);
}

void TestLiveState() {
  SetLocalMotto("Fight On!");
  CHECK(GetLocalMotto() == "Fight On!");
  SetLocalMotto("");
  CHECK(GetLocalMotto().empty());
  SetLocalMotto("Valid");
  SetLocalMotto("invalid\nnewline");
  CHECK(GetLocalMotto().empty());
}

}  // namespace

int main() {
  TestValidation();
  TestEncodeUtf16Be();
  TestLiveState();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
