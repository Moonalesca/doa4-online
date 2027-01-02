// Guest hooks capturing DOA4's live online fight HUD gamertag positions and publishing Wired/Wi-Fi icon slots.
//
// Verified call chain in generated/default/:
// - sub_823C6078 (recomp.162.cpp:2882, called during kSceneFight): fight HUD pass; calls sub_823CC5B8 at line 3666.
// - sub_823CC5B8 (recomp.20.cpp:2499): online fight HUD gamertag drawer.
//   - Gates on *(u32*)0x8310B784 != 0 (online match; returns immediately offline and in replays).
//   - Calls sub_823BF868(720, 480) and draws both sides identically for fighters and spectators:
//     - Side 0 (left):  sub_823A85F8(slot 0 or sub_823E61A0(base[0x83033B40 + 33]), ...)
//     - Side 1 (right): sub_823A85F8(slot 1 or sub_823E61A0(base[0x83033B40 + 189]), ...)
// - sub_823A85F8 (recomp.87.cpp:2253): resolves fighter slot via sub_8253EB40 -> room queue (0x833FBF68 + 62 + q*12)
//   and calls sub_823A8278(xuid, x, y, max_w, 96, flags).
// - sub_823A8278 (recomp.81.cpp:2328): sets 1280x720 canvas, scales coords by destination canvas (0x8357D0D0,
//   0x8357D0D4), looks up gamertag in 0x833F81D0, masks draw+20 = r6 & 0x3F (0x60 -> 0x20 = bottom-aligned in
//   sub_823C1A48), hardcodes draw+16 to 0xFFFFFF00/0xFFFFFFFF, and calls sub_823BB568 twice (prefix/gamertag run 1
//   at f28 with width f29-f31; suffix run 2 at f28+f30-f31 with width f31, so run2.x + run2.w == f28 + f30 == exact
//   right edge). Actual HUD fade alpha is read inside sub_823BB568 from *(float*)(0x8309A2A8 + 20) and multiplied
//   onto draw+16's alpha by sub_8238B418.
//
// Read-only: never writes guest memory or touches rollback simulation state.

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>

#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#if defined(DOA4_ROLLBACK)
#include <rex/savestate.h>
#endif

#include "../doa4_unlocked_fps.h"
#include "rpo_conn_type.h"
#include "rpo_fight_conn_hud.h"
#include "rpo_live.h"

static_assert(doa4::rpo::fight_conn_hud::kConnUnknown == static_cast<uint8_t>(doa4::rpo::ConnType::kUnknown));
static_assert(doa4::rpo::fight_conn_hud::kConnWired == static_cast<uint8_t>(doa4::rpo::ConnType::kWired));
static_assert(doa4::rpo::fight_conn_hud::kConnWifi == static_cast<uint8_t>(doa4::rpo::ConnType::kWifi));

extern "C" {
REX_EXTERN(__imp__sub_823C6078);
REX_EXTERN(__imp__sub_823CC5B8);
REX_EXTERN(__imp__sub_823A8278);
REX_EXTERN(__imp__sub_823BB568);
}

namespace {

constexpr uint32_t kCanvasDestWAddr = 0x8357D0D0u;  // (lis -31912, addi -12080) + 0
constexpr uint32_t kCanvasDestHAddr = 0x8357D0D4u;  // (lis -31912, addi -12080) + 4
constexpr uint32_t kIsTagAddr = 0x8303683Au;        // lis -31997, +26682
constexpr uint32_t kHudFadeAddr = 0x8309A2A8u + 20u;  // kPosition + 20: multiplied onto draw+16 alpha in sub_823BB568
constexpr uint32_t kPauseMenuStateAddr = 0x83033A7Bu;  // matches doa4::frame_data::kPauseMenuStateAddr (online pause menu)
constexpr float kFightGamertagHeightVirt = 27.0f;  // bottom-aligned text box height so icon cy aligns with glyph center (y=66.5)
constexpr float kFightIconGapLeftVirt = 14.0f;     // extra breathing room past left player's tight grade suffix ("C-")
constexpr float kFightIconGapRightVirt = 8.0f;     // clean symmetric gap before right player's gamertag

thread_local bool t_hud_pass_called_nameplates = false;
thread_local bool t_in_fight_nameplates = false;
thread_local bool t_capture_gamertag = false;
thread_local uint32_t t_call_index = 0;
thread_local uint32_t t_text_calls = 0;
thread_local float t_call1_x = 0.0f;
thread_local float t_call1_y = 0.0f;
thread_local float t_call1_w = 0.0f;
thread_local uint32_t t_call1_color = 0;
thread_local uint8_t t_call1_align = 0;
thread_local float t_call1_fade = 0.0f;
thread_local float t_call2_x = 0.0f;
thread_local float t_call2_w = 0.0f;
thread_local std::array<doa4::rpo::fight_conn_hud::NameplateAnchor, 4> t_plates{};
thread_local size_t t_plate_count = 0;

uint64_t NowMs() {
  return static_cast<uint64_t>(
      std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch())
          .count());
}

uint32_t LoadU32(uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

float LoadFloat(uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<float>(base + addr);
}

}  // namespace

// Fight HUD pass (lifebars + online gamertags, recomp.162.cpp:2882): exits early without calling
// sub_823CC5B8 whenever DOA4 hides lifebars/gamertags (intros, KO/victory scenes, HUD off, etc.).
REX_HOOK_RAW(sub_823C6078) {
  namespace hud = doa4::rpo::fight_conn_hud;
#if defined(DOA4_ROLLBACK)
  if (rex::savestate::IsGpuDiscardActive()) {
    hud::Touch(NowMs());
    __imp__sub_823C6078(ctx, base);
    return;
  }
#endif
  t_hud_pass_called_nameplates = false;
  __imp__sub_823C6078(ctx, base);
  if (!t_hud_pass_called_nameplates) {
    hud::Clear();
  }
}

REX_HOOK_RAW(sub_823CC5B8) {
  namespace hud = doa4::rpo::fight_conn_hud;
  namespace uf = doa4::unlocked_fps;

  const uint64_t now = NowMs();
#if defined(DOA4_ROLLBACK)
  // Never overwrite the live presented HUD snapshot from discarded rollback re-simulation frames, and keep the
  // existing snapshot fresh across multi-frame resim bursts.
  if (rex::savestate::IsGpuDiscardActive()) {
    hud::Touch(now);
    __imp__sub_823CC5B8(ctx, base);
    return;
  }
#endif
  t_hud_pass_called_nameplates = true;
  const bool online = doa4::rpo::live::Online() && LoadU32(base, uf::kRetailOnlineFlagAddr) != 0u;
  const bool in_fight = base[uf::kSceneStateAddr] == uf::kSceneFight;
  // Gate only on the online pause menu byte (0x83033A7B), NOT uf::kPauseFlagAddr (0x82FCCC3F):
  // online matches never pause gameplay via 0x82FCCC3F (recomp.86.cpp:4034-4041), whereas DOA4 sets 0x82FCCC3F=1
  // on every netcode stall (recomp.18.cpp:3830-3911), tick < 10, and time-scale=0 freeze frame while the HUD
  // gamertags remain drawn on screen.
  const bool paused_menu = base[kPauseMenuStateAddr] != 0u;
  const bool replay = base[uf::kReplayFlagAddr] != 0u;
  if (!online || !in_fight || paused_menu || replay) {
    hud::Clear();
    __imp__sub_823CC5B8(ctx, base);
    return;
  }

  t_in_fight_nameplates = true;
  t_call_index = 0;
  t_plate_count = 0;
  t_plates = {};
  __imp__sub_823CC5B8(ctx, base);
  t_in_fight_nameplates = false;

  hud::FrameInput in;
  in.online = true;
  in.in_fight = true;
  in.paused = false;
  in.is_tag = base[kIsTagAddr] != 0u;
  in.plates = t_plates;
  in.plate_count = t_plate_count;
  const hud::Snapshot snap = hud::ComputeFightConnSlots(in);
  hud::Publish(snap, now);
  if (snap.HasVisible()) {
    hud::NoteLiveNameplatesDrawn();
  }
}

REX_HOOK_RAW(sub_823A8278) {
  if (!t_in_fight_nameplates) {
    __imp__sub_823A8278(ctx, base);
    return;
  }

  namespace hud = doa4::rpo::fight_conn_hud;
  const uint64_t xuid = ctx.r3.u64;
  const uint32_t call_idx = t_call_index++;
  const hud::Side side = (call_idx == 0u) ? hud::Side::kLeft : hud::Side::kRight;
  const uint32_t dest_w = LoadU32(base, kCanvasDestWAddr);
  const uint32_t dest_h = LoadU32(base, kCanvasDestHAddr);

  t_capture_gamertag = true;
  t_text_calls = 0;
  t_call1_x = 0.0f;
  t_call1_y = 0.0f;
  t_call1_w = 0.0f;
  t_call1_color = 0;
  t_call1_align = 0;
  t_call1_fade = 0.0f;
  t_call2_x = 0.0f;
  t_call2_w = 0.0f;
  __imp__sub_823A8278(ctx, base);
  t_capture_gamertag = false;

  if (t_text_calls == 0u || xuid == 0u || t_plate_count >= t_plates.size()) return;
  const uint8_t color_alpha = static_cast<uint8_t>((t_call1_color >> 24) & 0xFFu);
  if (color_alpha == 0u || !std::isfinite(t_call1_fade)) return;
  const float eff_alpha = (static_cast<float>(color_alpha) / 255.0f) * std::clamp(t_call1_fade, 0.0f, 1.0f);
  if (eff_alpha <= 0.01f) return;

  const uint8_t conn_type = static_cast<uint8_t>(doa4::rpo::live::ConnTypeOfXuid(xuid));
  if (conn_type != hud::kConnWired && conn_type != hud::kConnWifi) return;

  const float sx = dest_w > 0u ? (hud::kVirtualWidth / static_cast<float>(dest_w)) : 1.0f;
  const float sy = dest_h > 0u ? (hud::kVirtualHeight / static_cast<float>(dest_h)) : 1.0f;
  const float left_canvas = t_call1_x;
  const float right_canvas = (t_text_calls >= 2u) ? (t_call2_x + t_call2_w) : (t_call1_x + t_call1_w);
  const float anchor_y_canvas = t_call1_y;
  if (!std::isfinite(left_canvas) || !std::isfinite(right_canvas) || !std::isfinite(anchor_y_canvas)) return;

  hud::NameplateAnchor anchor;
  anchor.xuid = xuid;
  anchor.conn_type = conn_type;
  anchor.side = side;
  anchor.is_partner = false;
  anchor.left_x = left_canvas * sx;
  anchor.right_x = right_canvas * sx;
  anchor.anchor_y = anchor_y_canvas * sy;
  anchor.text_h = kFightGamertagHeightVirt;
  anchor.icon_size = hud::kDefaultVirtSize;
  anchor.gap = (side == hud::Side::kLeft) ? kFightIconGapLeftVirt : kFightIconGapRightVirt;
  anchor.visible = true;
  anchor.vert_align = hud::VertAlignFromFlags(t_call1_align);
  t_plates[t_plate_count++] = anchor;
}

REX_HOOK_RAW(sub_823BB568) {
  if (t_capture_gamertag) {
    const uint32_t draw = ctx.r3.u32;
    if (draw != 0u) {
      const float x = LoadFloat(base, draw + 8u);
      const float y = LoadFloat(base, draw + 12u);
      const uint32_t color = LoadU32(base, draw + 16u);
      const uint8_t align = base[draw + 20u];
      const float w = LoadFloat(base, draw + 24u);
      if (t_text_calls == 0u) {
        t_call1_x = x;
        t_call1_y = y;
        t_call1_w = w;
        t_call1_color = color;
        t_call1_align = align;
        t_call1_fade = LoadFloat(base, kHudFadeAddr);
      } else if (t_text_calls == 1u) {
        t_call2_x = x;
        t_call2_w = w;
      }
      ++t_text_calls;
    }
  }
  __imp__sub_823BB568(ctx, base);
}
