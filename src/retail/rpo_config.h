// Real online, milestone 1: what the game builds in about its server (plan Task 10, ruling R60).
//
// - kBuildId is the SIGNIN/HELLO `build_id` (WIRE.md W1 HELLO: str32, so at most 32 bytes; checked below). The
//   server serves only the build ids its settings list (d4ro.json `builds`).
// - kServerHost is EMPTY and kServerKey all zero in this task: an empty host means "no built-in server", and
//   rpo::Client::Start then returns kNoAnswer at once with no connection attempt and no thread (rpo_client.h).
//   Plan Task 22 fills the host (an IPv4 literal; ruling R54e: IPv4 only) and the server's Ed25519 public key; a
//   host without its key does not compile (review C1, below).
// - kServerPort is WIRE.md W1's request-side port.
#pragma once

#include <cstdint>
#include <string_view>

#include "rpo_crypto.h"
#include "rpo_wire.h"

namespace doa4::rpo {

inline constexpr std::string_view kBuildId = "m1-dev";
inline constexpr std::string_view kServerHost = "";
inline constexpr uint16_t kServerPort = 7400;
inline constexpr crypto::Key32 kServerKey{};

static_assert(kBuildId.size() <= wire::kMaxBuildId, "WIRE.md W1: build_id is a str32");
// Review C1: a built-in server needs its real key (the all-zero key is "no key"; rp_switch's ParseOnline and
// rpo::Client::Start refuse it at run time too).
static_assert(kServerHost.empty() || kServerKey != crypto::Key32{}, "a built-in server host needs kServerKey");

}  // namespace doa4::rpo
