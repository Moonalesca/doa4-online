// The retail online proof's three answers by reading (Task 7 round 3b, second half, part C; ledger ruling R88 (3)) and
// the room's member table read behind the diagnostics switch (part D, R88 (6), R32). Pure functions over bytes: no SDK
// and no store (only the store's Record type and kMaxQosBytes). The host test (tests/host/rp_net_host_test.cpp) builds
// rp_net.cpp with rp_rules.cpp (for XnAddrBytes); rp_live.cpp reads the arguments from guest memory, calls these and
// writes the results. None of these answers has been asked in a run yet: each is "by reading".
//
// XNetQosListen(caller, XNKID* id, data, size, bits per second, flags) (fork: src/xenia/kernel/xam/xam_net.cc:1157-1215;
// the flag values xam_net.h:87-91). What each flag does in the stand-in's answer (the result is always 0, as the
// reference's is):
//   ENABLE (0x01)          listening on: nothing to keep (the reference only logs it)
//   DISABLE (0x02)         listening off: nothing to keep (logged only)
//   SET_DATA (0x04)        the data (size bytes at data) is the session's QoS data: put into the store (PutQos) when the
//                          id is the session this copy hosts (I2: only the hosting copy writes sessions/<id>.txt; the
//                          joiner's own listen on the host's id keeps nothing); the reference keeps it per session id
//   SET_BITSPERSEC (0x08)  the rate: nothing to keep (logged only)
//   RELEASE (0x10)         listening released: nothing to keep, nothing removed (the reference only logs it)
// The game sends flags 13 (ENABLE | SET_DATA | SET_BITSPERSEC) with 304 bytes at create, 4 on each member change, 16
// when the id changes (reading A4).
//
// XNetQosLookup (fork: xam_net.cc:1218-1384): the XNQOS block (xam_net.h:139-158; every field big-endian):
//   +0 count  +4 count pending  +8 n XNQOSINFO of 0x18 bytes:
//     +0 flags (u8) +1 reserved +2 probes sent (u16) +4 probes received (u16) +6 data length (u16) +8 data address (u32)
//     +12 rtt min (u16) +14 rtt median (u16) +16 up bits per second (u32) +20 down bits per second (u32)
// The stand-in's block: count n, 0 pending (the game waits, with no timeout, while it is not 0: reading B3); each info
// COMPLETE | TARGET_CONTACTED (0x01 | 0x02), and DATA_RECEIVED (0x08) with the data when the store holds a non-empty QoS
// data for that id (xam_net.cc:1330-1344, 1355-1356); probes sent and received = the probes asked (:1349-1350); both
// rtt values the copy's ping (DOA4_RP_PING; the reference gives 10, :1351-1352; under DOA4_RP=online one measured ping
// per console, real online Task 15); up and down 5 MiB (:1353-1354). The
// data blocks follow the infos in the same block, one after the other, in the order of the infos (the reference makes a
// second system-heap block per data, :1333, which XNetQosRelease never frees; one block is freed whole by the SDK's
// XNetQosRelease, sdk-rp xam_net.cpp:552-558).
//
// XNetXnAddrToInAddr(caller, XNADDR*, XNKID*, in_addr*) (fork: xam_net.cc:767-793): the XNADDR's ina (its first 4
// bytes, network order) when the XNADDR is exactly one copy's address record (rp_rules.h XnAddrBytes, copy 1 or 2);
// anything else is not answered.
//
// The room's member table (reading section C; re-read in the generated code: sub_8242BC58, recomp.11.cpp:10242-10289,
// takes the table at lis -31936 / addi -32304 = 0x833F81D0, the count at +6336, the id at +18 as a u64, a stride of
// 396): entry i at kMemberTable + 396*i, its name (16 bytes, strcpy'd) at +0, its id at +18.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "rp_meet.h"

namespace doa4::rp::net {

// ---- XNetQosListen ----
inline constexpr uint32_t kListenEnable = 0x01, kListenDisable = 0x02, kListenSetData = 0x04,
                          kListenSetBitsPerSec = 0x08, kListenRelease = 0x10;
// "enable|set_data|bits_per_sec" (the flags set, in that order of value; an unknown bit as 0x<hex>; "none" for 0).
std::string ListenFlags(uint32_t flags);

enum class ListenAction {
  kNothing,   // SET_DATA not set: nothing to keep
  kNoData,    // SET_DATA with no data (address 0 or size 0): nothing to keep (the reference returns at once)
  kTooLarge,  // more than meet::kMaxQosBytes bytes: not kept
  kNoId,      // the id could not be read: not kept
  kNotOurs,   // not the session this copy hosts (a joiner's listen, or no session hosted): not kept (I2)
  kPut,       // put into the store as the session's QoS data
};
ListenAction ListenDecision(uint32_t flags, uint32_t data_ptr, uint32_t size, std::optional<uint64_t> id,
                            std::optional<uint64_t> hosted);
std::string_view ActionText(ListenAction a);

// The QoS data as a record for the Putter (rp_session.h, ledger ruling R94: a failed put is put again by a later frame
// step): one key, qos=<uppercase hex>. QosFromRecord gives the bytes back, or no value for a record of another form.
meet::Record QosRecord(std::span<const uint8_t> data);
std::optional<std::vector<uint8_t>> QosFromRecord(const meet::Record& record);

// ---- XNetQosLookup ----
inline constexpr uint32_t kQosHeaderSize = 8, kQosInfoSize = 0x18;
inline constexpr uint32_t kMaxLookup = 64;  // consoles answered in one lookup (the game asks for at most 25 results)
inline constexpr uint8_t kInfoComplete = 0x01, kInfoContacted = 0x02, kInfoDataReceived = 0x08;
inline constexpr uint32_t kBitsPerSec = 5u * 1024u * 1024u;  // 5 MiB (xam_net.cc:1353-1354)
inline constexpr uint32_t kWsaEaccess = 10013;               // X_WSAEACCES: no place for the block (xam_net.cc:1226-1228)

// The 13 arguments as the SDK's export reads them (sdk-rp xam_net.cpp:1156-1160).
struct LookupRequest {
  uint32_t consoles = 0, xnaddrs = 0, ids = 0, keys = 0, gateways = 0, gateway_addrs = 0, service_ids = 0, probes = 0,
           bits = 0, flags = 0, event = 0, out = 0;
};
// No value with fewer than 13 arguments.
std::optional<LookupRequest> DecodeLookup(std::span<const uint32_t> args);

// The block's size for these data (one entry per console; no value: no QoS data for it).
uint32_t QosBlockSize(const std::vector<std::optional<std::vector<uint8_t>>>& data);
// The block's bytes (QosBlockSize of them) for a block at guest address `at` (see the top of this file).
std::vector<uint8_t> BuildQos(uint32_t at, uint32_t probes, uint32_t ping,
                              const std::vector<std::optional<std::vector<uint8_t>>>& data);
// Real online Task 15: one ping per entry (pings[i] in entry i's rtt min and median fields, each & 0xFFFF as above; the
// caller caps it, rpo_live.h PingFor); every other byte as the one-ping block's. The one-ping overload above is this one
// with `ping` repeated. Ruling R113: pings.size() != data.size() gives an EMPTY vector (a refusal, never a guess; the
// lookup hook's internal-error path).
std::vector<uint8_t> BuildQos(uint32_t at, uint32_t probes, std::span<const uint32_t> pings,
                              const std::vector<std::optional<std::vector<uint8_t>>>& data);

// Real online Task 15 fix round 1 (R118): a 32-bit FNV-1a of the bytes (offset basis 0x811C9DC5, prime 0x01000193), for
// the stand-in's QoS lines under online, so a run can tell whether the host's QoS data changed between its listens and
// which data a lookup handed out. Not a check of anything: a log fingerprint only.
uint32_t DataHash(std::span<const uint8_t> bytes);

// Live in-place RTT refresh for XNQOS blocks handed out by NetDll_XNetQosLookup until NetDll_XNetQosRelease.
// Because DOA4 issues XNetQosLookup at T~0ms on lobby entry (before Carrier finishes probing / P2P hole-punching)
// and re-reads XNQOSINFO.wRttMedInMsecs (+14) every frame without calling XNetQosLookup again until after a match,
// tracking active blocks and refreshing wRttMinInMsecs (+12) / wRttMedInMsecs (+14) in place keeps the lobby
// connection speed bars accurate as soon as real RTT measurements arrive.
struct LiveQosEntry {
  uint32_t info_offset = 0;  // kQosHeaderSize + i * kQosInfoSize
  uint32_t player_number = 0;
  uint16_t last_ms = 0;
};
struct LiveQosUpdate {
  uint32_t guest_addr = 0;  // block_addr + info_offset + 12 (wRttMinInMsecs; +14 is wRttMedInMsecs)
  uint16_t rtt_ms = 0;
};
class LiveQosTracker {
 public:
  static constexpr size_t kMaxBlocks = 256u;
  void Track(uint32_t block_addr, std::vector<LiveQosEntry> entries);
  bool Release(uint32_t block_addr);
  void Clear();
  size_t Count() const { return blocks_.size(); }
  std::vector<LiveQosUpdate> CollectUpdates(const std::function<std::optional<uint32_t>(uint32_t)>& ping_fn);

 private:
  struct Block {
    uint32_t addr = 0;
    std::vector<LiveQosEntry> entries;
  };
  std::vector<Block> blocks_;
};

// ---- XNetXnAddrToInAddr ----
// The in_addr (4 bytes, network order) for an XNADDR that is copy 1's or copy 2's address record; else no value.
std::optional<std::array<uint8_t, 4>> InAddrFor(std::span<const uint8_t, 36> xnaddr);
// The copy (1 or 2) whose address record the XNADDR is, or 0.
int CopyOf(std::span<const uint8_t, 36> xnaddr);

// ---- the room's member table (diagnostics) ----
inline constexpr uint32_t kMemberTable = 0x833F81D0;
inline constexpr uint32_t kMemberStride = 396;
inline constexpr uint32_t kMemberCountAt = kMemberTable + 6336;  // 0x833F9A90
inline constexpr uint32_t kMaxMembers = 16;
inline constexpr uint32_t kNameBytes = 16, kIdAt = 18;

struct Member {
  std::optional<std::array<uint8_t, kNameBytes>> name;  // no value: not readable
  std::optional<uint64_t> id;                           // no value: not readable
};
// The name's bytes up to its first 0 byte: each byte from 0x20 to 0x7E but '<' as itself, every other byte as <NN>
// (two uppercase hex digits); then, when a byte after that 0 is not 0, " +<the 16 bytes as hex>".
std::string NameText(const std::array<uint8_t, kNameBytes>& name);
// "count=<n> [<i>: name=<text> id=<16 hex>; ...]" for the entries below the count (each field "?" when not readable);
// "count=<n> (above 16: not walked)" for a count above kMaxMembers (members is then not read).
std::string RoomText(uint32_t count, const std::vector<Member>& members);

}  // namespace doa4::rp::net
