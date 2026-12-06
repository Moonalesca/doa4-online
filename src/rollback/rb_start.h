// The rollback exe's start (rollback savestate core, Stage 3, T10; plan rulings R-4, R-6): the order of the enable
// step and the SDK's own kernel_init, as a pure part (no SDK header, no Windows header) so the host runner
// tests/host/run_rb_main_test.bat checks it with fakes. rb_main.cpp binds the real enable step; OnPreSetup
// (dead_or_alive_4_app.h, DOA4_ROLLBACK only) installs the wrapper. Rollback target only.

#pragma once

#include <exception>
#include <filesystem>
#include <functional>
#include <string>
#include <type_traits>
#include <utility>

namespace doa4::rb {

// T10b fix 1, F6 (review m5): the exe path for the start line, in UTF-8, or "(unknown)" when the conversion throws (a
// path that is not valid UTF-16, such as a lone surrogate: MSVC's std::filesystem throws there). Pure; rb_main.cpp's
// ExePath calls it with GetModuleFileNameW's result.
inline std::string WidePathUtf8OrUnknown(const std::wstring& wide) {
  try {
    const std::u8string u8 = std::filesystem::path(wide).u8string();
    return std::string(u8.begin(), u8.end());
  } catch (...) {
    return "(unknown)";
  }
}

// T10b fix 1, F6 (review m5): runs step() and returns its answer; a throw out of it returns false instead (a refusal:
// WrapKernelInit then calls on_refused, which ends the rollback exe with exit code 70), after on_throw(text) is called
// once with the exception's what() or, for a throw that is not a std::exception, a fixed text. Without this a throw
// would leave kernel_init through Runtime::Setup, which has no try: std::terminate, no REFUSED line, no exit 70.
template <class Step, class OnThrow>
bool RefuseOnThrow(Step&& step, OnThrow&& on_throw) {
  try {
    return step();
  } catch (const std::exception& e) {
    on_throw(e.what());
  } catch (...) {
    on_throw("a throw that is not a std::exception (no text)");
  }
  return false;
}

// Returns the callable that replaces RuntimeConfig::kernel_init (std::function<void(Runtime*, KernelState*)>, run by
// Runtime::Setup after Memory::Initialize and before audio Setup creates the first XThread). Each call of it:
//   1. calls enable_step(args...) exactly once, before anything else;
//   2. when that returns false, calls on_refused() once and returns: original is NOT called (the rollback exe ends
//      in on_refused; were it to return, the runtime goes on without the SDK's kernel modules);
//   3. when it returns true, calls original(args...) with the same arguments (nothing when original is empty, the
//      same as Runtime::Setup skipping an empty kernel_init).
// on_refused must not be empty. Threads: the runtime calls it once, on the thread that runs Runtime::Setup.
// Args are given explicitly (WrapKernelInit<Runtime*, KernelState*>(...)); the parameters are non-deduced
// (std::type_identity_t), so lambdas convert to them: a deduced pack would try to extend Args from a lambda and fail.
template <class... Args>
std::function<void(Args...)> WrapKernelInit(std::type_identity_t<std::function<bool(Args...)>> enable_step,
                                            std::type_identity_t<std::function<void(Args...)>> original,
                                            std::function<void()> on_refused) {
  return [enable_step = std::move(enable_step), original = std::move(original),
          on_refused = std::move(on_refused)](Args... args) {
    if (!enable_step(args...)) {
      on_refused();
      return;
    }
    if (original) {
      original(args...);
    }
  };
}

}  // namespace doa4::rb
