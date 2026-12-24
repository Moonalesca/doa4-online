// Pure connection-type classifier and Member.Flags helpers. See rpo_conn_type.h.
#include "rpo_conn_type.h"

#include <array>

namespace doa4::rpo {
namespace {

constexpr uint32_t kWinIfTypeEthernetCsmacd = 6;
constexpr uint32_t kWinIfTypeIeee80211 = 71;
constexpr uint32_t kWinIfTypeGigabitEthernet = 117;
constexpr uint32_t kWinTunnelTypeNone = 0;

constexpr int kLinuxArphrdEther = 1;
constexpr int kLinuxArphrdLoopback = 772;

char ToLowerAscii(char c) {
  return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

bool ContainsAsciiCaseInsensitive(std::string_view haystack, std::string_view needle_lower) {
  if (needle_lower.empty()) return true;
  if (haystack.size() < needle_lower.size()) return false;
  const size_t limit = haystack.size() - needle_lower.size();
  for (size_t i = 0; i <= limit; ++i) {
    bool match = true;
    for (size_t j = 0; j < needle_lower.size(); ++j) {
      if (ToLowerAscii(haystack[i + j]) != needle_lower[j]) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}

bool IsVirtualOrTunnelDescription(std::string_view desc) {
  static constexpr std::array<std::string_view, 21> kVirtualSubstrings = {
      "tap-windows",  "wireguard",   "wintun",     "hyper-v",     "zerotier",
      "tailscale",    "openvpn",     "virtualbox", "vmware",      "vboxnet",
      "vethernet",    "loopback",    "vpn",        "tunnel",      "virtual",
      "hamachi",      "radmin",      "npcap",      "nordlynx",    "mullvad",
      "softether",
  };
  for (std::string_view sub : kVirtualSubstrings) {
    if (ContainsAsciiCaseInsensitive(desc, sub)) return true;
  }
  return false;
}

bool HasUeventLine(std::string_view uevent, std::string_view target_line) {
  size_t pos = 0;
  while (pos < uevent.size()) {
    const size_t nl = uevent.find('\n', pos);
    const size_t end = (nl == std::string_view::npos) ? uevent.size() : nl;
    std::string_view line = uevent.substr(pos, end - pos);
    if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
    if (line == target_line) return true;
    if (nl == std::string_view::npos) break;
    pos = nl + 1;
  }
  return false;
}

}  // namespace

ConnType ClassifyWindowsAdapter(uint32_t if_type, uint32_t tunnel_type, std::string_view description_utf8) {
  if (tunnel_type != kWinTunnelTypeNone) return ConnType::kUnknown;
  if (IsVirtualOrTunnelDescription(description_utf8)) return ConnType::kUnknown;
  if (if_type == kWinIfTypeIeee80211) return ConnType::kWifi;
  if (if_type == kWinIfTypeEthernetCsmacd || if_type == kWinIfTypeGigabitEthernet) return ConnType::kWired;
  return ConnType::kUnknown;
}

ConnType ClassifyLinuxSysfs(int arp_type, bool has_wireless_dir, std::string_view uevent, bool has_device_symlink) {
  if (arp_type == kLinuxArphrdLoopback) return ConnType::kUnknown;
  if (has_wireless_dir || HasUeventLine(uevent, "DEVTYPE=wlan")) return ConnType::kWifi;
  if (arp_type == kLinuxArphrdEther && has_device_symlink) return ConnType::kWired;
  return ConnType::kUnknown;
}

ConnType ConnTypeFromMemberFlags(uint8_t flags) {
  const uint8_t raw = static_cast<uint8_t>((flags & wire::kMemberFlagConnMask) >> wire::kMemberFlagConnShift);
  if (raw == wire::kConnWired) return ConnType::kWired;
  if (raw == wire::kConnWifi) return ConnType::kWifi;
  return ConnType::kUnknown;
}

uint8_t EncodeConnTypeInFlags(uint8_t flags, ConnType t) {
  uint8_t raw = wire::kConnUnknown;
  if (t == ConnType::kWired) {
    raw = wire::kConnWired;
  } else if (t == ConnType::kWifi) {
    raw = wire::kConnWifi;
  }
  return static_cast<uint8_t>((flags & static_cast<uint8_t>(~wire::kMemberFlagConnMask)) |
                              ((raw << wire::kMemberFlagConnShift) & wire::kMemberFlagConnMask));
}

}  // namespace doa4::rpo
