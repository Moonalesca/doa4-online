// The rollback form's translation unit of run_rb_park_test.bat: DOA4_ROLLBACK is defined here, before rb_wait.h, as
// CMake defines it for the rollback target (dead_or_alive_4_rb). The two SDK exports' counting stand-ins are defined in
// rb_park_host_test.cpp; rb_wait.h declares them, as rex/system/savestate.h does for the real build.

#define DOA4_ROLLBACK 1

#include "../../src/rollback/rb_wait.h"

extern int g_park_test_enter_minus_leave();

// One scope around a body: *depth_inside = enters minus leaves seen inside it.
void RollbackWaitSite(int site, int* evaluations, int* depth_inside) {
  DOA4_RB_WAIT((++*evaluations, site));
  *depth_inside = g_park_test_enter_minus_leave();
}

bool RollbackFormDefined() {
#if defined(DOA4_ROLLBACK)
  return true;
#else
  return false;
#endif
}
