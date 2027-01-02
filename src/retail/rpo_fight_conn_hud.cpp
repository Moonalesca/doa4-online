// DOA ONLINE fight HUD Wired / Wi-Fi indicator: pure placement math and TTL-guarded snapshot publisher.
#include "rpo_fight_conn_hud.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>

namespace doa4::rpo::fight_conn_hud {

namespace {

std::mutex g_mu;
Snapshot g_snap;
std::array<uint8_t, 4> g_slot_misses{};
uint64_t g_snap_ms = 0;
bool g_valid = false;
std::atomic<bool> g_live_nameplates_drawn{false};

bool IsKnownConnType(uint8_t conn_type) {
  return conn_type == kConnWired || conn_type == kConnWifi;
}

bool AnchorIsFinite(const NameplateAnchor& p) {
  return std::isfinite(p.left_x) && std::isfinite(p.right_x) && std::isfinite(p.anchor_y) &&
         std::isfinite(p.text_h) && std::isfinite(p.gap);
}

size_t SlotIndexFor(Side side, bool is_partner) {
  const size_t base = is_partner ? 2u : 0u;
  return base + (side == Side::kRight ? 1u : 0u);
}

}  // namespace

Snapshot ComputeFightConnSlots(const FrameInput& in) {
  Snapshot out;
  if (!in.online || !in.in_fight || in.paused) return out;

  const size_t count = std::min(in.plate_count, in.plates.size());
  for (size_t i = 0; i < count; ++i) {
    const NameplateAnchor& p = in.plates[i];
    if (!p.visible || p.xuid == 0 || !IsKnownConnType(p.conn_type)) continue;
    if (p.is_partner && !in.is_tag) continue;
    if (!AnchorIsFinite(p)) continue;

    const float size = (std::isfinite(p.icon_size) && p.icon_size > 0.0f)
                           ? std::clamp(p.icon_size, kMinVirtSize, kMaxVirtSize)
                           : kDefaultVirtSize;
    const float half = size * 0.5f;
    const float gap = std::max(0.0f, p.gap);
    const float min_x = std::min(p.left_x, p.right_x);
    const float max_x = std::max(p.left_x, p.right_x);
    const float text_h = std::max(0.0f, p.text_h);

    const float raw_cx = (p.side == Side::kLeft) ? (max_x + gap + half) : (min_x - gap - half);
    float raw_cy = p.anchor_y + text_h * 0.5f;  // top-aligned (0) or fallback, matching sub_823C1A48
    if (p.vert_align == kVertAlignCenter) {
      raw_cy = p.anchor_y;
    } else if (p.vert_align == kVertAlignBottom) {
      raw_cy = p.anchor_y - text_h * 0.5f;
    }

    SlotIcon icon;
    icon.conn_type = p.conn_type;
    icon.virt_x = std::clamp(raw_cx, half + kEdgeMargin, kVirtualWidth - half - kEdgeMargin);
    icon.virt_y = std::clamp(raw_cy, half + kEdgeMargin, kVirtualHeight - half - kEdgeMargin);
    icon.virt_size = size;
    icon.visible = true;
    out.slots[SlotIndexFor(p.side, p.is_partner)] = icon;
  }

  return out;
}

void Publish(const Snapshot& snap, uint64_t now_ms) {
  std::lock_guard<std::mutex> lock(g_mu);
  for (size_t i = 0; i < g_snap.slots.size(); ++i) {
    if (snap.slots[i].visible) {
      g_snap.slots[i] = snap.slots[i];
      g_slot_misses[i] = 0u;
    } else if (g_valid && g_snap.slots[i].visible) {
      if (g_slot_misses[i] < kHideDebounceFrames) ++g_slot_misses[i];
      if (g_slot_misses[i] >= kHideDebounceFrames) {
        g_snap.slots[i] = SlotIcon{};
        g_slot_misses[i] = 0u;
      }
    } else {
      g_snap.slots[i] = SlotIcon{};
      g_slot_misses[i] = 0u;
    }
  }
  g_snap_ms = now_ms;
  g_valid = true;
}

void NoteLiveNameplatesDrawn() { g_live_nameplates_drawn.store(true, std::memory_order_release); }

void OnLiveFrameTop(bool hud_eligible, uint64_t now_ms) {
  const bool drew_prev = g_live_nameplates_drawn.exchange(false, std::memory_order_acq_rel);
  if (!hud_eligible) {
    Clear();
    return;
  }
  if (drew_prev) {
    Touch(now_ms);
  } else {
    Publish(Snapshot{}, now_ms);
  }
}

void Touch(uint64_t now_ms) {
  std::lock_guard<std::mutex> lock(g_mu);
  if (g_valid) {
    g_snap_ms = now_ms;
  }
}

Snapshot Published(uint64_t now_ms) {
  std::lock_guard<std::mutex> lock(g_mu);
  if (!g_valid || (now_ms > g_snap_ms && (now_ms - g_snap_ms) > kHudStaleMs)) {
    return Snapshot{};
  }
  return g_snap;
}

void Clear() {
  g_live_nameplates_drawn.store(false, std::memory_order_release);
  std::lock_guard<std::mutex> lock(g_mu);
  g_snap = Snapshot{};
  g_slot_misses = {};
  g_snap_ms = 0;
  g_valid = false;
}

}  // namespace doa4::rpo::fight_conn_hud
