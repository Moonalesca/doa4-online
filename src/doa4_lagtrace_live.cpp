// The latency trace in the game (doa4_lagtrace.h): the call-outs, the SDK's lag marks and the CSV writer thread.
//
// The main loop (the frame hook's host thread and fiber) owns the frame being built; other threads and fibers only bump
// two atomic counters.
// A finished frame goes through an SPSC ring to the writer thread, which drains it and the SDK's present marks every
// 50 ms, joins them (Joiner) and appends the ready rows to lagtrace_<pid>.csv, flushing each pass.

#include "doa4_lagtrace.h"

#if !defined(_WIN32)
#include <rex/logging/log_category.h>

// The trace joins frames to the SDK's present marks, which only the D3D12 presenter records (Windows); the Vulkan
// presenter has none, so the trace stays off and On() stays false (no call-out below is reached).
namespace doa4::lagtrace {
bool g_on = false;
void Start(const std::filesystem::path&) {
  if (const char* v = std::getenv("DOA4_LAG_TRACE"); v && std::string(v) == "1")
    REXLOG_WARN("[doa4][LAG] lagtrace needs the D3D12 presenter's present marks; it stays off on this system");
}
void Stop() {}
void OnFrameStart(int32_t, bool, bool) {}
void OnFrameNpDone(int64_t) {}
void OnFrameFnDone() {}
void OnPad() {}
void OnSwapCall() {}
void OnSwapReturn() {}
}  // namespace doa4::lagtrace
#else

#ifndef NOMINMAX
#define NOMINMAX  // rex/pace_stats.h uses std::min / std::max
#endif
#include <windows.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#include <rex/gpu/xenos_title_control.h>
#include <rex/logging/log_category.h>
#include <rex/pace_stats.h>

#include "doa4_sdk.h"
#include "net/np_spsc.h"
#include "render/doa4_native_driver.h"
// The main loop's flow (g_main_fiber) as the calling thread's current one. The rollback exe (T13, design 6.7) runs every
// guest fiber as a flow of rb_fiber.h on the thread's one Win32 fiber (GetCurrentFiber() is then the same handle on
// every flow), so the flow tells them apart there. DOA4_ROLLBACK is the rollback target's compile definition
// (CMakeLists.txt).
#if defined(DOA4_ROLLBACK)
#include "rollback/rb_fiber.h"
#define DOA4_LAG_CURRENT_FIBER() static_cast<void*>(doa4::rb::CurrentFlow())
#else
#define DOA4_LAG_CURRENT_FIBER() GetCurrentFiber()
#endif

namespace doa4::lagtrace {

bool g_on = false;

namespace {

rex::gpu::IXenosTitleControl* XenosControl() {
  return REX_INTERFACE(rex::gpu::IXenosTitleControl);
}

int64_t g_frequency = 1;  // QPC ticks per second, set by Start
// The main loop's flow of control: the frame hook's host thread AND its Win32 fiber. The game runs a cooperative fiber
// scheduler (doa4_app_hooks.cpp FIX 3: every guest fiber is a Win32 fiber), so several guest flows share the main host
// thread; a call from another fiber of that thread is not the main loop's.
std::atomic<DWORD> g_main{0};
std::atomic<void*> g_main_fiber{nullptr};
std::atomic<uint32_t> g_other_pad{0}, g_other_swap{0};
// main thread only
Frame g_frame;
uint64_t g_frames_seen = 0;
uint32_t g_last_swap_index = 0;
bool g_warned_thread = false;

doa4::np::Spsc<Frame, 1024> g_ring;
std::atomic<uint64_t> g_ring_dropped{0};
std::FILE* g_csv = nullptr;
std::thread g_writer;
std::atomic<bool> g_stop{false};

int64_t NowUs() {
  LARGE_INTEGER c;
  QueryPerformanceCounter(&c);
  return QpcToUs(c.QuadPart, g_frequency);
}

bool OnMain() {
  return GetCurrentThreadId() == g_main.load(std::memory_order_relaxed) &&
         DOA4_LAG_CURRENT_FIBER() == g_main_fiber.load(std::memory_order_relaxed);
}
bool g_logged_pad_main = false;  // main only: the first pad read of the main loop is logged once
std::atomic<bool> g_logged_pad_other{false};  // the first pad read anywhere else, once

void WriterLoop() {
  Joiner joiner;
  std::vector<rex::pace_stats::LagPresentMark> marks(512);
  uint64_t rows = 0, joined = 0, presents = 0;
  auto pass = [&](bool flush) {
    Frame f;
    while (g_ring.Pop(&f)) joiner.AddFrame(f);
    if (auto* native = doa4::native_render::ActiveNativeDriver()) {
      for (;;) {
        const uint32_t n = native->DrainLagMarks(marks.data(), uint32_t(marks.size()));
        for (uint32_t i = 0; i < n; ++i) {
          joiner.AddPresent(PresentFromMark(marks[i], g_frequency));
        }
        presents += n;
        if (n < marks.size()) break;
      }
    } else if (auto* xenos = XenosControl()) {
      for (;;) {
        const uint32_t n = xenos->DrainLagMarks(marks.data(), uint32_t(marks.size()));
        for (uint32_t i = 0; i < n; ++i) {
          joiner.AddPresent(PresentFromMark(marks[i], g_frequency));  // doa4_lagtrace.h, host-tested
        }
        presents += n;
        if (n < marks.size()) break;
      }
    }
    std::string text;
    for (const Row& r : joiner.Take(flush)) {
      text += CsvLine(r);
      text += '\n';
      ++rows;
      joined += r.joined ? 1 : 0;
    }
    if (!text.empty()) {
      std::fwrite(text.data(), 1, text.size(), g_csv);
      std::fflush(g_csv);
    }
  };
  while (!g_stop.load(std::memory_order_acquire)) {
    pass(false);
    Sleep(50);
  }
  pass(true);
  auto* native = doa4::native_render::ActiveNativeDriver();
  auto* xenos = native ? nullptr : XenosControl();
  const uint64_t dropped = native ? native->LagMarksDropped()
                                  : (xenos ? xenos->LagMarksDropped() : 0);
  REXLOG_INFO("[doa4][LAG] lagtrace off: {} rows ({} joined to a present), {} presents, {} present marks dropped, "
              "{} frames dropped",
              rows, joined, presents, dropped, g_ring_dropped.load());
}

}  // namespace

void Start(const std::filesystem::path& default_dir) {
  const char* v = std::getenv("DOA4_LAG_TRACE");
  if (!v || std::string(v) != "1") return;
  LARGE_INTEGER freq;
  QueryPerformanceFrequency(&freq);
  g_frequency = freq.QuadPart;
  std::filesystem::path dir = default_dir;
  if (const wchar_t* d = _wgetenv(L"DOA4_LAG_DIR"); d && *d) dir = d;
  const std::filesystem::path path = dir / ("lagtrace_" + std::to_string(GetCurrentProcessId()) + ".csv");
  g_csv = doa4::sdk::OpenFile(path, "wb");
  if (!g_csv) {
    REXLOG_WARN("[doa4][LAG] lagtrace: cannot open {}; the trace stays off", path.string());
    return;
  }
  const std::string header = CsvHeader() + "\n";
  std::fwrite(header.data(), 1, header.size(), g_csv);
  std::fflush(g_csv);
  if (auto* native = doa4::native_render::ActiveNativeDriver()) {
    native->SetLagMarksEnabled(true);
  } else if (auto* xenos = XenosControl()) {
    xenos->SetLagMarksEnabled(true);
  }
  g_on = true;
  g_writer = std::thread(WriterLoop);
  REXLOG_INFO("[doa4][LAG] lagtrace on: {} (QPC frequency {} Hz)", path.string(), g_frequency);
}

void Stop() {
  if (!g_on || !g_writer.joinable()) return;
  g_stop.store(true, std::memory_order_release);
  g_writer.join();
  if (auto* native = doa4::native_render::ActiveNativeDriver()) {
    native->SetLagMarksEnabled(false);
  } else if (auto* xenos = XenosControl()) {
    xenos->SetLagMarksEnabled(false);
  }
  std::fclose(g_csv);
  g_csv = nullptr;
}

void OnFrameStart(int32_t fight_state, bool session, bool det_audio) {
  const int64_t now = NowUs();
  const DWORD self = GetCurrentThreadId();
  void* const fiber = DOA4_LAG_CURRENT_FIBER();
  if (g_frames_seen == 0) {
    g_main.store(self, std::memory_order_relaxed);
    g_main_fiber.store(fiber, std::memory_order_relaxed);
    REXLOG_INFO("[doa4][LAG] lagtrace: the frame hook runs on host thread {}, fiber {}", self, fiber);
    REXLOG_INFO("[doa4][LAG] lagtrace: at the first frame, netplay session {}, determinism layer audio lockstep {}",
                session ? "on" : "off", det_audio ? "on" : "off");
  } else if (!OnMain()) {
    if (!g_warned_thread) {
      g_warned_thread = true;
      REXLOG_INFO("[doa4][LAG] lagtrace: the frame hook ran on host thread {} fiber {}, not the first frame's; such "
                  "calls are not traced",
                  self, fiber);
    }
    return;
  } else {
    g_frame.pad_calls_other = g_other_pad.exchange(0, std::memory_order_relaxed);
    g_frame.swap_calls_other = g_other_swap.exchange(0, std::memory_order_relaxed);
    if (!g_ring.Push(std::move(g_frame))) g_ring_dropped.fetch_add(1, std::memory_order_relaxed);
  }
  g_frame = Frame{};
  g_frame.frame = ++g_frames_seen;
  g_frame.t_frame_start = now;
  g_frame.fight_state = fight_state;
}

void OnFrameNpDone(int64_t np_frame) {
  if (!OnMain()) return;
  g_frame.t_np_done = NowUs();
  g_frame.np_frame = np_frame;
}

void OnFrameFnDone() {
  if (!OnMain()) return;
  g_frame.t_frame_fn_done = NowUs();
}

void OnPad() {
  if (!OnMain()) {
    g_other_pad.fetch_add(1, std::memory_order_relaxed);
    // after the first frame hook only (before it every read counts here)
    if (g_main.load(std::memory_order_relaxed) != 0 && !g_logged_pad_other.exchange(true, std::memory_order_relaxed)) {
      REXLOG_INFO("[doa4][LAG] lagtrace: a pad read on host thread {} fiber {}, not the frame hook's (thread {} fiber {})",
                  GetCurrentThreadId(), DOA4_LAG_CURRENT_FIBER(), g_main.load(std::memory_order_relaxed),
                  g_main_fiber.load(std::memory_order_relaxed));
    }
    return;
  }
  if (g_frame.pad_calls_main++ == 0) g_frame.t_input = NowUs();
  if (!g_logged_pad_main) {
    g_logged_pad_main = true;
    REXLOG_INFO("[doa4][LAG] lagtrace: the first pad read on the frame hook's thread and fiber, at trace frame {}",
                g_frames_seen);
  }
}

void OnSwapCall() {
  if (!OnMain()) {
    g_other_swap.fetch_add(1, std::memory_order_relaxed);
    return;
  }
  if (g_frame.swap_calls_main++ == 0) g_frame.t_swap_call = NowUs();
}

void OnSwapReturn() {
  if (!OnMain() || g_frame.swap_calls_main != 1 || g_frame.t_swap_return != 0) return;
  g_frame.t_swap_return = NowUs();
  int64_t qpc = 0;
  // The SDK keeps the last VdSwap per HOST thread (thread_local), while the main loop is identified by thread AND fiber.
  // Another guest fiber on the main host thread that swapped between this call's VdSwap and its return would hand us its
  // ordinal. It does not happen in DOA4: the only callers of sub_8275AEE0 are the main loop's present (sub_82765AE0) and the
  // D3D kick thread, which is its own host thread (np_core.h, the keep-alive notes). In the Task 7 matrix every main-loop
  // frame got a new, increasing ordinal and 99.97-100% of them joined a present of that ordinal.
  uint32_t index = 0;
  if (auto* native = doa4::native_render::ActiveNativeDriver()) {
    index = native->GetLastGuestSwap(&qpc);
  } else if (auto* xenos = XenosControl()) {
    index = xenos->LastGuestSwap(&qpc);
  }
  if (index != 0 && index != g_last_swap_index) {  // this call reached VdSwap
    g_last_swap_index = index;
    g_frame.guest_swap_index = index;
    g_frame.t_guest_swap = QpcToUs(qpc, g_frequency);
  }
}

}  // namespace doa4::lagtrace
#endif  // _WIN32
