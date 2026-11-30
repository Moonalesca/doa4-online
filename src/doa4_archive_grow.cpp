// A grown archive's ptinfo blocks. See doa4_archive_grow.h.

#include "doa4_archive_grow.h"

#include "doa4_afs_overlay.h"

namespace doa4::archive_grow {

namespace {

char Lower(char c) { return c >= 'A' && c <= 'Z' ? char(c - 'A' + 'a') : c; }

// The file name a row's +8 path names (the part after its last '\'), lower case; "" for no path or one with no NUL
// within 64 bytes.
std::string RowName(const GuestBytes& guest, uint32_t row_at) {
  const uint32_t path = guest.ReadBe32(row_at + 8);
  if (!path) return {};
  std::string s;
  for (uint32_t k = 0; k < 64; ++k) {
    const char c = char(guest.Read(path + k));
    if (!c) {
      const size_t slash = s.rfind('\\');
      return slash == std::string::npos ? s : s.substr(slash + 1);
    }
    s.push_back(Lower(c));
  }
  return {};
}

// The one row of `table` naming `want` (lower case), or why not.
std::string FindRow(const GuestBytes& guest, uint32_t table, const char* label, const std::string& want,
                    uint32_t* row) {
  uint32_t found = 0;
  for (uint32_t i = 0; i < kRows; ++i) {
    if (RowName(guest, table + kRowBytes * i) == want) {
      if (found == 0) *row = i;
      ++found;
    }
  }
  if (found == 0) return std::string("no row of table ") + label + " names " + want;
  if (found > 1) return std::to_string(found) + " rows of table " + label + " name " + want;
  return {};
}

std::string Hex(uint32_t v) {
  static const char kDigits[] = "0123456789abcdef";
  std::string s = "0x";
  for (int k = 28; k >= 0; k -= 4) s.push_back(kDigits[(v >> k) & 15]);
  return s;
}

void StoreWord(const GuestBytes& guest, uint32_t at, uint32_t value) {
  if (guest.write_be32) {
    guest.write_be32(at, value);
    return;
  }
  for (int k = 0; k < 4; ++k) guest.Write(at + uint32_t(k), uint8_t(value >> (24 - 8 * k)));
}

}  // namespace

uint32_t BlockBytes(uint32_t count) { return 288 + 4 * count; }

std::string Grow(const GuestBytes& guest, const costumes::AllocFn& alloc, std::string_view archive, uint32_t count,
                 Grown* out) {
  if (count == 0 || count > afs::kCountLimit) {
    return "count " + std::to_string(count) + " is not 1 to " + std::to_string(afs::kCountLimit);
  }
  std::string want;
  for (const char c : archive) want.push_back(Lower(c));
  uint32_t row_a = 0, row_b = 0;
  std::string why = FindRow(guest, kTableA, "A", want, &row_a);
  if (!why.empty()) return why;
  why = FindRow(guest, kTableB, "B", want, &row_b);
  if (!why.empty()) return why;
  const uint32_t at_a = kTableA + kRowBytes * row_a, at_b = kTableB + kRowBytes * row_b;
  const uint32_t ptid_a = guest.ReadBe32(at_a), ptid_b = guest.ReadBe32(at_b);
  if (ptid_a != ptid_b) {
    return want + ": ptid " + std::to_string(ptid_a) + " in table A, " + std::to_string(ptid_b) + " in table B";
  }
  const uint32_t old_a = guest.ReadBe32(at_a + 4), old_b = guest.ReadBe32(at_b + 4);
  if (ptid_a > 255 || old_a == 0 || old_b == 0) {
    return want + ": ptid " + std::to_string(ptid_a) + ", ptinfo words " + Hex(old_a) + " and " + Hex(old_b);
  }
  const uint32_t bytes = BlockBytes(count);
  const uint32_t new_a = alloc ? alloc(bytes) : 0;
  if (!new_a) return "no guest block of " + std::to_string(bytes) + " bytes for table A";
  const uint32_t new_b = alloc(bytes);
  if (!new_b) return "no guest block of " + std::to_string(bytes) + " bytes for table B";  // new_a stays unused
  for (uint32_t k = 0; k < bytes; ++k) {
    guest.Write(new_a + k, 0);
    guest.Write(new_b + k, 0);
  }
  StoreWord(guest, at_a + 4, new_a);
  StoreWord(guest, at_b + 4, new_b);
  if (out) *out = Grown{row_a, old_a, new_a, row_b, old_b, new_b, bytes};
  return {};
}

}  // namespace doa4::archive_grow
