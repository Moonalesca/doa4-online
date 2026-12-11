// Host test for doa4::ZeroUninitializedThreadRegisters (src/doa4_thread_init.h).
// Built and run by run_thread_init_test.bat and posix_manifest.txt.

#include "../../src/doa4_thread_init.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <new>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace {

union FakeRegister {
  int8_t s8;
  uint64_t u64;
};

struct FakeContext {
  FakeRegister r3;
  FakeRegister r0, r1, r2;
  FakeRegister r4, r5, r6, r7, r8, r9, r10, r11, r12, r13;
  FakeRegister r14, r15, r16, r17, r18, r19, r20, r21, r22;
  FakeRegister r23, r24, r25, r26, r27, r28, r29, r30, r31;
  uint64_t lr;
  FakeRegister ctr;
  FakeRegister reserved;
  uint32_t msr = 0x200A000u;
  FakeRegister f0, f1, f2, f3, f4, f5, f6, f7;
  FakeRegister f8, f9, f10, f11, f12, f13, f14, f15;
  FakeRegister f16, f17, f18, f19, f20, f21, f22, f23;
  FakeRegister f24, f25, f26, f27, f28, f29, f30, f31;
};

void CheckAllZeroExcept(const FakeContext& c, uint64_t exp_r1, uint64_t exp_r3, uint64_t exp_r4, uint64_t exp_r13) {
  CHECK(c.r0.u64 == 0);
  CHECK(c.r1.u64 == exp_r1);
  CHECK(c.r2.u64 == 0);
  CHECK(c.r3.u64 == exp_r3);
  CHECK(c.r4.u64 == exp_r4);
  CHECK(c.r5.u64 == 0);
  CHECK(c.r6.u64 == 0);
  CHECK(c.r7.u64 == 0);
  CHECK(c.r8.u64 == 0);
  CHECK(c.r9.u64 == 0);
  CHECK(c.r10.u64 == 0);
  CHECK(c.r11.u64 == 0);
  CHECK(c.r12.u64 == 0);
  CHECK(c.r13.u64 == exp_r13);
  CHECK(c.r14.u64 == 0);
  CHECK(c.r15.u64 == 0);
  CHECK(c.r16.u64 == 0);
  CHECK(c.r17.u64 == 0);
  CHECK(c.r18.u64 == 0);
  CHECK(c.r19.u64 == 0);
  CHECK(c.r20.u64 == 0);
  CHECK(c.r21.u64 == 0);
  CHECK(c.r22.u64 == 0);
  CHECK(c.r23.u64 == 0);
  CHECK(c.r24.u64 == 0);
  CHECK(c.r25.u64 == 0);
  CHECK(c.r26.u64 == 0);
  CHECK(c.r27.u64 == 0);
  CHECK(c.r28.u64 == 0);
  CHECK(c.r29.u64 == 0);
  CHECK(c.r30.u64 == 0);
  CHECK(c.r31.u64 == 0);
  CHECK(c.ctr.u64 == 0);
  CHECK(c.reserved.u64 == 0);
  CHECK(c.msr == 0x200A000u);
  CHECK(c.f0.u64 == 0 && c.f1.u64 == 0 && c.f2.u64 == 0 && c.f3.u64 == 0);
  CHECK(c.f4.u64 == 0 && c.f5.u64 == 0 && c.f6.u64 == 0 && c.f7.u64 == 0);
  CHECK(c.f8.u64 == 0 && c.f9.u64 == 0 && c.f10.u64 == 0 && c.f11.u64 == 0);
  CHECK(c.f12.u64 == 0 && c.f13.u64 == 0 && c.f14.u64 == 0 && c.f15.u64 == 0);
  CHECK(c.f16.u64 == 0 && c.f17.u64 == 0 && c.f18.u64 == 0 && c.f19.u64 == 0);
  CHECK(c.f20.u64 == 0 && c.f21.u64 == 0 && c.f22.u64 == 0 && c.f23.u64 == 0);
  CHECK(c.f24.u64 == 0 && c.f25.u64 == 0 && c.f26.u64 == 0 && c.f27.u64 == 0);
  CHECK(c.f28.u64 == 0 && c.f29.u64 == 0 && c.f30.u64 == 0 && c.f31.u64 == 0);
}

void TestMainThreadEntry() {
  alignas(FakeContext) unsigned char storage[sizeof(FakeContext)];
  std::memset(storage, 0xA5, sizeof(storage));
  auto* ctx = new (storage) FakeContext{};
  ctx->r1.u64 = 0x7017FD00u;
  ctx->r3.u64 = 0x11223344u;
  ctx->r13.u64 = 0x00001000u;
  ctx->lr = 0x827929B0u;

  doa4::ZeroUninitializedThreadRegisters(*ctx, 1);

  CheckAllZeroExcept(*ctx, 0x7017FD00u, 0x11223344u, 0u, 0x00001000u);
  CHECK(ctx->lr == 0x827929B0u);
}

void TestXapiThreadEntry() {
  alignas(FakeContext) unsigned char storage[sizeof(FakeContext)];
  std::memset(storage, 0x5A, sizeof(storage));
  auto* ctx = new (storage) FakeContext{};
  ctx->r1.u64 = 0x70200000u;
  ctx->r3.u64 = 0x824F1234u;
  ctx->r4.u64 = 0x83004000u;
  ctx->r13.u64 = 0x00002000u;

  doa4::ZeroUninitializedThreadRegisters(*ctx, 2);

  CheckAllZeroExcept(*ctx, 0x70200000u, 0x824F1234u, 0x83004000u, 0x00002000u);
}

}  // namespace

int main() {
  TestMainThreadEntry();
  TestXapiThreadEntry();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
