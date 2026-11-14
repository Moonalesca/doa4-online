// The retail online proof's asynchronous answers completed later (rp_async.h). Standard library only: the host test
// builds this file alone.
#include "rp_async.h"

#include <algorithm>

namespace doa4::rp::async {

Timing TimingFor(bool skip_later, bool skip_short) {
  if (skip_later) return Timing{false, 0};
  return Timing{true, skip_short ? kLongDelay : kShortDelay};
}

bool Due(uint32_t call_frame, uint32_t delay, uint32_t frame) {
  return uint32_t(frame - call_frame) >= std::max<uint32_t>(delay, 1);
}

std::optional<uint32_t> CopySize(uint32_t buffer, uint32_t length) {
  if (buffer == 0 || length == 0 || length > kMaxCopy) return std::nullopt;
  return length;
}

Added Queue::Add(const Request& r, std::optional<Request>* dropped) {
  const auto same = std::find_if(q_.begin(), q_.end(), [&](const Request& p) { return p.overlapped == r.overlapped; });
  if (same != q_.end()) {
    if (dropped) *dropped = *same;
    q_.erase(same);
    q_.push_back(r);
    return Added::kReplaced;
  }
  if (q_.size() >= kMaxPending) return Added::kRefused;
  q_.push_back(r);
  return Added::kTaken;
}

std::vector<Request> Queue::TakeDue(uint32_t frame) {
  std::vector<Request> due, rest;
  for (const Request& r : q_) (Due(r.call_frame, r.delay, frame) ? due : rest).push_back(r);
  q_ = std::move(rest);
  return due;
}

std::optional<Request> Queue::Cancel(uint32_t overlapped) {
  const auto it = std::find_if(q_.begin(), q_.end(), [&](const Request& p) { return p.overlapped == overlapped; });
  if (it == q_.end()) return std::nullopt;
  const Request r = *it;
  q_.erase(it);
  return r;
}

Completion CompletionFor(uint32_t result) { return Completion{result, result, result == 0 ? 0u : 0xFFFFFFFFu}; }

Completion CancelledCompletion() { return Completion{kCancelled, kCancelledExtended, 0}; }

}  // namespace doa4::rp::async
