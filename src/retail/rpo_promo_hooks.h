// Guest hooks for DOA ONLINE server-driven promos, Nikki Winter Wonderland / free fallback lobby pick,
// online Zack Cash boost scaling, and daily Zack Shop reroll persistence.
#pragma once

namespace doa4::rpo::promos {

// Resets transient in-process modal / Nikki shop hook state (for tests or clean restart).
void ResetHookState();

}  // namespace doa4::rpo::promos
