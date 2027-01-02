# 0.4.50 Online Performance & Rollback Netcode Notes (2026-12-29)

Baseline match telemetry analyzed: `alpha-v0.4.49` (SDK `73262332`), match `01dd97eadd8adac2` (3-0 win vs peer `1870` at 119-120 ms direct RTT, `delay=3`, `win=8`, 6-player room, `unlocked_frame_rate=120`, 0 desyncs across 120 checks, 0 window stalls, 0 load refusals).

## Implemented in 0.4.50 (Safe Fixes)

1. **Rollback clock pacing convergence (`src/retail/rpo_rollback.cpp`)**
   - Added gentle proportional catch-up in `(-0.75f, -0.45f]` (`16,367-16,617 us`, ~60.2-61.1 Hz, never below 60 FPS) so 1-frame round-transition hitches (`ahead ~= -0.60`) converge back to sync instead of leaving one peer eating depth-2 rollbacks for entire rounds.
   - Added a 1v1-only micro-brake (`+40..+125 us`, >= 59.55 Hz) in `[+1.25f, +2.50f)` (above synced integer-quantization ceiling `+0.80` to prevent mutual braking) so a peer ahead of a VSync-capped opponent still converges; multi-peer Tag (`peers.size() > 1`) keeps the wide `+2.50f` upper deadband.
2. **Unlocked 120/240 FPS rollback recovery & swap counter fix (`src/net/np_session.cpp`, `netplay_sdk.txt` -> `0.4.50-sdk` `5f36a2e6`: SDK `command_processor.cpp`, D3D12 & Vulkan `unlocked_frames.cpp`)**
   - Stopped resetting `s.scene_prev = kSceneWordDefault` inside `InvalidateRollbackState` and stopped forcing `SetSceneAllows(false)` on rollback loads while keeping all `s.caps[*]` / carried-state invalidations intact. Post-rollback live tick `T` still cleanly stands down via `StandDown::kNoPrevTick` (zero cross-rollback extrapolation) while capturing `T` so `T+1` resumes unlocked prediction immediately (3 dropped frames/rollback -> 1 dropped frame/rollback).
   - Stopped incrementing `CommandProcessor::swap_count_` during `IsDiscardingFrame()` so discarded rollback resimulations do not inflate the F7 FPS readout (`FPS 84 (100)`).
3. **Non-interactive intro/KO scene lead (`src/net/np_rules.cpp`)**
   - Added `+1` frame of transit slack (`RoomAutoDelay(ping_ms, 1)`, capped at `kRoomAutoDelayMax = 10`) in `RoomSceneLead` when `!fight_or_unconfirmed`. Wire-compatible with `0.4.49` peers, zero fight-input latency cost, and removes the 161 pre-fight intro waits (1,086 ms) and round-end 1-frame stalls seen at 120 ms RTT.
4. **RTT-aware carrier direct-path promotion (`src/retail/rpo_paths.h/.cpp`, `src/retail/rpo_carrier.cpp`)**
   - Added `ShouldPreferDirectOverRelay(direct_rtt_ms, relay_rtt_ms)` (`kDirectWorseThanRelayMarginMs = 15`) and an `allow_switch` gate on `PathState::OnDirectAnswer`. When both paths have fresh median RTTs (`>= 3` answers) and direct is `>= 15 ms` slower than relay (e.g., peers `906` at 238 vs 223 ms and `907` at 224 vs 205 ms), the carrier stays on relay while keeping answer timestamps fresh so it still switches immediately if relay degrades.
5. **Buffered online fight-hash & RPO log flushes (`src/retail/rp_hash.h/.cpp`, `src/retail/rp_log.cpp`, `src/retail/rpo_rollback_runtime.cpp`)**
   - Buffered steady-state 60 Hz `h ` lines in `FileSink` for real online play (`np_dir_` empty) to flush every 60 lines / 8 KB while flushing headers, first `h ` line per match, `end`, `match-end`, and quit (`FileFlush()`) immediately (~60 `fflush()`/sec -> ~1/sec). Harness runs (`DOA4_NP_DIR` set) preserve immediate per-line flushing.
   - Batched non-lifecycle `rpo.log` flushes (flushing immediately on `rpo ` lifecycle lines, `FlushLog()`, and every 32 lines; keeping per-line flushes for `live_calls.log`).
   - Downgraded the `rb lobby` datagram replay message inside `OnFrameHead` from `REXLOG_INFO` to `REXLOG_DEBUG`.

---

## Held Back for Safety (Future Implementation Backlog)

### 1. `rb_render_skip` (`DOA4_RB_SKIP_RENDER`, currently `kDefaultMask = 0u`) — Highest Remaining Rollback CPU Win
* **Why it matters:** On a Ryzen 7 9800X3D, `resim_avg_ms` was `3.18 ms` (`max 6.95 ms`) for an average depth of `1.30` frames (~2.5-3.5 ms per resimulated frame) with `~991-1,049` dirty `sealed_pages/frame` (~4 MB/frame), while savestate load itself took only `0.37 ms`. Skipping pure-graphics CPU work during GPU discard (`kStagePreDraw`, `kFighterDraw`, `kFighterFxDraw`, `kFlushDrawList`, `kPostProcess`, `kHudDraw`, `kDoa2uNeckArms`, `kWorkerFighterModel`, `kWorkerMeshGroup`, `kWorkerClothVb`) should cut resim CPU cost by ~50-70% and reduce dirty-page churn.
* **Why held back:** Commit `2f51d34b` previously ran the full `DOA4_RB_RUNG2_MASKS` sweep and found that **no mask proved bit-exact in `.data`** (and `sub_8233A0B8` normals must never be skipped per `src/rollback/rb_render_skip_hooks.cpp:387`). Enabling any bit without proving bit-exactness risks silent online desyncs.
* **Safe path forward:**
  1. Run `DOA4_RB_RUNG2_EVERY` + `DOA4_RB_RUNG2_MASKS` individually per bit (`0x001`, `0x002`, `0x004`, `0x008`, `0x010`, `0x020`, `0x040`, `0x080`, `0x100`, `0x200`) across Single, Tag, and DOA2U/DOA3 custom-costume replays and capture the exact differing `.data` addresses via `tools/rb_rung2_compare.py`.
  2. Either preserve each bit's small state side-effects (as already done for `kFighterFxClearAddr` and `kFilterFadeCounterAddr`) or prove which `.data` diffs are strictly pure-render scratch/D3D buffers outside gameplay state.
  3. Only flip `kDefaultMask` to the proven clean bitmask once every single bit passes full Single + Tag + custom-costume rung-2 sweeps with zero gameplay `.data` divergence.

### 2. Mid-Session `kDirect -> kRelay` Demotion on Direct RTT Degradation
* **Why held back:** Currently, once a member promotes to `kDirect`, `Carrier::OnTick` only sends path probes on `kDirect`, so `relay_rtt` becomes stale. Demoting `kDirect -> kRelay` against a stale relay median risks switching onto a degraded/spiky relay (like peer `1878`'s `361-1,181 ms` relay).
* **Safe path forward:** Add a low-rate (e.g., every 5-10 s) background relay probe while on `kDirect` so `relay_rtt` stays fresh, then require sustained hysteresis (e.g., `direct_median >= relay_median + 20 ms` across 3 consecutive intervals with low relay jitter) before demoting back to `kRelay`, plus a cooldown against oscillation.

### 3. Spectator Probe Throttling During Active Fights
* **Why held back:** `Carrier` currently probes all room members at `4 Hz` (`kProbeEveryMs = 250`), which is minor bandwidth (~1 KB/s total in a 6-player room) and tightly asserted in `tests/host/rpo_carrier_host_test.cpp`. Furthermore, `PathState::kSilenceMs = 1500` relies on timely direct answers/traffic for liveness.
* **Safe path forward:** If 8-player rooms ever show probe-cap contention (`direct_cap_refused`), plumb the active match participant set into `Carrier` and lower non-participant probe cadence to `1-2 Hz` (staying safely under `kSilenceMs = 1500` or scaling silence threshold per role).

### 4. Direct Present Compatibility with Persistent HUD Overlays (`doa4_show_fps` / Match Box)
* **Why held back:** Any non-empty ImGui draw list (`TotalVtxCount != 0` in SDK `xenos_presentation.cpp`) disables direct present (99.97% of presents in `dead_or_alive_4_252.log` went through the present thread because `doa4_show_fps = true` + match box were active).
* **Safe path forward:** Add an optional setting to auto-hide the online match box during active fights (so players with `doa4_show_fps = false` automatically get direct present during combat), or evaluate rendering lightweight HUD text inside a direct-present-compatible path.

### 5. Forward-Porting Newer `rexglue-sdk` Pacing Commits Past `73262332`
* **Note:** Newer commits on `rexglue-sdk` `doa4-perf` (async pipeline creation without per-submission wait, inline XMA decode, hi-res vblank timer, vblank `WAIT_REG_MEM` wakeups) remain separate from the `0.4.49-sdk` / `0.4.50-sdk` release line and should be merged/tested intentionally on their own release SDK bump.
