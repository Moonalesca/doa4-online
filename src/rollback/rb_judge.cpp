// The rollback exe's load judge, pure part: see rb_judge.h (plan T16; T16 rulings Z2, Z12, Z17; ledger R281-R283).
#include "rb_judge.h"

#ifndef XXH_INLINE_ALL
#define XXH_INLINE_ALL
#endif
#include <xxhash.h>

#include <cstdio>

namespace doa4::rb::judge {

namespace {

constexpr size_t kPageBytes = 4096;

bool Covered(const uint8_t* mask512, size_t i) { return ((mask512[i >> 3] >> (i & 7)) & 1) != 0; }

const char* const kSkipNames[kSkipCount] = {"none",         "fiber_event",   "round_ended", "window_changed",
                                            "gpu_busy",     "not_loadable",  "sites_differ", "fiber_running",
                                            "no_memory",    "protect",       "list_unannounced"};

void Join(std::string& why, const std::string& token) {
  if (!why.empty()) why += '+';
  why += token;
}

}  // namespace

uint64_t PageHash(const uint8_t* page4096, const uint8_t* mask512) {
  if (mask512 == nullptr) return XXH3_64bits(page4096, kPageBytes);
  uint8_t zeroed[kPageBytes];
  for (size_t i = 0; i < kPageBytes; i++) zeroed[i] = Covered(mask512, i) ? page4096[i] : uint8_t{0};
  return XXH3_64bits(zeroed, kPageBytes);
}

Schedule::Schedule(uint32_t every, uint32_t kmax) : every_(every == 0 ? 1 : every), kmax_(kmax == 0 ? 1 : kmax) {}

Act Schedule::OnCut(uint64_t b, uint32_t* index_out, uint32_t* k_out) {
  const bool new_fight = last_b_ != 0 && b <= last_b_;
  last_b_ = b;
  if (waiting_ && (new_fight || b > wait_b_ + wait_k_)) {
    ended_.emplace_back(wait_index_, wait_k_);
    waiting_ = false;
  }
  if (waiting_) {
    if (b != wait_b_ + wait_k_) return Act::kNone;
    waiting_ = false;
    if (index_out) *index_out = wait_index_;
    if (k_out) *k_out = wait_k_;
    return Act::kLoad;
  }
  if (b == 0 || b % every_ != 0) return Act::kNone;
  waiting_ = true;
  wait_index_ = next_index_++;
  wait_k_ = 1 + (wait_index_ % kmax_);
  wait_b_ = b;
  if (index_out) *index_out = wait_index_;
  if (k_out) *k_out = wait_k_;
  return Act::kSample;
}

bool Schedule::TakeRoundEnded(uint32_t* index_out, uint32_t* k_out) {
  if (ended_.empty()) return false;
  if (index_out) *index_out = ended_.front().first;
  if (k_out) *k_out = ended_.front().second;
  ended_.erase(ended_.begin());
  return true;
}

void Schedule::Drop() { waiting_ = false; }

void Schedule::Finish() {
  if (waiting_) {
    ended_.emplace_back(wait_index_, wait_k_);
    waiting_ = false;
  }
}

bool Allowed(Skip s) { return static_cast<uint8_t>(s) <= static_cast<uint8_t>(Skip::kGpuBusy); }

const char* SkipName(Skip s) {
  const size_t i = static_cast<uint8_t>(s);
  return i < kSkipCount ? kSkipNames[i] : "unknown";
}

Verdict Judge(const std::vector<PointResult>& points, uint32_t not_loadable_other, uint32_t kmax,
              const std::string& stop) {
  uint64_t executed = 0, zero_pd = 0;
  std::vector<uint64_t> per_k(kmax + 1, 0);
  uint64_t skips[kSkipCount] = {};
  uint64_t still = 0, stacks = 0, block = 0, outside = 0, putback = 0, commit = 0, fault = 0;
  for (const PointResult& p : points) {
    const size_t s = static_cast<uint8_t>(p.skip);
    if (s < kSkipCount) skips[s]++;
    if (p.skip == Skip::kNone) {
      executed++;
      if (p.k >= 1 && p.k <= kmax) per_k[p.k]++;
      if (p.present_differ == 0) zero_pd++;
    }
    still += p.still_differ;
    stacks += p.stacks_bad;
    block += p.block_bad;
    outside += p.outside_changed;
    putback += p.putback_bad;
    commit += p.commit_changed;
    fault += p.outside_fault;
  }
  std::string why;
  if (10 * executed < 9 * static_cast<uint64_t>(points.size())) Join(why, "executed_below_90");
  for (uint32_t k = 1; k <= kmax; k++) {
    if (per_k[k] < 20) Join(why, "k" + std::to_string(k) + "_below_20");
  }
  for (size_t s = static_cast<uint8_t>(Skip::kNotLoadable); s < kSkipCount; s++) {
    if (skips[s] > 0) Join(why, kSkipNames[s]);
  }
  if (still > 0) Join(why, "still_differ");
  if (stacks > 0) Join(why, "stacks_bad");
  if (block > 0) Join(why, "block_bad");
  if (outside > 0) Join(why, "outside_changed");
  if (putback > 0) Join(why, "putback_bad");
  if (commit > 0) Join(why, "commit_changed");
  if (fault > 0) Join(why, "outside_fault");
  if (not_loadable_other > 0) Join(why, "not_loadable_other");
  if (20 * zero_pd > executed) Join(why, "tested_nothing");
  if (stop == kNoVblankRecordStop) Join(why, "no_vblank_record");  // T17b (R332): right before stopped
  if (!stop.empty() && stop != "closing" && stop != kClosingAfterLoadStop) {  // T18-0: closing after load passes
    Join(why, "stopped");  // W1 (T16 fix 1): last, after tested_nothing
  }
  if (why.empty()) return {true, "-"};
  return {false, why};
}

namespace {
// at in [address, address + bytes) of any of the n ranges (64-bit: a range's end may pass 2^32).
bool InAny(uint64_t at, const Range* ranges, size_t n) {
  for (size_t r = 0; r < n; r++) {
    const uint64_t lo = ranges[r].address;
    if (at >= lo && at < lo + ranges[r].bytes) return true;
  }
  return false;
}
}  // namespace

Change ClassifyPage(uint32_t page_address, const uint8_t* before4096, const uint8_t* after4096,
                    const uint8_t* compare_mask512, const Range* allowed, size_t n_allowed, const Range* record,
                    size_t n_record, const Range* stacks, size_t n_stacks, const Range* pcrs, size_t n_pcrs) {
  bool changed = false, any_stack = false, any_pcr = false, any_record = false;
  for (size_t i = 0; i < kPageBytes; i++) {
    if (compare_mask512 != nullptr && !Covered(compare_mask512, i)) continue;
    if (before4096[i] == after4096[i]) continue;
    changed = true;
    const uint64_t at = uint64_t{page_address} + i;
    // T17b (R333), T17c (R347): a byte is the first class that holds it: host stack, then a host PCR page, then the
    // record, then an allowed word.
    if (InAny(at, stacks, n_stacks)) {
      any_stack = true;
    } else if (InAny(at, pcrs, n_pcrs)) {
      any_pcr = true;
    } else if (InAny(at, record, n_record)) {
      any_record = true;
    } else if (!InAny(at, allowed, n_allowed)) {
      return Change::kChanged;
    }
  }
  if (!changed) return Change::kSame;
  if (any_stack) return Change::kHostStack;
  if (any_pcr) return Change::kHostPcr;
  return any_record ? Change::kVblankRecord : Change::kFreeRunning;
}

std::string PointLine(const PointResult& p) {
  char hex[16];
  std::snprintf(hex, sizeof(hex), "0x%x", p.reasons);
  auto f = [](const char* name, uint32_t v) { return std::string(" ") + name + "=" + std::to_string(v); };
  std::string s = "[rb] judge point";
  s += f("i", p.index) + f("n_F", p.n_f) + f("b_F", p.b_f) + f("np_F", p.np_f) + f("k", p.k);
  s += std::string(" skip=") + SkipName(p.skip) + " reasons=" + hex;
  s += f("present_differ", p.present_differ) + f("still_differ", p.still_differ) + f("stacks_bad", p.stacks_bad) +
       f("block_bad", p.block_bad) + f("outside_changed", p.outside_changed) + f("putback_bad", p.putback_bad) +
       f("commit_changed", p.commit_changed) + f("listed_uncommitted", p.listed_uncommitted) +
       f("free_running", p.free_running) + f("vblank_record", p.vblank_record) + f("host_stack", p.host_stack) +
       f("host_pcr", p.host_pcr) + f("outside_fault", p.outside_fault) + f("det", p.det) + f("us", p.us);
  return s;
}

std::string TotalsLine(const std::vector<PointResult>& points, const Verdict& v, uint32_t slow, uint32_t kmax,
                       char control, bool acted, int64_t host_stack_skipped) {
  uint64_t executed = 0;
  uint64_t skips[kSkipCount] = {};
  std::vector<uint64_t> per_k(kmax + 1, 0);
  for (const PointResult& p : points) {
    const size_t s = static_cast<uint8_t>(p.skip);
    if (s < kSkipCount) skips[s]++;
    if (p.skip == Skip::kNone) {
      executed++;
      if (p.k >= 1 && p.k <= kmax) per_k[p.k]++;
    }
  }
  std::string s = "[rb] judge totals: points=" + std::to_string(points.size()) + " executed=" + std::to_string(executed);
  for (size_t i = 1; i < kSkipCount; i++) {
    if (skips[i] > 0) s += std::string(" skipped_") + kSkipNames[i] + "=" + std::to_string(skips[i]);
  }
  s += " per_k=";
  for (uint32_t k = 1; k <= kmax; k++) {
    if (k > 1) s += ',';
    s += std::to_string(per_k[k]);
  }
  s += " slow=" + std::to_string(slow) + " verdict=" + (v.pass ? "PASS" : "FAIL") + " why=" + v.why;
  if (host_stack_skipped >= 0) s += " host_stack_skipped=" + std::to_string(host_stack_skipped);  // T17b
  // W2 (T16 fix 1, B3): the last two fields.
  s += std::string(" control=") + (control != 0 ? std::string(1, control) : std::string("-")) + " acted=" +
       (acted ? "1" : "0");
  return s;
}

}  // namespace doa4::rb::judge
