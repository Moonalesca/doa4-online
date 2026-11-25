// The costume library: costumes, their identities, and a character's retail head parts. Pure code over GuestBytes and
// in-memory records (no file is opened here); the library file's parser and the loader build on it.
//
// Identity (plan rule D5): SHA-1 over
//   the ASCII text "doa4-costume 1", one LF (0x0A),
//   one byte character, one byte head (kOwnHead = 255 for the costume's own head, else an index into RetailHeads),
//   then the 20 raw SHA-1 bytes of each PRESENT file, in the order body tpr, body cat, part tpr, part cat.
// Names, sizes, label and source are not part of it, so a renamed or re-labelled costume keeps its identity.

#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "doa4_guest.h"

namespace doa4::library {

inline constexpr uint8_t kOwnHead = 255;

struct File {
  std::string name;
  uint64_t size = 0;
  std::string sha1;  // 40 lower-case hex digits
};

struct Costume {
  uint8_t character = 0;
  uint8_t head = kOwnHead;  // kOwnHead, or an index into RetailHeads(character)
  std::string label, source;  // logs only
  File body_tpr;
  std::optional<File> body_cat;            // absent only for a colour slot (its record keeps a retail cat)
  std::optional<File> part_tpr, part_cat;  // present exactly when head == kOwnHead
  std::array<uint8_t, 20> identity{};
};

// D5. Reads only character, head and the present files' sha1. A sha1 that is not 40 lower-case hex digits is outside the
// contract (the library file's parser refuses it first); for one, the result is all zero bytes.
std::array<uint8_t, 20> Identity(const Costume& c);

using HeadPair = std::pair<uint16_t, uint16_t>;  // (part tpr, part cat) file numbers

// The distinct head part pairs of `character`'s retail records, in record order. Read from the image before any patch.
// Records m = 0 .. costumes::RecordCount(guest, character) - 1 of her block; a record whose pair is (0xFFFF, 0xFFFF) is
// skipped, and so is one whose body tpr `is_placeholder` (plan amendment C17); each remaining pair is listed once, at its
// first remaining record. is_placeholder(file): true when global file number `file`'s entry in the RETAIL archive (as on
// disk, never through an overlay) is an empty costume slot (16 bytes of 0x77). The caller binds it; an empty function
// counts every record.
std::vector<HeadPair> RetailHeads(const GuestBytes& guest, uint32_t character,
                                  const std::function<bool(uint32_t file)>& is_placeholder);

}  // namespace doa4::library
