// Render-only cosmetic hook for Savannah Safari (Stage 0x18) buffalo stampede dust clouds
// (sub_826BF5D0 / gfx_DrawTimedSpriteRecordsStage18).
// See src/doa4_safari_dust_fade.h for the retail bug details and verified addresses.

#include <atomic>
#include <cstdint>

#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_safari_dust_fade.h"
#include "generated/default/dead_or_alive_4_funcs.h"

extern "C" {
REX_EXTERN(__imp__sub_826BF5D0);
}

namespace {

std::atomic<bool> g_logged_first_patch{false};
std::atomic<bool> g_logged_anomaly{false};
std::atomic<bool> g_logged_steady_state{false};
std::atomic<uint64_t> g_draw_calls{0u};
std::atomic<uint64_t> g_total_patched{0u};
std::atomic<uint64_t> g_unexpected_skips{0u};
std::atomic<uint64_t> g_total_mismatches{0u};

}  // namespace

REX_HOOK_RAW(sub_826BF5D0) {
  using namespace doa4::safari_dust_fade;

  const PreDrawSnapshot pre = CapturePreDraw(base);
  __imp__sub_826BF5D0(ctx, base);
  const PatchResult res = PatchEmittedDustQuadsDetailed(base, pre);

  if (res.skip_reason == SkipReason::kStageVariantZero ||
      res.skip_reason == SkipReason::kVisibleCountZero) {
    return;
  }

  const uint64_t draw_num = g_draw_calls.fetch_add(1u, std::memory_order_relaxed) + 1u;
  const uint64_t total_patched =
      g_total_patched.fetch_add(res.patched, std::memory_order_relaxed) + res.patched;
  const uint64_t total_mismatches =
      g_total_mismatches.fetch_add(res.color_mismatch, std::memory_order_relaxed) + res.color_mismatch;

  const bool is_anomaly = (res.skip_reason != SkipReason::kNone) || (res.patched != res.visible_count);
  const uint64_t unexpected_skips =
      is_anomaly ? (g_unexpected_skips.fetch_add(1u, std::memory_order_relaxed) + 1u)
                 : g_unexpected_skips.load(std::memory_order_relaxed);

  if (is_anomaly && !g_logged_anomaly.exchange(true, std::memory_order_relaxed)) {
    REXLOG_WARN(
        "[doa4][SAFARI] eased dust fade skipped/partial draw #{}: reason={} patched={}/{} "
        "mismatches={} alpha={}..{}",
        draw_num, SkipReasonName(res.skip_reason), res.patched, res.visible_count, res.color_mismatch,
        static_cast<unsigned>(res.min_alpha), static_cast<unsigned>(res.max_alpha));
  }

  if (res.patched > 0u && !g_logged_first_patch.exchange(true, std::memory_order_relaxed)) {
    REXLOG_INFO(
        "[doa4][SAFARI] eased dust fade active (first draw: {}/{} quads, alpha {}..{})",
        res.patched, res.visible_count, static_cast<unsigned>(res.min_alpha),
        static_cast<unsigned>(res.max_alpha));
  }

  if (draw_num == 120u && !g_logged_steady_state.exchange(true, std::memory_order_relaxed)) {
    REXLOG_INFO(
        "[doa4][SAFARI] eased dust fade steady-state (120 draws, last: {}/{} quads, "
        "total_patched={}, skips={}, mismatches={}, alpha {}..{})",
        res.patched, res.visible_count, total_patched, unexpected_skips, total_mismatches,
        static_cast<unsigned>(res.min_alpha), static_cast<unsigned>(res.max_alpha));
  }
}
