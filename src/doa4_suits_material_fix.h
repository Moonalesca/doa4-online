// Runtime bind-time material fix for DOAX2 swimsuits loaded through sub_8277E648.
//
// Ayane's DOAX2 skirted outfit vay_sk_d (colours 0, 2, 4 — werone.afs 56, 60, 64) carries
// valid white cotton panty textures (512x256 DXT1 + FMT6 normal maps) on two 3-stage sh=0x34
// submeshes, but DOAX2 authored those submeshes with broad glossy swimwear specular
// (0.529, 0.510, 0.516; pow=4.839) on top of ambient=1.0, diffuse=0.5 and near-white cotton
// albedo. Unlike sh=0x3B meshes, sh=0x34 has no stage-3 specular map for ScaleSpecularByMapMeans
// to attenuate, so DOA4's brighter stage lighting clips nearly half the panties to solid
// (255, 255, 255), washing out the cotton weave and stitching so it looks untextured.
//
// Across all DOA4 (chrone/chrtwo/chrthree) and DOAX2 (werone/wertwo) XPR2 archives, the
// (sh=0x34, nst=3, amb=(1,1,1), diff=(0.5,0.5,0.5), spec=(0.529,0.510,0.516), pow=4.839)
// material signature occurs exclusively on vay_sk_d c0/c2/c4's panty submeshes (0 false positives).
// Attenuating it in-place at model bind time fixes both existing (proto-4e / older) and fresh
// DOAX2 imports immediately with zero re-import or online checksum impact.
//
// Pure C++ (no SDK dependency) so it can be unit-tested standalone on Windows and POSIX hosts.

#pragma once

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>

namespace doa4::suits_material_fix {

// Matches doa4::suitconv::kSuitMaterialSentinel (src/doa4_suitconv.h).
inline constexpr uint32_t kSuitMaterialSentinel = 0xFE501701u;

// Matte white cotton target material for vay_sk_d c0/c2/c4 panties: matches vle_sk_h c1's
// matte specular (0.03, pow=1.0 — same cotton texture) with a mild ambient/diffuse pull-down
// (like retail aya03.cat's amb=0.90) so cotton weave and stitching stay legible under sunlit
// stages without ever setting spec power to 0.0 (which turns DOA4 sh=0x34 flat white).
inline constexpr float kVaySkDPantyAmbient = 0.85f;
inline constexpr float kVaySkDPantyDiffuse = 0.45f;
inline constexpr float kVaySkDPantySpecular = 0.03f;
inline constexpr float kVaySkDPantyPower = 1.0f;

using AnnounceFn = std::function<void(uint32_t guest_addr, uint32_t size)>;

namespace detail {

inline constexpr size_t PhysHostOffset(uint32_t addr) noexcept {
#if defined(REX_PHYSICAL_OFFSET_IN_CODE) && REX_PHYSICAL_OFFSET_IN_CODE
  return addr >= 0xE0000000u ? 0x1000u : 0u;
#else
  (void)addr;
  return 0u;
#endif
}

inline uint8_t LoadU8(const uint8_t* base, uint32_t addr) {
  return base[static_cast<size_t>(addr) + PhysHostOffset(addr)];
}

inline uint32_t LoadBe32(const uint8_t* base, uint32_t addr) {
  const uint8_t* p = base + static_cast<size_t>(addr) + PhysHostOffset(addr);
  return (static_cast<uint32_t>(p[0]) << 24) |
         (static_cast<uint32_t>(p[1]) << 16) |
         (static_cast<uint32_t>(p[2]) << 8) |
         static_cast<uint32_t>(p[3]);
}

inline void StoreBe32(uint8_t* base, uint32_t addr, uint32_t v) {
  uint8_t* p = base + static_cast<size_t>(addr) + PhysHostOffset(addr);
  p[0] = static_cast<uint8_t>((v >> 24) & 0xFFu);
  p[1] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  p[2] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  p[3] = static_cast<uint8_t>(v & 0xFFu);
}

inline float LoadBeF32(const uint8_t* base, uint32_t addr) {
  return std::bit_cast<float>(LoadBe32(base, addr));
}

inline void StoreBeF32(uint8_t* base, uint32_t addr, float v) {
  StoreBe32(base, addr, std::bit_cast<uint32_t>(v));
}

inline bool Approx(float a, float b, float eps) {
  return std::fabs(a - b) <= eps;
}

}  // namespace detail

// Scans a relocated XPR2 resource in guest memory (after sub_8277E648 / sub_8277E158 succeeds)
// and attenuates matching vay_sk_d panty submesh materials in place.
// Returns the number of submeshes patched. Safe on truncated/malformed input and idempotent.
inline uint32_t FixRelocatedXpr2InPlace(uint8_t* base, uint32_t resource,
                                        const AnnounceFn& announce = {}) {
  if (!base || resource == 0u) return 0u;

  constexpr uint32_t kTagXpr2 = 0x58505232u;  // "XPR2"
  constexpr uint32_t kTagUser = 0x55534552u;  // "USER"
  constexpr uint32_t kMdlGeo0 = 0x4D646C47u;  // "MdlG"
  constexpr uint32_t kMdlGeo1 = 0x656F0000u;  // "eo\0\0"
  constexpr uint32_t kObjGeo0 = 0x4F626A47u;  // "ObjG"
  constexpr uint32_t kObjGeo1 = 0x656F0000u;  // "eo\0\0"

  if (detail::LoadBe32(base, resource) != kTagXpr2) return 0u;
  const uint32_t header_size = detail::LoadBe32(base, resource + 4u);
  const uint32_t res_count = detail::LoadBe32(base, resource + 12u);
  if (header_size < 48u || header_size > 0x04000000u || res_count == 0u || res_count > 4096u) {
    return 0u;
  }

  const uint64_t hdr_bytes = 12ull + static_cast<uint64_t>(header_size);
  if (16ull + static_cast<uint64_t>(res_count) * 16ull > hdr_bytes) return 0u;

  const auto in_bounds = [resource, hdr_bytes](uint32_t ptr, uint64_t len) -> bool {
    return ptr >= resource && static_cast<uint64_t>(ptr - resource) + len <= hdr_bytes;
  };

  uint32_t mdlgeo = 0u;
  for (uint32_t i = 0u; i < res_count; ++i) {
    const uint32_t entry = resource + 16u + i * 16u;
    if (detail::LoadBe32(base, entry) != kTagUser) continue;
    const uint32_t off = detail::LoadBe32(base, entry + 4u);
    const uint32_t sz = detail::LoadBe32(base, entry + 8u);
    if (sz < 48u || 12ull + static_cast<uint64_t>(off) + 48ull > hdr_bytes) continue;
    const uint32_t user = resource + 12u + off;
    if (detail::LoadBe32(base, user) == kMdlGeo0 && detail::LoadBe32(base, user + 4u) == kMdlGeo1) {
      mdlgeo = user;
      break;
    }
  }
  if (mdlgeo == 0u || detail::LoadU8(base, mdlgeo + 9u) != 1u) return 0u;

  const uint32_t obj_count = detail::LoadBe32(base, mdlgeo + 20u);
  if (obj_count == 0u || obj_count > 512u) return 0u;
  const uint32_t geo_tbl = detail::LoadBe32(base, mdlgeo + 32u);
  if (!in_bounds(geo_tbl, static_cast<uint64_t>(obj_count) * 4ull)) return 0u;

  uint32_t patched = 0u;
  for (uint32_t oi = 0u; oi < obj_count; ++oi) {
    const uint32_t geo = detail::LoadBe32(base, geo_tbl + oi * 4u);
    if (!in_bounds(geo, 64ull)) continue;
    if (detail::LoadBe32(base, geo) != kObjGeo0 || detail::LoadBe32(base, geo + 4u) != kObjGeo1) {
      continue;
    }
    if (detail::LoadU8(base, geo + 9u) != 1u) continue;
    const uint32_t sub_count = detail::LoadBe32(base, geo + 20u);
    if (sub_count == 0u || sub_count > 256u) continue;
    const uint32_t sub_tbl = detail::LoadBe32(base, geo + 32u);
    if (!in_bounds(sub_tbl, static_cast<uint64_t>(sub_count) * 4ull)) continue;

    for (uint32_t si = 0u; si < sub_count; ++si) {
      const uint32_t sub = detail::LoadBe32(base, sub_tbl + si * 4u);
      if (!in_bounds(sub, 0x74ull)) continue;
      if (detail::LoadBe32(base, sub + 0x18u) != 3u || detail::LoadBe32(base, sub + 0x30u) != 0x34u) {
        continue;
      }
      const uint32_t mat_rel = detail::LoadBe32(base, sub + 0x20u);
      if (mat_rel == 0u || mat_rel > 0x10000u) continue;
      const uint32_t mat = sub + mat_rel;
      if (mat < sub || !in_bounds(mat, 0x38ull)) continue;

      const uint32_t key = detail::LoadBe32(base, mat + 0x34u);
      if (key != kSuitMaterialSentinel && key != 0u) continue;

      const float ar = detail::LoadBeF32(base, mat + 0x00u);
      const float ag = detail::LoadBeF32(base, mat + 0x04u);
      const float ab = detail::LoadBeF32(base, mat + 0x08u);
      const float dr = detail::LoadBeF32(base, mat + 0x10u);
      const float dg = detail::LoadBeF32(base, mat + 0x14u);
      const float db = detail::LoadBeF32(base, mat + 0x18u);
      const float sr = detail::LoadBeF32(base, mat + 0x20u);
      const float sg = detail::LoadBeF32(base, mat + 0x24u);
      const float sb = detail::LoadBeF32(base, mat + 0x28u);
      const float pw = detail::LoadBeF32(base, mat + 0x30u);

      if (detail::Approx(ar, 1.0f, 0.002f) && detail::Approx(ag, 1.0f, 0.002f) &&
          detail::Approx(ab, 1.0f, 0.002f) &&
          detail::Approx(dr, 0.5f, 0.002f) && detail::Approx(dg, 0.5f, 0.002f) &&
          detail::Approx(db, 0.5f, 0.002f) &&
          detail::Approx(sr, 0.529f, 0.002f) && detail::Approx(sg, 0.510f, 0.002f) &&
          detail::Approx(sb, 0.516f, 0.002f) &&
          detail::Approx(pw, 4.839f, 0.01f)) {
        if (announce) announce(mat, 0x38u);
        detail::StoreBeF32(base, mat + 0x00u, kVaySkDPantyAmbient);
        detail::StoreBeF32(base, mat + 0x04u, kVaySkDPantyAmbient);
        detail::StoreBeF32(base, mat + 0x08u, kVaySkDPantyAmbient);
        detail::StoreBeF32(base, mat + 0x10u, kVaySkDPantyDiffuse);
        detail::StoreBeF32(base, mat + 0x14u, kVaySkDPantyDiffuse);
        detail::StoreBeF32(base, mat + 0x18u, kVaySkDPantyDiffuse);
        detail::StoreBeF32(base, mat + 0x20u, kVaySkDPantySpecular);
        detail::StoreBeF32(base, mat + 0x24u, kVaySkDPantySpecular);
        detail::StoreBeF32(base, mat + 0x28u, kVaySkDPantySpecular);
        detail::StoreBeF32(base, mat + 0x30u, kVaySkDPantyPower);
        if (key == 0u) {
          detail::StoreBe32(base, mat + 0x34u, kSuitMaterialSentinel);
        }
        ++patched;
      }
    }
  }
  return patched;
}

}  // namespace doa4::suits_material_fix
