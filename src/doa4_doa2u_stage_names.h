// The three DOA2U stages and the names of the files in a set of them (doa4_doa2u_stage_library.h says what each file is).
// One list for all who ask: what the game reads from a set, and what the swap at start may remove from an old one.
#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <string_view>

namespace doa4::doa2u_stages {

// In the order of the stage list.
inline constexpr std::array<std::string_view, 3> kStageNames = {"frozen_peaks", "new_zack_island", "aquarium"};

inline constexpr std::string_view kTextures = "stage.tp.pak", kUpscaledTextures = "stage_hd.tp.pak", kData = "stage_dat.bin.pak",
                                  kMotion = "motion.bin";

// The place of <stage> in kStageNames for "<stage>.<a file of a stage>".
inline std::optional<size_t> StageOfFile(std::string_view name) {
  constexpr std::string_view kSoundName = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_";
  const size_t dot = name.find('.');
  if (dot == name.npos) return std::nullopt;
  const auto stage = std::find(kStageNames.begin(), kStageNames.end(), name.substr(0, dot));
  if (stage == kStageNames.end()) return std::nullopt;
  std::string_view file = name.substr(dot + 1);
  if (file != kTextures && file != kUpscaledTextures && file != kData && file != kMotion) {
    if (!file.starts_with("sfx_") || !file.ends_with(".wav") || file.size() <= 8) return std::nullopt;
    file = file.substr(4, file.size() - 8);
    if (file.find_first_not_of(kSoundName) != file.npos) return std::nullopt;
  }
  return size_t(stage - kStageNames.begin());
}

// Whether a set of stages can have a file of this name.
inline bool IsSetFile(std::string_view name) { return name == "manifest.txt" || StageOfFile(name).has_value(); }

}  // namespace doa4::doa2u_stages
