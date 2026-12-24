// The retail online proof's three answers by reading and the room's member table (rp_net.h). Standard library only, with
// rp_rules.cpp for XnAddrBytes: the host test builds this file with it.
#include "rp_net.h"

#include <algorithm>
#include <cstdio>

#include "rp_rules.h"

namespace doa4::rp::net {
namespace {

void Put16(std::vector<uint8_t>& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 8);
  b[at + 1] = uint8_t(v);
}
void Put32(std::vector<uint8_t>& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 24);
  b[at + 1] = uint8_t(v >> 16);
  b[at + 2] = uint8_t(v >> 8);
  b[at + 3] = uint8_t(v);
}
constexpr char kHex[] = "0123456789ABCDEF";
std::string Hex(std::span<const uint8_t> bytes) {
  std::string out;
  out.reserve(bytes.size() * 2);
  for (uint8_t b : bytes) {
    out += kHex[b >> 4];
    out += kHex[b & 0xF];
  }
  return out;
}
int Nibble(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;  // lowercase is another form: refused
}

}  // namespace

std::string ListenFlags(uint32_t flags) {
  if (flags == 0) return "none";
  static constexpr std::pair<uint32_t, const char*> kNames[] = {{kListenEnable, "enable"},
                                                                {kListenDisable, "disable"},
                                                                {kListenSetData, "set_data"},
                                                                {kListenSetBitsPerSec, "bits_per_sec"},
                                                                {kListenRelease, "release"}};
  std::string out;
  uint32_t known = 0;
  for (const auto& [bit, name] : kNames) {
    known |= bit;
    if ((flags & bit) == 0) continue;
    if (!out.empty()) out += '|';
    out += name;
  }
  if (const uint32_t rest = flags & ~known) {
    char text[16];
    std::snprintf(text, sizeof text, "0x%X", rest);
    if (!out.empty()) out += '|';
    out += text;
  }
  return out;
}

ListenAction ListenDecision(uint32_t flags, uint32_t data_ptr, uint32_t size, std::optional<uint64_t> id,
                            std::optional<uint64_t> hosted) {
  if ((flags & kListenSetData) == 0) return ListenAction::kNothing;
  if (data_ptr == 0 || size == 0) return ListenAction::kNoData;
  if (size > meet::kMaxQosBytes) return ListenAction::kTooLarge;
  if (!id) return ListenAction::kNoId;
  if (!hosted || *hosted != *id) return ListenAction::kNotOurs;
  return ListenAction::kPut;
}

std::string_view ActionText(ListenAction a) {
  switch (a) {
    case ListenAction::kNothing: return "nothing to keep";
    case ListenAction::kNoData: return "no data";
    case ListenAction::kTooLarge: return "above 4096 bytes";
    case ListenAction::kNoId: return "id not readable";
    case ListenAction::kNotOurs: return "not this copy's session";
    case ListenAction::kPut: return "put";
  }
  return "?";
}

meet::Record QosRecord(std::span<const uint8_t> data) { return meet::Record{{"qos", Hex(data)}}; }

std::optional<std::vector<uint8_t>> QosFromRecord(const meet::Record& record) {
  if (record.size() != 1) return std::nullopt;
  const auto it = record.find("qos");
  if (it == record.end() || it->second.size() % 2 != 0) return std::nullopt;
  std::vector<uint8_t> out;
  out.reserve(it->second.size() / 2);
  for (size_t i = 0; i < it->second.size(); i += 2) {
    const int hi = Nibble(it->second[i]), lo = Nibble(it->second[i + 1]);
    if (hi < 0 || lo < 0) return std::nullopt;
    out.push_back(uint8_t(hi << 4 | lo));
  }
  return out;
}

std::optional<LookupRequest> DecodeLookup(std::span<const uint32_t> args) {
  if (args.size() < 13) return std::nullopt;
  LookupRequest r;
  r.consoles = args[1];
  r.xnaddrs = args[2];
  r.ids = args[3];
  r.keys = args[4];
  r.gateways = args[5];
  r.gateway_addrs = args[6];
  r.service_ids = args[7];
  r.probes = args[8];
  r.bits = args[9];
  r.flags = args[10];
  r.event = args[11];
  r.out = args[12];
  return r;
}

uint32_t QosBlockSize(const std::vector<std::optional<std::vector<uint8_t>>>& data) {
  uint64_t size = kQosHeaderSize + uint64_t(kQosInfoSize) * data.size();
  for (const auto& d : data) {
    if (d) size += d->size();
  }
  return uint32_t(size);
}

std::vector<uint8_t> BuildQos(uint32_t at, uint32_t probes, uint32_t ping,
                              const std::vector<std::optional<std::vector<uint8_t>>>& data) {
  const std::vector<uint32_t> pings(data.size(), ping);
  return BuildQos(at, probes, std::span<const uint32_t>(pings), data);
}

std::vector<uint8_t> BuildQos(uint32_t at, uint32_t probes, std::span<const uint32_t> pings,
                              const std::vector<std::optional<std::vector<uint8_t>>>& data) {
  if (pings.size() != data.size()) return {};  // R113: a refusal, never a guess
  std::vector<uint8_t> b(QosBlockSize(data), 0);
  Put32(b, 0, uint32_t(data.size()));
  Put32(b, 4, 0);  // nothing pending
  size_t next = kQosHeaderSize + size_t(kQosInfoSize) * data.size();
  for (size_t i = 0; i < data.size(); ++i) {
    const size_t info = kQosHeaderSize + kQosInfoSize * i;
    uint8_t flags = kInfoComplete | kInfoContacted;
    if (data[i] && !data[i]->empty()) {
      flags |= kInfoDataReceived;
      Put16(b, info + 6, uint32_t(data[i]->size()));
      Put32(b, info + 8, at + uint32_t(next));
      std::copy(data[i]->begin(), data[i]->end(), b.begin() + ptrdiff_t(next));
      next += data[i]->size();
    }
    b[info] = flags;
    Put16(b, info + 2, probes & 0xFFFF);
    Put16(b, info + 4, probes & 0xFFFF);
    Put16(b, info + 12, pings[i] & 0xFFFF);
    Put16(b, info + 14, pings[i] & 0xFFFF);
    Put32(b, info + 16, kBitsPerSec);
    Put32(b, info + 20, kBitsPerSec);
  }
  return b;
}

uint32_t DataHash(std::span<const uint8_t> bytes) {
  uint32_t h = 0x811C9DC5u;
  for (uint8_t b : bytes) {
    h ^= b;
    h *= 0x01000193u;
  }
  return h;
}

void LiveQosTracker::Track(uint32_t block_addr, std::vector<LiveQosEntry> entries) {
  if (block_addr == 0u) return;
  Release(block_addr);
  if (blocks_.size() >= kMaxBlocks) {
    blocks_.erase(blocks_.begin());
  }
  blocks_.push_back(Block{block_addr, std::move(entries)});
}

bool LiveQosTracker::Release(uint32_t block_addr) {
  if (block_addr == 0u) return false;
  const auto it = std::remove_if(blocks_.begin(), blocks_.end(),
                                 [block_addr](const Block& b) { return b.addr == block_addr; });
  if (it == blocks_.end()) return false;
  blocks_.erase(it, blocks_.end());
  return true;
}

void LiveQosTracker::Clear() { blocks_.clear(); }

std::vector<LiveQosUpdate> LiveQosTracker::CollectUpdates(
    const std::function<std::optional<uint32_t>(uint32_t)>& ping_fn) {
  std::vector<LiveQosUpdate> out;
  if (!ping_fn || blocks_.empty()) return out;
  for (Block& b : blocks_) {
    for (LiveQosEntry& e : b.entries) {
      if (e.player_number == 0u) continue;
      const std::optional<uint32_t> measured = ping_fn(e.player_number);
      if (!measured) continue;
      const uint16_t clamped = uint16_t(std::min<uint32_t>(*measured, 65535u));
      if (clamped == e.last_ms) continue;
      e.last_ms = clamped;
      out.push_back(LiveQosUpdate{b.addr + e.info_offset + 12u, clamped});
    }
  }
  return out;
}

int CopyOf(std::span<const uint8_t, 36> xnaddr) {
  for (int k = 1; k <= 2; ++k) {
    const std::array<uint8_t, 36> record = XnAddrBytes(k);
    if (std::equal(record.begin(), record.end(), xnaddr.begin())) return k;
  }
  return 0;
}

std::optional<std::array<uint8_t, 4>> InAddrFor(std::span<const uint8_t, 36> xnaddr) {
  if (CopyOf(xnaddr) == 0) return std::nullopt;
  return std::array<uint8_t, 4>{xnaddr[0], xnaddr[1], xnaddr[2], xnaddr[3]};
}

std::string NameText(const std::array<uint8_t, kNameBytes>& name) {
  std::string out;
  size_t i = 0;
  for (; i < name.size() && name[i] != 0; ++i) {
    const uint8_t c = name[i];
    if (c >= 0x20 && c <= 0x7E && c != '<') {
      out += char(c);
    } else {
      out += '<';
      out += kHex[c >> 4];
      out += kHex[c & 0xF];
      out += '>';
    }
  }
  const bool rest = std::any_of(name.begin() + ptrdiff_t(std::min(i, name.size())), name.end(),
                                [](uint8_t c) { return c != 0; });
  if (rest) out += " +" + Hex(name);
  return out;
}

std::string RoomText(uint32_t count, const std::vector<Member>& members) {
  std::string out = "count=" + std::to_string(count);
  if (count > kMaxMembers) return out + " (above 16: not walked)";
  out += " [";
  for (uint32_t i = 0; i < count; ++i) {
    if (i) out += "; ";
    const Member m = i < members.size() ? members[i] : Member{};
    char id[24] = "?";
    if (m.id) std::snprintf(id, sizeof id, "%016llX", static_cast<unsigned long long>(*m.id));
    out += std::to_string(i) + ": name=" + (m.name ? NameText(*m.name) : std::string("?")) + " id=" + id;
  }
  return out + "]";
}

}  // namespace doa4::rp::net
