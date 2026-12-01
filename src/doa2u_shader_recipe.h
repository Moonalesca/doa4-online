// src/doa2u_shader_recipe.h - DOA4 Online: the DOA2U runtime's replacement shaders as recipes over the player's own
// DOA4 image, so that no shader bytes of either game are stored in this repository (DOA2U phase 2 ruling Q1.7).
#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace doa4::doa2u {

// One piece of a shader: `length` bytes copied from guest memory at `address` (inside the loaded DOA4 image), or, when
// `address` is 0, the next `length` bytes of the recipe's literal bytes (the patch authors' own changes,
// plus, for material shaders 3 and 4, DOA4 Online's fix 3 bytes (MIT)).
struct ShaderPiece {
  uint32_t address;
  uint32_t length;
};
struct ShaderRecipe {
  const char* name;
  std::span<const ShaderPiece> pieces;
  std::span<const uint8_t> literal;
  uint32_t size;                    // the finished blob's byte count
  std::array<uint8_t, 32> sha256;   // the finished blob's SHA-256 (the patch's shader)
};

// The shader handle a creator returns for a refused recipe: the runtime then keeps the native shader.
inline constexpr uint32_t kShaderRefused = 0xFFFFFFFFu;

// Builds the recipe's blob: copies only from [image_begin, image_end) of guest memory at `base`, literal bytes in order,
// then requires exactly `size` bytes, every literal byte used, and the SHA-256. Returns the blob, or an empty vector
// with `*reason` set (naming the recipe). Never throws, never returns a partial blob.
std::vector<uint8_t> DeriveShader(const uint8_t* base, uint32_t image_begin, uint32_t image_end,
                                  const ShaderRecipe& recipe, std::string* reason);

}  // namespace doa4::doa2u
