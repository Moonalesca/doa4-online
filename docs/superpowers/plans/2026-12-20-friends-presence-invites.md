# Friends List, Live Presence, Lobby Invites, and Unique Gamertags Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add unique case-insensitive gamertags, persistent friendships, real-time presence, strict public/private lobby slot enforcement, native Xbox 360 lobby invite-join, an Esc overlay **Friends** tab, and in-game toast notifications to DOA4 (`0.4.41`) and `d4ro-server`.

**Architecture:** Extend `d4ro-server` and the client `rpo` TCP stream additively on `kProto = 3` (frame types `80..93`) with instant server-to-client pushes, track public vs. private room slots and invite grants inside `server/internal/rooms`, hook DOA4's native `XUserSetContext` / `XN_LIVE_INVITE_ACCEPTED` / `XInviteGetAcceptedInfo` / `XSessionSearchByID` / `XamUserAreUsersFriends` paths inside `doa4-recomp` (no `rexglue-sdk` changes), and present the system through a pure host-tested view model (`doa4_friends_view`) + ImGui tab (`doa4_friends_tab`) + `NetOverlay` toasts.

**Tech Stack:** Go (`C:\Users\fsop1\tools\go\bin\go.exe`), C++23 (`clang-cl` host tests + CMake game build), Dear ImGui, ReXGlue (`REX_HOOK_RAW`), Monocypher wire MACs, shared JSON wire vectors (`server/testdata/wire_vectors.json`).

**Spec:** [2026-12-20-friends-presence-invites-design.md](file:///C:/Users/fsop1/doa4/wt-0440-fire-audio/docs/superpowers/specs/2026-12-20-friends-presence-invites-design.md)

## Global Constraints

- Work in an isolated git worktree branched from `0.4.41` (`wt-0440-fire-audio` commit `144e912d`); never push, deploy, or touch `userdata/`; `xex/DOA4` is read-only.
- Every commit is authored by `Dwreck <91009554+dwreckgg@users.noreply.github.com>` with no AI attribution lines.
- No `rexglue-sdk` modifications; keep all client changes inside `doa4-recomp`.
- Keep `kProto = 3` and `WELCOME` unchanged; server pushes (`91..93`) only go to sessions that have sent `FRIENDS_SYNC (80)`.
- `d4ro-server` logs counters and errors only — never log gamertags or IP addresses.
- Bounds pinned by spec: `MaxFriends = 100`, `MaxPendingRequests = 50` (each direction), `MaxSearchResults = 20`, invite TTL = `5m`, invite resend cooldown = `15s` per `(inviter, invitee, sid)`, toast queue max = `4`, toast display = `5000 ms`, `"PROBE"` exempt from gamertag uniqueness and search.
- `players.json` is the sole authority for `AppearOffline` and `RoomJoinPolicy`; only local toast toggles (`doa4_friends_notices`, `doa4_friends_online_notices`) save to `dead_or_alive_4.toml`.
- `NetOverlay::NeedsContinuousPaint()` stays `false` (zero offline overhead).
- Every new wire type (`80..93`) has strict Go + C++ encode/decode and round-trip entries in `server/testdata/wire_vectors.json` + `tests/host/rpo_wire_vectors.inc`.

## Review Focus

1. **Uninvited join against private-slots-only room:** A lobby with 2 public + 2 private slots and 2 players already in public slots must never appear in `ROOM_SEARCH` and must reject uninvited `ROOM_JOIN` with `StatusFull`, while an invited friend must join into `SlotPrivate` and leave public occupancy untouched — pinned in Tasks 3 & 4.
2. **Appear Offline leak on sign-in or reconnect:** A player with `AppearOffline = true` in `players.json` signing in or reconnecting must never trigger `online = true` `FRIEND_PRESENCE_PUSH` to friends or a `"<Name> is online"` toast — pinned in Tasks 4 & 6.
3. **Mutual simultaneous friend requests & live rename:** Sending a friend request to someone who already requested you must auto-accept symmetrically with zero leftover pending entries; renaming to a free gamertag must release the old name, keep all friendships intact, and push the new name to online friends — pinned in Tasks 2 & 4.
4. **Expired invite / closed room / host migration race:** Clicking Join on an expired invite or gone room must fail cleanly at `ROOM_LOOKUP` with an inline message without queuing `XN_LIVE_INVITE_ACCEPTED`; a valid invite across `ROOM_CLAIM` host migration must still succeed and return the new host's `XSESSION_INFO` — pinned in Tasks 3 & 7.
5. **Legacy `0.4.41` client & `d4ro-probe` compatibility:** A `0.4.41` client that never sends `FRIENDS_SYNC` must receive zero `91..93` pushes; running `d4ro-probe` twice back-to-back with `"PROBE"` must pass both runs and never surface `"PROBE"` in `FRIEND_SEARCH` — pinned in Tasks 2 & 4.

---

### Task 0: XEX Recon Verification (Read-Only Gate)

**Files:**
- Create: `notes/plans/2026-12-20-friends-recon.md` (workspace-level recon note; read-only inspection of `generated/default/dead_or_alive_4_recomp.*.cpp`)

**Interfaces:**
- Consumes: Spec Section 5.8 recon items 1–4.
- Produces: Verified tables and exact guest addresses/layouts consumed by Tasks 6 and 7:
  1. Exact mapping of DOA4's 20 `XUserSetContext(0, 0x8001, val)` (`val` 0..11) + `0x800A` (`X_CONTEXT_GAME_MODE`) values to `rpo::friends::Activity` (`0..11`).
  2. Exact `(public_slots, private_slots)` values DOA4 passes to `XSessionCreate (0xFB/0x000B0010)` for host-created lobbies with private slots, plus confirmation of whether DOA4 can modify slots mid-lobby (and if so, which function/address).
  3. Exact input/output buffer layout of `sub_82963790` (`XInviteGetAcceptedInfo`, `XMsgInProcessCall(0xFC, 0x00058023)`) and `XSessionSearchByID` (`0xFB/0x000B001B`, 20-byte request struct).
  4. Exact register/stack contract around the single `__imp__XamUserAreUsersFriends` caller (`generated/default/dead_or_alive_4_recomp.81.cpp:24923`) and `sub_82449A48` screen-safety behavior on `XN_LIVE_INVITE_ACCEPTED (0x02000002)`.

- [ ] **Step 1: Inspect all 20 `X_CONTEXT_PRESENCE` (`0x8001`) call sites in `generated/default/`**

Trace each caller of `sub_8278FD08(user, 32769, val)` and its paired `0x800A` / `kGameModeAddr (0x83035CC0)` writes; record every `(presence_id, game_mode_id) -> Activity` row in `notes/plans/2026-12-20-friends-recon.md`.

- [ ] **Step 2: Inspect `XSessionCreate` (`0x000B0010`) callers and lobby-settings slot edits**

Confirm how DOA4 splits `public_slots` vs `private_slots` when hosting with private slots (including 100% private lobbies), and check whether changing max players or private slots in the lobby settings screen calls `XSessionCreate`, updates QoS, or writes a guest struct directly.

- [ ] **Step 3: Inspect `sub_82963790` (`0xFC/0x00058023`), `0xFB/0x000B001B`, `sub_82449A48`, and `dead_or_alive_4_recomp.81.cpp:24923`**

Document exact byte offsets for:
- `XMsgInProcessCall(0xFC, 0x00058023)` request buffer (`sub_82963600` marshaling of `user_index` and `XINVITE_INFO*` destination pointer, 84-byte `XINVITE_INFO` writeback).
- `XSessionSearchByID (0xFB, 0x000B001B)` 20-byte request `{user_index +0, sid +4, results_size +12, results_ptr +16}`.
- `sub_829A3Bxx` (`dead_or_alive_4_recomp.81.cpp:24923`) enclosing function address and arguments to `__imp__XamUserAreUsersFriends` (`r3=user_index, r4=xuids_ptr, r5=count, r6=result_bool_ptr, r7=overlapped`).
- Which game states `sub_82449A48` accepts vs rejects for `XN_LIVE_INVITE_ACCEPTED`.

- [ ] **Step 4: Verify recon completeness**

Confirm all four sections in `notes/plans/2026-12-20-friends-recon.md` have concrete hex offsets and zero open questions before proceeding to Task 1.

---

### Task 1: Wire Protocol `80..93` (Go + C++ + Shared Vectors)

**Files:**
- Modify: `server/internal/wire/tcp.go`
- Modify: `server/internal/wire/wire_test.go`
- Modify: `server/internal/wire/vectors_test.go`
- Modify: `server/testdata/wire_vectors.json`
- Modify: `src/retail/rpo_wire.h`
- Modify: `src/retail/rpo_wire.cpp`
- Modify: `tests/host/rpo_wire_vectors.inc` (generated via `python tools/rpo_vectors_to_inc.py`)
- Modify: `tests/host/rpo_wire_host_test.cpp`

**Interfaces:**
- Consumes: Existing `wire` / `doa4::rpo::wire` framing (`kProto = 3`), `RoomEntry`, `Sid`, `str15`.
- Produces:
  - Constants (Go `Type*` / C++ `kType*`):
    - `80` `FriendsSync` (empty), `81` `FriendsState`, `82` `FriendSearch`, `83` `FriendSearchResult`, `84` `FriendAction`, `85` `FriendActionResult`, `86` `PresenceSet`, `87` `FriendInvite`, `88` `FriendInviteResult`, `89` `RoomLookup`, `90` `RoomLookupResult`, `91` `FriendPresencePush`, `92` `FriendEventPush`, `93` `FriendInvitePush`.
  - Shared structs in both Go (`server/internal/wire`) and C++ (`doa4::rpo::wire`):
    - `FriendEntry{Number u32, Xuid u64, Name str15, Flags u8, Activity u8, Sid [8]byte, PubSlots u8, PrivSlots u8, FilledPub u8, FilledPriv u8, EffectiveCap u8}`
      - `FriendEntry` flag bits: `0=Online`, `1=InRoom`, `2=InMatch`, `3=SameBuild`, `4=InviteOnly`, `5=HasInvite`.
    - `FriendReqEntry{Number u32, Name str15}`
    - `FriendInviteEntry{Sid [8]byte, InviterNumber u32, InviterName str15, PubSlots u8, PrivSlots u8, FilledPub u8, FilledPriv u8, EffectiveCap u8, ExpiresS u16}`
    - `FriendSearchHit{Number u32, Name str15, Relation u8}` (`0=None, 1=Friend, 2=Outgoing, 3=Incoming`)
  - Action op codes (`1..8`: `ReqByName, ReqByNum, Accept, Decline, Cancel, Remove, AcceptAll, DeclineAll`), action status codes (`0=Ok, 1=AutoAccepted, 2=NotFound, 3=Self, 4=AlreadyFriend, 5=AlreadyRequested, 6=ListFull, 7=TargetFull, 8=TooManyPending, 9=Gone, 10=Invalid`), invite status codes (`0=Ok, 1=NotInRoom, 2=RoomFull, 3=NotFriend, 4=Offline, 5=AlreadyInRoom, 6=Cooldown`), lookup status codes (`0=Ok, 1=NoRoom, 2=Full, 3=InviteOnly, 4=WrongBuild`), privacy flag bits (`0=AppearOffline, 1=InviteOnlyRooms, 2=PersistOptions`), event codes (`1=ReqReceived, 2=ReqAccepted, 3=ReqDeclined, 4=ReqCancelled, 5=FriendRemoved`).
  - Bounds: `MaxFriends = 100`, `MaxFriendReqs = 50`, `MaxFriendInvites = 32`, `MaxFriendSearch = 20`.
  - Pure `Marshal()`/`Unmarshal*()` (Go) and `Encode(T)`/`DecodeT(span)` (C++).

- [ ] **Step 1: Write failing Go wire round-trip & bounds tests in `server/internal/wire/wire_test.go`**

Add `TestFriendsWireRoundTripAndBounds`: assert round-trip equality for all 14 new message structs (`80..93`), rejection of trailing bytes, rejection of counts above `MaxFriends (100)` / `MaxFriendReqs (50)` / `MaxFriendInvites (32)` / `MaxFriendSearch (20)`, rejection of `RoomLookupResult` with `HasRoom` flag mismatched against trailing `RoomEntry`, and rejection of unknown flag/op bits where bounded.

- [ ] **Step 2: Run Go wire tests to confirm failure**

Run: `C:\Users\fsop1\tools\go\bin\go.exe test ./internal/wire -run TestFriendsWire -v` (in `server/`)
Expected: FAIL (undefined types `FriendsSync`, `FriendsState`, etc.)

- [ ] **Step 3: Implement Go wire types `80..93` in `server/internal/wire/tcp.go` and add vectors to `server/testdata/wire_vectors.json`**

Implement strict big-endian codecs matching existing `tcp.go` helpers (`putStr15`/`getStr15`, `RoomEntry` helper), add one canonical vector per new frame type (`80..93`) to `server/testdata/wire_vectors.json`, and wire them into `server/internal/wire/vectors_test.go`.

- [ ] **Step 4: Run Go wire & vector tests to confirm pass**

Run: `C:\Users\fsop1\tools\go\bin\go.exe test ./internal/wire -v` (in `server/`)
Expected: PASS

- [ ] **Step 5: Regenerate `tests/host/rpo_wire_vectors.inc` and add failing C++ host tests in `tests/host/rpo_wire_host_test.cpp`**

Run: `py -3 tools/rpo_vectors_to_inc.py`
Add round-trip, vector, and over-bound tests in `tests/host/rpo_wire_host_test.cpp` for all 14 types `80..93`.
Run: `tests\host\run_rpo_wire_test.bat`
Expected: FAIL (compile error: missing `kTypeFriendsSync` etc.)

- [ ] **Step 6: Implement C++ wire types `80..93` in `src/retail/rpo_wire.h` and `src/retail/rpo_wire.cpp`**

Implement pure `Encode` and `Decode*` matching Go byte-for-byte (empty vector on bound violation, `std::nullopt` on malformed/truncated/trailing input).

- [ ] **Step 7: Run C++ wire host test to verify byte-for-byte parity**

Run: `tests\host\run_rpo_wire_test.bat`
Expected: PASS (0 failures, all shared vectors match)

- [ ] **Step 8: Commit**

```bash
git add server/internal/wire/tcp.go server/internal/wire/wire_test.go server/internal/wire/vectors_test.go server/testdata/wire_vectors.json src/retail/rpo_wire.h src/retail/rpo_wire.cpp tests/host/rpo_wire_vectors.inc tests/host/rpo_wire_host_test.cpp
git commit -m "feat(wire): add friends, presence, invite, and room-lookup frames (80..93)"
```

---

### Task 2: Server Unique Gamertags, Duplicate Rollout & Persistent Friends Store

**Files:**
- Modify: `server/internal/store/store.go`
- Modify: `server/internal/store/store_test.go`
- Modify: `server/internal/reqside/handshake.go`
- Modify: `server/internal/reqside/handshake_test.go`

**Interfaces:**
- Consumes: `server/internal/names.Check`, existing `store.Store` atomic `save()`.
- Produces:
  - `store.ErrNameTaken` (mapped in `handshake.go` to `RefuseName (2)` with exact text `"That gamertag is already taken. Pick another in Esc > Online."`).
  - `store.ProbeName = "PROBE"` (case-insensitive exemption from `nameOwners` and `SearchPlayers`).
  - `store.FriendSnapshot`, `store.SearchHit`, `store.PrivacyOptions{AppearOffline bool, RoomJoinPolicy uint8}`, `store.FriendActionOutcome{Status uint8, TargetNumber uint32, TargetName string, PeerEvent uint8}`.
  - Methods on `*store.Store`:
    - `SignIn(pub [32]byte, name string) (Player, error)` — enforces case-insensitive uniqueness via `nameOwners`, swaps ownership on rename, returns `ErrNameTaken` on collision.
    - `PlayerByNumber(num uint32) (Player, bool)` / `PlayerByName(name string) (Player, bool)`
    - `FriendsOf(num uint32) (friends []Player, incoming []Player, outgoing []Player, privacy PrivacyOptions, ok bool)`
    - `SendFriendRequest(fromNum, targetNum uint32) (FriendActionOutcome, error)`
    - `SendFriendRequestByName(fromNum uint32, targetName string) (FriendActionOutcome, error)`
    - `AcceptFriendRequest(selfNum, fromNum uint32) (FriendActionOutcome, error)`
    - `DeclineFriendRequest(selfNum, fromNum uint32) (FriendActionOutcome, error)`
    - `CancelFriendRequest(selfNum, targetNum uint32) (FriendActionOutcome, error)`
    - `RemoveFriend(selfNum, friendNum uint32) (FriendActionOutcome, error)`
    - `AcceptAllRequests(selfNum uint32) (accepted []Player, remaining int, err error)`
    - `DeclineAllRequests(selfNum uint32) (declined []uint32, err error)`
    - `SearchPlayers(selfNum uint32, prefix string, isOnline func(uint32) bool) []SearchHit`
    - `SetPrivacy(num uint32, p PrivacyOptions) error`
    - `Privacy(num uint32) (PrivacyOptions, bool)`

- [ ] **Step 1: Write failing store & handshake tests**

In `server/internal/store/store_test.go`:
- `TestUniqueGamertagsCaseInsensitive`: Player 1 claims `"Dwreck"`, Player 2 signing in as `"dwreck"` gets `ErrNameTaken`; Player 1 renames to `"Kasumi"`, then Player 2 succeeds claiming `"dwreck"`.
- `TestDuplicateUpgradeMigrationOldestWins`: Seed `players.json` with Player 10 (`"Ryu"`) and Player 25 (`"ryu"`). On `Open()`, Player 10 re-signs in cleanly as `"Ryu"`; Player 25 gets `ErrNameTaken` with `"ryu"` (and stored record untouched on disk) until signing in with `"Hayabusa"`.
- `TestProbeExemptFromUniquenessAndSearch` *(Review Focus #5)*: Two different keys sign in as `"PROBE"` and `"probe"` — both succeed; `SearchPlayers(p1, "PR", nil)` returns 0 probe matches.
- `TestFriendsGraphLifecycleAndCaps`: send, duplicate, self, not-found, accept, decline, cancel, remove, `MaxFriends=100` cap, `MaxPendingRequests=50` cap, `AcceptAll` stopping at `MaxFriends`, persistence across `Close()`+`Open()` with dangling/asymmetric repair.
- `TestMutualRequestAutoAccepts` *(Review Focus #3)*: A requests B, then B requests A → returns `StatusAutoAccepted`, both appear in each other's `Friends`, both pending lists empty.
- `TestRenameUpdatesOwnerAndKeepsFriends` *(Review Focus #3)*: A and B are friends; A renames; `FriendsOf(B)` returns A's `Number` with A's new `Name`.
- `TestSearchPlayersPrefixAndRelations`: case-insensitive prefix match, excludes self, returns `None`/`Friend`/`Outgoing`/`Incoming`, caps at 20, trims whitespace, rejects empty prefix.

In `server/internal/reqside/handshake_test.go`:
- `TestHandshakeRefusesTakenGamertag`: second key with existing name receives `REFUSE` code `2` with exact text `"That gamertag is already taken. Pick another in Esc > Online."`.

- [ ] **Step 2: Run Go tests to confirm failure**

Run: `C:\Users\fsop1\tools\go\bin\go.exe test ./internal/store ./internal/reqside -run "TestUniqueGamertags|TestDuplicateUpgrade|TestProbeExempt|TestFriendsGraph|TestMutualRequest|TestRenameUpdates|TestSearchPlayers|TestHandshakeRefusesTaken" -v` (in `server/`)
Expected: FAIL

- [ ] **Step 3: Implement unique gamertags & friends persistence in `server/internal/store/store.go` and map `ErrNameTaken` in `server/internal/reqside/handshake.go`**

Add `Friends`, `IncomingRequests`, `OutgoingRequests`, `AppearOffline`, `RoomJoinPolicy` (`omitempty`) to `record`, rebuild `nameOwners` sorted by ascending `Number` on `Open()`, enforce symmetric invariants on load and on every atomic `save()`, exempt `"PROBE"` case-insensitively from `nameOwners` and `SearchPlayers`, and map `store.ErrNameTaken` in `handshake.go` to `RefuseName` with exact copy.

- [ ] **Step 4: Run Go store, handshake, and `d4ro-probe` tests**

Run: `C:\Users\fsop1\tools\go\bin\go.exe test ./internal/store ./internal/reqside ./cmd/d4ro-probe -v` (in `server/`)
Expected: PASS (including `TestProbeSignsIn`)

- [ ] **Step 5: Commit**

```bash
git add server/internal/store/store.go server/internal/store/store_test.go server/internal/reqside/handshake.go server/internal/reqside/handshake_test.go
git commit -m "feat(server): enforce unique case-insensitive gamertags and persist friends graph"
```

---

### Task 3: Server Public vs. Private Lobby Slots & Invite Grants (`rooms.go`)

**Files:**
- Modify: `server/internal/rooms/rooms.go`
- Modify: `server/internal/rooms/rooms_test.go`

**Interfaces:**
- Consumes: `rooms.Table`, `rooms.Member`, `wire.EncodeRecord`/`DecodeRecord` (or local `Record` helper in `rooms` to rewrite `open_public`, `open_private`, `filled_public`, `filled_private` keys).
- Produces:
  - `rooms.SlotKind` (`SlotPublic = 0`, `SlotPrivate = 1`), `rooms.StatusInviteOnly uint8 = 8`, `rooms.InviteTTL = 5 * time.Minute`, `rooms.InviteCooldown = 15 * time.Second`.
  - `rooms.RoomSlotInfo{Sid [8]byte, HostNumber uint32, Build string, PubSlots, PrivSlots, FilledPub, FilledPriv, EffectiveCap uint8, Started bool, HostAbsent bool}`.
  - `rooms.LookupResult{Status uint8, Listing Listing, Slots RoomSlotInfo, HasInvite bool}`.
  - Methods on `*rooms.Table`:
    - `CreateWhy` / `ClaimWhy`: store `pubSlots`, `privSlots`, `effectiveCap = min(pub+priv, cfg.Cap)` (fallback `pubSlots = cfg.Cap` if `pub+priv == 0`), assign host `SlotPublic` if `pubSlots > 0` else `SlotPrivate`; preserve active `invites` and remaining members' slots on `ClaimWhy`.
    - `Join(m Member, sid [8]byte)`: enforce total `< effectiveCap`; if `m.Number` holds an unexpired invite in `r.invites`, admit to `SlotPrivate` if `filledPriv < privSlots` else `SlotPublic` if `filledPub < pubSlots` and delete invite; if uninvited, require `filledPub < pubSlots` and admit to `SlotPublic` (never `SlotPrivate`).
    - `Search(asker uint32, build string, max int) []Listing`: exclude rooms with `filledPub >= pubSlots` or `len(members) >= effectiveCap`; rewrite `open_public`, `open_private`, `filled_public`, `filled_private` in returned `Listing.Record`.
    - `Invite(inviterNum, inviteeNum uint32, sid [8]byte) (slots RoomSlotInfo, status uint8)`: verify `inviterNum` is a member of `sid` (host or non-host), room not `hostAbsent`, `len(members) < effectiveCap`, `inviteeNum` not already a member, and `now - lastSent >= InviteCooldown`; store `{inviterNum, now + InviteTTL}` and return live `RoomSlotInfo`.
    - `Lookup(asker uint32, build string, sid [8]byte, hostInviteOnly bool) LookupResult`: checks room existence, build match, invite grant, `hostInviteOnly` (returns `StatusInviteOnly` when uninvited), and public-slot availability (returns `StatusFull` when uninvited and `filledPub >= pubSlots`); rewrites `Record` slot counts when returning `Listing`.
    - `PlayerRoom(num uint32) (RoomSlotInfo, bool)` and `HasValidInvite(sid [8]byte, num uint32) bool` and `ActiveInvitesFor(num uint32) []ActiveInvite` (for `FRIENDS_STATE` and `FRIEND_PRESENCE_PUSH`).
    - `UpdateSlots(hostNum uint32, sid [8]byte, pub, priv uint8) bool` (if Task 0 identifies mid-lobby slot modification).

- [ ] **Step 1: Write failing rooms tests in `server/internal/rooms/rooms_test.go`**

Add tests:
- `TestPrivateSlotsNeverConsumedByUninvited` *(Review Focus #1)*: Host creates room with `pub=2, priv=2` (`Cap=6`). Host takes `SlotPublic` (1/2 pub, 0/2 priv). Uninvited P2 joins → `SlotPublic` (2/2 pub, 0/2 priv). `Search(P3)` returns 0 rooms. Uninvited `Join(P3)` returns `StatusFull`. Host (or P2!) calls `Invite(P2, P3, sid)` → `StatusDone`; `Join(P3)` succeeds into `SlotPrivate` (2/2 pub, 1/2 priv). Uninvited `Join(P4)` still returns `StatusFull`.
- `TestInvitedFallbackToPublicSlot`: Room `pub=3, priv=1` with P2 filling the 1 private slot; P3 invited → falls back into `SlotPublic`.
- `TestLeaveFreesMatchingSlotKind`: P3 leaves `SlotPrivate` → `filledPriv` decrements to 0 while `filledPub` stays unchanged; uninvited P4 still cannot join when `filledPub == pubSlots`.
- `TestAllPrivateRoomHostSlot`: `pub=0, priv=4` → host takes `SlotPrivate`, `Search` returns 0 rooms, invited P2 joins `SlotPrivate`.
- `TestInviteExpiresAfterTTL` *(Review Focus #4)*: Advance fake clock past 5 minutes → `Lookup` & `Join` treat invite as expired (`StatusFull` on private-only room); `Invite` cooldown enforces 15 s between duplicate invites to same `(inviter, invitee, sid)`.
- `TestInviteSurvivesHostMigration` *(Review Focus #4)*: Host leaves (`hostAbsent`), P2 calls `Claim` → P3's existing invite still passes `Lookup` and `Join`.
- `TestLookupEnforcesHostInviteOnly`: When `hostInviteOnly == true` and `pub=4, priv=0`, uninvited `Lookup` returns `StatusInviteOnly` while `Search` still lists the room and invited `Lookup` returns `StatusDone` with `HasInvite == true`.
- `TestSearchRewritesLiveRecordSlotCounts`: Verify `Listing.Record` carries updated `open_public`, `open_private`, `filled_public`, `filled_private`.

- [ ] **Step 2: Run rooms tests to confirm failure**

Run: `C:\Users\fsop1\tools\go\bin\go.exe test ./internal/rooms -v` (in `server/`)
Expected: FAIL

- [ ] **Step 3: Implement slot tracking, invite grants, `Lookup`, and live `Record` slot counts in `server/internal/rooms/rooms.go`**

Implement `SlotKind`, `invites`, `Invite`, `Lookup`, `PlayerRoom`, `ActiveInvitesFor`, `HasValidInvite`, strict `Join`/`Search` admission, and `ClaimWhy` preservation. Ensure `Config.Notify` / snapshot still runs after releasing `t.mu`.

- [ ] **Step 4: Run rooms tests to confirm pass**

Run: `C:\Users\fsop1\tools\go\bin\go.exe test ./internal/rooms -v` (in `server/`)
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add server/internal/rooms/rooms.go server/internal/rooms/rooms_test.go
git commit -m "feat(rooms): enforce public vs private lobby slots and friend invite grants"
```

---

### Task 4: Server Request Dispatch, Real-Time Presence & Push Fanout (`reqside` + E2E)

**Files:**
- Create: `server/internal/reqside/friends.go`
- Create: `server/internal/reqside/friends_test.go`
- Modify: `server/internal/reqside/serve.go`
- Modify: `server/e2e_test.go`

**Interfaces:**
- Consumes: Task 1 wire types (`80..93`), Task 2 `store.Store` friend/privacy/search methods, Task 3 `rooms.Table` `Invite`/`Lookup`/`PlayerRoom`/`ActiveInvitesFor`/`HasValidInvite`.
- Produces:
  - Per-connection session fields in `serve.go`: `friendsSynced bool`, `activity uint8`, `appearOffline bool`, `roomJoinPolicy uint8` (initialized from `store.Privacy(num)` on `register`, before any push!).
  - Dispatch handlers in `friends.go` for `80 TypeFriendsSync`, `82 TypeFriendSearch`, `84 TypeFriendAction`, `86 TypePresenceSet`, `87 TypeFriendInvite`, `89 TypeRoomLookup`.
  - Fanout helpers called on sign-in, disconnect, rename, `PRESENCE_SET`, and room snapshot/gone/start/end changes: pushes `91 TypeFriendPresencePush`, `92 TypeFriendEventPush`, `93 TypeFriendInvitePush` ONLY to online connections with `friendsSynced == true` (never holding `s.mu` across socket writes; uses existing non-blocking `enqueue`).
  - `FRIEND_INVITE` with `target_number == 0`: iterates every friend with an active TCP session whose `appearOffline == false` and who is not already in `sid` (so `sent_count` never leaks an appear-offline friend's online state), records invites, pushes `FRIEND_INVITE_PUSH`, and returns `sent_count`. Explicit single-target `FRIEND_INVITE` similarly returns `StatusOffline` when the target has `appearOffline == true`.

- [ ] **Step 1: Write failing `reqside` & E2E tests**

In `server/internal/reqside/friends_test.go`:
- `TestAppearOfflineSuppressesSigninAndReconnectPush` *(Review Focus #2)*: Player A sets `AppearOffline = true`, disconnects, signs back in → Player B (synced friend) receives `online=false` when toggled on, and receives **zero** `online=true` pushes on A's sign-in/reconnect; when A toggles `AppearOffline = false`, B immediately receives `online=true` with A's current activity.
- `TestLegacyClientReceivesNoFriendPushes` *(Review Focus #5)*: Player B signs in without sending `FRIENDS_SYNC`; Player A signs in, sends request, enters room → B's wire stream receives zero frames in `91..93`.
- `TestRenamePushesNewNameToOnlineFriends` *(Review Focus #3)*: A and B are synced friends; A reconnects with a new free gamertag → B receives `FRIEND_PRESENCE_PUSH` with A's `Number` and new `Name`.
- `TestFriendActionsAndInvitesPushRealtime`: request → `FRIEND_EVENT_PUSH(ReqReceived)` → accept → `ReqAccepted` + initial `FRIEND_PRESENCE_PUSH` on both sides; room enter → presence push with slot counts; `FRIEND_INVITE` (single + all-online) → `FRIEND_INVITE_PUSH` to target; non-host member in Closed/private room can invite their friend; uninvited `ROOM_LOOKUP` on Closed room returns `StatusInviteOnly`.

In `server/e2e_test.go`:
- `TestE2EPrivateSlotEnforcement` *(Review Focus #1)*: 4 live TCP clients (`A` host `pub=2, priv=2`, `B` public joiner, `C` uninvited stranger, `D` invited friend of `B`): `B` joins public, `C` sees empty search and gets `StatusFull`, `B` invites `D`, `D`'s `ROOM_LOOKUP` succeeds with `HasInvite=true` and `ROOM_JOIN` succeeds into private slot.

- [ ] **Step 2: Run `reqside` & E2E tests to confirm failure**

Run: `C:\Users\fsop1\tools\go\bin\go.exe test ./internal/reqside -run "TestAppearOffline|TestLegacyClient|TestRenamePushes|TestFriendActions" -v` (in `server/`)
Expected: FAIL

- [ ] **Step 3: Implement `server/internal/reqside/friends.go` and hook `serve.go`**

Wire `80..90` in `serve.go`'s `dispatch()`, initialize privacy from `store.Privacy(num)` on `register()`, emit presence pushes on register (if `!appearOffline`), unregister, room member/start/end/gone changes, and `PRESENCE_SET`. Keep lock ordering strict (`s.mu` never held while writing to a socket or calling into `rooms` callbacks).

- [ ] **Step 4: Run full Go server test suite**

Run: `C:\Users\fsop1\tools\go\bin\go.exe test ./...` (in `server/`)
Expected: PASS (all packages green, 0 failures)

- [ ] **Step 5: Commit**

```bash
git add server/internal/reqside/friends.go server/internal/reqside/friends_test.go server/internal/reqside/serve.go server/e2e_test.go
git commit -m "feat(server): add real-time friends, presence, invite, and room-lookup handlers"
```

---

### Task 5: Client `rpo::Client` Friends/Push Plumbing & FakeServer Support

**Files:**
- Modify: `src/retail/rpo_client.h`
- Modify: `src/retail/rpo_client.cpp`
- Modify: `tests/host/rpo_fake_server.h`
- Modify: `tests/host/rpo_client_host_test.cpp`

**Interfaces:**
- Consumes: Task 1 `doa4::rpo::wire` types `80..93`.
- Produces:
  - New optional callbacks on `rpo::ClientConfig`:
    - `std::function<void(const wire::FriendsState&)> on_friends_state;`
    - `std::function<void(const wire::FriendPresencePush&)> on_friend_presence;`
    - `std::function<void(const wire::FriendEventPush&)> on_friend_event;`
    - `std::function<void(const wire::FriendInvitePush&)> on_friend_invite;`
  - `rpo::Client`: automatically sends `FRIENDS_SYNC (80)` right after `WELCOME` on initial sign-in and every reconnect (matching `PROMO_LIST` / `ECONOMY_GET`), accepts `82, 84, 86, 87, 89` via `Submit`/`Post` with expected reply types `83, 85, 9, 88, 90`, and dispatches unsolicited `91, 92, 93` (and `81`) to the callbacks with no client mutex held.

- [ ] **Step 1: Write failing client host tests in `tests/host/rpo_client_host_test.cpp`**

Add tests using `FakeServer`:
- `FriendsSyncSentOnSigninAndReconnect`: verify `Client` sends `kTypeFriendsSync` immediately after `WELCOME` and again after a simulated connection drop + reconnect, delivering `wire::FriendsState` to `on_friends_state`.
- `FriendsRequestsAndUnsolicitedPushes`: submit `FriendSearch`, `FriendAction`, `FriendInvite`, `RoomLookup` via tickets and verify replies; push `FriendPresencePush`, `FriendEventPush`, `FriendInvitePush` from `FakeServer` and verify callbacks fire in order.

- [ ] **Step 2: Run client host test to confirm failure**

Run: `tests\host\run_rpo_client_test.bat`
Expected: FAIL

- [ ] **Step 3: Implement `80..93` request/reply/push handling in `rpo_client.{h,cpp}` and `FakeServer` helpers**

Register reply-type matching and body validation for `80..93` in `rpo_client.cpp`, send `FRIENDS_SYNC` alongside `PROMO_LIST`/`ECONOMY_GET` after `WELCOME`, invoke callbacks outside `mu_`.

- [ ] **Step 4: Run client host test to verify pass**

Run: `tests\host\run_rpo_client_test.bat`
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add src/retail/rpo_client.h src/retail/rpo_client.cpp tests/host/rpo_fake_server.h tests/host/rpo_client_host_test.cpp
git commit -m "feat(rpo): wire friends sync, requests, and pushes through rpo::Client"
```

---

### Task 6: Client Pure Friends State, Activity Mapper, Toast Queue & `XINVITE_INFO` Builder (`rpo_friends`)

**Files:**
- Create: `src/retail/rpo_friends.h`
- Create: `src/retail/rpo_friends.cpp`
- Create: `tests/host/rpo_friends_host_test.cpp`
- Create: `tests/host/run_rpo_friends_test.bat`

**Interfaces:**
- Consumes: `rpo_wire.h` (`FriendEntry`, `FriendReqEntry`, `FriendInviteEntry`, `FriendSearchHit`, `FriendsState`), `rp_session.h` (`InfoBytes`), Task 0 recon table (`X_CONTEXT_PRESENCE` 0..11 + `0x800A`).
- Produces (`namespace doa4::rpo::friends`):
  - `enum class Activity : uint8_t { kMenus=0, kStory=1, kTimeAttack=2, kSurvival=3, kVersus=4, kTeamBattle=5, kSparring=6, kWatch=7, kOnlineMenus=8, kOnlineLobby=9, kOnlineMatch=10, kPrivate1v1=11 };`
  - `Activity ActivityFromContext(uint32_t presence_ctx, uint32_t game_mode_ctx, bool in_rpo_room, bool in_rpo_match, bool in_p2p_session);`
  - `std::array<uint8_t, 84> BuildXInviteInfo(uint64_t invitee_xuid, uint64_t inviter_xuid, uint64_t sid, uint32_t host_number);` (big-endian `XINVITE_INFO` with `dwTitleID = 0x544307D1`, 60-byte `XSESSION_INFO`, `fFromGameInvite = 1`).
  - `class ToastQueue` (max 4 queued, 5000 ms display per toast, `Push(std::string text, uint64_t now_ms)`, `Current(uint64_t now_ms) const`, `Clear()`).
  - `struct Snapshot` (copyable snapshot for the UI thread: `synced`, `appear_offline`, `invite_only_rooms`, `friends`, `incoming`, `outgoing`, `invites` pruned by `now_ms`, `search_results`, `search_busy`, `join_busy`, `notice_text`, `notice_is_error`).
  - `class Store` (thread-safe state mutated by `ApplyState`, `ApplyPresencePush`, `ApplyEventPush`, `ApplyInvitePush`, `ApplySearchResult`, `ApplyActionResult`, `ApplyInviteResult`, `DismissInvite(sid)`, `IsFriendXuid(xuid)`, `TakeToast(now_ms, notices_on, online_notices_on)`, `ReadSnapshot(now_ms)`).

- [ ] **Step 1: Write failing host test `tests/host/rpo_friends_host_test.cpp` + `run_rpo_friends_test.bat`**

Test cases:
- `ActivityMappingMatchesRecon`: every `(presence_ctx, game_mode_ctx, room/match/p2p)` combination maps to the exact `Activity` enum verified in Task 0.
- `XInviteInfoBinaryLayout`: assert exact 84-byte big-endian layout (`+0` invitee, `+8` inviter, `+16` `0x544307D1`, `+20..+79` `XSESSION_INFO`, `+80` `0x00000001`).
- `StoreAppliesStatePushesAndDedupesInvites`: initial `ApplyState`, incremental `ApplyPresencePush` updates friend name/activity/slots, `ApplyEventPush` updates incoming/outgoing/friends lists, `ApplyInvitePush` replaces duplicate `(sid, inviter)` and prunes expired invites at `expires_s`.
- `OfflinePushEmitsNoOnlineToast` *(Review Focus #2)*: friend transitioning `offline -> offline` or initial `ApplyState` never queues an `"is online"` toast; `offline -> online` queues `"<Name> is online"` only when `notices_on && online_notices_on`; invite toast respects `notices_on` even when `online_notices_on == false`.
- `ToastQueueCapAndTiming`: max 4 queued (drops oldest beyond 4), advances after 5000 ms.
- `IsFriendXuidLookup`: returns true only for current friends' XUIDs; updates immediately on accept/remove.

- [ ] **Step 2: Run `tests\host\run_rpo_friends_test.bat` to confirm failure**

Run: `tests\host\run_rpo_friends_test.bat`
Expected: FAIL (missing `rpo_friends.h`)

- [ ] **Step 3: Implement `src/retail/rpo_friends.h` and `src/retail/rpo_friends.cpp`**

Pure C++, no SDK or ImGui headers; mirror the Task 0 recon table verbatim in `ActivityFromContext`.

- [ ] **Step 4: Run `tests\host\run_rpo_friends_test.bat` to verify pass**

Run: `tests\host\run_rpo_friends_test.bat`
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add src/retail/rpo_friends.h src/retail/rpo_friends.cpp tests/host/rpo_friends_host_test.cpp tests/host/run_rpo_friends_test.bat
git commit -m "feat(rpo): add pure friends store, presence mapper, toast queue, and XINVITE_INFO builder"
```

---

### Task 7: Client `rpo::live` Integration & Native XLive/XEX Hooks

**Files:**
- Modify: `src/retail/rpo_live.h`
- Modify: `src/retail/rpo_live.cpp`
- Modify: `src/retail/rp_session.h`
- Modify: `src/retail/rp_session.cpp`
- Modify: `src/retail/rp_answers.h`
- Modify: `src/retail/rp_live.cpp`
- Create: `src/retail/rpo_friends_hooks.h`
- Create: `src/retail/rpo_friends_hooks.cpp`
- Modify: `tests/host/rp_session_host_test.cpp`
- Modify: `tests/host/rpo_live_rooms_host_test.cpp`

**Interfaces:**
- Consumes: Task 5 `rpo::Client` callbacks/tickets, Task 6 `rpo::friends::Store` + `BuildXInviteInfo` + `ActivityFromContext`, Task 0 recon exact offsets.
- Produces:
  - `rp::session::DecodeSearchById(span<const uint8_t, 20>) -> SearchByIdRequest` (`user_index, sid, results_size, results_ptr`) and `BuildSearchById(...)` reusing `BuildSearch` layout.
  - `rpo::live` UI-safe API:
    - `FriendsSnapshot()`, `CurrentRoomNonFriends()`, `IsFriendXuid(uint64_t xuid)`, `CurrentFriendToast(bool notices_on, bool online_notices_on)`
    - `FriendsSearch(std::string_view prefix)`, `FriendsAction(uint8_t op, uint32_t target_num, std::string_view target_name)`, `FriendsInvite(uint32_t target_num)` (`0` = all online), `FriendsDismissInvite(uint64_t sid)`, `FriendsSetPrivacy(bool appear_offline, bool invite_only)`
    - `FriendsBeginJoin(uint64_t sid, uint64_t inviter_xuid, std::function<void()> on_ready_close_menu)` — submits `ROOM_LOOKUP(sid)`, validates status & safe screen, caches `PendingInvite` + `RoomEntry`, closes menu and queues `XN_LIVE_INVITE_ACCEPTED (0x02000002, 0)` ONLY on `status == 0`.
    - `SetLocalPresenceContext(uint32_t context_id, uint32_t value)`, `SetP2pSessionActive(bool active)` — recomputes `Activity` and posts `PRESENCE_SET` only on change.
    - `TakePendingInviteInfo(std::array<uint8_t, 84>* out)` / `PeekPendingInviteRoom(uint64_t sid, wire::RoomEntry* out)` (consumed by `rp_live.cpp`).
  - `rp_live.cpp` hooks:
    - `XUserSetContext (0xFB/0x000B0006)` forwards `0x8001` / `0x800A` to `rpo::live::SetLocalPresenceContext`.
    - `XNotifyGetNext` delivers queued `0x02000002` (`XN_LIVE_INVITE_ACCEPTED`, param `0`).
    - `XMsgInProcessCall` / `xmsg` hook for `0xFC / 0x00058023` (`XInviteGetAcceptedInfo`) writes cached 84-byte `XINVITE_INFO` per Task 0 layout and returns `0`.
    - `XMsgStartIORequest` / `xmsg` hook for `0xFB / 0x000B001B` (`XSessionSearchByID`) writes cached single-room `XSESSION_SEARCHRESULT` and returns `0`.
  - `rpo_friends_hooks.{h,cpp}`: `REX_HOOK_RAW` at the Task 0–verified `__imp__XamUserAreUsersFriends` caller site (`dead_or_alive_4_recomp.81.cpp:24923`) answering from `rpo::live::IsFriendXuid`, plus mid-lobby slot hook if Task 0 identified one.

- [ ] **Step 1: Write failing host tests in `tests/host/rp_session_host_test.cpp` and `tests/host/rpo_live_rooms_host_test.cpp`**

In `tests/host/rp_session_host_test.cpp`:
- `SearchByIdDecodeAndReply`: decode 20-byte `0x000B001B` request and verify single-room `XSESSION_SEARCHRESULT` bytes include live `open_public`, `open_private`, `filled_public`, `filled_private`, and host `XSESSION_INFO`.

In `tests/host/rpo_live_rooms_host_test.cpp`:
- `LookupFailureDoesNotQueueNotify` *(Review Focus #4)*: trigger `FriendsBeginJoin(sid)` against `FakeServer` returning `StatusFull` / `StatusInviteOnly` / `StatusNoRoom` → verify `on_ready_close_menu` is NOT called, `TakePendingInviteInfo` returns false, and `FriendsSnapshot().notice_text` holds the clear failure reason.
- `LookupSuccessCachesInviteAndClosesMenu`: `FakeServer` returns `StatusOk` + `RoomEntry` → `on_ready_close_menu` fires, `TakePendingInviteInfo` returns the exact 84-byte `XINVITE_INFO`, and `PeekPendingInviteRoom` returns the `RoomEntry`.
- `PresenceSetSentOnlyOnActivityChange`: repeated identical `SetLocalPresenceContext` calls send only 1 `PRESENCE_SET` frame; changing mode sends a second.

- [ ] **Step 2: Run host tests to confirm failure**

Run: `tests\host\run_rp_session_test.bat` and `tests\host\run_rpo_live_rooms_test.bat`
Expected: FAIL

- [ ] **Step 3: Implement `rp_session`, `rpo_live`, `rp_live`, `rp_answers`, and `rpo_friends_hooks`**

Wire `rpo_friends::Store` into `rpo_live.cpp` (registering `ClientConfig` callbacks, polling ticket completions on `OnFrame()`), add `0x000B001B` + `0x00058023` built-in answers in `rp_answers.h` and `rp_live.cpp`, queue `0x02000002` in `rp_live.cpp`'s notification queue, and implement `rpo_friends_hooks.{h,cpp}` per Task 0 recon.

- [ ] **Step 4: Run host tests to verify pass**

Run: `tests\host\run_rp_session_test.bat`, `tests\host\run_rpo_live_rooms_test.bat`, `tests\host\run_rp_answers_test.bat`
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add src/retail/rpo_live.h src/retail/rpo_live.cpp src/retail/rp_session.h src/retail/rp_session.cpp src/retail/rp_answers.h src/retail/rp_live.cpp src/retail/rpo_friends_hooks.h src/retail/rpo_friends_hooks.cpp tests/host/rp_session_host_test.cpp tests/host/rpo_live_rooms_host_test.cpp
git commit -m "feat(rpo): wire live friends actions, presence reporting, and native Xbox 360 invite-join hooks"
```

---

### Task 8: Pure Friends Tab View Model (`doa4_friends_view`)

**Files:**
- Create: `src/doa4_friends_view.h`
- Create: `src/doa4_friends_view.cpp`
- Create: `tests/host/friends_view_host_test.cpp`
- Create: `tests/host/run_friends_view_test.bat`

**Interfaces:**
- Consumes: `rpo_friends.h` (`Snapshot`, `Activity`, `FriendEntry`, `FriendInviteEntry`, `FriendReqEntry`, `FriendSearchHit`).
- Produces (`namespace doa4::friends_view`):
  - `struct In { bool rpo_online; bool in_rpo_room; uint64_t current_sid; bool current_room_has_open_slot; bool in_p2p_session; rpo::friends::Snapshot snap; std::vector<RoomMemberInfo> current_room_non_friends; std::optional<uint32_t> confirm_remove_number; };`
  - `struct FriendRow { uint32_t number; uint64_t xuid; std::string name; std::string status_text; bool show_join; bool join_enabled; std::string join_disabled_reason; bool show_invite; bool invite_enabled; bool confirming_remove; uint64_t room_sid; };`
  - `struct InviteRow { uint64_t sid; uint32_t inviter_number; uint64_t inviter_xuid; std::string summary_text; bool join_enabled; std::string join_disabled_reason; };`
  - `struct View { bool available; std::string unavailable_text; int badge_count; std::string tab_label; std::vector<InviteRow> invites; bool show_invite_all; bool invite_all_enabled; std::string invite_all_note; std::vector<RoomMemberInfo> room_add_rows; std::vector<FriendRow> online; std::vector<FriendRow> offline; std::vector<wire::FriendReqEntry> incoming; std::vector<wire::FriendReqEntry> outgoing; ... };`
  - `View Describe(const In& in);`
  - `std::string FormatActivity(const wire::FriendEntry& f);`

- [ ] **Step 1: Write failing host test `tests/host/friends_view_host_test.cpp` + `run_friends_view_test.bat`**

Test cases:
- `OfflineReturnsUnavailableMessage`: `rpo_online == false` → `available == false`, `badge_count == 0`, `tab_label == "Friends###friends_tab"`.
- `BadgeCountSumsInvitesAndIncomingRequests`: 1 invite + 2 incoming → `badge_count == 3`, `tab_label == "Friends (3)###friends_tab"`.
- `StatusFormattingAndJoinEnablement`:
  - `InRoom` with `pub=4, priv=2, filled_pub=2, filled_priv=1, cap=6, same_build=true` → `"DOA Online Lobby (3/6, 2 open)"`, `join_enabled == true`.
  - `filled_pub == pub`, `filled_priv < priv`, `has_invite == false` → `"DOA Online Lobby (4/6, Private slots only)"`, `join_enabled == false`, `join_disabled_reason == "Private slots only"`.
  - Same room with `has_invite == true` → `join_enabled == true`.
  - `invite_only == true`, `has_invite == false` → `join_enabled == false`, `join_disabled_reason == "Invite-only"`.
  - `same_build == false` → appends `"(different version)"`, `join_enabled == false`.
  - Already in same `sid` → `show_join == false`, `show_invite == false`.
- `InviteAllAndPerFriendInvite`: `show_invite_all == true` only when `in_rpo_room`; disabled when `!current_room_has_open_slot` or `online.empty()`.
- `SortingAndRemoveConfirm`: online friends sorted alphabetically (case-insensitive), offline sorted alphabetically, `confirm_remove_number` sets `confirming_remove == true` on matching row only.

- [ ] **Step 2: Run `tests\host\run_friends_view_test.bat` to confirm failure**

Run: `tests\host\run_friends_view_test.bat`
Expected: FAIL

- [ ] **Step 3: Implement `src/doa4_friends_view.h` and `src/doa4_friends_view.cpp`**

Pure C++, zero ImGui/SDK dependencies.

- [ ] **Step 4: Run `tests\host\run_friends_view_test.bat` to verify pass**

Run: `tests\host\run_friends_view_test.bat`
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add src/doa4_friends_view.h src/doa4_friends_view.cpp tests/host/friends_view_host_test.cpp tests/host/run_friends_view_test.bat
git commit -m "feat(ui): add pure host-tested Friends tab view model"
```

---

### Task 9: Friends Tab ImGui UI, Esc Menu Tab Wiring & Pad Navigation

**Files:**
- Create: `src/doa4_friends_tab.h`
- Create: `src/doa4_friends_tab.cpp`
- Modify: `src/doa4_menu.h`
- Modify: `src/doa4_menu.cpp`
- Modify: `src/doa4_pad_menu.h`
- Modify: `src/doa4_pad_menu.cpp`
- Modify: `tests/host/pad_menu_host_test.cpp`

**Interfaces:**
- Consumes: Task 8 `doa4::friends_view::Describe`, `doa4::display::MenuPx`.
- Produces:
  - `struct doa4::FriendsHost` on `MenuHost` (callbacks: `state`, `search`, `request_by_name`, `request_by_number`, `accept`, `decline`, `cancel`, `remove`, `accept_all`, `decline_all`, `invite`, `invite_all`, `join_room`, `dismiss_invite`, `set_privacy`).
  - `class doa4::FriendsTab` (`Draw(const FriendsHost&, const friends_view::In&, const friends_view::View&, save_then_set)` and `static float WidestRow(const friends_view::View&)`).
  - `MenuDialog`: adds **Friends** tab at index `5` (shifting **Achievements** to index `6`, `kTabCount = 7`), updates `WidestRow()` tab-bar calculation so all 7 tabs fit without wrapping, resets two-click Remove confirm state when switching away from Friends tab, and keeps `QuitNav` jumping between the rightmost tab (`Achievements`, `kTabCount - 1`) and `Quit Game`.

- [ ] **Step 1: Add failing 7-tab pad navigation test in `tests/host/pad_menu_host_test.cpp`**

Add assertions checking `NextTab(5, +1, 7) == 6`, `NextTab(6, +1, 7) == 0`, `NextTab(0, -1, 7) == 6`, and verify `doa4::pad_menu::kTabCount == 7` (updating the existing 6-tab wrap check).
Run: `tests\host\run_pad_menu_test.bat`
Expected: FAIL (`kTabCount` is still 6)

- [ ] **Step 2: Implement `src/doa4_friends_tab.{h,cpp}`**

Draw:
- Offline notice when `!view.available`.
- Top **Invitations** bar (`view.invites`, each with `[Join]` + `[Dismiss]`).
- Sub-tab bar (`##friends_subtabs`): **Friends (`online/total`)**, **Requests (`N`)**, **Add**, **Options**.
- **Friends**: `[Invite all online]`, collapsible `"In your current lobby"` non-friend quick-add rows, `Online (N)` table (`Gamertag | Status | Actions` with `[Join]` + disabled tooltip, `[Invite]`, two-step `[Remove]` / `[Sure? Remove]`), collapsible `Offline (M)` table.
- **Requests**: `[Accept all]` / `[Decline all]`, incoming rows `[Accept]` `[Decline]`, outgoing `"Requests you sent"` `[Cancel]`.
- **Add**: 15-char `InputText` + `[Search]` (Enter submits), results rows with `[Add Friend]` / `[Accept]` / disabled `Friend` / `Request sent`, inline `TimedText` feedback.
- **Options**: `Appear offline` checkbox (calls `host.set_privacy`), `Who can join my lobbies` radio (`Open` / `Closed (invite only)` + private-slots note, calls `host.set_privacy`), `Show friend notifications` + `Notify when a friend comes online` checkboxes (saved to `dead_or_alive_4.toml` via `save_then_set`).

- [ ] **Step 3: Wire `FriendsTab` into `doa4_menu.{h,cpp}` and update `doa4_pad_menu.{h,cpp}`**

Set `kTabCount = 7` (tabs: `Game 0`, `Controls 1`, `Photo 2`, `Extras 3`, `Online 4`, `Friends 5`, `Achievements 6`), pass dynamic `view.tab_label` (`Friends (N)###friends_tab`) to `TabItem`, include `"Friends (99)"` in `WidestRow()` tab-bar sum.

- [ ] **Step 4: Run `tests\host\run_pad_menu_test.bat`**

Run: `tests\host\run_pad_menu_test.bat`
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add src/doa4_friends_tab.h src/doa4_friends_tab.cpp src/doa4_menu.h src/doa4_menu.cpp src/doa4_pad_menu.h src/doa4_pad_menu.cpp tests/host/pad_menu_host_test.cpp
git commit -m "feat(ui): add Friends tab to Esc overlay with full controller and keyboard support"
```

---

### Task 10: In-Game Toast Notifications, App Wiring & CMake Integration

**Files:**
- Modify: `src/doa4_overlay_paint.h`
- Modify: `tests/host/overlay_paint_host_test.cpp`
- Modify: `src/doa4_net_overlay.cpp`
- Modify: `src/doa4_sdk.cpp`
- Modify: `src/dead_or_alive_4_app.h`
- Modify: `CMakeLists.txt`

**Interfaces:**
- Consumes: Task 7 `rpo::live` friends API, Task 9 `MenuHost::friends`, existing `doa4::NetOverlay` + `overlay_paint::Gate`.
- Produces:
  - `overlay_paint::Content::friend_toast` (`std::string`, empty when no toast active).
  - Local cvars in `doa4_sdk.cpp`: `doa4_friends_notices` (bool, default `true`), `doa4_friends_online_notices` (bool, default `true`).
  - `NetOverlay::OnDraw`: draws `content.friend_toast` in a non-interactive rounded box at bottom-right (clear of top-right F7 FPS line, top-center F9 match box, and bottom-center ready-up bar), preserving `NeedsContinuousPaint() == false`.
  - `DeadOrAlive4App`: wires `MenuHost::friends` callbacks (including closing the Esc menu via `defer` when `FriendsBeginJoin` succeeds), polls `rpo::live::CurrentFriendToast(...)` in `NetOverlayContent()` + UI tick (`UpdateNetOverlay()`), and notifies `rpo::live::SetP2pSessionActive(...)` when P2P 1v1 sessions start/end.
  - `CMakeLists.txt`: adds `src/retail/rpo_friends.cpp`, `src/retail/rpo_friends_hooks.cpp`, `src/doa4_friends_view.cpp`, `src/doa4_friends_tab.cpp`.

- [ ] **Step 1: Add failing overlay-paint test in `tests/host/overlay_paint_host_test.cpp`**

Assert that setting `Content::friend_toast` causes `Gate::NeedsPaint` to return `true` for `kSettleDraws` frames and then settle to `false`, and clearing `friend_toast` triggers repaint again.
Run: `tests\host\run_overlay_paint_test.bat`
Expected: FAIL (`no member named 'friend_toast'`)

- [ ] **Step 2: Implement `friend_toast` in `doa4_overlay_paint.h` + `doa4_net_overlay.cpp`, register cvars in `doa4_sdk.cpp`, wire `DeadOrAlive4App`, and update `CMakeLists.txt`**

Follow existing `DeadOrAlive4App` patterns for `MenuHost::online` and `UpdateNetOverlay()`.

- [ ] **Step 3: Run overlay-paint host test and build the game executable**

Run: `tests\host\run_overlay_paint_test.bat`
Expected: PASS
Run: CMake release build of `dead_or_alive_4` to a log file (per `CLAUDE.md`, never pipe through `head`/`Select-Object`).
Expected: Exit code 0, zero compiler/linker errors.

- [ ] **Step 4: Commit**

```bash
git add src/doa4_overlay_paint.h tests/host/overlay_paint_host_test.cpp src/doa4_net_overlay.cpp src/doa4_sdk.cpp src/dead_or_alive_4_app.h CMakeLists.txt
git commit -m "feat(app): wire Esc Friends tab, bottom-right friend toasts, and CMake build"
```

---

### Task 11: Full Verification Suite & Live Two-Client End-to-End Verification

**Files:**
- Test only (no product code edits unless fixing a verification failure).

**Interfaces:**
- Consumes: Built `d4ro-server` binary + built `dead_or_alive_4.exe` from Tasks 1–10.
- Produces: Recorded pass evidence for Go suite, all touched C++ host suites, and live two-client verification against a local `d4ro-server`.

- [ ] **Step 1: Run complete Go server test suite**

Run: `C:\Users\fsop1\tools\go\bin\go.exe test -race ./...` (in `server/`, output to log file)
Expected: PASS across all packages (`admin`, `app`, `economy`, `limits`, `logx`, `matches`, `names`, `promos`, `reqside`, `rooms`, `stats`, `store`, `udpside`, `wire`, `d4ro-probe`, root `e2e`).

- [ ] **Step 2: Run all new & touched C++ host test runners**

Run:
- `tests\host\run_rpo_wire_test.bat`
- `tests\host\run_rpo_client_test.bat`
- `tests\host\run_rpo_friends_test.bat`
- `tests\host\run_rp_session_test.bat`
- `tests\host\run_rp_answers_test.bat`
- `tests\host\run_rpo_live_rooms_test.bat`
- `tests\host\run_friends_view_test.bat`
- `tests\host\run_pad_menu_test.bat`
- `tests\host\run_overlay_paint_test.bat`
- `tests\host\run_online_view_test.bat`
Expected: Every runner exits 0 with 0 failures.

- [ ] **Step 3: Live local `d4ro-server` + two-client functional verification (muted, minimized/off-screen, check no running DOA4 first per `CLAUDE.md`)**

Verify end-to-end against a local `d4ro-server`:
1. Unique gamertag collision returns `RefuseName` on second identity and resolves cleanly after saving a new gamertag.
2. Client A searches and adds Client B; Client B receives live toast + accepts in **Esc > Friends > Requests**; both appear Online with live mode/menu status.
3. Client A creates a DOA ONLINE lobby with 1 public + 1 private slot; Client B sees live slot status in **Esc > Friends**; Client A sends invite; Client B clicks **Join** and DOA4 natively jumps into Client A's lobby via `XN_LIVE_INVITE_ACCEPTED` → `XInviteGetAcceptedInfo` → `XSessionSearchByID`.
4. Uninvited Client C cannot join the remaining private slot (rejected with `StatusFull` and hidden from public search).
5. `Appear offline` suppresses online presence and toast; `Closed (invite only)` blocks uninvited Friends-tab direct Join while still allowing invites from any room member.

- [ ] **Step 4: Final whole-branch review and status summary**

Review `git diff 0.4.41..HEAD` for cleanliness, privacy/logging compliance, and standing `CLAUDE.md` rules (do not push or deploy without explicit user approval).
