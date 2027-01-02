// Real online, milestone 1: crypto over the vendored Monocypher 4.0.2 (rpo_crypto.h has the rules).
#include "rpo_crypto.h"

#include <cstring>

#include "monocypher-ed25519.h"
#include "monocypher.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <bcrypt.h>
#else
#if defined(__APPLE__)
#include <cstdlib>
#else
#include <sys/random.h>
#endif

#include <cerrno>
#endif

namespace doa4::rpo::crypto {

namespace {

// The 64-byte RFC 8032 secret key (seed, then public key) from a seed. crypto_ed25519_key_pair wipes the seed it is
// given, so it gets a local copy, never the caller's.
void KeyPair(const Key32& seed, uint8_t secret[64], uint8_t pub[32]) {
  uint8_t copy[32];
  std::memcpy(copy, seed.data(), 32);
  crypto_ed25519_key_pair(secret, pub, copy);  // wipes copy
}

}  // namespace

bool OsRandom(std::span<uint8_t> out) {
  uint8_t* p = out.data();
  size_t left = out.size();
#ifdef _WIN32
  while (left > 0) {
    ULONG n = left > 0x40000000u ? 0x40000000u : static_cast<ULONG>(left);
    NTSTATUS st = BCryptGenRandom(nullptr, p, n, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    if (st < 0) return false;  // an NTSTATUS failure (BCRYPT_SUCCESS is st >= 0)
    p += n;
    left -= n;
  }
  return true;
#elif defined(__APPLE__)
  if (left) arc4random_buf(p, left);
  return true;
#else
  while (left > 0) {
    ssize_t n = getrandom(p, left, 0);  // blocks only until the kernel's pool is first ready
    if (n < 0) {
      if (errno == EINTR) continue;
      return false;
    }
    if (n == 0) return false;
    p += n;
    left -= static_cast<size_t>(n);
  }
  return true;
#endif
}

Key32 Ed25519Public(const Key32& seed) {
  uint8_t secret[64];
  Key32 pub{};
  KeyPair(seed, secret, pub.data());
  crypto_wipe(secret, sizeof secret);
  return pub;
}

Sig64 Ed25519Sign(const Key32& seed, std::span<const uint8_t> msg) {
  uint8_t secret[64];
  uint8_t pub[32];
  KeyPair(seed, secret, pub);
  Sig64 sig{};
  crypto_ed25519_sign(sig.data(), secret, msg.data(), msg.size());
  crypto_wipe(secret, sizeof secret);
  return sig;
}

bool Ed25519Verify(const Key32& pub, std::span<const uint8_t> msg, const Sig64& sig) {
  return crypto_ed25519_check(sig.data(), pub.data(), msg.data(), msg.size()) == 0;
}

Key32 X25519Public(const Key32& secret) {
  Key32 pub{};
  crypto_x25519_public_key(pub.data(), secret.data());
  return pub;
}

bool X25519Shared(const Key32& secret, const Key32& peer, Key32* out) {
  if (out == nullptr) return false;
  uint8_t shared[32];
  crypto_x25519(shared, secret.data(), peer.data());
  uint8_t acc = 0;
  for (uint8_t b : shared) acc |= b;
  if (acc == 0) {  // ours, not Monocypher's: W1 refuses an all-zero result
    out->fill(0);
    return false;
  }
  std::memcpy(out->data(), shared, 32);
  crypto_wipe(shared, sizeof shared);
  return true;
}

Hash64 Sha512(std::span<const uint8_t> data) {
  Hash64 h{};
  crypto_sha512(h.data(), data.data(), data.size());
  return h;
}

std::array<uint8_t, 16> Mac16(std::span<const uint8_t> key, std::span<const uint8_t> msg) {
  uint8_t full[64];
  crypto_sha512_hmac(full, key.data(), key.size(), msg.data(), msg.size());
  std::array<uint8_t, 16> mac{};
  std::memcpy(mac.data(), full, 16);  // mac16 = the first 16 bytes of HMAC-SHA-512 (Go wire.Mac16)
  crypto_wipe(full, sizeof full);
  return mac;
}

}  // namespace doa4::rpo::crypto
