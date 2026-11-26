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

inline constexpr double kMinFps = 30.0;  // accepted: kMinFps <= T < kMaxFps
inline constexpr double kMaxFps = 60.0;
inline constexpr const char* kName = "DOA4_NP_TEST_SLOW_FPS";
inline constexpr const char* kWhyForm = "not a number of the form digits or digits.digits";
inline constexpr const char* kWhyRange = "out of range: the target must be at least 30 and below 60 fps";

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
  int64_t late_us = 0;   // no wait: how far past its nominal point (previous point + step) the frame arrived
  bool restarted = false;  // the first frame, or a frame number that does not follow the last one
};

// The schedule: the first frame (or one whose number does not follow the last one) waits until its start + step;
// every later frame until max(previous point, now - step) + step, the slow-motion schedule's catch-up rule
// (np_det_middleware.cpp): a frame that starts late is made up by the next ones' shorter waits, but a stall longer than
// a step is made up by at most one step, never run off as a burst of unpaced frames.
class Schedule {
 public:
  explicit Schedule(int64_t step_us = 0) : step_(step_us) {}

  int64_t step_us() const { return step_; }
  const Stats& stats() const { return stats_; }

  Step Next(uint32_t frame, int64_t now_us) {
    Step s;
    const bool continued = have_ && frame == last_frame_ + 1;
    if (!continued) {
      s.restarted = true;
      s.point_us = now_us + step_;
    } else {
      s.point_us = std::max(point_, now_us - step_) + step_;
    }
    s.wait_us = s.point_us > now_us ? s.point_us - now_us : 0;
    ++stats_.frames;
    if (s.wait_us > 0) {
      ++stats_.waited;
      stats_.wait_sum_us += s.wait_us;
    } else {
      s.late_us = std::max<int64_t>(0, now_us - (point_ + step_));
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
