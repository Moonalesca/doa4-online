# RPO Host Migration (In-Place Room Handoff) Design

**Date:** 2026-12-10  
**Branch:** `rpo-host-migration` (from `0.4.26` at `602c54c6`)  
**Status:** Approved  

---

## 1. Problem & Intent

In retail Dead or Alive 4 Online, when the host of a multi-player room leaves (cleanly via lobby exit or uncleanly via crash/disconnect), the game has built-in peer-to-peer host migration:

1. On a clean leave (`Function_82449A48`), the departing host removes itself from the lobby member table (`0x833F81D0`), broadcasts packet `0x0A` (updated roster with former slot 1 promoted to slot 0) to all remaining members, sends packet `0x0B` to the promoted host, and then calls `XSessionDelete` on its session handle.
2. On an unclean host crash/timeout, remaining peers detect the silent host after DOA4's 20-second (`0x4B0` ticks at 60 Hz) peer heartbeat timeout and promote slot 1 to host.
3. The promoted host (`Function_82447020`, `Function_82447FC8`, `Function_82447D10`):
   - Keeps its old joined session handle (`+0x44`) open while calling `XSessionCreate(HOST)` into a new handle (`+0x1098`).
   - Once `XSessionCreate(HOST)` succeeds, sends P2P migration probes (`0x0C`) to every remaining peer and waits up to 10 seconds for `0x0D` replies (`Function_82446588`).
   - Calls `XSessionDelete` on the old handle (`+0x44`), swaps `+0x44 = +0x1098`, and calls `XSessionJoinRemote` (`0x0005801E`) for the surviving peers.

Currently (through `0.4.26`), the RPO server and client break this flow in three places (verified in `dead_or_alive_4_044.log` at `18:44:05`–`18:45:38` and `20:09:34`):

1. **Server tears down the room on host leave or host expiry:** `rooms.Table.Delete` and `rooms.Table.Expire` remove the entire room from `bySid`, `byToken`, and `byPlayer`, and send `ROOM_GONE` to every remaining member. This immediately breaks `udpside.SameRoom` (blocking all RELAY packets between remaining peers) and calls `matches.OnRoomRemoved` (aborting active matches after 30 seconds even when the departing host was only spectating).
2. **Client leaves the room and clears the carrier before host create:** `OnlineBegin` (`src/retail/rp_live.cpp:2082-2087`) calls `SessionsLeaveJoinedBefore` -> `rpo::live::Report(kTypeRoomLeave, old_sid)`, which posts `ROOM_LEAVE` and calls `Carrier::ClearRoom()`, severing direct and relayed UDP paths to all remaining peers.
3. **Promoted host creates a disconnected solo room:** `BeginGameCreate` generates a brand-new `sid` and sends `ROOM_CREATE(new_sid)`. Every `0x0C` migration probe from the promoted host is dropped by its cleared/solo carrier, causing a 10-second migration stall followed by a 20-second heartbeat timeout that boots everyone out of the lobby.

### Goals
- Keep all remaining players together in the same room seamlessly when the host leaves cleanly (`ROOM_DELETE`) **or** crashes/times out (`Expire()`).
- Keep active matches (including mid-fight P2P transport and server-side match settlement in `matches.Table`) completely uninterrupted when a non-fighting host departs, and settle forfeits accurately when a fighting host departs.
- Allow newly promoted hosts to list the migrated room in `ROOM_SEARCH` with their own `host_number`, session record, and QoS data so new players can join afterward.
- Preserve backwards compatibility with existing `WELCOME` (type 5) handshakes, `d4ro-probe`, and older clients (`0.4.26`).
- Add no configuration migration requirement (`deploy/d4ro.json` and `app.Settings` remain backwards-compatible).

### Non-Goals & Anti-Goals
- **Not** implementing Xbox Live `XSessionMigrateHost` (retail DOA4 does not call it; it uses `XSessionCreate(HOST)` + P2P `0x0A`/`0x0B`/`0x0C`/`0x0D`).
- **Not** changing DOA4's own host-selection order or patching guest migration logic (existing `rpo_match_hooks.cpp` `0x0B` fallback hook remains untouched).
- **Not** allowing a non-host client to hijack a room whose host is still alive and heartbeating (`!hostAbsent`).
- **Not** changing `WELCOME` (type 5) or introducing breaking wire format changes to existing frame types.

---

## 2. Approaches Considered

### Approach 1 — In-Place Room Handoff on `old_sid` + Dedicated `ROOM_CLAIM` (Chosen)
Keep the existing room (`old_sid`, `token`, `bySid`, `byToken`, `byPlayer`, `matches` state) alive on the server in a `hostAbsent` state when the host departs a multi-player room (`len(members) > 1`). The promoted host claims ownership of `old_sid` in place using a new TCP request `ROOM_CLAIM` (type `22`), replying with the existing `ROOM_CREATED` (type `11`) carrying the same `token`.

- **Pros:**
  - Zero disruption to remaining members' UDP carrier, direct paths, RTT windows, custom costume catalogs, or active `matches.Table` state (keyed by `old_sid`).
  - No new server->client push frame type needed: remaining members simply receive standard `MEMBERS` pushes (`flags = 0` while `hostAbsent`, then `flags = 1` on the new host after `ROOM_CLAIM`).
  - `rp_live.cpp` controls the `sid` written into guest `XSESSION_INFO`, and DOA4 does not require `new_sid != old_sid`.
  - Clean separation between `ROOM_CREATE` (brand-new room) and `ROOM_CLAIM` (claiming a `hostAbsent` room the caller is already in).
  - Older clients that lack `ROOM_CLAIM` still function without server errors (they fall back to `ROOM_LEAVE` + `ROOM_CREATE`).
- **Cons:**
  - Requires coordinated server + client updates (safe to deploy server first because rooms are segregated by `build_id` and older clients cleanly leave/recreate).

### Approach 2 — New `sid` Rebind + New `ROOM_MIGRATED` Push
Let the promoted host create a new `sid`, then have the server rebind all remaining players to `new_sid` and push a new `ROOM_MIGRATED` frame.
- **Rejected:** Requires rewriting `r.sid` across `rpo_live.cpp`, `rpo_sessions.cpp`, `s.sent`, `s.matches` (all keyed by `sid`), and adds a new server->client push frame type with no benefit over reusing `old_sid`.

### Approach 3 — Client-Only Auto-Follow
Have the client parse DOA4 P2P `0x0A`/`0x0B` packets and have remaining clients automatically `ROOM_LEAVE` + `ROOM_JOIN` a new room.
- **Rejected:** Fragile against packet loss, splits active fights because `Carrier::ClearRoom()` tears down P2P mid-match, and breaks server-side `matches` settlement for active fights.

---

## 3. Detailed Design

### 3.1 Wire Protocol (`server/internal/wire` & `src/retail/rpo_wire.{h,cpp}`)

Add one new client->server TCP request type in the room range (`10..29`):

- **Type:** `TypeRoomClaim = 22` (`wire::kTypeRoomClaim = 22` in C++)
- **Direction:** Client -> Server
- **Body layout:**
  ```
  u8  sid[8]
  u8  public_slots
  u8  private_slots
  blob16(8192) record
  blob16(4096) qos
  ```
- **Bounds:** Identical to `ROOM_CREATE` (`MaxRecord = 8192`, `MaxQos = 4096`), without `has_token` / `token` (a claim always keeps the existing room's token).
- **Reply:** Existing `ROOM_CREATED` (type `11`): `{ req, status, token }`, or `ACK` (type `9`) with `status = 7` when rate-limited.
  - `status = 0` (`StatusDone`): claim succeeded; `token` is the room's existing 16-byte token. The server delivers the updated `MEMBERS` snapshot (with the new host at index 0, `flags = 1`) **before** queuing `ROOM_CREATED`, matching the existing `ROOM_CREATE`/`ROOM_JOIN` ordering guarantee.
  - `status = 2` (`StatusRefused`): room currently has a live host (`!hostAbsent`, e.g. original host's `ROOM_DELETE` has not arrived yet or another member already claimed it) or claimant's address is at `MaxPerAddr`.
  - `status = 3` (`StatusNoRoom`): `sid` does not exist or claimant is not a member of `sid`.

**Cross-language test vectors:** Add canonical `ROOM_CLAIM` encode/decode and malformed/bound-rejection vectors to `server/testdata/wire_vectors.json` and regenerate `tests/host/rpo_wire_vectors.inc` via `tools/rpo_vectors_to_inc.py`.

**Client wire validation (`src/retail/rpo_client.cpp`):**
- Register `wire::kTypeRoomClaim` in `RequestDecodes()`. (`IsReplyType` / `ReplyDecodes` already accept `kTypeRoomCreated` and `kTypeAck`.)

---

### 3.2 Server Room Table (`server/internal/rooms/rooms.go`)

#### State & Invariants
Add to `Config`:
```go
const DefaultMigrationExpiry = 5 * time.Minute

type Config struct {
    Cap             int
    MaxRooms        int
    MaxPerAddr      int
    Expiry          time.Duration // hosted room heartbeat expiry (default 15s)
    MigrationExpiry time.Duration // host-absent room grace expiry (default 5m)
    Notify          func(Snapshot)
    Rand            io.Reader
}
```
Zero or negative `MigrationExpiry` defaults to `DefaultMigrationExpiry` (`5 * time.Minute`), covering mid-fight host departures (up to several minutes before players return to the lobby and DOA4 promotes the next host).

Add `hostAbsent bool` to `room`:
- **Invariant 1 (non-empty):** Every `r` in `t.bySid` has `len(r.members) >= 1`. Whenever removing a member would leave `len(r.members) == 0`, check `if len(r.members) == 1` **before** mutating `r.members` and call `removeRoom(r)` directly (never invoke `removeMember` or `changed` on an empty slice).
- **Invariant 2 (host & `perAddr` ownership):**
  - When `!r.hostAbsent`: `r.members[0]` is the host; `t.perAddr[r.addrKey]` counts this room.
  - When `r.hostAbsent`: no member is the host (`RoomMember.Host == false` for all members); `t.perAddr` does **not** count this room (`r.addrKey` is cleared when transitioning to `hostAbsent`). This immediately frees the departing host's `perAddr` slot and ensures a same-IP household member claiming the room does not self-collide on `MaxPerAddr`.
  - `removeRoom(r)` decrements `t.perAddr[r.addrKey]` **only when `!r.hostAbsent`**, so `perAddr` accounting stays exact even when `addrKey == ""` in tests.

Add new refusal causes and return types:
```go
const (
    CauseNoRoom  = "no_room"  // status 3: unknown sid or claimant not a member
    CauseHasHost = "has_host" // status 2: room currently has a live host
)

// EvictedHost names a silent host evicted from a multi-player room on Expiry
// while the room stayed alive in hostAbsent state for remaining members.
type EvictedHost struct {
    Number  uint32
    Xuid    uint64
    Sid     [8]byte
    Token   [16]byte
    Version uint64 // snapshot Version of the eviction
}

type ExpireResult struct {
    Gone         []Gone
    EvictedHosts []EvictedHost
}
```

#### Method-by-Method Behavior

| Method | Behavior with `hostAbsent` |
|---|---|
| `changed(r)` | Sets `RoomMember.Host = !r.hostAbsent && i == 0`. |
| `Search(asker, build, max)` | Skips rooms with `r.hostAbsent == true` (unlisted until a new host claims and supplies a fresh `record` with its own `host_number`). |
| `Join(m, sid)` | Checks `byPlayer[m.Number] != nil` (`StatusInRoom`) first, then `r == nil \|\| r.hostAbsent` (`StatusNoRoom`). Existing members reconnecting within `JoinerGrace` still get `StatusInRoom` (stopping client auto-rejoin); new external joiners cannot join a hostless room; dropped members auto-rejoining retry until a new host claims. |
| `LeaveMember(number, sid)` | Returns `(status uint8, left bool, removed uint64)`. If `!r.hostAbsent && r.members[0].Number == number`, unchanged no-op `(StatusDone, false, 0)`. Otherwise, **before** mutating `r.members`: if `len(r.members) == 1`, calls `v := t.removeRoom(r)` and returns `(StatusDone, true, v)` (no `Notify`); else calls `removeMember(r, number)`, notifies remaining members, and returns `(StatusDone, true, 0)`. (`Leave()` wrapper remains unchanged.) |
| `Delete(number, sid)` | If `!r.hostAbsent && r.members[0].Number == number`:<br>• **`len(r.members) > 1`:** removes host (`r.members[0]`), deletes `byPlayer[number]`, decrements `perAddr[r.addrKey]`, clears `r.addrKey`, sets `r.hostAbsent = true`, resets `r.last = t.now()`, notifies remaining members via `t.notify(snap)`, returns `(StatusDone, nil, 0)`.<br>• **`len(r.members) == 1`:** calls `v := t.removeRoom(r)`, returns `(StatusDone, nil, v)` (unchanged solo behavior).<br>Else (joiner or member of a `hostAbsent` room):<br>• If `len(r.members) == 1`: calls `v := t.removeRoom(r)`, returns `(StatusDone, nil, v)` (no `Notify`).<br>• Else: `removeMember`, notifies remaining members, returns `(StatusDone, nil, 0)`. |
| `Start` / `End` / `Heartbeat` | Checks `if r.hostAbsent \|\| r.members[0].Number != number { return StatusNotHost }`. Crucially, an evicted host sending a late `ROOM_HEARTBEAT` gets `StatusNotHost (6)` — **not** `StatusNoRoom (3)` — so its client (`rpo_live.cpp:1592`) does **not** recreate/hijack the migrated room. |
| `DropPlayer(number)` | Returns `(sid [8]byte, removed uint64)`. If `r == nil \|\| (!r.hostAbsent && r.members[0].Number == number)` -> returns `([8]byte{}, 0)`. Otherwise, **before** mutating `r.members`: if `len(r.members) == 1`, calls `v := t.removeRoom(r)` and returns `(r.sid, v)` (no `Notify`); else calls `removeMember`, notifies remaining members, and returns `(r.sid, 0)`. |
| `Expire()` | Returns `ExpireResult` (and delivers `Notify` snapshots for newly-orphaned rooms **after** releasing `t.mu`):<br>• Hosted room (`!r.hostAbsent`) with `now.Sub(r.last) >= t.cfg.Expiry`:<br>&nbsp;&nbsp;– `len(r.members) > 1`: evicts `r.members[0]`, releases `perAddr[r.addrKey]`, clears `r.addrKey`, sets `r.hostAbsent = true`, resets `r.last = now`, computes `snap := t.changed(r)`, appends `snap` to `snaps`, appends `EvictedHost{oldHost.Number, oldHost.Xuid, r.sid, r.token, snap.Version}` to `res.EvictedHosts`.<br>&nbsp;&nbsp;– `len(r.members) == 1`: calls `v := t.removeRoom(r)`, appends `Gone{host.Number, r.sid, ReasonExpired, v}` to `res.Gone` (preserving solo host auto-recreate).<br>• Host-absent room (`r.hostAbsent`) with `now.Sub(r.last) >= t.cfg.MigrationExpiry`:<br>&nbsp;&nbsp;– Calls `v := t.removeRoom(r)`, appends `Gone{m.Number, r.sid, ReasonDeleted, v}` for every remaining member (`ReasonDeleted` prevents clients from endlessly spinning `ROOM_JOIN` on a permanently abandoned room). |
| `ClaimWhy(claimer, addrKey, sid, pub, priv, record, qos)` | Under `t.mu`:<br>1. `r := t.bySid[sid]`; if `r == nil \|\| !r.has(claimer.Number)` -> `StatusNoRoom, CauseNoRoom`.<br>2. If `!r.hostAbsent` -> `StatusRefused, CauseHasHost`.<br>3. If `t.perAddr[addrKey] >= t.cfg.MaxPerAddr` -> `StatusRefused, CausePerAddr`.<br>4. Moves `claimer` to `r.members[0]` (preserving relative order of all other members and updating `claimer`'s `Member` fields).<br>5. Sets `r.hostAbsent = false`, `r.addrKey = addrKey`, `t.perAddr[addrKey]++`, `r.total = min(int(pub)+int(priv), 255)`, `r.record = clone(record)`, `r.qos = clone(qos)`, `r.last = t.now()`.<br>6. `snap := t.changed(r)` (`claimer` has `Host: true`), releases `t.mu`, calls `t.notify(snap)`, returns `(r.token, StatusDone, "")`. |

`SameRoom(token, from, to)` needs **zero changes** — it checks `r := t.byToken[token]; r != nil && from != to && r.has(from) && r.has(to)`, so UDP RELAY stays live continuously across the entire host-absent window and claim!

---

### 3.3 Server Request Side & Match Settlement (`server/internal/reqside/serve.go`)

1. **`parseRequest` & `dispatch` for `wire.TypeRoomClaim`:**
   - Unmarshals `wire.RoomClaim`.
   - Calls `tok, st, why := s.rooms.ClaimWhy(c.member(), c.addr, m.Sid, m.PublicSlots, m.PrivateSlots, m.Record, m.Qos)`.
   - Counters: `room_claims` on `StatusDone`, `room_claim_refused_<why>` on refusal.
   - Replies via `s.replyHeld(c, wire.TypeRoomCreated, wire.RoomCreated{Req: f.Seq, Status: st, Token: tok})`. Because `ClaimWhy` calls `t.notify(snap)` -> `s.onSnapshot` before returning, `MEMBERS` is already queued/written before `ROOM_CREATED`.

2. **`wire.TypeRoomLeave`, `wire.TypeRoomDelete`, and `dropPlayer`:**
   - `TypeRoomLeave`: uses `st, left, removed := s.rooms.LeaveMember(n, m.Sid)`. If `removed != 0` (last member of a `hostAbsent` room left), calls `s.matches.OnRoomRemoved(m.Sid, []uint64{c.sess.Player.Xuid})` and `s.onRemoved(m.Sid, removed)`.
   - `TypeRoomDelete`: when host leaves a multi-player room, `Delete` returns `(StatusDone, nil, 0)`. `s.matches.OnMemberLeft(m.Sid, c.sess.Player.Xuid)` runs (arming forfeit grace if host was fighting, no-op if spectating), `s.clearSentCatalogs(c)` runs, and because `removed == 0`, neither `s.matches.OnRoomRemoved` nor `s.onRemoved` runs — active matches between remaining players continue undisturbed! When the last member deletes a `hostAbsent` room (or a solo host deletes its room), `removed != 0` and cleanup runs as today.
   - `dropPlayer(n)`: uses `sid, removed := s.rooms.DropPlayer(n)`. When `removed != 0` (last member of a `hostAbsent` room timed out after `JoinerGrace`), calls `s.matches.OnRoomRemoved(sid, []uint64{store.XuidBase + uint64(n)})` and `s.onRemoved(sid, removed)`.

3. **`expireTick`, `onEvictedHosts`, and `onGone`:**
   - `expireTick` calls `res := s.rooms.Expire()`.
   - `s.onEvictedHosts(res.EvictedHosts)`:
     - For each `eh`:
       - Calls `s.matches.OnMemberLeft(eh.Sid, eh.Xuid)` (outside `s.mu`; idempotent if TCP already closed, essential if the host hung without closing TCP).
       - Under `s.mu`: guards against a stale-rejoin race (between `Expire()` unlocking `t.mu` and `onEvictedHosts` running, another player could have claimed the room and `eh.Number` rejoined): checks `ss := s.sent[eh.Sid]`; if `ss != nil && !ss.removed && ss.ver > eh.Version && ss.snap != nil` and `ss.snap.Members` currently contains `eh.Number`, **skip** clearing `sentCatalogs` and sending `ROOM_GONE`.
       - Otherwise, if `p := s.players[eh.Number]; p != nil && p.cur != nil`, deletes only `sentCatalogs` entries whose `k.token == eh.Token`, and enqueues `ROOM_GONE{Sid: eh.Sid, Reason: rooms.ReasonExpired}` to `p.cur` **without** calling `s.removedLocked(eh.Sid, ...)` (the room is still live for remaining members!).
       - Outside `s.mu`: calls `s.pruneCatalogIfDisconnected(eh.Number)`.
   - `s.onGone(gs []rooms.Gone, notifyMatches bool)`:
     - `expireTick` calls `s.onGone(res.Gone, true)`; `TypeRoomDelete` calls `s.onGone(gone, false)`.
     - Inside `onGone`, `s.matches.OnRoomRemoved` is collected **only** when `notifyMatches` is `true` **and** `s.removedLocked(g.Sid, g.Version, now)` returned `true`. This handles both solo `ReasonExpired` and unclaimed-orphaned `ReasonDeleted` expirations while never firing `OnRoomRemoved` on a stale `Gone` overtaken by a newly recreated room with the same `sid`.
   - Note on `s.sent[sid]`: for newly-orphaned rooms, `s.rooms.Expire()` already pushed the updated `MEMBERS` snapshot through `onSnapshot`, advancing `s.sent[sid].ver` and replacing `s.sent[sid].snap` with the remaining members. So `EndpointChanged` and `pushLiveCatalog` automatically continue serving only the remaining members.

---

### 3.4 Client Session Table (`src/retail/rpo_sessions.{h,cpp}`)

Keep `LeaveJoinedBefore` intact for existing callers/tests and add four small pure methods to `rpo::sessions::Table`:

1. **`bool HasActiveJoined(uint32_t exclude_object, uint64_t sid) const`**
   - Returns `true` if there is an active joined (`room && !host && !left`) entry with `e.sid == sid` on an object other than `exclude_object`.
2. **`std::vector<uint64_t> LeaveJoinedExcept(uint32_t object, uint64_t keep_sid)`**
   - Marks left and returns `sid`s (ascending by object) of all active joined (`room && !host && !left`) entries where `key != object && e.sid != keep_sid`.
   - Allows `OnlineBegin` to keep the joined handle for `claim_sid` untouched while still leaving any unrelated stale joined handle.
3. **`void MarkJoinedLeft(uint32_t exclude_object, uint64_t sid)`**
   - If `sid != 0`, marks every active joined (`room && !host && !left`) entry with `key != exclude_object && e.sid == sid` as `left = true`.
4. **`void FinishHostCreate(uint32_t object, uint32_t ticket, uint64_t final_sid, uint64_t mark_left_sid)`**
   - If `object` still holds the entry for `ticket`, updates `e.sid = final_sid` (covers the fallback case where `BeginGameCreate` started as a claim for `old_sid` and fell back to `fresh_sid`).
   - Calls `MarkJoinedLeft(object, mark_left_sid)`.
   - Result: when DOA4's `Function_82447FC8` later calls `XSessionDelete` (`82447D10`) on the old joined handle (`+0x44`), `Table::Report(old_obj, kDelete)` sees `e.left == true`, returns `{What::kLeft, old_sid}`, erases `old_obj`, and **never** posts `ROOM_DELETE(old_sid)`.

---

### 3.5 Client Room State Machine (`src/retail/rpo_live.{h,cpp}` & `src/retail/rp_live.cpp`)

#### Claim Eligibility & Handling the `0x0B`-before-`ROOM_DELETE` Race
In real gameplay, a departing host sends P2P `0x0A`/`0x0B` directly over UDP (~10–20 ms) and `ROOM_DELETE` over TCP to the server (~30–60 ms). Thus the promoted host's DOA4 can call `XSessionCreate(HOST)` and send `ROOM_CLAIM(old_sid)` **before** the departing host's `ROOM_DELETE` lands on the server.

To handle both this race **and** clean fallback (if the room already vanished, another peer won the claim, or a player somehow triggered a fresh host create while still in a live hosted room), we implement a bounded claim-with-retry-and-fallback inside `rpo_live.cpp`:

- **Constants & Counters (`rpo_live.h`):**
  - `kClaimRetryMs = 150` (retry backoff while waiting for `hostAbsent`)
  - `kClaimRetryWindowMs = 1500` (max time to retry `ROOM_CLAIM` before falling back; well inside `kHoldMs = 5000`)
  - Add `claims`, `claim_retries`, `claim_fallbacks` (`uint32_t`) to `RoomCounters` for observability and host test assertions.
  - Add `case wire::kTypeRoomClaim: return "claim";` in `TypeName()`.

- **Locking & `Ready(ticket)` (`R83(d)` compliance):**
  - `rp_live.cpp:3182` calls `s.pending.TakeDue(..., rpo::live::Ready)` while holding `State::mu`, so `Ready(ticket)` must **never** acquire `Rooms::mu`.
  - Add a leaf mutex `claim_gate_mu` + `std::map<uint32_t, bool> claim_ready` (empty except while a multi-step claim is held).
  - Lock ordering: `State::mu -> claim_gate_mu`, `Rooms::mu -> claim_gate_mu`; nothing is ever called under `claim_gate_mu` (strict leaf).
  - `Ready(ticket)`:
    1. Check `claim_ready` under `claim_gate_mu`; if found, return `it->second`.
    2. Otherwise, return `c != nullptr && c->Ready(ticket)` (unchanged fast path for normal create/search/join).
  - `ResetRoomsForTest()` clears `claim_ready` under `claim_gate_mu` and resets `r.members_gen = 0`.

- **`MEMBERS` generation counter (prevents tight-loop retry on `MaxPerAddr`):**
  - Add `uint64_t members_gen = 0` to `Rooms`, incremented each time `DrainPushesLocked` accepts a `MEMBERS` push for `r.sid`.
  - Each `Held` claim snapshots `last_attempt_members_gen = r.members_gen` whenever it submits a `ROOM_CLAIM`.
  - Immediate retry (skipping the `150 ms` timer) triggers **only** when `r.members_gen != h.last_attempt_members_gen && r.members && !HasHost(*r.members)` (a *new* hostless `MEMBERS` arrived since our last attempt).

- **Ticket ownership invariant for `Held`:**
  - `h.sub_ticket != 0` **if and only if** `h.sub_ticket` is currently live and untaken in `Client`.
  - Whenever `c->Take(h.sub_ticket, ...)` returns `kReply` or `kFailed`, immediately clear `h.sub_ticket = 0`.
  - Store `uint32_t sub_call_ms` on `Held` (initialized to `call_ms` and updated to `now` on every retry / `kFallback` `Submit`). Step 7 (abandoned tickets) uses `h.sub_call_ms + kExpireMs` so retried/fallback sub-tickets never expire prematurely and leak rooms; `HeldUntil`, `HeldLine`, and `kClaimRetryWindowMs` continue using `h.call_ms`.

- **Flow in `OnlineBegin` (`rp_live.cpp:2063`):**
  1. When `host == true`:
     - `const uint64_t cur = rpo::live::CurrentSid();`
     - `const bool can_claim = cur != 0 && !rpo::live::Hosting() && SessionsHasActiveJoined(c.object, cur);`
     - If `can_claim`:
       - Leave any *other* stale joined rooms via `SessionsLeaveJoinedExcept(c.object, cur)`.
       - Call `BeginGameCreate(c, std::nullopt, settings, Random64(), Random64(), /*claim_sid=*/cur)`.
       - Record `SessionsPutRoom(c.object, call.sid, /*host=*/true, call.ticket)` (with `call.sid == cur`).
     - Else:
       - Exact existing path: `SessionsLeaveJoinedBefore(c.object)` -> `BeginGameCreate(c, std::nullopt, settings, Random64(), Random64())`.

- **Flow in `BeginGameCreate` (`rpo_live.h/.cpp`):**
  - Signature keeps full source compatibility via default parameter:
    `CreateCall BeginGameCreate(const rp::session::CreateRequest& create, std::optional<uint64_t> joined, const rp::session::Settings& settings, uint64_t random_id, uint64_t nonce, std::optional<uint64_t> claim_sid = std::nullopt);`
  - `CreateCall` adds `uint64_t claim_orig_sid = 0; bool left_previous = false;`.
  - When `Hosts(create.flags)` and `claim_sid` is set (`*claim_sid != 0`):
    - Builds `record = SessionRecord(int(Number()), create, nonce, settings)` (`host` key is now **this player's** number).
    - Submits `wire::kTypeRoomClaim` for `*claim_sid` with `pub`, `priv`, `record`, `qos={}` -> `outer_ticket`.
    - Stores `Held` in `r.held[outer_ticket]` with `type = wire::kTypeRoomClaim`, `sid = *claim_sid`, `claim_orig_sid = *claim_sid`, `fallback_sid = SessionId(random_id)`, `sub_ticket = outer_ticket`, `sub_call_ms = now`, `last_attempt_members_gen = r.members_gen`, `claim_stage = ClaimStage::kClaiming`, `record`, `qos`, `pub`, `priv`, `nonce`, `game_create = true`, `host = true`.
    - Increments `r.counters.claims`.
    - **Does NOT clear `r.sid`, `r.member`, `r.members`, `r.member_catalogs`, or `Carrier`.**
    - Sets `claim_ready[outer_ticket] = false` under `claim_gate_mu`.
    - Returns `CreateCall{outer_ticket, /*host=*/true, *claim_sid, nonce, *claim_sid, false}`.

- **Flow in `OnFrame(now)` (`rpo_live.cpp`):**
  - Runs Step 3 (`DrainPushesLocked`) first (updating `r.members` and `r.members_gen`).
  - **Step 4.5 (advance held `kTypeRoomClaim` state machines):**
    - Track `bool fire_room_started = false;` (invoked after releasing `r.mu` if a fallback moves `r.sid` from `0` to `fallback_sid`).
    - Helper `transition_to_fallback(h, bool post_leave)`:
      - If `r.sid != 0 && r.sid != h.sid`: another create/join moved `r.sid` away -> fail immediately (`h.claim_result = kRefusedResult; h.claim_done = true; claim_ready[outer_ticket] = true`) without touching `r.sid` or submitting `ROOM_CREATE`.
      - Otherwise (`r.sid == h.sid || r.sid == 0`):
        - If `r.sid == h.sid && r.member`:
          - If `post_leave`: post `ROOM_LEAVE(h.sid)` and set `r.last_end = Rooms::EndReport{wire::kTypeRoomLeave, h.sid, now}` (R106).
          - `EndRoomLocked(r, h.sid)`.
          - `GateOffLocked(r, "claim fallback", h.sid, lines)`.
          - If `Carrier* k = TheCarrier()`, `k->ClearRoom()`.
        - `h.left_previous = true`; `h.sid = h.fallback_sid`; `h.claim_stage = ClaimStage::kFallback`; `++r.counters.claim_fallbacks`.
        - Submit `wire::kTypeRoomCreate` for `h.fallback_sid` with `h.pub, h.priv, h.record, h.qos` -> `h.sub_ticket`, `h.sub_call_ms = now`.
        - If `h.sub_ticket == 0`: `h.claim_result = kRefusedResult; h.claim_done = true; claim_ready[outer_ticket] = true`.
        - Else: `fire_room_started = fire_room_started || (r.sid == 0);` set `r.sid = h.fallback_sid; r.hosting = r.member = false; r.rejoin = r.rejoin_now = false;` and log `"rooms: claim refused: falling back to fresh create"`.
    - For each `Held` in `r.held` with `type == wire::kTypeRoomClaim && !h.claim_done`:
      1. **Stage `kClaiming`:**
         - Poll `c->Take(h.sub_ticket, &type, &body)`; if `kWaiting`, continue.
         - Clear `h.sub_ticket = 0`.
         - If `kReply && type == kTypeRoomCreated` with `status == 0`:
           - `h.claim_token = m->token; h.claim_result = 0; h.claim_done = true; claim_ready[outer_ticket] = true;`
         - Else if retryable (`(kReply && type == kTypeRoomCreated && status == 2)` OR `(kReply && type == kTypeAck && ack.status == 7)` OR `kFailed`) AND `Since(now, h.call_ms) < kClaimRetryWindowMs` AND `r.sid == h.sid && r.member`:
           - If a new hostless `MEMBERS` already arrived (`r.members_gen != h.last_attempt_members_gen && r.members && !HasHost(*r.members)`), resubmit `ROOM_CLAIM` immediately (staying in `kClaiming`, updating `sub_ticket`, `sub_call_ms`, `last_attempt_members_gen`, `++r.counters.claim_retries`; if `Submit` returns `0`, fall into `kWaitRetry` with `retry_at = now + kClaimRetryMs`).
           - Else enter `ClaimStage::kWaitRetry`, `h.retry_at = now + kClaimRetryMs`.
         - Else (`StatusNoRoom (3)`, past `kClaimRetryWindowMs`, or `r.sid` moved):
           - Call `transition_to_fallback(h, /*post_leave=*/!(kReply && type == kTypeRoomCreated && status == 3))`.
      2. **Stage `kWaitRetry`:**
         - If `r.sid != h.sid || !r.member`: call `transition_to_fallback(h, /*post_leave=*/false)` (fails immediately if `r.sid != 0 && r.sid != h.sid`).
         - Else if `Since(now, h.call_ms) >= kClaimRetryWindowMs`: call `transition_to_fallback(h, /*post_leave=*/true)`.
         - Else if `Reached(now, h.retry_at)` OR (`r.members_gen != h.last_attempt_members_gen && r.members && !HasHost(*r.members)`):
           - Submit `wire::kTypeRoomClaim` -> `t`.
           - If `t == 0`: stay in `kWaitRetry`, `h.retry_at = now + kClaimRetryMs`.
           - Else: `h.sub_ticket = t; h.sub_call_ms = now; h.last_attempt_members_gen = r.members_gen; h.claim_stage = ClaimStage::kClaiming; ++r.counters.claim_retries;`
      3. **Stage `kFallback`:**
         - Poll `c->Take(h.sub_ticket, &type, &body)`; if `kWaiting`, continue.
         - Clear `h.sub_ticket = 0`.
         - Decode `ROOM_CREATED`; save `h.claim_token` & `h.claim_result` (`0` or `kRefusedResult`), `h.claim_done = true`, `claim_ready[outer_ticket] = true`.
  - **Step 6 (`r.rejoin`):** Suppress submitting a `ROOM_JOIN` while any `kTypeRoomClaim` for `r.sid` is held in `r.held`.

- **Flow in `FinishClaim` (via `FinishGameCreate(ticket)`):**
  - `GameCreate(ticket)` returns `CreateCall{ticket, h.host, h.sid, h.nonce, h.claim_orig_sid, h.left_previous}` reflecting the **final** `sid`.
  - `FinishClaim(ticket)`:
    - Removes `claim_ready[ticket]` under `claim_gate_mu`.
    - If `!h.claim_done && h.sub_ticket != 0`: polls `c->Take(h.sub_ticket, ...)` once right here (so a reply arriving between `OnFrame` and `FinishClaim` isn't discarded); if `kReply` with `ROOM_CREATED(status=0)`, resolves `h.claim_done = true; h.claim_result = 0; h.claim_token = m->token; h.sub_ticket = 0;`.
    - If `!h.claim_done` (still waiting at `kHoldMs = 5000ms`):
      - If `h.claim_stage == kFallback`: calls `EndRoomLocked(r, h.sid)`.
      - If `h.sub_ticket != 0`: moves `h` into `r.abandoned[h.sub_ticket]` (without calling `EndRoomLocked` when `h.claim_stage != kFallback`, so the player remains a member of `old_sid` unless a late `ROOM_CREATED(0)` arrives in Step 7).
      - Returns `kRefusedResult`.
    - If `h.claim_result == 0 && r.sid == h.sid`:
      - Sets `r.hosting = true`, `r.member = false`, `r.rejoin = false`, `r.rejoin_now = false`, `r.token = h.claim_token`, `r.last_heartbeat = now`, `r.last_success = {ticket, h.claim_stage == kFallback ? kTypeRoomCreate : kTypeRoomClaim, h.sid}`, `r.room = std::move(h)`, `r.qos_sent = r.room.qos`, `r.joined.reset()`.
      - Calls `DrainPushesLocked(r, *c, lines)` (PR-14b: ensures any `MEMBERS` queued ahead of `ROOM_CREATED` reaches `r.members` and `Carrier` before `XSessionCreate` completes).
      - **Preserves `r.members`, `r.member_catalogs`, `r.bad_catalog_logged`, and `Carrier` untouched.**
      - Calls `GateOnLocked(r, h.claim_stage == kFallback ? "create ok" : "claim ok", r.sid, true, lines)` (setting `r.gate_host = true` so R105 keeps the gate on when remote members leave later).
      - Returns `0`.
    - Else (failed or `r.sid` moved away):
      - If `h.claim_result == 0`: posts `ROOM_DELETE(h.sid)`.
      - If `h.claim_stage == kFallback`: calls `EndRoomLocked(r, h.sid)`.
      - Returns `kRefusedResult`.

- **Flow in `SessionCreateOnline` (`rp_live.cpp:1685`):**
  - Calls `call = GameCreate(ticket)` and `code = FinishGameCreate(ticket)`.
  - If `code == 0 && call->host`:
    - If guest `info`/`nonce` are writable: writes `NonceBytes(call->nonce)` and `InfoBytes(call->sid, Number(), kPlayer)`, then calls `SessionsFinishHostCreate(c.object, ticket, call->sid, call->claim_orig_sid)`.
    - If guest `info`/`nonce` are NOT writable: posts `Report(kTypeRoomDelete, call->sid)`, calls `SessionsMarkJoinedLeft(c.object, call->claim_orig_sid)`, sets `code = kInvalidArg`.
  - If `code != 0`:
    - If `call && call->left_previous && call->claim_orig_sid != 0`: calls `SessionsMarkJoinedLeft(c.object, call->claim_orig_sid)`.
    - Calls `SessionsDropTicket(ticket)`.

- **`Abandon(ticket)`, Step 7 (abandoned tickets), and `UndeliveredCreate(ticket)`:**
  - **`Abandon(ticket)` for `kTypeRoomClaim`:**
    - Erases `claim_ready[ticket]` under `claim_gate_mu`.
    - If `h.claim_done && h.claim_result == 0` (`OnFrame` already consumed `ROOM_CREATED(0)` before `Abandon` ran!): immediately posts `ROOM_DELETE(h.sid)`, increments `r.counters.late_deleted`, logs `"rooms: abandoned claim answered with a delete"`, and if `r.sid == h.sid`, calls `EndRoomLocked(r, h.sid)`, `GateOffLocked(r, "abandoned claim", h.sid, lines)`, and `Carrier::ClearRoom()`.
    - Else:
      - If `h.claim_stage == kFallback`: calls `EndRoomLocked(r, h.sid)`.
      - If `!h.claim_done && h.sub_ticket != 0`: moves `h` into `r.abandoned[h.sub_ticket]`.
  - **Step 7 (abandoned tickets):**
    - Uses `Reached(now, h.sub_call_ms + kExpireMs)` for `h.expired`.
    - Treats late `ROOM_CREATED(status=0)` for `h.type == wire::kTypeRoomClaim` as: posts `ROOM_DELETE(h.sid)` (returning the room to `hostAbsent` if others remain), increments `late_deleted`, and if `r.sid == h.sid`, calls `EndRoomLocked(r, h.sid)`, `GateOffLocked(r, "late claim", h.sid, lines)`, and `Carrier::ClearRoom()`.
  - **`UndeliveredCreate(ticket)`:**
    - Checks `s.type == wire::kTypeRoomCreate || s.type == wire::kTypeRoomClaim` for both posting `ROOM_DELETE(s.sid)` and `GateOffLocked` (`"undelivered claim"` vs `"undelivered create"`).

---

## 4. Verification & Testing Strategy

All verification runs locally inside `C:\Users\fsop1\doa4\wt-host-migration` (Go toolchain `C:\Users\fsop1\tools\go\bin\go.exe`, C++ host tests with `REXSDK_DIR=C:\Users\fsop1\doa4\sdk-041`):

1. **Wire codec & cross-language vectors:**
   - Go (`go test ./internal/wire/...`, including updating `server/internal/wire/wire_test.go` `TestTypeNumbersFollowWire` / `samples()`) and C++ (`run_rpo_wire_test.bat`, including updating `tests/host/rpo_wire_host_test.cpp` `Codecs()`).
   - Verify `ROOM_CLAIM` encode/decode round-trips, empty/max `record` and `qos`, over-limit rejection, short/trailing byte rejection, and Go<->C++ byte identity via `wire_vectors.json` + `rpo_wire_vectors.inc`.
2. **Server room table unit tests (`server/internal/rooms/rooms_test.go`):**
   - Update existing host-teardown assertions (`TestDeleteByTheHostRemovesTheRoom`, `TestExpiryWithoutHeartbeatAtExactly15s`, `TestDropPlayer`, `TestMemberXuidsAndLeaveMember`) for the new multi-player handoff semantics while preserving solo-room destruction assertions.
   - Add tests for:
     - Clean host `Delete` with 1 member (solo -> removed) vs 2+ members (`hostAbsent = true`, `perAddr` released, `MEMBERS` pushed with `Host: false`, hidden from `Search`, `Join` returns `StatusNoRoom` for outsiders and `StatusInRoom` for existing members, `SameRoom` stays `true`).
     - `ClaimWhy`: succeeds for remaining member (`members[0]` becomes claimant with `Host: true`, same `token`, `perAddr` charged to claimant, reappears in `Search` with new `HostNumber`/`Record`, `Heartbeat`/`Start`/`End` accept new host and reject old host with `StatusNotHost`); refuses non-member (`StatusNoRoom`), live-hosted room (`CauseHasHost`), `MaxPerAddr` (`CausePerAddr`), and concurrent second claimant (`CauseHasHost`).
     - Unclean host `Expire`: solo room expires with `Gone(ReasonExpired)`; 2+ member room evicts only silent host into `EvictedHosts`, transitions to `hostAbsent = true`, resets timer for `MigrationExpiry`, notifies remaining members, and refuses evicted host's late `Heartbeat` with `StatusNotHost (6)`.
     - `MigrationExpiry`: `hostAbsent` room survives past `Expiry` (e.g. 60s mid-fight) and expires cleanly at `MigrationExpiry` with `Gone(ReasonDeleted)`.
     - Last member leaving/deleting/dropping from a `hostAbsent` room removes the room cleanly before mutating `r.members` (`removed > 0`, zero leaks in `bySid`/`byToken`/`byPlayer`/`perAddr`).
     - `DropPlayer` on a `hostAbsent` room drops `members[0]`.
3. **Server request-side & end-to-end tests (`server/internal/reqside/serve_test.go`, `server/e2e_test.go`):**
   - Update existing multi-player `ROOM_DELETE`/`Expire` teardown tests and `rooms.Expire()` calls.
   - Add tests for:
     - Full 3-player clean host departure + `ROOM_CLAIM` + `MEMBERS` ordering before `ROOM_CREATED` + `ROOM_SEARCH` showing new host + UDP RELAY uninterrupted throughout.
     - 3-player mid-fight host departure (non-fighting host leaves -> active match settles GP/cash normally -> promoted player claims room).
     - Fighting host leaves (`ROOM_DELETE` or `Expire`) -> `OnMemberLeft` arms forfeit settlement while remaining players keep the room alive.
     - Unclean host crash (`Expire` after 15s) -> evicted host receives `ROOM_GONE(ReasonExpired)` (skipped if it already rejoined), remaining players stay connected via UDP, promoted player claims.
     - Last remaining player drops (`JoinerGrace`) or leaves from a `hostAbsent` room -> `s.matches.OnRoomRemoved` and `s.onRemoved` fire cleanly.
4. **C++ host tests:**
   - `run_rpo_sessions_test.bat`: `HasActiveJoined`, `LeaveJoinedExcept`, `MarkJoinedLeft`, `FinishHostCreate`.
   - `run_rpo_live_rooms_test.bat`:
     - Happy-path claim (`hostAbsent` -> `ROOM_CLAIM` -> `ROOM_CREATED(0)` -> `Hosting() == true`, `CurrentSid() == old_sid`, carrier untouched, `KeepHostedQos` + `ROOM_HEARTBEAT` work, `gate_host == true`).
     - Race path (`ROOM_CLAIM` gets `StatusRefused(2)` / `ACK 7` before hostless `MEMBERS` arrives -> retries on new `MEMBERS` gen / `150ms` -> succeeds without clearing carrier; verifies `MaxPerAddr` refusal does NOT tight-loop when `members_gen` didn't change).
     - Fallback path (`StatusNoRoom(3)` or `StatusRefused(2)` past `1500ms` -> posts `ROOM_LEAVE` with R106 `last_end`, clears carrier, falls back to `ROOM_CREATE(fresh_sid)`, returns `fresh_sid` in `GameCreate`).
     - `Abandon` before reply, `Abandon` after `OnFrame` consumed `ROOM_CREATED(0)`, Step 7 late reply with `sub_call_ms` + `GateOffLocked`, and `UndeliveredCreate` of a `ROOM_CLAIM`.
     - Evicted host receiving heartbeat `ACK 6` (`StatusNotHost`) does **not** recreate the migrated room (contrasted with solo host `ACK 3` recreate).
   - `run_rpo_client_test.bat` & `run_rpo_catalog_test.bat`: verify `kTypeRoomClaim` passes `RequestDecodes` and remote custom costume catalogs survive host migration intact.
