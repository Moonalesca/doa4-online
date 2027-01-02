// Pure helper for DOA2U stage content fingerprinting (SHA-256 of stage_dat.bin || motion.bin)
// matching tools/doa2u_importer/stages/run.py manifest.txt without pulling Sha256 into
// doa4_doa2u_stage_library.cpp or library-linked host tests.
#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <string_view>

#include "doa4_doa2u_stage_names.h"
#include "doa4_sha256.h"

namespace doa4::doa2u_stages {

inline bool IsCanonicalStageName(std::string_view name) {
  return std::find(kStageNames.begin(), kStageNames.end(), name) != kStageNames.end();
}

inline std::array<uint8_t, 32> ComputeStageContentFingerprint(std::span<const uint8_t> dat_bytes,
                                                              std::span<const uint8_t> motion_bytes) {
  Sha256Hasher hasher;
  hasher.Update(dat_bytes);
  hasher.Update(motion_bytes);
  return hasher.Finish();
}

}  // namespace doa4::doa2u_stages
