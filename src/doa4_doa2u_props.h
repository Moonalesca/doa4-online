// Runtime virtual part-1 prop sidecar extractor for DOA2U/DOA3 costumes (DOA4 Online).
//
// Retail DOA4 Ryu (ryu00..03) and Jann Lee (jan00..03) bake their Story Mode nunchuck meshes (2 handles, 8 chain links,
// 1 motion/connector piece) directly into the character's .tpr and drive them via type-2 .cat bytecode:
//   60 20 90 14 <stickB> 90 10 <stickA>
//   60 21 90 14 <stickB> 90 10 <stickA> a1 00 <link0> .. a1 07 <link7> a0 00 <blur>
// DOA4's cutscene/prop engine computes palette[16], palette[20], 0x83029080[0..7], and the prop-state byte at
// 0x83031864 + slot unconditionally for Ryu and Jann Lee regardless of costume, so imported DOA2U/DOA3 costumes only
// lack the geometry and CAT entries.
//
// Rather than mutating imported body .tpr/.cat files (which would shift D2MAT1 byte offsets and invalidate sidecar
// hashes), this module extracts just those 11 rigid retail objects + their referenced textures/buffers from retail
// ryu00/jan00 in chrone.afs into a standalone ~940 KB part-1 .tpr and minimal .cat served via the chrone.afs overlay.
// Pure C++ (no SDK headers, no Windows headers, no guest memory).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_afs_overlay.h"
#include "doa4_costumes.h"
#include "doa4_library_layout.h"

namespace doa4::doa2u_props {

struct DonorSpec {
  uint32_t character = 0;
  const char* tpr_name = nullptr;
  const char* cat_name = nullptr;
  const char* label = nullptr;
};

// Returns the retail chrone.afs donor for characters whose Story Mode nunchuck is baked into retail .tpr/.cat
// (Ryu = 4, Jann Lee = 2), or nullopt for all other characters.
std::optional<DonorSpec> NunchuckDonorForCharacter(uint32_t character);

struct ExtractedSidecar {
  std::vector<uint8_t> tpr;
  std::vector<uint8_t> cat;
  std::array<uint8_t, 32> tpr_sha256{};
  uint32_t object_count = 0;
  uint32_t tex_count = 0;
  uint32_t vb_count = 0;
  uint32_t ib_count = 0;
};

// Extract the 11 rigid nunchuck objects (2 sticks, 8 chain links, 1 blur/connector) + their referenced TX2D/VBUF/IBUF
// resources and remapped Hie subtrees from a retail donor .tpr and .cat into a standalone part-1 .tpr + .cat pair.
// Never throws; returns nullopt and fills *error on any malformed input or missing nunchuck entries.
std::optional<ExtractedSidecar> ExtractNunchuckSidecar(std::span<const uint8_t> donor_tpr,
                                                       std::span<const uint8_t> donor_cat,
                                                       std::string* error = nullptr);

// Read an entry by ASCII name (case-insensitive) from an AFS archive using its parsed TOC.
std::optional<std::vector<uint8_t>> ReadAfsEntryByName(const afs::Source& archive, const afs::Toc& toc,
                                                       std::string_view name, std::string* error = nullptr);

struct AttachedPart {
  uint16_t tpr = 0xFFFF;
  uint16_t cat = 0xFFFF;
  uint64_t tpr_size = 0;
  uint64_t cat_size = 0;
  std::string tpr_name;
  std::string cat_name;
};

// Attach extracted nunchuck part-1 pairs to DOA2U/DOA3 format-2 outfit rows in `extras` and their matching entries in
// `split_records` for characters present in `parts_by_char`, without overwriting any outfit that already has a part.
// Returns the number of outfit rows updated.
size_t AttachNunchuckParts(std::span<const library::Entry> list, std::vector<costumes::Extra>& extras,
                           std::vector<costumes::SplitRecord>& split_records,
                           const std::map<uint32_t, AttachedPart>& parts_by_char);

}  // namespace doa4::doa2u_props
