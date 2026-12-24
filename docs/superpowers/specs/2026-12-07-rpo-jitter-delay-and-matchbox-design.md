# DOA ONLINE Jitter-Aware Auto Delay, 1-10 Room Auto Cap, and Borderless Match Overlay

**Date:** 2026-12-07
**Base branch:** `0.4.24` (`1775bc8e`)
**Worktree / branch:** `wt-rpo-jitter-delay` / `rpo-jitter-delay`

## Intent & Why

Analysis of a 3-hour DOA ONLINE playtest (`alpha-v0.4.0`, 36 fights) revealed two netplay delay gaps:
1. **High-RTT relay/intercontinental ceiling:** A 347 ms relay-only matchup with 0% packet loss stalled ~12 times/sec (~48.5 ticks/s, ~80% game speed) because `RoomAutoDelay` was capped at 8 frames (GekkoNet's limit) even though retail DOA4 lockstep already supports delays 1-10 (`kStartDelayMax = 10`, `DelayInRange(1..10)`, `BoxMatchOf(1..10)`).
2. **Wi-Fi jitter hidden by median RTT:** A jittery ~221 ms Wi-Fi link with 0% probe loss stalled ~1.9 times/sec on `delay = 7` (while running at 59.8 ticks/s and 0.43 stalls/s on `delay = 8`) because `RttWindow` only exposed a 9-sample (~2.25 s) median RTT, which masks periodic 20-50 ms bursts.

Separately, the in-match ping/delay overlay (`##doa4_match_box`) inherits ReXGlue's dark-green ImGui window border (`ImGuiCol_Border`), which should be removed while keeping the subtle dark translucent backdrop.

## Goals, Non-Goals, and Anti-Goals

### Goals
- Extend `RoomAutoDelay` in DOA ONLINE rooms to **1-10 frames** (`<= 280 ms -> 8`, `<= 315 ms -> 9`, `> 315 ms -> 10`, `< 0 -> 8`).
- Add a **25-sample (~6.25 s) p90 RTT** metric to `RttWindow` / `Carrier` and drive DOA ONLINE room Auto delay (`AutoPick` and Online tab `"auto input delay = M frames"` preview) from it, while keeping displayed ping as the 9-sample median.
- Remove the green window border around `##doa4_match_box` during matches while preserving its `0.6f` dark translucent background.

### Non-Goals
- Do **not** change Direct Netplay (GekkoNet) `DelayFromRtt` (stays 1-8).
- Do **not** change the shared Manual delay slider or F1/F2 marker ranges (`kManualDelayMax = 8`, `rpo::delay::kMaxFrames = 8`).
- Do **not** change the `carrier: ping` log line format, `RTT_REPORT` wire values/cadence, `PingMs` return semantics, or other ImGui overlays.

### Anti-Goals
- Low-jitter wired links (±2-3 ms spread) must not pay any extra delay frame compared to today.
- A single stray probe outlier (including during initial ramp-up at 3-10 samples) must not bump Auto delay.

## Approaches Considered

1. **Option A (Picked) — 25-sample (~6.25 s) p90 for Auto delay; 9-sample median stays for display:**
   - Keeps `RttWindow::kKeep = 9` / `size()` / `Median()` intact for displayed ping, logs, and `RTT_REPORT`, while maintaining a parallel 25-sample deque (`kJitterKeep = 25`) for `P90(min_count)`.
   - Nearest-rank p90 capped at index `n - 2` (for `n >= 3`) picks the 3rd-highest of 25 samples—catching recurring Wi-Fi bursts every 1-3 s while ignoring 1-2 freak outliers and never returning the single maximum even during ramp-up.
2. **Option B — p90 on the existing 9-sample (2.25 s) window:**
   - Rejected: 2.25 s misses bursts spaced 3-5 s apart, and 1 stray probe right before match start shifts the delay.
3. **Option C — Median + spread (`median + 2 * (p75 - median)`) over 25 samples:**
   - Rejected: bursts occurring <25% of the time leave `p75 == median`, missing the exact jitter regime observed in the logs.

## Concrete Design

### 1. `RoomAutoDelay` 1-10 (`src/net/np_rules.h`, `src/net/np_rules.cpp`)
- Keep `DelayFromRtt(int rtt_ms)` unchanged (1-8, `< 0 -> 8`).
- Add `inline constexpr int kRoomAutoDelayMax = 10;`.
- Update `RoomAutoDelay(int rtt_ms, int offset = kRoomAutoOffset)`:
  - `rtt_ms < 0`: base `8` (unknown ping fallback preserved), then `+ offset`, clamped to `[1, kRoomAutoDelayMax]`.
  - `rtt_ms <= 245`: base `DelayFromRtt(rtt_ms)` (`1..7`).
  - `rtt_ms <= 280`: base `8`.
  - `rtt_ms <= 315`: base `9`.
  - `rtt_ms > 315`: base `10`.
  - Result: `std::clamp(base + offset, 1, kRoomAutoDelayMax)`.

### 2. Jitter-Aware `RttWindow::P90` and Carrier/Live Wiring
- **`src/retail/rpo_ping.h`, `src/retail/rpo_ping.cpp`**:
  - Keep `RttWindow::kKeep = 9`, `size()`, and `Median(min_count)` unchanged (operating on `v_`).
  - Add `static constexpr size_t kJitterKeep = 25;`, `std::deque<uint32_t> jitter_v_;`, `size_t jitter_size() const`, and `std::optional<uint32_t> P90(size_t min_count) const`.
  - `Add(uint32_t rtt_ms)` appends to both `v_` (capped at `kKeep`) and `jitter_v_` (capped at `kJitterKeep`).
  - `P90(min_count)`: returns `std::nullopt` when `jitter_v_.empty() || jitter_v_.size() < min_count`. Sorts `jitter_v_` into `s` of length `n`:
    - If `n == 1`: returns `s[0]`.
    - If `n == 2`: returns `s[0]` (consistent with `Median` lower-middle; never picks single outlier).
    - If `n >= 3`: `rank = (90 * n + 99) / 100 - 1`, clamped to `std::min(rank, n - 2)` -> returns `s[idx]`.
      - `n = 3`: `idx = min(2, 1) = 1` (median).
      - `n = 10`: `idx = min(8, 8) = 8` (2nd-highest).
      - `n = 25`: `idx = min(22, 23) = 22` (3rd-highest; ignores top 2 outliers).
  - Add `PingTable::P90(uint32_t number) const` delegating to `RttWindow::P90(kMinAnswers)`.
- **`src/retail/rpo_carrier.h`, `src/retail/rpo_carrier.cpp`**:
  - Add `std::optional<uint32_t> DelayRttMs(uint32_t number) const` returning `(m.path.Current() == Path::kDirect ? m.direct_rtt : m.relay_rtt).P90(PingTable::kMinAnswers)`.
  - Existing `m.direct_rtt = RttWindow{}` resets on fallback/endpoint-change automatically clear `jitter_v_` too.
- **`src/retail/rpo_live.h`, `src/retail/rpo_live.cpp`**:
  - Add `std::optional<uint32_t> delay_ms;` to `rpo::live::RoomPing`.
  - In `RoomPings()`: when reading the carrier, set `p.delay_ms = k->DelayRttMs(m.number)` (capped at `kMaxPingMs`); when a test ping seam is active, set `p.delay_ms = p.ms`.
- **`src/retail/rpo_delay_hooks.cpp`**:
  - In `AutoPick()`: read `it->delay_ms ? it->delay_ms : it->ms` instead of `it->ms` when computing `delay::LargestPing` -> `RoomAutoDelay`.
- **`src/doa4_online_view.h`, `src/doa4_online_view.cpp`, `src/dead_or_alive_4_app.h`**:
  - Add `std::optional<uint32_t> delay_ms;` to `online_view::RoomPing` (default `std::nullopt`).
  - `dead_or_alive_4_app.h` forwards `p.delay_ms` into `in.room_pings`.
  - `online_view::Describe()` keeps displaying `PingText(float(*p.ms))` for the ping number, and computes `RoomAutoDelay(int(p.delay_ms.value_or(*p.ms)))` for `auto input delay = M frames`.

### 3. Borderless Match Overlay (`src/doa4_net_overlay.cpp`)
- Around `ImGui::Begin("##doa4_match_box", nullptr, flags)`:
  - Push `ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);` before `Begin` and `ImGui::PopStyleVar();` after `End`.
  - Keep `ImGui::SetNextWindowBgAlpha(0.6f);` unchanged.

## Verification
- Standalone host tests via `tests/host/run_*_test.bat`:
  - `run_np_rules_test.bat`
  - `run_rpo_ping_test.bat`
  - `run_rpo_carrier_test.bat`
  - `run_rpo_live_rooms_test.bat`
  - `run_online_view_test.bat`
  - `run_rpo_delay_test.bat`
  - Plus any related host tests (`run_rpo_match_test.bat`, `run_np_online_test.bat`) to verify zero regressions.
