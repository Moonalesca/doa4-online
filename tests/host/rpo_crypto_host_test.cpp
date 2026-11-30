// Host test for the real-online crypto (src/retail/rpo_crypto.h, rpo_crypto.cpp) over the vendored Monocypher 4.0.2.
// Built and run by run_rpo_crypto_test.bat. Writes no file.
//
// Oracle: the "handshake" entry of server/testdata/wire_vectors.json (written by the Go server's wire package, Task 2).
// Its literals are copied below by hand; each names the entry's field it came from. Its `hex` is a whole framed PING
// (seq 1 from the client), not a body (WIRE.md, ledger R9). Two outside anchors beside it: the entry's seeds and
// ephemeral keys are the RFC 8032 section 7.1 TEST 1 key and the RFC 7748 section 6.1 key pairs, so the RFC's own
// TEST 1 signature of the empty message and its shared secret pin the same functions without passing through Go; and
// a second mac16 pin with a 16-byte key from the "udp_ping" entry.
//
// Wrong versions these fixtures exclude: Monocypher's main-file crypto_eddsa_* (BLAKE2b, not RFC 8032), every Ed25519
// pin then differs; a seed wiped by crypto_ed25519_key_pair (the seed is read back after each call); mac16 over another
// field order or direction byte, or the whole 64-byte HMAC cut elsewhere (the PING mac); a key handled as fixed 32
// bytes (the 16-byte udp_ticket pin); an all-zero check on the peer key instead of on the result (the peer u = 1 is
// not zero but has small order, so its result is zero); OsRandom filling zeros or one fixed pattern.

#include "../../src/retail/rpo_crypto.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::rpo::crypto;

namespace {

int Nibble(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  return -1;
}

// Hex literal to bytes; a malformed literal is a broken test (exits before any summary line).
std::vector<uint8_t> Hex(const char* s) {
  std::vector<uint8_t> out;
  size_t n = std::strlen(s);
  if (n % 2 != 0) {
    std::printf("BROKEN TEST: odd hex literal %s\n", s);
    std::exit(2);
  }
  for (size_t i = 0; i < n; i += 2) {
    int hi = Nibble(s[i]), lo = Nibble(s[i + 1]);
    if (hi < 0 || lo < 0) {
      std::printf("BROKEN TEST: bad hex literal %s\n", s);
      std::exit(2);
    }
    out.push_back(static_cast<uint8_t>(hi * 16 + lo));
  }
  return out;
}

template <size_t N>
std::array<uint8_t, N> Fixed(const char* s) {
  std::vector<uint8_t> v = Hex(s);
  if (v.size() != N) {
    std::printf("BROKEN TEST: literal of %zu bytes, want %zu: %s\n", v.size(), N, s);
    std::exit(2);
  }
  std::array<uint8_t, N> a{};
  std::memcpy(a.data(), v.data(), N);
  return a;
}

template <size_t N>
bool AllZero(const std::array<uint8_t, N>& a) {
  for (uint8_t b : a)
    if (b != 0) return false;
  return true;
}

void Append(std::vector<uint8_t>* v, std::span<const uint8_t> p) { v->insert(v->end(), p.begin(), p.end()); }
void Append(std::vector<uint8_t>* v, const char* text) {
  Append(v, std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(text), std::strlen(text)));
}
void AppendU32(std::vector<uint8_t>* v, uint32_t x) {
  for (int i = 0; i < 4; ++i) v->push_back(static_cast<uint8_t>(x >> (8 * i)));
}

}  // namespace

int main() {
  // wire_vectors.json, entry "handshake", fields:
  const Key32 server_seed = Fixed<32>("9d61b19deffd5a60ba844af492ec2cc44449c5697b326919703bac031cae7f60");  // server_key_seed
  const Key32 server_pub = Fixed<32>("d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a");   // server_pubkey
  const Key32 player_seed = Fixed<32>("4ccd089b28ff96da9db6c346ec114e0f5b8a319f35aba624da8cf6ed4fb8a6fb");  // player_key_seed
  const Key32 player_pub = Fixed<32>("3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c");   // player_pubkey
  const Key32 client_eph_secret = Fixed<32>("77076d0a7318a57d3c16c17251b26645df4c2f87ebc0992ab177fba51db92c2a");  // client_eph_secret
  const Key32 client_eph = Fixed<32>("8520f0098930a754748b7ddcb43ef75a0dbf3a0d26381af4eba4a98eaa9b4e6a");         // client_eph
  const Key32 server_eph_secret = Fixed<32>("5dab087e624a8a4b79e17f8b83800ee66f3bb1292618b6fd1c2f8b27ff88e0eb");  // server_eph_secret
  const Key32 server_eph = Fixed<32>("de9edb7d7b7dc1b4d35b61c2ece435373f8343c85b78674dadfc7e146f882b4f");         // server_eph
  const std::array<uint8_t, 16> server_nonce = Fixed<16>("d0d1d2d3d4d5d6d7d8d9dadbdcdddedf");                     // server_nonce
  const Key32 x25519_shared = Fixed<32>("4a5d9d5ba4ce2de1728e3bf480350f25e07e21c947d19e3376f09b3c1e161742");      // x25519_shared
  const std::vector<uint8_t> hello_body = Hex(                                                                  // hello_body
      "4434524f0100146434726f2d6d312d766563746f722d6275696c648520f0098930a754748b7ddcb43ef75a0dbf3a0d26381af4eba4a98ea"
      "a9b4e6ac0c1c2c3c4c5c6c7c8c9cacbcccdcecf");
  const Sig64 challenge_sig = Fixed<64>(                                                                        // challenge_sig
      "5f7b9c572a9cdb07a643ec5eb531e5320cbfcee866ec2c8069c98a18a46a3099297814248ac2614b01e7127a016d754e88bd1a07cbace4c6"
      "ed4aab7021fb1909");
  const std::vector<uint8_t> challenge_body = Hex(                                                              // challenge_body
      "de9edb7d7b7dc1b4d35b61c2ece435373f8343c85b78674dadfc7e146f882b4fd0d1d2d3d4d5d6d7d8d9dadbdcdddedf5f7b9c572a9cdb0"
      "7a643ec5eb531e5320cbfcee866ec2c8069c98a18a46a3099297814248ac2614b01e7127a016d754e88bd1a07cbace4c6ed4aab7021fb19"
      "09");
  const Hash64 transcript = Fixed<64>(                                                                          // T
      "2b8115e95d18011cb2f15e4798809d08a9f13ab36cd57fa07d936d66a854c63a00d3df5f3d45ad2a61700aa9e453caa9f51e2c131cadf633"
      "52371b760d43e63d");
  const Key32 session_key = Fixed<32>("167cdfee84449e5931f05cb35cc959c312ae25a44a5b7c1d46ffb4f1b778da0e");        // K
  const Sig64 signin_sig = Fixed<64>(                                                                           // signin_sig
      "0de25ea1581ffa8f7f45de0281cf24a612facf70155513ee8222a899d254b4be30bc42bdfe9044f55257551c725523ccbcc945c52107619c"
      "c616442fed7ddb0c");
  const std::vector<uint8_t> ping_frame = Hex("1500000029010000007d8152c8ae4a97f6dea4e8560a981fa5");  // hex (= ping_frame)
  const std::array<uint8_t, 16> ping_mac = Fixed<16>("7d8152c8ae4a97f6dea4e8560a981fa5");              // ping_mac

  // The messages the two signatures sign (WIRE.md W1; Go wire.ChallengeSignMsg, wire.SigninSignMsg).
  std::vector<uint8_t> challenge_msg;
  Append(&challenge_msg, "D4RO-srv-v1");
  Append(&challenge_msg, hello_body);
  Append(&challenge_msg, server_eph);
  Append(&challenge_msg, server_nonce);
  std::vector<uint8_t> signin_msg;
  Append(&signin_msg, "D4RO-cli-v1");
  Append(&signin_msg, transcript);

  {  // fixture consistency (the entry's fields agree with each other): CHALLENGE body = server_eph | nonce | sig
    std::vector<uint8_t> body;
    Append(&body, server_eph);
    Append(&body, server_nonce);
    Append(&body, challenge_sig);
    CHECK(body == challenge_body);
  }
  {  // Ed25519 public keys from the seeds; the seed is not changed (key_pair wipes its seed argument)
    Key32 s = server_seed;
    CHECK(Ed25519Public(s) == server_pub);
    CHECK(s == server_seed);
    Key32 p = player_seed;
    CHECK(Ed25519Public(p) == player_pub);
    CHECK(p == player_seed);
    CHECK(Ed25519Public(p) != server_pub);
  }
  {  // RFC 8032 section 7.1 TEST 1 (its secret key is server_key_seed): the signature of the empty message
    const Sig64 rfc_sig = Fixed<64>(
        "e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe"
        "24655141438e7a100b");
    Key32 s = server_seed;
    CHECK(Ed25519Sign(s, {}) == rfc_sig);
    CHECK(s == server_seed);
    CHECK(Ed25519Verify(server_pub, {}, rfc_sig));
  }
  {  // CHALLENGE: the signature verifies; one flipped bit (signature, message) or another key refuses it
    CHECK(Ed25519Verify(server_pub, challenge_msg, challenge_sig));
    Sig64 bad = challenge_sig;
    bad[17] ^= 0x04;
    CHECK(!Ed25519Verify(server_pub, challenge_msg, bad));
    Sig64 bad_s = challenge_sig;
    bad_s[40] ^= 0x01;  // in S, the signature's second half
    CHECK(!Ed25519Verify(server_pub, challenge_msg, bad_s));
    std::vector<uint8_t> msg = challenge_msg;
    msg[20] ^= 0x80;
    CHECK(!Ed25519Verify(server_pub, msg, challenge_sig));
    CHECK(!Ed25519Verify(player_pub, challenge_msg, challenge_sig));
    // Signing reproduces it (Ed25519 is deterministic)
    CHECK(Ed25519Sign(server_seed, challenge_msg) == challenge_sig);
  }
  {  // T = SHA-512(HELLO body + CHALLENGE body)
    std::vector<uint8_t> t_in = hello_body;
    Append(&t_in, challenge_body);
    CHECK(Sha512(t_in) == transcript);
  }
  {  // SIGNIN: the player's signature of "D4RO-cli-v1" + T, byte for byte
    Key32 p = player_seed;
    CHECK(Ed25519Sign(p, signin_msg) == signin_sig);
    CHECK(p == player_seed);
    CHECK(Ed25519Verify(player_pub, signin_msg, signin_sig));
  }
  {  // X25519: the public halves, the shared secret from either side, and K
    Key32 cs = client_eph_secret, ss = server_eph_secret;
    CHECK(X25519Public(cs) == client_eph);
    CHECK(X25519Public(ss) == server_eph);
    Key32 from_client{}, from_server{};
    CHECK(X25519Shared(cs, server_eph, &from_client));
    CHECK(X25519Shared(ss, client_eph, &from_server));
    CHECK(cs == client_eph_secret && ss == server_eph_secret);
    CHECK(from_client == x25519_shared);
    CHECK(from_server == x25519_shared);
    std::vector<uint8_t> k_in(from_client.begin(), from_client.end());
    Append(&k_in, transcript);
    Hash64 kh = Sha512(k_in);
    Key32 k{};
    std::memcpy(k.data(), kh.data(), 32);
    CHECK(k == session_key);
  }
  {  // the all-zero X25519 result is refused: the zero peer, and the small-order peer u = 1 (not zero itself)
    Key32 out;
    out.fill(0xAA);
    Key32 zero{};
    CHECK(!X25519Shared(client_eph_secret, zero, &out));
    CHECK(AllZero(out));
    Key32 one{};
    one[0] = 1;
    out.fill(0xAA);
    CHECK(!X25519Shared(client_eph_secret, one, &out));
    CHECK(AllZero(out));
  }
  {  // mac16 of the framed PING: K over dir 0x43 | u32 seq | u8 type | body (WIRE.md W1, Go frame.go frameMac)
    // The frame is u32 len | u8 type | u32 seq | body | mac[16]; read type, seq and the mac out of the vector's bytes.
    bool shape = ping_frame.size() == 4 + 1 + 4 + 16 && ping_frame[0] == 21 && ping_frame[1] == 0 && ping_frame[2] == 0 &&
                 ping_frame[3] == 0;
    CHECK(shape);
    if (shape) {
      std::array<uint8_t, 16> frame_mac{};
      std::memcpy(frame_mac.data(), ping_frame.data() + 9, 16);
      CHECK(frame_mac == ping_mac);
      std::vector<uint8_t> msg;
      msg.push_back(0x43);                                     // dir: from the client
      msg.insert(msg.end(), ping_frame.begin() + 5, ping_frame.begin() + 9);  // seq, as on the wire (1)
      msg.push_back(ping_frame[4]);                            // type (41, PING)
      // body: empty
      CHECK(msg.size() == 6 && msg[1] == 1 && msg[5] == 41);
      CHECK(Mac16(session_key, msg) == frame_mac);
      msg[0] = 0x53;  // the server's direction byte gives another mac
      CHECK(Mac16(session_key, msg) != frame_mac);
    }
  }
  {  // mac16 with a 16-byte key: entry "udp_ping", fields number 1193046, t_ms 123456, mac; extra udp_ticket
    const std::array<uint8_t, 16> ticket = Fixed<16>("e7e8e9eaebecedeeeff0f1f2f3f4f5f6");
    const std::array<uint8_t, 16> mac = Fixed<16>("ff201cd81fa8f3dbb12cea239c8525fe");
    std::vector<uint8_t> msg;
    Append(&msg, "udp-ping");
    AppendU32(&msg, 1193046);
    AppendU32(&msg, 123456);
    CHECK(Mac16(ticket, msg) == mac);
  }
  {  // OsRandom: succeeds, two calls differ, neither is all zero; a large buffer is filled to its end
    Key32 a{}, b{};
    CHECK(OsRandom(a));
    CHECK(OsRandom(b));
    CHECK(a != b);
    CHECK(!AllZero(a) && !AllZero(b));
    std::vector<uint8_t> big(1 << 20, 0);
    CHECK(OsRandom(big));
    std::array<uint8_t, 32> tail{};
    std::memcpy(tail.data(), big.data() + big.size() - 32, 32);
    CHECK(!AllZero(tail));
  }

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
