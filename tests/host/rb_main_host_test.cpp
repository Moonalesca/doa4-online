// Host test of the rollback exe's start (src/rollback/rb_start.h, plan T10 Step 4, rulings R-6) and of
// DOA4_RB_ANNOUNCE (src/rollback/rb_announce.h, R-7). Built by run_rb_main_test.bat with clang-cl, no CMake, no SDK.
// This file includes rb_announce.h WITHOUT DOA4_ROLLBACK (the plain form); rb_main_host_test_rb.cpp, linked into the
// same exe, defines DOA4_ROLLBACK before including it (the rollback form). Both call the stand-in
// rex::savestate::BeforeHostWrite defined here, which records its calls.

#if defined(DOA4_ROLLBACK)
#error "rb_main_host_test.cpp is the plain form's translation unit: build it without DOA4_ROLLBACK"
#endif

#include "../../src/rollback/rb_announce.h"
#include "../../src/rollback/rb_start.h"

#include <cstddef>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      ++g_failures;                                               \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
    }                                                             \
  } while (0)

// ---- the stand-in announce (both translation units call it) ---------------------------------------------------------
namespace rex::savestate {
int g_stand_in_calls = 0;
const void* g_stand_in_pointer = nullptr;
size_t g_stand_in_length = 0;
void BeforeHostWrite(const void* host_pointer, size_t length) {
  ++g_stand_in_calls;
  g_stand_in_pointer = host_pointer;
  g_stand_in_length = length;
}
}  // namespace rex::savestate

// In rb_main_host_test_rb.cpp (DOA4_ROLLBACK defined there): DOA4_RB_ANNOUNCE(p, n) once; *evaluations counts how
// often the argument expressions ran.
void AnnounceRollbackForm(const void* p, size_t n, int* evaluations);
// rb_main_host_test_rb.cpp reports whether its translation unit saw DOA4_ROLLBACK (the vacuity guard of the pair).
bool RollbackFormDefined();

// ---- fakes for the start -------------------------------------------------------------------------------------------
// Stand-ins for Runtime* and KernelState*: distinct pointer types, so an argument swap would not compile and a value
// swap shows in the recorded pointers.
struct FakeRuntime {};
struct FakeKernel {};

struct Record {
  std::vector<std::string> order;
  FakeRuntime* enable_runtime = nullptr;
  FakeKernel* enable_kernel = nullptr;
  FakeRuntime* original_runtime = nullptr;
  FakeKernel* original_kernel = nullptr;
};

using Wrapped = std::function<void(FakeRuntime*, FakeKernel*)>;

Wrapped MakeWrapper(Record* rec, bool enable_result, bool with_original = true) {
  std::function<bool(FakeRuntime*, FakeKernel*)> enable = [rec, enable_result](FakeRuntime* r, FakeKernel* k) {
    rec->order.push_back("enable");
    rec->enable_runtime = r;
    rec->enable_kernel = k;
    return enable_result;
  };
  std::function<void(FakeRuntime*, FakeKernel*)> original;
  if (with_original) {
    original = [rec](FakeRuntime* r, FakeKernel* k) {
      rec->order.push_back("original");
      rec->original_runtime = r;
      rec->original_kernel = k;
    };
  }
  std::function<void()> refused = [rec] { rec->order.push_back("refused"); };
  return doa4::rb::WrapKernelInit<FakeRuntime*, FakeKernel*>(enable, original, refused);
}

static std::string Join(const std::vector<std::string>& v) {
  std::string s;
  for (const auto& e : v) s += (s.empty() ? "" : ",") + e;
  return s;
}

void TestEnableSucceeds() {
  std::printf("group: enable succeeds\n");
  Record rec;
  FakeRuntime runtime;
  FakeKernel kernel;
  Wrapped w = MakeWrapper(&rec, true);
  CHECK(static_cast<bool>(w));
  w(&runtime, &kernel);
  // The enable step exactly once and BEFORE the original; nothing reported.
  CHECK(Join(rec.order) == "enable,original");
  CHECK(rec.enable_runtime == &runtime);
  CHECK(rec.enable_kernel == &kernel);
  // The original gets the same arguments.
  CHECK(rec.original_runtime == &runtime);
  CHECK(rec.original_kernel == &kernel);
}

void TestEnableRefused() {
  std::printf("group: enable refused\n");
  Record rec;
  FakeRuntime runtime;
  FakeKernel kernel;
  Wrapped w = MakeWrapper(&rec, false);
  w(&runtime, &kernel);
  // The enable step once, then the failure reported once; the original NOT called.
  CHECK(Join(rec.order) == "enable,refused");
  CHECK(rec.original_runtime == nullptr && rec.original_kernel == nullptr);
  CHECK(rec.enable_runtime == &runtime);
}

void TestEmptyOriginal() {
  std::printf("group: empty original\n");
  Record rec;
  FakeRuntime runtime;
  FakeKernel kernel;
  Wrapped w = MakeWrapper(&rec, true, false);
  w(&runtime, &kernel);  // must not throw std::bad_function_call
  CHECK(Join(rec.order) == "enable");
}

void TestTwoRuntimes() {
  std::printf("group: arguments passed through, not captured\n");
  // Two calls with different pointers: each call's own arguments reach both callables (a wrapper that kept the
  // first call's arguments, or passed a default, fails here).
  Record rec;
  FakeRuntime r1, r2;
  FakeKernel k1, k2;
  Wrapped w = MakeWrapper(&rec, true);
  w(&r1, &k1);
  w(&r2, &k2);
  CHECK(Join(rec.order) == "enable,original,enable,original");
  CHECK(rec.enable_runtime == &r2 && rec.enable_kernel == &k2);
  CHECK(rec.original_runtime == &r2 && rec.original_kernel == &k2);
}

void TestCalledAsOnPreSetupCallsIt() {
  std::printf("group: called as OnPreSetup calls it (lambdas, a moved original)\n");
  // dead_or_alive_4_app.h passes two lambdas and the moved std::function with the argument types given explicitly;
  // this call has that shape (a signature that deduces from its arguments does not compile here).
  Record rec;
  FakeRuntime runtime;
  FakeKernel kernel;
  std::function<void(FakeRuntime*, FakeKernel*)> original = [&rec](FakeRuntime* r, FakeKernel* k) {
    rec.order.push_back("original");
    rec.original_runtime = r;
    rec.original_kernel = k;
  };
  std::function<void(FakeRuntime*, FakeKernel*)> w = doa4::rb::WrapKernelInit<FakeRuntime*, FakeKernel*>(
      [&rec](FakeRuntime* r, FakeKernel*) {
        rec.order.push_back("enable");
        rec.enable_runtime = r;
        return true;
      },
      std::move(original), [&rec] { rec.order.push_back("refused"); });
  w(&runtime, &kernel);
  CHECK(Join(rec.order) == "enable,original");
  CHECK(rec.original_runtime == &runtime && rec.original_kernel == &kernel);
}

void TestAnnouncePlainForm() {
  std::printf("group: announce, plain form\n");
  rex::savestate::g_stand_in_calls = 0;
  int evaluations = 0;
  unsigned char bytes[8] = {};
  // Arguments with side effects: the plain form must evaluate neither.
  DOA4_RB_ANNOUNCE((++evaluations, bytes), (++evaluations, sizeof(bytes)));
  CHECK(evaluations == 0);
  CHECK(rex::savestate::g_stand_in_calls == 0);
}

void TestAnnounceRollbackForm() {
  std::printf("group: announce, rollback form\n");
  CHECK(RollbackFormDefined());
  rex::savestate::g_stand_in_calls = 0;
  rex::savestate::g_stand_in_pointer = nullptr;
  rex::savestate::g_stand_in_length = 0;
  int evaluations = 0;
  unsigned char bytes[24] = {};
  AnnounceRollbackForm(bytes + 3, 13, &evaluations);
  CHECK(rex::savestate::g_stand_in_calls == 1);
  CHECK(rex::savestate::g_stand_in_pointer == bytes + 3);
  CHECK(rex::savestate::g_stand_in_length == 13);
  CHECK(evaluations == 2);  // each argument once
}

// ---- T10b fix 1, F6 (review m5): no throw leaves the enable step ------------------------------------------------------
// Included here, not at the top, so the line numbers of the checks above stay as the reviews cite them.
#include <filesystem>
#include <stdexcept>

void TestPathConversion() {
  std::printf("group: exe path conversion (F6)\n");
  // A valid path with a non-ASCII letter: UTF-8 bytes C3 A9 for U+00E9 (the likeliest wrong conversion, the ANSI code
  // page, gives the one byte E9).
  const std::wstring valid = {L'C', L':', L'/', wchar_t(0x00E9)};
  const std::string want = {'C', ':', '/', char(0xC3), char(0xA9)};
  bool threw = false;
  std::string got;
  try {
    got = doa4::rb::WidePathUtf8OrUnknown(valid);
  } catch (...) {
    threw = true;
  }
  CHECK(!threw);
  CHECK(got == want);
#if defined(_WIN32)
  // A lone high surrogate (not valid UTF-16). Fixture precondition: the plain conversion throws on it here (MSVC's
  // std::filesystem), so the check below is about the catch.
  const std::wstring lone(1, wchar_t(0xD800));
  bool raw_threw = false;
  try {
    (void)std::filesystem::path(lone).u8string();
  } catch (...) {
    raw_threw = true;
  }
  CHECK(raw_threw);
  threw = false;
  got = "not called";
  try {
    got = doa4::rb::WidePathUtf8OrUnknown(lone);
  } catch (...) {
    threw = true;
  }
  CHECK(!threw);
  CHECK(got == "(unknown)");
#endif
}

struct ThrowRecord {
  int calls = 0;
  std::string what;
};

// RefuseOnThrow(step, on_throw), the outcome and whether anything escaped it.
static bool RunRefuseOnThrow(const std::function<bool()>& step, ThrowRecord* rec, bool* escaped) {
  *escaped = false;
  try {
    return doa4::rb::RefuseOnThrow(step, [rec](const char* what) {
      ++rec->calls;
      rec->what = what ? what : "(null)";
    });
  } catch (...) {
    *escaped = true;
    return true;  // a value the checks below never accept where a throw escaped
  }
}

void TestRefuseOnThrow() {
  std::printf("group: a throw out of the enable step is a refusal (F6)\n");
  bool escaped = false;
  {  // a std::exception: false, on_throw once with its what()
    ThrowRecord rec;
    const bool r = RunRefuseOnThrow([]() -> bool { throw std::runtime_error("boom"); }, &rec, &escaped);
    CHECK(!escaped);
    CHECK(r == false);
    CHECK(rec.calls == 1);
    CHECK(rec.what == "boom");
  }
  {  // any other throw: false, on_throw once with a text of its own
    ThrowRecord rec;
    const bool r = RunRefuseOnThrow([]() -> bool { throw 7; }, &rec, &escaped);
    CHECK(!escaped);
    CHECK(r == false);
    CHECK(rec.calls == 1);
    CHECK(!rec.what.empty() && rec.what != "boom" && rec.what != "(null)");
  }
  {  // no throw: the step's own answer, on_throw never called (true and false both pass through)
    ThrowRecord rec;
    CHECK(RunRefuseOnThrow([] { return true; }, &rec, &escaped) == true);
    CHECK(!escaped);
    CHECK(RunRefuseOnThrow([] { return false; }, &rec, &escaped) == false);
    CHECK(!escaped);
    CHECK(rec.calls == 0);
  }
  {  // composed as rb_main.cpp composes it: a throwing enable step inside WrapKernelInit refuses, the original never runs
    Record rec;
    ThrowRecord thrown;
    FakeRuntime runtime;
    FakeKernel kernel;
    std::function<void(FakeRuntime*, FakeKernel*)> w = doa4::rb::WrapKernelInit<FakeRuntime*, FakeKernel*>(
        [&rec, &thrown](FakeRuntime*, FakeKernel*) {
          rec.order.push_back("enable");
          return doa4::rb::RefuseOnThrow([]() -> bool { throw std::runtime_error("census"); },
                                         [&thrown](const char* what) {
                                           ++thrown.calls;
                                           thrown.what = what;
                                         });
        },
        [&rec](FakeRuntime*, FakeKernel*) { rec.order.push_back("original"); },
        [&rec] { rec.order.push_back("refused"); });
    bool w_escaped = false;
    try {
      w(&runtime, &kernel);
    } catch (...) {
      w_escaped = true;
    }
    CHECK(!w_escaped);
    CHECK(Join(rec.order) == "enable,refused");
    CHECK(thrown.calls == 1 && thrown.what == "census");
  }
}

int main() {
  TestEnableSucceeds();
  TestEnableRefused();
  TestEmptyOriginal();
  TestTwoRuntimes();
  TestCalledAsOnPreSetupCallsIt();
  TestAnnouncePlainForm();
  TestAnnounceRollbackForm();
  TestPathConversion();
  TestRefuseOnThrow();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
