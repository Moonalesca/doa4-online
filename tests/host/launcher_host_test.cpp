// Host test for src/doa4_launcher.h (issue #27, RecompLauncher support): the detector reads RECOMPLAUNCHER's value and
// only the exact text "1" means "started by RecompLauncher"; the text the updater answers with is pinned. Portable:
// standard C++ and the header only, so the same file runs on Windows (run_launcher_test.bat) and on Linux (the Linux
// job). No files, no environment: the value is passed in.

#include <cstdio>
#include <string>

#include "../../src/doa4_launcher.h"

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace la = doa4::launcher;

static void TestDetected() {
  CHECK(la::Detected("1") == true);
  CHECK(la::Detected(nullptr) == false);  // the variable is not set
  CHECK(la::Detected("") == false);       // set to nothing (how a variable is cleared on Windows)
  CHECK(la::Detected("0") == false);
  CHECK(la::Detected("true") == false);   // exact compare: no other spelling counts
  CHECK(la::Detected(" 1") == false);     // no trimming
  CHECK(la::Detected("1 ") == false);
  CHECK(la::Detected("11") == false);     // not a prefix match
  CHECK(la::Detected("10") == false);
}

static void TestText() {
  CHECK(std::string(la::kUpdatesText) == "Updates come through RecompLauncher.");
}

int main() {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  TestDetected();
  TestText();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
