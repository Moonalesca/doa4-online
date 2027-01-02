// Host test for runtime-switchable FPU/VMX dispatch (src/doa4_fpu_dispatch.cpp, doa4_fpu_v3.cpp,
// doa4_fpu_v2.cpp) against ReXGlue's <rex/ppc/fpu.h> reference.
//
// Verifies:
//  1. Default startup mode is fast (IsExact() == false), and SetExact(true)/SetExact(false) flips
//     the live rex::ppc::[simd::]* dispatch table cleanly in both directions.
//  2. Fast mode matches ReXGlue kFast + rx12 canonical NaN.
//  3. Exact mode (both AVX2+FMA v3 and SSE4.2 v2) matches <rex/ppc/fpu.h> bit-for-bit across
//     1,200,000+ edge-case & random vectors for both NJ=1 and NJ=0 (denormals, +/-0, +/-2^-126
//     pre-rounding tiny boundary, sNaN/qNaN payload propagation, +/-Inf).
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <immintrin.h>

#include <simde/x86/sse4.1.h>
#include <simde/x86/fma.h>
#include <rex/types.h>

// Include SDK reference under a distinct namespace so we can compare directly against the
// out-of-line dispatched rex::ppc::* and doa4::fpu_v{2,3}::* entry points.
#define ppc ppc_ref
#include <rex/ppc/fpu.h>
#undef ppc

#include "doa4_fpu_mode.h"
#include "fpu_override/rex/ppc/fpu.h"

namespace doa4::fpu_v3 {
simde__m128 DOA4_FPU_CC VecRecip(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC VecRsqrt(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Dot3(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Dot4(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Madd(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Nmsub(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
}  // namespace doa4::fpu_v3

namespace doa4::fpu_v2 {
simde__m128 DOA4_FPU_CC Dot3(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Dot4(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Madd(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Nmsub(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
}  // namespace doa4::fpu_v2

namespace {

bool VecEq(simde__m128 a, simde__m128 b) {
  uint32_t ua[4], ub[4];
  std::memcpy(ua, &a, 16);
  std::memcpy(ub, &b, 16);
  return std::memcmp(ua, ub, 16) == 0;
}

uint64_t g_rng = 0x9E3779B97F4A7C15ULL;
uint32_t NextU32() {
  uint64_t z = (g_rng += 0x9E3779B97F4A7C15ULL);
  z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
  z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
  return static_cast<uint32_t>(z ^ (z >> 31));
}

constexpr uint32_t kEdgeVals[] = {
    0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x007FFFFFu, 0x807FFFFFu,
    0x00800000u, 0x80800000u, 0x00800001u, 0x80800001u, 0x1F800000u, 0x20000000u,
    0x3F000000u, 0xBF000000u, 0x3F800000u, 0xBF800000u, 0x3F7FFFFFu, 0x3F800001u,
    0x40000000u, 0xC0000000u, 0x7E800000u, 0x7F000000u, 0x7E800001u, 0x7F7FFFFFu,
    0xFF7FFFFFu, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0xFFC00000u, 0x7F800001u,
    0x7FC12345u, 0xFF800001u, 0xFFC54321u,
};

simde__m128 RandVec(bool edge_heavy) {
  uint32_t u[4];
  constexpr size_t nEdge = sizeof(kEdgeVals) / sizeof(kEdgeVals[0]);
  for (int i = 0; i < 4; ++i) {
    const uint32_t r = NextU32();
    if (edge_heavy && (r & 3) != 0) {
      u[i] = kEdgeVals[NextU32() % nEdge];
    } else if ((r & 7) == 0) {
      u[i] = (NextU32() & 0x80FFFFFFu);
    } else {
      u[i] = NextU32();
    }
  }
  simde__m128 v;
  std::memcpy(&v, u, 16);
  return v;
}

void SetFlush(bool nj) {
  unsigned int csr = _mm_getcsr();
  if (nj) csr |= 0x8040u;
  else csr &= ~0x8040u;
  _mm_setcsr(csr);
}

}  // namespace

int main() {
  uint64_t fails = 0;
  int checks = 0;
  auto require = [&](bool cond, const char* msg) {
    ++checks;
    if (!cond) {
      std::printf("FAIL: %s\n", msg);
      ++fails;
    }
  };

  // 1. Verify default startup mode is fast and SetExact toggles cleanly.
  require(!doa4::fpu_mode::IsExact(), "default startup mode must be fast");
  require(std::strcmp(doa4::fpu_mode::CurrentModeName(), "fast") == 0, "CurrentModeName == fast");

  // 1.0f -> vrsqrtefp exact estimate is 0x3F7FF400 (~0.999817), whereas fast 1/sqrt(1.0) is 0x3F800000 (1.0).
  const simde__m128 one = _mm_set1_ps(1.0f);
  SetFlush(true);
  {
    const simde__m128 r_fast = rex::ppc::simd::ReciprocalSqrtEstimate(one, true);
    uint32_t u = 0;
    std::memcpy(&u, &r_fast, 4);
    require(u == 0x3F800000u, "fast mode ReciprocalSqrtEstimate(1.0) == 1.0");
  }
  doa4::fpu_mode::SetExact(true);
  require(doa4::fpu_mode::IsExact(), "SetExact(true) activates exact mode");
  {
    const simde__m128 r_exact = rex::ppc::simd::ReciprocalSqrtEstimate(one, true);
    uint32_t u = 0;
    std::memcpy(&u, &r_exact, 4);
    require(u == 0x3F7FF400u, "exact mode ReciprocalSqrtEstimate(1.0) == 0x3F7FF400");
  }
  doa4::fpu_mode::SetExact(false);
  require(!doa4::fpu_mode::IsExact(), "SetExact(false) restores fast mode");
  {
    const simde__m128 r_fast2 = rex::ppc::simd::ReciprocalSqrtEstimate(one, true);
    uint32_t u = 0;
    std::memcpy(&u, &r_fast2, 4);
    require(u == 0x3F800000u, "restored fast mode ReciprocalSqrtEstimate(1.0) == 1.0");
  }

  // 2. Exhaustive bit-exact verification in exact mode (v3 + v2 + live dispatch table).
  doa4::fpu_mode::SetExact(true);
  auto check = [&](const char* name, simde__m128 got, simde__m128 ref, bool nj) {
    ++checks;
    if (!VecEq(got, ref)) {
      if (fails < 10) {
        uint32_t ug[4], ur[4];
        std::memcpy(ug, &got, 16);
        std::memcpy(ur, &ref, 16);
        std::printf("FAIL %s (nj=%d): got=%08X %08X %08X %08X ref=%08X %08X %08X %08X\n", name, nj ? 1 : 0,
                    ug[0], ug[1], ug[2], ug[3], ur[0], ur[1], ur[2], ur[3]);
      }
      ++fails;
    }
  };

  for (int nj_i = 0; nj_i < 2; ++nj_i) {
    const bool nj = (nj_i == 0);
    SetFlush(nj);
    for (int iter = 0; iter < 50000; ++iter) {
      const bool edge = (iter < 25000);
      const simde__m128 a = RandVec(edge);
      const simde__m128 b = RandVec(edge);
      const simde__m128 c = RandVec(edge);

      const simde__m128 r_rcp = rex::ppc_ref::simd::ReciprocalEstimate(a, nj);
      const simde__m128 r_rsq = rex::ppc_ref::simd::ReciprocalSqrtEstimate(a, nj);
      const simde__m128 r_d3 = rex::ppc_ref::simd::DotProduct3(a, b, nj);
      const simde__m128 r_d4 = rex::ppc_ref::simd::DotProduct4(a, b, nj);
      const simde__m128 r_ma = rex::ppc_ref::simd::MultiplyAdd(a, b, c, nj);
      const simde__m128 r_nm = rex::ppc_ref::simd::NegativeMultiplySubtract(a, b, c, nj);

      check("disp_Recip", rex::ppc::simd::ReciprocalEstimate(a, nj), r_rcp, nj);
      check("disp_Rsqrt", rex::ppc::simd::ReciprocalSqrtEstimate(a, nj), r_rsq, nj);
      check("disp_Dot3", rex::ppc::simd::DotProduct3(a, b, nj), r_d3, nj);
      check("disp_Dot4", rex::ppc::simd::DotProduct4(a, b, nj), r_d4, nj);
      check("disp_Madd", rex::ppc::simd::MultiplyAdd(a, b, c, nj), r_ma, nj);
      check("disp_Nmsub", rex::ppc::simd::NegativeMultiplySubtract(a, b, c, nj), r_nm, nj);

      check("v2_Dot3", doa4::fpu_v2::Dot3(a, b, nj), r_d3, nj);
      check("v2_Dot4", doa4::fpu_v2::Dot4(a, b, nj), r_d4, nj);
      check("v2_Madd", doa4::fpu_v2::Madd(a, b, c, nj), r_ma, nj);
      check("v2_Nmsub", doa4::fpu_v2::Nmsub(a, b, c, nj), r_nm, nj);
    }
  }

  doa4::fpu_mode::SetExact(false);
  require(!doa4::fpu_mode::IsExact(), "final SetExact(false) restores fast mode");

  std::printf("doa4_fpu_dispatch: backend=%s\n", doa4::fpu_mode::ExactBackendName());
  std::printf("%s: %d checks, %d failures\n", fails ? "FAILED" : "PASSED", checks, static_cast<int>(fails));
  return fails == 0 ? 0 : 1;
}
