// Guest hooks and shared helpers for server-authoritative GP grades, Zack Cash,
// Zack Shop purchases, playtime milestones, profile hydration/migration, and
// customization equip synchronization.
#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

#include "rpo_economy.h"

struct PPCContext;

namespace doa4::rpo::economy_hooks {

inline constexpr size_t kProfileCostumeUnlocksSize = 0x17;  // DAT_830f5228 + 0x4E4A
inline constexpr size_t kSaveCostumeUnlocksSize = 0x20;     // DAT_83035cc8 + 0x3FC2

// Snapshot captured immediately before running local Zack Shop or Milestone code
// so any server refusal or timeout can roll back every mutated guest field cleanly.
struct ShopPurchaseSnapshot {
  bool valid = false;
  uint32_t profile = 0;
  economy::PurchaseSnapshot purchase;
  std::array<uint8_t, kProfileCostumeUnlocksSize> costume_profile{};
  bool has_costume_save = false;
  uint32_t save_slot = 0;
  std::array<uint8_t, kSaveCostumeUnlocksSize> costume_save{};
  uint64_t milestone_sec = 0;
  uint32_t hud_cash = 0;
  uint32_t hud_timer = 0;
  bool is_free_starter = false;
  uint64_t cost = 0;
};

// Big-endian guest RAM accessors.
uint8_t LoadU8(uint8_t* base, uint32_t addr);
uint16_t LoadU16(uint8_t* base, uint32_t addr);
uint32_t LoadU32(uint8_t* base, uint32_t addr);
uint64_t LoadU64(uint8_t* base, uint32_t addr);
void StoreU32(uint8_t* base, uint32_t addr, uint32_t val);
void StoreU64(uint8_t* base, uint32_t addr, uint64_t val);

// Guest UI & profile helpers shared with rpo_promo_hooks.cpp.
void TriggerProfileSave(PPCContext& ctx, uint8_t* base);
void WriteNikkiText(uint8_t* base, std::string_view text);
void ShowNativeModal(PPCContext& ctx, uint8_t* base, std::string_view text);
void CloseNativeModal(PPCContext& ctx, uint8_t* base);
bool PollButtonA(PPCContext& ctx, uint8_t* base);

// Resets cached hook state (active match tracker, last synced equip, modal flags).
void ResetHookState();

// Submits one-time local->server migration during pre-menu DOA ONLINE entry (sub_824A6BC8)
// without mutating DAT_830f5228 or triggering an async profile save (Function_824A8250 runs
// Function_8230C910 right after sub_824A6BC8, which reloads ups.dat and aborts any in-flight save).
// Also marks online entry so MaybeSyncEconomyLifecycle re-hydrates after Function_8230C910 finishes.
void MaybeSubmitEconomyMigrationOnEntry(uint8_t* base);

// Runs authoritative economy migration, profile hydration, and pending match settlement drain.
// Safe after Function_824A8250 has completed online profile load (e.g. sub_824A7E50 / Zack Shop / match end).
void MaybeSyncEconomyLifecycle(PPCContext& ctx, uint8_t* base);

// Captures pre-purchase/pre-milestone profile & UI state (queries item price via sub_824C4248
// when query_item_cost is true and DAT_830fe3d0 != 1).
ShopPurchaseSnapshot BeginShopSnapshot(PPCContext& ctx, uint8_t* base, bool query_item_cost);

// Restores all profile, costume-table, and HUD cash fields captured in snap.
void RestoreShopSnapshot(uint8_t* base, const ShopPurchaseSnapshot& snap);

// Completes Stage 2 of a free promo fallback lobby pick via SyncCompletePromoLobby.
// On success hydrates/saves and returns true; on refusal/timeout rolls back, shows modal notice, returns false.
bool FinishFallbackLobbyPick(PPCContext& ctx, uint8_t* base, const ShopPurchaseSnapshot& snap,
                             std::string_view promo_id);

// Validates a normal Zack Shop buy or fresh-profile free starter lobby pick via SyncEconomyBuy.
// Rolls back and displays a native modal error notice if refused or timed out.
void FinishShopBuy(PPCContext& ctx, uint8_t* base, const ShopPurchaseSnapshot& snap);

}  // namespace doa4::rpo::economy_hooks
