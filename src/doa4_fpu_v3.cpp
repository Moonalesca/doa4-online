// Tuned bit-exact Xbox 360 FPU/VMX helpers compiled at -march=x86-64-v3 (AVX2 + FMA + LZCNT).
// Hot paths are leaf, xmm0..xmm5-only (minimal/zero callee-saved XMM spills under Windows x64
// __vectorcall), zero-SEH, and XMM-only VEX-128 (zero YMM state / zero vzeroupper transitions
// when called from -march=x86-64-v2 guest functions).
#include <array>
#include <bit>
#include <cmath>
#include <immintrin.h>
#include <simde/x86/sse4.1.h>
#include <simde/x86/fma.h>
#include <simde/x86/avx2.h>
#include <rex/types.h>

#if !defined(__AVX2__) || !defined(__FMA__)
#error "doa4_fpu_v3.cpp must be compiled with -march=x86-64-v3"
#endif

#define ppc ppc_v3
#include <rex/ppc/fpu.h>
#undef ppc

#if defined(_WIN32) && (defined(__x86_64__) || defined(_M_X64))
#define DOA4_FPU_CC __vectorcall
#else
#define DOA4_FPU_CC
#endif

namespace doa4::fpu_v3 {

namespace {

alignas(64) constexpr u32 kRecipCells[32] = {
    rex::ppc_v3::simd::detail::ReciprocalCell(0),  rex::ppc_v3::simd::detail::ReciprocalCell(1),
    rex::ppc_v3::simd::detail::ReciprocalCell(2),  rex::ppc_v3::simd::detail::ReciprocalCell(3),
    rex::ppc_v3::simd::detail::ReciprocalCell(4),  rex::ppc_v3::simd::detail::ReciprocalCell(5),
    rex::ppc_v3::simd::detail::ReciprocalCell(6),  rex::ppc_v3::simd::detail::ReciprocalCell(7),
    rex::ppc_v3::simd::detail::ReciprocalCell(8),  rex::ppc_v3::simd::detail::ReciprocalCell(9),
    rex::ppc_v3::simd::detail::ReciprocalCell(10), rex::ppc_v3::simd::detail::ReciprocalCell(11),
    rex::ppc_v3::simd::detail::ReciprocalCell(12), rex::ppc_v3::simd::detail::ReciprocalCell(13),
    rex::ppc_v3::simd::detail::ReciprocalCell(14), rex::ppc_v3::simd::detail::ReciprocalCell(15),
    rex::ppc_v3::simd::detail::ReciprocalCell(16), rex::ppc_v3::simd::detail::ReciprocalCell(17),
    rex::ppc_v3::simd::detail::ReciprocalCell(18), rex::ppc_v3::simd::detail::ReciprocalCell(19),
    rex::ppc_v3::simd::detail::ReciprocalCell(20), rex::ppc_v3::simd::detail::ReciprocalCell(21),
    rex::ppc_v3::simd::detail::ReciprocalCell(22), rex::ppc_v3::simd::detail::ReciprocalCell(23),
    rex::ppc_v3::simd::detail::ReciprocalCell(24), rex::ppc_v3::simd::detail::ReciprocalCell(25),
    rex::ppc_v3::simd::detail::ReciprocalCell(26), rex::ppc_v3::simd::detail::ReciprocalCell(27),
    rex::ppc_v3::simd::detail::ReciprocalCell(28), rex::ppc_v3::simd::detail::ReciprocalCell(29),
    rex::ppc_v3::simd::detail::ReciprocalCell(30), rex::ppc_v3::simd::detail::ReciprocalCell(31),
};

alignas(64) constexpr u32 kRsqrtCells[32] = {
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(0),  rex::ppc_v3::simd::detail::ReciprocalSqrtCell(1),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(2),  rex::ppc_v3::simd::detail::ReciprocalSqrtCell(3),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(4),  rex::ppc_v3::simd::detail::ReciprocalSqrtCell(5),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(6),  rex::ppc_v3::simd::detail::ReciprocalSqrtCell(7),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(8),  rex::ppc_v3::simd::detail::ReciprocalSqrtCell(9),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(10), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(11),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(12), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(13),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(14), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(15),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(16), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(17),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(18), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(19),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(20), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(21),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(22), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(23),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(24), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(25),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(26), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(27),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(28), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(29),
    rex::ppc_v3::simd::detail::ReciprocalSqrtCell(30), rex::ppc_v3::simd::detail::ReciprocalSqrtCell(31),
};

// Precomputed 64-bit minority XOR masks indexed by 4-bit lane mask (bit i = lane i is minority).
struct MinMask128Pair {
  i64 even[2];  // {lane0, lane2}
  i64 odd[2];   // {lane1, lane3}
};

constexpr std::array<MinMask128Pair, 16> MakeMinMask128() {
  std::array<MinMask128Pair, 16> t{};
  for (u32 m = 0; m < 16; ++m) {
    t[m].even[0] = (m & 1u) ? -1LL : 0LL;
    t[m].even[1] = (m & 4u) ? -1LL : 0LL;
    t[m].odd[0] = (m & 2u) ? -1LL : 0LL;
    t[m].odd[1] = (m & 8u) ? -1LL : 0LL;
  }
  return t;
}

alignas(64) constexpr auto kMinMask128 = MakeMinMask128();

// Cold noinline fallbacks (same calling convention so hot paths tail-jump with zero stack frame).
[[gnu::noinline, gnu::cold]] simde__m128 DOA4_FPU_CC VecRecipSlow(simde__m128 v, bool nj) noexcept {
  return rex::ppc_v3::simd::ReciprocalEstimate(v, nj);
}

[[gnu::noinline, gnu::cold]] simde__m128 DOA4_FPU_CC VecRsqrtSlow(simde__m128 v, bool nj) noexcept {
  return rex::ppc_v3::simd::ReciprocalSqrtEstimate(v, nj);
}

template <u32 Terms>
[[gnu::noinline, gnu::cold]] simde__m128 DOA4_FPU_CC DotSlow(simde__m128 a, simde__m128 b, bool nj) noexcept {
  return rex::ppc_v3::simd::detail::DotProductVector<Terms>(a, b, nj);
}

template <bool Negate>
[[gnu::noinline, gnu::cold]] simde__m128 DOA4_FPU_CC MaddSlow(simde__m128 a, simde__m128 b, simde__m128 c,
                                                              bool nj) noexcept {
  return rex::ppc_v3::simd::detail::MultiplyAddFull<Negate>(a, b, c, nj);
}

__attribute__((always_inline)) inline u32 FinishDotFast(i64 total, bool majority, i32 max_sum) noexcept {
  const i64 flip = total >> 63;
  const u64 mag = static_cast<u64>(total ^ flip);
  if (mag == 0) [[unlikely]] {
    return 0u;
  }
  const u32 sign = (majority ? 0x80000000u : 0u) ^ (static_cast<u32>(flip) & 0x80000000u);
  const u32 lz = static_cast<u32>(_lzcnt_u64(mag));
  const i32 exponent = (max_sum - 219) - static_cast<i32>(lz);
  const u32 top = static_cast<u32>((mag << lz) >> 40);
  if (static_cast<u32>(exponent + 126) < 254u) [[likely]] {
    return sign | (static_cast<u32>(exponent + 127) << 23) | (top & 0x7FFFFFu);
  }
  if (exponent < -127) {
    return sign;
  }
  if (exponent == -127) {
    return sign | (top & 0x7FFFFFu);
  }
  if (exponent > 128) {
    return sign | 0x7FC00000u;
  }
  return sign | (static_cast<u32>(exponent + 127) << 23) | (top & 0x7FFFFFu);
}

// 128-bit XMM-only exact VMX128 dot product (ZERO YMM registers, ZERO vzeroupper).
template <u32 Terms>
__attribute__((always_inline)) inline simde__m128 DOA4_FPU_CC DotFastXmm(simde__m128 a, simde__m128 b,
                                                                         bool nj) noexcept {
  if (!nj) [[unlikely]] {
    [[clang::musttail]] return DotSlow<Terms>(a, b, nj);
  }
  const __m128i wa = _mm_castps_si128(a);
  const __m128i wb = _mm_castps_si128(b);

  const __m128i ff = _mm_set1_epi32(0xFF);
  __m128i ba = _mm_and_si128(_mm_srli_epi32(wa, 23), ff);
  __m128i bb = _mm_and_si128(_mm_srli_epi32(wb, 23), ff);
  if constexpr (Terms == 3) {
    const __m128i used = _mm_set_epi32(-1, -1, -1, 0);
    ba = _mm_and_si128(ba, used);
    bb = _mm_and_si128(bb, used);
  }
  const __m128i is_inf = _mm_cmpeq_epi32(_mm_max_epu32(ba, bb), ff);
  if (!_mm_testz_si128(is_inf, is_inf)) [[unlikely]] {
    [[clang::musttail]] return DotSlow<Terms>(a, b, nj);
  }

  u32 neg_bits = static_cast<u32>(_mm_movemask_ps(_mm_xor_ps(a, b)));
  if constexpr (Terms == 3) {
    neg_bits &= 0xEu;
  }
  const u32 negatives = static_cast<u32>(__builtin_popcount(neg_bits));

  const __m128i live = _mm_cmpgt_epi32(_mm_min_epu32(ba, bb), _mm_setzero_si128());
  const __m128i bsum = _mm_add_epi32(ba, bb);
  const __m128i cand = _mm_and_si128(bsum, live);
  __m128i hmax = _mm_max_epi32(cand, _mm_shuffle_epi32(cand, 0xEE));
  hmax = _mm_max_epi32(hmax, _mm_shuffle_epi32(hmax, 0x55));
  const i32 max_sum = _mm_cvtsi128_si32(hmax);
  if (max_sum == 0) [[unlikely]] {
    const u32 zbits = (negatives == Terms) ? 0x80000000u : 0u;
    return _mm_castsi128_ps(_mm_set1_epi32(static_cast<i32>(zbits)));
  }

  const __m128i shifts = _mm_sub_epi32(_mm_set1_epi32(max_sum + 18), bsum);

  const __m128i m_mask = _mm_set1_epi32(0x7FFFFF);
  const __m128i m_imp = _mm_set1_epi32(0x800000);
  const __m128i ma = _mm_and_si128(_mm_or_si128(_mm_and_si128(wa, m_mask), m_imp), live);
  const __m128i mb = _mm_or_si128(_mm_and_si128(wb, m_mask), m_imp);

  const bool majority = (2u * negatives) > Terms;
  u32 min_bits = neg_bits ^ (majority ? 0xFu : 0u);
  if constexpr (Terms == 3) {
    min_bits &= 0xEu;
  }

  const __m128i al_even = _mm_srlv_epi64(_mm_mul_epu32(ma, mb),
                                         _mm_and_si128(shifts, _mm_set_epi32(0, -1, 0, -1)));
  const __m128i al_odd = _mm_srlv_epi64(
      _mm_mul_epu32(_mm_srli_epi64(ma, 32), _mm_srli_epi64(mb, 32)),
      _mm_srli_epi64(shifts, 32));

  const __m128i t_even = _mm_xor_si128(
      al_even, _mm_load_si128(reinterpret_cast<const __m128i*>(kMinMask128[min_bits].even)));
  const __m128i t_odd = _mm_xor_si128(
      al_odd, _mm_load_si128(reinterpret_cast<const __m128i*>(kMinMask128[min_bits].odd)));
  const __m128i pair = _mm_add_epi64(t_even, t_odd);
  const i64 total = _mm_cvtsi128_si64(pair) + _mm_extract_epi64(pair, 1);

  const u32 res = FinishDotFast(total, majority, max_sum);
  return _mm_castsi128_ps(_mm_set1_epi32(static_cast<i32>(res)));
}

// Leaf zero-stack, zero-spill exact FMA using hardware MXCSR DAZ|FTZ guaranteed by SetFlushMode(nj).
template <bool Negate>
__attribute__((always_inline)) inline simde__m128 DOA4_FPU_CC MaddFast(simde__m128 a, simde__m128 b,
                                                                       simde__m128 c, bool nj) noexcept {
  if (!nj) [[unlikely]] {
    [[clang::musttail]] return MaddSlow<Negate>(a, b, c, nj);
  }
  const __m128 raw = Negate ? _mm_fmsub_ps(a, b, c) : _mm_fmadd_ps(a, b, c);
  const __m128 mag = _mm_and_ps(raw, _mm_castsi128_ps(_mm_set1_epi32(0x7FFFFFFF)));
  const __m128 smallest = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_castps_si128(mag), _mm_set1_epi32(0x00800000)));
  const __m128 is_nan = _mm_cmpunord_ps(raw, raw);
  const __m128 slow = _mm_or_ps(smallest, is_nan);
  if (!_mm_testz_ps(slow, slow)) [[unlikely]] {
    [[clang::musttail]] return MaddSlow<Negate>(a, b, c, nj);
  }
  if constexpr (Negate) {
    return _mm_xor_ps(raw, _mm_castsi128_ps(_mm_set1_epi32(static_cast<int>(0x80000000u))));
  }
  return raw;
}

}  // namespace

f64 DOA4_FPU_CC ScalarRecip(f64 x) noexcept { return rex::ppc_v3::ReciprocalEstimate(x); }
f64 DOA4_FPU_CC ScalarRsqrt(f64 x) noexcept { return rex::ppc_v3::ReciprocalSqrtEstimate(x); }

simde__m128 DOA4_FPU_CC VecRecip(simde__m128 v, bool nj) noexcept {
  if (!nj) [[unlikely]] {
    [[clang::musttail]] return VecRecipSlow(v, nj);
  }
  const __m128i a = _mm_castps_si128(v);
  const __m128i biased = _mm_and_si128(a, _mm_set1_epi32(0x7F800000));
  const __m128i off = _mm_add_epi32(biased, _mm_set1_epi32(static_cast<int>(0x80000000u - (1u << 23))));
  const __m128i out = _mm_cmpgt_epi32(off, _mm_set1_epi32(static_cast<int>(0x80000000u + (251u << 23))));
  if (!_mm_testz_si128(out, out)) [[unlikely]] {
    [[clang::musttail]] return VecRecipSlow(v, nj);
  }
  const __m128i index = _mm_and_si128(_mm_srli_epi32(a, 18), _mm_set1_epi32(31));
  const __m128i cell = _mm_i32gather_epi32(reinterpret_cast<const int*>(kRecipCells), index, 4);
  const __m128i u = _mm_and_si128(_mm_srli_epi32(a, 9), _mm_set1_epi32(0x1FF));
  const __m128i base = _mm_and_si128(_mm_srli_epi32(cell, 1), _mm_set1_epi32(0x7FFE00));
  const __m128i mantissa = _mm_sub_epi32(base, _mm_madd_epi16(_mm_and_si128(cell, _mm_set1_epi32(0x3FF)), u));
  const __m128i top = _mm_and_si128(a, _mm_set1_epi32(static_cast<int>(0xFF800000u)));
  return _mm_castsi128_ps(_mm_or_si128(_mm_sub_epi32(_mm_set1_epi32(static_cast<int>(253u << 23)), top), mantissa));
}

simde__m128 DOA4_FPU_CC VecRsqrt(simde__m128 v, bool nj) noexcept {
  if (!nj) [[unlikely]] {
    [[clang::musttail]] return VecRsqrtSlow(v, nj);
  }
  const __m128i a = _mm_castps_si128(v);
  const __m128i off = _mm_add_epi32(a, _mm_set1_epi32(static_cast<int>(0x80000000u - (1u << 23))));
  const __m128i out = _mm_cmpgt_epi32(off, _mm_set1_epi32(static_cast<int>(0x80000000u + ((254u << 23) - 1u))));
  if (!_mm_testz_si128(out, out)) [[unlikely]] {
    [[clang::musttail]] return VecRsqrtSlow(v, nj);
  }
  const __m128i e = _mm_srli_epi32(a, 23);
  const __m128i index = _mm_and_si128(_mm_srli_epi32(_mm_xor_si128(a, _mm_set1_epi32(1 << 23)), 19), _mm_set1_epi32(31));
  const __m128i cell = _mm_i32gather_epi32(reinterpret_cast<const int*>(kRsqrtCells), index, 4);
  const __m128i u = _mm_and_si128(_mm_srli_epi32(a, 9), _mm_set1_epi32(0x3FF));
  const __m128i prod = _mm_madd_epi16(_mm_and_si128(cell, _mm_set1_epi32(0x7FF)), u);
  const __m128i tie = _mm_and_si128(_mm_srli_epi32(prod, 2), _mm_set1_epi32(1));
  const __m128i quot = _mm_srli_epi32(_mm_add_epi32(_mm_add_epi32(prod, _mm_set1_epi32(1)), tie), 2);
  const __m128i mantissa = _mm_sub_epi32(_mm_and_si128(_mm_srli_epi32(cell, 3), _mm_set1_epi32(0x7FFF00)), quot);
  const __m128i half = _mm_srai_epi32(_mm_sub_epi32(e, _mm_set1_epi32(127)), 1);
  const __m128i field = _mm_slli_epi32(_mm_sub_epi32(_mm_set1_epi32(126), half), 23);
  return _mm_castsi128_ps(_mm_or_si128(field, mantissa));
}

simde__m128 DOA4_FPU_CC VecLog2(simde__m128 v, bool nj) noexcept { return rex::ppc_v3::simd::Log2Estimate(v, nj); }
simde__m128 DOA4_FPU_CC VecExp2(simde__m128 v, bool nj) noexcept { return rex::ppc_v3::simd::Exp2Estimate(v, nj); }
simde__m128 DOA4_FPU_CC Dot3(simde__m128 a, simde__m128 b, bool nj) noexcept { return DotFastXmm<3>(a, b, nj); }
simde__m128 DOA4_FPU_CC Dot4(simde__m128 a, simde__m128 b, bool nj) noexcept { return DotFastXmm<4>(a, b, nj); }
simde__m128 DOA4_FPU_CC Madd(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept {
  return MaddFast<false>(a, b, c, nj);
}
simde__m128 DOA4_FPU_CC Nmsub(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept {
  return MaddFast<true>(a, b, c, nj);
}

}  // namespace doa4::fpu_v3
