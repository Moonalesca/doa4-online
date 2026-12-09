#include "doa4_age_sync.h"

#include "doa4_suits_bust.h"

namespace doa4::age_sync {

namespace {

std::optional<uint32_t> ReadProfilePtr(const GuestBytes& g) {
  const uint32_t ptr = (uint32_t(g.Read(kProfilePtrAddr + 0)) << 24) |
                       (uint32_t(g.Read(kProfilePtrAddr + 1)) << 16) |
                       (uint32_t(g.Read(kProfilePtrAddr + 2)) << 8) |
                       uint32_t(g.Read(kProfilePtrAddr + 3));
  if (ptr < kProfileAddrMin || ptr >= kProfileAddrMax - kProfileAgeOffset) return std::nullopt;
  return ptr;
}

}  // namespace

uint8_t ClampGameAge(int age) {
  if (age < int(kGameAgeMin)) return kGameAgeMin;
  if (age > int(kGameAgeMax)) return kGameAgeMax;
  return static_cast<uint8_t>(age);
}

std::optional<uint32_t> ProfileAgeAddress(const GuestBytes& g) {
  const std::optional<uint32_t> ptr = ReadProfilePtr(g);
  if (!ptr) return std::nullopt;
  return *ptr + kProfileAgeOffset;
}

std::optional<uint8_t> ReadGameAge(const GuestBytes& g) {
  const std::optional<uint32_t> addr = ProfileAgeAddress(g);
  if (!addr) return std::nullopt;
  const uint8_t v = g.Read(*addr);
  if (v < kGameAgeMin || v > kGameAgeMax) return std::nullopt;
  return v;
}

bool WriteGameAge(const GuestBytes& g, int age) {
  const std::optional<uint32_t> addr = ProfileAgeAddress(g);
  if (!addr) return false;
  g.Write(*addr, ClampGameAge(age));
  return true;
}

void SyncState::Reset() {
  live_request_.store(kNoLiveRequest, std::memory_order_relaxed);
  pending_save_.store(0u, std::memory_order_relaxed);
  last_profile_ptr_ = 0u;
  baseline_age_ = 0u;
}

void SyncState::RequestLiveAge(int esc_wanted_age) {
  pending_save_.store(0u, std::memory_order_release);  // newer ESC edit supersedes any unconsumed Options/load save
  live_request_.store(int(ClampGameAge(esc_wanted_age)), std::memory_order_release);
}

FrameStep SyncState::ApplyFrame(const GuestBytes& g, bool session_active, bool esc_on, int esc_raw_age) {
  FrameStep out;
  if (session_active) {
    // Drop any queued request while in a session/replay; never touch local profile memory.
    if (live_request_.load(std::memory_order_relaxed) != kNoLiveRequest) {
      live_request_.exchange(kNoLiveRequest, std::memory_order_acquire);
    }
    return out;
  }

  const std::optional<uint32_t> ptr = ReadProfilePtr(g);
  if (!ptr) {
    last_profile_ptr_ = 0u;
    baseline_age_ = 0u;
    return out;
  }

  const uint32_t age_addr = *ptr + kProfileAgeOffset;

  // Profile appeared, switched, or was overwritten outside the Options screen (e.g., ups.dat save load into the
  // same slot buffer): align once. Options edits (sub_8251E1C8 -> NoteOptionsAge) update baseline_age_ immediately,
  // so cur == baseline_age_ after a player edit and this branch does not fight it.
  const uint8_t cur = g.Read(age_addr);
  if (cur >= kGameAgeMin && cur <= kGameAgeMax && (*ptr != last_profile_ptr_ || cur != baseline_age_)) {
    last_profile_ptr_ = *ptr;
    if (esc_on) {
      const uint8_t want = ClampGameAge(suits::bust::EffectiveAge(esc_raw_age, false));
      g.Write(age_addr, want);
      baseline_age_ = want;
      out.load = LoadOutcome::kPushedEscToGame;
      out.wrote_game_age = want;
    } else if (esc_raw_age < suits::bust::kAgeMin && cur != kGameAgeDefault && cur != kRetailAge) {
      // Never saved in ESC and the player's save already holds a customized Age: adopt it into ESC.
      baseline_age_ = cur;
      pending_save_.store(cur, std::memory_order_release);
      out.load = LoadOutcome::kAdoptedGameToEsc;
      out.adopted_age = cur;
    } else {
      // Box off (either never saved with retail default 17/18, or explicitly toggled off): align in-game to 18.
      g.Write(age_addr, kRetailAge);
      baseline_age_ = kRetailAge;
      out.load = LoadOutcome::kAlignedDefaultToGame;
      out.wrote_game_age = kRetailAge;
    }
  }

  // Apply any live request from the ESC menu (even on the same frame as profile load, ESC wins).
  if (live_request_.load(std::memory_order_relaxed) != kNoLiveRequest) {
    const int req = live_request_.exchange(kNoLiveRequest, std::memory_order_acquire);
    if (req != kNoLiveRequest) {
      const uint8_t clamped = ClampGameAge(req);
      g.Write(age_addr, clamped);
      baseline_age_ = clamped;
      last_profile_ptr_ = *ptr;
      out.wrote_game_age = clamped;
    }
  }

  return out;
}

std::optional<uint8_t> SyncState::NoteOptionsAge(const GuestBytes& g, bool session_active) {
  if (session_active) return std::nullopt;
  const std::optional<uint8_t> now = ReadGameAge(g);
  if (!now) return std::nullopt;
  if (baseline_age_ == 0u) {
    baseline_age_ = *now;
    return std::nullopt;
  }
  if (*now == baseline_age_) return std::nullopt;
  baseline_age_ = *now;
  pending_save_.store(*now, std::memory_order_release);
  return *now;
}

std::optional<uint8_t> SyncState::TakePendingSave() {
  const uint8_t v = pending_save_.exchange(0u, std::memory_order_acquire);
  if (v < kGameAgeMin || v > kGameAgeMax) return std::nullopt;
  return v;
}

SyncState& GlobalState() {
  static SyncState s;
  return s;
}

void RequestLiveAge(int esc_wanted_age) { GlobalState().RequestLiveAge(esc_wanted_age); }

std::optional<uint8_t> TakePendingSave() { return GlobalState().TakePendingSave(); }

}  // namespace doa4::age_sync
