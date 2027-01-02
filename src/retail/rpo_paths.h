// Real online, milestone 1, Phase 6: the per-member path state of the room carrier (plan Task 24, split 24a; rulings
// F1-F4, F9, F15 of the Phase 6 pre-flight). Each room member is reached on one of two paths: kRelay (wrapped through
// the server, always works) or kDirect (to the member's own MEMBERS endpoint, after a punch). This file decides which,
// and when a direct probe is due; the carrier (24b) sends, receives and counts.
//
// - EndpointUsable: never port 0, 0.0.0.0/8, 169.254.0.0/16 (link-local), 224.0.0.0/4 (multicast) or 240.0.0.0/4
//   (reserved, includes 255.255.255.255); 10.0.0.0/8, 172.16.0.0/12, 192.168.0.0/16 and 127.0.0.0/8 only with
//   allow_private (DOA4_RPO_ALLOW_PRIVATE=1, the local pair's test mode); everything else is usable.
// - SendCap: a send at now is allowed while fewer than `limit` recorded sends s have now - s < window_ms (the window
//   (now - window, now]); Allow does not record, Record does. The carrier holds one per member (kDirectCapPerMember,
//   4 per 1000 ms) and one for all members (kDirectCapTotal, 32 per 1000 ms) and sends a direct probe only when both
//   allow it.
// - PathState, one per member:
//   - Introduction (OnIntroduced, from MEMBERS): the same endpoint and verdict as last time changes nothing; another
//     one goes back to kRelay (a kDirect -> kRelay change counts as a fall-back), forgets every answer and, when
//     usable, anchors the fast phase at that moment; an unusable endpoint gets no probe and no switch until a later
//     usable introduction.
//   - Schedule (ShouldProbeDirect, on kRelay only): slots at anchor + 250k ms for k = 0..39 (kFastEveryMs for
//     kFastForMs), then bursts at anchor + 10000 + 5000j + 250b for b = 0, 1, 2 (kSlowEveryMs, kBurst, kBurstGapMs).
//     Due when the latest slot at or before now was not yet marked by OnDirectProbeSent: a late send does not move
//     later slots, and a missed slot is never sent twice nor queued behind the next one. On kDirect never due (the
//     carrier's 250 ms path probe goes DIRECT instead).
//   - Switch (OnDirectAnswer: a chan 2 answer that came DIRECT to a probe sent DIRECT; nothing else counts): on kRelay,
//     kDirect at the call whose answer makes the last kSwitchAnswers (3) fresh answers span third - first <
//     kSwitchWithinMs (2000). Fresh = recorded after the last anchor change; with no anchor (before any usable
//     introduction) an answer is not recorded.
//   - Fall-back (OnTick): on kDirect, kRelay when now - L >= kSilenceMs (1500), L = the switch or the last answer,
//     whichever came later; it forgets every answer and anchors a new fast phase at that now (ruling F1).
//   Every time comparison is an unsigned 32-bit difference (now - t), so the clock may wrap between two events; the
//   caller passes its now values in non-decreasing order (a now older than a stamp reads as about 49 days later).
//
// Pure: no socket, no clock of its own, no lock; the carrier calls it under its own mutex.
#pragma once

#include <cstdint>
#include <deque>
#include <optional>

#include "../net/np_rules.h"

namespace doa4::rpo {

enum class Path : uint8_t { kRelay, kDirect };

bool EndpointUsable(const np::rules::Endpoint& ep, bool allow_private);

class SendCap {
 public:
  SendCap(uint32_t limit, uint32_t window_ms);
  bool Allow(uint32_t now_ms) const;
  void Record(uint32_t now_ms);

 private:
  uint32_t limit_;
  uint32_t window_ms_;
  std::deque<uint32_t> sent_;  // the last `limit_` records at most, oldest first
};
inline constexpr uint32_t kDirectCapPerMember = 4;  // per member, window 1000 ms
inline constexpr uint32_t kDirectCapTotal = 32;     // all members together, window 1000 ms (the carrier's)
inline constexpr uint32_t kDirectCapWindowMs = 1000;
// Keep a member on RELAY instead of switching to DIRECT when both paths have fresh median RTTs and DIRECT is at least
// this much slower than RELAY (avoids forcing suboptimal direct routes that add 15-30 ms of extra ping).
inline constexpr uint32_t kDirectWorseThanRelayMarginMs = 15;

// True when switching to DIRECT is acceptable given the current fresh median RTTs on both paths.
bool ShouldPreferDirectOverRelay(std::optional<uint32_t> direct_rtt_ms, std::optional<uint32_t> relay_rtt_ms);

class PathState {  // one per room member; the carrier calls it under its own mutex
 public:
  static constexpr uint32_t kFastEveryMs = 250;      // fast phase: one probe slot every 250 ms ...
  static constexpr uint32_t kFastForMs = 10000;      // ... for 10 s from the phase anchor
  static constexpr uint32_t kSlowEveryMs = 5000;     // slow phase: one burst every 5 s from anchor + 10,000
  static constexpr uint32_t kBurst = 3;              // slow-phase burst: 3 probe slots ...
  static constexpr uint32_t kBurstGapMs = 250;       // ... 250 ms apart (slot, +250, +500)
  static constexpr uint32_t kSwitchAnswers = 3;      // switch to kDirect on the 3rd fresh direct answer ...
  static constexpr uint32_t kSwitchWithinMs = 2000;  // ... when third - first < 2000
  static constexpr uint32_t kSilenceMs = 1500;       // fall back when now - last >= 1500

  void OnIntroduced(const np::rules::Endpoint& ep, bool usable, uint32_t now_ms);
  // A chan 2 answer received as DIRECT to a probe we sent as DIRECT (F4). When allow_switch is false while on kRelay
  // (e.g. direct median RTT is significantly worse than relay), records the answer without promoting to kDirect.
  void OnDirectAnswer(uint32_t now_ms, bool allow_switch = true);
  void OnDirectTraffic(uint32_t now_ms);  // a valid kChanGame packet received DIRECT: refreshes liveness on kDirect only
  void OnTick(uint32_t now_ms);           // applies the silence fall-back
  Path Current() const;
  bool EndpointUsable() const;  // the verdict passed at the last OnIntroduced; false before any
  const np::rules::Endpoint& endpoint() const;
  bool ShouldProbeDirect(uint32_t now_ms) const;  // schedule only: is a probe slot due and not yet sent?
  void OnDirectProbeSent(uint32_t now_ms);        // the carrier sent the due slot's probe (cap allowed it)
  uint32_t Switches() const;
  uint32_t FallBacks() const;

 private:
  void Anchor(uint32_t now_ms);
  uint32_t LatestSlot(uint32_t now_ms) const;  // the latest slot at or before now, as an offset from the anchor

  bool introduced_ = false;
  np::rules::Endpoint ep_{};
  bool usable_ = false;
  Path path_ = Path::kRelay;
  bool anchored_ = false;  // a usable introduction (or a fall-back) set anchor_
  uint32_t anchor_ = 0;
  bool sent_any_ = false;  // a slot was marked sent since the anchor
  uint32_t sent_slot_ = 0;  // that slot, as an offset from the anchor
  std::deque<uint32_t> answers_;  // the last kSwitchAnswers fresh answers, oldest first
  uint32_t last_direct_ = 0;  // L: the switch or the last answer on kDirect
  uint32_t switches_ = 0;
  uint32_t fallbacks_ = 0;
};

}  // namespace doa4::rpo
