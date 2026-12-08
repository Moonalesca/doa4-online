// Guest hooks for DOA ONLINE server promos, online Zack Cash scaling, Nikki Winter Wonderland / free fallback
// lobby pick, and daily Zack Shop reroll persistence.
//
// All hooks are guarded by doa4::rpo::live::Online() so offline play is 100% untouched.
//
// Verified game-memory recon (read-only inspection of re/decomp, generated/default, and xex/DOA4/avt.afs[9]):
//
// 1. Winter Wonderland lobby bit index (DAT_830f5228 + 0x2CA0, bits 1..10):
//    Parsed avt.afs[9] (off=0x187000, sz=0x35670 -> DAT_830364ec) using Function_8249A248's section-4 table
//    (sec4_off=0x35338, count=11):
//      0: Zack Shop, 1: Flower Garden, 2: Under the Sea, 3: Candyland, 4: Jungle, 5: Japanese House,
//      6: Fancy Palace, 7: Outer Space, 8: Winter Wonderland, 9: Halloween, 10: Above the Clouds.
//    Verified: Winter Wonderland is lobby_id = 8 (bit mask 1u << 8 = 0x100u in *(u32*)(DAT_830f5228 + 0x2CA0)).
//    Cross-checked against item_ApplyRewardByKind (sub_824C3AF8 case 3) and item_InitShopScreenState (sub_824C0548).
//
// 2. Profile save-dirty mechanism:
//    DAT_830f5228 = DAT_83035cc8 + 0x40B0 (the online/shop sub-struct inside the active user's 0x108F8-byte save
//    profile buffer at &DAT_831a90d8 + DAT_831a4f30 * 0x10900).
//    sub_8230E930(user_slot = *(u32*)0x831A4F30) updates playtime, deduplicates and enqueues (user_slot | 0x10)
//    into the 8-slot async save ring buffer 0x8320C6E0 (FUN_8230dc70), and sets DAT_82fe04fc = 1 so
//    save_UpdateUserSlots (sub_8230DCD8) flushes the profile to disk asynchronously on the next tick.
//    It is non-blocking, idempotent, and safe if no profile is loaded (checks (&DAT_831b99d4)[slot * 0x10900]).
//
// 3. Daily Zack Shop reroll persistence (sub_824C0D18):
//    Zack Shop exit (sub_824BFB60 case 6) unconditionally calls sub_8230E930(DAT_831a4f30) on clean exit even
//    without a purchase, but sub_824C0D18 itself does not enqueue a save on reroll. Hooking sub_824C0D18 to
//    snapshot profile + 0x4D08..0x4D0E (year/month/day shorts) and call sub_8230E930(DAT_831a4f30) when changed
//    ensures immediate persistence even if the player exits abnormally while inside the shop.
//
// 4. Nikki's dialogue (DAT_8341f790) & DAT_830fe3d0 == 1 flow:
//    - sub_824EF888 (called from sub_824E9858 inside sub_824C0548) initializes Nikki's dialogue block at 0x8341F758:
//      +0x00 (0x8341F758) = copy of DAT_830fe3d0 (written by sub_824E9858!),
//      +0x34 (0x8341F78C) = message ID (0x3D3 initial greeting),
//      +0x38 (0x8341F790) = UTF-16BE string buffer, 0x200 bytes (256 UTF-16 code units -> max 255 chars + NUL),
//      +0x238 (0x8341F990) = text color (0xFF000000 black),
//      +0x23C (0x8341F994) = reveal timer (0x16).
//    - For kFreeFallbackPick: setting DAT_830fe3d0 = 1 and DAT_8341f758 = 1 (when DAT_830fe3d0 == 0) routes
//      sub_824E9ED0 directly to Tab 3 (Lobbies), sub_824EC208 skips cash deduction and unlocks the chosen lobby,
//      and sub_824E9BC0 exits cleanly via State 2 -> sub_824BFB60 case 6 (which saves).
//    - In sub_824EA010, DAT_830fe3d0 == 1 normally cycles 3 "first-time" tutorial lines (0x3DC/0x3DD/0x3DE);
//      during our active kFreeFallbackPick, once the player presses a button on our custom greeting (step 1 -> 2),
//      we skip straight to the lobby picker (return 2) while preserving our custom Nikki text in DAT_8341f790.
//    - Normal first-time starter lobby pick (owned_mask == 0) gets kDeferStarter, leaving all shop hooks untouched.
//
// 5. Safe guest UTF-16BE buffer for sub_823B2578:
//    Verified in generated/default/dead_or_alive_4_recomp.132.cpp:2438: sub_823B2578 immediately copies r6
//    (message) via wcscpy_2 (sub_82A00AB0) into static 0x831A5998 (0x200 bytes -> max 255 chars + NUL) and r7
//    (button prompt) into static 0x831A5C98 (0x100 bytes). Carving a temporary 16-byte-aligned 1024-byte frame
//    off the guest stack (ctx.r1.u32), formatting the native localized A-only prompt via sub_823B2D58(btn, 'A',
//    0x12D), and calling sub_823B2578(1, 10, -1, msg, btn, 0) mirrors sub_824A6BC8's own stack-frame pattern.

#include "rpo_promo_hooks.h"

#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>
#include <string_view>

#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "generated/default/dead_or_alive_4_funcs.h"
#include "rpo_live.h"
#include "rpo_promos.h"

extern "C" {
REX_EXTERN(__imp__sub_823EA018);
REX_EXTERN(__imp__sub_824A6BC8);
REX_EXTERN(__imp__sub_824C0548);
REX_EXTERN(__imp__sub_824C0D18);
REX_EXTERN(__imp__sub_824E9ED0);
REX_EXTERN(__imp__sub_824EA010);
REX_EXTERN(__imp__sub_824EC100);
REX_EXTERN(__imp__sub_824EC208);
}

namespace {

// Guest addresses verified against re/decomp and generated/default.
constexpr uint32_t kProfilePtrAddr = 0x830F5228u;        // DAT_830f5228
constexpr uint32_t kProfileCashOff = 0x4EC8u;            // u64 Zack Cash balance
constexpr uint32_t kProfileLobbiesOff = 0x2CA0u;         // u32 owned lobby bitmask (bits 1..10)
constexpr uint32_t kProfileDailyDateOff = 0x4D08u;       // 3x u16 (year, month, day) = 6 bytes

constexpr uint32_t kActiveUserSlotAddr = 0x831A4F30u;    // DAT_831a4f30 (arg to sub_8230E930)

// Online Zack Cash earn (sub_823EA018).
constexpr uint32_t kCashPendingFlagAddr = 0x831A5FA0u;   // DAT_831a5fa0
constexpr uint32_t kOnlinePointsNewAddr = 0x833FDC28u;   // DAT_833fdc28 (NEVER modified)
constexpr uint32_t kOnlinePointsOldAddr = 0x830AD1D0u;   // DAT_830ad1d0
constexpr uint32_t kCashEarnedDisplayAddr = 0x8303DB44u; // DAT_8303db44

// DOA Online entry pop-up (sub_824A6BC8).
constexpr uint32_t kOnlinePhaseAddr = 0x833FDB40u;       // DAT_833fdb40
constexpr uint32_t kSaveNeededAddr = 0x833FE288u;        // DAT_833fe288
constexpr uint32_t kSaveAvailAddr = 0x830ADB04u;         // DAT_830adb04
constexpr uint32_t kMgrPtrAddr = 0x82E6EC10u;            // PTR_DAT_82e6ec10
constexpr uint32_t kMgrPadOff = 0x111Cu;                 // primary pad index
constexpr uint32_t kBtnDescA = 0x821B7458u;              // A-button descriptor for sub_824A6388
constexpr uint32_t kGlyphButtonA = 0x41u;                // 'A' glyph for sub_823B2D58
constexpr uint32_t kLabelIdOk = 0x12Du;                  // localized OK/Confirm string ID
constexpr size_t kMaxPopupChars = 255u;                  // 0x831A5998..0x831A5B98 = 512 bytes (256 u16)

// Zack Shop state & Nikki dialogue (sub_824C0548 / sub_824E9ED0 / sub_824EA010 / sub_824EC100 / sub_824EC208).
constexpr uint32_t kShopModeAddr = 0x830FE3D0u;          // DAT_830fe3d0 (0=normal, 1=free lobby pick)
constexpr uint32_t kShopModeCopyAddr = 0x8341F758u;      // DAT_8341f758 (copy written by sub_824E9858)
constexpr uint32_t kNikkiMsgIdAddr = 0x8341F78Cu;        // DAT_8341f78c
constexpr uint32_t kNikkiTextAddr = 0x8341F790u;         // DAT_8341f790 (UTF-16BE, 0x200 bytes)
constexpr uint32_t kNikkiColorAddr = 0x8341F990u;        // DAT_8341f990
constexpr uint32_t kNikkiTimerAddr = 0x8341F994u;        // DAT_8341f994
constexpr uint32_t kNikkiIntroTimerAddr = 0x8341F9A0u;   // DAT_8341f9a0
constexpr uint32_t kNikkiIntroFlagAddr = 0x8341F9A4u;    // DAT_8341f9a4
constexpr size_t kMaxNikkiChars = 255u;                  // 0x8341F990 - 0x8341F790 = 512 bytes (256 u16)

struct ActivePopup {
  bool open = false;
  std::string promo_id;
  uint32_t zack_cash = 0;
};

struct ShopPromoHookState {
  std::string nikki_greeting;
  std::string nikki_page2;
  std::string fallback_promo_id;
};

std::pair<std::string, std::string> SplitNikkiPages(std::string_view text) {
  const size_t sep = text.find("\n\n");
  if (sep == std::string_view::npos) {
    return {std::string(text), {}};
  }
  return {std::string(text.substr(0, sep)), std::string(text.substr(sep + 2))};
}

std::mutex g_mu;
ActivePopup g_popup;
ShopPromoHookState g_shop;

uint32_t LoadU32(uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

uint64_t LoadU64(uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint64_t>(base + addr);
}

void StoreU32(uint8_t* base, uint32_t addr, uint32_t val) {
  rex::memory::store_and_swap<uint32_t>(base + addr, val);
}

void StoreU64(uint8_t* base, uint32_t addr, uint64_t val) {
  rex::memory::store_and_swap<uint64_t>(base + addr, val);
}

void TriggerProfileSave(PPCContext& ctx, uint8_t* base) {
  const uint32_t user_slot = LoadU32(base, kActiveUserSlotAddr);
  const uint32_t host_csr = ctx.fpscr.GetCSR();
  PPCContext saved = ctx;
  ctx.r3.u64 = user_slot;
  sub_8230E930(ctx, base);
  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
}

void WriteNikkiText(uint8_t* base, std::string_view text) {
  const auto u16 = doa4::rpo::promos::Utf8ToUtf16Be(text, kMaxNikkiChars);
  std::memcpy(base + kNikkiTextAddr, u16.data(), u16.size() * sizeof(uint16_t));
  StoreU32(base, kNikkiTimerAddr, 0x16u);
  StoreU32(base, kNikkiColorAddr, 0xFF000000u);
}

void ShowPromoPopupModal(PPCContext& ctx, uint8_t* base, std::string_view popup_text) {
  const auto u16 = doa4::rpo::promos::Utf8ToUtf16Be(popup_text, kMaxPopupChars);
  const uint32_t host_csr = ctx.fpscr.GetCSR();
  PPCContext saved = ctx;

  // Carve a 16-byte-aligned temporary frame off the guest stack. sub_823B2578 immediately
  // copies both strings via wcscpy_2 into static buffers 0x831A5998 and 0x831A5C98.
  const uint32_t frame = (ctx.r1.u32 - 1024u) & ~15u;
  StoreU32(base, frame, ctx.r1.u32);
  ctx.r1.u32 = frame;

  const uint32_t msg_addr = frame + 128u;  // 512 bytes
  const uint32_t btn_addr = frame + 640u;  // 256 bytes
  std::memcpy(base + msg_addr, u16.data(), u16.size() * sizeof(uint16_t));
  std::memset(base + btn_addr, 0, 256u);

  // Format native localized A-only button prompt string into btn_addr.
  ctx.r3.u64 = btn_addr;
  ctx.r4.u64 = kGlyphButtonA;
  ctx.r5.u64 = kLabelIdOk;
  ctx.lr = 0;
  sub_823B2D58(ctx, base);

  // Open native modal dialog: sub_823B2578(1, 10, -1, msg_addr, btn_addr, 0).
  ctx.r3.u64 = 1u;
  ctx.r4.u64 = 10u;
  ctx.r5.s64 = -1;
  ctx.r6.u64 = msg_addr;
  ctx.r7.u64 = btn_addr;
  ctx.r8.u64 = 0u;
  ctx.lr = 0;
  sub_823B2578(ctx, base);

  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
}

bool PollButtonA(PPCContext& ctx, uint8_t* base) {
  const uint32_t mgr = LoadU32(base, kMgrPtrAddr);
  const uint32_t pad_idx = (mgr != 0u) ? LoadU32(base, mgr + kMgrPadOff) : 0u;
  const uint32_t host_csr = ctx.fpscr.GetCSR();
  PPCContext saved = ctx;
  ctx.r3.u64 = kBtnDescA;
  ctx.r4.u64 = pad_idx;
  ctx.lr = 0;
  sub_824A6388(ctx, base);
  const bool pressed = (ctx.r3.u32 & 0xFFu) != 0u;
  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
  return pressed;
}

void ClosePopupModal(PPCContext& ctx, uint8_t* base) {
  const uint32_t host_csr = ctx.fpscr.GetCSR();
  PPCContext saved = ctx;
  ctx.r3.u64 = 0u;
  ctx.lr = 0;
  sub_823B29B8(ctx, base);
  ctx = saved;
  ctx.fpscr.SetCSR(host_csr);
}

}  // namespace

namespace doa4::rpo::promos {

void ResetHookState() {
  std::lock_guard<std::mutex> lock(g_mu);
  g_popup = {};
  g_shop = {};
}

}  // namespace doa4::rpo::promos

// 1. Online Zack Cash scaling (sub_823EA018).
// Mirrors FUN_823ea018 while scaling positive earnings by live::ZackCashPct(). Never modifies DAT_833fdc28.
REX_HOOK_RAW(sub_823EA018) {
  if (!doa4::rpo::live::Online()) {
    __imp__sub_823EA018(ctx, base);
    return;
  }
  if (LoadU32(base, kCashPendingFlagAddr) == 0u) {
    return;
  }
  const uint64_t new_pts = LoadU64(base, kOnlinePointsNewAddr);
  const uint64_t old_pts = LoadU64(base, kOnlinePointsOldAddr);
  const int32_t base_delta = static_cast<int32_t>(static_cast<uint32_t>(new_pts - old_pts));
  StoreU32(base, kCashPendingFlagAddr, 0u);

  const uint16_t pct = doa4::rpo::live::ZackCashPct();
  const uint32_t boosted = doa4::rpo::promos::ScaleOnlineCash(base_delta, pct);
  if (boosted > 0u) {
    const uint32_t profile = LoadU32(base, kProfilePtrAddr);
    if (profile != 0u) {
      const uint64_t cur = LoadU64(base, profile + kProfileCashOff);
      StoreU64(base, profile + kProfileCashOff, doa4::rpo::promos::AddZackCashClamped(cur, boosted));
    }
  }
  const int32_t display_delta = (base_delta > 0) ? static_cast<int32_t>(boosted) : base_delta;
  StoreU32(base, kCashEarnedDisplayAddr, static_cast<uint32_t>(display_delta));
}

// 2. DOA Online entry pop-up (sub_824A6BC8).
REX_HOOK_RAW(sub_824A6BC8) {
  if (!doa4::rpo::live::Online()) {
    {
      std::lock_guard<std::mutex> lock(g_mu);
      g_popup = {};
    }
    __imp__sub_824A6BC8(ctx, base);
    return;
  }

  const uint32_t phase = LoadU32(base, kOnlinePhaseAddr);
  const uint32_t save_needed = LoadU32(base, kSaveNeededAddr);
  const uint32_t save_avail = LoadU32(base, kSaveAvailAddr);
  if (phase != 4u || save_needed > save_avail) {
    {
      std::lock_guard<std::mutex> lock(g_mu);
      g_popup = {};
    }
    __imp__sub_824A6BC8(ctx, base);
    return;
  }

  bool is_open = false;
  {
    std::lock_guard<std::mutex> lock(g_mu);
    is_open = g_popup.open;
  }

  if (!is_open) {
    if (LoadU32(base, kProfilePtrAddr) == 0u) {
      __imp__sub_824A6BC8(ctx, base);
      return;
    }
    const auto promo = doa4::rpo::live::NextPendingPromoPopup();
    if (!promo) {
      __imp__sub_824A6BC8(ctx, base);
      return;
    }
    ShowPromoPopupModal(ctx, base, promo->popup_text);
    {
      std::lock_guard<std::mutex> lock(g_mu);
      g_popup.open = true;
      g_popup.promo_id = promo->id;
      g_popup.zack_cash = promo->zack_cash;
    }
    return;
  }

  if (PollButtonA(ctx, base)) {
    ClosePopupModal(ctx, base);
    std::string claimed_id;
    uint32_t grant_cash = 0;
    {
      std::lock_guard<std::mutex> lock(g_mu);
      claimed_id = std::move(g_popup.promo_id);
      grant_cash = g_popup.zack_cash;
      g_popup = {};
    }
    const uint32_t profile = LoadU32(base, kProfilePtrAddr);
    if (grant_cash > 0u) {
      if (profile == 0u) {
        return;
      }
      const uint64_t cur = LoadU64(base, profile + kProfileCashOff);
      StoreU64(base, profile + kProfileCashOff, doa4::rpo::promos::AddZackCashClamped(cur, grant_cash));
      TriggerProfileSave(ctx, base);
    }
    if (!claimed_id.empty()) {
      doa4::rpo::live::CompletePromoPopup(claimed_id);
    }
  }
}

// 3a. Zack Shop entry (sub_824C0548).
REX_HOOK_RAW(sub_824C0548) {
  {
    std::lock_guard<std::mutex> lock(g_mu);
    g_shop = {};
  }
  __imp__sub_824C0548(ctx, base);

  if (!doa4::rpo::live::Online()) {
    return;
  }
  const uint32_t profile = LoadU32(base, kProfilePtrAddr);
  if (profile == 0u) {
    return;
  }
  const uint32_t owned_mask = LoadU32(base, profile + kProfileLobbiesOff);
  const auto dec = doa4::rpo::live::DecideShopPromo(owned_mask);

  using doa4::rpo::promos::ShopAction;
  switch (dec.action) {
    case ShopAction::kGrantLobby: {
      // Only grant and show Nikki's greeting if the shop is in normal mode (0); defer if a milestone
      // gift (2) or starter pick (1) is already active on this visit.
      if (LoadU32(base, kShopModeAddr) == 0u) {
        if (dec.lobby_id >= 1u && dec.lobby_id <= 10u) {
          StoreU32(base, profile + kProfileLobbiesOff, owned_mask | (1u << dec.lobby_id));
          TriggerProfileSave(ctx, base);
        }
        if (!dec.nikki_text.empty()) {
          {
            std::lock_guard<std::mutex> lock(g_mu);
            g_shop.nikki_greeting = dec.nikki_text;
          }
          WriteNikkiText(base, dec.nikki_text);
        }
        doa4::rpo::live::CompletePromoLobby(dec.promo_id);
      }
      break;
    }
    case ShopAction::kFreeFallbackPick: {
      // Only enter free-pick mode if the shop is in normal mode (0); defer if a milestone gift (2) or
      // starter pick (1) is already active on this visit.
      if (LoadU32(base, kShopModeAddr) == 0u) {
        StoreU32(base, kShopModeAddr, 1u);
        StoreU32(base, kShopModeCopyAddr, 1u);
        auto [page1, page2] = SplitNikkiPages(dec.nikki_text);
        {
          std::lock_guard<std::mutex> lock(g_mu);
          g_shop.fallback_promo_id = dec.promo_id;
          g_shop.nikki_greeting = page1;
          g_shop.nikki_page2 = page2;
        }
        if (!page1.empty()) {
          WriteNikkiText(base, page1);
        }
      }
      break;
    }
    case ShopAction::kSilentClaimAllOwned: {
      doa4::rpo::live::CompletePromoLobby(dec.promo_id);
      break;
    }
    case ShopAction::kDeferStarter:
    case ShopAction::kNone:
      break;
  }
}

// 3b. Zack Shop State 0 entry (sub_824E9ED0): inject custom Nikki greeting on shop open.
REX_HOOK_RAW(sub_824E9ED0) {
  __imp__sub_824E9ED0(ctx, base);
  if (!doa4::rpo::live::Online()) {
    return;
  }
  std::string greeting;
  bool is_fallback = false;
  {
    std::lock_guard<std::mutex> lock(g_mu);
    greeting = g_shop.nikki_greeting;
    is_fallback = !g_shop.fallback_promo_id.empty();
    if (!is_fallback) {
      g_shop.nikki_greeting.clear();
    }
  }
  if (!greeting.empty()) {
    WriteNikkiText(base, greeting);
    if (!is_fallback) {
      // Prevent sub_824EBB38 from immediately overwriting our greeting with default 0x3D4.
      StoreU32(base, kNikkiMsgIdAddr, 0x3D4u);
    }
  }
}

// 3c. Zack Shop State 0 update (sub_824EA010): during active kFreeFallbackPick, skip the 3-page
// "first-time shop" tutorial (0x3DC/0x3DD/0x3DE) after the player dismisses our custom greeting.
REX_HOOK_RAW(sub_824EA010) {
  if (!doa4::rpo::live::Online()) {
    __imp__sub_824EA010(ctx, base);
    return;
  }
  std::string page1;
  std::string page2;
  bool is_fallback = false;
  {
    std::lock_guard<std::mutex> lock(g_mu);
    is_fallback = !g_shop.fallback_promo_id.empty();
    if (is_fallback) {
      page1 = g_shop.nikki_greeting;
      page2 = g_shop.nikki_page2;
    }
  }
  if (!is_fallback || LoadU32(base, kShopModeAddr) != 1u) {
    __imp__sub_824EA010(ctx, base);
    return;
  }

  const uint32_t obj = ctx.r3.u32;
  const uint32_t step_before = (obj != 0u) ? LoadU32(base, obj + 0x18u) : 0u;
  __imp__sub_824EA010(ctx, base);

  if (obj != 0u) {
    const uint32_t step_after = LoadU32(base, obj + 0x18u);
    if (step_before == 1u && step_after == 2u) {
      if (!page2.empty()) {
        // Two-page fallback greeting: show page 2 with the native (A) prompt before entering the picker.
        WriteNikkiText(base, page2);
        StoreU32(base, kNikkiMsgIdAddr, 0x3DCu);
      } else {
        if (!page1.empty()) {
          WriteNikkiText(base, page1);
        }
        StoreU32(base, kNikkiMsgIdAddr, 0x3DEu);
        StoreU32(base, kNikkiIntroTimerAddr, 0x1Eu);
        rex::memory::store<uint8_t>(base + kNikkiIntroFlagAddr, 0u);
        StoreU32(base, obj + 0x18u, 4u);
        ctx.r3.u64 = 2u;  // transition directly to State 1 (lobby picker)
      }
    } else if (step_before == 2u && step_after == 3u && !page2.empty()) {
      WriteNikkiText(base, page2);
      StoreU32(base, kNikkiMsgIdAddr, 0x3DEu);
      StoreU32(base, kNikkiIntroTimerAddr, 0x1Eu);
      rex::memory::store<uint8_t>(base + kNikkiIntroFlagAddr, 0u);
      StoreU32(base, obj + 0x18u, 4u);
      ctx.r3.u64 = 2u;  // transition directly to State 1 (lobby picker)
    }
  }
}

// 3d. Zack Shop prompt return timer (sub_824EC100): keep custom Nikki fallback text if player cancels
// a lobby confirmation and stays in the free lobby picker.
REX_HOOK_RAW(sub_824EC100) {
  __imp__sub_824EC100(ctx, base);
  if (!doa4::rpo::live::Online() || ctx.r3.u32 != 2u) {
    return;
  }
  std::string greeting;
  {
    std::lock_guard<std::mutex> lock(g_mu);
    if (!g_shop.fallback_promo_id.empty()) {
      greeting = g_shop.nikki_page2.empty() ? g_shop.nikki_greeting : g_shop.nikki_page2;
    }
  }
  if (!greeting.empty()) {
    WriteNikkiText(base, greeting);
  }
}

// 3e. Zack Shop purchase execution (sub_824EC208): claim Stage 2 ONLY when a free fallback lobby is actually picked.
REX_HOOK_RAW(sub_824EC208) {
  __imp__sub_824EC208(ctx, base);
  if (!doa4::rpo::live::Online()) {
    return;
  }
  std::string claimed_id;
  {
    std::lock_guard<std::mutex> lock(g_mu);
    if (!g_shop.fallback_promo_id.empty()) {
      claimed_id = std::move(g_shop.fallback_promo_id);
      g_shop.fallback_promo_id.clear();
      g_shop.nikki_greeting.clear();
      g_shop.nikki_page2.clear();
    }
  }
  if (!claimed_id.empty()) {
    TriggerProfileSave(ctx, base);
    doa4::rpo::live::CompletePromoLobby(claimed_id);
  }
}

// 4. Daily Zack Shop reroll persistence (sub_824C0D18): immediately enqueue a profile save when the
// daily selection date (profile + 0x4D08..0x4D0E) changes so the reroll persists even on abnormal exit.
REX_HOOK_RAW(sub_824C0D18) {
  if (!doa4::rpo::live::Online()) {
    __imp__sub_824C0D18(ctx, base);
    return;
  }
  const uint32_t profile_before = LoadU32(base, kProfilePtrAddr);
  uint8_t date_before[6]{};
  if (profile_before != 0u) {
    std::memcpy(date_before, base + profile_before + kProfileDailyDateOff, sizeof(date_before));
  }

  __imp__sub_824C0D18(ctx, base);

  const uint32_t profile_after = LoadU32(base, kProfilePtrAddr);
  if (profile_after != 0u &&
      std::memcmp(date_before, base + profile_after + kProfileDailyDateOff, sizeof(date_before)) != 0) {
    TriggerProfileSave(ctx, base);
  }
}
