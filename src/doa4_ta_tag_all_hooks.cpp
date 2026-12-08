// Guest hooks & native DOA4 UI for Time Attack (Tag) — All Stages mode.
// See docs/superpowers/specs/2026-12-08-time-attack-tag-all-stages-design.md.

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

#include "doa4_sdk.h"
#include "doa4_ta_tag_all.h"
#include "net/np_session.h"

#if defined(_MSC_VER) || defined(__SSE__)
#include <xmmintrin.h>
#endif

extern "C" {
// Menu lifecycle & Page 1 (Single Battle / Tag Battle)
REX_EXTERN(__imp__sub_8252DAB8);
REX_EXTERN(__imp__sub_8252E4B8);
REX_EXTERN(__imp__sub_8252E560);
REX_EXTERN(__imp__sub_8252E690);
REX_EXTERN(__imp__sub_8252F9B0);
REX_EXTERN(__imp__sub_82536E38);

// Time Attack Tag stage pool, multi-tier stage audio protection, & local save PB write
REX_EXTERN(__imp__sub_823F5D50);
REX_EXTERN(__imp__sub_823E4F68);
REX_EXTERN(__imp__sub_823DAE10);
REX_EXTERN(__imp__sub_823F51F0);
REX_EXTERN(__imp__sub_82401210);

// World Ranking & shared ranking header/pill drawing
REX_EXTERN(__imp__sub_824A88D8);
REX_EXTERN(__imp__sub_824A87E0);
REX_EXTERN(__imp__sub_824A92A8);
REX_EXTERN(__imp__sub_824A9868);
REX_EXTERN(__imp__sub_823C52F8);
REX_EXTERN(__imp__sub_823C2EA8);
}

namespace {

namespace ta = doa4::ta_tag_all;

// Guest addresses verified against re/decomp and generated/default.
constexpr uint32_t kMenuMainIdAddr = 0x831037ACu;         // 1 = Time Attack
constexpr uint32_t kSubMenuCursorAddr = 0x831037A8u;      // 0 = Single Battle, 1 = Tag Battle
constexpr uint32_t kSubMenuRingAddr = 0x83103818u;        // Page 1 2-item cursor ring
constexpr uint32_t kPadConnectedAddr = 0x830B8C84u;       // 4 bytes: 1 = connected
constexpr uint32_t kPadSlotMapAddr = 0x82E76354u;         // stride 8: byte +0 = slot index (0..3)
constexpr uint32_t kPadEdgeWordAddr = 0x830366E8u;        // stride 0x2C: confirm 0x110, cancel 0x220
constexpr uint32_t kActiveModeAddr = 0x83035CC0u;         // 4 = Time Attack
constexpr uint32_t kTagFlagAddr = 0x8303683Au;            // 0 = Single, 1 = Tag
constexpr uint32_t kRetailTagStagePoolAddr = 0x82C650DCu; // {0x14, 0x24, 0x25, 0xFF}
constexpr uint32_t kStageTierTableAddr = 0x82C59D9Cu;     // 0x33-byte upper->lower stage tier map
constexpr uint32_t kActiveStageSlotsAddr = 0x83035CC4u;   // active stage IDs per tier slot [0..1]
constexpr uint32_t kActiveStageIdxAddr = 0x82FCC967u;     // active tier slot index (0 or 1)
constexpr uint32_t kSoundSlot6KindAddr = 0x830ADD70u;     // Sound Slot 6 kind (3 = stage bank)
constexpr uint32_t kSoundSlot6IdAddr = 0x830ADD74u;       // Sound Slot 6 loaded stage ID (u16 BE)

constexpr uint32_t kOnlineMgrPtrAddr = 0x82E6EC10u;       // +0x111C = active pad index
constexpr uint32_t kOnlineMgrPadOffset = 0x111Cu;
constexpr uint32_t kButtonDescYAddr = 0x821B7450u;        // Y button descriptor for sub_824A6388
constexpr uint32_t kWorldRankRingPtrAddr = 0x82E74794u;   // written to this+0x14 on B exit
constexpr uint32_t kWorldRankCatOffset = 0x7F0u;          // 4 = Time Attack (Tag)
constexpr uint32_t kWorldRankExitOffset = 0x14u;

constexpr uint32_t kRankDisplayKindAddr = 0x830AA6E8u;    // 2 = Time Attack
constexpr uint32_t kRankCategoryAddr = 0x830AA6F4u;       // 4 = Time Attack (Tag)
constexpr uint32_t kRankSubtabAddr = 0x830AA910u;         // 0=Normal, 1=Hard, 2=Very Hard, 3=Easy

constexpr uint32_t kScreenWidthAddr = 0x8357D0D0u;
constexpr uint32_t kScreenHeightAddr = 0x8357D0D4u;
constexpr uint32_t kUiScaleXAddr = 0x82C68CECu;
constexpr uint32_t kUiScaleYAddr = 0x82C68CF0u;

constexpr uint32_t kSfxMove = 9u;
constexpr uint32_t kSfxConfirm = 0x3Cu;
constexpr uint32_t kSfxCancel = 5u;

// Main UI-thread prompt state.
ta::PromptState g_prompt;
thread_local bool t_intercept_ta_tag = false;
thread_local bool t_in_ta_tag_stage_pick = false;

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

void StoreBe32(uint8_t* base, uint32_t addr, uint32_t val) {
  rex::memory::store_and_swap<uint32_t>(base + addr, val);
}

void StoreFloat(uint8_t* base, uint32_t addr, float val) {
  uint32_t bits = 0;
  std::memcpy(&bits, &val, sizeof(bits));
  rex::memory::store_and_swap<uint32_t>(base + addr, bits);
}

float LoadFloat(const uint8_t* base, uint32_t addr) {
  const uint32_t bits = rex::memory::load_and_swap<uint32_t>(base + addr);
  float val = 0.0f;
  std::memcpy(&val, &bits, sizeof(val));
  return val;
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
        csr(_mm_getcsr())
#endif
  {
  }
  ~SavedContext() {
    ctx = saved;
#if defined(_MSC_VER) || defined(__SSE__)
    _mm_setcsr(csr);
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

bool PollPadDir(PPCContext& ctx, uint8_t* base, void (*fn)(PPCContext&, uint8_t*), uint32_t slot) {
  SavedContext guard(ctx);
  ctx.r3.u64 = slot;
  fn(ctx, base);
  return (ctx.r3.u32 & 0xFFu) != 0u;
}

bool PollOnlineButton(PPCContext& ctx, uint8_t* base, uint32_t desc_addr, uint32_t pad_idx) {
  SavedContext guard(ctx);
  ctx.r3.u64 = desc_addr;
  ctx.r4.u64 = pad_idx;
  sub_824A6388(ctx, base);
  return (ctx.r3.u32 & 0xFFu) != 0u;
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
  while (text[len] != u'\0' && len < 120) ++len;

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
  base[desc + 20u] = align;   // 0x50 = horiz center | vert center
  base[desc + 21u] = layer;   // 0 = modal overlay layer (matches sub_823B2EF0)
  base[desc + 22u] = 0x21u;   // font 0 / standard flags
  base[desc + 23u] = 0x31u;   // visible | fit to max_width | shadow/outline (matches sub_823B2EF0)
  StoreFloat(base, desc + 24u, max_width);
  StoreFloat(base, desc + 28u, scale);
  StoreFloat(base, desc + 32u, scale);

  ctx.r3.u64 = desc;
  ctx.r4.u64 = 0u;
  sub_823BB568(ctx, base);
}

// Persistent guest copy of the 16-stage 0xFF-terminated pool.
uint32_t AllStagesPoolGuestAddr() {
  static const uint32_t addr = [] {
    auto* space = doa4::sdk::GuestSpace();
    const uint32_t b = space ? space->SystemHeapAlloc(32) : 0u;
    if (!b) return 0u;
    uint8_t* host = space->TranslateVirtual<uint8_t*>(b);
    std::memset(host, 0xFF, 32);
    std::memcpy(host, ta::kAllStagesPool.data(), ta::kAllStagesPool.size());
    return b;
  }();
  return addr;
}

// Persistent UTF-16BE guest strings for the 4 "(All)" difficulty pill labels.
uint32_t AllStagesPillGuestAddr(uint32_t subtab) {
  if (subtab >= 4u) return 0u;
  static const std::array<uint32_t, 4> addrs = [] {
    std::array<uint32_t, 4> out{};
    auto* space = doa4::sdk::GuestSpace();
    if (!space) return out;
    for (uint32_t i = 0; i < 4u; ++i) {
      const char16_t* s = ta::AllStagesDifficultyLabel(i);
      if (!s) continue;
      size_t len = 0;
      while (s[len] != u'\0') ++len;
      const uint32_t b = space->SystemHeapAlloc(uint32_t((len + 1) * 2));
      if (!b) continue;
      uint8_t* host = space->TranslateVirtual<uint8_t*>(b);
      for (size_t c = 0; c <= len; ++c) {
        rex::memory::store_and_swap<uint16_t>(host + c * 2, uint16_t(s[c]));
      }
      out[i] = b;
    }
    return out;
  }();
  return addrs[subtab];
}

void DrawStageModePrompt(PPCContext& ctx, uint8_t* base) {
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

  constexpr auto& l = ta::kStageModePromptLayout;
  const float cx = float(l.outer_cx);

  // Native DOA4 9-slice modal backdrop (sub_823DF010 has a 12 px border inset on all 4 sides).
  DrawBox(ctx, base, l.outer_cx, l.outer_cy, l.outer_w, l.outer_h, 0xB828282Eu, 0);
  // Active row highlight plate (sized with generous vertical clearance inside its 12 px top/bottom borders).
  const int16_t active_y = (g_prompt.cursor == 0u) ? l.row0_cy : l.row1_cy;
  DrawBox(ctx, base, l.outer_cx, active_y, l.row_box_w, l.row_box_h, 0x705882B8u, 0);
  // Smaller '>' cursor positioned cleanly inside the active row's highlight box border.
  DrawText16(ctx, base, u">", l.cursor_x, float(active_y), 0xFFFFFFFFu, l.cursor_scale, 40.0f);

  // Title header.
  DrawText16(ctx, base, u"TIME ATTACK (TAG) - STAGE MODE", cx, l.title_y, 0xFFD8E4F0u, l.title_scale, l.title_max_w);

  // Row 0: Retail Stages.
  const bool retail_sel = (g_prompt.cursor == 0u);
  DrawText16(ctx, base, u"RETAIL STAGES", cx, float(l.row0_cy) + l.row_title_dy,
             retail_sel ? 0xFFFFFFFFu : 0x98B0B8C2u, l.row_title_scale, l.row_text_max_w);
  DrawText16(ctx, base, u"3 Retail Tag Stages  -  Retail Leaderboard", cx, float(l.row0_cy) + l.row_sub_dy,
             retail_sel ? 0xFFE0ECF8u : 0x7898A2ACu, l.row_sub_scale, l.row_text_max_w);

  // Row 1: All Stages.
  const bool all_sel = (g_prompt.cursor == 1u);
  DrawText16(ctx, base, u"ALL STAGES", cx, float(l.row1_cy) + l.row_title_dy,
             all_sel ? 0xFFFFFFFFu : 0x98B0B8C2u, l.row_title_scale, l.row_text_max_w);
  DrawText16(ctx, base, u"All 16 Playable Stages  -  All Stages Leaderboard", cx, float(l.row1_cy) + l.row_sub_dy,
             all_sel ? 0xFFE0ECF8u : 0x7898A2ACu, l.row_sub_scale, l.row_text_max_w);

  // Native Xbox button glyph footer.
  DrawText16(ctx, base, u"@A  Confirm      @B  Cancel", cx, l.footer_y, 0xFFE8EEF5u, l.footer_scale, l.footer_max_w);

  StoreFloat(base, kUiScaleXAddr, prev_sx);
  StoreFloat(base, kUiScaleYAddr, prev_sy);
  {
    SavedContext vs(ctx);
    ctx.r3.u64 = screen_w;
    ctx.r4.u64 = screen_h;
    sub_823BF868(ctx, base);
  }
}

bool HandleWorldRankingY(PPCContext& ctx, uint8_t* base) {
  const uint32_t obj = ctx.r3.u32;
  if (!Mapped(obj + kWorldRankCatOffset, 4, rex::memory::PageAccess::kReadOnly)) return false;
  if (Be32(base, obj + kWorldRankCatOffset) != 4u) return false;
  const uint32_t mgr = Be32(base, kOnlineMgrPtrAddr);
  if (!mgr || !Mapped(mgr + kOnlineMgrPadOffset, 4, rex::memory::PageAccess::kReadOnly)) return false;
  const uint32_t pad_idx = Be32(base, mgr + kOnlineMgrPadOffset);
  if (!PollOnlineButton(ctx, base, kButtonDescYAddr, pad_idx)) return false;
  if (!ta::ToggleWorldRankingAllStages()) return false;

  REXLOG_INFO("[doa4][TA-TAG-ALL] World Ranking toggled -> {}",
              ta::WorldRankingAllStages() ? "All Stages" : "Retail");
  PlaySfx(ctx, base, kSfxMove);
  {
    SavedContext guard(ctx);
    ctx.r3.u64 = obj;
    sub_824A9EE8(ctx, base);
  }
  {
    SavedContext guard(ctx);
    ctx.r3.u64 = obj;
    sub_824A6218(ctx, base);
  }
  return true;
}

}  // namespace

// ---- 1. Offline Menu Lifecycle & Time Attack (Tag) Prompt ----

REX_HOOK_RAW(sub_8252DAB8) {
  g_prompt.Close();
  ta::OnMainMenuEnter();
  __imp__sub_8252DAB8(ctx, base);
}

REX_HOOK_RAW(sub_8252E4B8) {
  g_prompt.Close();
  ta::OnSubMenuEnter();
  __imp__sub_8252E4B8(ctx, base);
}

REX_HOOK_RAW(sub_8252E690) {
  ta::OnSubMenuCommit(Be32(base, kSubMenuCursorAddr) != 0u);
  __imp__sub_8252E690(ctx, base);
}

REX_HOOK_RAW(sub_8252E560) {
  if (doa4::np::Active()) {
    __imp__sub_8252E560(ctx, base);
    return;
  }

  if (g_prompt.open) {
    {
      SavedContext guard(ctx);
      ctx.r3.u64 = kSubMenuRingAddr;
      sub_8252CA10(ctx, base);
    }
    bool up = false, down = false, confirm = false, cancel = false;
    for (uint32_t pad = 0; pad < 4u; ++pad) {
      if (base[kPadConnectedAddr + pad] != 1u) continue;
      const uint32_t slot = base[kPadSlotMapAddr + pad * 8u];
      if (slot >= 4u) continue;
      up = up || PollPadDir(ctx, base, sub_824A4628, slot);
      down = down || PollPadDir(ctx, base, sub_824A4670, slot);
      const uint32_t edge = Be32(base, kPadEdgeWordAddr + slot * 0x2Cu);
      confirm = confirm || ((edge & 0x110u) != 0u);
      cancel = cancel || ((edge & 0x220u) != 0u);
    }
    switch (g_prompt.Step(up, down, confirm, cancel)) {
      case ta::PromptAction::kMoved:
        PlaySfx(ctx, base, kSfxMove);
        break;
      case ta::PromptAction::kCancel:
        PlaySfx(ctx, base, kSfxCancel);
        break;
      case ta::PromptAction::kConfirmRetail:
      case ta::PromptAction::kConfirmAllStages: {
        const bool all_stages = (g_prompt.cursor == 1u);
        ta::OnPromptConfirmed(all_stages);
        REXLOG_INFO("[doa4][TA-TAG-ALL] Time Attack (Tag) stage mode confirmed: {}",
                    all_stages ? "All Stages (16)" : "Retail (3)");
        PlaySfx(ctx, base, kSfxConfirm);
        SavedContext guard(ctx);
        ctx.r3.u64 = 4u;  // Page 4: Character Select
        __imp__sub_82536E38(ctx, base);
        break;
      }
      case ta::PromptAction::kNone:
        break;
    }
    ctx.r3.u64 = 1u;
    return;
  }

  // Intercept confirming Tag Battle (cursor 1) inside Time Attack (main menu id 1).
  t_intercept_ta_tag = (Be32(base, kMenuMainIdAddr) == 1u && Be32(base, kSubMenuCursorAddr) == 1u);
  __imp__sub_8252E560(ctx, base);
  t_intercept_ta_tag = false;
}

REX_HOOK_RAW(sub_82536E38) {
  if (t_intercept_ta_tag && ctx.r3.u32 == 4u) {
    t_intercept_ta_tag = false;
    g_prompt.Open();
    return;
  }
  __imp__sub_82536E38(ctx, base);
}

REX_HOOK_RAW(sub_8252F9B0) {
  __imp__sub_8252F9B0(ctx, base);
  if (!doa4::np::Active() && g_prompt.open) {
    DrawStageModePrompt(ctx, base);
  }
}

// ---- 2. 16-Stage Pool Swap & Local Save PB Isolation ----

REX_HOOK_RAW(sub_823F5D50) {
  const bool active = !doa4::np::Active() && ta::AllStagesRunActive() && base[kActiveModeAddr] == 4u &&
                      base[kTagFlagAddr] != 0u;
  t_in_ta_tag_stage_pick = active;
  __imp__sub_823F5D50(ctx, base);
  t_in_ta_tag_stage_pick = false;
}

REX_HOOK_RAW(sub_823E4F68) {
  if (t_in_ta_tag_stage_pick && ctx.r3.u32 == kRetailTagStagePoolAddr) {
    if (const uint32_t pool = AllStagesPoolGuestAddr(); pool != 0u) {
      ctx.r3.u64 = pool;
      REXLOG_INFO("[doa4][TA-TAG-ALL] swapped Time Attack Tag stage pool -> 16 stages @{:08X}", pool);
    }
  }
  __imp__sub_823E4F68(ctx, base);
}

REX_HOOK_RAW(sub_823DAE10) {
  if (!doa4::np::Active() && ta::AllStagesRunActive() && base[kActiveModeAddr] == 4u && base[kTagFlagAddr] != 0u) {
    const uint32_t ranks_ptr = ctx.r3.u32;
    const uint32_t status_ptr = ctx.r4.u32;
    if (Mapped(ranks_ptr, 24u, rex::memory::PageAccess::kReadWrite) &&
        Mapped(status_ptr, 4u, rex::memory::PageAccess::kReadWrite)) {
      for (uint32_t i = 0; i < 6u; ++i) StoreBe32(base, ranks_ptr + i * 4u, 0x000000FFu);
      StoreBe32(base, status_ptr, 2u);  // normal non-record Tag status (matches 823DAE10.c:38-43)
      ctx.r3.u64 = 0u;
      REXLOG_INFO("[doa4][TA-TAG-ALL] skipped retail local-save PB write");
      return;
    }
  }
  __imp__sub_823DAE10(ctx, base);
}

// Preload lower-tier stage assets on multi-tier stages in Time Attack (Tag) All Stages
// instead of jumping straight to next-round preload (which retail only skipped in Single Battle).
REX_HOOK_RAW(sub_823F51F0) {
  if (!doa4::np::Active() && ta::AllStagesRunActive() && base[kActiveModeAddr] == 4u && base[kTagFlagAddr] != 0u) {
    const uint8_t tier_idx = base[kActiveStageIdxAddr];
    if (tier_idx < 2u) {
      const uint8_t active_stage = base[kActiveStageSlotsAddr + tier_idx];
      const std::span<const int8_t> tier_table(reinterpret_cast<const int8_t*>(base + kStageTierTableAddr),
                                               ta::kStageTierTableSize);
      if (const auto lower = ta::LowerTierStage(tier_table, active_stage)) {
        SavedContext guard(ctx);
        ctx.r3.u64 = *lower;
        ctx.r4.u64 = 0x1Eu;
        sub_82401AB0(ctx, base);
        return;
      }
    }
  }
  __imp__sub_823F51F0(ctx, base);
}

// Protect Sound Slot 6 from eviction when fighters fall to a lower tier (e.g. 0x0E->0x16, 0x0F->0x1D, 0x10->0x1E)
// whose shared stage sound bank is loaded under the upper-tier stage ID.
REX_HOOK_RAW(sub_82401210) {
  if (!doa4::np::Active() && ta::AllStagesRunActive() && base[kActiveModeAddr] == 4u && base[kTagFlagAddr] != 0u &&
      base[kSoundSlot6KindAddr] == 3u) {
    const uint16_t slot6_id = rex::memory::load_and_swap<uint16_t>(base + kSoundSlot6IdAddr);
    const uint8_t tier_idx = base[kActiveStageIdxAddr];
    if (slot6_id <= 0xFFu && tier_idx < 2u) {
      const uint8_t active_stage = base[kActiveStageSlotsAddr + tier_idx];
      const std::span<const int8_t> tier_table(reinterpret_cast<const int8_t*>(base + kStageTierTableAddr),
                                               ta::kStageTierTableSize);
      if (ta::SameStageAudioGroup(tier_table, active_stage, static_cast<uint8_t>(slot6_id))) {
        ctx.r3.u64 = 1u;
        return;
      }
    }
  }
  __imp__sub_82401210(ctx, base);
}

// ---- 3. World Ranking (Y Toggle) & Post-Run Screen S Labels ----

REX_HOOK_RAW(sub_824A88D8) {
  const uint32_t param = ctx.r3.u32;
  if (Mapped(param + 0x24u, 4u, rex::memory::PageAccess::kReadOnly)) {
    ta::OnWorldRankingEnter(Be32(base, param + 0x24u));
  }
  __imp__sub_824A88D8(ctx, base);
}

REX_HOOK_RAW(sub_824A87E0) {
  ta::OnWorldRankingExit();
  __imp__sub_824A87E0(ctx, base);
}

REX_HOOK_RAW(sub_824A92A8) {
  const uint32_t obj = ctx.r3.u32;
  if (!doa4::np::Active() && HandleWorldRankingY(ctx, base)) return;
  __imp__sub_824A92A8(ctx, base);
  if (Mapped(obj + kWorldRankExitOffset, 4u, rex::memory::PageAccess::kReadOnly) &&
      Be32(base, obj + kWorldRankExitOffset) == kWorldRankRingPtrAddr) {
    ta::OnWorldRankingExit();
  }
}

REX_HOOK_RAW(sub_824A9868) {
  const uint32_t obj = ctx.r3.u32;
  if (!doa4::np::Active() && HandleWorldRankingY(ctx, base)) return;
  __imp__sub_824A9868(ctx, base);
  if (Mapped(obj + kWorldRankExitOffset, 4u, rex::memory::PageAccess::kReadOnly) &&
      Be32(base, obj + kWorldRankExitOffset) == kWorldRankRingPtrAddr) {
    ta::OnWorldRankingExit();
  }
}

REX_HOOK_RAW(sub_823C52F8) {
  if (!doa4::np::Active() && Be32(base, kRankDisplayKindAddr) == 2u && Be32(base, kRankCategoryAddr) == 4u &&
      ta::ShouldShowAllStagesLabel()) {
    const uint32_t subtab = Be32(base, kRankSubtabAddr);
    if (const uint32_t label_addr = AllStagesPillGuestAddr(subtab); label_addr != 0u) {
      ctx.r3.u64 = label_addr;
    }
  }
  __imp__sub_823C52F8(ctx, base);
}

REX_HOOK_RAW(sub_823C2EA8) {
  __imp__sub_823C2EA8(ctx, base);
  if (doa4::np::Active() || !ta::InWorldRanking()) return;
  if (Be32(base, kRankDisplayKindAddr) != 2u || Be32(base, kRankCategoryAddr) != 4u) return;

  SavedContext guard(ctx);
  const float prev_sx = LoadFloat(base, kUiScaleXAddr);
  const float prev_sy = LoadFloat(base, kUiScaleYAddr);
  const uint32_t screen_w = Be32(base, kScreenWidthAddr);
  const uint32_t screen_h = Be32(base, kScreenHeightAddr);

  {
    SavedContext vs(ctx);
    ctx.r3.u64 = 0x500u;
    ctx.r4.u64 = 0x2D0u;
    sub_823BF868(ctx, base);
  }
  StoreFloat(base, kUiScaleXAddr, 1.0f);
  StoreFloat(base, kUiScaleYAddr, 1.0f);

  // Subtle DOA4 pill sitting cleanly to the right of the native difficulty pill (x=[87.1, 442.7], y=[87.0, 138.0]).
  constexpr auto& pill = ta::kWorldRankingTogglePill;
  DrawBox(ctx, base, pill.cx, pill.cy, pill.w, pill.h, 0x80333333u, 0);
  DrawText16(ctx, base, ta::WorldRankingToggleHint(ta::WorldRankingAllStages()), float(pill.cx), float(pill.cy),
             0xFFE8EEF5u, 0.72f, float(pill.w - 16));

  StoreFloat(base, kUiScaleXAddr, prev_sx);
  StoreFloat(base, kUiScaleYAddr, prev_sy);
  {
    SavedContext vs(ctx);
    ctx.r3.u64 = screen_w;
    ctx.r4.u64 = screen_h;
    sub_823BF868(ctx, base);
  }
}
