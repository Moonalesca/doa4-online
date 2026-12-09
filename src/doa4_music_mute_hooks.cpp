// Sound-engine hooks for music-only mute (doa4_mute_music). See doa4_music_mute.h.
//
// DOA4's sound engine calls three volume-application functions from snd_EngineDoWork (0x8276D0C8):
//   - sub_82771650 (snd_ApplySourceVolumesLocked): BGM / stream sources
//   - sub_827723A0 (snd_UpdateVoices3DAndVolume): voice-bank voices
//   - sub_82776988 (snd_UpdateMixerSlots3DAndVolume): 8 mixer slots
// All three multiply each sound's volume by categoryVolume[category], where categoryVolume is
// *(u32*)0x831A7AD8 and category 1 (+4) is BGM (verified in sub_823069B8, sub_8251D328, sub_82730EF8).
// Wrapping each call in ScopedBgmMute zeroes only category 1 while doa4_mute_music is true, leaving
// SE (category 0), Voice/Movie (category 2), and the player's saved in-game BGM volume (profile + 0x20) untouched.

#include "doa4_music_mute.h"

#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_sdk.h"
#include "generated/default/dead_or_alive_4_funcs.h"

REXCVAR_DECLARE(bool, doa4_mute_music);

extern "C" {
REX_EXTERN(__imp__sub_82771650);
REX_EXTERN(__imp__sub_827723A0);
REX_EXTERN(__imp__sub_82776988);
}

REX_HOOK_RAW(sub_82771650) {
  doa4::music_mute::ScopedBgmMute mute(base, REXCVAR_GET(doa4_mute_music));
  __imp__sub_82771650(ctx, base);
}

REX_HOOK_RAW(sub_827723A0) {
  doa4::music_mute::ScopedBgmMute mute(base, REXCVAR_GET(doa4_mute_music));
  __imp__sub_827723A0(ctx, base);
}

REX_HOOK_RAW(sub_82776988) {
  doa4::music_mute::ScopedBgmMute mute(base, REXCVAR_GET(doa4_mute_music));
  __imp__sub_82776988(ctx, base);
}
