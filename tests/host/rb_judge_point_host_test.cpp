// Host test of the judge's point procedure (plan T16; T16d brief Z21-Z30 and its S5 check BLK-1 to BLK-6, m1-m23;
// ledger R292, R293): src/rollback/rb_judge_point.cpp (PointJudge) on the REAL Driver (src/rollback/rb_driver.cpp)
// over fake DriverOps in rb_driver_host_test.cpp's form, and fake JudgeOps over one fake page store.
//
// The fakes (BLK-4, m23): the page store maps a key to a 4096-byte page (committed or not). It has two write routes:
// GameWrite (the game's, called by the test between cuts and from hooks) copies a LISTED page's bytes into the open
// frame's log at its first write in that frame (the SDK's miss), unless the fake miss drop is on; the page_ptr route
// (the judge's put-back, the driver's write_guest) marks nothing, as SavePtr writes bypass the miss. The fake Load(F)
// restores, for each key some kept frame from F on copied, the earliest such copy (mask bytes only for a masked key),
// drops the frames above F with their detector counts and reopens F at zero (savestate.h:195-200, :412-415). The fake
// load_fibers writes [rsp_F, base) and the six fields from the driver's snapshot. Closing mid-hook is a fake op
// calling Driver::Close (FakeSleep adds 1000 us, so Close's 500 ms wait ends); the fake Disable takes effect at the
// cut's CutEnd, so a close inside LoadFrame is seen as closing, not as a fatal disable.
// Every judge op and the driver's drain, load, load_fibers, write_guest, write_nv, write_ctx, stop, start, frame_log and
// frame_line append their name to one call log (consecutive repeats printed "name xN"); order rows compare a cut's
// slice of it in full. Each row names the likeliest wrong version it separates; GUARDS (rows a do-nothing stub
// already passes) are named so in their group's text.
// Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#include "../../src/rollback/rb_judge_point.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <thread>
#include <type_traits>
#include <vector>

using namespace doa4::rb;
using namespace doa4::rb::judge;
using rex::savestate::FreeRunningRange;
using rex::savestate::GpuDrain;
using rex::savestate::LoadResult;
using rex::savestate::ThreadRow;

namespace {

int g_checks = 0, g_failures = 0;
void Check(const std::string& what, bool ok) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::printf("FAIL %s\n", what.c_str());
    std::fflush(stdout);
  }
}
template <typename A, typename B>
void CheckEq(const std::string& what, const A& got, const B& want) {
  const bool ok = got == want;
  Check(what, ok);
  if (!ok) {
    if constexpr (std::is_convertible_v<A, std::string>) {
      std::printf("  got:  %s\n  want: %s\n", std::string(got).c_str(), std::string(want).c_str());
    } else {
      std::printf("  got: %lld want: %lld\n", static_cast<long long>(got), static_cast<long long>(want));
    }
  }
}
void Group(const char* name) { std::printf("-- %s\n", name); }

constexpr uint32_t kCaller = 7;
// Listed keys (ascending): two whole guest keys, one uncommitted key, the vblank key (masked: bytes 0-0x7FF), three
// physical keys (two consecutive, one apart: m10).
constexpr uint32_t kL1 = 0x40010u, kL3 = 0x40013u, kU = 0x40020u, kL2 = 0x831A7u;
constexpr uint32_t kP1 = 0xA0100u, kP2 = 0xA0101u, kP3 = 0xA0105u;
// Outside keys (JudgeConfig::outside = [0x50000, 0x50004) and [0xA0200, 0xA0202)): 0x50002 is not committed.
constexpr uint32_t kO0 = 0x50000u, kO1 = 0x50001u, kO2 = 0x50002u, kO3 = 0x50003u, kQ0 = 0xA0200u, kQ1 = 0xA0201u;
constexpr uint32_t kRecA = 0x50000100u;  // a fiber record on an outside page (m1)
constexpr uint32_t kRecB = 0x40013F00u;  // a record on a listed whole page that crosses into 0x40014 (unlisted)
constexpr uint32_t kRecBPage2 = 0x40014u;
constexpr uint32_t kAllowed = 0x50001010u;  // the register's range (outside page 0x50001), 4 bytes
const char* const kUptime = "KeTimeStampBundle uptime";
// T17b (R329): the fake D3D device (jp2a's), so its vblank record is device + 15600 = 0x400044F0 (page 0x40004, neither
// listed nor outside in Small()); BuildWorld writes the device pointer at kD3dDevicePtr and the callback at +15596.
constexpr uint32_t kDevice = 0x40000800u;

using PageBytes = std::array<uint8_t, 4096>;
using Mask = std::array<uint8_t, 512>;
struct Page {
  PageBytes b{};
  bool committed = true;
};
struct FakeFlow {
  FlowStack fs;
  std::array<uint8_t, 512> mem{};
};
struct FakeCtx {
  uint8_t b[96];
};

void E1(void*) {}
void E2(void*) {}
int g_arg1 = 1, g_arg2 = 2;

struct World {
  std::vector<std::pair<std::string, int>> jl;  // the call log
  std::function<void(const std::string&)> on_call;
  // the fake SDK log and switch
  bool enabled = true, started = false, cut_held = false, disable_pending = false;
  uint32_t open = 0, window = 10;
  std::deque<uint32_t> kept;
  std::map<uint32_t, uint32_t> marks;
  std::map<uint32_t, std::map<uint32_t, PageBytes>> pre;  // frame -> key -> the page at its first game write there
  std::map<uint32_t, uint32_t> det, overflow;
  bool flag = false;       // the window-changed flag (take and peek)
  bool miss_drop = false;  // the fake SetMissDropForTest (control (a)); GameWrite honours it
  std::set<uint32_t> dropped;  // keys a miss drop skipped: not re-armed until Stop/Start (T16a report, R287)
  uint64_t skip_serial = 0;    // the fake SetSkipStackForTest (control (c)); the fake load_fibers honours it
  GpuDrain drv_drain = GpuDrain::kIdle, jdrain = GpuDrain::kIdle;
  bool has_forced_load = false;
  LoadResult forced_load = LoadResult::kOk;
  bool can_load_fibers = true, load_fibers_ok = true;
  Park park = Park::kParked;
  std::vector<ThreadRow> census;
  uint32_t caller = kCaller;
  int terminated = -1;
  // the page store
  std::map<uint32_t, Page> pages;
  std::vector<uint32_t> listed;
  std::map<uint32_t, Mask> masks;
  std::set<uint32_t> load_skip;  // keys the fake load leaves as they are (a load that fails to restore them)
  bool load_whole = false;       // the fake load writes masked keys whole (BLK-6 (ii))
  std::set<uint32_t> page_ptr_keys;
  std::map<uint32_t, int> page_ptr_count;  // T18-0 (R398 (7), R399 B3): page_ptr calls per key (the set gives 0 or 1)
  std::set<uint32_t> ptr_null;  // keys whose page_ptr answers null (a record read that fails)
  std::map<uint32_t, int> fault;  // key -> the guarded_copy of that key (1 = first) that faults
  std::map<uint32_t, int> guarded_count;
  std::vector<uint32_t> registry;
  bool skip_record_write = false, skip_ctx_write = false, skip_drv_nv = false;  // once each, inside LoadFrame
  // flows and counters
  std::deque<FakeFlow> flows;
  bool load_from_now = false, load_skip_field = false;
  bool copy_flows_ok = true;
  FiberRefusal copy_flows_why = FiberRefusal::kRunningOther;
  bool put_back_ok = true, put_back_skip_owner = false;
  FiberStats stats{};
  uint64_t made = 0, freed = 0;
  std::vector<HostFiberEntry> host;
  std::map<uint32_t, std::vector<uint8_t>> nv;
  bool jcopy_nv_ok = true, jwrite_nv_ok = true;
  std::vector<FreeRunningRange> fr;
  bool alloc_null = false;
  std::vector<std::unique_ptr<uint8_t[]>> allocs;
  std::vector<std::pair<uint32_t, uint32_t>> invalidates;
  bool invalidate_ok = true;
  uint64_t now = 1000;
  std::vector<std::string> lines;
  // T17b: the host-only threads' guest stacks the fake host_stacks op answers (each call), and its skipped count
  std::vector<HostStack> hstacks;
  uint32_t hstacks_skipped = 0;
};
World* W = nullptr;
Driver* D = nullptr;

void Note(const std::string& c) {
  if (!W->jl.empty() && W->jl.back().first == c) {
    ++W->jl.back().second;
  } else {
    W->jl.push_back({c, 1});
  }
  if (W->on_call) W->on_call(c);
}
size_t Mark() {
  W->jl.push_back({"|", 1});
  return W->jl.size();
}
std::string Joined(size_t from) {
  std::string s;
  for (size_t i = from; i < W->jl.size(); ++i) {
    if (!s.empty()) s += ' ';
    s += W->jl[i].first;
    if (W->jl[i].second > 1) s += " x" + std::to_string(W->jl[i].second);
  }
  return s;
}
bool Covered(const Mask& m, size_t i) { return ((m[i >> 3] >> (i & 7)) & 1) != 0; }
bool Listed(uint32_t key) { return std::find(W->listed.begin(), W->listed.end(), key) != W->listed.end(); }
bool Kept(uint32_t f) { return std::find(W->kept.begin(), W->kept.end(), f) != W->kept.end(); }
bool Committed(uint32_t key) {
  auto it = W->pages.find(key);
  return it != W->pages.end() && it->second.committed;
}
uint8_t& Byte(uint32_t address) { return W->pages[address >> 12].b[address & 0xFFFu]; }
// The game's write route (BLK-4): the SDK's miss copies a listed page into the open frame's log at its first write.
void GameWrite(uint32_t address, uint8_t v) {
  const uint32_t key = address >> 12;
  if (W->started && Listed(key) && W->pre[W->open].count(key) == 0) {
    if (W->miss_drop || W->dropped.count(key) != 0) {
      W->dropped.insert(key);  // no copy, and quiet until the log stops (SDK ClaimAndCopy's drop, Rearm skips it)
    } else {
      W->pre[W->open][key] = W->pages[key].b;
    }
  }
  Byte(address) = v;
}

// ---- fake DriverOps --------------------------------------------------------------------------------------------------
bool FEnabled() { return W->enabled; }
void FStart(uint32_t window) {
  Note("start");
  if (!W->enabled || W->started) return;
  W->started = true;
  W->window = window;
  W->open = 0;
  W->kept.clear();
  W->marks.clear();
  W->pre.clear();
  W->dropped.clear();
}
void FStop() {
  Note("stop");
  W->started = false;
  W->kept.clear();
  W->marks.clear();
  W->pre.clear();
  W->dropped.clear();
  W->open = 0;
}
void FBoundary(uint32_t f) {
  if (!W->started) return;
  if (f != W->open + 1) {
    W->kept.clear();
    W->marks.clear();
    W->pre.clear();
  }
  W->open = f;
  W->kept.push_back(f);
  while (W->kept.size() > W->window) {
    W->marks.erase(W->kept.front());
    W->pre.erase(W->kept.front());
    W->kept.pop_front();
  }
}
bool FCanLoad(uint32_t f) {
  if (!W->started || !Kept(f)) return false;
  for (uint32_t k : W->kept) {
    if (k >= f && W->marks.count(k) != 0) return false;
  }
  return true;
}
LoadResult FLoad(uint32_t f) {
  Note("load");
  if (W->has_forced_load) return W->forced_load;
  if (!W->started) return LoadResult::kNotStarted;
  if (!FCanLoad(f)) return LoadResult::kNotLoadable;
  std::map<uint32_t, PageBytes> img;  // key -> the earliest copy from a kept frame >= f
  for (uint32_t g : W->kept) {
    if (g < f) continue;
    for (const auto& [key, bytes] : W->pre[g]) img.emplace(key, bytes);
  }
  for (const auto& [key, src] : img) {
    if (W->load_skip.count(key) != 0) continue;
    Page& p = W->pages[key];
    auto m = W->masks.find(key);
    if (m != W->masks.end() && !W->load_whole) {
      for (size_t i = 0; i < 4096; ++i) {
        if (Covered(m->second, i)) p.b[i] = src[i];
      }
    } else {
      p.b = src;
    }
  }
  while (!W->kept.empty() && W->kept.back() > f) {
    W->marks.erase(W->kept.back());
    W->pre.erase(W->kept.back());
    W->det.erase(W->kept.back());
    W->kept.pop_back();
  }
  W->pre[f].clear();
  W->det[f] = 0;  // the reopened frame starts at zero (BLK-1)
  W->open = f;
  return LoadResult::kOk;
}
void FMark(uint32_t f, uint32_t reason) {
  if (reason != 0 && Kept(f) && W->marks.count(f) == 0) W->marks[f] = reason;
}
bool FCutBegin() {
  if (!W->enabled || W->cut_held) return false;
  W->cut_held = true;
  return true;
}
void FCutEnd() {
  W->cut_held = false;
  if (W->disable_pending) {
    W->disable_pending = false;
    W->enabled = false;
  }
}
GpuDrain FDrain(uint32_t) {
  Note("drv_drain");
  return W->drv_drain;
}
void FFrameLog(uint32_t f, FrameLog* out) {
  Note("frame_log");
  *out = FrameLog{};
  out->not_loadable = W->marks.count(f) ? W->marks[f] : 0;
  out->overflow = W->overflow.count(f) ? W->overflow[f] : 0;
}
Park FPark(ThreadRow* rows, size_t* n, ParkStats* stats) {
  size_t i = 0;
  for (; i < W->census.size() && i < *n; ++i) rows[i] = W->census[i];
  *n = i;
  if (stats != nullptr) *stats = ParkStats{};
  return W->park;
}
uint32_t FCaller() { return W->caller; }
bool FSaveFibers(FiberSnapshot* out) {
  out->flows.clear();
  for (FakeFlow& ff : W->flows) {
    FiberSnapshot::Flow fl;
    fl.flow = &ff.fs;
    fl.serial = ff.fs.serial;
    fl.rsp = ff.fs.rsp;
    fl.owner = ff.fs.owner.load(std::memory_order_relaxed);
    fl.user_flag = ff.fs.user_flag;
    fl.entry = ff.fs.entry;
    fl.arg = ff.fs.arg;
    const uint8_t* lo = reinterpret_cast<const uint8_t*>(ff.fs.rsp);
    fl.stack.assign(lo, lo + (ff.fs.base - ff.fs.rsp));
    out->flows.push_back(std::move(fl));
  }
  return true;
}
bool FCanLoadFibers(const FiberSnapshot&, FiberRefusal* why) {
  if (why != nullptr) *why = W->can_load_fibers ? FiberRefusal::kNone : FiberRefusal::kRunningOther;
  return W->can_load_fibers;
}
bool FLoadFibers(const FiberSnapshot& s, FiberRefusal* why) {
  Note("load_fibers");
  if (!W->load_fibers_ok) {
    if (why != nullptr) *why = FiberRefusal::kRunningOther;
    return false;
  }
  for (const FiberSnapshot::Flow& fl : s.flows) {
    FlowStack* fs = fl.flow;
    uintptr_t from = fl.rsp;
    if (W->load_from_now && fs->rsp > from) from = fs->rsp;  // the wrong load: writes from the present rsp
    // rb_fiber's skip-stack seam (control (c)): keyed on the snapshot serial; the stack is skipped, the fields written.
    if (W->skip_serial == 0 || fl.serial != W->skip_serial)
      std::memcpy(reinterpret_cast<void*>(from), fl.stack.data() + (from - fl.rsp), fs->base - from);
    fs->rsp = fl.rsp;
    fs->serial = fl.serial;
    fs->owner.store(fl.owner, std::memory_order_relaxed);
    if (!W->load_skip_field) fs->user_flag = fl.user_flag;
    fs->entry = fl.entry;
    fs->arg = fl.arg;
  }
  return true;
}
size_t FRecords(uint32_t* out, size_t cap) {
  for (size_t i = 0; i < W->registry.size() && i < cap; ++i) out[i] = W->registry[i];
  return W->registry.size();
}
bool FGuestCommitted(uint32_t a, uint32_t n) {
  if (n == 0) return false;
  for (uint32_t k = a >> 12; k <= (a + n - 1) >> 12; ++k) {
    if (!Committed(k)) return false;
  }
  return true;
}
bool FReadGuest(uint32_t a, uint8_t* out, uint32_t n) {
  for (uint32_t i = 0; i < n; ++i) out[i] = Byte(a + i);
  return true;
}
void FWriteGuest(uint32_t a, const uint8_t* in, uint32_t n) {
  Note("write_guest");
  if (W->skip_record_write) {
    W->skip_record_write = false;
    return;
  }
  for (uint32_t i = 0; i < n; ++i) Byte(a + i) = in[i];  // the save view's route: marks nothing
}
void FWriteCtx(void* ctx, const uint8_t* bytes, size_t n) {
  Note("write_ctx");
  if (W->skip_ctx_write) {
    W->skip_ctx_write = false;
    return;
  }
  std::memcpy(ctx, bytes, n);
}
bool FCopyNv(uint32_t id, uint8_t* out) {
  auto it = W->nv.find(id);
  if (it == W->nv.end()) return false;
  std::memcpy(out, it->second.data(), it->second.size());
  return true;
}
bool FWriteNv(uint32_t id, const uint8_t* in) {
  Note("drv_write_nv");
  if (W->skip_drv_nv) {
    W->skip_drv_nv = false;
    return true;
  }
  W->nv[id].assign(in, in + rex::savestate::kNvSetBytes);
  return true;
}
void FNop() {}
void FCutPublished() {}
bool FTake() {
  const bool v = W->flag;
  W->flag = false;
  return v;
}
bool FPeek() { return W->flag; }
uint64_t FNow() { return W->now; }
void FSleep() { W->now += 1000; }
void FFightStop(const FightTotals&) {}
void FFrameLine(const FrameLine&) { Note("frame_line"); }
void FLog(int level, const char* text) { W->lines.push_back(std::to_string(level) + " " + text); }
void FDisable() {
  if (W->cut_held) {
    W->disable_pending = true;
    return;
  }
  W->enabled = false;
}
void FTerminate(uint32_t code) { W->terminated = int(code); }

DriverOps DOps() {
  DriverOps o{};
  o.enabled = &FEnabled;
  o.start = &FStart;
  o.stop = &FStop;
  o.boundary = &FBoundary;
  o.can_load = &FCanLoad;
  o.load = &FLoad;
  o.mark_not_loadable = &FMark;
  o.cut_begin = &FCutBegin;
  o.cut_end = &FCutEnd;
  o.drain_gpu = &FDrain;
  o.frame_log = &FFrameLog;
  o.park_others = &FPark;
  o.caller_id = &FCaller;
  o.save_fibers = &FSaveFibers;
  o.can_load_fibers = &FCanLoadFibers;
  o.load_fibers = &FLoadFibers;
  o.fiber_records = &FRecords;
  o.guest_committed = &FGuestCommitted;
  o.read_guest = &FReadGuest;
  o.write_guest = &FWriteGuest;
  o.write_ctx = &FWriteCtx;
  o.copy_nv = &FCopyNv;
  o.write_nv = &FWriteNv;
  o.cut_published = &FCutPublished;
  o.take_changed = &FTake;
  o.peek_changed = &FPeek;
  o.now_us = &FNow;
  o.sleep_1ms = &FSleep;
  o.fight_start = &FNop;
  o.frame_sealed = &FNop;
  o.fight_stop = &FFightStop;
  o.frame_line = &FFrameLine;
  o.log = &FLog;
  o.heap_routing_off = &FNop;
  o.disable = &FDisable;
  o.terminate = &FTerminate;
  return o;
}

// ---- fake JudgeOps ---------------------------------------------------------------------------------------------------
size_t JListedKeys(uint32_t* out, size_t max) {
  Note("listed_keys");
  for (size_t i = 0; out != nullptr && i < W->listed.size() && i < max; ++i) out[i] = W->listed[i];
  return W->listed.size();
}
bool JListedMask(uint32_t key, uint8_t* m) {
  Note("mask");
  auto it = W->masks.find(key);
  if (it == W->masks.end() || !Listed(key)) return false;
  std::memcpy(m, it->second.data(), 512);
  return true;
}
uint8_t* JPagePtr(uint32_t key) {
  Note("page_ptr");
  W->page_ptr_keys.insert(key);
  ++W->page_ptr_count[key];
  if (W->ptr_null.count(key) != 0) return nullptr;
  auto it = W->pages.find(key);
  return it == W->pages.end() ? nullptr : it->second.b.data();
}
// T16 fix 2 (X5): one note a call; each key answered as the old per-key fake did.
void JCommittedKeys(const uint32_t* keys, size_t n, uint8_t* out) {
  Note("committed_keys");
  for (size_t i = 0; i < n; ++i) out[i] = Committed(keys[i]) ? 1 : 0;
}
uint32_t JCommitRun(uint32_t key, uint32_t end, bool* committed) {
  Note("commit_run");
  const bool state = Committed(key);
  uint32_t r = 1;
  while (key + r < end && Committed(key + r) == state) ++r;
  *committed = state;
  return r;
}
bool JGuardedCopy(uint8_t* dst, const uint8_t* src, size_t n) {
  Note("guarded");
  for (auto& [key, p] : W->pages) {
    if (p.b.data() != src) continue;
    const int c = ++W->guarded_count[key];
    auto f = W->fault.find(key);
    if (f != W->fault.end() && f->second == c) return false;
    break;
  }
  std::memcpy(dst, src, n);
  return true;
}
bool JCopyNv(uint32_t id, uint8_t* out) {
  Note("copy_nv");
  if (!W->jcopy_nv_ok) return false;
  return FCopyNv(id, out);
}
bool JWriteNv(uint32_t id, const uint8_t* in) {
  Note("write_nv");
  if (!W->jwrite_nv_ok) return false;
  W->nv[id].assign(in, in + rex::savestate::kNvSetBytes);
  return true;
}
GpuDrain JDrain(uint32_t) {
  Note("jdrain");
  return W->jdrain;
}
bool JInvalidate(uint32_t a, uint32_t n) {
  Note("invalidate");
  W->invalidates.push_back({a, n});
  return W->invalidate_ok;
}
size_t JFreeRunning(FreeRunningRange* out, size_t max) {
  Note("free_running");
  for (size_t i = 0; out != nullptr && i < W->fr.size() && i < max; ++i) out[i] = W->fr[i];
  return W->fr.size();
}
void JMissDrop(uint32_t every) {
  Note("miss_drop");
  W->miss_drop = every != 0;
}
uint32_t JDet(uint32_t f) {
  Note("det");
  return Kept(f) && W->det.count(f) ? W->det[f] : 0;
}
void JForEachFlow(void (*fn)(const FlowStack&, void*), void* ctx) {
  Note("flows");
  for (FakeFlow& ff : W->flows) fn(ff.fs, ctx);
}
bool JCopyFlows(const FiberSnapshot& at_f, std::vector<FlowCopy>* out, FiberRefusal* why) {
  Note("copy_flows");
  out->clear();
  if (!W->copy_flows_ok) {
    if (why != nullptr) *why = W->copy_flows_why;
    return false;
  }
  for (const FiberSnapshot::Flow& fl : at_f.flows) {
    FlowStack* fs = fl.flow;
    FlowCopy c;
    c.flow = fs;
    c.from = std::min(fl.rsp, fs->rsp);
    c.rsp = fs->rsp;
    c.serial = fs->serial;
    c.owner = fs->owner.load(std::memory_order_relaxed);
    c.user_flag = fs->user_flag;
    c.entry = fs->entry;
    c.arg = fs->arg;
    const uint8_t* lo = reinterpret_cast<const uint8_t*>(c.from);
    c.bytes.assign(lo, lo + (fs->base - c.from));
    out->push_back(std::move(c));
  }
  return true;
}
bool JPutBackFlows(const std::vector<FlowCopy>& present, FiberRefusal* why) {
  Note("put_back_flows");
  if (!W->put_back_ok) {
    if (why != nullptr) *why = FiberRefusal::kRunningOther;
    return false;
  }
  for (const FlowCopy& c : present) {
    std::memcpy(reinterpret_cast<void*>(c.from), c.bytes.data(), c.bytes.size());
    c.flow->rsp = c.rsp;
    c.flow->serial = c.serial;
    if (!W->put_back_skip_owner) c.flow->owner.store(c.owner, std::memory_order_relaxed);
    c.flow->user_flag = c.user_flag;
    c.flow->entry = c.entry;
    c.flow->arg = c.arg;
  }
  return true;
}
void JSkipStack(uint64_t serial) {
  Note("skip_stack");
  W->skip_serial = serial;
}
FiberStats JFiberStats() {
  Note("fiber_stats");
  return W->stats;
}
void JEventSums(uint64_t* made, uint64_t* freed) {
  Note("event_sums");
  *made = W->made;
  *freed = W->freed;
}
size_t JHostTable(HostFiberEntry* out, size_t max) {
  Note("host_table");
  for (size_t i = 0; out != nullptr && i < W->host.size() && i < max; ++i) out[i] = W->host[i];
  return W->host.size();
}
uint8_t* JAlloc(size_t bytes) {
  Note("alloc");
  if (W->alloc_null) return nullptr;
  W->allocs.push_back(std::make_unique<uint8_t[]>(bytes));
  return W->allocs.back().get();
}
uint64_t JNow() { return W->now; }
void JLog(int level, const char* text) { W->lines.push_back(std::to_string(level) + " " + text); }
// T17b: the glue's walk answered from the world (the host-only filter itself lives in the glue: not host-testable).
size_t JHostStacks(HostStack* out, size_t max, uint32_t* skipped) {
  Note("host_stacks");
  for (size_t i = 0; out != nullptr && i < W->hstacks.size() && i < max; ++i) out[i] = W->hstacks[i];
  if (skipped != nullptr) *skipped = W->hstacks_skipped;
  return W->hstacks.size();
}
// A big-endian word written byte by byte into the page store (a word may cross a page).
void PutBe32(World& w, uint32_t a, uint32_t v) {
  for (uint32_t i = 0; i < 4; ++i) w.pages[(a + i) >> 12].b[(a + i) & 0xFFFu] = uint8_t(v >> (24 - 8 * i));
}
// The device pointer and its callback word for a device at `device` (T17b's placements).
void PlaceDevice(World& w, uint32_t device, uint32_t callback = kVblankCallback) {
  PutBe32(w, kD3dDevicePtr, device);
  if (device != 0) PutBe32(w, device + kVblankCallbackOffset, callback);
}

JudgeOps JOps() {
  JudgeOps o{};
  o.listed_keys = &JListedKeys;
  o.listed_mask = &JListedMask;
  o.page_ptr = &JPagePtr;
  o.committed_keys = &JCommittedKeys;
  o.commit_run = &JCommitRun;
  o.guarded_copy = &JGuardedCopy;
  o.copy_nv = &JCopyNv;
  o.write_nv = &JWriteNv;
  o.drain_gpu = &JDrain;
  o.invalidate_gpu = &JInvalidate;
  o.free_running = &JFreeRunning;
  o.set_miss_drop = &JMissDrop;
  o.detector_count = &JDet;
  o.for_each_saved_flow = &JForEachFlow;
  o.copy_flows = &JCopyFlows;
  o.put_back_flows = &JPutBackFlows;
  o.set_skip_stack = &JSkipStack;
  o.fiber_stats = &JFiberStats;
  o.fiber_event_sums = &JEventSums;
  o.host_fiber_table = &JHostTable;
  o.host_stacks = &JHostStacks;
  o.alloc = &JAlloc;
  o.now_us = &JNow;
  o.log = &JLog;
  return o;
}

ThreadRow Row(uint32_t id, uint8_t kind, uint32_t start, int site, uint32_t sp, uint32_t lr) {
  ThreadRow r{};
  r.id = id;
  r.start = start;
  r.depth = 1;
  r.site = site;
  r.sp = sp;
  r.lr = lr;
  r.kind = kind;
  r.ctx_hash = 0x1234;
  return r;
}

JudgeConfig Small() {
  JudgeConfig c;
  c.outside = {{0x50000u, 0x50004u}, {0xA0200u, 0xA0202u}};
  return c;
}

// The world as every row starts it; setup (optional) changes it before the driver and the judge are made.
void BuildWorld(World& w) {
  for (uint32_t k : {kL1, kL3, kU, kL2, kP1, kP2, kP3, kO0, kO1, kO2, kO3, kQ0, kQ1, kRecBPage2}) {
    Page& p = w.pages[k];
    for (size_t i = 0; i < 4096; ++i) p.b[i] = uint8_t((k * 7u + i) & 0xFF);
  }
  w.pages[kU].committed = false;
  w.pages[kO2].committed = false;
  w.listed = {kL1, kL3, kU, kL2, kP1, kP2, kP3};
  Mask m{};
  for (size_t i = 0; i < 256; ++i) m[i] = 0xFF;  // bytes 0-0x7FF are the mask; 0xAC0 (the vblank word) is outside it
  w.masks[kL2] = m;
  w.registry = {kRecA, kRecB};
  for (int i = 0; i < 2; ++i) {
    FakeFlow& ff = w.flows.emplace_back();
    for (size_t b = 0; b < ff.mem.size(); ++b) ff.mem[b] = uint8_t(0x30 + i * 0x40 + b);
    ff.fs.limit = reinterpret_cast<uintptr_t>(ff.mem.data());
    ff.fs.base = ff.fs.limit + ff.mem.size();
    ff.fs.rsp = ff.fs.base - (i == 0 ? 128 : 200);
    ff.fs.serial = 500 + i;
    ff.fs.owner.store(40 + i, std::memory_order_relaxed);
    ff.fs.user_flag = 0;
    ff.fs.entry = &E1;
    ff.fs.arg = &g_arg1;
  }
  w.census = {Row(kCaller, 1, 0x82000007u, -1, 0, 0), Row(11, 1, 0x8200000Bu, 1, 0x7000, 0x82100000u),
              Row(12, 2, 0, 0, 0x7100, 0)};
  w.nv[11] = std::vector<uint8_t>(rex::savestate::kNvSetBytes, 0x11);
  w.nv[12] = std::vector<uint8_t>(rex::savestate::kNvSetBytes, 0x12);
  w.host = {HostFiberEntry{0x70001000u, &w.flows[0].fs, false}, HostFiberEntry{0x70002000u, &w.flows[1].fs, false}};
  w.stats.flows = 2;
  w.fr = {FreeRunningRange{kAllowed, 4, kUptime}};
  PlaceDevice(w, kDevice);  // T17b
}

struct Fixture {
  World w;
  FakeCtx ctx{};
  Driver* d = nullptr;
  PointJudge* j = nullptr;
  std::string why;
  int64_t np = 1000;
  explicit Fixture(JudgeConfig jc = Small(), std::function<void(World&)> setup = {}) {
    W = &w;
    BuildWorld(w);
    for (size_t i = 0; i < sizeof ctx.b; ++i) ctx.b[i] = uint8_t(i);
    if (setup) setup(w);
    d = new Driver(DOps(), DriverConfig{});
    D = d;
    j = PointJudge::Create(JOps(), jc, false, &why);
    if (j != nullptr) d->SetJudge(j);
  }
  ~Fixture() {
    delete d;
    delete j;
    W = nullptr;
    D = nullptr;
  }
  void Cut(bool fight = true) { d->Cut(&ctx, sizeof ctx, fight, ++np); }
  void RunTo(uint64_t b) {  // fight cuts until the fight's boundary count is b
    while (d->Fight().boundaries < b) Cut();
  }
  // The game between F's cut and the load cut (the clean point's present): every listed committed key written (L1
  // twice: present_differ counts keys), the vblank key's mask byte and a non-mask byte (BLK-6 (i)), both records, an
  // outside byte, the context, both flows (flow 0 shallower, flow 1 deeper: Z4, m13; each of the six fields: BLK-2),
  // both nv sets.
  void Present() {
    GameWrite((kL1 << 12) + 5, 0xA1);
    GameWrite((kL1 << 12) + 6, 0xA2);
    GameWrite((kL3 << 12) + 9, 0xA3);
    GameWrite((kL2 << 12) + 0x10, 0xA4);   // inside the mask
    GameWrite((kL2 << 12) + 0x900, 0xA5);  // outside the mask: the load leaves it (BLK-6 (i))
    GameWrite((kP1 << 12) + 1, 0xA6);
    GameWrite((kP2 << 12) + 2, 0xA7);
    GameWrite((kP3 << 12) + 3, 0xA8);
    GameWrite(kRecA + 4, 0xB1);             // record A on outside page 0x50000 (m1)
    GameWrite(kRecB + 0x200, 0xB2);         // record B's second page (0x40014, unlisted)
    GameWrite(kRecB + 4, 0xB3);             // record B's first page (listed L3)
    GameWrite((kO3 << 12) + 7, 0xB4);       // an outside page the load does not touch
    ctx.b[3] ^= 0x5A;
    FakeFlow& f0 = w.flows[0];
    FakeFlow& f1 = w.flows[1];
    f0.mem[512 - 120] ^= 0xFF;  // in [rsp_F, rsp_now) once the flow is shallower
    f0.mem[512 - 10] ^= 0xFF;
    f0.fs.rsp += 16;
    f1.mem[512 - 210] ^= 0xFF;  // below rsp_F: the present is deeper
    f1.mem[512 - 150] ^= 0xFF;
    f1.fs.rsp -= 16;
    for (FakeFlow* f : {&f0, &f1}) {
      f->fs.serial += 10;
      f->fs.owner.store(f->fs.owner.load(std::memory_order_relaxed) + 1, std::memory_order_relaxed);
      f->fs.user_flag ^= 1;
      f->fs.entry = &E2;
      f->fs.arg = &g_arg2;
    }
    w.nv[11][0] ^= 0xFF;
    w.nv[12][5] ^= 0xFF;
  }
};

// The present as the fixture holds it (the put-back oracle: the fixture's own state, never the judge's copies).
struct Snap {
  std::map<uint32_t, PageBytes> pages;
  std::vector<std::vector<uint8_t>> stacks;
  std::vector<std::array<uint64_t, 6>> fields;
  std::map<uint32_t, std::vector<uint8_t>> nv;
  std::vector<uint8_t> ctx;
};
Snap Take(Fixture& f) {
  Snap s;
  for (auto& [k, p] : f.w.pages) s.pages[k] = p.b;
  for (FakeFlow& ff : f.w.flows) {
    s.stacks.emplace_back(ff.mem.begin(), ff.mem.end());
    s.fields.push_back({uint64_t(ff.fs.rsp), ff.fs.serial, ff.fs.owner.load(), ff.fs.user_flag,
                        uint64_t(reinterpret_cast<uintptr_t>(ff.fs.entry)), uint64_t(reinterpret_cast<uintptr_t>(ff.fs.arg))});
  }
  s.nv = f.w.nv;
  s.ctx.assign(f.ctx.b, f.ctx.b + sizeof f.ctx.b);
  return s;
}

const PointResult kNoPoint{99999, 0, 0, 0, 0, static_cast<Skip>(200), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
PointResult Pt(Fixture& f, size_t i) {
  if (f.j == nullptr || f.j->Points().size() <= i) return kNoPoint;
  return f.j->Points()[i];
}
size_t NPoints(Fixture& f) { return f.j == nullptr ? 0 : f.j->Points().size(); }
size_t Count(const std::vector<std::string>& lines, const std::string& sub) {
  size_t n = 0;
  for (const std::string& l : lines) n += l.find(sub) != std::string::npos ? 1 : 0;
  return n;
}
bool Has(const std::vector<std::string>& lines, const std::string& sub) { return Count(lines, sub) > 0; }
// Whole-line count (T18-0: a stop pin is exact, since "closing" is a substring of "closing after load").
size_t Exact(const std::vector<std::string>& lines, const std::string& s) {
  return size_t(std::count(lines.begin(), lines.end(), s));
}
const std::string kStopClosing = "2 [rb] judge stopped: closing";
const std::string kStopAfterLoad = "2 [rb] judge stopped: closing after load";
const std::string kStopPbBad = "2 [rb] judge stopped: put-back bad after close";
std::string SkipOf(const PointResult& p) { return SkipName(p.skip); }

// ---- the expected call logs (Z22, Z23 with BLK-1, m5; built step by step from the brief, never from a run) -----------
// The sample cut of the first point: the driver's frame_log (sealed) and frame_line, then Z22: the watched set and its
// masks, the buffers (first point: commit_run walk, three allocs), one committed_keys over the 7 listed keys (T16 fix
// 2, X4), then page_ptr per committed key (6: kU is not committed), the flows, the records page by page (A: 1 page,
// B: 2), the nv sets, the host table (count, fill), the event counters. T17b: after the buffers, the vblank record
// located (the device word, then the callback word: page_ptr + guarded each, one page each here).
const std::string kSample1 =
    "frame_log frame_line listed_keys x2 mask x7 commit_run x4 alloc x3 page_ptr guarded page_ptr guarded "
    "committed_keys page_ptr x6 flows page_ptr x3 copy_nv x2 host_table x2 event_sums fiber_stats";
// The load cut (k = 1: frames n_F and n), step by step.
const std::string kHead = "frame_log frame_line";
const std::string kS3 = "frame_log x2 det x2";  // WindowReasons(n_F, n), then det (BLK-1: before any load)
const std::string kS4 = "listed_keys x2 mask x7";
const std::string kS5 = "committed_keys";  // one call over the 7 keys (T16 fix 2, X4)
const std::string kS6 = "event_sums fiber_stats host_table";
const std::string kS7 = "jdrain";
// T17b: before the outside copy, the record re-checked (two words) and the host stacks read.
const std::string kS8 =
    "page_ptr x6 copy_flows page_ptr x3 copy_nv x2 fiber_stats page_ptr guarded page_ptr guarded host_stacks "
    "commit_run page_ptr guarded page_ptr guarded commit_run x2 page_ptr guarded commit_run page_ptr guarded page_ptr "
    "guarded";
const std::string kS10 = "drv_drain load load_fibers write_guest x2 drv_write_nv x2 write_ctx";
const std::string kS11 = "fiber_stats";
const std::string kS12 =
    "page_ptr x6 flows page_ptr x3 copy_nv x2 host_table x2 page_ptr guarded page_ptr guarded page_ptr guarded "
    "page_ptr guarded page_ptr guarded page_ptr";
const std::string kS13 = "page_ptr x6 invalidate x2 put_back_flows page_ptr x3 write_ctx write_nv x2";
const std::string kS14 = "page_ptr x6 flows page_ptr x3 copy_nv x2 listed_keys x2 mask x7";
const std::string kS15 = "stop start";
// Joins the steps' logs and re-compresses them as Note does: a step ending in a call the next step starts with merges
// ("page_ptr" then "page_ptr x6" is one run "page_ptr x7", as the log prints it).
std::string Cat(std::initializer_list<std::string> parts) {
  std::vector<std::pair<std::string, int>> runs;
  for (const std::string& p : parts) {
    size_t i = 0;
    while (i < p.size()) {
      size_t e = p.find(' ', i);
      if (e == std::string::npos) e = p.size();
      const std::string tok = p.substr(i, e - i);
      i = e + 1;
      if (tok.empty()) continue;
      if (tok[0] == 'x' && tok.size() > 1 && std::isdigit(static_cast<unsigned char>(tok[1])) && !runs.empty()) {
        runs.back().second += std::stoi(tok.substr(1)) - 1;
      } else if (!runs.empty() && runs.back().first == tok) {
        ++runs.back().second;
      } else {
        runs.push_back({tok, 1});
      }
    }
  }
  std::string s;
  for (const auto& [name, n] : runs) {
    if (!s.empty()) s += ' ';
    s += name;
    if (n > 1) s += " x" + std::to_string(n);
  }
  return s;
}

// One point at b = 16 (k = 1), the present made between its cuts; returns the load cut's call log.
std::string OnePoint(Fixture& f, std::function<void()> before_load = {}) {
  f.RunTo(16);
  f.Present();
  if (before_load) before_load();
  const size_t at = Mark();
  f.Cut();
  return Joined(at);
}
// Point 1 (b = 32, k = 2) with a present of its own (values Present never writes): T16 fix 1's W7 row.
void SecondPointPlain(Fixture& f) {
  f.RunTo(32);
  for (uint32_t a : {(kL1 << 12) + 5, (kL3 << 12) + 9, (kP1 << 12) + 1}) GameWrite(a, uint8_t(Byte(a) ^ 0x5A));
  f.RunTo(34);
}
// Arms d.Close() at the nth call named `name` from now.
void ArmClose(const std::string& name, int nth) {
  auto count = std::make_shared<int>(0);
  W->on_call = [count, name, nth](const std::string& c) {
    if (c == name && ++*count == nth) D->Close();
  };
}

// ======================================================================================================================

void TestCreate() {
  Group("Create (RZ-4, M9, m14): refusals and the on line");
  {
    Fixture f;
    std::string why;
    PointJudge* j = PointJudge::Create(JOps(), Small(), true, &why);
    Check("create: load smoke on -> refused", j == nullptr);
    CheckEq("create: load smoke on -> why", why, std::string("load smoke on"));
    delete j;
  }
  const std::vector<std::pair<std::string, std::vector<FreeRunningRange>>> bad = {
      {"zero ranges", {}},
      {"two ranges", {{kAllowed, 4, kUptime}, {kAllowed + 8, 4, kUptime}}},
      {"a wrong name", {{kAllowed, 4, "KeTimeStampBundle"}}},
      {"bytes 8", {{kAllowed, 8, kUptime}}},
  };
  for (const auto& [what, ranges] : bad) {
    Fixture f;
    f.w.fr = ranges;
    std::string why;
    PointJudge* j = PointJudge::Create(JOps(), Small(), false, &why);
    Check("create: " + what + " -> refused", j == nullptr);
    CheckEq("create: " + what + " -> why", why, std::string("free-running list"));
    delete j;
  }
  const std::vector<std::function<void(JudgeOps&)>> nulls = {
      [](JudgeOps& o) { o.listed_keys = nullptr; },     [](JudgeOps& o) { o.listed_mask = nullptr; },
      [](JudgeOps& o) { o.page_ptr = nullptr; },        [](JudgeOps& o) { o.committed_keys = nullptr; },
      [](JudgeOps& o) { o.commit_run = nullptr; },      [](JudgeOps& o) { o.guarded_copy = nullptr; },
      [](JudgeOps& o) { o.copy_nv = nullptr; },         [](JudgeOps& o) { o.write_nv = nullptr; },
      [](JudgeOps& o) { o.drain_gpu = nullptr; },       [](JudgeOps& o) { o.invalidate_gpu = nullptr; },
      [](JudgeOps& o) { o.free_running = nullptr; },    [](JudgeOps& o) { o.set_miss_drop = nullptr; },
      [](JudgeOps& o) { o.detector_count = nullptr; },  [](JudgeOps& o) { o.for_each_saved_flow = nullptr; },
      [](JudgeOps& o) { o.copy_flows = nullptr; },      [](JudgeOps& o) { o.put_back_flows = nullptr; },
      [](JudgeOps& o) { o.set_skip_stack = nullptr; },  [](JudgeOps& o) { o.fiber_stats = nullptr; },
      [](JudgeOps& o) { o.fiber_event_sums = nullptr; }, [](JudgeOps& o) { o.host_fiber_table = nullptr; },
      [](JudgeOps& o) { o.host_stacks = nullptr; },     // T17b
      [](JudgeOps& o) { o.alloc = nullptr; },           [](JudgeOps& o) { o.now_us = nullptr; },
      [](JudgeOps& o) { o.log = nullptr; },
  };
  CheckEq("create: every JudgeOps member has a null row", nulls.size(), sizeof(JudgeOps) / sizeof(void*));
  for (size_t i = 0; i < nulls.size(); ++i) {
    Fixture f;
    JudgeOps o = JOps();
    nulls[i](o);
    std::string why;
    PointJudge* j = PointJudge::Create(o, Small(), false, &why);
    Check("create: JudgeOps member " + std::to_string(i) + " null -> refused", j == nullptr);
    CheckEq("create: member " + std::to_string(i) + " null -> why", why, std::string("ops incomplete"));
    delete j;
  }
  {
    Fixture f;
    Check("create: accepted with one 4-byte uptime range", f.j != nullptr);
    f.Cut();
    CheckEq("create: the on line holds both allowed ranges, the register's first",
            Count(f.w.lines, "0 [rb] judge on: every 16 kmax 8 control none noload off allowed 0x50001010+4 "
                             "KeTimeStampBundle uptime, 0x831A7AC0+4 vblank count, vblank record: at first point, "
                             "host_stacks=dynamic, host_pcrs=dynamic"),
            size_t(1));
    f.Cut();
    CheckEq("create: the on line once", Count(f.w.lines, "judge on:"), size_t(1));
  }
  {
    JudgeConfig c = Small();
    c.control = 'e';
    c.noload = true;
    Fixture f(c);
    f.Cut();
    Check("create: the on line names the control and noload on", Has(f.w.lines, "control e noload on allowed"));
  }
}

void TestClean() {
  Group("a clean executed point: the order (RZ-2, Z22, Z23), the counts 0, the put-back equals the present");
  Fixture f;
  f.w.det[16] = 2;
  f.w.det[17] = 1;
  f.RunTo(15);
  size_t at = Mark();
  f.Cut();
  CheckEq("clean: the sample cut's calls (Z22)", Joined(at), kSample1);
  Check("clean: the vblank line (RZ-4)",
        Has(f.w.lines, "0 [rb] judge vblank key: listed=1 masked=1 word_outside_mask=1"));
  // W6 (T16 fix 1): the bundle page's key (kAllowed >> 12 = 0x50001, an outside page here, not listed) on that line
  CheckEq("W6 clean: the vblank line with the bundle key not listed",
          Count(f.w.lines, "0 [rb] judge vblank key: listed=1 masked=1 word_outside_mask=1 bundle key: listed=0 "
                           "masked=0 word_outside_mask=na record key: listed=0 masked=0 word_outside_mask=na"),
          size_t(1));
  Check("clean: the uncommitted key never read at the sample (Z10)", f.w.page_ptr_keys.count(kU) == 0);
  f.Present();
  const Snap present = Take(f);
  at = Mark();
  f.Cut();
  CheckEq("clean: the load cut's calls (Z23 steps 1-16)", Joined(at),
          Cat({kHead, kS3, kS4, kS5, kS6, kS7, kS8, kS10, kS11, kS12, kS13, kS14, kS15}));
  const PointResult p = Pt(f, 0);
  CheckEq("clean: one point", NPoints(f), size_t(1));
  CheckEq("clean: skip none", SkipOf(p), std::string("none"));
  CheckEq("clean: i", p.index, 0u);
  CheckEq("clean: n_F", p.n_f, 16u);
  CheckEq("clean: b_F", p.b_f, 16u);
  CheckEq("clean: np_F (np passed at F's cut)", p.np_f, 1016u);
  CheckEq("clean: k", p.k, 1u);
  CheckEq("clean: present_differ = 6 keys (7 bytes on 6 keys)", p.present_differ, 6u);
  CheckEq("clean: still_differ 0", p.still_differ, 0u);
  CheckEq("clean: stacks_bad 0 (deeper and shallower present, six fields moved)", p.stacks_bad, 0u);
  CheckEq("clean: block_bad 0", p.block_bad, 0u);
  CheckEq("clean: outside_changed 0 (record A's page: record bytes left out, m1; L2's non-mask byte, BLK-6 (i))",
          p.outside_changed, 0u);
  CheckEq("clean: free_running 0", p.free_running, 0u);
  CheckEq("clean: outside_fault 0", p.outside_fault, 0u);
  CheckEq("clean: putback_bad 0", p.putback_bad, 0u);
  CheckEq("clean: commit_changed 0", p.commit_changed, 0u);
  CheckEq("clean: listed_uncommitted 1", p.listed_uncommitted, 1u);
  CheckEq("clean: det = 2 + 1 (frames n_F..n, read before the load: BLK-1)", p.det, 3u);
  Check("clean: the point line printed",
        Has(f.w.lines, "0 [rb] judge point i=0 n_F=16 b_F=16 np_F=1016 k=1 skip=none reasons=0x0 present_differ=6 "
                       "still_differ=0 stacks_bad=0 block_bad=0 outside_changed=0 putback_bad=0 commit_changed=0 "
                       "listed_uncommitted=1 free_running=0 vblank_record=0 host_stack=0 host_pcr=0 outside_fault=0 "
                       "det=3 us=0"));
  Check("clean: no site6_keys on a point with no still_differ key", !Has(f.w.lines, "site6_keys"));
  Check("clean: no key lines on a clean point", !Has(f.w.lines, "judge keys"));
  Check("clean: the uncommitted key never read (Z10)", f.w.page_ptr_keys.count(kU) == 0);
  // The put-back (G3-F B3): the fixture's own present, byte for byte.
  const Snap after = Take(f);
  for (auto& [k, b] : present.pages) CheckEq("clean: page " + std::to_string(k) + " equals the present", after.pages.at(k) == b, true);
  CheckEq("clean: flow stacks equal the present", after.stacks == present.stacks, true);
  CheckEq("clean: flow fields equal the present", after.fields == present.fields, true);
  CheckEq("clean: nv sets equal the present", after.nv == present.nv, true);
  CheckEq("clean: ctx equals the present", after.ctx == present.ctx, true);
  CheckEq("clean: invalidate_gpu twice (runs P1-P2 and P3, m10)", f.w.invalidates.size(), size_t(2));
  if (f.w.invalidates.size() == 2) {
    CheckEq("clean: run 1 address", f.w.invalidates[0].first, 0xA0100000u);
    CheckEq("clean: run 1 length", f.w.invalidates[0].second, 0x2000u);
    CheckEq("clean: run 2 address", f.w.invalidates[1].first, 0xA0105000u);
    CheckEq("clean: run 2 length", f.w.invalidates[1].second, 0x1000u);
  }
  bool guest = false;
  for (auto& [a, n] : f.w.invalidates) guest = guest || a < 0xA0000000u;
  Check("clean: invalidate_gpu never for a guest key (GUARD)", !guest);
  CheckEq("clean: the retire ran (retired_by_test moved)", f.d->Totals().retired_by_test.load() > 0, true);
  CheckEq("clean: open 0 after the retire", f.d->Open(), 0u);
  f.j->Finish(*f.d);
  Check("clean: put-back invalidate_none=0 at Finish", Has(f.w.lines, "0 [rb] judge put-back invalidate_none=0"));
}

void TestSchedule() {
  Group("the schedule wired (Z2, Z22, Z28)");
  {
    Fixture f;
    f.RunTo(48 + 3);
    CheckEq("sched: three points", NPoints(f), size_t(3));
    const uint32_t nf[3] = {16, 15, 14}, bf[3] = {16, 32, 48}, kk[3] = {1, 2, 3};
    for (size_t i = 0; i < 3; ++i) {
      const PointResult p = Pt(f, i);
      CheckEq("sched: point " + std::to_string(i) + " skip none", SkipOf(p), std::string("none"));
      CheckEq("sched: point " + std::to_string(i) + " n_F (n restarts after each retire)", p.n_f, nf[i]);
      CheckEq("sched: point " + std::to_string(i) + " b_F", p.b_f, bf[i]);
      CheckEq("sched: point " + std::to_string(i) + " k", p.k, kk[i]);
    }
    CheckEq("sched: three retires", Count(f.w.lines, "judge point i="), size_t(3));
  }
  {
    Fixture f;
    f.RunTo(16);
    f.Cut(false);  // the fight ends (Stop) between F and F + 1
    f.Cut();       // a new fight: b = 1
    CheckEq("round end: one point", NPoints(f), size_t(1));
    const PointResult p = Pt(f, 0);
    CheckEq("round end: skip round_ended", SkipOf(p), std::string("round_ended"));
    CheckEq("round end: n_F held", p.n_f, 16u);
    CheckEq("round end: b_F held", p.b_f, 16u);
    CheckEq("round end: np_F held", p.np_f, 1016u);
    CheckEq("round end: k", p.k, 1u);
    Check("round end: its point line", Has(f.w.lines, "judge point i=0 n_F=16 b_F=16 np_F=1016 k=1 skip=round_ended"));
  }
  {
    Fixture f;
    f.RunTo(15);
    f.w.park = Park::kTimeout;
    size_t at = Mark();
    f.Cut();  // F's cut not parked: not filled
    f.w.park = Park::kParked;
    CheckEq("sample not filled: calls (WindowReasons(n, n) only)", Joined(at), "frame_log frame_line frame_log");
    const PointResult p = Pt(f, 0);
    CheckEq("sample not filled: not_loadable", SkipOf(p), std::string("not_loadable"));
    CheckEq("sample not filled: reasons bit 1", p.reasons, 0x2u);
    f.RunTo(34);
    CheckEq("sample not filled: Drop, the next point keeps the next index", Pt(f, 1).index, 1u);
    CheckEq("sample not filled: the next point's k", Pt(f, 1).k, 2u);
    CheckEq("sample not filled: the next point executed", SkipOf(Pt(f, 1)), std::string("none"));
    CheckEq("sample not filled: two points only", NPoints(f), size_t(2));
  }
  {  // m4: an nv set not copied at the sample ends the point sites_differ and Drops it (else the load would come)
    Fixture f;
    f.RunTo(15);
    f.w.jcopy_nv_ok = false;
    f.Cut();
    f.w.jcopy_nv_ok = true;
    CheckEq("sample nv refused: sites_differ", SkipOf(Pt(f, 0)), std::string("sites_differ"));
    f.Cut(false);  // the fight ends while a point not dropped would still wait: it would come back round_ended
    f.Cut();
    CheckEq("sample nv refused: Drop (no round_ended record of the ended point)", NPoints(f), size_t(1));
    f.RunTo(34);
    CheckEq("sample nv refused: the next point keeps the next index", Pt(f, 1).index, 1u);
    CheckEq("sample nv refused: two points", NPoints(f), size_t(2));
  }
  {  // Z14: closing at a sample cut: stopped, nothing read
    Fixture f;
    f.RunTo(15);
    ArmClose("frame_line", 1);
    const size_t at = Mark();
    f.Cut();
    W->on_call = nullptr;
    CheckEq("sample closing: nothing read (the stop's undo only)", Joined(at), Cat({kHead, "miss_drop skip_stack"}));
    CheckEq("sample closing: stopped closing (exact line)", Exact(f.w.lines, kStopClosing), size_t(1));
    CheckEq("sample closing: no point", NPoints(f), size_t(0));
  }
  {
    Fixture f;
    f.RunTo(16);
    f.Present();
    f.w.park = Park::kTimeout;
    const size_t at = Mark();
    f.Cut();
    f.w.park = Park::kParked;
    CheckEq("load not filled: calls end at step 2", Joined(at), Cat({kHead, "frame_log x2"}));
    Check("load not filled: no page_ptr after step 2 (GUARD)", Joined(at).find("page_ptr") == std::string::npos);
    CheckEq("load not filled: not_loadable", SkipOf(Pt(f, 0)), std::string("not_loadable"));
    CheckEq("load not filled: reasons = WindowReasons(n_F, n): bit 1", Pt(f, 0).reasons, 0x2u);
  }
}

// One kind of point ending at a step; expect = the load cut's whole log; skip = the point's skip name ("" = stopped).
void Ending(const std::string& what, std::function<void(Fixture&)> setup, const std::string& expect,
            const std::string& skip, uint32_t reasons = 0xFFFFFFFFu, std::function<void(Fixture&)> after = {}) {
  Fixture f;
  f.RunTo(16);
  f.Present();
  if (setup) setup(f);
  const size_t at = Mark();
  f.Cut();
  W->on_call = nullptr;
  // A stop sets set_miss_drop(0) and set_skip_stack(0) before its line (Z30 as BLK-3 amends it, T16d2).
  CheckEq(what + ": calls", Joined(at), skip.empty() ? Cat({expect, "miss_drop skip_stack"}) : expect);
  if (skip.empty()) {
    CheckEq(what + ": no point", NPoints(f), size_t(0));
    Check(what + ": no point line", !Has(f.w.lines, "judge point"));
    Check(what + ": no retire (GUARD)", f.d->Totals().retired_by_test.load() == 0);
  } else {
    CheckEq(what + ": skip", SkipOf(Pt(f, 0)), skip);
    if (reasons != 0xFFFFFFFFu) CheckEq(what + ": reasons", Pt(f, 0).reasons, reasons);
    Check(what + ": its point line", Has(f.w.lines, "skip=" + skip));
  }
  if (after) after(f);
}

void TestOrder() {
  Group("the order (RZ-2, Z23, m3, m5, m8): one call log per kind of point");
  const std::string s1to6 = Cat({kHead, kS3, kS4, kS5, kS6});
  const std::string s1to8 = Cat({s1to6, kS7, kS8});
  // step 3
  Ending("step 3 bit 6 (the sealed frame marked 6)", [](Fixture&) { W->flag = true; }, Cat({kHead, kS3}),
         "window_changed", 0x40);
  Ending("step 3 bit 7 (the flag after the take)",
         [](Fixture&) {
           W->on_call = [](const std::string& c) {
             if (c == "frame_line") W->flag = true;
           };
         },
         Cat({kHead, kS3}), "window_changed", 0x80, [](Fixture&) { W->flag = false; });
  Ending("step 3 bit 0 (overflow on F)", [](Fixture&) { W->overflow[16] = 1; }, Cat({kHead, kS3}), "not_loadable",
         0x1);
  Ending("step 3 bits 6 and 0 -> not_loadable (m3)",
         [](Fixture&) {
           W->overflow[16] = 1;
           W->flag = true;
         },
         Cat({kHead, kS3}), "not_loadable", 0x41);
  {  // bit 1 needs a frame between F and the load: point 1 (k = 2)
    Fixture f;
    f.RunTo(32);
    f.w.park = Park::kTimeout;
    f.Cut();  // b = 33 = b_F + 1: not parked, marked 1
    f.w.park = Park::kParked;
    const size_t at = Mark();
    f.Cut();  // b = 34: the load cut
    CheckEq("step 3 bit 1: calls", Joined(at), Cat({kHead, "frame_log x3 det x3"}));
    CheckEq("step 3 bit 1: not_loadable", SkipOf(Pt(f, 1)), std::string("not_loadable"));
    CheckEq("step 3 bit 1: reasons", Pt(f, 1).reasons, 0x2u);
  }
  // step 4
  Ending("step 4 (a key listed since F, no note)",
         [](Fixture&) {
           W->listed.push_back(0xA0014u);
           std::sort(W->listed.begin(), W->listed.end());
         },
         Cat({kHead, kS3, "listed_keys x2 mask x8"}), "list_unannounced");
  Ending("step 4 (a mask changed since F)", [](Fixture&) { W->masks[kL2][300] = 0xFF; }, Cat({kHead, kS3, kS4}),
         "list_unannounced");
  // step 6
  Ending("step 6 (guest fiber sums)", [](Fixture&) { W->made += 1; }, s1to6, "fiber_event");
  Ending("step 6 (created)", [](Fixture&) { W->stats.created += 1; }, s1to6, "fiber_event");
  Ending("step 6 (restarted)", [](Fixture&) { W->stats.restarted += 1; }, s1to6, "fiber_event");
  Ending("step 6 (host table count)",
         [](Fixture&) { W->host.push_back(HostFiberEntry{0x70003000u, nullptr, true}); }, s1to6, "fiber_event");
  // step 7
  Ending("step 7 (drain time-out)", [](Fixture&) { W->jdrain = GpuDrain::kTimeout; }, Cat({s1to6, kS7}), "gpu_busy");
  Ending("step 7 (no GPU goes on)", [](Fixture&) { W->jdrain = GpuDrain::kNoGpu; },
         Cat({s1to8, kS10, kS11, kS12, kS13, kS14, kS15}), "none");
  // step 8
  Ending("step 8 (copy_flows false)", [](Fixture&) { W->copy_flows_ok = false; },
         Cat({s1to6, kS7, "page_ptr x6 copy_flows"}), "fiber_running");
  Ending("step 8 (copy_flows: a flow freed with no event)",
         [](Fixture&) {
           W->copy_flows_ok = false;
           W->copy_flows_why = FiberRefusal::kFreedSinceSave;
         },
         Cat({s1to6, kS7, "page_ptr x6 copy_flows"}), "",
         0xFFFFFFFFu, [](Fixture& f) {
           Check("step 8 freed: stopped line", Has(f.w.lines, "2 [rb] judge stopped: flow freed with no event"));
         });
  Ending("step 8 (an nv set not copied)",
         [](Fixture&) {
           W->on_call = [](const std::string& c) {
             if (c == "copy_flows") W->jcopy_nv_ok = false;
           };
         },
         Cat({s1to6, kS7, "page_ptr x6 copy_flows page_ptr x3 copy_nv"}), "sites_differ");
  // step 10: each RbLoad result
  Ending("step 10 kNotLoadable (load refused)",
         [](Fixture&) {
           W->has_forced_load = true;
           W->forced_load = LoadResult::kNotLoadable;
         },
         Cat({s1to8, "drv_drain load"}), "not_loadable");
  Ending("step 10 kNotLoadable with load_refused_changed moved -> window_changed",
         [](Fixture&) {
           W->on_call = [](const std::string& c) {
             if (c == "jdrain") W->flag = true;
           };
         },
         s1to8, "window_changed", 0xFFFFFFFFu, [](Fixture& f) {
           W->flag = false;
           CheckEq("step 10 late peek: load_refused_changed 1", f.d->Totals().load_refused_changed.load(), uint64_t(1));
         });
  Ending("step 10 kSitesDiffer", [](Fixture&) { W->census[1].sp += 4; }, s1to8, "sites_differ");
  Ending("step 10 kGpuBusy", [](Fixture&) { W->drv_drain = GpuDrain::kTimeout; }, Cat({s1to8, "drv_drain"}),
         "gpu_busy");
  Ending("step 10 kFiberRunning", [](Fixture&) { W->can_load_fibers = false; }, s1to8, "fiber_running");
  Ending("step 10 kNoMemory",
         [](Fixture&) {
           W->has_forced_load = true;
           W->forced_load = LoadResult::kNoMemory;
         },
         Cat({s1to8, "drv_drain load"}), "no_memory");
  Ending("step 10 kProtectOnRelease -> protect",
         [](Fixture&) {
           W->has_forced_load = true;
           W->forced_load = LoadResult::kProtectOnRelease;
         },
         Cat({s1to8, "drv_drain load"}), "protect");
  Ending("step 10 kNotAtCut (closing inside LoadFrame's drain) -> stopped",
         [](Fixture&) { ArmClose("drv_drain", 1); }, Cat({s1to8, "drv_drain"}), "", 0xFFFFFFFFu,
         [](Fixture& f) {
           CheckEq("step 10 kNotAtCut: stopped closing (exact line)", Exact(f.w.lines, kStopClosing), size_t(1));
         });
  Ending("step 10 dead (LoadFibers refused after Load: fatal) -> stopped dead (m8)",
         [](Fixture&) { W->load_fibers_ok = false; }, Cat({s1to8, "drv_drain load load_fibers"}), "", 0xFFFFFFFFu,
         [](Fixture& f) { Check("step 10 dead: stopped dead", Has(f.w.lines, "2 [rb] judge stopped: dead")); });
  // step 11 (RZ-1)
  for (int which = 0; which < 3; ++which) {
    const char* name[3] = {"flows", "free", "reset"};
    Ending(std::string("step 11 (") + name[which] + " moved inside the load)",
           [which](Fixture&) {
             W->on_call = [which](const std::string& c) {
               if (c != "load_fibers") return;
               if (which == 0) W->stats.flows += 1;
               if (which == 1) W->stats.free += 1;
               if (which == 2) W->stats.reset += 1;
             };
           },
           Cat({s1to8, kS10, kS11}), "", 0xFFFFFFFFu, [which](Fixture& f) {
             // W8 (T16 fix 1): one name a check (the three were one name: a census keyed on names saw one)
             const char* moved[3] = {"flows", "free", "reset"};
             Check(std::string("step 11 (") + moved[which] + " moved): stopped fiber event inside a load",
                   Has(f.w.lines, "2 [rb] judge stopped: fiber event inside a load"));
           });
  }
  // step 15
  Ending("step 15 (retire refused)",
         [](Fixture&) {
           auto count = std::make_shared<int>(0);
           W->on_call = [count](const std::string& c) {
             if (c == "listed_keys" && ++*count == 3) W->caller = 99;  // step 14's re-read: the retire's thread test fails
           };
         },
         Cat({s1to8, kS10, kS11, kS12, kS13, kS14}), "", 0xFFFFFFFFu, [](Fixture& f) {
           W->caller = kCaller;
           Check("step 15: stopped retire refused", Has(f.w.lines, "2 [rb] judge stopped: retire refused"));
         });
  // Closing at steps 1, 7, 8 (m5), 9, 11, 13, 15: stopped, no retire, no point line. T18-0 (R397 J-F2, R398 (1)): a
  // close after a kOk load (steps 11, 13, 15 here) skips the compares left, runs steps 13-14 (the fiber check first at
  // step 11) and stops "closing after load"; a close before the load stays "closing". Every label pinned exactly.
  auto closing = [](const std::string& what, const std::string& name, int nth, const std::string& expect,
                    const std::string& stop) {
    Ending("closing at " + what, [name, nth](Fixture&) { ArmClose(name, nth); }, expect, "", 0xFFFFFFFFu,
           [what, stop](Fixture& f) {
             CheckEq("closing at " + what + ": the stop line once, exact (" + stop + ")", Exact(f.w.lines, stop),
                     size_t(1));
             f.Cut();
             CheckEq("closing at " + what + ": nothing more after the stop", NPoints(f), size_t(0));
           });
  };
  closing("step 1", "frame_line", 1, kHead, kStopClosing);
  closing("step 7", "event_sums", 1, s1to6, kStopClosing);
  closing("step 8 (m5)", "jdrain", 1, Cat({s1to6, kS7}), kStopClosing);
  closing("step 9", "copy_flows", 1, s1to8, kStopClosing);
  closing("step 11", "load", 1, Cat({s1to8, kS10, kS11, kS13, kS14}), kStopAfterLoad);
  closing("step 13", "host_table", 2, Cat({s1to8, kS10, kS11, kS12, kS13, kS14}), kStopAfterLoad);
  closing("step 15", "listed_keys", 3, Cat({s1to8, kS10, kS11, kS12, kS13, kS14}), kStopAfterLoad);
}

// One point with a fixture change; returns the point (and the fixture for further checks through `then`).
void Counted(const std::string& what, std::function<void(Fixture&)> before_load, std::function<void(Fixture&, const PointResult&)> then,
             std::function<void(World&)> setup = {}) {
  Fixture f(Small(), setup);
  OnePoint(f, [&] {
    if (before_load) before_load(f);
  });
  W->on_call = nullptr;
  if (NPoints(f) != 1) Check(what + ": one point", false);
  then(f, Pt(f, 0));
}

void TestCounts() {
  Group("the counts (Z24, BLK-6, m1), each from a fake that moves exactly that thing");
  Counted("still: L1 not restored", [](Fixture&) { W->load_skip.insert(kL1); }, [](Fixture& f, const PointResult& p) {
    CheckEq("still: still_differ 1", p.still_differ, 1u);
    Check("still: its key line", Has(f.w.lines, "0 [rb] judge keys still i=0: 0x40010"));
    CheckEq("still: other counts 0", p.stacks_bad + p.block_bad + p.outside_changed + p.putback_bad, 0u);
  });
  Counted("masked (ii): the load writes L2 whole", [](Fixture&) { W->load_whole = true; },
          [](Fixture& f, const PointResult& p) {
            CheckEq("masked (ii): still_differ 0 (NOT 1)", p.still_differ, 0u);
            CheckEq("masked (ii): outside_changed 1", p.outside_changed, 1u);
            Check("masked (ii): its key", Has(f.w.lines, "0 [rb] judge keys outside i=0: 0x831A7"));
          });
  Counted("masked (iii): a non-mask byte written inside LoadFrame inside an allowed range",
          [](Fixture&) {
            W->on_call = [](const std::string& c) {
              if (c == "drv_drain") Byte(kVblankCount) ^= 0x01;
            };
          },
          [](Fixture& f, const PointResult& p) {
            CheckEq("masked (iii): free_running 1", p.free_running, 1u);
            CheckEq("masked (iii): outside_changed 0", p.outside_changed, 0u);
            Check("masked (iii): its key", Has(f.w.lines, "0 [rb] judge keys free_running i=0: 0x831A7"));
            CheckEq("masked (iii): the written byte kept after the put-back (m11)", Byte(kVblankCount),
                    uint8_t(((kL2 * 7u + 0xAC0) & 0xFF) ^ 0x01));
          });
  Counted("masked (iii): one byte beside the allowed word",
          [](Fixture&) {
            W->on_call = [](const std::string& c) {
              if (c == "drv_drain") Byte(kVblankCount + 4) ^= 0x01;
            };
          },
          [](Fixture&, const PointResult& p) {
            CheckEq("masked beside: outside_changed 1", p.outside_changed, 1u);
            CheckEq("masked beside: free_running 0", p.free_running, 0u);
          });
  Counted("stacks: the load writes flow 0 from rsp_now", [](Fixture&) { W->load_from_now = true; },
          [](Fixture&, const PointResult& p) { CheckEq("stacks from rsp_now: stacks_bad 1", p.stacks_bad, 1u); });
  Counted("stacks: the load writes no user_flag (BLK-2)", [](Fixture&) { W->load_skip_field = true; },
          [](Fixture&, const PointResult& p) { CheckEq("stacks field: stacks_bad 2", p.stacks_bad, 2u); });
  Counted("block: ctx left wrong", [](Fixture&) { W->skip_ctx_write = true; },
          [](Fixture&, const PointResult& p) { CheckEq("block ctx: block_bad 1", p.block_bad, 1u); });
  Counted("block: record A left wrong", [](Fixture&) { W->skip_record_write = true; },
          [](Fixture&, const PointResult& p) {
            CheckEq("block record: block_bad 1", p.block_bad, 1u);
            CheckEq("block record: not an outside count (m1)", p.outside_changed, 0u);
          });
  Counted("block: an nv set left wrong", [](Fixture&) { W->skip_drv_nv = true; },
          [](Fixture&, const PointResult& p) { CheckEq("block nv: block_bad 1", p.block_bad, 1u); });
  Counted("block: the host table changed inside the load, count unchanged (m23)",
          [](Fixture&) {
            W->on_call = [](const std::string& c) {
              if (c == "load") W->host[0].buf += 0x1000;
            };
          },
          [](Fixture&, const PointResult& p) { CheckEq("block host: block_bad 1", p.block_bad, 1u); });
  Counted("outside: a byte inside the allowed range written inside LoadFrame",
          [](Fixture&) {
            W->on_call = [](const std::string& c) {
              if (c == "drv_drain") Byte(kAllowed + 1) ^= 0x01;
            };
          },
          [](Fixture& f, const PointResult& p) {
            CheckEq("outside allowed: free_running 1", p.free_running, 1u);
            CheckEq("outside allowed: outside_changed 0", p.outside_changed, 0u);
            Check("outside allowed: its key", Has(f.w.lines, "0 [rb] judge keys free_running i=0: 0x50001"));
          });
  Counted("outside: one byte beside the allowed range",
          [](Fixture&) {
            W->on_call = [](const std::string& c) {
              if (c == "drv_drain") Byte(kAllowed + 4) ^= 0x01;
            };
          },
          [](Fixture& f, const PointResult& p) {
            CheckEq("outside beside: outside_changed 1", p.outside_changed, 1u);
            CheckEq("outside beside: free_running 0", p.free_running, 0u);
            Check("outside beside: its key", Has(f.w.lines, "0 [rb] judge keys outside i=0: 0x50001"));
          });
  Counted("outside: a physical outside page changed inside LoadFrame",
          [](Fixture&) {
            W->on_call = [](const std::string& c) {
              if (c == "drv_drain") Byte((kQ1 << 12) + 9) ^= 0x01;
            };
          },
          [](Fixture&, const PointResult& p) { CheckEq("outside physical: outside_changed 1", p.outside_changed, 1u); });
  Counted("outside: the after-load read of 0x50003 faults", [](Fixture&) { W->fault[kO3] = 2; },
          [](Fixture&, const PointResult& p) {
            CheckEq("fault: outside_fault 1", p.outside_fault, 1u);
            CheckEq("fault: outside_changed 0", p.outside_changed, 0u);
          });
  // T16 fix 1 W3 (v): the row above faults the after-load read (call 2), so out_ok is 1 everywhere and a step-12 loop
  // that compares a page whose step-8 copy faulted is not seen there; this one faults the step-8 copy (call 1).
  Counted("outside: the step-8 copy of 0x50003 faults", [](Fixture&) { W->fault[kO3] = 1; },
          [](Fixture&, const PointResult& p) {
            CheckEq("fault at step 8: outside_fault 1", p.outside_fault, 1u);
            CheckEq("fault at step 8: the faulted page not compared (outside_changed 0)", p.outside_changed, 0u);
          });
  Counted("commit: the uncommitted key committed inside the window", [](Fixture&) { W->pages[kU].committed = true; },
          [](Fixture& f, const PointResult& p) {
            CheckEq("commit: commit_changed 1", p.commit_changed, 1u);
            Check("commit: its key line", Has(f.w.lines, "0 [rb] judge keys commit i=0: 0x40020"));
            CheckEq("commit: the point went on (skip none)", SkipOf(p), std::string("none"));
            Check("commit: the key never read (not committed at F)", f.w.page_ptr_keys.count(kU) == 0);
          });
  Counted("det and site6: L1 and P1 not restored, det > 0",
          [](Fixture&) {
            W->det[16] = 4;
            W->det[17] = 1;
            W->load_skip.insert(kL1);
            W->load_skip.insert(kP1);
          },
          [](Fixture& f, const PointResult& p) {
            CheckEq("site6: det 5 (frames 16 and 17, read before the load rewound them: BLK-1)", p.det, 5u);
            CheckEq("site6: still_differ 2", p.still_differ, 2u);
            Check("site6: site6_keys holds only the physical key",
                  Has(f.w.lines, "det=5 us=0 site6_keys=0xA0100") && !Has(f.w.lines, "site6_keys=0x40010") &&
                      !Has(f.w.lines, "site6_keys=0xA0100,"));
          });
  Counted("site6: det 0 gives no site6_keys", [](Fixture&) { W->load_skip.insert(kP1); },
          [](Fixture& f, const PointResult& p) {
            CheckEq("site6 det 0: still_differ 1", p.still_differ, 1u);
            Check("site6 det 0: no site6_keys", !Has(f.w.lines, "site6_keys"));
          });
}

void TestPutBack() {
  Group("the put-back (G3-F B3, Z15, Z24)");
  Counted("put_back_flows skips owner", [](Fixture&) { W->put_back_skip_owner = true; },
          [](Fixture&, const PointResult& p) { Check("pb owner: putback_bad >= 1", p.putback_bad >= 1); });
  Counted("PutBackCtx refused (the caller changed for it)",
          [](Fixture&) {
            W->on_call = [](const std::string& c) {
              if (c == "put_back_flows") W->caller = 99;
              if (c == "write_nv") W->caller = kCaller;
            };
          },
          [](Fixture&, const PointResult& p) { Check("pb ctx: putback_bad >= 1", p.putback_bad >= 1); });
  Counted("write_nv refused", [](Fixture&) { W->jwrite_nv_ok = false; },
          [](Fixture&, const PointResult& p) { Check("pb nv: putback_bad >= 1", p.putback_bad >= 1); });
  Counted("listed_keys changes after the put-back",
          [](Fixture&) {
            auto count = std::make_shared<int>(0);
            W->on_call = [count](const std::string& c) {
              if (c == "listed_keys" && ++*count == 3) W->listed.push_back(0xB0000u);
            };
          },
          [](Fixture&, const PointResult& p) { CheckEq("pb listed: putback_bad 1", p.putback_bad, 1u); });
  Counted("a physical put-back page not written (invalidate false counted)", [](Fixture&) { W->invalidate_ok = false; },
          [](Fixture& f, const PointResult&) {
            f.j->Finish(*f.d);
            Check("pb invalidate: invalidate_none=2 at Finish", Has(f.w.lines, "0 [rb] judge put-back invalidate_none=2"));
          });
  {  // W7 (T16 fix 1): a point whose step 13 counts two false invalidates and that then stops at step 15 counts none
    Fixture f;
    f.RunTo(16);
    f.Present();
    W->invalidate_ok = false;
    auto count = std::make_shared<int>(0);
    W->on_call = [count](const std::string& c) {
      if (c == "listed_keys" && ++*count == 3) W->caller = 99;  // step 14's re-read: the retire's thread test fails
    };
    f.Cut();
    W->on_call = nullptr;
    W->caller = kCaller;
    Check("W7 stop at 15: stopped retire refused (precondition)",
          Has(f.w.lines, "2 [rb] judge stopped: retire refused"));
    CheckEq("W7 stop at 15: step 13 called invalidate twice (precondition)", f.w.invalidates.size(), size_t(2));
    f.j->Finish(*f.d);
    CheckEq("W7 stop at 15: invalidate_none=0 (no point line, no count)",
            Count(f.w.lines, "0 [rb] judge put-back invalidate_none=0"), size_t(1));
  }
  {  // m5: two executed points, only the first with false invalidates: its 2, not 4 (a count never reset)
    Fixture f;
    f.RunTo(16);
    f.Present();
    W->invalidate_ok = false;
    f.Cut();
    W->invalidate_ok = true;
    SecondPointPlain(f);
    CheckEq("W7 two points: point 1 executed (precondition)", SkipOf(Pt(f, 1)), std::string("none"));
    f.j->Finish(*f.d);
    CheckEq("W7 two points: invalidate_none=2 (GUARD)", Count(f.w.lines, "0 [rb] judge put-back invalidate_none=2"),
            size_t(1));
  }
}

void TestNoload() {
  Group("noload (Z29, M7)");
  JudgeConfig c = Small();
  c.noload = true;
  Fixture f(c);
  f.RunTo(16);
  f.Present();
  const Snap present = Take(f);
  const size_t at = Mark();
  f.Cut();
  const std::string log = Joined(at);
  CheckEq("noload: calls (steps 10-12 skipped)", log, Cat({kHead, kS3, kS4, kS5, kS6, kS7, kS8, kS13, kS14, kS15}));
  Check("noload: no load op (GUARD)", (" " + log + " ").find(" load ") == std::string::npos &&
                                          log.find("load_fibers") == std::string::npos);
  const PointResult p = Pt(f, 0);
  CheckEq("noload: skip none", SkipOf(p), std::string("none"));
  CheckEq("noload: putback_bad 0", p.putback_bad, 0u);
  CheckEq("noload: still 0", p.still_differ + p.stacks_bad + p.block_bad + p.outside_changed, 0u);
  CheckEq("noload: present_differ still counted", p.present_differ, 6u);
  CheckEq("noload: the retire ran", f.d->Totals().retired_by_test.load() > 0, true);
  const Snap after = Take(f);
  CheckEq("noload: the present kept", after.pages == present.pages && after.ctx == present.ctx, true);
}

void TestBuffers() {
  Group("buffers (Z27)");
  {
    Fixture f(Small(), [](World& w) { w.alloc_null = true; });
    f.RunTo(16);
    Check("buffers null: stopped no memory", Has(f.w.lines, "2 [rb] judge stopped: no memory"));
    const size_t at = Mark();
    f.RunTo(40);
    CheckEq("buffers null: later cuts call nothing of the judge (GUARD)", Joined(at).find("listed_keys"),
            std::string::npos);
    CheckEq("buffers null: no point", NPoints(f), size_t(0));
    Check("buffers null: the run goes on", f.d->Fight().boundaries == 40);
  }
  {
    Fixture f;
    f.RunTo(17);
    for (uint32_t k = 0; k < 4100; ++k) {  // 6 + 4100 committed keys > the present buffer's 7 + 4096 pages
      W->pages[0x60000u + k].committed = true;
      W->listed.push_back(0x60000u + k);
    }
    std::sort(W->listed.begin(), W->listed.end());
    f.RunTo(34);
    CheckEq("buffers: a later point needing more pages -> no_memory", SkipOf(Pt(f, 1)), std::string("no_memory"));
  }
}

void TestFinish() {
  Group("Finish (Z21, Z28, m7)");
  {
    Fixture f;
    f.RunTo(17);   // point 0 executed
    f.RunTo(32);
    W->flag = true;  // the cut of b = 33 marks the sealed frame 32 = F 6: point 1 window_changed; driver reason 6 = 1
    f.RunTo(34);
    CheckEq("W11: Finish returns true when it printed the totals", f.j->Finish(*f.d), true);
    const std::vector<PointResult>& pts = f.j->Points();
    CheckEq("finish: two points", pts.size(), size_t(2));
    CheckEq("finish: driver reason 6 counted", f.d->Totals().not_loadable[6].load(), uint64_t(1));
    const std::string want = "0 " + TotalsLine(pts, Judge(pts, 0, 8), 0, 8, 0, false, 0);  // T17b: skipped 0
    CheckEq("finish: the totals line = TotalsLine(points, Judge(points, reasons 1-5 = 0))",
            Count(f.w.lines, want), size_t(1));
    CheckEq("W11: a second Finish returns false (printed nothing)", f.j->Finish(*f.d), false);
    CheckEq("finish: twice prints once", Count(f.w.lines, "judge totals:"), size_t(1));
  }
  {
    Fixture f;
    f.RunTo(15);
    f.w.park = Park::kTimeout;
    f.Cut();
    f.w.park = Park::kParked;
    f.RunTo(20);
    f.j->Finish(*f.d);
    const std::vector<PointResult>& pts = f.j->Points();
    const std::string want = "0 " + TotalsLine(pts, Judge(pts, 1, 8), 0, 8, 0, false, 0);
    CheckEq("finish: reason 1 counted in not_loadable_other", Count(f.w.lines, want), size_t(1));
  }
  {
    Fixture f;
    f.RunTo(16);
    f.j->Finish(*f.d);
    CheckEq("finish: a waiting point becomes round_ended", SkipOf(Pt(f, 0)), std::string("round_ended"));
    CheckEq("finish: its n_F", Pt(f, 0).n_f, 16u);
    Check("finish: its point line", Has(f.w.lines, "judge point i=0 n_F=16 b_F=16 np_F=1016 k=1 skip=round_ended"));
  }
  {
    Fixture f(Small(), [](World& w) { w.alloc_null = true; });
    f.RunTo(20);
    f.j->Finish(*f.d);
    Check("finish: a stopped judge still prints", Has(f.w.lines, "0 [rb] judge totals: points=0 executed=0"));
  }
  {
    Fixture f;
    f.RunTo(16);
    f.Present();
    std::atomic<bool> in_drain{false}, release{false};
    W->on_call = [&](const std::string& c) {
      if (c != "jdrain") return;
      in_drain.store(true);
      while (!release.load()) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    };
    std::atomic<bool> cut_done{false};
    std::thread t([&] {
      f.Cut();
      cut_done.store(true);
    });
    // Bounded (a judge that never reaches its drain, as the stub, must not hang the run).
    for (int i = 0; i < 5000 && !in_drain.load() && !cut_done.load(); ++i) {
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    Check("finish: the other thread is inside AtCut (its drain)", in_drain.load());
    const auto t0 = std::chrono::steady_clock::now();
    const bool held_printed = f.j->Finish(*f.d);
    CheckEq("W11: a Finish that timed out returns false", held_printed, false);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
    Check("finish: a held mutex times out with the not-printed line",
          Has(f.w.lines, "[rb] judge totals not printed: a point still running"));
    Check("finish: no totals while held", !Has(f.w.lines, "judge totals:"));
    Check("finish: waited about 2000 ms", ms >= 1900 && ms < 6000);
    release.store(true);
    t.join();
    W->on_call = nullptr;
    CheckEq("W11: the Finish after the point returns true", f.j->Finish(*f.d), true);
    CheckEq("finish: after the point, Finish prints", Count(f.w.lines, "judge totals:"), size_t(1));
  }
  {
    Fixture f;
    f.RunTo(16);
    f.Present();
    W->on_call = [](const std::string& c) {
      if (c == "jdrain") W->now += 500000;
    };
    f.Cut();
    W->on_call = nullptr;
    Check("slow: the slow line", Has(f.w.lines, "0 [rb] judge slow point i=0 us=500000"));
    f.j->Finish(*f.d);
    Check("slow: totals slow=1", Has(f.w.lines, " slow=1 "));
  }
}

}  // namespace

// ---- the controls (Z25 with BLK-3, m2, m6, m12; T16d2, ledger R293, R294) -------------------------------------------
JudgeConfig Ctl(char x, bool noload = false) {
  JudgeConfig c = Small();
  c.control = x;
  c.noload = noload;
  return c;
}
// A second present for a later point (values Present never writes): four listed keys, flow 0's stack, nv set 11.
void Touch(Fixture& f) {
  for (uint32_t a : {(kL1 << 12) + 5, (kL3 << 12) + 9, (kL2 << 12) + 0x10, (kP1 << 12) + 1}) {
    GameWrite(a, uint8_t(Byte(a) ^ 0x5A));
  }
  f.w.flows[0].mem[512 - 20] ^= 0xFF;
  f.w.nv[11][1] ^= 0xFF;
}
// The point i of f after a control's point: executed with nothing bad (the control acted at one point only).
void CleanAt(Fixture& f, size_t i, const std::string& what) {
  const PointResult p = Pt(f, i);
  CheckEq(what + ": skip none", SkipOf(p), std::string("none"));
  CheckEq(what + ": present_differ > 0 (the point had something to restore)", p.present_differ > 0, true);
  CheckEq(what + ": still_differ 0", p.still_differ, 0u);
  CheckEq(what + ": stacks_bad 0", p.stacks_bad, 0u);
  CheckEq(what + ": block_bad 0", p.block_bad, 0u);
  CheckEq(what + ": outside_changed 0", p.outside_changed, 0u);
  CheckEq(what + ": putback_bad 0", p.putback_bad, 0u);
}
// Point 1 (b = 32, k = 2) with Touch's present.
void SecondPoint(Fixture& f) {
  f.RunTo(32);
  Touch(f);
  f.RunTo(34);
}
// Once the first drv_drain of LoadFrame times out (kGpuBusy), later ones are idle.
void LoadBusyOnce() {
  auto count = std::make_shared<int>(0);
  W->on_call = [count](const std::string& c) {
    if (c == "drv_drain") W->drv_drain = ++*count == 1 ? GpuDrain::kTimeout : GpuDrain::kIdle;
  };
}
void Unbusy() {
  W->on_call = nullptr;
  W->drv_drain = GpuDrain::kIdle;
}
std::string Hex2(unsigned v) {
  char t[8];
  std::snprintf(t, sizeof t, "0x%02X", v & 0xFFu);
  return t;
}

void TestControls() {
  Group("the controls (Z25, BLK-3, m2, m6, m12): their lines, their reds, the next point clean");
  // (a) the miss drop. Wrong versions: drop never set (still 0), never cleared (the next point red), left on after a
  // point that ended first, acting at every point.
  {
    Fixture f(Ctl('a'));
    f.RunTo(15);
    size_t at = Mark();
    f.Cut();
    CheckEq("(a): set_miss_drop(1) last at F (Z22)", Joined(at), kSample1 + " miss_drop");
    f.Present();
    at = Mark();
    f.Cut();
    const std::string log = Joined(at);
    Check("(a): set_miss_drop(0) at step 9, before LoadFrame",
          log.find("guarded miss_drop drv_drain") != std::string::npos);
    const PointResult p = Pt(f, 0);
    CheckEq("(a): its line", Count(f.w.lines, "0 [rb] judge control a: key=- flow=- addr=- old=0x0 new=0x1 point=0"),
            size_t(1));
    CheckEq("(a): present_differ 6 (the red has something to show)", p.present_differ, 6u);
    CheckEq("(a): still_differ 6 (every page written in the window dropped: predicted red)", p.still_differ, 6u);
    Check("(a): the drop off after the point", !f.w.miss_drop);
    SecondPoint(f);
    CleanAt(f, 1, "(a) next point (the retire re-armed the dropped pages)");
    CheckEq("(a): one control line", Count(f.w.lines, "judge control a:"), size_t(1));
  }
  {  // BLK-3: LoadFrame refuses (kGpuBusy): the drop off, (a) acts again at the next point
    Fixture f(Ctl('a'));
    OnePoint(f, [] { LoadBusyOnce(); });
    Unbusy();
    CheckEq("(a) refused load: gpu_busy", SkipOf(Pt(f, 0)), std::string("gpu_busy"));
    Check("(a) refused load: the drop off", !f.w.miss_drop);
    SecondPoint(f);
    CheckEq("(a) refused load: acts again at point 1", Count(f.w.lines, "0 [rb] judge control a: key=- flow=- addr=- "
                                                                          "old=0x0 new=0x1 point=1"), size_t(1));
    CheckEq("(a) refused load: point 1 red (still_differ = present_differ > 0)",
            Pt(f, 1).still_differ == Pt(f, 1).present_differ && Pt(f, 1).still_differ > 0, true);
  }
  {  // a point ending before step 9 (the judge's drain): the drop off at the point's end
    Fixture f(Ctl('a'));
    OnePoint(f, [] { W->jdrain = GpuDrain::kTimeout; });
    CheckEq("(a) step 7 skip: gpu_busy", SkipOf(Pt(f, 0)), std::string("gpu_busy"));
    Check("(a) step 7 skip: the drop off at the point's end (BLK-3)", !f.w.miss_drop);
  }
  {  // Z28: a round-ended (a) point: the drop off at once; (a) acts again in the next fight
    Fixture f(Ctl('a'));
    f.RunTo(16);
    Check("(a) round end: the drop on while the point waits", f.w.miss_drop);
    f.Cut(false);
    f.Cut();
    CheckEq("(a) round end: round_ended", SkipOf(Pt(f, 0)), std::string("round_ended"));
    Check("(a) round end: the drop off at once", !f.w.miss_drop);
    f.RunTo(16);
    CheckEq("(a) round end: acts again at point 1", Count(f.w.lines, "judge control a: key=- flow=- addr=- old=0x0 "
                                                                     "new=0x1 point=1"), size_t(1));
  }
  {  // m7: a point waiting at Finish: set_miss_drop(0) inside Finish
    Fixture f(Ctl('a'));
    f.RunTo(16);
    f.j->Finish(*f.d);
    CheckEq("(a) at Finish: round_ended", SkipOf(Pt(f, 0)), std::string("round_ended"));
    Check("(a) at Finish: the drop off (m7)", !f.w.miss_drop);
  }
  // (b) a listed byte poked. Wrong versions: the poke on a key the game moved (m12), not XORed back (after the
  // put-back, or on a skip), poking at the load cut, acting at k = 1.
  {
    Fixture f(Ctl('b'));
    f.RunTo(17);
    CheckEq("(b): not at a k = 1 point", Count(f.w.lines, "judge control b"), size_t(0));
    f.RunTo(32);
    GameWrite((kL1 << 12) + 5, uint8_t(Byte((kL1 << 12) + 5) ^ 0x33));  // m12: L1 moved between F and F + 1
    const uint8_t was = Byte(kL3 << 12);
    f.Cut();  // b = 33: the poke
    CheckEq("(b): its line (L1 passed over: m12)",
            Count(f.w.lines, "0 [rb] judge control b: key=0x40013 flow=- addr=0x40013000 old=" + Hex2(was) + " new=" +
                                 Hex2(was ^ 0xFFu) + " point=1"),
            size_t(1));
    CheckEq("(b): the byte poked between the cuts", Byte(kL3 << 12), uint8_t(was ^ 0xFF));
    f.Cut();  // b = 34: the load
    const PointResult p = Pt(f, 1);
    CheckEq("(b): skip none", SkipOf(p), std::string("none"));
    CheckEq("(b): still_differ 1 (predicted red)", p.still_differ, 1u);
    Check("(b): its key", Has(f.w.lines, "0 [rb] judge keys still i=1: 0x40013"));
    CheckEq("(b): putback_bad 0 (the XOR back after the re-hash)", p.putback_bad, 0u);
    CheckEq("(b): the byte back after the put-back (m2)", Byte(kL3 << 12), was);
    f.RunTo(48);
    Touch(f);
    f.RunTo(51);
    CleanAt(f, 2, "(b) next point");
    CheckEq("(b): one control line", Count(f.w.lines, "judge control b:"), size_t(1));
  }
  {  // BLK-3 / m2: the load refused: the byte back at the point's end, (b) acts again at the next k >= 2 point
    Fixture f(Ctl('b'));
    f.RunTo(32);
    const uint8_t was = Byte(kL1 << 12);
    f.Cut();
    LoadBusyOnce();
    f.Cut();
    Unbusy();
    CheckEq("(b) refused load: gpu_busy", SkipOf(Pt(f, 1)), std::string("gpu_busy"));
    CheckEq("(b) refused load: the byte back", Byte(kL1 << 12), was);
    f.RunTo(51);
    CheckEq("(b) refused load: acts again at point 2", Count(f.w.lines, "judge control b: key=0x40010 flow=- "
                                                                         "addr=0x40010000 old=" + Hex2(was) + " new=" +
                                                                         Hex2(was ^ 0xFFu) + " point=2"), size_t(1));
    CheckEq("(b) refused load: point 2 red", Pt(f, 2).still_differ, 1u);
  }
  {  // no filled cut below b_F + k at the first k >= 2 point: none, then the next one acts
    Fixture f(Ctl('b'));
    f.RunTo(32);
    f.w.park = Park::kTimeout;
    f.Cut();
    f.w.park = Park::kParked;
    f.Cut();
    CheckEq("(b) none: once", Count(f.w.lines, "0 [rb] judge control b: none"), size_t(1));
    f.RunTo(51);
    Check("(b) none: then acts at point 2", Has(f.w.lines, "point=2") && Has(f.w.lines, "judge control b: key="));
    f.j->Finish(*f.d);
    CheckEq("(b) none: not again at Finish", Count(f.w.lines, "judge control b: none"), size_t(1));
  }
  // (c) a skipped stack. Wrong versions: the skip never set (stacks_bad 0), not cleared after the load (a refused
  // load, noload: m6), a flow whose present stack equals F's.
  {
    Fixture f(Ctl('c'));
    f.RunTo(16);
    f.Present();
    const size_t at = Mark();
    f.Cut();
    const std::string log = Joined(at);
    Check("(c): set at step 9, before LoadFrame", log.find("guarded skip_stack drv_drain") != std::string::npos);
    Check("(c): cleared right after LoadFrame", log.find("write_ctx skip_stack fiber_stats") != std::string::npos);
    const PointResult p = Pt(f, 0);
    CheckEq("(c): its line (flow 0's snapshot serial)",
            Count(f.w.lines, "0 [rb] judge control c: key=- flow=500 addr=- old=- new=- point=0"), size_t(1));
    CheckEq("(c): stacks_bad 1 (predicted red)", p.stacks_bad, 1u);
    CheckEq("(c): putback_bad 0", p.putback_bad, 0u);
    CheckEq("(c): cleared after the load (GUARD)", f.w.skip_serial, uint64_t(0));
    SecondPoint(f);
    CleanAt(f, 1, "(c) next point");
    CheckEq("(c): one control line", Count(f.w.lines, "judge control c:"), size_t(1));
  }
  {  // a refused load: cleared whatever the result; acts again at the next point
    Fixture f(Ctl('c'));
    OnePoint(f, [] { LoadBusyOnce(); });
    Unbusy();
    CheckEq("(c) refused load: gpu_busy", SkipOf(Pt(f, 0)), std::string("gpu_busy"));
    CheckEq("(c) refused load: cleared (R289)", f.w.skip_serial, uint64_t(0));
    SecondPoint(f);
    CheckEq("(c) refused load: acts again at point 1", Count(f.w.lines, "judge control c: key=- flow=510 addr=- old=- "
                                                                          "new=- point=1"), size_t(1));
    CheckEq("(c) refused load: point 1 red", Pt(f, 1).stacks_bad, 1u);
  }
  {  // m6: noload clears it at step 13
    Fixture f(Ctl('c', true));
    OnePoint(f);
    CheckEq("(c) noload: cleared at step 13 (m6)", f.w.skip_serial, uint64_t(0));
    Check("(c) noload: it acted", Has(f.w.lines, "judge control c: key=- flow=500"));
  }
  {  // no flow moved: none once, then acts at the next point
    Fixture f(Ctl('c'));
    f.RunTo(17);
    CheckEq("(c) none: once", Count(f.w.lines, "0 [rb] judge control c: none"), size_t(1));
    SecondPoint(f);
    Check("(c) none: then acts at point 1",
          Has(f.w.lines, "judge control c: key=- flow=500 addr=- old=- new=- point=1"));
  }
  // (d) a key not put back. Wrong versions: every key put back (putback_bad 0), a key with no present change chosen.
  {
    Fixture f(Ctl('d'));
    OnePoint(f);
    const PointResult p = Pt(f, 0);
    CheckEq("(d): its line", Count(f.w.lines, "0 [rb] judge control d: key=0x40010 flow=- addr=0x40010000 old=- new=- "
                                              "point=0 rule=first scene_mt=unlisted"), size_t(1));
    CheckEq("(d): putback_bad 1 (predicted red)", p.putback_bad, 1u);
    Check("(d): its key", Has(f.w.lines, "0 [rb] judge keys putback i=0: 0x40010"));
    CheckEq("(d): still_differ 0", p.still_differ, 0u);
    SecondPoint(f);
    CleanAt(f, 1, "(d) next point");
  }
  {
    Fixture f(Ctl('d'));
    f.RunTo(17);
    CheckEq("(d) none: present_differ 0 -> none once", Count(f.w.lines, "0 [rb] judge control d: none"), size_t(1));
    SecondPoint(f);
    Check("(d) none: then acts at point 1", Has(f.w.lines, "judge control d: key=0x40010 flow=- addr=0x40010000 old=- "
                                                          "new=- point=1 rule=first scene_mt=unlisted"));
  }
  // (e) an outside byte poked. Wrong versions: not XORed back (at step 13, at a skip, on a stop), a page holding an
  // allowed range chosen, the poke before the outside copy (no red).
  const uint8_t o0 = uint8_t(kO0 * 7u);
  const std::string e_line = "0 [rb] judge control e: key=0x50000 flow=- addr=0x50000000 old=" + Hex2(o0) + " new=" +
                             Hex2(o0 ^ 0xFFu);
  {
    Fixture f(Ctl('e'));
    OnePoint(f);
    const PointResult p = Pt(f, 0);
    CheckEq("(e): its line", Count(f.w.lines, e_line + " point=0"), size_t(1));
    CheckEq("(e): outside_changed 1 (predicted red)", p.outside_changed, 1u);
    Check("(e): its key", Has(f.w.lines, "0 [rb] judge keys outside i=0: 0x50000"));
    CheckEq("(e): the byte back after the point", Byte(kO0 << 12), o0);
    SecondPoint(f);
    CleanAt(f, 1, "(e) next point");
    CheckEq("(e): one control line", Count(f.w.lines, "judge control e:"), size_t(1));
  }
  {  // BLK-3: the load refused: the byte back, acts again at the next point
    Fixture f(Ctl('e'));
    OnePoint(f, [] { LoadBusyOnce(); });
    Unbusy();
    CheckEq("(e) refused load: gpu_busy", SkipOf(Pt(f, 0)), std::string("gpu_busy"));
    CheckEq("(e) refused load: the byte back", Byte(kO0 << 12), o0);
    SecondPoint(f);
    CheckEq("(e) refused load: acts again at point 1", Count(f.w.lines, e_line + " point=1"), size_t(1));
    CheckEq("(e) refused load: point 1 red", Pt(f, 1).outside_changed, 1u);
    CheckEq("(e) refused load: the byte back after point 1", Byte(kO0 << 12), o0);
  }
  {  // a stop past step 8 (fiber event inside the load): the byte back before the stopped line
    Fixture f(Ctl('e'));
    OnePoint(f, [] {
      W->on_call = [](const std::string& c) {
        if (c == "load_fibers") W->stats.flows += 1;
      };
    });
    W->on_call = nullptr;
    Check("(e) stop: stopped", Has(f.w.lines, "2 [rb] judge stopped: fiber event inside a load"));
    CheckEq("(e) stop: the byte back (BLK-3)", Byte(kO0 << 12), o0);
  }
  {
    JudgeConfig c = Ctl('e');
    c.outside = {{kO1, kO1 + 1}};  // only the page holding the register's range
    Fixture f(c);
    OnePoint(f);
    CheckEq("(e) none: once", Count(f.w.lines, "0 [rb] judge control e: none"), size_t(1));
    CheckEq("(e) none: outside_changed 0", Pt(f, 0).outside_changed, 0u);
  }
  // (f) the driver's nv write-back skipped at every load. Wrong versions: set only once, cleared, not set.
  {
    Fixture f(Ctl('f'));
    f.RunTo(16);
    f.Present();
    const size_t at = Mark();
    f.Cut();
    Check("(f): LoadFrame wrote no nv set", Joined(at).find("drv_write_nv") == std::string::npos);
    CheckEq("(f): its line", Count(f.w.lines, "0 [rb] judge control f: key=- flow=- addr=- old=- new=- point=0"),
            size_t(1));
    CheckEq("(f): block_bad 2 (both nv sets moved: predicted red)", Pt(f, 0).block_bad, 2u);
    CheckEq("(f): putback_bad 0", Pt(f, 0).putback_bad, 0u);
    SecondPoint(f);
    CheckEq("(f): point 1 red too (nv set 11 moved)", Pt(f, 1).block_bad, 1u);
    CheckEq("(f): one control line", Count(f.w.lines, "judge control f:"), size_t(1));
  }
  // Finish: a control that never acted logs none, once (BLK-3).
  for (char x : std::string("abcdef")) {
    Fixture f(Ctl(x));
    f.Cut();
    f.j->Finish(*f.d);
    f.j->Finish(*f.d);
    CheckEq(std::string("(") + x + ") never acted: none at Finish, once",
            Count(f.w.lines, std::string("0 [rb] judge control ") + x + ": none"), size_t(1));
  }
  {
    Fixture f;
    f.RunTo(17);
    f.j->Finish(*f.d);
    CheckEq("no control: no control line", Count(f.w.lines, "judge control"), size_t(0));
  }
}

// Two rows T16d left without one (T16d report "No row"; T16d brief 5c).
void TestLeftRows() {
  Group("rows T16d left: the outside buffer over capacity; a record read that fails");
  {
    JudgeConfig c = Small();
    c.outside.push_back({0x60000u, 0x60600u});  // not committed at the first sample: buffer 5 x 5 / 4 + 1024 = 1030
    Fixture f(c);
    f.RunTo(17);
    CheckEq("outside capacity: point 0 executed", SkipOf(Pt(f, 0)), std::string("none"));
    for (uint32_t k = 0; k < 1100; ++k) W->pages[0x60000u + k].committed = true;
    f.RunTo(34);
    CheckEq("outside capacity: a later point needing more pages -> no_memory", SkipOf(Pt(f, 1)),
            std::string("no_memory"));
  }
  {  // as coded: page_ptr null for a record's page stops the judge ("page_ptr null"), no point line
    Fixture f;
    f.RunTo(15);
    W->ptr_null.insert(kRecBPage2);
    f.Cut();
    Check("record read at F fails: stopped page_ptr null", Has(f.w.lines, "2 [rb] judge stopped: page_ptr null"));
    CheckEq("record read at F fails: no point", NPoints(f), size_t(0));
  }
  {
    Fixture f;
    OnePoint(f, [] { W->ptr_null.insert(kRecBPage2); });
    Check("record read at step 8 fails: stopped page_ptr null", Has(f.w.lines, "2 [rb] judge stopped: page_ptr null"));
    CheckEq("record read at step 8 fails: no point", NPoints(f), size_t(0));
    CheckEq("record read at step 8 fails: no retire", f.d->Totals().retired_by_test.load(), uint64_t(0));
  }
}

// ---- T16 fix 1 (ledger R302, R303): the whole-T16 review's rows -----------------------------------------------------
// 160 clean executed points (20 at each k = 1..8; the game writes three listed bytes between each F and its load, as
// DumpRun), then point 160 sampled at b = 2576 (k = 1, its load due at b = 2577) with its present written.
void Clean160(Fixture& f) {
  for (uint32_t i = 0; i <= 160; ++i) {
    f.RunTo(16ull * (i + 1));
    for (uint32_t a : {(kL1 << 12) + 5, (kL3 << 12) + 9, (kP1 << 12) + 1}) {
      GameWrite(a, uint8_t(Byte(a) ^ uint8_t(1 + i % 255)));
    }
  }
}
// An outside range of 600 committed pages beside Small's (W4, the S5 check's B2: past the 256-page period).
JudgeConfig Big() {
  JudgeConfig c = Small();
  c.outside.push_back({0x60000u, 0x60000u + 600u});
  return c;
}
void BigPages(World& w) {
  for (uint32_t k = 0; k < 600; ++k) w.pages[0x60000u + k].committed = true;
}
// Closes the driver at the 10th guarded call (after the driver's load when after_load); *more counts the guarded calls
// after that one.
void CloseAtGuarded(bool after_load, std::shared_ptr<int> more) {
  auto n = std::make_shared<int>(0);
  auto loaded = std::make_shared<bool>(false);
  W->on_call = [n, loaded, more, after_load](const std::string& c) {
    if (c == "load") *loaded = true;
    if (c != "guarded" || (after_load && !*loaded)) return;
    if (*more >= 0) ++*more;
    if (++*n == 10) {
      D->Close();
      *more = 0;
    }
  };
}

void TestFix1() {
  Group("T16 fix 1: W1 stop verdict, W2 control acted, W4 closing in the long loops, W5 left poked, W6 bundle key, "
        "W9 k = 8");
  // W1 (B-F1, m1): the same 160 clean points: no stop -> PASS; a step-11 stop -> FAIL why=stopped; a closing -> PASS.
  {
    Fixture f;
    Clean160(f);
    CheckEq("W1 no stop: Finish printed", f.j->Finish(*f.d), true);
    Check("W1 no stop: 160 executed, 20 a k (precondition)",
          Has(f.w.lines, "points=161 executed=160 skipped_round_ended=1 per_k=20,20,20,20,20,20,20,20 "));
    Check("W1 no stop: PASS why=- (precondition)",
          Has(f.w.lines, " verdict=PASS why=- host_stack_skipped=0 control=- acted=0"));
  }
  {
    Fixture f;
    Clean160(f);
    W->on_call = [](const std::string& c) {
      if (c == "load_fibers") W->stats.flows += 1;
    };
    f.Cut();  // b = 2577: point 160's load, then the step-11 stop
    W->on_call = nullptr;
    Check("W1 step-11 stop: stopped (precondition)", Has(f.w.lines, "2 [rb] judge stopped: fiber event inside a load"));
    f.j->Finish(*f.d);
    Check("W1 step-11 stop: 160 points, 20 a k (the stopped point left out)",
          Has(f.w.lines, "0 [rb] judge totals: points=160 executed=160 per_k=20,20,20,20,20,20,20,20 "));
    Check("W1 step-11 stop: totals FAIL why=stopped",
          Has(f.w.lines, " verdict=FAIL why=stopped host_stack_skipped=0 control=- acted=0"));
  }
  {
    Fixture f;
    Clean160(f);
    ArmClose("jdrain", 1);
    f.Cut();  // b = 2577: closing before step 7's drain
    W->on_call = nullptr;
    CheckEq("W1 closing stop: stopped closing (precondition, exact line)", Exact(f.w.lines, kStopClosing), size_t(1));
    f.j->Finish(*f.d);
    Check("W1 closing stop: totals PASS why=-",
          Has(f.w.lines, "0 [rb] judge totals: points=160 executed=160 per_k=20,20,20,20,20,20,20,20 slow=0 "
                         "verdict=PASS why=- host_stack_skipped=0 control=- acted=0"));
  }
  // W2 (B-F2, B3) and W5 (B-F5, m3): (b) pokes at a point the run's end round-ends, no later eligible point.
  {
    Fixture f(Ctl('b'));
    f.RunTo(32);  // point 0 executed (k = 1: (b) not eligible); point 1 sampled (k = 2)
    const uint8_t was = Byte(kL1 << 12);
    f.Cut();  // b = 33: the poke
    Check("W5 round-ended (b): poked (precondition)", Has(f.w.lines, "0 [rb] judge control b: key=0x40010 flow=- "));
    f.j->Finish(*f.d);
    CheckEq("W5 round-ended (b): point 1 round_ended (precondition)", SkipOf(Pt(f, 1)), std::string("round_ended"));
    CheckEq("W5 round-ended (b): the left poked line, once, level 1",
            Count(f.w.lines, "1 [rb] judge control b: left poked key=0x40010 addr=0x40010000 old=" + Hex2(was) +
                                 " new=" + Hex2(was ^ 0xFFu) + " point=1"),
            size_t(1));
    CheckEq("W5 round-ended (b): the byte not written back at Finish (GUARD)", Byte(kL1 << 12), uint8_t(was ^ 0xFF));
    Check("W2 round-ended (b): totals control=b acted=0", Has(f.w.lines, " control=b acted=0"));
    f.j->Finish(*f.d);
    CheckEq("W5 round-ended (b): a second Finish prints no second line", Count(f.w.lines, "left poked"), size_t(1));
  }
  {
    Fixture f(Ctl('b'));
    f.RunTo(32);
    f.Cut();  // b = 33: the poke
    LoadBusyOnce();
    f.Cut();  // b = 34: the load refused (gpu_busy): the byte XORed back at the point's end, not at Finish
    Unbusy();
    CheckEq("W5 refused (b): no left poked line at a point's end", Count(f.w.lines, "left poked"), size_t(0));
    f.RunTo(51);  // point 2 (k = 3) acts and executes
    CheckEq("W2 refused (b): point 2 executed (precondition)", SkipOf(Pt(f, 2)), std::string("none"));
    f.j->Finish(*f.d);
    CheckEq("W5 executed (b): no left poked line", Count(f.w.lines, "left poked"), size_t(0));
    Check("W2 executed (b): totals control=b acted=1", Has(f.w.lines, " control=b acted=1"));
  }
  {
    Fixture f(Ctl('f'));
    f.RunTo(17);
    f.j->Finish(*f.d);
    Check("W2 (f): totals control=f acted=1", Has(f.w.lines, " control=f acted=1"));
  }
  {
    Fixture f(Ctl('c'));
    f.Cut();
    f.j->Finish(*f.d);
    Check("W2 (c) never acted: totals control=c acted=0", Has(f.w.lines, " control=c acted=0"));
  }
  // W4 (B-F4, B2): closing inside step 8's outside copy and inside step 12's outside compare: no point line, at most
  // 256 further guarded calls (BASE: every one of the 605 pages). T18-0 (R398 (1)): step 8's is a closing stop; step
  // 12's is after a kOk load, so the compares left are skipped, steps 13-14 run (no guarded call) and the stop is
  // "closing after load".
  for (int at12 = 0; at12 < 2; ++at12) {
    const std::string w = at12 ? "W4 closing in step 12's outside loop" : "W4 closing in step 8's outside copy";
    Fixture f(Big(), &BigPages);
    f.RunTo(16);
    f.Present();
    auto more = std::make_shared<int>(-1);
    CloseAtGuarded(at12 != 0, more);
    f.Cut();
    W->on_call = nullptr;
    CheckEq(w + ": the stop line once, exact", Exact(f.w.lines, at12 ? kStopAfterLoad : kStopClosing), size_t(1));
    CheckEq(w + ": no point", NPoints(f), size_t(0));
    Check(w + ": no point line", !Has(f.w.lines, "judge point"));
    CheckEq(w + ": no retire", f.d->Totals().retired_by_test.load(), uint64_t(0));
    Check(w + ": the close landed (precondition)", *more >= 0);
    Check(w + ": at most 256 guarded calls after the close: " + std::to_string(*more), *more >= 0 && *more <= 256);
  }
  // W6 (B-F6, m4): the bundle key listed whole, then masked (its word at page offset 0x010, inside bytes 0-0x7FF; the
  // vblank word 0xAC0 is outside the same mask, so a line that copies the vblank key's answers prints 1).
  for (int masked = 0; masked < 2; ++masked) {
    Fixture f(Small(), [masked](World& w) {
      w.listed = {kL1, kL3, kU, kO1, kL2, kP1, kP2, kP3};
      if (masked) w.masks[kO1] = w.masks[kL2];
    });
    f.RunTo(16);
    CheckEq(std::string("W6 bundle ") + (masked ? "masked" : "whole") + ": the line",
            Count(f.w.lines, std::string("0 [rb] judge vblank key: listed=1 masked=1 word_outside_mask=1 bundle key: ") +
                                 (masked ? "listed=1 masked=1 word_outside_mask=0" : "listed=1 masked=0 word_outside_mask=na")),
            size_t(1));
  }
  // W9 (B-F9): a k = 8 point after retires, through the real driver (F still in the ring at F + 8, the load executed).
  {
    Fixture f;
    for (uint32_t i = 0; i < 8; ++i) {
      f.RunTo(16ull * (i + 1));
      for (uint32_t a : {(kL1 << 12) + 5, (kL3 << 12) + 9, (kP1 << 12) + 1}) {
        GameWrite(a, uint8_t(Byte(a) ^ uint8_t(0x11 + i)));
      }
    }
    const uint64_t retired = f.d->Totals().retired_by_test.load();
    Check("W9: retires before the k = 8 point (precondition)", retired > 0);
    f.RunTo(136);
    const PointResult p = Pt(f, 7);
    CheckEq("W9: point 7 k 8", p.k, 8u);
    CheckEq("W9: point 7 executed", SkipOf(p), std::string("none"));
    CheckEq("W9: point 7 b_F 128", p.b_f, 128u);
    CheckEq("W9: present_differ 3", p.present_differ, 3u);
    CheckEq("W9: still_differ 0", p.still_differ, 0u);
    CheckEq("W9: stacks_bad 0", p.stacks_bad, 0u);
    CheckEq("W9: block_bad 0", p.block_bad, 0u);
    CheckEq("W9: putback_bad 0", p.putback_bad, 0u);
    Check("W9: point 7 retired too", f.d->Totals().retired_by_test.load() > retired);
  }
}

// Z37 (T16e brief; ledger R296): the round trip through tools/rb_judge_report.py, the production reader as the oracle.
// Only when RB_JUDGE_POINT_DUMP names a folder: two runs of 8 x 21 points (21 executed points for each k = 1..8) write
// every line their fake log received (the driver's and the judge's, in order, text only, no level prefix, LF) to
// <folder>/pass.log (a PASS by Z17) and <folder>/fail.log (the same run with control (b): still_differ, a FAIL). The
// game writes three listed bytes between each F and its load cut, XORed with a value that changes per point (m4: a
// fixed value would leave the next F holding it, present_differ 0). Unset: nothing runs, no check is added.
void DumpRun(const std::string& path, JudgeConfig jc, const char* verdict) {
  Fixture f(jc);
  const uint32_t points = 8 * 21;
  for (uint32_t i = 0; i < points; ++i) {
    f.RunTo(16ull * (i + 1));
    for (uint32_t a : {(kL1 << 12) + 5, (kL3 << 12) + 9, (kP1 << 12) + 1}) {
      GameWrite(a, uint8_t(Byte(a) ^ uint8_t(1 + i % 255)));
    }
  }
  f.RunTo(16ull * (points + 1) - 1);  // the last point's load cut is past
  f.d->Close();
  f.j->Finish(*f.d);
  std::FILE* out = std::fopen(path.c_str(), "wb");
  Check("dump: " + path + " opened", out != nullptr);
  if (out == nullptr) return;
  for (const std::string& l : f.w.lines) {
    const size_t sp = l.find(' ');
    std::fprintf(out, "%s\n", sp == std::string::npos ? l.c_str() : l.c_str() + sp + 1);
  }
  std::fclose(out);
  Check(std::string("dump: ") + path + " totals line says verdict=" + verdict,
        Has(f.w.lines, std::string("verdict=") + verdict));
  Check("dump: " + path + " holds the driver's totals line", Has(f.w.lines, "[rb] totals:"));
}
void TestDump() {
  const char* const folder = std::getenv("RB_JUDGE_POINT_DUMP");
  if (folder == nullptr || folder[0] == 0) return;
  Group("Z37 dump (RB_JUDGE_POINT_DUMP)");
  DumpRun(std::string(folder) + "/pass.log", Small(), "PASS");
  DumpRun(std::string(folder) + "/fail.log", Ctl('b'), "FAIL");
}

// T16 fix 2 (X4, the S5 check's M4): an empty watched set makes no committed_keys call, at the sample or at step 5.
void TestNoKeys() {
  Group("no listed keys: no committed_keys call (T16 fix 2)");
  Fixture f(Small(), [](World& w) { w.listed.clear(); });
  f.RunTo(15);
  size_t at = Mark();
  f.Cut();
  const std::string sample = Joined(at);
  Check("no keys: the sample read the watched set (precondition)", sample.find("listed_keys") != std::string::npos);
  Check("no keys: no committed_keys at the sample (GUARD-on-stub: a per-key loop makes none either)",
        sample.find("committed_keys") == std::string::npos);
  f.Present();
  at = Mark();
  f.Cut();
  const std::string load = Joined(at);
  CheckEq("no keys: the point ran (precondition)", NPoints(f), size_t(1));
  Check("no keys: no committed_keys at step 5 (GUARD-on-stub)", load.find("committed_keys") == std::string::npos);
}

// ---- T17b (ledger R330, R332, R333): the D3D vblank record and the host-only guest stacks, each counted apart ------
// Wrong versions each row separates: the record at a hard-coded 0x400044F0 (the default device puts it there, so the
// placements below move it), the callback check skipped, 16 bytes cut to 4, the record or the stacks folded into
// free_running, the re-check at step 8 skipped, the stack list read once (not per point), control (e) blind to stacks
// or the record. The host-only filter (is_guest_thread, pcr_ptr) lives in the glue and is not host-testable: the
// glue's once line is its check in the first run. T17c (R347, S5 M3/M4): the stack checks (read_ok, low < high, the
// 0x70000000..0x7F000000 bounds) moved into the judge, so every stack below lies inside the bounds (T17b's rows placed
// them on the outside pages 0x50000-0x50003 and 0x40004; each row's outside range and pages moved with it, its intent
// unchanged; the bound rows themselves are TestT17c's).
JudgeConfig WithOutside(std::initializer_list<std::pair<uint32_t, uint32_t>> more, char control = 0) {
  JudgeConfig c = Small();
  for (const auto& r : more) c.outside.push_back(r);
  c.control = control;
  return c;
}
// One point whose LoadFrame flips the bytes at `addrs` (after step 8's outside copy, before step 12's compare).
void FlipInsideLoad(Fixture& f, std::vector<uint32_t> addrs) {
  OnePoint(f, [addrs] {
    W->on_call = [addrs](const std::string& c) {
      if (c == "drv_drain") {
        for (const uint32_t a : addrs) Byte(a) ^= 0x01;
      }
    };
  });
  W->on_call = nullptr;
}

void TestT17b() {
  Group("T17b: the vblank record (located, re-checked, classed) and the host-only guest stacks (per point, classed)");
  {
    Fixture f;
    CheckEq("T17b: before the first sample, allowed holds the two words", f.j->Allowed().size(), size_t(2));
    f.RunTo(16);
    const std::vector<Range> al = f.j->Allowed();
    CheckEq("T17b found: allowed has three entries", al.size(), size_t(3));
    Check("T17b found: the third is {device + 15600, 16}",
          al.size() == 3 && al[2].address == kDevice + 15600 && al[2].bytes == 16);
    CheckEq("T17b found: the once line",
            Count(f.w.lines, "0 [rb] judge vblank record: device=40000800 range 0x400044F0+16 callback=82766400"),
            size_t(1));
    f.Present();
    f.RunTo(40);
    CheckEq("T17b found: the once line once over three points", Count(f.w.lines, "judge vblank record:"), size_t(1));
    CheckEq("T17b found: no stop (GUARD)", Count(f.w.lines, "judge stopped:"), size_t(0));
  }
  // The refusals at the first sample: device 0, a wrong callback.
  const struct { const char* what; uint32_t device, callback; const char* line; } bad[] = {
      {"device 0", 0, kVblankCallback, "2 [rb] judge: no vblank record device=00000000 callback=00000000 read=ok"},
      {"wrong callback", kDevice, 0x82766404u,
       "2 [rb] judge: no vblank record device=40000800 callback=82766404 read=ok"},
  };
  for (const auto& b : bad) {
    const std::string w = std::string("T17b ") + b.what;
    Fixture f(Small(), [b](World& wd) { PlaceDevice(wd, b.device, b.callback); });
    f.RunTo(16);
    CheckEq(w + ": the ERROR line", Count(f.w.lines, b.line), size_t(1));
    CheckEq(w + ": stopped no vblank record", Count(f.w.lines, "2 [rb] judge stopped: no vblank record"), size_t(1));
    CheckEq(w + ": no once line", Count(f.w.lines, "judge vblank record:"), size_t(0));
    CheckEq(w + ": allowed keeps two", f.j->Allowed().size(), size_t(2));
    f.RunTo(40);
    CheckEq(w + ": no point after the stop", NPoints(f), size_t(0));
    f.j->Finish(*f.d);
    Check(w + ": totals why ends no_vblank_record+stopped",
          Has(f.w.lines, "+no_vblank_record+stopped host_stack_skipped=0 control=- acted=0"));
  }
  // The re-check at step 8: the device word, then the callback word, changed between two points.
  for (int which = 0; which < 2; ++which) {
    const std::string w = which == 0 ? "T17b device moved" : "T17b callback changed";
    Fixture f;
    OnePoint(f);
    CheckEq(w + ": point 0 executed (precondition)", SkipOf(Pt(f, 0)), std::string("none"));
    if (which == 0) {
      PlaceDevice(f.w, 0x40001000u);  // another device, its callback right: still a change
    } else {
      PutBe32(f.w, kDevice + kVblankCallbackOffset, 0);
    }
    f.RunTo(34);  // point 1: sampled at b = 32, its load at 34 (k = 2)
    CheckEq(w + ": the ERROR line",
            Count(f.w.lines, which == 0 ? "2 [rb] judge: no vblank record device=40001000 callback=82766400 read=ok"
                                        : "2 [rb] judge: no vblank record device=40000800 callback=00000000 read=ok"),
            size_t(1));
    CheckEq(w + ": stopped no vblank record", Count(f.w.lines, "2 [rb] judge stopped: no vblank record"), size_t(1));
    CheckEq(w + ": point 1 abandoned (no point line)", NPoints(f), size_t(1));
  }
  // T17b fix 1 (M-7): an unreadable word says read=fault; the same zeros read as words (device 0 above, the callback
  // changed to 0 above) say read=ok. (a) the device pointer's page null at the first sample; (b) the callback word's
  // page null at the first sample; (c) the callback word's page null at point 1's step 8 (the re-check).
  const struct { const char* what; uint32_t key; int at; const char* line; } unreadable[] = {
      {"device word unreadable", kD3dDevicePtr >> 12, 16,
       "2 [rb] judge: no vblank record device=00000000 callback=00000000 read=fault"},
      {"callback word unreadable", (kDevice + kVblankCallbackOffset) >> 12, 16,
       "2 [rb] judge: no vblank record device=40000800 callback=00000000 read=fault"},
      {"callback word unreadable at step 8", (kDevice + kVblankCallbackOffset) >> 12, 34,
       "2 [rb] judge: no vblank record device=40000800 callback=00000000 read=fault"},
  };
  for (const auto& u : unreadable) {
    const std::string w = std::string("T17b fix1 ") + u.what;
    Fixture f;
    if (u.at == 34) {
      OnePoint(f);
      CheckEq(w + ": point 0 executed (precondition)", SkipOf(Pt(f, 0)), std::string("none"));
    }
    f.w.ptr_null.insert(u.key);
    f.RunTo(u.at);
    CheckEq(w + ": the ERROR line says read=fault", Count(f.w.lines, u.line), size_t(1));
    CheckEq(w + ": no read=ok line", Count(f.w.lines, "read=ok"), size_t(0));
    CheckEq(w + ": stopped no vblank record", Count(f.w.lines, "2 [rb] judge stopped: no vblank record"), size_t(1));
  }
  // Classes: the record's last byte, the byte after it, the byte before it (outside page 0x40004 walked).
  const struct { uint32_t off, record, outside; } cls[] = {{15615, 1, 0}, {15616, 0, 1}, {15599, 0, 1}};
  for (const auto& c : cls) {
    const std::string w = "T17b device+" + std::to_string(c.off);
    Fixture f(WithOutside({{0x40004u, 0x40005u}}));
    FlipInsideLoad(f, {kDevice + c.off});
    const PointResult p = Pt(f, 0);
    CheckEq(w + ": vblank_record", p.vblank_record, c.record);
    CheckEq(w + ": outside_changed", p.outside_changed, c.outside);
    CheckEq(w + ": free_running 0", p.free_running, 0u);
    CheckEq(w + ": host_stack 0", p.host_stack, 0u);
    CheckEq(w + ": its key line", Count(f.w.lines, c.record ? "0 [rb] judge keys vblank_record i=0: 0x40004"
                                                            : "0 [rb] judge keys outside i=0: 0x40004"),
            size_t(1));
  }
  // Across a page: (a) the callback word crosses 0x40005000 (device 0x40001312: +15596 = 0x40004FFE), located;
  // (b) the record crosses it (device 0x40001308: record 0x40004FF8..0x40005008), located and classed.
  {
    Fixture f(Small(), [](World& w) { PlaceDevice(w, 0x40001312u); });
    f.RunTo(15);
    const size_t at = Mark();
    f.Cut();
    Check("T17b callback across a page: three page reads (one for the device word, two for the callback)",
          Joined(at).find("alloc x3 page_ptr guarded page_ptr guarded page_ptr guarded committed_keys") !=
              std::string::npos);
    CheckEq("T17b callback across a page: located",
            Count(f.w.lines, "0 [rb] judge vblank record: device=40001312 range 0x40005002+16 callback=82766400"),
            size_t(1));
    f.Present();
    f.Cut();
    CheckEq("T17b callback across a page: re-checked at step 8, the point executed", SkipOf(Pt(f, 0)),
            std::string("none"));
  }
  {
    Fixture f(WithOutside({{0x40004u, 0x40006u}}), [](World& w) {
      PlaceDevice(w, 0x40001308u);
      w.pages[0x40005u].committed = true;
    });
    FlipInsideLoad(f, {0x40004FF8u, 0x40005007u});
    const PointResult p = Pt(f, 0);
    CheckEq("T17b record across a page: located", Count(f.w.lines, "range 0x40004FF8+16"), size_t(1));
    CheckEq("T17b record across a page: both pages vblank_record", p.vblank_record, 2u);
    CheckEq("T17b record across a page: outside_changed 0", p.outside_changed, 0u);
    CheckEq("T17b record across a page: the key line",
            Count(f.w.lines, "0 [rb] judge keys vblank_record i=0: 0x40004 0x40005"), size_t(1));
  }
  // Host stacks: a changed page inside a returned range, one outside every returned range, the list per point.
  // T17c: the stack page 0x70003 (inside the bounds) is walked as an outside page (kS3Out).
  {
    Fixture f(WithOutside({{0x70003u, 0x70004u}}), [](World& w) {
      w.pages[0x70003u];
      w.hstacks = {HostStack{4, Range{0x70003000u, 0x1000}}};
      w.hstacks_skipped = 2;
    });
    FlipInsideLoad(f, {0x70003020u});
    const PointResult p = Pt(f, 0);
    CheckEq("T17b stack: host_stack 1", p.host_stack, 1u);
    CheckEq("T17b stack: outside_changed 0", p.outside_changed, 0u);
    CheckEq("T17b stack: free_running 0", p.free_running, 0u);
    CheckEq("T17b stack: vblank_record 0", p.vblank_record, 0u);
    CheckEq("T17b stack: its key line", Count(f.w.lines, "0 [rb] judge keys host_stack i=0: 0x70003"), size_t(1));
    CheckEq("T17b stack: the once line",
            Count(f.w.lines, "0 [rb] judge host stacks: n=1 4:[0x70003000,0x70004000)"), size_t(1));
    Check("T17b stack: the point line's fields",
          Has(f.w.lines, " free_running=0 vblank_record=0 host_stack=1 host_pcr=0 outside_fault=0 "));
    f.j->Finish(*f.d);
    Check("T17b stack: totals host_stack_skipped=2", Has(f.w.lines, " host_stack_skipped=2 control=- acted=0"));
  }
  {
    Fixture f(Small(), [](World& w) { w.hstacks = {HostStack{4, Range{0x700D0000u, 0x20000}}}; });
    FlipInsideLoad(f, {(kO3 << 12) + 0x20});
    const PointResult p = Pt(f, 0);
    CheckEq("T17b page outside every stack: outside_changed 1", p.outside_changed, 1u);
    CheckEq("T17b page outside every stack: host_stack 0", p.host_stack, 0u);
    CheckEq("T17b page outside every stack: the once line (jp2a's thread 4)",
            Count(f.w.lines, "0 [rb] judge host stacks: n=1 4:[0x700D0000,0x700F0000)"), size_t(1));
  }
  {
    // no stacks at point 0; a stack over 0x70003 from point 1 on
    Fixture f(WithOutside({{0x70003u, 0x70004u}}), [](World& w) { w.pages[0x70003u]; });
    FlipInsideLoad(f, {0x70003020u});
    CheckEq("T17b per point: point 0 outside_changed 1 (no stack yet)", Pt(f, 0).outside_changed, 1u);
    CheckEq("T17b per point: the once line with no stacks", Count(f.w.lines, "0 [rb] judge host stacks: n=0"),
            size_t(1));
    f.w.hstacks = {HostStack{9, Range{0x70003000u, 0x1000}}};
    f.RunTo(32);
    W->on_call = [](const std::string& c) {
      if (c == "drv_drain") Byte(0x70003020u) ^= 0x01;
    };
    f.RunTo(34);
    W->on_call = nullptr;
    CheckEq("T17b per point: point 1 executed (precondition)", SkipOf(Pt(f, 1)), std::string("none"));
    CheckEq("T17b per point: point 1 host_stack 1 (the list read at its own step 8)", Pt(f, 1).host_stack, 1u);
    CheckEq("T17b per point: point 1 outside_changed 0", Pt(f, 1).outside_changed, 0u);
    CheckEq("T17b per point: the once line once", Count(f.w.lines, "judge host stacks:"), size_t(1));
  }
  // T17b fix 1 (M-2): 65 stacks, one past the cap of 64. Stack 0 (thread 100) covers 0x70000; stacks 1-63 lie at
  // 0x70000000 + i * 0x10000; the 65th (thread 164) covers 0x70003 and is left out. A byte flipped in 0x70000 and one
  // in 0x70003: host_stack 1 (the kept stack), outside_changed 1 (the dropped one). (T17c: 0x50000/0x50003 before.) Two
  // executed points, so the totals show the sum over the walks: 2 * (3 from the op + 1 past the cap) = 8 (M-3 (b); 4 =
  // not summed, 6 = the (n - kept) term dropped, 2 = the op's skipped dropped). The once line prints n=65 (the op's
  // count, threads found) and lists the 64 kept stacks only.
  {
    Fixture f(WithOutside({{0x70000u, 0x70004u}}), [](World& w) {
      w.pages[0x70000u];
      w.pages[0x70003u];
      w.hstacks.push_back(HostStack{100, Range{0x70000000u, 0x1000}});
      for (uint32_t i = 1; i < 64; ++i) w.hstacks.push_back(HostStack{100 + i, Range{0x70000000u + i * 0x10000u, 0x1000}});
      w.hstacks.push_back(HostStack{164, Range{0x70003000u, 0x1000}});
      w.hstacks_skipped = 3;
    });
    FlipInsideLoad(f, {0x70000020u, 0x70003020u});
    const PointResult p = Pt(f, 0);
    CheckEq("T17b fix1 cap: 65 stacks in the fake (precondition)", f.w.hstacks.size(), size_t(65));
    CheckEq("T17b fix1 cap: point 0 executed (precondition)", SkipOf(p), std::string("none"));
    CheckEq("T17b fix1 cap: host_stack 1 (the kept stack over 0x70000)", p.host_stack, 1u);
    CheckEq("T17b fix1 cap: outside_changed 1 (the 65th stack's page)", p.outside_changed, 1u);
    CheckEq("T17b fix1 cap: the 65th's page in the outside keys",
            Count(f.w.lines, "0 [rb] judge keys outside i=0: 0x70003"), size_t(1));
    CheckEq("T17b fix1 cap: the once line says n=65 and starts with stack 0",
            Count(f.w.lines, "0 [rb] judge host stacks: n=65 100:[0x70000000,0x70001000) 101:[0x70010000,"), size_t(1));
    CheckEq("T17b fix1 cap: the once line ends with the 64th kept stack",
            Count(f.w.lines, " 163:[0x703F0000,0x703F1000)"), size_t(1));
    CheckEq("T17b fix1 cap: the 65th not listed", Count(f.w.lines, " 164:["), size_t(0));
    f.RunTo(34);
    CheckEq("T17b fix1 cap: point 1 executed (precondition)", SkipOf(Pt(f, 1)), std::string("none"));
    f.j->Finish(*f.d);
    Check("T17b fix1 cap: totals host_stack_skipped=8 (summed over two walks)",
          Has(f.w.lines, " host_stack_skipped=8 control=- acted=0"));
  }
  // T17b fix 1 (M-6): a stack's low edge ([low, high) starts at low): a stack starting one byte past the changed byte
  // leaves it kChanged (a low bound taken as low - 1 would class it kHostStack).
  {
    Fixture f(WithOutside({{0x70003u, 0x70004u}}), [](World& w) {
      w.pages[0x70003u];
      w.hstacks = {HostStack{4, Range{0x70003021u, 0x10}}};
    });
    FlipInsideLoad(f, {0x70003020u});
    const PointResult p = Pt(f, 0);
    CheckEq("T17b fix1 low edge: outside_changed 1", p.outside_changed, 1u);
    CheckEq("T17b fix1 low edge: host_stack 0", p.host_stack, 0u);
  }
  // T17b fix 1 (M-6): one page with a stack byte and a record byte is kHostStack (host stack before the record).
  // T17c: the device at 0x70000800 puts the record at 0x700044F0, on the stack page 0x70004 (inside the bounds).
  constexpr uint32_t kDevice7 = 0x70000800u;
  {
    Fixture f(WithOutside({{0x70004u, 0x70005u}}), [](World& w) {
      PlaceDevice(w, kDevice7);
      w.hstacks = {HostStack{4, Range{0x70004000u, 0x10}}};
    });
    FlipInsideLoad(f, {0x70004000u, kDevice7 + kVblankRecordOffset});
    const PointResult p = Pt(f, 0);
    CheckEq("T17b fix1 stack + record on one page: host_stack 1", p.host_stack, 1u);
    CheckEq("T17b fix1 stack + record on one page: vblank_record 0", p.vblank_record, 0u);
    CheckEq("T17b fix1 stack + record on one page: outside_changed 0", p.outside_changed, 0u);
  }
  // T17b fix 1 (M-6): one byte inside both a stack and the record is a stack byte (the per-byte order, R333).
  {
    Fixture f(WithOutside({{0x70004u, 0x70005u}}), [](World& w) {
      PlaceDevice(w, kDevice7);
      w.hstacks = {HostStack{4, Range{kDevice7 + kVblankRecordOffset, 0x10}}};
    });
    FlipInsideLoad(f, {kDevice7 + kVblankRecordOffset});
    const PointResult p = Pt(f, 0);
    CheckEq("T17b fix1 byte in a stack and the record: host_stack 1", p.host_stack, 1u);
    CheckEq("T17b fix1 byte in a stack and the record: vblank_record 0", p.vblank_record, 0u);
  }
  // Control (e): its first outside key inside a host stack, then holding a record byte: it must pick another page.
  // The record row: the first key 0x50000 holds the record, so (e) picks 0x50003 (0x50001 holds the register's word,
  // 0x50002 is not committed). The stack rows (T17c: a stack must lie inside the bounds): an outside range walked
  // first, 0x70000 (which 0) or 0x70001 (which 2), holds the stack, so (e) passes it by and picks 0x50000.
  const uint8_t o3 = uint8_t(kO3 * 7u), o0 = uint8_t(kO0 * 7u);
  const std::string e3 = "0 [rb] judge control e: key=0x50003 flow=- addr=0x50003000 old=" + Hex2(o3) + " new=" +
                         Hex2(o3 ^ 0xFFu) + " point=0";
  const std::string e0 = "0 [rb] judge control e: key=0x50000 flow=- addr=0x50000000 old=" + Hex2(o0) + " new=" +
                         Hex2(o0 ^ 0xFFu) + " point=0";
  // T17b fix 1 (M-6): which == 2, a stack whose only byte in 0x70001 is the page's first (it ends at 0x70001001):
  // the page still holds a stack byte (Meets' high edge), so (e) must pass it by.
  for (int which = 0; which < 3; ++which) {
    const std::string w = which == 0 ? "T17b (e) stack" : which == 1 ? "T17b (e) record" : "T17b fix1 (e) stack edge";
    JudgeConfig c = Ctl('e');
    const uint32_t first = which == 0 ? 0x70000u : 0x70001u;
    if (which != 1) c.outside.insert(c.outside.begin(), std::make_pair(first, first + 1));
    Fixture f(c, [which, first](World& wd) {
      if (which == 0) {
        wd.pages[first];
        wd.hstacks = {HostStack{4, Range{0x70000000u, 0x1000}}};
      } else if (which == 2) {
        wd.pages[first];
        wd.hstacks = {HostStack{4, Range{0x70000F00u, 0x101}}};
      } else {
        PlaceDevice(wd, 0x50000F00u - kVblankRecordOffset);  // the record at 0x50000F00, past record A's bytes
      }
    });
    OnePoint(f);
    const bool rec = which == 1;
    CheckEq(w + ": its line names " + (rec ? "0x50003" : "0x50000"), Count(f.w.lines, rec ? e3 : e0), size_t(1));
    CheckEq(w + ": outside_changed 1 (its red)", Pt(f, 0).outside_changed, 1u);
    CheckEq(w + ": its key", Count(f.w.lines, rec ? "0 [rb] judge keys outside i=0: 0x50003"
                                                  : "0 [rb] judge keys outside i=0: 0x50000"),
            size_t(1));
    CheckEq(w + ": the byte back", rec ? Byte(kO3 << 12) : Byte(kO0 << 12), rec ? o3 : o0);
  }
}

// ---- T17c (ledger R347): the host-only threads' PCR pages counted apart (host_pcr), their changed bytes logged, the
// stack checks moved into the judge, control (d)'s fighter-state target. Wrong versions the rows separate: the PCR
// folded into host_stack or free_running; the PCR range [pcr, pcr + 0x2D8) instead of the page; the PCR dropped when
// the stack is skipped; a straddle's second page ignored; beyond_pcr always 0; the byte cap off by one or reset per
// point; the byte list ignoring the mask; kHostPcr counted as outside_changed; entries past the cap kept; each stack
// check removed; control (e) blind to PCR pages; control (d) always first, taking 0x83033 on equal hashes, or without
// the both test. The glue's pcr_ptr() == 0 filter is not host-testable (the glue is compiled by no host runner).
constexpr uint32_t kPcr4 = 0x30020000u;  // jp2a's thread 4 PCR (R346), its TLS page 0x3001F before it
using Ranges = std::vector<std::pair<uint32_t, uint32_t>>;
HostStack Hs(uint32_t id, uint32_t low, uint32_t bytes, uint32_t pcr, bool read_ok = true, bool inverted = false) {
  HostStack h{id, Range{low, bytes}};
  h.pcr = pcr;
  h.read_ok = read_ok;
  h.inverted = inverted;
  return h;
}
// One point (FlipInsideLoad) with `more` outside ranges walked (their pages made: zero bytes, committed), the
// host_stacks op answering `hs`, and `flips` XORed with 0x01 inside the load.
std::unique_ptr<Fixture> PcrPoint(const Ranges& more, std::vector<HostStack> hs, std::vector<uint32_t> flips,
                                  uint32_t op_skipped = 0) {
  JudgeConfig c = Small();
  for (const auto& r : more) c.outside.push_back(r);
  auto f = std::make_unique<Fixture>(c, [more, hs, op_skipped](World& w) {
    for (const auto& [a, b] : more) {
      for (uint32_t k = a; k < b; ++k) w.pages[k];
    }
    w.hstacks = hs;
    w.hstacks_skipped = op_skipped;
  });
  FlipInsideLoad(*f, flips);
  return f;
}

void TestT17c() {
  Group("T17c: host-only PCR pages counted apart with their bytes logged; stack checks in the judge; "
        "(d)'s fighter rule");
  const Ranges kPcrOut = {{0x3001Fu, 0x30022u}};  // the TLS page, the PCR page, the page after
  const std::string kLine4 = "0 [rb] judge host pcr bytes i=0 key=0x30020 thread=4 pcr=0x30020000 ";
  // (1) a good stack and a PCR: both lists; the byte line, the key line, the once line, the point line
  {
    auto f = PcrPoint({{0x3001Fu, 0x30022u}, {0x700EFu, 0x700F0u}}, {Hs(4, 0x700D0000u, 0x20000, kPcr4)},
                      {kPcr4 + 0x010, 0x700EFF23u});
    const PointResult p = Pt(*f, 0);
    CheckEq("T17c both: point 0 executed (precondition)", SkipOf(p), std::string("none"));
    CheckEq("T17c both: host_pcr 1", p.host_pcr, 1u);
    CheckEq("T17c both: host_stack 1", p.host_stack, 1u);
    CheckEq("T17c both: outside_changed 0", p.outside_changed, 0u);
    CheckEq("T17c both: free_running 0", p.free_running, 0u);
    CheckEq("T17c both: the once line",
            Exact(f->w.lines, "0 [rb] judge host stacks: n=1 4:[0x700D0000,0x700F0000) pcr=0x30020000"), size_t(1));
    CheckEq("T17c both: the key line", Exact(f->w.lines, "0 [rb] judge keys host_pcr i=0: 0x30020"), size_t(1));
    CheckEq("T17c both: the byte line, whole", Exact(f->w.lines, kLine4 + "n=1 beyond_pcr=0 at=010:00>01"), size_t(1));
    CheckEq("T17c both: one byte line", Count(f->w.lines, "judge host pcr bytes"), size_t(1));
    Check("T17c both: the point line's fields", Has(f->w.lines, " host_stack=1 host_pcr=1 outside_fault=0 "));
    f->j->Finish(*f->d);
    Check("T17c both: totals host_stack_skipped=0", Has(f->w.lines, " host_stack_skipped=0 control=- acted=0"));
  }
  // (2) the TLS page before and the page after stay kChanged (R347: the TLS page is not covered)
  {
    auto f = PcrPoint(kPcrOut, {Hs(4, 0x700D0000u, 0x20000, kPcr4)}, {kPcr4 - 1, kPcr4 + 0x1000});
    const PointResult p = Pt(*f, 0);
    CheckEq("T17c TLS + next page: outside_changed 2", p.outside_changed, 2u);
    CheckEq("T17c TLS + next page: host_pcr 0", p.host_pcr, 0u);
    CheckEq("T17c TLS + next page: their keys", Exact(f->w.lines, "0 [rb] judge keys outside i=0: 0x3001F 0x30021"),
            size_t(1));
    CheckEq("T17c TLS + next page: no byte line", Count(f->w.lines, "judge host pcr bytes"), size_t(0));
  }
  // (3) beyond the struct: 0x2D7 is the PCR's last byte, 0x2D8 and 0x300 lie past it on the same page
  {
    auto f = PcrPoint(kPcrOut, {Hs(4, 0x700D0000u, 0x20000, kPcr4)}, {kPcr4 + 0x2D7, kPcr4 + 0x2D8, kPcr4 + 0x300});
    const PointResult p = Pt(*f, 0);
    CheckEq("T17c beyond: host_pcr 1", p.host_pcr, 1u);
    CheckEq("T17c beyond: outside_changed 0", p.outside_changed, 0u);
    CheckEq("T17c beyond: the byte line, beyond_pcr=2",
            Exact(f->w.lines, kLine4 + "n=3 beyond_pcr=2 at=2D7:00>01,2D8:00>01,300:00>01"), size_t(1));
  }
  // (4) a stack left out for each reason keeps its PCR: host_pcr 1, host_stack_skipped 1, the pcr-only once line; a
  // flip on the stack's own page (where it has one) stays outside_changed
  const struct { const char* what; HostStack h; uint32_t stack_flip; } skips[] = {
      {"inverted", Hs(4, 0x700F0000u, 0, kPcr4, true, true), 0},
      {"inverted flag with a range (synthetic)", Hs(4, 0x700D0000u, 0x20000, kPcr4, true, true), 0x700EFF23u},
      {"empty", Hs(4, 0x700D0000u, 0, kPcr4), 0},
      {"read fault", Hs(4, 0x700D0000u, 0x20000, kPcr4, false), 0x700EFF23u},
      {"below the floor", Hs(4, 0x6FFFF000u, 0x2000, kPcr4), 0x70000010u},
      {"above the ceiling", Hs(4, 0x7EFFF000u, 0x2000, kPcr4), 0x7EFFF010u},
  };
  for (const auto& s : skips) {
    const std::string w = std::string("T17c stack ") + s.what;
    Ranges more = kPcrOut;
    std::vector<uint32_t> flips = {kPcr4 + 0x010};
    if (s.stack_flip != 0) {
      more.push_back({s.stack_flip >> 12, (s.stack_flip >> 12) + 1});
      flips.push_back(s.stack_flip);
    }
    auto f = PcrPoint(more, {s.h}, flips);
    const PointResult p = Pt(*f, 0);
    CheckEq(w + ": executed (precondition)", SkipOf(p), std::string("none"));
    CheckEq(w + ": host_pcr 1 (the PCR kept)", p.host_pcr, 1u);
    CheckEq(w + ": host_stack 0", p.host_stack, 0u);
    CheckEq(w + ": outside_changed", p.outside_changed, s.stack_flip != 0 ? 1u : 0u);
    CheckEq(w + ": the once line's pcr-only form",
            Exact(f->w.lines, "0 [rb] judge host stacks: n=1 4:pcr-only pcr=0x30020000"), size_t(1));
    CheckEq(w + ": the byte line", Exact(f->w.lines, kLine4 + "n=1 beyond_pcr=0 at=010:00>01"), size_t(1));
    f->j->Finish(*f->d);
    Check(w + ": totals host_stack_skipped=1", Has(f->w.lines, " host_stack_skipped=1 control=- acted=0"));
  }
  // the bounds exactly, inside: low == 0x70000000, high == 0x7F000000 (kept)
  const struct { const char* what; uint32_t low, flip; } bounds[] = {{"low at the floor", 0x70000000u, 0x70000010u},
                                                                     {"high at the ceiling", 0x7EFFF000u, 0x7EFFF010u}};
  for (const auto& b : bounds) {
    const std::string w = std::string("T17c stack ") + b.what;
    auto f = PcrPoint({{b.flip >> 12, (b.flip >> 12) + 1}}, {Hs(4, b.low, 0x1000, kPcr4)}, {b.flip});
    const PointResult p = Pt(*f, 0);
    CheckEq(w + ": host_stack 1 (kept)", p.host_stack, 1u);
    CheckEq(w + ": outside_changed 0", p.outside_changed, 0u);
    f->j->Finish(*f->d);
    Check(w + ": totals host_stack_skipped=0", Has(f->w.lines, " host_stack_skipped=0 control=- acted=0"));
  }
  // (5) a straddling PCR (synthetic, 0x30020F00): both pages are PCR pages
  {
    auto f = PcrPoint(kPcrOut, {Hs(4, 0x700D0000u, 0x20000, 0x30020F00u)}, {0x30020010u, 0x30021010u});
    const PointResult p = Pt(*f, 0);
    CheckEq("T17c straddle: host_pcr 2", p.host_pcr, 2u);
    CheckEq("T17c straddle: outside_changed 0", p.outside_changed, 0u);
    CheckEq("T17c straddle: the first page's line (before the pcr: beyond)",
            Exact(f->w.lines, "0 [rb] judge host pcr bytes i=0 key=0x30020 thread=4 pcr=0x30020F00 n=1 beyond_pcr=1 "
                              "at=010:00>01"),
            size_t(1));
    CheckEq("T17c straddle: the second page's line (inside the struct)",
            Exact(f->w.lines, "0 [rb] judge host pcr bytes i=0 key=0x30021 thread=4 pcr=0x30020F00 n=1 beyond_pcr=0 "
                              "at=010:00>01"),
            size_t(1));
    CheckEq("T17c straddle: the key line", Exact(f->w.lines, "0 [rb] judge keys host_pcr i=0: 0x30020 0x30021"),
            size_t(1));
  }
  // (6) 65 entries: 64 kept; the 65th's stack AND PCR absent, counted once (not twice) in host_stack_skipped
  {
    std::vector<HostStack> hs;
    hs.push_back(Hs(100, 0x70000000u, 0x1000, kPcr4));
    for (uint32_t i = 1; i < 64; ++i) hs.push_back(Hs(100 + i, 0x70000000u + i * 0x10000u, 0x1000, 0));
    hs.push_back(Hs(164, 0x70400000u, 0x1000, 0x30021000u));
    auto f = PcrPoint({{0x3001Fu, 0x30022u}, {0x70400u, 0x70401u}}, hs, {kPcr4 + 0x010, 0x30021010u, 0x70400010u});
    const PointResult p = Pt(*f, 0);
    CheckEq("T17c cap: 65 entries (precondition)", f->w.hstacks.size(), size_t(65));
    CheckEq("T17c cap: host_pcr 1 (the kept entry's)", p.host_pcr, 1u);
    CheckEq("T17c cap: outside_changed 2 (the 65th's PCR page and stack page)", p.outside_changed, 2u);
    CheckEq("T17c cap: their keys", Exact(f->w.lines, "0 [rb] judge keys outside i=0: 0x30021 0x70400"), size_t(1));
    f->j->Finish(*f->d);
    Check("T17c cap: totals host_stack_skipped=1 (once)", Has(f->w.lines, " host_stack_skipped=1 control=- acted=0"));
  }
  // (7) 16 changed bytes: 16 listed, no ",+"; 20: 16 listed then ",+4"
  for (const uint32_t n : {16u, 20u}) {
    const std::string w = "T17c " + std::to_string(n) + " bytes";
    std::vector<uint32_t> flips;
    std::string at;
    for (uint32_t i = 0; i < n; ++i) {
      flips.push_back(kPcr4 + 0x100 + i);
      if (i < 16) at += (i > 0 ? "," : "") + std::string("1") + "0123456789ABCDEF"[i >> 4] +
                        "0123456789ABCDEF"[i & 15] + ":00>01";
    }
    if (n > 16) at += ",+" + std::to_string(n - 16);
    auto f = PcrPoint(kPcrOut, {Hs(4, 0x700D0000u, 0x20000, kPcr4)}, flips);
    CheckEq(w + ": the byte line", Exact(f->w.lines, kLine4 + "n=" + std::to_string(n) + " beyond_pcr=0 at=" + at),
            size_t(1));
  }
  // (8) the compare mask (the masked-key loop, the second caller of Classify): the PCR page listed with bytes 0-0x7FF
  // masked; a mask byte the game wrote (restored by the load) is outside the compare mask, a non-mask byte flipped
  // inside the load is in it: n=1
  {
    Fixture f(Small(), [](World& w) {
      w.pages[kPcr4 >> 12];
      w.listed.insert(w.listed.begin(), kPcr4 >> 12);
      Mask m{};
      for (size_t i = 0; i < 256; ++i) m[i] = 0xFF;
      w.masks[kPcr4 >> 12] = m;
      w.hstacks = {Hs(4, 0x700D0000u, 0x20000, kPcr4)};
    });
    OnePoint(f, [] {
      GameWrite(kPcr4 + 0x100, 0x77);
      W->on_call = [](const std::string& c) {
        if (c == "drv_drain") Byte(kPcr4 + 0x900) ^= 0x01;
      };
    });
    W->on_call = nullptr;
    const PointResult p = Pt(f, 0);
    CheckEq("T17c mask: executed (precondition)", SkipOf(p), std::string("none"));
    CheckEq("T17c mask: still_differ 0 (the load restored the mask byte: precondition)", p.still_differ, 0u);
    CheckEq("T17c mask: host_pcr 1", p.host_pcr, 1u);
    CheckEq("T17c mask: the byte line lists the compared byte only",
            Exact(f.w.lines, kLine4 + "n=1 beyond_pcr=1 at=900:00>01"), size_t(1));
  }
  // (9) the cap is per RUN: 40 changed PCR pages at point 0, 25 at point 1, 25 at point 2: 64 byte lines, then the cap
  // line once in place of the run's 65th, none after; the counts still count every page
  {
    std::vector<HostStack> hs;
    for (uint32_t i = 0; i < 40; ++i) hs.push_back(Hs(200 + i, 0, 0, 0x30100000u + i * 0x1000u));
    std::vector<uint32_t> flips;
    for (uint32_t i = 0; i < 40; ++i) flips.push_back(0x30100010u + i * 0x1000u);
    auto f = PcrPoint({{0x30100u, 0x30128u}}, hs, flips);
    CheckEq("T17c run cap: point 0 host_pcr 40", Pt(*f, 0).host_pcr, 40u);
    CheckEq("T17c run cap: point 0's 40 byte lines", Count(f->w.lines, "judge host pcr bytes i=0 "), size_t(40));
    W->on_call = [](const std::string& c) {
      if (c != "drv_drain") return;
      for (uint32_t i = 0; i < 25; ++i) Byte(0x30100010u + i * 0x1000u) ^= 0x01;
    };
    f->RunTo(51);  // point 1 (b 32, load at 34) and point 2 (b 48, load at 51)
    W->on_call = nullptr;
    CheckEq("T17c run cap: point 2 executed (precondition)", SkipOf(Pt(*f, 2)), std::string("none"));
    CheckEq("T17c run cap: point 1 host_pcr 25", Pt(*f, 1).host_pcr, 25u);
    CheckEq("T17c run cap: point 2 host_pcr 25", Pt(*f, 2).host_pcr, 25u);
    CheckEq("T17c run cap: point 1's 24 byte lines", Count(f->w.lines, "judge host pcr bytes i=1 "), size_t(24));
    CheckEq("T17c run cap: point 2's none", Count(f->w.lines, "judge host pcr bytes i=2 "), size_t(0));
    CheckEq("T17c run cap: the cap line once", Exact(f->w.lines, "0 [rb] judge host pcr bytes: cap reached"),
            size_t(1));
    std::vector<std::string> pcr_lines;
    for (const std::string& l : f->w.lines) {
      if (l.find("judge host pcr bytes") != std::string::npos) pcr_lines.push_back(l);
    }
    CheckEq("T17c run cap: 65 lines in all (no 66th)", pcr_lines.size(), size_t(65));
    Check("T17c run cap: the 65th is the cap line",
          pcr_lines.size() == 65 && pcr_lines[64] == "0 [rb] judge host pcr bytes: cap reached");
  }
  // (10) control (e) whose first outside key (0x50000) is a PCR page (synthetic PCR 0x50000000): it picks 0x50003
  {
    Fixture f(Ctl('e'), [](World& w) { w.hstacks = {Hs(4, 0x700D0000u, 0x20000, 0x50000000u)}; });
    OnePoint(f);
    const uint8_t o3 = uint8_t(kO3 * 7u);
    CheckEq("T17c (e) PCR page: its line names 0x50003",
            Exact(f.w.lines, "0 [rb] judge control e: key=0x50003 flow=- addr=0x50003000 old=" + Hex2(o3) + " new=" +
                                 Hex2(o3 ^ 0xFFu) + " point=0"),
            size_t(1));
    CheckEq("T17c (e) PCR page: outside_changed 1 (its red)", Pt(f, 0).outside_changed, 1u);
    CheckEq("T17c (e) PCR page: host_pcr 0", Pt(f, 0).host_pcr, 0u);
  }
  // (11) control (d), T17d (R369): the scene-MT page 0x8357B listed (between kL2 and kP1) and a lower key (0x40010,
  // written by Present) differing. The literal, not kSceneMtKey, so each row is its own RED at BASE.
  static constexpr uint32_t kMtPage = 0x8357Bu;  // np_digest.h kSceneMt 0x8357B5C0 >> 12
  CheckEq("T17d (d) kSceneMtKey is the scene-MT page", kSceneMtKey, kMtPage);
  // T17d fix 1 (review M2, R373): the page masked as the real one is, rb_data_owners.inc:79's range on it, bytes
  // [0x3B8, 0xFB0) (the MT's first state word 0x5C0 inside it).
  const auto scene_mt = [](World& w) {
    w.pages[kMtPage];
    w.listed = {kL1, kL3, kU, kL2, kMtPage, kP1, kP2, kP3};
    Mask m{};
    for (size_t i = 0x3B8 / 8; i < 0xFB0 / 8; ++i) m[i] = 0xFF;
    w.masks[kMtPage] = m;
  };
  const std::string d_head = "0 [rb] judge control d: key=";
  {
    Fixture f(Ctl('d'), scene_mt);
    OnePoint(f, [] { GameWrite(0x8357B5C0u, 0x5A); });  // the MT's first state word
    const PointResult p = Pt(f, 0);
    CheckEq("T17d (d) scene_mt: executed (precondition)", SkipOf(p), std::string("none"));
    Check("T17d (d) scene_mt: the lower key 0x40010 differs too (precondition)", p.present_differ >= 2);
    CheckEq("T17d (d) scene_mt: its line",
            Exact(f.w.lines, d_head + "0x8357B flow=- addr=0x8357B000 old=- new=- point=0 rule=scene_mt"), size_t(1));
    CheckEq("T17d (d) scene_mt: putback_bad 1", p.putback_bad, 1u);
    CheckEq("T17d (d) scene_mt: its key", Exact(f.w.lines, "0 [rb] judge keys putback i=0: 0x8357B"), size_t(1));
  }
  {
    Fixture f(Ctl('d'), scene_mt);
    OnePoint(f);
    CheckEq("T17d (d) scene_mt equal: the first rule, scene_mt=equal",
            Exact(f.w.lines, d_head + "0x40010 flow=- addr=0x40010000 old=- new=- point=0 rule=first scene_mt=equal"),
            size_t(1));
    CheckEq("T17d (d) scene_mt equal: putback_bad 1", Pt(f, 0).putback_bad, 1u);
  }
  {
    Fixture f(Ctl('d'), scene_mt);
    OnePoint(f, [] {
      GameWrite(0x8357B5C0u, 0x5A);
      W->pages[kMtPage].committed = false;  // committed at F, not at the load cut: both == 0
    });
    const PointResult p = Pt(f, 0);
    CheckEq("T17d (d) scene_mt uncommitted: executed (precondition)", SkipOf(p), std::string("none"));
    CheckEq("T17d (d) scene_mt uncommitted: commit_changed 1 (precondition)", p.commit_changed, 1u);
    CheckEq("T17d (d) scene_mt uncommitted: the first rule, scene_mt=uncommitted",
            Exact(f.w.lines,
                  d_head + "0x40010 flow=- addr=0x40010000 old=- new=- point=0 rule=first scene_mt=uncommitted"),
            size_t(1));
  }
  {  // T17d fix 1 (review M1, R373): listed but uncommitted at F and at the load (kU's shape), no write: both == 0 AND
     // the hashes both 0, the one input where the reason precedence decides (uncommitted is tested before equal). A
     // guard of correct code: BASE passes it; its RED is the precedence-swap mutant's FAIL line (scene_mt=equal).
    Fixture f(Ctl('d'), [&scene_mt](World& w) {
      scene_mt(w);
      w.pages[kMtPage].committed = false;
    });
    OnePoint(f);
    const PointResult p = Pt(f, 0);
    CheckEq("T17d (d) scene_mt uncommitted at F: executed (precondition)", SkipOf(p), std::string("none"));
    CheckEq("T17d (d) scene_mt uncommitted at F: listed_uncommitted 2, kU and 0x8357B (precondition)",
            p.listed_uncommitted, 2u);
    CheckEq("T17d (d) scene_mt uncommitted at F: commit_changed 0 (precondition)", p.commit_changed, 0u);
    CheckEq("T17d (d) scene_mt uncommitted at F: the first rule, scene_mt=uncommitted (not equal)",
            Exact(f.w.lines,
                  d_head + "0x40010 flow=- addr=0x40010000 old=- new=- point=0 rule=first scene_mt=uncommitted"),
            size_t(1));
  }
  {  // T17d fix 1 (review M2, R373): the page's only write lies outside its mask (byte 0x100 < 0x3B8): the masked
     // hashes are equal, so scene_mt=equal and the lower key is the target. A guard of correct code (the code is
     // unchanged and passes it); its RED is the mask-ignored mutant's FAIL lines (rule=scene_mt, key 0x8357B).
    Fixture f(Ctl('d'), scene_mt);
    uint8_t wrote = 0;
    OnePoint(f, [&wrote] {
      GameWrite(0x8357B100u, 0x5A);
      wrote = W->pages[kMtPage].b[0x100];
    });
    const PointResult p = Pt(f, 0);
    CheckEq("T17d (d) scene_mt write outside the mask: executed (precondition)", SkipOf(p), std::string("none"));
    CheckEq("T17d (d) scene_mt write outside the mask: the byte written (precondition)", int(wrote), 0x5A);
    CheckEq("T17d (d) scene_mt write outside the mask: the first rule, scene_mt=equal",
            Exact(f.w.lines, d_head + "0x40010 flow=- addr=0x40010000 old=- new=- point=0 rule=first scene_mt=equal"),
            size_t(1));
    CheckEq("T17d (d) scene_mt write outside the mask: its key 0x40010",
            Exact(f.w.lines, "0 [rb] judge keys putback i=0: 0x40010"), size_t(1));
  }
  {  // T17d: T17c's fighter page 0x83033 listed and differing, 0x8357B unlisted: it earns no preference any more,
     // the first differing key (0x40010) is the target.
    Fixture f(Ctl('d'), [](World& w) {
      w.pages[0x83033u];
      w.listed = {kL1, kL3, kU, 0x83033u, kL2, kP1, kP2, kP3};
    });
    OnePoint(f, [] { GameWrite(0x83033B40u, 0x5A); });
    const PointResult p = Pt(f, 0);
    Check("T17d (d) old fighter page: 0x83033 and 0x40010 both differ (precondition)", p.present_differ >= 2);
    CheckEq("T17d (d) old fighter page: the first rule, scene_mt=unlisted",
            Exact(f.w.lines, d_head + "0x40010 flow=- addr=0x40010000 old=- new=- point=0 rule=first scene_mt=unlisted"),
            size_t(1));
    CheckEq("T17d (d) old fighter page: putback_bad 1", p.putback_bad, 1u);
    CheckEq("T17d (d) old fighter page: its key 0x40010", Exact(f.w.lines, "0 [rb] judge keys putback i=0: 0x40010"),
            size_t(1));
  }
}

// ---- T18-0 (ledger R397-R399): a close after a kOk load puts the state back -----------------------------------------
// The fixture's state is the present's (Take after Present, before the load cut): pages, flows, nv sets, context.
void SamePresent(const std::string& w, Fixture& f, const Snap& s) {
  const Snap now = Take(f);
  Check(w + ": the pages are the present's", now.pages == s.pages);
  Check(w + ": the flows (stacks and six fields) are the present's", now.stacks == s.stacks && now.fields == s.fields);
  Check(w + ": the nv sets are the present's", now.nv == s.nv);
  CheckEq(w + ": the context is the present's (ctx b[3])", int(now.ctx[3]), int(s.ctx[3]));
  Check(w + ": the whole context is the present's", now.ctx == s.ctx);
}
void NoPointNoRetire(const std::string& w, Fixture& f) {
  CheckEq(w + ": no point", NPoints(f), size_t(0));
  Check(w + ": no point line", !Has(f.w.lines, "judge point"));
  CheckEq(w + ": no retire", f.d->Totals().retired_by_test.load(), uint64_t(0));
}
// T17w review J1 (J's probe, folded in): a close DURING step 13 (inside put_back_flows, after the pages are back):
// Driver::PutBackCtx no longer refuses on closing, and step 15's refused retire takes the close route's tail.
void TestJ1Close13() {
  Group("T18-0 J1: closing during step 13 (after the pages, before the context)");
  Fixture f;
  f.RunTo(16);
  const uint8_t f_ctx3 = f.ctx.b[3];
  f.Present();
  const uint8_t now_ctx3 = f.ctx.b[3];
  Check("J1 13: the present's ctx byte differs from F's (precondition)", f_ctx3 != now_ctx3);
  ArmClose("put_back_flows", 1);
  f.Cut();
  W->on_call = nullptr;
  Check("J1 13: closing landed in step 13 (precondition)", f.d->Closing());
  CheckEq("J1 13: stopped closing after load, once (exact line)", Exact(f.w.lines, kStopAfterLoad), size_t(1));
  NoPointNoRetire("J1 13", f);
  CheckEq("J1 13: the pages are the present's (kL1+5 = 0xA1)", Byte((kL1 << 12) + 5), uint8_t(0xA1));
  CheckEq("J1 13: the context is the PRESENT's after a finished put-back", f.ctx.b[3], now_ctx3);
}
// T17w review J2 (J's probe, folded in): a close inside W4's three short loops over keys_f_ (step 8 present, step 12
// still, step 12 masked), with 300 extra committed AND listed keys (indices 3..302, past kClosePeriod = 256).
void J2Keys(World& w, bool masked) {
  Mask m{};
  for (size_t i = 0; i < 256; ++i) m[i] = 0xFF;
  for (uint32_t k = 0; k < 300; ++k) {
    Page& p = w.pages[0x60000u + k];
    p.committed = true;
    for (size_t i = 0; i < 4096; ++i) p.b[i] = uint8_t((k * 13u + i) & 0xFF);
    w.listed.push_back(0x60000u + k);
    if (masked) w.masks[0x60000u + k] = m;
  }
  std::sort(w.listed.begin(), w.listed.end());
}
// Arms d.Close() at the nth call named `name` after the first call named `after` ("" = from now); at the close the
// page_ptr key set and per-key counts are cleared, so they then hold what page_ptr was asked for after the close.
void J2Arm(const std::string& after, const std::string& name, int nth, std::shared_ptr<bool> closed) {
  auto seen = std::make_shared<bool>(after.empty());
  auto n = std::make_shared<int>(0);
  W->on_call = [after, name, nth, closed, seen, n](const std::string& c) {
    if (!*seen) {
      if (c == after) *seen = true;
      return;
    }
    if (*closed || c != name) return;
    if (++*n == nth) {
      D->Close();
      *closed = true;
      W->page_ptr_keys.clear();
      W->page_ptr_count.clear();
    }
  };
}
void TestJ2() {
  Group("T18-0 J2: closing inside the three short keys_f_ loops (>= 257 committed listed keys)");
  struct Case {
    const char* what;
    bool masked;
    const char* after;
    const char* name;
    int nth;
    bool after_load;
  };
  const Case cases[] = {
      {"step 8 present", false, "jdrain", "page_ptr", 10, false},
      {"step 12 still", false, "load", "page_ptr", 10, true},
      {"step 12 masked", true, "load", "guarded", 1, true},
  };
  for (const Case& c : cases) {
    const std::string w = std::string("J2 ") + c.what;
    const bool masked = c.masked;
    Fixture f(Small(), [masked](World& wd) { J2Keys(wd, masked); });
    const auto last = std::find(W->listed.begin(), W->listed.end(), 0x6012Bu);
    Check(w + ": the last extra key sits past index 256 (precondition)",
          last != W->listed.end() && size_t(last - W->listed.begin()) > 256);
    f.RunTo(16);
    f.Present();
    auto closed = std::make_shared<bool>(false);
    J2Arm(c.after, c.name, c.nth, closed);
    f.Cut();
    W->on_call = nullptr;
    Check(w + ": the close landed (precondition)", *closed);
    CheckEq(w + ": the stop line once, exact", Exact(f.w.lines, c.after_load ? kStopAfterLoad : kStopClosing),
            size_t(1));
    NoPointNoRetire(w, f);
    const auto it = f.w.page_ptr_count.find(0x6012Bu);
    const int reads = it == f.w.page_ptr_count.end() ? 0 : it->second;
    if (c.after_load) {
      // R398 (7): read exactly twice after the close, by step 13's put-back and step 14's re-hash (a compare loop that
      // ran on past 256 would make it 3; a close that skipped the put-back, 0).
      CheckEq(w + ": the last extra key (index > 256) read exactly twice after the close", reads, 2);
      CheckEq(w + ": the put-back ran: kL1+5 holds the present's byte", Byte((kL1 << 12) + 5), uint8_t(0xA1));
    } else {
      CheckEq(w + ": the last extra key (index > 256) never read after the close (within 256 pages)", reads, 0);
      CheckEq(w + ": nothing loaded: kL1+5 holds the present's byte", Byte((kL1 << 12) + 5), uint8_t(0xA1));
    }
  }
}
// R398 (1)-(3), (8), R399 B1: the close route's rows.
void TestCloseAfterLoad() {
  Group("T18-0: one close route after a kOk load (R398, R399)");
  const std::string s1to8 = Cat({kHead, kS3, kS4, kS5, kS6, kS7, kS8});
  {  // (i) a close at the step 11 head (the close inside LoadFrame's last call), no fiber event
    Fixture f;
    f.RunTo(16);
    f.Present();
    const Snap s = Take(f);
    ArmClose("write_ctx", 1);
    const size_t at = Mark();
    f.Cut();
    W->on_call = nullptr;
    CheckEq("(i) step 11 head: calls (fiber check, no compares, steps 13-14, the stop's undo)", Joined(at),
            Cat({s1to8, kS10, kS11, kS13, kS14, "miss_drop skip_stack"}));
    CheckEq("(i) step 11 head: stopped closing after load (exact line)", Exact(f.w.lines, kStopAfterLoad), size_t(1));
    NoPointNoRetire("(i) step 11 head", f);
    SamePresent("(i) step 11 head", f, s);
  }
  {  // (ii) a fiber event inside the load AND a close at step 11: the fiber stop (FAIL), no put-back (R398 (2))
    Fixture f;
    f.RunTo(16);
    const uint8_t f_byte = Byte((kL1 << 12) + 5);
    f.Present();
    W->on_call = [](const std::string& c) {
      if (c == "load_fibers") W->stats.flows += 1;
      if (c == "write_ctx" && !D->Closing()) D->Close();
    };
    const size_t at = Mark();
    f.Cut();
    W->on_call = nullptr;
    CheckEq("(ii) fiber event + close: calls end at the fiber check", Joined(at),
            Cat({s1to8, kS10, kS11, "miss_drop skip_stack"}));
    CheckEq("(ii) fiber event + close: stopped fiber event inside a load (exact line)",
            Exact(f.w.lines, "2 [rb] judge stopped: fiber event inside a load"), size_t(1));
    CheckEq("(ii) fiber event + close: no put-back (kL1+5 holds F's byte)", Byte((kL1 << 12) + 5), f_byte);
  }
  {  // (iii) control (d) on, a close inside step 12: (d) does not act on the route, every key put back
    Fixture f(Ctl('d'));
    f.RunTo(16);
    f.Present();
    const Snap s = Take(f);
    ArmClose("host_table", 2);
    f.Cut();
    W->on_call = nullptr;
    CheckEq("(iii) (d) + close: stopped closing after load (putback_bad 0; exact line)",
            Exact(f.w.lines, kStopAfterLoad), size_t(1));
    CheckEq("(iii) (d) + close: no control d line naming a key", Count(f.w.lines, "judge control d: key="), size_t(0));
    SamePresent("(iii) (d) + close", f, s);
    f.j->Finish(*f.d);
    CheckEq("(iii) (d) + close: Finish's control d: none, once (exact)",
            Exact(f.w.lines, "0 [rb] judge control d: none"), size_t(1));
  }
  {  // (iv) a put-back failure on the route (put_back_flows refuses): a non-closing stop
    Fixture f;
    f.RunTo(16);
    f.Present();
    W->put_back_ok = false;
    ArmClose("host_table", 2);
    f.Cut();
    W->on_call = nullptr;
    CheckEq("(iv) route put-back bad: stopped put-back bad after close (exact line)", Exact(f.w.lines, kStopPbBad),
            size_t(1));
    CheckEq("(iv) route put-back bad: no closing after load line", Exact(f.w.lines, kStopAfterLoad), size_t(0));
    NoPointNoRetire("(iv) route put-back bad", f);
  }
  {  // (v) step 15: a close at step 14's last op (its 7th mask: the 14th of the load cut): the retire refuses
    Fixture f;
    f.RunTo(16);
    f.Present();
    const Snap s = Take(f);
    ArmClose("mask", 14);
    const size_t at = Mark();
    f.Cut();
    W->on_call = nullptr;
    Check("(v) step 15: the close landed (precondition)", f.d->Closing());
    CheckEq("(v) step 15: calls (whole steps 1-14, the stop's undo)", Joined(at),
            Cat({s1to8, kS10, kS11, kS12, kS13, kS14, "miss_drop skip_stack"}));
    CheckEq("(v) step 15: stopped closing after load (exact line)", Exact(f.w.lines, kStopAfterLoad), size_t(1));
    NoPointNoRetire("(v) step 15", f);
    SamePresent("(v) step 15", f, s);
  }
  {  // (vi) noload (R398 (8)): (c) acts at step 9, a close at its skip_stack: the step 13 head stops "closing"
    Fixture f(Ctl('c', true));
    f.RunTo(16);
    f.Present();
    ArmClose("skip_stack", 1);
    const size_t at = Mark();
    f.Cut();
    W->on_call = nullptr;
    const std::string log = Joined(at);
    Check("(vi) noload close: (c) acted (precondition)", Has(f.w.lines, "judge control c: key=- flow=500"));
    CheckEq("(vi) noload close: stopped closing (exact line)", Exact(f.w.lines, kStopClosing), size_t(1));
    Check("(vi) noload close: no step 13 put-back calls", log.find("put_back_flows") == std::string::npos &&
                                                              log.find("write_ctx") == std::string::npos);
    NoPointNoRetire("(vi) noload close", f);
  }
  {  // (vi-b) noload, a close at step 14's last op: step 15's refused retire stops "closing" (no load ran, R398 (8))
    Fixture f(Ctl('c', true));
    f.RunTo(16);
    f.Present();
    ArmClose("mask", 14);
    f.Cut();
    W->on_call = nullptr;
    Check("(vi-b) noload step 15: the close landed (precondition)", f.d->Closing());
    CheckEq("(vi-b) noload step 15: stopped closing (exact line)", Exact(f.w.lines, kStopClosing), size_t(1));
    NoPointNoRetire("(vi-b) noload step 15", f);
  }
  {  // (vii) R399 B1: put_back_flows refuses AND the close lands inside it: step 15's tail reads the bad put-back
    Fixture f;
    f.RunTo(16);
    f.Present();
    W->put_back_ok = false;
    ArmClose("put_back_flows", 1);
    f.Cut();
    W->on_call = nullptr;
    CheckEq("(vii) step 15 put-back bad: stopped put-back bad after close (exact line)", Exact(f.w.lines, kStopPbBad),
            size_t(1));
    CheckEq("(vii) step 15 put-back bad: no closing after load line", Exact(f.w.lines, kStopAfterLoad), size_t(0));
    NoPointNoRetire("(vii) step 15 put-back bad", f);
  }
  {  // (viii) R401 m1 (review probe P1), a GUARD on today's behaviour (passes at BASE cc5a405): control (d) acts at
     // step 13's head, then a close inside put_back_flows: (d)'s deliberate skip counts in putback_bad, so step 15's
     // tail stops "put-back bad after close", never "closing after load"; a (d) control run that ends so is re-run
    Fixture f(Ctl('d'));
    f.RunTo(16);
    f.Present();
    ArmClose("put_back_flows", 1);
    f.Cut();
    W->on_call = nullptr;
    Check("(viii) (d) acted + close in 13: the close landed (precondition)", f.d->Closing());
    CheckEq("(viii) (d) acted + close in 13: stopped put-back bad after close (exact line)",
            Exact(f.w.lines, kStopPbBad), size_t(1));
    CheckEq("(viii) (d) acted + close in 13: no closing after load line", Exact(f.w.lines, kStopAfterLoad), size_t(0));
    CheckEq("(viii) (d) acted + close in 13: one control d line naming a key",
            Count(f.w.lines, "judge control d: key="), size_t(1));
    NoPointNoRetire("(viii) (d) acted + close in 13", f);
  }
}

int main() {
  TestJ1Close13();
  TestJ2();
  TestCloseAfterLoad();
  TestCreate();
  TestClean();
  TestNoKeys();
  TestSchedule();
  TestOrder();
  TestCounts();
  TestPutBack();
  TestNoload();
  TestBuffers();
  TestFinish();
  TestControls();
  TestLeftRows();
  TestFix1();
  TestDump();
  TestT17b();
  TestT17c();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
