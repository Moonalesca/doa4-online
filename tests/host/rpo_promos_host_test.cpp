// Host test for the pure server-promos state machine and helpers (src/retail/rpo_promos.h, rpo_promos.cpp).
// Built and run by run_rpo_promos_test.bat. Pure: no file, no socket, no thread, no SDK headers.

#include "../../src/retail/rpo_promos.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace pm = doa4::rpo::promos;
namespace wire = doa4::rpo::wire;

static void Constants() {
  CHECK(pm::kMaxZackCash == 999999999ull);
  CHECK(pm::kAllLobbiesMask == 0x7FEu);
}

static void ScaleOnlineCashRows() {
  CHECK(pm::ScaleOnlineCash(100, 150) == 150u);
  CHECK(pm::ScaleOnlineCash(101, 150) == 151u);  // integer floor: 151.5 -> 151
  CHECK(pm::ScaleOnlineCash(100, 200) == 200u);
  CHECK(pm::ScaleOnlineCash(100, 100) == 100u);
  CHECK(pm::ScaleOnlineCash(0, 150) == 0u);
  CHECK(pm::ScaleOnlineCash(-50, 150) == 0u);
  CHECK(pm::ScaleOnlineCash(std::numeric_limits<int32_t>::min(), 200) == 0u);

  // Defensive clamping of zack_cash_pct to [100, 1000]
  CHECK(pm::ScaleOnlineCash(100, 0) == 100u);
  CHECK(pm::ScaleOnlineCash(100, 50) == 100u);
  CHECK(pm::ScaleOnlineCash(100, 1500) == 1000u);
  CHECK(pm::ScaleOnlineCash(100, 65535) == 1000u);

  // Overflow clamp to kMaxZackCash (999,999,999)
  CHECK(pm::ScaleOnlineCash(200000000, 1000) == 999999999u);
  CHECK(pm::ScaleOnlineCash(std::numeric_limits<int32_t>::max(), 1000) == 999999999u);
  CHECK(pm::ScaleOnlineCash(std::numeric_limits<int32_t>::max(), 100) == 999999999u);
}

static void AddZackCashClampedRows() {
  CHECK(pm::AddZackCashClamped(0, 0) == 0ull);
  CHECK(pm::AddZackCashClamped(5000, 2500) == 7500ull);
  CHECK(pm::AddZackCashClamped(999995000ull, 10000u) == 999999999ull);
  CHECK(pm::AddZackCashClamped(999999999ull, 0u) == 999999999ull);
  CHECK(pm::AddZackCashClamped(999999999ull, 1u) == 999999999ull);
  CHECK(pm::AddZackCashClamped(std::numeric_limits<uint64_t>::max(), 1u) == 999999999ull);
  CHECK(pm::AddZackCashClamped(std::numeric_limits<uint64_t>::max(), std::numeric_limits<uint32_t>::max()) ==
        999999999ull);
}

static wire::PromoItem MakePromo(std::string id, uint8_t flags, uint8_t lobby_id, uint32_t zack_cash = 0,
                                 std::string popup = "Popup", std::string grant = "Grant text",
                                 std::string pick = "Pick text") {
  wire::PromoItem item;
  item.id = std::move(id);
  item.flags = flags;
  item.zack_cash = zack_cash;
  item.lobby_id = lobby_id;
  item.popup_text = std::move(popup);
  item.nikki_grant_text = std::move(grant);
  item.nikki_pick_text = std::move(pick);
  return item;
}

static void PromoStateLifecycle() {
  pm::PromoState st;
  CHECK(st.zack_cash_pct() == 100u);
  CHECK(!st.NextPendingPopup().has_value());
  CHECK(st.DecideShopAction(1u << 1).action == pm::ShopAction::kNone);

  // ApplyServerPromos clamps zack_cash_pct into [100, 1000]
  wire::Promos low;
  low.zack_cash_pct = 50;
  st.ApplyServerPromos(low);
  CHECK(st.zack_cash_pct() == 100u);

  wire::Promos high;
  high.zack_cash_pct = 2500;
  st.ApplyServerPromos(high);
  CHECK(st.zack_cash_pct() == 1000u);

  // Popup ordering & MarkPopupClaimed
  wire::Promos msg;
  msg.zack_cash_pct = 200;
  msg.items.push_back(MakePromo("p1", wire::kPromoFlagPopupPending | wire::kPromoFlagLobbyPending, 3, 5000,
                                "First popup", "Grant 3", "Pick another"));
  msg.items.push_back(MakePromo("p2", wire::kPromoFlagPopupPending, 0, 1000, "Second popup", "", ""));
  st.ApplyServerPromos(msg);
  CHECK(st.zack_cash_pct() == 200u);

  auto pop1 = st.NextPendingPopup();
  CHECK(pop1.has_value() && pop1->id == "p1" && pop1->popup_text == "First popup");

  st.MarkPopupClaimed("p1");
  auto pop2 = st.NextPendingPopup();
  CHECK(pop2.has_value() && pop2->id == "p2" && pop2->popup_text == "Second popup");

  st.MarkPopupClaimed("p2");
  CHECK(!st.NextPendingPopup().has_value());

  // Reset clears everything and restores 100%
  st.Reset();
  CHECK(st.zack_cash_pct() == 100u);
  CHECK(!st.NextPendingPopup().has_value());
  CHECK(st.DecideShopAction(1u << 1).action == pm::ShopAction::kNone);
}

static void LocallyClaimedSurvivesReconnectSnapshot() {
  pm::PromoState st;
  wire::Promos snap;
  snap.zack_cash_pct = 150;
  snap.items.push_back(MakePromo("holiday-2026",
                                 wire::kPromoFlagPopupPending | wire::kPromoFlagLobbyPending,
                                 8, 50000, "Happy Holidays!", "Welcome!", "Pick!"));
  st.ApplyServerPromos(snap);
  CHECK(st.NextPendingPopup().has_value());

  // Claim Stage 1 locally; a subsequent reconnect snapshot with both flags still set must not re-arm the popup.
  st.MarkPopupClaimed("holiday-2026");
  st.ApplyServerPromos(snap);
  CHECK(!st.NextPendingPopup().has_value());
  auto d1 = st.DecideShopAction(1u << 1);
  CHECK(d1.action == pm::ShopAction::kGrantLobby && d1.promo_id == "holiday-2026" && d1.lobby_id == 8u);

  // Claim Stage 2 locally; a subsequent reconnect snapshot with both flags still set must not re-arm either stage.
  st.MarkLobbyClaimed("holiday-2026");
  st.ApplyServerPromos(snap);
  CHECK(!st.NextPendingPopup().has_value());
  CHECK(st.DecideShopAction(1u << 1).action == pm::ShopAction::kNone);

  // Reset() clears the session claim memory so a fresh sign-in / new session starts clean.
  st.Reset();
  st.ApplyServerPromos(snap);
  CHECK(st.NextPendingPopup().has_value() && st.NextPendingPopup()->id == "holiday-2026");
}

static void DecideShopActionRows() {
  // 1. Ignores promo when popup_pending is still true
  {
    pm::PromoState st;
    wire::Promos msg;
    msg.items.push_back(MakePromo("p1", wire::kPromoFlagPopupPending | wire::kPromoFlagLobbyPending, 5, 0, "Pop",
                                  "Grant 5", "Pick 5"));
    st.ApplyServerPromos(msg);
    CHECK(st.DecideShopAction(1u << 1).action == pm::ShopAction::kNone);

    // Once popup is claimed, shop action becomes active
    st.MarkPopupClaimed("p1");
    auto d = st.DecideShopAction(1u << 1);
    CHECK(d.action == pm::ShopAction::kGrantLobby);
    CHECK(d.promo_id == "p1");
    CHECK(d.lobby_id == 5u);
    CHECK(d.nikki_text == "Grant 5");
  }

  // 2. owned == 0 -> kDeferStarter (also ignores non-lobby bits outside 1..10)
  {
    pm::PromoState st;
    wire::Promos msg;
    msg.items.push_back(MakePromo("p1", wire::kPromoFlagLobbyPending, 4, 0, "", "Grant 4", "Pick 4"));
    st.ApplyServerPromos(msg);
    CHECK(st.DecideShopAction(0u).action == pm::ShopAction::kDeferStarter);
    CHECK(st.DecideShopAction(0xFFFFF801u).action == pm::ShopAction::kDeferStarter);  // bits outside 1..10 only
    // Calling again still defers (not consumed)
    CHECK(st.DecideShopAction(0u).action == pm::ShopAction::kDeferStarter);
  }

  // 3. Does not own lobby_id -> kGrantLobby with nikki_grant_text
  {
    pm::PromoState st;
    wire::Promos msg;
    msg.items.push_back(MakePromo("summer", wire::kPromoFlagLobbyPending | wire::kPromoFlagLobbyFallbackPick, 7, 0, "",
                                  "Enjoy Tropical Beach!", "Pick a free lobby!"));
    st.ApplyServerPromos(msg);
    const uint32_t owned = (1u << 1) | (1u << 2);
    auto d = st.DecideShopAction(owned);
    CHECK(d.action == pm::ShopAction::kGrantLobby);
    CHECK(d.promo_id == "summer");
    CHECK(d.lobby_id == 7u);
    CHECK(d.nikki_text == "Enjoy Tropical Beach!");
  }

  // 4. Owns lobby_id & < 10 owned & fallback_pick -> kFreeFallbackPick with nikki_pick_text
  //    Calling again without MarkLobbyClaimed still returns kFreeFallbackPick (Review Focus #4)
  //    MarkLobbyClaimed clears it to kNone
  {
    pm::PromoState st;
    wire::Promos msg;
    msg.items.push_back(MakePromo("summer", wire::kPromoFlagLobbyPending | wire::kPromoFlagLobbyFallbackPick, 7, 0, "",
                                  "Enjoy Tropical Beach!", "Pick a free lobby!"));
    st.ApplyServerPromos(msg);
    const uint32_t owned = (1u << 1) | (1u << 7);

    auto d1 = st.DecideShopAction(owned);
    CHECK(d1.action == pm::ShopAction::kFreeFallbackPick);
    CHECK(d1.promo_id == "summer");
    CHECK(d1.lobby_id == 7u);
    CHECK(d1.nikki_text == "Pick a free lobby!");

    // Calling again without MarkLobbyClaimed must still return kFreeFallbackPick (player backed out)
    auto d2 = st.DecideShopAction(owned);
    CHECK(d2.action == pm::ShopAction::kFreeFallbackPick);
    CHECK(d2.promo_id == "summer");
    CHECK(d2.lobby_id == 7u);
    CHECK(d2.nikki_text == "Pick a free lobby!");

    // MarkLobbyClaimed clears it to kNone
    st.MarkLobbyClaimed("summer");
    CHECK(st.DecideShopAction(owned).action == pm::ShopAction::kNone);
  }

  // 5. All 10 bits 0x7FE -> kSilentClaimAllOwned (even if fallback_pick is set)
  {
    pm::PromoState st;
    wire::Promos msg;
    msg.items.push_back(MakePromo("all10", wire::kPromoFlagLobbyPending | wire::kPromoFlagLobbyFallbackPick, 7, 0, "",
                                  "Grant", "Pick"));
    st.ApplyServerPromos(msg);
    auto d = st.DecideShopAction(pm::kAllLobbiesMask);
    CHECK(d.action == pm::ShopAction::kSilentClaimAllOwned);
    CHECK(d.promo_id == "all10");
  }

  // 6. Already owns target lobby and NO fallback_pick -> kSilentClaimAllOwned
  {
    pm::PromoState st;
    wire::Promos msg;
    msg.items.push_back(MakePromo("nofallback", wire::kPromoFlagLobbyPending, 3, 0, "", "Grant", "Pick"));
    st.ApplyServerPromos(msg);
    auto d = st.DecideShopAction(1u << 3);
    CHECK(d.action == pm::ShopAction::kSilentClaimAllOwned);
    CHECK(d.promo_id == "nofallback");
  }

  // 7. Out-of-range lobby_id (0 or 11) is skipped
  {
    pm::PromoState st;
    wire::Promos msg;
    msg.items.push_back(MakePromo("zero", wire::kPromoFlagLobbyPending, 0, 0, "", "G0", "P0"));
    msg.items.push_back(MakePromo("eleven", wire::kPromoFlagLobbyPending, 11, 0, "", "G11", "P11"));
    msg.items.push_back(MakePromo("valid", wire::kPromoFlagLobbyPending, 10, 0, "", "G10", "P10"));
    st.ApplyServerPromos(msg);
    auto d = st.DecideShopAction(1u << 1);
    CHECK(d.action == pm::ShopAction::kGrantLobby);
    CHECK(d.promo_id == "valid");
    CHECK(d.lobby_id == 10u);
    CHECK(d.nikki_text == "G10");
  }
}

static std::vector<uint8_t> RawBytes(const std::vector<uint16_t>& words) {
  std::vector<uint8_t> out(words.size() * sizeof(uint16_t));
  if (!out.empty()) {
    std::memcpy(out.data(), words.data(), out.size());
  }
  return out;
}

static void Utf8ToUtf16BeRows() {
  // Empty string -> single NUL word
  {
    auto v = pm::Utf8ToUtf16Be("", 16);
    CHECK(v.size() == 1);
    CHECK(v[0] == 0x0000u);
  }

  // ASCII + '\n' + multi-byte UTF-8 (em-dash U+2014 = UTF-8 E2 80 94) raw byte-order verification
  {
    const std::string s = "A\n\xE2\x80\x94" "Z";
    auto v = pm::Utf8ToUtf16Be(s, 16);
    CHECK(v.size() == 5);  // 4 chars + NUL
    const std::vector<uint8_t> raw = RawBytes(v);
    const std::vector<uint8_t> expected = {
        0x00, 0x41,  // 'A' (U+0041)
        0x00, 0x0A,  // '\n' (U+000A)
        0x20, 0x14,  // em-dash (U+2014)
        0x00, 0x5A,  // 'Z' (U+005A)
        0x00, 0x00,  // NUL
    };
    CHECK(raw == expected);
  }

  // 2-byte UTF-8 (e.g. 'é' U+00E9 = C3 A9)
  {
    const std::string s = "\xC3\xA9";
    auto v = pm::Utf8ToUtf16Be(s, 8);
    CHECK(v.size() == 2);
    const std::vector<uint8_t> raw = RawBytes(v);
    const std::vector<uint8_t> expected = {0x00, 0xE9, 0x00, 0x00};
    CHECK(raw == expected);
  }

  // Truncation at max_chars + NUL termination
  {
    auto v = pm::Utf8ToUtf16Be("ABCDEF", 3);
    CHECK(v.size() == 4);
    const std::vector<uint8_t> raw = RawBytes(v);
    const std::vector<uint8_t> expected = {0x00, 0x41, 0x00, 0x42, 0x00, 0x43, 0x00, 0x00};
    CHECK(raw == expected);
  }

  // max_chars == 0 -> only NUL
  {
    auto v = pm::Utf8ToUtf16Be("Hello", 0);
    CHECK(v.size() == 1);
    CHECK(v[0] == 0x0000u);
  }

  // Invalid UTF-8 and astral code point (U+1F600 = F0 9F 98 80) replaced cleanly with '?' (U+003F)
  {
    const std::string s = "X\xFF\xF0\x9F\x98\x80Y";
    auto v = pm::Utf8ToUtf16Be(s, 16);
    CHECK(v.size() == 5);  // X, ?, ?, Y, NUL
    const std::vector<uint8_t> raw = RawBytes(v);
    const std::vector<uint8_t> expected = {
        0x00, 0x58,  // 'X'
        0x00, 0x3F,  // '?' for invalid 0xFF
        0x00, 0x3F,  // '?' for astral U+1F600
        0x00, 0x59,  // 'Y'
        0x00, 0x00,  // NUL
    };
    CHECK(raw == expected);
  }
}

int main() {
  Constants();
  ScaleOnlineCashRows();
  AddZackCashClampedRows();
  PromoStateLifecycle();
  LocallyClaimedSurvivesReconnectSnapshot();
  DecideShopActionRows();
  Utf8ToUtf16BeRows();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
