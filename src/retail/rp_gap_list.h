// The retail online proof's registered gap functions: their addresses, SDK-free (Task 5 round 5, R64, R65, R67).
// The table of the census's members that are code (np_runs/rp/t5/r5/census_table.txt): addresses in the game's
// code section that are called as functions and that the recompile never registered. rp_gap.cpp pairs each with
// its body and checks at compile time that its table holds these addresses in this order; the host test
// tests/host/rp_gap_host_test.cpp checks the list's rules against generated/ and the census rows.
#pragma once

#include <array>
#include <cstdint>

namespace doa4::rp::live {

inline constexpr std::array<uint32_t, 18> kGapAddresses = {
    0x82406520,  // 0xC bytes
    0x82450C88,  // 0x18 bytes
    0x824B1E40,  // 0x10 bytes
    0x824B1E50,  // 0x10 bytes
    0x827F45F0,  // 0x10 bytes
    0x827F4600,  // 0x10 bytes
    0x827F4610,  // 0x10 bytes
    0x827F4620,  // 0x10 bytes
    0x827F4630,  // 0x10 bytes
    0x827F4640,  // 0x10 bytes
    0x827F4650,  // 0x10 bytes
    0x827F4660,  // 0x10 bytes
    0x827F4670,  // 0x10 bytes
    0x827F4680,  // 0x10 bytes
    0x8287D928,  // 0x10 bytes
    0x8287D938,  // 0x78 bytes
    0x8290C4D0,  // 0x18 bytes
    0x8299E8B0,  // 0x10 bytes
};

// Under --diag each member logs its first kGapEntryLines entries ("diag enter sub_X ..."); the rest are counted.
inline constexpr uint32_t kGapEntryLines = 3;

}  // namespace doa4::rp::live
