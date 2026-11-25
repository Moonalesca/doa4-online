// The costume library. See doa4_library.h.

#include "doa4_library.h"

#include <algorithm>
#include <string_view>

#include "doa4_costumes.h"
#include "doa4_gamefiles.h"

namespace doa4::library {

namespace {

constexpr std::string_view kIdentityPrefix = "doa4-costume 1\n";

int LowerHexDigit(char ch) {
  if (ch >= '0' && ch <= '9') return ch - '0';
  if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
  return -1;
}

// The 20 raw bytes of a 40-digit lower-case hex SHA-1; false for any other text.
bool RawSha1(const std::string& hex, std::vector<uint8_t>* out) {
  if (hex.size() != 40) return false;
  for (size_t i = 0; i < 40; i += 2) {
    const int high = LowerHexDigit(hex[i]);
    const int low = LowerHexDigit(hex[i + 1]);
    if (high < 0 || low < 0) return false;
    out->push_back(uint8_t(high << 4 | low));
  }
  return true;
}

uint16_t Be16(const GuestBytes& guest, uint32_t address) {
  return uint16_t(guest.Read(address) << 8 | guest.Read(address + 1));
}

}  // namespace

std::array<uint8_t, 20> Identity(const Costume& c) {
  std::vector<uint8_t> bytes(kIdentityPrefix.begin(), kIdentityPrefix.end());
  bytes.push_back(c.character);
  bytes.push_back(c.head);
  const File* files[] = {&c.body_tpr, c.body_cat ? &*c.body_cat : nullptr, c.part_tpr ? &*c.part_tpr : nullptr,
                         c.part_cat ? &*c.part_cat : nullptr};
  for (const File* file : files) {
    if (file && !RawSha1(file->sha1, &bytes)) return {};
  }
  const std::string digest = gamefiles::Sha1Hex(bytes.data(), bytes.size());
  std::vector<uint8_t> raw;
  std::array<uint8_t, 20> out{};
  if (!RawSha1(digest, &raw)) return out;
  std::copy(raw.begin(), raw.end(), out.begin());
  return out;
}

std::vector<HeadPair> RetailHeads(const GuestBytes& guest, uint32_t character,
                                  const std::function<bool(uint32_t file)>& is_placeholder) {
  std::vector<HeadPair> heads;
  const uint32_t count = costumes::RecordCount(guest, character);
  if (count == 0) return heads;
  const uint32_t block = guest.ReadBe32(costumes::kModelTable + 8 * character + 4);
  for (uint32_t m = 0; m < count; ++m) {
    const uint32_t record = block + 8 * m;
    const HeadPair pair{Be16(guest, record + 4), Be16(guest, record + 6)};
    if (pair == HeadPair(0xFFFF, 0xFFFF)) continue;
    if (is_placeholder && is_placeholder(Be16(guest, record))) continue;
    if (std::find(heads.begin(), heads.end(), pair) == heads.end()) heads.push_back(pair);
  }
  return heads;
}

}  // namespace doa4::library
