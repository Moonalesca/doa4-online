# Live Frame Data HUD (Tekken 8-Style) Design

**Date:** 2026-12-21
**Base branch:** `0.4.42` (`057ad407`)
**Feature branch / worktree:** `feat/frame-data-hud` (`C:\Users\fsop1\doa4\wt-frame-data`)

## 1. Intent & Why

Fighting game players use real-time frame data while sparring and playing matches to immediately understand startup speed, move safety, punishment windows, and whose turn it is after a hit or block. Tekken 8's built-in Frame Info overlay sets the modern gold standard: it offers both a clean **Simple** readout and a **Detailed** side-by-side P1/P2 frame bar at the bottom of the screen with instant color coding (**blue** for `+` advantage, **red** for `-` disadvantage, **white/neutral** for `0`).

Dead or Alive 4 has no live +/- frame-advantage HUD in normal Versus, Arcade, Survival, Time Attack, Sparring, or Online matches. This feature adds a **local-only, read-only** Frame Data HUD to DOA4 Online (`0.4.42`) modeled closely on Tekken 8's **Off / Simple / Detailed** display modes. Each player can toggle it independently on their own PC in any mode—including online matches and replays—with zero guest memory writes and zero impact on simulation determinism, lockstep, or rollback netcode.

## 2. Goals, Non-Goals & Anti-Goals

### Goals
- **Three display modes matching Tekken 8:** `Off`, `Simple`, and `Detailed`.
- **Works in every fight mode, local-only:** Active in Sparring/Training, Versus, Story, Arcade, Survival, Time Attack, Tag, Replays, Private Match Netplay (`np_session`), and DOA ONLINE lobbies (`rpo`). Never synchronized to or visible to remote players, and never locked out during an online session.
- **Tekken 8-style visual clarity & color coding:**
  - **Blue** for positive frame advantage (`+1` and up — attacker's turn / safe).
  - **Red** for negative frame advantage (`-1` and worse), with **bright/alert red** highlight when throw-punishable (`<= -5`) or strike-punishable (`<= -9`, DOA4's fastest i9 jabs) so unsafe moves pop at a glance.
  - **White / neutral** for `0` (even) or idle (`--`).
- **Simple HUD:** Minimal, low-clutter bottom-left (P1) and bottom-right (P2) compact badges showing **Startup** (`i12`), live **+/- Advantage** (`-5` / `+5`), and a brief outcome tag (`HIT`, `CH`, `HI-CH`, `BLOCK`, `GUARD`, `THROW`, `HOLD`, `WHIFF`). Designed to stay readable during fast live online matches without distracting from gameplay.
- **Detailed HUD:** Tekken 8-style P1 and P2 bottom panels flanking a centered **Distance** readout (`1.4m`), displaying:
  - **Startup + frame breakdown:** `12f (12 / 2 / 18)` (Startup / Active / Recovery) from DOA4's live move tables.
  - **Frame Advantage + Outcome:** Color-coded `+N` / `-N` / `0` pill with outcome tag (`HIT`, `COUNTER`, `HI-COUNTER`, `BLOCK`, `GUARD`, `THROW`, `HOLD`, `STUN`, `WHIFF`) and hit damage/combo count when relevant.
  - **Hit Level & Properties:** `HIGH`, `MID`, `LOW`, `THROW`, `HOLD`, `DOWN` (and P/K distinction where available).
  - **State & Posture:** Current action phase (`Neutral`, `Startup`, `Active`, `Recovery`, `Blockstun`, `Hitstun`, `Critical Stun`, `Launched`, `Down`, `Throw`, `Hold`) + posture (`STAND`, `CROUCH`, `AIR`, `DOWN`).
- **Ergonomic controls & persistence:**
  - Saved local cvar `doa4_frame_data` (`"off"`, `"simple"`, `"detailed"`, default `"off"`), persisted in `dead_or_alive_4.toml` via `SetPresentationSetting` (memory-only while in an active online session, matching `doa4_show_fps` and `doa4_show_hitboxes`).
  - Game tab dropdown right under `Show hitboxes / hurtboxes (F10)` labeled **Frame data display** (`Off` / `Simple` / `Detailed`).
  - Rebindable hotkey `bind_doa4_frame_data` defaulting to **F2** (the unused F-key in `doa4_hotkeys.cpp`) that cycles `Off -> Simple -> Detailed -> Off` in memory at any time.
- **Viewport-aware placement & clean auto-hide:** Positioned inside the active present viewport (`hitboxes::ComputePresentViewport`, supporting 4:3, 16:9, 21:9, and 32:9 ultrawide/letterbox), automatically hidden outside active fights (`fight_phase == 0`), during pause/menus (`kPauseHoldAddr != 0 || kPauseMenuStateAddr != 0`), and during round intros/outros if desired (active during `fight_phase` 2 and 3; cleanly cleared on round reset).
- **Host-unit-testable pure core:** All guest-RAM decoding, hybrid frame-advantage state machine, and formatting logic lives in a pure C++ module (`doa4_frame_data.h/.cpp`) with zero SDK/ImGui dependencies, covered by `tests/host/frame_data_host_test.cpp`.

### Non-Goals
- 3D character model color tinting / shader recovery glow (requires invasive guest rendering hooks and risks breaking custom/imported DOA2U/DOA3/DOAX2 costume shaders).
- Modifying DOA4's native Sparring UI or writing anything into guest memory.
- Replay punishment tips, replay takeover, or persistent move-list database files.
- Network-synced or opponent-visible settings.

### Anti-Goals (Failure Conditions)
- **Any guest RAM write or sim/netcode perturbation:** The 60 Hz sim tap must be strictly read-only on guest memory, touch zero registers/flags, and never change RNG, worker pacing, or digest hashes.
- **Rollback precision (both DOA ONLINE `rpo` and Private Match `np_session`):** Rollback resimulation must never double-count ticks or leave phantom pre-rollback hit/block outcomes stuck on screen. The host-side `Tracker` checkpoints its small POD state per rollback frame and rewinds/re-steps cleanly on rollback loads.
- **Unlocked FPS drift:** Running at 120/240/unlocked FPS must never cause frame counters to run 2x–4x fast or skip 1-frame contact transitions.
- **Stale/stuck numbers across rounds or matches:** Entering a new round, resetting in Sparring, or leaving a match must cleanly reset live advantage and move readouts.
- **HUD collisions:** Must not cover DOA4's top lifebars/timer/round pips, center announcements, or bottom-center post-match ready-up bar, and must stay inside the letterboxed/pillarboxed game rect.

## 3. Constraints

- **Verified DOA4 Guest Memory Layout (Xbox 360 Big-Endian):**
  - Fight/pause gates (already verified in `src/doa4_hitboxes.h` and `src/doa4_unlocked_fps.h`):
    - `0x82FCC952` (`u8`): `g_fight_Phase` (`0` = outside fight, `1` = intro, `2`/`3` = active fight, `4`/`5`/`6` = round end/outro).
    - `0x82FCCC3F` (`u8`): pause/hold flag (non-zero when paused/held).
    - `0x83033A7B` (`u8`): in-fight pause menu state (non-zero when pause menu open).
    - `0x8357A0F4` (`u32`): widescreen flag (`0` = 4:3, non-zero = 16:9).
    - `0x83035CC0` (`u8`): `g_fight_GameMode_2` (`9` = Sparring/Free Training, `10` = Command Training — used to lift the bottom overlay above DOA4's native bottom command bar).
  - `g_fight_FighterRecords[2]` at `0x83033B40`, stride `0x9C` (verified in `re/types/zz_r29_structs.json`):
    - `+0x04` (`f32`), `+0x08` (`f32`), `+0x0C` (`f32`): `posX`, `posY`, `posZ` (3D world position in meters-scale stage units).
    - `+0x10` (`f32`): `speedScale` (guard stun scales animation speed via `fighter_StepState7` `0x825125A0`).
    - `+0x20` (`u8`): `active`.
    - `+0x21` (`u8`): `modelSlot` (character data slot).
    - `+0x30` (`u16`): `moveFrame`.
    - `+0x32` (`u16`): `moveId`.
    - `+0x36` (`u8`): `usesOpponentMoveTable`.
    - `+0x37` (`u8`): `state` (`0`=Neutral, `1`=Jump/Move, `2`=Air Attack, `3`=Strike Attack, `4`=Thrower, `5`=Hold Stance, `6`=Holder, `7`=Guard/Blockstun, `8`=Hitstun/Stun, `9`=Knockdown/Launch, `0xA`=Thrown, `0xB`=Held, `0xC`=Down/Wakeup, `0xD`=Special Move/Dash/Intro, `0xE`=Down Attack, `0xF`=Down Hit, `0x10`=Throw Attempt).
    - `+0x38` (`u8`): `crouching` (`1` = crouching).
    - `+0x3D` (`u8`): `attackPhase` (`0` = startup, `1` = active, `2` = recovery).
    - `+0x40` (`u8`): `moveStarted` (`1` on frame a move begins).
    - `+0x41` (`u8`): `attackLanded` (`1` once current attack connected).
    - `+0x42` (`u8`): `hitConnected` (`1` on contact frame).
    - `+0x4A` (`u8`): `launchState` (`0` none, `1` staged, `2` rising, `3` falling, `4` landed).
    - `+0x4C` (`u8`): `canAct` (`1` = recovery window reached where new commands are accepted as in neutral).
    - `+0x4E` (`u8`): `lyingDown` (`1` = grounded).
    - `+0x4F` (`u8`): `bodyPosture` (`0` standing, `1` ground, `2` falling, `3` airborne).
    - `+0x50` (`u16`): `attackLevel` (`0`/`1` = High, `2` = Mid, `3` = Low — verified from `fighter_GetMoveReactionSlotCode` `0x82506F70` and `fighter_IsHitContactAllowed` `0x82515738`).
    - `+0x5B` (`u8`): `reactionSlotCode` (`0`=High P, `1`=High K, `2`=Mid P, `3`=Mid K, `4`=Low P, `5`=Low K, `0xFF`=none).
    - `+0x5D` (`u8`): `gotHit` (`1` on frame hit is applied).
    - `+0x60` (`u8`): `comboActive`, `+0x61` (`u8`): `comboHitCount`.
    - `+0x98` (`u8`): `tableSlot` (index into `g_move_PackTables`).
  - `g_fight_FighterSideBlocks[2]` at `0x83101918`, stride `0x250`:
    - `+0x10` (`u8`): `hitCommitted` (`1` on frame hit commits).
    - `+0x1C` (`u16`): `moveTicks` (ticks since current move started, 1-based).
    - `+0x1E` (`u16`): `moveElapsedFrames` (speed-scaled frames elapsed in current move).
    - `+0x2F` (`u8`): `airborne` (`1` = airborne).
    - `+0x37` (`u8`): `attackLanded` (live attack-landed flag).
    - `+0x40` (`u16`): `lastHitDamage`, `+0x42` (`u16`): `comboDamage`.
    - `+0x46` (`u16`): `hitAttackerMoveId`, `+0x4A` (`u8`): `hitReactionId`, `+0x55` (`u8`): `hitAttackerSlot`.
    - `+0x5B` (`u8`): `hitFromBackup` (`1` = trade hit applied one frame late from backup; subtracts 1 frame from hitstun in `0x825127C0`).
    - `+0x61` (`u8`): `hitStateClass` (`0`=Normal, `1`=Hi-Counter, `2`=Counter, `3`=Stun/Critical; non-zero adds `+3` frames of hitstun in `0x825127C0`).
    - `+0x62` (`u8`): `throwStateClass` (`0`=Normal, `1`=Hi-Counter, `2`=Counter).
    - `+0x70` (`u8`): `stunState` (`0`=none, `1`=critical stun active, `2`=stun variant).
  - `g_move_PackTables` at `0x830AD870`, stride `0x84` per `tableSlot` (0..4):
    - `+0x00` (`u32` guest ptr): `moves` (`MoveEntry[]`, stride `10`, `+4`=`stateGroup`, `+5`=`row`).
    - `+0x08` (`u32` guest ptr): `attackRows` (`MoveAttackRow[]`, stride `0x40`; `+0x22`=`directionAndLevel`, `+0x27`=`int8_t` guard advantage offset used by `fighter_StepState7` `0x825125A0`, `+0x28`=`int8_t` hit advantage offset used by `fighter_StepStates8_9` `0x825127C0`, `+0x2B`=`u8` base damage).
    - `+0x50` (`u32` guest ptr): `timingRows` (`uint16_t[]`, 8 halfwords = `0x10` bytes per `moveId` when `moveId < 0x4000`: `[0]`=startup, `[1]`=active, `[2]`=recovery, `[3..7]`=auxiliary timing windows).
  - **Pointer safety:** Every guest pointer read from `g_move_PackTables` must be bounds-checked against valid guest RAM (`0x82000000..0x84000000` or mapped guest heap range via `GuestBytes` safe reader; never dereference unvalidated guest pointers).
- **Single-Hook Constraint on `sub_824F4878`:**
  - `src/doa4_doa2u_hooks.cpp` already owns `REX_HOOK_RAW(sub_824F4878)`. Rather than defining a duplicate hook, `sub_824F4878` will invoke a lightweight registered read-only post-frame callback (`doa4::frame_data::OnSimFrame(base)`) unconditionally after `__imp__sub_824F4878(ctx, base)` (even when `doa2u::Active()` is false), gated internally by a single relaxed `std::atomic<bool>` so cost when `Off` is one atomic load.
- **Cross-platform:** Must compile cleanly on Windows (MSVC/Clang) and Linux (GCC/Clang) using only standard C++23 + ImGui + existing project headers.

## 4. Approaches Considered

### Approach 1 (Selected): Read-Only 60 Hz Sim-Tick Tap + Hybrid Frame Math + ImGui Overlay
- Hook read-only at the end of DOA4's 60 Hz main frame step (`sub_824F4878`), skipping ticks when `rpo::rollback::ResimActive()` is true or the game is paused.
- Extract static move timing (`Startup / Active / Recovery`), hit level (`High / Mid / Low`), and guard-advantage offset directly from `MovePackTables` on frame 1 of an attack, and run a deterministic per-sim-tick state machine in host memory to compute exact live **+/- Frame Advantage** across all interactions (block, normal hit, counter hit, hi-counter, critical stun + slow escape, throws, holds, cancels, strings, whiffs).
- Publish an immutable `HudSnapshot` (double-buffered or mutex-guarded) to `FrameDataOverlayDialog::OnDraw`, which renders either the **Simple** or **Detailed** Tekken 8-style HUD.
- **Trade-offs:** Adds one read-only callback inside the existing `sub_824F4878` wrapper, in exchange for exact 1-frame precision under Unlocked FPS (120/240 Hz), render stalls, Sparring mode (where the round clock doesn't advance), and every DOA4 combat mechanic.

### Approach 2 (Rejected): Pure ImGui `OnDraw` Guest RAM Polling (Same as Hitboxes)
- Poll `GuestBytes` directly inside `OnDraw` without any sim hook, deduplicating sim ticks via `0x830AD1A4` (round frame counter).
- **Why rejected:** Render-thread stalls can skip 1-frame contact/active transitions and miscount +/- advantage by 1–2 frames; `0x830AD1A4` does not advance continuously in Sparring/training modes, breaking frame advantage counting in the primary mode players use to lab moves.

### Approach 3 (Rejected): HUD + 3D Character Model Recovery Color Tint
- Combine the HUD with Tekken 8's blue/red 3D character body highlight during recovery.
- **Why rejected:** Requires hooking guest shader/material constants during character draws, risking visual artifacts across DOA4's lighting pipeline and imported DOA2U/DOA3/DOAX2 costumes, whereas pure ImGui stays 100% isolated from guest rendering.

## 5. Detailed Design

### 5.1 Display Modes & CVar / Hotkey Contract

- **Enum `doa4::frame_data::DisplayMode` (`uint8_t`):**
  - `kOff = 0` (`"off"`)
  - `kSimple = 1` (`"simple"`)
  - `kDetailed = 2` (`"detailed"`)
- **CVar (`src/doa4_cvars.cpp`):**
  - `REXCVAR_DEFINE_STRING(doa4_frame_data, "off", "DOA4", "Live frame data overlay: off, simple, or detailed (local only)")`
  - Unrecognized string values parse safely as `kOff`.
  - Host-only: **never** carried to remote peers in `np_session` or `rpo`.
- **Game Tab UI (`src/doa4_menu.cpp`):**
  - Placed in `DrawVideoSettings()` immediately below `Show hitboxes / hurtboxes (F10)`.
  - Combo box labeled `Frame data display (F2)###frame_data` (key text dynamically reflects rebinding via `hotkeys::WithKey`) with items `Off`, `Simple`, `Detailed`.
  - Helper text: `Tekken 8-style live startup & +/- frame advantage. Local only (works in all modes, including online).`
  - Saved via `SetPresentationSetting("doa4_frame_data", ..., true)` (quoted string in TOML; in-memory only during an online session) and applied live via `host_.set_frame_data` deferred callback.
- **Hotkey (`src/doa4_hotkeys.h/.cpp` & `src/dead_or_alive_4_app.h`):**
  - Add row `{"bind_doa4_frame_data", "Cycle frame data overlay (Off / Simple / Detailed)", "F2"}` to `kHotkeys` (bumping array size from 13 to 14, exporting `constexpr size_t kFrameData = 13`), updating `hotkeys_host_test.cpp`.
  - Pressing the hotkey cycles `Off -> Simple -> Detailed -> Off` in memory (same behavior as F10 Hitboxes: in-memory only; the Game tab combo saves it to disk).

### 5.2 Pure Frame-Data Reader & Hybrid Advantage Tracker (`src/doa4_frame_data.h/.cpp`)

Zero SDK/ImGui dependencies; takes `GuestBytes` (read-only) so every edge case can be unit-tested on the host.

#### Step 1: Per-Sim-Tick Sampling (`ReadRawTick(const GuestBytes& guest)`)
- Checks fight gate: `g_fight_Phase` (`0x82FCC952`) in `{2, 3}` (active fight), `kPauseHoldAddr` (`0x82FCCC3F`) == `0`, `kPauseMenuStateAddr` (`0x83033A7B`) == `0`, and both fighter records `active != 0`.
- Reads for side `0` (P1) and side `1` (P2):
  - `FighterRecord`: `posX/Y/Z`, `moveId`, `moveFrame`, `state`, `crouching`, `attackPhase`, `moveStarted`, `attackLanded`, `hitConnected`, `launchState`, `canAct`, `lyingDown`, `bodyPosture`, `attackLevel`, `reactionSlotCode`, `gotHit`, `comboActive`, `comboHitCount`, `tableSlot`, `usesOpponentMoveTable`.
  - `FighterSideBlock`: `hitCommitted`, `moveTicks`, `moveElapsedFrames`, `airborne`, `attackLanded`, `lastHitDamage`, `comboDamage`, `hitAttackerMoveId`, `hitReactionId`, `hitAttackerSlot`, `hitFromBackup`, `hitStateClass`, `throwStateClass`, `stunState`.
  - Static move data from `g_move_PackTables[tableSlot]` (only when `tableSlot < 5` and `moveId < 0x4000` and pointers validate):
    - `timingRows[moveId * 8 + 0..2]` -> `startup`, `active`, `recovery`.
    - `moves[moveId].row` -> `attackRows[row]`: `guard_adv_byte` (`int8_t` at `+0x27`), `hit_adv_byte` (`int8_t` at `+0x28`), and `base_damage` (`u8` at `+0x2B`).
  - Game mode byte `g_fight_GameMode_2` (`0x83035CC0`) to flag Sparring / Command Training (`9` or `10`) for vertical clearance.
- Computes horizontal ground distance between fighters: `hypot(p1.posX - p2.posX, p1.posZ - p2.posZ)`.

#### Step 2: Actionability & Hybrid Frame Advantage State Machine (`Tracker::Step(const RawTick& tick)`)

- **Round / Scene Reset Detection:**
  - If `!tick.in_fight` (outside fight or `fight_phase` dropped out of `{2, 3}`), mark HUD inactive and reset live tracking state so the next round starts clean.
  - If `tick.paused`, freeze tracker (do not advance counters, do not clear last data; overlay hides while paused).
- **Actionability Predicate `IsActionable(const RawFighter& f)`:**
  - True when `f.state == 0` (Neutral) OR `f.state == 1` (free movement/step) OR `f.canAct != 0` (recovery window where DOA4 accepts new neutral commands).
  - False when executing an attack/hold/throw (`state` in `{2, 3, 4, 5, 6, 0xE, 0x10}`) or locked in blockstun/hitstun/stun/knockdown/thrown/down (`state` in `{7, 8, 9, 0xA, 0xB, 0xC, 0xF}`) with `canAct == 0`.
- **Move Latch (per side):**
  - When a side enters an offensive state (`state` in `{2, 3, 4, 5, 6, 0xE, 0x10}`) and either `moveStarted == 1`, `moveId` changed, or `prev_state` was not offensive:
    - Latch move startup (`timingRows[0]`), active (`timingRows[1]`), recovery (`timingRows[2]`), and hit level (`High` / `Mid` / `Low` / `Throw` / `Hold` / `Down`).
    - Fallback if `moveId >= 0x4000` or `timingRows[0] == 0`: count observed startup frames from move start until `attackPhase == 1` (so even special/common moves report accurate observed startup).
    - Clear outcome to `Whiff` (tentative until contact) and mark `contact_seen = false`.
- **Contact & Outcome Detection:**
  - **Whiff (no contact):** If an attack finishes without hitting or being blocked (`contact_seen == false`), outcome stays `WHIFF` and **advantage displays `--`** (matching Tekken 8 — never showing `-total_frames` for a whiffed move or dash).
  - **Block (`state == 7`):** When opponent enters Guard on a newly committed hit (`hitCommitted == 1` or `prev_state != 7 && state == 7` or `moveStarted == 1` in state 7):
    - Attacker outcome = `BLOCK`, defender outcome = `GUARD`, `contact_seen = true`.
    - **Instant Block Advantage Preview (verified from `fighter_StepState7` `0x825125A0`):** Guard duration is `fVar4 = (active + recovery - 1) - (int8_t)field_0x27`. Attacker remaining frames at active frame offset `k` (`k >= 0`, `0` on first active frame) is `(active + recovery - 1) - k`. Therefore instant attacker advantage on block is `-static_cast<int>(guard_adv_byte) + k` (defender gets the negated value).
  - **Strike Hit (`gotHit == 1` or `hitCommitted == 1` into state `8`, `9`, `0xF`):**
    - `contact_seen = true`; outcome by `opponent.hitStateClass`: `1` -> `HI-CH`, `2` -> `CH`, `3` (or `stunState != 0`) -> `STUN`, else `HIT`.
    - **Instant Hit Advantage Preview (verified from `fighter_StepStates8_9` `0x825127C0`):** When defender enters state `9` with `moveId < 0x41A8` (standard standing/crouching hitstun scaled by `speedScale`), DOA4 computes `fVar4 = (active + recovery - 1 - hitFromBackup + (hitStateClass != 0 ? 3 : 0)) - (int8_t)field_0x28`, giving instant attacker advantage `-static_cast<int>(hit_adv_byte) + (hitStateClass != 0 ? 3 : 0) - (hitFromBackup ? 1 : 0) + k`. For critical stuns (`state == 8`), launches (`moveId >= 0x41A8`), and knockdowns, the live observed differential below tracks the real advantage tick by tick (including slow-escape shakeout).
  - **Throw (`state 4 / 0xA`) or Hold (`state 6 / 0xB`):**
    - `contact_seen = true`; outcome = `THROW` or `HOLD` (with `HI-CH` / `CH` badge when `throwStateClass` is `1` or `2`).
- **Exact Live +/- Frame Advantage Counter (Tekken 8 behavior):**
  - Only runs for **contact exchanges** (`contact_seen == true`) so neutral whiffs/dashes always show `--` instead of misleading negative counts.
  - While **both** fighters are non-actionable after contact: display the instant table preview (for block / standard hit) or keep the previous latched value until one side recovers first.
  - Once **one** fighter becomes actionable while the other is still non-actionable (say `A` is actionable, `B` is still locked):
    - Increment `running_adv` each 60 Hz sim tick (`+1, +2, +3, ...` for `A`; `-1, -2, -3, ...` for `B`) and display it live once it completes or exceeds/refines the preview (on long stuns/launches/slow-escapes, players see the real frame count climb live).
    - **Chained strings & early follow-ups:**
      - If `A` chains directly into the next hit of a string (without returning to neutral), the new move updates Startup/Breakdown/Hit Level and resets `contact_seen` for the new hit; the previous hit's instant preview remains visible until the next hit connects or finishes.
      - If `A` recovers first (`+N` counting) and starts a follow-up attack *before* `B` recovers (e.g., pressing a follow-up 2 frames into a `+28` critical stun), do **not** overwrite the prior hit's advantage with `+2`: keep the prior hit's preview/latched advantage intact while showing the new follow-up's startup until the follow-up resolves.
  - When **both** sides return to actionable after a contact exchange: finalize and latch `advantage = running_adv` (`has_advantage = true`) so it stays readable on screen until the next contact exchange begins.
  - Track `frames_since_update` for subtle idle dimming after ~3 seconds of neutral without vanishing.

### 5.3 Sim-Tick Tap & Thread Safety (`src/doa4_frame_data_runtime.h/.cpp` + `src/doa4_doa2u_hooks.cpp`)

- **Runtime Bridge (`doa4::frame_data::runtime`):**
  - `SetMode(DisplayMode mode)`: sets atomic `g_mode_` (`std::memory_order_relaxed`); if transitioning to `kOff`, clears snapshot and rollback ring.
  - `GetMode()`: returns current `DisplayMode`.
  - **Rollback-Aware Checkpointing (both `rpo` and `np_session`):**
    - Expose tiny read-only getters in `src/net/np_session.h/.cpp` (`np::RollbackResimActive()` and `np::CurrentRollbackFrame()`, mirroring `rpo::rollback::ResimActive()` and `rpo::rollback::CurrentCutKey()`).
    - `Tracker` maintains a fixed 32-entry host-side ring buffer of `{int64_t frame_key, TrackerState state}` (~16 KB total, zero heap allocations).
    - In `OnSimFrame(uint8_t* base)`:
      - Fast-path exit when `g_mode_.load(relaxed) == kOff` (single relaxed atomic load).
      - Query the active rollback frame key (`frame_key >= 0` when `rpo` or `np` rollback is active; `-1` offline/lockstep) and `is_resim` (`rpo::rollback::ResimActive() || np::RollbackResimActive()`).
      - When `frame_key >= 0` and `frame_key <= last_frame_key_`, automatically restore the checkpoint saved before `frame_key` (i.e. `frame_key - 1`) before stepping `frame_key`. Save the pre-step/post-step state at `frame_key` into the 32-entry ring.
      - Build a read-only `GuestBytes` view over `base`, call `ReadRawTick`, and advance `Tracker` even during resimulation so post-rollback contact/block/hit transitions are 100% exact.
      - Only publish `HudSnapshot` under the lightweight `std::mutex` when `!is_resim` (preventing visual flicker during resim passes).
  - `ReadSnapshot()`: called by `FrameDataOverlayDialog::OnDraw` on the UI thread; locks mutex, copies `HudSnapshot`, returns immediately.
- **Zero-Write Guarantee:** `OnSimFrame` only reads guest RAM through `const uint8_t*` / `GuestBytes` (with `write = nullptr`). It never writes a single byte to guest RAM or `PPCContext`.

### 5.4 Tekken 8-Style ImGui Overlay (`src/doa4_frame_data_overlay.h/.cpp`)

- Inherits `doa4::ui::ImGuiDialog` (exact same lifecycle as `HitboxOverlayDialog`, attached/detached via `ManagedDialog<doa4::FrameDataOverlayDialog>` in `DeadOrAlive4App`).
- Uses `ImGui::GetBackgroundDrawList()` clipped to the centered 16:9 / 4:3 HUD rect (`hitboxes::ComputeLetterboxedViewport(io.DisplaySize.x, io.DisplaySize.y, snap.aspect)` when ultrawide is active or `present_letterbox` is true, matching DOA4's own centered 16:9 HUD and `doa4_chat_overlay`) so it aligns with DOA4's lifebars on 4:3, 16:9, 21:9, and 32:9 displays without ever stealing mouse or gamepad focus.
- Scales sizes/padding proportionally to `rect.height / 720.0f` (clamped cleanly for small/4K windows) so proportions stay consistent at 720p, 1080p, 1440p, and 4K.
- **Color Palette (Tekken 8-inspired):**
  - Panel background: translucent dark slate `IM_COL32(14, 18, 26, 210)` with crisp subtle border `IM_COL32(255, 255, 255, 45)` and thin top/side accent bar colored by frame advantage state.
  - **Plus (`> 0`):** Tekken Blue pill/text (`IM_COL32(36, 130, 235, 230)` badge / `IM_COL32(110, 195, 255, 255)` text).
  - **Safe Minus (`-1` to `-4`):** Warm Amber/Light Red (`IM_COL32(195, 70, 55, 220)` badge / `IM_COL32(255, 160, 140, 255)` text).
  - **Punishable Minus (`<= -5` throw-punishable, `<= -9` jab-punishable):** Bright Tekken Red (`IM_COL32(220, 38, 48, 245)` badge / `IM_COL32(255, 235, 235, 255)` bold text).
  - **Neutral (`0` / `--`):** Neutral Slate/White (`IM_COL32(70, 78, 92, 200)` badge / `IM_COL32(235, 240, 245, 255)` text).
  - **Hit Level Pills:** `HIGH` (sky/pink-red), `MID` (gold/amber), `LOW` (cyan/teal), `THROW` (purple), `HOLD` (green).
- **Layout:**
  - Anchored near bottom of `rect` (`~2.5%` margin from bottom in normal matches, automatically lifted to `~11%` from bottom in Sparring / Command Training when `g_fight_GameMode_2` is `9` or `10` so it clears DOA4's native bottom command/move bar; `~2.5%` margin from left/right edges, leaving center-bottom open in Simple mode and putting a compact `DIST` pill in the middle in Detailed mode).
  - **Simple Mode:** Compact single-row pill on bottom-left (P1) and bottom-right (P2):
    `[P1]  i12   [ -5 ]  BLOCK`  /  `[P2]  i10   [ +5 ]  GUARD`
  - **Detailed Mode:** Two structured 3-row panels (P1 left, P2 right) + compact center Distance box (`DIST` / `1.4m`):
    - Row 1: Player tag (`P1` / `P2`), **Startup** (`START 12f`), full breakdown `(12 / 2 / 18)`, and **Hit Level** badge (`HIGH` / `MID` / `LOW` / `THROW` / `HOLD`).
    - Row 2: Large color-coded **Advantage** badge (`+5`, `-7`, `0`), **Outcome** tag (`HIT`, `CH`, `HI-CH`, `BLOCK`, `GUARD`, `STUN`, `THROW`, `HOLD`, `WHIFF`), and **Damage** (`DMG 18` / combo hits if active).
    - Row 3: **State** (`Neutral`, `Startup`, `Active`, `Recovery`, `Blockstun`, `Hitstun`, `Critical Stun`, `Launched`, `Down`, etc.) and **Posture** (`STAND`, `CROUCH`, `AIR`, `DOWN`).

### 5.5 App, Menu & Build Integration

- **Files to add:**
  - `src/doa4_frame_data.h` / `src/doa4_frame_data.cpp` (pure guest reader + hybrid advantage tracker + formatting helpers).
  - `src/doa4_frame_data_runtime.h` / `src/doa4_frame_data_runtime.cpp` (thread-safe bridge between 60 Hz sim tap and UI overlay).
  - `src/doa4_frame_data_overlay.h` / `src/doa4_frame_data_overlay.cpp` (ImGui Simple & Detailed Tekken 8-style HUD renderer).
  - `tests/host/frame_data_host_test.cpp` (and `.bat`/CMake test registration, covering mode parsing, guest RAM big-endian decoding, move-table bounds safety, startup/active/recovery extraction, block/hit/stun/throw/hold/whiff advantage counting, active-frame-late contact, rollback-resim skip, pause freeze, and round reset).
- **Files to modify:**
  - `src/net/np_session.h` / `src/net/np_session.cpp`: expose read-only `np::RollbackResimActive()` and `np::CurrentRollbackFrame()` getters for rollback-safe frame-data checkpointing.
  - `src/doa4_doa2u_hooks.cpp`: call `doa4::frame_data::runtime::OnSimFrame(base)` after `__imp__sub_824F4878(ctx, base)` (outside the `doa2u::Active()` early return).
  - `src/doa4_cvars.cpp`: define `doa4_frame_data`.
  - `src/doa4_hotkeys.h` / `src/doa4_hotkeys.cpp` (+ `tests/host/hotkeys_host_test.cpp`): add `kFrameData` / `bind_doa4_frame_data` (default `"F2"`).
  - `src/doa4_menu.h` / `src/doa4_menu.cpp`: add `set_frame_data` callback and Game tab combo box (`Off` / `Simple` / `Detailed`).
  - `src/dead_or_alive_4_app.h`: add `frame_data_overlay_`, `SetFrameDataMode`, `CycleFrameDataMode`, startup attach when `doa4_frame_data != "off"`, hotkey bind `bind_doa4_frame_data` (default `kF2`), and cleanup on shutdown.
  - `CMakeLists.txt`: add the 3 new `.cpp` files to `DEADORALIVE4_HOST_SOURCES` and register `frame_data_host_test` in host tests.

## 6. Decisions Made by Designer vs. Left to Builder

- **Designer calls (documented above for review):**
  - Default hotkey is **F2** (only free F-key; F1, F3–F12 are all assigned).
  - Punishable-minus red emphasis thresholds follow DOA4 frame rules (`<= -5` throw-punishable, `<= -9` jab-punishable) rather than Tekken 8's `-10` threshold.
  - Rollback safety uses a 32-entry host-side `Tracker` checkpoint ring keyed by rollback frame across both DOA ONLINE (`rpo`) and Private Match Netplay (`np_session`), rewinding and re-stepping resimulated frames while suppressing UI publication until live frames so post-rollback readouts stay 100% exact.
  - Whiffs display `--` for frame advantage (matching Tekken 8); block (`MoveAttackRow +0x27`) and standard/counter hit (`MoveAttackRow +0x28`, `+3` CH bonus) show instant table-backed advantage previews corroborated and refined by the 60 Hz live actionability counter; early combo follow-ups preserve the prior hit's advantage rather than overwriting it with the short cancel gap.
  - On 21:9 / 32:9 ultrawide displays, panels anchor inside the centered 16:9 HUD rect (matching DOA4's own HUD and `doa4_chat_overlay`).
  - In Sparring / Command Training (`g_fight_GameMode_2` == `9` or `10`), panels automatically lift above DOA4's native bottom command bar (`~11%` from bottom vs `~2.5%` in normal matches).
- **Left to builder:**
  - Exact pixel dimensions, font scaling constants, and corner radii of the Simple and Detailed ImGui panels.
  - Exact idle-dimming duration (if any) and subtle transition polish.
  - Verification of Sparring/Command Training's exact `g_fight_Phase` values and live validation of the `MoveAttackRow +0x27` / `+0x28` formulas against real DOA4 moves.
