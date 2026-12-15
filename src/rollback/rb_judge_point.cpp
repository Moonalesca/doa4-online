// The rollback exe's load judge, point procedure: see rb_judge_point.h (plan T16; T16d brief Z21-Z30 with its S5
// check's BLK-1 to BLK-6 and m1-m23; ledger R292, R293).
//
// What LoadFrame writes (t16-recon-a.md A1, W1-W14) and how the point gives each back (m19):
//   W1  listed pages (Load)                   put back by step 13 (the present pages, mask bytes only for a masked key)
//   W2  the watched set                       not restorable: equal to F's by step 4; re-read at step 14 (putback_bad)
//   W3  the keys' masks                       not restorable: equal by step 4; re-read with the set at step 14
//   W4  the log's frames above F dropped      not restorable: the SDK log state; RetireForTest's Stop + Start (step 15)
//   W5  the reopened frame F                  not restorable: the same retire
//   W6  the frames' detector counts           not restorable: the same retire (det is read at step 3, BLK-1)
//   W7  the GPU's view of physical pages      put back by step 13: InvalidateGpu once per run of physical keys (Z15)
//   W8  the flows' stacks and six fields      put back by step 13 (PutBackFlows: [min(rsp_F, rsp_now), base), BLK-2)
//   W9  flows freed since F taken back        not restorable: excluded by Z5 (step 6), asserted at step 11 (RZ-1)
//   W10 flows made since F reset              not restorable: excluded by Z5 (step 6), asserted at step 11 (reset)
//       (and rb_fiber's serial counter g_serial: the same two rules)
//   W11 the fiber records                     put back by step 13 (each record's present bytes through page_ptr)
//   W12 the nv sets of the nv_restore rows    put back by step 13 (write_nv with the present copy)
//   W13 the caller's context (with MXCSR)     put back by step 13 (Driver::PutBackCtx, the glue's write_ctx)
//   W14 the driver's ring and open frame      not restorable: the retire (step 15) empties the ring
//   LoadFrame's counters (loads ok, nv_restored, the "[rb] load F ok" timing line): counted, never rewound.
//
// Hashes: XXH3-64 (rex/hash.h, seed 0); pages through PageHash (rb_judge.h). Physical keys are 0xA0000 + n, so key << 12
// is the guest address 0xA0000000 + n * 4096 (recon B1): the allowed ranges are guest addresses (the uptime word in the
// kernel's system heap, the vblank count in the image), and no allowed range is physical.
#include "rb_judge_point.h"

#ifndef XXH_INLINE_ALL
#define XXH_INLINE_ALL
#endif
#include <xxhash.h>

#include <algorithm>
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace doa4::rb::judge {

namespace {

constexpr size_t kPage = kJudgePageBytes;
constexpr uint32_t kPhysicalFirstKey = 0xA0000u;
constexpr size_t kMaskBytes = 512;

bool Covered(const uint8_t* mask512, size_t i) { return ((mask512[i >> 3] >> (i & 7)) & 1) != 0; }
void Clear(uint8_t* mask512, size_t i) { mask512[i >> 3] = uint8_t(mask512[i >> 3] & ~(1u << (i & 7))); }

}  // namespace

// T18c (ledger R408): Hash, StackHash, LiveFlow and CollectFlow are declared in rb_judge_point.h for rung 2's report
// (rb_rung2_glue.cpp hashes what Sample hashes); bodies unchanged.
uint64_t Hash(const void* p, size_t n) { return n == 0 ? 0 : XXH3_64bits(p, n); }
uint64_t StackHash(uintptr_t rsp, uintptr_t top) {
  if (rsp == 0 || rsp >= top) return 0;
  return Hash(reinterpret_cast<const void*>(rsp), top - rsp);
}

namespace {

void Put(std::vector<uint8_t>& v, uint64_t x, int bytes) {
  for (int s = 0; s < bytes; ++s) v.push_back(uint8_t(x >> (8 * s)));
}

std::string KeyList(const std::vector<uint32_t>& keys, char sep) {
  std::string s;
  char t[16];
  for (size_t i = 0; i < keys.size() && i < kJudgeKeysShown; ++i) {
    std::snprintf(t, sizeof t, "0x%05X", keys[i]);
    if (i > 0) s += sep;
    s += t;
  }
  return s;
}

}  // namespace

// ForEachSavedFlow's callback (LiveFlow: rb_judge_point.h, T18c).
void CollectFlow(const FlowStack& f, void* ctx) {
  static_cast<std::vector<LiveFlow>*>(ctx)->push_back(LiveFlow{&f, f.serial, f.rsp,
                                                               f.owner.load(std::memory_order_relaxed), f.user_flag,
                                                               f.entry, f.arg, f.base});
}

namespace {

// W4 (T16 fix 1, the S5 check's B2): the long read loops of steps 8 and 12 test for a close before page i when i > 0
// and i % 256 == 0 (a fixed period, so a call log can be pinned), so a close is seen within 256 pages. Step 8's (before
// the load) abandons the point as a step boundary does (stopped "closing", no point line, no retire). T18-0 (ledger
// R397 J-F2, R398 (1)): step 12's, like every close test after a kOk load, takes the close route instead: the compares
// left are skipped, steps 13-14 put the present back and re-hash it, then the stop is "closing after load" (putback_bad
// 0) or "put-back bad after close"; no point line, no retire (see step 13's head).
constexpr size_t kClosePeriod = 256;
bool EveryPeriod(size_t i) { return i > 0 && i % kClosePeriod == 0; }

bool AllOps(const JudgeOps& o) {
  return o.listed_keys && o.listed_mask && o.page_ptr && o.committed_keys && o.commit_run && o.guarded_copy &&
         o.copy_nv && o.write_nv && o.drain_gpu && o.invalidate_gpu && o.free_running && o.set_miss_drop &&
         o.detector_count && o.for_each_saved_flow && o.copy_flows && o.put_back_flows && o.set_skip_stack &&
         o.fiber_stats && o.fiber_event_sums && o.host_fiber_table && o.host_stacks && o.alloc && o.now_us && o.log;
}

// T17b: whether [lo, hi) meets any of the ranges (64-bit ends).
bool Meets(uint64_t lo, uint64_t hi, const Range* r, size_t n) {
  for (size_t i = 0; i < n; ++i) {
    if (r[i].address < hi && uint64_t{r[i].address} + r[i].bytes > lo) return true;
  }
  return false;
}

}  // namespace

PointJudge::PointJudge(const JudgeOps& ops, const JudgeConfig& config, std::vector<Range> allowed)
    : ops_(ops), config_(config), allowed_(std::move(allowed)), schedule_(config.every, config.kmax) {}

PointJudge* PointJudge::Create(const JudgeOps& ops, const JudgeConfig& config, bool load_smoke, std::string* why) {
  auto refuse = [why](const char* w) -> PointJudge* {
    if (why != nullptr) *why = w;
    return nullptr;
  };
  if (load_smoke) return refuse("load smoke on");
  if (!AllOps(ops)) return refuse("ops incomplete");
  rex::savestate::FreeRunningRange r[rex::savestate::kFreeRunningMax] = {};
  const size_t n = ops.free_running(r, rex::savestate::kFreeRunningMax);
  if (n != 1 || r[0].name == nullptr || std::strcmp(r[0].name, "KeTimeStampBundle uptime") != 0 || r[0].bytes != 4) {
    return refuse("free-running list");
  }
  return new PointJudge(ops, config, {Range{r[0].address, r[0].bytes}, Range{kVblankCount, 4}});
}

std::vector<Range> PointJudge::Allowed() const {
  std::vector<Range> a = allowed_;
  if (record_found_) a.push_back(record_);
  return a;
}

// T17b: one guarded read per page the word touches (a word may cross a 4 KB page).
bool PointJudge::ReadBe32(uint32_t address, uint32_t* out) {
  uint8_t b[4] = {};
  size_t done = 0;
  while (done < 4) {
    const uint32_t a = uint32_t(address + done);
    const size_t off = a & 0xFFFu;
    const size_t chunk = std::min(kPage - off, size_t{4} - done);
    const uint8_t* p = ops_.page_ptr(a >> 12);
    if (p == nullptr || !ops_.guarded_copy(b + done, p + off, chunk)) return false;
    done += chunk;
  }
  *out = (uint32_t{b[0]} << 24) | (uint32_t{b[1]} << 16) | (uint32_t{b[2]} << 8) | uint32_t{b[3]};
  return true;
}

// T17b (R329): the device at kD3dDevicePtr, the record accepted only when the device is not 0 and its callback word
// (device + 15596) is the D3D vblank callback 0x82766400.
bool PointJudge::LocateRecord(uint32_t* device, uint32_t* callback, bool* read_ok) {
  *device = 0;
  *callback = 0;
  *read_ok = true;
  if (!ReadBe32(kD3dDevicePtr, device)) {
    *device = 0;
    *read_ok = false;
    return false;
  }
  if (*device == 0) return false;
  if (!ReadBe32(*device + kVblankCallbackOffset, callback)) {
    *callback = 0;
    *read_ok = false;
    return false;
  }
  return *callback == kVblankCallback;
}

// T17b fix 1 (M-7): read=fault tells an unreadable word from one read as 00000000.
void PointJudge::NoRecord(uint32_t device, uint32_t callback, bool read_ok) {
  Log(2, "[rb] judge: no vblank record device=%08X callback=%08X read=%s", device, callback,
      read_ok ? "ok" : "fault");
  Stop(kNoVblankRecordStop);
}

// T17b (R332): read at each executed point's step 8, before the outside copy; the list holds for that point's
// compares. Entries past kHostStacksMax are left out and counted with the op's own skipped count: the run's
// host_stack_skipped is summed over these walks (one per executed point), not per thread (T17b fix 1, M-3). The once
// line's n= is the op's count of entries (one per host-only thread with a PCR, M-4), the ones past the cap included;
// it lists the kept ones only.
// T17c (R347, S5 M3/M4): the op's entries are raw. A kept entry's stack is kept iff read_ok, not inverted, low < high,
// low >= kHostStackFloor and high <= kHostStackCeiling, else host_stack_skipped += 1; its PCR counts whenever the
// entry exists (pcr != 0), even when its stack is skipped: every 4 KB page [pcr, pcr + kPcrBytes) meets, whole. An
// entry past the cap loses its stack AND its PCR and is counted once (n - kept). The once line adds " pcr=0x%08X" to
// a listed thread with a PCR and lists a stack-skipped thread with a PCR as "<id>:pcr-only pcr=0x%08X".
void PointJudge::ReadHostStacks() {
  HostStack buf[kHostStacksMax];
  uint32_t skipped = 0;
  const size_t n = ops_.host_stacks(buf, kHostStacksMax, &skipped);
  const size_t kept = std::min(n, kHostStacksMax);
  host_stacks_.clear();
  host_pcrs_.clear();
  host_pcr_ranges_.clear();
  bool stack_ok[kHostStacksMax] = {};
  uint64_t bad_stacks = 0;
  for (size_t i = 0; i < kept; ++i) {
    const HostStack& h = buf[i];
    const uint64_t low = h.range.address, high = low + h.range.bytes;
    stack_ok[i] = h.read_ok && !h.inverted && low < high && low >= kHostStackFloor && high <= kHostStackCeiling;
    if (stack_ok[i]) {
      host_stacks_.push_back(h.range);
    } else {
      ++bad_stacks;
    }
    if (h.pcr == 0) continue;
    const uint64_t first = h.pcr >> 12, last = std::min<uint64_t>((uint64_t{h.pcr} + kPcrBytes - 1) >> 12, 0xFFFFF);
    for (uint64_t pg = first; pg <= last; ++pg) {
      const Range page{uint32_t(pg << 12), uint32_t(kPage)};
      host_pcrs_.push_back(HostPcrPage{h.thread_id, h.pcr, page});
      host_pcr_ranges_.push_back(page);
    }
  }
  host_stack_skipped_ += skipped + bad_stacks + (n - kept);
  if (stacks_logged_) return;
  stacks_logged_ = true;
  std::string line = "[rb] judge host stacks: n=" + std::to_string(n);
  char t[64];
  for (size_t i = 0; i < kept; ++i) {
    if (stack_ok[i]) {
      std::snprintf(t, sizeof t, " %u:[0x%08X,0x%08X)", buf[i].thread_id, buf[i].range.address,
                    uint32_t(uint64_t{buf[i].range.address} + buf[i].range.bytes));
      line += t;
      if (buf[i].pcr == 0) continue;
      std::snprintf(t, sizeof t, " pcr=0x%08X", buf[i].pcr);
      line += t;
    } else if (buf[i].pcr != 0) {
      std::snprintf(t, sizeof t, " %u:pcr-only pcr=0x%08X", buf[i].thread_id, buf[i].pcr);
      line += t;
    }
  }
  ops_.log(0, line.c_str());
}

// T17c (R347): the bytes of the page `key` that made it kHostPcr (the same before, after and compare mask Classify
// passed to ClassifyPage; no new read of guest memory), in address order: "[rb] judge host pcr bytes i= key=0x%05X
// thread= pcr=0x%08X n=<changed> beyond_pcr=<changed outside [pcr, pcr + kPcrBytes)> at=<off>:<old>><new>,..." with
// the first kPcrBytesShown listed, then ",+<rest>" when more. The page's first host_pcrs_ entry names the thread. At
// most kPcrByteLinesMax lines a run, then "[rb] judge host pcr bytes: cap reached" once, then none. beyond_pcr = 0 does
// not rule out a reused page: a new allocation's writes inside its first kPcrBytes bytes count in n only.
void PointJudge::PcrBytes(uint32_t key, const uint8_t* before, const uint8_t* after, const uint8_t* mask512,
                          uint32_t index) {
  if (pcr_cap_logged_) return;
  if (pcr_byte_lines_ >= kPcrByteLinesMax) {
    pcr_cap_logged_ = true;
    Log(0, "[rb] judge host pcr bytes: cap reached");
    return;
  }
  ++pcr_byte_lines_;
  const uint32_t page = key << 12;
  uint32_t thread = 0, pcr = 0;
  for (const HostPcrPage& h : host_pcrs_) {
    if (h.page.address != page) continue;
    thread = h.thread_id;
    pcr = h.pcr;
    break;
  }
  uint32_t n = 0, beyond = 0;
  std::string at;
  char t[24];
  for (size_t i = 0; i < kPage; ++i) {
    if (mask512 != nullptr && !Covered(mask512, i)) continue;
    if (before[i] == after[i]) continue;
    const uint64_t a = uint64_t{page} + i;
    if (a < pcr || a >= uint64_t{pcr} + kPcrBytes) ++beyond;
    if (n < kPcrBytesShown) {
      std::snprintf(t, sizeof t, "%s%03X:%02X>%02X", n > 0 ? "," : "", unsigned(i), unsigned(before[i]),
                    unsigned(after[i]));
      at += t;
    }
    ++n;
  }
  if (n > kPcrBytesShown) at += ",+" + std::to_string(n - kPcrBytesShown);
  Log(0, "[rb] judge host pcr bytes i=%u key=0x%05X thread=%u pcr=0x%08X n=%u beyond_pcr=%u at=%s", index, key, thread,
      pcr, n, beyond, at.c_str());
}

void PointJudge::Log(int level, const char* fmt, ...) {
  char text[2048];
  va_list args;
  va_start(args, fmt);
  std::vsnprintf(text, sizeof text, fmt, args);
  va_end(args);
  ops_.log(level, text);
}

// Z30: once; the judge then does nothing more at a cut (the waiting point is abandoned: no point line, no retire).
void PointJudge::Stop(const char* why) {
  if (stopped_) return;
  UndoControls(true);  // BLK-3: before the stopped line, on every stop path
  stopped_ = true;
  stop_reason_ = why;  // W1 (T16 fix 1): Finish's verdict fails on any stop but closing and closing after load
  active_ = false;
  Log(2, "[rb] judge stopped: %s", why);
}

// Z14: Closing() or Dead() before a step: the point is abandoned (stopped "closing", Z23 step 1).
bool PointJudge::Ending(const Driver& d) {
  if (!d.Closing() && !d.Dead()) return false;
  Stop("closing");
  return true;
}

// T18-0 (ledger R398 (1), R399 m6): after a kOk load. Ending() is not called to test, as it stops as a side effect.
bool PointJudge::LoadedClose(const Driver& d, bool* route) {
  if (d.Dead()) return Ending(d);  // as today: stopped "closing", the caller returns
  if (d.Closing()) *route = true;  // the caller leaves the compares for step 13
  return false;
}

// T18-0 (R398 (1), R399 B1): steps 13-14 ran after the close; a non-zero putback_bad (pb_failed in it) is a FAIL stop.
void PointJudge::CloseTail(const PointResult& r) {
  Stop(r.putback_bad == 0 ? kClosingAfterLoadStop : "put-back bad after close");
}

// The point line (PointLine exactly, then site6_keys when non-empty) and the key lines (Z30).
void PointJudge::Record(PointResult r, bool timed) {
  // BLK-3: a point that ends before its red (any skip, round-ended included) undoes what a control changed; the
  // control acts again at the next eligible point. An executed point undid its own at steps 9, 10, 13 and 14.
  if (r.skip != Skip::kNone) UndoControls(false);
  if (timed) {
    const uint64_t us = ops_.now_us() - point_t0_;
    r.us = us > UINT32_MAX ? UINT32_MAX : uint32_t(us);
    if (us > kSlowPointUs) {
      ++slow_;
      Log(0, "[rb] judge slow point i=%u us=%llu", r.index, static_cast<unsigned long long>(us));
    }
  }
  points_.push_back(r);
  active_ = false;
  // W7 (T16 fix 1): a point's false invalidates count only once it prints its point line (a stop after step 13 drops
  // them: LoadPoint resets the pending count at its start).
  putback_invalidate_none_ += point_invalidate_none_;
  point_invalidate_none_ = 0;
  std::string line = PointLine(r);
  if (!site6_keys_.empty()) line += " site6_keys=" + KeyList(site6_keys_, ',');
  ops_.log(0, line.c_str());
  const std::pair<const char*, const std::vector<uint32_t>*> sets[] = {
      {"still", &still_keys_},           {"outside", &outside_keys_},
      {"free_running", &free_keys_},     {"vblank_record", &vblank_record_keys_},
      {"host_stack", &host_stack_keys_}, {"host_pcr", &host_pcr_keys_},
      {"putback", &putback_keys_},       {"commit", &commit_keys_}};
  for (const auto& [name, keys] : sets) {
    if (keys->empty()) continue;
    Log(0, "[rb] judge keys %s i=%u: %s", name, r.index, KeyList(*keys, ' ').c_str());
  }
}

// Z28: each round-ended point with the n_F, b_F, np_F the judge holds for it (0 if it never sampled).
void PointJudge::TakeRoundEnded() {
  uint32_t index = 0, k = 0;
  while (schedule_.TakeRoundEnded(&index, &k)) {
    PointResult r{};
    if (active_ && cur_.index == index) {
      r = cur_;
    } else {
      r.index = index;
    }
    r.k = k;
    r.skip = Skip::kRoundEnded;
    still_keys_.clear();
    outside_keys_.clear();
    free_keys_.clear();
    vblank_record_keys_.clear();
    host_stack_keys_.clear();
    host_pcr_keys_.clear();
    putback_keys_.clear();
    commit_keys_.clear();
    site6_keys_.clear();
    Record(r, false);
  }
}

void PointJudge::AtCut(uint32_t n, uint64_t fight_boundary, Driver& d) {
  std::lock_guard<std::timed_mutex> hold(mu_);
  if (stopped_ || finished_) return;
  if (!on_logged_) {
    on_logged_ = true;
    char control[8] = "none";
    if (config_.control != 0) std::snprintf(control, sizeof control, "%c", config_.control);
    // T17b: the record's address is not known yet (its own once line at the first filled sample carries it).
    Log(0, "[rb] judge on: every %u kmax %u control %s noload %s allowed 0x%08X+%u KeTimeStampBundle uptime, "
           "0x%08X+%u vblank count, vblank record: at first point, host_stacks=dynamic, host_pcrs=dynamic",
        config_.every, config_.kmax, control, config_.noload ? "on" : "off", allowed_[0].address, allowed_[0].bytes,
        allowed_[1].address, allowed_[1].bytes);
    // Control (f) (Z25): the driver's load skips its nv write-back from the first AtCut on, never cleared. Predicted
    // red: block_bad >= 1 at every executed point with an nv row whose set moved (B4: the audio worker's, every frame).
    if (config_.control == 'f') d.SetSkipNvForTest(true);
  }
  uint32_t index = 0, k = 0;
  const Act act = schedule_.OnCut(fight_boundary, &index, &k);
  TakeRoundEnded();  // before acting: a point the cut round-ended is recorded with its own F values
  if (act == Act::kSample) {
    Sample(n, fight_boundary, index, k, d);
  } else if (act == Act::kLoad && active_) {
    LoadPoint(n, d);
  } else if (active_) {
    PokeB(n, fight_boundary, d);  // control (b)'s cut between F and F + k
  }
}

bool PointJudge::ReadKeys(std::vector<uint32_t>* keys, std::vector<uint8_t>* masks, std::vector<uint8_t>* has_mask) {
  size_t count = ops_.listed_keys(nullptr, 0);
  for (int tries = 0; tries < 4; ++tries) {
    keys->assign(count, 0);
    const size_t again = ops_.listed_keys(keys->data(), keys->size());
    if (again <= keys->size()) {
      keys->resize(again);
      break;
    }
    count = again;  // grew between the two reads: read again
  }
  masks->assign(keys->size() * kMaskBytes, 0);
  has_mask->assign(keys->size(), 0);
  for (size_t i = 0; i < keys->size(); ++i) {
    // listed_mask false writes nothing (savestate.h ListedMask): the key's 512 bytes stay zero.
    (*has_mask)[i] = ops_.listed_mask((*keys)[i], masks->data() + i * kMaskBytes) ? 1 : 0;
  }
  return true;
}

// Guest bytes through page_ptr, page by page (a record can cross a page). PageKey is address >> 12 for the records'
// guest heap addresses (below the physical views). False: a page_ptr null (before Enable; never in a fight).
bool PointJudge::ReadGuest(uint32_t address, uint8_t* out, size_t n) {
  size_t done = 0;
  while (done < n) {
    const uint32_t a = uint32_t(address + done);
    const size_t off = a & 0xFFFu;
    const size_t chunk = std::min(kPage - off, n - done);
    const uint8_t* p = ops_.page_ptr(a >> 12);
    if (p == nullptr) return false;
    std::memcpy(out + done, p + off, chunk);
    done += chunk;
  }
  return true;
}

bool PointJudge::WriteGuest(uint32_t address, const uint8_t* in, size_t n) {
  size_t done = 0;
  while (done < n) {
    const uint32_t a = uint32_t(address + done);
    const size_t off = a & 0xFFFu;
    const size_t chunk = std::min(kPage - off, n - done);
    uint8_t* p = ops_.page_ptr(a >> 12);
    if (p == nullptr) return false;
    std::memcpy(p + off, in + done, chunk);
    done += chunk;
  }
  return true;
}

// The host fiber table hashed entry by entry as buf, host_fiber, is_initial (RZ-6: sorted by buf already); *count =
// the table's entry count (host_fiber_table(nullptr, 0), Z5's third counter). T18 fix 1 (ledger R414 C-2): the body
// is the free HostTableHashOf, so rung 2's report hashes the table as Sample does.
uint64_t PointJudge::HostTableHash(size_t* count) { return HostTableHashOf(ops_, count); }

uint64_t HostTableHashOf(const JudgeOps& ops, size_t* count) {
  const size_t n = ops.host_fiber_table(nullptr, 0);
  std::vector<HostFiberEntry> e(n);
  const size_t got = n == 0 ? 0 : ops.host_fiber_table(e.data(), e.size());
  e.resize(std::min(got, n));
  std::vector<uint8_t> bytes;
  bytes.reserve(e.size() * 13 + 8);
  for (const HostFiberEntry& h : e) {
    Put(bytes, h.buf, 4);
    Put(bytes, reinterpret_cast<uintptr_t>(h.host_fiber), 8);
    Put(bytes, h.is_initial ? 1 : 0, 1);
  }
  Put(bytes, got, 8);  // a table that grew between the two reads differs too
  if (count != nullptr) *count = n;
  return Hash(bytes.data(), bytes.size());
}

// m1: the compare mask of an outside page (or a masked key's complement) with every F fiber record's bytes cleared
// (records are compared as block items; a correct load writes them, W11). mask512 null = the whole page. Returns
// mask512 itself when no record lies on the page and no mask must be built.
const uint8_t* PointJudge::OutsideMask(uint32_t key, const uint8_t* mask512, uint8_t* out512) const {
  const uint64_t lo = uint64_t{key} << 12, hi = lo + kPage;
  bool any = false;
  for (const uint32_t rec : records_f_) {
    if (uint64_t{rec} + kFiberRecordBytes > lo && rec < hi) any = true;
  }
  if (!any) return mask512;
  if (mask512 != nullptr) {
    std::memcpy(out512, mask512, kMaskBytes);
  } else {
    std::memset(out512, 0xFF, kMaskBytes);
  }
  for (const uint32_t rec : records_f_) {
    const uint64_t a = std::max<uint64_t>(rec, lo), b = std::min<uint64_t>(uint64_t{rec} + kFiberRecordBytes, hi);
    for (uint64_t x = a; x < b; ++x) Clear(out512, size_t(x - lo));
  }
  return out512;
}

void PointJudge::Classify(uint32_t key, const uint8_t* before, const uint8_t* after, const uint8_t* mask512,
                          PointResult* r) {
  // T17b (R333): the record and this point's host stacks, each its own class (host stack > record > free-running).
  // T17c (R347): this point's host PCR pages too, second (host stack > host PCR > record > free-running).
  switch (ClassifyPage(key << 12, before, after, mask512, allowed_.data(), allowed_.size(),
                       record_found_ ? &record_ : nullptr, record_found_ ? 1 : 0, host_stacks_.data(),
                       host_stacks_.size(), host_pcr_ranges_.data(), host_pcr_ranges_.size())) {
    case Change::kSame: break;
    case Change::kFreeRunning:
      ++r->free_running;
      free_keys_.push_back(key);
      break;
    case Change::kVblankRecord:
      ++r->vblank_record;
      vblank_record_keys_.push_back(key);
      break;
    case Change::kHostStack:
      ++r->host_stack;
      host_stack_keys_.push_back(key);
      break;
    case Change::kHostPcr:
      ++r->host_pcr;
      host_pcr_keys_.push_back(key);
      PcrBytes(key, before, after, mask512, r->index);
      break;
    case Change::kChanged:
      ++r->outside_changed;
      outside_keys_.push_back(key);
      break;
  }
}

// Z25: "[rb] judge control <x>: key= flow= addr= old= new= point=" (hex for key, addr, old, new; "-" where the control
// has no such target: (a) prints the miss drop's every as old/new, (c) the flow's serial, (f) nothing but the point).
// Logged each time the control acts (BLK-3: again at the next eligible point after a point that ended first).
// T17c (R347): (d) only adds `tail` after point=; T17d (R369): " rule=scene_mt" or
// " rule=first scene_mt=<unlisted|uncommitted|equal>".
void PointJudge::ControlLine(const char* key, const char* flow, const char* addr, const char* old_v, const char* new_v,
                             uint32_t point, const char* tail) {
  ctl_ever_ = true;
  Log(0, "[rb] judge control %c: key=%s flow=%s addr=%s old=%s new=%s point=%u%s", config_.control, key, flow, addr,
      old_v, new_v, point, tail);
}

// Z25: once, at the first point where the control had no target, or at Finish when it never acted (BLK-3).
void PointJudge::ControlNone() {
  if (ctl_none_) return;
  ctl_none_ = true;
  Log(0, "[rb] judge control %c: none", config_.control);
}

// (b) and (e): one guest byte XORed with 0xFF through page_ptr (SavePtr: the write marks nothing, the miss is
// bypassed); m16: the write is a std::memcpy line (announce_sites.txt class control). XORing twice gives the byte back.
// *new_v: the byte read back after the write (what the control line prints).
bool PointJudge::XorByte(uint32_t address, uint8_t* old_v, uint8_t* new_v) {
  uint8_t* p = ops_.page_ptr(address >> 12);
  if (p == nullptr) return false;
  const size_t off = address & 0xFFFu;
  *old_v = p[off];
  const uint8_t v = uint8_t(*old_v ^ 0xFFu);
  std::memcpy(p + off, &v, 1);
  if (new_v != nullptr) *new_v = p[off];
  return true;
}

// BLK-3: what a control changed, undone. stopping (Z30, before the stopped line): set_miss_drop(0) and
// set_skip_stack(0) whatever is pending. Else (a point that ended before its red): (a)'s drop off; (c)'s skip-stack
// is never pending here (step 10 clears it after LoadFrame whatever the result, step 13 under noload: m6). (b)'s and
// (e)'s byte XORed back, except inside Finish (m7: set_miss_drop(0) is the only SDK op Finish calls; a byte poked by
// (b) at a point the run's end round-ended stays, the run being over). W5 (T16 fix 1, m3): that byte is logged here,
// "[rb] judge control b: left poked key= addr= old= new= point=" (level 1, once: Finish runs this once), never
// written back: Finish runs on the UI thread while guest threads run, so a write back would race the game's own
// writes to that page.
void PointJudge::UndoControls(bool stopping) {
  if (stopping || drop_on_) ops_.set_miss_drop(0);
  if (stopping) {
    ops_.set_skip_stack(0);
    skip_on_ = false;
  }
  drop_on_ = false;
  if (!finishing_) {
    uint8_t old = 0;
    if (poke_e_) XorByte(poke_e_addr_, &old);
    if (poke_b_) XorByte(poke_b_addr_, &old);
  } else if (poke_b_) {
    Log(1, "[rb] judge control b: left poked key=0x%05X addr=0x%08X old=0x%02X new=0x%02X point=%u",
        poke_b_addr_ >> 12, poke_b_addr_, unsigned(poke_b_old_), unsigned(poke_b_new_), poke_b_point_);
  }
  poke_e_ = false;
  poke_b_ = false;
  acted_ = false;
}

// Control (b) (Z25, m2, m12): on the first point with k >= 2, at the cut b == b_F + 1 if filled, else the next cut
// below b_F + k: the first key of keys_F committed at F whose live hash equals F's (m12: a key the game moved since F
// is passed over), its first mask byte (whole key: byte 0) XORed through page_ptr. Predicted red: still_differ >= 1
// with that key, since a page_ptr write is not copied into the log and the load does not restore it; a page the game
// writes between the poke and the load is copied with the poke, and the load restores it: the red holds. Residual
// case (m2; B5's "no log frame F..F+j-1 holds it" cannot be read by the judge): a page the game wrote between F and
// the poke and restored to F's bytes is copied in F..F+j-1, the load restores F's bytes and hides the poke. The byte
// is XORed back after the put-back (step 14), or at the point's end on any skip or stop.
void PointJudge::PokeB(uint32_t n, uint64_t b, Driver& d) {
  if (!Eligible('b') || acted_ || b_tried_ || cur_.k < 2) return;
  if (b <= cur_.b_f || b >= uint64_t{cur_.b_f} + cur_.k) return;
  if (d.Closing() || d.Dead()) return;
  const HostBlock* blk = d.BlockOf(n);
  if (blk == nullptr || !blk->filled) return;  // not filled: the next cut below b_F + k
  b_tried_ = true;
  for (size_t i = 0; i < keys_f_.size(); ++i) {
    if (committed_f_[i] == 0) continue;
    const uint8_t* p = ops_.page_ptr(keys_f_[i]);
    const uint8_t* m = has_mask_f_[i] != 0 ? &masks_f_[i * kMaskBytes] : nullptr;
    if (p == nullptr || PageHash(p, m) != hash_f_[i]) continue;
    size_t off = 0;
    while (m != nullptr && off < kPage && !Covered(m, off)) ++off;
    if (off == kPage) continue;
    const uint32_t addr = (keys_f_[i] << 12) + uint32_t(off);
    uint8_t old = 0, now = 0;
    if (!XorByte(addr, &old, &now)) continue;
    poke_b_ = true;
    poke_b_addr_ = addr;
    poke_b_old_ = old;  // W5: kept for the left poked line
    poke_b_new_ = now;
    poke_b_point_ = cur_.index;
    acted_ = true;
    char key[16], at[16], o[8], nw[8];
    std::snprintf(key, sizeof key, "0x%05X", keys_f_[i]);
    std::snprintf(at, sizeof at, "0x%08X", addr);
    std::snprintf(o, sizeof o, "0x%02X", old);
    std::snprintf(nw, sizeof nw, "0x%02X", unsigned(now));
    ControlLine(key, "-", at, o, nw, cur_.index);
    return;
  }
  ControlNone();
}

// Z27, m9: at the first filled sample. The present buffer: keys_F + 4096 pages; the outside buffer: the committed keys
// a commit_run walk of the outside ranges finds now (listed keys among them counted too: an upper bound) x 5 / 4 +
// 1024 pages; one scratch page. Recon B3's sizes: present at most 85,758 + 4096 pages (about 368 MB), outside about
// 640 MB x 5 / 4 (about 800 MB). Never freed.
bool PointJudge::Buffers(size_t listed) {
  size_t committed = 0;
  for (const auto& [first, end] : config_.outside) {
    for (uint32_t key = first; key < end;) {
      bool c = false;
      const uint32_t r = std::max<uint32_t>(1, ops_.commit_run(key, end, &c));
      if (c) committed += r;
      key = r > end - key ? end : key + r;
    }
  }
  present_pages_ = listed + 4096;
  outside_pages_ = committed * 5 / 4 + 1024;
  present_ = ops_.alloc(present_pages_ * kPage);
  outside_ = present_ != nullptr ? ops_.alloc(outside_pages_ * kPage) : nullptr;
  scratch_ = outside_ != nullptr ? ops_.alloc(kPage) : nullptr;
  return present_ != nullptr && outside_ != nullptr && scratch_ != nullptr;
}

// Z22: the sample at F (live reads at this cut, never the driver's saved copies).
void PointJudge::Sample(uint32_t n, uint64_t b, uint32_t index, uint32_t k, Driver& d) {
  if (Ending(d)) return;  // Z14: before the copy
  still_keys_.clear();
  outside_keys_.clear();
  free_keys_.clear();
  vblank_record_keys_.clear();
  host_stack_keys_.clear();
  host_pcr_keys_.clear();
  putback_keys_.clear();
  commit_keys_.clear();
  site6_keys_.clear();
  acted_ = false;
  b_tried_ = false;
  cur_ = PointResult{};
  cur_.index = index;
  cur_.k = k;
  cur_.n_f = n;
  cur_.b_f = b > UINT32_MAX ? UINT32_MAX : uint32_t(b);
  const HostBlock* blk = d.BlockOf(n);
  // np_F is the point line's field: np_frame -1 (np not active) prints as 4294967295.
  cur_.np_f = blk != nullptr ? uint32_t(blk->np_frame) : 0;
  if (blk == nullptr || !blk->filled) {  // Z1: nothing read
    cur_.skip = Skip::kNotLoadable;
    cur_.reasons = d.WindowReasons(n, n);
    schedule_.Drop();
    Record(cur_, false);
    return;
  }
  active_ = true;
  // The watched set (Z6).
  ReadKeys(&keys_f_, &masks_f_, &has_mask_f_);
  if (present_ == nullptr) {
    if (!Buffers(keys_f_.size())) {
      Stop("no memory");
      return;
    }
    // T17b (R329, R333 B3): the D3D vblank record, located here, at a cut (the device is made at boot by
    // sub_827640A0; MakeJudge's time is not proven after that). A failure stops the judge for the run.
    {
      uint32_t device = 0, callback = 0;
      bool read_ok = true;
      if (!LocateRecord(&device, &callback, &read_ok)) {
        NoRecord(device, callback, read_ok);
        return;
      }
      record_ = Range{device + kVblankRecordOffset, kVblankRecordBytes};
      record_device_ = device;
      record_found_ = true;
      Log(0, "[rb] judge vblank record: device=%08X range 0x%08X+16 callback=%08X", device, record_.address, callback);
    }
    // RZ-4: whether the vblank key is listed, masked, and its word outside the mask; W6 (T16 fix 1): the same for the
    // KeTimeStampBundle uptime word's key (the free-running range, allowed_[0]: the timer rewrites it every 1 ms).
    struct KeyState { int listed, masked; const char* outside; };
    auto state = [this](uint32_t address, uint32_t bytes) {
      const uint32_t key = address >> 12;
      const auto it = std::lower_bound(keys_f_.begin(), keys_f_.end(), key);
      const bool listed = it != keys_f_.end() && *it == key;
      const size_t vi = listed ? size_t(it - keys_f_.begin()) : 0;
      const bool masked = listed && has_mask_f_[vi] != 0;
      const char* outside = "na";
      if (masked) {
        bool in = false;
        for (uint32_t a = address; a < address + bytes; ++a) in = in || Covered(&masks_f_[vi * kMaskBytes], a & 0xFFFu);
        outside = in ? "0" : "1";
      }
      return KeyState{listed ? 1 : 0, masked ? 1 : 0, outside};
    };
    const KeyState v = state(kVblankCount, 4), u = state(allowed_[0].address, allowed_[0].bytes);
    const KeyState rk = state(record_.address, record_.bytes);  // T17b: the record's (first) key
    Log(0, "[rb] judge vblank key: listed=%d masked=%d word_outside_mask=%s bundle key: listed=%d masked=%d "
           "word_outside_mask=%s record key: listed=%d masked=%d word_outside_mask=%s",
        v.listed, v.masked, v.outside, u.listed, u.masked, u.outside, rk.listed, rk.masked, rk.outside);
  }
  // Per key: commit (Z10), then the hash of a committed key. The commit states come from ONE committed_keys call over
  // the listed keys (T16 fix 2, X4: one VirtualQuery per region, R314); an empty list makes no call.
  committed_f_.assign(keys_f_.size(), 0);
  hash_f_.assign(keys_f_.size(), 0);
  if (!keys_f_.empty()) ops_.committed_keys(keys_f_.data(), keys_f_.size(), committed_f_.data());
  for (size_t i = 0; i < keys_f_.size(); ++i) {
    if (committed_f_[i] == 0) {
      ++cur_.listed_uncommitted;
      continue;
    }
    const uint8_t* p = ops_.page_ptr(keys_f_[i]);
    if (p == nullptr) {
      Stop("page_ptr null");
      return;
    }
    hash_f_[i] = PageHash(p, has_mask_f_[i] ? &masks_f_[i * kMaskBytes] : nullptr);
  }
  // The stacks (Z22, BLK-2): per flow the six fields and the hash of [rsp, base).
  std::vector<LiveFlow> live;
  ops_.for_each_saved_flow(&CollectFlow, &live);
  flows_f_.clear();
  for (const LiveFlow& f : live) {
    flows_f_.push_back(FlowAtF{f.flow, f.serial, f.rsp, f.owner, f.user_flag, f.entry, f.arg, StackHash(f.rsp, f.base)});
  }
  // The block: the context, the records (2640 live bytes each, page by page), the nv rows, the host fiber table.
  ctx_hash_f_ = Hash(d.CutCtx(), d.CutCtxBytes());
  records_f_ = blk->records;
  record_hash_f_.assign(records_f_.size(), 0);
  std::vector<uint8_t> rec(kFiberRecordBytes);
  for (size_t i = 0; i < records_f_.size(); ++i) {
    if (!ReadGuest(records_f_[i], rec.data(), rec.size())) {
      Stop("page_ptr null");
      return;
    }
    record_hash_f_[i] = Hash(rec.data(), rec.size());
  }
  nv_ids_f_.clear();
  nv_hash_f_.clear();
  std::vector<uint8_t> nv(rex::savestate::kNvSetBytes);
  for (const SavedRow& row : blk->rows) {
    if (!row.nv_restore) continue;
    if (!ops_.copy_nv(row.id, nv.data())) {  // m4: the row is gone: the point ends here
      cur_.skip = Skip::kSitesDiffer;
      schedule_.Drop();
      Record(cur_, false);
      return;
    }
    nv_ids_f_.push_back(row.id);
    nv_hash_f_.push_back(Hash(nv.data(), nv.size()));
  }
  host_hash_f_ = HostTableHash(&host_count_f_);
  // The event counters (Z5): the guest fiber sums, created and restarted, the host table's count (read above).
  ops_.fiber_event_sums(&made_f_, &freed_f_);
  const FiberStats s = ops_.fiber_stats();
  created_f_ = s.created;
  restarted_f_ = s.restarted;
  // Control (a) (Z25, T16a's finding, ledger R287): the miss drop on, last at F; off at step 9 of its load, or at the
  // point's end if it ends first (BLK-3). Predicted red: still_differ > 0 at that point (the pages the game wrote in
  // F..F+k were dropped, not copied, and are not re-armed until the retire: the load cannot restore them); the
  // retire re-arms every watched page, so the next point is clean.
  if (Eligible('a')) {
    ops_.set_miss_drop(1);
    drop_on_ = true;
    acted_ = true;
    ControlLine("-", "-", "-", "0x0", "0x1", cur_.index);
  }
}

// Z23: the load at F + k, steps 1-16 (RZ-2 extended; each skip ends the point).
void PointJudge::LoadPoint(uint32_t n, Driver& d) {
  PointResult r = cur_;
  const uint32_t nf = r.n_f;
  point_t0_ = ops_.now_us();
  point_invalidate_none_ = 0;  // W7
  loaded_ok_ = false;          // T18-0
  // Control (b): a point with k >= 2 whose cuts below b_F + k were none of them filled had no target.
  if (Eligible('b') && r.k >= 2 && !b_tried_ && !poke_b_) ControlNone();
  // 1.
  if (Ending(d)) return;
  // 2. Not filled: nothing copied (Z1).
  const HostBlock* now_blk = d.BlockOf(n);
  if (now_blk == nullptr || !now_blk->filled) {
    r.skip = Skip::kNotLoadable;
    r.reasons = d.WindowReasons(nf, n);
    Record(r, true);
    return;
  }
  // 3. The window's reasons and det, both before any load (BLK-1: a kOk load rewinds the detector counts,
  // savestate.h:412-415). m3: any of bits 0-5 -> not_loadable; else bit 6 or 7 -> window_changed.
  r.reasons = d.WindowReasons(nf, n);
  uint64_t det = 0;
  for (uint32_t f = nf;; ++f) {
    det += ops_.detector_count(f);
    if (f >= n) break;
  }
  r.det = det > UINT32_MAX ? UINT32_MAX : uint32_t(det);
  if ((r.reasons & 0x3Fu) != 0) {
    r.skip = Skip::kNotLoadable;
    Record(r, true);
    return;
  }
  if ((r.reasons & 0xC0u) != 0) {
    r.skip = Skip::kWindowChanged;
    Record(r, true);
    return;
  }
  // 4. The watched set (Z6).
  std::vector<uint32_t> keys_now;
  std::vector<uint8_t> masks_now, has_mask_now;
  ReadKeys(&keys_now, &masks_now, &has_mask_now);
  if (keys_now != keys_f_ || masks_now != masks_f_ || has_mask_now != has_mask_f_) {
    r.skip = Skip::kListUnannounced;
    Record(r, true);
    return;
  }
  // 5. Commit (Z10): a change counts and fails the point through the count; the point goes on.
  std::vector<uint8_t> both(keys_f_.size(), 0);  // committed at F and now
  std::vector<uint8_t> committed_now(keys_f_.size(), 0);  // one committed_keys call (T16 fix 2, X4)
  if (!keys_f_.empty()) ops_.committed_keys(keys_f_.data(), keys_f_.size(), committed_now.data());
  for (size_t i = 0; i < keys_f_.size(); ++i) {
    const bool c = committed_now[i] != 0;
    if (c != (committed_f_[i] != 0)) {
      ++r.commit_changed;
      commit_keys_.push_back(keys_f_[i]);
    }
    both[i] = c && committed_f_[i] != 0 ? 1 : 0;
  }
  // 6. Events (Z5).
  {
    uint64_t made = 0, freed = 0;
    ops_.fiber_event_sums(&made, &freed);
    const FiberStats s = ops_.fiber_stats();
    const size_t host_count = ops_.host_fiber_table(nullptr, 0);
    if (made != made_f_ || freed != freed_f_ || s.created != created_f_ || s.restarted != restarted_f_ ||
        host_count != host_count_f_) {
      r.skip = Skip::kFiberEvent;
      Record(r, true);
      return;
    }
  }
  // 7. The judge's own drain: kTimeout -> gpu_busy; kNoGpu and kIdle go on (LoadFrame's own drain decides kNoGpu).
  if (Ending(d)) return;
  if (ops_.drain_gpu(kGpuDrainMs) == rex::savestate::GpuDrain::kTimeout) {
    r.skip = Skip::kGpuBusy;
    Record(r, true);
    return;
  }
  // 8. The present (copies before the load; nothing of BlockOf(n_F) held as a pointer past step 11). m5: closing.
  if (Ending(d)) return;
  size_t need = 0;
  for (size_t i = 0; i < keys_f_.size(); ++i) need += both[i];
  if (need > present_pages_) {
    r.skip = Skip::kNoMemory;
    Record(r, true);
    return;
  }
  std::vector<size_t> slot(keys_f_.size(), SIZE_MAX);
  std::vector<uint64_t> present_hash(keys_f_.size(), 0);
  {
    size_t j = 0;
    for (size_t i = 0; i < keys_f_.size(); ++i) {
      if (EveryPeriod(i) && Ending(d)) return;  // W4
      if (both[i] == 0) continue;
      const uint8_t* p = ops_.page_ptr(keys_f_[i]);
      if (p == nullptr) {
        Stop("page_ptr null");
        return;
      }
      uint8_t* dst = present_ + j * kPage;
      std::memcpy(dst, p, kPage);
      slot[i] = j++;
      present_hash[i] = PageHash(dst, has_mask_f_[i] ? &masks_f_[i * kMaskBytes] : nullptr);
      if (present_hash[i] != hash_f_[i]) ++r.present_differ;
    }
  }
  std::vector<FlowCopy> flows_now;
  {
    const HostBlock* fblk = d.BlockOf(nf);
    FiberRefusal why = FiberRefusal::kNone;
    if (fblk == nullptr || !ops_.copy_flows(fblk->fibers, &flows_now, &why)) {
      if (why == FiberRefusal::kFreedSinceSave) {  // a freed flow is ruled out by step 6
        Stop("flow freed with no event");
        return;
      }
      r.skip = Skip::kFiberRunning;
      Record(r, true);
      return;
    }
  }
  const std::vector<uint8_t> ctx_now(d.CutCtx(), d.CutCtx() + d.CutCtxBytes());
  std::vector<uint8_t> records_now(records_f_.size() * size_t(kFiberRecordBytes));
  for (size_t i = 0; i < records_f_.size(); ++i) {
    if (!ReadGuest(records_f_[i], records_now.data() + i * kFiberRecordBytes, kFiberRecordBytes)) {
      Stop("page_ptr null");
      return;
    }
  }
  std::vector<uint8_t> nv_now(nv_ids_f_.size() * rex::savestate::kNvSetBytes);
  for (size_t i = 0; i < nv_ids_f_.size(); ++i) {
    if (!ops_.copy_nv(nv_ids_f_[i], nv_now.data() + i * rex::savestate::kNvSetBytes)) {
      r.skip = Skip::kSitesDiffer;
      Record(r, true);
      return;
    }
  }
  const FiberStats before_load = ops_.fiber_stats();
  // T17b (R332, R333 B3): the vblank record re-checked (the same device word, the same callback word: a change stops
  // the judge, no_vblank_record), then this point's host-only guest stacks, both before the outside copy.
  {
    uint32_t device = 0, callback = 0;
    bool read_ok = true;
    if (!LocateRecord(&device, &callback, &read_ok) || device != record_device_) {
      NoRecord(device, callback, read_ok);
      return;
    }
  }
  ReadHostStacks();
  // The outside copy (Z26, Z11): every committed key of the ranges that is not listed, through guarded_copy (a fault
  // counts outside_fault and the page is not compared).
  std::vector<uint32_t> out_keys;
  std::vector<uint8_t> out_ok;
  for (const auto& [first, end] : config_.outside) {
    for (uint32_t key = first; key < end;) {
      bool c = false;
      const uint32_t run = std::max<uint32_t>(1, ops_.commit_run(key, end, &c));
      const uint32_t stop = run > end - key ? end : key + run;
      for (uint32_t x = key; c && x < stop; ++x) {
        if (std::binary_search(keys_f_.begin(), keys_f_.end(), x)) continue;
        if (EveryPeriod(out_keys.size()) && Ending(d)) return;  // W4: before outside page i = out_keys.size()
        if (out_keys.size() >= outside_pages_) {
          r.skip = Skip::kNoMemory;
          Record(r, true);
          return;
        }
        const uint8_t* p = ops_.page_ptr(x);
        const bool ok = p != nullptr && ops_.guarded_copy(outside_ + out_keys.size() * kPage, p, kPage);
        out_keys.push_back(x);
        out_ok.push_back(ok ? 1 : 0);
        if (!ok) ++r.outside_fault;
      }
      key = stop;
    }
  }
  // Control (e) (Z25), after the outside copy: the first outside key copied (walk order) whose page holds no allowed
  // range, no vblank record byte, no byte of this point's host stacks (T17b) and is none of its host PCR pages
  // (T17c), byte 0 XORed through page_ptr; XORed
  // back at step 13 (or at the point's end, the stop paths included: BLK-3). Predicted red: outside_changed >= 1 with
  // that key.
  if (Eligible('e')) {
    bool found = false;
    for (size_t s = 0; s < out_keys.size() && !found; ++s) {
      if (out_ok[s] == 0) continue;
      const uint64_t lo = uint64_t{out_keys[s]} << 12, hi = lo + kPage;
      const bool holds = Meets(lo, hi, allowed_.data(), allowed_.size()) ||
                         (record_found_ && Meets(lo, hi, &record_, 1)) ||
                         Meets(lo, hi, host_stacks_.data(), host_stacks_.size()) ||
                         Meets(lo, hi, host_pcr_ranges_.data(), host_pcr_ranges_.size());
      uint8_t old = 0, now = 0;
      if (holds || !XorByte(uint32_t(lo), &old, &now)) continue;
      found = true;
      poke_e_ = true;
      poke_e_addr_ = uint32_t(lo);
      acted_ = true;
      char key[16], at[16], o[8], nw[8];
      std::snprintf(key, sizeof key, "0x%05X", out_keys[s]);
      std::snprintf(at, sizeof at, "0x%08X", uint32_t(lo));
      std::snprintf(o, sizeof o, "0x%02X", old);
      std::snprintf(nw, sizeof nw, "0x%02X", unsigned(now));
      ControlLine(key, "-", at, o, nw, r.index);
    }
    if (!found) ControlNone();
  }
  // 9. The controls (c) and (a) (Z25).
  if (Ending(d)) return;
  // (c): the first flow whose present [rsp_F, base) (inside flows_now's bytes) hashes differently from F's: its
  // snapshot serial skipped by LoadFibers' stack write (rb_fiber.cpp's skip is keyed on the snapshot serial). Cleared
  // after LoadFrame whatever the result (step 10), at step 13 under noload (m6), and on a stop. Predicted red:
  // stacks_bad >= 1.
  if (Eligible('c')) {
    bool found = false;
    for (const FlowAtF& f : flows_f_) {
      const auto it =
          std::find_if(flows_now.begin(), flows_now.end(), [&](const FlowCopy& c) { return c.flow == f.flow; });
      if (it == flows_now.end()) continue;
      const uintptr_t base = it->from + it->bytes.size();
      if (f.rsp < it->from || f.rsp >= base) continue;
      if (Hash(it->bytes.data() + (f.rsp - it->from), base - f.rsp) == f.hash) continue;
      ops_.set_skip_stack(f.serial);
      skip_on_ = true;
      acted_ = true;
      found = true;
      char flow[24];
      std::snprintf(flow, sizeof flow, "%llu", static_cast<unsigned long long>(f.serial));
      ControlLine("-", flow, "-", "-", "-", r.index);
      break;
    }
    if (!found) ControlNone();
  }
  // (a): its miss drop off.
  if (drop_on_) {
    ops_.set_miss_drop(0);
    drop_on_ = false;
  }
  // (f): its line at the first load with an nv row (the write-back it skips), none at the first without.
  if (Eligible('f') && !config_.noload) {
    if (!nv_ids_f_.empty()) {
      ctl_done_ = true;
      ControlLine("-", "-", "-", "-", "-", r.index);
    } else {
      ControlNone();
    }
  }
  // 10. The load.
  bool route = false;  // T18-0: a close after a kOk load (R398 (1)): to step 13, then CloseTail
  if (!config_.noload) {
    const uint64_t lrc = d.Totals().load_refused_changed.load(std::memory_order_relaxed);
    const RbLoad loaded = d.LoadFrame(nf);
    if (skip_on_) {  // (c): cleared whatever the result (R289)
      ops_.set_skip_stack(0);
      skip_on_ = false;
    }
    if (d.Dead()) {  // m8: a Fatal inside LoadFrame (after writes): no point line
      Stop("dead");
      return;
    }
    switch (loaded) {
      case RbLoad::kOk: break;
      case RbLoad::kNotLoadable:
        r.skip = d.Totals().load_refused_changed.load(std::memory_order_relaxed) != lrc ? Skip::kWindowChanged
                                                                                         : Skip::kNotLoadable;
        break;
      case RbLoad::kSitesDiffer: r.skip = Skip::kSitesDiffer; break;
      case RbLoad::kGpuBusy: r.skip = Skip::kGpuBusy; break;
      case RbLoad::kFiberRunning: r.skip = Skip::kFiberRunning; break;
      case RbLoad::kNoMemory: r.skip = Skip::kNoMemory; break;
      case RbLoad::kProtectOnRelease: r.skip = Skip::kProtect; break;
      case RbLoad::kNotAtCut:
        Stop("closing");
        return;
    }
    if (loaded != RbLoad::kOk) {  // nothing was written: LoadFrame refuses before its first write
      Record(r, true);
      return;
    }
    loaded_ok_ = true;
    // 11. RZ-1. After a kOk, BlockOf(n) is null and BlockOf(n_F) is the open block (W14): neither is read. T18-0
    // (R398 (2)): the fiber check first (a fiber event inside the load stays W1's FAIL stop, no put-back, even when a
    // close also landed), then the close test.
    const FiberStats after = ops_.fiber_stats();
    if (after.flows != before_load.flows || after.free != before_load.free || after.reset != before_load.reset) {
      Stop("fiber event inside a load");
      return;
    }
    if (LoadedClose(d, &route)) return;
    if (route) goto put_back;
    // 12. The compares (Z24). A control that acted at this point has reached its red: it acts no more (BLK-3).
    if (acted_ && OneShot()) ctl_done_ = true;
    for (size_t i = 0; i < keys_f_.size(); ++i) {  // still_differ: keys committed at F and now
      if (EveryPeriod(i) && LoadedClose(d, &route)) return;  // W4
      if (route) goto put_back;
      if (both[i] == 0) continue;
      const uint8_t* p = ops_.page_ptr(keys_f_[i]);
      if (p == nullptr || PageHash(p, has_mask_f_[i] ? &masks_f_[i * kMaskBytes] : nullptr) != hash_f_[i]) {
        ++r.still_differ;
        still_keys_.push_back(keys_f_[i]);
      }
    }
    {  // stacks_bad: F's [rsp_F, base) and the six fields (BLK-2)
      std::vector<LiveFlow> live;
      ops_.for_each_saved_flow(&CollectFlow, &live);
      for (const FlowAtF& f : flows_f_) {
        const auto it = std::find_if(live.begin(), live.end(), [&](const LiveFlow& l) { return l.flow == f.flow; });
        if (it == live.end() || StackHash(f.rsp, it->base) != f.hash || it->rsp != f.rsp || it->serial != f.serial ||
            it->owner != f.owner || it->user_flag != f.user_flag || it->entry != f.entry || it->arg != f.arg) {
          ++r.stacks_bad;
        }
      }
    }
    // block_bad: the ctx, each record, each nv row (by copy_nv), the host fiber table.
    if (Hash(d.CutCtx(), d.CutCtxBytes()) != ctx_hash_f_) ++r.block_bad;
    {
      std::vector<uint8_t> rec(kFiberRecordBytes);
      for (size_t i = 0; i < records_f_.size(); ++i) {
        if (!ReadGuest(records_f_[i], rec.data(), rec.size()) || Hash(rec.data(), rec.size()) != record_hash_f_[i]) {
          ++r.block_bad;
        }
      }
      std::vector<uint8_t> nv(rex::savestate::kNvSetBytes);
      for (size_t i = 0; i < nv_ids_f_.size(); ++i) {
        if (!ops_.copy_nv(nv_ids_f_[i], nv.data()) || Hash(nv.data(), nv.size()) != nv_hash_f_[i]) ++r.block_bad;
      }
      if (HostTableHash(nullptr) != host_hash_f_) ++r.block_bad;
    }
    // Outside, after the load: each page copied at step 8, copied again live (Z24, Z26), record bytes left out (m1).
    uint8_t cmask[kMaskBytes];
    for (size_t s = 0; s < out_keys.size(); ++s) {
      if (EveryPeriod(s) && LoadedClose(d, &route)) return;  // W4
      if (route) goto put_back;
      if (out_ok[s] == 0) continue;
      const uint8_t* p = ops_.page_ptr(out_keys[s]);
      if (p == nullptr || !ops_.guarded_copy(scratch_, p, kPage)) {
        ++r.outside_fault;
        continue;
      }
      Classify(out_keys[s], outside_ + s * kPage, scratch_, OutsideMask(out_keys[s], nullptr, cmask), &r);
    }
    // Each masked key's non-mask bytes are outside (M2): the present page against the live page, the mask's
    // complement as the compare mask (record bytes cleared, m1).
    for (size_t i = 0; i < keys_f_.size(); ++i) {
      if (EveryPeriod(i) && LoadedClose(d, &route)) return;  // W4
      if (route) goto put_back;
      if (both[i] == 0 || has_mask_f_[i] == 0) continue;
      uint8_t comp[kMaskBytes];
      for (size_t b = 0; b < kMaskBytes; ++b) comp[b] = uint8_t(~masks_f_[i * kMaskBytes + b]);
      const uint8_t* p = ops_.page_ptr(keys_f_[i]);
      if (p == nullptr) {
        ++r.outside_fault;
        continue;
      }
      Classify(keys_f_[i], present_ + slot[i] * kPage, p, OutsideMask(keys_f_[i], comp, cmask), &r);
    }
    // site6 (Z13): the still_differ keys that are physical, when det > 0 (det from step 3).
    if (r.det > 0) {
      for (const uint32_t key : still_keys_) {
        if (key >= kPhysicalFirstKey && site6_keys_.size() < kJudgeKeysShown) site6_keys_.push_back(key);
      }
    }
  }
  // 13. The put-back (G3-F B3, Z4, Z15). Steps 13 and 14 (the put-back writes and the re-hash) are not interrupted by
  // a close once begun, as a partial put-back is worse than finishing it (T16 fix 1 W4). T18-0 (ledger R397 J-F1/F2,
  // R398, R399): after a kOk load every close test (step 11's, step 12's W4 loops', this head's, step 15's) takes one
  // close route: the compares left skipped, control (d) not acting (so no key is left out on purpose), (b) and (e)
  // undone as usual, steps 13-14 run unchanged, then no retire and CloseTail (stopped "closing after load", PASS, when
  // putback_bad is 0; else "put-back bad after close", FAIL); Dead stops "closing" as before. A noload point (no load)
  // stops "closing" here as before. Callee census (#1108): of the calls in steps 13-14 only Driver::PutBackCtx read the
  // closing flag, and it no longer refuses on it; write_nv (WriteThreadNv) refuses only once the cut is not held, i.e.
  // after Close's Disable. Residual: review A measured 0.1-0.2 s for both steps, under Driver::Close's 500 ms wait;
  // past that wait Disable releases the parked threads and ends the cut mid write (R302), and write_nv then refuses.
put_back:
  if (loaded_ok_ ? LoadedClose(d, &route) : Ending(d)) return;
  if (config_.noload && acted_ && OneShot()) ctl_done_ = true;  // Z29: a noload point executes without a load
  if (poke_e_) {  // control (e)'s byte back first
    uint8_t old = 0;
    XorByte(poke_e_addr_, &old);
    poke_e_ = false;
  }
  if (skip_on_) {  // m6: under noload step 10 never ran
    ops_.set_skip_stack(0);
    skip_on_ = false;
  }
  // Control (d) (Z25): at the first point with present_differ > 0, the first such key is not put back. Predicted red:
  // putback_bad >= 1 with that key.
  // T17d (R369): the scene-MT page kSceneMtKey is the target when it is listed at F, both committed and its present
  // hash differs from F's; else the first such key, the line saying why the scene-MT page was not taken (unlisted: not
  // in keys_f_; uncommitted: both == 0; equal: the hashes equal). It replaces T17c's fighter page 0x83033, whose side
  // records the game rebuilds every frame, so a stale copy healed before the digest read it (R367-R369).
  size_t skip_put = SIZE_MAX;
  if (Eligible('d') && !route) {  // T18-0 (R398 (3)): not on the close route
    const char* scene_mt = "unlisted";
    const auto at_f = std::find(keys_f_.begin(), keys_f_.end(), kSceneMtKey);
    if (at_f != keys_f_.end()) {
      const size_t j = size_t(at_f - keys_f_.begin());
      if (both[j] == 0) {
        scene_mt = "uncommitted";
      } else if (present_hash[j] == hash_f_[j]) {
        scene_mt = "equal";
      } else {
        skip_put = j;
        scene_mt = nullptr;
      }
    }
    for (size_t i = 0; i < keys_f_.size() && skip_put == SIZE_MAX; ++i) {
      if (both[i] != 0 && present_hash[i] != hash_f_[i]) skip_put = i;
    }
    if (skip_put == SIZE_MAX) {
      ControlNone();
    } else {
      ctl_done_ = true;
      char key[16], at[16], rule[48];
      std::snprintf(key, sizeof key, "0x%05X", keys_f_[skip_put]);
      std::snprintf(at, sizeof at, "0x%08X", keys_f_[skip_put] << 12);
      if (scene_mt == nullptr) {
        std::snprintf(rule, sizeof rule, " rule=scene_mt");
      } else {
        std::snprintf(rule, sizeof rule, " rule=first scene_mt=%s", scene_mt);
      }
      ControlLine(key, "-", at, "-", "-", r.index, rule);
    }
  }
  bool pb_failed = false;
  {
    uint32_t run_first = 0, run_len = 0;
    auto flush = [&] {
      if (run_len == 0) return;
      if (!ops_.invalidate_gpu(run_first << 12, run_len * uint32_t(kPage))) ++point_invalidate_none_;  // W7
      run_len = 0;
    };
    std::vector<std::pair<uint32_t, uint32_t>> runs;  // physical runs written, flushed after every page is back
    for (size_t i = 0; i < keys_f_.size(); ++i) {
      if (both[i] == 0 || i == skip_put) continue;
      uint8_t* p = ops_.page_ptr(keys_f_[i]);
      if (p == nullptr) {
        pb_failed = true;
        continue;
      }
      const uint8_t* src = present_ + slot[i] * kPage;
      if (has_mask_f_[i] != 0) {  // the mask bytes only: the non-mask bytes are not the load's to give back
        const uint8_t* m = &masks_f_[i * kMaskBytes];
        for (size_t a = 0; a < kPage;) {
          if (!Covered(m, a)) {
            ++a;
            continue;
          }
          size_t e = a;
          while (e < kPage && Covered(m, e)) ++e;
          std::memcpy(p + a, src + a, e - a);
          a = e;
        }
      } else {
        std::memcpy(p, src, kPage);
      }
      const uint32_t key = keys_f_[i];
      if (key >= kPhysicalFirstKey) {
        if (!runs.empty() && runs.back().first + runs.back().second == key) {
          ++runs.back().second;
        } else {
          runs.push_back({key, 1});
        }
      }
    }
    for (const auto& [first, len] : runs) {
      run_first = first;
      run_len = len;
      flush();
    }
  }
  {
    FiberRefusal why = FiberRefusal::kNone;
    if (!ops_.put_back_flows(flows_now, &why)) pb_failed = true;
  }
  for (size_t i = 0; i < records_f_.size(); ++i) {
    if (!WriteGuest(records_f_[i], records_now.data() + i * kFiberRecordBytes, kFiberRecordBytes)) pb_failed = true;
  }
  if (!d.PutBackCtx(ctx_now.data(), ctx_now.size())) pb_failed = true;
  for (size_t i = 0; i < nv_ids_f_.size(); ++i) {
    if (!ops_.write_nv(nv_ids_f_[i], nv_now.data() + i * rex::savestate::kNvSetBytes)) pb_failed = true;
  }
  // 14. The re-hash (putback_bad).
  for (size_t i = 0; i < keys_f_.size(); ++i) {
    if (both[i] == 0) continue;
    const uint8_t* p = ops_.page_ptr(keys_f_[i]);
    if (p == nullptr || PageHash(p, has_mask_f_[i] ? &masks_f_[i * kMaskBytes] : nullptr) != present_hash[i]) {
      ++r.putback_bad;
      putback_keys_.push_back(keys_f_[i]);
    }
  }
  {
    std::vector<LiveFlow> live;
    ops_.for_each_saved_flow(&CollectFlow, &live);
    for (const FlowCopy& c : flows_now) {
      const auto it = std::find_if(live.begin(), live.end(), [&](const LiveFlow& l) { return l.flow == c.flow; });
      if (it == live.end() || StackHash(c.from, it->base) != Hash(c.bytes.data(), c.bytes.size()) ||
          it->rsp != c.rsp || it->serial != c.serial || it->owner != c.owner || it->user_flag != c.user_flag ||
          it->entry != c.entry || it->arg != c.arg) {
        ++r.putback_bad;
      }
    }
  }
  if (Hash(d.CutCtx(), d.CutCtxBytes()) != Hash(ctx_now.data(), ctx_now.size())) ++r.putback_bad;
  {
    std::vector<uint8_t> rec(kFiberRecordBytes);
    for (size_t i = 0; i < records_f_.size(); ++i) {
      if (!ReadGuest(records_f_[i], rec.data(), rec.size()) ||
          std::memcmp(rec.data(), records_now.data() + i * kFiberRecordBytes, kFiberRecordBytes) != 0) {
        ++r.putback_bad;
      }
    }
    std::vector<uint8_t> nv(rex::savestate::kNvSetBytes);
    for (size_t i = 0; i < nv_ids_f_.size(); ++i) {
      if (!ops_.copy_nv(nv_ids_f_[i], nv.data()) ||
          std::memcmp(nv.data(), nv_now.data() + i * rex::savestate::kNvSetBytes, nv.size()) != 0) {
        ++r.putback_bad;
      }
    }
  }
  if (pb_failed) ++r.putback_bad;
  {  // Z6 / m19: the watched set and its masks read again
    std::vector<uint32_t> keys_after;
    std::vector<uint8_t> masks_after, has_mask_after;
    ReadKeys(&keys_after, &masks_after, &has_mask_after);
    if (keys_after != keys_now || masks_after != masks_now || has_mask_after != has_mask_now) ++r.putback_bad;
  }
  // Control (b)'s byte back, after the put-back gave the present (which holds the poke) and after its re-hash (m2; a
  // byte XORed back before the re-hash would count in putback_bad).
  if (poke_b_) {
    uint8_t old = 0;
    XorByte(poke_b_addr_, &old);
    poke_b_ = false;
  }
  // 15. The retire. The close route has none (RetireForTest refuses while closing). Else the retire's own test, no
  // Ending before it (R397 J-F3, R398 (4), R399 B1): refused and dead -> "closing"; refused and closing after a kOk
  // load -> CloseTail (steps 13-14 ran); refused and closing at a noload point -> "closing"; else "retire refused".
  // A close inside steps 13-14 at the point where control (d) acted: (d)'s deliberate skip counts in putback_bad, so
  // the tail stops `put-back bad after close` (FAIL why=stopped, control=d acted=1, no point line); a (d) control run
  // that ends so is re-run, never read as its red (R401).
  if (route) {
    CloseTail(r);
    return;
  }
  if (!d.RetireForTest()) {
    if (d.Dead()) {
      Stop("closing");
    } else if (d.Closing()) {
      if (loaded_ok_) {
        CloseTail(r);
      } else {
        Stop("closing");
      }
    } else {
      Stop("retire refused");
    }
    return;
  }
  // 16. The point line.
  Record(r, true);
}

bool PointJudge::Finish(const Driver& d) {
  std::unique_lock<std::timed_mutex> hold(mu_, std::defer_lock);
  if (!hold.try_lock_for(std::chrono::milliseconds(2000))) {
    Log(1, "[rb] judge totals not printed: a point still running");
    return false;
  }
  if (finished_) return false;
  finished_ = true;
  finishing_ = true;  // m7: a round-ended (a) point gets set_miss_drop(0), and no byte is written
  if (!stopped_) {
    schedule_.Finish();
    TakeRoundEnded();
  }
  if (config_.control != 0 && !ctl_ever_) ControlNone();  // BLK-3: a control that never acted
  const RunTotals& t = d.Totals();
  uint64_t nlo = 0;
  for (uint32_t reason = 1; reason <= 5; ++reason) nlo += t.not_loadable[reason].load(std::memory_order_relaxed);
  // W1: the first stop's reason; W2 (B3): acted = ctl_done_ (a-e reached their red, f logged at a load with an nv row).
  const Verdict v = Judge(points_, nlo > UINT32_MAX ? UINT32_MAX : uint32_t(nlo), config_.kmax, stop_reason_);
  ops_.log(0, TotalsLine(points_, v, slow_, config_.kmax, config_.control, ctl_done_,
                         int64_t(host_stack_skipped_ > INT64_MAX ? INT64_MAX : host_stack_skipped_))
                  .c_str());  // T17b: host_stack_skipped before control and acted
  Log(0, "[rb] judge put-back invalidate_none=%llu", static_cast<unsigned long long>(putback_invalidate_none_));
  return true;  // W11
}

}  // namespace doa4::rb::judge
