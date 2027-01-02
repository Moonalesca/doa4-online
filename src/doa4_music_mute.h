// Pure, host-testable guard that temporarily mutes DOA4's BGM audio category (category 1, offset +4) during per-tick
// sound-engine volume application without modifying the player's saved in-game BGM volume (profile + 0x20).
//
// In DOA4's audio engine, *(u32*)0x831A7AD8 points to a 3-float category volume table in guest memory
// (verified in sub_823069B8, sub_8251D328, and pause ducking sub_82730EF8):
//   [0] (+0) SE / sound effects (from profile + 0x21, Options -> Sound row 1)
//   [1] (+4) BGM / music        (from profile + 0x20, Options -> Sound row 0)
//   [2] (+8) Voice / movie      (from profile + 0x22, Options -> Sound row 2)
// The hooks around sub_82771650, sub_827723A0, and sub_82776988 wrap each call in ScopedBgmMute while
// doa4_mute_music is true. The destructor restores the saved raw word only if the slot is still zero (atomic CAS),
// so a concurrent game-thread write of a new BGM volume is never clobbered.
#pragma once

#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <optional>

namespace doa4::music_mute {

inline constexpr uint32_t kVolumeTablePtrAddr = 0x831A7AD8u;
inline constexpr uint32_t kGuestAddrMin = 0x00010000u;
inline constexpr uint32_t kGuestAddrMax = 0xC0000000u;
inline constexpr uint32_t kVolumeTableBytes = 12u;  // three 32-bit floats: SE, BGM, Voice
inline constexpr uint32_t kBgmCategoryOffset = 4u;  // slot [1] = BGM (from profile + 0x20)
inline constexpr uint32_t kVolumeStepAddr = 0x8217E8F4u;  // float: what a slot gains with each of a setting's 100 steps

inline std::optional<uint32_t> BgmVolumeAddr(const uint8_t* base, uint32_t ptr_addr = kVolumeTablePtrAddr) {
  if (!base) return std::nullopt;
  const uint8_t* p = base + ptr_addr;
  const uint32_t table = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
  if ((table & 3u) != 0u) return std::nullopt;
  if (table < kGuestAddrMin || table > kGuestAddrMax - kVolumeTableBytes) return std::nullopt;
  return table + kBgmCategoryOffset;
}

// The player's effects volume, 0 to 1, for sounds we play ourselves; nothing while the game has no volume table.
inline std::optional<float> EffectsVolume(const uint8_t* base, uint32_t ptr_addr = kVolumeTablePtrAddr,
                                          uint32_t step_addr = kVolumeStepAddr) {
  const std::optional<uint32_t> bgm = BgmVolumeAddr(base, ptr_addr);
  if (!bgm) return std::nullopt;
  const auto load = [base](uint32_t addr) {
    const uint8_t* p = base + addr;
    return std::bit_cast<float>((uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]));
  };
  // sub_8251D328 and sub_82730EF8 store setting (0 to 100) * step, halved while the game is paused.
  const float raw = load(*bgm - kBgmCategoryOffset), step = load(step_addr);
  if (!std::isfinite(raw)) return 1.0f;
  return std::clamp(raw / (std::isfinite(step) && step > 1e-5f ? 100.0f * step : 1.0f), 0.0f, 1.0f);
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
