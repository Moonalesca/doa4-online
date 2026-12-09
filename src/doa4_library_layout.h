// The costume library's layout: the ordered list a process runs with (plan rule D1), each costume's dense file numbers
// (D2), the second file table's bytes, the archive's appended entries and the costume table rows.
//
// D1: characters ascending; inside a character the colour slots (`builtin`) first, then the format 2 outfits whose source
// is exactly `doa2u` (IsDoa2uSource; DOA2U Task 6, design 6: listed before the swimsuits), then the format 2 outfits whose
// source is exactly `doa3` (IsDoa3Source; DOA3 Task 6: listed after doa2u and before the swimsuits), then the library
// costumes (`loaded`) in their order, then every other format 2 outfit, each group in its own order (Load's). Only
// outfits move: a format 1 manifest in a folder named `doa2u` or `doa3` keeps its place among the library costumes, so a
// library with no `doa2u` or `doa3` outfit is listed as before Task 6. k is an entry's position in that whole list.
// D2: numbers are given in list order from 1640, densely. A format 1 entry (colour slot or library costume) takes 4:
// {0 body tpr, 1 body cat, 2 part tpr, 3 part cat}, used or not, so a library of format 1 entries only numbers costume k
// 1640 + 4k + {0..3} as before Task 4. A format 2 outfit takes 2 per distinct body (a body whose tpr and cat bytes equal
// an earlier body's, as `body default`, reuses that body's pair) and 2 per part at its first use by a listed outfit (a
// part is its source's `part` line: none after its first use); none and retail rows take none. A "mixed" outfit (DOA2U
// phase 2 Task 11c: R >= 2 parts rows, one that can resolve to a part (part or retail) and one that can resolve to none
// (none or retail)) gives each distinct body a second, "no-part" pair right after its own (4 consecutive numbers per
// body): the game's loader (sub_823FE150 :51-88) loads and frees nothing when the new record has the previous record's
// body pair and no part, so a part loaded for the previous record would stay on. Appended entry i is file number 1640 + i;
// the appended range holds exactly one entry per number.
//
// The list, the numbers, the second table and the rows depend only on the list's identities, never on which costumes
// this PC holds: two PCs with one list build equal tables, and differ only in which appended entries carry data.
// Per-character limits are not applied here (costumes::Apply): an outfit Apply refuses keeps its numbers, as a format 1
// costume Apply refuses does.
//
// No Windows header and no game data: host tests build it as it is.

#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "doa2u_runtime.h"  // PackageFiles and InstallResult only: no function of it is called here
#include "doa4_afs_overlay.h"
#include "doa4_costumes.h"
#include "doa4_library.h"

namespace doa4::library {

struct Entry {                       // one costume of the list a process runs with
  Costume costume;                   // identity set
  bool held = false;                 // this PC has its files
  int replaces = -1;                 // a colour slot taking over a list entry (Alpha red: 1), else -1
  uint16_t retail_cat = 0xFFFF;      // a colour slot's record keeps this retail cat number
  // A format 2 outfit (DOA2U Task 4): set by Order, `costume` then holds its character, label, source and identity, with
  // body 0's pair as its body files and no part files. Its numbers, also set by Order: one (tpr, cat) pair per body in
  // body order (a body equal to an earlier one, as `body default`, has that body's pair) and one per parts row in row order
  // (a kPart row its part's pair; none and retail rows (0xFFFF, 0xFFFF): TableRows resolves a retail row).
  // no_part_numbers (Task 11c): a mixed outfit's (D2) no-part pair per body in body order (a reusing body has its body's),
  // the pair of every record whose part resolves to none (the loader's flags-0 path, D2); empty for every other outfit.
  std::optional<Outfit> outfit;
  std::vector<HeadPair> body_numbers, row_numbers, no_part_numbers;
};

struct Layout {
  std::vector<Entry> list;                        // D1's order
  std::vector<std::string> refused;               // Order's refusals, in D1 order (the lines and reasons: see Order)
  // One appended entry, file number 1640 + i for uses[i]: list entry k's file `file` (0 body tpr, 1 body cat, 2 part tpr,
  // 3 part cat, and for a mixed outfit 4 no-part body tpr, 5 no-part body cat) of its body `index` (file 0-1, 4-5) or
  // parts row `index` (file 2-3) for an outfit; index 0 for a format 1 entry. Files 4-5 carry body `index`'s own sources.
  struct Use {
    size_t k = 0;
    uint8_t file = 0;
    int index = 0;
  };
  std::vector<Use> uses;        // set by Order; empty in a hand-built layout (then 4 per list entry, D2)
  std::vector<uint32_t> first;  // set by Order: each list entry's first file number
  // D2 for a format 1 entry: its numbers first[k] + {0..3} (1640 + 4k when every entry before it is format 1).
  uint32_t FileNumber(size_t k, uint32_t j) const { return (k < first.size() ? first[k] : 1640 + 4 * uint32_t(k)) + j; }
  // The appended entries' count: uses.size(), or 4 per list entry for a hand-built layout.
  uint64_t NumberCount() const;

  // NumberCount() rows of file_rows::RowBytes(archive, first_entry + i), for every entry held or not. Empty when there are
  // no numbers, or when first_entry + NumberCount() > 65536 (an entry number would not fit 16 bits: the archive cannot be
  // grown that far).
  std::vector<uint8_t> SecondTable(uint8_t archive, uint32_t first_entry) const;

  // Exactly NumberCount() entries, entry i for number 1640 + i. Its list entry not held, or held with no Checked (format 1)
  // or CheckedOutfit (an outfit) of an equal identity: null (the 16-byte placeholder). Otherwise the first such one's
  // sources: a format 1 entry's body tpr; its body cat for a library costume; its part tpr and part cat for a costume with
  // its own head (every other of its 4 entries null); an outfit's body u pair (bodies[u]), its no-part pair (bodies[u]
  // again: two entries on one source, no copy) and the parts row r pair (parts[r]) of the outfit that numbered the part.
  std::vector<afs::Appended> AppendedEntries(const std::vector<Checked>& held,
                                             const std::vector<CheckedOutfit>& held_outfits = {}) const;

  // One row per list entry, in list order; label and character are the costume's; key "<source>/<label>" for a library
  // costume or outfit, empty for a colour slot (costumes::Extra::key). A colour slot (no body cat file): {FileNumber(k, 0),
  // retail_cat, 0xFFFF, 0xFFFF}, replaces = its Entry's. A library costume: body {FileNumber(k, 0), FileNumber(k, 1)},
  // replaces -1; parts {FileNumber(k, 2), FileNumber(k, 3)} with its own head, heads(character)[i] for head index i below
  // that list's size, else (0xFFFF, 0xFFFF) (an empty head list, where index 0 is the only valid one; any other index).
  // An outfit (U bodies, R rows): replaces -1 and U x R `records`, record v = r * U + u holding body u's pair and row r's
  // (a part's numbers; a retail:n row heads(character)[n], (0xFFFF, 0xFFFF) when n is not below that list's size; a none
  // row (0xFFFF, 0xFFFF)); its body and part fields hold record 0. In a mixed outfit (D2) a record whose part is (0xFFFF,
  // 0xFFFF) holds body u's no-part pair instead, so no record with a part shares a body pair with one without (the
  // loader, sub_823FE150 :51-88, would keep the old part on).
  std::vector<costumes::Extra> TableRows(const std::function<std::vector<HeadPair>(uint32_t)>& heads) const;

  // The split check's records (costumes::WriteSplitsAndCheck, DOA2U Task 5): one per library costume or outfit of the list,
  // in list order (colour slots take none), `rows` being this layout's TableRows. Key and character as the row's; bodies the
  // entry's body files (an outfit's U bodies); a record's head part is read from its row: a part pair other than (0xFFFF,
  // 0xFFFF) is the costume's own part (format 1 `own`, an outfit's `part` row: `parts` with the files' sizes) or a retail
  // part (`retail_part`); (0xFFFF, 0xFFFF) sets `without_part` (none, retail on an empty list, format 1 head 0 there).
  // `outfit_part`: an outfit with a `part` row. A row missing from `rows` (a shorter vector) gives that entry no record.
  std::vector<costumes::SplitRecord> SplitRecords(const std::vector<costumes::Extra>& rows) const;

  // ---- DOA2U Task 6: start-up wiring ----

  // The keys (Extra::key, "<source>/<label>") of the listed outfits whose source IsDoa2uSource or IsDoa3Source: the
  // extras that yield to the others when a character's limit binds (costumes::Apply's `yielding`). Format 1 costumes
  // never yield.
  std::set<std::string> YieldingKeys() const;

  // The archive overlay's label of appended entry i (file number 1640 + i), from uses[i]: "<name> body tpr", "body cat",
  // "part tpr" or "part cat" for a format 1 entry (name "<source>/<label>", or the label of a colour slot); for an outfit
  // "<name> body <u> tpr|cat" (body u), "<name> body <u> no-part tpr|cat" (its no-part pair) or "<name> part <part-id>
  // tpr|cat" (the parts row that numbered it). A hand-built
  // layout (uses empty) reads entry i / 4, file i % 4. Empty past NumberCount().
  std::string UseLabel(size_t i) const;

  // The archive-limit refusal of step 2: "chrone.afs has <entries> entries; <NumberCount()> more would pass 65536".
  std::string GrowRefusal(uint32_t entries) const;

  // The log line of list entry k when it is an outfit (empty otherwise): "k <k>: <source>/<label> charId 0x<c> outfit U<u>
  // R<r> files <a>-<b>", a and b the lowest and highest file number whose `uses` entry has this k.
  std::string OutfitLine(size_t k) const;

  // The line added after the library's summary line when Load kept at least one outfit (empty when it kept none, so a
  // format 1 library prints what it printed before): "format 2: <outfits_loaded> outfits loaded, <listed> listed".
  std::string Format2Line(size_t outfits_loaded) const;

  // InstallPackages' list (Q6.3). Empty unless library_installed && offline_suit_rows (the library Apply's own gate). Else,
  // for each list entry k that is an outfit with a row (rows[k], this layout's TableRows) whose key is not in `refused`
  // (the split check's refusals): one PackageFiles per model of the outfit with a package (roles non-empty), in the
  // outfit's `packages` order, a model named twice (`body default`) once. Its name "<key> <model file name>" (unique per
  // entry); each role file is <user_data>/costumes/<source>/<file name> as Load opens it; the roles map to the fields of the
  // same name (arm-roll arm_roll, head-chains head_chains). A role with no field refuses its outfit (PackageList::refused).
  struct PackageList {
    std::vector<doa2u::PackageFiles> files;
    std::vector<std::string> keys;               // keys[i]: the outfit files[i] belongs to
    std::map<std::string, std::string> refused;  // key -> why, refused while the list was built
  };
  PackageList Packages(const std::filesystem::path& user_data, const std::vector<costumes::Extra>& rows,
                       const std::map<std::string, std::string>& refused, bool library_installed,
                       bool offline_suit_rows) const;
};

// The one rule for a DOA2U source (DOA2U Task 6, design 6): its folder name is exactly "doa2u" (byte compare).
bool IsDoa2uSource(std::string_view source);

// The one rule for a DOA3 source (DOA3 Task 6): its folder name is exactly "doa3" (byte compare).
bool IsDoa3Source(std::string_view source);

// key -> why for every outfit refused by the package step: list.refused, then for each refused entry of `result` (in its
// order) the outfit keys[i] of the entry named so, with the runtime's reason (the first reason per key is kept).
std::map<std::string, std::string> PackageRefusals(const Layout::PackageList& list, const doa2u::InstallResult& result);

// The package count line after the install: "<loaded> packages installed, <refused> refused" (loaded counts distinct
// packages, refused counts entries: doa2u_runtime.h).
std::string PackageCountLine(const doa2u::InstallResult& result);

// D1: sorts `builtin` (the colour slots, held as given), `loaded` (each held) and `outfits` (each held) stably by
// character, in that order inside a character, then walks that order once. An entry is refused (a line
// "<source>/<label>: <why>", or "<label>: <why>" when its source is empty), checked in this order:
//   its identity is all zero:                "its identity could not be computed"
//   an identity already listed (first stays): "the same costume as <source>/<label>" (the kept one, same empty-source rule)
//   its last number would pass 0xFFFE:        "no file number left" (65535 is "no file"; a format 1 entry needs 4, an
//                                             outfit the numbers D2 gives it)
// A refused entry takes no k and no numbers (a part it would have numbered first is numbered by its next listed use): the
// list and the numbers stay dense.
Layout Order(const std::vector<Entry>& builtin, const std::vector<Checked>& loaded,
             const std::vector<CheckedOutfit>& outfits = {});

}  // namespace doa4::library
