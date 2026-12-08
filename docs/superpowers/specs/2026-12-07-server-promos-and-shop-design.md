# Server-Driven Timed Promos, Holiday 2026 Gift, Daily Zack Shop, and +50% Online Zack Cash

**Date:** 2026-12-07
**Target branch:** `0.4.23` (`wt-041-rel` / `fork/main`) + Go server (`wt-041-rel/server`)
**Status:** Draft (pending user approval)

---

## 1. Intent & Why

We want to:
1. Make sure the **Zack Shop daily refresh** works reliably (rolling over at `00:00 UTC`).
2. Make **online match Zack Cash rewards server-configurable and time-bounded** in `d4ro.json` — starting at **150% (+50% base rate)** and supporting future timed events like **2× cash weekends** without shipping a new client.
3. Build a **reusable, server-driven timed promo system** so future seasonal events and gifts can be configured on the server (`d4ro.json`) without shipping a new client each time.
4. Launch our first timed promo (**Holiday 2026 / New Year**, active now through **January 7, 2027**):
   - A one-time native DOA4 pop-up on DOA Online entry (same look/UI as the stats-reset prompt, A-button only) thanking players and adding **10,000 Zack Cash** to their active balance.
   - A free **Winter Wonderland** lobby on the player's first Zack Shop visit after receiving the pop-up, with Nikki greeting them. If they already own Winter Wonderland, Nikki instead asks them to pick another unowned lobby for free (using the native first-time lobby picker flow).

---

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- **Backwards-compatible server protocol:** Older clients (`<= 0.4.23`) continue to connect, play, and use leaderboards with zero errors when talking to the updated server.
- **Config-driven future promos:** Adding or retiring future timed promos is a `d4ro.json` edit + server restart — no client release required for standard cash/lobby/message promos.
- **Two-stage resilience:** If a player accepts the DOA Online pop-up (10,000 Zack Cash) and closes the game before visiting Zack Shop, their free Winter Wonderland / lobby pick still waits for them on their next Zack Shop visit.
- **Native DOA4 UI:** Both the entry pop-up and Nikki's Zack Shop greeting/picker use the game's own UI primitives (no ImGui overlays).
- **Clean online Zack Cash boost:** +50% applies to online Zack Cash earnings without distorting online grade points or leaderboard stats.

### Non-Goals
- Server-side storage of Zack Cash or owned lobbies (these remain in the player's local Xbox 360 save file).
- Changing the Zack Shop's daily rollover timezone away from `00:00 UTC`.
- Changing how retail DOA4 orders avatar species in the shop (the 25 species stay in fixed order while their color variants and accessories rotate daily).

### Anti-Goals
- Breaking `WELCOME` or `d4ro-probe` for older clients.
- Soft-locking a player who already owns all 10 lobbies in an empty lobby picker.
- Awarding a promo more than once per online account (server `players.json` is the source of truth for claimed stages).
- Letting the +50% Zack Cash multiplier inflate grade points (`DAT_833fdc28`) or stats writes.

---

## 3. Constraints

- **Standing repo rules (`CLAUDE.md`):** Never push or deploy without explicit user approval; commits authored by Dwreck with no AI attribution lines; no game data/assets in public repos; never touch `userdata/`.
- **Wire strictness:** Existing wire messages use strict decoding (`encodeStrict` / `decodeWith`) and shared Go/C++ test vectors (`server/testdata/wire_vectors.json`). New messages must follow the same framing, strict bounds, and vector tests.
- **Rollout order:** Server-first deployment is required (matching existing project rollout practice). The updated Go server deploys to the droplet before releasing clients that send `PROMO_LIST` / `PROMO_CLAIM`. Older clients (`<= 0.4.23`) never send these frames and remain 100% compatible with the new server. New clients send `PROMO_LIST` unconditionally after `WELCOME` (no older-server disconnect/retry state machine needed).

---

## 4. Approaches Considered

### Approach 1: New `PROMO_LIST` / `PROMO_CLAIM` TCP Messages + `d4ro.json` Config + Native Hooks *(Picked)*
- Add two new optional TCP message pairs (`TypePromoList = 60` -> `TypePromos = 61`, `TypePromoClaim = 62` -> `TypeAck`) on the existing authenticated TCP session.
- `WELCOME` is unchanged, so older clients and `d4ro-probe` remain 100% compatible.
- Server reads active promos from `d4ro.json` (filtered by server UTC time `starts_at <= now <= ends_at`) and tracks per-player claimed stages in `players.json`.
- Client queries `PROMO_LIST` right after `WELCOME`, caches active unclaimed promo(s) in memory, drives native DOA4 UI hooks at DOA Online entry (`sub_824A6BC8`) and Zack Shop entry (`sub_824C0548` + Nikki dialogue/purchase hooks), and sends `PROMO_CLAIM` as each stage completes.

### Approach 2: Embed Promos in `WELCOME` (Protocol Bump) *(Rejected)*
- Piggyback promo payloads directly on `WELCOME` and gate by handshake version.
- Saves one small TCP round-trip at sign-in, but complicates handshake compatibility with older clients and `d4ro-probe`, and still requires a `PROMO_CLAIM` message from client to server.

### Approach 3: Deliver Promos via `RulePrice.bin` / `XStorage` *(Dropped)*
- `RulePrice.bin` is a fixed binary game format with no per-player claim tracking or client-to-server acknowledgment path.

**Why Approach 1:** Cleanest backwards compatibility, cleanest Go/C++ testability, and directly enables future timed promos via `d4ro.json` without client updates.

---

## 5. Detailed Design

### 5.1 Daily Zack Shop Refresh (`00:00 UTC`)
- Retail DOA4's `item_RerollDailySelection` (`sub_824C0D18`, called from `sub_824C0548` on every Zack Shop entry) already calls `time_GetLocalTimeFields` (`sub_827920A8` -> `KeQuerySystemTime` + timezone bias `0` from `ExGetXConfigSetting` -> `RtlTimeToTimeFields`) and compares `(year, month, day)` against `profile + 0x4D08..0x4D0C`.
- When the UTC date changes, it writes the new date and rerolls accessories, rewards, unlockables, and avatar color variants (the 25 avatar species remain in fixed order per `sub_824C1B30`).
- **Verification & fix if needed:** During implementation, verify whether leaving Zack Shop *without* buying an item persists the updated `profile + 0x4D08` and rerolled lists to the save file (or if the shop only marks the save dirty on purchase). If it does not persist on exit without purchase, trigger the game's save-dirty flag when `sub_824C0D18` performs a reroll so the daily selection stays stable for the rest of that UTC day and reliably rolls over on the next `00:00 UTC`.

### 5.2 Server-Configured Online Zack Cash Multiplier (+50% Base Rate & Timed Boosts)
- In `FUN_823ea018` (called from `match_ApplyOnlineResultStats` `sub_823E98D8` and `sub_823E85F0`), online match Zack Cash is computed as:
  ```c
  delta = (int)DAT_833fdc28 - (int)DAT_830ad1d0;
  ```
  and when `delta > 0`, `delta` is stored in `DAT_8303db44` (used for the post-match Zack Cash earned display in `sub_8239FC38`) and added to `*(uint64_t*)(DAT_830f5228 + 0x4EC8)` (capped at `999,999,999`).
- **Server config (`d4ro.json`):**
  - `"zack_cash_base_pct"`: `uint16` (default `100`; set to `150` for the +50% base rate; valid range `100..1000`).
  - `"cash_events"`: optional array of timed multiplier windows `{ "id", "starts_at", "ends_at", "zack_cash_pct" }` (e.g., `200` for a 2× cash weekend).
  - When answering `PROMO_LIST`, the server computes the effective `zack_cash_pct` as the maximum of `zack_cash_base_pct` and any active `cash_events` (`starts_at <= now < ends_at`), and sends it in `TypePromos`.
- **Client hook (`sub_823EA018`, active only when `rpo::live::Online()`):**
  - Read the cached `zack_cash_pct` from `PromoState` (default `100` if not yet received).
  - Compute `base_delta = (int32_t)DAT_833fdc28 - (int32_t)DAT_830ad1d0`.
  - If `base_delta > 0`, compute `boosted = (int64_t)base_delta * zack_cash_pct / 100` (integer floor, deterministic).
  - Store `boosted` in `DAT_8303db44`, clear `DAT_831a5fa0 = 0`, and add `boosted` to `profile + 0x4EC8` (clamped to `999,999,999`).
  - `DAT_833fdc28` (grade points / stats) is untouched.

### 5.3 Server-Driven Timed Promo System

#### Server Config (`d4ro.json`)
Add optional `"zack_cash_base_pct"`, `"cash_events"`, and `"promos"` fields to `d4ro.json`:
```json
{
  "zack_cash_base_pct": 150,
  "cash_events": [],
  "promos": [
    {
      "id": "holiday-2026",
      "starts_at": "2026-12-01T00:00:00Z",
      "ends_at": "2027-01-08T00:00:00Z",
      "zack_cash": 10000,
      "lobby_id": 0,
      "lobby_fallback_pick": true,
      "popup_text": "Thank you for playing DOA4 Online!\nAs a holiday gift, you have received 10,000 Zack Cash\nand a free Winter Wonderland lobby at Zack's Shop.",
      "nikki_grant_text": "Happy Holidays! As a thank-you for playing,\nhere is the Winter Wonderland lobby for free!",
      "nikki_pick_text": "Happy Holidays! You already own Winter Wonderland,\nso please pick another lobby for free!"
    }
  ]
}
```
- `id`: ASCII slug, 1–32 bytes (`[a-z0-9_-]+`).
- `starts_at` / `ends_at`: RFC3339 UTC timestamps (`2027-01-08T00:00:00Z` covers through the end of January 7, 2027 UTC; my call, confirm if a different timezone cutoff is preferred).
- `zack_cash`: `uint32` (0 = no cash award).
- `lobby_id`: `uint8` (1–10; exact Winter Wonderland ID to be confirmed by builder from game data; 0 = no lobby award).
- `lobby_fallback_pick`: `bool` (if player already owns `lobby_id`, let them pick another unowned lobby for free).
- `popup_text`, `nikki_grant_text`, `nikki_pick_text`: UTF-8 strings (bounded, e.g. <= 512 bytes each) converted to UTF-16BE on the client.
- Validation on server startup: reject duplicate promo IDs, invalid timestamps (`ends_at <= starts_at`), oversized strings, or `lobby_id > 10`.

#### Server Persistence (`store/store.go`, `players.json`)
- Add `ClaimedPromos []string` (`json:"claimed_promos,omitempty"`) to each player record in `players.json`.
- Stage keys stored in `claimed_promos`:
  - `"<id>:popup"` — player accepted the DOA Online entry pop-up (and received `zack_cash`).
  - `"<id>:lobby"` — player received the Zack Shop lobby grant or completed the free fallback lobby pick.
- `store.ClaimPromo(playerNum, claimKey)` is idempotent and atomically persisted via the existing `players.json.tmp` + fsync + rename flow.

#### Wire Protocol (`server/internal/wire/tcp.go` & `src/retail/rpo_wire.{h,cpp}`)
Add three new TCP message types (reusing `TypeAck = 9` for claim acknowledgment):
- `TypePromoList = 60` (client -> server): empty body.
- `TypePromos = 61` (server -> client):
  - `zack_cash_pct: u16` (effective online Zack Cash multiplier in percent, e.g. `150` = 1.5×, `200` = 2×; min `100`, max `1000`)
  - `count: u8` (max 8 active unclaimed promos)
  - For each promo:
    - `id: str32` (u8 len + UTF-8)
    - `flags: u8` (bit 0 = `popup_pending`, bit 1 = `lobby_pending`, bit 2 = `lobby_fallback_pick`)
    - `zack_cash: u32`
    - `lobby_id: u8`
    - `popup_text: str512` (u16 len + UTF-8)
    - `nikki_grant_text: str512` (u16 len + UTF-8)
    - `nikki_pick_text: str512` (u16 len + UTF-8)
  - Eligibility filter *(my call)*: a promo is returned if either (a) it is active at server `now` (`starts_at <= now < ends_at`) and at least one stage (`popup_pending` or `lobby_pending`) is unclaimed, **or** (b) `<id>:popup` was already claimed before `ends_at` and `<id>:lobby` is still unclaimed (so a player who accepts the pop-up on Jan 7 and enters Zack Shop on Jan 8 still receives their promised lobby).
- `TypePromoClaim = 62` (client -> server):
  - `id: str32`
  - `stage: u8` (`1 = popup`, `2 = lobby`)
  - Server validates the promo ID exists in config (or accepts idempotently if already claimed), records `"<id>:popup"` or `"<id>:lobby"` in `players.json`, and replies with `TypeAck`.
- **Wire vectors & tests:** Add Go + C++ round-trip vectors to `server/testdata/wire_vectors.json` and unit tests in both `server/internal/wire` and C++ host tests.

### 5.4 Client Flows & Native Game UI Hooks

#### Sign-in Fetch (`rpo_client.{h,cpp}` & `rpo_live.{h,cpp}`)
- Immediately after `WELCOME` succeeds, `rpo::Client` sends `PROMO_LIST` and stores the returned `zack_cash_pct` and active promos in a thread-safe `PromoState` inside `rpo::live`.
- Server-first deployment is assumed; if the server returns 0 promos, `PromoState` stores `zack_cash_pct` and an empty promo list, and gameplay proceeds normally.

#### Stage 1: DOA Online Entry Pop-up (`sub_824A6BC8`)
- Hook `sub_824A6BC8` right at the `DAT_833fdb40 == 4 && DAT_833fe288 <= DAT_830adb04` branch (immediately before the stats-reset check / DOA Online menu transition).
- If `PromoState` has a promo with `popup_pending`:
  - Convert `popup_text` (UTF-8) to a persistent guest UTF-16BE buffer.
  - Display the native DOA4 modal via `sub_823B2578(1, 10, -1, utf16_ptr, a_only_button_desc, 0)` (exact same UI as the stats-reset / download prompt, with only the A-button `0x821B7458`).
  - Poll `sub_824A6388(0x821B7458, pad_idx)` each frame until the user presses A.
  - On A press:
    1. Close the dialog via `sub_823B29B8(0)`.
    2. Add `zack_cash` to `*(uint64_t*)(DAT_830f5228 + 0x4EC8)` (clamped to `999,999,999`).
    3. Mark the profile dirty / trigger the game's save path so the 10,000 Zack Cash is saved even if the player exits right away.
    4. Clear `popup_pending` locally and send `PROMO_CLAIM(id, stage=1)` asynchronously to the server.
    5. Proceed normally into the stats-reset check / DOA Online menu.
- If multiple promos are pending, process them sequentially before entering the DOA Online menu.

#### Stage 2: Zack Shop Nikki Greeting + Free Winter Wonderland / Fallback Lobby (`sub_824C0548`, `sub_824E9ED0`, `sub_824EC100`, `sub_824EC208`)
- On entering Zack Shop (`sub_824C0548`), after `item_RerollDailySelection` runs and before `DAT_830fe3d0` is finalized, check if `PromoState` has a promo with `lobby_pending` (and `popup_pending == false`, so it only fires *after* the player has received the pop-up):
  - Check owned lobbies bitmask at `DAT_830f5228 + 0x2CA0` (bits 1..10):
    - **Case A — Brand-new player (`owned_count == 0`)** *(my call, confirm with user)*: Let the game's normal first-time free lobby picker (`DAT_830fe3d0 = 1`) run first without consuming the promo, so brand-new players don't lose their normal starter lobby pick. On their next shop visit (when `owned_count >= 1`), Case B or C runs.
    - **Case B — Does NOT own `lobby_id` (Winter Wonderland):**
      - Set bit `lobby_id` in `DAT_830f5228 + 0x2CA0` (auto-granting Winter Wonderland for free) and mark profile dirty / save.
      - Override Nikki's greeting text (`DAT_8341f790`, UTF-16BE) with the server's `nikki_grant_text` on this shop visit.
      - Clear `lobby_pending` locally and send `PROMO_CLAIM(id, stage=2)`.
    - **Case C — Already owns `lobby_id`, and `owned_count < 10`, and `lobby_fallback_pick == true`:**
      - Set `DAT_830fe3d0 = 1` (reusing the exact native first-time free lobby picker: `sub_824E9ED0` opens tab 3 Lobbies and locks to it; `sub_824EC208` skips deducting Zack Cash).
      - Override Nikki's greeting text (`DAT_8341f790`) with the server's `nikki_pick_text`.
      - When the player selects a lobby in `sub_824EC208`, clear the active promo pick state, mark `lobby_pending = false`, and send `PROMO_CLAIM(id, stage=2)` (note: if the player cancels/backs out of the shop without picking, `lobby_pending` stays true so they can still claim it next visit).
    - **Case D — Already owns all 10 lobbies (`owned_count == 10`)** *(my call)*: Do not enter `DAT_830fe3d0 = 1` (nothing left to pick); skip the custom lobby greeting and send `PROMO_CLAIM(id, stage=2)` so the promo completes cleanly with no extra wire string needed.

---

## 6. Decisions Left to the Builder

- Confirm the exact **Winter Wonderland** lobby bit index (`1..10` in `profile + 0x2CA0`) from the game's lobby table / runtime inspection.
- Confirm the exact profile save-dirty mechanism on Zack Shop exit and after the DOA Online entry pop-up (so 10,000 Zack Cash, Winter Wonderland, and daily shop rerolls are always saved).
- Confirm the exact guest memory address / buffer management for passing custom UTF-16BE strings to `sub_823B2578` and `DAT_8341f790` (checking max line length / wrapping so text fits cleanly inside the native dialog box and Nikki's speech bubble).
- Confirm whether `sub_824EC208` automatically exits `DAT_830fe3d0 == 1` mode after picking a lobby (or needs `DAT_830fe3d0 = 0` cleared after the pick).
- Confirm no other code path besides `sub_823EA018` awards online match Zack Cash.
- Write Go unit/e2e tests (`server/...`), C++ host/wire tests (`tests/...`), and an automated/manual verification checklist for both the Holiday 2026 promo and daily shop rollover.
