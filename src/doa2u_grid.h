// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#pragma once
#include <array>
#include <cstdint>
#include <span>
#include <vector>
namespace doa4::doa2u {
struct GridRule { uint32_t source; std::array<uint8_t,56> header; std::vector<uint8_t> mapping,offsets; };
struct GridRules { std::array<uint8_t,32> resource_hash; std::vector<GridRule> records; };
// No relocated pointers or mutable open/closed/split/driver state in identity.
std::array<uint8_t,56> GridSignature(std::span<const uint8_t> header);
GridRules ReadGridRules(std::span<const uint8_t> bytes);
const GridRule* MatchGrid(const GridRules& rules,std::span<const uint8_t> header,const uint8_t* mapping=nullptr,const uint8_t* offsets=nullptr);
}
