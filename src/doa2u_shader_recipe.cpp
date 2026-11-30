// src/doa2u_shader_recipe.cpp - DeriveShader (doa2u_shader_recipe.h): a recipe's shader blob, built from the player's
// own DOA4 image in guest memory and checked against the patch's SHA-256 before anything uses it.
#include "doa2u_shader_recipe.h"

#include "doa4_sha256.h"

#include <cstdio>

namespace doa4::doa2u {

std::vector<uint8_t> DeriveShader(const uint8_t* base, uint32_t image_begin, uint32_t image_end,
                                  const ShaderRecipe& recipe, std::string* reason) {
  const auto refuse = [&](const std::string& why) {
    if (reason) *reason = std::string(recipe.name ? recipe.name : "?") + ": " + why;
    return std::vector<uint8_t>{};
  };
  try {
    std::vector<uint8_t> out;
    out.reserve(recipe.size);
    size_t literal = 0;
    for (const auto& piece : recipe.pieces) {
      if (piece.length == 0 || piece.length > recipe.size) return refuse("a piece has no bytes or more than the shader");
      if (piece.address == 0) {
        if (recipe.literal.size() - literal < piece.length) return refuse("the literal bytes run out");
        out.insert(out.end(), recipe.literal.begin() + literal, recipe.literal.begin() + literal + piece.length);
        literal += piece.length;
      } else {
        // The whole range inside [image_begin, image_end), checked before any byte is read.
        if (piece.address < image_begin || piece.address >= image_end || image_end - piece.address < piece.length) {
          char where[64];
          std::snprintf(where, sizeof where, "a piece at %08X (+%u) lies outside the image", unsigned(piece.address),
                        unsigned(piece.length));
          return refuse(where);
        }
        out.insert(out.end(), base + piece.address, base + piece.address + piece.length);
      }
      if (out.size() > recipe.size) return refuse("the pieces are longer than the shader");
    }
    if (literal != recipe.literal.size()) return refuse("literal bytes left over");
    if (out.size() != recipe.size) return refuse("the pieces are shorter than the shader");
    if (Sha256(out) != recipe.sha256) return refuse("SHA-256 differs (another game version, or a changed image)");
    if (reason) reason->clear();
    return out;
  } catch (const std::exception& e) {
    return refuse(e.what());
  } catch (...) {
    return refuse("unknown error");
  }
}

}  // namespace doa4::doa2u
