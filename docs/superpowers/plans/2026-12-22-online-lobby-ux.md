# Online Lobby UX, Connection Quality & Spectator Toggle Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Implement fight-HUD Wired/Wi-Fi icons, a native DOA4 lobby ready-up rules card, a Create Lobby Max Ping (`Off / 50 / 100 / 150 / 200 ms`) host-creator pre-join ping gate across client + `d4ro-server`, and remapping the spectator camera icon toggle from Back to Xbox B (Kick).

**Architecture:** All new wire frames and `Member.Flags` bits are additive on `kProto = 3` and pinned by shared Go/C++ test vectors (`server/testdata/wire_vectors.json`). Pure logic modules (`rpo_conn_type`, `rpo_max_ping`, `rpo_fight_conn_hud`, `rpo_lobby_rules`) are SDK-free and host-tested with `clang-cl` runners; thin guest hooks wire them into DOA4's native 2D draw/menu loops (`sub_823BB470`, `sub_823CCD48`, `sub_8239D4C8`, `0x82E6FDE4`, `sub_823B2578`) and `NetOverlay`.

**Tech Stack:** C++20 (`clang-cl` / CMake / ImGui / rexglue-sdk `0.4.44-sdk`), Go (`server/` `d4ro-server`), Windows IP Helper API (`GetBestInterfaceEx` / `GetAdaptersAddresses`), Linux sysfs/sockets (`/sys/class/net`), PowerShell/batch host test runners.

**Spec:** [docs/superpowers/specs/2026-12-22-online-lobby-ux-design.md](../specs/2026-12-22-online-lobby-ux-design.md)

## Global Constraints

- **Worktree & base:** All work lives in `C:\Users\fsop1\doa4\wt-online-lobby-ux` (branch `feat/online-lobby-ux`, branched from `0.4.44` @ `de65ac6e`). Uses `0.4.44-sdk` (`C:\Users\fsop1\doa4\sdk-issue74-savestate-perf`) with zero SDK changes.
- **Wire protocol:** Stay on `kProto = 3` (additive TCP types `94, 96..99`, UDP kinds `9, 10`, `Member.Flags` bits 1..2); every new wire struct must round-trip identically in Go and C++ via `server/testdata/wire_vectors.json` -> `tests/host/rpo_wire_vectors.inc`.
- **Max Ping allowed values:** Exact set `{0, 50, 100, 150, 200}` (default `0 = Off`), persisted in `doa4.toml` via cvar `online_create_max_ping`. Create Lobby form only (no in-room editing).
- **Exact rejection copy:** `"Your connection speed doesn't meet the lobby criteria set by the host."` (with `"\n(Your ping: X ms / Max: Y ms)"` appended when `measured_rtt_ms != 0xFFFF`).
- **Connection type honesty:** Never guess — VPN/virtual/unclassifiable adapters map to `ConnType::kUnknown` (`0`) and draw no icon.
- **Cross-platform:** Every new C++ source builds on Windows and Linux; pure host tests are registered in `tests/host/posix_manifest.txt` and have `tests/host/run_<name>_test.bat` runners.
- **Rollback & thread hygiene:** Never block guest/main threads on network or OS adapter I/O; never touch fight simulation state; keep `tools/test_rollback_patch.py` (`src/rollback/announce_sites.txt`) green.

## Review Focus

1. **VPN / virtual / loopback interface on Windows & Linux:** `GetAdaptersAddresses` returns `IF_TYPE_ETHERNET_CSMACD` for Hyper-V/TAP/WireGuard adapters with non-zero tunnel type or virtual descriptors, and Linux returns `ARPHRD_ETHER` without `/sys/class/net/<if>/device` for bridges/veths — must return `ConnType::kUnknown` (pinned in Task 3).
2. **Stale `ROOM_LIST` when host has `max_ping_ms > 0`:** A joiner whose cached `ROOM_LIST` predates or omits `"rpo_max_ping"` sends plain `ROOM_JOIN` — server must reply `StatusProbeRequired (12)` and client must seamlessly fall back to `ROOM_PROBE_REQ` -> probe -> `ROOM_JOIN_PING` (pinned in Tasks 5 & 6).
3. **Rotating in-game crown vs. room creator (`members[0]`) + host migration:** Changing DOA4's match leader (`queue[0]`) must never change the ping-probe target; after creator leaves (`hostAbsent`), joins pass during the gap, and after `ROOM_CLAIM` the new session host inherits `maxPingMs` and becomes the new probe target (pinned in Task 5).
4. **Re-joining a ping-capped room after server restart/expiry (OnFrame Step 6):** Existing room members using `TypeRoomRejoin` with the room's 128-bit `token` must bypass the ping gate even if their ping temporarily exceeds `maxPingMs`, while a bogus token is refused (pinned in Tasks 5 & 6).
5. **Uninvited Friends-tab join vs. explicit Friend Invite:** An explicit Friend Invite (`HasValidInvite`) bypasses `maxPingMs` completely; an uninvited Friends-tab "Join Room" runs the ping probe preflight *before* closing the Friends menu or firing `XN_LIVE_INVITE_ACCEPTED`, keeping the player in their current screen on refusal (pinned in Tasks 5 & 6).

---

## File Structure

- **Feature 4 (Spectator toggle):**
  - Modify `src/doa4_app_hooks.cpp` (lines 137–165), `src/doa4_online_chat.h` (expose `IsChatInputOpen()`).
  - Create `src/doa4_spectator_toggle.h` (pure helper), `tests/host/spectator_camera_toggle_host_test.cpp`, `tests/host/run_spectator_camera_toggle_test.bat`.
- **Shared Wire (`kProto = 3`):**
  - Modify `server/internal/wire/{tcp.go,udp.go,wire_test.go,vectors_test.go}`, `server/testdata/wire_vectors.json`, `src/retail/rpo_wire.{h,cpp}`, `tests/host/rpo_wire_vectors.inc`, `tests/host/rpo_wire_host_test.cpp`.
- **Feature 1 (Wired/Wi-Fi HUD):**
  - Create `src/retail/rpo_conn_type.{h,cpp}`, `src/retail/rpo_conn_type_win.cpp`, `src/retail/rpo_conn_type_posix.cpp`, `src/retail/rpo_fight_conn_hud.{h,cpp}`, `src/retail/rpo_fight_conn_hud_hooks.cpp`.
  - Modify `src/doa4_overlay_paint.h`, `src/doa4_display.{h,cpp}`, `src/doa4_net_overlay.cpp`, `src/dead_or_alive_4_app.h`.
  - Tests: `tests/host/rpo_conn_type_host_test.cpp`, `tests/host/rpo_fight_conn_hud_host_test.cpp`, plus updates to `display_host_test.cpp` & `overlay_paint_host_test.cpp`.
- **Feature 2 (Lobby Ready-Up Rules):**
  - Create `src/retail/rpo_lobby_rules.{h,cpp}`, `src/retail/rpo_lobby_rules_hooks.cpp`.
  - Tests: `tests/host/rpo_lobby_rules_host_test.cpp`.
- **Feature 3 (Max Ping + Server + Pre-Join Probe):**
  - Create `src/retail/rpo_max_ping.{h,cpp}`, `src/retail/rpo_max_ping_hooks.cpp`.
  - Modify `src/doa4_cvars.cpp`, `src/retail/rpo_client.{h,cpp}`, `src/retail/rpo_carrier.{h,cpp}`, `src/retail/rpo_live.{h,cpp}`, `src/doa4_friends_tab.cpp`.
  - Modify `server/internal/rooms/{rooms.go,rooms_test.go}`, `server/internal/udpside/{udpside.go,udpside_test.go}`, `server/internal/reqside/{serve.go,serve_test.go}`, `server/internal/app/app.go`, `server/e2e_test.go`.
  - Tests: `tests/host/rpo_max_ping_host_test.cpp`, `tests/host/rpo_carrier_host_test.cpp`, `tests/host/rpo_live_rooms_host_test.cpp`.

---

### Task 1: Remap Spectator HUD Camera Icon Toggle to Xbox B (Kick)

**Files:**
- Create: `src/doa4_spectator_toggle.h`
- Modify: `src/doa4_app_hooks.cpp:137-165`
- Modify: `src/doa4_online_chat.h`, `src/doa4_chat_overlay.cpp` (publish atomic `IsChatInputOpen()` flag while chat text input is open)
- Test: `tests/host/spectator_camera_toggle_host_test.cpp`, `tests/host/run_spectator_camera_toggle_test.bat`, `tests/host/posix_manifest.txt`

**Interfaces:**
- Produces:
  - `doa4::spectator::kToggleButtonBit = 0x20u` (Xbox B / Kick)
  - `doa4::spectator::kStartButtonBit = 0x100u`
  - `bool doa4::spectator::ShouldToggleCameraIcon(uint32_t edge, uint32_t held, bool chat_input_open)`
  - `bool doa4::online_chat::IsChatInputOpen()` / `void doa4::online_chat::SetChatInputOpen(bool open)`

- [ ] **Step 1: Write the failing host test** in `tests/host/spectator_camera_toggle_host_test.cpp` + `run_spectator_camera_toggle_test.bat`:
  - Assert `ShouldToggleCameraIcon(0x20u, 0x20u, false) == true` (B alone toggles).
  - Assert `ShouldToggleCameraIcon(0x200u, 0x200u, false) == false` (Back no longer toggles).
  - Assert `ShouldToggleCameraIcon(0x20u, 0x120u, false) == false` (B while Start held does not toggle).
  - Assert `ShouldToggleCameraIcon(0x20u, 0x20u, true) == false` (B while chat input is open does not toggle).
- [ ] **Step 2: Run test to verify it fails**
  - Run: `tests\host\run_spectator_camera_toggle_test.bat`
  - Expected: FAIL (`doa4_spectator_toggle.h` not found).
- [ ] **Step 3: Implement `src/doa4_spectator_toggle.h`, `IsChatInputOpen` in `doa4_online_chat.h`/`doa4_chat_overlay.cpp`, and update `src/doa4_app_hooks.cpp:137-165`**
  - Replace `kPadBackBit = 0x200u` check with `doa4::spectator::ShouldToggleCameraIcon(edge, held, doa4::online_chat::IsChatInputOpen())`.
  - Add `spectator_camera_toggle_host_test.cpp` to `tests/host/posix_manifest.txt`.
- [ ] **Step 4: Run test to verify it passes**
  - Run: `tests\host\run_spectator_camera_toggle_test.bat`
  - Expected: PASS (all assertions green).
- [ ] **Step 5: Commit**
  - Commit `feat(spectator): remap HUD camera icon toggle from Back to Xbox B (Kick)`.

---

### Task 2: Wire Protocol Extensions & Go/C++ Test Vector Parity (`kProto = 3`)

**Files:**
- Modify: `server/internal/wire/tcp.go`, `server/internal/wire/udp.go`
- Modify: `server/internal/wire/wire_test.go`, `server/internal/wire/vectors_test.go`
- Regenerate: `server/testdata/wire_vectors.json`, `tests/host/rpo_wire_vectors.inc`
- Modify: `src/retail/rpo_wire.h`, `src/retail/rpo_wire.cpp`
- Modify: `tests/host/rpo_wire_host_test.cpp`

**Interfaces:**
- Produces (Go `d4ro/internal/wire` & C++ `doa4::rpo::wire`):
  - `MemberFlagHost = 1 << 0`, `MemberFlagConnMask = 0x06`, `MemberFlagConnShift = 1` (`ConnUnknown = 0`, `ConnWired = 1`, `ConnWifi = 2`).
  - Status codes: `StatusPingTooHigh = 11`, `StatusProbeRequired = 12`.
  - TCP types:
    - `TypeConnTypeSet = 94`: `ConnTypeSet{ uint8_t conn_type }` (`0..2`, reject `> 2`).
    - `TypeRoomProbeReq = 96`: `RoomProbeReq{ Sid sid }`.
    - `TypeRoomProbeGrant = 97`: `RoomProbeGrant{ uint32_t req; uint8_t status; uint16_t max_ping_ms; uint32_t host_number; array<uint8_t,4> host_ip; uint16_t host_port; Token probe_token; }`.
    - `TypeRoomJoinPing = 98`: `RoomJoinPing{ Sid sid; Token probe_token; uint16_t measured_rtt_ms; uint8_t path; }` (`path` in `0..2`, reject `> 2`).
    - `TypeRoomRejoin = 99`: `RoomRejoin{ Sid sid; Token token; }`.
  - UDP kinds (after 6-byte `D4RM` header):
    - `KindPreProbe = 9`: `PreProbe{ Token probe_token; uint32_t from; uint32_t to; uint32_t id; uint32_t t_ms; array<uint8_t,4> peer_ip; uint16_t peer_port; }` (exact 44-byte datagram).
    - `KindPrePong = 10`: `PrePong{ Token probe_token; uint32_t from; uint32_t to; uint32_t id; uint32_t t_ms; }` (exact 38-byte datagram).

- [ ] **Step 1: Add failing Go wire round-trip, bounds, and vector tests** in `server/internal/wire/wire_test.go` and `vectors_test.go` for `ConnTypeSet`, `RoomProbeReq`, `RoomProbeGrant`, `RoomJoinPing`, `RoomRejoin`, `PreProbe`, `PrePong`, and `Member.Flags` conn bits (`0x01 | (2 << 1)`).
- [ ] **Step 2: Run Go wire tests to verify failure**
  - Run: `go test ./internal/wire/...` (in `server/`)
  - Expected: FAIL (undefined symbols).
- [ ] **Step 3: Implement Go codecs** in `server/internal/wire/tcp.go` and `udp.go`, regenerate `server/testdata/wire_vectors.json` (via `vectors_test.go` update mode) and `tests/host/rpo_wire_vectors.inc` (via `python tools/rpo_vectors_to_inc.py`).
- [ ] **Step 4: Run Go wire tests**
  - Run: `go test -v ./internal/wire/...`
  - Expected: PASS.
- [ ] **Step 5: Add C++ codec tests & implement C++ codecs** in `src/retail/rpo_wire.{h,cpp}` and `tests/host/rpo_wire_host_test.cpp` (pinning exact vector equality, `conn_type > 2` rejection, `path > 2` rejection, short/trailing byte rejection for all 7 new structs).
- [ ] **Step 6: Run C++ wire host test**
  - Run: `tests\host\run_rpo_wire_test.bat`
  - Expected: PASS.
- [ ] **Step 7: Commit**
  - Commit `feat(wire): add kProto=3 connection type, pre-join probe, and room rejoin messages`.

---

### Task 3: Pure Connection Type Classifier & OS Interface Detection (Windows + Linux)

**Files:**
- Create: `src/retail/rpo_conn_type.h`, `src/retail/rpo_conn_type.cpp`, `src/retail/rpo_conn_type_win.cpp`, `src/retail/rpo_conn_type_posix.cpp`
- Modify: `CMakeLists.txt` (compile `rpo_conn_type.cpp` + OS-specific `_win.cpp` or `_posix.cpp`; link `iphlpapi` on Windows)
- Test: `tests/host/rpo_conn_type_host_test.cpp`, `tests/host/run_rpo_conn_type_test.bat`, `tests/host/posix_manifest.txt`

**Interfaces:**
- Consumes: `doa4::rpo::wire::kMemberFlagConnMask`, `kMemberFlagConnShift` (Task 2)
- Produces:
  - `enum class doa4::rpo::ConnType : uint8_t { kUnknown = 0, kWired = 1, kWifi = 2 };`
  - `ConnType ClassifyWindowsAdapter(uint32_t if_type, uint32_t tunnel_type, std::string_view description_utf8)`
  - `ConnType ClassifyLinuxSysfs(int arp_type, bool has_wireless_dir, std::string_view uevent, bool has_device_symlink)`
  - `ConnType DetectConnTypeForServer(uint32_t server_ipv4_host_order, uint16_t server_port)` (OS implementation)
  - `ConnType ConnTypeFromMemberFlags(uint8_t flags)`
  - `uint8_t EncodeConnTypeInFlags(uint8_t flags, ConnType t)`

- [ ] **Step 1: Write failing host test** (`tests/host/rpo_conn_type_host_test.cpp` + `.bat`):
  - Windows classifier: `IF_TYPE_IEEE80211` (71) -> `kWifi`; `IF_TYPE_ETHERNET_CSMACD` (6) + `tunnel=0` + `"Intel(R) Ethernet Controller"` -> `kWired`; `IF_TYPE_GIGABITETHERNET` (117) -> `kWired`; `IF_TYPE_ETHERNET_CSMACD` with `tunnel != 0` or `"TAP-Windows Adapter"` / `"WireGuard"` / `"Hyper-V Virtual Ethernet"` / `"ZeroTier"` / `"Tailscale"` -> `kUnknown` (Review Focus #1); `IF_TYPE_SOFTWARE_LOOPBACK` (24) -> `kUnknown`.
  - Linux classifier: `has_wireless_dir=true` -> `kWifi`; `uevent="DEVTYPE=wlan\n"` -> `kWifi`; `arp_type=1 && has_device_symlink=true` -> `kWired`; `arp_type=1 && has_device_symlink=false` (bridge/veth/tun, Review Focus #1) -> `kUnknown`; `arp_type=772` (loopback) -> `kUnknown`.
  - Flag bit encoding/decoding preserves bit 0 (`host`) and maps invalid `3` -> `kUnknown`.
- [ ] **Step 2: Run test to verify failure**
  - Run: `tests\host\run_rpo_conn_type_test.bat`
  - Expected: FAIL.
- [ ] **Step 3: Implement `rpo_conn_type.{h,cpp}`, `rpo_conn_type_win.cpp` (`GetBestInterfaceEx` + `GetAdaptersAddresses`), `rpo_conn_type_posix.cpp` (connected UDP `getsockname` + `getifaddrs` + `/sys/class/net/<if>`), and add to `CMakeLists.txt` & `posix_manifest.txt`.**
- [ ] **Step 4: Run test to verify pass**
  - Run: `tests\host\run_rpo_conn_type_test.bat`
  - Expected: PASS.
- [ ] **Step 5: Commit**
  - Commit `feat(online): add cross-platform wired/wifi connection type detection`.

---

### Task 4: Pure Max Ping Policy, Record Codec & Pre-Join Probe Planner

**Files:**
- Create: `src/retail/rpo_max_ping.h`, `src/retail/rpo_max_ping.cpp`
- Modify: `src/doa4_cvars.cpp` (define `REXCVAR_DEFINE_INT32(online_create_max_ping, 0, "DOA4", "DOA ONLINE: max ping to lobby creator (0=Off, 50/100/150/200 ms)")`)
- Modify: `CMakeLists.txt`
- Test: `tests/host/rpo_max_ping_host_test.cpp`, `tests/host/run_rpo_max_ping_test.bat`, `tests/host/posix_manifest.txt`

**Interfaces:**
- Consumes: `doa4::rp::meet::Record` (`src/retail/rp_meet.h`)
- Produces:
  - `inline constexpr std::array<uint16_t, 5> kAllowedMaxPings = {0, 50, 100, 150, 200};`
  - `inline constexpr const char* kRecordKeyMaxPing = "rpo_max_ping";`
  - `bool IsAllowedMaxPing(uint16_t ms)`
  - `uint16_t SanitizeMaxPing(int32_t raw)` (maps invalid values to `0`)
  - `uint16_t StepMaxPing(uint16_t cur, int delta)` (wraps cleanly across `0, 50, 100, 150, 200`)
  - `std::string FormatMaxPingLabel(uint16_t ms)` (`"Off"`, `"50 ms"`, ..., `"200 ms"`)
  - `uint16_t ReadRecordMaxPing(const rp::meet::Record& rec)` / `void WriteRecordMaxPing(rp::meet::Record* rec, uint16_t ms)` (erases key when `0`)
  - `struct PreJoinProbeResult { bool done = false; uint16_t rtt_ms = 0xFFFF; uint8_t path = 0; };`
  - `class PreJoinProbePlanner` — pure state machine: schedules up to 5 probes at 120 ms spacing (`t = 0, 120, 240, 360, 480 ms`), finishes early on `>= 3` direct replies OR (`>= 3` relay replies AND `elapsed >= 360 ms`), hard timeout `1000 ms`; selects direct median if `>= 2` direct replies (`path = 2`), else relay median if `>= 2` relay replies (`path = 1`), else `{true, 0xFFFF, 0}`.
  - `std::string FormatPingRefusalMessage(uint16_t measured_rtt_ms, uint16_t max_ping_ms)` — returns `"Your connection speed doesn't meet the lobby criteria set by the host."` plus `"\n(Your ping: X ms / Max: Y ms)"` when `measured_rtt_ms != 0xFFFF && max_ping_ms > 0`.

- [ ] **Step 1: Write failing host test** (`tests/host/rpo_max_ping_host_test.cpp` + `.bat`) pinning:
  - `IsAllowedMaxPing`: `{0, 50, 100, 150, 200}` true; `25, 75, 250, 300, 65535` false.
  - `StepMaxPing`: `0 -> 50 -> 100 -> 150 -> 200 -> 0` and reverse.
  - `WriteRecordMaxPing` / `ReadRecordMaxPing`: `0` omits key, `50..200` round-trips, corrupt `"250"` / `"abc"` reads as `0`.
  - `PreJoinProbePlanner`: 3 direct replies finish immediately (~240–300 ms) with `path=2` and direct median even if 0 relay replies arrived; 3 relay replies wait until 360 ms before picking `path=1` so hole-punched direct gets a chance; 2 direct + 3 relay picks direct (`path=2`); 0 or 1 reply times out at 1000 ms with `{true, 0xFFFF, 0}`.
  - `FormatPingRefusalMessage`: exact copy with and without measured RTT.
- [ ] **Step 2: Run test to verify failure**
  - Run: `tests\host\run_rpo_max_ping_test.bat`
  - Expected: FAIL.
- [ ] **Step 3: Implement `rpo_max_ping.{h,cpp}`, add `online_create_max_ping` cvar in `src/doa4_cvars.cpp`, update `CMakeLists.txt` and `posix_manifest.txt`.**
- [ ] **Step 4: Run test to verify pass**
  - Run: `tests\host\run_rpo_max_ping_test.bat`
  - Expected: PASS.
- [ ] **Step 5: Commit**
  - Commit `feat(online): add pure Max Ping policy and pre-join probe planner`.

---

### Task 5: Go `d4ro-server` — ConnType, Room Max Ping, Host Migration, Pre-Join Permits & `ROOM_REJOIN`

**Files:**
- Modify: `server/internal/rooms/rooms.go`, `server/internal/rooms/rooms_test.go`
- Modify: `server/internal/udpside/udpside.go`, `server/internal/udpside/udpside_test.go`
- Modify: `server/internal/reqside/serve.go`, `server/internal/reqside/serve_test.go`
- Modify: `server/internal/app/app.go` (wire `udpside` permit store into `reqside`)
- Modify: `server/e2e_test.go`

**Interfaces:**
- Consumes: Task 2 Go `wire` structs/constants.
- Produces:
  - `rooms.Member.ConnType uint8` (copied into `wire.Member.Flags` bits 1..2 by `reqside.queueMembersLocked`).
  - `rooms.Table`:
    - Parses & validates `"rpo_max_ping"` in `CreateWhy` (`{0, 50, 100, 150, 200}`; invalid -> `StatusRefused`).
    - `ClaimWhy` **preserves** existing `r.maxPingMs` and re-injects `"rpo_max_ping"` into stored `r.record` (User Decision 2A; Review Focus #3).
    - `ProbeTarget(sid, joiner) (maxPingMs uint16, hostNumber uint32, bypass bool, status uint8)` — returns `bypass=true` (`maxPingMs=0`) if `r.maxPingMs == 0 || r.hostAbsent || r.hasValidInvite(joiner, now)` (User Decision 3A; Review Focus #3 & #5).
    - `JoinWithToken(m Member, sid [8]byte, token [16]byte) ([16]byte, uint8, uint64)` — verifies `token == r.token` and joins without ping check (Review Focus #4).
  - `udpside.Side`:
    - `IssuePreProbePermit(sid [8]byte, joiner, host uint32, maxPingMs uint16) ([16]byte, bool)` (bounded 256 active permits, 10 s TTL).
    - `ConsumePreProbePermit(token [16]byte, sid [8]byte, joiner, host uint32) (relayRtts []uint32, ok bool)` (single-use).
    - Handles `KindPreProbe` (stamps `peer_ip`/`peer_port` from `joiner`'s registered UDP endpoint, records send time, forwards to `host`) and `KindPrePong` (records server-observed relay RTT, forwards to `joiner`).
  - `reqside.Server`:
    - `TypeConnTypeSet`: updates `c.connType` (and re-pushes `MEMBERS` if currently in a room).
    - `TypeRoomJoin`: if `!bypass`, returns `StatusProbeRequired (12)` (Review Focus #2).
    - `TypeRoomProbeReq`: validates room & slot availability, issues permit via `udpside` if `!bypass`, replies `TypeRoomProbeGrant` with `host_number`, `host_ip`, `host_port`, `probe_token`.
    - `TypeRoomJoinPing`: consumes permit, validates admission (`path == 1` uses server-observed relay median if `>= 2` samples else `measured_rtt_ms`; `path == 2` accepts valid permit if `measured_rtt_ms > 0 && measured_rtt_ms <= maxPingMs`; `path == 0` / `0xFFFF` -> `StatusPingTooHigh (11)`), admits via `rooms.Join` on pass.
    - `TypeRoomRejoin`: calls `rooms.JoinWithToken`.

- [ ] **Step 1: Write failing Go unit & e2e tests** across `rooms_test.go`, `udpside_test.go`, `serve_test.go`, `e2e_test.go`:
  - `ConnTypeSet` propagates into `MEMBERS` flags bits 1..2 while preserving bit 0 (`host`).
  - `CreateWhy` accepts `{0, 50, 100, 150, 200}` and rejects `"250"` / `"75"`.
  - `ClaimWhy` preserves original `maxPingMs` + `"rpo_max_ping"` in `ROOM_LIST`, and `ProbeTarget` targets the new session host (Review Focus #3); while `hostAbsent`, `ProbeTarget` bypasses.
  - Plain `ROOM_JOIN` on a ping-capped room returns `StatusProbeRequired (12)` (Review Focus #2), except for an invited friend (`HasValidInvite`) who joins immediately (Review Focus #5).
  - Pre-join UDP permit stamps joiner `ip:port` on relayed `KindPreProbe`, tracks relay RTT on `KindPrePong`, rejects spoofed low relay `measured_rtt_ms` when server observed higher relay RTT, accepts direct `path=2` under cap, rejects `> maxPingMs` and timeout `0xFFFF` with `StatusPingTooHigh (11)`, and rejects permit replay.
  - `TypeRoomRejoin` succeeds with matching 128-bit room token without probing, and refuses wrong token (Review Focus #4).
- [ ] **Step 2: Run Go tests to verify failure**
  - Run: `go test ./...` (in `server/`)
  - Expected: FAIL.
- [ ] **Step 3: Implement changes** in `rooms.go`, `udpside.go`, `serve.go`, and `app.go`.
- [ ] **Step 4: Run full Go test suite with race detector**
  - Run: `go test -race ./...` (in `server/`)
  - Expected: PASS (all packages green).
- [ ] **Step 5: Commit**
  - Commit `feat(server): enforce creator Max Ping pre-join probes, conn type flags, and token rejoin`.

---

### Task 6: Client Networking (`rpo::Carrier` Hole-Punch Probe + `rpo::Client`/`rpo::live` & Friends Preflight)

**Files:**
- Modify: `src/retail/rpo_client.{h,cpp}` (allow TCP types `94, 96..99`, auto-post `ConnTypeSet` on sign-in/reconnect)
- Modify: `src/retail/rpo_carrier.{h,cpp}` (`BeginPreJoinProbe`, `PollPreJoinProbe`, `CancelPreJoinProbe`, creator `KindPreProbe` responder + two-way hole punch)
- Modify: `src/retail/rpo_live.{h,cpp}` (`ConnTypeOfXuid`, `"rpo_max_ping"` on `BeginCreate`, `BeginJoin`/`FinishJoin` probe orchestration + `StatusProbeRequired` fallback, `TakePingRefusal`, Step 6 `TypeRoomRejoin`, `FriendsBeginJoin` preflight probe)
- Modify: `src/doa4_friends_tab.cpp` (surface preflight ping refusal message in Friends tab without closing menu)
- Modify: `tests/host/rpo_carrier_host_test.cpp`, `tests/host/rpo_live_rooms_host_test.cpp`

**Interfaces:**
- Consumes: Task 2 (`rpo_wire`), Task 3 (`rpo_conn_type`), Task 4 (`rpo_max_ping`).
- Produces:
  - `Carrier::BeginPreJoinProbe(uint32_t host_number, np::rules::Endpoint host_ep, wire::Token probe_token)`
  - `PreJoinProbeResult Carrier::PollPreJoinProbe()` / `void Carrier::CancelPreJoinProbe()`
  - `ConnType rpo::live::ConnTypeOfXuid(uint64_t xuid)`
  - `struct PingRefusal { uint16_t measured_rtt_ms = 0xFFFF; uint16_t max_ping_ms = 0; };`
  - `std::optional<PingRefusal> rpo::live::TakePingRefusal()`
  - `void rpo::live::SetCreateMaxPing(uint16_t ms)` / `uint16_t rpo::live::CreateMaxPing()`

- [ ] **Step 1: Add failing host tests** in `rpo_carrier_host_test.cpp` and `rpo_live_rooms_host_test.cpp`:
  - `Carrier`: creator receives server-relayed `KindPreProbe` with `peer_ip:peer_port` -> echoes `KindPrePong` to server AND sends up to 2 direct hole-punch `KindPrePong` packets to `peer_ip:peer_port` without touching `members_` or inbound game ring; joiner's `BeginPreJoinProbe` completes on 3 direct replies with direct median; rate-limit caps creator pre-probe replies at 30/s.
  - `rpo::live`: `MEMBERS` flags populate `ConnTypeOfXuid`; `BeginJoin` skips probing when `max_ping_ms == 0`; `BeginJoin` probes on `max_ping_ms > 0` and on `StatusProbeRequired (12)` fallback (Review Focus #2); `FinishJoin` latches `TakePingRefusal` on `StatusPingTooHigh (11)`; OnFrame Step 6 sends `TypeRoomRejoin` with room token (Review Focus #4); `FriendsBeginJoin` runs preflight probe for uninvited ping-capped rooms and aborts before `on_ready_close_menu()` on refusal, while bypassing probe when `kLookupFlagHasInvite` is set (Review Focus #5).
- [ ] **Step 2: Run host tests to verify failure**
  - Run: `tests\host\run_rpo_carrier_test.bat` and `tests\host\run_rpo_live_rooms_test.bat`
  - Expected: FAIL.
- [ ] **Step 3: Implement `rpo_client`, `rpo_carrier`, `rpo_live`, and `doa4_friends_tab` changes** (ensure `held_until_ms` extends cleanly for the 1 s probe window and `CancelPreJoinProbe` runs on abandon/clear).
- [ ] **Step 4: Run host tests to verify pass**
  - Run: `tests\host\run_rpo_carrier_test.bat`, `tests\host\run_rpo_live_rooms_test.bat`, `tests\host\run_rpo_live_start_test.bat`, `tests\host\run_friends_view_test.bat`
  - Expected: PASS.
- [ ] **Step 5: Commit**
  - Commit `feat(online): wire pre-join hole-punch probing, conn types, token rejoin, and Friends preflight`.

---

### Task 7: Fight HUD Wired / Wi-Fi Icons (`NetOverlay` + `ui_StepFightHudSidePanels` Hook)

**Files:**
- Create: `src/retail/rpo_fight_conn_hud.h`, `src/retail/rpo_fight_conn_hud.cpp`, `src/retail/rpo_fight_conn_hud_hooks.cpp`
- Modify: `src/doa4_overlay_paint.h` (add `FightConnHud` snapshot to `overlay_paint::Content`)
- Modify: `src/doa4_display.{h,cpp}` (add pure `VirtualToDisplayPos` / `FightConnIconLayoutFor` respecting `present_letterbox` & ultrawide)
- Modify: `src/doa4_net_overlay.cpp` (draw crisp vector Ethernet + 3-arc Wi-Fi icons via `ImDrawList` with dark outline)
- Modify: `src/dead_or_alive_4_app.h` (poll `rpo::fight_conn_hud::Published()` into `overlay_paint::Content` and `want`)
- Modify: `CMakeLists.txt`
- Test: `tests/host/rpo_fight_conn_hud_host_test.cpp`, `tests/host/run_rpo_fight_conn_hud_test.bat`, `tests/host/display_host_test.cpp`, `tests/host/overlay_paint_host_test.cpp`, `tests/host/posix_manifest.txt`

**Interfaces:**
- Consumes: `doa4::rpo::live::ConnTypeOfXuid(uint64_t)` (Task 6), `doa4::display::PictureRect` (`doa4_display.h`).
- Produces:
  - `struct doa4::rpo::fight_conn_hud::SlotIcon { uint8_t conn_type = 0; float virt_x = 0.0f; float virt_y = 0.0f; float virt_size = 18.0f; bool visible = false; };`
  - `struct doa4::rpo::fight_conn_hud::Snapshot { std::array<SlotIcon, 4> slots{}; bool operator==(const Snapshot&) const = default; };`
  - `void Publish(const Snapshot& snap, uint64_t now_ms)` / `Snapshot Published(uint64_t now_ms)` (200 ms staleness TTL like `rpo_ready.cpp`).
  - Pure placement helper `ComputeFightConnSlots(...)` mapping active left/right (and Tag partner) fighter XUIDs + HUD gamertag draw bounds to `Snapshot`.

- [ ] **Step 1: Verify DOA4's fight HUD gamertag text draw call** inside `sub_823CCD48` (`dead_or_alive_4_recomp.42.cpp:2951`) and its callees so we capture the exact left/right (and Tag) gamertag screen coordinates and hide flags (pause `0x82FCCC3F`, intro/KO HUD fade).
- [ ] **Step 2: Write failing host tests** (`rpo_fight_conn_hud_host_test.cpp`, plus cases in `display_host_test.cpp` and `overlay_paint_host_test.cpp`):
  - Single 1v1: P1 Wired + P2 Wi-Fi produces 2 visible slots at left/right gamertag anchors; `kUnknown` produces `visible=false`.
  - 2v2 Tag: populates active fighter + partner slots for both sides; spectator sees both sides' icons identically.
  - Stale snapshot (>200 ms) or paused/non-fight returns empty `Snapshot{}`.
  - `FightConnIconLayoutFor` maps 1280×720 virtual coords accurately on 16:9 (`1920×1080`), 16:10 letterboxed (`1280×800`), and 21:9 ultrawide (`2560×1080`).
- [ ] **Step 3: Run tests to verify failure**
  - Run: `tests\host\run_rpo_fight_conn_hud_test.bat`, `tests\host\run_display_test.bat`, `tests\host\run_overlay_paint_test.bat`
  - Expected: FAIL.
- [ ] **Step 4: Implement `rpo_fight_conn_hud.{h,cpp}`, `rpo_fight_conn_hud_hooks.cpp`, `doa4_display`, `doa4_overlay_paint.h`, `doa4_net_overlay.cpp` (vector Ethernet plug & 3-arc Wi-Fi icons via `ImDrawList`), `dead_or_alive_4_app.h`, `CMakeLists.txt`, and `posix_manifest.txt`.**
- [ ] **Step 5: Run host tests to verify pass**
  - Run: `tests\host\run_rpo_fight_conn_hud_test.bat`, `tests\host\run_display_test.bat`, `tests\host\run_overlay_paint_test.bat`
  - Expected: PASS.
- [ ] **Step 6: Commit**
  - Commit `feat(hud): render Wired/Wi-Fi icons beside fighter names during online matches`.

---

### Task 8: Native DOA4 Lobby Ready-Up Rules Display

**Files:**
- Create: `src/retail/rpo_lobby_rules.h`, `src/retail/rpo_lobby_rules.cpp`, `src/retail/rpo_lobby_rules_hooks.cpp`
- Modify: `CMakeLists.txt`
- Test: `tests/host/rpo_lobby_rules_host_test.cpp`, `tests/host/run_rpo_lobby_rules_test.bat`, `tests/host/posix_manifest.txt`

**Interfaces:**
- Produces:
  - `struct doa4::rpo::lobby_rules::Rules { uint8_t game_mode; uint8_t battle_type; uint8_t rounds_filled; uint8_t rounds_max; uint8_t life_gauge; uint8_t time_limit; };`
  - `Rules DecodeRoomRules(std::span<const uint8_t> settings_block_38)` (replicates `sub_824D2810` lines 5077–5092 & 5563–5586: zeroes `battle_type` & `rounds` for Team=2 / Survival=3, computes `rounds_max = (mode != 2 && mode != 3 && battle_type == 1) ? 2 : 3`, clamps indices safely).
  - `bool ShouldDrawLobbyRules(bool online, bool in_room, bool lobby_active, bool dialog_open, bool room_menu_open, bool settings_panel_open)`
  - `struct RulesCardLayout` — pure 1280×720 virtual coordinates for the compact native box (`sub_824DAD50`), labels (`sub_823BB568`), and sprites (`sub_823BB340`), asserting bottom edge `< 590.0f` (`< 82%` of 720p, clear of `NetOverlay` ready prompt at `88%`).

- [ ] **Step 1: Inspect `sub_8239D4C8` (`ui_RoomDrawModeStatusCounts`) & `sub_824D2810` string/sprite tables** in `generated/default/` to confirm exact sprite IDs (`0xB0081`/`0xB0082`, `0xB0083`/`0xB0084`, mode/battle/timer icon tables at `r28+32/+80/+104/+156/+192`) and localized label tables (`r20+14880/+14912/+14944`) plus open screen region on the lobby ready-up screens.
- [ ] **Step 2: Write failing host test** (`tests/host/rpo_lobby_rules_host_test.cpp` + `.bat`):
  - `DecodeRoomRules` for Winner-Stays Single 3-round, Tag 2-round (`rounds_max == 2`), Team Battle (`battle_type == 0`, `rounds == 0`), Survival, out-of-range byte clamping.
  - `ShouldDrawLobbyRules` false whenever offline, not in room, `!lobby_active`, `dialog_open`, `room_menu_open`, or `settings_panel_open`.
  - `ComputeRulesCardLayout` stays strictly inside 1280×720 safe bounds and above `y = 590.0f` (`82%`).
- [ ] **Step 3: Run test to verify failure**
  - Run: `tests\host\run_rpo_lobby_rules_test.bat`
  - Expected: FAIL.
- [ ] **Step 4: Implement `rpo_lobby_rules.{h,cpp}`, `rpo_lobby_rules_hooks.cpp` (hooking `sub_8239D4C8` with saved/restored `PPCContext` & host CSR and a temporary guest stack frame, calling `sub_824DAD50`, `sub_82388170`, `sub_823BB568`, `sub_823BB340`), update `CMakeLists.txt` and `posix_manifest.txt`.**
- [ ] **Step 5: Run test to verify pass**
  - Run: `tests\host\run_rpo_lobby_rules_test.bat`
  - Expected: PASS.
- [ ] **Step 6: Commit**
  - Commit `feat(lobby): draw native in-game rules card on lobby ready-up screen`.

---

### Task 9: Create Lobby "Max Ping" Menu Row & Native Join Rejection Dialog

**Files:**
- Create: `src/retail/rpo_max_ping_hooks.cpp`
- Modify: `src/retail/rpo_max_ping.{h,cpp}` (add pure menu navigation/row helper `CreateLobbyMaxPingMenuState` + UTF-16BE dialog formatter)
- Modify: `CMakeLists.txt`
- Modify: `tests/host/rpo_max_ping_host_test.cpp`

**Interfaces:**
- Consumes: Task 4 (`rpo_max_ping`), Task 6 (`rpo::live::SetCreateMaxPing`, `TakePingRefusal`).
- Produces:
  - Guest hooks on `UiRoomSettingsPage` (`0x82E6FDE4`): step/input (`sub_824AC578`), draw (`sub_824A6158` when `ctx.r3 == 0x82E6FDE4`), confirm (`sub_824AD8C0`) — adds the 17th native row (**"Max Ping"** cycling `Off / 50 ms / 100 ms / 150 ms / 200 ms`, Left/Right with native SFX `0xBC`, help text `"Set the maximum ping allowed to join this lobby."`), syncs value to `rpo::live::SetCreateMaxPing` & `online_create_max_ping` cvar on confirm.
  - Guest hook on `sub_823B2578` (following `rp_board_ui_hooks.cpp` / `rpo_promo_hooks.cpp`): when `rpo::live::TakePingRefusal()` returns a latched refusal right after a failed join, swaps `r6` to a guest UTF-16BE buffer containing `FormatPingRefusalMessage(measured, max)`.

- [ ] **Step 1: Inspect `UiRoomSettingsPage` (`0x82E6FDE4`) row list & draw layout** in `generated/default/` (`sub_824AC578`, `sub_824A6158`, `sub_824AD8C0`, and row 15 `Flag` item object) to verify exact scroll/row-16 insertion coordinates, up/down wrap between row 15 (`Flag`) -> row 16 (`Max Ping`) -> row 0 (`Create`), and native help-bar update.
- [ ] **Step 2: Add failing host tests** in `tests/host/rpo_max_ping_host_test.cpp`:
  - Up/Down navigation transitions cleanly `15 <-> 16 <-> 0`.
  - Left/Right on row 16 steps `0 <-> 50 <-> 100 <-> 150 <-> 200` and requests SFX `0xBC`.
  - UTF-16BE encoder produces null-terminated big-endian units matching `"Your connection speed doesn't meet the lobby criteria set by the host."` (+ ping detail line).
- [ ] **Step 3: Run host test to verify failure**
  - Run: `tests\host\run_rpo_max_ping_test.bat`
  - Expected: FAIL.
- [ ] **Step 4: Implement pure menu helpers in `rpo_max_ping.{h,cpp}`, guest hooks in `rpo_max_ping_hooks.cpp`, and register in `CMakeLists.txt`.**
- [ ] **Step 5: Run host test to verify pass**
  - Run: `tests\host\run_rpo_max_ping_test.bat`
  - Expected: PASS.
- [ ] **Step 6: Commit**
  - Commit `feat(lobby): add native Max Ping row to Create Lobby and ping-refusal dialog`.

---

### Task 10: Full Build, Rollback Announce Audit & End-to-End Verification

**Files:**
- Modify (if needed): `src/rollback/announce_sites.txt` (only if `test_rollback_patch.py` reports any new guest memory read/write annotations needed).

- [ ] **Step 1: Configure & build `dead_or_alive_4.exe`** in `C:\Users\fsop1\doa4\wt-online-lobby-ux` against `C:\Users\fsop1\doa4\sdk-issue74-savestate-perf` (`-DREXGLUE_SKIP_CODEGEN=ON`).
  - Expected: Clean 0-error build of `dead_or_alive_4.exe`.
- [ ] **Step 2: Run rollback patch & announce-site hygiene check**
  - Run: `python tools/test_rollback_patch.py`
  - Expected: PASS (all checks green).
- [ ] **Step 3: Run all new and related C++ host tests**
  - Run: `spectator_camera_toggle`, `rpo_wire`, `rpo_conn_type`, `rpo_max_ping`, `rpo_carrier`, `rpo_live_rooms`, `rpo_live_start`, `rpo_fight_conn_hud`, `rpo_lobby_rules`, `rpo_ready`, `display`, `overlay_paint`, `friends_view`, `online_chat`.
  - Expected: Every test exits `0`.
- [ ] **Step 4: Run full Go server test suite**
  - Run: `go test -race ./...` (in `server/`)
  - Expected: PASS (`ok` across all packages including `e2e_test.go`).
- [ ] **Step 5: Run `--costume-probe-server` headless smoke test**
  - Run: `dead_or_alive_4.exe --costume-probe-server`
  - Expected: Clean exit code `0`.
- [ ] **Step 6: Commit any final `announce_sites.txt` updates** and verify `git status` is clean.
