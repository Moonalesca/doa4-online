// The retail online proof's stand-in rules (rp_rules.h). Standard library only: the host test builds this file alone.
#include "rp_rules.h"

#include "rp_answers.h"  // kFileXmsgAppXgi, kFileXmsgAppXlivebase (constants only: the host test links rp_rules.cpp alone)

namespace doa4::rp {

uint32_t GuestAddress(int index) { return kGuestNet | uint32_t(index & 0xFF); }

std::optional<Endpoint> GuestToHost(Endpoint guest) {
  for (int k = 1; k <= 2; ++k) {
    if (guest.address == GuestAddress(k) && guest.port == kGuestPort) {
      return Endpoint{kLoopback, uint16_t(kHostPortBase + k)};
    }
  }
  return std::nullopt;
}

std::optional<Endpoint> HostToGuest(Endpoint host) {
  for (int k = 1; k <= 2; ++k) {
    if (host.address == kLoopback && host.port == kHostPortBase + k) return Endpoint{GuestAddress(k), kGuestPort};
  }
  return std::nullopt;
}

Endpoint BindHost(Endpoint guest, int index) {
  return Endpoint{kLoopback, guest.port == kGuestPort ? uint16_t(kHostPortBase + index) : guest.port};
}

SendRoute RouteSend(Endpoint guest) {
  if (const std::optional<Endpoint> host = GuestToHost(guest)) return SendRoute{false, *host};
  return SendRoute{};
}

Endpoint ShownSender(Endpoint host) { return HostToGuest(host).value_or(host); }

SigninOrder OrderOf(bool skip_signin, bool skip_signin_boot, bool skip_signin_ui) {
  if (skip_signin) return SigninOrder::kNever;
  if (!skip_signin_boot) return SigninOrder::kBoot;
  return skip_signin_ui ? SigninOrder::kNever : SigninOrder::kLate;
}

std::optional<uint32_t> SigninAnswer(uint32_t user, SigninOrder order, bool delivered) {
  if (user != 0) return std::nullopt;
  if (order == SigninOrder::kBoot || (order == SigninOrder::kLate && delivered)) return 2u;
  return std::nullopt;
}

std::optional<Notification> LiveConnection::AtFrame(bool live_listener) {
  if (sent_ || order_ != SigninOrder::kBoot || !live_listener) return std::nullopt;
  sent_ = true;
  return Notification{kNotifyLiveConnection, kLiveConnectionEstablished};
}

std::optional<Notification> LiveConnection::AtSignin() {
  if (sent_ || order_ != SigninOrder::kLate) return std::nullopt;
  sent_ = true;
  return Notification{kNotifyLiveConnection, kLiveConnectionEstablished};
}

Members MembersFor(InstallMode mode, bool diag, const FileXmsg& file_xmsg, bool builtin_xmsg, bool defer) {
  Members m;
  if (mode == InstallMode::kLog) m.after = diag;
  if (mode != InstallMode::kOn) return m;
  m.signin_state = m.xuid = m.name = m.privilege = m.net = m.ui = m.address = m.after = true;
  bool any_xmsg = false;  // a file line that answers: application 0xFB or 0xFC (review M3)
  for (const auto& [key, result] : file_xmsg) {
    if (key.first == kFileXmsgAppXgi || key.first == kFileXmsgAppXlivebase) any_xmsg = true;
  }
  m.xmsg = any_xmsg || builtin_xmsg;
  m.later = m.xmsg && defer;
  return m;
}

AddressAnswer AnswerAddress(int route, Endpoint e, int index) {
  switch (route) {
    case kRouteBind:
      return AddressAnswer{AddressKind::kUse, BindHost(e, index)};
    case kRouteSendTo: {
      const SendRoute r = RouteSend(e);
      return r.drop ? AddressAnswer{AddressKind::kDrop, {}} : AddressAnswer{AddressKind::kUse, r.host};
    }
    case kRouteRecvFrom:
      return AddressAnswer{AddressKind::kUse, ShownSender(e)};
    default:
      return AddressAnswer{};
  }
}

uint64_t Xuid(int index) { return 0x0009000000000000ull + uint64_t(index); }

std::array<uint8_t, 36> XnAddrBytes(int index) {
  std::array<uint8_t, 36> b{};
  const uint32_t a = GuestAddress(index);
  auto put32 = [&b](size_t at, uint32_t v) {
    b[at] = uint8_t(v >> 24);
    b[at + 1] = uint8_t(v >> 16);
    b[at + 2] = uint8_t(v >> 8);
    b[at + 3] = uint8_t(v);
  };
  put32(0, a);  // ina
  put32(4, a);  // inaOnline
  b[8] = uint8_t(kGuestPort >> 8);
  b[9] = uint8_t(kGuestPort & 0xFF);
  for (size_t i = 10; i < 15; ++i) b[i] = 0xCC;
  b[15] = uint8_t(index);
  put32(16, a);  // abOnline.ina; spi (20-23) and xbox_id (24-31) stay 0
  b[32] = 1;     // platform_type Xbox360; reserved (33-35) stay 0
  return b;
}

bool SigninSchedule::Start(uint32_t frame, std::vector<Notification>& now) {
  if (pending_) return false;
  pending_ = true;
  due_ = frame + kSigninUiDelay;
  now.push_back({kNotifySystemUi, 1});
  return true;
}

std::vector<Notification> SigninSchedule::Due(uint32_t frame) {
  if (!pending_ || frame < due_) return {};
  pending_ = false;
  return {{kNotifySigninChanged, 1}, {kNotifySystemUi, 0}};
}

}  // namespace doa4::rp
