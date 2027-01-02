// Real online, milestone 1, Phase 6: the per-member path state of the room carrier (rpo_paths.h).
#include "rpo_paths.h"

namespace doa4::rpo {

bool EndpointUsable(const np::rules::Endpoint& ep, bool allow_private) {
  if (ep.port == 0) return false;
  const uint8_t a = ep.ip[0];
  const uint8_t b = ep.ip[1];
  if (a == 0) return false;               // 0.0.0.0/8
  if (a == 169 && b == 254) return false;  // 169.254.0.0/16, link-local
  if (a >= 224) return false;             // 224.0.0.0/4 multicast, 240.0.0.0/4 reserved (255.255.255.255 too)
  const bool priv = a == 10 ||                     // 10.0.0.0/8
                    (a == 172 && (b & 0xF0) == 16) ||  // 172.16.0.0/12
                    (a == 192 && b == 168) ||      // 192.168.0.0/16
                    a == 127;                      // 127.0.0.0/8, loopback
  return priv ? allow_private : true;
}

SendCap::SendCap(uint32_t limit, uint32_t window_ms) : limit_(limit), window_ms_(window_ms) {}

bool SendCap::Allow(uint32_t now_ms) const {
  uint32_t in_window = 0;
  for (uint32_t s : sent_)
    if (uint32_t(now_ms - s) < window_ms_) ++in_window;
  return in_window < limit_;
}

void SendCap::Record(uint32_t now_ms) {
  // Records come in time order, so only the last `limit_` can ever decide Allow: when all of them are inside the
  // window the cap is reached whatever came before, and when one is outside every older one is outside too.
  sent_.push_back(now_ms);
  while (sent_.size() > limit_) sent_.pop_front();
}

bool ShouldPreferDirectOverRelay(std::optional<uint32_t> direct_rtt_ms, std::optional<uint32_t> relay_rtt_ms) {
  if (!direct_rtt_ms.has_value() || !relay_rtt_ms.has_value()) return true;
  return *direct_rtt_ms < *relay_rtt_ms + kDirectWorseThanRelayMarginMs;
}

void PathState::Anchor(uint32_t now_ms) {
  anchored_ = true;
  anchor_ = now_ms;
  sent_any_ = false;
  sent_slot_ = 0;
}

uint32_t PathState::LatestSlot(uint32_t now_ms) const {
  const uint32_t off = now_ms - anchor_;
  if (off < kFastForMs) return off - off % kFastEveryMs;  // A + 250k, k = 0..39
  const uint32_t r = off - kFastForMs;
  const uint32_t burst = kFastForMs + (r / kSlowEveryMs) * kSlowEveryMs;  // A + 10,000 + 5,000j
  const uint32_t in = r % kSlowEveryMs;
  const uint32_t last_b = (kBurst - 1) * kBurstGapMs;  // the burst's last slot: +500
  return burst + (in >= last_b ? last_b : in - in % kBurstGapMs);
}

void PathState::OnIntroduced(const np::rules::Endpoint& ep, bool usable, uint32_t now_ms) {
  if (introduced_ && ep == ep_ && usable == usable_) return;  // the same MEMBERS again: nothing changes (F9)
  introduced_ = true;
  ep_ = ep;
  usable_ = usable;
  if (path_ == Path::kDirect) ++fallbacks_;
  path_ = Path::kRelay;
  answers_.clear();
  if (usable) {
    Anchor(now_ms);
  } else {
    anchored_ = false;  // no probe and no answer counts until a later usable introduction
    sent_any_ = false;
  }
}

void PathState::OnDirectAnswer(uint32_t now_ms, bool allow_switch) {
  if (!anchored_) return;  // no anchor: not fresh
  answers_.push_back(now_ms);
  while (answers_.size() > kSwitchAnswers) answers_.pop_front();
  if (path_ == Path::kDirect) {
    last_direct_ = now_ms;
    return;
  }
  if (allow_switch && answers_.size() == kSwitchAnswers &&
      uint32_t(answers_.back() - answers_.front()) < kSwitchWithinMs) {
    path_ = Path::kDirect;
    ++switches_;
    last_direct_ = now_ms;
  }
}

void PathState::OnDirectTraffic(uint32_t now_ms) {
  // Valid authenticated direct game traffic proves the path is still alive even when the shared probe cap throttles
  // probes in a busy room. Never switches kRelay -> kDirect (that still requires 3 fresh direct probe answers).
  if (path_ == Path::kDirect) last_direct_ = now_ms;
}

void PathState::OnTick(uint32_t now_ms) {
  if (path_ != Path::kDirect) return;
  if (uint32_t(now_ms - last_direct_) >= kSilenceMs) {
    path_ = Path::kRelay;
    ++fallbacks_;
    answers_.clear();
    Anchor(now_ms);  // ruling F1: a fast phase again, so a path that came back can switch again
  }
}

Path PathState::Current() const { return path_; }

bool PathState::EndpointUsable() const { return usable_; }

const np::rules::Endpoint& PathState::endpoint() const { return ep_; }

bool PathState::ShouldProbeDirect(uint32_t now_ms) const {
  if (!anchored_ || path_ != Path::kRelay) return false;
  const uint32_t d = LatestSlot(now_ms);
  return !sent_any_ || d > sent_slot_;
}

void PathState::OnDirectProbeSent(uint32_t now_ms) {
  if (!anchored_) return;
  sent_any_ = true;
  sent_slot_ = LatestSlot(now_ms);
}

uint32_t PathState::Switches() const { return switches_; }

uint32_t PathState::FallBacks() const { return fallbacks_; }

}  // namespace doa4::rpo
