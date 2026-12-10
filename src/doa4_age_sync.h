// Two-way synchronization between the ESC Extras Age slider (doa4_bust_age_on / doa4_bust_age, 1..99)
// and DOA4's in-game Options Age setting (*(u32*)0x83035CC8 + 0x1F, valid range 13..99, default 17).
//
// Pure logic over GuestBytes so host tests run without the game. Guest hooks live in doa4_age_sync_hooks.cpp.
// Offline only: online sessions and replays lock bust age to SessionBust and never touch the local profile.
#pragma once

#include <atomic>
#include <cstdint>
#include <optional>

#include "doa4_guest.h"

namespace doa4::age_sync {

inline constexpr uint32_t kProfilePtrAddr = 0x83035CC8u;
inline constexpr uint32_t kProfileAgeOffset = 0x1Fu;
inline constexpr uint32_t kProfileAddrMin = 0x10000000u;
inline constexpr uint32_t kProfileAddrMax = 0xC0000000u;

inline constexpr uint8_t kGameAgeMin = 13u;
inline constexpr uint8_t kGameAgeMax = 99u;
inline constexpr uint8_t kGameAgeDefault = 17u;  // retail DOA4 init/reset value (sub_82306318 / sub_8251E1C8)
inline constexpr uint8_t kRetailAge = 18u;       // retail DOA4 bust physics baseline (doa4_suits_bust.h)

// Clamps any ESC age (1..99) into DOA4's valid save/display range (13..99).
// Values below 13 fail save_ValidateOptionBlockBytes (sub_82305CA0) and index negatively in sub_823A3200.
uint8_t ClampGameAge(int age);

// Address of the active profile's Age byte (*(u32*)0x83035CC8 + 0x1F), or nullopt if no valid profile is loaded.
std::optional<uint32_t> ProfileAgeAddress(const GuestBytes& g);

// Reads the active profile's Age byte if valid and within 13..99.
std::optional<uint8_t> ReadGameAge(const GuestBytes& g);

// Writes ClampGameAge(age) to the active profile's Age byte; returns false if no valid profile is loaded.
bool WriteGameAge(const GuestBytes& g, int age);

enum class LoadOutcome : uint8_t {
  kNone,
  kPushedEscToGame,
  kAdoptedGameToEsc,
  kAlignedDefaultToGame,
};

struct FrameStep {
  LoadOutcome load = LoadOutcome::kNone;
  std::optional<uint8_t> wrote_game_age;
  std::optional<uint8_t> adopted_age;
};

class SyncState {
 public:
  void Reset();

  // UI thread -> game thread: queue a clamped write to profile + 0x1F on the next offline frame.
  void RequestLiveAge(int esc_wanted_age);

  // Game thread, once per frame: handles profile load/switch synchronization and pending ESC live writes.
  // Drops requests and leaves guest memory untouched while session_active is true.
  FrameStep ApplyFrame(const GuestBytes& g, bool session_active, bool esc_on, int esc_raw_age);

  // Game thread, after sub_8251E1C8 (Options Age screen step): notes a player change vs baseline and queues a UI save.
  // Returns the newly noted age if it changed, or nullopt otherwise.
  std::optional<uint8_t> NoteOptionsAge(const GuestBytes& g, bool session_active);

  // UI thread: consumes the latest pending in-game Age choice to persist to cvars + dead_or_alive_4.toml.
  std::optional<uint8_t> TakePendingSave();

 private:
  static constexpr int kNoLiveRequest = -1;

  std::atomic<int> live_request_{kNoLiveRequest};
  std::atomic<uint8_t> pending_save_{0u};
  // Game-thread only:
  uint32_t last_profile_ptr_ = 0u;
  uint8_t baseline_age_ = 0u;
};

// Process-wide convenience wrappers (hooks and UI call these; host tests instantiate SyncState directly).
SyncState& GlobalState();
void RequestLiveAge(int esc_wanted_age);
std::optional<uint8_t> TakePendingSave();
void OnFrame(uint8_t* base);

}  // namespace doa4::age_sync
