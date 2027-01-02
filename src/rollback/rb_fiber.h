// Guest fibers on host stacks of ours (rollback savestate core, Stage 3, T13; design 6.7; plan R-14; ledger R166).
// Rollback builds on x64 and Darwin ARM64. The stack switch and the fiber save/load are after
// tarball/doa4-recomp runtime/game/fibers.cpp (GPL-3.0, commit 6f21122).
//
// A flow is one host flow of control: a guest fiber's host stack (FlowCreate: 1 MiB committed whole, one no-access
// page below it, never freed, R-14) or an OS thread's own stack (ConvertThread, the thread's initial flow, no block).
// SwitchTo moves the calling OS thread from its current flow to another through doa4_rb_switch_stacks
// (selected by CMake), which saves the host ABI callee-saved registers on the suspended stack and keeps its
// stack pointer; so a suspended flow is its saved rsp plus the bytes of its stack from there to its base, which
// SaveFibers copies and LoadFibers writes back to the same addresses. On Windows each switch also writes the thread's TIB
// StackBase / StackLimit (exception dispatch, stack walks and __chkstk read them).
//
// Pure of the SDK: the product binds the counting and log seams (doa4_app_hooks.cpp's rollback arm); the host test
// (tests/host/rb_fiber_host_test.cpp, run_rb_fiber_test.bat) binds its own.
//
// Threads (design 6.7, D1): a flow is meant to run on one OS thread (its owner, set at its first run). A switch to a
// flow owned by another thread is not refused: it is counted (FiberStats::cross_thread) and the first one logs one
// ERROR line. A switch to a flow another thread is ON (running) is refused: the guard aborts (fix 1, K1). The check
// is not race-free (fix 2, ledger R177): SwitchTo clears `from->running` (release) before the switch routine stores
// `from->rsp`, so a switch from another OS thread that lands in that window passes the check with a stale rsp. It
// narrows I1's window. The cure (the resumed side clears the previous flow's `running` after the switch returns) was
// carried to T15 and NOT made (T15g fix 1 F5, ledger R233: it touches both resume paths, SwitchTo's return and a new
// flow's entry, and its RED needs a two-thread race no host row can force; cost: the window stays, reached only by a
// cross-thread switch, which is counted and logged). The thread's current flow is a thread_local read only through a [[gnu::noinline]] accessor
// (observation 0919: the unit is the OS thread, and a flow can resume on another thread; the read must not be
// hoisted across a switch).
//
// Locks: one registry mutex (every flow made, the free list, the counters' reads) taken by FlowCreate, FlowDelete,
// FlowRestart, ConvertThread, SaveFibers, CanLoadFibers, LoadFibers and GetFiberStats; never by SwitchTo.
//
// T13's carries, disposed at T15g fix 1 F5 (ledger R233; none changes code here): (1) the cure above: not made (see
// Threads); (2) a thread ending on a block flow leaves `running` set: not fixed; cost: every later SaveFibers refuses
// (kRunningOther), so each frame is marked 3 and no load is possible for the rest of the process: counted
// (not_loadable 3=), not a desync; (3) ~XThread's ConvertFiberToThread while on one of our stacks: not fixed, the same
// case as (2) (a thread ending off its initial flow); cost: unknown, not seen in a run; carried to part 3 by name;
// (4) lagtrace OnPad's lazy convert: not fixed, a diagnostic path; carried by name; (5) T13 review M4 (the TIB bounds
// are written before the stack switch, so a fault in that window goes unlogged): kept as a documented limit; (6) T13
// review M7 (FlowDelete then FlowCreate reuses the same FlowStack): kept; dead in the product (no FlowDelete caller). The game calls the first
// three under its own g_fiber_mu (doa4_app_hooks.cpp), never the other way round.

#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <vector>

// The Windows x64 switch (rb_fiber_switch.cpp): pushes rbp rbx rsi rdi r12-r15, reserves kSwitchReserve bytes for
// xmm6-xmm15, MXCSR and the x87 control word, stores rsp through from_rsp (rcx), loads rsp from to_rsp (rdx), and
// pops the target's set; returns on the target's stack.
extern "C" void doa4_rb_switch_stacks(uintptr_t* from_rsp, uintptr_t to_rsp);

namespace doa4::rb {

inline constexpr size_t kFlowStackBytes = 1024 * 1024;  // R-14: at least today's 1 MiB bound
#if defined(__APPLE__) && defined(__aarch64__)
// Darwin uses 16 KiB pages. The switch restores LR and an aligned SP at
// the top of the stack. Fresh FPCR and FPSR are zeroed with the frame.
inline constexpr size_t kFlowGuardBytes = 16384;
inline constexpr size_t kSavedReturn = 168, kSavedSize = 176;
inline constexpr size_t kStartRspBelowBase = 0;
#else
inline constexpr size_t kFlowGuardBytes = 4096;          // the no-access page below the stack

#if defined(_WIN32)
// What doa4_rb_switch_stacks leaves on a suspended stack, from the saved rsp up: xmm6-xmm15 (0-159), MXCSR (160),
// the x87 control word (164), pad, the eight general registers (r15 at 168 ... rbp at 224), the return address (232).
inline constexpr size_t kSwitchPushes = 8;     // rbp rbx rsi rdi r12 r13 r14 r15
inline constexpr size_t kSwitchReserve = 168;  // the routine's subq: 10 xmm registers, MXCSR, control word, pad
inline constexpr size_t kSavedMxcsr = 160, kSavedControlWord = 164, kSavedReturn = 232, kSavedSize = 240;
static_assert(kSavedMxcsr == 10 * 16, "MXCSR follows xmm6-xmm15");
static_assert(kSavedControlWord == kSavedMxcsr + 4, "the control word follows MXCSR");
static_assert(kSwitchReserve >= kSavedControlWord + 2, "the reserve holds the control word");
static_assert(kSavedReturn == kSwitchReserve + 8 * kSwitchPushes, "the return address sits above the pushes");
static_assert(kSavedSize == kSavedReturn + 8, "the frame ends with the return address");
static_assert(kSavedSize % 16 == 0, "a call's rsp (8 mod 16 at entry) is 0 mod 16 once the frame is pushed");

// A new flow's first run: the initial frame is placed so that after the routine's retq into FlowStart, rsp (the slot
// FlowStart takes as its return address, 0, so stack walks end there) is base - kStartRspBelowBase: 8 mod 16, as at
// any function entry, with the 32-byte home area [rsp + 8, rsp + 40) inside the block (theirs puts the frame at
// base - 8 - kSavedSize, whose home area lies past the block's end).
inline constexpr size_t kStartRspBelowBase = 56;
static_assert(kStartRspBelowBase >= 40, "the home area [rsp + 8, rsp + 40) lies below the base");
#else
// System V AMD64 (rb_fiber_switch_sysv.cpp): MXCSR (0), x87 control word (4), pad (6-7), r15 (8)..rbp (48),
// return address (56); total 64 bytes. No home area; initial rsp = base - 8 (8 mod 16 at FlowStart's entry).
inline constexpr size_t kSwitchPushes = 6;   // rbp rbx r12 r13 r14 r15
inline constexpr size_t kSwitchReserve = 8;  // MXCSR, control word, pad
inline constexpr size_t kSavedMxcsr = 0, kSavedControlWord = 4, kSavedReturn = 56, kSavedSize = 64;
static_assert(kSavedReturn == kSwitchReserve + 8 * kSwitchPushes, "the return address sits above the pushes");
static_assert(kSavedSize == kSavedReturn + 8, "the frame ends with the return address");
static_assert(kSavedSize % 16 == 0, "a call's rsp (8 mod 16 at entry) is 0 mod 16 once the frame is pushed");
inline constexpr size_t kStartRspBelowBase = 8;
#endif

// The FP state every new, restarted and load-reset flow starts with (fix 1, K3, review I2): what a fresh Win32 fiber
// starts with whatever its creator runs (the T13 review's probe P1: creator MXCSR 0x9FC0, fresh fiber 0x1F80, control
// word 0x027F), so a flow starts exactly as a plain-exe fiber does: the plain exe is the reference every record,
// replay and online peer is compared with. Never the creating thread's live registers (a re-simulated flow would
// start in the mode of whatever ran the load). MXCSR: every exception masked, round to nearest, no FZ / DAZ; x87:
// every exception masked, 53-bit precision, round to nearest.
inline constexpr uint32_t kInitialMxcsr = 0x1F80;
inline constexpr uint16_t kInitialControlWord = 0x027F;
static_assert(kStartRspBelowBase % 16 == 8, "rsp is 8 mod 16 at FlowStart's entry");

#endif

using FlowEntry = void (*)(void* arg);

struct FlowStack {
  uint8_t* block = nullptr;  // the VirtualAlloc block (null: an initial flow)
  uintptr_t limit = 0;       // block + kFlowGuardBytes; an initial flow: the TIB's StackLimit at its last switch-out
  uintptr_t base = 0;        // limit + kFlowStackBytes; an initial flow: the TIB's StackBase at its last switch-out
  uintptr_t rsp = 0;         // the saved rsp (doa4_rb_switch_stacks writes it at a switch-out)
  uint64_t serial = 0;       // process-wide, new at every FlowCreate, FlowRestart and reset by LoadFibers
  bool is_initial = false;   // an OS thread's own stack (ConvertThread)
  bool is_free = false;      // on the free list (FlowDelete); FlowCreate takes from it first
  std::atomic<bool> running{false};  // the current flow of some OS thread
  std::atomic<uint32_t> owner{0};    // the OS thread id of its first run (0: never run since its frame was made)
  FlowEntry entry = nullptr;
  void* arg = nullptr;
  uint8_t user_flag = 0;  // the game's FIX 7 "dispatched" (doa4_app_hooks.cpp), carried by SaveFibers / LoadFibers
  std::atomic<uintptr_t> min_rsp{UINTPTR_MAX};  // the lowest saved rsp seen at a switch-out (R-14 headroom)
  std::atomic<uintptr_t> start_rsp{0};          // rsp at FlowStart's entry, last first run (test (h))
};

// Makes a flow that will run entry(arg) at its first SwitchTo: a block from the free list, else a new one. Null when
// VirtualAlloc or VirtualProtect fails (nothing kept).
FlowStack* FlowCreate(FlowEntry entry, void* arg);
// Puts a suspended flow and its block on the free list (the block is never freed). False, nothing done: null, an
// initial flow, a flow already free, or a running one.
bool FlowDelete(FlowStack* flow);
// FIX 7's path: makes the flow's initial frame again IN THE SAME BLOCK, with a new serial, user_flag 0 and no owner;
// counts one kDel then one kNew through the counting seam. False, nothing done: null, initial, free or running.
bool FlowRestart(FlowStack* flow, FlowEntry entry, void* arg);
// The calling OS thread's initial flow, made at the first call on the thread (also its current flow then).
FlowStack* ConvertThread();
// The calling OS thread's current flow; a thread that has none yet is converted first (ConvertThread).
FlowStack* CurrentFlow();
// Switches the calling OS thread from its current flow to `to` (nothing when `to` is the current flow); returns when
// a switch comes back. Aborts (one ERROR line, "[rb] fiber guard: ... cannot be resumed (<reason>)") when `to` is
// running on some OS thread (reason "running": another thread is on it) or FlowResumable(to) is false ("frame"). The
// "running" check is not race-free: `running` clears before the switch routine stores the rsp, so a switch from
// another thread in that window passes with a stale rsp (Threads above; the cure not made, T15g fix 1 F5). A block flow's limit
// and base never change here; an initial flow's are taken from the TIB at each switch-out.
void SwitchTo(FlowStack* to);
// SwitchTo's guard: limit <= rsp, rsp + kSavedSize <= base and the saved return at rsp + kSavedReturn non-zero (read
// only when the frame lies inside). An initial flow's limit and base are the TIB's at its last switch-out (both 0
// before any: false).
bool FlowResumable(const FlowStack* flow);

inline uint8_t FlowUserFlag(const FlowStack* flow) { return flow->user_flag; }
inline void SetFlowUserFlag(FlowStack* flow, uint8_t value) { flow->user_flag = value; }

// The seams. Counting: FlowRestart's kDel and kNew; unbound: nothing. The product binds no counter since T15g fix 1 F2
// (the guest CreateFiber / DeleteFiber hooks count kFibNew / kFibDel, rb_list_glue.cpp); the host test binds its own.
// Log: each ERROR line, whole; unbound: stderr.
enum class FlowEvent : uint8_t { kNew, kDel };
void SetFlowCounter(void (*count)(FlowEvent event));
void SetFlowLog(void (*log)(const char* line));

// The fibers' part of a save (design 6.7): every flow that is neither initial nor free, with its stack.
enum class FiberRefusal : uint8_t {
  kNone,
  kRunningHere,   // the calling thread runs a non-initial flow
  kRunningOther,  // a non-initial flow is running (on another thread)
  kFreedSinceSave,  // T16c (ledger R289): a flow of the snapshot is free now (CopyFlowsForPutBack)
};
struct FiberSnapshot {
  struct Flow {
    FlowStack* flow = nullptr;
    uint64_t serial = 0;
    uintptr_t rsp = 0;
    uint32_t owner = 0;
    uint8_t user_flag = 0;
    FlowEntry entry = nullptr;
    void* arg = nullptr;
    std::vector<uint8_t> stack;  // [rsp, base)
  };
  std::vector<Flow> flows;
  FiberRefusal refusal = FiberRefusal::kNone;  // why the last SaveFibers into it returned false
  uint64_t refused_serial = 0;                 // the running flow's serial then
};
// PRECONDITION of SaveFibers and LoadFibers (fix 1, K7, review M6): every other OS thread that runs flows is parked
// OUTSIDE SwitchTo while they run (T15's driver must guarantee it). Their "running" refusal is a check, not a lock:
// SwitchTo takes no lock, and it clears `from->running` before the switch routine stores `from->rsp`, so a save or
// load racing another thread's SwitchTo can copy or overwrite a stale rsp unrefused.
//
// False (out->flows empty, out->refusal says why) when a non-initial flow is running, here or on another thread (D1).
bool SaveFibers(FiberSnapshot* out);
// T15 (ledger R214 K5, plan M10): whether LoadFibers(snapshot) would load now: false (why says which) when a non-initial
// flow is running, here or on another thread; LoadFibers's own first check, made apart so the driver can refuse
// kFiberRunning BEFORE DrainGpu and Load. Takes the registry mutex; writes nothing. Same precondition as LoadFibers.
bool CanLoadFibers(const FiberSnapshot& snapshot, FiberRefusal* why = nullptr);
// Writes each saved flow back (stack bytes to the same addresses, rsp, serial, owner, user_flag, entry, arg; a flow
// freed since is taken off the free list), and resets every other live non-initial flow (made or restarted from the
// free list since the save) to its unstarted state: initial frame in its own block, new serial, user_flag 0. False,
// nothing written, on the same refusals as SaveFibers (why, when not null, says which): CanLoadFibers's check, made
// first under the same lock hold as the writes.
bool LoadFibers(const FiberSnapshot& snapshot, FiberRefusal* why = nullptr);

struct FiberStats {
  uint32_t flows = 0;    // live non-initial flows
  uint32_t initial = 0;  // initial flows (one an OS thread that has been converted)
  uint32_t free = 0;     // flows on the free list
  uint64_t created = 0;      // FlowCreate successes
  uint64_t restarted = 0;    // FlowRestart successes
  uint64_t cross_thread = 0; // switches to a flow owned by another thread
  bool have_headroom = false;  // a flow with a block has switched out and been resumed at least once
  // The lowest (min_rsp - limit) over such flows. min_rsp is recorded when a switch comes back to the flow, so this is
  // the headroom at switch-outs that were later RESUMED (logged as min_headroom_resumed=; fix 1, K6, review M3): the
  // last switch-out of a chain never resumed (one FIX 7 abandons) and the peak depth between switches are not seen.
  uint64_t min_headroom = 0;
  uint64_t min_serial = 0;     // that flow's serial
  // T16c (RZ-1, ledger R288): the flows LoadFibers reset (its MakeInitialFrame calls for flows made or restarted since
  // the snapshot) since start-up; counted there only, never reset.
  uint64_t reset = 0;
};
FiberStats GetFiberStats();

// Test seam (host tests only): the next FlowCreate that needs a new block behaves as if VirtualAlloc failed.
void FailNextAllocForTest();

// ---- T16c (rulings Z4, Z5, Z16 (c), RZ-1; ledger R288, R289): the judge's reads, copy and put-back ------------------
// All take the registry mutex; none is thread_local (observation 0919: a flow moves between OS threads).
//
// Calls fn(flow, ctx) for every flow that is neither initial nor free, in the registry's order (SaveFibers' order),
// with the registry mutex held: fn must call nothing of this file. The order changes only by a flow made (a new
// block) or a thread converted (an initial flow, skipped here).
void ForEachSavedFlow(void (*fn)(const FlowStack&, void*), void* ctx);

// The judge's present copy of the flows a snapshot taken at F holds (Z4): per flow, the fields LoadFibers writes
// (rsp, serial, owner, user_flag, entry, arg) as they are now, and the stack bytes now over [from, base), from =
// min(rsp at F, rsp now): a load of F writes [rsp at F, base), so a copy from the present rsp alone misses what the
// load writes below it when the present is shallower.
struct FlowCopy {
  FlowStack* flow = nullptr;
  uintptr_t from = 0;  // min(rsp at F, rsp now): the copy holds [from, base)
  uintptr_t rsp = 0;
  uint64_t serial = 0;
  uint32_t owner = 0;
  uint8_t user_flag = 0;
  FlowEntry entry = nullptr;
  void* arg = nullptr;
  std::vector<uint8_t> bytes;  // [from, base)
};
// For each flow of `at_f` (a FiberSnapshot SaveFibers filled at F): its present copy, in at_f's order. False (why set;
// `out` cleared) if a non-initial flow is running (kRunningHere / kRunningOther), or a flow of `at_f` is now free or
// initial (kFreedSinceSave).
bool CopyFlowsForPutBack(const FiberSnapshot& at_f, std::vector<FlowCopy>* out, FiberRefusal* why = nullptr);
// Writes each copy back: the bytes to [from, base) and the six fields (owner by the relaxed atomic store LoadFibers
// uses). Nothing of LoadFibers' free-list or reset branches. False (why set), nothing written, if a non-initial flow
// is running.
bool PutBackFlows(const std::vector<FlowCopy>& present, FiberRefusal* why = nullptr);
// Z16 (c) (R288: the flow named by its serial; 0 = off; no flow's serial is 0): LoadFibers skips the stack bytes of
// the saved flow with that serial and still writes its fields. Persistent until set to 0.
void SetSkipStackForTest(uint64_t serial);

}  // namespace doa4::rb
