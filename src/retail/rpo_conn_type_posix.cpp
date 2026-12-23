// Linux/POSIX outbound connection-type detection via connected UDP getsockname + getifaddrs + /sys/class/net/<if>.
#include "rpo_conn_type.h"

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>

namespace doa4::rpo {
namespace {

class SocketFd {
 public:
  explicit SocketFd(int fd) : fd_(fd) {}
  ~SocketFd() {
    if (fd_ >= 0) ::close(fd_);
  }
  SocketFd(const SocketFd&) = delete;
  SocketFd& operator=(const SocketFd&) = delete;

  int get() const { return fd_; }

 private:
  int fd_ = -1;
};

}  // namespace

ConnType DetectConnTypeForServer(uint32_t server_ipv4_host_order, uint16_t server_port) {
  if (server_ipv4_host_order == 0) return ConnType::kUnknown;

  SocketFd fd(::socket(AF_INET, SOCK_DGRAM, 0));
  if (fd.get() < 0) return ConnType::kUnknown;

  sockaddr_in dst{};
  dst.sin_family = AF_INET;
  dst.sin_port = htons(server_port != 0 ? server_port : uint16_t{443});
  dst.sin_addr.s_addr = htonl(server_ipv4_host_order);

  if (::connect(fd.get(), reinterpret_cast<const sockaddr*>(&dst), sizeof(dst)) != 0) {
    return ConnType::kUnknown;
  }

  sockaddr_in local{};
  socklen_t local_len = sizeof(local);
  if (::getsockname(fd.get(), reinterpret_cast<sockaddr*>(&local), &local_len) != 0 ||
      local_len < sizeof(local) || local.sin_family != AF_INET) {
    return ConnType::kUnknown;
  }

  const uint32_t local_addr = local.sin_addr.s_addr;
  if (local_addr == 0) return ConnType::kUnknown;

  ifaddrs* list = nullptr;
  if (::getifaddrs(&list) != 0 || !list) return ConnType::kUnknown;

  std::string ifname;
  for (const ifaddrs* a = list; a != nullptr; a = a->ifa_next) {
    if (!a->ifa_name || !a->ifa_addr || a->ifa_addr->sa_family != AF_INET) continue;
    if ((a->ifa_flags & IFF_UP) == 0) continue;
    const auto* sin = reinterpret_cast<const sockaddr_in*>(a->ifa_addr);
    if (sin->sin_addr.s_addr == local_addr) {
      ifname = a->ifa_name;
      break;
    }
  }
  ::freeifaddrs(list);

  if (ifname.empty() || ifname.find('/') != std::string::npos) return ConnType::kUnknown;

  const std::filesystem::path net_dir = std::filesystem::path("/sys/class/net") / ifname;

  int arp_type = -1;
  {
    std::ifstream type_file(net_dir / "type");
    if (!(type_file >> arp_type)) arp_type = -1;
  }

  std::error_code ec;
  const bool has_wireless_dir = std::filesystem::is_directory(net_dir / "wireless", ec) && !ec;

  std::string uevent;
  {
    std::ifstream uevent_file(net_dir / "uevent");
    if (uevent_file) {
      uevent.assign(std::istreambuf_iterator<char>(uevent_file), std::istreambuf_iterator<char>());
    }
  }

  ec.clear();
  const bool has_device_symlink = std::filesystem::exists(net_dir / "device", ec) && !ec;

  return ClassifyLinuxSysfs(arp_type, has_wireless_dir, uevent, has_device_symlink);
}

}  // namespace doa4::rpo
