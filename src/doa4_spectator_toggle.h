// Header-only pure logic for DOA ONLINE spectator HUD camera icon toggle (no SDK, no Win32 headers).
// Remaps local spectator camera icon toggle (sprite 0x000201D9) to Xbox B / Kick (0x20u),
// suppressed when Start (0x100u) is held or the online chat text input box is open.
#pragma once

#include <cstdint>

namespace doa4::spectator {

inline constexpr uint32_t kCameraSpriteId = 0x000201D9u;
inline constexpr uint32_t kToggleButtonBit = 0x20u;   // DOA4 Kick / Xbox B
inline constexpr uint32_t kStartButtonBit = 0x100u;   // DOA4 Start

// Returns true when a local pad edge should toggle the spectator HUD camera icon visibility.
constexpr bool ShouldToggleCameraIcon(uint32_t edge, uint32_t held, bool chat_input_open) noexcept {
  return !chat_input_open && (edge & kToggleButtonBit) != 0u && (held & kStartButtonBit) == 0u;
}

}  // namespace doa4::spectator
