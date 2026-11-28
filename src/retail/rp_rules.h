// The retail online proof's stand-in rules that need no SDK (Task 5): the loopback mapping of the game's socket, the
// bytes of the copy's own address structure, the copy's Live id, and the schedule of the sign-in screen's delayed
// notifications. The host test (tests/host/rp_rules_host_test.cpp) builds rp_rules.cpp alone; rp_live.cpp uses it.
//
// Addresses are IPv4, held most significant octet first (10.99.0.1 is 0x0A630001); ports in host order.
//
// The mapping (plan Task 5 Step 2): copy k (1 or 2) is 10.99.0.<k>:1000 to the game and 127.0.0.1:(7300 + k) to the
// host.
//   GuestToHost: 10.99.0.<k>:1000 for k 1 or 2 -> 127.0.0.1:(7300 + k). Any other address or port: no value.
//   RouteSend:   what the address hook answers for a sendto (ruling R42): GuestToHost's endpoint when it has one, else
//                "drop". What enforces "nothing leaves this PC" is this rule together with the SDK's sendto under the
//                hook (sdk-rp xam_net.cpp NetDll_sendto_entry): an answered send is handed to the OS only as
//                127.0.0.1:(7300 + k) in network byte order (live::ToSockaddr), and a dropped one is never handed to
//                the OS. Nothing depends on what the sending socket is bound to.
//   HostToGuest: 127.0.0.1:(7300 + k) for k 1 or 2 -> 10.99.0.<k>:1000. Any other sender: no value.
//   ShownSender: what the address hook answers for a recvfrom: HostToGuest's endpoint when it has one, else the sender
//                as the OS reported it (a reply to such a sender is dropped by RouteSend).
//   BindHost:    every bind becomes 127.0.0.1 (loopback only); the game's port 1000 becomes 7300 + index; any other port
//                is kept (0 stays "any free port").
#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <utility>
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

struct SendRoute {
  bool drop = true;  // true: the datagram is not handed to the OS
  Endpoint host;     // with drop false: where it goes
  bool operator==(const SendRoute&) const = default;
};
SendRoute RouteSend(Endpoint guest);
Endpoint ShownSender(Endpoint host);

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

// User 0's sign-in state (built-in answers signin, signin_boot, signin_ui; round 2 of Task 5, ruling R41):
//   kBoot   signin and signin_boot given: user 0 is signed in to Live (2) from the first call.
//   kLate   signin_boot skipped, signin and signin_ui given: the SDK answers until the stand-in has delivered the 0xA/1
//           of an answered sign-in screen (`delivered`), 2 from then on.
//   kNever  signin skipped, or signin_boot and signin_ui both skipped: the SDK answers always.
// Users 1 to 3 (and any other user index): the SDK answers always.
enum class SigninOrder { kNever, kBoot, kLate };
SigninOrder OrderOf(bool skip_signin, bool skip_signin_boot, bool skip_signin_ui);
// The answer to XamUserGetSigninState(user): 2, or no value (the SDK's own answer).
std::optional<uint32_t> SigninAnswer(uint32_t user, SigninOrder order, bool delivered);

// The Live connection notification (built-in answer live_connection; fork: src/xenia/kernel/kernel_state.cc:1092-1105,
// xbox.h:249, xnet.h:49): kXNotificationLiveConnectionChanged (0x02000001) with X_ONLINE_S_LOGON_CONNECTION_ESTABLISHED
// (0x001510F0), delivered once:
//   kBoot   at the first frame step at which the game has a listener whose mask has the Live bit (0x2), as the
//           reference sends it once per start to the first such listener;
//   kLate   right after the 0xA/1 of the answered sign-in screen (between it and 9/0). The reference sends nothing at a
//           later sign-in; it broadcasts the same id and value when its Live connection comes up
//           (fork: src/xenia/kernel/XLiveAPI.cpp:232-256, from SelectNetworkMode :263-299).
//   kNever  never (or when the answer is skipped).
inline constexpr uint32_t kNotifyLiveConnection = 0x02000001;
inline constexpr uint32_t kLiveConnectionEstablished = 0x001510F0;
inline constexpr uint32_t kNotifyLiveBit = 0x2;  // a listener's mask bit for the Live area (fork: xbox.h kXNotifyLive)

class LiveConnection {
 public:
  LiveConnection() = default;
  LiveConnection(SigninOrder order, bool skipped) : order_(skipped ? SigninOrder::kNever : order) {}
  // A frame step: the notification when it is due now (kBoot, a Live listener exists, not yet sent).
  std::optional<Notification> AtFrame(bool live_listener);
  // The 0xA/1 of the sign-in screen was just delivered: the notification when it is due now (kLate, not yet sent).
  std::optional<Notification> AtSignin();
  bool Sent() const { return sent_; }

 private:
  SigninOrder order_ = SigninOrder::kNever;
  bool sent_ = false;
};

// Which members of the SDK's hook table Install sets (rp_live.cpp), besides the log (rp_log.cpp):
//   kOff: none (Install is not reached). kLog: after, only with diagnostics. kOn: signin_state, xuid, name, privilege,
//   net, ui, address and after always (each built-in answer checks its own skip inside its hook; the socket mapping
//   cannot be skipped), xmsg only when the answers file gave an xmsg line that answers (`file_xmsg`, the file's xmsg
//   lines as Answers::xmsg holds them; round 3a, review M3 of round 5: only a line of application 0xFB or 0xFC
//   counts, rp_answers.h kFileXmsgAppXgi and kFileXmsgAppXlivebase, because a line of another application answers
//   nothing on either route) or a built-in answer of an application message is given (`builtin_xmsg`: rp_answers.h
//   AnyMessageAnswer, from round 4 read from kBuiltIns' app and message fields: stats_read, storage_path,
//   storage_enum, the four session answers, from Task 11 stats_write or stats_flush, or, from the look-around fix
//   round, string_verify not skipped), so that skipping
//   all of them with no answering xmsg line leaves the member empty and the SDK's dispatch exactly as before.
//   Round 4: `later` (the SDK's xmsg_later and xmsg_cancel members together, and, under online, enumerate_later (M1 B3))
//   only with xmsg and `defer` (async_later not skipped): skipping async_later leaves them empty, so the SDK completes
//   inside the call as build rp5d did.
struct Members {
  bool signin_state = false, xuid = false, name = false, privilege = false, net = false, ui = false, xmsg = false,
       address = false, after = false, later = false;
  bool operator==(const Members&) const = default;
};
enum class InstallMode { kOff, kLog, kOn };
using FileXmsg = std::map<std::pair<uint32_t, uint32_t>, uint32_t>;  // (app, message) -> result, as Answers::xmsg
Members MembersFor(InstallMode mode, bool diag, const FileXmsg& file_xmsg, bool builtin_xmsg, bool defer);

// The address hook's answer by route (round 3, review F2: rp_live.cpp AddressHook is this one call). `route` is the
// SDK's LiveRoute as an integer (rp_live.cpp checks the correspondence at compile time): kRouteBind, kRouteSendTo,
// kRouteRecvFrom. bind: kUse with BindHost (every bind to 127.0.0.1; the SDK's own bind of an unbound socket before
// an answered send asks with 0.0.0.0:0 and gets 127.0.0.1:0, review M1); sendto: kUse with RouteSend's endpoint, or
// kDrop; recvfrom: kUse with ShownSender; any other route value: kNoAnswer (the SDK's own path).
inline constexpr int kRouteBind = 0, kRouteSendTo = 1, kRouteRecvFrom = 2;
enum class AddressKind { kNoAnswer, kUse, kDrop };
struct AddressAnswer {
  AddressKind kind = AddressKind::kNoAnswer;
  Endpoint endpoint;  // kUse only
  bool operator==(const AddressAnswer&) const = default;
};
AddressAnswer AnswerAddress(int route, Endpoint e, int index);

}  // namespace doa4::rp
