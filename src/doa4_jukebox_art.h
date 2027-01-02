// Copyright-safe, local-only Jukebox splash art extractor and PNG cache.
// Reads official textures strictly from the user's own local game files (folders or Xbox/360 ISOs),
// composites 512x512 album-cover cards (backdrop + official title logo), and caches them as PNGs
// under <user_data>/jukebox/art/{doa4,doa2u,doa3,doax2}.png. Zero copyrighted image bytes are
// bundled into source control or release binaries.
// Pure C++23 (no SDK, no ImGui); host-tested by tests/host/jukebox_art_host_test.cpp.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <span>
#include <vector>

#include "doa4_jukebox_catalog.h"

namespace doa4::jukebox_art {

struct RgbaImage {
  int width = 0;
  int height = 0;
  std::vector<uint8_t> pixels;  // RGBA32, width * height * 4 bytes
};

// Returns <user_data>/jukebox/art/<game_key>.png, or empty if user_data is empty or game is invalid.
std::filesystem::path ArtFilePath(const std::filesystem::path& user_data,
                                  doa4::jukebox::Game game);

// Encodes an RGBA32 image into standard 8-bit RGBA PNG bytes using miniz (compatible with
// doa4::achievements::DecodePngRgba). Returns empty vector on invalid dimensions.
std::vector<uint8_t> EncodePngRgba(const RgbaImage& img);

// Decodes texture `tx2d_index` from an Xbox 360 XPR2 container blob.
// Supports fmt=6 (8_8_8_8 RGBA) and fmt=2 (8-bit palettized paired with tx2d_index+1 256x1 fmt=6
// palette), both Xenos 2D tiled and linear.
std::optional<RgbaImage> DecodeXpr2Texture(std::span<const uint8_t> xpr2_blob, size_t tx2d_index);

// Decodes texture `tex_index` from an original Xbox XPR0 container blob.
// Supports fmt=0x0b (swizzled P8 + paired D3DPalette), fmt=0x06/0x07 (A8R8G8B8/X8R8G8B8), and
// fmt=0x0c (DXT1).
std::optional<RgbaImage> DecodeXpr0Texture(std::span<const uint8_t> xpr0_blob, size_t tex_index);

// Extracts and decodes the $$XTIMAGE XPR0 thumbnail embedded in an original Xbox XBE executable.
std::optional<RgbaImage> DecodeXbeXtImage(std::span<const uint8_t> xbe_bytes);

// Decodes a single MPEG-1 intra (I) frame from an elementary MPEG-1 video stream containing a
// sequence header (00 00 01 B3) and an intra picture (00 00 01 00, coding_type == 1).
std::optional<RgbaImage> DecodeMpeg1IFrame(std::span<const uint8_t> mpeg1_es);

// Extracts and composites a 512x512 RGBA splash cover card for `game` strictly from the user's
// local `source` (extracted game folder or Xbox/360 .iso via doa4::xdvdfs). Returns std::nullopt
// if expected assets are missing, unreadable, or malformed.
std::optional<RgbaImage> ExtractGameSplashArt(doa4::jukebox::Game game,
                                              const std::filesystem::path& source);

// Ensures <user_data>/jukebox/art/<game>.png exists on disk by extracting from `source` when
// missing (or always replacing when `force_overwrite` is true). Writes atomically via
// doa4::durable::WriteFile. Returns true if the cached PNG exists on disk afterwards.
bool EnsureGameSplashArtCached(doa4::jukebox::Game game, const std::filesystem::path& source,
                               const std::filesystem::path& user_data,
                               bool force_overwrite = false);

}  // namespace doa4::jukebox_art
