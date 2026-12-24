// DOA4 Online's own code (not the DOA2U import patch's): the per-model lock around DOA4's alternate-binding swap (fix 2b
// flicker, PLAN-fix2b-hair-layer-swing progress.md ruling R12). See doa4_doa2u_swap_lock.h.
#include "doa4_doa2u_swap_lock.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <utility>

#include <rex/logging/log_category.h>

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

StripeMask StripeMaskFor(const uint32_t* owners, int n) {
  if (n <= 0 || owners == nullptr) return {};
  uint16_t mask = 0;
  for (int i = 0; i < n; ++i) mask |= uint16_t(1u << StripeOf(owners[i]));
  return StripeMask{mask};
}

std::vector<int> StripesFor(const uint32_t* owners, int n) {
  std::vector<int> stripes;
  uint16_t mask = StripeMaskFor(owners, n).bits;
  if (mask == 0) return stripes;
  stripes.reserve(size_t(std::popcount(mask)));
  while (mask != 0) {
    const int s = std::countr_zero(mask);
    stripes.push_back(s);
    mask &= uint16_t(mask - 1);
  }
  return stripes;
}

bool ParseSwitch(const char* value) { return value == nullptr || std::strcmp(value, "off") != 0; }

bool Enabled() {
  static const bool enabled = ParseSwitch(std::getenv("DOA4_D2U_SWAPLOCK"));
  return enabled;
}

void Guard::LockMask(uint16_t mask, std::chrono::milliseconds timeout) {
  auto& table = Stripes();
  while (mask != 0) {
    const int stripe = std::countr_zero(mask);
    mask &= uint16_t(mask - 1);
    auto& m = table[size_t(stripe)];
    if (m.try_lock()) {
      held_mask_ |= uint16_t(1u << stripe);
      continue;
    }
    contended_ = true;
    if (m.try_lock_for(timeout)) {
      held_mask_ |= uint16_t(1u << stripe);
      continue;
    }
    // Release already-held stripes in reverse (descending) order.
    uint16_t rel = held_mask_;
    while (rel != 0) {
      const int hi = 15 - std::countl_zero(rel);
      rel &= uint16_t(~(1u << hi));
      table[size_t(hi)].unlock();
    }
    held_mask_ = 0;
    locked_ = false;
    return;
  }
}

Guard::Guard(StripeMask stripe_mask, std::chrono::milliseconds timeout) : thread_(std::this_thread::get_id()) {
  LockMask(stripe_mask.bits, timeout);
}

Guard::Guard(const std::vector<int>& stripes, std::chrono::milliseconds timeout) : thread_(std::this_thread::get_id()) {
  // Preserve caller-supplied order for the vector overload (host tests may pass custom orders), while still avoiding
  // any heap allocation in Guard by tracking held stripes in held_mask_ when ascending or a small stack array.
  auto& table = Stripes();
  int held_order[kStripes];
  int held_count = 0;
  for (const int stripe : stripes) {
    auto& m = table[size_t(stripe)];
    if (m.try_lock()) {
      held_order[held_count++] = stripe;
      held_mask_ |= uint16_t(1u << stripe);
      continue;
    }
    contended_ = true;
    if (m.try_lock_for(timeout)) {
      held_order[held_count++] = stripe;
      held_mask_ |= uint16_t(1u << stripe);
      continue;
    }
    for (int i = held_count - 1; i >= 0; --i) table[size_t(held_order[i])].unlock();
    held_mask_ = 0;
    locked_ = false;
    return;
  }
}

Guard::~Guard() {
  if (std::this_thread::get_id() != thread_) g_migrated.fetch_add(1, std::memory_order_relaxed);
  auto& table = Stripes();
  uint16_t rel = held_mask_;
  while (rel != 0) {
    const int hi = 15 - std::countl_zero(rel);
    rel &= uint16_t(~(1u << hi));
    table[size_t(hi)].unlock();
  }
}

std::recursive_timed_mutex& StripeMutexForTest(int stripe) { return Stripes()[size_t(stripe)]; }

bool StuckOnAlternate(uint32_t alt_record, uint32_t main_pattern, uint32_t alt_pattern) {
  return alt_record != 0 && main_pattern == alt_pattern;
}

Counts Snapshot() {
  return {g_calls.load(std::memory_order_relaxed),           g_contended.load(std::memory_order_relaxed),
          g_timeouts.load(std::memory_order_relaxed),        g_stuck.load(std::memory_order_relaxed),
          g_checked.load(std::memory_order_relaxed),         g_migrated.load(std::memory_order_relaxed),
          g_reset_calls.load(std::memory_order_relaxed),     g_reset_contended.load(std::memory_order_relaxed),
          g_reset_timeouts.load(std::memory_order_relaxed)};
}

void Record(bool contended, bool timed_out, uint64_t stuck, uint64_t checked) {
  if (contended) g_contended.fetch_add(1, std::memory_order_relaxed);
  if (timed_out) g_timeouts.fetch_add(1, std::memory_order_relaxed);
  if (stuck) g_stuck.fetch_add(stuck, std::memory_order_relaxed);
  if (checked) g_checked.fetch_add(checked, std::memory_order_relaxed);
  const uint64_t calls = g_calls.fetch_add(1, std::memory_order_relaxed) + 1;
  const bool info_due = (calls == 1 || calls % 3600 == 0);
  const bool warn_maybe = timed_out || stuck != 0 ||
                          (!g_warned_migrated.load(std::memory_order_relaxed) &&
                           g_migrated.load(std::memory_order_relaxed) != 0);
  if (!info_due && !warn_maybe) return;
  const Counts c = Snapshot();
  const bool enabled = Enabled();
  if (info_due)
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
  g_reset_calls.fetch_add(1, std::memory_order_relaxed);
  if (contended) g_reset_contended.fetch_add(1, std::memory_order_relaxed);
  if (timed_out) g_reset_timeouts.fetch_add(1, std::memory_order_relaxed);
  if (!timed_out || g_warned_reset_timeouts.load(std::memory_order_relaxed)) return;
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
