// Darwin ARM64 rollback flows. Keep the frame in sync with rb_fiber.h.
// x18 is platform-reserved. AAPCS64 preserves only the low halves of v8-v15.
#include "rb_fiber.h"

static_assert(doa4::rb::kSavedSize == 176 && doa4::rb::kSavedReturn == 168);
extern "C" __attribute__((naked)) void doa4_rb_switch_stacks(uintptr_t*, uintptr_t) {
  __asm__ volatile(
      "sub sp, sp, #176\n"
      "mrs x9, fpcr\n"
      "mrs x10, fpsr\n"
      "stp x9, x10, [sp]\n"
      "stp d8, d9, [sp, #16]\n"
      "stp d10, d11, [sp, #32]\n"
      "stp d12, d13, [sp, #48]\n"
      "stp d14, d15, [sp, #64]\n"
      "stp x19, x20, [sp, #80]\n"
      "stp x21, x22, [sp, #96]\n"
      "stp x23, x24, [sp, #112]\n"
      "stp x25, x26, [sp, #128]\n"
      "stp x27, x28, [sp, #144]\n"
      "stp x29, x30, [sp, #160]\n"
      "mov x9, sp\n"
      "str x9, [x0]\n"
      "mov sp, x1\n"
      "ldp x9, x10, [sp]\n"
      "msr fpcr, x9\n"
      "msr fpsr, x10\n"
      "ldp d8, d9, [sp, #16]\n"
      "ldp d10, d11, [sp, #32]\n"
      "ldp d12, d13, [sp, #48]\n"
      "ldp d14, d15, [sp, #64]\n"
      "ldp x19, x20, [sp, #80]\n"
      "ldp x21, x22, [sp, #96]\n"
      "ldp x23, x24, [sp, #112]\n"
      "ldp x25, x26, [sp, #128]\n"
      "ldp x27, x28, [sp, #144]\n"
      "ldp x29, x30, [sp, #160]\n"
      "add sp, sp, #176\n"
      "ret\n");
}
