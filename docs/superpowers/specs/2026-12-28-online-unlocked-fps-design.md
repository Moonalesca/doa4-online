# Online Unlocked Frame Rate (120 / 240 / Unlocked FPS in DOA ONLINE) — Design Spec

Date: 2026-12-28
Game Base Branch: `0.4.49` (`359daabf`) -> worktree `wt-online-unlocked-fps`, branch `feat/0.4.49-online-unlocked-fps`
SDK Base Branch: `0.4.48-sdk` (`cb548b42`) -> worktree `sdk-online-unlocked-fps`, branch `feat/0.4.49-online-unlocked-fps-sdk`

## 1. Intent & Why

Enable DOA4 Recomp's GPU-extrapolated frame rate modes (`120 FPS`, `240 FPS`, `Unlocked`) inside **DOA ONLINE** matches—for **both fighters and spectators**—while preserving 100% peer independence and bit-exact 60 Hz determinism against peers playing at 60 FPS (or any other local frame rate).

Today, `SceneAllowsUnlocked` in `src/doa4_unlocked_fps.h` unconditionally returns `false` whenever `retail_online != 0` (`0x8310B784`), and the Graphics menu states *"Active in offline fights."* Every peer in a DOA ONLINE room should instead be able to run their own local `unlocked_frame_rate` setting (`60` / `120` / `240` / `0`) without negotiation, wire changes, or affecting any opponent or spectator.

### Goals
1. **Per-peer local unlocked FPS in DOA ONLINE:** Fighters and spectators independently honor their own local `unlocked_frame_rate` setting during active DOA ONLINE fight rounds (rollback and lockstep).
2. **Bit-exact cross-framerate play:** A peer at 120 / 240 / Unlocked FPS plays deterministically against a 60 FPS peer (or mixed 60 / 120 / 240 peers, plus spectators at any rate), producing bit-exact identical `rp_fight_hash.txt` traces and zero extra network packets.
3. **Clean online visual boundaries:**
   - Rollback rewinds/re-simulations stand down prediction cleanly without extrapolating across a teleport, without flashing stale pre-rollback predicted frames, and without falsely penalizing `BudgetGuard` (preventing 240 -> 120 -> 60 FPS step-downs on healthy GPUs).
   - Network stalls stand down automatically via DOA4's own freeze byte (`0x82FCCC3F`).
   - Opening the online pause/quit overlay (`0x83033A7B != 0`) stands down prediction while the overlay is open and resumes immediately when closed.
   - Spectator discontinuities (ring recovery skip, retail `+5` stream wipe/jump, or `+4` forced mid-chunk skip) stand down on the **exact jump frame** so spectators never extrapolate across a multi-frame jump.
4. **Zero-stall D3D12 & Vulkan rollback cleanup & discard safety:** Make rollback `DrainGpu()` and discarded rollback swaps strictly zero-stall on **both** D3D12 and Vulkan (never blocking on GPU pass fences during rollback load, even if `DrainGpu()` catches a swap mid-ring before `BeginGpuDiscard()` is armed), and protect GPU allocator/resource lifetimes when `PrefetchFrameUploads` has already opened a kept tick before rollback.
5. **Clear UI copy & thorough verification:** Update Graphics menu text so it reflects offline and online support, keep host unit tests passing in both repos, and verify real 2P (mixed 120/240 vs 60 FPS under rollback) and 3P (2 fighters + spectator) local online matches.

### Non-Goals & Anti-Goals
- **Not** changing the 60 Hz guest simulation rate, input sampling cadence, or any wire protocol / `d4ro-server` behavior.
- **Not** negotiating or synchronizing `unlocked_frame_rate` across peers; it remains strictly a local presentation setting.
- **Not** enabling unlocked FPS in menus, lobby avatar rooms, character/stage select, round intros/outros, KO slow-motion, saved replays, or Free Camera (all existing scene gates stay intact).
- **Anti-goal:** Never add or leave a synchronous GPU queue/fence stall in rollback `DrainGpu()` / `AwaitHostQueueIdle()` (neither on D3D12 nor on Vulkan)—rollback loads must retain their sub-millisecond CPU-only drain latency.
- **Anti-goal:** Never break the 60 FPS zero-cost contract (`unlocked: rate=60 hooks 0 allocations 0`).

---

## 2. Constraints

- **60 Hz determinism:** Unlocked FPS must never mutate guest RAM, guest clocks, RNG, or input rings. All existing `np_handoff` classification (`unlocked_frame_rate` = `"present"`, never carried online) stays intact.
- **Zero-cost at 60 FPS:** All new SDK hooks must remain gated behind `unlocked::Enabled()` (or `ActiveRate() != 60` on the game side) so rate-60 runs enter zero unlocked hook bodies and perform zero allocations.
- **Multi-backend parity:** Both D3D12 (Windows default) and Vulkan (Windows/Linux) must behave cleanly and zero-stall during rollback GPU drain/discard and normal online play.
- **Non-rollback / POSIX builds:** `doa4-recomp` changes must compile cleanly both with and without `DOA4_ROLLBACK` defined (including POSIX host tests).
- **Pure-header testability:** Game-side gate logic (`doa4_unlocked_fps.h`), spectator jump logic (`rpo_match.h/.cpp`), SDK scene-word discontinuity helper (`scene.h`), and SDK hold-machine state transitions (`reclaim.h`) must stay pure C++20/23 and host-testable without SDK/Windows headers.

---

## 3. Approaches Considered

| Approach | Summary | Trade-offs |
|---|---|---|
| **Approach 1 (Selected):** `doa4-recomp` off `0.4.49` + companion zero-stall D3D12/Vulkan SDK rollback cleanup off `0.4.48-sdk` (`cb548b42`) | Lift `retail_online` gate, add online pause-menu gate & exact-frame spectator discontinuity, update menu copy and tests in `doa4-recomp`; add zero-stall `OnDrainGpu`, drain/discard-aware `OnBeginSubmission` & `MakePredicted`, and `MarkSceneDiscontinuity()` in `rexglue-sdk`. | Touches two companion branches (`doa4-recomp` + `rexglue-sdk`), but eliminates real D3D12 & Vulkan rollback hazards (stale predicted flashes during re-sim, false `BudgetGuard` step-downs from cancelled `s.pending` or drain-time `NoteHoldWait`, `PrefetchFrameUploads` kept-tick allocator hazards, and Vulkan `vkWaitForFences` rollback stalls) with zero added rollback latency. |
| **Approach 2 (Rejected):** `doa4-recomp` only (no SDK changes) | Apply only the `doa4-recomp` gate, spectator discontinuity, and menu copy changes against unmodified `sdk-0447`. | Single-repo change, but on Windows D3D12 rollbacks can flash stale pre-rollback predicted frames, falsely step down `BudgetGuard` (240 -> 120 -> 60), or leave a pre-rollback `PrefetchFrameUploads` kept tick open across discard. |

The user selected **Approach 1** and confirmed that spectators should also get 120 / 240 / Unlocked FPS using their own local settings independently of other peers.

---

## 4. Detailed Design

### 4.1 Game Side (`doa4-recomp`, branch `feat/0.4.49-online-unlocked-fps` off `0.4.49`)

#### A. Scene Gate (`src/doa4_unlocked_fps.h`)
- Add constant:
  ```cpp
  inline constexpr uint32_t kPauseMenuStateAddr = 0x83033A7Bu;
  ```
  (Already verified in `src/doa4_frame_data.h`, `src/doa4_hitboxes.h`, `src/retail/rpo_fight_conn_hud_hooks.cpp`, and `src/retail/rpo_match_hooks.cpp`: `0` during live play, non-zero whenever the in-fight pause/quit menu overlay is open—both offline and online.)
- Add `uint8_t pause_menu = 0;` to `SceneSample`.
- Keep `uint32_t retail_online = 0;` in `SceneSample` for `[doa4][UF]` diagnostic logging (`ronline=...`), but **remove** `if (s.retail_online != 0u) return false;` from `SceneAllowsUnlocked(const SceneSample& s)`.
- *(Design call)* Add `if (s.pause_menu != 0u) return false;` to `SceneAllowsUnlocked`:
  - Offline: opening the pause menu already sets both `0x82FCCC3F` and `0x83033A7B`, so offline behavior is unchanged.
  - Online (fighters and spectators): DOA4 keeps `0x82FCCC3F == 0` when the online pause/quit overlay opens (the match continues behind it); gating on `pause_menu != 0u` stands down unlocked FPS cleanly while that overlay is on screen and resumes immediately on close.
- All other gates remain unchanged:
  - `!s.freecam_active`
  - `s.scene_state == kSceneFight` (`4`)
  - `s.fight_state == kFightStateRound` (`2`)
  - `s.fight_phase == kFightPhaseActiveA || s.fight_phase == kFightPhaseActiveB` (`2` or `3`)
  - `s.pause_flag == 0u` (`0x82FCCC3F`: automatically `1` during offline pause, online netcode stalls, tick `< 10`, and time-scale freeze frames)
  - `s.replay_flag == 0u` (`0x83036A30`: saved replays / Story RTM cutscenes; `0` during live online fights and online spectating)
  - `s.time_scale >= 0.99f` (`0x830B8CBC`: KO slow-motion stands down cleanly)

#### B. Exact-Frame Spectator Discontinuity (`src/retail/rpo_match.h`, `rpo_match.cpp`, `rpo_match_hooks.h`, `rpo_match_hooks.cpp`)
*(Design call: handle both packet-arrival jumps in `sub_824395E0` and playback-step skips in `sub_8243ADF8` so stand-down always hits the exact jump frame `F` rather than one frame late.)*

Because the per-frame execution order is `sub_824F4498` (sets scene word) -> `sub_824F31E8` (`sub_8243ADF8` advances spectator playback and renders frame `F`, then `sub_82449EA8`/`sub_824395E0` ingests packets for frame `F+1`) -> `sub_824F4398` (`Present` / `XE_SWAP`):

1. **Packet-arrival jump detection (`REX_HOOK_RAW(sub_824395E0)` — runs in frame `F-1`'s socket read, before frame `F` starts):**
   - When `g_in_room && state == 5`, snapshot `(stream_key, cur_chunk, sub_frame)` before calling `__imp__sub_824395E0`, and read `(state_after, key_after, chunk_after, sub_after)` after.
   - Using a pure helper in `rpo_match.h/.cpp` (e.g., `SpectatorPacketJumped(...)`), detect when retail mutated the active playback cursor (`state_after == 5 && key_after == stream_key && (chunk_after != cur_chunk || sub_after != sub_frame)` — which happens on retail `+5` ring wipes, `+4` forced mid-chunk skips, or rewinds, never on normal packet insertion).
   - When true, set `g_spec_discontinuity.store(true, std::memory_order_release)` so frame `F`'s `sub_824F4498` calls `TakeSpectatorDiscontinuity()` and publishes `SetSceneAllows(false, F)` before frame `F` renders.
2. **Playback-step jump detection (`REX_HOOK_RAW(sub_8243ADF8)` — runs during frame `F` after `sub_824F4498`, before `sub_824F4398` swaps):**
   - Extend `doa4::rpo::match::SpectatorPlayTracker` (pure C++ in `rpo_match.h/.cpp`) to detect any non-consecutive `cur_chunk` transition (`cur_chunk != prev_chunk && cur_chunk != prev_chunk + 1u` for the same `stream_key` while `state == 5 && cur_slot_state == 2`; resets when `state != 5` or `Reset()`).
   - Whenever `RecoverSpectatorRing(&r)` recovers OR `SpectatorPlayTracker` reports a non-consecutive chunk jump on frame `F`, immediately invoke:
     ```cpp
     if (rex::gpu::unlocked::ActiveRate() != 60) {
       rex::gpu::unlocked::MarkSceneDiscontinuity();
     }
     ```
     which atomically sets `kSceneFalseSeen` (bit 63) on frame `F`'s already-published scene word **before** frame `F` reaches `XE_SWAP` -> `MakePredicted`.
3. **Cleanup & Export:**
   - Clear `g_spec_discontinuity` when `!in_room` in `OnFrameTop`.
   - Expose `bool doa4::rpo::match::TakeSpectatorDiscontinuity()` in `src/retail/rpo_match_hooks.h` (`g_spec_discontinuity.exchange(false, std::memory_order_acq_rel)`).

#### C. Frame-Head Wiring (`src/net/np_session.cpp` & `src/rollback/announce_sites.txt`)
- In `REX_HOOK_RAW(sub_824F4498)` inside `if (rex::gpu::unlocked::ActiveRate() != 60)`:
  - Populate `ss.pause_menu = base[doa4::unlocked_fps::kPauseMenuStateAddr];`.
  - Include `ss.pause_menu != 0` in the `[doa4][UF]` instrumented log `sig` bitmask and log `pmenu={}`.
  - Always consume `if (doa4::rpo::match::TakeSpectatorDiscontinuity()) allows = false;` (outside `#if defined(DOA4_ROLLBACK)` so non-rollback builds get it too).
  - Keep the existing `#if defined(DOA4_ROLLBACK)` check:
    `if (doa4::np::TakeRbSceneDiscontinuity() || doa4::rpo::rollback::TakeSceneDiscontinuity()) allows = false;`.
- Add the new read site `ss.pause_menu = base[doa4::unlocked_fps::kPauseMenuStateAddr];` to `src/rollback/announce_sites.txt` alongside lines 954–960.

#### D. Graphics Menu Copy (`src/doa4_menu.cpp`)
- Update lines 1479–1483:
  - When `saved_fps != 60 && present_vsync`: `"VSync has no effect at 120+ FPS. Active in offline and online fights."`
  - When `saved_fps != 60 && !present_vsync`: `"Active in offline and online fights; auto-adapts to GPU headroom."`
- Update the layout-width probe in `src/doa4_menu.cpp` (around line 1238) to measure both updated note strings so the Graphics tab width always fits cleanly.

---

### 4.2 SDK Side (`rexglue-sdk`, branch `feat/0.4.49-online-unlocked-fps-sdk` off `0.4.48-sdk` `cb548b42`)

#### A. Platform-Neutral Helpers (`include/rex/gpu/unlocked/scene.h`, `src/gpu/unlocked_scene.cpp`, `include/rex/gpu/unlocked/reclaim.h`)
1. **Mid-frame discontinuity marker (`scene.h` / `unlocked_scene.cpp`):**
   - Add pure helper `constexpr uint64_t SceneMarkDiscontinuity(uint64_t word) { return word | kSceneFalseSeen; }` in `scene.h`.
   - Export `REX_GPU_UNLOCKED_API void MarkSceneDiscontinuity();` implemented via `g_scene.fetch_or(kSceneFalseSeen, std::memory_order_relaxed);`.
   - Preserves `frame` and `allows` while guaranteeing `SceneAllows(ReadScene()) == false` for the current frame's swap without altering frame stamp monotonicity.
2. **Pure HoldMachine abort transition (`reclaim.h`):**
   - Add:
     ```cpp
     // An open kept tick is aborted before CloseTick (e.g. rollback DrainGpu / discarded swap).
     // Keeps any in-flight GPU work from that tick (such as TakeStartSave) protected until its
     // fence completes, preventing premature release on the current opening.
     void AbortKeptTick() {
       pass_hold = true;
       release_once = false;
     }
     ```
3. **Drain-in-progress query (`include/rex/gpu/xenos/command_processor.h`):**
   - *(Design call)* Expose `bool IsDraining() const { return drain_release_wait_.load(std::memory_order_acquire) != 0; }` on `CommandProcessor`.
   - Reason: `DrainGpu()` sets `drain_release_wait_ = 1` and drains the ring **before** `LoadRpoCut` arms `BeginGpuDiscard()`. While `IsDraining()` is true, `IsDiscardingFrame()` is still `false`; without checking `IsDraining()`, a swap caught in the ring during `DrainGpu()` would enter `MakePredicted` and `PrefetchFrameUploads -> StartTick -> WaitPass`, stalling `DrainGpu()` on the GPU pass fence and falsely charging `BudgetGuard::NoteHoldWait`.

#### B. Zero-Stall D3D12 Rollback Drain & Discard (`src/gpu/xenos/d3d12/unlocked_frames.h`, `unlocked_frames.cpp`, `command_processor.h`, `command_processor.cpp`)
1. **Add `bool draining = false;` to `unlocked::Context`** (populated with `IsDraining()` in `D3D12CommandProcessor::IssueSwap`):
   - Inside `MakePredicted(ctx, t)`: if `ctx.draining` is true, **skip `Pass()`** (submit zero new predicted passes), run the same zero-stall cleanup as `OnDrainGpu` (cancel `s.pending` with `notify_guard=false`, invalidate `s.caps`/`partners_swap`/`start_swap`/`carry_*`/`prev_cleared_*`, set `s.scene_prev = kSceneWordDefault`, `s.in_fight = false`, `SetStoodDown(true)`), and still execute `CloseTick(swap, s.obj.marks.last_signal)` so `s.closed_through` stays synchronized with `SwapsEntered() - 1` and any in-flight start-save fence transfers cleanly into `s.hold`.
2. **Add zero-stall `void OnDrainGpu(D3D12CommandProcessor& cp);`** (**never** calls `WaitPass` or `AwaitAllQueueOperationsCompletion`):
   - Early return if `!Enabled() || g_finished`. Call `CountHook();`.
   - `ClearPendingPresents(/*notify_guard=*/false);` — cancels stale pre-rollback predicted presents without penalizing `BudgetGuard`.
   - If `s.tick_kept`:
     - Transfer any in-flight start-save GPU fence cleanly into `s.hold`:
       - `const uint64_t inflight = s.obj.marks.last_signal;`
       - `if (inflight > s.pass_fence) s.pass_fence = inflight;`
       - Preserve earliest in-flight `pass_first_frame`: if `!s.hold.pass_hold || s.pass_first_frame == 0`, set `s.pass_first_frame = s.tick.first_frame`; else if `s.tick.first_frame != 0 && s.tick.first_frame < s.pass_first_frame`, set `s.pass_first_frame = s.tick.first_frame`.
       - `s.hold.AbortKeptTick();`
       - `ResetTick(s.tick, s.closed_through, 0);`
   - Clear `s.tick_started = false; s.tick_kept = false; s.released_pending.clear();`.
   - Invalidate cross-tick capture & carry state: `s.caps[*].swap = UINT32_MAX`, `s.partners_swap[0..1] = UINT32_MAX`, `s.start_swap = UINT32_MAX`, `s.carry_ranges_swap[0..1] = UINT32_MAX`, `s.carry_tex_swap[0..1] = UINT32_MAX`, `s.prev_cleared_swap = UINT32_MAX`, `s.prev_cleared_rts.clear()`.
   - Clear live fight state while preserving `s.scene_span`: `s.scene_prev = neutral::kSceneWordDefault;`, `s.in_fight = false;`, `neutral::SetStoodDown(true);`.
3. **Wire `OnDrainGpu(*this)` in `D3D12CommandProcessor` (`command_processor.h/.cpp`):**
   - In `OnSubmitSnapshotFrameBoundary(u32 swap_ordinal, bool discarded)`: call `if (discarded && unlocked::Enabled()) unlocked::OnDrainGpu(*this);`.
   - Move `D3D12CommandProcessor::AwaitHostQueueIdle()` definition to `command_processor.cpp` and call `if (unlocked::Enabled()) unlocked::OnDrainGpu(*this);` at the top of `AwaitHostQueueIdle()`.
4. **Guard `OnBeginSubmission(D3D12CommandProcessor& cp, bool skip_tick = false)`:**
   - Pass `IsDiscardingFrame() || IsDraining()` from `D3D12CommandProcessor::BeginSubmission`.
   - Always run `s.cp = &cp`, `s.openings.BeginOpening()`, and `s.hold.EndIfComplete(...)` so an already-finished pre-rollback pass releases its hold immediately.
   - When `skip_tick` is true, skip `DrainDuePresents(cp)` and skip `StartTick(cp)` (so neither rollback `DrainGpu()`'s `PrefetchFrameUploads` nor discarded re-sim frames ever enter `StartTick` -> `WaitPass` / `NoteHoldWait` / `TakeStartSave`).

#### C. Zero-Stall Vulkan Rollback Drain & Discard Parity (`src/gpu/xenos/vulkan/unlocked_frames.h`, `unlocked_frames.cpp`, `command_processor.cpp`)
*(Design call: refactor `Vulkan::unlocked::OnDrainGpu` to be zero-stall like D3D12 rather than blocking on `vkWaitForFences(..., UINT64_MAX)`.)*
1. **Add `bool draining = false;` to `vulkan::unlocked::Context`** (populated with `IsDraining()` in `VulkanCommandProcessor::IssueSwap`):
   - Same draining path in `MakePredicted`: skip `Pass()`, clear `s.pending` (`notify_guard=false`), clear carried/capture/start-save state, reset `s.scene_prev = kSceneWordDefault`, `s.in_fight = false`, `SetStoodDown(true)`, and still call `CloseTick(ctx.cp, swap)` so `s.closed_through` matches `SwapsEntered() - 1`.
2. **Make `Vulkan::unlocked::OnDrainGpu(VulkanCommandProcessor& cp)` zero-stall:**
   - Do **not** call `WaitPassFencesAndResetInternal` (`vkWaitForFences`) or `DestroyPatchedConstDescriptors` during rollback drain/discard (descriptor pools & constant buffers are not destroyed during rollback `DrainGpu()`, and `s.hold` defers buffer/pool reclamation while `pass_fences` remain in flight; `NoteDescriptorPoolReset`, `OnTextureDestroyed`, `pred_const_buf` reallocation, and `AtExit` retain their existing synchronous waits).
   - Instead mirror D3D12:
     - `ClearPendingPresents(/*notify_guard=*/false);`
     - If `s.tick_kept`: preserve earliest non-zero `s.pass_first_frame`, call `s.hold.AbortKeptTick();`, `ResetTick(s.tick, s.closed_through, 0);`.
     - `ClearStartSaveState(s); ClearCarriedState(s);`
     - `s.tick_started = false; s.tick_kept = false;`
     - Invalidate `s.caps[*].swap = UINT32_MAX; s.partners_swap[0..1] = UINT32_MAX;`
     - Set `s.scene_prev = neutral::kSceneWordDefault; s.in_fight = false; neutral::SetStoodDown(true);` (preserving `s.scene_span`).
3. **Guard `Vulkan::unlocked::OnBeginSubmission(VulkanCommandProcessor& cp, bool skip_tick = false)`:**
   - Pass `IsDiscardingFrame() || IsDraining()` from `VulkanCommandProcessor::BeginSubmission`.
   - Keep `s.openings.BeginOpening()`, `s.hold.EndIfComplete(...)`, and `ReclaimRetiredBuffers(...)` active, while skipping `DrainDuePresents(cp)` and `StartTick(cp)` when `skip_tick` is true.

---

## 5. What's Left to the Builder

- Exact helper naming in `rpo_match.h/.cpp` for `SpectatorPacketJumped` and the `SpectatorPlayTracker` jump detection.
- Choosing the cleanest way to configure per-copy `unlocked_frame_rate` in the local `rp_pair.py` verification runs (e.g. per-copy `dead_or_alive_4.toml` in `<userdata-k>` without unnecessary permanent changes to `rp_pair.py`).
- Selecting the exact local scenarios (`room_fight_ko.scn`, `room_3p_rollback.scn`, etc.) and running both D3D12 and (if supported on host) Vulkan verification passes.

---

## 6. Verification Plan

1. **Host Unit Tests (both repos):**
   - `rexglue-sdk`: `tests/host/run_unlocked_test.bat` — test `SceneMarkDiscontinuity` + `SceneGate` interaction, `HoldMachine::AbortKeptTick` (holds until fence complete, never releases prematurely, releases cleanly via `EndIfComplete`).
   - `doa4-recomp`: `python tools/run_host_tests.py --only graphics rpo_match rpo_rollback np_handoff idle_wait` — test `SceneAllowsUnlocked` (online fighter/spectator allowed, `pause_menu != 0` blocked, stall `pause_flag != 0` blocked, slow-mo/intro/outro/replay/freecam blocked) and spectator packet-jump + chunk-jump discontinuity detection (consecutive = false, `+1` normal = false, `+4` mid-chunk skip = true, `+5` wipe = true, ring recovery skip = true, new `stream_key` = false).
2. **Full Unified Release Build:**
   - Build `dead_or_alive_4.exe` in `wt-online-unlocked-fps` against `REXSDK_DIR=C:/Users/fsop1/doa4/sdk-online-unlocked-fps` (`--parallel 4`), zero warnings/errors in touched files.
3. **Real Local Online End-to-End Verification (2P & 3P via `tools/rp_pair.py` + `tools/rp_compare.py`):**
   - **2P Mixed 120 FPS vs 60 FPS (clean + rollback under `60,10,2` network simulation):**
     - Copy 1 at `unlocked_frame_rate = 120`, Copy 2 at `unlocked_frame_rate = 60`, `DOA4_RPO_ROLLBACK=1`.
     - Hard gates: `rp_compare.py` verdict == bit-exact match (`dropped == 0`), `load_refused == 0`, `kind3_miss == 0`, real rollbacks occurred (`rollbacks > 0` under `60,10,2`).
     - Unlocked telemetry: Copy 1 `game.log` shows `unlocked: rate=120`, `fight_ticks > 0`, `made > 0`, `presented > 0`, no spurious `BudgetGuard` step-down; Copy 2 shows `unlocked: rate=60 hooks 0 allocations 0`.
   - **2P Mixed 240 FPS vs 60 FPS (rollback under `60,10,2`):**
     - Copy 1 at `unlocked_frame_rate = 240`, Copy 2 at `unlocked_frame_rate = 60`, `DOA4_RPO_ROLLBACK=1`.
     - Verify bit-exact `rp_fight_hash.txt` match + Copy 1 `presented > fight_ticks` (>120 effective FPS, confirming 240 FPS multi-pass stays active across rollbacks).
   - **3P Spectator Mixed Rates (60 FPS Fighter vs 120 FPS Fighter + 240 FPS Spectator):**
     - Verify bit-exact `rp_fight_hash.txt` between the two fighters AND verify Spectator Copy 3's `game.log` shows `unlocked: rate=240`, `fight_ticks > 0`, `made > 0`, `presented > 0` with zero hangs/crashes.
