// Host test of src/rollback/rb_rewind.cpp, the rollback exe's rung 2 rewind, pure part (plan T18, Amendment G4: G4-R3,
// G4-R6, G4-R11; G4-F B1, B2, B6, M1, M8; ledger R404, R405): RewindForLoad on a 20-frame fake replay and its
// composition with a model of np's next frame step, the re-run pad switch's parse and its apply, the re-run hold
// (RerunHold: ledger R429 (b1), (b2), R430 (2), T19 Step 6a), the clock registry's
// snapshot / check / restore (whole struct, kinds, the refusals, all-or-nothing, keyed by pointer and thread id, under
// threads), the snapshot structs, and the SDK's LockstepSetAllowed (rex/audio/audio_lockstep_rules.h). Run by
// run_rb_rewind_test.bat; the last line is "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures".
#include "../../src/rollback/rb_rewind.h"

#include <rex/netplay/audio_lockstep_rules.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

using namespace doa4::rb::rewind;
using doa4::np::FrameInput;
using doa4::np::ThreadClock;

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const std::string& what) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::printf("FAIL %s\n", what.c_str());
    std::fflush(stdout);
  }
}

// The face-button bits, from np_core.h:44-48 (kA = 0x1000, kB = 0x2000, kX = 0x4000, kY = 0x8000, kStart = 0x0010).
constexpr uint16_t kA = 0x1000, kB = 0x2000, kX = 0x4000, kY = 0x8000, kStart = 0x0010;

// ---- the rewind ---------------------------------------------------------------------------------------------------

// 20 pairwise-distinct frames (G4-F M8): every frame differs from every other in connected, pad[0] and pad[3].
std::vector<FrameInput> Frames20() {
  std::vector<FrameInput> v(20);
  for (int i = 0; i < 20; ++i) {
    v[i].connected = uint8_t(1 + (i % 15));
    v[i].pad[0].buttons = uint16_t(0x0100 + i);
    v[i].pad[1].lx = int16_t(-100 - i);
    v[i].pad[3].ry = int16_t(300 + 7 * i);
  }
  return v;
}

// A model of np's next frame step in a replay, written from np_session.cpp (a665865):
//   :1670  const uint32_t f = s.frame++;
//   :1687  HashRows(s, base, f);
//   :1688  WriteRows(s, f);            (the rows of f: the state entering frame f)
//   :1708  s.staged = s.replay.frames[f];
//   :1927  uint32_t CurrentFrame() { return S().frame ? S().frame - 1 : 0; }
struct NpModel {
  const std::vector<FrameInput>* frames;
  uint32_t frame = 0;  // State::frame: frames begun so far
  FrameInput staged;
  std::vector<uint32_t> rows;
  uint32_t Step() {
    const uint32_t f = frame++;
    rows.push_back(f);
    staged = (*frames)[f];
    return f;
  }
  uint32_t CurrentFrame() const { return frame ? frame - 1 : 0; }
};

void TestRewind() {
  const std::vector<FrameInput> frames = Frames20();
  bool distinct = true;
  for (size_t i = 0; i < frames.size(); ++i)
    for (size_t k = i + 1; k < frames.size(); ++k)
      if (frames[i] == frames[k]) distinct = false;
  Check(frames.size() == 20 && distinct, "fixture: 20 pairwise-distinct frames");

  // F = 5 at the cut of F + 8 = 13: np has begun 14 frames and staged frames[13].
  {
    uint32_t frame = 14;
    FrameInput staged = frames[13];
    const RewindResult r = RewindForLoad(5, frames, &frame, &staged);
    Check(r.status == RewindStatus::kOk, "rewind F=5: ok");
    Check(r.det_frame == 5, "rewind F=5: det frame 5 (NOT 6)");
    Check(frame == 6, "rewind F=5: np frame 6 = F + 1 (NOT 5)");
    Check(staged == frames[5], "rewind F=5: staged = frames[5] (NOT frames[13])");
  }
  // F = 19: the last frame of the recording.
  {
    uint32_t frame = 28;
    FrameInput staged = frames[0];
    const RewindResult r = RewindForLoad(19, frames, &frame, &staged);
    Check(r.status == RewindStatus::kOk && r.det_frame == 19, "rewind F=19: ok, det frame 19");
    Check(frame == 20 && staged == frames[19], "rewind F=19: np frame 20, staged = frames[19]");
  }
  // F = 20 and F = 0xFFFFFFFF: no such frame; nothing written.
  for (uint32_t F : {20u, 0xFFFFFFFFu}) {
    uint32_t frame = 14;
    FrameInput staged = frames[13];
    const RewindResult r = RewindForLoad(F, frames, &frame, &staged);
    Check(r.status == RewindStatus::kNoFrame, "rewind F=" + std::to_string(F) + ": kNoFrame");
    Check(frame == 14 && staged == frames[13], "rewind F=" + std::to_string(F) + ": nothing written");
  }
  // Composition (G4-F M8): run the model to the cut of F + 8 (frames 0..13 begun), rewind F = 5, step once.
  {
    NpModel m{&frames};
    for (int i = 0; i <= 13; ++i) m.Step();
    Check(m.frame == 14 && m.CurrentFrame() == 13 && m.staged == frames[13], "model: at the cut of 13");
    const RewindResult r = RewindForLoad(5, frames, &m.frame, &m.staged);
    Check(r.status == RewindStatus::kOk, "composition: rewind ok");
    Check(m.CurrentFrame() == 5, "composition: CurrentFrame() == 5 after the rewind");
    Check(m.staged == frames[5], "composition: staged = frames[5], the frame the original runs next");
    const uint32_t f = m.Step();
    Check(f == 6, "composition: the next step is frame 6");
    Check(m.rows.size() == 15 && m.rows.back() == 6, "composition: its rows are numbered 6");
    Check(m.staged == frames[6], "composition: staged = frames[6]");
    Check(m.CurrentFrame() == 6, "composition: CurrentFrame() == 6");
  }
}

// ---- the re-run pad -----------------------------------------------------------------------------------------------

void ExpectRefused(const char* text, const char* why) {
  const PadParse p = ParsePadSwitch(text);
  Check(!p.ok && p.why == why, std::string("pad parse '") + text + "': refused '" + why + "' (got ok=" +
                                   std::to_string(p.ok) + " why='" + p.why + "')");
}

void ExpectAccepted(const char* text, PadSwitch want) {
  const PadParse p = ParsePadSwitch(text);
  Check(p.ok && p.pad == want && p.why.empty(), std::string("pad parse '") + text + "': accepted {" +
                                                    std::to_string(want.j) + ", " + std::to_string(want.user) + ", " +
                                                    std::to_string(want.mask) + "}");
}

void TestPadParse() {
  ExpectRefused("0:0:4096", "j out of range");
  ExpectRefused("8:0:4096", "j out of range");
  ExpectRefused("4294967297:0:4096", "j out of range");  // 2^32 + 1: a uint32 wrap would read j = 1
  ExpectRefused("4:4:4096", "user out of range");
  ExpectRefused("4:4294967298:4096", "user out of range");  // 2^32 + 2: a wrap would read user 2
  ExpectRefused("4:0:0x3000", "mask not one face button");   // kA | kB
  ExpectRefused("4:0:16", "mask not one face button");       // kStart
  ExpectRefused("4:0:0", "mask not one face button");
  ExpectRefused("4:0:0x11000", "mask not one face button");  // a uint16 truncation would read kA
  ExpectRefused("4:0:69632", "mask not one face button");    // 0x11000 in decimal
  ExpectRefused("4:0", "malformed");
  ExpectRefused("x:0:16", "malformed");
  ExpectRefused("", "malformed");
  ExpectRefused("4:2:0x", "malformed");
  ExpectRefused("4:2:4096:1", "malformed");
  ExpectRefused("-1:0:4096", "malformed");
  ExpectRefused(" 4:2:4096", "malformed");
  ExpectRefused("4::4096", "malformed");
  ExpectRefused("4:2:0x10g0", "malformed");
  ExpectAccepted("4:2:0x1000", {4, 2, kA});
  ExpectAccepted("4:2:4096", {4, 2, kA});
  ExpectAccepted("1:0:0x2000", {1, 0, kB});
  ExpectAccepted("7:1:16384", {7, 1, kX});
  ExpectAccepted("4:3:0x8000", {4, 3, kY});
}

FrameInput PadFixture(uint16_t user2_buttons) {
  FrameInput in;
  in.connected = 0x0F;
  for (int u = 0; u < 4; ++u) {
    in.pad[u].buttons = uint16_t(0x0005 + 0x0100 * u);
    in.pad[u].lt = uint8_t(10 + u);
    in.pad[u].rt = uint8_t(20 + u);
    in.pad[u].lx = int16_t(-1000 - u);
    in.pad[u].ly = int16_t(1000 + u);
    in.pad[u].rx = int16_t(-2000 - u);
    in.pad[u].ry = int16_t(2000 + u);
  }
  in.pad[2].buttons = user2_buttons;
  return in;
}

void TestPadApply() {
  const PadSwitch sw{4, 2, kA};
  // Not armed (the first pass): never applies.
  {
    RerunPad pad;
    for (uint32_t f = 100; f <= 108; ++f) {
      FrameInput in = PadFixture(0x0205);
      uint16_t o = 0, n = 0;
      const bool applied = pad.Apply(f, &in, &o, &n);
      Check(!applied && in == PadFixture(0x0205), "pad not armed: frame " + std::to_string(f) + " not applied");
    }
  }
  // Armed F = 100, j = 4, user 2: frame 104 only, pad[2].buttons only.
  {
    RerunPad pad;
    pad.Arm(100, sw);
    Check(pad.Armed(), "pad armed after Arm");
    for (uint32_t f = 99; f <= 108; ++f) {
      FrameInput in = PadFixture(0x0205);
      uint16_t o = 0, n = 0;
      uint32_t user = 9;
      const bool applied = pad.Apply(f, &in, &o, &n, &user);
      if (f == 104) {
        FrameInput want = PadFixture(0x0205);
        want.pad[2].buttons = 0x1205;
        Check(applied, "pad armed: applied at 104");
        Check(in == want, "pad armed: at 104 only pad[2].buttons changed (pad[0] and every other byte unchanged)");
        Check(in.pad[2].buttons == 0x1205, "pad armed: pad[2].buttons 0205 -> 1205");
        Check(o == 0x0205 && n == 0x1205 && user == 2, "pad armed: old 0205, new 1205, user 2 reported");
      } else {
        Check(!applied && in == PadFixture(0x0205), "pad armed: frame " + std::to_string(f) + " not applied");
      }
      if (f == 107) Check(pad.Armed(), "pad still armed after frame 107");
    }
    Check(!pad.Armed(), "pad disarmed after frame 108");
    FrameInput in = PadFixture(0x0205);
    uint16_t o = 0, n = 0;
    Check(!pad.Apply(104, &in, &o, &n) && in == PadFixture(0x0205), "pad after 108: frame 104 again not applied");
  }
  // XOR, not OR: a pressed kA is released.
  {
    RerunPad pad;
    pad.Arm(100, sw);
    FrameInput in = PadFixture(0x1205);
    uint16_t o = 0, n = 0;
    Check(pad.Apply(104, &in, &o, &n) && in.pad[2].buttons == 0x0205 && o == 0x1205 && n == 0x0205,
          "pad armed: a pressed kA is released (xor, NOT or)");
  }
  // Disarm before 104: not applied.
  {
    RerunPad pad;
    pad.Arm(100, sw);
    FrameInput in = PadFixture(0x0205);
    uint16_t o = 0, n = 0;
    pad.Apply(101, &in, &o, &n);
    pad.Disarm();
    Check(!pad.Armed(), "pad Disarm: not armed");
    Check(!pad.Apply(104, &in, &o, &n) && in == PadFixture(0x0205), "pad Disarm before 104: not applied");
  }
  Check(&ThePad() == &ThePad(), "ThePad() is one object");
}

// ---- the re-run hold (ledger R429 (b1), (b2); R430 (2); T19 Step 6a) ------------------------------------------------

std::string StepText(HoldStep s) {
  return std::string("{hold=") + (s.hold ? "1" : "0") + " finished=" + (s.finished ? "1" : "0") + "}";
}
std::string CountsText(const HoldCounts& c) {
  return "{b=" + std::to_string(c.boundaries) + " cri=" + std::to_string(c.cri) + " audio=" + std::to_string(c.audio) +
         " limiter=" + std::to_string(c.limiter) + "}";
}
void ExpectStep(RerunHold& h, uint32_t frame, HoldStep want, const std::string& what) {
  const HoldStep got = h.Boundary(frame);
  Check(got == want, what + ": Boundary(" + std::to_string(frame) + ") = " + StepText(got) + ", want " + StepText(want));
}
void ExpectCounts(const HoldCounts& got, const HoldCounts& want, const std::string& what) {
  Check(got == want, what + ": counts " + CountsText(got) + ", want " + CountsText(want));
}

void TestHold() {
  constexpr uint32_t F = 100;
  const HoldStep kPass{false, false}, kHold{true, false}, kLast{true, true}, kLeft{false, true};
  // Never armed (the first pass): no frame holds, F + 1 .. F + 8 included; notes count nothing.
  {
    RerunHold h;
    Check(!h.Armed(), "hold: not armed at start");
    for (uint32_t f = 0; f <= F + 12; ++f) ExpectStep(h, f, kPass, "hold never armed");
    h.NoteCri();
    h.NoteAudio();
    h.NoteLimiter();
    ExpectCounts(h.Finish(), HoldCounts{}, "hold never armed: notes and boundaries counted nothing");
  }
  // Edge pair at F: frame F passes (not counted, stays armed), F + 1 holds; F - 1 and 0 pass too.
  {
    RerunHold h;
    h.Arm(F);
    Check(h.Armed(), "hold: armed after Arm");
    ExpectStep(h, 0, kPass, "hold armed, frame 0");
    ExpectStep(h, F - 1, kPass, "hold armed, frame F-1");
    ExpectStep(h, F, kPass, "hold armed, frame F");
    Check(h.Armed(), "hold: still armed after Boundary(F)");
    ExpectStep(h, F + 1, kHold, "hold armed, frame F+1");
    ExpectCounts(h.Finish(), HoldCounts{1, 0, 0, 0}, "hold F, F+1: only F+1 counted");
  }
  // The window: F + 1 .. F + 7 hold, F + 8 holds and is finished; still armed after it (Finish disarms); F + 8's
  // notes are counted; F + 9 after Finish passes.
  {
    RerunHold h;
    h.Arm(F);
    for (uint32_t f = F + 1; f <= F + 7; ++f) {
      ExpectStep(h, f, kHold, "hold window");
      h.NoteCri();
      h.NoteAudio();
    }
    ExpectStep(h, F + 8, kLast, "hold window end");
    Check(h.Armed(), "hold: still armed after Boundary(F+8)");
    h.NoteCri();
    h.NoteAudio();
    h.NoteLimiter();
    h.NoteLimiter();
    h.NoteLimiter();
    ExpectCounts(h.Finish(), HoldCounts{8, 8, 8, 3}, "hold eight boundaries, one cri and one audio each, 3 limiter");
    Check(!h.Armed(), "hold: not armed after Finish");
    ExpectStep(h, F + 9, kPass, "hold after Finish, F+9");
    // A second pass over the window after Finish holds nothing.
    for (uint32_t f = F + 1; f <= F + 8; ++f) ExpectStep(h, f, kPass, "hold second pass after Finish");
    ExpectCounts(h.Finish(), HoldCounts{8, 8, 8, 3}, "hold second pass: counts unchanged");
  }
  // A jump out of the window: F + 1 .. F + 3 hold, F + 10 is {false, true}; Finish reads 3 boundaries.
  {
    RerunHold h;
    h.Arm(F);
    ExpectStep(h, F + 1, kHold, "hold jump");
    ExpectStep(h, F + 2, kHold, "hold jump");
    ExpectStep(h, F + 3, kHold, "hold jump");
    ExpectStep(h, F + 10, kLeft, "hold jump to F+10");
    Check(h.Armed(), "hold: still armed after the jump's Boundary");
    ExpectCounts(h.Finish(), HoldCounts{3, 0, 0, 0}, "hold jump: 3 boundaries");
  }
  // F + 9 while armed (no F + 8 seen): left the window.
  {
    RerunHold h;
    h.Arm(F);
    ExpectStep(h, F + 9, kLeft, "hold armed, frame F+9");
    ExpectCounts(h.Finish(), HoldCounts{}, "hold F+9 only: nothing counted");
  }
  // Arm zeroes the counts of a previous hold (ended by Disarm, which keeps them); notes after Disarm count nothing.
  {
    RerunHold h;
    h.Arm(F);
    ExpectStep(h, F + 1, kHold, "hold before re-arm");
    h.NoteCri();
    h.NoteAudio();
    h.NoteLimiter();
    h.Disarm();
    Check(!h.Armed(), "hold: not armed after Disarm");
    ExpectStep(h, F + 2, kPass, "hold after Disarm");
    h.NoteCri();
    h.NoteAudio();
    h.NoteLimiter();
    h.Arm(200);
    ExpectCounts(h.Finish(), HoldCounts{}, "hold re-armed: counts zeroed by Arm");
  }
  {
    RerunHold h;
    h.Arm(F);
    ExpectStep(h, F + 1, kHold, "hold disarm notes");
    h.NoteCri();
    h.Disarm();
    h.NoteCri();
    h.NoteAudio();
    h.NoteLimiter();
    ExpectCounts(h.Finish(), HoldCounts{1, 1, 0, 0}, "hold: notes after Disarm counted nothing");
  }
  // The largest F (kMaxF = 0xFFFFFFF7 in rb_rung2.h): F + 8 = 0xFFFFFFFF does not wrap.
  {
    RerunHold h;
    h.Arm(0xFFFFFFF7u);
    ExpectStep(h, 0, kPass, "hold F=max, frame 0");
    ExpectStep(h, 0xFFFFFFF8u, kHold, "hold F=max, F+1");
    ExpectStep(h, 0xFFFFFFFFu, kLast, "hold F=max, F+8");
  }
  // Variable-depth Arm(F, until_frame): depth 1 (holds 101 with finished=true), depth 3 (holds 101, 102, finishes at
  // 103), depth 0 (until <= F disarms / holds nothing), and monotonic re-arm while already armed.
  {
    RerunHold h;
    h.Arm(100, 101);
    Check(h.Armed() && h.Until() == 101, "hold var depth 1: armed until 101");
    ExpectStep(h, 100, kPass, "hold var depth 1: F passes");
    ExpectStep(h, 101, kLast, "hold var depth 1: F+1 holds and finishes");
    ExpectCounts(h.Finish(), HoldCounts{1, 0, 0, 0}, "hold var depth 1: 1 boundary");
  }
  {
    RerunHold h;
    h.Arm(100, 103);
    Check(h.Armed() && h.Until() == 103, "hold var depth 3: armed until 103");
    ExpectStep(h, 101, kHold, "hold var depth 3: 101");
    ExpectStep(h, 102, kHold, "hold var depth 3: 102");
    ExpectStep(h, 103, kLast, "hold var depth 3: 103 finishes");
    ExpectStep(h, 104, kLeft, "hold var depth 3: 104 left");
    ExpectCounts(h.Finish(), HoldCounts{3, 0, 0, 0}, "hold var depth 3: 3 boundaries");
  }
  {
    RerunHold h;
    h.Arm(100, 100);
    Check(!h.Armed(), "hold var depth 0: disarmed immediately");
    ExpectStep(h, 101, kPass, "hold var depth 0: 101 passes");
    h.Arm(100, 99);
    Check(!h.Armed(), "hold var negative depth: disarmed immediately");
  }
  {
    // Consecutive rollback before prior hold finished: re-arming with lower or higher until preserves monotonic max.
    RerunHold h;
    h.Arm(100, 106);
    ExpectStep(h, 101, kHold, "hold re-arm monotonic: 101");
    h.Arm(102, 104);  // still armed with until=106 -> keeps until=106, updates f_=102
    Check(h.Armed() && h.Until() == 106, "hold re-arm monotonic: keeps max(106, 104) == 106");
    ExpectStep(h, 104, kHold, "hold re-arm monotonic: 104 still holds");
    ExpectStep(h, 105, kHold, "hold re-arm monotonic: 105 still holds");
    ExpectStep(h, 106, kLast, "hold re-arm monotonic: 106 finishes");
    h.Finish();
    h.Arm(100, 104);
    h.Arm(102, 107);  // higher until -> extends to 107
    Check(h.Armed() && h.Until() == 107, "hold re-arm monotonic: extends to max(104, 107) == 107");
    ExpectStep(h, 107, kLast, "hold re-arm monotonic: 107 finishes");
    h.Finish();
  }
  Check(&TheHold() == &TheHold(), "TheHold() is one object");
}

// ---- the clocks ---------------------------------------------------------------------------------------------------

constexpr uint32_t kF = 50;

ThreadClock ClockAt(uint32_t frame, uint32_t salt) {
  ThreadClock c;
  c.frame = frame;
  c.tb_reads = 3 + salt + frame;
  c.tick_reads = 5 + salt + frame;
  c.ft_reads = 7 + salt + frame;
  c.last_tb = 100000 + salt + frame;
  c.last_ft = 200000 + salt + frame;
  c.last_tick = 300000 + salt + frame;
  return c;
}

void CheckClockEq(const ThreadClock& got, const ThreadClock& want, const std::string& what) {
  Check(got.frame == want.frame, what + ": frame");
  Check(got.tb_reads == want.tb_reads, what + ": tb_reads");
  Check(got.tick_reads == want.tick_reads, what + ": tick_reads");
  Check(got.ft_reads == want.ft_reads, what + ": ft_reads");
  Check(got.last_tb == want.last_tb, what + ": last_tb");
  Check(got.last_ft == want.last_ft, what + ": last_ft");
  Check(got.last_tick == want.last_tick, what + ": last_tick");
}

bool ClockSame(const ThreadClock& a, const ThreadClock& b) {
  return a.frame == b.frame && a.tb_reads == b.tb_reads && a.tick_reads == b.tick_reads && a.ft_reads == b.ft_reads &&
         a.last_tb == b.last_tb && a.last_ft == b.last_ft && a.last_tick == b.last_tick;
}

void TestClocks() {
  Check(std::string(ClockStatusName(ClockStatus::kOk)) == "ok" &&
            std::string(ClockStatusName(ClockStatus::kUnparkedClock)) == "unparked clock" &&
            std::string(ClockStatusName(ClockStatus::kClockAfterSnapshot)) == "clock after snapshot" &&
            std::string(ClockStatusName(ClockStatus::kClockGone)) == "clock gone",
        "ClockStatusName: the four names");
  // B2: kinds 1 and 2 restored whole; kind 3 counted, not restored.
  {
    ClockRegistry reg;
    ThreadClock c1 = ClockAt(kF, 1), c2 = ClockAt(kF, 2), c3 = ClockAt(kF, 3);
    const ThreadClock s1 = c1, s2 = c2;
    Check(c1.frame == kF && c1.tb_reads > 0 && c1.tick_reads && c1.ft_reads && c1.last_tb && c1.last_ft &&
              c1.last_tick && c2.tb_reads > 0,
          "fixture: snapshot clocks at frame F with every field non-zero");
    reg.Register(&c1, 11, 1, "main");
    reg.Register(&c2, 22, 2, "loader");
    reg.Register(&c3, 33, 3, "d3d_kick");
    reg.Register(&c1, 11, 1, "main");  // a second registration of one key keeps one row
    Check(reg.Size() == 3, "registry: three rows (a repeated key is one row)");
    const ClockSnapshot snap = reg.Snapshot();
    Check(snap.result.status == ClockStatus::kOk, "snapshot: ok");
    Check(snap.n == 3 && snap.k1 == 1 && snap.k2 == 1 && snap.k3 == 1, "snapshot: n=3 k1=1 k2=1 k3=1");
    Check(snap.copied.size() == 2, "snapshot: two copied rows (kind 3 not copied)");
    c1 = ClockAt(kF + 8, 91);
    c2 = ClockAt(kF + 8, 92);
    c3 = ClockAt(kF + 8, 93);
    const ThreadClock adv3 = c3;
    Check(!ClockSame(c1, s1) && c1.frame == kF + 8 && c1.last_tick != s1.last_tick && c1.last_tb != s1.last_tb &&
              c1.tb_reads != s1.tb_reads && c1.tick_reads != s1.tick_reads && c1.ft_reads != s1.ft_reads &&
              c1.last_ft != s1.last_ft,
          "fixture: all seven fields advanced to F+8 values");
    const ClockResult chk = reg.Check(snap);
    Check(chk.status == ClockStatus::kOk, "check: ok");
    Check(ClockSame(c1, ClockAt(kF + 8, 91)), "check writes nothing");
    const ClockResult r = reg.Restore(snap);
    Check(r.status == ClockStatus::kOk, "restore: ok");
    CheckClockEq(c1, s1, "restore kind 1");
    CheckClockEq(c2, s2, "restore kind 2");
    Check(ClockSame(c3, adv3), "restore: kind 3 not restored (stays at F+8)");
  }
  // Kind 0 refused at the snapshot, naming the id and kind name; Restore of it refuses and writes nothing.
  {
    ClockRegistry reg;
    ThreadClock c1 = ClockAt(kF, 1), c0 = ClockAt(kF, 4);
    reg.Register(&c1, 11, 1, "main");
    reg.Register(&c0, 44, 0, "other");
    const ClockSnapshot snap = reg.Snapshot();
    Check(snap.result.status == ClockStatus::kUnparkedClock && snap.result.thread_id == 44 &&
              snap.result.kind == 0 && snap.result.kind_name == "other",
          "snapshot: kind 0 refused kUnparkedClock naming id 44 and 'other'");
    c1 = ClockAt(kF + 8, 91);
    const ClockResult r = reg.Restore(snap);
    Check(r.status == ClockStatus::kUnparkedClock && ClockSame(c1, ClockAt(kF + 8, 91)),
          "restore of a refused snapshot: refused, nothing written");
  }
  // A clock registered after the snapshot: Check and Restore refuse kClockAfterSnapshot, nothing written.
  {
    ClockRegistry reg;
    ThreadClock c1 = ClockAt(kF, 1), c4 = ClockAt(kF, 5);
    reg.Register(&c1, 11, 1, "main");
    const ClockSnapshot snap = reg.Snapshot();
    reg.Register(&c4, 55, 1, "pool");
    c1 = ClockAt(kF + 8, 91);
    const ClockResult chk = reg.Check(snap);
    Check(chk.status == ClockStatus::kClockAfterSnapshot && chk.thread_id == 55,
          "check: a clock registered after the snapshot refused kClockAfterSnapshot naming id 55");
    const ClockResult r = reg.Restore(snap);
    Check(r.status == ClockStatus::kClockAfterSnapshot && r.thread_id == 55, "restore: kClockAfterSnapshot id 55");
    Check(ClockSame(c1, ClockAt(kF + 8, 91)), "restore after-snapshot refusal: nothing written");
  }
  // Two copied clocks, the second unregistered: kClockGone, the FIRST unchanged (all-or-nothing).
  {
    ClockRegistry reg;
    ThreadClock c1 = ClockAt(kF, 1), c2 = ClockAt(kF, 2);
    reg.Register(&c1, 11, 1, "main");
    reg.Register(&c2, 22, 2, "loader");
    const ClockSnapshot snap = reg.Snapshot();
    c1 = ClockAt(kF + 8, 91);
    c2 = ClockAt(kF + 8, 92);
    reg.Unregister(&c2, 22);
    reg.Unregister(&c2, 999);  // an unknown key: no change
    Check(reg.Size() == 1, "registry: one row left");
    const ClockResult chk = reg.Check(snap);
    Check(chk.status == ClockStatus::kClockGone && chk.thread_id == 22, "check: kClockGone naming id 22");
    const ClockResult r = reg.Restore(snap);
    Check(r.status == ClockStatus::kClockGone && r.thread_id == 22, "restore: kClockGone id 22");
    Check(ClockSame(c1, ClockAt(kF + 8, 91)), "restore kClockGone: the first clock unchanged (all-or-nothing)");
    // T18 fix 1 (ledger R414 C-4): the clock-gone refusal names the kind as registered (the snapshot's copy keeps it)
    Check(chk.kind_name == "loader" && chk.kind == 2, "check: kClockGone names kind loader (2): " + chk.kind_name);
    Check(r.kind_name == "loader", "restore: kClockGone names kind loader: " + r.kind_name);
  }
  // m7: the same pointer re-registered under a new thread id after the snapshot is a new registration.
  {
    ClockRegistry reg;
    ThreadClock c1 = ClockAt(kF, 1);
    reg.Register(&c1, 11, 1, "main");
    const ClockSnapshot snap = reg.Snapshot();
    reg.Unregister(&c1, 11);
    reg.Register(&c1, 99, 1, "pool");
    c1 = ClockAt(kF + 8, 91);
    const ClockResult chk = reg.Check(snap);
    Check(chk.status == ClockStatus::kClockAfterSnapshot && chk.thread_id == 99,
          "check: same pointer, new thread id 99 after the snapshot: kClockAfterSnapshot");
    const ClockResult r = reg.Restore(snap);
    Check(r.status == ClockStatus::kClockAfterSnapshot && ClockSame(c1, ClockAt(kF + 8, 91)),
          "restore: same pointer, new id: refused, nothing written");
  }
  Check(&TheClocks() == &TheClocks(), "TheClocks() is one object");
}

// Eight threads register, read and unregister in a loop while the main thread snapshots and restores 1000 times.
// The threads' clocks are touched only through the registry (Snapshot reads them, Restore writes them, both under the
// registry's mutex), so the fixture itself has no data race.
void TestClocksThreaded() {
  ClockRegistry reg;
  ThreadClock main_clock = ClockAt(kF, 1);
  reg.Register(&main_clock, 1, 1, "main");
  constexpr int kThreads = 8;
  static ThreadClock clocks[kThreads];
  std::atomic<bool> stop{false};
  std::atomic<uint64_t> reads{0};
  std::atomic<int> started{0};
  std::vector<std::thread> threads;
  for (int t = 0; t < kThreads; ++t) {
    threads.emplace_back([&, t] {
      uint32_t id = 1000000u * uint32_t(t + 1);
      bool first = true;
      while (!stop.load(std::memory_order_relaxed)) {
        reg.Register(&clocks[t], ++id, uint8_t(1 + (t & 1)), (t & 1) ? "loader" : "pool");
        reads.fetch_add(reg.Size(), std::memory_order_relaxed);
        if (first) {
          started.fetch_add(1);
          first = false;
        }
        std::this_thread::yield();
        reg.Unregister(&clocks[t], id);
      }
    });
  }
  // The rounds start only once every thread is in its loop, so they overlap the threads' registrations.
  while (started.load() < kThreads) std::this_thread::yield();
  int bad_status = 0, bad_sum = 0, ok = 0, after = 0, gone = 0;
  uint32_t max_n = 0;
  for (int i = 0; i < 1000; ++i) {
    const ClockSnapshot snap = reg.Snapshot();
    if (snap.result.status != ClockStatus::kOk) ++bad_status;
    if (snap.n != snap.k1 + snap.k2 + snap.k3 || snap.n != snap.registered.size()) ++bad_sum;
    max_n = std::max(max_n, snap.n);
    std::this_thread::yield();
    const ClockResult r = reg.Restore(snap);
    if (r.status == ClockStatus::kOk) {
      ++ok;
    } else if (r.status == ClockStatus::kClockAfterSnapshot) {
      ++after;
    } else if (r.status == ClockStatus::kClockGone) {
      ++gone;
    } else {
      ++bad_status;
    }
  }
  stop.store(true);
  for (std::thread& th : threads) th.join();
  std::printf("threaded clocks: 1000 rounds: ok=%d after=%d gone=%d bad=%d max_n=%u reads=%llu\n", ok, after, gone,
              bad_status, max_n, static_cast<unsigned long long>(reads.load()));
  Check(bad_status == 0, "threaded: every snapshot ok and every restore ok / after / gone (no kUnparkedClock)");
  Check(bad_sum == 0, "threaded: n = k1 + k2 + k3 = rows registered in every snapshot");
  Check(ok + after + gone == 1000, "threaded: 1000 rounds counted");
  Check(max_n > 1 && after + gone > 0, "threaded: the threads' rows were seen and changed between a snapshot and its "
                                       "restore (the row is not vacuous)");
  Check(reg.Size() == 1 && ClockSame(main_clock, ClockAt(kF, 1)), "threaded: only the main row left, unchanged");
}

// ---- snapshot structs and LockstepSetAllowed ---------------------------------------------------------------------

void TestSnaps() {
  CountersSnap<19> a;
  for (size_t i = 0; i < 19; ++i) a.values[i] = uint32_t(i + 1);
  CountersSnap<19> b = a;
  Check(a == b && b.values[18] == 19, "CountersSnap: copy equal");
  b.values[18]++;
  Check(!(a == b), "CountersSnap: one value differs -> not equal");
  const UnitsSnap u{12345, true};
  UnitsSnap u2 = u;
  Check(u == u2 && u2.units == 12345 && u2.init, "UnitsSnap: copy equal");
  u2.init = false;
  Check(!(u == u2), "UnitsSnap: init differs -> not equal");
  const AudioSnap s{7, 7, 3};
  AudioSnap s2 = s;
  Check(s == s2 && s2.done == 7 && s2.budget == 7 && s2.lock_base == 3, "AudioSnap: copy equal");
  for (int field = 0; field < 3; ++field) {
    AudioSnap d = s;
    (field == 0 ? d.done : field == 1 ? d.budget : d.lock_base) += 1;
    Check(!(s == d), "AudioSnap: field " + std::to_string(field) + " differs -> not equal");
  }
}

void TestLockstepRule() {
  for (int lock = 0; lock < 2; ++lock) {
    for (int save = 0; save < 2; ++save) {
      for (int eq = 0; eq < 2; ++eq) {
        const uint64_t done = 700, budget = eq ? 700 : 701;
        const bool got = rex::audio::LockstepSetAllowed(lock != 0, save != 0, done, budget);
        const bool want = lock && save && eq;
        Check(got == want, "LockstepSetAllowed(lockstep=" + std::to_string(lock) + ", savestate=" +
                               std::to_string(save) + ", done==budget=" + std::to_string(eq) + ") == " +
                               std::to_string(want));
      }
    }
  }
  Check(!rex::audio::LockstepSetAllowed(true, true, 701, 700), "LockstepSetAllowed: done above budget refused");
}

}  // namespace

int main() {
  TestRewind();
  TestPadParse();
  TestPadApply();
  TestHold();
  TestClocks();
  TestClocksThreaded();
  TestSnaps();
  TestLockstepRule();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
