# DOA ONLINE Custom Costumes Design

**Date:** 2026-12-04  
**Target codebase:** `0.3.10` (`0.3.9-release-perf`, `wt-i22`) -> next coordinated online release (`kProto = 2`)  
**Scope:** Project 1 of 2 — Custom costumes (colour costumes, DOAX2 swimsuits, DOA2U imports, and other costume-library packs) in DOA ONLINE retail mode. *(Project 2 — the per-character Random Costume slot with Fight Again rematch re-roll — will be designed separately once this design is settled.)*

---

## 1. Intent and Why

Players in DOA4 Online already have colour costumes, DOAX2 swimsuits, and DOA2U outfits (with hairstyles, underwear variants, and knock-off accessories) working offline in the lobby process. In `0.3.10`, DOA ONLINE rooms deliberately block all of them through `rpo_costume_gate` (`RetailOnly()`), limiting online rooms to retail costumes only.

The goal is to let every player use all of their installed custom costumes online in DOA ONLINE rooms — whether or not their opponents or spectators have the same imports installed — without forcing everyone to install the same packs, without showing empty/dummy COS 1 rows to players who have no imports, and without breaking match determinism.

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- **All custom costume types usable in DOA ONLINE:** colour branch costumes, DOAX2 swimsuits (`doax2_suits`), DOA2U format-2 outfits (`costumes/doa2u`), and any other format-1/format-2 packs in `costumes/`.
- **Asymmetric imports work seamlessly:**
  - If two players both have the same costume installed (even in different local slot/model orders because of different other packs), both see that exact costume (including DOA2U hairstyle and underwear variant).
  - If an opponent or spectator does not have that costume installed, they see a clean retail fill-in (default call: **COS 1**) while the owner still sees the custom costume.
- **Clean costume lists & RANDOM select:**
  - Every player's own costume list shows only retail + their own installed custom costumes (never dummy fill-in rows for costumes they don't own).
  - RANDOM select includes a player's installed custom costumes on their own picks.
- **DOA2U outfit features online:**
  - Hairstyles / second-list options (e.g., Kasumi/Leifang hair, Leon's glasses) and A/X/Y/Start underwear confirm buttons work online just like offline.
  - Knock-off accessories (Leon's glasses, Gen Fu's hat, Jann Lee's glasses, etc.) stay enabled online unless mixed-match verification proves they cause fight desyncs, in which case knock-off detachment is disabled in mixed online matches (keeping the accessory worn).
- **All DOA ONLINE room modes & pickers supported:** Single Match, Survival, Team Battle, Tournament, Tag Battle, Spectators — covering **both** the main character select screen (`sub_82521478` / `sub_82525200` / `sub_82528190`) **and** the in-room lobby quick "Change Character" picker (`sub_8253A8D8` / `sub_82539538` / `sub_825399A8` / `sub_82539DF0`).
- **Unlock parity preserved:** Every player in a DOA ONLINE room continues to have all 23 retail characters (Alpha-152 stays locked), all retail costumes, and all stages (including Nassau Station, Biolab Core, Tatami, and all stages in Tag) unlocked regardless of save file.

### Non-Goals
- **Backwards compatibility with `0.3.10` room peers:** Everyone connecting to DOA ONLINE updates together; old `0.3.10` clients are cleanly refused by the server (`kProto` bump).
- **Transferring costume art/files over the network:** Only lightweight metadata (SHA-1 identities and dimensions) is exchanged; no `.tpr`/`.cat`/package files are streamed.
- **Per-character Random Costume slot & Fight Again rematch re-roll:** Covered in Project 2's separate design.
- **Changing offline or lobby-code (`np_session`) netplay:** Offline play and lobby-code netplay keep their existing behavior untouched.

### Anti-Goals (Failure Conditions)
- Showing 20+ dummy COS 1 rows in a player's own costume list or RANDOM pool when they have no imports.
- Loading the *wrong* custom costume on a peer because their local model index happened to collide with the sender's model index.
- Select-screen desync in shared-select rooms (Tag) when one player opens a DOA2U second list (hairstyles) that the other player doesn't own.
- Gameplay desyncs in Single or Tag matches when one peer renders a custom/DOA2U costume and the other renders a retail fill-in.
- Allowing a malicious or malformed catalog from a remote client to crash the `d4ro` server, exhaust server memory, or read out-of-bounds in guest memory.

## 3. Constraints

1. **Startup-only archive & table build:** `InstallLobbyCostumes` grows `chrone.afs`, installs the second file table, installs DOA2U packages (`doa2u::InstallAtStartUp`), and runs `costumes::ApplyExcept` once before guest code starts. Costume tables cannot be rebuilt per room.
2. **255 limit per character:** DOA4 uses 1-byte indices (`0..254`, `255 = none`) for costume counts, model indices, and the game's 36-byte unlock snapshot (`sub_82523A38` uses `u8` per character).
3. **Three distinct online select paths in DOA4:**
   - **Private main select (Mode 3: Single, Survival, Team, Tournament):** Each player picks locally on the main select screen; `sub_82525848` calls `sub_82437F48(charId, model)` to send `(charId, model)` to the host, who writes it into `room+271` (beside each player's `u64 xuid`) and broadcasts it to all fighters and spectators. At match start, `sub_825237A8` reads `(charId, model)` from `room+271`.
   - **In-room quick "Change Character" picker (`sub_8253A8D8`):** A separate local UI opened from inside a DOA ONLINE room lobby (`sub_82539538` character step, `sub_825399A8` costume step + A/X/Y/Start confirm, `sub_82539DF0` commit, plus its own costume-list drawer). It reads costume counts directly from the save profile (`P + 0x3FC2`, bypassing `kCountCopy`), has no 15-row scroll window or COS. 11+ labels, and bypasses `doa4_doa2u_select`, but commits through the exact same `sub_82526B78` -> `sub_82437F48` Mode 3 pipeline (`r31+0` char, `r31+8` costume, `r31+20` variant, `r31+50` RANDOM).
   - **Shared / lockstep select (Tag, Winner Stays, etc., `kOnlineWord != 0`):** Each player sends a 36-byte unlock snapshot (`sub_82523A38`), `sub_82523C18` populates all 4 slots' `kCountCopy` rows, and select inputs (`sub_82525200`) run in lockstep on every peer; `sub_82523120` resolves fighters/RANDOM at match start.
4. **TCP frame bound:** `d4ro`'s TCP framing caps one frame body at `kMaxFrameBody = 65514` bytes (`rpo_wire.h`).
5. **Known mixed-model desync causes (`docs/suits_online_decision.md`):**
   - Load-slot model key mismatch on Tag-in if `sub_823FE870` rewrites the load slot differently from the fighter record.
   - Scene RNG (`0x8357B5C0`) drifting between peers when models have different morph/face/effect draw counts, reaching camera shake during tag-outs.

## 4. Approaches Considered

### Approach A: Peer-to-peer Costume Catalog over the UDP carrier (not chosen)
Clients exchange their Costume Catalog directly with room members over `chan 0` of `rpo_carrier` using a new `0xFFB2` magic header (beside `0xFFB1` input bundles) with client-side chunking and ACK/retransmit.
- *Trade-off:* Avoids Go server protocol changes, but introduces UDP fragmentation/retransmit state and a real race condition on packet loss or mid-match spectator joins (game select/roster packets arriving before the multi-packet catalog finishes ACKing).

### Approach B: Server-relayed Costume Catalog over the existing TCP protocol (CHOSEN)
Clients upload their Costume Catalog once over TCP after sign-in (`CATALOG_SET`), and the `d4ro` server caches it per connected player and pushes each room member's catalog (`MEMBER_CATALOG`) ahead of `MEMBERS` on the reliable FIFO TCP stream.
- *Trade-off:* Requires updating and redeploying the `d4ro` Go server alongside the new release, in exchange for reliable ordered delivery before the game sees any new member, zero UDP chunking/retransmit code, clean mid-match spectator support, and an automatic `kProto` version gate enforcing that everyone updates together.
- *Why chosen:* The user confirmed everyone connecting online will update together and selected Approach B.

### Approach C: Shared negotiated slot table per room (ruled out)
Merging all room members' costumes into one shared sorted table with placeholder slots (the old lobby-code `np_session` model). Ruled out because DOA4's archive/table setup runs once at startup and cannot be rebuilt per room, and because it would expose dummy fill-in rows in non-importer lists.

---

## 5. Detailed Design (Approach B)

### 5.1 Wire Protocol & `d4ro` Server Changes (`kProto = 2`)

Bump `kProto` from `1` to `2` in both `src/retail/rpo_wire.h` and `server/internal/wire/frame.go` (and `d4ro.json` / `DOA4_NETPLAY_VERSION` for the release). Old `0.3.10` clients are rejected during handshake with `REFUSE` code 5 (`textProto`).

Add two TCP frame types in `WIRE.md`, `server/internal/wire/tcp.go`, `src/retail/rpo_wire.h`/`.cpp`, and `server/testdata/wire_vectors.json`:

1. **`CATALOG_SET` (type `21`, Client -> Server):**
   - Body: `blob16(kMaxCatalog)` where `kMaxCatalog = 32768` bytes.
   - Reply: `ACK` (`status 0` stored; `status 2` malformed/over limit; `status 7` over rate limit).
   - Sent by `rpo::Client` immediately after `WELCOME` (on initial sign-in and every reconnect), and again if the player toggles an Extras costume box outside a room.
   - **Server handling (`reqside` + `rooms`):** Treats `catalog` as an opaque byte slice bounded by `kMaxCatalog` (stored in memory per active player number; zero disk persistence; never parses DOA4 costume internals).
     - **Lifetime across brief disconnects *(call)*:** Retain a player's cached catalog across brief TCP drops while they remain in a room (`JoinerGrace = 30s` or host room survival until `Expiry = 15s`), clearing it only when the player is both disconnected and removed from all rooms (`DropPlayer` / room expiry / `REPLACED`).
     - **Live updates *(call)*:** If a player sends `CATALOG_SET` while already present in a room (e.g., after a brief reconnect), bump their catalog revision and push `MEMBER_CATALOG` to the other current members of that room.

2. **`MEMBER_CATALOG` (type `53`, Server -> Client push):**
   - Body: `sid[8] | u32 number | blob16(kMaxCatalog) catalog`.
   - **Ordering guarantee (`rooms` + `reqside`):** Whenever a `MEMBERS` snapshot is queued for a recipient on a room `(sid, token)`:
     - Before queuing the `MEMBERS` frame on that recipient's FIFO `outQueue`, the server checks which other members in `MEMBERS` have not yet had their current catalog revision pushed to this recipient for this room token.
     - For each such member (skipping the recipient's own number and any member with an empty catalog), the server queues one `MEMBER_CATALOG` frame first, then queues `MEMBERS`.
     - Because `outQueue` and TCP are strictly FIFO, the client receives and caches every member's catalog **before** `MEMBERS` makes that member visible to the game.
   - **Cap check:** With `MaxMembers = 16`, at most 15 `MEMBER_CATALOG` frames precede one `MEMBERS` frame (fits comfortably within `outQueue = 256`), and each frame is at most `8 + 4 + 2 + 32768 = 32782` bytes (well under `kMaxFrameBody = 65514`).
   - **Client receive (`rpo_client` / `rpo_live`):** `rpo::Client` queues incoming `MEMBER_CATALOG` pushes alongside `MEMBERS` (processed in arrival order in `rpo::live::OnFrame`), storing a `std::map<uint32_t, ParsedCatalog>` scoped to the current room `sid` (cleared on `OnRoomLeft` / new `sid`; a member dropped from `MEMBERS` is pruned; live `MEMBER_CATALOG` updates for an already-present member overwrite their cached entry in place). Malformed catalog bytes from a hostile peer are logged once and treated as an empty catalog (retail-only fallback).

### 5.2 Costume Catalog Payload Format (Client <-> Client, Opaque to Server)

Versioned compact binary format (`version = 1`), deterministic and bounds-checked on decode:

```
u8   version = 1
u8   char_count (0..25)
For each character entry (sorted by charId ascending, only characters with >= 1 non-retail entry):
  u8  charId (0..24)
  u8  entry_count (1..255)
  For each entry (in the sender's exact live costume-list order past RetailMax[charId],
                  plus any replacing entry):
    u8  kind:
          0 = retail_addition  (Extras box like Helena Opera / Kokoro Kimonos / Christie)
          1 = custom_appended  (colour slot, DOAX2 swimsuit, DOA2U outfit, other library)
          2 = custom_replaced  (replacing extra overwriting a retail costume slot)
    u8  costume_index          (0..254: the costume number in the sender's live list)
    u8  first_model            (0..254: variant-0 model index in the sender's live table)
    u8  underwear              (U: 1..4; 1 for non-DOA2U)
    u8  rows                   (R: 1..16; 1 for non-DOA2U)
    if kind == 1 or kind == 2:
      u8[20] identity          (20-byte SHA-1 from library::Identity / Outfit::identity)
    if kind == 0:
      u8  retail_model         (the retail XEX model index < image_records[charId])
```

- **Size math:** ~25 bytes per custom costume. A heavy install with all colour costumes + 34 DOAX2 swimsuits + 250 DOA2U outfits is ~7.2 KB — less than a quarter of the `32768`-byte cap (~1,300 costumes).
- **Local reverse index (built at startup in `InstallLobbyCostumes` + updated if Extras boxes toggle outside rooms):**
  - Forward map (for building our catalog & translating our own picks): `(charId, costume_index)` and `(charId, local_model)` -> `{kind, identity, U, R, variant}`.
  - Reverse map (for resolving remote peers' picks onto our PC): `(charId, identity[20])` -> `{local_first_model, local_U, local_R}` (and for `kind == 0`, direct `retail_model`).
- **Sender-model reverse map (built when decoding a peer's `MEMBER_CATALOG`):**
  - Given `(peer_number, charId, sender_model)`: check if `sender_model` falls in `[entry.first_model, entry.first_model + U * R)` of any entry in that peer's catalog -> extracts `{entry, variant = sender_model - entry.first_model}`.
  - Given `(peer_number, charId, sender_costume)`: direct lookup by `entry.costume_index == sender_costume` -> yields `{entry, U, R}`.
- **Note on Alpha-152 & Vanilla mode:** Alpha-152 (`0x10`) remains locked in DOA ONLINE rooms (`FixedOpen` excludes her), so her entries are omitted from online selection. A player running in Vanilla mode has no custom costumes installed, sends an empty catalog (`version=1, char_count=0`), sees retail costumes in their own list, and sees retail fill-ins for opponents' custom costumes.

### 5.3 Resolution Rules & Fill-In Behavior

Given a peer `P`'s pick `(charId, entry, variant)` on our PC:

1. **If `P` is us (`P == own_number`):** always use our own local model directly.
2. **If `entry` is absent (retail costume `< RetailMax[charId]` and not replaced by `kind == 2`):** retail model index is identical on every PC — use directly.
3. **If `entry.kind == 0` (Extras box retail addition — Helena Opera, Kokoro Kimonos, Christie):**
   - *(Call)* Resolve to `entry.retail_model` when this PC has the corresponding Extras box enabled at startup (so `extras_copies` reflection/shadow overlays for Helena Opera / Kokoro Kimonos are installed and match), or for Christie (which needs no `extras_copies`); otherwise fall back to **COS 1's retail model** so viewers without Helena/Kokoro's startup `extras_copies` never suffer broken reflections/shadows or asymmetric `chrtwo.afs` load sizes without paying an unconditional startup build cost for every online player.
4. **If `entry.kind == 1` or `2` (custom costume with SHA-1 `identity`):**
   - Look up `(charId, entry.identity)` in our local reverse map.
   - **Owned locally (and `variant < local_U * local_R`):** resolve to `local_first_model + variant`. Both players see the exact same custom costume, hairstyle, and underwear — regardless of install order or other packs installed.
   - **Not owned locally:** resolve to the **retail fill-in** — **COS 1's retail model** (`RetailFirstModel(charId)`, i.e., `list[charId][0]` before any replacing extra) — and flag the active match as **mixed**.
   - *(Proposal / default call: always COS 1 for missing costumes, matching the simplest option you noted. Because each player's own select list only shows their own costumes, COS 1 fill-in never creates dummy rows in any player's list or RANDOM pool.)*

### 5.4 Updating `rpo_costume_gate` & Select / Load Hooks

Replace `rpo_costume_gate`'s blanket "retail only" clamp with **room-aware custom costume rules** (keeping retail unlock parity intact):

1. **Remove the retail-only block on counts (`sub_82525E80`, `sub_82523C18`, `sub_82521478`, `sub_82523A38`):**
   - **Unlock parity stays:** `WriteFixedGrid` still opens all 23 retail characters (excluding Alpha-152), stage hooks still unlock all stages (including Tag stages), and retail minimums are raised to `RetailMax[c]` so incomplete saves never lock retail costumes.
   - **Local player's row & outgoing snapshot (`sub_82525E80`, `sub_82523A38`):** Instead of clamping to `RetailMax[c]`, set each open character's count to `LocalTotalCount(c)` (= `RetailMax[c]` + enabled Extras additions + installed custom costumes, capped at 255).
   - **Shared-select received rows (`sub_82523C18`):** Keep each player slot `p`'s row at `PeerTotalCount(slot_p, c)` (from that peer's received snapshot / catalog, clamped to `>= RetailMax[c]` for open characters so retail unlock parity still holds, and `<= 255`), NOT overwritten with our own count or `RetailMax`. That way Player A's cursor scrolls across Player A's exact count on both PCs, while Player B's own list shows only Player B's installed costumes.
   - **Remove / update the room overlay:** Remove the obsolete `"DOA ONLINE: retail costumes only in this version"` notice (`kOverlayText` in `rpo_costume_gate.h`).

2. **RANDOM select (`sub_825211D0`, `sub_82523638`):**
   - In DOA ONLINE rooms, `sub_825211D0`'s costume pool for the local resolving player uses `count` (which is now `LocalTotalCount(c)`, including their installed custom costumes), drawn uniformly with `HostDraw31` (or the game's RNG in lockstep shared select so both peers agree on the rolled costume index — verify whether Tag shared select resolves RANDOM on both peers vs. host-only; keep lockstep RNG when both peers run `sub_82523120`!).
   - `sub_82523638` (stand-in pick for a missing character) continues using `FixedRandomPick` over the 23 open retail characters (and can draw from `LocalTotalCount` or retail — using retail for the emergency stand-in is safest since it only runs for an unpicked/missing slot).

3. **DOA2U select screen (`doa4_doa2u_select.h`/`.cpp`, `doa4_doa2u_hooks.cpp`, `doa4_select_drawer.cpp`):**
   - Today, `doa2u_select::DimsAt(guest, character, costume)` reads only this PC's local `g_outfits`.
   - In a DOA ONLINE room, add a room-aware lookup `DimsForSlot(player_slot, character, costume)`:
     - If `player_slot` is our own slot (or outside a room): read local `g_outfits` as today.
     - If `player_slot` is a remote peer in shared/lockstep select: read `(U, R)` from that peer's `MEMBER_CATALOG` for `(character, costume)`!
     - Also enable the `doa2u_select` hooks whenever `sel::AnyOutfits() || rpo::catalog::AnyRemoteOutfits()` so a player with **zero** DOA2U outfits installed still runs the second-list state machine in lockstep when their opponent selects a DOA2U outfit with `R > 1` hairstyles in shared select!
   - Preview (`sub_82526CF0` -> `sub_82526B78`) and commit (`sub_82525848` -> `sub_82526B78`): resolve through `ResolveSlotModel(player_slot, character, costume, variant)` so the remote peer's preview shows either the matching local DOA2U look (updating live as they scroll hairstyles if we own it) or COS 1 (if we don't).

4. **Mode 3 room-roster pick translation (`sub_82437F48` / `sub_825237A8`):**
   - Sender side (`sub_82437F48`): unchanged! The local player's `sub_82526B78` returns their local model index (including colour/DOAX2/DOA2U variant model), and `sub_82437F48` puts `(charId, local_model)` into `room+271` / packet type 8 subtype 15.
   - Receiver side (`sub_825237A8` and any room-UI preview reading `room+271`): when reading each slot `(slot_xuid, charId, sender_model)` from `room+271`, translate `(slot_xuid, charId, sender_model)` through that peer's `MEMBER_CATALOG` -> local model (or COS 1 fill-in if unowned).
   - **Important detail inside `sub_825237A8`:** After resolving `(charId, resolved_model)`, `sub_825237A8` also walks `list[charId]` to recover the costume index from `model` (lines 32078–32100 of `recomp.19.cpp`). Because `resolved_model` is guaranteed to be a valid model in *this* PC's `list[charId]` (either our matching local custom model or retail COS 1), that reverse walk succeeds cleanly without out-of-bounds reads!

5. **In-room quick "Change Character" picker (`sub_8253A8D8` / `sub_82539538` / `sub_825399A8` / `sub_82539DF0`):**
   - **Unlock parity & custom costume counts:** Hook the quick picker's character availability and costume-count reads so every open retail character (all 23, excluding Alpha-152) is selectable and shows `LocalTotalCount(charId)` (`RetailMax[charId]` + enabled Extras + local installed custom costumes, capped at 255) instead of the raw save count `P + 0x3FC2`.
   - **15-row scrolling list & COS. 1–255 labels:** Route the quick picker's costume-list drawer through the existing `doa4_select_window` (`select_window::ListWindow` + `RowSprites`) and extended sheet-6 label table so lists past 17 costumes scroll cleanly and display `COS. 1`..`COS. 255` without running off-screen.
   - **DOA2U hairstyles & underwear buttons:** Drive the quick picker's costume step (`sub_825399A8`), preview, and commit (`sub_82539DF0`) with the same pure state machine (`doa4_doa2u_select::OnSelect` / `OnOpenList` / `ConfirmVariant`), using a dedicated quick-picker `doa2u_select::Player` slot (reset on picker entry `sub_8253A8D8` and on character change in `sub_82539538`) and writing the folded variant `r * U + u` into `r31 + 20` on commit.
   - **Network hand-off:** `sub_82539DF0` already calls `sub_82526B78` and `sub_82437F48(charId, model)`, so committed picks automatically flow through the Mode 3 room-roster translation in step 4 above (for fighters and spectators alike).

6. **Load-request backstop (`sub_823FE870`):**
   - Keep `costumes::DecideLoad` as a safety backstop so no stray out-of-range or empty-slot model index can ever reach the loader `sub_823FE150`.
   - Because translation happens **before** the fighter record and load request are filled (at `sub_825237A8` for Mode 3 and `sub_82526B78` for shared select), on a peer using COS 1 fill-in **both the fighter record and the load slot hold COS 1's model** — eliminating the Tag-in slot-key mismatch cause from `suits_online_decision.md`. *(If any path writes the raw sender model into a fighter record before `sub_823FE870`, we also keep `BeginLoaderTick`/`EndLoaderTick` active for mixed DOA ONLINE matches as defense-in-depth.)*

### 5.5 Mixed-Match Sync Safety & DOA2U Knock-Off Accessories

1. **Detecting a mixed / custom match *(call)*:** A DOA ONLINE match sets `custom_sync = true` whenever **any active fighter in the match** is wearing **any non-retail costume** (any `kind == 0/1/2` catalog entry — whether or not every fighter or spectator owns it locally).
   - **Why this rule:** Every active fighter AND every spectator knows the exact active fighters in the match, so all peers compute the **exact same boolean** with zero race condition when spectators join or leave around match start. Spectators who lack a custom costume stay in sync with fighters who both own it, while **retail-only matches** (`custom_sync == false`) remain 100% byte-identical to today.
2. **Scene RNG (`0x8357B5C0`) resync when `custom_sync == true`:**
   - Port `np_digest.h`'s `ResyncSceneGenerator(base + kMainMt, netmatch_frame, base + kSceneMt)` into DOA ONLINE's fight step (`rpo_match_hooks.cpp` / `sub_8242F6E0` when `lr == kMwFightCaller`, or right at the fight-site re-seed hook `kFightSite = 0x82403F4C` in `rp_hash` where both peers hold identical `kMainMt` and `netmatch_frame`!).
   - Runs **only** when `custom_sync == true`, leaving retail-only matches byte-identical to today.
3. **DOA2U knock-off accessories (`sub_8233F708` / `sub_8233F8C8`):**
   - Enabled by default in DOA ONLINE rooms (since `doa2u::Active()` is already true in the lobby process).
   - **Mandatory verification gate (before shipping):** Run two-copy mixed DOA ONLINE pair tests recording `rp_fight_hash.txt` (`side0`, `side1`, `gen` every fight frame) with DOA2U knock-off characters (Leon with glasses, Gen Fu with hat, Jann Lee with glasses) taking hits that knock the accessory off on the owner's PC while the opponent renders COS 1.
   - **Contingency if any hash diverges:** Add a clean gate inside the `sub_8233F8C8` hook (or accessory detach state check) to suppress knock-off detachment on DOA2U outfits when `custom_sync == true` (keeping the accessory attached without desyncing), as requested.
4. **Extras costume boxes while in a room:**
   - Freeze live toggles of costume-adding Extras boxes (`kHelenaOpera`, `kKokoroKimonos`, `kChristieCostume`) while inside a DOA ONLINE room (or defer applying until leaving the room) so local `costume_index` / `first_model` never shift underneath an active room catalog. Outside rooms, toggling an Extras box rebuilds the local catalog and sends a fresh `CATALOG_SET` to the server.

### 5.6 Verification Plan (What Must Pass Before Calling It Done)

1. **Pure unit / host tests (C++ & Go):**
   - Catalog encode/decode round-trip, bounds/fuzz rejection (oversized, truncated, bad `charId`, bad `U`/`R`, duplicate indices), and `wire_vectors.json` C++/Go parity for `CATALOG_SET` (21) and `MEMBER_CATALOG` (53).
   - Go `d4ro` server tests: `kProto = 2` rejects `kProto = 1`; `CATALOG_SET` stores/overwrites/rejects > 32 KB; `MEMBER_CATALOG` arrives strictly before `MEMBERS` on join/create, is deduplicated on later updates, and clears on disconnect/replace.
   - Client resolution tests: same costume in different install orders resolves to matching local model + DOA2U variant; missing costume resolves to COS 1 and sets `mixed = true`; Extras-box `kind == 0` resolves to retail model on peer without the box; shared-select remote `(U, R)` drives `doa4_doa2u_select` second list identically with zero local DOA2U outfits installed.
2. **Two-copy live DOA ONLINE pair tests (`rp_fight_hash.txt` equality on every round frame):**
   - **Mixed Single (Mode 3):** Colour costumes, DOAX2 swimsuits, DOA2U outfits (with non-default hairstyle + non-default underwear button) — holder vs non-holder, and two holders with **different install orders** (e.g., PC A has DOA2U + DOAX2, PC B has DOAX2 only).
   - **Mixed Tag (shared lockstep select):** Opening & scrolling DOA2U hairstyle list when opponent has no DOA2U outfits, tagging in and out repeatedly, checking `rp_fight_hash.txt` equal on all round frames.
   - **Spectator join:** 3rd copy joins room mid-session/pre-match and sees custom costumes (if owned) or COS 1 fill-in (if not).
   - **In-room quick picker (`sub_8253A8D8`):** Switch to a custom costume past COS. 17 (verifying scroll + COS. labels), pick a DOA2U outfit with non-default hairstyle + underwear button inside a room lobby, and fight a mixed match with `rp_fight_hash.txt` equal on all round frames.
   - **RANDOM select:** Both Single and Tag RANDOM rolling custom costumes for the importer while non-importer sees retail-only list and COS 1 fill-in.
   - **DOA2U knock-off accessories:** Mixed matches with Leon's glasses / Gen Fu's hat / Jann Lee's glasses knocked off mid-round; verify `rp_fight_hash.txt` matches (or enable the online detach-suppress fallback and re-verify).

## 6. Explicit Calls Made Here (Check While Reading)

- **Fill-in costume:** Always **COS 1** (cleanest, zero reload quirks; can be switched to deterministic SHA-1-hashed retail costume in 5 lines if you prefer variety).
- **Server wire design:** Dedicated `CATALOG_SET` (type 21) + per-member `MEMBER_CATALOG` (type 53) pushed ahead of `MEMBERS` (keeps each frame under `kMaxFrame`, avoids re-sending catalogs on heartbeats, keeps `d4ro` agnostic to DOA4 costume internals). Catalogs survive brief TCP drops while the player is still in a room (`JoinerGrace` / host expiry), and live `CATALOG_SET` updates while in a room push to current room members.
- **Sync-flag rule (`custom_sync`):** Triggered whenever any active fighter wears any non-retail costume, so fighters and spectators always agree deterministically with no spectator join/leave race, while retail-only matches stay byte-identical.
- **Extras boxes in rooms:** Helena Opera / Kokoro Kimonos resolve to their retail model only when the viewer also built `extras_copies` at startup (COS 1 otherwise, avoiding broken reflections/shadows and avoiding unconditional startup build cost); Christie's extra resolves directly; live toggling those boxes is disabled while inside a DOA ONLINE room so table indices don't shift mid-room.
- **Knock-off accessories:** Kept ON by default online, gated on mixed-match `rp_fight_hash.txt` verification, with automatic detach-suppression fallback if any desync is detected.

## 7. Left to the Builder

- Verify the exact costume-list drawer function and save-profile count read sites inside the in-room quick picker (`sub_8253A8D8` / `sub_825399A8` / `sub_8253A968` family) so the shared `doa4_select_window` and `doa4_doa2u_select` hooks bind cleanly to it.
- Verify the exact guest-memory offset mapping shared-select struct slots `0..3` to room member XUIDs in Tag / shared-select rooms (for `PeerTotalCount` and `DimsForSlot`).
- Verify whether Tag shared-select RANDOM (`sub_82523120`) runs on both peers in lockstep (must keep game RNG) vs. host-only (`HostDraw31`), and keep RNG behavior consistent per select path.
- Verify exact room-UI preview call sites (if any outside `sub_825237A8`) that read `room+271` model bytes in Mode 3 lobbies.
- Update `WIRE.md`, `server/testdata/wire_vectors.json`, `rpo_config.h` (`kBuildId`), and `d4ro.json` deployment docs for the new version bump.
