// DOA ONLINE fight HUD Wired / Wi-Fi indicator: pure placement math and TTL-guarded snapshot publisher.
// Standard library only so tests/host/rpo_fight_conn_hud_host_test.cpp and overlay_paint_host_test.cpp build cleanly.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace doa4::rpo::fight_conn_hud {

// Safety-net TTL for fight HUD snapshots (5 s). Normal scene exits, online pause menu, replays, and room
// leaves call Clear() immediately on the very next frame head, so this TTL only exists as a backstop while
// keeping icons solid through multi-second online lag/stall freezes.
inline constexpr uint32_t kHudStaleMs = 5000;
// Consecutive empty live publishes required before hiding a previously visible slot during an active unpaused
// fight (~67 ms at 60 Hz). Absorbs transient 1-3 frame capture misses (e.g. Tag swap transitions) without
// delaying explicit Clear() calls (pause menu / leaving fight / offline), which still clear immediately.
inline constexpr uint8_t kHideDebounceFrames = 4;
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
// - Publish() updates visible slots immediately and debounces hidden slots for kHideDebounceFrames consecutive
//   misses so transient in-fight glitches never blink the icons.
// - NoteLiveNameplatesDrawn() marks that DOA4's live (non-discarded) gamertag drawer actually rendered visible
//   nameplates during the current frame.
// - OnLiveFrameTop() runs at the start of each live main-loop frame: clears immediately when ineligible, refreshes
//   the timestamp via Touch() if the previous live frame drew gamertags, or publishes an empty snapshot if the
//   previous live frame completed without drawing gamertags (so icons never stick on victory/outro scenes).
// - Touch() refreshes the timestamp without mutating slots (used on rollback discard ticks and active fight frames).
// - Clear() hides all slots immediately (used when leaving kSceneFight, opening the online pause menu, offline, or
//   when DOA4's fight HUD pass sub_823C6078 exits without drawing lifebars/gamertags).
// - Entries older than kHudStaleMs expire automatically to an empty Snapshot{}.
void Publish(const Snapshot& snap, uint64_t now_ms);
void NoteLiveNameplatesDrawn();
void OnLiveFrameTop(bool hud_eligible, uint64_t now_ms);
void Touch(uint64_t now_ms);
Snapshot Published(uint64_t now_ms);
void Clear();

}  // namespace doa4::rpo::fight_conn_hud
