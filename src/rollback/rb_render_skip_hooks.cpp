// Rollback pure-render skip hooks & optional per-phase profiler (DOA4_ROLLBACK only).
#include "rollback/rb_render_skip_hooks.h"

#if defined(DOA4_ROLLBACK)

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <mutex>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#include <rex/savestate.h>

#include "net/np_rollback_glue.h"
#include "render/doa4_native_capture.h"
#include "render/doa4_native_driver.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_824F0F78);
REX_EXTERN(__imp__sub_823FBE18);
REX_EXTERN(__imp__sub_82449EA8);
REX_EXTERN(__imp__sub_82308A10);
REX_EXTERN(__imp__sub_82566430);
REX_EXTERN(__imp__sub_82542BF8);
REX_EXTERN(__imp__sub_825413D0);
REX_EXTERN(__imp__sub_82541538);
REX_EXTERN(__imp__sub_82566818);
REX_EXTERN(__imp__sub_82566B80);
REX_EXTERN(__imp__sub_824F0F00);
REX_EXTERN(__imp__sub_82354EB8);
REX_EXTERN(__imp__sub_82354F30);
REX_EXTERN(__imp__sub_824B2DC8);
REX_EXTERN(__imp__sub_824F10D8);
REX_EXTERN(__imp__sub_82732890);
REX_EXTERN(__imp__sub_8277A248);
REX_EXTERN(__imp__sub_8277A308);
REX_EXTERN(__imp__sub_82472ED8);
REX_EXTERN(__imp__sub_82451F20);
REX_EXTERN(__imp__sub_824524A8);
REX_EXTERN(__imp__sub_8245D718);
REX_EXTERN(__imp__sub_824F3E68);
REX_EXTERN(__imp__sub_824F4398);
REX_EXTERN(__imp__sub_82349E50);
REX_EXTERN(__imp__sub_8235A3E8);
REX_EXTERN(__imp__sub_8233A0B8);
REX_EXTERN(__imp__sub_82344940);
REX_EXTERN(sub_827839D8);
REX_EXTERN(sub_82783A70);
}

namespace doa4::rb::render_skip::hooks {
namespace {

struct EnvSkipConfig {
  bool explicit_set = false;
  uint32_t explicit_mask = 0;
};

const EnvSkipConfig& ReadEnvSkipOnce() {
  static const EnvSkipConfig cfg = []() {
    EnvSkipConfig c{};
    const char* env = std::getenv("DOA4_RB_SKIP_RENDER");
    if (env != nullptr && env[0] != '\0') {
      c.explicit_set = true;
      c.explicit_mask = ParseSkipMask(env);
      REXLOG_INFO("[rb] render-skip mask=0x{:03X} (DOA4_RB_SKIP_RENDER={})", c.explicit_mask, env);
    }
    return c;
  }();
  return cfg;
}

std::atomic<int64_t> g_mask_override{-1};  // rung 2's sweep; -1: none

uint32_t ReadSkipMaskNow() {
  if (const int64_t o = g_mask_override.load(std::memory_order_acquire); o >= 0) return static_cast<uint32_t>(o) & kAllBits;
  const EnvSkipConfig& cfg = ReadEnvSkipOnce();
  if (cfg.explicit_set) return cfg.explicit_mask;
  return ResolveSkipMask(nullptr, doa4::np::OnlineRollbackActive());
}

bool ReadProfileOnce() {
  static const bool on = ParseProfileSwitch(std::getenv("DOA4_RB_PROFILE"));
  return on;
}

struct ProfilerState {
  std::mutex mu;
  PhaseProfiler prof;
  uint64_t next_periodic_resim = 500;
};

ProfilerState& Prof() {
  static ProfilerState* s = new ProfilerState;
  return *s;
}

}  // namespace

bool ProfileEnabled() { return ReadProfileOnce(); }
uint32_t ActiveSkipMask() { return ReadSkipMaskNow(); }
void SetMaskOverrideForTest(uint32_t mask) { g_mask_override.store(int64_t(mask), std::memory_order_release); }
void ClearMaskOverrideForTest() { g_mask_override.store(-1, std::memory_order_release); }

bool ShouldSkipNow(uint32_t bit) {
  return ShouldSkip(ReadSkipMaskNow(), bit, rex::savestate::IsGpuDiscardActive());
}

uint64_t NowUs() {
  return static_cast<uint64_t>(
      std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch())
          .count());
}

void RecordPhase(Phase phase, bool is_discard, uint64_t us) {
  if (!ReadProfileOnce()) return;
  std::string periodic_line;
  {
    std::lock_guard<std::mutex> lk(Prof().mu);
    Prof().prof.Record(phase, is_discard, us);
    if (is_discard && phase == Phase::kFrameTotal) {
      const uint64_t n = Prof().prof.Frames(true);
      if (n >= Prof().next_periodic_resim) {
        Prof().next_periodic_resim = n + 500;
        periodic_line = Prof().prof.FormatLine(true, ReadSkipMaskNow());
      }
    }
  }
  if (!periodic_line.empty()) {
    REXLOG_INFO("{}", periodic_line);
  }
}

void LogSummary() {
  if (!ReadProfileOnce()) return;
  std::string resim_line;
  std::string live_line;
  {
    std::lock_guard<std::mutex> lk(Prof().mu);
    const uint32_t mask = ReadSkipMaskNow();
    if (Prof().prof.Frames(true) > 0) {
      resim_line = Prof().prof.FormatLine(true, mask);
    }
    if (Prof().prof.Frames(false) > 0) {
      live_line = Prof().prof.FormatLine(false, mask);
    }
  }
  if (!resim_line.empty()) REXLOG_INFO("{}", resim_line);
  if (!live_line.empty()) REXLOG_INFO("{}", live_line);
}

namespace {
thread_local uint64_t t_section_t0 = 0;  // 0: no section timed
thread_local uint64_t t_section_paused = 0;
}  // namespace

void SectionBegin() {
  t_section_t0 = ReadProfileOnce() ? NowUs() : 0u;
  t_section_paused = 0;
}

void SectionPause(uint64_t us) { t_section_paused += us; }

void SectionEnd(int lane) {
  if (t_section_t0 == 0u) return;
  const uint64_t us = NowUs() - t_section_t0;
  t_section_t0 = 0;
  RecordPhase(lane == 0 ? Phase::kLaneA : lane == 1 ? Phase::kLaneB : Phase::kFreeWorkers,
              rex::savestate::IsGpuDiscardActive(), us > t_section_paused ? us - t_section_paused : 0u);
}

ScopedPhase::ScopedPhase(Phase p, bool discard)
    : phase(p), active(ReadProfileOnce()), is_discard(discard), t0(active ? NowUs() : 0u) {}

ScopedPhase::~ScopedPhase() {
  if (active) {
    RecordPhase(phase, is_discard, NowUs() - t0);
  }
}

}  // namespace doa4::rb::render_skip::hooks

namespace {
namespace rsh = doa4::rb::render_skip::hooks;
namespace rs = doa4::rb::render_skip;

// sub_82354F30 clears 6 consecutive u32s at 0x8302BB54..0x8302BB68 after calling sub_82733A90().
constexpr uint32_t kFighterFxClearAddr = 0x8302BB54u;
constexpr uint32_t kFighterFxClearBytes = 24u;

// sub_824F10D8 resets draw-list container 0x8357D1F8 via sub_827839D8 / sub_82783A70 by flag 0x830C9C8E.
constexpr uint32_t kDrawListAddr = 0x8357D1F8u;
constexpr uint32_t kDrawListModeFlagAddr = 0x830C9C8Eu;

// sub_8245D718 decrements fade counter 0x830C5C44 when 0x8357A148 != 0 && 0x82FCCC3F == 0.
constexpr uint32_t kFrameActiveWordAddr = 0x8357A148u;
constexpr uint32_t kPauseByteAddr = 0x82FCCC3Fu;
constexpr uint32_t kFilterFadeCounterAddr = 0x830C5C44u;
}  // namespace

// Profile-only hook on gfx_BeginFrameTargets (not skipped because it manages tiling state).
REX_HOOK_RAW(sub_824F0F78) {
  rsh::ScopedPhase prof(rs::Phase::kBeginTargets, rex::savestate::IsGpuDiscardActive());
  if (doa4::native_render::ActiveNativeDriver() != nullptr) {
    doa4::native_render::CaptureBeginFrame(base);
  }
  __imp__sub_824F0F78(ctx, base);
}

// Profile-only hooks for remaining game_UpdateFrame callees (zero cost when DOA4_RB_PROFILE=0).
REX_HOOK_RAW(sub_823FBE18) {
  rsh::ScopedPhase prof(rs::Phase::kResNet, rex::savestate::IsGpuDiscardActive());
  __imp__sub_823FBE18(ctx, base);
}
// sub_823EACB8 is hooked (with ScopedPhase kResNet) in retail/rpo_match_hooks.cpp.
REX_HOOK_RAW(sub_82449EA8) {
  rsh::ScopedPhase prof(rs::Phase::kResNet, rex::savestate::IsGpuDiscardActive());
  __imp__sub_82449EA8(ctx, base);
}
REX_HOOK_RAW(sub_82308A10) {
  rsh::ScopedPhase prof(rs::Phase::kResNet, rex::savestate::IsGpuDiscardActive());
  __imp__sub_82308A10(ctx, base);
}
REX_HOOK_RAW(sub_82566430) {
  rsh::ScopedPhase prof(rs::Phase::kStageBegin, rex::savestate::IsGpuDiscardActive());
  __imp__sub_82566430(ctx, base);
}
REX_HOOK_RAW(sub_82542BF8) {
  rsh::ScopedPhase prof(rs::Phase::kSound, rex::savestate::IsGpuDiscardActive());
  __imp__sub_82542BF8(ctx, base);
}
REX_HOOK_RAW(sub_825413D0) {
  rsh::ScopedPhase prof(rs::Phase::kSound, rex::savestate::IsGpuDiscardActive());
  __imp__sub_825413D0(ctx, base);
}
REX_HOOK_RAW(sub_82541538) {
  rsh::ScopedPhase prof(rs::Phase::kSound, rex::savestate::IsGpuDiscardActive());
  __imp__sub_82541538(ctx, base);
}
REX_HOOK_RAW(sub_82566818) {
  rsh::ScopedPhase prof(rs::Phase::kStageCallback, rex::savestate::IsGpuDiscardActive());
  __imp__sub_82566818(ctx, base);
}
REX_HOOK_RAW(sub_824F0F00) {
  rsh::ScopedPhase prof(rs::Phase::kBeginTile, rex::savestate::IsGpuDiscardActive());
  __imp__sub_824F0F00(ctx, base);
}
REX_HOOK_RAW(sub_824B2DC8) {
  rsh::ScopedPhase prof(rs::Phase::kLobbyActors, rex::savestate::IsGpuDiscardActive());
  __imp__sub_824B2DC8(ctx, base);
}
REX_HOOK_RAW(sub_82732890) {
  rsh::ScopedPhase prof(rs::Phase::kVsmCommit, rex::savestate::IsGpuDiscardActive());
  __imp__sub_82732890(ctx, base);
}
REX_HOOK_RAW(sub_8277A248) {
  rsh::ScopedPhase prof(rs::Phase::kEndTile, rex::savestate::IsGpuDiscardActive());
  __imp__sub_8277A248(ctx, base);
}
REX_HOOK_RAW(sub_8277A308) {
  rsh::ScopedPhase prof(rs::Phase::kEndTile, rex::savestate::IsGpuDiscardActive());
  __imp__sub_8277A308(ctx, base);
}

// Stage pre-draw / shadow / reflection setup (sub_82566B80).
REX_HOOK_RAW(sub_82566B80) {
  const bool discard = rex::savestate::IsGpuDiscardActive();
  rsh::ScopedPhase prof(rs::Phase::kStagePreDraw, discard);
  if (rs::ShouldSkip(rsh::ActiveSkipMask(), rs::kStagePreDraw, discard)) return;
  __imp__sub_82566B80(ctx, base);
}

// Fighter model 3-pass draw submission for all fighters (up to 4 in Tag Mode).
REX_HOOK_RAW(sub_82354EB8) {
  const bool discard = rex::savestate::IsGpuDiscardActive();
  rsh::ScopedPhase prof(rs::Phase::kFighterDraw, discard);
  if (rs::ShouldSkip(rsh::ActiveSkipMask(), rs::kFighterDraw, discard)) return;
  __imp__sub_82354EB8(ctx, base);
}

// Fighter effect/post-draw cleanup: skips sub_82733A90 draw, preserves zeroing 0x8302BB54..68.
REX_HOOK_RAW(sub_82354F30) {
  const bool discard = rex::savestate::IsGpuDiscardActive();
  rsh::ScopedPhase prof(rs::Phase::kFighterFxDraw, discard);
  if (rs::ShouldSkip(rsh::ActiveSkipMask(), rs::kFighterFxDraw, discard)) {
    DOA4_RB_ANNOUNCE(base + kFighterFxClearAddr, kFighterFxClearBytes);
    std::memset(base + kFighterFxClearAddr, 0, kFighterFxClearBytes);
    return;
  }
  __imp__sub_82354F30(ctx, base);
}

// Queued draw-list sort & flush: skips transform, 6 introsorts, and sub_82783BA8 draw execution,
// while running the lightweight draw-list pointer reset (sub_827839D8 / sub_82783A70).
REX_HOOK_RAW(sub_824F10D8) {
  const bool discard = rex::savestate::IsGpuDiscardActive();
  rsh::ScopedPhase prof(rs::Phase::kFlushDrawList, discard);
  if (rs::ShouldSkip(rsh::ActiveSkipMask(), rs::kFlushDrawList, discard)) {
    const uint64_t saved_lr = ctx.lr;
    const uint64_t saved_r3 = ctx.r3.u64;
    ctx.r3.u64 = kDrawListAddr;
    if (base[kDrawListModeFlagAddr] == 0u) {
      sub_827839D8(ctx, base);
    } else {
      sub_82783A70(ctx, base);
    }
    ctx.r3.u64 = saved_r3;
    ctx.lr = saved_lr;
    return;
  }
  __imp__sub_824F10D8(ctx, base);
}

// Post-processing chain: bloom blur, filters, EDRAM resolves (pure graphics).
REX_HOOK_RAW(sub_82472ED8) {
  const bool discard = rex::savestate::IsGpuDiscardActive();
  rsh::ScopedPhase prof(rs::Phase::kPostProcess, discard);
  if (rs::ShouldSkip(rsh::ActiveSkipMask(), rs::kPostProcess, discard)) return;
  __imp__sub_82472ED8(ctx, base);
}

REX_HOOK_RAW(sub_82451F20) {
  const bool discard = rex::savestate::IsGpuDiscardActive();
  rsh::ScopedPhase prof(rs::Phase::kPostProcess, discard);
  if (rs::ShouldSkip(rsh::ActiveSkipMask(), rs::kPostProcess, discard)) return;
  auto* const native_drv = doa4::native_render::ActiveNativeDriver();
  const bool suppress_dof =
      !discard && native_drv != nullptr && !native_drv->IsGpuDiscardActive() &&
      !doa4::native_render::CaptureGetLowSpecOptions().dof;
  {
    doa4::native_render::ScopedCaptureSuppress suppress(suppress_dof, true);
    __imp__sub_82451F20(ctx, base);
  }
  if (suppress_dof) {
    doa4::native_render::CaptureEnsurePostDofTargetPopulated(base);
  }
}

REX_HOOK_RAW(sub_824524A8) {
  const bool discard = rex::savestate::IsGpuDiscardActive();
  rsh::ScopedPhase prof(rs::Phase::kPostProcess, discard);
  if (rs::ShouldSkip(rsh::ActiveSkipMask(), rs::kPostProcess, discard)) return;
  if (!discard && doa4::native_render::ActiveNativeDriver() != nullptr) {
    doa4::native_render::CapturePhotoFocusDepthReadback(base);
  }
  __imp__sub_824524A8(ctx, base);
}

REX_HOOK_RAW(sub_8245D718) {
  const bool discard = rex::savestate::IsGpuDiscardActive();
  rsh::ScopedPhase prof(rs::Phase::kPostProcess, discard);
  if (rs::ShouldSkip(rsh::ActiveSkipMask(), rs::kPostProcess, discard)) {
    // Preserve the per-frame filter fade counter decrement so fade state never lags across rollbacks.
    if (rex::memory::load_and_swap<uint32_t>(base + kFrameActiveWordAddr) != 0u && base[kPauseByteAddr] == 0u) {
      const uint32_t fade = rex::memory::load_and_swap<uint32_t>(base + kFilterFadeCounterAddr);
      if (fade != 0u) {
        DOA4_RB_ANNOUNCE(base + kFilterFadeCounterAddr, 4);
        rex::memory::store_and_swap<uint32_t>(base + kFilterFadeCounterAddr, fade - 1u);
      }
    }
    return;
  }
  __imp__sub_8245D718(ctx, base);
}

REX_HOOK_RAW(sub_824F3E68) {
  const bool discard = rex::savestate::IsGpuDiscardActive();
  rsh::ScopedPhase prof(rs::Phase::kPostProcess, discard);
  if (rs::ShouldSkip(rsh::ActiveSkipMask(), rs::kPostProcess, discard)) return;
  __imp__sub_824F3E68(ctx, base);
}

// Profile-only hook on frame present/swap/counter (sub_824F4398).
REX_HOOK_RAW(sub_824F4398) {
  rsh::ScopedPhase prof(rs::Phase::kFramePresent, rex::savestate::IsGpuDiscardActive());
  __imp__sub_824F4398(ctx, base);
}

// Worker-thread fighter model pass parts draw (sub_82349E50, called by 4 fighter-model workers).
// Queue draining in worker_DrainFighterModelJobQueue (0x8234A038) still runs untouched.
REX_HOOK_RAW(sub_82349E50) {
  rsh::ScopedPhase prof(rs::Phase::kWorkerModelStep, rex::savestate::IsGpuDiscardActive());
  if (rsh::ShouldSkipNow(rs::kWorkerFighterModel)) return;
  __imp__sub_82349E50(ctx, base);
}

// Worker-thread cloth GPU vertex-buffer write (sub_8235A3E8, called by 5 cloth workers).
// Cloth physics step (sub_82357438) still runs so hair/cloth stays continuous across rollbacks.
REX_HOOK_RAW(sub_8235A3E8) {
  rsh::ScopedPhase prof(rs::Phase::kWorkerClothWrite, rex::savestate::IsGpuDiscardActive());
  if (rsh::ShouldSkipNow(rs::kWorkerClothVb)) return;
  __imp__sub_8235A3E8(ctx, base);
}

// Profile only: normals of the meshes that chains, sheets and springs have bent (gfx_RecomputePartNormals). Never skip
// it: the 2026-12-26 Tag sweep still had other .data after 8 re-simulated frames in half of the windows.
REX_HOOK_RAW(sub_8233A0B8) {
  rsh::ScopedPhase prof(rs::Phase::kWorkerNormals, rex::savestate::IsGpuDiscardActive());
  __imp__sub_8233A0B8(ctx, base);
}

// Profile only: vertex positions copied between meshes of a model (gfx_CopyMeshVertexPositions).
REX_HOOK_RAW(sub_82344940) {
  rsh::ScopedPhase prof(rs::Phase::kWorkerVertexCopy, rex::savestate::IsGpuDiscardActive());
  __imp__sub_82344940(ctx, base);
}

#endif  // defined(DOA4_ROLLBACK)
