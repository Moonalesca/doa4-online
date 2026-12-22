# Online Lobby UX, Connection Quality & Spectator Toggle Design

**Date:** 2026-12-22
**Branch / Worktree:** `feat/online-lobby-ux` (`C:\Users\fsop1\doa4\wt-online-lobby-ux`, branched from `0.4.44` @ `de65ac6e`)
**Status:** Ready for user approval (builder-checked)

## 1. Intent & Why

Players in DOA ONLINE lobbies need better visibility and control over match quality, rules, and spectator controls:
1. **Connection transparency in matches:** Players want to see whether their opponent (and themselves/partners) are on a **Wired** or **Wi-Fi** connection next to their gamertag while fighting.
2. **Pre-match rule clarity:** Players readying up in a lobby before character select shouldn't have to dig into the Room Menu -> Room Settings viewer to discover Game Type, Health, Timer, and Rounds; those rules should be visible directly on the ready-up screen using DOA4's own in-game UI.
3. **Host ping gating:** Lobby creators want a **Max Ping** setting (`Off`, `100`, `150`, `200`, `250 ms`) when creating a lobby so high-latency joiners are blocked from entering and shown a clear reason — measured strictly against the **room creator** (not other players, and not whoever currently holds DOA4's rotating match "crown"), unless the creator has left the lobby.
4. **Spectator camera icon toggle:** Currently pressing Back (`0x200`) while spectating both toggles the spectator HUD camera icon and opens/closes the chat box; remapping the camera icon toggle to the Kick button (Xbox **B**, `0x20`) removes the conflict.

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- **Feature 1 (Wired / Wi-Fi Fight HUD Icon):** Detect the OS network interface routing to `d4ro-server` (Windows and Linux), share the connection type via `d4ro-server` so all room members (fighters and spectators) know it, and render a crisp Wired or Wi-Fi symbol next to each active fighter's gamertag during online fights.
- **Feature 2 (Lobby Ready-Up Rules Display):** Render the current lobby's **Game Type** (Game Mode + Single/Tag), **Health**, **Timer**, and **Rounds** on the lobby ready-up screen before character select using DOA4's own native UI primitives, sprites, and localized strings.
- **Feature 3 (Create Lobby Max Ping + Pre-Join Creator Ping Check):** Add a native **Max Ping** setting (`Off / 100 / 150 / 200 / 250 ms`, default `Off`) to DOA4's Create Lobby form (`UiRoomSettingsPage`), enforce it in `d4ro-server` via a real pre-join two-way UDP ping probe to the room creator (session host), preserve the cap across host migration, allow explicit Friend Invites to bypass the cap, and show a clear native rejection message when a joiner exceeds the cap.
- **Feature 4 (Spectator Camera Icon Remap):** Change the spectator HUD camera icon (`0x000201D9`) visibility toggle in `src/doa4_app_hooks.cpp` from Back (`0x200`) to Xbox B / Kick (`0x20`).

### Non-Goals
- No in-room editing of Max Ping after lobby creation (Create Lobby only — avoids fighting DOA4's rotating-crown Room Settings lock).
- No changes to offline modes, lobby-code P2P (`DOA4_RP=off`), or fight simulation determinism.
- No server-wide matchmaking search filters or ping-based kicking of players already inside a lobby.
- No breaking bump to `kProto` (all new protocol messages/flags are additive on `kProto = 3`).
- No per-fighter connection-type icons inside lobby chat lists, leaderboards, or replay playback (fight HUD only).

### Anti-Goals (Failure Conditions)
- **Never mislabel a connection type:** If the OS interface cannot be classified reliably as Ethernet or Wi-Fi (e.g., VPN tunnel, virtual NIC, unknown), report `Unknown` and draw **no icon** rather than guessing.
- **Never corrupt rollback savestates or guest memory:** Feature 1 draws strictly host-side via `NetOverlay`; Features 2–4 announce/scope any guest memory writes cleanly and never touch fight-scene simulation memory.
- **Never check ping against the rotating in-game crown (`roster[0]`):** Always probe the server's **session host** (`rooms.Table` `members[0]`, the original room creator), transferring only if the creator leaves and host migration claims the room.
- **Never strand an existing member on server restart or transient expiry:** OnFrame Step 6 re-joins must authenticate with the existing room token and bypass the ping gate.
- **Never obscure core lobby UI or ready-up controls:** The native rules box must not cover fighter nameplates, the VS/queue panel, or the bottom `NetOverlay` ready-up bar (`y = 88%`).
- **Never add join latency when Max Ping is `Off`:** Rooms with `max_ping_ms == 0` follow the existing instant `ROOM_JOIN` path.

## 3. Constraints

- **Cross-platform parity:** Both Windows (MSVC/Clang) and Linux (including Steam Deck) builds must compile and work; OS interface detection must have clean platform implementations with a pure testable classification core.
- **Wire parity:** C++ (`src/retail/rpo_wire.{h,cpp}`) and Go (`server/internal/wire/`) must stay byte-for-byte identical, verified by `server/testdata/wire_vectors.json` and `tests/host/rpo_wire_host_test.cpp`.
- **Non-blocking guest/main threads:** All pre-join probe I/O runs on `rpo::Carrier`'s I/O thread and `rpo::Client`'s network thread; guest hooks only read atomics/mutex-guarded snapshots and hold `XSessionCreate` via the existing async hold table (`rp_live.cpp` / `rpo_live.cpp`).
- **Coordinated `d4ro-server` deployment:** Additive `kProto = 3` framing keeps wire compatibility clean while adding new server-handled message types.
- **No regressions to existing host/Go tests:** All existing `tests/host/*` and `go test ./...` suites must continue passing alongside new tests for every new pure module and protocol path.

## 4. Approaches Considered & User Selections

### Feature 1 — Wired / Wi-Fi Fight HUD Icon
- **Option 1A — Viewport-aligned ImGui vector icons in `NetOverlay` (Selected):** Draw crisp vector Wired (Ethernet plug/port) and Wi-Fi (signal arcs) icons via `ImDrawList` anchored beside DOA4's fight HUD gamertags, using `display::PictureRect` (matching `match_box`) and reading HUD visibility/active fighter slots from guest memory.
  - *Trade-off:* Resolution-independent sharpness (including 4K and ultrawide), zero sprite-sheet patching or rollback savestate risk.
- **Option 1B — Native DOA4 2D sprite injection (`spBase.xpr` + `sub_823BB470`):** Patch bitmap icons into DOA4's sprite archive and submit them inside `ui_StepFightHudSidePanels`.
  - *Trade-off:* Lower-res fixed bitmaps, `.xpr` binary patching complexity, and extra rollback-state coupling.

### Feature 2 — Lobby Rules Display on Ready-Up Screen
- **Option 2A — Compact native in-game rules panel (Selected):** Render a compact panel using DOA4's own UI box (`sub_824DAD50`), native localized strings (`sub_82388170`), native text (`sub_823BB568`), and native rule sprites (`sub_823BB340`, including the round pips `0xB0081`/`0xB0082`, 5-bar health gauge `0xB0083`/`0xB0084`, and mode/battle/timer icons) reading directly from `0x833FBF6C`.
  - *Trade-off:* 100% native visual match while staying compact and unobstructed on the ready-up screen.
- **Option 2B — Reuse DOA4's full `sub_824D2810` settings summary modal directly:**
  - *Trade-off:* Fixed 560×595 centered modal box that covers the middle of the ready-up screen and adds Room Name / large vertical spacing.

### Feature 3 — Create Lobby "Max Ping" & Creator Ping Check
- **Option 3A — Server-coordinated real pre-join two-way UDP ping probe to room creator (Selected):** Store `max_ping_ms` on the room in `d4ro-server`; when joining a ping-capped room, issue a short-lived pre-join probe permit so the joiner's `Carrier` probes the room creator (two-way hole-punched direct + relay, ~300–800 ms, 3 samples) before `ROOM_JOIN` admits them to `MEMBERS`. Reject with `StatusPingTooHigh` and show the native rejection message if median RTT exceeds `max_ping_ms`.
  - *Trade-off:* Accurate peer-to-peer RTT (works even when both players are geographically close to each other and far from the server), zero room-slot flicker, zero latency overhead when `Off`.
- **Option 3B — Server-RTT sum estimate (`joiner_server_rtt + creator_server_rtt`):**
  - *Trade-off:* Instant, but falsely rejects direct-connect peers who are near each other and far from the relay server.

---

## 5. Detailed Design

### 5.1 Feature 1: Wired / Wi-Fi Fight HUD Indicator

#### Connection Type Detection
- New pure enum & platform probe: `src/retail/rpo_conn_type.h` + `rpo_conn_type_win.cpp` / `rpo_conn_type_posix.cpp`.
- `enum class ConnType : uint8_t { kUnknown = 0, kWired = 1, kWifi = 2 };`
- **Detection logic (run once at `rpo::live::AtPostSetup` / TCP connect to `server_address`, off the main thread, and re-run on TCP reconnect):**
  - **Windows:** Call `GetBestInterfaceEx` targeting the resolved `d4ro-server` IPv4 `sockaddr_in` to obtain the outbound interface index, then match it in `GetAdaptersAddresses(AF_INET, ...)`:
    - `IfType == IF_TYPE_IEEE80211` (71) -> `kWifi`
    - `IfType == IF_TYPE_ETHERNET_CSMACD` (6) or `IfType == IF_TYPE_GIGABITETHERNET` (117) with `TunnelType == TUNNEL_TYPE_NONE` (excluding loopback / obvious software virtual adapters) -> `kWired`
    - Everything else -> `kUnknown`
  - **Linux:** Open a non-sending UDP socket `connect()`ed to `server_address:port`, call `getsockname()` to find the local IPv4, match the interface name via `getifaddrs()`, then classify:
    - `/sys/class/net/<iface>/wireless` exists or `/sys/class/net/<iface>/uevent` contains `DEVTYPE=wlan` -> `kWifi`
    - `/sys/class/net/<iface>/type == "1"` (`ARPHRD_ETHER`) and `/sys/class/net/<iface>/device` exists (real hardware NIC, not bridge/tun/veth/wireguard) -> `kWired`
    - Otherwise -> `kUnknown`
  - Pure classifier helpers (`ClassifyWindowsAdapter`, `ClassifyLinuxSysfs`) are unit-tested in `tests/host/rpo_conn_type_host_test.cpp`.

#### Wire Sync (`kProto = 3`, Additive)
- **New TCP message `TypeConnTypeSet = 94` (client -> server):**
  - Body: `u8 conn_type` (`0 = Unknown`, `1 = Wired`, `2 = Wi-Fi`; values `> 2` rejected by decoder).
  - Sent by `rpo::Client` immediately after `WELCOME` (and on every reconnect). Fire-and-forget `Post`.
- **Server storage (`server/internal/reqside/serve.go` & `rooms.go`):**
  - `conn` stores `connType uint8` (default `0`), copied into `rooms.Member.ConnType`.
  - When building `wire.Members` (`TypeMembers = 50`), the server encodes `connType` into `Member.Flags` bits 1..2:
    - `bit 0` (`0x01`): `host` (unchanged)
    - `bits 1..2` (`0x06`): `conn_type << 1` (`0=Unknown, 1=Wired, 2=Wi-Fi`)
  - Backward compatibility: existing `0.4.44` clients only read `(flags & 1u) != 0` (`src/retail/rpo_live.cpp:915`) and accept any `u8` in `rpo_wire.cpp:1091`.
- **Client storage (`src/retail/rpo_live.{h,cpp}`):**
  - `rpo::live` keeps a `member_conn_types` map (`xuid -> ConnType`) updated on every `MEMBERS` snapshot (plus local `ConnType` for our own XUID). Exposed via a lock-safe getter `ConnTypeOfXuid(uint64_t xuid)`.

#### Fight HUD Rendering (`NetOverlay` + HUD Hook)
- **Active fighter & HUD visibility tracking:**
  - Hook `ui_StepFightHudSidePanels` (`0x823CCD48`) during online fights (`0x8310B784 != 0` && `rpo::live::Online()` && scene is fight `base[kSceneStateAddr] == kSceneFight`):
    - Determine left-side (P1 / Team 0) and right-side (P2 / Team 1) active fighter XUIDs (including Tag partners in 2v2 Tag via `0x830C1B78` / `0x833FBF68` + side swap `kRoomSwapOffset`, verified against DOA4's own gamertag draw slots).
    - Read DOA4's fight HUD visibility/alpha state so icons hide automatically during intros, win poses, KO fadeouts, pause menu (`0x82FCCC3F != 0`), and replays.
  - Publish a compact mutex-guarded `FightConnHud` struct (`visible`, `is_tag`, `left_conn[2]`, `right_conn[2]`, and measured nameplate anchor coordinates/widths in 1280×720 virtual space — captured directly from the gamertag text draw call in the fight HUD so the icon sits cleanly right beside each player's name regardless of gamertag length).
- **Rendering in `src/doa4_net_overlay.cpp`:**
  - Map the 1280×720 virtual anchor point into display coordinates using `display::PictureRect` (respecting `present_letterbox` and ultrawide framing, pure math host-tested in `tests/host/display_host_test.cpp`).
  - Draw crisp vector glyphs with `ImDrawList` (with a dark outline/shadow for readability on any stage):
    - **Wired (`kWired`):** Clean Ethernet/RJ45 jack icon in cool cyan/white (`#E8F4FF` / `#64D2FF`).
    - **Wi-Fi (`kWifi`):** Classic 3-arc Wi-Fi fan + dot icon in warm amber/white (`#FFD166`).
    - **Unknown (`kUnknown`):** Nothing drawn.
  - Works identically for active fighters AND spectators watching a lobby match.

---

### 5.2 Feature 2: Lobby Ready-Up Rules Display (Native In-Game UI)

#### Target Screen & Visibility
- Active on DOA4's lobby ready-up / waiting screens prior to character select:
  - Controlled by DOA4's lobby-active flag `0x82E6F6AC != 0` while inside a DOA ONLINE room (`rpo::live::Online()` && `rpo::gate::InRoom()`) and on any of the lobby waiting/ready-up pages (`UiRoomLobbyPage` `0x82E74694`, `UiTeamLobbyPage` `0x82E746C0`, `0x82E746F0`, `0x82E74718` — which run `sub_824AFE60` / `sub_824AF790` and `ui_RoomDrawModeStatusCounts` `0x8239D4C8`).
  - Automatically hidden whenever:
    - Any online dialog / modal is open (`*(u32*)0x830CA810 != 0`),
    - The Room Menu (`0x824B6230`, `DAT_830CAC05 != 0`) or full Room Settings editor/viewer (`0x82E753E0` active or `sub_824D2810` open) is displayed,
    - The game transitions out of the lobby into character select or fight.

#### Rules Read from `0x833FBF6C` (38-byte `UiRoomMatchSettings`)
Read live every draw frame (so if the lobby leader edits settings in the room, the ready-up display updates immediately):
1. **Game Type:**
   - Game Mode (`base[0x833FBF6C + 0]`): localized via DOA4's own mode string table (same lookup as `sub_824D2810`: Winner-Stays, Tournament, Team Battle, Survival, Loser-Stays) + mode icon sprite.
   - Battle Type (`base[0x833FBF6C + 1]`): Single vs Tag (localized via DOA4's own battle-type table, matching `sub_824D2810`; normalized to mode default for Team Battle / Survival just as `sub_824D2810` does).
2. **Health (Life Gauge):**
   - `base[0x833FBF6C + 3]` (`0..4`: Smallest .. Largest) — drawn with DOA4's native localized label and DOA4's native 5-segment health pips (`sub_823BB340` sprites `0xB0083` filled / `0xB0084` empty).
3. **Timer (Time Limit):**
   - `base[0x833FBF6C + 4]` (`0..5`: e.g. 30 / 60 / 99 / No Limit) — drawn with DOA4's native localized label and native timer icon sprite (matching `sub_824D2810`).
4. **Rounds:**
   - `base[0x833FBF6C + 2] & 0x7F` — drawn with DOA4's native localized label and native round-count pips (`sub_823BB340` sprites `0xB0081` filled / `0xB0082` empty, 2 or 3 max matching `sub_824D2810`).

#### Native UI Layout & Placement (1280×720 Virtual Space)
- Drawn from a hook on the lobby draw pass (`ui_RoomDrawModeStatusCounts` `0x8239D4C8` or the lobby page's `draw` slot, after DOA4 queues its own lobby widgets and before `sub_823BF868` restores screen space).
- Uses DOA4's own `sub_824DAD50` translucent bordered UI panel + `sub_823BB568` UTF-16BE text + `sub_823BB340` native sprites (identical style, font, border, and alpha to DOA4's own lobby UI).
- Positioned as a compact rules bar/card in an open area of the ready-up screen cleanly above `y = 82%` so it never collides with fighter nameplates, the lobby countdown timer, or `NetOverlay`'s `y = 88%` ready-up prompt.
- Uses only a temporary guest stack frame (matching `DrawQuickPickerText` in `src/doa4_suits_hooks.cpp` and `sub_824D2810`), saving/restoring `PPCContext` and host `fpscr`/CSR around every guest draw call.

---

### 5.3 Feature 3: Create Lobby "Max Ping" Setting & Creator Ping Check

#### Allowed Values & Persistence
- Pure enum/helpers in `src/retail/rpo_max_ping.h`:
  - Allowed values: `0` (`Off` / No Limit), `100`, `150`, `200`, `250` (ms).
  - Default: `0` (`Off`).
  - *(Agent call)*: Persist last pick in `doa4.toml` via cvar `online_create_max_ping` (default `0 = Off`) so hosts who prefer a specific cap don't have to re-select it every time they create a lobby.

#### In-Game Menu Integration (`UiRoomSettingsPage` Only — User Decision 1A)
- **Create Lobby form (`UiRoomSettingsPage` `0x82E6FDE4`):**
  - Currently has 16 rows (`focusedRow` `0..15`: Create, Avatar, Lobby, Receptionist, TV, Name, Mode, Battle Type, Life, Rounds, Time, Players, Friend Slots, Grade, Language, Flag).
  - Hook the Create Lobby form's step, navigation, and draw functions (`ui_OnlineMenuStepCallbackB8` / `ui_StepWidgetListEntries` on `0x82E6FDE4`) to add a 17th native row (**"Max Ping"**, cycling `Off`, `100 ms`, `150 ms`, `200 ms`, `250 ms` with Left/Right D-pad/stick and native menu SFX `0xBC`), rendered with DOA4's own native text/panel/arrow primitives and help-bar text (`"Set the maximum ping allowed to join this lobby."`).
  - **No in-room editing UI:** `UiRoomSettingsPanel` (`sub_824D1160`) is left untouched (User Decision 1A).
  - *(Optional polish — left to builder)*: Display `Max Ping: N ms` on `UiRoomInfoPage` (`0x82E74018`) when viewing a ping-capped room in the browser.

#### Server Room Model, Creator Tracking & Host Migration (User Decision 2A)
- Add `maxPingMs uint16` to `rooms.room` (validated on create to `{0, 100, 150, 200, 250}`).
- **How `maxPingMs` travels on `ROOM_CREATE`:**
  - Client writes `"rpo_max_ping"` (decimal ASCII `"100"`, `"150"`, `"200"`, `"250"`; omitted when `0`) into `RoomCreate.record` (an existing `rp::meet::Record` key-value map already carried untouched in `RoomCreate`, `RoomList`, and `RoomLookupResult`).
  - Server parses and validates `"rpo_max_ping"` in `rooms.CreateWhy` (rejecting invalid non-allowed values with `StatusRefused`).
- **Creator vs. Crown semantics:**
  - In `rooms.Table`, `r.members[0]` is ALWAYS the **session host** (original room creator). DOA4's in-game match crown rotates purely in DOA4's guest roster packet (`0x17`) and **never** changes `r.members[0]`.
- **Host migration (`ROOM_CLAIM`, User Decision 2A):**
  - When the original room creator leaves, `rooms.go` enters `hostAbsent` until a remaining member claims the room via `ROOM_CLAIM`.
  - **Server preserves `r.maxPingMs` across `ROOM_CLAIM`:** `rooms.ClaimWhy` ignores any `"rpo_max_ping"` in `RoomClaim.record`, keeps the room's existing `r.maxPingMs`, and ensures `"rpo_max_ping"` is preserved in the newly stored `r.record` so subsequent `ROOM_LIST` and `ROOM_LOOKUP` results keep advertising the inherited cap.
  - While `r.hostAbsent == true` (brief migration window with no live session host), the ping gate is bypassed so migration cannot deadlock; once claimed, `r.members[0]` (the new session host) becomes the ping check target automatically.

#### Explicit Friend Invites & Friends-Tab Joins (User Decision 3A)
- **Explicit Friend Invites bypass Max Ping:** In `server/internal/rooms/rooms.go` and `reqside/serve.go`, if the joining player holds an unexpired explicit Friend Invite (`r.hasValidInvite(joiner, now)`) for `sid`, `ROOM_JOIN` admits them directly without requiring a probe or checking `maxPingMs` (matching how Friend Invites already bypass `InviteOnly` and public slot limits).
- **Uninvited Friends-tab joins ("Join Room"):** `FriendsBeginJoin` (`src/retail/rpo_live.cpp:3481`) already calls `ROOM_LOOKUP` first. When `ROOM_LOOKUP_RESULT` returns a room where `(flags & kLookupFlagHasInvite) == 0` AND `"rpo_max_ping"` > 0:
  - Run the pre-join ping probe **preflight** inside the Friends-join state machine *before* closing the Friends menu (`on_ready_close_menu`) or firing `XN_LIVE_INVITE_ACCEPTED`.
  - If the preflight probe fails (`rtt > max_ping_ms` or probe timeout), abort immediately while keeping the player in their current screen/lobby and display the rejection message right in the Friends tab / `NetOverlay` toast (`"Your connection speed doesn't meet the lobby criteria set by the host."`).
  - If the preflight probe passes, stash the unexpired `probe_token` + measured RTT (permit TTL extended to **10 s** to comfortably cover DOA4's invite-accepted transition into `XSessionCreate`), then fire `XN_LIVE_INVITE_ACCEPTED`; `BeginJoin` consumes the stashed probe result (or re-probes if expired) to submit `ROOM_JOIN_PING`.

#### Pre-Join Ping Probe Protocol (`kProto = 3`, Additive)
- **New TCP frame types (paired in `rpo_wire.h` and `server/internal/wire/tcp.go`):**
  - `TypeRoomProbeReq = 96` (C->S): `{Sid sid}`.
  - `TypeRoomProbeGrant = 97` (S->C):
    ```
    u32 req
    u8  status        // 0=OK, 3=NoRoom, 4=Full, 8=InviteOnly, 5=InRoom
    u16 max_ping_ms   // 0 = no ping check needed (proceed directly to ROOM_JOIN; also 0 when hostAbsent or HasValidInvite)
    u32 host_number   // session host player number (0 when max_ping_ms == 0)
    u8  host_ip[4]    // session host's live UDP IPv4 (0.0.0.0 if unknown)
    u16 host_port     // session host's live UDP port (0 if unknown)
    u8  probe_token[16]
    ```
  - `TypeRoomJoinPing = 98` (C->S):
    ```
    Sid sid
    u8  probe_token[16]
    u16 measured_rtt_ms  // 0xFFFF = probe failed / unreachable
    u8  path             // 0=none, 1=relay, 2=direct
    ```
    Replies with standard `ROOM_JOINED (type 15)` (reusing existing `RoomJoined` struct with new refusal codes `StatusPingTooHigh = 11` and `StatusProbeRequired = 12`).
  - `TypeRoomRejoin = 99` (C->S, **Agent call — resolves Step 6 recovery**):
    ```
    Sid sid
    Token token          // existing 128-bit room token proving prior membership
    ```
    Replies with standard `ROOM_JOINED (type 15)`. Used by `rpo_live.cpp` OnFrame Step 6 (re-join after server restart or room expiry): if `token == room.token`, server admits the returning member directly without requiring a ping probe.
- **New UDP datagram kinds on `D4RM` (`server/internal/wire/udp.go` & `rpo_wire.h`):**
  - `KindPreProbe = 9` (44 bytes total = 6-byte `D4RM` header + 38-byte body):
    `{u8 probe_token[16], u32 from, u32 to, u32 id, u32 t_ms, u8 peer_ip[4], u16 peer_port}`
    - Joiner sends `peer_ip = 0.0.0.0, peer_port = 0`.
    - When `udpside` forwards a relayed `KindPreProbe` to the creator, `udpside` stamps `peer_ip` / `peer_port` with the **joiner's live registered UDP endpoint** (enabling two-way NAT hole punching without an extra TCP push!).
  - `KindPrePong = 10` (38 bytes total = 6-byte `D4RM` header + 32-byte body):
    `{u8 probe_token[16], u32 from, u32 to, u32 id, u32 t_ms}`
- **Server `udpside` probe permit table (`server/internal/udpside/udpside.go`):**
  - Bounded map (`max 256` active permits, expiry sweep) keyed by `probe_token`:
    `{Sid, Joiner uint32, Host uint32, MaxPingMs uint16, CreatedAt time.Time, ExpiresAt time.Time (10 s), PendingSent map[uint32]time.Time, RelayRtts []uint32, Used bool}`.
  - On `KindPreProbe` from `joiner`'s registered UDP endpoint matching an active permit `(joiner -> host)`:
    - Rate-limited via existing relay bucket.
    - Records send timestamp for `id`, stamps `joiner`'s registered `ip:port` into `peer_ip`/`peer_port`, and forwards `KindPreProbe` to `host`'s registered UDP endpoint.
  - On `KindPrePong` from `host`'s registered UDP endpoint matching `(host -> joiner)` and a pending `id`:
    - Computes server-observed relay RTT `now - sentAt` and appends to `permit.RelayRtts`.
    - Forwards `KindPrePong` back to `joiner`'s registered UDP endpoint.
- **Creator `Carrier` two-way hole-punch & reply handling (`src/retail/rpo_carrier.cpp`, Agent call):**
  - On receiving `KindPreProbe` where `to == our_number` (rate-limited to max 30 replies/sec total to prevent reflection abuse):
    - Echo `KindPrePong{probe_token, from=our_number, to=pkt.from, id=pkt.id, t_ms=pkt.t_ms}` back to the datagram's source address (server for relayed probes, joiner for direct probes).
    - **Two-way NAT hole punch:** When `KindPreProbe` arrived from the server and carries a usable `peer_ip:peer_port` (`EndpointUsable`), *also* send a direct `KindPrePong` (or hole-punch packet) directly to `peer_ip:peer_port` (at most 2 per `probe_token`) so the creator's NAT opens a pinhole for the joiner's direct `KindPreProbe` packets!
    - Never touches `members_`, `room_token_`, or the game's inbound ring.
- **Joiner flow (`src/retail/rpo_live.cpp` + `src/retail/rpo_carrier.cpp`):**
  1. When `BeginJoin(sid)` is called (via room browser, or after Friend preflight):
     - If a fresh preflight result for `sid` is already stashed (from `FriendsBeginJoin`), submit `ROOM_JOIN_PING` directly.
     - Else if cached `max_ping_ms == 0` in `LastRoomList` / `LastRoomLookup`: send normal `ROOM_JOIN` immediately (**0 ms overhead**).
     - Else (cached `max_ping_ms > 0`, or if plain `ROOM_JOIN` ever returns `StatusProbeRequired (12)` due to a stale list): send `ROOM_PROBE_REQ{sid}`.
  2. On `ROOM_PROBE_GRANT`:
     - If `status != 0`: complete join as refused with that status.
     - If `max_ping_ms == 0`: send normal `ROOM_JOIN{sid}`.
     - If `max_ping_ms > 0`: call `Carrier::BeginPreJoinProbe(host_number, host_ep, probe_token)` (non-blocking, runs on Carrier's 5 ms I/O tick).
       - Sends up to **5 probes** spaced **120 ms** apart (`t = 0, 120, 240, 360, 480 ms`) simultaneously via **relay** (to server, triggering the creator's NAT hole punch on probe 0) and **direct** (to `host_ep` if `EndpointUsable`).
       - Finishes early as soon as **3 direct replies** arrive (~300–450 ms typical), OR once **3 relay replies arrive AND 360 ms have elapsed** (giving the hole-punched direct path a fair window), OR at a hard timeout of **1000 ms**.
       - Picks the best path's median RTT:
         - Direct median if `>= 2` direct replies (`path = 2`),
         - Else relay median if `>= 2` relay replies (`path = 1`),
         - Else `measured_rtt_ms = 0xFFFF, path = 0` (probe failed).
       - Extend `held_until_ms` if needed while probing so `rpo_live`'s async hold never times out prematurely during a 1 s probe.
  3. Joiner sends `ROOM_JOIN_PING{sid, probe_token, measured_rtt_ms, path}`:
     - Server validates and consumes `probe_token` (`!Used`, unexpired, matches `(sid, joiner, current host)`).
     - Admission decision:
       - If `room.maxPingMs == 0`, `room.hostAbsent`, or `room.hasValidInvite(joiner, now)`: admit.
       - If `path == 0` or `measured_rtt_ms == 0xFFFF`: reject with `StatusPingTooHigh (11)`.
       - If `path == 1` (relay): use server-observed relay median if `>= 2` server-observed samples exist (anti-spoof), else `measured_rtt_ms`; reject with `StatusPingTooHigh (11)` if `rtt > room.maxPingMs`.
       - If `path == 2` (direct): accept valid permit without requiring a slow relay reply; reject with `StatusPingTooHigh (11)` if `measured_rtt_ms == 0 || measured_rtt_ms > room.maxPingMs`.
       - If admitted: run `rooms.Join` and reply `ROOM_JOINED (status = 0)` + `MEMBERS`.
  4. **Rejection message on `StatusPingTooHigh (11)`:**
     - `FinishJoin` latches a one-shot ping refusal (`measured_rtt_ms`, `max_ping_ms`) and returns `kRefusedResult` (`0x80004005`) to DOA4 so DOA4's join-failure state machine cleans up cleanly.
     - A targeted hook on `sub_823B2578` (following `src/retail/rp_board_ui_hooks.cpp` and `src/retail/rpo_promo_hooks.cpp`), armed only when a ping refusal was just latched, replaces DOA4's generic join-error text with the native UTF-16BE dialog message:
       > `"Your connection speed doesn't meet the lobby criteria set by the host."`
       *(Plus measured vs. limit detail when available, e.g. `"\n(Your ping: 184 ms / Max: 150 ms)"`.)*

---

### 5.4 Feature 4: Remap Spectator HUD Camera Icon Toggle

- In `src/doa4_app_hooks.cpp` (`REX_HOOK_RAW(sub_823BB470)`, lines 137–165):
  - Replace `kPadBackBit = 0x200u` with `kPadBBit = 0x20u` (Xbox **B** / default Kick button), still requiring `(held & kPadStartBit) == 0`.
  - Also guard against toggling while the online chat input box is open/focused so typing or cancelling chat never flips the camera icon.
  - Leave Back (`0x200u`) strictly for opening/closing the chat overlay.

---

## 6. Calls Made by Agent (Check While Reading)

1. **Worktree:** Created `C:\Users\fsop1\doa4\wt-online-lobby-ux` on branch `feat/online-lobby-ux` off `0.4.44` (`de65ac6e`).
2. **Feature 1 spectators & tag:** Sync connection type via `d4ro-server` (`TypeConnTypeSet = 94` + `Member.Flags` bits 1..2) so spectators and 2v2 Tag partners see all active fighters' Wired/Wi-Fi icons too; `Unknown` draws no icon.
3. **Feature 2 Battle Type & placement:** Show **Game Type** (Mode + Single/Tag), **Health**, **Timer**, and **Rounds** (using DOA4's native sprites/pips and localized text) on both initial lobby ready-up and post-match ready-up screens before character select, placed cleanly away from nameplates and the bottom ready-up bar.
4. **Feature 3 persistence:** `Max Ping` defaults to `Off` (`0`) and remembers the host's last choice in `doa4.toml` (`online_create_max_ping`).
5. **Feature 3 two-way NAT hole punching & direct admission:** Server stamps the joiner's live UDP `ip:port` onto relayed `KindPreProbe` packets so the creator punches a direct NAT pinhole back on probe 0; `path == 2` (direct) is accepted on a valid permit without waiting on a slower relay reply.
6. **Feature 3 server-restart re-join (`TypeRoomRejoin = 99`):** `rpo_live.cpp` OnFrame Step 6 authenticates with the room's existing 128-bit `token` so existing members are never locked out by a transient ping spike after a server restart or expiry.
7. **Feature 3 host-absent migration window:** If the room creator just left and nobody has claimed host yet (`hostAbsent == true`), do not block joins during that brief migration gap.
8. **Feature 3 rejection detail:** Append measured vs. limit ping (`"(Your ping: X ms / Max: Y ms)"`) beneath `"Your connection speed doesn't meet the lobby criteria set by the host."` when a ping was measured.

## 7. Left to the Builder

- Exact pixel geometry for the Wired and Wi-Fi vector icons in `doa4_net_overlay.cpp` and exact virtual X/Y offset beside the P1/P2/Tag gamertags (verified visually on 16:9, 4:3, and ultrawide).
- Exact virtual X/Y coordinates and scale of the compact native ready-up rules panel (verified visually in Single, Tag, Team, Survival, and Tournament lobbies).
- Exact guest hook addresses for `UiRoomSettingsPage` (`0x82E6FDE4`) row insertion/navigation/draw and `ui_StepFightHudSidePanels` (`0x823CCD48`) gamertag anchor capture (verified against `generated/default/` before coding).
- Unit/host/Go test suites:
  - `tests/host/rpo_conn_type_host_test.cpp` (Windows/Linux classifier edge cases)
  - `tests/host/rpo_max_ping_host_test.cpp` (allowed values, probe path selection, median/timeout, refusal text)
  - `tests/host/rpo_wire_host_test.cpp` + `server/testdata/wire_vectors.json` (new TCP types 94, 96–99, UDP kinds 9–10, `Member.Flags` bits)
  - `server/internal/rooms/rooms_test.go`, `udpside/udpside_test.go`, `reqside/serve_test.go`, `server/e2e_test.go` (creator vs crown, host migration cap inheritance, Friend Invite bypass, `ROOM_REJOIN` token bypass, pre-join probe allow/reject/timeout/hole-punch/stale-list fallback).
