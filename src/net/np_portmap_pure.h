// DOA4 Online: open the host's port with PCP / NAT-PMP when UPnP is not there (melee roadmap project 5 part 2), plan
// Task 1: the pure packet code. Design: notes/specs/2026-11-26-doa4-natpmp-pcp-design.md, sections 4.3 and 4.8.
//
// What is here: the PCP MAP request (RFC 6887 7.1 and 11.1; a delete is the same request with lifetime 0), the NAT-PMP
// public-address and UDP map requests (RFC 6886 3.2 and 3.3; a delete is lifetime 0 and suggested port 0), the checks
// a reply must pass before it counts, the result-code words, which methods a session may use, and the default gateway
// read from the text of Linux's /proc/net/route. Nothing here opens a socket, reads a clock, a file or the environment:
// np_upnp's worker thread (plan Tasks 2 and 3) does, and calls these. No OS header; C++20.
//
// Replies (big-endian throughout, RFC 6887 7, RFC 6886 3.3):
// - ParsePcpReply: a reply of 4 bytes or more whose version byte is 0 is a NAT-PMP server (RFC 6886 3.5 answers OP = 0
//   with no R bit, miniupnpd answers 128 + op): kUnsupportedVersion. Any other version with the R bit and result 1 is
//   kUnsupportedVersion too, with no nonce check (plan Deviation 8). Otherwise a reply counts only when it is 60 to 1100
//   bytes long, a multiple of 4, version 2, R bit and opcode MAP, and its nonce, protocol (UDP) and internal port are the
//   ones sent; then result 0 is kOk and any other result kRefused (its lifetime is how long the error holds).
// - ParseNatPmpAddressReply / ParseNatPmpMapReply: version 0, opcode 128 + 0 / 128 + 1; a map success must name the
//   internal port asked for. Anything that fails a check is kIgnore.
// - A PCP or NAT-PMP map success naming outside port 0 names no mapping: kIgnore (plan Task 2 fix 1).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace doa4::np::portmap {

inline constexpr uint16_t kServerPort = 5351;  // PCP and NAT-PMP both (RFC 6887 19.1, RFC 6886 3.1)
using Ipv4 = std::array<uint8_t, 4>;
using Nonce = std::array<uint8_t, 12>;
enum class Proto : uint8_t { kPcp, kNatPmp };

struct Methods {
  bool upnp = true, pcp = false, natpmp = false;
};
// host: "" or unknown -> {upnp, pcp, natpmp}; "upnp" -> {upnp}; "pcp" -> {pcp}; "natpmp" -> {natpmp}.
// !host (a joiner's session): always {upnp} (design 4.8).
Methods MethodsFor(bool host, std::string_view only);
bool KnownOnly(std::string_view only);  // "", "upnp", "pcp", "natpmp"

struct PcpMap {
  Ipv4 client{};
  Nonce nonce{};
  uint16_t internal_port = 0, suggested_port = 0;
  uint32_t lifetime_s = 0;
  Ipv4 suggested_ip{};  // 0.0.0.0 = no preference (written ::ffff:0.0.0.0); a renewal passes the assigned address
};
std::array<uint8_t, 60> PcpMapRequest(const PcpMap& m);  // protocol UDP (17); suggested address = ::ffff:suggested_ip
std::array<uint8_t, 2> NatPmpAddressRequest();          // {0, 0}
std::array<uint8_t, 12> NatPmpMapRequest(uint16_t internal_port, uint16_t suggested_port, uint32_t lifetime_s);

enum class Reply : uint8_t { kIgnore, kOk, kRefused, kUnsupportedVersion };
struct Parsed {
  Reply kind = Reply::kIgnore;
  uint16_t result = 0;            // the protocol's result code
  uint32_t lifetime_s = 0;
  uint16_t external_port = 0;
  Ipv4 external_ip{};
  bool have_ip = false;           // PCP: the assigned address is IPv4-mapped; NAT-PMP address reply: always
};
Parsed ParsePcpReply(const uint8_t* p, size_t n, const PcpMap& sent);
Parsed ParseNatPmpAddressReply(const uint8_t* p, size_t n);
Parsed ParseNatPmpMapReply(const uint8_t* p, size_t n, uint16_t internal_port);

std::string ReasonText(Proto proto, uint16_t result);   // "PCP result 2: not authorized"
std::string Ipv4Text(const Ipv4& ip);                   // "192.168.1.1"
// The gateway of the default route with the lowest metric (the first on a tie) in the text of /proc/net/route; the
// first line is the header. A row counts when Destination and Mask are 00000000, Flags has RTF_UP | RTF_GATEWAY (0x3)
// and Gateway is not 00000000. Gateway is hex in host order (x86-64: 0101A8C0 = 192.168.1.1). No row -> nullopt.
std::optional<Ipv4> DefaultGatewayFromProcRoute(std::string_view text);

}  // namespace doa4::np::portmap
