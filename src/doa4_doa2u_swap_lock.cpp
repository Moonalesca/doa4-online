// DOA4 Online's own code (not the DOA2U import patch's): the per-model lock around DOA4's alternate-binding swap (fix 2b
// flicker, PLAN-fix2b-hair-layer-swing progress.md ruling R12). See doa4_doa2u_swap_lock.h.
#include "doa4_doa2u_swap_lock.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <utility>

#include <rex/logging.h>

namespace doa4::doa2u_swap_lock {
namespace {

std::array<std::recursive_timed_mutex, kStripes>& Stripes() {
  // Never freed: a guest thread still inside a region at process exit, or a late caller, never meets a destroyed mutex.
  static auto* const stripes = new std::array<std::recursive_timed_mutex, kStripes>();
  return *stripes;
}

std::atomic<uint64_t> g_calls{0}, g_contended{0}, g_timeouts{0}, g_stuck{0}, g_checked{0}, g_migrated{0};
std::atomic<uint64_t> g_reset_calls{0}, g_reset_contended{0}, g_reset_timeouts{0};
std::atomic<bool> g_warned_timeouts{false}, g_warned_stuck{false}, g_warned_migrated{false};
std::atomic<bool> g_warned_reset_timeouts{false};
std::atomic<AfterCheckProbe> g_after_check_probe{nullptr};

}  // namespace

int StripeOf(uint32_t owner) { return int(uint32_t(owner * 0x9E3779B1u) >> 28); }

std::vector<int> StripesFor(const uint32_t* owners, int n) {
  std::vector<int> stripes;
  if (n <= 0 || owners == nullptr) return stripes;
  stripes.reserve(size_t(n));
  for (int i = 0; i < n; ++i) stripes.push_back(StripeOf(owners[i]));
  std::sort(stripes.begin(), stripes.end());
  stripes.erase(std::unique(stripes.begin(), stripes.end()), stripes.end());
  return stripes;
}

bool ParseSwitch(const char* value) { return value == nullptr || std::strcmp(value, "off") != 0; }

bool Enabled() {
  static const bool enabled = ParseSwitch(std::getenv("DOA4_D2U_SWAPLOCK"));
  return enabled;
}

Guard::Guard(const std::vector<int>& stripes, std::chrono::milliseconds timeout) : thread_(std::this_thread::get_id()) {
  held_.reserve(stripes.size());
  for (const int stripe : stripes) {
    auto& m = Stripes()[size_t(stripe)];
    if (m.try_lock()) {
      held_.push_back(stripe);
      continue;
    }
    contended_ = true;
    if (m.try_lock_for(timeout)) {
      held_.push_back(stripe);
      continue;
    }
    for (auto it = held_.rbegin(); it != held_.rend(); ++it) Stripes()[size_t(*it)].unlock();
    held_.clear();
    locked_ = false;
    return;
  }
}

Guard::~Guard() {
  if (std::this_thread::get_id() != thread_) g_migrated.fetch_add(1);
  for (auto it = held_.rbegin(); it != held_.rend(); ++it) Stripes()[size_t(*it)].unlock();
}

std::recursive_timed_mutex& StripeMutexForTest(int stripe) { return Stripes()[size_t(stripe)]; }

bool StuckOnAlternate(uint32_t alt_record, uint32_t main_pattern, uint32_t alt_pattern) {
  return alt_record != 0 && main_pattern == alt_pattern;
}

Counts Snapshot() {
  return {g_calls.load(),       g_contended.load(),       g_timeouts.load(),
          g_stuck.load(),       g_checked.load(),         g_migrated.load(),
          g_reset_calls.load(), g_reset_contended.load(), g_reset_timeouts.load()};
}

void Record(bool contended, bool timed_out, uint64_t stuck, uint64_t checked) {
  if (contended) g_contended.fetch_add(1);
  if (timed_out) g_timeouts.fetch_add(1);
  if (stuck) g_stuck.fetch_add(stuck);
  if (checked) g_checked.fetch_add(checked);
  const uint64_t calls = g_calls.fetch_add(1) + 1;
  const Counts c = Snapshot();
  const bool enabled = Enabled();
  if (calls == 1 || calls % 3600 == 0)
    REXLOG_INFO("DOA2U swap lock: calls={} contended={} timeouts={} stuck={} checked={} migrated={} enabled={} "
                "reset_calls={} reset_contended={} reset_timeouts={}",
                calls, c.contended, c.timeouts, c.stuck, c.checked, c.migrated, enabled, c.reset_calls,
                c.reset_contended, c.reset_timeouts);
  // One warning each, the first time timeouts, stuck or migrated is non-zero.
  for (auto [value, warned] : {std::pair{c.timeouts, &g_warned_timeouts}, std::pair{c.stuck, &g_warned_stuck},
                               std::pair{c.migrated, &g_warned_migrated}})
    if (value != 0 && !warned->exchange(true))
      REXLOG_WARN("DOA2U swap lock: calls={} contended={} timeouts={} stuck={} checked={} migrated={} enabled={} "
                  "reset_calls={} reset_contended={} reset_timeouts={}",
                  calls, c.contended, c.timeouts, c.stuck, c.checked, c.migrated, enabled, c.reset_calls,
                  c.reset_contended, c.reset_timeouts);
}

void RecordReset(bool contended, bool timed_out) {
  g_reset_calls.fetch_add(1);
  if (contended) g_reset_contended.fetch_add(1);
  if (timed_out) g_reset_timeouts.fetch_add(1);
  const Counts c = Snapshot();
  // One warning, the first time reset_timeouts is non-zero; no INFO line.
  if (c.reset_timeouts != 0 && !g_warned_reset_timeouts.exchange(true))
    REXLOG_WARN("DOA2U swap lock: calls={} contended={} timeouts={} stuck={} checked={} migrated={} enabled={} "
                "reset_calls={} reset_contended={} reset_timeouts={}",
                c.calls, c.contended, c.timeouts, c.stuck, c.checked, c.migrated, Enabled(), c.reset_calls,
                c.reset_contended, c.reset_timeouts);
}

void SetAfterCheckProbeForTest(AfterCheckProbe probe) { g_after_check_probe.store(probe, std::memory_order_relaxed); }

void RunAfterCheckProbe(uint64_t stuck, uint64_t checked) {
  if (const AfterCheckProbe probe = g_after_check_probe.load(std::memory_order_relaxed)) probe(stuck, checked);
}

}  // namespace doa4::doa2u_swap_lock
