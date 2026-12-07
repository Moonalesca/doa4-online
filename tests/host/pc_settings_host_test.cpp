// Host test for PC SETTINGS as a page of the game's OPTIONS screen (src/doa4_pc_settings.h). Built and run by
// run_pc_settings_test.bat (and the POSIX runner).
//
// The contract, over a synthetic guest (page 8's drawers and widget as default.xex Rev1 holds them):
// - CheckGuest accepts that guest and refuses drawers already on page 7, other page-8 drawers or another widget;
// - Install writes every text once (UTF-16BE), page 7's widget (page 8's with the page word 7) and drawers (page 8's);
// - the category list: the pages' names then the "more" row, no values; A enters a page (cursor 0), A on "more" runs it,
//   B leaves OPTIONS;
// - a page: its rows' labels, a value for each row with choices ((row << 8) | choice, its text), a change calls set once
//   and is shown at once; B goes back to the category list on that page's row;
// - Enter is taken once by the OPTIONS init; DrawsPage7 follows the page word and the drawn page, never page 8.

#include "../../src/doa4_pc_settings.h"

#include <cstdio>
#include <unordered_map>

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

namespace ps = doa4::pc_settings;

namespace {

struct Guest {
  std::unordered_map<uint32_t, uint8_t> bytes;
  doa4::GuestBytes View() {
    return doa4::GuestBytes{[this](uint32_t a) {
                              auto it = bytes.find(a);
                              return it == bytes.end() ? uint8_t(0) : it->second;
                            },
                            [this](uint32_t a, uint8_t v) { bytes[a] = v; }};
  }
  void Put32(uint32_t a, uint32_t v) {
    for (int i = 0; i < 4; ++i) bytes[a + i] = uint8_t(v >> (24 - 8 * i));
  }
  uint32_t Get32(uint32_t a) {
    uint32_t v = 0;
    for (int i = 0; i < 4; ++i) v = v << 8 | bytes[a + i];
    return v;
  }
  uint32_t Get16(uint32_t a) { return uint32_t(bytes[a]) << 8 | bytes[a + 1]; }
  std::u16string Text(uint32_t a) {
    std::u16string s;
    for (uint32_t c; (c = Get16(a)) != 0; a += 2) s.push_back(char16_t(c));
    return s;
  }
};

void MakeGame(Guest* g) {
  const uint32_t d[5] = {ps::kPage8Enter, ps::kPage8Enter, ps::kPage8Draw, ps::kPage8Draw, ps::kPage8Draw};
  for (uint32_t k = 0; k < 5; ++k) g->Put32(ps::kDrawers + 20 * 8 + 4 * k, d[k]);
  g->Put32(ps::kPage8Widget, 8);
  g->Put32(ps::kPage8Widget + 4, 0);
  g->Put32(ps::kPage8Widget + 8, 0x0106005D);
  g->Put32(ps::kPage8Widget + 12, 0x001A0000);
  g->Put32(ps::kPage8Widget + 16, 5);
}

}  // namespace

int main() {
  int set_a = -1, set_b = -1, acted = 0, more = 0;
  int a_now = 1;
  std::vector<ps::Page> pages;
  {
    ps::Page p{"Display", "Display help.", {}};
    ps::Row a;
    a.label = "VSync";
    a.choices = {"Off", "On"};
    a.help = "Tearing.";
    a.get = [&] { return a_now; };
    a.set = [&](int v) { set_a = v; };
    p.rows.push_back(a);
    ps::Row action;
    action.label = "Reset";
    action.help = "Resets.";
    action.act = [&] { ++acted; };
    p.rows.push_back(action);
    ps::Row b;
    b.label = "Volume";
    b.choices = {"0%", "50%", "100%"};
    b.get = [] { return 7; };  // out of range: clamped
    b.set = [&](int v) { set_b = v; };
    p.rows.push_back(b);
    pages.push_back(p);
  }
  pages.push_back(ps::Page{"Audio", "Audio help.", {}});
  ps::SetPages(pages);
  ps::Row m;
  m.label = "More Settings";
  m.help = "Esc menu.";
  m.act = [&] { ++more; };
  ps::SetMoreRow(m);

  {  // CheckGuest
    Guest g;
    CHECK(!ps::CheckGuest(g.View()).empty());  // no page 8
    MakeGame(&g);
    CHECK(ps::CheckGuest(g.View()).empty());
    Guest h = g;
    h.Put32(ps::kDrawers + 20 * 7 + 8, 1);
    CHECK(!ps::CheckGuest(h.View()).empty());
    h = g;
    h.Put32(ps::kPage8Widget, 9);
    CHECK(!ps::CheckGuest(h.View()).empty());
  }

  Guest g;
  MakeGame(&g);
  uint32_t next = 0x40000000;
  const auto alloc = [&](uint32_t size) {
    const uint32_t at = next;
    next += (size + 15) & ~15u;
    return at;
  };
  CHECK(!ps::Installed() && ps::Values() == 0);
  CHECK(ps::Install(g.View(), alloc).empty());
  CHECK(ps::Installed());
  CHECK(!ps::Install(g.View(), alloc).empty());  // once only
  for (uint32_t k = 0; k < 5; ++k) CHECK(g.Get32(ps::kDrawers + 20 * 7 + 4 * k) == g.Get32(ps::kDrawers + 20 * 8 + 4 * k));
  CHECK(g.Get32(ps::Widget()) == 7 && g.Get32(ps::Widget() + 8) == 0x0106005D && g.Get32(ps::Widget() + 16) == 0);

  {  // the category list
    CHECK(ps::Shown() == -1);
    CHECK(ps::RowCount() == 3);
    CHECK(ps::ValueMask() == 0);
    CHECK(g.Text(ps::LabelText(0)) == u"Display" && g.Text(ps::LabelText(1)) == u"Audio");
    CHECK(g.Text(ps::LabelText(2)) == u"More Settings" && ps::LabelText(3) == 0);
    CHECK(g.Text(ps::HelpText(0)) == u"Display help." && g.Text(ps::HelpText(2)) == u"Esc menu.");
    CHECK(ps::LabelText(0) != ps::LabelText(1));
    ps::Result r = ps::Step({2, false, true, std::nullopt});
    CHECK(r.outcome == ps::Outcome::kAction && more == 1 && ps::Shown() == -1);
    r = ps::Step({0, false, false, std::nullopt});
    CHECK(r.outcome == ps::Outcome::kStay);
  }

  {  // a page
    ps::Result r = ps::Step({0, false, true, std::nullopt});
    CHECK(r.outcome == ps::Outcome::kEnterPage && r.cursor == 0 && ps::Shown() == 0);
    CHECK(ps::RowCount() == 3);
    CHECK(ps::ValueMask() == 0b101);
    CHECK(g.Text(ps::LabelText(0)) == u"VSync" && g.Text(ps::LabelText(1)) == u"Reset");
    CHECK(ps::Choices(0) == 2 && ps::Choices(1) == 0 && ps::Choices(2) == 3);
    CHECK(ps::Current(0) == 1 && ps::Current(2) == 2);  // clamped
    ps::WriteValues(g.View());
    CHECK(g.Get16(ps::Values()) == (0u << 8 | 1u) && g.Get16(ps::Values() + 2) == (2u << 8 | 2u));
    CHECK(g.Get16(ps::Values() + 4) == 0);
    CHECK(g.Text(ps::ValueText(0u << 8 | 1u)) == u"On" && g.Text(ps::ValueText(2u << 8 | 0u)) == u"0%");
    CHECK(ps::ValueText(2u << 8 | 5u) == 0 && ps::ValueText(9u << 8) == 0);
    // a change: set once, shown at once
    r = ps::Step({0, false, false, 0u});
    CHECK(r.outcome == ps::Outcome::kStay && set_a == 0 && ps::Current(0) == 0);
    set_a = -1;
    ps::Step({0, false, false, 0u});  // the same value: no set
    CHECK(set_a == -1);
    ps::Step({2, false, false, 1u});
    CHECK(set_b == 1);
    ps::WriteValues(g.View());
    CHECK(g.Get16(ps::Values()) == 0 && g.Get16(ps::Values() + 2) == (2u << 8 | 1u));
    // an action row
    r = ps::Step({1, false, true, std::nullopt});
    CHECK(r.outcome == ps::Outcome::kAction && acted == 1);
    // B: back on the page's row
    r = ps::Step({2, true, false, std::nullopt});
    CHECK(r.outcome == ps::Outcome::kLeavePage && r.cursor == 0 && ps::Shown() == -1);
    // an empty page
    r = ps::Step({1, false, true, std::nullopt});
    CHECK(r.outcome == ps::Outcome::kEnterPage && ps::RowCount() == 0 && ps::LabelText(0) == 0);
    r = ps::Step({0, true, false, std::nullopt});
    CHECK(r.outcome == ps::Outcome::kLeavePage && r.cursor == 1);
    r = ps::Step({0, true, false, std::nullopt});
    CHECK(r.outcome == ps::Outcome::kLeaveOptions);
  }

  {  // entering, and whose drawing it is
    CHECK(!ps::TakeOpening());
    ps::Enter();
    CHECK(ps::TakeOpening() && !ps::TakeOpening());
    g.Put32(ps::kPage, 7);
    g.Put32(ps::kDrawnPage, 0);
    CHECK(ps::Open(g.View()) && ps::DrawsPage7(g.View()));
    g.Put32(ps::kPage, 0);
    g.Put32(ps::kDrawnPage, 7);  // leaving page 7
    CHECK(!ps::Open(g.View()) && ps::DrawsPage7(g.View()));
    g.Put32(ps::kPage, 8);
    CHECK(!ps::DrawsPage7(g.View()));
    g.Put32(ps::kPage, 1);
    g.Put32(ps::kDrawnPage, 8);
    CHECK(!ps::DrawsPage7(g.View()));
  }

  CHECK(ps::Utf16("A\xC3\xA9\xE3\x81\x82") == std::u16string(u"Aéあ"));

  ps::ResetForTest();
  CHECK(!ps::Installed() && !ps::DrawsPage7(g.View()));

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
