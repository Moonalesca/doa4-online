// The guest call chain (rollback savestate core, Stage 3, T12; plan G2-I, ruling H3): the return addresses of the
// calling guest code, walked from a stack pointer through the PowerPC back chain. Pure: no SDK, no generated code; the
// rollback exe passes a reader of guest memory, the host test (tests/host/rb_chain_host_test.cpp) a hand-built stack.
// The walk is m4's (sdk-sc/src/system/m4_trace.cpp:118-137, Walk), not tarball/doa4-recomp's CallChain
// (runtime/guest_memory.cpp:323-342): ours is bounded by the stack's [lo, hi) on purpose, so a wild back pointer cannot
// walk into another stack.

#pragma once

#include <cstddef>
#include <cstdint>

namespace doa4::rb {

// Reads the big-endian 32-bit word at a guest address into *out; false = unreadable (the walk stops there).
using ReadBe32 = bool (*)(uint32_t guest_address, uint32_t* out);

// The guest image's code range: a return address outside it ends the walk.
inline constexpr uint32_t kGuestCodeLo = 0x82000000u;
inline constexpr uint32_t kGuestCodeHi = 0x84000000u;  // exclusive

// Writes the chain to out[0..n) and returns n (at most max; 0 only when max is 0 or out is null).
// out[0] = lr always. Then, when r1 lies in [lo, hi): per frame, from sp = r1, read bp = [sp] and stop on an unreadable
// word, bp == 0, bp not 4-aligned, bp <= sp, bp outside [lo, hi), or bp - 8 below lo; read ra = [bp - 8] and stop on an
// unreadable word or ra outside [kGuestCodeLo, kGuestCodeHi); else out[n++] = ra and sp = bp, until n == max.
// Every word read lies at an address in [lo, hi) (sp, then bp - 8 with bp - 8 >= lo and bp < hi). A null reader gives
// out[0] = lr alone.
size_t GuestCallChain(ReadBe32 read, uint32_t lr, uint32_t r1, uint32_t lo, uint32_t hi, uint32_t* out, size_t max);

// The chain's depth at a heap hook: lr plus 16 frames, as theirs (tarball/doa4-recomp runtime/netplay/heaps.cpp:93-94:
// lr, then up to 16 saved return addresses; T12 review M3, ruling K5).
inline constexpr size_t kChainMax = 17;

// H3 (T12 fix 1, ruling K4): the stack r1 lies in, read through `read`. The KTHREAD is [r13 + 256] (the PCR's current
// thread, as DoFiberSwap reads it); its stack is [[KTHREAD + 0x60], [KTHREAD + 0x5C]) (limit, base: the SDK's
// xthread.h:221-222, written by xthread.cpp:218-219 from stack_limit_ / stack_base_), taken when limit < base and r1
// lies in it; else the fiber word [KTHREAD + 0x164] names a fiber record whose stack is [[rec + 12], [rec + 4])
// (written by the guest CreateFiber sub_827924A0 and ConvertThreadToFiber sub_827923C0), taken when lo < hi and r1
// lies in it; else none. The KTHREAD and fiber-record words must be 4-aligned and at or above 0x10000 (not in a null
// pointer's page) or they are refused; a fiber word of 0 is none. On true, *lo and *hi are set; on false they are
// untouched.
bool StackBounds(ReadBe32 read, uint32_t r13, uint32_t r1, uint32_t* lo, uint32_t* hi);

// The chain at a heap hook: GuestCallChain inside StackBounds' stack, or out[0] = lr alone when StackBounds finds none.
size_t HookCallChain(ReadBe32 read, uint32_t lr, uint32_t r1, uint32_t r13, uint32_t* out, size_t max);

}  // namespace doa4::rb
