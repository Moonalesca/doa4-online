// doa4_duplicate_costumes.h
// The Extras tab's "Hide duplicate imported costumes" box (cvar doa4_hide_duplicate_costumes, saved, off by default).
// Latched once at start-up in a lobby process (including DOA ONLINE rooms; ignored in legacy match processes), mirroring
// doa4_vanilla.h. When latched on, InstallLobbyCostumes filters out duplicate DOA2U and DOA3 outfits before lib::Order()
// using priority DOA4 retail > DOA2U > DOA3. DOA2U-owned DOA3 duplicates are hidden only when the corresponding DOA2U
// outfit is actually loaded, so DOA3-only players keep them.
//
// Portable: standard library + pure repo headers only (no OS or SDK headers).
#pragma once

#include <atomic>
#include <span>
#include <string>
#include <vector>

#include "doa4_colour_make.h"
#include "doa4_library.h"

namespace doa4::duplicate_costumes {

struct Rule {
  const char* source;             // "doa2u" or "doa3"
  int character;                  // DOA4 character id (0..24)
  const char* label;              // Format-2 manifest outfit label (e.g. "kas00", "hik01")
  const char* owner_doa2u_label;  // "" if duplicated by retail DOA4; else owning DOA2U outfit label
};

// Complete compiled duplicate table (68 entries: 34 DOA2U + 34 DOA3).
std::span<const Rule> Rules();

namespace detail {
inline std::atomic<bool> g_latched{false};
inline std::atomic<bool> g_running{false};
}  // namespace detail

// Latches the saved box in a lobby process (including DOA ONLINE); always off in a legacy match process.
inline bool LatchValue(colour_costumes::ProcessKind kind, bool saved) {
  return kind == colour_costumes::ProcessKind::kLobby && saved;
}

// First call sets the running state; later calls are no-ops (changes apply at the next start).
inline void Latch(bool on) {
  bool expected = false;
  if (detail::g_latched.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
    detail::g_running.store(on, std::memory_order_release);
  }
}

inline bool Running() { return detail::g_running.load(std::memory_order_acquire); }

// Test-only reset (mirrors doa4::vanilla::ResetForTest).
inline void ResetForTest() {
  detail::g_running.store(false, std::memory_order_release);
  detail::g_latched.store(false, std::memory_order_release);
}

// Removes duplicate outfits in place (preserving relative order of kept entries) and returns
// "<source>/<label>" for every removed outfit.
std::vector<std::string> FilterOutfits(std::vector<library::CheckedOutfit>& outfits);

}  // namespace doa4::duplicate_costumes
