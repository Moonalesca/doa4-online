// Host test for src/doa4_select_window.cpp (costume limit plan Task 13): the costume-select list as a 15-row window
// (First, End), the game-id fallback, the start-up line's mode texts, and where a row's button and digit sprites go
// (DigitColumns, PlaceRow) at scale 1.0 and 0.8. Built and run by run_select_window_test.bat. Pure arithmetic, no game
// files. With DOA4_SELECT_WINDOW_TABLE=<file outside the repository> it also writes the sprite table of the task's
// preview rows (the preview image reads it, so it shows this code's placement). Ends with
// "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures".

#define _CRT_SECURE_NO_WARNINGS  // getenv and fopen without the MSVC deprecation notes

#include "../../src/doa4_select_window.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

namespace sw = doa4::select_window;
namespace lb = doa4::labels;

static int g_checks = 0;
static int g_failures = 0;

#define CHECK(cond)                                                \
  do {                                                             \
    ++g_checks;                                                    \
    if (!(cond)) {                                                 \
      ++g_failures;                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      std::fflush(stdout);                                         \
    }                                                              \
  } while (0)

// The ink ComposeDigits measures on the game's art (Task 12's start-up line, run b3_a).
static const lb::DigitInk kInk = {{{0, 11}, {3, 9}, {1, 11}, {2, 10}, {2, 11}, {1, 10}, {1, 11}, {1, 10}, {2, 10}, {1, 11}}};

static bool Near(float a, float b) { return std::fabs(a - b) < 1e-4f; }

// ---- The window rule (Review Focus 5, ruling C111).

// One step of the cursor sub_825265E0: (costume + count + delta) % count.
static uint32_t Step(uint32_t cursor, int delta, uint32_t count) { return (cursor + count + uint32_t(delta)) % count; }

struct WalkResult {
  std::vector<uint32_t> firsts;
  int window = 0, end = 0, step = 0, wrap = 0, small = 0, still = 0, wraps_seen = 0, moves = 0;
};

// The plan's walk: from cursor 0, count + 2 steps down, then count + 2 steps up; every invariant counted per step.
static WalkResult Walk(uint32_t count) {
  WalkResult r;
  uint32_t cursor = 0, prev = 0;
  std::vector<int> steps(count + 2, +1);
  steps.insert(steps.end(), count + 2, -1);
  for (int s : steps) {
    const uint32_t old = cursor;
    cursor = Step(cursor, s, count);
    const bool wrapped = count > 1 && ((s > 0 && old == count - 1) || (s < 0 && old == 0));
    const uint32_t f = sw::First(cursor, count, prev);
    r.firsts.push_back(f);
    r.window += f <= cursor && cursor < f + sw::kRows;
    r.end += f + sw::kRows <= count || f == 0;
    if (wrapped) {
      ++r.wraps_seen;
      const uint32_t want = s > 0 ? 0 : (count > sw::kRows ? count - sw::kRows : 0);
      r.wrap += f == want;
    } else {
      r.step += (f > prev ? f - prev : prev - f) <= 1;
    }
    r.small += count > sw::kRows || f == 0;
    const bool prev_valid = prev + sw::kRows <= count || prev == 0;
    r.still += !(prev_valid && prev <= cursor && cursor < prev + sw::kRows) || f == prev;
    r.moves += f != prev;
    prev = f;
  }
  return r;
}

static void TestWalks() {
  for (uint32_t count : {1u, 15u, 16u, 17u, 255u}) {
    const WalkResult r = Walk(count);
    const int n = int(2 * (count + 2));
    CHECK(int(r.firsts.size()) == n);
    CHECK(r.window == n);  // first <= cursor < first + kRows
    CHECK(r.end == n);     // first + kRows <= count, or first == 0
    CHECK(r.step == n - r.wraps_seen);  // |first - previous| <= 1 off the wrap steps
    CHECK(r.wrap == r.wraps_seen);      // on them: 0 (wrapped to the top) or count - kRows (to the bottom)
    CHECK(r.small == n);   // count <= 15: 0 throughout
    CHECK(r.still == n);   // the cursor inside the previous window: first == previous_first
    CHECK(r.wraps_seen == (count > 1 ? 2 : 0));
    // The list scrolls only past 15: a count of 16 moves by one row each way; 255 scrolls the whole way.
    if (count <= sw::kRows) CHECK(r.moves == 0);
    if (count == 16) CHECK(r.moves == 4);
    if (count == 255) CHECK(r.moves == 2 * (255 - 15) + 2);
  }
  // Count 17, derived by hand: down from 0 (cursor 1..16, 0, 1, 2), then up (1, 0, 16, 15 .. 0).
  const std::vector<uint32_t> want17 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0,
                                        0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 0};
  CHECK(Walk(17).firsts == want17);
}

static void TestFirstEdges() {
  CHECK(sw::First(14, 16, 0) == 0);    // the last row of the window: no move
  CHECK(sw::First(15, 16, 0) == 1);    // one past it: down by one
  CHECK(sw::First(19, 40, 5) == 5);    // cursor = first + 14
  CHECK(sw::First(20, 40, 5) == 6);    // cursor = first + 15
  CHECK(sw::First(5, 40, 5) == 5);     // cursor = first: no move
  CHECK(sw::First(4, 40, 5) == 4);     // one above: up by one
  CHECK(sw::First(0, 255, 240) == 0);  // wrapped to the top: a jump
  CHECK(sw::First(254, 255, 0) == 240);  // wrapped to the bottom
  CHECK(sw::First(7, 15, 3) == 0);     // count 15: always 0
  CHECK(sw::First(16, 17, 2) == 2);    // the bottom window of 17
  // previous_first past the end (the count shrank): pulled back to count - 15 before the rule.
  CHECK(sw::First(15, 16, 200) == 1);
  CHECK(sw::First(3, 20, 240) == 3);
  CHECK(sw::First(10, 20, 240) == 5);
  CHECK(sw::First(16, 17, 3) == 2);    // previous one past the end of 17 (2 is the last valid)
  // A cursor past the count is taken as the last costume.
  CHECK(sw::First(254, 16, 0) == 1);
  CHECK(sw::First(200, 40, 0) == 25);
  CHECK(sw::First(200, 40, 30) == 25);
  // The count shrank below a window (the player picked a character with fewer costumes): 0, not the old first.
  CHECK(sw::First(5, 10, 20) == 0);
  // Count 0: no rows.
  CHECK(sw::First(0, 0, 0) == 0);
  CHECK(sw::First(5, 0, 7) == 0);
  // The shrink sweep of the controller's model: both bounds hold for every previous_first and cursor.
  int held = 0, tried = 0;
  for (uint32_t count : {16u, 17u, 40u}) {
    for (uint32_t prev : {count - 14, count - 15, 200u, 240u, 0xFFFFFFFFu}) {
      for (uint32_t cursor : {0u, count - 1, count, 200u, 254u, 0xFFFFFFFFu}) {
        const uint32_t f = sw::First(cursor, count, prev);
        const uint32_t c = cursor < count ? cursor : count - 1;
        ++tried;
        held += f + sw::kRows <= count && f <= c && c < f + sw::kRows;
      }
    }
  }
  CHECK(tried == 90 && held == tried);
}

static void TestEnd() {
  CHECK(sw::End(0, 0) == 0);
  CHECK(sw::End(0, 1) == 1);
  CHECK(sw::End(0, 15) == 15);
  CHECK(sw::End(0, 16) == 15);
  CHECK(sw::End(1, 16) == 16);
  CHECK(sw::End(3, 40) == 18);
  CHECK(sw::End(240, 255) == 255);
}

static void TestGameId() {
  CHECK(sw::GameId(0) == std::optional<uint32_t>(0x6007B));   // COS. 1
  CHECK(sw::GameId(10) == std::optional<uint32_t>(0x60085));  // the id the label steering turns into 197
  CHECK(sw::GameId(73) == std::optional<uint32_t>(0x600C4));  // record 196, the table's last
  CHECK(!sw::GameId(74).has_value());                          // record 197 is past sheet 6's own table
  CHECK(!sw::GameId(254).has_value());
  CHECK(!sw::GameId(0xFFFFFFFFu).has_value());                 // 123 + costume must not wrap into the table
  CHECK(!sw::GameId(0xFFFFFF86u).has_value());                 // 123 + this = 1 after a wrap
}

static void TestModeText() {
  CHECK(sw::ModeText(sw::Mode::kButtonDigits) == "a 15-row window, rows = the button + digits");
  CHECK(sw::ModeText(sw::Mode::kBlankCell) == "a 15-row window, rows = the blank cell");
  CHECK(sw::ModeText(sw::Mode::kGameIds) == "a 15-row window, rows = the game's labels up to COS. 74");
}

// ---- The row layout (ruling C113).

struct Want {
  uint32_t number;
  std::vector<int> digits, x;
};

static bool Is(const sw::Columns& c, const Want& w) {
  if (c.count != w.digits.size()) return false;
  for (uint32_t k = 0; k < c.count; ++k) {
    if (c.digit[k] != w.digits[k] || c.x[k] != w.x[k]) return false;
  }
  return true;
}

static void TestColumns() {
  // Derived by hand from kInk: the first digit's block at column 60 (its sprite at 60 + glyph first), each next one
  // kGap = 1 column after the previous last ink column, a row ending past column 92 moved left.
  const Want wants[] = {
      {0, {0}, {62}},                   // 0: glyph from column 2
      {1, {1}, {63}},                   // as COS. 10's "1"
      {7, {7}, {61}},
      {9, {9}, {61}},
      {10, {1, 0}, {63, 71}},           // COS. 10's "1" at 63, its "0" at 71
      {11, {1, 1}, {63, 71}},
      {17, {1, 7}, {63, 71}},
      {18, {1, 8}, {63, 71}},
      {99, {9, 9}, {61, 73}},
      {100, {1, 0, 0}, {63, 71, 82}},   // ends at 91
      {101, {1, 0, 1}, {63, 71, 82}},
      {111, {1, 1, 1}, {63, 71, 79}},
      {188, {1, 8, 8}, {63, 71, 81}},
      {200, {2, 0, 0}, {60, 72, 83}},   // 61, 73, 84 would end at 93: one column left
      {255, {2, 5, 5}, {60, 72, 83}},   // the same
      {888, {8, 8, 8}, {62, 72, 82}},   // ends at 90
      {999, {9, 9, 9}, {58, 70, 82}},   // 61, 73, 85 would end at 95: three left, to the plain area's first column
      {1000, {}, {}},                   // above 999: no digits
  };
  for (const Want& w : wants) {
    const bool ok = Is(sw::DigitColumns(w.number, kInk), w);
    CHECK(ok);
    if (!ok) std::printf("  number %u\n", w.number);
  }
  // P1 and P4 over every number a row can show: glyph spans in order, kGap apart (none covers another's ink), all
  // inside the button's plain background columns 58..92.
  int ordered = 0, inside = 0;
  for (uint32_t n = 0; n <= 999; ++n) {
    const sw::Columns c = sw::DigitColumns(n, kInk);
    bool o = c.count == (n >= 100 ? 3u : n >= 10 ? 2u : 1u), in = true;
    for (uint32_t k = 0; k < c.count; ++k) {
      const lb::Glyph g = lb::GlyphOf(kInk, uint32_t(c.digit[k]));
      const int last = c.x[k] + g.last - g.first;
      in = in && c.x[k] >= sw::kPlainFirst && last <= sw::kPlainLast;
      if (k + 1 < c.count) o = o && c.x[k + 1] == last + 1 + sw::kGap;
    }
    ordered += o;
    inside += in;
  }
  CHECK(ordered == 1000);
  CHECK(inside == 1000);
}

static void TestPlaceRow() {
  // Costume 9 = COS. 10 at the 2-player P1 x (75), row 0 (y 131), scale 1.0: the button at the anchor, then "1" and
  // "0" at their columns, 3.5 texels above the anchor (their 15 rows start at the button's row 5: 5 + 7.5 - 16).
  sw::Row r = sw::PlaceRow(9, 75.0f, 131.0f, 1.0f, 1.0f, &kInk);
  CHECK(r.count == 3);
  CHECK((r.sprites[0] == sw::Sprite{0x600CC, 75.0f, 131.0f}));
  CHECK((r.sprites[1] == sw::Sprite{0x600CE, 138.0f, 127.5f}));  // record 206 = digit 1
  CHECK((r.sprites[2] == sw::Sprite{0x600CD, 146.0f, 127.5f}));  // record 205 = digit 0
  // Scale 0.8 (not the cursor's row): about the same anchor.
  r = sw::PlaceRow(9, 75.0f, 131.0f, 0.8f, 0.8f, &kInk);
  CHECK(r.count == 3 && r.sprites[0] == (sw::Sprite{0x600CC, 75.0f, 131.0f}));
  CHECK(r.sprites[1].id == 0x600CE && Near(r.sprites[1].x, 125.4f) && Near(r.sprites[1].y, 128.2f));
  CHECK(r.sprites[2].id == 0x600CD && Near(r.sprites[2].x, 131.8f) && Near(r.sprites[2].y, 128.2f));
  // x scales with sx, y with sy.
  r = sw::PlaceRow(9, 0.0f, 0.0f, 0.5f, 2.0f, &kInk);
  CHECK(Near(r.sprites[1].x, 31.5f) && Near(r.sprites[1].y, -7.0f));
  // Costume 0 = COS. 1; costume 254 = 255; costume 998 = 999; 999 = 1000: the bare button.
  r = sw::PlaceRow(0, 0.0f, 0.0f, 1.0f, 1.0f, &kInk);
  CHECK(r.count == 2 && r.sprites[1] == (sw::Sprite{0x600CE, 63.0f, -3.5f}));
  r = sw::PlaceRow(254, 0.0f, 0.0f, 1.0f, 1.0f, &kInk);
  CHECK(r.count == 4 && r.sprites[1].id == 0x600CF && r.sprites[2].id == 0x600D2 && r.sprites[3].id == 0x600D2);
  CHECK(r.sprites[1].x == 60.0f && r.sprites[2].x == 72.0f && r.sprites[3].x == 83.0f);
  CHECK(sw::PlaceRow(998, 0.0f, 0.0f, 1.0f, 1.0f, &kInk).count == 4);
  r = sw::PlaceRow(999, 10.0f, 20.0f, 1.0f, 1.0f, &kInk);
  CHECK(r.count == 1 && r.sprites[0] == (sw::Sprite{0x600CC, 10.0f, 20.0f}));
  // Without the digit art: the button alone (it shows the blank cell).
  r = sw::PlaceRow(9, 75.0f, 131.0f, 1.0f, 1.0f, nullptr);
  CHECK(r.count == 1 && r.sprites[0] == (sw::Sprite{0x600CC, 75.0f, 131.0f}));
  // P5: every row at 0.8 is its 1.0 row scaled about the anchor.
  int scaled = 0;
  for (uint32_t c = 0; c < 999; ++c) {
    const sw::Row one = sw::PlaceRow(c, 650.0f, 456.0f, 1.0f, 1.0f, &kInk);
    const sw::Row s = sw::PlaceRow(c, 650.0f, 456.0f, 0.8f, 0.8f, &kInk);
    bool ok = one.count == s.count && one.count >= 2;
    for (uint32_t k = 0; ok && k < s.count; ++k) {
      ok = s.sprites[k].id == one.sprites[k].id && Near(s.sprites[k].x, 650.0f + 0.8f * (one.sprites[k].x - 650.0f)) &&
           Near(s.sprites[k].y, 456.0f + 0.8f * (one.sprites[k].y - 456.0f));
    }
    scaled += ok;
  }
  CHECK(scaled == 999);
}

// The preview's sprite table (C113 evidence): "number scale id x y" per sprite, anchor (0, 0).
static void WriteTable(const char* path) {
  FILE* f = std::fopen(path, "w");
  if (!f) {
    std::printf("cannot write %s\n", path);
    ++g_failures;
    return;
  }
  for (uint32_t number : {1u, 7u, 9u, 10u, 11u, 17u, 18u, 99u, 100u, 101u, 111u, 188u, 200u, 255u}) {
    for (float s : {1.0f, 0.8f}) {
      const sw::Row r = sw::PlaceRow(number - 1, 0.0f, 0.0f, s, s, &kInk);
      for (uint32_t k = 0; k < r.count; ++k) {
        std::fprintf(f, "%u %.1f %u %.4f %.4f\n", number, s, r.sprites[k].id & 0xFFFF, r.sprites[k].x, r.sprites[k].y);
      }
    }
  }
  std::fclose(f);
  std::printf("sprite table written to %s\n", path);
}

int main() {
  TestWalks();
  TestFirstEdges();
  TestEnd();
  TestGameId();
  TestModeText();
  TestColumns();
  TestPlaceRow();
  if (const char* table = std::getenv("DOA4_SELECT_WINDOW_TABLE")) WriteTable(table);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
