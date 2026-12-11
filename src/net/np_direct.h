// src/net/np_direct.h - DOA4_DIRECT_NET, the kill switch of direct GekkoNet I/O (hot paths U8 / N3). Header-only, pure.
// On by default; DOA4_DIRECT_NET=0 gives back the I/O-thread rings (np_transport) and a malloc per received packet
// (np_gekko). Read when a transport starts and when a GekkoNet session is created, never per packet. Local only: both
// settings put the same bytes on the wire, so the two sides of a match need not agree.
#pragma once
#include <cstdlib>
#include <string_view>

namespace doa4::np::net {

inline bool DirectNetEnabled() {
  const char* v = std::getenv("DOA4_DIRECT_NET");
  return v == nullptr || std::string_view(v) != "0";
}

}  // namespace doa4::np::net
