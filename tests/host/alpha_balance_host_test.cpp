// Host unit tests for doa4_alpha_balance.h: the value table, who gets the balance, and the write guards.

#include "../../src/doa4_alpha_balance.h"

#include <cstdint>
#include <cstdio>
#include <map>
#include <set>
#include <unordered_map>

namespace {

namespace ab = doa4::alpha_balance;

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

constexpr uint32_t PackOf(uint32_t slot) { return 0x12000000 + slot * 0x40000; }

struct Fake {
  std::unordered_map<uint32_t, uint8_t> mem;
  int writes = 0;

  doa4::GuestBytes Bytes() {
    return {[this](uint32_t a) {
              const auto it = mem.find(a);
              return it == mem.end() ? uint8_t(0) : it->second;
            },
            [this](uint32_t a, uint8_t v) {
              ++writes;
              mem[a] = v;
            }};
  }
  void Be32(uint32_t a, uint32_t v) {
    for (int i = 0; i < 4; ++i) mem[a + i] = uint8_t(v >> (24 - 8 * i));
  }
  // Alpha-152's pack in `slot` as the game has it after loading.
  void LoadAlpha(uint32_t slot) {
    Be32(ab::kPackBuffers + slot * ab::kPackBuffersStride, PackOf(slot));
    for (uint32_t i = 0; i < ab::kHeader.size(); ++i) {
      Be32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * i, PackOf(slot) + ab::kHeader[i]);
    }
    ab::ForEachValue([&](const ab::Value& v) {
      if (v.size == 2) mem[PackOf(slot) + v.offset] = uint8_t(v.doa4 >> 8);
      mem[PackOf(slot) + v.offset + v.size - 1] = uint8_t(v.doa4);
      return true;
    });
    // Command list 25: back + P+K, forward + P+K, plain P+K, the end.
    const uint32_t list = PackOf(slot) + 0x7E00;
    Be32(list, PackOf(slot) + 0x6728);
    Be32(list + 4, PackOf(slot) + 0x671C);
    Be32(list + 8, PackOf(slot) + 0x63B1);
    Be32(list + 12, 0);
  }
  void Fighter(uint32_t side, bool human, uint32_t slot) {
    const uint32_t f = ab::kFighters + side * ab::kFighterStride;
    mem[f + ab::kFighterHumanOffset] = human;
    mem[f + ab::kFighterActiveOffset] = 1;
    mem[f + ab::kFighterSlotOffset] = uint8_t(slot);
  }
};

void TestTable() {
  std::set<uint32_t> bytes;
  int count = 0;
  ab::ForEachValue([&](const ab::Value& v) {
    ++count;
    CHECK(v.size == 1 || v.size == 2);
    CHECK(v.doa4 != v.dimensions);
    CHECK(v.offset >= ab::kHeader[0] && v.offset + v.size <= ab::kHeader[21]);
    if (v.size == 1) CHECK(v.doa4 <= 0xFF && v.dimensions <= 0xFF);
    for (uint32_t i = 0; i < v.size; ++i) CHECK(bytes.insert(v.offset + i).second);  // no byte twice
    return true;
  });
  CHECK(count > 79 + 44);
  // Spot checks against the pack's layout.
  const auto has = [](uint32_t offset, uint16_t doa4, uint16_t dimensions) {
    return !ab::ForEachValue(
        [&](const ab::Value& v) { return !(v.offset == offset && v.doa4 == doa4 && v.dimensions == dimensions); });
  };
  CHECK(has(0x2170 + 195 * 0x40 + 0x2B, 60, 20));         // attack row 195: the largest cut
  CHECK(has(0xDC40 + 150 * 16 + 2, 22, 20));              // hold 150: active frames
  CHECK(has(0x10E0, ab::kHoldRow10, ab::kSpecialMove));   // move 418's type
  CHECK(has(0xF660 + 2, 84, 0));                          // and its timing
  for (const ab::Teleport& t : ab::kTeleports) CHECK(t.move != 777);
}

void TestWanted() {
  for (const uint8_t mode : {3, 4, 5}) {
    CHECK(ab::Wanted(true, true, mode));
    CHECK(!ab::Wanted(true, false, mode));  // the boss
  }
  for (const uint8_t mode : {0, 1, 2, 6, 8, 9, 10}) CHECK(ab::Wanted(true, false, mode));
  for (int mode = 0; mode < 16; ++mode) {
    CHECK(!ab::Wanted(false, true, uint8_t(mode)));
    CHECK(!ab::Wanted(false, false, uint8_t(mode)));
  }
}

void TestPlayerAndBoss() {
  Fake f;
  f.LoadAlpha(0);
  f.LoadAlpha(1);
  f.Fighter(0, true, 0);
  f.Fighter(1, false, 1);
  f.mem[ab::kGameModeAddr] = 5;
  const doa4::GuestBytes g = f.Bytes();
  const auto before = f.mem;
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kToDimensions);
  CHECK(ab::StepSide(g, 1, true) == ab::Result::kNothing);
  CHECK(ab::Classify(g, 0) == ab::Pack::kDimensions);
  CHECK(ab::Classify(g, 1) == ab::Pack::kDoa4);
  // A second step writes nothing.
  f.writes = 0;
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kNothing);
  CHECK(f.writes == 0);
  // Reloaded by the game: seen as DOA4's again and changed again.
  f.LoadAlpha(0);
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kToDimensions);
  // Box off: every byte is DOA4's again.
  CHECK(ab::StepSide(g, 0, false) == ab::Result::kToDoa4);
  for (const auto& [address, value] : before) CHECK(g.Read(address) == value);
}

// Back + P+K and forward + P+K leave command list 25; plain P+K stays, and the box brings both back.
void TestCommands() {
  Fake f;
  f.LoadAlpha(2);
  f.Fighter(0, true, 2);
  const doa4::GuestBytes g = f.Bytes();
  const uint32_t pack = PackOf(2), list = pack + 0x7E00;
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kToDimensions);
  CHECK(g.ReadBe32(list) == pack + 0x63B1);
  CHECK(g.ReadBe32(list + 4) == 0);
  CHECK(g.ReadBe32(list + 8) == pack + 0x63B1);
  CHECK(g.ReadBe32(list + 12) == 0);
  CHECK(ab::StepSide(g, 0, false) == ab::Result::kToDoa4);
  CHECK(g.ReadBe32(list) == pack + 0x6728);
  CHECK(g.ReadBe32(list + 4) == pack + 0x671C);
  // No byte belongs to both tables.
  ab::ForEachValue([&](const ab::Value& v) {
    for (const ab::Command& c : ab::kCommands) CHECK(v.offset + v.size <= c.offset || v.offset >= c.offset + 4);
    return true;
  });
  // A list that is neither game's: nothing is written.
  f.Be32(list + 4, pack + 0x6750);
  f.writes = 0;
  CHECK(ab::StepSide(g, 0, true) == ab::Result::kUnknownPack);
  CHECK(f.writes == 0);
}

void TestCpuInVersus() {
  Fake f;
  f.LoadAlpha(3);
  f.Fighter(1, false, 3);
  f.mem[ab::kGameModeAddr] = 9;
  const doa4::GuestBytes g = f.Bytes();
  CHECK(ab::StepSide(g, 1, true) == ab::Result::kToDimensions);
  // The same bytes met in a boss mode go back.
  f.mem[ab::kGameModeAddr] = 3;
  CHECK(ab::StepSide(g, 1, true) == ab::Result::kToDoa4);
}

void TestGuards() {
  {  // another fighter's pack: one header field differs
    Fake f;
    f.LoadAlpha(0);
    f.Fighter(0, true, 0);
    f.Be32(ab::kPackPointers + 4 * 2, PackOf(0) + 0x18D0);
    f.writes = 0;
    CHECK(ab::StepSide(f.Bytes(), 0, true) == ab::Result::kNothing);
    CHECK(f.writes == 0);
  }
  {  // one value that is neither game's
    Fake f;
    f.LoadAlpha(0);
    f.Fighter(0, true, 0);
    f.mem[PackOf(0) + ab::kValues[5].offset] = 0x77;
    f.writes = 0;
    CHECK(ab::StepSide(f.Bytes(), 0, true) == ab::Result::kUnknownPack);
    CHECK(f.writes == 0);
  }
  {  // no fighter, no pack, a slot past the last
    Fake f;
    CHECK(ab::StepSide(f.Bytes(), 0, true) == ab::Result::kNothing);
    f.Fighter(0, true, 0);
    CHECK(ab::StepSide(f.Bytes(), 0, true) == ab::Result::kNothing);
    f.Fighter(0, true, 0xFF);
    CHECK(ab::StepSide(f.Bytes(), 0, true) == ab::Result::kNothing);
    CHECK(f.writes == 0);
  }
}

}  // namespace

int main() {
  TestTable();
  TestWanted();
  TestPlayerAndBoss();
  TestCommands();
  TestCpuInVersus();
  TestGuards();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
