// Real online, milestone 1: the crypto the request side's handshake and frames use (WIRE.md W1; the Go server's
// server/internal/wire/crypto.go and frame.go), over the vendored Monocypher 4.0.2 (third_party/monocypher).
//
// - Ed25519 is RFC 8032 Ed25519 over SHA-512 (Monocypher's optional crypto_ed25519_*), as Go's crypto/ed25519; never
//   Monocypher's main-file crypto_eddsa_* (BLAKE2b), which would not verify against the server.
// - A key is its 32-byte seed. No function here changes its arguments: Monocypher 4's crypto_ed25519_key_pair wipes the
//   seed it is given, so the code passes it a local copy and wipes its own copies.
// - Mac16 is mac16(key, msg) = the first 16 bytes of HMAC-SHA-512(key, msg), any key length (Go's wire.Mac16).
// - X25519Shared refuses an all-zero result (W1: "An all-zero X25519 result is refused by both sides"); *out is then
//   all zero.
// - OsRandom reads the OS's generator only (BCryptGenRandom with the system-preferred RNG on Windows, getrandom
//   elsewhere); false on any failure, and the buffer must then not be used. It never falls back to a weaker source.
//
// Every function is pure or reads only the OS generator: safe to call from any thread at once. None of them touches
// the network or the disk.
#pragma once

#include <array>
#include <cstdint>
#include <span>

namespace doa4::rpo::crypto {

using Key32 = std::array<uint8_t, 32>;
using Sig64 = std::array<uint8_t, 64>;
using Hash64 = std::array<uint8_t, 64>;

bool OsRandom(std::span<uint8_t> out);

Key32 Ed25519Public(const Key32& seed);
Sig64 Ed25519Sign(const Key32& seed, std::span<const uint8_t> msg);
bool Ed25519Verify(const Key32& pub, std::span<const uint8_t> msg, const Sig64& sig);

Key32 X25519Public(const Key32& secret);
bool X25519Shared(const Key32& secret, const Key32& peer, Key32* out);

Hash64 Sha512(std::span<const uint8_t> data);
std::array<uint8_t, 16> Mac16(std::span<const uint8_t> key, std::span<const uint8_t> msg);

}  // namespace doa4::rpo::crypto
