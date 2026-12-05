# DOA ONLINE Custom Costumes Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Enable colour costumes, DOAX2 swimsuits, DOA2U outfits (with hairstyles, underwear buttons, and knock-off accessories), and library packs inside DOA ONLINE rooms — across Single, Survival, Team, Tournament, Tag, Spectators, and the in-room quick picker — with COS 1 retail fill-ins when a viewer lacks a costume and zero dummy slots in any player's own list.

**Architecture:** Bump the `d4ro` TCP wire protocol to `kProto = 2` and add `CATALOG_SET` (type 21) and `MEMBER_CATALOG` (type 53) so every client uploads an opaque <= 32 KB binary catalog of its non-retail costumes (keyed by 20-byte SHA-1 content identities and DOA2U `(U, R)` dimensions) and `d4ro` pushes each peer's catalog over FIFO TCP ahead of `MEMBERS`. On the client, lift `rpo_costume_gate`'s retail-only clamp while keeping 23-character/retail-costume/stage unlock parity, translate remote picks through the owner's catalog (matching local model + variant when owned, COS 1 retail fill-in when missing), drive DOA2U's second list from the picker's `(U, R)` in shared select and in the in-room quick picker, and run `ResyncSceneGenerator` per fight tick whenever any active fighter wears a non-retail costume (`custom_sync`).

**Tech Stack:** C++20 (MSVC / clang-cl, rexglue-sdk, ImGui), Go 1.22+ (`server/` `d4ro` server), Python 3 (test & vector scripts), DOA4 recompiled PowerPC hooks (`REX_HOOK_RAW`).

**Spec:** [docs/superpowers/specs/2026-12-04-rpo-custom-costumes-design.md](file:///C:/Users/fsop1/doa4/wt-i22/docs/superpowers/specs/2026-12-04-rpo-custom-costumes-design.md)

## Global Constraints

- Target codebase is `0.3.10` (`wt-i22`, branch `0.3.9-release-perf`); build and commit on a dedicated feature branch (never directly on the release commit).
- Wire protocol bumped to `kProto = 2` in both `src/retail/rpo_wire.h` and `server/internal/wire/frame.go`; old `kProto = 1` clients are refused with `REFUSE` code 5 (`textProto`).
- `CATALOG_SET` = TCP type `21`, `MEMBER_CATALOG` = TCP type `53`, `kMaxCatalog = 32768` bytes (`MaxCatalog = 32768` in Go); `d4ro` treats catalog bytes as opaque (bounded length only, zero disk persistence).
- `MEMBER_CATALOG` must be enqueued on each recipient's FIFO `outQueue` strictly before `TypeMembers`; retain catalogs across brief TCP drops while a player stays in a room (`JoinerGrace = 30s` / host room `Expiry = 15s`) and push live updates if `CATALOG_SET` arrives while in a room.
- DOA4 indices are 1-byte (`0..254`, `255 = none`): costume counts and model indices are capped at `255` costumes / `254` max model index.
- Retail unlock parity stays intact in DOA ONLINE rooms (23 open retail characters, Alpha-152 `0x10` locked, all retail costumes, all stages including Tag stages).
- Retail-only matches (`custom_sync == false`) must remain byte-identical to `0.3.10`; `custom_sync == true` iff any active fighter wears any non-retail costume (independent of spectators).
- Offline play and lobby-code netplay (`np_session`) must remain untouched; host tests must stay portable (standard library only, registered in `tests/host/posix_manifest.txt`).
- All new C++/Go wire types must have matching test vectors in `server/testdata/wire_vectors.json` and regenerated `tests/host/rpo_wire_vectors.inc`.

## Review Focus

1. **Hostile/corrupt `MEMBER_CATALOG` bytes from a remote peer** (truncated buffer, `charId >= 25`, `underwear == 0` or `> 4`, `rows == 0` or `> 16`, `first_model + U * R > 255`, duplicate `costume_index`, or trailing garbage): decoder must reject cleanly, log once, and treat that peer's catalog as empty (retail fill-in) with zero OOB reads. -> Pinned in **Task 1** and **Task 4**.
2. **Same DOA2U outfit installed with different local model indices or mismatched variant bounds** (e.g., Peer A sends variant `v` on an identity we own locally, or Peer A's `first_model` collides with our different costume's model): resolution must match by 20-byte SHA-1 identity, check `v < local_U * local_R`, and never fall through to an unrelated local custom model. -> Pinned in **Task 1** and **Task 5**.
3. **Mid-room disconnect/reconnect under `JoinerGrace` or host expiry**: Peer A disconnects briefly, Peer B joins during grace, Peer A reconnects and sends `CATALOG_SET` -> Peer B must still receive Peer A's catalog (both from retained cache on join and via live push on `CATALOG_SET`). -> Pinned in **Task 3** and **Task 4**.
4. **Remote peer opens DOA2U second list (`R > 1`) in shared/lockstep select (Tag) when local player has ZERO DOA2U outfits installed**: `doa4_doa2u_select` hooks must still activate via `AnyRemoteOutfits()`, open/scroll/commit using remote `(U, R)`, and keep both peers in lockstep while showing COS 1 locally. -> Pinned in **Task 5**.
5. **Helena Opera / Kokoro Kimonos (`kind == 0`) when viewer did NOT have that Extras box on at startup** (no `extras_copies` reflection/shadow overlay in `chrtwo.afs`) vs **Christie (`kind == 0`)**: Helena/Kokoro must fall back to COS 1 on viewers without `extras_copies` built at startup, while Christie resolves directly to her retail model; live toggling those Extras boxes must be disabled while inside a DOA ONLINE room. -> Pinned in **Task 1** and **Task 5**.

---

## File Map

| File | Responsibility |
|---|---|
| `src/retail/rpo_catalog.h`, `src/retail/rpo_catalog.cpp` (Create) | Pure binary v1 Costume Catalog codec, local catalog builder, peer catalog reverse maps, and `ResolvePick` / `CustomSync` rules |
| `src/retail/rpo_wire.h`, `src/retail/rpo_wire.cpp` (Modify) | Bump `kProto = 2`; add `kMaxCatalog`, `kTypeCatalogSet` (21), `kTypeMemberCatalog` (53), `CatalogSet`, `MemberCatalog` codecs |
| `server/internal/wire/frame.go`, `server/internal/wire/tcp.go` (Modify) | Bump `Proto = 2`; add `TypeCatalogSet`, `TypeMemberCatalog`, `MaxCatalog`, Go codecs |
| `server/testdata/wire_vectors.json`, `tests/host/rpo_wire_vectors.inc` (Modify) | Shared C++/Go wire test vectors for types 21 and 53 |
| `server/internal/rooms/rooms.go`, `server/internal/reqside/serve.go` (Modify) | Server-side opaque catalog store, retention across `JoinerGrace`/host expiry, FIFO `MEMBER_CATALOG` push ahead of `MEMBERS`, live push on mid-room `CATALOG_SET` |
| `src/retail/rpo_client.h`, `src/retail/rpo_client.cpp` (Modify) | Upload `CATALOG_SET` on sign-in/reconnect and live changes; FIFO push queue preserving `MEMBER_CATALOG` ordering before `MEMBERS` |
| `src/retail/rpo_live.h`, `src/retail/rpo_live.cpp` (Modify) | Room-scoped `RoomCatalogs` cache populated in `OnFrame`, pruned on `MEMBERS`/leave, exposed to game hooks |
| `src/retail/rpo_costume_gate.h`, `src/retail/rpo_costume_gate.cpp` (Modify) | Replace retail-only clamp with room-aware `LocalTotalCount` / `PeerTotalCount`, keep unlock parity, drop obsolete `kOverlayText` |
| `src/doa4_doa2u_select.h`, `src/doa4_doa2u_select.cpp` (Modify) | Room-aware `DimsForSlot` + `AnyRemoteOutfits`, plus dedicated quick-picker `Player` state |
| `src/doa4_suits_hooks.cpp`, `src/doa4_doa2u_hooks.cpp`, `src/doa4_select_drawer.cpp` (Modify) | Wire Mode 3 `sub_825237A8` roster translation, shared-select slot resolution, RANDOM pool, quick picker hooks (`sub_8253A8D8` family), and DOA2U second-list sync |
| `src/dead_or_alive_4_app.h`, `src/doa4_menu.cpp` (Modify) | Build local catalog after `InstallLobbyCostumes`, lock Extras costume boxes inside DOA ONLINE rooms, re-upload `CATALOG_SET` on outside-room toggle, remove obsolete overlay |
| `src/retail/rpo_match_hooks.cpp`, `src/retail/rp_hash.cpp` (Modify) | Compute deterministic `custom_sync` per match and run `ResyncSceneGenerator` per fight tick when `custom_sync == true`; optional `sub_8233F8C8` knock-off detach gate if pair verification requires it |
| `tests/host/rpo_catalog_host_test.cpp` + `.bat` (Create), existing `rpo_*` / `doa2u_select` / `server/` tests (Modify) | Unit/host/server tests for every layer |

---

### Task 1: Pure Costume Catalog Codec & Resolution Engine

**Files:**
- Create: `src/retail/rpo_catalog.h`
- Create: `src/retail/rpo_catalog.cpp`
- Create: `tests/host/rpo_catalog_host_test.cpp`
- Create: `tests/host/run_rpo_catalog_test.bat`
- Modify: `tests/host/posix_manifest.txt`
- Modify: `CMakeLists.txt` (add `src/retail/rpo_catalog.cpp` to `dead_or_alive_4` target)

**Interfaces:**
- Consumes: `doa4::costumes::kCharCount`, `doa4::costumes::Applied`, `doa4::library::Entry` (types only, no guest hooks).
- Produces (namespace `doa4::rpo::catalog`):
  - `inline constexpr uint8_t kCatalogVersion = 1;`
  - `inline constexpr size_t kMaxCatalogBytes = 32768;`
  - `enum class EntryKind : uint8_t { kRetailAddition = 0, kCustomAppended = 1, kCustomReplaced = 2 };`
  - `struct CatalogEntry { uint8_t character; EntryKind kind; uint8_t costume_index; uint8_t first_model; uint8_t underwear; uint8_t rows; std::array<uint8_t, 20> identity; uint8_t retail_model; };`
  - `struct Catalog { std::vector<CatalogEntry> entries; };`
  - `std::vector<uint8_t> Encode(const Catalog& cat);` (returns empty vector if invalid or > `kMaxCatalogBytes`)
  - `std::optional<Catalog> Decode(std::span<const uint8_t> bytes);`
  - `struct LocalStartupFacts { bool helena_opera_copies = false; bool kokoro_kimonos_copies = false; std::array<uint8_t, 25> retail_max{}; std::array<uint8_t, 25> retail_first_model{}; std::array<uint32_t, 25> image_records{}; };`
  - `struct LocalIndex { Catalog catalog; /* reverse lookup maps */ };`
  - `LocalIndex BuildLocalIndex(const Catalog& local_cat, const LocalStartupFacts& facts);`
  - `struct PeerLookup { const CatalogEntry* entry = nullptr; uint8_t variant = 0; };`
  - `PeerLookup FindByModel(const Catalog& peer_cat, uint8_t character, uint8_t sender_model);`
  - `const CatalogEntry* FindByCostume(const Catalog& peer_cat, uint8_t character, uint8_t sender_costume);`
  - `struct ResolvedPick { uint8_t model = 0; bool is_non_retail = false; bool used_fill_in = false; };`
  - `ResolvedPick ResolveRemoteModel(const LocalIndex& local, const Catalog* peer_cat, uint8_t character, uint8_t sender_model);`
  - `ResolvedPick ResolveRemoteCostume(const LocalIndex& local, const Catalog* peer_cat, uint8_t character, uint8_t sender_costume, uint8_t variant);`
  - `uint8_t TotalCountFor(const Catalog* cat, uint8_t character, uint8_t retail_max);`
  - `bool MatchNeedsCustomSync(std::span<const ResolvedPick> active_fighters);`

- [ ] **Step 1: Write failing host tests in `tests/host/rpo_catalog_host_test.cpp`**

Cover:
1. `test_roundtrip_empty_and_populated`: empty catalog encodes to `{1, 0}` and decodes identically; populated catalog containing `kRetailAddition` (Christie/Helena/Kokoro), `kCustomAppended` (format 1 colour/swimsuit `U=1,R=1` and format 2 DOA2U `U=4,R=3`), and `kCustomReplaced` round-trips byte-for-byte.
2. `test_decode_rejects_hostile_inputs` *(Review Focus 1)*: wrong version, truncated mid-entry, trailing bytes, `charId >= 25`, `underwear == 0` or `5`, `rows == 0` or `17`, `first_model + U * R > 255`, duplicate `(charId, costume_index)`, unsorted/duplicate `charId`, and `size > kMaxCatalogBytes` all return `std::nullopt`.
3. `test_resolve_same_identity_different_order_and_variant_bounds` *(Review Focus 2)*: Peer A has DOA2U outfit at `costume 10, first_model 31, U=2, R=3`; local PC has the same SHA-1 identity at `costume 18, first_model 90, U=2, R=3` and an unrelated swimsuit at `model 31`. `ResolveRemoteModel(..., 31 + 4)` returns `{model: 94, is_non_retail: true, used_fill_in: false}`. Out-of-bounds variant (`v >= local_U * local_R`) falls back to `retail_first_model[c]` with `used_fill_in: true`.
4. `test_resolve_missing_identity_uses_cos1`: unknown SHA-1 resolves to `retail_first_model[c]` with `{is_non_retail: true, used_fill_in: true}`.
5. `test_resolve_retail_addition_extras_copies_rule` *(Review Focus 5)*: `kRetailAddition` for Helena (`0x7`) and Kokoro (`0xA`) resolves to `retail_model` iff `helena_opera_copies` / `kokoro_kimonos_copies` is true, else `retail_first_model[c]` (`used_fill_in: true`); Christie (`0x14`) resolves directly to `retail_model` even when both copy flags are false.
6. `test_total_count_and_custom_sync`: `TotalCountFor` adds appended entries (ignoring `kCustomReplaced`) capped at `255`; `MatchNeedsCustomSync` returns `false` when all active fighters have `is_non_retail == false` and `true` whenever any active fighter has `is_non_retail == true` (even when `used_fill_in == false`).

Create `tests/host/run_rpo_catalog_test.bat` matching `tests/host/run_rpo_costume_gate_test.bat`, and add `rpo_catalog_host_test.cpp` to `tests/host/posix_manifest.txt`.

- [ ] **Step 2: Run test to verify it fails**

Run: `tests\host\run_rpo_catalog_test.bat`
Expected: FAIL (cannot open `src/retail/rpo_catalog.h`).

- [ ] **Step 3: Implement `src/retail/rpo_catalog.h` and `src/retail/rpo_catalog.cpp` and add to `CMakeLists.txt`**

Follow the exact binary layout in Spec §5.2 (`version=1`, `char_count`, per-character sorted ascending by `charId`, entries in live order). `BuildLocalIndex` builds `(charId, identity) -> local entry` and retail lookups; `ResolveRemoteModel` / `ResolveRemoteCostume` implement Spec §5.3 verbatim (returning `sender_model` directly when `sender_model < image_records[c]` and not covered by a `kCustomReplaced` entry in `peer_cat`).

- [ ] **Step 4: Run test to verify it passes**

Run: `tests\host\run_rpo_catalog_test.bat`
Expected: PASS (exit code 0, all cases pass).

- [ ] **Step 5: Commit**

```powershell
git add src/retail/rpo_catalog.h src/retail/rpo_catalog.cpp tests/host/rpo_catalog_host_test.cpp tests/host/run_rpo_catalog_test.bat tests/host/posix_manifest.txt CMakeLists.txt
git commit -m "feat(rpo): add pure Costume Catalog v1 codec and pick resolver"
```

---

### Task 2: Wire Protocol `kProto = 2` (`CATALOG_SET` & `MEMBER_CATALOG`) in C++, Go, and Shared Vectors

**Files:**
- Modify: `server/internal/wire/frame.go` (`Proto = 2`)
- Modify: `server/internal/wire/tcp.go` (`TypeCatalogSet = 21`, `TypeMemberCatalog = 53`, `MaxCatalog = 32768`, `CatalogSet`, `MemberCatalog`, encode/decode)
- Modify: `server/internal/wire/wire_test.go`, `server/internal/wire/vectors_test.go`
- Modify: `src/retail/rpo_wire.h`, `src/retail/rpo_wire.cpp`
- Modify: `server/testdata/wire_vectors.json`
- Regenerate: `tests/host/rpo_wire_vectors.inc` (via `python tools/rpo_vectors_to_inc.py`)
- Modify: `tests/host/rpo_wire_host_test.cpp`

**Interfaces:**
- Produces (Go `d4ro/internal/wire`):
  - `Proto = 2`, `TypeCatalogSet uint8 = 21`, `TypeMemberCatalog uint8 = 53`, `MaxCatalog = 32768`
  - `type CatalogSet struct { Catalog []byte }` with `EncodeCatalogSet` / `DecodeCatalogSet`
  - `type MemberCatalog struct { Sid [8]byte; Number uint32; Catalog []byte }` with `EncodeMemberCatalog` / `DecodeMemberCatalog`
- Produces (C++ `doa4::rpo::wire`):
  - `kProto = 2`, `kTypeCatalogSet = 21`, `kTypeMemberCatalog = 53`, `kMaxCatalog = 32768`
  - `struct CatalogSet { Bytes catalog; };`
  - `struct MemberCatalog { Sid sid{}; uint32_t number = 0; Bytes catalog; };`
  - `Encode(const CatalogSet&)`, `DecodeCatalogSet(span)`, `Encode(const MemberCatalog&)`, `DecodeMemberCatalog(span)`

- [ ] **Step 1: Add failing Go & C++ wire tests and vector entries**

Add valid + boundary (0 bytes, `MaxCatalog` bytes, `MaxCatalog + 1` refused, truncated, trailing byte) tests in `server/internal/wire/wire_test.go` and `tests/host/rpo_wire_host_test.cpp`, plus golden vectors for `CATALOG_SET` and `MEMBER_CATALOG` (and updated `HELLO` with `proto = 2`) in `server/testdata/wire_vectors.json`.

- [ ] **Step 2: Run Go and C++ wire tests to verify failure**

Run: `go -C server test ./internal/wire/...` and `tests\host\run_rpo_wire_test.bat`
Expected: FAIL (missing `TypeCatalogSet` / `CatalogSet` / `Proto` mismatch).

- [ ] **Step 3: Implement Go & C++ `kProto = 2` and types 21 / 53, then regenerate `rpo_wire_vectors.inc`**

Update `frame.go`, `tcp.go`, `rpo_wire.h`, `rpo_wire.cpp`, and `vectors_test.go`, then run `python tools/rpo_vectors_to_inc.py` to regenerate `tests/host/rpo_wire_vectors.inc`. Update existing Go tests referencing `wire.Proto` if any hardcode `1`.

- [ ] **Step 4: Run wire tests in both Go and C++**

Run: `go -C server test ./internal/wire/...` and `tests\host\run_rpo_wire_test.bat`
Expected: PASS on both sides with shared vector parity.

- [ ] **Step 5: Commit**

```powershell
git add server/internal/wire/ server/testdata/wire_vectors.json src/retail/rpo_wire.h src/retail/rpo_wire.cpp tests/host/rpo_wire_host_test.cpp tests/host/rpo_wire_vectors.inc
git commit -m "feat(wire): bump kProto to 2 and add CATALOG_SET (21) and MEMBER_CATALOG (53)"
```

---

### Task 3: `d4ro` Go Server Catalog Storage, Disconnect Retention & FIFO Push

**Files:**
- Modify: `server/internal/rooms/rooms.go` (add helper `RoomOf(number uint32) (sid [8]byte, token [16]byte, members []uint32, ok bool)` or equivalent read-only query under `t.mu.RLock`)
- Modify: `server/internal/reqside/serve.go`
- Modify: `server/internal/reqside/serve_test.go`
- Modify: `server/e2e_test.go`

**Interfaces:**
- Consumes: Task 2's `wire.TypeCatalogSet`, `wire.TypeMemberCatalog`, `wire.CatalogSet`, `wire.MemberCatalog`, `wire.MaxCatalog`.
- Produces (server behavior):
  - `CATALOG_SET` (21) handled in `dispatch`: rate-limited like other requests (ACK 7), decodes body (ACK 2 if invalid/over `MaxCatalog`), stores opaque slice + increments player `catalogRev` (ACK 0). If the player is currently in a room, pushes `MEMBER_CATALOG` to every other connected member of that room and records `(recipient, sender, token) -> catalogRev` as sent.
  - `queueMembersLocked`: for every recipient `rm` with live `p.cur`, before enqueuing `TypeMembers`, iterates other members in `snap.Members` whose `catalog` is non-empty and whose `catalogRev` was not yet sent to `rm` for `snap.Token`, enqueuing one `TypeMemberCatalog` per such member first on `p.cur.out` (FIFO ahead of `TypeMembers`).
  - Lifetime: player catalog persists across TCP drop while the player remains in a room (`JoinerGrace` / host expiry), and is cleared when the player is both disconnected and removed from all rooms (`dropPlayer`, room expiry/removal callback, or `REPLACED` / disconnect while outside any room).

- [ ] **Step 1: Write failing Go server tests in `server/internal/reqside/serve_test.go`**

Cover:
1. `TestProto1Refused`: `HELLO` with `Proto = 1` receives `REFUSE` code 5.
2. `TestCatalogSetAndFifoBeforeMembers`: Player A uploads `CATALOG_SET`, creates room; Player B uploads `CATALOG_SET`, joins room -> assert Player B receives `MEMBER_CATALOG(A)` strictly **before** `MEMBERS`, and Player A receives `MEMBER_CATALOG(B)` strictly **before** `MEMBERS`; assert a later heartbeat/third join does **not** re-send A's catalog to B.
3. `TestCatalogEmptyAndOversize`: empty catalog is accepted (ACK 0) and produces no `MEMBER_CATALOG` push; malformed/oversize body gets ACK 2 and leaves previous catalog untouched.
4. `TestCatalogRetainedAcrossJoinerGraceAndLiveReconnectPush` *(Review Focus 3)*: Player A is in a room, drops TCP (still within `JoinerGrace`), Player B joins -> B still receives A's retained `MEMBER_CATALOG` before `MEMBERS`; when A reconnects and sends a new `CATALOG_SET`, B receives the updated `MEMBER_CATALOG` live; after `DropPlayer` / room removal while disconnected, A's catalog is cleared.

- [ ] **Step 2: Run Go tests to verify failure**

Run: `go -C server test ./...`
Expected: FAIL (new test cases fail).

- [ ] **Step 3: Implement `RoomOf` in `rooms.go` and catalog storage/push/retention in `serve.go`**

Keep all catalog map access under `s.mu` (never holding `s.mu` across network writes; enqueue onto `p.cur.out` just like `queueMembersLocked`). Clear per-connection sent-catalog tracking when `p.cur` is replaced so a reconnecting client gets fresh `MEMBER_CATALOG` pushes on its next room snapshot.

- [ ] **Step 4: Run full Go server test suite**

Run: `go -C server test -race ./...` (or `go -C server test ./...` if CGO is disabled on Windows)
Expected: PASS across all server packages (`wire`, `rooms`, `reqside`, `udpside`, `app`, `e2e`).

- [ ] **Step 5: Commit**

```powershell
git add server/
git commit -m "feat(server): relay per-member costume catalogs over TCP ahead of MEMBERS"
```

---

### Task 4: Client Catalog Transport & Room Catalog Store (`rpo_client` & `rpo_live`)

**Files:**
- Modify: `src/retail/rpo_client.h`, `src/retail/rpo_client.cpp`
- Modify: `src/retail/rpo_live.h`, `src/retail/rpo_live.cpp`
- Modify: `tests/host/rpo_fake_server.h`
- Modify: `tests/host/rpo_client_host_test.cpp`
- Modify: `tests/host/rpo_live_rooms_host_test.cpp`
- Modify: `tests/host/rpo_live_start_host_test.cpp`
- Modify: `tests/host/run_rpo_live_rooms_test.bat`, `tests/host/run_rpo_live_start_test.bat` (link `rpo_catalog.cpp`)

**Interfaces:**
- Consumes: Task 1's `rpo::catalog::Catalog`, `Decode`, `LocalIndex`, `BuildLocalIndex`; Task 2's `wire::CatalogSet`, `wire::MemberCatalog`, `kTypeCatalogSet`, `kTypeMemberCatalog`.
- Produces:
  - In `rpo::ClientConfig`: `std::vector<uint8_t> initial_catalog;`
  - In `rpo::Client`:
    - `void SetLocalCatalog(std::vector<uint8_t> bytes);` (stores latest encoded catalog; if `link_ == kUp`, posts `CATALOG_SET` immediately; also re-sent automatically after every `WELCOME` on sign-in and reconnect)
    - `bool TakeMemberCatalog(wire::MemberCatalog* out);` (bounded queue sized `kMaxCatalogPushes = 64` so a 16-member room never drops catalogs)
  - In `rpo::live`:
    - `void SetLocalCatalogIndex(catalog::LocalIndex index, std::vector<uint8_t> encoded);` (called once after `InstallLobbyCostumes` before `AtPostSetup`, and again if Extras costume boxes change outside a room)
    - `const catalog::LocalIndex* LocalCatalogIndex();`
    - `std::optional<catalog::Catalog> MemberCatalogCopy(uint32_t number);` (thread-safe lookup from current room's `member_catalogs_`)
    - `bool AnyRemoteOutfits();` (true iff any other current room member's catalog has an entry with `rows > 1 || underwear > 1`)
    - `OnFrame` drains `TakeMemberCatalog` **before** `TakeMembers` on every frame so newly arrived catalogs are always visible before the accompanying `MEMBERS` update.

- [ ] **Step 1: Update `rpo_fake_server.h` for `kProto = 2` + types 21/53, and add failing tests in `rpo_client_host_test.cpp` and `rpo_live_rooms_host_test.cpp`**

Cover:
1. Client sends `CATALOG_SET` immediately after `WELCOME` on initial sign-in AND again after reconnect.
2. `SetLocalCatalog` sends a fresh `CATALOG_SET` while connected.
3. `OnFrame` processes `MEMBER_CATALOG` before `MEMBERS`, stores valid decoded catalogs keyed by `number`, overwrites on live mid-room updates *(Review Focus 3)*, rejects corrupt catalog bytes with one log line and treats peer as empty *(Review Focus 1)*, prunes departed members when `MEMBERS` drops them, and clears all remote catalogs on room leave / new `sid`.
4. `AnyRemoteOutfits()` returns true when a remote peer's catalog has `rows > 1` or `underwear > 1` and false after they leave.

- [ ] **Step 2: Run client and live room host tests to verify failure**

Run: `tests\host\run_rpo_client_test.bat` and `tests\host\run_rpo_live_rooms_test.bat`
Expected: FAIL.

- [ ] **Step 3: Implement catalog upload/receive in `rpo_client.cpp` and room catalog cache in `rpo_live.cpp`**

Ensure `rpo_client.cpp` raises the `MEMBER_CATALOG` push queue cap (`kMaxCatalogPushes = 64`) separately from `kMaxPushes = 16` so a full 16-player room join never trips `push_drops`. Ensure `rpo_live.cpp` protects `member_catalogs_` under its rooms mutex (copied out on read; never holding the mutex across logging or guest calls).

- [ ] **Step 4: Run all `rpo_*` host tests**

Run: `tests\host\run_rpo_client_test.bat`, `tests\host\run_rpo_live_start_test.bat`, `tests\host\run_rpo_live_rooms_test.bat`, `tests\host\run_rpo_live_qos_test.bat`, `tests\host\run_rpo_live_stats_test.bat`
Expected: PASS.

- [ ] **Step 5: Commit**

```powershell
git add src/retail/rpo_client.h src/retail/rpo_client.cpp src/retail/rpo_live.h src/retail/rpo_live.cpp tests/host/
git commit -m "feat(rpo): upload local costume catalog and cache room member catalogs"
```

---

### Task 5: Room Select Parity, Mode 3 Roster Translation & Shared-Select DOA2U Sync

**Files:**
- Modify: `src/retail/rpo_costume_gate.h`, `src/retail/rpo_costume_gate.cpp`
- Modify: `src/doa4_doa2u_select.h`, `src/doa4_doa2u_select.cpp`
- Modify: `src/doa4_suits_hooks.cpp`
- Modify: `src/doa4_doa2u_hooks.cpp`
- Modify: `src/doa4_select_drawer.cpp`
- Modify: `src/dead_or_alive_4_app.h`
- Modify: `src/doa4_menu.cpp`
- Modify: `tests/host/rpo_costume_gate_host_test.cpp`, `tests/host/doa2u_select_host_test.cpp`, `tests/host/random_costume_host_test.cpp`

**Interfaces:**
- Consumes: Task 1's `rpo::catalog` resolver & `BuildLocalIndex`; Task 4's `rpo::live::LocalCatalogIndex`, `MemberCatalogCopy`, `AnyRemoteOutfits`, `SetLocalCatalogIndex`.
- Produces:
  - In `rpo::gate`:
    - `InRoom()` (replaces `RetailOnly()` semantic for room membership while keeping `OnRoomEntered`/`OnRoomLeft` lifecycle; remove `TakeOverlay` / `kOverlayText` retail-only notice).
    - `WriteRoomRow(std::span<uint8_t> row, const RetailSelect& s, const RetailMax& max, const catalog::Catalog* cat)` (sets each open character `c` to `catalog::TotalCountFor(cat, c, max.by_character[c])`, non-open to `min(1, max)`).
    - `WriteRoomSnapshot(std::span<uint8_t> snap, const RetailSelect& s, const RetailMax& max, const catalog::Catalog* own_cat)` (writes `TotalCountFor(own_cat, c, ...)` for open characters into `snap[2 + i]`, keeping `snap[25] = snap[26] = 1`).
    - `RandomPoolForRoom(uint8_t character, uint32_t count, const RetailMax& max, const catalog::Catalog* own_cat)` (allows all locally installed costumes up to `TotalCountFor`).
  - In `doa4::doa2u_select`:
    - `using RemoteDimsFn = std::function<std::optional<Dims>(int player, int character, int costume)>;`
    - `void SetRemoteDimsProvider(RemoteDimsFn fn);` (queried by `DimsForPlayer(guest, player, character, costume)` when in a room; `AnyOutfitsOrRemote()` returns `AnyOutfits() || remote_any()`).
  - In `doa4_suits_hooks.cpp`:
    - Hook `sub_825237A8` (Mode 3 match-start roster copy from `room+271`): before original reads `(charId, sender_model)` for each slot with `slot_xuid != own_xuid`, translate via `catalog::ResolveRemoteModel` (temporarily swapping or patching the copied output arrays after original so `room+271` itself keeps wire bytes intact and the reverse costume walk inside `sub_825237A8` sees a valid local model!). Also check and hook any Mode 3 lobby preview reader of `room+271`.
    - Update `sub_82526B78` hook: in shared select (`kOnlineWord != 0`, `mode != 3`), resolve remote slot `(player_slot, charId, costume, variant)` through `ResolveRemoteCostume` using that slot's peer catalog (verify exact guest offset mapping select slot `0..3` -> room member `xuid` in `sub_82523C18`/`sub_82523E20` before writing the hook!).
    - Update `sub_825211D0` hook: allow custom costumes in the RANDOM pool (`RandomPoolForRoom`); keep `HostDraw31` in Mode 3 and verify/keep lockstep game RNG `sub_824061A0` when both peers run `sub_82523120` in shared Tag select!
    - Record resolved active fighters' `ResolvedPick`s into `rpo::gate::SetMatchCustomSync(bool)` for Task 7.
  - In `dead_or_alive_4_app.h` & `doa4_menu.cpp`:
    - Build & publish `LocalIndex` + encoded catalog right after `InstallLobbyCostumes` (including `extras_built_` startup flags for `helena_opera_copies` and `kokoro_kimonos_copies` and currently enabled Extras boxes).
    - Disable live toggling of `kHelenaOpera`, `kKokoroKimonos`, `kChristieCostume` checkboxes in `doa4_menu.cpp` while `rpo::live::CurrentSid() != 0` (showing a short note `"Leave the DOA ONLINE room to change extra costumes."`); when toggled outside a room, rebuild `LocalIndex` and call `rpo::live::SetLocalCatalogIndex(...)`.

- [ ] **Step 1: Write failing host tests in `rpo_costume_gate_host_test.cpp` and `doa2u_select_host_test.cpp`**

Cover:
1. `WriteRoomRow` & `WriteRoomSnapshot`: open characters get `RetailMax[c] + appended_customs[c]` (capped at 255), non-open / Alpha-152 stay locked, empty catalog matches retail unlock parity identically.
2. `RandomPoolForRoom`: includes installed custom costumes for the importer and stays at retail max for non-importers (zero dummy slots).
3. `doa2u_select` with `ClearOutfits()` (zero local DOA2U outfits) + `SetRemoteDimsProvider` returning `{U=2, R=4}` for remote player slot 1 *(Review Focus 4)*: `OnSelect` opens the 4-row second list on slot 1, `OnOpenList` scrolls and commits `Fold(cursor, u, 2)`, while slot 0 (local player, no outfits) commits immediately on A.

- [ ] **Step 2: Run host tests to verify failure**

Run: `tests\host\run_rpo_costume_gate_test.bat` and `tests\host\run_doa2u_select_test.bat`
Expected: FAIL.

- [ ] **Step 3: Verify exact guest offsets for Tag shared-select slot->XUID and Mode 3 room-UI preview readers, then implement changes across `rpo_costume_gate`, `doa4_doa2u_select`, `doa4_suits_hooks`, `doa4_doa2u_hooks`, `doa4_select_drawer`, `dead_or_alive_4_app.h`, and `doa4_menu.cpp`**

Specifically check `dead_or_alive_4_recomp.19.cpp` (`sub_82523C18`, `sub_82523E20`, `sub_82523120`) for the exact slot-to-XUID table used in shared select, and `dead_or_alive_4_recomp.11.cpp` for any reader of `room+271` outside `sub_825237A8`. Wire `SetMatchCustomSync` from both `sub_825237A8` (Mode 3) and `sub_82523120` (shared select).

- [ ] **Step 4: Run host tests to verify pass**

Run: `tests\host\run_rpo_costume_gate_test.bat`, `tests\host\run_doa2u_select_test.bat`, `tests\host\run_random_costume_test.bat`, `tests\host\run_select_window_test.bat`
Expected: PASS.

- [ ] **Step 5: Commit**

```powershell
git add src/retail/rpo_costume_gate.* src/doa4_doa2u_select.* src/doa4_suits_hooks.cpp src/doa4_doa2u_hooks.cpp src/doa4_select_drawer.cpp src/dead_or_alive_4_app.h src/doa4_menu.cpp tests/host/
git commit -m "feat(rpo): enable custom costumes and DOA2U select sync in DOA ONLINE rooms"
```

---

### Task 6: In-Room Quick "Change Character" Picker (`sub_8253A8D8` Family)

**Files:**
- Create: `src/doa4_quick_picker.h`, `src/doa4_quick_picker.cpp` (pure decision & state logic for the in-room quick picker)
- Create: `tests/host/quick_picker_host_test.cpp`, `tests/host/run_quick_picker_test.bat`
- Modify: `tests/host/posix_manifest.txt`, `CMakeLists.txt`
- Modify: `src/doa4_suits_hooks.cpp` (hooks on `sub_8253A8D8`, `sub_82539538`, `sub_825399A8`, `sub_82539DF0`, `sub_8253A590`, and the quick picker's costume-list drawer found in `recomp.20.cpp:6578-10650`)

**Interfaces:**
- Consumes: Task 5's `rpo::gate::InRoom`, `rpo::live::LocalCatalogIndex`, `doa4::doa2u_select::OnSelect` / `OnOpenList` / `ConfirmVariant` / `DimsAt`, `doa4::select_window::ListWindow` / `RowSprites`, `doa4::random_costume::UniformBelow`, `rpo::gate::HostDraw31`.
- Produces (namespace `doa4::quick_picker`):
  - `struct State { doa2u_select::Player doa2u{}; uint32_t list_prev = 0; uint32_t costume_prev = 0; };`
  - `void Reset(State& s);` (called on `sub_8253A8D8` entry and when `sub_82539538` changes character)
  - `uint32_t CostumeCountFor(uint8_t character, uint8_t retail_max, const rpo::catalog::Catalog* own_cat);` (returns `TotalCountFor`, at least 1)
  - `uint32_t RollRandomCostume(uint32_t count, const std::function<uint32_t()>& draw31);` (uniform over `0..count-1`, replacing the quick picker's save-profile read in `sub_8253A590`)
  - `doa2u_select::SelectStep HandleCostumeFrame(...)` (wraps `doa2u_select::OnSelect` + `OnOpenList` for `sub_825399A8`, writing folded variant `r * U + u` into `r31 + 20` before `sub_82539DF0`)

- [ ] **Step 1: Recon exact quick-picker costume-list drawer and character-unlock checks in `dead_or_alive_4_recomp.20.cpp` (`sub_82539240`..`sub_8253ADF8`)**

Identify the exact function that draws the quick picker's costume rows/labels, the character-grid unlock test in `sub_82539538` / `sub_8253A590`, and the exact pad/button word read by `sub_825399A8`.

- [ ] **Step 2: Write failing host tests in `tests/host/quick_picker_host_test.cpp`**

Cover:
1. `CostumeCountFor` returns `RetailMax[c] + appended_customs[c]` (including > 17 costumes, capped at 255).
2. `RollRandomCostume` draws uniformly across `0..count-1` including custom costumes.
3. `HandleCostumeFrame` opens DOA2U second list on `R > 1`, scrolls up/down with wrap, B closes back to costume list without losing cursor, A commits folded variant `r * U + u`, and `R == 1, U > 1` maps A/X/Y/Start to underwear `0..U-1`.
4. `Reset` clears open DOA2U second list on picker entry or character change.

- [ ] **Step 3: Run test to verify failure**

Run: `tests\host\run_quick_picker_test.bat`
Expected: FAIL.

- [ ] **Step 4: Implement `doa4_quick_picker.h`/`.cpp` and wire the `REX_HOOK_RAW` wrappers in `doa4_suits_hooks.cpp`**

Hook `sub_82539538` and `sub_8253A590` to write `CostumeCountFor` into `r31 + 16` (and unlock all 23 retail characters in the quick picker grid when `InRoom()`), hook `sub_825399A8` / `sub_82539DF0` for DOA2U hairstyles/underwear, and route the quick picker's costume drawer through `select_window` + extended sheet-6 labels so COS. 1..255 and DOA2U second-list rows render cleanly.

- [ ] **Step 5: Run host tests to verify pass**

Run: `tests\host\run_quick_picker_test.bat` and `tests\host\run_doa2u_select_test.bat`
Expected: PASS.

- [ ] **Step 6: Commit**

```powershell
git add src/doa4_quick_picker.* src/doa4_suits_hooks.cpp tests/host/quick_picker_host_test.cpp tests/host/run_quick_picker_test.bat tests/host/posix_manifest.txt CMakeLists.txt
git commit -m "feat(rpo): support custom costumes and DOA2U hairstyles in in-room quick picker"
```

---

### Task 7: Mixed-Match Sync Safety (`custom_sync` + Scene RNG Resync) & Live Two-Copy Verification Gate

**Files:**
- Modify: `src/retail/rpo_match_hooks.cpp` (or `src/retail/rp_hash.cpp` at `kFightSite = 0x82403F4C`)
- Modify: `src/doa4_suits_hooks.cpp` (defense-in-depth `BeginLoaderTick`/`EndLoaderTick` for DOA ONLINE rooms if any path requests a missing model)
- Modify (only if knock-off pair test diverges): `src/doa4_doa2u_hooks.cpp` (suppress kind-0 detach transition in `sub_8233F8C8` when `rpo::gate::MatchCustomSync()`)
- Modify: `src/retail/rpo_config.h`, `CMakeLists.txt` (bump `DOA4_NETPLAY_VERSION` and dev `kBuildId` e.g. `"m1-dev3"`), `server/deploy/d4ro.json` (update served build id)
- Modify: `tests/host/rpo_match_host_test.cpp`

**Interfaces:**
- Consumes: `doa4::rpo::gate::MatchCustomSync()`, `doa4::np::ResyncSceneGenerator` (`src/net/np_digest.h`).
- Produces: Per-fight-tick deterministic scene generator (`0x8357B5C0`) resync whenever `MatchCustomSync() == true`, leaving retail-only matches (`MatchCustomSync() == false`) untouched.

- [ ] **Step 1: Add unit test in `rpo_match_host_test.cpp` verifying `ShouldResyncSceneGenerator(in_room, custom_sync)`**

Assert `true` iff `in_room && custom_sync`; `false` in retail-only rooms and outside rooms.

- [ ] **Step 2: Wire `ResyncSceneGenerator` into DOA ONLINE's fight step (`kFightSite = 0x82403F4C` / `sub_8242F6E0`)**

Right after the fight-site re-seed of `kMainMt` (`0x833F7600`) for `netmatch_frame` (where both fighters and spectators hold identical `kMainMt` and `netmatch_frame`), if `in_room && MatchCustomSync()`, call `ResyncSceneGenerator(base + kMainMt, netmatch_frame, base + kSceneMt)` and log summary counts (`gen_sync_frames`, `gen_sync_locked`) once per match end. Keep `kBuildId` / `DOA4_NETPLAY_VERSION` bumped.

- [ ] **Step 3: Run ALL C++ host tests and Go server tests**

Run: `python tools\run_host_tests.py` and `go -C server test ./...`
Expected: 100% PASS (zero regressions across all existing and new tests).

- [ ] **Step 4: Build the game and Go server**

Run: `tools\np_build.bat` and `go -C server build ./cmd/d4ro-server`
Expected: Clean build, zero errors.

- [ ] **Step 5: Run live two-copy DOA ONLINE pair verification (`tools/rp_pair.py` + `rp_fight_hash.txt`)**

Run and verify `rp_fight_hash.txt` (`side0`, `side1`, `gen`) is equal on every round frame across:
1. **Retail-only control** (`custom_sync == false`, `gen_sync_frames == 0`).
2. **Mixed Single (Mode 3):** colour costume, DOAX2 swimsuit, and DOA2U outfit (non-default hairstyle + underwear button) — holder vs non-holder (verifying COS 1 fill-in and zero dummy slots on non-holder), plus two holders with **different install orders** (e.g., DOA2U+DOAX2 vs DOAX2-only, verifying both see the exact same swimsuit).
3. **Mixed Tag (shared lockstep select):** holder opens and scrolls a DOA2U hairstyle second list while non-holder has zero DOA2U outfits, completes repeated tag-ins/tag-outs with equal fight hashes.
4. **In-room quick picker (`sub_8253A8D8`):** pick a custom costume past COS. 17 and a DOA2U hairstyle/underwear look inside a room lobby, then fight a mixed match.
5. **RANDOM select:** importer rolls custom costumes in Single/Tag RANDOM while non-importer sees retail-only list and COS 1 fill-in.
6. **Spectator join:** 3rd copy joins room and observes custom costume (if owned) or COS 1 fill-in (if not) with matching fight hashes.
7. **DOA2U knock-off accessories gate:** Mixed Single & Tag matches with Leon (glasses), Gen Fu (hat), and Jann Lee (glasses) taking hits that knock the accessory off on the owner's PC while the opponent renders COS 1.
   - If every round frame's `rp_fight_hash.txt` matches -> keep knock-off accessories ON online.
   - If any round frame diverges -> add the `MatchCustomSync()` detach-suppression guard in `sub_8233F8C8` (`src/doa4_doa2u_hooks.cpp`), rebuild, and re-run pair test #7 until every round frame matches.

- [ ] **Step 6: Commit final sync safety, version bump, and verification summary**

```powershell
git add src/ server/ tests/ CMakeLists.txt
git commit -m "feat(rpo): add mixed custom-costume scene RNG sync and pass DOA ONLINE pair gate"
```
