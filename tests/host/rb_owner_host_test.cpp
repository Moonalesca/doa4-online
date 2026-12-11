// Host test of the owner rule (src/rollback/rb_owner.h, plan T12 Step 1(b)-(c) with B6 and M8, rulings H2, H4, H11,
// H12(b)-(d)). Built by run_rb_owner_test.bat with clang-cl, no CMake, no SDK. The rule and its tables are
// tarball/doa4-recomp's (GPL-3.0, commit 6f21122), plus R43 D2's fiber clause.
//
// FunctionOf here is FunctionContaining over a small table of REAL function starts, each copied from
// generated/default/dead_or_alive_4_init.cpp (PPCFuncMappings; the line of each is given), so the fixtures' return
// addresses lie inside the functions they lie inside in the game.

#include "../../src/rollback/rb_owner.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <string_view>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;

static void Check(const char* name, bool ok) {
  ++g_checks;
  if (!ok) ++g_failures;
  std::printf("%s %s\n", ok ? "PASS" : "FAIL", name);
  std::fflush(stdout);
}

namespace {

using doa4::rb::FunctionContaining;
using doa4::rb::kNoAllocatorId;
using doa4::rb::Owner;
using doa4::rb::OwnerOf;
using doa4::rb::OwnerResult;

// Real starts (dead_or_alive_4_init.cpp line: start), sorted.
constexpr uint32_t kStarts[] = {
    0x822F0000u,  // :19, the first
    0x823074E0u,  // :232, the maker (D3D's vertex declarations)
    0x823075D0u,  // :233
    0x823FC5A0u,  // :2321, the job thread's function
    0x823FC650u,  // :2322
    0x82404E20u,  // :2470, the game's arenas (a game function)
    0x82405170u,  // :2471
    0x8274E6B0u,  // :9191, D3D (library range 8274C280-8276B5F0)
    0x8274E9D8u,  // :9192
    0x82790220u,  // :10190, XAPI's VirtualAlloc (allocator range 82790220-8279026C)
    0x82790270u,  // :10191
    0x827923C0u,  // :10258, ConvertThreadToFiber
    0x82792450u,  // :10259
    0x827924A0u,  // :10260, CreateFiber
    0x82792588u,  // :10261
    0x827930E0u,  // :10281, XMemAlloc (allocator range 827930E0-82793198)
    0x82793178u,  // :10282, XMemFree
    0x829883B0u,  // :14940, CRI (library range 827E0000-829FD000)
    0x829884C8u,  // :14941
    0x82B63E80u,  // :23927, the last
};
constexpr size_t kStartCount = sizeof(kStarts) / sizeof(kStarts[0]);

uint32_t TestFunctionOf(uint32_t a) { return FunctionContaining(kStarts, kStartCount, a); }

// Thread starts.
constexpr uint32_t kMainThread = 0x827929B0u;  // their game-thread table, "the main thread"
constexpr uint32_t kJobThread = 0x823FC5A0u;   // AllocatesForGame
constexpr uint32_t kOtherThread = 0x825414B0u;  // a thread in neither (the m4 report's id 132 row)

// Return addresses.
constexpr uint32_t kInXMemAlloc = 0x82793120u;  // inside sub_827930E0: an allocator
constexpr uint32_t kGameFn = 0x82404E40u;       // inside sub_82404E20: game code
constexpr uint32_t kLibraryFn = 0x8274E708u;    // inside sub_8274E6B0: D3D, library code
constexpr uint32_t kInMaker = 0x823074E0u + 0x40u;
constexpr uint32_t kInCreateFiber = 0x827924A0u + 0x24u;  // 827924C4, the record's XMemAlloc call returns here

OwnerResult Of(std::initializer_list<uint32_t> chain, uint32_t start, int id) {
  const std::vector<uint32_t> c(chain);
  return OwnerOf(c.data(), c.size(), start, id, &TestFunctionOf);
}

bool Is(const OwnerResult& r, Owner kind, uint32_t function) { return r.kind == kind && r.function == function; }

void TestFunctionContaining() {
  std::printf("group: FunctionContaining\n");
  Check("below the first start: 0", FunctionContaining(kStarts, kStartCount, 0x822EFFFCu) == 0u);
  {
    // The table handed over from inside a larger array whose word before it is not 0: a lookup that reads before the
    // first start (instead of answering 0 below it) returns that word.
    const uint32_t padded[] = {0x82000000u, 0x822F0000u, 0x823074E0u};
    Check("below the first start, a non-zero word before the table: 0 (NOT 0x82000000)",
          FunctionContaining(padded + 1, 2, 0x822EFFFCu) == 0u);
  }
  Check("exactly a start: that start (NOT the next)", TestFunctionOf(0x823074E0u) == 0x823074E0u);
  Check("one byte before the next start: the previous start", TestFunctionOf(0x823075CFu) == 0x823074E0u);
  Check("the next start itself", TestFunctionOf(0x823075D0u) == 0x823075D0u);
  Check("past the last start: the last start", TestFunctionOf(0x83000000u) == 0x82B63E80u);
  Check("an empty table: 0", FunctionContaining(kStarts, 0, 0x823074E0u) == 0u);
  Check("the first start itself", TestFunctionOf(0x822F0000u) == 0x822F0000u);
}

void TestChainRule() {
  std::printf("group: the chain decides (no allocator ID)\n");
  Check("a library function on a game thread: library",
        Is(Of({kLibraryFn}, kMainThread, kNoAllocatorId), Owner::kLibrary, 0x8274E6B0u));
  Check("a game function on a game thread: game", Is(Of({kGameFn}, kMainThread, kNoAllocatorId), Owner::kGame, 0x82404E20u));
  Check("a game function on a non-game thread: library (NOT game)",
        Is(Of({kGameFn}, kOtherThread, kNoAllocatorId), Owner::kLibrary, 0x82404E20u));
  Check("the job thread 0x823FC5A0 is a game thread", Is(Of({kGameFn}, kJobThread, kNoAllocatorId), Owner::kGame, 0x82404E20u));
  Check("an allocator first, then a game function: game",
        Is(Of({kInXMemAlloc, kGameFn, kLibraryFn}, kMainThread, kNoAllocatorId), Owner::kGame, 0x82404E20u));
  Check("an allocator first, then a library function: library",
        Is(Of({kInXMemAlloc, kLibraryFn, kGameFn}, kMainThread, kNoAllocatorId), Owner::kLibrary, 0x8274E6B0u));
  Check("the FIRST entry decides when it is not an allocator: game (NOT the library entry after it)",
        Is(Of({kGameFn, kLibraryFn}, kMainThread, kNoAllocatorId), Owner::kGame, 0x82404E20u));
  Check("an all-allocator chain: unknown, function 0",
        Is(Of({kInXMemAlloc, 0x82790230u, kInXMemAlloc}, kMainThread, kNoAllocatorId), Owner::kUnknown, 0u));
  Check("an empty chain: unknown, function 0", Is(Of({}, kMainThread, kNoAllocatorId), Owner::kUnknown, 0u));
  // Range edges by the RAW address (ruling H4). 0x8279026C is the allocator range's end (exclusive) but lies inside
  // sub_82790220 (next start 0x82790270), which starts inside the range: by raw address it is NOT an allocator and
  // decides (game); a rule testing FunctionOf(entry) would skip it and let the library entry after it decide.
  Check("range edge 0x8279026C (raw: not an allocator, its function is one): decides, game, function 0x82790220",
        Is(Of({0x8279026Cu, kLibraryFn}, kMainThread, kNoAllocatorId), Owner::kGame, 0x82790220u));
  Check("range edge 0x82790268 (raw: the last allocator word): skipped, the library entry decides",
        Is(Of({0x82790268u, kLibraryFn}, kMainThread, kNoAllocatorId), Owner::kLibrary, 0x8274E6B0u));
  Check("0x82790270 (the next function's start): decides, game",
        Is(Of({0x82790270u, kLibraryFn}, kMainThread, kNoAllocatorId), Owner::kGame, 0x82790270u));
}

void TestIdRule() {
  std::printf("group: the allocator ID decides\n");
  Check("ID 127 on a game thread, game chain: game",
        Is(Of({kInXMemAlloc, kGameFn}, kMainThread, 127), Owner::kGame, 0x82404E20u));
  Check("ID 128 on a game thread, game chain: library (NOT game)",
        Is(Of({kInXMemAlloc, kGameFn}, kMainThread, 128), Owner::kLibrary, 0x82404E20u));
  Check("ID 127 on a game thread overrides a library chain: game",
        Is(Of({kInXMemAlloc, kLibraryFn}, kMainThread, 127), Owner::kGame, 0x8274E6B0u));
  Check("ID 0 on a non-game thread: library", Is(Of({kInXMemAlloc, kGameFn}, kOtherThread, 0), Owner::kLibrary, 0x82404E20u));
  Check("ID 5 with an all-allocator chain on a game thread: game (the ID rule applies, as theirs)",
        Is(Of({kInXMemAlloc}, kMainThread, 5), Owner::kGame, 0u));
  Check("ID 130 with an all-allocator chain on a game thread: library",
        Is(Of({kInXMemAlloc}, kMainThread, 130), Owner::kLibrary, 0u));
  Check("the maker, ID 130, return address 0x823074E0 + 0x40, game thread: game (a raw compare fails it)",
        Is(Of({kInXMemAlloc, kInMaker}, kMainThread, 130), Owner::kGame, 0x823074E0u));
  Check("the maker, ID 130, on a non-game thread: library",
        Is(Of({kInXMemAlloc, kInMaker}, kOtherThread, 130), Owner::kLibrary, 0x823074E0u));
  Check("the maker deeper in the chain (not deciding), ID 130: library",
        Is(Of({kInXMemAlloc, kLibraryFn, kInMaker}, kMainThread, 130), Owner::kLibrary, 0x8274E6B0u));
}

void TestFiberClause() {
  std::printf("group: the fiber clause (R43 D2, M8)\n");
  Check("CreateFiber + 0x24 deep, library first non-allocator, game thread: game",
        Is(Of({kInXMemAlloc, kLibraryFn, kInCreateFiber}, kMainThread, kNoAllocatorId), Owner::kGame, 0x8274E6B0u));
  Check("CreateFiber + 0x24 deep, library first non-allocator, non-game thread: library (NOT game)",
        Is(Of({kInXMemAlloc, kLibraryFn, kInCreateFiber}, kOtherThread, kNoAllocatorId), Owner::kLibrary, 0x8274E6B0u));
  Check("CreateFiber deep with ID 131 on a game thread: game (the clause beats the ID)",
        Is(Of({kInXMemAlloc, kLibraryFn, kInCreateFiber}, kMainThread, 131), Owner::kGame, 0x8274E6B0u));
  Check("CreateFiber's own start address in the chain, game thread: game",
        Is(Of({kInXMemAlloc, kLibraryFn, 0x827924A0u}, kMainThread, 131), Owner::kGame, 0x8274E6B0u));
  Check("an address in the function after CreateFiber (0x82792588), ID 131: library",
        Is(Of({kInXMemAlloc, 0x82792590u}, kMainThread, 131), Owner::kLibrary, 0x82792588u));
  // R133: ConvertThreadToFiber (sub_827923C0, next start 0x82792450) joins the clause. A return address INSIDE it
  // (0x827923C0 + 0x30), deep in a chain whose first non-allocator is library, so a raw compare cannot pass it.
  Check("ConvertThreadToFiber + 0x30 deep, library first non-allocator, ID 131, game thread: game (R133)",
        Is(Of({kInXMemAlloc, kLibraryFn, 0x827923F0u}, kMainThread, 131), Owner::kGame, 0x8274E6B0u));
  Check("ConvertThreadToFiber + 0x30 deep, ID 131, non-game thread: library (NOT game)",
        Is(Of({kInXMemAlloc, kLibraryFn, 0x827923F0u}, kOtherThread, 131), Owner::kLibrary, 0x8274E6B0u));
  Check("an address in the function after ConvertThreadToFiber (0x82792450), ID 131: library",
        Is(Of({kInXMemAlloc, 0x82792460u}, kMainThread, 131), Owner::kLibrary, 0x82792450u));
}

// H11: the m4 report's deciding entries (np_runs/sc/m4/report_m4_single.txt), each as the chain
// [an address inside sub_827930E0, owner_pc]: the class m4 gave, except row 5 (the fiber clause).
void TestKnownChains() {
  std::printf("group: known chains (m4 report rows)\n");
  // :11484 "xmem id=128 owner_pc=8230755C start=823FC5A0 calls=1764 bytes=140916 fight_calls=0: game-by-exception"
  Check("row 1 :11484 id 128 8230755C job thread: game (maker exception)",
        Is(Of({kInXMemAlloc, 0x8230755Cu}, 0x823FC5A0u, 128), Owner::kGame, 0x823074E0u));
  // :11485 "xmem id=128 owner_pc=8230755C start=827929B0 calls=136 bytes=10252 fight_calls=2: game-by-exception"
  Check("row 2 :11485 id 128 8230755C main thread: game (maker exception)",
        Is(Of({kInXMemAlloc, 0x8230755Cu}, 0x827929B0u, 128), Owner::kGame, 0x823074E0u));
  // :11488 "xmem id=128 owner_pc=8274E708 start=827929B0 calls=9881 bytes=632384 fight_calls=3980: library-id"
  Check("row 3 :11488 id 128 8274E708 main thread: library",
        Is(Of({kInXMemAlloc, 0x8274E708u}, 0x827929B0u, 128), Owner::kLibrary, 0x8274E6B0u));
  // :11547 "xmem id=132 owner_pc=82988460 start=825414B0 calls=1509 bytes=54324 fight_calls=1194:
  //         library-other-thread (start 825414B0)"
  Check("row 4 :11547 id 132 82988460 thread 825414B0: library",
        Is(Of({kInXMemAlloc, 0x82988460u}, 0x825414B0u, 132), Owner::kLibrary, 0x829883B0u));
  // :11542 "xmem id=131 owner_pc=827924C4 start=827929B0 calls=22 bytes=58080 fight_calls=0: library-id"
  // (the brief cites :11541; the line is :11542). m4 said library-id; OURS = game by the fiber clause (H4, H11).
  Check("row 5 :11542 id 131 827924C4 main thread: game (fiber clause; m4 said library-id)",
        Is(Of({kInXMemAlloc, 0x827924C4u}, 0x827929B0u, 131), Owner::kGame, 0x827924A0u));
  // :11541 "xmem id=131 owner_pc=82792404 start=827929B0 calls=1 bytes=2640 fight_calls=0: library-id"
  // 82792404 lies in sub_827923C0, the guest ConvertThreadToFiber (a 2640-byte fiber record too). m4 said library-id;
  // OURS = game: ruling R133 adds ConvertThreadToFiber to the fiber clause.
  Check("row 6 :11541 id 131 82792404 (ConvertThreadToFiber) main thread: game (fiber clause, ruling R133)",
        Is(Of({kInXMemAlloc, 0x82792404u}, 0x827929B0u, 131), Owner::kGame, 0x827923C0u));
}

void TestTables() {
  std::printf("group: their tables at their edges\n");
  using doa4::rb::IsAllocatorAddress;
  using doa4::rb::IsGameThreadStart;
  using doa4::rb::IsLibraryAddress;
  const uint32_t game_starts[] = {0x827929B0u, 0x82370638u, 0x82573A40u, 0x8234A160u, 0x82374990u, 0x825689E8u, 0x82573958u};
  bool all = true;
  for (uint32_t s : game_starts) all = all && IsGameThreadStart(s);
  Check("the seven game-thread starts are game threads", all);
  Check("the job thread start alone is not in the game-thread table (it joins by AllocatesForGame)",
        !IsGameThreadStart(0x823FC5A0u));
  Check("a start one past the main thread's is not a game thread", !IsGameThreadStart(0x827929B4u));
  // Library ranges: [first, end) each.
  const uint32_t lib[][2] = {{0x8274C280u, 0x8276B5F0u}, {0x8276C450u, 0x82774000u}, {0x827757C8u, 0x8277E0C0u},
                             {0x827944C0u, 0x82797728u}, {0x827E0000u, 0x829FD000u}};
  bool lib_ok = true;
  for (const auto& r : lib) lib_ok = lib_ok && IsLibraryAddress(r[0]) && IsLibraryAddress(r[1] - 4u) &&
                                     !IsLibraryAddress(r[0] - 4u) && !IsLibraryAddress(r[1]);
  Check("library ranges: first and last words in, the words either side out", lib_ok);
  const uint32_t alloc[][2] = {{0x82790220u, 0x8279026Cu}, {0x827930E0u, 0x82793198u}, {0x827944C0u, 0x82797728u},
                               {0x8299D170u, 0x8299D238u}, {0x829FD000u, 0x82A10000u}};
  bool alloc_ok = true;
  for (const auto& r : alloc) alloc_ok = alloc_ok && IsAllocatorAddress(r[0]) && IsAllocatorAddress(r[1] - 4u) &&
                                         !IsAllocatorAddress(r[0] - 4u) && !IsAllocatorAddress(r[1]);
  Check("allocator ranges: first and last words in, the words either side out", alloc_ok);
  Check("OwnerText", std::string_view(doa4::rb::OwnerText(Owner::kGame)) == "game" &&
                         std::string_view(doa4::rb::OwnerText(Owner::kLibrary)) == "library" &&
                         std::string_view(doa4::rb::OwnerText(Owner::kUnknown)) == "unknown");
  Check("a null FunctionOf: function 0, the maker exception cannot hold",
        OwnerOf(std::vector<uint32_t>{kInXMemAlloc, kInMaker}.data(), 2, kMainThread, 130, nullptr).kind == Owner::kLibrary);
}

}  // namespace

int main() {
  TestFunctionContaining();
  TestChainRule();
  TestIdRule();
  TestFiberClause();
  TestKnownChains();
  TestTables();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
