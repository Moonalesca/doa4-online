// Host test for src/doa4_pad_menu.cpp. Built and run by run_pad_menu_test.bat. Opens no file and no socket.

#include "../../src/doa4_pad_menu.h"

#include <cstdio>
#include <initializer_list>
#include <vector>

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

using namespace doa4::pad_menu;

// The pad's button bits, as literals from XInput's XINPUT_GAMEPAD_* (the SDK's enum X_INPUT_GAMEPAD_BUTTON in
// sdk-hk include/rex/input/input.h:35-50 has the same values), never from the header under test.
constexpr uint16_t kUpBit = 0x0001, kDownBit = 0x0002, kLeftBit = 0x0004, kRightBit = 0x0008;
constexpr uint16_t kStartBit = 0x0010, kBackBit = 0x0020, kLThumbBit = 0x0040, kRThumbBit = 0x0080;
constexpr uint16_t kLBBit = 0x0100, kRBBit = 0x0200, kGuideBit = 0x0400;
constexpr uint16_t kABit = 0x1000, kBBit = 0x2000, kXBit = 0x4000, kYBit = 0x8000;

static PadSample P(uint16_t buttons, int16_t lx = 0, int16_t ly = 0) {
  PadSample s{};
  s.buttons = buttons;
  s.lx = lx;
  s.ly = ly;
  return s;
}
static NavEvent D(Nav k) { return NavEvent{k, true}; }
static NavEvent U(Nav k) { return NavEvent{k, false}; }

static const char* Name(Nav k) {
  switch (k) {
    case Nav::kActivate: return "Activate";
    case Nav::kCancel: return "Cancel";
    case Nav::kUp: return "Up";
    case Nav::kDown: return "Down";
    case Nav::kLeft: return "Left";
    case Nav::kRight: return "Right";
  }
  return "?";
}

static void PrintEvents(const std::vector<NavEvent>& v) {
  std::printf("[");
  for (const NavEvent& e : v) std::printf(" %s%s", Name(e.key), e.down ? "+" : "-");
  std::printf(" ]");
}

// One check: the events equal the wanted list exactly (same keys, same directions, same order). On a failure it prints
// both lists; it reads only the vector it was given, never the feed again.
static void CheckEvents(int line, const std::vector<NavEvent>& got, std::initializer_list<NavEvent> want) {
  ++g_checks;
  bool same = got.size() == want.size();
  size_t i = 0;
  for (const NavEvent& w : want) {
    if (!same) break;
    same = got[i].key == w.key && got[i].down == w.down;
    ++i;
  }
  if (same) return;
  ++g_failures;
  std::printf("FAIL %s:%d: events got ", __FILE__, line);
  PrintEvents(got);
  std::printf(" want ");
  PrintEvents(std::vector<NavEvent>(want));
  std::printf("\n");
}
#define EV(got, ...) CheckEvents(__LINE__, got, {__VA_ARGS__})

static constexpr Nav kAct = Nav::kActivate, kCan = Nav::kCancel, kU = Nav::kUp, kD = Nav::kDown, kL = Nav::kLeft,
                     kR = Nav::kRight;

// ---- the header's constants ----------------------------------------------------------------------------------------

static void button_constants_match_xinput() {
  CHECK(kDpadUp == 0x0001);
  CHECK(kDpadDown == 0x0002);
  CHECK(kDpadLeft == 0x0004);
  CHECK(kDpadRight == 0x0008);
  CHECK(kLB == 0x0100);
  CHECK(kRB == 0x0200);
  CHECK(kGuide == 0x0400);
  CHECK(kA == 0x1000);
  CHECK(kB == 0x2000);
  CHECK(kStickThreshold == 16384);
}

// ---- GuideWatch (HK42) ---------------------------------------------------------------------------------------------

static void guide_edge_once_per_press() {
  GuideWatch g;
  CHECK(!g.Step(false, true));
  CHECK(g.Step(true, true));   // a press with focus toggles
  CHECK(!g.Step(true, true));  // held: once per press
  CHECK(!g.Step(true, true));
  CHECK(!g.Step(false, true));
  CHECK(!g.Step(false, true));  // released and idle: nothing
}

static void guide_press_without_focus_never_toggles_later() {
  GuideWatch g;
  CHECK(!g.Step(false, false));
  CHECK(!g.Step(true, false));  // pressed for the Game Bar, without focus: spent
  CHECK(!g.Step(true, true));   // alt-tab back while still held: no toggle
  CHECK(!g.Step(true, true));
  CHECK(!g.Step(false, true));  // released
  CHECK(g.Step(true, true));    // a fresh press with focus toggles
}

static void guide_release_with_focus_rearms() {
  GuideWatch g;
  CHECK(!g.Step(false, true));
  CHECK(g.Step(true, true));
  CHECK(!g.Step(false, true));
  CHECK(g.Step(true, true));  // the second press toggles again
}

static void guide_release_without_focus_rearms() {
  GuideWatch g;
  CHECK(!g.Step(false, true));
  CHECK(g.Step(true, true));
  CHECK(!g.Step(false, false));  // released while the window is away
  CHECK(g.Step(true, true));     // the next press with focus toggles
  CHECK(!g.Step(false, true));
  CHECK(!g.Step(true, false));   // a fresh press without focus: spent
  CHECK(!g.Step(false, false));  // released without focus: armed again
  CHECK(g.Step(true, true));
}

static void guide_held_at_creation_never_toggles_until_released() {
  GuideWatch g;               // a pad whose Guide is held at start-up or at plug-in
  CHECK(!g.Step(true, true));  // the first Step counts as following a "down"
  CHECK(!g.Step(true, true));
  CHECK(!g.Step(false, true));
  CHECK(g.Step(true, true));
}

static void guide_disabled_ignores_presses_and_rearms_after_reenable() {
  GuideWatch g;
  CHECK(!g.Step(false, true, true));    // armed
  CHECK(!g.Step(true, true, false));    // press while disabled: ignored, disarmed
  CHECK(!g.Step(false, true, false));   // release while disabled: stays disarmed
  CHECK(!g.Step(true, true, false));    // second press while disabled: ignored
  CHECK(!g.Step(false, false, false));  // unfocused release while disabled: stays disarmed
  CHECK(!g.Step(false, true, true));    // re-enabled while up: re-arms on first idle tick
  CHECK(g.Step(true, true, true));      // fresh press now toggles
}

static void guide_reenable_while_held_does_not_toggle_until_released() {
  GuideWatch g;
  CHECK(!g.Step(false, true, true));   // armed
  CHECK(!g.Step(false, true, false));  // disabled while up: disarmed
  CHECK(!g.Step(true, true, false));   // pressed while disabled
  CHECK(!g.Step(true, true, true));    // re-enabled while still held: must not toggle
  CHECK(!g.Step(true, true, true));    // still held: must not toggle
  CHECK(!g.Step(false, true, true));   // released: re-arms
  CHECK(g.Step(true, true, true));     // fresh press toggles

  GuideWatch g2;
  CHECK(!g2.Step(false, true, true));  // armed
  CHECK(!g2.Step(true, true, false));  // disabled on the exact tick a press arrives: disarmed
  CHECK(!g2.Step(true, true, true));   // re-enabled while still held: must not toggle
  CHECK(!g2.Step(false, true, true));  // released: re-arms
  CHECK(g2.Step(true, true, true));    // fresh press toggles
}

// ---- NavFeed (HK43) ------------------------------------------------------------------------------------------------

static void nav_edges_from_buttons_and_stick() {
  NavFeed f;
  std::vector<NavEvent> e = f.Step(P(0));
  EV(e);
  e = f.Step(P(kABit));
  EV(e, D(kAct));
  e = f.Step(P(0));
  EV(e, U(kAct));
  e = f.Step(P(kBBit));
  EV(e, D(kCan));
  e = f.Step(P(0));
  EV(e, U(kCan));
  e = f.Step(P(kUpBit));
  EV(e, D(kU));
  e = f.Step(P(kDownBit));
  EV(e, U(kU), D(kD));
  e = f.Step(P(kLeftBit));
  EV(e, U(kD), D(kL));
  e = f.Step(P(kRightBit));
  EV(e, U(kL), D(kR));
  e = f.Step(P(0));
  EV(e, U(kR));
  e = f.Step(P(0, 0, 20000));  // XInput's ly is positive upwards
  EV(e, D(kU));
  e = f.Step(P(0, 0, 0));
  EV(e, U(kU));
  e = f.Step(P(0, 0, -20000));
  EV(e, D(kD));
  e = f.Step(P(0, -20000, 0));
  EV(e, U(kD), D(kL));
  e = f.Step(P(0, 20000, 0));
  EV(e, U(kL), D(kR));
  e = f.Step(P(0));
  EV(e, U(kR));
}

static void nav_stick_threshold_boundaries() {
  NavFeed f;
  std::vector<NavEvent> e = f.Step(P(0, 0, 16384));  // 16384 is not past
  EV(e);
  e = f.Step(P(0, 0, 16385));  // 16385 is
  EV(e, D(kU));
  e = f.Step(P(0, 0, 32767));
  EV(e);
  e = f.Step(P(0, 0, 16384));
  EV(e, U(kU));
  e = f.Step(P(0, 0, -16384));
  EV(e);
  e = f.Step(P(0, 0, -16385));
  EV(e, D(kD));
  e = f.Step(P(0, 0, -32768));
  EV(e);
  e = f.Step(P(0, 0, -16384));
  EV(e, U(kD));
  e = f.Step(P(0, -16384, 0));
  EV(e);
  e = f.Step(P(0, -16385, 0));
  EV(e, D(kL));
  e = f.Step(P(0, -32768, 0));
  EV(e);
  e = f.Step(P(0, -16384, 0));
  EV(e, U(kL));
  e = f.Step(P(0, 16384, 0));
  EV(e);
  e = f.Step(P(0, 16385, 0));
  EV(e, D(kR));
  e = f.Step(P(0, 32767, 0));
  EV(e);
  e = f.Step(P(0, 16384, 0));
  EV(e, U(kR));

  NavFeed g;  // -32768, the axis's last value, from nothing held
  e = g.Step(P(0, 0, -32768));
  EV(e, D(kD));
  e = g.Step(P(0, -32768, 0));
  EV(e, U(kD), D(kL));
}

static void nav_dpad_and_stick_same_direction_one_down() {
  NavFeed f;
  std::vector<NavEvent> e = f.Step(P(kUpBit, 0, 20000));
  EV(e, D(kU));
  e = f.Step(P(0, 0, 20000));  // the D-pad lets go, the stick still holds it: the key stays down
  EV(e);
  e = f.Step(P(kUpBit, 0, 0));
  EV(e);
  e = f.Step(P(0));
  EV(e, U(kU));
  e = f.Step(P(kLeftBit, -20000, 0));
  EV(e, D(kL));
  e = f.Step(P(0, -20000, 0));
  EV(e);
  e = f.Step(P(0));
  EV(e, U(kL));
}

static void nav_opposite_directions_both_down() {
  NavFeed f;
  std::vector<NavEvent> e = f.Step(P(kDownBit, 0, 20000));  // D-pad down, stick up: no cancelling
  EV(e, D(kU), D(kD));
  e = f.Step(P(kLeftBit, 20000, 0));
  EV(e, U(kU), U(kD), D(kL), D(kR));
  e = f.Step(P(kUpBit | kDownBit));
  EV(e, D(kU), D(kD), U(kL), U(kR));
}

static void nav_held_direction_is_one_down() {
  NavFeed f;  // ImGui repeats a held key itself (old design A3): the feed gives one down
  std::vector<NavEvent> e = f.Step(P(kLeftBit));
  EV(e, D(kL));
  e = f.Step(P(kLeftBit));
  EV(e);
  e = f.Step(P(kLeftBit));
  EV(e);
  e = f.Step(P(0, 0, -30000));
  EV(e, D(kD), U(kL));
  e = f.Step(P(0, 0, -30000));
  EV(e);
  e = f.Step(P(0, 0, -31000));
  EV(e);
  e = f.Step(P(kABit, 0, -30000));
  EV(e, D(kAct));
  e = f.Step(P(kABit, 0, -30000));
  EV(e);
}

static void nav_event_order_is_enum_order() {
  NavFeed f;
  std::vector<NavEvent> e = f.Step(P(kABit | kRightBit));
  EV(e, D(kAct), D(kR));
  e = f.Step(P(kBBit | kUpBit));
  EV(e, U(kAct), D(kCan), D(kU), U(kR));
  e = f.Step(P(0, -20000, -20000));
  EV(e, U(kCan), U(kU), D(kD), D(kL));
}

static void nav_ignores_other_buttons() {
  NavFeed f;  // LB / RB step tabs and are never menu keys (old C4); Guide, Start, Back, X, Y, thumbs neither
  std::vector<NavEvent> e =
      f.Step(P(kLBBit | kRBBit | kGuideBit | kStartBit | kBackBit | kLThumbBit | kRThumbBit | kXBit | kYBit));
  EV(e);
  e = f.Step(P(0xFFFF));
  EV(e, D(kAct), D(kCan), D(kU), D(kD), D(kL), D(kR));
}

static void nav_releases_all_on_stop() {
  NavFeed f;
  std::vector<NavEvent> e = f.Step(P(kABit | kLeftBit, 0, 20000));
  EV(e, D(kAct), D(kU), D(kL));
  e = f.Step(P(kABit | kLeftBit, 20000, 20000));
  EV(e, D(kR));
  e = f.Stop();
  EV(e, U(kAct), U(kU), U(kL), U(kR));
  e = f.Stop();  // nothing is held while feeding is off
  EV(e);

  NavFeed g;  // a stick-only direction is fed up too (the pad unplugs while the stick is held)
  e = g.Step(P(0, 0, -30000));
  EV(e, D(kD));
  e = g.Stop();
  EV(e, U(kD));

  NavFeed h;
  e = h.Stop();  // never fed: nothing to release
  EV(e);
}

static void nav_stop_then_step_with_held_key_feeds_down_again() {
  NavFeed f;
  std::vector<NavEvent> e = f.Step(P(kBBit));
  EV(e, D(kCan));
  e = f.Stop();
  EV(e, U(kCan));
  e = f.Step(P(kBBit));  // still held when feeding starts again: fed down again
  EV(e, D(kCan));
  e = f.Step(P(kBBit));
  EV(e);
  e = f.Step(P(0));
  EV(e, U(kCan));

  e = f.Step(P(0, 0, 30000));
  EV(e, D(kU));
  e = f.Stop();
  EV(e, U(kU));
  e = f.Step(P(0, 0, 30000));
  EV(e, D(kU));
  e = f.Stop();
  EV(e, U(kU));
  e = f.Step(P(0));  // nothing held after a Stop: no stray up
  EV(e);
}

// ---- TabStep / NextTab (HK44) --------------------------------------------------------------------------------------

static void tab_step_edges() {
  CHECK(TabStep(0, kRBBit) == 1);
  CHECK(TabStep(kRBBit, kRBBit) == 0);  // held
  CHECK(TabStep(kRBBit, 0) == 0);       // released
  CHECK(TabStep(0, kLBBit) == -1);
  CHECK(TabStep(kLBBit, kLBBit) == 0);
  CHECK(TabStep(kLBBit, 0) == 0);
  int sum = 0;
  uint16_t prev = 0;
  for (uint16_t now : {kLBBit, kLBBit, kLBBit, kLBBit, uint16_t(0)}) {
    sum += TabStep(prev, now);
    prev = now;
  }
  CHECK(sum == -1);  // a held LB is one -1
  CHECK(TabStep(0, kLBBit | kRBBit) == 0);       // both edges in one sample
  CHECK(TabStep(kLBBit, kLBBit | kRBBit) == 1);  // RB pressed while LB is held
  CHECK(TabStep(kRBBit, kLBBit | kRBBit) == -1);
  CHECK(TabStep(kLBBit | kRBBit, 0) == 0);
  CHECK(TabStep(0, kABit | kBBit | kGuideBit | kUpBit | kRightBit | kStartBit | kXBit | kYBit) == 0);
}

static void next_tab_wraps() {
  CHECK(NextTab(0, 5, -1) == 4);
  CHECK(NextTab(4, 5, 1) == 0);
  CHECK(NextTab(2, 5, 1) == 3);
  CHECK(NextTab(2, 5, -1) == 1);
  CHECK(NextTab(1, 5, 0) == 1);
  CHECK(NextTab(0, 5, -6) == 4);
  CHECK(NextTab(3, 5, 7) == 0);
  CHECK(NextTab(0, 3, -4) == 2);
  CHECK(NextTab(0, 1, 1) == 0);
  CHECK(NextTab(0, 1, -1) == 0);
}

static void next_tab_seven_tabs() {
  // 7 Esc menu tabs: Game 0, Controls 1, Photo 2, Extras 3, Online 4, Friends 5, Achievements 6.
  CHECK(NextTab(4, 7, 1) == 5);   // Online -> Friends
  CHECK(NextTab(5, 7, 1) == 6);   // Friends -> Achievements
  CHECK(NextTab(6, 7, 1) == 0);   // Achievements wraps to Game
  CHECK(NextTab(0, 7, -1) == 6);  // Game wraps back to Achievements
  CHECK(NextTab(6, 7, -1) == 5);  // Achievements -> Friends
  CHECK(NextTab(5, 7, -1) == 4);  // Friends -> Online
  CHECK(NextTab(0, 7, -8) == 6);
  CHECK(NextTab(5, 7, 9) == 0);
}

static void next_tab_out_of_range_current() {
  CHECK(NextTab(7, 3, 0) == 1);
  CHECK(NextTab(-1, 3, 0) == 2);
  CHECK(NextTab(-5, 3, 1) == 2);
  CHECK(NextTab(5, 5, 0) == 0);
  CHECK(NextTab(9, 4, -1) == 0);
}

// Last group: a guard mutant here divides by zero, and a crash must not hide any earlier check.
static void next_tab_empty_count() {
  CHECK(NextTab(0, 0, 1) == 0);
  CHECK(NextTab(2, 0, -1) == 0);
  CHECK(NextTab(1, -3, 1) == 0);
  CHECK(NextTab(-2, -1, 0) == 0);
}

// HK45: NavFeed's keys exactly (HK43): A, B, the D-pad, the left stick strictly past +-16384.
static void any_nav_key_down_hk45() {
  for (uint16_t b : {kABit, kBBit, kUpBit, kDownBit, kLeftBit, kRightBit}) CHECK(AnyNavKeyDown(P(b)));
  CHECK(AnyNavKeyDown(P(0, 0, 16385)));    // stick up
  CHECK(AnyNavKeyDown(P(0, 0, -16385)));   // stick down
  CHECK(AnyNavKeyDown(P(0, -16385, 0)));   // stick left
  CHECK(AnyNavKeyDown(P(0, 16385, 0)));    // stick right
  CHECK(!AnyNavKeyDown(P(0, 0, 16384)));
  CHECK(!AnyNavKeyDown(P(0, 0, -16384)));
  CHECK(!AnyNavKeyDown(P(0, 16384, 0)));
  CHECK(!AnyNavKeyDown(P(0, -16384, 0)));
  CHECK(!AnyNavKeyDown(P(0, 16384, -16384)));
  for (uint16_t b : {kLBBit, kRBBit, kGuideBit, kStartBit, kBackBit, kLThumbBit, kRThumbBit, kXBit, kYBit}) {
    CHECK(!AnyNavKeyDown(P(b)));
  }
  CHECK(!AnyNavKeyDown(P(kLBBit | kRBBit | kGuideBit)));
  CHECK(!AnyNavKeyDown(P(0)));  // all neutral
}

static bool G(const std::optional<TestGuide>& g, int32_t a, int32_t n, int32_t o, int32_t m) {
  return g && g->inject_at == a && g->inject_for == n && g->toggle_at == o && g->toggle_after == m;
}

// HK48: a,n,o,m: four decimal integers >= 0 (digits only), n > 0, m > 0, nothing else.
static void parse_test_guide_hk48() {
  CHECK(G(ParseTestGuide("10,5,20,30"), 10, 5, 20, 30));
  CHECK(G(ParseTestGuide("0,1,0,1"), 0, 1, 0, 1));
  CHECK(G(ParseTestGuide("007,1,2,3"), 7, 1, 2, 3));
  CHECK(G(ParseTestGuide("2147483647,2147483647,2147483647,2147483647"), 2147483647, 2147483647, 2147483647,
          2147483647));
  for (const char* bad : {"", "1,2,3", "1,2,3,4,5", "1,0,3,4", "1,2,3,0", "-1,2,3,4", "1,-2,3,4", "+1,2,3,4",
                          " 1,2,3,4", "1,2,3,4 ", "1, 2,3,4", "1,,3,4", "1,2,3,", ",1,2,3", "1,2,3,4,", "a,2,3,4",
                          "1.5,2,3,4", "1;2;3;4", "2147483648,1,1,1", "1,1,1,99999999999", "0x10,1,1,1"}) {
    if (ParseTestGuide(bad)) std::printf("  accepted: \"%s\"\n", bad);
    CHECK(!ParseTestGuide(bad));
  }
}

static bool S(TestGuideStep s, Inject inject, bool toggle) { return s.inject == inject && s.toggle == toggle; }
constexpr Inject kNo = Inject::kUnchanged, kOn = Inject::kOn, kOff = Inject::kOff;

// Every frame once, in order: the readable case (equality and >= agree here).
static void schedule_every_frame() {
  TestGuideSchedule s({10, 5, 20, 30});  // inject [10, 15), toggles at 20 and 50
  int ons = 0, offs = 0, toggles = 0, wrong = 0;  // the same check count whatever the code does
  for (int32_t f = -1; f <= 60; ++f) {
    const TestGuideStep st = s.Step(f);
    if (st.inject == kOn && ++ons && f != 10) ++wrong, std::printf("  on at %d\n", f);
    if (st.inject == kOff && ++offs && f != 15) ++wrong, std::printf("  off at %d\n", f);
    if (st.toggle && ++toggles && f != 20 && f != 50) ++wrong, std::printf("  toggle at %d\n", f);
  }
  CHECK(wrong == 0);
  CHECK(ons == 1);
  CHECK(offs == 1);
  CHECK(toggles == 2);
}

// HK47: the poll sees frames jump: the first Step at or past a frame fires, equality is never needed.
static void schedule_jumps() {
  {
    TestGuideSchedule s({10, 5, 20, 30});
    CHECK(S(s.Step(5), kNo, false));
    CHECK(S(s.Step(12), kOn, false));   // jumped into the window
    CHECK(S(s.Step(12), kNo, false));   // a repeated frame: once
    CHECK(S(s.Step(14), kNo, false));
    CHECK(S(s.Step(17), kOff, false));  // jumped past its end
    CHECK(S(s.Step(18), kNo, false));
    CHECK(S(s.Step(19), kNo, false));
    CHECK(S(s.Step(25), kNo, true));    // jumped past o
    CHECK(S(s.Step(26), kNo, false));
    CHECK(S(s.Step(49), kNo, false));
    CHECK(S(s.Step(51), kNo, true));    // jumped past o+m
    CHECK(S(s.Step(52), kNo, false));
    CHECK(S(s.Step(1000), kNo, false));
  }
  {  // a Step from below a to >= a+n gives neither, and nothing later
    TestGuideSchedule s({10, 5, 1000, 1});
    CHECK(S(s.Step(5), kNo, false));
    CHECK(S(s.Step(16), kNo, false));
    CHECK(S(s.Step(17), kNo, false));
    CHECK(S(s.Step(100), kNo, false));
  }
  {  // the first Step ever at exactly a+n: neither
    TestGuideSchedule s({10, 5, 1000, 1});
    CHECK(S(s.Step(15), kNo, false));
    CHECK(S(s.Step(16), kNo, false));
  }
  {  // the window's last frame: on there, off at a+n
    TestGuideSchedule s({10, 5, 1000, 1});
    CHECK(S(s.Step(14), kOn, false));
    CHECK(S(s.Step(14), kNo, false));
    CHECK(S(s.Step(15), kOff, false));
    CHECK(S(s.Step(15), kNo, false));
  }
  {  // a jump past both toggle frames: one toggle per Step, the second at the next Step
    TestGuideSchedule s({1000, 1, 20, 30});
    CHECK(S(s.Step(60), kNo, true));
    CHECK(S(s.Step(60), kNo, true));
    CHECK(S(s.Step(61), kNo, false));
    CHECK(S(s.Step(62), kNo, false));
  }
  {  // latched: the toggle frame seen twice toggles once
    TestGuideSchedule s({1000, 1, 20, 30});
    CHECK(S(s.Step(20), kNo, true));
    CHECK(S(s.Step(20), kNo, false));
    CHECK(S(s.Step(21), kNo, false));
  }
  {  // the inject and a toggle in one Step; frame -1 (no frame hook yet) is before everything
    TestGuideSchedule s({0, 3, 0, 1});
    CHECK(S(s.Step(-1), kNo, false));
    CHECK(S(s.Step(0), kOn, true));
    CHECK(S(s.Step(1), kNo, true));
    CHECK(S(s.Step(2), kNo, false));
    CHECK(S(s.Step(3), kOff, false));
  }
  {  // a+n and o+m past int32_t: compared without overflow
    TestGuideSchedule s({2147483647, 2147483647, 2147483646, 2147483647});
    CHECK(S(s.Step(2147483646), kNo, true));
    CHECK(S(s.Step(2147483647), kOn, false));
    CHECK(S(s.Step(2147483647), kNo, false));
  }
}

// ListenGuard: one frame's input.
static PadFrameIn F(bool listening, bool driving, bool claim_press, bool any_nav_down, bool has_sample = true) {
  PadFrameIn in;
  in.listening = listening;
  in.driving = driving;
  in.claim_press = claim_press;
  in.has_sample = has_sample;
  in.any_nav_down = any_nav_down;
  return in;
}
static bool O(PadFrameOut o, bool claim, bool stop, bool step, bool tab_step) {
  return o.claim == claim && o.stop == stop && o.step == step && o.tab_step == tab_step;
}

// HK45 on every route (fix round 1): a listen's last press is never fed and never steps a tab.
static void listen_guard_escape_route() {
  {  // opened by Escape, a row clicked with the mouse, A pressed on a pad: PollPadListen assigns it, the press claims
    ListenGuard g;
    CHECK(O(g.Step(F(false, false, false, false)), false, false, false, false));
    CHECK(O(g.Step(F(true, false, false, false)), false, false, false, false));  // listening, no pad drives
    CHECK(O(g.Step(F(false, false, true, true)), true, false, false, false));    // ended + claim: A not fed, no tab
    CHECK(O(g.Step(F(false, true, false, true)), false, false, false, true));    // A still held: not fed
    CHECK(O(g.Step(F(false, true, false, false)), false, false, true, true));    // released: feeding resumes
  }
  {  // the same with LB assigned: no nav key, so fed at once, but no tab step on the ending frame
    ListenGuard g;
    CHECK(O(g.Step(F(true, false, false, false)), false, false, false, false));
    CHECK(O(g.Step(F(false, false, true, false)), true, false, true, false));
    CHECK(O(g.Step(F(false, true, false, false)), false, false, true, true));
  }
  {  // never a claim while a listen runs
    ListenGuard g;
    CHECK(O(g.Step(F(true, false, true, true)), false, false, false, false));
  }
  {  // a listen that ended with no claim: a later claim is a fresh press (from no menu key) and is fed
    ListenGuard g;
    CHECK(O(g.Step(F(true, false, false, false)), false, false, false, false));
    CHECK(O(g.Step(F(false, false, false, false)), false, false, false, false));  // ended, nobody pressed
    CHECK(O(g.Step(F(false, false, false, false)), false, false, false, false));
    CHECK(O(g.Step(F(false, false, true, true)), true, false, true, true));
  }
}

static void listen_guard_pad_route() {
  {  // opened by pad: the driving pad listens, assigns A, holds it
    ListenGuard g;
    CHECK(O(g.Step(F(false, true, false, false)), false, false, true, true));
    CHECK(O(g.Step(F(true, true, false, true)), false, true, false, false));   // listening: stopped
    CHECK(O(g.Step(F(true, true, false, false)), false, true, false, false));
    CHECK(O(g.Step(F(false, true, false, true)), false, false, false, false));  // ended: A held, not fed, no tab
    CHECK(O(g.Step(F(false, true, false, true)), false, false, false, true));
    CHECK(O(g.Step(F(false, true, false, false)), false, false, true, true));
    CHECK(O(g.Step(F(false, true, false, true)), false, false, true, true));    // a new press is fed
  }
  {  // the driving pad's read is busy on the ending frame: the next sample still steps no tab and holds
    ListenGuard g;
    CHECK(O(g.Step(F(true, true, false, false)), false, true, false, false));
    CHECK(O(g.Step(F(false, true, false, true, false)), false, false, false, false));
    CHECK(O(g.Step(F(false, true, false, true)), false, false, false, false));
    CHECK(O(g.Step(F(false, true, false, false)), false, false, true, true));
  }
  {  // no listen: every sample fed, every sample may step a tab; no pad drives and none presses: nothing
    ListenGuard g;
    CHECK(O(g.Step(F(false, true, false, true)), false, false, true, true));
    CHECK(O(g.Step(F(false, true, false, false)), false, false, true, true));
    ListenGuard h;
    CHECK(O(h.Step(F(false, false, false, true)), false, false, false, false));
  }
}

// Fix 1 (I2): the slot whose press closed the menu stays neutral to the guest until its buttons are all up (bounded).
static bool HoldsOnly(const CloseHold& h, int slot) {
  bool ok = true;
  for (int s = -1; s <= 4; ++s) ok = ok && (h.Holds(s) == (s == slot));
  return ok;
}
static bool HoldsNone(const CloseHold& h) { return HoldsOnly(h, 99); }

static void close_hold_i2() {
  CHECK(kCloseHoldTicks == 120);  // 120 polls of 16 ms: about 2 s
  {  // A on Close: held at the close -> neutral; still held -> neutral; released -> live
    CloseHold h;
    CHECK(HoldsNone(h));
    h.Start(CloseBy::kPad, 0, kABit);
    CHECK(HoldsOnly(h, 0));
    h.Step(0, PadRead::kOk, kABit);
    CHECK(HoldsOnly(h, 0));
    h.Step(0, PadRead::kOk, kABit | kUpBit);  // another button joins: still held
    CHECK(HoldsOnly(h, 0));
    h.Step(0, PadRead::kOk, kUpBit);  // A up, the D-pad still down: not ALL up yet
    CHECK(HoldsOnly(h, 0));
    h.Step(0, PadRead::kOk, 0);  // all up
    CHECK(HoldsNone(h));
    h.Step(0, PadRead::kOk, kABit);  // a later press is the player's own: live
    CHECK(HoldsNone(h));
  }
  {  // the press already released when the close runs: live at once
    CloseHold h;
    h.Start(CloseBy::kPad, 2, 0);
    CHECK(HoldsNone(h));
  }
  {  // a close by the keyboard or the mouse holds nothing, whatever a pad holds
    CloseHold h;
    h.Start(CloseBy::kKeyboardOrMouse, 0, kABit);
    CHECK(HoldsNone(h));
    h.Start(CloseBy::kKeyboardOrMouse, std::nullopt, kABit);
    CHECK(HoldsNone(h));
  }
  {  // no slot, or one out of 0-3: nothing held
    CloseHold h;
    h.Start(CloseBy::kPad, std::nullopt, kABit);
    CHECK(HoldsNone(h));
    h.Start(CloseBy::kPad, -1, kABit);
    CHECK(HoldsNone(h));
    h.Start(CloseBy::kPad, 4, kABit);
    CHECK(HoldsNone(h));
    h.Start(CloseBy::kPad, 3, kBBit);  // the last slot is a slot
    CHECK(HoldsOnly(h, 3));
  }
  {  // the bound: still neutral after kCloseHoldTicks - 1 polls with the button held, live at the kCloseHoldTicks-th
    CloseHold h;
    h.Start(CloseBy::kPad, 1, kABit);
    for (int i = 0; i < kCloseHoldTicks - 1; ++i) h.Step(1, PadRead::kOk, kABit);
    CHECK(HoldsOnly(h, 1));
    h.Step(1, PadRead::kOk, kABit);
    CHECK(HoldsNone(h));
  }
  {  // busy reads keep the hold and count toward the bound
    CloseHold h;
    h.Start(CloseBy::kPad, 1, kABit);
    h.Step(1, PadRead::kBusy, 0);
    CHECK(HoldsOnly(h, 1));
    for (int i = 0; i < kCloseHoldTicks - 2; ++i) h.Step(1, PadRead::kBusy, 0);
    CHECK(HoldsOnly(h, 1));
    h.Step(1, PadRead::kBusy, 0);
    CHECK(HoldsNone(h));
  }
  {  // the pad unplugged: live (nothing of it reaches the guest anyway)
    CloseHold h;
    h.Start(CloseBy::kPad, 0, kABit);
    h.Step(0, PadRead::kGone, kABit);
    CHECK(HoldsNone(h));
  }
  {  // another slot's polls neither end nor count toward the hold
    CloseHold h;
    h.Start(CloseBy::kPad, 0, kABit);
    for (int i = 0; i < kCloseHoldTicks + 5; ++i) h.Step(1, PadRead::kOk, 0);
    CHECK(HoldsOnly(h, 0));
    h.Step(2, PadRead::kGone, 0);
    CHECK(HoldsOnly(h, 0));
  }
  {  // the Guide button counts as a button (a Guide close holds until Guide is up too)
    CloseHold h;
    h.Start(CloseBy::kPad, 0, kGuideBit);
    CHECK(HoldsOnly(h, 0));
    h.Step(0, PadRead::kOk, kGuideBit);
    CHECK(HoldsOnly(h, 0));
    h.Step(0, PadRead::kOk, 0);
    CHECK(HoldsNone(h));
  }
  {  // a new close replaces the hold, and its bound counts from the new close
    CloseHold h;
    h.Start(CloseBy::kPad, 0, kABit);
    for (int i = 0; i < 100; ++i) h.Step(0, PadRead::kOk, kABit);
    h.Start(CloseBy::kPad, 0, kABit);
    for (int i = 0; i < kCloseHoldTicks - 1; ++i) h.Step(0, PadRead::kOk, kABit);
    CHECK(HoldsOnly(h, 0));
    h.Start(CloseBy::kPad, 2, kXBit);
    CHECK(HoldsOnly(h, 2));
    h.Start(CloseBy::kKeyboardOrMouse, 2, kXBit);
    CHECK(HoldsNone(h));
  }
  {  // Clear (the menu opens again)
    CloseHold h;
    h.Start(CloseBy::kPad, 0, kABit);
    h.Clear();
    CHECK(HoldsNone(h));
  }
}

// ---- QuitNav (HK67, HK68, HK69, HK77) -------------------------------------------------------------------------------
// Every check runs on every route (none sits behind a branch on a result), so a red run and a green run count the
// same checks.

static bool Same(const PadSample& a, const PadSample& b) {
  return a.buttons == b.buttons && a.lx == b.lx && a.ly == b.ly;
}

static void quit_nav_right_on_online_jumps() {
  {
    QuitNav q;
    const QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(kRightBit));
    CHECK(o.jump == Jump::kToQuitGame);
    CHECK(!(o.feed.buttons & kRightBit));
    CHECK(!o.cancel_confirm);
  }
  {
    QuitNav q;  // the stick, just past the threshold; ly (Down) is fed untouched
    const QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(0, 16385, -20000));
    CHECK(o.jump == Jump::kToQuitGame);
    CHECK(Same(o.feed, P(0, 0, -20000)));
  }
  {
    QuitNav q;  // strict: 16384 itself is not Right
    const QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(0, 16384));
    CHECK(o.jump == Jump::kNone);
    CHECK(Same(o.feed, P(0, 16384)));
  }
  {
    QuitNav q;  // HK90: only the jump's direction leaves the feed; A and D-pad Up held on the jump Step stay
    const QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(kRightBit | kABit | kUpBit));
    CHECK(o.jump == Jump::kToQuitGame);
    CHECK(o.feed.buttons == (kABit | kUpBit));
  }
}

static void quit_nav_left_on_quit_jumps_back() {
  {
    QuitNav q;
    const QuitNavOut o = q.Step(Spot::kQuitGame, false, P(kLeftBit));
    CHECK(o.jump == Jump::kToOnlineTab);
    CHECK(!(o.feed.buttons & kLeftBit));
    CHECK(!o.cancel_confirm);
  }
  {
    QuitNav q;
    const QuitNavOut o = q.Step(Spot::kQuitGame, false, P(0, -16385, 20000));
    CHECK(o.jump == Jump::kToOnlineTab);
    CHECK(Same(o.feed, P(0, 0, 20000)));
  }
  {
    QuitNav q;
    const QuitNavOut o = q.Step(Spot::kQuitGame, false, P(0, -16384));
    CHECK(o.jump == Jump::kNone);
    CHECK(Same(o.feed, P(0, -16384)));
  }
}

static void quit_nav_other_spots_never_jump() {
  struct Row {
    Spot spot;
    PadSample s;
  };
  const Row rows[] = {
      {Spot::kQuitGame, P(kRightBit)}, {Spot::kQuitGame, P(0, 20000)},  {Spot::kOther, P(kRightBit)},
      {Spot::kOther, P(0, 20000)},     {Spot::kOnlineTab, P(kLeftBit)}, {Spot::kOnlineTab, P(0, -20000)},
      {Spot::kOther, P(kLeftBit)},     {Spot::kOther, P(0, -20000)},
  };
  for (const Row& r : rows) {
    QuitNav q;
    const QuitNavOut o = q.Step(r.spot, false, r.s);
    CHECK(o.jump == Jump::kNone);
    CHECK(Same(o.feed, r.s));
  }
}

static void quit_nav_jump_needs_a_fresh_press() {
  QuitNav q;
  QuitNavOut o = q.Step(Spot::kOther, false, P(kRightBit));  // Right goes down elsewhere
  CHECK(o.jump == Jump::kNone);
  o = q.Step(Spot::kOnlineTab, false, P(kRightBit));  // still held on reaching the tab: no jump, fed
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(kRightBit)));
  o = q.Step(Spot::kOnlineTab, false, P(0));
  CHECK(o.jump == Jump::kNone);
  o = q.Step(Spot::kOnlineTab, false, P(kRightBit));  // released, then pressed: the jump
  CHECK(o.jump == Jump::kToQuitGame);

  QuitNav l;  // the same for Left from Quit Game, by the stick
  o = l.Step(Spot::kOther, false, P(0, -20000));
  o = l.Step(Spot::kQuitGame, false, P(0, -20000));
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(0, -20000)));
  o = l.Step(Spot::kQuitGame, false, P(0));
  o = l.Step(Spot::kQuitGame, false, P(0, -20000));
  CHECK(o.jump == Jump::kToOnlineTab);
}

static void quit_nav_withholds_until_release() {
  QuitNav q;
  QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(kRightBit));
  CHECK(o.jump == Jump::kToQuitGame);
  const Spot spots[] = {Spot::kQuitGame, Spot::kOther, Spot::kOnlineTab};  // Right held over 3 Steps, any spot
  for (const Spot s : spots) {
    o = q.Step(s, false, P(kRightBit));
    CHECK(o.jump == Jump::kNone);
    CHECK(!(o.feed.buttons & kRightBit));
  }
  o = q.Step(Spot::kOther, false, P(kRightBit, 16384));  // still withheld; a stick not past the threshold stays
  CHECK(Same(o.feed, P(0, 16384)));
  o = q.Step(Spot::kOther, false, P(kRightBit, 30000));  // the stick joins the held D-pad: withheld too
  CHECK(Same(o.feed, P(0, 0)));
  o = q.Step(Spot::kQuitGame, false, P(0));  // Right up: the withhold ends
  CHECK(Same(o.feed, P(0)));
  o = q.Step(Spot::kOther, false, P(kRightBit));  // Right down again elsewhere: fed
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(kRightBit)));

  QuitNav l;  // Left, by the stick
  o = l.Step(Spot::kQuitGame, false, P(0, -20000));
  CHECK(o.jump == Jump::kToOnlineTab);
  o = l.Step(Spot::kOther, false, P(kLeftBit, -16384));  // held by the D-pad; a stick not past the threshold stays
  CHECK(Same(o.feed, P(0, -16384)));
  o = l.Step(Spot::kOther, false, P(0, -20000, 20000));  // held: lx withheld, ly (Up) fed
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(0, 0, 20000)));
  o = l.Step(Spot::kOther, false, P(0, -16000));  // up (not past the threshold): fed as it is
  CHECK(Same(o.feed, P(0, -16000)));
  o = l.Step(Spot::kOther, false, P(0, -20000));
  CHECK(Same(o.feed, P(0, -20000)));
}

static void quit_nav_confirm_blocks_jumps() {
  {
    QuitNav q;
    QuitNavOut o = q.Step(Spot::kOnlineTab, true, P(kRightBit));
    CHECK(o.jump == Jump::kNone);
    CHECK(!o.cancel_confirm);
    CHECK(Same(o.feed, P(kRightBit)));
    o = q.Step(Spot::kOnlineTab, false, P(kRightBit));  // the confirm closes with Right still held: no fresh press
    CHECK(o.jump == Jump::kNone);
    CHECK(Same(o.feed, P(kRightBit)));
  }
  {
    QuitNav q;
    const QuitNavOut o = q.Step(Spot::kQuitGame, true, P(kLeftBit));
    CHECK(o.jump == Jump::kNone);
    CHECK(Same(o.feed, P(kLeftBit)));
  }
}

static void quit_nav_b_cancels_confirm_and_is_withheld() {
  QuitNav q;
  QuitNavOut o = q.Step(Spot::kOther, true, P(kBBit | kABit));  // B pressed with A held: only B leaves the feed
  CHECK(o.cancel_confirm);
  CHECK(o.jump == Jump::kNone);
  CHECK(o.feed.buttons == kABit);
  o = q.Step(Spot::kOther, false, P(kBBit));  // B held, the confirm now closed
  CHECK(!o.cancel_confirm);
  CHECK(!(o.feed.buttons & kBBit));
  o = q.Step(Spot::kOther, false, P(0));  // B up: the withhold ends
  CHECK(Same(o.feed, P(0)));
  o = q.Step(Spot::kOther, false, P(kBBit));  // a later B with the confirm closed: fed
  CHECK(Same(o.feed, P(kBBit)));

  QuitNav h;  // B held while the confirm stays open: one cancel per press
  o = h.Step(Spot::kOther, true, P(kBBit));
  CHECK(o.cancel_confirm);
  o = h.Step(Spot::kOther, true, P(kBBit));
  CHECK(!o.cancel_confirm);
  CHECK(!(o.feed.buttons & kBBit));
}

static void quit_nav_b_without_confirm_is_fed() {
  QuitNav q;
  QuitNavOut o = q.Step(Spot::kOther, false, P(kBBit));
  CHECK(!o.cancel_confirm);
  CHECK(Same(o.feed, P(kBBit)));
  o = q.Step(Spot::kOther, true, P(kBBit));  // held as the confirm opens: no fresh press, fed
  CHECK(!o.cancel_confirm);
  CHECK(Same(o.feed, P(kBBit)));
}

static void quit_nav_reset_forgets_held() {
  QuitNav q;
  QuitNavOut o = q.Step(Spot::kOther, false, P(kRightBit));
  q.Reset();
  o = q.Step(Spot::kOnlineTab, false, P(kRightBit));  // held across Reset counts as new (as NavFeed after Stop)
  CHECK(o.jump == Jump::kToQuitGame);

  QuitNav b;
  o = b.Step(Spot::kOther, false, P(kBBit));
  b.Reset();
  o = b.Step(Spot::kOther, true, P(kBBit));
  CHECK(o.cancel_confirm);
}

static void quit_nav_stick_and_dpad_are_one_key() {
  {
    QuitNav q;  // D-pad first, the stick added
    QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(kRightBit));
    CHECK(o.jump == Jump::kToQuitGame);
    o = q.Step(Spot::kOnlineTab, false, P(kRightBit, 20000));  // a second-key version jumps again here
    CHECK(o.jump == Jump::kNone);
    CHECK(!(o.feed.buttons & kRightBit));
    CHECK(o.feed.lx == 0);
    o = q.Step(Spot::kOnlineTab, false, P(0, 20000));  // the D-pad lets go, the stick still holds it
    CHECK(o.jump == Jump::kNone);
    CHECK(Same(o.feed, P(0, 0)));
  }
  {
    QuitNav q;  // the stick first, the D-pad added
    QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(0, 20000));
    CHECK(o.jump == Jump::kToQuitGame);
    o = q.Step(Spot::kOnlineTab, false, P(kRightBit, 20000));
    CHECK(o.jump == Jump::kNone);
    CHECK(!(o.feed.buttons & kRightBit));
    CHECK(o.feed.lx == 0);
  }
}

static void quit_nav_reset_clears_withholds() {
  QuitNav q;
  QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(kRightBit));  // set-up: the jump, Right withheld (HK90)
  CHECK(o.jump == Jump::kToQuitGame);
  CHECK(!(o.feed.buttons & kRightBit));
  q.Reset();
  o = q.Step(Spot::kOther, false, P(kRightBit));  // a version that keeps the withhold drops Right here
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(kRightBit)));

  QuitNav l;
  o = l.Step(Spot::kQuitGame, false, P(kLeftBit));  // set-up: the jump back, Left withheld
  CHECK(o.jump == Jump::kToOnlineTab);
  CHECK(!(o.feed.buttons & kLeftBit));
  l.Reset();
  o = l.Step(Spot::kOther, false, P(kLeftBit));
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(kLeftBit)));

  QuitNav b;
  o = b.Step(Spot::kOther, true, P(kBBit));  // set-up: the cancel, B withheld (HK90)
  CHECK(o.cancel_confirm);
  CHECK(!(o.feed.buttons & kBBit));
  b.Reset();
  o = b.Step(Spot::kOther, false, P(kBBit));
  CHECK(!o.cancel_confirm);
  CHECK(Same(o.feed, P(kBBit)));
}

// Final-review fix wave F1(a) (HK94): the opposite direction pressed while a jump's direction is still withheld. The
// header's rules are per direction: the Left press on Quit Game jumps back although Right is withheld, both directions
// are then withheld, and each withhold ends only at a Step where its own direction is up.
static void quit_nav_opposite_press_during_withhold() {
  QuitNav q;
  QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(kRightBit));  // set-up: the jump, Right withheld
  CHECK(o.jump == Jump::kToQuitGame);
  o = q.Step(Spot::kQuitGame, false, P(kRightBit | kLeftBit));  // Right still held, Left pressed: the jump back
  CHECK(o.jump == Jump::kToOnlineTab);  // a version where a withhold blocks jumps gives kNone here
  CHECK(!o.cancel_confirm);
  CHECK(Same(o.feed, P(0)));  // a version with one withhold at a time (the new replaces the old) feeds Right here
  o = q.Step(Spot::kOnlineTab, false, P(kRightBit | kLeftBit));  // both held: no press, both withheld
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(0)));
  o = q.Step(Spot::kOnlineTab, false, P(kRightBit));  // Left up: Left's withhold ends, Right's stays
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(0)));
  o = q.Step(Spot::kOnlineTab, false, P(kRightBit | kLeftBit));  // Left again (no jump from the tab): fed, Right not
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(kLeftBit)));  // a version where one direction's release ends both withholds feeds Right too
  o = q.Step(Spot::kOnlineTab, false, P(0));
  o = q.Step(Spot::kOnlineTab, false, P(kRightBit));  // both released, then Right pressed: the jump again
  CHECK(o.jump == Jump::kToQuitGame);

  QuitNav s;  // the stick holds Right, the D-pad presses Left
  o = s.Step(Spot::kOnlineTab, false, P(0, 20000));
  CHECK(o.jump == Jump::kToQuitGame);
  o = s.Step(Spot::kQuitGame, false, P(kLeftBit, 20000));
  CHECK(o.jump == Jump::kToOnlineTab);
  CHECK(Same(o.feed, P(0, 0)));  // the stick's Right and the D-pad's Left both leave the feed

  QuitNav l;  // the mirror: Right pressed on the Online tab while the jump back's Left is withheld
  o = l.Step(Spot::kQuitGame, false, P(kLeftBit));
  CHECK(o.jump == Jump::kToOnlineTab);
  o = l.Step(Spot::kOnlineTab, false, P(kLeftBit | kRightBit));
  CHECK(o.jump == Jump::kToQuitGame);
  CHECK(Same(o.feed, P(0)));
}

// Final-review fix wave F1(b) (HK94): the withholds do not depend on confirm_open. A withhold set before the confirm
// opens holds while it is open, ends there at a Step where its direction is up, and one still held when the confirm
// closes holds on.
static void quit_nav_withhold_while_confirm_open() {
  QuitNav q;
  QuitNavOut o = q.Step(Spot::kOnlineTab, false, P(kRightBit));  // set-up: the jump, Right withheld
  CHECK(o.jump == Jump::kToQuitGame);
  o = q.Step(Spot::kQuitGame, true, P(kRightBit | kABit));  // the confirm opens with Right held: withheld, A fed
  CHECK(o.jump == Jump::kNone);
  CHECK(!o.cancel_confirm);
  CHECK(Same(o.feed, P(kABit)));  // a version that withholds only with the confirm closed feeds Right here
  o = q.Step(Spot::kOther, true, P(kRightBit, 30000));  // the stick joins inside the confirm: withheld too
  CHECK(Same(o.feed, P(0, 0)));
  o = q.Step(Spot::kOther, true, P(0));  // Right up with the confirm open: the withhold ends
  CHECK(Same(o.feed, P(0)));
  o = q.Step(Spot::kOther, true, P(kRightBit));  // a fresh Right in the confirm: no jump, fed
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(kRightBit)));  // a version that ends withholds only with the confirm closed drops Right here

  QuitNav l;
  o = l.Step(Spot::kQuitGame, false, P(kLeftBit));  // set-up: the jump back, Left withheld
  CHECK(o.jump == Jump::kToOnlineTab);
  o = l.Step(Spot::kOther, true, P(kLeftBit | kBBit));  // in the confirm, Left held, B pressed: the cancel
  CHECK(o.cancel_confirm);
  CHECK(o.jump == Jump::kNone);
  CHECK(Same(o.feed, P(0)));  // Left and B both withheld
  o = l.Step(Spot::kOther, false, P(kLeftBit));  // the confirm closed with Left held, B up: B's withhold ends
  CHECK(!o.cancel_confirm);
  CHECK(Same(o.feed, P(0)));  // Left's withhold, set before the confirm, still holds
  o = l.Step(Spot::kOther, false, P(kLeftBit | kBBit));  // a later B with the confirm closed: fed; Left still not
  CHECK(Same(o.feed, P(kBBit)));
}

int main() {
  std::setvbuf(stdout, nullptr, _IONBF, 0);  // every FAIL line is out before any crash
  std::printf("pad_menu_host_test: start\n");
  button_constants_match_xinput();
  guide_edge_once_per_press();
  guide_press_without_focus_never_toggles_later();
  guide_release_with_focus_rearms();
  guide_release_without_focus_rearms();
  guide_held_at_creation_never_toggles_until_released();
  guide_disabled_ignores_presses_and_rearms_after_reenable();
  guide_reenable_while_held_does_not_toggle_until_released();
  nav_edges_from_buttons_and_stick();
  nav_stick_threshold_boundaries();
  nav_dpad_and_stick_same_direction_one_down();
  nav_opposite_directions_both_down();
  nav_held_direction_is_one_down();
  nav_event_order_is_enum_order();
  nav_ignores_other_buttons();
  nav_releases_all_on_stop();
  nav_stop_then_step_with_held_key_feeds_down_again();
  tab_step_edges();
  next_tab_wraps();
  next_tab_seven_tabs();
  next_tab_out_of_range_current();
  next_tab_empty_count();
  any_nav_key_down_hk45();
  parse_test_guide_hk48();
  schedule_every_frame();
  schedule_jumps();
  listen_guard_escape_route();
  listen_guard_pad_route();
  close_hold_i2();
  quit_nav_right_on_online_jumps();
  quit_nav_left_on_quit_jumps_back();
  quit_nav_other_spots_never_jump();
  quit_nav_jump_needs_a_fresh_press();
  quit_nav_withholds_until_release();
  quit_nav_confirm_blocks_jumps();
  quit_nav_b_cancels_confirm_and_is_withheld();
  quit_nav_b_without_confirm_is_fed();
  quit_nav_reset_forgets_held();
  quit_nav_stick_and_dpad_are_one_key();
  quit_nav_reset_clears_withholds();
  quit_nav_opposite_press_during_withhold();
  quit_nav_withhold_while_confirm_open();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
