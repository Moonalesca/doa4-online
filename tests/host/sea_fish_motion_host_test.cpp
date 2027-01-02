// Host test for src/doa4_sea_fish_motion.h: the Aquarium's schools speed up, slow down and bunch together as retail
// DOA2U's do, stay with their school for good, and move alike at every frame rate.
#include "../../src/doa4_sea_fish_motion.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>

namespace sf = doa4::sea_fish;

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(expr)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(expr)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

// Made-up settings of the same kind as the game's: a quick school, and a slow one that keeps closer together. The least
// burst a fish can get, 0.6 of `fast`, is above the point's speed, so every fish can keep up.
constexpr sf::MotionParams kQuick = {0.004f,  0.0064f,  0.0012f, 6e-5f, 0.6f,  0.12f, 0.0072f,
                                     0.0012f, 0.00028f, 0.18f,   0.12f, 0.04f, 0.06f};
constexpr sf::MotionParams kSlow = {0.002f,  0.0027f,  0.0004f, 7e-5f, 0.6f,  0.12f, 0.0036f,
                                    0.0003f, 0.00014f, 0.09f,   0.06f, 0.04f, 0.015f};

struct Case {
  const sf::MotionParams* mp;
  uint32_t count;
  float n_pts, init_u, side, up;
};
constexpr Case kCases[] = {
    {&kQuick, 19u, 17.0f, 5.0f, 0.5f, 1.0f},
    {&kQuick, 13u, 14.0f, 9.0f, 0.3f, 0.8f},
    {&kSlow, 6u, 22.0f, 20.0f, 0.3f, 0.15f},
};

// How far fish i is behind the first fish, the short way round.
float Behind(const sf::School& s, uint32_t i, float n) {
  float g = std::fmod(s.fish[0].u - s.fish[i].u, n);
  if (g > n * 0.5f) g -= n;
  if (g < -n * 0.5f) g += n;
  return g;
}

void StartsLikeRetail() {
  for (const Case& c : kCases) {
    sf::School s;
    sf::Init(s, *c.mp, c.count, c.init_u, c.side, c.up, 1u);
    CHECK(s.count == c.count);
    for (uint32_t i = 0; i < s.count; ++i) {
      const sf::Fish& f = s.fish[i];
      CHECK(std::fabs(f.u - (c.init_u - c.mp->spacing * float(i))) < 1e-5f);
      CHECK(f.speed == 0.0f);
      CHECK(f.far_gap > f.near_gap && f.fast > f.slow);
      CHECK(std::fabs(f.off[0]) <= c.side && std::fabs(f.off[1]) <= c.up && f.off[2] == 0.0f);
    }
    CHECK(s.fish[0].off[0] == 0.0f && s.fish[0].off[1] == 0.0f);
  }
  sf::School s;
  sf::Init(s, kQuick, 500u, 0.0f, 0.5f, 1.0f, 1u);
  CHECK(s.count == sf::kMaxFish);
}

// Ten minutes at 60 frames a second, looked at from the second minute on.
void SpeedsUpSlowsDownAndBunches() {
  for (const Case& c : kCases) {
    sf::School s;
    sf::Init(s, *c.mp, c.count, c.init_u, c.side, c.up, 77u);
    float lo[sf::kMaxFish], hi[sf::kMaxFish], glo[sf::kMaxFish], ghi[sf::kMaxFish];
    double went[sf::kMaxFish] = {};
    std::fill(lo, lo + sf::kMaxFish, 1e9f);
    std::fill(hi, hi + sf::kMaxFish, -1e9f);
    std::fill(glo, glo + sf::kMaxFish, 1e9f);
    std::fill(ghi, ghi + sf::kMaxFish, -1e9f);
    bool inside = true, steady = true, close = true, overtook = false;
    constexpr int kFrames = 36000, kFrom = 3600;
    for (int fr = 0; fr < kFrames; ++fr) {
      const sf::School was = s;
      sf::Step(s, *c.mp, c.n_pts, c.up, 1.0f);
      for (uint32_t i = 0; i < s.count; ++i) {
        const sf::Fish& f = s.fish[i];
        inside &= f.u < c.n_pts && f.speed >= 0.0f && f.speed <= f.fast + 1e-7f;
        steady &= std::fabs(f.speed - was.fish[i].speed) <= f.accel * 1.001f + 1e-9f;
        const float r = std::sqrt(f.off[0] * f.off[0] + f.off[1] * f.off[1] + f.off[2] * f.off[2]);
        close &= r <= c.up + c.side + 0.05f;
        if (fr < kFrom) continue;
        went[i] += f.speed;
        lo[i] = std::min(lo[i], f.speed);
        hi[i] = std::max(hi[i], f.speed);
        const float g = Behind(s, i, c.n_pts);
        glo[i] = std::min(glo[i], g);
        ghi[i] = std::max(ghi[i], g);
        if (i >= 2u && g < Behind(s, i - 1u, c.n_pts)) overtook = true;
      }
    }
    CHECK(inside);
    CHECK(steady);
    CHECK(close);
    CHECK(overtook);
    for (uint32_t i = 0; i < s.count; ++i) {
      CHECK(hi[i] > lo[i] * 1.5f);  // every fish bursts and brakes
      CHECK(std::fabs(went[i] / (kFrames - kFrom) / c.mp->point_speed - 1.0) < 0.02);  // and still keeps up
      if (i) CHECK(ghi[i] - glo[i] > 0.01f);  // the space between fish opens and closes
      // Nobody is lost: a burst of the first fish gains it no more than it was behind its point.
      if (i) CHECK(ghi[i] < s.fish[i].far_gap + s.fish[i].offset + c.mp->lead_far);
    }
  }
}

void PauseStopsEverything() {
  sf::School s;
  sf::Init(s, kQuick, 19u, 5.0f, 0.5f, 1.0f, 3u);
  sf::Step(s, kQuick, 17.0f, 1.0f, 1.0f);
  const sf::School was = s;
  sf::Step(s, kQuick, 17.0f, 1.0f, 0.0f);
  CHECK(std::memcmp(&was, &s, sizeof s) == 0);
}

// The others go by the first fish, not by the point it chases.
void FollowsTheFirstFish() {
  sf::School s;
  sf::Init(s, kQuick, 3u, 5.0f, 0.5f, 1.0f, 3u);
  s.fish[0].u += 1.0f;
  sf::Step(s, kQuick, 17.0f, 1.0f, 1.0f);
  CHECK(s.fish[1].target == s.fish[1].fast && s.fish[2].target == s.fish[2].fast);
}

// Same time in 60, 240 or 30 frames a second: the same distance and nearly the same speeds.
void FrameRateDoesNotMatter() {
  for (const float df : {0.25f, 2.0f}) {
    sf::School r;  // gathering speed from a standstill: ten frames' worth
    sf::Init(r, kQuick, 19u, 5.0f, 0.5f, 1.0f, 9u);
    for (int i = 0; i < int(10 / df); ++i) sf::Step(r, kQuick, 17.0f, 1.0f, df);
    CHECK(std::fabs(r.fish[0].speed - 10.0f * kQuick.lead_accel) < 1e-7f);
    double a = 0, b = 0;
    sf::School s, q;
    sf::Init(s, kQuick, 19u, 5.0f, 0.5f, 1.0f, 9u);
    sf::Init(q, kQuick, 19u, 5.0f, 0.5f, 1.0f, 9u);
    for (int i = 0; i < 7200; ++i) sf::Step(s, kQuick, 17.0f, 1.0f, 1.0f);
    for (int i = 0; i < int(7200 / df); ++i) sf::Step(q, kQuick, 17.0f, 1.0f, df);
    for (uint32_t i = 0; i < 19u; ++i) a += s.fish[i].swim, b += q.fish[i].swim;
    CHECK(std::fabs(a / b - 1.0) < 0.01);
    CHECK(std::fabs(std::remainder(s.point_u - q.point_u, 17.0f)) < 0.02f);
  }
}

}  // namespace

int main() {
  StartsLikeRetail();
  SpeedsUpSlowsDownAndBunches();
  PauseStopsEverything();
  FollowsTheFirstFish();
  FrameRateDoesNotMatter();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
