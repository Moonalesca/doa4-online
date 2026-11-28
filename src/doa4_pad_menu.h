// The pad's side of the Esc menu, apart from the app: when the Guide button opens or closes the menu, and how the
// pad's buttons and left stick become menu navigation and tab steps. No SDK, no ImGui, host-tested
// (tests/host/pad_menu_host_test.cpp). The app (Task 8) feeds it from its 16 ms pad poll, one GuideWatch per slot.
#pragma once

#include <cstdint>
#include <vector>

namespace doa4::pad_menu {

// Button bits of the pad state, with XInput's values (XINPUT_GAMEPAD_*; the SDK's X_INPUT_GAMEPAD_* in
// include/rex/input/input.h, enum X_INPUT_GAMEPAD_BUTTON, has the same ones). Plain numbers, so this header needs no SDK.
constexpr uint16_t kDpadUp = 0x0001;
constexpr uint16_t kDpadDown = 0x0002;
constexpr uint16_t kDpadLeft = 0x0004;
constexpr uint16_t kDpadRight = 0x0008;
constexpr uint16_t kLB = 0x0100;  // left shoulder
constexpr uint16_t kRB = 0x0200;  // right shoulder
constexpr uint16_t kGuide = 0x0400;
constexpr uint16_t kA = 0x1000;
constexpr uint16_t kB = 0x2000;

// A left stick value past this, in a direction, counts as that direction (strict: 16384 itself does not).
constexpr int kStickThreshold = 16384;

// One per pad slot. Step is called once per poll.
class GuideWatch {
 public:
  // true on a press edge seen with focus; a press that began without focus is spent (no toggle until released).
  // A release re-arms, with focus or without. The first Step counts as following a "down": a Guide held when the
  // watch is made (at start-up, at plug-in) never toggles until it has been released.
  bool Step(bool guide_down, bool has_focus);

 private:
  bool armed_ = false;  // the next down Step is a fresh press; false at the start (HK42)
};

// The menu keys the pad feeds: A, B, the D-pad or the left stick. LB and RB are never among them (they step tabs).
enum class Nav { kActivate, kCancel, kUp, kDown, kLeft, kRight };

struct PadSample {
  uint16_t buttons;
  int16_t lx, ly;  // XInput's left stick; ly is positive upwards
};

struct NavEvent {
  Nav key;
  bool down;
};

// Turns pad samples into key down / up events for the menu (ImGui repeats a held key itself, so a held key is one
// down). Up = D-pad Up or ly > 16384, Down = D-pad Down or ly < -16384, Left = D-pad Left or lx < -16384,
// Right = D-pad Right or lx > 16384, Activate = A, Cancel = B. The D-pad and the stick in one direction are one key;
// opposite directions are both down.
class NavFeed {
 public:
  // One event per key whose state changed since the last Step, in Nav's order (downs and ups mixed by that order).
  std::vector<NavEvent> Step(const PadSample& now);   // edges only; stick past 16384 counts as the direction
  // An up for every key fed down, in Nav's order; feeding is off until Step again, which starts from "nothing fed",
  // so a key held across Stop is fed down again.
  std::vector<NavEvent> Stop();                        // an up for every key fed down; feeding is off until Step again

 private:
  PadSample last_{};  // the sample fed last; all zero (nothing down) before the first Step and after Stop
};

// LB / RB edges -> -1 / +1 (the caller selects that tab); never fed to ImGui (old C4). Both edges in one sample give 0;
// a held button gives one step.
int TabStep(uint16_t prev_buttons, uint16_t now_buttons);
// HK10: wraps, for any delta and any current; count <= 0 gives 0.
int NextTab(int current, int count, int delta);

}  // namespace doa4::pad_menu
