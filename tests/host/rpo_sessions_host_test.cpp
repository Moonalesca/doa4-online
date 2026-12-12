// Host test for the session identity round (ledger R298): the SDK's session handles and objects (sdk-ro
// include/rex/system/xam/session_handle.h, standard library only) and the stand-in's session table
// (src/retail/rpo_sessions.h, rpo_sessions.cpp). Built and run by run_rpo_sessions_test.bat. Writes no file, opens no
// socket.
//
// Oracles: the plan's values (notes/plans/2026-11-24-doa4-real-online-m1/2026-11-27-session-identity-plan.md, Task 1
// Step 1 and Task 2 Step 1), written here as literals and never through the header's own constants: an object is
// 0xDEAD0001 | (n << 2) for n in 1..0x3FFF, so n = 1 -> 0xDEAD0005, n = 2 -> 0xDEAD0009, n = 0x3FFF -> 0xDEADFFFD, and
// the legacy object 0xDEADF00D is n = 0x3C03 (0x3C03 << 2 = 0xF00C), the index never handed out. The create flags of
// the census (ledger L22bb): 0x2f host, 0x2e join, 0x4 the stats-only session; the host bit 0x1
// (XSESSION_CREATE_HOST, rp_session.h:91), the matchmaking bit 0x8 (XSESSION_CREATE_USES_MATCHMAKING).
//
// Wrong versions these fixtures exclude: an object formula without the shift (0xDEAD0001 | n: n = 2 gives 0xDEAD0003)
// or without the odd bit (0xDEAD0008); a handle check on the low 16 bits only (0xCAFF0001 accepted) or that accepts
// index 0 (0xCAFE0000), the skipped index 0x3C03, or one past the top (0xCAFE4000); an index counter that hands out 0,
// 0x3C03, or wraps one early (0x3FFE -> 1) or one late (0x3FFF -> 0x4000); an object test that ignores the low two bits
// (0xDEAD0004, 0xDEAD0000) or the top half (0xDEAE0001); ShapeOf reading 0x4 as a join, or testing the matchmaking bit
// before the host bit (0x2f is both); a table whose LeaveJoinedBefore also leaves hosted rooms or this create's own
// object, or does not mark left; a Report that does not erase on delete, posts a left room, lets a host's leave mark
// left, or lets a joiner's leave not mark left; a DropTicket that drops an object's newer entry whatever its ticket,
// or drops a LOCAL entry for ticket 0.

#include <rex/xam/session_handle.h>

#include "../../src/retail/rpo_sessions.h"

#include <cstdint>
#include <cstdio>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace xam = rex::xam;
using namespace doa4::rpo::sessions;

namespace {

void Group(const char* name) {
  std::printf("group: %s\n", name);
  std::fflush(stdout);
}

bool Is(const Route& r, What what, uint64_t sid) { return r.what == what && r.sid == sid; }

// Distinct odd object words (as the SDK gives them), sids and tickets.
constexpr uint32_t kO1 = 0xDEAD0005, kO2 = 0xDEAD0009, kO3 = 0xDEAD000D, kO4 = 0xDEAD0011;
constexpr uint64_t kS1 = 0x8011111111111111ull, kS2 = 0x8022222222222222ull, kS3 = 0x8033333333333333ull;
constexpr uint32_t kT1 = 101, kT2 = 202, kT3 = 303;

void Handles() {
  Group("Handles");
  CHECK(xam::SessionHandle(1) == 0xCAFE0001u);
  CHECK(xam::SessionObject(0xCAFE0001u) == 0xDEAD0005u);
  CHECK(xam::SessionObject(0xCAFE0002u) == 0xDEAD0009u);
  CHECK(xam::SessionObject(0xCAFE3FFFu) == 0xDEADFFFDu);
  CHECK(xam::SessionObject(0xCAFE3C02u) == 0xDEADF009u);  // the index just below the skipped one is an ordinary one
  CHECK(xam::SessionObject(0xCAFEDEADu) == 0xDEADF00Du);  // the old handle: the legacy object
  CHECK(xam::SessionObject(0xF80000D4u) == 0xDEADF00Du);  // a real kernel handle
  CHECK(xam::SessionObject(0xCAFE0000u) == 0xDEADF00Du);  // index 0 is never handed out
  CHECK(xam::SessionObject(0xCAFE3C03u) == 0xDEADF00Du);  // the skipped index: asked anyway, the legacy object
  CHECK(xam::SessionObject(0xCAFE4000u) == 0xDEADF00Du);  // one past the top index
  CHECK(xam::SessionObject(0xCAFF0001u) == 0xDEADF00Du);  // another base with a valid low half
  CHECK(xam::SessionObjectOf(0x3C03) == 0xDEADF00Du);     // the legacy object has the new form (n = 0x3C03)
  CHECK(xam::NextSessionIndex(0) == 1);
  CHECK(xam::NextSessionIndex(0x3FFE) == 0x3FFF);  // the last accepted index
  CHECK(xam::NextSessionIndex(0x3FFF) == 1);       // wraps past the top
  CHECK(xam::NextSessionIndex(0x3C02) == 0x3C04);  // skips the legacy index
  CHECK(xam::IsSessionObject(0xDEAD0005u));
  CHECK(xam::IsSessionObject(0xDEADF00Du));
  CHECK(!xam::IsSessionObject(0xDEAD0000u));
  CHECK(!xam::IsSessionObject(0xDEAD0004u));
  CHECK(!xam::IsSessionObject(0xDEAD0003u));  // odd but bit 1 set: no SessionObject gives it (0xDEAD0001 | n << 2)
  CHECK(!xam::IsSessionObject(0x82000001u));
  CHECK(!xam::IsSessionObject(0xDEAE0001u));
  CHECK(!xam::IsSessionObject(0u));
  {  // every index 1..0x3FFF but 0x3C03: its object is distinct from every other and passes IsSessionObject
    std::set<uint32_t> seen;
    bool all_session = true;
    for (uint32_t n = 1; n <= 0x3FFF; ++n) {
      if (n == 0x3C03) continue;
      const uint32_t o = xam::SessionObject(0xCAFE0000u | n);
      all_session = all_session && xam::IsSessionObject(o) && o != 0xDEADF00Du;
      seen.insert(o);
    }
    CHECK(all_session);
    CHECK(seen.size() == 0x3FFEu);
  }
  {  // the counter from 0 through one whole cycle: never 0, never 0x3C03, never above 0x3FFF, back to 1 after 0x3FFE
    uint32_t n = 0, steps = 0;
    bool in_range = true;
    do {
      n = xam::NextSessionIndex(n);
      ++steps;
      in_range = in_range && n >= 1 && n <= 0x3FFF && n != 0x3C03;
    } while (n != 1 && steps < 0x10000);
    // the first step gives 1; walk once more around to 1
    steps = 0;
    do {
      n = xam::NextSessionIndex(n);
      ++steps;
      in_range = in_range && n >= 1 && n <= 0x3FFF && n != 0x3C03;
    } while (n != 1 && steps < 0x10000);
    CHECK(in_range);
    CHECK(steps == 0x3FFEu);
  }
}

void Shapes() {
  Group("Shapes");
  CHECK(ShapeOf(0x2f) == Shape::kHost);
  CHECK(ShapeOf(0x2e) == Shape::kJoin);
  CHECK(ShapeOf(0x4) == Shape::kLocal);
  CHECK(ShapeOf(0x0) == Shape::kLocal);
  CHECK(ShapeOf(0x1) == Shape::kHost);
  CHECK(ShapeOf(0x8) == Shape::kJoin);
  CHECK(ShapeOf(0x24) == Shape::kLocal);
  CHECK(kMatchmakingBit == 0x8u && doa4::rp::session::kHostFlag == 0x1u);
}

void RoomRoutes() {
  Group("RoomRoutes");
  Table t;
  t.PutRoom(kO1, kS1, false, kT1);
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kPost, kS1));
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kPost, kS1));
  CHECK(Is(t.Report(kO1, Kind::kDelete), What::kPost, kS1));
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kUnknown, 0));
  CHECK(t.Size() == 0);
}

void LocalRoutes() {
  Group("LocalRoutes");
  Table t;
  t.PutLocal(kO1);
  CHECK(t.Size() == 1);
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kLocal, 0));
  CHECK(Is(t.Report(kO1, Kind::kLeave), What::kLocal, 0));
  CHECK(Is(t.Report(kO1, Kind::kDelete), What::kLocal, 0));
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kUnknown, 0));
  CHECK(t.Size() == 0);
}

void LostHost() {
  Group("LostHost");
  Table t;
  t.PutRoom(kO1, kS1, false, kT1);
  CHECK(t.LeaveJoinedBefore(kO2) == std::vector<uint64_t>{kS1});
  t.PutRoom(kO2, kS2, true, kT2);
  CHECK(Is(t.Report(kO1, Kind::kLeave), What::kLeft, kS1));
  CHECK(Is(t.Report(kO1, Kind::kDelete), What::kLeft, kS1));
  CHECK(Is(t.Report(kO2, Kind::kOther), What::kPost, kS2));
  CHECK(t.LeaveJoinedBefore(kO3).empty());
}

void TwoJoinedAscending() {
  Group("TwoJoinedAscending");
  Table t;
  t.PutRoom(kO3, kS3, false, kT3);
  t.PutRoom(kO1, kS1, false, kT1);
  t.PutRoom(kO2, kS2, true, kT2);  // hosted: never left by a host create
  CHECK(t.LeaveJoinedBefore(kO4) == (std::vector<uint64_t>{kS1, kS3}));
  CHECK(Is(t.Report(kO2, Kind::kOther), What::kPost, kS2));
  CHECK(Is(t.Report(kO3, Kind::kOther), What::kLeft, kS3));
}

void LeaveSkipsSelf() {
  Group("LeaveSkipsSelf");
  Table t;
  t.PutRoom(kO1, kS1, false, kT1);
  CHECK(t.LeaveJoinedBefore(kO1).empty());
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kPost, kS1));
}

void JoinerLeaveMarksLeft() {
  Group("JoinerLeaveMarksLeft");
  Table t;
  t.PutRoom(kO1, kS1, false, kT1);
  CHECK(Is(t.Report(kO1, Kind::kLeave), What::kPost, kS1));
  CHECK(t.LeaveJoinedBefore(kO2).empty());
  CHECK(Is(t.Report(kO1, Kind::kDelete), What::kLeft, kS1));
}

void HostLeaveKeepsRoom() {
  Group("HostLeaveKeepsRoom");
  Table t;
  t.PutRoom(kO1, kS1, true, kT1);
  CHECK(Is(t.Report(kO1, Kind::kLeave), What::kPost, kS1));
  CHECK(Is(t.Report(kO1, Kind::kLeave), What::kPost, kS1));
  CHECK(Is(t.Report(kO1, Kind::kLeave), What::kPost, kS1));
  CHECK(t.Size() == 1);
  CHECK(t.LeaveJoinedBefore(kO2).empty());
}

void UnknownObject() {
  Group("UnknownObject");
  Table t;
  CHECK(Is(t.Report(0, Kind::kOther), What::kUnknown, 0));
  CHECK(Is(t.Report(0xDEADF00Du, Kind::kDelete), What::kUnknown, 0));
  CHECK(Is(t.Report(0xDEAD0025u, Kind::kLeave), What::kUnknown, 0));
  t.PutRoom(kO1, kS1, false, kT1);
  CHECK(Is(t.Report(0, Kind::kOther), What::kUnknown, 0));
  CHECK(Is(t.Report(0xDEADF00Du, Kind::kDelete), What::kUnknown, 0));
  CHECK(Is(t.Report(0xDEAD0025u, Kind::kLeave), What::kUnknown, 0));
  CHECK(t.Size() == 1);
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kPost, kS1));  // the other entry is unchanged
  // object 0 (a create whose buffer named none): no entry is made, so nothing is ever left or posted for it
  t.PutRoom(0, kS2, false, kT2);
  t.PutLocal(0);
  CHECK(t.Size() == 1);
  CHECK(Is(t.Report(0, Kind::kOther), What::kUnknown, 0));
  CHECK(t.LeaveJoinedBefore(kO2) == std::vector<uint64_t>{kS1});
}

void Recreated() {
  Group("Recreated");
  Table t;
  t.PutRoom(kO1, kS1, false, kT1);
  t.PutLocal(kO1);
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kLocal, 0));
  t.PutRoom(kO1, kS2, true, kT2);
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kPost, kS2));
  CHECK(t.Size() == 1);
  t.DropTicket(kT1);  // the entry is T2's
  CHECK(t.Size() == 1);
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kPost, kS2));
}

void RefusedCreate() {
  Group("RefusedCreate");
  Table t;
  t.PutRoom(kO1, kS1, false, kT1);
  CHECK(t.LeaveJoinedBefore(kO2) == std::vector<uint64_t>{kS1});
  t.PutRoom(kO2, kS2, true, kT2);
  t.DropTicket(kT2);
  CHECK(t.Size() == 1);
  CHECK(Is(t.Report(kO2, Kind::kDelete), What::kUnknown, 0));
  CHECK(Is(t.Report(kO1, Kind::kDelete), What::kLeft, kS1));
  CHECK(t.Size() == 0);
  t.PutRoom(kO3, kS3, false, kT3);
  t.PutLocal(kO4);
  t.DropTicket(kT2);  // again: nothing
  t.DropTicket(0);    // ticket 0 (a LOCAL entry's): nothing
  CHECK(t.Size() == 2);
  CHECK(Is(t.Report(kO4, Kind::kOther), What::kLocal, 0));
  CHECK(Is(t.Report(kO3, Kind::kOther), What::kPost, kS3));
}

void ClassifyLeaveCases() {
  Group("ClassifyLeaveCases");
  CHECK(kMaxLeaveXuids == 16u);
  const uint64_t self = 0x0009000000000053ull;       // player 83, as the user's log
  const uint64_t other = 0x00090000000000A9ull;      // player 169
  const uint64_t high_only = 0x0008000000000053ull;  // same low 32 bits as self: must be remote
  CHECK(ClassifyLeave(std::vector<uint64_t>{other}, self) == LeaveWho::kRemote);
  CHECK(ClassifyLeave(std::vector<uint64_t>{other, 0x000900000000009Eull}, self) == LeaveWho::kRemote);
  CHECK(ClassifyLeave(std::vector<uint64_t>{other, self}, self) == LeaveWho::kSelf);   // self not first
  CHECK(ClassifyLeave(std::vector<uint64_t>{self, other}, self) == LeaveWho::kSelf);   // self not last
  CHECK(ClassifyLeave(std::vector<uint64_t>{self}, self) == LeaveWho::kSelf);
  CHECK(ClassifyLeave(std::vector<uint64_t>{high_only}, self) == LeaveWho::kRemote);
  CHECK(ClassifyLeave(std::vector<uint64_t>{}, self) == LeaveWho::kUnknown);
  CHECK(ClassifyLeave(std::nullopt, self) == LeaveWho::kUnknown);
  CHECK(ClassifyLeave(std::vector<uint64_t>{other}, 0) == LeaveWho::kUnknown);
  CHECK(ClassifyLeave(std::vector<uint64_t>{0}, 0) == LeaveWho::kUnknown);  // self==0 must beat list match
  CHECK(std::string(LeaveWhoName(LeaveWho::kRemote)) == "remote");
  CHECK(std::string(LeaveWhoName(LeaveWho::kSelf)) == "self");
  CHECK(std::string(LeaveWhoName(LeaveWho::kUnknown)) == "unknown");
}

void ReadLeaveXuidsCases() {
  Group("ReadLeaveXuidsCases");
  std::unordered_map<uint32_t, uint32_t> mem;
  auto read32 = [&](uint32_t addr) -> std::optional<uint32_t> {
    const auto it = mem.find(addr);
    if (it == mem.end()) return std::nullopt;
    return it->second;
  };
  // buffer == 0 -> nullopt
  CHECK(!ReadLeaveXuids(0, read32).has_value());
  // unreadable header (count or array missing) -> nullopt
  constexpr uint32_t kBuf = 0x7018F5E0u;
  constexpr uint32_t kArr = 0x401F62D8u;
  CHECK(!ReadLeaveXuids(kBuf, read32).has_value());
  mem[kBuf + 4] = 1;
  CHECK(!ReadLeaveXuids(kBuf, read32).has_value());  // array ptr unreadable
  mem[kBuf + 8] = kArr;
  CHECK(!ReadLeaveXuids(kBuf, read32).has_value());  // entry 0 unreadable
  // 1 valid entry: big-endian high word then low word
  mem[kArr + 0] = 0x00090000u;
  mem[kArr + 4] = 0x000000A9u;
  {
    const auto got = ReadLeaveXuids(kBuf, read32);
    CHECK(got.has_value() && got->size() == 1 && (*got)[0] == 0x00090000000000A9ull);
  }
  // low word unreadable -> nullopt
  mem.erase(kArr + 4);
  CHECK(!ReadLeaveXuids(kBuf, read32).has_value());
  // count == 0 -> nullopt
  mem[kBuf + 4] = 0;
  CHECK(!ReadLeaveXuids(kBuf, read32).has_value());
  // array == 0 -> nullopt (even if address 0 were readable)
  mem[kBuf + 4] = 1;
  mem[kBuf + 8] = 0;
  mem[0] = 0x00090000u;
  mem[4] = 0x00000053u;
  CHECK(!ReadLeaveXuids(kBuf, read32).has_value());
  mem.erase(0);
  mem.erase(4);
  // exact upper edge: count == 16 accepted
  mem[kBuf + 4] = 16;
  mem[kBuf + 8] = kArr;
  for (uint32_t i = 0; i < 16; ++i) {
    mem[kArr + 8 * i] = 0x00090000u + i;
    mem[kArr + 8 * i + 4] = 0x00000100u + i;
  }
  {
    const auto got = ReadLeaveXuids(kBuf, read32);
    CHECK(got.has_value() && got->size() == 16 && (*got)[0] == 0x0009000000000100ull &&
          (*got)[15] == 0x0009000F0000010Full);
  }
  // count == 17 (> kMaxLeaveXuids) -> nullopt
  mem[kBuf + 4] = 17;
  mem[kArr + 8 * 16] = 0x00090010u;
  mem[kArr + 8 * 16 + 4] = 0x00000110u;
  CHECK(!ReadLeaveXuids(kBuf, read32).has_value());
}

void HasActiveJoinedCases() {
  Group("HasActiveJoinedCases");
  Table t;
  CHECK(!t.HasActiveJoined(kO2, kS1));
  CHECK(!t.HasActiveJoined(kO2, 0));
  t.PutRoom(kO1, kS1, false, kT1);
  CHECK(t.HasActiveJoined(kO2, kS1));
  CHECK(!t.HasActiveJoined(kO1, kS1));   // same object excluded
  CHECK(!t.HasActiveJoined(kO2, kS2));   // different sid
  CHECK(!t.HasActiveJoined(kO2, 0));     // sid 0 never matches
  t.PutRoom(kO3, kS3, true, kT3);        // hosted room does not count as joined
  CHECK(!t.HasActiveJoined(kO2, kS3));
  t.PutLocal(kO4);                       // local does not count
  CHECK(!t.HasActiveJoined(kO2, 0));
  // Once left, no longer active.
  CHECK(Is(t.Report(kO1, Kind::kLeave), What::kPost, kS1));
  CHECK(!t.HasActiveJoined(kO2, kS1));
}

void ActiveJoinedSidCases() {
  Group("ActiveJoinedSidCases");
  Table t;
  CHECK(!t.ActiveJoinedSid(0).has_value());
  CHECK(!t.ActiveJoinedSid(kO1).has_value());
  t.PutRoom(kO1, kS1, false, kT1);
  CHECK(t.ActiveJoinedSid(kO1) == std::optional<uint64_t>{kS1});
  CHECK(!t.ActiveJoinedSid(kO2).has_value());
  t.PutRoom(kO2, kS2, true, kT2);  // hosted: not joined
  CHECK(!t.ActiveJoinedSid(kO2).has_value());
  t.PutLocal(kO3);                 // local: not a room
  CHECK(!t.ActiveJoinedSid(kO3).has_value());
  // Once left, ActiveJoinedSid returns nullopt.
  CHECK(Is(t.Report(kO1, Kind::kLeave), What::kPost, kS1));
  CHECK(!t.ActiveJoinedSid(kO1).has_value());
}

void LeaveJoinedExceptCases() {
  Group("LeaveJoinedExceptCases");
  Table t;
  t.PutRoom(kO3, kS3, false, kT3);
  t.PutRoom(kO1, kS1, false, kT1);
  t.PutRoom(kO2, kS2, true, kT2);  // hosted: untouched
  // Keep kS1, leave other joined rooms (kS3).
  CHECK(t.LeaveJoinedExcept(kO4, kS1) == std::vector<uint64_t>{kS3});
  CHECK(t.HasActiveJoined(kO4, kS1));
  CHECK(Is(t.Report(kO1, Kind::kOther), What::kPost, kS1));
  CHECK(Is(t.Report(kO3, Kind::kDelete), What::kLeft, kS3));
  CHECK(Is(t.Report(kO2, Kind::kOther), What::kPost, kS2));
}

void FinishHostCreateClaimAndFallback() {
  Group("FinishHostCreateClaimAndFallback");
  // Claim success: O2 takes over S1 as host, O1 marked left so 82447D10 delete does not post.
  {
    Table t;
    t.PutRoom(kO1, kS1, false, kT1);
    t.PutRoom(kO2, kS1, true, kT2);
    t.FinishHostCreate(kO2, kT2, kS1, kS1);
    CHECK(Is(t.Report(kO1, Kind::kDelete), What::kLeft, kS1));
    CHECK(Is(t.Report(kO2, Kind::kOther), What::kPost, kS1));
    CHECK(Is(t.Report(kO2, Kind::kLeave), What::kPost, kS1));
    CHECK(Is(t.Report(kO2, Kind::kDelete), What::kPost, kS1));
  }
  // Fallback: O2 started with S1, fell back to S2; FinishHostCreate updates O2's sid and marks O1 left.
  {
    Table t;
    t.PutRoom(kO1, kS1, false, kT1);
    t.PutRoom(kO2, kS1, true, kT2);
    t.FinishHostCreate(kO2, kT3, kS3, 0);  // wrong ticket: O2 sid unchanged, O1 still active
    CHECK(Is(t.Report(kO2, Kind::kOther), What::kPost, kS1));
    CHECK(t.HasActiveJoined(kO2, kS1));
    t.FinishHostCreate(kO2, kT2, kS2, kS1);
    CHECK(Is(t.Report(kO1, Kind::kDelete), What::kLeft, kS1));
    CHECK(Is(t.Report(kO2, Kind::kOther), What::kPost, kS2));
  }
  // MarkJoinedLeft ignores hosted rooms, exclude_object, and sid 0.
  {
    Table t;
    t.PutRoom(kO1, kS1, false, kT1);
    t.PutRoom(kO2, kS1, true, kT2);
    t.MarkJoinedLeft(kO1, kS1);  // excludes kO1
    CHECK(t.HasActiveJoined(kO2, kS1));
    t.MarkJoinedLeft(kO2, 0);    // sid 0 no-op
    CHECK(t.HasActiveJoined(kO2, kS1));
    t.MarkJoinedLeft(kO2, kS1);
    CHECK(!t.HasActiveJoined(kO2, kS1));
    CHECK(Is(t.Report(kO1, Kind::kDelete), What::kLeft, kS1));
    CHECK(Is(t.Report(kO2, Kind::kOther), What::kPost, kS1));
  }
}

}  // namespace

int main() {
  Handles();
  Shapes();
  RoomRoutes();
  LocalRoutes();
  LostHost();
  TwoJoinedAscending();
  LeaveSkipsSelf();
  JoinerLeaveMarksLeft();
  HostLeaveKeepsRoom();
  UnknownObject();
  Recreated();
  RefusedCreate();
  ClassifyLeaveCases();
  ReadLeaveXuidsCases();
  HasActiveJoinedCases();
  ActiveJoinedSidCases();
  LeaveJoinedExceptCases();
  FinishHostCreateClaimAndFallback();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
