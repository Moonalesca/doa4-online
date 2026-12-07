// PC SETTINGS as a page of the game's OPTIONS screen. See doa4_pc_settings.h.

#include "doa4_pc_settings.h"

#include <algorithm>
#include <atomic>
#include <map>

namespace doa4::pc_settings {
namespace {

std::vector<Page> g_pages;
Row g_more;
std::atomic<bool> g_installed{false};
uint32_t g_widget = 0, g_values = 0;
std::map<std::string, uint32_t> g_texts;  // text -> its UTF-16BE string in guest memory (written once, at Install)

// Navigation (game thread only).
int g_shown = -1;                 // -1: the category list
std::vector<int> g_choice;        // the shown page's rows' choices (read from get() on entering the page)
bool g_opening = false;           // Enter called, the OPTIONS init not seen yet

uint32_t TextOf(const std::string& s) {
  const auto it = g_texts.find(s);
  return it == g_texts.end() ? 0 : it->second;
}

void Write32(const GuestBytes& guest, uint32_t address, uint32_t value) {
  for (int i = 0; i < 4; ++i) guest.Write(address + i, uint8_t(value >> (24 - 8 * i)));
}
void Write16(const GuestBytes& guest, uint32_t address, uint32_t value) {
  guest.Write(address, uint8_t(value >> 8));
  guest.Write(address + 1, uint8_t(value));
}

bool HasMore() { return !g_more.label.empty(); }

const Row* RowOf(uint32_t row) {
  if (g_shown < 0 || size_t(g_shown) >= g_pages.size()) return nullptr;
  const std::vector<Row>& rows = g_pages[size_t(g_shown)].rows;
  return row < rows.size() ? &rows[row] : nullptr;
}

int Clamp(int v, size_t n) { return n == 0 ? 0 : std::clamp(v, 0, int(n) - 1); }

void ReadChoices() {
  g_choice.clear();
  if (g_shown < 0) return;
  for (const Row& r : g_pages[size_t(g_shown)].rows) g_choice.push_back(r.get ? Clamp(r.get(), r.choices.size()) : 0);
}

}  // namespace

std::u16string Utf16(const std::string& text) {
  std::u16string out;
  for (size_t i = 0; i < text.size();) {
    const uint8_t c = uint8_t(text[i]);
    uint32_t cp = c;
    size_t n = 1;
    if (c >= 0xF0 && i + 3 < text.size()) {
      cp = (c & 0x07u) << 18 | (uint8_t(text[i + 1]) & 0x3Fu) << 12 | (uint8_t(text[i + 2]) & 0x3Fu) << 6 |
           (uint8_t(text[i + 3]) & 0x3Fu);
      n = 4;
    } else if (c >= 0xE0 && i + 2 < text.size()) {
      cp = (c & 0x0Fu) << 12 | (uint8_t(text[i + 1]) & 0x3Fu) << 6 | (uint8_t(text[i + 2]) & 0x3Fu);
      n = 3;
    } else if (c >= 0xC0 && i + 1 < text.size()) {
      cp = (c & 0x1Fu) << 6 | (uint8_t(text[i + 1]) & 0x3Fu);
      n = 2;
    }
    if (cp >= 0x10000) {
      cp -= 0x10000;
      out.push_back(char16_t(0xD800 + (cp >> 10)));
      out.push_back(char16_t(0xDC00 + (cp & 0x3FF)));
    } else {
      out.push_back(char16_t(cp));
    }
    i += n;
  }
  return out;
}

void SetPages(std::vector<Page> pages) {
  for (Page& p : pages) {
    if (p.rows.size() > kMaxRows) p.rows.resize(kMaxRows);
  }
  if (pages.size() > kMaxRows - 1) pages.resize(kMaxRows - 1);
  g_pages = std::move(pages);
}

void SetMoreRow(Row row) { g_more = std::move(row); }

std::string CheckGuest(const GuestBytes& guest) {
  for (uint32_t k = 0; k < 5; ++k) {
    if (guest.ReadBe32(kDrawers + 20 * kPcPage + 4 * k) != 0) return "page 7 of OPTIONS already has drawers";
  }
  const uint32_t want[5] = {kPage8Enter, kPage8Enter, kPage8Draw, kPage8Draw, kPage8Draw};
  for (uint32_t k = 0; k < 5; ++k) {
    if (guest.ReadBe32(kDrawers + 20 * kSettingsPage8 + 4 * k) != want[k]) return "page 8's drawers are not as measured";
  }
  if (guest.ReadBe32(kPage8Widget) != kSettingsPage8) return "page 8's widget is not as measured";
  return {};
}

std::string Install(const GuestBytes& guest, const AllocFn& alloc) {
  if (g_installed.load(std::memory_order_acquire)) return "already installed";
  if (g_pages.empty()) return "no settings to show";
  if (std::string why = CheckGuest(guest); !why.empty()) return why;
  // Every text once.
  std::vector<std::string> texts;
  const auto add = [&](const std::string& s) {
    if (!s.empty() && std::find(texts.begin(), texts.end(), s) == texts.end()) texts.push_back(s);
  };
  for (const Page& p : g_pages) {
    add(p.name);
    add(p.help);
    for (const Row& r : p.rows) {
      add(r.label);
      add(r.help);
      for (const std::string& c : r.choices) add(c);
    }
  }
  add(g_more.label);
  add(g_more.help);
  uint32_t bytes = 0;
  for (const std::string& s : texts) bytes += 2 * uint32_t(Utf16(s).size() + 1);
  const uint32_t text = alloc(bytes);
  const uint32_t widget = alloc(kWidgetSize);
  const uint32_t values = alloc(2 * kMaxRows + 4);  // the values, then the scratch half
  if (!text || !widget || !values) return "no guest memory for PC SETTINGS";
  g_texts.clear();
  uint32_t at = text;
  for (const std::string& s : texts) {
    g_texts[s] = at;
    for (const char16_t c : Utf16(s)) {
      Write16(guest, at, c);
      at += 2;
    }
    Write16(guest, at, 0);
    at += 2;
  }
  for (uint32_t i = 0; i < kWidgetSize; ++i) guest.Write(widget + i, guest.Read(kPage8Widget + i));
  Write32(guest, widget, kPcPage);
  Write32(guest, widget + 16, 0);
  for (uint32_t i = 0; i < 2 * kMaxRows + 4; ++i) guest.Write(values + i, 0);
  g_widget = widget;
  g_values = values;
  // Page 7's drawers last: page 8's functions, which the hooks send to page 7's drawing while page 7 is shown.
  const uint32_t drawers[5] = {kPage8Enter, kPage8Enter, kPage8Draw, kPage8Draw, kPage8Draw};
  for (uint32_t k = 0; k < 5; ++k) Write32(guest, kDrawers + 20 * kPcPage + 4 * k, drawers[k]);
  g_installed.store(true, std::memory_order_release);
  return {};
}

bool Installed() { return g_installed.load(std::memory_order_acquire); }

void ResetForTest() {
  g_installed.store(false, std::memory_order_release);
  g_widget = g_values = 0;
  g_texts.clear();
  ResetNav();
}

uint32_t Widget() { return Installed() ? g_widget : 0; }
uint32_t Values() { return Installed() ? g_values : 0; }
uint32_t Scratch() { return Installed() ? g_values + 2 * kMaxRows : 0; }

void Enter() {
  g_opening = true;
  g_shown = -1;
  g_choice.clear();
}

bool TakeOpening() {
  const bool was = g_opening;
  g_opening = false;
  return was;
}

bool Open(const GuestBytes& guest) { return Installed() && guest.ReadBe32(kPage) == kPcPage; }

bool DrawsPage7(const GuestBytes& guest) {
  if (!Installed()) return false;
  const uint32_t page = guest.ReadBe32(kPage), drawn = guest.ReadBe32(kDrawnPage);
  if (page == kSettingsPage8 || drawn == kSettingsPage8) return false;
  return page == kPcPage || drawn == kPcPage;
}

uint32_t RowCount() {
  if (g_shown < 0) return uint32_t(g_pages.size()) + (HasMore() ? 1 : 0);
  return uint32_t(g_pages[size_t(g_shown)].rows.size());
}

uint32_t ValueMask() {
  if (g_shown < 0) return 0;
  uint32_t mask = 0;
  const std::vector<Row>& rows = g_pages[size_t(g_shown)].rows;
  for (size_t r = 0; r < rows.size(); ++r) {
    if (!rows[r].choices.empty()) mask |= 1u << r;
  }
  return mask;
}

uint32_t LabelText(uint32_t row) {
  if (g_shown < 0) {
    if (row < g_pages.size()) return TextOf(g_pages[row].name);
    if (row == g_pages.size() && HasMore()) return TextOf(g_more.label);
    return 0;
  }
  const Row* r = RowOf(row);
  return r ? TextOf(r->label) : 0;
}

uint32_t ValueText(uint32_t encoded) {
  const Row* r = RowOf(encoded >> 8);
  const uint32_t choice = encoded & 0xFF;
  return r && choice < r->choices.size() ? TextOf(r->choices[choice]) : 0;
}

uint32_t HelpText(uint32_t row) {
  if (g_shown < 0) {
    if (row < g_pages.size()) return TextOf(g_pages[row].help);
    if (row == g_pages.size() && HasMore()) return TextOf(g_more.help);
    return 0;
  }
  const Row* r = RowOf(row);
  return r ? TextOf(r->help) : 0;
}

void WriteValues(const GuestBytes& guest) {
  if (!Installed()) return;
  uint32_t k = 0;
  if (g_shown >= 0) {
    const std::vector<Row>& rows = g_pages[size_t(g_shown)].rows;
    for (size_t r = 0; r < rows.size() && k < kMaxRows; ++r) {
      if (rows[r].choices.empty()) continue;
      const int choice = r < g_choice.size() ? g_choice[r] : 0;
      Write16(guest, g_values + 2 * k++, uint32_t(r) << 8 | uint32_t(choice & 0xFF));
    }
  }
  for (; k < kMaxRows; ++k) Write16(guest, g_values + 2 * k, 0);
}

uint32_t Choices(uint32_t row) {
  const Row* r = RowOf(row);
  return r ? uint32_t(r->choices.size()) : 0;
}

uint32_t Current(uint32_t row) { return row < g_choice.size() ? uint32_t(g_choice[row]) : 0; }

int Shown() { return g_shown; }

void ResetNav() {
  g_shown = -1;
  g_choice.clear();
  g_opening = false;
}

Result Step(const Input& in) {
  Result out;
  out.cursor = in.cursor;
  if (g_shown < 0) {
    if (in.back) {
      out.outcome = Outcome::kLeaveOptions;
      return out;
    }
    if (!in.confirm) return out;
    if (in.cursor < g_pages.size()) {
      g_shown = int(in.cursor);
      ReadChoices();
      out.outcome = Outcome::kEnterPage;
      out.cursor = 0;
    } else if (in.cursor == g_pages.size() && HasMore()) {
      if (g_more.act) g_more.act();
      out.outcome = Outcome::kAction;
    }
    return out;
  }
  if (in.back) {
    out.cursor = uint32_t(g_shown);
    g_shown = -1;
    g_choice.clear();
    out.outcome = Outcome::kLeavePage;
    return out;
  }
  const Row* r = RowOf(in.cursor);
  if (!r) return out;
  if (r->choices.empty()) {
    if (in.confirm && r->act) {
      r->act();
      out.outcome = Outcome::kAction;
    }
    return out;
  }
  if (in.value && in.cursor < g_choice.size()) {
    const int v = Clamp(int(*in.value), r->choices.size());
    if (v != g_choice[in.cursor]) {
      g_choice[in.cursor] = v;
      if (r->set) r->set(v);
    }
  }
  return out;
}

}  // namespace doa4::pc_settings
