// The game's file table and a second one for file numbers 1640 and up (the costume library's files; in a match process,
// the extra swimsuits' block, doa4_suits_extra.h).
//
// The game names every file by a global number and reads its 4-byte row {u8 archive, u8 0, be16 entry} from the retail
// table at 0x82C3B2E8 + 4 * file (1640 rows). Costume files (or, in a match process, the extra swimsuits' files) get
// numbers from 1640 on; their rows live in a second table (row i = file 1640 + i) that the app puts in guest memory and
// installs here before guest code runs. RowAddress is the
// one rule every reader uses (copies of the game's four table readers, doa4_file_readers.cpp, read every row at the address
// it returns; and costumes::FileLocation): a number
// with no row gets kSafeFile's row, a file that is never loaded by any costume, so a stray number loads a harmless file
// instead of reading past a table.
//
// No Windows header and no game data: host tests and the Linux job build it as it is.

#pragma once

#include <cstdint>
#include <vector>

namespace doa4::file_rows {

inline constexpr uint32_t kRetailTable = 0x82C3B2E8, kRetailCount = 1640, kNoFile = 0xFFFF;
// avt.afs entry 38 (ruling C13, census notes/research/2026-11-24-c250-census.md Q6): its retail row is at 0x82C3C1C8, its
// 16 bytes are 0x77, and no model record, pick, colour slot or src/ line names it.
inline constexpr uint32_t kSafeFile = 952;

// The installed second table: `count` rows from guest address `table`; Second{} (count 0) is none.
struct Second {
  uint32_t table = 0;
  uint32_t count = 0;
};  // guest rows {u8 archive, u8 0, be16 entry}; row i = file 1640 + i

// The guest address of `file`'s 4-byte row: the retail row below 1640; the second table's row for
// 1640 <= file < 1640 + count; else kSafeFile's retail row. `file` is masked to 16 bits first (what the game's readers do
// with the halfword they load).
uint32_t RowAddress(const Second& second, uint32_t file);

// The app calls Install once, before guest code runs. A later call replaces the installed value (tests set both states),
// and Install(Second{}) means none. Not synchronised: the game's threads read it only after the one call.
void Install(const Second& second);
Second Installed();

// One row in the table's format: {archive, 0, entry high byte, entry low byte}.
std::vector<uint8_t> RowBytes(uint8_t archive, uint16_t entry);

}  // namespace doa4::file_rows
