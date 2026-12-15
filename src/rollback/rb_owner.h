// Whose allocation is it (rollback savestate core, Stage 3, T12; plan G2-I and B6, rulings H2, H4). Pure: no SDK, no
// generated code; tested by tests/host/rb_owner_host_test.cpp. The rule and its tables are tarball/doa4-recomp's
// (GPL-3.0, commit 6f21122): runtime/netplay/heaps.cpp:81-112 (OwnerOf), runtime/game/netplay_state.cpp:28-43 (the
// game threads), :113-118 (the library ranges), :120-126 (the maker), :181-184 (the job thread), :190-195 (the
// allocator ranges), heaps.cpp:68 (the first library allocator ID). Ours adds one clause that is NOT theirs: R43 D2's
// fiber clause (plan M8; see OwnerOf).

#pragma once

#include <cstddef>
#include <cstdint>

namespace doa4::rb {

enum class Owner : uint8_t { kGame, kLibrary, kUnknown };  // kUnknown = the process heap (census T4)

// The start of the generated function holding a guest address; 0 = none.
using FunctionOf = uint32_t (*)(uint32_t guest_address);

// kind = the owner; function = the deciding chain entry's containing function (0 when no entry decided).
struct OwnerResult {
  Owner kind;
  uint32_t function;
};

inline constexpr int kNoAllocatorId = -1;            // a call that did not come through XMemAlloc
inline constexpr int kFirstLibraryAllocatorId = 128;  // XMemAlloc's IDs from here on are Microsoft's libraries'
inline constexpr uint32_t kJobThreadStart = 0x823FC5A0u;       // sub_823FC5A0, the job thread (AllocatesForGame)
inline constexpr uint32_t kMakerFunction = 0x823074E0u;        // D3D's vertex declarations, made for the game
inline constexpr uint32_t kCreateFiberFunction = 0x827924A0u;  // the guest CreateFiber (R43 D2)
inline constexpr uint32_t kConvertThreadToFiberFunction = 0x827923C0u;  // the guest ConvertThreadToFiber (R133)

// Their game threads, by start address (netplay_state.cpp:28-43).
bool IsGameThreadStart(uint32_t start_address);
// Their library code, by RAW address (netplay_state.cpp:113-118).
bool IsLibraryAddress(uint32_t address);
// Their allocators, by RAW address (netplay_state.cpp:190-195).
bool IsAllocatorAddress(uint32_t address);

// The owner of a call (theirs, heaps.cpp:81-112, with the fiber clause):
// - gameThread = IsGameThreadStart(thread_start) or thread_start == kJobThreadStart.
// - The first chain entry whose RAW address is not an allocator decides: function = function_of(entry), kind = kGame
//   when the RAW address is not library code and gameThread, else kLibrary. With no such entry (empty or all
//   allocators) kind = kUnknown and function = 0.
// - With an allocator ID (not kNoAllocatorId) the ID then decides, as theirs (after the chain, overriding it): kGame
//   when ID < kFirstLibraryAllocatorId and gameThread, else kLibrary; except kLibrary with gameThread and function ==
//   kMakerFunction gives kGame. This applies to an all-allocator chain too.
// - Fiber clause (R43 D2, plan M8, ruling R133; NOT theirs): on a game thread, when function_of(any chain entry) is
//   kCreateFiberFunction or kConvertThreadToFiberFunction (both make the 2640-byte fiber record), kind = kGame
//   whatever the ID or the deciding entry says (function stays the deciding entry's).
// The range tests use the RAW address; function_of is used only for function and the named-function compares
// (ruling H4). A null function_of gives function 0 (the maker and fiber compares then never hold).
OwnerResult OwnerOf(const uint32_t* chain, size_t n, uint32_t thread_start, int allocator_id, FunctionOf function_of);

// The greatest of the n sorted starts that is <= address; 0 when n is 0 or address lies below the first start. No end
// is known: an address past the last function gives the last start (ruling H2).
uint32_t FunctionContaining(const uint32_t* starts, size_t n, uint32_t address);

// "game", "library" or "unknown".
const char* OwnerText(Owner kind);

}  // namespace doa4::rb
