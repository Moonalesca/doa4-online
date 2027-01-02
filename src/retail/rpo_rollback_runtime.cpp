// Runtime wiring for DOA ONLINE lobby rollback netcode (Option A; compiled only into dead_or_alive_4_rb).
#include "rpo_rollback_runtime.h"

#if defined(DOA4_ROLLBACK)

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include "../doa4_sdk.h"
#include <rex/kernel/savestate_glue.h>
#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#include <rex/savestate.h>

#include "../doa4_unlocked_fps.h"
#include "../net/np_det.h"
#include "../net/np_rules.h"
#include "../net/np_session.h"
#include "../render/doa4_native_driver.h"
#include "../rollback/rb_announce.h"
#include "../rollback/rb_changed.h"
#include "../rollback/rb_driver.h"
#include "../rollback/rb_list.h"
#include "../rollback/rb_sfx.h"
#include "rp_hash.h"
#include "rp_live.h"
#include "rp_switch.h"
#include "rpo_addr.h"
#include "rpo_carrier.h"
#include "rpo_chat_hooks.h"
#include "rpo_live.h"
#include "rpo_match.h"
#include "rpo_rollback.h"

REXCVAR_DECLARE(bool, rpo_rollback);
REXCVAR_DECLARE(int32_t, rpo_rollback_window);
REXCVAR_DECLARE(bool, rpo_subframe_suggestions);

extern "C" {
REX_EXTERN(__imp__sub_8242F270);
REX_EXTERN(__imp__sub_8242F368);
REX_EXTERN(__imp__sub_8242DFE8);
REX_EXTERN(__imp__sub_8242EE08);
}

namespace doa4::rpo::rollback {
namespace {

namespace rb_core = doa4::rpo::rb_core;
namespace mt = doa4::rpo::match;

constexpr uint32_t kNetmatch = doa4::rp::hash::kNetmatch;       // 0x830C1CB0
constexpr uint32_t kInputRing = kNetmatch + 76u;                // 0x830C1CFC
constexpr uint32_t kRingSlotStride = 0x70u;                     // 4 sub-slots * 28 bytes = 112
constexpr uint32_t kRingPlayerStride = 0x20u * kRingSlotStride; // 32 * 112 = 3584

// DOA4 room-member table (0x833F81D0, 16 entries * 396 bytes, count at +6336 = 0x833F9A90).
// Each entry stores xuid (+18), keepalive silence_frames (+384; host evicts at >1200, self sends 0x15 at >240),
// last_err (+388), and err_count (+392). Preserved across LoadRpoCut so rollback never erases received 0x15
// keepalive resets or causes duplicate 0x15 sends / false 20-second host timeouts.
constexpr uint32_t kMemberTableAddr = 0x833F81D0u;
constexpr uint32_t kMemberCountAddr = kMemberTableAddr + 6336u;
constexpr uint32_t kMemberStride = 396u;
constexpr uint32_t kMaxMembers = 16u;
constexpr uint32_t kMemberXuidOff = 18u;
constexpr uint32_t kMemberSilenceOff = 384u;
constexpr uint32_t kMemberLastErrOff = 388u;
constexpr uint32_t kMemberErrCountOff = 392u;

// Guest pad manager & remap table (read strictly on the guest thread in OnMatchStepPre).
constexpr uint32_t kPadMgrAddr = 0x8357C2D8u;
constexpr uint32_t kPadUserStride = 600u;
constexpr uint32_t kPadUserBlockOff = 0x58u;
constexpr uint32_t kPadOctantModeOff = 0xD10u;
constexpr uint32_t kPadLsDzOff = 0xD12u;
constexpr uint32_t kPadRsDzOff = 0xD14u;
constexpr uint32_t kPadTrigDzOff = 0xD16u;
constexpr uint32_t kPadLsRadOff = 0x1F0u;
constexpr uint32_t kPadRsRadOff = 0x1F4u;
constexpr uint32_t kPadLtDz2Off = 0x1F8u;
constexpr uint32_t kPadRtDz2Off = 0x1FAu;
constexpr uint32_t kPadRemapTableAddr = 0x82C3B110u;
constexpr uint32_t kPadFloatsBaseAddr = 0x831011F4u;
constexpr uint32_t kPadFloatsStride = 0x2Cu;
constexpr uint32_t kPauseMenuStateAddr = 0x83033A7Bu;
constexpr std::array<int64_t, 3> kMidframeCheckpointsUs = {4500, 8500, 12000};

struct KeepaliveSnapEntry {
  uint64_t xuid = 0;
  uint32_t silence_frames = 0;
  uint32_t last_err = 0;
  uint32_t err_count = 0;
};

struct KeepaliveSnapshot {
  uint32_t count = 0;
  std::array<KeepaliveSnapEntry, kMaxMembers> entries{};
};

struct RuntimeState {
  std::mutex mu;
  rb_core::RollbackEngine eng;
  bool discard_active = false;
  bool sfx_resim_end_pending = false;
  bool sfx_was_active = false;
  bool scene_discontinuity = false;
  bool buffering_armed = false;
  int64_t pace_deadline_us = 0;
  int64_t frame_wake_us = 0;
  int64_t last_meter_us = 0;
  int64_t last_cap_broadcast_us = 0;
  int64_t resim_start_us = 0;
  float ahead_ema = 0.0f;
  int last_pace_us = 0;
  double applied_vblank_rate_hz = 0.0;
  double baseline_vblank_rate_hz = 0.0;
  uint32_t last_paced_tick = 0;
  uint32_t last_known_rtt_ms = 0;
  uint32_t last_fight_state = 0;
  uint64_t no_pred_async = 0;
  uint64_t no_pred_cut = 0;
  rb_core::LoadRefuser refuser;  // DOA4_RPO_SIM_REFUSE_LOADS
  rb_core::SentInputs sent;
  rb_core::PaceLeadTracker pace_lead_tracker;
  int scene_lead = 0;       // RoomSceneLead's state
  uint32_t lead_used = 0;   // the lead of the last step (the log's line at a change)
  uint32_t lead_lines = 0;  // such lines this match
  uint64_t lead_match = 0;
  uint32_t kept_inputs = 0;  // stores of the game that a sent input replaced, this match
  // Per-stall episode diagnostics (logged once when a stall clears, or every 1000 ms during long freezes).
  bool stall_active = false;
  int64_t stall_start_us = 0;
  int64_t stall_last_log_us = 0;
  uint32_t stall_first_tick = 0;
  uint32_t stall_last_tick = 0;
  uint32_t stall_peer_num = 0;
  uint32_t stall_frames = 0;
  uint32_t stall_resends = 0;
  bool stall_was_gap = false;
  std::vector<doa4::rpo::live::InboundRbSuggestion> sug_scratch;
};

RuntimeState& St() {
  static RuntimeState* s = new RuntimeState;
  return *s;
}

struct MidframePollContext {
  uint64_t match_id = 0;
  uint32_t match_key = 0;
  uint32_t target_tick = 0;
  uint32_t user_index = 0;
  uint32_t canonical_buttons = 0;
  uint16_t prev_raw_buttons = 0;
  bool mask_chat_back = false;
  int64_t window_start_us = 0;
  int64_t arm_now_us = 0;
  int64_t window_end_us = 0;
  rb_core::PadMgrConfig cfg{};
  rb_core::PadBitRemapTable remap{};
  std::array<uint32_t, rb_core::kMaxParticipants> direct_targets{};
  size_t direct_count = 0;
  std::array<uint32_t, rb_core::kMaxParticipants> relay_targets{};
  size_t relay_count = 0;
};

struct MidframePoller {
  std::mutex mu;
  std::condition_variable cv;
  std::thread thread;
  bool stop = false;
  bool armed = false;
  uint64_t active_gen = 0;
  PeekLocalPadFn peek_fn;
  MidframePollContext ctx{};
};

// Leaf-locked poller state (never nests with RuntimeState::mu, and never held across peek_fn, send, or join).
MidframePoller& Poller() {
  static MidframePoller* p = new MidframePoller;
  return *p;
}

std::atomic<bool> g_active{false};
std::atomic<bool> g_resim_active{false};
std::atomic<bool> g_gpu_discard_active{false};
std::atomic<int64_t> g_current_cut_key{-1};
std::atomic<int64_t> g_current_sim_tick_key{-1};
std::atomic<uint8_t> g_hud_window{0};
std::atomic<uint8_t> g_hud_recent_depth{0};
std::atomic<int64_t> g_hud_depth_us{0};

int64_t NowUs() {
  return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

uint16_t Load16(const uint8_t* base, uint32_t addr) { return rex::memory::load_and_swap<uint16_t>(base + addr); }
uint32_t Load32(const uint8_t* base, uint32_t addr) { return rex::memory::load_and_swap<uint32_t>(base + addr); }
uint64_t Load64(const uint8_t* base, uint32_t addr) { return rex::memory::load_and_swap<uint64_t>(base + addr); }
uint32_t LoadBe32Bytes(const uint8_t* src) {
  return (static_cast<uint32_t>(src[0]) << 24) | (static_cast<uint32_t>(src[1]) << 16) |
         (static_cast<uint32_t>(src[2]) << 8) | static_cast<uint32_t>(src[3]);
}
void Store32(uint8_t* base, uint32_t addr, uint32_t val) {
  DOA4_RB_ANNOUNCE(base + addr, 4);
  rex::memory::store_and_swap<uint32_t>(base + addr, val);
}

KeepaliveSnapshot CaptureRoomKeepalive(const uint8_t* base) {
  KeepaliveSnapshot snap;
  const uint32_t n = std::min<uint32_t>(Load32(base, kMemberCountAddr), kMaxMembers);
  snap.count = n;
  for (uint32_t i = 0; i < n; ++i) {
    const uint32_t e = kMemberTableAddr + i * kMemberStride;
    snap.entries[i].xuid = Load64(base, e + kMemberXuidOff);
    snap.entries[i].silence_frames = Load32(base, e + kMemberSilenceOff);
    snap.entries[i].last_err = Load32(base, e + kMemberLastErrOff);
    snap.entries[i].err_count = Load32(base, e + kMemberErrCountOff);
  }
  return snap;
}

void RestoreRoomKeepalive(uint8_t* base, const KeepaliveSnapshot& snap) {
  if (snap.count == 0) return;
  const uint32_t n = std::min<uint32_t>(Load32(base, kMemberCountAddr), kMaxMembers);
  for (uint32_t i = 0; i < n; ++i) {
    const uint32_t e = kMemberTableAddr + i * kMemberStride;
    const uint64_t xuid = Load64(base, e + kMemberXuidOff);
    if (xuid == 0) continue;
    for (uint32_t j = 0; j < snap.count; ++j) {
      if (snap.entries[j].xuid == xuid) {
        Store32(base, e + kMemberSilenceOff, snap.entries[j].silence_frames);
        Store32(base, e + kMemberLastErrOff, snap.entries[j].last_err);
        Store32(base, e + kMemberErrCountOff, snap.entries[j].err_count);
        break;
      }
    }
  }
}

void PutBe16(uint8_t* p, uint16_t v) {
  p[0] = uint8_t(v >> 8);
  p[1] = uint8_t(v);
}
void PutBe32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t(v >> 24);
  p[1] = uint8_t(v >> 16);
  p[2] = uint8_t(v >> 8);
  p[3] = uint8_t(v);
}
void PutBe64(uint8_t* p, uint64_t v) {
  for (int i = 0; i < 8; ++i) p[i] = uint8_t(v >> (56 - 8 * i));
}

uint64_t LocalId(const uint8_t* base) {
  const std::optional<uint32_t> at = mt::LocalIdAt(Load32(base, mt::kLocalIdPointer));
  return at ? Load64(base, *at) : 0;
}

bool ParseEnvBool(const char* name, bool* out) {
  const char* v = std::getenv(name);
  if (!v || !*v) return false;
  if (std::strcmp(v, "0") == 0 || std::strcmp(v, "false") == 0) {
    *out = false;
    return true;
  }
  if (std::strcmp(v, "1") == 0 || std::strcmp(v, "true") == 0) {
    *out = true;
    return true;
  }
  return false;
}

bool ParseEnvUint8(const char* name, uint8_t* out) {
  const char* v = std::getenv(name);
  if (!v || !*v) return false;
  char* end = nullptr;
  const unsigned long n = std::strtoul(v, &end, 10);
  if (!end || *end != '\0') return false;
  *out = static_cast<uint8_t>(std::min<unsigned long>(n, rb_core::kMaxWindow));
  return true;
}

void EndGpuDiscardLocked(RuntimeState& s) {
  if (s.discard_active) {
    rex::savestate::EndGpuDiscard();
    s.discard_active = false;
  }
  g_gpu_discard_active.store(false, std::memory_order_release);
}

void ClearSfxLocked(RuntimeState& s) {
  if (s.sfx_was_active) {
    doa4::np::SetRbSfxState(false, 0);
    doa4::rb::sfx::TheSfx().ClearEntries();
    s.sfx_was_active = false;
  }
  s.sfx_resim_end_pending = false;
}

void FinishPendingSfx(::PPCContext& ctx, uint8_t* base, RuntimeState& s) {
  bool need = false;
  {
    std::lock_guard<std::mutex> lk(s.mu);
    need = s.sfx_resim_end_pending;
    s.sfx_resim_end_pending = false;
  }
  if (!need) return;
  const std::vector<int32_t> cancel = doa4::rb::sfx::TheSfx().EndResim();
  if (!cancel.empty()) {
    doa4::np::CancelRbPhantomSfx(ctx, base, cancel);
  }
}

void InjectTickInputs(uint8_t* base, uint32_t member_count, uint32_t tick,
                      const std::array<rb_core::InputBytes, rb_core::kMaxParticipants>& inputs) {
  const uint32_t slot = tick & 0x1Fu;
  uint8_t mask = 0;
  for (uint32_t i = 0; i < member_count && i < rb_core::kMaxParticipants; ++i) {
    const uint32_t dst_addr = kInputRing + i * kRingPlayerStride + slot * kRingSlotStride;
    DOA4_RB_ANNOUNCE(base + dst_addr, rb_core::kInputBytes);
    std::memcpy(base + dst_addr, inputs[i].data(), rb_core::kInputBytes);
    mask |= static_cast<uint8_t>(1u << i);
  }
  const uint32_t bits_addr = kNetmatch + mt::kNmBits + slot;
  DOA4_RB_ANNOUNCE(base + bits_addr, 1);
  base[bits_addr] = static_cast<uint8_t>(base[bits_addr] | mask);
}

// Restores all known real inputs (local AND any already-received remote inputs) in [from_tick .. to_tick]
// into DOA4's 32-slot guest kInputRing and kNmBits. Required after LoadRpoCut (which rewinds kInputRing back
// to load_cut_tick, erasing already-sent local inputs up to local_sent_max_tick) and before returning false
// from OnMatchStepPre (kWaitLockstep / v.end_armed), so sub_8242F6E0 never consumes stale rewound ring bytes
// or stalls waiting for a remote input already drained from Carrier into RollbackEngine.
void SyncGuestRingInputsLocked(uint8_t* base, const rb_core::RollbackEngine& eng, uint32_t from_tick,
                               uint32_t to_tick) {
  if (!eng.Active() || to_tick < from_tick) return;
  const uint32_t clamped_from = (to_tick - from_tick > 24u) ? (to_tick - 24u) : from_tick;
  const uint32_t members = std::min<uint32_t>(eng.MemberCount(), rb_core::kMaxParticipants);
  for (uint32_t t = clamped_from; t <= to_tick; ++t) {
    const uint32_t slot = t & 0x1Fu;
    uint8_t mask = 0;
    for (uint32_t i = 0; i < members; ++i) {
      rb_core::InputBytes bytes{};
      if (!eng.GetRealInput(i, t, &bytes)) continue;
      const uint32_t dst_addr = kInputRing + i * kRingPlayerStride + slot * kRingSlotStride;
      DOA4_RB_ANNOUNCE(base + dst_addr, rb_core::kInputBytes);
      std::memcpy(base + dst_addr, bytes.data(), rb_core::kInputBytes);
      mask |= static_cast<uint8_t>(1u << i);
    }
    if (mask != 0u) {
      const uint32_t bits_addr = kNetmatch + mt::kNmBits + slot;
      DOA4_RB_ANNOUNCE(base + bits_addr, 1);
      base[bits_addr] = static_cast<uint8_t>(base[bits_addr] | mask);
    }
  }
}

void DrainCarrierInputsLocked(RuntimeState& s, uint64_t match_id) {
  doa4::rpo::Carrier* const carrier = doa4::rpo::live::MatchCarrier();
  if (!carrier || match_id == 0) return;
  std::vector<uint8_t> d;
  uint32_t from_num = 0;
  int64_t now_us = 0;
  for (int i = 0; i < 64; ++i) {
    if (!carrier->RecvInputForGame(match_id, &d, &from_num)) break;
    const auto info = mt::ParseInput(d);
    if (!info || info->match_id != match_id || d.size() != 25 + rb_core::kInputBytes) continue;
    if (now_us == 0) now_us = NowUs();
    rb_core::InputBytes payload{};
    std::memcpy(payload.data(), d.data() + 25, rb_core::kInputBytes);
    s.eng.OnRemoteInput(info->match_id, info->sender, info->frame, payload, now_us);
  }
  if (doa4::rpo::live::DrainRbSuggestions(s.sug_scratch) > 0) {
    for (const auto& item : s.sug_scratch) {
      s.eng.OnRemoteSuggestion(item.match_key, item.sender_xuid, item.tick, item.pad_buttons, item.seq);
    }
  }
}

// The largest ping to another fighter: the median, or with `p90` the one a waiting scene's delay goes by (rpo_delay_hooks.cpp
// AutoPick; the median where there is none). Nothing when one of them has no ping.
std::optional<uint32_t> MaxParticipantRttMs(const mt::NetmatchView& v, uint32_t local_idx, bool p90 = false) {
  const auto pings = doa4::rpo::live::RoomPings();
  uint32_t worst = 0;
  bool any_remote = false;
  const uint32_t n = std::min<uint32_t>(v.members, rb_core::kMaxParticipants);
  for (uint32_t i = 0; i < n; ++i) {
    if (i == local_idx) continue;
    any_remote = true;
    const auto num = doa4::rpo::NumberOfXuid(v.ids[i]);
    if (!num) return std::nullopt;
    bool found = false;
    for (const auto& p : pings) {
      if (p.number == *num && p.ms) {
        worst = std::max(worst, p90 && p.delay_ms ? *p.delay_ms : *p.ms);
        found = true;
        break;
      }
    }
    if (!found) return std::nullopt;
  }
  return any_remote ? std::optional<uint32_t>(worst) : std::nullopt;
}

// Collects per-peer (max_remote_frame, median RTT) samples for time-sync pacing, and outputs max RTT across all
// remote fighters (or std::nullopt if any remote fighter currently has no RTT reading).
size_t CollectPeerPaceSamples(const mt::NetmatchView& v, uint32_t local_idx, const rb_core::RollbackEngine& eng,
                              std::array<rb_core::PeerPaceSample, rb_core::kMaxParticipants>* out_samples,
                              std::optional<uint32_t>* out_max_rtt) {
  const auto pings = doa4::rpo::live::RoomPings();
  const uint32_t n = std::min<uint32_t>(v.members, rb_core::kMaxParticipants);
  size_t count = 0;
  uint32_t worst = 0;
  bool all_have_rtt = true;
  for (uint32_t i = 0; i < n; ++i) {
    if (i == local_idx) continue;
    rb_core::PeerPaceSample sample{};
    sample.max_remote_frame = eng.ParticipantMaxRemoteFrame(i);
    if (const auto num = doa4::rpo::NumberOfXuid(v.ids[i])) {
      for (const auto& p : pings) {
        if (p.number == *num && p.ms) {
          sample.rtt_ms = *p.ms;
          worst = std::max(worst, *p.ms);
          break;
        }
      }
    }
    if (!sample.rtt_ms) all_have_rtt = false;
    (*out_samples)[count++] = sample;
  }
  if (out_max_rtt) {
    *out_max_rtt = (count > 0 && all_have_rtt) ? std::optional<uint32_t>(worst) : std::nullopt;
  }
  return count;
}

std::optional<std::string> TakeStallLogLocked(RuntimeState& s, int64_t now_us, bool answered, bool clear) {
  if (!s.stall_active) return std::nullopt;
  const int64_t dur_ms = std::max<int64_t>(0, (now_us - s.stall_start_us) / 1000);
  std::optional<std::string> line;
  if (s.stall_frames > 0 || dur_ms >= 5) {
    char buf[224];
    std::snprintf(buf, sizeof buf, "wstall: peer=%u tick=%u..%u frames=%u dur_ms=%lld resends=%u answered=%u gap=%u",
                  s.stall_peer_num, s.stall_first_tick, s.stall_last_tick, s.stall_frames,
                  static_cast<long long>(dur_ms), s.stall_resends, answered ? 1u : 0u, s.stall_was_gap ? 1u : 0u);
    line = std::string(buf);
  }
  s.stall_last_log_us = now_us;
  if (clear) s.stall_active = false;
  return line;
}

// Makes the game's match step find no remote input for `tick`, so it stalls there (sub_8242F6E0's own wait).
void ClearRemoteInputBits(uint8_t* base, uint32_t tick, uint32_t local_idx) {
  const uint32_t bits_addr = kNetmatch + mt::kNmBits + (tick & 0x1Fu);
  DOA4_RB_ANNOUNCE(base + bits_addr, 1);
  base[bits_addr] = static_cast<uint8_t>(base[bits_addr] & static_cast<uint8_t>(1u << local_idx));
}

void ApplyCatchupVblankRate(RuntimeState& s, double target_hz) {
  double prev_applied = 0.0;
  double restore_hz = 0.0;
  {
    std::lock_guard<std::mutex> lk(s.mu);
    if (target_hz == s.applied_vblank_rate_hz) return;
    prev_applied = s.applied_vblank_rate_hz;
    if (target_hz <= 0.0) {
      restore_hz = s.baseline_vblank_rate_hz;
      s.applied_vblank_rate_hz = 0.0;
    } else {
      if (prev_applied == 0.0) {
        const double cur = rex::cvar::Query<double>("vblank_rate");
        if (cur > 0.0 && (cur < 59.5 || cur > 60.5)) return;  // respect explicit non-60 user override
        s.baseline_vblank_rate_hz = cur;
      }
      s.applied_vblank_rate_hz = target_hz;
    }
  }
  char buf[24];
  const double write_hz = target_hz > 0.0 ? target_hz : restore_hz;
  if (write_hz <= 0.0) {
    std::snprintf(buf, sizeof buf, "0");
  } else {
    std::snprintf(buf, sizeof buf, "%.2f", write_hz);
  }
  (void)rex::GetSettingsRegistry().SetText(rex::SettingLayer::kRuntime, "gpu.vblank_rate", buf);
}

void PaceLiveFrame(int target_us, int64_t* next_deadline_us) {
  const int64_t now = NowUs();
  const int64_t rem = rb_core::AdvancePaceDeadlineUs(now, target_us, next_deadline_us);
  if (rem > 0) {
    // M3: During rollback braking (target_us > 16667), shift the native swap pacer by the same
    // braking delay so inter-frame idle time stays before OnFrameHead (while the mid-frame
    // suggestion poller is armed) instead of accumulating inside PaceLiveFrame after disarm.
    if (target_us > 16667) {
      doa4::native_render::AdjustActiveSwapPacerPhaseNs(rem * 1000LL);
    }
    const int64_t target_end = now + rem;
    if (rem > 1500) {
      std::this_thread::sleep_for(std::chrono::microseconds(rem - 1000));
    }
    while (NowUs() < target_end) {
      std::this_thread::yield();
    }
  }
}

void DisarmMidframePoller() {
  MidframePoller& p = Poller();
  std::lock_guard<std::mutex> lk(p.mu);
  if (p.armed) {
    p.armed = false;
    ++p.active_gen;
    p.cv.notify_one();
  }
}

bool HasPeekLocalPad() {
  MidframePoller& p = Poller();
  std::lock_guard<std::mutex> lk(p.mu);
  return !p.stop && static_cast<bool>(p.peek_fn);
}

uint32_t DerivePadUserIndex(uint32_t pad_floats_addr) {
  if (pad_floats_addr >= kPadFloatsBaseAddr) {
    const uint32_t diff = pad_floats_addr - kPadFloatsBaseAddr;
    if ((diff % kPadFloatsStride) == 0u && (diff / kPadFloatsStride) < 4u) {
      return diff / kPadFloatsStride;
    }
  }
  return 0u;
}

rb_core::PadMgrConfig SnapshotPadConfig(const uint8_t* base, uint32_t user) {
  rb_core::PadMgrConfig cfg{};
  cfg.octant_mode = base[kPadMgrAddr + kPadOctantModeOff];
  cfg.ls_dz = static_cast<int16_t>(Load16(base, kPadMgrAddr + kPadLsDzOff));
  cfg.rs_dz = static_cast<int16_t>(Load16(base, kPadMgrAddr + kPadRsDzOff));
  cfg.trig_dz = static_cast<int16_t>(Load16(base, kPadMgrAddr + kPadTrigDzOff));
  const uint32_t ub = kPadMgrAddr + kPadUserBlockOff + user * kPadUserStride;
  cfg.ls_rad = static_cast<int16_t>(Load16(base, ub + kPadLsRadOff));
  cfg.rs_rad = static_cast<int16_t>(Load16(base, ub + kPadRsRadOff));
  cfg.lt_dz2 = static_cast<int16_t>(Load16(base, ub + kPadLtDz2Off));
  cfg.rt_dz2 = static_cast<int16_t>(Load16(base, ub + kPadRtDz2Off));
  return cfg;
}

rb_core::PadBitRemapTable SnapshotPadRemapTable(const uint8_t* base) {
  rb_core::PadBitRemapTable remap{};
  for (size_t i = 0; i < rb_core::kPadBitRemapPairs; ++i) {
    const uint32_t addr = kPadRemapTableAddr + static_cast<uint32_t>(i * 8u);
    remap[i].in_mask = Load32(base, addr);
    remap[i].out_mask = Load32(base, addr + 4u);
  }
  return remap;
}

void MidframePollerLoop() {
  MidframePoller& p = Poller();
  rb_core::MidframeTapMirror tap_mirror;
  rb_core::RelaySuggestionBudget relay_budget;
  uint64_t last_match_id = 0;

  for (;;) {
    uint64_t gen = 0;
    MidframePollContext ctx{};
    PeekLocalPadFn peek_fn;
    {
      std::unique_lock<std::mutex> lk(p.mu);
      p.cv.wait(lk, [&p] { return p.stop || p.armed; });
      if (p.stop) return;
      gen = p.active_gen;
      ctx = p.ctx;
      peek_fn = p.peek_fn;
    }
    if (!peek_fn) {
      std::lock_guard<std::mutex> lk(p.mu);
      if (p.active_gen == gen) p.armed = false;
      continue;
    }

    if (ctx.match_id != last_match_id) {
      relay_budget.Reset();
      last_match_id = ctx.match_id;
    }
    tap_mirror.Reset(ctx.prev_raw_buttons);
    uint32_t last_sent_buttons = ctx.canonical_buttons;
    uint8_t sends_this_tick = 0;
    uint8_t seq = 0;

    for (const int64_t offset_us : kMidframeCheckpointsUs) {
      const int64_t cp_us = ctx.window_start_us + offset_us;
      if (cp_us <= ctx.arm_now_us + 1000) continue;
      if (cp_us > ctx.window_end_us) break;
      const int64_t wait_us = cp_us - NowUs();
      if (wait_us > 0) {
        std::unique_lock<std::mutex> lk(p.mu);
        const bool interrupted = p.cv.wait_for(
            lk, std::chrono::microseconds(wait_us),
            [&p, gen] { return p.stop || !p.armed || p.active_gen != gen; });
        if (interrupted) break;
      } else {
        std::lock_guard<std::mutex> lk(p.mu);
        if (p.stop || !p.armed || p.active_gen != gen) break;
      }

      rb_core::RawPadSnapshot raw{};
      if (!peek_fn(ctx.user_index, &raw)) continue;

      raw.buttons = tap_mirror.Step(raw.buttons);
      doa4::np::rules::NormalizeRollbackPadAxes(&raw.lt, &raw.rt, &raw.lx, &raw.ly, &raw.rx, &raw.ry,
                                                /*snap_sticks=*/true);
      if (ctx.mask_chat_back) raw.buttons &= static_cast<uint16_t>(~0x0020u);
      const uint32_t encoded = rb_core::EncodeDoa4PadButtons(raw, ctx.cfg, ctx.remap);

      if (encoded != last_sent_buttons && sends_this_tick < rb_core::kMaxSuggestionsPerTick) {
        bool still_armed = false;
        {
          std::lock_guard<std::mutex> lk(p.mu);
          still_armed = !p.stop && p.armed && p.active_gen == gen;
        }
        if (!still_armed) break;
        // Lifetime invariant: rpo_live never deletes p.carrier in production; Shutdown() joins before teardown.
        doa4::rpo::Carrier* const carrier = doa4::rpo::live::MatchCarrier();
        if (!carrier) break;

        const bool want_direct = ctx.direct_count > 0u;
        const bool want_relay = (ctx.relay_count == 1u) && relay_budget.Allow(NowUs(), 1u);
        if (!want_direct && !want_relay) continue;

        const uint8_t next_seq = static_cast<uint8_t>(seq + 1u);
        const auto pkt =
            rb_core::PackRbSuggestion(rb_core::RbSuggestion{ctx.match_key, ctx.target_tick, encoded, next_seq});
        uint32_t sent_count = 0;
        if (want_direct) {
          for (size_t i = 0; i < ctx.direct_count; ++i) {
            if (carrier->SendFromGame(ctx.direct_targets[i], pkt)) ++sent_count;
          }
        }
        if (want_relay) {
          if (carrier->SendFromGame(ctx.relay_targets[0], pkt)) ++sent_count;
        }
        if (sent_count > 0u) {
          seq = next_seq;
          ++sends_this_tick;
          last_sent_buttons = encoded;
          RuntimeState& s = St();
          std::lock_guard<std::mutex> lk(s.mu);
          if (s.eng.Active() && s.eng.MatchId() == ctx.match_id) {
            s.eng.NoteSuggestionsSent(sent_count);
          }
        }
      }
    }

    std::lock_guard<std::mutex> lk(p.mu);
    if (p.active_gen == gen) p.armed = false;
  }
}

void ArmMidframePoller(const MidframePollContext& ctx) {
  MidframePoller& p = Poller();
  std::lock_guard<std::mutex> lk(p.mu);
  if (p.stop || !p.peek_fn) return;
  if (!p.thread.joinable()) {
    p.thread = std::thread(MidframePollerLoop);
  }
  p.ctx = ctx;
  ++p.active_gen;
  p.armed = true;
  p.cv.notify_one();
}

}  // namespace

uint8_t ConfiguredWindow() {
  bool env_on = false;
  if (ParseEnvBool("DOA4_RPO_ROLLBACK", &env_on)) {
    if (!env_on) return 0;
    uint8_t env_win = rb_core::kMaxWindow;
    if (ParseEnvUint8("DOA4_RPO_ROLLBACK_WINDOW", &env_win)) return env_win;
    return static_cast<uint8_t>(std::clamp<int32_t>(REXCVAR_GET(rpo_rollback_window), 0, rb_core::kMaxWindow));
  }
  if (!REXCVAR_GET(rpo_rollback)) return 0;
  return static_cast<uint8_t>(std::clamp<int32_t>(REXCVAR_GET(rpo_rollback_window), 0, rb_core::kMaxWindow));
}

bool Enabled() { return ConfiguredWindow() > 0; }

bool SubframeSuggestionsEnabled() {
  bool env_on = false;
  if (ParseEnvBool("DOA4_RPO_SUBFRAME_SUGGESTIONS", &env_on)) return env_on;
  return REXCVAR_GET(rpo_subframe_suggestions);
}

bool LatchPadFreshRead() {
  static const bool kLatched = rex::cvar::Query<bool>("pad_fresh_read");
  return kLatched;
}

void SetPeekLocalPad(PeekLocalPadFn fn) {
  if (fn) (void)LatchPadFreshRead();
  MidframePoller& p = Poller();
  PeekLocalPadFn old_fn;
  {
    std::lock_guard<std::mutex> lk(p.mu);
    if (p.stop) return;
    old_fn = std::move(p.peek_fn);
    p.peek_fn = std::move(fn);
  }
  old_fn = {};
}

void Shutdown() {
  MidframePoller& p = Poller();
  std::thread to_join;
  PeekLocalPadFn old_fn;
  {
    std::lock_guard<std::mutex> lk(p.mu);
    p.stop = true;
    p.armed = false;
    ++p.active_gen;
    old_fn = std::move(p.peek_fn);
    p.peek_fn = {};
    p.cv.notify_all();
    if (p.thread.joinable()) {
      to_join = std::move(p.thread);
    }
  }
  old_fn = {};
  if (to_join.joinable()) to_join.join();
}

bool Active() { return g_active.load(std::memory_order_acquire); }
bool ResimActive() { return g_resim_active.load(std::memory_order_acquire); }
bool GpuDiscardActive() { return g_gpu_discard_active.load(std::memory_order_acquire); }
int64_t CurrentCutKey() { return g_current_cut_key.load(std::memory_order_acquire); }
int64_t CurrentSimTickKey() { return g_current_sim_tick_key.load(std::memory_order_acquire); }

bool TakeSceneDiscontinuity() {
  RuntimeState& s = St();
  std::lock_guard<std::mutex> lk(s.mu);
  const bool d = s.scene_discontinuity || s.discard_active;
  s.scene_discontinuity = false;
  return d;
}

HudState HudSnapshot() {
  HudState h;
  const bool act = g_active.load(std::memory_order_acquire);
  const uint8_t win = g_hud_window.load(std::memory_order_acquire);
  if (!act || win == 0u) return h;
  h.active = true;
  h.window = win;
  const int64_t depth_us = g_hud_depth_us.load(std::memory_order_acquire);
  if (depth_us > 0 && (NowUs() - depth_us) <= 2000000) {
    h.recent_depth = g_hud_recent_depth.load(std::memory_order_acquire);
  }
  return h;
}

FrameHeadAction OnFrameHead(::PPCContext& ctx, uint8_t* base) {
  DisarmMidframePoller();
  if (doa4::np::Online()) return FrameHeadAction::kInactive;

  const uint8_t win = doa4::rpo::live::CurrentRoomCrossplay() ? uint8_t{0} : ConfiguredWindow();
  doa4::rpo::live::SetLocalRollbackWindow(win);

  RuntimeState& s = St();
  const bool in_room = doa4::rpo::live::InRoom();
  if (!in_room || win == 0) {
    std::optional<rb_core::MatchSummary> done;
    {
      std::lock_guard<std::mutex> lk(s.mu);
      if (s.eng.Active()) {
        if (s.eng.Summary().ticks > 0 || s.eng.Summary().rollbacks > 0) done = s.eng.Summary();
        s.eng.Reset();
      }
      EndGpuDiscardLocked(s);
      ClearSfxLocked(s);
      if (s.buffering_armed) {
        doa4::rp::hash::SetRollbackBuffering(false);
        s.buffering_armed = false;
      }
      s.ahead_ema = 0.0f;
      s.pace_deadline_us = 0;
      s.frame_wake_us = 0;
      s.last_meter_us = 0;
      s.last_known_rtt_ms = 0;
      s.last_fight_state = 0;
    }
    doa4::rpo::live::LobbyReplayOff();
    doa4::rp::live::RollbackOff();
    ApplyCatchupVblankRate(s, 0.0);
    g_active.store(false, std::memory_order_release);
    g_resim_active.store(false, std::memory_order_release);
    g_current_cut_key.store(-1, std::memory_order_release);
    g_current_sim_tick_key.store(-1, std::memory_order_release);
    g_hud_window.store(0, std::memory_order_release);
    g_hud_recent_depth.store(0, std::memory_order_release);
    g_hud_depth_us.store(0, std::memory_order_release);
    if (done) REXLOG_INFO("[doa4][RPO] {}", rb_core::SummaryLine(*done));
    return FrameHeadAction::kInactive;
  }

  // Broadcast 0xFFB3 RB_CAP periodically (every 2 seconds) while in a room so late joiners learn our capability.
  const int64_t now_us = NowUs();
  if (now_us - s.last_cap_broadcast_us >= 2000000) {
    s.last_cap_broadcast_us = now_us;
    const uint8_t cap_flags = (win > 0 && SubframeSuggestionsEnabled()) ? rb_core::kRbCapFlagSuggestions : 0u;
    const auto cap = rb_core::PackRbCap(win, cap_flags);
    doa4::rpo::live::BroadcastRbCap(cap);
  }

  const bool fight_scene = base[doa4::unlocked_fps::kSceneStateAddr] == doa4::unlocked_fps::kSceneFight;
  const uint8_t fight_state = base[doa4::unlocked_fps::kFightStateAddr];
  const uint8_t fight_phase = base[doa4::unlocked_fps::kFightPhaseAddr];
  const bool in_round = fight_state == doa4::unlocked_fps::kFightStateRound;
  const mt::NetmatchView v = mt::ReadNetmatch(base + kNetmatch);
  const uint64_t local_id = LocalId(base);
  const mt::LocalMember me = mt::FindLocal(v, local_id);

  // Path [A]: active rollback re-simulation pass.
  {
    bool is_resim = false;
    bool first_frame = false;
    uint32_t resim_next = 0;
    uint32_t resim_target = 0;
    uint32_t epoch = 0;
    bool has_unconfirmed = false;
    bool should_cut = false;
    int64_t cut_key = -1;
    {
      std::lock_guard<std::mutex> lk(s.mu);
      is_resim = s.eng.ResimActive();
      if (is_resim) {
        if (!fight_scene || v.state != 3u || v.match_id != s.eng.MatchId()) {
          s.eng.AbortResim();
          EndGpuDiscardLocked(s);
          is_resim = false;
        } else {
          first_frame = s.eng.ResimFirstFrame();
          resim_next = s.eng.ResimNextTick();
          resim_target = s.eng.ResimTargetTick();
          epoch = s.eng.Epoch();
          has_unconfirmed = s.eng.HasUnconfirmed(resim_target);
          // Path [A] is entered AFTER the previous re-sim tick (done_tick = resim_next - 1) completed.
          // BeginResim already recorded load_cut_tick via NoteCutSaved, so if done_tick == load_cut_tick
          // (no tick advanced yet), ShouldSaveResimCut naturally deduplicates it; once first_resim_tick
          // completes, done_tick == first_resim_tick != load_cut_tick and its cut IS saved!
          if (resim_next > 0) {
            const uint32_t done_tick = resim_next - 1;
            cut_key = rb_core::MakeCutKey(epoch, done_tick);
            should_cut = (in_round || !has_unconfirmed) && s.eng.ShouldSaveResimCut(done_tick);
          }
          (void)first_frame;
          s.eng.ClearResimFirstFrame();
          if (resim_next >= resim_target) {
            // Keep GPU discard active through resim_target (already presented on the previous frame);
            // the live pass for target_tick + 1 ends GPU discard once and presents the fresh frame.
            s.sfx_resim_end_pending = true;
          }
        }
      }
    }
    if (is_resim) {
      g_resim_active.store(true, std::memory_order_release);
      doa4::np::SetRbSfxState(true, resim_next);
      if (should_cut) {
        g_current_cut_key.store(cut_key, std::memory_order_release);
        doa4::rb::ListFrame(ctx, base);
        std::lock_guard<std::mutex> lk(s.mu);
        s.eng.NoteCutSaved(cut_key);
      }
      // the lobby datagrams the game takes in this frame: under the tick that is done, as its savestate is
      if (resim_next > 0) doa4::rpo::live::LobbyReplayHead(resim_next - 1);
      g_current_sim_tick_key.store(rb_core::MakeCutKey(epoch, resim_next), std::memory_order_release);
      return FrameHeadAction::kSkipRecordAndRp;
    }
  }

  g_resim_active.store(false, std::memory_order_release);
  FinishPendingSfx(ctx, base, s);

  // Sync match identity into RollbackEngine. Only activate rollback in fight scenes where we are a fighter.
  std::optional<rb_core::MatchSummary> finished_summary;
  bool active_now = false;
  uint32_t current_tick = v.tick;
  uint32_t epoch = 0;
  std::optional<rb_core::RollbackPlan> plan;
  uint32_t confirmed_tick = 0;
  bool has_unconfirmed = false;
  bool should_cut = false;
  int64_t cut_key = -1;
  bool load_held = false;  // this head's load was refused and will be asked again: the tick's state is a wrong one
  bool fight_active = false;
  int pace_us = 0;
  std::optional<std::string> meter_line;
  std::optional<std::string> stall_end_line;

  {
    std::lock_guard<std::mutex> lk(s.mu);
    const uint32_t sync_state = (fight_scene && me.is_member) ? v.state : 0u;
    finished_summary = s.eng.SyncMatch(v.match_id, sync_state, v.members, v.ids, me.index, v.delay, win);
    active_now = s.eng.Active();
    if (!active_now || finished_summary.has_value()) {
      stall_end_line = TakeStallLogLocked(s, now_us, /*answered=*/false, /*clear=*/true);
      s.ahead_ema = 0.0f;
      s.last_pace_us = 0;
      s.last_paced_tick = 0;
      s.pace_deadline_us = 0;
      s.frame_wake_us = 0;
      s.pace_lead_tracker.Reset();
    }
    if (!active_now) {
      EndGpuDiscardLocked(s);
      ClearSfxLocked(s);
      if (s.buffering_armed) {
        doa4::rp::hash::SetRollbackBuffering(false);
        s.buffering_armed = false;
      }
      s.ahead_ema = 0.0f;
      s.last_pace_us = 0;
      s.last_paced_tick = 0;
      s.pace_deadline_us = 0;
      s.frame_wake_us = 0;
      s.pace_lead_tracker.Reset();
      s.last_meter_us = 0;
      s.last_known_rtt_ms = 0;
      s.last_fight_state = fight_state;
    } else {
      if (!s.buffering_armed) {
        doa4::rp::hash::SetRollbackBuffering(true);
        s.buffering_armed = true;
      }
      // Clear per-round load-refused fallback when a new fight round begins.
      if (in_round && s.last_fight_state != doa4::unlocked_fps::kFightStateRound) {
        s.eng.ClearRoundFallback();
      }
      s.last_fight_state = fight_state;

      // Drain arrived type-9 data packets directly on host memory (zero guest RAM / stack mutation).
      DrainCarrierInputsLocked(s, v.match_id);

      epoch = s.eng.Epoch();
      confirmed_tick = s.eng.SettledTick();  // not past a rollback whose load may be refused below
      has_unconfirmed = s.eng.HasUnconfirmed(current_tick);

      if (!s.eng.RoundFallback()) {
        plan = s.eng.CheckRollback(current_tick);
        g_hud_window.store(win, std::memory_order_release);
      } else {
        g_hud_window.store(0, std::memory_order_release);
        g_hud_recent_depth.store(0, std::memory_order_release);
      }
    }
  }

  g_active.store(active_now, std::memory_order_release);
  if (!active_now) {
    g_hud_window.store(0, std::memory_order_release);
    g_hud_recent_depth.store(0, std::memory_order_release);
    g_hud_depth_us.store(0, std::memory_order_release);
  }
  if (stall_end_line) REXLOG_INFO("[doa4][RPO] {}", *stall_end_line);
  if (finished_summary) {
    uint64_t np_async = 0, np_cut = 0;
    {
      std::lock_guard<std::mutex> lk(s.mu);
      np_async = s.no_pred_async;
      np_cut = s.no_pred_cut;
      s.no_pred_async = 0;
      s.no_pred_cut = 0;
    }
    REXLOG_INFO("[doa4][RPO] {}", rb_core::SummaryLine(*finished_summary));
    if (np_async > 0 || np_cut > 0) {
      REXLOG_INFO("[doa4][RPO] rb-pred-gate no_pred_async={} no_pred_cut={}", np_async, np_cut);
    }
  }
  if (!active_now) {
    doa4::rpo::live::LobbyReplayOff();
    doa4::rp::live::RollbackOff();
    ApplyCatchupVblankRate(s, 0.0);
    g_current_cut_key.store(-1, std::memory_order_release);
    g_current_sim_tick_key.store(-1, std::memory_order_release);
    return FrameHeadAction::kInactive;
  }

  // Handle misprediction rollback load BEFORE cutting or running rp::OnFrame / np::OnFrame!
  if (plan.has_value()) {
    const int64_t target_key = rb_core::MakeCutKey(epoch, plan->load_cut_tick);
    const int64_t current_key = rb_core::MakeCutKey(epoch, current_tick);
    // Discard GPU draws/swaps for ALL re-simulated ticks (first_resim_tick .. target_tick, including depth == 1):
    // target_tick was already presented before rollback, and the next live pass (target_tick + 1) calls
    // EndGpuDiscardLocked(s) so only the fresh live tick renders and presents (matching P2P rollback).
    const bool discard_gpu = true;
    const KeepaliveSnapshot keepalive_snap = CaptureRoomKeepalive(base);
    const doa4::online_chat::ChatRollbackSnapshot chat_snap = doa4::rpo::chat::CaptureForRollback(base);
    rb_core::LoadRefuser::Act sim = rb_core::LoadRefuser::Act::kNone;
    {
      const doa4::rp::Switch& sw = doa4::rp::Get();
      std::lock_guard<std::mutex> lk(s.mu);
      sim = s.refuser.Next(sw.rpo_sim_refuse_every, sw.rpo_sim_refuse_tries, s.eng.LoadHeld());
    }
    if (sim == rb_core::LoadRefuser::Act::kLoseCut) doa4::rb::NoteWindowChanged();
    const int64_t ld0 = NowUs();
    std::string why;
    const doa4::rb::RbLoad lr = doa4::rb::LoadRpoCut(ctx, base, target_key, current_key, discard_gpu, &why,
                                                     sim == rb_core::LoadRefuser::Act::kRefuse);
    const double ld_us = static_cast<double>(NowUs() - ld0);
    if (lr == doa4::rb::RbLoad::kOk) {
      RestoreRoomKeepalive(base, keepalive_snap);
      doa4::rpo::chat::RestoreAfterRollback(base, chat_snap);
      doa4::rp::live::RollbackLoaded(plan->load_cut_tick);  // console calls that were done since read pending again
      // The rest of the lobby state is as it was at the cut: what came in since then is handled again (rpo_match.h "10.").
      if (const auto again = doa4::rpo::live::LobbyReplayRewind(plan->load_cut_tick); !again.empty()) {
        std::string types;
        for (const uint8_t t : again) types += (types.empty() ? "" : " ") + std::to_string(t);
        REXLOG_DEBUG("[doa4][RPO] rb lobby: {} datagram(s) undone by the load {} -> {}, given to the game again (types {})",
                     again.size(), current_tick, plan->load_cut_tick, types);
      }
      uint32_t local_sent_max = 0;
      bool after_hold = false;
      {
        std::lock_guard<std::mutex> lk(s.mu);
        after_hold = s.eng.LoadHeld();
        s.eng.NoteLoadTimingUs(ld_us);
        s.eng.BeginResim(*plan);
        s.resim_start_us = NowUs();
        g_hud_recent_depth.store(static_cast<uint8_t>(std::min<uint32_t>(plan->depth, 255u)),
                                 std::memory_order_release);
        g_hud_depth_us.store(s.resim_start_us, std::memory_order_release);
        s.scene_discontinuity = true;
        s.discard_active = true;
        g_gpu_discard_active.store(true, std::memory_order_release);
        if (plan->first_resim_tick >= plan->target_tick) {
          // Single-frame re-sim (depth == 1) completes on this frame's OnMatchStepPost without re-entering Path [A].
          s.sfx_resim_end_pending = true;
        }
        s.sfx_was_active = true;
        local_sent_max = s.eng.LocalSentMaxTick();
        // Restore kInputRing + kNmBits for all already-sent local inputs and already-arrived remote inputs
        // after load_cut_tick (which LoadRpoCut rewound to stale ring bytes from 32 frames ago).
        const uint32_t sync_end = std::max<uint32_t>(local_sent_max, plan->target_tick);
        SyncGuestRingInputsLocked(base, s.eng, plan->load_cut_tick + 1u, sync_end);
      }
      if (after_hold) {
        REXLOG_INFO("[doa4][RPO] rb load ok on a retry tick={} -> {} (depth={})", current_tick, plan->load_cut_tick,
                    plan->depth);
      }
      // Restore kLastSentFrameAt (rewound by savestate load) so ResendDelayOverride stays accurate.
      if (local_sent_max > 0) {
        Store32(base, mt::kLastSentFrameAt, local_sent_max);
      }
      doa4::rp::hash::DiscardAfter(plan->load_cut_tick);
      doa4::rb::sfx::TheSfx().BeginResim(plan->first_resim_tick);
      doa4::np::SetRbSfxState(true, plan->first_resim_tick);
      g_resim_active.store(true, std::memory_order_release);
      g_current_cut_key.store(target_key, std::memory_order_release);
      g_current_sim_tick_key.store(rb_core::MakeCutKey(epoch, plan->first_resim_tick), std::memory_order_release);
      return FrameHeadAction::kSkipRecordAndRp;
    } else {
      // Nothing was written (a failure after the first write ends the process, Driver::Fatal), so the load can be asked
      // again: the match step is held (OnMatchStepPre) and the next frame head tries once more.
      const bool can_retry = doa4::rb::RpoLoadCanRetry(target_key, lr);
      bool first_refusal = false;
      {
        std::lock_guard<std::mutex> lk(s.mu);
        first_refusal = !s.eng.LoadHeld();
        load_held = s.eng.NoteLoadRefused(NowUs(), can_retry) == rb_core::LoadRefusal::kRetry;
        EndGpuDiscardLocked(s);
      }
      if (load_held) {
        if (first_refusal) {
          REXLOG_WARN("[doa4][RPO] rb load refused tick={} -> {} (depth={}): {}; holding the tick and retrying",
                      current_tick, plan->load_cut_tick, plan->depth, why);
        }
        has_unconfirmed = true;  // the ticks after load_cut_tick have not run on their real inputs
      } else {
        g_hud_window.store(0, std::memory_order_release);
        g_hud_recent_depth.store(0, std::memory_order_release);
        REXLOG_WARN("[doa4][RPO] rb load given up tick={} -> {} (depth={}): {} ({}); falling back to lockstep this round, "
                    "this copy may differ from the peers'",
                    current_tick, plan->load_cut_tick, plan->depth, why,
                    can_retry ? "still refused at the time limit" : "the cut is lost, a retry cannot work");
        doa4::rpo::live::ShowToast("This match may be out of sync. If the results differ, it won't count.");
      }
    }
  }

  doa4::rpo::live::LobbyReplayHead(current_tick);
  doa4::rp::live::RollbackHead(current_tick);
  // Normal live pass: flush confirmed fight hashes & SFX, save savestate cut if new tick, apply time-sync pacing.
  doa4::rp::hash::FlushConfirmed(confirmed_tick);
  doa4::rb::sfx::TheSfx().PruneConfirmed(static_cast<int32_t>(confirmed_tick));

  fight_active = doa4::np::rules::RollbackFightActive(fight_state, fight_phase);
  bool send_proactive_resend = false;
  uint32_t resend_idx = 0;
  uint32_t resend_tick = 0;
  {
    std::lock_guard<std::mutex> lk(s.mu);
    EndGpuDiscardLocked(s);
    if (s.resim_start_us > 0) {
      s.eng.NoteResimTimingUs(static_cast<double>(NowUs() - s.resim_start_us));
      s.resim_start_us = 0;
    }
    if (fight_active || has_unconfirmed) {
      doa4::np::SetRbSfxState(true, rb_core::LiveSfxTick(current_tick));
      s.sfx_was_active = true;
    } else {
      ClearSfxLocked(s);
    }

    if (!load_held && (in_round || !has_unconfirmed)) {
      cut_key = rb_core::MakeCutKey(epoch, current_tick);
      should_cut = s.eng.ShouldSaveCut(cut_key);
    }

    // Time-sync pacing (per-peer RTT + max frame): runs during active fights (ticks >= 10, at match delay) AND
    // non-fight lockstep scenes (intros, round resets, KO breaks, ticks >= 4, at active scene lead with a wider
    // deadband + lead-transition settle window so round-reset peer hitches converge instead of stalling WaitForOthers).
    // Proactive resends remain strictly gated to active fight rounds (ticks >= 10).
    const bool pace_active = (fight_active && current_tick >= 10u) || (!fight_active && current_tick >= 4u);
    if (pace_active) {
      std::array<rb_core::PeerPaceSample, rb_core::kMaxParticipants> peer_samples{};
      std::optional<uint32_t> max_rtt_opt;
      const size_t peer_count = CollectPeerPaceSamples(v, me.index, s.eng, &peer_samples, &max_rtt_opt);
      if (max_rtt_opt) s.last_known_rtt_ms = *max_rtt_opt;
      const uint32_t rtt_for_lead = max_rtt_opt.value_or(s.last_known_rtt_ms);
      const uint32_t active_scene_lead =
          (s.lead_match == v.match_id) ? std::max<uint32_t>(v.delay, s.lead_used) : v.delay;
      const uint32_t pace_lead = fight_active ? v.delay : active_scene_lead;
      if (!s.stall_active && current_tick > s.last_paced_tick) {
        if (s.pace_lead_tracker.Step(pace_lead, rtt_for_lead, &s.ahead_ema)) {
          pace_us = 16667;
        } else {
          const auto sample_span = std::span<const rb_core::PeerPaceSample>(peer_samples.data(), peer_count);
          pace_us = fight_active ? rb_core::ComputeFramePaceUs(current_tick, sample_span, pace_lead, &s.ahead_ema)
                                 : rb_core::ComputeSceneFramePaceUs(current_tick, sample_span, pace_lead, &s.ahead_ema);
        }
        s.last_paced_tick = current_tick;
      } else {
        // Hold exact 60 Hz during stalls or non-advancing ticks without feeding duplicate stalled samples into
        // ahead_ema (avoids EMA poisoning and post-stall braking).
        pace_us = (s.last_pace_us > 0) ? 16667 : 0;
      }
      s.last_pace_us = pace_us;
      if (fight_active && current_tick >= 10u) {
        const uint32_t resend_rtt = max_rtt_opt.value_or(s.last_known_rtt_ms);
        const int64_t cooldown_us = rb_core::ProactiveResendCooldownUs(resend_rtt);
        const uint32_t gap_age = rb_core::ProactiveResendMinAgeTicks(resend_rtt, v.delay, /*is_gap=*/true);
        const uint32_t stall_age = rb_core::ProactiveResendMinAgeTicks(resend_rtt, v.delay, /*is_gap=*/false);
        send_proactive_resend =
            s.eng.NeedsProactiveResend(current_tick, gap_age, now_us, cooldown_us, &resend_idx, &resend_tick, stall_age);
      }
    } else {
      s.last_pace_us = 0;
      s.last_paced_tick = 0;
      s.ahead_ema = 0.0f;
      s.pace_deadline_us = 0;
      s.frame_wake_us = 0;
      s.pace_lead_tracker.Reset();
    }

    // Per-second rb-meter telemetry.
    if (s.last_meter_us == 0) {
      s.last_meter_us = now_us;
    } else if (now_us - s.last_meter_us >= 1000000) {
      s.last_meter_us = now_us;
      const rb_core::MeterDelta md = s.eng.TakeMeterDelta();
      if (fight_active || md.rollbacks > 0 || md.pred_hits > 0 || md.pred_misses > 0 || md.window_stalls > 0 ||
          md.sug_sent > 0 || md.sug_recv > 0 || md.sug_used > 0) {
        meter_line = rb_core::MeterLine(v.match_id, v.delay, win, md, s.ahead_ema, s.last_pace_us);
      }
    }
  }

  if (meter_line) REXLOG_INFO("[doa4][RPO] {}", *meter_line);

  if (send_proactive_resend && resend_idx < v.members && local_id != 0) {
    if (const auto dest_num = doa4::rpo::NumberOfXuid(v.ids[resend_idx])) {
      if (doa4::rpo::Carrier* const carrier = doa4::rpo::live::MatchCarrier()) {
        std::array<uint8_t, 25> req{};
        PutBe16(req.data() + 0, 23u);
        req[2] = 9u;
        PutBe64(req.data() + 3, v.match_id);
        PutBe16(req.data() + 11, 0u);
        PutBe64(req.data() + 13, local_id);
        PutBe32(req.data() + 21, 0x80000000u | resend_tick);
        carrier->SendFromGame(*dest_num, req);
      }
    }
  }

  if (should_cut) {
    g_current_cut_key.store(cut_key, std::memory_order_release);
    doa4::rb::ListFrame(ctx, base);
    std::lock_guard<std::mutex> lk(s.mu);
    s.eng.NoteCutSaved(cut_key);
  }
  g_current_sim_tick_key.store(rb_core::MakeCutKey(epoch, current_tick), std::memory_order_release);

  ApplyCatchupVblankRate(s, rb_core::CatchupVblankRateHz(pace_us));
  PaceLiveFrame(pace_us, &s.pace_deadline_us);
  {
    std::lock_guard<std::mutex> lk(s.mu);
    s.frame_wake_us = NowUs();
  }

  return FrameHeadAction::kNormalLive;
}

bool OnType9Receive(uint8_t* base, uint32_t pkt_addr, uint32_t from_addr) {
  if (pkt_addr == 0) return false;
  const uint64_t pkt_match = Load64(base, pkt_addr + 3u);
  const uint64_t sender = Load64(base, pkt_addr + 13u);
  const uint32_t raw_frame = Load32(base, pkt_addr + 21u);
  const uint32_t copy_count = Load32(base, kNetmatch + 14604u);
  if (copy_count != 1u) return false;

  RuntimeState& s = St();
  if ((raw_frame & 0x80000000u) == 0u) {
    if (!Active()) return false;
    // Plain type-9 input data frame: record into 128-tick history even if raw_frame < tick + 1.
    rb_core::InputBytes payload{};
    std::memcpy(payload.data(), base + pkt_addr + 25u, rb_core::kInputBytes);
    const int64_t recv_us = NowUs();
    std::lock_guard<std::mutex> lk(s.mu);
    s.eng.OnRemoteInput(pkt_match, sender, raw_frame, payload, recv_us);
    return false;
  }

  // Incoming resend request (high bit set, excluding control codes 0xFFFFFFFC..0xFFFFFFFF):
  // Serve directly from our 128-tick local history over Carrier (survives rollback rewinds & >32-slot lag).
  if (raw_frame < 0xFFFFFFFCu) {
    const uint32_t req_frame = raw_frame & 0x7FFFFFFFu;
    rb_core::InputBytes local_bytes{};
    bool hit = false;
    bool ended = false;  // this copy has played its last tick of that match: the game's handler answers too
    const uint32_t own_tick = Load32(base, kNetmatch + mt::kNmTick);
    {
      std::lock_guard<std::mutex> lk(s.mu);
      if (Active() && s.eng.Active() && pkt_match == s.eng.MatchId()) {
        hit = s.eng.GetLocalInput(req_frame, &local_bytes);
      } else if (const auto* sent = s.sent.AnswerAfterEnd(pkt_match, req_frame, own_tick)) {
        local_bytes = *sent;
        hit = ended = true;
      }
    }
    if (hit) {
      std::optional<uint32_t> dest_num = doa4::rpo::NumberOfXuid(sender);
      if (!dest_num && from_addr != 0) {
        dest_num = doa4::rpo::NumberOfGameAddress(Load32(base, from_addr + 4u));
      }
      doa4::rpo::Carrier* const carrier = doa4::rpo::live::MatchCarrier();
      const uint64_t local_xuid = LocalId(base);
      if (dest_num && carrier && local_xuid != 0) {
        std::array<uint8_t, 53> reply{};
        PutBe16(reply.data() + 0, 51u);
        reply[2] = 9u;
        PutBe64(reply.data() + 3, pkt_match);
        PutBe16(reply.data() + 11, 0u);
        PutBe64(reply.data() + 13, local_xuid);
        PutBe32(reply.data() + 21, req_frame);
        std::memcpy(reply.data() + 25, local_bytes.data(), rb_core::kInputBytes);
        carrier->SendFromGameBothPaths(*dest_num, reply);
        if (!ended) return true;
        static std::atomic<uint32_t> lines{0};  // the other copy's requests set the pace: a bounded number of lines
        if (lines.fetch_add(1, std::memory_order_relaxed) < 64)
          REXLOG_INFO("[doa4][RPO] rb lead: tick {} sent again after the end at {}", req_frame, own_tick);
      }
    }
  }
  return false;
}

void OnLocalInputStored(uint8_t* base, uint64_t match_id, uint32_t send_tick) {
  RuntimeState& s = St();
  std::unique_lock<std::mutex> lk(s.mu);
  const bool active = Active() && s.eng.Active() && match_id == s.eng.MatchId();
  if (!active && match_id != s.sent.MatchId()) return;
  uint32_t local_idx = 0;
  if (active) {
    local_idx = s.eng.LocalIndex();
    if (local_idx >= s.eng.MemberCount()) return;
  } else {
    const uint64_t local_id = LocalId(base);
    while (local_idx < mt::kNmMaxIds && Load64(base, kNetmatch + mt::kNmIds + 8u * local_idx) != local_id) ++local_idx;
    if (local_id == 0 || local_idx >= mt::kNmMaxIds) return;
  }
  rb_core::InputBytes packed{};
  const uint32_t at = kInputRing + local_idx * kRingPlayerStride + (send_tick & 0x1Fu) * kRingSlotStride;
  std::memcpy(packed.data(), base + at, rb_core::kInputBytes);
  const rb_core::InputBytes stands = s.sent.Keep(match_id, send_tick, packed);
  if (active) s.eng.RecordLocalInput(send_tick, stands);
  if (stands == packed) return;
  DOA4_RB_ANNOUNCE(base + at, rb_core::kInputBytes);
  std::memcpy(base + at, stands.data(), rb_core::kInputBytes);
  const bool first = ++s.kept_inputs == 1;
  lk.unlock();
  if (first) {
    REXLOG_INFO("[doa4][RPO] rb lead: tick {} is on its way already, its input stays (engine {})", send_tick,
                active ? "on" : "off");
  }
}

bool OnMatchStepPre(::PPCContext& ctx, uint8_t* base, bool fight, uint32_t pad_buttons, uint32_t pad_floats_addr,
                    bool* out_skip_store_send, bool* out_is_resim) {
  if (out_skip_store_send) *out_skip_store_send = false;
  if (out_is_resim) *out_is_resim = false;
  if (!Active() || !fight) return false;

  const mt::NetmatchView v = mt::ReadNetmatch(base + kNetmatch);
  const uint32_t consumed = Load32(base, kNetmatch + 56u);
  const uint32_t copy_count = Load32(base, kNetmatch + 14604u);
  const uint32_t mode_word = Load32(base, 0x830C1B70u);
  const bool can_step_advance = (mode_word & 0x80000001u) == 0u && copy_count == 1u && consumed >= 1u;
  if (v.state != 3u || !can_step_advance) return false;

  RuntimeState& s = St();

  // Re-simulation pass: inject all participants' inputs for resim_next_tick, suppress local store/send.
  {
    bool is_resim = false;
    uint32_t r_tick = 0;
    uint32_t members = 0;
    std::array<rb_core::InputBytes, rb_core::kMaxParticipants> inputs{};
    {
      std::lock_guard<std::mutex> lk(s.mu);
      if (s.eng.ResimActive() && v.match_id == s.eng.MatchId()) {
        is_resim = true;
        r_tick = s.eng.ResimNextTick();
        members = s.eng.MemberCount();
        bool used_pred = false;
        // During re-sim we always allow predicting still-missing future ticks within the target window.
        (void)s.eng.PrepareTickInputs(r_tick, /*allow_predict=*/true, inputs, &used_pred);
      }
    }
    if (is_resim) {
      InjectTickInputs(base, members, r_tick, inputs);
      if (out_skip_store_send) *out_skip_store_send = true;
      if (out_is_resim) *out_is_resim = true;
      return true;
    }
  }

  const uint32_t next_tick = v.tick + 1u;
  if (v.end_armed != 0u) {
    std::lock_guard<std::mutex> lk(s.mu);
    if (s.eng.Active() && v.match_id == s.eng.MatchId()) {
      if (s.eng.LoadHeld()) {  // the end must not be reached on a state that a refused load left wrong
        ClearRemoteInputBits(base, next_tick, s.eng.LocalIndex());
        if (out_skip_store_send) *out_skip_store_send = true;
        return true;
      }
      SyncGuestRingInputsLocked(base, s.eng, next_tick, std::max<uint32_t>(next_tick, s.eng.LocalSentMaxTick()));
    }
    return false;
  }

  const uint32_t send_tick = next_tick + v.delay;
  const uint8_t fight_state = base[doa4::unlocked_fps::kFightStateAddr];
  const uint8_t fight_phase = base[doa4::unlocked_fps::kFightPhaseAddr];
  const bool fight_act = doa4::np::rules::RollbackFightActive(fight_state, fight_phase);

  // Live fight pass: pre-send local input for next_tick + delay (if not already sent before a rollback), and in the
  // scenes that are not predicted for the ticks after it up to the scene lead, so those scenes do not wait on a delay
  // picked for the fight. Each tick's exact 28 bytes go into our 128-tick history.
  uint32_t local_idx = 0;
  uint32_t members = 0;
  {
    std::lock_guard<std::mutex> lk(s.mu);
    if (!s.eng.Active() || v.match_id != s.eng.MatchId()) return false;
    local_idx = s.eng.LocalIndex();
    members = s.eng.MemberCount();
  }
  const std::optional<uint32_t> scene_ping =
      fight_act ? std::nullopt : MaxParticipantRttMs(v, local_idx, /*p90=*/true);
  rb_core::SendSpan span;
  std::optional<std::string> lead_line;
  {
    std::lock_guard<std::mutex> lk(s.mu);
    if (s.lead_match != v.match_id) {
      s.lead_match = v.match_id;
      s.scene_lead = 0;
      s.lead_used = v.delay;
      s.lead_lines = 0;
      s.kept_inputs = 0;
    }
    // An engine that was reset inside the match does not know what this copy sent before: those ticks keep their bytes.
    s.sent.GiveTo(s.eng, v.match_id, next_tick);
    // A state that may still be undone does not say that the fight is over.
    const bool hold = s.eng.HasUnconfirmed(v.tick) || s.eng.HasPendingMisprediction();
    const uint32_t lead = static_cast<uint32_t>(doa4::np::rules::RoomSceneLead(
        static_cast<int>(v.delay), fight_act || hold, scene_ping ? static_cast<int>(*scene_ping) : -1, &s.scene_lead));
    span = rb_core::LocalSendSpan(next_tick, v.delay, lead, s.eng.LocalSentMaxTick());
    if (lead != s.lead_used) {
      if (++s.lead_lines <= 40) {
        lead_line = "rb lead: tick=" + std::to_string(next_tick) + " " + std::to_string(s.lead_used) + " -> " +
                    std::to_string(lead) + (fight_act ? " (fight" : hold ? " (unconfirmed" : " (scene") +
                    ", ping=" + (scene_ping ? std::to_string(*scene_ping) : "-") + ")";
      }
      s.lead_used = lead;
    }
  }
  if (lead_line) REXLOG_INFO("[doa4][RPO] {}", *lead_line);

  if (!span.Empty()) {
    struct Restore {
      ::PPCContext& ctx;
      ::PPCContext saved;
      uint32_t host;
      ~Restore() {
        ctx = saved;
        ctx.fpscr.SetCSR(host);
      }
    } restore{ctx, ctx, ctx.fpscr.GetCSR()};
    const uint32_t saved_tick = Load32(base, kNetmatch + 64u);
    const uint32_t saved_written = Load32(base, kNetmatch + 60u);
    Store32(base, kNetmatch + 60u, 0u);
    for (uint32_t t = span.first; t <= span.last; ++t) {
      Store32(base, kNetmatch + 64u, t - v.delay);  // both calls work on the block's tick + the match's delay
      ctx.r3.u64 = kNetmatch;
      ctx.r4.u64 = pad_buttons;
      ctx.r5.u64 = pad_floats_addr;
      __imp__sub_8242F270(ctx, base);
      // Read back the exact 28 bytes DOA4 packed for t so our 128-tick store is bit-exact.
      rb_core::InputBytes packed{};
      const uint32_t local_slot_addr = kInputRing + local_idx * kRingPlayerStride + (t & 0x1Fu) * kRingSlotStride;
      std::memcpy(packed.data(), base + local_slot_addr, rb_core::kInputBytes);
      {
        std::lock_guard<std::mutex> lk(s.mu);
        s.eng.RecordLocalInput(t, packed);
        s.sent.Note(v.match_id, t, packed);
      }
      ctx.r3.u64 = kNetmatch;
      ctx.r4.u64 = t & 0x1Fu;
      __imp__sub_8242F368(ctx, base);
    }
    Store32(base, kNetmatch + 64u, saved_tick);
    Store32(base, kNetmatch + 60u, saved_written);
  }

  // Snapshot guest pad config strictly on the guest thread and arm the mid-frame suggestion poller.
  if (!span.Empty() && SubframeSuggestionsEnabled() && fight_act &&
      fight_state == doa4::unlocked_fps::kFightStateRound && v.end_armed == 0u && v.tick >= 10u &&
      base[kPauseMenuStateAddr] != 1u && LatchPadFreshRead() && !rex::cvar::Query<bool>("mnk_mouse") &&
      !doa4::np::det::AsyncLoadActive(base) && HasPeekLocalPad()) {
    int last_pace_us = 0;
    int64_t frame_wake_us = 0;
    uint32_t local_sent_max_tick = 0;
    rb_core::InputBytes canonical_bytes{};
    bool eligible = false;
    {
      std::lock_guard<std::mutex> lk(s.mu);
      if (s.eng.Active() && v.match_id == s.eng.MatchId() && !s.eng.RoundFallback() && !s.eng.LoadHeld()) {
        local_sent_max_tick = s.eng.LocalSentMaxTick();
        if (local_sent_max_tick > 0u && s.eng.GetLocalInput(local_sent_max_tick, &canonical_bytes)) {
          last_pace_us = s.last_pace_us;
          frame_wake_us = s.frame_wake_us;
          eligible = true;
        }
      }
    }
    if (eligible) {
      const int64_t arm_now_us = NowUs();
      const rb_core::MidframePollWindow poll_win =
          rb_core::ComputeMidframePollWindow(frame_wake_us, arm_now_us, last_pace_us);
      if (poll_win.arm) {
        MidframePollContext arm_ctx{};
        doa4::rpo::Carrier* const carrier = doa4::rpo::live::MatchCarrier();
        if (carrier) {
          for (uint32_t i = 0; i < members && i < rb_core::kMaxParticipants; ++i) {
            if (i == local_idx) continue;
            const auto num = doa4::rpo::NumberOfXuid(v.ids[i]);
            if (!num || !doa4::rpo::live::PeerSupportsSuggestions(*num)) continue;
            const auto path = carrier->PeerPath(*num);
            if (!path) continue;
            if (*path == doa4::rpo::Path::kDirect) {
              arm_ctx.direct_targets[arm_ctx.direct_count++] = *num;
            } else {
              arm_ctx.relay_targets[arm_ctx.relay_count++] = *num;
            }
          }
        }
        if (arm_ctx.direct_count > 0u || arm_ctx.relay_count == 1u) {
          const uint32_t user_index = DerivePadUserIndex(pad_floats_addr);
          arm_ctx.match_id = v.match_id;
          arm_ctx.match_key = rb_core::SuggestionMatchKey(v.match_id);
          arm_ctx.target_tick = local_sent_max_tick + 1u;
          arm_ctx.user_index = user_index;
          arm_ctx.canonical_buttons = LoadBe32Bytes(canonical_bytes.data());
          arm_ctx.prev_raw_buttons = Load16(base, kPadMgrAddr + user_index * kPadUserStride);
          arm_ctx.mask_chat_back = (user_index == 0u) && doa4::rpo::chat::ShouldMaskGuestBackButton();
          arm_ctx.window_start_us = poll_win.anchor_us;
          arm_ctx.arm_now_us = arm_now_us;
          arm_ctx.window_end_us = poll_win.window_end_us;
          arm_ctx.cfg = SnapshotPadConfig(base, user_index);
          arm_ctx.remap = SnapshotPadRemapTable(base);
          ArmMidframePoller(arm_ctx);
        }
      }
    }
  }

  // Drain any freshly arrived remote inputs AND absorb any early inputs DOA4 already placed into its 32-slot
  // ring before RollbackEngine activated (e.g., frame 0 + delay packed on consumed == 0 or early peer inputs).
  // Note: sub_8242F270 writes local inputs to kInputRing without setting kNmBits, so local bootstrap uses kLastSentFrameAt.
  {
    const uint32_t last_sent = Load32(base, mt::kLastSentFrameAt);
    std::lock_guard<std::mutex> lk(s.mu);
    DrainCarrierInputsLocked(s, v.match_id);
    const uint32_t start_t = std::max<uint32_t>(s.eng.ConfirmedTick() + 1u, next_tick > 16u ? next_tick - 16u : 1u);
    const uint32_t local_end_t = std::min<uint32_t>(last_sent, send_tick > 0u ? send_tick - 1u : 0u);
    for (uint32_t t = start_t; t <= local_end_t; ++t) {
      if (s.eng.HasRealInput(local_idx, t)) continue;
      rb_core::InputBytes packed{};
      const uint32_t addr = kInputRing + local_idx * kRingPlayerStride + (t & 0x1Fu) * kRingSlotStride;
      std::memcpy(packed.data(), base + addr, rb_core::kInputBytes);
      s.eng.RecordLocalInput(t, packed);
    }
    int64_t ring_now_us = 0;
    for (uint32_t t = start_t; t <= next_tick; ++t) {
      const uint32_t slot = t & 0x1Fu;
      const uint8_t bits = base[kNetmatch + mt::kNmBits + slot];
      for (uint32_t i = 0; i < members && i < rb_core::kMaxParticipants; ++i) {
        if (i == local_idx) continue;
        if ((bits & static_cast<uint8_t>(1u << i)) == 0u) continue;
        if (s.eng.HasRealInput(i, t)) continue;
        if (ring_now_us == 0) ring_now_us = NowUs();
        rb_core::InputBytes packed{};
        const uint32_t addr = kInputRing + i * kRingPlayerStride + slot * kRingSlotStride;
        std::memcpy(packed.data(), base + addr, rb_core::kInputBytes);
        s.eng.OnRemoteInput(v.match_id, v.ids[i], t, packed, ring_now_us);
      }
    }
  }

  // Determine whether speculative prediction is needed and allowed on this tick.
  // Skip CanRollbackToRpoCut (VirtualQuery syscalls) whenever all remote inputs for next_tick already arrived.
  bool allow_predict = false;
  if (v.tick >= 10u && fight_act) {
    bool all_remote_real = false;
    uint32_t epoch = 0;
    uint32_t confirmed = 0;
    bool fallback = false;
    {
      std::lock_guard<std::mutex> lk(s.mu);
      all_remote_real = s.eng.HasAllRemoteReal(next_tick);
      if (!all_remote_real) {
        epoch = s.eng.Epoch();
        confirmed = s.eng.ConfirmedTick();
        fallback = s.eng.RoundFallback();
      }
    }
    if (!all_remote_real) {
      if (doa4::np::det::AsyncLoadActive(base)) {
        std::lock_guard<std::mutex> lk(s.mu);
        ++s.no_pred_async;
      } else if (!fallback) {
        const int64_t cur_cut = rb_core::MakeCutKey(epoch, v.tick);
        const int64_t old_cut = rb_core::MakeCutKey(epoch, confirmed);
        allow_predict = doa4::rb::CanRollbackToRpoCuts(cur_cut, old_cut);
        if (!allow_predict) {
          std::lock_guard<std::mutex> lk(s.mu);
          ++s.no_pred_cut;
        }
      }
    }
  }

  std::array<rb_core::InputBytes, rb_core::kMaxParticipants> inputs{};
  bool used_pred = false;
  rb_core::StepDecision decision = rb_core::StepDecision::kWaitLockstep;
  {
    std::lock_guard<std::mutex> lk(s.mu);
    decision = s.eng.PrepareTickInputs(next_tick, allow_predict, inputs, &used_pred, /*count_stall=*/false);
  }

  if (decision == rb_core::StepDecision::kWaitWindow) {
    // An earlier predicted tick is still unconfirmed beyond our rollback window (or a pending misprediction
    // sits at the window edge). Request the full missing range over both paths (direct + relay), wait up to
    // 8 ms for incoming packets, re-drain, and re-run PrepareTickInputs so inputs arriving during the wait
    // advance this frame immediately instead of stalling unnecessarily.
    std::array<rb_core::StallResendReq, rb_core::kMaxWindow> reqs{};
    size_t req_count = 0;
    bool has_mispred = false;
    bool any_gap = false;
    std::optional<rb_core::StallDiag> diag;
    const std::optional<uint32_t> max_rtt_opt = MaxParticipantRttMs(v, local_idx);
    const int64_t now_us = NowUs();
    {
      std::lock_guard<std::mutex> lk(s.mu);
      has_mispred = s.eng.HasPendingMisprediction();
      diag = s.eng.DiagnoseWindowStall(v.tick);
      if (!has_mispred) {
        if (max_rtt_opt) s.last_known_rtt_ms = *max_rtt_opt;
        const int64_t cooldown_us = rb_core::StallResendCooldownUs(max_rtt_opt.value_or(s.last_known_rtt_ms));
        req_count = s.eng.CollectMissingTicksForStall(v.tick, now_us, cooldown_us, reqs, &any_gap);
      }
      if (!s.stall_active) {
        s.stall_active = true;
        s.stall_start_us = now_us;
        s.stall_last_log_us = now_us;
        s.stall_first_tick = diag ? diag->earliest_missing_tick : (s.eng.ConfirmedTick() + 1u);
        s.stall_last_tick = s.stall_first_tick;
        s.stall_peer_num = (diag && diag->participant_idx < members)
                               ? doa4::rpo::NumberOfXuid(v.ids[diag->participant_idx]).value_or(0u)
                               : 0u;
        s.stall_frames = 0;
        s.stall_resends = 0;
        s.stall_was_gap = any_gap || (diag && diag->is_gap);
      } else {
        if (diag) {
          s.stall_last_tick = std::max(s.stall_last_tick, diag->earliest_missing_tick);
          if (diag->is_gap) s.stall_was_gap = true;
        }
        if (any_gap) s.stall_was_gap = true;
      }
      s.stall_resends += static_cast<uint32_t>(req_count);
    }
    doa4::rpo::Carrier* const carrier = doa4::rpo::live::MatchCarrier();
    const uint64_t local_id = LocalId(base);
    if (req_count > 0 && local_id != 0 && carrier) {
      for (size_t r = 0; r < req_count; ++r) {
        if (reqs[r].participant_idx >= members) continue;
        if (const auto dest_num = doa4::rpo::NumberOfXuid(v.ids[reqs[r].participant_idx])) {
          std::array<uint8_t, 25> req{};
          PutBe16(req.data() + 0, 23u);
          req[2] = 9u;
          PutBe64(req.data() + 3, v.match_id);
          PutBe16(req.data() + 11, 0u);
          PutBe64(req.data() + 13, local_id);
          PutBe32(req.data() + 21, 0x80000000u | reqs[r].tick);
          carrier->SendFromGameBothPaths(*dest_num, req);
        }
      }
    }
    if (!has_mispred && carrier) {
      // Clear arrival sequence, then immediately drain+recheck so an arrival consumed by WaitInput(0) is never lost.
      // Thereafter wait up to 8 ms total, draining on each wake and once more on timeout.
      carrier->WaitInput(std::chrono::microseconds(0));
      const auto drain_and_recheck = [&]() {
        std::lock_guard<std::mutex> lk(s.mu);
        DrainCarrierInputsLocked(s, v.match_id);
        if (s.eng.HasPendingMisprediction()) {
          has_mispred = true;
          return true;
        }
        decision = s.eng.PrepareTickInputs(next_tick, allow_predict, inputs, &used_pred, /*count_stall=*/false);
        return decision != rb_core::StepDecision::kWaitWindow;
      };
      if (!drain_and_recheck()) {
        const int64_t wait_deadline_us = NowUs() + 8000;
        for (;;) {
          const int64_t rem_us = wait_deadline_us - NowUs();
          if (rem_us <= 0) break;
          const bool woke = carrier->WaitInput(std::chrono::microseconds(rem_us));
          if (drain_and_recheck() || !woke) break;
        }
      }
    }
    if (decision == rb_core::StepDecision::kWaitWindow) {
      std::optional<std::string> stall_line;
      const int64_t after_us = NowUs();
      {
        std::lock_guard<std::mutex> lk(s.mu);
        s.eng.NoteWindowStall();
        ++s.stall_frames;
        if (s.stall_active && (after_us - s.stall_last_log_us) >= 1000000) {
          stall_line = TakeStallLogLocked(s, after_us, /*answered=*/false, /*clear=*/false);
        }
      }
      if (stall_line) REXLOG_INFO("[doa4][RPO] {}", *stall_line);
      ClearRemoteInputBits(base, next_tick, local_idx);
      if (out_skip_store_send) *out_skip_store_send = true;
      return true;
    }
  }

  if (decision == rb_core::StepDecision::kAdvanceReal || decision == rb_core::StepDecision::kAdvancePredicted) {
    std::optional<std::string> stall_line;
    {
      std::lock_guard<std::mutex> lk(s.mu);
      if (s.stall_active) stall_line = TakeStallLogLocked(s, NowUs(), /*answered=*/true, /*clear=*/true);
    }
    if (stall_line) REXLOG_INFO("[doa4][RPO] {}", *stall_line);
    InjectTickInputs(base, members, next_tick, inputs);
    if (out_skip_store_send) *out_skip_store_send = true;
    return true;
  }

  // kWaitLockstep: local input was ALREADY pre-sent above, so tell caller to skip duplicate store/send
  // while letting existing WaitForOthers lockstep wait run cleanly! Ensure guest ring holds our real local
  // input and any already-drained remote inputs for next_tick before handing off to WaitForOthers/sub_8242F6E0.
  std::optional<std::string> stall_line;
  {
    std::lock_guard<std::mutex> lk(s.mu);
    if (allow_predict && !s.eng.RoundFallback() && s.eng.Window() > 0 && next_tick > s.eng.ConfirmedTick() &&
        (next_tick - s.eng.ConfirmedTick()) > s.eng.Window()) {
      s.eng.NoteWindowStall();
    }
    if (s.stall_active) stall_line = TakeStallLogLocked(s, NowUs(), /*answered=*/false, /*clear=*/true);
    SyncGuestRingInputsLocked(base, s.eng, next_tick, next_tick);
  }
  if (stall_line) REXLOG_INFO("[doa4][RPO] {}", *stall_line);
  if (out_skip_store_send) *out_skip_store_send = true;
  return false;
}

void OnMatchStepPost(uint8_t* base, bool is_resim) {
  if (!Active()) return;
  const uint32_t tick_after = Load32(base, kNetmatch + mt::kNmTick);
  RuntimeState& s = St();
  std::lock_guard<std::mutex> lk(s.mu);
  if (is_resim) {
    s.eng.CompleteResimTick();
    // Keep g_resim_active true through the remainder of the final re-sim frame (until OnFrameHead starts the next
    // live frame) so slow-mo limiter, keepalive tick, and timeout hooks stay suppressed on every re-sim tick.
  } else {
    s.eng.NoteTickAdvanced(tick_after);
  }
}

}  // namespace doa4::rpo::rollback

// Suppress DOA4's room-member keepalive tick (sub_8242DFE8) and timeout check (sub_8242EE08) during rollback
// re-simulation passes so silence counters advance strictly at 60 Hz wall-clock live frames and never send
// duplicate 0x15 keepalives or falsely evict live peers during heavy re-simulation.
REX_HOOK_RAW(sub_8242DFE8) {
  if (doa4::rpo::rollback::ResimActive()) return;
  __imp__sub_8242DFE8(ctx, base);
}

REX_HOOK_RAW(sub_8242EE08) {
  if (doa4::rpo::rollback::ResimActive()) return;
  __imp__sub_8242EE08(ctx, base);
}

#endif  // defined(DOA4_ROLLBACK)
