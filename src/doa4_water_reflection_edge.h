#pragma once

// Pure, host-testable helper for the planar water reflection cosmetic fixes:
//   1. Projective reflection UV fix (water VS 0x8215EEF8 + PS 0x8215F1D8):
//      Retail DOA4's water vertex shader pre-divides reflection UVs by clip.w in the vertex shader
//      (`o1.xy = (clip.xy / clip.w + 1) * 0.5`). On stages with large foreground water triangles at
//      grazing camera angles (most noticeably Experimental Playground's pond during Hitomi's story
//      cutscene, where the camera sits 0.67 m above water over 18-120 m triangles), GPU perspective-
//      correct interpolation and near-plane clipping warp `o1.xy` by up to 82 px across triangle
//      diagonals, producing severe zig-zag bending and unnatural writhing across the water surface.
//      Deriving a matched VS+PS pair at runtime from the player's loaded guest image (zero retail
//      bytes stored in the repository) moves the projective divide into the pixel shader:
//        - VS exports homogeneous `o1.xy = 0.5 * (clip.xy + clip.w)` and `o3.w = clip.w`
//        - PS computes `r1.xy = o1.xy / r3.w` before applying wave/ripple normal perturbation
//      Both blobs retain exact retail header and microcode sizes (0x2E0 and 0x3A0 bytes).
//   2. Reflection border MIRROR override (sub_827179D0, sampler 11 / 0xb):
//      Retail DOA4 binds the planar reflection texture with AddressU/V = CLAMP (2). When wave/ripple
//      normal perturbation pushes UVs slightly past [0, 1] at screen edges, CLAMP stretches flat
//      solid-color bars across the border. Overriding AddressU/V to MIRROR (1) replaces flat edge
//      smears with continuous mirrored ripples while leaving [0, 1] bit-identical.
//   3. 512x512 auto-scaling planar water reflection pass (0x82E6EE10 + sub_82474658 + sub_827179D0):
//      Retail DOA4 renders planar water reflections into a 256x256 RT (0x82E6EE10), which falls below
//      ReXGlue's draw_resolution_scale_threshold (320, needed to protect 320x180 bloom from grid
//      artifacts) and stays unscaled at 256x256 even at 4K (3x). Thin alpha-tested tree foliage vs
//      bright blue sky aliases violently across the 256x256 grid (each texel spans ~15 screen px at
//      3x), producing harsh flashing blue/green blocks across reflected trees. Allocating a dedicated
//      512x512 color+depth RT pair and 512x512 resolve texture (never overflowing the stage XPR's
//      256x256 slot) and swapping 0x82E6EE10's 16-byte (w, h, depth, color) block ONLY inside the 5
//      wavy water reflection passes upgrades reflections to 512x512 (1x), 1024x1024 (2x), and
//      1536x1536 (3x) while keeping bloom, water ripples (256x256 R32F), and non-water mirrors intact.
//
// All 5 wavy planar-reflection water stages share sub_827160F8 (init) and sub_827179D0 (bind):
//   - Experimental Playground (0x0A, sub_825E9810)
//   - Kyoto in Bloom Day      (0x15, sub_82616ED0)
//   - Kyoto in Bloom Night    (0x1F, sub_82629B00)
//   - Savannah Safari         (0x18, sub_826C2FA0)
//   - Savannah Safari variant (0x19, sub_826C6D20)
//
// Netplay / rollback invariants:
//   - Suppressing g_gfx_WrapperRenderStateCache->recording (0x83579C68) during the two post-bind
//     sampler overrides prevents duplicate deferred-queue entries in guest .data.
//   - Water VS/PS replacement happens once during sub_827160F8 (before any fight frame), calls
//     sub_82751AF0 / sub_827517E8 so rollback D3D canonicalization hashes the patched blobs, and
//     announces writes to the two .data shader slots (0x831A7914 / 0x831A791C) via DOA4_RB_ANNOUNCE.

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

#include "doa4_sha256.h"

namespace doa4::water_reflection_edge {

inline constexpr uint32_t kStateWrapperAddr = 0x83579C28u;      // g_gfx_WrapperRenderStateCache
inline constexpr uint32_t kWrapperDeviceOffset = 0x3Cu;         // +60: BE u32 D3DDevice* (0x83579C64)
inline constexpr uint32_t kWrapperRecordingOffset = 0x40u;      // +64: u8 recording flag (0x83579C68)
inline constexpr uint32_t kWaterReadyOffset = 0x04u;            // +4: BE u32 ready flag on water record

inline constexpr uint32_t kReflectionSamplerStage = 11u;        // 0xb: planar reflection texture
inline constexpr uint32_t kSamplerAddressUOffset = 0u;          // D3DSAMP_ADDRESSU offset in sub_827662C0
inline constexpr uint32_t kSamplerAddressVOffset = 4u;          // D3DSAMP_ADDRESSV offset in sub_827662C0
inline constexpr uint32_t kAddressModeMirror = 1u;              // D3DTADDRESS_MIRROR (Xenos kMirroredRepeat)
inline constexpr uint32_t kAddressModeClamp = 2u;               // D3DTADDRESS_CLAMP  (Xenos kClampToEdge)

static_assert(kStateWrapperAddr + kWrapperDeviceOffset == 0x83579C64u);
static_assert(kStateWrapperAddr + kWrapperRecordingOffset == 0x83579C68u);

// Retail flat planar-reflection water shader addresses and container geometry (sub_827160F8).
inline constexpr uint32_t kWaterVsBlobAddr = 0x8215EEF8u;
inline constexpr uint32_t kWaterVsHeaderSize = 0x178u;
inline constexpr uint32_t kWaterVsUcodeSize = 0x168u;
inline constexpr uint32_t kWaterVsTotalSize = kWaterVsHeaderSize + kWaterVsUcodeSize;  // 0x2E0 (736 bytes)

inline constexpr uint32_t kWaterPsBlobAddr = 0x8215F1D8u;
inline constexpr uint32_t kWaterPsHeaderSize = 0x220u;
inline constexpr uint32_t kWaterPsUcodeSize = 0x180u;
inline constexpr uint32_t kWaterPsTotalSize = kWaterPsHeaderSize + kWaterPsUcodeSize;  // 0x3A0 (928 bytes)

inline constexpr uint32_t kWaterVsSlotAddr = 0x831A7914u;       // DAT_831a7914 (D3DVertexShader*)
inline constexpr uint32_t kWaterPsSlotAddr = 0x831A791Cu;       // DAT_831a791c (D3DPixelShader*)

// Shared planar mirror/water reflection pass object (0x82E6EE10, initialized 256x256 in sub_824F0C70).
// Upgrading its color/depth/resolve targets to 512x512 ONLY during the 5 wavy water stages' reflection
// passes gives 4x more reflection texels at 1x (512x512) and clears draw_resolution_scale_threshold (320)
// so ReXGlue automatically scales planar water reflections to 1024x1024 at 2x and 1536x1536 at 3x (36x
// retail pixel count), eliminating the 15px-wide foliage-vs-sky aliasing strobe without touching bloom
// passes (320x180), water ripple physics RTs (256x256), or non-water mirror stages.
inline constexpr uint32_t kMirrorPassObjAddr = 0x82E6EE10u;
inline constexpr uint32_t kMirrorPassWidthOffset = 0x10u;       // +0x10: BE u32 width
inline constexpr uint32_t kMirrorPassHeightOffset = 0x14u;      // +0x14: BE u32 height
inline constexpr uint32_t kMirrorPassDepthRtOffset = 0x18u;     // +0x18: BE u32 D3DSurface* depth
inline constexpr uint32_t kMirrorPassColorRtOffset = 0x1Cu;     // +0x1C: BE u32 D3DSurface* color
inline constexpr uint32_t kMirrorPassPatchBytes = 16u;          // +0x10..+0x1F (4 BE u32s)

inline constexpr uint32_t kEdramBaseAddr = 0x83579C48u;         // DAT_83579c48 (post-backbuffer EDRAM tile base)
inline constexpr uint32_t kEdramHizBaseAddr = 0x83579C4Cu;      // DAT_83579c4c (HierarchicalZBase)
inline constexpr uint32_t kXbox360EdramTotalTiles = 2048u;      // 10 MiB / 5 KiB per 80x16 32bpp tile
// Retail DOA4 switches DAT_83579c48 between 1440 (1x MSAA / SFD movies / disable_native_msaa) and
// 1472 (2x MSAA gameplay via sub_82765960). Pinning our 512x512 pair at >= 1472 keeps it clear of
// main color+depth in both modes (1472 + 448 = 1920 <= 2048).
inline constexpr uint32_t kMinSafeHiResEdramBase = 1472u;
inline constexpr uint32_t kHiResWaterReflectionExtent = 512u;   // >= 320 threshold -> 512/1024/1536 at 1x/2x/3x
inline constexpr uint32_t kD3dFmtA8R8G8B8 = 0x18280186u;
inline constexpr uint32_t kD3dFmtD24S8 = 0x2D200196u;

static_assert(kMirrorPassObjAddr + kMirrorPassDepthRtOffset == 0x82E6EE28u);
static_assert(kMirrorPassObjAddr + kMirrorPassColorRtOffset == 0x82E6EE2Cu);

// Computes Xbox 360 32bpp (1x MSAA) EDRAM tile count matching sub_82473CF8:
//   ceil(w / 80) * ceil(h / 16), computed in uint64_t and saturated to UINT32_MAX to prevent wrap-around.
inline constexpr uint32_t ComputeEdramTileCount32bpp(uint32_t width, uint32_t height) noexcept {
  if (width == 0u || height == 0u) return 0u;
  constexpr uint32_t kMaxU32 = std::numeric_limits<uint32_t>::max();
  const uint64_t tiles_x = (uint64_t(width) + 79u) / 80u;
  const uint64_t tiles_y = (uint64_t(height) + 15u) / 16u;
  if (tiles_x > uint64_t(kMaxU32) / tiles_y) return kMaxU32;
  return static_cast<uint32_t>(tiles_x * tiles_y);
}

struct HiResReflectionEdramLayout {
  bool fits = false;
  uint32_t color_base = 0u;
  uint32_t depth_base = 0u;
  uint32_t total_tiles = 0u;
};

// Computes non-overlapping EDRAM bases for a (color + depth) 32bpp 1x-MSAA reflection RT pair.
// Places both targets at or above `edram_base` (and at least `kMinSafeHiResEdramBase` when that still
// fits within 2048 tiles so a later 1x->2x MSAA target recreation from 1440 to 1472 never overlaps);
// fails safely (`fits == false`) if the pair would exceed Xbox 360's 2048-tile EDRAM limit.
inline constexpr HiResReflectionEdramLayout ComputeHiResReflectionEdramLayout(
    uint32_t edram_base, uint32_t width, uint32_t height) noexcept {
  constexpr uint32_t kMaxU32 = std::numeric_limits<uint32_t>::max();
  const uint32_t per_target = ComputeEdramTileCount32bpp(width, height);
  if (per_target == 0u || per_target > kXbox360EdramTotalTiles / 2u) {
    return {false, 0u, 0u, per_target > (kMaxU32 / 2u) ? kMaxU32 : per_target * 2u};
  }
  const uint32_t pair_tiles = per_target * 2u;
  const uint32_t effective_base =
      (edram_base < kMinSafeHiResEdramBase && pair_tiles <= kXbox360EdramTotalTiles - kMinSafeHiResEdramBase)
          ? kMinSafeHiResEdramBase
          : edram_base;
  if (effective_base > kXbox360EdramTotalTiles || pair_tiles > kXbox360EdramTotalTiles - effective_base) {
    return {false, 0u, 0u, pair_tiles};
  }
  return {true, effective_base, effective_base + per_target, pair_tiles};
}

inline constexpr bool CanUseHiResReflectionAtEdramBase(uint32_t current_edram_base,
                                                       uint32_t allocated_color_base) noexcept {
  return current_edram_base <= allocated_color_base;
}

static_assert(ComputeEdramTileCount32bpp(256u, 256u) == 64u);
static_assert(ComputeEdramTileCount32bpp(512u, 512u) == 224u);
static_assert(ComputeHiResReflectionEdramLayout(1440u, 512u, 512u).fits);
static_assert(ComputeHiResReflectionEdramLayout(1440u, 512u, 512u).color_base == 1472u);
static_assert(ComputeHiResReflectionEdramLayout(1440u, 512u, 512u).depth_base == 1696u);
static_assert(!ComputeHiResReflectionEdramLayout(1601u, 512u, 512u).fits);
static_assert(!ComputeHiResReflectionEdramLayout(0u, 0x8000000u, 0x8000u).fits);

// Offset of c255.y in the water PS default-constant table (+0x34 = c254.xyzw, +0x44 = c255.xyzw).
inline constexpr uint32_t kWaterPsConst255YOffset = 0x48u;
inline constexpr uint32_t kFloatTwoBits = 0x40000000u;          // IEEE-754 float 2.0f

// Xenos ALU instruction slot indices patched in-place (3 big-endian u32 dwords = 12 bytes per slot).
inline constexpr uint32_t kXenosAluSlotBytes = 12u;
inline constexpr uint32_t kWaterVsSlotSaveClipW = 22u;          // vector: max r4.___w, r2.wwww, r2.wwww (keep scalar)
inline constexpr uint32_t kWaterVsSlotExportO3 = 25u;           // max o3.xyzw, r4.xyzw, r4.xyzw
inline constexpr uint32_t kWaterVsSlotDropRcp = 27u;            // default NOP (was scalar rcp r0.x, r2.w)
inline constexpr uint32_t kWaterVsSlotAddClipW = 28u;           // add r0.xy__, r2.yzzz, r2.wwww (was mad clip/w + 1)

inline constexpr uint32_t kWaterPsSlotRcpClipW = 6u;            // scalar: rcp r3.___w, r3.w (keep vector add r5)
inline constexpr uint32_t kWaterPsSlotRippleMad = 7u;           // mad r1.__zw, r1.zzzw, c255.yyyy, c254.xxxx
inline constexpr uint32_t kWaterPsSlotDivideUv = 8u;            // mul r1.xy__, r1.xyyy, r3.wwww

static_assert((kWaterVsSlotAddClipW + 1u) * kXenosAluSlotBytes <= kWaterVsUcodeSize);
static_assert((kWaterPsSlotDivideUv + 1u) * kXenosAluSlotBytes <= kWaterPsUcodeSize);
static_assert(kWaterPsConst255YOffset + sizeof(uint32_t) <= kWaterPsHeaderSize);

// SHA-256 digests of the unmodified retail DOA4 water VS (0x8215EEF8, 0x2E0 B) and PS (0x8215F1D8, 0x3A0 B).
// Used solely to verify the loaded guest image before deriving patched shaders; zero retail bytes are stored.
inline constexpr std::array<uint8_t, 32> kRetailWaterVsSha256 = {
    0xae, 0x03, 0x48, 0x10, 0x0f, 0x5f, 0xac, 0xf4, 0xbf, 0x24, 0xe8, 0xe9, 0xd0, 0xc9, 0x39, 0x07,
    0xeb, 0x9c, 0x20, 0x2d, 0xdc, 0xb4, 0xe5, 0x35, 0x14, 0x08, 0x85, 0x85, 0x59, 0xbb, 0x88, 0x1d,
};
inline constexpr std::array<uint8_t, 32> kRetailWaterPsSha256 = {
    0x5e, 0xdc, 0x5f, 0xc1, 0xc1, 0xf9, 0x0e, 0x33, 0x57, 0xe2, 0x4e, 0x63, 0x31, 0x67, 0x40, 0x34,
    0xdd, 0x97, 0x4e, 0xb3, 0x75, 0x26, 0x63, 0xb5, 0x18, 0xb2, 0x7d, 0x09, 0x7a, 0x3f, 0x26, 0x68,
};

inline constexpr uint32_t ReadBe32(std::span<const uint8_t> buf, std::size_t off) noexcept {
  return (uint32_t(buf[off]) << 24) | (uint32_t(buf[off + 1u]) << 16) |
         (uint32_t(buf[off + 2u]) << 8) | uint32_t(buf[off + 3u]);
}

inline constexpr void WriteBe32(std::span<uint8_t> buf, std::size_t off, uint32_t val) noexcept {
  buf[off] = uint8_t(val >> 24);
  buf[off + 1u] = uint8_t(val >> 16);
  buf[off + 2u] = uint8_t(val >> 8);
  buf[off + 3u] = uint8_t(val);
}

// Encodes a 4-component Xenos component-relative ALU source swizzle (c0..c3 in 0=x..3=w).
inline constexpr uint32_t EncodeXenosSwizzle4(uint32_t c0, uint32_t c1, uint32_t c2,
                                              uint32_t c3) noexcept {
  return (((c0 - 0u) & 3u) << 0) | (((c1 - 1u) & 3u) << 2) |
         (((c2 - 2u) & 3u) << 4) | (((c3 - 3u) & 3u) << 6);
}

inline constexpr uint32_t kSwizXYZW = EncodeXenosSwizzle4(0u, 1u, 2u, 3u);  // 0x00
inline constexpr uint32_t kSwizXXXX = EncodeXenosSwizzle4(0u, 0u, 0u, 0u);  // 0x6C
inline constexpr uint32_t kSwizYYYY = EncodeXenosSwizzle4(1u, 1u, 1u, 1u);  // 0xB1
inline constexpr uint32_t kSwizWWWW = EncodeXenosSwizzle4(3u, 3u, 3u, 3u);  // 0x1B
inline constexpr uint32_t kSwizYZZZ = EncodeXenosSwizzle4(1u, 2u, 2u, 2u);  // 0xC5
inline constexpr uint32_t kSwizZZZW = EncodeXenosSwizzle4(2u, 2u, 2u, 3u);  // 0x06
inline constexpr uint32_t kSwizXYYY = EncodeXenosSwizzle4(0u, 1u, 1u, 1u);  // 0xB0

// Xenos ALU opcodes (matching rex::xenos::ucode::AluVectorOpcode / AluScalarOpcode).
inline constexpr uint32_t kAluVecAdd = 0u;
inline constexpr uint32_t kAluVecMul = 1u;
inline constexpr uint32_t kAluVecMax = 2u;
inline constexpr uint32_t kAluVecMad = 11u;
inline constexpr uint32_t kAluSclRcp = 19u;
inline constexpr uint32_t kAluSclRetainPrev = 50u;

struct XenosAluWords {
  uint32_t d0 = 0;
  uint32_t d1 = 0;
  uint32_t d2 = 0;
};

// Builds a standalone vector ALU instruction with scalar slot set to `retain_prev r0._`.
inline constexpr XenosAluWords MakeVectorAlu(uint32_t vopc,
                                             uint32_t vdst,
                                             uint32_t vmask,
                                             bool s1_temp,
                                             uint32_t s1_reg,
                                             uint32_t s1_swiz,
                                             bool s2_temp,
                                             uint32_t s2_reg,
                                             uint32_t s2_swiz,
                                             bool s3_temp = false,
                                             uint32_t s3_reg = 0u,
                                             uint32_t s3_swiz = 0u) noexcept {
  XenosAluWords w{};
  w.d0 = (vdst & 0x3Fu) | ((vmask & 0xFu) << 16) | (kAluSclRetainPrev << 26);
  w.d1 = (s3_swiz & 0xFFu) | ((s2_swiz & 0xFFu) << 8) | ((s1_swiz & 0xFFu) << 16);
  w.d2 = (s3_reg & 0xFFu) | ((s2_reg & 0xFFu) << 8) | ((s1_reg & 0xFFu) << 16) |
         ((vopc & 0x1Fu) << 24) | (uint32_t(s3_temp) << 29) | (uint32_t(s2_temp) << 30) |
         (uint32_t(s1_temp) << 31);
  return w;
}

// Replaces only the vector-ALU fields of an existing non-export Xenos ALU slot while preserving all
// scalar-ALU fields (opcode, dest, mask, src3) and control bits verbatim. Precondition: `s1_temp`
// and `s2_temp` are temp registers (or compatible with the scalar slot's shared abs/rel-const bits).
inline constexpr XenosAluWords PatchVectorHalfPreservingScalar(XenosAluWords orig,
                                                               uint32_t vopc,
                                                               uint32_t vdst,
                                                               uint32_t vmask,
                                                               bool s1_temp,
                                                               uint32_t s1_reg,
                                                               uint32_t s1_swiz,
                                                               bool s2_temp,
                                                               uint32_t s2_reg,
                                                               uint32_t s2_swiz) noexcept {
  XenosAluWords w = orig;
  // Clear vdst[5:0], vdst_rel[6], vmask[19:16], vclamp[24]; keep everything else (scalar half).
  w.d0 = (w.d0 & ~0x010F007Fu) | (vdst & 0x3Fu) | ((vmask & 0xFu) << 16);
  // Clear s1_swiz[23:16], s2_swiz[15:8], s1_neg[26], s2_neg[25]; keep s3_swiz/neg and pred/const bits.
  w.d1 = (w.d1 & ~0x06FFFF00u) | ((s2_swiz & 0xFFu) << 8) | ((s1_swiz & 0xFFu) << 16);
  // Clear s1_reg[23:16], s2_reg[15:8], vopc[28:24], s2_sel[30], s1_sel[31]; keep s3_reg[7:0], s3_sel[29].
  w.d2 = (w.d2 & ~0xDF000000u & ~0x00FFFF00u) | ((s2_reg & 0xFFu) << 8) |
         ((s1_reg & 0xFFu) << 16) | ((vopc & 0x1Fu) << 24) | (uint32_t(s2_temp) << 30) |
         (uint32_t(s1_temp) << 31);
  return w;
}

// Replaces only the scalar-ALU fields of an existing 2-operand vector ALU slot (whose src3 is unused)
// while preserving all vector-ALU fields verbatim.
inline constexpr XenosAluWords PatchScalarHalfPreservingVector(XenosAluWords orig,
                                                               uint32_t sopc,
                                                               uint32_t sdst,
                                                               uint32_t smask,
                                                               bool s3_temp,
                                                               uint32_t s3_reg,
                                                               uint32_t s3_swiz) noexcept {
  XenosAluWords w = orig;
  // Clear sdst[13:8], sdst_rel[14], smask[23:20], sclamp[25], sopc[31:26]; keep vector half.
  w.d0 = (w.d0 & ~0xFEF07F00u) | ((sdst & 0x3Fu) << 8) | ((smask & 0xFu) << 20) |
         ((sopc & 0x3Fu) << 26);
  // Clear s3_swiz[7:0], s3_neg[24]; keep s1/s2 swizzles, negs, pred/const bits.
  w.d1 = (w.d1 & ~0x010000FFu) | (s3_swiz & 0xFFu);
  // Clear s3_reg[7:0], s3_sel[29]; keep s1/s2 regs/sels and vopc.
  w.d2 = (w.d2 & ~0x200000FFu) | (s3_reg & 0xFFu) | (uint32_t(s3_temp) << 29);
  return w;
}

inline constexpr XenosAluWords ReadAluSlot(std::span<const uint8_t> blob,
                                           uint32_t hdr_size,
                                           uint32_t slot) noexcept {
  const std::size_t off = std::size_t(hdr_size) + std::size_t(slot) * kXenosAluSlotBytes;
  return {ReadBe32(blob, off), ReadBe32(blob, off + 4u), ReadBe32(blob, off + 8u)};
}

inline constexpr void WriteAluSlot(std::span<uint8_t> blob,
                                   uint32_t hdr_size,
                                   uint32_t slot,
                                   XenosAluWords w) noexcept {
  const std::size_t off = std::size_t(hdr_size) + std::size_t(slot) * kXenosAluSlotBytes;
  WriteBe32(blob, off, w.d0);
  WriteBe32(blob, off + 4u, w.d1);
  WriteBe32(blob, off + 8u, w.d2);
}

// Applies the projective-UV edits in place to an already-validated water VS container (0x2E0 B).
inline bool PatchWaterVertexShaderInPlace(std::span<uint8_t> blob) noexcept {
  if (blob.size() != kWaterVsTotalSize) return false;
  if (ReadBe32(blob, 4u) != kWaterVsHeaderSize || ReadBe32(blob, 8u) != kWaterVsUcodeSize) {
    return false;
  }

  // Slot 22: preserve retail scalar `addsc0 r0.x, c107.z, r0.y`; write `max r4.___w, r2.wwww, r2.wwww`.
  const XenosAluWords s22 = ReadAluSlot(blob, kWaterVsHeaderSize, kWaterVsSlotSaveClipW);
  WriteAluSlot(blob, kWaterVsHeaderSize, kWaterVsSlotSaveClipW,
               PatchVectorHalfPreservingScalar(s22, kAluVecMax, 4u, 0b1000u,
                                               true, 2u, kSwizWWWW, true, 2u, kSwizWWWW));

  // Slot 25: expand `max o3.xyz0, r4.xyzz, r4.xyzz` -> `max o3.xyzw, r4.xyzw, r4.xyzw` (export clip.w in o3.w).
  XenosAluWords s25 = ReadAluSlot(blob, kWaterVsHeaderSize, kWaterVsSlotExportO3);
  s25.d0 = (s25.d0 & ~((1u << 14) | (0xFu << 20))) | (0xFu << 16);  // clear sdst_rel & smask, set vmask = xyzw
  s25.d1 = (s25.d1 & ~0x00FFFF00u) | (kSwizXYZW << 8) | (kSwizXYZW << 16);
  WriteAluSlot(blob, kWaterVsHeaderSize, kWaterVsSlotExportO3, s25);

  // Slot 27: remove vertex-stage `rcp r0.x, r2.w` -> clean default NOP `max r0._, r0, r0`.
  WriteAluSlot(blob, kWaterVsHeaderSize, kWaterVsSlotDropRcp,
               MakeVectorAlu(kAluVecMax, 0u, 0u, true, 0u, kSwizXYZW, true, 0u, kSwizXYZW));

  // Slot 28: replace `mad r0.xy__, r2.yzzz, r0.xxxx, c255.yyyy` with `add r0.xy__, r2.yzzz, r2.wwww`.
  // Slot 29 (`mul o1.xy__, r0.xyyy, c255.zzzz`) is unchanged and exports `0.5 * (clip.xy + clip.w)`.
  WriteAluSlot(blob, kWaterVsHeaderSize, kWaterVsSlotAddClipW,
               MakeVectorAlu(kAluVecAdd, 0u, 0b0011u, true, 2u, kSwizYZZZ, true, 2u, kSwizWWWW));
  return true;
}

// Applies the projective-UV edits in place to an already-validated water PS container (0x3A0 B).
inline bool PatchWaterPixelShaderInPlace(std::span<uint8_t> blob) noexcept {
  if (blob.size() != kWaterPsTotalSize) return false;
  if (ReadBe32(blob, 4u) != kWaterPsHeaderSize || ReadBe32(blob, 8u) != kWaterPsUcodeSize) {
    return false;
  }

  // Default constant c255.y (unused in retail PS; only c255.x = 0.0 is read) -> 2.0f for 2*x - 1 ripple unpack.
  WriteBe32(blob, kWaterPsConst255YOffset, kFloatTwoBits);

  // Slot 6: preserve retail vector `add r5, r0.yyzz, c254.xyyx`; add scalar `rcp r3.___w, r3.w` (1 / clip.w).
  const XenosAluWords s6 = ReadAluSlot(blob, kWaterPsHeaderSize, kWaterPsSlotRcpClipW);
  WriteAluSlot(blob, kWaterPsHeaderSize, kWaterPsSlotRcpClipW,
               PatchScalarHalfPreservingVector(s6, kAluSclRcp, 3u, 0b1000u, true, 3u, kSwizWWWW));

  // Slot 7: fold retail slots 7+8 (`r1.zw = 2 * r1.zw - 1`) into one `mad r1.__zw, r1.zzzw, c255.yyyy, c254.xxxx`.
  WriteAluSlot(blob, kWaterPsHeaderSize, kWaterPsSlotRippleMad,
               MakeVectorAlu(kAluVecMad, 1u, 0b1100u,
                             true, 1u, kSwizZZZW,
                             false, 255u, kSwizYYYY,
                             false, 254u, kSwizXXXX));

  // Slot 8: projective divide `mul r1.xy__, r1.xyyy, r3.wwww` -> exact `0.5 * (clip.xy / clip.w) + 0.5`.
  WriteAluSlot(blob, kWaterPsHeaderSize, kWaterPsSlotDivideUv,
               MakeVectorAlu(kAluVecMul, 1u, 0b0011u, true, 1u, kSwizXYYY, true, 3u, kSwizWWWW));
  return true;
}

// Verifies the loaded retail water VS blob by SHA-256 and derives the patched projective-UV VS blob.
// Returns an empty vector if the image bytes do not match retail DOA4 (caller keeps the native shader).
inline std::vector<uint8_t> DeriveProjectiveWaterVertexShader(std::span<const uint8_t> retail_blob) {
  if (retail_blob.size() != kWaterVsTotalSize) return {};
  if (doa4::Sha256(retail_blob) != kRetailWaterVsSha256) return {};
  std::vector<uint8_t> out(retail_blob.begin(), retail_blob.end());
  if (!PatchWaterVertexShaderInPlace(out)) return {};
  return out;
}

// Verifies the loaded retail water PS blob by SHA-256 and derives the patched projective-UV PS blob.
// Returns an empty vector if the image bytes do not match retail DOA4 (caller keeps the native shader).
inline std::vector<uint8_t> DeriveProjectiveWaterPixelShader(std::span<const uint8_t> retail_blob) {
  if (retail_blob.size() != kWaterPsTotalSize) return {};
  if (doa4::Sha256(retail_blob) != kRetailWaterPsSha256) return {};
  std::vector<uint8_t> out(retail_blob.begin(), retail_blob.end());
  if (!PatchWaterPixelShaderInPlace(out)) return {};
  return out;
}

inline constexpr bool ShouldOverrideReflectionAddress(uint32_t water_addr,
                                                      uint32_t water_ready,
                                                      uint32_t device_addr) noexcept {
  return water_addr != 0u && water_ready != 0u && device_addr != 0u;
}

template <typename AnnounceFn>
class SuppressRecordingGuard {
 public:
  SuppressRecordingGuard(uint8_t* recording_byte, AnnounceFn announce) noexcept(
      std::is_nothrow_move_constructible_v<AnnounceFn> &&
      std::is_nothrow_invocable_v<AnnounceFn&, uint8_t*, std::size_t>)
      : ptr_(recording_byte),
        saved_(recording_byte ? *recording_byte : 0u),
        announce_(std::move(announce)) {
    if (ptr_ && saved_ != 0u) {
      announce_(ptr_, std::size_t{1});
      *ptr_ = 0u;
    }
  }
  ~SuppressRecordingGuard() noexcept {
    if (ptr_ && saved_ != 0u) {
      announce_(ptr_, std::size_t{1});
      *ptr_ = saved_;
    }
  }
  SuppressRecordingGuard(const SuppressRecordingGuard&) = delete;
  SuppressRecordingGuard& operator=(const SuppressRecordingGuard&) = delete;

  uint8_t saved() const noexcept { return saved_; }

 private:
  uint8_t* ptr_;
  uint8_t saved_;
  AnnounceFn announce_;
};

inline constexpr bool ShouldRedirectWaterResolveTarget(bool pass_active,
                                                       uint32_t pass_obj_addr,
                                                       uint32_t xpr_tex_addr,
                                                       uint32_t hires_tex_addr) noexcept {
  return pass_active && pass_obj_addr == kMirrorPassObjAddr && xpr_tex_addr != 0u &&
         hires_tex_addr != 0u;
}

inline constexpr bool ShouldRedirectWaterBindTexture(uint32_t requested_tex_addr,
                                                     uint32_t last_replaced_xpr_tex_addr,
                                                     uint32_t hires_tex_addr) noexcept {
  return requested_tex_addr != 0u && requested_tex_addr == last_replaced_xpr_tex_addr &&
         hires_tex_addr != 0u;
}

// Shared pure helpers for temporarily swapping the 16-byte (width, height, depth_rt, color_rt) block
// at 0x82E6EE10 + 0x10..+0x1F to the dedicated high-resolution water reflection targets and restoring
// the exact retail 16 bytes before returning so guest .data is bit-identical at every frame boundary /
// rollback snapshot.
template <typename AnnounceFn>
inline bool EngageHiResReflectionPassFields(uint8_t* mirror_pass_fields,
                                            uint32_t hires_extent,
                                            uint32_t hires_depth_rt,
                                            uint32_t hires_color_rt,
                                            bool* active_flag,
                                            std::array<uint8_t, kMirrorPassPatchBytes>* saved_out,
                                            AnnounceFn&& announce) noexcept(
    std::is_nothrow_invocable_v<AnnounceFn, uint8_t*, std::size_t>) {
  if (!mirror_pass_fields || !active_flag || !saved_out || *active_flag || hires_extent == 0u ||
      hires_depth_rt == 0u || hires_color_rt == 0u) {
    return false;
  }
  for (std::size_t i = 0u; i < kMirrorPassPatchBytes; ++i) {
    (*saved_out)[i] = mirror_pass_fields[i];
  }
  announce(mirror_pass_fields, kMirrorPassPatchBytes);
  std::span<uint8_t> dst(mirror_pass_fields, kMirrorPassPatchBytes);
  WriteBe32(dst, 0u, hires_extent);
  WriteBe32(dst, 4u, hires_extent);
  WriteBe32(dst, 8u, hires_depth_rt);
  WriteBe32(dst, 12u, hires_color_rt);
  *active_flag = true;
  return true;
}

template <typename AnnounceFn>
inline void RestoreHiResReflectionPassFields(uint8_t* mirror_pass_fields,
                                             const std::array<uint8_t, kMirrorPassPatchBytes>& saved,
                                             bool* active_flag,
                                             AnnounceFn&& announce) noexcept(
    std::is_nothrow_invocable_v<AnnounceFn, uint8_t*, std::size_t>) {
  if (!mirror_pass_fields || !active_flag) return;
  *active_flag = false;
  announce(mirror_pass_fields, kMirrorPassPatchBytes);
  for (std::size_t i = 0u; i < kMirrorPassPatchBytes; ++i) {
    mirror_pass_fields[i] = saved[i];
  }
}

// Re-entrant, exception-safe RAII wrapper over EngageHiResReflectionPassFields / RestoreHiResReflectionPassFields.
template <typename AnnounceFn>
class HiResReflectionPassGuard {
 public:
  HiResReflectionPassGuard(uint8_t* mirror_pass_fields,
                           uint32_t hires_extent,
                           uint32_t hires_depth_rt,
                           uint32_t hires_color_rt,
                           bool* active_flag,
                           AnnounceFn announce) noexcept(
      std::is_nothrow_move_constructible_v<AnnounceFn> &&
      std::is_nothrow_invocable_v<AnnounceFn&, uint8_t*, std::size_t>)
      : ptr_(mirror_pass_fields),
        active_flag_(active_flag),
        announce_(std::move(announce)) {
    engaged_ = EngageHiResReflectionPassFields(ptr_, hires_extent, hires_depth_rt, hires_color_rt,
                                               active_flag_, &saved_, announce_);
  }

  ~HiResReflectionPassGuard() noexcept {
    if (!engaged_) return;
    RestoreHiResReflectionPassFields(ptr_, saved_, active_flag_, announce_);
  }

  HiResReflectionPassGuard(const HiResReflectionPassGuard&) = delete;
  HiResReflectionPassGuard& operator=(const HiResReflectionPassGuard&) = delete;

  bool engaged() const noexcept { return engaged_; }

 private:
  uint8_t* ptr_ = nullptr;
  bool* active_flag_ = nullptr;
  AnnounceFn announce_;
  std::array<uint8_t, kMirrorPassPatchBytes> saved_{};
  bool engaged_ = false;
};

template <typename SetSamplerFn, typename AnnounceFn>
bool ApplyReflectionMirrorOverride(uint32_t water_addr,
                                   uint32_t water_ready,
                                   uint32_t device_addr,
                                   uint8_t* recording_byte,
                                   SetSamplerFn&& set_sampler,
                                   AnnounceFn&& announce) {
  if (!ShouldOverrideReflectionAddress(water_addr, water_ready, device_addr)) {
    return false;
  }
  SuppressRecordingGuard<std::decay_t<AnnounceFn>> guard(
      recording_byte, std::forward<AnnounceFn>(announce));
  set_sampler(kReflectionSamplerStage, kSamplerAddressUOffset, kAddressModeMirror);
  set_sampler(kReflectionSamplerStage, kSamplerAddressVOffset, kAddressModeMirror);
  return true;
}

}  // namespace doa4::water_reflection_edge
