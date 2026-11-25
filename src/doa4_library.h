// The costume library: costumes, their identities, a character's retail head parts, the library manifest's parser, the
// legacy swimsuit manifest's mapping, and Load, which reads and checks every costume source under a user-data folder.
//
// Identity (plan rule D5): SHA-1 over
//   the ASCII text "doa4-costume 1", one LF (0x0A),
//   one byte character, one byte head (kOwnHead = 255 for the costume's own head, else an index into RetailHeads),
//   then the 20 raw SHA-1 bytes of each PRESENT file, in the order body tpr, body cat, part tpr, part cat.
// Names, sizes, label and source are not part of it, so a renamed or re-labelled costume keeps its identity.

#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "doa4_afs_overlay.h"
#include "doa4_guest.h"
#include "doa4_suits_manifest.h"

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

// A costume that passed every check, with its files held open (on Windows without write sharing, so they cannot change
// while the Loaded lives). part_tpr and part_cat are null unless the costume has its own head.
struct Checked {
  Costume costume;
  std::shared_ptr<const afs::Source> body_tpr, body_cat, part_tpr, part_cat;
};

struct Loaded {
  std::vector<Checked> costumes;     // D3's source order, then each source's manifest order; Order() sorts per character
  std::vector<std::string> skipped;  // "<source>/<label>: <why>" for a costume, "<source>: <why>" for a whole source
};

struct ParseResult {
  std::vector<Costume> costumes;  // empty when error is set (nothing partial)
  std::string error;
};

// D4. The library manifest (manifest.txt of a sub-folder of <user data>/costumes):
//   doa4-costumes 1
//   costume <char 0-24> <head: own|0-254> <label: 1-32 of A-Za-z0-9._-> <tpr file> <size> <sha1> <cat file> <size> <sha1>
//           [<part tpr file> <size> <sha1> <part cat file> <size> <sha1>]
// LF or CRLF, a UTF-8 BOM accepted, blank and '#' lines skipped, numbers decimal, file names suits::SafeFileName, sha1 40
// lower-case hex digits. The part fields are present exactly when head is own. The error is "line N: ..." for a line, or
// "empty manifest". Costumes come back with source empty and identity zero; a size is not bounded here (Load refuses one
// above afs::kEntryLimit - 1 by name). Characters 22 and 23 parse; Load refuses them.
ParseResult ParseLibraryManifest(std::string_view text);

// A doax2-suits 1 manifest as library costumes: character, label = suit.Label(), source "doax2_suits", body tpr and cat =
// the suit's files, no part files. File numbers and own:N are ignored. head = the index of (part tpr, part cat) in
// heads(character); a suit with no part (kNoPart) gets head 0, accepted only when her list is empty (Tina). The first suit
// that cannot be mapped makes the error "<label>: not one of her head parts" or "<label>: names no head part, but she has
// K", with no costumes (Load maps suit by suit, so one refused suit leaves the others).
ParseResult FromSuitsManifest(const suits::Manifest& m, const std::function<std::vector<HeadPair>(uint32_t)>& heads);

// A source folder's name (one path component) as UTF-8 with '?' for each unpaired surrogate and each byte below 0x20 or
// 0x7F; never throws. Load names its sources with it; exposed for the host test.
std::string SourceName(const std::filesystem::path& name);

// D3. Reads the sources under `user_data`: the legacy folder doax2_suits (its doax2-suits 1 manifest) first, then each
// sub-folder of costumes that holds a manifest.txt, in bytewise order of the folder's UTF-8 name. A missing doax2_suits or
// costumes folder (or a plain file by that name) is no source and no skip. Checks each costume in this order, the first
// failure naming it: character (22 and 23 take none), head (an index below the size of heads(character), or 0 when that
// list is empty), each file's manifest size (below afs::kEntryLimit), then each file in the order body tpr, body cat, part
// tpr, part cat: suits::OpenChecked, then not shorter than 16 bytes and not an empty slot's bytes (16 of 0x77); then its
// identity (D5), which must not be all zero. Every file of a kept costume stays open in its Checked.
Loaded Load(const std::filesystem::path& user_data, const std::function<std::vector<HeadPair>(uint32_t)>& heads);

}  // namespace doa4::library
