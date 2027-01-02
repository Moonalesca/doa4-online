// Custom Xbox 360 profile motto guest hook (doa4_motto.h).
//
// Hooks sub_82471F90 (local profile motto getter) so that:
//   - Offline gameplay (sub_82472948 -> Gambler's Paradise stage 0x11, The D.W.A. Coliseum stage 0x14) displays the
//     player's custom motto for any active pad slot 0..3, or restores retail's default Xbox 360 launch banner when empty.
//   - DOA ONLINE lobbies (sub_824BB528 room_BuildHostInfoBlock, sub_824A3048 lobby house) copy the lobby host's motto
//     into g_net_MemberTable.hostInfo (0x833F9B04) and broadcast it to all joiners and spectators via Type 0x01 / Type 0x1A.
//     Zero-filling all 44 bytes also fixes retail sub_824BB528's uninitialized stack buffer when no motto is set.
//   - Legacy P2P sessions (doa4::np::Active()) deterministically write an empty motto so both peers stay in sync.
#include "doa4_motto.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <string>

#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#include <rex/savestate.h>

#include "net/np_session.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_82471F90);
}

REX_HOOK_RAW(sub_82471F90) {
  if (ctx.r3.u32 != doa4::motto::kProfileTableAddr || ctx.r4.u32 >= doa4::motto::kProfileSlots || ctx.r5.u32 == 0u) {
    __imp__sub_82471F90(ctx, base);
    return;
  }
  const std::string active = doa4::np::Active() ? std::string{} : doa4::motto::GetLocalMotto();
  std::array<uint8_t, doa4::motto::kMottoUtf16BufBytes> encoded{};
  doa4::motto::EncodeMottoUtf16Be(active, encoded);
  uint8_t* const dst = rex::memory::GuestPtr<uint8_t*>(base, ctx.r5.u32);
  DOA4_RB_ANNOUNCE(dst, encoded.size());
  std::memcpy(dst, encoded.data(), encoded.size());
  ctx.r3.u64 = 1u;
}
