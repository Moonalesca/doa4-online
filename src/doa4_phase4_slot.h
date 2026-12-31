// Phase 4 as a character of her own ("Phase 4 as her own character", Extras tab; cvar doa4_phase4_slot, off by default).
// Offline only, decided at start.
//
// The game numbers its characters 0-24 and leaves 22 and 23 unused: every table that is indexed by the character has
// rows for them, with fillers or nulls. Number 23's fighter pack and model records are Kasumi's already. Phase 4 becomes
// number 23. Install() gives it Kasumi's (5) row in each of the other tables, and the name PHASE 4; it runs at start, after
// the imported costumes are in Kasumi's rows. PutCell() puts her on the character select screen, in the 24th square (the
// one the Alpha-152 option opens for Random), each time the game has filled a player's grid. Kasumi keeps her own number,
// her own load slot and so her own moves: the loader of Phase 4's moves (doa4_phase4_test.h) knows the two apart by it.
//
// What the game does by "is this Kasumi" in its code instead of a table goes through Alias: during such a function
// number 23 reads as 5.
//
// Install() first compares number 23's rows with the ones of the game's own executable (a checksum; no game data is in
// this file) and writes nothing when one differs.
//
// Header-only and free of the SDK, for tests/host/phase4_slot_host_test.cpp.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>

#include "doa4_guest.h"

namespace doa4::phase4_slot {

inline constexpr uint32_t kCharacter = 23, kKasumi = 5;
inline constexpr std::string_view kName = "PHASE 4";
inline constexpr uint32_t kNameBytes = 2 * uint32_t(kName.size() + 1);  // UTF-16BE, zero-terminated

struct Table {
  uint32_t address, row;  // the row of character 0, the size of a row
};

// Every table read by the character's number in which number 23 has other bytes than Kasumi. Read from the game's code.
inline constexpr std::array kTables = std::to_array<Table>({
    {0x821B4A50, 1},  {0x821B4A70, 1}, {0x821B4AD0, 20}, {0x821E4388, 4}, {0x821E43F0, 4},
    {0x821E72B0, 4},   // the subtitles of her win and voice lines
    {0x821E78C0, 4},
    {0x821E7B08, 4},   // the picture of her name (in a fight PHASE 4 is written instead: DrawName in the hooks)
    {0x82BB6A2C, 1},  {0x82BCA7E8, 4},
    {0x82C33828, 8},  {0x82C338F0, 8},  // her place in the select screen's panels
    {0x82C339B8, 4},  {0x82C33A1C, 2}, {0x82C33A50, 4},  // the select screen's cameras
    {0x82C340C0, 8},
    {0x82C34888, 1},  {0x82C348A4, 1}, {0x82C348C0, 4},  {0x82C34928, 4},  // the costumes (doa4_costume_lists.h)
    {0x82C352D0, 12}, {0x82C353FC, 1}, {0x82C35418, 1},  {0x82C3549C, 2}, {0x82C354D0, 4}, {0x82C35534, 2},
    {0x82C35D00, 4},  {0x82C36828, 4}, {0x82C36A24, 2},  {0x82C36E88, 4}, {0x82C37408, 4}, {0x82C37818, 4},
    {0x82C388F0, 8},  {0x82C38BB0, 4}, {0x82C4F5A0, 4},  {0x82C510B8, 4}, {0x82C53230, 16}, {0x82C577A0, 4},
    {0x82C58760, 4},  {0x82C59468, 4},
    {0x82C59FF8, 1},   // the character's place in the save: her wins and records count as Kasumi's
    {0x82C5E738, 8},   // the fighter pack and the model records
    {0x82C5E800, 8},   // the memory split of a costume
    {0x82C65488, 4},  {0x82C684B0, 4}, {0x82CA92BC, 1},  {0x82E310D8, 4}, {0x82E311D8, 4}, {0x82E358A8, 4},
    {0x82E38658, 4},  {0x82E410C0, 4},
});
inline constexpr uint32_t kUnusedRowsCrc = 0x30E77A60;  // CRC-32 of number 23's rows of kTables, in order
inline constexpr uint32_t kNames = 0x821E8608;          // be32 a character: its name, UTF-16BE; number 23's is empty

// The select screen: a grid of 24 cells for each player.
inline constexpr uint32_t kCells = 24, kCell = kCells - 1, kCellBytes = 40;
inline constexpr uint32_t kCellState = 36, kCellOpen = 3;  // be32: 3 = may be picked

inline constexpr uint32_t kFighterCharacter = 0x83033B41, kFighterStride = 156, kSides = 2;

// The part of the image the game may not write; the caller's `protect` opens and closes it.
inline bool ReadOnly(uint32_t address) { return address < 0x822F0000; }

using ProtectFn = std::function<bool(uint32_t address, uint32_t size, bool writable)>;

inline uint32_t UnusedRowsCrc(const GuestBytes& g) {
  uint32_t crc = 0xFFFFFFFFu;
  for (const Table& t : kTables) {
    for (uint32_t i = 0; i < t.row; ++i) {
      crc ^= g.Read(t.address + kCharacter * t.row + i);
      for (int bit = 0; bit < 8; ++bit) crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
  }
  return ~crc;
}

// Makes number 23 a copy of Kasumi named PHASE 4. `name_block`: kNameBytes of guest memory that stay hers. Returns why it
// was not done, empty when it was; the tables are untouched when it was not.
inline std::string Install(const GuestBytes& g, uint32_t name_block, const ProtectFn& protect) {
  if (UnusedRowsCrc(g) != kUnusedRowsCrc) return "the unused character's rows are not the known ones";
  const uint32_t name = kNames + 4 * kCharacter, empty = g.ReadBe32(name);
  if (empty < 0x82000000 || empty >= 0x822F0000 || g.Read(empty) != 0 || g.Read(empty + 1) != 0) {
    return "the unused character has a name";
  }

  std::array<Table, kTables.size() + 1> opened{};  // {address, size}
  size_t count = 0;
  const auto close = [&] {
    while (count > 0) {
      --count;
      protect(opened[count].address, opened[count].row, false);
    }
  };
  const auto open = [&](uint32_t address, uint32_t size) {
    if (!ReadOnly(address)) return true;
    if (!protect(address, size, true)) return false;
    opened[count++] = {address, size};
    return true;
  };
  bool all = open(name, 4);
  for (const Table& t : kTables) all = all && open(t.address + kCharacter * t.row, t.row);
  if (!all) {
    close();
    return "a table could not be made writable";
  }

  for (const Table& t : kTables) {
    for (uint32_t i = 0; i < t.row; ++i) g.Write(t.address + kCharacter * t.row + i, g.Read(t.address + kKasumi * t.row + i));
  }
  for (uint32_t i = 0; i < kNameBytes; ++i) {
    g.Write(name_block + i, i % 2 == 1 && i / 2 < kName.size() ? uint8_t(kName[i / 2]) : uint8_t(0));
  }
  for (uint32_t i = 0; i < 4; ++i) g.Write(name + i, uint8_t(name_block >> (24 - 8 * i)));
  close();
  return {};
}

// After the game has filled a player's `grid` of `cells` cells and `counts` (a byte a character: the costumes on offer):
// Phase 4 in the last cell, with Kasumi's portrait and costumes. Story Mode's grid has 18 cells and stays the game's.
inline bool PutCell(const GuestBytes& g, uint32_t grid, uint32_t cells, uint32_t counts) {
  if (cells != kCells) return false;
  uint32_t from = 0;
  while (from < kCell && g.Read(grid + from * kCellBytes) != kKasumi) ++from;
  if (from == kCell) return false;
  const uint32_t cell = grid + kCell * kCellBytes;
  for (uint32_t i = 0; i < kCellState; ++i) g.Write(cell + i, g.Read(grid + from * kCellBytes + i));
  g.Write(cell, uint8_t(kCharacter));
  for (uint32_t i = 0; i < 4; ++i) g.Write(cell + kCellState + i, i == 3 ? uint8_t(kCellOpen) : uint8_t(0));
  g.Write(counts + kCharacter, g.Read(counts + kKasumi));
  return true;
}

// While it lives, a fighter that is Phase 4 reads as Kasumi.
class Alias {
 public:
  explicit Alias(const GuestBytes& g) : g_(g) {
    for (uint32_t side = 0; side < kSides; ++side) {
      const uint32_t at = kFighterCharacter + side * kFighterStride;
      hers_[side] = g_.Read(at) == kCharacter;
      if (hers_[side]) g_.Write(at, uint8_t(kKasumi));
    }
  }
  ~Alias() {
    for (uint32_t side = 0; side < kSides; ++side) {
      if (hers_[side]) g_.Write(kFighterCharacter + side * kFighterStride, uint8_t(kCharacter));
    }
  }
  Alias(const Alias&) = delete;
  Alias& operator=(const Alias&) = delete;

 private:
  const GuestBytes& g_;
  std::array<bool, kSides> hers_{};
};

}  // namespace doa4::phase4_slot
