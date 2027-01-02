// CRI Sofdec movie audio hooks for DOA4 Streamer Mode (see doa4_streamer_mode.h).
//
// Pre-rendered .sfd movies play through CRI Middleware (mwply), bypassing bgm_stream.xwb:
//   - helena.sfd      (Helena's ending + credits with Aerosmith - "Amazing")
//   - doa4_usa_cm.sfd (DOA4 US commercial with Aerosmith - "Eat the Rich")
//
// Verified from compiled PPC:
//   - sub_829D2538 (mwply_StartFnameLocked(MwplyHandle* ply, char* fileName)): starts playback
//     on an already-initialized MwplyHandle.
//   - sub_829D4130 (mwply_ExecSfdServer(MwplyHandle* ply)): steps the SFD server on each movie
//     frame (sub_8242B778), binding stereo ADX / 5.1 AIX sub-drivers before CRI's audio tick
//     (sub_829BC540) and video_ApplyMovieVolumeDb (sub_8242B948) run.
//   - sub_829D08F0 (mwply_SetVolume(MwplyHandle* ply, int volumeDbTenths)): sets volume on both
//     SFD audio and the ADX/AIX surround sub-drivers; called every frame by
//     video_ApplyMovieVolumeDb (sub_8242B948).
//   - sub_8242B6A8 (video_StopPlayback): stops and frees the active movie player.
//
// While doa4_streamer_mode is true and a blocked movie is active, volume is clamped to -960
// (-96.0 dB silence) both around start (preventing any opening audio blip) and on every frame,
// leaving the video playing normally and supporting instant live toggle mid-movie.

#include "doa4_streamer_mode.h"

#include <cstdint>
#include <string>

#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_sdk.h"
#include "generated/default/dead_or_alive_4_funcs.h"

REXCVAR_DECLARE(bool, doa4_streamer_mode);

extern "C" {
REX_EXTERN(__imp__sub_829D2538);
REX_EXTERN(__imp__sub_829D4130);
REX_EXTERN(__imp__sub_829D08F0);
REX_EXTERN(__imp__sub_8242B6A8);
}

namespace {

std::string ReadGuestPathSafe(uint8_t* base, uint32_t addr) noexcept {
  if (!base || addr < doa4::streamer_mode::kGuestAddrMin ||
      addr >= doa4::streamer_mode::kGuestFlatEnd) {
    return {};
  }
  constexpr size_t kMaxPath = 260u;
  std::string out;
  out.reserve(64u);
  for (size_t i = 0u; i < kMaxPath; ++i) {
    const uint64_t cur64 = uint64_t(addr) + i;
    if (cur64 >= doa4::streamer_mode::kGuestFlatEnd) break;
    const uint32_t cur = static_cast<uint32_t>(cur64);
    if (!doa4::sdk::IsGuestMapped(cur, 1u, false)) break;
    const uint8_t ch = *rex::memory::GuestPtr(base, cur);
    if (ch == 0u) break;
    out.push_back(static_cast<char>(ch));
  }
  return out;
}

void ForceMuteMovieNow(PPCContext& ctx, uint8_t* base, uint32_t ply) {
  if (!base || ply == 0u || ctx.r1.u32 < 0x1100u) return;
  const uint32_t host_csr = ctx.fpscr.GetCSR();
  const PPCContext saved = ctx;
  ctx.r1.u32 = (ctx.r1.u32 - 128u) & ~15u;
  ctx.r3.u64 = ply;
  ctx.r4.s64 = doa4::streamer_mode::kMovieMuteVolumeDbTenths;
  ctx.lr = 0x8242B9E8u;
  __imp__sub_829D08F0(ctx, base);
  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
}

}  // namespace

REX_HOOK_RAW(sub_829D2538) {
  const uint32_t ply = ctx.r3.u32;
  const std::string path = ReadGuestPathSafe(base, ctx.r4.u32);
  const bool blocked = doa4::streamer_mode::OnMovieStart(path);
  if (blocked && REXCVAR_GET(doa4_streamer_mode)) {
    ForceMuteMovieNow(ctx, base, ply);
  }
  __imp__sub_829D2538(ctx, base);
  if (blocked && REXCVAR_GET(doa4_streamer_mode)) {
    ForceMuteMovieNow(ctx, base, ply);
  }
}

REX_HOOK_RAW(sub_829D4130) {
  const uint32_t ply = ctx.r3.u32;
  __imp__sub_829D4130(ctx, base);
  // Clamp freshly bound stereo ADX / 5.1 AIX sub-drivers before sub_829BC540 ticks CRI audio.
  if (doa4::streamer_mode::IsActiveMovieBlocked() && REXCVAR_GET(doa4_streamer_mode)) {
    ForceMuteMovieNow(ctx, base, ply);
  }
}

REX_HOOK_RAW(sub_829D08F0) {
  ctx.r4.s64 = doa4::streamer_mode::EffectiveMovieVolume(
      ctx.r4.s32, REXCVAR_GET(doa4_streamer_mode), doa4::streamer_mode::IsActiveMovieBlocked());
  __imp__sub_829D08F0(ctx, base);
}

REX_HOOK_RAW(sub_8242B6A8) {
  doa4::streamer_mode::OnMovieStop();
  __imp__sub_8242B6A8(ctx, base);
}
