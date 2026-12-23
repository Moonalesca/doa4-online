// Pure connection-type classifier, wire flag helpers, and OS outbound-interface detection (Windows + POSIX/Linux).
// Standard library + rpo_wire.h constants only in this header so host tests stay platform-independent.
#pragma once

#include <cstdint>
#include <string_view>

#include "rpo_wire.h"

namespace doa4::rpo {

enum class ConnType : uint8_t {
  kUnknown = 0,
  kWired = 1,
  kWifi = 2,
};

static_assert(static_cast<uint8_t>(ConnType::kUnknown) == wire::kConnUnknown);
static_assert(static_cast<uint8_t>(ConnType::kWired) == wire::kConnWired);
static_assert(static_cast<uint8_t>(ConnType::kWifi) == wire::kConnWifi);

// Pure classifiers for Windows IP Helper adapter metadata and Linux /sys/class/net/<iface> metadata.
ConnType ClassifyWindowsAdapter(uint32_t if_type, uint32_t tunnel_type, std::string_view description_utf8);
ConnType ClassifyLinuxSysfs(int arp_type, bool has_wireless_dir, std::string_view uevent, bool has_device_symlink);

// Queries the OS routing table / outbound interface toward server_ipv4_host_order:server_port.
// Implemented in rpo_conn_type_win.cpp (Windows) and rpo_conn_type_posix.cpp (Linux/POSIX).
ConnType DetectConnTypeForServer(uint32_t server_ipv4_host_order, uint16_t server_port);

// Extracts or encodes bits 1..2 of wire::Member::flags while preserving bit 0 (kMemberFlagHost) and other bits.
ConnType ConnTypeFromMemberFlags(uint8_t flags);
uint8_t EncodeConnTypeInFlags(uint8_t flags, ConnType t);

}  // namespace doa4::rpo
