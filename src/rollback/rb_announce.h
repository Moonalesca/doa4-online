// DOA4_RB_ANNOUNCE(host_pointer, length) (rollback savestate core, Stage 3, plan ruling R-7): a hand site of our hooks
// that writes guest memory by a raw host pointer (memcpy, memset, base[a] =, a TranslateVirtual deref) calls it with
// the host pointer and length of the bytes it is about to write, BEFORE the write.
// - Rollback target (DOA4_ROLLBACK): ::rex::savestate::BeforeHostWrite(host_pointer, length), the SDK's announce (one
//   test of the switch; declared in rex/types.h, which the includer brings: every guest-memory writer includes SDK
//   headers). Each argument is evaluated once.
// - Plain target: ((void)0). The arguments are NOT evaluated: the plain exe pays nothing for a call site.
// Call sites: placed since T10h, every one rowed in announce_sites.txt (class announced). Tested by
// tests/host/run_rb_main_test.bat (both forms).

#pragma once

#if defined(DOA4_ROLLBACK)
#define DOA4_RB_ANNOUNCE(p, n) ::rex::savestate::BeforeHostWrite((p), (n))
#else
#define DOA4_RB_ANNOUNCE(p, n) ((void)0)
#endif
