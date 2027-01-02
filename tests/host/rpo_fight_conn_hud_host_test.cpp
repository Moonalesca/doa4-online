// Host test for src/retail/rpo_fight_conn_hud.{h,cpp}. Built and run by run_rpo_fight_conn_hud_test.bat.

#include "../../src/retail/rpo_fight_conn_hud.h"

#include <cmath>
#include <cstdio>
#include <limits>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::rpo::fight_conn_hud;

static bool Near(float a, float b) { return std::fabs(a - b) < 0.01f; }

static void TestSingle1v1AndUnknown() {
  FrameInput in;
  in.online = true;
  in.in_fight = true;
  in.paused = false;
  in.is_tag = false;
  in.plates[0] = NameplateAnchor{
      .xuid = 0x0009000000000001ull,
      .conn_type = kConnWired,
      .side = Side::kLeft,
      .is_partner = false,
      .left_x = 120.0f,
      .right_x = 280.0f,
      .anchor_y = 92.0f,
      .text_h = 20.0f,
      .icon_size = 18.0f,
      .gap = 6.0f,
      .visible = true,
  };
  in.plates[1] = NameplateAnchor{
      .xuid = 0x0009000000000002ull,
      .conn_type = kConnWifi,
      .side = Side::kRight,
      .is_partner = false,
      .left_x = 1000.0f,
      .right_x = 1160.0f,
      .anchor_y = 92.0f,
      .text_h = 20.0f,
      .icon_size = 18.0f,
      .gap = 6.0f,
      .visible = true,
  };
  in.plate_count = 2;

  const Snapshot s = ComputeFightConnSlots(in);
  CHECK(s.HasVisible());
  CHECK(s.slots[0].visible);
  CHECK(s.slots[0].conn_type == kConnWired);
  // Left side icon sits to the right of right_x: 280 + 6 + 9 = 295, vertically centered at 92 + 10 = 102.
  CHECK(Near(s.slots[0].virt_x, 295.0f));
  CHECK(Near(s.slots[0].virt_y, 102.0f));
  CHECK(Near(s.slots[0].virt_size, 18.0f));

  CHECK(s.slots[1].visible);
  CHECK(s.slots[1].conn_type == kConnWifi);
  // Right side icon sits to the left of left_x: 1000 - 6 - 9 = 985, vertically centered at 102.
  CHECK(Near(s.slots[1].virt_x, 985.0f));
  CHECK(Near(s.slots[1].virt_y, 102.0f));
  CHECK(Near(s.slots[1].virt_size, 18.0f));

  CHECK(!s.slots[2].visible);
  CHECK(!s.slots[3].visible);

  // Unknown and out-of-range conn types never become visible.
  in.plates[0].conn_type = kConnUnknown;
  in.plates[1].conn_type = 3;
  const Snapshot unk = ComputeFightConnSlots(in);
  CHECK(!unk.slots[0].visible);
  CHECK(!unk.slots[1].visible);
  CHECK(!unk.HasVisible());
  CHECK(unk == Snapshot{});
}

static void TestTagAndSpectator() {
  FrameInput in;
  in.online = true;
  in.in_fight = true;
  in.paused = false;
  in.is_tag = true;
  in.plates[0] = {0x101ull, kConnWired, Side::kLeft, false, 100.0f, 240.0f, 80.0f, 20.0f, 18.0f, 6.0f, true};
  in.plates[1] = {0x102ull, kConnWifi, Side::kRight, false, 1040.0f, 1180.0f, 80.0f, 20.0f, 18.0f, 6.0f, true};
  in.plates[2] = {0x103ull, kConnWifi, Side::kLeft, true, 100.0f, 220.0f, 112.0f, 18.0f, 16.0f, 6.0f, true};
  in.plates[3] = {0x104ull, kConnWired, Side::kRight, true, 1060.0f, 1180.0f, 112.0f, 18.0f, 16.0f, 6.0f, true};
  in.plate_count = 4;

  // Spectators share the exact same FrameInput path (no local-fighter gating).
  const Snapshot s = ComputeFightConnSlots(in);
  CHECK(s.HasVisible());
  CHECK(s.slots[0].visible && s.slots[0].conn_type == kConnWired && Near(s.slots[0].virt_x, 255.0f));
  CHECK(s.slots[1].visible && s.slots[1].conn_type == kConnWifi && Near(s.slots[1].virt_x, 1025.0f));
  CHECK(s.slots[2].visible && s.slots[2].conn_type == kConnWifi && Near(s.slots[2].virt_x, 234.0f) &&
        Near(s.slots[2].virt_y, 121.0f));
  CHECK(s.slots[3].visible && s.slots[3].conn_type == kConnWired && Near(s.slots[3].virt_x, 1046.0f) &&
        Near(s.slots[3].virt_y, 121.0f));

  // In single mode, partner anchors are ignored.
  in.is_tag = false;
  const Snapshot single = ComputeFightConnSlots(in);
  CHECK(single.slots[0].visible);
  CHECK(single.slots[1].visible);
  CHECK(!single.slots[2].visible);
  CHECK(!single.slots[3].visible);
}

static void TestGatingAndBounds() {
  FrameInput base;
  base.online = true;
  base.in_fight = true;
  base.paused = false;
  base.plates[0] = {0x1ull, kConnWired, Side::kLeft, false, 100.0f, 200.0f, 80.0f, 20.0f, 18.0f, 6.0f, true};
  base.plate_count = 1;

  FrameInput paused = base;
  paused.paused = true;
  CHECK(ComputeFightConnSlots(paused) == Snapshot{});

  FrameInput offline = base;
  offline.online = false;
  CHECK(ComputeFightConnSlots(offline) == Snapshot{});

  FrameInput not_fight = base;
  not_fight.in_fight = false;
  CHECK(ComputeFightConnSlots(not_fight) == Snapshot{});

  // Zero XUID, hidden anchor, non-finite coords are dropped.
  FrameInput bad = base;
  bad.plates[0].xuid = 0;
  CHECK(ComputeFightConnSlots(bad) == Snapshot{});

  bad = base;
  bad.plates[0].visible = false;
  CHECK(ComputeFightConnSlots(bad) == Snapshot{});

  bad = base;
  bad.plates[0].left_x = std::numeric_limits<float>::quiet_NaN();
  CHECK(ComputeFightConnSlots(bad) == Snapshot{});

  // Reversed left/right bounds, size clamping, and screen-edge clamping.
  FrameInput edge;
  edge.online = true;
  edge.in_fight = true;
  edge.plates[0] = {0x2ull, kConnWired, Side::kLeft, false, 1275.0f, 1260.0f, -5.0f, 0.0f, 0.0f, 6.0f, true};
  edge.plates[1] = {0x3ull, kConnWifi, Side::kRight, false, 5.0f, 20.0f, 718.0f, 10.0f, 60.0f, 6.0f, true};
  edge.plate_count = 2;
  const Snapshot es = ComputeFightConnSlots(edge);
  CHECK(es.slots[0].visible);
  CHECK(Near(es.slots[0].virt_size, kDefaultVirtSize));
  CHECK(Near(es.slots[0].virt_x, 1280.0f - kDefaultVirtSize * 0.5f - 2.0f));
  CHECK(Near(es.slots[0].virt_y, kDefaultVirtSize * 0.5f + 2.0f));
  CHECK(es.slots[1].visible);
  CHECK(Near(es.slots[1].virt_size, 36.0f));
  CHECK(Near(es.slots[1].virt_x, 36.0f * 0.5f + 2.0f));
  CHECK(Near(es.slots[1].virt_y, 720.0f - 36.0f * 0.5f - 2.0f));
}

static void TestPublishTtlAndClear() {
  Clear();
  CHECK(Published(1000) == Snapshot{});
  // Touch on an empty/cleared publisher does not resurrect stale icons.
  Touch(1050);
  CHECK(Published(1050) == Snapshot{});

  Snapshot snap;
  snap.slots[0] = SlotIcon{kConnWired, 295.0f, 102.0f, 18.0f, true};
  snap.slots[1] = SlotIcon{kConnWifi, 985.0f, 102.0f, 18.0f, true};

  Publish(snap, 1000);
  CHECK(Published(1000) == snap);
  // Survives long lag/stall freezes up to kHudStaleMs without blinking out.
  CHECK(kHudStaleMs >= 2000u);
  CHECK(Published(1000 + kHudStaleMs) == snap);
  CHECK(Published(1000 + kHudStaleMs + 1) == Snapshot{});
  // Clock running backward does not erroneously expire.
  CHECK(Published(999) == snap);

  // Touch refreshes timestamp without changing slots (used during rollback discard / active fight stalls).
  Touch(1000 + kHudStaleMs);
  CHECK(Published(1000 + kHudStaleMs + 500) == snap);
  CHECK(Published(1000 + kHudStaleMs + kHudStaleMs + 1) == Snapshot{});

  // Transient 1..(kHideDebounceFrames-1) empty publishes hold visible slots so single-frame capture misses never blink.
  Publish(snap, 3000);
  for (uint8_t m = 1; m < kHideDebounceFrames; ++m) {
    Publish(Snapshot{}, 3000 + uint64_t(m) * 16u);
    CHECK(Published(3000 + uint64_t(m) * 16u) == snap);
  }
  // A visible publish resets the miss counter immediately.
  Publish(snap, 3100);
  Publish(Snapshot{}, 3116);
  CHECK(Published(3116) == snap);

  // kHideDebounceFrames consecutive empty publishes cleanly hide all slots (e.g. genuine KO fade-out).
  for (uint8_t m = 2; m <= kHideDebounceFrames; ++m) {
    Publish(Snapshot{}, 3100 + uint64_t(m) * 16u);
  }
  CHECK(Published(3200) == Snapshot{});

  // Per-slot debounce: dropping only slot 1 for 2 frames keeps both slots solid, then updates immediately on change.
  Publish(snap, 4000);
  Snapshot only_left;
  only_left.slots[0] = snap.slots[0];
  Publish(only_left, 4016);
  Publish(only_left, 4032);
  CHECK(Published(4032) == snap);
  Snapshot moved_right = snap;
  moved_right.slots[1].virt_x = 970.0f;
  Publish(moved_right, 4048);
  CHECK(Published(4048) == moved_right);

  // Explicit Clear() bypasses debounce and hides immediately (pause menu / leaving fight / offline).
  Clear();
  CHECK(Published(4048) == Snapshot{});

  // OnLiveFrameTop: refreshes TTL while live gamertags were drawn on the previous frame,
  // hides cleanly when live frames stop drawing gamertags (e.g. victory scene), and clears immediately if ineligible.
  Publish(snap, 5000);
  NoteLiveNameplatesDrawn();
  OnLiveFrameTop(/*hud_eligible=*/true, 5000 + kHudStaleMs);
  CHECK(Published(5000 + kHudStaleMs + 500) == snap);
  // Previous frame drew nothing (e.g. victory scene skipped sub_823CC5B8): does NOT touch TTL forever; hides in kHideDebounceFrames.
  for (uint8_t m = 1; m < kHideDebounceFrames; ++m) {
    OnLiveFrameTop(/*hud_eligible=*/true, 10600 + uint64_t(m) * 16u);
    CHECK(Published(10600 + uint64_t(m) * 16u) == snap);
  }
  OnLiveFrameTop(/*hud_eligible=*/true, 10600 + uint64_t(kHideDebounceFrames) * 16u);
  CHECK(Published(10600 + uint64_t(kHideDebounceFrames) * 16u) == Snapshot{});

  // Ineligible frame head (e.g. HUD mode left fight or pause menu opened) clears immediately even after a drawn frame.
  Publish(snap, 12000);
  NoteLiveNameplatesDrawn();
  OnLiveFrameTop(/*hud_eligible=*/false, 12016);
  CHECK(Published(12016) == Snapshot{});
}

static void TestVerticalAlignment() {
  CHECK(VertAlignFromFlags(0x00u) == kVertAlignTop);
  CHECK(VertAlignFromFlags(0x10u) == kVertAlignCenter);
  CHECK(VertAlignFromFlags(0x20u) == kVertAlignBottom);
  CHECK(VertAlignFromFlags(0x60u & 0x3Fu) == kVertAlignBottom);  // sub_823CC5B8 passes r6=96 -> draw+20=0x20

  FrameInput in;
  in.online = true;
  in.in_fight = true;
  in.plate_count = 1;
  in.plates[0] = {0x1ull, kConnWired, Side::kLeft, false, 120.0f, 280.0f, 100.0f, 20.0f, 18.0f, 6.0f, true};

  // Top-aligned (0x00): anchor_y is top edge -> center at 100 + 10 = 110.
  in.plates[0].vert_align = VertAlignFromFlags(0x00u);
  CHECK(Near(ComputeFightConnSlots(in).slots[0].virt_y, 110.0f));

  // Vertically centered (0x10): anchor_y is center -> center at 100.
  in.plates[0].vert_align = VertAlignFromFlags(0x10u);
  CHECK(Near(ComputeFightConnSlots(in).slots[0].virt_y, 100.0f));

  // Bottom-aligned (0x20, as in online fight HUD): anchor_y is bottom edge -> center at 100 - 10 = 90.
  in.plates[0].vert_align = VertAlignFromFlags(0x20u);
  CHECK(Near(ComputeFightConnSlots(in).slots[0].virt_y, 90.0f));

  // Unknown alignment mode (0x30 -> 3): falls back to unmodified anchor_y (top-aligned), matching sub_823C1A48.
  in.plates[0].vert_align = VertAlignFromFlags(0x30u);
  CHECK(Near(ComputeFightConnSlots(in).slots[0].virt_y, 110.0f));
}

int main() {
  TestSingle1v1AndUnknown();
  TestTagAndSpectator();
  TestVerticalAlignment();
  TestGatingAndBounds();
  TestPublishTtlAndClear();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
