# Spectator Smoothness Under Packet Loss — Design Spec

**Date:** 2026-12-08
**Base Branch:** `0.4.25` (branch `spectator-smooth`)

## Problem

Under real UDP packet loss (~20% on a low-ping link), DOA4 online spectating stalls and snaps violently — especially when joining mid-match or spectating solo:

1. **Zero resend redundancy on `0x29d` spectator blocks:** `rpo_carrier` bundles 4 repeats (`rpo_match_repeats=4`) on type-9 fight inputs, but type-16 (`0x10`) kind `4/5` spectator blocks (669 B, 6 frames = 100 ms per packet) are sent once with 0 repeats. Mid-match joiners are placed alone as `group[0]` by `stream_AssignViewerSlot` (`0x8243A968`), so they receive only 1 copy per block (whereas full-match spectators in `group[1..3]` accidentally get 2 copies: direct from the fighter in `0x8243ABA0` + relayed by `group[0]` in `0x824395E0`).
2. **400 ms ring-stall penalty & 500 ms wipe cascade:** In `sub_8243ADF8`, when `slot_state[cur_chunk & 3] == 0`, retail DOA4 refuses to advance even when future chunks (`cur_chunk + 1..3`) are already buffered (`state == 1`). It pauses playback and holds the fight camera for 24 frames (400 ms) until `cur_chunk + 4` arrives in `sub_824395E0`. If `cur_chunk + 4` is also lost, `cur_chunk + 5` wipes all 4 slots and teleports 30+ frames (500+ ms).
3. **Late-duplicate backward rewind bug:** In `sub_824395E0` (`loc_82439720`), if `cur_chunk` is not playing (`slot_state != 2`) and a delayed duplicate of an already-played chunk `pkt_seq < cur_chunk` (within 2 chunks) arrives, retail rewinds `cur_chunk` backward to `pkt_seq` — replaying 6 frames twice and potentially overwriting a buffered future slot sharing `(pkt_seq & 3)`.

## Constraints

- **100% wire-compatible** with `0.4.23`, `0.4.24`, `0.4.25`, and the `d4ro` relay server: no new packet formats or bundle headers. `wire::kMaxGamePayload` is `1210` bytes, so two 669-byte `0x29d` blocks cannot be packed into one UDP payload.
- **Zero gameplay/desync impact on active fights:** spectator hooks run only when `g_in_room` is true and the stream struct is in spectator state (`state == 5`).
- **All new logic is pure and unit-tested** in `rpo_match_host_test` and `rpo_carrier_host_test` with deterministic clocks and UBSan + STL hardening.

## Design

### 1. Spectator-side ring recovery & late-rewind guard (`src/retail/rpo_match.h`, `rpo_match.cpp`, `rpo_match_hooks.cpp`)

- **Pure parser `ParseSpectatorBlock(span<const uint8_t>)`:** validates `size == 0x29D`, header `body_len + voice_len + 2 == 0x29D`, `type == 0x10`, `(kind & 0x7FFFFFFF) in {4, 5}`, and extracts `sender_id`, `stream_key`, `kind`, `block_seq`, `group_head`.
- **Ring recovery (`RecoverSpectatorRing`, hook on `sub_8243ADF8`):** after `__imp__sub_8243ADF8`, when `g_in_room`, `state == 5`, `slot_state[cur_chunk & 3] == 0`, and `stall_frames >= 4` (~83 ms grace window — long enough for staggered resends or group-head relays to arrive without skipping): scan `k = 1..3` for the smallest `k` where `slot_state[(cur_chunk + k) & 3] == 1`. If found, advance `cur_chunk += k`, mark `slot_state[cur_chunk & 3] = 2`, reset `sub_frame = 0`, `record_idx = (cur_chunk & 3) * 6`, and `stall_frames = 0`. If no future slot is filled (e.g. end of match), do nothing so retail's `stall_frames > 60` stream-close timeout works unchanged.
- **Late-rewind guard (`SpectatorPlayTracker`, hook on `sub_824395E0`):** observe active playback (`state == 5 && slot_state[cur_chunk & 3] == 2`) to track `max_played` per `stream_key`. Before `__imp__sub_824395E0`, if `state == 5`, incoming packet is kind `4/5` for the active `stream_key`, `slot_state[cur_chunk & 3] != 2`, `1 <= cur_chunk - pkt_seq < 3`, and `int32_t(pkt_seq - max_played) <= 0`, return early without calling `__imp__sub_824395E0`. Initial out-of-order startup before any chunk has played (`!has_played`) and kind `10` stream-close packets are untouched.

### 2. Sender-side staggered plain `0x29d` resend (`src/retail/rpo_carrier.h`, `rpo_carrier.cpp`)

- In `Carrier::SendFromGame`, when `ParseSpectatorBlock(datagram)` succeeds and `k > 0` (`rpo_match_repeats > 0`):
  - Check a small per-member dedupe history (last 8 `(stream_key, block_seq)` pairs) so group-head relays receiving two copies of the same block do not amplify resends.
  - If not yet seen for this member, record `(stream_key, block_seq)` and enqueue a plain copy in `spec_resends` (bounded to 64 entries) due at `now + 25 ms` (using `CarrierConfig::now_ms`).
- In `Carrier::Impl::OnTick` (runs every 5 ms), flush all due `spec_resends` whose destination is still in `members` via that member's current path (`kDirect` or `kRelay`), updating send counters and `c.spectator_resends`.
- Clear `spec_resends` and per-member spectator dedupe history on `ClearRoom`, `Stop`, and room-token changes in `SetRoom`.
- 25 ms stagger avoids short burst drops while arriving ~75 ms inside a 100 ms chunk's playback window, so unpatched `0.4.23`/`0.4.24` spectators deduplicate it cleanly without triggering `loc_82439720`.
