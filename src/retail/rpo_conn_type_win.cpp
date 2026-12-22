// Windows outbound connection-type detection via GetBestInterfaceEx + GetAdaptersAddresses. See rpo_conn_type.h.
#include "rpo_conn_type.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <windows.h>

#include <string>
#include <vector>

namespace doa4::rpo {
namespace {

std::string WideToUtf8(const wchar_t* wstr) {
  if (!wstr || !*wstr) return {};
  const int needed = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, nullptr, 0, nullptr, nullptr);
  if (needed <= 1) return {};
  std::string out(static_cast<size_t>(needed - 1), '\0');
  if (WideCharToMultiByte(CP_UTF8, 0, wstr, -1, out.data(), needed, nullptr, nullptr) <= 0) {
    return {};
  }
  return out;
}

}  // namespace

ConnType DetectConnTypeForServer(uint32_t server_ipv4_host_order, uint16_t server_port) {
  if (server_ipv4_host_order == 0) return ConnType::kUnknown;

  sockaddr_in dst{};
  dst.sin_family = AF_INET;
  dst.sin_port = htons(server_port != 0 ? server_port : uint16_t{443});
  dst.sin_addr.s_addr = htonl(server_ipv4_host_order);

  DWORD best_if = 0;
  if (GetBestInterfaceEx(reinterpret_cast<sockaddr*>(&dst), &best_if) != NO_ERROR) {
    return ConnType::kUnknown;
  }

  ULONG size = 16u * 1024u;
  std::vector<uint8_t> buf(size);
  ULONG r = ERROR_BUFFER_OVERFLOW;
  for (int attempt = 0; attempt < 3; ++attempt) {
    r = GetAdaptersAddresses(AF_INET,
                             GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, nullptr,
                             reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buf.data()), &size);
    if (r != ERROR_BUFFER_OVERFLOW) break;
    buf.resize(size);
  }
  if (r != NO_ERROR) return ConnType::kUnknown;

  for (const IP_ADAPTER_ADDRESSES* a = reinterpret_cast<const IP_ADAPTER_ADDRESSES*>(buf.data()); a != nullptr;
       a = a->Next) {
    if (a->IfIndex != best_if) continue;
    if (a->OperStatus != IfOperStatusUp) return ConnType::kUnknown;
    return ClassifyWindowsAdapter(a->IfType, a->TunnelType, WideToUtf8(a->Description));
  }
  return ConnType::kUnknown;
}

}  // namespace doa4::rpo
