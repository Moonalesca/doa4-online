// src/doa4_sha256.h - SHA-256 (FIPS 180-4) in portable C++, no platform library: the DOA2U runtime hashes guest
// memory with it on every platform the game builds for (it replaced the patch's BCryptHash).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace doa4 {

class Sha256Hasher {
 public:
  void Update(std::span<const uint8_t> data);
  std::array<uint8_t, 32> Finish();

 private:
  uint32_t state_[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
  uint8_t buf_[64] = {};
  size_t buffered_ = 0;
  uint64_t total_bytes_ = 0;
};

std::array<uint8_t, 32> Sha256(std::span<const uint8_t> data);

}  // namespace doa4
