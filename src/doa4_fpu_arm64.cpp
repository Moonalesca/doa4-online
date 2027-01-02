// Bit-exact Xbox 360 FPU/VMX helpers for non-x86-64 targets (macOS / Linux / Windows ARM64).
#include <array>
#include <bit>
#include <cmath>
#include <simde/x86/sse4.1.h>
#include <simde/x86/fma.h>
#include <rex/types.h>

#define ppc ppc_arm64
#include <rex/ppc/fpu.h>
#undef ppc

namespace doa4::fpu_arm64 {

f64 ScalarRecip(f64 x) noexcept { return rex::ppc_arm64::ReciprocalEstimate(x); }
f64 ScalarRsqrt(f64 x) noexcept { return rex::ppc_arm64::ReciprocalSqrtEstimate(x); }
simde__m128 VecRecip(simde__m128 v, bool nj) noexcept { return rex::ppc_arm64::simd::ReciprocalEstimate(v, nj); }
simde__m128 VecRsqrt(simde__m128 v, bool nj) noexcept { return rex::ppc_arm64::simd::ReciprocalSqrtEstimate(v, nj); }
simde__m128 VecLog2(simde__m128 v, bool nj) noexcept { return rex::ppc_arm64::simd::Log2Estimate(v, nj); }
simde__m128 VecExp2(simde__m128 v, bool nj) noexcept { return rex::ppc_arm64::simd::Exp2Estimate(v, nj); }
simde__m128 Dot3(simde__m128 a, simde__m128 b, bool nj) noexcept { return rex::ppc_arm64::simd::DotProduct3(a, b, nj); }
simde__m128 Dot4(simde__m128 a, simde__m128 b, bool nj) noexcept { return rex::ppc_arm64::simd::DotProduct4(a, b, nj); }
simde__m128 Madd(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept {
  return rex::ppc_arm64::simd::MultiplyAdd(a, b, c, nj);
}
simde__m128 Nmsub(simde__m128 a, simde__m128 b, simde__m128 c, bool nj) noexcept {
  return rex::ppc_arm64::simd::NegativeMultiplySubtract(a, b, c, nj);
}

}  // namespace doa4::fpu_arm64
