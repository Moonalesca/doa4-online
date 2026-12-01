// Real online, milestone 1: what the game builds in about its server (plan Task 10, ruling R60).
//
// - kBuildId is the SIGNIN/HELLO `build_id` (WIRE.md W1 HELLO: str32, so at most 32 bytes; checked below). The
//   server serves only the build ids its settings list (d4ro.json `builds`).
// - kServerHost and kServerKey (plan Task 22, ruling R283): EMPTY and all zero in the default build; the two-PC test
//   build (DOA4_RPO_TEST_BUILD, plan D22) has the droplet's: the server's DNS name (ruling P6-R36), which
//   rpo::Client resolves to IPv4 at each connect (rpo_client.cpp ResolveV4: AF_INET only, so ruling R54e, IPv4 only,
//   holds), and the server's Ed25519 public key (ledger L22c). An empty host means "no built-in server", and rpo::Client::Start
//   then returns kNoAnswer at once with no connection attempt and no thread (rpo_client.h), so no default build (and
//   no host test, which all compile the default) ever contacts the droplet without DOA4_RPO_SERVER. A host without its
//   key does not compile (review C1, below).
// - kServerPort is WIRE.md W1's request-side port.
// - kTestBuildMarker (test build only): the line the test build logs once at start (rp_log.cpp AtStart), and the bytes
//   tools/release_stage.py refuses in a release exe and tools/rpo_bundle.py requires in a test-build exe (their
//   TEST_BUILD_MARKER is this text; tests/tools/test_release_tools.py compares the two). Longer than any small-string
//   buffer and passed as a pointer, so the exe holds it as one stored literal.
#pragma once

#include <cstdint>
#include <string_view>

#include "rpo_crypto.h"
#include "rpo_wire.h"

namespace doa4::rpo {

inline constexpr std::string_view kBuildId = "m1-dev";
inline constexpr uint16_t kServerPort = 7400;
#ifdef DOA4_RPO_TEST_BUILD
inline constexpr std::string_view kServerHost = "doa4online.duckdns.org";
inline constexpr crypto::Key32 kServerKey{
    0x98, 0x18, 0x20, 0xba, 0xf3, 0x52, 0x1f, 0xeb,
    0x9f, 0x17, 0x11, 0xfb, 0xd8, 0x32, 0x98, 0x36,
    0xd2, 0x16, 0x02, 0x48, 0xa7, 0x04, 0x02, 0x8d,
    0x4c, 0xd5, 0x89, 0x13, 0xb5, 0x82, 0xfc, 0x81,
};
inline constexpr char kTestBuildMarker[] =
    "DOA4_RPO_TEST_BUILD: the two-PC test build (unset DOA4_RP is online, built-in server)";
#else
inline constexpr std::string_view kServerHost = "";
inline constexpr crypto::Key32 kServerKey{};
#endif

static_assert(kBuildId.size() <= wire::kMaxBuildId, "WIRE.md W1: build_id is a str32");
// Review C1: a built-in server needs its real key (the all-zero key is "no key"; rp_switch's ParseOnline and
// rpo::Client::Start refuse it at run time too).
static_assert(kServerHost.empty() || kServerKey != crypto::Key32{}, "a built-in server host needs kServerKey");

}  // namespace doa4::rpo
