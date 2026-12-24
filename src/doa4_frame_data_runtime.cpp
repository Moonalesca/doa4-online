// Thread-safe runtime bridge between DOA4's 60 Hz sim-frame tap, the local-only 3D light-slot
// tint hook, and the ImGui Frame Data HUD overlay.

#include "doa4_frame_data_runtime.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cstring>
#include <mutex>

#include "doa2u_bridge.h"
#include "doa4_sdk.h"
#include "net/np_session.h"
#include "retail/rpo_rollback_runtime.h"
#include "rollback/rb_announce.h"

namespace doa4::frame_data::runtime {

namespace {

std::atomic<uint8_t> g_mode{static_cast<uint8_t>(DisplayMode::kOff)};
std::atomic<bool> g_tint_enabled{true};
std::atomic<uint8_t> g_char_tint[2] = {0u, 0u};
std::mutex g_tracker_mutex;
Tracker g_tracker;
std::mutex g_snap_mutex;
HudSnapshot g_snapshot{};
std::mutex g_tint_mutex;

void SyncHooks() {
  const bool active = static_cast<DisplayMode>(g_mode.load(std::memory_order_acquire)) !=
                      DisplayMode::kOff;
  const bool tint_on = active && g_tint_enabled.load(std::memory_order_acquire);
  doa4::frame_data_post_step_hook.store(active ? &OnSimFrame : nullptr, std::memory_order_release);
  doa4::frame_data_light_tint_hook.store(tint_on ? &TintLightSlot : nullptr,
                                         std::memory_order_release);
}

uint32_t ReadBe32Raw(const uint8_t* p) {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

void WriteBe32Raw(uint8_t* p, uint32_t v) {
  p[0] = uint8_t((v >> 24) & 0xFFu);
  p[1] = uint8_t((v >> 16) & 0xFFu);
  p[2] = uint8_t((v >> 8) & 0xFFu);
  p[3] = uint8_t(v & 0xFFu);
}

float ReadBeFloatRaw(const uint8_t* p) { return std::bit_cast<float>(ReadBe32Raw(p)); }
void WriteBeFloatRaw(uint8_t* p, float v) { WriteBe32Raw(p, std::bit_cast<uint32_t>(v)); }

void TintRgbAt(uint8_t* slot_bytes, uint32_t off, float mr, float mg, float mb, float ar, float ag,
               float ab) {
  const float r = std::clamp(ReadBeFloatRaw(slot_bytes + off + 0u) * mr + ar, 0.0f, 3.0f);
  const float g = std::clamp(ReadBeFloatRaw(slot_bytes + off + 4u) * mg + ag, 0.0f, 3.0f);
  const float b = std::clamp(ReadBeFloatRaw(slot_bytes + off + 8u) * mb + ab, 0.0f, 3.0f);
  WriteBeFloatRaw(slot_bytes + off + 0u, r);
  WriteBeFloatRaw(slot_bytes + off + 4u, g);
  WriteBeFloatRaw(slot_bytes + off + 8u, b);
}

}  // namespace

void SetMode(DisplayMode mode) {
  g_mode.store(static_cast<uint8_t>(mode), std::memory_order_release);
  SyncHooks();
  if (mode == DisplayMode::kOff) {
    Reset();
  }
}

DisplayMode GetMode() { return static_cast<DisplayMode>(g_mode.load(std::memory_order_acquire)); }

void SetTintEnabled(bool enabled) {
  g_tint_enabled.store(enabled, std::memory_order_release);
  if (!enabled) {
    g_char_tint[0].store(0u, std::memory_order_release);
    g_char_tint[1].store(0u, std::memory_order_release);
  }
  SyncHooks();
}

bool GetTintEnabled() { return g_tint_enabled.load(std::memory_order_acquire); }

void Reset() {
  g_char_tint[0].store(0u, std::memory_order_release);
  g_char_tint[1].store(0u, std::memory_order_release);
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
    if (latest.active && g_tint_enabled.load(std::memory_order_relaxed)) {
      g_char_tint[0].store(static_cast<uint8_t>(latest.fighters[0].char_tint),
                           std::memory_order_release);
      g_char_tint[1].store(static_cast<uint8_t>(latest.fighters[1].char_tint),
                           std::memory_order_release);
    } else {
      g_char_tint[0].store(0u, std::memory_order_release);
      g_char_tint[1].store(0u, std::memory_order_release);
    }
    std::lock_guard<std::mutex> lk(g_snap_mutex);
    g_snapshot = latest;
  }
}

uint32_t TintLightSlot(uint8_t* base, uint32_t fighter_index, uint32_t pass_id,
                       uint32_t orig_light_slot) {
  // Main color pass (1) for active P1/P2 fighters only; never run during rollback resimulation.
  if (!base || pass_id != 1u || fighter_index >= 2u) return orig_light_slot;
  if (!g_tint_enabled.load(std::memory_order_relaxed)) return orig_light_slot;
  if (doa4::rpo::rollback::ResimActive() || doa4::np::RollbackResimActive()) {
    return orig_light_slot;
  }

  const auto tint =
      static_cast<CharacterTint>(g_char_tint[fighter_index].load(std::memory_order_acquire));
  if (tint == CharacterTint::kNone) return orig_light_slot;

  if (!doa4::sdk::IsGuestMapped(kLightPoolHeaderAddr, 16u, false)) return orig_light_slot;
  const uint32_t pool_ptr = ReadBe32Raw(base + kLightPoolHeaderAddr + 0u);
  const uint32_t alloc_cap = ReadBe32Raw(base + kLightPoolHeaderAddr + 4u);
  const uint32_t count = ReadBe32Raw(base + kLightPoolHeaderAddr + 8u);
  const uint32_t cap = ReadBe32Raw(base + kLightPoolHeaderAddr + 12u);
  const uint32_t eff_cap = std::min(alloc_cap, cap);
  // Reserve the last two unused tail slots (eff_cap - 1 for P1, eff_cap - 2 for P2) without
  // touching `count`, `orig_light_slot`, or any netplay-hashed static global in kDataLo..kDataHi.
  if (pool_ptr < 0x10000000u || pool_ptr >= 0xE0000000u || eff_cap < 4u || eff_cap > 64u) {
    return orig_light_slot;
  }
  if (orig_light_slot >= eff_cap || count + 2u > eff_cap) return orig_light_slot;

  const uint32_t tint_slot = eff_cap - 1u - fighter_index;
  const uint32_t pool_bytes = eff_cap * kLightPoolEntrySize;
  if (pool_ptr + pool_bytes < pool_ptr) return orig_light_slot;
  if (!doa4::sdk::IsGuestMapped(pool_ptr, pool_bytes, true)) return orig_light_slot;

  std::lock_guard<std::mutex> lk(g_tint_mutex);
  const uint8_t* src = base + pool_ptr + orig_light_slot * kLightPoolEntrySize;
  uint8_t* dst = base + pool_ptr + tint_slot * kLightPoolEntrySize;
  DOA4_RB_ANNOUNCE(dst, kLightPoolEntrySize);
  std::memcpy(dst, src, kLightPoolEntrySize);

  // Light block layout (384 bytes, verified from gfx_LoadLightRecord 0x8245E9C8 & 0x8276E008):
  //   +0x00: ambient_top RGB, +0x10: ambient_bottom RGB
  //   +0x70..+0xAF: 4 directional light colors (stride 0x10)
  //   +0x100..+0x13F: 4 point light colors (stride 0x10)
  float lm_r = 1.0f, lm_g = 1.0f, lm_b = 1.0f;
  float am_r = 1.0f, am_g = 1.0f, am_b = 1.0f;
  float aa_r = 0.0f, aa_g = 0.0f, aa_b = 0.0f;
  if (tint == CharacterTint::kBlue) {
    // Tekken Blue: actionable / plus frames
    lm_r = 0.42f;
    lm_g = 0.78f;
    lm_b = 1.40f;
    am_r = 0.35f;
    am_g = 0.65f;
    am_b = 1.25f;
    aa_r = 0.04f;
    aa_g = 0.24f;
    aa_b = 0.60f;
  } else {
    // Tekken Red: recovering / minus frames / stunned
    lm_r = 1.40f;
    lm_g = 0.40f;
    lm_b = 0.40f;
    am_r = 1.25f;
    am_g = 0.35f;
    am_b = 0.35f;
    aa_r = 0.56f;
    aa_g = 0.05f;
    aa_b = 0.05f;
  }

  TintRgbAt(dst, 0x00u, am_r, am_g, am_b, aa_r, aa_g, aa_b);
  TintRgbAt(dst, 0x10u, am_r, am_g, am_b, aa_r * 0.85f, aa_g * 0.85f, aa_b * 0.85f);
  for (uint32_t i = 0; i < 4u; ++i) {
    TintRgbAt(dst, 0x70u + i * 0x10u, lm_r, lm_g, lm_b, 0.0f, 0.0f, 0.0f);
    TintRgbAt(dst, 0x100u + i * 0x10u, lm_r, lm_g, lm_b, 0.0f, 0.0f, 0.0f);
  }
  return tint_slot;
}

HudSnapshot ReadSnapshot() {
  std::lock_guard<std::mutex> lk(g_snap_mutex);
  return g_snapshot;
}

}  // namespace doa4::frame_data::runtime
