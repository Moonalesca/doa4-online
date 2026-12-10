# Spectator Smoothness Under Packet Loss — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Eliminate 400 ms spectator freezes, 500 ms ring wipes, backward rewinds, and mid-match single-path chunk loss without changing the wire protocol.

**Architecture:** Pure spectator packet parser, ring-skip recovery helper, and late-rewind tracker in `src/retail/rpo_match.{h,cpp}` tested by `rpo_match_host_test`; staggered 25 ms plain `0x29d` resend with per-member dedupe in `src/retail/rpo_carrier.{h,cpp}` tested by `rpo_carrier_host_test`; thin `REX_HOOK_RAW` wrappers on `sub_8243ADF8` and `sub_824395E0` in `src/retail/rpo_match_hooks.cpp`.

**Tech Stack:** C++20/23 (`clang-cl` / `clang++`), Ninja/CMake, standalone UBSan host test runners (`run_rpo_match_test.bat`, `run_rpo_carrier_test.bat`).

**Spec:** `docs/superpowers/specs/2026-12-08-spectator-smoothness-design.md`

## Global Constraints

- 100% wire-compatible with `0.4.23`, `0.4.24`, `0.4.25`, and `d4ro` server (`kMaxGamePayload == 1210`; plain 669-byte `0x29d` datagrams only).
- Zero effect on active fights (`state != 5` or `!g_in_room`).
- Lock order in `rpo_carrier.cpp` unchanged (`out_mu -> mu -> in_mu`; `Flush(s)` runs after releasing `mu`).
- All timers use `CarrierConfig::now_ms`.

## Review Focus

1. End-of-match stream timeout (`stall_frames > 60` when no future slot is filled) must still close the stream cleanly.
2. Initial out-of-order arrival before the first chunk plays (`!has_played`) must still be allowed by `SpectatorPlayTracker`.
3. `uint32_t` wraparound on `cur_chunk` / `pkt_seq` and `due_ms` must use modular signed differences (`int32_t(a - b)`).
4. Group-head relays receiving two copies of the same `(stream_key, block_seq)` must not schedule duplicate resends.
5. Room exit (`ClearRoom`), `Stop`, or member departure must drop pending resends so no stale `0x29d` leaves for departed peers.

---

### Task 1: Pure spectator block parser, ring recovery, and late-rewind tracker

**Files:**
- Modify: `src/retail/rpo_match.h`
- Modify: `src/retail/rpo_match.cpp`
- Test: `tests/host/rpo_match_host_test.cpp`

- [ ] **Step 1:** Write failing unit tests in `tests/host/rpo_match_host_test.cpp` covering `ParseSpectatorBlock` (valid kind 4/5, kind bit 31 set, bad length/header/type/kind), `RecoverSpectatorRing` (grace window boundary, skips 1/2/3 slots picking smallest, no-op when playing/no future slot/non-spectator/wraparound), and `SpectatorPlayTracker` (allows pre-play out-of-order, drops late duplicate of played or skipped chunk, allows forward/resync/kind 10, resets on state != 5 or new stream key, handles wraparound).
- [ ] **Step 2:** Run `tests\host\run_rpo_match_test.bat` and confirm compile/test failure.
- [ ] **Step 3:** Implement `SpectatorBlockInfo`, `ParseSpectatorBlock`, `SpectatorRingView`, `RecoverSpectatorRing`, and `SpectatorPlayTracker` in `src/retail/rpo_match.h` and `src/retail/rpo_match.cpp`.
- [ ] **Step 4:** Run `tests\host\run_rpo_match_test.bat` and confirm all checks pass.
- [ ] **Step 5:** Commit Task 1.

### Task 2: Staggered 25 ms plain `0x29d` resend in `rpo_carrier`

**Files:**
- Modify: `src/retail/rpo_carrier.h`
- Modify: `src/retail/rpo_carrier.cpp`
- Test: `tests/host/rpo_carrier_host_test.cpp`

- [ ] **Step 1:** Write failing unit tests in `tests/host/rpo_carrier_host_test.cpp` covering: primary `0x29d` leaves immediately and identical plain `0x29d` resend leaves after 25 ms (not at 20 ms); duplicate `SendFromGame` of the same `(stream_key, block_seq)` to the same member schedules only 1 resend (no relay amplification); `repeats == 0` disables spectator resends; `ClearRoom` / member removal cancels pending resends; non-spectator packets (e.g., kind 10 / 0x22) are not resent.
- [ ] **Step 2:** Run `tests\host\run_rpo_carrier_test.bat` and confirm failure.
- [ ] **Step 3:** Implement `spectator_resends` counter in `rpo_carrier.h` and bounded `spec_resends` queue + per-member 8-entry dedupe in `rpo_carrier.cpp` (`SendFromGame`, `OnTick`, `SetRoom`, `ClearRoom`, `Stop`).
- [ ] **Step 4:** Run `tests\host\run_rpo_carrier_test.bat` and confirm new group passes (and check all other groups).
- [ ] **Step 5:** Commit Task 2.

### Task 3: Wire `sub_8243ADF8` and `sub_824395E0` hooks and verify full build

**Files:**
- Modify: `src/retail/rpo_match_hooks.cpp`

- [ ] **Step 1:** Add `REX_EXTERN(__imp__sub_8243ADF8)` and `REX_EXTERN(__imp__sub_824395E0)` plus `REX_HOOK_RAW` wrappers gated on `g_in_room`, guarded by a dedicated mutex for `SpectatorPlayTracker`, resetting tracker when leaving a room in `OnFrameTop`.
- [ ] **Step 2:** Verify `rpo_match_host_test.bat`, `rpo_carrier_host_test.bat`, and compile `dead_or_alive_4.exe` (or CMake build of `wt-spectator-smooth`) cleanly with zero warnings/errors.
- [ ] **Step 3:** Commit Task 3.
