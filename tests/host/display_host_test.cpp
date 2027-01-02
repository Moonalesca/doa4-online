// Host test for src/doa4_display.cpp. Built and run by run_display_test.bat.

#include "../../src/doa4_display.h"

#include <cstdio>
#include <string>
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

using namespace doa4::display;

static void TestFpsMeter() {
  FpsMeter m;
  CHECK(m.Text() == "FPS --");
  m.Sample(1000, 10.0);
  CHECK(m.Text() == "FPS --");  // one sample is no rate
  m.Sample(1010, 10.25);
  CHECK(m.Text() == "FPS --");  // a quarter of a second is not a window yet
  m.Sample(1030, 10.5);         // 30 swaps in 0.5 s, from the first sample and not from the last (NOT 80)
  CHECK(m.Text() == "FPS 60");
  m.Sample(1044, 11.0);  // 14 swaps in 0.5 s: the window restarted at the last value, rounded
  CHECK(m.Text() == "FPS 28");
  m.Sample(1059, 11.5 + 0.0);  // 15 swaps in 0.5 s
  CHECK(m.Text() == "FPS 30");
  // Inside a window the shown value stays.
  m.Sample(5000, 11.6);
  CHECK(m.Text() == "FPS 30");

  // 59.9 rounds to 60; a long gap (the window was not painted) is averaged over the gap.
  FpsMeter r;
  r.Sample(0, 0.0);
  r.Sample(599, 10.0);
  CHECK(r.Text() == "FPS 60");

  // The counter wraps at 2^32.
  FpsMeter w;
  w.Sample(0xFFFFFFF0u, 1.0);
  w.Sample(14, 1.5);  // 30 swaps
  CHECK(w.Text() == "FPS 60");

  // A stopped game reads 0, not the last value.
  FpsMeter s;
  s.Sample(10, 1.0);
  s.Sample(40, 1.5);
  CHECK(s.Text() == "FPS 60");
  s.Sample(40, 2.0);
  CHECK(s.Text() == "FPS 0");
}

static void TestCursor() {
  // Every combination of the five inputs.
  for (int bits = 0; bits < 32; ++bits) {
    CursorInputs in;
    in.focused = bits & 1;
    in.menu_open = bits & 2;
    in.setup_open = bits & 4;
    in.sdk_overlay_open = bits & 8;
    in.mnk_mode = bits & 16;
    const CursorAction expected = in.mnk_mode ? CursorAction::kLeave
                                  : (in.focused && !in.menu_open && !in.setup_open && !in.sdk_overlay_open)
                                      ? CursorAction::kHide
                                      : CursorAction::kShow;
    CHECK(DecideCursor(in) == expected);
  }
  // The named cases, spelled out.
  CursorInputs playing;
  playing.focused = true;
  CHECK(DecideCursor(playing) == CursorAction::kHide);
  CursorInputs away;
  CHECK(DecideCursor(away) == CursorAction::kShow);
  CursorInputs menu = playing;
  menu.menu_open = true;
  CHECK(DecideCursor(menu) == CursorAction::kShow);
}

// An SDK XAM dialog (the first-run "Select a Device" message box, the keyboard, ...) needs the mouse like the Esc menu.
static void cursor_shows_over_xam_dialog() {
  CursorInputs in;
  in.focused = true;
  in.xam_dialog_open = true;
  CHECK(DecideCursor(in) == CursorAction::kShow);
}
static void cursor_hides_after_xam_dialog_closes() {
  CursorInputs in;
  in.focused = true;
  in.xam_dialog_open = true;
  in.xam_dialog_open = false;  // closed: back to playing
  CHECK(DecideCursor(in) == CursorAction::kHide);
}
static void cursor_mnk_beats_xam_dialog() {
  CursorInputs in;
  in.focused = true;
  in.mnk_mode = true;
  in.xam_dialog_open = true;
  CHECK(DecideCursor(in) == CursorAction::kLeave);
}
static void cursor_unfocused_xam_dialog_shows() {
  CursorInputs in;
  in.xam_dialog_open = true;
  CHECK(DecideCursor(in) == CursorAction::kShow);
}

// The name the user chose for the window (rebrand 2026-11-05); the exe keeps its name.
static void TestWindowTitle() { CHECK(std::string(kWindowTitle) == "Dead or Alive 4 Online"); }

// The Output size row's lists (Game tab).
static std::vector<std::string> Labels(const OutputSizeList& l) {
  std::vector<std::string> out;
  for (const auto& e : l.entries) out.push_back(e.label);
  return out;
}

static void TestRefreshText() {
  CHECK(RefreshText(60.0) == "60");
  CHECK(RefreshText(59.94) == "59.94");
  CHECK(RefreshText(59.940059) == "59.94");
  CHECK(RefreshText(164.834) == "164.83");
  CHECK(RefreshText(59.9) == "59.90");  // fractional: two decimals
  CHECK(RefreshText(59.999) == "60");   // rounds to a whole rate
  CHECK(RefreshText(144.0) == "144");
}

static void TestWindowedSizeList() {
  // A work area that fits only 1280x720 and 1600x900 (the SDK gives them largest first); the current size is one of them.
  OutputSizeList l = WindowedSizeList({{1600, 900}, {1280, 720}}, 1600, 900);
  CHECK((Labels(l) == std::vector<std::string>{"1280 x 720", "1600 x 900"}));
  CHECK(l.selected == 1);
  CHECK(l.entries[0].value == "1280x720" && l.entries[0].width == 1280 && l.entries[0].height == 720);
  CHECK(l.entries[1].value == "1600x900");

  // A current size that is not in the list is shown, selected, at its place by size.
  l = WindowedSizeList({{1920, 1080}, {1600, 900}, {1280, 720}}, 1700, 950);
  CHECK((Labels(l) == std::vector<std::string>{"1280 x 720", "1600 x 900", "1700 x 950", "1920 x 1080"}));
  CHECK(l.selected == 2);
  CHECK(l.entries[2].value == "1700x950");
  // ...also below and above every entry.
  l = WindowedSizeList({{1600, 900}, {1280, 720}}, 800, 600);
  CHECK(l.selected == 0 && l.entries.size() == 3 && l.entries[0].label == "800 x 600");
  l = WindowedSizeList({{1600, 900}, {1280, 720}}, 3000, 2000);
  CHECK(l.selected == 2 && l.entries.size() == 3 && l.entries[2].label == "3000 x 2000");

  // An empty SDK list (no window yet) still shows the current size; an unknown current size selects nothing.
  l = WindowedSizeList({}, 1280, 720);
  CHECK((Labels(l) == std::vector<std::string>{"1280 x 720"}) && l.selected == 0);
  l = WindowedSizeList({{1280, 720}}, 0, 0);
  CHECK(l.entries.size() == 1 && l.selected == -1);
  // A duplicate in the SDK list is one entry.
  l = WindowedSizeList({{1280, 720}, {1280, 720}}, 1280, 720);
  CHECK(l.entries.size() == 1);
}

static void TestExclusiveSizeList() {
  const std::vector<ExclusiveMode> modes = {{2560, 1440, 164.834, "2560x1440@164.834"},
                                            {1920, 1080, 59.94, "1920x1080@59.94"},
                                            {1920, 1080, 60.0, "1920x1080@60"}};
  // Saved "": the desktop entry first and selected; a fractional rate shows two decimals, a whole one none.
  OutputSizeList l = ExclusiveSizeList(modes, "");
  CHECK((Labels(l) == std::vector<std::string>{"Desktop (current mode)", "2560 x 1440 @ 164.83 Hz",
                                                "1920 x 1080 @ 59.94 Hz", "1920 x 1080 @ 60 Hz"}));
  CHECK(l.selected == 0);
  CHECK(l.entries[0].value.empty());
  CHECK(l.entries[2].value == "1920x1080@59.94");  // the saved text is the SDK's, not the label's
  CHECK(l.entries[2].width == 1920 && l.entries[2].height == 1080);
  // A saved mode is selected by its text.
  l = ExclusiveSizeList(modes, "1920x1080@60");
  CHECK(l.selected == 3);
  l = ExclusiveSizeList(modes, "1920x1080@59.94");
  CHECK(l.selected == 2);
  // A saved mode the monitor does not offer falls back to the desktop entry, as the SDK does.
  l = ExclusiveSizeList(modes, "800x600@60");
  CHECK(l.selected == 0);
  // No modes at all: the desktop entry alone.
  l = ExclusiveSizeList({}, "1920x1080@60");
  CHECK(l.entries.size() == 1 && l.selected == 0 && l.entries[0].label == "Desktop (current mode)");
}

// Task 10 fix round 1 (review I1): when the menu builds the exclusive mode list. The full table, then the cases by name.
static void TestExclusiveModesStep() {
  // arguments: (first_frame, attempted this opening, built, from_active, exclusive_active)
  int builds = 0, builds_after_attempt = 0;
  for (int first = 0; first < 2; ++first) {
    for (int attempted = 0; attempted < 2; ++attempted) {
      for (int built = 0; built < 2; ++built) {
        for (int from_active = 0; from_active < 2; ++from_active) {
          for (int active = 0; active < 2; ++active) {
            const bool build = ExclusiveModesStep(first, attempted, built, from_active, active) == ModesStep::kBuild;
            const bool want = !attempted && (active ? !built : (first || !built || from_active));
            CHECK(build == want);
            builds += build ? 1 : 0;
            builds_after_attempt += (build && attempted) ? 1 : 0;
          }
        }
      }
    }
  }
  // not yet attempted: exclusive off 7 of 8 (all but a later frame with a list made while off), exclusive on the 4
  // without a list; once attempted in this opening: never
  CHECK(builds == 7 + 4 && builds_after_attempt == 0);
  // exclusive off, the opening's first frame: a fresh list, even with one kept
  CHECK(ExclusiveModesStep(true, false, true, false, false) == ModesStep::kBuild);
  // exclusive off, later frames: use the list this opening made
  CHECK(ExclusiveModesStep(false, true, true, false, false) == ModesStep::kUse);
  // exclusive off with only a list made during exclusive, not yet attempted this opening: replace it
  CHECK(ExclusiveModesStep(false, false, true, true, false) == ModesStep::kBuild);
  // the I1 case: an opening while exclusive at a non-desktop mode, a list from before the entry kept: use it, NEVER list
  // during exclusive (its desktop entry would be the scaled 2560x1440 @ 59 Hz)
  CHECK(ExclusiveModesStep(true, false, true, false, true) == ModesStep::kUse);
  CHECK(ExclusiveModesStep(false, false, true, false, true) == ModesStep::kUse);
  // the game started in exclusive: no list yet, build one during exclusive (the desktop entry dropped), then use it
  CHECK(ExclusiveModesStep(true, false, false, false, true) == ModesStep::kBuild);
  CHECK(ExclusiveModesStep(false, true, true, true, true) == ModesStep::kUse);
  // re-review 2: a listing that failed (attempted, still nothing built) is NOT tried again on the next frames of the
  // opening, exclusive off or on; the next opening (attempted false again) tries once more
  CHECK(ExclusiveModesStep(false, true, false, false, false) == ModesStep::kUse);
  CHECK(ExclusiveModesStep(false, true, false, false, true) == ModesStep::kUse);
  CHECK(ExclusiveModesStep(true, false, false, false, false) == ModesStep::kBuild);
}

static void TestDropModeText() {
  std::vector<ExclusiveMode> modes = {{2560, 1440, 164.834, "2560x1440@164.834"},
                                      {2560, 1440, 59.951, "2560x1440@59.951"},
                                      {1920, 1080, 60.0, "1920x1080@60"}};
  DropModeText(modes, "2560x1440@59.951");
  CHECK(modes.size() == 2 && modes[0].text == "2560x1440@164.834" && modes[1].text == "1920x1080@60");
  DropModeText(modes, "1280x720@60");  // not listed: nothing changes
  CHECK(modes.size() == 2);
  // the dropped entry is no longer offered by the row; "Desktop (current mode)" still leads it
  const OutputSizeList l = ExclusiveSizeList(modes, "");
  CHECK(l.entries.size() == 3 && l.entries[0].value.empty());
  for (const OutputSizeEntry& e : l.entries) CHECK(e.value != "2560x1440@59.951");
}

// The title's update notice (Task 12 fix round 2): 1.3x Task 15's box, inside the band between PRESS START and the
// copyright line with its margins, shrunk only when it would not fit. Task 15's box at 720 (ProggyTiny 10 px, padding
// 8 x 8): 10 * 1.35 + 2 * 8 = 29.5 high.
static bool Near(float a, float b) { return a > b - 0.001f && a < b + 0.001f; }
static void TestNoticeLayout() {
  CHECK(Near(kNoticeBandTop * 720.0f, 556.5f) && Near(kNoticeBandBottom * 720.0f, 604.0f));
  CHECK(Near(kNoticeMargin * 720.0f, 2.0f) && Near(kNoticeBaseFontScale, 1.35f) && Near(kNoticeScale, 1.3f));
  const auto height = [](const NoticeLayout& l) { return 10.0f * l.font_scale + 2.0f * l.pad_y; };
  const auto inside = [&](const NoticeLayout& l, float h) {  // the box, margins included, within the band
    const float top = l.center_y - height(l) / 2, bottom = l.center_y + height(l) / 2;
    return top >= (kNoticeBandTop + kNoticeMargin) * h - 0.001f && bottom <= (kNoticeBandBottom - kNoticeMargin) * h + 0.001f;
  };
  // 1280x720 at 100 %: 1.3x everything (38.35 high, NOT 29.5), centred at 580.25 (NOT Task 15's 584: its bottom would be
  // 603.2, inside the copyright's margin), 4.6 clear of each band edge
  const NoticeLayout a = NoticeLayoutFor(720.0f, 10.0f, 8.0f, 8.0f);
  CHECK(Near(a.font_scale, 1.35f * 1.3f) && Near(a.pad_x, 10.4f) && Near(a.pad_y, 10.4f));
  CHECK(Near(height(a), 29.5f * 1.3f));
  CHECK(Near(a.center_y, 580.25f));
  CHECK(inside(a, 720.0f));
  // 2560x1440 at 100 %: the same box (ImGui units are not scaled with the window), centred at 1160.5
  const NoticeLayout b = NoticeLayoutFor(1440.0f, 10.0f, 8.0f, 8.0f);
  CHECK(Near(b.font_scale, 1.755f) && Near(b.pad_y, 10.4f) && Near(b.center_y, 1160.5f) && inside(b, 1440.0f));
  // 1280x720 at 150 % (480 high): the band less margins is 29 high: text and padding shrink together to exactly that
  const NoticeLayout c = NoticeLayoutFor(480.0f, 10.0f, 8.0f, 8.0f);
  CHECK(Near(height(c), (47.5f - 4.0f) * 480.0f / 720.0f));
  CHECK(c.font_scale < 1.755f && Near(c.pad_y / c.font_scale, 10.4f / 1.755f) && Near(c.pad_x, c.pad_y));
  CHECK(inside(c, 480.0f));
  // the edge: the display height at which 1.3x just fits (38.35 = 43.5 * h / 720 -> h = 634.76) is not shrunk, a little
  // below it is
  const float edge = 38.35f * 720.0f / 43.5f;
  CHECK(Near(NoticeLayoutFor(edge + 0.5f, 10.0f, 8.0f, 8.0f).font_scale, 1.755f));
  CHECK(NoticeLayoutFor(edge - 0.5f, 10.0f, 8.0f, 8.0f).font_scale < 1.755f);

  // Stacked 2-line notice (update + outdated imports) in the same band.
  const auto height2 = [](const NoticeLayout& l) { return 2.0f * 10.0f * l.font_scale + l.line_gap + 2.0f * l.pad_y; };
  const auto inside2 = [&](const NoticeLayout& l, float h) {
    const float top = l.center_y - height2(l) / 2, bottom = l.center_y + height2(l) / 2;
    return top >= (kNoticeBandTop + kNoticeMargin) * h - 0.001f && bottom <= (kNoticeBandBottom - kNoticeMargin) * h + 0.001f;
  };
  // lines <= 1 keeps the exact 1-line layout (line_gap = 0).
  const NoticeLayout one = NoticeLayoutFor(720.0f, 10.0f, 8.0f, 8.0f, 1, 4.0f);
  CHECK(Near(one.font_scale, a.font_scale) && Near(one.pad_x, a.pad_x) && Near(one.pad_y, a.pad_y) &&
        Near(one.line_gap, 0.0f));
  // 2560x1440 (room = 87): 2 lines unshrunk (2*17.55 + 5.2 + 20.8 = 61.1 <= 87).
  const NoticeLayout two_1440 = NoticeLayoutFor(1440.0f, 10.0f, 8.0f, 8.0f, 2, 4.0f);
  CHECK(Near(two_1440.font_scale, 1.755f) && Near(two_1440.pad_y, 10.4f) && Near(two_1440.line_gap, 5.2f));
  CHECK(Near(height2(two_1440), 61.1f) && inside2(two_1440, 1440.0f));
  // 1280x720 (room = 43.5): 2 lines shrink proportionally to fit inside the band without clipping.
  const NoticeLayout two_720 = NoticeLayoutFor(720.0f, 10.0f, 8.0f, 8.0f, 2, 4.0f);
  CHECK(two_720.font_scale < 1.755f && Near(height2(two_720), 43.5f));
  CHECK(Near(two_720.pad_y / two_720.font_scale, 10.4f / 1.755f));
  CHECK(Near(two_720.line_gap / two_720.font_scale, 5.2f / 1.755f));
  CHECK(inside2(two_720, 720.0f));
  // 1280x720 at 150% DPI (480 high, room = 29): still fits cleanly inside the band.
  const NoticeLayout two_480 = NoticeLayoutFor(480.0f, 10.0f, 8.0f, 8.0f, 2, 4.0f);
  CHECK(Near(height2(two_480), (47.5f - 4.0f) * 480.0f / 720.0f) && inside2(two_480, 480.0f));

  // Horizontal fit helper: keeps scale when box fits, shrinks when text + 2*pad_x exceeds max_box_w.
  CHECK(Near(FitNoticeScaleForWidth(1.755f, 400.0f, 10.0f, 1200.0f), 1.755f));
  CHECK(Near(FitNoticeScaleForWidth(1.755f, 1000.0f, 10.0f, 520.0f), 1.755f * 500.0f / 1000.0f));
  CHECK(Near(FitNoticeScaleForWidth(1.5f, 0.0f, 10.0f, 500.0f), 1.5f));
  CHECK(Near(FitNoticeScaleForWidth(1.5f, 600.0f, 10.0f, 20.0f), 1.5f));
}

// The match box (match-box plan Task 2): centred at 5 % of the 16:9 picture's height, text 16/720 of it, never below
// scale 1. Within 0.01.
static bool Near2(float a, float b) { return a > b - 0.01f && a < b + 0.01f; }
static bool IsLayout(const MatchBoxLayout& l, float cx, float cy, float scale, const char* name) {
  const bool ok = Near2(l.center_x, cx) && Near2(l.center_y, cy) && Near2(l.font_scale, scale);
  if (!ok) {
    std::printf("   %s: got (%.4f, %.4f, %.4f), want (%.4f, %.4f, %.4f)\n", name, l.center_x, l.center_y, l.font_scale, cx, cy,
                scale);
  }
  return ok;
}
static void TestMatchBoxLayout() {
  std::printf("-- TestMatchBoxLayout\n");
  CHECK(Near2(kMatchBoxCenter * 720.0f, 36.0f) && Near2(kMatchBoxText * 720.0f, 16.0f));  // ml_constants
  CHECK(IsLayout(MatchBoxLayoutFor(1280, 720, 13, true), 640, 36, 16.0f / 13, "ml_1280x720"));
  CHECK(IsLayout(MatchBoxLayoutFor(1920, 1080, 13, true), 960, 54, 24.0f / 13, "ml_1920x1080"));
  CHECK(IsLayout(MatchBoxLayoutFor(2560, 1080, 13, true), 1280, 54, 24.0f / 13, "ml_2560x1080"));  // pillarbox
  // 4:3 letterboxed: the picture is 1024x576 from y 96
  CHECK(IsLayout(MatchBoxLayoutFor(1024, 768, 13, true), 512, 124.8f, 1.0f, "ml_1024x768_letterbox"));
  // 5:4 letterboxed: the picture is 1280x720 from y 152
  CHECK(IsLayout(MatchBoxLayoutFor(1280, 1024, 13, true), 640, 188, 16.0f / 13, "ml_1280x1024_letterbox"));
  CHECK(Near2(MatchBoxLayoutFor(853, 480, 13, true).font_scale, 1.0f));  // ml_853x480_floor
  CHECK(IsLayout(MatchBoxLayoutFor(1024, 768, 13, false), 512, 38.4f, 17.0667f / 13, "ml_1024x768_no_letterbox"));
  CHECK(Near2(MatchBoxLayoutFor(1280, 720, 10, true).font_scale, 1.6f));  // ml_font10
  // a picture whose scale is below 1: the floor, and the centre still from the picture
  CHECK(IsLayout(MatchBoxLayoutFor(640, 360, 13, true), 320, 18, 1.0f, "ml_640x360_floor"));
}

static void TestFriendToastLayout() {
  std::printf("-- TestFriendToastLayout\n");
  CHECK(Near2(kFriendToastBottomMargin * 720.0f, 24.0f));
  CHECK(Near2(kFriendToastText * 720.0f, 18.0f) && Near2(kFriendToastMinScale, 1.25f));
  // 1280x720 at 13px font: anchored bottom-center (640, 696), scaled 18/13 (~1.38x)
  const FriendToastLayout a = FriendToastLayoutFor(1280, 720, 13, true);
  CHECK(Near2(a.center_x, 640.0f) && Near2(a.bottom_y, 696.0f) && Near2(a.font_scale, 18.0f / 13.0f));
  CHECK(Near2(a.wrap_w, 1280.0f * 0.45f) && Near2(a.pad_x, 16.0f) && Near2(a.pad_y, 11.0f));
  // 1920x1080 at 13px font: anchored (960, 1044), scaled 27/13 (~2.08x)
  const FriendToastLayout b = FriendToastLayoutFor(1920, 1080, 13, true);
  CHECK(Near2(b.center_x, 960.0f) && Near2(b.bottom_y, 1044.0f) && Near2(b.font_scale, 27.0f / 13.0f));
  // 2560x1080 pillarboxed (16:9 picture is 1920x1080 at x0=320): centered at 1280
  const FriendToastLayout c = FriendToastLayoutFor(2560, 1080, 13, true);
  CHECK(Near2(c.center_x, 1280.0f) && Near2(c.bottom_y, 1044.0f) && Near2(c.font_scale, 27.0f / 13.0f));
  // 1024x768 letterboxed (16:9 picture is 1024x576 at y0=96): bottom_y above bottom letterbox bar
  const FriendToastLayout d = FriendToastLayoutFor(1024, 768, 13, true);
  CHECK(Near2(d.center_x, 512.0f) && Near2(d.bottom_y, 96.0f + 576.0f * (1.0f - kFriendToastBottomMargin)));
  CHECK(Near2(d.font_scale, std::max(kFriendToastMinScale, 576.0f * kFriendToastText / 13.0f)));
  // Small window floor: never below kFriendToastMinScale
  const FriendToastLayout e = FriendToastLayoutFor(640, 360, 13, true);
  CHECK(Near2(e.font_scale, kFriendToastMinScale) && Near2(e.wrap_w, 288.0f));
  // 1024x768 non-letterboxed: uses full display rect
  const FriendToastLayout f = FriendToastLayoutFor(1024, 768, 13, false);
  CHECK(Near2(f.bottom_y, 768.0f * (1.0f - kFriendToastBottomMargin)));
}

// The Esc menu's width (Task 12 fix round 2).
static void TestMenuWidth() {
  // ImGui's radio button / checkbox: square + inner spacing + label; no label, the square alone (NOT square + spacing)
  CHECK(Near(ToggleWidth(19.0f, 4.0f, 100.0f), 123.0f));
  CHECK(Near(ToggleWidth(19.0f, 4.0f, 0.0f), 19.0f));
  // one spacing between each two items (NOT one per item)
  CHECK(Near(RowWidth({50.0f, 60.0f, 70.0f}, 8.0f), 196.0f));
  CHECK(Near(RowWidth({50.0f}, 8.0f), 50.0f));
  CHECK(Near(RowWidth({}, 8.0f), 0.0f));
  // the window: widest row + 2 x padding + scrollbar (600 + 16 + 14 = 630)
  CHECK(Near(kMenuMinWidth, 560.0f));
  CHECK(Near(MenuWindowWidth(600.0f, 8.0f, 14.0f, 1280.0f), 630.0f));
  // never narrower than before: a narrow content keeps 560; one that needs 561 gets 561
  CHECK(Near(MenuWindowWidth(300.0f, 8.0f, 14.0f, 1280.0f), 560.0f));
  CHECK(Near(MenuWindowWidth(531.0f, 8.0f, 14.0f, 1280.0f), 561.0f));
  // clamped to the display: wider content than the display, and a display narrower than 560
  CHECK(Near(MenuWindowWidth(2000.0f, 8.0f, 14.0f, 1280.0f), 1280.0f));
  CHECK(Near(MenuWindowWidth(600.0f, 8.0f, 14.0f, 500.0f), 500.0f));
  CHECK(Near(MenuWindowWidth(600.0f, 8.0f, 14.0f, 2560.0f), 630.0f));  // a wide display changes nothing
}

// The menu's left edge after its minimum width grew past the game window's right edge (the menu-width design: "the
// window is moved so its right edge stays inside the game window (left as needed), never past it"); nullopt leaves the
// window where the player (or ImGui) put it. Every expected value is an exact float (controller ruling R1.3).
static void TestMenuWindowXAfterWiden() {
  // (x, last_w, last_min_w, new_min_w, display_w)
  CHECK(!MenuWindowXAfterWiden(100, 600, 600, 600, 1280));      // a: no growth
  CHECK(!MenuWindowXAfterWiden(100, 600, 600, 900, 1280));      // b: grew, still fits (1000 <= 1280)
  CHECK(!MenuWindowXAfterWiden(380, 600, 600, 900, 1280));      // b2: grew to exactly the edge (1280)
  CHECK(MenuWindowXAfterWiden(500, 600, 600, 900, 1280) == 380.0f);   // c: grew past the edge: right edge on it
  CHECK(MenuWindowXAfterWiden(500, 600, 600, 1280, 1280) == 0.0f);    // d: as wide as the display: left edge 0
  CHECK(!MenuWindowXAfterWiden(900, 600, 600, 600, 1280));      // e: the player put it past the edge, no growth
  CHECK(!MenuWindowXAfterWiden(500, 1000, 600, 900, 1280));     // f: the player made it wider than the minimum
  CHECK(MenuWindowXAfterWiden(500, 600, 600, 1300, 1280) == 0.0f);    // g: wider than the display (MenuWindowWidth
                                                                      //    never returns that, a caller could)
  CHECK(!MenuWindowXAfterWiden(900, 600, 600.7f, 600.7f, 1280));  // h: a fractional minimum ImGui kept as 600
                                                                  //    (IM_TRUNC): no growth, no snap (F1)
}

static void TestMenuWindowYAfterGrow() {
  // (y, last_h, new_h, display_h)
  CHECK(!MenuWindowYAfterGrow(100, 200, 200, 720));                 // no growth
  CHECK(!MenuWindowYAfterGrow(100, 200, 500, 720));                 // grew, still fits (600 <= 720)
  CHECK(!MenuWindowYAfterGrow(220, 200, 500, 720));                 // grew to exact bottom edge (720)
  CHECK(MenuWindowYAfterGrow(300, 200, 500, 720) == 220.0f);        // grew past bottom: shifts up to fit
  CHECK(MenuWindowYAfterGrow(300, 200, 720, 720) == 0.0f);          // fills display height: top edge 0
  CHECK(MenuWindowYAfterGrow(300, 200, 800, 720) == 0.0f);          // taller than display: clamped to 0
  CHECK(!MenuWindowYAfterGrow(600, 200, 200, 720));                 // user dragged past bottom, no growth: leave it
  CHECK(!MenuWindowYAfterGrow(600, 200, 200.4f, 720));              // sub-pixel jitter: no snap
  CHECK(!MenuWindowYAfterGrow(300, 500, 200, 720));                 // shrank (collapsed): no move
}

// ---- The fullscreen step (Part 2 goals 2-4 and 6; the radios' rule, doa4_menu.cpp DrawDisplayRows) ----
// StepScreenMode(pick, fullscreen, exclusive_wish, live_exclusive, last, exclusive_supported). Every expected value is
// from the spec's goal sentences and the radios' rule, not from the code: live mode = windowed if !fullscreen, exclusive
// if live_exclusive, else borderless; leaving fullscreen remembers the mode left from the WISH; entering by the hotkey
// remembers nothing (""); a pick of Borderless or Exclusive remembers it.
static bool Is(const ScreenStep& s, ScreenMode target, const char* remember, bool change) {
  return s.target == target && s.remember == remember && s.change == change;
}
static constexpr std::optional<ScreenMode> kHotkey = std::nullopt;
static constexpr ScreenMode kW = ScreenMode::kWindowed;
static constexpr ScreenMode kB = ScreenMode::kBorderless;
static constexpr ScreenMode kX = ScreenMode::kExclusive;

// Goal 2: nothing remembered -> borderless; entering picks nothing. A windowed config whose exclusive wish is set (the
// player's fullscreen_exclusive=true with fullscreen=false) still goes by `last`, not by the wish.
static void screen_step_hotkey_fresh_config_goes_borderless() {
  CHECK(Is(StepScreenMode(kHotkey, false, false, false, "", true), kB, "", true));
  CHECK(Is(StepScreenMode(kHotkey, false, true, false, "", true), kB, "", true));
}

// Goal 2: a remembered "exclusive" opens exclusive (on a platform with it); a remembered "borderless" opens borderless.
// Entering remembers nothing either way (goal 4: the hotkey never makes a mode picked except by leaving it).
static void screen_step_hotkey_after_exclusive_pick() {
  CHECK(Is(StepScreenMode(kHotkey, false, false, false, "exclusive", true), kX, "", true));
  CHECK(Is(StepScreenMode(kHotkey, false, false, false, "borderless", true), kB, "", true));
}

// Goal 3 and goal 4: fullscreen (either kind) -> windowed, remembering the mode left from the wish, whatever `last` says.
static void screen_step_hotkey_leaves_and_remembers() {
  CHECK(Is(StepScreenMode(kHotkey, true, false, false, "", true), kW, "borderless", true));          // borderless
  CHECK(Is(StepScreenMode(kHotkey, true, true, true, "", true), kW, "exclusive", true));             // exclusive
  CHECK(Is(StepScreenMode(kHotkey, true, true, true, "borderless", true), kW, "exclusive", true));   // not from `last`
  CHECK(Is(StepScreenMode(kHotkey, true, false, false, "exclusive", true), kW, "borderless", true)); // not from `last`
}

// Goal 4: an exclusive mode Windows dropped to borderless (focus lost: wish true, live false) is remembered as exclusive,
// by the hotkey and by the Windowed radio alike.
static void screen_step_lost_exclusive_is_remembered_as_exclusive() {
  CHECK(Is(StepScreenMode(kHotkey, true, true, false, "borderless", true), kW, "exclusive", true));
  CHECK(Is(StepScreenMode(kW, true, true, false, "borderless", true), kW, "exclusive", true));
}

// Every radio x every state. States (fullscreen, wish, live): W windowed (F,F,F); Wx windowed with the exclusive wish set
// (F,T,F); B borderless (T,F,F); L exclusive lost to borderless (T,T,F); X exclusive (T,T,T). change = pick != live mode,
// or a Borderless pick while the wish is exclusive (doa4_menu.cpp:1273, which also clears the wish). Target = the pick.
static void screen_step_radio_rows() {
  // Windowed: remembers the mode left (from the wish) only when leaving fullscreen.
  CHECK(Is(StepScreenMode(kW, false, false, false, "", true), kW, "", false));           // W
  CHECK(Is(StepScreenMode(kW, false, true, false, "", true), kW, "", false));            // Wx
  CHECK(Is(StepScreenMode(kW, true, false, false, "", true), kW, "borderless", true));   // B
  CHECK(Is(StepScreenMode(kW, true, true, false, "", true), kW, "exclusive", true));     // L
  CHECK(Is(StepScreenMode(kW, true, true, true, "", true), kW, "exclusive", true));      // X
  // Borderless: always remembers "borderless".
  CHECK(Is(StepScreenMode(kB, false, false, false, "", true), kB, "borderless", true));  // W
  CHECK(Is(StepScreenMode(kB, false, true, false, "", true), kB, "borderless", true));   // Wx
  CHECK(Is(StepScreenMode(kB, true, false, false, "", true), kB, "borderless", false));  // B: no change
  CHECK(Is(StepScreenMode(kB, true, true, false, "", true), kB, "borderless", true));    // L: live borderless, wish set
  CHECK(Is(StepScreenMode(kB, true, true, true, "", true), kB, "borderless", true));     // X
  // Exclusive: always remembers "exclusive".
  CHECK(Is(StepScreenMode(kX, false, false, false, "", true), kX, "exclusive", true));   // W
  CHECK(Is(StepScreenMode(kX, false, true, false, "", true), kX, "exclusive", true));    // Wx
  CHECK(Is(StepScreenMode(kX, true, false, false, "", true), kX, "exclusive", true));    // B
  CHECK(Is(StepScreenMode(kX, true, true, false, "", true), kX, "exclusive", true));     // L: live is borderless
  CHECK(Is(StepScreenMode(kX, true, true, true, "", true), kX, "exclusive", false));     // X: no change
  // `last` and exclusive_supported never change a pick's target or change; the remember of a Windowed leave is HK22's
  // (screen_step_exclusive_unsupported_leave).
  CHECK(Is(StepScreenMode(kB, true, false, false, "exclusive", false), kB, "borderless", false));
  CHECK(Is(StepScreenMode(kW, true, true, true, "borderless", false), kW, "exclusive", true));
}

// Goal 6: a remembered "exclusive" on a platform without it opens borderless, and the remembered value is left as it is.
static void screen_step_exclusive_unsupported() {
  CHECK(Is(StepScreenMode(kHotkey, false, false, false, "exclusive", false), kB, "", true));
  CHECK(Is(StepScreenMode(kHotkey, false, true, false, "exclusive", false), kB, "", true));
}

// HK22 (goal 6, "the remembered value is left as it is"): on a platform without exclusive, leaving fullscreen never
// overwrites a remembered "exclusive" with "borderless" (the borderless it opened was the stand-in). Both leaves: the
// hotkey from fullscreen and a Windowed pick while fullscreen (state B: wish false, live false).
static void screen_step_exclusive_unsupported_leave() {
  CHECK(Is(StepScreenMode(kHotkey, true, false, false, "exclusive", false), kW, "", true));
  CHECK(Is(StepScreenMode(kW, true, false, false, "exclusive", false), kW, "", true));
  // Guards: each separates one wrong version of the new rule (its BASE result is already the expected one).
  // A Borderless pick is a pick: it still remembers "borderless" (a rule keyed on !supported alone would give "").
  CHECK(Is(StepScreenMode(kB, false, false, false, "exclusive", false), kB, "borderless", true));
  // Supported: the leave remembers the mode left (a rule without the !supported test would give "").
  CHECK(Is(StepScreenMode(kW, true, false, false, "exclusive", true), kW, "borderless", true));
  // Unsupported, last not "exclusive": the leave remembers "borderless" (a rule without the last test would give "").
  CHECK(Is(StepScreenMode(kHotkey, true, false, false, "borderless", false), kW, "borderless", true));
  CHECK(Is(StepScreenMode(kHotkey, true, false, false, "", false), kW, "borderless", true));
  // Unsupported with the wish set (a config's fullscreen_exclusive=true): the mode left is exclusive and is remembered
  // (a rule without the wish test would give "").
  CHECK(Is(StepScreenMode(kHotkey, true, true, false, "exclusive", false), kW, "exclusive", true));
  CHECK(Is(StepScreenMode(kW, true, true, false, "exclusive", false), kW, "exclusive", true));
}

// Anything but exactly "exclusive" counts as never picked: borderless.
static void screen_step_unknown_last_is_never() {
  CHECK(Is(StepScreenMode(kHotkey, false, false, false, "garbage", true), kB, "", true));
  CHECK(Is(StepScreenMode(kHotkey, false, false, false, "Exclusive", true), kB, "", true));
  CHECK(Is(StepScreenMode(kHotkey, false, false, false, "exclusive ", true), kB, "", true));
}

static void TestFightConnIconLayout() {
  std::printf("-- TestFightConnIconLayout\n");
  // 16:9 1920x1080: exact 1.5x scale, zero offset.
  const PictureRect p1080 = PictureRectFor(1920, 1080, true);
  CHECK(Near2(p1080.x, 0.0f) && Near2(p1080.y, 0.0f) && Near2(p1080.w, 1920.0f) && Near2(p1080.h, 1080.0f));
  const DisplayPos d1080 = VirtualToDisplayPos(295.0f, 102.0f, 1920, 1080, true);
  CHECK(Near2(d1080.x, 442.5f) && Near2(d1080.y, 153.0f));
  const FightConnIconLayout i1080 = FightConnIconLayoutFor(985.0f, 102.0f, 18.0f, 1920, 1080, true);
  CHECK(Near2(i1080.center_x, 1477.5f) && Near2(i1080.center_y, 153.0f) && Near2(i1080.size, 27.0f));

  // 16:10 1280x800 letterboxed: 16:9 picture is 1280x720 at y=40.
  const PictureRect p1610 = PictureRectFor(1280, 800, true);
  CHECK(Near2(p1610.x, 0.0f) && Near2(p1610.y, 40.0f) && Near2(p1610.w, 1280.0f) && Near2(p1610.h, 720.0f));
  const FightConnIconLayout i1610 = FightConnIconLayoutFor(295.0f, 102.0f, 18.0f, 1280, 800, true);
  CHECK(Near2(i1610.center_x, 295.0f) && Near2(i1610.center_y, 142.0f) && Near2(i1610.size, 18.0f));

  // 21:9 2560x1080 ultrawide letterboxed (pillarboxed 1920x1080 at x=320).
  const PictureRect p219 = PictureRectFor(2560, 1080, true);
  CHECK(Near2(p219.x, 320.0f) && Near2(p219.y, 0.0f) && Near2(p219.w, 1920.0f) && Near2(p219.h, 1080.0f));
  const FightConnIconLayout i219 = FightConnIconLayoutFor(640.0f, 360.0f, 18.0f, 2560, 1080, true);
  CHECK(Near2(i219.center_x, 1280.0f) && Near2(i219.center_y, 540.0f) && Near2(i219.size, 27.0f));
  const FightConnIconLayout i219_left = FightConnIconLayoutFor(295.0f, 102.0f, 18.0f, 2560, 1080, true);
  CHECK(Near2(i219_left.center_x, 320.0f + 442.5f) && Near2(i219_left.center_y, 153.0f));

  // 21:9 2560x1080 non-letterboxed: stretches across full display.
  const PictureRect p219_full = PictureRectFor(2560, 1080, false);
  CHECK(Near2(p219_full.x, 0.0f) && Near2(p219_full.y, 0.0f) && Near2(p219_full.w, 2560.0f) && Near2(p219_full.h, 1080.0f));
  const DisplayPos d219_full = VirtualToDisplayPos(320.0f, 180.0f, 2560, 1080, false);
  CHECK(Near2(d219_full.x, 640.0f) && Near2(d219_full.y, 270.0f));

  // 21:9 2560x1080 with doa4_ultrawide 2D HUD narrowing (letterbox=false, hud_narrow_x_scale=0.75):
  // virt_x=295 -> eff_x = 295*0.75 + 640*0.25 = 381.25 -> disp_x = (381.25/1280)*2560 = 762.5; icon stays square (27 px).
  const DisplayPos d219_uw = VirtualToDisplayPos(295.0f, 102.0f, 2560, 1080, false, 0.75f);
  CHECK(Near2(d219_uw.x, 762.5f) && Near2(d219_uw.y, 153.0f));
  const FightConnIconLayout i219_uw = FightConnIconLayoutFor(295.0f, 102.0f, 18.0f, 2560, 1080, false, 0.75f);
  CHECK(Near2(i219_uw.center_x, 762.5f) && Near2(i219_uw.center_y, 153.0f) && Near2(i219_uw.size, 27.0f));
  const DisplayPos d219_uw_center = VirtualToDisplayPos(640.0f, 360.0f, 2560, 1080, false, 0.75f);
  CHECK(Near2(d219_uw_center.x, 1280.0f) && Near2(d219_uw_center.y, 540.0f));

  // 32:9 3840x1080 with doa4_ultrawide 2D HUD narrowing (letterbox=false, hud_narrow_x_scale=0.5):
  // virt_x=295 -> eff_x = 295*0.5 + 640*0.5 = 467.5 -> disp_x = (467.5/1280)*3840 = 1402.5; icon stays square (27 px).
  const FightConnIconLayout i329_uw = FightConnIconLayoutFor(295.0f, 102.0f, 18.0f, 3840, 1080, false, 0.5f);
  CHECK(Near2(i329_uw.center_x, 1402.5f) && Near2(i329_uw.center_y, 153.0f) && Near2(i329_uw.size, 27.0f));
  const FightConnIconLayout i329_uw_right = FightConnIconLayoutFor(985.0f, 102.0f, 18.0f, 3840, 1080, false, 0.5f);
  CHECK(Near2(i329_uw_right.center_x, 2437.5f) && Near2(i329_uw_right.center_y, 153.0f) && Near2(i329_uw_right.size, 27.0f));
  // Invalid non-positive scale falls back safely to 1.0.
  const DisplayPos d_bad_scale = VirtualToDisplayPos(320.0f, 180.0f, 2560, 1080, false, 0.0f);
  CHECK(Near2(d_bad_scale.x, 640.0f) && Near2(d_bad_scale.y, 270.0f));

  // Small window floor: size never drops below 8 px.
  const FightConnIconLayout tiny = FightConnIconLayoutFor(640.0f, 360.0f, 18.0f, 320, 180, true);
  CHECK(Near2(tiny.size, 8.0f));
}

int main() {
  screen_step_hotkey_fresh_config_goes_borderless();
  screen_step_hotkey_after_exclusive_pick();
  screen_step_hotkey_leaves_and_remembers();
  screen_step_lost_exclusive_is_remembered_as_exclusive();
  screen_step_radio_rows();
  screen_step_exclusive_unsupported();
  screen_step_exclusive_unsupported_leave();
  screen_step_unknown_last_is_never();
  TestMenuWindowXAfterWiden();
  TestMenuWindowYAfterGrow();
  TestMenuWidth();
  TestNoticeLayout();
  TestMatchBoxLayout();
  TestFriendToastLayout();
  TestFightConnIconLayout();
  TestRefreshText();
  TestWindowedSizeList();
  TestExclusiveSizeList();
  TestExclusiveModesStep();
  TestDropModeText();
  TestWindowTitle();
  TestFpsMeter();
  TestCursor();
  cursor_shows_over_xam_dialog();
  cursor_hides_after_xam_dialog_closes();
  cursor_mnk_beats_xam_dialog();
  cursor_unfocused_xam_dialog_shows();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
