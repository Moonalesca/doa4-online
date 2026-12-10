// Host test for the room carrier's round-trip tables (src/retail/rpo_ping.h, rpo_ping.cpp; real online plan Task 13,
// ruling PR-13b). Built and run by run_rpo_ping_test.bat. Pure: no socket, no file, no clock.
//
// Wrong implementations each block excludes are named at the block.

#include "../../src/retail/rpo_ping.h"

#include <cstdint>
#include <cstdio>
#include <optional>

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

using namespace doa4::rpo;
using Opt = std::optional<uint32_t>;

int main() {
  {  // RttWindow. Wrong versions: a mean instead of the median; the upper middle; a window of 8 or 10; the newest
     // dropped instead of the oldest; a median while below the minimum count.
    RttWindow w;
    CHECK(w.Median(1) == std::nullopt && w.size() == 0);
    w.Add(40);
    CHECK(w.Median(1) == Opt(40) && w.Median(2) == std::nullopt);
    w.Add(60);
    CHECK(w.Median(1) == Opt(40));  // two values: the lower middle
    w.Add(50);
    CHECK(w.Median(3) == Opt(50));  // mean 50 too: the next line separates the mean
    w.Add(1000);
    w.Add(1000);
    CHECK(w.Median(1) == Opt(60));  // 40 50 60 1000 1000: the median 60, the mean 430
    RttWindow k;
    for (int i = 0; i < 9; ++i) k.Add(1);
    for (int i = 0; i < 9; ++i) k.Add(100);
    CHECK(k.size() == 9);
    CHECK(k.Median(1) == Opt(100));  // the oldest nine went
    k.Add(5);
    CHECK(k.size() == 9 && k.Median(9) == Opt(100));
    RttWindow ten;  // 1 x5 then 100 x5: nine kept = 1 x4, 100 x5 -> 100; a window of 10 = 1 x5, 100 x5 -> 1
    for (int i = 0; i < 5; ++i) ten.Add(1);
    for (int i = 0; i < 5; ++i) ten.Add(100);
    CHECK(ten.Median(1) == Opt(100) && ten.size() == 9);
  }
  {  // PingTable. Wrong versions: a median from 1 or 2 answers; windows shared between numbers; Forget a no-op.
    PingTable t;
    CHECK(t.Median(2) == std::nullopt);
    t.Add(2, 40);
    t.Add(2, 60);
    CHECK(t.Median(2) == std::nullopt);  // two answers: none
    t.Add(2, 50);
    CHECK(t.Median(2) == Opt(50));
    t.Add(3, 7);
    t.Add(3, 8);
    CHECK(t.Median(3) == std::nullopt && t.Median(2) == Opt(50));
    t.Forget(2);
    CHECK(t.Median(2) == std::nullopt && !t.Has(2) && t.Has(3));
    t.Add(2, 1);
    t.Add(2, 1);
    CHECK(t.Median(2) == std::nullopt);  // a forgotten number starts over
    t.Clear();
    CHECK(!t.Has(3));
  }
  {  // RttReportDue (PR-13b edges). Wrong versions: ">= 20" for the change; "> 10000" for the period; the change
     // measured one way only; a period that breaks at the clock's wrap.
    CHECK(RttReportDue(std::nullopt, 0, 50, 0));  // never sent
    CHECK(!RttReportDue(Opt(50), 0, 70, 100));    // +20: not more than 20
    CHECK(RttReportDue(Opt(50), 0, 71, 100));     // +21
    CHECK(!RttReportDue(Opt(50), 0, 30, 100));    // -20
    CHECK(RttReportDue(Opt(50), 0, 29, 100));     // -21
    CHECK(!RttReportDue(Opt(50), 0, 50, 9999));   // 9 999 ms after the last send
    CHECK(RttReportDue(Opt(50), 0, 50, 10000));   // 10 000 ms
    CHECK(RttReportDue(Opt(50), 1000, 50, 11000) && !RttReportDue(Opt(50), 1000, 50, 10999));
    CHECK(!RttReportDue(Opt(50), 0xFFFFFF00u, 50, 0x00000100u));  // 512 ms across the wrap
    CHECK(RttReportDue(Opt(50), 0xFFFFFF00u, 50, 0x00000100u + 10000u));
    CHECK(kRttReportEveryMs == 10000 && kRttReportChangeMs == 20 && RttWindow::kKeep == 9 &&
          RttWindow::kJitterKeep == 25 && PingTable::kMinAnswers == 3);
  }
  {  // RttWindow::P90 & PingTable::P90 (25-sample jitter window). Wrong versions: using kKeep (9) instead of 25;
     // returning max on a single outlier during ramp-up; ignoring min_count; not forgetting in PingTable::Forget.
    RttWindow w;
    CHECK(w.P90(1) == std::nullopt && w.jitter_size() == 0);
    w.Add(40);
    CHECK(w.P90(1) == Opt(40) && w.P90(2) == std::nullopt && w.jitter_size() == 1);
    w.Add(500);
    CHECK(w.P90(1) == Opt(40) && w.P90(3) == std::nullopt);  // n=2: lower value, single outlier ignored
    w.Add(40);
    CHECK(w.P90(3) == Opt(40));  // n=3: 40, 40, 500 -> index min(2, 1) = 1 -> 40 (ramp-up outlier immunity)

    // Stable wired link (25 samples in 220..222): P90 stays within 1-2 ms of median
    RttWindow wired;
    for (int i = 0; i < 25; ++i) wired.Add(220u + static_cast<uint32_t>(i % 3));
    CHECK(wired.size() == 9 && wired.jitter_size() == 25);
    CHECK(wired.Median(3) == Opt(221) && wired.P90(3) == Opt(222));

    // Jittery Wi-Fi link (22 x 220 ms, 3 x 260 ms spikes): median hides it, P90 catches it
    RttWindow wifi;
    for (int i = 0; i < 22; ++i) wifi.Add(220);
    for (int i = 0; i < 3; ++i) wifi.Add(260);
    CHECK(wifi.size() == 9 && wifi.jitter_size() == 25);
    CHECK(wifi.Median(3) == Opt(220) && wifi.P90(3) == Opt(260));

    // Outlier immunity on full 25-sample window (23 x 220, 2 x 400): index 22 is 3rd-highest -> 220
    RttWindow outlier;
    for (int i = 0; i < 23; ++i) outlier.Add(220);
    outlier.Add(400);
    outlier.Add(400);
    CHECK(outlier.jitter_size() == 25 && outlier.P90(3) == Opt(220));

    // Sliding eviction past 25: 25 clean samples evict earlier 300 spikes
    RttWindow evict;
    for (int i = 0; i < 5; ++i) evict.Add(300);
    for (int i = 0; i < 25; ++i) evict.Add(220);
    CHECK(evict.jitter_size() == 25 && evict.P90(3) == Opt(220));

    // PingTable::P90 respects kMinAnswers (3) and Forget
    PingTable pt;
    pt.Add(7, 220);
    pt.Add(7, 220);
    CHECK(pt.P90(7) == std::nullopt);
    for (int i = 0; i < 20; ++i) pt.Add(7, 220);
    for (int i = 0; i < 3; ++i) pt.Add(7, 260);
    CHECK(pt.Median(7) == Opt(220) && pt.P90(7) == Opt(260));
    pt.Forget(7);
    CHECK(pt.P90(7) == std::nullopt);
  }
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
