# RPO Host Migration (In-Place Room Handoff) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Keep remaining players together in the same RPO room (with uninterrupted UDP relay/direct paths, custom costume catalogs, and active match settlement) when a room host leaves cleanly (`ROOM_DELETE`) or crashes/times out (`Expire()`).

**Architecture:** When a host departs a multi-player room (`len(members) > 1`), the server keeps the room (`old_sid`, `token`) alive in a `hostAbsent` state for a 5-minute `MigrationExpiry` grace window, unlisted from `ROOM_SEARCH`, while broadcasting normal `MEMBERS` pushes (`flags = 0`). When DOA4 promotes the next host via `XSessionCreate(HOST)`, the client keeps its carrier live and sends a new `ROOM_CLAIM` (TCP type `22`) request to claim `old_sid` in place (with bounded retry for the `0x0B`-before-`ROOM_DELETE` race and clean fallback to `ROOM_LEAVE` + `ROOM_CREATE`), replying with existing `ROOM_CREATED` (type `11`).

**Tech Stack:** Go (`C:\Users\fsop1\tools\go\bin\go.exe`, packages `wire`, `rooms`, `reqside`, root `e2e_test.go`), C++23 (`clang-cl`, host test `.bat` runners with `REXSDK_DIR=C:\Users\fsop1\doa4\sdk-041`), Python 3 (`tools/rpo_vectors_to_inc.py`, `tests/tools/test_np_tools.py`).

**Spec:** [2026-12-10-rpo-host-migration-design.md](../specs/2026-12-10-rpo-host-migration-design.md)

## Global Constraints

- **Worktree & Branch:** All edits happen in `C:\Users\fsop1\doa4\wt-host-migration` on branch `rpo-host-migration` (branched from `0.4.26`). Never edit `C:\Users\fsop1\doa4\doa4-recomp` or `C:\Users\fsop1\doa4\wt-0426`.
- **Commit authorship:** Commit with `--author="Dwreck <91009554+dwreckgg@users.noreply.github.com>"` and no AI attribution lines.
- **Backwards compatibility:** Keep `WELCOME` (type 5) unchanged so `d4ro-probe` and `0.4.26` clients continue working. Do not add required keys to `deploy/d4ro.json` or `app.Settings`.
- **Locking invariants:**
  - Server (`rooms.Table`): `Config.Notify` is always called **after** releasing `t.mu`.
  - Server (`reqside.Server`): `s.rooms` is never called while holding `s.mu`; `s.matches` is called outside `s.mu`.
  - Client (`rpo_live`): `rpo::live::Ready(ticket)` is called under `State::mu` (`R83(d)`) and must **never** acquire `Rooms::mu`; it may only acquire the strict leaf `claim_gate_mu` or call `Client::Ready()`.
- **No non-host hijacking:** `ROOM_CLAIM` succeeds only when `r.hostAbsent == true` and claimant is a current member of `sid`.
- **Solo-room preservation:** A solo room (`len(members) == 1`) still deletes/expires cleanly and allows heartbeat `ACK 3` auto-recreate.

## Review Focus

1. **Evicted host rejoins the same `sid` before `onEvictedHosts` runs:** Between `rooms.Expire()` unlocking `t.mu` (and waiting on `onSnapshot` writes) and `onEvictedHosts` running, another player could claim `sid` and the evicted host could rejoin; `onEvictedHosts` must check `s.sent[eh.Sid]` (version + live member check) and skip sending a stale `ROOM_GONE` or clearing `sentCatalogs`. *(Pinned in Task 3)*
2. **`MaxPerAddr` refusal while `hostAbsent` is already known:** If `ROOM_CLAIM` gets `StatusRefused (2)` because of `MaxPerAddr` while `r.members` already has no host, naive `!HasHost(*r.members)` retry logic would tight-loop at 60 req/s; retry must be gated by `r.members_gen != h.last_attempt_members_gen`. *(Pinned in Task 5)*
3. **`Abandon(ticket)` after `OnFrame` already consumed `ROOM_CREATED(0)`:** If `OnFrame` takes `ROOM_CREATED(0)` from `Client` (`h.sub_ticket == 0`, `h.claim_done == true`) and `Abandon(ticket)` fires before `Complete` calls `FinishGameCreate`, `Abandon` must immediately post `ROOM_DELETE(h.sid)` and clean local room/carrier/gate so the player is not leaked as a non-heartbeating host. *(Pinned in Task 5)*
4. **Concurrent second room start moves `r.sid` while `ROOM_CLAIM` is retrying:** When `kClaiming` or `kWaitRetry` transitions to fallback, if `r.sid != 0 && r.sid != h.sid`, it must fail immediately without submitting `ROOM_CREATE` or clobbering `r.sid`. *(Pinned in Task 5)*
5. **`Expire()` removing an unclaimed `hostAbsent` room overtaken by a recreate of the same `sid`:** `onGone(gs, notifyMatches)` must call `s.matches.OnRoomRemoved` only when `s.removedLocked(g.Sid, g.Version, now)` returned `true` (and for both `ReasonExpired` and `ReasonDeleted` from `Expire()`). *(Pinned in Task 3)*

---

## File Map

| Task | Files | Responsibility |
|---|---|---|
| 1 | `server/internal/wire/tcp.go`, `wire_test.go`, `vectors_test.go`, `server/testdata/wire_vectors.json`, `src/retail/rpo_wire.{h,cpp}`, `src/retail/rpo_client.cpp`, `tests/host/rpo_wire_vectors.inc`, `tests/host/rpo_wire_host_test.cpp`, `tests/host/rpo_client_host_test.cpp` | `TypeRoomClaim = 22` wire codec, Go<->C++ vector sync, `rpo_client` request validation |
| 2 | `server/internal/rooms/rooms.go`, `rooms_test.go` | `hostAbsent` room state, `MigrationExpiry`, `ClaimWhy`, `EvictedHost`/`ExpireResult`, `perAddr` ownership transfer, `LeaveMember`/`Delete`/`DropPlayer` empty-room removal |
| 3 | `server/internal/reqside/serve.go`, `serve_test.go`, `server/e2e_test.go` | `TypeRoomClaim` dispatch, `onEvictedHosts`, `onGone(gs, notifyMatches)`, `LeaveMember`/`Delete`/`dropPlayer` match-settlement & removal hooks, end-to-end migration tests |
| 4 | `src/retail/rpo_sessions.{h,cpp}`, `tests/host/rpo_sessions_host_test.cpp` | `HasActiveJoined`, `LeaveJoinedExcept`, `MarkJoinedLeft`, `FinishHostCreate` |
| 5 | `src/retail/rpo_live.{h,cpp}`, `tests/host/rpo_live_rooms_host_test.cpp`, `tests/host/rpo_catalog_host_test.cpp` | `BeginClaim`/`FinishClaim`, `claim_gate_mu` leaf lock for `Ready`, `OnFrame` retry + fallback state machine, `members_gen`, `sub_call_ms`, `Abandon`/`UndeliveredCreate`, `RoomCounters` |
| 6 | `src/retail/rp_live.cpp` | Wire `OnlineBegin` and `SessionCreateOnline` to claim-or-fallback and `rpo_sessions` helpers; run full test suite and CMake/host build checks |

---

### Task 1: Wire Protocol (`TypeRoomClaim = 22`) in Go, C++, and Cross-Language Vectors

**Files:**
- Modify: `server/internal/wire/tcp.go`
- Modify: `server/internal/wire/wire_test.go`
- Modify: `server/internal/wire/vectors_test.go`
- Regenerate: `server/testdata/wire_vectors.json`
- Modify: `src/retail/rpo_wire.h`
- Modify: `src/retail/rpo_wire.cpp`
- Modify: `src/retail/rpo_client.cpp`
- Regenerate: `tests/host/rpo_wire_vectors.inc`
- Modify: `tests/host/rpo_wire_host_test.cpp`
- Modify: `tests/host/rpo_client_host_test.cpp`

**Interfaces:**
- Produces (Go `d4ro/internal/wire`):
  - `const TypeRoomClaim uint8 = 22`
  - `type RoomClaim struct { Sid [8]byte; PublicSlots uint8; PrivateSlots uint8; Record []byte; Qos []byte }` with `wire` tags `sid`, `public_slots`, `private_slots`, `record`, `qos`
  - `(RoomClaim).Marshal() []byte` and `UnmarshalRoomClaim(b []byte) (RoomClaim, error)`
- Produces (C++ `doa4::rpo::wire`):
  - `inline constexpr uint8_t kTypeRoomClaim = 22;`
  - `struct RoomClaim { Sid sid{}; uint8_t public_slots = 0; uint8_t private_slots = 0; Bytes record; Bytes qos; };`
  - `std::vector<uint8_t> Encode(const RoomClaim&);`
  - `std::optional<RoomClaim> DecodeRoomClaim(std::span<const uint8_t>);`
- Produces (C++ `doa4::rpo::Client`):
  - `RequestDecodes()` accepts `wire::kTypeRoomClaim` via `wire::DecodeRoomClaim(b).has_value()`.

- [ ] **Step 1: Write failing Go wire tests for `TypeRoomClaim`**

In `server/internal/wire/wire_test.go`:
- Add `"room_claim": {TypeRoomClaim, 22}` to `TestTypeNumbersFollowWire` and add `22` to the TCP type slice (`1, 2, ..., 21, 22, 30, ...`).
- Add a `RoomClaim` sample to `samples()` (with non-zero `Sid`, `PublicSlots`, `PrivateSlots`, `Record`, `Qos`) so `TestRoundTrip`, `TestShortAndTrailing`, and `TestVectors` all cover it.
- Add `TestRoomClaimBounds` asserting `UnmarshalRoomClaim` rejects `len(Record) > MaxRecord` (8193) and `len(Qos) > MaxQos` (4097), and accepts empty `Record`/`Qos`.

- [ ] **Step 2: Run Go wire tests to verify failure**

Run: `Set-Location "C:\Users\fsop1\doa4\wt-host-migration\server"; & "C:\Users\fsop1\tools\go\bin\go.exe" test ./internal/wire/...`
Expected: FAIL (`undefined: TypeRoomClaim`, `undefined: RoomClaim`, `undefined: UnmarshalRoomClaim`).

- [ ] **Step 3: Implement `TypeRoomClaim` in `server/internal/wire/tcp.go` and regenerate `wire_vectors.json`**

- Add `TypeRoomClaim uint8 = 22` alongside `TypeCatalogSet = 21`.
- Add `RoomClaim` struct, `encode(w *wr)`, `Marshal() []byte`, and `UnmarshalRoomClaim(b []byte) (RoomClaim, error)` using `w.fixed`/`w.u8`/`w.blob("record", m.Record, MaxRecord)`/`w.blob("qos", m.Qos, MaxQos)`.
- Add `room_claim` case to `vectors_test.go` (if `vectors_test.go` switches on message types) and run:
  `& "C:\Users\fsop1\tools\go\bin\go.exe" test ./internal/wire -run TestVectors -update`

- [ ] **Step 4: Run Go wire tests to verify pass**

Run: `Set-Location "C:\Users\fsop1\doa4\wt-host-migration\server"; & "C:\Users\fsop1\tools\go\bin\go.exe" test -v ./internal/wire/...`
Expected: PASS (0 failures).

- [ ] **Step 5: Regenerate `tests/host/rpo_wire_vectors.inc` and add failing C++ wire + client tests**

- Run: `Set-Location "C:\Users\fsop1\doa4\wt-host-migration"; py -3 -I tools/rpo_vectors_to_inc.py server/testdata/wire_vectors.json tests/host/rpo_wire_vectors.inc`
- In `tests/host/rpo_wire_host_test.cpp`: add `room_claim` to `Codecs()` vector dispatch + add bound/malformed checks (record > 8192 returns empty on `Encode` and `nullopt` on `DecodeRoomClaim`; qos > 4096 same; empty record & qos round-trip).
- In `tests/host/rpo_client_host_test.cpp`: add a test verifying `Client::Submit(wire::kTypeRoomClaim, wire::Encode(RoomClaim{...}))` sends a valid frame and receives `kTypeRoomCreated` (and an invalid empty body increments `encode_failures` and fails).

- [ ] **Step 6: Run C++ wire test to verify failure**

Run: `Set-Location "C:\Users\fsop1\doa4\wt-host-migration"; cmd /c "tests\host\run_rpo_wire_test.bat"`
Expected: FAIL (`kTypeRoomClaim` / `RoomClaim` / `DecodeRoomClaim` undeclared).

- [ ] **Step 7: Implement C++ `RoomClaim` in `src/retail/rpo_wire.{h,cpp}` and register in `src/retail/rpo_client.cpp`**

- Add `kTypeRoomClaim = 22`, `struct RoomClaim`, `Encode(const RoomClaim&)`, and `DecodeRoomClaim(std::span<const uint8_t>)` matching `RoomCreate` without `has_token`/`token`.
- In `src/retail/rpo_client.cpp::RequestDecodes()`: add `case wire::kTypeRoomClaim: return wire::DecodeRoomClaim(b).has_value();`.

- [ ] **Step 8: Run C++ wire, client, and vector tool tests**

Run:
- `cmd /c "tests\host\run_rpo_wire_test.bat"`
- `cmd /c "tests\host\run_rpo_client_test.bat"`
- `py -3 -m unittest tests/tools/test_np_tools.py` (or targeted `test_rpo_wire_vectors_inc`)
Expected: All PASS (0 failures).

- [ ] **Step 9: Commit Task 1**

```powershell
git -C "C:\Users\fsop1\doa4\wt-host-migration" add server/internal/wire/tcp.go server/internal/wire/wire_test.go server/internal/wire/vectors_test.go server/testdata/wire_vectors.json src/retail/rpo_wire.h src/retail/rpo_wire.cpp src/retail/rpo_client.cpp tests/host/rpo_wire_vectors.inc tests/host/rpo_wire_host_test.cpp tests/host/rpo_client_host_test.cpp
git -C "C:\Users\fsop1\doa4\wt-host-migration" commit --author="Dwreck <91009554+dwreckgg@users.noreply.github.com>" -m "feat(wire): add ROOM_CLAIM (type 22) frame in Go, C++, and test vectors"
```

---

### Task 2: Server Room Table Host-Absent Lifecycle & `ClaimWhy` (`server/internal/rooms`)

**Files:**
- Modify: `server/internal/rooms/rooms.go`
- Modify: `server/internal/rooms/rooms_test.go`

**Interfaces:**
- Produces (`d4ro/internal/rooms`):
  - `const DefaultMigrationExpiry = 5 * time.Minute`
  - `const CauseNoRoom = "no_room"`, `const CauseHasHost = "has_host"`
  - `Config.MigrationExpiry time.Duration`
  - `type EvictedHost struct { Number uint32; Xuid uint64; Sid [8]byte; Token [16]byte; Version uint64 }`
  - `type ExpireResult struct { Gone []Gone; EvictedHosts []EvictedHost }`
  - `(*Table).LeaveMember(number uint32, sid [8]byte) (status uint8, left bool, removed uint64)`
  - `(*Table).DropPlayer(number uint32) (sid [8]byte, removed uint64)`
  - `(*Table).Expire() ExpireResult`
  - `(*Table).ClaimWhy(claimer Member, addrKey string, sid [8]byte, pub, priv uint8, record, qos []byte) (token [16]byte, status uint8, cause string)`
  - `(*Table).Claim(claimer Member, addrKey string, sid [8]byte, pub, priv uint8, record, qos []byte) (token [16]byte, status uint8)`

- [ ] **Step 1: Write failing unit tests in `server/internal/rooms/rooms_test.go`**

Update the 4 existing tests that asserted old multi-player host teardown (`TestDeleteByTheHostRemovesTheRoom`, `TestExpiryWithoutHeartbeatAtExactly15s`, `TestDropPlayer`, `TestMemberXuidsAndLeaveMember`) and add new tests:
- `TestHostDeleteMultiPlayerTransitionsToHostAbsent`: host deletes 3-player room -> returns `(StatusDone, nil, 0)`, `Notify` fires with `[B, C]` and `Host: false` for both, `Search` hides room, `Join` returns `StatusNoRoom` for outsider `D` and `StatusInRoom` for `B`, `SameRoom(tok, B, C) == true`, old host `perAddr` slot released (old host can immediately create up to `MaxPerAddr` rooms again).
- `TestHostDeleteSoloRemovesRoom`: solo host delete still removes room with `removed > 0`, `gone == nil`.
- `TestClaimWhySuccessAndRefusals`:
  - `ClaimWhy` on `hostAbsent` room by member `C` (slot 2) moves `C` to `members[0]` with `Host: true`, preserves `B` at `members[1]` with `Host: false`, preserves `token`, charges `perAddr[addrC]`, updates `record`/`qos`/`total`/`last`, reappears in `Search` with `HostNumber == C`, `Heartbeat`/`Start`/`End` accept `C` and return `StatusNotHost` for old host `A` and joiner `B`.
  - Refuses non-member (`StatusNoRoom, CauseNoRoom`), unknown `sid` (`StatusNoRoom, CauseNoRoom`), live-hosted room (`StatusRefused, CauseHasHost`), `MaxPerAddr` exceeded (`StatusRefused, CausePerAddr`), and second concurrent claimant (`StatusRefused, CauseHasHost`).
  - Same-IP household claim succeeds when `MaxPerAddr == 1` because departing host released `perAddr`.
- `TestExpireMultiPlayerEvictsHostAndKeepsRoom`:
  - At `Expiry` (15s), silent host `A` is evicted into `res.EvictedHosts` (with `Number, Xuid, Sid, Token, Version`), `res.Gone` is empty, `Notify` fires AFTER mutex release with `[B, C]` (`Host: false`), `SameRoom(tok, B, C) == true`, late `Heartbeat(A)` returns `StatusNotHost` (6, NOT `StatusNoRoom` 3).
  - Room survives past `2 * Expiry` (mid-fight grace), then at `MigrationExpiry` expires into `res.Gone` with `ReasonDeleted` (2) for `[B, C]` and frees `bySid`/`byToken`/`byPlayer`.
- `TestHostAbsentLastMemberCleanup`:
  - Covers all three paths (`LeaveMember`, `Delete`, `DropPlayer`) on a `hostAbsent` room with 1 remaining member (`members[0]`): each removes the room (`removed > 0`, no empty `Notify`, `bySid`/`byToken`/`byPlayer`/`perAddr` clean). Also verifies `DropPlayer` drops `members[0]` from a 2-member `hostAbsent` room and notifies the remaining member.

- [ ] **Step 2: Run rooms tests to verify failure**

Run: `Set-Location "C:\Users\fsop1\doa4\wt-host-migration\server"; & "C:\Users\fsop1\tools\go\bin\go.exe" test ./internal/rooms/...`
Expected: FAIL (`undefined: ClaimWhy`, `DefaultMigrationExpiry`, etc.).

- [ ] **Step 3: Implement `hostAbsent`, `MigrationExpiry`, `ClaimWhy`, and updated lifecycle methods in `server/internal/rooms/rooms.go`**

Follow spec §3.2 exact invariants:
- `removeRoom(r)` decrements `t.perAddr[r.addrKey]` only when `!r.hostAbsent`.
- In `LeaveMember`, `Delete`, and `DropPlayer`, check `if len(r.members) == 1` **before** mutating `r.members`, calling `t.removeRoom(r)` directly without `t.changed(r)`.
- In `Expire()`, collect `snaps` under `t.mu`, unlock `t.mu`, then deliver `t.notify(snap)` for each snap before returning `ExpireResult`.

- [ ] **Step 4: Run rooms tests to verify pass**

Run: `Set-Location "C:\Users\fsop1\doa4\wt-host-migration\server"; & "C:\Users\fsop1\tools\go\bin\go.exe" test -v -race ./internal/rooms/...`
Expected: PASS (0 failures, no races).

- [ ] **Step 5: Commit Task 2**

```powershell
git -C "C:\Users\fsop1\doa4\wt-host-migration" add server/internal/rooms/rooms.go server/internal/rooms/rooms_test.go
git -C "C:\Users\fsop1\doa4\wt-host-migration" commit --author="Dwreck <91009554+dwreckgg@users.noreply.github.com>" -m "feat(rooms): support host-absent handoff, MigrationExpiry, and ClaimWhy"
```

---

### Task 3: Server Request Side, Evicted Hosts, and Match Settlement Integration (`server/internal/reqside` & `server/e2e_test.go`)

**Files:**
- Modify: `server/internal/reqside/serve.go`
- Modify: `server/internal/reqside/serve_test.go`
- Modify: `server/e2e_test.go`

**Interfaces:**
- Consumes: `wire.TypeRoomClaim`, `wire.RoomClaim`, `wire.UnmarshalRoomClaim` (Task 1); `rooms.ClaimWhy`, `rooms.ExpireResult`, `rooms.EvictedHost`, `rooms.LeaveMember` (3-return), `rooms.DropPlayer` (2-return) (Task 2).
- Produces: TCP dispatch for `TypeRoomClaim` replying with `TypeRoomCreated` (`MEMBERS` delivered before `ROOM_CREATED`), `room_claims` / `room_claim_refused_<why>` counters, `onEvictedHosts`, `onGone(gs, notifyMatches)`.

- [ ] **Step 1: Write failing tests in `server/internal/reqside/serve_test.go` and `server/e2e_test.go`**

Update existing multi-player `ROOM_DELETE`/`Expire` teardown expectations and `rooms.Expire()` calls in `serve_test.go` (around lines 539, 955, 1023, 2372, 2509, 2949), and add new tests:
- `TestRoomClaimCleanHostDeparture` (`serve_test.go`): 3 players (`A, B, C`); `A` sends `ROOM_DELETE`; `B` and `C` receive `MEMBERS([B, C], flags=0)` and NO `ROOM_GONE`; `B` sends `ROOM_CLAIM` -> `B` and `C` receive `MEMBERS([B (flags=1), C (flags=0)])` strictly before `B` receives `ROOM_CREATED(0, same token)`; `ROOM_SEARCH` by `D` lists the room with `HostNumber == B`; counters `room_claims == 1`.
- `TestRoomClaimRefusalCounters` (`serve_test.go`): `has_host`, `no_room`, `per_addr` refusals return expected statuses and increment `room_claim_refused_<why>`.
- `TestHostLeaveMidMatchPreservesSpectatedFightAndForfeitsActiveHost` (`serve_test.go`):
  - Case A: `A` (host, spectating) deletes room while `B vs C` match is confirmed -> `B` and `C` finish and report `MATCH_RESULT` -> `MATCH_SETTLED` settles GP/cash normally, then `B` claims room.
  - Case B: `A` (host, fighting `B`, with `C` spectating) deletes room or expires -> `OnMemberLeft(sid, A)` arms forfeit, `B` reports `forfeit_by_other` and settles, while `B` and `C` stay in `sid` and `B` claims room.
- `TestExpireEvictedHostStaleRejoinGuard` (`serve_test.go`, **Review Focus #1**): `A` evicted by `Expire()`, `B` claims room and `A` rejoins `sid` before `onEvictedHosts` runs -> `onEvictedHosts` sees `A` back in `s.sent[sid].snap.Members` at a newer version and does NOT send a stale `ROOM_GONE` or wipe `A`'s `sentCatalogs`.
- `TestOnGoneStaleRemovalDoesNotAbortRecreatedMatch` (`serve_test.go`, **Review Focus #5**): stale `Gone` (both `ReasonExpired` and `ReasonDeleted`) overtaken by a higher-version room on the same `sid` does NOT call `s.matches.OnRoomRemoved`; genuine `Expire()` `ReasonDeleted` removal of an unclaimed `hostAbsent` room DOES call `s.matches.OnRoomRemoved`.
- `TestHostAbsentLastMemberDropRemovesRoom` (`serve_test.go`): last remaining member of a `hostAbsent` room disconnects and expires `JoinerGrace` (or sends `ROOM_LEAVE`) -> `s.onRemoved` and `s.matches.OnRoomRemoved` fire.
- `TestE2EHostMigrationCleanAndCrash` (`server/e2e_test.go`): Full TCP + UDP end-to-end test: 3 players connect over TCP+UDP, verify UDP RELAY `B <-> C` works before host departure, after host `ROOM_DELETE` (while `hostAbsent`), after `B` sends `ROOM_CLAIM`, and also after an unclean host timeout (`Expire`).

- [ ] **Step 2: Run reqside and e2e tests to verify failure**

Run: `Set-Location "C:\Users\fsop1\doa4\wt-host-migration\server"; & "C:\Users\fsop1\tools\go\bin\go.exe" test ./...`
Expected: FAIL (compile errors on updated `rooms` signatures + missing `TypeRoomClaim` dispatch).

- [ ] **Step 3: Implement request-side changes in `server/internal/reqside/serve.go`**

Follow spec §3.3:
- Add `wire.TypeRoomClaim` to `parseRequest` and `dispatch`.
- Update `TypeRoomLeave` and `dropPlayer` to handle `removed != 0` (`s.matches.OnRoomRemoved` + `s.onRemoved`).
- Implement `onEvictedHosts(evicted []rooms.EvictedHost)` with `s.matches.OnMemberLeft`, stale-rejoin version/member guard under `s.mu`, token-scoped `sentCatalogs` deletion, per-host `ROOM_GONE(ReasonExpired)` (without `s.removedLocked`), and `pruneCatalogIfDisconnected`.
- Update `onGone(gs []rooms.Gone, notifyMatches bool)` so `s.matches.OnRoomRemoved` runs iff `notifyMatches && s.removedLocked(...)`.
- Update `expireTick` to call `res := s.rooms.Expire()`, `s.onEvictedHosts(res.EvictedHosts)`, `s.onGone(res.Gone, true)`.

- [ ] **Step 4: Run entire Go server test suite with `-race`**

Run: `Set-Location "C:\Users\fsop1\doa4\wt-host-migration\server"; & "C:\Users\fsop1\tools\go\bin\go.exe" test -race ./...`
Expected: ALL packages PASS (0 failures).

- [ ] **Step 5: Commit Task 3**

```powershell
git -C "C:\Users\fsop1\doa4\wt-host-migration" add server/internal/reqside/serve.go server/internal/reqside/serve_test.go server/e2e_test.go
git -C "C:\Users\fsop1\doa4\wt-host-migration" commit --author="Dwreck <91009554+dwreckgg@users.noreply.github.com>" -m "feat(reqside): dispatch ROOM_CLAIM and preserve rooms/matches across host departure"
```

---

### Task 4: Client Session Identity Migration Helpers (`src/retail/rpo_sessions`)

**Files:**
- Modify: `src/retail/rpo_sessions.h`
- Modify: `src/retail/rpo_sessions.cpp`
- Modify: `tests/host/rpo_sessions_host_test.cpp`

**Interfaces:**
- Produces (`doa4::rpo::sessions::Table`):
  - `bool HasActiveJoined(uint32_t exclude_object, uint64_t sid) const;`
  - `std::vector<uint64_t> LeaveJoinedExcept(uint32_t object, uint64_t keep_sid);`
  - `void MarkJoinedLeft(uint32_t exclude_object, uint64_t sid);`
  - `void FinishHostCreate(uint32_t object, uint32_t ticket, uint64_t final_sid, uint64_t mark_left_sid);`

- [ ] **Step 1: Write failing host tests in `tests/host/rpo_sessions_host_test.cpp`**

Add test groups:
- `HasActiveJoinedCases`: returns `true` for active joined entry on another object with matching `sid`; `false` for `sid == 0`, same object (`exclude_object`), hosted entry, already-left entry, LOCAL entry, or different `sid`.
- `LeaveJoinedExceptCases`: leaves all active joined entries except `object` and `keep_sid` (ascending by object), keeping `keep_sid` active (`Report` still returns `kPost`).
- `FinishHostCreateClaimSuccess`: `O1` joined `S1`, `O2` put as host `S1` ticket `T2`; `FinishHostCreate(O2, T2, S1, S1)` keeps `O2` posting `S1` (`host=true`), marks `O1` left so `Report(O1, kDelete)` returns `{kLeft, S1}` and erases `O1`.
- `FinishHostCreateFallback`: `O1` joined `S1`, `O2` put as host `S1` ticket `T2`; `FinishHostCreate(O2, T2, S2, S1)` updates `O2`'s `sid` to `S2` and marks `O1` left. Wrong ticket does not overwrite `O2`'s `sid`.
- `MarkJoinedLeftCases`: marks matching joined entries left without touching hosted entries or `exclude_object`; `sid == 0` is a no-op.

- [ ] **Step 2: Run sessions host test to verify failure**

Run: `$env:REXSDK_DIR="C:\Users\fsop1\doa4\sdk-041"; Set-Location "C:\Users\fsop1\doa4\wt-host-migration"; cmd /c "tests\host\run_rpo_sessions_test.bat"`
Expected: FAIL (missing methods on `Table`).

- [ ] **Step 3: Implement the four methods in `src/retail/rpo_sessions.{h,cpp}`**

Follow spec §3.4 cleanly, keeping `LeaveJoinedBefore` untouched.

- [ ] **Step 4: Run sessions host test to verify pass**

Run: `$env:REXSDK_DIR="C:\Users\fsop1\doa4\sdk-041"; Set-Location "C:\Users\fsop1\doa4\wt-host-migration"; cmd /c "tests\host\run_rpo_sessions_test.bat"`
Expected: `PASSED: <N> checks, 0 failures`.

- [ ] **Step 5: Commit Task 4**

```powershell
git -C "C:\Users\fsop1\doa4\wt-host-migration" add src/retail/rpo_sessions.h src/retail/rpo_sessions.cpp tests/host/rpo_sessions_host_test.cpp
git -C "C:\Users\fsop1\doa4\wt-host-migration" commit --author="Dwreck <91009554+dwreckgg@users.noreply.github.com>" -m "feat(rpo_sessions): add host-migration handle tracking helpers"
```

---

### Task 5: Client Room Claim State Machine (`src/retail/rpo_live`)

**Files:**
- Modify: `src/retail/rpo_live.h`
- Modify: `src/retail/rpo_live.cpp`
- Modify: `tests/host/rpo_live_rooms_host_test.cpp`
- Modify: `tests/host/rpo_catalog_host_test.cpp`

**Interfaces:**
- Consumes: `wire::kTypeRoomClaim`, `wire::RoomClaim`, `wire::Encode(RoomClaim)` (Task 1).
- Produces (`doa4::rpo::live`):
  - `inline constexpr uint32_t kClaimRetryMs = 150;`
  - `inline constexpr uint32_t kClaimRetryWindowMs = 1500;`
  - `RoomCounters` gains `uint32_t claims = 0, claim_retries = 0, claim_fallbacks = 0;`
  - `CreateCall` gains `uint64_t claim_orig_sid = 0; bool left_previous = false;`
  - `CreateCall BeginGameCreate(const rp::session::CreateRequest& create, std::optional<uint64_t> joined, const rp::session::Settings& settings, uint64_t random_id, uint64_t nonce, std::optional<uint64_t> claim_sid = std::nullopt);`
  - `uint32_t BeginClaim(uint64_t sid, uint64_t fallback_sid, const rp::meet::Record& record, std::span<const uint8_t> qos, uint8_t pub, uint8_t priv);`
  - `uint32_t FinishClaim(uint32_t ticket);` (dispatched automatically by `FinishGameCreate(ticket)`)

- [ ] **Step 1: Write failing host tests in `tests/host/rpo_live_rooms_host_test.cpp` and `tests/host/rpo_catalog_host_test.cpp`**

Add tests in `rpo_live_rooms_host_test.cpp`:
- `ClaimHappyPath`: join room `S1` -> receive hostless `MEMBERS` -> `BeginGameCreate(..., claim_sid = S1)` sends `ROOM_CLAIM(S1)` without clearing carrier/members -> server replies `MEMBERS(self host=1)` + `ROOM_CREATED(0, same token)` -> `OnFrame` marks `Ready(ticket) == true` -> `FinishGameCreate(ticket) == 0` -> `Hosting() == true`, `CurrentSid() == S1`, `gate::RetailOnly() == true`, remote leave (`Report(kTypeRoomLeave, S1)`) keeps hosting & gate ON (R105), `KeepHostedQos` triggers immediate `ROOM_HEARTBEAT(S1)` carrying new QoS.
- `ClaimRaceRetryOnMembersAndTimer`: `ROOM_CLAIM` gets `StatusRefused (2)` (and `ACK 7`) before hostless `MEMBERS` arrives -> `Ready(ticket)` stays `false`, carrier stays live -> hostless `MEMBERS` arrives (bumping `members_gen`) -> next `OnFrame` retries `ROOM_CLAIM` immediately without waiting 150ms -> succeeds!
- `ClaimMaxPerAddrDoesNotTightLoop` (**Review Focus #2**): hostless `MEMBERS` already present -> `ROOM_CLAIM` gets `StatusRefused (2)` -> advancing `OnFrame` by 16ms ten times sends 0 extra claims until `kClaimRetryMs` (150ms) elapses.
- `ClaimFallbackOnNoRoomAndTimeout`:
  - `StatusNoRoom (3)` -> falls back immediately to `ROOM_CREATE(fallback_sid)` without posting `ROOM_LEAVE`, clears carrier, `GameCreate(ticket)` returns `sid == fallback_sid` and `left_previous == true`, `FinishGameCreate(ticket) == 0` hosts `fallback_sid`.
  - Repeated `StatusRefused (2)` past `kClaimRetryWindowMs` (1500ms) -> posts `ROOM_LEAVE(old_sid)` (setting R106 `last_end`), clears carrier, falls back to `ROOM_CREATE(fallback_sid)`.
- `ClaimFallbackAbortsIfSidMoved` (**Review Focus #4**): while `ROOM_CLAIM(S1)` is in `kWaitRetry`, another `BeginJoin(S2)` moves `r.sid` to `S2` -> `OnFrame` fails the claim cleanly (`Ready == true`, `FinishGameCreate == kRefusedResult`) without submitting `ROOM_CREATE` or clobbering `r.sid == S2`.
- `ClaimAbandonAfterOnFrameSuccess` (**Review Focus #3**): `OnFrame` consumes `ROOM_CREATED(0)` for `ROOM_CLAIM(S1)` (`Ready == true`), then `Abandon(ticket)` runs instead of `FinishGameCreate` -> immediately posts `ROOM_DELETE(S1)`, increments `late_deleted`, clears local room + carrier + costume gate.
- `ClaimAbandonInFlightAndStep7LateSuccess`: `Abandon(ticket)` while `ROOM_CLAIM(S1)` is waiting keeps player in `S1`; when late `ROOM_CREATED(0)` arrives in Step 7 (including for a retried sub-ticket past `call_ms + kExpireMs` but within `sub_call_ms + kExpireMs`), posts `ROOM_DELETE(S1)`, clears local room + carrier, and turns `gate::RetailOnly()` OFF.
- `ClaimUndeliveredCreate`: `FinishGameCreate(ticket) == 0` followed by `UndeliveredCreate(ticket)` posts `ROOM_DELETE(S1)`, clears carrier, turns gate OFF.
- `EvictedHostAck6DoesNotRecreate`: host receives `ROOM_HEARTBEAT` `ACK 6` (`StatusNotHost`) -> `counters.recreates == 0` (no `ROOM_CREATE` posted), contrasted with `ACK 3` (`StatusNoRoom`) recreating a solo room.

Add test in `rpo_catalog_host_test.cpp`:
- `RemoteCatalogSurvivesHostClaim`: join room with peer `P2`'s custom costume catalog cached -> host `P1` leaves (`MEMBERS` drops `P1`, keeps `P2`) -> self claims host via `BeginGameCreate(..., claim_sid = S1)` -> `P2`'s decoded catalog remains present in `MemberCatalogCopy(P2)` throughout and after `FinishGameCreate`.

- [ ] **Step 2: Run live rooms & catalog host tests to verify failure**

Run: `$env:REXSDK_DIR="C:\Users\fsop1\doa4\sdk-041"; Set-Location "C:\Users\fsop1\doa4\wt-host-migration"; cmd /c "tests\host\run_rpo_live_rooms_test.bat"`
Expected: FAIL (`kClaimRetryMs` / `BeginGameCreate` 6th arg / new `RoomCounters` fields undeclared).

- [ ] **Step 3: Implement claim state machine in `src/retail/rpo_live.{h,cpp}`**

Follow spec §3.5 completely (including `claim_gate_mu` leaf lock, `members_gen`, `sub_ticket`/`sub_call_ms` invariant, `TypeName("claim")`, Step 4.5 retry/fallback, Step 6 `rejoin` suppression while claiming, `FinishClaim` single poll + `DrainPushesLocked` + `GateOnLocked`, `Abandon` consumed-success handling, Step 7 `sub_call_ms` + `GateOffLocked`, `UndeliveredCreate`, `ResetRoomsForTest`).

- [ ] **Step 4: Run live rooms, catalog, and QoS host tests to verify pass**

Run:
- `$env:REXSDK_DIR="C:\Users\fsop1\doa4\sdk-041"; Set-Location "C:\Users\fsop1\doa4\wt-host-migration"`
- `cmd /c "tests\host\run_rpo_live_rooms_test.bat"`
- `cmd /c "tests\host\run_rpo_catalog_test.bat"`
- `cmd /c "tests\host\run_rpo_live_qos_test.bat"`
Expected: ALL PASS (0 failures).

- [ ] **Step 5: Commit Task 5**

```powershell
git -C "C:\Users\fsop1\doa4\wt-host-migration" add src/retail/rpo_live.h src/retail/rpo_live.cpp tests/host/rpo_live_rooms_host_test.cpp tests/host/rpo_catalog_host_test.cpp
git -C "C:\Users\fsop1\doa4\wt-host-migration" commit --author="Dwreck <91009554+dwreckgg@users.noreply.github.com>" -m "feat(rpo_live): implement ROOM_CLAIM retry/fallback state machine"
```

---

### Task 6: Stand-In Session Create Wiring (`src/retail/rp_live.cpp`) & Full Verification

**Files:**
- Modify: `src/retail/rp_live.cpp`

**Interfaces:**
- Consumes: `rpo::sessions::Table::{HasActiveJoined, LeaveJoinedExcept, MarkJoinedLeft, FinishHostCreate}` (Task 4); `rpo::live::BeginGameCreate(..., claim_sid)` and `rpo::live::CreateCall::{claim_orig_sid, left_previous}` (Task 5).

- [ ] **Step 1: Add locked session table wrappers and wire `OnlineBegin` & `SessionCreateOnline` in `src/retail/rp_live.cpp`**

- Add `SessionsHasActiveJoined`, `SessionsLeaveJoinedExcept`, `SessionsMarkJoinedLeft`, `SessionsFinishHostCreate` beside `SessionsLeaveJoinedBefore` (`rp_live.cpp:1644`).
- In `OnlineBegin` (`rp_live.cpp:2081-2090`):
  - When `host == true`:
    - `const uint64_t cur = rpo::live::CurrentSid();`
    - `std::optional<uint64_t> claim_sid;`
    - If `cur != 0 && !rpo::live::Hosting() && SessionsHasActiveJoined(c.object, cur)`:
      - `claim_sid = cur;`
      - Leave any *other* joined rooms via `SessionsLeaveJoinedExcept(c.object, cur)` (posting `ROOM_LEAVE` + logging).
    - Else:
      - Existing `SessionsLeaveJoinedBefore(c.object)` loop unchanged.
  - Call `rpo::live::BeginGameCreate(c, joined, settings, Random64(), Random64(), claim_sid)`.
  - Log when a claim is initiated: `stand-in session: claiming {} for host migration` (with `session::IdText(*claim_sid)`).
- In `SessionCreateOnline` (`rp_live.cpp:1691-1740`):
  - On `code == 0 && call->host`:
    - If `info`/`nonce` not writable: `rpo::live::Report(rpo::wire::kTypeRoomDelete, call->sid);` AND `SessionsMarkJoinedLeft(c.object, call->claim_orig_sid);`.
    - Else (success): write `nonce` + `info` for `call->sid`, then `SessionsFinishHostCreate(c.object, ticket, call->sid, call->claim_orig_sid)`.
  - On `code != 0`:
    - If `call && call->left_previous && call->claim_orig_sid != 0`: `SessionsMarkJoinedLeft(c.object, call->claim_orig_sid)`.
    - Existing `SessionsDropTicket(ticket)`.

- [ ] **Step 2: Run full verification suite (Go + all C++ RPO host tests + tool tests + C++ game compile check if configured)**

Run:
1. `Set-Location "C:\Users\fsop1\doa4\wt-host-migration\server"; & "C:\Users\fsop1\tools\go\bin\go.exe" test -race ./...`
2. `$env:REXSDK_DIR="C:\Users\fsop1\doa4\sdk-041"; Set-Location "C:\Users\fsop1\doa4\wt-host-migration"` and run:
   - `tests\host\run_rpo_wire_test.bat`
   - `tests\host\run_rpo_client_test.bat`
   - `tests\host\run_rpo_sessions_test.bat`
   - `tests\host\run_rpo_live_rooms_test.bat`
   - `tests\host\run_rpo_live_qos_test.bat`
   - `tests\host\run_rpo_live_start_test.bat`
   - `tests\host\run_rpo_catalog_test.bat`
   - `tests\host\run_rpo_carrier_test.bat`
   - `tests\host\run_rpo_costume_gate_test.bat`
3. `py -3 -m unittest tests/tools/test_np_tools.py`
4. Verify `rp_live.cpp` compiles cleanly (check existing CMake build directory or syntax-check with `clang-cl` using the project's include paths).

Expected: Every test and compile check passes with 0 failures.

- [ ] **Step 3: Commit Task 6**

```powershell
git -C "C:\Users\fsop1\doa4\wt-host-migration" add src/retail/rp_live.cpp
git -C "C:\Users\fsop1\doa4\wt-host-migration" commit --author="Dwreck <91009554+dwreckgg@users.noreply.github.com>" -m "feat(rp_live): wire host migration claim and fallback into XSessionCreate"
```
