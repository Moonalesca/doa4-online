// src/doa4_sha256.h - SHA-256 (FIPS 180-4) in portable C++, no platform library: the DOA2U runtime hashes guest
// memory with it on every platform the game builds for (it replaced the patch's BCryptHash).
#pragma once

#include <array>
#include <cstdint>
#include <span>

namespace doa4 {

std::array<uint8_t, 32> Sha256(std::span<const uint8_t> data);

}  // namespace doa4
