// Match-wait plan Task 5: the game-facing half of the frame-top wait in DOA ONLINE room matches. The rules are
// rpo_match.h's (pure, host-tested by tests/host/rpo_match_host_test.cpp); this file only reads the game's words, the
// cvars and the carrier, and logs. It is compiled by the game build only (no host runner).
//
// - REX_HOOK_RAW(sub_8242F6E0), the game's match step: counts lockstep ticks and stalls and marks the frame's scope
//   (which caller ran the step: ctx.lr == kMwFightCaller is the fight handler's call, MW-12; any other is a select scene).
//   It writes nothing to guest memory and calls the original exactly once. Outside a room it only calls the original.
// - OnFrameTop (rpo_match_hooks.h), every frame on the frame step's thread: when the other fighter's input for the next
//   tick T = tick + 1 has not arrived, waits for it up to rpo_match_wait_ms (rpo_match.h WaitForOthers), so the game's
//   step that follows in this frame finds it instead of stalling. The wait changes only WHEN the frame runs.
//
// Threads (D11): which host thread runs the step is not established (guest fibers share host threads), so no
// thread_local here; what the hook writes and OnFrameTop reads is an atomic, or the scope latch under g_latch_mu (held
// only around the latch's own calls, never across a call into the game, the carrier, rpo_live or a log). The hook never
// calls rpo_live or the carrier: it reads g_in_room, which OnFrameTop stores every frame (the first step after a room
// is joined is not counted: accepted).
//
// Logs (MW-14): "[doa4][RPO] " lines through REXLOG_INFO into game.log only (never rpo.log): the role line once per
// match id when state first reads 3, the give-up line, and the meter line once a second while state 3 was read. The
// guard lines (Task 7; in or out of a room): "match-guard on" once per process, when Recv first judged a datagram
// against the match table, and "match-guard nonmember_inputs=<total>" at most once a second, when the total rose (the
// total also counts the illegal start controls and ready words Recv refused, Task 7b; no line tells them apart).
// The meter at a match-id change (review F2, ruling P5-12): the old match's unfinished second is DROPPED with no line;
// the step hook's pending ticks/stalls (the old match's last steps) are discarded; the carrier snapshot and the
// meter's window restart at the change frame, whose `frames` / `late` count in the new match's first second. So the
// first line after a change covers the new match only. A room exit likewise drops the unfinished second.

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <mutex>
#include <optional>
#include <string>

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>

#include "rp_hash.h"
#include "rpo_carrier.h"
#include "rpo_live.h"
#include "rpo_match.h"
#include "rpo_match_hooks.h"

extern "C" {
// The match step (recomp.11.cpp:18640-19145). The block is the global kNetmatch; the step computes it itself
// (`lis r11,-31988; addi r31,r11,7344` = 0x830C1CB0): r3 is not the block.
REX_EXTERN(__imp__sub_8242F6E0);
}

namespace {
namespace mt = doa4::rpo::match;
namespace live = doa4::rpo::live;

constexpr uint32_t kMwNetmatch = doa4::rp::hash::kNetmatch;  // 0x830C1CB0
constexpr uint32_t kMwFightCaller = 0x82403E8C;              // MW-12: the fight handler's call of the step
constexpr int64_t kMwLateUs = 25000;                         // a frame gap above this counts `late`

// Written by the step hook (any guest thread), read by OnFrameTop.
std::atomic<bool> g_in_room{false};
std::atomic<uint32_t> g_ticks{0};
std::atomic<uint32_t> g_stalls{0};
std::mutex g_latch_mu;  // guards g_latch only
mt::ScopeLatch g_latch;

// OnFrameTop's own state: the frame step's thread only.
struct MwFrame {
  bool have_last = false;  // the frame clock: false after a reset (no `late` on the first frame)
  int64_t last_us = 0;
  bool window_started = false;
  mt::MeterWindow window;
  mt::MeterSecond second;
  bool state3_seen = false;  // state == 3 was read in this second
  bool fight_seen = false;   // a frame of this second had LastTakeWasFight
  doa4::rpo::CarrierCounters snapshot;  // the carrier's counters at the last boundary (or the window's start)
  mt::MatchIdWatch match_watch;
  mt::RoleOnce role;
  mt::GiveUp giveup;
  bool guard_on_logged = false;  // Task 7, for the process
  mt::GuardLine guard_line;
};
MwFrame& MwState() {
  static MwFrame* f = new MwFrame;  // never destroyed: the frame step may run while the process exits
  return *f;
}

int64_t MwNowUs() {
  return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

uint32_t MwLoad32(const uint8_t* base, uint32_t address) {
  return rex::memory::load_and_swap<uint32_t>(base + address);
}
uint64_t MwLoad64(const uint8_t* base, uint32_t address) {
  return rex::memory::load_and_swap<uint64_t>(base + address);
}

// The local id, ruling MW-21: as the game's getter sub_8244B318 reads it (rpo_match.h LocalIdAt); 0 = none.
uint64_t MwLocalId(const uint8_t* base) {
  const std::optional<uint32_t> at = mt::LocalIdAt(MwLoad32(base, mt::kLocalIdPointer));
  return at ? MwLoad64(base, *at) : 0;
}

void MwLog(const std::string& text) { REXLOG_INFO("[doa4][RPO] {}", text); }

int MwCvar(const char* name) { return int(rex::cvar::Query<int32_t>(name)); }
}  // namespace

// The match step: ticks and stalls for the meter, and the scope mark for the next OnFrameTop.
REX_HOOK_RAW(sub_8242F6E0) {
  if (!g_in_room.load(std::memory_order_relaxed)) {
    __imp__sub_8242F6E0(ctx, base);
    return;
  }
  const bool fight = uint32_t(ctx.lr) == kMwFightCaller;  // read before the call (F13: read, never written)
  const uint64_t id_before = MwLoad64(base, kMwNetmatch + mt::kNmMatchId);
  const uint32_t tick_before = MwLoad32(base, kMwNetmatch + mt::kNmTick);
  __imp__sub_8242F6E0(ctx, base);
  const uint64_t id_after = MwLoad64(base, kMwNetmatch + mt::kNmMatchId);
  const uint32_t tick_after = MwLoad32(base, kMwNetmatch + mt::kNmTick);
  const uint32_t stall = MwLoad32(base, kMwNetmatch + mt::kNmStall);
  g_ticks.fetch_add(mt::StepTickDelta(id_before, id_after, tick_before, tick_after), std::memory_order_relaxed);
  if (stall == 1) g_stalls.fetch_add(1, std::memory_order_relaxed);
  std::lock_guard<std::mutex> l(g_latch_mu);
  g_latch.OnStep(fight);
}

namespace doa4::rpo::match {

void OnFrameTop(uint8_t* base, uint32_t /*now_ms: too coarse for the wait figures; this file's own clock is used*/) {
  // (1) K for the carrier, in or out of a room (a change reaches the carrier on the next send)
  live::SetMatchRepeats(ClampMatchRepeats(MwCvar("rpo_match_repeats")));
  // and the match table for Recv's guard (Task 7)
  live::SetMatchBlock(base + kMwNetmatch);
  // (2) the room gate the step hook reads
  const bool in_room = live::InRoom();
  g_in_room.store(in_room, std::memory_order_relaxed);
  MwFrame& f = MwState();
  // the guard's lines (Task 7), in or out of a room
  if (!f.guard_on_logged && live::MatchGuardOn()) {
    f.guard_on_logged = true;
    MwLog("match-guard on");
  }
  if (const std::optional<std::string> line = f.guard_line.Due(live::NonmemberInputs(), MwNowUs())) MwLog(*line);
  if (!in_room) {
    {
      std::lock_guard<std::mutex> l(g_latch_mu);
      g_latch.TakeForFrame(0);  // clears it
    }
    g_ticks.store(0, std::memory_order_relaxed);
    g_stalls.store(0, std::memory_order_relaxed);
    f.have_last = false;
    f.window_started = false;
    f.second = MeterSecond{};
    f.state3_seen = false;
    f.fight_seen = false;
    return;
  }
  Carrier* const carrier = live::MatchCarrier();  // nullptr only if the carrier stopped since InRoom: no wait then
  // (3) the view, the local id
  const int64_t now = MwNowUs();
  const NetmatchView v = ReadNetmatch(base + kMwNetmatch);
  const uint64_t local_id = MwLocalId(base);
  if (!f.window_started) {
    f.window.Start(now);
    f.window_started = true;
    f.snapshot = carrier ? carrier->counters() : CarrierCounters{};
  }
  // (4) a new match id (0 included): a fresh give-up count and a fresh second (review F2: see the meter note at the
  // top). Before (5), so this frame's `frames` / `late` count in the new second. The old match's unfinished second is
  // dropped with no line.
  if (f.match_watch.Changed(v.match_id)) {
    f.giveup.Reset();
    // Frame N-1's steps (steps fold one frame late): the old match's last steps AND the step that started this match
    // (its stall, and with two steps a frame the second step's tick, are lost). So the first meter line after a
    // change has one frame fewer of steps than its `frames` (re-review M1; Task 8 reads that line with this in mind).
    g_ticks.exchange(0, std::memory_order_relaxed);
    g_stalls.exchange(0, std::memory_order_relaxed);
    f.second = MeterSecond{};
    f.state3_seen = false;
    f.fight_seen = false;
    f.snapshot = carrier ? carrier->counters() : CarrierCounters{};
    f.window.Start(now);
    f.window_started = true;
  }
  // (5) frames, late
  ++f.second.frames;
  if (f.have_last && now - f.last_us > kMwLateUs) ++f.second.late;
  f.last_us = now;
  f.have_last = true;
  const LocalMember me = FindLocal(v, local_id);
  // (6) the role line
  if (f.role.Due(v.match_id, v.state)) {
    MwLog(RoleLine(me, v.members, local_id != 0 && local_id == live::Xuid()));
  }
  // (7) scope and the wait's inputs. In scope while a peer is silent: the game keeps calling the step while it stalls,
  // so in_scope stays true and the give-up rule (GiveUp) bounds the cost (D14).
  const int scope = ClampMatchScope(MwCvar("rpo_match_scope"));
  const int cap_ms = ClampMatchWaitMs(MwCvar("rpo_match_wait_ms"));
  bool in_scope = false, fight = false;
  {
    std::lock_guard<std::mutex> l(g_latch_mu);
    in_scope = g_latch.TakeForFrame(scope);
    fight = g_latch.LastTakeWasFight();
  }
  // D13 (P4-18): InputArrived matches by sender id only, so any room member can vouch for another member's input. Here
  // that can only SHORTEN or skip a wait (the game still checks its own bits); the worst case is a frame that does not
  // wait, as without match-wait. Task 7's guard (GameMayTake, called in rpo_live.cpp's LivePort::Recv) protects the
  // game's own memory, not the carrier's arrival table, so this stands.
  const auto has_input = [carrier, &v](uint64_t sender, uint32_t frame) {
    return carrier != nullptr && carrier->InputArrived(v.match_id, sender, frame);
  };
  const WaitInputs w = ReadWaitInputs(v, local_id, carrier != nullptr, in_scope, cap_ms, has_input);
  // (8) the wait and the give-up rule: rpo_match.h FrameWait (host-tested). The other member's LastInputSeq is read once
  // per frame inside it (0 with no carrier). The guest bytes do not change while this thread waits (the game's socket
  // read runs later in the same main-loop pass), so others_ready re-runs ReadWaitInputs on the view read above; only
  // the carrier's table moves. run_wait runs only when ShouldWait(w), which needs online_room, so carrier is non-null.
  const FrameWaitOut fw = FrameWait(
      w, v, me, f.giveup,
      [carrier](uint64_t sender) { return carrier != nullptr ? carrier->LastInputSeq(sender) : uint32_t(0); },
      [&] {
        return WaitForOthers(
            cap_ms, MwNowUs,
            [&] { return ReadWaitInputs(v, local_id, true, in_scope, cap_ms, has_input).others_ready; },
            [carrier](int64_t remaining_us) { return carrier->WaitInput(std::chrono::microseconds(remaining_us)); });
      });
  if (fw.waited) {
    ++f.second.waits;
    f.second.wait_us_total += fw.waited_us;
    f.second.wait_us_max = std::max(f.second.wait_us_max, fw.waited_us);
    if (fw.hit_cap) ++f.second.capped;
    if (fw.gave_up) {
      ++f.second.gave_up;
      MwLog(GaveUpLine(v.tick + 1));
    }
  }
  // (9) the step hook's counts since the last frame
  f.second.ticks += g_ticks.exchange(0, std::memory_order_relaxed);
  f.second.stalls += g_stalls.exchange(0, std::memory_order_relaxed);
  if (v.state == 3) f.state3_seen = true;
  if (fight) f.fight_seen = true;
  // (10) the meter's second
  if (f.window.Due(MwNowUs())) {
    const CarrierCounters now_counters = carrier ? carrier->counters() : CarrierCounters{};
    if (f.state3_seen) {
      f.second.rep_used = now_counters.repeats_used - f.snapshot.repeats_used;
      f.second.bundles_bad = now_counters.bundles_bad - f.snapshot.bundles_bad;
      MwLog(MeterLine(f.second, int(v.delay), f.fight_seen ? Scope::kFight : Scope::kSelect));
    }
    f.second = MeterSecond{};
    f.state3_seen = false;
    f.fight_seen = false;
    f.snapshot = now_counters;
  }
}

}  // namespace doa4::rpo::match
