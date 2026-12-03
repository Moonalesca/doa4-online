// Match-wait plan Task 5: the game-facing half of the frame-top wait in DOA ONLINE room matches, and (Task 8a) of the
// take of arrived inputs before the match step. The rules are rpo_match.h's (pure, host-tested by
// tests/host/rpo_match_host_test.cpp); this file only reads the game's words, the cvars and the carrier, runs the game's
// receive for the take, and logs. It is compiled by the game build only (no host runner).
//
// - REX_HOOK_RAW(sub_8242F6E0), the game's match step: counts lockstep ticks and stalls and marks the frame's scope
//   (which caller ran the step: ctx.lr == kMwFightCaller is the fight handler's call, MW-12; any other is a select scene).
//   Beside them, by the pass's StepClass: the ticks it advanced (t0..t2) and the stalls (s0..s2). This hook writes
//   nothing to guest memory and calls the original exactly once. Outside a room it only calls the original.
// - OnFrameTop (rpo_match_hooks.h), every frame on the frame step's thread: when the other fighter's input for the next
//   tick T = tick + 1 has not arrived, waits for it up to rpo_match_wait_ms (rpo_match.h WaitForOthers). The wait
//   changes only WHEN the frame runs, and alone it does not help this frame's step: in one pass the step runs BEFORE the game's
//   socket read (the slots, generated/default/dead_or_alive_4_recomp.17.cpp:71831; the read sub_82449EA8, :72029), so an
//   input that came during the wait is still only in the carrier's ring when the step looks.
//   In a room it also repeats the lead's end notice while a match end waits for its end acks (Task 8b, ruling MW-26;
//   rpo_match.h EndResend, live::ResendEnd): its own sends, no guest memory written.
// - REX_HOOK_RAW(sub_824F31E8), the scheduler that runs the slots, one call a pass (Task 8a; rulings MW-24, MW-25): in a
//   room, reads the match table once, classes the pass (ClassifyStep) and, when only the arrival table has the other's
//   input for T (ShouldTake), hands the game the inputs of the current match that are in the ring, through the game's
//   own recvfrom thunk and datagram handler (MwTake). Then it calls the original exactly once, with ctx as on entry.
//   Its guest writes: its own stack frame below r1 and whatever the game's receive writes; after the take it re-reads
//   nothing. It does not depend on the give-up state (that bounds waiting) and never takes with rpo_match_wait_ms 0.
//
// Threads (D11): which host thread runs the step is not established (guest fibers share host threads), so no
// thread_local here; what the hooks write and read, and OnFrameTop reads or writes, is an atomic, or the scope latch
// under g_latch_mu (held only around the latch's own calls, never across a call into the game, the carrier, rpo_live or
// a log). The step hook never calls rpo_live or the carrier; the scheduler hook does (MatchCarrier, the carrier's
// InputArrived, and through the game's receive GamePort().Recv under a live::InputsOnly). It runs on the thread of the
// frame step, in the same loop body, so the game's normal read is on that thread too. Both hooks read g_in_room, which
// OnFrameTop stores every frame before the scheduler of the same pass runs (the frame loop calls sub_824F4498, whose
// hook runs rp_live.cpp OnFrame, then sub_824F4878, which calls sub_824F31E8), so the first step after a join is
// counted; only a step in the pass in which the join itself happens is not: accepted. OnFrameTop also stores the
// published match box (match-box plan Task 1) through PublishBox: a value under its own mutex (rpo_match.cpp, held for
// the copy only) that any thread copies (the app's UI thread, PublishedBox, match-box plan Task 2).
//
// Logs (MW-14): "[doa4][RPO] " lines through REXLOG_INFO into game.log only (never rpo.log): the role line once per
// match id when state first reads 3, the give-up line, and the meter line once a second while state 3 was read. The
// guard lines (Task 7; in or out of a room): "match-guard on" once per process, when Recv first judged a datagram
// against the match table, and "match-guard nonmember_inputs=<total>" at most once a second, when the total rose (the
// total also counts the illegal start controls and ready words Recv refused, Task 7b; no line tells them apart). The
// match-end lines (Task 8b; in a room, whatever the state): the first resend of an id, state 2 left after a resend (not
// proof of an ack), the give-up. The counts in them are the sends that were due, not proof that any went out; `to=`
// is logged for an id's first resend only.
// The meter at a match-id change (review F2, ruling P5-12): the old match's unfinished second is DROPPED with no line;
// the step hook's pending ticks/stalls (by class too) and the takes' count (the old match's) are discarded; the carrier
// snapshot and the meter's window restart at the change frame, whose `frames` / `late` count in the new match's first
// second. So the first line after a change covers the new match only. A room exit likewise drops the unfinished second.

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

// The game's recvfrom thunk and its datagram handler, by their public names, so a hook on either still runs (none is
// hooked today). Called by MwTake as the game's own receive loop calls them (sub_82449EA8, generated/default/
// dead_or_alive_4_recomp.12.cpp:4216-4275).
REX_EXTERN(sub_829635B8);
REX_EXTERN(sub_8242BD10);

extern "C" {
// The scheduler that runs the slots, the match step among them; one caller (dead_or_alive_4_recomp.17.cpp:71829).
REX_EXTERN(__imp__sub_824F31E8);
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

// Written by OnFrameTop every frame, read by both hooks.
std::atomic<bool> g_in_room{false};
// Written by the step hook (any guest thread); OnFrameTop folds them into its second.
std::atomic<uint32_t> g_ticks{0};
std::atomic<uint32_t> g_stalls{0};
std::atomic<uint32_t> g_step_ticks[3] = {};   // Task 8a: the step hook's ticks and stalls by StepClass (0..2)
std::atomic<uint32_t> g_step_stalls[3] = {};
// Task 8a: datagrams the takes dispatched. Written by the scheduler hook; OnFrameTop folds it as the ones above.
std::atomic<uint32_t> g_taken{0};
std::mutex g_latch_mu;  // guards g_latch only
mt::ScopeLatch g_latch;

// Task 8a. This frame's scope and cap, stored by OnFrameTop for the scheduler hook (out of a room: in_scope false).
std::atomic<bool> g_in_scope{false};
std::atomic<int> g_cap_ms{0};
// The class of THIS pass, stored by the scheduler hook before every call of the original in a room, read by the step
// hook. Several steps in one pass use the same class (accepted: one step per pass in matches).
std::atomic<mt::StepClass> g_step_class{mt::StepClass::kNone};

// The step hook's pending counts and the take's, dropped (a room exit, a match-id change).
void MwDropStepCounts() {
  g_ticks.store(0, std::memory_order_relaxed);
  g_stalls.store(0, std::memory_order_relaxed);
  for (std::atomic<uint32_t>& t : g_step_ticks) t.store(0, std::memory_order_relaxed);
  for (std::atomic<uint32_t>& s : g_step_stalls) s.store(0, std::memory_order_relaxed);
  g_taken.store(0, std::memory_order_relaxed);
}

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
  mt::EndResend end_resend;         // Task 8b
  mt::MatchIdWatch end_line_watch;  // Task 8b: the id of the last resend (the line, once per id)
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
void MwStore32(uint8_t* base, uint32_t address, uint32_t value) {
  rex::memory::store_and_swap<uint32_t>(base + address, value);
}

// The local id, ruling MW-21: as the game's getter sub_8244B318 reads it (rpo_match.h LocalIdAt); 0 = none.
uint64_t MwLocalId(const uint8_t* base) {
  const std::optional<uint32_t> at = mt::LocalIdAt(MwLoad32(base, mt::kLocalIdPointer));
  return at ? MwLoad64(base, *at) : 0;
}

void MwLog(const std::string& text) { REXLOG_INFO("[doa4][RPO] {}", text); }

int MwCvar(const char* name) { return int(rex::cvar::Query<int32_t>(name)); }

// Task 8a. The game's receive loop (sub_82449EA8, dead_or_alive_4_recomp.12.cpp:4162-4275) over the inputs of
// `match_id` only: at most kTakeMax datagrams, each received by the game's recvfrom thunk into a stack frame laid out as
// the game's own (1376 bytes: +84 fromlen, +96 from, +112 the buffer) and handed to the game's datagram handler. Skipped
// when the socket object or its socket is absent, as the game does (:4208-4215). Returns the number dispatched. ctx and
// the host's float control are as on entry when it returns.
// What it does not copy: the loop's start (sub_82445300 and the four indirect calls: no input needs them) and the error
// path: a negative length ends the take at once, with no WSAGetLastError (sub_829635F8), because the game's path
// dispatches a stale buffer when the error is 0 or less (:4236-4258). A zero length ends it too (TakeInputs' comment).
int MwTake(PPCContext& ctx, uint8_t* base, uint64_t match_id) {
  const uint32_t object = MwLoad32(base, mt::kLocalIdPointer);
  if (object == 0) return 0;
  const uint32_t socket = MwLoad32(base, object);
  if (socket == 0xFFFFFFFFu) return 0;
  struct Restore {  // before the caller calls the scheduler: fibers switch inside it and share ctx
    PPCContext& ctx;
    PPCContext saved;
    uint32_t host;
    ~Restore() {
      ctx = saved;
      ctx.fpscr.setcsr(host);
    }
  } restore{ctx, ctx, ctx.fpscr.getcsr()};
  const uint32_t sp = ctx.r1.u32 - 1376;
  MwStore32(base, sp, ctx.r1.u32);  // the back chain
  ctx.r1.u64 = sp;
  const live::InputsOnly only(match_id);
  return mt::TakeInputs(
      mt::kTakeMax,
      [&ctx, base, sp, socket] {
        MwStore32(base, sp + 84, 16);
        ctx.r3.u64 = socket;
        ctx.r4.u64 = sp + 112;
        ctx.r5.u64 = 1210;
        ctx.r6.u64 = 0;
        ctx.r7.u64 = sp + 96;
        ctx.r8.u64 = sp + 84;
        sub_829635B8(ctx, base);
        return int(ctx.r3.s32);
      },
      [&ctx, base, sp](int n) {
        ctx.r3.u64 = sp + 112;
        ctx.r4.u64 = sp + 96;
        ctx.r5.u64 = uint32_t(n);
        sub_8242BD10(ctx, base);
      });
}
}  // namespace

// The scheduler (Task 8a): the pass's class, and the take, just before the slots run.
REX_HOOK_RAW(sub_824F31E8) {
  if (!g_in_room.load(std::memory_order_relaxed)) {
    __imp__sub_824F31E8(ctx, base);
    return;
  }
  mt::StepClass cls = mt::StepClass::kNone;
  // nullptr only if the carrier stopped since OnFrameTop: class kNone, no take
  if (doa4::rpo::Carrier* const carrier = live::MatchCarrier()) {
    const mt::NetmatchView v = mt::ReadNetmatch(base + kMwNetmatch);
    cls = mt::ClassifyStep(v, MwLocalId(base), true, [carrier, &v](uint64_t sender, uint32_t frame) {
      return carrier->InputArrived(v.match_id, sender, frame);
    });
    if (mt::ShouldTake(cls, v, g_in_scope.load(std::memory_order_relaxed), g_cap_ms.load(std::memory_order_relaxed))) {
      g_taken.fetch_add(uint32_t(MwTake(ctx, base, v.match_id)), std::memory_order_relaxed);
    }
  }
  g_step_class.store(cls, std::memory_order_relaxed);
  __imp__sub_824F31E8(ctx, base);
}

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
  const uint32_t delta = mt::StepTickDelta(id_before, id_after, tick_before, tick_after);
  g_ticks.fetch_add(delta, std::memory_order_relaxed);
  if (stall == 1) g_stalls.fetch_add(1, std::memory_order_relaxed);
  const mt::StepClass cls = g_step_class.load(std::memory_order_relaxed);
  if (cls != mt::StepClass::kNone) {  // kNone counts in neither array
    g_step_ticks[size_t(cls)].fetch_add(delta, std::memory_order_relaxed);
    if (stall == 1) g_step_stalls[size_t(cls)].fetch_add(1, std::memory_order_relaxed);
  }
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
    g_in_scope.store(false, std::memory_order_relaxed);
    MwDropStepCounts();
    f.have_last = false;
    f.window_started = false;
    f.second = MeterSecond{};
    f.state3_seen = false;
    f.fight_seen = false;
    f.end_resend.Reset();  // Task 8b
    live::ClearEnd();
    PublishBox(std::nullopt);  // match-box Task 1: no room, no box
    return;
  }
  Carrier* const carrier = live::MatchCarrier();  // nullptr only if the carrier stopped since InRoom: no wait then
  // (3) the view, the local id
  const int64_t now = MwNowUs();
  const NetmatchView v = ReadNetmatch(base + kMwNetmatch);
  const uint64_t local_id = MwLocalId(base);
  PublishBox(BoxMatchOf(v, local_id));  // match-box Task 1: none unless this copy fights this match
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
    MwDropStepCounts();
    f.second = MeterSecond{};
    f.state3_seen = false;
    f.fight_seen = false;
    f.snapshot = carrier ? carrier->counters() : CarrierCounters{};
    f.window.Start(now);
    f.window_started = true;
  }
  // (4b) Task 8b: a match end that waits for its end acks (rpo_match.h EndResend): the kept notice again. Every frame in
  // a room, whatever the scope and the wait's cvars (a select scene ends this way too); id 0 goes through it as well (the
  // game's end zeroes the state and the id together: the frame that gives kLeft), and only then is the notice forgotten.
  switch (f.end_resend.OnFrame(v.state, v.match_id)) {
    case EndResend::Act::kSend: {
      const int to = live::ResendEnd(v.match_id);
      if (f.end_line_watch.Changed(v.match_id)) MwLog(EndResendLine(to, v.match_id));
      break;
    }
    case EndResend::Act::kLeft:
      MwLog(EndLeftLine(f.end_resend.sent()));
      break;
    case EndResend::Act::kGaveUp:
      MwLog(EndGaveUpLine());
      break;
    case EndResend::Act::kNone:
      break;
  }
  if (v.match_id == 0) live::ClearEnd();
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
  // for this pass's scheduler hook (Task 8a)
  g_in_scope.store(in_scope, std::memory_order_relaxed);
  g_cap_ms.store(cap_ms, std::memory_order_relaxed);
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
  // read runs later in the same main-loop pass, and the match step runs before that read: hence the take in the
  // scheduler hook), so others_ready re-runs ReadWaitInputs on the view read above; only the carrier's table moves.
  // run_wait runs only when ShouldWait(w), which needs online_room, so carrier is non-null.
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
  f.second.taken += g_taken.exchange(0, std::memory_order_relaxed);
  for (size_t i = 0; i < 3; ++i) {
    f.second.t[i] += g_step_ticks[i].exchange(0, std::memory_order_relaxed);
    f.second.s[i] += g_step_stalls[i].exchange(0, std::memory_order_relaxed);
  }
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
