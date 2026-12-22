// Pure Max Ping policy, session record codec, pre-join probe planner, and ping-refusal copy.
#include "rpo_max_ping.h"

#include <algorithm>
#include <string_view>

namespace doa4::rpo {
namespace {

int IndexOfMaxPing(uint16_t ms) {
  for (size_t i = 0; i < kAllowedMaxPings.size(); ++i) {
    if (kAllowedMaxPings[i] == ms) return static_cast<int>(i);
  }
  return -1;
}

uint16_t MedianRtt(std::vector<uint16_t> samples) {
  std::sort(samples.begin(), samples.end());
  return samples[(samples.size() - 1) / 2];
}

std::optional<uint16_t> ParseCanonicalUint16(std::string_view s) {
  if (s.empty() || s.size() > 5) return std::nullopt;
  if (s.size() > 1 && s[0] == '0') return std::nullopt;
  uint32_t v = 0;
  for (char c : s) {
    if (c < '0' || c > '9') return std::nullopt;
    v = v * 10u + static_cast<uint32_t>(c - '0');
  }
  if (v > 0xFFFFu) return std::nullopt;
  return static_cast<uint16_t>(v);
}

}  // namespace

bool IsAllowedMaxPing(uint16_t ms) { return IndexOfMaxPing(ms) >= 0; }

uint16_t SanitizeMaxPing(int32_t raw) {
  if (raw < 0 || raw > 0xFFFF) return 0;
  const uint16_t candidate = static_cast<uint16_t>(raw);
  return IsAllowedMaxPing(candidate) ? candidate : 0;
}

uint16_t StepMaxPing(uint16_t cur, int delta) {
  int idx = IndexOfMaxPing(cur);
  if (idx < 0) idx = 0;
  const int n = static_cast<int>(kAllowedMaxPings.size());
  const int step = delta % n;
  const int next = (idx + step + n) % n;
  return kAllowedMaxPings[static_cast<size_t>(next)];
}

std::string FormatMaxPingLabel(uint16_t ms) {
  const uint16_t sanitized = SanitizeMaxPing(ms);
  if (sanitized == 0) return "Off";
  return std::to_string(sanitized) + " ms";
}

uint16_t ReadRecordMaxPing(const rp::meet::Record& rec) {
  const auto it = rec.find(kRecordKeyMaxPing);
  if (it == rec.end()) return 0;
  const std::optional<uint16_t> parsed = ParseCanonicalUint16(it->second);
  if (!parsed || !IsAllowedMaxPing(*parsed)) return 0;
  return *parsed;
}

void WriteRecordMaxPing(rp::meet::Record* rec, uint16_t ms) {
  if (!rec) return;
  const uint16_t sanitized = SanitizeMaxPing(ms);
  if (sanitized == 0) {
    rec->erase(kRecordKeyMaxPing);
    return;
  }
  (*rec)[kRecordKeyMaxPing] = std::to_string(sanitized);
}

void PreJoinProbePlanner::Start(uint32_t now_ms) {
  active_ = true;
  start_ms_ = now_ms;
  sent_count_ = 0;
  send_times_.fill(0);
  direct_replied_.fill(false);
  relay_replied_.fill(false);
  direct_rtts_.clear();
  relay_rtts_.clear();
  result_ = PreJoinProbeResult{};
}

void PreJoinProbePlanner::Reset() {
  active_ = false;
  start_ms_ = 0;
  sent_count_ = 0;
  send_times_.fill(0);
  direct_replied_.fill(false);
  relay_replied_.fill(false);
  direct_rtts_.clear();
  relay_rtts_.clear();
  result_ = PreJoinProbeResult{};
}

std::optional<uint32_t> PreJoinProbePlanner::TakeDueProbe(uint32_t now_ms) {
  if (!active_ || result_.done) return std::nullopt;
  if (Evaluate(now_ms).done) return std::nullopt;
  if (sent_count_ >= kMaxProbes) return std::nullopt;
  const uint32_t elapsed = now_ms - start_ms_;
  const uint32_t due_at = static_cast<uint32_t>(sent_count_) * kProbeSpacingMs;
  if (elapsed < due_at) return std::nullopt;
  const uint32_t probe_id = static_cast<uint32_t>(sent_count_);
  send_times_[sent_count_] = now_ms;
  ++sent_count_;
  return probe_id;
}

PreJoinProbeResult PreJoinProbePlanner::OnDirectReply(uint32_t probe_id, uint32_t now_ms) {
  return RecordReply(probe_id, now_ms, direct_replied_, direct_rtts_);
}

PreJoinProbeResult PreJoinProbePlanner::OnRelayReply(uint32_t probe_id, uint32_t now_ms) {
  return RecordReply(probe_id, now_ms, relay_replied_, relay_rtts_);
}

PreJoinProbeResult PreJoinProbePlanner::Tick(uint32_t now_ms) { return Evaluate(now_ms); }

PreJoinProbeResult PreJoinProbePlanner::RecordReply(uint32_t probe_id, uint32_t now_ms,
                                                    std::array<bool, kMaxProbes>& seen,
                                                    std::vector<uint16_t>& rtts) {
  if (!active_ || result_.done) return result_;
  if (uint32_t(now_ms - start_ms_) >= kTimeoutMs) return Evaluate(now_ms);
  if (probe_id >= sent_count_ || seen[probe_id]) return Evaluate(now_ms);
  seen[probe_id] = true;
  const uint32_t raw_rtt = now_ms - send_times_[probe_id];
  const uint16_t rtt_ms = static_cast<uint16_t>(std::min<uint32_t>(raw_rtt, kInvalidRttMs - 1u));
  rtts.push_back(rtt_ms);
  return Evaluate(now_ms);
}

PreJoinProbeResult PreJoinProbePlanner::Evaluate(uint32_t now_ms) {
  if (!active_) return PreJoinProbeResult{};
  if (result_.done) return result_;
  const uint32_t elapsed = now_ms - start_ms_;
  const bool direct_early = direct_rtts_.size() >= kEarlyFinishCount;
  const bool relay_early = relay_rtts_.size() >= kEarlyFinishCount && elapsed >= kMinRelayWindowMs;
  const bool timed_out = elapsed >= kTimeoutMs;
  if (!direct_early && !relay_early && !timed_out) return result_;

  result_.done = true;
  if (direct_rtts_.size() >= kMinQuorumCount) {
    result_.path = kPathDirect;
    result_.rtt_ms = MedianRtt(direct_rtts_);
  } else if (relay_rtts_.size() >= kMinQuorumCount) {
    result_.path = kPathRelay;
    result_.rtt_ms = MedianRtt(relay_rtts_);
  } else {
    result_.path = kPathNone;
    result_.rtt_ms = kInvalidRttMs;
  }
  return result_;
}

std::string FormatPingRefusalMessage(uint16_t measured_rtt_ms, uint16_t max_ping_ms) {
  std::string msg = "Your connection speed doesn't meet the lobby criteria set by the host.";
  if (measured_rtt_ms != PreJoinProbePlanner::kInvalidRttMs && max_ping_ms > 0) {
    msg += "\n(Your ping: " + std::to_string(measured_rtt_ms) + " ms / Max: " + std::to_string(max_ping_ms) + " ms)";
  }
  return msg;
}

}  // namespace doa4::rpo
