// Real online, milestone 1: round-trip tables of the room carrier (rpo_ping.h).
#include "rpo_ping.h"

#include <algorithm>
#include <vector>

namespace doa4::rpo {

void RttWindow::Add(uint32_t rtt_ms) {
  v_.push_back(rtt_ms);
  while (v_.size() > kKeep) v_.pop_front();
  jitter_v_.push_back(rtt_ms);
  while (jitter_v_.size() > kJitterKeep) jitter_v_.pop_front();
}

std::optional<uint32_t> RttWindow::Median(size_t min_count) const {
  if (v_.empty() || v_.size() < min_count) return std::nullopt;
  std::vector<uint32_t> s(v_.begin(), v_.end());
  std::sort(s.begin(), s.end());
  return s[(s.size() - 1) / 2];
}

std::optional<uint32_t> RttWindow::P90(size_t min_count) const {
  if (jitter_v_.empty() || jitter_v_.size() < min_count) return std::nullopt;
  std::vector<uint32_t> s(jitter_v_.begin(), jitter_v_.end());
  std::sort(s.begin(), s.end());
  const size_t n = s.size();
  if (n <= 2) return s[0];
  const size_t rank = (90 * n + 99) / 100 - 1;
  return s[std::min(rank, n - 2)];
}

void PingTable::Add(uint32_t number, uint32_t rtt_ms) { t_[number].Add(rtt_ms); }

std::optional<uint32_t> PingTable::Median(uint32_t number) const {
  const auto it = t_.find(number);
  if (it == t_.end()) return std::nullopt;
  return it->second.Median(kMinAnswers);
}

std::optional<uint32_t> PingTable::P90(uint32_t number) const {
  const auto it = t_.find(number);
  if (it == t_.end()) return std::nullopt;
  return it->second.P90(kMinAnswers);
}

void PingTable::Forget(uint32_t number) { t_.erase(number); }

bool RttReportDue(std::optional<uint32_t> last_sent, uint32_t last_sent_ms, uint32_t value, uint32_t now_ms) {
  if (!last_sent) return true;
  if (uint32_t(now_ms - last_sent_ms) >= kRttReportEveryMs) return true;
  const uint32_t change = value > *last_sent ? value - *last_sent : *last_sent - value;
  return change > kRttReportChangeMs;
}

}  // namespace doa4::rpo
