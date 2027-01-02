# Online Unlocked Frame Rate (120 / 240 / Unlocked FPS in DOA ONLINE) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Enable per-peer 120 / 240 / Unlocked FPS for both fighters and spectators in DOA ONLINE with zero-stall D3D12/Vulkan rollback drain/discard safety, exact-frame spectator discontinuity stand-down, updated Graphics menu copy, and verified bit-exact 60 Hz cross-framerate play.

**Architecture:** Unlocked FPS is purely GPU-side presentation extrapolation while the guest simulation stays locked at 60 Hz. On `rexglue-sdk`, we add a mid-frame atomic discontinuity marker (`MarkSceneDiscontinuity`), a `HoldMachine::AbortKeptTick` state transition, `CommandProcessor::IsDraining()`, and zero-stall rollback drain/discard handling in both D3D12 and Vulkan so rollbacks never flash stale predicted frames, stall on GPU pass fences, leak allocators, or falsely penalize `BudgetGuard`. On `doa4-recomp`, we lift the `retail_online` block in `SceneAllowsUnlocked`, gate on the online pause/quit overlay (`0x83033A7B`), trigger exact-frame spectator discontinuities across packet jumps and ring recovery skips, update Graphics menu copy, and verify with host tests plus local 2P/3P online matches.

**Tech Stack:** C++20/C++23, CMake + Ninja + Clang/MSVC, D3D12, Vulkan, Windows/POSIX host test runners (`run_unlocked_test.bat`, `tools/run_host_tests.py`), local online harness (`tools/rp_pair.py`, `tools/rp_compare.py`).

**Spec:** `docs/superpowers/specs/2026-12-28-online-unlocked-fps-design.md`

## Global Constraints

- **60 Hz determinism:** Unlocked FPS must never mutate guest RAM, guest clocks, RNG, or input rings. `unlocked_frame_rate` stays classified `"present"` (never carried online).
- **Zero-cost at 60 FPS:** All new SDK hooks must remain gated behind `unlocked::Enabled()` (or `ActiveRate() != 60` on the game side) so rate-60 runs exit with `unlocked: rate=60 hooks 0 allocations 0`.
- **Zero-stall rollback drain:** Neither D3D12 nor Vulkan may wait synchronously on GPU pass/present fences inside rollback `DrainGpu()` / `AwaitHostQueueIdle()` or during `IsDraining()` swaps/submissions.
- **Multi-backend parity:** Both D3D12 and Vulkan must implement the drain/discard guards and zero-stall `OnDrainGpu`.
- **Non-rollback / POSIX builds:** `doa4-recomp` changes must compile both with and without `DOA4_ROLLBACK` defined.
- **Pure-header testability:** `doa4_unlocked_fps.h`, `rpo_match.h/.cpp`, `scene.h`, and `reclaim.h` remain pure C++ without Windows/GPU headers.
- **Worktrees & branches:**
  - Game worktree: `C:\Users\fsop1\doa4\wt-online-unlocked-fps` (branch `feat/0.4.49-online-unlocked-fps`, based off `0.4.49` `359daabf`).
  - SDK worktree: `C:\Users\fsop1\doa4\sdk-online-unlocked-fps` (branch `feat/0.4.49-online-unlocked-fps-sdk`, based off `0.4.48-sdk` `cb548b42`).

## Review Focus

- **Mid-frame discontinuity sticky bit across rapid frame writes:** `MarkSceneDiscontinuity()` called after `SetSceneAllows(true, F)` must cause `SceneGate` to return `false` on frame `F` even if frame `F+1` calls `SetSceneAllows(true, F+1)` before the GPU reads, without breaking frame-stamp monotonicity — pinned in Task 1 (`unlocked_host_test.cpp`).
- **Aborted kept tick reclaim safety & leak freedom:** Calling `HoldMachine::AbortKeptTick()` on an open kept tick must block `HoldReclaim` (`true`) and keep `ForceRelease` (`false`) until `EndIfComplete` observes fence completion, then trigger exactly one forced release (`ForceRelease == true`) so VRAM never leaks across repeated rollbacks — pinned in Task 1 (`unlocked_host_test.cpp`).
- **Spectator `uint32_t` wraparound and `+4` mid-chunk skips:** Consecutive playback `0xFFFFFFFF -> 0` must not false-trigger a discontinuity; `0xFFFFFFFF -> 1`, backward jumps, retail `+4` `sub_frame` resets, and retail `+5` wipes must trigger; switching `stream_key` or leaving state `5` must reset cleanly — pinned in Task 5 (`rpo_match_host_test.cpp`).
- **Online fight state matrix:** With `retail_online = 1`, `SceneAllowsUnlocked` must allow active live rounds while still returning `false` for `pause_menu != 0`, `pause_flag != 0` (netcode stall), `time_scale < 0.99` / `NaN`, `fight_phase` 1/4, `replay_flag != 0`, and `freecam_active` — pinned in Task 4 (`graphics_host_test.cpp`).
- **Real cross-framerate rollback & spectator E2E:** Mixed 120/240 FPS vs 60 FPS under `60,10,2` rollback and 3P (60 vs 120 + 240 spectator) must produce bit-exact `rp_fight_hash.txt` (`dropped == 0`, `load_refused == 0`, `kind3_miss == 0`), `unlocked: rate=60 hooks 0 allocations 0` on the 60 FPS peer, and `made > 0, presented > 0` on the 120/240 FPS peers and spectator — pinned in Task 7.

---

### Task 1: SDK Platform-Neutral Helpers & Companion Worktree Setup

**Files:**
- Workspace: create `C:\Users\fsop1\doa4\sdk-online-unlocked-fps` from `0.4.48-sdk` (`cb548b42`) on branch `feat/0.4.49-online-unlocked-fps-sdk` (ensure `thirdparty/` is populated via submodules or junctions matching `sdk-0447`).
- Modify: `sdk-online-unlocked-fps/include/rex/gpu/unlocked/scene.h:46-95`
- Modify: `sdk-online-unlocked-fps/src/gpu/unlocked_scene.cpp:60-71`
- Modify: `sdk-online-unlocked-fps/include/rex/gpu/unlocked/reclaim.h:70-90`
- Modify: `sdk-online-unlocked-fps/src/gpu/xenos/command_processor.h:165-171`
- Test: `sdk-online-unlocked-fps/tests/host/unlocked_host_test.cpp:1058-1420`

**Interfaces:**
- Produces:
  - `constexpr uint64_t rex::gpu::unlocked::SceneMarkDiscontinuity(uint64_t word)` in `include/rex/gpu/unlocked/scene.h`
  - `REX_GPU_UNLOCKED_API void rex::gpu::unlocked::MarkSceneDiscontinuity()` in `include/rex/gpu/unlocked/scene.h` and `src/gpu/unlocked_scene.cpp`
  - `void rex::gpu::unlocked::HoldMachine::AbortKeptTick()` in `include/rex/gpu/unlocked/reclaim.h`
  - `bool rex::gpu::xenos::CommandProcessor::IsDraining() const` in `src/gpu/xenos/command_processor.h`

- [ ] **Step 1: Create companion SDK worktree off `0.4.48-sdk` (`cb548b42`)**

Run `git -C C:\Users\fsop1\doa4\rexglue-sdk worktree add C:\Users\fsop1\doa4\sdk-online-unlocked-fps -b feat/0.4.49-online-unlocked-fps-sdk cb548b42` and verify `thirdparty/` submodules are populated (initializing or linking from `sdk-0447\thirdparty` if empty so CMake builds offline cleanly). Verify baseline host tests pass: `cmd /c C:\Users\fsop1\doa4\sdk-online-unlocked-fps\tests\host\run_unlocked_test.bat`.

- [ ] **Step 2: Write failing unit tests in `tests/host/unlocked_host_test.cpp`**

In `TestSceneGate()`, add assertions covering `SceneMarkDiscontinuity`:
```cpp
{
  uint64_t w = PackScene(true, 10);
  uint64_t prev = w;  // swap 10 allowed
  w = SceneWrite(w, true, 11);
  w = SceneMarkDiscontinuity(w);  // mid-frame discontinuity on frame 11
  CHECK(!SceneAllows(w));
  CHECK((SceneReadClear(w) >> 1) == 11u);  // frame stamp preserved
  // Even if frame 12 writes allows=true before GPU reads, kSceneFalseSeen stays sticky:
  w = SceneWrite(w, true, 12);
  const uint64_t read1 = w;
  w = SceneReadClear(w);
  CHECK(!SceneGate(read1, prev));  // blocked on jump frame
  prev = read1;
  w = SceneWrite(w, true, 13);
  const uint64_t read2 = w;
  w = SceneReadClear(w);
  CHECK(!SceneGate(read2, prev));  // prev carried kSceneFalseSeen
  prev = read2;
  w = SceneWrite(w, true, 14);
  const uint64_t read3 = w;
  CHECK(SceneGate(read3, prev));   // resumes cleanly after two clean reads
}
```
In `TestHoldMachine()`, add assertions covering `HoldMachine::AbortKeptTick()`:
```cpp
{
  HoldMachine m;
  // Open kept tick aborted while its start-save fence is still in flight:
  m.release_once = true;  // e.g. StartKeptTick just ended an earlier hold
  m.AbortKeptTick();
  CHECK(m.pass_hold);
  CHECK(!m.release_once);
  CHECK(!m.ForceRelease());
  CHECK(m.HoldReclaim(false, 0));  // still held while fence incomplete
  CHECK(!m.EndIfComplete([] { return false; }, false, 0));
  CHECK(m.HoldReclaim(false, 0));
  // Fence finishes on a subsequent opening: releases exactly once.
  CHECK(m.EndIfComplete([] { return true; }, false, 0));
  CHECK(!m.pass_hold);
  CHECK(m.ForceRelease());
  CHECK(!m.HoldReclaim(false, 0));  // consumes the one forced release
  CHECK(!m.ForceRelease());
}
```

- [ ] **Step 3: Run host test to verify it fails**

Run: `cmd /c C:\Users\fsop1\doa4\sdk-online-unlocked-fps\tests\host\run_unlocked_test.bat`
Expected: FAIL (compile error: `SceneMarkDiscontinuity` and `AbortKeptTick` not declared).

- [ ] **Step 4: Implement the four interfaces**

- `include/rex/gpu/unlocked/scene.h`: add `constexpr uint64_t SceneMarkDiscontinuity(uint64_t word) { return word | kSceneFalseSeen; }` and declare `REX_GPU_UNLOCKED_API void MarkSceneDiscontinuity();`.
- `src/gpu/unlocked_scene.cpp`: define `void MarkSceneDiscontinuity() { g_scene.fetch_or(kSceneFalseSeen, std::memory_order_relaxed); }`.
- `include/rex/gpu/unlocked/reclaim.h`: add `void AbortKeptTick() { pass_hold = true; release_once = false; }` on `HoldMachine`.
- `src/gpu/xenos/command_processor.h`: add `bool IsDraining() const { return drain_release_wait_.load(std::memory_order_acquire) != 0; }` right after `EndDrainReleaseWait()`.

- [ ] **Step 5: Run host test to verify it passes**

Run: `cmd /c C:\Users\fsop1\doa4\sdk-online-unlocked-fps\tests\host\run_unlocked_test.bat`
Expected: PASS (exit 0, all checks pass).

- [ ] **Step 6: Commit in `sdk-online-unlocked-fps`**

Commit `include/rex/gpu/unlocked/scene.h`, `src/gpu/unlocked_scene.cpp`, `include/rex/gpu/unlocked/reclaim.h`, `src/gpu/xenos/command_processor.h`, `tests/host/unlocked_host_test.cpp` with message: `feat(unlocked): add MarkSceneDiscontinuity, HoldMachine::AbortKeptTick, and CommandProcessor::IsDraining`.

---

### Task 2: Zero-Stall D3D12 Rollback Drain & Discard Handling (SDK)

**Files:**
- Modify: `sdk-online-unlocked-fps/src/gpu/xenos/d3d12/unlocked_frames.h:83-141`
- Modify: `sdk-online-unlocked-fps/src/gpu/xenos/d3d12/unlocked_frames.cpp:4396-4635, 4766-4810`
- Modify: `sdk-online-unlocked-fps/src/gpu/xenos/d3d12/command_processor.h:377-397`
- Modify: `sdk-online-unlocked-fps/src/gpu/xenos/d3d12/command_processor.cpp:2182-2228, 3290-3295`

**Interfaces:**
- Consumes: `CommandProcessor::IsDraining()`, `CommandProcessor::IsDiscardingFrame()`, `HoldMachine::AbortKeptTick()` (Task 1).
- Produces:
  - `Context::draining` (`bool = false`) in `d3d12/unlocked_frames.h`
  - `void rex::gpu::d3d12::unlocked::OnBeginSubmission(D3D12CommandProcessor& cp, bool skip_tick = false)`
  - `void rex::gpu::d3d12::unlocked::OnDrainGpu(D3D12CommandProcessor& cp)`

- [ ] **Step 1: Update `src/gpu/xenos/d3d12/unlocked_frames.h`**

Add `bool draining = false;` to `struct Context`, add default parameter `bool skip_tick = false` to `OnBeginSubmission`, and declare `void OnDrainGpu(D3D12CommandProcessor& cp);`.

- [ ] **Step 2: Implement zero-stall drain/discard logic in `src/gpu/xenos/d3d12/unlocked_frames.cpp`**

Add a local helper `InvalidateRollbackState(UnitState& s)` that clears `s.caps[*].swap = UINT32_MAX`, `s.partners_swap[0..1] = UINT32_MAX`, `s.start_swap = UINT32_MAX`, `s.carry_ranges_swap[0..1] = UINT32_MAX`, `s.carry_tex_swap[0..1] = UINT32_MAX`, `s.prev_cleared_swap = UINT32_MAX`, `s.prev_cleared_rts.clear()`, `s.released_pending.clear()`, `s.scene_prev = neutral::kSceneWordDefault`, `s.in_fight = false`, `neutral::SetStoodDown(true)` (leaving `s.scene_span` untouched).
- In `OnSwapEntry(D3D12CommandProcessor& cp)`: pass `!cp.IsDraining()` into `ClearPendingPresents(!cp.IsDraining())` so a draining swap never charges `BudgetGuard`.
- In `MakePredicted(const Context& ctx, float t)`: gate `const bool gate = !ctx.draining && neutral::SceneGate(now, s.scene_prev);`. Keep `CloseTick(swap, fence_value)` intact; right after `CloseTick`, if `ctx.draining` is true, call `InvalidateRollbackState(s)` (clearing any `CarryTick` written by `CloseTick` and ensuring `s.scene_prev = kSceneWordDefault`).
- In `OnBeginSubmission(D3D12CommandProcessor& cp, bool skip_tick)`: keep `s.cp = &cp`, `s.openings.BeginOpening()`, and `s.hold.EndIfComplete(...)`; when `skip_tick` is true, skip `DrainDuePresents(cp)` and skip `StartTick(cp)`.
- Define `void OnDrainGpu(D3D12CommandProcessor& cp)` (strictly zero-stall — never call `WaitPass`):
  - If `!Enabled() || g_finished`, return. Call `CountHook();`.
  - Call `ClearPendingPresents(false);`.
  - If `s.tick_kept`: transfer `s.obj.marks.last_signal` into `s.pass_fence = std::max(s.pass_fence, s.obj.marks.last_signal)`, preserve earliest non-zero `s.pass_first_frame` from `s.tick.first_frame`, call `s.hold.AbortKeptTick()`, and `ResetTick(s.tick, s.closed_through, 0)`.
  - Set `s.tick_started = false; s.tick_kept = false;` and call `InvalidateRollbackState(s);`.

- [ ] **Step 3: Wire D3D12CommandProcessor call sites (`command_processor.h` & `command_processor.cpp`)**

- Move `D3D12CommandProcessor::AwaitHostQueueIdle()` body from `command_processor.h` into `command_processor.cpp` (declaration `bool AwaitHostQueueIdle() override;` in header) and add `if (unlocked::Enabled()) unlocked::OnDrainGpu(*this);` at the top before `kForceHostQueueDrain`.
- In `D3D12CommandProcessor::OnSubmitSnapshotFrameBoundary(u32 swap_ordinal, bool discarded)`: add `if (discarded && unlocked::Enabled()) unlocked::OnDrainGpu(*this);` at the top.
- In `D3D12CommandProcessor::IssueSwap`: pass `IsDraining()` into `unlocked::MakePredicted({this, presenter, refreshed, IsDraining()}, unlocked::PredictT());`.
- In `D3D12CommandProcessor::BeginSubmission`: pass `IsDiscardingFrame() || IsDraining()` into `unlocked::OnBeginSubmission(*this, IsDiscardingFrame() || IsDraining());`.

- [ ] **Step 4: Commit in `sdk-online-unlocked-fps`**

Commit the four D3D12 files with message: `fix(gpu/d3d12): add zero-stall unlocked OnDrainGpu and drain/discard guards for rollback`. (Compilation verified in Task 7 when building against `sdk-online-unlocked-fps`.)

---

### Task 3: Zero-Stall Vulkan Rollback Drain & Discard Parity (SDK)

**Files:**
- Modify: `sdk-online-unlocked-fps/src/gpu/xenos/vulkan/unlocked_frames.h:90-115`
- Modify: `sdk-online-unlocked-fps/src/gpu/xenos/vulkan/unlocked_frames.cpp:4686-4822, 4903-4922, 5336-5349`
- Modify: `sdk-online-unlocked-fps/src/gpu/xenos/vulkan/command_processor.cpp:2830-2840, 5062-5068`

**Interfaces:**
- Consumes: `CommandProcessor::IsDraining()`, `CommandProcessor::IsDiscardingFrame()`, `HoldMachine::AbortKeptTick()` (Task 1).
- Produces:
  - `vulkan::unlocked::Context::draining` (`bool = false`)
  - `void rex::gpu::vulkan::unlocked::OnBeginSubmission(VulkanCommandProcessor& cp, bool skip_tick = false)`
  - Zero-stall `void rex::gpu::vulkan::unlocked::OnDrainGpu(VulkanCommandProcessor& cp)`

- [ ] **Step 1: Update `src/gpu/xenos/vulkan/unlocked_frames.h`**

Add `bool draining = false;` to `struct Context` and add `bool skip_tick = false` to `OnBeginSubmission`.

- [ ] **Step 2: Refactor `vulkan/unlocked_frames.cpp` for zero-stall rollback drain/discard**

Add a local helper `InvalidateRollbackState(UnitState& s)` clearing `ClearStartSaveState(s)`, `ClearCarriedState(s)`, `s.caps[*].swap = UINT32_MAX`, `s.partners_swap[0..1] = UINT32_MAX`, `s.scene_prev = neutral::kSceneWordDefault`, `s.in_fight = false`, `neutral::SetStoodDown(true)` (leaving `s.scene_span` untouched).
- In `OnSwapEntry(VulkanCommandProcessor& cp)`: change `ClearPendingPresents(true)` to `ClearPendingPresents(!cp.IsDraining())`.
- In `MakePredicted(const Context& ctx, float t)`: gate `const bool gate = !ctx.draining && (Latch().force_scene_on ? (swap >= 2u) : neutral::SceneGate(now, s.scene_prev));`. Keep `CloseTick(ctx.cp ? ctx.cp : s.cp, swap)` intact; right after `CloseTick`, if `ctx.draining`, call `InvalidateRollbackState(s)`.
- In `OnBeginSubmission(VulkanCommandProcessor& cp, bool skip_tick)`: keep `s.cp = &cp`, `s.obj.vulkan_device = dev`, `s.openings.BeginOpening()`, `s.hold.EndIfComplete(...)`, and `ReclaimRetiredBuffers(...)`; when `skip_tick` is true, skip `DrainDuePresents(cp)` and skip `StartTick(cp)`.
- Replace `OnDrainGpu(VulkanCommandProcessor& cp)` body with zero-stall cleanup (no `WaitPassFencesAndResetInternal`, no `vkWaitForFences`, no `DestroyPatchedConstDescriptors`):
  - If `!Enabled() || g_finished`, return. Call `CountHook();`.
  - `ClearPendingPresents(false);`
  - If `s.tick_kept`: preserve earliest non-zero `s.pass_first_frame` from `s.tick.first_frame`, call `s.hold.AbortKeptTick()`, and `ResetTick(s.tick, s.closed_through, 0)`.
  - Set `s.tick_started = false; s.tick_kept = false;` and call `InvalidateRollbackState(s);`.

- [ ] **Step 3: Wire `VulkanCommandProcessor` call sites (`vulkan/command_processor.cpp`)**

- In `VulkanCommandProcessor::IssueSwap`: pass `IsDraining()` into `unlocked::MakePredicted({this, presenter, refreshed, IsDraining()}, unlocked::PredictT());`.
- In `VulkanCommandProcessor::BeginSubmission`: pass `IsDiscardingFrame() || IsDraining()` into `unlocked::OnBeginSubmission(*this, IsDiscardingFrame() || IsDraining());`.

- [ ] **Step 4: Commit in `sdk-online-unlocked-fps`**

Commit the three Vulkan files with message: `fix(gpu/vulkan): make unlocked OnDrainGpu zero-stall and add drain/discard guards`.

---

### Task 4: Lift Online Gate & Add Pause-Overlay Gate in `doa4_unlocked_fps.h` (Game)

**Files:**
- Modify: `wt-online-unlocked-fps/src/doa4_unlocked_fps.h:1-61`
- Test: `wt-online-unlocked-fps/tests/host/graphics_host_test.cpp:84-110`

**Interfaces:**
- Produces:
  - `inline constexpr uint32_t doa4::unlocked_fps::kPauseMenuStateAddr = 0x83033A7Bu;`
  - `SceneSample::pause_menu` (`uint8_t = 0`)
  - Updated `SceneAllowsUnlocked(const SceneSample& s)` allowing `retail_online != 0` and returning `false` when `s.pause_menu != 0u`.

- [ ] **Step 1: Write failing unit tests in `tests/host/graphics_host_test.cpp`**

Update `TestFrameRatesAndUnlockedGate()`:
- Flip `{ auto x = s; x.retail_online = 1; CHECK(!SceneAllowsUnlocked(x)); }` to `CHECK(SceneAllowsUnlocked(x));` (online fights and spectators allowed).
- Add tests pinning online state matrix:
  - `{ auto x = s; x.pause_menu = 1; CHECK(!SceneAllowsUnlocked(x)); }`
  - `{ auto x = s; x.retail_online = 1; x.pause_menu = 1; CHECK(!SceneAllowsUnlocked(x)); }`
  - `{ auto x = s; x.retail_online = 1; x.pause_flag = 1; CHECK(!SceneAllowsUnlocked(x)); }` (online netcode stall)
  - `{ auto x = s; x.retail_online = 1; x.time_scale = 0.5f; CHECK(!SceneAllowsUnlocked(x)); }`
  - `{ auto x = s; x.retail_online = 1; x.time_scale = std::nanf(""); CHECK(!SceneAllowsUnlocked(x)); }`
  - `{ auto x = s; x.retail_online = 1; x.fight_phase = 1; CHECK(!SceneAllowsUnlocked(x)); }`
  - `{ auto x = s; x.retail_online = 1; x.fight_phase = 4; CHECK(!SceneAllowsUnlocked(x)); }`
  - `{ auto x = s; x.retail_online = 1; x.replay_flag = 1; CHECK(!SceneAllowsUnlocked(x)); }`
  - `{ auto x = s; x.retail_online = 1; x.freecam_active = true; CHECK(!SceneAllowsUnlocked(x)); }`

- [ ] **Step 2: Run host test to verify it fails**

Run: `python C:\Users\fsop1\doa4\wt-online-unlocked-fps\tools\run_host_tests.py --only graphics`
Expected: FAIL (compile error on `pause_menu` and failure on `retail_online = 1`).

- [ ] **Step 3: Update `src/doa4_unlocked_fps.h`**

- Document `0x83033A7B (u8)` in the header comment and add `inline constexpr uint32_t kPauseMenuStateAddr = 0x83033A7Bu;`.
- Add `uint8_t pause_menu = 0;` to `SceneSample` (keep `retail_online` for diagnostic logging).
- In `SceneAllowsUnlocked`: remove `if (s.retail_online != 0u) return false;`, add `if (s.pause_menu != 0u) return false;`, update the doc comment to state it allows live fights both offline and in DOA ONLINE (fighters and spectators) while standing down on menus, loading, intros/outros, KO slow-motion, pause/stalls, online pause overlay, saved replays, and free camera.

- [ ] **Step 4: Run host test to verify it passes**

Run: `python C:\Users\fsop1\doa4\wt-online-unlocked-fps\tools\run_host_tests.py --only graphics`
Expected: PASS (`graphics: all checks passed`).

- [ ] **Step 5: Commit in `wt-online-unlocked-fps`**

Commit `src/doa4_unlocked_fps.h` and `tests/host/graphics_host_test.cpp` with message: `feat(unlocked): allow DOA ONLINE fights/spectators and gate on pause menu overlay`.

---

### Task 5: Pure Spectator Jump Detection in `rpo_match` (Game)

**Files:**
- Modify: `wt-online-unlocked-fps/src/retail/rpo_match.h:768-783`
- Modify: `wt-online-unlocked-fps/src/retail/rpo_match.cpp:744-784`
- Test: `wt-online-unlocked-fps/tests/host/rpo_match_host_test.cpp:3640-3695`

**Interfaces:**
- Produces:
  - `bool doa4::rpo::match::SpectatorPacketJumped(uint32_t state_before, uint32_t key_before, uint32_t chunk_before, uint32_t sub_before, uint32_t state_after, uint32_t key_after, uint32_t chunk_after, uint32_t sub_after)` in `rpo_match.h` / `rpo_match.cpp`
  - `bool doa4::rpo::match::SpectatorPlayTracker::ObserveStep(uint32_t state, uint32_t stream_key, uint32_t cur_chunk, uint32_t cur_slot_state)` (changed return type from `void` to `bool`: returns `true` iff a non-consecutive chunk jump occurred on active playback for the same `stream_key`).

- [ ] **Step 1: Write failing unit tests in `tests/host/rpo_match_host_test.cpp`**

Add tests for `SpectatorPacketJumped` and `SpectatorPlayTracker::ObserveStep` return value covering:
- `SpectatorPacketJumped`:
  - Normal packet insertion (state 5, same key, same chunk, same sub_frame) -> `false`.
  - Retail `+4` forced mid-chunk skip (chunk `+1`, `sub_frame` changed `3 -> 0`) -> `true`.
  - Retail `+5` ring wipe (`chunk 10 -> 15`, `sub_frame` `2 -> 0`) -> `true`.
  - Same chunk with mutated `sub_frame` -> `true`.
  - `state_before != 5` or `state_after != 5` or `key_before != key_after` -> `false`.
- `SpectatorPlayTracker::ObserveStep` discontinuity return:
  - First observed playing chunk (chunk 10) -> `false`.
  - Same chunk (chunk 10) across 6 sub-frames -> `false`.
  - Normal advance (`10 -> 11`) -> `false`.
  - `uint32_t` wraparound consecutive advance (`0xFFFFFFFFu -> 0u`) -> `false`.
  - `uint32_t` wraparound skip (`0xFFFFFFFFu -> 1u`) -> `true`.
  - Forward skip (`11 -> 13`) -> `true`.
  - Backward jump (`13 -> 12`) -> `true`.
  - Non-playing slot (`cur_slot_state != 2`) -> `false` (does not corrupt `last_chunk_` so resuming after a skip from 13 to 15 still returns `true`).
  - New `stream_key` -> resets cleanly, returns `false`.
  - Leaving `state != 5` then re-entering `state == 5` -> resets cleanly, returns `false`.

- [ ] **Step 2: Run host test to verify it fails**

Run: `python C:\Users\fsop1\doa4\wt-online-unlocked-fps\tools\run_host_tests.py --only rpo_match`
Expected: FAIL (compile error: `SpectatorPacketJumped` undeclared and `ObserveStep` returns `void`).

- [ ] **Step 3: Implement `SpectatorPacketJumped` and `SpectatorPlayTracker::ObserveStep` jump detection**

- In `rpo_match.h` / `rpo_match.cpp`:
  - `SpectatorPacketJumped(...)`: returns `state_before == 5u && state_after == 5u && key_before == key_after && (chunk_after != chunk_before || sub_after != sub_before)`.
  - On `SpectatorPlayTracker`: add `uint32_t last_chunk_ = 0;` (reset in `Reset()` and on new `stream_key`). In `ObserveStep`: when `cur_slot_state == 2u`, compute `const bool jumped = has_played_ && (cur_chunk != last_chunk_) && (cur_chunk != last_chunk_ + 1u);`, update `last_chunk_ = cur_chunk;` (alongside existing `max_played_` / `has_played_`), and return `jumped`. Return `false` on all other paths.

- [ ] **Step 4: Run host test to verify it passes**

Run: `python C:\Users\fsop1\doa4\wt-online-unlocked-fps\tools\run_host_tests.py --only rpo_match`
Expected: PASS.

- [ ] **Step 5: Commit in `wt-online-unlocked-fps`**

Commit `src/retail/rpo_match.h`, `src/retail/rpo_match.cpp`, `tests/host/rpo_match_host_test.cpp` with message: `feat(rpo): detect spectator packet and chunk-skip discontinuities for unlocked FPS`.

---

### Task 6: Wire Online Pause Gate, Exact-Frame Spectator Discontinuity, Menu Copy, and Census (Game)

**Files:**
- Modify: `wt-online-unlocked-fps/src/retail/rpo_match_hooks.h:1-23`
- Modify: `wt-online-unlocked-fps/src/retail/rpo_match_hooks.cpp:65-80, 150-165, 750-803, 1050-1085`
- Modify: `wt-online-unlocked-fps/src/net/np_session.cpp:75-95, 3680-3715`
- Modify: `wt-online-unlocked-fps/src/rollback/announce_sites.txt:954-965`
- Modify: `wt-online-unlocked-fps/src/doa4_menu.cpp:1235-1242, 1478-1485`

**Interfaces:**
- Consumes: `doa4::unlocked_fps::kPauseMenuStateAddr`, `SceneSample::pause_menu` (Task 4); `SpectatorPacketJumped`, `SpectatorPlayTracker::ObserveStep` (Task 5); `rex::gpu::unlocked::ActiveRate()`, `rex::gpu::unlocked::MarkSceneDiscontinuity()` (Task 1).
- Produces: `bool doa4::rpo::match::TakeSpectatorDiscontinuity()` in `src/retail/rpo_match_hooks.h`.

- [ ] **Step 1: Wire spectator discontinuity in `rpo_match_hooks.h` & `rpo_match_hooks.cpp`**

- Include `<rex/gpu/unlocked/scene.h>` in `rpo_match_hooks.cpp`.
- Add `std::atomic<bool> g_spec_discontinuity{false};` in anonymous namespace of `rpo_match_hooks.cpp`.
- Declare `bool TakeSpectatorDiscontinuity();` in `rpo_match_hooks.h` and implement `return g_spec_discontinuity.exchange(false, std::memory_order_acq_rel);` in `rpo_match_hooks.cpp`.
- In `REX_HOOK_RAW(sub_8243ADF8)`: capture `const bool recovered = mt::RecoverSpectatorRing(&r);` and `const bool jumped = g_spec_tracker.ObserveStep(...);` (under `g_spec_mu`). After releasing `g_spec_mu`, if `(recovered || jumped) && rex::gpu::unlocked::ActiveRate() != 60`, call `rex::gpu::unlocked::MarkSceneDiscontinuity();`.
- In `REX_HOOK_RAW(sub_824395E0)`: when `g_in_room.load(std::memory_order_relaxed)` is true, snapshot `(state_before, key_before, chunk_before, sub_before)` from `kSpectatorStream` before `__imp__sub_824395E0(ctx, base)` (only if not early-dropped by `ShouldDropLateRewind`), then after `__imp__sub_824395E0(ctx, base)` read `(state_after, key_after, chunk_after, sub_after)` and if `mt::SpectatorPacketJumped(...)` is true, set `g_spec_discontinuity.store(true, std::memory_order_release);`.
- In `OnFrameTop` when `!in_room`: clear `g_spec_discontinuity.store(false, std::memory_order_relaxed);`.

- [ ] **Step 2: Wire `pause_menu` and `TakeSpectatorDiscontinuity()` in `src/net/np_session.cpp` & update `announce_sites.txt`**

- Include `"../retail/rpo_match_hooks.h"` in `src/net/np_session.cpp` (if not already included).
- Inside `if (rex::gpu::unlocked::ActiveRate() != 60)` in `REX_HOOK_RAW(sub_824F4498)`:
  - Set `ss.pause_menu = base[doa4::unlocked_fps::kPauseMenuStateAddr];`.
  - After `bool allows = doa4::unlocked_fps::SceneAllowsUnlocked(ss);`, add unconditionally (outside `#if defined(DOA4_ROLLBACK)`):
    `if (doa4::rpo::match::TakeSpectatorDiscontinuity()) allows = false;`
  - Update the `[doa4][UF]` instrumented log `sig` bitmask (add `(uint64_t(ss.pause_menu != 0) << 44)`) and format string (`pmenu={}`).
- Add the read entry for `ss.pause_menu = base[doa4::unlocked_fps::kPauseMenuStateAddr];` to `src/rollback/announce_sites.txt` next to lines 954–960.

- [ ] **Step 3: Update Graphics menu copy & width probe in `src/doa4_menu.cpp`**

- Line 1480: `"VSync has no effect at 120+ FPS. Active in offline and online fights."`
- Line 1482: `"Active in offline and online fights; auto-adapts to GPU headroom."`
- Line 1238 (width probe): probe both strings (`"VSync has no effect at 120+ FPS. Active in offline and online fights."` and `"Active in offline and online fights; auto-adapts to GPU headroom."`).

- [ ] **Step 4: Run all relevant host tests**

Run: `python C:\Users\fsop1\doa4\wt-online-unlocked-fps\tools\run_host_tests.py --only graphics rpo_match rpo_rollback np_handoff idle_wait`
Expected: PASS (100% of targeted host tests pass).

- [ ] **Step 5: Commit in `wt-online-unlocked-fps`**

Commit `src/retail/rpo_match_hooks.h`, `src/retail/rpo_match_hooks.cpp`, `src/net/np_session.cpp`, `src/rollback/announce_sites.txt`, `src/doa4_menu.cpp` with message: `feat(online): wire unlocked FPS pause gate, exact-frame spectator discontinuity, and menu copy`.

---

### Task 7: Unified Release Build & End-to-End 2P/3P Online Verification

**Files:**
- Build output: `wt-online-unlocked-fps/out/build/win-amd64-release/dead_or_alive_4.exe` (built with `REXSDK_DIR=C:/Users/fsop1/doa4/sdk-online-unlocked-fps`)
- No permanent repo source changes expected (temporary test userdata/runs stay in `C:\Users\fsop1\doa4\np_runs\uf_online_verify\`).

**Interfaces:**
- Consumes: Tasks 1–6 across `sdk-online-unlocked-fps` and `wt-online-unlocked-fps`.

- [ ] **Step 1: Configure and build unified `dead_or_alive_4.exe`**

Configure `wt-online-unlocked-fps` with `REXSDK_DIR=C:/Users/fsop1/doa4/sdk-online-unlocked-fps` (matching `wt-0448-online-fixes/out/build/win-amd64-release` preset/flags) and build `dead_or_alive_4` (`--parallel 4`).
Expected: Clean Release link of unified rollback `dead_or_alive_4.exe` with zero errors.

- [ ] **Step 2: Run SDK + Game host test suites**

Run:
- `cmd /c C:\Users\fsop1\doa4\sdk-online-unlocked-fps\tests\host\run_unlocked_test.bat`
- `python C:\Users\fsop1\doa4\wt-online-unlocked-fps\tools\run_host_tests.py --only graphics rpo_match rpo_rollback np_handoff idle_wait`
Expected: 100% PASS.

- [ ] **Step 3: 2P Mixed 120 FPS vs 60 FPS online verification (clean & `60,10,2` rollback)**

Prepare temporary per-copy userdata directories where Copy 1's `dead_or_alive_4.toml` sets `unlocked_frame_rate = 120` and Copy 2's sets `unlocked_frame_rate = 60`.
Run `tools/rp_pair.py --rp online --rpo-rollback 1 --server-run-dir <outside_np_runs>` on `room_fight_ko.scn` under:
1. `0,0,0` (clean local link)
2. `--sim-1 60,10,2 --sim-2 60,10,2 --sim-seed 1` (active rollbacks)

Verify:
- `tools/rp_compare.py` verdict == bit-exact match (`dropped == 0`), `load_refused == 0`, `kind3_miss == 0`.
- Under `60,10,2`: `rb-summary` shows `rollbacks > 0`.
- Copy 1 `game.log` exit line shows `unlocked: rate=120`, `fight_ticks > 0`, `made > 0`, `presented > 0` (and zero device removals / spurious step-downs).
- Copy 2 `game.log` exit line shows `unlocked: rate=60 hooks 0 allocations 0`.

- [ ] **Step 4: 2P Mixed 240 FPS vs 60 FPS rollback verification (`60,10,2`)**

Same harness with Copy 1 at `unlocked_frame_rate = 240`, Copy 2 at `unlocked_frame_rate = 60`, `--sim-1 60,10,2 --sim-2 60,10,2 --sim-seed 2`, `DOA4_RPO_ROLLBACK=1`.
Verify:
- `tools/rp_compare.py` verdict == bit-exact match (`dropped == 0`), `load_refused == 0`, `kind3_miss == 0`, `rollbacks > 0`.
- Copy 1 `game.log` exit line shows `unlocked: rate=240`, `fight_ticks > 0`, `made > 0`, `presented > fight_ticks` (confirming multi-pass >120 FPS stays active across rollbacks).
- Copy 2 shows `unlocked: rate=60 hooks 0 allocations 0`.

- [ ] **Step 5: 3P Spectator Mixed Rates verification (60 FPS Fighter vs 120 FPS Fighter + 240 FPS Spectator)**

Run `tools/rp_pair.py --rp online --copies 3 --rpo-rollback 1 --server-run-dir <outside_np_runs>` on `room_3p_rollback.scn` (under `60,10,2`) with Copy 1 = 60 FPS, Copy 2 = 120 FPS, Copy 3 (spectator) = 240 FPS.
Verify:
- Fighters (Copy 1 & Copy 2) match bit-exact in `tools/rp_compare.py` (`dropped == 0`, `load_refused == 0`, `kind3_miss == 0`).
- Copy 1 shows `unlocked: rate=60 hooks 0 allocations 0`.
- Copy 2 shows `unlocked: rate=120`, `fight_ticks > 0`, `made > 0`, `presented > 0`.
- Copy 3 (spectator) shows `unlocked: rate=240`, `fight_ticks > 0`, `made > 0`, `presented > 0`, with zero hangs or crashes.

- [ ] **Step 6: Verify clean git status in both worktrees**

Run `git status` and `git log --oneline` in both `wt-online-unlocked-fps` and `sdk-online-unlocked-fps` to verify all commits are clean, scoped, and leave no stray untracked files.
