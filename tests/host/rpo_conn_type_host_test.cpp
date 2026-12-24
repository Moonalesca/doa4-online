// Host test for DOA ONLINE connection type classifier & member flag helpers (src/retail/rpo_conn_type.{h,cpp}).
#include "../../src/retail/rpo_conn_type.h"

#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string_view>

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::cerr << "FAIL line " << line << ": " << expr << "\n";
  }
}

#define CHECK(expr) Check(static_cast<bool>(expr), #expr, __LINE__)

using doa4::rpo::ClassifyLinuxSysfs;
using doa4::rpo::ClassifyWindowsAdapter;
using doa4::rpo::ConnType;
using doa4::rpo::ConnTypeFromMemberFlags;
using doa4::rpo::EncodeConnTypeInFlags;

constexpr uint32_t kIfTypeEthernetCsmacd = 6;
constexpr uint32_t kIfTypeSoftwareLoopback = 24;
constexpr uint32_t kIfTypeIeee80211 = 71;
constexpr uint32_t kIfTypeGigabitEthernet = 117;
constexpr uint32_t kIfTypeTunnel = 131;

constexpr int kArphrdEther = 1;
constexpr int kArphrdLoopback = 772;
constexpr int kArphrdNone = 65534;

void TestWindowsClassifier() {
  CHECK(ClassifyWindowsAdapter(kIfTypeIeee80211, 0, "Intel(R) Wi-Fi 6 AX200 160MHz") == ConnType::kWifi);
  CHECK(ClassifyWindowsAdapter(kIfTypeIeee80211, 0, "") == ConnType::kWifi);

  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "Intel(R) Ethernet Controller") == ConnType::kWired);
  CHECK(ClassifyWindowsAdapter(kIfTypeGigabitEthernet, 0, "Realtek PCIe GbE Family Controller") == ConnType::kWired);

  // Non-zero tunnel type must never classify as wired or wifi.
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 1, "Intel(R) Ethernet Controller") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeIeee80211, 2, "Intel(R) Wi-Fi 6 AX200 160MHz") == ConnType::kUnknown);

  // Virtual / VPN / tunnel adapter descriptions must classify as kUnknown.
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "TAP-Windows Adapter") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "TAP-Windows Adapter V9") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "WireGuard") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "WireGuard Tunnel") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "Hyper-V Virtual Ethernet") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "Hyper-V Virtual Ethernet Adapter") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "ZeroTier") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "ZeroTier Virtual Port") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "Tailscale") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "Tailscale Tunnel") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "vEthernet (WSL)") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "VMware Virtual Ethernet Adapter") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "VirtualBox Host-Only Ethernet Adapter") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeEthernetCsmacd, 0, "OpenVPN TAP-Windows6") == ConnType::kUnknown);

  // Loopback and unknown interface types.
  CHECK(ClassifyWindowsAdapter(kIfTypeSoftwareLoopback, 0, "Software Loopback Interface 1") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(kIfTypeTunnel, 0, "Microsoft Teredo Tunneling Adapter") == ConnType::kUnknown);
  CHECK(ClassifyWindowsAdapter(0, 0, "Unknown") == ConnType::kUnknown);
}

void TestLinuxClassifier() {
  CHECK(ClassifyLinuxSysfs(kArphrdEther, true, "", true) == ConnType::kWifi);
  CHECK(ClassifyLinuxSysfs(kArphrdEther, true, "", false) == ConnType::kWifi);
  CHECK(ClassifyLinuxSysfs(kArphrdEther, false, "DEVTYPE=wlan\n", false) == ConnType::kWifi);
  CHECK(ClassifyLinuxSysfs(kArphrdEther, false, "INTERFACE=wlan0\nDEVTYPE=wlan\nIFINDEX=3\n", true) ==
        ConnType::kWifi);
  CHECK(ClassifyLinuxSysfs(kArphrdEther, false, "DEVTYPE=wlan_other\n", false) == ConnType::kUnknown);

  CHECK(ClassifyLinuxSysfs(kArphrdEther, false, "", true) == ConnType::kWired);
  CHECK(ClassifyLinuxSysfs(kArphrdEther, false, "INTERFACE=enp3s0\nIFINDEX=2\n", true) == ConnType::kWired);

  // Bridge / veth / tun without /device symlink must be kUnknown.
  CHECK(ClassifyLinuxSysfs(kArphrdEther, false, "", false) == ConnType::kUnknown);
  CHECK(ClassifyLinuxSysfs(kArphrdEther, false, "DEVTYPE=bridge\n", false) == ConnType::kUnknown);

  // Loopback and non-Ethernet ARP types must be kUnknown.
  CHECK(ClassifyLinuxSysfs(kArphrdLoopback, false, "", false) == ConnType::kUnknown);
  CHECK(ClassifyLinuxSysfs(kArphrdLoopback, true, "DEVTYPE=wlan\n", true) == ConnType::kUnknown);
  CHECK(ClassifyLinuxSysfs(kArphrdNone, false, "", false) == ConnType::kUnknown);
  CHECK(ClassifyLinuxSysfs(-1, false, "", false) == ConnType::kUnknown);
}

void TestMemberFlagEncoding() {
  static_assert(static_cast<uint8_t>(ConnType::kUnknown) == doa4::rpo::wire::kConnUnknown);
  static_assert(static_cast<uint8_t>(ConnType::kWired) == doa4::rpo::wire::kConnWired);
  static_assert(static_cast<uint8_t>(ConnType::kWifi) == doa4::rpo::wire::kConnWifi);

  CHECK(ConnTypeFromMemberFlags(0x00) == ConnType::kUnknown);
  CHECK(ConnTypeFromMemberFlags(0x01) == ConnType::kUnknown);
  CHECK(ConnTypeFromMemberFlags(0x02) == ConnType::kWired);
  CHECK(ConnTypeFromMemberFlags(0x03) == ConnType::kWired);
  CHECK(ConnTypeFromMemberFlags(0x04) == ConnType::kWifi);
  CHECK(ConnTypeFromMemberFlags(0x05) == ConnType::kWifi);

  // Invalid conn bits value 3 must map to kUnknown.
  CHECK(ConnTypeFromMemberFlags(0x06) == ConnType::kUnknown);
  CHECK(ConnTypeFromMemberFlags(0x07) == ConnType::kUnknown);
  CHECK(ConnTypeFromMemberFlags(0xFF) == ConnType::kUnknown);

  // Encoding preserves host bit (bit 0) and other unrelated bits, while replacing bits 1..2.
  CHECK(EncodeConnTypeInFlags(0x01, ConnType::kWired) == 0x03);
  CHECK(EncodeConnTypeInFlags(0x01, ConnType::kWifi) == 0x05);
  CHECK(EncodeConnTypeInFlags(0x05, ConnType::kUnknown) == 0x01);
  CHECK(EncodeConnTypeInFlags(0x00, ConnType::kWifi) == 0x04);
  CHECK(EncodeConnTypeInFlags(0xF9, ConnType::kWired) == 0xFB);
  CHECK(EncodeConnTypeInFlags(0x01, static_cast<ConnType>(3)) == 0x01);

  for (uint8_t base : {uint8_t{0x00}, uint8_t{0x01}, uint8_t{0xA8}, uint8_t{0xFF}}) {
    for (ConnType t : {ConnType::kUnknown, ConnType::kWired, ConnType::kWifi}) {
      const uint8_t encoded = EncodeConnTypeInFlags(base, t);
      CHECK((encoded & doa4::rpo::wire::kMemberFlagHost) == (base & doa4::rpo::wire::kMemberFlagHost));
      CHECK((encoded & static_cast<uint8_t>(~doa4::rpo::wire::kMemberFlagConnMask)) ==
            (base & static_cast<uint8_t>(~doa4::rpo::wire::kMemberFlagConnMask)));
      CHECK(ConnTypeFromMemberFlags(encoded) == t);
    }
  }
}

}  // namespace

int main() {
  TestWindowsClassifier();
  TestLinuxClassifier();
  TestMemberFlagEncoding();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
