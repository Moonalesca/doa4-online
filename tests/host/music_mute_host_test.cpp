// Host test for src/doa4_music_mute.h (BGM category-1 volume mute guard at *(u32*)0x831A7AD8 + 4).
#include "../../src/doa4_music_mute.h"

#include <bit>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <vector>

namespace mm = doa4::music_mute;

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(expr)                                                               \
  do {                                                                            \
    ++g_checks;                                                                   \
    if (!(expr)) {                                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr);                 \
      ++g_failures;                                                               \
    }                                                                             \
  } while (0)

void WriteBe32(uint8_t* base, uint32_t addr, uint32_t val) {
  base[addr + 0] = static_cast<uint8_t>(val >> 24);
  base[addr + 1] = static_cast<uint8_t>(val >> 16);
  base[addr + 2] = static_cast<uint8_t>(val >> 8);
  base[addr + 3] = static_cast<uint8_t>(val);
}

uint32_t ReadBe32(const uint8_t* base, uint32_t addr) {
  return (uint32_t(base[addr + 0]) << 24) | (uint32_t(base[addr + 1]) << 16) |
         (uint32_t(base[addr + 2]) << 8) | uint32_t(base[addr + 3]);
}

void WriteBeFloat(uint8_t* base, uint32_t addr, float f) {
  WriteBe32(base, addr, std::bit_cast<uint32_t>(f));
}

float ReadBeFloat(const uint8_t* base, uint32_t addr) {
  return std::bit_cast<float>(ReadBe32(base, addr));
}

constexpr uint32_t kTestPtrAddr = 0x1000u;
constexpr uint32_t kTestTableAddr = 0x10000u;

void TestNullAndInvalidPtr() {
  CHECK(!mm::BgmVolumeAddr(nullptr).has_value());
  {
    mm::ScopedBgmMute m(nullptr, true, kTestPtrAddr);
    CHECK(!m.active());
  }

  std::vector<uint8_t> mem(0x20000u, 0);
  // 0 pointer
  WriteBe32(mem.data(), kTestPtrAddr, 0u);
  CHECK(!mm::BgmVolumeAddr(mem.data(), kTestPtrAddr).has_value());
  {
    mm::ScopedBgmMute m(mem.data(), true, kTestPtrAddr);
    CHECK(!m.active());
  }

  // Below kGuestAddrMin
  WriteBe32(mem.data(), kTestPtrAddr, mm::kGuestAddrMin - 4u);
  CHECK(!mm::BgmVolumeAddr(mem.data(), kTestPtrAddr).has_value());

  // At/above kGuestAddrMax - 12 (table holds 3 floats = 12 bytes)
  WriteBe32(mem.data(), kTestPtrAddr, mm::kGuestAddrMax - 8u);
  CHECK(!mm::BgmVolumeAddr(mem.data(), kTestPtrAddr).has_value());
  WriteBe32(mem.data(), kTestPtrAddr, mm::kGuestAddrMax);
  CHECK(!mm::BgmVolumeAddr(mem.data(), kTestPtrAddr).has_value());

  // Unaligned pointer
  WriteBe32(mem.data(), kTestPtrAddr, kTestTableAddr + 2u);
  CHECK(!mm::BgmVolumeAddr(mem.data(), kTestPtrAddr).has_value());

  // Valid minimum and maximum boundary addresses (BGM is slot [1] = table + 4)
  WriteBe32(mem.data(), kTestPtrAddr, mm::kGuestAddrMin);
  CHECK(mm::BgmVolumeAddr(mem.data(), kTestPtrAddr) == mm::kGuestAddrMin + mm::kBgmCategoryOffset);
  WriteBe32(mem.data(), kTestPtrAddr, mm::kGuestAddrMax - 12u);
  CHECK(mm::BgmVolumeAddr(mem.data(), kTestPtrAddr) == mm::kGuestAddrMax - 12u + mm::kBgmCategoryOffset);
}

void TestMutedZeroesOnlyBgmAndRestores() {
  std::vector<uint8_t> mem(0x20000u, 0);
  WriteBe32(mem.data(), kTestPtrAddr, kTestTableAddr);
  WriteBeFloat(mem.data(), kTestTableAddr + 0u, 0.8f);  // [0] SE (SFX)
  WriteBeFloat(mem.data(), kTestTableAddr + 4u, 0.7f);  // [1] BGM
  WriteBeFloat(mem.data(), kTestTableAddr + 8u, 0.6f);  // [2] Voice

  {
    mm::ScopedBgmMute m(mem.data(), true, kTestPtrAddr);
    CHECK(m.active());
    CHECK(ReadBeFloat(mem.data(), kTestTableAddr + 0u) == 0.8f);
    CHECK(ReadBe32(mem.data(), kTestTableAddr + 4u) == 0u);
    CHECK(ReadBeFloat(mem.data(), kTestTableAddr + 8u) == 0.6f);
  }

  CHECK(ReadBeFloat(mem.data(), kTestTableAddr + 0u) == 0.8f);
  CHECK(ReadBeFloat(mem.data(), kTestTableAddr + 4u) == 0.7f);
  CHECK(ReadBeFloat(mem.data(), kTestTableAddr + 8u) == 0.6f);
}

void TestUnmutedLeavesBgmUntouched() {
  std::vector<uint8_t> mem(0x20000u, 0);
  WriteBe32(mem.data(), kTestPtrAddr, kTestTableAddr);
  WriteBeFloat(mem.data(), kTestTableAddr + 4u, 0.8f);

  {
    mm::ScopedBgmMute m(mem.data(), false, kTestPtrAddr);
    CHECK(!m.active());
    CHECK(ReadBeFloat(mem.data(), kTestTableAddr + 4u) == 0.8f);
  }
  CHECK(ReadBeFloat(mem.data(), kTestTableAddr + 4u) == 0.8f);
}

// The sounds of the DOA2U stages follow the game's effects volume: slot [0] over 100 steps of the constant, 0 to 1.
void TestEffectsVolume() {
  constexpr uint32_t kTestStepAddr = 0x2000u;
  std::vector<uint8_t> mem(0x20000u, 0);
  const auto volume = [&] { return mm::EffectsVolume(mem.data(), kTestPtrAddr, kTestStepAddr); };
  const auto with = [&](float raw, float step) {
    WriteBeFloat(mem.data(), kTestTableAddr + 0u, raw);
    WriteBeFloat(mem.data(), kTestStepAddr, step);
    return volume();
  };
  CHECK(!mm::EffectsVolume(nullptr).has_value());
  CHECK(!volume().has_value());  // no volume table yet
  WriteBe32(mem.data(), kTestPtrAddr, kTestTableAddr);
  WriteBeFloat(mem.data(), kTestTableAddr + 4u, 0.125f);  // the music's volume says nothing here
  WriteBeFloat(mem.data(), kTestTableAddr + 8u, 0.25f);
  CHECK(with(1.5f, 0.03125f) == 0.48f);
  CHECK(with(0.0f, 0.03125f) == 0.0f);
  CHECK(with(3.125f, 0.03125f) == 1.0f);
  CHECK(with(5.0f, 0.03125f) == 1.0f);
  CHECK(with(-1.0f, 0.03125f) == 0.0f);
  const float nan = std::numeric_limits<float>::quiet_NaN(), inf = std::numeric_limits<float>::infinity();
  CHECK(with(nan, 0.03125f) == 1.0f && with(inf, 0.03125f) == 1.0f && with(-inf, 0.03125f) == 1.0f);
  // without a sensible constant the slot counts as it stands
  for (float step : {0.0f, 0.00001f, -0.03125f, nan, inf}) CHECK(with(0.75f, step) == 0.75f);
  CHECK(with(0.0015f, 0.00002f) == 0.0015f / (100.0f * 0.00002f));
  CHECK(ReadBeFloat(mem.data(), kTestTableAddr + 4u) == 0.125f);
}

void TestAlreadyZeroStaysZero() {
  std::vector<uint8_t> mem(0x20000u, 0);
  WriteBe32(mem.data(), kTestPtrAddr, kTestTableAddr);
  WriteBeFloat(mem.data(), kTestTableAddr + 4u, 0.0f);

  {
    mm::ScopedBgmMute m(mem.data(), true, kTestPtrAddr);
    CHECK(ReadBe32(mem.data(), kTestTableAddr + 4u) == 0u);
  }
  CHECK(ReadBe32(mem.data(), kTestTableAddr + 4u) == 0u);
}

void TestConcurrentWriteNotClobbered() {
  std::vector<uint8_t> mem(0x20000u, 0);
  WriteBe32(mem.data(), kTestPtrAddr, kTestTableAddr);
  WriteBeFloat(mem.data(), kTestTableAddr + 4u, 0.8f);

  {
    mm::ScopedBgmMute m(mem.data(), true, kTestPtrAddr);
    CHECK(m.active());
    CHECK(ReadBe32(mem.data(), kTestTableAddr + 4u) == 0u);
    // Simulate concurrent game-thread write while sound tick is muted.
    WriteBeFloat(mem.data(), kTestTableAddr + 4u, 0.5f);
  }
  // Destructor CAS must not clobber the newer 0.5f back to 0.8f.
  CHECK(ReadBeFloat(mem.data(), kTestTableAddr + 4u) == 0.5f);
}

}  // namespace

int main() {
  TestNullAndInvalidPtr();
  TestMutedZeroesOnlyBgmAndRestores();
  TestUnmutedLeavesBgmUntouched();
  TestAlreadyZeroStaysZero();
  TestEffectsVolume();
  TestConcurrentWriteNotClobbered();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
