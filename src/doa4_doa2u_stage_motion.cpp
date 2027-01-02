// motion.bin's reader. See doa4_doa2u_stage_motion.h for the format.

#include "doa4_doa2u_stage_motion.h"

#include <algorithm>
#include <bit>
#include <cstring>
#include <utility>

namespace doa4::doa2u_stages {

namespace {

static_assert(std::endian::native == std::endian::little, "the tables are copied as they stand in the file");

constexpr uint8_t kMark[4] = {'D', '2', 'M', 'O'};
constexpr uint32_t kVersion = 1;
constexpr size_t kHeadSize = 12, kNameSize = 24, kEntrySize = 45;
constexpr uint8_t kFloat = 1, kShort = 2;
constexpr uint64_t kAlign = 16;
constexpr uint32_t kMostColumns = 4096;  // and layers; the widest real table, an animal's points, has 424

uint32_t U32(const uint8_t* p) {
  return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24;
}

// The name in an entry's 24 bytes, or "" when it is no good name.
std::string Name(const uint8_t* field) {
  size_t n = kNameSize;
  while (n && !field[n - 1]) --n;
  const std::string name(field, field + n);
  const bool good = std::all_of(name.begin(), name.end(), [](char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
  });
  return good ? name : std::string();
}

// Whether the sizes ask for exactly `length` bytes. No product here can pass 2^64: the first two factors are below 2^32
// each, and the third is only taken in when the product so far is at most `length`, which is below 2^32 itself.
bool SizesMatch(const std::array<uint32_t, 3>& dims, uint64_t item, uint32_t length) {
  if (dims[2] && !dims[1]) return false;
  uint64_t count = uint64_t(dims[0]) * std::max(dims[1], 1u);
  if (count > length) return false;
  count *= std::max(dims[2], 1u);
  return count <= length && count * item == length;
}

template <typename T>
std::vector<T> Copy(const uint8_t* data, size_t length) {
  std::vector<T> out(length / sizeof(T));
  if (length) std::memcpy(out.data(), data, length);
  return out;
}

}  // namespace

const Motion::Table* Motion::Find(std::string_view name) const {
  const auto it = std::lower_bound(tables_.begin(), tables_.end(), name,
                                   [](const Table& t, std::string_view n) { return t.name < n; });
  return it != tables_.end() && it->name == name ? &*it : nullptr;
}

std::span<const float> Motion::Floats(std::string_view table) const {
  const Table* t = Find(table);
  return t ? std::span<const float>(t->floats) : std::span<const float>();
}

std::span<const int16_t> Motion::Shorts(std::string_view table) const {
  const Table* t = Find(table);
  return t ? std::span<const int16_t>(t->shorts) : std::span<const int16_t>();
}

std::array<uint32_t, 3> Motion::Dims(std::string_view table) const {
  const Table* t = Find(table);
  return t ? t->dims : std::array<uint32_t, 3>{};
}

std::optional<Motion> ParseMotion(std::vector<uint8_t> file, std::string* error) {
  const auto refuse = [error](std::string text) {
    if (error) *error = std::move(text);
    return std::nullopt;
  };
  if (file.size() < kHeadSize) return refuse("the file ends inside its header");
  if (std::memcmp(file.data(), kMark, sizeof(kMark)) != 0) return refuse("not a motion file");
  const uint32_t version = U32(&file[4]), count = U32(&file[8]);
  if (version != kVersion) {
    return refuse("motion file version " + std::to_string(version) + ", not " + std::to_string(kVersion));
  }
  uint64_t end = kHeadSize + kEntrySize * uint64_t(count);  // of what was read so far
  if (end > file.size()) return refuse("the file ends inside its list of tables");

  // Tables lie one behind the other, so the copies together are never larger than the file.
  Motion motion;
  motion.tables_.reserve(count);
  for (uint32_t i = 0; i < count; ++i) {
    const uint8_t* entry = &file[kHeadSize + kEntrySize * size_t(i)];
    Motion::Table table;
    table.name = Name(entry);
    if (table.name.empty()) return refuse("table " + std::to_string(i) + " has a bad name");
    if (i) {
      const std::string& before = motion.tables_.back().name;
      if (table.name == before) return refuse("table " + table.name + " is in the file twice");
      if (table.name < before) return refuse("table " + table.name + " is out of order");
    }
    const uint8_t type = entry[kNameSize];
    if (type != kFloat && type != kShort) {
      return refuse("table " + table.name + " has the unknown type " + std::to_string(type));
    }
    const uint8_t* fields = entry + kNameSize + 1;
    table.dims = {U32(fields), U32(fields + 4), U32(fields + 8)};
    const uint32_t place = U32(fields + 12), length = U32(fields + 16);
    if (!SizesMatch(table.dims, type == kFloat ? sizeof(float) : sizeof(int16_t), length)) {
      return refuse("the sizes of table " + table.name + " do not match its length");
    }
    if (table.dims[1] > kMostColumns || table.dims[2] > kMostColumns) {
      return refuse("table " + table.name + " has more than " + std::to_string(kMostColumns) + " columns or layers");
    }
    if (place % kAlign || place < end) return refuse("table " + table.name + " starts at a bad place");
    end = uint64_t(place) + length;
    if (end > file.size()) return refuse("table " + table.name + " runs past the end of the file");
    const uint8_t* data = file.data() + place;
    if (type == kFloat) {
      table.floats = Copy<float>(data, length);
    } else {
      table.shorts = Copy<int16_t>(data, length);
    }
    motion.tables_.push_back(std::move(table));
  }
  return motion;
}

}  // namespace doa4::doa2u_stages
