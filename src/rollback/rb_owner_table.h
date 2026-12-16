// Rung 2's owner table (plan T19 Step 6b; ledger A12, R430 (1)): library-owned guest words that no game code reads,
// masked by tools/rb_rung2_compare.py's `check --owner-table` only where the tested and reference runs differ inside
// them. The rollback exe (DOA4_ROLLBACK) reads the table file named by DOA4_RB_OWNER_TABLE at session start and writes
// sweep_owner.d4s (sweep.d4s's layout, each block hashed with the table's ranges also zeroed) and owner_words.d4w (per
// row, every entry's raw guest bytes). Pure and standard C++ only (host-tested, tests/host/rb_owner_table_host_test.cpp);
// tools/rb_rung2_compare.py holds the Python twin of ParseOwnerTable and the hash.
#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace doa4::rb::owner {

inline constexpr size_t kMaxEntries = 64;
inline constexpr uint32_t kMinLength = 4;
inline constexpr uint32_t kMaxLength = 0x1000;
inline constexpr uint64_t kFnvOffset = 0xCBF29CE484222325ull;  // FNV-1a 64
inline constexpr uint64_t kFnvPrime = 0x100000001B3ull;
inline constexpr char kWordsMagic[9] = "D4RBOWN1";

struct Entry {
  uint32_t address = 0;
  uint32_t length = 0;
  std::string owner;
};

struct OwnerTable {
  bool ok = false;
  std::string why;  // the refusal ("line <n>: ..." or "more than 64 entries"); empty when ok
  std::vector<Entry> entries;  // file order; empty unless ok
  uint64_t hash = kFnvOffset;  // TableHash(entries); the empty table's hash unless ok
};

// Parses the table file's text. One line per entry (LF separated, one trailing CR stripped):
//   <address: 8 hex digits> <length: 1-8 hex digits> <owner: one token> | <writer text> | <evidence text>
// exactly the regular expression ^([0-9A-Fa-f]{8}) ([0-9A-Fa-f]{1,8}) (\S+) \| (.*) \| (.*)$ (the texts may be
// empty; \S and the blank test use the set space, \t, \n, \v, \f, \r). Blank lines and lines whose first character
// other than that set is '#' are skipped. Refusals, the first in file order wins (line numbers are 1-based):
// "line <n>: malformed", "line <n>: address not 4-aligned", "line <n>: length not a multiple of 4", "line <n>: length
// out of range" (4..0x1000), "line <n>: outside the swept range" (address < data_lo, or address + length > data_hi
// in 64 bits), "line <n>: overlaps line <m>" (m the lowest earlier entry's line it overlaps), "more than 64 entries"
// (at the 65th accepted entry). Zero entries is accepted.
OwnerTable ParseOwnerTable(std::string_view text, uint32_t data_lo, uint32_t data_hi);

// FNV-1a 64 over the bytes of "%08X %X\n" (address, length) per entry in file order; the owner and texts are not
// hashed. The empty table's hash is the offset basis 0xCBF29CE484222325.
uint64_t TableHash(const std::vector<Entry>& entries);

// owner_words.d4w's header: "D4RBOWN1", u32 count, then u32 address, u32 length per entry (little-endian, as
// np_core's EncodeSweepHeader writes). A row (written by the session): u32 frame, then each entry's `length` raw guest
// bytes in entry order, as they lie in guest memory (big-endian words).
std::string OwnerWordsHeader(const std::vector<Entry>& entries);

// The entries' ranges as (address, length) pairs, for np_core's BlockRegions.
std::vector<std::pair<uint32_t, uint32_t>> TableRanges(const std::vector<Entry>& entries);

// Built-in audited 0.3.9 rollback owner-table entries (exact 26 entries from tools/rb_rung2_owner_table.txt,
// hash 0x949F2C68AC0C0168): library-owned D3D fence/swap-index/RT0-save, XAudio DSP/sound-engine/XACT-stream/BGM, CRT
// atexit, and CRI boundary-pass words that no game logic reads, masked from the online rollback checksum sweep.
const std::vector<Entry>& AuditedRollbackEntries();
std::vector<std::pair<uint32_t, uint32_t>> AuditedRollbackRanges();

// Zeroes the host-wall-clock-dependent D3D Fence word (+0x04) of any static Xbox 360 D3DResource embedded in a
// rollback sweep block (big-endian signature: Common = flags | (type << 16) | 1 with type in 1..4
// [VB/IB/Texture/Surface] and optional D3DCOMMON_CPU_CACHED_MEMORY / D3DCOMMON_D3DCREATED flags in bits 30..31,
// Fence != 0, ReadFence == 0xFFFF0000, and either Identifier == 0xFFFF0000, a valid D3DVertexBuffer (type 1)
// GPUVERTEX_FETCH_CONSTANT dword[0] at +0x0C, or an aligned non-zero D3DIndexBuffer (type 2) Address at +0x0C). Copies
// raw into *scratch lazily on the first modification; returns true iff *scratch holds the canonicalized bytes.
bool ZeroStaticD3dResourceFences(const uint8_t* raw, size_t len, std::vector<uint8_t>* scratch, bool in_scratch);

// Audited direct-caller and cached-binding .data slots (sorted ascending) that store process-heap D3D shader/surface
// pointers returned by sub_82751AF0 / sub_827517E8 / sub_8274E6B0 (all indirect wrapper callers are tracked dynamically
// via NoteRbD3dSlot). Canonicalizing only exact tracked slots prevents IEEE-754 floats in 2.0..8.0 (0x40000000..0x41000000)
// from colliding with process-heap D3D addresses on one peer only.
const std::vector<uint32_t>& StaticRbD3dSurfaceSlots();

// Canonicalizes any 4-byte aligned guest .data slot in StaticRbD3dSurfaceSlots() or sorted `extra_slots` that lies
// within [block_lo, block_lo + len) AND whose current big-endian 32-bit word matches a live key in sorted `ptr_map`
// (ptr -> canonical_id). Copies raw into *scratch lazily on the first modification; leaves zero/untracked words intact.
bool CanonicalizeTrackedD3dSlots(uint32_t block_lo, const uint8_t* raw, size_t len,
                                 const std::vector<std::pair<uint32_t, uint32_t>>& ptr_map,
                                 const std::vector<uint32_t>& extra_slots, std::vector<uint8_t>* scratch,
                                 bool in_scratch);

}  // namespace doa4::rb::owner
