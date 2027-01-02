// Pure, host-testable core for DOA4 Streamer Mode (Esc -> Extras -> Streamer mode).
//
// Silences ONLY DOA4's licensed Aerosmith audio while leaving all DOA original music,
// Halo (SPARTAN-458 / 0x80000021), and imported Jukebox tracks (DOA2U/DOA3/DOAX2) untouched:
//   - Native DOA4 BGM cues (SOUND/bgm_stream.xwb):
//       0x80000001 = bgm_amazing  (Aerosmith - "Amazing", credits / BGM Test / Jukebox)
//       0x8000000a = bgm_eat      (Aerosmith - "Eat the Rich", opening intro / BGM Test / Jukebox)
//   - Pre-rendered CRI Sofdec movies (movie/):
//       helena.sfd                (Helena's ending + credits with Aerosmith - "Amazing")
//       doa4_usa_cm.sfd           (DOA4 US commercial with Aerosmith - "Eat the Rich")
//   - Jukebox DOA4 catalog IDs:
//       "doa4:bgm_amazing", "doa4:bgm_eat"
//
// Online lockstep & rollback safety:
//   BgmSourceSilencer temporarily zeroes SndBgmSource::volume (+0x14) for active blocked BGM
//   sources under bgmSources->criticalSection (+0x260) around snd_ApplySourceVolumesLocked
//   (sub_82771650), then restores the exact original big-endian float bits immediately afterward
//   so fades, rollback snapshots, and persistent guest memory remain bit-for-bit untouched.
//
// Struct offsets verified directly from compiled PPC sub_82771650, sub_827718B8, sub_82777770:
//   SndEngine::bgmSources           = +0x64 (100)
//   SndBgmSourceManager::sources[0] = +0x08 (stride 0xA0, count 3)
//   SndBgmSourceManager::cs         = +0x260 (608, 28-byte RTL_CRITICAL_SECTION)
//   SndBgmSource::inUse             = +0x08 (manager + 0x10)
//   SndBgmSource::volume            = +0x14 (manager + 0x1C)
//   SndBgmSource::cue               = +0x84 (manager + 0x8C; XactCue* checked != 0 in sub_82771650)
//   SndBgmSource::cueId             = +0x8C (manager + 0x94)
//
// Header-only, zero SDK/OS/ImGui dependencies; host-tested by tests/host/streamer_mode_host_test.cpp.
#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace doa4::streamer_mode {

inline constexpr uint32_t kCueAerosmithAmazing = 0x80000001u;     // bgm_amazing
inline constexpr uint32_t kCueAerosmithEatTheRich = 0x8000000au;  // bgm_eat

inline constexpr std::string_view kTrackIdAerosmithAmazing = "doa4:bgm_amazing";
inline constexpr std::string_view kTrackIdAerosmithEatTheRich = "doa4:bgm_eat";

inline constexpr int32_t kMovieMuteVolumeDbTenths = -960;  // -0x3C0 (-96.0 dB silence in mwply_SetVolume)

inline constexpr uint32_t kGuestAddrMin = 0x00010000u;
inline constexpr uint64_t kGuestFlatEnd = 0xFFFFF000ull;

inline constexpr uint32_t kSndEngineBgmSourcesOff = 0x64u;
inline constexpr uint32_t kBgmManagerSourcesOff = 0x08u;
inline constexpr uint32_t kBgmManagerCsOff = 0x260u;
inline constexpr uint32_t kBgmManagerCsBytes = 28u;
inline constexpr uint32_t kBgmManagerMinBytes = kBgmManagerCsOff + kBgmManagerCsBytes;

inline constexpr uint32_t kBgmSourceStride = 0xA0u;
inline constexpr uint32_t kBgmSourceCount = 3u;
inline constexpr uint32_t kBgmSourceInUseOff = 0x08u;
inline constexpr uint32_t kBgmSourceVolumeOff = 0x14u;
inline constexpr uint32_t kBgmSourceVoiceOff = 0x84u;
inline constexpr uint32_t kBgmSourceCueIdOff = 0x8Cu;

static_assert(kBgmManagerSourcesOff + kBgmSourceCount * kBgmSourceStride <= kBgmManagerCsOff);

constexpr bool IsBlockedBgmCue(uint32_t cue_id) noexcept {
  return cue_id == kCueAerosmithAmazing || cue_id == kCueAerosmithEatTheRich;
}

constexpr bool IsBlockedJukeboxTrackId(std::string_view track_id) noexcept {
  return track_id == kTrackIdAerosmithAmazing || track_id == kTrackIdAerosmithEatTheRich;
}

namespace detail {

constexpr char ToLowerAscii(char c) noexcept {
  return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

constexpr bool EqualsIgnoreCaseAscii(std::string_view a, std::string_view b) noexcept {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (ToLowerAscii(a[i]) != ToLowerAscii(b[i])) return false;
  }
  return true;
}

constexpr std::string_view PathBasename(std::string_view path) noexcept {
  const size_t sep = path.find_last_of("/\\");
  return (sep == std::string_view::npos) ? path : path.substr(sep + 1u);
}

constexpr bool ValidRange(uint32_t addr, uint32_t size, uint64_t guest_limit) noexcept {
  return addr >= kGuestAddrMin && (addr & 3u) == 0u && uint64_t(addr) + size <= guest_limit;
}

inline uint32_t LoadBe32(const uint8_t* ptr, uint32_t off) noexcept {
  const uint8_t* p = ptr + off;
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

inline void StoreBe32(uint8_t* ptr, uint32_t off, uint32_t val) noexcept {
  uint8_t* p = ptr + off;
  p[0] = static_cast<uint8_t>(val >> 24);
  p[1] = static_cast<uint8_t>(val >> 16);
  p[2] = static_cast<uint8_t>(val >> 8);
  p[3] = static_cast<uint8_t>(val);
}

}  // namespace detail

constexpr bool IsBlockedMoviePath(std::string_view path) noexcept {
  const std::string_view base = detail::PathBasename(path);
  return detail::EqualsIgnoreCaseAscii(base, "helena.sfd") ||
         detail::EqualsIgnoreCaseAscii(base, "doa4_usa_cm.sfd");
}

constexpr int32_t EffectiveMovieVolume(int32_t requested_vol, bool streamer_mode,
                                       bool movie_is_blocked) noexcept {
  return (streamer_mode && movie_is_blocked) ? kMovieMuteVolumeDbTenths : requested_vol;
}

inline std::atomic<bool> g_active_movie_blocked{false};

inline bool OnMovieStart(std::string_view path) noexcept {
  const bool blocked = IsBlockedMoviePath(path);
  g_active_movie_blocked.store(blocked, std::memory_order_release);
  return blocked;
}

inline void OnMovieStop() noexcept {
  g_active_movie_blocked.store(false, std::memory_order_release);
}

inline bool IsActiveMovieBlocked() noexcept {
  return g_active_movie_blocked.load(std::memory_order_acquire);
}

inline std::string ReadGuestAsciiPath(const uint8_t* ptr, size_t max_len = 260u) noexcept {
  if (!ptr || max_len == 0u) return {};
  size_t len = 0u;
  while (len < max_len && ptr[len] != 0u) {
    ++len;
  }
  return std::string(reinterpret_cast<const char*>(ptr), len);
}

template <typename Map>
inline std::optional<uint32_t> ResolveBgmSourceManagerMapped(uint32_t engine_addr, Map map) noexcept {
  const auto* engine = map(engine_addr, kSndEngineBgmSourcesOff + 4u, false);
  if (!engine) return std::nullopt;
  const uint32_t manager = detail::LoadBe32(engine, kSndEngineBgmSourcesOff);
  if (!map(manager, kBgmManagerMinBytes, true)) return std::nullopt;
  return manager;
}

inline std::optional<uint32_t> ResolveBgmSourceManager(const uint8_t* base, uint32_t engine_addr,
                                                       uint64_t guest_limit = kGuestFlatEnd) noexcept {
  return ResolveBgmSourceManagerMapped(engine_addr, [=](uint32_t addr, uint32_t size, bool) {
    return base && detail::ValidRange(addr, size, guest_limit) ? base + addr : nullptr;
  });
}

class BgmSourceSilencer {
 public:
  struct SavedVolume {
    uint32_t source_addr = 0u;
    uint32_t orig_be_bits = 0u;
  };

  size_t Apply(uint8_t* base, uint32_t manager_addr, uint64_t guest_limit = kGuestFlatEnd) noexcept {
    return ApplyMapped(manager_addr, [=](uint32_t addr, uint32_t size, bool) {
      return base && detail::ValidRange(addr, size, guest_limit) ? base + addr : nullptr;
    });
  }

  template <typename Map>
  size_t ApplyMapped(uint32_t manager_addr, Map map) noexcept {
    count_ = 0u;
    for (uint32_t i = 0u; i < kBgmSourceCount; ++i) {
      const uint32_t src_addr = manager_addr + kBgmManagerSourcesOff + i * kBgmSourceStride;
      auto* src = map(src_addr, kBgmSourceStride, true);
      if (!src) continue;
      const uint32_t in_use = detail::LoadBe32(src, kBgmSourceInUseOff);
      const uint32_t voice = detail::LoadBe32(src, kBgmSourceVoiceOff);
      const uint32_t cue_id = detail::LoadBe32(src, kBgmSourceCueIdOff);
      if (in_use != 1u || voice == 0u || !IsBlockedBgmCue(cue_id)) continue;
      const uint32_t orig_bits = detail::LoadBe32(src, kBgmSourceVolumeOff);
      if (orig_bits == 0u) continue;
      saved_[count_++] = SavedVolume{src_addr, orig_bits};
      detail::StoreBe32(src, kBgmSourceVolumeOff, 0u);
    }
    return count_;
  }

  void Restore(uint8_t* base) noexcept {
    RestoreMapped([=](uint32_t addr, uint32_t, bool) { return base ? base + addr : nullptr; });
  }

  template <typename Map>
  void RestoreMapped(Map map) noexcept {
    for (size_t i = count_; i > 0u; --i) {
      const SavedVolume& s = saved_[i - 1u];
      auto* src = map(s.source_addr, kBgmSourceStride, true);
      if (src) detail::StoreBe32(src, kBgmSourceVolumeOff, s.orig_be_bits);
    }
    count_ = 0u;
  }

  size_t active_count() const noexcept { return count_; }

 private:
  std::array<SavedVolume, kBgmSourceCount> saved_{};
  size_t count_ = 0u;
};

}  // namespace doa4::streamer_mode
