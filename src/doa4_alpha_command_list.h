// Alpha-152's in-game Command List for her Dimensions moveset (doa4_alpha_balance.h, doa4_alpha_attacks.h).
//
// She was a boss, so default.xex holds five placeholder rows for her. A full list (doa4_alpha_command_rows.h) is
// written to memory of our own at boot, and her entry of the menu's two tables is pointed at a block of ours: nine row
// pointers and nine row counts, one a tab. That block holds DOA4's rows or ours. The fight hook switches it with the
// "Dimensions balance" box, so the menu shows the moveset she has. DOA4's rows are never written to.
//
// A row is 0x30 bytes: +0 English and +4 Japanese name (null = goes on from the row above), +8 the id of a situation
// note, +0xC the command, +0x10 be16 demo script (0 = none), +0x14 six pointers to move ids that Command Training
// checks (each to the last id of a sequence that starts with 0xFFFF), +0x2C a byte Command Training writes.
//
// Header-only and free of the SDK, for tests/host/alpha_command_list_host_test.cpp.
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_alpha_command_rows.h"
#include "doa4_guest.h"

namespace doa4::alpha_command_list {

using ProtectFn = std::function<bool(uint32_t address, uint32_t size, bool writable)>;

inline constexpr uint32_t kBufferSize = 0xC000;
inline constexpr uint32_t kListIndexMap = 0x82C59FF8;  // u8 per character id
inline constexpr uint32_t kCharacter = 16, kListIndex = 21;
inline constexpr uint32_t kRowsCell = 0x8215D6F0 + 4 * kListIndex;    // be32: her nine row pointers
inline constexpr uint32_t kCountsCell = 0x8215D750 + 4 * kListIndex;  // be32: her nine row counts (bytes)
inline constexpr uint32_t kDoa4Rows = 0x8215CA8C, kDoa4Counts = 0x8215CAB0;
inline constexpr uint32_t kRowSize = 0x30, kSequences = 6;
inline constexpr std::array<uint8_t, kTabs> kDoa4CountValues = {1, 0, 0, 0, 0, 1, 1, 1, 1};
inline constexpr std::array<std::string_view, kTabs> kDoa4Commands = {"4P", "", "", "", "", "F+P", "7F", "8P+K", "7P"};

// The menu's cursor, a tab for each of 4 menus and a row for each menu and tab; zero is the top of the first tab.
inline constexpr uint32_t kCursorTabs = 0x8319EA70, kCursorTabsSize = 4;
inline constexpr uint32_t kCursorRows = 0x8319EA28, kCursorRowsSize = 72;
// Command Training's row: a tab (0xFF = none chosen) and be16 row.
inline constexpr uint32_t kTrainingTab = 0x8319ECB4, kTrainingRow = 0x8319ECB8;

enum class List : uint8_t { kDoa4, kDimensions, kDimensionsNoAnimations };
inline constexpr uint32_t kLists = 3;

namespace detail {

// The buffer: the live block (what the menu reads), a copy of it for each list, then rows, texts and sequences.
inline constexpr uint32_t kCountsOffset = 4 * kTabs, kBlockSize = kCountsOffset + 12;
constexpr uint32_t BlockOffset(List list) { return kBlockSize * (1 + uint32_t(list)); }

inline void Put32(std::vector<uint8_t>& out, uint32_t at, uint32_t v) {
  for (uint32_t i = 0; i < 4; ++i) out[at + i] = uint8_t(v >> (24 - 8 * i));
}

inline std::string ReadText(const GuestBytes& g, uint32_t address) {
  std::string text;
  while (address != 0 && text.size() < 64) {
    const uint32_t c = (uint32_t(g.Read(address)) << 8) | g.Read(address + 1);
    if (c == 0) break;
    text.push_back(c < 0x80 ? char(c) : '?');
    address += 2;
  }
  return text;
}

struct Builder {
  uint32_t base;
  std::vector<uint8_t> out;
  std::map<std::string, uint32_t, std::less<>> texts;
  std::map<std::vector<uint16_t>, uint32_t> sequences;

  uint32_t Text(std::string_view text) {
    if (text.empty()) return 0;
    if (const auto it = texts.find(text); it != texts.end()) return it->second;
    const uint32_t address = base + uint32_t(out.size());
    for (const char c : text) out.push_back(0), out.push_back(uint8_t(c));
    out.push_back(0), out.push_back(0);
    texts.emplace(text, address);
    return address;
  }

  // The address of the last id, as the row wants it.
  uint32_t Sequence(const std::vector<uint16_t>& ids) {
    if (const auto it = sequences.find(ids); it != sequences.end()) return it->second;
    out.push_back(0xFF), out.push_back(0xFF);
    for (const uint16_t id : ids) out.push_back(uint8_t(id >> 8)), out.push_back(uint8_t(id));
    const uint32_t address = base + uint32_t(out.size()) - 2;
    sequences.emplace(ids, address);
    return address;
  }
};

}  // namespace detail

// "355 535 536|355" -> {355, 535, 536}, {355}. Empty when a text is not of that form.
inline std::vector<std::vector<uint16_t>> ParseSequences(std::string_view text) {
  std::vector<std::vector<uint16_t>> all;
  if (text.empty()) return all;
  std::vector<uint16_t> ids;
  uint32_t id = 0;
  bool digits = false;
  for (size_t i = 0; i <= text.size(); ++i) {
    const char c = i < text.size() ? text[i] : '|';
    if (c >= '0' && c <= '9') {
      id = id * 10 + uint32_t(c - '0'), digits = true;
      if (id >= 0xFFFF) return {};
      continue;
    }
    if (!digits || (c != ' ' && c != '|')) return {};
    ids.push_back(uint16_t(id)), id = 0, digits = false;
    if (c == '|') all.push_back(std::move(ids)), ids.clear();
  }
  return all;
}

// The whole buffer for guest address `base`; empty when the table is wrong or too big.
inline std::vector<uint8_t> Build(const GuestBytes& g, uint32_t base, std::span<const Row> rows) {
  using namespace detail;
  Builder b{base, std::vector<uint8_t>(kBlockSize * (1 + kLists)), {}, {}};
  for (uint32_t i = 0; i < kBlockSize; ++i) {
    const uint8_t value = i < kCountsOffset ? g.Read(kDoa4Rows + i)
                          : i < kCountsOffset + kTabs ? g.Read(kDoa4Counts + i - kCountsOffset) : uint8_t{0};
    b.out[i] = b.out[BlockOffset(List::kDoa4) + i] = value;
  }
  for (const List list : {List::kDimensions, List::kDimensionsNoAnimations}) {
    for (uint32_t tab = 0; tab < kTabs; ++tab) {
      std::vector<const Row*> chosen;
      for (const Row& row : rows) {
        if (row.tab == tab && (list == List::kDimensions || !row.needs_animations)) chosen.push_back(&row);
      }
      if (chosen.size() > 255) return {};
      if (chosen.empty()) continue;
      while (b.out.size() % 4 != 0) b.out.push_back(0);
      const uint32_t table = uint32_t(b.out.size());
      b.out.resize(table + chosen.size() * kRowSize);
      for (uint32_t i = 0; i < chosen.size(); ++i) {
        const Row& row = *chosen[i];
        const uint32_t at = table + i * kRowSize;
        const auto sequences = ParseSequences(row.moves);
        if (sequences.size() > kSequences || (sequences.empty() && !row.moves.empty())) return {};
        const uint32_t name = b.Text(row.name);
        Put32(b.out, at, name);
        Put32(b.out, at + 4, name);
        Put32(b.out, at + 8, row.note);
        const uint32_t command = b.Text(row.command);
        Put32(b.out, at + 0xC, command);
        for (uint32_t s = 0; s < sequences.size(); ++s) {
          const uint32_t sequence = b.Sequence(sequences[s]);
          Put32(b.out, at + 0x14 + 4 * s, sequence);
        }
      }
      Put32(b.out, BlockOffset(list) + 4 * tab, base + table);
      b.out[BlockOffset(list) + kCountsOffset + tab] = uint8_t(chosen.size());
    }
  }
  if (b.out.size() > kBufferSize) return {};
  return std::move(b.out);
}

// Points her menu entry at the buffer, which shows DOA4's rows until Step switches it. Returns an error, or nothing.
inline std::string Install(const GuestBytes& g, uint32_t buffer, const ProtectFn& protect,
                           std::span<const Row> rows = kRows) {
  if (buffer == 0 || buffer % 4 != 0) return "no buffer";
  if (g.Read(kListIndexMap + kCharacter) != kListIndex || g.ReadBe32(kRowsCell) != kDoa4Rows ||
      g.ReadBe32(kCountsCell) != kDoa4Counts) {
    return "her command list is not where it should be";
  }
  for (uint32_t tab = 0; tab < kTabs; ++tab) {
    if (g.Read(kDoa4Counts + tab) != kDoa4CountValues[tab]) return "her command list has other row counts";
    if (kDoa4CountValues[tab] == 0) continue;
    const uint32_t row = g.ReadBe32(kDoa4Rows + 4 * tab);
    if (row == 0 || detail::ReadText(g, g.ReadBe32(row + 0xC)) != kDoa4Commands[tab]) {
      return "her command list has other rows";
    }
  }
  const std::vector<uint8_t> bytes = Build(g, buffer, rows);
  if (bytes.empty()) return "the new list does not fit";
  for (uint32_t i = 0; i < bytes.size(); ++i) g.Write(buffer + i, bytes[i]);

  const auto point = [&](uint32_t cell, uint32_t value) {
    if (protect && !protect(cell, 4, true)) return false;
    for (uint32_t i = 0; i < 4; ++i) g.Write(cell + i, uint8_t(value >> (24 - 8 * i)));
    if (protect) protect(cell, 4, false);
    return true;
  };
  if (!point(kRowsCell, buffer)) return "the menu's table is not writable";
  if (!point(kCountsCell, buffer + detail::kCountsOffset)) {
    point(kRowsCell, kDoa4Rows);
    return "the menu's table is not writable";
  }
  return {};
}

// Shows `list` in the menu. True when that changed something. Does nothing before a successful Install.
inline bool Step(const GuestBytes& g, List list) {
  using namespace detail;
  const uint32_t buffer = g.ReadBe32(kRowsCell);
  if (buffer == kDoa4Rows || g.ReadBe32(kCountsCell) != buffer + kCountsOffset) return false;
  const uint32_t from = buffer + BlockOffset(list);
  bool same = true;
  for (uint32_t i = 0; i < kBlockSize && same; ++i) same = g.Read(buffer + i) == g.Read(from + i);
  if (same) return false;
  for (uint32_t i = 0; i < kBlockSize; ++i) g.Write(buffer + i, g.Read(from + i));
  // The cursor could be on a row or tab the other list does not have.
  for (uint32_t i = 0; i < kCursorTabsSize; ++i) g.Write(kCursorTabs + i, 0);
  for (uint32_t i = 0; i < kCursorRowsSize; ++i) g.Write(kCursorRows + i, 0);
  if (g.Read(kTrainingTab) != 0xFF) {
    g.Write(kTrainingTab, 0), g.Write(kTrainingRow, 0), g.Write(kTrainingRow + 1, 0);
  }
  return true;
}

}  // namespace doa4::alpha_command_list
