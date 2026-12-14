// Guest hook for Tritower Heliport (Stage 0x25) rope dangerzone SFX (sub_825FB828).
// See doa4_heliport_danger.h for the race analysis between worker #10 (sub_825FFB30 pass 3)
// and the main thread (stage_RunFrameCallback -> sub_825FFE00 -> sub_825FB828).

#include "doa4_heliport_danger_hooks.h"

#include <atomic>
#include <chrono>
#include <cstdint>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_heliport_danger.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_825FB828);
}

namespace {

namespace hd = doa4::heliport_danger;

constexpr auto kWorkerWaitTimeout = std::chrono::milliseconds(50);

hd::RopeHitRelay g_relay;
std::atomic<uint32_t> g_timeout_logs{0u};

uint32_t ReadBe32(const uint8_t* base, uint32_t addr) noexcept {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

void WriteBe32(uint8_t* base, uint32_t addr, uint32_t val) noexcept {
  rex::memory::store_and_swap<uint32_t>(base + addr, val);
}

}  // namespace

namespace doa4::heliport_danger::hooks {

void OnMidEvent(const uint8_t* base) noexcept {
  if (!base) return;
  const bool active = hd::IsHeliportActive(base[hd::kActiveStageIdxAddr], base[hd::kActiveStageSlotsAddr],
                                           base[hd::kActiveStageSlotsAddr + 1u], base[hd::kStageActiveFlagAddr]);
  if (!active) {
    g_relay.OnMidEvent(false, 0u, 0u);
    return;
  }
  const uint32_t f0 = ReadBe32(base, hd::kRopeHitFlag0Addr);
  const uint32_t f1 = ReadBe32(base, hd::kRopeHitFlag1Addr);
  g_relay.OnMidEvent(true, f0, f1);
}

void OnWorkerPassDone(uint32_t pass) noexcept { g_relay.OnWorkerPassDone(pass); }

void OnWorkersStop() noexcept { g_relay.Stop(); }

}  // namespace doa4::heliport_danger::hooks

REX_HOOK_RAW(sub_825FB828) {
  const hd::Snapshot snap = g_relay.ConsumeBeforeSfx(kWorkerWaitTimeout);
  if (!snap.restore) {
    __imp__sub_825FB828(ctx, base);
    return;
  }
  if (snap.timed_out && g_timeout_logs.fetch_add(1u, std::memory_order_relaxed) < 10u) {
    REXLOG_WARN("[doa4][HELIPORT] rope dangerzone relay waited {} ms for sub_825FFB30(3); restoring flags anyway",
                kWorkerWaitTimeout.count());
  }
  DOA4_RB_ANNOUNCE(base + hd::kRopeHitFlag0Addr, 8u);
  WriteBe32(base, hd::kRopeHitFlag0Addr, snap.flag0);
  WriteBe32(base, hd::kRopeHitFlag1Addr, snap.flag1);
  __imp__sub_825FB828(ctx, base);
  DOA4_RB_ANNOUNCE(base + hd::kRopeHitFlag0Addr, 8u);
  WriteBe32(base, hd::kRopeHitFlag0Addr, 0u);
  WriteBe32(base, hd::kRopeHitFlag1Addr, 0u);
}
