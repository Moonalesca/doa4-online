// Host test of the rollback driver's pure part (rollback savestate core, Stage 3, T15; brief t15-brief.md P9, ledger
// R214): src/rollback/rb_driver.cpp over fake DriverOps. The fake log models the SDK's page log as savestate.h states
// it (Start, Boundary's open + 1 rule and window, CanLoad, Load's drop and reopen, Stop, MarkNotLoadable's first
// reason); the fake world holds a context, a fiber snapshot, a fiber registry and its record bytes, and the census.
// Every op appends its name to one call list, so order checks read positions in it.
//
// Groups: (a) the ring and the log keep the same frames; (b) LoadFrame's refusals, one each with every EARLIER
// refusal passed and every LATER one's condition also set; (c) kOk's call order and what it writes; (d) a fight's end
// and a new fight; (e) the cut's order (CutBegin false, Stop after ParkOthers, a deferred Stop, the marks after
// Boundary); (f) M2 / M10: Enabled() false or LoadFibers false after Load = exit 71 and nothing after; (g) the closing
// flag at each safe point and the close sequence's order; (h) M11's three hops and a record added after F; (i) the load
// smoke; (j) the host block's contents, the "[rb] frame" line, the np map, the off switch.
// Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#include "../../src/rollback/rb_driver.h"
#include "../../src/rollback/rb_changed.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <string>
#include <vector>

using doa4::rb::Driver;
using doa4::rb::DriverConfig;
using doa4::rb::DriverOps;
using doa4::rb::FiberRefusal;
using doa4::rb::FiberSnapshot;
using doa4::rb::FightTotals;
using doa4::rb::FrameLine;
using doa4::rb::FrameLog;
using doa4::rb::HostBlock;
using doa4::rb::Park;
using doa4::rb::ParkStats;
using doa4::rb::RbLoad;
using rex::savestate::GpuDrain;
using rex::savestate::LoadResult;
using rex::savestate::ThreadRow;

namespace {

int g_checks = 0, g_failures = 0;
void Check(const char* what, bool ok) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::printf("FAIL %s\n", what);
    std::fflush(stdout);
  }
}
void Group(const char* name) { std::printf("-- %s\n", name); }

constexpr uint32_t kCaller = 7;
constexpr uint32_t kRecA = 0x40001000u;  // a record that crosses no page
constexpr uint32_t kRecB = 0x40002F00u;  // a record that crosses a page boundary (glue and fake check both pages)
constexpr uint32_t kRecBPage2 = 0x40003000u;  // record B's second page (B ends at 0x4000394F)
constexpr uint32_t kRecC = 0x40005000u;

struct FakeCtx {
  uint8_t b[96];
};

struct World {
  std::vector<std::string> calls;
  // the switch and the log
  bool enabled = true;
  bool started = false;
  uint32_t open = 0, window = 10;
  std::deque<uint32_t> kept;
  std::map<uint32_t, uint32_t> marks;
  bool force_can_load = false;
  bool has_forced_load = false;
  LoadResult forced_load = LoadResult::kOk;
  bool cut_held = false;
  bool cut_begin_refuses = false;
  GpuDrain drain = GpuDrain::kIdle;
  // the park
  Park park = Park::kParked;
  uint64_t park_us = 0;
  std::vector<ThreadRow> census;
  // the fibers and the registry
  bool premise = true, can_load_fibers = true, load_fibers_ok = true;
  FiberSnapshot live;
  std::vector<uint32_t> registry;
  std::map<uint32_t, std::vector<uint8_t>> mem;
  bool read_ok = true;
  std::vector<uint32_t> uncommitted;  // records whose page is not committed (R216)
  // the clock
  uint64_t now = 1000;
  // outputs
  std::vector<std::string> lines;
  std::vector<FrameLine> frame_lines;
  std::vector<FightTotals> stops;
  int terminated = -1;
  // hooks
  std::function<void()> on_can_load_fibers, on_drain, on_load, on_load_fibers, on_write_guest, on_frame_line;
  std::function<void()> on_cut_begin, on_park;
  std::function<void()> on_cut_published;  // F2: the seam between the cut's publish and its closing check
  bool cut_published_ran = false;
  // F3: Disable, called while a cut is held, takes effect at that cut's CutEnd. This stands for Close still inside
  // its 500 ms wait when the write-back ends, not for DisableCore: the SDK's DisableCore does not wait for the cut; it
  // takes the page log's lock (held only inside Load), stores the switch off and calls CutEnd itself, ending the held
  // cut (savestate_switch.cpp:30-59; the driver then sees it at its next enabled() test: m4). Off by default: every
  // older row keeps Disable's immediate effect.
  bool disable_waits_for_cut = false;
  bool disable_pending = false;
  // T15g fix 1 F1: the window-changed flag (rb_changed.h, the real process-wide one). The fakes log each take and peek
  // here, not in `calls` (every older row's exact call list stays as it was), as "take@<calls.size()>=<0|1>" and
  // "peek@<calls.size()>=<0|1>". on_boundary runs at the end of the fake Boundary, after its real work.
  std::vector<std::string> flag_log;
  std::function<void()> on_boundary;
  // T15f (R-21; fix 2, R-34): each thread's live set (kNvSetBytes bytes) by id, kind 1 or 2 alike; copy_nv copies the
  // id's own entry (false for an id with none or listed in copy_nv_refuse), write_nv stores the bytes into the id's
  // entry and nv_written; both record "copy_nv(<id>)" / "write_nv(<id>)" in calls. Both arguments are used (the id
  // selects, every byte moves). on_copy_nv (fix 2, (p7)) runs inside copy_nv after its call is recorded.
  std::map<uint32_t, std::vector<uint8_t>> nv_live, nv_written;
  std::vector<uint32_t> copy_nv_refuse;
  bool write_nv_ok = true;
  std::function<void()> on_write_nv, on_copy_nv;
  // T15f (R-22): FakeFrameLog's kept detector keys, by frame (none unless set; every older row's log stays as it was).
  std::map<uint32_t, std::vector<uint32_t>> det_keys;
  // T16c (Z18 (2)): runs at the start of FakeSaveFibers (BuildBlock's first op after caller_id on the parked path), so
  // a clock hook here moves the time between BuildBlock's entry and its copy loop. The caller id FakeCaller returns
  // (kCaller unless a row changes it: the cut-thread test of RetireForTest, PutBackCtx and WindowReasons).
  std::function<void()> on_save_fibers;
  uint32_t caller = kCaller;
};
World* W = nullptr;
Driver* D = nullptr;

bool Kept(uint32_t f) { return std::find(W->kept.begin(), W->kept.end(), f) != W->kept.end(); }

bool FakeEnabled() { return W->enabled; }
void FakeStart(uint32_t window) {
  W->calls.push_back("start(" + std::to_string(window) + ")");
  if (!W->enabled || W->started) return;
  W->started = true;
  W->window = window;
  W->open = 0;
  W->kept.clear();
  W->marks.clear();
}
void FakeStop() {
  W->calls.push_back("stop");
  W->started = false;
  W->kept.clear();
  W->marks.clear();
  W->open = 0;
}
void FakeBoundary(uint32_t f) {
  W->calls.push_back("boundary(" + std::to_string(f) + ")");
  if (!W->started) return;
  if (f != W->open + 1) {
    W->kept.clear();
    W->marks.clear();
  }
  W->open = f;
  W->kept.push_back(f);
  while (W->kept.size() > W->window) {
    W->marks.erase(W->kept.front());
    W->kept.pop_front();
  }
  W->now += 3;  // Boundary takes 3 us on the fake clock
  if (W->on_boundary) W->on_boundary();
}
bool FakeTakeChanged() {
  const bool v = doa4::rb::TakeWindowChanged();
  W->flag_log.push_back("take@" + std::to_string(W->calls.size()) + "=" + (v ? "1" : "0"));
  return v;
}
bool FakePeekChanged() {
  const bool v = doa4::rb::PeekWindowChanged();
  W->flag_log.push_back("peek@" + std::to_string(W->calls.size()) + "=" + (v ? "1" : "0"));
  return v;
}
bool FakeCanLoad(uint32_t f) {
  W->calls.push_back("can_load(" + std::to_string(f) + ")");
  if (W->force_can_load) return true;
  if (!W->started || !Kept(f)) return false;
  for (uint32_t k : W->kept) {
    if (k >= f && W->marks.count(k) != 0) return false;
  }
  return true;
}
LoadResult FakeLoad(uint32_t f) {
  W->calls.push_back("load(" + std::to_string(f) + ")");
  if (W->on_load) W->on_load();
  if (W->has_forced_load) return W->forced_load;
  if (!W->started) return LoadResult::kNotStarted;
  if (!FakeCanLoad(f)) return LoadResult::kNotLoadable;
  while (!W->kept.empty() && W->kept.back() > f) {
    W->marks.erase(W->kept.back());
    W->kept.pop_back();
  }
  W->open = f;
  return LoadResult::kOk;
}
void FakeMark(uint32_t f, uint32_t reason) {
  W->calls.push_back("mark(" + std::to_string(f) + "," + std::to_string(reason) + ")");
  if (reason != 0 && Kept(f) && W->marks.count(f) == 0) W->marks[f] = reason;
}
bool FakeCutBegin() {
  W->calls.push_back("cut_begin");
  if (W->on_cut_begin) W->on_cut_begin();
  if (!W->enabled || W->cut_held || W->cut_begin_refuses) return false;
  W->cut_held = true;
  return true;
}
void FakeCutEnd() {
  W->calls.push_back("cut_end");
  W->cut_held = false;
  if (W->disable_pending) {
    W->disable_pending = false;
    W->enabled = false;
  }
}
void FakeCutPublished() {  // records no call: every older row's exact call list stays as it was
  W->cut_published_ran = true;
  if (W->on_cut_published) W->on_cut_published();
}
GpuDrain FakeDrain(uint32_t ms) {
  W->calls.push_back("drain(" + std::to_string(ms) + ")");
  if (W->on_drain) W->on_drain();
  return W->drain;
}
void FakeFrameLog(uint32_t f, FrameLog* out) {
  W->calls.push_back("frame_log(" + std::to_string(f) + ")");
  *out = FrameLog{};
  out->pages = f * 10;
  out->overflow = f == 2 ? 1 : 0;
  out->kind3_miss = f == 3 ? 2 : 0;
  out->det_count = f == 4 ? 5 : 0;
  out->det_site[1] = f == 4 ? 3 : 0;
  out->det_site[6] = f == 4 ? 2 : 0;
  out->not_loadable = W->marks.count(f) ? W->marks[f] : 0;
  auto it = W->det_keys.find(f);
  if (it != W->det_keys.end()) {
    out->det_kept = uint32_t(std::min<size_t>(it->second.size(), rex::savestate::kDetectorKept));
    for (uint32_t i = 0; i < out->det_kept; ++i) out->det_keys[i] = it->second[i];
  }
}
Park FakePark(ThreadRow* rows, size_t* n, ParkStats* stats) {
  W->calls.push_back("park");
  const Park result = W->park;
  if (W->on_park) W->on_park();
  size_t i = 0;
  for (; i < W->census.size() && i < *n; ++i) rows[i] = W->census[i];
  *n = i;
  if (stats != nullptr) {
    *stats = ParkStats{};
    stats->waited_us = W->park_us;
  }
  return result;
}
uint32_t FakeCaller() { return W->caller; }
bool FakeSaveFibers(FiberSnapshot* out) {
  if (W->on_save_fibers) W->on_save_fibers();
  W->calls.push_back("save_fibers");
  out->flows.clear();
  if (!W->premise) {
    out->refusal = FiberRefusal::kRunningOther;
    return false;
  }
  *out = W->live;
  return true;
}
bool FakeCanLoadFibers(const FiberSnapshot&, FiberRefusal* why) {
  W->calls.push_back("can_load_fibers");
  if (W->on_can_load_fibers) W->on_can_load_fibers();
  if (why != nullptr) *why = W->can_load_fibers ? FiberRefusal::kNone : FiberRefusal::kRunningOther;
  return W->can_load_fibers;
}
bool FakeLoadFibers(const FiberSnapshot& s, FiberRefusal* why) {
  W->calls.push_back("load_fibers");
  if (W->on_load_fibers) W->on_load_fibers();
  if (!W->load_fibers_ok) {
    if (why != nullptr) *why = FiberRefusal::kRunningOther;
    return false;
  }
  W->live = s;
  return true;
}
size_t FakeRecords(uint32_t* out, size_t cap) {
  W->calls.push_back("records");
  for (size_t i = 0; i < W->registry.size() && i < cap; ++i) out[i] = W->registry[i];
  return W->registry.size();
}
// Contract (T15 fix 2, ledger R223), as the glue's SaveViewCommitted (rb_driver_glue.cpp:124-132): true only when
// every 0x1000-byte page from a to a+n-1 is committed; false for n == 0. An entry of W->uncommitted gives back the
// page that holds it, so {kRecB} is record B's first page and {kRecBPage2} its second.
bool FakeCommitted(uint32_t a, uint32_t n) {
  if (n == 0) return false;
  const uint32_t first = a & ~0xFFFu, last = (a + n - 1) & ~0xFFFu;
  for (const uint32_t u : W->uncommitted) {
    const uint32_t page = u & ~0xFFFu;
    if (page >= first && page <= last) return false;
  }
  return true;
}
bool FakeRead(uint32_t a, uint8_t* out, uint32_t n) {
  if (!FakeCommitted(a, n)) {  // a read of an uncommitted page faults in the product: the fake records it
    W->calls.push_back("read_uncommitted");
    return false;
  }
  if (!W->read_ok) return false;
  auto it = W->mem.find(a);
  if (it == W->mem.end() || it->second.size() != n) return false;
  std::memcpy(out, it->second.data(), n);
  return true;
}
void FakeWrite(uint32_t a, const uint8_t* in, uint32_t n) {
  char t[48];
  std::snprintf(t, sizeof t, "write_guest(%08X)", a);
  W->calls.push_back(t);
  W->mem[a].assign(in, in + n);
  if (W->on_write_guest) W->on_write_guest();
}
void FakeWriteCtx(void* ctx, const uint8_t* bytes, size_t n) {
  W->calls.push_back("write_ctx");
  std::memcpy(ctx, bytes, n);
}
bool FakeCopyNv(uint32_t id, uint8_t* out) {
  W->calls.push_back("copy_nv(" + std::to_string(id) + ")");
  if (W->on_copy_nv) W->on_copy_nv();
  if (std::find(W->copy_nv_refuse.begin(), W->copy_nv_refuse.end(), id) != W->copy_nv_refuse.end()) return false;
  auto it = W->nv_live.find(id);
  if (it == W->nv_live.end() || it->second.size() != rex::savestate::kNvSetBytes) return false;
  std::memcpy(out, it->second.data(), it->second.size());
  return true;
}
bool FakeWriteNv(uint32_t id, const uint8_t* in) {
  W->calls.push_back("write_nv(" + std::to_string(id) + ")");
  if (W->on_write_nv) W->on_write_nv();
  if (!W->write_nv_ok) return false;
  W->nv_written[id].assign(in, in + rex::savestate::kNvSetBytes);
  W->nv_live[id] = W->nv_written[id];
  return true;
}
uint64_t FakeNow() { return W->now; }
void FakeSleep() { W->now += 1000; }
void FakeFightStart() { W->calls.push_back("fight_start"); }
void FakeFrameSealed() { W->calls.push_back("frame_sealed"); }
void FakeFightStop(const FightTotals& t) {
  W->calls.push_back("fight_stop");
  W->stops.push_back(t);
}
void FakeFrameLine(const FrameLine& l) {
  W->calls.push_back("frame_line");
  W->frame_lines.push_back(l);
  if (W->on_frame_line) W->on_frame_line();
}
void FakeLog(int level, const char* text) {
  W->lines.push_back(std::to_string(level) + " " + text);
}
void FakeRoutingOff() { W->calls.push_back("routing_off"); }
void FakeDisable() {
  W->calls.push_back("disable");
  if (W->disable_waits_for_cut && W->cut_held) {
    W->disable_pending = true;
    return;
  }
  W->enabled = false;
}
void FakeTerminate(uint32_t code) {
  W->calls.push_back("terminate(" + std::to_string(code) + ")");
  W->terminated = int(code);
}

DriverOps Ops() {
  DriverOps o{};
  o.enabled = &FakeEnabled;
  o.start = &FakeStart;
  o.stop = &FakeStop;
  o.boundary = &FakeBoundary;
  o.can_load = &FakeCanLoad;
  o.load = &FakeLoad;
  o.mark_not_loadable = &FakeMark;
  o.cut_begin = &FakeCutBegin;
  o.cut_end = &FakeCutEnd;
  o.drain_gpu = &FakeDrain;
  o.frame_log = &FakeFrameLog;
  o.park_others = &FakePark;
  o.caller_id = &FakeCaller;
  o.save_fibers = &FakeSaveFibers;
  o.can_load_fibers = &FakeCanLoadFibers;
  o.load_fibers = &FakeLoadFibers;
  o.fiber_records = &FakeRecords;
  o.guest_committed = &FakeCommitted;
  o.read_guest = &FakeRead;
  o.write_guest = &FakeWrite;
  o.write_ctx = &FakeWriteCtx;
  o.copy_nv = &FakeCopyNv;
  o.write_nv = &FakeWriteNv;
  o.cut_published = &FakeCutPublished;
  o.take_changed = &FakeTakeChanged;
  o.peek_changed = &FakePeekChanged;
  o.now_us = &FakeNow;
  o.sleep_1ms = &FakeSleep;
  o.fight_start = &FakeFightStart;
  o.frame_sealed = &FakeFrameSealed;
  o.fight_stop = &FakeFightStop;
  o.frame_line = &FakeFrameLine;
  o.log = &FakeLog;
  o.heap_routing_off = &FakeRoutingOff;
  o.disable = &FakeDisable;
  o.terminate = &FakeTerminate;
  return o;
}

ThreadRow Row(uint32_t id, uint8_t kind, int site, uint32_t sp, uint32_t lr, uint64_t hash, uint32_t depth = 1) {
  ThreadRow r{};
  r.id = id;
  r.start = 0x82000000u + id;
  r.depth = depth;
  r.site = site;
  r.sp = sp;
  r.lr = lr;
  r.kind = kind;
  r.kthread = 0;
  r.ctx_hash = hash;
  return r;
}

// A test's fixture: the world, the context and the driver; the world's state set from a "version" v (each frame's
// distinct bytes): ctx bytes, record bytes and the one flow's stack carry v.
struct Fixture {
  World w;
  FakeCtx ctx{};
  Driver* d = nullptr;
  explicit Fixture(DriverConfig c = DriverConfig{}) {
    // T15g fix 1 F1: one process-wide flag is shared by every row of this binary; a row that sets it clears it.
    Check("fixture: the window-changed flag is clear at the row's start", !doa4::rb::PeekWindowChanged());
    W = &w;
    w.registry = {kRecA, kRecB};
    w.census = {Row(kCaller, 1, -1, 0, 0, 0, 0), Row(11, 1, 1, 0x7000, 0x82100000u, 0x1111),
                Row(12, 2, 4, 0x7100, 0x82100010u, 0x2222), Row(13, 3, -1, 0, 0, 0, 0)};
    SetVersion(0);
    d = new Driver(Ops(), c);
    D = d;
  }
  ~Fixture() {
    delete d;
    W = nullptr;
    D = nullptr;
  }
  void SetVersion(uint8_t v) {
    for (size_t i = 0; i < sizeof ctx.b; ++i) ctx.b[i] = uint8_t(v + i);
    for (uint32_t r : w.registry) w.mem[r] = std::vector<uint8_t>(doa4::rb::kFiberRecordBytes, uint8_t(v ^ (r >> 8)));
    w.live.flows.clear();
    FiberSnapshot::Flow f;
    f.serial = 100 + v;
    f.rsp = 0x1000 + v;
    f.stack.assign(32, v);
    w.live.flows.push_back(f);
  }
  void Cut(bool fight, int64_t np = -1) { d->Cut(&ctx, sizeof ctx, fight, np); }
  // n fight frames, each with its own version (frame k gets version k of the run's own count).
  void Fights(int n) {
    for (int i = 0; i < n; ++i) {
      SetVersion(uint8_t(d->Open() + 1));
      Cut(true);
    }
  }
};

size_t Pos(const std::vector<std::string>& calls, const std::string& name, size_t from = 0) {
  for (size_t i = from; i < calls.size(); ++i) {
    if (calls[i] == name) return i;
  }
  return SIZE_MAX;
}
size_t CountOf(const std::vector<std::string>& calls, const std::string& name) {
  return size_t(std::count(calls.begin(), calls.end(), name));
}
bool HasLine(const std::string& part) {
  for (const std::string& l : W->lines) {
    if (l.find(part) != std::string::npos) return true;
  }
  return false;
}
std::vector<std::string> After(size_t pos) {
  if (pos == SIZE_MAX || pos + 1 > W->calls.size()) return {};
  return std::vector<std::string>(W->calls.begin() + std::ptrdiff_t(pos) + 1, W->calls.end());
}

bool SameFibers(const FiberSnapshot& a, const FiberSnapshot& b) {
  if (a.flows.size() != b.flows.size()) return false;
  for (size_t i = 0; i < a.flows.size(); ++i) {
    if (a.flows[i].serial != b.flows[i].serial || a.flows[i].rsp != b.flows[i].rsp || a.flows[i].stack != b.flows[i].stack)
      return false;
  }
  return true;
}
bool SameRows(const HostBlock& a, const HostBlock& b) {
  if (a.rows.size() != b.rows.size()) return false;
  for (size_t i = 0; i < a.rows.size(); ++i) {
    const auto &x = a.rows[i], &y = b.rows[i];
    if (x.id != y.id || x.site != y.site || x.sp != y.sp || x.lr != y.lr || x.ctx_hash != y.ctx_hash) return false;
  }
  return true;
}
bool SameBlock(const HostBlock& a, const HostBlock& b) {
  return a.filled && b.filled && a.ctx == b.ctx && a.records == b.records && a.record_bytes == b.record_bytes &&
         SameFibers(a.fibers, b.fibers) && SameRows(a, b);
}
bool WorldIs(const Fixture& f, const HostBlock& b) {
  std::vector<uint8_t> ctx(f.ctx.b, f.ctx.b + sizeof f.ctx.b);
  if (ctx != b.ctx || !SameFibers(f.w.live, b.fibers)) return false;
  for (size_t i = 0; i < b.records.size(); ++i) {
    auto it = f.w.mem.find(b.records[i]);
    if (it == f.w.mem.end()) return false;
    if (!std::equal(it->second.begin(), it->second.end(),
                    b.record_bytes.begin() + std::ptrdiff_t(i * doa4::rb::kFiberRecordBytes)))
      return false;
  }
  return true;
}
// The last call, or "" (no call).
std::string LastCall() { return W->calls.empty() ? std::string() : W->calls.back(); }
// The last frame line, or an empty one (a line with n 0, which no check accepts).
FrameLine LastLine() { return W->frame_lines.empty() ? FrameLine{} : W->frame_lines.back(); }
// A copy of a block, or an empty one (never a null dereference: T1.7).
HostBlock Copy(const HostBlock* b) { return b != nullptr ? *b : HostBlock{}; }
std::vector<uint32_t> KeptLog() { return std::vector<uint32_t>(W->kept.begin(), W->kept.end()); }

// Runs `fn` inside the next fight cut, after Boundary and the marks (the frame line is called there).
RbLoad LoadInsideNextCut(Fixture& f, uint32_t frame, bool fight = true) {
  RbLoad r = RbLoad::kNotAtCut;
  bool ran = false;
  f.w.on_frame_line = [&] {
    if (ran) return;
    ran = true;
    r = D->LoadFrame(frame);
  };
  f.Cut(fight);
  f.w.on_frame_line = nullptr;
  Check("fixture: the load ran inside the cut", ran);
  return r;
}

// =====================================================================================================================
void TestRing() {
  Group("(a) the ring keeps window blocks; it drops the oldest with the log, all at Stop");
  Fixture f;
  f.Fights(15);
  Check("(a) 15 fight frames: the ring holds 10 blocks", f.d->RingSize() == 10);
  std::vector<uint32_t> want;
  for (uint32_t k = 6; k <= 15; ++k) want.push_back(k);
  Check("(a) the ring's frames are 6-15 and the log's kept frames are the same", f.d->RingFrames() == want && KeptLog() == want);
  Check("(a) frame 5's block dropped with the log's frame 5", f.d->BlockOf(5) == nullptr && f.d->BlockOf(6) != nullptr);
  Check("(a) open frame 15", f.d->Open() == 15 && f.w.open == 15);
  f.Cut(false);
  Check("(a) Stop: the ring is empty, the log stopped", f.d->RingSize() == 0 && !f.w.started && !f.d->Started());
}

// ---- (b) LoadFrame's refusals ---------------------------------------------------------------------------------------
// Every later refusal's condition is set too, so a check out of order shows.
void SetLaterRefusals(Fixture& f) {
  f.w.can_load_fibers = false;
  f.w.drain = GpuDrain::kTimeout;
  f.w.has_forced_load = true;
  f.w.forced_load = LoadResult::kNoMemory;
}

void TestRefusals() {
  Group("(b) LoadFrame refusals in order");
  {
    Fixture f;
    f.Fights(5);
    f.w.calls.clear();
    Check("(b) kNotAtCut: called outside any cut", f.d->LoadFrame(3) == RbLoad::kNotAtCut && f.w.calls.empty());
  }
  {
    Fixture f;
    f.Fights(5);
    SetLaterRefusals(f);
    f.w.census[1].sp += 4;  // sites differ too
    f.w.enabled = true;
    f.w.on_frame_line = [&] { f.w.enabled = false; };  // Enabled() false at the load (the cut itself has passed)
    RbLoad r = RbLoad::kOk;
    bool ran = false;
    f.w.on_frame_line = [&] {
      if (ran) return;
      ran = true;
      f.w.enabled = false;
      r = D->LoadFrame(3);
      f.w.enabled = true;
    };
    f.w.calls.clear();
    f.Cut(true);
    Check("(b) kNotLoadable: Enabled() false (sites, fibers, GPU and Load would refuse too)",
          ran && r == RbLoad::kNotLoadable && Pos(f.w.calls, "drain(100)") == SIZE_MAX &&
              Pos(f.w.calls, "can_load_fibers") == SIZE_MAX);
  }
  {
    Fixture f;
    f.Fights(5);
    SetLaterRefusals(f);
    f.w.census[1].sp += 4;
    f.w.calls.clear();
    const RbLoad r = LoadInsideNextCut(f, 99);
    Check("(b) kNotLoadable: CanLoad false (frame 99 not kept)", r == RbLoad::kNotLoadable &&
                                                                    Pos(f.w.calls, "can_load(99)") != SIZE_MAX &&
                                                                    Pos(f.w.calls, "can_load_fibers") == SIZE_MAX);
  }
  {
    Fixture f;
    f.Fights(12);
    SetLaterRefusals(f);
    f.w.census[1].sp += 4;
    f.w.force_can_load = true;  // the log says yes; the ring has no block for frame 1
    const RbLoad r = LoadInsideNextCut(f, 1);
    Check("(b) kNotLoadable: no host block for F (CanLoad forced true)", r == RbLoad::kNotLoadable &&
                                                                            Pos(f.w.calls, "can_load_fibers") == SIZE_MAX);
  }
  {
    Fixture f;
    f.Fights(5);
    SetLaterRefusals(f);
    f.w.census[1].sp += 4;  // thread 11 sits at another sp now
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 3);
    Check("(b) kSitesDiffer: a saved row's sp differs (fibers, GPU and Load would refuse too)",
          r == RbLoad::kSitesDiffer && Pos(f.w.calls, "can_load_fibers") == SIZE_MAX &&
              Pos(f.w.calls, "drain(100)") == SIZE_MAX);
    Check("(b) kSitesDiffer: the first difference is logged with its id and field", HasLine("id=11") && HasLine("sp"));
  }
  const char* fields[] = {"site", "lr", "ctx_hash", "gone"};
  for (int k = 0; k < 4; ++k) {
    Fixture f;
    f.Fights(5);
    SetLaterRefusals(f);
    if (k == 0) f.w.census[2].site = 5;
    if (k == 1) f.w.census[2].lr += 8;
    if (k == 2) f.w.census[2].ctx_hash ^= 1;
    if (k == 3) f.w.census.erase(f.w.census.begin() + 2);  // thread 12 no longer listed
    const RbLoad r = LoadInsideNextCut(f, 3);
    const std::string what = std::string("(b) kSitesDiffer: thread 12's ") + fields[k] + " differs";
    Check(what.c_str(), r == RbLoad::kSitesDiffer);
  }
  {
    Fixture f;
    f.Fights(5);
    f.w.census[3].sp = 0x9999;  // the kind 3 row moves: never compared
    f.w.census[0].sp = 0x8888;  // the caller's own row: skipped
    const RbLoad r = LoadInsideNextCut(f, 3);
    Check("(b) a kind 3 row and the caller's row that changed do not refuse (kOk)", r == RbLoad::kOk);
  }
  {
    Fixture f;
    f.Fights(5);
    SetLaterRefusals(f);
    const RbLoad r = LoadInsideNextCut(f, 3);
    Check("(b) kFiberRunning: CanLoadFibers false (GPU and Load would refuse too)",
          r == RbLoad::kFiberRunning && Pos(f.w.calls, "drain(100)") == SIZE_MAX && Pos(f.w.calls, "load(3)") == SIZE_MAX);
  }
  {
    Fixture f;
    f.Fights(5);
    SetLaterRefusals(f);
    f.w.can_load_fibers = true;
    const RbLoad r = LoadInsideNextCut(f, 3);
    Check("(b) kGpuBusy: DrainGpu(100) timed out (Load would refuse too)",
          r == RbLoad::kGpuBusy && Pos(f.w.calls, "drain(100)") != SIZE_MAX && Pos(f.w.calls, "load(3)") == SIZE_MAX);
  }
  struct LoadMap {
    LoadResult in;
    RbLoad out;
    const char* name;
  } maps[] = {{LoadResult::kNotStarted, RbLoad::kNotLoadable, "(b) Load kNotStarted -> kNotLoadable"},
              {LoadResult::kProtectOnRelease, RbLoad::kProtectOnRelease, "(b) Load kProtectOnRelease -> kProtectOnRelease"},
              {LoadResult::kNotLoadable, RbLoad::kNotLoadable, "(b) Load kNotLoadable -> kNotLoadable"},
              {LoadResult::kNoMemory, RbLoad::kNoMemory, "(b) Load kNoMemory -> kNoMemory"}};
  for (const LoadMap& m : maps) {
    Fixture f;
    f.Fights(5);
    f.w.has_forced_load = true;
    f.w.forced_load = m.in;
    const RbLoad r = LoadInsideNextCut(f, 3);
    Check(m.name, r == m.out && Pos(f.w.calls, "load(3)") != SIZE_MAX && Pos(f.w.calls, "load_fibers") == SIZE_MAX &&
                      Pos(f.w.calls, "write_ctx") == SIZE_MAX && f.w.terminated < 0);
  }
  {
    Fixture f;
    f.Fights(5);
    f.w.drain = GpuDrain::kNoGpu;  // Enabled() true: nothing in flight, the load goes on, counted
    const RbLoad r = LoadInsideNextCut(f, 3);
    Check("(b) DrainGpu kNoGpu with Enabled() true: kOk, counted",
          r == RbLoad::kOk && f.d->Totals().gpu_none.load() == 1 && f.d->Fight().gpu_none == 1);
  }
  {
    Fixture f;
    f.Fights(5);
    RbLoad r = RbLoad::kOk;
    bool ran = false;
    f.w.on_frame_line = [&] {
      if (ran) return;
      ran = true;
      const uint32_t saved = f.w.census[0].id;
      (void)saved;
      r = D->LoadFrame(3);
    };
    // the cut's thread is kCaller; a load from another thread inside the cut is refused: the fake caller id is fixed,
    // so this is shown by a load made after the cut ended (the at-cut window closed at CutEnd).
    f.Cut(true);
    Check("(b) kNotAtCut: after the cut ended", ran && f.d->LoadFrame(3) == RbLoad::kNotAtCut);
  }
}

// ---- (c) kOk ----------------------------------------------------------------------------------------------------------
void TestOk() {
  Group("(c) kOk: DrainGpu, Load, LoadFibers, the records, the context");
  Fixture f;
  f.Fights(5);
  HostBlock b3 = Copy(f.d->BlockOf(3));
  f.w.calls.clear();
  f.SetVersion(77);  // the world moved on
  const RbLoad r = LoadInsideNextCut(f, 3);
  const auto& c = f.w.calls;
  const size_t drain = Pos(c, "drain(100)"), load = Pos(c, "load(3)"), fib = Pos(c, "load_fibers");
  char ra[48], rb[48];
  std::snprintf(ra, sizeof ra, "write_guest(%08X)", kRecA);
  std::snprintf(rb, sizeof rb, "write_guest(%08X)", kRecB);
  const size_t wa = Pos(c, ra), wb = Pos(c, rb), wc = Pos(c, "write_ctx");
  Check("(c) kOk", r == RbLoad::kOk);
  Check("(c) order: DrainGpu < Load < LoadFibers < records < context",
        drain != SIZE_MAX && drain < load && load < fib && fib < wa && fib < wb && wa < wc && wb < wc && wc != SIZE_MAX);
  Check("(c) CanLoadFibers before DrainGpu", Pos(c, "can_load_fibers") < drain);
  Check("(c) the world is frame 3's: context, flows, record bytes", WorldIs(f, b3));
  Check("(c) the cut ends with CutEnd after the load", Pos(c, "cut_end") > wc && LastCall() == "cut_end");
  Check("(c) counted: one kOk load", f.d->Totals().loads[0].load() == 1);
}

// ---- (d) fights ---------------------------------------------------------------------------------------------------------
void TestFights() {
  Group("(d) a fight that ends and a new one: Stop then Start, no load across");
  Fixture f;
  f.Fights(6);
  f.w.calls.clear();
  f.Cut(false);
  f.Fights(2);
  const auto& c = f.w.calls;
  Check("(d) Stop, then Start(10) at the new fight", Pos(c, "stop") != SIZE_MAX && Pos(c, "start(10)") > Pos(c, "stop"));
  Check("(d) the new fight's first frame is 1", Pos(c, "boundary(1)") > Pos(c, "start(10)") && f.d->Open() == 2);
  Check("(d) one list stop with the fight's numbers", f.w.stops.size() == 1 && f.w.stops[0].boundaries == 6 &&
                                                          f.w.stops[0].last == 6 && f.w.stops[0].kept == 6 &&
                                                          f.w.stops[0].kept_first == 1 && f.w.stops[0].kept_last == 6);
  Check("(d) the kept frames' pages read before Stop (sum 10+..+60 = 210, max 60)",
        f.w.stops.size() == 1 && f.w.stops[0].pages_sum == 210 && f.w.stops[0].pages_max == 60);
  const RbLoad r = LoadInsideNextCut(f, 5);  // the old fight's frame 5 (the new fight is at 3)
  Check("(d) a load of the old fight's frame 5 is refused (not kept)", r == RbLoad::kNotLoadable);
  Check("(d) fight_start at each Start", CountOf(f.w.calls, "fight_start") == 1);
}

// ---- (e) the cut's order ----------------------------------------------------------------------------------------------
void TestCutOrder() {
  Group("(e) the cut's order");
  {
    Fixture f;
    f.Fights(2);
    f.w.cut_begin_refuses = true;
    f.w.calls.clear();
    f.Cut(true);
    Check("(e) CutBegin false: no ParkOthers, no Boundary, no CutEnd", f.w.calls == std::vector<std::string>{"cut_begin"});
    Check("(e) CutBegin false: counted", f.d->Totals().cuts_refused.load() == 1 && f.d->Open() == 2);
    f.w.cut_begin_refuses = false;
    f.w.calls.clear();
    f.Cut(true);
    Check("(e) the next cut goes on at open + 1", Pos(f.w.calls, "boundary(3)") != SIZE_MAX);
  }
  {
    Fixture f;
    f.Fights(2);
    f.w.cut_begin_refuses = true;
    f.w.calls.clear();
    f.Cut(false);
    Check("(e) CutBegin false on the stop path: no Stop, no CutEnd", f.w.calls == std::vector<std::string>{"cut_begin"});
  }
  {
    Fixture f;
    f.Fights(3);
    f.w.calls.clear();
    f.Cut(false);
    const auto& c = f.w.calls;
    Check("(e) Stop only after ParkOthers: cut_begin, park, (frame_log), stop, fight_stop, cut_end",
          Pos(c, "cut_begin") == 0 && Pos(c, "park") == 1 && Pos(c, "stop") > Pos(c, "park") &&
              Pos(c, "fight_stop") > Pos(c, "stop") && Pos(c, "fight_stop") != SIZE_MAX && LastCall() == "cut_end");
    Check("(e) no Boundary on the stop path (of any frame)",
          std::none_of(c.begin(), c.end(), [](const std::string& s) { return s.rfind("boundary(", 0) == 0; }));
  }
  {
    Fixture f;
    f.Fights(3);
    f.w.park = Park::kTimeout;
    f.w.calls.clear();
    f.Cut(false);
    Check("(e) stop path not parked: no Stop, CutEnd, stop_deferred counted",
          Pos(f.w.calls, "stop") == SIZE_MAX && LastCall() == "cut_end" && f.d->Totals().stop_deferred.load() == 1 &&
              f.d->Started());
    f.w.park = Park::kParked;
    f.w.calls.clear();
    // T15 fix 1 F1 (a) (ledger R220): the retry is made at every 30th non-fight cut, not at the next one (this row's
    // older form, "the next cut, parked: Stop", described the retry at every cut).
    for (int i = 1; i < 30; ++i) f.Cut(false);
    Check("(e) F1 (a): the 29 cuts after a deferred Stop make no call (no CutBegin, no ParkOthers), counted",
          f.w.calls.empty() && f.d->Totals().stop_retry_skipped.load() == 29 && f.d->Started() && f.d->StopPending());
    f.Cut(false);
    Check("(e) the 30th cut, parked: Stop", Pos(f.w.calls, "stop") != SIZE_MAX && !f.d->Started() && !f.d->StopPending());
  }
  {
    Fixture f;
    f.w.calls.clear();
    f.Cut(false);
    Check("(e) outside fights with the log stopped: no call at all", f.w.calls.empty());
  }
  struct Reason {
    const char* name;
    uint32_t reason;
  } reasons[] = {{"(e) not parked: Boundary(3) then mark(3,1)", 1},
                 {"(e) unlisted: Boundary(3) then mark(3,2)", 2},
                 {"(e) fiber premise: Boundary(3) then mark(3,3)", 3},
                 {"(e) save failed: Boundary(3) then mark(3,4)", 4}};
  for (const Reason& x : reasons) {
    Fixture f;
    f.Fights(2);
    if (x.reason == 1) f.w.park = Park::kTimeout;
    if (x.reason == 2) f.w.park = Park::kUnlisted;
    if (x.reason == 3) f.w.premise = false;
    if (x.reason == 4) f.w.read_ok = false;
    f.w.calls.clear();
    f.Cut(true);
    const std::string mark = "mark(3," + std::to_string(x.reason) + ")";
    const size_t m = Pos(f.w.calls, mark), b = Pos(f.w.calls, "boundary(3)");
    Check(x.name, b != SIZE_MAX && m != SIZE_MAX && b < m && Pos(f.w.calls, "cut_end") > m);
    Check("(e) exactly one mark, counted by reason",
          CountOf(f.w.calls, mark) == 1 && f.d->Totals().not_loadable[x.reason].load() == 1 &&
              LastLine().reason == x.reason);
    f.w.park = Park::kParked;
    f.w.premise = true;
    f.w.read_ok = true;
    const RbLoad r = LoadInsideNextCut(f, 3);
    Check("(e) the marked frame is refused kNotLoadable", r == RbLoad::kNotLoadable);
  }
  {
    Fixture f;
    f.Fights(2);
    f.w.calls.clear();
    f.Cut(true);
    Check("(e) a clean frame: no mark", Pos(f.w.calls, "mark(3,1)") == SIZE_MAX && !f.w.frame_lines.empty() && LastLine().reason == 0);
  }
}

// ---- (f) M2 / M10 ---------------------------------------------------------------------------------------------------------
void TestFatal() {
  Group("(f) Enabled() false or LoadFibers false after Load: exit 71, nothing after");
  for (int step = 0; step < 3; ++step) {
    Fixture f;
    f.Fights(5);
    if (step == 0) f.w.on_load = [&] { f.w.enabled = false; };          // Disable ran during Load
    if (step == 1) f.w.on_load_fibers = [&] { f.w.enabled = false; };   // during LoadFibers
    if (step == 2) f.w.on_write_guest = [&] { f.w.enabled = false; };   // during the records
    f.w.lines.clear();
    LoadInsideNextCut(f, 3);
    const size_t t = Pos(f.w.calls, "terminate(71)");
    const std::string what = std::string("(f) Enabled() false after ") +
                             (step == 0 ? "Load" : step == 1 ? "LoadFibers" : "a record write") +
                             ": terminate(71) and no call after it";
    Check(what.c_str(), t != SIZE_MAX && After(t).empty() && f.w.terminated == 71);
    Check("(f) the line '[rb] disabled during a load' (error)", HasLine("2 [rb] disabled during a load"));
    if (step == 0) Check("(f) step 0: no LoadFibers, no record, no context written", Pos(f.w.calls, "load_fibers") == SIZE_MAX &&
                                                                                        Pos(f.w.calls, "write_ctx") == SIZE_MAX);
    if (step == 2) Check("(f) step 2: no context written", Pos(f.w.calls, "write_ctx") == SIZE_MAX);
    f.w.calls.clear();
    f.Cut(true);
    Check("(f) a dead driver makes no later call", f.w.calls.empty() && f.d->Dead());
  }
  {
    Fixture f;
    f.Fights(5);
    f.w.load_fibers_ok = false;
    LoadInsideNextCut(f, 3);
    const size_t t = Pos(f.w.calls, "terminate(71)");
    Check("(f) LoadFibers false after Load: terminate(71), no record or context written, nothing after",
          t != SIZE_MAX && After(t).empty() && Pos(f.w.calls, "write_ctx") == SIZE_MAX);
  }
}

// ---- (g) closing -------------------------------------------------------------------------------------------------------------
void TestClosing() {
  Group("(g) the closing flag at each safe point; the close sequence");
  {
    Fixture f;
    f.Fights(3);
    f.w.calls.clear();
    f.d->Close();
    const auto& c = f.w.calls;
    Check("(g) Close with no cut held: routing_off then disable, nothing else",
          c == std::vector<std::string>({"routing_off", "disable"}));
    Check("(g) no 'still in its cut' line; the totals line printed", !HasLine("still in its cut") && HasLine("[rb] totals"));
    f.w.calls.clear();
    f.d->Close();
    Check("(g) a second Close does nothing", f.w.calls.empty());
    f.w.enabled = true;
    f.Cut(true);
    f.Cut(false);
    Check("(g) after Close the cut does nothing (before CutBegin), counted",
          f.w.calls.empty() && f.d->Totals().cuts_after_close.load() == 2);
  }
  {
    Fixture f;
    f.Fights(5);
    size_t lines_before = 0;
    f.w.on_can_load_fibers = [&] {
      lines_before = f.w.lines.size();
      D->Close();  // Close on "another thread" while the cut runs: its wait times out (the cut is held)
    };
    f.w.calls.clear();
    const RbLoad r = LoadInsideNextCut(f, 3);
    const auto& c = f.w.calls;
    const size_t dis = Pos(c, "disable");
    Check("(g) closing before DrainGpu: no drain, no Load", Pos(c, "drain(100)") == SIZE_MAX && Pos(c, "load(3)") == SIZE_MAX);
    Check("(g) the cut ends with CutEnd and no later call", dis != SIZE_MAX && After(dis) == std::vector<std::string>{"cut_end"});
    Check("(g) Close's wait timed out: '[rb] close: driver still in its cut', after 500 ms by the clock",
          HasLine("[rb] close: driver still in its cut") && lines_before < f.w.lines.size());
    Check("(g) the refused load says it was not at the cut", r == RbLoad::kNotAtCut);
  }
  {
    Fixture f;
    f.Fights(5);
    f.w.on_drain = [&] { D->Close(); };
    f.w.calls.clear();
    LoadInsideNextCut(f, 3);
    const auto& c = f.w.calls;
    const size_t dis = Pos(c, "disable");
    Check("(g) closing before Load: no Load", Pos(c, "load(3)") == SIZE_MAX);
    Check("(g) ... the cut ends with CutEnd and no later call", dis != SIZE_MAX && After(dis) == std::vector<std::string>{"cut_end"});
  }
  {
    Fixture f;
    f.Fights(5);
    f.w.on_cut_begin = [&] { D->Close(); };  // Close lands after the closing test before CutBegin (the race's far side)
    f.w.calls.clear();
    f.Cut(true);
    const auto& c = f.w.calls;
    // The SDK's CutBegin re-tests the switch after its step and refuses once Disable ran (savestate.h:774); the fake
    // refuses too: then no ParkOthers, no CutEnd (R193), nothing after Close's two calls.
    Check("(g) a Close during CutBegin: CutBegin refused, no CutEnd, nothing after Disable",
          c == std::vector<std::string>({"cut_begin", "routing_off", "disable"}) && !f.d->InCut());
  }
  {
    Fixture f;
    f.Fights(3);
    f.w.calls.clear();
    f.w.lines.clear();
    f.d->Close();
    Check("(g) the totals line comes before routing off and Disable (log first, then calls)",
          HasLine("[rb] totals") && f.w.calls == std::vector<std::string>({"routing_off", "disable"}));
    Check("(g) the totals line reads boundaries=3", HasLine("boundaries=3"));
  }
}

// ---- (h) M11: three hops ---------------------------------------------------------------------------------------------------
void TestThreeHops() {
  Group("(h) save, load, save: an equal host block; load F twice; a record added after F");
  Fixture f;
  f.Fights(5);
  const HostBlock b3 = Copy(f.d->BlockOf(3));
  f.SetVersion(200);
  Check("(h) hop 1: load 3 at frame 6's cut", LoadInsideNextCut(f, 3) == RbLoad::kOk && f.d->Open() == 3);
  Check("(h) the ring keeps the log's frames after the load (1-3)",
        f.d->RingFrames() == std::vector<uint32_t>({1, 2, 3}) && KeptLog() == std::vector<uint32_t>({1, 2, 3}));
  f.w.calls.clear();
  f.Cut(true);  // hop 2: save, with the world as the load left it
  Check("(h) the next cut passes F + 1 = 4", Pos(f.w.calls, "boundary(4)") != SIZE_MAX && f.d->Open() == 4);
  const HostBlock* b4 = f.d->BlockOf(4);
  Check("(h) hop 2's block equals frame 3's block", b4 != nullptr && SameBlock(*b4, b3));
  f.SetVersion(201);
  Check("(h) hop 3: load 3 again", LoadInsideNextCut(f, 3) == RbLoad::kOk && WorldIs(f, b3) && f.d->Open() == 3);
  f.w.calls.clear();
  f.Cut(true);
  Check("(h) the next frame is 4 again", Pos(f.w.calls, "boundary(4)") != SIZE_MAX);

  Fixture g;
  g.Fights(3);  // frames 1-3 with records A, B
  const HostBlock c3 = Copy(g.d->BlockOf(3));
  g.w.registry.push_back(kRecC);  // a fiber made after frame 3 (the registry never erases)
  g.SetVersion(9);
  g.Cut(true);  // frame 4 saves A, B, C
  Check("(h) frame 4's block holds the new record", g.d->BlockOf(4) != nullptr && g.d->BlockOf(4)->records.size() == 3);
  const std::vector<uint8_t> c_bytes = g.w.mem[kRecC];
  g.SetVersion(10);
  const std::vector<uint8_t> c_now = g.w.mem[kRecC];
  Check("(h) load 3 (frame 5's cut): kOk", LoadInsideNextCut(g, 3) == RbLoad::kOk);
  char rc[48];
  std::snprintf(rc, sizeof rc, "write_guest(%08X)", kRecC);
  Check("(h) only frame 3's records are written back (C, made after F, is not)",
        Pos(g.w.calls, rc) == SIZE_MAX && g.w.mem[kRecC] == c_now && WorldIs(g, c3));
  g.Cut(true);
  Check("(h) the next save copies C as memory holds it", g.d->BlockOf(4) != nullptr && g.d->BlockOf(4)->records.size() == 3);
  (void)c_bytes;
}

// ---- (i) the smoke ----------------------------------------------------------------------------------------------------------
void TestSmoke() {
  Group("(i) DOA4_RB_LOAD_SMOKE: the 300th, 600th and 900th savestate");
  {
    DriverConfig c;
    c.load_smoke = true;
    Fixture f(c);
    f.Fights(299);
    Check("(i) no load before the 300th Boundary", CountOf(f.w.calls, "load(297)") == 0 && f.d->Totals().loads[0].load() == 0);
    f.Fights(1);
    Check("(i) at the 300th: LoadFrame(298) right after Boundary(300), logged",
          Pos(f.w.calls, "load(298)") > Pos(f.w.calls, "boundary(300)") && HasLine("[rb] smoke load 298 -> kOk") &&
              f.d->Open() == 298);
    f.Fights(1);
    Check("(i) the next frame is 299; the Boundary count goes on (301)", Pos(f.w.calls, "boundary(299)") != SIZE_MAX &&
                                                                             f.d->SmokeBoundaries() == 301);
    f.Fights(600);
    Check("(i) three smoke loads in all, none more", f.d->Totals().loads[0].load() == 3 && f.d->SmokeBoundaries() == 901);
  }
  {
    DriverConfig c;
    c.load_smoke = true;
    Fixture f(c);
    f.Fights(299);
    f.Cut(false);  // the fight ends at 299 Boundaries
    f.w.calls.clear();
    f.Fights(1);   // the 300th Boundary is frame 1 of the new fight: fewer than 3 kept
    Check("(i) the 300th at frame 1 of a fight: no load yet (none tried)", Pos(f.w.calls, "load(1)") == SIZE_MAX &&
                                                                              f.d->Totals().loads[0].load() == 0 &&
                                                                              !HasLine("smoke load"));
    f.Fights(1);
    Check("(i) not at frame 2 either (none tried)", f.d->Totals().loads[0].load() == 0 && !HasLine("smoke load"));
    f.Fights(1);
    Check("(i) at frame 3 (3 kept): LoadFrame(1)", Pos(f.w.calls, "load(1)") != SIZE_MAX && f.d->Totals().loads[0].load() == 1);
  }
  {
    Fixture f;
    f.Fights(320);
    Check("(i) off by default: no load", f.d->Totals().loads[0].load() == 0 && !HasLine("smoke"));
  }
}

// ---- (j) the block, the line, the map, the switch -------------------------------------------------------------------------
void TestBlockAndLine() {
  Group("(j) the host block, the frame line, the np map, the off switch");
  {
    Fixture f;
    f.SetVersion(1);
    f.Cut(true, 1234);
    const HostBlock* b = f.d->BlockOf(1);
    Check("(j) frame 1's block: filled, np frame 1234", b != nullptr && b->filled && b->np_frame == 1234);
    Check("(j) rows: kind 1 and 2 only, the caller's skipped (ids 11, 12)",
          b != nullptr && b->rows.size() == 2 && b->rows[0].id == 11 && b->rows[1].id == 12 && b->rows[0].sp == 0x7000 &&
              b->rows[1].ctx_hash == 0x2222);
    Check("(j) the context's bytes", b != nullptr && b->ctx.size() == sizeof(FakeCtx) && b->ctx[5] == 6);
    Check("(j) two records of 2640 bytes", b != nullptr && b->records.size() == 2 && b->record_bytes.size() == 2 * 2640);
    Check("(j) the flows' snapshot", b != nullptr && b->fibers.flows.size() == 1 && b->fibers.flows[0].serial == 101);
    Check("(j) bytes = context + stacks + records", b != nullptr && b->Bytes() == sizeof(FakeCtx) + 32 + 2 * 2640);
    Check("(j) the np map: 1234 -> 1, 99 -> none", f.d->SaveOfNpFrame(1234) == 1 && f.d->SaveOfNpFrame(99) == 0);
  }
  {
    Fixture f;
    f.Fights(4);
    f.w.park_us = 250;
    f.w.calls.clear();
    f.Cut(true, 77);
    const FrameLine l = LastLine();
    Check("(j) the frame line of n = 5: sealed 4, its pages and detector counts, park and Boundary time",
          l.n == 5 && l.np_frame == 77 && l.sealed == 4 && l.log.pages == 40 && l.log.det_count == 5 &&
              l.log.det_site[1] == 3 && l.log.det_site[6] == 2 && l.park_us == 250 && l.boundary_us == 3);
    Check("(j) the frame line's bytes", l.ctx_bytes == sizeof(FakeCtx) && l.stack_bytes == 32 && l.record_bytes == 2 * 2640);
    Check("(j) the first frame after Start seals none", !f.w.frame_lines.empty() && f.w.frame_lines.front().sealed == 0);
    Check("(j) one frame line per fight frame", f.w.frame_lines.size() == 5);
    f.Cut(false);
    Check("(j) the stop totals: park wait max 250, one waited cut, det 5, kind3 2, Boundary max 3",
          f.w.stops.size() == 1 && f.w.stops[0].park_us_max == 250 && f.w.stops[0].park_waited == 1 &&
              f.w.stops[0].det_count == 5 && f.w.stops[0].det_site[1] == 3 && f.w.stops[0].kind3_miss == 2 &&
              f.w.stops[0].boundary_us_max == 3);
  }
  {
    Fixture f;
    f.w.registry.clear();
    for (uint32_t i = 0; i < 300; ++i) {
      const uint32_t a = 0x50000000u + i * 0x1000u;
      f.w.registry.push_back(a);
    }
    f.SetVersion(1);
    f.Cut(true);
    const HostBlock* b = f.d->BlockOf(1);
    Check("(j) 300 records (more than the first read's room): all copied", b != nullptr && b->filled && b->records.size() == 300);
  }
  {
    DriverConfig c;
    c.on = false;
    Fixture f(c);
    f.Cut(true);
    f.Cut(false);
    Check("(j) DOA4_RB_DRIVER=0: the cut makes no call", f.w.calls.empty());
  }
}

// ---- (k) the R216 additions -----------------------------------------------------------------------------------------------
void TestR216() {
  Group("(k) R216: threads both ways, kNoGpu with the switch off, the smoke while closing, uncommitted records");
  {
    Fixture f;
    f.Fights(5);
    SetLaterRefusals(f);
    f.w.census.push_back(Row(14, 1, 1, 0x7200, 0x82100020u, 0x4444));  // a kind 1 thread made after frame 3
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 3);
    Check("(k) a kind 1 thread listed now that frame 3 did not have: kSitesDiffer (fibers, GPU, Load would refuse too)",
          r == RbLoad::kSitesDiffer && Pos(f.w.calls, "can_load_fibers") == SIZE_MAX);
    Check("(k) ... logged with its id as new", HasLine("id=14 new"));
  }
  {
    Fixture f;
    f.Fights(5);
    f.w.census.push_back(Row(15, 2, 4, 0x7300, 0x82100030u, 0x5555));  // a kind 2 thread made after frame 3
    Check("(k) a kind 2 thread listed now that frame 3 did not have: kSitesDiffer", LoadInsideNextCut(f, 3) == RbLoad::kSitesDiffer);
  }
  {
    Fixture f;
    f.Fights(5);
    f.w.census.push_back(Row(16, 3, -1, 0, 0, 0, 0));  // a kind 3 thread made since: never compared
    Check("(k) a kind 3 thread made since frame 3: no refusal (kOk)", LoadInsideNextCut(f, 3) == RbLoad::kOk);
  }
  {
    Fixture f;
    f.Fights(5);
    f.w.drain = GpuDrain::kNoGpu;
    f.w.on_drain = [&] { f.w.enabled = false; };  // Disable ran: DrainGpu answers kNoGpu
    const RbLoad r = LoadInsideNextCut(f, 3);
    Check("(k) DrainGpu kNoGpu with Enabled() false: kNotLoadable, no Load, not counted as gpu_none",
          r == RbLoad::kNotLoadable && Pos(f.w.calls, "load(3)") == SIZE_MAX && f.d->Totals().gpu_none.load() == 0);
  }
  {
    DriverConfig c;
    c.load_smoke = true;
    Fixture f(c);
    f.Fights(299);
    f.w.on_frame_line = [&] { D->Close(); };  // Close (timed out: the cut is held) during the 300th Boundary's cut
    f.w.calls.clear();
    f.w.lines.clear();
    f.Fights(1);
    const size_t dis = Pos(f.w.calls, "disable");
    Check("(k) the smoke due at the 300th is skipped while closing: no Load, no smoke line",
          Pos(f.w.calls, "load(298)") == SIZE_MAX && !HasLine("smoke load") && f.d->Totals().loads[0].load() == 0);
    Check("(k) ... the cut ends with CutEnd and no later call", dis != SIZE_MAX && After(dis) == std::vector<std::string>{"cut_end"});
  }
  {
    Fixture f;
    f.w.registry.push_back(kRecC);
    f.w.uncommitted = {kRecB};  // record B's page given back (its fiber deleted)
    f.SetVersion(1);
    f.w.mem.erase(kRecB);
    f.Cut(true);
    const HostBlock* b = f.d->BlockOf(1);
    Check("(k) a record whose page is not committed: skipped (never read), counted; the block is filled with A and C",
          b != nullptr && b->filled && b->records == std::vector<uint32_t>({kRecA, kRecC}) &&
              b->record_bytes.size() == 2 * 2640 && f.d->Totals().records_skipped.load() == 1 &&
              Pos(f.w.calls, "read_uncommitted") == SIZE_MAX && Pos(f.w.calls, "mark(1,4)") == SIZE_MAX);
    Check("(k) ... C's bytes sit in the second slot", b != nullptr && b->record_bytes.size() == 2 * 2640 &&
                                                          b->record_bytes[2640] == f.w.mem[kRecC][0]);
  }
}

// ---- (l) T15 fix 1 (ledger R220) ---------------------------------------------------------------------------------------
void TestFix1() {
  Group("(l) T15 fix 1: no load crosses a round (F1), the cut's publish order (F2), no closing read in the write-back "
        "(F3), the load's committed check (F4)");
  {
    // F1, the review's P1 shape: 5 fight frames, 2 non-fight cuts not parked, 2 fight frames that park.
    Fixture f;
    f.Fights(5);
    f.w.park = Park::kTimeout;
    f.Cut(false);  // the Stop deferred
    f.Cut(false);  // skipped (F1 (a))
    f.w.park = Park::kParked;
    f.w.calls.clear();
    f.Fights(2);
    const auto& c = f.w.calls;
    Check("(l) F1 (b) parked: the first fight cut of the new round makes Stop then Start(10) then Boundary(1)",
          Pos(c, "stop") != SIZE_MAX && Pos(c, "park") < Pos(c, "stop") && Pos(c, "start(10)") > Pos(c, "stop") &&
              Pos(c, "boundary(1)") > Pos(c, "start(10)"));
    Check("(l) F1 (b) parked: history dropped: n = 1 then 2, the ring and the log hold 1-2, one list stop, fight_start",
          f.d->Open() == 2 && f.d->RingFrames() == std::vector<uint32_t>({1, 2}) &&
              KeptLog() == std::vector<uint32_t>({1, 2}) && f.w.stops.size() == 1 && f.w.stops[0].last == 5 &&
              CountOf(c, "fight_start") == 1 && !f.d->StopPending());
    const RbLoad r = LoadInsideNextCut(f, 4);
    Check("(l) F1 P1: a load of the previous round's frame 4 from the new round is refused (kNotLoadable)",
          r == RbLoad::kNotLoadable && Pos(f.w.calls, "load(4)") == SIZE_MAX);
  }
  {
    // F1 (b) not parked: the frame open across the round change (5) is marked kRoundCrossed after Boundary(6).
    Fixture f;
    f.Fights(5);
    f.w.park = Park::kTimeout;
    f.Cut(false);
    f.Cut(false);
    f.w.calls.clear();
    f.w.lines.clear();
    f.SetVersion(6);
    f.Cut(true);  // still not parked
    const auto& c = f.w.calls;
    const size_t b6 = Pos(c, "boundary(6)"), m5 = Pos(c, "mark(5,5)");
    Check("(l) F1 (b) not parked: no Stop; Boundary(6), then mark(5,5) (kRoundCrossed), then CutEnd",
          Pos(c, "stop") == SIZE_MAX && b6 != SIZE_MAX && m5 != SIZE_MAX && b6 < m5 && Pos(c, "cut_end") > m5 &&
              CountOf(c, "mark(5,5)") == 1);
    Check("(l) F1 (b) not parked: counted (round_crossed 1, not_loadable[5] 1), logged, the pending Stop cleared",
          f.d->Totals().round_crossed.load() == 1 && f.d->Totals().not_loadable[doa4::rb::kRoundCrossed].load() == 1 &&
              HasLine("round crossed") && !f.d->StopPending() && f.d->Started());
    Check("(l) F1 (b): kRoundCrossed is 5", doa4::rb::kRoundCrossed == 5);
    // The separating input: with frame 6's own not-parked mark taken out of the fake log, frame 5's round mark alone
    // still refuses every older frame (by CanLoad's rule). Frame 6's own mark (kNotParked) refuses them too, so the
    // load check below cannot tell the round mark's absence; this poke can.
    std::map<uint32_t, uint32_t> marks = f.w.marks;
    f.w.marks.erase(6);
    Check("(l) F1 (b): frame 5's mark alone refuses frame 4 and 5 (frame 6's own mark taken out)",
          !FakeCanLoad(4) && !FakeCanLoad(5) && FakeCanLoad(6));
    f.w.marks = marks;
    f.w.park = Park::kParked;
    f.Cut(true);  // frame 7
    Check("(l) F1 (b): a load of the previous round's frame 4 is refused", LoadInsideNextCut(f, 4) == RbLoad::kNotLoadable);
    Check("(l) F1 (b): the new round's frame 8 loads (kOk) at frame 9's cut (control: the marks are not blanket)",
          LoadInsideNextCut(f, 8) == RbLoad::kOk);
  }
  {
    // F1 (a): every 30th non-fight cut retries; a second failure defers again; the next 30th parks and stops.
    Fixture f;
    f.Fights(3);
    f.w.park = Park::kTimeout;
    f.w.calls.clear();
    f.Cut(false);
    Check("(l) F1 (a): the first non-fight cut tries (CutBegin, ParkOthers) and defers",
          CountOf(f.w.calls, "park") == 1 && f.d->Totals().stop_deferred.load() == 1 && f.d->StopPending());
    f.w.calls.clear();
    for (int i = 1; i < 30; ++i) f.Cut(false);
    Check("(l) F1 (a): cuts 1-29 after it make no call, stop_retry_skipped 29",
          f.w.calls.empty() && f.d->Totals().stop_retry_skipped.load() == 29);
    f.Cut(false);
    Check("(l) F1 (a): the 30th cut retries (one CutBegin, one ParkOthers), not parked: deferred again",
          CountOf(f.w.calls, "cut_begin") == 1 && CountOf(f.w.calls, "park") == 1 && LastCall() == "cut_end" &&
              f.d->Totals().stop_deferred.load() == 2 && f.d->StopPending() && Pos(f.w.calls, "stop") == SIZE_MAX);
    f.w.park = Park::kParked;
    f.w.calls.clear();
    for (int i = 1; i < 30; ++i) f.Cut(false);
    Check("(l) F1 (a): the next 29 cuts make no call again (stop_retry_skipped 58)",
          f.w.calls.empty() && f.d->Totals().stop_retry_skipped.load() == 58);
    f.Cut(false);
    Check("(l) F1 (a): the next 30th cut parks: Stop, the pending state cleared",
          Pos(f.w.calls, "stop") != SIZE_MAX && !f.d->Started() && !f.d->StopPending());
    f.w.calls.clear();
    f.Fights(1);
    Check("(l) F1 (a): a new fight then starts as usual (Start, Boundary(1))",
          Pos(f.w.calls, "start(10)") != SIZE_MAX && Pos(f.w.calls, "boundary(1)") != SIZE_MAX && f.d->Open() == 1);
  }
  {
    // F2: Close lands between the cut's publish of "in the cut" and its closing check.
    Fixture f;
    f.Fights(3);
    f.w.on_cut_published = [&] { D->Close(); };
    f.w.cut_published_ran = false;
    f.w.calls.clear();
    f.w.lines.clear();
    f.Cut(true);
    f.w.on_cut_published = nullptr;
    Check("(l) F2: the seam ran inside the cut", f.w.cut_published_ran);
    Check("(l) F2: Close saw the cut published (its wait timed out: 'still in its cut')", HasLine("still in its cut"));
    Check("(l) F2: the cut saw the flag: no CutBegin, only Close's two calls; counted after_close",
          f.w.calls == std::vector<std::string>({"routing_off", "disable"}) &&
              f.d->Totals().cuts_after_close.load() == 1 && !f.d->InCut());
  }
  const char* where[] = {"Load", "LoadFibers", "a record write"};
  for (int step = 0; step < 3; ++step) {
    // F3: Close from inside the write-back window: the driver never reads the flag there; the load completes.
    Fixture f;
    f.Fights(5);
    f.w.disable_waits_for_cut = true;
    std::function<void()> close = [&] {
      if (!f.d->Closing()) D->Close();
    };
    if (step == 0) f.w.on_load = close;
    if (step == 1) f.w.on_load_fibers = close;
    if (step == 2) f.w.on_write_guest = close;
    f.w.calls.clear();
    const RbLoad r = LoadInsideNextCut(f, 3);
    const auto& c = f.w.calls;
    const size_t dis = Pos(c, "disable"), wc = Pos(c, "write_ctx");
    const std::string what = std::string("(l) F3: Close from ") + where[step] +
                             ": kOk, the context written after Close, then CutEnd last, no exit";
    Check(what.c_str(), r == RbLoad::kOk && dis != SIZE_MAX && wc != SIZE_MAX && dis < wc && Pos(c, "cut_end") > wc &&
                            LastCall() == "cut_end" && f.w.terminated < 0 && !f.w.enabled);
  }
  {
    // F4: a record's page committed at F, not committed at the load: kNotLoadable before DrainGpu, nothing written.
    Fixture f;
    f.Fights(5);
    f.w.uncommitted = {kRecB};  // record B's page given back after frame 3's save
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 3);
    const auto& c = f.w.calls;
    Check("(l) F4: a record page not committed at the load: kNotLoadable; no DrainGpu, no Load, nothing written",
          r == RbLoad::kNotLoadable && Pos(c, "can_load_fibers") != SIZE_MAX && Pos(c, "drain(100)") == SIZE_MAX &&
              Pos(c, "load(3)") == SIZE_MAX &&
              std::none_of(c.begin(), c.end(), [](const std::string& s) { return s.rfind("write_", 0) == 0; }));
    Check("(l) F4: refused BY the committed check: records_uncommitted 1, the line names the record",
          f.d->Totals().records_uncommitted.load() == 1 && HasLine("40002F00") && HasLine("not committed") &&
              f.d->Totals().loads[uint32_t(RbLoad::kNotLoadable)].load() == 1);
  }
  {
    // F4 (fix 2, ledger R223): only the SECOND page of record B (which crosses 0x40003000) given back. A check of the
    // record's first byte or first page passes it, and the write-back would fault; the whole length must be checked.
    Fixture f;
    f.Fights(5);
    f.w.uncommitted = {kRecBPage2};
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 3);
    const auto& c = f.w.calls;
    Check("(l) F4: only a crossing record's second page not committed: kNotLoadable; no Load, nothing written",
          r == RbLoad::kNotLoadable && Pos(c, "drain(100)") == SIZE_MAX && Pos(c, "load(3)") == SIZE_MAX &&
              std::none_of(c.begin(), c.end(), [](const std::string& s) { return s.rfind("write_", 0) == 0; }));
    Check("(l) F4: second page: refused BY the committed check, the line names record B",
          f.d->Totals().records_uncommitted.load() == 1 && HasLine("40002F00") && HasLine("not committed"));
  }
}

// ---- (m) T15g fix 1 F1 (ledger R233): the window-changed flag ----------------------------------------------------------
// calls.size() recorded at the nth flag_log entry of `kind` ("take" or "peek") with that value; SIZE_MAX when none.
size_t FlagAt(const char* kind, bool value, size_t nth = 0) {
  const std::string head = std::string(kind) + "@";
  const std::string tail = value ? "=1" : "=0";
  size_t seen = 0;
  for (const std::string& e : W->flag_log) {
    if (e.rfind(head, 0) != 0 || e.size() <= head.size() + tail.size() ||
        e.compare(e.size() - tail.size(), tail.size(), tail) != 0) {
      continue;
    }
    if (seen++ == nth) return size_t(std::stoul(e.substr(head.size(), e.size() - head.size() - tail.size())));
  }
  return SIZE_MAX;
}
bool NoWrite(const std::vector<std::string>& c) {
  return std::none_of(c.begin(), c.end(), [](const std::string& s) { return s.rfind("write_", 0) == 0; });
}

void TestT15gF1() {
  Group("(m) T15g fix 1 F1: the window-changed flag: the sealed frame marked 6, LoadFrame refused while it is set");
  {
    // A change inside frame 3 (after cut 3, before cut 4): cut 4 takes it before Boundary(4) and marks frame 3.
    Fixture f;
    f.Fights(3);
    doa4::rb::NoteWindowChanged();
    f.w.calls.clear();
    f.w.flag_log.clear();
    f.Fights(1);
    const auto& c = f.w.calls;
    const size_t take = FlagAt("take", true);
    const size_t b4 = Pos(c, "boundary(4)"), m36 = Pos(c, "mark(3,6)");
    Check("(m) changed in frame 3: cut 4 takes the flag (true) before boundary(4), then mark(3,6) after it",
          take != SIZE_MAX && b4 != SIZE_MAX && take <= b4 && m36 != SIZE_MAX && m36 > b4);
    Check("(m) frame 3's log mark is 6; the flag is clear after the cut",
          f.w.marks.count(3) == 1 && f.w.marks[3] == doa4::rb::kListChanged && !doa4::rb::PeekWindowChanged());
    Check("(m) counted: list_changed 1 and not_loadable[6] 1 (run and fight)",
          f.d->Totals().list_changed.load() == 1 && f.d->Fight().list_changed == 1 &&
              f.d->Totals().not_loadable[6].load() == 1 && f.d->Fight().not_loadable[6] == 1);
    f.Fights(2);
    Check("(m) LoadFrame(3), the changed frame: kNotLoadable", LoadInsideNextCut(f, 3) == RbLoad::kNotLoadable);
    Check("(m) LoadFrame(2), older: kNotLoadable", LoadInsideNextCut(f, 2) == RbLoad::kNotLoadable);
    Check("(m) both refused by the mark, not the flag: load_refused_changed 0",
          f.d->Totals().load_refused_changed.load() == 0);
    Check("(m) LoadFrame(4), after the change: kOk", LoadInsideNextCut(f, 4) == RbLoad::kOk);
    doa4::rb::TakeWindowChanged();
  }
  {
    // The flag set in the open frame (after Boundary(6), inside cut 6): LoadFrame refuses at its entry, before any call.
    Fixture f;
    f.Fights(5);
    f.w.calls.clear();
    RbLoad r = RbLoad::kOk;
    bool ran = false;
    f.w.on_frame_line = [&] {
      if (ran) return;
      ran = true;
      doa4::rb::NoteWindowChanged();
      r = D->LoadFrame(5);
    };
    f.Cut(true);
    f.w.on_frame_line = nullptr;
    const auto& c = f.w.calls;
    Check("(m) flag set in the open frame: LoadFrame(5) kNotLoadable with no can_load, drain, load or write",
          ran && r == RbLoad::kNotLoadable && Pos(c, "can_load(5)") == SIZE_MAX && Pos(c, "drain(100)") == SIZE_MAX &&
              Pos(c, "load(5)") == SIZE_MAX && NoWrite(c));
    Check("(m) counted: load_refused_changed 1 (run, fight) and loads not_loadable 1",
          f.d->Totals().load_refused_changed.load() == 1 && f.d->Fight().load_refused_changed == 1 &&
              f.d->Totals().loads[uint32_t(RbLoad::kNotLoadable)].load() == 1 && HasLine("window changed"));
    f.Fights(1);
    Check("(m) the next cut marks frame 6 (open at the change) with 6",
          f.w.marks.count(6) == 1 && f.w.marks[6] == doa4::rb::kListChanged);
    doa4::rb::TakeWindowChanged();
  }
  {
    // The flag set during DrainGpu: refused at the safe point before Load, nothing written.
    Fixture f;
    f.Fights(5);
    f.w.calls.clear();
    f.w.on_drain = [] { doa4::rb::NoteWindowChanged(); };
    const RbLoad r = LoadInsideNextCut(f, 4);
    f.w.on_drain = nullptr;
    const auto& c = f.w.calls;
    Check("(m) flag set during DrainGpu: kNotLoadable after the drain, before load(4); nothing written",
          r == RbLoad::kNotLoadable && Pos(c, "drain(100)") != SIZE_MAX && Pos(c, "load(4)") == SIZE_MAX && NoWrite(c) &&
              f.d->Totals().load_refused_changed.load() == 1);
    doa4::rb::TakeWindowChanged();
  }
  {
    // Control: the flag clear: the load goes on (both peeks answered clear).
    Fixture f;
    f.Fights(5);
    f.w.flag_log.clear();
    const RbLoad r = LoadInsideNextCut(f, 4);
    Check("(m) control: flag clear: LoadFrame(4) kOk after two clear peeks; nothing counted",
          r == RbLoad::kOk && FlagAt("peek", false, 1) != SIZE_MAX && FlagAt("peek", true) == SIZE_MAX &&
              f.d->Totals().load_refused_changed.load() == 0 && f.d->Totals().list_changed.load() == 0);
  }
  {
    // Start discards the flag (a change before the fight belongs to no frame).
    Fixture f;
    doa4::rb::NoteWindowChanged();
    f.Cut(true);
    const auto& c = f.w.calls;
    const size_t take = FlagAt("take", true), st = Pos(c, "start(10)");
    Check("(m) Start: a take (true) right after start(10), before cut_begin; nothing marked, list_changed 0",
          take != SIZE_MAX && st != SIZE_MAX && take == st + 1 && take <= Pos(c, "cut_begin") && f.w.marks.empty() &&
              f.d->Totals().list_changed.load() == 0 && !doa4::rb::PeekWindowChanged());
    doa4::rb::TakeWindowChanged();
  }
  {
    // A crossing keeps reason 5: the round crossed (Stop deferred, the next fight cut not parked) with the flag set.
    Fixture f;
    f.Fights(5);
    f.w.park = Park::kTimeout;
    f.Cut(false);
    doa4::rb::NoteWindowChanged();
    f.w.calls.clear();
    f.Cut(true);
    const auto& c = f.w.calls;
    const size_t m55 = Pos(c, "mark(5,5)"), m56 = Pos(c, "mark(5,6)");
    Check("(m) crossing: mark(5,5) then mark(5,6); the log keeps 5",
          m55 != SIZE_MAX && m56 != SIZE_MAX && m55 < m56 && f.w.marks.count(5) == 1 && f.w.marks[5] == 5);
    Check("(m) crossing: list_changed 1, not_loadable[6] 0 (the frame ends with 5), not_loadable[5] 1",
          f.d->Totals().list_changed.load() == 1 && f.d->Totals().not_loadable[6].load() == 0 &&
              f.d->Totals().not_loadable[5].load() == 1);
    doa4::rb::TakeWindowChanged();
  }
  {
    // A change landing after Boundary(6)'s work, inside cut 6 (the fake Boundary sets the flag after its real work):
    // it belongs to frame 6. The same cut's LoadFrame(6) is refused by the flag; cut 7 marks 6 (not 5), and LoadFrame(6)
    // stays refused. A take after Boundary would clear it in cut 6, mark 5, and let LoadFrame(6) load.
    Fixture f;
    f.Fights(5);
    bool armed = true;
    f.w.on_boundary = [&] {
      if (!armed) return;
      armed = false;
      doa4::rb::NoteWindowChanged();
    };
    const RbLoad same = LoadInsideNextCut(f, 6);
    f.w.on_boundary = nullptr;
    Check("(m) a change after Boundary(6) in cut 6: the same cut's LoadFrame(6) kNotLoadable (the flag)",
          same == RbLoad::kNotLoadable && f.d->Totals().load_refused_changed.load() == 1);
    const RbLoad next = LoadInsideNextCut(f, 6);
    Check("(m) cut 7 marks 6 (and not 5); LoadFrame(6) stays refused",
          next == RbLoad::kNotLoadable && f.w.marks.count(6) == 1 && f.w.marks[6] == doa4::rb::kListChanged &&
              f.w.marks.count(5) == 0);
    doa4::rb::TakeWindowChanged();
  }
}

// T15g fix 2 G3 (ledger R243): the counters of F1 (c), each row aimed at one condition of the mark's block.
void TestT15gFix2() {
  Group("(g3) T15g fix 2 G3: list_changed and 6= at their edges");
  {
    // (a) A change between StartFight's take and the first cut's take (here: at cut_begin of the fight's first cut):
    // the first cut seals no frame (sealed 0), so nothing is marked or counted, and the take clears it. The likeliest
    // wrong version (the `sealed != 0` test dropped) calls mark(0,6) and counts list_changed 1.
    Fixture f;
    bool armed = true;
    f.w.on_cut_begin = [&] {
      if (!armed) return;
      armed = false;
      doa4::rb::NoteWindowChanged();
    };
    f.Cut(true);
    f.w.on_cut_begin = nullptr;
    const auto& c = f.w.calls;
    const size_t st = Pos(c, "start(10)"), cb = Pos(c, "cut_begin"), b1 = Pos(c, "boundary(1)");
    const size_t start_take = FlagAt("take", false), cut_take = FlagAt("take", true);
    Check("(g3a) precondition: Start's take (clear) after start(10), the change at cut_begin, the cut's take (set) "
          "before boundary(1)",
          !armed && st != SIZE_MAX && start_take == st + 1 && cb != SIZE_MAX && cut_take != SIZE_MAX && cut_take > cb &&
              b1 != SIZE_MAX && cut_take <= b1);
    Check("(g3a) first cut, sealed 0: no mark(0,6), list_changed 0 and not_loadable[6] 0 (run and fight)",
          Pos(c, "mark(0,6)") == SIZE_MAX && f.d->Totals().list_changed.load() == 0 && f.d->Fight().list_changed == 0 &&
              f.d->Totals().not_loadable[6].load() == 0 && f.d->Fight().not_loadable[6] == 0);
    Check("(g3a) the flag is clear after the cut (the take consumed it)", !doa4::rb::PeekWindowChanged());
    doa4::rb::TakeWindowChanged();
  }
  {
    // (b) A frame carrying its own reason (frame 6: cut 6 not parked, kNotParked) plus a change inside it: cut 7 marks
    // it 6 (the log keeps 1) and counts list_changed 1, but 6= stays 0 (the frame ends with 1). The likeliest wrong
    // version (the `open_reason_ == 0` test dropped) counts 6= 1.
    Fixture f;
    f.Fights(5);
    f.w.park = Park::kTimeout;
    f.Fights(1);
    f.w.park = Park::kParked;
    Check("(g3b) precondition: frame 6 marked 1 at its own cut (not_loadable[1] 1)",
          f.w.marks.count(6) == 1 && f.w.marks[6] == doa4::rb::kNotParked &&
              f.d->Totals().not_loadable[doa4::rb::kNotParked].load() == 1);
    doa4::rb::NoteWindowChanged();
    f.w.calls.clear();
    f.Fights(1);
    Check("(g3b) cut 7 calls mark(6,6); the log keeps 1", Pos(f.w.calls, "mark(6,6)") != SIZE_MAX && f.w.marks[6] == 1);
    Check("(g3b) list_changed 1 (run and fight), 6= stays 0 (run and fight)",
          f.d->Totals().list_changed.load() == 1 && f.d->Fight().list_changed == 1 &&
              f.d->Totals().not_loadable[6].load() == 0 && f.d->Fight().not_loadable[6] == 0);
    doa4::rb::TakeWindowChanged();
  }
  {
    // (c) A kOk load made while the open frame carries a reason (cut 6 not parked: frame 6 marked 1; the log is told
    // to say yes, force_can_load, as the real CanLoad would refuse behind that mark), then a change: the load reopens
    // frame 5, which carried no reason, so cut 6 (again) marks 5 with 6 and 6= counts 1. The likeliest wrong version
    // (open_reason_ not reset by the kOk load) keeps frame 6's 1 and counts 6= 0.
    // R245 Nit 1 (T15f): the state is unreachable with the real log (its CanLoad refuses behind that mark, so no kOk
    // load meets an open frame with a reason); this row pins a defensive reset, built only by the fake override.
    Fixture f;
    f.Fights(5);
    f.w.park = Park::kTimeout;
    f.w.force_can_load = true;
    const RbLoad r = LoadInsideNextCut(f, 5);
    f.w.force_can_load = false;
    f.w.park = Park::kParked;
    Check("(g3c) precondition: the cut was not parked (not_loadable[1] 1), LoadFrame(5) kOk, frame 5 open again",
          f.d->Totals().not_loadable[doa4::rb::kNotParked].load() == 1 && r == RbLoad::kOk && f.d->Open() == 5);
    doa4::rb::NoteWindowChanged();
    f.w.calls.clear();
    f.Fights(1);
    Check("(g3c) the next cut calls mark(5,6): list_changed 1 and 6= 1 (run and fight)",
          Pos(f.w.calls, "mark(5,6)") != SIZE_MAX && f.d->Totals().list_changed.load() == 1 &&
              f.d->Fight().list_changed == 1 && f.d->Totals().not_loadable[6].load() == 1 &&
              f.d->Fight().not_loadable[6] == 1);
    doa4::rb::TakeWindowChanged();
  }
}

// =====================================================================================================================
// T15f (plan R-21, R-22, R-23; ledger R256): the host kind-2 set's copy at a parked save and its write-back at a kOk
// load, the "idle now" test, R-23's load line, the nv bytes, the detector keys. T15f fix 2 (plan R-34, ledger R271):
// the kind 1 sets are copied and written too (group (p)); in this group's fixtures row 11 (kind 1) has no live set, so
// its copy is tried at every parked cut and fails (counted copy_nv_failed; the row keeps the hash compare).
constexpr uint32_t kNvId = 12;  // the fixture's kind-2 row
std::vector<uint8_t> NvPattern(uint8_t v, uint32_t id = kNvId) {
  std::vector<uint8_t> b(rex::savestate::kNvSetBytes);
  for (size_t i = 0; i < b.size(); ++i) b[i] = uint8_t(v * 31 + i * 7 + id);
  return b;
}
// The fixture's kind-2 row idle at site 0 with lr 0 (the Audio Worker's shape at a cut), its hash `hash`. T15f fix 1
// (ledger R258, X1): start 0 by default (a host thread: the Audio Worker and the XMA decoder are start 0, R249); a
// guest kind-2 thread (start != 0) keeps the hash compare.
void IdleKind2(Fixture& f, uint64_t hash, uint32_t lr = 0, int site = 0, uint32_t start = 0) {
  for (ThreadRow& r : f.w.census) {
    if (r.id == kNvId) {
      r.start = start;
      r.site = site;
      r.lr = lr;
      r.sp = 0x7100;
      r.ctx_hash = hash;
    }
  }
}
// n fight frames; before each cut the kind-2 thread's live set is the frame's own pattern (frame k: NvPattern(k)).
void NvFights(Fixture& f, int n) {
  for (int i = 0; i < n; ++i) {
    const uint8_t k = uint8_t(f.d->Open() + 1);
    f.w.nv_live[kNvId] = NvPattern(k);
    f.SetVersion(k);
    f.Cut(true);
  }
}
bool LineStarts(const std::string& prefix) {
  for (const std::string& l : W->lines) {
    if (l.compare(0, prefix.size(), prefix) == 0) return true;
  }
  return false;
}
std::string LineWith(const std::string& part) {
  for (const std::string& l : W->lines) {
    if (l.find(part) != std::string::npos) return l;
  }
  return std::string();
}

void TestT15f() {
  Group("(n) T15f: the kind-2 set (R-21), the load line (R-23), the nv bytes, the detector keys (R-22)");
  {
    // (f) a saved idle kind-2 row whose hash differs now: kOk; write_nv once with frame 2's bytes, after load,
    // load_fibers and the record writes, before write_ctx. The likeliest wrong versions: the hash still compared
    // (kSitesDiffer), the latest set written (frame 4's), or the write placed before load.
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights(f, 4);
    const HostBlock b2 = Copy(f.d->BlockOf(2));
    Check("(n f) precondition: frame 2's row 12 is kind 2, nv_restore, its nv frame 2's pattern",
          b2.rows.size() == 2 && b2.rows[1].id == kNvId && b2.rows[1].kind == 2 && b2.rows[1].nv_restore &&
              std::vector<uint8_t>(b2.rows[1].nv.begin(), b2.rows[1].nv.end()) == NvPattern(2));
    // T15f fix 2 (R-34): row 11's copy is tried at every parked cut and fails here (no live set): nv_restore false
    Check("(n f) row 11 (kind 1): the copy tried and failed (no live set): nv_restore false",
          b2.rows.size() == 2 && !b2.rows[0].nv_restore && b2.rows[0].kind == 1);
    IdleKind2(f, 0x9999);  // the hash now differs (R249's v-registers moved)
    f.w.nv_live[kNvId] = NvPattern(77);
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n f) LoadFrame(2) -> kOk", r == RbLoad::kOk);
    const size_t at_load = Pos(f.w.calls, "load(2)"), at_lf = Pos(f.w.calls, "load_fibers"),
                 at_nv = Pos(f.w.calls, "write_nv(12)"), at_ctx = Pos(f.w.calls, "write_ctx");
    char rec[48];
    std::snprintf(rec, sizeof rec, "write_guest(%08X)", kRecB);
    const size_t at_rec = Pos(f.w.calls, rec, at_load == SIZE_MAX ? 0 : at_load);
    Check("(n f) write_nv(12) once, after load, load_fibers and the records, before write_ctx",
          CountOf(f.w.calls, "write_nv(12)") == 1 && at_load != SIZE_MAX && at_lf != SIZE_MAX && at_nv != SIZE_MAX &&
              at_ctx != SIZE_MAX && at_rec != SIZE_MAX && at_load < at_lf && at_lf < at_nv && at_rec < at_nv &&
              at_nv < at_ctx);
    Check("(n f) the bytes written are frame 2's (not the latest, not the present)",
          f.w.nv_written.count(kNvId) == 1 && f.w.nv_written[kNvId] == NvPattern(2));
    // T15f fix 2 (R-34): copy_nv_failed 5 = row 11's failed copy at the four NvFights cuts and at the load's own cut
    Check("(n f) nv_restored 1, copy_nv_failed 5 (row 11: 4 fight cuts + the load's cut)",
          f.d->Totals().nv_restored.load() == 1 && f.d->Totals().copy_nv_failed.load() == 5);
    Check("(n f) the line [rb] nv restored id=12", LineStarts("0 [rb] nv restored id=12"));
    f.d->Close();
    const std::string totals = LineWith("[rb] totals:");
    // T16c (Z3): retired_by_test= is the line's last field now, after copy_nv_failed= (no retire here: 0)
    const std::string tail = " nv_restored=1 copy_nv_failed=5 retired_by_test=0";  // T15f fix 2: 5, as above
    const bool ends = totals.size() > tail.size() && totals.compare(totals.size() - tail.size(), tail.size(), tail) == 0;
    Check("(n f) the totals line ends with nv_restored=1 copy_nv_failed=5 retired_by_test=0", ends);
    if (!ends) std::printf("  totals line tail: %s\n", totals.size() > 60 ? totals.c_str() + totals.size() - 60 : totals.c_str());
  }
  {
    // the copy is made only at a parked save, after SaveFibers and before Boundary; never in a cut not parked
    Fixture f;
    IdleKind2(f, 0x2222);
    f.w.nv_live[kNvId] = NvPattern(1);
    f.w.park = Park::kTimeout;
    f.Cut(true);
    Check("(n) a cut not parked: no copy_nv", CountOf(f.w.calls, "copy_nv(12)") == 0);
    f.w.park = Park::kParked;
    f.w.calls.clear();
    f.Cut(true);
    const size_t at_sf = Pos(f.w.calls, "save_fibers"), at_cp = Pos(f.w.calls, "copy_nv(12)"),
                 at_b = Pos(f.w.calls, "boundary(2)");
    Check("(n) a parked cut: copy_nv(12) once, after save_fibers, before boundary",
          CountOf(f.w.calls, "copy_nv(12)") == 1 && at_sf != SIZE_MAX && at_cp != SIZE_MAX && at_b != SIZE_MAX &&
              at_sf < at_cp && at_cp < at_b);
  }
  {
    // (g) saved idle, now at site 0 with lr != 0: refused kSitesDiffer, field "not idle now"; no load, no write_nv,
    // no R-23 line. The likeliest wrong version (the idle test dropped: site, sp, lr compared as today) shows "lr".
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights(f, 4);
    IdleKind2(f, 0x9999, 0x82100010u);
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n g) now lr != 0: kSitesDiffer", r == RbLoad::kSitesDiffer);
    Check("(n g) the field is \"not idle now\"", HasLine("id=12 not idle now"));
    Check("(n g) no load, no write_nv", Pos(f.w.calls, "load(2)") == SIZE_MAX && CountOf(f.w.calls, "write_nv(12)") == 0);
    Check("(n j) no R-23 line on a refusal", !HasLine("[rb] load 2 ok:"));
  }
  {
    // (g) the same with the thread now in another wait (site 4, lr 0): "not idle now" too (before the site compare)
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights(f, 4);
    IdleKind2(f, 0x2222, 0, 4);
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n g) now site 4: kSitesDiffer, field \"not idle now\" (not \"site\")",
          r == RbLoad::kSitesDiffer && HasLine("id=12 not idle now"));
  }
  {
    // (g) saved NOT idle (lr != 0 at the save): no copy, the hash compare kept: a differing hash refuses "ctx_hash"
    Fixture f;
    IdleKind2(f, 0x2222, 0x82100010u);
    NvFights(f, 4);
    Check("(n g) saved lr != 0: no copy_nv at any save", CountOf(f.w.calls, "copy_nv(12)") == 0);
    IdleKind2(f, 0x9999, 0x82100010u);
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n g) saved lr != 0, hash differs: kSitesDiffer ctx_hash", r == RbLoad::kSitesDiffer && HasLine("id=12 ctx_hash"));
  }
  {
    // T15f fix 1 (ledger R258, X1 a): a host kind-2 row saved in another wait (site 4, lr 0, start 0), still there
    // with an equal hash: kOk, never copied, never written. The likeliest wrong version (the save-side site test
    // dropped: the row copied) refuses "not idle now" at the load and calls copy_nv.
    Fixture f;
    IdleKind2(f, 0x2222, 0, 4);
    NvFights(f, 4);
    Check("(n x1a) saved at site 4: no copy_nv at any save", CountOf(f.w.calls, "copy_nv(12)") == 0);
    f.w.calls.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n x1a) still at site 4, hash equal: kOk", r == RbLoad::kOk);
    Check("(n x1a) no copy_nv, no write_nv", CountOf(f.w.calls, "copy_nv(12)") == 0 &&
                                                 CountOf(f.w.calls, "write_nv(12)") == 0 &&
                                                 f.d->Totals().nv_restored.load() == 0);
  }
  {
    // T15f fix 1 (ledger R258, X1 b): a GUEST kind-2 row (start != 0, an XAPI helper's) idle at site 0 lr 0: not
    // copied; its hash is compared (a differing hash refuses "ctx_hash"). The likeliest wrong version (the start
    // test dropped: copied, the hash skipped) loads kOk.
    Fixture f;
    IdleKind2(f, 0x2222, 0, 0, 0x82790780u);
    NvFights(f, 4);
    const HostBlock b2 = Copy(f.d->BlockOf(2));
    Check("(n x1b) a guest kind-2 row: no copy_nv at any save, nv_restore false",
          CountOf(f.w.calls, "copy_nv(12)") == 0 && b2.rows.size() == 2 && b2.rows[1].id == kNvId &&
              !b2.rows[1].nv_restore);
    IdleKind2(f, 0x9999, 0, 0, 0x82790780u);
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n x1b) guest kind 2, hash differs: kSitesDiffer ctx_hash", r == RbLoad::kSitesDiffer &&
                                                                         HasLine("id=12 ctx_hash"));
  }
  {
    // Audited guest kind-2 loader thread (0x823FC5A0) parked at its idle wait (site 6, lr 0x823FC648): copied at
    // every parked save and restored on load when a job changed dead scratch NV regs (r27/r28/r31) between cuts and
    // returned to the same site, sp and lr.
    Fixture f;
    IdleKind2(f, 0x2222, doa4::rb::kLoaderIdleWaitLr, doa4::rb::kLoaderIdleWaitSite, doa4::rb::kLoaderThreadStart);
    NvFights(f, 4);
    const HostBlock b2 = Copy(f.d->BlockOf(2));
    Check("(n loader) parked loader copied at every cut, nv_restore true",
          CountOf(f.w.calls, "copy_nv(12)") == 4 && b2.rows.size() == 2 && b2.rows[1].id == kNvId &&
              b2.rows[1].nv_restore);
    IdleKind2(f, 0x9999, doa4::rb::kLoaderIdleWaitLr, doa4::rb::kLoaderIdleWaitSite, doa4::rb::kLoaderThreadStart);
    f.w.nv_live[kNvId] = NvPattern(77);
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n loader) hash differs at same site/sp/lr: kOk, write_nv(12) with frame 2's bytes",
          r == RbLoad::kOk && CountOf(f.w.calls, "write_nv(12)") == 1 && f.w.nv_written.count(kNvId) == 1 &&
              f.w.nv_written[kNvId] == NvPattern(2) && !HasLine("id=12 ctx_hash"));
  }
  {
    // Guards for the loader thread: differing site/lr/sp or depth==0 still refuses kSitesDiffer with no write_nv,
    // and saving the loader at any other wait site/lr never copies NV (keeps hash compare).
    Fixture f;
    IdleKind2(f, 0x2222, doa4::rb::kLoaderIdleWaitLr, doa4::rb::kLoaderIdleWaitSite, doa4::rb::kLoaderThreadStart);
    NvFights(f, 4);
    IdleKind2(f, 0x9999, 0x823FC60Cu, doa4::rb::kLoaderIdleWaitSite, doa4::rb::kLoaderThreadStart);
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r_lr = LoadInsideNextCut(f, 2);
    Check("(n loader guard) now different lr: kSitesDiffer lr, no write_nv",
          r_lr == RbLoad::kSitesDiffer && HasLine("id=12 lr kind=2") && CountOf(f.w.calls, "write_nv(12)") == 0);

    IdleKind2(f, 0x9999, doa4::rb::kLoaderIdleWaitLr, doa4::rb::kLoaderIdleWaitSite, doa4::rb::kLoaderThreadStart);
    for (ThreadRow& row : f.w.census) {
      if (row.id == kNvId) row.depth = 0;
    }
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r_unparked = LoadInsideNextCut(f, 2);
    Check("(n loader guard) now depth 0: kSitesDiffer not parked now, no write_nv",
          r_unparked == RbLoad::kSitesDiffer && HasLine("id=12 not parked now kind=2") &&
              CountOf(f.w.calls, "write_nv(12)") == 0);

    Fixture f2;
    IdleKind2(f2, 0x2222, doa4::rb::kLoaderIdleWaitLr, 4, doa4::rb::kLoaderThreadStart);
    NvFights(f2, 4);
    Check("(n loader guard) saved at non-idle site 4: no copy_nv",
          CountOf(f2.w.calls, "copy_nv(12)") == 0 && !Copy(f2.d->BlockOf(2)).rows[1].nv_restore);
    IdleKind2(f2, 0x9999, doa4::rb::kLoaderIdleWaitLr, 4, doa4::rb::kLoaderThreadStart);
    f2.w.lines.clear();
    const RbLoad r_other = LoadInsideNextCut(f2, 2);
    Check("(n loader guard) saved at site 4, hash differs: kSitesDiffer ctx_hash",
          r_other == RbLoad::kSitesDiffer && HasLine("id=12 ctx_hash kind=2"));
  }
  {
    // (h) a kind-1 row idle at site 0 lr 0. T15f fix 2 (R-34): copied at every parked cut (it has a live set here),
    // and a differing hash no longer refuses: kOk with its set written back (was: never copied, kSitesDiffer ctx_hash)
    Fixture f;
    for (ThreadRow& row : f.w.census) {
      if (row.id == 11) {
        row.site = 0;
        row.lr = 0;
      }
    }
    f.w.nv_live[11] = NvPattern(1, 11);
    f.Fights(4);
    Check("(n h) a kind-1 idle row: copy_nv(11) at each of the 4 cuts", CountOf(f.w.calls, "copy_nv(11)") == 4);
    for (ThreadRow& row : f.w.census) {
      if (row.id == 11) row.ctx_hash = 0x9999;
    }
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n h) kind 1, hash differs: kOk, write_nv(11) once (frame 2's set: NvPattern(1, 11), copied every cut)",
          r == RbLoad::kOk && CountOf(f.w.calls, "write_nv(11)") == 1 && f.w.nv_written.count(11) == 1 &&
              f.w.nv_written[11] == NvPattern(1, 11) && !HasLine("id=11 ctx_hash"));
  }
  {
    // a copy that fails: nv_restore false, counted copy_nv_failed; the hash compare kept
    Fixture f;
    IdleKind2(f, 0x2222);
    f.w.copy_nv_refuse = {kNvId};
    NvFights(f, 4);
    const HostBlock b2 = Copy(f.d->BlockOf(2));
    // T15f fix 2 (R-34): 8 = rows 11 (kind 1, no live set) and 12 (refused) at each of the 4 cuts (was 4)
    Check("(n) copy_nv false: nv_restore false, copy_nv_failed 8 (rows 11 and 12, each cut)",
          b2.rows.size() == 2 && !b2.rows[1].nv_restore && f.d->Totals().copy_nv_failed.load() == 8);
    IdleKind2(f, 0x9999);
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n) copy failed, hash differs: kSitesDiffer", r == RbLoad::kSitesDiffer);
  }
  {
    // (i) write_nv false after Load: fatal (the M10 path): its line, the disabled line, terminate(71), no write_ctx
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights(f, 4);
    IdleKind2(f, 0x9999);
    f.w.write_nv_ok = false;
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n i) write_nv false: terminate(71), no write_ctx after",
          f.w.terminated == 71 && Pos(f.w.calls, "write_ctx") == SIZE_MAX && r != RbLoad::kOk && f.d->Dead());
    Check("(n i) the lines: write_nv refused after Load (id=12), then disabled during a load (write_nv refused)",
          HasLine("2 [rb] write_nv refused after Load (id=12)") &&
              HasLine("2 [rb] disabled during a load (write_nv refused)"));
    Check("(n i) no R-23 line", !HasLine("ok: drain_us="));
  }
  {
    // (i) the switch off after a write_nv (enabled() tested after each): fatal, no write_ctx
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights(f, 4);
    IdleKind2(f, 0x9999);
    f.w.on_write_nv = [] { W->enabled = false; };
    f.w.calls.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n i) enabled false after write_nv: terminate(71), no write_ctx",
          r != RbLoad::kOk && f.w.terminated == 71 && Pos(f.w.calls, "write_ctx") == SIZE_MAX);
  }
  {
    // (j) R-23's line on kOk, the clock driven by the hooks: drain 5 us, load 7, load_fibers 11, nothing else moves it
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights(f, 4);
    IdleKind2(f, 0x9999);
    f.w.on_drain = [] { W->now += 5; };
    f.w.on_load = [] { W->now += 7; };
    f.w.on_load_fibers = [] { W->now += 11; };
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(n j) kOk", r == RbLoad::kOk);
    Check("(n j) the line: [rb] load 2 ok: drain_us=5 load_us=7 fibers_us=11 nv_restored=1 total_us=23",
          HasLine("0 [rb] load 2 ok: drain_us=5 load_us=7 fibers_us=11 nv_restored=1 total_us=23"));
    size_t n = 0;
    for (const std::string& l : W->lines) n += l.find("[rb] load 2 ok:") != std::string::npos;
    Check("(n j) exactly one R-23 line", n == 1);
  }
  {
    // the nv bytes: one idle kind-2 row = 1636 in the frame line and in Bytes(); two = 3272
    Fixture f;
    IdleKind2(f, 0x2222);
    f.w.census.push_back(Row(14, 2, 0, 0x7200, 0, 0x4444));
    f.w.census.back().start = 0;  // T15f fix 1 (X1): the second host kind-2 thread (the XMA decoder's shape, start 0)
    f.w.nv_live[kNvId] = NvPattern(1);
    f.w.nv_live[14] = NvPattern(1, 14);
    f.Cut(true);
    const FrameLine l = LastLine();
    const HostBlock b = Copy(f.d->BlockOf(1));
    Check("(n) nv_bytes 3272 for two idle kind-2 rows (frame line and NvBytes)",
          l.nv_bytes == 2 * rex::savestate::kNvSetBytes && b.NvBytes() == 2 * rex::savestate::kNvSetBytes);
    Check("(n) Bytes() = context + stacks + records + nv sets",
          b.Bytes() == sizeof(FakeCtx) + 32 + 2 * 2640 + 2 * rex::savestate::kNvSetBytes);
    Check("(n) bytes_max counts the nv sets", f.d->Totals().bytes_max.load() == b.Bytes() &&
                                                  f.d->Fight().bytes_max == b.Bytes());
    std::printf("T15F nv_bytes (two idle kind-2 rows) = %llu; one row = %u\n", (unsigned long long)l.nv_bytes,
                unsigned(rex::savestate::kNvSetBytes));
  }
  {
    // R-22: the fight's first 16 DISTINCT detector page keys, in order of arrival over the sealed frames
    Fixture f;
    f.w.det_keys[1] = {0x40010u, 0x40011u};
    f.w.det_keys[2] = {0x40011u, 0x40012u, 0x40010u};
    std::vector<uint32_t> many;
    for (uint32_t k = 0; k < 20; ++k) many.push_back(0x50000u + k);
    f.w.det_keys[3] = many;
    f.Fights(5);  // seals 1 to 4
    const FightTotals& t = f.d->Fight();
    std::vector<uint32_t> want = {0x40010u, 0x40011u, 0x40012u};
    for (uint32_t k = 0; k < 13; ++k) want.push_back(0x50000u + k);
    Check("(n) det_keys: 16 kept, distinct, in order of arrival",
          t.det_key_count == 16 && std::vector<uint32_t>(t.det_keys, t.det_keys + 16) == want);
  }
}

// =====================================================================================================================
// T15f fix 2 (plan R-34; ledger R270-R272): every saved kind 1 row's set copied at a parked cut and written back at a
// kOk load (compared on gone / depth / site / sp / lr, never on its hash); every differing row logged; nv_us.
constexpr uint32_t kK1 = 11;  // the fixture's kind 1 row: start 0x8200000B, parked at site 1, sp 0x7000, lr 0x82100000
// n fight frames; before each cut k, row 11's and row 12's live sets are frame k's own patterns (so frame 2's, frame
// 4's and a later scrambled live set all differ: M7). `refuse_at` (frame, 0 = none): row 11's copy refused at that cut.
void NvFights2(Fixture& f, int n, uint32_t refuse_at = 0) {
  for (int i = 0; i < n; ++i) {
    const uint8_t k = uint8_t(f.d->Open() + 1);
    f.w.nv_live[kNvId] = NvPattern(k);
    f.w.nv_live[kK1] = NvPattern(k, kK1);
    f.w.copy_nv_refuse.clear();
    if (refuse_at == k) f.w.copy_nv_refuse = {kK1};
    f.SetVersion(k);
    f.Cut(true);
  }
  f.w.copy_nv_refuse.clear();
}
ThreadRow* CensusRow(Fixture& f, uint32_t id) {
  for (ThreadRow& r : f.w.census) {
    if (r.id == id) return &r;
  }
  static ThreadRow none{};  // never null (T1.7); a check on it fails
  none = ThreadRow{};
  return &none;
}
size_t LinesWith(const std::string& part) {
  size_t n = 0;
  for (const std::string& l : W->lines) n += l.find(part) != std::string::npos;
  return n;
}

void TestT15fFix2() {
  Group("(p) T15f fix 2: kind 1 sets written back (R-34), every differing row logged, nv_us");
  {
    // (p1) a saved kind 1 row whose hash differs now, its live set scrambled after the save, at depth 2 now (Y7):
    // kOk; write_nv(11) once with FRAME 2's bytes, after load, load_fibers and the records, before write_ctx. With the
    // idle host kind 2 row beside it, both are written and counted. Likeliest wrong versions: the hash still compared
    // for kind 1 (kSitesDiffer ctx_hash, BASE's answer), the newest block's or the live set written (M7), the write
    // skipped at depth 2.
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights2(f, 4);
    const HostBlock b2 = Copy(f.d->BlockOf(2));
    Check("(p1) precondition: frame 2's row 11 is kind 1, nv_restore, its nv frame 2's pattern",
          b2.rows.size() == 2 && b2.rows[0].id == kK1 && b2.rows[0].kind == 1 && b2.rows[0].nv_restore &&
              std::vector<uint8_t>(b2.rows[0].nv.begin(), b2.rows[0].nv.end()) == NvPattern(2, kK1));
    CensusRow(f, kK1)->ctx_hash = 0x9999;  // v14-v31 moved at the same wait (S-1)
    CensusRow(f, kK1)->depth = 2;          // a nested wait now (Y7: written like depth 1)
    IdleKind2(f, 0x8888);
    f.w.nv_live[kK1] = NvPattern(77, kK1);
    f.w.nv_live[kNvId] = NvPattern(77);
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(p1) LoadFrame(2) -> kOk (the kind 1 hash not compared)", r == RbLoad::kOk);
    if (r != RbLoad::kOk) {
      std::printf("  (p1) LoadFrame(2) -> %s; first sites differ line: %s\n", doa4::rb::RbLoadName(r),
                  LineWith("sites differ").c_str());
    }
    const size_t at_load = Pos(f.w.calls, "load(2)"), at_lf = Pos(f.w.calls, "load_fibers"),
                 at_nv = Pos(f.w.calls, "write_nv(11)"), at_ctx = Pos(f.w.calls, "write_ctx");
    char rec[48];
    std::snprintf(rec, sizeof rec, "write_guest(%08X)", kRecB);
    const size_t at_rec = Pos(f.w.calls, rec, at_load == SIZE_MAX ? 0 : at_load);
    Check("(p1) write_nv(11) once, after load, load_fibers and the records, before write_ctx",
          CountOf(f.w.calls, "write_nv(11)") == 1 && at_load != SIZE_MAX && at_lf != SIZE_MAX && at_nv != SIZE_MAX &&
              at_ctx != SIZE_MAX && at_rec != SIZE_MAX && at_load < at_lf && at_lf < at_nv && at_rec < at_nv &&
              at_nv < at_ctx);
    Check("(p1) row 11's bytes written are frame 2's (not frame 4's, not frame 5's, not the live ones)",
          f.w.nv_written.count(kK1) == 1 && f.w.nv_written[kK1] == NvPattern(2, kK1) &&
              f.w.nv_written[kK1] != NvPattern(4, kK1) && f.w.nv_written[kK1] != NvPattern(77, kK1));
    Check("(p1) row 12 (idle host kind 2) written too, frame 2's bytes",
          CountOf(f.w.calls, "write_nv(12)") == 1 && f.w.nv_written.count(kNvId) == 1 &&
              f.w.nv_written[kNvId] == NvPattern(2));
    Check("(p1) nv_restored counts both rows (totals 2, R-23 line nv_restored=2)",
          f.d->Totals().nv_restored.load() == 2 && HasLine("[rb] load 2 ok:") && HasLine(" nv_restored=2 "));
    Check("(p1) the lines: nv restored id=11 kind=1 depth=2, id=12 kind=2 depth=1",
          HasLine("0 [rb] nv restored id=11 kind=1 depth=2") && HasLine("0 [rb] nv restored id=12 kind=2 depth=1"));
    Check("(p1) no sites differ line on a kOk load", !HasLine("sites differ"));
  }
  // (p2) the same kind 1 row now at another lr, sp or site: kSitesDiffer with that field, no load, no write_nv. GUARD
  // at BASE (BASE compares site/sp/lr before the hash); its RED is M3's (site/sp/lr skipped for kind 1 nv_restore rows).
  for (int which = 0; which < 3; ++which) {
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights2(f, 4);
    ThreadRow* r11 = CensusRow(f, kK1);
    r11->ctx_hash = 0x9999;
    const char* field = which == 0 ? "lr" : which == 1 ? "sp" : "site";
    if (which == 0) r11->lr = 0x82100040u;
    if (which == 1) r11->sp = 0x7040u;
    if (which == 2) r11->site = 2;
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    const std::string want = std::string("id=11 ") + field + " ";  // the text before kind= (today's prefix)
    const std::string what = std::string("(p2) kind 1 nv_restore row now at another ") + field +
                             ": kSitesDiffer, field shown, no load, no write_nv";
    Check(what.c_str(), r == RbLoad::kSitesDiffer && HasLine(want) && Pos(f.w.calls, "load(2)") == SIZE_MAX &&
                            CountOf(f.w.calls, "write_nv(11)") == 0 && CountOf(f.w.calls, "write_nv(12)") == 0);
  }
  {
    // (p3) the kind 1 row listed at depth 0 now with its saved site/sp/lr and hash: "not parked now". The fake's park
    // verdict is forced kParked (FakePark returns W->park whatever the depths; the real ParkOthers would not park with
    // a kind 1 row at depth 0: section 1 of the brief, so the depth test is defensive). Likeliest wrong version: no
    // depth test (kOk, BASE's answer; M4).
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights2(f, 4);
    CensusRow(f, kK1)->depth = 0;
    f.w.park = Park::kParked;  // forced (the override named above)
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(p3) kind 1 at depth 0, same site/sp/lr: kSitesDiffer, field \"not parked now\"",
          r == RbLoad::kSitesDiffer && HasLine("id=11 not parked now kind=1"));
    Check("(p3) no load, no write_nv", Pos(f.w.calls, "load(2)") == SIZE_MAX && CountOf(f.w.calls, "write_nv(11)") == 0);
  }
  {
    // (p3) the real depth-0 shape (running: site -1, sp 0, lr 0): "not parked now", not "site". Likeliest wrong
    // version: the depth test placed after the site compare (M4b) shows "site".
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights2(f, 4);
    ThreadRow* r11 = CensusRow(f, kK1);
    r11->depth = 0;
    r11->site = -1;
    r11->sp = 0;
    r11->lr = 0;
    f.w.park = Park::kParked;  // forced, as above
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(p3) running shape (site -1, sp 0, lr 0, depth 0): \"not parked now\", not \"site\"",
          r == RbLoad::kSitesDiffer && HasLine("id=11 not parked now kind=1") && !HasLine("id=11 site"));
  }
  {
    // (p4) copy_nv(11) refused at every save: nv_restore false, copy_nv_failed counted, the hash compared (a differing
    // hash refuses ctx_hash). Likeliest wrong versions: kind 1 never tried (BASE: no copy_nv(11), 0 failed), or a
    // failed copy still marked nv_restore (kOk).
    Fixture f;
    IdleKind2(f, 0x2222);
    f.w.copy_nv_refuse = {kK1};
    for (int i = 0; i < 4; ++i) {
      const uint8_t k = uint8_t(f.d->Open() + 1);
      f.w.nv_live[kNvId] = NvPattern(k);
      f.w.nv_live[kK1] = NvPattern(k, kK1);
      f.SetVersion(k);
      f.Cut(true);
    }
    const HostBlock b2 = Copy(f.d->BlockOf(2));
    Check("(p4) refused: copy_nv(11) at each of the 4 cuts, nv_restore false, copy_nv_failed 4",
          CountOf(f.w.calls, "copy_nv(11)") == 4 && b2.rows.size() == 2 && b2.rows[0].id == kK1 &&
              !b2.rows[0].nv_restore && f.d->Totals().copy_nv_failed.load() == 4);
    CensusRow(f, kK1)->ctx_hash = 0x9999;
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(p4) failed copy, hash differs: kSitesDiffer ctx_hash, no write_nv(11)",
          r == RbLoad::kSitesDiffer && HasLine("id=11 ctx_hash kind=1") && CountOf(f.w.calls, "write_nv(11)") == 0);
  }
  {
    // (p5) two hops, row 11's membership in the restored set changing between them (observation 0870): copied at
    // frame 2, refused at frame 3. LoadFrame(3): row 11 compared by hash (equal: kOk, no write_nv(11)); then, after the
    // next cut, LoadFrame(2): write_nv(11) with frame 2's bytes. Likeliest wrong version: nv_restore read from another
    // block (the newest, or the first loaded) for both hops.
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights2(f, 4, 3);
    Check("(p5) precondition: frame 2's row 11 nv_restore, frame 3's not",
          Copy(f.d->BlockOf(2)).rows.size() == 2 && Copy(f.d->BlockOf(2)).rows[0].nv_restore &&
              Copy(f.d->BlockOf(3)).rows.size() == 2 && !Copy(f.d->BlockOf(3)).rows[0].nv_restore);
    f.w.nv_live[kK1] = NvPattern(77, kK1);
    f.w.calls.clear();
    const RbLoad r3 = LoadInsideNextCut(f, 3);
    Check("(p5) LoadFrame(3): hash equal -> kOk, no write_nv(11) (row 12 written)",
          r3 == RbLoad::kOk && CountOf(f.w.calls, "write_nv(11)") == 0 && CountOf(f.w.calls, "write_nv(12)") == 1);
    f.w.nv_live[kK1] = NvPattern(78, kK1);
    f.w.nv_written.clear();
    f.w.calls.clear();
    const RbLoad r2 = LoadInsideNextCut(f, 2);
    Check("(p5) then LoadFrame(2): kOk, write_nv(11) once with frame 2's bytes",
          r2 == RbLoad::kOk && CountOf(f.w.calls, "write_nv(11)") == 1 && f.w.nv_written.count(kK1) == 1 &&
              f.w.nv_written[kK1] == NvPattern(2, kK1));
  }
  {
    // (p5) the converse: refused at frame 2, copied at frame 3. LoadFrame(3) writes frame 3's bytes; then LoadFrame(2)
    // compares the hash (made to differ here, so the compare shows: kSitesDiffer ctx_hash, no write_nv(11)).
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights2(f, 4, 2);
    f.w.nv_live[kK1] = NvPattern(77, kK1);
    f.w.calls.clear();
    const RbLoad r3 = LoadInsideNextCut(f, 3);
    Check("(p5) converse: LoadFrame(3) kOk, write_nv(11) with frame 3's bytes",
          r3 == RbLoad::kOk && CountOf(f.w.calls, "write_nv(11)") == 1 && f.w.nv_written.count(kK1) == 1 &&
              f.w.nv_written[kK1] == NvPattern(3, kK1));
    CensusRow(f, kK1)->ctx_hash = 0x9999;
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r2 = LoadInsideNextCut(f, 2);
    Check("(p5) converse: then LoadFrame(2): hash compared, kSitesDiffer ctx_hash, no write_nv(11)",
          r2 == RbLoad::kSitesDiffer && HasLine("id=11 ctx_hash kind=1") && CountOf(f.w.calls, "write_nv(11)") == 0);
  }
  {
    // (p6) every row logged: row 11 (kind 1, nv_restore) now at another lr, row 12 (a guest kind 2 row: hash compared)
    // with a differing hash, and a new kind 1 row 15: three row lines, then the summary rows=2 differ=2 new=1.
    // Likeliest wrong version: SitesDiffer returning at the first differing row (BASE; M6): one line, no summary.
    Fixture f;  // row 12 keeps the fixture's guest shape (start 0x8200000C, site 4): its hash is compared
    NvFights2(f, 4);
    CensusRow(f, kK1)->lr = 0x82100040u;
    CensusRow(f, kNvId)->ctx_hash = 0x9999;
    f.w.census.push_back(Row(15, 1, 1, 0x7300, 0x82100000u, 0x5555));
    f.w.calls.clear();
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(p6) kSitesDiffer, no load", r == RbLoad::kSitesDiffer && Pos(f.w.calls, "load(2)") == SIZE_MAX);
    Check("(p6) row 11's line: lr kind=1, saved and now fields",
          HasLine("1 [rb] load 2 refused: sites differ: id=11 lr kind=1 (saved site=1 sp=00007000 lr=82100000 "
                  "hash=0000000000001111; now site=1 sp=00007000 lr=82100040 hash=0000000000001111 depth=1)"));
    Check("(p6) row 12's line: ctx_hash kind=2",
          HasLine("1 [rb] load 2 refused: sites differ: id=12 ctx_hash kind=2 (saved site=4 sp=00007100 lr=82100010 "
                  "hash=0000000000002222; now site=4 sp=00007100 lr=82100010 hash=0000000000009999 depth=1)"));
    Check("(p6) the new row's line, today's form", HasLine("id=15 new (listed now, kind 1, not at the save)"));
    Check("(p6) three row lines and one summary: rows=2 differ=2 new=1",
          LinesWith("refused: sites differ: id=") == 3 && LinesWith("[rb] load 2 sites differ: rows=") == 1 &&
              HasLine("1 [rb] load 2 sites differ: rows=2 differ=2 new=1"));
  }
  {
    // (p6) two new rows and one gone row: the gone row's "now not listed" line; summary rows=2 differ=1 new=2.
    // Likeliest wrong version: the new-row loop returning at the first new row (M6b): new=1, one new line.
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights2(f, 4);
    f.w.census.erase(std::remove_if(f.w.census.begin(), f.w.census.end(),
                                    [](const ThreadRow& t) { return t.id == kNvId; }),
                     f.w.census.end());
    f.w.census.push_back(Row(15, 1, 1, 0x7300, 0x82100000u, 0x5555));
    f.w.census.push_back(Row(16, 2, 4, 0x7400, 0x82100010u, 0x6666));
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(p6) gone + 2 new: kSitesDiffer", r == RbLoad::kSitesDiffer);
    Check("(p6) the gone row's line ends \"; now not listed)\"",
          HasLine("1 [rb] load 2 refused: sites differ: id=12 gone kind=2 (saved site=0 sp=00007100 lr=00000000 "
                  "hash=0000000000002222; now not listed)"));
    Check("(p6) both new rows logged", HasLine("id=15 new") && HasLine("id=16 new"));
    Check("(p6) summary rows=2 differ=1 new=2", HasLine("1 [rb] load 2 sites differ: rows=2 differ=1 new=2") &&
                                                    LinesWith("sites differ: rows=") == 1);
  }
  {
    // (p6) nothing differs: kOk and no summary line (and no row line)
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights2(f, 4);
    f.w.lines.clear();
    const RbLoad r = LoadInsideNextCut(f, 2);
    Check("(p6) nothing differs: kOk, no sites differ line at all", r == RbLoad::kOk && !HasLine("sites differ"));
  }
  {
    // (p7) nv_us: the clock advances 5 us inside each copy_nv. Cut 1 copies two rows (11 kind 1, 12 idle host kind 2),
    // cut 2 one (row 12 not idle at the save: only row 11), cut 3 is not parked (no copy): the frame lines read 10, 5,
    // 0; the totals line nv_us_max=10 (not the sum 15, not the last value), right after boundary_us_max=. Likeliest
    // wrong versions: kind 1 not copied (BASE: 5, 0, 0 with no nv_us at all), nv_us never reset (M9: 10, 15, 15), the
    // max summed or the last value stored (M10).
    Fixture f;
    IdleKind2(f, 0x2222);
    f.w.nv_live[kNvId] = NvPattern(1);
    f.w.nv_live[kK1] = NvPattern(1, kK1);
    f.w.on_copy_nv = [] { W->now += 5; };
    // T16c (Z18 (2), carry 2; S5 check m12): the clock also moves 100 us inside save_fibers, between BuildBlock's
    // entry and its copy loop, so a timer started at the entry (mutant RV1) reads 110, 105, 0 and nv_us_max=110; the
    // expected values stay 10, 5, 0, boundary_us_max=3 (FakeBoundary's 3 us, outside save_fibers) and nv_us_max=10.
    // Cut 3 is kTimeout and returns before save_fibers.
    f.w.on_save_fibers = [] { W->now += 100; };
    f.Cut(true);
    IdleKind2(f, 0x2222, 0x82100010u);  // row 12 not idle: not copied at cut 2
    f.Cut(true);
    f.w.park = Park::kTimeout;
    f.Cut(true);
    Check("(p7) precondition: three frame lines, copy_nv(11) twice, copy_nv(12) once",
          f.w.frame_lines.size() == 3 && CountOf(f.w.calls, "copy_nv(11)") == 2 && CountOf(f.w.calls, "copy_nv(12)") == 1);
    Check("(p7) the frame lines' nv_us: 10, 5, 0", f.w.frame_lines.size() == 3 && f.w.frame_lines[0].nv_us == 10 &&
                                                       f.w.frame_lines[1].nv_us == 5 && f.w.frame_lines[2].nv_us == 0);
    if (f.w.frame_lines.size() == 3) {
      std::printf("  (p7) nv_us per frame line: %llu %llu %llu\n", (unsigned long long)f.w.frame_lines[0].nv_us,
                  (unsigned long long)f.w.frame_lines[1].nv_us, (unsigned long long)f.w.frame_lines[2].nv_us);
    }
    f.d->Close();
    Check("(p7) the totals line: nv_us_max=10 right after boundary_us_max= (then bytes_max=)",
          HasLine(" boundary_us_max=3 nv_us_max=10 bytes_max="));
  }
  {
    // (p8) a cut not parked: no copy_nv(11). GUARD at BASE (BASE never copies a kind 1 row); its RED is M8's (the
    // copy made in a cut not parked). The positive half: the next cut, parked, calls copy_nv(11) once, after
    // save_fibers and before boundary(2) (RED at BASE).
    Fixture f;
    f.w.nv_live[kK1] = NvPattern(1, kK1);
    f.w.park = Park::kTimeout;
    f.Cut(true);
    Check("(p8) a cut not parked: no copy_nv(11)", CountOf(f.w.calls, "copy_nv(11)") == 0);
    f.w.park = Park::kParked;
    f.w.calls.clear();
    f.Cut(true);
    const size_t at_sf = Pos(f.w.calls, "save_fibers"), at_cp = Pos(f.w.calls, "copy_nv(11)"),
                 at_b = Pos(f.w.calls, "boundary(2)");
    Check("(p8) the next cut, parked: copy_nv(11) once, after save_fibers, before boundary(2)",
          CountOf(f.w.calls, "copy_nv(11)") == 1 && at_sf != SIZE_MAX && at_cp != SIZE_MAX && at_b != SIZE_MAX &&
              at_sf < at_cp && at_cp < at_b);
  }
}

// ---- (t16c) the judge's reach (T16c brief t16c-brief.md section 2, rulings Z1-Z3, Z7, Z8, Z14, Z16 (f); ledger R288,
// R289) ---------------------------------------------------------------------------------------------------------------
// A fake judge: records each AtCut's n and fight_boundary (and "judge(n,b)" in the call list, so order checks read its
// position), then runs the row's act.
struct FakeJudge : doa4::rb::JudgeHook {
  std::vector<uint32_t> ns;
  std::vector<uint64_t> bs;
  std::function<void(uint32_t, uint64_t, Driver&)> act;
  void AtCut(uint32_t n, uint64_t b, Driver& d) override {
    W->calls.push_back("judge(" + std::to_string(n) + "," + std::to_string(b) + ")");
    ns.push_back(n);
    bs.push_back(b);
    if (act) act(n, b, d);
  }
};
size_t CountPrefix(const std::vector<std::string>& calls, const std::string& prefix) {
  size_t n = 0;
  for (const std::string& c : calls) n += c.compare(0, prefix.size(), prefix) == 0 ? 1 : 0;
  return n;
}
// The run's and the fight's not_loadable[] side by side.
std::vector<uint64_t> NotLoadable(const Driver& d) {
  std::vector<uint64_t> v;
  for (uint32_t r = 0; r < doa4::rb::kReasonCount; ++r) v.push_back(d.Totals().not_loadable[r].load());
  for (uint32_t r = 0; r < doa4::rb::kReasonCount; ++r) v.push_back(d.Fight().not_loadable[r]);
  return v;
}
size_t CountPeeks() {
  size_t n = 0;
  for (const std::string& e : W->flag_log) n += e.compare(0, 5, "peek@") == 0 ? 1 : 0;
  return n;
}
size_t CountTakes() {
  size_t n = 0;
  for (const std::string& e : W->flag_log) n += e.compare(0, 5, "take@") == 0 ? 1 : 0;
  return n;
}

void TestT16c() {
  Group("(t16c) the judge's hook, RetireForTest, WindowReasons, the ctx put-back, PeekChanged, SetSkipNvForTest");
  {
    // (h1) the hook's place (Z1): once at the cut, after boundary(n) and frame_line, before the load smoke. m3: the
    // smoke's LoadFrame runs at this cut (the 300th Boundary), so a hook moved after the smoke shows (its drain(100)).
    DriverConfig c;
    c.load_smoke = true;
    Fixture f(c);
    FakeJudge j;
    f.Fights(299);
    f.d->SetJudge(&j);
    f.w.calls.clear();
    f.Fights(1);
    const size_t at_b = Pos(f.w.calls, "boundary(300)"), at_fl = Pos(f.w.calls, "frame_line"),
                 at_j = Pos(f.w.calls, "judge(300,300)"), at_dr = Pos(f.w.calls, "drain(100)");
    Check("(t16c h1) the hook once at the cut: n 300, fight_boundary 300",
          j.ns == std::vector<uint32_t>{300} && j.bs == std::vector<uint64_t>{300});
    Check("(t16c h1) order: boundary(300) < frame_line < the hook < the smoke's drain(100), then cut_end",
          at_b != SIZE_MAX && at_fl != SIZE_MAX && at_j != SIZE_MAX && at_dr != SIZE_MAX && at_b < at_fl &&
              at_fl < at_j && at_j < at_dr && Pos(f.w.calls, "cut_end", at_dr) != SIZE_MAX);
  }
  {
    // (h2) fight_boundary (Z2): 1 at the fight's first cut; a cut not parked is hooked too (its block not filled);
    // a non-fight cut is not hooked; F1 (b)'s Stop + Start restarts it at 1 (n 1).
    Fixture f;
    FakeJudge j;
    std::vector<int> filled;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      const HostBlock* b = d.BlockOf(n);
      filled.push_back(b != nullptr && b->filled ? 1 : 0);
    };
    f.d->SetJudge(&j);
    f.Fights(3);
    f.w.park = Park::kTimeout;
    f.Cut(true);   // n 4, not parked: not filled, hooked all the same
    f.Cut(false);  // not parked: the Stop deferred; not a fight cut: no hook
    const bool pending = f.d->StopPending();
    f.w.park = Park::kParked;
    f.Cut(true);   // F1 (b): Stop then Start, n 1
    Check("(t16c h2) precondition: the Stop was pending before the last cut", pending);
    Check("(t16c h2) hooked cuts n 1, 2, 3, 4, 1 with fight_boundary 1, 2, 3, 4, 1 (none at the non-fight cut)",
          j.ns == (std::vector<uint32_t>{1, 2, 3, 4, 1}) && j.bs == (std::vector<uint64_t>{1, 2, 3, 4, 1}));
    Check("(t16c h2) the hook ran at the cut not parked (block 4 not filled), filled or not",
          filled == (std::vector<int>{1, 1, 1, 0, 1}));
  }
  {
    // (h3) GUARD: no hook without SetJudge (set, then set back to null).
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.d->SetJudge(nullptr);
    f.Fights(3);
    Check("(t16c h3) SetJudge(nullptr): no hook call", j.ns.empty() && CountPrefix(f.w.calls, "judge(") == 0);
  }
  {
    // (h4) GUARD: a dead driver is not hooked (the frame line's own load dies first: enabled() false after Load).
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(4);
    j.ns.clear();
    f.w.on_load = [] { W->enabled = false; };
    LoadInsideNextCut(f, 3);
    Check("(t16c h4) dead in the frame line: no hook, terminate(71) the last call",
          f.d->Dead() && j.ns.empty() && LastCall() == "terminate(71)");
  }
  {
    // (h5) m5: the judge's own LoadFrame ends in Fatal: nothing after terminate (no cut_end).
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(4);
    RbLoad r = RbLoad::kOk;
    bool ran = false;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n != 5) return;
      ran = true;
      W->on_load = [] { W->enabled = false; };
      r = d.LoadFrame(3);
    };
    f.Fights(1);
    Check("(t16c h5) the judge's load died: kNotLoadable, dead, terminate(71) the last call (no cut_end after it)",
          ran && r == RbLoad::kNotLoadable && f.d->Dead() && LastCall() == "terminate(71)");
  }
  {
    // (h6) a judge's LoadFrame inside AtCut at a filled cut: kOk; the next cut is F + 1, fight_boundary counting on.
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(4);
    RbLoad r = RbLoad::kNotAtCut;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n == 5) r = d.LoadFrame(3);
    };
    f.Fights(1);
    Check("(t16c h6) LoadFrame(3) inside the hook at a filled cut: kOk, open 3", r == RbLoad::kOk && f.d->Open() == 3);
    j.act = nullptr;
    f.Fights(1);
    Check("(t16c h6) the next cut: n 4, fight_boundary 6", !j.ns.empty() && j.ns.back() == 4 && j.bs.back() == 6);
  }
  {
    // (r1) RetireForTest (Z3, RZ-5): stop then start(window), the ring to spare, retired_by_test += the ring frames;
    // stops, fights, not_loadable[] and Fight().boundaries unchanged; no fight_stop / fight_start / take_changed; open
    // 0, started kept; the next cut n 1 with fight_boundary counting on. m4: two retires with rings of 5 and 3 give 8.
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(4);
    bool ok1 = false, ok2 = false;
    size_t calls_at = 0, ring_after = 99, takes_before = 0, takes_after = 0;
    uint32_t b_before = 0, b_after = 0, open_after = 99;
    bool started_after = false;
    std::vector<uint64_t> nl_before, nl_after;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n != 5) return;
      calls_at = W->calls.size();
      takes_before = CountTakes();
      nl_before = NotLoadable(d);
      b_before = d.Fight().boundaries;
      ok1 = d.RetireForTest();
      takes_after = CountTakes();
      nl_after = NotLoadable(d);
      b_after = d.Fight().boundaries;
      ring_after = d.RingSize();
      open_after = d.Open();
      started_after = d.Started();
    };
    f.Fights(1);
    const std::vector<std::string> after = After(calls_at == 0 ? SIZE_MAX : calls_at - 1);
    Check("(t16c r1) RetireForTest at a filled cut: true; the next ops are stop then start(10)",
          ok1 && after.size() >= 2 && after[0] == "stop" && after[1] == "start(10)");
    Check("(t16c r1) retired_by_test 5 (the ring at cut 5), the ring empty, open 0, started kept",
          f.d->Totals().retired_by_test.load() == 5 && ring_after == 0 && open_after == 0 && started_after);
    Check("(t16c r1) stops 0, fights 1, not_loadable[] and Fight().boundaries (5) unchanged",
          f.d->Totals().stops.load() == 0 && f.d->Totals().fights.load() == 1 && nl_before == nl_after &&
              !nl_before.empty() && b_before == 5 && b_after == 5);
    Check("(t16c r1) no fight_stop, no second fight_start, no take_changed in the retire",
          CountOf(f.w.calls, "fight_stop") == 0 && CountOf(f.w.calls, "fight_start") == 1 &&
              takes_after == takes_before);
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n == 3) ok2 = d.RetireForTest();
    };
    f.Fights(3);
    Check("(t16c r1) after the retire: n 1, 2, 3 with fight_boundary 6, 7, 8",
          j.ns == (std::vector<uint32_t>{1, 2, 3, 4, 5, 1, 2, 3}) &&
              j.bs == (std::vector<uint64_t>{1, 2, 3, 4, 5, 6, 7, 8}));
    Check("(t16c r1) a second retire (ring 3): true, retired_by_test 8 (5 + 3; NOT 3, NOT 5)",
          ok2 && f.d->Totals().retired_by_test.load() == 8);
    f.d->Close();
    const std::string totals = LineWith("[rb] totals:");
    const std::string tail = " retired_by_test=8";
    const size_t at_cnf = totals.rfind(" copy_nv_failed=");
    const bool ends =
        totals.size() > tail.size() && totals.compare(totals.size() - tail.size(), tail.size(), tail) == 0;
    Check("(t16c r1) the totals line ends with retired_by_test=8, right after copy_nv_failed=<n>",
          ends && at_cnf != std::string::npos &&
              totals.find(' ', at_cnf + 1) == totals.size() - tail.size());
    if (!ends) {
      std::printf("  totals line tail: %s\n",
                  totals.size() > 60 ? totals.c_str() + totals.size() - 60 : totals.c_str());
    }
  }
  {
    // (r2) BLK-1: a kOk LoadFrame(3) then RetireForTest in one AtCut: true; stop then start(10) after the load's
    // write_ctx; retired_by_test = the ring after the load (frames 1-3: 3; 4 and 5 the load moved to spare); next n 1.
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(4);
    RbLoad r = RbLoad::kNotAtCut;
    bool ok = false;
    size_t ring_after_load = 0;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n != 5) return;
      r = d.LoadFrame(3);
      ring_after_load = d.RingSize();
      ok = d.RetireForTest();
    };
    f.Fights(1);
    const size_t at_ctx = Pos(f.w.calls, "write_ctx"), at_stop = Pos(f.w.calls, "stop");
    Check("(t16c r2) kOk load then RetireForTest: true, retired_by_test 3 (the ring after the load), ring empty",
          r == RbLoad::kOk && ring_after_load == 3 && ok && f.d->Totals().retired_by_test.load() == 3 &&
              f.d->RingSize() == 0);
    Check("(t16c r2) stop then start(10) after the load's write_ctx",
          at_ctx != SIZE_MAX && at_stop != SIZE_MAX && at_ctx < at_stop &&
              Pos(f.w.calls, "start(10)", at_stop) != SIZE_MAX);
    j.act = nullptr;
    f.Fights(1);
    Check("(t16c r2) the next cut: n 1", !j.ns.empty() && j.ns.back() == 1);
  }
  {
    // (r3) BLK-1's separating row: a kOk load (CanLoad forced) at a cut whose own block is NOT filled (not parked),
    // then RetireForTest: false, no stop (BlockOf(open_) would be frame 3's block, filled).
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(4);
    f.w.park = Park::kTimeout;
    f.w.force_can_load = true;
    RbLoad r = RbLoad::kNotAtCut;
    bool ok = true, filled5 = true;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n != 5) return;
      const HostBlock* b = d.BlockOf(5);
      filled5 = b != nullptr && b->filled;
      r = d.LoadFrame(3);
      ok = d.RetireForTest();
    };
    f.Fights(1);
    Check("(t16c r3) precondition: block 5 not filled, LoadFrame(3) kOk", !filled5 && r == RbLoad::kOk);
    Check("(t16c r3) RetireForTest after a load at a cut not filled: false, no stop, retired_by_test 0",
          !ok && CountOf(f.w.calls, "stop") == 0 && f.d->Totals().retired_by_test.load() == 0);
  }
  {
    // (r4) GUARDS: RetireForTest false and no op at a cut not filled, outside the cut, on another thread, closing,
    // dead.
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(3);
    f.w.calls.clear();
    Check("(t16c r4) outside the cut: false, no call, ring kept", !f.d->RetireForTest() && f.w.calls.empty() &&
                                                                     f.d->RingSize() == 3);
    bool unfilled = true, other = true, closing = true, dead = true, put_dead = true;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n == 4) unfilled = d.RetireForTest();
      if (n == 5) {
        W->caller = 99;
        other = d.RetireForTest();
        W->caller = kCaller;
      }
      if (n == 6) {
        d.Close();
        closing = d.RetireForTest();
      }
    };
    f.w.park = Park::kTimeout;
    f.Fights(1);  // n 4: not filled
    f.w.park = Park::kParked;
    f.Fights(2);  // n 5: another thread; n 6: closing
    Check("(t16c r4) at a cut not filled: false", !unfilled);
    Check("(t16c r4) on another thread than the cut's: false", !other);
    Check("(t16c r4) closing: false", !closing);
    Check("(t16c r4) no stop in any of them, retired_by_test 0", CountOf(f.w.calls, "stop") == 0 &&
                                                                    f.d->Totals().retired_by_test.load() == 0);
    Fixture g;
    FakeJudge k;
    g.d->SetJudge(&k);
    g.Fights(4);
    std::vector<uint8_t> bytes(sizeof(FakeCtx), 0x5A);
    k.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n != 5) return;
      W->on_load = [] { W->enabled = false; };
      d.LoadFrame(3);
      dead = d.RetireForTest();
      put_dead = d.PutBackCtx(bytes.data(), bytes.size());
    };
    g.Fights(1);
    Check("(t16c r4) dead: RetireForTest false, PutBackCtx false, terminate(71) the last call",
          g.d->Dead() && !dead && !put_dead && LastCall() == "terminate(71)");
  }
  {
    // (w) WindowReasons (Z7). m5: FakeFrameLog has overflow 1 at frame 2; marks set directly (FakeMark keeps only
    // kept frames); frames 3-8 carry reasons 1-6, frame 10 reason 3 (the exclusive-to row's only reason at `to`).
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(9);
    for (uint32_t r = 1; r <= 6; ++r) f.w.marks[2 + r] = r;
    f.w.marks[10] = 3;
    uint32_t all = 0, over = 0, one = 0, at_to = 0, bit7 = 0, reversed = 1, other = 1;
    size_t logs_all = 0, calls_rev = 1, peeks7 = 0;
    bool peek1 = false, peek0 = true;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n != 10) return;
      size_t c0 = W->calls.size();
      all = d.WindowReasons(3, 8);
      const std::vector<std::string> made(W->calls.begin() + std::ptrdiff_t(c0), W->calls.end());
      logs_all = CountPrefix(made, "frame_log(");
      over = d.WindowReasons(2, 2);
      one = d.WindowReasons(3, 3);
      at_to = d.WindowReasons(9, 10);
      c0 = W->calls.size();
      reversed = d.WindowReasons(5, 3);
      calls_rev = W->calls.size() - c0;
      W->caller = 99;
      other = d.WindowReasons(3, 8);
      W->caller = kCaller;
      doa4::rb::NoteWindowChanged();
      const size_t p0 = CountPeeks();
      bit7 = d.WindowReasons(9, 9);
      peeks7 = CountPeeks() - p0;
      peek1 = d.PeekChanged();
      doa4::rb::TakeWindowChanged();
      peek0 = d.PeekChanged();
    };
    f.Fights(1);
    std::printf("  (t16c w) masks: all=%02X over=%02X one=%02X at_to=%02X bit7=%02X reversed=%02X other=%02X\n", all,
                over, one, at_to, bit7, reversed, other);
    Check("(t16c w) frames 3-8 with reasons 1-6: bits 1-6 (0x7E), six frame_log calls", all == 0x7Eu && logs_all == 6);
    Check("(t16c w) frame 2 (overflow 1): bit 0 (0x01)", over == 0x01u);
    Check("(t16c w) one frame (3, 3): bit 1 (0x02): `to` inclusive", one == 0x02u);
    Check("(t16c w) (9, 10), the only reason at frame 10: bit 3 (0x08)", at_to == 0x08u);
    Check("(t16c w) the window-changed flag set: bit 7 (0x80), peeked once", bit7 == 0x80u && peeks7 == 1);
    Check("(t16c w) GUARD: from > to: 0, nothing called", reversed == 0 && calls_rev == 0);
    Check("(t16c w) another thread than the cut's: 0", other == 0);
    Check("(t16c w) PeekChanged: true with the flag set, false after the take", peek1 && !peek0);
    f.w.calls.clear();
    Check("(t16c w) GUARD: outside the cut: 0, nothing called", f.d->WindowReasons(3, 8) == 0 && f.w.calls.empty());
  }
  {
    // (c) CutCtx / PutBackCtx (Z8, m13): the cut's context and size; the bytes reach write_ctx with the cut's context
    // (m5: FakeWriteCtx records no pointer, so the fixture's ctx buffer is read); a wrong n, another thread and
    // outside the cut write nothing.
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(2);
    std::vector<uint8_t> bytes(sizeof(FakeCtx), 0xA5);
    const uint8_t* ctx_ptr = nullptr;
    size_t ctx_n = 0, calls_bad = 99, calls_ok = 0;
    bool bad = true, badc = true, ok = false, kept = false, now = false;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n != 3) return;
      ctx_ptr = d.CutCtx();
      ctx_n = d.CutCtxBytes();
      const std::vector<uint8_t> before(f.ctx.b, f.ctx.b + sizeof f.ctx.b);
      size_t c0 = W->calls.size();
      bad = d.PutBackCtx(bytes.data(), bytes.size() - 1);
      W->caller = 99;
      badc = d.PutBackCtx(bytes.data(), bytes.size());
      W->caller = kCaller;
      calls_bad = W->calls.size() - c0;
      kept = std::vector<uint8_t>(f.ctx.b, f.ctx.b + sizeof f.ctx.b) == before;
      c0 = W->calls.size();
      ok = d.PutBackCtx(bytes.data(), bytes.size());
      calls_ok = W->calls.size() - c0;
      now = std::vector<uint8_t>(f.ctx.b, f.ctx.b + sizeof f.ctx.b) == bytes;
    };
    f.Fights(1);
    Check("(t16c c) CutCtx is the cut's context, CutCtxBytes its size (96)",
          ctx_ptr == reinterpret_cast<const uint8_t*>(&f.ctx) && ctx_n == sizeof(FakeCtx));
    Check("(t16c c) PutBackCtx(bytes, 96): true, one write_ctx, the cut's context holds the bytes",
          ok && calls_ok == 1 && f.w.calls.size() > 0 && Pos(f.w.calls, "write_ctx") != SIZE_MAX && now);
    Check("(t16c c) GUARD: n 95 and another thread: false, nothing written", !bad && !badc && calls_bad == 0 && kept);
    f.w.calls.clear();
    Check("(t16c c) GUARD: outside the cut: CutCtx null, CutCtxBytes 0, PutBackCtx false, nothing called",
          f.d->CutCtx() == nullptr && f.d->CutCtxBytes() == 0 && !f.d->PutBackCtx(bytes.data(), bytes.size()) &&
              f.w.calls.empty());
  }
  {
    // T18-0 (R397 J-F1): PutBackCtx while closing (Close called inside the cut, on its thread: the closing flag set,
    // its wait timed out). True, one write_ctx, the cut's context holds the bytes: the judge's steps 13-14 finish once
    // begun. Dead stays false: the (t16c r4) row.
    Fixture f;
    FakeJudge j;
    f.d->SetJudge(&j);
    f.Fights(2);
    std::vector<uint8_t> bytes(sizeof(FakeCtx), 0x3C);
    bool closing = false, ok = false, now = false;
    size_t writes = 99;
    j.act = [&](uint32_t n, uint64_t, Driver& d) {
      if (n != 3) return;
      d.Close();
      closing = d.Closing();
      const size_t c0 = W->calls.size();
      ok = d.PutBackCtx(bytes.data(), bytes.size());
      writes = size_t(std::count(W->calls.begin() + c0, W->calls.end(), std::string("write_ctx")));
      now = std::vector<uint8_t>(f.ctx.b, f.ctx.b + sizeof f.ctx.b) == bytes;
    };
    f.Fights(1);
    Check("(t18-0 c) closing inside the cut (precondition)", closing);
    Check("(t18-0 c) PutBackCtx while closing: true, one write_ctx, the cut's context holds the bytes",
          ok && writes == 1 && now);
  }
  for (int on = 1; on >= 0; --on) {
    // (s) SetSkipNvForTest (Z16 (f), RZ-3, m2): the (n f) fixture's kOk LoadFrame(2). On: no write_nv, nv_restored
    // unchanged, no "[rb] nv restored" line, the load line's nv_restored=0; write_ctx once and the context is frame
    // 2's. Off (GUARD): write_nv once per nv_restore row of frame 2 (row 12: 1).
    Fixture f;
    IdleKind2(f, 0x2222);
    NvFights(f, 4);
    IdleKind2(f, 0x9999);
    f.w.nv_live[kNvId] = NvPattern(77);
    const HostBlock b2 = Copy(f.d->BlockOf(2));
    size_t want_nv = 0;
    for (const auto& row : b2.rows) want_nv += row.nv_restore ? 1 : 0;
    f.d->SetSkipNvForTest(on != 0);
    f.w.calls.clear();
    f.w.lines.clear();
    const uint64_t restored0 = f.d->Totals().nv_restored.load();
    const RbLoad r = LoadInsideNextCut(f, 2);
    const bool ctx_f = std::vector<uint8_t>(f.ctx.b, f.ctx.b + sizeof f.ctx.b) == b2.ctx && !b2.ctx.empty();
    if (on != 0) {
      Check("(t16c s) skip on: kOk, no write_nv, nv_restored unchanged, no nv restored line, load line nv_restored=0",
            r == RbLoad::kOk && CountPrefix(f.w.calls, "write_nv(") == 0 &&
                f.d->Totals().nv_restored.load() == restored0 && !HasLine("[rb] nv restored") &&
                HasLine(" nv_restored=0 total_us="));
      Check("(t16c s) skip on: write_ctx once, the context is frame 2's",
            CountOf(f.w.calls, "write_ctx") == 1 && ctx_f);
    } else {
      Check("(t16c s) GUARD: skip off: kOk, write_nv once per nv_restore row (1), nv_restored +1, its line",
            r == RbLoad::kOk && want_nv == 1 && CountPrefix(f.w.calls, "write_nv(") == want_nv &&
                f.d->Totals().nv_restored.load() == restored0 + 1 && HasLine("[rb] nv restored id=12") && ctx_f);
    }
  }
}

// ---- (m) LoadCut (online rollback parked cut outside Driver::Cut) --------------------------------------------------
void TestLoadCut() {
  Group("(m) LoadCut: park retry, refusal when still unparked, closing refusal, and post-load callback while parked");
  // 1. Refuses when park_others returns kTimeout twice (never calls ops_.load, calls cut_end, leaves InCut()==false).
  {
    Fixture f;
    f.Fights(5);
    f.w.calls.clear();
    f.w.park = Park::kTimeout;
    bool cb_called = false;
    auto cb = [](void* u) -> bool {
      *static_cast<bool*>(u) = true;
      return true;
    };
    const RbLoad r = f.d->LoadCut(&f.ctx, sizeof f.ctx, 3, cb, &cb_called);
    Check("(m) LoadCut unparked twice: returns kNotLoadable, no load(), no callback, calls cut_end, InCut()==false",
          r == RbLoad::kNotLoadable && !cb_called && Pos(f.w.calls, "load(3)") == SIZE_MAX &&
              CountOf(f.w.calls, "park") == 2 && CountOf(f.w.calls, "cut_end") == 1 && !f.d->InCut());
  }
  // 2. Succeeds on second park retry: first park_others returns kTimeout, second returns kParked -> calls LoadFrame
  //    and invokes after_load while InCut() is still true (before cut_end).
  {
    Fixture f;
    f.Fights(5);
    f.w.calls.clear();
    int park_calls = 0;
    f.w.park = Park::kTimeout;
    f.w.on_park = [&] {
      ++park_calls;
      if (park_calls == 1) f.w.park = Park::kParked;  // second call returns kParked
    };
    struct CbState {
      Driver* d = nullptr;
      bool ran = false;
      bool in_cut = false;
      size_t cut_ends_before = 99;
      std::vector<std::string>* calls = nullptr;
    } st{f.d, false, false, 99, &f.w.calls};
    auto cb = [](void* u) -> bool {
      auto* s = static_cast<CbState*>(u);
      s->ran = true;
      s->in_cut = s->d->InCut();
      s->cut_ends_before = CountOf(*s->calls, "cut_end");
      return true;
    };
    const RbLoad r = f.d->LoadCut(&f.ctx, sizeof f.ctx, 3, cb, &st);
    Check("(m) LoadCut succeeds on 2nd park retry: returns kOk, load(3) ran, callback ran inside cut before cut_end",
          r == RbLoad::kOk && CountOf(f.w.calls, "park") == 2 && Pos(f.w.calls, "load(3)") != SIZE_MAX &&
              st.ran && st.in_cut && st.cut_ends_before == 0 && CountOf(f.w.calls, "cut_end") == 1 && !f.d->InCut());
  }
  // 3. Respects Close(): returns kNotAtCut without calling cut_begin.
  {
    Fixture f;
    f.Fights(5);
    f.d->Close();
    f.w.calls.clear();
    const RbLoad r = f.d->LoadCut(&f.ctx, sizeof f.ctx, 3);
    Check("(m) LoadCut while closing: returns kNotAtCut without calling cut_begin",
          r == RbLoad::kNotAtCut && Pos(f.w.calls, "cut_begin") == SIZE_MAX && !f.d->InCut());
  }
}

void TestMode2GuestStacks() {
  Group("(mode2) Mode 2 direct guest-stack save & restore in HostBlock");
  constexpr uint32_t kStk1 = 0x7010F800u;
  constexpr uint32_t kStk1Len = 0x800u;
  constexpr uint32_t kStk2 = 0x7020FC00u;
  constexpr uint32_t kStk2Len = 0x400u;
  auto collector = [](const void*, size_t, const ThreadRow*, size_t, const uint32_t*, const uint8_t*, size_t,
                      std::vector<doa4::rb::GuestStackRange>* out) -> bool {
    out->clear();
    out->push_back(doa4::rb::GuestStackRange{kStk1, 0, kStk1Len});
    out->push_back(doa4::rb::GuestStackRange{kStk2, 0, kStk2Len});
    return true;
  };
  // 1. Saves stack slices into HostBlock and restores them on LoadCut.
  {
    DriverOps ops = Ops();
    ops.collect_guest_stacks = collector;
    World w;
    W = &w;
    w.registry = {kRecA};
    w.mem[kRecA].assign(doa4::rb::kFiberRecordBytes, 0x11u);
    w.mem[kStk1].assign(kStk1Len, 0xA1u);
    w.mem[kStk2].assign(kStk2Len, 0xB2u);
    Driver d(ops, DriverConfig{});
    D = &d;
    FakeCtx ctx{};
    std::memset(&ctx, 0x33, sizeof ctx);
    d.Cut(&ctx, sizeof ctx, true, 100);
    // Mutate stacks on frame 2, then load frame 1.
    w.mem[kStk1].assign(kStk1Len, 0xEEu);
    w.mem[kStk2].assign(kStk2Len, 0xFFu);
    d.Cut(&ctx, sizeof ctx, true, 101);
    const HostBlock* b1 = d.BlockOf(1);
    Check("(mode2) frame 1 block holds both guest stack slices",
          b1 != nullptr && b1->filled && b1->guest_stacks.size() == 2 &&
              b1->guest_stack_bytes.size() == kStk1Len + kStk2Len && b1->StackBytes() >= kStk1Len + kStk2Len);
    w.calls.clear();
    const RbLoad r = d.LoadCut(&ctx, sizeof ctx, 1);
    Check("(mode2) LoadCut restores both guest stack slices byte-for-byte after fiber records",
          r == RbLoad::kOk && w.mem[kStk1] == std::vector<uint8_t>(kStk1Len, 0xA1u) &&
              w.mem[kStk2] == std::vector<uint8_t>(kStk2Len, 0xB2u) &&
              Pos(w.calls, "write_guest(40001000)") < Pos(w.calls, "write_guest(7010F800)") &&
              Pos(w.calls, "write_guest(7010F800)") < Pos(w.calls, "write_guest(7020FC00)"));
  }
  // 2. Uncommitted guest stack at LoadFrame refuses cleanly before DrainGpu.
  {
    DriverOps ops = Ops();
    ops.collect_guest_stacks = collector;
    World w;
    W = &w;
    w.registry = {kRecA};
    w.mem[kRecA].assign(doa4::rb::kFiberRecordBytes, 0x11u);
    w.mem[kStk1].assign(kStk1Len, 0xA1u);
    w.mem[kStk2].assign(kStk2Len, 0xB2u);
    Driver d(ops, DriverConfig{});
    D = &d;
    FakeCtx ctx{};
    d.Cut(&ctx, sizeof ctx, true, 100);
    d.Cut(&ctx, sizeof ctx, true, 101);
    w.uncommitted = {kStk2};
    w.calls.clear();
    const RbLoad r = d.LoadCut(&ctx, sizeof ctx, 1);
    Check("(mode2) uncommitted guest stack refuses LoadFrame before DrainGpu/Load",
          r == RbLoad::kNotLoadable && Pos(w.calls, "drain(100)") == SIZE_MAX && Pos(w.calls, "load(1)") == SIZE_MAX);
  }
  // 3. Batched guest_ranges_committed fast path & fallback on uncommitted record/stack.
  {
    static size_t batch_calls = 0;
    batch_calls = 0;
    DriverOps ops = Ops();
    ops.collect_guest_stacks = collector;
    ops.guest_ranges_committed = [](const doa4::rb::GuestRange* ranges, size_t count) -> bool {
      ++batch_calls;
      for (size_t i = 0; i < count; ++i) {
        if (!FakeCommitted(ranges[i].addr, ranges[i].size)) return false;
      }
      return true;
    };
    World w;
    W = &w;
    w.registry = {kRecA, kRecC};
    w.mem[kRecA].assign(doa4::rb::kFiberRecordBytes, 0x11u);
    w.mem[kRecC].assign(doa4::rb::kFiberRecordBytes, 0x22u);
    w.mem[kStk1].assign(kStk1Len, 0xA1u);
    w.mem[kStk2].assign(kStk2Len, 0xB2u);
    Driver d(ops, DriverConfig{});
    D = &d;
    FakeCtx ctx{};
    d.Cut(&ctx, sizeof ctx, true, 100);
    d.Cut(&ctx, sizeof ctx, true, 101);
    const size_t calls_before_load = batch_calls;
    const RbLoad ok = d.LoadCut(&ctx, sizeof ctx, 1);
    Check("(mode2) batched guest_ranges_committed used in BuildBlock and LoadFrame (1 call on Load)",
          ok == RbLoad::kOk && calls_before_load == 4 && batch_calls == 5);
    // Re-cut frame 2, mark kRecC uncommitted, and verify fallback logs and increments records_uncommitted.
    d.Cut(&ctx, sizeof ctx, true, 101);
    w.uncommitted = {kRecC};
    const RbLoad fail_r = d.LoadCut(&ctx, sizeof ctx, 1);
    Check("(mode2) batched guest_ranges_committed failure falls back to exact record refusal counter",
          fail_r == RbLoad::kNotLoadable && d.Totals().records_uncommitted.load() == 1);
  }
}

}  // namespace

int main() {
  TestRing();
  TestRefusals();
  TestOk();
  TestFights();
  TestCutOrder();
  TestFatal();
  TestClosing();
  TestThreeHops();
  TestSmoke();
  TestBlockAndLine();
  TestR216();
  TestFix1();
  TestT15gF1();
  TestT15gFix2();
  TestT15f();
  TestT15fFix2();
  TestT16c();
  TestLoadCut();
  TestMode2GuestStacks();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
