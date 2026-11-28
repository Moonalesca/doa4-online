// Host test for src/net/np_slow_fps.h (test switch DOA4_NP_TEST_SLOW_FPS: the parser, the host-time frame schedule and
// the log lines). Built and run by run_np_slow_fps_test.bat; "np_slow_fps_host_test.exe -v" prints each group before it
// runs. Expected values are worked out here from the rules (ledger A32), not taken from the module.

#include "../../src/net/np_slow_fps.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace sf = doa4::np::slow_fps;

static int g_checks = 0;
static int g_failures = 0;
static bool g_verbose = false;
static const char* g_group = "";
#define CHECK(...)                                                                        \
  do {                                                                                    \
    ++g_checks;                                                                           \
    if (!(__VA_ARGS__)) {                                                                 \
      std::printf("FAIL %s:%d [%s]: %s\n", __FILE__, __LINE__, g_group, #__VA_ARGS__);    \
      std::fflush(stdout);                                                                \
      ++g_failures;                                                                       \
    }                                                                                     \
  } while (0)

static void Group(const char* name) {
  g_group = name;
  if (g_verbose) {
    std::printf("group %s\n", name);
    std::fflush(stdout);
  }
}

static const std::string kForm = "not a number of the form digits or digits.digits";
static const std::string kRange = "out of range: the target must be at least 34 and below 60 fps";

static void TestParse() {
  Group("unset_is_off_and_silent");
  {
    const sf::Switch a = sf::Parse(nullptr);
    CHECK(!a.set && !a.on && a.why.empty());
    const sf::Switch b = sf::Parse("");
    CHECK(!b.set && !b.on && b.why.empty());
    CHECK(sf::StartLine("", b).empty());
  }
  Group("refused_by_form");
  for (const char* t : {"abc", "50x", " 50", "50 ", "-50", "+50", "1e2", "nan", "inf", "50.", ".5", "5.0.0", "50,5"}) {
    const sf::Switch s = sf::Parse(t);
    const bool ok = s.set && !s.on && s.why == kForm;
    CHECK(ok);
    if (!ok) std::printf("  text '%s': set %d on %d why '%s'\n", t, int(s.set), int(s.on), s.why.c_str());
  }
  Group("refused_by_range");
  // 34 is the floor (fix round 1, F4): a step of 30 ms or more would make every frame one of adiag's over-30-ms lines.
  for (const char* t : {"0", "29.9", "29.999", "30", "30.0", "33.9", "33.999", "60", "60.0", "61", "120",
                        "00000000000000000000000000000000060"}) {
    const sf::Switch s = sf::Parse(t);
    const bool ok = s.set && !s.on && s.why == kRange;
    CHECK(ok);
    if (!ok) std::printf("  text '%s': set %d on %d why '%s'\n", t, int(s.set), int(s.on), s.why.c_str());
  }
  Group("accepted");
  struct Want {
    const char* text;
    double fps;
    int64_t step_us;  // round(1e6 / fps)
  };
  for (const Want& w : {Want{"50", 50.0, 20000}, Want{"45", 45.0, 22222}, Want{"52.5", 52.5, 19048},
                        Want{"34", 34.0, 29412}, Want{"59.999", 59.999, 16667}, Want{"050", 50.0, 20000},
                        Want{"34.0", 34.0, 29412}}) {
    const sf::Switch s = sf::Parse(w.text);
    const bool ok = s.set && s.on && s.why.empty() && std::fabs(s.fps - w.fps) < 1e-9 && s.step_us == w.step_us;
    CHECK(ok);
    if (!ok) std::printf("  text '%s': on %d fps %.9f step %lld why '%s'\n", w.text, int(s.on), s.fps,
                         static_cast<long long>(s.step_us), s.why.c_str());
  }
  Group("start_lines");
  {
    const sf::Switch on = sf::Parse("50");
    CHECK(sf::StartLine("50", on) ==
          "slow fps: test switch DOA4_NP_TEST_SLOW_FPS=50: on, target 50 fps (a frame every 20.000 ms, host-time schedule)");
    const sf::Switch half = sf::Parse("52.5");
    CHECK(sf::StartLine("52.5", half) ==
          "slow fps: test switch DOA4_NP_TEST_SLOW_FPS=52.5: on, target 52.5 fps (a frame every 19.048 ms, host-time "
          "schedule)");
    const sf::Switch bad = sf::Parse("abc");
    CHECK(sf::StartLine("abc", bad) == "slow fps: test switch DOA4_NP_TEST_SLOW_FPS=abc: refused (" + kForm + ")");
    const sf::Switch high = sf::Parse("60");
    CHECK(sf::StartLine("60", high) == "slow fps: test switch DOA4_NP_TEST_SLOW_FPS=60: refused (" + kRange + ")");
  }
}

// A producer: frame f's boundary arrives at `now`, the schedule says when it passes; the sleep returns at the point
// plus wake_late[f]; the frame's work then takes work[f] until the next boundary.
struct Run {
  std::vector<sf::Step> steps;
  std::vector<int64_t> arrivals;
};

static Run Drive(sf::Schedule& sch, uint32_t first_frame, int64_t t0, const std::vector<int64_t>& work,
                 const std::vector<int64_t>& wake_late = {}) {
  Run r;
  int64_t now = t0;
  for (size_t i = 0; i < work.size(); ++i) {
    const sf::Step s = sch.Next(first_frame + uint32_t(i), now, now);  // the boundary starts as it arrives
    r.steps.push_back(s);
    r.arrivals.push_back(now);
    const int64_t late = i < wake_late.size() ? wake_late[i] : 0;
    const int64_t woke = (s.wait_us > 0 ? s.point_us : now) + late;
    sch.NoteWake(s.point_us, woke);
    now = woke + work[i];
  }
  return r;
}

static void TestSchedule() {
  Group("steady_50");
  {
    sf::Schedule sch(20000);
    const Run r = Drive(sch, 0, 1000000, std::vector<int64_t>(10, 4000));
    CHECK(r.steps.size() == 10 && r.steps[0].restarted && r.steps[0].point_us == 1020000 && r.steps[0].wait_us == 20000);
    bool apart = true, waits = true, none_late = true, none_restarted = true;
    for (size_t i = 1; i < r.steps.size(); ++i) {
      apart &= r.steps[i].point_us - r.steps[i - 1].point_us == 20000;
      waits &= r.steps[i].wait_us == 16000;
      none_late &= r.steps[i].late_us == 0;
      none_restarted &= !r.steps[i].restarted;
    }
    CHECK(apart);
    CHECK(waits);
    CHECK(none_late);
    CHECK(none_restarted);
    const sf::Stats& st = sch.stats();
    CHECK(st.frames == 10 && st.waited == 10 && st.late == 0 && st.wait_sum_us == 20000 + 9 * 16000);
    CHECK(st.worst_wake_error_us == 0);
    CHECK(sf::EndLine(st) ==
          "slow fps: frames 10, waited 10 (avg 16.400 ms), late 0 (worst 0.000 ms), wait error worst 0.000 ms");
  }
  Group("steady_52_5");
  {
    sf::Schedule sch(sf::Parse("52.5").step_us);
    const Run r = Drive(sch, 0, 0, std::vector<int64_t>(6, 3000));
    bool apart = true;
    for (size_t i = 1; i < r.steps.size(); ++i) apart &= r.steps[i].point_us - r.steps[i - 1].point_us == 19048;
    CHECK(apart);
    CHECK(r.steps[5].wait_us == 19048 - 3000);
  }
  Group("late_start_made_up_by_next");
  {
    // frame 5's sleep returns 5 ms past its point: frame 6 arrives 5 ms late and waits 5 ms less; frame 7 is back on time.
    sf::Schedule sch(20000);
    std::vector<int64_t> wake_late(10, 0);
    wake_late[5] = 5000;
    const Run r = Drive(sch, 0, 0, std::vector<int64_t>(10, 4000), wake_late);
    CHECK(r.steps[6].wait_us == 11000);
    CHECK(r.steps[6].point_us == r.steps[5].point_us + 20000);
    CHECK(r.steps[7].wait_us == 16000 && r.steps[7].point_us == r.steps[5].point_us + 40000);
    CHECK(sch.stats().late == 0 && sch.stats().worst_wake_error_us == 5000);
  }
  Group("stall_made_up_by_at_most_one_step");
  {
    // frame 4's work takes 104 ms: frame 5 arrives 84 ms past its nominal point, has no wait (late), and every frame
    // after it waits step - work again: one zero wait, no burst.
    sf::Schedule sch(20000);
    std::vector<int64_t> work(12, 4000);
    work[4] = 104000;
    const Run r = Drive(sch, 0, 0, work);
    CHECK(r.steps[5].wait_us == 0 && r.steps[5].late_us == 84000 && r.steps[5].point_us == r.arrivals[5]);
    CHECK(r.steps[6].wait_us == 16000);
    int zero = 0;
    bool after = true;
    for (size_t i = 0; i < r.steps.size(); ++i) zero += r.steps[i].wait_us == 0;
    for (size_t i = 6; i < r.steps.size(); ++i) after &= r.steps[i].wait_us == 16000;
    CHECK(zero == 1);
    CHECK(after);
    const sf::Stats& st = sch.stats();
    CHECK(st.late == 1 && st.worst_late_us == 84000 && st.waited == 11);
  }
  Group("frame_over_a_step_is_late_not_made_up");
  {
    // frame 3's work takes 25 ms: frame 4 arrives 5 ms past its nominal point with no wait; frame 5 waits a full
    // step - work (the lateness is not run off as a shorter frame later).
    sf::Schedule sch(20000);
    std::vector<int64_t> work(8, 4000);
    work[3] = 25000;
    const Run r = Drive(sch, 0, 0, work);
    CHECK(r.steps[4].wait_us == 0 && r.steps[4].late_us == 5000);
    CHECK(r.steps[5].wait_us == 16000);
  }
  Group("restart_on_frame_gap");
  {
    sf::Schedule sch(20000);
    Run r = Drive(sch, 0, 0, std::vector<int64_t>(5, 4000));
    const int64_t now = r.steps[4].point_us + 4000;
    const sf::Step jump = sch.Next(10, now, now);  // frames 5-9 never came to the boundary
    CHECK(jump.restarted && jump.point_us == now + 20000 && jump.wait_us == 20000 && jump.late_us == 0);
    const sf::Step again = sch.Next(10, jump.point_us + 4000, jump.point_us + 4000);  // the same number again
    CHECK(again.restarted && again.wait_us == 20000);
    const sf::Step next = sch.Next(11, again.point_us + 4000, again.point_us + 4000);
    CHECK(!next.restarted && next.wait_us == 16000);
    CHECK(sch.stats().late == 0);
  }
  Group("restart_after_long_gap_waits_a_step");
  {
    // a gap in frame numbers with a long time between: the restarted frame still waits a full step (no lateness).
    sf::Schedule sch(20000);
    (void)sch.Next(0, 0, 0);
    const sf::Step s = sch.Next(7, 5000000, 5000000);
    CHECK(s.restarted && s.wait_us == 20000 && s.late_us == 0 && sch.stats().late == 0);
  }
  Group("restart_counts_from_the_boundary_start");
  {
    // (fix round 1, F3) the first or a restarted point is the frame boundary's start + step, not the time the schedule
    // is asked: the boundary's own steps (3 ms here) come off the first wait.
    sf::Schedule sch(20000);
    const sf::Step first = sch.Next(0, 1000000, 1003000);
    CHECK(first.restarted && first.point_us == 1020000 && first.wait_us == 17000);
    const sf::Step gap = sch.Next(5, 2000000, 2003000);
    CHECK(gap.restarted && gap.point_us == 2020000 && gap.wait_us == 17000);
    // a boundary whose own steps took longer than a step: no wait, and a restart is never counted late
    const sf::Step slow = sch.Next(9, 3000000, 3025000);
    CHECK(slow.restarted && slow.wait_us == 0 && slow.late_us == 0 && sch.stats().late == 0);
    // continued frames use the arrival time (the catch-up rule), as before: frame 9 passed 5 ms after its point
    // (3020000), so frame 10's point is 3040000 and its wait 5 ms shorter
    const sf::Step next = sch.Next(10, 3030000, 3035000);
    CHECK(!next.restarted && next.point_us == 3040000 && next.wait_us == 5000);
  }
  Group("arrival_exactly_on_the_point_is_not_late");
  {
    // (F5) frame 3's work takes exactly step - 0: frame 4 arrives on its nominal point: no wait, not late, not waited.
    sf::Schedule sch(20000);
    std::vector<int64_t> work(6, 4000);
    work[3] = 20000;
    const Run r = Drive(sch, 0, 0, work);
    CHECK(r.steps[4].wait_us == 0 && r.steps[4].late_us == 0 && r.steps[4].point_us == r.arrivals[4]);
    CHECK(sch.stats().late == 0 && sch.stats().waited == 5 && sch.stats().frames == 6);
    CHECK(r.steps[5].wait_us == 16000);
  }
  Group("end_line_without_waits");
  {
    sf::Stats st;
    st.frames = 3;
    st.late = 2;
    st.worst_late_us = 1500;
    CHECK(sf::EndLine(st) ==
          "slow fps: frames 3, waited 0 (avg 0.000 ms), late 2 (worst 1.500 ms), wait error worst 0.000 ms");
  }
  Group("window_line");
  {
    // (F1 c) the 600-frame line: the average is over the window's frames (a frame with no wait counts 0 ms).
    sf::Window w;
    CHECK(w.frames == 0);
    w.Add(16.0, false);
    w.Add(0.0, true);
    w.Add(14.5, false);
    w.Add(0.0, false);
    CHECK(w.frames == 4 && w.late == 1);
    CHECK(w.Line(600, 1199) == "slow fps: frames 600-1199: waited avg 7.625 ms max 16.000 ms, late 1");
    w.Reset();
    CHECK(w.frames == 0 && w.late == 0 && w.sum_ms == 0 && w.max_ms == 0);
    CHECK(w.Line(1200, 1799) == "slow fps: frames 1200-1799: waited avg 0.000 ms max 0.000 ms, late 0");
  }
}

int main(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "-v") == 0) g_verbose = true;
  }
  TestParse();
  TestSchedule();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
