// Pure helper for the ESC menu's Achievements tab: summary stats and bounded PNG-to-RGBA32 icon decoding over miniz.
// No SDK, no ImGui; host-tested by tests/host/achievements_host_test.cpp.
#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace doa4::achievements {

struct Item {
  uint32_t id = 0;
  uint32_t image_id = 0;
  uint32_t gamerscore = 0;
  bool unlocked = false;
  std::string label;
  std::string description;
};

struct Summary {
  int unlocked = 0;
  int total = 0;
  int earned_gs = 0;
  int total_gs = 0;
  float progress = 0.0f;
};

Summary Summarize(std::span<const Item> items);

struct RgbaImage {
  int width = 0;
  int height = 0;
  std::vector<uint8_t> pixels;  // RGBA32, width * height * 4 bytes
};

// Decodes a standard 8-bit non-interlaced PNG (grayscale, RGB, indexed+PLTE/tRNS, grayscale+alpha, or RGBA) up to
// 1024x1024 into tightly packed RGBA32 bytes. Returns std::nullopt on malformed or unsupported inputs.
std::optional<RgbaImage> DecodePngRgba(std::span<const uint8_t> png_bytes);

}  // namespace doa4::achievements
