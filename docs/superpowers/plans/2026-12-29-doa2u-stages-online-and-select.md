# DOA2U Stages Online, Two-Row Stage Select, & Create Lobby Grid Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Enable DOA2U imported stages in DOA ONLINE rooms (with automatic room-wide compatibility detection, an optional Create Lobby "DOA2U Stages: Required" gate, full rollback netcode, and unranked-with-Zack-Cash settlement), move DOA2U stages onto a dedicated Up/Down row off DOA4's `RANDOM` slot, and fix Create Lobby's 2-column directional navigation.

**Architecture:** Approach A adds `STAGES_SET` (101) and `MEMBER_STAGES` (102) to `kProto = 3` (`d4ro` TCP) so `d4ro` pushes each room member's `(name, stages_version, sha256_fingerprint)` strictly ahead of `MEMBERS`, authoritatively gates `rpo_doa2u_stages="1"` rooms and active-bout Optional rooms (`ROOM_START` → `ROOM_END`), annotates per-viewer `rpo_doa2u_compat="0"` on `ROOM_LIST`, and validates `kMatchStartFlagUnrankedStage` (`1u << 1`) for unranked-with-Zack-Cash settlement. On the client, pure SDK-free modules own virtual stage IDs (`0x40..0x7E`), two-row Stage Select state, 2-column Create Lobby browse/edit navigation, and DOA2U rollback snapshots (`HostSnap`), wired into DOA4's guest hooks with `DOA4_RB_ANNOUNCE` coverage and deterministic online snowman hashing.

**Tech Stack:** Go (`server/` `d4ro` TCP/UDP server, `go test`), C++23 (`clang-cl` / CMake `dead_or_alive_4` & `dead_or_alive_4_rb`, SDK-free Windows + POSIX host tests), Python 3 (`tools/rpo_vectors_to_inc.py`, `tests/tools/`).

**Spec:** `docs/superpowers/specs/2026-12-29-doa2u-stages-online-and-select-design.md`

---

## Global Constraints

- **Wire compatibility:** Keep `kProto = 3` additive. Bump dev `kBuildId` in `src/retail/rpo_config.h` from `"m1-dev5"` to `"m1-dev6"` (release builds continue using `DOA4_NETPLAY_VERSION` `"0.4.49"`). `CATALOG_SET` (21) / `MEMBER_CATALOG` (53) remains 100% untouched and opaque to `d4ro`.
- **Wire constants & limits:** `TypeStagesSet = 101`, `TypeMemberStages = 102`, `MaxStages = 32`, `MaxStageName = 32` (ASCII `[a-z0-9_]`, `1..32` chars, strictly sorted ascending, unique, `stages_version > 0`, 32-byte SHA-256 `fingerprint` of `stage_dat.bin + motion.bin`), `StatusDoa2uStagesRequired = 13`, `RoomLookupStatusDoa2uStagesRequired = 5`, `MatchStartFlagUnrankedAlpha = 1 << 0`, `MatchStartFlagUnrankedStage = 1 << 1`, `MatchStartFlagsMask = 0x03`, `rpo_doa2u_stages` (`"1"` / omitted), `rpo_doa2u_compat` (server-synthesized `"0"` / omitted, stripped from client `ROOM_CREATE`/`ROOM_CLAIM`).
- **Virtual stage IDs:** `0x40..0x7E` (high bit 0 so bit 7 of `0x833FC06E` stays free for hazards off; `0x40` = Frozen Peaks Upper Blizzard, `0x41` = Upper Clear, `0x42` = Lower Blue Cave, `0x43` = New Zack Island, `0x44` = The Aquarium, `0x45..0x7D` = future stages, `0x7E` = `DOA2U RANDOM` on Stage Select only). Retail `0xFF` never rolls a DOA2U stage; `0x7E` never rolls a retail stage.
- **Online gating & replays:** Legacy direct netplay (`doa4::np::Online()`) keeps DOA2U stages disabled. "Save Replay" stays suppressed on DOA2U stages offline and online. Zero game bytes or copyrighted assets in the repo.
- **Copy pinned by spec:**
  - Join/Lookup refusal: `"This lobby requires DOA2U stages. Import DOA2U stages in Extras to join."`
  - Create Lobby unimported help text: `"Import DOA2U stages in Extras to require them for this lobby."`
  - First-time `DOA2U Stages: Required` notice: `"Matches on DOA2U stages are unranked and will not count for grade points or leaderboard stats.\nYou will still earn Zack Cash as normal."`
- **Codebase hygiene:** No `bgm`/`\badx`/`doa2u_adx` tokens in `src/doa4_doa2u_*` (`tests/tools/test_stage_wiring.py`); no `.string()`/`generic_string()`/`fopen`/`CreateFileA` on paths in `src/doa4_doa2u_stage*`; every guest-memory write in `src/**` must satisfy `src/rollback/announce_sites.txt` (`tests/tools/test_rb_announce_sites.py`); every new `tests/host/run_<name>_test.bat` must have its exact matching line in `tests/host/posix_manifest.txt` (`tests/tools/test_release_tools.py`).
- **Shell rule (Windows PowerShell 5.1):** Use `;` (never `&&`/`||`) and single-quoted here-strings `@'...'@ | git commit -F -` for commits.

## Review Focus

1. **Partial-importer or outdated-fingerprint spectator joining mid-bout in an Optional room:** In an Optional room where `ROOM_START` snapshotted shared stages `{A, B, C}`, a joiner carrying only `{A, B}` or a mismatched fingerprint for `A` tries `ROOM_LOOKUP` (friend invite) or `ROOM_JOIN` during select/load/fight — `d4ro` must refuse with `RoomLookupStatusDoa2uStagesRequired` (5) / `StatusDoa2uStagesRequired` (13) until `ROOM_END`, and allow freely once `ROOM_END` clears `activeSharedStages` *(pinned in Task 2)*.
2. **Create Lobby edit-mode B-cancel vs browse-mode B-cancel and unimported-host guard:** Pressing B while editing `Max Ping` / `Alpha-152` / `DOA2U Stages` must revert the value and return to browsing on the same widget (never exiting Create Lobby), while pressing A/Left/Right on `DOA2U Stages` when the host has no imported stages must never enter edit mode or flip to `Required` *(pinned in Task 5)*.
3. **Mid-select TCP `MEMBERS` / `MEMBER_STAGES` arrival during Shared Select lockstep:** An asynchronous `MEMBERS` or `MEMBER_STAGES` push arriving *after* Stage Select initialized must never mutate Row 1 or move the cursor mid-select (preventing Shared Select lockstep divergence); only the next bout's `OnStageListInit` reflects the updated roster *(pinned in Task 3)*.
4. **Rollback crossing the Frozen Peaks GL1 → GL2 cliff transition boundary:** Rewinding from GL2 (`active_tier == 1`, crystal broken) back to a GL1 snapshot (`active_tier == 0`, `gl1_on_cliff_slope == true`, rim walls off) must restore GL1 tier/collision/vtable/env/rim state and unbreak the GL2 crystal without corrupting Tatami or leaving stale GL2 collision *(pinned in Task 7)*.
5. **Re-entering Stage Select with a stale virtual ID (`0x42` / `0x44` / `0x7E`) after a non-importer joins between bouts:** `NormalizeStageSelectEntry` must reset `DAT_8310b710` back to `0xFF` on Row 0 (and call `RestoreTatami`) when the new bout's shared DOA2U list lacks that base stage, and normalize `0x41`/`0x42` → `0x40` on Row 1 when `frozen_peaks` is still shared *(pinned in Task 3 & Task 6)*.

---

## File Structure Overview

- **Wire & build ID (Task 1):**
  - Modify: `server/internal/wire/tcp.go`, `server/internal/wire/wire_test.go`, `server/testdata/wire_vectors.json`
  - Modify: `src/retail/rpo_wire.h`, `src/retail/rpo_wire.cpp`, `tests/host/rpo_wire_vectors.inc`, `tests/host/rpo_wire_host_test.cpp`
  - Modify: `src/retail/rpo_config.h`, `src/retail/rpo_delay.h`, `tools/rpo_probe.py`, `tools/rp_pair.py`, `tests/host/rpo_client_host_test.cpp`, `tests/host/rp_switch_host_test.cpp`, `tests/tools/test_np_tools.py`
- **`d4ro` Go server (Task 2):**
  - Modify: `server/internal/rooms/rooms.go`, `server/internal/rooms/rooms_test.go`
  - Modify: `server/internal/matches/matches.go`, `server/internal/matches/matches_test.go`
  - Modify: `server/internal/reqside/serve.go`, `server/internal/reqside/friends.go`, `server/internal/reqside/serve_test.go`, `server/internal/reqside/friends_test.go`
- **Pure DOA2U stage core (Task 3 — SDK-free, Windows + POSIX host-tested):**
  - Create: `src/doa4_doa2u_stage_ids.h` (header-only virtual stage registry `0x40..0x7E`, `StageDigest`, `ComputeRoomSharedStages`, `ParseFingerprintHex`)
  - Create: `src/doa4_doa2u_stage_select.h`, `src/doa4_doa2u_stage_select.cpp` (two-row Stage Select model, row switch `0xFF ↔ 0x7E`, Frozen Peaks variant cycling, roster snapshot stability, `DOA2U RANDOM` roll)
  - Create: `src/doa4_doa2u_stage_rollback.h` (header-only POD `RollbackSnap` & `FighterTrackSnap` for `HostSnap`)
  - Modify: `src/doa4_doa2u_stage_gate.h`, `src/doa4_doa2u_stage_snowman.h`, `CMakeLists.txt`, `tests/host/posix_manifest.txt`
  - Create: `tests/host/doa2u_stage_ids_host_test.cpp`, `tests/host/run_doa2u_stage_ids_test.bat`, `tests/host/doa2u_stage_select_host_test.cpp`, `tests/host/run_doa2u_stage_select_test.bat`
  - Modify: `tests/host/doa2u_stage_gate_host_test.cpp`, `tests/host/doa2u_stage_snowman_host_test.cpp`
- **Client `rpo::Client` & `rpo::live` stage transport & room compatibility (Task 4):**
  - Modify: `src/retail/rpo_client.h`, `src/retail/rpo_client.cpp`
  - Modify: `src/retail/rpo_max_ping.h`, `src/retail/rpo_max_ping.cpp` (`rpo_doa2u_stages`, `rpo_doa2u_compat`, `JoinRefusal::doa2u_stages_required`, `QuickMatchResults` incompatible exclusion)
  - Modify: `src/retail/rpo_live.h`, `src/retail/rpo_live.cpp`
  - Modify: `tests/host/rpo_fake_server.h`, `tests/host/rpo_client_host_test.cpp`, `tests/host/rpo_live_rooms_host_test.cpp`, `tests/host/rpo_max_ping_host_test.cpp`
- **Create Lobby 2-column browse/edit grid, Row 18, notice modal, & Lobby Rules card (Task 5):**
  - Modify: `src/retail/rpo_max_ping.h`, `src/retail/rpo_max_ping.cpp`, `src/retail/rpo_max_ping_hooks.h`, `src/retail/rpo_max_ping_hooks.cpp`
  - Modify: `src/retail/rpo_lobby_rules.h`, `src/retail/rpo_lobby_rules.cpp`, `src/retail/rpo_lobby_rules_hooks.cpp`
  - Modify: `src/doa4_cvars.cpp`, `src/dead_or_alive_4_app.h`
  - Modify: `tests/host/rpo_max_ping_host_test.cpp`, `tests/host/rpo_lobby_rules_host_test.cpp`, `tests/host/np_handoff_host_test.cpp`
- **Live game Stage Select hooks, virtual stage ID resolution, startup fingerprint wiring, & unranked-with-Zack-Cash (Task 6):**
  - Modify: `src/doa4_doa2u_stages.h`, `src/doa4_doa2u_stages.cpp`, `src/doa4_doa2u_stage_library.h`, `src/doa4_doa2u_stage_library.cpp`
  - Modify: `src/doa4_stage_tiers_hooks.cpp`, `src/doa4_suits_hooks.cpp`, `src/dead_or_alive_4_app.h`, `src/retail/rpo_economy_hooks.cpp`
  - Modify: `tests/tools/test_stage_wiring.py`
- **Full rollback integration & write-announce audit (Task 7):**
  - Modify: `src/rollback/rb_host_ring.h`, `src/rollback/rb_driver_glue.cpp`, `src/rollback/rb_rung2_glue.cpp`
  - Modify: `src/doa4_doa2u_stages.h`, `src/doa4_doa2u_stages.cpp`, `src/doa4_doa2u_stage_restore.h`, `src/doa4_doa2u_stage_guards.h`, `src/doa4_doa2u_vbuf_ring.h`
  - Modify: `src/rollback/announce_sites.txt`
  - Modify: `tests/host/rb_host_ring_host_test.cpp`, `tests/host/doa2u_stage_restore_host_test.cpp`
- **Full verification & live play-test (Task 8):**
  - Run full CMake builds, Go suites, Windows host tests, Python tool suites, and offline / 2-copy / 3-copy DOA ONLINE checks.

---

### Task 1: Wire Protocol (`STAGES_SET` 101, `MEMBER_STAGES` 102, Statuses 13 & 5, `UnrankedStage`) + Dev `kBuildId` Bump

**Files:**
- Modify: `server/internal/wire/tcp.go` (constants around `:72-186`, `MatchStartEx` around `:2122-2175`, append `StageEntry`, `StagesSet`, `MemberStages`)
- Modify: `server/internal/wire/wire_test.go` (`samples()`, `TestTypeNumbersFollowWire`, `TestLobbyUxConstantsAndLayouts`, `TestPromoPresentClaimAndMatchStartEx`, new `TestStagesSetAndMemberStages`)
- Modify: `server/testdata/wire_vectors.json` (regenerated via `go test -update`)
- Modify: `src/retail/rpo_wire.h`, `src/retail/rpo_wire.cpp`
- Modify: `tests/host/rpo_wire_vectors.inc` (regenerated via `tools/rpo_vectors_to_inc.py`)
- Modify: `tests/host/rpo_wire_host_test.cpp`
- Modify: `src/retail/rpo_config.h:10,63`, `src/retail/rpo_delay.h:82`, `tools/rpo_probe.py`, `tools/rp_pair.py`, `tests/host/rpo_client_host_test.cpp:160`, `tests/host/rp_switch_host_test.cpp:154,160`, `tests/tools/test_np_tools.py`

**Interfaces:**
- Consumes: Existing `kProto = 3` framing and `MatchStartEx` codec in `server/internal/wire/tcp.go` and `src/retail/rpo_wire.h`.
- Produces:
  - Go `wire`:
    - `TypeStagesSet uint8 = 101`, `TypeMemberStages uint8 = 102`
    - `MaxStages = 32`, `MaxStageName = 32`
    - `StatusDoa2uStagesRequired uint8 = 13`, `RoomLookupStatusDoa2uStagesRequired uint8 = 5`
    - `MatchStartFlagUnrankedStage uint8 = 1 << 1`, `MatchStartFlagsMask uint8 = 0x03`
    - `type StageEntry struct { Name string; StagesVersion uint32; Fingerprint [32]byte }`
    - `type StagesSet struct { Stages []StageEntry }` (`Marshal() []byte`, `UnmarshalStagesSet([]byte) (StagesSet, error)`)
    - `type MemberStages struct { Sid [8]byte; Number uint32; Stages []StageEntry }` (`Marshal() []byte`, `UnmarshalMemberStages([]byte) (MemberStages, error)`)
  - C++ `doa4::rpo::wire`:
    - `kTypeStagesSet = 101`, `kTypeMemberStages = 102`, `kMaxStages = 32`, `kMaxStageName = 32`
    - `kStatusDoa2uStagesRequired = 13`, `kRoomLookupStatusDoa2uStagesRequired = 5`
    - `kMatchStartFlagUnrankedStage = 1u << 1`, `kMatchStartFlagsMask = 0x03u`
    - `struct StageEntry { std::string name; uint32_t stages_version = 0; std::array<uint8_t, 32> fingerprint{}; };`
    - `struct StagesSet { std::vector<StageEntry> stages; };`
    - `struct MemberStages { Sid sid{}; uint32_t number = 0; std::vector<StageEntry> stages; };`
    - `Bytes Encode(const StagesSet&)`, `std::optional<StagesSet> DecodeStagesSet(std::span<const uint8_t>)`
    - `Bytes Encode(const MemberStages&)`, `std::optional<MemberStages> DecodeMemberStages(std::span<const uint8_t>)`
  - `doa4::rpo::kBuildId == "m1-dev6"` (default & test builds).

- [ ] **Step 1: Write failing Go wire tests in `server/internal/wire/wire_test.go`**

Add `stages_set` (type 101, 2 sorted entries `"aquarium"` & `"frozen_peaks"`), `stages_set_empty` (type 101, 0 entries), and `member_stages` (type 102, 2 sorted entries) to `samples()`, add types `101, 102` to `TestTypeNumbersFollowWire`, update `TestPromoPresentClaimAndMatchStartEx` so `MatchStartFlagUnrankedStage` (`0x02`) and `0x03` round-trip while `0x04` and `0xFF` fail with `ErrValue`, and add `TestStagesSetAndMemberStages`:

```go
func TestStagesSetAndMemberStages(t *testing.T) {
	// Assert constants: TypeStagesSet==101, TypeMemberStages==102, MaxStages==32, MaxStageName==32,
	// StatusDoa2uStagesRequired==13, RoomLookupStatusDoa2uStagesRequired==5, MatchStartFlagUnrankedStage==0x02.
	// Round-trip empty (count=0 -> 1 byte 0x00), 1 entry, and MaxStages=32 sorted entries for both StagesSet and MemberStages.
	// Exact byte layout check for StagesSet: [0x01, 0x08, "aquarium", u32_le(2), fp[32]].
	// Exact byte layout check for MemberStages: [sid[8], u32_le(number), 0x00] when empty.
	// Reject both Encode(panic) and Decode(ErrBound/ErrValue):
	//   - count == 33 (ErrBound)
	//   - empty name "" or len 33 (ErrBound)
	//   - uppercase / dash / dot / space in name ("Aquarium", "a-b", "a.b", "a b") (ErrValue)
	//   - unsorted names (["frozen_peaks", "aquarium"]) and duplicate names (["aquarium", "aquarium"]) (ErrValue)
	//   - stages_version == 0 (ErrValue)
	//   - short input and trailing byte (ErrShort / ErrTrailing)
}
```

- [ ] **Step 2: Run Go wire tests to verify they fail**

Run: `Set-Location 'C:\Users\fsop1\doa4\wt-stages\server'; go test ./internal/wire/...`
Expected: FAIL with undefined `TypeStagesSet`, `TypeMemberStages`, `StagesSet`, `MemberStages`, `MatchStartFlagUnrankedStage`, `StatusDoa2uStagesRequired`, `RoomLookupStatusDoa2uStagesRequired`.

- [ ] **Step 3: Implement Go wire types & validation in `server/internal/wire/tcp.go`**

Add the constants, widen `MatchStartFlagsMask` from `0x01` to `0x03`, and implement `StageEntry`, `StagesSet`, and `MemberStages` using `encodeStrict` / `decodeWith`:
- Name validation helper `validStageName(s string) bool`: `1 <= len(s) <= MaxStageName`, every byte in `'a'..'z'`, `'0'..'9'`, or `'_'`.
- List validation on both encode and decode: `len(stages) <= MaxStages`, each entry has valid name and `StagesVersion > 0`, and for `i > 0`, `stages[i-1].Name < stages[i].Name` (strictly ascending, rejecting unsorted and duplicate names).
- `StagesSet` body: `u8 count | [str8(name) | u32_le(stages_version) | fixed32(fingerprint)] × count`.
- `MemberStages` body: `fixed8(sid) | u32_le(number) | u8 count | [StageEntry × count]`.
- Empty `Stages` decodes as `nil` (matching `CatalogSet` / `Promos` convention).

- [ ] **Step 4: Run Go wire tests and regenerate `wire_vectors.json`**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages\server'
go test ./internal/wire/... -update
go test ./internal/wire/... -v -run 'TestTypeNumbersFollowWire|TestStagesSetAndMemberStages|TestPromoPresentClaimAndMatchStartEx|TestVectors'
```
Expected: PASS (vectors file updated cleanly with `stages_set`, `stages_set_empty`, `member_stages`, and `match_start_ex`).

- [ ] **Step 5: Regenerate `tests/host/rpo_wire_vectors.inc` and add failing C++ wire tests**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
py -3 -I tools/rpo_vectors_to_inc.py server/testdata/wire_vectors.json tests/host/rpo_wire_vectors.inc
```
Then update `tests/host/rpo_wire_host_test.cpp` to:
- Dispatch the new vector entries (`stages_set`, `stages_set_empty`, `member_stages`) in the vector-table verifier.
- Assert `kTypeStagesSet == 101`, `kTypeMemberStages == 102`, `kMaxStages == 32`, `kMaxStageName == 32`, `kStatusDoa2uStagesRequired == 13`, `kRoomLookupStatusDoa2uStagesRequired == 5`, `kMatchStartFlagUnrankedStage == 0x02`, `kMatchStartFlagsMask == 0x03`.
- Assert `MatchStartEx` accepts `0x00`, `0x01`, `0x02`, `0x03` and rejects `0x04` and `0xFF`.
- Assert `Encode`/`DecodeStagesSet` and `Encode`/`DecodeMemberStages` handle empty, 32 entries, exact layout, and reject count 33, empty/33-char/uppercase/dash names, unsorted/duplicate names, `stages_version == 0`, short inputs, and trailing bytes.

Run: `C:\Users\fsop1\doa4\wt-stages\tests\host\run_rpo_wire_test.bat`
Expected: BUILD FAILED (new symbols not yet in `rpo_wire.h/.cpp`).

- [ ] **Step 6: Implement C++ wire codec in `src/retail/rpo_wire.h` and `src/retail/rpo_wire.cpp`**

Add the exact constants, structs (`StageEntry`, `StagesSet`, `MemberStages` with `operator==` defaulted), `Encode`/`DecodeStagesSet`, `Encode`/`DecodeMemberStages`, and update `MatchStartEx` mask validation to `kMatchStartFlagsMask` (`0x03u`). Mirror Go's exact validation rules (`Encode` returns empty vector on any invalid entry, `Decode` returns `std::nullopt`). Note: empty `StagesSet{}` encodes to `{0x00}` (1 byte, non-empty vector so callers distinguish valid empty from encode error!).

- [ ] **Step 7: Bump dev `kBuildId` `"m1-dev5"` → `"m1-dev6"` and update all test/tool pins**

Update `"m1-dev5"` → `"m1-dev6"` in:
- `src/retail/rpo_config.h:10,63`
- `src/retail/rpo_delay.h:82`
- `tools/rpo_probe.py` and `tools/rp_pair.py` (grep all `"m1-dev5"` occurrences first so none are missed)
- `tests/host/rpo_client_host_test.cpp:160`, `tests/host/rp_switch_host_test.cpp:154,160`, `tests/tools/test_np_tools.py`

- [ ] **Step 8: Run wire, switch, and tool verification tests**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_rpo_wire_test.bat
.\tests\host\run_rp_switch_test.bat
py -3 -I -m unittest tests.tools.test_np_tools
```
Expected: All three exit 0 with 0 failures (`PASSED: ... 0 failures` and `OK`).

- [ ] **Step 9: Commit Task 1**

```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
git add server/internal/wire/tcp.go server/internal/wire/wire_test.go server/testdata/wire_vectors.json src/retail/rpo_wire.h src/retail/rpo_wire.cpp tests/host/rpo_wire_vectors.inc tests/host/rpo_wire_host_test.cpp src/retail/rpo_config.h src/retail/rpo_delay.h tools/rpo_probe.py tools/rp_pair.py tests/host/rpo_client_host_test.cpp tests/host/rp_switch_host_test.cpp tests/tools/test_np_tools.py
@'
feat(wire): add STAGES_SET/MEMBER_STAGES, stage refusal statuses, unranked stage flag, and m1-dev6
'@ | git commit -F -
```

---

### Task 2: `d4ro` Go Server — Stage Storage, `MEMBER_STAGES` Push, Room Gating, Active-Bout Lock, & Unranked-Stage Settlement

**Files:**
- Modify: `server/internal/rooms/rooms.go` (`Room`, `CauseDoa2uStages`, `StatusDoa2uStagesRequired`, `CreateWhy`, `ClaimWhy`, `Join`/`Rejoin`/`Probe`, `Start`/`End`, `Search`, `Lookup`, `HasMatchingStages`, `IntersectStages`, `RoomEligibleForDoa2uStages`)
- Modify: `server/internal/rooms/rooms_test.go`
- Modify: `server/internal/matches/matches.go` (`unrankedStage` alongside `unrankedAlpha`, `StartWithFlags`)
- Modify: `server/internal/matches/matches_test.go`
- Modify: `server/internal/reqside/serve.go` (`stages` & `stagesRev` map + `pruneStagesIfDisconnected`, `TypeStagesSet` handler, `MEMBER_STAGES` push ahead of `MEMBERS`, `ROOM_CREATE`/`ROOM_JOIN`/`ROOM_PROBE_REQ`/`ROOM_JOIN_PING`/`ROOM_REJOIN`/`ROOM_START`/`ROOM_END`/`ROOM_SEARCH`/`MATCH_START_EX`)
- Modify: `server/internal/reqside/friends.go` (`ROOM_LOOKUP` stage compatibility check → `RoomLookupStatusDoa2uStagesRequired`)
- Modify: `server/internal/reqside/serve_test.go`, `server/internal/reqside/friends_test.go`

**Interfaces:**
- Consumes: Task 1 Go `wire` (`TypeStagesSet`, `TypeMemberStages`, `StageEntry`, `StagesSet`, `MemberStages`, `StatusDoa2uStagesRequired`, `RoomLookupStatusDoa2uStagesRequired`, `MatchStartFlagUnrankedStage`).
- Produces:
  - `rooms`:
    - `const StatusDoa2uStagesRequired uint8 = wire.StatusDoa2uStagesRequired` (`13`)
    - `const CauseDoa2uStages = "doa2u_stages"`
    - `func HasMatchingStages(playerStages, required []wire.StageEntry) bool`
    - `func IntersectStages(memberStageLists [][]wire.StageEntry) []wire.StageEntry`
    - Room record keys: `doa2uStagesRecordKey = "rpo_doa2u_stages"` (`"1"` when required, omitted when off; invalid value → `StatusRefused` / `CauseDoa2uStages`), `doa2uCompatRecordKey = "rpo_doa2u_compat"` (always stripped on ingest; server-synthesized `"0"` per viewer in `Search` when viewer fails `HasMatchingStages` against `r.joinStageRequirements()`).
    - `Table`:
      - `CreateWhy(..., hostStages []wire.StageEntry)`: if `rpo_doa2u_stages == "1"` and `len(hostStages) == 0`, return `StatusRefused, CauseDoa2uStages`; else snapshot `r.requiredStages = clone(hostStages)`, `r.doa2uStagesRequired = true`.
      - `ClaimWhy(...)`: preserves `r.doa2uStagesRequired` and `r.requiredStages` in `withRoomAttrsRecord` (never lets claimer strip or spoof `rpo_doa2u_stages` or `rpo_doa2u_compat`).
      - `StartWithStages(sid [8]byte, memberStageLists [][]wire.StageEntry)` / `Start`: computes `r.activeSharedStages = IntersectStages(memberStageLists)` when `!r.doa2uStagesRequired` (if `r.doa2uStagesRequired`, `r.requiredStages` already applies) and sets `r.inMatch = true`.
      - `End(sid [8]byte)`: clears `r.activeSharedStages = nil`, `r.inMatch = false`.
      - `JoinStageRequirements(sid [8]byte) []wire.StageEntry`: returns `r.requiredStages` if `r.doa2uStagesRequired`, else `r.activeSharedStages` if `r.inMatch && len(r.activeSharedStages) > 0`, else `nil`.
      - `IsDoa2uStagesRequired(sid [8]byte) bool`
      - `Search(..., askerStages []wire.StageEntry)`: sorts normal rooms (`!alpha152 && !doa2uStagesRequired`) ahead of special-rule rooms (`alpha152 || doa2uStagesRequired`), oldest first within each group, and sets `rpo_doa2u_compat = "0"` in the returned listing's `Record` copy whenever `req := r.joinStageRequirements(); len(req) > 0 && !HasMatchingStages(askerStages, req)`.
  - `matches`:
    - `StartWithFlags(..., unrankedAlpha bool, unrankedStage bool, ...)`: sticky-ORs both `m.unrankedAlpha` and `m.unrankedStage`; `unranked := m.unrankedAlpha || m.unrankedStage` governs `GpDelta = 0`, `KeepStreak = true`, normal `CashBase`, anti-farm, and self-forfeit no-op.
  - `reqside`:
    - `STAGES_SET` (101) stores player stages + increments `stagesRev`, pushes `MEMBER_STAGES` to other members of player's current room, replies `ACK 0` (or `ACK 2`/`7`).
    - Every `MEMBERS` push sends missing/stale `MEMBER_STAGES` (including empty `count = 0`) for every other member strictly ahead of `MEMBERS` on the recipient's FIFO `out` channel.
    - `ROOM_LOOKUP` checks `JoinStageRequirements(sid)` against asker's uploaded stages and returns `RoomLookupStatusDoa2uStagesRequired` (5) on mismatch (even with a valid friend invite!).
    - `ROOM_JOIN`, `ROOM_PROBE_REQ`, `ROOM_JOIN_PING`, `ROOM_REJOIN` check `JoinStageRequirements(sid)` and refuse with `StatusDoa2uStagesRequired` (13) on mismatch (even for private slots or friend invites!).
    - `MATCH_START_EX` validates `unrankedStage` via `s.roomEligibleForDoa2uStages(m.Sid)` (true iff `r.doa2uStagesRequired` OR `len(r.activeSharedStages) > 0` OR non-empty intersection across current room members' uploaded stages), else replies `ACK StatusInvalid` (2).

- [ ] **Step 1: Write failing Go tests in `rooms_test.go`, `matches_test.go`, `serve_test.go`, and `friends_test.go`**

Add focused unit & end-to-end tests covering every requirement + **Review Focus #1**:
- `server/internal/rooms/rooms_test.go`:
  - `TestHasMatchingStagesAndIntersectStages`: superset matches (`{A,B,C,D}` matches `{A,B,C}`); missing stage fails; mismatched fingerprint fails; empty required matches anyone; intersection across 2–3 peers with identical/partial/empty lists.
  - `TestCreateWhyDoa2uStagesValidationAndClaimPreservation`: `rpo_doa2u_stages="1"` refused without host stages (`StatusRefused`/`CauseDoa2uStages`); invalid value `"2"` refused; client-supplied `rpo_doa2u_compat="0"` stripped on create and claim; `ClaimWhy` preserves `rpo_doa2u_stages="1"` & `requiredStages` across host migration; `Search` sorts normal rooms ahead of `doa2uStagesRequired` / `alpha152` rooms and sets `rpo_doa2u_compat="0"` only for incompatible searchers.
- `server/internal/matches/matches_test.go`:
  - `TestMatchUnrankedStageSettlementAndStickyOr`: both peers `unrankedStage=true` → `GpDelta=0`, `KeepStreak=true`, normal `CashDelta`; sticky-OR (one peer sends legacy `MATCH_START` / `unrankedStage=false`, other sends `unrankedStage=true`) settles unranked with Zack Cash.
- `server/internal/reqside/serve_test.go`:
  - `TestStagesSetAndMemberStagesPrecedesMembers`: host uploads 3 stages, joiner uploads 3 stages, joiner joins → joiner receives `MEMBER_STAGES(host)` strictly before `MEMBERS`, host receives `MEMBER_STAGES(joiner)` strictly before `MEMBERS`; non-importer (0 stages) still triggers empty `MEMBER_STAGES(count=0)` ahead of `MEMBERS`; live `STAGES_SET` update in-room pushes updated `MEMBER_STAGES`; brief TCP drop retains cached stages while in room, full leave/disconnect prunes them.
  - `TestDoa2uStagesRequiredRoomEnforcement`: host without stages cannot create `rpo_doa2u_stages="1"`; host with `{A,B}` creates `Required` room; joiner with `{A,B,C}` joins; joiner with `{A}` or wrong fingerprint for `B` or empty stages is refused with `StatusDoa2uStagesRequired` (13) on `ROOM_JOIN`, `ROOM_PROBE_REQ`, `ROOM_JOIN_PING`, and `ROOM_REJOIN` (including with a friend invite / private slot); `ROOM_LIST` includes `rpo_doa2u_compat="0"` for incompatible viewer and omits it for compatible viewer.
  - `TestOptionalRoomActiveBoutLockAndPartialSpectator` **(Review Focus #1)**: host & guest both upload `{A, B, C}` in an Optional room (`rpo_doa2u_stages` omitted). Before `ROOM_START`, non-importer & partial-importer (`{A, B}`) can `ROOM_LOOKUP` (`Ok`). Host sends `ROOM_START` → `activeSharedStages` locks to `{A, B, C}` → partial-importer (`{A, B}`), outdated-fingerprint importer (`{A', B, C}`), and non-importer (`{}`) are all refused on `ROOM_LOOKUP` (`RoomLookupStatusDoa2uStagesRequired = 5`) and `ROOM_JOIN` (`StatusDoa2uStagesRequired = 13`), even with a friend invite, while a full `{A, B, C, D}` spectator joins cleanly. Host sends `ROOM_END` → lock lifts → non-importer & partial-importer join freely!
  - `TestMatchStartExUnrankedStageValidation`: accepted when room has shared DOA2U stages (including during `ROOM_START`→`ROOM_END` lock) and settles `GpDelta=0`, `KeepStreak=true`, positive `CashDelta`; refused with `StatusInvalid` in a room where a member lacks DOA2U stages (anti-spoof).
- `server/internal/reqside/friends_test.go`:
  - `TestRoomLookupDoa2uStagesRequired`: invited friend lacking required stages receives `RoomLookupStatusDoa2uStagesRequired` (5) with no `Room` entry.

- [ ] **Step 2: Run `go test ./...` to verify the new tests fail**

Run: `Set-Location 'C:\Users\fsop1\doa4\wt-stages\server'; go test ./...`
Expected: FAIL (compile errors on new functions/constants).

- [ ] **Step 3: Implement `server/internal/rooms/rooms.go` and `server/internal/matches/matches.go`**

- In `rooms.go`:
  - Add `StatusDoa2uStagesRequired = wire.StatusDoa2uStagesRequired`, `CauseDoa2uStages = "doa2u_stages"`, `doa2uStagesRecordKey = "rpo_doa2u_stages"`, `doa2uCompatRecordKey = "rpo_doa2u_compat"`.
  - Add `doa2uStagesRequired bool`, `requiredStages []wire.StageEntry`, `activeSharedStages []wire.StageEntry` on `room`.
  - Implement `HasMatchingStages(playerStages, required)` (exact `(Name, Fingerprint)` subset check; linear or binary search since both slices are sorted by `Name` ascending!).
  - Implement `IntersectStages(lists)` (returns sorted `[]wire.StageEntry` present with identical `(Name, Fingerprint)` in every list; `nil` if `len(lists) == 0` or any list is empty).
  - Update `withRoomAttrsRecord(record, maxPingMs, alpha152, doa2uStages)` to canonicalize `rpo_doa2u_stages` and always delete `rpo_doa2u_compat` on ingest.
  - Add `withViewerCompatRecord(record []byte, compat bool) []byte` used in `Search` to append `rpo_doa2u_compat = "0"` only when `!compat`.
  - Update `Search` sort comparator: `specialI := list[i].alpha152 || list[i].doa2uStagesRequired`.
  - Add `SetActiveSharedStages(sid [8]byte, stages []wire.StageEntry)` (called on `ROOM_START`), clear `r.activeSharedStages = nil` on `End`, delete, and expiry; add `JoinStageRequirements(sid [8]byte) []wire.StageEntry` and `IsDoa2uStagesRequired(sid [8]byte) bool`.
- In `matches.go`:
  - Add `unrankedStage bool` to `match`, update `StartWithFlags` signature to take `unrankedAlpha, unrankedStage bool`, sticky-OR both, and replace `if m.unrankedAlpha` settlement checks with `unranked := m.unrankedAlpha || m.unrankedStage`.

- [ ] **Step 4: Implement `server/internal/reqside/serve.go` and `server/internal/reqside/friends.go`**

- Mirror `catalogs` / `catalogRev` / `sentCatalog` identically with `stages map[uint32]stagesEntry`, `stagesRev uint64`, and `sentStages map[sentKey]uint64` (same mutex discipline, `pruneStagesIfDisconnected` on disconnect & room exit, `clearSentStages` on connection close).
- Handle `wire.TypeStagesSet` (101) in `dispatch`: unmarshal, rate-limit check, store cloned slice + increment `stagesRev`, reply `ACK 0`, and if player is currently in a room, push `MEMBER_STAGES` to other connected members of that room.
- In `sendMembers` / `pushMembers` (exact place where `MEMBER_CATALOG` is queued ahead of `MEMBERS`): before writing `MEMBERS` to recipient `cur`, send `MEMBER_STAGES` for every other member in `MEMBERS` whose `stagesRev` differs from `cur.sentStages[(sid, token, memberNum)]` (NOTE: use `stagesRev == 0` sentinel `sentOnce` or initialize `stagesRev = 1` on first connect / sentinel `^uint64(0)` so even a member who never sent `STAGES_SET` still triggers a `MEMBER_STAGES{count=0}` push once per `(sid, token)`!).
- Gate `ROOM_CREATE` (`hostStages`), `ROOM_JOIN`, `ROOM_PROBE_REQ`, `ROOM_JOIN_PING`, `ROOM_REJOIN`, `ROOM_LOOKUP` (in `friends.go`), `ROOM_START` (snapshot `IntersectStages` of all current room members into `SetActiveSharedStages`), `ROOM_END` (clear active lock), `ROOM_SEARCH` (pass viewer's stages for `rpo_doa2u_compat="0"`), and `MATCH_START_EX` (`unrankedStage` validated by `roomEligibleForDoa2uStages(m.Sid)`).
  - Double-check `ROOM_JOIN` / `ROOM_PROBE_REQ` / `ROOM_JOIN_PING` / `ROOM_REJOIN` check order: stage compatibility check runs **before** slot/ping grant so an incompatible player gets `StatusDoa2uStagesRequired` (13) immediately without wasting a UDP ping probe!

- [ ] **Step 5: Run full Go server test suite**

Run: `Set-Location 'C:\Users\fsop1\doa4\wt-stages\server'; go test ./...`
Expected: PASS across all packages (`wire`, `rooms`, `matches`, `reqside`, `roomside`, `store`, etc.).

- [ ] **Step 6: Commit Task 2**

```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
git add server/internal/rooms/ server/internal/matches/ server/internal/reqside/
@'
feat(server): add STAGES_SET/MEMBER_STAGES, DOA2U room gating, active-bout lock, and unranked stage settlement
'@ | git commit -F -
```

---

### Task 3: Pure DOA2U Stage Core — Virtual IDs (`0x40..0x7E`), Two-Row Stage Select, Gate, Snowman Hash, & RollbackSnap

**Files:**
- Create: `src/doa4_doa2u_stage_ids.h` (header-only pure C++23, STL + `doa4_doa2u_stage_names.h` only)
- Create: `src/doa4_doa2u_stage_select.h`, `src/doa4_doa2u_stage_select.cpp` (pure C++23 two-row Stage Select logic)
- Create: `src/doa4_doa2u_stage_rollback.h` (header-only POD `RollbackSnap` & `FighterTrackSnap`)
- Modify: `src/doa4_doa2u_stage_gate.h` (add `bool rpo_room_stages_ok = false;` and update `StagesAllowed`)
- Modify: `src/doa4_doa2u_stage_snowman.h` (add deterministic `SnowmanOnlineRound(uint64_t match_id, uint32_t round_index, uint8_t mode)`)
- Modify: `CMakeLists.txt` (add `src/doa4_doa2u_stage_select.cpp` alongside `src/doa4_doa2u_stage_library.cpp`)
- Create: `tests/host/doa2u_stage_ids_host_test.cpp`, `tests/host/run_doa2u_stage_ids_test.bat`
- Create: `tests/host/doa2u_stage_select_host_test.cpp`, `tests/host/run_doa2u_stage_select_test.bat`
- Modify: `tests/host/doa2u_stage_gate_host_test.cpp`, `tests/host/doa2u_stage_snowman_host_test.cpp`, `tests/host/posix_manifest.txt`

**Interfaces:**
- Consumes: `src/doa4_doa2u_stage_names.h` (`kStageNames`).
- Produces:
  - `src/doa4_doa2u_stage_ids.h` (`namespace doa4::doa2u_stages`):
    - `inline constexpr uint8_t kVirtualStageMin = 0x40u, kVirtualStageMax = 0x7Eu, kVirtualStageDoa2uRandom = 0x7Eu;`
    - `inline constexpr uint8_t kVirtualFrozenPeaksUpper = 0x40u, kVirtualFrozenPeaksClear = 0x41u, kVirtualFrozenPeaksLower = 0x42u, kVirtualNewZackIsland = 0x43u, kVirtualAquarium = 0x44u;`
    - `struct StageDigest { std::string name; uint32_t stages_version = 0; std::array<uint8_t, 32> fingerprint{}; bool operator==(const StageDigest&) const = default; };`
    - `struct Doa2uStageSpec { uint8_t id; std::string_view canonical_name; const char16_t* picker_label; const char16_t* spectator_label; uint8_t base_id; uint8_t variant_index; bool has_variants; };`
    - `constexpr bool IsDoa2uVirtualStageId(uint8_t id)` (`0x40..0x7E`)
    - `constexpr bool IsDoa2uMatchStageId(uint8_t id)` (`0x40..0x7D`)
    - `constexpr bool IsDoa2uRandomStageId(uint8_t id)` (`id == 0x7E`)
    - `std::optional<Doa2uStageSpec> LookupVirtualStage(uint8_t id)`
    - `std::optional<uint8_t> BaseIdForCanonicalName(std::string_view name)` (returns `0x40`, `0x43`, `0x44` for canonical names `"frozen_peaks"`, `"new_zack_island"`, `"aquarium"`; also provide `BaseIdForSlotName(std::string_view slot_name)` mapping legacy dev folder names `"01_frozen_peaks"`/`"*frozen_peaks*"` → `0x40`, `"*zack*"`/`"*_bc*"` → `0x43`, `"*aquarium*"`/`"*_sea*"` → `0x44` for offline dev folders, with unknown dev folders assigned sequential offline-only IDs `0x45..0x7D` in `Install`)
    - `std::optional<uint8_t> CycleDoa2uStageVariant(uint8_t id, int dir)` (`0x40 ↔ 0x41 ↔ 0x42`; `nullopt` for others)
    - `uint8_t BaseDoa2uStageId(uint8_t id)` (`0x41`/`0x42` → `0x40`, other `0x40..0x7E` → self)
    - `std::optional<std::array<uint8_t, 32>> ParseFingerprintHex(std::string_view hex64)`
    - `bool HasMatchingStages(std::span<const StageDigest> player_stages, std::span<const StageDigest> required_stages)`
    - `std::vector<std::string> ComputeRoomSharedStages(std::span<const StageDigest> local_stages, std::span<const uint32_t> other_members, const std::function<std::optional<std::vector<StageDigest>>(uint32_t)>& member_stages_of)` — returns canonical names in `kStageNames` order (then alphabetical for future stages) present with identical `(name, fingerprint)` on local AND every member in `other_members`; returns empty if `local_stages` is empty or any member in `other_members` has `nullopt` or empty stages or 0 common `(name, fingerprint)`.
  - `src/doa4_doa2u_stage_select.h/.cpp` (`namespace doa4::doa2u_stages::select`):
    - `enum class Row : uint8_t { kRetail = 0, kDoa2u = 1 };`
    - `struct StageRowEntry { uint8_t virtual_id = 0; std::string canonical_name; };`
    - `enum class UpDownActionKind : uint8_t { kNone, kSwitchToDoa2uRow, kSwitchToRetailRow, kCycleVariant };`
    - `struct UpDownAction { UpDownActionKind kind = UpDownActionKind::kNone; uint8_t next_stage_id = 0xFFu; };`
    - `struct EntryDecision { Row row = Row::kRetail; uint8_t normalized_stage_id = 0xFFu; bool restore_tatami = false; };`
    - `class TwoRowState`:
      - `void SnapshotForSelect(std::vector<StageRowEntry> available_doa2u)` — freezes the DOA2U row (`[0x7E, available_doa2u...]`) once per Stage Select init; ignores external changes until the next `SnapshotForSelect`!
      - `EntryDecision OnSelectEnter(uint8_t current_stage_id)` — normalizes re-entry (`0x41`/`0x42` → `0x40` on `kDoa2u` if `frozen_peaks` is in snapshot; any `0x40..0x7E` whose base is missing → `kRetail`, `0xFF`, `restore_tatami = true`; retail stage → `kRetail`, unchanged).
      - `UpDownAction HandleUpDown(uint8_t current_stage_id, int dir)` — on `kRetail` + `0xFF` when DOA2U available → `kSwitchToDoa2uRow` (`0x7E`); on `kDoa2u` + `0x7E` → `kSwitchToRetailRow` (`0xFF`); on `kDoa2u` + `0x40..0x42` → `kCycleVariant`; else `kNone`.
      - `std::optional<uint8_t> ResolveConfirm(uint8_t current_stage_id, uint32_t synced_rng_pick, uint32_t variant_rng)` — on `0x7E`, picks uniformly from snapshotted DOA2U base stages using `synced_rng_pick % count`, and if `0x40` (`frozen_peaks`), picks `0x40` vs `0x41` via `(variant_rng & 1u) ? 0x41u : 0x40u` (50/50 Blizzard/Clear; never Lower `0x42` and never retail!); on `0x40..0x7D`, verifies base is in snapshot and returns `current_stage_id` (else `nullopt`).
      - `Row active_row() const`, `bool HasDoa2uStages() const`, `const std::vector<StageRowEntry>& entries() const` (does NOT include `0x7E`; `BuildRow1Ids()` returns `[0x7E, base_ids...]`).
  - `src/doa4_doa2u_stage_gate.h`:
    - `StageGateInput::rpo_room_stages_ok = false;`
    - `StagesAllowed(g)`: `g.lobby_process && !g.np_online && !g.vanilla && ((!g.rpo_in_room && g.guest_online_word == 0u) || (g.rpo_in_room && g.rpo_room_stages_ok))`
  - `src/doa4_doa2u_stage_snowman.h`:
    - `constexpr bool SnowmanOnlineRound(uint64_t match_id, uint32_t round_index, uint8_t mode)` — SplitMix64 of `(match_id ^ (uint64_t(round_index) * 0x9E3779B97F4A7C15ull))`, 1-in-16 (`(h & 0xFu) == 0u && SnowmanMayStand(mode)`).
  - `src/doa4_doa2u_stage_rollback.h`:
    - Trivially-copyable `FighterTrackSnap` and `RollbackSnap` containing every gameplay-affecting global listed in Spec §5.5 (`active`, `active_virtual_stage_id`, `active_stage_kind`, `active_tier`, `selected_start_tier`, `gl1_clear_weather`, `gl1_snowman_present`, `gl1_snowman_broken`, `gl2_crystal_broken[5]`, `active_dat_ptr`, `round_active_frames`, `online_round_counter`, `cliff_transition_in_progress`, `gl1_entering_slope_displacement`, `gl1_on_cliff_slope`, `gl1_pair_slope_throw`, `cliff_victim_side`, `gl1_cliff_tumble_frames`, `gl1_slope_frames`, `gl1_slope_prev_vy`, `gl1_slope_prev_edge_state`, `gl1_slope_win_edge_ang`, `gl2_landing_cam_frames`, `gl2_landing_burst_done`, `fighter_track[2]`, `walls_snowman_off`, `walls_crystal_off[5]`, `walls_rim_off`, `slope_held`, `own_slope[2]`, `gl_rng_state`).

- [ ] **Step 1: Write failing host tests for `ids`, `select`, `gate`, and `snowman`**

- Create `tests/host/doa2u_stage_ids_host_test.cpp` + `run_doa2u_stage_ids_test.bat`:
  - Test `IsDoa2uVirtualStageId` / `IsDoa2uMatchStageId` / `IsDoa2uRandomStageId` boundaries (`0x3F`, `0x40`, `0x44`, `0x7D`, `0x7E`, `0x7F`, `0xFF`).
  - Test `LookupVirtualStage`, `CycleDoa2uStageVariant` (`0x40 → 0x41 → 0x42 → 0x40` and reverse), `BaseDoa2uStageId`, `ParseFingerprintHex` (valid 64-char hex, wrong length, invalid char).
  - Test `ComputeRoomSharedStages`: 1-member (solo host in room) returns local stages; 2-member identical returns all 3 in `kStageNames` order; 2-member where peer has extra future stage returns intersection; 3-member where 1 spectator has `nullopt` or empty or mismatched fingerprint returns empty.
- Create `tests/host/doa2u_stage_select_host_test.cpp` + `run_doa2u_stage_select_test.bat`:
  - Test Row 0 `0xFF` + Up/Down switches to Row 1 (`0x7E`); Row 0 non-Random stage + Up/Down returns `kNone`; Row 1 `0x7E` + Up/Down switches back to Row 0 (`0xFF`); Row 1 `0x40` + Up/Down cycles `0x40 ↔ 0x41 ↔ 0x42`; Row 1 `0x43`/`0x44` + Up/Down returns `kNone`.
  - Test `ResolveConfirm(0x7E, ...)` rolls every available DOA2U stage, rolls `0x40` vs `0x41` 50/50 for `frozen_peaks`, NEVER returns `0x42` or any `< 0x40` retail ID.
  - **(Review Focus #3):** After `SnapshotForSelect({0x40, 0x43, 0x44})`, verify `TwoRowState` holds its frozen snapshot across `HandleUpDown` and `ResolveConfirm` until the next `SnapshotForSelect` call (no dynamic mutation mid-select).
  - **(Review Focus #5):** `OnSelectEnter(0x42)` when `frozen_peaks` is in snapshot opens on `kDoa2u` normalized to `0x40`; `OnSelectEnter(0x42)`, `OnSelectEnter(0x44)`, and `OnSelectEnter(0x7E)` when the new snapshot is empty (non-importer joined between bouts) return `{kRetail, 0xFF, restore_tatami=true}`.
- Update `tests/host/doa2u_stage_gate_host_test.cpp`:
  - Test `StagesAllowed`: `rpo_in_room=true, rpo_room_stages_ok=true` (even when `guest_online_word != 0`) → `true`; `rpo_in_room=true, rpo_room_stages_ok=false` → `false`; `np_online=true` with `rpo_room_stages_ok=true` → `false`; `vanilla=true` → `false`; `!lobby_process` → `false`; offline (`!rpo_in_room`) with `guest_online_word != 0` → `false`.
- Update `tests/host/doa2u_stage_snowman_host_test.cpp`:
  - Test `SnowmanOnlineRound`: deterministic across identical `(match_id, round_index, mode)`, respects `SnowmanMayStand` (false for Story/Sparring/CommandTraining), hits ~1/16 across 4096 `(match_id, round)` inputs.

- [ ] **Step 2: Run the 4 tests to verify they fail**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_doa2u_stage_ids_test.bat
.\tests\host\run_doa2u_stage_select_test.bat
.\tests\host\run_doa2u_stage_gate_test.bat
.\tests\host\run_doa2u_stage_snowman_test.bat
```
Expected: FAIL (missing headers/symbols/fields).

- [ ] **Step 3: Implement `doa4_doa2u_stage_ids.h`, `doa4_doa2u_stage_select.h/.cpp`, `doa4_doa2u_stage_rollback.h`, and update `gate`, `snowman`, `CMakeLists.txt`, and `posix_manifest.txt`**

- Write `src/doa4_doa2u_stage_ids.h` (pure header-only, no SDK/Windows headers, no `.string()` on paths, no `bgm`/`adx` tokens).
- Write `src/doa4_doa2u_stage_select.h` and `src/doa4_doa2u_stage_select.cpp`.
- Write `src/doa4_doa2u_stage_rollback.h` with `static_assert(std::is_trivially_copyable_v<RollbackSnap>)`.
- Update `src/doa4_doa2u_stage_gate.h` and `src/doa4_doa2u_stage_snowman.h`.
- Add `src/doa4_doa2u_stage_select.cpp` to `CMakeLists.txt` right after `src/doa4_doa2u_stage_library.cpp`.
- Add `doa2u_stage_ids` and `doa2u_stage_select` lines to `tests/host/posix_manifest.txt` (in alphabetical order, matching `.bat` sources and `-D_GLIBCXX_ASSERTIONS`).

- [ ] **Step 4: Run all 4 host tests + `test_release_tools.py` to verify PASS**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_doa2u_stage_ids_test.bat
.\tests\host\run_doa2u_stage_select_test.bat
.\tests\host\run_doa2u_stage_gate_test.bat
.\tests\host\run_doa2u_stage_snowman_test.bat
py -3 -I -m unittest tests.tools.test_release_tools
```
Expected: All 4 host tests print `PASSED: ... 0 failures` and `test_release_tools` exits `OK`.

- [ ] **Step 5: Commit Task 3**

```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
git add src/doa4_doa2u_stage_ids.h src/doa4_doa2u_stage_select.h src/doa4_doa2u_stage_select.cpp src/doa4_doa2u_stage_rollback.h src/doa4_doa2u_stage_gate.h src/doa4_doa2u_stage_snowman.h CMakeLists.txt tests/host/doa2u_stage_ids_host_test.cpp tests/host/run_doa2u_stage_ids_test.bat tests/host/doa2u_stage_select_host_test.cpp tests/host/run_doa2u_stage_select_test.bat tests/host/doa2u_stage_gate_host_test.cpp tests/host/doa2u_stage_snowman_host_test.cpp tests/host/posix_manifest.txt
@'
feat(stages): add pure DOA2U virtual stage registry, two-row Stage Select core, online gate, and rollback snap
'@ | git commit -F -
```

---

### Task 4: Client `rpo::Client` & `rpo::live` — Stage Upload/Push Plumbing, Room Intersection, Record Keys, & Refusal Handling

**Files:**
- Modify: `src/retail/rpo_client.h`, `src/retail/rpo_client.cpp` (`ClientConfig::initial_stages`, `SetLocalStages`, `TakeMemberStages`, auto `STAGES_SET` after `WELCOME` & on reconnect, `kTypeMemberStages` push queue)
- Modify: `src/retail/rpo_max_ping.h`, `src/retail/rpo_max_ping.cpp` (`kRecordKeyDoa2uStages`, `kRecordKeyDoa2uCompat`, `ReadRecordDoa2uStages`, `WriteRecordDoa2uStages`, `ReadRecordDoa2uCompat`, `JoinRefusal::doa2u_stages_required`, `FormatJoinRefusalUtf16Be`, `QuickMatchResults` optional `is_doa2u_incompat` + `is_doa2u_required` parameters)
- Modify: `src/retail/rpo_live.h`, `src/retail/rpo_live.cpp` (`SetLocalDoa2uStages`, `HasLocalDoa2uStages`, `MemberStagesCopy`, `RoomSharedDoa2uStages`, `RoomSharedDoa2uStagesForMembers`, `SetCreateDoa2uStages`, `CreateDoa2uStages`, `CurrentRoomDoa2uStagesRequired`, `RoomHasDoa2uStagesRequired`, `RoomIsDoa2uIncompat`, `ListedRoom` fields, `DrainPushesLocked` draining `MEMBER_STAGES` before `MEMBERS`, `BeginCreate` / `BeginClaim` / `FinishJoin` / `PollFriends` handling status 13 & lookup status 5)
- Modify: `tests/host/rpo_fake_server.h`, `tests/host/rpo_client_host_test.cpp`, `tests/host/rpo_live_rooms_host_test.cpp`, `tests/host/rpo_max_ping_host_test.cpp`

**Interfaces:**
- Consumes: Task 1 C++ `rpo::wire` (`StagesSet`, `MemberStages`, `kStatusDoa2uStagesRequired`, `kRoomLookupStatusDoa2uStagesRequired`); Task 3 `doa4_doa2u_stage_ids.h` (`StageDigest`, `ComputeRoomSharedStages`).
- Produces:
  - `doa4::rpo::Client`:
    - `ClientConfig::initial_stages` (`std::vector<wire::StageEntry>`)
    - `void SetLocalStages(std::vector<wire::StageEntry> stages)`
    - `bool TakeMemberStages(wire::MemberStages* out)`
  - `doa4::rpo` (`rpo_max_ping.h`):
    - `inline constexpr const char* kRecordKeyDoa2uStages = "rpo_doa2u_stages";`
    - `inline constexpr const char* kRecordKeyDoa2uCompat = "rpo_doa2u_compat";`
    - `inline constexpr const char* kDoa2uStagesRefusalText = "This lobby requires DOA2U stages. Import DOA2U stages in Extras to join.";`
    - `bool ReadRecordDoa2uStages(const rp::meet::Record& rec)`, `void WriteRecordDoa2uStages(rp::meet::Record* rec, bool enabled)`
    - `bool ReadRecordDoa2uCompat(const rp::meet::Record& rec)` (true unless `rec["rpo_doa2u_compat"] == "0"`)
    - `JoinRefusal::doa2u_stages_required = false;` (`FormatJoinRefusalUtf16Be` returns `kDoa2uStagesRefusalText` when true)
    - `QuickMatchResults(results, invited, is_alpha152 = {}, is_doa2u_incompat = {}, is_doa2u_required = {})`: hard-skips any entry where `is_doa2u_incompat(sid)` is true (returns empty if every room is incompatible!), and places compatible `is_doa2u_required` rooms in the special-rule bucket alongside `is_alpha152`.
  - `doa4::rpo::live`:
    - `void SetLocalDoa2uStages(std::vector<doa4::doa2u_stages::StageDigest> stages)`
    - `bool HasLocalDoa2uStages()`
    - `std::optional<std::vector<doa4::doa2u_stages::StageDigest>> MemberStagesCopy(uint32_t number)`
    - `std::vector<std::string> RoomSharedDoa2uStages()` (intersection across local + all members in `CurrentMembers()`, empty when not in room or any member missing)
    - `std::vector<std::string> RoomSharedDoa2uStagesForMembers(std::span<const uint32_t> other_member_numbers)` (for deterministic guest-roster snapshot at `OnStageListInit`!)
    - `void SetCreateDoa2uStages(bool required)`, `bool CreateDoa2uStages()`, `bool CurrentRoomDoa2uStagesRequired()`, `bool RoomHasDoa2uStagesRequired(uint64_t sid_be)`, `bool RoomIsDoa2uIncompat(uint64_t sid_be)`

- [ ] **Step 1: Write failing host tests in `rpo_client_host_test.cpp`, `rpo_max_ping_host_test.cpp`, and `rpo_live_rooms_host_test.cpp`**

- `tests/host/rpo_client_host_test.cpp` (+ fake server support in `tests/host/rpo_fake_server.h`):
  - `ClientConfig::initial_stages` auto-sends `STAGES_SET` (101) immediately after `WELCOME` on initial sign-in and after reconnect (including empty `count = 0` when no stages are set!).
  - `SetLocalStages` sends `STAGES_SET` immediately when `link() == kUp`; invalid/oversized (> 32) list increments `encode_failures` without mutating stored stages.
  - Server-pushed `MEMBER_STAGES` (102) is received via `TakeMemberStages`.
- `tests/host/rpo_max_ping_host_test.cpp`:
  - `ReadRecordDoa2uStages` / `WriteRecordDoa2uStages` / `ReadRecordDoa2uCompat` round-trip and malformed handling (`"0"`, `"2"`, absent).
  - `FormatJoinRefusalUtf16Be({.doa2u_stages_required = true})` equals UTF-16BE of `"This lobby requires DOA2U stages. Import DOA2U stages in Extras to join."`.
  - `QuickMatchResults`: hard-excludes `is_doa2u_incompat == true` even when it is the ONLY room in results (returns empty vector!); prefers normal open rooms ahead of compatible `is_doa2u_required` / `is_alpha152` open rooms.
- `tests/host/rpo_live_rooms_host_test.cpp`:
  - `SetLocalDoa2uStages` before `AtPostSetup` uploads stages at sign-in; `MEMBER_STAGES` drained strictly before `MEMBERS` populates `MemberStagesCopy` and `RoomSharedDoa2uStages()` / `RoomSharedDoa2uStagesForMembers(...)`; leaving room or member departing in `MEMBERS` clears/prunes `member_stages`.
  - `SetCreateDoa2uStages(true)` writes `rpo_doa2u_stages="1"` into `ROOM_CREATE` and `CurrentRoomDoa2uStagesRequired()` is true; `FinishJoin` receiving `kStatusDoa2uStagesRequired` (13) latches `JoinRefusal{.doa2u_stages_required = true}`; `ROOM_LIST` entry carrying `rpo_doa2u_compat="0"` sets `RoomIsDoa2uIncompat(sid) == true`; `PollFriends` receiving `kRoomLookupStatusDoa2uStagesRequired` (5) or `ROOM_PROBE_GRANT` status 13 surfaces `kDoa2uStagesRefusalText` via toast without closing overlay or dismissing invite.

- [ ] **Step 2: Run the 3 host tests to verify they fail**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_rpo_client_test.bat
.\tests\host\run_rpo_max_ping_test.bat
.\tests\host\run_rpo_live_rooms_test.bat
```
Expected: BUILD FAILED / test failure.

- [ ] **Step 3: Implement `rpo_client.h/.cpp`, `rpo_max_ping.h/.cpp` (record/refusal/QuickMatch), and `rpo_live.h/.cpp`**

- In `rpo_client.h/.cpp`:
  - Mirror `local_catalog_` / `member_catalogs_` with `local_stages_` / `member_stages_` (`kMaxStagesPushes = 64`), queueing `kTypeStagesSet` in `QueueAutoRequestsLocked()` (even when `local_stages_` is empty, sending `StagesSet{}` so `d4ro` always knows this client's stage set!).
  - Validate `kTypeStagesSet` in `Client::ValidateOutgoing` / `Enqueue` and accept `kTypeMemberStages` push in `HandleFrame`.
- In `rpo_max_ping.h/.cpp`:
  - Add `kRecordKeyDoa2uStages`, `kRecordKeyDoa2uCompat`, `kDoa2uStagesRefusalText`, record read/write helpers, `JoinRefusal::doa2u_stages_required`, and `QuickMatchResults` filtering (`if (is_doa2u_incompat && is_doa2u_incompat(sid)) continue;`, special bucket = `is_alpha152(sid) || is_doa2u_required(sid)`).
- In `rpo_live.h/.cpp`:
  - Store local `std::vector<doa4::doa2u_stages::StageDigest>` behind a leaf mutex; pass converted `wire::StageEntry` list into `ClientConfig::initial_stages` at `AtPostSetup` and push live via `Client::SetLocalStages` if already online.
  - Add `std::map<uint32_t, std::vector<doa4::doa2u_stages::StageDigest>> member_stages;` and `bool doa2u_stages_required = false;` on `Rooms`.
  - In `DrainPushesLocked`: drain `TakeMemberStages` **strictly before** `TakeMembers`, keeping entries matching `r.sid` (and drop/count others in `RoomCounters::stages_dropped`); prune departed members when `MEMBERS` arrives; clear on `OnRoomLeft` / new `sid`.
  - In `BeginGameCreate` / `BeginCreate` / `BeginClaim`: write `rpo_doa2u_stages="1"` when `CreateDoa2uStages()` is true (or `r.doa2u_stages_required` on claim), mirroring `CreateAlpha152()`.
  - In `FinishSearch`: read `ReadRecordDoa2uStages` and `ReadRecordDoa2uCompat` into `ListedRoom` (`doa2u_stages_required`, `doa2u_incompat`).
  - In `FinishJoin` (both direct `ROOM_JOINED`, `ROOM_PROBE_GRANT`, and `ROOM_JOIN_PING` reply): on `wire::kStatusDoa2uStagesRequired` (13), latch `JoinRefusal{.doa2u_stages_required = true}` and fail join (`kRefusedResult`).
  - In `PollFriends`: on `ROOM_LOOKUP_RESULT` with `wire::kRoomLookupStatusDoa2uStagesRequired` (5) OR `ROOM_PROBE_GRANT` with status 13, call `ShowToast(kDoa2uStagesRefusalText)`, cancel the pending Friends join **without** calling `on_ready_close_menu`, **without** dismissing the invite, and **without** leaving the current room.
  - Also update `rpo_max_ping_hooks.cpp`'s `sub_824AAE80` hook to pass `live::RoomIsDoa2uIncompat` and `live::RoomHasDoa2uStagesRequired` into `QuickMatchResults`!

- [ ] **Step 4: Run all affected `rpo_*` host tests**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_rpo_client_test.bat
.\tests\host\run_rpo_max_ping_test.bat
.\tests\host\run_rpo_live_rooms_test.bat
.\tests\host\run_rpo_live_start_test.bat
.\tests\host\run_rpo_live_qos_test.bat
.\tests\host\run_rpo_live_stats_test.bat
.\tests\host\run_rpo_name_field_test.bat
```
Expected: All 7 host tests print `PASSED: ... 0 failures`.

- [ ] **Step 5: Commit Task 4**

```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
git add src/retail/rpo_client.h src/retail/rpo_client.cpp src/retail/rpo_live.h src/retail/rpo_live.cpp src/retail/rpo_max_ping.h src/retail/rpo_max_ping.cpp src/retail/rpo_max_ping_hooks.cpp tests/host/rpo_fake_server.h tests/host/rpo_client_host_test.cpp tests/host/rpo_live_rooms_host_test.cpp tests/host/rpo_max_ping_host_test.cpp
@'
feat(rpo): plumb STAGES_SET/MEMBER_STAGES, room stage intersection, QuickMatch compat filter, and refusal handling
'@ | git commit -F -
```

---

### Task 5: Create Lobby 2-Column Browse/Edit Navigation, Row 18 (`DOA2U Stages`), Unranked Notice Modal, & Lobby Rules Card

**Files:**
- Modify: `src/retail/rpo_max_ping.h`, `src/retail/rpo_max_ping.cpp` (`CustomFocus`, 2D browse-vs-edit `CreateLobbyMaxPingMenuState`, Row 18 constants & copy)
- Modify: `src/retail/rpo_max_ping_hooks.h`, `src/retail/rpo_max_ping_hooks.cpp` (2x2 bottom grid draw `Flag|Max Ping` & `Alpha-152|DOA2U Stages`, edit-mode side arrows only when `editing_`, native `Language (14)` item addr + `Flag (15)` Right/Down + `Create (0)` Up routing, X-to-create from custom rows, `online_doa2u_stages_notice_seen` modal & save queue)
- Modify: `src/retail/rpo_lobby_rules.h`, `src/retail/rpo_lobby_rules.cpp`, `src/retail/rpo_lobby_rules_hooks.cpp` (`doa2u_stages_required` indicator line fitting within `kMaxBottomY = 590`)
- Modify: `src/doa4_cvars.cpp` (`online_doa2u_stages_notice_seen` bool cvar, default `false`), `src/dead_or_alive_4_app.h` (persist `online_doa2u_stages_notice_seen` right beside `online_alpha152_notice_seen`)
- Modify: `tests/host/rpo_max_ping_host_test.cpp`, `tests/host/rpo_lobby_rules_host_test.cpp`, `tests/host/np_handoff_host_test.cpp`

**Interfaces:**
- Consumes: Task 4 `rpo::live::SetCreateDoa2uStages`, `HasLocalDoa2uStages`, `CurrentRoomDoa2uStagesRequired`.
- Produces:
  - `doa4::rpo` (`rpo_max_ping.h`):
    - `inline constexpr uint16_t kCreateLanguageRowIndex = 14, kCreateDoa2uStagesRowIndex = 18;`
    - `inline constexpr uint32_t kCreateEditEnterSfxId = 0x3Cu, kCreateEditCancelSfxId = 5u;`
    - `inline constexpr const char* kCreateDoa2uStagesLabel = "DOA2U Stages";`
    - `inline constexpr const char* kCreateDoa2uStagesHelpText = "Require players to have DOA2U stages imported to join (matches on DOA2U stages are unranked).";`
    - `inline constexpr const char* kCreateDoa2uStagesNoStagesHelpText = "Import DOA2U stages in Extras to require them for this lobby.";`
    - `inline constexpr const char* kCreateDoa2uStagesFirstTimeNotice = "Matches on DOA2U stages are unranked and will not count for grade points or leaderboard stats.\nYou will still earn Zack Cash as normal.";`
    - `std::string FormatDoa2uStagesLabel(bool required, bool has_local_stages)` (`!has_local_stages` → `"Off"`, else `required ? "Required" : "Off"`)
    - `enum class CustomFocus : uint8_t { kNone = 0, kMaxPing = 1, kAlpha152 = 2, kDoa2uStages = 3 };`
    - Updated `CreateLobbyMaxPingStepResult`: `handled`, `focus` (`CustomFocus`), `editing`, `exited_to_native_row` (`std::optional<uint16_t>` — `0`, `14`, or `15`), `value_changed`, `alpha152_changed`, `doa2u_stages_changed`, `cancelled_page`, `rejected`, `sfx_id`, `value_ms`, `alpha152_enabled`, `doa2u_stages_required`.
    - Updated `CreateLobbyMaxPingMenuState`:
      - `void Open(int32_t initial_raw_ms, bool has_local_doa2u_stages = true)` (resets `focus_ = kNone`, `editing_ = false`, `alpha152_enabled_ = false`, `doa2u_stages_required_ = false`, `last_bottom_col_ = 0`)
      - `CustomFocus focus() const`, `bool editing() const`, `bool has_local_doa2u_stages() const`, `bool doa2u_stages_required() const`, `bool confirmed_doa2u_stages() const`
      - `CreateLobbyMaxPingStepResult HandleInput(uint8_t native_focused_row, bool up, bool down, bool left, bool right, bool confirm_a, bool cancel_b)`
  - `doa4::rpo::max_ping_hooks`:
    - `bool TakePendingDoa2uNoticeSave()`
  - `doa4::rpo::lobby_rules`:
    - `inline constexpr const char* kDoa2uStagesIndicatorText = "DOA2U Stages: Required";`
    - `inline constexpr const char* kAlphaAndDoa2uIndicatorText = "Alpha-152: ON  |  DOA2U: Req";`
    - `Rules::doa2u_stages = false;`
    - `ComputeRulesCardLayout(const Rules& rules, bool streak_text_visible = false, bool alpha152 = false, bool doa2u_stages = false)` — sets `lay.show_alpha152` / `lay.show_doa2u_stages` (combining cleanly onto one bottom row when both are active so `lay.bottom <= kMaxBottomY` in every mode including below-streak!).

- [ ] **Step 1: Write failing host tests in `rpo_max_ping_host_test.cpp`, `rpo_lobby_rules_host_test.cpp`, and `np_handoff_host_test.cpp`**

- `tests/host/rpo_max_ping_host_test.cpp`:
  - Exhaustive 2D browsing transitions:
    - `Language (14)` + Down → `kMaxPing (16)`
    - `Flag (15)` + Right → `kMaxPing (16)`; `Flag (15)` + Down → `kAlpha152 (17)`; `Flag (15)` + Up/Left/A/B → `handled == false` (native handles)
    - `Max Ping (16)`: Left/Right → `exited_to_native_row == 15`; Up → `exited_to_native_row == 14`; Down → `kDoa2uStages (18)`
    - `Alpha-152 (17)`: Left/Right → `kDoa2uStages (18)`; Up → `exited_to_native_row == 15`; Down → `exited_to_native_row == 0`
    - `DOA2U Stages (18)`: Left/Right → `kAlpha152 (17)`; Up → `kMaxPing (16)`; Down → `exited_to_native_row == 0`
    - `Create (0)` + Up → `kAlpha152 (17)` (or `kDoa2uStages (18)` if last bottom column was right, defaulting to `kAlpha152` on open)
  - Edit mode flow + **(Review Focus #2)**:
    - On `Max Ping (16)`: A enters `editing == true` (`sfx_id == 0x3C`); Right steps `0 → 50 → 100` (`sfx_id == 9`, `value_changed == true`); Up/Down ignored while editing; **B reverts to `0`, sets `editing == false`, `cancelled_page == false`, stays on `kMaxPing` (`sfx_id == 5`)**; re-entering edit, stepping to `150`, pressing A confirms `150` and exits edit (`sfx_id == 0x3C`); pressing B while *browsing* cancels the page (`cancelled_page == true`).
    - On `DOA2U Stages (18)` with `has_local_doa2u_stages == true`: A enters edit → Left/Right toggles `Off ↔ Required` → A confirms / B reverts.
    - On `DOA2U Stages (18)` with `has_local_doa2u_stages == false`: A sets `rejected == true`, `editing == false`, `doa2u_stages_required == false`; Left/Right while browsing still moves to `kAlpha152 (17)` without changing value.
- `tests/host/rpo_lobby_rules_host_test.cpp`:
  - `ComputeRulesCardLayout` with `doa2u_stages=true` only, `alpha152=true` only, and both `true` across all 6 modes (with & without win-streak): verifies `lay.bottom <= kMaxBottomY` (`590.0f`) and correct indicator flag(s).
- `tests/host/np_handoff_host_test.cpp`:
  - Add `"online_doa2u_stages_notice_seen"` to the allowed non-forwarded cvar set at `:393` (so handoff check stays accurate).

- [ ] **Step 2: Run the 3 host tests to verify they fail**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_rpo_max_ping_test.bat
.\tests\host\run_rpo_lobby_rules_test.bat
```
Expected: FAIL (old `CreateLobbyMaxPingMenuState` API and missing `doa2u_stages` param).

- [ ] **Step 3: Implement `rpo_max_ping.h/.cpp`, `rpo_max_ping_hooks.h/.cpp`, `rpo_lobby_rules.h/.cpp`, `rpo_lobby_rules_hooks.cpp`, `doa4_cvars.cpp`, and `dead_or_alive_4_app.h`**

- In `rpo_max_ping_hooks.cpp`:
  - Add `constexpr uint32_t kLanguageItemAddr = 0x82E6FACCu;` (verified from `re/decomp/r34_c_after/82A3AD98.c:38-41`, one `0x34`-byte `UiMenuItem` before `kFlagItemAddr = 0x82E6FB00u`) so exiting `Max Ping (16)` Up restores `Language (14)` cleanly (`focusedPtr = kLanguageItemAddr`, `focusedRow = 14`, `RestoreNativeItemHelpBar(kLanguageItemAddr)`).
  - Update `sub_824AC578` input gating: exclude `kCreateLanguageRowIndex (14)` from `plain_row` alongside `Flag (15)` and `Create (0)`; poll `down` on `Language (14)`, poll BOTH `right` and `down` on `Flag (15)`, and poll `create_x` (`sub_824A46B8`) when browsing any custom widget (`custom_focused && !editing`) as well as on native rows.
  - Draw Row 17 (`Alpha-152`) in left column (`kLeftColX = 350`) and Row 18 (`DOA2U Stages`) in right column (`kRightColX = 930`), both at `row17_y = row15_y + row_h` (`kPickerAlphaScrollY = -935`), dimming `DOA2U Stages` when `!HasLocalDoa2uStages()`.
  - Draw blinking Left/Right side arrows on `Max Ping (16)`, `Alpha-152 (17)`, and `DOA2U Stages (18)` **only when `editing == true` on that widget** (matching native rows!).
  - Handle **X** ("Create session") while browsing any custom widget (`kMaxPing`, `kAlpha152`, `kDoa2uStages`): trigger first-time notice if due (`Alpha-152` or `DOA2U Stages`), otherwise jump cleanly into Create Lobby confirm (`sub_824AD8C0` / native X path).
  - Support first-time notice modal for `DOA2U Stages: Required` (`online_doa2u_stages_notice_seen`, mirroring `online_alpha152_notice_seen` cleanly; if both Alpha-152 and DOA2U Stages are enabled and unseen, show one after the other or mark seen on A confirm).
  - Sync `live::SetCreateDoa2uStages` in `OpenMenuFromCvar`, `OnCreateLobbyConfirmBegin`, `OnCreateLobbyConfirmEnd`, and value change.
- In `rpo_lobby_rules.h/.cpp` & `rpo_lobby_rules_hooks.cpp`:
  - Read `live::CurrentRoomDoa2uStagesRequired()`, pass to `ComputeRulesCardLayout`, draw `kDoa2uStagesIndicatorText` (or `kAlphaAndDoa2uIndicatorText` when both are on) on the bottom indicator row.
- In `src/doa4_cvars.cpp` & `src/dead_or_alive_4_app.h`:
  - Add `REXCVAR_DEFINE_BOOL(online_doa2u_stages_notice_seen, false, "DOA4", ...)` and persist in `UiTick()` right next to `online_alpha152_notice_seen`.

- [ ] **Step 4: Run `rpo_max_ping`, `rpo_lobby_rules`, and `np_handoff` host tests**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_rpo_max_ping_test.bat
.\tests\host\run_rpo_lobby_rules_test.bat
.\tests\host\run_np_handoff_test.bat
```
Expected: All 3 print `PASSED: ... 0 failures`.

- [ ] **Step 5: Commit Task 5**

```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
git add src/retail/rpo_max_ping.h src/retail/rpo_max_ping.cpp src/retail/rpo_max_ping_hooks.h src/retail/rpo_max_ping_hooks.cpp src/retail/rpo_lobby_rules.h src/retail/rpo_lobby_rules.cpp src/retail/rpo_lobby_rules_hooks.cpp src/doa4_cvars.cpp src/dead_or_alive_4_app.h tests/host/rpo_max_ping_host_test.cpp tests/host/rpo_lobby_rules_host_test.cpp tests/host/np_handoff_host_test.cpp
@'
feat(ui): fix Create Lobby 2-column browse/edit navigation, add DOA2U Stages option, and show rules card badge
'@ | git commit -F -
```

---

### Task 6: Live Game Stage Select Hooks, Virtual Stage IDs (`0x40..0x7E`), Startup Fingerprints, & Unranked-with-Zack-Cash Settlement

**Files:**
- Modify: `src/doa4_doa2u_stages.h`, `src/doa4_doa2u_stages.cpp` (replace appended cards with two-row carousel backed by `select::TwoRowState`; virtual ID resolution in `OnStagePreview`, `ResolveStageSelectConfirm`, `OnFightStageLoad`, `OnOnlineRoomSelectionBegin`/`OnOnlineRoomSelectionEnd`, `sub_82401268`, `sub_82401300`, `sub_823EF9C0`; deterministic online snowman via `SnowmanOnlineRound`; `IsDoa2uMatchStage`; `LocalStageDigests()` exposed from `Install`, computing SHA-256 of `stage_dat.bin + motion.bin` via `doa4::Sha256Hasher` for canonical `custom_stages/slots/` folders)
- Modify: `src/doa4_stage_tiers_hooks.cpp:408-625` (delegate Up/Down on `0xFF` & Row 1 to `doa2u_stages::HandleStageSelectUpDown`; delegate `0x7E` & `0x40..0x7D` confirm to `doa2u_stages::ResolveStageSelectConfirm`; clean banner substitution + role-aware pills/arrows in `sub_82538438`; clean `0x7E` preview clear in `sub_8252C2A8`)
- Modify: `src/doa4_suits_hooks.cpp:1016-1057,2326-2369` (run `OnStageListInit` in DOA ONLINE rooms too; wrap `0x833FC06E` virtual stage ID safely around `__imp__sub_823E8AF8` so `0x82C59D9C` is never read OOB!)
- Modify: `src/dead_or_alive_4_app.h:1430-1450` (pass `doa2u_stages::LocalStageDigests()` to `doa4::rpo::live::SetLocalDoa2uStages(...)` after `Install`, before `OnlineStart`)
- Modify: `src/retail/rpo_economy_hooks.cpp` (add `unranked_stage = doa4::doa2u_stages::IsDoa2uMatchStage(base)`, set `kMatchStartFlagUnrankedStage` on `MATCH_START_EX`, unify `unranked = unranked_alpha || unranked_stage` across stats suppression, post-match Zack Cash display, grade display, and room bonus)
- Modify: `tests/host/doa2u_stage_motion_host_test.cpp` (verify `StageDigest` SHA-256 computation helper matches `manifest.txt` `stage_dat.bin + motion.bin` order — already links `src/doa4_sha256.cpp`!)
- Modify: `tests/tools/test_stage_wiring.py` (update wiring assertions for online `rpo_room_stages_ok` gate, new hooks `sub_82401268`/`sub_82401300`, two-row Stage Select, and `sub_823EF9C0` online spectator handling while preserving every safety invariant)

**Interfaces:**
- Consumes: Task 3 (`doa4_doa2u_stage_ids.h`, `doa4_doa2u_stage_select.h`, `doa4_doa2u_stage_gate.h`, `doa4_doa2u_stage_snowman.h`); Task 4 (`rpo::live::SetLocalDoa2uStages`, `RoomSharedDoa2uStages`, `RoomSharedDoa2uStagesForMembers`).
- Produces:
  - `doa4::doa2u_stages` (`doa4_doa2u_stages.h`):
    - `std::vector<StageDigest> LocalStageDigests()` (populated by `Install` from verified manifest fingerprints + SHA-256 of canonical `custom_stages/slots/` folders)
    - `void OnStageListInit(PPCContext& ctx, uint8_t* base)` — keeps Row 0 retail list untouched; computes snapshotted DOA2U row (offline: all loaded slots; online: frozen guest room roster `0x833FBFA6` intersected via `rpo::live::RoomSharedDoa2uStagesForMembers`) into `TwoRowState`; restores Row 1 or normalizes stale virtual ID to `0xFF` per `TwoRowState::OnSelectEnter` (**Review Focus #5**).
    - `void OnStagePageOpen(PPCContext& ctx, uint8_t* base)` — re-applies Row 1 buffer if `TwoRowState::active_row() == kDoa2u`, else keeps retail list untouched.
    - `bool HandleStageSelectUpDown(PPCContext& ctx, uint8_t* base, int dir)` — drives `TwoRowState::HandleUpDown`: switches Row 0 `0xFF` ↔ Row 1 `0x7E` (swapping `kStageListPtrAddr`, `kStageListCntAddr`, `kStageListEntries`, `kCarouselVisibleCount`, calling `sub_8252C8C0` scroll reset, writing `DAT_8310b710`, calling `sub_82538E88`), or cycles Frozen Peaks `0x40 ↔ 0x41 ↔ 0x42` (writing `DAT_8310b710` + calling `sub_82538E88`).
    - `std::optional<uint8_t> ResolveStageSelectConfirm(PPCContext& ctx, uint8_t* base, uint8_t raw_stage)` — resolves `0x7E` via synced `sub_825211D0(0x82E76374)` + `sub_824061A0` (50/50 Blizzard/Clear), passes through `0x40..0x7D` if in active snapshot.
    - `bool OnStagePreview(PPCContext& ctx, uint8_t* base)` — handles `0x7E` (clears preview like `0xFF`, returns `true` to skip `__imp__sub_8252C2A8`) and `0x40..0x7D` (activates files/tier/weather into Tatami `0x17`, reloads stale Tatami slot, rewrites `ctx.r3 = 0x17`, returns `false` so `__imp__sub_8252C2A8` loads `0x17`).
    - `const char16_t* StageSelectPillLabel(const uint8_t* base, uint8_t raw_stage, bool is_picker)` — returns `u"DOA2U STAGES"` on `0xFF` (picker only when DOA2U available), `u"DOA2U RANDOM"` on `0x7E`, and stage/variant label on `0x40..0x7D`.
    - `bool StageSelectShowArrows(const uint8_t* base, uint8_t raw_stage)` — true on `0xFF` (when DOA2U available), `0x7E`, and `0x40..0x42` (Frozen Peaks).
    - `uint8_t StageSelectBannerProxy(uint8_t raw_stage)` — maps `0x7E → 0xFF`, `0x40..0x7D → 0x17`, else identity.
    - `uint8_t OnOnlineRoomSelectionBegin(uint8_t* base)` / `void OnOnlineRoomSelectionEnd(uint8_t* base, uint8_t saved_raw_stage)` — temporarily maps `0x833FC06E` (`0x40..0x7D`) to `0x17` across `__imp__sub_823E8AF8` (preserving bit 7 hazards flag), restores `0x833FC06E` & `0x82FCC96E`, and sets `0x830AD0BD = raw_stage`, `0x830AD0BE = 0xFF`.
    - `void OnFightStageLoad(uint8_t* base)` — resolves `0x830AD0BD` (`0x40..0x7D`) or online spectator `req == 0xFF` (`0x833FC06E & 0x7F` in `0x40..0x7D`) into Tatami `0x17` + sets `g_active_virtual_stage_id` + rewrites `0x830AD0BD = 0x17`; calls `RestoreTatami(base)` for retail stages.
    - `bool IsDoa2uMatchStage(const uint8_t* base)` — true iff active online/offline bout stage (`0x833FC06E & 0x7F`, `g_active_virtual_stage_id`, or `IsCustomStageActive(base)`) is a DOA2U stage.

- [ ] **Step 1: Update `tests/tools/test_stage_wiring.py` and `tests/host/doa2u_stage_motion_host_test.cpp` first (TDD)**

- In `tests/host/doa2u_stage_motion_host_test.cpp`: add a test verifying the SHA-256 `(dat_bytes || motion_bytes)` digest helper produces the exact 32-byte fingerprint matching `manifest.txt` format.
- In `tests/tools/test_stage_wiring.py`: update the expected gate expression (`rpo_room_stages_ok`), hook lists (adding `sub_82401268`, `sub_82401300`), public function lists, and `sub_823EF9C0` / `sub_825381A0` checks so they test the new two-row + online-room invariants while keeping every safety check (`no_music_player`, `no_path_goes_through_the_code_page`, `no_hook_acts_without_a_stage`, `every_hook_asks_the_gate_first`, `no_replay_of_our_stages`).

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_doa2u_stage_motion_test.bat
py -3 -I tests/tools/test_stage_wiring.py
```
Expected: FAIL (new wiring not yet implemented).

- [ ] **Step 2: Implement `LocalStageDigests()` + dev-folder SHA-256 computation in `doa4_doa2u_stages.cpp::Install` and wire `SetLocalDoa2uStages`**

- In `doa4_doa2u_stages.cpp::Install`, for each loaded slot: if `stage.files.fingerprint` parses via `ParseFingerprintHex` and `stage.files.stages_version > 0`, record `{name, stages_version, fp}`; else if `stage.files.fingerprint.empty()` and `stage.files.name` is in `kStageNames` (canonical dev folder under `custom_stages/slots/`), compute `Sha256Hasher` over `stage.dat` bytes followed by `stage.motion` file bytes (already validated by `g_tables.Load`) and record `{name, /*stages_version=*/1u, fp}` (leaving `doa4_doa2u_stage_library.cpp` completely independent of `doa4_sha256.cpp` so none of the 6 library-linked host tests need extra `.cpp` files!). Sort recorded `StageDigest`s by `name` ascending.
- Assign each loaded slot its virtual base ID (`BaseIdForSlotName(name)` → `0x40`/`0x43`/`0x44`, or sequential offline-only IDs `0x45..0x7D` for unknown custom dev folders).
- In `src/dead_or_alive_4_app.h` right after `doa2u_stages::Install(...)` (and before `OnlineStart`), call `doa4::rpo::live::SetLocalDoa2uStages(doa4::doa2u_stages::LocalStageDigests())`.
- Also ensure `RestoreTatami` runs when leaving an online room (via `GateOpen` on `sub_82403200` whenever `rpo_room_stages_ok` drops to false).

- [ ] **Step 3: Implement two-row Stage Select, virtual ID hooks, and deterministic online snowman in `doa4_doa2u_stages.h/.cpp`, `doa4_stage_tiers_hooks.cpp`, and `doa4_suits_hooks.cpp`**

- Replace `ShowOurCards` with `BuildDoa2uRowBuffer` (entries: `[0x7E (RANDOM thumb), 0x40, 0x43, 0x44, ...]`, never copying or modifying the retail list!) and `SwitchToRow0` / `SwitchToRow1` (updating `kStageListPtrAddr`, `kStageListCntAddr`, `kStageListEntries`, `kCarouselVisibleCount`, calling `sub_8252C8C0` to reset scroll position to index 0, writing `DAT_8310b710`, calling `sub_82538E88`).
- In `sub_82537458` (`src/doa4_suits_hooks.cpp:1016`): call `doa4::doa2u_stages::OnStageListInit(ctx, base)` AFTER `__imp__sub_82537458` in **both** offline and DOA ONLINE (`!fixed` AND `fixed` paths — right after `CloseTagWindow` on the `fixed` path!).
- In `sub_823E8AF8` (`src/doa4_suits_hooks.cpp:2326`): wrap `__imp__sub_823E8AF8` with `OnOnlineRoomSelectionBegin(base)` / `OnOnlineRoomSelectionEnd(base, saved_raw_stage)` so `0x40..0x7D` in `0x833FC06E` never reads `g_stage_LinkedStageIds` (`0x82C59D9C`) out of bounds.
- In `sub_82538A88`, `sub_82538438`, `sub_825382A8`, `sub_8252C2A8`, `sub_823E45F8` (`src/doa4_stage_tiers_hooks.cpp`): wire the new `doa2u_stages::*` functions cleanly (keeping `sub_82538438` role-aware for `kPicker` vs `kSpectator`, and keeping `0x7E` banner proxy `0xFF` and `0x40..0x7D` banner proxy `0x17`).
- Add `REX_HOOK_RAW(sub_82401268)` and `REX_HOOK_RAW(sub_82401300)` in `src/doa4_doa2u_stages.cpp` mapping `ctx.r3` in `0x40..0x7D` → `g_aqu_stage_id` (`0x17`).
- Update `REX_HOOK_RAW(sub_823EF9C0)`: when `doa4::rpo::gate::InRoom()`, check `room_stage = base[0x833FC06E] & 0x7F`; if `IsDoa2uMatchStageId(room_stage)` and `StagesAllowedNow(base)`, activate `room_stage` into `0x17` and replace any `room_stage` entry in `g_stage_SlotStageIds[0..1]` (`0x83035CC4`) with `0x17`; otherwise call `RestoreTatami(base)` (offline replays stay Tatami).
- Update `ResetRoundStageState` (`doa4_doa2u_stages.cpp:1657`): when `doa4::rpo::gate::InRoom()`, read `match_id = LoadBe64(base, 0x830C1CB0u + 8u)` (`rpo::match::kNmMatchId`, `src/retail/rpo_match.h:243`), increment `g_online_round_counter` (reset to 0 when `match_id` changes and snapshotted in `RollbackSnap`), and compute `g_gl1_snowman_present = SnowmanOnlineRound(match_id, g_online_round_counter, base[kGameModeAddr])`.

- [ ] **Step 4: Wire unranked-with-Zack-Cash on DOA2U stages in `src/retail/rpo_economy_hooks.cpp`**

- Compute `const bool unranked_stage = doa4::doa2u_stages::IsDoa2uMatchStage(base);` right beside `unranked_alpha` at bout start (`:822`) and bout end (`:948`).
- Store `unranked_alpha` and `unranked_stage` in `g_active_match`, set `unranked = unranked_alpha || unranked_stage` for local stats snapshot/restore, `SetSuppressStatsWrite`, `g_last_match_unranked`, and room bonus handling.
- In `MATCH_START_EX` (`:901-915`): send `MATCH_START_EX` whenever `unranked_alpha || unranked_stage` with `msg.flags = (unranked_alpha ? kMatchStartFlagUnrankedAlpha : 0u) | (unranked_stage ? kMatchStartFlagUnrankedStage : 0u)`.

- [ ] **Step 5: Run host tests and Python wiring checks**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_doa2u_stage_motion_test.bat
.\tests\host\run_doa2u_stage_library_test.bat
.\tests\host\run_stage_tiers_test.bat
py -3 -I tests/tools/test_stage_wiring.py
py -3 -I -m unittest tests.tools.test_release_tools
```
Expected: All pass with 0 failures!

- [ ] **Step 6: Commit Task 6**

```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
git add src/doa4_doa2u_stages.h src/doa4_doa2u_stages.cpp src/doa4_stage_tiers_hooks.cpp src/doa4_suits_hooks.cpp src/dead_or_alive_4_app.h src/retail/rpo_economy_hooks.cpp tests/host/doa2u_stage_motion_host_test.cpp tests/tools/test_stage_wiring.py
@'
feat(stages): wire two-row Stage Select, virtual ID hooks, startup stage digests, and unranked-stage economy
'@ | git commit -F -
```

---

### Task 7: Full Rollback Integration (`HostSnap`, Tier-Crossing Restore, Re-Sim Suppression, & `DOA4_RB_ANNOUNCE` Audit)

**Files:**
- Modify: `src/rollback/rb_host_ring.h` (embed `doa4::doa2u_stages::RollbackSnap doa2u_stage{};` in `HostSnap`)
- Modify: `src/rollback/rb_driver_glue.cpp` (capture in `CaptureHostSnap` `:203`, read `pre_load_tier = ActiveTierForRollback()` before `LoadCut`, call `RestoreRollbackHostState` in `apply_fn` `:762`, and call `SyncRestoredGuestStage` after `LoadCut == RbLoad::kOk` `:781`)
- Modify: `src/rollback/rb_rung2_glue.cpp` (capture & restore `doa2u_stage_` beside `alpha_trail_` & `moves_` so rung-2 sweep testing works on DOA2U stages too!)
- Modify: `src/doa4_doa2u_stages.h`, `src/doa4_doa2u_stages.cpp` (`SnapshotRollbackState()`, `ActiveTierForRollback()`, `RestoreRollbackHostState(const RollbackSnap&)`, `SyncRestoredGuestStage(PPCContext&, uint8_t*, uint8_t, const RollbackSnap&)`, `DOA4_RB_ANNOUNCE` on every guest write, skip cosmetic VBUF writes & `PlayCustomStageSfx` during `rpo::rollback::ResimActive()`)
- Modify: `src/doa4_doa2u_stage_restore.h`, `src/doa4_doa2u_stage_guards.h`, `src/doa4_doa2u_vbuf_ring.h` (`#include "rollback/rb_announce.h"` and `DOA4_RB_ANNOUNCE` before every guest write)
- Modify: `src/rollback/announce_sites.txt` (complete rows for all `src/doa4_doa2u_stage*`, `src/doa4_doa2u_vbuf_ring.h`, and any modified rows in `src/retail/` / `src/doa4_*_hooks.cpp`)
- Modify: `tests/host/rb_host_ring_host_test.cpp`, `tests/host/doa2u_stage_restore_host_test.cpp`

**Interfaces:**
- Consumes: Task 3 `src/doa4_doa2u_stage_rollback.h` (`RollbackSnap`); `src/retail/rpo_rollback_runtime.h` (`ResimActive()`).
- Produces:
  - `doa4::rb::HostSnap::doa2u_stage` (`doa4::doa2u_stages::RollbackSnap`)
  - `doa4::doa2u_stages::RollbackSnap SnapshotRollbackState()` (reads gameplay host globals; safe to call when no DOA2U stage is active → returns `{.active = false}`)
  - `uint8_t ActiveTierForRollback()` (returns current `g_active_tier` BEFORE `LoadCut` so `LoadRpoCut` knows whether the rewind crossed GL1 ↔ GL2!)
  - `void RestoreRollbackHostState(const RollbackSnap& snap)` (runs inside `LoadRpoCut`'s `apply_fn` while threads are parked — restores all gameplay host globals from `snap`, including `g_active_virtual_stage_id`, `g_active_stage_kind`, `g_active_tier`, `g_selected_start_tier`, `g_gl1_clear_weather`, `g_gl1_snowman_present`, `g_gl1_snowman_broken`, `g_gl2_crystal_broken`, `g_active_dat_ptr`, `g_round_active_frames`, `g_online_round_counter`, all cliff/slope fields, `g_gl1_slope_win_edge_ang`, `g_fighter_track[0..1]` gameplay fields, `g_swap.slope_held`/`own_slope`, `g_gl_rng_state`)
  - `void SyncRestoredGuestStage(PPCContext& ctx, uint8_t* base, uint8_t pre_load_tier, const RollbackSnap& snap)` (runs on the main guest thread immediately after `TheDriver().LoadCut(...) == RbLoad::kOk`, right beside `CloseSpeculativeAdxf` at `rb_driver_glue.cpp:781`):
    1. If `!snap.active` or `base == nullptr`: returns immediately.
    2. Syncs `g_walls` `.off` flags and re-applies `SetPropWallEnabled` (snowman + 5 crystals) and `SetGl1CliffRimWallsEnabled` against `snap.walls_*_off` whenever guest wall memory disagrees.
    3. If `pre_load_tier != snap.active_tier` **(Review Focus #4)** (rollback crossed GL1 ↔ GL2 cliff drop): calls `InstallD2ucCollisionBlock(ctx, base, snap.active_tier)` so `Floor`, `StageEdgeWorld`, and wall tables match `snap.active_tier` byte-for-byte.
    4. Re-syncs `SetAquCliffVtable(base, snap.active_stage_kind == 1u && snap.active_tier == 0u)` and `UpdateAquEnvironment(base)` (covering image `.data` tables `0x82C2A6F8` / `0x82C44660` / `0x82C47498` / `0x82C43E68` outside `rb_data_owners.inc`).

- [ ] **Step 1: Write failing host tests in `rb_host_ring_host_test.cpp` and `doa2u_stage_restore_host_test.cpp`**

- `tests/host/rb_host_ring_host_test.cpp`:
  - Assert `HostSnap` carries `doa2u_stage` (`RollbackSnap`) with non-default Frozen Peaks cliff-slope + snowman + crystal + rim-wall values across `HostRing::Push` / `FindByNp` / `PruneAfter`.
- `tests/host/doa2u_stage_restore_host_test.cpp`:
  - **(Review Focus #4 — pure state & wall sync test):** Simulate GL1 state (`active_tier = 0`, `walls.rim_off = true`, `walls.snowman.off = true`) → advance to GL2 (`active_tier = 1`, `walls.crystals[0].off = true`, `walls.rim_off = false`) → verify `StageWalls::SyncFromSnap` restores rim wall off, snowman wall off, and crystal[0] wall back ON cleanly in guest memory!

- [ ] **Step 2: Run the 2 host tests + `test_rb_announce_sites.py` to verify they fail**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_rb_host_ring_test.bat
.\tests\host\run_doa2u_stage_restore_test.bat
py -3 -I tests/tools/test_rb_announce_sites.py
```
Expected: FAIL.

- [ ] **Step 3: Wire `HostSnap`, `CaptureHostSnap`, `LoadRpoCut`, `Rung2Hook`, and `SnapshotRollbackState` / `RestoreRollbackHostState` / `SyncRestoredGuestStage`**

- Add `doa4::doa2u_stages::RollbackSnap doa2u_stage{};` to `HostSnap` (`src/rollback/rb_host_ring.h`).
- Wire capture & restore in `src/rollback/rb_driver_glue.cpp` and `src/rollback/rb_rung2_glue.cpp`.
- Implement `SnapshotRollbackState`, `ActiveTierForRollback`, `RestoreRollbackHostState`, and `SyncRestoredGuestStage` in `src/doa4_doa2u_stages.cpp` (and helper `StageWalls::SyncFromSnap` in `src/doa4_doa2u_stage_restore.h`).
- Guard cosmetic-only work during `doa4::rpo::rollback::ResimActive()`:
  - In `PlayCustomStageSfx`: return early when `doa4::rpo::rollback::ResimActive()` (preventing phantom audio bursts on re-sim ticks).
  - Skip purely cosmetic VBUF particle/water/fish/fade-occluder uploads (`UpdateDynamicParticles`, `PublishDynamicVbuf`, `UpdateFadeOccluders`) when `doa4::rpo::rollback::ResimActive()` while **keeping** all gameplay/physics/destructible/cliff-transition hooks running identically!

- [ ] **Step 4: Add `DOA4_RB_ANNOUNCE` to every guest write in DOA2U stage files & update `src/rollback/announce_sites.txt`**

- Include `"rollback/rb_announce.h"` in `doa4_doa2u_stages.cpp`, `doa4_doa2u_stage_restore.h`, `doa4_doa2u_stage_guards.h`, and `doa4_doa2u_vbuf_ring.h`.
- Announce every guest write (`StoreBe16`, `StoreBe32`, `StoreBeFloat`, `WriteBe16`, `WriteBe32`, `WriteBeFloat`, `StageWalls::Set`, `StageWalls::SetRim`, `SlopeOn`/`SlopeOff`/`PutSlopeBack`, `SetFiles`, `PutRowsBack`, `SetTable`, `ShowList`/`PutListBack`, `VbufRing::Restore`, `memcpy`/`memset` into guest RAM in `doa4_doa2u_stages.cpp`).
- Update `src/rollback/announce_sites.txt` for every new/modified line across `src/**`, then run `py -3 -I tests/tools/test_rb_announce_sites.py` until **0 failures**!

- [ ] **Step 5: Run rollback host tests and audit scripts**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
.\tests\host\run_rb_host_ring_test.bat
.\tests\host\run_doa2u_stage_restore_test.bat
py -3 -I tests/tools/test_rb_announce_sites.py
py -3 -I tests/tools/test_stage_wiring.py
```
Expected: All 4 pass with 0 failures!

- [ ] **Step 6: Commit Task 7**

```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
git add src/rollback/rb_host_ring.h src/rollback/rb_driver_glue.cpp src/rollback/rb_rung2_glue.cpp src/rollback/announce_sites.txt src/doa4_doa2u_stages.h src/doa4_doa2u_stages.cpp src/doa4_doa2u_stage_restore.h src/doa4_doa2u_stage_guards.h src/doa4_doa2u_vbuf_ring.h tests/host/rb_host_ring_host_test.cpp tests/host/doa2u_stage_restore_host_test.cpp tests/tools/test_stage_wiring.py
@'
feat(rollback): snapshot/restore DOA2U stage state across rollback cuts and announce all guest writes
'@ | git commit -F -
```

---

### Task 8: Full Build, Verification Suite, & Live Offline / DOA ONLINE Play-Test

**Files:**
- Verify only (or fix any build/test discrepancy discovered during full build & play-test; update `docs/RELEASE_CHECKLIST.md` only if it pins `m1-dev5` or `WIRE.md` entries).

**Interfaces:**
- Consumes: Tasks 1–7 complete on `feat/0.4.49-doa2u-stages`.
- Produces: Clean compiled game binary (with rollback enabled) + `d4ro` server binary + green full test suites + verified offline & DOA ONLINE pair/3-copy play-test evidence.

- [ ] **Step 1: Run full Go test suite**

Run: `Set-Location 'C:\Users\fsop1\doa4\wt-stages\server'; go test ./...`
Expected: `ok` for every package, 0 failures.

- [ ] **Step 2: Run all affected Windows host tests**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
$tests = @(
  'run_rpo_wire_test.bat', 'run_rp_switch_test.bat', 'run_rpo_client_test.bat',
  'run_rpo_live_rooms_test.bat', 'run_rpo_live_start_test.bat', 'run_rpo_live_qos_test.bat',
  'run_rpo_live_stats_test.bat', 'run_rpo_name_field_test.bat',
  'run_rpo_max_ping_test.bat', 'run_rpo_lobby_rules_test.bat', 'run_np_handoff_test.bat',
  'run_doa2u_stage_ids_test.bat', 'run_doa2u_stage_select_test.bat', 'run_doa2u_stage_gate_test.bat',
  'run_doa2u_stage_snowman_test.bat', 'run_doa2u_stage_library_test.bat', 'run_doa2u_stage_restore_test.bat',
  'run_doa2u_stage_guards_test.bat', 'run_stage_tiers_test.bat', 'run_rb_host_ring_test.bat'
)
foreach ($t in $tests) {
  Write-Host "=== $t ==="
  & ".\tests\host\$t"
  if ($LASTEXITCODE -ne 0) { throw "FAILED: $t" }
}
```
Expected: Every single test prints `PASSED: ... 0 failures` with exit code 0.

- [ ] **Step 3: Run Python tool & wiring suites**

Run:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages'
py -3 -I tests/tools/test_rb_announce_sites.py
py -3 -I tests/tools/test_stage_wiring.py
py -3 -I -m unittest tests.tools.test_release_tools tests.tools.test_np_tools
```
Expected: All suites exit 0 with 0 failures.

- [ ] **Step 4: Build `dead_or_alive_4` (with rollback target) & `d4ro` server binary**

Run the worktree's configured CMake build preset (check `CMakePresets.json` / existing `out/build/` directory first) to compile both the game executable with `DOA4_ROLLBACK=ON` and `server/cmd/d4ro`:
```powershell
Set-Location 'C:\Users\fsop1\doa4\wt-stages\server'; go build ./cmd/d4ro
```
and CMake build of `dead_or_alive_4` / `dead_or_alive_4_rb` in `C:\Users\fsop1\doa4\wt-stages`.
Expected: Zero compile or link errors.

- [ ] **Step 5: Run live offline & 2-copy/3-copy DOA ONLINE verification (using local `d4ro` + play-test setup)**

Verify all 3 scenarios from Spec §8:
1. **Offline Stage Select:** Up/Down on `RANDOM` switches to DOA2U row (`DOA2U RANDOM`, `Frozen Peaks`, `New Zack Island`, `The Aquarium`); Up/Down on `DOA2U RANDOM` returns to DOA4 retail row on `RANDOM`; Up/Down on `Frozen Peaks` cycles `UPPER` ↔ `UPPER (CLEAR)` ↔ `LOWER`; retail `RANDOM` never rolls DOA2U stages; `DOA2U RANDOM` rolls only DOA2U stages; Sparring Reset & Fight Again work cleanly; "Save Replay" stays suppressed.
2. **Create Lobby UI:** Smooth 4-way navigation across `Grade/Language`, `Flag/Max Ping`, `Alpha-152/DOA2U Stages`, `Create`; A enters edit mode (side arrows blink), Left/Right cycles, A confirms / B reverts; X creates from custom rows; first-time unranked notice modal fires once and persists `online_doa2u_stages_notice_seen = true`; lobby rules card shows `DOA2U Stages: Required`.
3. **DOA ONLINE Pair & 3-Copy Tests (rollback active, `rp_fight_hash.txt` verified):**
   - **Optional room (2 DOA2U importers, 1 upscaled + 1 original):** DOA2U row unlocks automatically; play Frozen Peaks (triggering GL1→GL2 cliff drop + snowman/crystal shatter under rollback), New Zack Island, and The Aquarium → 0 desyncs (`rp_fight_hash.txt` equal on all ticks), `GpDelta = 0`, positive `CashDelta`.
   - **Optional room + non-importer joins:** In 3D lobby between bouts, DOA2U row disappears cleanly on next Stage Select; mid-bout (`ROOM_START`→`ROOM_END`), non-importer is blocked (`StatusDoa2uStagesRequired` / `RoomLookupStatusDoa2uStagesRequired`).
   - **Required room (`rpo_doa2u_stages="1"`):** Non-importer blocked with `"This lobby requires DOA2U stages. Import DOA2U stages in Extras to join."` on Custom Match join AND Friend Invite; Quick Match skips the incompatible room; importer joins and 3rd importer spectates live 3D DOA2U Stage Select preview & active match cleanly.

- [ ] **Step 6: Final clean git status check & commit any verification fixes**

Run: `Set-Location 'C:\Users\fsop1\doa4\wt-stages'; git status`
Expected: Working tree clean on `feat/0.4.49-doa2u-stages`, all commits verified, `wt-doa2u-stages` untouched.
