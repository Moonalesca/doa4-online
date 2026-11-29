// The second file table and the row rule. See doa4_file_rows.h.

#include "doa4_file_rows.h"

namespace doa4::file_rows {

namespace {
Second g_installed{};
}  // namespace

uint32_t RowAddress(const Second& second, uint32_t file) {
  file &= 0xFFFFu;
  if (file < kRetailCount) return kRetailTable + 4 * file;
  if (file - kRetailCount < second.count) return second.table + 4 * (file - kRetailCount);
  return kRetailTable + 4 * kSafeFile;
}

void Install(const Second& second) { g_installed = second; }

Second Installed() { return g_installed; }

std::vector<uint8_t> RowBytes(uint8_t archive, uint16_t entry) {
  return {archive, 0, uint8_t(entry >> 8), uint8_t(entry & 0xFFu)};
}

}  // namespace doa4::file_rows
