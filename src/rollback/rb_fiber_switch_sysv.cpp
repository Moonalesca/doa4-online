// The System V x86-64 stack switch for the rollback exe's flows (rollback savestate core, Stage 3, T13; design 2 and
// 6.7; census B9; plan M16; ledger R166). Compiled by NO build of this plan: written so a later Linux rollback build
// starts from the right saved set. No #include (a syntax check with --target=x86_64-linux-gnu needs no sysroot):
// the types are the compiler's own __UINTPTR_TYPE__ / __SIZE_TYPE__.
//
// After tarball/doa4-recomp runtime/game/fibers.cpp :110-157 (GPL-3.0, commit 6f21122), with the System V saved set.
//
// The saved set, from the System V AMD64 psABI 1.0 (March 12, 2025), Figure 3.4 "Register Usage", page 27 (the
// "callee saved" column), quoted:
//   %rbx     callee-saved register                                      Yes
//   %rsp     stack pointer                                              Yes
//   %rbp     callee-saved register; optionally used as frame pointer    Yes
//   %r12-%r14  callee-saved registers                                   Yes
//   %r15     callee-saved register; optionally used as GOT base pointer Yes
//   %r16-%r31  temporary registers                                      No
//   %xmm0-%xmm1 / %xmm2-%xmm7 / %xmm8-%xmm15 / %xmm16-%xmm31  (argument / temporary registers)  No
//   %fs      thread pointer                                             Yes
//   mxcsr    SSE2 control and status word                               partial
//   x87 CW   x87 control word                                           Yes
// and 3.2.1: "The control bits of the MXCSR register are callee-saved (preserved across calls), while the status bits
// are caller-saved (not preserved). The x87 status word register is caller-saved, whereas the x87 control word is
// callee-saved."
// So: push rbp rbx r12-r15; keep MXCSR (stmxcsr stores all 32 bits; the control bits are the ones that must survive)
// and the x87 control word; no xmm register (all temporary). %fs is the thread pointer: a switch between flows of one
// thread never touches it. Arguments: from_rsp in %rdi, to_rsp in %rsi.
//
// The frame left on a suspended stack, from the saved rsp up: MXCSR (0), the x87 control word (4), pad (6-7), r15 (8)
// ... rbp (48), the return address (56).

namespace doa4::rb {

inline constexpr __SIZE_TYPE__ kSwitchPushesSysV = 6;   // rbp rbx r12 r13 r14 r15
inline constexpr __SIZE_TYPE__ kSwitchReserveSysV = 8;  // MXCSR, the control word, pad
inline constexpr __SIZE_TYPE__ kSavedMxcsrSysV = 0, kSavedControlWordSysV = 4, kSavedReturnSysV = 56,
                               kSavedSizeSysV = 64;
static_assert(kSavedReturnSysV == kSwitchReserveSysV + 8 * kSwitchPushesSysV, "the return address sits above the pushes");
static_assert(kSavedSizeSysV == kSavedReturnSysV + 8, "the frame ends with the return address");
static_assert(kSavedSizeSysV % 16 == 0, "a call's rsp (8 mod 16 at entry) is 0 mod 16 once the frame is pushed");
// A new flow's initial frame: after the retq into its start function, rsp = base - kStartRspBelowBaseSysV, 8 mod 16
// as at any function entry, the slot there (the start function's return address) 0. System V has no home area; its
// red zone lies below rsp.
inline constexpr __SIZE_TYPE__ kStartRspBelowBaseSysV = 8;
static_assert(kStartRspBelowBaseSysV % 16 == 8, "rsp is 8 mod 16 at the start function's entry");

}  // namespace doa4::rb

extern "C" __attribute__((naked)) void doa4_rb_switch_stacks_sysv(__UINTPTR_TYPE__* /*from_rsp: rdi*/,
                                                                  __UINTPTR_TYPE__ /*to_rsp: rsi*/) {
  __asm__ volatile(
      "pushq %rbp\n\t"
      "pushq %rbx\n\t"
      "pushq %r12\n\t"
      "pushq %r13\n\t"
      "pushq %r14\n\t"
      "pushq %r15\n\t"
      "subq $8, %rsp\n\t"
      "stmxcsr 0(%rsp)\n\t"
      "fnstcw 4(%rsp)\n\t"
      "movq %rsp, (%rdi)\n\t"
      "movq %rsi, %rsp\n\t"
      "ldmxcsr 0(%rsp)\n\t"
      "fldcw 4(%rsp)\n\t"
      "addq $8, %rsp\n\t"
      "popq %r15\n\t"
      "popq %r14\n\t"
      "popq %r13\n\t"
      "popq %r12\n\t"
      "popq %rbx\n\t"
      "popq %rbp\n\t"
      "retq\n\t");
}

#if !defined(_WIN32)
extern "C" void doa4_rb_switch_stacks(__UINTPTR_TYPE__* from_rsp, __UINTPTR_TYPE__ to_rsp)
    __attribute__((alias("doa4_rb_switch_stacks_sysv")));
#endif
