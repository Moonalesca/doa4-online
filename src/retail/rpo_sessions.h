// Real online, milestone 1, the session identity round (ledger R298; design
// notes/plans/2026-11-24-doa4-real-online-m1/2026-11-27-session-identity-design.md): the game keeps several sessions at
// once, and the SDK now hands out a distinct session object per XamSessionCreateHandle (sdk-ro
// rex/system/xam/session_handle.h). This table tells them apart for rp_live.cpp: it maps each session OBJECT (the first
// big-endian word of every XSessionCreate, Delete, Leave, Start and End buffer) to what the stand-in made of its create,
// so each report goes to its own session's sid, or to nobody.
//
// Kinds of entry:
// - ROOM: a host create (the host bit) or a join (the matchmaking bit) begun through the server, with its sid, whether
//   this player hosts it, the client ticket of the create that made it, and whether this player has LEFT it (a host
//   create begun while a joined room lives posts that room's ROOM_LEAVE first and marks it left: LeaveJoinedBefore).
// - LOCAL: a create with neither bit (flags 0x4, the stats-only session of the reset-box flow and Survival; design D5,
//   ledger L22bb census 0x2f / 0x2e / 0x4). Answered locally, nothing about it is reported to the server.
// - no entry: a create that was refused, cancelled, superseded or never delivered (DropTicket), a session object from
//   before this table (the legacy 0xDEADF00D), or object 0. Its reports are not posted.
//
// Pure logic: no I/O, no lock of its own (the caller holds one), host-tested (tests/host/rpo_sessions_host_test.cpp).
#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

#include "rp_session.h"

namespace doa4::rpo::sessions {

inline constexpr uint32_t kMatchmakingBit = 0x8;  // XSESSION_CREATE_USES_MATCHMAKING; the host bit is
                                                  // rp::session::kHostFlag (rp_session.h:91), reused

enum class Shape { kHost, kJoin, kLocal };
// kHost: the host bit. kJoin: no host bit, the matchmaking bit. kLocal: neither (the stats-only create, flags 0x4: the
// reset-box flow and Survival; design D5, ledger L22bb census 0x2f / 0x2e / 0x4).
constexpr Shape ShapeOf(uint32_t flags) {
  if ((flags & rp::session::kHostFlag) != 0) return Shape::kHost;
  if ((flags & kMatchmakingBit) != 0) return Shape::kJoin;
  return Shape::kLocal;
}

enum class Kind { kDelete, kLeave, kOther };  // kOther: start, end
enum class What { kPost, kLocal, kLeft, kUnknown };
struct Route {
  What what = What::kUnknown;
  uint64_t sid = 0;
};

inline constexpr uint32_t kMaxLeaveXuids = 16;
enum class LeaveWho { kRemote, kSelf, kUnknown };
// Classifies a session leave (XGI 0x000B0013) by its XUID list against this copy's XUID:
//   nullopt, empty list, or self_xuid == 0 -> kUnknown (fall back to the old path)
//   any entry equal to self_xuid (all 64 bits) -> kSelf
//   otherwise -> kRemote
LeaveWho ClassifyLeave(const std::optional<std::vector<uint64_t>>& xuids, uint64_t self_xuid);
const char* LeaveWhoName(LeaveWho w);

// Reads the big-endian 64-bit XUID list from an XGI 0x000B0013 buffer (+4 count, +8 guest array pointer) using
// `read32(uint32_t) -> std::optional<uint32_t>`. Returns std::nullopt when buffer/array is 0, count is 0 or above
// kMaxLeaveXuids, address arithmetic would wrap 32 bits, or any read fails.
template <typename Read32Fn>
std::optional<std::vector<uint64_t>> ReadLeaveXuids(uint32_t buffer, Read32Fn&& read32) {
  if (buffer == 0 || buffer > 0xFFFFFFFFu - 8u) return std::nullopt;
  const std::optional<uint32_t> count = read32(buffer + 4u);
  const std::optional<uint32_t> array = read32(buffer + 8u);
  if (!count || !array || *count == 0 || *count > kMaxLeaveXuids || *array == 0) return std::nullopt;
  if (uint64_t(*array) + uint64_t(*count) * 8ull > 0x100000000ull) return std::nullopt;
  std::vector<uint64_t> out;
  out.reserve(*count);
  for (uint32_t i = 0; i < *count; ++i) {
    const uint32_t addr = *array + i * 8u;
    const std::optional<uint32_t> hi = read32(addr);
    const std::optional<uint32_t> lo = read32(addr + 4u);
    if (!hi || !lo) return std::nullopt;
    out.push_back((uint64_t(*hi) << 32) | uint64_t(*lo));
  }
  return out;
}

class Table {  // not thread-safe: the caller holds its own lock
 public:
  // `ticket`: the rpo::live ticket of the create that made the entry (never 0 for a room). Object 0 (a create whose
  // buffer named no object): no entry is made, so its reports stay kUnknown and it is never left.
  void PutRoom(uint32_t object, uint64_t sid, bool host, uint32_t ticket);  // replaces any entry of `object`
  void PutLocal(uint32_t object);                                            // replaces any entry of `object`
  // The entry made by the create with this ticket is removed, if it is still that create's entry (a create that was
  // refused, cancelled, superseded or never delivered). ticket 0 or no such entry: nothing.
  void DropTicket(uint32_t ticket);
  // Every ROOM entry other than `object` that this player JOINED (host == false) and has not left: marked left, its sid
  // returned (ascending by object). Called right before a host create is begun.
  std::vector<uint64_t> LeaveJoinedBefore(uint32_t object);
  // True when an active joined ROOM entry (room && !host && !left) exists for `sid` on an object other than
  // `exclude_object`.
  bool HasActiveJoined(uint32_t exclude_object, uint64_t sid) const;
  // Returns the sid of `object` when it is an active joined ROOM entry (room && !host && !left), else std::nullopt.
  std::optional<uint64_t> ActiveJoinedSid(uint32_t object) const;
  // Like LeaveJoinedBefore, except active joined entries matching `keep_sid` stay untouched for an in-place claim.
  std::vector<uint64_t> LeaveJoinedExcept(uint32_t object, uint64_t keep_sid);
  // Marks every active joined ROOM entry (excluding `exclude_object`) matching `sid` as left (sid 0 is a no-op).
  void MarkJoinedLeft(uint32_t exclude_object, uint64_t sid);
  // Finishes a host create/claim: if `object` still holds `ticket`, updates its sid to `final_sid`; then marks any
  // active joined ROOM entry for `mark_left_sid` (other than `object`) as left so its later XSessionDelete is ignored.
  void FinishHostCreate(uint32_t object, uint32_t ticket, uint64_t final_sid, uint64_t mark_left_sid);
  // Where a report for `object` goes:
  //   ROOM, not left -> {kPost, sid}; and a kLeave on a JOINED room marks it left (a host's leave never does: R105, the
  //                     game's leave on a host is its report of a member leaving, and the host goes on hosting; a leave
  //                     that names only other players never reaches Report (ClassifyLeave))
  //   ROOM, left     -> {kLeft, sid}
  //   LOCAL          -> {kLocal, 0}
  //   no entry, or object 0 -> kUnknown
  // kDelete erases the entry after the answer.
  Route Report(uint32_t object, Kind kind);
  size_t Size() const;

 private:
  struct Entry {
    bool room = false;  // false: LOCAL
    uint64_t sid = 0;
    bool host = false;
    bool left = false;
    uint32_t ticket = 0;
  };
  std::map<uint32_t, Entry> entries_;
};

}  // namespace doa4::rpo::sessions
