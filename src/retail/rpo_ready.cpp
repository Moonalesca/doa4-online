// DOA ONLINE post-match ready-up & back-out: pure wire codec, state machine, and HUD publisher.
#include "rpo_ready.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>

namespace doa4::rpo::ready {

namespace {

std::mutex g_hud_mu;
HudState g_hud;
uint64_t g_hud_ms = 0;
bool g_hud_valid = false;
std::atomic<bool> g_turn_notify_pending{false};

bool ModeEnabled(uint8_t room_mode) { return room_mode != 1 && room_mode != 2; }

uint8_t SecsRemaining(uint64_t now_ms, uint64_t entered_ms) {
  if (now_ms <= entered_ms) return static_cast<uint8_t>(kTimeoutMs / 1000u);
  const uint64_t elapsed = now_ms - entered_ms;
  if (elapsed >= kTimeoutMs) return 0;
  const uint64_t rem = kTimeoutMs - elapsed;
  return static_cast<uint8_t>((rem + 999u) / 1000u);
}

}  // namespace

bool IsPacket(std::span<const uint8_t> d) {
  return d.size() >= 2 && d[0] == static_cast<uint8_t>(kMagic >> 8) &&
         d[1] == static_cast<uint8_t>(kMagic & 0xFFu);
}

std::array<uint8_t, kPacketSize> Encode(const Packet& p) {
  std::array<uint8_t, kPacketSize> out{};
  out[0] = static_cast<uint8_t>(kMagic >> 8);
  out[1] = static_cast<uint8_t>(kMagic & 0xFFu);
  out[2] = kVersion;
  out[3] = static_cast<uint8_t>(p.kind);
  for (int i = 0; i < 8; ++i) {
    out[4 + i] = static_cast<uint8_t>((p.sender_xuid >> (56 - i * 8)) & 0xFFu);
  }
  out[12] = p.queue_gen;
  out[13] = p.secs_left;
  return out;
}

std::optional<Packet> Decode(std::span<const uint8_t> d) {
  if (d.size() != kPacketSize || !IsPacket(d)) return std::nullopt;
  if (d[2] != kVersion) return std::nullopt;
  if (d[3] != static_cast<uint8_t>(Kind::kWait) && d[3] != static_cast<uint8_t>(Kind::kReady)) {
    return std::nullopt;
  }
  uint64_t xuid = 0;
  for (int i = 0; i < 8; ++i) {
    xuid = (xuid << 8) | static_cast<uint64_t>(d[4 + i]);
  }
  Packet p;
  p.kind = static_cast<Kind>(d[3]);
  p.sender_xuid = xuid;
  p.queue_gen = d[12];
  p.secs_left = d[13];
  return p;
}

void State::OnPacket(const Packet& p, uint64_t now_ms) {
  peers_[p.sender_xuid] = PeerEntry{p.kind, p.queue_gen, p.secs_left, now_ms};
}

void State::NoteLeaderWantsContinue() { leader_wants_continue_ = true; }

void State::Reset() {
  active_ = false;
  last_queue_gen_ = 0;
  last_tick_ms_ = 0;
  entered_ms_ = 0;
  last_send_ms_ = 0;
  has_sent_ = false;
  local_ready_ = false;
  local_backing_out_ = false;
  leader_wants_continue_ = false;
  challenger_notified_ = false;
}

TickOutput State::Tick(const TickInput& in) {
  TickOutput out;
  if (!ModeEnabled(in.room_mode) || in.queue.empty() || in.required_count < 2) {
    Reset();
    return out;
  }

  // Fresh post-match session if inactive, gap > kSessionGapMs, or queue generation changed.
  // Clear leader_wants_continue_ on gen_changed so a promoted/reset challenger is never bypassed
  // before their new-generation WAIT arrives.
  const bool gap = active_ && in.now_ms > last_tick_ms_ && (in.now_ms - last_tick_ms_) > kSessionGapMs;
  const bool gen_changed = active_ && in.queue_gen != last_queue_gen_;
  if (!active_ || gap || gen_changed) {
    if (gap) peers_.clear();
    Reset();
    active_ = true;
    last_queue_gen_ = in.queue_gen;
    entered_ms_ = in.now_ms;
  }
  last_tick_ms_ = in.now_ms;

  const size_t req_end = std::min<size_t>(in.queue.size(), in.required_count);

  if (in.role == 1) {
    // Leader (slot 0): gate only on required challengers (slots 1..req_end-1) that sent a
    // fresh WAIT for this queue_gen. Silent (pre-0.4.0) peers never block the leader.
    std::string waiting_name;
    uint8_t waiting_secs = 0;
    bool any_waiting = false;
    for (size_t i = 1; i < req_end; ++i) {
      const auto it = peers_.find(in.queue[i].xuid);
      if (it == peers_.end()) continue;
      const PeerEntry& pe = it->second;
      if (pe.queue_gen != in.queue_gen) continue;
      if (in.now_ms > pe.last_seen_ms && (in.now_ms - pe.last_seen_ms) > kPeerStaleMs) continue;
      if (pe.kind == Kind::kWait) {
        if (!any_waiting) {
          waiting_name = in.queue[i].name.empty() ? "Opponent" : in.queue[i].name;
          waiting_secs = pe.secs_left;
        }
        any_waiting = true;
      }
    }

    if (any_waiting) {
      out.gate_leader_continue = true;
      if (leader_wants_continue_) {
        out.hud.mode = HudMode::kLeaderWait;
        out.hud.peer_name = std::move(waiting_name);
        out.hud.secs_left = waiting_secs;
      }
    } else if (leader_wants_continue_) {
      out.fire_leader_continue = true;
      leader_wants_continue_ = false;
    }
    return out;
  }

  // Non-leader: only active if local_xuid is in required challenger slots (1..req_end-1).
  bool is_challenger = false;
  for (size_t i = 1; i < req_end; ++i) {
    if (in.queue[i].xuid == in.local_xuid) {
      is_challenger = true;
      break;
    }
  }
  if (!is_challenger) {
    return out;
  }

  out.leader_xuid = in.queue[0].xuid;

  if (in.leaving || local_backing_out_) {
    local_backing_out_ = true;
    out.hud.mode = HudMode::kBackingOut;
    return out;
  }

  if (in.press_b) {
    const bool was_ready = local_ready_;
    local_backing_out_ = true;
    local_ready_ = false;
    out.trigger_back_out = true;
    out.hud.mode = HudMode::kBackingOut;
    if (was_ready) {
      // Retract prior READY so the leader re-gates until Type 8 sub-kind 31 pops us from queue.
      out.send_to_leader = Packet{Kind::kWait, in.local_xuid, in.queue_gen, 0};
    }
    return out;
  }

  bool force_send = false;
  if (!local_ready_ && in.press_a) {
    local_ready_ = true;
    force_send = true;
  }

  if (!local_ready_) {
    const uint8_t secs = SecsRemaining(in.now_ms, entered_ms_);
    if (secs == 0) {
      local_backing_out_ = true;
      out.trigger_back_out = true;
      out.hud.mode = HudMode::kBackingOut;
      return out;
    }
    out.hud.mode = HudMode::kChallengerWait;
    out.hud.secs_left = secs;
    if (!challenger_notified_) {
      challenger_notified_ = true;
      out.notify_challenger_turn = true;
    }
    if (!has_sent_ || force_send || (in.now_ms >= last_send_ms_ && (in.now_ms - last_send_ms_) >= kHeartbeatMs)) {
      out.send_to_leader = Packet{Kind::kWait, in.local_xuid, in.queue_gen, secs};
      has_sent_ = true;
      last_send_ms_ = in.now_ms;
    }
  } else {
    out.hud.mode = HudMode::kChallengerReady;
    if (!has_sent_ || force_send || (in.now_ms >= last_send_ms_ && (in.now_ms - last_send_ms_) >= kHeartbeatMs)) {
      out.send_to_leader = Packet{Kind::kReady, in.local_xuid, in.queue_gen, 0};
      has_sent_ = true;
      last_send_ms_ = in.now_ms;
    }
  }

  return out;
}

void PublishHud(const HudState& hud, uint64_t now_ms) {
  std::lock_guard<std::mutex> lock(g_hud_mu);
  g_hud = hud;
  g_hud_ms = now_ms;
  g_hud_valid = true;
}

HudState PublishedHud(uint64_t now_ms) {
  std::lock_guard<std::mutex> lock(g_hud_mu);
  if (!g_hud_valid || (now_ms > g_hud_ms && (now_ms - g_hud_ms) > kHudStaleMs)) {
    return HudState{};
  }
  return g_hud;
}

void NoteChallengerTurn() { g_turn_notify_pending.store(true, std::memory_order_release); }

bool TakeChallengerTurnNotification() { return g_turn_notify_pending.exchange(false, std::memory_order_acq_rel); }

std::vector<uint8_t> BuildTurnChimeWav(int volume_percent) {
  const int clamped_pct = ClampTurnChimeVolumePercent(volume_percent);
  const double gain = 0.30 * (static_cast<double>(clamped_pct) / 100.0);
  constexpr uint32_t kRate = kTurnChimeSampleRate;
  constexpr uint32_t kTotalMs = 360u;
  constexpr uint32_t kSamples = (kRate * kTotalMs) / 1000u;
  constexpr uint32_t kDataBytes = kSamples * 2u;
  constexpr uint32_t kRiffSize = 36u + kDataBytes;
  constexpr double kTwoPi = 6.28318530717958647692;

  std::vector<uint8_t> wav;
  wav.reserve(44u + kDataBytes);
  auto push_u16 = [&](uint16_t v) {
    wav.push_back(static_cast<uint8_t>(v & 0xFFu));
    wav.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
  };
  auto push_u32 = [&](uint32_t v) {
    wav.push_back(static_cast<uint8_t>(v & 0xFFu));
    wav.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
    wav.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
    wav.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
  };
  auto push_tag = [&](const char tag[4]) {
    for (int i = 0; i < 4; ++i) wav.push_back(static_cast<uint8_t>(tag[i]));
  };

  // Standard 44-byte PCM RIFF/WAVE header (16-bit mono @ 44100 Hz).
  push_tag("RIFF");
  push_u32(kRiffSize);
  push_tag("WAVE");
  push_tag("fmt ");
  push_u32(16u);         // PCM fmt chunk size
  push_u16(1u);          // WAVE_FORMAT_PCM
  push_u16(1u);          // mono
  push_u32(kRate);       // sample rate
  push_u32(kRate * 2u);  // byte rate
  push_u16(2u);          // block align
  push_u16(16u);         // bits per sample
  push_tag("data");
  push_u32(kDataBytes);

  // Two-note ascending chime (G5 783.99 Hz -> C6 1046.50 Hz) with soft 2nd harmonic and smooth envelopes.
  auto synth_note = [](double local_s, double dur_s, double freq_hz, double decay) -> double {
    if (local_s < 0.0 || local_s >= dur_s) return 0.0;
    const double attack = std::min(1.0, local_s / 0.005);
    const double release = std::min(1.0, (dur_s - local_s) / 0.015);
    const double env = attack * release * std::exp(-decay * local_s);
    const double tone = std::sin(kTwoPi * freq_hz * local_s) + 0.22 * std::sin(kTwoPi * (2.0 * freq_hz) * local_s);
    return env * tone;
  };

  for (uint32_t i = 0; i < kSamples; ++i) {
    const double t = static_cast<double>(i) / static_cast<double>(kRate);
    double sample = 0.0;
    if (t < 0.150) {
      sample = synth_note(t, 0.150, 783.99, 15.0);
    } else if (t >= 0.175) {
      sample = synth_note(t - 0.175, 0.185, 1046.50, 11.0);
    }
    const double scaled = std::clamp(sample * gain, -1.0, 1.0);
    const int16_t pcm = static_cast<int16_t>(std::lround(scaled * 32767.0));
    push_u16(static_cast<uint16_t>(pcm));
  }
  return wav;
}

}  // namespace doa4::rpo::ready
