// DOA ONLINE fight HUD Wired / Wi-Fi indicator: pure placement math and TTL-guarded snapshot publisher.
// Standard library only so tests/host/rpo_fight_conn_hud_host_test.cpp and overlay_paint_host_test.cpp build cleanly.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace doa4::rpo::fight_conn_hud {

inline constexpr uint32_t kHudStaleMs = 200;
inline constexpr uint8_t kConnUnknown = 0;
inline constexpr uint8_t kConnWired = 1;
inline constexpr uint8_t kConnWifi = 2;
inline constexpr float kVirtualWidth = 1280.0f;
inline constexpr float kVirtualHeight = 720.0f;
inline constexpr float kDefaultVirtSize = 18.0f;
inline constexpr float kMinVirtSize = 10.0f;
inline constexpr float kMaxVirtSize = 36.0f;
inline constexpr float kDefaultIconGap = 6.0f;
inline constexpr float kEdgeMargin = 2.0f;

struct SlotIcon {
  uint8_t conn_type = 0;
  float virt_x = 0.0f;
  float virt_y = 0.0f;
  float virt_size = kDefaultVirtSize;
  bool visible = false;
  bool operator==(const SlotIcon&) const = default;
};

struct Snapshot {
  std::array<SlotIcon, 4> slots{};

  bool HasVisible() const {
    for (const SlotIcon& s : slots) {
      if (s.visible && (s.conn_type == kConnWired || s.conn_type == kConnWifi)) return true;
    }
    return false;
  }

  bool operator==(const Snapshot&) const = default;
};

enum class Side : uint8_t {
  kLeft = 0,
  kRight = 1,
};

inline constexpr uint8_t kVertAlignTop = 0;
inline constexpr uint8_t kVertAlignCenter = 1;
inline constexpr uint8_t kVertAlignBottom = 2;

// Extracts DOA4's vertical alignment mode from draw+20 ((align >> 4) & 3), verified in sub_823C1A48:
// 0 = top-aligned, 1 = vertically centered, 2 = bottom-aligned.
inline constexpr uint8_t VertAlignFromFlags(uint8_t align_flags) {
  return static_cast<uint8_t>((align_flags >> 4) & 0x3u);
}

struct NameplateAnchor {
  uint64_t xuid = 0;
  uint8_t conn_type = kConnUnknown;
  Side side = Side::kLeft;
  bool is_partner = false;
  float left_x = 0.0f;
  float right_x = 0.0f;
  float anchor_y = 0.0f;
  float text_h = 20.0f;
  float icon_size = kDefaultVirtSize;
  float gap = kDefaultIconGap;
  bool visible = false;
  uint8_t vert_align = kVertAlignTop;
};

struct FrameInput {
  bool online = false;
  bool in_fight = false;
  bool paused = false;
  bool is_tag = false;
  std::array<NameplateAnchor, 4> plates{};
  size_t plate_count = 0;
};

// Maps active left/right (and, when is_tag is true, Tag partner) gamertag draw bounds + connection types
// into a Snapshot with 1280x720 virtual icon centers placed cleanly beside each gamertag toward screen center.
// Spectators pass through identically; offline/non-fight/paused/unknown/non-finite entries produce hidden slots.
Snapshot ComputeFightConnSlots(const FrameInput& in);

// Thread-safe fight HUD snapshot published by rpo_fight_conn_hud_hooks.cpp and polled by NetOverlay.
// Entries older than kHudStaleMs (200 ms) expire automatically to an empty Snapshot{}.
void Publish(const Snapshot& snap, uint64_t now_ms);
Snapshot Published(uint64_t now_ms);
void Clear();

}  // namespace doa4::rpo::fight_conn_hud
