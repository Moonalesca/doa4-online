// A grown archive's ptinfo blocks (costume library, design 5.4).
//
// The game keeps per-archive reader state ("ptinfo") in a block that each partition-table row's +4 word points at,
// sized for the retail archive's entry count. There are two partition tables of 10 rows x 28 bytes, each with its own
// blocks (census notes/research/2026-11-24-c250-census.md Q8):
//   table A 0x82C7F7E8, built in mode 0 (16-bit sector counts, 284 + 2N bytes);
//   table B 0x82C5ED08, built in mode 1 (32-bit sizes, 288 + 4N bytes) at boot and on reload paths.
// A row is {+0 ptid, +4 ptinfo, +8 path "d:\<archive>", +12 path "cache:\<archive>" or 0, +16..+27 written at boot}.
// Both tables name an archive the same way: the +8 path (np_runs/cl/t1/img_parts.txt: row 0 of both is ptid 3,
// +8 0x82221EB0 'd:\chrone.afs'), so a row is found by the file name after the path's last '\' (no case).
//
// An archive served with more entries (afs::Overlay with appended entries) needs both blocks moved to blocks sized for
// the new count before any guest code runs: a grown archive left on its old table-B block overruns into the next
// archive's block, the loader queue and the read handle at boot. Grow moves the pointers only; the game zeroes and
// fills each block when it builds the archive's state (np_runs/c250/REPORT.md: sub_829BBEA0 zeroes it).
//
// Pure C++ over GuestBytes: host tests build it.

#pragma once

#include <cstdint>
#include <string>
#include <string_view>

#include "doa4_costumes.h"
#include "doa4_guest.h"

namespace doa4::archive_grow {

inline constexpr uint32_t kTableA = 0x82C7F7E8, kTableB = 0x82C5ED08, kRowBytes = 28, kRows = 10;

// 288 + 4 * count: mode 1's need, which covers mode 0's 284 + 2 * count.
uint32_t BlockBytes(uint32_t count);

struct Grown {
  uint32_t row_a = 0, old_a = 0, new_a = 0, row_b = 0, old_b = 0, new_b = 0, bytes = 0;
};

// Points the ptinfo word (+4) of `archive`'s row in table A (kTableA + 28*i) and in table B (kTableB + 28*j) at two
// zeroed blocks of BlockBytes(count) bytes from `alloc`. `archive` is a file name such as "chrone.afs". Nothing is
// written unless both rows are found (exactly one row per table, the same ptid in both) and both allocations succeed;
// returns "" or why. A block allocated before the second allocation fails stays allocated and unused (AllocFn has no
// free). The word is stored with guest.write_be32 when given (one store), else byte by byte.
std::string Grow(const GuestBytes& guest, const costumes::AllocFn& alloc, std::string_view archive, uint32_t count,
                 Grown* out);

}  // namespace doa4::archive_grow
