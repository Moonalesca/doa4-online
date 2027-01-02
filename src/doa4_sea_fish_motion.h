// How the Aquarium's fish schools move along their paths: retail DOA2U's rules (start 0x223F70, every frame 0x2243F0).
// No game or SDK types, so the host test (tests/host/sea_fish_motion_host_test.cpp) runs the same code as the game.
//
// An unseen point runs along the closed path at one speed. The first fish chases that point and the others chase the
// first fish. A fish that is close to what it follows brakes, one that has dropped behind bursts, and in between it
// keeps the speed it was going for. Each fish has its own limits, so a school stretches, bunches up and overtakes.
#pragma once

#include <cmath>
#include <cstdint>

namespace doa4::sea_fish {

inline constexpr uint32_t kMaxFish = 24u;  // retail's room per school

// Distances are in path points and speeds in path points per 1/60 s. The fields stand in the order of the first 13 numbers of
// retail's settings blocks (from 0x77EEC8 on), and so in motion.bin.
struct MotionParams {
  float point_speed;
  float lead_fast, lead_slow, lead_accel, lead_far, lead_near;
  float fast, slow, accel, far_gap, near_gap;
  float spacing, offset;
};

struct Fish {
  float u = 0.0f;  // place on the path
  float speed = 0.0f, target = 0.0f;
  float near_gap = 0.0f, far_gap = 0.0f, slow = 0.0f, fast = 0.0f, accel = 0.0f, offset = 0.0f;
  float swim = 0.0f;                    // seconds of swimming at the school's speed; the tail beats on this
  float off[3] = {0.0f, 0.0f, 0.0f};    // beside, above and ahead of its place on the path, before the fish's scale
  float drift[3] = {0.0f, 0.0f, 0.0f};  // how `off` moves, per 1/60 s at the school's speed
};

struct School {
  bool inited = false;
  uint32_t rng = 0u;
  uint32_t count = 0u;
  float point_u = 0.0f;
  Fish fish[kMaxFish];
};

// 0..1 from the generator retail uses (0x3352A4). Every school has its own, so the game's is never touched.
inline float Rand01(uint32_t& rng) {
  rng = rng * 0x343FDu + 0x269EC3u;
  return static_cast<float>((rng >> 16) & 0x7FFFu) * (1.0f / 32768.0f);
}

inline float WrapPath(float u, float n_pts) {
  u = std::fmod(u, n_pts);
  return u < 0.0f ? u + n_pts : u;
}

inline void Init(School& s, const MotionParams& mp, uint32_t count, float init_u, float spread_side, float spread_up,
                 uint32_t seed) {
  s = School{};
  s.inited = true;
  s.rng = seed;
  s.count = count < kMaxFish ? count : kMaxFish;
  s.point_u = init_u;
  for (uint32_t i = 0; i < s.count; ++i) {
    Fish& f = s.fish[i];
    if (i == 0u) {
      f.u = init_u;
      f.near_gap = mp.lead_near;
      f.far_gap = mp.lead_near + (0.8f + 0.4f * Rand01(s.rng)) * (mp.lead_far - mp.lead_near);
      f.slow = f.target = mp.lead_slow;
      f.fast = mp.lead_fast;
      f.accel = mp.lead_accel;
      continue;
    }
    const float behind = static_cast<float>(i) * mp.spacing;
    f.u = init_u - behind;
    f.offset = mp.offset;
    f.near_gap = behind + mp.near_gap;
    f.far_gap = f.near_gap + (0.5f + 2.0f * Rand01(s.rng)) * (mp.far_gap - mp.near_gap);
    f.target = mp.slow;
    f.slow = (0.9f + 0.2f * Rand01(s.rng)) * mp.slow;
    f.fast = (0.6f + 0.8f * Rand01(s.rng)) * mp.fast;
    f.accel = (0.8f + 0.4f * Rand01(s.rng)) * mp.accel;
    f.off[0] = (2.0f * Rand01(s.rng) - 1.0f) * spread_side;
    f.off[1] = (2.0f * Rand01(s.rng) - 1.0f) * spread_up;
    f.drift[0] = (2.0f * Rand01(s.rng) - 1.0f) * spread_side * 0.01f;
    f.drift[1] = (2.0f * Rand01(s.rng) - 1.0f) * spread_up * 0.01f;
  }
}

// `df` is the time in 1/60 s, 1 at most. Retail's frame is df = 1.
inline void StepPart(School& s, const MotionParams& mp, float n_pts, float spread_up, float df) {
  s.point_u = WrapPath(s.point_u + mp.point_speed * df, n_pts);
  for (uint32_t i = 0; i < s.count; ++i) {
    Fish& f = s.fish[i];
    float gap = (i == 0u ? s.point_u : s.fish[0].u) - f.u;
    if (gap < 0.0f) gap += n_pts;
    gap = gap >= f.offset ? gap - f.offset : 0.0f;
    if (gap < f.near_gap) f.target = f.slow;
    if (gap > f.far_gap) f.target = f.fast;
    if (f.speed < f.target) {
      f.speed = std::fmin(f.target, f.speed + f.accel * df);
    } else {
      f.speed = std::fmax(f.target, f.speed - f.accel * df);
    }
    f.u += f.speed * df;
    if (f.u >= n_pts) f.u = std::fmod(f.u, n_pts);

    const float pace = f.speed / mp.point_speed * df;
    f.swim += pace * (1.0f / 60.0f);
    for (int k = 0; k < 3; ++k) f.off[k] += f.drift[k] * pace;
    // Out of its bubble and still leaving: turn back, a little to one side, at a new pace.
    const float r = std::sqrt(f.off[0] * f.off[0] + f.off[1] * f.off[1] + f.off[2] * f.off[2]);
    const float leaving = f.off[0] * f.drift[0] + f.off[1] * f.drift[1] + f.off[2] * f.drift[2];
    if (i != 0u && r > spread_up && leaving > 0.0f) {
      float side[3], back[3];
      for (float& v : side) v = 2.0f * Rand01(s.rng) - 1.0f;
      const float sl = std::fmax(1e-4f, std::sqrt(side[0] * side[0] + side[1] * side[1] + side[2] * side[2]));
      for (int k = 0; k < 3; ++k) back[k] = side[k] / sl - f.off[k] / r;
      const float bl = std::fmax(1e-4f, std::sqrt(back[0] * back[0] + back[1] * back[1] + back[2] * back[2]));
      const float drift = Rand01(s.rng) * spread_up * 0.01f;
      for (int k = 0; k < 3; ++k) f.drift[k] = back[k] / bl * drift;
    }
  }
}

inline void Step(School& s, const MotionParams& mp, float n_pts, float spread_up, float df) {
  for (; df > 1.0f; df -= 1.0f) StepPart(s, mp, n_pts, spread_up, 1.0f);
  if (df > 0.0f) StepPart(s, mp, n_pts, spread_up, df);
}

}  // namespace doa4::sea_fish
