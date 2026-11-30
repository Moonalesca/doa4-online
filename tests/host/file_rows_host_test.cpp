// Host test for src/doa4_file_rows.cpp: the second file table (file numbers 1640 and up) and the rule that picks a file
// number's 4-byte row. No game byte: the addresses are the table's documented ones, and the guest is a map. Each check's
// comment names the wrong version it excludes. Built and run by run_file_rows_test.bat.

#include "../../src/doa4_file_rows.h"

#include <cstdint>
#include <cstdio>
#include <vector>

static int g_failures = 0;
static int g_checks = 0;  // every CHECK that ran: a mutant that skips or ends a section shows here
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace fr = doa4::file_rows;

// A second table well away from the retail one, with a count that is not a power of two.
static constexpr uint32_t kT = 0x40001000;

// The constants, from the plan's table layout and ruling C13 (census Q6: kSafeFile is avt.afs entry 38, file 952, whose
// retail row is at 0x82C3C1C8).
static void TestConstants() {
  std::printf("-- TestConstants\n");
  CHECK(fr::kRetailTable == 0x82C3B2E8u);
  CHECK(fr::kRetailCount == 1640u);
  CHECK(fr::kNoFile == 0xFFFFu);
  CHECK(fr::kSafeFile == 952u);
  CHECK(fr::kRetailTable + 4 * fr::kSafeFile == 0x82C3C1C8u);
}

// The production initial value, read before any Install in this process (main calls this first): "none". Excludes: an
// initialiser that installs something (every later check runs after an Install and could not see it).
static void TestNothingInstalledAtStart() {
  std::printf("-- TestNothingInstalledAtStart\n");
  const fr::Second s = fr::Installed();
  CHECK(s.table == 0 && s.count == 0);
}

static void TestRowAddressRetail() {
  std::printf("-- TestRowAddressRetail\n");
  const fr::Second none{};
  CHECK(fr::RowAddress(none, 0) == fr::kRetailTable);
  CHECK(fr::RowAddress(none, 1) == fr::kRetailTable + 4);  // excludes a stride other than 4
  CHECK(fr::RowAddress(none, 1639) == fr::kRetailTable + 4 * 1639);  // the last retail row is still retail
  CHECK(fr::RowAddress(none, 952) == 0x82C3C1C8u);  // kSafeFile's own row is its retail row
  // Past the retail table with no second table: the safe row, never the row after the table (0x82C3CD88).
  CHECK(fr::RowAddress(none, 1640) == fr::kRetailTable + 4 * fr::kSafeFile);
  CHECK(fr::RowAddress(none, 1640) == 0x82C3C1C8u);
  CHECK(fr::RowAddress(none, 1640) != fr::kRetailTable + 4 * 1640);
  CHECK(fr::RowAddress(none, 65535) == 0x82C3C1C8u);  // kNoFile: the safe row
  // A second table's rows below 1640 are never used: retail rows win there.
  CHECK(fr::RowAddress(fr::Second{kT, 8}, 1639) == fr::kRetailTable + 4 * 1639);
  CHECK(fr::RowAddress(fr::Second{kT, 8}, 0) == fr::kRetailTable);
}

static void TestRowAddressSecond() {
  std::printf("-- TestRowAddressSecond\n");
  const fr::Second s{kT, 8};
  CHECK(fr::RowAddress(s, 1640) == kT);  // row 0 = file 1640
  CHECK(fr::RowAddress(s, 1641) == kT + 4);
  CHECK(fr::RowAddress(s, 1647) == kT + 28);  // the last row (count 8)
  // One past the last row: the safe row. Excludes "<=" for "<" (would read kT + 32, past the table).
  CHECK(fr::RowAddress(s, 1648) == fr::kRetailTable + 4 * fr::kSafeFile);
  CHECK(fr::RowAddress(s, 1648) != kT + 32);
  // The 16-bit mask: 65536 + 1641 is file 1641. Excludes no mask (would give the safe row) and a mask to 15 bits.
  CHECK(fr::RowAddress(s, 65536 + 1641) == kT + 4);
  CHECK(fr::RowAddress(s, 0x10000 + 0) == fr::kRetailTable);
  CHECK(fr::RowAddress(s, 0xFFFF0000u + 1640) == kT);  // only the low 16 bits count
  // kNoFile (65535) is the safe row with a second table installed too.
  CHECK(fr::RowAddress(s, 65535) == fr::kRetailTable + 4 * fr::kSafeFile);
  CHECK(fr::RowAddress(s, fr::kNoFile) == fr::kRetailTable + 4 * fr::kSafeFile);
  // A table of one row: 1640 is in it, 1641 is not.
  CHECK(fr::RowAddress(fr::Second{kT, 1}, 1640) == kT);
  CHECK(fr::RowAddress(fr::Second{kT, 1}, 1641) == fr::kRetailTable + 4 * fr::kSafeFile);
  // A count of 0 is no table, whatever the address says.
  CHECK(fr::RowAddress(fr::Second{kT, 0}, 1640) == fr::kRetailTable + 4 * fr::kSafeFile);
  // A table that runs to the last 16-bit file: 65535 is its row there (count 63896 = 65536 - 1640).
  CHECK(fr::RowAddress(fr::Second{kT, 65536 - 1640}, 65535) == kT + 4 * (65535 - 1640));
  CHECK(fr::RowAddress(fr::Second{kT, 65536 - 1640 - 1}, 65535) == fr::kRetailTable + 4 * fr::kSafeFile);
}

// Install replaces what is installed (ruling C21): a later call wins, Second{} means none.
static void TestInstall() {
  std::printf("-- TestInstall\n");
  fr::Install(fr::Second{kT, 8});
  {
    const fr::Second s = fr::Installed();
    CHECK(s.table == kT && s.count == 8);
  }
  fr::Install(fr::Second{kT + 0x100, 3});  // a second call wins (excludes "first call only")
  {
    const fr::Second s = fr::Installed();
    CHECK(s.table == kT + 0x100 && s.count == 3);
  }
  fr::Install(fr::Second{});
  {
    const fr::Second s = fr::Installed();
    CHECK(s.table == 0 && s.count == 0);
  }
}

// The row's bytes: {u8 archive, u8 0, be16 entry}, the retail table's format. Excludes little-endian (0x34 0x12) and the
// archive in the second byte.
static void TestRowBytes() {
  std::printf("-- TestRowBytes\n");
  CHECK(fr::RowBytes(3, 0x1234) == (std::vector<uint8_t>{3, 0, 0x12, 0x34}));
  CHECK(fr::RowBytes(0, 38) == (std::vector<uint8_t>{0, 0, 0, 38}));  // kSafeFile's row: avt.afs entry 38
  CHECK(fr::RowBytes(5, 0xFFFF) == (std::vector<uint8_t>{5, 0, 0xFF, 0xFF}));
  CHECK(fr::RowBytes(4, 80).size() == 4);
}

int main() {
  TestNothingInstalledAtStart();  // first: before anything installs
  TestConstants();
  TestRowAddressRetail();
  TestRowAddressSecond();
  TestInstall();
  TestRowBytes();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
