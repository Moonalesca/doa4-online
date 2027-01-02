// Pure, host-testable scoped attenuation for DOA4's burning-stage fire / burning-event audio cues:
//   - DOATEC Great Hall (Burning, Stage 0x0D / virtual 0x2A, stage_tc.xsb) — 13% reduced (0.87f = -1.21 dB):
//       0x300D0000 = tc_burn_back_stereo (cueIndex 5, E[51])
//       0x300D0001 = tc_burn_stereo      (cueIndex 4, E[50])
//   - Tritower Heliport (Burning & Inferno, Stage 0x25 / virtual 0x2B & 0x2C, stage_hel.xsb) — 50% reduced (0.50f = -6.02 dB):
//       0x3025000C = hel_bldg_burn_lfe      (cueIndex 26, E[483])
//       0x3025000D = hel_bldg_burn_stereo   (cueIndex 25, E[482], 0x2BD..0x2BF)
//       0x3025000E = hel_bldg_exp_lfe       (cueIndex 27, E[481], Burning timed building explosions)
//       0x3025000F = hel_bldg_exp_stereo    (cueIndex 24, E[480], Burning timed building explosions)
//       0x30250011..0x30250023 = hel_heli*  (E[485..503], Burning evacuating helicopters)
//
// All other cues on those stages (glass/dish/chandelier/pot breaks, electric rope dangerzone
// 0x30250010 hel_danger, electric arcs 0x30250003..0x3025000B, stage ambience 0x30250002, alpha voice
// 0x30250000..0x30250001, BGM, fighter SFX, voices, and UI) and all other stages are left untouched.
//
// In DOA4's audio engine, snd_UpdateVoices3DAndVolume (sub_827723A0) walks voiceBank->listHead->next
// under voiceBank->cs (+0x10) and scales each active voice's 6/12 XAudio channel volumes by
// node->volume (+0x24) * categoryVolume[cat] (* masterVolume). Wrapping sub_827723A0 with
// FireVoiceAttenuator (while holding voiceBank->cs) temporarily scales node->volume by the per-stage
// attenuation factor for matching cues only, then restores the exact original big-endian float bits
// afterward so fades, rollback snapshots, and persistent guest memory remain bit-for-bit untouched.
//
// Attenuation is skipped in Story Mode (0x83035CC0 == 3) and during Story/RTM cutscenes
// (0x83036A30 != 0) so Story Mode keeps 100% original retail audio levels, while non-Story modes
// using the burning stage variants (Offline/Online Versus, Stage Select preview, Sparring, Team
// Battle, Watch, etc.) get the attenuated levels.
//
// Header-only, no SDK dependencies; host-tested by tests/host/fire_audio_host_test.cpp.
#pragma once

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace doa4::fire_audio {

// Exact cue IDs from DOA4's cue table (0x821881B0) and snd.afs (stage_tc.xsb / stage_hel.xsb).
inline constexpr uint32_t kCueGreatHallBurnBack = 0x300D0000u;     // tc_burn_back_stereo
inline constexpr uint32_t kCueGreatHallBurnFront = 0x300D0001u;    // tc_burn_stereo
inline constexpr uint32_t kCueHeliportBurnLfe = 0x3025000Cu;       // hel_bldg_burn_lfe
inline constexpr uint32_t kCueHeliportBurnStereo = 0x3025000Du;    // hel_bldg_burn_stereo
inline constexpr uint32_t kCueHeliportExpLfe = 0x3025000Eu;        // hel_bldg_exp_lfe
inline constexpr uint32_t kCueHeliportExpStereo = 0x3025000Fu;     // hel_bldg_exp_stereo
// Note: 0x30250010 is hel_danger (electric rope dangerzone) and MUST stay at 1.0f.
inline constexpr uint32_t kCueHeliportHeliFirst = 0x30250011u;     // hel_heli_flight
inline constexpr uint32_t kCueHeliportHeliLast = 0x30250023u;      // hel_heli3_takeoff

// Per-stage attenuation (linear amplitude matching DOA4's 0-100 volume scale):
//   - DOATEC Great Hall Burning (fire):                           13% reduced (0.87x = -1.210 dB)
//   - Tritower Heliport Burning/Inferno (fire, explosions, heli): 50% reduced (0.50x = -6.021 dB)
inline constexpr float kGreatHallFireGainScale = 0.87f;
inline constexpr float kHeliportFireGainScale = 0.50f;

// Active game mode and Story/RTM cutscene flags (matches doa4_stage_tiers_hooks.cpp).
inline constexpr uint32_t kGameModeAddr = 0x83035CC0u;   // u8: g_fight_GameMode_2 (3 = Story)
inline constexpr uint32_t kRtmActiveAddr = 0x83036A30u;  // u8: g_script_Vm.active (1 = Story cutscene / RTM active)
inline constexpr uint8_t kGameModeStory = 3u;

// Guest address bounds and verified SndEngine / SndVoiceBank / SndVoiceNode offsets
// (matches doa4_audio_guard_hooks.cpp and generated sub_827723A0 / sub_8277AAD8).
inline constexpr uint32_t kGuestAddrMin = 0x00010000u;
inline constexpr uint64_t kGuestFlatEnd = 0xFFFFF000ull;  // 0xE0000000..0xFFFFFFFF physical heap holds voice arena
inline constexpr uint32_t kSndEngineVoiceBankOff = 0x60u;
inline constexpr uint32_t kVoiceBankListHeadOff = 0x0Cu;
inline constexpr uint32_t kVoiceBankCsOff = 0x10u;

inline constexpr uint32_t kVoiceNodeHandleOff = 0x10u;
inline constexpr uint32_t kVoiceNodeCueIdOff = 0x14u;
inline constexpr uint32_t kVoiceNodeStateOff = 0x1Cu;
inline constexpr uint32_t kVoiceNodeVolumeOff = 0x24u;
inline constexpr uint32_t kVoiceNodeNextOff = 0x120u;
inline constexpr uint32_t kVoiceNodeSize = 0x220u;

inline constexpr uint32_t kVoiceStateSkipped = 1u;
inline constexpr uint32_t kVoiceHandleInvalid = 0xFFFFFFFFu;
inline constexpr uint32_t kMaxWalkNodes = 4096u;
// The entire voice arena (DAT_8310b834) is 0x11000 bytes / 0x220 bytes per node = 128 max live nodes.
inline constexpr size_t kMaxTrackedVoices = 128u;

constexpr float FireStageNoiseGainScale(uint32_t cue_id) noexcept {
  if (cue_id == kCueGreatHallBurnBack || cue_id == kCueGreatHallBurnFront) {
    return kGreatHallFireGainScale;
  }
  if (cue_id == kCueHeliportBurnLfe || cue_id == kCueHeliportBurnStereo ||
      cue_id == kCueHeliportExpLfe || cue_id == kCueHeliportExpStereo ||
      (cue_id >= kCueHeliportHeliFirst && cue_id <= kCueHeliportHeliLast)) {
    return kHeliportFireGainScale;
  }
  return 1.0f;
}

constexpr bool IsFireStageNoiseCue(uint32_t cue_id) noexcept {
  return FireStageNoiseGainScale(cue_id) != 1.0f;
}

// Preserve original retail audio levels in Story Mode (mode == 3) and Story/RTM cutscenes
// (0x83036A30 != 0); attenuate in all other modes (Versus offline/online, Stage Select preview,
// Sparring, Team Battle, Watch, etc.).
constexpr bool ShouldAttenuateForMode(uint8_t game_mode, uint8_t rtm_active) noexcept {
  return game_mode != kGameModeStory && rtm_active == 0u;
}

inline bool ShouldAttenuateGuestAt(const uint8_t* base, uint32_t game_mode_addr, uint32_t rtm_active_addr,
                                   uint64_t guest_limit = kGuestFlatEnd) noexcept {
  if (!base) return false;
  if (uint64_t(game_mode_addr) + 1u > guest_limit || uint64_t(rtm_active_addr) + 1u > guest_limit) {
    return false;
  }
  return ShouldAttenuateForMode(base[game_mode_addr], base[rtm_active_addr]);
}

inline bool ShouldAttenuateGuest(const uint8_t* base, uint64_t guest_limit = kGuestFlatEnd) noexcept {
  return ShouldAttenuateGuestAt(base, kGameModeAddr, kRtmActiveAddr, guest_limit);
}

namespace detail {

constexpr bool ValidRange(uint32_t addr, uint32_t size, uint64_t guest_limit) noexcept {
  return addr >= kGuestAddrMin && (addr & 3u) == 0u && uint64_t(addr) + size <= guest_limit;
}

inline uint32_t LoadBe32(const uint8_t* base, uint32_t addr) noexcept {
  const uint8_t* p = base + addr;
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

inline void StoreBe32(uint8_t* base, uint32_t addr, uint32_t val) noexcept {
  uint8_t* p = base + addr;
  p[0] = static_cast<uint8_t>(val >> 24);
  p[1] = static_cast<uint8_t>(val >> 16);
  p[2] = static_cast<uint8_t>(val >> 8);
  p[3] = static_cast<uint8_t>(val);
}

}  // namespace detail

// Translate and validate each guest range before following a voice-bank pointer.
template <typename Map>
inline std::optional<uint32_t> ResolveVoiceBankMapped(uint32_t engine_addr, Map map) noexcept {
  const auto* engine = map(engine_addr, kSndEngineVoiceBankOff + 4u, false);
  if (!engine) return std::nullopt;
  const uint32_t voice_bank = detail::LoadBe32(engine, kSndEngineVoiceBankOff);
  if (!map(voice_bank, kVoiceBankCsOff + 4u, true)) return std::nullopt;
  return voice_bank;
}

inline std::optional<uint32_t> ResolveVoiceBank(const uint8_t* base, uint32_t engine_addr,
                                                uint64_t guest_limit = kGuestFlatEnd) noexcept {
  return ResolveVoiceBankMapped(engine_addr, [=](uint32_t addr, uint32_t size, bool) {
    return base && detail::ValidRange(addr, size, guest_limit) ? base + addr : nullptr;
  });
}

class FireVoiceAttenuator {
 public:
  struct SavedVolume {
    uint32_t node_addr = 0u;
    uint32_t orig_be_bits = 0u;
  };

  size_t Apply(uint8_t* base, uint32_t voice_bank, uint64_t guest_limit = kGuestFlatEnd) noexcept {
    return ApplyMapped(voice_bank, [=](uint32_t addr, uint32_t size, bool) {
      return base && detail::ValidRange(addr, size, guest_limit) ? base + addr : nullptr;
    });
  }

  template <typename Map>
  size_t ApplyMapped(uint32_t voice_bank, Map map) noexcept {
    count_ = 0u;
    const auto* bank = map(voice_bank, kVoiceBankListHeadOff + 4u, false);
    if (!bank) return 0u;
    const uint32_t head = detail::LoadBe32(bank, kVoiceBankListHeadOff);
    const auto* head_ptr = map(head, kVoiceNodeSize, false);
    if (!head_ptr) return 0u;

    uint32_t cur = detail::LoadBe32(head_ptr, kVoiceNodeNextOff);
    uint32_t guard = 0u;
    while (guard++ < kMaxWalkNodes) {
      auto* node = map(cur, kVoiceNodeSize, true);
      if (!node) break;
      const uint32_t state = detail::LoadBe32(node, kVoiceNodeStateOff);
      const uint32_t handle = detail::LoadBe32(node, kVoiceNodeHandleOff);
      const uint32_t cue_id = detail::LoadBe32(node, kVoiceNodeCueIdOff);
      const float gain_scale = FireStageNoiseGainScale(cue_id);
      if (state != kVoiceStateSkipped && handle != kVoiceHandleInvalid && gain_scale != 1.0f &&
          std::isfinite(gain_scale) && gain_scale >= 0.0f && !AlreadySaved(cur) && count_ < saved_.size()) {
        const uint32_t orig_bits = detail::LoadBe32(node, kVoiceNodeVolumeOff);
        const float orig_vol = std::bit_cast<float>(orig_bits);
        if (std::isfinite(orig_vol) && orig_vol != 0.0f) {
          const float scaled_vol = orig_vol * gain_scale;
          if (std::isfinite(scaled_vol)) {
            saved_[count_++] = SavedVolume{cur, orig_bits};
            detail::StoreBe32(node, kVoiceNodeVolumeOff, std::bit_cast<uint32_t>(scaled_vol));
          }
        }
      }
      cur = detail::LoadBe32(node, kVoiceNodeNextOff);
    }
    return count_;
  }

  void Restore(uint8_t* base) noexcept {
    RestoreMapped([=](uint32_t addr, uint32_t, bool) {
      return base ? base + addr : nullptr;
    });
  }

  template <typename Map>
  void RestoreMapped(Map map) noexcept {
    for (size_t i = count_; i > 0u; --i) {
      const SavedVolume& s = saved_[i - 1u];
      auto* node = map(s.node_addr, kVoiceNodeSize, true);
      if (node) detail::StoreBe32(node, kVoiceNodeVolumeOff, s.orig_be_bits);
    }
    count_ = 0u;
  }

  size_t active_count() const noexcept { return count_; }

 private:
  bool AlreadySaved(uint32_t node_addr) const noexcept {
    for (size_t i = 0u; i < count_; ++i) {
      if (saved_[i].node_addr == node_addr) return true;
    }
    return false;
  }

  std::array<SavedVolume, kMaxTrackedVoices> saved_{};
  size_t count_ = 0u;
};

}  // namespace doa4::fire_audio
