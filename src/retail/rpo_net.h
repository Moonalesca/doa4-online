// Real online, milestone 1: the game's datagrams and addresses under DOA4_RP=online (plan Task 14; design 7.2, 7.5;
// WIRE.md W3). Pure: no SDK, no socket, no clock, no lock. rp_live.cpp's NetHook and AddressHook call these under
// kOnline only, one line each, with a thread_local ThreadState and a CarrierPort over the room carrier (rpo_live.h
// GamePort); the host test (tests/host/rpo_net_host_test.cpp) gives a fake port and fake guest memory.
//
// Answer(export name, guest arguments, guest memory, port, thread state): a value is the export's result (r3); no
// value is the SDK's own path. Every guest read and write is bounds-checked against GuestMemory::size (ruling PR-14d):
// a pointer whose bytes do not lie wholly below `size` gives no value and touches nothing. Argument layouts (the SDK's
// exports, sdk-ro src/kernel/xam/xam_net.cpp; every argument one 32-bit value, args[0] the caller where there is one):
//   NetDll_WSAGetLastError     ()                                                         :294
//   NetDll_XNetGetTitleXnAddr  (caller, XNADDR* addr)                                     :438
//   NetDll_XNetXnAddrToInAddr  (caller, XNADDR* xn_addr, XNKID* xid, IN_ADDR* in_addr)    :481
//   NetDll_XNetInAddrToXnAddr  (caller, IN_ADDR in_addr (by value), XNADDR* xn_addr, XNKID* xid)  :488
//   NetDll_recvfrom            (caller, socket, buf, buf_len, flags, XSOCKADDR_IN* from, u32* fromlen)  :895
//   NetDll_sendto              (caller, socket, buf, buf_len, flags, XSOCKADDR_IN* to, to_len)          :975
// XSOCKADDR_IN (sdk-ro include/rex/system/xsocket.h:42-50, big-endian): family u16 +0, port u16 +2, address u32 +4,
// zero[8] +8; 16 bytes.
//
// The answers:
// - sendto: the destination address's player number (rpo_addr.h NumberOfGameAddress); a current room member: Send. The
//   answer is buf_len ALWAYS (design 7.2: three unreachable results make the game drop a member), a non-member's
//   datagram is simply not sent. The datagram's bytes are read only when it is sent.
// - recvfrom: Recv; a datagram: its bytes copied to buf (at most buf_len; a longer one is cut to buf_len, the answer the
//   bytes copied), the source written as GameAddressOf(from) port 1000 (family 2, zero padding), *fromlen = 16 when
//   given; nothing waiting: 0xFFFFFFFF (-1) and this thread's next WSAGetLastError answers kWouldBlock (10035).
// - WSAGetLastError: answered only while this thread's last export was a sendto or recvfrom answered here
//   (ThreadState::last_was_ours; every other export name clears it): kWouldBlock after a recvfrom that found nothing,
//   else 0. Otherwise no value (the SDK's own last error).
// - XNetGetTitleXnAddr: XnAddrOf(Self()); Self() 0 (an offline start that never signed in): the proof's
//   rp::XnAddrBytes(1) (no room is reachable offline). Answer kXnAddrStatus (rp_rules.h, the proof's 0xE4).
// - XNetXnAddrToInAddr: an XNADDR that is exactly XnAddrOf(n) (rpo_addr.h NumberOfXnAddr) for a current member or for
//   Self(): in_addr = GameAddressOf(n) (big-endian), answer 0. Anything else: 1, nothing written (the SDK body's own
//   answer). xid is not read.
// - XNetInAddrToXnAddr: in_addr = GameAddressOf(n) of a current member or of Self(): XnAddrOf(n) written, answer 0.
//   Anything else: 1, nothing written. xid is not written.
// - any other export: no value.
//
// AnswerAddress (the address hook): kBind, for any endpoint: kUse 127.0.0.1 port 0 (the OS picks the port; the game's
// own socket carries nothing, since sendto and recvfrom are answered above, so two copies on one PC never clash);
// kSendTo and kRecvFrom: kNoAnswer (the SDK's own path; under kOnline both exports are answered by Answer first).
// Route and Kind mirror the SDK's xam::LiveRoute and xam::LiveAddressKind (live_hooks.h:103-109, which a pure host
// runner cannot include); rp_live.cpp checks the two orders with static_asserts.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

#include <rex/system/xam/live_endpoint.h>  // standard library only

namespace doa4::rpo::net {

inline constexpr uint32_t kWouldBlock = 10035;  // WSAEWOULDBLOCK
inline constexpr uint32_t kSdkFailure = 1;      // XNetXnAddrToInAddr / XNetInAddrToXnAddr bodies' answer
inline constexpr uint32_t kSockaddrSize = 16;   // XSOCKADDR_IN
inline constexpr uint16_t kAfInet = 2;

// The room carrier as the game's socket sees it (rpo_live.h GamePort: the process carrier and the MEMBERS cache).
struct CarrierPort {
  virtual ~CarrierPort() = default;
  virtual bool Send(uint32_t to, std::span<const uint8_t> datagram) = 0;
  virtual bool Recv(std::vector<uint8_t>* datagram, uint32_t* from) = 0;  // may skip a refused datagram
  virtual bool IsMember(uint32_t number) const = 0;
  virtual uint32_t Self() const = 0;
};

struct ThreadState {
  bool last_was_ours = false;  // this thread's last export was a sendto or recvfrom answered here
  bool would_block = false;    // ... and it was a recvfrom that found nothing
};

// Guest memory as a flat span from guest address 0 (PR-14d). rp_live.cpp gives the SDK's virtual base and the span below
// 0xE0000000 (above it a heap adds a host offset, so those addresses are left to the SDK's own path).
struct GuestMemory {
  uint8_t* base = nullptr;
  uint32_t size = 0;
};

std::optional<uint32_t> Answer(std::string_view export_name, std::span<const uint32_t> args, GuestMemory mem,
                               CarrierPort& port, ThreadState& thread);
// The six exports Answer owns (above): under kOnline the proof's answers for them never run, so Answer's no value is
// the SDK's own path; every other export goes on to the proof's answers (rp_live.cpp NetHook).
bool Owns(std::string_view export_name);

enum class Route { kBind, kSendTo, kRecvFrom };  // = xam::LiveRoute
enum class Kind { kNoAnswer, kUse, kDrop };      // = xam::LiveAddressKind
struct Address {
  Kind kind = Kind::kNoAnswer;
  rex::kernel::xam::LiveEndpoint endpoint;  // kUse only
};
inline constexpr uint32_t kLoopback = 0x7F000001;  // 127.0.0.1, most significant octet first
Address AnswerAddress(Route route, rex::kernel::xam::LiveEndpoint endpoint);

}  // namespace doa4::rpo::net
