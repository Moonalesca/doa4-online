// Sound-engine hooks for music-only mute (doa4_mute_music) and burning-stage fire noise attenuation.
// See doa4_music_mute.h and doa4_fire_audio.h.
//
// DOA4's sound engine calls three volume-application functions from snd_EngineDoWork (0x8276D0C8):
//   - sub_82771650 (snd_ApplySourceVolumesLocked): BGM / stream sources
//   - sub_827723A0 (snd_UpdateVoices3DAndVolume): voice-bank voices
//   - sub_82776988 (snd_UpdateMixerSlots3DAndVolume): 8 mixer slots
// All three multiply each sound's volume by categoryVolume[category], where categoryVolume is
// *(u32*)0x831A7AD8 and category 1 (+4) is BGM (verified in sub_823069B8, sub_8251D328, sub_82730EF8).
// Wrapping each call in ScopedBgmMute zeroes only category 1 while doa4_mute_music is true, leaving
// SE (category 0), Voice/Movie (category 2), and the player's saved in-game BGM volume (profile + 0x20) untouched.
//
// In sub_827723A0, FireVoiceAttenuator also temporarily scales node->volume (+0x24) under
// voiceBank->cs (+0x10) for burning-stage event cues only (0.87x / -1.21 dB for DOATEC Great Hall
// Burning fire; 0.50x / -6.02 dB for Tritower Heliport Burning/Inferno fire, timed explosions, and
// evacuating helicopters) outside Story Mode and Story/RTM cutscenes, restoring the exact original
// bits immediately after the call.

#include "doa4_fire_audio.h"
#include "doa4_jukebox_runtime.h"
#include "doa4_music_mute.h"
#include "doa4_doa2u_stages.h"
#include "doa4_streamer_mode.h"

#include <bit>
#include <cmath>

#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_sdk.h"
#include "generated/default/dead_or_alive_4_funcs.h"

REXCVAR_DECLARE(bool, doa4_mute_music);
REXCVAR_DECLARE(bool, doa4_streamer_mode);

extern "C" {
REX_EXTERN(__imp__RtlEnterCriticalSection);
REX_EXTERN(__imp__RtlLeaveCriticalSection);
REX_EXTERN(__imp__sub_82771650);
REX_EXTERN(__imp__sub_827723A0);
REX_EXTERN(__imp__sub_82776988);
}

namespace {

float ReadGuestBgmVolume(const uint8_t* base) noexcept {
  const std::optional<uint32_t> addr = doa4::music_mute::BgmVolumeAddr(base);
  if (!addr) return 0.8f;
  const uint8_t* p = base + *addr;
  const uint32_t bits = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) |
                        (uint32_t(p[2]) << 8) | uint32_t(p[3]);
  const float vol = std::bit_cast<float>(bits);
  return (std::isfinite(vol) && vol >= 0.0f) ? vol : 0.0f;
}

bool ShouldMuteGuestBgm() noexcept {
  const bool user_mute = REXCVAR_GET(doa4_mute_music);
  doa4::jukebox::SetMusicMuted(user_mute);
  return user_mute || doa4::jukebox::IsHostTrackActive();
}

}  // namespace

REX_HOOK_RAW(sub_82771650) {
  if (const auto volume = doa4::music_mute::EffectsVolume(base)) doa4::doa2u_stages::SetHostSeVolume(*volume);
  doa4::jukebox::SetGuestBgmVolume(ReadGuestBgmVolume(base));
  auto map = [base](uint32_t addr, uint32_t size, bool write) -> uint8_t* {
    if (!base || !doa4::streamer_mode::detail::ValidRange(addr, size, doa4::streamer_mode::kGuestFlatEnd) ||
        !doa4::sdk::IsGuestMapped(addr, size, write)) {
      return nullptr;
    }
    return rex::memory::GuestPtr(base, addr);
  };
  const std::optional<uint32_t> bgm_manager =
      REXCVAR_GET(doa4_streamer_mode)
          ? doa4::streamer_mode::ResolveBgmSourceManagerMapped(ctx.r3.u32, map)
          : std::nullopt;
  auto enter_bgm_cs = [&](uint32_t manager) {
    const uint64_t saved_r3 = ctx.r3.u64;
    const uint64_t saved_lr = ctx.lr;
    ctx.r3.u64 = manager + doa4::streamer_mode::kBgmManagerCsOff;
    __imp__RtlEnterCriticalSection(ctx, base);
    ctx.r3.u64 = saved_r3;
    ctx.lr = saved_lr;
  };
  auto leave_bgm_cs = [&](uint32_t manager) {
    const uint64_t saved_r3 = ctx.r3.u64;
    const uint64_t saved_lr = ctx.lr;
    ctx.r3.u64 = manager + doa4::streamer_mode::kBgmManagerCsOff;
    __imp__RtlLeaveCriticalSection(ctx, base);
    ctx.r3.u64 = saved_r3;
    ctx.lr = saved_lr;
  };
  doa4::streamer_mode::BgmSourceSilencer streamer_silencer;
  if (bgm_manager) {
    // Hold bgmSources->cs unconditionally while Streamer mode is on so snd_StepPendingBgmSource
    // cannot activate a blocked Aerosmith cue between ApplyMapped and sub_82771650's source loop.
    // sub_82771650 copies bgmSources->criticalSection by value onto its stack before calling
    // RtlEnter/LeaveCriticalSection; keeping recursion_count >= 2 guarantees its stack-copied
    // RtlLeaveCriticalSection always takes the (--recursion_count != 0) early return and never
    // calls KeSetEvent on a stack address if another thread contends.
    enter_bgm_cs(*bgm_manager);
    enter_bgm_cs(*bgm_manager);
    streamer_silencer.ApplyMapped(*bgm_manager, map);
  }
  {
    doa4::music_mute::ScopedBgmMute mute(base, ShouldMuteGuestBgm());
    __imp__sub_82771650(ctx, base);
  }
  if (bgm_manager) {
    streamer_silencer.RestoreMapped(map);
    leave_bgm_cs(*bgm_manager);
    leave_bgm_cs(*bgm_manager);
  }
}

REX_HOOK_RAW(sub_827723A0) {
  // The voice arena lives in physical guest memory, whose host alias can
  // have a nonzero offset (notably on Apple Silicon).
  auto map = [base](uint32_t addr, uint32_t size, bool write) -> uint8_t* {
    if (!base || !doa4::fire_audio::detail::ValidRange(addr, size, doa4::fire_audio::kGuestFlatEnd) ||
        !doa4::sdk::IsGuestMapped(addr, size, write)) return nullptr;
    return rex::memory::GuestPtr(base, addr);
  };
  const std::optional<uint32_t> voice_bank =
      doa4::fire_audio::ShouldAttenuateGuest(base)
          ? doa4::fire_audio::ResolveVoiceBankMapped(ctx.r3.u32, map)
          : std::nullopt;
  doa4::fire_audio::FireVoiceAttenuator fire_atten;
  if (voice_bank) {
    const uint64_t saved_r3 = ctx.r3.u64;
    const double saved_f1 = ctx.f1.f64;
    const uint64_t saved_lr = ctx.lr;
    ctx.r3.u64 = *voice_bank + doa4::fire_audio::kVoiceBankCsOff;
    __imp__RtlEnterCriticalSection(ctx, base);
    ctx.r3.u64 = saved_r3;
    ctx.f1.f64 = saved_f1;
    ctx.lr = saved_lr;
    fire_atten.ApplyMapped(*voice_bank, map);
  }
  {
    doa4::music_mute::ScopedBgmMute mute(base, ShouldMuteGuestBgm());
    __imp__sub_827723A0(ctx, base);
  }
  if (voice_bank) {
    fire_atten.RestoreMapped(map);
    const uint64_t saved_r3 = ctx.r3.u64;
    const uint64_t saved_lr = ctx.lr;
    ctx.r3.u64 = *voice_bank + doa4::fire_audio::kVoiceBankCsOff;
    __imp__RtlLeaveCriticalSection(ctx, base);
    ctx.r3.u64 = saved_r3;
    ctx.lr = saved_lr;
  }
}

REX_HOOK_RAW(sub_82776988) {
  doa4::music_mute::ScopedBgmMute mute(base, ShouldMuteGuestBgm());
  __imp__sub_82776988(ctx, base);
}
