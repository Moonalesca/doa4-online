# DOA2U Stages Online, Two-Row Stage Select, & Create Lobby Grid — Design Spec

**Date:** 2026-12-29
**Target Branch / Worktree:** `feat/0.4.49-doa2u-stages` (`C:\Users\fsop1\doa4\wt-stages`, based on `bb4b1719`)
**Status:** Approved

---

## 1. Intent and Why

Players on `feat/0.4.49-doa2u-stages` can import DOA2U stages (currently **Frozen Peaks**, **New Zack Island**, and **The Aquarium**, with more planned later) and play them offline, but three things are missing before shipping them for DOA ONLINE:

1. **Online play with automatic room compatibility:** Players want to play imported DOA2U stages in DOA ONLINE rooms—with **full rollback netcode** and **unranked-with-Zack-Cash** settlement (0 GP, no leaderboard stats, streak preserved, full Zack Cash)—whenever **everyone currently in the room** (fighters and spectators) has matching DOA2U stage files imported, while staying invisible (retail-only) whenever anyone in the room is missing them.
2. **Optional "DOA2U Stages: Required" lobby setting + seamless Create Lobby navigation:** Hosts who specifically want a DOA2U-stages lobby need a Create Lobby toggle that blocks non-importers from joining (so a random joiner can't hide DOA2U stages for the room). At the same time, Create Lobby's bottom custom options (`Max Ping`, `Alpha-152`, and the new `DOA2U Stages`) need DOA4's real 2-column directional navigation fixed—previously, Left/Right didn't move across the bottom rows and only Down reached the bottom options like `Alpha-152`.
3. **Clean two-row Stage Select (offline & DOA ONLINE):** Appending DOA2U stages onto the end of DOA4's 17-entry retail carousel clutters the retail list and doesn't scale as more DOA2U stages arrive. Moving DOA2U stages to their own row—entered by pressing Up/Down on DOA4's **Random** slot, with its own **DOA2U Random** slot plus the available DOA2U stages—keeps DOA4's retail row and retail Random completely clean while scaling cleanly to future DOA2U stages.

---

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- **Automatic room-wide DOA2U stage detection (Approach A):**
  - At sign-in, each client sends its imported DOA2U stages (`name`, `stages_version`, 32-byte SHA-256 `fingerprint` of `stage_dat.bin + motion.bin`—excluding textures so original and upscaled texture users match) to `d4ro` via a new additive `kProto = 3` TCP message (`STAGES_SET`).
  - `d4ro` pushes `MEMBER_STAGES` over reliable FIFO TCP strictly ahead of `MEMBERS` (same ordering guarantee as `MEMBER_CATALOG`), keeping `CATALOG_SET` / `MEMBER_CATALOG` untouched and opaque.
  - Whenever Stage Select opens in a DOA ONLINE room, the client computes the intersection of matching `(name, fingerprint)` DOA2U stages across **every current member in the room** (host, fighters, and spectators). If non-empty (and no member lacks them), the DOA2U row unlocks for that intersection; otherwise Stage Select stays retail-only.
  - Even in a normal lobby where **DOA2U Stages: Required** is OFF, DOA2U stages still unlock automatically whenever everyone currently in the room has matching stages imported.
- **Create Lobby "DOA2U Stages" option (`Off` / `Required`) & authoritative join enforcement:**
  - Add row 18 (`DOA2U Stages`, `Off` / `Required`) beside row 17 (`Alpha-152`) on the bottom of Create Lobby (`UiRoomSettingsPage`, `0x82E6FDE4`), completing a symmetrical 2-column grid (`Flag | Max Ping`, `Alpha-152 | DOA2U Stages`).
  - Only hosts who have imported DOA2U stages locally can set it to `Required` (otherwise it displays `No stages` / `Off` and cannot be enabled, with clear help text).
  - When `Required` is enabled (`rpo_doa2u_stages="1"` in room record):
    - `d4ro` rejects `ROOM_CREATE` if the host has not uploaded valid DOA2U stages.
    - `d4ro` rejects `ROOM_LOOKUP` (Friends tab / Invite preflight, returning `RoomLookupStatusDoa2uStagesRequired = 5` so the player is not kicked from their current lobby and keeps the invite), `ROOM_JOIN`, `ROOM_PROBE_REQ`, `ROOM_JOIN_PING`, and `ROOM_REJOIN` (returning `StatusDoa2uStagesRequired = 13`) whenever the joiner does not have every stage `(name, fingerprint)` the host has—even for private slots / friend invites.
    - Client displays a clear refusal dialog via `MaybeSwapJoinRefusalDialog` (or Friends-overlay notice for `ROOM_LOOKUP` / probe refusal) — e.g., `"This lobby requires DOA2U stages. Import DOA2U stages in Extras to join."`.
    - `d4ro` annotates `ROOM_LIST` entries per viewer (`rpo_doa2u_compat="0"` when the viewer's uploaded stages fail exact `(name, fingerprint)` matching against a room's required or active-bout stages): Custom Match still lists those lobbies (so players discover them and see the import prompt if clicked), while Quick Match (`QuickMatchResults`) hard-skips them so players are never matched into an unjoinable room; `d4ro` Search also sorts normal open lobbies ahead of special-requirement lobbies.
    - Lobby ready-up rules card (`rpo_lobby_rules`) displays a compact indicator when `DOA2U Stages: Required` is active.
  - **Active-bout stage lock in Optional lobbies (`ROOM_START` → `ROOM_END`):** In an Optional lobby, anyone can join freely while the room is in the 3D lobby between bouts. When a bout starts (`ROOM_START`), if everyone currently in the room shares >= 1 matching DOA2U stage, `d4ro` snapshots that shared stage list (`r.activeSharedStages`) until `ROOM_END` (or room end) and refuses any joiner (`ROOM_LOOKUP` / `ROOM_JOIN` / `ROOM_PROBE_REQ` / `ROOM_JOIN_PING` / `ROOM_REJOIN`) who does not match every stage in `r.activeSharedStages`. This closes both the Shared Select lockstep race and the confirm→load→`MATCH_START_EX` window, and ensures a partial or non-importer spectator can never load into a DOA2U stage they lack.
- **Seamless Create Lobby 2-column navigation:**
  - Fix `rpo_max_ping` / `rpo_max_ping_hooks` so `Max Ping` (16), `Alpha-152` (17), and `DOA2U Stages` (18) follow DOA4's exact native browse-vs-edit flow (`UiRoomSettingsPage`):
    - While browsing (`inputEnabled == 1`): Left/Right moves across columns (`Flag (15) ↔ Max Ping (16)`, `Alpha-152 (17) ↔ DOA2U Stages (18)`); Up/Down moves cleanly within each column (`Grade (13) ↔ Flag (15) ↔ Alpha-152 (17) ↔ Create (0)` and `Language (14) ↔ Max Ping (16) ↔ DOA2U Stages (18) ↔ Create (0)`).
    - Pressing **A** on a custom option enters edit mode (side arrows blink, Left/Right cycles values, A confirms / B reverts back to browsing), matching rows 1–15. **X** still creates the lobby from any browsing row.
- **Dedicated Two-Row Stage Select (Offline & DOA ONLINE):**
  - DOA4's retail row stays clean (no DOA2U stages appended to the retail carousel, retail Random `0xFF` unchanged).
  - When DOA2U stages are available (offline whenever imported; online whenever all current room members share >= 1 matching stage), highlighting **Random** (`0xFF`) on the DOA4 row shows Up/Down arrows and a native tier-style pill (`UP/DOWN: DOA2U STAGES`).
  - Pressing Up/Down on DOA4 Random switches the carousel to the **DOA2U row**: `[ DOA2U RANDOM ]`, followed by the available DOA2U stages (`Frozen Peaks`, `New Zack Island`, `The Aquarium`, extensible to future stages), cursor landing on `DOA2U RANDOM`.
  - Pressing Up/Down on `DOA2U RANDOM` switches back to the DOA4 retail row on `RANDOM` (`0xFF`).
  - Pressing Up/Down on `Frozen Peaks` continues cycling its 3 modes (`UPPER` Blizzard ↔ `UPPER (CLEAR)` ↔ `LOWER` Blue Cave) without conflicting with row switching.
  - Works identically in Offline (Versus Single/Tag, Sparring, Watch), DOA ONLINE Mode 3 (Single/Survival/Team/Tournament), DOA ONLINE Shared Select (Tag, Winner Stays lockstep), Spectators watching Stage Select, and Fight Again.
- **Full Rollback Netcode & Online Determinism on DOA2U Stages:**
  - Full DOA ONLINE rollback (`rpo_rollback_runtime` + `HostSnap` in `rb_host_ring`) works cleanly on all DOA2U stages (including Frozen Peaks GL1→GL2 cliff transitions, breakable snowman & 5 ice crystals, wall edits, New Zack Island, and The Aquarium).
  - `SnowmanDice` becomes deterministic in online rooms (seeded from match/round state or DOA4's synced RNG instead of `system_clock::now()`).
  - Every guest-memory write in `doa4_doa2u_stages.cpp` and `doa4_doa2u_stage_restore.h` calls `DOA4_RB_ANNOUNCE` (and passes `announce_sites.txt` hygiene checks).
- **Unranked-with-Zack-Cash Settlement on DOA2U Stages:**
  - Any online match played on a DOA2U stage settles as **unranked with Zack Cash** (0 GP delta, no leaderboard/grade stats write, streak preserved, normal Zack Cash earned—exact same settlement path as Alpha-152), using a new `MATCH_START_EX` flag bit (`kMatchStartFlagUnrankedStage = 1u << 1`) validated by `d4ro` against the room's actual DOA2U stage eligibility (sticky-OR anti-spoof).
  - Show a one-time notice modal (matching Alpha-152's first-time notice pattern) when a host enables `DOA2U Stages: Required` for the first time, explaining that matches on DOA2U stages are unranked but still earn Zack Cash.

### Non-Goals
- Changing legacy lobby-code direct netplay (`doa4::np::Online()`): DOA2U stages remain gated off in legacy `np_session` processes.
- Streaming stage `.tp`/`.dat`/`motion.bin` files over the network: players import DOA2U stages locally via Extras; only lightweight metadata + fingerprints travel over the wire.
- Backwards compatibility between `0.4.49` rooms and older `0.4.48` clients: `d4ro` already isolates rooms by `build_id` (`0.4.49` / `m1-dev6`), while `kProto` stays `3` (additive messages, matching `ConnTypeSet` / `MatchStartEx`).
- Replays on DOA2U stages: "Save Replay" stays suppressed on DOA2U stages (both offline and online) just as today, since DOA4 replay files do not store custom stage metadata safely for retail playback.
- Adding new DOA2U stages beyond the current 3 (`frozen_peaks`, `new_zack_island`, `aquarium`) in this change—though the wire format, virtual stage ID space (`0x40..0x7E`), and UI must scale seamlessly as more stages are added later.

### Anti-Goals (Failure Conditions)
- A player without DOA2U stages ever loading into a DOA2U stage (causing Tatami/DOA2U mismatch desync or crash), including via friend invite, mid-match spectator join, or host migration.
- Retail DOA4 Random (`0xFF`) ever rolling a DOA2U stage, or `DOA2U RANDOM` ever rolling a retail DOA4 stage.
- Any desync (`rp_fight_hash.txt` or `0xFFB4` digest mismatch) during rollback or lockstep matches on Frozen Peaks (including snowman spawns, snowman shatter, GL1→GL2 cliff slope throws, GL2 crystal shatters), New Zack Island, or The Aquarium—including when one peer uses upscaled textures and the other uses original textures.
- Left/Right/Up/Down navigation in Create Lobby getting stuck, skipping rows, or changing custom option values when the user meant to move focus across columns.
- Allowing a client to spoof `kMatchStartFlagUnrankedStage` to dodge GP loss in a room where DOA2U stages are not available.
- Leaving Tatami (`0x17`) corrupted after leaving a DOA2U stage, leaving an online room, or backing out of Stage Select.

---

## 3. Constraints

1. **Stage Select & Room Stage Sync Byte (`0x833FC06E` / `0x833FDB32`):**
   - DOA4 stores the match stage byte as `(hazards_off << 7) | (stage_id & 0x7F)` (`0x00..0x7F`, `0xFF` = unset/Random).
   - Retail stages occupy `0x00..0x29`; Story variants occupy `0x2A..0x2C`; DOA4's `g_stage_LinkedStageIds` (`0x82C59D9C`) only has `0x33` entries (`0x00..0x32`), leaving only 6 slots below `0x33`—not enough for future DOA2U stages.
   - Therefore DOA2U virtual stage IDs use a dedicated range **`0x40..0x7E`** (63 IDs, high bit 0 so bit 7 stays free; `0x7E` = `DOA2U RANDOM` on Stage Select only, never sent as a match stage), and hooks around `sub_823E8AF8`, `sub_82401268`, `sub_8252C2A8`, `sub_823E45F8`, `sub_823EF9C0`, and `sub_825382A8` resolve `0x40..0x7E` cleanly to Tatami (`0x17`) + the right DOA2U stage/tier before any retail `< 0x33` table lookup (`0x82C59D9C`, `0x82C5D8F0`, `0x82C5D6A8`).
2. **Startup-Only `stg.afs` Overlay:**
   - `doa2u_stages::Install` mounts imported DOA2U stages into unused `stg.afs` placeholder slots once at startup before guest code runs. In DOA ONLINE, the stages are already mounted in `stg.afs` for players who imported them; online gating controls only whether they are exposed in Stage Select / allowed to load in a room.
   - Note: `custom_stages/slots/` dev-folder stages have `stages_version == 0` and an empty `fingerprint` today (`doa4_doa2u_stage_library.h:37-38`). In `Install`, compute the exact same SHA-256 of `stage_dat.bin + motion.bin` (or exclude `custom_stages/slots` without valid fingerprints—see Call #4 below).
3. **`d4ro` Wire Compatibility (`kProto = 3` Additive):**
   - `kMaxFrameBody = 65514` bytes. `d4ro` isolates rooms by `build_id` (`kBuildId` in `src/retail/rpo_config.h`: bump dev build ID from `"m1-dev5"` to `"m1-dev6"`, and release uses `"0.4.49"`).
   - `CATALOG_SET` (21) / `MEMBER_CATALOG` (53) remains strictly opaque to `d4ro`.
4. **Rollback Savestate Architecture:**
   - `rb_driver_glue.cpp` snapshots guest memory via `rex::savestate` (image ranges in `rb_data_owners.inc` + watched virtual/physical allocations including `sub_823FC310` file blocks) and host state via `HostSnap` (`rb_host_ring.h`).
   - Guest image `.data` tables (`kStageEnvTable = 0x82C44660`, `kStageWorldEnvTable = 0x82C47498`, `kStageFogTable = 0x82C43E68`, `kStageObjTableAddr = 0x82C2A6F8`) are not guaranteed to be in `rb_data_owners.inc`, so restoring a rollback cut on a DOA2U stage must explicitly re-sync vtable, env/fog tables, and wall/tier state from `HostSnap` whenever needed.
   - All guest-RAM writes executed on the game thread during fights must call `DOA4_RB_ANNOUNCE` (and pass `src/rollback/announce_sites.txt` verification).
5. **Repository Hygiene:**
   - Zero game bytes or copyright assets copied into the repository. All pure logic lives in SDK-free standard-library C++ modules covered by Windows + POSIX host tests (`tests/host/posix_manifest.txt`), and server logic is covered by Go unit + e2e tests (`server/`).

---

## 4. Approaches Considered

### Approach A *(Selected)*: Dedicated `STAGES_SET` / `MEMBER_STAGES` TCP Messages + Authoritative `d4ro` Gate
- Clients send `STAGES_SET` (type `101`) once after `WELCOME` with their imported DOA2U stages (`name`, `stages_version`, 32-byte SHA-256 `fingerprint`).
- `d4ro` caches each player's stage list in memory (same lifetime as cached catalogs) and pushes `MEMBER_STAGES` (type `102`) strictly ahead of `MEMBERS` on the reliable FIFO TCP stream.
- `d4ro` authoritatively validates `rpo_doa2u_stages="1"` on create/join/probe/rejoin/claim (`StatusDoa2uStagesRequired = 13`), blocks mid-match non-importer joins during active DOA2U matches in Optional rooms, and validates `kMatchStartFlagUnrankedStage` (`1u << 1`) only when every current room member shares a matching DOA2U stage.
- **Why chosen:** Instant, race-free consensus before Stage Select opens; real server-enforced join blocking (including friend invites and host migration); anti-spoof unranked validation; keeps `CATALOG_SET` 100% untouched and opaque.

### Approach B *(Not Chosen)*: Piggyback Stages Inside `CATALOG_SET` / `MEMBER_CATALOG` (v3)
- Bump `rpo_catalog` binary format `v2 → v3` to append stage fingerprints to the costume catalog and parse the stage section in Go.
- **Why rejected:** Breaks `d4ro`'s clean opaque-catalog architectural boundary by coupling Go server code to DOA4's binary costume catalog format and churning existing `rpo_catalog` tests for minimal savings (two message IDs).

### Approach C *(Not Chosen)*: Pure P2P `0xFFB5` over `rpo_carrier` UDP + Minimal `d4ro` Update
- Broadcast stage fingerprints periodically over UDP chan 0 (like `0xFFB3` rollback capability), enforcing `rpo_doa2u_stages="1"` client-side in `BeginJoin`.
- **Why rejected:** UDP convergence delay / packet-loss window causes DOA2U stages to flicker or stay hidden when peers join; join blocking is client-side only; and `d4ro` cannot verify room DOA2U stage eligibility before allowing GP-free unranked settlement.

---

## 5. Detailed Design (Approach A)

### 5.1 Wire Protocol & `d4ro` Server Changes (`kProto = 3` Additive)

Keep `kProto = 3`. Bump dev `kBuildId` in `src/retail/rpo_config.h` from `"m1-dev5"` to `"m1-dev6"` (and update test pins).

#### New TCP Frame Types (`src/retail/rpo_wire.h/.cpp`, `server/internal/wire/tcp.go`, `server/testdata/wire_vectors.json`)

1. **`STAGES_SET` (type `101`, Client → Server):**
   - Body:
     ```
     u8   count                  (0..kMaxStages = 32)
     For each entry (strictly sorted by name ascending, unique names):
       str32  name               (1..32 ASCII [a-z0-9_], e.g. "frozen_peaks")
       u32    stages_version     (> 0)
       u8[32] fingerprint        (SHA-256 of stage_dat.bin + motion.bin)
     ```
   - Reply: `ACK` (`status 0` stored; `status 2` malformed/unsorted/duplicate/over bound; `status 7` rate limited).
   - Sent by `rpo::Client` immediately after `WELCOME` (alongside `CATALOG_SET`, on initial sign-in and every reconnect). Players with no DOA2U stages send `STAGES_SET{count = 0}` (or omit it—absent defaults to empty).
   - **Size:** ~40 bytes per stage; 3 stages = ~125 bytes, 32 stages = ~1.3 KB (tiny vs `kMaxFrameBody = 65514`).

2. **`MEMBER_STAGES` (type `102`, Server → Client push):**
   - Body: `sid[8] | u32 number | u8 count | [StageEntry × count]` (exact same `StageEntry` encoding as `STAGES_SET`).
   - **Ordering guarantee (`server/internal/reqside/serve.go`):** Mirrors `MEMBER_CATALOG` identically:
     - Whenever a `MEMBERS` snapshot is queued for recipient `cur` on `(sid, token)`, before queuing `MEMBERS` on `cur`'s FIFO `out` channel, push `MEMBER_STAGES` for every other member in `MEMBERS` whose `stagesRev` has not yet been pushed to `cur` for `(sid, token)` (including empty `count = 0` when a member has no stages or updates to empty, so recipients never mistake "not yet sent" for "has stages").
     - Retain cached `stages` across brief TCP drops while the player remains in a room (`pruneStagesIfDisconnected`, mirroring `pruneCatalogIfDisconnected`).
     - Live `STAGES_SET` updates while in a room push `MEMBER_STAGES` to other current room members.
   - **Client receive (`rpo_client` / `rpo_live`):** `rpo::Client` queues `MEMBER_STAGES` alongside `MEMBER_CATALOG` and `MEMBERS`. `DrainPushesLocked` drains `MEMBER_STAGES` strictly before `MEMBERS`, storing `r.member_stages[number]` scoped to `r.sid` (cleared on `OnRoomLeft` / new `sid`, pruned when `MEMBERS` drops a member).

3. **Room Record Attribute, Join/Lookup Refusal Statuses & Active-Bout Lock:**
   - Record keys:
     - `rpo_doa2u_stages` (`"1"` when required, omitted or `"0"` when off; any other value rejected on `ROOM_CREATE` with `StatusRefused` / `CauseDoa2uStages`, matching `rpo_alpha152`).
     - `rpo_doa2u_compat` (server-synthesized per-viewer transient key in `ROOM_LIST` only; never accepted from client `ROOM_CREATE`/`ROOM_CLAIM`, stripped on ingest): set to `"0"` when the searching viewer fails `HasMatchingStages` against `r.requiredStages` (for a `Required` room) or `r.activeSharedStages` (for an Optional room mid-bout), omitted when compatible. Needs zero `RoomEntry` wire schema changes.
   - New wire statuses:
     - Join/probe reply status: `kStatusDoa2uStagesRequired = 13` (`wire.StatusDoa2uStagesRequired = 13`, `rooms.StatusDoa2uStagesRequired = 13`).
     - Friends/Invite lookup status: `kRoomLookupStatusDoa2uStagesRequired = 5` (`wire.RoomLookupStatusDoa2uStagesRequired = 5`), mapped in `mapRoomLookupStatus` and handled in `rpo_live.cpp` `PollFriends` (both `ROOM_LOOKUP_RESULT` and `ROOM_PROBE_GRANT`) so incompatible Friends joins/invites show `"This lobby requires DOA2U stages. Import DOA2U stages in Extras to join."` directly in the Friends overlay without closing the overlay, deleting the invite, or kicking the player out of their current lobby.
   - **Server room rules (`server/internal/rooms/rooms.go` & `server/internal/reqside/serve.go`):**
     - **`ROOM_CREATE`:** Parse `rpo_doa2u_stages`. If true, require host's uploaded `STAGES_SET` to be non-empty (else refuse with `StatusRefused` / `CauseDoa2uStages`). Store `r.doa2uStagesRequired = true` and snapshot `r.requiredStages = hostStages` (preserved across `ROOM_CLAIM` host migration alongside `r.maxPingMs` and `r.alpha152` in `withRoomAttrsRecord`).
     - **Matching rule (`HasMatchingStages(playerStages, requiredStages)`):** Player has every `(name, fingerprint)` entry in `requiredStages` (order-independent; a player having *extra* future stages beyond `requiredStages` still matches).
     - **`ROOM_START` / `ROOM_END` active-bout lock (Optional rooms):**
       - On `ROOM_START` (`serve.go:1494`), compute `shared = intersectStages(current room members' STAGES_SET)` and store `r.activeSharedStages = shared` on the room (for `Required` rooms, `r.requiredStages` already enforces compatibility at all times).
       - On `ROOM_END` (`serve.go:1513`), room deletion/expiry, or host-claim reset when no match is active, clear `r.activeSharedStages = nil`.
       - Helper `r.joinStageRequirements()`: returns `r.requiredStages` when `r.doa2uStagesRequired`, else `r.activeSharedStages` when `r.inMatch && len(r.activeSharedStages) > 0`, else `nil`.
     - **`ROOM_LOOKUP`, `ROOM_JOIN`, `ROOM_PROBE_REQ`, `ROOM_JOIN_PING`, `ROOM_REJOIN`:**
       - Check `req := r.joinStageRequirements()`. If `len(req) > 0` AND `!HasMatchingStages(joinerStages, req)`:
         - `ROOM_LOOKUP` returns `RoomLookupStatusDoa2uStagesRequired (5)` (checked before `FinishFriendsJoinSuccess` can ever fire).
         - `ROOM_JOIN`, `ROOM_PROBE_REQ`, `ROOM_JOIN_PING`, `ROOM_REJOIN` refuse immediately with `StatusDoa2uStagesRequired (13)` (applies to public slots, private slots, AND friend invites—an invite never bypasses missing stage files!).
     - **`Search` sorting & per-viewer annotation (`rooms.go`):** Keep normal rooms first, then special-rule rooms (`alpha152 || doa2uStagesRequired`), oldest first within each group; preserve `rpo_doa2u_stages="1"` in `ROOM_LIST` and `ROOM_LOOKUP`, and attach `rpo_doa2u_compat="0"` in `Search` whenever `len(req) > 0 && !HasMatchingStages(askerStages, req)`. On the client, `QuickMatchResults` hard-excludes any entry with `rpo_doa2u_compat == "0"` (even if no other rooms are open), while Custom Match still displays them so players can see them and read the refusal message if clicked.

4. **Unranked-with-Zack-Cash Settlement (`MATCH_START_EX`):**
   - `rpo_wire.h` & `server/internal/wire/tcp.go`:
     - `kMatchStartFlagUnrankedAlpha = 1u << 0`
     - `kMatchStartFlagUnrankedStage = 1u << 1`
     - `kMatchStartFlagsMask = 0x03u`
   - `serve.go` (`TypeMatchStartEx`):
     - `unrankedAlpha := (m.Flags & wire.MatchStartFlagUnrankedAlpha) != 0` → requires `s.rooms.IsAlpha152(m.Sid)` (unchanged).
     - `unrankedStage := (m.Flags & wire.MatchStartFlagUnrankedStage) != 0` → requires `s.roomEligibleForDoa2uStages(m.Sid)` (true iff `len(r.activeSharedStages) > 0` OR `r.doa2uStagesRequired` OR every current member of room `m.Sid` shares >= 1 matching `(name, fingerprint)` DOA2U stage). Using `r.activeSharedStages` (snapshotted at `ROOM_START` and guarded against incompatible joins until `ROOM_END`) guarantees `MATCH_START_EX` can never spuriously fail with `StatusInvalid` after stage loading! Otherwise refuse with `StatusInvalid`.
   - `matches.go`:
     - Track `unrankedStage bool` (sticky-OR across peer attestations, identical to `unrankedAlpha`), and treat `unranked := m.unrankedAlpha || m.unrankedStage` for all settlement rules: `GpDelta = 0`, `KeepStreak = true`, normal `CashBase` / Zack Cash payout, anti-farm limits intact, self-forfeit no-op without DC penalty.

---

### 5.2 Shared Stage Registry & Virtual Stage IDs (`src/doa4_doa2u_stage_ids.h/.cpp`, Pure C++)

Pure standard-library module (no `rex/` headers, host-tested) shared by Stage Select, DOA2U stage runtime, `rpo_live`, and `rpo_economy_hooks`:

1. **Canonical Stage Registry (Scalable for Future Stages):**
   - Dedicated virtual stage ID block **`0x40..0x7E`** (high bit 0 so `0x833FC06E` bit 7 hazard flag never collides):
     - **`0x7E`** = `kVirtualStageDoa2uRandom` (`DOA2U RANDOM` on Stage Select only; resolved by `sub_825382A8` before any match starts).
     - **`0x40..0x7D`** (62 slots) = concrete DOA2U stages and variants, assigned deterministically by canonical stage key:
       - `0x40`: `frozen_peaks` — Upper (Blizzard, default)
       - `0x41`: `frozen_peaks` — Upper (Clear Alpine)
       - `0x42`: `frozen_peaks` — Lower (Blue Cave)
       - `0x43`: `new_zack_island`
       - `0x44`: `aquarium`
       - `0x45..0x7D`: reserved for future DOA2U stages (adding a stage later is one table entry in `kDoa2uStageRegistry`, plus a fallback dynamic assignment offline for unknown `custom_stages/slots/` dev folders).
   - Helper functions (pure):
     - `bool IsDoa2uVirtualStageId(uint8_t id)` (`id >= 0x40 && id <= 0x7E`)
     - `bool IsDoa2uMatchStageId(uint8_t id)` (`id >= 0x40 && id < 0x7E`, concrete stage/variant)
     - `bool IsDoa2uRandomStageId(uint8_t id)` (`id == 0x7E`)
     - `std::optional<Doa2uStageSpec> LookupVirtualStage(uint8_t id)` → `{canonical_name, display_label, spectator_label, base_id, variant_index (0/1/2 for Frozen Peaks), has_variants}`
     - `std::optional<uint8_t> CycleDoa2uStageVariant(uint8_t id, int dir)` → cycles `0x40 ↔ 0x41 ↔ 0x42` for Frozen Peaks; `nullopt` for single-variant stages.
     - `uint8_t BaseDoa2uStageId(uint8_t id)` → maps `0x41`/`0x42` back to `0x40` for Stage Select cursor restore / card lookup.
     - `std::vector<std::string> ComputeRoomSharedStages(local_stages, room_members, member_stages_map)` → returns canonical stage names (in `kStageNames` order) whose `(name, fingerprint)` matches across **local + every other member in `room_members`**. Empty if any member is missing or has no matching stages.
     - **Determinism note for `DOA2U RANDOM` (`0x7E`):** When `sub_825382A8` resolves `0x7E`, it draws from DOA4's synced RNG (`sub_825211D0(0x82E76374)` — the exact same generator retail `0xFF` uses, so Shared Select lockstep peers roll the exact same stage!), picks uniformly among the available DOA2U base stages in the active DOA2U row, and if it lands on `frozen_peaks` draws once from `sub_824061A0` (matching retail Story variant random rolls in `doa4_stage_tiers_hooks.cpp:554-568`) to pick Blizzard (`0x40`) vs Clear (`0x41`) (50/50; Lower `0x42` stays manual Up/Down, matching retail lower-tier stages!).

2. **How Virtual Stage IDs Flow Through DOA4 (Offline, Mode 3, Shared Select, Spectators, Fight Again):**
   - `DAT_8310b710` (Stage Select), `sub_82538E88` → `sub_8243DAD0` → `DAT_830bd964` → `sub_825389F0` (live online preview sync), `DAT_833fdb32` / `DAT_833fc06e` (room match stage byte), `DAT_82fcc96e` (chosen match stage), and `DAT_830acfe7` (Fight Again) ALL store the exact virtual stage ID (`0x40..0x7D`, or `0x7E` during Stage Select only).
   - **Resolution hooks (translating `0x40..0x7D` → Tatami `0x17` + activating the exact stage/tier):**
     1. **`sub_8252C2A8` (Live 3D Stage Select preview):** If `ctx.r3` is in `0x40..0x7D`, verify stage is allowed & installed locally, call `ActivateVirtualStageFiles(base, virtual_id, /*for_preview=*/true)` (sets `kStageFilesTable[0x17]`, `g_fp_select_mode` / `g_selected_start_tier` / `g_gl1_clear_weather`, env lighting, and reloads stale Tatami slot if needed), and rewrite `ctx.r3 = 0x17`. If `ctx.r3 == 0x7E` (`DOA2U RANDOM`), clear preview cleanly just like `0xFF` (`DAT_83103679/7A/83033A84 = 0`).
     2. **`sub_823E8AF8` (`fight_ApplyRoomSelectionToSetup`, online match setup):** Read `raw_stage = base[0x833FC06E] & 0x7F`. If `IsDoa2uMatchStageId(raw_stage)`:
        - Temporarily substitute `0x17` in `0x833FC06E` around `__imp__sub_823E8AF8` so `g_stage_LinkedStageIds[0x17]` (`-1`) is read safely in-bounds (zero OOB read on `0x82C59D9C`!), then restore `0x833FC06E` to `raw_stage` (preserving bit 7), keep `0x82FCC96E = raw_stage`, and set `0x830AD0BD = raw_stage` (`0x830AD0BE = 0xFF`).
     3. **`sub_823E45F8` (Fight stage load — offline, Fight Again, online fighter & spectator):**
        - Check `req = base[0x830AD0BD]`. If `IsDoa2uMatchStageId(req)`: activate its files + start tier/weather into `0x17`, set `g_active_virtual_stage_id = req`, and rewrite `base[0x830AD0BD] = 0x17` before `__imp__sub_823E45F8`.
        - If `req == 0xFF` and online (`0x8310B784 != 0`, spectator mid-match join via `sub_823EF9C0`): read `room_stage = base[0x833FC06E] & 0x7F`; if `IsDoa2uMatchStageId(room_stage)`, activate its files + start tier/weather into `0x17` and set `g_active_virtual_stage_id = room_stage`!
        - If `req` is a retail stage (not `0xFF` and not DOA2U): call `RestoreTatami(base)` and clear `g_active_virtual_stage_id = 0`.
     4. **`sub_82401268` (`load_QueueKind3AssetIfAbsent`, stage audio bank lookup `0x82C5D8F0`):** If `ctx.r3` is `0x40..0x7D`, map to `0x17` before calling `__imp__sub_82401268` (safe guard in case any caller passes `0x82FCC96E` directly).
     5. **`sub_823EF9C0` (`fightmode_Replay_AfterSetup`, spectator mid-match join & replays):** Before loading slots, if `room_stage = base[0x833FC06E] & 0x7F` is a DOA2U stage (and allowed in this online room), ensure `g_stage_SlotStageIds[slot]` is `0x17` and files are applied; for offline saved replays (not in an online room), keep `RestoreTatami(base)` as today.
   - **Updating `doa4_doa2u_stage_gate.h`:**
     - Extend `StageGateInput` with `bool rpo_room_stages_ok = false;` (true iff inside a DOA ONLINE room and `rpo::live::RoomSharedDoa2uStages()` is non-empty).
     - `StagesAllowed(g)`:
       ```cpp
       g.lobby_process && !g.np_online && !g.vanilla &&
       ((!g.rpo_in_room && g.guest_online_word == 0u) || (g.rpo_in_room && g.rpo_room_stages_ok))
       ```
     - Also keep `RestoreTatami(base)` running immediately on `OnRoomLeft()` and whenever `rpo_room_stages_ok` drops from true to false (e.g., a non-importer joins an Optional room while on the lobby/select screen).

---

### 5.3 Dedicated Two-Row Stage Select UI (Offline & DOA ONLINE)

Replace the current "append DOA2U cards to the retail list" behavior in `ShowOurCards` (`doa4_doa2u_stages.cpp:6191`) with a **two-row carousel** backed by pure state logic (`doa4_doa2u_stage_select.h/.cpp`, host-tested):

1. **Row 0 — DOA4 Retail Row (Default):**
   - Uses DOA4's exact retail list (17 entries, unchanged; DOA2U cards are **never** appended here).
   - Retail `RANDOM` (`0xFF`) stays 100% untouched.
   - When DOA2U stages are available (`AvailableDoa2uStages(base)` non-empty):
     - Highlighting `RANDOM` (`0xFF`) on Row 0 displays:
       - Blinking Up/Down arrows above & below the highlighted `RANDOM` thumbnail (`ComputeThumbnailArrows`, reusing `doa4_stage_tiers`'s exact arrow renderer).
       - Compact native pill above the stage banner (`sub_82538438`): `DOA2U STAGES` (subtle hint style, picker only).
     - Pressing clean **Up** or **Down** on `RANDOM` (`0xFF`) in `sub_82538A88`:
       - Switches to **Row 1 (DOA2U Row)**, plays menu move SFX (`cue 9`), swaps `kStageListPtrAddr` (`0x8310B728`) to our allocated DOA2U-only list buffer (`[ 0x7E DOA2U RANDOM, 0x40 Frozen Peaks, 0x43 New Zack Island, 0x44 The Aquarium, ... ]`), updates `kStageListCntAddr`, `kStageListEntries`, `kCarouselVisibleCount` (`min(count, 5)`), resets carousel scroll (`sub_8252C8C0`) to index 0 (`0x7E`), sets `DAT_8310b710 = 0x7E`, and calls `sub_82538E88` (which clears the background preview and broadcasts `0x7E` to spectators/Mode-3 Hosts!).
2. **Row 1 — DOA2U Row:**
   - Entries:
     - Entry 0: `id = 0x7E` (`DOA2U RANDOM`, thumbnail copied from DOA4's `RANDOM` entry `0xFF`, `byte +1 = 1` so valid in Tag/Team, `status = 3`).
     - Entries `1..N`: Available DOA2U stages (offline: all locally loaded stages; online: the room's shared stage intersection `RoomSharedDoa2uStages()` in canonical order), each with its virtual base ID (`0x40`, `0x43`, `0x44`, ...), `byte +1 = 1`, distinct card thumbnail (same fallback thumbnails as today), `status = 3`.
   - Navigation on Row 1:
     - **Left / Right:** DOA4's native `sub_82538A88` scrolls smoothly through `[ DOA2U RANDOM, Frozen Peaks, New Zack Island, The Aquarium, ... ]`! Because each entry has its own unique virtual ID (`0x7E`, `0x40`, `0x43`, `0x44`), DOA4's native `sub_82538A88` writes that exact virtual ID into `DAT_8310b710` and calls `sub_82538E88` automatically—so **Shared Select lockstep** works out of the box on BOTH fighters!
     - **Up / Down on `DOA2U RANDOM` (`0x7E`):** Switches back to **Row 0 (DOA4 Retail Row)** with cursor placed on retail `RANDOM` (`0xFF`), plays SFX `cue 9`, restores DOA4's original list pointer/count/visible count, sets `DAT_8310b710 = 0xFF`, and calls `sub_82538E88`!
     - **Up / Down on `Frozen Peaks` (`0x40`/`0x41`/`0x42`):** Cycles `0x40` (Upper Blizzard) ↔ `0x41` (Upper Clear) ↔ `0x42` (Lower Blue Cave), writes the new virtual ID to `DAT_8310b710`, plays SFX `cue 9`, and calls `sub_82538E88` (which reloads the 3D preview and broadcasts the exact variant to opponents & spectators!).
     - **Confirm (A):**
       - On `0x7E` (`DOA2U RANDOM`): `sub_825382A8` rolls deterministically among the active DOA2U row's stages (`0x40`/`0x41`, `0x43`, `0x44`, ...).
       - On a concrete DOA2U stage (`0x40..0x7D`): `sub_825382A8` passes the virtual ID through directly (after verifying it is enabled in the room's allowed DOA2U set—preventing stale picks if a non-importer joined mid-select!).
   - **Banner, Pills, & Viewer Roles (`sub_82538438`):**
     - On `0x7E` (`DOA2U RANDOM`): Temporarily substitute `0xFF` around `__imp__sub_82538438` so DOA4 draws the native `RANDOM` banner & star graphic cleanly, then overlay a highlighted pill `DOA2U RANDOM` (plus blinking Up/Down arrows for `kPicker` showing you can press Up/Down to return to DOA4 stages).
     - On `0x40..0x7D`: Temporarily substitute `0x17` (or a clean banner) around `__imp__sub_82538438` and draw the highlighted stage pill (`FROZEN PEAKS - UPPER`, `FROZEN PEAKS - UPPER (CLEAR)`, `FROZEN PEAKS - LOWER`, `NEW ZACK ISLAND`, `THE AQUARIUM`, with spectator-friendly labels for `kSpectator`, and blinking Up/Down arrows on Frozen Peaks for `kPicker`).
   - **Deterministic Roster-Snapshotted Stage List & Re-entry (Zero Lockstep Desync):**
     - **Single snapshot at Stage Select init (`sub_82537458`):** In a DOA ONLINE room, `OnStageListInit` computes the allowed DOA2U stage list **once** from the **frozen guest room roster** (`0x833FBFA6[0..roster_count-1]`, which DOA4's host synchronized across every fighter before entering select) intersected with cached `MEMBER_STAGES` (which `d4ro` guaranteed arrived strictly before `MEMBERS`). Stage Select (`sub_82538A88`) uses that snapshotted list for the entire select screen and **never** dynamically mutates or falls back Row 1 mid-lockstep on asynchronous TCP `MEMBERS` updates—preventing any Shared Select lockstep divergence!
     - Because `d4ro`'s `ROOM_START` → `ROOM_END` lock refuses any joiner who lacks `r.activeSharedStages` for the duration of the bout (from select entry through stage load and match end), no incompatible player can enter while Row 1 is open or while a DOA2U stage is loading.
     - **Re-entering Stage Select (`sub_82537458` / `sub_825379D0`):** If `DAT_8310b710` holds a DOA2U virtual ID (`0x40..0x7E`) and the new bout's snapshotted DOA2U list still includes that base stage, open directly on Row 1 (normalizing `0x41`/`0x42` back to `0x40` Frozen Peaks Upper, matching retail lower-tier reset behavior!). If DOA2U stages are no longer available for the new bout (e.g., someone without DOA2U stages joined in the 3D lobby between bouts), normalize `DAT_8310b710` back to `0xFF` (or `0x14`) on Row 0 and call `RestoreTatami(base)`.

---

### 5.4 Create Lobby UI & Seamless 2-Column Navigation (`src/retail/rpo_max_ping.h/.cpp`, `rpo_max_ping_hooks.cpp`, `rpo_lobby_rules.h/.cpp`)

1. **Bottom 2-Column Grid Layout (`UiRoomSettingsPage`, `0x82E6FDE4`):**
   ```
   Row 0:                           [ Create ] (x=640)
   Rows 1..14 (native):    [ Left col (x=350) ]   [ Right col (x=930) ]
     ...
   Rows 13 & 14 (native):  [ Grade (13) ]         [ Language (14) ]
   Rows 15 & 16:           [ Flag (15, native) ]  [ Max Ping (16, custom) ]
   Rows 17 & 18:           [ Alpha-152 (17) ]     [ DOA2U Stages (18) ]
   ```
   - Both Row 17 (`Alpha-152`) and Row 18 (`DOA2U Stages`) share `y = row15_y + row_h` (`scroll_y = kPickerAlphaScrollY = -935`), placed cleanly at `kLeftColX = 350` and `kRightColX = 930`—matching every paired row above them.
   - `DOA2U Stages` values: `Off` (default, `false`) / `Required` (`true`). Resets to `Off` whenever Create Lobby opens (`Open()`, matching `Alpha-152`), or optionally disabled/dimmed at `Off` when the local player has no imported DOA2U stages (help bar: `"Import DOA2U stages in Extras to require them for this lobby."`).

2. **Native Browse-vs-Edit State Machine (Fixing All Directional Navigation):**
   - Replace `CreateLobbyMaxPingMenuState`'s ad-hoc `row_16_focused`/`row_17_focused` logic with a clean 2D focus + edit-mode state machine (`enum class CustomFocus { kNone, kMaxPing, kAlpha152, kDoa2uStages }` + `bool editing_ = false`):
   - **While Browsing (`editing_ == false`, native `inputEnabled == 1`):**
     - **From native rows near the boundary:**
       - `Create (0)` + **Up** → `Alpha-152 (17)` (left) — or remember last column if coming up from 17/18 (default `Alpha-152 (17)`).
       - `Language (14)` + **Down** → `Max Ping (16)` (stays in right column!).
       - `Flag (15)` + **Right** → `Max Ping (16)`; `Flag (15)` + **Down** → `Alpha-152 (17)` (stays in left column!). `Flag (15)` + **Up** / **Left** / **A** / **B** / **X** → native DOA4 handles it (`Up` → `Grade (13)`).
     - **From `Max Ping (16)` (Right col):**
       - **Left** → `Flag (15)` (native)
       - **Up** → `Language (14)` (native)
       - **Down** → `DOA2U Stages (18)` (stays in right column!)
       - **Right** → wrap/stay cleanly (proposal: wrap to `Flag (15)`, matching native 2-column horizontal navigation!)
       - **A** → enter edit mode (`editing_ = true`, SFX `0x3C`, side arrows blink!)
       - **X** → create lobby immediately (triggering first-time notice if needed, matching native rows!)
       - **B** → cancel Create Lobby page (native back)
     - **From `Alpha-152 (17)` (Left col):**
       - **Right** (or **Left** wrap) → `DOA2U Stages (18)`
       - **Up** → `Flag (15)` (native)
       - **Down** → `Create (0)` (native, wraps to top!)
       - **A** → enter edit mode (`editing_ = true`, SFX `0x3C`, side arrows blink!)
       - **X** → create lobby immediately
       - **B** → cancel Create Lobby page
     - **From `DOA2U Stages (18)` (Right col):**
       - **Left** (or **Right** wrap) → `Alpha-152 (17)`
       - **Up** → `Max Ping (16)`
       - **Down** → `Create (0)` (native, wraps to top!)
       - **A** → if host has DOA2U stages imported, enter edit mode (`editing_ = true`, SFX `0x3C`, side arrows blink!); if host lacks stages, play reject SFX / keep help bar visible.
       - **X** → create lobby immediately
       - **B** → cancel Create Lobby page
   - **While Editing a Custom Option (`editing_ == true`):**
     - Save pre-edit value on entry (`edit_saved_*`).
     - Side arrows blink on the focused custom widget (identical to native rows when `inputEnabled == 0`; side arrows are **hidden** while browsing!).
     - **Left / Right:** step the focused option's value (`Max Ping`: `Off ↔ 50 ms ↔ 100 ms ↔ 150 ms ↔ 200 ms`; `Alpha-152`: `No ↔ Yes`; `DOA2U Stages`: `Off ↔ Required`), SFX `9` (matching native `ui_RoomSettingsEditStep` cue 9!).
     - **A:** confirm edited value, `editing_ = false`, SFX `0x3C`, return to browsing on the same item.
     - **B:** revert to `edit_saved_*`, `editing_ = false`, SFX `5`, return to browsing on the same item.
     - **Up / Down:** ignored while editing (exact match to native DOA4 rows!).
   - **First-Time Unranked Notice Modal:**
     - Mirror `online_alpha152_notice_seen` with `online_doa2u_stages_notice_seen` (or share a clear notice when creating with `DOA2U Stages: Required` for the first time):
       `"Matches on DOA2U stages are unranked and will not count for grade points or leaderboard stats.\nYou will still earn Zack Cash as normal."`
   - **Lobby Rules Card (`rpo_lobby_rules.h/.cpp`, `rpo_lobby_rules_hooks.cpp`):**
     - Show `DOA2U Stages: Required` (or `Alpha-152 & DOA2U` if both are on, cleanly fitted within `kMaxBottomY = 590`) when inside a room with `rpo_doa2u_stages="1"`.

---

### 5.5 Full Rollback Netcode & Online Determinism on DOA2U Stages

1. **Deterministic Snowman RNG (`doa4_doa2u_stage_snowman.h`, `doa4_doa2u_stages.cpp`):**
   - Offline: keep existing `g_snowman_dice.NextRound(mode)` seeded at startup.
   - Online (`rpo::gate::InRoom()`): instead of `g_snowman_dice` (wall-clock seeded), roll the 1-in-16 snowman check deterministically from DOA4's synced fight RNG (`sub_824061A0` — or better, a pure hash of `netmatch.match_id` + `round_index` so we do **not** alter DOA4's `rng_FightGenrand` draw count at all!). Using a pure splitmix hash of `(match_id, round_counter)` guarantees 100% identical snowman presence on Host, Joiner, and Spectators with **zero** perturbation to DOA4's RNG stream!
2. **Rollback Host State Snapshot (`src/doa4_doa2u_stage_rollback.h`, `src/rollback/rb_host_ring.h`, `src/rollback/rb_driver_glue.cpp`):**
   - Define a compact, POD/trivially-copyable `doa4::doa2u_stages::RollbackSnap` (pure header, no SDK types) containing **all** gameplay-affecting host state from `doa4_doa2u_stages.cpp`:
     - `bool active` (true iff a DOA2U stage is loaded in the active fight)
     - `uint8_t active_virtual_stage_id`, `active_stage_kind`, `active_tier`, `selected_start_tier`
     - `bool gl1_clear_weather`, `gl1_snowman_present`, `gl1_snowman_broken`
     - `std::array<bool, 5> gl2_crystal_broken`
     - `uint32_t active_dat_ptr`, `round_active_frames`
     - Frozen Peaks cliff/slope transition state: `cliff_transition_in_progress`, `gl1_entering_slope_displacement`, `gl1_on_cliff_slope`, `gl1_pair_slope_throw`, `cliff_victim_side`, `gl1_cliff_tumble_frames`, `gl1_slope_frames`, `gl1_slope_prev_vy`, `gl1_slope_prev_edge_state`, `gl1_slope_win_edge_ang`, `gl2_landing_cam_frames`, `gl2_landing_burst_done`
     - `std::array<FighterTrackSnap, 2> fighter_track` (`valid`, `prev_x/y/z`, `prev_life`, `hit_grace_frames`)
     - `bool walls_snowman_off`, `std::array<bool, 5> walls_crystal_off`, `bool walls_rim_off`, `bool slope_held`, `uint8_t own_slope[2]`
     - `uint32_t gl_rng_state` (for deterministic debris/sparkle RNG if ever read in fight logic)
   - Wire into `HostSnap` (`rb_host_ring.h`), `CaptureHostSnap` (`rb_driver_glue.cpp:185`), and `LoadRpoCut` (`rb_driver_glue.cpp:754`) right alongside `alpha_trail` and `costume_moves::State`:
     - On **Capture**: `snap.doa2u_stage = doa4::doa2u_stages::SnapshotRollbackState();`
     - On **Restore** (immediately after `LoadCut` rewinds guest RAM): `doa4::doa2u_stages::RestoreRollbackState(ctx, base, snap.doa2u_stage);`
       - Restores all host globals from `snap.doa2u_stage`.
       - Synchronizes `g_walls` `.off` flags and re-applies `SetPropWallEnabled` / `SetGl1CliffRimWallsEnabled` if guest memory differs.
       - If `snap.doa2u_stage.active && prev_tier != snap.doa2u_stage.active_tier` (a rollback crossed the Frozen Peaks GL1 → GL2 cliff transition!): re-runs `InstallD2ucCollisionBlock` + `SetAquCliffVtable` + `UpdateAquEnvironment` for `snap.doa2u_stage.active_tier` so Floor, StageEdgeWorld, vtable, and lighting match the rewound tier byte-for-byte!
       - Re-syncs `SetAquCliffVtable` and `UpdateAquEnvironment` whenever `active_stage_kind == 1` (since `0x82C2A6F8` / `0x82C44660` / `0x82C47498` / `0x82C43E68` are image tables outside `rb_data_owners.inc`).
3. **`DOA4_RB_ANNOUNCE` & Re-Sim Hygiene (`doa4_doa2u_stages.cpp`, `doa4_doa2u_stage_restore.h`, `src/rollback/announce_sites.txt`):**
   - Route all guest-RAM writes in `doa4_doa2u_stages.cpp` and `doa4_doa2u_stage_restore.h` (including `StoreBe16`, `StoreBe32`, `StoreBeFloat`, `StageWalls::Set`, `StageWalls::SetRim`, `SlopeOn`/`SlopeOff`, `SetTable`, `std::memcpy` in `sub_825568A0`) through `DOA4_RB_ANNOUNCE(addr, size)`.
   - Update `src/rollback/announce_sites.txt` so the rollback write-audit check passes cleanly.
   - During `doa4::rpo::rollback::ResimActive()`:
     - Suppress one-shot `PlayCustomStageSfx` (preventing phantom audio bursts on re-sim ticks, matching `rb_sfx.h`) and skip purely visual dynamic VBUF vertex updates (`UpdateDynamicParticles`, `PublishDynamicVbuf`, `UpdateFadeOccluders`) while **keeping** all gameplay/physics/destructible/cliff-transition hooks running identically!
4. **Unranked-with-Zack-Cash Client Wiring (`src/retail/rpo_economy_hooks.cpp`):**
   - Alongside `unranked_alpha`, compute `const bool unranked_stage = doa4::doa2u_stages::IsDoa2uMatchStage(base);` (checks `base[kRoomMatchStageAddr] & 0x7F` or `IsCustomStageActive(base)`).
   - Set `unranked = unranked_alpha || unranked_stage` for local online stats snapshot/restore, `SetSuppressStatsWrite(true)`, post-match Zack Cash display (`CallPostMatchCashDisplay`), unchanged Grade/GP result display (`IsLastMatchUnrankedForCurrentRoom`), and room bonus claim handling.
   - On `MATCH_START_EX`, set `msg.flags = (unranked_alpha ? kMatchStartFlagUnrankedAlpha : 0) | (unranked_stage ? kMatchStartFlagUnrankedStage : 0)`.
5. **Custom Stage Sync Flag (`rpo_costume_gate.h` / `rpo_match_hooks.cpp`):**
   - Also keep Scene RNG resync (`MatchCustomSync` or stage check) clean if any DOA2U stage visual hook touches guest state—note: `doa4_doa2u_stages.cpp` does not call DOA4's `kSceneMt`, so we verify `rp_fight_hash.txt` stays byte-identical on every frame across both rollback and lockstep, including upscaled-vs-original texture pairs!

---

## 6. Explicit Calls Made Here (Check While Reading)

1. **Create Lobby edit model:** Moving `Max Ping`, `Alpha-152`, and `DOA2U Stages` to DOA4's native **press A to edit → Left/Right cycles → A confirms / B cancels** flow so Left/Right while browsing always moves cleanly across the 2 columns (instead of changing values on hover).
2. **`DOA2U RANDOM` Frozen Peaks weather:** Rolling `frozen_peaks` from `DOA2U RANDOM` picks 50/50 between `UPPER` (Blizzard) and `UPPER (CLEAR)`, while `LOWER` (Blue Cave) remains manual Up/Down—matching how retail Random handles Story variants vs lower-tier starts.
3. **Optional lobbies active-bout lock (`ROOM_START` → `ROOM_END`, requiring full `activeSharedStages`):** In Optional lobbies, anyone can join freely in the 3D lobby between matches. Once a bout starts (`ROOM_START`) with everyone in the room sharing DOA2U stages, `d4ro` snapshots that shared set (`r.activeSharedStages`) until `ROOM_END` and requires any mid-bout joiner to match all stages in `r.activeSharedStages` (preventing both Shared Select lockstep races, confirm→load→`MATCH_START_EX` races, and partial-importer spectators loading a stage they don't own, without adding stage fields to `MATCH_START_EX`).
4. **Early Friends / Invite preflight rejection (`ROOM_LOOKUP`):** Incompatible Friends-tab joins and invites are refused in `ROOM_LOOKUP` (`RoomLookupStatusDoa2uStagesRequired = 5`) before closing the Friends overlay, deleting the invite, or kicking the player from their current lobby.
5. **Custom Match visibility vs Quick Match exact skip (`rpo_doa2u_compat="0"`):** `d4ro` annotates `ROOM_LIST` records per viewer with `rpo_doa2u_compat="0"` on any `(name, fingerprint)` mismatch (zero `RoomEntry` wire change): Custom Match still shows those lobbies (with the helpful import refusal dialog if clicked), while Quick Match hard-skips them (even for partial or outdated stage sets). Special-rule lobbies (`Alpha-152` / `DOA2U Required`) also sort below normal open lobbies in Search.
6. **Dev `custom_stages/slots/` online behavior:** Folders in `custom_stages/slots/` (self-built dev override without `manifest.txt`) compute their SHA-256 of `stage_dat.bin + motion.bin` at `Install` time only for known canonical stage names (`kStageNames`), or stay offline-only if non-standard, so online matching always relies on verified content fingerprints.
7. **Online snowman determinism:** Online rooms determine the 1-in-16 Frozen Peaks snowman from a deterministic hash of `(match_id, round_index)` rather than `system_clock::now()` or DOA4's RNG, keeping both PCs (and spectators) 100% synced without perturbing DOA4's fight RNG.
8. **First-time unranked notice for `DOA2U Stages: Required`:** Show a one-time notice modal (persisted via `online_doa2u_stages_notice_seen`) mirroring Alpha-152's notice, and display a `DOA2U Stages: Required` line on the lobby rules card when enabled.

---

## 7. What's Left to the Builder

- Exact badge/pill wording, colors, and pixel alignment for the `DOA2U STAGES` / `DOA2U RANDOM` Stage Select pills and the lobby rules card's `DOA2U Stages` line (verified visually via screenshots).
- Exact `STAGES_SET` (101) / `MEMBER_STAGES` (102) wire vector entries in `server/testdata/wire_vectors.json` and regeneration of `tests/host/rpo_wire_vectors.inc`.
- Auditing every guest write inside `src/doa4_doa2u_stages.cpp` (especially dynamic VBUF writes vs gameplay writes) to ensure zero unannounced writes slip past `announce_sites.txt` and `rb_driver` rollback verification.
- Verifying whether `Floor` / `StageEdgeWorld` guest structs (modified by `InstallD2ucCollisionBlock`) live in `rb_data_owners.inc` watched ranges—and if any address is outside, either adding its range or re-running `InstallD2ucCollisionBlock` on tier-crossing rollback loads.
- Wiring new pure C++ modules (`doa4_doa2u_stage_ids.cpp`, `doa4_doa2u_stage_select.cpp`, etc.) into `CMakeLists.txt`, Windows `.bat` host test runners, and `tests/host/posix_manifest.txt`.
- Updating `docs/RELEASE_CHECKLIST.md` / `WIRE.md` and bumping dev `kBuildId` `"m1-dev5"` → `"m1-dev6"` (plus test pins).

---

## 8. Verification Plan (High-Level)

1. **Pure Host Unit Tests (Windows + POSIX):**
   - `rpo_wire_host_test`: round-trip + malformed/unsorted/over-bound rejection for `STAGES_SET` (101), `MEMBER_STAGES` (102), `kMatchStartFlagUnrankedStage`, `StatusDoa2uStagesRequired` (13), and `kRoomLookupStatusDoa2uStagesRequired` (5), matching `wire_vectors.json`.
   - `doa2u_stage_ids_host_test` & `doa2u_stage_select_host_test`: virtual ID mapping (`0x40..0x7E`), room intersection matching (including extra future stages & mismatched fingerprints), two-row switching (`0xFF ↔ 0x7E`), Frozen Peaks variant cycling (`0x40 ↔ 0x41 ↔ 0x42`), `DOA2U RANDOM` exclusion of retail stages, and roster-snapshotted Stage Select stability.
   - `rpo_max_ping_host_test`: exhaustive 2D Create Lobby navigation tests across rows `0, 13, 14, 15 (Flag), 16 (Max Ping), 17 (Alpha-152), 18 (DOA2U Stages)` in both browse and edit modes, disabled-when-unimported guard, `QuickMatchResults` hard-exclusion on `rpo_doa2u_compat="0"`, and `FormatJoinRefusalUtf16Be` for `StatusDoa2uStagesRequired`.
   - `rb_host_ring_host_test` & `doa2u_stage_gate_host_test`: `HostSnap` with `doa2u_stages::RollbackSnap`, updated `StagesAllowed` online truth table, deterministic online snowman hash.
2. **Go `d4ro` Server Tests (`go test ./...`):**
   - `STAGES_SET` validation, `MEMBER_STAGES` strictly preceding `MEMBERS` on join/create/live-update, disconnect pruning.
   - `rpo_doa2u_stages="1"` create refusal without stages, `ROOM_LOOKUP` (`RoomLookupStatusDoa2uStagesRequired = 5`) and `ROOM_JOIN`/`ROOM_PROBE_REQ`/`ROOM_JOIN_PING`/`ROOM_REJOIN` (`StatusDoa2uStagesRequired = 13`) refusal for missing/mismatched fingerprints (including friend invites), host migration (`ROOM_CLAIM`) preservation, and per-viewer `rpo_doa2u_compat="0"` annotation in `Search`.
   - Optional-room `ROOM_START` → `ROOM_END` active-bout lock: refuses non-matching or partial-stage joiners during select/load/fight (preserving `MATCH_START_EX` eligibility), lifts cleanly on `ROOM_END`.
   - `MATCH_START_EX` with `kMatchStartFlagUnrankedStage`: accepted when room has shared DOA2U stages (settling `GpDelta = 0`, `KeepStreak = true`, normal `CashDelta`, sticky-OR anti-spoof), refused (`StatusInvalid`) when room lacks shared DOA2U stages.
3. **In-Game Offline & Two-Copy/Three-Copy DOA ONLINE Verification:**
   - **Offline Stage Select:** Up/Down on `RANDOM` switches to DOA2U row (`DOA2U RANDOM`, `Frozen Peaks`, `New Zack Island`, `The Aquarium`); Up/Down on `DOA2U RANDOM` returns to DOA4 row; Up/Down on `Frozen Peaks` cycles all 3 modes; retail `RANDOM` never rolls DOA2U stages; `DOA2U RANDOM` rolls only DOA2U stages; Sparring Reset & Fight Again work cleanly.
   - **Create Lobby UI:** Verify smooth 4-way navigation across `Grade/Language`, `Flag/Max Ping`, `Alpha-152/DOA2U Stages`, and `Create`, plus A-to-edit / Left-Right / A-confirm / B-cancel and the first-time notice modal.
   - **DOA ONLINE Pair & 3-Copy Tests (`rp_fight_hash.txt` + rollback active):**
     - **Optional room (2 DOA2U importers, 1 upscaled + 1 original):** DOA2U row appears automatically; play Frozen Peaks (triggering snowman + GL1→GL2 cliff slope drop + GL2 crystal shatter under forced rollback / simulated jitter), New Zack Island, and The Aquarium; verify 0 desyncs (`rp_fight_hash.txt` equal on all ticks), `GpDelta = 0`, and positive `CashDelta`.
     - **Optional room + non-importer joins:** DOA2U row disappears cleanly on Stage Select (and non-importer blocked if joining mid-DOA2U-match).
     - **Required room:** Non-importer blocked with clear refusal dialog (public join AND friend invite); importer joins and plays with spectator watching live 3D DOA2U Stage Select preview and active match cleanly.
