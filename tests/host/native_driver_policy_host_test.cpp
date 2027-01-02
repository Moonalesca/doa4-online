// Host test for the SDK's native graphics driver & main-thread presentation policy
// (sdk src/gpu/native_driver_policy.h). Built and run by run_native_driver_policy_test.bat.

#include <gpu/native_driver_policy.h>

#include <cstdint>
#include <cstdio>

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

using rex::GraphicsFamily;
using rex::gpu::native_policy::AcceptsGraphicsDriver;
using rex::gpu::native_policy::OnRunSleepMs;
using rex::gpu::native_policy::RunFrameWaitTimeoutMs;
using rex::gpu::native_policy::ShouldSpawnPresentThread;
using rex::gpu::native_policy::UsesNullRegisterFallback;

// Verify constexpr usability at compile time.
static_assert(AcceptsGraphicsDriver(GraphicsFamily::kXenos, true));
static_assert(!AcceptsGraphicsDriver(GraphicsFamily::kXenos, false));
static_assert(AcceptsGraphicsDriver(GraphicsFamily::kAny, true));
static_assert(AcceptsGraphicsDriver(GraphicsFamily::kAny, false));
static_assert(!AcceptsGraphicsDriver(GraphicsFamily::kNone, false));
static_assert(!AcceptsGraphicsDriver(GraphicsFamily::kNone, true));

static_assert(UsesNullRegisterFallback(false));
static_assert(!UsesNullRegisterFallback(true));

static_assert(RunFrameWaitTimeoutMs(false, 16) == 16u);
static_assert(RunFrameWaitTimeoutMs(false, 32) == 32u);
static_assert(RunFrameWaitTimeoutMs(true, 32) == 16u);
static_assert(RunFrameWaitTimeoutMs(true, 16) == 16u);
static_assert(RunFrameWaitTimeoutMs(true, 8) == 8u);
static_assert(RunFrameWaitTimeoutMs(true, 1) == 1u);
static_assert(RunFrameWaitTimeoutMs(true, 0) == 0u);

static_assert(!ShouldSpawnPresentThread(false, false));
static_assert(!ShouldSpawnPresentThread(false, true));
static_assert(ShouldSpawnPresentThread(true, false));
static_assert(!ShouldSpawnPresentThread(true, true));

static_assert(OnRunSleepMs(false, false) == 1u);
static_assert(OnRunSleepMs(false, true) == 1u);
static_assert(OnRunSleepMs(true, true) == 0u);
static_assert(OnRunSleepMs(true, false) == 0u);

static void TestAcceptsGraphicsDriver() {
  CHECK(AcceptsGraphicsDriver(GraphicsFamily::kXenos, true) == true);
  CHECK(AcceptsGraphicsDriver(GraphicsFamily::kXenos, false) == false);
  CHECK(AcceptsGraphicsDriver(GraphicsFamily::kAny, true) == true);
  CHECK(AcceptsGraphicsDriver(GraphicsFamily::kAny, false) == true);
  CHECK(AcceptsGraphicsDriver(GraphicsFamily::kNone, false) == false);
  CHECK(AcceptsGraphicsDriver(GraphicsFamily::kNone, true) == false);
}

static void TestUsesNullRegisterFallback() {
  // Covers both driver == nullptr and native driver with xenos == nullptr.
  CHECK(UsesNullRegisterFallback(false) == true);
  CHECK(UsesNullRegisterFallback(true) == false);
}

static void TestRunFrameWaitTimeoutMs() {
  CHECK(RunFrameWaitTimeoutMs(false, 16) == 16u);
  CHECK(RunFrameWaitTimeoutMs(false, 32) == 32u);
  CHECK(RunFrameWaitTimeoutMs(true, 32) == 16u);
  CHECK(RunFrameWaitTimeoutMs(true, 16) == 16u);
  CHECK(RunFrameWaitTimeoutMs(true, 8) == 8u);
  CHECK(RunFrameWaitTimeoutMs(true, 0) == 0u);
  CHECK(RunFrameWaitTimeoutMs(false, 0) == 0u);
  CHECK(RunFrameWaitTimeoutMs(true, 1) == 1u);
}

static void TestShouldSpawnPresentThread() {
  CHECK(ShouldSpawnPresentThread(false, false) == false);
  CHECK(ShouldSpawnPresentThread(false, true) == false);
  CHECK(ShouldSpawnPresentThread(true, false) == true);
  CHECK(ShouldSpawnPresentThread(true, true) == false);
}

static void TestOnRunSleepMs() {
  // Non-main-thread drivers (Xenos) keep the original 1 ms App::OnRun() sleep.
  CHECK(OnRunSleepMs(false, false) == 1u);
  CHECK(OnRunSleepMs(false, true) == 1u);
  // Main-thread present relies on RunFrameWaitTimeoutMs (16 ms SDL_WaitEventTimeout) and never
  // adds a post-skip sleep that would delay WakeUiLoop() after unrelated input/window events.
  CHECK(OnRunSleepMs(true, true) == 0u);
  CHECK(OnRunSleepMs(true, false) == 0u);
}

int main() {
  TestAcceptsGraphicsDriver();
  TestUsesNullRegisterFallback();
  TestRunFrameWaitTimeoutMs();
  TestShouldSpawnPresentThread();
  TestOnRunSleepMs();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
