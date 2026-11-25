// Real online, milestone 1: round-trip tables of the room carrier (plan Task 13; rpo_carrier.h).
//
// - RttWindow keeps the last kKeep (9) round trips of one source; Median(min_count) is the median of what it keeps,
//   none while it holds fewer than min_count. With an even count (only while it fills) the median is the LOWER middle
//   value (sorted[(n - 1) / 2]).
// - PingTable: one window per player number (the carrier's chan 1 / chan 2 probes). Median(number) is none until
//   kMinAnswers (3) answers arrived for that number; Forget drops a number's window.
// - RttReportDue: the RTT_REPORT cadence (WIRE.md W1 type 40, plan Task 13 "reported with RTT_REPORT every 10 s and when
//   it changes by more than 20 ms"; ruling PR-13b: the carrier has no TCP client, Task 14's OnFrame sends it through
//   Client::Post). Due when nothing was sent yet, when kRttReportEveryMs (10000) or more passed since the last send,
//   or when the value moved MORE than kRttReportChangeMs (20) from the last value sent (exactly 20 is not enough).
//
// Pure: no thread, no clock, no network; the carrier guards its tables with its own mutex.
#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <optional>

namespace doa4::rpo {

class RttWindow {
 public:
  static constexpr size_t kKeep = 9;
  void Add(uint32_t rtt_ms);
  std::optional<uint32_t> Median(size_t min_count) const;
  size_t size() const { return v_.size(); }

 private:
  std::deque<uint32_t> v_;
};

class PingTable {
 public:
  static constexpr size_t kMinAnswers = 3;
  void Add(uint32_t number, uint32_t rtt_ms);
  std::optional<uint32_t> Median(uint32_t number) const;
  void Forget(uint32_t number);
  void Clear() { t_.clear(); }
  bool Has(uint32_t number) const { return t_.count(number) != 0; }

 private:
  std::map<uint32_t, RttWindow> t_;
};

inline constexpr uint32_t kRttReportEveryMs = 10000;
inline constexpr uint32_t kRttReportChangeMs = 20;

// last_sent: the value of the last RTT_REPORT sent (none = never sent); last_sent_ms: when (any clock, wrap-safe).
bool RttReportDue(std::optional<uint32_t> last_sent, uint32_t last_sent_ms, uint32_t value, uint32_t now_ms);

}  // namespace doa4::rpo
