// Native CRT memcpy (sub_82A02E70) and memset (sub_82A03370) hooks.
//
// In rollback builds, each recompiled word/byte store inside CRT memcpy/memset
// executes a per-store savestate map check; even offline these two functions
// account for >500M hot loop iterations across four fights. Replacing them with
// native std::memcpy / std::memset and a single page-granularity savestate
// check per touched 4 KiB page preserves bit-exact memory and rollback state.
//
// Environment, read once at start:
//   DOA4_NATIVE_MEM  unset or 1: on; 0: off (fall back to recompiled CRT)

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string_view>

#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#if defined(DOA4_ROLLBACK)
#include <rex/savestate.h>
#endif

REX_EXTERN(__imp__sub_82A02E70);
REX_EXTERN(__imp__sub_82A03370);

namespace {

bool ReadEnabled() {
  const char* text = std::getenv("DOA4_NATIVE_MEM");
  if (!text || !*text) return true;
  return std::string_view(text) != "0";
}

const bool g_enabled = ReadEnabled();

__attribute__((always_inline)) inline uint32_t PhysHostOffset(uint32_t addr) {
#if defined(REX_PHYSICAL_OFFSET_IN_CODE) && REX_PHYSICAL_OFFSET_IN_CODE
  return addr >= 0xE0000000u ? 0x1000u : 0u;
#else
  (void)addr;
  return 0u;
#endif
}

#if defined(DOA4_ROLLBACK)
__attribute__((always_inline)) inline void RbCheckPages(const uint8_t* base, uint32_t addr, uint32_t len) {
  const uint8_t* map = base - 0x100000;
  const uint32_t first = addr >> 12;
  const uint32_t last = (addr + len - 1u) >> 12;
  if (__builtin_expect(first == last, 1)) {
    if (__builtin_expect(map[first] != 0, 0)) {
      rex_savestate_miss(addr, len);
    }
    return;
  }
  for (uint32_t p = first; p <= last; ++p) {
    if (__builtin_expect(map[p] != 0, 0)) {
      rex_savestate_miss(p << 12, 1u);
    }
  }
}
#endif

}  // namespace

// XDK CRT memcpy(r3 = dst, r4 = src, r5 = len) -> r3 = dst.
// Original spills r3 to -8(r1) at entry and reloads it at exit.
REX_HOOK_RAW(sub_82A02E70) {
  const uint32_t dst = ctx.r3.u32;
  const uint32_t src = ctx.r4.u32;
  const uint32_t len = ctx.r5.u32;
  const uint32_t r1 = ctx.r1.u32;
  const uint64_t dst_end = static_cast<uint64_t>(dst) + len;
  const uint64_t src_end = static_cast<uint64_t>(src) + len;
#if defined(REX_PHYSICAL_OFFSET_IN_CODE) && REX_PHYSICAL_OFFSET_IN_CODE
  const bool cross_e0 = (dst < 0xE0000000u && dst_end > 0xE0000000u) || (src < 0xE0000000u && src_end > 0xE0000000u) ||
                        r1 == 0xE0000000u;
#else
  const bool cross_e0 = false;
#endif
  if (__builtin_expect(!g_enabled || r1 < 8u || ((dst_end | src_end) > 0x100000000ull) || cross_e0, 0)) {
    __imp__sub_82A02E70(ctx, base);
    return;
  }
  if (__builtin_expect(len != 0u && dst != src, 1)) {
    // Original memcpy copies forward (low-to-high); reject any overlapping range.
    const uint32_t diff = dst - src;
    if (__builtin_expect(diff < len || (0u - diff) < len, 0)) {
      __imp__sub_82A02E70(ctx, base);
      return;
    }
#if defined(DOA4_ROLLBACK)
    RbCheckPages(base, dst, len);
#endif
    std::memcpy(base + dst + PhysHostOffset(dst), base + src + PhysHostOffset(src), len);
  }
  const uint32_t spill_ea = r1 - 8u;
  const uint64_t swapped = __builtin_bswap64(ctx.r3.u64);
  std::memcpy(base + spill_ea + PhysHostOffset(spill_ea), &swapped, sizeof(swapped));
}

// XDK CRT memset(r3 = dst, r4 = byte, r5 = len) -> r3 = dst.
REX_HOOK_RAW(sub_82A03370) {
  const uint32_t dst = ctx.r3.u32;
  const uint8_t val = ctx.r4.u8;
  const uint32_t len = ctx.r5.u32;
  const uint64_t dst_end = static_cast<uint64_t>(dst) + len;
#if defined(REX_PHYSICAL_OFFSET_IN_CODE) && REX_PHYSICAL_OFFSET_IN_CODE
  const bool cross_e0 = dst < 0xE0000000u && dst_end > 0xE0000000u;
#else
  const bool cross_e0 = false;
#endif
  if (__builtin_expect(!g_enabled || dst_end > 0x100000000ull || cross_e0, 0)) {
    __imp__sub_82A03370(ctx, base);
    return;
  }
  if (__builtin_expect(len != 0u, 1)) {
#if defined(DOA4_ROLLBACK)
    RbCheckPages(base, dst, len);
#endif
    std::memset(base + dst + PhysHostOffset(dst), val, len);
  }
}
