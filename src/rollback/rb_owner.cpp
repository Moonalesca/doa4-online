// Whose allocation is it (rollback savestate core, Stage 3, T12; rulings H2, H4). The rule and the tables are after
// tarball/doa4-recomp (GPL-3.0, commit 6f21122): runtime/netplay/heaps.cpp:68, :81-112 and
// runtime/game/netplay_state.cpp:28-43, :113-126, :181-195, copied with their values; the fiber clause is ours (R43
// D2). Pure; see rb_owner.h.

#include "rb_owner.h"

namespace doa4::rb {

bool IsGameThreadStart(uint32_t start_address) {
  switch (start_address) {
    case 0x827929B0u:  // the main thread
    case 0x82370638u:  // worker pools: CPU skinning (five threads)
    case 0x82573A40u:  // five threads
    case 0x8234A160u:  // four
    case 0x82374990u:  // four
    case 0x825689E8u:  // five
    case 0x82573958u:
      return true;
    default:
      return false;
  }
}

bool IsLibraryAddress(uint32_t a) {
  return (a >= 0x8274C280u && a < 0x8276B5F0u) || (a >= 0x8276C450u && a < 0x82774000u) ||
         (a >= 0x827757C8u && a < 0x8277E0C0u) || (a >= 0x827944C0u && a < 0x82797728u) ||
         (a >= 0x827E0000u && a < 0x829FD000u);
}

bool IsAllocatorAddress(uint32_t a) {
  return (a >= 0x82790220u && a < 0x8279026Cu) || (a >= 0x827930E0u && a < 0x82793198u) ||
         (a >= 0x827944C0u && a < 0x82797728u) || (a >= 0x8299D170u && a < 0x8299D238u) ||
         (a >= 0x829FD000u && a < 0x82A10000u);
}

OwnerResult OwnerOf(const uint32_t* chain, size_t n, uint32_t thread_start, int allocator_id, FunctionOf function_of) {
  if (chain == nullptr) n = 0;
  const bool game_thread = IsGameThreadStart(thread_start) || thread_start == kJobThreadStart;
  OwnerResult r{Owner::kUnknown, 0};
  // Theirs: the first entry that is not an allocator decides, by its RAW address.
  for (size_t i = 0; i < n; ++i) {
    const uint32_t a = chain[i];
    if (IsAllocatorAddress(a)) continue;
    r.function = function_of ? function_of(a) : 0u;
    r.kind = !IsLibraryAddress(a) && game_thread ? Owner::kGame : Owner::kLibrary;
    break;
  }
  // Theirs: an allocator ID decides after the chain, with the maker's exception.
  if (allocator_id != kNoAllocatorId) {
    Owner by_id = allocator_id < kFirstLibraryAllocatorId && game_thread ? Owner::kGame : Owner::kLibrary;
    if (by_id == Owner::kLibrary && game_thread && r.function != 0 && r.function == kMakerFunction) by_id = Owner::kGame;
    r.kind = by_id;
  }
  // Ours (R43 D2, M8, R133): a fiber record made by the guest CreateFiber or ConvertThreadToFiber on a game thread is
  // the game's.
  if (game_thread && function_of != nullptr) {
    for (size_t i = 0; i < n; ++i) {
      const uint32_t f = function_of(chain[i]);
      if (f == kCreateFiberFunction || f == kConvertThreadToFiberFunction) {
        r.kind = Owner::kGame;
        break;
      }
    }
  }
  return r;
}

uint32_t FunctionContaining(const uint32_t* starts, size_t n, uint32_t address) {
  if (starts == nullptr || n == 0 || address < starts[0]) return 0;
  // upper_bound: the first start above address; the one before it holds address.
  size_t lo = 0, hi = n;
  while (lo < hi) {
    const size_t mid = lo + (hi - lo) / 2;
    if (starts[mid] <= address) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  return starts[lo - 1];
}

const char* OwnerText(Owner kind) {
  switch (kind) {
    case Owner::kGame:
      return "game";
    case Owner::kLibrary:
      return "library";
    default:
      return "unknown";
  }
}

}  // namespace doa4::rb
