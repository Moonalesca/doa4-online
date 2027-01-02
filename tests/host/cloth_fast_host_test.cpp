// The native cloth-collision functions (src/doa4_cloth_native.h) against the recompiled text they replace
// (cloth_fast_reference.inc, written by make_cloth_fast_reference.py): the same inputs in two copies of guest memory, then
// every byte of the objects and of the stack, and r3, must be equal. Random cases near the unit sphere and cylinder, where
// each branch is taken, then cases with values put in on purpose: points exactly on a face, vertices that coincide, no
// movement, both zeros, denormals, the smallest normals, huge values, infinities, quiet and signalling NaNs. With the vector
// unit's flush mode on (the game's) and off.
#include "cloth_fast_shim.h"

#include "cloth_fast_reference.inc"

#include "../../src/doa4_cloth_native.h"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

namespace cn = doa4::cloth_native;

static int g_checks = 0, g_failures = 0;
#define CHECK(cond, ...)                                           \
  do {                                                             \
    ++g_checks;                                                    \
    if (!(cond)) {                                                 \
      ++g_failures;                                                \
      if (g_failures <= 20) {                                      \
        std::printf("FAIL %s:%d %s: ", __FILE__, __LINE__, #cond); \
        std::printf(__VA_ARGS__);                                  \
        std::printf("\n");                                         \
      }                                                            \
    }                                                              \
  } while (0)

// ---- guest memory: 0x82000000..0x82400000, which holds the constants and the jump tables ----
static constexpr uint32_t kLow = 0x82000000u, kSize = 0x400000u;
static constexpr uint32_t kObj = 0x82100000u;       // world matrix +0, local matrix +0x40
static constexpr uint32_t kCollider = 0x82100100u;  // +0x50: kObj
static constexpr uint32_t kTri = 0x82100200u;       // +36 / +40 / +44: the vertices
static constexpr uint32_t kVerts = 0x82100280u;
static constexpr uint32_t kR1 = 0x82102000u;
static constexpr uint32_t kOut = kR1 + 96;
static constexpr uint32_t kWindow = 0x82100000u, kWindowSize = 0x2100u;

struct Guest {
  std::vector<uint8_t> bytes = std::vector<uint8_t>(kSize + 64);
  uint8_t* base = reinterpret_cast<uint8_t*>(((reinterpret_cast<uintptr_t>(bytes.data()) + 63) & ~uintptr_t(63)) - kLow);
  uint8_t* window() { return base + kWindow; }
};

struct Rng {  // xorshift64*
  uint64_t s;
  uint32_t Next() {
    s ^= s >> 12;
    s ^= s << 25;
    s ^= s >> 27;
    return uint32_t((s * 0x2545F4914F6CDD1Dull) >> 32);
  }
  float Range(float lo, float hi) { return lo + (hi - lo) * (float(Next() >> 8) * (1.0f / 16777216.0f)); }
  uint32_t Below(uint32_t n) { return Next() % n; }
};

static float FromBits(uint32_t u) {
  float f;
  std::memcpy(&f, &u, 4);
  return f;
}

// The values put in on purpose. The first kTame are ones a collider really meets.
static const uint32_t kSpecial[] = {
    0x00000000u, 0x80000000u, 0x3F800000u, 0xBF800000u, 0x3F800001u, 0x3F7FFFFFu,
    0xBF800001u, 0xBF7FFFFFu, 0x3F000000u, 0xBF000000u, 0x40000000u, 0x34000000u,  // 12 tame
    0x00000001u, 0x80000001u, 0x007FFFFFu, 0x807FFFFFu, 0x00800000u, 0x80800000u,  // denormals, the smallest normals
    0x00800001u, 0x01000000u, 0x1F000000u, 0x9F000000u, 0x20000000u,               // their squares are denormals or 0
    0x5F000000u, 0xDF000000u, 0x60000000u, 0x7F7FFFFFu, 0xFF7FFFFFu,               // squares near and past FLT_MAX
    0x7F800000u, 0xFF800000u, 0x7FC00000u, 0xFFC00000u, 0x7F800001u, 0xFFA12345u,  // infinities and NaNs
};
static constexpr uint32_t kTame = 12, kFinite = 28, kAll = sizeof kSpecial / sizeof *kSpecial;
static_assert(kAll == 34);

enum Kind { kRandom, kExact, kWild, kNotFinite, kKinds };

struct Case {
  float world[16], local[16], p[3][4];
};

static float Coordinate(Rng& r, Kind kind) {
  if (kind == kRandom) return r.Range(-1.6f, 1.6f);
  if (kind == kExact) return r.Below(3) ? FromBits(kSpecial[r.Below(kTame)]) : r.Range(-1.6f, 1.6f);
  if (r.Below(4)) return r.Range(-1.6f, 1.6f);
  return FromBits(kSpecial[r.Below(kind == kWild ? kFinite : kAll)]);
}

static Case Draw(Rng& r, Kind kind) {
  Case c{};
  for (float* m : {c.world, c.local}) {
    const bool identity = kind == kExact || r.Below(8) == 0;
    for (int i = 0; i < 16; ++i)
      m[i] = identity ? (i % 5 == 0 ? 1.0f : 0.0f) : r.Range(-0.8f, 0.8f) + (i % 5 == 0 ? 0.6f : 0.0f);
    for (int i = 12; i < 15 && !identity; ++i) m[i] = r.Range(-0.4f, 0.4f);
    if (kind >= kWild && r.Below(6) == 0) m[r.Below(16)] = FromBits(kSpecial[r.Below(kind == kWild ? kFinite : kAll)]);
  }
  const float spread = r.Below(3) ? 1.0f : 2.5f;
  for (auto& p : c.p)
    for (int i = 0; i < 4; ++i) p[i] = Coordinate(r, kind) * (kind == kRandom && i < 3 ? spread : 1.0f);
  // Coinciding vertices, flat and long triangles, a segment that does not move.
  if (r.Below(12) == 0) {
    const uint32_t to = r.Below(3), from = (to + 1 + r.Below(2)) % 3;
    std::memcpy(c.p[to], c.p[from], 12);
  }
  if (r.Below(10) == 0)
    for (int i = 0; i < 3; ++i) c.p[2][i] = c.p[0][i] + (c.p[1][i] - c.p[0][i]) * 0.5f;
  if (r.Below(10) == 0) {
    const int axis = int(r.Below(3));
    c.p[1][axis] = c.p[0][axis];
    if (r.Below(2)) c.p[2][axis] = c.p[0][axis];
  }
  if (kind == kExact && r.Below(20) == 0) {  // from the last float outside the surface straight at the axis: the root is 0
    const float from[3] = {1.0f, 0.0f, 0.00035f}, length = r.Range(1.0f, 2.0f);
    for (int i = 0; i < 3; ++i) c.p[0][i] = c.p[1][i] = from[i];
    c.p[1][0] -= length;
  }
  if (kind == kRandom && r.Below(6) == 0)  // large triangles around the axis: no edge touches, the inside does
    for (auto& p : c.p)
      for (int i = 0; i < 3; ++i) p[i] *= (i == 1) ? 0.5f : 6.0f;
  return c;
}

static void PutF32(Guest& g, uint32_t a, float f) { cn::StoreF32(g.base, a, f); }

static void Fill(Guest& g, const Case& c, Rng junk) {
  for (uint32_t i = 0; i < kWindowSize; i += 4) cn::StoreU32(g.base, kWindow + i, junk.Next());
  for (uint32_t i = 0; i < 16; ++i) {
    PutF32(g, kObj + 4 * i, c.world[i]);
    PutF32(g, kObj + 64 + 4 * i, c.local[i]);
  }
  cn::StoreU32(g.base, kCollider + 80, kObj);
  for (uint32_t v = 0; v < 3; ++v) {
    cn::StoreU32(g.base, kTri + 36 + 4 * v, kVerts + 16 * v);
    for (uint32_t i = 0; i < 4; ++i) PutF32(g, kVerts + 16 * v + 4 * i, c.p[v][i]);
  }
}

static __m128 AsVec(const float* p) { return simde_mm_set_ps(p[0], p[1], p[2], p[3]); }

enum Function { kCylinderHit, kSphereSweep, kEllipsoidOverlap, kCylinderOverlap, kFunctions };
static const char* const kNames[] = {"82361E58", "82366CC0", "82364700", "8235D4A0"};

static void SetArguments(PPCContext& ctx, Function f, const Case& c, bool flush) {
  std::memset(static_cast<void*>(&ctx), 0xA5, sizeof ctx);
  ctx.fpscr.csr = 0x1F80;
  simde_mm_setcsr(0x1F80);
  ctx.vscr.nj = flush;
  ctx.r1.u64 = kR1;
  ctx.r30.u64 = 0x1122334455667788ull;
  ctx.r31.u64 = 0x99AABBCCDDEEFF00ull;
  ctx.r3.u64 = f == kCylinderHit || f == kCylinderOverlap ? kObj : kCollider;
  ctx.r4.u64 = f == kCylinderHit || f == kSphereSweep ? kOut : kTri;
  simde_mm_store_ps(ctx.v1.f32, AsVec(c.p[0]));
  simde_mm_store_ps(ctx.v2.f32, AsVec(c.p[1]));
}

static void RunReference(Function f, PPCContext& ctx, uint8_t* base) {
  switch (f) {
    case kCylinderHit: return sub_82361E58(ctx, base);
    case kSphereSweep: return sub_82366CC0(ctx, base);
    case kEllipsoidOverlap: return sub_82364700(ctx, base);
    default: return sub_8235D4A0(ctx, base);
  }
}
// Not inlined: no float operation may move across the MXCSR writes around the call.
__attribute__((noinline)) static int RunNative(Function f, const PPCContext& ctx, uint8_t* base) {
  const uint32_t r1 = ctx.r1.u32, r3 = ctx.r3.u32, r4 = ctx.r4.u32;
  const __m128 v1 = simde_mm_load_ps(ctx.v1.f32), v2 = simde_mm_load_ps(ctx.v2.f32);
  switch (f) {
    case kCylinderHit: return cn::ColliderUnitCylinderHit(base, r1, r3, r4, v1, v2);
    case kSphereSweep: return cn::ColliderUnitSphereSweep(base, r1, r3, r4, v1, v2);
    case kEllipsoidOverlap: return cn::TriangleEllipsoidOverlap(base, r1, r3, r4);
    default: return cn::TriangleCylinderOverlap(base, r1, r3, r4, ctx.r30.u64, ctx.r31.u64);
  }
}

// ---- 0x82358698: a cloth of a few particles against a list of colliders of every type ----
static constexpr uint32_t kCloth = 0x82100000u, kConfig = 0x82100080u, kSettings = 0x82100100u;
static constexpr uint32_t kColliders = 0x82100200u, kColliderStep = 0x80u, kMaxColliders = 8;
static constexpr uint32_t kShapes = 0x82100800u, kShapeStep = 0x200u;
static constexpr uint32_t kParticles = 0x82101800u, kMaxParticles = 6;
static constexpr uint32_t kClothR1 = 0x82102800u;
static constexpr uint32_t kClothWindow = 0x82100000u, kClothWindowSize = 0x2900u;
static int g_calls[8];

static void FillCloth(Guest& g, Rng& r, Kind kind) {
  for (uint32_t i = 0; i < kClothWindowSize; i += 4) cn::StoreU32(g.base, kClothWindow + i, r.Next());
  const auto u32 = [&](uint32_t a, uint32_t v) { cn::StoreU32(g.base, a, v); };
  const uint32_t colliders = r.Below(12) ? 1 + r.Below(kMaxColliders) : 0, count = r.Below(kMaxParticles + 1);
  u32(kCloth + 32, kSettings);
  u32(kCloth + 36, kConfig);
  u32(kCloth + 40, kParticles);
  u32(kCloth + 56, colliders ? kColliders : 0);
  u32(kConfig + 36, count);
  u32(kSettings + 60, r.Below(16) ? r.Next() & ~4u : r.Next() | 4u);
  static const float kFriction[] = {0.0f, 1.0f, -0.5f, 1.5f};
  PutF32(g, kSettings + 96, r.Below(3) ? r.Range(0.0f, 1.0f) : kFriction[r.Below(4)]);
  for (uint32_t c = 0; c < colliders; ++c) {
    const uint32_t at = kColliders + kColliderStep * c, shape = kShapes + kShapeStep * c;
    u32(at, r.Below(40) ? 1 + r.Below(9) : 10 * r.Below(2));
    const uint32_t next = c + 1 < colliders ? at + kColliderStep : 0;
    u32(at + 8, next);
    u32(at + 24, next && r.Below(2) && c + 2 < colliders ? next + kColliderStep : next);
    u32(at + 20, r.Below(4) == 0);
    u32(at + 28, r.Below(16) ? r.Below(4) : 32 + r.Below(3));
    for (const uint32_t pointer : {64u, 80u, 96u, 112u}) u32(at + pointer, shape);
    const Case m = Draw(r, kind);
    for (uint32_t i = 0; i < 16; ++i) {
      PutF32(g, shape + 4 * i, m.world[i]);
      PutF32(g, shape + 64 + 4 * i, m.local[i]);
      PutF32(g, shape + 256 + 4 * i, (i % 5 == 0 ? 1.0f : 0.0f) + r.Range(-0.1f, 0.1f));
    }
    if (kind == kRandom) PutF32(g, shape + 12, r.Range(0.2f, 1.2f));  // a sphere's radius beside its centre
    if (r.Below(4) == 0) std::memcpy(g.base + shape + 16, g.base + shape, 16);          // a collider that did not move
  }
  for (uint32_t i = 0; i < kMaxParticles; ++i) {
    const uint32_t p = kParticles + 128 * i;
    const bool rest = r.Below(5) == 0;
    for (uint32_t k = 0; k < 4; ++k) {
      PutF32(g, p + 4 * k, Coordinate(r, kind));
      PutF32(g, p + 16 + 4 * k, !rest && r.Below(10) ? r.Range(-1.0f, 1.0f) : 0.0f);
      u32(p + 64 + 4 * k, r.Below(5) ? 0 : 0xFFFFFFFFu);
    }
    u32(p + 112, r.Below(3) ? r.Below(16) : 0);
  }
}

// The callees are the recompiled ones on both sides: this compares the loop alone.
struct CallReference {
  PPCContext& ctx;
  uint8_t* base;
  bool flush;
  __attribute__((noinline)) int operator()(uint32_t function, uint32_t r3, uint32_t r4, __m128 v1, __m128 v2) {
    ctx.r1.u64 = kClothR1 - cn::kParticlesFrame;
    ctx.r3.u64 = r3;
    ctx.r4.u64 = r4;
    simde_mm_store_ps(ctx.v1.f32, v1);
    simde_mm_store_ps(ctx.v2.f32, v2);
    switch (function) {
      case 0x82361E58u: ++g_calls[0]; sub_82361E58(ctx, base); break;
      case 0x82366CC0u: ++g_calls[1]; sub_82366CC0(ctx, base); break;
      case 0x82364CC0u: ++g_calls[2]; sub_82364CC0(ctx, base); break;
      case 0x8235E2E8u: ++g_calls[3]; sub_8235E2E8(ctx, base); break;
      case 0x82366908u: ++g_calls[4]; sub_82366908(ctx, base); break;
      case 0x82366AE0u: ++g_calls[5]; sub_82366AE0(ctx, base); break;
      case 0x82366FA0u: ++g_calls[6]; sub_82366FA0(ctx, base); break;
      case 0x82367228u: ++g_calls[7]; sub_82367228(ctx, base); break;
      default: std::abort();
    }
    ctx.fpscr.SetFlushMode(flush);
    return int(ctx.r3.u32);
  }
};

__attribute__((noinline)) static int RunParticles(PPCContext& ctx, uint8_t* base, bool flush) {
  cn::SavedRegisters saved;
  const PPCRegister* const kept[7] = {&ctx.r25, &ctx.r26, &ctx.r27, &ctx.r28, &ctx.r29, &ctx.r30, &ctx.r31};
  for (int i = 0; i < 7; ++i) saved.r25_r31[i] = kept[i]->u64;
  saved.f30 = ctx.f30.u64;
  saved.f31 = ctx.f31.u64;
  saved.lr = uint32_t(ctx.lr);
  return cn::CollideParticles(base, ctx.r1.u32, ctx.r3.u32, saved, CallReference{ctx, base, flush});
}

// Colliders that overflow make NaNs inside the loop. Which of two NaNs an x86 add keeps is the compiler's choice of operand
// order, in the recompiled text as well, so there (and only there) any NaN is as good as another.
static bool SameWord(const uint8_t* x, const uint8_t* y, bool any_nan) {
  uint32_t a, b;
  std::memcpy(&a, x, 4);
  std::memcpy(&b, y, 4);
  const auto nan = [](uint32_t v) { return (__builtin_bswap32(v) & 0x7FFFFFFFu) > 0x7F800000u; };
  return a == b || (any_nan && nan(a) && nan(b));
}

static void TestParticles(Guest& a, Guest& b) {
  static const int kCases[kKinds] = {60000, 40000, 40000, 20000};
  static const char* const kKindNames[kKinds] = {"random", "exact", "wild", "not finite"};
  static PPCContext ca, cb;
  Rng r{0xC2B2AE3D27D4EB4Full};
  for (int kind = 0; kind < kKinds; ++kind) {
    int original = 0, moved = 0;
    for (int n = 0; n < kCases[kind]; ++n) {
      const bool flush = r.Below(4) != 0;
      FillCloth(a, r, Kind(kind));
      std::memcpy(b.base + kClothWindow, a.base + kClothWindow, kClothWindowSize);
      const Case none{};
      for (PPCContext* ctx : {&ca, &cb}) {
        SetArguments(*ctx, kCylinderHit, none, flush);
        ctx->r1.u64 = kClothR1;
        ctx->r3.u64 = kCloth;
      }
      sub_82358698(ca, a.base);
      SetArguments(cb, kCylinderHit, none, flush);
      cb.r1.u64 = kClothR1;
      cb.r3.u64 = kCloth;
      cb.fpscr.SetFlushMode(flush);
      if (RunParticles(cb, b.base, flush) == cn::kRunOriginal) {
        ++original;
        cb.r1.u64 = kClothR1;
        cb.r3.u64 = kCloth;
        sub_82358698(cb, b.base);
      }
      simde_mm_setcsr(0x1F80);
      const uint8_t *x = a.base + kClothWindow, *y = b.base + kClothWindow;
      uint32_t at = kClothWindowSize;
      if (std::memcmp(x, y, kClothWindowSize) != 0)
        for (at = 0; at < kClothWindowSize && SameWord(x + at, y + at, kind >= kWild);) at += 4;
      CHECK(at == kClothWindowSize, "sub_82358698 %s case %d flush %d: first different byte %08X (r1%+d)", kKindNames[kind], n,
            flush, kClothWindow + at, int(kClothWindow + at) - int(kClothR1));
      for (uint32_t i = 0; i < kMaxParticles; ++i) moved += cn::LoadU32(a.base, kParticles + 128 * i + 108) == 1;
    }
    std::printf("sub_82358698 %-10s: %d particles moved by a collider, %d calls left to the original\n", kKindNames[kind], moved,
                original);
    CHECK(moved > 1000, "colliders move particles");
    if (kind == kRandom) CHECK(original == 0, "ordinary input runs natively");
    if (kind == kNotFinite) CHECK(original > 1000, "a particle that is not finite goes to the original");
  }
  for (int i = 0; i < 8; ++i) CHECK(g_calls[i] > 10000, "callee %d was reached: %d", i, g_calls[i]);
}

struct Tally {
  int no = 0, yes = 0, original = 0;
};

int main() {
  Guest a, b;
  for (Guest* g : {&a, &b}) {
    PutF32(*g, cn::kAddrOne, 1.0f);
    PutF32(*g, cn::kAddrZero, 0.0f);
    PutF32(*g, cn::kAddrMinusOne, -1.0f);
    PutF32(*g, cn::kAddrSkin, 0.001f);
  }
  const double clamp[2] = {0.0, 1.0};
  for (Guest* g : {&a, &b})
    for (uint32_t i = 0; i < 2; ++i) {
      uint64_t bits;
      std::memcpy(&bits, &clamp[i], 8);
      cn::StoreU64(g->base, i ? cn::kAddrClampHigh : cn::kAddrClampLow, bits);
    }
  bool denormal = false;
  CHECK(cn::Round(0x1p-126, &denormal) == 0x1p-126f && !denormal, "the smallest normal");
  CHECK(cn::Round(0.0, &denormal) == 0.0f && cn::Round(-0.0, &denormal) == 0.0f && !denormal, "zeros");
  (void)cn::Round(-0x1p-127, &denormal);
  CHECK(denormal, "a denormal result is reported");

  static const int kCases[kKinds] = {400000, 300000, 200000, 100000};
  static const char* const kKindNames[kKinds] = {"random", "exact", "wild", "not finite"};
  Rng r{0x9E3779B97F4A7C15ull};
  static PPCContext ca, cb;
  for (int kind = 0; kind < kKinds; ++kind) {
    Tally tally[kFunctions];
    for (int n = 0; n < kCases[kind]; ++n) {
      const Case c = Draw(r, Kind(kind));
      const bool flush = r.Below(4) != 0;
      const Function f = Function(n % kFunctions);
      Fill(a, c, Rng{r.s | 1});
      std::memcpy(b.window(), a.window(), kWindowSize);

      SetArguments(ca, f, c, flush);
      RunReference(f, ca, a.base);
      const int want = int(ca.r3.u32);

      SetArguments(cb, f, c, flush);
      cb.fpscr.SetFlushMode(flush);
      int got = RunNative(f, cb, b.base);
      ++(got == 0 ? tally[f].no : got == 1 ? tally[f].yes : tally[f].original);
      if (got == cn::kRunOriginal) {  // as the hook does: the original from the start
        RunReference(f, cb, b.base);
        got = int(cb.r3.u32);
      }
      simde_mm_setcsr(0x1F80);
      uint32_t at = 0;
      if (std::memcmp(a.window(), b.window(), kWindowSize) != 0)
        while (a.window()[at] == b.window()[at]) ++at;
      else
        at = kWindowSize;
      CHECK(at == kWindowSize && got == want, "sub_%s %s case %d flush %d: r3 %d, original %d; first different byte at r1%+d",
            kNames[f], kKindNames[kind], n, flush, got, want, int(kWindow + at) - int(kR1));
    }
    for (int f = 0; f < kFunctions; ++f) {
      const Tally& t = tally[f];
      std::printf("sub_%s %-10s: %d no, %d yes, %d left to the original\n", kNames[f], kKindNames[kind], t.no, t.yes, t.original);
      if (kind == kRandom || kind == kExact) CHECK(t.no > 1000 && t.yes > 1000, "both answers");
      if (kind == kRandom) CHECK(t.original == 0, "ordinary input runs natively");
      if (kind == kNotFinite) CHECK(t.original > 1000, "input that is not finite goes to the original");
    }
  }
  // An unaligned stack pointer is left to the original before anything is written.
  std::memcpy(a.window(), b.window(), kWindowSize);
  for (int f = 0; f < kFunctions; ++f) {
    Rng one{7};
    SetArguments(cb, Function(f), Draw(one, kRandom), false);
    cb.r1.u32 += 8;
    CHECK(RunNative(Function(f), cb, b.base) == cn::kRunOriginal, "sub_%s with an unaligned r1", kNames[f]);
  }
  CHECK(std::memcmp(a.window(), b.window(), kWindowSize) == 0, "nothing written for an unaligned r1");

  TestParticles(a, b);

  CHECK(cn::ShouldUseNative(0x1Fu, 0u, false), "native cloth enabled in fast mode");
  CHECK(!cn::ShouldUseNative(0x1Fu, 0u, true), "native cloth bypassed in exact crossplay mode");
  CHECK(!cn::ShouldUseNative(0x00u, 0u, false), "native cloth respects disabled mask bit");

  if (g_failures)
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  else
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return g_failures != 0;
}
