// Trivially-copyable snapshot of gameplay-affecting DOA2U stage host state for rollback (HostSnap).
// Header-only and SDK-free so rb_host_ring.h and host tests can include it directly.
#pragma once

#include <array>
#include <cstdint>
#include <type_traits>

namespace doa4::doa2u_stages {

struct FighterTrackSnap {
  bool valid = false;
  float prev_x = 0.0f;
  float prev_y = 0.0f;
  float prev_z = 0.0f;
  uint16_t prev_life = 0xFFFFu;
  uint32_t hit_grace_frames = 0u;
};

struct RollbackSnap {
  bool active = false;
  uint8_t active_virtual_stage_id = 0u;
  uint8_t active_stage_kind = 0u;
  uint8_t active_tier = 0u;
  uint8_t selected_start_tier = 0u;
  bool gl1_clear_weather = false;
  bool gl1_snowman_present = false;
  bool gl1_snowman_broken = false;
  std::array<bool, 5> gl2_crystal_broken{};
  uint32_t active_dat_ptr = 0u;
  uint32_t round_active_frames = 0u;
  uint32_t online_round_counter = 0u;
  bool cliff_transition_in_progress = false;
  bool gl1_entering_slope_displacement = false;
  bool gl1_on_cliff_slope = false;
  bool gl1_pair_slope_throw = false;
  uint32_t cliff_victim_side = 0u;
  uint32_t gl1_cliff_tumble_frames = 0u;
  uint32_t gl1_slope_frames = 0u;
  float gl1_slope_prev_vy = 0.0f;
  uint8_t gl1_slope_prev_edge_state = 0u;
  uint32_t gl1_slope_win_edge_ang = 0xFFFFu;
  uint32_t gl2_landing_cam_frames = 0u;
  bool gl2_landing_burst_done = false;
  std::array<FighterTrackSnap, 2> fighter_track{};
  bool walls_snowman_off = false;
  std::array<bool, 5> walls_crystal_off{};
  bool walls_rim_off = false;
  bool slope_held = false;
  uint8_t own_slope[2] = {0u, 0u};
  uint32_t gl_rng_state = 0x3A9E5B17u;
};

static_assert(std::is_trivially_copyable_v<FighterTrackSnap>);
static_assert(std::is_trivially_copyable_v<RollbackSnap>);

}  // namespace doa4::doa2u_stages
