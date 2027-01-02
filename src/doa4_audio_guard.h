// Pure guards for DOA4's XACT voice bank, wavebank teardown, Avatar TV stage audio, and reverb DSP.
// Header-only, no SDK dependencies; host-tested by tests/host/audio_guard_host_test.cpp.
//
// Fixes five root causes of persistent audio loss during Avatar TV spectating (Savannah Safari 0x18
// and all other stages):
//  1. snd_AllocVoiceNodesForSource (0x8277A998) only checked `rc != -1` after snd_InitVoiceNodeFromRequest
//     (0x8277AAD8), even though 0x8277AAD8 frees the node and returns 0x80004005 (E_FAIL) on unloaded
//     soundbanks or unprepared wavebanks — linking a freed SndVoiceNode into voiceBank->listHead and
//     writing into freed memory in the reverb-node branch.
//  2. snd_DestroyWaveBank (0x82541B80) nulled node->cue on state==2 (pending-start) nodes without marking
//     handle=-1, leaking 0x220-byte slots permanently out of the fixed 0x11000-byte arena (0x82F52E84).
//  3. Stereo 3D emitters with spread == 0.0f (Safari E[367,370], Experimental Playground E[18], Gambler's
//     Paradise E[195,202], D.W.A. Coliseum E[328], Tritower Heliport E[481,483,490,495,500]) caused
//     1.0f / 0.0f = +INF inside snd_UpdateVoices3DAndVolume (0x827723A0).
//  4. fight_ApplyRecordHeader (0x823EB380) skipped stopping stage cues on phase-1 transitions when
//     DAT_830335e8 != 0 (Avatar TV), letting looping stage ambient/herd cues accumulate across matches.
//  5. stage_LoadObjectForCurrentSlot (0x82566E80) skipped snd_SetStageDspEffect when DAT_830335e8 != 0,
//     leaving reverbMix stuck ON after reverb stages (0x0C/0x0D/0x13/0x1C), while audiodsp_ProcessReverbBlock
//     (0x8296C020) can permanently latch NaN (which StreamGuard silently zeroes forever).
#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace doa4::audio_guard {

inline constexpr float kMinStereoSpread = 1e-3f;
inline constexpr uint32_t kVoiceStatePendingStart = 2u;
inline constexpr uint32_t kVoiceHandleInvalid = 0xFFFFFFFFu;
inline constexpr uint32_t kVoiceInitFailedHr = 0x80004005u;  // E_FAIL

// snd_FindVoiceByFilter (0x8277B660) filter modes:
//   mode 5 = inclusive [min_id, max_id]
//   mode 6 = exclusive (id < min_id || id > max_id)
// Retail fight_ApplyRecordHeader (0x823EB380) uses mode 6 on [0x30000000, 0x3FFFFFFF] in normal
// fights to keep 0x3xxxxxxx and stop everything else, but skips it when DAT_830335e8 != 0 because
// mode 6 would also stop lobby avatar SFX (0x7xxxxxxx) and lobby BGM/ambient (0x9xxxxxxx).
// For Avatar TV phase-1 resets, stop the exact intersection of retail's non-0x3xxxxxxx cues and
// snd_StopAllSounds (0x82541DE0)'s lobby-preserving set using inclusive mode 5.
struct CueFilterRange {
  uint32_t min_id;
  uint32_t max_id;
};

inline constexpr uint32_t kAvatarTvStopFilterMode = 5u;
inline constexpr std::array<CueFilterRange, 4> kAvatarTvStopRanges = {{
    {0x00000000u, 0x2FFFFFFFu},
    {0x40000000u, 0x6FFFFFFFu},
    {0x80000000u, 0x8FFFFFFFu},
    {0xA0000000u, 0xEFFFFFFFu},
}};

constexpr bool VoiceFilterMatches(uint32_t cue_id, uint32_t min_id, uint32_t max_id, uint32_t mode) {
  if (mode == 5u) return cue_id >= min_id && cue_id <= max_id;
  if (mode == 6u) return cue_id < min_id || cue_id > max_id;
  return false;
}

constexpr bool ShouldAvatarTvPhaseResetStopCue(uint32_t cue_id) {
  for (const auto& r : kAvatarTvStopRanges) {
    if (VoiceFilterMatches(cue_id, r.min_id, r.max_id, kAvatarTvStopFilterMode)) return true;
  }
  return false;
}

// True when snd_InitVoiceNodeFromRequest (0x8277AAD8) returned a valid voice handle.
// sub_8277AAD8 returns a wrapping 32-bit handle counter (skipping -1) on success, and only
// returns -1 (0xFFFFFFFF) or E_FAIL (0x80004005) on failure. Checking those exact sentinels
// avoids falsely rejecting valid handles once the counter wraps past 0x7FFFFFFF.
constexpr bool VoiceInitSucceeded(uint32_t hr) {
  return hr != kVoiceHandleInvalid && hr != kVoiceInitFailedHr;
}

// Clamps stereo 3D emitter spread away from 0 / non-finite values so 1.0f / spread never produces +INF.
inline float SanitizeStereoSpread(uint32_t is_stereo_3d, float spread) {
  if (is_stereo_3d == 0u) return spread;
  if (!std::isfinite(spread) || spread <= kMinStereoSpread) return kMinStereoSpread;
  return spread;
}

// Pending-start voice nodes (state == 2) whose wavebank is being destroyed never registered an XACT
// stop notification; marking handle = -1 lets snd_ReapStoppedVoices / snd_ReapFinishedVoices reclaim them.
constexpr bool ShouldMarkPendingVoiceForReap(uint32_t node_wave_bank, uint32_t destroyed_wave_bank,
                                             uint32_t node_state) {
  return destroyed_wave_bank != 0u && node_wave_bank == destroyed_wave_bank &&
         node_state == kVoiceStatePendingStart;
}

// In Avatar TV spectating (avatar_tv_flag != 0), stop stage cues on phase-1 transitions just like normal fights.
constexpr bool ShouldStopAvatarTvStageVoices(uint8_t received_phase, uint8_t prev_phase,
                                             uint32_t avatar_tv_flag) {
  return received_phase == 1u && prev_phase != 1u && avatar_tv_flag != 0u;
}

// Disable stale stage reverb DSP inherited from a prior non-TV stage when loading a stage on Avatar TV.
constexpr bool ShouldResetStaleAvatarTvReverb(uint32_t avatar_tv_flag, uint32_t stage_dsp_state) {
  return avatar_tv_flag != 0u && stage_dsp_state != 0u;
}

// Operate on already translated host pointers. On hosts with larger pages the
// guest's physical alias is not at base + guest_address.
template <typename BeforeClear>
inline bool SanitizeBigEndianReverbChannels(uint8_t* const channels[5],
                                            uint32_t sample_count,
                                            BeforeClear before_clear) {
  if (sample_count == 0u) return false;
  bool bad = false;
  for (int ch = 0; ch < 5 && !bad; ++ch) {
    const uint8_t* p = channels[ch];
    if (!p) continue;
    for (uint32_t i = 0; i < sample_count; ++i) {
      const uint32_t bits = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) |
                            (uint32_t(p[2]) << 8) | uint32_t(p[3]);
      if ((bits & 0x7F800000u) == 0x7F800000u) {
        bad = true;
        break;
      }
      p += 4;
    }
  }
  if (!bad) return false;
  const size_t byte_len = size_t(sample_count) * 4u;
  for (int ch = 0; ch < 5; ++ch) {
    if (!channels[ch]) continue;
    before_clear(channels[ch], byte_len);
    std::memset(channels[ch], 0, byte_len);
  }
  return true;
}

// Flat-buffer adapter for callers with no physical alias and host tests.
inline bool SanitizeBigEndianReverbBuffers(uint8_t* base, const uint32_t out_ptrs[5],
                                           uint32_t sample_count, uint64_t guest_limit) {
  if (!base || sample_count == 0u) return false;
  const uint64_t byte_len = uint64_t(sample_count) * 4u;
  uint8_t* channels[5]{};
  for (int ch = 0; ch < 5; ++ch) {
    const uint32_t ptr = out_ptrs[ch];
    if (ptr != 0u && uint64_t(ptr) + byte_len <= guest_limit) {
      channels[ch] = base + ptr;
    }
  }
  return SanitizeBigEndianReverbChannels(channels, sample_count,
                                         [](uint8_t*, size_t) {});
}

}  // namespace doa4::audio_guard
