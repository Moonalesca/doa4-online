// The retail online proof's stand-in for Xbox Live and its diagnostics (rp_live.h). The game build only.
//
// Hooks run on whichever guest thread made the call. One mutex (State::mu) guards the stand-in's shared state; it is
// never held across BroadcastNotification or across a log write: lines and notifications are collected under it and
// sent after it is released. The diagnostics' memory checks (Mapped: Memory::LookupHeap and
// BaseHeap::QueryRangeAccess, which take the memory's own lock) do run under it, so the lock order is State::mu, then
// the memory's lock; nothing here takes them the other way round.
//
// Round 4 (rp_async.h): an answered asynchronous message is taken at the call (LaterHook, on the calling guest thread:
// the message buffer copied into the system heap, the request queued under State::mu) and completed by the frame step
// (OnFrame, the main thread, before the game's frame function): the queue is read under State::mu, then, with the
// mutex released, the answer runs (XmsgHook on the copy: the checked reads and writes of rounds 3 and 4) and
// KernelState::CompleteOverlappedEx writes the overlapped's result, extended error and length and sets its event (it
// takes the object table's lock and the event's own; neither is held by the stand-in, and State::mu is not held
// across it). A cancel (CancelHook) completes a pending request on the cancelling thread, the same way.
// Round 3a (reviews F2, F3, F4 of round 4): the SDK marks the overlapped pending before it asks LaterHook, so a request
// is never completed before its pending mark; a taken request stays in the queue as running until the frame step has
// finished it, and the take, the finish and a cancel each decide and write the overlapped under State::overlapped_mu,
// so a restart or a cancel from another thread during the completion completes nothing twice; a request shorter than
// the structure its answer reads is not copied, and the answer refuses it.
#include "rp_live.h"

#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <optional>
#include <random>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include <fmt/format.h>

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xam/live_hooks.h>
#include <rex/system/xevent.h>
#include <rex/system/xio.h>
#include <rex/system/xmemory.h>

#include "generated/default/dead_or_alive_4_init.h"

#include "../doa4_intro_skip.h"
#include "rp_answers.h"
#include "rp_async.h"
#include "rp_meet.h"
#include "rp_rules.h"
#include "rp_session.h"
#include "rp_stats.h"
#include "rp_storage.h"

namespace doa4::rp::live {
namespace {

namespace xam = rex::kernel::xam;

constexpr uint32_t kUiWord = 0x830C1CAC;
constexpr uint32_t kBusyWord = 0x830CA810;
// sub_824A6218 stores here the word at its r3+20: a pointer to the screen object it switches to (measured values
// 0x82E751F4 and 0x82E6FB54 are screen-object pointers, not ids)
constexpr uint32_t kScreenNext = 0x830CA80C;
constexpr uint32_t kManagerPtr = 0x82E6EC10;
constexpr uint32_t kErrorAccessDenied = 0x5;
// The stats reader's state machine (sub_8243FBD0's r30, generated/default/dead_or_alive_4_recomp.11.cpp:56035): its
// state word at +0, and the eleven "view taken in" words that sub_8243F738 (recomp.11.cpp:55382) checks, in its order,
// to decide whether another stats read is needed. Round 3 diagnostics.
constexpr uint32_t kStatsBlock = 0x833FDB40;
constexpr std::array<uint32_t, 11> kStatsViewFlags = {8, 56, 72, 96, 88, 92, 240, 276, 312, 348, 384};
// Round 4 diagnostics. The storage step's object: the pointer at kStatsBlock + 1860 (sub_8243F070's r3), whose word at +0
// sub_8243F588 polls (recomp.11.cpp:58133-58140 reads it for 7). The flush flag kStatsBlock + 3948 and the manager's
// words +100 and +92: loc_8244099C's second route to state 7 (recomp.11.cpp:57998-58034, ruling R54 d).
constexpr uint32_t kStorageObjSlot = kStatsBlock + 1860;
constexpr uint32_t kFlushFlag = kStatsBlock + 3948;
constexpr uint32_t kOverlappedSize = 0x1C;  // XAM_OVERLAPPED

static_assert(int(xam::LiveRoute::kBind) == kRouteBind && int(xam::LiveRoute::kSendTo) == kRouteSendTo &&
                  int(xam::LiveRoute::kRecvFrom) == kRouteRecvFrom,
              "rp_rules.h route values are the SDK's LiveRoute");
static_assert(int(xam::LiveAddressKind::kNoAnswer) == int(AddressKind::kNoAnswer) &&
                  int(xam::LiveAddressKind::kUse) == int(AddressKind::kUse) &&
                  int(xam::LiveAddressKind::kDrop) == int(AddressKind::kDrop),
              "rp_rules.h answer kinds are the SDK's LiveAddressKind");

// A watched value: logged at its first sample and on every change.
struct Watch {
  const char* name;
  bool off = false;   // a fixed address failed the check (logged once)
  bool seen = false;  // sampled at least once (value or unreadable)
  bool readable = false;
  uint32_t value = 0;
  uint32_t object = 0;  // 69A8.r3+40 only: the object whose byte was sampled
};

struct State {
  std::mutex mu;
  int index = 0;
  std::string name;
  Answers answers;
  SigninOrder order = SigninOrder::kNever;  // written once in Install, before guest code
  SigninSchedule schedule;
  LiveConnection live;
  // The late order's flag: set by the frame step right before it broadcasts the sign-in screen's 0xA/1 (OnFrame).
  std::atomic<bool> signin_delivered{false};
  // A listener with the Live bit in its mask exists (set by AfterHook on XamNotifyCreateListener's success).
  std::atomic<bool> live_listener{false};
  // diagnostics (under mu)
  Watch ui_word{"ui_word"}, busy_word{"busy_word"}, mgr{"mgr"}, mgr16{"mgr+16"}, mgr4380{"mgr+4380"};
  Watch screen_next{"screen_next"};
  Watch stats_state{"stats_state"}, stats_views{"stats_views"};
  Watch s_ui_word{"69A8.ui_word"}, s_mgr16{"69A8.mgr+16"}, s_obj40{"69A8.r3+40"};
  // round 4: the requests answered later (under mu), their timing (written once in Install), two watches
  async::Queue pending;
  async::Timing timing;
  Watch fbd0_thread{"FBD0.thread"}, route7{"route7"};
  // Round 3a (review F3): the overlapped lock. Held by LaterHook, Complete and CancelHook around the queue's decision
  // (taken, finished, cancelled; under mu, which is taken inside it) together with the stand-in's writes to that
  // overlapped (the pending mark at the take, a completion, a cancel's completion), so that a restart or a cancel from
  // another thread and the frame step's completion are each one step for the other. Lock order: overlapped_mu, then
  // mu, then the memory's lock and the kernel's object table and event locks (KernelState::CompleteOverlappedEx,
  // XEvent::Reset). Only those three hooks take it; none runs guest code while holding it.
  std::mutex overlapped_mu;
  // Task 7 round 3b. The meeting store (rp_meet.h): one per process, opened by Install under `on` only, before guest
  // code, on the switch's DOA4_RP_DIR; never destroyed, never replaced, so it is read without a lock. Its methods block
  // on file I/O under the store's own mutex (round 3a: about 20 ms per file another process holds, a put that reads
  // first up to about 42 ms), so it is called only with neither mu nor overlapped_mu held (ledger ruling R92): from the
  // frame step's completion of a deferred request (Complete) or from a synchronous call's hook. Its sink writes a
  // line to live_calls.log and never calls back into it.
  meet::Store* store = nullptr;
  // Ledger ruling R94: the hosted session's put, tried again by the frame step after a failure (rp_session.h Putter;
  // its put function calls store->PutSession). Made by Install under `on` with the store; never destroyed.
  session::Putter* putter = nullptr;
  // The contexts and properties this copy last set (session_context, session_property; under mu), copied out under
  // mu for a hosted create's record.
  session::Settings settings;
  // The id of the session this copy last hosted (session_create; under mu): the seam for round 3b's second half (the
  // QoS answers, which read and write that session's QoS data in the store).
  std::optional<uint64_t> hosted;
};
State& St() {
  static State* s = new State;  // never destroyed: a guest thread may call a hook while the process exits
  return *s;
}

std::atomic<bool> g_diag{false};
std::atomic<bool> g_on{false};
thread_local int t_bound_port = -1;  // the host port this thread's last bind was mapped to (the socket line)
std::atomic<uint32_t> g_frame_thread{0};  // diagnostics: the frame step's thread number (OnFrame)
// Task 7 round 3b, diagnostics (ruling R66's trigger, R88 (1)): each thread line once per run.
std::atomic<bool> g_frame_thread_logged{false};
std::atomic<bool> g_create_started{false}, g_search_started{false};
std::atomic<bool> g_create_answered{false}, g_search_answered{false};

// This thread's number as the C++ runtime prints it (the OS thread id on Windows); diagnostics only.
uint32_t ThreadNumber() {
  thread_local const uint32_t n = [] {
    std::ostringstream text;
    text << std::this_thread::get_id();
    return uint32_t(std::strtoul(text.str().c_str(), nullptr, 10));
  }();
  return n;
}

// `size` bytes at `address` are guest memory with at least `access`.
bool Mapped(uint32_t address, uint32_t size, rex::memory::PageAccess access) {
  auto* ks = rex::system::kernel_state();
  rex::memory::Memory* memory = ks ? ks->memory() : nullptr;
  if (!memory || size == 0 || uint64_t(address) + size - 1 > 0xFFFFFFFFull) return false;
  rex::memory::BaseHeap* heap = memory->LookupHeap(address);
  if (!heap || heap != memory->LookupHeap(address + size - 1)) return false;
  const rex::memory::PageAccess got = heap->QueryRangeAccess(address, address + size - 1);
  if (access == rex::memory::PageAccess::kReadWrite) return got == rex::memory::PageAccess::kReadWrite;
  return got != rex::memory::PageAccess::kNoAccess;
}
bool Readable(uint32_t address, uint32_t size) { return Mapped(address, size, rex::memory::PageAccess::kReadOnly); }

uint8_t* Host(uint32_t address) {
  return rex::system::kernel_state()->memory()->TranslateVirtual<uint8_t*>(address);
}
std::optional<uint32_t> Read32(uint32_t address) {
  if (!Readable(address, 4)) return std::nullopt;
  return rex::memory::load_and_swap<uint32_t>(Host(address));
}
std::optional<uint32_t> Read8(uint32_t address) {
  if (!Readable(address, 1)) return std::nullopt;
  return uint32_t(*Host(address));
}

std::string Hex8(uint32_t v) { return fmt::format("{:08X}", v); }

// One sample of `w`: `value` is the sample, or std::nullopt with `why` when it could not be read.
void Sample(Watch& w, std::optional<uint32_t> value, const std::string& why, std::vector<std::string>& out,
            const std::string& suffix = {}) {
  if (w.off) return;
  if (!value) {
    if (!w.seen || w.readable) out.push_back(fmt::format("diag watch {} = unreadable ({}){}", w.name, why, suffix));
    w.seen = true;
    w.readable = false;
    return;
  }
  if (!w.seen || !w.readable) {
    out.push_back(fmt::format("diag watch {} = {:#x} (first sample){}", w.name, *value, suffix));
  } else if (w.value != *value) {
    out.push_back(fmt::format("diag watch {} = {:#x} (was {:#x}){}", w.name, *value, w.value, suffix));
  }
  w.seen = true;
  w.readable = true;
  w.value = *value;
}

// A watch on a fixed address: when the address fails the check the watch logs it once and stops.
void SampleFixed(Watch& w, uint32_t address, std::vector<std::string>& out) {
  if (w.off) return;
  const std::optional<uint32_t> v = Read32(address);
  if (!v) {
    w.off = true;
    out.push_back(fmt::format("diag watch {} off: {} is not readable guest memory", w.name, Hex8(address)));
    return;
  }
  Sample(w, v, {}, out);
}

// The manager's word at +offset: the pointer at kManagerPtr is checked, then the word it points into.
std::optional<uint32_t> ManagerWord(uint32_t offset, std::string& why) {
  const std::optional<uint32_t> mgr = Read32(kManagerPtr);
  if (!mgr) {
    why = "manager pointer slot " + Hex8(kManagerPtr) + " not readable";
    return std::nullopt;
  }
  const std::optional<uint32_t> v = *mgr ? Read32(*mgr + offset) : std::nullopt;
  if (!v) why = "pointer @" + Hex8(*mgr);
  return v;
}

// stats_views: bit i is set when the i-th word of kStatsViewFlags (from kStatsBlock) is non-zero, i.e. the game has
// taken in that view's result. A word that fails the check turns the watch off, as SampleFixed does.
void SampleViews(Watch& w, std::vector<std::string>& out) {
  if (w.off) return;
  uint32_t mask = 0;
  for (size_t i = 0; i < kStatsViewFlags.size(); ++i) {
    const std::optional<uint32_t> v = Read32(kStatsBlock + kStatsViewFlags[i]);
    if (!v) {
      w.off = true;
      out.push_back(fmt::format("diag watch {} off: {} is not readable guest memory", w.name,
                                Hex8(kStatsBlock + kStatsViewFlags[i])));
      return;
    }
    if (*v != 0) mask |= 1u << i;
  }
  Sample(w, mask, {}, out);
}

void Emit(const std::vector<std::string>& lines) {
  for (const std::string& l : lines) rp::LogLine(l);
}

// The answer a notification belongs to, for its log line.
const char* Source(const Notification& n) {
  return n.id == kNotifyLiveConnection ? "live_connection" : "XamShowSigninUI";
}

void Broadcast(const std::vector<Notification>& notes, const std::string& why) {
  auto* ks = rex::system::kernel_state();
  for (const Notification& n : notes) {
    if (ks) ks->BroadcastNotification(n.id, n.value);
    rp::LogLine(fmt::format("stand-in {}: notify {:#x} {:#x}{}", Source(n), n.id, n.value, why));
  }
}

// ---- the hooks ----

std::optional<uint32_t> SigninState(uint32_t user) {
  State& s = St();
  // acquire: pairs with the frame step's release store, made before the 0xA/1 is queued (OnFrame)
  return SigninAnswer(user, s.order, s.signin_delivered.load(std::memory_order_acquire));
}

std::optional<uint64_t> XuidHook(uint32_t user) {
  State& s = St();
  if (user != 0 || s.answers.Skipped("xuid")) return std::nullopt;
  return Xuid(s.index);
}

std::optional<std::string> NameHook(uint32_t user) {
  State& s = St();
  if (user != 0 || s.answers.Skipped("name")) return std::nullopt;
  return s.name;
}

std::optional<uint32_t> PrivilegeHook(uint32_t user, uint32_t) {
  State& s = St();
  // user 0, or 0xFF ("any signed-in user", which the SDK answers like user 0)
  if ((user != 0 && user != 0xFF) || s.answers.Skipped("privilege")) return std::nullopt;
  return 1u;  // granted
}

std::optional<uint32_t> NetHook(std::string_view name, std::span<const uint32_t> args) {
  State& s = St();
  if (name == "NetDll_XNetGetTitleXnAddr") {
    // (caller, XNADDR*) -> status
    if (s.answers.Skipped("xnaddr") || args.size() < 2) return std::nullopt;
    if (!Mapped(args[1], 36, rex::memory::PageAccess::kReadWrite)) return std::nullopt;  // the SDK's own path
    const auto bytes = XnAddrBytes(s.index);
    std::memcpy(Host(args[1]), bytes.data(), bytes.size());
    return kXnAddrStatus;
  }
  // SEAM for round 3b's second half (parts C and D, not built here): the by-reading answers of NetDll_XNetQosListen
  // (PutQos into St().store for the id the game passes; St().hosted is the id this copy hosts), NetDll_XNetQosLookup
  // (GetQos from St().store for each id asked) and NetDll_XNetXnAddrToInAddr go here, each with its own skip name. This
  // hook is a synchronous call's hook: it may call the store with neither State::mu nor State::overlapped_mu held (R92).
  if (const auto it = s.answers.net.find(name); it != s.answers.net.end()) return it->second;
  return std::nullopt;
}

std::optional<uint32_t> UiHook(std::string_view name, std::span<const uint32_t>) {
  State& s = St();
  if (name == "XamShowSigninUI") {
    if (s.answers.Skipped("signin_ui")) return std::nullopt;
    std::vector<Notification> now;
    bool started;
    {
      std::lock_guard<std::mutex> lock(s.mu);
      started = s.schedule.Start(doa4::intro_skip::Frames(), now);
    }
    if (!started) return kErrorAccessDenied;  // a sign-in screen is already up (fork: xam_ui.cc:2226-2228)
    Broadcast(now, "");
    return 0u;  // X_ERROR_SUCCESS
  }
  if (const auto it = s.answers.ui.find(name); it != s.answers.ui.end()) return it->second;
  return std::nullopt;
}

// XUserReadStats (built-in answers stats_read and stats_rows; rp_stats.h): the request at `buffer` is read through
// checked reads (its 28 bytes; then, only once CheckRequest has bounded the counts, the ids and the specs), the reply
// is built by rp_stats and written only when [results_ptr, results_ptr + results_size) is writable guest memory (the
// sum checked against wrapping by BuildReply). A request that fails a check writes nothing. One line in
// live_calls.log, the same text for the same request (so a request repeated every frame folds):
//   stand-in stats_read: <rp_stats Describe> shape=<rows|none> -> 0x<code>[ (<why>)]
bool OnLive();

uint32_t StatsRead(uint32_t buffer, stats::Shape shape) {
  stats::Request r;
  std::vector<uint64_t> ids;
  std::vector<stats::View> views;
  uint32_t code = stats::kInvalidArg;
  std::string why;
  if (buffer == 0 || !Readable(buffer, stats::kRequestSize)) {  // round 3a: 0 is the deferred route's "no copy" (F4)
    why = "request @" + Hex8(buffer) + " not readable";
  } else {
    std::array<uint8_t, stats::kRequestSize> raw;
    std::memcpy(raw.data(), Host(buffer), raw.size());
    r = stats::DecodeRequest(raw);
    code = stats::CheckRequest(r, OnLive());
    if (code != stats::kSuccess) {
      why = fmt::format("check: ids {:#x} @{} specs {:#x} @{}", r.xuids_count, Hex8(r.xuids_ptr), r.specs_count,
                        Hex8(r.specs_ptr));
    } else if (!Readable(r.xuids_ptr, r.xuids_count * 8) || !Readable(r.specs_ptr, r.specs_count * stats::kSpecSize)) {
      code = stats::kInvalidArg;
      why = "ids or specs not readable";
    } else {
      ids = stats::DecodeIds(std::span<const uint8_t>(Host(r.xuids_ptr), r.xuids_count * 8), r.xuids_count);
      views = stats::DecodeSpecs(std::span<const uint8_t>(Host(r.specs_ptr), r.specs_count * stats::kSpecSize),
                                 r.specs_count);
      // The buffer is checked first: a size the guest has not mapped is never allocated here.
      if (!Mapped(r.results_ptr, r.results_size, rex::memory::PageAccess::kReadWrite)) {
        code = stats::kInvalidArg;
        why = "result buffer not writable";
      } else {
        const stats::Reply reply = stats::BuildReply(r, ids, views, shape, stats::EmptyRows());
        code = reply.code;
        if (code != stats::kSuccess) {
          why = "the result does not fit";
        } else {
          std::memcpy(Host(r.results_ptr), reply.bytes.data(), reply.bytes.size());  // == results_size bytes
        }
      }
    }
  }
  rp::LogLine(fmt::format("stand-in stats_read: {} shape={} -> {:#x}{}", stats::Describe(r, ids, views),
                          shape == stats::Shape::kRowPerId ? "rows" : "none", code,
                          why.empty() ? "" : " (" + why + ")"));
  return code;
}

// Logged on to Live as the stand-in answers it: user 0 is answered 2 now (acquire as in SigninState).
bool OnLive() {
  State& s = St();
  return SigninAnswer(0, s.order, s.signin_delivered.load(std::memory_order_acquire)).has_value();
}

// A UTF-16 big-endian string at `address`, read one checked character at a time up to its 0 or `max` characters; no
// value when a character is not readable before either.
std::optional<std::u16string> ReadU16(uint32_t address, size_t max) {
  std::u16string out;
  for (size_t i = 0; i < max; ++i) {
    const uint32_t at = address + uint32_t(2 * i);
    if (!Readable(at, 2)) return std::nullopt;
    const uint8_t* p = Host(at);
    const char16_t c = char16_t((uint16_t(p[0]) << 8) | p[1]);
    if (c == 0) return out;
    out += c;
  }
  return out;
}

// XStorageBuildServerPath (built-in answer storage_path; rp_storage.h). The request's 0x28 bytes, the file name and the
// length are read through checks; the path and the length are written only when both targets are writable guest
// memory. One line in live_calls.log:
//   stand-in storage_path: user=0x<n> facility=<n> file=<name> path=<path> length=<n|-> -> 0x<code>[ (<why>)]
uint32_t StoragePath(uint32_t buffer) {
  State& s = St();
  storage::BuildRequest r;
  std::u16string file;
  storage::BuildReply reply;
  std::string why;
  if (buffer == 0 || !Readable(buffer, storage::kBuildRequestSize)) {
    why = "request @" + Hex8(buffer) + " not readable";
  } else {
    std::array<uint8_t, storage::kBuildRequestSize> raw;
    std::memcpy(raw.data(), Host(buffer), raw.size());
    r = storage::DecodeBuild(raw);
    std::optional<std::u16string> name = std::u16string();
    if (r.file_name_ptr != 0) name = ReadU16(r.file_name_ptr, storage::kMaxFileName);
    std::optional<uint32_t> length_in = 0u;
    if (r.server_path_length_ptr != 0) length_in = Read32(r.server_path_length_ptr);
    if (!name || !length_in) {
      why = "file name or length not readable";
    } else {
      file = *name;
      const bool on_live = OnLive();
      const std::optional<uint64_t> user_xuid =
          (r.user_index == 0 && on_live) ? std::optional<uint64_t>(Xuid(s.index)) : std::nullopt;
      auto* ks = rex::system::kernel_state();
      reply = storage::BuildServerPath(r, on_live, user_xuid, file, *length_in, ks ? ks->title_id() : 0);
      if (reply.code == storage::kSuccess) {
        const bool path_ok = reply.path_bytes.empty() ||
                             Mapped(r.server_path_ptr, uint32_t(reply.path_bytes.size()),
                                    rex::memory::PageAccess::kReadWrite);
        const bool length_ok = Mapped(r.server_path_length_ptr, 4, rex::memory::PageAccess::kReadWrite);
        if (!path_ok || !length_ok) {
          reply.code = storage::kInvalidArg;
          why = "path or length not writable";
        } else {
          if (!reply.path_bytes.empty()) {
            std::memcpy(Host(r.server_path_ptr), reply.path_bytes.data(), reply.path_bytes.size());
          }
          rex::memory::store_and_swap<uint32_t>(Host(r.server_path_length_ptr), *reply.length);
        }
      }
    }
  }
  rp::LogLine(fmt::format("stand-in storage_path: user={:#x} facility={} file={} path={} length={} -> {:#x}{}",
                          r.user_index, r.facility, storage::Ascii(file), storage::Ascii(reply.path),
                          reply.length && reply.code == storage::kSuccess ? std::to_string(*reply.length) : "-",
                          reply.code, why.empty() ? "" : " (" + why + ")"));
  return reply.code;
}

// XStorageEnumerate (built-in answer storage_enum; rp_storage.h). The message's first word (the task), the task's 0x4C
// bytes and its marshalled request (at most kMaxMarshalled bytes) are read through checks; the results are written only
// when [results_ptr, results_ptr + results_size) is writable guest memory, checked before anything is built. One line:
//   stand-in storage_enum: path=<path> start=<n> max=<n> results=0x<size> at=@<8 hex> -> 0x<code>[ (<why>)]
uint32_t StorageEnum(uint32_t buffer) {
  std::optional<storage::Task> task;
  std::optional<storage::EnumRequest> req;
  uint32_t code = storage::kInvalidArg;
  std::string why;
  const std::optional<uint32_t> task_ptr = buffer ? Read32(buffer) : std::nullopt;
  if (!task_ptr) {
    why = "message @" + Hex8(buffer) + " not readable";
  } else if (*task_ptr != 0 && !Readable(*task_ptr, storage::kTaskSize)) {
    why = "task @" + Hex8(*task_ptr) + " not readable";
  } else {
    std::vector<uint8_t> marshalled;
    bool readable = true;
    if (*task_ptr != 0) {
      std::array<uint8_t, storage::kTaskSize> raw;
      std::memcpy(raw.data(), Host(*task_ptr), raw.size());
      task = storage::DecodeTask(raw);
      if (task->marshalled_ptr != 0) {
        if (task->marshalled_size > storage::kMaxMarshalled ||
            (task->marshalled_size != 0 && !Readable(task->marshalled_ptr, task->marshalled_size))) {
          readable = false;
          why = "marshalled request not readable or above the bound";
        } else if (task->marshalled_size != 0) {
          marshalled.assign(Host(task->marshalled_ptr), Host(task->marshalled_ptr) + task->marshalled_size);
        }
      }
    }
    req = storage::DecodeEnum(marshalled);
    if (readable && task && task->results_ptr != 0 && task->results_size != 0 &&
        !Mapped(task->results_ptr, task->results_size, rex::memory::PageAccess::kReadWrite)) {
      readable = false;
      why = "results not writable";
    }
    if (readable) {
      const storage::EnumReply reply = storage::Enumerate(task, marshalled);
      code = reply.code;
      if (code == storage::kSuccess) std::memcpy(Host(task->results_ptr), reply.bytes.data(), reply.bytes.size());
    }
  }
  rp::LogLine(fmt::format("stand-in storage_enum: path={} start={} max={} results={:#x} at=@{} -> {:#x}{}",
                          req ? storage::Ascii(req->path) : "-", req ? req->starting_index : 0,
                          req ? req->max_results : 0, task ? task->results_size : 0,
                          Hex8(task ? task->results_ptr : 0), code, why.empty() ? "" : " (" + why + ")"));
  return code;
}

// ---- Task 7 round 3b: the session answers (rp_session.h) ----

// Diagnostics: "diag thread <what> <verb> on 0x<this thread> frame_step=0x<the frame step's thread>", once per run per
// flag (ruling R66's trigger: an answered request started off the frame-step thread would show a number other than
// frame_step on its "started" line).
void ThreadLine(std::atomic<bool>& once, std::string_view what, std::string_view verb) {
  if (!g_diag.load(std::memory_order_relaxed) || once.exchange(true)) return;
  rp::LogLine(fmt::format("diag thread {} {} on {:#x} frame_step={:#x}", what, verb, ThreadNumber(),
                          g_frame_thread.load(std::memory_order_relaxed)));
}

// A 64-bit random value (the reference draws ids and nonces from std::random_device, fork: src/xenia/kernel/xnet.h
// :1681-1686, xsession.cc:181-183); a random_device that throws falls back to a generator seeded from the clock.
uint64_t Random64() {
  try {
    std::random_device rd;
    return uint64_t(rd()) << 32 ^ uint64_t(rd());
  } catch (...) {
    static std::atomic<uint64_t> n{0};
    std::mt19937_64 g(uint64_t(std::chrono::steady_clock::now().time_since_epoch().count()) ^ n.fetch_add(1));
    return g();
  }
}

// The user this copy has signed in (user 0, Xuid(index)): a request for another user is not remembered.
bool OwnUser(uint32_t user_index, uint64_t xuid) {
  return xuid != 0 ? xuid == Xuid(St().index) : user_index == 0;
}

// XUserSetContext (built-in answer session_context). The request's 0x18 bytes are read through a check; the value is
// remembered (under State::mu) for the session record and the answer is X_E_SUCCESS, the SDK's own result
// (sdk-rp xgi_app.cpp:38-50). One line, the same text for the same request (it folds):
//   stand-in session_context: user=0x<n> id=0x<id> value=0x<v>[ (not kept: <why>)] -> 0x<code>[ (<why>)]
uint32_t SessionContext(uint32_t buffer) {
  State& s = St();
  session::ContextRequest r;
  uint32_t code = session::kInvalidArg;
  std::string why, kept;
  if (buffer == 0 || !Readable(buffer, session::kContextRequestSize)) {
    why = "request @" + Hex8(buffer) + " not readable";
  } else {
    r = session::DecodeContext(std::span<const uint8_t, session::kContextRequestSize>(Host(buffer),
                                                                                    session::kContextRequestSize));
    if (OwnUser(r.user_index, r.xuid)) {
      std::lock_guard<std::mutex> lock(s.mu);
      s.settings.contexts[r.id] = r.value;
    } else {
      kept = " (not kept: another user)";
    }
    code = session::kSuccess;
  }
  rp::LogLine(fmt::format("stand-in session_context: user={:#x} id={:#x} value={:#x}{} -> {:#x}{}", r.user_index, r.id,
                          r.value, kept, code, why.empty() ? "" : " (" + why + ")"));
  return code;
}

// XUserSetProperty (built-in answer session_property). The request's 0x20 bytes and then the value's 4 or 8 bytes
// (rp_session.h ValueSize) are read through checks; the value is remembered as for a context. A property whose value
// is not kept (a binary or wide-string type, unreadable bytes, another user) is still answered X_E_SUCCESS. One line:
//   stand-in session_property: user=0x<n> id=0x<id> size=<n> value=<hex|-> [(not kept: <why>) ]-> 0x<code>[ (<why>)]
uint32_t SessionProperty(uint32_t buffer) {
  State& s = St();
  session::PropertyRequest r;
  uint32_t code = session::kInvalidArg;
  std::string why, value = "-", kept;
  if (buffer == 0 || !Readable(buffer, session::kPropertyRequestSize)) {
    why = "request @" + Hex8(buffer) + " not readable";
  } else {
    r = session::DecodeProperty(std::span<const uint8_t, session::kPropertyRequestSize>(Host(buffer),
                                                                                      session::kPropertyRequestSize));
    const std::optional<uint32_t> n = session::ValueSize(r.id, r.size);
    if (!n) {
      kept = " (not kept: a binary or wide-string type)";
    } else if (r.data_ptr == 0 || !Readable(r.data_ptr, *n)) {
      kept = " (not kept: value @" + Hex8(r.data_ptr) + " not readable)";
    } else if (!OwnUser(r.user_index, r.xuid)) {
      kept = " (not kept: another user)";
    } else {
      std::vector<uint8_t> bytes(Host(r.data_ptr), Host(r.data_ptr) + *n);
      value.clear();
      for (uint8_t b : bytes) value += fmt::format("{:02X}", b);
      std::lock_guard<std::mutex> lock(s.mu);
      s.settings.properties[r.id] = std::move(bytes);
    }
    code = session::kSuccess;
  }
  rp::LogLine(fmt::format("stand-in session_property: user={:#x} id={:#x} size={} value={}{} -> {:#x}{}", r.user_index,
                          r.id, r.size, value, kept, code, why.empty() ? "" : " (" + why + ")"));
  return code;
}

// XSessionCreate (built-in answer session_create). The request's 0x1C bytes are read through a check. With the host
// bit (rp_session.h Hosts): the 8-byte nonce and the 60-byte session info are written only when both targets are
// writable guest memory (else X_E_INVALIDARG, nothing written), and the session is put into the store (I2: only the
// hosting copy writes sessions/<id>.txt) through the Putter: the answer never depends on the put (ruling R94; the
// reference too ignores its server's answer, fork: src/xenia/kernel/xsession.cc:222-223), and a failed put is put again
// by a later frame step (OnFrame). Without the host bit: X_E_SUCCESS,
// nothing written, nothing put (the game copied the result's info in itself, reading B6). The store is called with no
// stand-in lock held (R92). One line:
//   stand-in session_create: flags=0x<f> public=<n> private=<n> user=0x<n> host id=<16 hex> nonce=<16 hex> copy=<k>
//     contexts=<n> properties=<n> put=<ok|failed: <reason>> -> 0x<code>
//   stand-in session_create: flags=0x<f> public=<n> private=<n> user=0x<n> join: nothing written, nothing put -> 0x0
//   stand-in session_create: flags=.. public=.. private=.. user=.. -> 0x80070057 (<why>)
uint32_t SessionCreate(uint32_t buffer) {
  State& s = St();
  ThreadLine(g_create_answered, "session_create", "answered");
  session::CreateRequest c;
  uint32_t code = session::kInvalidArg;
  std::string why, detail;
  try {
    if (buffer == 0 || !Readable(buffer, session::kCreateRequestSize)) {
      why = "request @" + Hex8(buffer) + " not readable";
    } else {
      c = session::DecodeCreate(std::span<const uint8_t, session::kCreateRequestSize>(Host(buffer),
                                                                                    session::kCreateRequestSize));
      if (!session::Hosts(c.flags)) {
        code = session::kSuccess;
        detail = " join: nothing written, nothing put";
      } else if (!Mapped(c.info_ptr, session::kInfoSize, rex::memory::PageAccess::kReadWrite) ||
                 !Mapped(c.nonce_ptr, 8, rex::memory::PageAccess::kReadWrite)) {
        why = "info @" + Hex8(c.info_ptr) + " or nonce @" + Hex8(c.nonce_ptr) + " not writable";
      } else {
        session::Settings settings;
        {
          std::lock_guard<std::mutex> lock(s.mu);
          settings = s.settings;
        }
        // R94: the answer (code, nonce, info) never depends on the put; a failed put waits in the Putter and the
        // frame step puts it again (OnFrame)
        const session::HostCreateAnswer a =
            session::AnswerHostCreate(s.index, c, Random64(), Random64(), settings, *s.putter);
        std::memcpy(Host(c.nonce_ptr), a.nonce_bytes.data(), a.nonce_bytes.size());
        std::memcpy(Host(c.info_ptr), a.info.data(), a.info.size());
        {
          std::lock_guard<std::mutex> lock(s.mu);
          s.hosted = a.id;
        }
        code = a.code;
        detail = fmt::format(" host id={} nonce={} copy={} contexts={} properties={} put={}", session::IdText(a.id),
                             session::IdText(a.nonce), s.index, settings.contexts.size(), settings.properties.size(),
                             a.put.ok ? std::string("ok") : "failed: " + a.put.reason + " (tried again later)");
      }
    }
  } catch (...) {  // an allocation failure never leaves through the hook (R52 m2)
    code = session::kFail;
    why = "internal error";
  }
  rp::LogLine(fmt::format("stand-in session_create: flags={:#x} public={} private={} user={:#x}{} -> {:#x}{}", c.flags,
                          c.public_slots, c.private_slots, c.user_index, detail, code,
                          why.empty() ? "" : " (" + why + ")"));
  return code;
}

// XSessionSearch (built-in answer session_search). The request's 0x20 bytes are read through a check; the game's
// whole result buffer [results_ptr, results_ptr + results_size) must be writable guest memory before the store is
// read. The store's sessions (FindSessions with no filter: the game filters itself) are read back (rp_session.h
// FromRecord; an unreadable record is left out and named), the reply is built as the result only (BuildSearch: not the
// copy's own session, at most the count asked, only what fits), then the game's whole buffer is zeroed in place and the
// reply copied to its start (R52 m1, m2). An empty store is 0 results ("No games found" in the game; it searches again
// when the player does): the search does not expect a record, so it does not wait for one. One line, the same text
// for the same request and store (it folds):
//   stand-in session_search: results=<n> [<ids>] found=<n> own=<n> unreadable=<n>[ (<id>: <why>)] over=<n> no_room=<n>
//     max=<n> size=0x<size> at=@<8 hex> -> 0x<code>[ (<why>)]
uint32_t SessionSearch(uint32_t buffer) {
  State& s = St();
  ThreadLine(g_search_answered, "session_search", "answered");
  session::SearchRequest r;
  session::SearchReply reply;
  uint32_t code = session::kInvalidArg;
  size_t found = 0, unreadable = 0;
  std::string why, first_unreadable, ids;
  try {
    if (buffer == 0 || !Readable(buffer, session::kSearchRequestSize)) {
      why = "request @" + Hex8(buffer) + " not readable";
    } else {
      r = session::DecodeSearch(std::span<const uint8_t, session::kSearchRequestSize>(Host(buffer),
                                                                                    session::kSearchRequestSize));
      if (r.results_ptr == 0 || r.results_size < session::kHeaderSize ||
          !Mapped(r.results_ptr, r.results_size, rex::memory::PageAccess::kReadWrite)) {
        why = "result buffer not writable";
      } else {
        const std::vector<meet::Entry> entries = s.store ? s.store->FindSessions({}) : std::vector<meet::Entry>{};
        found = entries.size();
        std::vector<session::Session> sessions;
        for (const meet::Entry& e : entries) {
          std::string w;
          if (std::optional<session::Session> one = session::FromRecord(e.id, e.record, w)) {
            sessions.push_back(std::move(*one));
          } else {
            if (unreadable++ == 0) first_unreadable = " (" + session::IdText(e.id) + ": " + w + ")";
          }
        }
        reply = session::BuildSearch(r, sessions, s.index);
        code = reply.code;
        if (code == session::kSuccess) {
          std::memset(Host(r.results_ptr), 0, r.results_size);
          std::memcpy(Host(r.results_ptr), reply.bytes.data(), reply.bytes.size());  // <= results_size bytes
        } else {
          why = "refused by the reply's checks";
        }
        for (uint64_t id : reply.ids) ids += (ids.empty() ? "" : ",") + session::IdText(id);
      }
    }
  } catch (...) {  // an allocation failure never leaves through the hook (R52 m2); nothing was written to the game
    code = session::kFail;
    why = "internal error";
  }
  rp::LogLine(fmt::format("stand-in session_search: results={} [{}] found={} own={} unreadable={}{} over={} no_room={} "
                          "max={} size={:#x} at=@{} -> {:#x}{}",
                          reply.ids.size(), ids, found, reply.own, unreadable, first_unreadable, reply.over_count,
                          reply.no_room, r.num_results, r.results_size, Hex8(r.results_ptr), code,
                          why.empty() ? "" : " (" + why + ")"));
  return code;
}

std::optional<uint32_t> XmsgHook(uint32_t app, uint32_t message, uint32_t buffer, uint32_t) {
  State& s = St();
  if (app == session::kApp) {  // Task 7 round 3b
    if (message == session::kSetContext && !s.answers.Skipped("session_context")) return SessionContext(buffer);
    if (message == session::kSetProperty && !s.answers.Skipped("session_property")) return SessionProperty(buffer);
    if (message == session::kCreate && !s.answers.Skipped("session_create")) return SessionCreate(buffer);
    if (message == session::kSearch && !s.answers.Skipped("session_search")) return SessionSearch(buffer);
  }
  if (app == stats::kApp && message == stats::kMessage) {
    if (const std::optional<stats::Shape> shape =
            stats::ShapeFor(s.answers.Skipped("stats_read"), s.answers.Skipped("stats_rows"))) {
      return StatsRead(buffer, *shape);
    }
  }
  if (app == storage::kApp && message == storage::kBuildPath && !s.answers.Skipped("storage_path")) {
    return StoragePath(buffer);
  }
  if (app == storage::kApp && message == storage::kEnumerate && !s.answers.Skipped("storage_enum")) {
    return StorageEnum(buffer);
  }
  if (const auto it = s.answers.xmsg.find({app, message}); it != s.answers.xmsg.end()) return it->second;
  return std::nullopt;
}

// ---- round 4: answered asynchronous messages completed later (rp_async.h) ----

void FreeCopy(uint32_t copy) {
  auto* ks = rex::system::kernel_state();
  if (copy != 0 && ks) ks->memory()->SystemHeapFree(copy);
}

// Diagnostics: the state the stats reader's machine is in, for a completion line: " stats_state=.. mgr+16=..
// storage=.." ("?" for a word that fails the check). Built only under DOA4_RP_DIAG=1.
std::string MachineDetail() {
  if (!g_diag.load(std::memory_order_relaxed)) return {};
  auto hex = [](std::optional<uint32_t> v) { return v ? fmt::format("{:#x}", *v) : std::string("?"); };
  std::string why;
  const std::optional<uint32_t> obj = Read32(kStorageObjSlot);
  const std::optional<uint32_t> storage = obj && *obj ? Read32(*obj) : std::nullopt;
  return fmt::format(" stats_state={} mgr+16={} storage={}", hex(Read32(kStatsBlock)), hex(ManagerWord(16, why)),
                     hex(storage));
}

// Round 3a (review F4, test gap b): the bytes of the request each built-in application message answer reads from its
// buffer (stats_read the 0x1C request, storage_path the 0x28 request, storage_enum the task pointer, its first word);
// 0 for a result-only answer of the answers file, which reads nothing. The deferred route copies no shorter request
// (rp_async.h CopySize), so no answer reads past its copy. The assertions tie XmsgHook's own constants to kBuiltIns'
// app and message fields, so a drift in either is a compile error.
constexpr uint32_t RequestBytes(uint32_t app, uint32_t message) {
  if (app == stats::kApp && message == stats::kMessage) return stats::kRequestSize;
  if (app == storage::kApp && message == storage::kBuildPath) return storage::kBuildRequestSize;
  if (app == storage::kApp && message == storage::kEnumerate) return 4;
  // Task 7 round 3b (round 3a's F4: every newly answered message adds its request size)
  if (app == session::kApp && message == session::kSetContext) return session::kContextRequestSize;
  if (app == session::kApp && message == session::kSetProperty) return session::kPropertyRequestSize;
  if (app == session::kApp && message == session::kCreate) return session::kCreateRequestSize;
  if (app == session::kApp && message == session::kSearch) return session::kSearchRequestSize;
  return 0;
}
// True when kBuiltIns holds the answer `name` and it answers app:message.
constexpr bool BuiltInAnswers(std::string_view name, uint32_t app, uint32_t message) {
  for (const BuiltIn& b : kBuiltIns) {
    if (b.name == name) return b.app == app && b.message == message;
  }
  return false;
}
static_assert(BuiltInAnswers("stats_read", stats::kApp, stats::kMessage));
static_assert(BuiltInAnswers("storage_path", storage::kApp, storage::kBuildPath));
static_assert(BuiltInAnswers("storage_enum", storage::kApp, storage::kEnumerate));
static_assert(BuiltInAnswers("session_context", session::kApp, session::kSetContext));
static_assert(BuiltInAnswers("session_property", session::kApp, session::kSetProperty));
static_assert(BuiltInAnswers("session_create", session::kApp, session::kCreate));
static_assert(BuiltInAnswers("session_search", session::kApp, session::kSearch));
static_assert(RequestBytes(0xFB, 0x000B0021) == 0x1C && RequestBytes(0xFC, 0x00058035) == 0x28 &&
                  RequestBytes(0xFC, 0x0005000A) == 4 && RequestBytes(0xFB, 0x000B0022) == 0 &&
                  RequestBytes(0xFB, 0x000B0006) == 0x18 && RequestBytes(0xFB, 0x000B0007) == 0x20 &&
                  RequestBytes(0xFB, 0x000B0010) == 0x1C && RequestBytes(0xFB, 0x000B0016) == 0x20 &&
                  RequestBytes(0xFB, 0x000B0012) == 0,
              "the request sizes of rp_async.h CopySize's need (XGI structures: fork src/xenia/kernel/xam/apps/"
              "xgi_app.cc:69-85, src/xenia/kernel/xnet.h:1492-1503 and :1580-1589)");
static_assert(session::kSearchRequestSize <= async::kMaxCopy && session::kCreateRequestSize <= async::kMaxCopy);
static_assert([] {
  int answered = 0;  // every built-in answer of an application message has its request size here
  for (const BuiltIn& b : kBuiltIns) {
    if (b.app == 0 && b.message == 0) continue;
    if (RequestBytes(b.app, b.message) == 0) return false;
    ++answered;
  }
  return answered == 7;
}());

// Round 3a (review F3): the pending mark the SDK makes before it asks xmsg_later (result 997, the event reset), made
// again with the request taken under the overlapped lock. A completion of an older request on the same overlapped
// that landed between the SDK's mark and the take (another thread finishing it) is then overwritten before the start
// call returns, so the newer request is never seen completed with the older one's result. The SDK set the context
// (the calling thread) and nothing since writes it.
void MarkPending(uint32_t overlapped) {
  auto* ks = rex::system::kernel_state();
  if (!ks || !Mapped(overlapped, kOverlappedSize, rex::memory::PageAccess::kReadWrite)) return;
  uint8_t* p = Host(overlapped);
  rex::system::XOverlappedSetResult(p, async::kPending);
  if (const uint32_t event = rex::system::XOverlappedGetEvent(p)) {
    if (auto ev = ks->object_table()->LookupObject<rex::system::XEvent>(event)) ev->Reset();
  }
}

// xmsg_later: XMsgStartIORequest(Ex) with an overlapped, on the calling guest thread. The SDK has marked the
// overlapped pending before it asks (round 3a, review F2: sdk-rp xam_msg.cpp), so the frame step can complete the
// request at any moment after the take. A message the stand-in answers (rp_answers.h AnswersMessage) is taken: its
// buffer copied (rp_async.h CopySize with the answer's RequestBytes, checked readable), the request queued and the
// overlapped marked pending again under the overlapped lock; 997 (pending), or X_E_FAIL when the queue is full (the SDK
// then completes it at once). Any other message: no value, the SDK's own path.
//   stand-in async refused: <app>:<message> @<overlapped> <n> pending -> 0x80004005
//   stand-in async: <app>:<message> @<overlapped> started again while pending; the earlier <app>:<message> is dropped
//   stand-in async: <app>:<message> @<overlapped> started again while its answer runs; the earlier <app>:<message> is
//     not completed
//   stand-in async: <app>:<message> @<overlapped> length 0x<n> is shorter than the request (0x<need>): no copy, the
//     answer refuses it
std::optional<uint32_t> LaterHook(uint32_t app, uint32_t message, uint32_t overlapped, uint32_t buffer,
                                  uint32_t length) {
  State& s = St();
  if (!AnswersMessage(s.answers, app, message)) return std::nullopt;
  // Task 7 round 3b (R88 (1)): the thread that starts each newly answered asynchronous message, once per run (--diag)
  if (app == session::kApp && message == session::kCreate) ThreadLine(g_create_started, "FB:000B0010", "started");
  if (app == session::kApp && message == session::kSearch) ThreadLine(g_search_started, "FB:000B0016", "started");
  async::Request r;
  r.overlapped = overlapped;
  r.app = app;
  r.message = message;
  r.buffer = buffer;
  r.length = length;
  r.call_frame = doa4::intro_skip::Frames();
  r.delay = s.timing.delay;
  const uint32_t need = RequestBytes(app, message);
  if (const std::optional<uint32_t> n = async::CopySize(buffer, length, need); n && Readable(buffer, *n)) {
    auto* ks = rex::system::kernel_state();
    const uint32_t copy = ks ? ks->memory()->SystemHeapAlloc(*n) : 0;
    if (copy != 0) {
      std::memcpy(Host(copy), Host(buffer), *n);
      r.copy = copy;
    }
  } else if (buffer != 0 && length != 0 && length < need) {
    rp::LogLine(fmt::format("stand-in async: {:X}:{:08X} @{} length {:#x} is shorter than the request ({:#x}): no copy, "
                            "the answer refuses it",
                            app, message, Hex8(overlapped), length, need));
  }
  std::optional<async::Request> dropped;
  async::Added added;
  size_t size;
  {
    std::lock_guard<std::mutex> olock(s.overlapped_mu);
    {
      std::lock_guard<std::mutex> lock(s.mu);
      added = s.pending.Add(r, &dropped);
      size = s.pending.Size();
    }
    if (added != async::Added::kRefused) MarkPending(overlapped);
  }
  if (added == async::Added::kRefused) {
    FreeCopy(r.copy);
    rp::LogLine(fmt::format("stand-in async refused: {:X}:{:08X} @{} {} pending -> {:#x}", app, message,
                            Hex8(overlapped), size, async::kRefused));
    return async::kRefused;
  }
  if (added == async::Added::kReplaced && dropped) {
    FreeCopy(dropped->copy);
    rp::LogLine(fmt::format("stand-in async: {:X}:{:08X} @{} started again while pending; the earlier {:X}:{:08X} is "
                            "dropped",
                            app, message, Hex8(overlapped), dropped->app, dropped->message));
  }
  if (added == async::Added::kSuperseded) {  // its copy stays with the frame step, which frees it
    rp::LogLine(fmt::format("stand-in async: {:X}:{:08X} @{} started again while its answer runs; the earlier request "
                            "is not completed",
                            app, message, Hex8(overlapped)));
  }
  return async::kPending;
}

// One taken request, on the frame step's thread: the answer runs on the copy with no lock held (its checks and writes
// as on the inline route); then, under the overlapped lock, the queue says what to do (rp_async.h Finish): complete
// the overlapped with rp_async.h CompletionFor, complete it as cancelled (a cancel came while the answer ran), or
// nothing (a newer request on the overlapped took its place). An overlapped that is no longer writable guest memory is
// not completed (logged). One line, the same text for the same request and timing (so a repeated request folds):
//   stand-in async done: <app>:<message> @<overlapped> +<frames since the call> frames -> 0x<code>[ (<why>)][ <diag>]
void Complete(const async::Request& r, uint32_t frame) {
  State& s = St();
  uint32_t code = XmsgHook(r.app, r.message, r.copy, r.length).value_or(async::kRefused);
  std::string why;
  {
    std::lock_guard<std::mutex> olock(s.overlapped_mu);
    async::Finished finished;
    {
      std::lock_guard<std::mutex> lock(s.mu);
      finished = s.pending.Finish(r);
    }
    if (finished == async::Finished::kSuperseded) {
      why = " (a newer request on the overlapped took its place: not completed)";
    } else {
      const async::Completion c =
          finished == async::Finished::kCancelled ? async::CancelledCompletion() : async::CompletionFor(code);
      if (finished == async::Finished::kCancelled) {
        why = fmt::format(" (cancelled while its answer ran: completed as cancelled, the answer gave {:#x})", code);
        code = c.result;
      }
      auto* ks = rex::system::kernel_state();
      if (!ks || !Mapped(r.overlapped, kOverlappedSize, rex::memory::PageAccess::kReadWrite)) {
        why += " (overlapped not writable: not completed)";
      } else {
        ks->CompleteOverlappedEx(r.overlapped, c.result, c.extended, c.length);
      }
    }
  }
  FreeCopy(r.copy);
  rp::LogLine(fmt::format("stand-in async done: {:X}:{:08X} @{} +{} frames -> {:#x}{}{}", r.app, r.message,
                          Hex8(r.overlapped), frame - r.call_frame, code, why, MachineDetail()));
}

// xmsg_cancel: XMsgCancelIORequest, on the cancelling guest thread. A request pending here is removed and completed now
// as cancelled (rp_async.h); one whose answer is running on the frame step is marked, and the frame step completes it
// as cancelled (Complete), once; either way true (the export returns 0 at once and waits on nothing: the reference's
// wait for a running request, kernel_state.cc:1358-1366, is not made). Anything else: false, the SDK's own path.
//   stand-in async cancelled: <app>:<message> @<overlapped> +<frames> frames -> 0x4c7[ (<why>)]
//   stand-in async cancelled: @<overlapped> while its answer runs: the frame step completes it as cancelled
bool CancelHook(uint32_t overlapped) {
  State& s = St();
  std::optional<async::Request> r;
  async::Cancelled cancelled;
  const async::Completion c = async::CancelledCompletion();
  std::string why;
  {
    std::lock_guard<std::mutex> olock(s.overlapped_mu);
    {
      std::lock_guard<std::mutex> lock(s.mu);
      cancelled = s.pending.Cancel(overlapped, &r);
    }
    if (cancelled == async::Cancelled::kRemoved && r) {
      auto* ks = rex::system::kernel_state();
      if (!ks || !Mapped(overlapped, kOverlappedSize, rex::memory::PageAccess::kReadWrite)) {
        why = " (overlapped not writable: not completed)";
      } else {
        ks->CompleteOverlappedEx(overlapped, c.result, c.extended, c.length);
      }
    }
  }
  if (cancelled == async::Cancelled::kNone) return false;
  if (cancelled == async::Cancelled::kRunning) {
    rp::LogLine(fmt::format("stand-in async cancelled: @{} while its answer runs: the frame step completes it as "
                            "cancelled",
                            Hex8(overlapped)));
    return true;
  }
  if (!r) return true;
  FreeCopy(r->copy);
  rp::LogLine(fmt::format("stand-in async cancelled: {:X}:{:08X} @{} +{} frames -> {:#x}{}", r->app, r->message,
                          Hex8(overlapped), doa4::intro_skip::Frames() - r->call_frame, c.result, why));
  return true;
}

// The socket mapping (built-in answer socket, never skipped): rp_rules.h AnswerAddress decides; the bind's host port
// is kept for the socket line (AfterHook).
xam::LiveAddress AddressHook(xam::LiveRoute route, xam::LiveEndpoint e) {
  const AddressAnswer a = AnswerAddress(int(route), Endpoint{e.address, e.port}, St().index);
  if (route == xam::LiveRoute::kBind && a.kind == AddressKind::kUse) t_bound_port = a.endpoint.port;
  return xam::LiveAddress{xam::LiveAddressKind(int(a.kind)), xam::LiveEndpoint{a.endpoint.address, a.endpoint.port}};
}

std::string AfterHook(std::string_view name, std::span<const uint32_t> args, uint32_t result, uint32_t lr) {
  if (g_on.load(std::memory_order_relaxed) && name == "NetDll_bind") {
    const int port = t_bound_port;
    t_bound_port = -1;
    const int index = St().index;
    if (result == 0 && port == kHostPortBase + index) {
      REXLOG_INFO("[doa4][RP] socket: copy {} guest 10.99.0.{}:{} host 127.0.0.1:{}", index, index, kGuestPort, port);
    }
  }
  // (mask, ...) -> a listener handle, 0 on failure: the Live connection notification waits for a Live listener
  if (g_on.load(std::memory_order_relaxed) && name == "XamNotifyCreateListener" && result != 0 && !args.empty() &&
      (args[0] & kNotifyLiveBit) != 0) {
    St().live_listener.store(true, std::memory_order_release);
  }
  if (!g_diag.load(std::memory_order_relaxed)) return {};
  if (name == "XNotifyGetNext") {
    // (handle, match_id, id_ptr, param_ptr): a notification taken
    if (result == 0 || args.size() < 4) return {};
    const std::optional<uint32_t> id = Read32(args[2]);
    const std::optional<uint32_t> param = args[3] ? Read32(args[3]) : std::nullopt;
    return fmt::format("id={} param={}", id ? fmt::format("{:#x}", *id) : "?",
                       param ? fmt::format("{:#x}", *param) : "?");
  }
  if (name.starts_with("XamShow") || name == "XamUserCheckPrivilege") return "lr=" + Hex8(lr);
  return {};
}

// ---- diagnostics at the game's own functions ----

void AtScreenUpdate(uint32_t r3, uint32_t r4, uint32_t lr) {
  std::vector<std::string> out;
  out.push_back(fmt::format("diag enter sub_824A69A8 r3=@{} r4=@{} lr={}", Hex8(r3), Hex8(r4), Hex8(lr)));
  {
    State& s = St();
    std::lock_guard<std::mutex> lock(s.mu);
    SampleFixed(s.s_ui_word, kUiWord, out);
    std::string why;
    const std::optional<uint32_t> m16 = ManagerWord(16, why);
    Sample(s.s_mgr16, m16, why, out);
    const std::string object = " r3=@" + Hex8(r3);
    if (s.s_obj40.seen && s.s_obj40.object != r3) s.s_obj40.seen = false;  // another object: a first sample again
    s.s_obj40.object = r3;
    const std::optional<uint32_t> b = Read8(r3 + 40);
    Sample(s.s_obj40, b, "r3+40 not readable", out, object);
  }
  Emit(out);
}

void AtEntry(const char* function, uint32_t r3, uint32_t r4, uint32_t lr) {
  rp::LogLine(fmt::format("diag enter {} r3=@{} r4=@{} lr={}", function, Hex8(r3), Hex8(r4), Hex8(lr)));
}

// Round 4 (ruling R54 b): the thread that runs the stats reader sub_8243FBD0, sampled at each of its entries, beside the
// frame step's thread (OnFrame): "diag watch FBD0.thread = 0x<n> (first sample) frame_step=0x<m>", again on a change.
void AtStatsMachine() {
  std::vector<std::string> out;
  {
    State& s = St();
    std::lock_guard<std::mutex> lock(s.mu);
    Sample(s.fbd0_thread, ThreadNumber(), {}, out,
           fmt::format(" frame_step={:#x}", g_frame_thread.load(std::memory_order_relaxed)));
  }
  Emit(out);
}

// Round 4 (ruling R54 d): loc_8244099C's second route to state 7 as four bits: 1 mgr+16 is 10, 2 the flush flag at
// kStatsBlock + 3948 is non-zero, 4 the manager's word +100 is non-zero, 8 its word +92 is 0. 0xF: the route is open.
std::optional<uint32_t> Route7(std::string& why) {
  const std::optional<uint32_t> m16 = ManagerWord(16, why), m100 = ManagerWord(100, why), m92 = ManagerWord(92, why);
  const std::optional<uint32_t> flag = Read32(kFlushFlag);
  if (!m16 || !m100 || !m92 || !flag) {
    if (why.empty()) why = "flush flag " + Hex8(kFlushFlag) + " not readable";
    return std::nullopt;
  }
  return uint32_t(*m16 == 10) | uint32_t(*flag != 0) << 1 | uint32_t(*m100 != 0) << 2 | uint32_t(*m92 == 0) << 3;
}

}  // namespace

void Install(const Switch& sw) {
  State& s = St();
  xam::LiveHooks& h = xam::live_hooks();
  const InstallMode mode =
      sw.mode == Mode::kOn ? InstallMode::kOn : sw.mode == Mode::kLog ? InstallMode::kLog : InstallMode::kOff;
  // review m5: the built-in message answers are read from kBuiltIns (rp_answers.h AnyMessageAnswer)
  const async::Timing timing = async::TimingFor(sw.answers.Skipped("async_later"), sw.answers.Skipped("async_short"));
  const Members m =
      MembersFor(mode, sw.diag, sw.answers.xmsg, AnyMessageAnswer(sw.answers), timing.later);
  if (sw.diag) {
    g_diag.store(true, std::memory_order_release);
    REXLOG_INFO("[doa4][RP] diagnostics on");
  }
  if (mode == InstallMode::kOn) {
    std::lock_guard<std::mutex> lock(s.mu);
    s.index = sw.index;
    s.name = sw.name;
    s.answers = sw.answers;
    s.order = OrderOf(sw.answers.Skipped("signin"), sw.answers.Skipped("signin_boot"),
                      sw.answers.Skipped("signin_ui"));
    s.live = LiveConnection(s.order, sw.answers.Skipped("live_connection"));
    s.timing = timing;
    // Task 7 round 3b: the one meeting store of this process, on DOA4_RP_DIR (rp_switch.cpp checked that it is an
    // existing folder this process can write in; the same UTF-8 conversion). Under `on` only: never under unset or
    // `log`. The constructor does no file I/O.
    try {
      s.store = new meet::Store(std::filesystem::path(std::u8string(sw.dir.begin(), sw.dir.end())), sw.stats_empty,
                                [](std::string_view line) { rp::LogLine("stand-in meet: " + std::string(line)); });
    } catch (...) {
      s.store = nullptr;  // every store answer then logs "no store"
    }
    s.putter = new session::Putter([](uint64_t id, const meet::Record& record) {
      meet::Store* store = St().store;
      return store ? store->PutSession(id, record) : meet::Status{false, "no store"};
    });
    g_on.store(true, std::memory_order_release);
  }
  // The members MembersFor names (rp_rules.h), each with its hook.
  if (m.signin_state) h.signin_state = SigninState;
  if (m.xuid) h.xuid = XuidHook;
  if (m.name) h.name = NameHook;
  if (m.privilege) h.privilege = PrivilegeHook;
  if (m.net) h.net = NetHook;
  if (m.ui) h.ui = UiHook;
  if (m.xmsg) h.xmsg = XmsgHook;
  if (m.address) h.address = AddressHook;
  if (m.after) h.after = AfterHook;  // the socket line and the Live listener (on), the diagnostics' details (diag)
  if (m.later) {  // round 4: answered asynchronous messages completed by the frame step (rp_async.h)
    h.xmsg_later = LaterHook;
    h.xmsg_cancel = CancelHook;
  }
  if (mode != InstallMode::kOn) return;
  RegisterGap();  // rp_gap.cpp: the 18 functions of rp_gap_list.h, under `on` only
  std::string given;
  for (const BuiltIn& b : kBuiltIns) {
    if (sw.answers.Skipped(b.name)) continue;
    if (!given.empty()) given += ' ';
    given += b.name;
  }
  REXLOG_INFO("[doa4][RP] stand-in: {}", given);
  REXLOG_INFO("[doa4][RP] meet: {}", s.store ? "store opened on DOA4_RP_DIR" : "no store (it could not be opened)");
  REXLOG_INFO("[doa4][RP] sign-in order: {}", s.order == SigninOrder::kBoot   ? "boot"
                                              : s.order == SigninOrder::kLate ? "late"
                                                                              : "never");
  if (!sw.answers_file.empty()) {
    const auto [skip, result] = sw.answers.Counts();
    REXLOG_INFO("[doa4][RP] answers: {} skip, {} result", skip, result);
  }
  if (m.later) {
    REXLOG_INFO("[doa4][RP] async: answered requests completed {} frames after the call", timing.delay);
  } else {
    REXLOG_INFO("[doa4][RP] async: answered requests completed inside the call");
  }
}

void OnFrame(uint8_t*) {
  State& s = St();
  std::vector<Notification> due;
  std::optional<Notification> live_now;
  std::vector<std::string> out;
  std::vector<async::Request> complete;
  const uint32_t frame = doa4::intro_skip::Frames();
  if (g_diag.load(std::memory_order_relaxed)) {
    g_frame_thread.store(ThreadNumber(), std::memory_order_relaxed);
    // Task 7 round 3b: the frame step's thread, once per run, to compare with the "diag thread" lines' numbers
    if (!g_frame_thread_logged.exchange(true)) {
      rp::LogLine(fmt::format("diag thread frame_step on {:#x}", ThreadNumber()));
    }
  }
  {
    std::lock_guard<std::mutex> lock(s.mu);
    if (g_on.load(std::memory_order_relaxed)) complete = s.pending.TakeDue(frame);  // round 4: empty unless taken
    if (g_on.load(std::memory_order_relaxed)) {
      due = s.schedule.Due(doa4::intro_skip::Frames());  // {0xA/1, 9/0} or empty
      if (!due.empty()) {
        if (const auto n = s.live.AtSignin()) due.insert(due.begin() + 1, *n);  // late order: right after 0xA/1
      }
      live_now = s.live.AtFrame(s.live_listener.load(std::memory_order_acquire));  // boot order
    }
    if (g_diag.load(std::memory_order_relaxed)) {
      SampleFixed(s.ui_word, kUiWord, out);
      SampleFixed(s.busy_word, kBusyWord, out);
      SampleFixed(s.screen_next, kScreenNext, out);
      SampleFixed(s.stats_state, kStatsBlock, out);
      SampleViews(s.stats_views, out);
      SampleFixed(s.mgr, kManagerPtr, out);
      std::string why16, why4380;
      const std::optional<uint32_t> m16 = s.mgr.off ? std::nullopt : ManagerWord(16, why16);
      const std::optional<uint32_t> m4380 = s.mgr.off ? std::nullopt : ManagerWord(4336 + 44, why4380);
      if (!s.mgr.off) {
        Sample(s.mgr16, m16, why16, out);
        Sample(s.mgr4380, m4380, why4380, out);
        std::string why7;
        const std::optional<uint32_t> r7 = Route7(why7);
        Sample(s.route7, r7, why7, out);
      }
    }
  }
  Emit(out);
  // Ledger ruling R94: a hosted session's put that failed is put again here, at a later frame step than its first try
  // (before this step's completions, so a put that fails inside one of them is tried at the next step), with no lock of
  // the stand-in held. One line per try:
  //   stand-in session_create: put again id=<16 hex> try <n> -> <written|failed: <reason>>
  if (g_on.load(std::memory_order_relaxed) && s.putter) {
    if (const std::optional<session::Putter::Attempt> a = s.putter->Step(frame)) {
      rp::LogLine(fmt::format("stand-in session_create: put again id={} try {} -> {}", session::IdText(a->id),
                              a->tries, a->status.ok ? std::string("written") : "failed: " + a->status.reason));
    }
  }
  // Round 4: the requests due now, completed on this thread (the main thread, before the game's frame function), with
  // State::mu released.
  for (const async::Request& r : complete) Complete(r, frame);
  if (live_now) Broadcast({*live_now}, " (a Live listener exists)");
  if (!due.empty()) {
    // Before the 0xA/1 is queued: a state call made after the game takes it sees the flag (the queue's lock orders the
    // store before the game's dequeue; SigninState loads it with acquire).
    s.signin_delivered.store(true, std::memory_order_release);
    Broadcast(due, fmt::format(" (+{} frames)", kSigninUiDelay));
  }
}

bool DiagOn() { return g_diag.load(std::memory_order_relaxed); }
void ScreenUpdate(uint32_t r3, uint32_t r4, uint32_t lr) { AtScreenUpdate(r3, r4, lr); }
void Entry(const char* function, uint32_t r3, uint32_t r4, uint32_t lr) { AtEntry(function, r3, r4, lr); }
void StatsMachine() { AtStatsMachine(); }

}  // namespace doa4::rp::live

// ---- Hooks on the game's functions (diagnostics only; without DOA4_RP_DIAG=1 each only calls through) ----
// Each exists in the generated code as an entry the build can hook (DEFINE_REX_FUNC, listed in PPCFuncMappings):
// sub_824A69A8 recomp.15.cpp:29462 (reached only through the function table), sub_824A6218 :28383, sub_824A61A8 :28324
// (both tail-called from sub_824A69A8 and called from elsewhere); sub_8243F070 recomp.11.cpp:54387 (init.cpp
// :3001), called from sub_8243FBD0 at recomp.11.cpp:57750 (loc_824407C0: right after the stats results are taken in
// and sub_8243F738 finds no view left to read) and :57988 (round 3).

REX_HOOK_RAW(sub_824A69A8) {
  if (doa4::rp::live::DiagOn()) doa4::rp::live::ScreenUpdate(ctx.r3.u32, ctx.r4.u32, uint32_t(ctx.lr));
  __imp__sub_824A69A8(ctx, base);
}

REX_HOOK_RAW(sub_824A6218) {
  if (doa4::rp::live::DiagOn()) doa4::rp::live::Entry("sub_824A6218", ctx.r3.u32, ctx.r4.u32, uint32_t(ctx.lr));
  __imp__sub_824A6218(ctx, base);
}

REX_HOOK_RAW(sub_8243F070) {
  if (doa4::rp::live::DiagOn()) doa4::rp::live::Entry("sub_8243F070", ctx.r3.u32, ctx.r4.u32, uint32_t(ctx.lr));
  __imp__sub_8243F070(ctx, base);
}

// Round 4: sub_8243FBD0, the stats reader's state machine (recomp.11.cpp:56035, init.cpp mapping), called once a frame
// from sub_82449EA8 (recomp.12.cpp:4405): the thread it runs on (watch FBD0.thread).
REX_HOOK_RAW(sub_8243FBD0) {
  if (doa4::rp::live::DiagOn()) doa4::rp::live::StatsMachine();
  __imp__sub_8243FBD0(ctx, base);
}

REX_HOOK_RAW(sub_824A61A8) {
  if (doa4::rp::live::DiagOn()) doa4::rp::live::Entry("sub_824A61A8", ctx.r3.u32, ctx.r4.u32, uint32_t(ctx.lr));
  __imp__sub_824A61A8(ctx, base);
}
