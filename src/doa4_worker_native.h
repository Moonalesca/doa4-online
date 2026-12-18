// Native version of the hot morph-target vertex blending function sub_82375330 (0.4.28): the bit-exact core, no SDK types.
//
// Why the recompiled version is slow: for every vertex in the morph list, it loads three scalar floats from each source buffer,
// writes them to individual 4-byte slots on the guest stack, reads them back with four 16-byte lvlx loads (store-forwarding
// stalls on every component), switches MXCSR between scalar and vector flush modes twice per vertex (four times when blending
// both position and normal), stores the 16-byte vector back to the stack, reloads three scalar floats, and writes them to the
// destination vertex buffer. When normals are packed, it also runs an AVX2-emulated variable shift loop (simde_mm_sllv_epi32)
// and reloads the pack constants from memory every vertex.
//
// This native version keeps every floating-point operation in the exact same order, precision, and flush mode, hoisting the
// constant vector load and MXCSR switch outside the loop, and performing the 3-component loads/stores and normal packing
// directly in registers. Dead stack slots are written once after the loop so guest memory is equal byte for byte.
//
// The simde_mm_* names must be declared before this header (the game: simde; the host test: a shim onto the intrinsics).
// Vectors are held as the recompiler holds them: guest x in lane 3, y in lane 2, z in lane 1, w in lane 0.
#pragma once

#include <climits>
#include <cstdint>
#include <cstring>

#if defined(__FAST_MATH__)
#error "doa4_worker_native.h must not be compiled with fast-math"
#endif

#if defined(REX_PHYSICAL_OFFSET_IN_CODE) && REX_PHYSICAL_OFFSET_IN_CODE
#define DOA4_WORKER_PHYS_OFFSET(a) ((a) >= 0xE0000000u ? 0x1000u : 0u)
#else
#define DOA4_WORKER_PHYS_OFFSET(a) 0u
#endif

namespace doa4::worker_native {

using Vec = simde__m128;
using VecI = simde__m128i;

inline constexpr int kRunOriginal = -1;
inline constexpr uint32_t kFrameSize = 912u;

// Guest constants, read from the image as the original does.
inline constexpr uint32_t kAddrZero = 0x8217D2C4u;         // 0.0f
inline constexpr uint32_t kAddrOne = 0x8204FE70u;          // 1.0f (-32251 << 16 - 400)
inline constexpr uint32_t kAddrPackCfg = 0x821FF760u;      // normal-packing scale / shift / mask vector
inline constexpr uint32_t kAddrUnpackScale = 0x821FF980u;  // normal-unpacking float scale vector
inline constexpr uint32_t kAddrUnpackShift = 0x821FF990u;  // normal-unpacking left/right shift vector
inline constexpr uint32_t kAddrLockTag = 0x83301930u;      // r6 passed to sub_82377B18

inline constexpr uint32_t kFrameSize1 = 1584u;  // sub_823769C0
inline constexpr uint32_t kFrameSize3 = 944u;   // sub_82375A50

// ---- guest memory ----
inline uint8_t* At(uint8_t* base, uint32_t a) { return base + a + DOA4_WORKER_PHYS_OFFSET(a); }

inline uint32_t LoadU32(uint8_t* base, uint32_t a) {
  uint32_t v;
  std::memcpy(&v, At(base, a), 4);
  return __builtin_bswap32(v);
}
inline void StoreU32(uint8_t* base, uint32_t a, uint32_t v) {
  v = __builtin_bswap32(v);
  std::memcpy(At(base, a), &v, 4);
}
inline void StoreU64(uint8_t* base, uint32_t a, uint64_t v) {
  v = __builtin_bswap64(v);
  std::memcpy(At(base, a), &v, 8);
}
inline void StoreF32(uint8_t* base, uint32_t a, float f) {
  uint32_t v;
  std::memcpy(&v, &f, 4);
  StoreU32(base, a, v);
}
inline VecI ReverseBytes(VecI v) {
  return simde_mm_shuffle_epi8(v, simde_mm_set_epi8(0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15));
}
inline VecI LoadVecI(uint8_t* base, uint32_t a) {
  return ReverseBytes(simde_mm_loadu_si128(reinterpret_cast<const VecI*>(At(base, a & ~15u))));
}
inline void StoreVec(uint8_t* base, uint32_t a, Vec v) {
  simde_mm_storeu_si128(reinterpret_cast<VecI*>(At(base, a & ~15u)), ReverseBytes(simde_mm_castps_si128(v)));
}

// ---- vector helpers ----
inline Vec Add(Vec a, Vec b) { return simde_mm_add_ps(a, b); }
inline Vec Mul(Vec a, Vec b) { return simde_mm_mul_ps(a, b); }
inline Vec Zero() { return simde_mm_setzero_ps(); }

inline Vec MakeVec3Zero(uint32_t x, uint32_t y, uint32_t z, uint32_t w) {
  return simde_mm_castsi128_ps(simde_mm_set_epi32(static_cast<int>(x), static_cast<int>(y), static_cast<int>(z),
                                                  static_cast<int>(w)));
}
inline Vec LoadVec3Zero(uint8_t* base, uint32_t a, uint32_t zero_bits) {
  return MakeVec3Zero(LoadU32(base, a), LoadU32(base, a + 4), LoadU32(base, a + 8), zero_bits);
}
inline void StoreVec3(uint8_t* base, uint32_t a, Vec v) {
  const VecI vi = simde_mm_castps_si128(v);
  StoreU32(base, a + 0, static_cast<uint32_t>(simde_mm_extract_epi32(vi, 3)));
  StoreU32(base, a + 4, static_cast<uint32_t>(simde_mm_extract_epi32(vi, 2)));
  StoreU32(base, a + 8, static_cast<uint32_t>(simde_mm_extract_epi32(vi, 1)));
}

// Matches rex::ppc::simd::IsConvertSaturating<true> and ConvertSaturate<i32, f32> (vctsxs).
inline bool IsConvertSaturatingSigned(Vec scaled) {
  const Vec above = simde_mm_cmpge_ps(scaled, simde_mm_set1_ps(0x1p31f));
  const Vec below = simde_mm_cmplt_ps(scaled, simde_mm_set1_ps(-0x1p31f));
  return simde_mm_movemask_ps(simde_mm_or_ps(above, below)) != 0;
}
inline VecI ConvertSaturateI32(Vec src) {
  const Vec nan_mask = simde_mm_cmpunord_ps(src, src);
  const VecI trunc = simde_mm_cvttps_epi32(src);
  VecI overflow = simde_mm_cmpeq_epi32(trunc, simde_mm_set1_epi32(INT_MIN));
  overflow = simde_mm_andnot_si128(simde_mm_castps_si128(src), overflow);
  const Vec clamped = simde_mm_blendv_ps(simde_mm_castsi128_ps(trunc),
                                         simde_mm_castsi128_ps(simde_mm_set1_epi32(INT_MAX)),
                                         simde_mm_castsi128_ps(overflow));
  return simde_mm_andnot_si128(simde_mm_castps_si128(nan_mask), simde_mm_castps_si128(clamped));
}

struct PackParams {
  Vec scale;
  uint32_t sh_x, sh_y, sh_z;
  uint32_t mask1, mask2;
};

inline PackParams LoadPackParams(uint8_t* base) {
  const VecI cfg_v = LoadVecI(base, kAddrPackCfg);
  PackParams p;
  p.scale = simde_mm_castsi128_ps(simde_mm_shuffle_epi32(cfg_v, 0xF3));
  const uint32_t c3 = static_cast<uint32_t>(simde_mm_extract_epi32(cfg_v, 3));
  const uint32_t c2 = static_cast<uint32_t>(simde_mm_extract_epi32(cfg_v, 2));
  const uint32_t c1 = static_cast<uint32_t>(simde_mm_extract_epi32(cfg_v, 1));
  p.sh_x = c3 & 0x1Fu;
  p.sh_y = c2 & 0x1Fu;
  p.sh_z = c1 & 0x1Fu;
  p.mask1 = c2 >> 8;
  p.mask2 = c1 >> 8;
  return p;
}

inline uint32_t PackNormal(Vec n, const PackParams& p, uint8_t& vscr_sat) {
  const Vec scaled = simde_mm_round_ps(Mul(n, p.scale), SIMDE_MM_FROUND_TO_NEAREST_INT | SIMDE_MM_FROUND_NO_EXC);
  if (IsConvertSaturatingSigned(scaled)) [[unlikely]] vscr_sat = 1;
  const VecI q = ConvertSaturateI32(scaled);
  const uint32_t w0 = static_cast<uint32_t>(simde_mm_extract_epi32(q, 3)) << p.sh_x;
  const uint32_t w1 = static_cast<uint32_t>(simde_mm_extract_epi32(q, 2)) << p.sh_y;
  const uint32_t w2 = static_cast<uint32_t>(simde_mm_extract_epi32(q, 1)) << p.sh_z;
  const uint32_t t = (w1 & ~p.mask1) | (w0 & p.mask1);
  return (w2 & ~p.mask2) | (t & p.mask2);
}

struct UnpackParams {
  Vec scale;
  uint32_t ls[4];
  uint32_t rs[4];
};

inline UnpackParams LoadUnpackParams(uint8_t* base) {
  UnpackParams u;
  u.scale = simde_mm_castsi128_ps(LoadVecI(base, kAddrUnpackScale));
  const VecI sh = LoadVecI(base, kAddrUnpackShift);
  const uint32_t w0 = static_cast<uint32_t>(simde_mm_extract_epi32(sh, 0));
  const uint32_t w1 = static_cast<uint32_t>(simde_mm_extract_epi32(sh, 1));
  const uint32_t w2 = static_cast<uint32_t>(simde_mm_extract_epi32(sh, 2));
  const uint32_t w3 = static_cast<uint32_t>(simde_mm_extract_epi32(sh, 3));
  u.ls[0] = w0 & 31u; u.rs[0] = (w0 >> 16) & 31u;
  u.ls[1] = w1 & 31u; u.rs[1] = (w1 >> 16) & 31u;
  u.ls[2] = w2 & 31u; u.rs[2] = (w2 >> 16) & 31u;
  u.ls[3] = w3 & 31u; u.rs[3] = (w3 >> 16) & 31u;
  return u;
}

inline Vec UnpackNormal(uint32_t packed, const UnpackParams& u) {
  const int32_t i3 = static_cast<int32_t>(packed << u.ls[3]) >> u.rs[3];
  const int32_t i2 = static_cast<int32_t>(packed << u.ls[2]) >> u.rs[2];
  const int32_t i1 = static_cast<int32_t>(packed << u.ls[1]) >> u.rs[1];
  const int32_t i0 = static_cast<int32_t>(packed << u.ls[0]) >> u.rs[0];
  return Mul(simde_mm_cvtepi32_ps(simde_mm_set_epi32(i3, i2, i1, i0)), u.scale);
}

// Registers the original saves on its stack in the prologue.
struct SavedRegisters {
  uint64_t r20_r31[12];
  uint64_t f30, f31;
  uint32_t lr;
};

template <class Callbacks>
inline void AnnounceWrite(Callbacks&& cb, uint32_t addr, uint32_t len) {
  if constexpr (requires { cb.announce(addr, len); }) {
    cb.announce(addr, len);
  }
}

// ---- 0x82375330 ----
// Blends two morph-target vertex streams (positions, normals, or both) weighted by (f1, f2) into locked vertex buffers.
// `callbacks` provides:
//   uint32_t lock_vbs(uint32_t table_addr, uint32_t arg_r3, uint32_t mesh_idx, uint32_t tag, uint32_t flag)  -> sub_82377B18
//   void post_normals(uint32_t arg_r3, uint32_t mesh_idx)                                                    -> sub_82377F30
//   void unlock_vbs(uint32_t table_addr, uint32_t handle)                                                    -> sub_82377EE0
//   void set_flush_mode(bool on)                                                                             -> ctx.fpscr.SetFlushMode
//   bool nj() const                                                                                          -> ctx.vscr.nj != 0
// Returns 0 on completion, or kRunOriginal before anything is modified.
template <class Callbacks>
inline int BlendMorphVertices(uint8_t* base, uint32_t r1, uint32_t arg_r3, uint32_t desc, int32_t idx0, int32_t idx1,
                              int32_t flag_r10, double f1, double f2, const SavedRegisters& saved, uint8_t& vscr_sat,
                              Callbacks&& cb) {
  if (r1 & 15u) return kRunOriginal;

  const uint32_t frame = r1 - kFrameSize;
  for (uint32_t i = 0; i < 12; ++i) StoreU64(base, r1 - 104u + 8u * i, saved.r20_r31[i]);
  StoreU32(base, r1 - 8u, saved.lr);
  StoreU64(base, r1 - 120u, saved.f30);
  StoreU64(base, r1 - 112u, saved.f31);
  StoreU32(base, frame, r1);

  if (idx0 < 0) return 0;
  const int32_t limit = static_cast<int32_t>(LoadU32(base, desc + 20u));
  if (idx0 >= limit || idx1 < 0 || idx1 >= limit) return 0;

  const uint32_t handle = cb.lock_vbs(frame + 144u, arg_r3, LoadU32(base, desc + 12u), kAddrLockTag, 1u);

  // Convert weights f1/f2 -> float with flush mode disabled (matching stfs f31 / stfs f30).
  cb.set_flush_mode(false);
  const float w0 = static_cast<float>(f1);
  const float w1 = static_cast<float>(f2);
  StoreF32(base, frame + 112u, w1);

  const uint32_t off0 = (static_cast<uint32_t>(idx0 + 7) << 2) & 0xFFFFFFFCu;
  const uint32_t off1 = (static_cast<uint32_t>(idx1 + 7) << 2) & 0xFFFFFFFCu;
  uint32_t src0 = LoadU32(base, desc + off0);
  uint32_t src1 = LoadU32(base, desc + off1);
  uint32_t cmd_ptr = LoadU32(base, desc + 24u);
  const uint32_t mode = LoadU32(base, desc + 16u);

  const Vec v_w0 = simde_mm_set1_ps(w0);
  const Vec v_w1 = simde_mm_set1_ps(w1);

  if (mode == 2u) {
    uint32_t entry = LoadU32(base, cmd_ptr);
    if (entry != 0xFFFFFFFFu) {
      const uint32_t zero_bits = LoadU32(base, kAddrZero);
      StoreU32(base, frame + 120u, zero_bits);
      StoreU32(base, frame + 116u, zero_bits);
      const PackParams pack = LoadPackParams(base);

      cb.set_flush_mode(cb.nj());
      Vec last_pos = Zero();
      Vec last_96 = Zero();
      bool wrote_96 = false;
      uint32_t last_n0 = 0, last_n1 = 0, last_n2 = 0;

      do {
        if (entry & 0x80000000u) {
          src0 += 24u;
          src1 += 24u;
        }
        const uint32_t submesh = (entry >> 24) & 0x7Fu;
        const uint32_t offset = entry & 0x00FFFFFFu;
        const uint32_t dst = LoadU32(base, frame + 148u + submesh * 20u) + offset;

        const Vec p1 = LoadVec3Zero(base, src1, zero_bits);
        const Vec p0 = LoadVec3Zero(base, src0, zero_bits);
        const Vec pos = Add(Mul(p0, v_w0), Mul(p1, v_w1));
        const uint32_t is_packed = LoadU32(base, frame + 160u + submesh * 20u);
        AnnounceWrite(cb, dst, is_packed != 0u ? 16u : 24u);
        StoreVec3(base, dst, pos);
        last_pos = pos;

        const uint32_t n0x = LoadU32(base, src0 + 12u);
        const uint32_t n0y = LoadU32(base, src0 + 16u);
        const uint32_t n0z = LoadU32(base, src0 + 20u);
        const Vec n1 = LoadVec3Zero(base, src1 + 12u, zero_bits);
        const Vec n0 = MakeVec3Zero(n0x, n0y, n0z, zero_bits);
        const Vec norm = Add(Mul(n0, v_w0), Mul(n1, v_w1));
        last_n0 = n0x;
        last_n1 = n0y;
        last_n2 = n0z;

        if (is_packed != 0u) {
          const uint32_t packed = PackNormal(norm, pack, vscr_sat);
          StoreU32(base, (dst + 12u) & ~3u, packed);
        } else {
          StoreVec3(base, dst + 12u, norm);
          last_96 = norm;
          wrote_96 = true;
        }

        cmd_ptr += 4u;
        entry = LoadU32(base, cmd_ptr);
      } while (entry != 0xFFFFFFFFu);

      cb.set_flush_mode(false);
      StoreVec(base, frame + 128u, last_pos);
      StoreU32(base, frame + 88u, zero_bits);
      StoreU32(base, frame + 80u, last_n2);
      StoreU32(base, frame + 84u, last_n1);
      StoreU32(base, frame + 112u, last_n0);
      if (wrote_96) StoreVec(base, frame + 96u, last_96);
    }
  } else if (mode == 1u) {
    uint32_t entry = LoadU32(base, cmd_ptr);
    if (entry != 0xFFFFFFFFu) {
      const uint32_t zero_bits = LoadU32(base, kAddrZero);
      const PackParams pack = LoadPackParams(base);

      cb.set_flush_mode(cb.nj());
      Vec last_96 = Zero();
      bool wrote_96 = false;
      uint32_t last_n0 = 0, last_n1 = 0, last_n2 = 0;

      do {
        if (entry & 0x80000000u) {
          src0 += 12u;
          src1 += 12u;
        }
        const uint32_t submesh = (entry >> 24) & 0x7Fu;
        const uint32_t offset = entry & 0x00FFFFFFu;
        const uint32_t dst = LoadU32(base, frame + 148u + submesh * 20u) + offset;
        const uint32_t is_packed = LoadU32(base, frame + 160u + submesh * 20u);

        const uint32_t n0x = LoadU32(base, src0 + 0u);
        const uint32_t n0y = LoadU32(base, src0 + 4u);
        const uint32_t n0z = LoadU32(base, src0 + 8u);
        const Vec n1 = LoadVec3Zero(base, src1, zero_bits);
        const Vec n0 = MakeVec3Zero(n0x, n0y, n0z, zero_bits);
        const Vec norm = Add(Mul(n0, v_w0), Mul(n1, v_w1));
        last_n0 = n0x;
        last_n1 = n0y;
        last_n2 = n0z;

        if (is_packed != 0u) {
          const uint32_t packed = PackNormal(norm, pack, vscr_sat);
          const uint32_t norm_dst = (dst + 12u) & ~3u;
          AnnounceWrite(cb, norm_dst, 4u);
          StoreU32(base, norm_dst, packed);
        } else {
          AnnounceWrite(cb, dst + 12u, 12u);
          StoreVec3(base, dst + 12u, norm);
          last_96 = norm;
          wrote_96 = true;
        }

        cmd_ptr += 4u;
        entry = LoadU32(base, cmd_ptr);
      } while (entry != 0xFFFFFFFFu);

      cb.set_flush_mode(false);
      StoreU32(base, frame + 88u, zero_bits);
      StoreU32(base, frame + 80u, last_n2);
      StoreU32(base, frame + 84u, last_n1);
      StoreU32(base, frame + 116u, last_n0);
      if (wrote_96) StoreVec(base, frame + 96u, last_96);
    }
  } else if (mode == 0u) {
    uint32_t entry = LoadU32(base, cmd_ptr);
    if (entry != 0xFFFFFFFFu) {
      const uint32_t zero_bits = LoadU32(base, kAddrZero);
      StoreU32(base, frame + 116u, zero_bits);
      StoreU32(base, frame + 120u, zero_bits);

      cb.set_flush_mode(cb.nj());
      Vec last_pos = Zero();
      uint32_t last_p0 = 0, last_p1 = 0, last_p2 = 0;

      do {
        if (entry & 0x80000000u) {
          src0 += 12u;
          src1 += 12u;
        }
        const uint32_t submesh = (entry >> 24) & 0x7Fu;
        const uint32_t offset = entry & 0x00FFFFFFu;
        const uint32_t dst = LoadU32(base, frame + 148u + submesh * 20u) + offset;

        const uint32_t p0x = LoadU32(base, src0 + 0u);
        const uint32_t p0y = LoadU32(base, src0 + 4u);
        const uint32_t p0z = LoadU32(base, src0 + 8u);
        const Vec p1 = LoadVec3Zero(base, src1, zero_bits);
        const Vec p0 = MakeVec3Zero(p0x, p0y, p0z, zero_bits);
        const Vec pos = Add(Mul(p0, v_w0), Mul(p1, v_w1));
        AnnounceWrite(cb, dst, 12u);
        StoreVec3(base, dst, pos);
        last_pos = pos;
        last_p0 = p0x;
        last_p1 = p0y;
        last_p2 = p0z;

        cmd_ptr += 4u;
        entry = LoadU32(base, cmd_ptr);
      } while (entry != 0xFFFFFFFFu);

      cb.set_flush_mode(false);
      StoreU32(base, frame + 88u, last_p2);
      StoreU32(base, frame + 80u, last_p1);
      StoreU32(base, frame + 84u, last_p0);
      StoreVec(base, frame + 96u, last_pos);
    }
  }

  const uint32_t mode_end = LoadU32(base, desc + 16u);
  if ((mode_end == 1u || mode_end == 2u) && flag_r10 != 0) cb.post_normals(arg_r3, LoadU32(base, desc + 12u));
  cb.unlock_vbs(frame + 144u, handle);
  return 0;
}

// ---- 0x823769C0 ----
// Blends one morph target (idx0, weight f1) over the locked base vertex buffer (weight 1.0f - f1).
template <class Callbacks>
inline int BlendMorphVertices1OverVB(uint8_t* base, uint32_t r1, uint32_t arg_r3, uint32_t desc, int32_t idx0,
                                     int32_t flag_r8, double f1, uint8_t& vscr_sat, Callbacks&& cb) {
  if (r1 & 15u) return kRunOriginal;
  if (idx0 < 0) return 0;
  const int32_t limit = static_cast<int32_t>(LoadU32(base, desc + 20u));
  if (idx0 >= limit) return 0;

  const uint32_t frame = r1 - kFrameSize1;
  StoreU32(base, frame, r1);

  cb.set_flush_mode(false);
  float one_f;
  const uint32_t one_bits = LoadU32(base, kAddrOne);
  std::memcpy(&one_f, &one_bits, 4);
  const float w1 = static_cast<float>(f1);
  const float w0 = static_cast<float>(static_cast<double>(one_f) - f1);

  const uint32_t mesh_idx = LoadU32(base, desc + 12u);
  const uint32_t handle = cb.lock_vbs(frame + 144u, arg_r3, mesh_idx, kAddrLockTag, 1u);
  (void)cb.lock_vbs(frame + 784u, arg_r3, mesh_idx, kAddrLockTag, 0u);

  const uint32_t off0 = (static_cast<uint32_t>(idx0 + 7) << 2) & 0xFFFFFFFCu;
  uint32_t src_m = LoadU32(base, desc + off0);
  uint32_t cmd_ptr = LoadU32(base, desc + 24u);
  const uint32_t mode = LoadU32(base, desc + 16u);
  const Vec v_w1 = simde_mm_set1_ps(w1);
  const Vec v_w0 = simde_mm_set1_ps(w0);

  if (mode == 2u) {
    uint32_t entry = LoadU32(base, cmd_ptr);
    if (entry != 0xFFFFFFFFu) {
      const uint32_t zero_bits = LoadU32(base, kAddrZero);
      const PackParams pack = LoadPackParams(base);
      const UnpackParams unpack = LoadUnpackParams(base);
      cb.set_flush_mode(cb.nj());
      do {
        if (entry & 0x80000000u) src_m += 24u;
        const uint32_t submesh = (entry >> 24) & 0x7Fu;
        const uint32_t offset = entry & 0x00FFFFFFu;
        const uint32_t src_vb = LoadU32(base, frame + 788u + submesh * 20u) + offset;
        const uint32_t dst = LoadU32(base, frame + 148u + submesh * 20u) + offset;
        const uint32_t is_packed = LoadU32(base, frame + 160u + submesh * 20u);

        const Vec pm = LoadVec3Zero(base, src_m, zero_bits);
        const Vec pb = LoadVec3Zero(base, src_vb, zero_bits);
        const Vec pos = Add(Mul(pb, v_w0), Mul(pm, v_w1));
        AnnounceWrite(cb, dst, is_packed != 0u ? 16u : 24u);
        StoreVec3(base, dst, pos);

        const Vec nm = LoadVec3Zero(base, src_m + 12u, zero_bits);
        if (is_packed != 0u) {
          const Vec nb = UnpackNormal(LoadU32(base, src_vb + 12u), unpack);
          const Vec norm = Add(Mul(nb, v_w0), Mul(nm, v_w1));
          StoreU32(base, (dst + 12u) & ~3u, PackNormal(norm, pack, vscr_sat));
        } else {
          const Vec nb = LoadVec3Zero(base, src_vb + 12u, zero_bits);
          const Vec norm = Add(Mul(nb, v_w0), Mul(nm, v_w1));
          StoreVec3(base, dst + 12u, norm);
        }
        cmd_ptr += 4u;
        entry = LoadU32(base, cmd_ptr);
      } while (entry != 0xFFFFFFFFu);
      cb.set_flush_mode(false);
    }
  } else if (mode == 1u) {
    uint32_t entry = LoadU32(base, cmd_ptr);
    if (entry != 0xFFFFFFFFu) {
      const uint32_t zero_bits = LoadU32(base, kAddrZero);
      const PackParams pack = LoadPackParams(base);
      const UnpackParams unpack = LoadUnpackParams(base);
      cb.set_flush_mode(cb.nj());
      do {
        if (entry & 0x80000000u) src_m += 12u;
        const uint32_t submesh = (entry >> 24) & 0x7Fu;
        const uint32_t offset = entry & 0x00FFFFFFu;
        const uint32_t src_vb = LoadU32(base, frame + 788u + submesh * 20u) + offset;
        const uint32_t dst = LoadU32(base, frame + 148u + submesh * 20u) + offset;
        const uint32_t is_packed = LoadU32(base, frame + 160u + submesh * 20u);

        const Vec nm = LoadVec3Zero(base, src_m, zero_bits);
        if (is_packed != 0u) {
          const Vec nb = UnpackNormal(LoadU32(base, src_vb + 12u), unpack);
          const Vec norm = Add(Mul(nb, v_w0), Mul(nm, v_w1));
          const uint32_t ndst = (dst + 12u) & ~3u;
          AnnounceWrite(cb, ndst, 4u);
          StoreU32(base, ndst, PackNormal(norm, pack, vscr_sat));
        } else {
          const Vec nb = LoadVec3Zero(base, src_vb + 12u, zero_bits);
          const Vec norm = Add(Mul(nb, v_w0), Mul(nm, v_w1));
          AnnounceWrite(cb, dst + 12u, 12u);
          StoreVec3(base, dst + 12u, norm);
        }
        cmd_ptr += 4u;
        entry = LoadU32(base, cmd_ptr);
      } while (entry != 0xFFFFFFFFu);
      cb.set_flush_mode(false);
    }
  } else if (mode == 0u) {
    uint32_t entry = LoadU32(base, cmd_ptr);
    if (entry != 0xFFFFFFFFu) {
      const uint32_t zero_bits = LoadU32(base, kAddrZero);
      cb.set_flush_mode(cb.nj());
      do {
        if (entry & 0x80000000u) src_m += 12u;
        const uint32_t submesh = (entry >> 24) & 0x7Fu;
        const uint32_t offset = entry & 0x00FFFFFFu;
        const uint32_t src_vb = LoadU32(base, frame + 788u + submesh * 20u) + offset;
        const uint32_t dst = LoadU32(base, frame + 148u + submesh * 20u) + offset;

        const Vec pm = LoadVec3Zero(base, src_m, zero_bits);
        const Vec pb = LoadVec3Zero(base, src_vb, zero_bits);
        const Vec pos = Add(Mul(pb, v_w0), Mul(pm, v_w1));
        AnnounceWrite(cb, dst, 12u);
        StoreVec3(base, dst, pos);

        cmd_ptr += 4u;
        entry = LoadU32(base, cmd_ptr);
      } while (entry != 0xFFFFFFFFu);
      cb.set_flush_mode(false);
    }
  }

  const uint32_t mode_end = LoadU32(base, desc + 16u);
  if ((mode_end == 1u || mode_end == 2u) && flag_r8 != 0) cb.post_normals(arg_r3, LoadU32(base, desc + 12u));
  cb.unlock_vbs(frame + 784u, handle);
  cb.unlock_vbs(frame + 144u, handle);
  return 0;
}

// ---- 0x82375A50 ----
// Blends three morph-target vertex streams weighted by (f1, f2, f3) into locked vertex buffers.
template <class Callbacks>
inline int BlendMorphVertices3(uint8_t* base, uint32_t r1, uint32_t arg_r3, uint32_t desc, int32_t idx0, int32_t idx1,
                               int32_t idx2, double f1, double f2, double f3, uint8_t& vscr_sat, Callbacks&& cb) {
  if (r1 & 15u) return kRunOriginal;
  if (idx0 < 0) return 0;
  const int32_t limit = static_cast<int32_t>(LoadU32(base, desc + 20u));
  if (idx0 >= limit || idx1 < 0 || idx1 >= limit || idx2 < 0 || idx2 >= limit) return 0;

  const uint32_t frame = r1 - kFrameSize3;
  StoreU32(base, frame, r1);
  const uint32_t handle = cb.lock_vbs(frame + 144u, arg_r3, LoadU32(base, desc + 12u), kAddrLockTag, 1u);

  cb.set_flush_mode(false);
  const float w0 = static_cast<float>(f1);
  const float w1 = static_cast<float>(f2);
  const float w2 = static_cast<float>(f3);

  uint32_t src0 = LoadU32(base, desc + ((static_cast<uint32_t>(idx0 + 7) << 2) & 0xFFFFFFFCu));
  uint32_t src1 = LoadU32(base, desc + ((static_cast<uint32_t>(idx1 + 7) << 2) & 0xFFFFFFFCu));
  uint32_t src2 = LoadU32(base, desc + ((static_cast<uint32_t>(idx2 + 7) << 2) & 0xFFFFFFFCu));
  uint32_t cmd_ptr = LoadU32(base, desc + 24u);
  const uint32_t mode = LoadU32(base, desc + 16u);
  const Vec v_w0 = simde_mm_set1_ps(w0);
  const Vec v_w1 = simde_mm_set1_ps(w1);
  const Vec v_w2 = simde_mm_set1_ps(w2);

  if (mode == 2u) {
    uint32_t entry = LoadU32(base, cmd_ptr);
    if (entry != 0xFFFFFFFFu) {
      const uint32_t zero_bits = LoadU32(base, kAddrZero);
      const PackParams pack = LoadPackParams(base);
      cb.set_flush_mode(cb.nj());
      do {
        if (entry & 0x80000000u) { src0 += 24u; src1 += 24u; src2 += 24u; }
        const uint32_t submesh = (entry >> 24) & 0x7Fu;
        const uint32_t offset = entry & 0x00FFFFFFu;
        const uint32_t dst = LoadU32(base, frame + 148u + submesh * 20u) + offset;
        const uint32_t is_packed = LoadU32(base, frame + 160u + submesh * 20u);

        const Vec p0 = LoadVec3Zero(base, src0, zero_bits);
        const Vec p1 = LoadVec3Zero(base, src1, zero_bits);
        const Vec p2 = LoadVec3Zero(base, src2, zero_bits);
        const Vec pos = Add(Add(Mul(p0, v_w0), Mul(p1, v_w1)), Mul(p2, v_w2));
        AnnounceWrite(cb, dst, is_packed != 0u ? 16u : 24u);
        StoreVec3(base, dst, pos);

        const Vec n0 = LoadVec3Zero(base, src0 + 12u, zero_bits);
        const Vec n1 = LoadVec3Zero(base, src1 + 12u, zero_bits);
        const Vec n2 = LoadVec3Zero(base, src2 + 12u, zero_bits);
        const Vec norm = Add(Add(Mul(n0, v_w0), Mul(n1, v_w1)), Mul(n2, v_w2));
        if (is_packed != 0u) {
          StoreU32(base, (dst + 12u) & ~3u, PackNormal(norm, pack, vscr_sat));
        } else {
          StoreVec3(base, dst + 12u, norm);
        }
        cmd_ptr += 4u;
        entry = LoadU32(base, cmd_ptr);
      } while (entry != 0xFFFFFFFFu);
      cb.set_flush_mode(false);
    }
  } else if (mode == 1u) {
    uint32_t entry = LoadU32(base, cmd_ptr);
    if (entry != 0xFFFFFFFFu) {
      const uint32_t zero_bits = LoadU32(base, kAddrZero);
      const PackParams pack = LoadPackParams(base);
      cb.set_flush_mode(cb.nj());
      do {
        if (entry & 0x80000000u) { src0 += 12u; src1 += 12u; src2 += 12u; }
        const uint32_t submesh = (entry >> 24) & 0x7Fu;
        const uint32_t offset = entry & 0x00FFFFFFu;
        const uint32_t dst = LoadU32(base, frame + 148u + submesh * 20u) + offset;
        const uint32_t is_packed = LoadU32(base, frame + 160u + submesh * 20u);

        const Vec n0 = LoadVec3Zero(base, src0, zero_bits);
        const Vec n1 = LoadVec3Zero(base, src1, zero_bits);
        const Vec n2 = LoadVec3Zero(base, src2, zero_bits);
        const Vec norm = Add(Add(Mul(n0, v_w0), Mul(n1, v_w1)), Mul(n2, v_w2));
        if (is_packed != 0u) {
          const uint32_t ndst = (dst + 12u) & ~3u;
          AnnounceWrite(cb, ndst, 4u);
          StoreU32(base, ndst, PackNormal(norm, pack, vscr_sat));
        } else {
          AnnounceWrite(cb, dst + 12u, 12u);
          StoreVec3(base, dst + 12u, norm);
        }
        cmd_ptr += 4u;
        entry = LoadU32(base, cmd_ptr);
      } while (entry != 0xFFFFFFFFu);
      cb.set_flush_mode(false);
    }
  } else if (mode == 0u) {
    uint32_t entry = LoadU32(base, cmd_ptr);
    if (entry != 0xFFFFFFFFu) {
      const uint32_t zero_bits = LoadU32(base, kAddrZero);
      cb.set_flush_mode(cb.nj());
      do {
        if (entry & 0x80000000u) { src0 += 12u; src1 += 12u; src2 += 12u; }
        const uint32_t submesh = (entry >> 24) & 0x7Fu;
        const uint32_t offset = entry & 0x00FFFFFFu;
        const uint32_t dst = LoadU32(base, frame + 148u + submesh * 20u) + offset;

        const Vec p0 = LoadVec3Zero(base, src0, zero_bits);
        const Vec p1 = LoadVec3Zero(base, src1, zero_bits);
        const Vec p2 = LoadVec3Zero(base, src2, zero_bits);
        const Vec pos = Add(Add(Mul(p0, v_w0), Mul(p1, v_w1)), Mul(p2, v_w2));
        AnnounceWrite(cb, dst, 12u);
        StoreVec3(base, dst, pos);

        cmd_ptr += 4u;
        entry = LoadU32(base, cmd_ptr);
      } while (entry != 0xFFFFFFFFu);
      cb.set_flush_mode(false);
    }
  }

  const uint32_t mode_end = LoadU32(base, desc + 16u);
  const int32_t flag = static_cast<int32_t>(LoadU32(base, frame + 1036u));
  if ((mode_end == 1u || mode_end == 2u) && flag != 0) cb.post_normals(arg_r3, LoadU32(base, desc + 12u));
  cb.unlock_vbs(frame + 144u, handle);
  return 0;
}

}  // namespace doa4::worker_native
