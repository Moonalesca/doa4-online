// DOA4 Online, PCP / NAT-PMP plan Task 1: the pure packet code. See np_portmap_pure.h.

#include "np_portmap_pure.h"

#include <charconv>
#include <iterator>
#include <system_error>

namespace doa4::np::portmap {

namespace {

constexpr uint8_t kPcpVersion = 2;
constexpr uint8_t kPcpOpMap = 1;
constexpr uint8_t kRBit = 0x80;
constexpr uint8_t kProtoUdp = 17;
constexpr size_t kPcpMapSize = 60;   // 24-byte common header + 36 bytes of MAP data (RFC 6887 7.1, 11.1)
constexpr size_t kPcpMaxSize = 1100;  // RFC 6887 7
constexpr uint8_t kNatPmpOpAddress = 0;
constexpr uint8_t kNatPmpOpMapUdp = 1;
constexpr uint8_t kNatPmpReply = 128;

uint16_t Be16(const uint8_t* p) { return static_cast<uint16_t>((p[0] << 8) | p[1]); }
uint32_t Be32(const uint8_t* p) {
  return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16) |
         (static_cast<uint32_t>(p[2]) << 8) | static_cast<uint32_t>(p[3]);
}
void Put16(uint8_t* p, uint16_t v) {
  p[0] = static_cast<uint8_t>(v >> 8);
  p[1] = static_cast<uint8_t>(v);
}
void Put32(uint8_t* p, uint32_t v) {
  p[0] = static_cast<uint8_t>(v >> 24);
  p[1] = static_cast<uint8_t>(v >> 16);
  p[2] = static_cast<uint8_t>(v >> 8);
  p[3] = static_cast<uint8_t>(v);
}
// An IPv4 address as the 16-byte IPv4-mapped IPv6 address ::ffff:a.b.c.d (RFC 6887 5): ten 0 bytes, FF FF, the address.
void PutMapped(uint8_t* p, const Ipv4& ip) {
  for (int i = 0; i < 10; ++i) p[i] = 0;
  p[10] = 0xFF;
  p[11] = 0xFF;
  for (int i = 0; i < 4; ++i) p[12 + i] = ip[i];
}

// The next whitespace-separated field of `line` from `pos` (empty at the end).
std::string_view NextField(std::string_view line, size_t& pos) {
  while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t' || line[pos] == '\r')) ++pos;
  const size_t start = pos;
  while (pos < line.size() && line[pos] != ' ' && line[pos] != '\t' && line[pos] != '\r') ++pos;
  return line.substr(start, pos - start);
}

bool ParseUint(std::string_view s, int base, uint32_t& out) {
  if (s.empty()) return false;
  const char* end = s.data() + s.size();
  const auto r = std::from_chars(s.data(), end, out, base);
  return r.ec == std::errc() && r.ptr == end;
}

}  // namespace

Methods MethodsFor(bool host, std::string_view only) {
  Methods m;  // {upnp}
  if (!host) return m;  // a joiner's session keeps UPnP only (design 4.8)
  if (only == "upnp") return m;
  if (only == "pcp") return Methods{false, true, false};
  if (only == "natpmp") return Methods{false, false, true};
  return Methods{true, true, true};
}

bool KnownOnly(std::string_view only) {
  return only.empty() || only == "upnp" || only == "pcp" || only == "natpmp";
}

std::array<uint8_t, 60> PcpMapRequest(const PcpMap& m) {
  std::array<uint8_t, 60> b{};
  b[0] = kPcpVersion;
  b[1] = kPcpOpMap;  // R = 0: a request
  Put32(&b[4], m.lifetime_s);
  PutMapped(&b[8], m.client);
  for (size_t i = 0; i < m.nonce.size(); ++i) b[24 + i] = m.nonce[i];
  b[36] = kProtoUdp;
  Put16(&b[40], m.internal_port);
  Put16(&b[42], m.suggested_port);
  PutMapped(&b[44], m.suggested_ip);
  return b;
}

std::array<uint8_t, 2> NatPmpAddressRequest() { return {0, kNatPmpOpAddress}; }

std::array<uint8_t, 12> NatPmpMapRequest(uint16_t internal_port, uint16_t suggested_port, uint32_t lifetime_s) {
  std::array<uint8_t, 12> b{};
  b[1] = kNatPmpOpMapUdp;
  Put16(&b[4], internal_port);
  Put16(&b[6], suggested_port);
  Put32(&b[8], lifetime_s);
  return b;
}

Parsed ParsePcpReply(const uint8_t* p, size_t n, const PcpMap& sent) {
  Parsed r;
  if (p == nullptr || n < 4) return r;
  if (p[0] == 0) {  // a NAT-PMP server, whatever its opcode byte (Deviation 8)
    r.kind = Reply::kUnsupportedVersion;
    r.result = Be16(p + 2);
    return r;
  }
  if ((p[1] & kRBit) != 0 && p[3] == 1) {  // UNSUPP_VERSION from a PCP server of any version, no nonce check
    r.kind = Reply::kUnsupportedVersion;
    r.result = 1;
    return r;
  }
  if (n % 4 != 0 || n > kPcpMaxSize || n < kPcpMapSize) return r;
  if (p[0] != kPcpVersion || p[1] != (kRBit | kPcpOpMap)) return r;
  for (size_t i = 0; i < sent.nonce.size(); ++i) {
    if (p[24 + i] != sent.nonce[i]) return r;
  }
  if (p[36] != kProtoUdp || Be16(p + 40) != sent.internal_port) return r;
  r.result = p[3];
  r.lifetime_s = Be32(p + 4);
  if (r.result != 0) {
    r.kind = Reply::kRefused;
    return r;
  }
  if (Be16(p + 42) == 0) return r;  // a success with no outside port names no mapping (Task 2 fix 1): kIgnore
  r.kind = Reply::kOk;
  r.external_port = Be16(p + 42);
  bool mapped = p[54] == 0xFF && p[55] == 0xFF;
  for (int i = 44; i < 54; ++i) mapped = mapped && p[i] == 0;
  if (mapped) {
    r.have_ip = true;
    for (int i = 0; i < 4; ++i) r.external_ip[i] = p[56 + i];
  }
  return r;
}

Parsed ParseNatPmpAddressReply(const uint8_t* p, size_t n) {
  Parsed r;
  if (p == nullptr || n < 12 || p[0] != 0 || p[1] != (kNatPmpReply | kNatPmpOpAddress)) return r;
  r.result = Be16(p + 2);
  if (r.result != 0) {  // result 1 too: we only send version 0
    r.kind = Reply::kRefused;
    return r;
  }
  r.kind = Reply::kOk;
  r.have_ip = true;
  for (int i = 0; i < 4; ++i) r.external_ip[i] = p[8 + i];
  return r;
}

Parsed ParseNatPmpMapReply(const uint8_t* p, size_t n, uint16_t internal_port) {
  Parsed r;
  if (p == nullptr || n < 8 || p[0] != 0 || p[1] != (kNatPmpReply | kNatPmpOpMapUdp)) return r;
  const uint16_t result = Be16(p + 2);
  if (result != 0) {
    r.kind = Reply::kRefused;
    r.result = result;
    return r;
  }
  if (n < 16 || Be16(p + 8) != internal_port) return r;
  if (Be16(p + 10) == 0) return r;  // a success with no outside port names no mapping (Task 2 fix 1): kIgnore
  r.kind = Reply::kOk;
  r.external_port = Be16(p + 10);
  r.lifetime_s = Be32(p + 12);
  return r;
}

std::string ReasonText(Proto proto, uint16_t result) {
  static const char* const kPcpWords[] = {
      nullptr,                  // 0 SUCCESS: not a reason
      "unsupported version",    // 1 UNSUPP_VERSION
      "not authorized",         // 2 NOT_AUTHORIZED
      "malformed request",      // 3 MALFORMED_REQUEST
      "unsupported opcode",     // 4 UNSUPP_OPCODE
      "unsupported option",     // 5 UNSUPP_OPTION
      "malformed option",       // 6 MALFORMED_OPTION
      "network failure",        // 7 NETWORK_FAILURE
      "no resources",           // 8 NO_RESOURCES
      "unsupported protocol",   // 9 UNSUPP_PROTOCOL
      "user quota exceeded",    // 10 USER_EX_QUOTA
      "cannot provide external",  // 11 CANNOT_PROVIDE_EXTERNAL
      "address mismatch",       // 12 ADDRESS_MISMATCH
      "excessive remote peers"  // 13 EXCESSIVE_REMOTE_PEERS
  };
  static const char* const kNatPmpWords[] = {
      nullptr,                // 0 success
      "unsupported version",  // 1
      "not authorized",       // 2 Not Authorized/Refused
      "network failure",      // 3
      "out of resources",     // 4
      "unsupported opcode"    // 5
  };
  const bool pcp = proto == Proto::kPcp;
  const char* const* words = pcp ? kPcpWords : kNatPmpWords;
  const size_t count = pcp ? std::size(kPcpWords) : std::size(kNatPmpWords);
  const char* word = (result < count && words[result] != nullptr) ? words[result] : "unknown";
  std::string s = pcp ? "PCP" : "NAT-PMP";
  s += " result ";
  s += std::to_string(result);
  s += ": ";
  s += word;
  return s;
}

std::string Ipv4Text(const Ipv4& ip) {
  std::string s;
  for (size_t i = 0; i < ip.size(); ++i) {
    if (i != 0) s += '.';
    s += std::to_string(ip[i]);
  }
  return s;
}

std::optional<Ipv4> DefaultGatewayFromProcRoute(std::string_view text) {
  std::optional<Ipv4> best;
  uint32_t best_metric = 0;
  bool header = true;
  size_t at = 0;
  while (at < text.size()) {
    size_t eol = text.find('\n', at);
    if (eol == std::string_view::npos) eol = text.size();
    const std::string_view line = text.substr(at, eol - at);
    at = eol + 1;
    if (header) {  // "Iface Destination Gateway Flags RefCnt Use Metric Mask MTU Window IRTT"
      header = false;
      continue;
    }
    std::string_view f[8];
    size_t pos = 0;
    for (auto& field : f) field = NextField(line, pos);
    uint32_t dest = 0, gw = 0, flags = 0, metric = 0, mask = 0;
    if (!ParseUint(f[1], 16, dest) || !ParseUint(f[2], 16, gw) || !ParseUint(f[3], 16, flags) ||
        !ParseUint(f[6], 10, metric) || !ParseUint(f[7], 16, mask)) {
      continue;
    }
    if (dest != 0 || mask != 0 || (flags & 0x3u) != 0x3u || gw == 0) continue;
    if (best && metric >= best_metric) continue;  // the first row wins a tie
    // Host order, little-endian on x86-64: the lowest byte is the first octet.
    best = Ipv4{static_cast<uint8_t>(gw), static_cast<uint8_t>(gw >> 8), static_cast<uint8_t>(gw >> 16),
                static_cast<uint8_t>(gw >> 24)};
    best_metric = metric;
  }
  return best;
}

}  // namespace doa4::np::portmap
