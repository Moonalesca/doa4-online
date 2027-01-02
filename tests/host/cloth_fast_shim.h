// What the recompiled text in cloth_fast_reference.inc and src/doa4_cloth_native.h need from the SDK, for
// cloth_fast_host_test.cpp: the simde names as the intrinsics they are on x86-64-v2, the guest's registers, and the load and
// store macros of generated/default/dead_or_alive_4_pch.h. Semantics follow include/rex/ppc/context.h and vmx.h.
#pragma once

#include <immintrin.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

using i32 = int32_t;
using u8 = uint8_t;
using u32 = uint32_t;
using u64 = uint64_t;
using f32 = float;
using f64 = double;

using simde__m128 = __m128;
using simde__m128i = __m128i;

#define simde_mm_add_ps _mm_add_ps
#define simde_mm_and_ps _mm_and_ps
#define simde_mm_and_si128 _mm_and_si128
#define simde_mm_andnot_ps _mm_andnot_ps
#define simde_mm_andnot_si128 _mm_andnot_si128
#define simde_mm_blendv_epi8 _mm_blendv_epi8
#define simde_mm_blendv_ps _mm_blendv_ps
#define simde_mm_castps_si128 _mm_castps_si128
#define simde_mm_castsi128_ps _mm_castsi128_ps
#define simde_mm_cmpeq_ps _mm_cmpeq_ps
#define simde_mm_cmpge_ps _mm_cmpge_ps
#define simde_mm_cmpgt_ps _mm_cmpgt_ps
#define simde_mm_cmple_ps _mm_cmple_ps
#define simde_mm_cmpunord_ps _mm_cmpunord_ps
#define simde_mm_cvtepi32_ps _mm_cvtepi32_ps
#define simde_mm_cvtss_f32 _mm_cvtss_f32
#define simde_mm_div_ps _mm_div_ps
#define simde_mm_insert_ps _mm_insert_ps
#define simde_mm_load_ps _mm_load_ps
#define simde_mm_load_si128 _mm_load_si128
#define simde_mm_loadu_si128 _mm_loadu_si128
#define simde_mm_max_ps _mm_max_ps
#define simde_mm_min_ps _mm_min_ps
#define simde_mm_movemask_ps _mm_movemask_ps
#define simde_mm_mul_ps _mm_mul_ps
#define simde_mm_or_ps _mm_or_ps
#define simde_mm_or_si128 _mm_or_si128
#define simde_mm_set1_epi32 _mm_set1_epi32
#define simde_mm_set1_epi8 _mm_set1_epi8
#define simde_mm_set1_ps _mm_set1_ps
#define simde_mm_set_epi32 _mm_set_epi32
#define simde_mm_set_epi8 _mm_set_epi8
#define simde_mm_set_ps _mm_set_ps
#define simde_mm_setcsr _mm_setcsr
#define simde_mm_setzero_ps _mm_setzero_ps
#define simde_mm_shuffle_epi32 _mm_shuffle_epi32
#define simde_mm_shuffle_epi8 _mm_shuffle_epi8
#define simde_mm_shuffle_ps _mm_shuffle_ps
#define simde_mm_slli_epi32 _mm_slli_epi32
#define simde_mm_sqrt_ps _mm_sqrt_ps
#define simde_mm_store_ps _mm_store_ps
#define simde_mm_store_si128 _mm_store_si128
#define simde_mm_storeu_si128 _mm_storeu_si128
#define simde_mm_sub_epi8 _mm_sub_epi8
#define simde_mm_sub_ps _mm_sub_ps
#define simde_mm_xor_ps _mm_xor_ps
#define simde_mm_xor_si128 _mm_xor_si128

// AVX2's variable shift, which x86-64-v2 has not.
inline __m128i simde_mm_sllv_epi32(__m128i a, __m128i b) {
  alignas(16) uint32_t x[4], n[4];
  simde_mm_store_si128(reinterpret_cast<__m128i*>(x), a);
  simde_mm_store_si128(reinterpret_cast<__m128i*>(n), b);
  for (int i = 0; i < 4; ++i) x[i] = n[i] < 32 ? x[i] << n[i] : 0;
  return simde_mm_load_si128(reinterpret_cast<const __m128i*>(x));
}

// The dot product as src/rx12_dot_product.h redirects it.
inline __m128 CanonicalNaN(__m128 r) {
  return simde_mm_blendv_ps(r, simde_mm_castsi128_ps(simde_mm_set1_epi32(static_cast<int>(0xFFC00000u))), simde_mm_cmpunord_ps(r, r));
}
#define hardware_dp_ps _mm_dp_ps
#define simde_mm_blend_ps _mm_blend_ps
#define simde_mm_permute_ps(a, imm8) simde_mm_shuffle_ps((a), (a), (imm8))
#define simde_mm_dp_ps(a, b, imm8) CanonicalNaN(hardware_dp_ps((a), (b), (imm8)))

namespace rex::ppc::simd {
inline __m128i PermuteBytes(__m128i a, __m128i b, __m128i c) {
  const __m128i d = simde_mm_set1_epi8(0xF);
  const __m128i e = simde_mm_sub_epi8(d, simde_mm_and_si128(c, d));
  return simde_mm_blendv_epi8(simde_mm_shuffle_epi8(a, e), simde_mm_shuffle_epi8(b, e), simde_mm_slli_epi32(c, 3));
}
inline simde__m128 DotProduct3(simde__m128 a, simde__m128 b, bool = true) {
  return simde_mm_dp_ps(a, b, 0xEF);
}
inline simde__m128 MultiplyAdd(simde__m128 a, simde__m128 b, simde__m128 c, bool = true) {
  return simde_mm_add_ps(simde_mm_mul_ps(a, b), c);
}
inline simde__m128 NegativeMultiplySubtract(simde__m128 a, simde__m128 b, simde__m128 c, bool = true) {
  return simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(a, b), c),
                         simde_mm_castsi128_ps(simde_mm_set1_epi32(static_cast<int>(0x80000000u))));
}
inline simde__m128 ReciprocalEstimate(simde__m128 v, bool = true) {
  return simde_mm_div_ps(simde_mm_set1_ps(1.0f), v);
}
inline simde__m128 ReciprocalSqrtEstimate(simde__m128 v, bool = true) {
  return simde_mm_div_ps(simde_mm_set1_ps(1.0f), simde_mm_sqrt_ps(v));
}
}  // namespace rex::ppc::simd

// Row n: the bytes of a 16-byte block from offset n on, reversed into the high end (lvlx); row 0 is a whole vector.
struct VectorMasks {
  alignas(16) uint8_t bytes[256];
  constexpr VectorMasks() : bytes() {
    for (int n = 0; n < 16; ++n)
      for (int i = 0; i < 16; ++i) bytes[16 * n + i] = i < n ? 0xFF : uint8_t(15 - (i - n));
  }
};
inline constexpr VectorMasks kVectorMasks{};
#define kVectorMaskL (kVectorMasks.bytes)

union PPCRegister {
  int8_t s8;
  uint8_t u8;
  int16_t s16;
  uint16_t u16;
  int32_t s32;
  uint32_t u32;
  int64_t s64;
  uint64_t u64;
  float f32;
  double f64;
};
union alignas(16) PPCVRegister {
  int8_t s8[16];
  uint8_t u8[16];
  int16_t s16[8];
  uint16_t u16[8];
  int32_t s32[4];
  uint32_t u32[4];
  uint64_t u64[2];
  float f32[4];
};
struct PPCXERRegister {
  uint8_t so, ov, ca;
};
struct PPCCRRegister {
  uint8_t lt, gt, eq, so;
  uint32_t GetRaw() const { return (lt << 3) | (gt << 2) | (eq << 1) | so; }
  template <typename T>
  void Compare(T left, T right, const PPCXERRegister& xer) {
    lt = left < right;
    gt = left > right;
    eq = left == right;
    so = xer.so;
  }
  void Compare(double left, double right) {
    so = std::isnan(left) || std::isnan(right);
    lt = !so && left < right;
    gt = !so && left > right;
    eq = !so && left == right;
  }
  void SetFromMask(__m128 mask, int imm) {
    const int m = simde_mm_movemask_ps(mask);
    lt = m == imm;
    gt = 0;
    eq = m == 0;
    so = 0;
  }
};
struct PPCFPSCRRegister {
  static constexpr uint32_t kFlushMask = 0x8040;  // FTZ and DAZ
  uint32_t csr = 0x1F80;
  void SetFlushMode(bool on) {
    const uint32_t want = on ? csr | kFlushMask : csr & ~kFlushMask;
    if (want != csr) simde_mm_setcsr(csr = want);
  }
  void DisableFlushMode() { SetFlushMode(false); }
  void DisableFlushModeUnconditional() { SetFlushMode(false); }
};
struct PPCVSCRRegister {
  uint8_t sat = 0, nj = 1;
};

#define TEN(p, t) p##t##0, p##t##1, p##t##2, p##t##3, p##t##4, p##t##5, p##t##6, p##t##7, p##t##8, p##t##9
#define THIRTY_TWO(p) p##0, p##1, p##2, p##3, p##4, p##5, p##6, p##7, p##8, p##9, TEN(p, 1), TEN(p, 2), p##30, p##31
struct alignas(64) PPCContext {
  PPCRegister THIRTY_TWO(r);
  PPCRegister THIRTY_TWO(f);
  PPCVRegister THIRTY_TWO(v), v32, v33, v34, v35, v36, v37, v38, v39, TEN(v, 4), TEN(v, 5), v60, v61, v62, v63;
  uint64_t lr;
  PPCFPSCRRegister fpscr;
  PPCVSCRRegister vscr;
  uint32_t GetCR() const { return 0; }
};

#define DEFINE_REX_FUNC(name) static void name(PPCContext& __restrict ctx, u8* base)
#define REX_FUNC_PROLOGUE() ((void)0)
#define REX_RAW_ADDR(x) (base + static_cast<u32>(x))
#define REX_LOAD_U32(x) __builtin_bswap32(*reinterpret_cast<volatile u32*>(REX_RAW_ADDR(x)))
#define REX_LOAD_U64(x) __builtin_bswap64(*reinterpret_cast<volatile u64*>(REX_RAW_ADDR(x)))
#define REX_STORE_U32(x, y) (*reinterpret_cast<volatile u32*>(REX_RAW_ADDR(x)) = __builtin_bswap32(y))
#define REX_STORE_U64(x, y) (*reinterpret_cast<volatile u64*>(REX_RAW_ADDR(x)) = __builtin_bswap64(y))
#define REX_STACK_LOAD_U32 REX_LOAD_U32
#define REX_STACK_LOAD_U64 REX_LOAD_U64
#define REX_STACK_STORE_U32 REX_STORE_U32
#define REX_STACK_STORE_U64 REX_STORE_U64
