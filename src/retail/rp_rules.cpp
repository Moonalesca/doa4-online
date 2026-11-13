// The retail online proof's stand-in rules (rp_rules.h). Standard library only: the host test builds this file alone.
#include "rp_rules.h"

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
