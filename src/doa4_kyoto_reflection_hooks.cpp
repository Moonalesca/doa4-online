// Stage reflection character-throttle lifts (Kyoto in Bloom Day/Night, Experimental Playground, Savannah Safari,
// and Gambler's Paradise).
//
// Retail Xbox 360 DOA4 sets a per-stage framerate-throttle flag whenever BOTH active fighters are in a 5-character
// pool (to save GPU/CPU time on 360), causing the stage's planar reflection pass to skip both fighter reflections
// (sub_8234F9A8(0, 1) / sub_8234F9A8(1, 1)) and, on Kyoto & Experimental Playground, reduced prop reflections:
//   - Kyoto in Bloom (Night, 0x1F / Day, 0x15): {Kasumi (5), Kokoro (10), Lei Fang (12), Brad Wong (19), Hitomi (21)}
//       sub_82613B40 writes *(u32*)0x8317061C = 1 -> checked in sub_82616768
//       sub_82636C40 writes *(u32*)0x831718BC = 1 -> checked in sub_82629398
//   - Experimental Playground (0x0A, issue #71): {Kasumi (5), Kokoro (10), Lei Fang (12), Brad Wong (19), Hitomi (21)}
//       sub_825D9FD8 writes *(u32*)(this + 0x30C) = 1 -> checked in sub_825E2F18 (skips 13th prop + both fighters).
//       Note: sub_825DAB90 and sub_825E3320 also read this + 0x30C (including an rng_SharedGenrand32 call in
//       sub_825DEC08), so we MUST only zero this + 0x30C inside sub_825E2F18 and restore it before return.
//   - Savannah Safari (0x18): {Kasumi (5), Kokoro (10), Lei Fang (12), Brad Wong (19), Hitomi (21)}
//       sub_826B5308 writes *(u32*)(this + 0x2FC) = 1 -> checked in sub_826C2B78 (skips both watering-hole fighters).
//   - Gambler's Paradise (0x11): {Gen Fu (6), Kokoro (10), Lei Fang (12), Brad Wong (19), Hitomi (21)}
//       sub_825B6D48 writes *(u32*)(this + 0xD0) = 1 -> checked in sub_825C9298 (skips both fighters).
//
// On PC we lift each throttle only inside its reflection render pass by temporarily zeroing the flag and restoring
// its exact prior 4 bytes before return, leaving guest .data (0x82B70000..0x835B0000) bit-identical for netplay.

#include <atomic>
#include <cstdint>
#include <cstring>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_water_reflection_pass_scope.h"

extern "C" {
REX_EXTERN(__imp__sub_82616768);
REX_EXTERN(__imp__sub_82629398);
REX_EXTERN(__imp__sub_825E2F18);
REX_EXTERN(__imp__sub_826C2B78);
REX_EXTERN(__imp__sub_825C9298);
}

namespace {

constexpr uint32_t kKyotoDayThrottleAddr = 0x8317061Cu;
constexpr uint32_t kKyotoNightThrottleAddr = 0x831718BCu;
constexpr uint32_t kExperimentalPlaygroundThrottleOffset = 780u;  // +0x30C on stage 0x0A obj (0x834574D0 / 0x834577E0)
constexpr uint32_t kSavannahSafariThrottleOffset = 764u;          // +0x2FC on stage 0x18 obj (0x83516440 / 0x83516750)
constexpr uint32_t kGamblersParadiseThrottleOffset = 208u;        // +0xD0  on stage 0x11 obj (0x8343B7E0 / 0x8343B920)

struct ZeroU32Guard {
  uint8_t* ptr;
  uint32_t saved;
  ZeroU32Guard(uint8_t* base, uint32_t guest_addr)
      : ptr(guest_addr != 0u ? rex::memory::GuestPtr(base, guest_addr) : nullptr), saved(0) {
    if (!ptr) return;
    std::memcpy(&saved, ptr, sizeof saved);
    if (saved != 0) {
      const uint32_t zero = 0;
      std::memcpy(ptr, &zero, sizeof zero);
    }
  }
  ~ZeroU32Guard() {
    if (ptr && saved != 0) std::memcpy(ptr, &saved, sizeof saved);
  }
  ZeroU32Guard(const ZeroU32Guard&) = delete;
  ZeroU32Guard& operator=(const ZeroU32Guard&) = delete;
};

std::atomic<bool> g_logged_day{false};
std::atomic<bool> g_logged_night{false};
std::atomic<bool> g_logged_playground{false};
std::atomic<bool> g_logged_safari{false};
std::atomic<bool> g_logged_gamblers{false};

}  // namespace

REX_HOOK_RAW(sub_82616768) {
  ZeroU32Guard guard(base, kKyotoDayThrottleAddr);
  if (guard.saved != 0 && !g_logged_day.exchange(true, std::memory_order_relaxed)) {
    REXLOG_INFO("[doa4][KYOTO] lifted Kyoto Day canal water-reflection throttle (0x{:08x})", kKyotoDayThrottleAddr);
  }
  doa4::water_reflection_edge::ScopedHiResWaterReflectionPass hires_guard(base);
  __imp__sub_82616768(ctx, base);
}

REX_HOOK_RAW(sub_82629398) {
  ZeroU32Guard guard(base, kKyotoNightThrottleAddr);
  if (guard.saved != 0 && !g_logged_night.exchange(true, std::memory_order_relaxed)) {
    REXLOG_INFO("[doa4][KYOTO] lifted Kyoto Night canal water-reflection throttle (0x{:08x})", kKyotoNightThrottleAddr);
  }
  doa4::water_reflection_edge::ScopedHiResWaterReflectionPass hires_guard(base);
  __imp__sub_82629398(ctx, base);
}

REX_HOOK_RAW(sub_825E2F18) {
  const uint32_t addr = ctx.r3.u32 != 0u ? (ctx.r3.u32 + kExperimentalPlaygroundThrottleOffset) : 0u;
  ZeroU32Guard guard(base, addr);
  if (guard.saved != 0 && !g_logged_playground.exchange(true, std::memory_order_relaxed)) {
    REXLOG_INFO("[doa4][REFL] lifted Experimental Playground reflection throttle (0x{:08x})", addr);
  }
  doa4::water_reflection_edge::ScopedHiResWaterReflectionPass hires_guard(base);
  __imp__sub_825E2F18(ctx, base);
}

REX_HOOK_RAW(sub_826C2B78) {
  const uint32_t addr = ctx.r3.u32 != 0u ? (ctx.r3.u32 + kSavannahSafariThrottleOffset) : 0u;
  ZeroU32Guard guard(base, addr);
  if (guard.saved != 0 && !g_logged_safari.exchange(true, std::memory_order_relaxed)) {
    REXLOG_INFO("[doa4][REFL] lifted Savannah Safari reflection throttle (0x{:08x})", addr);
  }
  doa4::water_reflection_edge::ScopedHiResWaterReflectionPass hires_guard(base);
  __imp__sub_826C2B78(ctx, base);
}

REX_HOOK_RAW(sub_825C9298) {
  const uint32_t addr = ctx.r3.u32 != 0u ? (ctx.r3.u32 + kGamblersParadiseThrottleOffset) : 0u;
  ZeroU32Guard guard(base, addr);
  if (guard.saved != 0 && !g_logged_gamblers.exchange(true, std::memory_order_relaxed)) {
    REXLOG_INFO("[doa4][REFL] lifted Gambler's Paradise reflection throttle (0x{:08x})", addr);
  }
  __imp__sub_825C9298(ctx, base);
}
