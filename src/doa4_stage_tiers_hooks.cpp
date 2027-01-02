// Guest hooks & native DOA4 UI for Alternate Stage Tier Starting Points.
// See docs/superpowers/specs/2026-12-08-stage-tier-start-design.md.

#include <atomic>
#include <cstdint>
#include <cstring>
#include <span>

#include <rex/kernel/heap.h>
#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "generated/default/dead_or_alive_4_funcs.h"

#include "doa4_heliport_danger_hooks.h"
#include "doa4_sdk.h"
#include "doa4_doa2u_stages.h"
#include "doa4_stage_tiers.h"
#include "doa4_stage_tiers_copies.h"
#include "doa4_stage_tiers_hooks.h"
#include "net/np_session.h"
#include "retail/rpo_live.h"

#if defined(_MSC_VER) || defined(__SSE__)
#include <rex/ppc/context.h>
#endif

extern "C" {
REX_EXTERN(__imp__sub_825379D0);
REX_EXTERN(__imp__sub_82538A88);
REX_EXTERN(__imp__sub_82538D50);
REX_EXTERN(__imp__sub_82538438);
REX_EXTERN(__imp__sub_825382A8);
REX_EXTERN(__imp__sub_8252C2A8);
REX_EXTERN(__imp__sub_823E45F8);
REX_EXTERN(__imp__sub_8272FC68);
REX_EXTERN(__imp__sub_823E20E0);
REX_EXTERN(__imp__sub_8231F140);
// Story-mode stage variant hooks: DOATEC Great Hall (0x0D)
REX_EXTERN(__imp__sub_826CB9C8);
REX_EXTERN(__imp__sub_826D4530);
// Story-mode stage variant hooks: Tritower Heliport (0x25)
REX_EXTERN(__imp__sub_825F9290);
REX_EXTERN(__imp__sub_825F9400);
REX_EXTERN(__imp__sub_825F9518);
REX_EXTERN(__imp__sub_82606F18);
REX_EXTERN(__imp__sub_825F4410);
REX_EXTERN(__imp__sub_825FDBA8);
REX_EXTERN(__imp__sub_825FF0A8);
REX_EXTERN(__imp__sub_825FFB30);
REX_EXTERN(__imp__sub_82600288);
REX_EXTERN(__imp__sub_82604538);
REX_EXTERN(__imp__sub_826051C0);
REX_EXTERN(__imp__sub_826056A8);
REX_EXTERN(__imp__sub_82606440);
}

namespace {

namespace st = doa4::stage_tiers;

// Guest addresses verified against re/decomp and default.xex.
constexpr uint32_t kSelectedStageAddr = 0x8310B710u;       // u32 BE: active Stage Select stage ID (0xFF = Random)
constexpr uint32_t kPickerPadAddr = 0x8310B714u;           // u32 BE: picking pad/side index (0..3, or 0xFFFFFFFF any)
constexpr uint32_t kStageCursorAddr = 0x8310B718u;         // u32 BE: Stage Select carousel cursor index
constexpr uint32_t kSelectLockedAddr = 0x8310B720u;        // u32 BE: 0 = active select, !=0 = spectator/Mode-3 Host
constexpr uint32_t kStageTablePtrAddr = 0x8310B728u;       // u32 BE ptr -> 0x82C32AF8 (stride 16)
constexpr uint32_t kStageTableCountAddr = 0x8310B72Cu;     // u32 BE count (17)
constexpr uint32_t kCarouselVisibleCountAddr = 0x8310B744u;  // u8: visible thumbnail slots in carousel (5)
constexpr uint32_t kCarouselStrideXAddr = 0x8310B74Cu;       // f32 BE: horizontal spacing between thumbnails (200)
constexpr uint32_t kCarouselScrollXAddr = 0x8310B750u;       // f32 BE: smooth carousel scroll offset
constexpr uint32_t kCarouselVisibleSlotAddr = 0x8310B758u;   // u32 BE: highlighted slot index within visible strip
constexpr uint32_t kSelectOnlineAddr = 0x8310B784u;        // u32 BE: !=0 when in online select
constexpr uint32_t kSelectExitReasonAddr = 0x8310B63Cu;    // u32 BE: 0xFFFFFFFF active, 0x10 cancel, 0x20 confirm
constexpr uint32_t kStageTitleRecPtrAddr = 0x82C78EB8u;    // u32 BE ptr -> 0x82C78DA0 -> 0x82C78258 (+23 = flags bit 0x08)

constexpr uint32_t kPadConnectedAddr = 0x830B8C84u;        // u8[4]: 1 = connected
constexpr uint32_t kPadSlotMapAddr = 0x82E76354u;          // stride 8: byte +0 = slot index (0..3)
constexpr uint32_t kPadHeldWordAddr = 0x830366E0u;         // stride 0x2C: held direction/button word
constexpr uint32_t kPadEdgeWordAddr = 0x830366E8u;         // stride 0x2C: rising-edge button word

constexpr uint32_t kOnlineMgrPtrAddr = 0x82E6EC10u;        // u32 BE ptr; +0x10F0 = u64 BE local XUID
constexpr uint32_t kOnlineMgrLocalXuidOffset = 0x10F0u;
constexpr uint32_t kRoomRosterCountAddr = 0x833FBFA2u;     // u32 BE roster count (0..16)
constexpr uint32_t kRoomRosterXuidsAddr = 0x833FBFA6u;     // stride 0xC: u64 BE member XUID

constexpr uint32_t kMatchChosenStageAddr = 0x82FCC96Eu;    // u8: stage ID chosen at match setup
constexpr uint32_t kActiveStageSlotsAddr = 0x83035CC4u;    // u8[2]: stage IDs loaded in slots 0 and 1
constexpr uint32_t kActiveStageIdxAddr = 0x82FCC967u;      // u8: active stage slot index (0 or 1)
constexpr uint32_t kStageResStateAddr = 0x830ADCDFu;       // stride 0xC: s8 loaded resource state (-1 = unloaded)
constexpr uint32_t kCameraModeAddr = 0x82FCC952u;          // u8: 2 = preview/script camera mode

constexpr uint32_t kGameModeAddr = 0x83035CC0u;            // u8: game mode (3 = Story)
constexpr uint32_t kRtmActiveAddr = 0x83036A30u;           // u8: 1 = cutscene/RTM active
constexpr uint32_t kLoadStagePrimaryAddr = 0x830AD0BDu;    // u8: primary stage ID read by sub_823E45F8
constexpr uint32_t kRoomMatchStageAddr = 0x833FC06Eu;      // u8: online room match stage byte (low 7 bits)
constexpr uint32_t kPreviewCurrentStageAddr = 0x83103677u; // u8: currently displayed preview stage in sub_8252C368
constexpr uint32_t kPreviewReadyFlagAddr = 0x8310367Bu;    // u8: 1 = preview active in sub_8252C368

constexpr uint32_t kCameraBase = 0x8320D110u;
constexpr uint32_t kCameraStride = 0x10F0u;
constexpr uint32_t kCameraCount = 5u;
constexpr uint32_t kCameraActiveOffset = 0xEFCu;
constexpr uint32_t kCameraEyeOffset = 0xA8u;
constexpr uint32_t kCameraTargetOffset = 0xB8u;
constexpr uint32_t kCameraFovOffset = 0xD8u;
constexpr uint32_t kCameraRollOffset = 0xDCu;
constexpr uint32_t kActiveViewIndexAddr = 0x8321AF6Du;

std::atomic<uint32_t> g_preview_ttl{0u};
std::atomic<uint32_t> g_preview_tick{0u};
std::atomic<uint8_t> g_preview_stage{0xFFu};
std::atomic<st::StoryVariant> g_story_variant{st::StoryVariant::kNone};

constexpr uint32_t kScreenWidthAddr = 0x8357D0D0u;
constexpr uint32_t kScreenHeightAddr = 0x8357D0D4u;
constexpr uint32_t kUiScaleXAddr = 0x82C68CECu;
constexpr uint32_t kUiScaleYAddr = 0x82C68CF0u;
constexpr uint32_t kSpriteRotDegAddr = 0x8309A228u;
constexpr uint32_t kSpriteLayerBiasAddr = 0x8309A2C9u;
constexpr uint32_t kArrowRightSpriteId = 0x00040060u;  // native Stage Select right arrow (38x61)

constexpr uint32_t kSfxMove = 9u;

bool Mapped(uint32_t address, uint32_t size, rex::memory::PageAccess access) {
  auto* memory = doa4::sdk::GuestSpace();
  if (!memory || size == 0 || uint64_t(address) + size - 1 > 0xFFFFFFFFull) return false;
  auto* heap = memory->LookupHeap(address);
  if (!heap || heap != memory->LookupHeap(address + size - 1)) return false;
  const auto got = heap->QueryRangeAccess(address, address + size - 1);
  if (access == rex::memory::PageAccess::kReadWrite) return got == rex::memory::PageAccess::kReadWrite;
  return got != rex::memory::PageAccess::kNoAccess;
}

uint32_t Be32(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

uint64_t Be64(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint64_t>(base + addr);
}

void StoreBe32(uint8_t* base, uint32_t addr, uint32_t val) {
  rex::memory::store_and_swap<uint32_t>(base + addr, val);
}

float LoadFloat(const uint8_t* base, uint32_t addr) {
  const uint32_t bits = rex::memory::load_and_swap<uint32_t>(base + addr);
  float val = 0.0f;
  std::memcpy(&val, &bits, sizeof(bits));
  return val;
}

void StoreFloat(uint8_t* base, uint32_t addr, float val) {
  uint32_t bits = 0;
  std::memcpy(&bits, &val, sizeof(bits));
  rex::memory::store_and_swap<uint32_t>(base + addr, bits);
}

// Preserves the full guest PPCContext and SSE MXCSR around nested guest calls.
struct SavedContext {
  PPCContext& ctx;
  PPCContext saved;
#if defined(_MSC_VER) || defined(__SSE__)
  unsigned csr;
#endif
  explicit SavedContext(PPCContext& c)
      : ctx(c),
        saved(c)
#if defined(_MSC_VER) || defined(__SSE__)
        ,
        csr(::rex::ppc::FPSCRPlatform::GetCSR())
#endif
  {
  }
  ~SavedContext() {
    ctx = saved;
#if defined(_MSC_VER) || defined(__SSE__)
    ::rex::ppc::FPSCRPlatform::SetCSR(csr);
#endif
  }
  SavedContext(const SavedContext&) = delete;
  SavedContext& operator=(const SavedContext&) = delete;
};

void PlaySfx(PPCContext& ctx, uint8_t* base, uint32_t cue_id) {
  SavedContext guard(ctx);
  ctx.f1.f64 = 1.0;
  ctx.r3.u64 = cue_id;
  sub_82543010(ctx, base);
}

void DrawBox(PPCContext& ctx, uint8_t* base, int16_t cx, int16_t cy, int16_t w, int16_t h, uint32_t argb,
             int32_t layer = 0) {
  SavedContext guard(ctx);
  ctx.f1.f64 = 1.0;
  ctx.f2.f64 = 1.0;
  ctx.r3.s64 = cx;
  ctx.r4.s64 = cy;
  ctx.r5.s64 = w;
  ctx.r6.s64 = h;
  ctx.r7.s64 = layer;
  ctx.r8.u64 = argb;
  ctx.r9.s64 = -1;
  sub_823DF010(ctx, base);
}

void DrawText16(PPCContext& ctx, uint8_t* base, const char16_t* text, float cx, float cy, uint32_t argb, float scale,
                float max_width, uint8_t align = 0x50u, uint8_t layer = 0u) {
  if (!text) return;
  size_t len = 0;
  while (text[len] != u'\0' && len < 120u) ++len;

  SavedContext guard(ctx);
  const uint32_t sp = (ctx.r1.u32 - 384u) & ~15u;
  ctx.r1.u32 = sp;
  const uint32_t desc = sp + 16u;
  const uint32_t str = sp + 64u;
  for (size_t i = 0; i < len; ++i) {
    rex::memory::store_and_swap<uint16_t>(base + str + uint32_t(i) * 2u, uint16_t(text[i]));
  }
  rex::memory::store_and_swap<uint16_t>(base + str + uint32_t(len) * 2u, 0u);

  rex::memory::store_and_swap<uint16_t>(base + desc + 0u, 36u);
  rex::memory::store_and_swap<uint16_t>(base + desc + 2u, 264u);
  rex::memory::store_and_swap<uint32_t>(base + desc + 4u, str);
  StoreFloat(base, desc + 8u, cx);
  StoreFloat(base, desc + 12u, cy);
  rex::memory::store_and_swap<uint32_t>(base + desc + 16u, argb);
  base[desc + 20u] = align;  // 0x50 = horiz center | vert center
  base[desc + 21u] = layer;  // 0 = overlay layer
  base[desc + 22u] = 0x21u;  // font 0 / standard flags
  base[desc + 23u] = 0x31u;  // visible | fit to max_width | shadow/outline
  StoreFloat(base, desc + 24u, max_width);
  StoreFloat(base, desc + 28u, scale);
  StoreFloat(base, desc + 32u, scale);

  ctx.r3.u64 = desc;
  ctx.r4.u64 = 0u;
  sub_823BB568(ctx, base);
}

void DrawArrowSprite(PPCContext& ctx, uint8_t* base, float cx, float cy, float scale, uint32_t angle_deg) {
  SavedContext guard(ctx);
  const uint32_t sp = (ctx.r1.u32 - 128u) & ~15u;
  ctx.r1.u32 = sp;
  const uint32_t desc = sp + 16u;

  // Match native Stage Select arrow descriptor 0x82C77E64 (36 bytes, sprite 0x00040060).
  // Rotation in sub_823C0FE0 pivots around (x + w*sx/2, y + h*sy/2), so offset by half unrotated scaled size.
  const float x = cx - (st::kArrowSpriteW * scale) * 0.5f;
  const float y = cy - (st::kArrowSpriteH * scale) * 0.5f;

  rex::memory::store_and_swap<uint16_t>(base + desc + 0u, 36u);
  rex::memory::store_and_swap<uint16_t>(base + desc + 2u, 257u);
  rex::memory::store_and_swap<uint32_t>(base + desc + 4u, kArrowRightSpriteId);
  rex::memory::store_and_swap<uint32_t>(base + desc + 8u, 0u);
  StoreFloat(base, desc + 12u, x);
  StoreFloat(base, desc + 16u, y);
  base[desc + 20u] = 0u;
  base[desc + 21u] = 0u;
  base[desc + 22u] = 0u;
  base[desc + 23u] = 0x0Cu;
  StoreFloat(base, desc + 24u, scale);
  StoreFloat(base, desc + 28u, scale);
  rex::memory::store_and_swap<uint32_t>(base + desc + 32u, 0xFFFFFFFFu);

  const uint32_t prev_rot = Be32(base, kSpriteRotDegAddr);
  StoreBe32(base, kSpriteRotDegAddr, angle_deg);
  ctx.r3.u64 = desc;
  sub_823BB470(ctx, base);
  StoreBe32(base, kSpriteRotDegAddr, prev_rot);
}

uint32_t CallSelectMode(PPCContext& ctx, uint8_t* base) {
  SavedContext guard(ctx);
  sub_8253E3C8(ctx, base);
  return ctx.r3.u32;
}

uint32_t CallRosterIndexForPicker(PPCContext& ctx, uint8_t* base, uint32_t picker_side) {
  SavedContext guard(ctx);
  ctx.r3.u64 = picker_side;
  sub_8253EB40(ctx, base);
  return ctx.r3.u32;
}

int PollUpDownDirectionForActivePicker(const uint8_t* base) {
  const uint32_t picker_pad = Be32(base, kPickerPadAddr);
  auto check_pad = [base](uint32_t pad) -> int {
    if (pad >= 4u || base[kPadConnectedAddr + pad] != 1u) return 0;
    const uint32_t slot = base[kPadSlotMapAddr + pad * 8u];
    if (slot >= 4u) return 0;
    const uint32_t held = Be32(base, kPadHeldWordAddr + slot * 0x2Cu);
    const uint32_t edge = Be32(base, kPadEdgeWordAddr + slot * 0x2Cu);
    return st::CleanUpDownDirection(held, edge);
  };
  if (picker_pad == 0xFFFFFFFFu) {
    for (uint32_t pad = 0; pad < 4u; ++pad) {
      if (const int dir = check_pad(pad); dir != 0) return dir;
    }
    return 0;
  }
  return check_pad(picker_pad);
}

// Returns the Story spoof parameters when a Story-mode stage variant is active outside real Story Mode.
// Purely read-only: never writes shared guest globals (DAT_83035CC0/DAT_82FCCC43/DAT_830ACFCD), so
// parallel stage worker threads (sub_825689E8 -> sub_825FFB30) can never race with fight_FighterTask.
bool StageTiersDisabled() noexcept {
  return doa4::np::Online() || doa4::rpo::live::CurrentRoomCrossplay();
}

std::optional<st::StorySpoofParams> ActiveStorySpoof(const uint8_t* base, uint8_t expected_stage) {
  if (!base || StageTiersDisabled()) return std::nullopt;
  if (base[kGameModeAddr] == 3u || base[kRtmActiveAddr] == 1u) return std::nullopt;
  const uint8_t slot = base[kActiveStageIdxAddr];
  if (slot >= 2u || base[kActiveStageSlotsAddr + slot] != expected_stage) return std::nullopt;
  return st::StorySpoofFor(g_story_variant.load(std::memory_order_acquire), expected_stage);
}

st::SelectViewerRole ComputeViewerRole(PPCContext& ctx, uint8_t* base) {
  const bool select_locked = Be32(base, kSelectLockedAddr) != 0u;
  const bool in_online = Be32(base, kSelectOnlineAddr) != 0u;
  if (select_locked) return st::SelectViewerRole::kSpectator;
  if (!in_online) return st::SelectViewerRole::kPicker;

  const bool is_mode3 = (CallSelectMode(ctx, base) == 3u);
  if (is_mode3) return st::SelectViewerRole::kPicker;

  uint64_t local_xuid = 0u;
  const uint32_t mgr = Be32(base, kOnlineMgrPtrAddr);
  if (mgr != 0u && Mapped(mgr + kOnlineMgrLocalXuidOffset, 8u, rex::memory::PageAccess::kReadOnly)) {
    local_xuid = Be64(base, mgr + kOnlineMgrLocalXuidOffset);
  }

  uint64_t picker_xuid = 0u;
  const uint32_t picker_pad = Be32(base, kPickerPadAddr);
  const uint32_t roster_count = Be32(base, kRoomRosterCountAddr);
  if (picker_pad < 4u) {
    const uint32_t picker_idx = CallRosterIndexForPicker(ctx, base, picker_pad);
    if (picker_idx < roster_count && picker_idx < 16u &&
        Mapped(kRoomRosterXuidsAddr + picker_idx * 0xCu, 8u, rex::memory::PageAccess::kReadOnly)) {
      picker_xuid = Be64(base, kRoomRosterXuidsAddr + picker_idx * 0xCu);
    }
  }

  return st::ResolveViewerRole(select_locked, in_online, is_mode3, local_xuid, picker_xuid);
}

void DrawStageTierOverlay(PPCContext& ctx, uint8_t* base, const std::optional<st::TierBadge>& badge,
                          const std::optional<st::ThumbnailArrowLayout>& arrows,
                          const char16_t* native_title_text = nullptr) {
  if (!badge && !arrows && !native_title_text) return;
  SavedContext guard(ctx);
  const float prev_sx = LoadFloat(base, kUiScaleXAddr);
  const float prev_sy = LoadFloat(base, kUiScaleYAddr);
  const uint32_t screen_w = Be32(base, kScreenWidthAddr);
  const uint32_t screen_h = Be32(base, kScreenHeightAddr);

  {
    SavedContext vs(ctx);
    ctx.r3.u64 = 0x500u;  // 1280
    ctx.r4.u64 = 0x2D0u;  // 720
    sub_823BF868(ctx, base);
  }
  StoreFloat(base, kUiScaleXAddr, 1.0f);
  StoreFloat(base, kUiScaleYAddr, 1.0f);

  if (native_title_text) {
    // Fallback text title when Sheet 8 retail-font DOA2U title banner sprites are not installed (or for an
    // online shared-select opponent still viewing Row 0).
    DrawText16(ctx, base, native_title_text, 640.0f, 488.0f, 0xFFFFFFFFu, 0.68f, 560.0f);
  }

  if (badge) {
    constexpr auto& l = st::kTierBadgeLayout;
    constexpr uint32_t kBoxArgb = 0x7828282Eu;
    constexpr uint32_t kTxtArgb = 0xFFFFFFFFu;
    DrawBox(ctx, base, l.cx, l.cy, l.w, l.h, kBoxArgb, 0);
    DrawText16(ctx, base, badge->text, static_cast<float>(l.cx), static_cast<float>(l.cy), kTxtArgb, l.text_scale,
               static_cast<float>(l.w - 28));
  }

  if (arrows) {
    {
      SavedContext rp(ctx);
      sub_82388268(ctx, base);
    }
    const uint8_t prev_layer_bias = base[kSpriteLayerBiasAddr];
    base[kSpriteLayerBiasAddr] = 2u;  // same overlay layer as Stage Select's native Left/Right arrows
    DrawArrowSprite(ctx, base, arrows->cx, arrows->up_y, arrows->sprite_scale, st::kArrowUpDeg);
    DrawArrowSprite(ctx, base, arrows->cx, arrows->down_y, arrows->sprite_scale, st::kArrowDownDeg);
    base[kSpriteLayerBiasAddr] = prev_layer_bias;
  }

  StoreFloat(base, kUiScaleXAddr, prev_sx);
  StoreFloat(base, kUiScaleYAddr, prev_sy);
  {
    SavedContext vs(ctx);
    ctx.r3.u64 = screen_w;
    ctx.r4.u64 = screen_h;
    sub_823BF868(ctx, base);
  }
}

uint32_t CustomSpawnGuestBuf() {
  static const uint32_t addr = [] {
    auto* space = doa4::sdk::GuestSpace();
    return space ? space->SystemHeapAlloc(16u) : 0u;
  }();
  return addr;
}

}  // namespace

// ---- 1. Stage Select Entry Normalization (Offline Change Stage / B-Backout) ----

REX_HOOK_RAW(sub_825379D0) {
  g_preview_ttl.store(0u, std::memory_order_release);
  g_preview_tick.store(0u, std::memory_order_release);
  g_preview_stage.store(0xFFu, std::memory_order_release);
  g_story_variant.store(st::StoryVariant::kNone, std::memory_order_release);
  if (!StageTiersDisabled()) {
    const uint32_t cur = Be32(base, kSelectedStageAddr);
    const uint32_t norm = st::NormalizeForStageList(cur);
    if (norm != cur) {
      StoreBe32(base, kSelectedStageAddr, norm);
    }
  }
  doa4::doa2u_stages::OnStagePageOpen(ctx, base);
  __imp__sub_825379D0(ctx, base);
}

// ---- 2. Stage Select Up/Down Cycling (Runs in Lockstep on Shared Select Fighters) ----

REX_HOOK_RAW(sub_82538A88) {
  const uint32_t scene_obj = ctx.r3.u32;
  const uint32_t prev_cursor = Be32(base, kStageCursorAddr);
  const uint32_t prev_exit = Be32(base, kSelectExitReasonAddr);

  __imp__sub_82538A88(ctx, base);

  if (StageTiersDisabled()) return;
  if (!Mapped(scene_obj + 0x28u, 4u, rex::memory::PageAccess::kReadOnly)) return;

  const uint32_t scene_state = Be32(base, scene_obj + 0x28u);
  const bool select_locked = Be32(base, kSelectLockedAddr) != 0u;
  const uint32_t cur_cursor = Be32(base, kStageCursorAddr);
  const uint32_t cur_exit = Be32(base, kSelectExitReasonAddr);
  if (!st::ShouldProcessTierToggle(select_locked, scene_state, prev_cursor, cur_cursor, prev_exit, cur_exit)) {
    return;
  }

  const uint32_t cur_stage = Be32(base, kSelectedStageAddr);
  if (cur_stage >= 0x100u) return;
  const int dir = PollUpDownDirectionForActivePicker(base);
  if (dir == 0) return;

  if (doa4::doa2u_stages::HandleStageSelectUpDown(ctx, base, dir)) {
    PlaySfx(ctx, base, kSfxMove);
    return;
  }

  const auto next_stage = st::CycleStageVariant(static_cast<uint8_t>(cur_stage), dir);
  if (!next_stage) return;

  StoreBe32(base, kSelectedStageAddr, *next_stage);
  PlaySfx(ctx, base, kSfxMove);
  {
    SavedContext guard(ctx);
    ctx.r3.u64 = kSelectedStageAddr;
    sub_82538E88(ctx, base);
  }
  REXLOG_INFO("[doa4][STAGE-TIERS] cycled stage {:#04x} -> {:#04x} (dir={})", cur_stage, unsigned(*next_stage), dir);
}

// ---- 2b. Stage Select Preview Camera Driver (Runs Every Frame for Pickers, Opponents, Mode-3 Hosts & Spectators) ----

REX_HOOK_RAW(sub_82538D50) {
  const uint32_t scene_obj = ctx.r3.u32;
  __imp__sub_82538D50(ctx, base);

  if (StageTiersDisabled()) return;
  if (!Mapped(scene_obj + 0x28u, 4u, rex::memory::PageAccess::kReadOnly)) {
    g_preview_ttl.store(0u, std::memory_order_release);
    return;
  }

  const uint32_t scene_state = Be32(base, scene_obj + 0x28u);
  const uint32_t cur_exit = Be32(base, kSelectExitReasonAddr);
  if (st::ShouldKeepPreviewCameraActive(scene_state, cur_exit)) {
    g_preview_tick.fetch_add(1u, std::memory_order_relaxed);
    g_preview_ttl.store(8u, std::memory_order_release);
  } else {
    g_preview_ttl.store(0u, std::memory_order_release);
  }
}

// ---- 3. Stage Select Banner Parent Lookup + Role-Aware Native Tier Badge ----

REX_HOOK_RAW(sub_82538438) {
  if (StageTiersDisabled()) {
    __imp__sub_82538438(ctx, base);
    return;
  }

  const uint32_t scene_obj = ctx.r3.u32;
  const uint32_t raw_stage = Be32(base, kSelectedStageAddr);
  uint32_t norm_stage = st::NormalizeForStageList(raw_stage);
  if (norm_stage < 0x100u) {
    const uint8_t s = static_cast<uint8_t>(norm_stage);
    if (doa4::doa2u_stages::IsDoa2uMatchStageId(s)) {
      const uint8_t base_id = doa4::doa2u_stages::BaseDoa2uStageId(s);
      bool found_in_list = false;
      const uint32_t table_ptr = Be32(base, kStageTablePtrAddr);
      const uint32_t table_cnt = Be32(base, kStageTableCountAddr);
      if (table_ptr != 0u && table_cnt > 0u && table_cnt <= 48u &&
          Mapped(table_ptr, table_cnt * 16u, rex::memory::PageAccess::kReadOnly)) {
        for (uint32_t i = 0u; i < table_cnt; ++i) {
          if (base[table_ptr + i * 16u] == base_id && Be32(base, table_ptr + i * 16u + 0xCu) != 0u) {
            found_in_list = true;
            break;
          }
        }
      }
      norm_stage = found_in_list ? base_id : doa4::doa2u_stages::StageSelectBannerProxy(s);
    } else {
      norm_stage = doa4::doa2u_stages::StageSelectBannerProxy(s);
    }
  }
  const bool select_locked = Be32(base, kSelectLockedAddr) != 0u;
  const char16_t* doa2u_title =
      (!select_locked && raw_stage < 0x100u)
          ? doa4::doa2u_stages::StageSelectTitleText(base, static_cast<uint8_t>(raw_stage))
          : nullptr;

  uint32_t title_flags_addr = 0u;
  uint32_t saved_title_flags = 0u;
  if (doa2u_title != nullptr && Mapped(kStageTitleRecPtrAddr, 4u, rex::memory::PageAccess::kReadOnly)) {
    const uint32_t ptr1 = Be32(base, kStageTitleRecPtrAddr);
    if (ptr1 != 0u && Mapped(ptr1, 4u, rex::memory::PageAccess::kReadOnly)) {
      const uint32_t rec = Be32(base, ptr1);
      if (rec != 0u && Mapped(rec + 20u, 4u, rex::memory::PageAccess::kReadWrite)) {
        title_flags_addr = rec + 20u;
        saved_title_flags = Be32(base, title_flags_addr);
        // Clearing flags bit 0x08 (byte +23) makes ui_TryQueueSprite (0x823BB470) return immediately,
        // suppressing the fallback TATAMI / plain RANDOM title sprite cleanly regardless of corner-color flags.
        StoreBe32(base, title_flags_addr, saved_title_flags & ~0x00000008u);
      }
    }
  }

  if (norm_stage != raw_stage) {
    StoreBe32(base, kSelectedStageAddr, norm_stage);
  }
  __imp__sub_82538438(ctx, base);
  if (norm_stage != raw_stage) {
    StoreBe32(base, kSelectedStageAddr, raw_stage);
  }
  if (title_flags_addr != 0u) {
    StoreBe32(base, title_flags_addr, saved_title_flags);
  }

  if (raw_stage < 0x100u) {
    const uint8_t stage_byte = static_cast<uint8_t>(raw_stage);
    const auto role = ComputeViewerRole(ctx, base);
    auto badge = st::BadgeForStage(stage_byte, role);
    if (const char16_t* doa2u_label =
            doa4::doa2u_stages::StageSelectPillLabel(base, stage_byte, role != st::SelectViewerRole::kSpectator)) {
      badge = st::TierBadge{doa2u_label, stage_byte != 0xFFu};
    }
    int32_t blink_frame = 0;
    if (Mapped(scene_obj + 0x30u, 4u, rex::memory::PageAccess::kReadOnly)) {
      blink_frame = static_cast<int32_t>(Be32(base, scene_obj + 0x30u));
    }
    std::optional<st::ThumbnailArrowLayout> arrows;
    if (st::ShouldBlinkArrowsVisible(blink_frame)) {
      const uint8_t arrow_stage =
          doa4::doa2u_stages::StageSelectShowArrows(base, stage_byte) ? uint8_t(0x0Eu) : stage_byte;
      arrows = st::ComputeThumbnailArrows(arrow_stage, role, base[kCarouselVisibleCountAddr],
                                          Be32(base, kCarouselVisibleSlotAddr),
                                          LoadFloat(base, kCarouselStrideXAddr),
                                          LoadFloat(base, kCarouselScrollXAddr));
    }
    DrawStageTierOverlay(ctx, base, badge, arrows, doa2u_title);
  }
}

// ---- 4. Explicit Alternate Pass-Through & Story Variant Random Rolls in stage_PickRandomStage ----

REX_HOOK_RAW(sub_825382A8) {
  if (!StageTiersDisabled()) {
    const uint32_t raw_stage = Be32(base, kSelectedStageAddr);
    const bool mode2_early = (Be32(base, kSelectOnlineAddr) != 0u && CallSelectMode(ctx, base) == 2u);
    if (!mode2_early && raw_stage < 0x100u) {
      const uint8_t stage_byte = static_cast<uint8_t>(raw_stage);
      if (const auto resolved = doa4::doa2u_stages::ResolveStageSelectConfirm(ctx, base, stage_byte)) {
        ctx.r3.u64 = *resolved;
        return;
      }
      if (st::IsAlternateStage(stage_byte)) {
        const uint32_t table_ptr = Be32(base, kStageTablePtrAddr);
        const uint32_t table_cnt = Be32(base, kStageTableCountAddr);
        if (table_ptr != 0u && table_cnt > 0u && table_cnt <= 32u &&
            Mapped(table_ptr, table_cnt * 16u, rex::memory::PageAccess::kReadOnly)) {
          const std::span<const uint8_t> table(base + table_ptr, table_cnt * 16u);
          if (st::StageTableHasEnabledParent(table, stage_byte)) {
            ctx.r3.u64 = raw_stage;
            return;
          }
        }
      }
    }

    __imp__sub_825382A8(ctx, base);

    if (!mode2_early && raw_stage == 0xFFu && ctx.r3.u32 < 0x100u) {
      const uint8_t picked = static_cast<uint8_t>(ctx.r3.u32);
      if (st::HasRandomStoryVariants(picked)) {
        uint32_t rng_val = 0u;
        {
          SavedContext guard(ctx);
          sub_824061A0(ctx, base);
          rng_val = ctx.r3.u32;
        }
        const uint8_t rolled = st::RollStoryVariantOnRandom(picked, rng_val);
        if (rolled != picked) {
          ctx.r3.u64 = rolled;
          REXLOG_INFO("[doa4][STAGE-TIERS] random stage {:#04x} -> Story variant {:#04x}", unsigned(picked),
                      unsigned(rolled));
        }
      }
    }
    return;
  }
  __imp__sub_825382A8(ctx, base);
}

// ---- 4b. Live 3D Stage Select Preview Resolution & Instant Variant Reset ----

REX_HOOK_RAW(sub_8252C2A8) {
  if (doa4::doa2u_stages::OnStagePreview(ctx, base)) {
    ctx.r3.u64 = 0u;
    return;
  }
  if (!StageTiersDisabled() && ctx.r3.u32 < 0x100u) {
    const uint8_t req = static_cast<uint8_t>(ctx.r3.u32);
    const auto new_var = st::StoryVariantForStage(req);
    const uint8_t real = st::RealStageId(req);
    const auto prev_var = g_story_variant.exchange(new_var, std::memory_order_acq_rel);
    ctx.r3.u64 = real;
    if (new_var != prev_var && base[kPreviewCurrentStageAddr] == real && base[kPreviewReadyFlagAddr] == 1u) {
      // Force sub_8252C368 past its same-stage early return so stage_LoadObjectForCurrentSlot
      // re-runs stage reset (825FDBA8/82604538/826CDC28) immediately on the live preview.
      base[kPreviewCurrentStageAddr] = 0xFFu;
    }
  }
  __imp__sub_8252C2A8(ctx, base);
}

// ---- 4c. Match Stage Load Resolution (Offline, Fight Again, Online Fighter & Spectator) ----

REX_HOOK_RAW(sub_823E45F8) {
  doa4::stage_tiers::hooks::ClearStageSelectPreviewCamera();
  doa4::doa2u_stages::OnFightStageLoad(base);  // online too: Tatami is Tatami before a match's stage is asked for
  if (!StageTiersDisabled()) {
    const uint8_t req = base[kLoadStagePrimaryAddr];
    if (req != 0xFFu) {
      const auto variant = st::StoryVariantForStage(req);
      g_story_variant.store(variant, std::memory_order_release);
      const uint8_t real = st::RealStageId(req);
      if (real != req) {
        base[kLoadStagePrimaryAddr] = real;
        REXLOG_INFO("[doa4][STAGE-TIERS] match load resolved Story variant {:#04x} -> stage {:#04x}", unsigned(req),
                    unsigned(real));
      }
    } else if (Be32(base, kSelectOnlineAddr) != 0u) {
      // Spectator mid-match join (sub_823EF9C0) leaves DAT_830ad0bd == 0xFF and loads from DAT_83035cc4;
      // recover any active Story variant from the room's match stage byte DAT_833fc06e.
      const uint8_t slot = base[kActiveStageIdxAddr];
      const uint8_t room_stage = base[kRoomMatchStageAddr] & 0x7Fu;
      if (slot < 2u && st::RealStageId(room_stage) == base[kActiveStageSlotsAddr + slot]) {
        g_story_variant.store(st::StoryVariantForStage(room_stage), std::memory_order_release);
      } else {
        g_story_variant.store(st::StoryVariant::kNone, std::memory_order_release);
      }
    }
  }
  __imp__sub_823E45F8(ctx, base);
}

// ---- 4d. Story Stage Variant Hooks: DOATEC Great Hall (0x0D) ----

REX_HOOK_RAW(sub_826CB9C8) {
  if (!StageTiersDisabled() && base[kRtmActiveAddr] != 1u) {
    const uint8_t slot = base[kActiveStageIdxAddr];
    if (slot < 2u && base[kActiveStageSlotsAddr + slot] == st::kStageGreatHallNormal &&
        g_story_variant.load(std::memory_order_acquire) == st::StoryVariant::kGreatHallBurning) {
      ctx.r3.u64 = 1u;
      return;
    }
  }
  __imp__sub_826CB9C8(ctx, base);
}

#define DOA4_STORY_COPY_HOOK(fn, stage_id)                        \
  REX_HOOK_RAW(fn) {                                              \
    if (const auto spoof = ActiveStorySpoof(base, stage_id)) {    \
      doa4::stage_tiers_copy::CopyOf_##fn(ctx, base, *spoof);     \
      return;                                                     \
    }                                                             \
    __imp__##fn(ctx, base);                                       \
  }

DOA4_STORY_COPY_HOOK(sub_826D4530, st::kStageGreatHallNormal)

// ---- 4e. Story Stage Variant Hooks: Tritower Heliport (0x25) ----

REX_HOOK_RAW(sub_825F9290) {
  if (!StageTiersDisabled() && base[kRtmActiveAddr] != 1u) {
    const uint8_t slot = base[kActiveStageIdxAddr];
    if (slot < 2u && base[kActiveStageSlotsAddr + slot] == st::kStageHeliportNormal) {
      const auto variant = g_story_variant.load(std::memory_order_acquire);
      if (variant == st::StoryVariant::kHeliportProgressive || variant == st::StoryVariant::kHeliportInferno) {
        ctx.r3.u64 = 1u;
        return;
      }
    }
  }
  __imp__sub_825F9290(ctx, base);
}

DOA4_STORY_COPY_HOOK(sub_825F9400, st::kStageHeliportNormal)
DOA4_STORY_COPY_HOOK(sub_825F9518, st::kStageHeliportNormal)
DOA4_STORY_COPY_HOOK(sub_82606F18, st::kStageHeliportNormal)
DOA4_STORY_COPY_HOOK(sub_825F4410, st::kStageHeliportNormal)
DOA4_STORY_COPY_HOOK(sub_825FDBA8, st::kStageHeliportNormal)
DOA4_STORY_COPY_HOOK(sub_825FF0A8, st::kStageHeliportNormal)

REX_HOOK_RAW(sub_825FFB30) {
  const uint32_t pass = ctx.r4.u32;
  if (const auto spoof = ActiveStorySpoof(base, st::kStageHeliportNormal)) {
    doa4::stage_tiers_copy::CopyOf_sub_825FFB30(ctx, base, *spoof);
  } else {
    __imp__sub_825FFB30(ctx, base);
  }
  doa4::heliport_danger::hooks::OnWorkerPassDone(pass);
}

DOA4_STORY_COPY_HOOK(sub_82600288, st::kStageHeliportNormal)
DOA4_STORY_COPY_HOOK(sub_82604538, st::kStageHeliportNormal)
DOA4_STORY_COPY_HOOK(sub_826051C0, st::kStageHeliportNormal)
DOA4_STORY_COPY_HOOK(sub_826056A8, st::kStageHeliportNormal)
DOA4_STORY_COPY_HOOK(sub_82606440, st::kStageHeliportNormal)

#undef DOA4_STORY_COPY_HOOK

// ---- 5. Sparring Reset Lower-Tier Preservation (Retail Upper->Drop->Reset Untouched) ----

REX_HOOK_RAW(sub_8272FC68) {
  if (!StageTiersDisabled()) {
    doa4::doa2u_stages::OnSparringReset(ctx, base);
    const uint8_t slot = base[kActiveStageIdxAddr];
    if (slot < 2u) {
      const uint8_t match_start = base[kMatchChosenStageAddr];
      const uint8_t active_stage = base[kActiveStageSlotsAddr + slot];
      if (st::ShouldKeepLowerTierOnSparringReset(match_start, active_stage)) {
        const uint32_t alt_res_addr = kStageResStateAddr + static_cast<uint32_t>(slot ^ 1u) * 0xCu;
        const uint8_t saved = base[alt_res_addr];
        base[alt_res_addr] = 0xFFu;
        __imp__sub_8272FC68(ctx, base);
        base[alt_res_addr] = saved;
        return;
      }
    }
  }
  __imp__sub_8272FC68(ctx, base);
}

// ---- 6. Optional Deterministic Lower-Tier Spawn & Preview Camera Overrides ----

REX_HOOK_RAW(sub_823E20E0) {
  if (!StageTiersDisabled()) {
    const uint8_t slot = base[kActiveStageIdxAddr];
    if (slot < 2u) {
      const uint8_t active_stage = base[kActiveStageSlotsAddr + slot];
      if (const auto sp = st::CustomLowerTierSpawn(active_stage)) {
        if (const uint32_t buf = CustomSpawnGuestBuf(); buf != 0u) {
          StoreFloat(base, buf + 0u, sp->x);
          StoreFloat(base, buf + 4u, sp->z);
          StoreFloat(base, buf + 8u, sp->yaw);
          StoreFloat(base, buf + 12u, sp->dist);
          ctx.r3.u64 = buf;
        }
      } else if (doa4::doa2u_stages::IsCustomStageActive(base)) {
        if (const uint32_t buf = CustomSpawnGuestBuf(); buf != 0u) {
          // Center custom DOA2U stages deterministically at (0, 0) instead of Tatami's randomized spawn points
          const uint32_t src = (ctx.r3.u32 != 0u) ? ctx.r3.u32 : 0x82C657A4u;
          const float orig_dist = rex::memory::load_and_swap<float>(base + src + 12u);
          const float dist = (orig_dist > 1.0f && orig_dist < 8.0f) ? orig_dist : 2.6f;
          StoreFloat(base, buf + 0u, 0.0f);
          StoreFloat(base, buf + 4u, 0.0f);
          rex::memory::store_and_swap<uint32_t>(base + buf + 8u, 0u);
          StoreFloat(base, buf + 12u, dist);
          ctx.r3.u64 = buf;
        }
      }
    }
  }
  __imp__sub_823E20E0(ctx, base);
}

REX_HOOK_RAW(sub_8231F140) {
  if (!StageTiersDisabled() && ctx.r3.u32 < 0x100u) {
    const uint8_t stage_id = static_cast<uint8_t>(ctx.r3.u32);
    g_preview_stage.store(stage_id, std::memory_order_release);
    g_preview_tick.store(0u, std::memory_order_release);
    if (const auto cam = st::CustomLowerTierPreviewCamera(stage_id)) {
      ctx.r3.u64 = static_cast<uint16_t>(*cam);
      return;
    }
  }
  __imp__sub_8231F140(ctx, base);
}

namespace doa4::stage_tiers::hooks {

void ClearStageSelectPreviewCamera() {
  g_preview_ttl.store(0u, std::memory_order_release);
  g_preview_stage.store(0xFFu, std::memory_order_release);
}

void ApplyStageSelectPreviewCamera(uint8_t* base, uint32_t view_ptr) {
  if (!base || StageTiersDisabled()) return;
  uint32_t ttl = g_preview_ttl.load(std::memory_order_acquire);
  if (ttl == 0u) return;

  const uint8_t active_idx = base[kActiveViewIndexAddr];
  if (active_idx >= kCameraCount) return;
  const uint32_t active_view = kCameraBase + static_cast<uint32_t>(active_idx) * kCameraStride;
  if (view_ptr != active_view || base[view_ptr + kCameraActiveOffset] == 0u) return;

  while (ttl > 0u && !g_preview_ttl.compare_exchange_weak(ttl, ttl - 1u, std::memory_order_acq_rel)) {
  }
  if (ttl == 0u) return;

  const uint8_t active_stage = g_preview_stage.load(std::memory_order_acquire);
  const uint8_t camera_mode = base[kCameraModeAddr];
  if (camera_mode == 2u) {
    float c_eye[3] = {}, c_tgt[3] = {}, c_fov = 0.68f;
    const uint32_t tick = g_preview_tick.load(std::memory_order_acquire);
    if (doa4::doa2u_stages::ComputeCustomPreviewCamera(base, tick, c_eye, c_tgt, c_fov)) {
      StoreFloat(base, view_ptr + kCameraEyeOffset, c_eye[0]);
      StoreFloat(base, view_ptr + kCameraEyeOffset + 4u, c_eye[1]);
      StoreFloat(base, view_ptr + kCameraEyeOffset + 8u, c_eye[2]);
      StoreFloat(base, view_ptr + kCameraTargetOffset, c_tgt[0]);
      StoreFloat(base, view_ptr + kCameraTargetOffset + 4u, c_tgt[1]);
      StoreFloat(base, view_ptr + kCameraTargetOffset + 8u, c_tgt[2]);
      StoreFloat(base, view_ptr + kCameraFovOffset, c_fov);
      StoreFloat(base, view_ptr + kCameraRollOffset, 0.0f);
      return;
    }
  }
  if (!st::ShouldApplyLowerTierPreviewCamera(ttl, camera_mode, active_stage)) return;

  const uint32_t tick = g_preview_tick.load(std::memory_order_acquire);
  const auto pose = st::ComputeLowerTierPreviewPose(active_stage, tick);
  if (!pose) return;

  StoreFloat(base, view_ptr + kCameraEyeOffset, pose->eye[0]);
  StoreFloat(base, view_ptr + kCameraEyeOffset + 4u, pose->eye[1]);
  StoreFloat(base, view_ptr + kCameraEyeOffset + 8u, pose->eye[2]);
  StoreFloat(base, view_ptr + kCameraTargetOffset, pose->target[0]);
  StoreFloat(base, view_ptr + kCameraTargetOffset + 4u, pose->target[1]);
  StoreFloat(base, view_ptr + kCameraTargetOffset + 8u, pose->target[2]);
  StoreFloat(base, view_ptr + kCameraFovOffset, pose->fov_rad);
  StoreFloat(base, view_ptr + kCameraRollOffset, pose->roll_rad);
}

}  // namespace doa4::stage_tiers::hooks
