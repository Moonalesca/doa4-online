// DOA ONLINE post-match ready-up & back-out: pure wire codec, state machine, and HUD publisher.
// Standard library only so tests/host/rpo_ready_host_test.cpp builds this file alone.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

namespace doa4::rpo::ready {

// Safe magic prefix on chan 0 (kChanGame): DOA4 game datagrams' BE16 length at +0 is <= 1208,
// and rpo_match uses 0xFFB1 for input bundles.
inline constexpr uint16_t kMagic = 0xFFB2;
inline constexpr uint8_t kVersion = 1;
inline constexpr size_t kPacketSize = 14;

inline constexpr uint32_t kTimeoutMs = 20000;
inline constexpr uint32_t kHeartbeatMs = 250;
inline constexpr uint32_t kPeerStaleMs = 2000;
inline constexpr uint32_t kHudStaleMs = 200;
inline constexpr uint32_t kSessionGapMs = 1500;
inline constexpr uint32_t kTurnChimeSampleRate = 44100;

enum class Kind : uint8_t {
  kWait = 1,
  kReady = 2,
};

struct Packet {
  Kind kind = Kind::kWait;
  uint64_t sender_xuid = 0;
  uint8_t queue_gen = 0;
  uint8_t secs_left = 0;
};

bool IsPacket(std::span<const uint8_t> d);
std::array<uint8_t, kPacketSize> Encode(const Packet& p);
std::optional<Packet> Decode(std::span<const uint8_t> d);

enum class HudMode : uint8_t {
  kNone = 0,
  kChallengerWait = 1,
  kChallengerReady = 2,
  kBackingOut = 3,
  kLeaderWait = 4,
};

struct HudState {
  HudMode mode = HudMode::kNone;
  std::string peer_name;
  uint8_t secs_left = 0;
  bool operator==(const HudState&) const = default;
};

struct QueueSlot {
  uint64_t xuid = 0;
  std::string name;
};

struct TickInput {
  uint64_t now_ms = 0;
  uint8_t room_mode = 0;       // 0=standard/winner-stays, 1=survival, 2=tournament, 3=tag/team
  uint8_t queue_gen = 0;       // low byte of queue version (0x833FBF68 + 54)
  uint64_t local_xuid = 0;
  int role = -1;               // sub_8243C3B0(): 1=leader, 0=other fighter, -1=spectator
  uint32_t required_count = 2; // sub_824B10C8()
  bool leaving = false;        // *(u32*)(0x833FBF68 + 912) == 2
  std::vector<QueueSlot> queue;
  bool press_a = false;
  bool press_b = false;
};

struct TickOutput {
  std::optional<Packet> send_to_leader;
  uint64_t leader_xuid = 0;
  bool trigger_back_out = false;
  bool gate_leader_continue = false;
  bool fire_leader_continue = false;
  bool notify_challenger_turn = false;
  HudState hud;
};

class State {
 public:
  void OnPacket(const Packet& p, uint64_t now_ms);
  void NoteLeaderWantsContinue();
  void Reset();
  TickOutput Tick(const TickInput& in);

 private:
  struct PeerEntry {
    Kind kind = Kind::kWait;
    uint8_t queue_gen = 0;
    uint8_t secs_left = 0;
    uint64_t last_seen_ms = 0;
  };

  bool active_ = false;
  uint8_t last_queue_gen_ = 0;
  uint64_t last_tick_ms_ = 0;
  uint64_t entered_ms_ = 0;
  uint64_t last_send_ms_ = 0;
  bool has_sent_ = false;
  bool local_ready_ = false;
  bool local_backing_out_ = false;
  bool leader_wants_continue_ = false;
  bool challenger_notified_ = false;
  std::unordered_map<uint64_t, PeerEntry> peers_;
};

// Thread-safe HUD state published by the guest post-match hook and polled by NetOverlay.
void PublishHud(const HudState& hud, uint64_t now_ms);
HudState PublishedHud(uint64_t now_ms);

// Thread-safe one-shot turn notification latch: raised by the guest hook when the local player
// enters challenger ready-up wait, and consumed on the UI thread to play a ping + flash taskbar.
void NoteChallengerTurn();
bool TakeChallengerTurnNotification();

// True when a consumed turn latch should trigger the platform chime + taskbar flash.
// Callers always consume TakeChallengerTurnNotification() first so re-enabling cannot fire a stale ping.
constexpr bool ShouldNotifyChallengerTurn(bool latch_taken, HudMode mode, bool has_window, bool ping_enabled) {
  return latch_taken && mode == HudMode::kChallengerWait && has_window && ping_enabled;
}

// Ready-up turn ping chime volume percentage (0% = muted audio while still flashing unfocused taskbar; 100% = default).
inline constexpr int kTurnChimeVolumeMin = 0;
inline constexpr int kTurnChimeVolumeDefault = 100;
inline constexpr int kTurnChimeVolumeMax = 200;

constexpr int ClampTurnChimeVolumePercent(int volume_percent) {
  return volume_percent < kTurnChimeVolumeMin
             ? kTurnChimeVolumeMin
             : (volume_percent > kTurnChimeVolumeMax ? kTurnChimeVolumeMax : volume_percent);
}

// Builds an in-memory 44.1 kHz 16-bit mono PCM WAV two-note chime for challenger turn pings,
// scaled by `volume_percent` (clamped to [kTurnChimeVolumeMin, kTurnChimeVolumeMax]; 100 = default gain).
std::vector<uint8_t> BuildTurnChimeWav(int volume_percent = kTurnChimeVolumeDefault);

}  // namespace doa4::rpo::ready
