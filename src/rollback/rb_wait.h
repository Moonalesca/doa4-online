// DOA4_RB_WAIT(site) (rollback savestate core, Stage 3, T14; plan R-16, design 6.6; brief t14-brief.md P3, ledger
// R182): a counted wait at one of the game's own blocking waits, so ParkOthers (rb_park.h) reads the waiting thread as
// parked (its wait depth 1 or more) while it sits in the wait, and as running again once the wait returns.
// - Rollback target (DOA4_ROLLBACK): a scope object (one a block) whose constructor calls rex_savestate_wait_enter(site)
//   and whose destructor calls rex_savestate_wait_leave(), the SDK's two exports (savestate.h, T9: each does nothing
//   while the switch is off or on a thread with no guest record). The site is evaluated once.
// - Plain target: ((void)0). No object, no call; the argument is NOT evaluated: the plain exe pays nothing.
// Width: 1 and 4 cover the blocking call only; 5 and 6 open before the lock, so the leave (the SDK's cut gate) runs
// after the unlock (fix 1, R190). Sites (R182): 1 the lanes' turn wait (WaitInOrder), 4 the GPU fence wait's progress
// sleep, 5 the loader gate, 6 the idle loader's sleep (2, 3: SDK numbers). Tested by tests/host/run_rb_park_test.bat.

#pragma once

#if defined(DOA4_ROLLBACK)
// The SDK's declarations (rex/savestate.h), repeated so an includer needs no SDK header.
#if !defined(REX_SAVESTATE_API)
#if defined(REX_SAVESTATE_STATIC)
#define REX_SAVESTATE_API
#elif __has_include(<rex/types.h>)
#include <rex/types.h>
#else
#define REX_SAVESTATE_API
#endif
#endif
extern "C" REX_SAVESTATE_API void rex_savestate_wait_enter(int site);
extern "C" REX_SAVESTATE_API void rex_savestate_wait_leave();

namespace doa4::rb {
class WaitScope {
 public:
  explicit WaitScope(int site) { rex_savestate_wait_enter(site); }
  ~WaitScope() { rex_savestate_wait_leave(); }
  WaitScope(const WaitScope&) = delete;
  WaitScope& operator=(const WaitScope&) = delete;
};
}  // namespace doa4::rb

#define DOA4_RB_WAIT(site) ::doa4::rb::WaitScope doa4_rb_wait_scope_((site))
#else
#define DOA4_RB_WAIT(site) ((void)0)
#endif
