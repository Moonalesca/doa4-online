// Guest hook drawing DOA4's compact native rules card on the lobby ready-up screen.
//
// Hook:
// - sub_8239D4C8 (ui_RoomDrawModeStatusCounts, generated/default/dead_or_alive_4_recomp.161.cpp:1881):
//   Called exclusively from sub_8238C9C0 (page record 0x82C7A034, recomp.2.cpp:2123) while UI scale
//   0x82C68CEC/F0 is set to 1.0f. Runs __imp__sub_8239D4C8 first, then — only when ShouldDrawLobbyRules
//   is true and page fade alpha > 0.01f — reads the 38-byte UiRoomMatchSettings block at 0x833FBF6C,
//   decodes it via rpo_lobby_rules::DecodeRoomRules, and renders a compact native panel (sub_824DAD50),
//   localized labels (sub_82388170 / 0x82F575D8..0x82F57618 + sub_823BB568), and sheet-0x0B icons/pips
//   (sub_823BB340) using a 16-byte-aligned zeroed temporary guest stack frame below ctx.r1.u32.
//
// Every guest call preserves and restores the full PPCContext and host FPSCR CSR.
// Only temporary scratch bytes below caller ctx.r1.u32 are written (announced via DOA4_RB_ANNOUNCE).

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <span>

#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "../rollback/rb_announce.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "rpo_live.h"
#include "rpo_lobby_rules.h"

extern "C" {
REX_EXTERN(__imp__sub_8239D4C8);
}

namespace {

namespace lr = doa4::rpo::lobby_rules;

constexpr uint32_t kHookLr = 0x8239D4C8u;
constexpr uint32_t kScratchBytes = 256u;
constexpr uint32_t kMinSafeSp = kScratchBytes + 0x1000u;
// sub_824DAD50 executes `stwu r1,-160(r1)` and reads ARGB from r1+244..247 == caller sp+84..87.
constexpr uint32_t kPanelArgbOffset = 84u;
constexpr uint32_t kDrawStructOffset = 128u;
constexpr uint32_t kDrawStructBytes = 36u;

uint32_t LoadU32(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

float LoadFloat(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<float>(base + addr);
}

void ZeroGuest(uint8_t* base, uint32_t addr, size_t size) {
  DOA4_RB_ANNOUNCE(base + addr, size);
  std::memset(base + addr, 0, size);
}

void StoreU8(uint8_t* base, uint32_t addr, uint8_t value) {
  DOA4_RB_ANNOUNCE(base + addr, 1);
  base[addr] = value;
}

void StoreU16(uint8_t* base, uint32_t addr, uint16_t value) {
  DOA4_RB_ANNOUNCE(base + addr, 2);
  rex::memory::store_and_swap<uint16_t>(base + addr, value);
}

void StoreU32(uint8_t* base, uint32_t addr, uint32_t value) {
  DOA4_RB_ANNOUNCE(base + addr, 4);
  rex::memory::store_and_swap<uint32_t>(base + addr, value);
}

void StoreFloat(uint8_t* base, uint32_t addr, float value) {
  DOA4_RB_ANNOUNCE(base + addr, 4);
  rex::memory::store_and_swap<float>(base + addr, value);
}

bool SettingsPanelOpen(const uint8_t* base) {
  if (base[lr::kSettingsPanelOpenAddr] != 0u) return true;
  const float fade_in = LoadFloat(base, lr::kSettingsViewFadeAddr + 0u);
  const float fade_out = LoadFloat(base, lr::kSettingsViewFadeAddr + 12u);
  const float view_alpha = (1.0f - fade_out) * fade_in;
  return std::isfinite(view_alpha) && view_alpha > 0.0f;
}

void SetVirtualCanvas(PPCContext& ctx, uint8_t* base, uint32_t sp, uint32_t w, uint32_t h) {
  ctx.r1.u32 = sp;
  ctx.r3.u64 = w;
  ctx.r4.u64 = h;
  ctx.lr = kHookLr;
  sub_823BF868(ctx, base);
}

uint32_t LookupLocalizedString(PPCContext& ctx, uint8_t* base, uint32_t sp, uint32_t string_id, uint32_t lang) {
  ctx.r1.u32 = sp;
  ctx.r3.u64 = string_id;
  ctx.r4.u64 = lang;
  ctx.lr = kHookLr;
  sub_82388170(ctx, base);
  return ctx.r3.u32;
}

void DrawPanel(PPCContext& ctx, uint8_t* base, uint32_t sp, const lr::RulesCardLayout& lay, float fade) {
  StoreU32(base, sp + kPanelArgbOffset, 0xFFFFFFFFu);
  ctx.r1.u32 = sp;
  ctx.f1.f64 = static_cast<double>(lay.panel_cx);
  ctx.f2.f64 = static_cast<double>(lay.panel_cy);
  ctx.f3.f64 = static_cast<double>(lay.panel_w);
  ctx.f4.f64 = static_cast<double>(lay.panel_h);
  ctx.f5.f64 = 1.0;
  ctx.f6.f64 = 1.0;
  ctx.f7.f64 = static_cast<double>(fade);
  ctx.f8.f64 = 1.0;
  ctx.r9.u64 = 80u;
  ctx.r10.u64 = 1u;
  ctx.lr = kHookLr;
  sub_824DAD50(ctx, base);
}

void DrawSprite(PPCContext& ctx, uint8_t* base, uint32_t sp, const lr::SpritePlacement& s, uint32_t color) {
  const uint32_t draw = sp + kDrawStructOffset;
  ZeroGuest(base, draw, kDrawStructBytes);
  StoreU16(base, draw + 0u, 36u);
  StoreU16(base, draw + 2u, 257u);
  StoreU32(base, draw + 4u, s.sprite_id);
  StoreFloat(base, draw + 12u, s.cx);
  StoreFloat(base, draw + 16u, s.cy);
  StoreU8(base, draw + 20u, 0u);     // layer 0 (in front of sub_824DAD50 layer 1)
  StoreU8(base, draw + 21u, 0x50u);  // horiz center | vert center (sub_823B9180)
  StoreU8(base, draw + 22u, 0u);
  StoreU8(base, draw + 23u, 0x0Cu);  // flags matching sub_824D2810
  StoreFloat(base, draw + 24u, s.scale);
  StoreFloat(base, draw + 28u, s.scale);
  StoreU32(base, draw + 32u, color);

  ctx.r1.u32 = sp;
  ctx.r3.u64 = draw;
  ctx.lr = kHookLr;
  sub_823BB340(ctx, base);
}

void DrawText(PPCContext& ctx, uint8_t* base, uint32_t sp, uint32_t str_ptr, const lr::TextPlacement& t,
              uint32_t color) {
  if (str_ptr == 0u) return;
  const uint32_t draw = sp + kDrawStructOffset;
  ZeroGuest(base, draw, kDrawStructBytes);
  StoreU16(base, draw + 0u, 36u);
  StoreU16(base, draw + 2u, 264u);
  StoreU32(base, draw + 4u, str_ptr);
  StoreFloat(base, draw + 8u, t.x);
  StoreFloat(base, draw + 12u, t.y);
  StoreU32(base, draw + 16u, color);
  StoreU8(base, draw + 20u, t.align);
  StoreU8(base, draw + 21u, 0u);     // layer 0 (in front of sub_824DAD50 layer 1)
  StoreU8(base, draw + 22u, 0x21u);  // font 0 / standard flags matching sub_824D2810
  StoreU8(base, draw + 23u, 0x18u);  // visible | fit max_width matching sub_824D2810
  StoreFloat(base, draw + 24u, t.max_width);
  StoreFloat(base, draw + 28u, t.scale);
  StoreFloat(base, draw + 32u, t.scale);

  ctx.r1.u32 = sp;
  ctx.r3.u64 = draw;
  ctx.r4.u64 = 0u;
  ctx.lr = kHookLr;
  sub_823BB568(ctx, base);
}

}  // namespace

REX_HOOK_RAW(sub_8239D4C8) {
  const float raw_alpha = static_cast<float>(ctx.f1.f64);
  __imp__sub_8239D4C8(ctx, base);

  const bool online = doa4::rpo::live::Online();
  const bool in_room = online && doa4::rpo::live::InRoom();
  const bool lobby_active = base[lr::kLobbyActiveFlagAddr] != 0u;
  const uint8_t lobby_state = base[lr::kLobbyScreenStateAddr];
  const bool dialog_open =
      LoadU32(base, lr::kDialogFlagAddr) != 0u || base[lr::kSysKeyboardOpenAddr] != 0u || lobby_state >= 2u;
  const bool room_menu_open = base[lr::kRoomMenuStateAddr] != 0u || lobby_state == 1u;
  const bool settings_panel_open = SettingsPanelOpen(base);

  if (!lr::ShouldDrawLobbyRules(online, in_room, lobby_active, dialog_open, room_menu_open, settings_panel_open)) {
    return;
  }

  const float fade = std::isfinite(raw_alpha) ? std::clamp(raw_alpha, 0.0f, 1.0f) : 0.0f;
  const uint8_t alpha_byte = static_cast<uint8_t>(std::lround(fade * 255.0f));
  if (fade <= 0.01f || alpha_byte == 0u) return;

  const uint32_t caller_sp = ctx.r1.u32;
  if (caller_sp < kMinSafeSp) return;

  const auto settings = std::span<const uint8_t>(base + lr::kSettingsBlockAddr, lr::kSettingsBlockSize);
  const lr::Rules rules = lr::DecodeRoomRules(settings);
  const lr::RulesCardLayout lay = lr::ComputeRulesCardLayout(rules);
  const uint32_t color = (static_cast<uint32_t>(alpha_byte) << 24) | 0x00FFFFFFu;

  const uint32_t orig_w = LoadU32(base, lr::kCanvasVirtWAddr);
  const uint32_t orig_h = LoadU32(base, lr::kCanvasVirtHAddr);
  const bool profile_loaded = LoadU32(base, lr::kSaveSlotPtrAddr) != 0u;
  const uint32_t lang = lr::ClampLanguageIndex(profile_loaded, base[lr::kLangByteAddr]);

  const uint32_t host_csr = ctx.fpscr.GetCSR();
  const PPCContext saved = ctx;
  const uint32_t sp = (caller_sp - kScratchBytes) & ~15u;
  ZeroGuest(base, sp, kScratchBytes);

  SetVirtualCanvas(ctx, base, sp, static_cast<uint32_t>(lr::kVirtualWidth),
                   static_cast<uint32_t>(lr::kVirtualHeight));

  DrawPanel(ctx, base, sp, lay, fade);

  const uint32_t mode_str = LookupLocalizedString(ctx, base, sp, lay.mode_string_id, lang);
  const uint32_t battle_str = LookupLocalizedString(ctx, base, sp, lay.battle_string_id, lang);
  const uint32_t rounds_label_str = LoadU32(base, lr::kLabelRoundsTableAddr + lang * 4u);
  const uint32_t life_label_str = LoadU32(base, lr::kLabelLifeTableAddr + lang * 4u);
  const uint32_t time_label_str = LoadU32(base, lr::kLabelTimeTableAddr + lang * 4u);

  DrawSprite(ctx, base, sp, lay.mode_icon, color);
  DrawText(ctx, base, sp, mode_str, lay.mode_text, color);
  DrawSprite(ctx, base, sp, lay.battle_icon, color);
  DrawText(ctx, base, sp, battle_str, lay.battle_text, color);

  DrawText(ctx, base, sp, rounds_label_str, lay.rounds_label, color);
  for (size_t i = 0; i < lay.round_pip_count; ++i) {
    DrawSprite(ctx, base, sp, lay.round_pips[i], color);
  }

  DrawText(ctx, base, sp, life_label_str, lay.life_label, color);
  for (const lr::SpritePlacement& pip : lay.life_pips) {
    DrawSprite(ctx, base, sp, pip, color);
  }

  DrawText(ctx, base, sp, time_label_str, lay.time_label, color);
  DrawSprite(ctx, base, sp, lay.timer_icon, color);

  if (orig_w != 0u && orig_h != 0u) {
    SetVirtualCanvas(ctx, base, sp, orig_w, orig_h);
  }

  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
}
