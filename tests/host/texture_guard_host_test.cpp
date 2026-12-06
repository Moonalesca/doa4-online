// Host test for src/doa4_texture_guard.h (D3DDevice_SetTexture corrupt/stale descriptor guard).

#include <cstdio>
#include <cstdint>
#include <cstdlib>

#include "../../src/doa4_texture_guard.h"

namespace tg = doa4::texture_guard;

namespace {
int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    std::printf("FAIL %s:%d: %s\n", __FILE__, line, expr);
    std::fflush(stdout);
    ++g_failures;
  }
}

#define CHECK(x) Check((x), #x, __LINE__)
}  // namespace

int main() {
  // Address plausibility (.tpr descriptors can be 2-byte aligned, e.g. efc0 at 0xECCDF5F6).
  CHECK(!tg::AddressPlausible(0x00000000u));
  CHECK(!tg::AddressPlausible(0x0000FFFFu));
  CHECK(!tg::AddressPlausible(0xFFFFFFE0u));  // wraps 32-bit
  CHECK(tg::AddressPlausible(0x83001000u));
  CHECK(tg::AddressPlausible(0xECCDF5F6u));
  CHECK(tg::AddressPlausible(0xECCDF61Eu));

  // Valid 2D tiled DXT1 texture (Common type=3, fetch type=2, dim=1 k2DOrStacked).
  const uint32_t kValidCommon = (3u << 16u) | 0x00000001u;
  const uint32_t kValid2DD0 = (1u << 31u) | 2u;       // tiled=1, type=kTexture(2)
  const uint32_t kValid2DD1 = 0xECCE2052u;            // base=0xECCE2, endian=1, format=DXT1(0x12)
  const uint32_t kValid2DD2 = (127u << 13u) | 127u;   // 128x128
  const uint32_t kValid2DD5 = (1u << 9u);             // dim=k2DOrStacked(1)
  CHECK(tg::ValidateDescriptor(kValidCommon, kValid2DD0, kValid2DD1, kValid2DD2, kValid2DD5) == tg::Verdict::kOk);

  // Valid 1D texture (dim=0, width<=8192, not tiled/stacked/packed_mips).
  CHECK(tg::ValidateDescriptor(kValidCommon, 2u, 0x01000006u, 255u, 0u) == tg::Verdict::kOk);

  // Valid 3D texture (dim=2, stacked=0).
  CHECK(tg::ValidateDescriptor(kValidCommon, kValid2DD0, kValid2DD1 & ~(1u << 10u), 0u, 2u << 9u) == tg::Verdict::kOk);

  // Valid Cube texture (dim=3, stacked=0, stack_depth=5).
  const uint32_t kValidCubeD2 = (5u << 26u) | (127u << 13u) | 127u;
  CHECK(tg::ValidateDescriptor(kValidCommon, kValid2DD0, kValid2DD1 & ~(1u << 10u), kValidCubeD2, 3u << 9u) ==
        tg::Verdict::kOk);

  // Corrupt Common type (e.g. DXT1 pixel data or non-texture D3DResource).
  CHECK(tg::ValidateDescriptor(0x9B404B2Bu, kValid2DD0, kValid2DD1, kValid2DD2, kValid2DD5) ==
        tg::Verdict::kBadCommonType);

  // Corrupt fetch constant type from dead_or_alive_4_048.log (type=3 kVertex and type=0 kInvalidTexture).
  CHECK(tg::ValidateDescriptor(kValidCommon, 0x9B404B2Bu, 0x0B0AA7AFu, 0xA3AC934Bu, 0x0FD57A00u) ==
        tg::Verdict::kBadFetchType);
  CHECK(tg::ValidateDescriptor(kValidCommon, 0xA3804B6Cu, 0x02A8A2A8u, 0xA38C9B6Bu, 0x1E5E7E00u) ==
        tg::Verdict::kBadFetchType);

  // Corrupt 1D (too wide / tiled / stacked / packed_mips).
  CHECK(tg::ValidateDescriptor(kValidCommon, 2u, 0x01000006u, 8192u, 0u) == tg::Verdict::kBad1D);
  CHECK(tg::ValidateDescriptor(kValidCommon, (1u << 31u) | 2u, 0x01000006u, 63u, 0u) == tg::Verdict::kBad1D);
  CHECK(tg::ValidateDescriptor(kValidCommon, 2u, 0x01000406u, 63u, 0u) == tg::Verdict::kBad1D);
  CHECK(tg::ValidateDescriptor(kValidCommon, 2u, 0x01000006u, 63u, 1u << 11u) == tg::Verdict::kBad1D);

  // Corrupt 3D (stacked=1).
  CHECK(tg::ValidateDescriptor(kValidCommon, kValid2DD0, kValid2DD1 | (1u << 10u), 0u, 2u << 9u) == tg::Verdict::kBad3D);

  // Corrupt Cube (stack_depth!=5 or stacked=1).
  CHECK(tg::ValidateDescriptor(kValidCommon, kValid2DD0, kValid2DD1 & ~(1u << 10u), (3u << 26u) | 127u, 3u << 9u) ==
        tg::Verdict::kBadCube);
  CHECK(tg::ValidateDescriptor(kValidCommon, kValid2DD0, kValid2DD1 | (1u << 10u), kValidCubeD2, 3u << 9u) ==
        tg::Verdict::kBadCube);

  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
