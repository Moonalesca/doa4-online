// Host test for the SDK's Xenos force-1x-MSAA register policy (sdk src/gpu/xenos/msaa_policy.h, used by
// src/gpu/xenos/command_processor.cpp). Built and run by run_xenos_msaa_policy_test.bat.
//
// Contract (issue #65 / #21):
// - Is2xMsaa(rb_surface_info): true iff bits 16..17 equal 1 (k2X); ignores all other 30 bits.
// - SurfaceInfo1x(rb_surface_info): converts 2x -> 1x preserving all other 30 bits; leaves 1x, 4x, and 3 untouched.
// - CopyControlFor(orig_rb_surface_info, rb_copy_control): clears copy_sample_select (bits 4..6) to 0 (k0)
//   preserving all other 29 bits iff orig_rb_surface_info is 2x; leaves rb_copy_control untouched for 1x, 4x, and 3.

#include <gpu/xenos/msaa_policy.h>

#include <cstdint>
#include <cstdio>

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

using rex::gpu::msaa_policy::CopyControlFor;
using rex::gpu::msaa_policy::Is2xMsaa;
using rex::gpu::msaa_policy::kMsaaMask;
using rex::gpu::msaa_policy::kMsaaShift;
using rex::gpu::msaa_policy::kSampleSelectMask;
using rex::gpu::msaa_policy::kSampleSelectShift;
using rex::gpu::msaa_policy::SurfaceInfo1x;

static void TestBitMasks() {
  CHECK((kMsaaMask >> kMsaaShift) == 3u);
  CHECK(kMsaaMask == (3u << 16));
  CHECK((kSampleSelectMask >> kSampleSelectShift) == 7u);
  CHECK(kSampleSelectMask == (7u << 4));
}

static void TestIs2xMsaa() {
  const uint32_t kOtherBits = 0xFFFCFFFFu;
  CHECK(!Is2xMsaa(0u << kMsaaShift));
  CHECK(Is2xMsaa(1u << kMsaaShift));
  CHECK(!Is2xMsaa(2u << kMsaaShift));
  CHECK(!Is2xMsaa(3u << kMsaaShift));
  CHECK(!Is2xMsaa(kOtherBits | (0u << kMsaaShift)));
  CHECK(Is2xMsaa(kOtherBits | (1u << kMsaaShift)));
  CHECK(!Is2xMsaa(kOtherBits | (2u << kMsaaShift)));
  CHECK(!Is2xMsaa(kOtherBits | (3u << kMsaaShift)));
}

static void TestSurfaceInfo1x() {
  const uint32_t kOtherBits = 0xFFFCFFFFu;
  // 2x -> 1x, preserving all other 30 bits.
  CHECK(SurfaceInfo1x(1u << kMsaaShift) == 0u);
  CHECK(SurfaceInfo1x(kOtherBits | (1u << kMsaaShift)) == kOtherBits);
  CHECK(SurfaceInfo1x(0x12350500u) == 0x12340500u);
  // 1x, 4x, and reserved 3 come back untouched.
  CHECK(SurfaceInfo1x(0u) == 0u);
  CHECK(SurfaceInfo1x(kOtherBits) == kOtherBits);
  CHECK(SurfaceInfo1x(kOtherBits | (2u << kMsaaShift)) == (kOtherBits | (2u << kMsaaShift)));
  CHECK(SurfaceInfo1x(kOtherBits | (3u << kMsaaShift)) == (kOtherBits | (3u << kMsaaShift)));
  // Idempotent on rewritten 1x value.
  CHECK(SurfaceInfo1x(SurfaceInfo1x(kOtherBits | (1u << kMsaaShift))) == kOtherBits);
}

static void TestCopyControlFor() {
  const uint32_t kSurf1x = 0x12340500u | (0u << kMsaaShift);
  const uint32_t kSurf2x = 0x12340500u | (1u << kMsaaShift);
  const uint32_t kSurf4x = 0x12340500u | (2u << kMsaaShift);
  const uint32_t kSurf3  = 0x12340500u | (3u << kMsaaShift);
  const uint32_t kCopyOther = ~kSampleSelectMask;

  // Downgraded 2x surface: every sample select 0..7 becomes 0 (k0), preserving all other 29 bits.
  for (uint32_t sel = 0; sel < 8; ++sel) {
    const uint32_t copy = kCopyOther | (sel << kSampleSelectShift);
    CHECK(CopyControlFor(kSurf2x, copy) == kCopyOther);
    CHECK(CopyControlFor(kSurf2x, sel << kSampleSelectShift) == 0u);
  }
  // Native 1x, 4x, and reserved 3 surfaces: copy control comes back completely untouched even when select != 0.
  for (uint32_t sel = 0; sel < 8; ++sel) {
    const uint32_t copy = kCopyOther | (sel << kSampleSelectShift);
    CHECK(CopyControlFor(kSurf1x, copy) == copy);
    CHECK(CopyControlFor(kSurf4x, copy) == copy);
    CHECK(CopyControlFor(kSurf3, copy) == copy);
  }
}

int main() {
  TestBitMasks();
  TestIs2xMsaa();
  TestSurfaceInfo1x();
  TestCopyControlFor();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
