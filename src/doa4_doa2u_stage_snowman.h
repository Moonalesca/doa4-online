// In which rounds the snowman stands on Frozen Peaks: 1 in 16, as in DOA2U, and never in Story, Sparring or Command
// Training. No game or SDK types, so the host test (tests/host/doa2u_stage_snowman_host_test.cpp) runs the same code.
#pragma once

#include <cstdint>

namespace doa4::doa2u_stages {

// The mode byte (doa4_frame_data.h, kGameModeAddr). Not named here: 4 Time Attack and 6 Survival, fights like any other.
constexpr bool SnowmanMayStand(uint8_t mode) {
  constexpr uint8_t kStory = 3u, kSparring = 9u, kCommandTraining = 10u;
  return mode != kStory && mode != kSparring && mode != kCommandTraining;
}

namespace detail {

constexpr uint64_t SnowmanSplitMix64(uint64_t v) {
  v += 0x9E3779B97F4A7C15ull;
  v = (v ^ (v >> 30)) * 0xBF58476D1CE4E5B9ull;
  v = (v ^ (v >> 27)) * 0x94D049BB133111EBull;
  return v ^ (v >> 31);
}

}  // namespace detail

// Deterministic 1-in-16 roll for DOA ONLINE rooms (identical on fighters and spectators without touching fight RNG).
constexpr bool SnowmanOnlineRound(uint64_t match_id, uint32_t round_index, uint8_t mode) {
  const uint64_t h = detail::SnowmanSplitMix64(match_id ^ (static_cast<uint64_t>(round_index) * 0x9E3779B97F4A7C15ull));
  return (h & 0xFu) == 0u && SnowmanMayStand(mode);
}

class SnowmanDice {
 public:
  // `clock`: any clock, read once when the game starts. A scripted run (a recording that is compared with another one)
  // has the same rounds every time.
  constexpr SnowmanDice(bool scripted, uint64_t clock) : state_(scripted ? 0x51A7C32Du : Mixed(clock)) {}

  // Once per round, in every mode.
  constexpr bool NextRound(uint8_t mode) {
    state_ = state_ * 1664525u + 1013904223u;
    return ((state_ >> 16) & 0xFu) == 0u && SnowmanMayStand(mode);
  }

 private:
  // Two clocks that lie a tick apart must not give two games with the same first rounds (SplitMix64's last steps).
  static constexpr uint32_t Mixed(uint64_t v) { return static_cast<uint32_t>(detail::SnowmanSplitMix64(v)); }
  uint32_t state_;
};

}  // namespace doa4::doa2u_stages
