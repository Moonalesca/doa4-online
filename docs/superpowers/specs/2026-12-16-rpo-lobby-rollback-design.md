# DOA ONLINE Lobby Rollback Netcode (Option A) — Design Spec

Date: 2026-12-16
Base Branch: `0.4.35` (`b74874e0`)
Worktree / Branch: `wt-rpo-rollback` / `rpo-rollback`

## 1. Intent & Goals

Replace lockstep fight execution inside Retail DOA ONLINE rooms (`src/retail/rpo_*`) with DOA4's latest rollback netcode (`dead_or_alive_4_rb.exe` savestate driver, GPU-discarded re-simulation, one-shot SFX deduplication, and determinism protections) while keeping DOA ONLINE's lobby UX, matchmaking, carrier transport, and spectator streaming intact.

### Goals
1. **Rollback inside DOA ONLINE fights (2–4 fighting participants):** Eliminate network stalls during active fight rounds (`0x830ACF85 == 2`, `fight_phase >= 2`, no mid-fight async CRI load) across 1v1 and Tag lobby matches with a configurable rollback window (`0..8` frames) and lower rollback auto-delay (`RollbackDelayFromRtt`).
2. **Preserve DOA ONLINE rooms & spectators:** Keep `rpo::Carrier` (direct UDP + relay fallback, zero extra ports, zero `d4ro-server` changes), room roster/migration, character/stage select (lightweight lockstep), and spectator streaming (`0x833F9F00` / `sub_823EACB8`) working seamlessly for 2–16 player lobbies.
3. **100% wire & mixed-peer compatibility:** Reuse DOA4's retail type-9 28-byte input packets and `kBundleMagic` (`0xFFB1`) repeats. A rollback client can play cleanly against a lockstep client in the same room.
4. **Rigorous automated verification & A/B optimization (Harness > Graph > Loop):** Build an automated 2–3 player local lobby harness (`tools/rpo_ab_harness.py` over `tools/rp_pair.py` + `tools/rpo_server.py` + `tools/rp_compare.py`) with bit-exact `rp_fight_hash.txt` desync checking, structured telemetry, bugfix loops, and A/B benchmarks comparing lockstep vs. rollback and subsequent netcode optimizations.

### Non-Goals & Anti-Goals
- **Not** changing `d4ro-server` wire protocol or opening a second UDP socket per match.
- **Not** running rollback during character select, stage select, lobby menus, or mid-fight CRI async stage streaming (those stay lockstep).
- **Not** modifying `generated/` recomp output or breaking `dead_or_alive_4.exe` (non-rollback build compiles all RPO rollback code out cleanly).
- **Anti-goal:** Never crash, hang, or drop a lobby on a savestate refusal; degrade gracefully to lockstep for the remainder of that round and log a diagnostic line.

---

## 2. Approaches Considered

| Approach | Summary | Trade-offs |
|---|---|---|
| **Option A (Selected):** Native RPO Rollback over `rpo::Carrier` + `kNetmatch` | Keep `rpo::Carrier`, `kNetmatch` (`0x830C1CB0`), type-9 28-byte inputs, and spectator streams. Add a pure `rpo_rollback` state machine (2–4 players, 128-tick history, prediction, misprediction detection, time-sync pacing) hooked into `sub_824F4498`, `sub_8242F6E0`, `sub_8242FA90`, and `rb_driver_glue`. | Zero extra ports, zero server changes, 100% wire-compatible with lockstep peers, works for 2–4 player Tag and 3+ player spectator lobbies out of the box, clean same-binary A/B toggle (`DOA4_RPO_ROLLBACK=0|1`). |
| **Option B (Rejected):** Bridge Direct Netplay (`GekkoNet` / `np_session`) into lobbies | Spin up a separate GekkoNet session inside each DOA ONLINE fight on a second UDP transport. | Extra NAT punch/port per match, breaks relay fallback and 3–4 player Tag (GekkoNet wrapper is 2P-only), conflicts with `kNetmatch` and spectator stream ownership. |

---

## 3. Architecture

### 3.1 Pure Rollback State Machine (`src/retail/rpo_rollback.h`, `src/retail/rpo_rollback.cpp`)

Standard C++20 only (zero SDK, zero Windows headers), independently unit-tested by `tests/host/rpo_rollback_host_test.cpp`.

#### Constants & Data Model
- `kMaxParticipants = 4`, `kInputBytes = 28`, `kHistoryTicks = 128` (power-of-two ring indexed by `tick & 127`, decoupling rollback history from DOA4's 32-slot guest `kNetmatch` ring).
- `kMaxWindow = 8`.
- Per-match state resets cleanly whenever `match_id` changes or `kNetmatch.state == 0`:
  - `match_id`, `member_count` (`2..4`), `member_xuids[4]`, `local_index`, `delay` (`1..10`), `window` (`0..8`), `epoch` (monotonic uint32 starting at `1`, incremented on every new match/reset so savestate cut keys never collide across matches or with Direct Netplay's small `np_frame`).
  - Per-participant 128-slot ring of:
    - `real_tick`, `real_bytes[28]`, `has_real`
    - `used_tick`, `used_bytes[28]`, `used_predicted` (exact bytes injected when `tick` was simulated)
    - `last_confirmed_bytes[28]`, `has_last_confirmed`
    - `max_remote_frame` (highest real frame received from participant `p`, used for time-sync pacing)
  - `confirmed_tick`: highest tick `T` where every participant `0..member_count-1` has `has_real` for `T` (and all earlier ticks `<= T` are confirmed).
  - `simulated_tick`: highest tick simulated so far in the current timeline.
  - `local_sent_max_tick`: highest tick for which local input was already stored & transmitted over `rpo::Carrier` (prevents duplicate sends on re-sim and restores `kLastSentFrameAt` after rollback loads).
  - `last_saved_cut_key`: tracks the last `MakeCutKey(epoch, T)` pushed into `rb::Driver` so stalled/non-advancing frames never push duplicate cut keys (avoiding `HostRing` vs `Driver::ring_` frame-mismatch refusals and avoiding evicting valid older cuts from the 10-slot savestate ring).
  - Re-simulation state: `resim_active`, `resim_next_tick`, `resim_target_tick`, `resim_first_frame` (suppresses redundant `ListFrame` cut on the frame immediately following `LoadRpoCut`), `sfx_resim_end_pending` (calls `FinishRbSfxResim()` on the first live frame *after* `resim_target_tick` finishes executing).

#### Core Operations
1. `SyncMatch(match_id, state, member_count, xuids, local_index, delay, window)`:
   - Detects new `match_id` or `state == 0` -> resets per-match rings, increments `epoch`, clears `last_saved_cut_key`, emits completed match summary telemetry.
2. `RecordLocalInput(tick, bytes[28])`:
   - Stores local participant's authoritative input for `tick` in the 128-tick ring (both for injecting on future live/re-sim ticks after rollback wipes the guest's 32-slot ring AND for serving incoming peer resend requests).
   - Updates `local_sent_max_tick = max(local_sent_max_tick, tick)`.
3. `GetLocalInput(tick, out_bytes[28]) -> bool`:
   - Looks up local participant's recorded 28-byte input for `tick` (used both when serving resend requests and when populating `kNetmatch` ring on live/re-sim ticks).
4. `OnRemoteInput(match_id, sender_xuid, tick, bytes[28])`:
   - Ignores wrong `match_id` or unknown/local sender.
   - Stores real 28-byte input in participant `p`'s 128-tick ring (even if `tick <= simulated_tick` — unlike retail `sub_8242FA90`, which drops frames `< tick + 1`).
   - Updates `max_remote_frame[p] = max(max_remote_frame[p], tick)`.
   - If `used_tick == tick && used_predicted`:
     - Exact `memcmp(used_bytes, bytes, 28) == 0` -> `++pred_hits`, marks slot confirmed.
     - Otherwise -> `++pred_misses`, updates `earliest_mispred_tick = min(earliest_mispred_tick, tick)`.
   - Advances `confirmed_tick` monotonically while all participants have `has_real` for `confirmed_tick + 1`.
5. `CheckRollback(current_tick) -> std::optional<RollbackPlan>`:
   - If `earliest_mispred_tick <= current_tick`:
     - Returns `RollbackPlan{load_cut_tick = earliest_mispred_tick - 1, first_resim_tick = earliest_mispred_tick, target_tick = current_tick, depth = current_tick - earliest_mispred_tick + 1}`.
   - Clears `earliest_mispred_tick` only when committed via `BeginResim(plan)` (which also resets `last_saved_cut_key = MakeCutKey(epoch, load_cut_tick)` and clears `used_*` slots `>= first_resim_tick`).
6. `PrepareTickInputs(tick, allow_predict, out_inputs[4][28], out_used_prediction) -> StepDecision`:
   - Always populates ALL `member_count` participants (including the local participant from `GetLocalInput` or neutral if `tick <= delay`, because a prior rollback load rewound guest `kNetmatch` ring slots).
   - Returns `kAdvanceReal` if all participants have `has_real` for `tick`.
   - Returns `kAdvancePredicted` if `allow_predict` is true AND `tick - confirmed_tick <= window`: fills missing remote participants with `last_confirmed_bytes` (or all-zero neutral 28 bytes), records `used_bytes` + `used_predicted = true`.
   - Returns `kWaitLockstep` otherwise (increments `window_stalls` when `allow_predict` was true but blocked by `window`).
7. `MakeCutKey(epoch, tick) -> int64_t`:
   - With `epoch >= 1`: `(int64_t(epoch) << 32) | int64_t(tick)` (strictly positive, never collides across matches or with Direct Netplay's small `np_frame`).
8. `ComputeFramePaceUs(local_tick, min_remote_max_frame, delay, max_rtt_ms, float* ema_ahead) -> int`:
   - Estimates wall-clock frame advantage:
     `raw_ahead = float(int64_t(local_tick) - (int64_t(min_remote_max_frame) - int64_t(delay))) - (float(max_rtt_ms) / 33.333f)`
   - Smooths into `*ema_ahead` (`0.85 * prev + 0.15 * raw_ahead`).
   - Applies the `np_rules.h` `RbTargetFrameUs` pacing curve:
     - `< 0.5f` frames ahead: `15500` µs anti-burst floor (~64.5 fps, never misses 60 Hz vblank).
     - `>= 0.5f` frames ahead: `16667 + min(2000, lround(ahead * 500))` µs (59.1–53.6 fps smooth catch-up).
   - Returns `0` when `min_remote_max_frame == 0` or during re-simulation.

---

### 3.2 Frame Loop, Savestate & Hook Integration (`#if defined(DOA4_ROLLBACK)`)

#### Critical Gating Invariant: `!doa4::np::Online()` (NOT `!doa4::np::Active()`)
`tools/rp_pair.py` launches copies with `DOA4_NP="record"` (scripted pad injection), which sets `doa4::np::Active() == true` while `doa4::np::Online() == false`. Therefore:
- All RPO rollback gates check **`!doa4::np::Online()`** (never `!doa4::np::Active()`).
- During RPO re-simulation frames (and on the frame `OnFrameHead` commits a rollback load), `sub_824F4498` **skips** `doa4::np::OnFrame(ctx, base)` (so `Mode::kRecord` neither advances `s.frame` nor consumes scripted pad lines during re-sim) and **skips** `doa4::rp::OnFrame(base)` (so `rp::hash::OnFrame` and `rpo::match::OnFrameTop` only see live frames, never intermediate re-sim passes).
- `DriverCut` prioritizes `rpo::rollback::Active() ? CurrentCutKey() : (np::Active() ? CurrentFrame() : -1)`.

#### Exact Tick Alignment & Call Order in `sub_824F4498`
In DOA ONLINE, the main loop runs:
1. `sub_824F4498` (frame head hook in `src/net/np_session.cpp`)
2. `sub_824F31E8` (fiber scheduler -> `fight_OnlineSyncTask` `sub_82403CE8` -> `match_StepInputExchange` `sub_8242F6E0` -> fight simulation -> `stream_RecordFightFrame` `sub_823EACB8`)
3. GPU swap / vblank limiter (`sub_824F1360` / `sub_824F0C60`)

At `sub_824F4498`, `kNetmatch.tick` holds `T` (last completed tick), and the upcoming fiber pass will simulate `next_tick = T + 1` (provided `can_step_advance`, i.e., `consumed >= copy_count`). A savestate cut taken at `sub_824F4498` with `cut_key = MakeCutKey(epoch, T)` is the exact pre-execution snapshot for tick `T + 1`.

```
sub_824F4498 (before doa4::rp::OnFrame and doa4::np::OnFrame):
  When !doa4::np::Online() && doa4::rpo::live::InRoom():
    Call doa4::rpo::rollback::OnFrameHead(ctx, base):
      [Path A: resim_active]:
        - g_rb_current_frame = resim_next_tick
        - If !resim_first_frame:
            const int64_t cut_key = MakeCutKey(epoch, resim_next_tick - 1);
            if ((in_round || !has_unconfirmed) && cut_key != last_saved_cut_key):
              rb::ListFrame(ctx, base); last_saved_cut_key = cut_key;
        - resim_first_frame = false
        - If resim_next_tick == resim_target_tick:
            EndGpuDiscard()         // final re-sim frame renders & presents
            sfx_resim_end_pending = true  // FinishRbSfxResim runs AFTER tick T finishes
        - Return kSkipRecordAndRp   // skip doa4::rp::OnFrame, doa4::np::OnFrame, fallback ListFrame

      [Path B: live frame]:
        - If sfx_resim_end_pending:
            FinishRbSfxResim(ctx, base); sfx_resim_end_pending = false;
        - Drain plain type-9 inputs for current match_id directly from Carrier::RecvInputForGame
          into RollbackEngine::OnRemoteInput on HOST memory (zero guest stack / kNetmatch mutation!)
        - If CheckRollback(T) returns plan (load_cut_tick = t_mis - 1):
            - rb::LoadRpoCut(ctx, base, MakeCutKey(epoch, load_cut_tick), MakeCutKey(epoch, T),
                             discard_gpu = (t_mis < T), &why)
            - On kOk:
                - Restore kLastSentFrameAt (0x830C1CA8) = local_sent_max_tick (with DOA4_RB_ANNOUNCE)
                - Discard buffered rp_fight_hash rows with frame > load_cut_tick
                - BeginResim(plan), BeginRbSfxResim(t_mis)
                - Set rpo_scene_discontinuity = true
                - Return kSkipRecordAndRp  // execute tick t_mis immediately from restored state
            - On failure:
                - Log refusal, disable prediction for remainder of current round (lockstep fallback)
        - Flush confirmed rp_fight_hash rows <= confirmed_tick; PruneConfirmed(confirmed_tick) on rb_sfx
        - Update g_rb_sfx_active (true while fight_active || has_unconfirmed || resim_active; clear on transition off)
        - If in_round (fight_state == 2) || !has_unconfirmed:
            const int64_t cut_key = MakeCutKey(epoch, T);
            if (cut_key != last_saved_cut_key):
              rb::ListFrame(ctx, base); last_saved_cut_key = cut_key;
        - Apply time-sync frame-period pacer (ComputeFramePaceUs, live fight frames only)
        - Return kNormalLive (proceed with doa4::rp::OnFrame, doa4::np::OnFrame, skip fallback ListFrame)
```

#### Hooks Touched
1. **`src/rollback/rb_driver_glue.cpp` & `src/rollback/rb_driver.h`:**
   - `DriverCut`: key cuts by `rpo::rollback::Active() ? rpo::rollback::CurrentCutKey() : (np::Active() ? int64_t(np::CurrentFrame()) : -1)`.
   - Add `CanRollbackToRpoCut(int64_t target_cut_key, std::string* why)` and `LoadRpoCut(ctx, base, target_cut_key, current_cut_key, discard_gpu, std::string* why)`:
     - Same checks & restores as `LoadNpFrame` (`SaveOfNpFrame`, `rex::savestate::CanLoad`, `TheHostRing`, `TheClocks`, `device`/`decl`/`d3d` ring1/2, `alpha_trail`, `pause_reset`, `CloseSpeculativeAdxf`, `BeginGpuDiscard`), EXCEPT:
       - `AudioGet` (`done == budget`) is enforced only when `AudioGet` reports lockstep audio is active.
       - Does NOT call `doa4::np::RewindOnlineForLoad` and does NOT arm `TheHold()` (re-sim slow-motion release is gated directly on `rpo::rollback::ResimActive()`, avoiding any `np_frame` vs `kNetmatch.tick` mismatch).
2. **`src/net/np_session.cpp` (`sub_824F4498` & `rb_sfx`):**
   - Run `rpo::rollback::OnFrameHead(ctx, base)` BEFORE `doa4::rp::OnFrame(base)` and `doa4::np::OnFrame(ctx, base)`.
   - On `kSkipRecordAndRp`: skip `doa4::rp::OnFrame`, `doa4::np::OnFrame`, and fallback `ListFrame`, then run `__imp__sub_824F4498` + `HoldFrameTiming`.
   - On `kNormalLive`: run `doa4::rp::OnFrame` and `doa4::np::OnFrame` normally, skip fallback `ListFrame` if RPO already handled the cut, feed `rpo::rollback::TakeSceneDiscontinuity()` into unlocked-fps gate, and call `HoldFrameTiming(base)` post-`__imp__sub_824F4498` when RPO rollback is active.
   - Expose lightweight helpers `SetRbSfxState(bool active, uint32_t frame)` and `CancelRbPhantomSfx(ctx, base, handles)` so `rpo_rollback` reuses the existing `sub_82543A40` hook cleanly.
3. **`src/net/np_det_middleware.cpp` (`sub_824F1360` & `sub_824F0C60`):**
   - Under `#if defined(DOA4_ROLLBACK)`:
     - In `sub_824F1360`: read `g_limiter_n = base[kExtraVblanksWord]` whenever `(On(kAudio) || rpo::rollback::ResimActive()) && IsMainThread()`.
     - In `sub_824F0C60`: when `rpo::rollback::ResimActive()`, immediately release the slow-motion poll loop (return `g_limiter_start + max(word, g_limiter_n)`) and skip the 500 µs idle sleep.
4. **`src/retail/rpo_match_hooks.cpp` (`sub_8242FA90`, `sub_8242F6E0`, `OnFightMainMtReseeded`):**
   - **`sub_8242FA90`:**
     - Before `__imp__sub_8242FA90`: capture incoming remote type-9 data packets (`(raw_frame & 0x80000000) == 0`, `copy_count == 1`) into `RollbackEngine::OnRemoteInput`.
     - For **all** incoming resend requests (`(raw_frame & 0x80000000) != 0 && raw_frame < 0xFFFFFFFCu`): if `RollbackEngine::GetLocalInput(req_frame, buf)` hits in our 128-tick history, construct and transmit the type-9 reply directly (bypassing DOA4's `[tick - 2*delay, tick + delay - 1]` rejection and surviving rollback guest-ring rewinds).
     - Control commands (`0xFFFFFFFC..0xFFFFFFFF`) pass through `__imp__sub_8242FA90` untouched.
   - **`sub_8242F6E0`:**
     - **Re-sim mode (`ResimActive()`):**
       - Bypass `g_pre_send`, `WaitForOthers`, and `g_ticks`/`g_stalls` meter counters.
       - Set `t_skip_pre_sent_store = true` / `t_skip_pre_sent_send = true`.
       - Write ALL `member_count` participants' 28-byte inputs for `resim_next_tick` into `kNetmatch` ring (`0x830C1CFC`) and set all arrival bits in `0x830C5584[resim_next_tick & 0x1F]` (with `DOA4_RB_ANNOUNCE`), run `__imp__sub_8242F6E0`, and advance `resim_next_tick` (exiting re-sim after `resim_target_tick` runs).
     - **Live fight mode (`fight && state == 3 && can_step_advance && end_armed == 0 && copy_count == 1`):**
       - Pre-send local input for `next_tick + delay` (if `next_tick + delay > local_sent_max_tick`), record its 28 bytes via `RecordLocalInput(next_tick + delay, bytes)`, and set `t_skip_pre_sent_store/send = true` around `__imp__sub_8242F6E0`.
       - Compute `allow_predict = (tick_before >= 10) && RollbackPredictionAllowed(fight_state, fight_phase, async_load) && !round_fallback && CanRollbackToRpoCut(MakeCutKey(epoch, confirmed_tick))`.
       - Call `PrepareTickInputs(next_tick, allow_predict, inputs, &used_pred)`:
         - On `kAdvanceReal` or `kAdvancePredicted`: write ALL `member_count` participants' 28-byte inputs (including local!) into `kNetmatch` ring slot `next_tick & 0x1F` + set all arrival bits in `0x830C5584[next_tick & 0x1F]` (with `DOA4_RB_ANNOUNCE`), skip `WaitForOthers`, and let `__imp__sub_8242F6E0` advance with zero stall!
         - On `kWaitLockstep`: fall through to existing event-driven `WaitForOthers` path.
     - **Select screens (`!fight`) / tick 0 (`!can_step_advance`) / `end_armed != 0`:** Unchanged lockstep path!
   - **`OnFightMainMtReseeded`:** Resync `kSceneMt` whenever `in_room && (custom_sync || rpo_rollback_active)` so scene RNG stays deterministic across rollbacks.
5. **Rollback Capability Signaling (`0xFFB3` `RB_CAP`) & `rpo_delay_hooks.cpp`:**
   - Mirror `0xFFB2` (`rpo_ready.h`) in `rpo_carrier.cpp`: add an 8-byte chan 0 control packet `[0xFF, 0xB3, 'R' (0x52), version (1), window (0..8), 0, 0, 0]` intercepted in `DeliverGameLocked` (never enters DOA4's inbound ring on rollback builds).
   - **Backward compatibility with older builds:** Strictly `< 21` bytes (`8` bytes) with byte `+2 = 0x52 > 26` (neither `8` nor `9`, not a valid DOA4 message type `0..26`), so older builds neither increment `nonmember_inputs` in `GameMayTake` nor dispatch in `sub_8242BD10`, and drop it cleanly at `sub_82449EA8`'s `n < 21` guard.
   - Room members running `dead_or_alive_4_rb.exe` with `rpo_rollback` enabled send `RB_CAP` on room join / periodic heartbeat and record peers' advertised rollback windows in `rpo_live`.
   - In `rpo_delay_hooks.cpp` (`sub_824302F8` `AutoPick`): check **fight scene** via `base[doa4::unlocked_fps::kSceneStateAddr] == doa4::unlocked_fps::kSceneFight` (`base[0x830AD1B2] == 4`). When in fight scene AND lead has `rpo_rollback` enabled AND every other participant in `kNetmatch` advertised rollback capability (`window > 0`), `AutoPick` uses `RollbackDelayFromRtt(max_ping)` instead of `RoomAutoDelay(max_ping)`; select screens (`base[0x830AD1B2] != 4`) and mixed lockstep rooms safely keep `RoomAutoDelay`.
6. **`src/retail/rp_hash.h` / `rp_hash.cpp`:**
   - Add rollback-aware buffering to `rp::hash::Writer`:
     - When buffering is enabled, `OnReseed` stores `(frame, Regions, keys, delay, first-candidate data)` in `std::map<uint32_t, PendingH>` (overwriting on re-sim of the same `frame`).
     - `DiscardAfter(uint32_t cut_tick)`: called on rollback load; drops all `PendingH` with `frame > cut_tick` AND cancels any unconfirmed pending `end` line whose trigger tick was `> cut_tick`.
     - `FlushConfirmed(uint32_t confirmed_tick)`: emits `PendingH` rows `<= confirmed_tick` in strictly ascending order (evaluating `first = (h_in_match_ == 0)` at **flush** time, emitting `mode=... seed=...` and logging `[doa4][RP] delay` exactly once), and emits a pending `end` line only once its trigger tick is `<= confirmed_tick`.
     - On `match-end` (`netmatch` clears to `0`), `Writer::OnFrame` flushes all remaining `PendingH` + pending `end` BEFORE writing `match-end` and incrementing `match_`.
     - Guarantees `dropped=0`, strictly ascending `h` lines, zero phantom `end` lines, and clean validation in `tools/rp_compare.py`.
7. **Spectator Streaming (`sub_823EACB8` / `0x833F9F00`):**
   - `0x833F9F00` resides inside savestated guest RAM, so rollback rewinds the stream ring index and chunk sequence cleanly. Re-simulation re-packs corrected records and re-emits updated chunks; existing `sub_824395E0` late-rewind guard + `sub_8243ADF8` stall recovery protect spectators. Explicitly verified in 3-player lobby tests (`M4`).

### 3.3 Configuration & Telemetry
- **Cvars:**
  - `rpo_rollback` (`bool`, default `true` on `DOA4_ROLLBACK`, `false` on plain exe)
  - `rpo_rollback_window` (`int32_t`, default `8`, clamped `0..8`)
- **Env overrides & `rp_pair.py` CLI:**
  - `DOA4_RPO_ROLLBACK=0|1`, `DOA4_RPO_ROLLBACK_WINDOW=0..8`
  - Added to `RPO_PASS` AND explicit CLI options (`--rpo-rollback`, `--rpo-rollback-window`) applied **after** the `if self.server_dir is not None` block in `tools/rp_pair.py` (like `--sim-1` / `--drop-end-acks`) so they work under `--server-run-dir`.
- **Per-second & match-end structured log lines (`game.log`):**
  - `[doa4][RPO] rb-meter match=<id> delay=<d> win=<w> rb=<n> max_d=<d> resim=<f> hit=<h> miss=<m> wstall=<s> ahead=<f> pace_us=<u>`
  - `[doa4][RPO] rb-summary match=<id> ticks=<t> rollbacks=<n> max_depth=<d> resim_frames=<f> pred_hits=<h> pred_misses=<m> window_stalls=<s> load_refused=<r> load_avg_us=<a> load_max_us=<m> resim_avg_ms=<a> resim_max_ms=<m>`

---

## 4. Harness > Graph > Loop Execution & A/B Plan

Following `@0xjmori`'s **Harness > Graph > Loop > Model** architecture:

### Harness (Deterministic Verification & Measurement Shell)
1. **Host Test Gate:** `python tools/run_host_tests.py --only rpo_rollback rp_hash rpo_delay rpo_match rb_driver rb_sfx rb_owner_table move_guard` (100% pass).
2. **Lobby A/B Harness (`tools/rpo_ab_harness.py`):**
   - Orchestrates `tools/rp_pair.py --rp online --server-run-dir <outside_np_runs>` with `dead_or_alive_4_rb.exe` and runs `tools/rp_compare.py` on the resulting `rp_fight_hash.txt` files.
   - Parses `game.log` (`match-meter`, `rb-meter`, `rb-summary`, `[rb] totals`) and `rpo.log` across all copies.
   - Enforces **Hard Gates** on every run:
     - `rp_compare.py` verdict == bit-exact match across fighting copies, `dropped == 0`
     - `load_refused == 0`, `kind3_miss == 0`, `overflow == 0`, zero unlisted XThreads (`Park::kUnlisted == 0`), zero crashes/timeouts
     - In 3P runs: spectator receives chunks continuously with zero permanent freezes and room returns cleanly post-match.
   - Emits machine-readable JSON + Markdown A/B comparison tables.

### Graph (Gated Milestone DAG)
- **M0 (Done):** Commit verified `0.4.35` fixes on `wt-0432`; create `wt-rpo-rollback` from `0.4.35`.
- **M1:** Implement pure `rpo_rollback`, `rp_hash` rollback buffering, `0xFFB3` `RB_CAP` capability packet + `rpo_delay` AutoPick fight-scene detection, and host tests. **Gate:** all host tests pass.
- **M2:** Implement `rb_driver_glue` (`CanRollbackToRpoCut`/`LoadRpoCut`), `np_session` / `np_det_middleware` hooks, `rpo_match_hooks` live+re-sim wiring, `rp_pair.py` pass-through. **Gate:** both `dead_or_alive_4.exe` and `dead_or_alive_4_rb.exe` build cleanly (`--parallel 4`) + host tests pass.
- **M3:** 2P Lobby Correctness Gate (`room_match_wait.scn`, `room_fight_ko.scn`, plus 2P Tag scenario) across `0,0,0`, `60,10,2`, `120,20,5`. **Gate:** all hard gates pass -> run bounded **Bugfix Loop** on any failure.
- **M4:** 3P Lobby + Spectator Gate (`room_3p_rollback.scn`: 3 copies, 2 fighting + 1 spectating, match completes cleanly) across `0,0,0` and `60,10,2`. **Gate:** all hard gates pass -> run bounded **Bugfix Loop** on any failure.
- **M5:** A/B Benchmark & Optimization Loop:
  - Run **Baseline A** (`DOA4_RPO_ROLLBACK=0`, lockstep) vs **Rollback B0** (`DOA4_RPO_ROLLBACK=1`, `window=8`) on identical scenarios/seeds/network profiles.
  - Run bounded **Optimization Loops** (`B1`, `B2`, ...) targeting measured bottlenecks (e.g., frame-advantage pacing tuning, carrier repeat bundling vs rollback depth, analog stick deadzone/quantization to raise `pred_hit_rate`, re-sim latency reduction). Keep only optimizations with measurable A/B improvement and zero regressions.

### Loop (Bounded Inner Iteration)
- **Bugfix Loop (inside M3/M4):** Reproduce deterministically -> inspect `[rb]`/`[doa4][RPO]`/`rp_fight_hash.txt` -> hypothesize root cause -> add host test + minimal fix -> re-run failing scenario + host tests (max 3 attempts per distinct signature before stepping back to re-analyze).
- **Optimization Loop (inside M5):** Inspect A/B telemetry -> form 1 concrete hypothesis -> implement cleanly -> re-run identical matrix & seeds -> keep if strictly better with 0 hard-gate regressions, else revert.
