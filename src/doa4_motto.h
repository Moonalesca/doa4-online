// Custom Xbox 360 profile motto support for Gambler's Paradise (stage 0x11), The D.W.A. Coliseum (stage 0x14),
// and DOA ONLINE lobbies (XPROFILE_GAMERCARD_MOTTO = 0x402C0011).
//
// Retail DOA4 queries the local profile motto via sub_82471F90(&DAT_833fecb0, slot, dst) (22 UTF-16BE code units =
// max 21 characters + NUL). Online lobbies copy the host's motto into g_net_MemberTable.hostInfo (0x833F9B04)
// in sub_824BB528 and relay it to joiners and spectators via Type 0x01 / Type 0x1A packets; when the motto is
// empty (0x0000), both stages restore their default Xbox 360 launch banner texture.
//
// Portable: standard library only, no OS/SDK headers. Covered by tests/host/motto_host_test.cpp.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>

namespace doa4::motto {

inline constexpr size_t kMaxMottoCodeUnits = 21u;
inline constexpr size_t kMottoUtf16BufUnits = 22u;
inline constexpr size_t kMottoUtf16BufBytes = kMottoUtf16BufUnits * 2u;  // 44 bytes

inline constexpr uint32_t kProfileTableAddr = 0x833FECB0u;
inline constexpr uint32_t kProfileSlots = 4u;

// Validates a UTF-8 motto string: empty is valid (restores default Xbox 360 launch motto); otherwise must be valid
// UTF-8 with no ASCII control characters (< 0x20 or 0x7F), BMP code points only (<= U+FFFF, matching DOA4's 65536-entry
// Unicode glyph table), and at most kMaxMottoCodeUnits (21) UTF-16 code units.
bool IsValidMotto(std::string_view utf8);

// Encodes `utf8` as big-endian UTF-16 into `out` (44 bytes), always zero-filling unused trailing bytes and
// NUL-terminating. Empty or invalid input writes all zeros (restoring retail's default Xbox 360 launch motto).
void EncodeMottoUtf16Be(std::string_view utf8, std::span<uint8_t, kMottoUtf16BufBytes> out);

// Process-wide thread-safe live motto mirror (initialized from doa4_motto cvar at startup and updated live by Extras).
void SetLocalMotto(std::string_view utf8);
std::string GetLocalMotto();

}  // namespace doa4::motto
