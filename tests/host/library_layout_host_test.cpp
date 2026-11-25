// Host test for src/doa4_library_layout.cpp: the ordered costume list (plan rule D1), its dense file numbers (D2), the
// second file table's bytes, the archive's appended entries and the costume table rows (rulings C51-C57).
//
// Synthetic fixtures only: costumes with SHA-1 strings chosen here, identities from library::Identity, small in-memory
// sources. No game data, no file, no port. Every expected number is written out as a literal (never computed with the
// formula under test); every refusal row asserts its exact text.
//
// Groups (all always run):
// - numbers: 3 characters x 2 costumes given out of order; the D1 order, numbers 1640..1663 and the appended entries.
// - two PCs: one list, every costume held vs none: equal second table and rows, appended entries differ only in data.
// - appended: held with no matching costume, the first match, and entries a costume does not own staying null.
// - second table: rows and both edges of the 16-bit entry bound.
// - refusals: a repeated identity (with and without a source), an all-zero identity, no file number left.
// - shuffles: two permutations across characters give equal layouts; a swap inside a character changes the list; a list
//   long enough that an unstable sort would reorder equal characters.
// Built and run by run_library_layout_test.bat. The last line is "PASSED: N checks, 0 failures" or "FAILED: N checks, M
// failures" (tools/run_host_tests.py's DEFAULT grammar).
#include "../../src/doa4_library_layout.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

static int g_failures = 0;
static int g_checks = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace lib = doa4::library;
namespace afs = doa4::afs;
using doa4::costumes::Extra;
using lib::Checked;
using lib::Costume;
using lib::Entry;
using lib::File;
using lib::HeadPair;
using lib::Layout;
using Heads = std::vector<HeadPair>;
using SourcePtr = std::shared_ptr<const afs::Source>;

// ---- fixture builders -------------------------------------------------------------------------------------------------

// 40 lower-case hex digits: 32 'c' then n as 8 hex digits.
static std::string Sha(uint32_t n) {
  char tail[9];
  std::snprintf(tail, sizeof tail, "%08x", n);
  return std::string(32, 'c') + tail;
}

static File F(const char* name, uint32_t n) { return File{name, 100, Sha(n)}; }

static bool Zero(const std::array<uint8_t, 20>& id) {
  for (uint8_t b : id)
    if (b) return false;
  return true;
}

// A library costume with its own head (four files).
static Costume Own(uint8_t ch, const char* label, const char* source, uint32_t seed) {
  Costume c;
  c.character = ch;
  c.head = lib::kOwnHead;
  c.label = label;
  c.source = source;
  c.body_tpr = F("b.tpr", seed);
  c.body_cat = F("b.cat", seed + 1);
  c.part_tpr = F("p.tpr", seed + 2);
  c.part_cat = F("p.cat", seed + 3);
  c.identity = lib::Identity(c);
  return c;
}

// A library costume wearing retail head `head` (two files).
static Costume HeadIdx(uint8_t ch, uint8_t head, const char* label, const char* source, uint32_t seed) {
  Costume c;
  c.character = ch;
  c.head = head;
  c.label = label;
  c.source = source;
  c.body_tpr = F("b.tpr", seed);
  c.body_cat = F("b.cat", seed + 1);
  c.identity = lib::Identity(c);
  return c;
}

// A colour slot (one file, no body cat; D5: its identity uses its one file). Source empty.
static Costume Colour(uint8_t ch, const char* label, uint32_t seed) {
  Costume c;
  c.character = ch;
  c.head = lib::kOwnHead;
  c.label = label;
  c.body_tpr = F("c.tpr", seed);
  c.identity = lib::Identity(c);
  return c;
}

static Entry Slot(const Costume& c, int replaces, uint16_t retail_cat, bool held = true) {
  Entry e;
  e.costume = c;
  e.held = held;
  e.replaces = replaces;
  e.retail_cat = retail_cat;
  return e;
}

static SourcePtr Src() { return std::make_shared<afs::MemorySource>(std::vector<uint8_t>(16, 0x41)); }

// A Checked the way Load makes one: a source for each present file, part sources null unless own head.
static Checked Hold(const Costume& c) {
  Checked k;
  k.costume = c;
  k.body_tpr = Src();
  if (c.body_cat) k.body_cat = Src();
  if (c.part_tpr) k.part_tpr = Src();
  if (c.part_cat) k.part_cat = Src();
  return k;
}

// ---- readers that never throw (a short vector compares unequal instead of indexing past its end) -----------------------

static std::vector<std::string> Labels(const Layout& l) {
  std::vector<std::string> out;
  for (const Entry& e : l.list) out.push_back(e.costume.label);
  return out;
}

static std::string Hex(const std::array<uint8_t, 20>& id) {
  static const char* kDigits = "0123456789abcdef";
  std::string out;
  for (uint8_t b : id) {
    out.push_back(kDigits[b >> 4]);
    out.push_back(kDigits[b & 15]);
  }
  return out;
}

static std::vector<std::string> Ids(const Layout& l) {
  std::vector<std::string> out;
  for (const Entry& e : l.list) out.push_back(Hex(e.costume.identity));
  return out;
}

// "character body_tpr body_cat part_tpr part_cat replaces label": every field of a row.
static std::string RowText(const Extra& e) {
  return std::to_string(e.character) + " " + std::to_string(e.body_tpr) + " " + std::to_string(e.body_cat) + " " +
         std::to_string(e.part_tpr) + " " + std::to_string(e.part_cat) + " " + std::to_string(e.replaces) + " " + e.label;
}

static std::vector<std::string> Rows(const std::vector<Extra>& rows) {
  std::vector<std::string> out;
  for (const Extra& e : rows) out.push_back(RowText(e));
  return out;
}

static std::vector<const afs::Source*> Ptrs(const std::vector<afs::Appended>& v) {
  std::vector<const afs::Source*> out;
  for (const afs::Appended& a : v) out.push_back(a.data.get());
  return out;
}

static void PrintList(const char* what, const std::vector<std::string>& v) {
  std::printf("  %s (%zu):", what, v.size());
  for (const std::string& s : v) std::printf(" [%s]", s.c_str());
  std::printf("\n");
}

// The heads every group binds: character 3 and 5 have two pairs, 16 one, every other character none.
static Heads TestHeads(uint32_t character) {
  switch (character) {
    case 1: return {{130, 131}};
    case 3: return {{100, 101}, {102, 103}};
    case 5: return {{110, 111}, {112, 113}};
    case 6: return {{140, 141}, {142, 143}};
    case 16: return {{120, 121}};
    default: return {};
  }
}

// ---- numbers ----------------------------------------------------------------------------------------------------------

static void TestNumbers() {
  std::printf("group: numbers\n");
  const Costume a2 = Own(2, "c2a", "s", 10), b2 = Own(2, "c2b", "s", 20);
  const Costume a9 = Own(9, "c9a", "s", 30), b9 = Own(9, "c9b", "s", 40);
  const Costume a20 = Own(20, "c20a", "s", 50), b20 = Own(20, "c20b", "s", 60);
  const std::vector<Checked> loaded = {Hold(a20), Hold(a2), Hold(a9), Hold(b20), Hold(b2), Hold(b9)};
  const Layout l = lib::Order({}, loaded);

  const std::vector<std::string> want_labels = {"c2a", "c2b", "c9a", "c9b", "c20a", "c20b"};
  CHECK(Labels(l) == want_labels);
  CHECK(l.refused.empty());
  for (const Entry& e : l.list) CHECK(e.held && e.replaces == -1 && e.retail_cat == 0xFFFF);

  // D2 spot values, written out.
  CHECK(l.FileNumber(0, 0) == 1640);
  CHECK(l.FileNumber(0, 3) == 1643);
  CHECK(l.FileNumber(3, 2) == 1654);
  CHECK(l.FileNumber(5, 3) == 1663);

  const std::vector<std::string> want_rows = {
      "2 1640 1641 1642 1643 -1 c2a",  "2 1644 1645 1646 1647 -1 c2b",  "9 1648 1649 1650 1651 -1 c9a",
      "9 1652 1653 1654 1655 -1 c9b",  "20 1656 1657 1658 1659 -1 c20a", "20 1660 1661 1662 1663 -1 c20b"};
  const std::vector<Extra> rows = l.TableRows(TestHeads);
  const std::vector<std::string> got_rows = Rows(rows);
  CHECK(got_rows == want_rows);
  if (got_rows != want_rows) PrintList("rows", got_rows);

  // Distinct across the whole list: 24 numbers, 1640..1663.
  std::set<uint32_t> numbers;
  for (const Extra& e : rows) numbers.insert({e.body_tpr, e.body_cat, e.part_tpr, e.part_cat});
  CHECK(numbers.size() == 24);
  CHECK(!numbers.empty() && *numbers.begin() == 1640 && *numbers.rbegin() == 1663);

  // Appended entries 4k + j carry costume k's file j (list order c2a c2b c9a c9b c20a c20b; loaded's index in brackets).
  const std::vector<const afs::Source*> want = {
      loaded[1].body_tpr.get(), loaded[1].body_cat.get(), loaded[1].part_tpr.get(), loaded[1].part_cat.get(),
      loaded[4].body_tpr.get(), loaded[4].body_cat.get(), loaded[4].part_tpr.get(), loaded[4].part_cat.get(),
      loaded[2].body_tpr.get(), loaded[2].body_cat.get(), loaded[2].part_tpr.get(), loaded[2].part_cat.get(),
      loaded[5].body_tpr.get(), loaded[5].body_cat.get(), loaded[5].part_tpr.get(), loaded[5].part_cat.get(),
      loaded[0].body_tpr.get(), loaded[0].body_cat.get(), loaded[0].part_tpr.get(), loaded[0].part_cat.get(),
      loaded[3].body_tpr.get(), loaded[3].body_cat.get(), loaded[3].part_tpr.get(), loaded[3].part_cat.get()};
  CHECK(Ptrs(l.AppendedEntries(loaded)) == want);
}

// ---- two PCs ----------------------------------------------------------------------------------------------------------

struct TwoPc {
  std::vector<Entry> builtin;
  std::vector<Checked> loaded;   // what Load gave (held)
  std::vector<Checked> colours;  // the colour slots' held files
};

// Characters 3 (own head, head index 1), 5 (head index 5 of 2: unreachable after Load), 7 (no heads, index 0), 16 (two
// colour slots, then an own-head costume).
static TwoPc MakeTwoPc() {
  TwoPc t;
  const Costume red = Colour(16, "colour alpha red", 900), blue = Colour(16, "colour alpha blue", 910);
  t.builtin = {Slot(red, 1, 902), Slot(blue, -1, 904)};
  t.colours = {Hold(red), Hold(blue)};
  t.loaded = {Hold(Own(16, "own16", "src2", 100)), Hold(Own(3, "own3", "src1", 110)),
              Hold(HeadIdx(5, 5, "bad5", "src2", 120)), Hold(HeadIdx(3, 1, "hd3", "src1", 130)),
              Hold(HeadIdx(7, 0, "tina7", "doax2_suits", 140))};
  return t;
}

static void TestTwoPcs() {
  std::printf("group: two PCs\n");
  const TwoPc t = MakeTwoPc();
  for (const Entry& e : t.builtin) CHECK(!Zero(e.costume.identity));
  for (const Checked& c : t.loaded) CHECK(!Zero(c.costume.identity));

  const Layout every = lib::Order(t.builtin, t.loaded);
  Layout none = every;
  for (Entry& e : none.list) e.held = false;

  const std::vector<std::string> want_labels = {"own3", "hd3", "bad5", "tina7", "colour alpha red", "colour alpha blue",
                                                "own16"};
  CHECK(Labels(every) == want_labels);
  CHECK(every.refused.empty());
  bool all_held = !every.list.empty();
  for (const Entry& e : every.list) all_held = all_held && e.held;
  CHECK(all_held);

  // Second table: equal on both PCs, 28 rows, spot rows written out (archive 2, entries 1000..1027).
  const std::vector<uint8_t> t_every = every.SecondTable(2, 1000), t_none = none.SecondTable(2, 1000);
  CHECK(t_every.size() == 112);
  CHECK(t_every == t_none);
  CHECK(t_every.size() == 112 && t_every[0] == 2 && t_every[1] == 0 && t_every[2] == 0x03 && t_every[3] == 0xE8);
  CHECK(t_every.size() == 112 && t_every[108] == 2 && t_every[109] == 0 && t_every[110] == 0x04 && t_every[111] == 0x03);

  // Rows: equal field by field, and the expected ones (C52).
  const std::vector<std::string> want_rows = {
      "3 1640 1641 1642 1643 -1 own3",                    // own head: +2, +3
      "3 1644 1645 102 103 -1 hd3",                       // head index 1: her second pair
      "5 1648 1649 65535 65535 -1 bad5",                  // index 5 of 2 pairs: no part
      "7 1652 1653 65535 65535 -1 tina7",                 // empty head list, index 0: no part
      "16 1656 902 65535 65535 1 colour alpha red",       // colour slot: {1640 + 4k, retail cat}, its replaces
      "16 1660 904 65535 65535 -1 colour alpha blue",     // colour slot appended
      "16 1664 1665 1666 1667 -1 own16"};
  const std::vector<std::string> r_every = Rows(every.TableRows(TestHeads)), r_none = Rows(none.TableRows(TestHeads));
  CHECK(r_every == want_rows);
  if (r_every != want_rows) PrintList("rows", r_every);
  CHECK(r_every == r_none);
  // No heads function bound: counted as an empty head list for every character, so a retail-head costume names no part
  // (C52's "any other index"); own-head and colour rows do not ask for heads and stay as they are. Never throws.
  const std::vector<std::string> want_unbound = {
      "3 1640 1641 1642 1643 -1 own3",           "3 1644 1645 65535 65535 -1 hd3",
      "5 1648 1649 65535 65535 -1 bad5",         "7 1652 1653 65535 65535 -1 tina7",
      "16 1656 902 65535 65535 1 colour alpha red", "16 1660 904 65535 65535 -1 colour alpha blue",
      "16 1664 1665 1666 1667 -1 own16"};
  std::vector<std::string> r_unbound;
  try {
    r_unbound = Rows(every.TableRows({}));
  } catch (...) {
    r_unbound = {"threw"};
  }
  CHECK(r_unbound == want_unbound);
  if (r_unbound != want_unbound) PrintList("rows, no heads function", r_unbound);

  // Appended entries: same size; null everywhere on the PC that holds nothing, data exactly where the held side has files.
  std::vector<Checked> held = t.loaded;
  held.insert(held.end(), t.colours.begin(), t.colours.end());
  const std::vector<const afs::Source*> p_every = Ptrs(every.AppendedEntries(held)), p_none = Ptrs(none.AppendedEntries(held));
  const Checked &own16 = t.loaded[0], &own3 = t.loaded[1], &bad5 = t.loaded[2], &hd3 = t.loaded[3], &tina7 = t.loaded[4];
  const std::vector<const afs::Source*> want = {
      own3.body_tpr.get(),  own3.body_cat.get(),  own3.part_tpr.get(),  own3.part_cat.get(),   // k0
      hd3.body_tpr.get(),   hd3.body_cat.get(),   nullptr,              nullptr,               // k1: retail head
      bad5.body_tpr.get(),  bad5.body_cat.get(),  nullptr,              nullptr,               // k2
      tina7.body_tpr.get(), tina7.body_cat.get(), nullptr,              nullptr,               // k3
      t.colours[0].body_tpr.get(), nullptr,       nullptr,              nullptr,               // k4: colour slot
      t.colours[1].body_tpr.get(), nullptr,       nullptr,              nullptr,               // k5
      own16.body_tpr.get(), own16.body_cat.get(), own16.part_tpr.get(), own16.part_cat.get()}; // k6
  CHECK(p_every == want);
  CHECK(p_none.size() == 28 && p_every.size() == 28);
  bool none_null = p_none.size() == 28;
  for (const afs::Source* p : p_none) none_null = none_null && p == nullptr;
  CHECK(none_null);
  size_t with_data = 0;
  for (const afs::Source* p : p_every) with_data += p != nullptr;
  CHECK(with_data == 16);  // 4 + 2 + 2 + 2 + 1 + 1 + 4
}

// ---- appended ---------------------------------------------------------------------------------------------------------

static void TestAppended() {
  std::printf("group: appended\n");
  const TwoPc t = MakeTwoPc();
  const Layout l = lib::Order(t.builtin, t.loaded);
  CHECK(l.list.size() == 7);

  // Held, but own16 has no Checked in `held`: its four entries null (C55), the others as before.
  {
    std::vector<Checked> held = {t.loaded[1], t.loaded[2], t.loaded[3], t.loaded[4], t.colours[0], t.colours[1]};
    const std::vector<const afs::Source*> p = Ptrs(l.AppendedEntries(held));
    CHECK(p.size() == 28);
    CHECK(p.size() == 28 && p[0] == t.loaded[1].body_tpr.get());  // own3's body tpr still there
    CHECK(p.size() == 28 && p[24] == nullptr && p[25] == nullptr && p[26] == nullptr && p[27] == nullptr);
    CHECK(p.size() == 28 && p[16] == t.colours[0].body_tpr.get());
  }
  // The first Checked of an equal identity is used.
  {
    const Checked second = Hold(t.loaded[1].costume);  // own3 again, other sources
    std::vector<Checked> held = {t.loaded[1], second};
    const std::vector<const afs::Source*> p = Ptrs(l.AppendedEntries(held));
    CHECK(p.size() == 28 && p[0] == t.loaded[1].body_tpr.get() && p[3] == t.loaded[1].part_cat.get());
    std::vector<Checked> held2 = {second, t.loaded[1]};
    const std::vector<const afs::Source*> p2 = Ptrs(l.AppendedEntries(held2));
    CHECK(p2.size() == 28 && p2[0] == second.body_tpr.get() && p2[3] == second.part_cat.get());
  }
  // Poked Checked (Load never makes these): a colour slot's Checked with a body cat source, a retail-head costume's with
  // part sources. The entries the costume does not own stay null.
  {
    Checked red = t.colours[0];
    red.body_cat = Src();
    red.part_tpr = Src();
    red.part_cat = Src();
    Checked hd3 = t.loaded[3];
    hd3.part_tpr = Src();
    hd3.part_cat = Src();
    const std::vector<const afs::Source*> p = Ptrs(l.AppendedEntries({red, hd3}));
    CHECK(p.size() == 28 && p[16] == red.body_tpr.get() && p[17] == nullptr && p[18] == nullptr && p[19] == nullptr);
    CHECK(p.size() == 28 && p[4] == hd3.body_tpr.get() && p[5] == hd3.body_cat.get() && p[6] == nullptr && p[7] == nullptr);
  }
  // An empty list: no entries.
  CHECK(Layout{}.AppendedEntries(t.loaded).empty());
}

// ---- second table -----------------------------------------------------------------------------------------------------

static void TestSecondTable() {
  std::printf("group: second table\n");
  const Layout l = lib::Order({}, {Hold(Own(4, "x", "s", 200)), Hold(Own(4, "y", "s", 210))});
  CHECK(l.list.size() == 2);

  const std::vector<uint8_t> t = l.SecondTable(1, 0x1234);
  const std::vector<uint8_t> want = {1, 0, 0x12, 0x34, 1, 0, 0x12, 0x35, 1, 0, 0x12, 0x36, 1, 0, 0x12, 0x37,
                                     1, 0, 0x12, 0x38, 1, 0, 0x12, 0x39, 1, 0, 0x12, 0x3A, 1, 0, 0x12, 0x3B};
  CHECK(t == want);

  // first_entry + 4N == 65536: rows, the last one entry 0xFFFF; 65537: none.
  const std::vector<uint8_t> edge = l.SecondTable(3, 65528);
  CHECK(edge.size() == 32);
  CHECK(edge.size() == 32 && edge[0] == 3 && edge[2] == 0xFF && edge[3] == 0xF8);
  CHECK(edge.size() == 32 && edge[28] == 3 && edge[29] == 0 && edge[30] == 0xFF && edge[31] == 0xFF);
  CHECK(l.SecondTable(3, 65529).empty());
  CHECK(l.SecondTable(3, 0xFFFFFFFFu).empty());  // no wrap of first_entry + 4N
  CHECK(Layout{}.SecondTable(1, 0).empty());
}

// ---- refusals ---------------------------------------------------------------------------------------------------------

static void TestRefusals() {
  std::printf("group: refusals\n");
  // A repeated identity: the first in D1 order stays; the refused one takes no k.
  {
    const Costume orig = Own(4, "orig", "src1", 300);
    Costume dup = orig;
    dup.label = "dup";
    dup.source = "src2";
    const Costume other = Own(4, "other", "src1", 310);
    const Layout l = lib::Order({}, {Hold(orig), Hold(dup), Hold(other)});
    CHECK(Labels(l) == (std::vector<std::string>{"orig", "other"}));
    CHECK(l.refused == (std::vector<std::string>{"src2/dup: the same costume as src1/orig"}));
    if (l.refused.size() != 1) PrintList("refused", l.refused);
    const std::vector<std::string> rows = Rows(l.TableRows(TestHeads));
    CHECK(rows == (std::vector<std::string>{"4 1640 1641 1642 1643 -1 orig", "4 1644 1645 1646 1647 -1 other"}));
  }
  // Empty sources on both sides: a colour slot, then a loaded costume of the same identity.
  {
    const Costume red = Colour(16, "colour alpha red", 900);
    Costume again = red;
    again.label = "red again";
    const Layout l = lib::Order({Slot(red, 1, 902)}, {Hold(again)});
    CHECK(Labels(l) == (std::vector<std::string>{"colour alpha red"}));
    CHECK(l.refused == (std::vector<std::string>{"red again: the same costume as colour alpha red"}));
  }
  // An all-zero identity (C43): refused by that reason, both times (never "the same costume as"); no k taken.
  {
    Costume z1 = Own(6, "z1", "src3", 400), z2 = Own(6, "z2", "src3", 410);
    z1.identity = {};
    z2.identity = {};
    const Costume ok = Own(6, "ok", "src3", 420);
    const Layout l = lib::Order({}, {Hold(z1), Hold(z2), Hold(ok)});
    CHECK(Labels(l) == (std::vector<std::string>{"ok"}));
    CHECK(l.refused == (std::vector<std::string>{"src3/z1: its identity could not be computed",
                                                 "src3/z2: its identity could not be computed"}));
    if (l.refused.size() != 2) PrintList("refused", l.refused);
    CHECK(Rows(l.TableRows(TestHeads)) == (std::vector<std::string>{"6 1640 1641 1642 1643 -1 ok"}));
  }
  // No file number left: k = 15972 is the last (numbers 65528..65531); k = 15973 would need 65535, which is "no file".
  {
    std::vector<Checked> loaded;
    loaded.reserve(15975);
    for (uint32_t i = 0; i < 15975; ++i) {
      Checked c;
      c.costume.character = 0;
      c.costume.label = "n" + std::to_string(i);
      c.costume.body_cat = File{};
      c.costume.part_tpr = File{};
      c.costume.part_cat = File{};
      c.costume.identity.fill(0x5A);
      c.costume.identity[0] = uint8_t(i >> 24);
      c.costume.identity[1] = uint8_t(i >> 16);
      c.costume.identity[2] = uint8_t(i >> 8);
      c.costume.identity[3] = uint8_t(i);
      loaded.push_back(std::move(c));
    }
    // Two refused entries before the limit (an all-zero identity first, a repeat of n0 after it): they take no k, so the
    // limit still falls between n15972 and n15973.
    Checked z = loaded[0];
    z.costume.label = "z";
    z.costume.identity = {};
    Checked d = loaded[0];
    d.costume.label = "d";
    loaded.insert(loaded.begin() + 1, d);
    loaded.insert(loaded.begin(), z);
    // Two more PAST the limit: C53's reason order (zero identity, then repeat, then no number) names them by their identity
    // reason, never "no file number left".
    Checked z2 = z, d2 = d;
    z2.costume.label = "z2";
    d2.costume.label = "d2";
    loaded.push_back(z2);
    loaded.push_back(d2);
    const Layout l = lib::Order({}, loaded);
    CHECK(l.list.size() == 15973);
    CHECK(l.refused == (std::vector<std::string>{"z: its identity could not be computed", "d: the same costume as n0",
                                                 "n15973: no file number left", "n15974: no file number left",
                                                 "z2: its identity could not be computed", "d2: the same costume as n0"}));
    if (l.refused.size() != 6) PrintList("refused", l.refused);
    const std::vector<Extra> rows = l.TableRows(TestHeads);
    CHECK(rows.size() == 15973 && RowText(rows.back()) == "0 65528 65529 65530 65531 -1 n15972");
    CHECK(rows.size() == 15973 && RowText(rows[15971]) == "0 65524 65525 65526 65527 -1 n15971");
  }
}

// ---- shuffles ---------------------------------------------------------------------------------------------------------

struct Shuffle {
  std::vector<Entry> builtin;
  std::vector<Checked> loaded;
};

static void TestShuffles() {
  std::printf("group: shuffles\n");
  // Characters 1, 6, 11. Character 6 holds a repeated identity, character 11 an all-zero one and two colour slots.
  const Costume a1 = Own(1, "a1", "s", 500), b1 = HeadIdx(1, 0, "b1", "s", 510);
  const Costume a6 = HeadIdx(6, 1, "a6", "s", 520), b6 = Own(6, "b6", "s", 530), c6 = HeadIdx(6, 0, "c6", "t", 540);
  Costume d6 = b6;
  d6.label = "d6";
  d6.source = "t";
  const Costume a11 = Own(11, "a11", "s", 560);
  Costume z11 = Own(11, "z11", "s", 570);
  z11.identity = {};
  const Costume b11 = HeadIdx(11, 0, "b11", "s", 580);
  const Entry r1 = Slot(Colour(1, "colour one", 590), 0, 700), r11 = Slot(Colour(11, "colour x", 600), 2, 702),
              s11 = Slot(Colour(11, "colour y", 610), -1, 704);

  // Each character's own order kept; the characters interleaved two different ways.
  const Shuffle p1 = {{r11, r1, s11}, {Hold(a6), Hold(a11), Hold(a1), Hold(b6), Hold(z11), Hold(c6), Hold(b1), Hold(d6), Hold(b11)}};
  const Shuffle p2 = {{r1, r11, s11}, {Hold(a11), Hold(z11), Hold(b11), Hold(a1), Hold(a6), Hold(b6), Hold(b1), Hold(c6), Hold(d6)}};
  const Layout l1 = lib::Order(p1.builtin, p1.loaded), l2 = lib::Order(p2.builtin, p2.loaded);

  const std::vector<std::string> want_labels = {"colour one", "a1", "b1", "a6", "b6", "c6", "colour x", "colour y", "a11", "b11"};
  CHECK(Labels(l1) == want_labels);
  if (Labels(l1) != want_labels) PrintList("labels", Labels(l1));
  CHECK(Labels(l2) == want_labels);
  CHECK(Ids(l1) == Ids(l2) && !Ids(l1).empty());
  const std::vector<std::string> want_refused = {"t/d6: the same costume as s/b6", "s/z11: its identity could not be computed"};
  CHECK(l1.refused == want_refused);
  CHECK(l2.refused == want_refused);
  const std::vector<std::string> rows1 = Rows(l1.TableRows(TestHeads)), rows2 = Rows(l2.TableRows(TestHeads));
  CHECK(rows1 == rows2 && rows1.size() == 10);
  CHECK(rows1.size() == 10 && rows1[0] == "1 1640 700 65535 65535 0 colour one");
  CHECK(rows1.size() == 10 && rows1[3] == "6 1652 1653 142 143 -1 a6");
  CHECK(rows1.size() == 10 && rows1[9] == "11 1676 1677 65535 65535 -1 b11");
  CHECK(l1.SecondTable(1, 50) == l2.SecondTable(1, 50) && l1.SecondTable(1, 50).size() == 160);

  // Swapping two costumes of the SAME character changes the list: the order is the input's, not a sort by identity.
  const Shuffle p3 = {p1.builtin, {Hold(b6), Hold(a11), Hold(a1), Hold(a6), Hold(z11), Hold(c6), Hold(b1), Hold(d6), Hold(b11)}};
  const Layout l3 = lib::Order(p3.builtin, p3.loaded);
  CHECK(Labels(l3) == (std::vector<std::string>{"colour one", "a1", "b1", "b6", "a6", "c6", "colour x", "colour y", "a11", "b11"}));
  CHECK(Labels(l3) != Labels(l1));
  // The same for two colour slots of one character.
  const Layout l4 = lib::Order({s11, r1, r11}, p1.loaded);
  CHECK(Labels(l4) == (std::vector<std::string>{"colour one", "a1", "b1", "a6", "b6", "c6", "colour y", "colour x", "a11", "b11"}));

  // A long list (4 characters x 15, given round-robin): every character's costumes stay in input order.
  {
    std::vector<Checked> loaded;
    const uint8_t chars[4] = {19, 0, 12, 7};
    for (uint32_t i = 0; i < 15; ++i)
      for (uint8_t ch : chars) {
        const std::string label = "c" + std::to_string(ch) + "-" + std::to_string(i);
        loaded.push_back(Hold(Own(ch, label.c_str(), "s", 1000 + 10 * (100 * ch + i))));
      }
    const Layout l = lib::Order({}, loaded);
    std::vector<std::string> want;
    for (uint8_t ch : {0, 7, 12, 19})
      for (uint32_t i = 0; i < 15; ++i) want.push_back("c" + std::to_string(ch) + "-" + std::to_string(i));
    CHECK(Labels(l) == want);
    if (Labels(l) != want) PrintList("labels", Labels(l));
  }
}

int main() {
  TestNumbers();
  TestTwoPcs();
  TestAppended();
  TestSecondTable();
  TestRefusals();
  TestShuffles();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
