// The costume library's layout: the ordered list a process runs with (plan rule D1), each costume's dense file numbers
// (D2), the second file table's bytes, the archive's appended entries and the costume table rows.
//
// D1: characters ascending; inside a character the colour slots (`builtin`) first, then the library costumes (`loaded`) in
// their order. k is a costume's position in that whole list.
// D2: costume k owns file numbers 1640 + 4k + {0 body tpr, 1 body cat, 2 part tpr, 3 part cat} and appended entries
// 4k + {0..3}; the appended range holds exactly 4 x (list length) entries.
//
// The list, the numbers, the second table and the rows depend only on the list's identities, never on which costumes
// this PC holds: two PCs with one list build equal tables, and differ only in which appended entries carry data.
// Per-character limits are not applied here (costumes::Apply, Task 9).
//
// No Windows header and no game data: host tests build it as it is.

#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "doa4_afs_overlay.h"
#include "doa4_costumes.h"
#include "doa4_library.h"

namespace doa4::library {

struct Entry {                       // one costume of the list a process runs with
  Costume costume;                   // identity set
  bool held = false;                 // this PC has its files
  int replaces = -1;                 // a colour slot taking over a list entry (Alpha red: 1), else -1
  uint16_t retail_cat = 0xFFFF;      // a colour slot's record keeps this retail cat number
};

struct Layout {
  std::vector<Entry> list;                        // D1's order
  std::vector<std::string> refused;               // Order's refusals, in D1 order (the lines and reasons: see Order)
  uint32_t FileNumber(size_t k, uint32_t j) const { return 1640 + 4 * uint32_t(k) + j; }   // D2

  // 4 * list.size() rows of file_rows::RowBytes(archive, first_entry + i), for every entry held or not. Empty when the list
  // is empty, or when first_entry + 4 * list.size() > 65536 (an entry number would not fit 16 bits: the archive cannot be
  // grown that far).
  std::vector<uint8_t> SecondTable(uint8_t archive, uint32_t first_entry) const;

  // Exactly 4 * list.size() entries. Entry k not held, or held with no Checked of an equal identity in `held`: four null
  // (the 16-byte placeholder). Otherwise the first such Checked's sources: body tpr at 4k; body cat at 4k + 1 for a library
  // costume; part tpr and part cat at 4k + 2, 4k + 3 for a costume with its own head. Every other entry is null.
  std::vector<afs::Appended> AppendedEntries(const std::vector<Checked>& held) const;

  // One row per list entry, in list order; label and character are the costume's. A colour slot (no body cat file):
  // {1640 + 4k, retail_cat, 0xFFFF, 0xFFFF}, replaces = its Entry's. A library costume: body {1640 + 4k, 1640 + 4k + 1},
  // replaces -1; parts {1640 + 4k + 2, 1640 + 4k + 3} with its own head, heads(character)[i] for head index i below that
  // list's size, else (0xFFFF, 0xFFFF) (an empty head list, where index 0 is the only valid one; any other index).
  std::vector<costumes::Extra> TableRows(const std::function<std::vector<HeadPair>(uint32_t)>& heads) const;
};

// D1: sorts `builtin` (the colour slots, held as given) and `loaded` (each held) stably by character, builtin before
// loaded inside a character, then walks that order once. An entry is refused (a line "<source>/<label>: <why>", or
// "<label>: <why>" when its source is empty), checked in this order:
//   its identity is all zero:                "its identity could not be computed"
//   an identity already listed (first stays): "the same costume as <source>/<label>" (the kept one, same empty-source rule)
//   its last number 1640 + 4k + 3 > 0xFFFE:   "no file number left" (65535 is "no file")
// A refused entry takes no k: the list stays dense.
Layout Order(const std::vector<Entry>& builtin, const std::vector<Checked>& loaded);

}  // namespace doa4::library
