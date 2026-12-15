// Pure, dependency-free definition of Alpha-152's per-player kick-arc trail state
// (used by both doa4_alpha_colours.h and rollback/rb_host_ring.h so rollback snapshots can
// save and restore the host-side trail state without pulling in costume/library headers).
#pragma once

#include <array>
#include <cstdint>

namespace doa4::alpha_colours {

struct TrailState {
  bool valid = false;
  uint32_t w[4]{};
  bool operator==(const TrailState&) const = default;
};

using TrailArray = std::array<TrailState, 4>;

}  // namespace doa4::alpha_colours
