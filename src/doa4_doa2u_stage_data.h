// The check of a stage's stage_dat.bin before the stage is listed: every offset, count and index in it stays inside the
// file. The game's own floor and wall code and ours follow them without a further look. No game or SDK types, so the host
// test (tests/host/doa2u_stage_data_host_test.cpp) runs the same code as the game.
//
// The layout, written by tools/doa2u_importer/stages/floor.py (all words big-endian). A change of it raises the set's
// stages_version (see tools/doa2u_importer/stages/motion.py): the game then refuses an older set here or at motion.bin and
// offers the import again.
//
//   a block: +0x04 'D2UC', +0x08 its section, +0x0C floor points, +0x10 floor triangles, +0x14 edges, +0x18 and +0x1C the
//     floor's cells in x and z, +0x20 to +0x2F floats: x and z of the first cell, the size of a cell, a height;
//     +0x30 the fading walls or 0, +0x34 the lower part's block or 0 (first block only), +0x38 the kind of stage.
//   its section (offsets from the section's start): +0x00 floor points of 16 bytes, +0x04 triangles of 8 (three points and
//     a flag, 16 bits each), +0x08 a word pair for each cell (offset into the lists, number of triangles with bit 15 set)
//     and behind it the cells' lists of triangles, 16 bits each, +0x0C edge points of 12 bytes, up to the edges,
//     +0x10 edges of 12 bytes, which begin with their two points.
//   the fading walls: 'FADE', how many, then 24 bytes for each: a sphere, the offset of its triangles (from 'FADE'), how
//     many of 36 bytes.
#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>

#include "doa4_doa2u_stage_guards.h"

namespace doa4::doa2u_stages {

class StageDataCheck {
 public:
  explicit StageDataCheck(std::span<const uint8_t> file) : file_(file) {}

  std::string Problem() const {
    if (!IsBlock(0u)) return "no DOA2U stage";
    if (std::string why = Block(0u); !why.empty()) return why;
    const uint64_t lower = U32(0x34u);
    if (lower == 0u) return {};
    if (!IsBlock(lower)) return "the lower part is not in the file";
    if (std::string why = Block(lower); !why.empty()) return "the lower part: " + why;
    return {};
  }

 private:
  static constexpr uint64_t kBlock = 0x40u, kSection = 0x28u;
  static constexpr uint32_t kFade = 0x46414445u;        // 'FADE'
  static constexpr uint32_t kMostFades = 32u, kMostFadeTris = 2048u;  // LoadFadeOccludersFromDat takes no more

  uint32_t U16(uint64_t at) const { return uint32_t(file_[at]) << 8 | file_[at + 1u]; }
  uint32_t U32(uint64_t at) const { return U16(at) << 16 | U16(at + 2u); }
  float F32(uint64_t at) const { return guards::ReadBeFloat(file_.data() + at, 0u); }
  // All sizes are 64 bits wide and made from 32-bit words, so that no sum and no product can wrap: at most two offsets and
  // (2^32 - 1) entries of 36 bytes, or 2^64 - 2^33 + 1 cells, which are divided and not multiplied.
  bool Fits(uint64_t at, uint64_t count, uint64_t size, uint64_t align = 4u) const {
    return at % align == 0u && at <= file_.size() && count <= (file_.size() - at) / size;
  }
  bool IsBlock(uint64_t at) const { return Fits(at, 1u, kBlock) && U32(at + 4u) == guards::kD2ucMagic; }

  std::string Block(uint64_t block) const {
    const uint64_t points = U32(block + 0x0Cu), tris = U32(block + 0x10u), edges = U32(block + 0x14u);
    const uint64_t cells = uint64_t(U32(block + 0x18u)) * U32(block + 0x1Cu);
    for (uint64_t i = 0; i < 4u; ++i) {
      if (!std::isfinite(F32(block + 0x20u + i * 4u))) return "the floor has no place or size";
    }
    if (!(F32(block + 0x28u) > 0.0f)) return "the floor has no place or size";
    const uint64_t sec = block + U32(block + 0x08u);
    if (sec < block + kBlock || !Fits(sec, 1u, kSection)) return "the section is not in the file";

    if (points == 0u || !Fits(sec + U32(sec), points, 16u)) return Outside("floor points");
    const uint64_t tri_at = sec + U32(sec + 0x04u);
    if (tris == 0u || !Fits(tri_at, tris, 8u)) return Outside("triangles");
    const uint64_t cell_at = sec + U32(sec + 0x08u);
    if (cells == 0u || !Fits(cell_at, cells, 4u)) return Outside("cells");
    const uint64_t edge_at = sec + U32(sec + 0x10u);
    if (!Fits(edge_at, edges, 12u)) return Outside("edges");
    const uint64_t edge_point_at = sec + U32(sec + 0x0Cu);
    if (edge_point_at % 4u != 0u || edge_point_at > edge_at || (edge_at - edge_point_at) % 12u != 0u) return Outside("edge points");

    for (uint64_t t = 0; t < tris; ++t) {
      for (uint64_t c = 0; c < 3u; ++c) {
        if (U16(tri_at + t * 8u + c * 2u) >= points) return "triangle " + std::to_string(t) + " has a point that is not there";
      }
    }
    const uint64_t lists = cell_at + cells * 4u;
    for (uint64_t c = 0; c < cells; ++c) {
      const uint64_t list = lists + U16(cell_at + c * 4u), count = U16(cell_at + c * 4u + 2u) & 0x7FFFu;
      bool good = Fits(list, count, 2u, 2u);
      for (uint64_t i = 0; good && i < count; ++i) good = U16(list + i * 2u) < tris;
      if (!good) return "cell " + std::to_string(c) + " has a triangle that is not there";
    }
    const uint64_t edge_points = (edge_at - edge_point_at) / 12u;
    for (uint64_t e = 0; e < edges; ++e) {
      if (U16(edge_at + e * 12u) >= edge_points || U16(edge_at + e * 12u + 2u) >= edge_points) {
        return "edge " + std::to_string(e) + " has a point that is not there";
      }
    }
    return Fades(block);
  }

  std::string Fades(uint64_t block) const {
    if (U32(block + 0x30u) == 0u) return {};
    const uint64_t at = block + U32(block + 0x30u);
    if (!Fits(at, 1u, 8u) || U32(at) != kFade) return Outside("the fading walls", "");
    const uint32_t count = U32(at + 4u);
    if (count == 0u || count > kMostFades || !Fits(at + 8u, count, 24u)) return Outside("the fading walls", "");
    for (uint32_t i = 0; i < count; ++i) {
      const uint64_t entry = at + 8u + i * 24u;
      if (const uint32_t tris = U32(entry + 20u); tris > kMostFadeTris || !Fits(at + U32(entry + 16u), tris, 36u)) {
        return Outside("the triangles of fading wall " + std::to_string(i + 1u), "");
      }
    }
    return {};
  }

  static std::string Outside(const std::string& what, const char* the = "the ") { return the + what + " are not all in the file"; }

  std::span<const uint8_t> file_;
};

// What is wrong with a stage_dat.bin, in a few words for the log, or nothing.
inline std::string StageDataProblem(std::span<const uint8_t> file) { return StageDataCheck(file).Problem(); }

}  // namespace doa4::doa2u_stages
