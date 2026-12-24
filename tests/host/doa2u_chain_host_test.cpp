// Host test of the DOA2U chain port's capsule constraint (src/doa2u_chain.cpp), Lei option 2 (doa2u/lei20-part-h1):
// its five head chains share one body capsule whose segment runs backwards (start 0.14 > end 0.10 on the Y axis), which
// the port refused ("invalid source capsule") on every step, so those chains fell back to DOA4's own dynamics.
// DOA2U's capsule handler (shape 2 of the table at 0x64C79C = 0x4C4D0, body at 0x4C506 in the DOA2U recomp's
// recomp_0001.c) projects the point onto the segment as: p > end -> end, else start > p -> start, else p. That order
// is defined for a backwards segment too; for a forward one it equals std::clamp. Expected values below come from
// np_runs/d2u2lk/lei2/expect.py (the three readings: DOA2U order, libc++ std::clamp, swapped segment).
// Limit: MSVC's STL happens to evaluate std::clamp(p,lo,hi) for floats in DOA2U's order even when lo > hi (the standard
// leaves that undefined; libc++ tests the low end first, libstdc++ asserts under -D_GLIBCXX_ASSERTIONS). So on Windows
// this test cannot tell the explicit expression from "std::clamp kept, validate relaxed"; the Linux job
// (posix_manifest.txt) is the run that would catch such a revert.
//
// Fixture: one node, length 1, no gravity/retention/alignment, rest (1,0,0), so ResetChain's end point before the
// body pass is anchor + (1,0,0); identity bone matrices; one capsule on bone 1, axis 1, centre x=z=0, radius 0.08.
// The stored direction (node words 4..6) is the constrained end point minus the anchor.
//
// Built by run_doa2u_chain_test.bat (clang-cl, no CMake). Prints "PASSED: N checks, 0 failures" or
// "FAILED: N checks, M failures" as its last line.

#include "../../src/doa2u_chain.h"

#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

using namespace doa4::doa2u;

namespace {
int checks = 0, failures = 0;
void check(bool ok, const std::string& what) {
  ++checks;
  if (!ok) {
    ++failures;
    std::printf("FAIL: %s\n", what.c_str());
  }
}
ChainMatrix identity() { return {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}; }
ChainConstraint capsule(float axis, float radius, float start, float end, uint32_t shape = 2) {
  ChainConstraint c;
  c.world = identity();
  c.inverse = identity();
  c.bone = 1;
  c.shape = shape;
  c.values = {axis, 0.f, 0.f, radius, start, end};
  return c;
}
struct Result {
  bool threw = false;
  std::string error;
  float x = 0, y = 0, z = 0;  // constrained end point
};
// End point after ResetChain's body pass for a pre-body end point (anchor + (1,0,0)) at (px, py, 0).
Result run(const ChainConstraint& c, float px, float py) {
  const ChainConfig config{1.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 1.f, true};
  const std::vector<ChainNode> nodes(1, ChainNode{});
  const std::vector<ChainConstraint> body{c};
  const ChainVector anchor{px - 1.f, py, 0.f};
  const ChainEnvironment env{anchor, {1.f, 0.f, 0.f}, {0.f, 0.f, 0.f}, -10.f, body};
  Result r;
  try {
    const auto out = ResetChain(config, nodes, env);
    r.x = anchor[0] + out[0][4];
    r.y = anchor[1] + out[0][5];
    r.z = anchor[2] + out[0][6];
  } catch (const std::exception& e) {
    r.threw = true;
    r.error = e.what();
  }
  return r;
}
bool near(float a, double b) { return std::fabs(double(a) - b) < 2e-5; }
std::string show(const Result& r) {
  char text[160];
  if (r.threw) std::snprintf(text, sizeof text, "threw '%s'", r.error.c_str());
  else std::snprintf(text, sizeof text, "end (%.6f, %.6f, %.6f)", r.x, r.y, r.z);
  return text;
}
// A case: expected DOA2U end point, plus the y values the two wrong readings give (asserted NOT taken).
void expect(const char* name, const ChainConstraint& c, float px, float py, double ex, double ey,
            std::vector<double> wrong_y) {
  const Result r = run(c, px, py);
  std::printf("%s: %s\n", name, show(r).c_str());
  check(!r.threw, std::string(name) + " accepted (" + show(r) + ")");
  if (r.threw) return;
  check(near(r.x, ex) && near(r.y, ey) && r.z == 0.f,
        std::string(name) + " end point = DOA2U order (" + std::to_string(ex) + ", " + std::to_string(ey) + "), got " +
            show(r));
  for (double w : wrong_y) check(!near(r.y, w), std::string(name) + " end y is NOT the wrong reading " + std::to_string(w));
}
void refused(const char* name, const ChainConstraint& c, const char* message) {
  const Result r = run(c, 0.05f, 0.12f);
  std::printf("%s: %s\n", name, show(r).c_str());
  check(r.threw && r.error == message, std::string(name) + " refused with '" + message + "', got " + show(r));
}
}  // namespace

int main() {
  // Backwards segment (Lei option 2's record: start 0.14, end 0.10). Wrong readings: libc++ clamp, swapped segment.
  const auto lei = capsule(1.f, 0.08f, 0.14f, 0.10f);
  expect("R1 between the ends", lei, 0.05f, 0.12f, 0.074278, 0.129711, {0.110289, 0.120000});
  expect("R2 below both ends", lei, 0.01f, 0.07f, 0.011314, 0.060804, {0.024105});
  expect("R3 above both ends", lei, 0.01f, 0.16f, 0.013152, 0.178912, {0.211554});
  // Exactly at the end (p == v[5]): DOA2U's "p > end" is strict, so the start wins; ">=" would give (0.08, 0.10).
  expect("R4 at the end value", lei, 0.05f, 0.10f, 0.062470, 0.090024, {0.100000});
  // Forward segment: unchanged behaviour (std::clamp and DOA2U order agree).
  const auto fwd = capsule(1.f, 0.08f, 0.10f, 0.14f);
  expect("V1 inside the segment", fwd, 0.05f, 0.12f, 0.080000, 0.120000, {});
  expect("V2 below the start", fwd, 0.01f, 0.07f, 0.025298, 0.024105, {});
  expect("V3 above the end", fwd, 0.01f, 0.16f, 0.035777, 0.211554, {});
  // Every other capsule refusal still refuses; the rounded box keeps its own order rule.
  refused("X1 axis 3", capsule(3.f, 0.08f, 0.10f, 0.14f), "invalid source capsule");
  refused("X2 axis 0.5", capsule(0.5f, 0.08f, 0.10f, 0.14f), "invalid source capsule");
  refused("X3 axis -1", capsule(-1.f, 0.08f, 0.10f, 0.14f), "invalid source capsule");
  refused("X4 radius -0.01", capsule(1.f, -0.01f, 0.14f, 0.10f), "invalid source capsule");
  auto box = capsule(-0.2f, 0.2f, 0.14f, 0.10f, 1);
  box.values = {-0.2f, 0.2f, -0.2f, 0.2f, 0.14f, 0.10f};
  refused("X5 rounded box with a backwards z range", box, "invalid source rounded box");
  // Final capsule with no collision (changed == false) must not round-trip end through capsule.world.
  {
    auto miss = capsule(1.f, 0.08f, 0.10f, 0.14f);
    miss.world = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 10.f, 0, 0, 1};
    const Result r = run(miss, 5.f, 0.12f);  // far outside radius 0.08 -> changed == false
    check(!r.threw && near(r.x, 5.0) && near(r.y, 0.12) && r.z == 0.f,
          "M1 non-colliding final capsule leaves end untouched, got " + show(r));
  }
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
