// D3DDevice_SetTexture (sub_8274EB20) stale/corrupt D3DTexture descriptor guard (src/doa4_texture_guard.h).
// Reads guest memory through rex::memory::GuestPtr because .tpr texture descriptors live in the vE physical view
// (0xE0000000+, which has a 0x1000 host offset on Windows).

#include <atomic>
#include <cstdint>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_texture_guard.h"

extern "C" {
REX_EXTERN(__imp__sub_8274EB20);
}

namespace {
namespace tg = doa4::texture_guard;

inline uint32_t ReadGuestBe32(uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(rex::memory::GuestPtr(base, addr));
}

std::atomic<uint64_t> g_rejected_count{0};
}  // namespace

REX_HOOK_RAW(sub_8274EB20) {
  const uint32_t tex = ctx.r5.u32;
  if (tex != 0u) {
    tg::Verdict verdict = tg::Verdict::kOk;
    uint32_t common = 0, d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0;
    if (!tg::AddressPlausible(tex)) {
      verdict = tg::Verdict::kBadAddress;
    } else {
      common = ReadGuestBe32(base, tex + 0u);
      d0 = ReadGuestBe32(base, tex + 16u);
      d1 = ReadGuestBe32(base, tex + 20u);
      d2 = ReadGuestBe32(base, tex + 24u);
      d5 = ReadGuestBe32(base, tex + 36u);
      verdict = tg::ValidateDescriptor(common, d0, d1, d2, d5);
    }
    if (verdict != tg::Verdict::kOk) {
      const uint64_t n = g_rejected_count.fetch_add(1, std::memory_order_relaxed) + 1;
      if (n <= 16 || n % 256 == 0) {
        if (verdict != tg::Verdict::kBadAddress) {
          d3 = ReadGuestBe32(base, tex + 28u);
          d4 = ReadGuestBe32(base, tex + 32u);
        }
        REXLOG_WARN(
            "[doa4][TEXGUARD] rejected corrupt D3DTexture ({}) #{} at SetTexture(sampler={}, tex={:#010x}, "
            "lr={:#010x}): common={:#010x} fetch=({:08X} {:08X} {:08X} {:08X} {:08X} {:08X}); unbinding sampler",
            tg::VerdictName(verdict), n, ctx.r4.u32, tex, uint32_t(ctx.lr), common, d0, d1, d2, d3, d4, d5);
      }
      // Take the r5 == 0 unbind path so the previous valid texture is unbound cleanly without mutating *(tex + 0)
      // or submitting garbage fetch constants to the GPU.
      ctx.r5.u64 = 0;
    }
  }
  __imp__sub_8274EB20(ctx, base);
}
