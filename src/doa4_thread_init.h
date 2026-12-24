#pragma once

namespace doa4 {

// Zero every 64-bit PPCRegister in a freshly constructed guest thread context
// except the stack pointer (r1), PCR pointer (r13), and the first `keep_args`
// integer argument registers (r3..r10).
//
// Why: rex::ppc::Register is a union whose first member is i8 s8 (1 byte).
// Because PPCContext has default member initializers, ThreadState's
// `context_storage_{}` performs aggregate initialization and only zeroes byte 0
// of each PPCRegister, leaving bytes 1..7 with stale host heap memory.
// During CRT static initialization, earlier initializers spill callee-saved
// r24..r27 via std onto the guest stack, and sub_82AAFD88 -> sub_82671388
// (stageobj_InitHazardBodyDefaultsT30) copies 400 bytes of uninitialized stack
// into all 24 stage_HazardBodyPoolT30 records at 0x834C1F50..0x834C59D0
// (0x834C2020+), leaking host heap bytes into guest .data and causing frame-0 /
// frame-33 netplay sweep desyncs.
template <typename Context>
inline void ZeroUninitializedThreadRegisters(Context& ctx, int keep_args) noexcept {
  ctx.r0.u64 = 0;
  // r1 is the guest stack pointer.
  ctx.r2.u64 = 0;
  if (keep_args < 1) ctx.r3.u64 = 0;
  if (keep_args < 2) ctx.r4.u64 = 0;
  if (keep_args < 3) ctx.r5.u64 = 0;
  if (keep_args < 4) ctx.r6.u64 = 0;
  if (keep_args < 5) ctx.r7.u64 = 0;
  if (keep_args < 6) ctx.r8.u64 = 0;
  if (keep_args < 7) ctx.r9.u64 = 0;
  if (keep_args < 8) ctx.r10.u64 = 0;
  ctx.r11.u64 = 0;
  ctx.r12.u64 = 0;
  // r13 is the guest PCR pointer.
  ctx.r14.u64 = 0;
  ctx.r15.u64 = 0;
  ctx.r16.u64 = 0;
  ctx.r17.u64 = 0;
  ctx.r18.u64 = 0;
  ctx.r19.u64 = 0;
  ctx.r20.u64 = 0;
  ctx.r21.u64 = 0;
  ctx.r22.u64 = 0;
  ctx.r23.u64 = 0;
  ctx.r24.u64 = 0;
  ctx.r25.u64 = 0;
  ctx.r26.u64 = 0;
  ctx.r27.u64 = 0;
  ctx.r28.u64 = 0;
  ctx.r29.u64 = 0;
  ctx.r30.u64 = 0;
  ctx.r31.u64 = 0;

  ctx.ctr.u64 = 0;
  ctx.reserved.u64 = 0;

  ctx.f0.u64 = 0;
  ctx.f1.u64 = 0;
  ctx.f2.u64 = 0;
  ctx.f3.u64 = 0;
  ctx.f4.u64 = 0;
  ctx.f5.u64 = 0;
  ctx.f6.u64 = 0;
  ctx.f7.u64 = 0;
  ctx.f8.u64 = 0;
  ctx.f9.u64 = 0;
  ctx.f10.u64 = 0;
  ctx.f11.u64 = 0;
  ctx.f12.u64 = 0;
  ctx.f13.u64 = 0;
  ctx.f14.u64 = 0;
  ctx.f15.u64 = 0;
  ctx.f16.u64 = 0;
  ctx.f17.u64 = 0;
  ctx.f18.u64 = 0;
  ctx.f19.u64 = 0;
  ctx.f20.u64 = 0;
  ctx.f21.u64 = 0;
  ctx.f22.u64 = 0;
  ctx.f23.u64 = 0;
  ctx.f24.u64 = 0;
  ctx.f25.u64 = 0;
  ctx.f26.u64 = 0;
  ctx.f27.u64 = 0;
  ctx.f28.u64 = 0;
  ctx.f29.u64 = 0;
  ctx.f30.u64 = 0;
  ctx.f31.u64 = 0;
}

}  // namespace doa4
