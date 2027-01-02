// Native versions of the hot cloth-collision functions (0.4.28): the bit-exact core, no SDK types.
//
// What makes the recompiled versions slow is not their arithmetic. They copy a collider matrix to the guest stack as eight
// 8-byte stores and read it back as four 16-byte loads (a store-forwarding stall each time, three times a call), do the same
// with every splatted scalar, and switch MXCSR between the scalar and the vector part. These versions keep every float
// operation, in the same order and the same precision, and take the values from registers instead.
//
// Rules, each one checked by tests/host/cloth_fast_host_test.cpp against the recompiled text and by DOA4_NATIVE_CLOTH_VERIFY=1:
//  - Every store of the original is made, the dead ones on the guest stack included, so guest memory is equal byte for byte.
//  - The caller has set the flush mode of the guest's vector unit (ctx.fpscr.SetFlushMode(ctx.vscr.nj)). The original does its
//    scalar steps with flushing off. Scalars are computed in double here as there, so the modes differ only where a result is
//    rounded to a denormal float; Round() reports that.
//  - Whenever bits could depend on something else (a denormal scalar, an input that is not finite: which of two NaNs x86
//    keeps depends on the operand order the compiler picked), the function returns kRunOriginal. Nothing the original reads has
//    been changed by then, so the caller runs the original from the start.
//
// The simde_mm_* names must be declared before this header (the game: simde; the host test: a shim onto the intrinsics).
// Vectors are held as the recompiler holds them: guest x in lane 3, y in lane 2, z in lane 1, w in lane 0.
#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>

#if defined(__FAST_MATH__)
#error "doa4_cloth_native.h must not be compiled with fast-math"
#endif

#if defined(REX_PHYSICAL_OFFSET_IN_CODE) && REX_PHYSICAL_OFFSET_IN_CODE
#define DOA4_CLOTH_PHYS_OFFSET(a) ((a) >= 0xE0000000u ? 0x1000u : 0u)
#else
#define DOA4_CLOTH_PHYS_OFFSET(a) 0u
#endif

namespace doa4::cloth_native {

using Vec = simde__m128;
using VecI = simde__m128i;

// A return value no guest function gives (they return 0 or 1).
inline constexpr int kRunOriginal = -1;

// Native cloth implements two-rounding kFast vector math, so bypass it whenever exact Xbox 360 FPU mode is active.
constexpr bool ShouldUseNative(uint32_t mask, uint32_t bit, bool exact_fpu) noexcept {
  return !exact_fpu && ((mask >> bit) & 1u) != 0u;
}

// Guest constants, read from the image as the original does.
inline constexpr uint32_t kAddrOne = 0x8204FE70u;       // 1.0f
inline constexpr uint32_t kAddrZero = 0x8217D2C4u;      // 0.0f
inline constexpr uint32_t kAddrMinusOne = 0x821B7284u;  // -1.0f
inline constexpr uint32_t kAddrSkin = 0x821F3188u;      // the small step back from a surface

// ---- guest memory ----
inline uint8_t* At(uint8_t* base, uint32_t a) { return base + a + DOA4_CLOTH_PHYS_OFFSET(a); }

inline uint32_t LoadU32(uint8_t* base, uint32_t a) {
  uint32_t v;
  std::memcpy(&v, At(base, a), 4);
  return __builtin_bswap32(v);
}
inline float LoadF32(uint8_t* base, uint32_t a) {
  const uint32_t v = LoadU32(base, a);
  float f;
  std::memcpy(&f, &v, 4);
  return f;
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
// lvx / stvx: the address is rounded down to 16.
inline Vec LoadVec(uint8_t* base, uint32_t a) {
  return simde_mm_castsi128_ps(ReverseBytes(simde_mm_loadu_si128(reinterpret_cast<const VecI*>(At(base, a & ~15u)))));
}
inline void StoreVec(uint8_t* base, uint32_t a, Vec v) {
  simde_mm_storeu_si128(reinterpret_cast<VecI*>(At(base, a & ~15u)), ReverseBytes(simde_mm_castps_si128(v)));
}

// ---- vector operations, each the recompiler's translation of the guest instruction ----
inline Vec Add(Vec a, Vec b) { return simde_mm_add_ps(a, b); }
inline Vec Sub(Vec a, Vec b) { return simde_mm_sub_ps(a, b); }
inline Vec Mul(Vec a, Vec b) { return simde_mm_mul_ps(a, b); }
inline Vec Min(Vec a, Vec b) { return simde_mm_min_ps(a, b); }
inline Vec Max(Vec a, Vec b) { return simde_mm_max_ps(a, b); }
inline Vec And(Vec a, Vec b) { return simde_mm_and_ps(a, b); }
inline Vec Or(Vec a, Vec b) { return simde_mm_or_ps(a, b); }
inline Vec Gt(Vec a, Vec b) { return simde_mm_cmpgt_ps(a, b); }
inline Vec Eq(Vec a, Vec b) { return simde_mm_cmpeq_ps(a, b); }
inline Vec Zero() { return simde_mm_setzero_ps(); }
inline Vec One() { return simde_mm_set1_ps(1.0f); }
inline Vec SignBits() { return simde_mm_castsi128_ps(simde_mm_set1_epi32(INT32_MIN)); }
inline Vec Neg(Vec a) { return simde_mm_xor_ps(a, SignBits()); }
inline Vec MulAdd(Vec a, Vec b, Vec c) { return Add(Mul(a, b), c); }          // vmaddfp: two roundings
inline Vec NegMulSub(Vec a, Vec b, Vec c) { return Neg(Sub(Mul(a, b), c)); }  // vnmsubfp: two roundings
// vsel: the bits of b where mask is set, else the bits of a.
inline Vec Select(Vec a, Vec b, Vec mask) { return Or(simde_mm_andnot_ps(mask, a), And(mask, b)); }
inline Vec SplatX(Vec v) { return simde_mm_shuffle_ps(v, v, 0xFF); }
inline Vec SplatY(Vec v) { return simde_mm_shuffle_ps(v, v, 0xAA); }
inline Vec SplatZ(Vec v) { return simde_mm_shuffle_ps(v, v, 0x55); }
inline Vec Yzx(Vec v) {  // vpermwi128 99
  return simde_mm_castsi128_ps(simde_mm_shuffle_epi32(simde_mm_castps_si128(v), 0x9C));
}
inline Vec Zxy(Vec v) {  // vpermwi128 135
  return simde_mm_castsi128_ps(simde_mm_shuffle_epi32(simde_mm_castps_si128(v), 0x78));
}
// vmsum3fp128: the dot product of x, y, z in all four lanes, any NaN made 0xFFC00000 (src/rx12_dot_product.h).
inline Vec Dot3(Vec a, Vec b) {
  const Vec r = simde_mm_dp_ps(a, b, 0xEF);
  return simde_mm_blendv_ps(r, simde_mm_castsi128_ps(simde_mm_set1_epi32(static_cast<int>(0xFFC00000u))),
                            simde_mm_cmpunord_ps(r, r));
}

inline constexpr int kLaneX = 8, kLaneY = 4, kLaneZ = 2, kLaneW = 1;
inline constexpr int kXyz = kLaneX | kLaneY | kLaneZ;
inline int Lanes(Vec mask) { return simde_mm_movemask_ps(mask); }
inline float GetX(Vec v) { return simde_mm_cvtss_f32(SplatX(v)); }
inline float GetY(Vec v) { return simde_mm_cvtss_f32(SplatY(v)); }
inline Vec ClearY(Vec v) { return simde_mm_insert_ps(v, v, 0x04); }  // y = +0

// The game's reciprocal: the estimate 1/x and two Newton steps; the estimate itself where the steps gave a NaN.
inline Vec Reciprocal(Vec x) {
  const Vec one = One();
  const Vec est = simde_mm_div_ps(one, x);
  const Vec first = MulAdd(est, NegMulSub(x, est, one), est);
  const Vec second = MulAdd(first, NegMulSub(x, first, one), first);
  return Select(est, second, Eq(first, first));
}
// v * (1/sqrt(len2)) with one Newton step, for len2 > 0 (the original's answer for 0 is never reached).
inline Vec Normalize(Vec v, Vec len2) {
  const Vec half = simde_mm_set1_ps(0.5f);
  const Vec est = simde_mm_div_ps(One(), simde_mm_sqrt_ps(len2));
  const Vec root = MulAdd(est, NegMulSub(Mul(len2, half), Mul(est, est), half), est);
  return Mul(v, root);
}

struct Matrix {
  Vec row[4];
};
inline Matrix LoadMatrix(uint8_t* base, uint32_t a) {
  Matrix m;
  for (int i = 0; i < 4; ++i)
    m.row[i] = simde_mm_castsi128_ps(
        ReverseBytes(simde_mm_loadu_si128(reinterpret_cast<const VecI*>(At(base, a) + 16 * i))));
  return m;
}
// The original's copy of the matrix on its stack (64 bytes, no swap).
inline void CopyMatrix(uint8_t* base, uint32_t to, uint32_t from) { std::memmove(At(base, to), At(base, from), 64); }
inline Vec Transform(const Matrix& m, Vec p) {
  Vec r = MulAdd(m.row[2], SplatZ(p), m.row[3]);
  r = MulAdd(SplatY(p), m.row[1], r);
  return MulAdd(SplatX(p), m.row[0], r);
}

// True when all four lanes of a and of b are finite.
inline bool Finite(Vec a, Vec b) {
  const Vec zero = Zero();
  return Lanes(And(Eq(Sub(a, a), zero), Eq(Sub(b, b), zero))) == 15;
}

// Rounds a scalar result to float (frsp after a double operation). Sets *denormal when the float would be a denormal, which
// the flush mode of this code makes 0 and the original keeps.
inline float Round(double d, bool* denormal) {
  if (std::fabs(d) < 0x1p-126 && d != 0.0) [[unlikely]] *denormal = true;
  return static_cast<float>(d);
}

// Where the line p + t * d enters the unit sphere (or the unit circle of the cylinder): the root t of
// dd * t^2 + 2 * pd * t + (pp - 1) with the minus sign. Returns false when there is none in [0, 1).
inline bool EnterUnit(float pp, float pd, float dd, float one, float zero, float* t, bool* denormal) {
  const float c = Round(double(pp) - double(one), denormal);
  const float ac = Round(double(c) * double(dd), denormal);
  // The original's fused b * b - ac: b * b is exact in double, so the two roundings are one.
  const float disc = Round(double(pd) * double(pd) - double(ac), denormal);
  if (disc < zero) return false;
  const float root = Round(std::sqrt(double(disc)), denormal);
  const float top = Round(double(-root) - double(pd), denormal);
  *t = Round(double(top) / double(dd), denormal);
  return *t >= zero && !(*t >= one);
}

// ---- 0x82361E58 cloth_ColliderUnitCylinderHitTest ----
// The collider `obj` holds world-from-local at +0 and local-from-world at +0x40. `from` and `to` are world positions; the hit
// position goes to `out`. Returns 0 or 1, or kRunOriginal. r1 is the caller's stack pointer.
inline int ColliderUnitCylinderHit(uint8_t* base, uint32_t r1, uint32_t obj, uint32_t out, Vec from, Vec to) {
  if (r1 & 15u) return kRunOriginal;
  const float one = LoadF32(base, kAddrOne), zero = LoadF32(base, kAddrZero);
  const Vec one4 = simde_mm_set1_ps(one);
  bool denormal = false;

  StoreVec(base, out, to);
  const Matrix local = LoadMatrix(base, obj + 64);
  Vec p = Transform(local, from);
  Vec q = Transform(local, to);
  if (!Finite(p, q)) return kRunOriginal;
  CopyMatrix(base, r1 - 64, obj + 64);
  StoreVec(base, r1 - 80, p);
  StoreF32(base, r1 - 112, one);

  // Both ends beyond the same side of the box in x or y.
  const Vec above = Gt(Min(p, q), one4);
  StoreVec(base, r1 - 96, above);
  if (Lanes(above) & (kLaneX | kLaneY)) return 0;
  const Vec below = Gt(Neg(Max(p, q)), one4);
  StoreVec(base, r1 - 96, below);
  if (Lanes(below) & (kLaneX | kLaneY)) return 0;

  float py = GetY(p), qy = GetY(q);
  StoreF32(base, r1 - 76, zero);
  if (std::fabs(py) < one) {
    const Vec flat = ClearY(p);
    const Vec len2 = Dot3(flat, flat);
    StoreVec(base, r1 - 80, len2);
    if (GetX(len2) < one) return 0;
  }

  // Clip the segment to y <= 1, then to y >= -1.
  StoreVec(base, r1 - 96, p);
  StoreVec(base, r1 - 80, q);
  const double one_d = one;
  if (Round(double(Round(double(qy) - one_d, &denormal)) * double(Round(double(py) - one_d, &denormal)), &denormal) < zero) {
    const float num = Round(one_d - double(py), &denormal);
    const float den = Round(double(qy) - double(py), &denormal);
    const float t = Round(double(num) / double(den), &denormal);
    StoreF32(base, r1 - 112, t);
    const Vec cut = Add(Mul(Sub(q, p), simde_mm_set1_ps(t)), p);
    if (!(py >= one)) {
      q = cut;
      StoreVec(base, r1 - 80, q);
      qy = GetY(q);
    } else {
      p = cut;
      StoreVec(base, r1 - 96, p);
      py = GetY(p);
    }
  }
  if (Round(double(Round(double(qy) + one_d, &denormal)) * double(Round(double(py) + one_d, &denormal)), &denormal) < zero) {
    const float minus_one = LoadF32(base, kAddrMinusOne);
    const float den = Round(double(qy) - double(py), &denormal);
    const float num = Round(double(minus_one) - double(py), &denormal);
    const float t = Round(double(num) / double(den), &denormal);
    StoreF32(base, r1 - 112, t);
    const Vec cut = Add(Mul(Sub(q, p), simde_mm_set1_ps(t)), p);
    if (!(py <= minus_one)) {
      q = cut;
    } else {
      p = cut;
    }
  }
  if (denormal) return kRunOriginal;

  const Vec d = Sub(q, p);
  const Vec p_flat = ClearY(p), d_flat = ClearY(d);
  const Vec pp = Dot3(p_flat, p_flat);
  StoreVec(base, r1 - 80, d_flat);
  StoreVec(base, r1 - 96, pp);
  Vec hit = p;
  if (!(GetX(pp) <= one)) {
    const Vec pd = Dot3(d_flat, p_flat);
    const Vec dd = Dot3(d_flat, d_flat);
    StoreVec(base, r1 - 80, pd);
    StoreVec(base, r1 - 96, dd);
    float t;
    const bool enters = EnterUnit(GetX(pp), GetX(pd), GetX(dd), one, zero, &t, &denormal);
    if (denormal) return kRunOriginal;
    if (!enters) return 0;
    const float step = Round(double(t) - double(LoadF32(base, kAddrSkin)), &denormal);
    if (denormal) return kRunOriginal;
    StoreF32(base, r1 - 112, step);
    hit = Add(Mul(d, simde_mm_set1_ps(step)), p);
  }
  const Matrix world = LoadMatrix(base, obj);
  CopyMatrix(base, r1 - 64, obj);
  StoreVec(base, out, Transform(world, hit));
  return 1;
}

// ---- 0x82366CC0 cloth_ColliderUnitSphereSweepHit ----
// As above for the ellipsoid: the matrices are at *(collider + 0x50).
inline int ColliderUnitSphereSweep(uint8_t* base, uint32_t r1, uint32_t collider, uint32_t out, Vec from, Vec to) {
  if (r1 & 15u) return kRunOriginal;
  const float one = LoadF32(base, kAddrOne), zero = LoadF32(base, kAddrZero);
  const Vec one4 = simde_mm_set1_ps(one);
  const Vec minus_one4 = simde_mm_set1_ps(LoadF32(base, kAddrMinusOne));
  bool denormal = false;

  StoreVec(base, out, to);
  const uint32_t obj = LoadU32(base, collider + 80);
  const Matrix local = LoadMatrix(base, obj + 64);
  const Vec p = Transform(local, from);
  const Vec q = Transform(local, to);
  if (!Finite(p, q)) return kRunOriginal;
  CopyMatrix(base, r1 - 64, obj + 64);
  StoreVec(base, r1 - 96, p);
  StoreVec(base, r1 - 80, q);

  const Vec over = And(simde_mm_cmpge_ps(p, one4), simde_mm_cmpge_ps(q, one4));
  const Vec under = And(simde_mm_cmple_ps(p, minus_one4), simde_mm_cmple_ps(q, minus_one4));
  if (Lanes(Or(over, under)) & kXyz) return 0;
  if ((Lanes(Eq(q, p)) & kXyz) == kXyz) return 0;  // no movement

  const Vec d = Sub(q, p);
  const Vec pp = Dot3(p, p);
  StoreVec(base, r1 - 80, pp);
  if (!(GetX(pp) > one)) return 0;
  const Vec dd = Dot3(d, d);
  const Vec pd = Dot3(d, p);
  StoreVec(base, r1 - 96, dd);
  StoreVec(base, r1 - 80, pd);
  float t;
  const bool enters = EnterUnit(GetX(pp), GetX(pd), GetX(dd), one, zero, &t, &denormal);
  if (denormal) return kRunOriginal;
  if (!enters) return 0;
  const float step = Round(double(t) - double(LoadF32(base, kAddrSkin)), &denormal);
  if (denormal) return kRunOriginal;
  StoreF32(base, r1 - 112, step);
  const Vec hit = Add(Mul(d, simde_mm_set1_ps(step)), p);
  const Matrix world = LoadMatrix(base, obj);
  CopyMatrix(base, r1 - 64, obj);
  StoreVec(base, out, Transform(world, hit));
  return 1;
}

// ---- triangle against the unit sphere / unit circle ----
// One edge, from `a` along `d`: 1 / |d|^2, a mask of |d|^2 == 0, and the point a + t * d of its line nearest to the origin.
struct Edge {
  Vec a, d, inverse, degenerate, t, nearest;
};
inline Edge MakeEdge(Vec a, Vec b) {
  Edge e;
  e.a = a;
  e.d = Sub(b, a);
  const Vec dd = Dot3(e.d, e.d);
  e.degenerate = Eq(dd, Zero());
  e.inverse = Reciprocal(dd);
  e.t = Mul(Neg(Dot3(a, e.d)), e.inverse);
  e.nearest = MulAdd(e.d, e.t, a);
  return e;
}
// All ones in x where the edge comes within `limit` (squared) of the origin; `ends` says it for its two end points.
inline Vec EdgeHits(const Edge& e, Vec ends, Vec limit) {
  const Vec inside = Gt(limit, Dot3(e.nearest, e.nearest));
  const Vec on_edge = Eq(e.t, Min(One(), Max(Zero(), e.t)));
  return Select(Select(ends, inside, on_edge), ends, e.degenerate);
}

// ---- 0x82364700 cloth_TriangleEllipsoidOverlapTest ----
// The triangle's vertex positions are at *(tri + 36 / 40 / 44).
inline int TriangleEllipsoidOverlap(uint8_t* base, uint32_t r1, uint32_t collider, uint32_t tri) {
  if (r1 & 15u) return kRunOriginal;
  const float one = LoadF32(base, kAddrOne), zero = LoadF32(base, kAddrZero);
  const Vec one4 = simde_mm_set1_ps(one);
  const uint32_t obj = LoadU32(base, collider + 80);
  const Matrix local = LoadMatrix(base, obj + 64);
  const Vec a = Transform(local, LoadVec(base, LoadU32(base, tri + 36)));
  const Vec b = Transform(local, LoadVec(base, LoadU32(base, tri + 40)));
  const Vec c = Transform(local, LoadVec(base, LoadU32(base, tri + 44)));
  if (!Finite(a, b) || !Finite(c, c)) return kRunOriginal;
  CopyMatrix(base, r1 - 64, obj + 64);
  StoreF32(base, r1 - 96, one);

  const Vec above = Gt(Min(Min(a, b), c), one4);
  StoreVec(base, r1 - 80, above);
  if (Lanes(above) & kXyz) return 0;
  const Vec below = Gt(Neg(Max(Max(a, b), c)), one4);
  StoreVec(base, r1 - 80, below);
  if (Lanes(below) & kXyz) return 0;

  const Vec limit = Mul(one4, one4);
  const Vec a_in = Gt(limit, Dot3(a, a)), b_in = Gt(limit, Dot3(b, b));
  const Edge ab = MakeEdge(a, b);
  Vec hit = EdgeHits(ab, Or(a_in, b_in), limit);
  StoreVec(base, r1 - 80, hit);
  if (Lanes(hit) & kLaneX) return 1;
  const Vec c_in = Gt(limit, Dot3(c, c));
  const Edge bc = MakeEdge(b, c);
  hit = EdgeHits(bc, Or(b_in, c_in), limit);
  StoreVec(base, r1 - 80, hit);
  if (Lanes(hit) & kLaneX) return 1;
  const Edge ca = MakeEdge(c, a);
  hit = EdgeHits(ca, Or(c_in, a_in), limit);
  StoreVec(base, r1 - 80, hit);
  if (Lanes(hit) & kLaneX) return 1;

  // The plane of the triangle, its distance from the origin, and whether the nearest point is inside all three edges.
  const Vec ba = Sub(a, b);
  const Vec cross = NegMulSub(Zxy(ba), Yzx(bc.d), Mul(Yzx(ba), Zxy(bc.d)));
  const Vec cross2 = Dot3(cross, cross);
  StoreVec(base, r1 - 80, cross2);
  if (GetX(cross2) <= zero) return 0;
  const Vec normal = Normalize(cross, cross2);
  const Vec along = Dot3(normal, b);
  StoreVec(base, r1 - 80, along);
  const float distance = -GetX(along);
  if (std::fabs(distance) > one) return 0;
  StoreF32(base, r1 - 96, distance);
  const Vec foot = Mul(normal, simde_mm_set1_ps(distance));
  const Edge* const edges[3] = {&bc, &ca, &ab};
  const Vec opposite[3] = {a, b, c};
  for (int i = 0; i < 3; ++i) {
    const Edge& e = *edges[i];
    const Vec t = Mul(Neg(Dot3(Sub(e.a, foot), e.d)), e.inverse);
    const Vec nearest = MulAdd(e.d, t, e.a);
    const Vec inside =
        simde_mm_andnot_ps(e.degenerate, Gt(Dot3(Sub(foot, nearest), Sub(opposite[i], nearest)), Zero()));
    StoreVec(base, r1 - 80, inside);
    if (!(Lanes(inside) & kLaneX)) return 0;
  }
  return 1;
}

// ---- 0x8235D4A0 cloth_TriangleCylinderOverlapTest ----
// Where the edge from `in` to `out` meets the plane y = plane.
inline Vec CutAtY(Vec in, Vec out, Vec plane) {
  const Vec in_y = SplatY(in);
  return Add(Mul(Mul(Sub(out, in), Sub(plane, in_y)), Reciprocal(Sub(SplatY(out), in_y))), in);
}
inline void StoreMaskPair(uint8_t* base, uint32_t a) {  // the vector (0, 0, -1, -1)
  simde_mm_storeu_si128(reinterpret_cast<VecI*>(At(base, a)), simde_mm_set_epi32(-1, -1, 0, 0));
}

inline int TriangleCylinderOverlap(uint8_t* base, uint32_t r1, uint32_t obj, uint32_t tri, uint64_t r30, uint64_t r31) {
  if (r1 & 15u) return kRunOriginal;
  const Matrix local = LoadMatrix(base, obj + 64);
  const Vec a = Transform(local, LoadVec(base, LoadU32(base, tri + 36)));
  const Vec b = Transform(local, LoadVec(base, LoadU32(base, tri + 40)));
  const Vec c = Transform(local, LoadVec(base, LoadU32(base, tri + 44)));
  if (!Finite(a, b) || !Finite(c, c)) return kRunOriginal;

  const uint32_t frame = r1 - 1120;
  StoreU64(base, r1 - 16, r30);
  StoreU64(base, r1 - 8, r31);
  StoreU32(base, frame, r1);
  StoreU32(base, frame + 128, 0);
  CopyMatrix(base, frame + 32, obj + 64);
  const float one = LoadF32(base, kAddrOne);
  const Vec one4 = simde_mm_set1_ps(one);
  StoreF32(base, frame + 268, one);

  const Vec above = Gt(Min(Min(a, b), c), one4);
  StoreVec(base, frame + 96, above);
  if (Lanes(above) & kXyz) return 0;
  const Vec below = Gt(Neg(Max(Max(a, b), c)), one4);
  StoreVec(base, frame + 96, below);
  if (Lanes(below) & kXyz) return 0;

  // The polygon after clipping: up to 1 + 2 + 2 * 3 triangles of 64 bytes (three vertices and a word that is 1 while the
  // triangle counts), in the original's array on the guest stack.
  constexpr int kMaxTriangles = 9;
  struct Triangle {
    Vec v[3];
    bool live;
  };
  Triangle list[kMaxTriangles];
  int count = 0;
  const uint32_t tris = frame + 592;
  const auto push = [&](Vec v0, Vec v1, Vec v2) {
    const uint32_t at = tris + 64u * uint32_t(count);
    StoreVec(base, at, v0);
    StoreVec(base, at + 16, v1);
    StoreVec(base, at + 32, v2);
    StoreU32(base, at + 48, 1);
    list[count++] = {{v0, v1, v2}, true};
  };
  // Cuts triangle i at y = plane: `inside` and `outside` are where the original lists its vertices.
  const auto clip = [&](int i, Vec plane, int keep, uint32_t inside, uint32_t outside) {
    Triangle& t = list[i];
    Vec in[3], out[3];
    int in_n = 0, out_n = 0;
    for (int k = 0; k < 3; ++k) {
      if (keep >> k & 1) {
        StoreVec(base, inside + 16u * uint32_t(in_n), t.v[k]);
        in[in_n++] = t.v[k];
      } else {
        StoreVec(base, outside + 16u * uint32_t(out_n), t.v[k]);
        out[out_n++] = t.v[k];
      }
    }
    if (in_n == 2) {
      t.live = false;
      StoreU32(base, tris + 64u * uint32_t(i) + 48, 0);
      const Vec cut0 = CutAtY(in[0], out[0], plane);
      const Vec cut1 = CutAtY(in[1], out[0], plane);
      push(in[0], cut0, cut1);
      push(in[0], in[1], cut1);
    } else if (in_n == 1) {
      t.live = false;
      StoreU32(base, tris + 64u * uint32_t(i) + 48, 0);
      const Vec cut0 = CutAtY(in[0], out[0], plane);
      const Vec cut1 = CutAtY(in[0], out[1], plane);
      push(in[0], cut0, cut1);
    }
  };
  // Bit k is set when the y of vertex k passes the test.
  const auto y_bits = [](const Triangle& t, Vec plane, bool below_plane) {
    int bits = 0;
    for (int k = 0; k < 3; ++k) {
      const Vec m = below_plane ? simde_mm_cmple_ps(t.v[k], plane) : simde_mm_cmpge_ps(t.v[k], plane);
      bits |= ((Lanes(m) & kLaneY) != 0) << k;
    }
    return bits;
  };

  StoreU32(base, frame + 264, 0);
  StoreU32(base, frame + 16, tris);
  StoreF32(base, frame + 280, one);
  push(a, b, c);
  clip(0, one4, y_bits(list[0], one4, true), frame + 144, frame + 288);

  const int after_top = count;
  const float minus_one = LoadF32(base, kAddrMinusOne);
  const Vec minus_one4 = simde_mm_set1_ps(minus_one);
  for (int i = 0; i < after_top; ++i) {
    StoreF32(base, frame + 272, minus_one);
    if (list[i].live)
      clip(i, minus_one4, y_bits(list[i], minus_one4, false), frame + 192, frame + 32);
  }

  // The byte tables of the original's permutes; the second loop writes over all of frame + 112 again.
  for (uint32_t k = 0; k < 8; ++k) StoreU32(base, frame + 432 + 4 * k, 0x00010203u + 0x04040404u * k);
  StoreU32(base, frame + 112, 0x00010203u);
  StoreU32(base, frame + 116, 0x08090A0Bu);
  StoreU32(base, frame + 120, 0x04050607u);
  StoreU32(base, frame + 124, 0x0C0D0E0Fu);

  // Each triangle seen along the axis: (x, z, 0, 0) against the unit circle.
  const VecI flatten = simde_mm_set_epi8(15, 14, 13, 12, 7, 6, 5, 4, -1, -1, -1, -1, -1, -1, -1, -1);
  const auto flat = [&](Vec v) { return simde_mm_castsi128_ps(simde_mm_shuffle_epi8(simde_mm_castps_si128(v), flatten)); };
  for (int i = 0; i < count; ++i) {
    if (!list[i].live) continue;
    const Vec fa = flat(list[i].v[0]), fb = flat(list[i].v[1]), fc = flat(list[i].v[2]);
    StoreMaskPair(base, frame + 112);
    StoreU32(base, frame + 512, 0);
    StoreF32(base, frame + 260, one);
    StoreU32(base, frame + 516, 0xFFFFFFFFu);
    const Vec a_in = Gt(one4, Dot3(fa, fa)), b_in = Gt(one4, Dot3(fb, fb));
    const Edge ab = MakeEdge(fa, fb);
    Vec hit = EdgeHits(ab, Or(a_in, b_in), one4);
    StoreVec(base, frame + 496, hit);
    if (Lanes(hit) & kLaneX) return 1;

    StoreMaskPair(base, frame + 336);
    StoreF32(base, frame + 256, one);
    StoreU32(base, frame + 528, 0);
    StoreU32(base, frame + 532, 0xFFFFFFFFu);
    const Vec c_in = Gt(one4, Dot3(fc, fc));
    const Edge bc = MakeEdge(fb, fc);
    hit = EdgeHits(bc, Or(b_in, c_in), one4);
    StoreVec(base, frame + 464, hit);
    if (Lanes(hit) & kLaneX) return 1;

    StoreMaskPair(base, frame + 384);
    StoreF32(base, frame + 276, one);
    StoreU32(base, frame + 560, 0);
    StoreU32(base, frame + 564, 0xFFFFFFFFu);
    const Edge ca = MakeEdge(fc, fa);
    hit = EdgeHits(ca, Or(c_in, a_in), one4);
    StoreVec(base, frame + 576, hit);
    if (Lanes(hit) & kLaneX) return 1;

    // No edge touches the circle: the axis is inside the triangle when it is on the inner side of all three edges.
    struct Side {
      const Edge* edge;
      Vec opposite;
      uint32_t mask, pair, result;
    };
    const Side sides[3] = {{&bc, fa, 352, 520, 416}, {&ca, fb, 368, 480, 544}, {&ab, fc, 400, 96, 240}};
    bool inside = true;
    for (const Side& s : sides) {
      StoreMaskPair(base, frame + s.mask);
      StoreU32(base, frame + s.pair, 0);
      StoreU32(base, frame + s.pair + 4, 0xFFFFFFFFu);
      const Vec near = s.edge->nearest;
      const Vec in = simde_mm_andnot_ps(s.edge->degenerate, Gt(Dot3(Neg(near), Sub(s.opposite, near)), Zero()));
      StoreVec(base, frame + s.result, in);
      if (!(Lanes(in) & kLaneX)) {
        inside = false;
        break;
      }
    }
    if (inside) return 1;
  }
  return 0;
}

// ---- 0x82358698 cloth_CollideParticlesWithColliders ----
// Moves every particle (128 bytes: position +0, velocity +0x10, fixed mask +0x40, "moved by a collider" +0x6C, collider group
// bits +0x70) by its velocity, against each collider of the list at *(cloth + 56). The other guest functions it needs are
// called through `call(function, r3, r4, v1, v2)`, which runs them with r1 = r1 - kParticlesFrame and the flush mode set
// again when they return, and gives back r3.
// A particle that is not finite sends the whole call to the original. A collider that is not (the loop cannot go back by
// then) can only change which NaN a lane that is NaN anyway holds.
inline constexpr uint32_t kParticlesFrame = 1168;
inline constexpr uint32_t kAddrClampLow = 0x822BC5A8u, kAddrClampHigh = 0x822BC5C8u;  // doubles 0 and 1

// The registers the original saves on its stack.
struct SavedRegisters {
  uint64_t r25_r31[7], f30, f31;
  uint32_t lr;
};

inline Vec NormalizeOrZero(Vec v) {
  const Vec len2 = Dot3(v, v);
  return Select(Normalize(v, len2), len2, Eq(len2, Zero()));
}

// Where the original keeps the parts of one surface normal in its frame.
struct NormalSlots {
  uint32_t type1, type8, type9, local, world;
};

// The outward normal of collider `c` at `point`; 0 for a type that has none.
template <class Call>
inline Vec SurfaceNormal(uint8_t* base, uint32_t frame, uint32_t c, uint32_t type, Vec point, const NormalSlots& slots, Call& call) {
  switch (type) {
    case 1: return LoadVec(base, (uint32_t)call(0x82366FA0u, frame + slots.type1, c, point, point));
    case 8: return LoadVec(base, (uint32_t)call(0x82367228u, frame + slots.type8, c, point, point));
    case 9: return LoadVec(base, (uint32_t)call(0x82367228u, frame + slots.type9, c, point, point));
    case 2: return NormalizeOrZero(Neg(Sub(point, LoadVec(base, LoadU32(base, c + 64)))));
    case 3: return Neg(LoadVec(base, LoadU32(base, c + 80) + 16));
    case 4:
    case 5:
    case 6: {
      const uint32_t obj = LoadU32(base, c + 80);
      const Vec local = Neg(Transform(LoadMatrix(base, obj + 64), point));
      CopyMatrix(base, frame + slots.local, obj + 64);
      CopyMatrix(base, frame + slots.world, obj);
      const Matrix world = LoadMatrix(base, obj);
      const Vec turned = MulAdd(SplatY(local), world.row[1], Mul(SplatZ(local), world.row[2]));
      return NormalizeOrZero(MulAdd(SplatX(local), world.row[0], turned));
    }
    default: return Zero();
  }
}

// Runs the hit test for the collider's type. Returns -1 for a type that has none.
template <class Call>
inline int HitCollider(uint8_t* base, uint32_t c, uint32_t type, uint32_t out, Vec from, Vec to, Call& call) {
  switch (type) {
    case 4: return call(0x82366CC0u, c, out, from, to);
    case 8:
    case 9: return call(0x82361E58u, LoadU32(base, c + 112), out, from, to);
    case 2: return call(0x82366908u, c, out, from, to);
    case 1: return call(0x82361E58u, LoadU32(base, c + 96), out, from, to);
    case 3: return call(0x82366AE0u, c, out, from, to);
    default: return -1;
  }
}

// Returns 0, or kRunOriginal before anything is written.
template <class Call>
inline int CollideParticles(uint8_t* base, uint32_t r1, uint32_t cloth, const SavedRegisters& saved, Call&& call) {
  if (r1 & 15u) return kRunOriginal;
  const uint32_t count = LoadU32(base, LoadU32(base, cloth + 36) + 36);
  const uint32_t particles = LoadU32(base, cloth + 40);
  for (uint32_t i = 0; i < count; ++i)
    if (!Finite(LoadVec(base, particles + 128 * i), LoadVec(base, particles + 128 * i + 16))) return kRunOriginal;

  const uint32_t frame = r1 - kParticlesFrame;
  for (uint32_t i = 0; i < 7; ++i) StoreU64(base, r1 - 64 + 8 * i, saved.r25_r31[i]);
  StoreU32(base, r1 - 8, saved.lr);
  StoreU64(base, r1 - 80, saved.f30);
  StoreU64(base, r1 - 72, saved.f31);
  StoreU32(base, frame, r1);

  const uint32_t settings = LoadU32(base, cloth + 32);
  if (LoadU32(base, cloth + 56) == 0 || (LoadU32(base, settings + 60) & 4u)) {  // no colliders: position += velocity
    for (uint32_t i = 0; i < count; ++i) {
      const uint32_t p = particles + 128 * i;
      const Vec position = LoadVec(base, p);
      StoreVec(base, p, Select(Add(position, LoadVec(base, p + 16)), position, LoadVec(base, p + 64)));
    }
    return 0;
  }

  // 1 - friction, held to [0, 1]. Neither step can give a denormal.
  const double one = LoadF32(base, kAddrOne);
  double keep = static_cast<float>(one - double(LoadF32(base, settings + 96)));
  double low, high;
  const uint64_t low_bits = (uint64_t(LoadU32(base, kAddrClampLow)) << 32) | LoadU32(base, kAddrClampLow + 4);
  const uint64_t high_bits = (uint64_t(LoadU32(base, kAddrClampHigh)) << 32) | LoadU32(base, kAddrClampHigh + 4);
  std::memcpy(&low, &low_bits, 8);
  std::memcpy(&high, &high_bits, 8);
  keep = keep >= 0.0 ? keep : low;
  keep = double(static_cast<float>(keep - one)) >= 0.0 ? high : keep;
  const float keep_f = static_cast<float>(keep);
  const Vec keep4 = simde_mm_set1_ps(keep_f);
  const float zero = LoadF32(base, kAddrZero);

  for (uint32_t i = 0; i < count; ++i) {
    const uint32_t p = particles + 128 * i;
    StoreU32(base, p + 108, 0);
    const Vec start = LoadVec(base, p);
    const Vec target = Add(start, LoadVec(base, p + 16));
    const uint32_t groups = LoadU32(base, p + 112);
    Vec best = target;

    uint32_t next;
    for (uint32_t c = LoadU32(base, cloth + 56); c != 0; c = next) {
      const uint32_t type = LoadU32(base, c), group = LoadU32(base, c + 28);
      const uint32_t group_bit = group & 0x20u ? 0u : 1u << (group & 0x1Fu);
      next = LoadU32(base, c + 8);

      // Where the collider's own movement this frame carries the particle's start.
      Vec from = start;
      uint32_t carry = 0, slot = 0;
      switch (type) {
        case 4: carry = LoadU32(base, c + 80), slot = 432; break;
        case 8: carry = LoadU32(base, c + 112), slot = 560; break;
        case 1: carry = LoadU32(base, c + 96), slot = 304; break;
        case 9: carry = LoadU32(base, c + 112), slot = 368; break;
        case 3: carry = LoadU32(base, c + 80), slot = 496; break;
        case 2: {
          const uint32_t sphere = LoadU32(base, c + 64);
          from = Sub(Add(from, LoadVec(base, sphere)), LoadVec(base, sphere + 16));
          break;
        }
        default: break;
      }
      if (slot) {
        from = Transform(LoadMatrix(base, carry + 256), from);
        CopyMatrix(base, frame + slot, carry + 256);
      }

      if (LoadU32(base, c + 20) != 0) {  // a bound: a hit goes on to its members (+8), a miss skips them (+24)
        bool hit = false;
        switch (type) {
          case 4: hit = call(0x82364CC0u, c, 0u, from, target) != 0; break;
          case 8:
          case 9: hit = call(0x8235E2E8u, LoadU32(base, c + 112), 0u, from, target) != 0; break;
          case 1: hit = call(0x8235E2E8u, LoadU32(base, c + 96), 0u, from, target) != 0; break;
          case 2: {
            const uint32_t sphere = LoadU32(base, c + 64);
            const Vec centre = LoadVec(base, sphere);
            const Edge path = MakeEdge(from, target);
            const Vec t = Min(One(), Max(Zero(), Mul(Dot3(path.d, Sub(centre, from)), path.inverse)));
            const Vec nearest = Select(MulAdd(path.d, t, from), from, path.degenerate);
            const Vec away = Sub(nearest, centre);
            const Vec away2 = Dot3(away, away);
            StoreVec(base, frame + 208, away2);
            // A square that rounds to a denormal is 0 here: both are below every distance but 0.
            const double radius = LoadF32(base, sphere + 12);
            hit = static_cast<float>(radius * radius) >= GetX(away2);
            break;
          }
          case 3: {
            const uint32_t plane = LoadU32(base, c + 80);
            const Vec origin = LoadVec(base, plane + 48), normal = LoadVec(base, plane + 16);
            const Vec from_side = Dot3(normal, Sub(from, origin));
            StoreVec(base, frame + 176, from_side);
            hit = GetX(from_side) < zero;
            if (!hit) {
              const Vec to_side = Dot3(normal, Sub(target, origin));
              StoreVec(base, frame + 144, to_side);
              hit = GetX(to_side) < zero;
            }
            break;
          }
          default: break;
        }
        if (!hit) next = LoadU32(base, c + 24);
        continue;
      }

      if (groups & group_bit) {
        // Slide along the surface at the start, then test the way that is left.
        static constexpr NormalSlots kAtStart = {1024, 1072, 976, 688, 896}, kAtHit = {1040, 992, 960, 624, 768};
        const Vec way = Sub(target, from);
        Vec normal = SurfaceNormal(base, frame, c, type, from, kAtStart, call);
        const Vec into = Dot3(normal, way);
        StoreVec(base, frame + 128, normal);
        StoreVec(base, frame + 160, into);
        if (!(GetX(into) >= zero)) continue;
        StoreF32(base, frame + 80, keep_f);
        Vec end = Add(from, Add(Mul(Sub(way, Mul(normal, into)), keep4), Mul(normal, into)));
        StoreVec(base, frame + 96, end);
        if (HitCollider(base, c, type, frame + 96, from, end, call) > 0) {
          const Vec at = LoadVec(base, frame + 96);
          const Vec left = Sub(end, at);
          normal = SurfaceNormal(base, frame, c, type, at, kAtHit, call);
          const Vec along = Dot3(normal, left);
          StoreVec(base, frame + 128, normal);
          StoreVec(base, frame + 192, along);
          StoreF32(base, frame + 80, GetX(along));
          end = Add(at, Sub(left, Mul(normal, SplatX(along))));
          StoreVec(base, frame + 96, end);
        }
        const Vec best_way = Sub(from, best), end_way = Sub(from, end);
        best = Select(best, end, Gt(Dot3(best_way, best_way), Dot3(end_way, end_way)));
      } else {
        static constexpr NormalSlots kSlots = {1056, 1008, 752, 240, 832};
        StoreVec(base, frame + 112, target);
        if (HitCollider(base, c, type, frame + 112, from, target, call) <= 0) continue;
        const Vec at = LoadVec(base, frame + 112);
        const Vec left = Sub(target, at);
        const Vec normal = SurfaceNormal(base, frame, c, type, at, kSlots, call);
        const Vec along = Dot3(normal, left);
        StoreVec(base, frame + 224, along);
        StoreF32(base, frame + 80, keep_f);
        const Vec end = Add(at, Mul(Sub(left, Mul(normal, SplatX(along))), keep4));
        StoreVec(base, frame + 112, end);
        const Vec best_way = Sub(from, best), end_way = Sub(from, end);
        best = Select(best, end, Gt(Dot3(best_way, best_way), Dot3(end_way, end_way)));
      }
    }

    const bool same = (Lanes(Eq(best, target)) & kXyz) == kXyz;
    StoreU32(base, p + 108, same ? 0u : 1u);
    StoreVec(base, p, Select(best, LoadVec(base, p), LoadVec(base, p + 64)));
  }
  return 0;
}

}  // namespace doa4::cloth_native
