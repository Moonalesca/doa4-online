// Test switch DOA4_NP_TEST_SLOW_FPS=<T> (ledger A30/A32, audio follow-speed Task 4): this copy's game thread runs its
// frames on a host-time schedule of T frames a second, so a test pair has one copy at a steady lower frame rate. Read
// through TestSwitch (online only with DOA4_NP_TEST_DIR set) at the determinism layer's start (np_det_middleware.cpp
// MiddlewareStart); the wait is at the end of the frame boundary (MiddlewareFrame). Host time only: nothing in guest
// memory is read or written, nothing is hashed or sent.
//
// Pure parts here (the parser, the schedule, the log lines; host-tested by tests/host/np_slow_fps_host_test.cpp); the
// sleep and the session's state are in np_det_middleware.cpp. Times are integer microseconds of a monotonic clock.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>

namespace doa4::np::slow_fps {

// accepted: kMinFps <= T < kMaxFps. The floor keeps the step under 30 ms: adiag (np_session.cpp) logs a line for every
// frame slower than 30 ms, up to a cap, which a slower schedule would fill with its own frames (fix round 1, F4).
inline constexpr double kMinFps = 34.0;
inline constexpr double kMaxFps = 60.0;
inline constexpr const char* kName = "DOA4_NP_TEST_SLOW_FPS";
inline constexpr const char* kWhyForm = "not a number of the form digits or digits.digits";
inline constexpr const char* kWhyRange = "out of range: the target must be at least 34 and below 60 fps";

struct Switch {
  bool set = false;  // the text was not empty
  bool on = false;   // accepted
  double fps = 0;
  int64_t step_us = 0;  // round(1e6 / fps)
  std::string why;      // set and refused: the reason (kWhyForm or kWhyRange)
};

// Unset or empty: off, set = false. Accepted text: ^[0-9]+(\.[0-9]+)?$ with kMinFps <= value < kMaxFps. Anything
// else: off with a reason. The value is built from the digits here (no strtod: the C locale's decimal point is not
// assumed).
inline Switch Parse(const char* text) {
  Switch s;
  if (!text || !*text) return s;
  s.set = true;
  const char* p = text;
  double value = 0;
  int int_digits = 0;
  while (*p >= '0' && *p <= '9') {
    value = value * 10 + (*p - '0');
    ++p;
    ++int_digits;
  }
  bool form = int_digits > 0;
  if (form && *p == '.') {
    ++p;
    double scale = 0.1;
    int frac_digits = 0;
    while (*p >= '0' && *p <= '9') {
      value += (*p - '0') * scale;
      scale /= 10;
      ++p;
      ++frac_digits;
    }
    form = frac_digits > 0;
  }
  if (!form || *p != '\0') {
    s.why = kWhyForm;
    return s;
  }
  if (!(value >= kMinFps && value < kMaxFps)) {
    s.why = kWhyRange;
    return s;
  }
  s.on = true;
  s.fps = value;
  s.step_us = int64_t(std::llround(1e6 / value));
  return s;
}

// The start line (logged once at the session's start), or "" when the switch is unset (nothing is logged).
inline std::string StartLine(const char* text, const Switch& s) {
  if (!s.set) return "";
  char buf[320];
  if (s.on) {
    std::snprintf(buf, sizeof buf, "slow fps: test switch %s=%s: on, target %g fps (a frame every %.3f ms, host-time schedule)",
                  kName, text, s.fps, double(s.step_us) / 1000.0);
  } else {
    std::snprintf(buf, sizeof buf, "slow fps: test switch %s=%.200s: refused (%s)", kName, text, s.why.c_str());
  }
  return buf;
}

struct Stats {
  uint64_t frames = 0;        // frame boundaries scheduled
  uint64_t waited = 0;        // of them, with a wait
  int64_t wait_sum_us = 0;    // the waits' sum
  uint64_t late = 0;          // of them, with no wait (the frame arrived at or after its point)
  int64_t worst_late_us = 0;  // how far past its nominal point the latest of those arrived
  int64_t worst_wake_error_us = 0;  // how far past the point a sleep returned (NoteWake)
};

// One frame boundary's decision.
struct Step {
  int64_t point_us = 0;  // sleep until this time
  int64_t wait_us = 0;   // point - now, or 0
  int64_t late_us = 0;   // a following frame that arrived after its nominal point (previous point + step): by how much
  bool restarted = false;  // the first frame, or a frame number that does not follow the last one
};

// The schedule. The first frame (or one whose number does not follow the last one) waits until its boundary's start
// + step. Every later frame waits until max(previous point, arrival - step) + step, the slow-motion schedule's catch-up
// rule (np_det_middleware.cpp):
// - a late WAKE (the sleep returned after its point, or the boundary's steps ran long before the next arrival) is made
//   up by the next frame's shorter wait, since the next point counts from the previous point, not from the wake;
// - a late ARRIVAL (the frame's own work ran past its nominal point) is rebased: that frame has no wait and the next
//   one waits a whole step from it, so a stall is made up by at most one step, never run off as a burst of unpaced
//   frames. Only an arrival strictly after the nominal point is counted late; one exactly on it is not.
class Schedule {
 public:
  explicit Schedule(int64_t step_us = 0) : step_(step_us) {}

  int64_t step_us() const { return step_; }
  const Stats& stats() const { return stats_; }

  // frame_start_us: when the frame boundary began (the first or a restarted point counts from it); now_us: now.
  Step Next(uint32_t frame, int64_t frame_start_us, int64_t now_us) {
    Step s;
    const bool continued = have_ && frame == last_frame_ + 1;
    if (!continued) {
      s.restarted = true;
      s.point_us = frame_start_us + step_;
    } else {
      s.point_us = std::max(point_, now_us - step_) + step_;
      s.late_us = std::max<int64_t>(0, now_us - (point_ + step_));
    }
    s.wait_us = s.point_us > now_us ? s.point_us - now_us : 0;
    ++stats_.frames;
    if (s.wait_us > 0) {
      ++stats_.waited;
      stats_.wait_sum_us += s.wait_us;
    }
    if (s.late_us > 0) {
      ++stats_.late;
      stats_.worst_late_us = std::max(stats_.worst_late_us, s.late_us);
    }
    point_ = s.point_us;
    last_frame_ = frame;
    have_ = true;
    return s;
  }

  // The sleep for `point_us` returned at `woke_us`.
  void NoteWake(int64_t point_us, int64_t woke_us) {
    stats_.worst_wake_error_us = std::max(stats_.worst_wake_error_us, woke_us - point_us);
  }

 private:
  int64_t step_ = 0;
  int64_t point_ = 0;
  uint32_t last_frame_ = 0;
  bool have_ = false;
  Stats stats_;
};

// The 600-frame window of the switch's sleeps (np_session.cpp logs Line beside its window line). The average is over
// the window's frames: a frame with no wait counts 0 ms.
struct Window {
  uint32_t frames = 0, late = 0;
  double sum_ms = 0, max_ms = 0;
  void Add(double wait_ms, bool was_late) {
    ++frames;
    sum_ms += wait_ms;
    max_ms = std::max(max_ms, wait_ms);
    if (was_late) ++late;
  }
  void Reset() { *this = Window{}; }
  std::string Line(uint32_t first, uint32_t last) const {
    char buf[160];
    std::snprintf(buf, sizeof buf, "slow fps: frames %u-%u: waited avg %.3f ms max %.3f ms, late %u", first, last,
                  frames ? sum_ms / frames : 0.0, max_ms, late);
    return buf;
  }
};

// The end line (logged at the session's end when the switch was on).
inline std::string EndLine(const Stats& st) {
  char buf[256];
  std::snprintf(buf, sizeof buf,
                "slow fps: frames %llu, waited %llu (avg %.3f ms), late %llu (worst %.3f ms), wait error worst %.3f ms",
                static_cast<unsigned long long>(st.frames), static_cast<unsigned long long>(st.waited),
                st.waited ? double(st.wait_sum_us) / double(st.waited) / 1000.0 : 0.0,
                static_cast<unsigned long long>(st.late), double(st.worst_late_us) / 1000.0,
                double(st.worst_wake_error_us) / 1000.0);
  return buf;
}

}  // namespace doa4::np::slow_fps
