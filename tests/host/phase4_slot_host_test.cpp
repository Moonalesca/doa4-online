// Host unit tests for doa4_phase4_slot.h: the unused character's rows, the select cell and the alias. The rows are
// checked against the game's own tables with DOA4_TEST_IMAGE (doa4_test_image.h).

#include "../../src/doa4_phase4_slot.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "doa4_test_image.h"

namespace {

namespace slot = doa4::phase4_slot;

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                                        \
  do {                                                                     \
    ++g_checks;                                                            \
    if (!(cond)) {                                                         \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                                        \
    }                                                                      \
  } while (0)

constexpr uint32_t kNameBlock = 0x40001000;

// Guest memory as a map of the bytes written over an image (or over zeros), with the pages Install opens.
struct Memory {
  std::vector<uint8_t> image;
  std::map<uint32_t, uint8_t> bytes;
  std::set<uint32_t> open;
  int refuse_after = -1;  // the protect call that fails
  int bad_writes = 0;

  uint8_t Read(uint32_t a) const {
    const auto it = bytes.find(a);
    if (it != bytes.end()) return it->second;
    const uint32_t o = a - doa4_test::kImageBase;
    return a >= doa4_test::kImageBase && o < image.size() ? image[o] : uint8_t(0);
  }
  doa4::GuestBytes Guest() {
    return {[this](uint32_t a) { return Read(a); },
            [this](uint32_t a, uint8_t v) {
              if (a >= 0x82000000 && slot::ReadOnly(a) && !open.count(a)) ++bad_writes;
              bytes[a] = v;
            }};
  }
  slot::ProtectFn Protect() {
    return [this](uint32_t a, uint32_t size, bool writable) {
      if (writable && refuse_after == 0) return false;
      if (writable && refuse_after > 0) --refuse_after;
      for (uint32_t i = 0; i < size; ++i) writable ? (void)open.insert(a + i) : (void)open.erase(a + i);
      return true;
    };
  }
};

void TestTables() {
  std::set<uint32_t> seen;
  for (const slot::Table& t : slot::kTables) {
    CHECK(t.row > 0 && t.address % (t.row % 4 == 0 ? 4 : t.row) == 0);
    for (uint32_t i = 0; i < 25 * t.row; ++i) CHECK(seen.insert(t.address + i).second);  // no two tables overlap
    CHECK(slot::ReadOnly(t.address) == (t.address < 0x822F0000));
  }
}

// Bytes that are not the game's: nothing may be written.
void TestRefusesUnknown() {
  Memory m;
  CHECK(!slot::Install(m.Guest(), kNameBlock, m.Protect()).empty());
  CHECK(m.bytes.empty() && m.open.empty());
}

void TestCell() {
  constexpr uint32_t kGrid = 0x1000, kCounts = 0x2000;
  Memory m;
  const auto fill = [&] {
    for (uint32_t c = 0; c < slot::kCells; ++c) {
      for (uint32_t i = 0; i < slot::kCellBytes; ++i) m.bytes[kGrid + c * slot::kCellBytes + i] = uint8_t(c * 7 + i);
      m.bytes[kGrid + c * slot::kCellBytes] = uint8_t(c + 30);
    }
    for (uint32_t c = 0; c < 25; ++c) m.bytes[kCounts + c] = uint8_t(c + 1);
  };
  fill();
  auto before = m.bytes;
  CHECK(!slot::PutCell(m.Guest(), kGrid, slot::kCells, kCounts) && m.bytes == before);  // Kasumi is not in the grid
  m.bytes[kGrid + 4 * slot::kCellBytes] = 5;
  before = m.bytes;
  CHECK(!slot::PutCell(m.Guest(), kGrid, 18, kCounts) && m.bytes == before);  // Story Mode's grid
  CHECK(slot::PutCell(m.Guest(), kGrid, slot::kCells, kCounts));
  const uint32_t cell = kGrid + 23 * slot::kCellBytes;
  CHECK(m.Read(cell) == 23);
  for (uint32_t i = 1; i < slot::kCellState; ++i) CHECK(m.Read(cell + i) == m.Read(kGrid + 4 * slot::kCellBytes + i));
  CHECK(m.Guest().ReadBe32(cell + 36) == 3);
  CHECK(m.Read(kCounts + 23) == m.Read(kCounts + 5));
  for (uint32_t a = kGrid; a < cell; ++a) CHECK(m.Read(a) == before[a]);
  CHECK(m.Read(cell + slot::kCellBytes) == 0 && m.Read(kCounts + 24) == 25 && m.Read(kCounts + 22) == 23);
}

void TestAlias() {
  Memory m;
  const uint32_t one = slot::kFighterCharacter, two = one + slot::kFighterStride;
  const doa4::GuestBytes g = m.Guest();
  for (const auto& [a, b] : {std::pair{23, 5}, {5, 23}, {23, 23}, {7, 16}}) {
    m.bytes[one] = uint8_t(a), m.bytes[two] = uint8_t(b);
    {
      const slot::Alias alias(g);
      CHECK(m.Read(one) == (a == 23 ? 5 : a) && m.Read(two) == (b == 23 ? 5 : b));
    }
    CHECK(m.Read(one) == a && m.Read(two) == b);  // Kasumi stays Kasumi
  }
}

void TestImage() {
  const char* path = std::getenv("DOA4_TEST_IMAGE");
  if (!path || !*path) {
    std::printf("the game's tables: SKIPPED (DOA4_TEST_IMAGE unset)\n");
    return;
  }
  Memory m;
  std::ifstream f(path, std::ios::binary);
  m.image.assign(std::istreambuf_iterator<char>(f), {});
  CHECK(m.image.size() > 0x1000000);
  CHECK(slot::UnusedRowsCrc(m.Guest()) == slot::kUnusedRowsCrc);

  for (const int refuse : {0, 1, 5}) {  // a page that stays read-only: nothing written, all closed again
    m.refuse_after = refuse;
    CHECK(!slot::Install(m.Guest(), kNameBlock, m.Protect()).empty());
    CHECK(m.bytes.empty() && m.open.empty());
  }
  m.refuse_after = -1;
  CHECK(slot::Install(m.Guest(), kNameBlock, m.Protect()).empty());
  CHECK(m.open.empty() && m.bad_writes == 0);

  std::set<uint32_t> expected;
  for (const slot::Table& t : slot::kTables) {
    for (uint32_t i = 0; i < t.row; ++i) {
      CHECK(m.Read(t.address + 23 * t.row + i) == m.Read(t.address + 5 * t.row + i));
      expected.insert(t.address + 23 * t.row + i);
    }
  }
  const uint32_t name = slot::kNames + 4 * 23;
  CHECK(m.Guest().ReadBe32(name) == kNameBlock);
  for (uint32_t i = 0; i < 4; ++i) expected.insert(name + i);
  std::string text;
  for (uint32_t a = kNameBlock; m.Read(a) != 0 || m.Read(a + 1) != 0; a += 2) {
    CHECK(m.Read(a) == 0);
    text += char(m.Read(a + 1));
  }
  CHECK(text == "PHASE 4");
  for (uint32_t i = 0; i < slot::kNameBytes; ++i) expected.insert(kNameBlock + i);
  for (const auto& [a, v] : m.bytes) CHECK(expected.count(a) == 1);  // no other byte, so no other character
  CHECK(m.Read(0x82C59FF8 + 23) == 5);
  CHECK(!slot::Install(m.Guest(), kNameBlock, m.Protect()).empty());  // a second time: no longer the unused rows
}

}  // namespace

int main() {
  TestTables();
  TestRefusesUnknown();
  TestCell();
  TestAlias();
  TestImage();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
