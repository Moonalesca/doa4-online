#include "rpo_rollback.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace doa4::rpo::rb_core {

bool InputsEqualForRollback(const InputBytes& a, const InputBytes& b) {
  return std::memcmp(a.data(), b.data(), 4) == 0;
}

namespace {

void PutBe32(uint8_t* dst, uint32_t v) {
  dst[0] = static_cast<uint8_t>(v >> 24);
  dst[1] = static_cast<uint8_t>(v >> 16);
  dst[2] = static_cast<uint8_t>(v >> 8);
  dst[3] = static_cast<uint8_t>(v);
}

uint32_t LoadBe32(const uint8_t* src) {
  return (static_cast<uint32_t>(src[0]) << 24) | (static_cast<uint32_t>(src[1]) << 16) |
         (static_cast<uint32_t>(src[2]) << 8) | static_cast<uint32_t>(src[3]);
}

void AppendSuggestionMetrics(std::string& out, uint64_t sent, uint64_t recv, uint64_t used, uint64_t hit,
                             uint64_t miss, uint64_t late_diff) {
  if (sent == 0 && recv == 0 && used == 0) return;
  char sug[160];
  std::snprintf(sug, sizeof sug, " sug=%llu/%llu/%llu(%llu/%llu,late=%llu)",
                static_cast<unsigned long long>(sent), static_cast<unsigned long long>(recv),
                static_cast<unsigned long long>(used), static_cast<unsigned long long>(hit),
                static_cast<unsigned long long>(miss), static_cast<unsigned long long>(late_diff));
  out += sug;
}

uint32_t EncodeStickOctant(int16_t x, int16_t y, int16_t dz, int16_t rad) {
  const int32_t xi = x;
  const int32_t yi = y;
  const int32_t dzi = dz;
  if (-dzi <= xi && xi <= dzi && -dzi <= yi && yi <= dzi) return 0u;
  const int64_t x64 = xi;
  const int64_t y64 = yi;
  const int64_t r64 = rad;
  if (y64 * y64 + x64 * x64 <= r64 * r64) return 0u;
  if (yi == 0) return xi < 0 ? 0x04000000u : 0x08000000u;

  const double d = -(static_cast<double>(xi) / static_cast<double>(yi));
  uint32_t bits = 0u;
  if (yi < 0) {
    if (d <= 0.41421356237309503) {
      if (d < -0.41421356237309503) bits = 0x04000000u;
    } else {
      bits = 0x08000000u;
    }
    if (d <= -2.414213562373095 || 2.414213562373095 <= d) return bits;
    return bits | 0x02000000u;
  }
  if (d <= 0.41421356237309503) {
    if (d < -0.41421356237309503) bits = 0x08000000u;
  } else {
    bits = 0x04000000u;
  }
  if (d <= -2.414213562373095 || 2.414213562373095 <= d) return bits;
  return bits | 0x01000000u;
}

}  // namespace

uint32_t EncodeDoa4PadButtons(const RawPadSnapshot& raw, const PadMgrConfig& cfg, const PadBitRemapTable& remap) {
  uint32_t raw_word = static_cast<uint32_t>(raw.buttons);
  const int16_t lt = static_cast<int16_t>(raw.lt);
  const int16_t rt = static_cast<int16_t>(raw.rt);

  if (cfg.octant_mode == 0) {
    if (cfg.trig_dz < lt) raw_word |= 0x00010000u;
    if (cfg.trig_dz < rt) raw_word |= 0x00020000u;

    const int32_t ls_dz = cfg.ls_dz;
    if (static_cast<int32_t>(raw.lx) < -ls_dz) {
      raw_word |= 0x04000000u;
    } else if (ls_dz < static_cast<int32_t>(raw.lx)) {
      raw_word |= 0x08000000u;
    }
    if (static_cast<int32_t>(raw.ly) < -ls_dz) {
      raw_word |= 0x02000000u;
    } else if (ls_dz < static_cast<int32_t>(raw.ly)) {
      raw_word |= 0x01000000u;
    }

    const int32_t rs_dz = cfg.rs_dz;
    if (static_cast<int32_t>(raw.rx) < -rs_dz) {
      raw_word |= 0x40000000u;
    } else if (rs_dz < static_cast<int32_t>(raw.rx)) {
      raw_word |= 0x80000000u;
    }
    if (static_cast<int32_t>(raw.ry) < -rs_dz) {
      raw_word |= 0x20000000u;
    } else if (rs_dz < static_cast<int32_t>(raw.ry)) {
      raw_word |= 0x10000000u;
    }
  } else {
    if (cfg.trig_dz < lt && cfg.lt_dz2 < lt) raw_word |= 0x00010000u;
    if (cfg.trig_dz < rt && cfg.rt_dz2 < rt) raw_word |= 0x00020000u;
    const uint32_t ls_bits = EncodeStickOctant(raw.lx, raw.ly, cfg.ls_dz, cfg.ls_rad);
    const uint32_t rs_bits = EncodeStickOctant(raw.rx, raw.ry, cfg.rs_dz, cfg.rs_rad);
    raw_word = ((rs_bits & 0x0FFFFFFFu) << 4) | ls_bits | raw_word;
  }

  uint32_t out = 0u;
  for (const PadBitRemapPair& pair : remap) {
    if ((raw_word & pair.in_mask) != 0u) out |= pair.out_mask;
  }
  return out;
}

uint16_t OppositeDpadMask(uint16_t buttons) {
  uint16_t opp = 0u;
  if ((buttons & 0x0001u) != 0u) opp |= 0x0002u;
  if ((buttons & 0x0002u) != 0u) opp |= 0x0001u;
  if ((buttons & 0x0004u) != 0u) opp |= 0x0008u;
  if ((buttons & 0x0008u) != 0u) opp |= 0x0004u;
  return opp;
}

void MidframeTapMirror::Reset(uint16_t initial_buttons) {
  prev_ = initial_buttons;
  latched_ = 0u;
}

uint16_t MidframeTapMirror::Step(uint16_t cur_buttons) {
  const uint16_t newly_pressed = static_cast<uint16_t>(cur_buttons & static_cast<uint16_t>(~prev_));
  const uint16_t keep_mask = static_cast<uint16_t>(~OppositeDpadMask(cur_buttons));
  latched_ = static_cast<uint16_t>((latched_ & keep_mask) | newly_pressed);
  prev_ = cur_buttons;
  return static_cast<uint16_t>(cur_buttons | latched_);
}

void RelaySuggestionBudget::Reset() {
  tokens_ = 3.0;
  last_us_ = 0;
  has_last_ = false;
}

bool RelaySuggestionBudget::Allow(int64_t now_us, size_t relay_target_count) {
  if (relay_target_count != 1u) return false;
  if (!has_last_) {
    has_last_ = true;
    last_us_ = now_us;
  } else if (now_us > last_us_) {
    const double dt_us = static_cast<double>(now_us - last_us_);
    tokens_ = std::min(3.0, tokens_ + dt_us * 25.0 / 1000000.0);
    last_us_ = now_us;
  }
  if (tokens_ < 1.0) return false;
  tokens_ -= 1.0;
  return true;
}

int ComputeFramePaceUs(uint32_t local_tick, std::span<const PeerPaceSample> peers, uint32_t delay, float* ema_ahead) {
  if (peers.empty() || ema_ahead == nullptr) return 0;
  for (const PeerPaceSample& p : peers) {
    if (p.max_remote_frame == 0) return 0;
  }
  for (const PeerPaceSample& p : peers) {
    if (!p.rtt_ms.has_value()) return 16667;
  }
  float raw_ahead = -1e9f;
  for (const PeerPaceSample& p : peers) {
    const double est_remote_tick = static_cast<double>(p.max_remote_frame) - static_cast<double>(delay);
    const double one_way_frames = static_cast<double>(*p.rtt_ms) / 33.3333333333;
    const float peer_ahead = static_cast<float>(static_cast<double>(local_tick) - est_remote_tick - one_way_frames);
    if (peer_ahead > raw_ahead) raw_ahead = peer_ahead;
  }
  const float smoothed = 0.85f * (*ema_ahead) + 0.15f * raw_ahead;
  *ema_ahead = smoothed;
  // Synced peers sit inside (-0.45f, +0.80f) due to integer-frame quantization of max_remote_frame.
  // - Behind (<= -0.75f): 16,000 us catch-up (~62.5 Hz).
  // - Mildly behind (-0.75f, -0.45f]: gentle catch-up (16,367..16,617 us, ~60.2-61.1 Hz, never below 60 FPS) so a
  //   1-frame round-transition hitch does not leave the match asymmetrically split for entire rounds.
  // - Multi-peer Tag (peers.size() > 1): keep the wide +2.50f upper deadband so multi-peer variance never drops below
  //   60 FPS; 1v1 adds an imperceptible micro-brake (+30..+125 us, >= 59.55 Hz) at [+0.65f, +2.50f) so a peer sitting
  //   ~0.7-1.0 frame ahead of a 60 Hz-locked opponent still converges cleanly without mutual braking among synced peers
  //   (since ahead_A + ahead_B ~ 0, both peers cannot simultaneously reach +0.65f).
  if (smoothed <= -0.75f) return 16000;
  if (smoothed <= -0.45f) {
    const int shave = std::clamp(static_cast<int>(std::lround((-0.45 - static_cast<double>(smoothed)) * 1000.0)), 50, 300);
    return 16667 - shave;
  }
  if (peers.size() == 1) {
    if (smoothed < 0.65f) return 16667;
    if (smoothed < 2.50f) {
      const int micro =
          std::clamp(30 + static_cast<int>(std::lround((static_cast<double>(smoothed) - 0.65) * 52.0)), 30, 125);
      return 16667 + micro;
    }
    const int extra = std::clamp(125 + static_cast<int>(std::lround((static_cast<double>(smoothed) - 2.50) * 250.0)), 125, 500);
    return 16667 + extra;
  }
  if (smoothed < 2.50f) return 16667;
  const int extra = std::clamp(static_cast<int>(std::lround((static_cast<double>(smoothed) - 2.50) * 250.0)), 0, 500);
  return 16667 + extra;
}

int ComputeFramePaceUs(uint32_t local_tick, uint32_t min_remote_max_frame, uint32_t delay,
                       std::optional<uint32_t> max_rtt_ms, float* ema_ahead) {
  const PeerPaceSample sample{min_remote_max_frame, max_rtt_ms};
  return ComputeFramePaceUs(local_tick, std::span<const PeerPaceSample>(&sample, 1), delay, ema_ahead);
}

int ComputeSceneFramePaceUs(uint32_t local_tick, std::span<const PeerPaceSample> peers, uint32_t scene_lead,
                            float* ema_ahead) {
  if (peers.empty() || ema_ahead == nullptr) return 0;
  for (const PeerPaceSample& p : peers) {
    if (p.max_remote_frame == 0) return 0;
  }
  for (const PeerPaceSample& p : peers) {
    if (!p.rtt_ms.has_value()) return 16667;
  }
  float raw_ahead = -1e9f;
  for (const PeerPaceSample& p : peers) {
    const double est_remote_tick = static_cast<double>(p.max_remote_frame) - static_cast<double>(scene_lead);
    const double one_way_frames = static_cast<double>(*p.rtt_ms) / 33.3333333333;
    const float peer_ahead = static_cast<float>(static_cast<double>(local_tick) - est_remote_tick - one_way_frames);
    if (peer_ahead > raw_ahead) raw_ahead = peer_ahead;
  }
  const float smoothed = 0.85f * (*ema_ahead) + 0.15f * raw_ahead;
  *ema_ahead = smoothed;
  // Wider (-1.25f, +1.25f) deadband than fight pacing so a +/-1 frame RoomSceneLead mismatch between builds or p90
  // ping hysteresis stays locked at exact 60.000 Hz, while a 2+ frame round-reset hitch converges before FIGHT!.
  if (smoothed <= -1.50f) return 16000;
  if (smoothed <= -1.25f) {
    const int shave = std::clamp(static_cast<int>(std::lround((-1.25 - static_cast<double>(smoothed)) * 1200.0)), 50, 300);
    return 16667 - shave;
  }
  if (peers.size() == 1) {
    if (smoothed < 1.25f) return 16667;
    if (smoothed < 2.50f) {
      const int micro =
          std::clamp(30 + static_cast<int>(std::lround((static_cast<double>(smoothed) - 1.25) * 76.0)), 30, 125);
      return 16667 + micro;
    }
    const int extra =
        std::clamp(125 + static_cast<int>(std::lround((static_cast<double>(smoothed) - 2.50) * 250.0)), 125, 500);
    return 16667 + extra;
  }
  if (smoothed < 2.50f) return 16667;
  const int extra = std::clamp(static_cast<int>(std::lround((static_cast<double>(smoothed) - 2.50) * 250.0)), 0, 500);
  return 16667 + extra;
}

void PaceLeadTracker::Reset() {
  active_ = false;
  last_lead_ = 0;
  settle_ticks_ = 0;
}

bool PaceLeadTracker::Step(uint32_t pace_lead, uint32_t rtt_ms, float* ema_ahead) {
  if (!active_) {
    active_ = true;
    last_lead_ = pace_lead;
    settle_ticks_ = 0;
    return false;
  }
  if (pace_lead != last_lead_) {
    const uint32_t drain = last_lead_ > pace_lead ? (last_lead_ - pace_lead) : 0u;
    const uint32_t one_way = (rtt_ms + 33u) / 33u;
    settle_ticks_ = std::clamp<uint32_t>(drain + one_way + 1u, 2u, 16u);
    last_lead_ = pace_lead;
    if (ema_ahead) *ema_ahead = 0.0f;
  }
  if (settle_ticks_ > 0u) {
    --settle_ticks_;
    if (ema_ahead) *ema_ahead = 0.0f;
    return true;
  }
  return false;
}

double CatchupVblankRateHz(int pace_us) {
  if (pace_us <= 0 || pace_us >= 16667) return 0.0;
  const double raw_hz = 1000000.0 / static_cast<double>(pace_us);
  const double quantized = std::round(raw_hz * 4.0) / 4.0;
  return std::clamp(quantized, 60.25, 62.5);
}

int64_t AdvancePaceDeadlineUs(int64_t now_us, int target_us, int64_t* next_deadline_us) {
  if (next_deadline_us == nullptr) return 0;
  if (target_us <= 0) {
    *next_deadline_us = 0;
    return 0;
  }
  if (*next_deadline_us <= 0) {
    *next_deadline_us = now_us;
    return 0;
  }
  int64_t deadline = *next_deadline_us + static_cast<int64_t>(target_us);
  const int64_t max_catchup = 16667;
  const int64_t floor_deadline = now_us - max_catchup;
  if (deadline < floor_deadline) deadline = floor_deadline;
  if (deadline > now_us + 25000) deadline = now_us + 25000;
  *next_deadline_us = deadline;
  return deadline > now_us ? (deadline - now_us) : 0;
}

MidframePollWindow ComputeMidframePollWindow(int64_t frame_wake_us, int64_t arm_now_us, int last_pace_us) {
  const int64_t effective_pace_us = last_pace_us > 0 ? static_cast<int64_t>(last_pace_us) : 16667;
  const int64_t anchor_us = (frame_wake_us > 0 && arm_now_us >= frame_wake_us) ? frame_wake_us : arm_now_us;
  const int64_t next_frame_us = anchor_us + effective_pace_us;
  if ((next_frame_us - arm_now_us) < 5000) return MidframePollWindow{false, 0, 0};
  const int64_t span_us = std::clamp<int64_t>(effective_pace_us - 4500, 4000, 12500);
  const int64_t window_end_us = anchor_us + span_us;
  if (window_end_us <= arm_now_us + 1000) return MidframePollWindow{false, 0, 0};
  return MidframePollWindow{true, anchor_us, window_end_us};
}

SendSpan LocalSendSpan(uint32_t next_tick, uint32_t match_delay, uint32_t lead, uint32_t sent_max_tick) {
  return {std::max(next_tick + match_delay, sent_max_tick + 1u), next_tick + std::max(match_delay, lead)};
}

void SentInputs::Note(uint64_t match_id, uint32_t tick, const InputBytes& bytes) {
  if (match_id != match_id_) {
    match_id_ = match_id;
    max_tick_ = 0;
    slots_ = {};
  }
  max_tick_ = std::max(max_tick_, tick);
  slots_[tick % kTicks] = {true, tick, bytes};
}

const InputBytes* SentInputs::Find(uint64_t match_id, uint32_t tick) const {
  const Slot& s = slots_[tick % kTicks];
  return match_id == match_id_ && s.sent && s.tick == tick ? &s.bytes : nullptr;
}

InputBytes SentInputs::Keep(uint64_t match_id, uint32_t tick, const InputBytes& stored) const {
  const InputBytes* sent = Find(match_id, tick);
  return sent ? *sent : stored;
}

const InputBytes* SentInputs::AnswerAfterEnd(uint64_t match_id, uint32_t tick, uint32_t end_tick) const {
  return tick <= end_tick ? Find(match_id, tick) : nullptr;
}

void SentInputs::GiveTo(RollbackEngine& eng, uint64_t match_id, uint32_t next_tick) const {
  if (match_id != match_id_ || eng.LocalSentMaxTick() >= max_tick_) return;
  for (uint32_t t = next_tick; t <= max_tick_; ++t) {
    if (const InputBytes* sent = Find(match_id, t)) eng.RecordLocalInput(t, *sent);
  }
}

int64_t ProactiveResendCooldownUs(uint32_t max_rtt_ms) {
  return std::max<int64_t>(60000, static_cast<int64_t>(max_rtt_ms) * 1250);
}

int64_t StallResendCooldownUs(uint32_t max_rtt_ms) {
  return std::clamp<int64_t>(static_cast<int64_t>(max_rtt_ms) * 750, 50000, 90000);
}

uint32_t ProactiveResendMinAgeTicks(uint32_t max_rtt_ms, uint32_t delay, bool is_gap) {
  if (is_gap) return 2u;
  const uint32_t one_way_ticks = (max_rtt_ms + 33u) / 33u;
  const uint32_t above_delay = one_way_ticks > delay ? (one_way_ticks - delay) : 0u;
  return std::max<uint32_t>(one_way_ticks + 4u, above_delay + 5u);
}

std::string MeterLine(uint64_t match_id, uint32_t delay, uint8_t window, const MeterDelta& d, float ahead_ema,
                      int pace_us) {
  char buf[256];
  std::snprintf(buf, sizeof buf,
                "rb-meter match=%016llx delay=%u win=%u rb=%llu max_d=%u resim=%llu hit=%llu miss=%llu wstall=%llu "
                "ahead=%.2f pace_us=%d",
                static_cast<unsigned long long>(match_id), delay, static_cast<unsigned>(window),
                static_cast<unsigned long long>(d.rollbacks), d.max_depth,
                static_cast<unsigned long long>(d.resim_frames), static_cast<unsigned long long>(d.pred_hits),
                static_cast<unsigned long long>(d.pred_misses), static_cast<unsigned long long>(d.window_stalls),
                static_cast<double>(ahead_ema), pace_us);
  std::string out(buf);
  AppendSuggestionMetrics(out, d.sug_sent, d.sug_recv, d.sug_used, d.sug_hit, d.sug_miss, d.sug_late_diff);
  return out;
}

std::string SummaryLine(const MatchSummary& s) {
  const double load_avg = s.rollbacks ? (s.load_us_sum / static_cast<double>(s.rollbacks)) : 0.0;
  const double resim_avg_ms = s.rollbacks ? (s.resim_us_sum / static_cast<double>(s.rollbacks) / 1000.0) : 0.0;
  const double resim_max_ms = s.resim_us_max / 1000.0;
  char buf[320];
  std::snprintf(buf, sizeof buf,
                "rb-summary match=%016llx ticks=%u rollbacks=%llu max_depth=%u resim_frames=%llu pred_hits=%llu "
                "pred_misses=%llu window_stalls=%llu load_refused=%llu load_avg_us=%.1f load_max_us=%.1f "
                "resim_avg_ms=%.2f resim_max_ms=%.2f proactive_resends=%llu",
                static_cast<unsigned long long>(s.match_id), s.ticks, static_cast<unsigned long long>(s.rollbacks),
                s.max_depth, static_cast<unsigned long long>(s.resim_frames),
                static_cast<unsigned long long>(s.pred_hits), static_cast<unsigned long long>(s.pred_misses),
                static_cast<unsigned long long>(s.window_stalls), static_cast<unsigned long long>(s.load_refused),
                load_avg, s.load_us_max, resim_avg_ms, resim_max_ms,
                static_cast<unsigned long long>(s.proactive_resends));
  std::string out(buf);
  AppendSuggestionMetrics(out, s.sug_sent, s.sug_recv, s.sug_used, s.sug_hit, s.sug_miss, s.sug_late_diff);
  return out;
}

void RollbackEngine::Reset() {
  active_ = false;
  match_id_ = 0;
  ResetMatchState();
}

void RollbackEngine::ResetMatchState() {
  member_count_ = 0;
  local_index_ = 0;
  delay_ = 1;
  window_ = 0;
  for (auto& p : participants_) p = Participant{};
  confirmed_tick_ = 0;
  local_sent_max_tick_ = 0;
  has_mispred_ = false;
  earliest_mispred_tick_ = 0;
  resim_active_ = false;
  resim_next_tick_ = 0;
  resim_target_tick_ = 0;
  resim_first_frame_ = false;
  has_last_saved_cut_ = false;
  last_saved_cut_key_ = -1;
  round_fallback_ = false;
  load_held_ = false;
  load_refused_us_ = 0;
  summary_ = MatchSummary{};
  meter_ = MeterDelta{};
}

std::optional<MatchSummary> RollbackEngine::SyncMatch(uint64_t match_id, uint32_t state, uint32_t member_count,
                                                      const uint64_t xuids[kMaxParticipants], uint32_t local_index,
                                                      uint32_t delay, uint8_t window) {
  std::optional<MatchSummary> finished;
  const bool valid_match = (state == 3u && match_id != 0u && member_count >= 2u && member_count <= kMaxParticipants &&
                            local_index < member_count);
  if (!valid_match) {
    if (active_) {
      if (summary_.ticks > 0 || summary_.rollbacks > 0) finished = summary_;
      active_ = false;
      match_id_ = 0;
      ResetMatchState();
    }
    return finished;
  }

  const uint8_t clamped_win = window > kMaxWindow ? kMaxWindow : window;
  if (!active_ || match_id != match_id_) {
    if (active_ && (summary_.ticks > 0 || summary_.rollbacks > 0)) finished = summary_;
    ResetMatchState();
    ++epoch_;
    if (epoch_ == 0) epoch_ = 1;
    active_ = true;
    match_id_ = match_id;
    member_count_ = member_count;
    local_index_ = local_index;
    for (uint32_t i = 0; i < member_count_; ++i) participants_[i].xuid = xuids[i];
    summary_.match_id = match_id;
    // Mirror DOA4 match_InitPeerMask (0x8242BA90): for delay >= 2, ticks 1..delay-1 are pre-confirmed neutral
    // (0x830C5584[1..delay-1] = 0x0F, ring bytes = 0); peers' first transmitted packet is frame = 0 + delay.
    // For delay == 0 or 1, no ticks are pre-confirmed.
    if (delay >= 2u) {
      const uint32_t pre_max = std::min<uint32_t>(delay - 1u, kHistoryTicks - 1u);
      for (uint32_t t = 1; t <= pre_max; ++t) {
        for (uint32_t i = 0; i < member_count_; ++i) {
          Slot& s = participants_[i].ring[t & kHistoryMask];
          s.has_real = true;
          s.real_tick = t;
          s.real_bytes = InputBytes{};
        }
      }
      confirmed_tick_ = pre_max;
    }
  }
  delay_ = delay;
  window_ = clamped_win;
  return finished;
}

int RollbackEngine::FindParticipant(uint64_t xuid) const {
  if (xuid == 0) return -1;
  for (uint32_t i = 0; i < member_count_; ++i) {
    if (participants_[i].xuid == xuid) return static_cast<int>(i);
  }
  return -1;
}

bool RollbackEngine::HasRealInput(uint32_t participant_index, uint32_t tick) const {
  if (!active_ || participant_index >= member_count_) return false;
  const Slot& s = participants_[participant_index].ring[tick & kHistoryMask];
  return s.has_real && s.real_tick == tick;
}

bool RollbackEngine::HasAllRemoteReal(uint32_t tick) const {
  if (!active_ || member_count_ < 2) return false;
  for (uint32_t i = 0; i < member_count_; ++i) {
    if (i == local_index_) continue;
    const Slot& s = participants_[i].ring[tick & kHistoryMask];
    if (!s.has_real || s.real_tick != tick) return false;
  }
  return true;
}

bool RollbackEngine::GetRealInput(uint32_t participant_index, uint32_t tick, InputBytes* out) const {
  if (!active_ || participant_index >= member_count_ || out == nullptr) return false;
  const Slot& s = participants_[participant_index].ring[tick & kHistoryMask];
  if (!s.has_real || s.real_tick != tick) return false;
  *out = s.real_bytes;
  return true;
}

void RollbackEngine::RecordLocalInput(uint32_t tick, const InputBytes& bytes) {
  if (!active_ || local_index_ >= member_count_) return;
  Participant& me = participants_[local_index_];
  Slot& s = me.ring[tick & kHistoryMask];
  s.has_real = true;
  s.real_tick = tick;
  s.real_bytes = bytes;
  if (tick > local_sent_max_tick_) local_sent_max_tick_ = tick;
  AdvanceConfirmedTick();
}

bool RollbackEngine::GetLocalInput(uint32_t tick, InputBytes* out) const {
  if (!active_ || local_index_ >= member_count_ || out == nullptr) return false;
  const Slot& s = participants_[local_index_].ring[tick & kHistoryMask];
  if (!s.has_real || s.real_tick != tick) return false;
  *out = s.real_bytes;
  return true;
}

void RollbackEngine::OnRemoteInput(uint64_t match_id, uint64_t sender_xuid, uint32_t tick, const InputBytes& bytes,
                                   int64_t now_us) {
  if (!active_ || match_id != match_id_) return;
  const int idx = FindParticipant(sender_xuid);
  if (idx < 0 || static_cast<uint32_t>(idx) == local_index_) return;

  Participant& p = participants_[static_cast<size_t>(idx)];
  if (tick > p.max_remote_frame) {
    p.max_remote_frame = tick;
    if (now_us > 0) p.last_remote_advance_us = now_us;
  }

  Slot& s = p.ring[tick & kHistoryMask];
  if (s.has_real && s.real_tick >= tick) return;  // already received, or a packet so late that its slot holds a newer tick
  s.has_real = true;
  s.real_tick = tick;
  s.real_bytes = bytes;

  if (!p.has_last_confirmed || tick >= p.last_confirmed_tick) {
    p.has_last_confirmed = true;
    p.last_confirmed_tick = tick;
    p.last_confirmed_bytes = bytes;
  }

  if (s.has_used && s.used_tick == tick && s.used_predicted) {
    s.used_predicted = false;
    const bool hit = InputsEqualForRollback(s.used_bytes, bytes);
    if (hit) {
      ++summary_.pred_hits;
      ++meter_.pred_hits;
    } else {
      ++summary_.pred_misses;
      ++meter_.pred_misses;
      if (!round_fallback_ && (!has_mispred_ || tick < earliest_mispred_tick_)) {
        has_mispred_ = true;
        earliest_mispred_tick_ = tick;
      }
    }
    if (s.used_from_sug) {
      s.used_from_sug = false;
      if (hit) {
        ++summary_.sug_hit;
        ++meter_.sug_hit;
      } else {
        ++summary_.sug_miss;
        ++meter_.sug_miss;
      }
    }
  }
  AdvanceConfirmedTick();
}

void RollbackEngine::NoteSuggestionsSent(uint32_t count) {
  if (!active_) return;
  summary_.sug_sent += count;
  meter_.sug_sent += count;
}

void RollbackEngine::OnRemoteSuggestion(uint32_t match_key, uint64_t sender_xuid, uint32_t tick, uint32_t pad_buttons,
                                        uint8_t seq) {
  if (!active_ || match_key != SuggestionMatchKey(match_id_) || seq == 0u) return;
  const int idx = FindParticipant(sender_xuid);
  if (idx < 0 || static_cast<uint32_t>(idx) == local_index_) return;

  Participant& p = participants_[static_cast<size_t>(idx)];
  if (tick <= confirmed_tick_) return;
  if (p.has_last_confirmed && tick <= p.last_confirmed_tick) return;
  if ((tick - confirmed_tick_) > kHistoryTicks / 2u) return;

  Slot& s = p.ring[tick & kHistoryMask];
  if (s.has_real && s.real_tick == tick) return;
  if (s.has_sug && s.sug_tick == tick && seq <= s.sug_seq) return;

  s.has_sug = true;
  s.sug_tick = tick;
  s.sug_seq = seq;
  s.sug_buttons = pad_buttons;

  ++summary_.sug_recv;
  ++meter_.sug_recv;

  if (s.has_used && s.used_tick == tick && s.used_predicted) {
    if (pad_buttons != LoadBe32(s.used_bytes.data())) {
      ++summary_.sug_late_diff;
      ++meter_.sug_late_diff;
    }
  }
}

void RollbackEngine::AdvanceConfirmedTick() {
  if (!active_ || member_count_ < 2) return;
  for (;;) {
    const uint32_t next = confirmed_tick_ + 1;
    bool all_have = true;
    for (uint32_t i = 0; i < member_count_; ++i) {
      const Slot& s = participants_[i].ring[next & kHistoryMask];
      if (!s.has_real || s.real_tick != next) {
        all_have = false;
        break;
      }
    }
    if (!all_have) break;
    confirmed_tick_ = next;
  }
}

std::optional<RollbackPlan> RollbackEngine::CheckRollback(uint32_t current_tick) const {
  if (!active_ || !has_mispred_) return std::nullopt;
  if (earliest_mispred_tick_ == 0 || earliest_mispred_tick_ > current_tick) return std::nullopt;
  RollbackPlan plan;
  plan.load_cut_tick = earliest_mispred_tick_ - 1;
  plan.first_resim_tick = earliest_mispred_tick_;
  plan.target_tick = current_tick;
  plan.depth = current_tick - earliest_mispred_tick_ + 1;
  return plan;
}

void RollbackEngine::BeginResim(const RollbackPlan& plan) {
  load_held_ = false;
  has_mispred_ = false;
  earliest_mispred_tick_ = 0;
  resim_active_ = true;
  resim_next_tick_ = plan.first_resim_tick;
  resim_target_tick_ = plan.target_tick;
  resim_first_frame_ = true;

  // Invalidate recorded `used` markers for ticks >= first_resim_tick so re-sim repopulates them cleanly.
  for (uint32_t i = 0; i < member_count_; ++i) {
    for (uint32_t t = plan.first_resim_tick; t <= plan.target_tick; ++t) {
      Slot& s = participants_[i].ring[t & kHistoryMask];
      if (s.has_used && s.used_tick == t) {
        s.has_used = false;
        s.used_predicted = false;
        s.used_from_sug = false;
      }
    }
  }

  // The load restored the savestate at load_cut_tick (which is already in the savestate ring).
  NoteCutSaved(MakeCutKey(epoch_, plan.load_cut_tick));

  ++summary_.rollbacks;
  if (plan.depth > summary_.max_depth) summary_.max_depth = plan.depth;
  ++meter_.rollbacks;
  if (plan.depth > meter_.max_depth) meter_.max_depth = plan.depth;
}

void RollbackEngine::CompleteResimTick() {
  if (!resim_active_) return;
  ++summary_.resim_frames;
  ++meter_.resim_frames;
  if (resim_next_tick_ >= resim_target_tick_) {
    resim_active_ = false;
    resim_first_frame_ = false;
  } else {
    ++resim_next_tick_;
  }
}

void RollbackEngine::AbortResim() {
  resim_active_ = false;
  resim_first_frame_ = false;
}

bool RollbackEngine::HasPredictedBefore(uint32_t tick) const {
  if (!active_ || member_count_ < 2 || tick <= confirmed_tick_ + 1u) return false;
  const uint32_t end_t = tick - 1u;
  const uint32_t start_t =
      (end_t - confirmed_tick_ > kHistoryTicks) ? (end_t - kHistoryTicks + 1u) : (confirmed_tick_ + 1u);
  for (uint32_t t = start_t; t <= end_t; ++t) {
    for (uint32_t i = 0; i < member_count_; ++i) {
      if (i == local_index_) continue;
      const Slot& s = participants_[i].ring[t & kHistoryMask];
      if (s.has_used && s.used_tick == t && s.used_predicted && (!s.has_real || s.real_tick != t)) {
        return true;
      }
    }
  }
  return false;
}

StepDecision RollbackEngine::PrepareTickInputs(uint32_t tick, bool allow_predict,
                                               std::array<InputBytes, kMaxParticipants>& out_inputs,
                                               bool* out_used_prediction, bool count_stall) {
  if (out_used_prediction) *out_used_prediction = false;
  if (!active_ || member_count_ < 2) return StepDecision::kWaitLockstep;
  if (load_held_) return StepDecision::kWaitWindow;

  bool all_real = true;
  for (uint32_t i = 0; i < member_count_; ++i) {
    if (i == local_index_) continue;
    const Slot& s = participants_[i].ring[tick & kHistoryMask];
    if (!s.has_real || s.real_tick != tick) {
      all_real = false;
      break;
    }
  }

  // If a misprediction was just detected (e.g. during DrainCarrierInputsLocked in OnMatchStepPre),
  // AdvanceConfirmedTick() may have moved confirmed_tick_ past earliest_mispred_tick_. Stall ONLY when
  // advancing `tick` would push rollback depth past `window_` (tick - earliest_mispred_tick_ + 1 > window_),
  // avoiding unnecessary frame stalls for shallow (depth <= window_) mispredictions while guaranteeing depth <= window_.
  if (!resim_active_ && !round_fallback_ && has_mispred_ && window_ > 0 && tick >= earliest_mispred_tick_ &&
      (tick - earliest_mispred_tick_) >= window_) {
    if (count_stall) NoteWindowStall();
    return StepDecision::kWaitWindow;
  }

  // Never advance beyond confirmed_tick_ + window_ while an earlier predicted tick is still unconfirmed,
  // even when `tick` itself already arrived out-of-order (`all_real == true`). Otherwise rollback depth
  // exceeds `window_` and evicts `confirmed_tick_` from the 20-frame savestate ring.
  if (!resim_active_ && !round_fallback_ && window_ > 0 && tick > confirmed_tick_ &&
      (tick - confirmed_tick_) > window_) {
    if (HasPredictedBefore(tick)) {
      if (count_stall) NoteWindowStall();
      return StepDecision::kWaitWindow;
    }
    if (!all_real && allow_predict) {
      if (count_stall) NoteWindowStall();
      return StepDecision::kWaitLockstep;
    }
  }

  if (!all_real) {
    if (!allow_predict || window_ == 0) return StepDecision::kWaitLockstep;
  }

  bool used_pred = false;
  for (uint32_t i = 0; i < member_count_; ++i) {
    Participant& p = participants_[i];
    Slot& s = p.ring[tick & kHistoryMask];
    if (s.has_real && s.real_tick == tick) {
      out_inputs[i] = s.real_bytes;
      s.has_used = true;
      s.used_tick = tick;
      s.used_bytes = s.real_bytes;
      s.used_predicted = false;
      s.used_from_sug = false;
    } else if (i == local_index_) {
      // Early startup ticks (tick <= delay) before first local send carry neutral bytes.
      out_inputs[i] = InputBytes{};
      s.has_used = true;
      s.used_tick = tick;
      s.used_bytes = out_inputs[i];
      s.used_predicted = false;
      s.used_from_sug = false;
    } else {
      // Predict from exact-tick suggestion, newest earlier unconfirmed suggestion in the ring
      // (scanning backwards so an out-of-order suggestion for tick+1 never hides tick-1), or latest
      // confirmed real input.
      InputBytes pred{};
      bool from_sug = false;
      if (s.has_sug && s.sug_tick == tick) {
        PutBe32(pred.data(), s.sug_buttons);
        from_sug = true;
      } else {
        const uint32_t floor_tick =
            p.has_last_confirmed ? std::max(p.last_confirmed_tick, confirmed_tick_) : confirmed_tick_;
        if (tick > floor_tick + 1u) {
          const uint32_t max_back = std::min<uint32_t>(tick - floor_tick, kHistoryTicks);
          for (uint32_t back = 1u; back < max_back; ++back) {
            const uint32_t cand_tick = tick - back;
            const Slot& cs = p.ring[cand_tick & kHistoryMask];
            if (cs.has_sug && cs.sug_tick == cand_tick) {
              PutBe32(pred.data(), cs.sug_buttons);
              from_sug = true;
              break;
            }
          }
        }
        if (!from_sug) {
          pred = p.has_last_confirmed ? p.last_confirmed_bytes : InputBytes{};
        }
      }
      out_inputs[i] = pred;
      s.has_used = true;
      s.used_tick = tick;
      s.used_bytes = pred;
      s.used_predicted = true;
      s.used_from_sug = from_sug;
      if (from_sug && !(s.sug_used_counted && s.sug_used_counted_tick == tick)) {
        s.sug_used_counted = true;
        s.sug_used_counted_tick = tick;
        ++summary_.sug_used;
        ++meter_.sug_used;
      }
      used_pred = true;
    }
  }

  if (out_used_prediction) *out_used_prediction = used_pred;
  return used_pred ? StepDecision::kAdvancePredicted : StepDecision::kAdvanceReal;
}

void RollbackEngine::NoteWindowStall() {
  ++summary_.window_stalls;
  ++meter_.window_stalls;
}

uint32_t RollbackEngine::MinRemoteMaxFrame() const {
  if (!active_ || member_count_ < 2) return 0;
  uint32_t min_f = UINT32_MAX;
  for (uint32_t i = 0; i < member_count_; ++i) {
    if (i == local_index_) continue;
    if (participants_[i].max_remote_frame < min_f) min_f = participants_[i].max_remote_frame;
  }
  return min_f == UINT32_MAX ? 0u : min_f;
}

uint32_t RollbackEngine::ParticipantMaxRemoteFrame(uint32_t participant_index) const {
  if (!active_ || participant_index >= member_count_) return 0;
  return participants_[participant_index].max_remote_frame;
}

void RollbackEngine::ClearPredictedMarkers() {
  for (uint32_t i = 0; i < member_count_; ++i) {
    for (Slot& s : participants_[i].ring) {
      s.used_predicted = false;
      s.used_from_sug = false;
    }
  }
}

LoadRefusal RollbackEngine::NoteLoadRefused(int64_t now_us, bool can_retry) {
  if (!load_held_) {
    load_refused_us_ = now_us;
    ++summary_.load_refused;
  }
  load_held_ = can_retry && now_us - load_refused_us_ < kLoadRetryLimitUs;
  if (load_held_) return LoadRefusal::kRetry;
  round_fallback_ = true;
  has_mispred_ = false;
  earliest_mispred_tick_ = 0;
  AbortResim();
  ClearPredictedMarkers();
  return LoadRefusal::kGaveUp;
}

void RollbackEngine::ClearRoundFallback() {
  // Called whenever the fight state turns to "round", which a rolled-back knockout does too. Without a fallback there is
  // nothing stale to drop: the markers and the pending misprediction belong to live predictions, and losing them loses
  // the rollback that corrects them.
  if (!round_fallback_) return;
  round_fallback_ = false;
  has_mispred_ = false;
  earliest_mispred_tick_ = 0;
  ClearPredictedMarkers();
}

bool RollbackEngine::NeedsProactiveResend(uint32_t current_tick, uint32_t min_age_ticks, int64_t now_us,
                                          int64_t cooldown_us, uint32_t* out_participant_idx, uint32_t* out_tick,
                                          uint32_t stall_min_age_ticks, int64_t trailing_quiet_us) {
  if (!active_ || member_count_ < 2 || current_tick <= confirmed_tick_) return false;
  // At the rollback window edge, yield to CollectMissingTicksForStall (OnMatchStepPre) so it issues a
  // multi-tick both-paths burst instead of OnFrameHead sending a single-tick single-path request first.
  if (window_ > 0 && (current_tick - confirmed_tick_) >= window_) return false;
  const uint32_t first_unconfirmed = confirmed_tick_ + 1u;
  if (current_tick < first_unconfirmed + min_age_ticks) return false;
  const uint32_t effective_stall_age = stall_min_age_ticks > min_age_ticks ? stall_min_age_ticks : min_age_ticks;
  for (uint32_t i = 0; i < member_count_; ++i) {
    if (i == local_index_) continue;
    Participant& p = participants_[i];
    // Find earliest missing tick in [first_unconfirmed .. current_tick - min_age_ticks] for this participant.
    const uint32_t max_req = current_tick - min_age_ticks;
    for (uint32_t t = first_unconfirmed; t <= max_req; ++t) {
      const Slot& s = p.ring[t & kHistoryMask];
      if (s.has_real && s.real_tick == t) continue;
      // Distinguish confirmed out-of-order packet loss (a newer frame > t already arrived) from a trailing-head
      // peer stall (no frame > t yet), requiring the longer stall age for the latter to avoid futile resend storms.
      const bool is_gap = p.max_remote_frame > t;
      const uint32_t req_age = is_gap ? min_age_ticks : effective_stall_age;
      if (current_tick < t + req_age) break;
      if (!is_gap && trailing_quiet_us > 0 && p.last_remote_advance_us > 0 &&
          (now_us <= p.last_remote_advance_us || (now_us - p.last_remote_advance_us) < trailing_quiet_us)) {
        break;  // peer frontier is actively advancing sequentially (slow-FPS stream, not a blackout)
      }
      if (p.last_resend_tick == t && p.last_resend_us > 0 && (now_us - p.last_resend_us) < cooldown_us) {
        break;  // already requested this participant's earliest missing tick recently
      }
      p.last_resend_tick = t;
      p.last_resend_us = now_us;
      ++summary_.proactive_resends;
      if (out_participant_idx) *out_participant_idx = i;
      if (out_tick) *out_tick = t;
      return true;
    }
  }
  return false;
}

size_t RollbackEngine::CollectMissingTicksForStall(uint32_t current_tick, int64_t now_us, int64_t cooldown_us,
                                                   std::span<StallResendReq> out, bool* out_any_gap,
                                                   int64_t trailing_quiet_us) {
  if (out_any_gap) *out_any_gap = false;
  if (!active_ || member_count_ < 2 || current_tick <= confirmed_tick_ || out.empty()) return 0;
  const uint32_t first_unconfirmed = confirmed_tick_ + 1u;
  const uint32_t scan_end = std::min<uint32_t>(current_tick, first_unconfirmed + kMaxWindow - 1u);
  size_t count = 0;
  for (uint32_t i = 0; i < member_count_ && count < out.size(); ++i) {
    if (i == local_index_) continue;
    Participant& p = participants_[i];
    uint32_t earliest_missing = 0;
    for (uint32_t t = first_unconfirmed; t <= scan_end; ++t) {
      const Slot& s = p.ring[t & kHistoryMask];
      if (!s.has_real || s.real_tick != t) {
        earliest_missing = t;
        break;
      }
    }
    if (earliest_missing == 0) continue;
    const bool is_gap = p.max_remote_frame > earliest_missing;
    if (out_any_gap && is_gap) *out_any_gap = true;
    if (!is_gap && trailing_quiet_us > 0 && p.last_remote_advance_us > 0 &&
        (now_us <= p.last_remote_advance_us || (now_us - p.last_remote_advance_us) < trailing_quiet_us)) {
      continue;  // peer frontier is actively advancing sequentially (slow-FPS stream, not a blackout)
    }
    if (p.last_stall_resend_tick == earliest_missing && p.last_stall_resend_us > 0 &&
        (now_us - p.last_stall_resend_us) < cooldown_us) {
      continue;
    }
    size_t peer_emitted = 0;
    for (uint32_t t = earliest_missing; t <= scan_end && count < out.size() && peer_emitted < kMaxStallBurst; ++t) {
      const Slot& s = p.ring[t & kHistoryMask];
      if (s.has_real && s.real_tick == t) continue;
      out[count++] = {i, t};
      ++summary_.proactive_resends;
      ++peer_emitted;
    }
    if (peer_emitted > 0) {
      p.last_stall_resend_tick = earliest_missing;
      p.last_stall_resend_us = now_us;
    }
  }
  return count;
}

std::optional<StallDiag> RollbackEngine::DiagnoseWindowStall(uint32_t current_tick) const {
  if (!active_ || member_count_ < 2 || current_tick <= confirmed_tick_) return std::nullopt;
  const uint32_t first_unconfirmed = confirmed_tick_ + 1u;
  const uint32_t scan_end = std::min<uint32_t>(current_tick, first_unconfirmed + kMaxWindow - 1u);
  std::optional<StallDiag> best;
  for (uint32_t i = 0; i < member_count_; ++i) {
    if (i == local_index_) continue;
    const Participant& p = participants_[i];
    for (uint32_t t = first_unconfirmed; t <= scan_end; ++t) {
      const Slot& s = p.ring[t & kHistoryMask];
      if (!s.has_real || s.real_tick != t) {
        const StallDiag cand{i, t, p.max_remote_frame > t};
        if (!best || cand.earliest_missing_tick < best->earliest_missing_tick) best = cand;
        break;
      }
    }
  }
  return best;
}

void RollbackEngine::NoteLoadTimingUs(double us) {
  summary_.load_us_sum += us;
  if (us > summary_.load_us_max) summary_.load_us_max = us;
}

void RollbackEngine::NoteResimTimingUs(double us) {
  summary_.resim_us_sum += us;
  if (us > summary_.resim_us_max) summary_.resim_us_max = us;
}

void RollbackEngine::NoteTickAdvanced(uint32_t tick) {
  if (tick > summary_.ticks) summary_.ticks = tick;
}

MeterDelta RollbackEngine::TakeMeterDelta() {
  const MeterDelta out = meter_;
  meter_ = MeterDelta{};
  return out;
}

}  // namespace doa4::rpo::rb_core
