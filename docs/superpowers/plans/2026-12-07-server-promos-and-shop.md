# Server-Driven Timed Promos, Holiday 2026 Gift, Daily Zack Shop, and Online Zack Cash Multiplier Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a server-configured, time-bounded promo and online Zack Cash multiplier system (`PROMO_LIST` / `PROMO_CLAIM`), launch the Holiday 2026 gift (10,000 Zack Cash pop-up + free Winter Wonderland / fallback lobby with Nikki greeting), and verify daily `00:00 UTC` Zack Shop refresh persistence.

**Architecture:** The Go server (`wt-041-rel/server`) loads `zack_cash_base_pct`, `cash_events`, and `promos` from `d4ro.json`, tracks per-player claimed stages (`<id>:popup`, `<id>:lobby`) in `players.json`, and serves them over two new backwards-compatible TCP frame pairs (`TypePromoList = 60` -> `TypePromos = 61`, `TypePromoClaim = 62` -> `TypeAck`) without modifying `WELCOME`. The C++ client (`wt-041-rel/src/retail`) fetches active promos right after `WELCOME`, runs pure host-tested state logic in `rpo_promos.{h,cpp}`, and drives native DOA4 UI/shop/cash hooks in `rpo_promo_hooks.{h,cpp}`.

**Tech Stack:** Go (`d4ro` server, `go test`), C++20 (`doa4-recomp` retail client + ReXGlue hooks, host test runners in `tests/host/`), shared JSON wire vectors (`server/testdata/wire_vectors.json`, `tests/host/rpo_wire_vectors.inc`).

**Spec:** [2026-12-07-server-promos-and-shop-design.md](file:///C:/Users/fsop1/doa4/wt-041-rel/docs/superpowers/specs/2026-12-07-server-promos-and-shop-design.md)

## Global Constraints

- **Target repo/worktree:** `C:\Users\fsop1\doa4\wt-041-rel` (`0.4.23` / `fork/main`). Create a feature worktree/branch before editing product code; never push or deploy without explicit user approval.
- **Commits:** Author `Dwreck <91009554+dwreckgg@users.noreply.github.com>`, no AI attribution lines.
- **Backwards compatibility:** `WELCOME` (type 5) is unchanged so older clients (`<= 0.4.23`) and `d4ro-probe` continue working against the updated server. Server deploys before new clients.
- **Settings naming rule (`app.go:55`):** Every `Settings` JSON key must match the exact `snake_case` of its Go struct field name.
- **No game assets in repo:** Never copy game data/pictures into the repo; never touch `userdata/`; `xex/DOA4` is read-only.
- **Native UI only:** Entry pop-up uses `sub_823B2578` (A-only button `0x821B7458`); Zack Shop uses `DAT_830fe3d0` / `DAT_8341f790` / `sub_824EC208`.
- **Bounds:** `zack_cash_pct` in `[100, 1000]`; max `8` promos in `TypePromos`; promo `id` 1–32 ASCII `[a-z0-9_-]`; text fields `<= 512` UTF-8 bytes; `lobby_id` in `0..10`; `stage` in `{1, 2}`; Zack Cash balance clamped at `999,999,999`.

## Review Focus

1. **Expired promo with Stage 1 already claimed:** A player accepts the pop-up on Jan 7 and visits Zack Shop on Jan 8 (`now >= ends_at`) — server must still return `lobby_pending` for that promo and accept `PROMO_CLAIM(id, stage=2)`. (Pinned in Task 2 & Task 4.)
2. **Duplicate / replayed `PROMO_CLAIM`:** Network retry or double-click sends `PROMO_CLAIM` twice for the same `(id, stage)` — server must reply `TypeAck` idempotently without duplicating entries in `players.json` or failing. (Pinned in Task 3 & Task 4.)
3. **Malformed or out-of-range wire payloads:** `zack_cash_pct < 100` or `> 1000`, `count > 8`, `stage` not in `{1, 2}`, invalid UTF-8 / oversized `> 512` byte strings, or trailing bytes — both Go and C++ decoders must reject strictly. (Pinned in Task 1 & Task 5.)
4. **Backing out of Zack Shop during fallback lobby pick:** Player already owns Winter Wonderland, enters `DAT_830fe3d0 = 1` fallback picker, and presses B / exits without picking — `lobby_pending` must remain true and `PROMO_CLAIM(stage=2)` must NOT be sent until a lobby is actually picked in `sub_824EC208`. (Pinned in Task 6 & Task 7.)
5. **Zack Cash balance overflow / negative match delta:** Online match loses points (`delta <= 0`) or `balance + boosted > 999,999,999` — negative/zero deltas must never subtract cash or be scaled, and positive additions must clamp cleanly at `999,999,999` without modifying `DAT_833fdc28`. (Pinned in Task 6 & Task 7.)

---

## File Structure

- **Server wire:** `server/internal/wire/tcp.go`, `server/internal/wire/wire_test.go`, `server/internal/wire/vectors_test.go`, `server/testdata/wire_vectors.json`
- **Server promo engine:** `server/internal/promos/promos.go`, `server/internal/promos/promos_test.go`
- **Server store:** `server/internal/store/store.go`, `server/internal/store/store_test.go`
- **Server request handling & app config:** `server/internal/reqside/serve.go`, `server/internal/reqside/serve_test.go`, `server/internal/app/app.go`, `server/internal/app/app_test.go`, `server/deploy/d4ro.json`, `server/e2e_test.go`
- **Client wire & interop:** `src/retail/rpo_wire.h`, `src/retail/rpo_wire.cpp`, `tests/host/rpo_wire_host_test.cpp`, `tests/host/rpo_wire_vectors.inc`, `tests/host/rpo_interop.cpp`
- **Client promo state machine:** `src/retail/rpo_promos.h`, `src/retail/rpo_promos.cpp`, `tests/host/rpo_promos_host_test.cpp`, `tests/host/run_rpo_promos_test.bat`
- **Client network integration:** `src/retail/rpo_client.h`, `src/retail/rpo_client.cpp`, `src/retail/rpo_live.h`, `src/retail/rpo_live.cpp`, `tests/host/rpo_fake_server.h`, `tests/host/rpo_client_host_test.cpp`
- **Game hooks & CMake:** `src/retail/rpo_promo_hooks.h`, `src/retail/rpo_promo_hooks.cpp`, `CMakeLists.txt`

---

### Task 1: Server Wire Types (`PROMO_LIST`, `PROMOS`, `PROMO_CLAIM`) + Wire Vectors

**Files:**
- Modify: `server/internal/wire/tcp.go`
- Modify: `server/internal/wire/wire_test.go`
- Modify: `server/internal/wire/vectors_test.go`
- Modify: `server/testdata/wire_vectors.json`

**Interfaces:**
- Produces (Go package `wire`):
  - Constants: `TypePromoList uint8 = 60`, `TypePromos uint8 = 61`, `TypePromoClaim uint8 = 62`
  - Constants: `PromoFlagPopupPending uint8 = 1 << 0`, `PromoFlagLobbyPending uint8 = 1 << 1`, `PromoFlagLobbyFallbackPick uint8 = 1 << 2`
  - Constants: `PromoStagePopup uint8 = 1`, `PromoStageLobby uint8 = 2`, `MaxPromos = 8`, `MinZackCashPct uint16 = 100`, `MaxZackCashPct uint16 = 1000`, `MaxPromoIdLen = 32`, `MaxPromoTextLen = 512`
  - Structs & codecs:
    - `PromoList{}` (`Marshal() []byte`, `UnmarshalPromoList([]byte) (PromoList, error)`)
    - `PromoItem{Id string, Flags uint8, ZackCash uint32, LobbyId uint8, PopupText string, NikkiGrantText string, NikkiPickText string}`
    - `Promos{ZackCashPct uint16, Items []PromoItem}` (`Marshal() []byte`, `UnmarshalPromos([]byte) (Promos, error)`)
    - `PromoClaim{Id string, Stage uint8}` (`Marshal() []byte`, `UnmarshalPromoClaim([]byte) (PromoClaim, error)`)

- [ ] **Step 1: Write failing round-trip and strict-rejection tests in `server/internal/wire/wire_test.go`**
  Add cases to `wire_test.go` for:
  - `promo_list` empty body round-trip; trailing byte rejected.
  - `promos` round-trip with `ZackCashPct: 150` and 1 `PromoItem` (`holiday-2026`, flags `0x07`, `ZackCash: 10000`, `LobbyId: 7`, UTF-8 texts); also 0 items (`ZackCashPct: 200`).
  - `promos` strict rejections: `ZackCashPct: 99`, `ZackCashPct: 1001`, `count: 9`, `LobbyId: 11`, `Id` len 0 or 33, text len 513, unknown flag bits (`flags & ^0x07 != 0`), trailing bytes.
  - `promo_claim` round-trip (`stage = 1` and `stage = 2`); strict rejections for `stage = 0`, `stage = 3`, empty `Id`, trailing bytes.

- [ ] **Step 2: Run Go wire tests to confirm RED**
  Run: `go test ./internal/wire -v` (in `wt-041-rel/server`, using `C:\Users\fsop1\tools\go\bin\go.exe`)
  Expected: FAIL (undefined `TypePromoList`, `Promos`, `PromoClaim`).

- [ ] **Step 3: Implement `PromoList`, `PromoItem`, `Promos`, `PromoClaim` in `server/internal/wire/tcp.go`**
  Follow existing `encodeStrict` / `decodeWith` helpers. Encode `id` as `u8 len + bytes`, texts as `u16 len + bytes`. Enforce all bounds in `Unmarshal*`.

- [ ] **Step 4: Add `promo_list`, `promos`, and `promo_claim` entries to `server/internal/wire/vectors_test.go` and regenerate `server/testdata/wire_vectors.json`**
  Run `go test ./internal/wire -v` (and vector generator flag if present in `vectors_test.go`).
  Expected: PASS.

- [ ] **Step 5: Commit**
  ```bash
  git add server/internal/wire/tcp.go server/internal/wire/wire_test.go server/internal/wire/vectors_test.go server/testdata/wire_vectors.json
  git commit -m "feat(server/wire): add PROMO_LIST, PROMOS, and PROMO_CLAIM frames"
  ```

---

### Task 2: Server Promo & Cash-Event Engine (`server/internal/promos`)

**Files:**
- Create: `server/internal/promos/promos.go`
- Create: `server/internal/promos/promos_test.go`

**Interfaces:**
- Consumes: `d4ro/internal/wire` (`PromoItem`, `Promos`, flag/bound constants).
- Produces (Go package `promos`):
  - `type CashEvent struct { Id string; StartsAt string; EndsAt string; ZackCashPct int }` (snake_case JSON tags)
  - `type Promo struct { Id string; StartsAt string; EndsAt string; ZackCash uint32; LobbyId uint8; LobbyFallbackPick bool; PopupText string; NikkiGrantText string; NikkiPickText string }` (snake_case JSON tags)
  - `type Engine struct { ... }`
  - `func New(basePct int, events []CashEvent, list []Promo) (*Engine, error)` — validates all bounds, ASCII slug `[a-z0-9_-]{1,32}`, RFC3339 timestamps with `ends > starts`, unique IDs, `basePct` and `ZackCashPct` in `[100, 1000]`, `LobbyId <= 10`, text lengths `<= 512`.
  - `func (e *Engine) EffectiveCashPct(now time.Time) uint16`
  - `func (e *Engine) ActiveForPlayer(now time.Time, claimed []string) wire.Promos`
  - `func (e *Engine) ValidateClaim(now time.Time, id string, stage uint8, claimed []string) (claimKey string, ok bool)`
  - `func ClaimKey(id string, stage uint8) string` (`"<id>:popup"` or `"<id>:lobby"`)

- [ ] **Step 1: Write failing tests in `server/internal/promos/promos_test.go`**
  Cover:
  - `New` rejects: `basePct < 100` or `> 1000`, duplicate promo IDs, invalid slug chars, `ends_at <= starts_at`, `lobby_id > 10`, text > 512 bytes.
  - `EffectiveCashPct`: returns `basePct` (150) when no `CashEvent` is active; returns `200` during an active 2× weekend; returns max when two events overlap; returns `basePct` at exact `ends_at` (half-open `[starts_at, ends_at)`).
  - `ActiveForPlayer`:
    - Unclaimed active promo returns both `PromoFlagPopupPending | PromoFlagLobbyPending` (plus `PromoFlagLobbyFallbackPick` when configured).
    - Promo with `zack_cash == 0 && popup_text == ""` omits `popup_pending`; promo with `lobby_id == 0` omits `lobby_pending`.
    - Claiming `<id>:popup` leaves only `lobby_pending`.
    - Claiming both omits the promo.
    - **Review Focus #1:** Expired promo (`now >= ends_at`) is omitted if unclaimed, **but still returned with `lobby_pending`** if `<id>:popup` is already in `claimed` and `<id>:lobby` is not!
  - `ValidateClaim`: accepts active stage 1/2, accepts already-claimed stage 1/2 idempotently, accepts expired stage 2 when `<id>:popup` is in `claimed`, rejects unknown promo ID or expired unclaimed stage 1.

- [ ] **Step 2: Run tests to confirm RED**
  Run: `go test ./internal/promos -v`
  Expected: FAIL (package does not exist).

- [ ] **Step 3: Implement `server/internal/promos/promos.go`**
  Parse RFC3339 timestamps once in `New` into pre-parsed structs so runtime queries allocate minimally. Cap returned items at `wire.MaxPromos` (8).

- [ ] **Step 4: Run tests to confirm PASS**
  Run: `go test ./internal/promos -v`
  Expected: PASS.

- [ ] **Step 5: Commit**
  ```bash
  git add server/internal/promos/promos.go server/internal/promos/promos_test.go
  git commit -m "feat(server/promos): add timed promo and cash-event engine"
  ```

---

### Task 3: Server Player Store Persistence (`ClaimedPromos` in `players.json`)

**Files:**
- Modify: `server/internal/store/store.go`
- Modify: `server/internal/store/store_test.go`

**Interfaces:**
- Produces (on `*store.Store`):
  - `func (s *Store) ClaimedPromos(number uint32) ([]string, error)` — returns a copy of the player's claimed promo keys.
  - `func (s *Store) ClaimPromo(number uint32, key string) error` — idempotently appends `key` to the player's `ClaimedPromos` and atomically saves `players.json` (no disk write if `key` is already present).

- [ ] **Step 1: Write failing tests in `server/internal/store/store_test.go`**
  Cover:
  - Existing `players.json` without `claimed_promos` loads cleanly with empty slice.
  - `ClaimPromo(n, "holiday-2026:popup")` persists across `Close()` + `Open()`.
  - **Review Focus #2:** Calling `ClaimPromo` twice with the same key succeeds with no duplicate entry in `ClaimedPromos(n)`.
  - Unknown player number returns an error.

- [ ] **Step 2: Run store tests to confirm RED**
  Run: `go test ./internal/store -v`
  Expected: FAIL (undefined `ClaimedPromos`, `ClaimPromo`).

- [ ] **Step 3: Implement `ClaimedPromos` and `ClaimPromo` in `server/internal/store/store.go`**
  Add `ClaimedPromos []string `json:"claimed_promos,omitempty"`` to the persisted player record struct; reuse existing atomic `saveLocked()` path only when a new key is added.

- [ ] **Step 4: Run store tests to confirm PASS**
  Run: `go test ./internal/store -v`
  Expected: PASS.

- [ ] **Step 5: Commit**
  ```bash
  git add server/internal/store/store.go server/internal/store/store_test.go
  git commit -m "feat(server/store): persist claimed_promos per player in players.json"
  ```

---

### Task 4: Server Request Handling, `d4ro.json` Config, and E2E Tests

**Files:**
- Modify: `server/internal/reqside/serve.go`
- Modify: `server/internal/reqside/serve_test.go`
- Modify: `server/internal/app/app.go`
- Modify: `server/internal/app/app_test.go`
- Modify: `server/deploy/d4ro.json`
- Modify: `server/e2e_test.go`

**Interfaces:**
- Consumes: `wire.TypePromoList`, `wire.TypePromos`, `wire.TypePromoClaim`, `promos.Engine`, `store.Store.ClaimedPromos`, `store.Store.ClaimPromo`.
- Produces:
  - `reqside.Config.Promos *promos.Engine` (optional; nil behaves as `basePct = 100`, no promos).
  - `app.Settings` fields: `ZackCashBasePct int `json:"zack_cash_base_pct"``, `CashEvents []promos.CashEvent `json:"cash_events"``, `Promos []promos.Promo `json:"promos"`` (`Defaults()` sets `ZackCashBasePct: 100`).
  - `server/deploy/d4ro.json` updated with `"zack_cash_base_pct": 150`, `"cash_events": []`, and the `"holiday-2026"` promo entry (using the confirmed Winter Wonderland `lobby_id` once verified in Task 7, or placeholder `0` updated in Task 7).

- [ ] **Step 1: Write failing tests in `serve_test.go`, `app_test.go`, and `e2e_test.go`**
  - `serve_test.go`: `PROMO_LIST` returns active promos + `zack_cash_pct`; `PROMO_CLAIM(stage=1)` replies `ACK(status=0)` and subsequent `PROMO_LIST` clears `popup_pending`; duplicate `PROMO_CLAIM` replies `ACK(status=0)` idempotently; unknown promo ID replies `ACK(status=2)`; expired promo with stage 1 claimed still returns `lobby_pending` and accepts stage 2 claim.
  - `app_test.go`: `LoadSettings` parses `zack_cash_base_pct`, `cash_events`, `promos`; snake_case reflection test passes; invalid promo config fails `Check()`.
  - `e2e_test.go`: full sign-in -> `PROMO_LIST` -> `PROMO_CLAIM(1)` -> reconnect -> `PROMO_LIST` shows only `lobby_pending` -> `PROMO_CLAIM(2)` -> `PROMO_LIST` shows 0 promos and `zack_cash_pct == 150`.

- [ ] **Step 2: Run server tests to confirm RED**
  Run: `go test ./...` (in `wt-041-rel/server`)
  Expected: FAIL.

- [ ] **Step 3: Wire `TypePromoList` and `TypePromoClaim` in `reqside/serve.go` and `Settings` in `app/app.go`**
  - In `parseRequest`: add `wire.TypePromoList` and `wire.TypePromoClaim`.
  - In `dispatch`: handle `TypePromoList` (query `s.store.ClaimedPromos(n)` -> `e.ActiveForPlayer(s.now(), claimed)` -> send `TypePromos`) and `TypePromoClaim` (`ValidateClaim` -> `ClaimPromo` -> `s.ack(c, f.Seq, StatusOk)` or `StatusInvalid`).
  - In `app.go`: add `ZackCashBasePct`, `CashEvents`, `Promos` to `Settings`, default `ZackCashBasePct: 100`, validate via `promos.New(...)` in `Check()`, pass `*promos.Engine` to `reqside.New`.
  - Add Holiday 2026 config to `server/deploy/d4ro.json` (remembering live droplet `d4ro.json` is never overwritten automatically).

- [ ] **Step 4: Run full Go server test suite to confirm PASS**
  Run: `go test ./...`
  Expected: PASS (0 failures).

- [ ] **Step 5: Commit**
  ```bash
  git add server/internal/reqside/serve.go server/internal/reqside/serve_test.go server/internal/app/app.go server/internal/app/app_test.go server/deploy/d4ro.json server/e2e_test.go
  git commit -m "feat(server): serve timed promos and online Zack Cash multiplier"
  ```

---

### Task 5: C++ Client Wire Codecs + Cross-Language Interop Tests

**Files:**
- Modify: `src/retail/rpo_wire.h`
- Modify: `src/retail/rpo_wire.cpp`
- Modify: `tests/host/rpo_wire_host_test.cpp`
- Modify: `tests/host/rpo_wire_vectors.inc`
- Modify: `tests/host/rpo_interop.cpp`

**Interfaces:**
- Produces (C++ namespace `doa4::rpo::wire`):
  - Constants: `kTypePromoList = 60`, `kTypePromos = 61`, `kTypePromoClaim = 62`, `kPromoFlagPopupPending = 1u << 0`, `kPromoFlagLobbyPending = 1u << 1`, `kPromoFlagLobbyFallbackPick = 1u << 2`, `kPromoStagePopup = 1`, `kPromoStageLobby = 2`, `kMaxPromos = 8`, `kMinZackCashPct = 100`, `kMaxZackCashPct = 1000`, `kMaxPromoIdLen = 32`, `kMaxPromoTextLen = 512`.
  - Structs: `PromoList`, `PromoItem`, `Promos`, `PromoClaim`.
  - Codecs: `Encode(const PromoList&)`, `DecodePromoList`, `Encode(const Promos&)`, `DecodePromos`, `Encode(const PromoClaim&)`, `DecodePromoClaim`.

- [ ] **Step 1: Write failing C++ wire unit tests and interop vectors**
  Add round-trip and strict-rejection tests (mirroring Task 1's bounds and **Review Focus #3**) to `tests/host/rpo_wire_host_test.cpp`, and add the Go-generated promo vectors to `tests/host/rpo_wire_vectors.inc` / `rpo_interop.cpp`.

- [ ] **Step 2: Run C++ wire host test to confirm RED**
  Run: `tests\host\run_rpo_wire_test.bat` (in `wt-041-rel`)
  Expected: FAIL (compile error: undefined `PromoList`/`Promos`/`PromoClaim`).

- [ ] **Step 3: Implement C++ codecs in `src/retail/rpo_wire.h` and `src/retail/rpo_wire.cpp`**
  Match Go's exact big-endian binary layout and validation checks.

- [ ] **Step 4: Run C++ wire and interop tests to confirm PASS**
  Run: `tests\host\run_rpo_wire_test.bat` and `tests\host\run_rpo_interop.bat`
  Expected: PASS (0 failures).

- [ ] **Step 5: Commit**
  ```bash
  git add src/retail/rpo_wire.h src/retail/rpo_wire.cpp tests/host/rpo_wire_host_test.cpp tests/host/rpo_wire_vectors.inc tests/host/rpo_interop.cpp
  git commit -m "feat(retail/wire): add C++ PROMO_LIST, PROMOS, and PROMO_CLAIM codecs"
  ```

---

### Task 6: Pure C++ Promo State Machine & Helpers (`rpo_promos`)

**Files:**
- Create: `src/retail/rpo_promos.h`
- Create: `src/retail/rpo_promos.cpp`
- Create: `tests/host/rpo_promos_host_test.cpp`
- Create: `tests/host/run_rpo_promos_test.bat`
- Modify: `CMakeLists.txt` (add `src/retail/rpo_promos.cpp`)

**Interfaces:**
- Consumes: `doa4::rpo::wire::Promos`, `wire::PromoItem`.
- Produces (C++ namespace `doa4::rpo::promos`):
  - `enum class ShopAction { kNone, kDeferStarter, kGrantLobby, kFreeFallbackPick, kSilentClaimAllOwned };`
  - `struct ShopDecision { ShopAction action = ShopAction::kNone; std::string promo_id; uint8_t lobby_id = 0; std::string nikki_text; };`
  - `uint32_t ScaleOnlineCash(int32_t base_delta, uint16_t zack_cash_pct);` (returns `0` for `base_delta <= 0`; clamps to `999999999`)
  - `uint64_t AddZackCashClamped(uint64_t current, uint32_t add);` (clamps at `999999999`)
  - `std::vector<uint16_t> Utf8ToUtf16Be(std::string_view utf8, size_t max_chars);` (NUL-terminated big-endian UTF-16 words for guest buffers)
  - `class PromoState`:
    - `void ApplyServerPromos(const wire::Promos& msg);`
    - `uint16_t zack_cash_pct() const;` (default `100`)
    - `std::optional<wire::PromoItem> NextPendingPopup() const;`
    - `void MarkPopupClaimed(std::string_view id);`
    - `ShopDecision DecideShopAction(uint32_t owned_lobby_mask) const;` (checks bits `1..10`, only considers promos where `lobby_pending && !popup_pending`)
    - `void MarkLobbyClaimed(std::string_view id);`

- [ ] **Step 1: Write failing host tests in `tests/host/rpo_promos_host_test.cpp`**
  Cover:
  - `ScaleOnlineCash`: `100` at `150%` -> `150`; `101` at `150%` -> `151` (floor); `100` at `200%` -> `200`; **Review Focus #5:** `0` and `-50` return `0`; huge delta clamps to `999999999`.
  - `AddZackCashClamped`: `999995000 + 10000` -> `999999999`.
  - `DecideShopAction`:
    - Ignores promos whose `popup_pending` is still true (Nikki only greets *after* entry pop-up).
    - `owned_lobby_mask == 0` -> `kDeferStarter`.
    - `owned_lobby_mask = (1u << 1)` (does not own `lobby_id = 7`) -> `kGrantLobby` with `nikki_grant_text`.
    - `owned_lobby_mask = (1u << 7)` (owns `lobby_id = 7`, `< 10` owned, `fallback_pick == true`) -> `kFreeFallbackPick` with `nikki_pick_text`.
    - **Review Focus #4:** Calling `DecideShopAction` again without `MarkLobbyClaimed` still returns `kFreeFallbackPick` (backing out preserves claim).
    - All 10 bits `1..10` set (`0x7FE`) -> `kSilentClaimAllOwned`.
  - `Utf8ToUtf16Be`: ASCII + newline `\n` + truncation at `max_chars` + big-endian byte order + NUL terminator.

- [ ] **Step 2: Run host test to confirm RED**
  Run: `tests\host\run_rpo_promos_test.bat`
  Expected: FAIL (missing `rpo_promos.cpp`).

- [ ] **Step 3: Implement `src/retail/rpo_promos.h` and `src/retail/rpo_promos.cpp`, and add to `CMakeLists.txt`**

- [ ] **Step 4: Run host test to confirm PASS**
  Run: `tests\host\run_rpo_promos_test.bat`
  Expected: PASS.

- [ ] **Step 5: Commit**
  ```bash
  git add src/retail/rpo_promos.h src/retail/rpo_promos.cpp tests/host/rpo_promos_host_test.cpp tests/host/run_rpo_promos_test.bat CMakeLists.txt
  git commit -m "feat(retail/promos): add host-tested PromoState and cash scaling logic"
  ```

---

### Task 7: Client Network Integration (`rpo_client` + `rpo_live`)

**Files:**
- Modify: `src/retail/rpo_client.h`
- Modify: `src/retail/rpo_client.cpp`
- Modify: `src/retail/rpo_live.h`
- Modify: `src/retail/rpo_live.cpp`
- Modify: `tests/host/rpo_fake_server.h`
- Modify: `tests/host/rpo_client_host_test.cpp`

**Interfaces:**
- Consumes: `wire::kTypePromoList`, `wire::kTypePromos`, `wire::kTypePromoClaim`, `promos::PromoState`.
- Produces:
  - On `rpo::ClientConfig`: `std::function<void(const wire::Promos&)> on_promos;`
  - On `rpo::Client`: sends `TypePromoList` immediately after `WELCOME` succeeds (and on reconnect); `void ClaimPromo(const std::string& id, uint8_t stage);` (queues `TypePromoClaim` via `Post` or tracked ticket).
  - On `rpo::live`:
    - `uint16_t ZackCashPct();`
    - `std::optional<wire::PromoItem> NextPendingPromoPopup();`
    - `void CompletePromoPopup(const std::string& id);` (marks claimed locally + calls `Client::ClaimPromo(id, kPromoStagePopup)`)
    - `promos::ShopDecision DecideShopPromo(uint32_t owned_lobby_mask);`
    - `void CompletePromoLobby(const std::string& id);` (marks claimed locally + calls `Client::ClaimPromo(id, kPromoStageLobby)`)

- [ ] **Step 1: Update `rpo_fake_server.h` and add failing client tests in `rpo_client_host_test.cpp`**
  - Fake server answers `kTypePromoList` with configured `wire::Promos` and records `kTypePromoClaim` frames (replying `kTypeAck`).
  - Test: after sign-in `WELCOME`, client automatically sends `kTypePromoList` and invokes `on_promos` with `zack_cash_pct == 150` and `holiday-2026`.
  - Test: `ClaimPromo("holiday-2026", 1)` delivers `TypePromoClaim` to fake server.

- [ ] **Step 2: Run client host test to confirm RED**
  Run: `tests\host\run_rpo_client_test.bat`
  Expected: FAIL.

- [ ] **Step 3: Implement `PROMO_LIST` fetch and `ClaimPromo` in `rpo_client.{h,cpp}` and thread-safe `PromoState` accessors in `rpo_live.{h,cpp}`**

- [ ] **Step 4: Run client and live host tests to confirm PASS**
  Run: `tests\host\run_rpo_client_test.bat`, `tests\host\run_rpo_live_start_test.bat`, `tests\host\run_rpo_live_rooms_test.bat`, `tests\host\run_rpo_live_stats_test.bat`
  Expected: PASS.

- [ ] **Step 5: Commit**
  ```bash
  git add src/retail/rpo_client.h src/retail/rpo_client.cpp src/retail/rpo_live.h src/retail/rpo_live.cpp tests/host/rpo_fake_server.h tests/host/rpo_client_host_test.cpp
  git commit -m "feat(retail/live): fetch server promos on sign-in and wire claim dispatch"
  ```

---

### Task 8: Game Hooks (`rpo_promo_hooks`) + Daily Shop Persistence Check

**Files:**
- Create: `src/retail/rpo_promo_hooks.h`
- Create: `src/retail/rpo_promo_hooks.cpp`
- Modify: `CMakeLists.txt` (add `src/retail/rpo_promo_hooks.cpp`)
- Modify: `server/deploy/d4ro.json` (fill in verified Winter Wonderland `lobby_id`)

**Interfaces:**
- Consumes: `rpo::live::Online()`, `ZackCashPct()`, `NextPendingPromoPopup()`, `CompletePromoPopup()`, `DecideShopPromo()`, `CompletePromoLobby()`, `promos::ScaleOnlineCash()`, `AddZackCashClamped()`, `Utf8ToUtf16Be()`.
- Hooks (registered via `REX_HOOK` / `REX_EXTERN` matching `rpo_delay_hooks.cpp` & `rpo_ready_hooks.cpp`):
  - `sub_823EA018` (online match Zack Cash reward scaling)
  - `sub_824A6BC8` (DOA Online entry pop-up via `sub_823B2578` with A-only button `0x821B7458`, `sub_824A6388`, `sub_823B29B8`)
  - `sub_824C0548`, `sub_824E9ED0`, `sub_824EC100`, `sub_824EC208` (Zack Shop promo lobby grant / fallback picker + Nikki UTF-16BE greeting in `DAT_8341f790`)
  - `sub_824C0D18` (only if Step 1 recon shows daily reroll does not mark profile dirty on exit without purchase)

- [ ] **Step 1: Pre-implementation game-memory recon (read-only)**
  Inspect `re/decomp` / `wt-041-rel/generated` (and `xex/DOA4` read-only if needed) to confirm and document in `rpo_promo_hooks.cpp` comments:
  1. Exact **Winter Wonderland** lobby bit index (`1..10` in `DAT_830f5228 + 0x2CA0`) — update `server/deploy/d4ro.json` with this ID.
  2. Exact profile save-dirty flag / save trigger called after Zack Shop purchase or DOA Online entry.
  3. Whether `sub_824C0D18` persists its `0x4D08` date + rerolled items when leaving Zack Shop without buying; if not, hook `sub_824C0D18` to set the save-dirty flag when the date changes.
  4. Whether `sub_824EC208` automatically clears `DAT_830fe3d0 = 0` after picking a lobby in first-time mode, and where Nikki's initial greeting string is written into `DAT_8341f790` on entering the shop.
  5. Safe guest scratch buffer address (or guest heap allocation) for holding the UTF-16BE pop-up text passed to `sub_823B2578`.

- [ ] **Step 2: Implement `src/retail/rpo_promo_hooks.h` and `src/retail/rpo_promo_hooks.cpp` and register in `CMakeLists.txt`**
  - `sub_823EA018` hook: if `!rpo::live::Online()`, call `__imp__sub_823EA018`; else compute `base_delta = (int32_t)DAT_833fdc28 - (int32_t)DAT_830ad1d0`, `boosted = ScaleOnlineCash(base_delta, ZackCashPct())`, write `DAT_8303db44`, clear `DAT_831a5fa0`, add clamped to `profile + 0x4EC8`.
  - `sub_824A6BC8` hook: when `DAT_833fdb40 == 4 && DAT_833fe288 <= DAT_830adb04` and `NextPendingPromoPopup()` has a promo, drive a small state machine showing `sub_823B2578` (A-only `0x821B7458`), polling `sub_824A6388`, and on A press calling `sub_823B29B8(0)`, adding `zack_cash` via `AddZackCashClamped`, marking profile dirty, and calling `CompletePromoPopup(id)` before falling through to `__imp__sub_824A6BC8`.
  - Zack Shop hooks (`sub_824C0548`, `sub_824E9ED0`, `sub_824EC100`, `sub_824EC208`): execute `DecideShopPromo(owned_mask)`:
    - `kGrantLobby`: set bit `lobby_id` in `profile + 0x2CA0`, mark profile dirty, inject `nikki_grant_text` into `DAT_8341f790`, call `CompletePromoLobby(id)`.
    - `kFreeFallbackPick`: set `DAT_830fe3d0 = 1`, inject `nikki_pick_text` into `DAT_8341f790`, and only call `CompletePromoLobby(id)` inside `sub_824EC208` when the player actually completes a lobby pick (leaving `lobby_pending` intact if they back out).
    - `kSilentClaimAllOwned`: call `CompletePromoLobby(id)` silently.

- [ ] **Step 3: Build game target and verify clean compile + link**
  Run CMake build in `wt-041-rel` (output to log file per `CLAUDE.md`).
  Expected: exit 0, zero warnings/errors in new files.

- [ ] **Step 4: Commit**
  ```bash
  git add src/retail/rpo_promo_hooks.h src/retail/rpo_promo_hooks.cpp CMakeLists.txt server/deploy/d4ro.json
  git commit -m "feat(retail): add promo pop-up, Nikki Winter Wonderland, cash boost, and shop hooks"
  ```

---

### Task 9: Full Verification (Suites + Live Local-Server Verification)

**Files:**
- No product changes (verification + bugfix only if a check fails).

- [ ] **Step 1: Run all Go server tests**
  Run: `go test -race ./...` (in `wt-041-rel/server`, logged to file)
  Expected: PASS.

- [ ] **Step 2: Run all C++ `rpo_*` host tests and `rpo_interop`**
  Run the `rpo_*` host test scripts in `wt-041-rel/tests/host/` (logged to file).
  Expected: PASS.

- [ ] **Step 3: Live local-server smoke checks (muted, minimized/isolated scratch userdata — never touching `userdata/`)**
  Verify against a local `d4ro-server` instance configured with `zack_cash_base_pct: 150` and `holiday-2026`:
  1. Sign into DOA Online -> native A-only pop-up appears -> pressing A adds 10,000 Zack Cash and proceeds into DOA Online menu; re-signing in does NOT show the pop-up again.
  2. Enter Zack Shop without Winter Wonderland -> Nikki greets with promo text and Winter Wonderland is owned (persisted after exit/restart).
  3. Repeat on a save that already owns Winter Wonderland -> Nikki greets with fallback text and opens the free lobby picker (`DAT_830fe3d0 = 1`); backing out preserves the promo; picking a lobby grants it for 0 cash and claims Stage 2.
  4. Verify daily Zack Shop reroll persists across UTC day rollover (`profile + 0x4D08` saved when leaving shop without buying).
  5. Verify online match Zack Cash earned (`DAT_8303db44` and `profile + 0x4EC8`) reflects `zack_cash_pct` (150% and 200% test config) while grade points (`DAT_833fdc28`) stay at 100%.

---

## Self-Review Check

- **Spec coverage:** Every section of the spec (5.1 daily shop `00:00 UTC` verification, 5.2 server-configured online Zack Cash multiplier + timed `cash_events`, 5.3 `d4ro.json` + `players.json` + `PROMO_LIST`/`PROMOS`/`PROMO_CLAIM`, 5.4 DOA Online entry pop-up + Nikki Winter Wonderland / fallback picker + edge cases) maps directly to Tasks 1–9.
- **Type consistency:** `TypePromoList`/`kTypePromoList = 60`, `TypePromos`/`kTypePromos = 61`, `TypePromoClaim`/`kTypePromoClaim = 62`, `PromoState` / `ShopDecision` / `ScaleOnlineCash` / `AddZackCashClamped` / `DecideShopPromo` match across Tasks 1–8.
- **Review Focus:** All 5 uncovered failure modes (expired Stage-2 grace, idempotent duplicate claims, malformed wire bounds, backing out of fallback picker, negative/overflowing cash deltas) are explicitly pinned in their owning tasks.
