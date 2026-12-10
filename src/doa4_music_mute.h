// Pure, host-testable guard that temporarily mutes DOA4's BGM audio category (category 0) during per-tick
// sound-engine volume application without modifying the player's saved in-game BGM volume (profile + 0x21).
//
// In DOA4's audio engine, *(u32*)0x831A7AD8 points to a 3-float category volume table in guest memory:
//   [0] BGM (category 0, from profile + 0x21)
//   [1] Voice / movie (category 1, from profile + 0x20)
//   [2] Sound effects (category 2, from profile + 0x22)
// The hooks around sub_82771650, sub_827723A0, and sub_82776988 wrap each call in ScopedBgmMute while
// doa4_mute_music is true. The destructor restores the saved raw word only if the slot is still zero (atomic CAS),
// so a concurrent game-thread write of a new BGM volume is never clobbered.
#pragma once

#include <atomic>
#include <cstdint>
#include <optional>

namespace doa4::music_mute {

inline constexpr uint32_t kVolumeTablePtrAddr = 0x831A7AD8u;
inline constexpr uint32_t kGuestAddrMin = 0x00010000u;
inline constexpr uint32_t kGuestAddrMax = 0xC0000000u;
inline constexpr uint32_t kVolumeTableBytes = 12u;  // three 32-bit floats: BGM, voice/movie, SE

inline std::optional<uint32_t> BgmVolumeAddr(const uint8_t* base, uint32_t ptr_addr = kVolumeTablePtrAddr) {
  if (!base) return std::nullopt;
  const uint8_t* p = base + ptr_addr;
  const uint32_t table = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
  if ((table & 3u) != 0u) return std::nullopt;
  if (table < kGuestAddrMin || table > kGuestAddrMax - kVolumeTableBytes) return std::nullopt;
  return table;
}

class ScopedBgmMute {
 public:
  ScopedBgmMute(uint8_t* base, bool muted, uint32_t ptr_addr = kVolumeTablePtrAddr) {
    if (!muted) return;
    const std::optional<uint32_t> addr = BgmVolumeAddr(base, ptr_addr);
    if (!addr) return;
    slot_ = reinterpret_cast<uint32_t*>(base + *addr);
    saved_ = std::atomic_ref<uint32_t>(*slot_).exchange(0u, std::memory_order_acq_rel);
  }

  ~ScopedBgmMute() {
    if (!slot_) return;
    uint32_t expected = 0u;
    std::atomic_ref<uint32_t>(*slot_).compare_exchange_strong(expected, saved_, std::memory_order_acq_rel,
                                                              std::memory_order_relaxed);
  }

  ScopedBgmMute(const ScopedBgmMute&) = delete;
  ScopedBgmMute& operator=(const ScopedBgmMute&) = delete;

  bool active() const { return slot_ != nullptr; }

 private:
  uint32_t* slot_ = nullptr;
  uint32_t saved_ = 0u;
};

}  // namespace doa4::music_mute
