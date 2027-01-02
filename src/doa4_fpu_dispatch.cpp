// Runtime-switchable out-of-line FPU/VMX dispatch table (Option 1).
//
// Starts in kFast mode (bit-identical to shipped kFast, zero penalty for offline & PC-PC rollback).
// Calling doa4::fpu_mode::SetExact(true) atomically swaps the 10-pointer table to bit-exact
// Xbox 360 helpers (AVX2+FMA v3 XMM-only on capable x86-64 CPUs, SSE4.2 v2 fallback on older
// x86-64, or exact NEON on ARM64); SetExact(false) switches back to kFast.
#include "doa4_fpu_mode.h"

#include <atomic>
#include <cmath>
#include <cstdlib>
#include <string>

#include <simde/x86/sse4.1.h>
#include <simde/x86/fma.h>
#include <rex/types.h>
#include "rx12_dot_product.h"

#if defined(__x86_64__) || defined(_M_X64)
#define DOA4_FPU_X86_64 1
#if defined(_WIN32)
#include <intrin.h>
#define DOA4_FPU_CC __vectorcall
#else
#include <cpuid.h>
#define DOA4_FPU_CC
#endif
#else
#define DOA4_FPU_X86_64 0
#define DOA4_FPU_CC
#endif

#if defined(__clang__) && DOA4_FPU_X86_64
#define DOA4_FPU_MUSTTAIL [[clang::musttail]]
#else
#define DOA4_FPU_MUSTTAIL
#endif

#if DOA4_FPU_X86_64
namespace doa4::fpu_v2 {
f64 DOA4_FPU_CC ScalarRecip(f64 x) noexcept;
f64 DOA4_FPU_CC ScalarRsqrt(f64 x) noexcept;
simde__m128 DOA4_FPU_CC VecRecip(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC VecRsqrt(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC VecLog2(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC VecExp2(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Dot3(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Dot4(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Madd(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Nmsub(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
}  // namespace doa4::fpu_v2

namespace doa4::fpu_v3 {
f64 DOA4_FPU_CC ScalarRecip(f64 x) noexcept;
f64 DOA4_FPU_CC ScalarRsqrt(f64 x) noexcept;
simde__m128 DOA4_FPU_CC VecRecip(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC VecRsqrt(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC VecLog2(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC VecExp2(simde__m128 v, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Dot3(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Dot4(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Madd(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
simde__m128 DOA4_FPU_CC Nmsub(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
}  // namespace doa4::fpu_v3
#else
namespace doa4::fpu_arm64 {
f64 ScalarRecip(f64 x) noexcept;
f64 ScalarRsqrt(f64 x) noexcept;
simde__m128 VecRecip(simde__m128 v, bool nj) noexcept;
simde__m128 VecRsqrt(simde__m128 v, bool nj) noexcept;
simde__m128 VecLog2(simde__m128 v, bool nj) noexcept;
simde__m128 VecExp2(simde__m128 v, bool nj) noexcept;
simde__m128 Dot3(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 Dot4(simde__m128 a, simde__m128 b, bool nj) noexcept;
simde__m128 Madd(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
simde__m128 Nmsub(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept;
}  // namespace doa4::fpu_arm64
#endif

namespace {

#if DOA4_FPU_X86_64
bool CpuHasAvx2Fma() noexcept {
#if defined(_WIN32)
  int regs[4] = {};
  __cpuid(regs, 1);
  const bool osxsave = (regs[2] & (1 << 27)) != 0;
  const bool fma = (regs[2] & (1 << 12)) != 0;
  const bool avx = (regs[2] & (1 << 28)) != 0;
  if (!osxsave || !fma || !avx) return false;
  const unsigned long long xcr0 = _xgetbv(0);
  if ((xcr0 & 0x6) != 0x6) return false;
  __cpuidex(regs, 7, 0);
  const bool avx2 = (regs[1] & (1 << 5)) != 0;
  __cpuid(regs, static_cast<int>(0x80000001u));
  const bool lzcnt = (regs[2] & (1 << 5)) != 0;
  return avx2 && lzcnt;
#else
  unsigned int eax = 0, ebx = 0, ecx = 0, edx = 0;
  if (!__get_cpuid(1, &eax, &ebx, &ecx, &edx)) return false;
  const bool osxsave = (ecx & (1u << 27)) != 0;
  const bool fma = (ecx & (1u << 12)) != 0;
  const bool avx = (ecx & (1u << 28)) != 0;
  if (!osxsave || !fma || !avx) return false;
  unsigned int xlo = 0, xhi = 0;
  __asm__ volatile("xgetbv" : "=a"(xlo), "=d"(xhi) : "c"(0));
  if ((xlo & 0x6u) != 0x6u) return false;
  if (!__get_cpuid_count(7, 0, &eax, &ebx, &ecx, &edx)) return false;
  if ((ebx & (1u << 5)) == 0) return false;  // AVX2
  if (!__get_cpuid(0x80000001u, &eax, &ebx, &ecx, &edx)) return false;
  return (ecx & (1u << 5)) != 0;  // LZCNT
#endif
}
#endif

// Fast backend matching ReXGlue kFast + rx12_dot_product.h canonical NaN.
f64 DOA4_FPU_CC FastScalarRecip(f64 x) noexcept { return f64(f32(1.0 / x)); }
f64 DOA4_FPU_CC FastScalarRsqrt(f64 x) noexcept { return 1.0 / std::sqrt(x); }
simde__m128 DOA4_FPU_CC FastVecRecip(simde__m128 v, bool) noexcept {
  return simde_mm_div_ps(simde_mm_set1_ps(1.0f), v);
}
simde__m128 DOA4_FPU_CC FastVecRsqrt(simde__m128 v, bool) noexcept {
  return simde_mm_div_ps(simde_mm_set1_ps(1.0f), simde_mm_sqrt_ps(v));
}
simde__m128 DOA4_FPU_CC FastVecExp2(simde__m128 v, bool) noexcept {
  alignas(16) float f[4];
  simde_mm_store_ps(f, v);
  for (int i = 0; i < 4; ++i) f[i] = std::exp2f(f[i]);
  return simde_mm_load_ps(f);
}
simde__m128 DOA4_FPU_CC FastDot3(simde__m128 a, simde__m128 b, bool) noexcept {
  return simde_mm_dp_ps(a, b, 0xEF);
}
simde__m128 DOA4_FPU_CC FastDot4(simde__m128 a, simde__m128 b, bool) noexcept {
  return simde_mm_dp_ps(a, b, 0xFF);
}
simde__m128 DOA4_FPU_CC FastMadd(simde__m128 a, simde__m128 b, simde__m128 c, bool) noexcept {
  return simde_mm_add_ps(simde_mm_mul_ps(a, b), c);
}
simde__m128 DOA4_FPU_CC FastNmsub(simde__m128 a, simde__m128 b, simde__m128 c, bool) noexcept {
  return simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(a, b), c),
                         simde_mm_castsi128_ps(simde_mm_set1_epi32(static_cast<int>(0x80000000u))));
}

using FnScalar = f64(DOA4_FPU_CC*)(f64) noexcept;
using FnVec1 = simde__m128(DOA4_FPU_CC*)(simde__m128, bool) noexcept;
using FnVec2 = simde__m128(DOA4_FPU_CC*)(simde__m128, simde__m128, bool) noexcept;
using FnVec3 = simde__m128(DOA4_FPU_CC*)(simde__m128, simde__m128, simde__m128, bool) noexcept;

struct PlainTable {
  FnScalar scalar_recip;
  FnScalar scalar_rsqrt;
  FnVec1 vec_recip;
  FnVec1 vec_rsqrt;
  FnVec1 vec_log2;
  FnVec1 vec_exp2;
  FnVec2 dot3;
  FnVec2 dot4;
  FnVec3 madd;
  FnVec3 nmsub;
};

struct alignas(64) AtomicTable {
  std::atomic<FnScalar> scalar_recip;
  std::atomic<FnScalar> scalar_rsqrt;
  std::atomic<FnVec1> vec_recip;
  std::atomic<FnVec1> vec_rsqrt;
  std::atomic<FnVec1> vec_log2;
  std::atomic<FnVec1> vec_exp2;
  std::atomic<FnVec2> dot3;
  std::atomic<FnVec2> dot4;
  std::atomic<FnVec3> madd;
  std::atomic<FnVec3> nmsub;
};

std::string ReadEnvMode() {
#if defined(_WIN32)
  char* env_v = nullptr;
  size_t env_len = 0;
  std::string out;
  if (_dupenv_s(&env_v, &env_len, "DOA4_FPU_MODE") == 0 && env_v && *env_v) {
    out = env_v;
  }
  if (env_v) std::free(env_v);
  return out;
#else
  const char* env_v = std::getenv("DOA4_FPU_MODE");
  return (env_v && *env_v) ? std::string(env_v) : std::string();
#endif
}

struct InitState {
  PlainTable exact_tbl;
  PlainTable fast_tbl;
  const char* backend_name;
  bool env_pinned;
  bool initial_exact;
};

const InitState& State() noexcept {
  static const InitState s = []() {
    const std::string mode = ReadEnvMode();
    InitState st{};
#if DOA4_FPU_X86_64
    const bool use_v3 = CpuHasAvx2Fma() && (mode != "v2");
    st.backend_name = use_v3 ? "avx2+fma" : "sse4.2";
    st.exact_tbl = use_v3
                       ? PlainTable{doa4::fpu_v3::ScalarRecip, doa4::fpu_v3::ScalarRsqrt,
                                    doa4::fpu_v3::VecRecip,    doa4::fpu_v3::VecRsqrt,
                                    doa4::fpu_v3::VecLog2,     doa4::fpu_v3::VecExp2,
                                    doa4::fpu_v3::Dot3,        doa4::fpu_v3::Dot4,
                                    doa4::fpu_v3::Madd,        doa4::fpu_v3::Nmsub}
                       : PlainTable{doa4::fpu_v2::ScalarRecip, doa4::fpu_v2::ScalarRsqrt,
                                    doa4::fpu_v2::VecRecip,    doa4::fpu_v2::VecRsqrt,
                                    doa4::fpu_v2::VecLog2,     doa4::fpu_v2::VecExp2,
                                    doa4::fpu_v2::Dot3,        doa4::fpu_v2::Dot4,
                                    doa4::fpu_v2::Madd,        doa4::fpu_v2::Nmsub};
#else
    st.backend_name = "arm64";
    st.exact_tbl = PlainTable{doa4::fpu_arm64::ScalarRecip, doa4::fpu_arm64::ScalarRsqrt,
                              doa4::fpu_arm64::VecRecip,    doa4::fpu_arm64::VecRsqrt,
                              doa4::fpu_arm64::VecLog2,     doa4::fpu_arm64::VecExp2,
                              doa4::fpu_arm64::Dot3,        doa4::fpu_arm64::Dot4,
                              doa4::fpu_arm64::Madd,        doa4::fpu_arm64::Nmsub};
#endif
    // vlogefp is always exact in ReXGlue even under kFast.
    st.fast_tbl = PlainTable{FastScalarRecip, FastScalarRsqrt, FastVecRecip, FastVecRsqrt,
                             st.exact_tbl.vec_log2, FastVecExp2, FastDot3, FastDot4,
                             FastMadd, FastNmsub};
    if (mode == "exact" || mode == "v3" || mode == "v2") {
      st.env_pinned = true;
      st.initial_exact = true;
    } else if (mode == "fast") {
      st.env_pinned = true;
      st.initial_exact = false;
    } else {
      st.env_pinned = false;
      st.initial_exact = false;  // Default: kFast until a crossplay room activates exact mode.
    }
    return st;
  }();
  return s;
}

AtomicTable g_tbl = []() {
  const InitState& st = State();
  const PlainTable& t = st.initial_exact ? st.exact_tbl : st.fast_tbl;
  return AtomicTable{
      t.scalar_recip, t.scalar_rsqrt, t.vec_recip, t.vec_rsqrt, t.vec_log2,
      t.vec_exp2,     t.dot3,         t.dot4,      t.madd,      t.nmsub,
  };
}();

std::atomic<bool> g_exact{State().initial_exact};

void ApplyTable(const PlainTable& t) noexcept {
  g_tbl.scalar_recip.store(t.scalar_recip, std::memory_order_relaxed);
  g_tbl.scalar_rsqrt.store(t.scalar_rsqrt, std::memory_order_relaxed);
  g_tbl.vec_recip.store(t.vec_recip, std::memory_order_relaxed);
  g_tbl.vec_rsqrt.store(t.vec_rsqrt, std::memory_order_relaxed);
  g_tbl.vec_log2.store(t.vec_log2, std::memory_order_relaxed);
  g_tbl.vec_exp2.store(t.vec_exp2, std::memory_order_relaxed);
  g_tbl.dot3.store(t.dot3, std::memory_order_relaxed);
  g_tbl.dot4.store(t.dot4, std::memory_order_relaxed);
  g_tbl.madd.store(t.madd, std::memory_order_relaxed);
  g_tbl.nmsub.store(t.nmsub, std::memory_order_relaxed);
  std::atomic_thread_fence(std::memory_order_release);
}

}  // namespace

namespace doa4::fpu_mode {

void SetExact(bool exact) noexcept {
  const InitState& st = State();
  if (st.env_pinned) return;
  ApplyTable(exact ? st.exact_tbl : st.fast_tbl);
  g_exact.store(exact, std::memory_order_release);
}

bool IsExact() noexcept { return g_exact.load(std::memory_order_relaxed); }

bool EnvPinned() noexcept { return State().env_pinned; }

const char* ExactBackendName() noexcept { return State().backend_name; }

const char* CurrentModeName() noexcept { return IsExact() ? "exact" : "fast"; }

}  // namespace doa4::fpu_mode

namespace rex::ppc {

f64 DOA4_FPU_CC ReciprocalEstimate(f64 x) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.scalar_recip.load(std::memory_order_relaxed)(x);
}
f64 DOA4_FPU_CC ReciprocalSqrtEstimate(f64 x) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.scalar_rsqrt.load(std::memory_order_relaxed)(x);
}

namespace simd {

simde__m128 DOA4_FPU_CC ReciprocalEstimate(simde__m128 v, bool nj) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.vec_recip.load(std::memory_order_relaxed)(v, nj);
}
simde__m128 DOA4_FPU_CC ReciprocalSqrtEstimate(simde__m128 v, bool nj) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.vec_rsqrt.load(std::memory_order_relaxed)(v, nj);
}
simde__m128 DOA4_FPU_CC Log2Estimate(simde__m128 v, bool nj) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.vec_log2.load(std::memory_order_relaxed)(v, nj);
}
simde__m128 DOA4_FPU_CC Exp2Estimate(simde__m128 v, bool nj) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.vec_exp2.load(std::memory_order_relaxed)(v, nj);
}
simde__m128 DOA4_FPU_CC DotProduct3(simde__m128 a, simde__m128 b, bool nj) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.dot3.load(std::memory_order_relaxed)(a, b, nj);
}
simde__m128 DOA4_FPU_CC DotProduct4(simde__m128 a, simde__m128 b, bool nj) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.dot4.load(std::memory_order_relaxed)(a, b, nj);
}
simde__m128 DOA4_FPU_CC MultiplyAdd(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.madd.load(std::memory_order_relaxed)(a, b, c, nj);
}
simde__m128 DOA4_FPU_CC NegativeMultiplySubtract(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept {
  DOA4_FPU_MUSTTAIL return g_tbl.nmsub.load(std::memory_order_relaxed)(a, b, c, nj);
}

}  // namespace simd
}  // namespace rex::ppc
