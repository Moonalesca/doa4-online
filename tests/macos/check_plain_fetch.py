"""Exercise the Metal sign classifier and worker state without a GPU."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
shader = (sdk / "include/rex/graphics/metal/metal_shader.h").read_text()
dxbc = sdk / "src/gpu/xenos/pipeline/shader"
translator = (dxbc / "dxbc_translator.h").read_text()
fetch = (dxbc / "dxbc_translator_fetch.cpp").read_text()


def section(src, first, last):
    start = src.index(first)
    return src[start:src.index(last, start)]


def predicate(name):
    # Extract just this complete predicate rather than all code preceding
    # its use. Later independent LOD proof branches have their own checks.
    start = fetch.index(f"const bool {name} =")
    return fetch[start:fetch.index(";", start) + 1]


pipeline = (sdk / "src/gpu/xenos/metal/metal_pipeline_cache.mm").read_text()
code = """
#include <cassert>
#include <cstdint>
#include <vector>
#include "rex/graphics/metal/metal_fetch_static_info.h"
#include "rex/graphics/metal/metal_map_lod_admission.h"
using u32 = uint32_t;
using u16 = uint16_t;
using u8 = uint8_t;
namespace xenos { enum class TextureSign { kUnsigned, kSigned, kUnsignedBiased, kGamma }; }
namespace xenos {
enum class FetchOpDimension { k2D, kCube };
enum class TextureFilter { kBaseMap, kLinear };
}
struct Test {
  struct FetchPattern { u32 fetch_mask; struct { u8 swizzled_signs; } info[32]; };
  std::vector<FetchPattern> fetch_patterns_{1};
  bool IsPixelShader() const { return true; }
  bool StructuredControlFlowUsed() const { return false; }
  struct ShaderIdentity {
    uint64_t hash = 0;
    uint64_t GetUcodeDataHash() const { return hash; }
  } identity;
  const ShaderIdentity& GetCurrentShader() const { return identity; }
""" + section(shader, "  uint32_t GetFetchPlainPattern(", "  bool GetFetchStaticInfo(") + """
""" + section(translator, "  void SetMetalPlainFetchSigns(", "#endif") + """
 public:
  void check() {
    auto& p = fetch_patterns_[0];
    for (u32 slot=0; slot<32; ++slot) {
      p.fetch_mask = 1u << slot;
      for (u32 byte=0; byte<256; ++byte) {
        p.info[slot].swizzled_signs = byte;
        assert(!GetFetchPlainPattern(0) && !GetFetchPlainPattern(2));
        u32 mask = GetFetchPlainPattern(1);
        assert(mask == ((byte & 0xaa) ? 0u : p.fetch_mask));
        u8 signs[32] = {};
        signs[slot] = byte;
        SetMetalPlainFetchSigns(mask, signs);
        assert(metal_plain_fetch_mask_ == mask);
        if (mask) {
          u32 tfetch_index = slot;
          u32 packed = """ + section(fetch, "u32(metal_plain_fetch_signs_[tfetch_index])",
                                    ");\n    }") + """;
          for (u32 c=0; c<4; ++c) {
            u32 sign = (packed >> (8*(slot%4)+2*c)) & 3;
            assert(sign <= 1 && sign == ((byte >> (2*c)) & 3));
          }
        }
        for (u32 field=0; field<32; ++field) {
          u32 bit=1u<<slot, unit_scale=0, zero_exp=0;
          struct { u32 integer_scale_bits; int exp_adjust; } info = {
            0x80000000u | (1u<<field), int(byte%64)-32
          };
          """ + section(pipeline, "if (!(info.integer_scale_bits & 0xFFFFFu))", "\n        }") + """
          SetMetalPlainFetchSigns(mask, signs, unit_scale, zero_exp);
          assert(metal_unit_scale_mask_ == (field>=20 ? mask : 0));
          assert(metal_zero_exp_mask_ == (byte%64==32 ? mask : 0));
        }
        for (u32 flags=0; flags<128; ++flags) {
          const u32 slot_bit=1u<<slot;
          SetMetalPlainFetchSigns(mask, signs, 0, 0, flags&1 ? slot_bit : 0);
          struct {
            xenos::FetchOpDimension dimension;
            struct {
              bool use_register_gradients, use_register_lod;
              float lod_bias;
              xenos::TextureFilter mip_filter;
            } attributes;
          } instr = {xenos::FetchOpDimension((flags>>1)&1),
              {bool(flags&4),bool(flags&8),flags&16 ? -0.25f : 0.0f,
               xenos::TextureFilter((flags>>5)&1)}};
          bool use_computed_lod=flags&64;
          """ + predicate("direct_gradients") + """
          assert(direct_gradients == (mask && flags==97));
        }
        SetMetalPlainFetchSigns(0, signs);
        assert(!metal_zero_lod_mask_ && !MetalDirectGradientCount());
        assert(!metal_plain_fetch_mask_ && !metal_unit_scale_mask_ && !metal_zero_exp_mask_);
      }
    }
  }
  void check_lod_proofs() {
    using namespace rex::graphics::metal;
    constexpr uint64_t ids[] = {0,0x3A182AA6CA79D3E6ull,
        0x03E3A300A4318F08ull,0x697E71D8E1360BA9ull};
    for (u32 shader=0; shader<4; ++shader) {
      identity.hash=ids[shader];
      for (u32 slot=0; slot<32; ++slot) for (u32 proofs=0; proofs<4; ++proofs)
        for (u32 flags=0; flags<256; ++flags) {
          const u32 slot_bit=1u<<slot, tfetch_index=slot;
          u8 signs[32]={}; u16 proof[32]={};
          proof[slot]=(proofs&1 ? kMetalFetchMapLod0 : 0) |
                      (proofs&2 ? kMetalFetchPostLod0 : 0);
          SetMetalPlainFetchSigns(slot_bit,signs,0,0,flags&1 ? slot_bit : 0,proof);
          const u16 fetch_proof_flags=metal_fetch_proof_flags_[slot];
          assert(fetch_proof_flags==proof[slot]);
          struct {
            xenos::FetchOpDimension dimension;
            struct {
              bool use_register_gradients, use_register_lod;
              float lod_bias;
              xenos::TextureFilter mip_filter;
              bool unnormalized_coordinates;
            } attributes;
          } instr={xenos::FetchOpDimension((flags>>1)&1),
              {bool(flags&4),bool(flags&8),flags&16 ? -0.25f : 0.f,
               xenos::TextureFilter((flags>>5)&1),bool(flags&128)}};
          bool use_computed_lod=flags&64;
          """ + predicate("direct_gradients") + predicate("map_lod0") + predicate("post_lod0") + """
          const bool common=(flags&~1u)==96;
          assert(direct_gradients == ((flags&127u)==97));
          assert(map_lod0 == (common && (proofs&1) && shader==1 && slot==0));
          assert(post_lod0 == (common && (proofs&2) &&
              ((shader==2 && slot<3) || (shader==3 && slot==0))));
          SetMetalPlainFetchSigns(0,signs);
          assert(!metal_fetch_proof_flags_[slot]);
        }
    }
  }
};
// The map and post LOD0 predicates are distinct from the existing zero-bias
// SampleD route. Feed the real worker proof bits and shader identities,
// then exhaustively compare the actual production predicates with the
// expected restrictions, including unnormalized coordinates.
int main() { Test{}.check(); Test{}.check_lod_proofs(); }
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "plain_fetch"
    subprocess.run(["clang++", "-std=c++17", "-I", str(sdk / "include"), "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("8192 texture sign/slot, 262144 scale/exponent, 1048576 zero-gradient and 131072 actual LOD proof cases passed")
