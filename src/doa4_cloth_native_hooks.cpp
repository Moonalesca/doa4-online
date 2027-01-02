// Native cloth-collision functions (0.4.28): the hooks. The functions, and why their bits equal the recompiled ones, are in
// doa4_cloth_native.h.
//
// Environment, read once at start:
//   DOA4_NATIVE_CLOTH         unset or 1: all on; 0: all off (the recompiled functions); 0x<mask>: only the functions whose bit
//                             is set (kCylinderHit ... below), to find the one at fault
//   DOA4_NATIVE_CLOTH_VERIFY  1: a test run. Each call runs the native function, puts guest memory back, runs the recompiled
//                             one and compares r3, the 16 bytes of the result and the dead stack under r1. A difference is an
//                             error line; the recompiled result is the one that stays.
//
// What a caller can see of a call: r3, the result vector in memory, and nothing else. The recompiled functions also leave
// values in other registers (v14-v31 among them: this title's leaf functions do not save those); a liveness pass over the
// generated text found no caller, or caller's caller, that reads one after the call.

#include <simde/x86/sse4.1.h>

#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string_view>
#include <vector>

#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_cloth_native.h"
#include "doa4_fpu_mode.h"
#if defined(DOA4_ROLLBACK)
#include <rex/savestate.h>
#endif

REX_EXTERN(__imp__sub_82361E58);
REX_EXTERN(__imp__sub_82366CC0);
REX_EXTERN(__imp__sub_82364700);
REX_EXTERN(__imp__sub_8235D4A0);
REX_EXTERN(__imp__sub_82358698);
// What the particle loop calls: the hooks below for the first two, the recompiled functions for the rest.
REX_EXTERN(sub_82361E58);
REX_EXTERN(sub_82366CC0);
REX_EXTERN(sub_82364CC0);
REX_EXTERN(sub_8235E2E8);
REX_EXTERN(sub_82366908);
REX_EXTERN(sub_82366AE0);
REX_EXTERN(sub_82366FA0);
REX_EXTERN(sub_82367228);

namespace {
namespace cn = doa4::cloth_native;

enum Function : uint32_t { kCylinderHit, kSphereSweep, kEllipsoidOverlap, kCylinderOverlap, kParticles, kFunctions };
constexpr uint32_t kAllBits = (1u << kFunctions) - 1;

uint32_t ReadMask() {
  const char* text = std::getenv("DOA4_NATIVE_CLOTH");
  if (!text || !*text) return kAllBits;
  const std::string_view v(text);
  if (v.starts_with("0x") || v.starts_with("0X")) return static_cast<uint32_t>(std::strtoul(text, nullptr, 16)) & kAllBits;
  return v == "0" ? 0 : kAllBits;
}
bool ReadVerify() {
  const char* text = std::getenv("DOA4_NATIVE_CLOTH_VERIFY");
  return text && std::string_view(text) == "1";
}
const uint32_t g_mask = ReadMask();
const bool g_verify = ReadVerify();

// Runs another guest function for the particle loop. Fast-paths the two already-native colliders (0x82361E58 and
// 0x82366CC0) inline — `out` lies on the particle loop's guest stack frame (Mode-2 stack-exempt) and flush mode is
// already set by Run / NativeParticles — avoiding ~80M indirect guest transitions and redundant SetFlushMode calls.
struct CallGuest {
  PPCContext& ctx;
  uint8_t* base;
  [[gnu::noinline]] int call_slow(uint32_t function, uint32_t r3, uint32_t r4, cn::Vec v1, cn::Vec v2) {
    ctx.r3.u64 = r3;
    ctx.r4.u64 = r4;
    simde_mm_store_ps(ctx.v1.f32, v1);
    simde_mm_store_ps(ctx.v2.f32, v2);
    switch (function) {
      case 0x82361E58u: sub_82361E58(ctx, base); break;
      case 0x82366CC0u: sub_82366CC0(ctx, base); break;
      case 0x82364CC0u: sub_82364CC0(ctx, base); break;
      case 0x8235E2E8u: sub_8235E2E8(ctx, base); break;
      case 0x82366908u: sub_82366908(ctx, base); break;
      case 0x82366AE0u: sub_82366AE0(ctx, base); break;
      case 0x82366FA0u: sub_82366FA0(ctx, base); break;
      default: sub_82367228(ctx, base); break;
    }
    ctx.fpscr.SetFlushMode(ctx.vscr.nj);
    return static_cast<int>(ctx.r3.u32);
  }
  __attribute__((always_inline)) int operator()(uint32_t function, uint32_t r3, uint32_t r4, cn::Vec v1, cn::Vec v2) {
    if (__builtin_expect(!g_verify, 1)) {
      if (function == 0x82361E58u && cn::ShouldUseNative(g_mask, kCylinderHit, doa4::fpu_mode::IsExact())) {
        const int res = cn::ColliderUnitCylinderHit(base, ctx.r1.u32, r3, r4, v1, v2);
        if (__builtin_expect(res != cn::kRunOriginal, 1)) return res;
      } else if (function == 0x82366CC0u && cn::ShouldUseNative(g_mask, kSphereSweep, doa4::fpu_mode::IsExact())) {
        const int res = cn::ColliderUnitSphereSweep(base, ctx.r1.u32, r3, r4, v1, v2);
        if (__builtin_expect(res != cn::kRunOriginal, 1)) return res;
      }
    }
    return call_slow(function, r3, r4, v1, v2);
  }
};

#if defined(DOA4_ROLLBACK)
inline void RbCheckAligned16(const uint8_t* base, uint32_t addr) {
  if (__builtin_expect((base - 0x100000)[addr >> 12] != 0, 0)) {
    rex_savestate_miss(addr, 16u);
  }
}
inline void RbCheckPages(const uint8_t* base, uint32_t addr, uint32_t len) {
  if (len == 0) return;
  const uint8_t* map = base - 0x100000;
  const uint32_t first = addr >> 12;
  const uint32_t last = (addr + len - 1u) >> 12;
  for (uint32_t p = first; p <= last; ++p) {
    if (__builtin_expect(map[p] != 0, 0)) {
      rex_savestate_miss(p << 12, 1u);
    }
  }
}
#endif

[[gnu::noinline]] int NativeParticles(PPCContext& ctx, uint8_t* base) {
  cn::SavedRegisters saved;
  const PPCRegister* const kept[7] = {&ctx.r25, &ctx.r26, &ctx.r27, &ctx.r28, &ctx.r29, &ctx.r30, &ctx.r31};
  for (int i = 0; i < 7; ++i) saved.r25_r31[i] = kept[i]->u64;
  saved.f30 = ctx.f30.u64;
  saved.f31 = ctx.f31.u64;
  saved.lr = static_cast<uint32_t>(ctx.lr);
  // The callees see the original's frame. They and the loop keep every register the guest's convention keeps.
  const uint32_t r1 = ctx.r1.u32, cloth = ctx.r3.u32;
#if defined(DOA4_ROLLBACK)
  if ((r1 & 15u) == 0) {
    const uint32_t count = cn::LoadU32(base, cn::LoadU32(base, cloth + 36u) + 36u);
    const uint32_t particles = cn::LoadU32(base, cloth + 40u);
    if (count > 0) RbCheckPages(base, particles, count * 128u);
  }
#endif
  ctx.r1.u32 = r1 - cn::kParticlesFrame;
  const int result = cn::CollideParticles(base, r1, cloth, saved, CallGuest{ctx, base});
  ctx.r1.u32 = r1;
  ctx.r3.u64 = cloth;  // for the original, when it has to run; nothing reads r3 after this function
  return result;
}

// Not inlined, so no float operation of the body can move above the MXCSR write in Run.
template <Function F>
[[gnu::noinline]] int Native(const PPCContext& ctx, uint8_t* base) {
  const uint32_t r1 = ctx.r1.u32, r3 = ctx.r3.u32, r4 = ctx.r4.u32;
  if constexpr (F == kCylinderHit)
    return cn::ColliderUnitCylinderHit(base, r1, r3, r4, simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v2.f32));
  else if constexpr (F == kSphereSweep)
    return cn::ColliderUnitSphereSweep(base, r1, r3, r4, simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v2.f32));
  else if constexpr (F == kEllipsoidOverlap)
    return cn::TriangleEllipsoidOverlap(base, r1, r3, r4);
  else
    return cn::TriangleCylinderOverlap(base, r1, r3, r4, ctx.r30.u64, ctx.r31.u64);
}

struct Counts {
  std::atomic<uint64_t> calls{0}, original{0}, different{0};
};
Counts g_counts[kFunctions];

[[gnu::noinline]] void Verify(Function f, uint32_t address, int (*native)(const PPCContext&, uint8_t*), PPCFunc* original,
                              PPCContext& ctx, uint8_t* base) {
  constexpr uint32_t kStack = 1152;  // more than the largest frame (1120)
  uint8_t before[kStack], after[kStack], out_before[16], out_after[16];
  uint8_t* const stack = cn::At(base, ctx.r1.u32 - kStack);
  uint8_t* const out = f == kCylinderHit || f == kSphereSweep ? cn::At(base, ctx.r4.u32 & ~15u) : nullptr;
  const uint32_t r3 = ctx.r3.u32, r4 = ctx.r4.u32;
  std::memcpy(before, stack, kStack);
  if (out) std::memcpy(out_before, out, 16);
  ctx.fpscr.SetFlushMode(ctx.vscr.nj);
  const int got = native(ctx, base);
  std::memcpy(after, stack, kStack);
  std::memcpy(stack, before, kStack);
  if (out) {
    std::memcpy(out_after, out, 16);
    std::memcpy(out, out_before, 16);
  }
  original(ctx, base);

  Counts& n = g_counts[f];
  const uint64_t calls = n.calls.fetch_add(1, std::memory_order_relaxed) + 1;
  if (got == cn::kRunOriginal) {
    n.original.fetch_add(1, std::memory_order_relaxed);
  } else {
    const bool same_out = !out || std::memcmp(out, out_after, 16) == 0;
    if (static_cast<uint32_t>(got) != ctx.r3.u32 || !same_out || std::memcmp(stack, after, kStack) != 0) {
      uint32_t at = 0;
      while (at < kStack && stack[at] == after[at]) ++at;
      if (n.different.fetch_add(1, std::memory_order_relaxed) < 20)
        REXLOG_ERROR("[doa4][CPU] native cloth: sub_{:08X} differs: r3 {} (recompiled {}), result {}, stack from r1{:+d}; "
                     "arguments r3 {:08X} r4 {:08X}",
                     address, got, ctx.r3.u32, same_out ? "equal" : "different", static_cast<int>(at) - static_cast<int>(kStack),
                     r3, r4);
    }
  }
  if ((calls & (calls - 1)) == 0 || calls % 1000000 == 0)
    REXLOG_INFO("[doa4][CPU] native cloth: sub_{:08X} verified {} calls, {} left to the original, {} different", address, calls,
                n.original.load(std::memory_order_relaxed), n.different.load(std::memory_order_relaxed));
}

// The same for the particle loop, whose results are the particles and the stack under the frames of its callees too.
[[gnu::noinline]] void VerifyParticles(PPCContext& ctx, uint8_t* base) {
  constexpr uint32_t kStack = cn::kParticlesFrame + 1152;
  thread_local std::vector<uint8_t> before, after;
  const uint32_t r1 = ctx.r1.u32, cloth = ctx.r3.u32;
  const uint32_t size = 128 * cn::LoadU32(base, cn::LoadU32(base, cloth + 36) + 36);
  uint8_t* const stack = cn::At(base, r1 - kStack);
  uint8_t* const particles = cn::At(base, cn::LoadU32(base, cloth + 40));
  before.assign(stack, stack + kStack);
  before.insert(before.end(), particles, particles + size);
  ctx.fpscr.SetFlushMode(ctx.vscr.nj);
  const int got = NativeParticles(ctx, base);
  after.assign(stack, stack + kStack);
  after.insert(after.end(), particles, particles + size);
  std::memcpy(stack, before.data(), kStack);
  std::memcpy(particles, before.data() + kStack, size);
  __imp__sub_82358698(ctx, base);

  Counts& n = g_counts[kParticles];
  const uint64_t calls = n.calls.fetch_add(1, std::memory_order_relaxed) + 1;
  if (got == cn::kRunOriginal) {
    n.original.fetch_add(1, std::memory_order_relaxed);
  } else {
    const bool same_stack = std::memcmp(stack, after.data(), kStack) == 0;
    const bool same_particles = std::memcmp(particles, after.data() + kStack, size) == 0;
    if ((!same_stack || !same_particles) && n.different.fetch_add(1, std::memory_order_relaxed) < 20)
      REXLOG_ERROR("[doa4][CPU] native cloth: sub_82358698 differs: particles {}, stack {}; cloth {:08X}, {} bytes of particles",
                   same_particles ? "equal" : "different", same_stack ? "equal" : "different", cloth, size);
  }
  if ((calls & (calls - 1)) == 0 || calls % 100000 == 0)
    REXLOG_INFO("[doa4][CPU] native cloth: sub_82358698 verified {} calls, {} left to the original, {} different", calls,
                n.original.load(std::memory_order_relaxed), n.different.load(std::memory_order_relaxed));
}

template <Function F, uint32_t Address>
inline void Run(PPCFunc* original, PPCContext& ctx, uint8_t* base) {
  if (!cn::ShouldUseNative(g_mask, F, doa4::fpu_mode::IsExact())) return original(ctx, base);
  if (g_verify) [[unlikely]] return Verify(F, Address, &Native<F>, original, ctx, base);
#if defined(DOA4_ROLLBACK)
  if constexpr (F == kCylinderHit || F == kSphereSweep) {
    if ((ctx.r1.u32 & 15u) == 0) RbCheckAligned16(base, ctx.r4.u32 & ~15u);
  }
#endif
  ctx.fpscr.SetFlushMode(ctx.vscr.nj);
  const int result = Native<F>(ctx, base);
  if (result == cn::kRunOriginal) [[unlikely]] return original(ctx, base);
  ctx.r3.u64 = static_cast<uint64_t>(result);
}
}  // namespace

// One line in the log says what this run uses.
extern "C" void doa4_cloth_native_log() {
  REXLOG_INFO("[doa4][CPU] native cloth: mask {:#x} of {:#x}{}", g_mask, kAllBits, g_verify ? ", verifying each call" : "");
}

REX_HOOK_RAW(sub_82361E58) { Run<kCylinderHit, 0x82361E58>(&__imp__sub_82361E58, ctx, base); }
REX_HOOK_RAW(sub_82366CC0) { Run<kSphereSweep, 0x82366CC0>(&__imp__sub_82366CC0, ctx, base); }
REX_HOOK_RAW(sub_82364700) { Run<kEllipsoidOverlap, 0x82364700>(&__imp__sub_82364700, ctx, base); }
REX_HOOK_RAW(sub_8235D4A0) { Run<kCylinderOverlap, 0x8235D4A0>(&__imp__sub_8235D4A0, ctx, base); }
REX_HOOK_RAW(sub_82358698) {
  if (!cn::ShouldUseNative(g_mask, kParticles, doa4::fpu_mode::IsExact())) return __imp__sub_82358698(ctx, base);
  if (g_verify) [[unlikely]] return VerifyParticles(ctx, base);
  ctx.fpscr.SetFlushMode(ctx.vscr.nj);
  if (NativeParticles(ctx, base) == cn::kRunOriginal) [[unlikely]] __imp__sub_82358698(ctx, base);
}
