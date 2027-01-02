// Host unit tests for doa4_alpha_balance.h: mode rules (Story/Time Attack boss vanilla) and Alpha pack identification.

#include "../../src/doa4_alpha_balance.h"

#include <cstdint>
#include <cstdio>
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

  doa4::GuestBytes Bytes() {
    return {[this](uint32_t a) {
              const auto it = mem.find(a);
              return it == mem.end() ? uint8_t(0) : it->second;
            },
            [this](uint32_t a, uint8_t v) { mem[a] = v; }};
  }
  void Be32(uint32_t a, uint32_t v) {
    for (int i = 0; i < 4; ++i) mem[a + i] = uint8_t(v >> (24 - 8 * i));
  }
  void LoadAlpha(uint32_t slot) {
    const uint32_t pack = PackOf(slot);
    Be32(ab::kPackBuffers + slot * ab::kPackBuffersStride, pack);
    for (uint32_t i = 0; i < ab::kHeader.size(); ++i) {
      Be32(pack + 4 * i, pack + ab::kHeader[i]);
      Be32(ab::kPackPointers + slot * ab::kPackPointersStride + 4 * i, pack + ab::kHeader[i]);
    }
  }
};

void TestWanted() {
  // Story Mode (3) and Time Attack (4): CPU Alpha-152 retains her vanilla boss moveset; human player gets Dimensions.
  for (const uint8_t mode : {3, 4}) {
    CHECK(ab::Wanted(true, true, mode));
    CHECK(!ab::Wanted(true, false, mode));
  }
  // All other offline modes (Versus, Survival, Sparring, Command Training, etc.): both human and CPU get Dimensions.
  for (const uint8_t mode : {0, 1, 2, 5, 6, 8, 9, 10}) {
    CHECK(ab::Wanted(true, true, mode));
    CHECK(ab::Wanted(true, false, mode));
  }
  // Toggle off (or netplay/vanilla): nobody gets Dimensions.
  for (int mode = 0; mode < 16; ++mode) {
    CHECK(!ab::Wanted(false, true, uint8_t(mode)));
    CHECK(!ab::Wanted(false, false, uint8_t(mode)));
  }
}

void TestIsAlphaPack() {
  Fake f;
  const doa4::GuestBytes g = f.Bytes();
  CHECK(!ab::IsAlphaPack(g, 0));
  CHECK(!ab::IsAlphaPack(g, ab::kSlots));

  f.LoadAlpha(0);
  CHECK(ab::IsAlphaPack(g, 0));
  CHECK(!ab::IsAlphaPack(g, 1));

  // Even when kPackPointers[0] is switched to another pack, vanilla pack buffer still identifies Alpha-152.
  f.Be32(ab::kPackPointers, 0x20000088);
  CHECK(ab::IsAlphaPack(g, 0));

  // Another fighter's pack: one header field in the loaded buffer differs.
  f.Be32(PackOf(0) + 4 * 2, PackOf(0) + 0x18D0);
  CHECK(!ab::IsAlphaPack(g, 0));
}

}  // namespace

int main() {
  TestWanted();
  TestIsAlphaPack();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
