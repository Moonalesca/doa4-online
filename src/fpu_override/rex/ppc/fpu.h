#pragma once
// Out-of-line runtime-dispatched FPU/VMX declarations for DOA4 Online (Option 1).
// Allows a single universal binary to run at full kFast speed for offline / PC-PC rollback
// and switch atomically to bit-exact Xbox 360 math (AVX2+FMA v3 / SSE4.2 v2 / ARM64) for
// PC <-> Xbox 360 crossplay rooms without recompiling or inflating binary size.

#include <simde/x86/sse4.1.h>
#include <simde/x86/fma.h>
#include <rex/types.h>

#if defined(_WIN32) && (defined(__x86_64__) || defined(_M_X64))
#define DOA4_FPU_CC __vectorcall
#else
#define DOA4_FPU_CC
#endif

namespace rex::ppc {

[[nodiscard]] f64 DOA4_FPU_CC ReciprocalEstimate(f64 x) noexcept;
[[nodiscard]] f64 DOA4_FPU_CC ReciprocalSqrtEstimate(f64 x) noexcept;

namespace simd {

[[nodiscard]] simde__m128 DOA4_FPU_CC ReciprocalEstimate(simde__m128 v, bool non_java) noexcept;
[[nodiscard]] simde__m128 DOA4_FPU_CC ReciprocalSqrtEstimate(simde__m128 v, bool non_java) noexcept;
[[nodiscard]] simde__m128 DOA4_FPU_CC Log2Estimate(simde__m128 v, bool non_java) noexcept;
[[nodiscard]] simde__m128 DOA4_FPU_CC Exp2Estimate(simde__m128 v, bool non_java) noexcept;
[[nodiscard]] simde__m128 DOA4_FPU_CC DotProduct3(simde__m128 a, simde__m128 b, bool non_java) noexcept;
[[nodiscard]] simde__m128 DOA4_FPU_CC DotProduct4(simde__m128 a, simde__m128 b, bool non_java) noexcept;
[[nodiscard]] simde__m128 DOA4_FPU_CC MultiplyAdd(simde__m128 a, simde__m128 b, simde__m128 c, bool non_java) noexcept;
[[nodiscard]] simde__m128 DOA4_FPU_CC NegativeMultiplySubtract(simde__m128 a, simde__m128 b, simde__m128 c,
                                                               bool non_java) noexcept;

[[nodiscard]] inline simde__m128 ReciprocalEstimate(simde__m128 v) noexcept { return ReciprocalEstimate(v, true); }
[[nodiscard]] inline simde__m128 ReciprocalSqrtEstimate(simde__m128 v) noexcept {
  return ReciprocalSqrtEstimate(v, true);
}
[[nodiscard]] inline simde__m128 Log2Estimate(simde__m128 v) noexcept { return Log2Estimate(v, true); }
[[nodiscard]] inline simde__m128 Exp2Estimate(simde__m128 v) noexcept { return Exp2Estimate(v, true); }
[[nodiscard]] inline simde__m128 DotProduct3(simde__m128 a, simde__m128 b) noexcept { return DotProduct3(a, b, true); }
[[nodiscard]] inline simde__m128 DotProduct4(simde__m128 a, simde__m128 b) noexcept { return DotProduct4(a, b, true); }
[[nodiscard]] inline simde__m128 MultiplyAdd(simde__m128 a, simde__m128 b, simde__m128 c) noexcept {
  return MultiplyAdd(a, b, c, true);
}
[[nodiscard]] inline simde__m128 NegativeMultiplySubtract(simde__m128 a, simde__m128 b, simde__m128 c) noexcept {
  return NegativeMultiplySubtract(a, b, c, true);
}

}  // namespace simd
}  // namespace rex::ppc
