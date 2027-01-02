// The Game tab's graphics choices. See doa4_graphics.h.

#include "doa4_graphics.h"

#include <string>

namespace doa4::graphics {

namespace {

constexpr std::array<int32_t, 6> kNativeScalePercents = {50, 75, 100, 200, 300, 400};
constexpr std::array<const char*, 6> kNativeScaleShortNames = {
    "50% (640x360)",    "75% (960x540)",    "100% (1280x720)",
    "200% (2560x1440)", "300% (3840x2160)", "400% (5120x2880)",
};

}  // namespace

const char* XenosRendererLabel(bool is_windows) noexcept {
  return is_windows ? "Xenos (D3D12)" : "Xenos (Vulkan)";
}

bool IsKnownXenosDriverName(std::string_view value) noexcept {
  return value == "any" || value == "d3d12" || value == "vulkan";
}

std::string_view ResolveGpuDriverFallback(std::string_view value, bool is_windows) noexcept {
  if (value == "doa4_native" || value == "any" || value == "vulkan" || value == "null") {
    return value;
  }
  if (value == "d3d12") {
    return is_windows ? "d3d12" : "vulkan";
  }
  return "doa4_native";
}

int RendererIndex(std::string_view value) {
  return IsKnownXenosDriverName(value) ? 1 : 0;
}

int NativeScaleIndex(int32_t resolution_scale, int32_t scale_pct) {
  if (scale_pct <= 0) {
    if (resolution_scale <= 1) return 2;
    if (resolution_scale == 2) return 3;
    if (resolution_scale == 3) return 4;
    return 5;
  }
  const int32_t clamped = scale_pct < 50 ? 50 : (scale_pct > 400 ? 400 : scale_pct);
  int best = 2;
  int32_t best_dist = 1000;
  for (size_t i = 0; i < kNativeScalePercents.size(); ++i) {
    const int32_t diff = clamped >= kNativeScalePercents[i] ? (clamped - kNativeScalePercents[i])
                                                            : (kNativeScalePercents[i] - clamped);
    if (diff < best_dist) {
      best_dist = diff;
      best = int(i);
    }
  }
  return best;
}

int32_t NativeScalePercentForIndex(int idx) {
  if (idx < 0 || idx >= int(kNativeScalePercents.size())) return 100;
  return kNativeScalePercents[size_t(idx)];
}

const char* NativeScaleShortName(int idx) {
  if (idx < 0 || idx >= int(kNativeScaleShortNames.size())) return kNativeScaleShortNames[2];
  return kNativeScaleShortNames[size_t(idx)];
}

int NativeFurIndex(int32_t value) {
  if (value <= 0) return 0;
  if (value == 1) return 1;
  return 2;
}

int NativeReflectionsIndex(int32_t value) {
  if (value <= 0) return 0;
  if (value == 1) return 1;
  return 2;
}

int NativeShadowScaleIndex(int32_t value) {
  if (value <= 75) return 0;
  if (value <= 150) return 1;
  return 2;
}

int NativeFrameDelayIndex(int32_t value) {
  if (value < 0) return 0;
  if (value == 0) return 1;
  if (value == 4) return 2;
  if (value == 6) return 3;
  if (value == 8) return 4;
  if (value == 10) return 5;
  return -1;
}

int AntiAliasingIndex(std::string_view value) {
  for (size_t i = 0; i < kAntiAliasing.size(); ++i) {
    if (value == kAntiAliasing[i].value) return int(i);
  }
  return 0;
}

int TextureFilteringIndex(int32_t value) {
  const std::string text = std::to_string(value);
  for (size_t i = 0; i < kTextureFiltering.size(); ++i) {
    if (text == kTextureFiltering[i].value) return int(i);
  }
  return -1;
}

int FrameRateIndex(int32_t value) {
  const std::string text = std::to_string(value);
  for (size_t i = 0; i < kFrameRates.size(); ++i) {
    if (text == kFrameRates[i].value) return int(i);
  }
  return 0;
}

const char* FrameRateShortName(int32_t value) {
  if (value == 120) return "120 FPS";
  if (value == 240) return "240 FPS";
  if (value == 0) return "Unlocked";
  return "60 FPS";
}

}  // namespace doa4::graphics
