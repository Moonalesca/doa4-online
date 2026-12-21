// Thread-safe runtime bridge between DOA4's 60 Hz sim-frame tap and the ImGui HUD overlay.

#include "doa4_frame_data_runtime.h"

#include <array>
#include <atomic>
#include <mutex>

#include "doa2u_bridge.h"
#include "doa4_sdk.h"
#include "net/np_session.h"
#include "retail/rpo_rollback_runtime.h"

namespace doa4::frame_data::runtime {

namespace {

std::atomic<uint8_t> g_mode{static_cast<uint8_t>(DisplayMode::kOff)};
std::mutex g_tracker_mutex;
Tracker g_tracker;
std::mutex g_snap_mutex;
HudSnapshot g_snapshot{};

}  // namespace

void SetMode(DisplayMode mode) {
  g_mode.store(static_cast<uint8_t>(mode), std::memory_order_release);
  if (mode == DisplayMode::kOff) {
    doa4::frame_data_post_step_hook.store(nullptr, std::memory_order_release);
    Reset();
  } else {
    doa4::frame_data_post_step_hook.store(&OnSimFrame, std::memory_order_release);
  }
}

DisplayMode GetMode() { return static_cast<DisplayMode>(g_mode.load(std::memory_order_acquire)); }

void Reset() {
  {
    std::lock_guard<std::mutex> lk(g_tracker_mutex);
    g_tracker.Reset();
  }
  {
    std::lock_guard<std::mutex> lk(g_snap_mutex);
    g_snapshot = HudSnapshot{};
  }
}

void OnSimFrame(uint8_t* base) {
  if (!base) return;
  if (static_cast<DisplayMode>(g_mode.load(std::memory_order_relaxed)) == DisplayMode::kOff) return;

  // Determine active rollback frame key and resimulation status across both DOA ONLINE (rpo)
  // and Private Match Netplay (np_session).
  int64_t frame_key = -1;
  bool is_resim = false;
  if (doa4::rpo::rollback::Active()) {
    frame_key = doa4::rpo::rollback::CurrentSimTickKey();
    is_resim = doa4::rpo::rollback::ResimActive();
  } else {
    frame_key = doa4::np::CurrentRollbackFrame();
    is_resim = doa4::np::RollbackResimActive();
  }

  // Strictly read-only GuestBytes view (write = nullptr) with per-tick 4 KB page validation
  // so an unmapped hole inside [0x10000000, 0xE0000000) can never fault on Windows or Linux.
  struct PageCacheEntry {
    uint32_t page = 0xFFFFFFFFu;
    bool mapped = false;
  };
  std::array<PageCacheEntry, 16> page_cache{};

  GuestBytes guest{};
  guest.read = [base, &page_cache](uint32_t addr) -> uint8_t {
    const uint32_t page = addr & ~0xFFFu;
    const size_t idx = (page >> 12) & (page_cache.size() - 1u);
    PageCacheEntry& slot = page_cache[idx];
    if (slot.page != page) {
      slot.page = page;
      slot.mapped = doa4::sdk::IsGuestMapped(page, 1u, false);
    }
    return slot.mapped ? base[addr] : uint8_t{0};
  };

  const RawTick tick = ReadRawTick(guest);
  HudSnapshot latest{};
  {
    std::lock_guard<std::mutex> lk(g_tracker_mutex);
    g_tracker.Step(tick, frame_key);
    if (!is_resim) latest = g_tracker.Snapshot();
  }

  if (!is_resim) {
    std::lock_guard<std::mutex> lk(g_snap_mutex);
    g_snapshot = latest;
  }
}

HudSnapshot ReadSnapshot() {
  std::lock_guard<std::mutex> lk(g_snap_mutex);
  return g_snapshot;
}

}  // namespace doa4::frame_data::runtime
