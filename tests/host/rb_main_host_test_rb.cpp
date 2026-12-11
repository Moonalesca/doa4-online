// The rollback form's translation unit of run_rb_main_test.bat: DOA4_ROLLBACK is defined here, before
// rb_announce.h, as CMake defines it for the rollback target (dead_or_alive_4_rb). The stand-in BeforeHostWrite is
// defined in rb_main_host_test.cpp; this file only declares it, as rex/types.h does for the real build.

#define DOA4_ROLLBACK 1

#include <cstddef>

namespace rex::savestate {
void BeforeHostWrite(const void* host_pointer, size_t length);
}  // namespace rex::savestate

#include "../../src/rollback/rb_announce.h"

void AnnounceRollbackForm(const void* p, size_t n, int* evaluations) {
  DOA4_RB_ANNOUNCE((++*evaluations, p), (++*evaluations, n));
}

bool RollbackFormDefined() {
#if defined(DOA4_ROLLBACK)
  return true;
#else
  return false;
#endif
}
