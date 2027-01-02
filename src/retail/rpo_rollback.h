// Pure DOA ONLINE lobby rollback engine (Option A; zero SDK, zero Windows).
// Manages 2..4 fighting participants' 28-byte kNetmatch inputs across a 128-tick ring buffer,
// input prediction & misprediction detection, rollback planning, cut-key deduplication,
// time-sync frame pacing, and 0xFFB3 RB_CAP peer capability wire framing.
// Host-tested by tests/host/rpo_rollback_host_test.cpp.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>

namespace doa4::rpo::rb_core {

inline constexpr uint32_t kMaxParticipants = 4;
inline constexpr size_t kInputBytes = 28;
inline constexpr uint32_t kHistoryTicks = 128;
inline constexpr uint32_t kHistoryMask = kHistoryTicks - 1;
inline constexpr uint8_t kMaxWindow = 8;

// 8-byte chan 0 peer rollback-capability packet:
//   [0]=0xFF, [1]=0xB3, [2]=0x52 ('R' > 26), [3]=version (1), [4]=window (0..8), [5]=flags, [6..7]=0
// Strictly < 21 bytes with byte +2 > 26 (not 8 or 9) so older lockstep builds neither count
// nonmember_inputs nor dispatch in sub_8242BD10, dropping it harmlessly at sub_82449EA8's n < 21 check.
inline constexpr uint8_t kRbCapMagic0 = 0xFFu;
inline constexpr uint8_t kRbCapMagic1 = 0xB3u;
inline constexpr uint8_t kRbCapTag = 0x52u;
inline constexpr uint8_t kRbCapVersion = 1u;
inline constexpr size_t kRbCapBytes = 8;
inline constexpr uint8_t kRbCapFlagSuggestions = 0x01u;

struct RbCapInfo {
  uint8_t window = 0;
  uint8_t flags = 0;
};

// 18-byte chan 0 mid-frame input suggestion packet (0xFFB5):
//   [0]=0xFF, [1]=0xB5, [2]=0x53 ('S' > 26), [3]=version (1),
//   [4..7]=match_key (BE u32), [8..11]=tick (BE u32), [12..15]=pad_buttons (BE u32),
//   [16]=seq (1..255; 0 invalid), [17]=reserved (0)
inline constexpr uint8_t kRbSugMagic0 = 0xFFu;
inline constexpr uint8_t kRbSugMagic1 = 0xB5u;
inline constexpr uint8_t kRbSugTag = 0x53u;
inline constexpr uint8_t kRbSugVersion = 1u;
inline constexpr size_t kRbSugBytes = 18;
inline constexpr uint8_t kMaxSuggestionsPerTick = 3u;

inline constexpr uint32_t SuggestionMatchKey(uint64_t match_id) {
  return static_cast<uint32_t>(match_id) ^ static_cast<uint32_t>(match_id >> 32);
}

struct RbSuggestion {
  uint32_t match_key = 0;
  uint32_t tick = 0;
  uint32_t pad_buttons = 0;
  uint8_t seq = 0;
};

using InputBytes = std::array<uint8_t, kInputBytes>;

inline constexpr int64_t MakeCutKey(uint32_t epoch, uint32_t tick) {
  return (static_cast<int64_t>(epoch) << 32) | static_cast<int64_t>(tick);
}

// Tick about to be simulated on a live frame whose OnFrameHead saw `v.tick == current_tick`
// (OnMatchStepPre advances `next_tick = current_tick + 1`, matching RollbackPlan::first_resim_tick).
inline constexpr uint32_t LiveSfxTick(uint32_t current_tick) { return current_tick + 1u; }

enum class StepDecision : uint8_t {
  kAdvanceReal = 0,
  kAdvancePredicted = 1,
  kWaitLockstep = 2,
  kWaitWindow = 3,
};

// A refused savestate load leaves the wrongly predicted state in place. The refusals the driver returns come before any
// guest write, and one for a host thread caught at a bad moment clears by itself, so the load is asked again at every
// frame head with the match step held. Past this limit, or at once when the cut itself is lost, the round falls back to
// lockstep on that state (it may differ from the peers').
inline constexpr int64_t kLoadRetryLimitUs = 500000;
enum class LoadRefusal : uint8_t { kRetry = 0, kGaveUp = 1 };

// The test switch DOA4_RPO_SIM_REFUSE_LOADS=every,tries (rp_switch.h): what to do to one load attempt. Every `every`-th
// rollback has its first `tries` attempts refused; tries 0 loses its cut instead. `retry`: an attempt of the same rollback.
class LoadRefuser {
 public:
  enum class Act : uint8_t { kNone, kRefuse, kLoseCut };
  Act Next(uint32_t every, uint32_t tries, bool retry) {
    if (every == 0) return Act::kNone;
    if (!retry) {
      const bool chosen = ++rollbacks_ % every == 0;
      if (chosen && tries == 0) return Act::kLoseCut;
      left_ = chosen ? tries : 0;
    }
    if (left_ == 0) return Act::kNone;
    --left_;
    return Act::kRefuse;
  }

 private:
  uint32_t rollbacks_ = 0;
  uint32_t left_ = 0;
};

struct RollbackPlan {
  uint32_t load_cut_tick = 0;
  uint32_t first_resim_tick = 0;
  uint32_t target_tick = 0;
  uint32_t depth = 0;
};

struct MatchSummary {
  uint64_t match_id = 0;
  uint32_t ticks = 0;
  uint64_t rollbacks = 0;
  uint32_t max_depth = 0;
  uint64_t resim_frames = 0;
  uint64_t pred_hits = 0;
  uint64_t pred_misses = 0;
  uint64_t window_stalls = 0;
  uint64_t load_refused = 0;
  uint64_t proactive_resends = 0;
  uint64_t sug_sent = 0;
  uint64_t sug_recv = 0;
  uint64_t sug_used = 0;
  uint64_t sug_hit = 0;
  uint64_t sug_miss = 0;
  uint64_t sug_late_diff = 0;
  double load_us_sum = 0.0;
  double load_us_max = 0.0;
  double resim_us_sum = 0.0;
  double resim_us_max = 0.0;
};

struct MeterDelta {
  uint64_t rollbacks = 0;
  uint32_t max_depth = 0;
  uint64_t resim_frames = 0;
  uint64_t pred_hits = 0;
  uint64_t pred_misses = 0;
  uint64_t window_stalls = 0;
  uint64_t sug_sent = 0;
  uint64_t sug_recv = 0;
  uint64_t sug_used = 0;
  uint64_t sug_hit = 0;
  uint64_t sug_miss = 0;
  uint64_t sug_late_diff = 0;
};

// Compares two 28-byte DOA4 type-9 inputs for rollback misprediction detection.
// Bytes 0..3 hold DOA4's big-endian pad_buttons word (all 16 digital buttons + deadzoned LT/RT bits + deadzoned
// 8-way-octant-snapped LS/RS direction bits from input_PollPads / FUN_827755e8). Bytes 4..27 hold raw un-deadzoned
// analog floats that jitter every frame on resting/moving thumbsticks (especially from unpatched peers) and are not
// consumed by fight simulation; comparing bytes 0..3 eliminates false rollbacks without missing any real input change.
bool InputsEqualForRollback(const InputBytes& a, const InputBytes& b);

// Wire helpers for 0xFFB3 RB_CAP and 0xFFB5 RB_SUG (inline for header-only use in rpo_live.cpp).
inline std::array<uint8_t, kRbCapBytes> PackRbCap(uint8_t window, uint8_t flags = 0u) {
  const uint8_t w = window > kMaxWindow ? kMaxWindow : window;
  return {kRbCapMagic0, kRbCapMagic1, kRbCapTag, kRbCapVersion, w, flags, 0u, 0u};
}

inline bool IsRbCapPacket(std::span<const uint8_t> d) {
  return d.size() >= 3 && d[0] == kRbCapMagic0 && d[1] == kRbCapMagic1 && d[2] == kRbCapTag;
}

inline std::optional<RbCapInfo> ParseRbCapEx(std::span<const uint8_t> d) {
  if (d.size() < kRbCapBytes || d.size() >= 21) return std::nullopt;
  if (!IsRbCapPacket(d)) return std::nullopt;
  if (d[3] != kRbCapVersion) return std::nullopt;
  if (d[4] > kMaxWindow) return std::nullopt;
  return RbCapInfo{d[4], d[5]};
}

inline std::optional<uint8_t> ParseRbCap(std::span<const uint8_t> d) {
  const auto info = ParseRbCapEx(d);
  if (!info.has_value()) return std::nullopt;
  return info->window;
}

inline std::array<uint8_t, kRbSugBytes> PackRbSuggestion(const RbSuggestion& s) {
  return {
      kRbSugMagic0,
      kRbSugMagic1,
      kRbSugTag,
      kRbSugVersion,
      static_cast<uint8_t>(s.match_key >> 24),
      static_cast<uint8_t>(s.match_key >> 16),
      static_cast<uint8_t>(s.match_key >> 8),
      static_cast<uint8_t>(s.match_key),
      static_cast<uint8_t>(s.tick >> 24),
      static_cast<uint8_t>(s.tick >> 16),
      static_cast<uint8_t>(s.tick >> 8),
      static_cast<uint8_t>(s.tick),
      static_cast<uint8_t>(s.pad_buttons >> 24),
      static_cast<uint8_t>(s.pad_buttons >> 16),
      static_cast<uint8_t>(s.pad_buttons >> 8),
      static_cast<uint8_t>(s.pad_buttons),
      s.seq,
      0u,
  };
}

inline bool IsRbSuggestionPacket(std::span<const uint8_t> d) {
  return d.size() >= 3 && d[0] == kRbSugMagic0 && d[1] == kRbSugMagic1 && d[2] == kRbSugTag;
}

inline std::optional<RbSuggestion> ParseRbSuggestion(std::span<const uint8_t> d) {
  if (d.size() != kRbSugBytes) return std::nullopt;
  if (!IsRbSuggestionPacket(d)) return std::nullopt;
  if (d[3] != kRbSugVersion) return std::nullopt;
  if (d[16] == 0u) return std::nullopt;
  auto be32 = [&](size_t off) -> uint32_t {
    return (static_cast<uint32_t>(d[off]) << 24) | (static_cast<uint32_t>(d[off + 1]) << 16) |
           (static_cast<uint32_t>(d[off + 2]) << 8) | static_cast<uint32_t>(d[off + 3]);
  };
  return RbSuggestion{be32(4), be32(8), be32(12), d[16]};
}

// Exact DOA4 Stage 1 (input_PollPads + FUN_827755e8) + Stage 2 (Function_824F34D8) pad_buttons encoder.
struct RawPadSnapshot {
  uint16_t buttons = 0;
  uint8_t lt = 0, rt = 0;
  int16_t lx = 0, ly = 0, rx = 0, ry = 0;
};

struct PadMgrConfig {
  uint8_t octant_mode = 1;
  int16_t ls_dz = 7849, rs_dz = 8689, trig_dz = 30;
  int16_t ls_rad = 0, rs_rad = 0, lt_dz2 = 0, rt_dz2 = 0;
};

struct PadBitRemapPair {
  uint32_t in_mask = 0;
  uint32_t out_mask = 0;
};

inline constexpr size_t kPadBitRemapPairs = 24;
using PadBitRemapTable = std::array<PadBitRemapPair, kPadBitRemapPairs>;

uint32_t EncodeDoa4PadButtons(const RawPadSnapshot& raw, const PadMgrConfig& cfg, const PadBitRemapTable& remap);

// Returns opposite D-pad direction bits for any D-pad direction held in `buttons`.
uint16_t OppositeDpadMask(uint16_t buttons);

// Mirrors SDK TapLatch between checkpoints: newly pressed buttons stay latched until the next Reset(),
// except holding an opposite D-pad direction clears the opposing latched D-pad bit.
class MidframeTapMirror {
 public:
  void Reset(uint16_t initial_buttons);
  uint16_t Step(uint16_t cur_buttons);

 private:
  uint16_t prev_ = 0;
  uint16_t latched_ = 0;
};

// Token-bucket rate limiter for relayed mid-frame suggestions (25 pkt/s, burst 3, single relay target only).
class RelaySuggestionBudget {
 public:
  void Reset();
  bool Allow(int64_t now_us, size_t relay_target_count);

 private:
  double tokens_ = 3.0;
  int64_t last_us_ = 0;
  bool has_last_ = false;
};

// Per-peer observation for multi-peer time-sync frame pacing.
struct PeerPaceSample {
  uint32_t max_remote_frame = 0;
  std::optional<uint32_t> rtt_ms;
};

// Three-zone frame-period pacer (multi-peer overload):
//   - Returns 0 if peers is empty, any peer has max_remote_frame == 0, or ema_ahead == nullptr.
//   - When any peer's rtt_ms is std::nullopt (unknown RTT during e.g. a relay<->direct switch), holds exact 16667 us
//     without corrupting *ema_ahead.
//   - Computes ahead_i = (local_tick - (peer_i.max_remote_frame - delay)) - peer_i.rtt_ms / 33.333f per peer
//     using that peer's own RTT, then takes raw_ahead = max_i(ahead_i) so a slow low-ping peer is never hidden
//     behind a high-ping peer in 3-4 player Tag rooms.
//   - Smooths into *ema_ahead (0.85 / 0.15).
//   - Behind (<= -0.75f) -> 16000 us catch-up (~62.5 Hz);
//     mildly behind (-0.75f, -0.45f] -> 16367..16617 us gentle catch-up (~60.2-61.1 Hz, never below 60 FPS);
//     deadband (-0.45f, +0.65f) in 1v1 or (-0.45f, +2.50f) in multi-peer Tag -> exact 16667 us (60.000 Hz);
//     1v1 mildly ahead [+0.65f, +2.50f) -> 16697..16792 us micro-brake (~59.55-59.89 Hz) so asymmetric ~0.7-1.0 frame
//     offsets converge even if the lagging peer is VSync-locked at 60 Hz;
//     ahead (>= +2.50f) -> gentle braking capped at 17167 us (>= 58.25 Hz).
int ComputeFramePaceUs(uint32_t local_tick, std::span<const PeerPaceSample> peers, uint32_t delay, float* ema_ahead);

// Single-peer convenience wrapper around ComputeFramePaceUs(local_tick, peers, delay, ema_ahead).
int ComputeFramePaceUs(uint32_t local_tick, uint32_t min_remote_max_frame, uint32_t delay,
                       std::optional<uint32_t> max_rtt_ms, float* ema_ahead);

// Non-fight scene frame-period pacer (intros, round resets, KO breaks, win poses where peers send at RoomSceneLead):
// Uses a wider (-1.25f, +1.25f) deadband than ComputeFramePaceUs so a +/-1 frame lead mismatch between builds or p90
// ping hysteresis stays locked at 16667 us (60.000 Hz), while a 2+ frame round-reset hitch converges cleanly before
// FIGHT! instead of stalling WaitForOthers for dozens of consecutive frames.
int ComputeSceneFramePaceUs(uint32_t local_tick, std::span<const PeerPaceSample> peers, uint32_t scene_lead,
                            float* ema_ahead);

// Guards time-sync pacing across send-lead transitions (e.g. scene lead 4 -> fight delay 1 at FIGHT!, or 1 -> 4 at KO!):
// resets *ema_ahead and holds 16667 us while pre-sent ticks from the previous lead drain and packets at the new lead
// cross one-way transit.
class PaceLeadTracker {
 public:
  void Reset();
  // Returns true while settling (caller holds 16667 us and skips Compute*FramePaceUs); false when ready to pace.
  bool Step(uint32_t pace_lead, uint32_t rtt_ms, float* ema_ahead);

 private:
  bool active_ = false;
  uint32_t last_lead_ = 0;
  uint32_t settle_ticks_ = 0;
};

// Guest vblank rate (Hz) to apply to gpu.vblank_rate during rollback catch-up:
//   - Returns 0.0 (title 60 Hz default) when pace_us <= 0 or pace_us >= 16667 (inactive, synced, or braking).
//   - Returns 1e6 / pace_us quantized to 0.25 Hz steps and clamped to [60.25, 62.5] Hz when pace_us < 16667,
//     so the SDK's 60 Hz guest VBlank thread actually permits catch-up instead of capping PaceLiveFrame at 60.00 Hz.
double CatchupVblankRateHz(int pace_us);

// Phase-locked live-frame deadline step:
//   - Resets *next_deadline_us = 0 and returns 0 when target_us <= 0.
//   - Anchors *next_deadline_us = now_us on the first frame (*next_deadline_us == 0) and returns 0.
//   - Advances *next_deadline_us += target_us. If now_us ran past *next_deadline_us (e.g. a rollback resim burst),
//     preserves up to 1 frame (16667 us) of phase catch-up even during gentle braking so single-frame resim bursts
//     recover cleanly without permanently dropping ticks or bursting >1 frame after long stalls.
//   - Returns microseconds to sleep (clamped to [0, 25000]).
int64_t AdvancePaceDeadlineUs(int64_t now_us, int target_us, int64_t* next_deadline_us);

// Wall-clock polling window for mid-frame input suggestions, anchored to the frame's actual wake time.
struct MidframePollWindow {
  bool arm = false;
  int64_t anchor_us = 0;      // frame wake time used as base for +4500/+8500/+12000 checkpoints
  int64_t window_end_us = 0;  // latest allowed checkpoint timestamp (leaving >=4.5 ms buffer)
};
MidframePollWindow ComputeMidframePollWindow(int64_t frame_wake_us, int64_t arm_now_us, int last_pace_us);

// ---- The local input that goes out in one step ----
// Which input a copy plays for a tick is settled by the first bytes it sent for it, so each copy may choose for itself how
// far ahead it sends (np_rules.h RoomSceneLead): the match's delay in the fight, further ahead in the scenes that are not
// predicted. The other copies need not know.

// The ticks to send in the step that plays next_tick, first..last: those from next_tick + match_delay up to
// next_tick + lead that have not gone out yet. Empty while a larger lead from before is being used up.
struct SendSpan {
  uint32_t first = 1;
  uint32_t last = 0;
  bool Empty() const { return first > last; }
};
SendSpan LocalSendSpan(uint32_t next_tick, uint32_t match_delay, uint32_t lead, uint32_t sent_max_tick);

class RollbackEngine;

// The last 32 ticks of input this copy sent. It outlives the engine, for three uses:
//   - The game's own store (sub_8242F270) still runs when a match ends (end_armed) or the engine is off, and writes the pad
//     for tick + delay; with a larger lead that tick is on its way already, and new bytes for it would be played on this
//     copy only. Keep() gives what must stand in the ring.
//   - An engine that is reset inside a match has forgotten what went out: it takes it from here before anything is sent.
//   - A copy that is still playing can ask for a tick after this copy has ended the match. The game's own handler only goes
//     back 2 * delay ticks from the end, and the other copy may be up to its lead behind (AnswerAfterEnd).
class SentInputs {
 public:
  static constexpr uint32_t kTicks = 32;

  uint64_t MatchId() const { return match_id_; }
  uint32_t MaxTick() const { return max_tick_; }
  void Note(uint64_t match_id, uint32_t tick, const InputBytes& bytes);
  // The bytes sent for this match's tick, or null.
  const InputBytes* Find(uint64_t match_id, uint32_t tick) const;
  // The same, or `stored` when none were sent.
  InputBytes Keep(uint64_t match_id, uint32_t tick, const InputBytes& stored) const;
  // What to answer to a request for `tick` when the engine no longer runs this match: only up to end_tick, the last tick
  // this copy played. A request beyond the end is the game's to answer (with the input while it is still in the ring, else
  // with "the match ended at ..").
  const InputBytes* AnswerAfterEnd(uint64_t match_id, uint32_t tick, uint32_t end_tick) const;
  // Records what was sent for next_tick and later in an engine that has forgotten it, so nothing goes out twice.
  void GiveTo(RollbackEngine& eng, uint64_t match_id, uint32_t next_tick) const;

 private:
  struct Slot {
    bool sent = false;
    uint32_t tick = 0;
    InputBytes bytes{};
  };
  uint64_t match_id_ = 0;
  uint32_t max_tick_ = 0;
  std::array<Slot, kTicks> slots_{};
};

// Proactive resend tuning: cooldown >= 60 ms and >= 1.25 * RTT (never shorter than 1 full RTT),
// and distinct age thresholds for out-of-order gaps (fast, 2 ticks) vs trailing-head peer stalls.
int64_t ProactiveResendCooldownUs(uint32_t max_rtt_ms);
// Faster resend cooldown while actively stalled at the rollback window edge: 0.75 * RTT clamped to [50 ms, 90 ms].
// Combined with kMaxStallBurst (4 ticks per burst), caps single-peer stall resend load at <= 80 reqs/s, staying well
// below d4ro's 240/s per-player UDP rate limit even when multiple Tag peers stall simultaneously.
inline constexpr size_t kMaxStallBurst = 4;
// Minimum wall-clock silence since a remote peer last advanced its frontier (max_remote_frame) before requesting a
// trailing-head resend (is_gap == false). Confirmed out-of-order gaps (max_remote_frame > earliest_missing) bypass
// this gate completely; slow-FPS peers streaming sequentially (e.g. 20..55 FPS) stay below 80 ms and stop spamming
// futile both-paths resends, while real 60 FPS blackouts exceed 80 ms before or right as the rollback window fills.
inline constexpr int64_t kTrailingHeadQuietUs = 80000;
int64_t StallResendCooldownUs(uint32_t max_rtt_ms);
uint32_t ProactiveResendMinAgeTicks(uint32_t max_rtt_ms, uint32_t delay, bool is_gap);

struct StallResendReq {
  uint32_t participant_idx = 0;
  uint32_t tick = 0;
};

struct StallDiag {
  uint32_t participant_idx = kMaxParticipants;
  uint32_t earliest_missing_tick = 0;
  bool is_gap = false;  // peer already delivered a newer frame > earliest_missing_tick
};

// Formatters for game.log structured telemetry.
std::string MeterLine(uint64_t match_id, uint32_t delay, uint8_t window, const MeterDelta& d, float ahead_ema,
                      int pace_us);
std::string SummaryLine(const MatchSummary& s);

class RollbackEngine {
 public:
  void Reset();

  // Synchronizes match identity and participants. Returns the completed previous match summary if a match ended.
  std::optional<MatchSummary> SyncMatch(uint64_t match_id, uint32_t state, uint32_t member_count,
                                        const uint64_t xuids[kMaxParticipants], uint32_t local_index, uint32_t delay,
                                        uint8_t window);

  bool Active() const { return active_; }
  uint64_t MatchId() const { return match_id_; }
  uint32_t Epoch() const { return epoch_; }
  uint32_t MemberCount() const { return member_count_; }
  uint32_t LocalIndex() const { return local_index_; }
  uint32_t Delay() const { return delay_; }
  uint8_t Window() const { return window_; }

  // Local 128-tick input history (recorded when sending tick + delay; survives rollback guest-ring rewinds).
  bool HasRealInput(uint32_t participant_index, uint32_t tick) const;
  bool HasAllRemoteReal(uint32_t tick) const;
  bool GetRealInput(uint32_t participant_index, uint32_t tick, InputBytes* out) const;
  void RecordLocalInput(uint32_t tick, const InputBytes& bytes);
  bool GetLocalInput(uint32_t tick, InputBytes* out) const;
  uint32_t LocalSentMaxTick() const { return local_sent_max_tick_; }

  // Remote input arrival (accepts late ticks <= simulated_tick and compares against any prediction used).
  // Optional monotonic `now_us` (> 0) records when this participant's frontier (max_remote_frame) advanced so
  // trailing-head resend gates can distinguish an actively streaming slow-FPS peer from a silent blackout.
  void OnRemoteInput(uint64_t match_id, uint64_t sender_xuid, uint32_t tick, const InputBytes& bytes,
                     int64_t now_us = 0);

  // Advisory mid-frame input suggestion (0xFFB5): never updates confirmed/frontier state or triggers rollback.
  void NoteSuggestionsSent(uint32_t count);
  void OnRemoteSuggestion(uint32_t match_key, uint64_t sender_xuid, uint32_t tick, uint32_t pad_buttons, uint8_t seq);

  // Checks if a misprediction occurred for any tick <= current_tick.
  std::optional<RollbackPlan> CheckRollback(uint32_t current_tick) const;

  // Commits a rollback plan and enters re-sim mode.
  void BeginResim(const RollbackPlan& plan);
  bool ResimActive() const { return resim_active_; }
  uint32_t ResimNextTick() const { return resim_next_tick_; }
  uint32_t ResimTargetTick() const { return resim_target_tick_; }
  bool ResimFirstFrame() const { return resim_first_frame_; }
  void ClearResimFirstFrame() { resim_first_frame_ = false; }
  void CompleteResimTick();
  void AbortResim();

  // Populates all member_count inputs for `tick` (local + remote real or predicted).
  // When `count_stall` is false, window_stalls counters are left unchanged (used before a short wait+recheck).
  StepDecision PrepareTickInputs(uint32_t tick, bool allow_predict,
                                 std::array<InputBytes, kMaxParticipants>& out_inputs, bool* out_used_prediction,
                                 bool count_stall = true);
  void NoteWindowStall();

  // Cut-key deduplication (prevents pushing duplicate keys on stalled/non-advancing frames).
  bool ShouldSaveCut(int64_t cut_key) const { return !has_last_saved_cut_ || cut_key != last_saved_cut_key_; }
  // During re-sim, ticks < confirmed_tick_ can never be rolled back to again (earliest misprediction is confirmed + 1).
  bool ShouldSaveResimCut(uint32_t done_tick) const {
    return active_ && done_tick >= confirmed_tick_ && ShouldSaveCut(MakeCutKey(epoch_, done_tick));
  }
  void NoteCutSaved(int64_t cut_key) {
    has_last_saved_cut_ = true;
    last_saved_cut_key_ = cut_key;
  }
  void ClearSavedCut() { has_last_saved_cut_ = false; }

  uint32_t ConfirmedTick() const { return confirmed_tick_; }
  // The newest tick whose state is final: its inputs are confirmed and no pending rollback will undo it.
  uint32_t SettledTick() const {
    return has_mispred_ && earliest_mispred_tick_ <= confirmed_tick_ ? earliest_mispred_tick_ - 1u : confirmed_tick_;
  }
  bool HasPendingMisprediction() const { return active_ && has_mispred_; }
  bool HasUnconfirmed(uint32_t current_tick) const { return active_ && current_tick > confirmed_tick_; }
  bool HasPredictedBefore(uint32_t tick) const;
  uint32_t MinRemoteMaxFrame() const;
  uint32_t ParticipantMaxRemoteFrame(uint32_t participant_index) const;

  // CheckRollback's plan could not be loaded at now_us (any monotonic clock). kRetry: the plan stays, and
  // PrepareTickInputs answers kWaitWindow until BeginResim. kGaveUp: can_retry is false, or kLoadRetryLimitUs have passed
  // since the first refusal; the misprediction is dropped and the round runs in lockstep (RoundFallback).
  LoadRefusal NoteLoadRefused(int64_t now_us, bool can_retry);
  bool LoadHeld() const { return load_held_; }
  bool RoundFallback() const { return round_fallback_; }
  void ClearRoundFallback();

  // Returns true (and updates per-participant resend cooldown) if a remote participant is missing
  // a tick <= current_tick that is at least `min_age_ticks` old (or `stall_min_age_ticks` when no newer
  // frame beyond that tick has arrived from that participant yet) and past `cooldown_us`.
  // For trailing-head misses (`!is_gap`), suppresses futile resends while `trailing_quiet_us > 0` and the
  // participant's frontier (`max_remote_frame`) advanced less than `trailing_quiet_us` ago.
  bool NeedsProactiveResend(uint32_t current_tick, uint32_t min_age_ticks, int64_t now_us, int64_t cooldown_us,
                            uint32_t* out_participant_idx, uint32_t* out_tick, uint32_t stall_min_age_ticks = 0,
                            int64_t trailing_quiet_us = kTrailingHeadQuietUs);

  // Collects missing ticks in [confirmed_tick_ + 1 .. current_tick] (capped to kMaxWindow ticks per peer) for remote
  // participants whose stall resend cooldown has elapsed. Updates per-participant resend timestamp and increments
  // summary_.proactive_resends for each emitted request.
  // For trailing-head misses (`max_remote_frame <= earliest_missing`), suppresses bursts while `trailing_quiet_us > 0`
  // and the participant's frontier advanced less than `trailing_quiet_us` ago.
  size_t CollectMissingTicksForStall(uint32_t current_tick, int64_t now_us, int64_t cooldown_us,
                                     std::span<StallResendReq> out, bool* out_any_gap = nullptr,
                                     int64_t trailing_quiet_us = kTrailingHeadQuietUs);

  // Read-only inspection of the earliest missing remote tick blocking confirmation at `current_tick`.
  std::optional<StallDiag> DiagnoseWindowStall(uint32_t current_tick) const;

  void NoteLoadTimingUs(double us);
  void NoteResimTimingUs(double us);
  void NoteTickAdvanced(uint32_t tick);

  const MatchSummary& Summary() const { return summary_; }
  MeterDelta TakeMeterDelta();

 private:
  struct Slot {
    bool has_real = false;
    uint32_t real_tick = 0;
    InputBytes real_bytes{};
    bool has_used = false;
    uint32_t used_tick = 0;
    InputBytes used_bytes{};
    bool used_predicted = false;
    bool used_from_sug = false;
    bool sug_used_counted = false;
    uint32_t sug_used_counted_tick = 0;
    bool has_sug = false;
    uint8_t sug_seq = 0;
    uint32_t sug_tick = 0;
    uint32_t sug_buttons = 0;
  };

  struct Participant {
    uint64_t xuid = 0;
    std::array<Slot, kHistoryTicks> ring{};
    bool has_last_confirmed = false;
    uint32_t last_confirmed_tick = 0;
    InputBytes last_confirmed_bytes{};
    uint32_t max_remote_frame = 0;
    int64_t last_remote_advance_us = 0;
    uint32_t last_resend_tick = 0;
    int64_t last_resend_us = 0;
    uint32_t last_stall_resend_tick = 0;
    int64_t last_stall_resend_us = 0;
  };

  void AdvanceConfirmedTick();
  void ClearPredictedMarkers();
  int FindParticipant(uint64_t xuid) const;
  void ResetMatchState();

  bool active_ = false;
  uint32_t epoch_ = 0;
  uint64_t match_id_ = 0;
  uint32_t member_count_ = 0;
  uint32_t local_index_ = 0;
  uint32_t delay_ = 1;
  uint8_t window_ = 0;

  std::array<Participant, kMaxParticipants> participants_{};
  uint32_t confirmed_tick_ = 0;
  uint32_t local_sent_max_tick_ = 0;
  bool has_mispred_ = false;
  uint32_t earliest_mispred_tick_ = 0;

  bool resim_active_ = false;
  uint32_t resim_next_tick_ = 0;
  uint32_t resim_target_tick_ = 0;
  bool resim_first_frame_ = false;

  bool has_last_saved_cut_ = false;
  int64_t last_saved_cut_key_ = -1;
  bool round_fallback_ = false;
  bool load_held_ = false;
  int64_t load_refused_us_ = 0;  // the first refusal of the held plan

  MatchSummary summary_{};
  MeterDelta meter_{};
};

}  // namespace doa4::rpo::rb_core
