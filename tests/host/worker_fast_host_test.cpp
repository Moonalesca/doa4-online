// The native worker morph-target blending function (src/doa4_worker_native.h) against the recompiled text it replaces
// (worker_fast_reference.inc, written by make_worker_fast_reference.py): the same inputs in two copies of guest memory, then
// every byte of the stack, every byte of all destination vertex buffers, vscr.sat, callee-saved registers, and the exact
// sequence of helper calls (sub_82377B18 / sub_82377F30 / sub_82377EE0) must be equal.
#include "cloth_fast_shim.h"

#include <climits>
#include <cstdio>
#include <cstdlib>
#include <vector>

#define REX_LOAD_U8(x) (*reinterpret_cast<volatile u8*>(REX_RAW_ADDR(x)))
#define simde_mm_round_ps _mm_round_ps
#define SIMDE_MM_FROUND_TO_NEAREST_INT _MM_FROUND_TO_NEAREST_INT
#define SIMDE_MM_FROUND_NO_EXC _MM_FROUND_NO_EXC
#define simde_mm_extract_epi32 _mm_extract_epi32
#define simde_mm_cvttps_epi32 _mm_cvttps_epi32
#define simde_mm_cmpeq_epi32 _mm_cmpeq_epi32
#define simde_mm_cmplt_ps _mm_cmplt_ps

namespace rex::ppc::simd {
template <bool Signed>
inline bool IsConvertSaturating(__m128 scaled) noexcept {
  const auto above = simde_mm_cmpge_ps(scaled, simde_mm_set1_ps(Signed ? 0x1p31f : 0x1p32f));
  const auto below = Signed ? simde_mm_cmplt_ps(scaled, simde_mm_set1_ps(-0x1p31f))
                            : simde_mm_cmple_ps(scaled, simde_mm_set1_ps(-1.0f));
  return simde_mm_movemask_ps(simde_mm_or_ps(above, below)) != 0;
}
template <typename To, typename From>
__m128i ConvertSaturate(__m128 src);
template <>
inline __m128i ConvertSaturate<i32, f32>(__m128 src1) {
  __m128 xmm2 = simde_mm_cmpunord_ps(src1, src1);
  __m128i xmm0 = simde_mm_cvttps_epi32(src1);
  __m128i xmm1 = simde_mm_cmpeq_epi32(xmm0, simde_mm_set1_epi32(INT_MIN));
  xmm1 = simde_mm_andnot_si128(simde_mm_castps_si128(src1), xmm1);
  __m128 dest = simde_mm_blendv_ps(simde_mm_castsi128_ps(xmm0), simde_mm_castsi128_ps(simde_mm_set1_epi32(INT_MAX)),
                                   simde_mm_castsi128_ps(xmm1));
  return simde_mm_andnot_si128(simde_mm_castps_si128(xmm2), simde_mm_castps_si128(dest));
}
}  // namespace rex::ppc::simd

// ---- mock helper functions called by sub_82375330 ----
struct CallRecord {
  uint32_t kind;  // 1 = 7B18, 2 = 7F30, 3 = 7EE0
  uint32_t a, b, c, d, e;
  bool operator==(const CallRecord& o) const = default;
};

struct MockState {
  uint32_t submesh_count = 0;
  uint32_t submesh_dst[8]{};
  uint32_t submesh_base[8]{};
  uint32_t submesh_packed[8]{};
  std::vector<CallRecord> log;
};
static MockState* g_mock = nullptr;

static void MockStoreU32(u8* base, u32 a, u32 v) {
  v = __builtin_bswap32(v);
  std::memcpy(base + a, &v, 4);
}

static void sub_82377B18(PPCContext& ctx, u8* base) {
  const uint32_t table = ctx.r3.u32;
  const uint32_t flag = ctx.r7.u32;
  g_mock->log.push_back({1u, table, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32, flag});
  for (uint32_t i = 0; i < g_mock->submesh_count; ++i) {
    const uint32_t buf = (flag == 0u && g_mock->submesh_base[i] != 0u) ? g_mock->submesh_base[i] : g_mock->submesh_dst[i];
    MockStoreU32(base, table + i * 20u + 0u, 0x82500000u + i * 16u);
    MockStoreU32(base, table + i * 20u + 4u, buf);
    MockStoreU32(base, table + i * 20u + 8u, 0x1000u);
    MockStoreU32(base, table + i * 20u + 12u, 0u);
    MockStoreU32(base, table + i * 20u + 16u, g_mock->submesh_packed[i]);
  }
  ctx.r3.u64 = g_mock->submesh_count;
}

static void sub_82377F30(PPCContext& ctx, u8*) {
  g_mock->log.push_back({2u, ctx.r3.u32, ctx.r4.u32, 0u, 0u, 0u});
}

static void sub_82377EE0(PPCContext& ctx, u8*) {
  g_mock->log.push_back({3u, ctx.r3.u32, ctx.r4.u32, 0u, 0u, 0u});
}

#include "worker_fast_reference.inc"

#include "../../src/doa4_worker_native.h"

namespace wn = doa4::worker_native;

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

// ---- guest memory layout: 0x82040000 .. 0x82240000 ----
static constexpr uint32_t kLow = 0x82040000u, kSize = 0x200000u;
static constexpr uint32_t kWindow = 0x82100000u, kWindowSize = 0x20000u;
static constexpr uint32_t kDesc = 0x82100000u;
static constexpr uint32_t kCmds = 0x82100400u;
static constexpr uint32_t kSrcBase = 0x82101000u;
static constexpr uint32_t kDstBase = 0x82108000u;
static constexpr uint32_t kBaseVbBase = 0x82110000u;
static constexpr uint32_t kR1 = 0x8211F000u;

struct Guest {
  std::vector<uint8_t> bytes = std::vector<uint8_t>(kSize + 64);
  uint8_t* base = reinterpret_cast<uint8_t*>(((reinterpret_cast<uintptr_t>(bytes.data()) + 63) & ~uintptr_t(63)) - kLow);
  uint8_t* window() { return base + kWindow; }
};

struct Rng {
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

static const uint32_t kSpecial[] = {
    0x00000000u, 0x80000000u, 0x3F800000u, 0xBF800000u, 0x3F000000u, 0xBF000000u,
    0x3F3504F3u, 0xBF3504F3u, 0x00000001u, 0x80000001u, 0x007FFFFFu, 0x807FFFFFu,
    0x00800000u, 0x80800000u, 0x4F000000u, 0xCF000000u, 0x7F7FFFFFu, 0xFF7FFFFFu,  // 18 finite
    0x7F800000u, 0xFF800000u, 0x7FC00000u, 0xFFC00000u, 0x7F800001u, 0xFFA12345u,  // 24 + Inf/NaN
};
static constexpr uint32_t kFiniteCount = 18, kAllSpecialCount = sizeof kSpecial / sizeof *kSpecial;

static bool IsNaNBits(uint32_t u) { return (u & 0x7F800000u) == 0x7F800000u && (u & 0x007FFFFFu) != 0u; }

static float FromBits(uint32_t u) {
  float f;
  std::memcpy(&f, &u, 4);
  return f;
}

static uint32_t ToBits(float f) {
  uint32_t u;
  std::memcpy(&u, &f, 4);
  return u;
}

struct TestCallbacks {
  PPCContext& ctx;
  u8* base;
  [[gnu::noinline]] uint32_t lock_vbs(uint32_t table_addr, uint32_t arg_r3, uint32_t mesh_idx, uint32_t tag, uint32_t flag) {
    ctx.r3.u64 = table_addr;
    ctx.r4.u64 = arg_r3;
    ctx.r5.u64 = mesh_idx;
    ctx.r6.u64 = tag;
    ctx.r7.u64 = flag;
    sub_82377B18(ctx, base);
    return ctx.r3.u32;
  }
  [[gnu::noinline]] void post_normals(uint32_t arg_r3, uint32_t mesh_idx) {
    ctx.r3.u64 = arg_r3;
    ctx.r4.u64 = mesh_idx;
    sub_82377F30(ctx, base);
  }
  [[gnu::noinline]] void unlock_vbs(uint32_t table_addr, uint32_t handle) {
    ctx.r3.u64 = table_addr;
    ctx.r4.u64 = handle;
    sub_82377EE0(ctx, base);
  }
  [[gnu::noinline]] void set_flush_mode(bool on) { ctx.fpscr.SetFlushMode(on); }
  bool nj() const { return ctx.vscr.nj != 0; }
};

struct Case {
  uint32_t mode;
  int32_t idx0, idx1, idx2, limit, flag_r10;
  double f1, f2, f3;
  bool flush;
  bool hendec;  // false = DEC3N (10-10-10-2), true = HENDEC3N (11-11-10)
  uint32_t submesh_count;
  uint32_t submesh_packed[8];
  std::vector<uint32_t> cmds;
  std::vector<uint32_t> stream[4];  // up to 4 morph target streams
};

static void InitConstants(Guest& g, bool hendec) {
  wn::StoreU32(g.base, wn::kAddrZero, 0x00000000u);
  // Real PPC constant 1.0f at 0x8204FE70 (lis -32251, lfs -400).
  // Poison 0x8205FE70 (wrong +64 KiB address) so any hook reading it fails immediately.
  wn::StoreU32(g.base, 0x8204FE70u, 0x3F800000u);
  wn::StoreU32(g.base, 0x8205FE70u, 0x7FC01234u);
  if (!hendec) {
    // DEC3N: 511.0f, (0x3FF << 8) | 10, (0xFFFFF << 8) | 20, 511.0f
    wn::StoreU32(g.base, wn::kAddrPackCfg + 0u, 0x43FF8000u);
    wn::StoreU32(g.base, wn::kAddrPackCfg + 4u, 0x0003FF0Au);
    wn::StoreU32(g.base, wn::kAddrPackCfg + 8u, 0x0FFFFF14u);
    wn::StoreU32(g.base, wn::kAddrPackCfg + 12u, 0x43FF8000u);
    // Unpack DEC3N: (x<<22)>>22, (x<<12)>>22, (x<<2)>>22, (x<<0)>>30
    wn::StoreF32(g.base, wn::kAddrUnpackScale + 0u, 1.0f / 511.0f);
    wn::StoreF32(g.base, wn::kAddrUnpackScale + 4u, 1.0f / 511.0f);
    wn::StoreF32(g.base, wn::kAddrUnpackScale + 8u, 1.0f / 511.0f);
    wn::StoreF32(g.base, wn::kAddrUnpackScale + 12u, 0.0f);
    wn::StoreU32(g.base, wn::kAddrUnpackShift + 0u, (22u << 16) | 22u);
    wn::StoreU32(g.base, wn::kAddrUnpackShift + 4u, (22u << 16) | 12u);
    wn::StoreU32(g.base, wn::kAddrUnpackShift + 8u, (22u << 16) | 2u);
    wn::StoreU32(g.base, wn::kAddrUnpackShift + 12u, (30u << 16) | 0u);
  } else {
    // HENDEC3N: 1023.0f, (0x7FF << 8) | 11, (0x3FFFFF << 8) | 22, 511.0f
    wn::StoreU32(g.base, wn::kAddrPackCfg + 0u, 0x447FC000u);
    wn::StoreU32(g.base, wn::kAddrPackCfg + 4u, 0x0007FF0Bu);
    wn::StoreU32(g.base, wn::kAddrPackCfg + 8u, 0x3FFFFF16u);
    wn::StoreU32(g.base, wn::kAddrPackCfg + 12u, 0x43FF8000u);
    // Unpack HENDEC3N: (x<<21)>>21, (x<<10)>>21, (x<<0)>>22, 0
    wn::StoreF32(g.base, wn::kAddrUnpackScale + 0u, 1.0f / 1023.0f);
    wn::StoreF32(g.base, wn::kAddrUnpackScale + 4u, 1.0f / 1023.0f);
    wn::StoreF32(g.base, wn::kAddrUnpackScale + 8u, 1.0f / 511.0f);
    wn::StoreF32(g.base, wn::kAddrUnpackScale + 12u, 0.0f);
    wn::StoreU32(g.base, wn::kAddrUnpackShift + 0u, (21u << 16) | 21u);
    wn::StoreU32(g.base, wn::kAddrUnpackShift + 4u, (21u << 16) | 10u);
    wn::StoreU32(g.base, wn::kAddrUnpackShift + 8u, (22u << 16) | 0u);
    wn::StoreU32(g.base, wn::kAddrUnpackShift + 12u, (30u << 16) | 0u);
  }
}

static void SetupGuest(Guest& g, const Case& c, Rng junk) {
  for (uint32_t i = 0; i < kWindowSize; i += 4) wn::StoreU32(g.base, kWindow + i, junk.Next());
  InitConstants(g, c.hendec);
  wn::StoreU32(g.base, kDesc + 12u, 7u);
  wn::StoreU32(g.base, kDesc + 16u, c.mode);
  wn::StoreU32(g.base, kDesc + 20u, static_cast<uint32_t>(c.limit));
  wn::StoreU32(g.base, kDesc + 24u, kCmds);
  for (int i = 0; i < 4; ++i) {
    const uint32_t addr = kSrcBase + static_cast<uint32_t>(i) * 0x1000u;
    wn::StoreU32(g.base, kDesc + 28u + static_cast<uint32_t>(i) * 4u, addr);
    for (size_t k = 0; k < c.stream[i].size(); ++k)
      wn::StoreU32(g.base, addr + static_cast<uint32_t>(k) * 4u, c.stream[i][k]);
  }
  for (size_t k = 0; k < c.cmds.size(); ++k) wn::StoreU32(g.base, kCmds + static_cast<uint32_t>(k) * 4u, c.cmds[k]);
  wn::StoreU32(g.base, kCmds + static_cast<uint32_t>(c.cmds.size()) * 4u, 0xFFFFFFFFu);
}

static void InitCtx(PPCContext& ctx, const Case& c) {
  std::memset(static_cast<void*>(&ctx), 0xA5, sizeof ctx);
  ctx.fpscr.csr = 0x1F80;
  simde_mm_setcsr(ctx.fpscr.csr);
  ctx.vscr.nj = c.flush ? 1 : 0;
  ctx.vscr.sat = 0;
  ctx.r1.u64 = kR1;
  ctx.r3.u64 = 0x82401234u;
  ctx.r4.u64 = kDesc;
  ctx.r5.s64 = c.idx0;
  ctx.r7.s64 = c.idx1;
  ctx.r10.s64 = c.flag_r10;
  ctx.f1.f64 = c.f1;
  ctx.f2.f64 = c.f2;
  ctx.lr = 0x82374018u;
  ctx.r20.u64 = 0x11110020ull;
  ctx.r21.u64 = 0x11110021ull;
  ctx.r22.u64 = 0x11110022ull;
  ctx.r23.u64 = 0x11110023ull;
  ctx.r24.u64 = 0x11110024ull;
  ctx.r25.u64 = 0x11110025ull;
  ctx.r26.u64 = 0x11110026ull;
  ctx.r27.u64 = 0x11110027ull;
  ctx.r28.u64 = 0x11110028ull;
  ctx.r29.u64 = 0x11110029ull;
  ctx.r30.u64 = 0x11110030ull;
  ctx.r31.u64 = 0x11110031ull;
  ctx.f30.u64 = 0x3FF0000012345678ull;
  ctx.f31.u64 = 0x4008000087654321ull;
}

static void RunOne(const Case& c, const char* label, uint64_t seed, bool check_dead_stack = true) {
  static Guest g_ref, g_nat;
  SetupGuest(g_ref, c, {seed});
  SetupGuest(g_nat, c, {seed});

  MockState m_ref, m_nat;
  m_ref.submesh_count = m_nat.submesh_count = c.submesh_count;
  for (uint32_t i = 0; i < c.submesh_count; ++i) {
    m_ref.submesh_dst[i] = m_nat.submesh_dst[i] = kDstBase + i * 0x1000u;
    m_ref.submesh_packed[i] = m_nat.submesh_packed[i] = c.submesh_packed[i];
  }

  PPCContext ref_ctx, nat_ctx;
  InitCtx(ref_ctx, c);
  g_mock = &m_ref;
  sub_82375330(ref_ctx, g_ref.base);

  InitCtx(nat_ctx, c);
  g_mock = &m_nat;
  wn::SavedRegisters saved;
  const PPCRegister* const kept[12] = {&nat_ctx.r20, &nat_ctx.r21, &nat_ctx.r22, &nat_ctx.r23, &nat_ctx.r24, &nat_ctx.r25,
                                       &nat_ctx.r26, &nat_ctx.r27, &nat_ctx.r28, &nat_ctx.r29, &nat_ctx.r30, &nat_ctx.r31};
  for (int i = 0; i < 12; ++i) saved.r20_r31[i] = kept[i]->u64;
  saved.f30 = nat_ctx.f30.u64;
  saved.f31 = nat_ctx.f31.u64;
  saved.lr = static_cast<uint32_t>(nat_ctx.lr);

  const uint32_t r1 = nat_ctx.r1.u32;
  nat_ctx.r1.u32 = r1 - wn::kFrameSize;
  const int rc = wn::BlendMorphVertices(g_nat.base, r1, nat_ctx.r3.u32, nat_ctx.r4.u32, nat_ctx.r5.s32, nat_ctx.r7.s32,
                                        nat_ctx.r10.s32, nat_ctx.f1.f64, nat_ctx.f2.f64, saved, nat_ctx.vscr.sat,
                                        TestCallbacks{nat_ctx, g_nat.base});
  nat_ctx.r1.u32 = r1;
  nat_ctx.lr = saved.lr;

  CHECK(rc == 0, "%s: unexpected rc %d", label, rc);
  CHECK(m_ref.log == m_nat.log, "%s: helper call log differs (%zu vs %zu)", label, m_ref.log.size(), m_nat.log.size());
  CHECK(ref_ctx.vscr.sat == nat_ctx.vscr.sat, "%s: vscr.sat differs (%u vs %u)", label, ref_ctx.vscr.sat, nat_ctx.vscr.sat);
  CHECK(ref_ctx.r1.u32 == nat_ctx.r1.u32, "%s: r1 differs", label);
  CHECK(ref_ctx.r20.u64 == nat_ctx.r20.u64 && ref_ctx.r31.u64 == nat_ctx.r31.u64 && ref_ctx.f30.u64 == nat_ctx.f30.u64 &&
            ref_ctx.f31.u64 == nat_ctx.f31.u64,
        "%s: callee-saved reg differs", label);
  if (check_dead_stack) {
    const int mem_diff = std::memcmp(g_ref.window(), g_nat.window(), kWindowSize);
    if (mem_diff != 0) {
      uint32_t at = 0;
      while (at < kWindowSize && g_ref.window()[at] == g_nat.window()[at]) ++at;
      CHECK(false, "%s: guest memory differs at 0x%08X (ref %02X nat %02X) mode=%u flush=%d", label, kWindow + at,
            g_ref.window()[at], g_nat.window()[at], c.mode, int(c.flush));
    } else {
      CHECK(true, "%s", label);
    }
  } else {
    // Non-finite test: every destination word must be bit-identical, or both NaN (which NaN x86 keeps depends on operand order).
    bool ok = true;
    for (uint32_t off = 0; off < 0x8000u; off += 4u) {
      const uint32_t a = wn::LoadU32(g_ref.base, kDstBase + off);
      const uint32_t b = wn::LoadU32(g_nat.base, kDstBase + off);
      if (a != b && !(IsNaNBits(a) && IsNaNBits(b))) {
        ok = false;
        break;
      }
    }
    CHECK(ok, "%s: destination vertex buffer differs on non-finite input", label);
  }
}

static Case MakeRandomCase(Rng& r, uint32_t mode, bool flush, uint32_t special_pool) {
  Case c{};
  c.mode = mode;
  c.limit = 4;
  c.idx0 = int32_t(r.Below(4));
  c.idx1 = int32_t(r.Below(4));
  c.idx2 = int32_t(r.Below(4));
  c.flag_r10 = int32_t(r.Below(2));
  c.flush = flush;
  c.hendec = r.Below(2) != 0;
  c.submesh_count = 1 + r.Below(4);
  for (uint32_t i = 0; i < c.submesh_count; ++i) c.submesh_packed[i] = r.Below(2);

  if (special_pool > 0) {
    c.f1 = FromBits(kSpecial[r.Below(special_pool)]);
    c.f2 = FromBits(kSpecial[r.Below(special_pool)]);
    c.f3 = FromBits(kSpecial[r.Below(special_pool)]);
  } else {
    c.f1 = r.Range(-1.5f, 1.5f);
    c.f2 = r.Range(-1.5f, 1.5f);
    c.f3 = r.Range(-1.5f, 1.5f);
  }

  const uint32_t n_cmds = r.Below(24);
  const uint32_t stride_words = mode == 2 ? 6u : 3u;
  uint32_t max_src_idx = 0;
  uint32_t dst_off[8]{};
  for (uint32_t k = 0; k < n_cmds; ++k) {
    const bool adv = (k > 0) && (r.Below(4) != 0);
    if (adv) ++max_src_idx;
    const uint32_t sub = r.Below(c.submesh_count);
    const uint32_t off = dst_off[sub];
    dst_off[sub] += 32u;
    const uint32_t entry = (adv ? 0x80000000u : 0u) | (sub << 24) | off;
    c.cmds.push_back(entry);
  }
  const uint32_t words = (max_src_idx + 2) * stride_words;
  for (int s = 0; s < 4; ++s) {
    c.stream[s].resize(words);
    for (uint32_t w = 0; w < words; ++w) {
      if (special_pool > 0 && r.Below(3) == 0)
        c.stream[s][w] = kSpecial[r.Below(special_pool)];
      else
        c.stream[s][w] = ToBits(r.Range(-1.5f, 1.5f));
    }
  }
  return c;
}

static void RunOne1OverVB(const Case& c, const char* label, uint64_t seed, bool exact_bits = true) {
  static Guest g_ref, g_nat;
  SetupGuest(g_ref, c, {seed});
  SetupGuest(g_nat, c, {seed});
  // Populate finite base VB vertex positions & normals in kBaseVbBase so blending over VB tests real geometry.
  Rng vb_rng{seed ^ 0xCAFEBABE12345678ull};
  for (uint32_t sub = 0; sub < c.submesh_count; ++sub) {
    const uint32_t base_addr = kBaseVbBase + sub * 0x1000u;
    for (uint32_t off = 0; off < 0x400u; off += 32u) {
      for (int k = 0; k < 3; ++k) {
        const uint32_t p = ToBits(vb_rng.Range(-2.0f, 2.0f));
        wn::StoreU32(g_ref.base, base_addr + off + k * 4u, p);
        wn::StoreU32(g_nat.base, base_addr + off + k * 4u, p);
      }
      if (c.submesh_packed[sub] != 0u) {
        const uint32_t pk = vb_rng.Next();
        wn::StoreU32(g_ref.base, base_addr + off + 12u, pk);
        wn::StoreU32(g_nat.base, base_addr + off + 12u, pk);
      } else {
        for (int k = 0; k < 3; ++k) {
          const uint32_t n = ToBits(vb_rng.Range(-1.0f, 1.0f));
          wn::StoreU32(g_ref.base, base_addr + off + 12u + k * 4u, n);
          wn::StoreU32(g_nat.base, base_addr + off + 12u + k * 4u, n);
        }
      }
    }
  }

  MockState m_ref, m_nat;
  m_ref.submesh_count = m_nat.submesh_count = c.submesh_count;
  for (uint32_t i = 0; i < c.submesh_count; ++i) {
    m_ref.submesh_dst[i] = m_nat.submesh_dst[i] = kDstBase + i * 0x1000u;
    m_ref.submesh_base[i] = m_nat.submesh_base[i] = kBaseVbBase + i * 0x1000u;
    m_ref.submesh_packed[i] = m_nat.submesh_packed[i] = c.submesh_packed[i];
  }

  PPCContext ref_ctx, nat_ctx;
  InitCtx(ref_ctx, c);
  ref_ctx.r8.s64 = c.flag_r10;
  g_mock = &m_ref;
  sub_823769C0(ref_ctx, g_ref.base);

  InitCtx(nat_ctx, c);
  nat_ctx.r8.s64 = c.flag_r10;
  g_mock = &m_nat;
  const uint32_t r1 = nat_ctx.r1.u32;
  const uint64_t saved_lr = nat_ctx.lr;
  nat_ctx.r1.u32 = r1 - wn::kFrameSize1;
  const int rc = wn::BlendMorphVertices1OverVB(g_nat.base, r1, nat_ctx.r3.u32, nat_ctx.r4.u32, nat_ctx.r5.s32,
                                               nat_ctx.r8.s32, nat_ctx.f1.f64, nat_ctx.vscr.sat,
                                               TestCallbacks{nat_ctx, g_nat.base});
  nat_ctx.r1.u32 = r1;
  nat_ctx.lr = saved_lr;

  CHECK(rc == 0, "%s: unexpected rc %d", label, rc);
  CHECK(m_ref.log == m_nat.log, "%s: helper call log differs (%zu vs %zu)", label, m_ref.log.size(), m_nat.log.size());
  CHECK(ref_ctx.vscr.sat == nat_ctx.vscr.sat, "%s: vscr.sat differs (%u vs %u)", label, ref_ctx.vscr.sat, nat_ctx.vscr.sat);
  CHECK(ref_ctx.r1.u32 == nat_ctx.r1.u32, "%s: r1 differs", label);
  bool ok = true;
  uint32_t bad_off = 0, bad_a = 0, bad_b = 0;
  for (uint32_t off = 0; off < 0x4000u; off += 4u) {
    const uint32_t a = wn::LoadU32(g_ref.base, kDstBase + off);
    const uint32_t b = wn::LoadU32(g_nat.base, kDstBase + off);
    if (a != b && (exact_bits || !(IsNaNBits(a) && IsNaNBits(b)))) {
      ok = false;
      bad_off = off;
      bad_a = a;
      bad_b = b;
      break;
    }
  }
  CHECK(ok, "%s: sub_823769C0 dst differs at +0x%X (ref %08X nat %08X) mode=%u flush=%d", label, bad_off, bad_a, bad_b,
        c.mode, int(c.flush));
}

static void RunOne3(const Case& c, const char* label, uint64_t seed, bool exact_bits = true) {
  static Guest g_ref, g_nat;
  SetupGuest(g_ref, c, {seed});
  SetupGuest(g_nat, c, {seed});
  // Caller passes flag at caller_r1 + 92 (which is frame + 1036 inside sub_82375A50).
  wn::StoreU32(g_ref.base, kR1 + 92u, static_cast<uint32_t>(c.flag_r10));
  wn::StoreU32(g_nat.base, kR1 + 92u, static_cast<uint32_t>(c.flag_r10));

  MockState m_ref, m_nat;
  m_ref.submesh_count = m_nat.submesh_count = c.submesh_count;
  for (uint32_t i = 0; i < c.submesh_count; ++i) {
    m_ref.submesh_dst[i] = m_nat.submesh_dst[i] = kDstBase + i * 0x1000u;
    m_ref.submesh_packed[i] = m_nat.submesh_packed[i] = c.submesh_packed[i];
  }

  PPCContext ref_ctx, nat_ctx;
  InitCtx(ref_ctx, c);
  ref_ctx.r9.s64 = c.idx2;
  ref_ctx.f3.f64 = c.f3;
  g_mock = &m_ref;
  sub_82375A50(ref_ctx, g_ref.base);

  InitCtx(nat_ctx, c);
  nat_ctx.r9.s64 = c.idx2;
  nat_ctx.f3.f64 = c.f3;
  g_mock = &m_nat;
  const uint32_t r1 = nat_ctx.r1.u32;
  const uint64_t saved_lr = nat_ctx.lr;
  nat_ctx.r1.u32 = r1 - wn::kFrameSize3;
  const int rc = wn::BlendMorphVertices3(g_nat.base, r1, nat_ctx.r3.u32, nat_ctx.r4.u32, nat_ctx.r5.s32, nat_ctx.r7.s32,
                                         nat_ctx.r9.s32, nat_ctx.f1.f64, nat_ctx.f2.f64, nat_ctx.f3.f64, nat_ctx.vscr.sat,
                                         TestCallbacks{nat_ctx, g_nat.base});
  nat_ctx.r1.u32 = r1;
  nat_ctx.lr = saved_lr;

  CHECK(rc == 0, "%s: unexpected rc %d", label, rc);
  CHECK(m_ref.log == m_nat.log, "%s: helper call log differs (%zu vs %zu)", label, m_ref.log.size(), m_nat.log.size());
  CHECK(ref_ctx.vscr.sat == nat_ctx.vscr.sat, "%s: vscr.sat differs (%u vs %u)", label, ref_ctx.vscr.sat, nat_ctx.vscr.sat);
  CHECK(ref_ctx.r1.u32 == nat_ctx.r1.u32, "%s: r1 differs", label);
  bool ok = true;
  uint32_t bad_off = 0, bad_a = 0, bad_b = 0;
  for (uint32_t off = 0; off < 0x4000u; off += 4u) {
    const uint32_t a = wn::LoadU32(g_ref.base, kDstBase + off);
    const uint32_t b = wn::LoadU32(g_nat.base, kDstBase + off);
    if (a != b && (exact_bits || !(IsNaNBits(a) && IsNaNBits(b)))) {
      ok = false;
      bad_off = off;
      bad_a = a;
      bad_b = b;
      break;
    }
  }
  CHECK(ok, "%s: sub_82375A50 dst differs at +0x%X (ref %08X nat %08X) mode=%u flush=%d", label, bad_off, bad_a, bad_b,
        c.mode, int(c.flush));
}

int main() {
  Rng rng{0x8237533012345678ull};

  // 1. Bounds checks & empty lists & mode >= 3
  for (bool flush : {true, false}) {
    for (int32_t idx0 : {-1, 0, 4}) {
      for (int32_t idx1 : {-1, 0, 4}) {
        Case c = MakeRandomCase(rng, 2, flush, 0);
        c.idx0 = idx0;
        c.idx1 = idx1;
        RunOne(c, "bounds", rng.Next());
        RunOne1OverVB(c, "1overvb_bounds", rng.Next());
        RunOne3(c, "blend3_bounds", rng.Next());
      }
    }
    for (uint32_t mode : {0u, 1u, 2u, 3u, 99u}) {
      Case c = MakeRandomCase(rng, mode, flush, 0);
      c.cmds.clear();
      RunOne(c, "empty", rng.Next());
      RunOne1OverVB(c, "1overvb_empty", rng.Next());
      RunOne3(c, "blend3_empty", rng.Next());
    }
  }

  // 2. Random, wild finite (denormals/FLT_MAX), and non-finite (Inf/qNaN/sNaN) cases across all modes, flush on/off
  for (bool flush : {true, false}) {
    for (uint32_t mode : {0u, 1u, 2u}) {
      for (int i = 0; i < 400; ++i) RunOne(MakeRandomCase(rng, mode, flush, 0), "random", rng.Next());
      for (int i = 0; i < 400; ++i) RunOne(MakeRandomCase(rng, mode, flush, kFiniteCount), "wild", rng.Next());
      for (int i = 0; i < 200; ++i) RunOne(MakeRandomCase(rng, mode, flush, kAllSpecialCount), "nonfinite", rng.Next(), false);

      for (int i = 0; i < 200; ++i) RunOne1OverVB(MakeRandomCase(rng, mode, flush, 0), "1overvb_random", rng.Next());
      for (int i = 0; i < 100; ++i) RunOne1OverVB(MakeRandomCase(rng, mode, flush, kFiniteCount), "1overvb_wild", rng.Next());
      for (int i = 0; i < 50; ++i)
        RunOne1OverVB(MakeRandomCase(rng, mode, flush, kAllSpecialCount), "1overvb_nonfinite", rng.Next(), false);

      for (int i = 0; i < 200; ++i) RunOne3(MakeRandomCase(rng, mode, flush, 0), "blend3_random", rng.Next());
      for (int i = 0; i < 100; ++i) RunOne3(MakeRandomCase(rng, mode, flush, kFiniteCount), "blend3_wild", rng.Next());
      for (int i = 0; i < 50; ++i)
        RunOne3(MakeRandomCase(rng, mode, flush, kAllSpecialCount), "blend3_nonfinite", rng.Next(), false);
    }
  }

  // 3. Unaligned r1 must return kRunOriginal without writing memory
  {
    Guest g;
    std::memset(g.window(), 0x5A, kWindowSize);
    PPCContext ctx{};
    ctx.r1.u32 = kR1 + 4;
    wn::SavedRegisters saved{};
    uint8_t sat = 0;
    const int rc = wn::BlendMorphVertices(g.base, kR1 + 4, 0, kDesc, 0, 0, 0, 1.0, 0.0, saved, sat,
                                          TestCallbacks{ctx, g.base});
    CHECK(rc == wn::kRunOriginal, "unaligned r1 must return kRunOriginal");
    bool untouched = true;
    for (uint32_t i = 0; i < kWindowSize; ++i)
      if (g.window()[i] != 0x5A) untouched = false;
    CHECK(untouched, "unaligned r1 modified guest memory");
  }

  if (g_failures)
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  else
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return g_failures != 0;
}
