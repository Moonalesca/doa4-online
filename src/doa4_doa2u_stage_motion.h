// motion.bin: the number tables one DOA2U stage needs while it runs (fish paths, animal shapes, the rabbit's keys, ...).
// The stage import (tools/doa2u_importer/stages/motion.py) reads them from the player's own files and writes one
// motion.bin beside each stage; the numbers are game content and are never in this repository.
//
// The file, all little-endian: "D2MO", u32 version 1, u32 count, then count entries of 45 bytes each: a 24-byte name
// (letters, digits and _; the rest 0), u8 type (1 float, 2 int16), three u32 sizes (rows, then columns and layers: at most
// 4096 each, 0 where the table has none), u32 place in the file, u32 length in bytes. Then the data, each table at a
// multiple of 16. Entries stand in ascending order of their names, their data in the same order.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace doa4::doa2u_stages {

// A parsed file. The spans stay good while the Motion lives, also after it was moved. Whole numbers inside a float table
// (counts, places in another table) are exact, but they come from a file: check them before use.
class Motion {
 public:
  Motion(Motion&&) = default;
  Motion& operator=(Motion&&) = default;

  // Empty when the table is absent or of the other type.
  std::span<const float> Floats(std::string_view table) const;
  std::span<const int16_t> Shorts(std::string_view table) const;
  // {0, 0, 0} when the table is absent.
  std::array<uint32_t, 3> Dims(std::string_view table) const;

 private:
  friend std::optional<Motion> ParseMotion(std::vector<uint8_t> file, std::string* error);

  struct Table {
    std::string name;
    std::array<uint32_t, 3> dims{};
    std::vector<float> floats;     // type 1
    std::vector<int16_t> shorts;   // type 2
  };

  Motion() = default;
  const Table* Find(std::string_view name) const;

  std::vector<Table> tables_;  // ascending names
};

// Reads a whole file. Any damage gives nullopt and, when `error` is given, a text that says what is wrong.
std::optional<Motion> ParseMotion(std::vector<uint8_t> file, std::string* error);

}  // namespace doa4::doa2u_stages
