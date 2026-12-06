// The rollback exe's start (rollback savestate core, Stage 3, T10; plan rulings R-4, R-6). Rollback target only:
// rb_main.cpp is compiled into dead_or_alive_4_rb, never into the plain target, and the one includer
// (dead_or_alive_4_app.h) includes this under #if defined(DOA4_ROLLBACK).

#pragma once

namespace rex::kernel {
class TitleRuntime;
}  // namespace rex::kernel

namespace doa4::rb {

// The enable step of the wrapped kernel_init (rb_start.h WrapKernelInit), run inside Runtime::Setup after
// Memory::Initialize and before audio Setup creates the first XThread. Logs "[rb] rollback exe: <exe path>" first,
// then calls rex::savestate::EnableFor(runtime->memory()), checks Map() == virtual_membase - 0x100000 (R-4: the
// store test of the patched code reads the map there), takes ThreadCensus, then (T12) PrepareHeap (rb_heap.h: the
// function table, logging "[rb] function table: <n> starts", REFUSED when it fails) and SetMemObserver(ListMemObserver),
// then logs ONE of these lines:
//   "[rb] enable ok: map=<hex> membase=<hex> census alive=<n> ended=<m>"           and returns true, or
//   "[rb] enable REFUSED: <which test failed>"                                       and returns false.
// A throw out of any of these steps is caught (T10b fix 1, F6): "[rb] enable REFUSED: a throw (<what>)", false.
// Threads: the thread that runs Runtime::Setup, once.
bool EnableAtKernelInit(rex::kernel::TitleRuntime* runtime);

// The refusal: flushes the log and ends the process with exit code 70, with no dialog (runs are hidden; a dialog
// would block an unattended run). Never returns.
[[noreturn]] void RefuseAndExit();

inline constexpr int kRefusedExitCode = 70;

}  // namespace doa4::rb
