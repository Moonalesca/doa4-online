// Host test of src/rollback/rb_rung2.cpp, the rollback exe's rung 2 hook, pure part (plan T18, Amendment G4: G4-R3,
// G4-R5, G4-R7, G4-R8; G4-F M2, M4, M5, M6; ledger R404, R408; brief t18c-brief.md section 2): the switches' parse, the
// np-keyed schedule (snapshot, one-shot load, re-run, lost, refused, F or F+8 not seen), the refusals before a load in
// their order and at their edges, the kOk-to-restore sequence over recording fakes (order, refusal, control k, pad,
// each fatal step), the report's compare, the part classes and the hook's exact log lines. Run by run_rb_rung2_test.bat; the
// last line is "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures". Every check has a unique name.
#include "../../src/rollback/rb_rung2.h"

#include <cstdint>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

using namespace doa4::rb::rung2;
using doa4::rb::rewind::ParsePadSwitch;
using doa4::rb::rewind::PadSwitch;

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

// The face-button bit kA, from np_core.h:44 (kA = 0x1000).
constexpr uint16_t kA = 0x1000;

// ---- the switches -------------------------------------------------------------------------------------------------

bool Refuses(const char* at, const char* control, const char* pad, const std::string& why) {
  const Rung2Config c = ParseRung2(at, control, pad);
  return c.on && c.refused == why;
}

void TestParse() {
  {
    const Rung2Config c = ParseRung2(nullptr, "zz", "4:0");  // off: control and pad not read
    Check(!c.on && c.refused.empty(), "parse off: at null, control and pad ignored");
  }
  const char* not_int[] = {"", "12a", "-1", " 5", "+5", "0x10"};
  for (const char* v : not_int) {
    Check(Refuses(v, nullptr, nullptr, "F not an integer"), std::string("parse F not an integer: '") + v + "'");
  }
  Check(Refuses("4294967288", nullptr, nullptr, "F too large"), "parse F too large: 4294967288");
  Check(Refuses("99999999999", nullptr, nullptr, "F too large"), "parse F too large: 99999999999");
  Check(Refuses("4294967296", nullptr, nullptr, "F too large"), "parse F too large: 2^32");
  const char* bad_control[] = {"K", "kk", ""};
  for (const char* v : bad_control) {
    Check(Refuses("5", v, nullptr, "control not k"), std::string("parse control not k: '") + v + "'");
  }
  // rb_rewind.h: "malformed" (not three fields of digits) for "4:0".
  Check(ParsePadSwitch("4:0").why == "malformed", "parse pad fixture: ParsePadSwitch('4:0') is malformed");
  Check(Refuses("5", nullptr, "4:0", "pad: malformed"), "parse pad: malformed");
  Check(Refuses("x", "K", "4:0", "F not an integer"), "parse order: bad at first");
  Check(Refuses("5", "K", "4:0", "control not k"), "parse order: bad control before bad pad");
  {
    const Rung2Config c = ParseRung2("0", nullptr, nullptr);
    Check(c.on, "parse accept 0: on");
    Check(c.refused.empty() && c.F == 0 && !c.control_k && !c.has_pad, "parse accept 0: fields");
  }
  {
    const Rung2Config c = ParseRung2("4294967287", nullptr, nullptr);
    Check(c.on && c.refused.empty(), "parse accept 4294967287: on, not refused");
    Check(c.F == 4294967287u, "parse accept 4294967287: F");
  }
  {
    const Rung2Config c = ParseRung2("100", "k", "4:2:0x1000");
    Check(c.on && c.refused.empty() && c.F == 100, "parse accept full: on, F");
    Check(c.control_k, "parse accept full: control k");
    Check(c.has_pad, "parse accept full: has_pad");
    Check(c.pad == PadSwitch{4, 2, kA}, "parse accept full: pad 4:2:0x1000");
  }
}

// ---- the schedule -------------------------------------------------------------------------------------------------

char Letter(Step s) {
  switch (s) {
    case Step::kNone: return 'N';
    case Step::kSnapshot: return 'S';
    case Step::kFirst: return 'F';
    case Step::kLoad: return 'L';
    case Step::kRerun: return 'R';
    case Step::kLost: return 'K';
  }
  return '?';
}

std::string Run(Schedule& s, const std::vector<int64_t>& nps) {
  std::string out;
  for (int64_t np : nps) out += Letter(s.OnCut(np));
  return out;
}

std::vector<int64_t> Range(int64_t a, int64_t b) {
  std::vector<int64_t> v;
  for (int64_t i = a; i <= b; ++i) v.push_back(i);
  return v;
}

void TestSchedule() {
  {
    Schedule s(100);
    Check(Run(s, Range(98, 108)) == "NNSFFFFFFFL", "sched main: first pass 98..108");
    s.Loaded();
    Check(s.Kept(), "sched main: kept after Loaded");
    Check(Run(s, Range(101, 108)) == "RRRRRRRR", "sched main: re-run 101..108");
    Check(s.RerunSeen() == 8, "sched main: RerunSeen 8");
    Check(s.Done(), "sched main: done");
    Check(Run(s, Range(101, 120)) == std::string(20, 'N'), "sched main: 101..120 after done all kNone");
    Check(s.ReasonAtFinish().empty(), "sched main: ReasonAtFinish empty after a kept load");
  }
  {
    Schedule s(100);
    Check(Run(s, {98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 108}) == "NNSFFFFFFFLN",
          "sched one-shot: a second first-pass 108 is kNone");
  }
  {
    Schedule s(100);
    Check(Run(s, {99, 100}) == "NS", "sched refused: snapshot");
    s.Refused("x");
    Check(Run(s, Range(101, 110)) == std::string(10, 'N'), "sched refused: every later np kNone");
    Check(s.RefusedReason() == "x", "sched refused: RefusedReason");
    Check(s.ReasonAtFinish() == "x", "sched refused: ReasonAtFinish");
  }
  {
    Schedule s(100);
    Check(Run(s, {-1, 100, -1, 101}) == "NSNF", "sched np -1: first pass");
    Run(s, Range(102, 108));
    s.Loaded();
    Check(Run(s, {-1, 101}) == "NR", "sched np -1: re-run, not lost");
  }
  {
    Schedule s(100);
    std::vector<int64_t> v = {98, 99};
    for (int64_t i = 101; i <= 109; ++i) v.push_back(i);
    Check(Run(s, v) == std::string(11, 'N'), "sched F skipped: no snapshot, no load");
    Check(s.ReasonAtFinish() == "F not seen", "sched F skipped: F not seen");
  }
  {
    Schedule s(100);
    std::vector<int64_t> v = Range(98, 107);
    v.push_back(109);
    Check(Run(s, v) == "NNSFFFFFFFN", "sched F+8 skipped: no load");
    Check(s.ReasonAtFinish() == "F+8 not seen", "sched F+8 skipped: F+8 not seen");
  }
  {
    Schedule s(100);
    Run(s, Range(100, 108));
    s.Loaded();
    Check(Run(s, {101, 103}) == "RK", "sched lost: 101 then 103");
    Check(s.Expected() == 102, "sched lost: expected 102");
    Check(Run(s, Range(104, 108)) == "NNNNN", "sched lost: kNone after");
    Check(s.RerunSeen() == 1 && !s.Done(), "sched lost: one re-run step, not done");
  }
  {
    Schedule s(100);
    Check(Run(s, {100, 100}) == "SN", "sched second snapshot at F is kNone");
  }
  {
    Schedule s(100);
    s.Loaded();  // no load issued: ignored
    Check(Run(s, {100, 101}) == "SF" && !s.Kept(), "sched Loaded before a load is ignored");
  }
  {
    Schedule s(100);
    Run(s, Range(100, 108));
    s.Refused("first");
    s.Refused("second");
    s.Loaded();  // after a refusal: ignored
    Check(s.RefusedReason() == "first", "sched Refused keeps the first reason");
    Check(Run(s, {101}) == "N" && !s.Kept(), "sched Loaded after Refused is ignored");
  }
  {
    Schedule s(kMaxF);
    const int64_t f = int64_t(kMaxF);
    Check(Run(s, {f, f + 8}) == "SL", "sched F = 0xFFFFFFF7: snapshot, load at F + 8 (no wrap)");
  }
}

// ---- the sweep: many windows in one replay ------------------------------------------------------------------------

void TestSweepParse() {
  {
    const SweepConfig c = ParseSweep(nullptr, nullptr);
    Check(c.every == 0 && c.masks.empty() && c.refused.empty(), "sweep parse off");
  }
  {
    const SweepConfig c = ParseSweep("20", nullptr);
    Check(c.every == 20 && c.masks.empty() && c.refused.empty(), "sweep parse every alone");
  }
  {
    const SweepConfig c = ParseSweep("1", "0,0x1,0X3fF,16");
    Check(c.refused.empty() && c.every == 1, "sweep parse masks: accepted");
    Check(c.masks == std::vector<uint32_t>{0u, 1u, 0x3FFu, 16u}, "sweep parse masks: values and order");
  }
  Check(ParseSweep("100000", nullptr).every == 100000u, "sweep parse every: largest");
  for (const char* v : {"0", "100001", "", "-1", "1x", "99999999999"}) {
    const SweepConfig c = ParseSweep(v, nullptr);
    Check(c.refused == "every not 1..100000" && c.every == 0, std::string("sweep parse every refused: '") + v + "'");
  }
  for (const char* v : {"", ",", "1,", ",1", "1,,2", "0x", "0xg", "1 ,2", "-1", "0x1FFFFFFFF", "4294967296"}) {
    const SweepConfig c = ParseSweep("5", v);
    Check(c.refused == "masks not a list" && c.every == 0 && c.masks.empty(),
          std::string("sweep parse masks refused: '") + v + "'");
  }
  Check(ParseSweep("5", "4294967295").masks == std::vector<uint32_t>{0xFFFFFFFFu}, "sweep parse masks: largest");
  Check(ParseSweep(nullptr, "1").refused == "masks without every", "sweep parse masks without every");
}

// The next start frame, or -1 when the schedule stays.
int64_t Next(const Schedule& s, int64_t np, uint32_t every) {
  uint32_t f = 77;
  if (!SweepNext(s, np, every, &f)) return f == 77 ? -1 : -2;  // -2: a refusal wrote its output
  return int64_t(f);
}

void TestSweepNext() {
  {
    Schedule s(100);
    Check(Next(s, 99, 20) == -1 && Next(s, 100, 20) == -1, "sweep waits for F");
    Check(Next(s, 101, 20) == 101, "sweep F passed unseen: starts at this cut");
    Check(Next(s, -1, 20) == -1, "sweep np -1: nothing");
  }
  {
    Schedule s(100);
    Run(s, Range(100, 103));
    Check(Next(s, 104, 20) == -1 && Next(s, 108, 20) == -1, "sweep first pass: stays up to F + 8");
    Check(Next(s, 109, 20) == 129, "sweep F + 8 passed unseen: a new window later");
  }
  {
    Schedule s(100);
    Run(s, Range(100, 108));
    Check(Next(s, 109, 20) == -1, "sweep load issued, no answer yet: stays");
    s.Loaded();
    Check(Next(s, 101, 20) == -1, "sweep re-run start: stays");
    Run(s, Range(101, 107));
    Check(Next(s, 108, 20) == -1, "sweep re-run's last frame: stays");
    Run(s, {108});
    Check(Next(s, 109, 20) == 128, "sweep done: F + 8 + every");
    Check(Next(s, 200, 20) == 200, "sweep done, that frame already passed: this cut");
    Check(Next(s, 109, 0) == -1, "sweep off: a done window stays the only one");
    Check(Next(s, -1, 20) == -1, "sweep done, a cut without a frame number: nothing");
  }
  {
    Schedule s(100);
    Run(s, Range(100, 108));
    s.Refused("audio callback pending");
    Check(Next(s, 109, 20) == 129, "sweep refused load: tried again later");
    Check(Next(s, -1, 20) == -1, "sweep refused, a cut without a frame number: nothing");
  }
  {
    Schedule s(100);
    Run(s, Range(100, 108));
    s.Loaded();
    Run(s, {101, 103});
    Check(Next(s, 104, 20) == -1, "sweep lost: no further window, the state is not known");
  }
  {
    Schedule s(100);
    Run(s, Range(100, 108));
    s.Refused("x");
    Check(Next(s, int64_t(kMaxF), 1) == -1, "sweep past the largest F: ends");
    Check(Next(s, int64_t(kMaxF) - 1, 1) == int64_t(kMaxF), "sweep at the largest F: allowed");
  }
}

// ---- the refusals before a load -----------------------------------------------------------------------------------

PreLoad Good() {
  PreLoad p;
  p.F = 100;
  p.replay_frames = 200;
  p.audio_ok = true;
  p.done = 5;
  p.budget = 5;
  p.extra_vblanks = 0;
  p.limiter_pending = 0;
  p.device = 0x40000800u;  // ledger :8064, run jp2a: the D3D device object
  return p;
}

std::string Why(const PreLoad& p) {
  const char* w = PreLoadRefusal(p);
  return w == nullptr ? std::string("(null)") : std::string(w);
}

// Breaks condition i (0..7) of the G4-R5 list, in its order.
void Break(PreLoad* p, int i) {
  switch (i) {
    case 0: p->replay_frames = 0; break;
    case 1: p->replay_frames = p->F + 8; break;
    case 2: p->audio_ok = false; break;
    case 3: p->done = 4; break;
    case 4: p->extra_vblanks = 1; break;
    case 5: p->limiter_pending = 2; break;
    case 6: p->device = 0; break;
    case 7: p->clocks = "clocks: kClockAfterSnapshot id=7 kind=guest"; break;
  }
}

void TestPreLoad() {
  const char* lit[8] = {"not a replay", "F+8 beyond the recording", "audio state not readable",
                        "audio callback pending", "extra vblanks pending", "limiter pending", "device out of range",
                        "clocks: kClockAfterSnapshot id=7 kind=guest"};
  Check(Why(Good()) == "(null)", "preload: all passing gives null");
  for (int i = 0; i < 8; ++i) {
    PreLoad p = Good();
    Break(&p, i);
    Check(Why(p) == lit[i], std::string("preload alone: ") + lit[i]);
  }
  // Order: conditions i..7 all broken, the earlier ones passing (case 0 breaks the replay count; case 1 is applied
  // only when 0 is not, as both write replay_frames).
  for (int i = 0; i < 8; ++i) {
    PreLoad p = Good();
    for (int j = 7; j >= i; --j) {
      if (j == 1 && i == 0) continue;
      Break(&p, j);
    }
    Check(Why(p) == lit[i], std::string("preload order: first is ") + lit[i]);
  }
  {
    PreLoad p = Good();
    p.replay_frames = p.F + 9;  // the last frame the re-run stages is F + 8 (frames[F+8] exists)
    Check(Why(p) == "(null)", "preload edge: replay_frames F + 9 passes");
    p.replay_frames = p.F + 8;
    Check(Why(p) == "F+8 beyond the recording", "preload edge: replay_frames F + 8 refuses");
  }
  {
    PreLoad p = Good();
    p.F = kMaxF;
    p.replay_frames = 0xFFFFFFFFu;  // F + 8 = 0xFFFFFFFF, not below the count: refused, no wrap to 0
    Check(Why(p) == "F+8 beyond the recording", "preload edge: F = 0xFFFFFFF7, frames 0xFFFFFFFF refuses");
  }
  // Device: [0x40000000, 0x40100000 - 11412]: 0x400FFFFF - 11411 = 0x400FD36C, + 11408 + 4 = 0x40100000 (the end).
  const uint32_t last_ok = 0x400FFFFFu - 11411u, first_bad = 0x400FFFFFu - 11410u;
  Check(last_ok == 0x400FD36Cu && uint64_t(last_ok) + 11408 + 4 == 0x40100000ull, "preload device fixture arithmetic");
  {
    PreLoad p = Good();
    p.device = 0x40000000u;
    Check(Why(p) == "(null)", "preload device 0x40000000 passes");
    p.device = last_ok;
    Check(Why(p) == "(null)", "preload device 0x400FFFFF - 11411 passes");
    p.device = 0x3FFFFFFFu;
    Check(Why(p) == "device out of range", "preload device 0x3FFFFFFF refuses");
    p.device = first_bad;
    Check(Why(p) == "device out of range", "preload device 0x400FFFFF - 11410 refuses");
  }
  Check(DeviceInRange(0x40000000u) && DeviceInRange(last_ok), "preload DeviceInRange accepts both edges");
  Check(!DeviceInRange(0x3FFFFFFFu) && !DeviceInRange(first_bad) && !DeviceInRange(0),
        "preload DeviceInRange refuses both edges and 0");
}

// ---- the kOk-to-restore sequence ----------------------------------------------------------------------------------

struct Fake {
  int load_ret = 0;
  bool rewind_ok = true;
  const char* clocks = nullptr;
  bool counters_ok = true, decl_ok = true, d3d_ok = true;
  std::vector<std::string> calls;
};
Fake* F_(void* c) { return static_cast<Fake*>(c); }
int FLoad(void* c, uint32_t n) {
  F_(c)->calls.push_back("load_frame:" + std::to_string(n));
  return F_(c)->load_ret;
}
bool FRewind(void* c) {
  F_(c)->calls.push_back("rewind");
  return F_(c)->rewind_ok;
}
const char* FClocks(void* c) {
  F_(c)->calls.push_back("restore_clocks");
  return F_(c)->clocks;
}
bool FCounters(void* c) {
  F_(c)->calls.push_back("set_counters");
  return F_(c)->counters_ok;
}
void FHold(void* c) { F_(c)->calls.push_back("arm_hold"); }
bool FDecl(void* c) {
  F_(c)->calls.push_back("write_decl");
  return F_(c)->decl_ok;
}
bool FD3d(void* c) {
  F_(c)->calls.push_back("write_d3d");
  return F_(c)->d3d_ok;
}
void FPad(void* c) { F_(c)->calls.push_back("arm_pad"); }
void FLog(void* c, int level, const char* text) {
  F_(c)->calls.push_back("log:" + std::to_string(level) + ":" + text);
}
void FTerm(void* c, uint32_t code) { F_(c)->calls.push_back("terminate:" + std::to_string(code)); }  // returns

LoadOps Ops(Fake* f) {
  LoadOps o;
  o.ctx = f;
  o.load_frame = &FLoad;
  o.rewind = &FRewind;
  o.restore_clocks = &FClocks;
  o.set_counters = &FCounters;
  o.arm_hold = &FHold;
  o.write_decl = &FDecl;
  o.write_d3d = &FD3d;
  o.arm_pad = &FPad;
  o.log = &FLog;
  o.terminate = &FTerm;
  return o;
}

using Calls = std::vector<std::string>;
const std::string kOkLine = "log:0:[rb] rung2 restore ok";
std::string FatalLine(const std::string& step) {
  return "log:2:[rb] rung2 restore failed after load (" + step + "): exit 71";
}

void TestRunLoad() {
  {
    Fake f;
    f.load_ret = 2;  // kSitesDiffer
    const LoadOutcome o = RunLoad(Ops(&f), 7, LoadPlan{});
    Check(f.calls == Calls{"load_frame:7"}, "runload refused: only load_frame called");
    Check(o.kind == LoadKind::kRefused && o.code == 2, "runload refused: outcome refused, code 2");
  }
  {
    Fake f;
    const LoadOutcome o = RunLoad(Ops(&f), 7, LoadPlan{false, false});
    Check(f.calls == Calls{"load_frame:7", "rewind", "restore_clocks", "set_counters", "arm_hold", "write_decl",
                           "write_d3d", kOkLine},
          "runload kOk: exact order, no arm_pad, no terminate");
    Check(o.kind == LoadKind::kKept, "runload kOk: kept");
  }
  {
    Fake f;
    const LoadOutcome o = RunLoad(Ops(&f), 7, LoadPlan{true, false});
    Check(f.calls == Calls{"load_frame:7", "rewind", "restore_clocks",
                           "log:0:[rb] rung2 control k: counters not restored", "arm_hold", "write_decl",
                           "write_d3d", kOkLine},
          "runload control k: no set_counters, the control line, the rest in order");
    Check(o.kind == LoadKind::kKept, "runload control k: kept");
  }
  {
    Fake f;
    const LoadOutcome o = RunLoad(Ops(&f), 7, LoadPlan{false, true});
    Check(f.calls == Calls{"load_frame:7", "rewind", "restore_clocks", "set_counters", "arm_hold", "write_decl",
                           "write_d3d", "arm_pad", kOkLine},
          "runload pad: arm_pad after write_d3d, before restore ok");
    Check(o.kind == LoadKind::kKept, "runload pad: kept");
  }
  struct FatalRow {
    const char* name;
    void (*set)(Fake*);
    Calls before;  // the calls up to and including the failing step
    std::string step;
  };
  const Calls head = {"load_frame:7", "rewind"};
  const FatalRow rows[] = {
      {"rewind", [](Fake* f) { f->rewind_ok = false; }, {"load_frame:7", "rewind"}, "rewind"},
      {"clocks", [](Fake* f) { f->clocks = "kClockGone"; }, {"load_frame:7", "rewind", "restore_clocks"},
       "clocks kClockGone"},
      {"counters", [](Fake* f) { f->counters_ok = false; },
       {"load_frame:7", "rewind", "restore_clocks", "set_counters"}, "counters"},
      {"decl", [](Fake* f) { f->decl_ok = false; },
       {"load_frame:7", "rewind", "restore_clocks", "set_counters", "arm_hold", "write_decl"}, "decl"},
      {"d3d", [](Fake* f) { f->d3d_ok = false; },
       {"load_frame:7", "rewind", "restore_clocks", "set_counters", "arm_hold", "write_decl", "write_d3d"}, "d3d"},
  };
  for (const FatalRow& r : rows) {
    Fake f;
    r.set(&f);
    const LoadOutcome o = RunLoad(Ops(&f), 7, LoadPlan{false, true});  // has_pad: arm_pad must not follow a fatal
    Calls want = r.before;
    want.push_back(FatalLine(r.step));
    want.push_back("terminate:71");
    Check(f.calls == want, std::string("runload fatal ") + r.name + ": the line, terminate(71) once, nothing after");
    Check(o.kind == LoadKind::kFatal, std::string("runload fatal ") + r.name + ": outcome fatal");
    Check(o.step == r.step, std::string("runload fatal ") + r.name + ": step name");
  }
  (void)head;
}

// ---- the report's compare -----------------------------------------------------------------------------------------

StateSet Base() {
  StateSet s;
  s.keys = {0x00100, 0x00101, 0x8357B, 0xA0001};
  s.page_hash = {11, 12, 13, 0};
  s.flow_hash = {21, 22};
  s.ctx_hash = 31;
  s.nv = {{5, 41}, {9, 42}};
  s.record_hash = {51, 52};
  s.host_hash = 61;
  return s;
}

bool Zero(const Report& r) {
  return !r.list_changed && r.pages_differ == 0 && r.stacks_differ == 0 && r.block_differ == 0 && r.keys.empty() &&
         r.shown.empty();
}

void TestCompare() {
  Check(Zero(Compare(Base(), Base())), "compare equal: all zero, keys empty");
  {
    StateSet now = Base();
    now.page_hash[1] = 99;
    const Report r = Compare(Base(), now);
    Check(r.pages_differ == 1, "compare one page: pages_differ 1");
    Check(r.keys == std::vector<uint32_t>{0x00101}, "compare one page: its key");
    Check(r.shown == std::vector<uint32_t>{0x00101}, "compare one page: shown");
    Check(!r.list_changed && r.stacks_differ == 0 && r.block_differ == 0, "compare one page: the rest zero");
  }
  {
    StateSet ref, now;
    for (uint32_t k = 0; k < 24; ++k) {
      ref.keys.push_back(0x83000 + k);
      ref.page_hash.push_back(1000 + k);
    }
    now = ref;
    std::vector<uint32_t> want;
    for (uint32_t k = 2; k < 22; ++k) {  // keys 0x83002 .. 0x83015 differ (20)
      now.page_hash[k] = 5;
      want.push_back(0x83000 + k);
    }
    const Report r = Compare(ref, now);
    Check(r.pages_differ == 20, "compare 20 pages: 20 counted");
    Check(r.keys == want, "compare 20 pages: every key, ascending");
    Check(r.shown.size() == 16 && std::vector<uint32_t>(want.begin(), want.begin() + 16) == r.shown,
          "compare 20 pages: shown the first 16");
  }
  {
    StateSet now = Base();
    now.keys.push_back(0xA0002);  // one key added
    now.page_hash.push_back(7);
    now.page_hash[0] = 77;        // a page at a SHARED index differs too
    now.flow_hash[0] = 77;
    now.ctx_hash = 77;
    const Report r = Compare(Base(), now);
    Check(r.list_changed, "compare keys differ: list_changed");
    Check(r.pages_differ == 0 && r.stacks_differ == 0 && r.block_differ == 0 && r.keys.empty() && r.shown.empty(),
          "compare keys differ: nothing else compared");
  }
  {
    StateSet now = Base();
    now.flow_hash[1] = 99;
    const Report r = Compare(Base(), now);
    Check(r.stacks_differ == 1, "compare flows: one hash differs = 1");
    Check(r.pages_differ == 0 && r.block_differ == 0, "compare flows: the rest zero");
    StateSet fewer = Base();
    fewer.flow_hash.pop_back();
    Check(Compare(Base(), fewer).stacks_differ == 1, "compare flows: one flow fewer = 1");
  }
  {
    StateSet a = Base();
    a.ctx_hash = 99;
    Check(Compare(Base(), a).block_differ == 1, "compare block: ctx differs = 1");
    StateSet b = Base();
    b.nv[0].first = 6;
    Check(Compare(Base(), b).block_differ == 1, "compare block: an nv id differs = 1");
    StateSet c = Base();
    c.nv[1].second = 99;
    Check(Compare(Base(), c).block_differ == 1, "compare block: an nv hash differs = 1");
    StateSet d = Base();
    d.nv.pop_back();
    Check(Compare(Base(), d).block_differ == 1, "compare block: an nv entry missing = 1");
    StateSet e = Base();
    e.ctx_hash = 99;
    e.nv[0].second = 99;
    Check(Compare(Base(), e).block_differ == 2, "compare block: ctx and one nv = 2");
    Check(Compare(Base(), e).pages_differ == 0 && Compare(Base(), e).stacks_differ == 0,
          "compare block: the rest zero");
  }
  // T18 fix 1 (ledger R414 C-2): the block's fiber records and the host fiber table, as Sample's block_bad counts them
  {
    StateSet a = Base();
    a.record_hash[1] = 99;
    const Report r = Compare(Base(), a);
    Check(r.block_differ == 1 && r.pages_differ == 0 && r.stacks_differ == 0, "compare block: one record differs = 1");
    StateSet b = Base();
    b.record_hash.push_back(53);
    Check(Compare(b, Base()).block_differ == 1, "compare block: records 3 against 2 = 1");
    Check(Compare(Base(), b).block_differ == 1, "compare block: records 2 against 3 = 1");
    StateSet c = Base();
    c.host_hash = 99;
    Check(Compare(Base(), c).block_differ == 1, "compare block: the host fiber table differs = 1");
    StateSet d = Base();
    d.ctx_hash = 99;
    d.record_hash[0] = 99;
    d.host_hash = 99;
    Check(Compare(Base(), d).block_differ == 3, "compare block: ctx, one record and the host table = 3");
  }
}

// ---- the part classes ---------------------------------------------------------------------------------------------

void TestParts() {
  PartTables t;
  t.physical = {{0x50000, 0x50002}};
  t.heap = {{0x83000, 0x83010}};
  t.regions = {{0x40000, 0x40100}, {0x83008, 0x83020}};
  t.fibers = {{0x70000, 0x70010}};
  auto is = [&](uint32_t key, const char* want) {
    Check(std::string(PartOf(key, t)) == want, "part " + std::to_string(key) + " is " + want);
  };
  is(0xA0005, "phys");
  is(0x50001, "phys");
  is(0x83004, "heap");
  is(0x83009, "heap");    // in heap and region: heap (the order)
  is(0x83010, "region");  // heap's end is exclusive
  is(0x40000, "region");
  is(0x70003, "fiber");
  is(0x12345, "other");
  is(0x50002, "other");  // physical's end exclusive
  is(0x83020, "other");  // region's end exclusive
  is(0x70010, "other");  // fiber's end exclusive
  const PartTables empty;
  Check(std::string(PartOf(0xA0000, empty)) == "phys", "part 0xA0000 with empty tables is phys");
  Check(std::string(PartOf(0x9FFFF, empty)) == "other", "part 0x9FFFF with empty tables is other");
  Check(KeysOfSpan(0x83000000u, 0x83002000ull) == std::make_pair(0x83000u, 0x83002u), "keys of span: page aligned");
  Check(KeysOfSpan(0x83000800u, 0x83001001ull) == std::make_pair(0x83000u, 0x83002u), "keys of span: inside pages");
  Check(KeysOfSpan(0xFFFFF000u, 0x100000000ull) == std::make_pair(0xFFFFFu, 0x100000u), "keys of span: top of space");
}

// ---- the lines ----------------------------------------------------------------------------------------------------

void TestLines() {
  {
    Rung2Config c;
    c.on = true;
    c.F = 100;
    c.control_k = true;
    c.has_pad = true;
    c.pad = PadSwitch{4, 2, kA};
    Check(OnLine(c) == "[rb] rung2 on: at np=100 pad=4:2:0x1000 control=k", "line on: pad and control");
    Rung2Config d;
    d.on = true;
    d.F = 5;
    Check(OnLine(d) == "[rb] rung2 on: at np=5 pad=none control=none", "line on: none");
  }
  {
    PartTables t;
    t.heap = {{0x8357B, 0x8357C}};
    Report r;
    r.pages_differ = 2;
    r.stacks_differ = 1;
    r.keys = {0x8357B, 0xA0001};
    r.shown = r.keys;
    Check(ReportLine(101, r, t, false, false) ==
              "[rb] rung2 report np=101 pages_differ=2 stacks_differ=1 block_differ=0 keys=0x8357B:heap,0xA0001:phys",
          "line report: keys with parts");
    Check(ReportLine(105, Report{}, t, true, true) ==
              "[rb] rung2 report np=105 pages_differ=0 stacks_differ=0 block_differ=0 keys=- capture=failed "
              "first=missing",
          "line report: no keys, capture failed, first missing");
  }
  Check(ListChangedLine(102, 10, 11) == "[rb] rung2 list changed np=102 ref_keys=10 now_keys=11", "line list changed");
  {
    Schedule s(100);
    Run(s, Range(100, 108));
    s.Loaded();
    Run(s, Range(101, 108));
    Check(TotalsLine(s, 3) == "[rb] rung2 totals: loaded=1 refused=none rerun_boundaries=8 report_pages_differ_max=3",
          "line totals: kept");
    Schedule n(100);
    Check(TotalsLine(n, 0) == "[rb] rung2 totals: loaded=0 refused=F not seen rerun_boundaries=0 "
                              "report_pages_differ_max=0",
          "line totals: F not seen");
    Schedule r(100);
    Run(r, {100});
    r.Refused("audio callback pending");
    Check(TotalsLine(r, 0) == "[rb] rung2 totals: loaded=0 refused=audio callback pending rerun_boundaries=0 "
                              "report_pages_differ_max=0",
          "line totals: refused");
  }
}

void TestD3dPins() {
  Check(kD3dPresentCount == 0x831A7AC4u, "d3d pin: present count address");
  Check(kD3dRing1Index == 0x8357A150u, "d3d pin: ring 1 index address");
  Check(kD3dRing1Slots == kD3dRing1Index + 8u, "d3d pin: ring 1 slots immediately follow ring 1 index");
  Check(kD3dRing1SlotsBytes == 0x400u, "d3d pin: ring 1 slots 64 start + 64 end u64 (1024 bytes)");
  Check(kD3dRing1Slots + kD3dRing1SlotsBytes == kD3dRing2Index, "d3d pin: ring 1 slots abut ring 2 index");
  Check(kD3dRing2Index == 0x8357A558u, "d3d pin: ring 2 index address");
}

}  // namespace

int main() {
  TestParse();
  TestD3dPins();
  TestSchedule();
  TestSweepParse();
  TestSweepNext();
  TestPreLoad();
  TestRunLoad();
  TestCompare();
  TestParts();
  TestLines();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
