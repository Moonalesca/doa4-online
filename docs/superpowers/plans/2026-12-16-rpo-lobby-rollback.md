# DOA ONLINE Lobby Rollback Netcode (Option A) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Port DOA4's rollback netcode into Retail DOA ONLINE lobbies (`rpo_*` + `kNetmatch` + `rpo::Carrier`) in `dead_or_alive_4_rb.exe`, then verify, bugfix, and A/B optimize with automated 2–3 player local test lobbies using a Harness > Graph > Loop structure.

**Architecture:** A pure C++20 rollback state machine (`src/retail/rpo_rollback.h/.cpp`, 2–4 participants, 128-tick 28-byte input rings, prediction, misprediction detection, resend history, time-sync pacing) is wired into `dead_or_alive_4_rb.exe` via `src/retail/rpo_rollback_runtime.h/.cpp`, `src/rollback/rb_driver_glue.cpp`, `src/retail/rpo_match_hooks.cpp`, `src/retail/rpo_delay_hooks.cpp`, `src/retail/rpo_carrier.cpp`, `src/retail/rp_hash.cpp`, `src/net/np_session.cpp`, and `src/net/np_det_middleware.cpp`. Select screens, menus, and non-rollback builds remain untouched lockstep.

**Tech Stack:** C++20 (clang-cl + Ninja + `rexglue-sdk` `sdk-041`), `DOA4_ROLLBACK_TARGET=ON`, Python 3 (`tools/run_host_tests.py`, `tools/rp_pair.py`, `tools/rpo_server.py`, `tools/rp_compare.py`, new `tools/rpo_ab_harness.py`).

**Spec:** [docs/superpowers/specs/2026-12-16-rpo-lobby-rollback-design.md](../specs/2026-12-16-rpo-lobby-rollback-design.md)

## Global Constraints
- Never modify `generated/`; never copy game bytes into the repo.
- Always use `DOA4_RB_ANNOUNCE(addr, len)` before raw guest-RAM writes in rollback-enabled code.
- Gate all RPO rollback runtime logic on `!doa4::np::Online()` (NEVER `!doa4::np::Active()`, because `tools/rp_pair.py` runs `DOA4_NP=record` where `Active() == true` and `Online() == false`).
- Keep `dead_or_alive_4.exe` (non-rollback target) 100% build-clean with zero RPO rollback overhead (`#if defined(DOA4_ROLLBACK)`).
- Always build with `cmake --build ... --parallel 4` (never unbounded Ninja parallelism) to prevent `LLVM ERROR: out of memory`.
- `0xFFB3` `RB_CAP` packets must be strictly `< 21` bytes (`8` bytes) with byte `+2 = 0x52` (`'R' > 26`) for backward compatibility with older lockstep builds.

## Review Focus
1. **Stalled / non-advancing frames:** Calling `rb::ListFrame` twice with the same `MakeCutKey(epoch, T)` causes `HostRing` vs `Driver::ring_` frame mismatch and evicts valid cuts -> pin with `last_saved_cut_key` dedup test in Task 1.
2. **Post-rollback local input & resend history:** Loading `t_mis - 1` rewinds guest `kNetmatch` ring (`0x830C1CFC`) and `kLastSentFrameAt` (`0x830C1CA8`) -> pin with rollback + resend-lookup + future-live-tick local-input injection test in Task 1.
3. **Speculative `rp_fight_hash` KO / match-end rollback:** A speculative KO (`fight_state == 3`) that rolls back must NOT emit a phantom `end` line or orphaned `h` rows -> pin with `DiscardAfter` / `FlushConfirmed` / `match-end` flush test in Task 2.
4. **Backward-compat `0xFFB3` packet on older builds & mixed rooms:** Verify `RB_CAP` length `< 21`, byte `+2 == 0x52`, and `AutoPick` falls back to `RoomAutoDelay` if any fighter lacks rollback capability or when outside fight scene (`base[0x830AD1B2] != 4`) -> pin in Task 3.
5. **Slow-motion KO & `rb_sfx` off-by-one during re-sim:** `sub_824F1360`/`sub_824F0C60` must release on `rpo::rollback::ResimActive()` even when `On(kAudio)` is false, and `FinishRbSfxResim()` must run on the first live frame *after* `resim_target_tick` executes -> pin in Task 5 & live M3 tests.

---

## Task 1 (M1a): Pure `rpo_rollback` Engine + Host Tests

**Files:**
- Create: `src/retail/rpo_rollback.h`
- Create: `src/retail/rpo_rollback.cpp`
- Create: `tests/host/rpo_rollback_host_test.cpp`
- Create: `tests/host/run_rpo_rollback_test.bat`
- Modify: `CMakeLists.txt` (add `src/retail/rpo_rollback.cpp` to `dead_or_alive_4_common` & `dead_or_alive_4_rb_common`)

**Interfaces:**
- Produces: `doa4::rpo::rb_core::RollbackEngine` (`SyncMatch`, `RecordLocalInput`, `GetLocalInput`, `OnRemoteInput`, `CheckRollback`, `BeginResim`, `PrepareTickInputs`, `CompleteResimTick`, `ShouldSaveCut`, `NoteCutSaved`, `NoteLoadRefused`, `ConfirmedTick`, `HasUnconfirmed`, `LocalSentMaxTick`, `ResimActive`, `ResimNextTick`, `ResimTargetTick`, `MakeCutKey`, `Summary`, `TakeMeterDelta`, `ComputeFramePaceUs`, `PackRbCap`, `ParseRbCap`).

- [ ] **Step 1:** Write failing host test `tests/host/rpo_rollback_host_test.cpp` + `tests/host/run_rpo_rollback_test.bat` covering:
  - 2P & 4P match sync/reset, monotonic `epoch >= 1`, `MakeCutKey` uniqueness, `ShouldSaveCut`/`NoteCutSaved` dedup on stalled ticks.
  - Prediction hit (no rollback, `confirmed_tick` advances) vs misprediction (returns `RollbackPlan{load_cut_tick = t_mis - 1, first_resim_tick = t_mis, target_tick = T, depth}`), nested back-to-back misprediction, and `window` cap (`kWaitLockstep` + `window_stalls`).
  - Local 128-tick history survival across rollback (`GetLocalInput` serves resend requests beyond 32 slots and `PrepareTickInputs` populates local + remote slots on live & re-sim ticks).
  - `ComputeFramePaceUs` curve (below 0.5f -> 15500 µs floor; >= 0.5f -> `16667 + min(2000, lround(ahead * 500))` µs; multi-player uses `min_remote_max_frame`).
  - `PackRbCap` / `ParseRbCap` exact 8-byte wire format (`0xFF, 0xB3, 0x52, 1, window, 0, 0, 0`, `< 21` bytes, byte `+2 > 26`).
- [ ] **Step 2:** Run `py -3 -I tools/run_host_tests.py --only rpo_rollback` -> expect compile FAIL (missing `rpo_rollback.h/.cpp`).
- [ ] **Step 3:** Implement `src/retail/rpo_rollback.h` and `src/retail/rpo_rollback.cpp` (pure C++20, zero SDK/Windows). Register in `CMakeLists.txt`.
- [ ] **Step 4:** Run `py -3 -I tools/run_host_tests.py --only rpo_rollback` -> expect PASS with 0 failures (under UBSan + `_MSVC_STL_HARDENING=1`).
- [ ] **Step 5:** Commit Task 1.

---

## Task 2 (M1b): Rollback-Aware Buffering in `rp_hash` + Host Tests

**Files:**
- Modify: `src/retail/rp_hash.h`
- Modify: `src/retail/rp_hash.cpp`
- Modify: `tests/host/rp_hash_host_test.cpp`

**Interfaces:**
- Produces on `doa4::rp::hash::Writer`:
  - `void SetRollbackBuffering(bool enabled);`
  - `void DiscardAfter(uint32_t cut_tick);`
  - `void FlushConfirmed(uint32_t confirmed_tick);`
- Produces free functions in `doa4::rp::hash`:
  - `void SetRollbackBuffering(bool enabled);`
  - `void DiscardAfter(uint32_t cut_tick);`
  - `void FlushConfirmed(uint32_t confirmed_tick);`

- [ ] **Step 1:** Add failing tests to `tests/host/rp_hash_host_test.cpp` verifying:
  - Buffered `OnReseed` overwrites same frame on re-sim, `DiscardAfter(cut_tick)` drops future speculative `h` rows AND cancels a premature speculative `end` line.
  - `FlushConfirmed(confirmed_tick)` emits strictly ascending `h` lines with `mode=... seed=...` and `[doa4][RP] delay` evaluated once on the first flushed row (`dropped=0`), and emits pending `end` only once `<= confirmed_tick`.
  - `match-end` flushes all remaining buffered `h` and `end` lines BEFORE writing `match-end`.
- [ ] **Step 2:** Run `py -3 -I tools/run_host_tests.py --only rp_hash` -> expect FAIL.
- [ ] **Step 3:** Implement rollback buffering in `src/retail/rp_hash.h` and `src/retail/rp_hash.cpp`.
- [ ] **Step 4:** Run `py -3 -I tools/run_host_tests.py --only rp_hash` -> expect PASS.
- [ ] **Step 5:** Commit Task 2.

---

## Task 3 (M1c): `0xFFB3` `RB_CAP` Carrier Routing + `rpo_delay` Fight-Scene AutoPick

**Files:**
- Modify: `src/retail/rpo_carrier.h`
- Modify: `src/retail/rpo_carrier.cpp`
- Modify: `src/retail/rpo_live.h`
- Modify: `src/retail/rpo_live.cpp`
- Modify: `src/retail/rpo_delay.h`
- Modify: `src/retail/rpo_delay.cpp`
- Modify: `src/retail/rpo_delay_hooks.cpp`
- Modify: `tests/host/rpo_carrier_host_test.cpp`
- Modify: `tests/host/rpo_delay_host_test.cpp`

**Interfaces:**
- `CarrierConfig::on_rb_cap`: `std::function<void(uint32_t from, std::span<const uint8_t> payload)>` intercepted in `DeliverGameLocked` on `0xFF, 0xB3` (never enters DOA4's inbound ring).
- `doa4::rpo::live::SendRbCapPacket(uint32_t to_number, std::span<const uint8_t> bytes)` + `doa4::rpo::live::PeerRollbackWindow(uint32_t number) -> uint8_t` + `doa4::rpo::live::BroadcastRbCap(uint8_t window)`.
- `doa4::rpo::delay::PickAutoDelay(uint32_t largest_ping_ms, bool fight_scene, bool all_rollback) -> int` (returns `RollbackDelayFromRtt` iff `fight_scene && all_rollback`, else `RoomAutoDelay`).

- [ ] **Step 1:** Add failing tests in `rpo_carrier_host_test.cpp` (0xFFB3 intercepted via `on_rb_cap`, never enters `RecvForGame`) and `rpo_delay_host_test.cpp` (`PickAutoDelay` returns `RollbackDelayFromRtt` only on `fight_scene && all_rollback`, else `RoomAutoDelay`).
- [ ] **Step 2:** Run `py -3 -I tools/run_host_tests.py --only rpo_carrier rpo_delay` -> expect FAIL.
- [ ] **Step 3:** Implement `on_rb_cap` in `rpo_carrier`, peer capability table + periodic/join broadcast in `rpo_live`, and `PickAutoDelay` wired into `rpo_delay_hooks.cpp` (`base[0x830AD1B2] == 4`).
- [ ] **Step 4:** Run `py -3 -I tools/run_host_tests.py --only rpo_carrier rpo_delay rpo_live_rooms` -> expect PASS.
- [ ] **Step 5:** Commit Task 3.

---

## Task 4 (M2a): `rb_driver_glue` RPO Cut/Load Support

**Files:**
- Modify: `src/rollback/rb_driver.h`
- Modify: `src/rollback/rb_driver_glue.cpp`

**Interfaces:**
- Produces in `doa4::rb`:
  - `bool CanRollbackToRpoCut(int64_t target_cut_key, std::string* why = nullptr);`
  - `RbLoad LoadRpoCut(::PPCContext& ctx, uint8_t* base, int64_t target_cut_key, int64_t current_cut_key, bool discard_gpu, std::string* why = nullptr);`
- Updates `DriverCut` to key cuts by `rpo::rollback::Active() ? rpo::rollback::CurrentCutKey() : (np::Active() ? int64_t(np::CurrentFrame()) : -1)`.

- [ ] **Step 1:** Implement `CanRollbackToRpoCut`, `LoadRpoCut`, and `DriverCut` priority update in `rb_driver.h` and `rb_driver_glue.cpp`.
- [ ] **Step 2:** Run `py -3 -I tools/run_host_tests.py --only rb_driver rb_host_ring rb_rewind` -> expect PASS.
- [ ] **Step 3:** Commit Task 4 (after Task 5 completes the build check, or together with Task 5 once compiled cleanly).

---

## Task 5 (M2b): Runtime Wiring (`rpo_rollback_runtime`, `rpo_match_hooks`, `np_session`, `np_det_middleware`, `rp_pair.py`) & Build Gate

**Files:**
- Create: `src/retail/rpo_rollback_runtime.h`
- Create: `src/retail/rpo_rollback_runtime.cpp`
- Modify: `src/retail/rpo_match_hooks.cpp`
- Modify: `src/net/np_session.cpp`
- Modify: `src/net/np_session.h`
- Modify: `src/net/np_det_middleware.cpp`
- Modify: `src/doa4_cvars.cpp` (or wherever `rpo_match_*` cvars are defined — verify exact file)
- Modify: `tools/rp_pair.py` (add `DOA4_RPO_ROLLBACK`, `DOA4_RPO_ROLLBACK_WINDOW` to `RPO_PASS` and `--rpo-rollback` / `--rpo-rollback-window` CLI flags applied after `server_dir` block)
- Modify: `CMakeLists.txt` (add `src/retail/rpo_rollback_runtime.cpp` to `dead_or_alive_4_rb_common` and stub/guarded in `dead_or_alive_4_common`)

- [ ] **Step 1:** Implement `src/retail/rpo_rollback_runtime.h/.cpp` (`OnFrameHead`, `OnType9Packet`, `OnMatchStepPre`, `OnMatchStepPost`, `ResimActive`, `Active`, `CurrentCutKey`, `TakeCutDone`, `TakeSceneDiscontinuity`, cvars `rpo_rollback` / `rpo_rollback_window` + env overrides `DOA4_RPO_ROLLBACK` / `DOA4_RPO_ROLLBACK_WINDOW`, per-second `rb-meter` & match-end `rb-summary` logs, carrier host-memory drain via `RecvInputForGame`, resend serving from 128-tick history).
- [ ] **Step 2:** Wire hooks in `rpo_match_hooks.cpp`, `np_session.cpp` (`sub_824F4498` ordering + `SetRbSfxState`/`CancelRbPhantomSfx` + `HoldFrameTiming`), and `np_det_middleware.cpp` (`sub_824F1360` + `sub_824F0C60` `ResimActive()` fast-release).
- [ ] **Step 3:** Wire `tools/rp_pair.py` CLI/env options and run `tests/tools/` check if applicable.
- [ ] **Step 4:** Configure & build BOTH `dead_or_alive_4.exe` and `dead_or_alive_4_rb.exe` in `C:\Users\fsop1\doa4\wt-rpo-rollback\out\build\win-amd64-release` with `REXSDK_DIR=C:/Users/fsop1/doa4/sdk-041`, `DOA4_ROLLBACK_TARGET=ON`, `--parallel 4`.
- [ ] **Step 5:** Run full relevant host test suite (`rpo_rollback rp_hash rpo_delay rpo_carrier rpo_match rpo_live_rooms rb_driver rb_sfx rb_owner_table move_guard`).
- [ ] **Step 6:** Commit M2.

---

## Task 6 (M3 & M4): Harness (`tools/rpo_ab_harness.py`) + 2P & 3P Lobby Verification & Bugfix Loop

**Files:**
- Create: `tools/rpo_ab_harness.py`
- Create: `tools/np_scripts/rp/room_3p_rollback.scn` (3-player lobby: 2 fight + 1 spectates)

- [ ] **Step 1:** Write `tools/rpo_ab_harness.py` wrapping `tools/rp_pair.py` + `tools/rp_compare.py`, parsing `rp_fight_hash.txt`, `game.log` (`match-meter`, `rb-meter`, `rb-summary`, `[rb] totals`), and `rpo.log`, enforcing all hard gates and outputting JSON + Markdown A/B tables.
- [ ] **Step 2 (M3 — 2P Gate):** Run `room_match_wait.scn` and `room_fight_ko.scn` under `0,0,0`, `60,10,2`, `120,20,5` with `DOA4_RPO_ROLLBACK=1`. Enter bounded **Bugfix Loop** for any hard-gate failure (root cause -> host test -> minimal fix -> rebuild -> re-verify).
- [ ] **Step 3 (M4 — 3P Spectator Lobby Gate):** Create & run `room_3p_rollback.scn` (`--copies 3`) under `0,0,0` and `60,10,2`. Verify 0 fighter desyncs + smooth spectator stream + clean lobby return. Enter bounded **Bugfix Loop** on any failure.
- [ ] **Step 4:** Commit verified M3/M4 fixes and harness scripts.

---

## Task 7 (M5): A/B Benchmarks (Lockstep vs. Rollback) & Bounded Optimization Loops

- [ ] **Step 1 (A vs B0):** Run identical 2P and 3P lobby matrices (`0,0,0`, `60,10,2`, `120,20,5`) for **Baseline A** (`DOA4_RPO_ROLLBACK=0`, lockstep) and **Rollback B0** (`DOA4_RPO_ROLLBACK=1`, `window=8`). Record full A/B metrics table.
- [ ] **Step 2 (Optimization Loop B1, B2, ...):** Inspect measured bottlenecks from `B0` telemetry (`stalls`, `rollbacks`, `max_depth`, `pred_hit_rate`, `load_us`, `resim_ms`, `ahead_ema`). For each optimization candidate:
  1. Form 1 concrete hypothesis.
  2. Add host test + implement cleanly.
  3. Rebuild (`--parallel 4`) and re-run identical A/B matrix & seeds.
  4. Keep ONLY if measurable improvement with 0 hard-gate regressions; otherwise revert.
- [ ] **Step 3:** Run final verification suite (all host tests + final A/B summary) and report full evidence to user.
