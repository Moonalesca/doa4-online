// Host test for src/rollback/rb_render_skip.cpp (pure rollback render-skip policy & profiler).
#include "rollback/rb_render_skip.h"

#include <cstdio>
#include <set>
#include <string>

namespace rs = doa4::rb::render_skip;

namespace {
int g_checks = 0;
int g_fails = 0;

void Check(bool cond, const char* msg) {
  ++g_checks;
  if (!cond) {
    ++g_fails;
    std::fprintf(stderr, "FAIL: %s\n", msg);
  }
}

void TestParseSkipMask() {
  Check(rs::kDefaultMask == 0u, "kDefaultMask defaults to 0 (safe)");
  Check(rs::ParseSkipMask(nullptr) == 0u, "null defaults to 0");
  Check(rs::ParseSkipMask("") == 0u, "empty defaults to 0");
  Check(rs::ParseSkipMask("1") == rs::kAllBits, "'1' enables all bits");
  Check(rs::ParseSkipMask("on") == rs::kAllBits, "'on' enables all bits");
  Check(rs::ParseSkipMask("true") == rs::kAllBits, "'true' enables all bits");
  Check(rs::ParseSkipMask("all") == rs::kAllBits, "'all' enables all bits");

  Check(rs::ParseSkipMask("0") == 0u, "'0' disables all bits");
  Check(rs::ParseSkipMask("off") == 0u, "'off' disables all bits");
  Check(rs::ParseSkipMask("false") == 0u, "'false' disables all bits");
  Check(rs::ParseSkipMask("none") == 0u, "'none' disables all bits");

  Check(rs::ParseSkipMask("0x02") == rs::kFighterDraw, "hex 0x02 selects kFighterDraw");
  Check(rs::ParseSkipMask("0X1A") == (rs::kFighterDraw | rs::kFlushDrawList | rs::kPostProcess),
        "hex 0X1A selects exact subset");
  Check(rs::ParseSkipMask("0xFFFFFFFF") == rs::kAllBits, "hex mask clamps to kAllBits");
  Check(rs::ParseSkipMask("0x0") == 0u, "hex 0x0 disables all bits");
  Check(rs::ParseSkipMask("garbage") == 0u, "invalid string falls back to 0");
  Check(rs::ParseSkipMask("0xZZ") == 0u, "malformed hex falls back to 0");
  Check(rs::ParseSkipMask("0x380") == (rs::kWorkerFighterModel | rs::kWorkerMeshGroup | rs::kWorkerClothVb),
        "hex 0x380 selects all three worker draw skip bits");
  Check(rs::ParseSkipMask("0x200") == 0x200u && rs::ParseSkipMask("0x400") == 0u, "bit 9 is the last one");

  Check(rs::ResolveSkipMask(nullptr, true) == 0u, "unset env with data sweep active -> 0");
  Check(rs::ResolveSkipMask("", true) == 0u, "empty env with data sweep active -> 0");
  Check(rs::ResolveSkipMask(nullptr, false) == 0u, "unset env without data sweep (RPO) -> 0");
  Check(rs::ResolveSkipMask("1", true) == rs::kAllBits, "explicit '1' overrides data sweep gate");
  Check(rs::ResolveSkipMask("0", false) == 0u, "explicit '0' disables skip in RPO");
}

void TestParseProfileSwitch() {
  Check(!rs::ParseProfileSwitch(nullptr), "profile null -> false");
  Check(!rs::ParseProfileSwitch(""), "profile empty -> false");
  Check(!rs::ParseProfileSwitch("0"), "profile '0' -> false");
  Check(!rs::ParseProfileSwitch("off"), "profile 'off' -> false");
  Check(rs::ParseProfileSwitch("1"), "profile '1' -> true");
  Check(rs::ParseProfileSwitch("on"), "profile 'on' -> true");
  Check(rs::ParseProfileSwitch("true"), "profile 'true' -> true");
}

void TestShouldSkip() {
  Check(!rs::ShouldSkip(rs::kDefaultMask, rs::kFighterDraw, false), "never skips when gpu_discard is false");
  Check(!rs::ShouldSkip(0u, rs::kFighterDraw, true), "never skips when mask is 0");
  Check(rs::ShouldSkip(rs::kFighterDraw, rs::kFighterDraw, true), "skips matching bit when discard active");
  Check(!rs::ShouldSkip(rs::kFighterDraw, rs::kHudDraw, true), "does not skip unmasked bit");
}

void TestPhaseLine() {
  std::set<std::string> names;
  rs::PhaseProfiler prof;
  for (size_t i = 0; i < rs::PhaseProfiler::kPhaseCount; ++i) {
    const auto p = static_cast<rs::Phase>(i);
    Check(std::string(rs::PhaseName(p)) != "?", "every phase has a name");
    names.insert(rs::PhaseName(p));
    prof.Record(p, true, 100000 + i);  // six digits each: a long run's worst line
  }
  Check(names.size() == rs::PhaseProfiler::kPhaseCount, "phase names differ");
  const std::string line = prof.FormatLine(true, rs::kAllBits);
  bool all = true;
  for (size_t i = 1; i < rs::PhaseProfiler::kPhaseCount; ++i) {
    const std::string want =
        std::string(" ") + rs::PhaseName(static_cast<rs::Phase>(i)) + "=" + std::to_string(100000 + i) + "us";
    all = all && line.find(want) != std::string::npos;
  }
  Check(all, "one line holds every phase");
}

void TestPhaseProfiler() {
  rs::PhaseProfiler prof;
  Check(prof.Frames(true) == 0, "initial discard frames == 0");
  Check(prof.Frames(false) == 0, "initial live frames == 0");

  prof.Record(rs::Phase::kFrameTotal, true, 2000);
  prof.Record(rs::Phase::kFrameTotal, true, 3000);
  prof.Record(rs::Phase::kFighterDraw, true, 900);
  prof.Record(rs::Phase::kFighterDraw, true, 1100);
  prof.Record(rs::Phase::kFrameTotal, false, 4500);

  const rs::PhaseStat dt = prof.Stat(rs::Phase::kFrameTotal, true);
  Check(dt.calls == 2 && dt.us_sum == 5000 && dt.us_max == 3000, "discard total accumulated");
  const rs::PhaseStat fd = prof.Stat(rs::Phase::kFighterDraw, true);
  Check(fd.calls == 2 && fd.us_sum == 2000 && fd.us_max == 1100, "discard fighter_draw accumulated");
  const rs::PhaseStat lt = prof.Stat(rs::Phase::kFrameTotal, false);
  Check(lt.calls == 1 && lt.us_sum == 4500 && lt.us_max == 4500, "live total separated from discard");

  const std::string line = prof.FormatLine(true, rs::kFighterDraw);
  Check(line.find("kind=resim") != std::string::npos, "line tags kind=resim");
  Check(line.find("skip=0x02") != std::string::npos, "line includes skip mask");
  Check(line.find("frames=2") != std::string::npos, "line includes frame count");
  Check(line.find("total=2500us") != std::string::npos, "line includes avg total_us");
  Check(line.find("fighter_draw=1000us") != std::string::npos, "line includes avg fighter_draw");

  prof.Reset();
  Check(prof.Frames(true) == 0 && prof.Frames(false) == 0, "Reset clears both buckets");
}

}  // namespace

int main() {
  TestParseSkipMask();
  TestParseProfileSwitch();
  TestShouldSkip();
  TestPhaseProfiler();
  TestPhaseLine();
  if (g_fails == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_fails);
  return 1;
}
