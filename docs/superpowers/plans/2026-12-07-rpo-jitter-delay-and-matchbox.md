# DOA ONLINE Jitter-Aware Auto Delay, 1-10 Room Auto Cap, and Borderless Match Overlay Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Extend DOA ONLINE room Auto delay to 1-10 frames, drive room Auto delay and its UI preview from a 25-sample p90 RTT window (keeping displayed ping as 9-sample median), and remove the green border on the in-match ping/delay overlay.

**Architecture:** `np::rules::RoomAutoDelay` decouples its upper cap (`kRoomAutoDelayMax = 10`) from GekkoNet's `DelayFromRtt` (`1..8`). `RttWindow` gains a 25-sample jitter deque (`kJitterKeep = 25`) with `P90(min_count)` alongside its unchanged 9-sample `Median(min_count)`, surfaced via `Carrier::DelayRttMs` -> `rpo::live::RoomPing::delay_ms` -> `AutoPick` and `online_view::Describe`. `doa4_net_overlay.cpp` pushes `WindowBorderSize = 0.0f` for `##doa4_match_box` only.

**Tech Stack:** C++20/23 (`clang-cl` host tests via `tests/host/run_*_test.bat`), ImGui, ReXGlue SDK.

**Spec:** `docs/superpowers/specs/2026-12-07-rpo-jitter-delay-and-matchbox-design.md`

## Global Constraints
- `DelayFromRtt` stays 1-8 (`< 0 -> 8`); Direct Netplay (GekkoNet) and Manual delay slider (`kManualDelayMax = 8`, `rpo::delay::kMaxFrames = 8`) are unchanged.
- `RttWindow::kKeep == 9`, `RttWindow::size() <= 9`, `RttWindow::Median(min_count)`, `Carrier::PingMs`, `RTT_REPORT`, and `carrier: ping` log lines stay unchanged.
- `##doa4_match_box` keeps `SetNextWindowBgAlpha(0.6f)` and removes only its border (`ImGuiStyleVar_WindowBorderSize = 0.0f`); no other overlay window changes.
- All host tests run via `tests/host/run_*_test.bat` with `/D_MSVC_STL_HARDENING=1`.

## Review Focus
1. **Path fallback / endpoint change stale jitter:** When `Carrier` falls back to relay or changes direct endpoint (`m.direct_rtt = RttWindow{}`), `DelayRttMs` must return `std::nullopt` until 3 fresh probes arrive, never leaking old direct jitter spikes (tested in Task 3).
2. **Single stray outlier during ramp-up (3-10 samples):** `RttWindow::P90(3)` with 2 low samples and 1 huge spike (e.g. `40, 40, 500`) must return `40`, not `500`, because index is capped at `n - 2` (tested in Task 2).
3. **`RoomAutoDelay` negative/extreme/offset edges:** `RoomAutoDelay(-1) == 8`, `RoomAutoDelay(315) == 9`, `RoomAutoDelay(316) == 10`, `RoomAutoDelay(300, 2) == 10` (clamped at `kRoomAutoDelayMax`), and `RoomAutoDelay(10, -5) == 1` (clamped at 1) (tested in Task 1).
4. **Online tab preview parity when `delay_ms` differs from median `ms`:** A jittery peer with median `ms = 221` and `delay_ms = 260` must show `"ping 221 ms, auto input delay = 8 frames"`, while a peer with `delay_ms == std::nullopt` falls back to `ms` (tested in Task 4).
5. **High delay (9-10) in `PlanLead`:** When `auto_pick` is `9` or `10` and fighters have lower Manual values (`<= 8`), `PlanLead` must still honor rule 3 (`kFighters`) if all fighters are on Manual `< A`, and pick `9`/`10` (`kAuto`) otherwise (tested in Task 1).

---

### Task 1: Extend `RoomAutoDelay` to 1-10 Frames (Keeping `DelayFromRtt` 1-8)

**Files:**
- Modify: `src/net/np_rules.h:179-192`
- Modify: `src/net/np_rules.cpp:636-654`
- Test: `tests/host/np_rules_host_test.cpp:1313-1334`
- Test: `tests/host/rpo_delay_host_test.cpp`

**Interfaces:**
- Produces:
  - `inline constexpr int kRoomAutoDelayMax = 10;` in `doa4::np::rules`
  - `int RoomAutoDelay(int rtt_ms, int offset = kRoomAutoOffset);` returning `1..10` (`< 0 -> 8`, `<= 245 -> DelayFromRtt(rtt_ms)`, `<= 280 -> 8`, `<= 315 -> 9`, `> 315 -> 10`, plus `offset` clamped to `1..10`).

- [ ] **Step 1: Write failing tests in `tests/host/np_rules_host_test.cpp` and `tests/host/rpo_delay_host_test.cpp`**

In `tests/host/np_rules_host_test.cpp` (`TestDelayPacer`), update the `RoomAutoDelay` block to assert:
```cpp
CHECK(rules::kRoomAutoDelayMax == 10);
CHECK(rules::RoomAutoDelay(245) == 7);
CHECK(rules::RoomAutoDelay(246) == 8);
CHECK(rules::RoomAutoDelay(280) == 8);
CHECK(rules::RoomAutoDelay(281) == 9);
CHECK(rules::RoomAutoDelay(315) == 9);
CHECK(rules::RoomAutoDelay(316) == 10);
CHECK(rules::RoomAutoDelay(347) == 10);
CHECK(rules::RoomAutoDelay(1000) == 10);
CHECK(rules::RoomAutoDelay(-1) == 8);
CHECK(rules::RoomAutoDelay(246, 1) == 9);
CHECK(rules::RoomAutoDelay(281, 1) == 10);
CHECK(rules::RoomAutoDelay(316, 1) == 10);
CHECK(rules::RoomAutoDelay(300, 2) == 10);
CHECK(rules::RoomAutoDelay(10, -5) == 1);
```
Add a monotonicity sweep `0..3000` checking `1 <= got <= 10` and `got >= prev`, while keeping `DelayFromRtt` sweep pinned to `1..8`.

In `tests/host/rpo_delay_host_test.cpp`, add checks that `PlanLead` with `auto_pick = 9` / `10` returns `kAuto -> 9` / `10` when any participant is Auto, and returns `kFighters -> 8` when both fighters set Manual 8 (`< 9`).

- [ ] **Step 2: Run host tests to verify failure**

Run: `cmd /c "tests\host\run_np_rules_test.bat"`
Expected: FAIL (`kRoomAutoDelayMax` undefined / `RoomAutoDelay(281) == 9` fails).

- [ ] **Step 3: Implement `kRoomAutoDelayMax` and updated `RoomAutoDelay` in `src/net/np_rules.h` and `src/net/np_rules.cpp`**

Add `inline constexpr int kRoomAutoDelayMax = 10;` to `src/net/np_rules.h` and update comments for `RoomAutoDelay`.
In `src/net/np_rules.cpp`:
- Keep `DelayFromRtt(int rtt_ms)` untouched (`1..8`).
- In `RoomAutoDelay(int rtt_ms, int offset)`: compute `base` (`rtt_ms < 0 ? 8 : rtt_ms <= 245 ? DelayFromRtt(rtt_ms) : rtt_ms <= 280 ? 8 : rtt_ms <= 315 ? 9 : 10`) and return `std::clamp(base + offset, 1, kRoomAutoDelayMax)`.

- [ ] **Step 4: Run tests to verify pass**

Run: `cmd /c "tests\host\run_np_rules_test.bat && tests\host\run_rpo_delay_test.bat"`
Expected: `PASSED` with 0 failures on both.

- [ ] **Step 5: Commit**

```bash
git add src/net/np_rules.h src/net/np_rules.cpp tests/host/np_rules_host_test.cpp tests/host/rpo_delay_host_test.cpp
git commit -m "feat(net): extend RoomAutoDelay cap to 10 frames for retail rooms"
```

---

### Task 2: Add 25-Sample `P90` to `RttWindow` and `PingTable`

**Files:**
- Modify: `src/retail/rpo_ping.h:1-54`
- Modify: `src/retail/rpo_ping.cpp:1-38`
- Test: `tests/host/rpo_ping_host_test.cpp`

**Interfaces:**
- Produces:
  - `RttWindow::kJitterKeep = 25`
  - `size_t RttWindow::jitter_size() const`
  - `std::optional<uint32_t> RttWindow::P90(size_t min_count) const`
  - `std::optional<uint32_t> PingTable::P90(uint32_t number) const`

- [ ] **Step 1: Write failing tests in `tests/host/rpo_ping_host_test.cpp`**

Add a test block covering:
- `RttWindow::kJitterKeep == 25`, `RttWindow::kKeep == 9` unchanged.
- Below `min_count`: `w.P90(3) == std::nullopt` with 0, 1, 2 samples.
- Ramp-up outlier immunity (Review Focus #2): `40, 40, 500` -> `P90(3) == Opt(40)`; `40, 500` -> `P90(1) == Opt(40)`.
- Stable wired link (25 samples of `220..222`): `Median(3) == Opt(221)` and `P90(3) == Opt(222)`.
- Jittery Wi-Fi link (22 samples of `220`, 3 spikes of `260`): `Median(3) == Opt(220)`, `P90(3) == Opt(260)`, and `size() == 9`, `jitter_size() == 25`.
- Outlier rejection on full 25-sample window (23 samples of `220`, 2 spikes of `400`): `P90(3) == Opt(220)` (index 22 is the 3rd-highest).
- Sliding eviction past 25: adding 25 clean `220` samples evicts earlier `300` spikes -> `P90(3) == Opt(220)`.
- `PingTable::P90(number)` respects `kMinAnswers == 3` and `Forget(number)`.

- [ ] **Step 2: Run test to verify failure**

Run: `cmd /c "tests\host\run_rpo_ping_test.bat"`
Expected: FAIL (`kJitterKeep` / `P90` not declared).

- [ ] **Step 3: Implement `kJitterKeep`, `jitter_v_`, `jitter_size()`, and `P90()` in `src/retail/rpo_ping.h` and `src/retail/rpo_ping.cpp`**

In `RttWindow::Add`: push to both `v_` (trimmed to `kKeep`) and `jitter_v_` (trimmed to `kJitterKeep`).
In `RttWindow::P90(size_t min_count)`:
```cpp
std::optional<uint32_t> RttWindow::P90(size_t min_count) const {
  if (jitter_v_.empty() || jitter_v_.size() < min_count) return std::nullopt;
  std::vector<uint32_t> s(jitter_v_.begin(), jitter_v_.end());
  std::sort(s.begin(), s.end());
  const size_t n = s.size();
  if (n <= 2) return s[0];
  const size_t rank = (90 * n + 99) / 100 - 1;
  return s[std::min(rank, n - 2)];
}
```
Add `PingTable::P90(uint32_t number) const` returning `it->second.P90(kMinAnswers)`.

- [ ] **Step 4: Run test to verify pass**

Run: `cmd /c "tests\host\run_rpo_ping_test.bat"`
Expected: `PASSED` with 0 failures.

- [ ] **Step 5: Commit**

```bash
git add src/retail/rpo_ping.h src/retail/rpo_ping.cpp tests/host/rpo_ping_host_test.cpp
git commit -m "feat(retail): add 25-sample P90 RTT tracking to RttWindow and PingTable"
```

---

### Task 3: Expose `Carrier::DelayRttMs` and Wire `RoomPing::delay_ms` Through `rpo_live` and `rpo_delay_hooks`

**Files:**
- Modify: `src/retail/rpo_carrier.h:260-270`
- Modify: `src/retail/rpo_carrier.cpp:1103-1122`
- Modify: `src/retail/rpo_live.h:468-476`
- Modify: `src/retail/rpo_live.cpp:1678-1701`
- Modify: `src/retail/rpo_delay_hooks.cpp:126-143`
- Test: `tests/host/rpo_carrier_host_test.cpp`
- Test: `tests/host/rpo_live_rooms_host_test.cpp`

**Interfaces:**
- Consumes: `RttWindow::P90(PingTable::kMinAnswers)` (Task 2), `np::rules::RoomAutoDelay` (Task 1)
- Produces:
  - `std::optional<uint32_t> Carrier::DelayRttMs(uint32_t number) const`
  - `struct rpo::live::RoomPing { uint32_t number = 0; std::string name; std::optional<uint32_t> ms; std::optional<uint32_t> delay_ms; ... };`

- [ ] **Step 1: Write failing tests in `tests/host/rpo_carrier_host_test.cpp` and `tests/host/rpo_live_rooms_host_test.cpp`**

In `tests/host/rpo_carrier_host_test.cpp`:
- Check `DelayRttMs(2)` is `std::nullopt` with < 3 probe answers, returns the active path's `P90` after >= 3 answers (including a jitter test where 3 high-latency answers out of 10 push `DelayRttMs` above `PingMs`), and resets to `std::nullopt` on direct->relay fallback (Review Focus #1).

In `tests/host/rpo_live_rooms_host_test.cpp`:
- Update `RoomPings` seam checks (`Got` entries include `delay_ms == ms`) and assert in `RoomPingsCarrier()` that `got[0].delay_ms.has_value() && *got[0].delay_ms >= *got[0].ms && *got[0].delay_ms < 1000`, and `!first[0].delay_ms.has_value()` before 3 answers, and `!seamed[0].delay_ms.has_value()` when only server seam is set.

- [ ] **Step 2: Run tests to verify failure**

Run: `cmd /c "tests\host\run_rpo_carrier_test.bat && tests\host\run_rpo_live_rooms_test.bat"`
Expected: FAIL (`DelayRttMs` / `delay_ms` not declared).

- [ ] **Step 3: Implement `Carrier::DelayRttMs`, `RoomPing::delay_ms`, and `AutoPick` wiring**

- `src/retail/rpo_carrier.h/.cpp`: add `DelayRttMs(uint32_t number) const` returning `(m.path.Current() == Path::kDirect ? m.direct_rtt : m.relay_rtt).P90(PingTable::kMinAnswers)`.
- `src/retail/rpo_live.h/.cpp`: add `std::optional<uint32_t> delay_ms;` to `RoomPing`. In `RoomPings()`, set `p.delay_ms = p.ms` when `seam.member_ping` is set, else if `k`, set `p.delay_ms = k->DelayRttMs(m.number)` capped at `kMaxPingMs`.
- `src/retail/rpo_delay_hooks.cpp`: in `AutoPick`, return `it->delay_ms ? it->delay_ms : it->ms` from `ping_of`.

- [ ] **Step 4: Run tests to verify pass**

Run: `cmd /c "tests\host\run_rpo_carrier_test.bat && tests\host\run_rpo_live_rooms_test.bat"`
Expected: `PASSED` with 0 failures on both.

- [ ] **Step 5: Commit**

```bash
git add src/retail/rpo_carrier.h src/retail/rpo_carrier.cpp src/retail/rpo_live.h src/retail/rpo_live.cpp src/retail/rpo_delay_hooks.cpp tests/host/rpo_carrier_host_test.cpp tests/host/rpo_live_rooms_host_test.cpp
git commit -m "feat(retail): use p90 RTT for DOA ONLINE room Auto delay selection"
```

---

### Task 4: Wire `delay_ms` into Online Tab Preview & Remove Green Border on Match Overlay

**Files:**
- Modify: `src/doa4_online_view.h:47-60`
- Modify: `src/doa4_online_view.cpp:226-237`
- Modify: `src/dead_or_alive_4_app.h:1841-1846`
- Modify: `src/doa4_net_overlay.cpp:107-121`
- Test: `tests/host/online_view_host_test.cpp:1439-1496`

**Interfaces:**
- Consumes: `rpo::live::RoomPing::delay_ms` (Task 3), `np::rules::RoomAutoDelay` 1-10 (Task 1)
- Produces:
  - `struct online_view::RoomPing { std::string name; std::optional<uint32_t> ms; std::optional<uint32_t> delay_ms; ... };`
  - Borderless `##doa4_match_box` keeping `SetNextWindowBgAlpha(0.6f)`.

- [ ] **Step 1: Write failing tests in `tests/host/online_view_host_test.cpp`**

In `TestRoomPingLines`:
- Update the high-RTT table rows so `RoomAutoDelay` is checked against `1..10` (`{280, 8}, {281, 9}, {315, 9}, {316, 10}, {347, 10}, {1000, 10}, {65535, 10}`) while keeping `DelayFromRtt` pinned to `1..8`.
- Add jitter-preview test (Review Focus #4):
  ```cpp
  In jitter;
  jitter.retail_room = true;
  jitter.room_pings = {{"WIFI", 221u, 260u}, {"WIRED", 221u, 223u}, {"FALLBACK", 221u, std::nullopt}};
  const std::vector<std::string> want_j = {
      "WIFI: ping 221 ms, auto input delay = 8 frames",
      "WIRED: ping 221 ms, auto input delay = 7 frames",
      "FALLBACK: ping 221 ms, auto input delay = 7 frames",
  };
  CHECK(Describe(jitter).room_ping_lines == want_j);
  ```

- [ ] **Step 2: Run test to verify failure**

Run: `cmd /c "tests\host\run_online_view_test.bat"`
Expected: FAIL (`online_view::RoomPing` has no `delay_ms` / old 8 cap mismatch).

- [ ] **Step 3: Implement `online_view::RoomPing::delay_ms`, app forwarding, and borderless `##doa4_match_box`**

- `src/doa4_online_view.h`: add `std::optional<uint32_t> delay_ms;` to `RoomPing` and update doc comment (cap 10, uses `delay_ms` when set).
- `src/doa4_online_view.cpp`: compute `np::rules::RoomAutoDelay(int(p.delay_ms.value_or(*p.ms)))`.
- `src/dead_or_alive_4_app.h:1843`: change to `in.room_pings.push_back({std::move(p.name), p.ms, p.delay_ms});`.
- `src/doa4_net_overlay.cpp:114-121`: push `ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);` before `ImGui::Begin("##doa4_match_box", nullptr, flags)` and `ImGui::PopStyleVar();` immediately after `ImGui::End();`, keeping `ImGui::SetNextWindowBgAlpha(0.6f);`.

- [ ] **Step 4: Run full relevant host test suite to verify pass**

Run:
```bat
cmd /c "tests\host\run_np_rules_test.bat && tests\host\run_rpo_ping_test.bat && tests\host\run_rpo_carrier_test.bat && tests\host\run_rpo_live_rooms_test.bat && tests\host\run_online_view_test.bat && tests\host\run_rpo_delay_test.bat && tests\host\run_rpo_match_test.bat && tests\host\run_np_online_test.bat"
```
Expected: All 8 host tests `PASSED` with 0 failures.

- [ ] **Step 5: Commit**

```bash
git add src/doa4_online_view.h src/doa4_online_view.cpp src/dead_or_alive_4_app.h src/doa4_net_overlay.cpp tests/host/online_view_host_test.cpp
git commit -m "feat(ui,net): show jitter-aware room auto delay preview and remove match box border"
```
