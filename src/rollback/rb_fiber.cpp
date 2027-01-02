// The rollback exe's flows (rollback savestate core, Stage 3, T13; design 6.7; plan R-14; ledger R166); see
// rb_fiber.h. Rollback target only. Pure of the SDK (host-tested by tests/host/rb_fiber_host_test.cpp).
//
// The stack blocks, the guard before a switch, the TIB writes, the first run through FlowStart and the save / load of
// suspended stacks are after tarball/doa4-recomp runtime/game/fibers.cpp :161-241, :614-755 (GPL-3.0, commit
// 6f21122). Ours differs: 1 MiB blocks never freed (a deleted flow's block goes to a free list, R-14); FIX 7's reuse
// remakes the frame in the same block (FlowRestart); the initial frame sits lower so FlowStart's home area lies inside
// the block; a flow made after a save is reset by the load, not deleted (its record lives in doa4_app_hooks.cpp).

#include "rb_fiber.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <intrin.h>
#else
#include <pthread.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <unordered_set>

namespace doa4::rb {

namespace {

// ---- the registry: every flow ever made (never deleted), the free list; g_mu guards both and the flows' is_free --------
std::mutex g_mu;
std::vector<FlowStack*>& All() {
  static auto* all = new std::vector<FlowStack*>();  // never destroyed: flows outlive static destruction
  return *all;
}
std::vector<FlowStack*>& Free() {
  static auto* free_list = new std::vector<FlowStack*>();
  return *free_list;
}

std::atomic<uint64_t> g_serial{0};
std::atomic<uint64_t> g_created{0};
std::atomic<uint64_t> g_restarted{0};
std::atomic<uint64_t> g_cross_thread{0};
std::atomic<bool> g_fail_next_alloc{false};
std::atomic<uint64_t> g_reset{0};             // T16c (RZ-1): LoadFibers' resets (MakeInitialFrame in its W10 branch)
std::atomic<uint64_t> g_skip_stack_serial{0};  // T16c (Z16 (c)): SetSkipStackForTest; 0 = off
std::atomic<void (*)(FlowEvent)> g_count{nullptr};
std::atomic<void (*)(const char*)> g_log{nullptr};

void Log(const char* line) {
  if (void (*log)(const char*) = g_log.load(std::memory_order_acquire)) {
    log(line);
    return;
  }
  std::fputs(line, stderr);
  std::fputc('\n', stderr);
  std::fflush(stderr);
}

void CountEvent(FlowEvent e) {
  if (void (*count)(FlowEvent) = g_count.load(std::memory_order_acquire)) count(e);
}

// ---- the calling OS thread's flows (observation 0919): read and written only through these noinline accessors, so
// a read after a switch is a fresh TLS read on the thread running then (a flow may resume on another thread).
thread_local FlowStack* t_current = nullptr;
thread_local FlowStack* t_initial = nullptr;
[[gnu::noinline]] FlowStack* LoadCurrent() { return t_current; }
[[gnu::noinline]] void StoreCurrent(FlowStack* flow) { t_current = flow; }
[[gnu::noinline]] FlowStack* LoadInitial() { return t_initial; }
[[gnu::noinline]] void StoreInitial(FlowStack* flow) { t_initial = flow; }

uint32_t CurrentOsThreadId() {
#if defined(_WIN32)
  return static_cast<uint32_t>(GetCurrentThreadId());
#elif defined(__APPLE__)
  uint64_t tid = 0;
  pthread_threadid_np(nullptr, &tid);
  return static_cast<uint32_t>(tid);
#elif defined(__linux__)
  return static_cast<uint32_t>(syscall(SYS_gettid));
#else
  return 0u;
#endif
}

// An access violation or C++ exception escaping a flow's entry reaches the process's top-level filter here, as a
// Win32 fiber's start routine gives it one (kernel32's BaseFiberStart); without it the dispatcher's walk would end at
// FlowStart's zero return address and the process would die without calling the filter. Then the process ends with
// the exception's code. No C++ object with a destructor lives in this function (SEH and C++ unwinding do not mix).
void RunEntry(FlowStack* flow) {
#if defined(_WIN32)
  __try {
    flow->entry(flow->arg);
  } __except (UnhandledExceptionFilter(GetExceptionInformation())) {
    TerminateProcess(GetCurrentProcess(), GetExceptionCode());
  }
#else
  flow->entry(flow->arg);
#endif
}

// A flow's first run: the routine's retq lands here with rsp = base - kStartRspBelowBase (rb_fiber.h), as if called
// with a return address of 0. The entry never returns in the product (GuestFiberProc parks forever).
[[noreturn]] void FlowStart() noexcept {
  FlowStack* const flow = CurrentFlow();
#if defined(_WIN32)
  flow->start_rsp.store(reinterpret_cast<uintptr_t>(_AddressOfReturnAddress()), std::memory_order_relaxed);
#else
  flow->start_rsp.store(flow->base - kStartRspBelowBase, std::memory_order_relaxed);
#endif
  RunEntry(flow);
  char line[160];
  std::snprintf(line, sizeof(line), "[rb] fiber entry returned: flow serial %llu; aborting",
                static_cast<unsigned long long>(flow->serial));
  Log(line);
  std::abort();
}

// The unstarted state, in the flow's own block (theirs NewStack :218-241, placed lower): the frame the routine pops
// (zeros, and the fixed MXCSR and x87 control word a fresh Win32 fiber starts with: kInitialMxcsr /
// kInitialControlWord, never the calling thread's live registers, fix 1 K3), FlowStart as its return address, and
// above it the zero return slot and home area of FlowStart. A new serial, no owner, user_flag 0. Caller: g_mu held, or
// the flow not yet published.
void MakeInitialFrame(FlowStack* flow, FlowEntry entry, void* arg) {
  const uintptr_t frame = flow->base - kStartRspBelowBase - kSavedSize;
  std::memset(reinterpret_cast<void*>(frame), 0, flow->base - frame);
#if !defined(__APPLE__) || !defined(__aarch64__)
  *reinterpret_cast<uint32_t*>(frame + kSavedMxcsr) = kInitialMxcsr;
  *reinterpret_cast<uint16_t*>(frame + kSavedControlWord) = kInitialControlWord;
#endif
  *reinterpret_cast<uint64_t*>(frame + kSavedReturn) = reinterpret_cast<uint64_t>(&FlowStart);
  flow->rsp = frame;
  flow->entry = entry;
  flow->arg = arg;
  flow->user_flag = 0;
  flow->owner.store(0, std::memory_order_relaxed);
  flow->start_rsp.store(0, std::memory_order_relaxed);
  flow->serial = g_serial.fetch_add(1, std::memory_order_relaxed) + 1;
}

}  // namespace

FlowStack* FlowCreate(FlowEntry entry, void* arg) {
  {
    std::lock_guard<std::mutex> lk(g_mu);
    if (!Free().empty()) {
      FlowStack* const flow = Free().back();
      Free().pop_back();
      flow->is_free = false;
      MakeInitialFrame(flow, entry, arg);
      g_created.fetch_add(1, std::memory_order_relaxed);
      return flow;
    }
  }
#if defined(_WIN32)
  void* block = g_fail_next_alloc.exchange(false) ? nullptr
                                                  : VirtualAlloc(nullptr, kFlowStackBytes + kFlowGuardBytes,
                                                                 MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (block == nullptr) return nullptr;
  DWORD previous = 0;
  if (!VirtualProtect(block, kFlowGuardBytes, PAGE_NOACCESS, &previous)) {
    VirtualFree(block, 0, MEM_RELEASE);  // never a flow's: nothing can point into it
    return nullptr;
  }
#else
  void* block = nullptr;
  if (!g_fail_next_alloc.exchange(false)) {
    void* mapped = mmap(nullptr, kFlowStackBytes + kFlowGuardBytes, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mapped != MAP_FAILED) block = mapped;
  }
  if (block == nullptr) return nullptr;
  if (mprotect(block, kFlowGuardBytes, PROT_NONE) != 0) {
    munmap(block, kFlowStackBytes + kFlowGuardBytes);
    return nullptr;
  }
#endif
  auto* flow = new FlowStack();
  flow->block = static_cast<uint8_t*>(block);
  flow->limit = reinterpret_cast<uintptr_t>(block) + kFlowGuardBytes;
  flow->base = flow->limit + kFlowStackBytes;
  MakeInitialFrame(flow, entry, arg);
  std::lock_guard<std::mutex> lk(g_mu);
  All().push_back(flow);
  g_created.fetch_add(1, std::memory_order_relaxed);
  return flow;
}

bool FlowDelete(FlowStack* flow) {
  if (flow == nullptr || flow->is_initial) return false;
  std::lock_guard<std::mutex> lk(g_mu);
  if (flow->is_free || flow->running.load(std::memory_order_acquire)) return false;
  flow->is_free = true;
  Free().push_back(flow);
  return true;
}

bool FlowRestart(FlowStack* flow, FlowEntry entry, void* arg) {
  if (flow == nullptr || flow->is_initial) return false;
  {
    std::lock_guard<std::mutex> lk(g_mu);
    if (flow->is_free || flow->running.load(std::memory_order_acquire)) return false;
    MakeInitialFrame(flow, entry, arg);
  }
  g_restarted.fetch_add(1, std::memory_order_relaxed);
  CountEvent(FlowEvent::kDel);  // design 6.7: a reuse counts one deleted plus one created
  CountEvent(FlowEvent::kNew);
  return true;
}

FlowStack* ConvertThread() {
  if (FlowStack* initial = LoadInitial()) return initial;
  auto* flow = new FlowStack();
  flow->is_initial = true;
  flow->owner.store(CurrentOsThreadId(), std::memory_order_relaxed);
  flow->running.store(true, std::memory_order_release);
  flow->serial = g_serial.fetch_add(1, std::memory_order_relaxed) + 1;
  {
    std::lock_guard<std::mutex> lk(g_mu);
    All().push_back(flow);
  }
  StoreInitial(flow);
  if (LoadCurrent() == nullptr) StoreCurrent(flow);
  return flow;
}

FlowStack* CurrentFlow() {
  FlowStack* const flow = LoadCurrent();
  return flow != nullptr ? flow : ConvertThread();
}

bool FlowResumable(const FlowStack* flow) {
  if (flow->limit == 0 || flow->rsp < flow->limit || flow->rsp + kSavedSize > flow->base) return false;
  return *reinterpret_cast<const uint64_t*>(flow->rsp + kSavedReturn) != 0;
}

namespace {

[[noreturn]] void GuardAbort(const FlowStack* to, const char* reason) {
  char line[200];
  std::snprintf(line, sizeof(line),
                "[rb] fiber guard: flow serial %llu cannot be resumed (%s): rsp %llX, stack %llX-%llX; aborting",
                static_cast<unsigned long long>(to->serial), reason, static_cast<unsigned long long>(to->rsp),
                static_cast<unsigned long long>(to->limit), static_cast<unsigned long long>(to->base));
  Log(line);
  std::abort();
}

}  // namespace

void SwitchTo(FlowStack* to) {
  FlowStack* const from = CurrentFlow();
  if (to == from) return;
  // (1) The guard. "running" (fix 1, K1, review I1): a flow some OS thread is on (another thread's current flow; the
  // caller's own returned above) has a stale saved rsp, and switching to it would put two threads on one stack. The
  // load is atomic: another thread's SwitchTo writes it. Kept here beside FlowResumable, not in it: FlowResumable
  // judges the saved frame alone (its (g2) edges), while "running" is the flows' live state, and the exemption of the
  // caller's own flow is SwitchTo's. Not a lock (rb_fiber.h, SaveFibers' precondition), and not race-free (fix 2,
  // ledger R177): (3) clears from->running (release) before doa4_rb_switch_stacks stores from->rsp, so a switch from
  // another OS thread landing in that window passes this check with a stale rsp. It narrows I1's window; the cure (the
  // resumed side clears the previous flow's running after the switch returns) was not made (T15g fix 1 F5, rb_fiber.h
  // Threads). Then "frame" (theirs
  // :164-176).
  if (to->running.load(std::memory_order_acquire)) GuardAbort(to, "running");
  if (!FlowResumable(to)) GuardAbort(to, "frame");
  // D1: a flow runs on its owner thread; a switch from another is counted, the first one logged.
  const uint32_t self = CurrentOsThreadId();
  uint32_t owner = 0;
  if (!to->owner.compare_exchange_strong(owner, self, std::memory_order_relaxed) && owner != self) {
    if (g_cross_thread.fetch_add(1, std::memory_order_relaxed) == 0) {
      char line[160];
      std::snprintf(line, sizeof(line), "[rb] fiber cross-thread switch: flow serial %llu owned by thread %u, switched to on thread %u",
                    static_cast<unsigned long long>(to->serial), owner, self);
      Log(line);
    }
  }
#if defined(_WIN32)
  // (2) The TIB's stack bounds (theirs :178-184): DeallocationStack, GuaranteedStackBytes and FiberData stay. Only an
  // initial flow takes its bounds from the TIB (fix 1, K5, review M5); a block flow's are the constants FlowCreate set,
  // which MakeInitialFrame's memset, the guard and SaveFibers trust.
  NT_TIB* const tib = reinterpret_cast<NT_TIB*>(NtCurrentTeb());
  if (from->is_initial) {
    from->base = reinterpret_cast<uintptr_t>(tib->StackBase);
    from->limit = reinterpret_cast<uintptr_t>(tib->StackLimit);
  }
  tib->StackBase = reinterpret_cast<PVOID>(to->base);
  tib->StackLimit = reinterpret_cast<PVOID>(to->limit);
#elif defined(__APPLE__)
  if (from->is_initial && !from->base) {
    from->base = reinterpret_cast<uintptr_t>(pthread_get_stackaddr_np(pthread_self()));
    from->limit = from->base - pthread_get_stacksize_np(pthread_self());
  }
#else
  if (from->is_initial && from->base == 0) {
    pthread_attr_t attr;
    if (pthread_getattr_np(pthread_self(), &attr) == 0) {
      void* addr = nullptr;
      size_t sz = 0;
      if (pthread_attr_getstack(&attr, &addr, &sz) == 0 && addr != nullptr && sz != 0) {
        from->limit = reinterpret_cast<uintptr_t>(addr);
        from->base = from->limit + sz;
      }
      pthread_attr_destroy(&attr);
    }
  }
#endif
  // (3) The thread's current flow.
  from->running.store(false, std::memory_order_release);
  to->running.store(true, std::memory_order_release);
  StoreCurrent(to);
  // (4) The switch; returns when a switch comes back to `from` (on whatever thread runs it then).
  doa4_rb_switch_stacks(&from->rsp, to->rsp);
  if (from->block != nullptr) {
    uintptr_t low = from->min_rsp.load(std::memory_order_relaxed);
    while (from->rsp < low && !from->min_rsp.compare_exchange_weak(low, from->rsp, std::memory_order_relaxed)) {
    }
  }
}

void SetFlowCounter(void (*count)(FlowEvent event)) { g_count.store(count, std::memory_order_release); }
void SetFlowLog(void (*log)(const char* line)) { g_log.store(log, std::memory_order_release); }

namespace {

// The refusal both SaveFibers and LoadFibers make (theirs: a saved fiber is running). Caller: g_mu held, and the
// calling thread converted (CurrentFlow called before the lock: ConvertThread takes g_mu).
FiberRefusal RunningFlow(uint64_t* serial) {
  FlowStack* const here = LoadCurrent();
  if (!here->is_initial) {
    *serial = here->serial;
    return FiberRefusal::kRunningHere;
  }
  for (FlowStack* flow : All()) {
    if (flow->is_initial || flow->is_free || !flow->running.load(std::memory_order_acquire)) continue;
    *serial = flow->serial;
    return FiberRefusal::kRunningOther;
  }
  return FiberRefusal::kNone;
}

}  // namespace

bool SaveFibers(FiberSnapshot* out) {
  out->flows.clear();
  out->refusal = FiberRefusal::kNone;
  out->refused_serial = 0;
  CurrentFlow();  // converts the calling thread first (outside g_mu: ConvertThread takes it)
  std::lock_guard<std::mutex> lk(g_mu);
  out->refusal = RunningFlow(&out->refused_serial);
  if (out->refusal != FiberRefusal::kNone) return false;
  for (FlowStack* flow : All()) {
    if (flow->is_initial || flow->is_free) continue;
    FiberSnapshot::Flow& e = out->flows.emplace_back();
    e.flow = flow;
    e.serial = flow->serial;
    e.rsp = flow->rsp;
    e.owner = flow->owner.load(std::memory_order_relaxed);
    e.user_flag = flow->user_flag;
    e.entry = flow->entry;
    e.arg = flow->arg;
    const auto* stack = reinterpret_cast<const uint8_t*>(flow->rsp);
    e.stack.assign(stack, stack + (flow->base - flow->rsp));
  }
  return true;
}

bool CanLoadFibers(const FiberSnapshot& snapshot, FiberRefusal* why) {
  (void)snapshot;  // the refusal is about the live flows (any non-initial one running), not the snapshot's
  CurrentFlow();
  std::lock_guard<std::mutex> lk(g_mu);
  uint64_t serial = 0;
  const FiberRefusal refusal = RunningFlow(&serial);
  if (why != nullptr) *why = refusal;
  return refusal == FiberRefusal::kNone;
}

bool LoadFibers(const FiberSnapshot& snapshot, FiberRefusal* why) {
  // T15 (K5): CanLoadFibers's check first, here under the same lock as the writes (so no switch can slip in between
  // the check and the writes on this side); its refusal writes nothing.
  CurrentFlow();
  std::lock_guard<std::mutex> lk(g_mu);
  uint64_t serial = 0;
  const FiberRefusal refusal = RunningFlow(&serial);
  if (why != nullptr) *why = refusal;
  if (refusal != FiberRefusal::kNone) return false;
  std::unordered_set<const FlowStack*> saved;
  for (const FiberSnapshot::Flow& e : snapshot.flows) {
    FlowStack* const flow = e.flow;
    if (e.serial != g_skip_stack_serial.load(std::memory_order_relaxed)) {  // T16c: the skip-stack seam (0 = off)
      std::memcpy(reinterpret_cast<void*>(e.rsp), e.stack.data(), e.stack.size());
    }
    flow->rsp = e.rsp;
    flow->serial = e.serial;
    flow->owner.store(e.owner, std::memory_order_relaxed);
    flow->user_flag = e.user_flag;
    flow->entry = e.entry;
    flow->arg = e.arg;
    if (flow->is_free) {  // deleted since the save: back off the free list
      flow->is_free = false;
      std::vector<FlowStack*>& list = Free();
      for (size_t i = 0; i < list.size(); ++i) {
        if (list[i] == flow) {
          list.erase(list.begin() + static_cast<std::ptrdiff_t>(i));
          break;
        }
      }
    }
    saved.insert(flow);
  }
  // Made (or taken from the free list) since the save: back to unstarted, in its own block, for the record that
  // names it (doa4_app_hooks.cpp's g_fibers, which LoadFibers cannot reach).
  for (FlowStack* flow : All()) {
    if (flow->is_initial || flow->is_free || saved.count(flow) != 0) continue;
    MakeInitialFrame(flow, flow->entry, flow->arg);
    g_reset.fetch_add(1, std::memory_order_relaxed);  // T16c (RZ-1): counted here only
  }
  return true;
}

FiberStats GetFiberStats() {
  FiberStats s;
  std::lock_guard<std::mutex> lk(g_mu);
  for (const FlowStack* flow : All()) {
    if (flow->is_initial) {
      ++s.initial;
      continue;
    }
    if (flow->is_free) {
      ++s.free;
    } else {
      ++s.flows;
    }
    const uintptr_t low = flow->min_rsp.load(std::memory_order_relaxed);
    if (low == UINTPTR_MAX) continue;
    const uint64_t headroom = low - flow->limit;
    if (!s.have_headroom || headroom < s.min_headroom) {
      s.have_headroom = true;
      s.min_headroom = headroom;
      s.min_serial = flow->serial;
    }
  }
  s.created = g_created.load(std::memory_order_relaxed);
  s.restarted = g_restarted.load(std::memory_order_relaxed);
  s.cross_thread = g_cross_thread.load(std::memory_order_relaxed);
  s.reset = g_reset.load(std::memory_order_relaxed);
  return s;
}

void FailNextAllocForTest() { g_fail_next_alloc.store(true); }

// ---- T16c (rulings Z4, Z5, Z16 (c), RZ-1; ledger R288, R289): the judge's reads, copy and put-back ---------------
void ForEachSavedFlow(void (*fn)(const FlowStack&, void*), void* ctx) {
  std::lock_guard<std::mutex> lk(g_mu);
  for (const FlowStack* flow : All()) {
    if (flow->is_initial || flow->is_free) continue;
    fn(*flow, ctx);
  }
}

bool CopyFlowsForPutBack(const FiberSnapshot& at_f, std::vector<FlowCopy>* out, FiberRefusal* why) {
  out->clear();
  CurrentFlow();  // converts the calling thread first (outside g_mu: ConvertThread takes it)
  std::lock_guard<std::mutex> lk(g_mu);
  uint64_t serial = 0;
  FiberRefusal refusal = RunningFlow(&serial);
  if (refusal == FiberRefusal::kNone) {
    for (const FiberSnapshot::Flow& e : at_f.flows) {
      if (e.flow->is_free || e.flow->is_initial) {
        refusal = FiberRefusal::kFreedSinceSave;
        break;
      }
    }
  }
  if (why != nullptr) *why = refusal;
  if (refusal != FiberRefusal::kNone) return false;
  out->reserve(at_f.flows.size());
  for (const FiberSnapshot::Flow& e : at_f.flows) {
    const FlowStack* const flow = e.flow;
    FlowCopy& c = out->emplace_back();
    c.flow = e.flow;
    c.rsp = flow->rsp;
    c.from = e.rsp < flow->rsp ? e.rsp : flow->rsp;  // min(rsp at F, rsp now): a load of F writes [rsp at F, base)
    c.serial = flow->serial;
    c.owner = flow->owner.load(std::memory_order_relaxed);
    c.user_flag = flow->user_flag;
    c.entry = flow->entry;
    c.arg = flow->arg;
    const auto* stack = reinterpret_cast<const uint8_t*>(c.from);
    c.bytes.assign(stack, stack + (flow->base - c.from));
  }
  return true;
}

bool PutBackFlows(const std::vector<FlowCopy>& present, FiberRefusal* why) {
  CurrentFlow();
  std::lock_guard<std::mutex> lk(g_mu);
  uint64_t serial = 0;
  const FiberRefusal refusal = RunningFlow(&serial);
  if (why != nullptr) *why = refusal;
  if (refusal != FiberRefusal::kNone) return false;
  for (const FlowCopy& c : present) {
    FlowStack* const flow = c.flow;
    std::memcpy(reinterpret_cast<void*>(c.from), c.bytes.data(), c.bytes.size());
    flow->rsp = c.rsp;
    flow->serial = c.serial;
    flow->owner.store(c.owner, std::memory_order_relaxed);
    flow->user_flag = c.user_flag;
    flow->entry = c.entry;
    flow->arg = c.arg;
  }
  return true;
}

void SetSkipStackForTest(uint64_t serial) { g_skip_stack_serial.store(serial, std::memory_order_relaxed); }

}  // namespace doa4::rb
