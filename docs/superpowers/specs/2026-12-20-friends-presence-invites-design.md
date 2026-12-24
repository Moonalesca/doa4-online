# Friends List, Live Presence, Lobby Invites, and Unique Gamertags

**Date:** 2026-12-20
**Target branch:** `0.4.41` (`wt-0440-fire-audio`) + Go server (`wt-0440-fire-audio/server`)
**Status:** Ready for user approval (builder check complete)

---

## 1. Intent & Why

Players want a CTR-NitroFueled-PC–style social system built directly into Dead or Alive 4's Esc overlay so they can:
1. **Add and manage friends** by unique gamertag (plus quick-add for people in their current lobby).
2. **See who is online and what they're doing** — whether they're in the menus, playing an offline mode (Story, Time Attack, Survival, Versus, Sparring, etc.), in a DOA ONLINE lobby (with live slot counts and open-slot availability), or in an online match.
3. **Invite friends to a DOA ONLINE lobby and join with one click** — respecting DOA4's lobby max-player count and **private slots**, where private slots can *only* be filled by invited friends and uninvited joins (from public matchmaking or direct friend Join) can never consume a private slot.

Because DOA4 already runs a persistent, authenticated TCP link to `d4ro-server` and already contains retail Xbox 360 presence (`XUserSetContext`) and game-invite (`XN_LIVE_INVITE_ACCEPTED`, `XInviteGetAcceptedInfo`, `XSessionSearchByID`) paths in the XEX, this can be delivered as real-time push with native lobby entry rather than polling or manual lobby-browser workarounds.

---

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- **Unique case-insensitive gamertags on `d4ro-server`:** Every claimed gamertag maps to one permanent player `Number` (tied to their Ed25519 key). On server upgrade, the oldest account keeps any colliding name; newer duplicates are refused at sign-in with `RefuseName` and prompted to pick a new gamertag in **Esc > Online**.
- **Durable friendships:** Friend lists and pending requests persist in `players.json` keyed by permanent player `Number`, so changing a gamertag never breaks friendships or requests.
- **Real-time presence & activity:** Friends immediately see online/offline transitions, current menu/game mode, and live DOA ONLINE room occupancy (`filled/total`, open public slots vs. private slots only, in-match state).
- **Strict public vs. private lobby slot enforcement:** `d4ro-server` tracks public and private slots separately per room and per member. Uninvited joins (public search or friend direct-Join) only take open public slots and never touch private slots; invited friends take private slots first (falling back to open public slots if private slots are full).
- **One-click Invite & Join in the Esc overlay:** Dedicated **Friends** tab in `MenuDialog` (CTR-style sub-tabs: *Friends*, *Requests*, *Add*, *Options*, top *Invitations* bar, current-room quick-add) usable with both mouse/keyboard and controller, plus non-intrusive in-game toast notifications.
- **Backwards-compatible server wire protocol:** Keep `kProto = 3` and `WELCOME` unchanged so existing `0.4.41` clients and `d4ro-probe` continue working seamlessly during server-first rollout.

### Non-Goals
- **Private Match 1v1 Netplay (P2P lobby-code mode) invites:** Invites and Join target DOA ONLINE server-hosted rooms only; the P2P lobby-code mode stays untouched.
- **Spectate-from-menu / live replay streaming / voice chat / friend avatars / player reporting:** CTR features outside friends, presence, and lobby invites are out of scope here.
- **Block lists or friend-to-friend private DM chat:** Not part of this release (can build on the same friend graph later).
- **Live mid-session gamertag rename:** Changing your gamertag in **Esc > Online** continues to apply on next restart (existing `rpo_live` design).

### Anti-Goals
- Allowing an uninvited player (public search or direct friend Join) to occupy a private lobby slot.
- Breaking `0.4.41` clients or `d4ro-probe` when deploying the updated `d4ro-server` (aside from existing duplicate-name accounts being asked to rename via `RefuseName`, which `0.4.41` already handles).
- Polling the server on a timer when a persistent TCP push connection already exists.
- Adding rendering overhead during offline play (toasts must preserve `NetOverlay`'s `NeedsContinuousPaint() == false` behavior).
- Logging player gamertags or IP addresses in `d4ro-server` logs (violates `reqside` / `rooms` privacy rule: counters and errors only).

---

## 3. Constraints

- **Standing repo rules (`CLAUDE.md`):** Never push or deploy without explicit user approval; commits authored by Dwreck with no AI attribution lines; no DOA4/DOAX2 game bytes in public repos; never touch `userdata/`; `xex/DOA4` is read-only.
- **Wire strictness:** All new TCP messages must follow strict encoding/decoding (`encodeStrict` / `decodeWith` in Go, pure `rpo_wire.{h,cpp}` in C++) and have round-trip vectors in `server/testdata/wire_vectors.json`.
- **Server-first rollout:** Updated `d4ro-server` deploys to the droplet before releasing clients that send the new friend/presence/invite frames. Server only pushes unsolicited friend/presence/invite frames to connections that have sent `FRIENDS_SYNC`.
- **Gamepad & keyboard navigation:** The new Esc tab must work seamlessly with `doa4_pad_menu` (Guide button open, LB/RB tab stepping, D-pad/left-stick navigation, A/B activate/cancel, `QuitNav` jump from the rightmost tab) and `WidestRow()` auto-sizing.
- **Pure UI view separation:** Follow `doa4_online_view` — put Friends tab view/formatting/enablement logic in a pure header/source (`doa4_friends_view.{h,cpp}`, no ImGui/SDK) so it is unit-tested in host tests.

---

## 4. Approaches Considered

### Approach A — Native `d4ro-server` TCP push + Xbox 360 native invite/presence pipeline *(Picked)*
- Add friend, presence, invite, and room-lookup messages (`80..93`) onto the existing authenticated `rpo` TCP stream (`kProto = 3`, additive).
- Feed DOA4's own `XUserSetContext(0x8001)` presence updates + `d4ro-server`'s authoritative room state into real-time pushes.
- Join lobbies via DOA4's native Xbox 360 invite pipeline (`XN_LIVE_INVITE_ACCEPTED` -> `XInviteGetAcceptedInfo` `0xFC/0x00058023` -> `XSessionSearchByID` `0xFB/0x000B001B`).
- Enforce public vs. private slots and invite grants inside `server/internal/rooms`.
- **Trade-off:** Requires Task 0 XEX recon to confirm exact presence context IDs, `XInviteGetAcceptedInfo` buffer layout, and mid-lobby slot change behavior, plus coordinated server-first rollout.

### Approach B — Separate HTTP/JSON Friends API (CTR RyuNET style) + Native invite-join *(Dropped)*
- Expose `/friends*` HTTP endpoints on `d4ro-server` polled by a background client thread while keeping rooms on binary TCP.
- **Why dropped:** Duplicates auth/signing, requires opening/proxying a second port on the droplet, introduces polling lag for invites and online status, and splits room slot/invite state across two listeners.

### Approach C — Native `d4ro-server` TCP push + Lobby-browser filter instead of native invite-join *(Dropped)*
- Same server/slot/UI model as Approach A, but clicking Join filters `XSessionSearch` to surface the friend's room in DOA ONLINE's lobby browser instead of calling `XInviteGetAcceptedInfo`.
- **Why dropped:** Clunky UX — players must manually navigate into DOA ONLINE → Custom Match → Search → Join instead of jumping straight into the lobby from anywhere.

**Why Approach A:** Reuses the existing authenticated TCP connection for zero-latency push, leverages DOA4's built-in Xbox 360 invite-jump and presence hooks, and keeps room slot enforcement and invite grants atomic inside `rooms.Table`.

---

## 5. Detailed Design

### 5.1 Unique Case-Insensitive Gamertags & Duplicate Rollout

**Normalization & uniqueness (`server/internal/store/store.go`):**
- Canonical key for uniqueness: `normName(name) = strings.ToLower(strings.TrimSpace(name))`. (Existing Xbox-style gamertag validation in `server/internal/names` stays in effect: 1–15 ASCII letters, digits, single spaces, starting with a letter.)
- Maintain an in-memory map `nameOwners map[string]uint32` (`normName -> player Number`) rebuilt on `Open()` and kept in sync on every `SignIn()` / admin reset.
- **Existing duplicates on upgrade (`Open()`):**
  - When loading `players.json`, sort all existing player records by ascending `Number` (since `Number` is assigned monotonically from `LastNumber`, the lowest `Number` is strictly the oldest account; avoids clock-skew or missing-`Created` ambiguity).
  - For each record whose `names.Check(r.Name) == nil`: if `normName(r.Name)` is not yet in `nameOwners`, assign `nameOwners[norm] = r.Number`. Otherwise, leave the newer duplicate's stored `r.Name` untouched on disk, but do **not** register them as owner of that name.
  - Default/generic names like `Player` are *not* specially reserved *(my call)* — the oldest account holding `Player` keeps it and newer accounts are asked to pick another.
  - **`d4ro-probe` exemption *(my call, builder check Q1)*:** Exempt the probe name `"PROBE"` (case-insensitive) from `nameOwners` uniqueness checks and exclude it from `FRIEND_SEARCH`. This keeps existing `d4ro-probe` binaries and `TestProbeSignsIn` working untouched during server-first rollout without polluting friend search results.
- **At `SignIn(pub, name)`:**
  - Validate `names.Check(name)` as before (`ErrName` -> `RefuseName`).
  - Look up `owner, taken := nameOwners[normName(name)]`.
  - If `taken` and (this is a new key OR `owner != existingPlayer.Number`): return a new `store.ErrNameTaken`.
  - `reqside/handshake.go` maps `store.ErrNameTaken` to `RefuseName` (`code = 2`) with text:
    `"That gamertag is already taken. Pick another in Esc > Online."`
    *(Within `MaxRefuseText = 120` bytes; existing `0.4.41` clients already display `RefuseName` and unlock the Gamertag field in Esc > Online so the player can save a new name and restart.)*
  - If an existing player signs in with a *new* free name: release their old `nameOwners` entry (if they owned it), assign the new name, persist `players.json`, and update `nameOwners`. If the player was previously a duplicate loser and signs in with a free name, they immediately claim it.
  - When a player renames, push a `FRIEND_PRESENCE` update (carrying their new `Name`) to any currently online friends so their lists update live.

### 5.2 Persistent Friendships, Requests & Search

**Persistence (`server/internal/store/store.go`, `players.json`):**
Add optional fields to `record` (`omitempty` so existing `players.json` loads cleanly):
```go
Friends          []uint32 `json:"friends,omitempty"`
IncomingRequests []uint32 `json:"incoming_requests,omitempty"`
OutgoingRequests []uint32 `json:"outgoing_requests,omitempty"`
AppearOffline    bool     `json:"appear_offline,omitempty"`
RoomJoinPolicy   uint8    `json:"room_join_policy,omitempty"` // 0 = Open (default), 1 = InviteOnly
```
- All friend relationships are stored by permanent player `Number` (never by gamertag).
- **Bounds *(my calls)*:**
  - `MaxFriends = 100` per player.
  - `MaxPendingRequests = 50` incoming and `50` outgoing per player.
  - `MaxSearchResults = 20` per prefix search.
- **Validation on `Open()`:** Verify referenced `Number`s exist in `Players` (prune dangling references if any were manually removed) and preserve symmetry (`A in B.Friends <=> B in A.Friends`, `A in B.IncomingRequests <=> B in A.OutgoingRequests`).
- **Atomic operations in `store.Store` (single `s.save()` per mutation):**
  - `SendFriendRequest(fromNum, targetNum)`:
    - Rejects self (`StatusSelf`), unknown target (`StatusNotFound`), already friends (`StatusAlreadyFriend`), duplicate outgoing (`StatusAlreadyRequested`), sender friend list full (`StatusListFull`), target friend list full (`StatusTargetFull`), or pending-request caps (`StatusTooManyPending`).
    - **Mutual request auto-accept:** If `targetNum` is already in `from.IncomingRequests`, atomically remove the pending request and add both to each other's `Friends` lists, returning `StatusAutoAccepted` (both clients get notified as newly minted friends!).
  - `AcceptFriendRequest(selfNum, fromNum)`: verifies `fromNum` is in `self.IncomingRequests` (else `StatusGone`), checks both players are under `MaxFriends`, moves both into `Friends`.
  - `DeclineFriendRequest(selfNum, fromNum)` / `CancelFriendRequest(selfNum, targetNum)`: removes from both incoming & outgoing lists.
  - `RemoveFriend(selfNum, friendNum)`: removes from both `Friends` lists.
  - `AcceptAllRequests(selfNum)` / `DeclineAllRequests(selfNum)`: processes all incoming requests in one atomic save (for `AcceptAll`, stops cleanly if `MaxFriends` is reached and leaves remaining requests pending).
  - `SearchPlayers(selfNum, prefix)`: case-insensitive prefix match over `nameOwners` (skipping `selfNum` and any name failing `names.Check`, sorted: exact match first, then online/alphabetical, capped at `MaxSearchResults = 20`), returning `(number, name, relation)` where `relation` is `0 None`, `1 Friend`, `2 Outgoing`, `3 Incoming`. Requires at least 1 non-space character in `prefix`.

### 5.3 Public vs. Private Lobby Slots & Invite Grants (`server/internal/rooms/rooms.go`)

**Room slot state:**
Upgrade `room` and `Member` in `rooms.go` to track slot allocation explicitly:
```go
type SlotKind uint8
const (
    SlotPublic  SlotKind = 0
    SlotPrivate SlotKind = 1
)
```
- Each `room` stores:
  - `pubSlots uint8`, `privSlots uint8` (from `ROOM_CREATE` / `ROOM_CLAIM` — and `ROOM_SLOTS_SET` if DOA4 can change slots mid-lobby; see Section 5.8).
  - `effectiveCap int`: `min(int(pubSlots)+int(privSlots), t.cfg.Cap)` (if a host sets `pub+priv == 0`, fall back to `t.cfg.Cap` as public slots for safety).
  - Each `roomMember` stores `Member` + `slot SlotKind`.
  - `filledPub() int` and `filledPriv() int` derived directly from `r.members` (single source of truth — never drifts!).
  - `invites map[uint32]inviteGrant` (`inviteeNumber -> {inviter uint32, expires time.Time}`).
- **Host slot on `CreateWhy`:**
  - If `pubSlots > 0`: host occupies `SlotPublic`.
  - Else (`pubSlots == 0 && privSlots > 0`, i.e. a 100% private lobby): host occupies `SlotPrivate`.
  - *(Note: Task 0 recon verifies whether DOA4's `XSessionCreate` counts the host inside `public_slots` or `private_slots` when creating e.g. 4 players with 2 or 3 private slots, so our counts match DOA4's lobby UI 1:1.)*
- **Invite grants:**
  - **Any current member of a room** (host or non-host, in both Open and Closed / private lobbies) can invite their online friends to that room via `FRIEND_INVITE(sid, target_number)` — or `target_number == 0` for **Invite all online friends** (excluding friends already in the room).
  - **Invite eligibility check:** Refused with `StatusRoomFull` if the room has `len(r.members) >= effectiveCap` (no open slot of any kind).
  - Recording an invite stores `r.invites[inviteeNumber] = {inviter, now + 5*time.Minute}` (refreshing TTL if re-invited).
  - Invites are cleared automatically when the room closes/expires, when the invitee joins the room, or after 5 minutes; they survive host migration (`ROOM_CLAIM`).
- **Admission rules on `Join(m, sid)`:**
  1. Existing checks: not already in a room (`StatusInRoom`), room exists and `!r.hostAbsent` (`StatusNoRoom`), `m.Build == r.build` (`StatusRefused`), `len(r.members) < effectiveCap` (`StatusFull`).
  2. Check whether `m.Number` holds a valid (unexpired) invite in `r.invites`:
     - **Invited joiner:**
       - If `filledPriv < int(r.privSlots)` → admit as **`SlotPrivate`**.
       - Else if `filledPub < int(r.pubSlots)` → admit as **`SlotPublic`**.
       - Else → `StatusFull`.
       - Delete `r.invites[m.Number]` on success.
     - **Uninvited joiner (public `Search` OR direct friend `Join`):**
       - If `filledPub >= int(r.pubSlots)` → **`StatusFull`**! Uninvited players **never** consume private slots.
       - Admit as **`SlotPublic`**.
- **Scope of host `RoomJoinPolicy == InviteOnly` ("Closed (invite only)"):**
  - Controls **Friends-tab direct Join only** (not public matchmaking). When the host's policy is `InviteOnly`, `FRIEND_PRESENCE` sets `invite_only = true` (disabling the **Join** button unless the viewer holds a valid invite) and `ROOM_LOOKUP(sid)` refuses uninvited direct-Join requests with `StatusInviteOnly`.
  - Public `ROOM_SEARCH` and `ROOM_JOIN` follow DOA4's own `pubSlots` / `privSlots` counts (a host who wants a 100% private room hidden from public matchmaking sets all non-host slots to Private in DOA4's lobby settings as usual).
- **Public `Search` (`ROOM_SEARCH` / `ROOM_LIST`) & dynamic `Record` counts:**
  - `Search` skips any room where `filledPub >= int(r.pubSlots)` or `len(r.members) >= effectiveCap` (so rooms with only private slots left do not appear in public search).
  - Whenever returning a `Listing` (from `Search` or `Lookup`), `rooms.go` updates `open_public`, `open_private`, `filled_public`, and `filled_private` inside the `Record` map (if the record decodes cleanly) so DOA4's lobby browser and `XSessionSearchByID` both see live slot counts!
- **Member leave / disconnect:** Removes the member and naturally frees whichever `SlotKind` they held.
- **Host migration (`ROOM_CLAIM`):** Updates `pubSlots`, `privSlots`, `effectiveCap` from the claim while keeping remaining members and active `invites`.
- **`Lookup(asker, build, sid, hostJoinPolicy)` (for `ROOM_LOOKUP` / `XSessionSearchByID`):**
  - If the room exists, `!hostAbsent`, and `build == r.build`:
    - If `asker` has a valid unexpired invite in `r.invites` and `len(r.members) < effectiveCap`: return the room `Listing` + slot breakdown + `has_invite = true` (even if `filledPub == pubSlots`, so an invited friend can look up and join a private-slots-only room!).
    - Else if `hostJoinPolicy == InviteOnly`: return `StatusInviteOnly` with slot breakdown (blocks uninvited Friends-tab direct Join).
    - Else if `filledPub >= int(r.pubSlots)` or `len(r.members) >= effectiveCap`: return `StatusFull` with slot breakdown so the UI can explain *"Private slots only"* or *"Full"* before disturbing the game.
    - Else: return the room `Listing` + slot breakdown (`has_invite = false`).

### 5.4 Live Presence & Activity Tracking

**Activity enum (`uint8`, shared Go/C++):**
| Code | Label shown in Friends list | Source |
|---:|---|---|
| `0` | `In Menus` | Default / `X_CONTEXT_PRESENCE` main menu |
| `1` | `Story Mode` | `X_CONTEXT_PRESENCE` / `kGameModeAddr == 3` |
| `2` | `Time Attack` | `X_CONTEXT_PRESENCE` / `kGameModeAddr == 4` |
| `3` | `Survival` | `X_CONTEXT_PRESENCE` / `kGameModeAddr == 5` |
| `4` | `Versus` | `X_CONTEXT_PRESENCE` / guest mode |
| `5` | `Team Battle` | `X_CONTEXT_PRESENCE` / guest mode |
| `6` | `Sparring` | `X_CONTEXT_PRESENCE` / guest mode |
| `7` | `Watch Mode` | `X_CONTEXT_PRESENCE` / guest mode |
| `8` | `DOA Online Menus` | `X_CONTEXT_PRESENCE` online menu / Zack Shop / Leaderboards |
| `9` | `DOA Online Lobby` | `CurrentSid() != 0` and not fighting (server-enriched with slot counts!) |
| `10` | `In Online Match` | `CurrentSid() != 0` and room started / fight active |
| `11` | `Private 1v1 Match` | P2P lobby-code session active (`in_session == true`) |

- **How the client computes & sends it:**
  - `rp_live.cpp` already intercepts `XUserSetContext` (`0xFB / 0x000B0006`). Whenever `context_id == 0x00008001` (`X_CONTEXT_PRESENCE`) or `0x0000800A` (`X_CONTEXT_GAME_MODE`) changes (combined with `rpo::live::CurrentSid()`, match active state, and P2P `in_session`), compute the `Activity` code and — only when it changes — send `PRESENCE_SET(activity, privacy_flags)` over `rpo::Client`.
  - Task 0 recon maps every one of DOA4's 20 `X_CONTEXT_PRESENCE` call sites (`0..11`) to the exact table above.
- **How `d4ro-server` enriches & fans out presence:**
  - Each active `reqside` session initializes `appearOffline` and `roomJoinPolicy` directly from `players.json` at sign-in *(my call, builder check Q4: server `players.json` is the single source of truth for account privacy settings — they are NOT duplicated into `dead_or_alive_4.toml`, which guarantees zero spurious `"is online"` toast leaks on boot when `AppearOffline` is enabled and keeps privacy settings portable with the player's `identity` file)*.
  - Whenever a player signs in, disconnects, sends `PRESENCE_SET`, creates/joins/leaves/starts/ends/claims a room, or has a room's slot occupancy change, `reqside` notifies online friends who have synced (`friendsSynced == true`) via `FRIEND_PRESENCE_PUSH`.
  - **Appear Offline rule:** When `appearOffline == true`, the server reports `online = false` (no activity, no room info) to all friends and suppresses sign-in/activity pushes for that player. Toggling Appear Offline off immediately pushes `online = true` + current activity/room to online friends; toggling it on pushes `online = false`.
  - **Room presence formatting (pure client view):**
    - `open_pub > 0`: `"DOA Online Lobby (3/6, 2 open)"` (or `"In Online Match (3/6, 2 open)"`)
    - `open_pub == 0 && open_priv > 0`: `"DOA Online Lobby (4/6, Private slots only)"`
    - `open_pub == 0 && open_priv == 0`: `"DOA Online Lobby (6/6, Full)"`
    - If friend is on a different build: appends `"(different version)"` and disables Join.

### 5.5 Wire Protocol (Additive on `kProto = 3`)

New TCP frame types in `server/internal/wire/tcp.go` and `src/retail/rpo_wire.{h,cpp}` (using the free `80..93` range; `WELCOME` and `kProto = 3` are unchanged):

| Type | Name | Dir | Body |
|---:|---|---|---|
| `80` | `FRIENDS_SYNC` | C→S | empty (marks session as friends-capable; triggers initial snapshot + future pushes) |
| `81` | `FRIENDS_STATE` | S→C | `req: u32`, `privacy_flags: u8`, `n_friends: u8` (≤100) × `FriendEntry`, `n_in: u8` (≤50) × `ReqEntry`, `n_out: u8` (≤50) × `ReqEntry`, `n_invites: u8` (≤32) × `InviteEntry` |
| `82` | `FRIEND_SEARCH` | C→S | `prefix: str15` |
| `83` | `FRIEND_SEARCH_RESULT` | S→C | `req: u32`, `count: u8` (≤20) × `{number: u32, name: str15, relation: u8}` |
| `84` | `FRIEND_ACTION` | C→S | `op: u8` (`1 ReqByName`, `2 ReqByNum`, `3 Accept`, `4 Decline`, `5 Cancel`, `6 Remove`, `7 AcceptAll`, `8 DeclineAll`), `target_number: u32`, `target_name: str15` |
| `85` | `FRIEND_ACTION_RESULT` | S→C | `req: u32`, `status: u8`, `target_number: u32`, `target_name: str15` |
| `86` | `PRESENCE_SET` | C→S | `activity: u8`, `privacy_flags: u8` (bit 0 = `appear_offline`, bit 1 = `invite_only_rooms`, bit 2 = `persist_options`) -> `ACK` |
| `87` | `FRIEND_INVITE` | C→S | `sid: [8]byte`, `target_number: u32` (`0` = all online friends) |
| `88` | `FRIEND_INVITE_RESULT` | S→C | `req: u32`, `status: u8`, `sent_count: u8` |
| `89` | `ROOM_LOOKUP` | C→S | `sid: [8]byte` |
| `90` | `ROOM_LOOKUP_RESULT` | S→C | `req: u32`, `status: u8`, `flags: u8` (bit 0 = `has_room`, bit 1 = `has_invite`, bit 2 = `invite_only`), `pub_slots: u8`, `priv_slots: u8`, `filled_pub: u8`, `filled_priv: u8`, `effective_cap: u8`, optional `RoomEntry` |
| `91` | `FRIEND_PRESENCE_PUSH` | S→C | `FriendEntry` (single friend updated state) |
| `92` | `FRIEND_EVENT_PUSH` | S→C | `event: u8` (`1 ReqReceived`, `2 ReqAccepted`, `3 ReqDeclined`, `4 ReqCancelled`, `5 FriendRemoved`), `number: u32`, `name: str15` |
| `93` | `FRIEND_INVITE_PUSH` | S→C | `InviteEntry` (`sid: [8]byte`, `inviter_number: u32`, `inviter_name: str15`, `pub_slots: u8`, `priv_slots: u8`, `filled_pub: u8`, `filled_priv: u8`, `effective_cap: u8`, `expires_s: u16`) |

**Shared `FriendEntry` wire fields:**
- `number: u32`, `xuid: u64`, `name: str15`, `flags: u8` (bit 0 = `online`, bit 1 = `in_room`, bit 2 = `in_match`, bit 3 = `same_build`, bit 4 = `invite_only`, bit 5 = `has_invite`), `activity: u8`, `sid: [8]byte` (zero if `!in_room`), `pub_slots: u8`, `priv_slots: u8`, `filled_pub: u8`, `filled_priv: u8`, `effective_cap: u8`.
- Size check: ~44 bytes per friend × 100 friends = ~4.4 KB, well inside `kMaxFrameBody` (65,514 bytes).
- **Rate limiting:** Uses the existing per-connection token bucket (`ReqRate = 50/s`, `ReqBurst = 100`) plus a dedicated cooldown on `FRIEND_INVITE` (e.g. max 1 invite per `(inviter, invitee, sid)` every 15 seconds, preventing invite toast spam *(my call)*).

### 5.6 Native Xbox 360 Invite-Join & Friend Hooks (`src/retail/`)

1. **`XamUserAreUsersFriends` (`0x82B5E0DC`) *(my call, builder check Q2)*:**
   - Keep all client changes inside `wt-0440-fire-audio` (no `rexglue-sdk` ABI change or SDK rebuild). Hook the single caller of `__imp__XamUserAreUsersFriends` (`generated/default/dead_or_alive_4_recomp.81.cpp:24923`) via `REX_HOOK_RAW` to check `rpo::live::IsFriendXuid(xuid)` so DOA4's own UI friend indicators automatically reflect the player's server friends list.
2. **Joining a lobby from **Esc > Friends** (Invite *Join* or open-room direct *Join*):**
   - **Pre-flight checks (before disturbing the running game):**
     - If already in `sid`: show inline notice *"You are already in this lobby."*
     - If in an active P2P 1v1 session (`in_session`): show *"Leave your current 1v1 session before joining a DOA ONLINE lobby."*
     - If DOA4 is in a state where `XN_LIVE_INVITE_ACCEPTED` cannot safely interrupt (to be confirmed in Task 0 recon; e.g. mid-save or mid-offline-fight if unsafe): show *"Return to the menus to join this lobby."*
   - **Server lookup (`ROOM_LOOKUP(sid)`):**
     - Client submits `ROOM_LOOKUP(sid)` asynchronously (with a brief `"Joining..."` state in the Friends tab).
     - If `status != 0` (room gone, full, different build, or uninvited with no open public slot / invite-only): display the clear reason inline in the Friends tab and clear stale invites for that `sid`.
   - **Native Xbox 360 invite trigger:**
     - Store `PendingInvite` in `rpo::live`:
       - `XINVITE_INFO` (84 bytes big-endian): `xuidInvitee = self_xuid`, `xuidInviter = inviter_xuid` (or host XUID for direct join), `dwTitleID = 0x544307D1`, `hostInfo` = 60-byte `XSESSION_INFO(sid, host_number)` via `rp::session::InfoBytes`, `fFromGameInvite = 1`.
       - Cached `RoomEntry` for `sid`.
     - Close the Esc menu (deferred on UI thread) and queue notification `XN_LIVE_INVITE_ACCEPTED` (`0x02000002`, param `0`) in `rp_live.cpp`'s `XNotifyGetNext` queue.
   - **XEX callback sequence:**
     - DOA4 polls `XNotifyGetNext`, receives `0x02000002`, and calls `sub_82963790` (`XInviteGetAcceptedInfo` → `XMsgInProcessCall(0xFC, 0x00058023)`). `rp_live.cpp` answers it with the 84-byte `PendingInvite` struct and returns `0`.
     - DOA4 calls `sub_82449A48` → `XSessionSearchByID` (`0xFB / 0x000B001B`, 20-byte request `{user_index, sid, results_size, results_ptr}`). `rp_live.cpp` answers it with the cached single-room `XSESSION_SEARCHRESULT` (live `open_public`, `open_private`, `filled_public`, `filled_private`, `XSESSION_INFO`, contexts/properties) and returns `0`.
     - DOA4 runs its normal `XNetQosLookup` + `XSessionCreate` (join) + `ROOM_JOIN` flow and enters the lobby natively!

### 5.7 Esc Overlay UI & In-Game Toasts

**Esc Menu integration (`src/doa4_menu.{h,cpp}`, `src/doa4_friends_tab.{h,cpp}`, `src/doa4_friends_view.{h,cpp}`):**
- Add a dedicated **Friends** tab (`index 5`, between **Online** (`4`) and **Achievements** (`6`); `kTabCount = 7`).
- Update `MenuDialog::WidestRow()` so all 7 tab buttons fit without wrapping, and update `pad_menu::Spot` so pressing Right on the rightmost tab (`Achievements`) still jumps to `Quit Game` and Left returns cleanly.
- Tab label shows a live badge count of `pending_invites + incoming_requests` when > 0, e.g. `Friends (2)###friends_tab` (stable ImGui ID so focus never jumps when the count changes).

**Layout of the Friends tab (modeled closely on CTR's Friends tab):**
```
[ Pending Invitations (only shown when > 0) ]
  Alice invited you to their lobby (3/6, 1 private slot)   [Join] [Dismiss]
---------------------------------------------------------------------------
[ Friends (2/5) ]  [ Requests (1) ]  [ Add ]  [ Options ]
---------------------------------------------------------------------------
(Friends sub-tab)
  [Invite all online]   (shown/enabled only when you are in a DOA ONLINE lobby with space)
  v In your current lobby (1 non-friend)
      Bob                                                  [Add Friend]
  v Online (2)
      Alice    DOA Online Lobby (3/6, 2 open)              [Join] [Invite] [Remove]
      Kenji    Story Mode                                         [Invite] [Remove]
  > Offline (3)
      Ryu      Offline                                                     [Remove]
```

- **Friends sub-tab:**
  - **[Invite all online]** button when you are in a DOA ONLINE room with at least one open slot (public or private); disabled with a note if your room is full.
  - **"In your current lobby"** collapsible strip (when in a DOA ONLINE room with non-friend members): lists each non-friend room member with a one-click **[Add Friend]** button (or `Request sent`).
  - **Online (N)** list: Gamertag, live activity / room status, and contextual action buttons:
    - **[Join]**: shown when the friend is in a DOA ONLINE room; enabled when `(has_invite || (!invite_only && open_pub > 0)) && same_build && !in_same_room`. Disabled states show a clear short reason (`Full`, `Private only`, `Invite-only`, `Old/new ver`).
    - **[Invite]**: shown when you are in a DOA ONLINE room and the friend isn't in your room; enabled when your room has an open private or public slot.
    - **[Remove]**: two-step inline confirm (`Remove` → `Sure? Remove`, resetting if you leave the tab or click elsewhere, matching CTR).
  - **Offline (M)** collapsible section: Gamertag, `Offline`, `[Remove]` (two-step confirm).
- **Requests sub-tab:**
  - Incoming requests: **[Accept all]** / **[Decline all]** buttons, then rows with `[Accept]` `[Decline]`.
  - Outgoing requests (*"Requests you sent"*): rows with `[Cancel]`.
- **Add sub-tab:**
  - Gamertag search input (15 chars) + **[Search]** button (Enter submits).
  - Results list with `[Add Friend]` (or `Friend` / `Request sent` / `[Accept]`).
  - Timed status feedback line (`TimedText`, 6 s) for all actions (sent, accepted, removed, errors).
- **Options sub-tab:**
  - `[ ] Appear offline` (stored authoritatively in server `players.json`; loaded from `FRIENDS_STATE` and updated via `PRESENCE_SET(persist_options)` — not duplicated in `dead_or_alive_4.toml`).
  - `Who can join my lobbies:` `(o) Open (any friend can join open slots)` / `( ) Closed (invite only)` (stored authoritatively in server `players.json`; loaded from `FRIENDS_STATE` and updated via `PRESENCE_SET(persist_options)`). Note below explaining that DOA4's private lobby slots *always* require an invite regardless of this setting, and anyone inside a lobby can still invite their friends.
  - `[x] Show friend notifications` (`doa4_friends_notices`, saved locally in `dead_or_alive_4.toml`, default true) — requests, lobby invites, accepted requests.
  - `[x] Notify when a friend comes online` (`doa4_friends_online_notices`, saved locally in `dead_or_alive_4.toml`, default true; disabled when friend notifications are off).
- **In-game Toast Notifications (`src/doa4_net_overlay.{h,cpp}`):**
  - Small FIFO toast queue (max 4 queued, 5 s display each, bottom-right or top-right corner clear of the match box & FPS line) rendered via `NetOverlay` only while a toast is active (`NeedsContinuousPaint() == false` preserved):
    - Friend came online: `"<Name> is online"`
    - Friend request received: `"<Name> sent you a friend request — Esc > Friends"`
    - Friend request accepted: `"<Name> is now your friend"`
    - Lobby invite received: `"<Name> invited you to a lobby — Esc > Friends"` (shown even if online notices are off, unless all friend notices are muted; also plays no intrusive focus steal).

### 5.8 Open Recon Items (Task 0 of Implementation Plan) & What's Left to the Builder

Before implementing the guest/XEX hooks, the builder must verify four concrete XEX details (Task 0 recon):
1. **Exact `X_CONTEXT_PRESENCE` (`0x8001`) + `X_CONTEXT_GAME_MODE` (`0x800A`) ID mapping:** Verify all 20 call sites (`0..11`) against DOA4's modes/menus (Story, Time Attack, Survival, Versus, Team Battle, Sparring, Watch, Main Menu, DOA Online menus/lobby/match) so every presence label is 100% accurate.
2. **`XSessionCreate` `(public_slots, private_slots)` & mid-lobby changes:** Verify exact `(public_slots, private_slots)` values DOA4 passes when hosting a lobby with private slots (including whether host occupies a public slot or private slot when `pub == 0` vs `pub > 0`), and whether changing max players or private slots in DOA4's in-lobby settings calls `XSessionCreate`, updates QoS, or modifies memory without a new `XMsg` (if DOA4 can change slots mid-lobby, add a lightweight `ROOM_SLOTS_SET` frame so `d4ro-server` stays in sync).
3. **`XInviteGetAcceptedInfo` (`0xFC / 0x00058023`) exact buffer layout in `sub_82963790`:** Confirm the exact XLiveBase wrapper struct passed to `XMsgInProcessCall(0xFC, 0x00058023)` and verify `XSessionSearchByID` (`0xFB / 0x000B001B`) request/reply offsets end-to-end.
4. **Safe screens for `XN_LIVE_INVITE_ACCEPTED` (`0x02000002`) & `XamUserAreUsersFriends` caller:** Confirm in a live two-client test whether `sub_82449A48` cleanly transitions from Main Menu, inside another DOA ONLINE room, and mid-offline-match (or if mid-offline-match should show *"Return to the menus to join"* instead), and confirm the register/stack contract around the single `__imp__XamUserAreUsersFriends` call site (`dead_or_alive_4_recomp.81.cpp:24923`) for `REX_HOOK_RAW`.

**Left to the builder:**
- Exact ImGui spacing/column widths, colors matching existing Esc menu palette (`kNoteColor`, `kDoneColor`, `kErrorColor`), and toast placement coordinates so they don't overlap the F7 FPS line, F9 match box, or achievement toast.
- Go internal package layout (`server/internal/friends` vs methods on `store` + `reqside`), `FakeServer` test helpers, `wire_vectors.json` test cases, and host/e2e test suites.
- Admin CLI inspection additions (optional: showing friend count in `d4ro-server` inspect output).
