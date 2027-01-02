// The rollback exe's start (rollback savestate core, Stage 3, T10; plan rulings R-4, R-6): the real enable step and
// the refusal that rb_start.h's WrapKernelInit is bound to in OnPreSetup (dead_or_alive_4_app.h). Compiled into the
// rollback target (dead_or_alive_4_rb) only.

#include "rollback/rb_main.h"
#include "rollback/rb_heap.h"
#include "rollback/rb_list.h"
#include "rollback/rb_start.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif
#include <string>

#include <rex/kernel/heap.h>
#include <rex/kernel/savestate_glue.h>
#include <rex/kernel/title_runtime.h>
#include <rex/logging/log_category.h>
#include <rex/logging/logger.h>
#include <rex/savestate.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace doa4::rb {

namespace {

// The running exe's full path in UTF-8, or "(unknown)".
std::string ExePath() {
#if defined(_WIN32)
  std::wstring buf(512, L'\0');
  for (;;) {
    const DWORD n = GetModuleFileNameW(nullptr, buf.data(), DWORD(buf.size()));
    if (n == 0) return "(unknown)";
    if (n < buf.size()) {
      buf.resize(n);
      break;
    }
    if (buf.size() >= 32768) return "(unknown)";
    buf.resize(buf.size() * 2);
  }
  return WidePathUtf8OrUnknown(buf);  // F6: a path that is not valid UTF-16 reads "(unknown)", never a throw
#elif defined(__APPLE__)
  uint32_t size = 0;
  _NSGetExecutablePath(nullptr, &size);
  if (!size) return "(unknown)";
  std::string path(size, '\0');
  if (_NSGetExecutablePath(path.data(), &size) != 0) return "(unknown)";
  path.resize(path.find('\0'));
  return path;
#else
  std::error_code ec;
  const std::filesystem::path exe = std::filesystem::read_symlink("/proc/self/exe", ec);
  if (ec) return "(unknown)";
  const std::u8string u8 = exe.u8string();
  return std::string(u8.begin(), u8.end());
#endif
}

bool EnableSteps(rex::kernel::TitleRuntime* runtime);

}  // namespace

// F6 (T10b fix 1, review m5): any throw out of the steps is caught here and becomes a REFUSED line and false, so the
// wrapper ends the exe through RefuseAndExit (exit code 70) instead of std::terminate.
bool EnableAtKernelInit(rex::kernel::TitleRuntime* runtime) {
  return RefuseOnThrow([runtime] { return EnableSteps(runtime); },
                       [](const char* what) { REXLOG_ERROR("[rb] enable REFUSED: a throw ({})", what); });
}

namespace {

bool EnableSteps(rex::kernel::TitleRuntime* runtime) {
  REXLOG_INFO("[rb] rollback exe: {}", ExePath());
  rex::kernel::GuestAddressSpace* const memory =
      (runtime && runtime->IsLoaded())
          ? &static_cast<rex::kernel::GuestAddressSpace&>(runtime->GetGuestHeap())
          : nullptr;
  if (!memory) {
    REXLOG_ERROR("[rb] enable REFUSED: no runtime memory at kernel_init");
    return false;
  }
  if (!rex::savestate::EnableFor(*runtime)) {
    REXLOG_ERROR("[rb] enable REFUSED: EnableFor returned false (the store map or the save view was not placed)");
    return false;
  }
  // R-4: the patched store test reads the map at base - 0x100000 (generated pch.h's RexStoreCheck); a map placed
  // anywhere else would be read at the wrong bytes.
  const uintptr_t map = reinterpret_cast<uintptr_t>(rex::savestate::Map());
  const uintptr_t membase = reinterpret_cast<uintptr_t>(memory->GetVirtualMembase());
  if (map != membase - 0x100000u) {
    REXLOG_ERROR("[rb] enable REFUSED: Map() {:016X} is not virtual_membase {:016X} - 0x100000", map, membase);
    return false;
  }
  // R-6: no XThread may exist yet (the census at Enable reads 0 alive, 0 ended on this base; the run's log shows it).
  size_t ended = 0;
  const size_t alive = rex::savestate::ThreadCensus(nullptr, 0, &ended);
  // T12: the function table FunctionOf searches (refuses when not sorted and unique), the 4001D log switch, and the
  // exe's one MemObserver (M7), set last: events arrive only once EnableFor has turned the switch on.
  if (!PrepareHeap(memory)) return false;
  // T11: the saved list (its state and the image plan watched), then its two observers.
  if (!PrepareList()) return false;
  rex::savestate::SetMemObserver(&ListMemObserver);
  rex::savestate::SetThreadObserver(&ListThreadObserver);
  REXLOG_INFO("[rb] enable ok: map={:016X} membase={:016X} census alive={} ended={}", map, membase, alive, ended);
  return true;
}

}  // namespace

void RefuseAndExit() {
  REXLOG_ERROR("[rb] the rollback exe ends (exit code {})", kRefusedExitCode);
  ::rex::log::Flush();
#if defined(_WIN32)
  TerminateProcess(GetCurrentProcess(), UINT(kRefusedExitCode));
#endif
  std::_Exit(kRefusedExitCode);
}

}  // namespace doa4::rb
