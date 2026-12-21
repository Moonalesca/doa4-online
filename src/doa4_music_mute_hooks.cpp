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
#include "doa4_music_mute.h"

#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_sdk.h"
#include "generated/default/dead_or_alive_4_funcs.h"

REXCVAR_DECLARE(bool, doa4_mute_music);

extern "C" {
REX_EXTERN(__imp__RtlEnterCriticalSection);
REX_EXTERN(__imp__RtlLeaveCriticalSection);
REX_EXTERN(__imp__sub_82771650);
REX_EXTERN(__imp__sub_827723A0);
REX_EXTERN(__imp__sub_82776988);
}

REX_HOOK_RAW(sub_82771650) {
  doa4::music_mute::ScopedBgmMute mute(base, REXCVAR_GET(doa4_mute_music));
  __imp__sub_82771650(ctx, base);
}

REX_HOOK_RAW(sub_827723A0) {
  const std::optional<uint32_t> voice_bank =
      doa4::fire_audio::ShouldAttenuateGuest(base)
          ? doa4::fire_audio::ResolveVoiceBank(base, ctx.r3.u32)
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
    fire_atten.Apply(base, *voice_bank);
  }
  {
    doa4::music_mute::ScopedBgmMute mute(base, REXCVAR_GET(doa4_mute_music));
    __imp__sub_827723A0(ctx, base);
  }
  if (voice_bank) {
    fire_atten.Restore(base);
    const uint64_t saved_r3 = ctx.r3.u64;
    const uint64_t saved_lr = ctx.lr;
    ctx.r3.u64 = *voice_bank + doa4::fire_audio::kVoiceBankCsOff;
    __imp__RtlLeaveCriticalSection(ctx, base);
    ctx.r3.u64 = saved_r3;
    ctx.lr = saved_lr;
  }
}

REX_HOOK_RAW(sub_82776988) {
  doa4::music_mute::ScopedBgmMute mute(base, REXCVAR_GET(doa4_mute_music));
  __imp__sub_82776988(ctx, base);
}
