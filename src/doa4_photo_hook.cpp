// Full-quality copies of in-game snapshots: the guest-swap hook.
//
// sub_8275AEE0 is the game's wrapper around VdSwap (its VdSwap call is
// unconditional; VdSwap itself is a strong SDK export and cannot be
// overridden). The hook reads the game's snapshot state before the swap is
// issued, issues it, and hands the state to the SnapshotWatcher, which acts on
// the swap that presents a finished in-game photo.
//
// sub_823078C8 is the game's photo compressor, called only by the snapshot
// save menu (sub_82535150, its save state) when the player saves the photo to
// the Album; after it runs, the watcher writes the held full-quality copy.

#include <atomic>
#include <cstdint>

#include <rex/cvar.h>
#include <rex/graphics/command_processor.h>
#include <rex/hook.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>

#include "generated/default/dead_or_alive_4_init.h"

#include "doa4_intro_skip.h"
#include "doa4_lagtrace.h"
#include "doa4_photo.h"
#include "doa4_photo_hook.h"
#include "doa4_photo_watch.h"
#include "net/np_det.h"

namespace {
std::atomic<doa4::photo::SnapshotWatcher*> g_watcher{nullptr};
std::atomic<rex::graphics::CommandProcessor*> g_readback_cp{nullptr};
std::atomic<bool> g_readback_active{false};
}  // namespace

namespace doa4::photo {
void InstallSnapshotWatcher(SnapshotWatcher* watcher) {
  g_watcher.store(watcher, std::memory_order_release);
}
void InstallReadbackCommandProcessor(rex::graphics::CommandProcessor* cp, bool enabled) {
  g_readback_cp.store(enabled ? cp : nullptr, std::memory_order_release);
  if (!enabled || !cp) g_readback_active.store(false, std::memory_order_relaxed);
}
}  // namespace doa4::photo

extern "C" {
REX_EXTERN(__imp__sub_8275AEE0);
REX_EXTERN(__imp__sub_823078C8);
}

REX_HOOK_RAW(sub_8275AEE0) {
  if (doa4::lagtrace::On()) doa4::lagtrace::OnSwapCall();  // the latency trace (doa4_lagtrace.h): the guest swap
  // Netplay (keepalive fix): in a session the D3D kick thread's timeout re-present returns at once (false offline).
  if (doa4::np::det::SkipKeepAliveSwap(uint32_t(ctx.lr))) return;
  const uint32_t state =
      rex::memory::load_and_swap<uint32_t>(base + doa4::photo::kSnapshotStateAddress);
  // Enable readback_resolve="some" only while the game's snapshot capture is active (state != 0),
  // posted onto the GPU command processor thread so the string cvar is never mutated cross-thread.
  if (auto* cp = g_readback_cp.load(std::memory_order_acquire)) {
    const bool want = state != 0;
    if (want != g_readback_active.load(std::memory_order_relaxed) &&
        g_readback_active.exchange(want, std::memory_order_acq_rel) != want) {
      const char* mode = want ? "some" : "none";
      cp->CallInThread([mode] { rex::cvar::SetFlagByName("readback_resolve", mode); });
    }
  }
  __imp__sub_8275AEE0(ctx, base);
  doa4::intro_skip::CountSwap();  // the movie log's swap clock (doa4_intro_skip.h), host-only
  if (doa4::lagtrace::On()) doa4::lagtrace::OnSwapReturn();
  if (auto* watcher = g_watcher.load(std::memory_order_acquire)) watcher->OnSwap(state);
}

REX_HOOK_RAW(sub_823078C8) {
  __imp__sub_823078C8(ctx, base);
  if (auto* watcher = g_watcher.load(std::memory_order_acquire)) watcher->OnAlbumSave();
}
