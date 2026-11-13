// The retail online proof's stand-in rules that need no SDK (Task 5): the loopback mapping of the game's socket, the
// bytes of the copy's own address structure, the copy's Live id, and the schedule of the sign-in screen's delayed
// notifications. The host test (tests/host/rp_rules_host_test.cpp) builds rp_rules.cpp alone; rp_live.cpp uses it.
//
// Addresses are IPv4, held most significant octet first (10.99.0.1 is 0x0A630001); ports in host order.
//
// The mapping (plan Task 5 Step 2): copy k (1 or 2) is 10.99.0.<k>:1000 to the game and 127.0.0.1:(7300 + k) to the
// host.
//   GuestToHost: 10.99.0.<k>:1000 for k 1 or 2 -> 127.0.0.1:(7300 + k). Any other address or port: no value (the SDK
//                sends as the game asked; the socket is bound to 127.0.0.1, so nothing it sends can leave this PC).
//   HostToGuest: 127.0.0.1:(7300 + k) for k 1 or 2 -> 10.99.0.<k>:1000. Any other sender: no value (the game is shown
//                the host's own address; only a process on this PC can reach a socket bound to 127.0.0.1).
//   BindHost:    every bind becomes 127.0.0.1 (loopback only); the game's port 1000 becomes 7300 + index; any other port
//                is kept (0 stays "any free port").
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace doa4::rp {

inline constexpr uint32_t kLoopback = 0x7F000001;    // 127.0.0.1
inline constexpr uint32_t kGuestNet = 0x0A630000;    // 10.99.0.0
inline constexpr uint16_t kGuestPort = 1000;         // the game's own port
inline constexpr uint16_t kHostPortBase = 7300;      // copy k listens on 7300 + k

struct Endpoint {
  uint32_t address = 0;
  uint16_t port = 0;
  bool operator==(const Endpoint&) const = default;
};

uint32_t GuestAddress(int index);  // 10.99.0.<index>
std::optional<Endpoint> GuestToHost(Endpoint guest);
std::optional<Endpoint> HostToGuest(Endpoint host);
Endpoint BindHost(Endpoint guest, int index);

// The copy's Live id: 0x0009000000000000 + index.
uint64_t Xuid(int index);

// XNetGetTitleXnAddr's answer (fork: src/xenia/kernel/xam/xam_net.cc:576-615, XLiveAPI.cpp:109-132, xnet.h:470-506):
// the XNADDR's 36 bytes as the guest sees them, and the status the export returns.
//   0-3   ina          10.99.0.<index> (network order)
//   4-7   inaOnline    10.99.0.<index>
//   8-9   wPortOnline  1000, big-endian (the fork gives its own player port, 36000, XLiveAPI.cpp:444; here the game's
//                      port on the guest side of the mapping)
//   10-15 abEnet       CC CC CC CC CC <index> (the SDK's CC fill, its last byte the index so the two copies differ)
//   16-35 abOnline     an SGADDR: ina 10.99.0.<index>, spi 0, xbox_id 0, platform_type 1 (Xbox360, xnet.h:370), 3
//                      reserved zeros
// Status: STATIC | GATEWAY | DNS | ONLINE = 0x04 | 0x20 | 0x40 | 0x80 = 0xE4 (xam_net.cc:589-596 for XBOXLIVE mode).
inline constexpr uint32_t kXnAddrStatus = 0xE4;
std::array<uint8_t, 36> XnAddrBytes(int index);

// XamShowSigninUI's notifications. Start(frame) at the call gives what to deliver at once (9 with 1: the system UI
// opened); kSigninUiDelay frames later Due(frame) gives 0xA with 1 (user 0 signed in) and then 9 with 0 (closed), once.
// 12 frames is 200 ms at 60 frames a second: the fork sends 9 with 1 at the call and 9 with 0 kUIDelayMillis (200 ms)
// after the sign-in (fork: src/xenia/kernel/xam/xam_ui.cc:49, :231-245, :2209-2223; profile_manager.cc:376-386 sends
// the sign-in change with the signed-in users' mask). While a pair is pending a second Start gives nothing and returns
// false (the fork answers X_ERROR_ACCESS_DENIED while its UI is up, xam_ui.cc:2226-2228).
inline constexpr uint32_t kSigninUiDelay = 12;
inline constexpr uint32_t kNotifySystemUi = 0x9;
inline constexpr uint32_t kNotifySigninChanged = 0xA;

struct Notification {
  uint32_t id = 0;
  uint32_t value = 0;
  bool operator==(const Notification&) const = default;
};

class SigninSchedule {
 public:
  // false (and `now` left empty) while a pair is pending.
  bool Start(uint32_t frame, std::vector<Notification>& now);
  // The pending pair when `frame` is kSigninUiDelay or more after the start; empty otherwise.
  std::vector<Notification> Due(uint32_t frame);
  bool Pending() const { return pending_; }

 private:
  bool pending_ = false;
  uint32_t due_ = 0;
};

}  // namespace doa4::rp
