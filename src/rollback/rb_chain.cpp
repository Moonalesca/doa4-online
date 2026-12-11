// The guest call chain (rollback savestate core, Stage 3, T12; ruling H3): m4's walk
// (sdk-sc/src/system/m4_trace.cpp:118-137), with the depth a parameter, and the stack bounds at a heap hook (moved here
// from rb_heap.cpp in T12 fix 1, ruling K4). Pure; see rb_chain.h.

#include "rb_chain.h"

namespace doa4::rb {

size_t GuestCallChain(ReadBe32 read, uint32_t lr, uint32_t r1, uint32_t lo, uint32_t hi, uint32_t* out, size_t max) {
  if (out == nullptr || max == 0) return 0;
  size_t n = 0;
  out[n++] = lr;
  if (read == nullptr) return n;
  uint32_t sp = r1;
  if (sp < lo || sp >= hi) return n;
  while (n < max) {
    uint32_t bp = 0;
    if (!read(sp, &bp)) break;
    // bp - 8 below lo, written as bp - lo < 8 (bp >= lo holds here), so a bp below 8 cannot wrap past the test.
    if (bp == 0 || (bp & 3u) != 0 || bp <= sp || bp < lo || bp >= hi || bp - lo < 8u) break;
    uint32_t ra = 0;
    if (!read(bp - 8u, &ra)) break;
    if (ra < kGuestCodeLo || ra >= kGuestCodeHi) break;
    out[n++] = ra;
    sp = bp;
  }
  return n;
}

namespace {

// A guest pointer StackBounds follows: 4-aligned and not in the first 64 KiB (a null pointer's page).
bool GuestWordPointer(uint32_t v) { return (v & 3u) == 0 && v >= 0x10000u; }

}  // namespace

bool StackBounds(ReadBe32 read, uint32_t r13, uint32_t r1, uint32_t* lo, uint32_t* hi) {
  if (read == nullptr || lo == nullptr || hi == nullptr) return false;
  uint32_t kthread = 0;
  if (!read(r13 + 256u, &kthread) || !GuestWordPointer(kthread)) return false;
  uint32_t stack_base = 0, stack_limit = 0;
  if (read(kthread + 0x5Cu, &stack_base) && read(kthread + 0x60u, &stack_limit) && stack_limit < stack_base &&
      r1 >= stack_limit && r1 < stack_base) {
    *lo = stack_limit;
    *hi = stack_base;
    return true;
  }
  uint32_t fiber = 0, fiber_lo = 0, fiber_hi = 0;
  if (!read(kthread + 0x164u, &fiber) || fiber == 0 || !GuestWordPointer(fiber)) return false;
  if (!read(fiber + 12u, &fiber_lo) || !read(fiber + 4u, &fiber_hi)) return false;
  if (!(fiber_lo < fiber_hi) || r1 < fiber_lo || r1 >= fiber_hi) return false;
  *lo = fiber_lo;
  *hi = fiber_hi;
  return true;
}

size_t HookCallChain(ReadBe32 read, uint32_t lr, uint32_t r1, uint32_t r13, uint32_t* out, size_t max) {
  uint32_t lo = 0, hi = 0;
  if (StackBounds(read, r13, r1, &lo, &hi)) return GuestCallChain(read, lr, r1, lo, hi, out, max);
  if (out == nullptr || max == 0) return 0;
  out[0] = lr;
  return 1;
}

}  // namespace doa4::rb
