// Host test of src/rollback/rb_host_ring.cpp (W-frame host-state snapshot ring for online rollback).
// Built by run_rb_host_ring_test.bat with clang-cl, no CMake, no SDK.
#include "../../src/rollback/rb_host_ring.h"

#include <cstdint>
#include <cstdio>
#include <string>

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const std::string& what) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::printf("FAIL %s\n", what.c_str());
    std::fflush(stdout);
  }
}

doa4::rb::HostSnap MakeSnap(uint32_t save_frame, int64_t np_frame, uint32_t tag) {
  doa4::rb::HostSnap s;
  s.save_frame = save_frame;
  s.np_frame = np_frame;
  s.valid = true;
  s.counters[0] = tag;
  s.counters[18] = tag * 3 + 1;
  s.seeds = {{0x833F7600u, tag}, {0x833F7800u, tag + 5}};
  s.device = 0x40010000u;
  s.decl[0] = uint8_t(tag & 0xFFu);
  s.d3d[0] = uint8_t((tag + 7) & 0xFFu);
  s.d3d_ring1_slots[0] = uint8_t((tag + 13) & 0xFFu);
  s.d3d_shader_state.float_consts[0] = uint8_t((tag + 19) & 0xFFu);
  s.d3d_shader_state.bool_consts[0] = uint8_t((tag + 23) & 0xFFu);
  s.alpha_trail[0].valid = (tag & 1u) != 0;
  s.alpha_trail[0].w[0] = 0u;
  s.alpha_trail[0].w[1] = tag * 2u;
  s.alpha_trail[0].w[2] = 0xFu;
  s.alpha_trail[0].w[3] = 3u;
  return s;
}

void TestPushEvictWindow() {
  doa4::rb::HostRing ring(10);
  for (uint32_t i = 0; i < 12; ++i) {
    ring.Push(MakeSnap(i + 1, int64_t(100 + i), i + 10));
  }
  Check(ring.Size() == 10, "evict: size capped at 10");
  Check(ring.FindByNp(100) == nullptr, "evict: oldest frame 100 evicted");
  Check(ring.FindByNp(101) == nullptr, "evict: second oldest frame 101 evicted");
  for (uint32_t i = 2; i < 12; ++i) {
    const auto* s = ring.FindByNp(int64_t(100 + i));
    Check(s != nullptr && s->save_frame == i + 1 && s->counters[0] == i + 10,
          "evict: retained frame " + std::to_string(100 + i));
  }
  Check(ring.FindByNp(-1) == nullptr, "evict: negative np_frame returns null");
}

void TestPruneAfterAndConsecutiveRollbacks() {
  doa4::rb::HostRing ring(10);
  // First pass: frames 100..107
  for (uint32_t i = 0; i < 8; ++i) {
    ring.Push(MakeSnap(i + 1, int64_t(100 + i), 1000 + i));
  }
  Check(ring.Size() == 8, "consecutive: initial 8 frames");

  // First rollback to 102: prune frames > 102
  ring.PruneAfter(102);
  Check(ring.Size() == 3, "consecutive: after PruneAfter(102) size == 3");
  Check(ring.FindByNp(102) != nullptr && ring.FindByNp(102)->counters[0] == 1002,
        "consecutive: 102 intact");
  Check(ring.FindByNp(103) == nullptr && ring.FindByNp(107) == nullptr,
        "consecutive: 103..107 pruned");

  // Re-simulate 103..105 with NEW counter/D3D values (tags 2003..2005)
  for (uint32_t i = 3; i <= 5; ++i) {
    ring.Push(MakeSnap(i + 1, int64_t(100 + i), 2000 + i));
  }
  Check(ring.Size() == 6, "consecutive: size 6 after re-sim 103..105");
  Check(ring.FindByNp(103) != nullptr && ring.FindByNp(103)->counters[0] == 2003 &&
            ring.FindByNp(103)->d3d[0] == uint8_t((2003 + 7) & 0xFFu),
        "consecutive: 103 holds re-simulated state");

  // Second consecutive rollback to 103: prune > 103, 103 MUST keep its re-simulated snap!
  ring.PruneAfter(103);
  Check(ring.Size() == 4, "consecutive: after second PruneAfter(103) size == 4");
  const auto* s103 = ring.FindByNp(103);
  Check(s103 != nullptr && s103->counters[0] == 2003 && s103->seeds.size() == 2 && s103->seeds[0].second == 2003 &&
            s103->d3d_shader_state.float_consts[0] == uint8_t((2003 + 19) & 0xFFu) &&
            s103->d3d_shader_state.bool_consts[0] == uint8_t((2003 + 23) & 0xFFu) &&
            s103->alpha_trail[0].valid && s103->alpha_trail[0].w[1] == 4006u && s103->alpha_trail[0].w[2] == 0xFu,
        "consecutive: 103 re-simulated snap preserved after second prune");
  Check(ring.FindByNp(104) == nullptr && ring.FindByNp(105) == nullptr,
        "consecutive: 104..105 pruned");
}

void TestClearEmptiesRing() {
  doa4::rb::HostRing ring(10);
  ring.Push(MakeSnap(1, 50, 1));
  ring.Push(MakeSnap(2, 51, 2));
  Check(ring.Size() == 2, "clear: 2 before Clear");
  ring.Clear();
  Check(ring.Size() == 0, "clear: 0 after Clear");
  Check(ring.FindByNp(50) == nullptr && ring.FindByNp(51) == nullptr, "clear: lookups return null");
}

}  // namespace

int main() {
  TestPushEvictWindow();
  TestPruneAfterAndConsecutiveRollbacks();
  TestClearEmptiesRing();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
