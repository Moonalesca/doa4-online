// The Windows x64 stack switch of the rollback exe's flows (rollback savestate core, Stage 3, T13; design 6.7; census
// T3; ledger R166). Rollback target only (dead_or_alive_4_rb); its System V sibling is rb_fiber_switch_sysv.cpp (no
// build compiles it). Built by clang (the product's clang++ GNU driver and the host runner's clang-cl both build a
// naked x64 function with a basic asm body; MSVC's cl does not, and no build here uses it).
//
// After tarball/doa4-recomp runtime/game/fibers.cpp :110-157 (GPL-3.0, commit 6f21122).
//
// doa4_rb_switch_stacks(from_rsp: rcx, to_rsp: rdx) saves every register the Windows x64 convention makes
// callee-saved: rbp rbx rsi rdi r12-r15 (pushed), xmm6-xmm15 (movdqu into the 168-byte reserve), MXCSR (stmxcsr: all
// 32 bits; its control bits are what must survive a call) and the x87 control word (fnstcw); stores rsp through rcx;
// loads rsp from rdx; restores the target's set in mirror order; and returns on the target's stack (into the
// target's own call of this routine, or into FlowStart for a flow's first run). The frame it leaves is described by
// kSavedMxcsr, kSavedControlWord, kSavedReturn and kSavedSize in rb_fiber.h.
// R30 / R31 (APX) are not saved: no APX target here (census B10, -march=x86-64-v2).

#include "rb_fiber.h"

static_assert(doa4::rb::kSwitchPushes == 8 && doa4::rb::kSwitchReserve == 168,
              "the asm below pushes 8 registers and reserves 168 bytes");

extern "C" __attribute__((naked)) void doa4_rb_switch_stacks(uintptr_t* /*from_rsp: rcx*/, uintptr_t /*to_rsp: rdx*/) {
  __asm__ volatile(
      "pushq %rbp\n\t"
      "pushq %rbx\n\t"
      "pushq %rsi\n\t"
      "pushq %rdi\n\t"
      "pushq %r12\n\t"
      "pushq %r13\n\t"
      "pushq %r14\n\t"
      "pushq %r15\n\t"
      "subq $168, %rsp\n\t"
      "movdqu %xmm6, 0(%rsp)\n\t"
      "movdqu %xmm7, 16(%rsp)\n\t"
      "movdqu %xmm8, 32(%rsp)\n\t"
      "movdqu %xmm9, 48(%rsp)\n\t"
      "movdqu %xmm10, 64(%rsp)\n\t"
      "movdqu %xmm11, 80(%rsp)\n\t"
      "movdqu %xmm12, 96(%rsp)\n\t"
      "movdqu %xmm13, 112(%rsp)\n\t"
      "movdqu %xmm14, 128(%rsp)\n\t"
      "movdqu %xmm15, 144(%rsp)\n\t"
      "stmxcsr 160(%rsp)\n\t"
      "fnstcw 164(%rsp)\n\t"
      "movq %rsp, (%rcx)\n\t"
      "movq %rdx, %rsp\n\t"
      "ldmxcsr 160(%rsp)\n\t"
      "fldcw 164(%rsp)\n\t"
      "movdqu 0(%rsp), %xmm6\n\t"
      "movdqu 16(%rsp), %xmm7\n\t"
      "movdqu 32(%rsp), %xmm8\n\t"
      "movdqu 48(%rsp), %xmm9\n\t"
      "movdqu 64(%rsp), %xmm10\n\t"
      "movdqu 80(%rsp), %xmm11\n\t"
      "movdqu 96(%rsp), %xmm12\n\t"
      "movdqu 112(%rsp), %xmm13\n\t"
      "movdqu 128(%rsp), %xmm14\n\t"
      "movdqu 144(%rsp), %xmm15\n\t"
      "addq $168, %rsp\n\t"
      "popq %r15\n\t"
      "popq %r14\n\t"
      "popq %r13\n\t"
      "popq %r12\n\t"
      "popq %rdi\n\t"
      "popq %rsi\n\t"
      "popq %rbx\n\t"
      "popq %rbp\n\t"
      "retq\n\t");
}
