#pragma once
// Runtime FPU/VMX math mode selector (Option 1: universal PC + Xbox 360 crossplay binary).
//
// Default: fast mode (bit-identical to shipped kFast, zero overhead for offline & PC-PC rollback).
// Crossplay rooms call SetExact(true) on entry and SetExact(false) on leave, atomically switching
// the out-of-line rex::ppc::[simd::]* dispatch table to bit-exact Xbox 360 helpers (AVX2+FMA v3
// XMM-only on capable x86-64 CPUs, SSE4.2 v2 fallback on older x86-64, exact NEON on ARM64).
//
// Optional environment override DOA4_FPU_MODE:
//   unset / auto : start in fast mode; follow SetExact(bool) on crossplay room entry/leave
//   fast         : pin fast mode (ignores SetExact)
//   exact / v3   : pin exact mode using best backend (AVX2+FMA if supported, else SSE4.2/ARM64)
//   v2           : pin exact mode using SSE4.2 backend (x86-64 diagnostics)

namespace doa4::fpu_mode {

// Switches the live FPU dispatch table between bit-exact Xbox 360 math and kFast math.
// Safe to call on room enter/leave from any thread (never called mid-fight).
// No-op if DOA4_FPU_MODE explicitly pinned the mode for testing/diagnostics.
void SetExact(bool exact) noexcept;

// True when bit-exact Xbox 360 math is currently active.
[[nodiscard]] bool IsExact() noexcept;

// True when DOA4_FPU_MODE explicitly pinned the mode at process startup.
[[nodiscard]] bool EnvPinned() noexcept;

// Human-readable exact backend name ("avx2+fma", "sse4.2", or "arm64").
[[nodiscard]] const char* ExactBackendName() noexcept;

// Current mode name ("exact" or "fast").
[[nodiscard]] const char* CurrentModeName() noexcept;

}  // namespace doa4::fpu_mode
