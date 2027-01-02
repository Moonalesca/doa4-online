// Tuned bit-exact Xbox 360 FPU/VMX helpers compiled at -march=x86-64-v2 (SSE4.2 fallback).
// Cold fallbacks are outlined with the same calling convention so hot paths inline cleanly.
#include <array>
#include <bit>
#include <cmath>
#include <simde/x86/sse4.1.h>
#include <simde/x86/fma.h>
#include <rex/types.h>

#define ppc ppc_v2
#include <rex/ppc/fpu.h>
#undef ppc

#if defined(_WIN32) && (defined(__x86_64__) || defined(_M_X64))
#define DOA4_FPU_CC __vectorcall
#else
#define DOA4_FPU_CC
#endif

namespace doa4::fpu_v2 {

namespace {

template <u32 Terms>
[[gnu::noinline, gnu::cold]] simde__m128 DOA4_FPU_CC DotSlow(simde__m128 a, simde__m128 b, bool nj) noexcept {
  return rex::ppc_v2::simd::detail::DotProductVector<Terms>(a, b, nj);
}

template <bool Negate>
[[gnu::noinline, gnu::cold]] simde__m128 DOA4_FPU_CC MaddSlow(simde__m128 a, simde__m128 b, simde__m128 c,
                                                              bool nj) noexcept {
  return rex::ppc_v2::simd::detail::MultiplyAddFull<Negate>(a, b, c, nj);
}

template <u32 Terms>
__attribute__((always_inline)) inline simde__m128 DOA4_FPU_CC DotFastV2(simde__m128 a, simde__m128 b,
                                                                        bool nj) noexcept {
  if (!nj) [[unlikely]] {
    [[clang::musttail]] return DotSlow<Terms>(a, b, nj);
  }
  const auto wa = simde_mm_castps_si128(a);
  const auto wb = simde_mm_castps_si128(b);
  auto ba = simde_mm_srli_epi32(simde_mm_add_epi32(wa, wa), 24);
  auto bb = simde_mm_srli_epi32(simde_mm_add_epi32(wb, wb), 24);
  if constexpr (Terms == 3) {
    const auto used = simde_mm_set_epi32(-1, -1, -1, 0);
    ba = simde_mm_and_si128(ba, used);
    bb = simde_mm_and_si128(bb, used);
  }
  const auto is_inf = simde_mm_cmpeq_epi32(simde_mm_max_epu32(ba, bb), simde_mm_set1_epi32(0xFF));
  if (!simde_mm_testz_si128(is_inf, is_inf)) [[unlikely]] {
    [[clang::musttail]] return DotSlow<Terms>(a, b, nj);
  }
  const u32 res = rex::ppc_v2::simd::detail::DotProductFinite<Terms>(wa, wb, ba, bb);
  return simde_mm_castsi128_ps(simde_mm_set1_epi32(static_cast<i32>(res)));
}

template <bool Negate>
__attribute__((always_inline)) inline simde__m128 DOA4_FPU_CC MaddFastV2(simde__m128 a, simde__m128 b,
                                                                         simde__m128 c, bool nj) noexcept {
  using namespace rex::ppc_v2::simd::detail;
  if (!nj) [[unlikely]] {
    [[clang::musttail]] return MaddSlow<Negate>(a, b, c, nj);
  }
  const auto ba = simde_mm_srli_epi32(simde_mm_add_epi32(simde_mm_castps_si128(a), simde_mm_castps_si128(a)), 24);
  const auto bb = simde_mm_srli_epi32(simde_mm_add_epi32(simde_mm_castps_si128(b), simde_mm_castps_si128(b)), 24);
  const auto bc = simde_mm_srli_epi32(simde_mm_add_epi32(simde_mm_castps_si128(c), simde_mm_castps_si128(c)), 24);
  const auto max_e = simde_mm_max_epu32(simde_mm_max_epu32(ba, bb), bc);
  const auto special = simde_mm_cmpeq_epi32(max_e, simde_mm_set1_epi32(0xFF));
  const auto zero = simde_mm_setzero_si128();
  const auto any_zero = simde_mm_cmpeq_epi32(simde_mm_min_epu32(simde_mm_min_epu32(ba, bb), bc), zero);
  const auto gap = simde_mm_sub_epi32(simde_mm_add_epi32(ba, bb), simde_mm_add_epi32(bc, simde_mm_set1_epi32(127)));
  const auto close = simde_mm_and_si128(simde_mm_cmpgt_epi32(gap, simde_mm_set1_epi32(-5)),
                                        simde_mm_cmpgt_epi32(simde_mm_set1_epi32(28), gap));
  const auto bad = simde_mm_or_si128(special, simde_mm_andnot_si128(simde_mm_or_si128(any_zero, close),
                                                                    simde_mm_cmpeq_epi32(zero, zero)));
  if (!simde_mm_testz_si128(bad, bad)) [[unlikely]] {
    [[clang::musttail]] return MaddSlow<Negate>(a, b, c, nj);
  }
  const auto fa = simde_mm_castsi128_ps(FlushDenormals(simde_mm_castps_si128(a)));
  const auto fb = simde_mm_castsi128_ps(FlushDenormals(simde_mm_castps_si128(b)));
  auto fc = FlushDenormals(simde_mm_castps_si128(c));
  if constexpr (Negate) {
    fc = simde_mm_xor_si128(fc, Set(rex::ppc_v2::kSign32));
  }
  const auto fc_f = simde_mm_castsi128_ps(fc);
  const auto sum_lo = simde_mm_add_pd(simde_mm_mul_pd(simde_mm_cvtps_pd(fa), simde_mm_cvtps_pd(fb)),
                                      simde_mm_cvtps_pd(fc_f));
  const auto sum_hi = simde_mm_add_pd(
      simde_mm_mul_pd(simde_mm_cvtps_pd(simde_mm_movehl_ps(fa, fa)),
                      simde_mm_cvtps_pd(simde_mm_movehl_ps(fb, fb))),
      simde_mm_cvtps_pd(simde_mm_movehl_ps(fc_f, fc_f)));
  auto result = simde_mm_movelh_ps(simde_mm_cvtpd_ps(FlushTiny(sum_lo)), simde_mm_cvtpd_ps(FlushTiny(sum_hi)));
  if constexpr (Negate) {
    result = simde_mm_xor_ps(result, simde_mm_castsi128_ps(Set(rex::ppc_v2::kSign32)));
  }
  return result;
}

}  // namespace

f64 DOA4_FPU_CC ScalarRecip(f64 x) noexcept { return rex::ppc_v2::ReciprocalEstimate(x); }
f64 DOA4_FPU_CC ScalarRsqrt(f64 x) noexcept { return rex::ppc_v2::ReciprocalSqrtEstimate(x); }
simde__m128 DOA4_FPU_CC VecRecip(simde__m128 v, bool nj) noexcept { return rex::ppc_v2::simd::ReciprocalEstimate(v, nj); }
simde__m128 DOA4_FPU_CC VecRsqrt(simde__m128 v, bool nj) noexcept {
  return rex::ppc_v2::simd::ReciprocalSqrtEstimate(v, nj);
}
simde__m128 DOA4_FPU_CC VecLog2(simde__m128 v, bool nj) noexcept { return rex::ppc_v2::simd::Log2Estimate(v, nj); }
simde__m128 DOA4_FPU_CC VecExp2(simde__m128 v, bool nj) noexcept { return rex::ppc_v2::simd::Exp2Estimate(v, nj); }
simde__m128 DOA4_FPU_CC Dot3(simde__m128 a, simde__m128 b, bool nj) noexcept { return DotFastV2<3>(a, b, nj); }
simde__m128 DOA4_FPU_CC Dot4(simde__m128 a, simde__m128 b, bool nj) noexcept { return DotFastV2<4>(a, b, nj); }
simde__m128 DOA4_FPU_CC Madd(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept {
  return MaddFastV2<false>(a, b, c, nj);
}
simde__m128 DOA4_FPU_CC Nmsub(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept {
  return MaddFastV2<true>(a, b, c, nj);
}

}  // namespace doa4::fpu_v2
