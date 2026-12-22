// Pure Max Ping policy, session record codec, pre-join probe planner, and ping-refusal copy.
// Standard library + rp_meet.h only so host tests stay SDK-free and platform-independent.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "rp_meet.h"

namespace doa4::rpo {

inline constexpr std::array<uint16_t, 5> kAllowedMaxPings = {0, 50, 100, 150, 200};
inline constexpr const char* kRecordKeyMaxPing = "rpo_max_ping";

bool IsAllowedMaxPing(uint16_t ms);
uint16_t SanitizeMaxPing(int32_t raw);
uint16_t StepMaxPing(uint16_t cur, int delta);
std::string FormatMaxPingLabel(uint16_t ms);

uint16_t ReadRecordMaxPing(const rp::meet::Record& rec);
void WriteRecordMaxPing(rp::meet::Record* rec, uint16_t ms);

struct PreJoinProbeResult {
  bool done = false;
  uint16_t rtt_ms = 0xFFFF;
  uint8_t path = 0;  // 0=none, 1=relay, 2=direct

  bool operator==(const PreJoinProbeResult&) const = default;
};

// Pure pre-join probe state machine: schedules up to 5 probes at 120 ms spacing
// (t = 0, 120, 240, 360, 480 ms), finishes early on >= 3 direct replies OR
// (>= 3 relay replies AND elapsed >= 360 ms), hard timeout 1000 ms; selects direct
// lower-middle median if >= 2 direct replies (path = 2), else relay lower-middle median
// if >= 2 relay replies (path = 1), else {true, 0xFFFF, 0}.
//
// Timestamps use unsigned 32-bit difference (now_ms - start_ms_), matching Carrier::Impl::Now()
// and PathState; callers pass non-decreasing millisecond timestamps.
class PreJoinProbePlanner {
 public:
  static constexpr size_t kMaxProbes = 5;
  static constexpr uint32_t kProbeSpacingMs = 120;
  static constexpr uint32_t kMinRelayWindowMs = 360;
  static constexpr uint32_t kTimeoutMs = 1000;
  static constexpr size_t kEarlyFinishCount = 3;
  static constexpr size_t kMinQuorumCount = 2;
  static constexpr uint16_t kInvalidRttMs = 0xFFFF;
  static constexpr uint8_t kPathNone = 0;
  static constexpr uint8_t kPathRelay = 1;
  static constexpr uint8_t kPathDirect = 2;

  void Start(uint32_t now_ms);
  void Reset();

  bool active() const { return active_; }
  PreJoinProbeResult result() const { return result_; }
  size_t sent_count() const { return sent_count_; }
  size_t direct_count() const { return direct_rtts_.size(); }
  size_t relay_count() const { return relay_rtts_.size(); }

  std::optional<uint32_t> TakeDueProbe(uint32_t now_ms);
  PreJoinProbeResult OnDirectReply(uint32_t probe_id, uint32_t now_ms);
  PreJoinProbeResult OnRelayReply(uint32_t probe_id, uint32_t now_ms);
  PreJoinProbeResult Tick(uint32_t now_ms);

 private:
  PreJoinProbeResult Evaluate(uint32_t now_ms);
  PreJoinProbeResult RecordReply(uint32_t probe_id, uint32_t now_ms, std::array<bool, kMaxProbes>& seen,
                                 std::vector<uint16_t>& rtts);

  bool active_ = false;
  uint32_t start_ms_ = 0;
  size_t sent_count_ = 0;
  std::array<uint32_t, kMaxProbes> send_times_{};
  std::array<bool, kMaxProbes> direct_replied_{};
  std::array<bool, kMaxProbes> relay_replied_{};
  std::vector<uint16_t> direct_rtts_;
  std::vector<uint16_t> relay_rtts_;
  PreJoinProbeResult result_{};
};

std::string FormatPingRefusalMessage(uint16_t measured_rtt_ms, uint16_t max_ping_ms);

}  // namespace doa4::rpo
