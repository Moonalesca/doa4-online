#include "doa4_stage_seam_weld.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace doa4::stage_seam_weld {
namespace {

constexpr uint32_t kDeclTypeF3 = 0x2A23B9u;
constexpr uint32_t kDeclTypeF2 = 0x2C23A5u;
constexpr uint32_t kDeclTypeHend3n = 0x2A2190u;
constexpr uint32_t kDeclTypeH2 = 0x2C235Fu;

constexpr uint8_t kUsagePosition = 0u;
constexpr uint8_t kUsageNormal = 3u;
constexpr uint8_t kUsageTexcoord = 5u;

constexpr uint32_t kMaxXpr2Resources = 65536u;
constexpr float kCenterlineMaxAbsX = 0.005f;
constexpr double kPosQuantScale = 1000.0;
constexpr float kMirrorNxProductMax = -0.15f;
constexpr float kMirrorCompTol = 0.15f;
constexpr float kMinSumNormalLenSq = 0.16f;  // |n_a + n_b| >= 0.40 (excludes thin double-sided sheets)

inline bool InBounds(size_t total, size_t off, size_t need) {
  return off <= total && need <= total - off;
}

inline uint16_t ReadBe16(const uint8_t* p) {
  return static_cast<uint16_t>((static_cast<uint16_t>(p[0]) << 8) | static_cast<uint16_t>(p[1]));
}

inline uint32_t ReadBe32(const uint8_t* p) {
  return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16) |
         (static_cast<uint32_t>(p[2]) << 8) | static_cast<uint32_t>(p[3]);
}

inline float ReadBeF32(const uint8_t* p) {
  const uint32_t bits = ReadBe32(p);
  float f = 0.0f;
  std::memcpy(&f, &bits, sizeof(f));
  return f;
}

inline void WriteBe32(uint8_t* p, uint32_t v) {
  p[0] = static_cast<uint8_t>((v >> 24) & 0xFFu);
  p[1] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  p[2] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  p[3] = static_cast<uint8_t>(v & 0xFFu);
}

inline bool ChunkMagicEquals(const uint8_t* p, const char* name, size_t name_len) {
  if (name_len > 8u) return false;
  if (std::memcmp(p, name, name_len) != 0) return false;
  for (size_t i = name_len; i < 8u; ++i) {
    if (p[i] != 0u) return false;
  }
  return true;
}

inline float DecodeSignedNorm(uint32_t raw, int bits) {
  const uint32_t sign_bit = 1u << (bits - 1);
  const int32_t signed_val = (raw & sign_bit) ? static_cast<int32_t>(raw) - static_cast<int32_t>(1u << bits)
                                              : static_cast<int32_t>(raw);
  return static_cast<float>(signed_val) / static_cast<float>((1u << (bits - 1)) - 1u);
}

inline uint32_t EncodeSignedNorm(float v, int bits) {
  const int32_t max_mag = static_cast<int32_t>((1u << (bits - 1)) - 1u);
  const float clamped = std::clamp(v, -1.0f, 1.0f);
  const int32_t q = std::clamp(static_cast<int32_t>(std::lround(clamped * static_cast<float>(max_mag))),
                               -max_mag, max_mag);
  const uint32_t mask = (1u << bits) - 1u;
  return static_cast<uint32_t>(q) & mask;
}

struct VbufSpan {
  uint32_t base = 0;
  uint32_t size = 0;
};

struct SeamKey {
  int64_t qx = 0;
  int64_t qy = 0;
  int64_t qz = 0;
  uint32_t uv0 = 0;
  uint32_t uv1 = 0;

  bool operator==(const SeamKey& o) const = default;
  bool operator<(const SeamKey& o) const {
    if (qx != o.qx) return qx < o.qx;
    if (qy != o.qy) return qy < o.qy;
    if (qz != o.qz) return qz < o.qz;
    if (uv0 != o.uv0) return uv0 < o.uv0;
    return uv1 < o.uv1;
  }
};

struct SeamVertex {
  SeamKey key;
  uint32_t vert_index = 0;
  Vec3 nrm;
};

inline bool NormalsClose(const Vec3& a, const Vec3& b) {
  return std::fabs(a.x - b.x) < kMirrorCompTol && std::fabs(a.y - b.y) < kMirrorCompTol &&
         std::fabs(a.z - b.z) < kMirrorCompTol;
}

inline bool IsMirroredSmoothPair(const Vec3& a, const Vec3& b) {
  if (a.x * b.x >= kMirrorNxProductMax) return false;
  if (std::fabs(a.x + b.x) >= kMirrorCompTol) return false;
  if (std::fabs(a.y - b.y) >= kMirrorCompTol) return false;
  if (std::fabs(a.z - b.z) >= kMirrorCompTol) return false;
  const float sy = a.y + b.y;
  const float sz = a.z + b.z;
  return (sy * sy + sz * sz) >= kMinSumNormalLenSq;
}

void WeldVertexBuffer(uint8_t* vb, uint32_t vb_size, uint32_t stride, uint16_t pos_off, uint16_t nrm_off,
                      bool has_tex, uint16_t tex_off, uint8_t tex_size, std::vector<SeamVertex>& scratch,
                      WeldStats& stats) {
  const uint32_t nv = vb_size / stride;
  if (nv < 2u) return;

  scratch.clear();
  for (uint32_t vi = 0; vi < nv; ++vi) {
    const uint8_t* vptr = vb + static_cast<size_t>(vi) * stride;
    const float px = ReadBeF32(vptr + pos_off);
    if (!std::isfinite(px) || std::fabs(px) >= kCenterlineMaxAbsX) continue;
    const float py = ReadBeF32(vptr + pos_off + 4u);
    const float pz = ReadBeF32(vptr + pos_off + 8u);
    if (!std::isfinite(py) || !std::isfinite(pz)) continue;
    if (std::fabs(py) > 1e9f || std::fabs(pz) > 1e9f) continue;

    SeamVertex sv;
    sv.key.qx = std::llround(static_cast<double>(px) * kPosQuantScale);
    sv.key.qy = std::llround(static_cast<double>(py) * kPosQuantScale);
    sv.key.qz = std::llround(static_cast<double>(pz) * kPosQuantScale);
    if (has_tex) {
      sv.key.uv0 = ReadBe32(vptr + tex_off);
      if (tex_size == 8u) sv.key.uv1 = ReadBe32(vptr + tex_off + 4u);
    }
    sv.vert_index = vi;
    sv.nrm = DecodeHend3n(ReadBe32(vptr + nrm_off));
    scratch.push_back(sv);
  }

  if (scratch.size() < 2u) return;

  std::sort(scratch.begin(), scratch.end(), [](const SeamVertex& a, const SeamVertex& b) {
    if (a.key < b.key) return true;
    if (b.key < a.key) return false;
    return a.vert_index < b.vert_index;
  });

  bool any_vb_welded = false;
  std::vector<uint8_t> done;
  std::vector<size_t> cluster;

  size_t run_begin = 0;
  while (run_begin < scratch.size()) {
    size_t run_end = run_begin + 1u;
    while (run_end < scratch.size() && scratch[run_end].key == scratch[run_begin].key) {
      ++run_end;
    }
    const size_t m = run_end - run_begin;
    if (m >= 2u) {
      done.assign(m, 0u);
      for (size_t a = 0; a < m; ++a) {
        if (done[a]) continue;
        const Vec3& na = scratch[run_begin + a].nrm;
        size_t match_b = m;
        for (size_t b = a + 1u; b < m; ++b) {
          if (done[b]) continue;
          if (IsMirroredSmoothPair(na, scratch[run_begin + b].nrm)) {
            match_b = b;
            break;
          }
        }
        if (match_b == m) continue;

        const Vec3& nb = scratch[run_begin + match_b].nrm;
        cluster.clear();
        double sum_y = 0.0;
        double sum_z = 0.0;
        for (size_t k = 0; k < m; ++k) {
          if (done[k]) continue;
          const Vec3& nk = scratch[run_begin + k].nrm;
          if (NormalsClose(nk, na) || NormalsClose(nk, nb)) {
            cluster.push_back(k);
            sum_y += static_cast<double>(nk.y);
            sum_z += static_cast<double>(nk.z);
          }
        }
        if (cluster.size() < 2u) continue;

        const double len = std::sqrt(sum_y * sum_y + sum_z * sum_z);
        if (len < 1e-5) continue;
        const uint32_t welded_nrm =
            EncodeHend3n(0.0f, static_cast<float>(sum_y / len), static_cast<float>(sum_z / len));
        for (size_t k : cluster) {
          done[k] = 1u;
          const uint32_t vi = scratch[run_begin + k].vert_index;
          WriteBe32(vb + static_cast<size_t>(vi) * stride + nrm_off, welded_nrm);
        }
        any_vb_welded = true;
        stats.groups_welded += 1u;
        stats.vertices_welded += static_cast<uint32_t>(cluster.size());
      }
    }
    run_begin = run_end;
  }

  if (any_vb_welded) stats.vbufs_welded += 1u;
}

}  // namespace

Vec3 DecodeHend3n(uint32_t packed) {
  return Vec3{
      DecodeSignedNorm(packed & 0x7FFu, 11),
      DecodeSignedNorm((packed >> 11) & 0x7FFu, 11),
      DecodeSignedNorm((packed >> 22) & 0x3FFu, 10),
  };
}

uint32_t EncodeHend3n(float x, float y, float z) {
  const uint32_t xi = EncodeSignedNorm(x, 11);
  const uint32_t yi = EncodeSignedNorm(y, 11);
  const uint32_t zi = EncodeSignedNorm(z, 10);
  return xi | (yi << 11) | (zi << 22);
}

WeldStats WeldStageXpr2InPlace(uint8_t* xpr2_bytes, size_t max_bytes) {
  WeldStats stats{};
  if (!xpr2_bytes || max_bytes < 16u) return stats;
  if (std::memcmp(xpr2_bytes, "XPR2", 4) != 0) return stats;

  const uint32_t hs = ReadBe32(xpr2_bytes + 4u);
  const uint32_t ds = ReadBe32(xpr2_bytes + 8u);
  const uint32_t res_count = ReadBe32(xpr2_bytes + 12u);

  if (res_count == 0u || res_count > kMaxXpr2Resources) return stats;
  if (!InBounds(max_bytes, 12u, hs)) return stats;
  const size_t data_off = 12u + static_cast<size_t>(hs);
  if (!InBounds(max_bytes, data_off, ds)) return stats;
  if (!InBounds(data_off, 16u, static_cast<size_t>(res_count) * 16u)) return stats;

  std::vector<VbufSpan> vbufs;
  const uint8_t* mdlgeo = nullptr;
  size_t mdlgeo_size = 0;

  for (uint32_t i = 0; i < res_count; ++i) {
    const uint8_t* rec = xpr2_bytes + 16u + static_cast<size_t>(i) * 16u;
    const uint32_t off = ReadBe32(rec + 4u);
    const uint32_t sz = ReadBe32(rec + 8u);
    const size_t blob_off = 12u + static_cast<size_t>(off);
    if (!InBounds(data_off, blob_off, sz)) continue;
    const uint8_t* blob = xpr2_bytes + blob_off;

    if (std::memcmp(rec, "VBUF", 4) == 0) {
      VbufSpan span{};
      if (sz >= 8u) {
        const uint32_t w0 = ReadBe32(blob + sz - 8u);
        const uint32_t w1 = ReadBe32(blob + sz - 4u);
        span.base = w0 & ~3u;
        span.size = w1 & ~3u;
      }
      vbufs.push_back(span);
    } else if (!mdlgeo && std::memcmp(rec, "USER", 4) == 0 && sz >= 0x30u &&
               ChunkMagicEquals(blob, "MdlGeo", 6u)) {
      mdlgeo = blob;
      mdlgeo_size = sz;
    }
  }

  if (!mdlgeo || vbufs.empty()) return stats;

  // Parse MdlGeo chunk header (0x30 bytes).
  const uint32_t mg_hsz = ReadBe32(mdlgeo + 12u);
  const uint32_t mg_size = ReadBe32(mdlgeo + 16u);
  const uint32_t obj_count = ReadBe32(mdlgeo + 20u);
  const uint32_t mg_toff = ReadBe32(mdlgeo + 32u);
  if (mg_hsz != 0x30u || mg_size > mdlgeo_size) return stats;
  if (!InBounds(mg_size, mg_toff, static_cast<size_t>(obj_count) * 4u)) return stats;

  uint8_t* const data = xpr2_bytes + data_off;
  std::vector<uint8_t> visited_vbuf(vbufs.size(), 0u);
  std::vector<SeamVertex> scratch;

  for (uint32_t oi = 0; oi < obj_count; ++oi) {
    const uint32_t obj_off = ReadBe32(mdlgeo + mg_toff + static_cast<size_t>(oi) * 4u);
    if (!InBounds(mg_size, obj_off, 0x30u)) continue;
    const uint8_t* obj = mdlgeo + obj_off;
    if (!ChunkMagicEquals(obj, "ObjGeo", 6u)) continue;

    const uint32_t obj_hsz = ReadBe32(obj + 12u);
    const uint32_t obj_size = ReadBe32(obj + 16u);
    const uint32_t gd_rel = ReadBe32(obj + 40u);
    if (obj_hsz != 0x30u || !InBounds(mg_size, obj_off, obj_size)) continue;
    if (!InBounds(obj_size, gd_rel, 0x30u)) continue;

    const uint8_t* gd = obj + gd_rel;
    if (!ChunkMagicEquals(gd, "GeoDecl", 7u)) continue;
    const uint32_t gd_hsz = ReadBe32(gd + 12u);
    const uint32_t gd_size = ReadBe32(gd + 16u);
    const uint32_t decl_count = ReadBe32(gd + 20u);
    const uint32_t gd_toff = ReadBe32(gd + 32u);
    if (gd_hsz != 0x30u || !InBounds(obj_size, gd_rel, gd_size)) continue;
    if (!InBounds(gd_size, gd_toff, static_cast<size_t>(decl_count) * 4u)) continue;

    for (uint32_t di = 0; di < decl_count; ++di) {
      const uint32_t decl_rel = ReadBe32(gd + gd_toff + static_cast<size_t>(di) * 4u);
      if (!InBounds(gd_size, decl_rel, 0x30u)) continue;
      const uint8_t* decl = gd + decl_rel;
      const size_t decl_avail = static_cast<size_t>(gd_size) - decl_rel;

      const uint32_t tails_off = ReadBe32(decl + 0u);
      const uint32_t num_tails = ReadBe32(decl + 4u);
      const uint32_t num_elems = ReadBe32(decl + 16u);
      if (num_tails == 0u || num_elems == 0u) continue;
      if (!InBounds(decl_avail, tails_off, static_cast<size_t>(num_tails) * 16u)) continue;
      if (!InBounds(decl_avail, 0x30u, static_cast<size_t>(num_elems) * 12u)) continue;

      bool has_pos = false;
      bool has_nrm = false;
      bool has_tex = false;
      uint16_t pos_off = 0;
      uint16_t nrm_off = 0;
      uint16_t tex_off = 0;
      uint8_t tex_size = 0;

      for (uint32_t k = 0; k < num_elems; ++k) {
        const uint8_t* el = decl + 0x30u + static_cast<size_t>(k) * 12u;
        const uint16_t stream = ReadBe16(el + 0u);
        if (stream == 0xFFu) break;
        if (stream != 0u) continue;
        const uint16_t bo = ReadBe16(el + 2u);
        const uint32_t typ = ReadBe32(el + 4u);
        const uint8_t usage = el[9u];
        const uint8_t usage_idx = el[10u];
        if (usage == kUsagePosition && usage_idx == 0u && typ == kDeclTypeF3) {
          has_pos = true;
          pos_off = bo;
        } else if (usage == kUsageNormal && usage_idx == 0u && typ == kDeclTypeHend3n) {
          has_nrm = true;
          nrm_off = bo;
        } else if (usage == kUsageTexcoord && usage_idx == 0u &&
                   (typ == kDeclTypeH2 || typ == kDeclTypeF2)) {
          has_tex = true;
          tex_off = bo;
          tex_size = (typ == kDeclTypeH2) ? 4u : 8u;
        }
      }

      if (!has_pos || !has_nrm) continue;

      const uint32_t vb_idx = ReadBe32(decl + tails_off + 0u);
      const uint32_t stride = ReadBe32(decl + tails_off + 4u);
      if (vb_idx >= vbufs.size() || visited_vbuf[vb_idx]) continue;
      if (stride == 0u) continue;
      if (static_cast<uint32_t>(pos_off) + 12u > stride) continue;
      if (static_cast<uint32_t>(nrm_off) + 4u > stride) continue;
      if (has_tex && static_cast<uint32_t>(tex_off) + tex_size > stride) continue;

      const VbufSpan& span = vbufs[vb_idx];
      if (span.size < stride || !InBounds(ds, span.base, span.size)) continue;

      visited_vbuf[vb_idx] = 1u;
      stats.vbufs_scanned += 1u;
      WeldVertexBuffer(data + span.base, span.size, stride, pos_off, nrm_off, has_tex, tex_off, tex_size,
                       scratch, stats);
    }
  }

  return stats;
}

}  // namespace doa4::stage_seam_weld
