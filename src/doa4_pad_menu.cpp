// The pad's side of the Esc menu: see doa4_pad_menu.h. Host-tested (tests/host/pad_menu_host_test.cpp).
#include "doa4_pad_menu.h"

namespace doa4::pad_menu {

// HK42. armed_ is true exactly when the previous Step had Guide up (it starts false: the first Step counts as
// following a "down"). A down Step while armed is a press edge; it is used up whether or not it toggles, so a press
// that began without focus stays spent while held, and only a release (with focus or without) re-arms.
bool GuideWatch::Step(bool guide_down, bool has_focus, bool enabled) {
  if (!enabled) {
    armed_ = false;
    return false;
  }
  if (!guide_down) armed_ = true;  // a release re-arms, focus or not
  if (!guide_down || !armed_) return false;
  armed_ = false;
  return has_focus;
}

namespace {

constexpr int kNavCount = 6;  // Nav's keys, kActivate .. kRight

constexpr uint8_t Bit(Nav k) { return static_cast<uint8_t>(1u << static_cast<int>(k)); }

// HK43: the keys a sample holds down, one bit per Nav. Strict compares; the D-pad and the stick are OR-ed, and
// opposite directions do not cancel.
uint8_t Keys(const PadSample& s) {
  uint8_t k = 0;
  if (s.buttons & kA) k |= Bit(Nav::kActivate);
  if (s.buttons & kB) k |= Bit(Nav::kCancel);
  if ((s.buttons & kDpadUp) || s.ly > kStickThreshold) k |= Bit(Nav::kUp);
  if ((s.buttons & kDpadDown) || s.ly < -kStickThreshold) k |= Bit(Nav::kDown);
  if ((s.buttons & kDpadLeft) || s.lx < -kStickThreshold) k |= Bit(Nav::kLeft);
  if ((s.buttons & kDpadRight) || s.lx > kStickThreshold) k |= Bit(Nav::kRight);
  return k;
}

// One event per key whose bit differs, in Nav's order.
std::vector<NavEvent> Diff(uint8_t was, uint8_t now) {
  std::vector<NavEvent> out;
  for (int i = 0; i < kNavCount; ++i) {
    const bool down = (now >> i) & 1u;
    const bool was_down = (was >> i) & 1u;
    if (down != was_down) out.push_back(NavEvent{static_cast<Nav>(i), down});
  }
  return out;
}

}  // namespace

std::vector<NavEvent> NavFeed::Step(const PadSample& now) {
  std::vector<NavEvent> out = Diff(Keys(last_), Keys(now));
  last_ = now;
  return out;
}

std::vector<NavEvent> NavFeed::Stop() {
  std::vector<NavEvent> out = Diff(Keys(last_), 0);
  last_ = PadSample{};  // nothing fed: the next Step feeds a held key down again
  return out;
}

// HK44.
int TabStep(uint16_t prev_buttons, uint16_t now_buttons) {
  const bool rb_edge = (now_buttons & kRB) && !(prev_buttons & kRB);
  const bool lb_edge = (now_buttons & kLB) && !(prev_buttons & kLB);
  return (rb_edge ? 1 : 0) + (lb_edge ? -1 : 0);
}

int NextTab(int current, int count, int delta) {
  if (count <= 0) return 0;
  return ((current + delta) % count + count) % count;
}

// HK45: the same key rules as NavFeed (Keys).
bool AnyNavKeyDown(const PadSample& s) { return Keys(s) != 0; }

// Directions by NavFeed's rules (Keys): the D-pad and the stick in one direction are one key, so a press is that key's
// edge, and the stick joining a held D-pad (or the other way round) is no press.
QuitNavOut QuitNav::Step(Spot highlight, bool confirm_open, const PadSample& now) {
  const uint8_t was = Keys(last_), keys = Keys(now);
  last_ = now;
  const auto down = [&](Nav k) { return (keys & Bit(k)) != 0; };
  const auto pressed = [&](Nav k) { return down(k) && !(was & Bit(k)); };
  // a withhold ends at a Step where its key is up (before this Step's press can set it again)
  if (!down(Nav::kRight)) hold_right_ = false;
  if (!down(Nav::kLeft)) hold_left_ = false;
  if (!down(Nav::kCancel)) hold_b_ = false;

  QuitNavOut out;
  if (confirm_open) {
    if (pressed(Nav::kCancel)) {  // HK67; HK69: no jump while the confirm is open
      out.cancel_confirm = true;
      hold_b_ = true;
    }
  } else if (highlight == Spot::kOnlineTab && pressed(Nav::kRight)) {
    out.jump = Jump::kToQuitGame;
    hold_right_ = true;
  } else if (highlight == Spot::kQuitGame && pressed(Nav::kLeft)) {
    out.jump = Jump::kToOnlineTab;
    hold_left_ = true;
  }

  out.feed = now;  // HK68: a withheld direction (and a withheld B) leaves the feed; nothing else does
  if (hold_right_) {
    out.feed.buttons = static_cast<uint16_t>(out.feed.buttons & ~kDpadRight);
    if (out.feed.lx > kStickThreshold) out.feed.lx = 0;
  }
  if (hold_left_) {
    out.feed.buttons = static_cast<uint16_t>(out.feed.buttons & ~kDpadLeft);
    if (out.feed.lx < -kStickThreshold) out.feed.lx = 0;
  }
  if (hold_b_) out.feed.buttons = static_cast<uint16_t>(out.feed.buttons & ~kB);
  return out;
}

// HK77: everything forgotten, as NavFeed after Stop: a key still held counts as a new press at the next Step.
void QuitNav::Reset() {
  last_ = PadSample{};
  hold_right_ = false;
  hold_left_ = false;
  hold_b_ = false;
}

PadFrameOut ListenGuard::Step(const PadFrameIn& in) {
  PadFrameOut out;
  // first, on every frame, a pad driving or not (the fix: tracked before any claim)
  const bool ended = was_listening_ && !in.listening;
  was_listening_ = in.listening;
  if (ended) {
    hold_ = true;
    skip_tab_ = true;
  }
  out.claim = !in.driving && in.claim_press && !in.listening;
  if (!in.has_sample) return out;  // the driving pad's read was busy or it is gone: decided at its next sample
  if (!in.driving && !out.claim) {  // no pad drives: nothing is fed
    if (!ended) hold_ = false;
    skip_tab_ = false;
    return out;
  }
  if (in.listening) {
    out.stop = true;
    return out;
  }
  if (hold_ && !in.any_nav_down) hold_ = false;
  out.step = !hold_;
  out.tab_step = !skip_tab_;
  skip_tab_ = false;
  return out;
}

namespace {

// A field of decimal digits only (no sign, no space), within int32_t.
std::optional<int32_t> Digits(std::string_view t) {
  if (t.empty()) return std::nullopt;
  int64_t v = 0;
  for (const char c : t) {
    if (c < '0' || c > '9') return std::nullopt;
    v = v * 10 + (c - '0');
    if (v > INT32_MAX) return std::nullopt;
  }
  return static_cast<int32_t>(v);
}

}  // namespace

std::optional<TestGuide> ParseTestGuide(std::string_view text) {
  int32_t v[4] = {};
  for (int i = 0; i < 4; ++i) {
    const size_t comma = text.find(',');
    if ((i < 3) == (comma == std::string_view::npos)) return std::nullopt;  // three commas, no fourth
    const std::optional<int32_t> d = Digits(text.substr(0, comma));
    if (!d) return std::nullopt;
    v[i] = *d;
    text = i < 3 ? text.substr(comma + 1) : std::string_view();
  }
  if (v[1] <= 0 || v[3] <= 0) return std::nullopt;
  return TestGuide{v[0], v[1], v[2], v[3]};
}

TestGuideStep TestGuideSchedule::Step(int32_t frame) {
  TestGuideStep out;
  const int64_t f = frame, a = g_.inject_at, end = a + int64_t(g_.inject_for);
  if (phase_ == Phase::kBefore) {
    if (f >= end) {
      phase_ = Phase::kDone;  // jumped from below a past the whole window: neither
    } else if (f >= a) {
      phase_ = Phase::kOn;
      out.inject = Inject::kOn;
    }
  } else if (phase_ == Phase::kOn && f >= end) {
    phase_ = Phase::kDone;
    out.inject = Inject::kOff;
  }
  const int64_t o = g_.toggle_at, o2 = o + int64_t(g_.toggle_after);
  if (toggles_ == 0 && f >= o) {
    toggles_ = 1;
    out.toggle = true;
  } else if (toggles_ == 1 && f >= o2) {
    toggles_ = 2;
    out.toggle = true;
  }
  return out;
}

void CloseHold::Start(CloseBy by, std::optional<int> slot, uint16_t buttons) {
  on_ = by == CloseBy::kPad && slot && *slot >= 0 && *slot < 4 && buttons != 0;
  slot_ = on_ ? *slot : -1;
  ticks_ = 0;
}

void CloseHold::Step(int slot, PadRead read, uint16_t buttons) {
  if (!on_ || slot != slot_) return;
  ++ticks_;
  if (read == PadRead::kGone || (read == PadRead::kOk && buttons == 0) || ticks_ >= kCloseHoldTicks) on_ = false;
}

}  // namespace doa4::pad_menu
