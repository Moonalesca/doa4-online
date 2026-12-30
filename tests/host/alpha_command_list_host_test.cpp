// Host tests for src/doa4_alpha_command_list.h and its rows.

#include "../../src/doa4_alpha_command_list.h"

#include <cstdio>
#include <cstdlib>
#include <set>
#include <string>
#include <unordered_map>

namespace cl = doa4::alpha_command_list;

namespace {

int g_checks = 0, g_failures = 0;
#define CHECK(cond)                                                        \
  do {                                                                     \
    ++g_checks;                                                            \
    if (!(cond)) {                                                         \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                                        \
    }                                                                      \
  } while (0)

constexpr uint32_t kBuffer = 0x40000000;

struct Guest {
  std::unordered_map<uint32_t, uint8_t> mem;
  bool writable = false;
  bool allow = true;
  int read_only_writes = 0;

  doa4::GuestBytes Bytes() {
    return {[this](uint32_t a) { const auto it = mem.find(a); return it == mem.end() ? uint8_t{0} : it->second; },
            [this](uint32_t a, uint8_t v) {
              if (a >= 0x82000000 && a < 0x822F0000 && !writable) ++read_only_writes;
              mem[a] = v;
            }};
  }
  cl::ProtectFn Protect() {
    return [this](uint32_t, uint32_t, bool on) { return allow ? (writable = on, true) : false; };
  }
  void Put32(uint32_t a, uint32_t v) {
    for (int i = 0; i < 4; ++i) mem[a + i] = uint8_t(v >> (24 - 8 * i));
  }
  void PutText(uint32_t a, std::string_view text) {
    for (const char c : text) mem[a] = 0, mem[a + 1] = uint8_t(c), a += 2;
    mem[a] = mem[a + 1] = 0;
  }

  Guest() {
    mem[cl::kListIndexMap + cl::kCharacter] = cl::kListIndex;
    Put32(cl::kRowsCell, cl::kDoa4Rows);
    Put32(cl::kCountsCell, cl::kDoa4Counts);
    for (uint32_t t = 0; t < cl::kTabs; ++t) {
      mem[cl::kDoa4Counts + t] = cl::kDoa4CountValues[t];
      if (cl::kDoa4CountValues[t] == 0) continue;
      const uint32_t row = 0x82BA0000 + 0x100 * t;
      Put32(cl::kDoa4Rows + 4 * t, row);
      Put32(row + 0xC, row + 0x80);
      PutText(row + 0x80, cl::kDoa4Commands[t]);
    }
  }
};

// What the menu's reader (sub_82725468) sees.
uint32_t Count(const doa4::GuestBytes& g, uint32_t tab) { return g.Read(g.ReadBe32(cl::kCountsCell) + tab); }
uint32_t RowAt(const doa4::GuestBytes& g, uint32_t tab, uint32_t row) {
  return g.ReadBe32(g.ReadBe32(cl::kRowsCell) + 4 * tab) + row * cl::kRowSize;
}
std::string Text(const doa4::GuestBytes& g, uint32_t address) { return cl::detail::ReadText(g, address); }

// Reads a sequence backwards as Command Training does (sub_82728648).
std::string Moves(const doa4::GuestBytes& g, uint32_t last) {
  std::string text;
  for (int i = 0; i < 16; ++i, last -= 2) {
    const uint32_t id = (uint32_t(g.Read(last)) << 8) | g.Read(last + 1);
    if (id == 0xFFFF) return text;
    text = std::to_string(id) + (text.empty() ? "" : " " + text);
  }
  return "no start";
}

uint32_t Expected(uint32_t tab, bool animations) {
  uint32_t n = 0;
  for (const cl::Row& r : cl::kRows) n += r.tab == tab && (animations || !r.needs_animations);
  return n;
}

void TestTable() {
  std::set<std::string> names;
  bool first = true, last_named_needs = false;
  uint32_t tab = 0;
  for (const cl::Row& r : cl::kRows) {
    CHECK(r.tab < cl::kTabs && r.tab >= tab);
    if (r.tab != tab) first = true;
    tab = r.tab;
    CHECK(!r.command.empty() && r.command.size() <= 16);
    CHECK(r.command.find_first_not_of("12346789PKF+._hHa") == std::string_view::npos);
    CHECK(r.name.size() <= 32);
    CHECK(r.note <= 110);
    CHECK(!(first && r.name.empty()));  // a tab cannot start with a second line
    if (r.name.empty()) CHECK(r.needs_animations == last_named_needs);
    else {
      last_named_needs = r.needs_animations;
      CHECK(names.insert(std::string(r.name)).second);
    }
    CHECK(r.moves.empty() || !cl::ParseSequences(r.moves).empty());
    first = false;
  }
  for (const uint32_t t : {0u, 1u, 5u, 6u, 7u, 8u}) CHECK(Expected(t, false) > 0 && Expected(t, true) <= 255);
}

void TestParse() {
  const auto two = cl::ParseSequences("355 535|7");
  CHECK(two.size() == 2 && two[0] == (std::vector<uint16_t>{355, 535}) && two[1] == std::vector<uint16_t>{7});
  for (const char* bad : {"355 ", " 355", "3x", "|1", "65535", "1||2"}) CHECK(cl::ParseSequences(bad).empty());
}

void TestList() {
  Guest guest;
  const doa4::GuestBytes g = guest.Bytes();
  CHECK(cl::Install(g, kBuffer, guest.Protect()).empty());
  CHECK(guest.read_only_writes == 0 && !guest.writable);
  // Right after boot, and with the box off: DOA4's rows.
  const auto doa4 = [&] {
    for (uint32_t t = 0; t < cl::kTabs; ++t) {
      CHECK(Count(g, t) == cl::kDoa4CountValues[t]);
      if (Count(g, t)) CHECK(RowAt(g, t, 0) == 0x82BA0000 + 0x100 * t);
    }
  };
  doa4();
  CHECK(!cl::Step(g, cl::List::kDoa4));

  for (const bool animations : {true, false}) {
    CHECK(cl::Step(g, animations ? cl::List::kDimensions : cl::List::kDimensionsNoAnimations));
    CHECK(!cl::Step(g, animations ? cl::List::kDimensions : cl::List::kDimensionsNoAnimations));
    uint32_t seen[cl::kTabs] = {};
    for (const cl::Row& r : cl::kRows) {
      if (r.needs_animations && !animations) continue;
      const uint32_t at = RowAt(g, r.tab, seen[r.tab]++);
      CHECK(at % 4 == 0 && at > kBuffer && at + cl::kRowSize <= kBuffer + cl::kBufferSize);
      CHECK(Text(g, g.ReadBe32(at)) == r.name && Text(g, g.ReadBe32(at + 4)) == r.name);
      CHECK((g.ReadBe32(at) == 0) == r.name.empty());
      CHECK(g.ReadBe32(at + 8) == r.note);
      CHECK(Text(g, g.ReadBe32(at + 0xC)) == r.command);
      CHECK(g.ReadBe32(at + 0x10) == 0 && g.ReadBe32(at + 0x2C) == 0);
      std::string moves;
      for (uint32_t s = 0; s < cl::kSequences; ++s) {
        if (const uint32_t last = g.ReadBe32(at + 0x14 + 4 * s)) moves += (s ? "|" : "") + Moves(g, last);
      }
      CHECK(moves == r.moves);
    }
    for (uint32_t t = 0; t < cl::kTabs; ++t) CHECK(Count(g, t) == Expected(t, animations) && seen[t] == Count(g, t));
  }

  // A switch puts the menu's cursor back at the top, so that it cannot stand on a row that is gone.
  guest.mem[cl::kCursorTabs] = 8, guest.mem[cl::kCursorRows + 1] = 90;
  guest.mem[cl::kTrainingTab] = 0, guest.mem[cl::kTrainingRow + 1] = 90;
  CHECK(cl::Step(g, cl::List::kDoa4));
  CHECK(guest.mem[cl::kCursorTabs] == 0 && guest.mem[cl::kCursorRows + 1] == 0 && guest.mem[cl::kTrainingRow + 1] == 0);
  doa4();
  guest.mem[cl::kTrainingTab] = 0xFF, guest.mem[cl::kTrainingRow] = 0xFF;
  CHECK(cl::Step(g, cl::List::kDimensions));
  CHECK(guest.mem[cl::kTrainingTab] == 0xFF && guest.mem[cl::kTrainingRow] == 0xFF);
}

// Anything unexpected: DOA4's list stays, and the switch does nothing.
void TestRefuses() {
  const auto refused = [](auto&& change, std::span<const cl::Row> rows = cl::kRows) {
    Guest guest;
    change(guest);
    const doa4::GuestBytes g = guest.Bytes();
    const uint32_t cells[2] = {g.ReadBe32(cl::kRowsCell), g.ReadBe32(cl::kCountsCell)};
    CHECK(!cl::Install(g, kBuffer, guest.Protect(), rows).empty());
    CHECK(g.ReadBe32(cl::kRowsCell) == cells[0] && g.ReadBe32(cl::kCountsCell) == cells[1]);
    if (cells[0] == cl::kDoa4Rows) CHECK(!cl::Step(g, cl::List::kDimensions));
  };
  refused([](Guest& g) { g.mem[cl::kListIndexMap + cl::kCharacter] = 3; });
  refused([](Guest& g) { g.Put32(cl::kRowsCell, 0x82001234); });
  refused([](Guest& g) { g.mem[cl::kDoa4Counts + 1] = 4; });
  refused([](Guest& g) { g.PutText(0x82BA0080, "6P"); });
  refused([](Guest& g) { g.allow = false; });
  const std::vector<cl::Row> many(256, cl::Row{0, "A", "P", 0, "1"});
  refused([](Guest&) {}, many);
  const cl::Row bad[] = {{0, "A", "P", 0, "1 x"}};
  refused([](Guest&) {}, bad);
  Guest guest;
  CHECK(!cl::Install(guest.Bytes(), 0, guest.Protect()).empty());
  CHECK(!cl::Step(guest.Bytes(), cl::List::kDimensions));
}

}  // namespace

int main() {
  TestTable();
  TestParse();
  TestList();
  TestRefuses();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
