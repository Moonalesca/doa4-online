// Host-only DOA4 BGM, stop/fade, movie, and retail Settings menu hooks for the Jukebox.
//
// Online lockstep invariant (BGM hooks): every audio hook ALWAYS invokes the original
// __imp__sub_* with untouched ctx and base and performs ZERO guest memory / XACT / RNG writes.
//
// Verified against Ghidra decomp (re/decomp/r34_c_after/) and recompiled PPC bodies:
//   Audio hooks:
//   - sub_82542038 (snd_PlayBgmCue): prepareOnly=0; returns 0 when accepted, -1 when rejected or
//     when the requested cue is already the active BGM source.
//   - sub_825425B0 (snd_PlayBgmCueDefault): ALWAYS sets prepareOnly=1 (preloads next round cue);
//     intentionally NOT wired to OnGuestPlayBgm so a single fight start never advances twice.
//   - sub_82542300 (snd_PlayBgmPreviewFromBankRecord): retail Options -> Sound -> BGM Test.
//   - sub_827719C0 (snd_StopAllSourcesLocked): immediate stop of all BGM sources.
//   - sub_82771050 (snd_StopFirstThreeSourcesAndFadeLocked): r4=1 instant, r4>1 fade frames.
//   - sub_82778618 (snd_RequestSourceFadeByKind): operates on bgmSources (kinds 2,3,4) only;
//     f1=targetVolume, r4=fadeFrames.
//   - sub_8242A168 (video_StartMovieWithBackgroundMusicOverride): already hooked in
//     src/net/np_det_middleware.cpp (calls doa4::jukebox::OnGuestMovieStart when movie plays).
//   - sub_8242A2C8 (video_StartMoviePlayback): stop host BGM/preview for cutscenes/movies.
//
//   Retail Settings menu hooks (adding row 6 = "JUKEBOX", shifting Exit to row 7):
//   - sub_8251EBC0 (ui_SubMenuStackStep): at g_ui_OptionsStackDepth (0x831A649C) == 0, wraps
//     g_ui_OptionsCursorStack[0] (0x83101F84) across 8 rows; row 7 is Exit; confirming row 6
//     plays cue 0x3C (via ui_MenuPollConfirmPressed(true)) and calls RequestOpenUi().
//     Depth != 0 delegates directly to __imp__sub_8251EBC0.
//   - sub_823A33A0 (ui_OptionsScreenStepAndDraw): draws 8 frosted-glass row bars (x=100,
//     y=130+i*39, w=360, h=44), publishes row 6 state for SettingsLabelOverlayDialog so "JUKEBOX"
//     matches the retail WARNING / EXIT Settings sprites 1:1, shifts Exit's sprite down +39 px to
//     row 7 (y=402), and preserves all page-table / sound-row / pulse / banner logic verbatim.
//   - sub_823A1DE0 (ui_ShowMenuItemHelpBanner): for variant 0, remaps item 7 -> original item 6
//     (Exit banner, preventing an OOB read on local_e0[7]), and for item 6 displays
//     "Customize background music playlists." with retail A/B button prompts.

#include "doa4_jukebox_runtime.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <vector>

#include <rex/kernel/heap.h>
#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_pc_settings.h"
#include "doa4_pc_settings_hooks.h"
#include "doa4_sdk.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "retail/rpo_max_ping.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_82542038);
REX_EXTERN(__imp__sub_82542300);
REX_EXTERN(__imp__sub_827719C0);
REX_EXTERN(__imp__sub_82771050);
REX_EXTERN(__imp__sub_82778618);
REX_EXTERN(__imp__sub_8242A2C8);
REX_EXTERN(__imp__sub_824A51A8);
REX_EXTERN(__imp__sub_824A52C8);
REX_EXTERN(__imp__sub_824A59B0);
REX_EXTERN(__imp__sub_824AE3A0);
REX_EXTERN(__imp__sub_824AE570);
REX_EXTERN(__imp__sub_824AEC78);
REX_EXTERN(__imp__sub_8253D960);
REX_EXTERN(__imp__sub_82536558);
REX_EXTERN(__imp__sub_825367A8);

REX_EXTERN(__imp__sub_8251EBC0);
REX_EXTERN(__imp__sub_8251C2D0);
REX_EXTERN(__imp__sub_8251CA28);
REX_EXTERN(__imp__sub_8251CF68);
REX_EXTERN(__imp__sub_82536C88);
REX_EXTERN(__imp__sub_824F3CF0);

REX_EXTERN(__imp__sub_823A33A0);
REX_EXTERN(__imp__sub_823A1DE0);
REX_EXTERN(__imp__sub_8238B520);
REX_EXTERN(__imp__sub_823C0148);
REX_EXTERN(__imp__sub_823A7860);
REX_EXTERN(__imp__sub_82306B98);
}

namespace {

// ---- BGM hook guest addresses ------------------------------------------------------------------
constexpr uint32_t kGameModeAddr = 0x83035CC0u;        // u8: g_fight_GameMode_2
constexpr uint32_t kActiveStageIdxAddr = 0x82FCC967u;  // u8: g_stage_ActiveStageIndex (0 or 1)
constexpr uint32_t kActiveStageSlotsAddr = 0x83035CC4u;  // u8[2]: g_stage_SlotStageIds
constexpr uint32_t kRtmActiveAddr = 0x83036A30u;       // u8: g_script_Vm.active / replay flag
constexpr uint32_t kPostMatchChoiceAddr = 0x83036816u;  // u8: g_fight_PostMatchChoice (3 = post-online match)
constexpr uint32_t kOnlineMgrPtrAddr = 0x82E6EC10u;     // u32 BE: g_net_OnlineManager
constexpr uint32_t kOnlineMgrPhaseOff = 0x10u;          // u32 BE: phase (10 = in lobby room)
constexpr uint32_t kOnlineMgrInviteXuidOff = 0x1208u;   // u64 BE: acceptedInvite.inviteeXuid
constexpr uint32_t kOnlineRequestedPageAddr = 0x830CA80Cu;  // u32 BE: g_ui_MenuRequestedPage
constexpr uint32_t kRoomLobbyPageAddr = 0x82E74694u;
constexpr uint32_t kTeamLobbyPageAddr = 0x82E746C0u;
constexpr uint32_t kLobbySubPageAddr = 0x82E746F0u;
constexpr uint32_t kPostMatchLobbyPage0Addr = 0x82E74718u;
constexpr uint32_t kPostMatchLobbyPage1Addr = 0x82E74740u;
constexpr uint32_t kMatchStartPageAddr = 0x82E74768u;

// ---- Settings menu guest addresses (verified from recomp.36 / recomp.97 / recomp.16) -----------
constexpr uint32_t kOptionsStackDepthAddr = 0x831A649Cu;         // s16: g_ui_OptionsStackDepth
constexpr uint32_t kOptionsPageIndexAddr = 0x831A64A0u;          // u32: g_ui_OptionsPageIndex
constexpr uint32_t kOptionsPadSlotAddr = 0x831A64A4u;            // s16: g_ui_OptionsPadSlot
constexpr uint32_t kOptionsCursorStackAddr = 0x83101F84u;        // u16[]: g_ui_OptionsCursorStack
constexpr uint32_t kOptionsCursorPulseFrameAddr = 0x831A5974u;   // u32: g_ui_OptionsCursorPulseFrame
constexpr uint32_t kOptionsCursorPulseAddr = 0x8303F064u;        // f32: g_ui_OptionsCursorPulse
constexpr uint32_t kOptionsPageAlphaAddr = 0x8303EAF4u;          // f32: g_ui_OptionsPageAlpha
constexpr uint32_t kOptionsPreviousPageAddr = 0x8303E5ACu;       // u32: g_ui_OptionsPreviousPage
constexpr uint32_t kOptionsPageTransStateAddr = 0x8303EDE4u;     // u32: g_ui_OptionsPageTransitionState
constexpr uint32_t kMenuPageTransitionFlagAddr = 0x831A5970u;    // u32: g_ui_MenuPageTransitionFlag
constexpr uint32_t kMenuStackStateAddr = 0x8310B618u;            // g_ui_MenuStackState (+0x20 leaveReason)
constexpr uint32_t kMenuPadIndexAddr = 0x831037A0u + 204u;       // u32: g_ui_MenuPadIndex
constexpr uint32_t kSaveActiveUserIndexAddr = 0x831A4F30u;       // u32: g_save_ActiveUserIndex
constexpr uint32_t kSaveActiveUserBlockPtrAddr = 0x83035CC8u;    // u32: g_save_ActiveUserBlockPtr
constexpr uint32_t kUiTextLanguageAddr = 0x82FCC7AFu;            // u8: g_ui_TextLanguage
constexpr uint32_t kPromptTextBufferAddr = 0x830696A8u;          // wchar_t[]: g_ui_PromptTextBuffer
constexpr uint32_t kTwoButtonPromptFormatAddr = 0x821E7EC8u;     // g_text_TwoButtonPromptFormat
constexpr uint32_t kPromptALabelTableAddr = 0x82F56118u;         // u32[]: A-button labels
constexpr uint32_t kPromptBLabelTableAddr = 0x82F56138u;         // u32[]: B-button labels
constexpr uint32_t kSoundPageRow3ShownAddr = 0x831A5942u;        // s8: g_ui_SoundPageRow3Shown
constexpr uint32_t kSoundPageRow3StepAddr = 0x831A5943u;         // s8: g_ui_SoundPageRow3Step
constexpr uint32_t kOptionsPageTableAddr = 0x82C7A650u;          // 5x u32 func ptrs per page
constexpr uint32_t kPresentParamsAddr = 0x8357D0D0u;             // g_gfx_PresentParams (w, h)
constexpr uint32_t kDrawStateAlphaScaleAddr = 0x8309A2A8u + 20u; // f32: g_ui_DrawState.alphaScale
constexpr uint32_t kTextScaleXAddr = 0x82C68CECu;                // f32: g_ui_TextScaleX
constexpr uint32_t kTextScaleYAddr = 0x82C68CF0u;                // f32: g_ui_TextScaleY
constexpr uint32_t kTextOffset0Addr = 0x831A5F5Cu;               // f32: g_ui_TextOffset[0]
constexpr uint32_t kVirtualScreenBackupAddr = 0x82C68CC4u;       // u32[2]: orig (w, h)

constexpr uint32_t kConst1Addr = 0x8204FE70u;       // 1.0f
constexpr uint32_t kConst0_5Addr = 0x821E80A4u;     // 0.5f
constexpr uint32_t kConstInv256Addr = 0x822BCA50u;  // 1.0f / 256.0f
constexpr uint32_t kConstRowXAddr = 0x8204FE70u + 136u;  // 100.0f
constexpr uint32_t kConstRowYAddr = 0x822BDBC4u;    // 130.0f
constexpr uint32_t kConstRowWAddr = 0x821B5928u;    // 360.0f
constexpr uint32_t kConstRowHAddr = 0x822BCC24u;    // 44.0f
constexpr uint32_t kConstRowStepAddr = 0x821B5C3Cu; // 39.0f

constexpr int16_t kOptionsRowCount = 8;
constexpr int16_t kJukeboxRowIndex = 6;
constexpr int16_t kExitRowIndex = 7;
constexpr int16_t kRowSpriteX = 437;      // 0x1B5
constexpr int16_t kRowSpriteBaseY = 129;  // 0x81
constexpr int16_t kRowSpriteStepY = 39;   // 0x27

constexpr uint32_t kSettingsScratchBytes = 320u;
constexpr uint32_t kSettingsMinSafeSp = kSettingsScratchBytes + 0x1000u;
constexpr uint32_t kStyledObjOffset = 128u;

constexpr std::string_view kJukeboxHelpText = "Customize background music playlists.";

std::atomic<uint8_t> g_menu_zone{static_cast<uint8_t>(doa4::jukebox::MenuZone::kMainMenu)};

doa4::jukebox::MenuZone MenuZoneForStackPage(int8_t page) noexcept {
  // Page 4 = Character Select (offline & online), Page 5 = Stage Select immediately following it.
  if (page == 4 || page == 5) {
    return doa4::jukebox::MenuZone::kCharSelect;
  }
  return doa4::jukebox::MenuZone::kMainMenu;
}

doa4::jukebox::MenuZone CurrentMenuZone() noexcept {
  return static_cast<doa4::jukebox::MenuZone>(g_menu_zone.load(std::memory_order_acquire));
}

void SetMenuZone(doa4::jukebox::MenuZone zone, bool notify) {
  g_menu_zone.store(static_cast<uint8_t>(zone), std::memory_order_release);
  if (notify) {
    doa4::jukebox::OnGuestMenuZoneChanged(zone);
  }
}

// Highlight and normal sprite bases per language index (0..7), copied verbatim from sub_823A33A0.
constexpr std::array<uint32_t, 8> kHighlightSpriteBases = {
    0x000E0016u, 0x000E0016u, 0x000E0024u, 0x000E0032u,
    0x000E0040u, 0x000E004Eu, 0x000E0016u, 0x000E0016u,
};
constexpr std::array<uint32_t, 8> kNormalSpriteBases = {
    0x000E000Fu, 0x000E000Fu, 0x000E001Du, 0x000E002Bu,
    0x000E0039u, 0x000E0047u, 0x000E000Fu, 0x000E000Fu,
};

int16_t LoadS16(const uint8_t* base, uint32_t addr) {
  return static_cast<int16_t>(rex::memory::load_and_swap<uint16_t>(base + addr));
}

uint32_t LoadU32(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

uint64_t LoadU64(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint64_t>(base + addr);
}

bool IsOnlineLobbyPage(uint32_t page_addr) noexcept {
  return page_addr == kRoomLobbyPageAddr || page_addr == kTeamLobbyPageAddr ||
         page_addr == kLobbySubPageAddr || page_addr == kPostMatchLobbyPage0Addr ||
         page_addr == kPostMatchLobbyPage1Addr || page_addr == kMatchStartPageAddr;
}

bool IsOnlineManagerInRoom(const uint8_t* base, bool include_invite) noexcept {
  if (!base) return false;
  const uint32_t mgr_ptr = LoadU32(base, kOnlineMgrPtrAddr);
  if (mgr_ptr < 0x80000000u || mgr_ptr > 0x9FFFD000u) return false;
  const uint32_t phase = LoadU32(base, mgr_ptr + kOnlineMgrPhaseOff);
  if (phase == 10u) return true;
  if (include_invite && LoadU64(base, mgr_ptr + kOnlineMgrInviteXuidOff) != 0u) return true;
  return false;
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

uint32_t AllocPersistentUtf16Be(std::string_view text) {
  rex::kernel::GuestAddressSpace* mem = doa4::sdk::GuestSpace();
  if (!mem) return 0u;
  const std::vector<uint8_t> bytes = doa4::rpo::EncodeUtf16BeNullTerminated(text, 96u);
  const uint32_t guest_addr = mem->SystemHeapAlloc(static_cast<uint32_t>(bytes.size()));
  if (guest_addr == 0u) return 0u;
  uint8_t* host = mem->TranslateVirtual<uint8_t*>(guest_addr);
  if (!host) return 0u;
  DOA4_RB_ANNOUNCE(host, bytes.size());
  std::memcpy(host, bytes.data(), bytes.size());
  return guest_addr;
}

uint32_t JukeboxHelpGuestPtr() {
  static uint32_t addr = 0u;
  if (addr == 0u) addr = AllocPersistentUtf16Be(kJukeboxHelpText);
  return addr;
}

void CallPageHandler(PPCContext& ctx, uint8_t* base, uint32_t sp, uint32_t fn, uint32_t page,
                     uint32_t state_arg) {
  if (fn == 0u) return;
  ctx.r1.u32 = sp;
  ctx.r3.u64 = page;
  ctx.r4.u64 = state_arg;
  ctx.lr = 0x823A37F0u;
  REX_CALL_INDIRECT_FUNC(fn);
}

void DrawSpriteAt(PPCContext& ctx, uint8_t* base, uint32_t sp, uint32_t sprite_id, int16_t x,
                  int16_t y, float alpha, float scale_one) {
  ctx.r1.u32 = sp;
  ctx.r3.u64 = sprite_id;
  ctx.r4.s64 = x;
  ctx.r5.s64 = y;
  ctx.r6.u64 = 3u;  // layer 3
  ctx.r8.u64 = 0x00FFFFFFu;
  ctx.r10.u64 = 0x80u;
  ctx.f1.f64 = static_cast<double>(alpha);
  ctx.f2.f64 = static_cast<double>(scale_one);
  ctx.lr = 0x823A3658u;
  __imp__sub_823A7860(ctx, base);
}

void SetVirtualScreen(PPCContext& ctx, uint8_t* base, uint32_t sp, uint32_t w, uint32_t h) {
  ctx.r1.u32 = sp;
  ctx.r3.u64 = w;
  ctx.r4.u64 = h;
  ctx.lr = 0x823A3470u;
  sub_823BF868(ctx, base);
}

void DrainPendingMenuSfx(PPCContext& ctx, uint8_t* base, uint32_t sp, float volume) {
  // Play up to 2 queued retail menu SFX per Settings frame via DOA4's native audio_PlayCue
  // (sub_82543010) using the exact same cue IDs as sub_8251C2D0 / sub_8251CF68 / sub_8251CA28.
  for (int i = 0; i < 2; ++i) {
    const doa4::jukebox::MenuSfx sfx = doa4::jukebox::PopPendingMenuSfx();
    if (sfx == doa4::jukebox::MenuSfx::kNone) break;
    int64_t cue_id = -1;
    switch (sfx) {
      case doa4::jukebox::MenuSfx::kMove: cue_id = 9; break;      // 0x09: cursor move / cycle
      case doa4::jukebox::MenuSfx::kConfirm: cue_id = 60; break;  // 0x3C: select / confirm
      case doa4::jukebox::MenuSfx::kCancel: cue_id = 5; break;    // 0x05: back / cancel
      case doa4::jukebox::MenuSfx::kNone: break;
    }
    if (cue_id < 0) continue;
    ctx.r1.u32 = sp;
    ctx.r3.s64 = cue_id;
    ctx.fpscr.DisableFlushMode();
    ctx.f1.f64 = static_cast<double>(volume);
    ctx.lr = 0x8251CC24u;
    sub_82543010(ctx, base);
  }
}

}  // namespace

// ---- Audio hooks (100% read-only guest state) --------------------------------------------------

REX_HOOK_RAW(sub_82542038) {
  const uint32_t cue_id = ctx.r3.u32;
  const uint8_t game_mode = base ? base[kGameModeAddr] : 0u;
  const uint8_t stage_idx = base ? base[kActiveStageIdxAddr] : 0u;
  const uint8_t stage_id = (base && stage_idx < 2u) ? base[kActiveStageSlotsAddr + stage_idx] : 0u;
  const bool rtm_active = base ? (base[kRtmActiveAddr] != 0u) : false;
  const doa4::jukebox::MenuZone menu_zone = CurrentMenuZone();

  __imp__sub_82542038(ctx, base);
  if (ctx.r3.s32 == 0) {
    doa4::jukebox::OnGuestPlayBgm(cue_id, game_mode, stage_id, rtm_active, menu_zone);
  } else if (cue_id == doa4::jukebox::kCueMainMenu) {
    doa4::jukebox::OnGuestMenuZoneChanged(menu_zone);
  }
}

REX_HOOK_RAW(sub_824A51A8) {
  SetMenuZone(IsOnlineManagerInRoom(base, false) ? doa4::jukebox::MenuZone::kOnlineLobby
                                                 : doa4::jukebox::MenuZone::kOnlineMenu,
              false);
  __imp__sub_824A51A8(ctx, base);
}

REX_HOOK_RAW(sub_824A52C8) {
  SetMenuZone(IsOnlineManagerInRoom(base, false) ? doa4::jukebox::MenuZone::kOnlineLobby
                                                 : doa4::jukebox::MenuZone::kOnlineMenu,
              false);
  __imp__sub_824A52C8(ctx, base);
}

REX_HOOK_RAW(sub_824A59B0) {
  const bool post_online_match = base && (base[kPostMatchChoiceAddr] == 3u);
  const bool returning_to_lobby = post_online_match && IsOnlineManagerInRoom(base, true);
  SetMenuZone(returning_to_lobby ? doa4::jukebox::MenuZone::kOnlineLobby
                                 : doa4::jukebox::MenuZone::kOnlineMenu,
              false);
  __imp__sub_824A59B0(ctx, base);
}

REX_HOOK_RAW(sub_824AE3A0) {
  SetMenuZone(doa4::jukebox::MenuZone::kOnlineLobby, false);
  __imp__sub_824AE3A0(ctx, base);
}

REX_HOOK_RAW(sub_824AE570) {
  const uint32_t requested_page = base ? LoadU32(base, kOnlineRequestedPageAddr) : 0u;
  SetMenuZone(IsOnlineLobbyPage(requested_page) ? doa4::jukebox::MenuZone::kOnlineLobby
                                                : doa4::jukebox::MenuZone::kOnlineMenu,
              false);
  __imp__sub_824AE570(ctx, base);
}

REX_HOOK_RAW(sub_824AEC78) {
  SetMenuZone(doa4::jukebox::MenuZone::kOnlineLobby, false);
  __imp__sub_824AEC78(ctx, base);
}

REX_HOOK_RAW(sub_8253D960) {
  SetMenuZone(doa4::jukebox::MenuZone::kMainMenu, false);
  __imp__sub_8253D960(ctx, base);
}

REX_HOOK_RAW(sub_82536558) {
  if (base) {
    const int8_t page = static_cast<int8_t>(base[kMenuStackStateAddr]);
    if (page >= 0 && page < 18) {
      SetMenuZone(MenuZoneForStackPage(page), false);
    }
  }
  __imp__sub_82536558(ctx, base);
  if (base) {
    const int8_t page = static_cast<int8_t>(base[kMenuStackStateAddr]);
    if (page >= 0 && page < 18) {
      SetMenuZone(MenuZoneForStackPage(page), true);
    }
  }
}

REX_HOOK_RAW(sub_825367A8) {
  const int8_t before_page = base ? static_cast<int8_t>(base[kMenuStackStateAddr]) : -1;
  __imp__sub_825367A8(ctx, base);
  if (!base) return;
  const int8_t after_page = static_cast<int8_t>(base[kMenuStackStateAddr]);
  const int32_t exit_code = static_cast<int32_t>(LoadU32(base, kMenuStackStateAddr + 0x24u));
  if (after_page != before_page && exit_code == -1 && after_page >= 0 && after_page < 18) {
    SetMenuZone(MenuZoneForStackPage(after_page), true);
  }
}

REX_HOOK_RAW(sub_82542300) {
  __imp__sub_82542300(ctx, base);
  if (ctx.r3.s32 == 0) {
    doa4::jukebox::OnGuestStopBgm(false);
  }
}

REX_HOOK_RAW(sub_827719C0) {
  __imp__sub_827719C0(ctx, base);
  doa4::jukebox::OnGuestStopBgm(false);
}

REX_HOOK_RAW(sub_82771050) {
  const bool fade = ctx.r4.u32 > 1u;
  __imp__sub_82771050(ctx, base);
  doa4::jukebox::OnGuestStopBgm(fade);
}

REX_HOOK_RAW(sub_82778618) {
  const float target_vol = static_cast<float>(ctx.f1.f64);
  const bool fade = ctx.r4.u32 > 1u;
  __imp__sub_82778618(ctx, base);
  if (target_vol <= 0.01f) {
    doa4::jukebox::OnGuestStopBgm(fade);
  }
}

REX_HOOK_RAW(sub_8242A2C8) {
  doa4::jukebox::OnGuestMovieStart();
  __imp__sub_8242A2C8(ctx, base);
}

// ---- Retail Settings menu hooks (row 6 = "JUKEBOX", row 7 = "PC SETTINGS" when installed, last row = Exit) ----

REX_HOOK_RAW(sub_8251EBC0) {
  if (base && doa4::pc_settings::hooks::HandleOptionsUpdate(ctx, base)) {
    return;
  }
  if (!base || LoadS16(base, kOptionsStackDepthAddr) != 0 || ctx.r1.u32 < kSettingsMinSafeSp) {
    __imp__sub_8251EBC0(ctx, base);
    return;
  }

  const bool pc_on = doa4::pc_settings::Installed();
  const int16_t row_count = pc_on ? static_cast<int16_t>(kOptionsRowCount + 1) : kOptionsRowCount;
  const int16_t pc_row = pc_on ? static_cast<int16_t>(kJukeboxRowIndex + 1) : -1;

  const uint32_t host_csr = ctx.fpscr.GetCSR();
  const PPCContext saved = ctx;
  const uint32_t sp = (ctx.r1.u32 - 128u) & ~15u;

  ctx.r1.u32 = sp;
  ctx.r3.u64 = kOptionsCursorStackAddr;
  ctx.r4.s64 = row_count;
  ctx.lr = 0x8251EBF4u;
  __imp__sub_8251C2D0(ctx, base);

  const int16_t depth = LoadS16(base, kOptionsStackDepthAddr);
  const int16_t cur = LoadS16(base, kOptionsCursorStackAddr + static_cast<uint32_t>(depth) * 2u);

  ctx.r1.u32 = sp;
  ctx.r3.s64 = cur;
  ctx.r4.s64 = row_count;
  ctx.lr = 0x8251EC0Cu;
  __imp__sub_8251CA28(ctx, base);
  if ((ctx.r3.u32 & 0xFFu) != 0u) {
    ctx.r1.u32 = sp;
    ctx.r3.s64 = 1;
    ctx.lr = 0x8251EC20u;
    __imp__sub_82536C88(ctx, base);

    ctx.r1.u32 = sp;
    ctx.r3.u64 = LoadU32(base, kSaveActiveUserIndexAddr);
    ctx.lr = 0x8251EC2Cu;
    sub_8230E930(ctx, base);

    ctx = saved;
    ctx.fpscr.SetCSR(host_csr);
    ctx.r3.s64 = 1;
    return;
  }

  ctx.r1.u32 = sp;
  ctx.r3.s64 = 1;  // playCue = true (plays confirm cue 0x3C)
  ctx.lr = 0x8251EC3Cu;
  __imp__sub_8251CF68(ctx, base);
  if ((ctx.r3.u32 & 0xFFu) != 0u) {
    const int16_t cur_depth = LoadS16(base, kOptionsStackDepthAddr);
    const int16_t sel =
        LoadS16(base, kOptionsCursorStackAddr + static_cast<uint32_t>(cur_depth) * 2u);
    if (sel == kJukeboxRowIndex) {
      doa4::jukebox::RequestOpenUi();
      ctx = saved;
      ctx.fpscr.SetCSR(host_csr);
      ctx.r3.s64 = 1;
      return;
    }
    if (pc_on && sel == pc_row) {
      const int16_t next_depth = static_cast<int16_t>(cur_depth + 1);
      StoreU16(base, kOptionsStackDepthAddr, static_cast<uint16_t>(next_depth));
      StoreU16(base, kOptionsCursorStackAddr + static_cast<uint32_t>(next_depth) * 2u, 0u);
      StoreU32(base, kOptionsPageIndexAddr, doa4::pc_settings::kPcPage);
      doa4::pc_settings::ResetNav();
      REXLOG_INFO("[doa4][PC] PC SETTINGS opened");
      ctx = saved;
      ctx.fpscr.SetCSR(host_csr);
      ctx.r3.s64 = 1;
      return;
    }
    if (sel >= 0 && sel < kJukeboxRowIndex) {
      const uint32_t u5 = static_cast<uint32_t>(sel) + 1u;
      if (u5 == 6u) {
        if (LoadU32(base, kMenuStackStateAddr + 32u) != 4u) {
          StoreU32(base, kMenuStackStateAddr + 32u, 0u);
        }
        ctx.r1.u32 = sp;
        ctx.r3.u64 = 7u;
        ctx.lr = 0x8251EC8Cu;
        sub_82536E38(ctx, base);
        StoreU16(base, kOptionsStackDepthAddr, 4u);
        StoreU32(base, kOptionsPageIndexAddr, 6u);
      } else if (u5 == 5u) {
        if (LoadU32(base, kMenuStackStateAddr + 32u) != 4u) {
          StoreU32(base, kMenuStackStateAddr + 32u, 0u);
        }
        ctx.r1.u32 = sp;
        ctx.r3.u64 = 8u;
        ctx.lr = 0x8251ECD8u;
        sub_82536E38(ctx, base);
        StoreU16(base, kOptionsStackDepthAddr, 4u);
        StoreU32(base, kOptionsPageIndexAddr, 14u);
        StoreU16(base, kOptionsCursorStackAddr + 8u, 0u);
      } else if (u5 != 4u) {
        const int16_t next_depth = static_cast<int16_t>(cur_depth + 1);
        StoreU16(base, kOptionsStackDepthAddr, static_cast<uint16_t>(next_depth));
        StoreU16(base, kOptionsCursorStackAddr + static_cast<uint32_t>(next_depth) * 2u, 0u);
        StoreU32(base, kOptionsPageIndexAddr, u5);
      } else {
        const int16_t pad_slot = static_cast<int16_t>(LoadU32(base, kMenuPadIndexAddr));
        StoreU16(base, kOptionsPadSlotAddr, static_cast<uint16_t>(pad_slot));
        if (LoadU32(base, kMenuStackStateAddr + 32u) != 4u) {
          StoreU32(base, kMenuStackStateAddr + 32u, 0u);
        }
        ctx.r1.u32 = sp;
        ctx.r3.u64 = 9u;
        ctx.lr = 0x8251ED40u;
        sub_82536E38(ctx, base);

        const uint32_t save_blk = LoadU32(base, kSaveActiveUserBlockPtrAddr);
        StoreU32(base, kOptionsPageIndexAddr, 15u);
        StoreU16(base, kOptionsStackDepthAddr, 3u);

        ctx.r1.u32 = sp;
        ctx.r3.s64 = pad_slot;
        ctx.lr = 0x8251ED6Cu;
        __imp__sub_824F3CF0(ctx, base);
        const int32_t conn_kind = ctx.r3.s32;
        const uint32_t entry_off = static_cast<uint32_t>(pad_slot) * 20u + 54u;
        const uint8_t val = (save_blk != 0u) ? base[save_blk + entry_off] : 0u;
        if (conn_kind == 4) {
          StoreU16(base, kOptionsCursorStackAddr + 6u, val == 0u ? 0u : 1u);
        } else {
          StoreU16(base, kOptionsCursorStackAddr + 6u, static_cast<uint16_t>(val));
        }
      }
    }
  }

  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
  ctx.r3.s64 = 1;
}

REX_HOOK_RAW(sub_823A33A0) {
  if (!base || ctx.r3.u32 == 0u || ctx.r1.u32 < kSettingsMinSafeSp) {
    __imp__sub_823A33A0(ctx, base);
    return;
  }

  const uint32_t host_csr = ctx.fpscr.GetCSR();
  const PPCContext saved = ctx;
  const uint32_t sp = (ctx.r1.u32 - kSettingsScratchBytes) & ~15u;
  const uint32_t page = ctx.r3.u32;
  const float page_alpha = LoadFloat(base, page + 16u);

  const uint32_t pulse_frame = LoadU32(base, kOptionsCursorPulseFrameAddr) + 1u;
  StoreU32(base, kOptionsCursorPulseFrameAddr, pulse_frame);
  StoreFloat(base, kOptionsPageAlphaAddr, page_alpha);

  ctx.r1.u32 = sp;
  ctx.r3.s64 = 230;
  ctx.r4.s64 = 128;
  ctx.r5.u64 = pulse_frame;
  ctx.r6.s64 = 60;
  ctx.lr = 0x823A33E0u;
  __imp__sub_8238B520(ctx, base);
  const float inv256 = LoadFloat(base, kConstInv256Addr);
  const float pulse = static_cast<float>(ctx.r3.s32) * inv256;
  StoreFloat(base, kOptionsCursorPulseAddr, pulse);

  ctx.r1.u32 = sp;
  ctx.lr = 0x823A340Cu;
  sub_82388268(ctx, base);

  StoreFloat(base, kDrawStateAlphaScaleAddr, page_alpha);
  SetVirtualScreen(ctx, base, sp, 720u, 480u);

  const float const_1 = LoadFloat(base, kConst1Addr);
  const float const_0_5 = LoadFloat(base, kConst0_5Addr);
  StoreFloat(base, kTextOffset0Addr, const_1);
  StoreFloat(base, kTextScaleXAddr, const_0_5);
  StoreFloat(base, kTextScaleYAddr, const_0_5);
  const uint32_t orig_w = LoadU32(base, kVirtualScreenBackupAddr);
  const uint32_t orig_h = LoadU32(base, kVirtualScreenBackupAddr + 4u);
  SetVirtualScreen(ctx, base, sp, 1280u, 720u);

  // Draw 8 frosted-glass row bars (0..7) matching retail Settings geometry exactly.
  const float row_x = LoadFloat(base, kConstRowXAddr);
  const float row_y_start = LoadFloat(base, kConstRowYAddr);
  const float row_w = LoadFloat(base, kConstRowWAddr);
  const float row_h = LoadFloat(base, kConstRowHAddr);
  const float row_step = LoadFloat(base, kConstRowStepAddr);

  const uint32_t obj = sp + kStyledObjOffset;
  StoreFloat(base, obj + 0u, row_x);
  StoreFloat(base, obj + 8u, row_w);
  StoreFloat(base, obj + 12u, row_h);
  StoreU32(base, obj + 16u, 0xFFAAAAAAu);
  StoreU32(base, obj + 20u, 0xFFFFFFFFu);
  StoreU32(base, obj + 24u, 0u);
  StoreU8(base, obj + 28u, 3u);
  StoreU8(base, obj + 29u, 0xFFu);
  StoreU8(base, obj + 30u, 0u);
  StoreU8(base, obj + 31u, 0xFFu);
  StoreU8(base, obj + 32u, 0xFFu);
  StoreU8(base, obj + 33u, 0u);

  const bool pc_on = doa4::pc_settings::Installed();
  const int16_t row_count = pc_on ? static_cast<int16_t>(kOptionsRowCount + 1) : kOptionsRowCount;
  const int16_t pc_row = pc_on ? static_cast<int16_t>(kJukeboxRowIndex + 1) : -1;
  const int16_t exit_row = pc_on ? static_cast<int16_t>(kExitRowIndex + 1) : kExitRowIndex;

  float ry = row_y_start;
  for (int16_t i = 0; i < row_count; ++i) {
    StoreFloat(base, obj + 4u, ry);
    ctx.r1.u32 = sp;
    ctx.r3.u64 = obj;
    ctx.r4.s64 = 1;
    ctx.lr = 0x823A34F0u;
    __imp__sub_823C0148(ctx, base);
    ry += row_step;
  }

  const int16_t cursor = LoadS16(base, kOptionsCursorStackAddr);
  const uint32_t save_blk = LoadU32(base, kSaveActiveUserBlockPtrAddr);
  const uint32_t hi_lang =
      std::min<uint32_t>(save_blk != 0u ? base[kUiTextLanguageAddr] : 0u, 7u);
  const uint32_t hi_base = kHighlightSpriteBases[hi_lang];

  // Draw highlight sprite for retail rows 0..5, PC SETTINGS (when installed), and shifted Exit row.
  if (cursor >= 0 && cursor < kJukeboxRowIndex) {
    DrawSpriteAt(ctx, base, sp, hi_base + static_cast<uint32_t>(cursor), kRowSpriteX,
                 static_cast<int16_t>(kRowSpriteBaseY + cursor * kRowSpriteStepY), page_alpha,
                 const_1);
  } else if (pc_on && cursor == pc_row) {
    DrawSpriteAt(ctx, base, sp, doa4::pc_settings::kPcGlow, kRowSpriteX,
                 static_cast<int16_t>(kRowSpriteBaseY + pc_row * kRowSpriteStepY), page_alpha,
                 const_1);
  } else if (cursor == exit_row) {
    DrawSpriteAt(ctx, base, sp, hi_base + 6u, kRowSpriteX,
                 static_cast<int16_t>(kRowSpriteBaseY + exit_row * kRowSpriteStepY),
                 page_alpha, const_1);
  }

  // Draw unselected row sprites: 0..5 in place, PC SETTINGS at row 7 (when installed), Exit shifted to the bottom.
  ctx.r1.u32 = sp;
  ctx.lr = 0x823A361Cu;
  __imp__sub_82306B98(ctx, base);
  const uint32_t norm_lang = std::min<uint32_t>(ctx.r3.u32 & 0xFFu, 7u);
  const uint32_t norm_base = kNormalSpriteBases[norm_lang];

  for (int16_t i = 0; i < kJukeboxRowIndex; ++i) {
    DrawSpriteAt(ctx, base, sp, norm_base + static_cast<uint32_t>(i), kRowSpriteX,
                 static_cast<int16_t>(kRowSpriteBaseY + i * kRowSpriteStepY), page_alpha, const_1);
  }
  if (pc_on) {
    DrawSpriteAt(ctx, base, sp, doa4::pc_settings::kPcLabel, kRowSpriteX,
                 static_cast<int16_t>(kRowSpriteBaseY + pc_row * kRowSpriteStepY), page_alpha,
                 const_1);
  }
  DrawSpriteAt(ctx, base, sp, norm_base + 6u, kRowSpriteX,
               static_cast<int16_t>(kRowSpriteBaseY + exit_row * kRowSpriteStepY), page_alpha,
               const_1);

  // Publish Settings row 6 state so SettingsLabelOverlayDialog paints "JUKEBOX" 1:1 with WARNING / EXIT.
  doa4::jukebox::PublishSettingsRowState(page_alpha, cursor == kJukeboxRowIndex, pulse);

  SetVirtualScreen(ctx, base, sp, orig_w, orig_h);

  // Preserve retail Sound page row 3 visibility tracking verbatim.
  uint32_t page_idx = LoadU32(base, kOptionsPageIndexAddr);
  const int16_t cur_depth = LoadS16(base, kOptionsStackDepthAddr);
  const int16_t cur_item =
      LoadS16(base, kOptionsCursorStackAddr + static_cast<uint32_t>(cur_depth) * 2u);
  if (page_idx != 2u || cur_item != 3) {
    StoreU8(base, kSoundPageRow3StepAddr, static_cast<uint8_t>(-1));
  } else {
    StoreU8(base, kSoundPageRow3StepAddr, 1u);
  }

  // Preserve retail page transition table dispatch (0x82C7A650, stride 20 bytes).
  auto table_fn = [&](uint32_t idx, uint32_t slot) -> uint32_t {
    return LoadU32(base, kOptionsPageTableAddr + idx * 20u + slot * 4u);
  };
  const bool dispatch_page =
      (page_idx <= 4u) || (pc_on && page_idx == doa4::pc_settings::kPcPage) || (page_idx >= 8u && page_idx <= 13u);
  if (dispatch_page) {
    const uint32_t trans_state = LoadU32(base, kOptionsPageTransStateAddr);
    const uint32_t prev_page = LoadU32(base, kOptionsPreviousPageAddr);
    if (trans_state == 2u && prev_page != page_idx) {
      if (prev_page == 0u) {
        StoreU32(base, kOptionsPageTransStateAddr, 0u);
        CallPageHandler(ctx, base, sp, table_fn(page_idx, 0u), page, 0u);
        page_idx = LoadU32(base, kOptionsPageIndexAddr);
      } else {
        StoreU32(base, kOptionsPageTransStateAddr, 1u);
        CallPageHandler(ctx, base, sp, table_fn(prev_page, 1u), page, 1u);
      }
      StoreU32(base, kMenuPageTransitionFlagAddr, 1u);
    }
  }

  const uint32_t trans_state = LoadU32(base, kOptionsPageTransStateAddr);
  if (trans_state == 0u) {
    if (const uint32_t fn = table_fn(page_idx, 2u); fn != 0u) {
      CallPageHandler(ctx, base, sp, fn, page, 2u);
      if (ctx.r3.s32 != 0) {
        StoreU32(base, kOptionsPreviousPageAddr, page_idx);
        StoreU32(base, kOptionsPageTransStateAddr, 2u);
        StoreU32(base, kMenuPageTransitionFlagAddr, 0u);
      }
      page_idx = LoadU32(base, kOptionsPageIndexAddr);
    }
  } else if (trans_state == 1u) {
    const uint32_t prev_page = LoadU32(base, kOptionsPreviousPageAddr);
    if (const uint32_t fn = table_fn(prev_page, 3u); fn != 0u) {
      CallPageHandler(ctx, base, sp, fn, page, 3u);
      if (ctx.r3.s32 != 0) {
        StoreU32(base, kOptionsPageTransStateAddr, 0u);
        StoreU32(base, kMenuPageTransitionFlagAddr, 1u);
        page_idx = LoadU32(base, kOptionsPageIndexAddr);
        CallPageHandler(ctx, base, sp, table_fn(page_idx, 0u), page, 0u);
      }
      page_idx = LoadU32(base, kOptionsPageIndexAddr);
    }
  } else if (trans_state < 3u) {
    StoreU32(base, kOptionsPreviousPageAddr, page_idx);
    if (const uint32_t fn = table_fn(page_idx, 4u); fn != 0u) {
      CallPageHandler(ctx, base, sp, fn, page, 4u);
      page_idx = LoadU32(base, kOptionsPageIndexAddr);
    }
  }

  const int8_t next_shown = static_cast<int8_t>(
      std::clamp<int>(static_cast<int8_t>(base[kSoundPageRow3ShownAddr]) +
                          static_cast<int8_t>(base[kSoundPageRow3StepAddr]),
                      0, 1));
  StoreU8(base, kSoundPageRow3ShownAddr, static_cast<uint8_t>(next_shown));
  StoreU8(base, kSoundPageRow3StepAddr, 0u);

  if (LoadU32(base, page) != 4u) {
    const int16_t d = LoadS16(base, kOptionsStackDepthAddr);
    const int16_t item = LoadS16(base, kOptionsCursorStackAddr + static_cast<uint32_t>(d) * 2u);
    ctx.r1.u32 = sp;
    ctx.r3.u64 = page_idx;
    ctx.r4.s64 = item;
    ctx.f1.f64 = static_cast<double>(page_alpha);
    ctx.lr = 0x823A3914u;
    sub_823A1DE0(ctx, base);
  }

  StoreFloat(base, kTextOffset0Addr, 0.0f);
  StoreFloat(base, kTextScaleXAddr, const_1);
  StoreFloat(base, kTextScaleYAddr, const_1);
  SetVirtualScreen(ctx, base, sp, LoadU32(base, kPresentParamsAddr),
                   LoadU32(base, kPresentParamsAddr + 4u));

  // Drain any queued Jukebox UI navigation SFX on the guest thread while Settings stays live.
  DrainPendingMenuSfx(ctx, base, sp, const_1);

  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
  ctx.r3.s64 = 1;
}

REX_HOOK_RAW(sub_823A1DE0) {
  if (!base) {
    __imp__sub_823A1DE0(ctx, base);
    return;
  }

  const bool pc_on = doa4::pc_settings::Installed();
  const int16_t pc_row = pc_on ? static_cast<int16_t>(kJukeboxRowIndex + 1) : -1;
  const int16_t exit_row = pc_on ? static_cast<int16_t>(kExitRowIndex + 1) : kExitRowIndex;

  if (pc_on && doa4::pc_settings::hooks::HandleOptionsHelpBanner(ctx, base, pc_row)) {
    return;
  }
  if (ctx.r3.u32 != 0u) {
    __imp__sub_823A1DE0(ctx, base);
    return;
  }

  const int16_t item = ctx.r4.s16;
  if (item < 0 || item > exit_row) {
    return;
  }
  if (item == exit_row) {
    // Remap shifted Exit row -> original retail row 6 (Exit banner) with no OOB read.
    ctx.r4.s64 = 6;
    __imp__sub_823A1DE0(ctx, base);
    return;
  }
  if (item != kJukeboxRowIndex || ctx.r1.u32 < kSettingsMinSafeSp) {
    __imp__sub_823A1DE0(ctx, base);
    return;
  }

  const uint32_t host_csr = ctx.fpscr.GetCSR();
  const PPCContext saved = ctx;
  const uint32_t sp = (ctx.r1.u32 - 128u) & ~15u;

  const uint32_t save_blk = LoadU32(base, kSaveActiveUserBlockPtrAddr);
  const uint32_t lang =
      std::min<uint32_t>(save_blk != 0u ? base[kUiTextLanguageAddr] : 0u, 7u);
  const uint32_t a_label = LoadU32(base, kPromptALabelTableAddr + lang * 4u);
  const uint32_t b_label = LoadU32(base, kPromptBLabelTableAddr + lang * 4u);

  ctx.r1.u32 = sp;
  ctx.r3.u64 = kPromptTextBufferAddr;
  ctx.r4.u64 = kTwoButtonPromptFormatAddr;
  ctx.r5.u64 = 0x41u;  // 'A'
  ctx.r6.u64 = a_label;
  ctx.r7.u64 = 0x42u;  // 'B'
  ctx.r8.u64 = b_label;
  ctx.lr = 0x823A1F2Cu;
  sub_8278FB80(ctx, base);

  uint32_t help_ptr = 0u;
  if (LoadU32(base, kMenuPageTransitionFlagAddr) == 0u &&
      LoadU32(base, kOptionsPageTransStateAddr) == 2u) {
    help_ptr = JukeboxHelpGuestPtr();
  }

  ctx.r1.u32 = sp;
  ctx.r3.u64 = 0u;
  ctx.r4.s64 = 1;
  ctx.r5.u64 = help_ptr;
  ctx.r6.u64 = kPromptTextBufferAddr;
  ctx.r7.u64 = 0u;
  ctx.lr = 0x823A26E4u;
  sub_823B26D8(ctx, base);

  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
}
