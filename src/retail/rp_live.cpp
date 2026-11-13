// The retail online proof's stand-in for Xbox Live and its diagnostics (rp_live.h). The game build only.
//
// Hooks run on whichever guest thread made the call. One mutex (State::mu) guards the stand-in's shared state; it is
// never held across BroadcastNotification or across a log write: lines and notifications are collected under it and
// sent after it is released. The diagnostics' memory checks (Mapped: Memory::LookupHeap and
// BaseHeap::QueryRangeAccess, which take the memory's own lock) do run under it, so the lock order is State::mu, then
// the memory's lock; nothing here takes them the other way round.
#include "rp_live.h"

#include <array>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <fmt/format.h>

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/system/kernel_state.h>
#include <rex/system/xam/live_hooks.h>
#include <rex/system/xmemory.h>

#include "generated/default/dead_or_alive_4_init.h"

#include "../doa4_intro_skip.h"
#include "rp_answers.h"
#include "rp_rules.h"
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
};
State& St() {
  static State* s = new State;  // never destroyed: a guest thread may call a hook while the process exits
  return *s;
}

std::atomic<bool> g_diag{false};
std::atomic<bool> g_on{false};
thread_local int t_bound_port = -1;  // the host port this thread's last bind was mapped to (the socket line)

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
  if (!Readable(buffer, stats::kRequestSize)) {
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

std::optional<uint32_t> XmsgHook(uint32_t app, uint32_t message, uint32_t buffer, uint32_t) {
  State& s = St();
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

}  // namespace

void Install(const Switch& sw) {
  State& s = St();
  xam::LiveHooks& h = xam::live_hooks();
  const InstallMode mode =
      sw.mode == Mode::kOn ? InstallMode::kOn : sw.mode == Mode::kLog ? InstallMode::kLog : InstallMode::kOff;
  const bool builtin_xmsg = !sw.answers.Skipped("stats_read") || !sw.answers.Skipped("storage_path") ||
                           !sw.answers.Skipped("storage_enum");
  const Members m = MembersFor(mode, sw.diag, !sw.answers.xmsg.empty(), builtin_xmsg);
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
  if (mode != InstallMode::kOn) return;
  RegisterGap();  // rp_gap.cpp: 0x8299E8B0, under `on` only
  std::string given;
  for (const BuiltIn& b : kBuiltIns) {
    if (sw.answers.Skipped(b.name)) continue;
    if (!given.empty()) given += ' ';
    given += b.name;
  }
  REXLOG_INFO("[doa4][RP] stand-in: {}", given);
  REXLOG_INFO("[doa4][RP] sign-in order: {}", s.order == SigninOrder::kBoot   ? "boot"
                                              : s.order == SigninOrder::kLate ? "late"
                                                                              : "never");
  if (!sw.answers_file.empty()) {
    const auto [skip, result] = sw.answers.Counts();
    REXLOG_INFO("[doa4][RP] answers: {} skip, {} result", skip, result);
  }
}

void OnFrame(uint8_t*) {
  State& s = St();
  std::vector<Notification> due;
  std::optional<Notification> live_now;
  std::vector<std::string> out;
  {
    std::lock_guard<std::mutex> lock(s.mu);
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
      }
    }
  }
  Emit(out);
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

REX_HOOK_RAW(sub_824A61A8) {
  if (doa4::rp::live::DiagOn()) doa4::rp::live::Entry("sub_824A61A8", ctx.r3.u32, ctx.r4.u32, uint32_t(ctx.lr));
  __imp__sub_824A61A8(ctx, base);
}
