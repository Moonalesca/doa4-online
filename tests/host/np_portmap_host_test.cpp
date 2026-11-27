// Host test for src/net/np_portmap_pure (PCP / NAT-PMP when UPnP is not there, plan Task 1): the request bytes, the
// reply checks, the reason texts, the method choice and the Linux default-route read. Byte fixtures are laid out from
// RFC 6887 (figures 2, 3, 9, 10; result codes 7.4) and RFC 6886 (3.2, 3.3, 3.5). Pure code: no socket, no clock, no
// Windows header (the Linux job runs it too). Built and run by run_np_portmap_test.bat.
#include <array>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "../../src/net/np_portmap_pure.h"

using namespace doa4::np::portmap;

static int g_checks = 0, g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)
#define CHECKF(cond, ...)                                           \
  do {                                                              \
    ++g_checks;                                                     \
    if (!(cond)) {                                                  \
      std::printf("FAIL %s:%d: %s -- ", __FILE__, __LINE__, #cond); \
      std::printf(__VA_ARGS__);                                     \
      std::printf("\n");                                            \
      std::fflush(stdout);                                          \
      ++g_failures;                                                 \
    }                                                               \
  } while (0)

// "02 01 0E 10" -> {0x02, 0x01, 0x0E, 0x10}; spaces are ignored. A malformed string gives an empty vector.
static std::vector<uint8_t> Hex(std::string_view s) {
  std::vector<uint8_t> out;
  int hi = -1;
  for (char c : s) {
    int v = -1;
    if (c >= '0' && c <= '9') v = c - '0';
    else if (c >= 'A' && c <= 'F') v = c - 'A' + 10;
    else if (c >= 'a' && c <= 'f') v = c - 'a' + 10;
    else if (c == ' ') continue;
    else return {};
    if (hi < 0) {
      hi = v;
    } else {
      out.push_back(static_cast<uint8_t>(hi * 16 + v));
      hi = -1;
    }
  }
  if (hi >= 0) return {};
  return out;
}

template <size_t N>
static std::vector<uint8_t> Vec(const std::array<uint8_t, N>& a) {
  return std::vector<uint8_t>(a.begin(), a.end());
}

static std::string HexText(const std::vector<uint8_t>& v) {
  std::string s;
  char b[4];
  for (uint8_t x : v) {
    std::snprintf(b, sizeof b, "%02X ", x);
    s += b;
  }
  return s;
}

// The bytes [from, from + len) of v (empty when v is too short, so a check on it fails instead of reading past).
static std::vector<uint8_t> Slice(const std::vector<uint8_t>& v, size_t from, size_t len) {
  if (from + len > v.size()) return {};
  return std::vector<uint8_t>(v.begin() + from, v.begin() + from + len);
}

static const Nonce kNonce = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C};

static PcpMap BaseMap() {
  PcpMap m;
  m.client = {192, 168, 1, 20};
  m.nonce = kNonce;
  m.internal_port = 7200;
  m.suggested_port = 7200;
  m.lifetime_s = 3600;
  return m;
}

static Parsed ParsePcp(const std::vector<uint8_t>& v, const PcpMap& sent) {
  return ParsePcpReply(v.data(), v.size(), sent);
}
static Parsed ParseAddr(const std::vector<uint8_t>& v) { return ParseNatPmpAddressReply(v.data(), v.size()); }
static Parsed ParseMap(const std::vector<uint8_t>& v, uint16_t internal_port) {
  return ParseNatPmpMapReply(v.data(), v.size(), internal_port);
}

static bool Same(const Methods& a, bool upnp, bool pcp, bool natpmp) {
  return a.upnp == upnp && a.pcp == pcp && a.natpmp == natpmp;
}

static void pcp_map_request_bytes() {
  const std::vector<uint8_t> want = Hex(
      "02 01 00 00"
      "00 00 0E 10"
      "00 00 00 00 00 00 00 00 00 00 FF FF C0 A8 01 14"
      "01 02 03 04 05 06 07 08 09 0A 0B 0C"
      "11 00 00 00"
      "1C 20 1C 20"
      "00 00 00 00 00 00 00 00 00 00 FF FF 00 00 00 00");
  CHECK(want.size() == 60);
  const std::vector<uint8_t> got = Vec(PcpMapRequest(BaseMap()));
  CHECKF(got == want, "got %s", HexText(got).c_str());
}

static void pcp_delete_request_bytes() {
  PcpMap m = BaseMap();
  m.lifetime_s = 0;
  m.suggested_port = 0;
  const std::vector<uint8_t> got = Vec(PcpMapRequest(m));
  CHECKF(Slice(got, 4, 4) == Hex("00 00 00 00"), "lifetime %s", HexText(Slice(got, 4, 4)).c_str());
  CHECKF(Slice(got, 40, 2) == Hex("1C 20"), "internal %s", HexText(Slice(got, 40, 2)).c_str());
  CHECKF(Slice(got, 42, 2) == Hex("00 00"), "suggested port %s", HexText(Slice(got, 42, 2)).c_str());
  CHECKF(Slice(got, 44, 16) == Hex("00 00 00 00 00 00 00 00 00 00 FF FF 00 00 00 00"), "suggested address %s",
         HexText(Slice(got, 44, 16)).c_str());
  CHECKF(Slice(got, 24, 12) == Vec(kNonce), "nonce %s", HexText(Slice(got, 24, 12)).c_str());
}

static void natpmp_requests_bytes() {
  CHECKF(Vec(NatPmpAddressRequest()) == Hex("00 00"), "address %s", HexText(Vec(NatPmpAddressRequest())).c_str());
  const std::vector<uint8_t> map = Vec(NatPmpMapRequest(7200, 7200, 3600));
  CHECKF(map == Hex("00 01 00 00 1C 20 1C 20 00 00 0E 10"), "map %s", HexText(map).c_str());
  const std::vector<uint8_t> del = Vec(NatPmpMapRequest(7200, 0, 0));
  CHECKF(del == Hex("00 01 00 00 1C 20 00 00 00 00 00 00"), "delete %s", HexText(del).c_str());
}

// A PCP MAP success reply to BaseMap(): lifetime 1800, epoch 42, nonce 01..0C, UDP, internal 7200, external 7300,
// address ::ffff:203.0.113.7.
static std::vector<uint8_t> OkReply() {
  return Hex(
      "02 81 00 00"
      "00 00 07 08"
      "00 00 00 2A"
      "00 00 00 00 00 00 00 00 00 00 00 00"
      "01 02 03 04 05 06 07 08 09 0A 0B 0C"
      "11 00 00 00"
      "1C 20 1C 84"
      "00 00 00 00 00 00 00 00 00 00 FF FF CB 00 71 07");
}

static void pcp_reply_ok() {
  const std::vector<uint8_t> r = OkReply();
  CHECK(r.size() == 60);
  Parsed p = ParsePcp(r, BaseMap());
  CHECK(p.kind == Reply::kOk);
  CHECK(p.result == 0);
  CHECKF(p.lifetime_s == 1800, "lifetime %u", p.lifetime_s);
  CHECKF(p.external_port == 7300, "port %u", p.external_port);
  CHECK(p.have_ip);
  CHECK(p.external_ip == (Ipv4{203, 0, 113, 7}));
  // An IPv6 assigned address (2000::/3 in byte 44; bytes 54-55 still FF FF): ok, but no IPv4 address.
  std::vector<uint8_t> v6 = r;
  v6[44] = 0x20;
  p = ParsePcp(v6, BaseMap());
  CHECK(p.kind == Reply::kOk);
  CHECKF(p.external_port == 7300, "port %u", p.external_port);
  CHECK(!p.have_ip);
  // An IPv4-compatible address ::203.0.113.7 (bytes 44-53 zero, 54-55 not FF FF): ok, but not IPv4-mapped.
  std::vector<uint8_t> compat = r;
  compat[54] = 0;
  compat[55] = 0;
  p = ParsePcp(compat, BaseMap());
  CHECK(p.kind == Reply::kOk);
  CHECK(!p.have_ip);
}

static void pcp_reply_refused() {
  std::vector<uint8_t> r = OkReply();
  r[3] = 2;
  const Parsed p = ParsePcp(r, BaseMap());
  CHECK(p.kind == Reply::kRefused);
  CHECKF(p.result == 2, "result %u", p.result);
  // An error reply's lifetime is how long the error holds (RFC 6887 7.2); Task 2 reads it for result 2 (Deviation 11).
  CHECKF(p.lifetime_s == 1800, "lifetime %u", p.lifetime_s);
  CHECKF(ReasonText(Proto::kPcp, 2) == "PCP result 2: not authorized", "%s", ReasonText(Proto::kPcp, 2).c_str());
  CHECKF(ReasonText(Proto::kNatPmp, 3) == "NAT-PMP result 3: network failure", "%s",
         ReasonText(Proto::kNatPmp, 3).c_str());
  const std::string unknown = ReasonText(Proto::kPcp, 99);
  const std::string_view tail = ": unknown";
  CHECKF(unknown.size() >= tail.size() && std::string_view(unknown).substr(unknown.size() - tail.size()) == tail, "%s",
         unknown.c_str());
  CHECKF(unknown == "PCP result 99: unknown", "%s", unknown.c_str());
  // Every word list in full, ends included (PCP 1-13, then 14 is unknown; NAT-PMP 1-5, then 6 is unknown).
  CHECKF(ReasonText(Proto::kPcp, 1) == "PCP result 1: unsupported version", "%s", ReasonText(Proto::kPcp, 1).c_str());
  CHECKF(ReasonText(Proto::kPcp, 13) == "PCP result 13: excessive remote peers", "%s",
         ReasonText(Proto::kPcp, 13).c_str());
  CHECKF(ReasonText(Proto::kPcp, 14) == "PCP result 14: unknown", "%s", ReasonText(Proto::kPcp, 14).c_str());
  CHECKF(ReasonText(Proto::kPcp, 0) == "PCP result 0: unknown", "%s", ReasonText(Proto::kPcp, 0).c_str());
  CHECKF(ReasonText(Proto::kNatPmp, 1) == "NAT-PMP result 1: unsupported version", "%s",
         ReasonText(Proto::kNatPmp, 1).c_str());
  CHECKF(ReasonText(Proto::kNatPmp, 5) == "NAT-PMP result 5: unsupported opcode", "%s",
         ReasonText(Proto::kNatPmp, 5).c_str());
  CHECKF(ReasonText(Proto::kNatPmp, 6) == "NAT-PMP result 6: unknown", "%s", ReasonText(Proto::kNatPmp, 6).c_str());
  const char* pcp_words[14] = {nullptr, "unsupported version", "not authorized", "malformed request",
                               "unsupported opcode", "unsupported option", "malformed option", "network failure",
                               "no resources", "unsupported protocol", "user quota exceeded", "cannot provide external",
                               "address mismatch", "excessive remote peers"};
  for (uint16_t i = 1; i <= 13; ++i) {
    const std::string want = "PCP result " + std::to_string(i) + ": " + pcp_words[i];
    CHECKF(ReasonText(Proto::kPcp, i) == want, "%u: %s", i, ReasonText(Proto::kPcp, i).c_str());
  }
  const char* natpmp_words[6] = {nullptr, "unsupported version", "not authorized", "network failure",
                                 "out of resources", "unsupported opcode"};
  for (uint16_t i = 1; i <= 5; ++i) {
    const std::string want = "NAT-PMP result " + std::to_string(i) + ": " + natpmp_words[i];
    CHECKF(ReasonText(Proto::kNatPmp, i) == want, "%u: %s", i, ReasonText(Proto::kNatPmp, i).c_str());
  }
}

static void pcp_reply_unsupported() {
  // RFC 6886 3.5's figure: a NAT-PMP server answers any non-zero version with OP = 0 (no R bit), result 1.
  Parsed p = ParsePcp(Hex("00 00 00 01 00 00 00 2A"), BaseMap());
  CHECK(p.kind == Reply::kUnsupportedVersion);
  CHECKF(p.result == 1, "result %u", p.result);
  // miniupnpd's form: 128 + op.
  p = ParsePcp(Hex("00 81 00 01 00 00 00 2A"), BaseMap());
  CHECK(p.kind == Reply::kUnsupportedVersion);
  CHECKF(p.result == 1, "result %u", p.result);
  // A PCP server of another version (24 bytes: header only).
  std::vector<uint8_t> v1 = Hex("01 81 00 01");
  v1.resize(24, 0);
  p = ParsePcp(v1, BaseMap());
  CHECK(p.kind == Reply::kUnsupportedVersion);
  CHECKF(p.result == 1, "result %u", p.result);
  // Version 2, result 1, another nonce: still unsupported (no nonce check, Deviation 8).
  std::vector<uint8_t> v2 = OkReply();
  v2[3] = 1;
  v2[24] ^= 0xFF;
  p = ParsePcp(v2, BaseMap());
  CHECK(p.kind == Reply::kUnsupportedVersion);
  CHECKF(p.result == 1, "result %u", p.result);
  // Shorter than 4 bytes: dropped (RFC 6887 8.3); exactly 4 is enough to read the version answer.
  p = ParsePcp(Hex("00 00 00"), BaseMap());
  CHECK(p.kind == Reply::kIgnore);
  p = ParsePcp(Hex("00 00 00 01"), BaseMap());
  CHECK(p.kind == Reply::kUnsupportedVersion);
  // Version 1 with result 1 but no R bit: dropped (RFC 6887 8.3: R clear is silently dropped).
  std::vector<uint8_t> v3 = v1;
  v3[1] = 0x01;
  p = ParsePcp(v3, BaseMap());
  CHECK(p.kind == Reply::kIgnore);
}

static void pcp_renewal_request_bytes() {
  PcpMap m = BaseMap();
  m.suggested_port = 7300;
  m.suggested_ip = {5, 6, 7, 8};
  const std::vector<uint8_t> got = Vec(PcpMapRequest(m));
  CHECKF(Slice(got, 42, 2) == Hex("1C 84"), "suggested port %s", HexText(Slice(got, 42, 2)).c_str());
  CHECKF(Slice(got, 44, 16) == Hex("00 00 00 00 00 00 00 00 00 00 FF FF 05 06 07 08"), "suggested address %s",
         HexText(Slice(got, 44, 16)).c_str());
}

static void pcp_reply_mismatch_ignored() {
  const std::vector<uint8_t> ok = OkReply();
  CHECK(ParsePcp(ok, BaseMap()).kind == Reply::kOk);  // the control the rows below change one thing of
  std::vector<uint8_t> r = ok;
  r[30] ^= 0x01;  // one nonce byte
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r[35] ^= 0x80;  // the nonce's last byte
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r[36] = 6;  // TCP
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r[41] = 0x21;  // internal port 7201
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r[40] = 0x1D;  // internal port 7456 (the high byte)
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r[1] = 0x01;  // no R bit
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r[1] = 0x82;  // opcode PEER
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r[0] = 3;  // another version, result 0
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r.resize(59);
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r.resize(56);  // a multiple of 4, shorter than a MAP reply
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r.resize(62, 0);  // not a multiple of 4
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r.resize(64, 0);  // an option's worth more: still ok
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kOk);
  r = ok;
  r.resize(1100, 0);  // the largest PCP message (RFC 6887 7)
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kOk);
  r = ok;
  r.resize(1104, 0);  // past it
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  // Task 2 fix 1: a success naming outside port 0 names no mapping (ignored); port 1 is the edge that counts.
  r = ok;
  r[42] = 0;
  r[43] = 0;
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
  r = ok;
  r[42] = 0;
  r[43] = 1;
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kOk && ParsePcp(r, BaseMap()).external_port == 1);
  r = ok;
  r[3] = 8;  // a refusal with port 0 is still a refusal (its port is not read)
  r[42] = 0;
  r[43] = 0;
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kRefused);
  // A reply to another nonce is ignored even when it refuses (only UNSUPP_VERSION skips the match).
  r = ok;
  r[3] = 2;
  r[24] ^= 0xFF;
  CHECK(ParsePcp(r, BaseMap()).kind == Reply::kIgnore);
}

static void natpmp_reply_ok_and_refused() {
  Parsed p = ParseAddr(Hex("00 80 00 00 00 00 00 2A C6 33 64 07"));
  CHECK(p.kind == Reply::kOk);
  CHECK(p.result == 0);
  CHECK(p.have_ip);
  CHECK(p.external_ip == (Ipv4{198, 51, 100, 7}));
  p = ParseAddr(Hex("00 80 00 03 00 00 00 2A 00 00 00 00"));
  CHECK(p.kind == Reply::kRefused);
  CHECKF(p.result == 3, "result %u", p.result);
  // The result is 16 bits (RFC 6886 3.2): 0x0100 is a refusal, not success.
  p = ParseAddr(Hex("00 80 01 00 00 00 00 2A C6 33 64 07"));
  CHECK(p.kind == Reply::kRefused);
  CHECKF(p.result == 256, "result %u", p.result);
  p = ParseMap(Hex("00 81 00 00 00 00 00 2A 1C 20 1C 84 00 00 07 08"), 7200);
  CHECK(p.kind == Reply::kOk);
  CHECK(p.result == 0);
  CHECKF(p.external_port == 7300, "port %u", p.external_port);
  CHECKF(p.lifetime_s == 1800, "lifetime %u", p.lifetime_s);
  p = ParseMap(Hex("00 81 00 02 00 00 00 2A"), 7200);
  CHECK(p.kind == Reply::kRefused);
  CHECKF(p.result == 2, "result %u", p.result);
  p = ParseMap(Hex("00 81 01 00 00 00 00 2A 1C 20 1C 84 00 00 07 08"), 7200);
  CHECK(p.kind == Reply::kRefused);
  CHECKF(p.result == 256, "result %u", p.result);
}

static void natpmp_reply_mismatch_ignored() {
  CHECK(ParseMap(Hex("00 81 00 00 00 00 00 2A 1C 21 1C 84 00 00 07 08"), 7200).kind == Reply::kIgnore);
  CHECK(ParseMap(Hex("00 81 00 00 00 00 00 2A 1C 20 1C 84 00 00 07"), 7200).kind == Reply::kIgnore);
  CHECK(ParseMap(Hex("00 82 00 00 00 00 00 2A 1C 20 1C 84 00 00 07 08"), 7200).kind == Reply::kIgnore);
  CHECK(ParseMap(Hex("00 81 00 02 00 00 00"), 7200).kind == Reply::kIgnore);           // 7 bytes
  CHECK(ParseMap(Hex("01 81 00 00 00 00 00 2A 1C 20 1C 84 00 00 07 08"), 7200).kind == Reply::kIgnore);  // version 1
  // Task 2 fix 1: a success naming outside port 0 is ignored; port 1 is the edge that counts
  CHECK(ParseMap(Hex("00 81 00 00 00 00 00 2A 1C 20 00 00 00 00 07 08"), 7200).kind == Reply::kIgnore);
  CHECK(ParseMap(Hex("00 81 00 00 00 00 00 2A 1C 20 00 01 00 00 07 08"), 7200).kind == Reply::kOk);
  CHECK(ParseAddr(Hex("00 80 00 00 00 00 00 2A C6 33 64")).kind == Reply::kIgnore);    // 11 bytes
  CHECK(ParseAddr(Hex("00 81 00 00 00 00 00 2A C6 33 64 07")).kind == Reply::kIgnore); // a map reply's opcode
  CHECK(ParseAddr(Hex("00 00 00 01 00 00 00 2A C6 33 64 07")).kind == Reply::kIgnore); // no R bit
  // A PCP server's UNSUPP_VERSION answer to our version-0 address request (24 bytes): not a NAT-PMP reply.
  std::vector<uint8_t> pcp_answer = Hex("02 80 00 01");
  pcp_answer.resize(24, 0);
  CHECK(ParseAddr(pcp_answer).kind == Reply::kIgnore);
}

static void methods_for() {
  CHECK(Same(MethodsFor(true, ""), true, true, true));
  CHECK(Same(MethodsFor(true, "bogus"), true, true, true));
  CHECK(Same(MethodsFor(true, "upnp"), true, false, false));
  CHECK(Same(MethodsFor(true, "pcp"), false, true, false));
  CHECK(Same(MethodsFor(true, "natpmp"), false, false, true));
  CHECK(Same(MethodsFor(false, "pcp"), true, false, false));
  CHECK(Same(MethodsFor(false, ""), true, false, false));
  CHECK(Same(MethodsFor(false, "natpmp"), true, false, false));
  CHECK(!KnownOnly("NATPMP"));
  CHECK(KnownOnly(""));
  CHECK(KnownOnly("upnp") && KnownOnly("pcp") && KnownOnly("natpmp"));
  CHECK(!KnownOnly("bogus") && !KnownOnly("pcp "));
  CHECK(Same(MethodsFor(true, "NATPMP"), true, true, true));  // case matters: an unknown value
}

static void proc_route_gateway() {
  const std::string header = "Iface\tDestination\tGateway \tFlags\tRefCnt\tUse\tMetric\tMask\t\tMTU\tWindow\tIRTT\n";
  const std::string spaced = header +
                             "eth0 00000000 0101A8C0 0003 0 0 600 00000000 0 0 0\n"
                             "wlan0 00000000 01FEA8C0 0003 0 0 100 00000000 0 0 0\n"
                             "eth0 0000A8C0 00000000 0001 0 0 0 00FFFFFF 0 0 0\n";
  std::optional<Ipv4> g = DefaultGatewayFromProcRoute(spaced);
  CHECK(g.has_value() && *g == (Ipv4{192, 168, 254, 1}));
  // As the kernel writes it: tab-separated, padded columns.
  const std::string tabbed = header +
                             "eth0\t00000000\t0101A8C0\t0003\t0\t0\t600\t00000000\t0\t0\t0                                    \n"
                             "wlan0\t00000000\t01FEA8C0\t0003\t0\t0\t100\t00000000\t0\t0\t0                                   \n"
                             "eth0\t0000A8C0\t00000000\t0001\t0\t0\t0\t00FFFFFF\t0\t0\t0                                      \n";
  g = DefaultGatewayFromProcRoute(tabbed);
  CHECK(g.has_value() && *g == (Ipv4{192, 168, 254, 1}));
  // One default row: its gateway (host order, little-endian: 0101A8C0 = 192.168.1.1).
  g = DefaultGatewayFromProcRoute(header + "eth0\t00000000\t0101A8C0\t0003\t0\t0\t600\t00000000\t0\t0\t0\n");
  CHECK(g.has_value() && *g == (Ipv4{192, 168, 1, 1}));
  // A tie on the metric: the first row.
  g = DefaultGatewayFromProcRoute(header +
                                  "eth0 00000000 0101A8C0 0003 0 0 100 00000000 0 0 0\n"
                                  "wlan0 00000000 01FEA8C0 0003 0 0 100 00000000 0 0 0\n");
  CHECK(g.has_value() && *g == (Ipv4{192, 168, 1, 1}));
  // Flags 0001 (up, no gateway): no row counts (pins RTF_GATEWAY, 0x2).
  g = DefaultGatewayFromProcRoute(header + "eth0 00000000 0101A8C0 0001 0 0 600 00000000 0 0 0\n");
  CHECK(!g.has_value());
  // Flags 0002 (gateway, not up): no row counts (pins RTF_UP, 0x1).
  g = DefaultGatewayFromProcRoute(header + "eth0 00000000 0101A8C0 0002 0 0 600 00000000 0 0 0\n");
  CHECK(!g.has_value());
  // Gateway 00000000: no row counts.
  g = DefaultGatewayFromProcRoute(header + "eth0 00000000 00000000 0003 0 0 600 00000000 0 0 0\n");
  CHECK(!g.has_value());
  // A non-default destination with a gateway: no row counts.
  g = DefaultGatewayFromProcRoute(header + "eth0 0000A8C0 0101A8C0 0003 0 0 600 00FFFFFF 0 0 0\n");
  CHECK(!g.has_value());
  // The header only, and an empty text.
  CHECK(!DefaultGatewayFromProcRoute(header).has_value());
  CHECK(!DefaultGatewayFromProcRoute("").has_value());
  // A default row as the first line is the header, never a route.
  g = DefaultGatewayFromProcRoute("eth0 00000000 0101A8C0 0003 0 0 600 00000000 0 0 0\n");
  CHECK(!g.has_value());
}

static void ipv4_text() {
  CHECKF(Ipv4Text({0, 0, 0, 0}) == "0.0.0.0", "%s", Ipv4Text({0, 0, 0, 0}).c_str());
  CHECKF(Ipv4Text({255, 255, 255, 255}) == "255.255.255.255", "%s", Ipv4Text({255, 255, 255, 255}).c_str());
  CHECKF(Ipv4Text({192, 168, 1, 20}) == "192.168.1.20", "%s", Ipv4Text({192, 168, 1, 20}).c_str());
  CHECK(kServerPort == 5351);
}

int main() {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  pcp_map_request_bytes();
  pcp_delete_request_bytes();
  natpmp_requests_bytes();
  pcp_reply_ok();
  pcp_reply_refused();
  pcp_reply_unsupported();
  pcp_renewal_request_bytes();
  pcp_reply_mismatch_ignored();
  natpmp_reply_ok_and_refused();
  natpmp_reply_mismatch_ignored();
  methods_for();
  proc_route_gateway();
  ipv4_text();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  std::fflush(stdout);
  return g_failures ? 1 : 0;
}
