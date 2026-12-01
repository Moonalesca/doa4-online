// Repeated inputs in DOA ONLINE room matches (match-wait plan Task 2): each input datagram the game sends also carries
// copies of the last few, packed into one datagram, so one lost datagram costs no wait. This file is only the pure
// codec: no socket, no game memory, no SDK. The room carrier calls it (later tasks); the host test
// tests/host/rpo_match_host_test.cpp pins every rule below.
//
// A plain type-9 input, as the game builds it (all big-endian):
//   +0  u16 = 28*count + 23        +2  u8 = 9 (type)             +3  u64 match id
//   +11 u16 voice length = 0       +13 u64 sender                +21 u32 frame (top bit set: a control code)
//   +25 count*28 input bytes       total size = BE16(+0) + 2, so 53, 81, 109 or 137 bytes for count 1..4.
// Source: the game's builder sub_8242F368, generated/default/dead_or_alive_4_recomp.11.cpp:18279-18385, read by a desk
// agent (MW-10). UNVERIFIED: no captured datagram exists; the plan's Task 8 (first pair run) is the first check of this
// layout against the real game. A game datagram's first u16 is at most 1208 (MW-10), so kBundleMagic can never begin
// one.
//
// The bundle (all big-endian): u16 kBundleMagic, u8 kBundleVersion, u8 n (1..5), then n pieces, each u16 length and
// that many bytes. Piece 0 is the primary (the input being sent now); pieces 1..n-1 are repeats, oldest first.

#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace doa4::rpo::match {

using Bytes = std::vector<uint8_t>;

inline constexpr uint16_t kBundleMagic = 0xFFB1;  // MW-10: a game datagram's first u16 is at most 1208
inline constexpr uint8_t kBundleVersion = 1;
inline constexpr size_t kMaxRepeats = 4, kMaxBundle = 1210, kMaxInput = 137;
static_assert(4 + (kMaxRepeats + 1) * (2 + kMaxInput) <= kMaxBundle);  // 699: a full bundle always fits

struct InputInfo {  // from a type-9 input
  uint64_t match_id, sender;
  uint32_t frame;
};

// nullopt: not a plain type-9 input. Accepts only: size >= 53; byte +2 == 9; BE16(+11) == 0; BE16(+0) == 28*count + 23
// with count in 1..4; size == BE16(+0) + 2; the frame's top bit clear. Safe on any size, 0 bytes included.
std::optional<InputInfo> ParseInput(std::span<const uint8_t> d);

// The first u16 (big-endian) is kBundleMagic. False for fewer than 2 bytes.
bool IsBundle(std::span<const uint8_t> d);

// The caller's precondition: at most kMaxRepeats repeats, and the primary and every repeat pass ParseInput. With no
// repeat it returns the primary unchanged (no header).
Bytes PackBundle(std::span<const uint8_t> primary, std::span<const Bytes> repeats_oldest_first);

struct Unpacked {
  Bytes primary;
  std::vector<Bytes> repeats;  // oldest first
};

// nullopt = refuse the whole datagram. Refuses: fewer than 4 bytes; a first u16 other than kBundleMagic (so a plain
// input is refused); a version other than 1; n == 0 or n > 5; a piece's length field or its bytes running past the end;
// bytes left over after piece n; a primary or a repeat that fails ParseInput (so no piece is itself a bundle); a repeat
// whose sender or match id differs from the primary's. A bundle of one piece (n = 1) is accepted.
std::optional<Unpacked> UnpackBundle(std::span<const uint8_t> d);

}  // namespace doa4::rpo::match
