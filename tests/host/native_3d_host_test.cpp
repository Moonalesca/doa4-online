// Host test for src/render/doa4_native_3d.h (pure 3D offsets, state decoders, index/rect
// expanders, vertex decl hashing, buffer coalescing, and 3D frame command PODs).
// Built and run by run_native_3d_test.bat (pure game-only, POSIX-compatible).

#include "render/doa4_native_3d.h"
#include "render/doa4_native_capture.h"

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using doa4::native_render::AppendEvictions;
using doa4::native_render::ApplyBufVersion;
using doa4::native_render::BackendEvictionFeedback;
using doa4::native_render::BufferArenaAlloc;
using doa4::native_render::BufferUploadCmd;
using doa4::native_render::BuildAutoIndexList;
using doa4::native_render::CaptureTelemetry;
using doa4::native_render::CoalesceBufferUploads;
using doa4::native_render::ComputeNativeAvgKbPerFrame;
using doa4::native_render::ComputeNativeExecCpuMs;
using doa4::native_render::DecodeDepthStencilState;
using doa4::native_render::DecodeRasterizerState;
using doa4::native_render::DecodeTextureExpAdjustScale;
using doa4::native_render::DecodeXenosSurfaceFormat;
using doa4::native_render::Draw3DCmd;
using doa4::native_render::Draw3DTexBinding;
using doa4::native_render::Draw3DVfSlot;
using doa4::native_render::EnqueueFrameEvictions;
using doa4::native_render::EvictResourceCmd;
using doa4::native_render::ExpandGuestIndicesToNativeList;
using doa4::native_render::ExpandRectListRawVertices;
using doa4::native_render::FrameEvictionQueues;
using doa4::native_render::GuestPageValidationCache;
using doa4::native_render::GuestVaToPhys;
using doa4::native_render::GuestVertexDeclKey;
using doa4::native_render::GuestVertexElement;
using doa4::native_render::kDevIndexBufferOffset;
using doa4::native_render::kDevPaClVteCntlOffset;
using doa4::native_render::kDevPaSuPolyOffsetBackOffsetOffset;
using doa4::native_render::kDevPaSuPolyOffsetBackScaleOffset;
using doa4::native_render::kDevPaSuPolyOffsetFrontScaleOffset;
using doa4::native_render::kDevPaSuVtxCntlOffset;
using doa4::native_render::kDevPsBoolConstantsOffset;
using doa4::native_render::kDevPsConstantsOffset;
using doa4::native_render::kDevPsIntConstantsOffset;
using doa4::native_render::kDevRbBcControlOffset;
using doa4::native_render::kDevRbColorInfoOffset;
using doa4::native_render::kDevRbDepthControlOffset;
using doa4::native_render::kDevRbDepthInfoOffset;
using doa4::native_render::kDevRbStencilRefMaskBfOffset;
using doa4::native_render::kDevRbStencilRefMaskOffset;
using doa4::native_render::kDevRecordFlagsOffset;
using doa4::native_render::kDevStreamsOffset;
using doa4::native_render::kDevStreamStridesOffset;
using doa4::native_render::kDevTilingHeightOffset;
using doa4::native_render::kDevTilingWidthOffset;
using doa4::native_render::kDevVertexDeclOffset;
using doa4::native_render::kDevVertexFetchOffset;
using doa4::native_render::kDevVgtIndxOffset;
using doa4::native_render::kDevVgtMultiPrimResetOffset;
using doa4::native_render::kDevVsBoolConstantsOffset;
using doa4::native_render::kDevVsIntConstantsOffset;
using doa4::native_render::kPrimLineList;
using doa4::native_render::kPrimLineLoop;
using doa4::native_render::kPrimLineStrip;
using doa4::native_render::kPrimPointList;
using doa4::native_render::kPrimQuadList;
using doa4::native_render::kPrimQuadStrip;
using doa4::native_render::kPrimRectList;
using doa4::native_render::kPrimTriangleFan;
using doa4::native_render::kPrimTriangleList;
using doa4::native_render::kPrimTriangleStrip;
using doa4::native_render::kResCommonOffset;
using doa4::native_render::kResTypeIb;
using doa4::native_render::kResTypeMask;
using doa4::native_render::kResTypeTex;
using doa4::native_render::kResTypeVb;
using doa4::native_render::kXenosDepthBiasUnorm24Factor;
using doa4::native_render::LruEvictCandidate;
using doa4::native_render::Native3DFrameData;
using doa4::native_render::NativeBufferArena;
using doa4::native_render::NativeCmdEntry;
using doa4::native_render::NativeCmdType;
using doa4::native_render::NativeDepthStencilKey;
using doa4::native_render::NativeFrameBundle;
using doa4::native_render::NativeFrameTimingWindow;
using doa4::native_render::NativePrimTopology;
using doa4::native_render::NativeRasterizerKey;
using doa4::native_render::NativeSamplerKey;
using doa4::native_render::NativeTextureDimension;
using doa4::native_render::NativeTextureFormat;
using doa4::native_render::NativeTimingWindowSnapshot;
using doa4::native_render::PackTexBorderFlags;
using doa4::native_render::PhysicalDirtyPageTracker;
using doa4::native_render::PhysSpanMask512;
using doa4::native_render::ResolveCmd;
using doa4::native_render::ResolveGuestTextureSwizzleAndSigns;
using doa4::native_render::ResolveRtAliasSwizzleAndSigns;
using doa4::native_render::ScaleXenosDepthBiasConstantUnorm24;
using doa4::native_render::SelectLruEvictions;
using doa4::native_render::SetDepthStencilCmd;
using doa4::native_render::SetRenderTargetCmd;
using doa4::native_render::SnapshotBeFloatsIfChanged;
using doa4::native_render::TextureUploadCmd;

// Compile-time offset and constexpr verification.
static_assert(kDevVertexFetchOffset == 0x06F0u);
static_assert(kDevPsConstantsOffset == 0x1780u);
static_assert(kDevVsBoolConstantsOffset == 0x2780u);
static_assert(kDevPsBoolConstantsOffset == 0x2790u);
static_assert(kDevVsIntConstantsOffset == 0x27A0u);
static_assert(kDevPsIntConstantsOffset == 0x27E0u);
static_assert(kDevRbBcControlOffset == 0x28A0u);
static_assert(kDevRecordFlagsOffset == 0x28C0u);
static_assert(kDevVertexDeclOffset == 0x2C90u);
static_assert(kDevRbColorInfoOffset == 0x2CC4u);
static_assert(kDevRbDepthInfoOffset == 0x2CC8u);
static_assert(kDevVgtIndxOffset == 0x2D14u);
static_assert(kDevVgtMultiPrimResetOffset == 0x2D18u);
static_assert(kDevRbStencilRefMaskBfOffset == 0x2D3Cu);
static_assert(kDevRbStencilRefMaskOffset == 0x2D40u);
static_assert(kDevRbDepthControlOffset == 0x2D74u);
static_assert(kDevPaClVteCntlOffset == 0x2D8Cu);
static_assert(kDevPaSuVtxCntlOffset == 0x2E00u);
static_assert(kDevPaSuPolyOffsetFrontScaleOffset == 0x2E90u);
static_assert(kDevPaSuPolyOffsetBackScaleOffset == 0x2E98u);
static_assert(kDevPaSuPolyOffsetBackOffsetOffset == 0x2E9Cu);
static_assert(kDevIndexBufferOffset == 0x30F4u);
static_assert(kDevStreamsOffset == 0x310Cu);
static_assert(kDevStreamStridesOffset == 0x3190u);
static_assert(kDevTilingWidthOffset == 0x34A4u);
static_assert(kDevTilingHeightOffset == 0x34A8u);
static_assert(kResCommonOffset == 0x00u);
static_assert(kResTypeMask == 0x70000u);
static_assert(kResTypeVb == 0x10000u);
static_assert(kResTypeIb == 0x20000u);
static_assert(kResTypeTex == 0x30000u);

static_assert(GuestVaToPhys(0xA0123456u) == 0x00123456u);
static_assert(GuestVaToPhys(0xC0ABCDEFu) == 0x00ABCDEFu);
static_assert(GuestVaToPhys(0xE0001000u) == 0x00002000u);
static_assert(GuestVaToPhys(0x00050000u) == 0x00050000u);

constexpr bool ApproxEq(float a, float b, float eps = 1e-5f) noexcept {
  const float d = a - b;
  return d >= -eps && d <= eps;
}

void AppendBeU16(std::vector<uint8_t>& buf, uint16_t v) {
  buf.push_back(static_cast<uint8_t>((v >> 8u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>(v & 0xFFu));
}

void AppendBeU32(std::vector<uint8_t>& buf, uint32_t v) {
  buf.push_back(static_cast<uint8_t>((v >> 24u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>((v >> 16u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>((v >> 8u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>(v & 0xFFu));
}

void AppendBeF32(std::vector<uint8_t>& buf, float f) {
  AppendBeU32(buf, std::bit_cast<uint32_t>(f));
}

float ReadBeF32(const uint8_t* p) {
  const uint32_t u = (static_cast<uint32_t>(p[0]) << 24u) |
                     (static_cast<uint32_t>(p[1]) << 16u) |
                     (static_cast<uint32_t>(p[2]) << 8u) | static_cast<uint32_t>(p[3]);
  return std::bit_cast<float>(u);
}

void TestGuestVaToPhys() {
  CHECK(GuestVaToPhys(0xA0123456u) == 0x00123456u);
  CHECK(GuestVaToPhys(0xC0ABCDEFu) == 0x00ABCDEFu);
  CHECK(GuestVaToPhys(0xE0001000u) == 0x00002000u);
  CHECK(GuestVaToPhys(0x00050000u) == 0x00050000u);
}

void TestDecodeDepthStencilState() {
  // has_depth_target == false forces both depth and stencil disabled.
  {
    const NativeDepthStencilKey k = DecodeDepthStencilState(0xFFFFFFFFu, 0x00112233u, 0x00445566u, false);
    CHECK(!k.enable_depth_test);
    CHECK(!k.enable_depth_write);
    CHECK(!k.enable_stencil_test);
  }

  // Z enable + write + LESS (1), LESSEQUAL (3), GREATER (4), ALWAYS (7).
  for (uint32_t zfunc : {1u, 3u, 4u, 7u}) {
    const uint32_t dc = (1u << 1u) | (1u << 2u) | (zfunc << 4u);
    const NativeDepthStencilKey k = DecodeDepthStencilState(dc, 0u, 0u, true);
    CHECK(k.enable_depth_test);
    CHECK(k.enable_depth_write);
    CHECK(k.depth_func == zfunc);
    CHECK(!k.enable_stencil_test);
  }

  // Z disabled with z_write bit set forces enable_depth_write == false.
  {
    const uint32_t dc = (1u << 2u) | (3u << 4u);
    const NativeDepthStencilKey k = DecodeDepthStencilState(dc, 0u, 0u, true);
    CHECK(!k.enable_depth_test);
    CHECK(!k.enable_depth_write);
  }

  // BACKFACE_ENABLE == 1: distinct front and back stencil ops, masks, and ref.
  {
    const uint32_t dc =
        (1u << 0u) |   // stencil_enable
        (1u << 1u) |   // z_enable
        (3u << 4u) |   // zfunc = LESSEQUAL
        (1u << 7u) |   // backface_enable
        (2u << 8u) |   // front func = EQUAL
        (1u << 11u) |  // front fail = ZERO
        (2u << 14u) |  // front zpass = REPLACE
        (3u << 17u) |  // front zfail = INC_CLAMP
        (5u << 20u) |  // back func = NOTEQUAL
        (4u << 23u) |  // back fail = DEC_CLAMP
        (5u << 26u) |  // back zpass = INVERT
        (6u << 29u);   // back zfail = INC_WRAP
    const uint32_t ref_front = 0x00A53C7Eu;  // writeMask=0xA5, readMask=0x3C, ref=0x7E
    const uint32_t ref_back = 0x005AC319u;   // writeMask=0x5A, readMask=0xC3, ref=0x19
    const NativeDepthStencilKey k = DecodeDepthStencilState(dc, ref_front, ref_back, true);
    CHECK(k.enable_depth_test);
    CHECK(!k.enable_depth_write);
    CHECK(k.depth_func == 3u);
    CHECK(k.enable_stencil_test);
    CHECK(k.front_stencil_func == 2u);
    CHECK(k.front_fail_op == 1u);
    CHECK(k.front_pass_op == 2u);
    CHECK(k.front_depth_fail_op == 3u);
    CHECK(k.stencil_ref == 0x7Eu);
    CHECK(k.stencil_compare_mask == 0x3Cu);
    CHECK(k.stencil_write_mask == 0xA5u);
    CHECK(k.back_stencil_func == 5u);
    CHECK(k.back_fail_op == 4u);
    CHECK(k.back_pass_op == 5u);
    CHECK(k.back_depth_fail_op == 6u);
    CHECK(k.back_stencil_ref == 0x19u);
    CHECK(k.back_stencil_compare_mask == 0xC3u);
    CHECK(k.back_stencil_write_mask == 0x5Au);
  }

  // BACKFACE_ENABLE == 0 mirrors front stencil ops, masks, and ref onto back.
  {
    const uint32_t dc =
        (1u << 0u) |   // stencil_enable
        (0u << 7u) |   // backface_enable = 0
        (3u << 8u) |   // front func = LESSEQUAL
        (1u << 11u) |  // front fail
        (2u << 14u) |  // front zpass
        (7u << 17u) |  // front zfail
        (5u << 20u) |  // ignored back func
        (6u << 23u) |  // ignored back fail
        (4u << 26u) |  // ignored back zpass
        (3u << 29u);   // ignored back zfail
    const uint32_t ref_front = 0x00F0AA12u;
    const uint32_t ref_back = 0x000F5599u;
    const NativeDepthStencilKey k = DecodeDepthStencilState(dc, ref_front, ref_back, true);
    CHECK(k.back_stencil_func == 3u);
    CHECK(k.back_fail_op == 1u);
    CHECK(k.back_pass_op == 2u);
    CHECK(k.back_depth_fail_op == 7u);
    CHECK(k.back_stencil_ref == 0x12u);
    CHECK(k.back_stencil_compare_mask == 0xAAu);
    CHECK(k.back_stencil_write_mask == 0xF0u);
  }
}

void TestDecodeRasterizerState() {
  // Cull none, CCW, solid, no bias, depth clip enabled.
  {
    const NativeRasterizerKey r = DecodeRasterizerState(0u, 16.0f, 2.0f, false);
    CHECK(r.cull_mode == 0u);
    CHECK(!r.front_face_cw);
    CHECK(!r.fill_wireframe);
    CHECK(!r.enable_depth_bias);
    CHECK(ApproxEq(r.slope_scale_depth_bias, 0.0f));
    CHECK(ApproxEq(r.depth_bias_constant, 0.0f));
    CHECK(r.enable_depth_clip);
  }

  // Cull front, CW, dual-mode wireframe on back face, front poly offset ignored when front culled,
  // clip_disable.
  {
    const uint32_t cntl =
        (1u << 0u) |   // cull_front
        (1u << 2u) |   // face = CW
        (1u << 3u) |   // poly_mode = kDualMode
        (2u << 5u) |   // front = triangles
        (1u << 8u) |   // back = lines (wireframe)
        (1u << 11u);   // poly_offset_front_enable (ignored because front faces are culled)
    const NativeRasterizerKey r = DecodeRasterizerState(cntl, 16.0f, 3.5f, true);
    CHECK(r.cull_mode == 1u);
    CHECK(r.front_face_cw);
    CHECK(r.fill_wireframe);
    CHECK(!r.enable_depth_bias);
    CHECK(ApproxEq(r.slope_scale_depth_bias, 0.0f));
    CHECK(ApproxEq(r.depth_bias_constant, 0.0f));
    CHECK(!r.enable_depth_clip);
  }

  // Cull back, CW, front_scale = 16.0f -> 1.0f, clip_disable.
  {
    const uint32_t cntl =
        (1u << 1u) |   // cull_back
        (1u << 2u) |   // face = CW
        (1u << 11u);   // poly_offset_front_enable
    const NativeRasterizerKey r = DecodeRasterizerState(cntl, 16.0f, 3.5f, true);
    CHECK(r.cull_mode == 2u);
    CHECK(r.front_face_cw);
    CHECK(!r.fill_wireframe);
    CHECK(r.enable_depth_bias);
    CHECK(ApproxEq(r.slope_scale_depth_bias, 1.0f));
    CHECK(ApproxEq(r.depth_bias_constant, 3.5f));
    CHECK(!r.enable_depth_clip);
  }

  // Cull both front and back disables depth bias even when both bits 11 and 12 are set.
  {
    const uint32_t cntl = (1u << 0u) | (1u << 1u) | (1u << 11u) | (1u << 12u);
    const NativeRasterizerKey r = DecodeRasterizerState(cntl, 16.0f, 3.5f, false, 32.0f, 1.5f);
    CHECK(r.cull_mode == 3u);
    CHECK(!r.enable_depth_bias);
  }

  // Cull back, CCW, poly_mode = 2 (triangles, ignores ptype fields).
  {
    const uint32_t cntl =
        (1u << 1u) |  // cull_back
        (2u << 3u) |  // poly_mode = 2 (not kDualMode)
        (1u << 5u);   // ignored front = lines
    const NativeRasterizerKey r = DecodeRasterizerState(cntl, 0.0f, 0.0f, false);
    CHECK(r.cull_mode == 2u);
    CHECK(!r.front_face_cw);
    CHECK(!r.fill_wireframe);
    CHECK(r.enable_depth_clip);
  }

  // Dual-mode front wireframe when cull_mode != front.
  {
    const uint32_t cntl = (1u << 1u) | (1u << 3u) | (1u << 5u) | (2u << 8u);
    const NativeRasterizerKey r = DecodeRasterizerState(cntl, 8.0f, 0.0f, false);
    CHECK(r.cull_mode == 2u);
    CHECK(r.fill_wireframe);
  }

  // Back-face poly offset selection (PA_SU_POLY_OFFSET_BACK_SCALE/OFFSET, bit 12).
  {
    CHECK(kDevPaSuPolyOffsetBackScaleOffset == 0x2E98u);
    CHECK(kDevPaSuPolyOffsetBackOffsetOffset == 0x2E9Cu);

    // cull_front (cull_mode == 1) + back poly offset enabled (bit 12) selects back scale/offset,
    // even if front poly offset (bit 11) is also set.
    const uint32_t cull_front_both = (1u << 0u) | (1u << 11u) | (1u << 12u);
    const NativeRasterizerKey r_bf =
        DecodeRasterizerState(cull_front_both, 16.0f, 1.25f, false, 32.0f, -0.5f);
    CHECK(r_bf.cull_mode == 1u);
    CHECK(r_bf.enable_depth_bias);
    CHECK(ApproxEq(r_bf.slope_scale_depth_bias, 2.0f));
    CHECK(ApproxEq(r_bf.depth_bias_constant, -0.5f));

    // cull_front + ONLY bit 12 enabled selects back scale/offset.
    const uint32_t cull_front_back_only = (1u << 0u) | (1u << 12u);
    const NativeRasterizerKey r_bf_only =
        DecodeRasterizerState(cull_front_back_only, 16.0f, 1.25f, false, 8.0f, 0.25f);
    CHECK(r_bf_only.enable_depth_bias);
    CHECK(ApproxEq(r_bf_only.slope_scale_depth_bias, 0.5f));
    CHECK(ApproxEq(r_bf_only.depth_bias_constant, 0.25f));

    // cull_back (cull_mode == 2) + both bits 11 & 12 selects front scale/offset.
    const uint32_t cull_back_both = (1u << 1u) | (1u << 11u) | (1u << 12u);
    const NativeRasterizerKey r_ff =
        DecodeRasterizerState(cull_back_both, 16.0f, 1.25f, false, 32.0f, -0.5f);
    CHECK(r_ff.cull_mode == 2u);
    CHECK(r_ff.enable_depth_bias);
    CHECK(ApproxEq(r_ff.slope_scale_depth_bias, 1.0f));
    CHECK(ApproxEq(r_ff.depth_bias_constant, 1.25f));

    // cull_back + ONLY bit 12 enabled disables depth bias (back faces are culled).
    const uint32_t cull_back_back_only = (1u << 1u) | (1u << 12u);
    const NativeRasterizerKey r_cb_bo =
        DecodeRasterizerState(cull_back_back_only, 16.0f, 1.25f, false, 32.0f, -0.5f);
    CHECK(!r_cb_bo.enable_depth_bias);

    // cull_none (cull_mode == 0) + ONLY bit 12 enabled selects back scale/offset.
    const uint32_t cull_none_back_only = (1u << 12u);
    const NativeRasterizerKey r_cn_bo =
        DecodeRasterizerState(cull_none_back_only, 16.0f, 1.25f, false, 24.0f, 0.75f);
    CHECK(r_cn_bo.enable_depth_bias);
    CHECK(ApproxEq(r_cn_bo.slope_scale_depth_bias, 1.5f));
    CHECK(ApproxEq(r_cn_bo.depth_bias_constant, 0.75f));

    // cull_none + both bits 11 & 12: uses front when non-zero, falls back to back when front is 0.
    const uint32_t cull_none_both = (1u << 11u) | (1u << 12u);
    const NativeRasterizerKey r_cn_front =
        DecodeRasterizerState(cull_none_both, 16.0f, 0.5f, false, 32.0f, 2.0f);
    CHECK(r_cn_front.enable_depth_bias);
    CHECK(ApproxEq(r_cn_front.slope_scale_depth_bias, 1.0f));
    CHECK(ApproxEq(r_cn_front.depth_bias_constant, 0.5f));

    const NativeRasterizerKey r_cn_fb =
        DecodeRasterizerState(cull_none_both, 0.0f, 0.0f, false, 32.0f, 2.0f);
    CHECK(r_cn_fb.enable_depth_bias);
    CHECK(ApproxEq(r_cn_fb.slope_scale_depth_bias, 2.0f));
    CHECK(ApproxEq(r_cn_fb.depth_bias_constant, 2.0f));

    // poly_offset_para_enable (bit 13) uses front scale/offset.
    const uint32_t para_only = (1u << 13u);
    const NativeRasterizerKey r_para =
        DecodeRasterizerState(para_only, 4.0f, 0.125f, false, 32.0f, 9.0f);
    CHECK(r_para.enable_depth_bias);
    CHECK(ApproxEq(r_para.slope_scale_depth_bias, 0.25f));
    CHECK(ApproxEq(r_para.depth_bias_constant, 0.125f));
  }

  // Constant depth bias ULP scaling for D24_UNORM_S8_UINT (SDK draw_state.h:121,138-148).
  {
    CHECK(kXenosDepthBiasUnorm24Factor == 16777215.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(0.0f) == 0.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(-0.0f) == 0.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(std::nanf("")) == 0.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(std::numeric_limits<float>::infinity()) == 0.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(-std::numeric_limits<float>::infinity()) == 0.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(0.0001f) == 1678.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(-0.0001f) == -1678.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(1e-9f) == 1.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(-1e-9f) == -1.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(2.0f) == 16777215.0f);
    CHECK(ScaleXenosDepthBiasConstantUnorm24(-2.0f) == -16777215.0f);
  }
}

void TestExpandTristripWith0xffffRestartAndWinding() {
  // Review Focus #1: BE 16-bit strip [0, 1, 2, 3, 0xFFFF, 4, 5, 6, 7]
  // expands to 4 TRIANGLELIST triangles: (0,1,2), (1,3,2), (4,5,6), (5,7,6).
  {
    std::vector<uint8_t> be;
    for (uint16_t v : {uint16_t{0}, uint16_t{1}, uint16_t{2}, uint16_t{3}, uint16_t{0xFFFFu},
                       uint16_t{4}, uint16_t{5}, uint16_t{6}, uint16_t{7}}) {
      AppendBeU16(be, v);
    }
    NativePrimTopology topo = NativePrimTopology::kPointList;
    std::vector<uint32_t> out;
    CHECK(ExpandGuestIndicesToNativeList(kPrimTriangleStrip, false, true, 0xFFFFu, 0u, 9u,
                                         be.data(), be.size(), &topo, out));
    CHECK(topo == NativePrimTopology::kTriangleList);
    const std::vector<uint32_t> expected = {0u, 1u, 2u, 1u, 3u, 2u, 4u, 5u, 6u, 5u, 7u, 6u};
    CHECK(out == expected);
  }

  // Degenerate triangles (a,a,b) are culled while keeping strip parity intact.
  {
    std::vector<uint8_t> be;
    for (uint16_t v : {uint16_t{0}, uint16_t{1}, uint16_t{1}, uint16_t{2}, uint16_t{3}}) {
      AppendBeU16(be, v);
    }
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(ExpandGuestIndicesToNativeList(kPrimTriangleStrip, false, false, 0xFFFFu, 0u, 5u,
                                         be.data(), be.size(), &topo, out));
    // (0,1,1) culled (count=2 even), (1,1,2) culled (count=3 odd), (1,2,3) emitted (count=4 even).
    const std::vector<uint32_t> expected = {1u, 2u, 3u};
    CHECK(out == expected);
  }

  // 32-bit BE strip with 0xFFFFFFFF cut and nonzero start_index.
  {
    std::vector<uint8_t> be;
    AppendBeU32(be, 99u);  // skipped by start_index = 1
    for (uint32_t v : {10u, 11u, 12u, 13u, 0xFFFFFFFFu, 20u, 21u, 22u, 23u}) {
      AppendBeU32(be, v);
    }
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(ExpandGuestIndicesToNativeList(kPrimTriangleStrip, true, true, 0xFFFFFFFFu, 1u, 9u,
                                         be.data(), be.size(), &topo, out));
    CHECK(topo == NativePrimTopology::kTriangleList);
    const std::vector<uint32_t> expected = {10u, 11u, 12u, 11u, 13u, 12u,
                                            20u, 21u, 22u, 21u, 23u, 22u};
    CHECK(out == expected);
  }

  // QUADLIST
  {
    std::vector<uint8_t> be;
    for (uint16_t v : {uint16_t{0}, uint16_t{1}, uint16_t{2}, uint16_t{3}}) {
      AppendBeU16(be, v);
    }
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(ExpandGuestIndicesToNativeList(kPrimQuadList, false, false, 0xFFFFu, 0u, 4u, be.data(),
                                         be.size(), &topo, out));
    CHECK(topo == NativePrimTopology::kTriangleList);
    CHECK(out == (std::vector<uint32_t>{0u, 1u, 2u, 0u, 2u, 3u}));
  }

  // TRIANGLEFAN
  {
    std::vector<uint8_t> be;
    for (uint16_t v : {uint16_t{0}, uint16_t{1}, uint16_t{2}, uint16_t{3}, uint16_t{0xFFFFu},
                       uint16_t{5}, uint16_t{6}, uint16_t{7}}) {
      AppendBeU16(be, v);
    }
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(ExpandGuestIndicesToNativeList(kPrimTriangleFan, false, true, 0xFFFFu, 0u, 8u,
                                         be.data(), be.size(), &topo, out));
    CHECK(topo == NativePrimTopology::kTriangleList);
    CHECK(out == (std::vector<uint32_t>{0u, 1u, 2u, 0u, 2u, 3u, 5u, 6u, 7u}));
  }

  // QUADSTRIP
  {
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(BuildAutoIndexList(kPrimQuadStrip, 6u, &topo, out));
    CHECK(topo == NativePrimTopology::kTriangleList);
    CHECK(out == (std::vector<uint32_t>{0u, 1u, 2u, 1u, 3u, 2u, 2u, 3u, 4u, 3u, 5u, 4u}));
  }

  // LINELIST
  {
    std::vector<uint8_t> be;
    for (uint16_t v : {uint16_t{3}, uint16_t{4}, uint16_t{8}, uint16_t{9}}) {
      AppendBeU16(be, v);
    }
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(ExpandGuestIndicesToNativeList(kPrimLineList, false, false, 0xFFFFu, 0u, 4u, be.data(),
                                         be.size(), &topo, out));
    CHECK(topo == NativePrimTopology::kLineList);
    CHECK(out == (std::vector<uint32_t>{3u, 4u, 8u, 9u}));
  }

  // LINESTRIP with restart
  {
    std::vector<uint8_t> be;
    for (uint16_t v : {uint16_t{0}, uint16_t{1}, uint16_t{2}, uint16_t{0xFFFFu}, uint16_t{5},
                       uint16_t{6}}) {
      AppendBeU16(be, v);
    }
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(ExpandGuestIndicesToNativeList(kPrimLineStrip, false, true, 0xFFFFu, 0u, 6u, be.data(),
                                         be.size(), &topo, out));
    CHECK(topo == NativePrimTopology::kLineList);
    CHECK(out == (std::vector<uint32_t>{0u, 1u, 1u, 2u, 5u, 6u}));
  }

  // LINELOOP auto-index
  {
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(BuildAutoIndexList(kPrimLineLoop, 3u, &topo, out));
    CHECK(topo == NativePrimTopology::kLineList);
    CHECK(out == (std::vector<uint32_t>{0u, 1u, 1u, 2u, 2u, 0u}));
  }

  // POINTLIST
  {
    std::vector<uint8_t> be;
    for (uint16_t v : {uint16_t{2}, uint16_t{0xFFFFu}, uint16_t{7}}) {
      AppendBeU16(be, v);
    }
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(ExpandGuestIndicesToNativeList(kPrimPointList, false, true, 0xFFFFu, 0u, 3u, be.data(),
                                         be.size(), &topo, out));
    CHECK(topo == NativePrimTopology::kPointList);
    CHECK(out == (std::vector<uint32_t>{2u, 7u}));
  }

  // Auto-index triangle list & strip
  {
    NativePrimTopology topo{};
    std::vector<uint32_t> out;
    CHECK(BuildAutoIndexList(kPrimTriangleList, 3u, &topo, out));
    CHECK(topo == NativePrimTopology::kTriangleList);
    CHECK(out == (std::vector<uint32_t>{0u, 1u, 2u}));
    CHECK(BuildAutoIndexList(kPrimTriangleStrip, 4u, &topo, out));
    CHECK(out == (std::vector<uint32_t>{0u, 1u, 2u, 1u, 3u, 2u}));
  }

  // Reject OOB / truncated / null / invalid prim_type without mutating out.
  {
    std::vector<uint8_t> be(4u, 0u);  // only 2 x u16
    NativePrimTopology topo = NativePrimTopology::kPointList;
    std::vector<uint32_t> out = {42u};
    CHECK(!ExpandGuestIndicesToNativeList(kPrimTriangleList, false, false, 0xFFFFu, 0u, 3u,
                                          be.data(), be.size(), &topo, out));
    CHECK(!ExpandGuestIndicesToNativeList(kPrimTriangleList, false, false, 0xFFFFu, 1u, 2u,
                                          be.data(), be.size(), &topo, out));
    CHECK(!ExpandGuestIndicesToNativeList(kPrimTriangleList, true, false, 0xFFFFFFFFu, 0u, 2u,
                                          be.data(), be.size(), &topo, out));
    CHECK(!ExpandGuestIndicesToNativeList(kPrimTriangleList, false, false, 0xFFFFu, 0u, 1u,
                                          nullptr, 16u, &topo, out));
    CHECK(!ExpandGuestIndicesToNativeList(kPrimTriangleList, false, false, 0xFFFFu, 0u, 1u,
                                          be.data(), be.size(), nullptr, out));
    CHECK(!ExpandGuestIndicesToNativeList(kPrimRectList, false, false, 0xFFFFu, 0u, 3u,
                                          be.data(), 16u, &topo, out));
    CHECK(!ExpandGuestIndicesToNativeList(0x7Fu, false, false, 0xFFFFu, 0u, 1u, be.data(),
                                          be.size(), &topo, out));
    CHECK(!ExpandGuestIndicesToNativeList(kPrimTriangleList, false, false, 0xFFFFu, 0xFFFFFFFFu,
                                          10u, be.data(), be.size(), &topo, out));
    CHECK(!BuildAutoIndexList(kPrimRectList, 3u, &topo, out));
    CHECK(!BuildAutoIndexList(kPrimTriangleList, 0u, &topo, out));
    CHECK(!BuildAutoIndexList(kPrimTriangleList, 3u, nullptr, out));
    CHECK(out == (std::vector<uint32_t>{42u}));
  }
}

void TestExpandRectlistRawVertices() {
  std::vector<uint8_t> be;
  // v0: (0, 0, 0, 0, 0)
  AppendBeF32(be, 0.0f);
  AppendBeF32(be, 0.0f);
  AppendBeF32(be, 0.0f);
  AppendBeF32(be, 0.0f);
  AppendBeF32(be, 0.0f);
  // v1: (1280, 0, 0, 1, 0)
  AppendBeF32(be, 1280.0f);
  AppendBeF32(be, 0.0f);
  AppendBeF32(be, 0.0f);
  AppendBeF32(be, 1.0f);
  AppendBeF32(be, 0.0f);
  // v2: (0, 720, 0, 0, 1)
  AppendBeF32(be, 0.0f);
  AppendBeF32(be, 720.0f);
  AppendBeF32(be, 0.0f);
  AppendBeF32(be, 0.0f);
  AppendBeF32(be, 1.0f);

  // Test with decl == nullptr.
  {
    std::vector<uint8_t> out_verts;
    std::vector<uint32_t> out_indices;
    CHECK(ExpandRectListRawVertices(3u, 20u, nullptr, be.data(), be.size(), out_verts,
                                    out_indices));
    CHECK(out_verts.size() == 80u);
    CHECK(out_indices == (std::vector<uint32_t>{0u, 1u, 2u, 1u, 3u, 2u}));
    const uint8_t* v3 = out_verts.data() + 60u;
    CHECK(ApproxEq(ReadBeF32(v3 + 0u), 1280.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 4u), 720.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 8u), 0.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 12u), 1.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 16u), 1.0f));
  }

  // Test with explicit FLOAT3 + FLOAT2 VertexDeclKey (Xenos VertexFormat values 57 and 37).
  {
    GuestVertexDeclKey decl{};
    decl.element_count = 2u;
    decl.elements[0] = GuestVertexElement{0u, 0u, 57u, 0u, 0u, 0u};   // FLOAT3 pos
    decl.elements[1] = GuestVertexElement{0u, 12u, 37u, 0u, 5u, 0u};  // FLOAT2 uv
    decl.stream_strides_dwords[0] = 5u;

    std::vector<uint8_t> out_verts;
    std::vector<uint32_t> out_indices;
    CHECK(ExpandRectListRawVertices(3u, 20u, &decl, be.data(), be.size(), out_verts, out_indices));
    CHECK(out_verts.size() == 80u);
    const uint8_t* v3 = out_verts.data() + 60u;
    CHECK(ApproxEq(ReadBeF32(v3 + 0u), 1280.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 4u), 720.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 8u), 0.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 12u), 1.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 16u), 1.0f));
  }

  // Test with packed Xbox 360 D3DDECLTYPE descriptors (FLOAT3=0x2A23B9, FLOAT2=0x2C23A5).
  {
    GuestVertexDeclKey decl{};
    decl.element_count = 2u;
    decl.elements[0] = GuestVertexElement{0u, 0u, 0x2A23B9u, 0u, 0u, 0u};
    decl.elements[1] = GuestVertexElement{0u, 12u, 0x2C23A5u, 0u, 5u, 0u};
    decl.stream_strides_dwords[0] = 5u;

    std::vector<uint8_t> out_verts;
    std::vector<uint32_t> out_indices;
    CHECK(ExpandRectListRawVertices(3u, 20u, &decl, be.data(), be.size(), out_verts, out_indices));
    CHECK(out_verts.size() == 80u);
    const uint8_t* v3 = out_verts.data() + 60u;
    CHECK(ApproxEq(ReadBeF32(v3 + 0u), 1280.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 4u), 720.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 8u), 0.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 12u), 1.0f));
    CHECK(ApproxEq(ReadBeF32(v3 + 16u), 1.0f));
  }

  // Reject truncated / invalid inputs.
  {
    std::vector<uint8_t> out_verts;
    std::vector<uint32_t> out_indices;
    CHECK(!ExpandRectListRawVertices(2u, 20u, nullptr, be.data(), be.size(), out_verts,
                                     out_indices));
    CHECK(!ExpandRectListRawVertices(3u, 20u, nullptr, be.data(), be.size() - 1u, out_verts,
                                     out_indices));
    CHECK(!ExpandRectListRawVertices(3u, 0u, nullptr, be.data(), be.size(), out_verts,
                                     out_indices));
    CHECK(!ExpandRectListRawVertices(3u, 18u, nullptr, be.data(), be.size(), out_verts,
                                     out_indices));
    CHECK(!ExpandRectListRawVertices(3u, 20u, nullptr, nullptr, 60u, out_verts, out_indices));
  }
}

void TestDecodeXenosSurfaceFormat() {
  CHECK(DecodeXenosSurfaceFormat(6u) == NativeTextureFormat::kR8G8B8A8Unorm);       // k_8_8_8_8
  CHECK(DecodeXenosSurfaceFormat(32u) == NativeTextureFormat::kR16G16B16A16Float);  // k_16_16_16_16_FLOAT
  CHECK(DecodeXenosSurfaceFormat(31u) == NativeTextureFormat::kR16G16Float);        // k_16_16_FLOAT
  CHECK(DecodeXenosSurfaceFormat(30u) == NativeTextureFormat::kR16Float);           // k_16_FLOAT
  CHECK(DecodeXenosSurfaceFormat(36u) == NativeTextureFormat::kR32Float);           // k_32_FLOAT
  CHECK(DecodeXenosSurfaceFormat(7u) == NativeTextureFormat::kR10G10B10A2Unorm);    // k_2_10_10_10
  CHECK(DecodeXenosSurfaceFormat(25u) == NativeTextureFormat::kR16G16Unorm);        // k_16_16
  CHECK(DecodeXenosSurfaceFormat(26u) == NativeTextureFormat::kR16G16B16A16Unorm);  // k_16_16_16_16
  CHECK(DecodeXenosSurfaceFormat(22u) == NativeTextureFormat::kD24UnormS8Uint);     // k_24_8
  CHECK(DecodeXenosSurfaceFormat(23u) == NativeTextureFormat::kD24UnormS8Uint);     // k_24_8_FLOAT
  CHECK(DecodeXenosSurfaceFormat(60u) == NativeTextureFormat::kR8G8Unorm);          // k_CTX1
  CHECK(DecodeXenosSurfaceFormat(58u) == NativeTextureFormat::kR8Unorm);            // k_DXT3A
  CHECK(DecodeXenosSurfaceFormat(62u) == NativeTextureFormat::kR8G8B8A8Unorm);      // k_8_8_8_8_GAMMA_EDRAM
  CHECK(DecodeXenosSurfaceFormat(1u) == NativeTextureFormat::kUnknown);             // k_1
}

void TestVertexDeclHashAndBufferCoalescingAndPods() {
  GuestVertexDeclKey a{};
  a.element_count = 2u;
  a.elements[0] = GuestVertexElement{0u, 0u, 57u, 0u, 0u, 0u};
  a.elements[1] = GuestVertexElement{0u, 12u, 37u, 0u, 5u, 0u};
  a.stream_strides_dwords[0] = 5u;

  GuestVertexDeclKey b = a;
  CHECK(a.ComputeHash() == b.ComputeHash());
  CHECK(a.ComputeHash() != 0u);
  b.stream_strides_dwords[0] = 6u;
  CHECK(a.ComputeHash() != b.ComputeHash());

  // CoalesceBufferUploads replaces matching keys and preserves untouched keys & order.
  std::vector<BufferUploadCmd> pending;
  pending.push_back(BufferUploadCmd{10u, 0x1000u, false, {0x01u, 0x02u}});
  pending.push_back(BufferUploadCmd{20u, 0x2000u, true, {0x03u}});

  std::vector<BufferUploadCmd> incoming;
  incoming.push_back(BufferUploadCmd{10u, 0x1000u, false, {0xAAu, 0xBBu, 0xCCu}});
  incoming.push_back(BufferUploadCmd{30u, 0x3000u, true, {0xDDu}});

  CoalesceBufferUploads(pending, std::move(incoming));
  CHECK(incoming.empty());
  CHECK(pending.size() == 3u);
  CHECK(pending[0].key == 10u && pending[0].data == (std::vector<uint8_t>{0xAAu, 0xBBu, 0xCCu}));
  CHECK(pending[1].key == 20u && pending[1].is_index);
  CHECK(pending[2].key == 30u && pending[2].phys_addr == 0x3000u);

  // CoalesceBufferUploads distinguishes VB vs IB sharing the same key.
  {
    std::vector<BufferUploadCmd> mixed;
    mixed.push_back(BufferUploadCmd{42u, 0x4000u, false, {1u, 2u}});
    std::vector<BufferUploadCmd> mixed_in;
    mixed_in.push_back(BufferUploadCmd{42u, 0x4000u, true, {3u, 4u}});
    CoalesceBufferUploads(mixed, std::move(mixed_in));
    CHECK(mixed.size() == 2u);
    CHECK(!mixed[0].is_index && mixed[0].data == (std::vector<uint8_t>{1u, 2u}));
    CHECK(mixed[1].is_index && mixed[1].data == (std::vector<uint8_t>{3u, 4u}));
  }

  // O(1) map-indexed CoalesceBufferUploads path (> 16 entries): preserves order, VB/IB split,
  // and latest payloads across duplicate incoming updates.
  {
    std::vector<BufferUploadCmd> large_pending;
    for (uint64_t k = 1u; k <= 36u; ++k) {
      large_pending.push_back(BufferUploadCmd{
          k, static_cast<uint32_t>(k * 0x100u), (k & 1u) != 0u, {static_cast<uint8_t>(k), 0x10u}});
    }
    std::vector<BufferUploadCmd> large_in;
    // Update existing IB (key=1, is_index=true), add VB with same numeric key=1 (is_index=false),
    // update existing VB twice (key=20, is_index=false), update last (key=36), and append new keys.
    large_in.push_back(BufferUploadCmd{1u, 0x100u, true, {0xAAu}});
    large_in.push_back(BufferUploadCmd{1u, 0x100u, false, {0xBBu}});
    large_in.push_back(BufferUploadCmd{20u, 0x1400u, false, {0xCCu}});
    large_in.push_back(BufferUploadCmd{20u, 0x1400u, false, {0xDDu}});
    large_in.push_back(BufferUploadCmd{36u, 0x2400u, false, {0xEEu}});
    for (uint64_t k = 37u; k <= 50u; ++k) {
      large_in.push_back(BufferUploadCmd{
          k, static_cast<uint32_t>(k * 0x100u), false, {static_cast<uint8_t>(k), 0x20u}});
    }
    large_in.push_back(BufferUploadCmd{42u, 0x2A00u, false, {0xFFu}});

    CoalesceBufferUploads(large_pending, std::move(large_in));
    CHECK(large_in.empty());
    CHECK(large_pending.size() == 51u);
    CHECK(large_pending[0].key == 1u && large_pending[0].is_index &&
          large_pending[0].data == (std::vector<uint8_t>{0xAAu}));
    CHECK(large_pending[1].key == 2u && !large_pending[1].is_index &&
          large_pending[1].data == (std::vector<uint8_t>{2u, 0x10u}));
    CHECK(large_pending[19].key == 20u && !large_pending[19].is_index &&
          large_pending[19].data == (std::vector<uint8_t>{0xDDu}));
    CHECK(large_pending[35].key == 36u && !large_pending[35].is_index &&
          large_pending[35].data == (std::vector<uint8_t>{0xEEu}));
    CHECK(large_pending[36].key == 1u && !large_pending[36].is_index &&
          large_pending[36].data == (std::vector<uint8_t>{0xBBu}));
    CHECK(large_pending[42].key == 42u && !large_pending[42].is_index &&
          large_pending[42].data == (std::vector<uint8_t>{0xFFu}));
    CHECK(large_pending[50].key == 50u && !large_pending[50].is_index &&
          large_pending[50].data == (std::vector<uint8_t>{50u, 0x20u}));
  }

  // Draw3DVfSlot inline_offset default and brace init compatibility.
  {
    const Draw3DVfSlot slot_def{};
    CHECK(slot_def.inline_offset == 0u);
    const Draw3DVfSlot slot_5{95u, 0u, 0u, 128u, 2u};
    CHECK(slot_5.inline_offset == 0u);
    const Draw3DVfSlot slot_6{94u, 0u, 0x1000u, 256u, 2u, 512u};
    CHECK(slot_6.vf_index == 94u && slot_6.inline_offset == 512u && slot_6.byte_size == 256u);
  }

  // AppendEvictions retains all prior entries in FIFO order and clears incoming.
  {
    std::vector<EvictResourceCmd> ev_pending;
    ev_pending.push_back(EvictResourceCmd{EvictResourceCmd::Kind::kRtAddr, 0x100u});
    std::vector<EvictResourceCmd> ev_in;
    ev_in.push_back(EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x200u});
    ev_in.push_back(EvictResourceCmd{EvictResourceCmd::Kind::kVertexBufPhys, 0x300u});
    AppendEvictions(ev_pending, std::move(ev_in));
    CHECK(ev_in.empty());
    CHECK(ev_pending.size() == 3u);
    CHECK(ev_pending[0].kind == EvictResourceCmd::Kind::kRtAddr && ev_pending[0].addr_or_handle == 0x100u);
    CHECK(ev_pending[1].kind == EvictResourceCmd::Kind::kTextureAddr && ev_pending[1].addr_or_handle == 0x200u);
    CHECK(ev_pending[2].kind == EvictResourceCmd::Kind::kVertexBufPhys && ev_pending[2].addr_or_handle == 0x300u);
    std::vector<EvictResourceCmd> ev_empty;
    AppendEvictions(ev_pending, std::move(ev_empty));
    CHECK(ev_pending.size() == 3u);
  }

  // Extended POD defaults & Clear().
  TextureUploadCmd tex{};
  CHECK(tex.dimension == NativeTextureDimension::k2D);
  CHECK(tex.depth_or_layers == 1u);
  CHECK(tex.slice_pitch_bytes == 0u);

  SetRenderTargetCmd rt{};
  CHECK(rt.format == NativeTextureFormat::kR8G8B8A8Unorm);
  CHECK(rt.has_color_target);

  ResolveCmd res{};
  CHECK(!res.is_depth);
  CHECK(res.clear_flags == 0u);
  CHECK(ApproxEq(res.clear_depth, 1.0f));
  CHECK(res.clear_stencil == 0u);

  NativeFrameBundle bundle{};
  CHECK(bundle.Empty());
  bundle.d3d.draws_3d.push_back(Draw3DCmd{});
  CHECK(!bundle.Empty());
  bundle.d3d.Clear();
  CHECK(bundle.Empty());
  bundle.cmds.set_ds.push_back(SetDepthStencilCmd{});
  bundle.cmds.evictions.push_back(
      EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x1234u});
  bundle.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kSetDs, 0u});
  bundle.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, 0u});
  bundle.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kEvict, 0u});
  bundle.d3d.const_pool.push_back(1.0f);
  bundle.d3d.inline_vb_bytes.push_back(0xFFu);
  bundle.d3d.inline_indices.push_back(0u);
  bundle.d3d.draws_3d.push_back(Draw3DCmd{});
  CHECK(!bundle.Empty());
  bundle.Clear();
  CHECK(bundle.Empty());
  CHECK(bundle.cmds.set_ds.empty());
  CHECK(bundle.cmds.evictions.empty());
  CHECK(bundle.d3d.const_pool.empty());
  CHECK(bundle.d3d.inline_vb_bytes.empty());
  CHECK(bundle.d3d.inline_indices.empty());
  CHECK(bundle.d3d.draws_3d.empty());
}

void TestResolveGuestTextureSwizzleAndSigns() {
  // k_8 (RRRR) with guest swizzle RGB1 and signs {2,2,2,2} -> out {0,0,0,5}, signs {2,2,2,0}.
  {
    const uint8_t guest_swiz[4] = {0u, 1u, 2u, 5u};
    const uint8_t guest_sgn[4] = {2u, 2u, 2u, 2u};
    const uint8_t fmt_swiz[4] = {0u, 0u, 0u, 0u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = true;
    ResolveGuestTextureSwizzleAndSigns(guest_swiz, guest_sgn, fmt_swiz, 0u, true, out_swiz,
                                       out_sgn, out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 0u && out_swiz[2] == 0u && out_swiz[3] == 5u);
    CHECK(out_sgn[0] == 2u && out_sgn[1] == 2u && out_sgn[2] == 2u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);
  }

  // k_CTX1 (RGGG) decoded as SNORM (mask 0x0F) clears sign_mode==1 and unorm_signed flag.
  {
    const uint8_t guest_swiz[4] = {0u, 1u, 2u, 3u};
    const uint8_t guest_sgn[4] = {1u, 1u, 1u, 1u};
    const uint8_t fmt_swiz[4] = {0u, 1u, 1u, 1u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = true;
    ResolveGuestTextureSwizzleAndSigns(guest_swiz, guest_sgn, fmt_swiz, 0x0Fu, false, out_swiz,
                                       out_sgn, out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 1u && out_swiz[3] == 1u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);
  }

  // Post-swizzle per-channel signs remain distinct even when format_swizzle aliases raw lanes.
  {
    const uint8_t guest_swiz[4] = {0u, 1u, 2u, 5u};
    const uint8_t guest_sgn[4] = {1u, 2u, 3u, 1u};
    const uint8_t fmt_swiz[4] = {0u, 1u, 1u, 1u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = false;
    ResolveGuestTextureSwizzleAndSigns(guest_swiz, guest_sgn, fmt_swiz, 0x0Fu, false, out_swiz,
                                       out_sgn, out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 1u && out_swiz[3] == 5u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 2u && out_sgn[2] == 3u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);
  }

  // UNORM fallback with sign_mode==1 sets out_is_unorm_signed_int == true.
  {
    const uint8_t guest_swiz[4] = {0u, 1u, 2u, 3u};
    const uint8_t guest_sgn[4] = {1u, 0u, 0u, 0u};
    const uint8_t fmt_swiz[4] = {0u, 1u, 2u, 3u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = false;
    ResolveGuestTextureSwizzleAndSigns(guest_swiz, guest_sgn, fmt_swiz, 0u, true, out_swiz,
                                       out_sgn, out_unorm_signed);
    CHECK(out_sgn[0] == 1u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(out_unorm_signed);
  }
}

void TestDecodeTextureExpAdjustScale() {
  auto make_dw3 = [](int32_t exp_adjust) -> uint32_t {
    return 0xA55A0001u & ~(0x3Fu << 13u) | ((static_cast<uint32_t>(exp_adjust) & 0x3Fu) << 13u);
  };
  CHECK(DecodeTextureExpAdjustScale(make_dw3(0)) == 1.0f);
  CHECK(DecodeTextureExpAdjustScale(make_dw3(1)) == 2.0f);
  CHECK(DecodeTextureExpAdjustScale(make_dw3(2)) == 4.0f);
  CHECK(DecodeTextureExpAdjustScale(make_dw3(-1)) == 0.5f);
  CHECK(DecodeTextureExpAdjustScale(make_dw3(-32)) == std::ldexp(1.0f, -32));
  CHECK(DecodeTextureExpAdjustScale(make_dw3(31)) == std::ldexp(1.0f, 31));
  Draw3DTexBinding tb{};
  CHECK(tb.exp_adjust_scale == 1.0f);
}

void TestEnqueueFrameEvictionsCrossFrameOverwrite() {
  FrameEvictionQueues queues;
  auto make_ev = [](uint32_t phys) -> std::vector<EvictResourceCmd> {
    return {EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, phys}};
  };

  // Frame N submitted with no existing pending frame: lands in current_frame.
  EnqueueFrameEvictions(queues, false, false, make_ev(0x1000u));
  CHECK(queues.prior_frame.empty());
  CHECK(queues.current_frame.size() == 1u);
  CHECK(queues.current_frame[0].addr_or_handle == 0x1000u);

  // Frame N+1 overwrites unpresented Frame N: Frame N's 0x1000 moves to prior_frame
  // (runs before Frame N+1's copy pass), and Frame N+1's 0x2000 sits in current_frame.
  EnqueueFrameEvictions(queues, true, false, make_ev(0x2000u));
  CHECK(queues.prior_frame.size() == 1u);
  CHECK(queues.prior_frame[0].addr_or_handle == 0x1000u);
  CHECK(queues.current_frame.size() == 1u);
  CHECK(queues.current_frame[0].addr_or_handle == 0x2000u);

  // Discard swap while Frame N+1 is pending: appends to current_frame (never deletes
  // resources referenced by Frame N+1 before render).
  EnqueueFrameEvictions(queues, true, true, make_ev(0x3000u));
  CHECK(queues.prior_frame.size() == 1u);
  CHECK(queues.prior_frame[0].addr_or_handle == 0x1000u);
  CHECK(queues.current_frame.size() == 2u);
  CHECK(queues.current_frame[0].addr_or_handle == 0x2000u);
  CHECK(queues.current_frame[1].addr_or_handle == 0x3000u);

  // Frame N+2 with no new evictions overwrites Frame N+1: prior_frame gains 0x2000, 0x3000
  // in FIFO order, and current_frame becomes empty.
  std::vector<EvictResourceCmd> empty_ev;
  EnqueueFrameEvictions(queues, true, false, std::move(empty_ev));
  CHECK(queues.prior_frame.size() == 3u);
  CHECK(queues.prior_frame[0].addr_or_handle == 0x1000u);
  CHECK(queues.prior_frame[1].addr_or_handle == 0x2000u);
  CHECK(queues.prior_frame[2].addr_or_handle == 0x3000u);
  CHECK(queues.current_frame.empty());

  // Discard swap with no pending frame: appends to prior_frame.
  FrameEvictionQueues idle_queues;
  EnqueueFrameEvictions(idle_queues, false, true, make_ev(0x4000u));
  CHECK(idle_queues.prior_frame.size() == 1u);
  CHECK(idle_queues.prior_frame[0].addr_or_handle == 0x4000u);
  CHECK(idle_queues.current_frame.empty());
}

void TestEnqueueFrameEvictionsRunBeforeCopySplit() {
  // Default brace initializer leaves run_before_copy == false.
  const EvictResourceCmd def_ev{EvictResourceCmd::Kind::kTextureAddr, 0x100u};
  CHECK(!def_ev.run_before_copy);

  // Normal frame with no existing frame: run_before_copy==true -> prior_frame, false -> current_frame.
  {
    FrameEvictionQueues q;
    std::vector<EvictResourceCmd> in = {
        EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x1000u, true},
        EvictResourceCmd{EvictResourceCmd::Kind::kVertexBufPhys, 0x2000u, false},
        EvictResourceCmd{EvictResourceCmd::Kind::kIndexBufPhys, 0x3000u, true},
    };
    EnqueueFrameEvictions(q, false, false, std::move(in));
    CHECK(in.empty());
    CHECK(q.prior_frame.size() == 2u);
    CHECK(q.prior_frame[0].addr_or_handle == 0x1000u && q.prior_frame[0].run_before_copy);
    CHECK(q.prior_frame[1].addr_or_handle == 0x3000u && q.prior_frame[1].run_before_copy);
    CHECK(q.current_frame.size() == 1u);
    CHECK(q.current_frame[0].addr_or_handle == 0x2000u && !q.current_frame[0].run_before_copy);

    // Overwriting frame: previous current_frame (0x2000) moves to prior_frame FIRST, then new
    // run_before_copy==true (0x4000) appends to prior_frame, and new false (0x5000) lands in current_frame.
    std::vector<EvictResourceCmd> in2 = {
        EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x4000u, true},
        EvictResourceCmd{EvictResourceCmd::Kind::kRtAddr, 0x5000u, false},
    };
    EnqueueFrameEvictions(q, true, false, std::move(in2));
    CHECK(q.prior_frame.size() == 4u);
    CHECK(q.prior_frame[0].addr_or_handle == 0x1000u);
    CHECK(q.prior_frame[1].addr_or_handle == 0x3000u);
    CHECK(q.prior_frame[2].addr_or_handle == 0x2000u);
    CHECK(q.prior_frame[3].addr_or_handle == 0x4000u);
    CHECK(q.current_frame.size() == 1u);
    CHECK(q.current_frame[0].addr_or_handle == 0x5000u);

    // Discard frame while has_existing_frame == true: BOTH run_before_copy==true and false must
    // wait in current_frame so the still-pending earlier frame cannot lose resources before render.
    std::vector<EvictResourceCmd> in_disc = {
        EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x6000u, true},
        EvictResourceCmd{EvictResourceCmd::Kind::kVertexBufPhys, 0x7000u, false},
    };
    EnqueueFrameEvictions(q, true, true, std::move(in_disc));
    CHECK(q.prior_frame.size() == 4u);
    CHECK(q.current_frame.size() == 3u);
    CHECK(q.current_frame[0].addr_or_handle == 0x5000u);
    CHECK(q.current_frame[1].addr_or_handle == 0x6000u && q.current_frame[1].run_before_copy);
    CHECK(q.current_frame[2].addr_or_handle == 0x7000u && !q.current_frame[2].run_before_copy);
  }

  // Discard frame with no existing frame: both true and false go to prior_frame in FIFO order.
  {
    FrameEvictionQueues q;
    std::vector<EvictResourceCmd> in = {
        EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x8000u, false},
        EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x9000u, true},
    };
    EnqueueFrameEvictions(q, false, true, std::move(in));
    CHECK(q.prior_frame.size() == 2u);
    CHECK(q.prior_frame[0].addr_or_handle == 0x8000u);
    CHECK(q.prior_frame[1].addr_or_handle == 0x9000u);
    CHECK(q.current_frame.empty());
  }
}

void TestSelectLruEvictionsAndFeedback() {
  // Already at or below target -> returns empty.
  {
    std::vector<LruEvictCandidate> cands = {
        {1u, 1u, 100u},
        {2u, 2u, 100u},
    };
    CHECK(SelectLruEvictions(cands, 10u, 200u, 200u).empty());
    CHECK(SelectLruEvictions(cands, 10u, 150u, 200u).empty());
    CHECK(SelectLruEvictions({}, 10u, 500u, 100u).empty());
  }

  // Evicts oldest last_used_frame first down to 85% target, protects current_frame and future.
  {
    constexpr uint64_t kCap = 1000u;
    constexpr uint64_t kTarget = (kCap * 85ull) / 100ull;  // 850
    std::vector<LruEvictCandidate> cands = {
        {10u, 50u, 200u},  // current_frame (protected!)
        {11u, 51u, 200u},  // > current_frame (protected!)
        {20u, 30u, 100u},  // 3rd oldest
        {30u, 5u, 150u},   // oldest -> 1200 -> 1050
        {40u, 12u, 100u},  // tied 2nd oldest (key 40 > 35 -> after 35)
        {35u, 12u, 150u},  // tied 2nd oldest (key 35 < 40 -> evicted 2nd: 1050 -> 900)
        {50u, 45u, 300u},  // recent stale (should remain)
    };
    const std::vector<uint64_t> victims = SelectLruEvictions(cands, 50u, 1200u, kTarget);
    // Need to shed 350 bytes: key 30 (150) + key 35 (150) + key 40 (100) = 400 -> 800 <= 850.
    CHECK(victims == (std::vector<uint64_t>{30u, 35u, 40u}));
  }

  // When only current_frame entries exist, never evicts them even if over cap.
  {
    std::vector<LruEvictCandidate> cands = {
        {1u, 100u, 600u},
        {2u, 100u, 600u},
    };
    CHECK(SelectLruEvictions(cands, 100u, 1200u, 850u).empty());
  }

  // Handles candidate bytes larger than total_bytes without unsigned underflow.
  {
    std::vector<LruEvictCandidate> cands = {
        {1u, 1u, 500u},
        {2u, 2u, 500u},
    };
    const std::vector<uint64_t> victims = SelectLruEvictions(cands, 10u, 300u, 100u);
    CHECK(victims == (std::vector<uint64_t>{1u}));
  }

  // BackendEvictionFeedback generation bump, accumulation, drain, and Clear().
  {
    BackendEvictionFeedback fb;
    uint64_t seen_gen = 0u;
    std::vector<uint64_t> out_tex;
    std::vector<uint64_t> out_vb;
    std::vector<uint64_t> out_ib;

    CHECK(fb.generation == 0u);
    CHECK(!fb.Drain(seen_gen, out_tex, out_vb, out_ib));
    CHECK(seen_gen == 0u);

    // Empty RecordBatch does not bump generation.
    fb.RecordBatch({}, {}, {});
    CHECK(fb.generation == 0u);

    // Accumulate multiple batches and single-key records before draining once.
    fb.RecordTexture(0x111u);
    CHECK(fb.generation == 1u);
    fb.RecordVertexBuffer(0x222u);
    CHECK(fb.generation == 2u);
    fb.RecordIndexBuffer(0x333u);
    CHECK(fb.generation == 3u);
    fb.RecordBatch({0x112u, 0x113u}, {0x223u}, {0x334u});
    CHECK(fb.generation == 4u);

    CHECK(fb.Drain(seen_gen, out_tex, out_vb, out_ib));
    CHECK(seen_gen == 4u);
    CHECK(out_tex == (std::vector<uint64_t>{0x111u, 0x112u, 0x113u}));
    CHECK(out_vb == (std::vector<uint64_t>{0x222u, 0x223u}));
    CHECK(out_ib == (std::vector<uint64_t>{0x333u, 0x334u}));

    // Immediate re-drain returns false and clears output vectors.
    CHECK(!fb.Drain(seen_gen, out_tex, out_vb, out_ib));
    CHECK(seen_gen == 4u);
    CHECK(out_tex.empty() && out_vb.empty() && out_ib.empty());

    // Desynced consumer (e.g. after CaptureReset with seen_gen = 0) syncs generation cleanly.
    uint64_t reset_gen = 0u;
    CHECK(!fb.Drain(reset_gen, out_tex, out_vb, out_ib));
    CHECK(reset_gen == 4u);

    // Clear resets generation and empties pending keys.
    fb.RecordTexture(0x999u);
    CHECK(fb.generation == 5u);
    fb.Clear();
    CHECK(fb.generation == 0u);
    CHECK(fb.tex_keys.empty() && fb.vb_keys.empty() && fb.ib_keys.empty());
  }
}

void TestPhysicalDirtyPageTracker() {
  static_assert(PhysicalDirtyPageTracker::kPhysicalPageSize == 4096u);
  static_assert(PhysicalDirtyPageTracker::kPhysicalMemorySize == 0x20000000u);
  static_assert(PhysicalDirtyPageTracker::kPhysicalPageCount == 131072u);
  static_assert(PhysicalDirtyPageTracker::kPhysicalBitmapWords == 2048u);

  PhysicalDirtyPageTracker tracker;
  uint64_t last_gen = 0u;
  std::vector<std::pair<uint32_t, uint32_t>> ranges;

  // Fresh tracker: zero-length / OOB / unwatched writes do nothing.
  CHECK(tracker.DirtyGen() == 0u);
  CHECK(!tracker.RecordWriteAndCheckOverlap(0x00001000u, 0u));
  CHECK(!tracker.RecordWriteAndCheckOverlap(0x20000000u, 4096u));
  CHECK(!tracker.RecordWriteAndCheckOverlap(0x30000000u, 4096u));
  CHECK(!tracker.RecordWriteAndCheckOverlap(0x00001000u, 4096u));
  CHECK(tracker.DirtyGen() == 0u);
  CHECK(!tracker.DrainDirtyPages(last_gen, ranges));
  CHECK(ranges.empty());

  // Zero-length and OOB MarkWatchedRange are safe no-ops.
  tracker.MarkWatchedRange(0x00001000u, 0u);
  tracker.MarkWatchedRange(0x20000000u, 4096u);
  CHECK(!tracker.RecordWriteAndCheckOverlap(0x00001000u, 4096u));

  // Watch pages 1..2 ([0x1000, 0x3000)) and pages 63..64 (crosses 64-bit word boundary!).
  tracker.MarkWatchedRange(0x00001234u, 0x00001100u);  // touches pages 1 and 2
  tracker.MarkWatchedRange(63u * 4096u, 8192u);        // pages 63 and 64

  // Non-overlapping writes return false and do not bump DirtyGen.
  CHECK(!tracker.RecordWriteAndCheckOverlap(0x00000000u, 4096u));  // page 0
  CHECK(!tracker.RecordWriteAndCheckOverlap(0x00003000u, 4096u));  // page 3
  CHECK(!tracker.RecordWriteAndCheckOverlap(62u * 4096u, 4096u));  // page 62
  CHECK(!tracker.RecordWriteAndCheckOverlap(65u * 4096u, 4096u));  // page 65
  CHECK(tracker.DirtyGen() == 0u);

  // Overlapping writes mark dirty, bump DirtyGen, and coalesce contiguous ranges across words.
  CHECK(tracker.RecordWriteAndCheckOverlap(0x00001000u, 4096u));  // page 1
  CHECK(tracker.RecordWriteAndCheckOverlap(0x00002000u, 4096u));  // page 2 (adjacent -> coalesces!)
  CHECK(tracker.RecordWriteAndCheckOverlap(63u * 4096u, 8192u));  // pages 63..64 (word 0..1)
  CHECK(tracker.DirtyGen() == 3u);

  CHECK(tracker.DrainDirtyPages(last_gen, ranges));
  CHECK(last_gen == 3u);
  CHECK(ranges.size() == 2u);
  CHECK(ranges[0].first == 0x00001000u && ranges[0].second == 0x00003000u);
  CHECK(ranges[1].first == 63u * 4096u && ranges[1].second == 65u * 4096u);

  // Immediate re-drain hits fast path (nothing dirty).
  CHECK(!tracker.DrainDirtyPages(last_gen, ranges));
  CHECK(ranges.empty());

  // Repeated write/drain/re-arm cycle works.
  tracker.MarkWatchedRange(0x00100000u, 4096u);
  CHECK(tracker.RecordWriteAndCheckOverlap(0x00100500u, 64u));
  CHECK(tracker.DrainDirtyPages(last_gen, ranges));
  CHECK(last_gen == 4u);
  CHECK(ranges.size() == 1u);
  CHECK(ranges[0].first == 0x00100000u && ranges[0].second == 0x00101000u);

  // 512 MiB clamp and uint32 overflow safety near top of physical RAM.
  tracker.MarkWatchedRange(0x1FFFF000u, 0xFFFFFFFFu);
  CHECK(tracker.RecordWriteAndCheckOverlap(0x1FFFF800u, 0xFFFFFFFFu));
  CHECK(tracker.DrainDirtyPages(last_gen, ranges));
  CHECK(ranges.size() == 1u);
  CHECK(ranges[0].first == 0x1FFFF000u && ranges[0].second == 0x20000000u);

  // RangesOverlapAny edge cases.
  const std::vector<std::pair<uint32_t, uint32_t>> test_ranges = {
      {0x00001000u, 0x00003000u},
      {0x00010000u, 0x00012000u},
      {0x1FFFF000u, 0x20000000u},
  };
  CHECK(!PhysicalDirtyPageTracker::RangesOverlapAny(0x00001000u, 0x00001000u, test_ranges));
  CHECK(!PhysicalDirtyPageTracker::RangesOverlapAny(0x00002000u, 0x00001000u, test_ranges));
  CHECK(!PhysicalDirtyPageTracker::RangesOverlapAny(0x00000000u, 0x00001000u, test_ranges));
  CHECK(PhysicalDirtyPageTracker::RangesOverlapAny(0x00000000u, 0x00001001u, test_ranges));
  CHECK(PhysicalDirtyPageTracker::RangesOverlapAny(0x00002FFFu, 0x00004000u, test_ranges));
  CHECK(!PhysicalDirtyPageTracker::RangesOverlapAny(0x00003000u, 0x00010000u, test_ranges));
  CHECK(PhysicalDirtyPageTracker::RangesOverlapAny(0x0000F000u, 0x00010001u, test_ranges));
  CHECK(PhysicalDirtyPageTracker::RangesOverlapAny(0x00002000u, 0x00020000u, test_ranges));
  CHECK(!PhysicalDirtyPageTracker::RangesOverlapAny(0x00012000u, 0x1FFFF000u, test_ranges));
  CHECK(PhysicalDirtyPageTracker::RangesOverlapAny(0x1FFFF800u, 0x20000000u, test_ranges));
  CHECK(!PhysicalDirtyPageTracker::RangesOverlapAny(0x00000000u, 0x20000000u, {}));

  // Reset clears watched pages, dirty pages, and generation.
  tracker.Reset();
  CHECK(tracker.DirtyGen() == 0u);
  CHECK(!tracker.RecordWriteAndCheckOverlap(0x00001000u, 4096u));
  CHECK(!tracker.RecordWriteAndCheckOverlap(0x1FFFF000u, 4096u));
}

void TestNativeBufferArena() {
  // Default BufferArenaAlloc is invalid.
  const BufferArenaAlloc invalid_def{};
  CHECK(!invalid_def.IsValid());
  CHECK(invalid_def.slab_index == BufferArenaAlloc::kInvalidSlab);

  // 512B slabs, 4B alignment, default max_suballoc_size = 256B.
  NativeBufferArena arena(512u, 4u);
  CHECK(arena.SlabSize() == 512u);
  CHECK(arena.Alignment() == 4u);
  CHECK(arena.MaxSuballocSize() == 256u);
  CHECK(arena.SlabCount() == 0u);

  // Zero, oversized (> slab/2), and uint32 overflow allocations return invalid without creating slabs.
  CHECK(!arena.Allocate(0u).IsValid());
  CHECK(!arena.Allocate(257u).IsValid());
  CHECK(!arena.Allocate(512u).IsValid());
  CHECK(!arena.Allocate(std::numeric_limits<uint32_t>::max()).IsValid());
  CHECK(arena.SlabCount() == 0u);

  // Sub-allocation & 4-byte alignment rounding.
  const BufferArenaAlloc a0 = arena.Allocate(1u);
  CHECK(a0.IsValid() && a0.slab_index == 0u && a0.offset == 0u && a0.size == 4u);
  const BufferArenaAlloc a1 = arena.Allocate(5u);
  CHECK(a1.IsValid() && a1.slab_index == 0u && a1.offset == 4u && a1.size == 8u);
  const BufferArenaAlloc a2 = arena.Allocate(12u);
  CHECK(a2.IsValid() && a2.slab_index == 0u && a2.offset == 12u && a2.size == 12u);
  CHECK(arena.SlabCount() == 1u);
  CHECK(!arena.IsSlabEmpty(0u));
  CHECK(arena.SlabAllocatedBytes(0u) == 24u);

  // Free invalid/OOB handles are safe no-ops.
  arena.Free(BufferArenaAlloc{});
  arena.Free(BufferArenaAlloc{99u, 0u, 4u});
  arena.Free(BufferArenaAlloc{0u, 512u, 4u});
  CHECK(arena.SlabAllocatedBytes(0u) == 24u);

  // Free all three -> left, right, and middle coalescing restores a single full-slab free block.
  arena.Free(a0);  // free [0, 4)
  arena.Free(a2);  // free [12, 24) -> merges with trailing [24, 512) into [12, 512)
  CHECK(arena.FreeBlockCount(0u) == 2u);
  arena.Free(a1);  // free [4, 12) -> merges BOTH left [0, 4) and right [12, 512) into [0, 512)
  CHECK(arena.FreeBlockCount(0u) == 1u);
  CHECK(arena.IsSlabEmpty(0u));
  CHECK(arena.SlabAllocatedBytes(0u) == 0u);

  // Defensive double-free guard does not corrupt free list or allocated_bytes.
  arena.Free(a1);
  CHECK(arena.FreeBlockCount(0u) == 1u);
  CHECK(arena.IsSlabEmpty(0u));

  // Verify left-only coalescing and right-only coalescing independently.
  const BufferArenaAlloc b0 = arena.Allocate(64u);
  const BufferArenaAlloc b1 = arena.Allocate(64u);
  const BufferArenaAlloc b2 = arena.Allocate(64u);
  const BufferArenaAlloc b3 = arena.Allocate(64u);
  CHECK(b0.offset == 0u && b1.offset == 64u && b2.offset == 128u && b3.offset == 192u);
  // Left-only coalesce: free b0, then free b1 (b2 still allocated on right).
  arena.Free(b0);
  arena.Free(b1);
  const BufferArenaAlloc b01 = arena.Allocate(128u);
  CHECK(b01.IsValid() && b01.slab_index == 0u && b01.offset == 0u && b01.size == 128u);
  // Right-only coalesce: free b2, then free b01 -> merges [0, 128) + [128, 192) = [0, 192).
  arena.Free(b2);
  arena.Free(b01);
  const BufferArenaAlloc b012 = arena.Allocate(192u);
  CHECK(b012.IsValid() && b012.slab_index == 0u && b012.offset == 0u && b012.size == 192u);
  arena.Free(b012);
  arena.Free(b3);
  CHECK(arena.IsSlabEmpty(0u));
  CHECK(arena.FreeBlockCount(0u) == 1u);

  // Multi-slab overflow and first-fit reuse across slabs.
  const BufferArenaAlloc s0_a = arena.Allocate(256u);
  const BufferArenaAlloc s0_b = arena.Allocate(256u);
  CHECK(s0_a.slab_index == 0u && s0_a.offset == 0u);
  CHECK(s0_b.slab_index == 0u && s0_b.offset == 256u);
  CHECK(arena.FreeBlockCount(0u) == 0u);
  CHECK(arena.SlabAllocatedBytes(0u) == 512u);

  const BufferArenaAlloc s1_a = arena.Allocate(128u);
  CHECK(s1_a.IsValid() && s1_a.slab_index == 1u && s1_a.offset == 0u && s1_a.size == 128u);
  CHECK(arena.SlabCount() == 2u);

  // Free slab 0's first half -> subsequent 200B alloc reuses slab 0 (first-fit) instead of slab 1.
  arena.Free(s0_a);
  const BufferArenaAlloc s0_reuse = arena.Allocate(200u);
  CHECK(s0_reuse.IsValid() && s0_reuse.slab_index == 0u && s0_reuse.offset == 0u &&
        s0_reuse.size == 200u);
  CHECK(arena.SlabCount() == 2u);

  // Reset drops all slabs cleanly.
  arena.Reset();
  CHECK(arena.SlabCount() == 0u);
  CHECK(!arena.IsSlabEmpty(0u));
  const BufferArenaAlloc after_reset = arena.Allocate(64u);
  CHECK(after_reset.IsValid() && after_reset.slab_index == 0u && after_reset.offset == 0u);

  // Custom 16-byte alignment and explicit full-slab max_suballoc_size.
  NativeBufferArena arena16(128u, 16u, 128u);
  const BufferArenaAlloc full = arena16.Allocate(120u);
  CHECK(full.IsValid() && full.slab_index == 0u && full.offset == 0u && full.size == 128u);
  CHECK(arena16.FreeBlockCount(0u) == 0u);
  arena16.Free(full);
  CHECK(arena16.IsSlabEmpty(0u) && arena16.FreeBlockCount(0u) == 1u);
}

void TestPhysicalDirtyPageTrackerUnwatchAndWidening() {
  PhysicalDirtyPageTracker tracker;
  uint64_t last_gen = 0u;
  std::vector<std::pair<uint32_t, uint32_t>> ranges;

  // MarkWatchedRange return value: false on invalid, true on 0->1, false when already watched.
  CHECK(!tracker.MarkWatchedRange(0x1000u, 0u));
  CHECK(!tracker.MarkWatchedRange(0x20000000u, 4096u));
  CHECK(tracker.MarkWatchedRange(0x1000u, 8192u));   // pages 1..2: newly watched -> true
  CHECK(!tracker.MarkWatchedRange(0x1000u, 8192u));  // already watched -> false
  CHECK(!tracker.MarkWatchedRange(0x1234u, 200u));   // subset already watched -> false
  CHECK(tracker.MarkWatchedRange(0x1000u, 12288u));  // page 3 is new -> true
  CHECK(!tracker.MarkWatchedRange(0x1000u, 12288u)); // all 3 pages watched -> false

  // exact = true: clears only page 1's watched bit, marks dirty, returns aligned 4 KiB unwatch.
  uint32_t u_addr = 0xDEADBEEFu;
  uint32_t u_len = 0xDEADBEEFu;
  CHECK(tracker.RecordWriteAndUnwatch(0x1200u, 64u, true, u_addr, u_len));
  CHECK(u_addr == 0x1000u && u_len == 4096u);
  CHECK(tracker.DirtyGen() == 1u);

  // Writing page 1 again without re-watching: no overlap, no DirtyGen bump!
  CHECK(!tracker.RecordWriteAndUnwatch(0x1200u, 64u, true, u_addr, u_len));
  CHECK(u_addr == 0x1000u && u_len == 4096u);
  CHECK(tracker.DirtyGen() == 1u);

  // Page 1 can now be re-watched (returns true), while page 2 is still watched (returns false).
  CHECK(!tracker.MarkWatchedRange(0x2000u, 4096u));
  CHECK(tracker.MarkWatchedRange(0x1000u, 4096u));
  CHECK(tracker.DrainDirtyPages(last_gen, ranges));
  CHECK(ranges.size() == 1u && ranges[0].first == 0x1000u && ranges[0].second == 0x2000u);

  // Invalid / OOB RecordWriteAndUnwatch returns false with sentinel [0, 0xFFFFFFFF].
  CHECK(!tracker.RecordWriteAndUnwatch(0x1000u, 0u, false, u_addr, u_len));
  CHECK(u_addr == 0u && u_len == 0xFFFFFFFFu);
  CHECK(!tracker.RecordWriteAndUnwatch(0x20000000u, 4096u, false, u_addr, u_len));
  CHECK(u_addr == 0u && u_len == 0xFFFFFFFFu);
  CHECK(tracker.DirtyGen() == 1u);

  // exact = false widens to enclosing 64 KiB (16-page) block, clears all 16 watched bits,
  // and dirties ONLY the pages that were actually watched!
  tracker.Reset();
  last_gen = 0u;
  CHECK(tracker.MarkWatchedRange(10u * 4096u, 4096u));  // page 10 in block 0 (pages 0..15)
  CHECK(tracker.MarkWatchedRange(20u * 4096u, 4096u));  // page 20 in block 1 (pages 16..31, same 64b word!)

  // Write to unwatched page 12 in block 0 with exact=false: widens to pages 0..15, hits page 10 only.
  CHECK(tracker.RecordWriteAndUnwatch(12u * 4096u + 128u, 32u, false, u_addr, u_len));
  CHECK(u_addr == 0u && u_len == 64u * 1024u);
  CHECK(tracker.DirtyGen() == 1u);
  CHECK(tracker.DrainDirtyPages(last_gen, ranges));
  CHECK(ranges.size() == 1u);
  CHECK(ranges[0].first == 10u * 4096u && ranges[0].second == 11u * 4096u);

  // Page 10 is now unwatched (MarkWatchedRange returns true), while page 20 stays watched!
  CHECK(!tracker.MarkWatchedRange(20u * 4096u, 4096u));
  // Writing block 0 again when no pages are watched: returns false, no DirtyGen bump, widened range.
  CHECK(!tracker.RecordWriteAndUnwatch(12u * 4096u, 4096u, false, u_addr, u_len));
  CHECK(u_addr == 0u && u_len == 64u * 1024u);
  CHECK(tracker.DirtyGen() == 1u);
  CHECK(tracker.MarkWatchedRange(10u * 4096u, 4096u));

  // Cross-block !exact write spanning pages 15..16 widens to [0, 128 KiB) and hits pages 10 and 20.
  CHECK(tracker.RecordWriteAndUnwatch(15u * 4096u + 2048u, 4096u, false, u_addr, u_len));
  CHECK(u_addr == 0u && u_len == 128u * 1024u);
  CHECK(tracker.DirtyGen() == 2u);
  CHECK(tracker.DrainDirtyPages(last_gen, ranges));
  CHECK(ranges.size() == 2u);
  CHECK(ranges[0].first == 10u * 4096u && ranges[0].second == 11u * 4096u);
  CHECK(ranges[1].first == 20u * 4096u && ranges[1].second == 21u * 4096u);

  // Top-of-RAM !exact widening clamps safely to the last 64 KiB block [0x1FFF0000, 0x20000000).
  CHECK(tracker.MarkWatchedRange(0x1FFFF000u, 4096u));
  CHECK(tracker.RecordWriteAndUnwatch(0x1FFFF800u, 64u, false, u_addr, u_len));
  CHECK(u_addr == 0x1FFF0000u && u_len == 64u * 1024u);
}

void TestResolveRtAliasSwizzleAndSigns() {
  // 1) k_32_FLOAT (36u): (R, 1, 1, 1) with signed mode cleared; RGBA -> RRRR.
  {
    const uint8_t guest_swiz[4] = {0u, 5u, 5u, 5u};
    const uint8_t guest_sgn[4] = {1u, 1u, 1u, 1u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = true;
    ResolveRtAliasSwizzleAndSigns(36u, false, false, guest_swiz, guest_sgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 5u && out_swiz[2] == 5u && out_swiz[3] == 5u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);

    const uint8_t rgba[4] = {0u, 1u, 2u, 3u};
    ResolveRtAliasSwizzleAndSigns(36u | 0xFFFFFFC0u, false, true, rgba, guest_sgn, out_swiz,
                                  out_sgn, out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 0u && out_swiz[2] == 0u && out_swiz[3] == 0u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);
  }

  // 2) depth_alias: [0, 1, 5, 5] -> [0, 0, 5, 5] with signed cleared regardless of guest_fmt.
  {
    const uint8_t guest_swiz[4] = {0u, 1u, 5u, 5u};
    const uint8_t guest_sgn[4] = {1u, 1u, 1u, 1u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = true;
    ResolveRtAliasSwizzleAndSigns(22u, true, false, guest_swiz, guest_sgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 0u && out_swiz[2] == 5u && out_swiz[3] == 5u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);
  }

  // 3) k_8_8_8_8* (6u, 14u, 50u, 62u): copy_dest_swap=true composes {2,1,0,3} -> [2,1,0,3]->[0,1,2,3]
  //    and [2,1,0,5]->[0,1,2,5]; copy_dest_swap=false (D3DFMT_A8B8G8R8) keeps [0,1,2,3]->[0,1,2,3].
  for (uint32_t fmt : {6u, 14u, 50u, 62u}) {
    const uint8_t bgra[4] = {2u, 1u, 0u, 3u};
    const uint8_t xrgb[4] = {2u, 1u, 0u, 5u};
    const uint8_t rgba[4] = {0u, 1u, 2u, 3u};
    const uint8_t unsgn[4] = {0u, 0u, 0u, 0u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = true;

    ResolveRtAliasSwizzleAndSigns(fmt, false, true, bgra, unsgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 3u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);

    ResolveRtAliasSwizzleAndSigns(fmt, false, true, xrgb, unsgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 5u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);

    ResolveRtAliasSwizzleAndSigns(fmt, false, false, rgba, unsgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 3u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);

    const uint8_t sgn_b[4] = {1u, 0u, 3u, 0u};
    ResolveRtAliasSwizzleAndSigns(fmt, false, true, bgra, sgn_b, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 3u);
    CHECK(out_sgn[0] == 3u && out_sgn[1] == 0u && out_sgn[2] == 1u && out_sgn[3] == 0u);
    CHECK(out_unorm_signed);
  }

  // 4) k_2_10_10_10 (7u) & k_2_10_10_10_AS_16_16_16_16 (54u, Photo Mode DoF):
  //    copy_dest_swap=true unswaps [2,1,0,3] -> [0,1,2,3].
  for (uint32_t fmt : {7u, 54u}) {
    const uint8_t bgra[4] = {2u, 1u, 0u, 3u};
    const uint8_t unsgn[4] = {0u, 0u, 0u, 0u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = true;
    ResolveRtAliasSwizzleAndSigns(fmt, false, true, bgra, unsgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 3u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);
  }

  // 5) k_5_6_5 (4u, Alpha-152 RT alias): copy_dest_swap=true preserves RGBB replication and
  //    unswaps D3DFMT_R5G6B5 [2,1,0,5] -> [0,1,2,5] and [2,1,0,3] -> [0,1,2,0].
  {
    const uint8_t xrgb[4] = {2u, 1u, 0u, 5u};
    const uint8_t bgra[4] = {2u, 1u, 0u, 3u};
    const uint8_t rgba[4] = {0u, 1u, 2u, 3u};
    const uint8_t unsgn[4] = {0u, 0u, 0u, 0u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = true;

    ResolveRtAliasSwizzleAndSigns(4u, false, true, xrgb, unsgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 5u);
    CHECK(!out_unorm_signed);

    ResolveRtAliasSwizzleAndSigns(4u, false, true, bgra, unsgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 0u);
    CHECK(!out_unorm_signed);

    ResolveRtAliasSwizzleAndSigns(4u, false, false, rgba, unsgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 2u);
    CHECK(!out_unorm_signed);
  }

  // 6) 4-ch float (32u, 38u) & 2-ch float (31u, 37u): signed cleared, copy_dest_swap respected on 4-ch.
  {
    const uint8_t rgba[4] = {0u, 1u, 2u, 3u};
    const uint8_t bgra[4] = {2u, 1u, 0u, 3u};
    const uint8_t sgn[4] = {1u, 1u, 1u, 1u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = true;
    ResolveRtAliasSwizzleAndSigns(32u, false, false, rgba, sgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 3u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);

    ResolveRtAliasSwizzleAndSigns(38u, false, true, bgra, sgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 2u && out_swiz[3] == 3u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);

    ResolveRtAliasSwizzleAndSigns(31u, false, true, rgba, sgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 1u && out_swiz[3] == 1u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);

    ResolveRtAliasSwizzleAndSigns(37u, false, false, rgba, sgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 1u && out_swiz[3] == 1u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(!out_unorm_signed);
  }

  // 7) 1-ch UNORM (2u, 24u) & 2-ch UNORM (10u): never R/B swap even when copy_dest_swap=true.
  {
    const uint8_t rgba[4] = {0u, 1u, 2u, 3u};
    const uint8_t sgn[4] = {1u, 0u, 0u, 0u};
    uint8_t out_swiz[4]{};
    uint8_t out_sgn[4]{};
    bool out_unorm_signed = false;
    ResolveRtAliasSwizzleAndSigns(2u, false, true, rgba, sgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 0u && out_swiz[2] == 0u && out_swiz[3] == 0u);
    CHECK(out_sgn[0] == 1u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(out_unorm_signed);

    const uint8_t a8_swiz[4] = {4u, 4u, 4u, 0u};  // D3DFMT_A8 (0, 0, 0, R)
    out_unorm_signed = false;
    ResolveRtAliasSwizzleAndSigns(2u, false, true, a8_swiz, sgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 4u && out_swiz[1] == 4u && out_swiz[2] == 4u && out_swiz[3] == 0u);
    CHECK(out_sgn[0] == 0u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 1u);
    CHECK(out_unorm_signed);

    out_unorm_signed = false;
    ResolveRtAliasSwizzleAndSigns(10u, false, true, rgba, sgn, out_swiz, out_sgn,
                                  out_unorm_signed);
    CHECK(out_swiz[0] == 0u && out_swiz[1] == 1u && out_swiz[2] == 1u && out_swiz[3] == 1u);
    CHECK(out_sgn[0] == 1u && out_sgn[1] == 0u && out_sgn[2] == 0u && out_sgn[3] == 0u);
    CHECK(out_unorm_signed);
  }
}

void TestPackTexBorderFlags() {
  static_assert(PackTexBorderFlags(NativeSamplerKey{2u, 2u, 2u, 1u, 1u}, 3u) == 0u);
  static_assert(PackTexBorderFlags(NativeSamplerKey{6u, 2u, 2u, 1u, 1u}, 1u) == (1u | (1u << 3u)));
  static_assert(PackTexBorderFlags(NativeSamplerKey{6u, 6u, 6u, 0u, 0u}, 3u) == (7u | (3u << 3u)));

  Draw3DTexBinding tb{};
  CHECK(tb.border_color == 0u);

  // No axis == 6 returns 0 regardless of clamp mode (0..5, 7) or border_color.
  for (uint8_t cm : {0u, 1u, 2u, 3u, 4u, 5u, 7u}) {
    for (uint8_t bc = 0u; bc < 4u; ++bc) {
      CHECK(PackTexBorderFlags(NativeSamplerKey{cm, cm, cm, 1u, 1u}, bc) == 0u);
    }
  }

  // Exhaustively verify all non-empty combinations of clamp_u/v/w == 6 with border colors 0..3.
  for (uint32_t mask = 1u; mask <= 7u; ++mask) {
    const NativeSamplerKey smp{
        static_cast<uint8_t>((mask & 1u) ? 6u : 2u),
        static_cast<uint8_t>((mask & 2u) ? 6u : 0u),
        static_cast<uint8_t>((mask & 4u) ? 6u : 1u),
        1u,
        1u,
    };
    for (uint8_t bc = 0u; bc < 4u; ++bc) {
      const uint32_t expected = mask | (static_cast<uint32_t>(bc) << 3u);
      CHECK(PackTexBorderFlags(smp, bc) == expected);
      // Upper bits of border_color are masked to 2 bits.
      CHECK(PackTexBorderFlags(smp, static_cast<uint8_t>(bc | 0xFCu)) == expected);
    }
  }
}

void TestNativeFrameTimingWindowAndTelemetryHelpers() {
  static_assert(ComputeNativeExecCpuMs(5000u, 1000u, 0u) == 0.0);
  static_assert(ComputeNativeAvgKbPerFrame(2048u, 0u) == 0.0);

  CHECK(ApproxEq(static_cast<float>(ComputeNativeExecCpuMs(120000u, 30000u, 60u)), 2.5f));
  CHECK(ApproxEq(static_cast<float>(ComputeNativeAvgKbPerFrame(61440u, 60u)), 1.0f));

  // Rolling 1-second window accumulation and rollover.
  NativeFrameTimingWindow win;
  CHECK(win.Snapshot().window_frames == 0u);
  CHECK(win.Snapshot().window_seconds == 0.0);
  CHECK(win.Snapshot().gpu_thread_cpu_ms == 0.0);

  const int64_t t0 = 10000000000LL;
  // First sample anchors window at t0.
  CHECK(!win.RecordSample(t0, 2000u, 1u, 1u));
  // 59 more samples across 983 ms -> still under 1 second.
  for (int i = 1; i < 60; ++i) {
    CHECK(!win.RecordSample(t0 + static_cast<int64_t>(i) * 16000000LL, 2000u, 1u, 1u));
  }
  CHECK(win.Snapshot().window_frames == 0u);
  // Sample at t0 + 1.0 s triggers rollover with 61 frames @ 2.0 ms avg.
  CHECK(win.RecordSample(t0 + 1000000000LL, 2000u, 1u, 1u));
  const NativeTimingWindowSnapshot s1 = win.Snapshot();
  CHECK(s1.window_frames == 61u);
  CHECK(s1.window_submissions == 61u);
  CHECK(ApproxEq(static_cast<float>(s1.window_seconds), 1.0f));
  CHECK(ApproxEq(static_cast<float>(s1.gpu_thread_cpu_ms), 2.0f));

  // Second window: mix of executed frames (1) and blit-only presents (0) totals 4 frames, 12 ms CPU.
  CHECK(!win.RecordSample(t0 + 1250000000LL, 2500u, 1u, 1u));
  CHECK(!win.RecordSample(t0 + 1500000000LL, 500u, 0u, 0u));
  CHECK(!win.RecordSample(t0 + 1750000000LL, 3000u, 1u, 1u));
  CHECK(win.RecordSample(t0 + 2000000000LL, 6000u, 2u, 2u));
  const NativeTimingWindowSnapshot s2 = win.Snapshot();
  CHECK(s2.window_frames == 4u);
  CHECK(s2.window_submissions == 4u);
  CHECK(ApproxEq(static_cast<float>(s2.window_seconds), 1.0f));
  CHECK(ApproxEq(static_cast<float>(s2.gpu_thread_cpu_ms), 3.0f));

  // Idle window (0 executed frames over 1.5 s) reports 0.0 ms/frame without divide-by-zero.
  CHECK(win.RecordSample(t0 + 3500000000LL, 400u, 0u, 0u));
  const NativeTimingWindowSnapshot s3 = win.Snapshot();
  CHECK(s3.window_frames == 0u);
  CHECK(s3.window_submissions == 0u);
  CHECK(ApproxEq(static_cast<float>(s3.window_seconds), 1.5f));
  CHECK(s3.gpu_thread_cpu_ms == 0.0);

  // Backwards clock jump re-anchors without clearing previous snapshot or crashing.
  CHECK(!win.RecordSample(t0 + 1000000000LL, 4000u, 1u, 1u));
  CHECK(win.Snapshot().window_seconds == s3.window_seconds);
  CHECK(win.RecordSample(t0 + 2000000000LL, 6000u, 1u, 1u));
  const NativeTimingWindowSnapshot s4 = win.Snapshot();
  CHECK(s4.window_frames == 2u);
  CHECK(ApproxEq(static_cast<float>(s4.gpu_thread_cpu_ms), 5.0f));

  // Reset clears snapshot and anchor.
  win.Reset();
  CHECK(win.Snapshot().window_frames == 0u);
  CHECK(win.Snapshot().window_seconds == 0.0);
  CHECK(win.Snapshot().gpu_thread_cpu_ms == 0.0);

  // Non-positive window_ns falls back safely to 1 s default.
  NativeFrameTimingWindow bad_win(0);
  CHECK(!bad_win.RecordSample(1000LL, 1000u, 1u, 1u));
  CHECK(!bad_win.RecordSample(500000000LL, 1000u, 1u, 1u));
  CHECK(bad_win.RecordSample(1000001000LL, 1000u, 1u, 1u));
  CHECK(bad_win.Snapshot().window_frames == 3u);

  // Slow-frame log policy: >= 25 ms threshold, capped at 32 logs per session.
  using doa4::native_render::kMaxSlowFrameLogs;
  using doa4::native_render::kSlowFrameLogThresholdUs;
  using doa4::native_render::ShouldLogSlowFrame;
  static_assert(kSlowFrameLogThresholdUs == 25000u);
  static_assert(kMaxSlowFrameLogs == 32u);
  static_assert(!ShouldLogSlowFrame(0u, 0u));
  static_assert(!ShouldLogSlowFrame(24999u, 0u));
  static_assert(ShouldLogSlowFrame(25000u, 0u));
  static_assert(ShouldLogSlowFrame(25000u, 31u));
  static_assert(!ShouldLogSlowFrame(25000u, 32u));
  static_assert(!ShouldLogSlowFrame(500000u, 32u));
  CHECK(!ShouldLogSlowFrame(24999u, 0u));
  CHECK(ShouldLogSlowFrame(25000u, 0u));
  CHECK(ShouldLogSlowFrame(100000u, 31u));
  CHECK(!ShouldLogSlowFrame(100000u, 32u));
  CHECK(!ShouldLogSlowFrame(100000u, 33u));

  // CaptureTelemetry::Accumulate sums counters and takes max of peak gauges.
  CaptureTelemetry a{};
  a.stream_vb_hits = 10u;
  a.stream_vb_promotions = 2u;
  a.stream_vb_demotions = 1u;
  a.stream_vb_midframe_mutations = 4u;
  a.max_stream_vb_midframe_mut_bytes = 32768u;
  a.max_dirty_vb_bytes = 512000u;
  a.dirty_vb_over_cap_count = 3u;
  a.dirty_ib_count = 4u;
  a.dirty_tex_count = 5u;
  a.destroy_vb_evicts = 6u;
  a.destroy_ib_evicts = 7u;
  a.destroy_tex_evicts = 8u;
  a.destroy_rt_evicts = 9u;
  a.untile_us_total = 12345u;
  a.const_pool_bytes_total = 40960u;
  a.inline_vb_bytes_total = 81920u;
  a.capture_frames = 100u;
  a.max_frame_untile_us = 12000u;
  a.untile_spikes_gt8ms = 3u;
  a.max_frame_drain_us = 4500u;
  a.max_frame_tex_uploads = 24u;

  CaptureTelemetry b{};
  b.stream_vb_hits = 20u;
  b.stream_vb_promotions = 3u;
  b.stream_vb_demotions = 2u;
  b.stream_vb_midframe_mutations = 6u;
  b.max_stream_vb_midframe_mut_bytes = 16384u;  // smaller than a -> keep a's max
  b.max_dirty_vb_bytes = 262144u;  // smaller than a -> keep a's max
  b.dirty_vb_over_cap_count = 1u;
  b.dirty_ib_count = 2u;
  b.dirty_tex_count = 3u;
  b.destroy_vb_evicts = 4u;
  b.destroy_ib_evicts = 5u;
  b.destroy_tex_evicts = 6u;
  b.destroy_rt_evicts = 7u;
  b.untile_us_total = 54321u;
  b.const_pool_bytes_total = 10240u;
  b.inline_vb_bytes_total = 20480u;
  b.capture_frames = 50u;
  b.max_frame_untile_us = 9000u;  // smaller than a -> keep a's max
  b.untile_spikes_gt8ms = 2u;
  b.max_frame_drain_us = 1500u;  // smaller than a -> keep a's max
  b.max_frame_tex_uploads = 10u;  // smaller than a -> keep a's max

  a.Accumulate(b);
  CHECK(a.stream_vb_hits == 30u);
  CHECK(a.stream_vb_promotions == 5u);
  CHECK(a.stream_vb_demotions == 3u);
  CHECK(a.stream_vb_midframe_mutations == 10u);
  CHECK(a.max_stream_vb_midframe_mut_bytes == 32768u);
  CHECK(a.max_dirty_vb_bytes == 512000u);
  CHECK(a.dirty_vb_over_cap_count == 4u);
  CHECK(a.dirty_ib_count == 6u);
  CHECK(a.dirty_tex_count == 8u);
  CHECK(a.destroy_vb_evicts == 10u);
  CHECK(a.destroy_ib_evicts == 12u);
  CHECK(a.destroy_tex_evicts == 14u);
  CHECK(a.destroy_rt_evicts == 16u);
  CHECK(a.untile_us_total == 66666u);
  CHECK(a.const_pool_bytes_total == 51200u);
  CHECK(a.inline_vb_bytes_total == 102400u);
  CHECK(a.capture_frames == 150u);
  CHECK(a.max_frame_untile_us == 12000u);
  CHECK(a.untile_spikes_gt8ms == 5u);
  CHECK(a.max_frame_drain_us == 4500u);
  CHECK(a.max_frame_tex_uploads == 24u);

  CaptureTelemetry c{};
  c.max_dirty_vb_bytes = 1048576u;  // larger than a -> update max
  c.max_stream_vb_midframe_mut_bytes = 65536u;
  c.max_frame_untile_us = 21000u;
  c.untile_spikes_gt8ms = 4u;
  c.max_frame_drain_us = 7700u;
  c.max_frame_tex_uploads = 48u;
  a.Accumulate(c);
  CHECK(a.max_dirty_vb_bytes == 1048576u);
  CHECK(a.max_stream_vb_midframe_mut_bytes == 65536u);
  CHECK(a.max_frame_untile_us == 21000u);
  CHECK(a.untile_spikes_gt8ms == 9u);
  CHECK(a.max_frame_drain_us == 7700u);
  CHECK(a.max_frame_tex_uploads == 48u);

  // CaptureTelemetry::CommitFrameSpikes updates per-frame peaks and >= 8 ms untile spike count.
  static_assert(CaptureTelemetry::kUntileSpikeThresholdUs == 8000u);
  CaptureTelemetry spikes{};
  spikes.CommitFrameSpikes(7999u, 1200u, 4u);
  CHECK(spikes.max_frame_untile_us == 7999u);
  CHECK(spikes.untile_spikes_gt8ms == 0u);
  CHECK(spikes.max_frame_drain_us == 1200u);
  CHECK(spikes.max_frame_tex_uploads == 4u);

  spikes.CommitFrameSpikes(8000u, 500u, 12u);
  CHECK(spikes.max_frame_untile_us == 8000u);
  CHECK(spikes.untile_spikes_gt8ms == 1u);
  CHECK(spikes.max_frame_drain_us == 1200u);
  CHECK(spikes.max_frame_tex_uploads == 12u);

  spikes.CommitFrameSpikes(15250u, 3400u, 2u);
  CHECK(spikes.max_frame_untile_us == 15250u);
  CHECK(spikes.untile_spikes_gt8ms == 2u);
  CHECK(spikes.max_frame_drain_us == 3400u);
  CHECK(spikes.max_frame_tex_uploads == 12u);

  spikes.CommitFrameSpikes(0u, 0u, 0u);
  CHECK(spikes.max_frame_untile_us == 15250u);
  CHECK(spikes.untile_spikes_gt8ms == 2u);
  CHECK(spikes.max_frame_drain_us == 3400u);
  CHECK(spikes.max_frame_tex_uploads == 12u);
}

void TestPhysicalDirtyPageTrackerSoftWatch() {
  static_assert(PhysicalDirtyPageTracker::kSoftWatchFrames == 8u);

  PhysicalDirtyPageTracker tracker;
  uint64_t soft_gen = 0u;
  uint64_t hard_gen = 0u;
  std::vector<std::pair<uint32_t, uint32_t>> promote;
  std::vector<std::pair<uint32_t, uint32_t>> soft_dirty;
  std::vector<std::pair<uint32_t, uint32_t>> hard_dirty;

  // Fresh tracker: zero-length / OOB NoteSoftWatchedRange are safe no-ops; empty EndSoftWatchFrame
  // emits no promotions and no soft dirty ranges.
  CHECK(tracker.SoftDirtyGen() == 0u);
  CHECK(!tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
  tracker.NoteSoftWatchedRange(0x1000u, 0u);
  tracker.NoteSoftWatchedRange(0x20000000u, 4096u);
  tracker.EndSoftWatchFrame(promote);
  CHECK(promote.empty());
  CHECK(tracker.SoftDirtyGen() == 0u);
  CHECK(!tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
  tracker.Reset();

  // Set up pages spanning word 0 and word 1:
  // - kPageP (page 16): stays watched all 16 frames -> promotes to hard watch at frame 16.
  // - kPageQ (page 18): watched frames 1..8, stopped using frames 9..16 -> NOT promoted at frame 16.
  // - kPageR (page 22): watched frames 1..16, but rewritten on frame 10 via RecordWriteAndUnwatch
  //   -> soft_pages_[0|1] cleared, stays soft at frame 16 (NOT promoted).
  // - kPageS (page 20): first watched on frame 9 -> only ages to soft_pages_[1] at frame 16 (NOT promoted).
  // - kPageCross (pages 63..64): contiguous across 64-bit word boundary -> coalesces to 8 KiB promote.
  constexpr uint32_t kPageP = 16u * 4096u;
  constexpr uint32_t kPageQ = 18u * 4096u;
  constexpr uint32_t kPageS = 20u * 4096u;
  constexpr uint32_t kPageR = 22u * 4096u;
  constexpr uint32_t kPageCross = 63u * 4096u;

  // Frames 1..7: each EndSoftWatchFrame produces soft dirty ranges for defensive refresh,
  // clears watched_pages_, and emits no hard promotions. Repeated NoteSoftWatchedRange calls
  // must NOT reset page age.
  for (uint32_t frame = 1u; frame <= 7u; ++frame) {
    CHECK(tracker.MarkWatchedRange(kPageP, 4096u));
    tracker.NoteSoftWatchedRange(kPageP, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageQ, 4096u));
    tracker.NoteSoftWatchedRange(kPageQ, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageR, 4096u));
    tracker.NoteSoftWatchedRange(kPageR, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageCross, 8192u));
    tracker.NoteSoftWatchedRange(kPageCross, 8192u);

    tracker.EndSoftWatchFrame(promote);
    CHECK(promote.empty());
    CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
    CHECK(soft_dirty.size() == 4u);
    CHECK(soft_dirty[0].first == kPageP && soft_dirty[0].second == kPageP + 4096u);
    CHECK(soft_dirty[1].first == kPageQ && soft_dirty[1].second == kPageQ + 4096u);
    CHECK(soft_dirty[2].first == kPageR && soft_dirty[2].second == kPageR + 4096u);
    CHECK(soft_dirty[3].first == kPageCross && soft_dirty[3].second == kPageCross + 8192u);
    CHECK(!tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
  }

  // Frame 8: ages soft_pages_[0] -> soft_pages_[1], still no hard promotion yet, still soft-dirty.
  {
    CHECK(tracker.MarkWatchedRange(kPageP, 4096u));
    tracker.NoteSoftWatchedRange(kPageP, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageQ, 4096u));
    tracker.NoteSoftWatchedRange(kPageQ, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageR, 4096u));
    tracker.NoteSoftWatchedRange(kPageR, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageCross, 8192u));
    tracker.NoteSoftWatchedRange(kPageCross, 8192u);

    tracker.EndSoftWatchFrame(promote);
    CHECK(promote.empty());
    CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
    CHECK(soft_dirty.size() == 4u);
  }

  // Frames 9..15:
  // - P & Cross remain watched (NoteSoftWatchedRange must keep them in soft_pages_[1]).
  // - Q is no longer watched (simulates stopped-using resource).
  // - S is newly added on frame 9 into soft_pages_[0].
  // - R gets a real write via RecordWriteAndUnwatch on frame 10, clearing soft_pages_[0] & [1]
  //   so its subsequent NoteSoftWatchedRange starts fresh in soft_pages_[0].
  for (uint32_t frame = 9u; frame <= 15u; ++frame) {
    CHECK(tracker.MarkWatchedRange(kPageP, 4096u));
    tracker.NoteSoftWatchedRange(kPageP, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageS, 4096u));
    tracker.NoteSoftWatchedRange(kPageS, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageR, 4096u));
    tracker.NoteSoftWatchedRange(kPageR, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageCross, 8192u));
    tracker.NoteSoftWatchedRange(kPageCross, 8192u);

    if (frame == 10u) {
      uint32_t u_addr = 0u;
      uint32_t u_len = 0u;
      CHECK(tracker.RecordWriteAndUnwatch(kPageR, 4096u, true, u_addr, u_len));
      CHECK(u_addr == kPageR && u_len == 4096u);
      CHECK(tracker.DrainDirtyPages(hard_gen, hard_dirty));
      CHECK(hard_dirty.size() == 1u && hard_dirty[0].first == kPageR);
      // Re-watch R after the write -> enters soft_pages_[0] fresh!
      CHECK(tracker.MarkWatchedRange(kPageR, 4096u));
      tracker.NoteSoftWatchedRange(kPageR, 4096u);
    }

    tracker.EndSoftWatchFrame(promote);
    CHECK(promote.empty());
    CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
    // P, S, R, Cross (Q is unwatched and must NOT appear).
    CHECK(soft_dirty.size() == 4u);
    CHECK(soft_dirty[0].first == kPageP && soft_dirty[0].second == kPageP + 4096u);
    CHECK(soft_dirty[1].first == kPageS && soft_dirty[1].second == kPageS + 4096u);
    CHECK(soft_dirty[2].first == kPageR && soft_dirty[2].second == kPageR + 4096u);
    CHECK(soft_dirty[3].first == kPageCross && soft_dirty[3].second == kPageCross + 8192u);
  }

  // Frame 16: promotes ONLY still-watched aged pages (kPageP and coalesced kPageCross).
  // Q (unwatched), S (added frame 9), and R (rewritten frame 10) must NOT promote!
  {
    CHECK(tracker.MarkWatchedRange(kPageP, 4096u));
    tracker.NoteSoftWatchedRange(kPageP, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageS, 4096u));
    tracker.NoteSoftWatchedRange(kPageS, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageR, 4096u));
    tracker.NoteSoftWatchedRange(kPageR, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageCross, 8192u));
    tracker.NoteSoftWatchedRange(kPageCross, 8192u);

    tracker.EndSoftWatchFrame(promote);
    CHECK(promote.size() == 2u);
    CHECK(promote[0].first == kPageP && promote[0].second == 4096u);
    CHECK(promote[1].first == kPageCross && promote[1].second == 8192u);

    // Promoted pages stay marked watched so host hard-watch state matches watched_pages_,
    // while still-soft S & R and unwatched Q are not marked watched.
    CHECK(!tracker.MarkWatchedRange(kPageP, 4096u));
    CHECK(!tracker.MarkWatchedRange(kPageCross, 8192u));
    CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
    CHECK(soft_dirty.size() == 4u);
  }

  // Frame 17 (without re-watching S/R): promoted pages P & Cross have exited soft_pages_,
  // so EndSoftWatchFrame produces zero promotions and zero soft dirty ranges.
  {
    tracker.EndSoftWatchFrame(promote);
    CHECK(promote.empty());
    CHECK(!tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));

    // Hard write to promoted kPageP still triggers RecordWriteAndUnwatch -> DrainDirtyPages!
    uint32_t u_addr = 0u;
    uint32_t u_len = 0u;
    CHECK(tracker.RecordWriteAndUnwatch(kPageP, 4096u, true, u_addr, u_len));
    CHECK(u_addr == kPageP && u_len == 4096u);
    CHECK(tracker.DrainDirtyPages(hard_gen, hard_dirty));
    CHECK(hard_dirty.size() == 1u && hard_dirty[0].first == kPageP);
  }

  // Widened !exact RecordWriteAndUnwatch clears soft_pages_ across the enclosing 64 KiB block.
  {
    tracker.Reset();
    soft_gen = 0u;
    constexpr uint32_t kBlockPage = 32u * 4096u;  // page 32 (block 2: pages 32..47)
    for (uint32_t frame = 1u; frame <= 8u; ++frame) {
      CHECK(tracker.MarkWatchedRange(kBlockPage, 4096u));
      tracker.NoteSoftWatchedRange(kBlockPage, 4096u);
      tracker.EndSoftWatchFrame(promote);
      CHECK(promote.empty());
      (void)tracker.DrainSoftDirtyPages(soft_gen, soft_dirty);
    }
    // Page 32 is now in soft_pages_[1]. Write to sibling page 35 with exact=false -> clears block 2!
    CHECK(tracker.MarkWatchedRange(kBlockPage, 4096u));
    tracker.NoteSoftWatchedRange(kBlockPage, 4096u);
    uint32_t u_addr = 0u;
    uint32_t u_len = 0u;
    CHECK(tracker.RecordWriteAndUnwatch(35u * 4096u, 4096u, false, u_addr, u_len));
    CHECK(u_addr == kBlockPage && u_len == 64u * 1024u);
    // Re-watch for frames 9..16 -> must NOT promote at frame 16 because age was cleared!
    for (uint32_t frame = 9u; frame <= 16u; ++frame) {
      CHECK(tracker.MarkWatchedRange(kBlockPage, 4096u));
      tracker.NoteSoftWatchedRange(kBlockPage, 4096u);
      tracker.EndSoftWatchFrame(promote);
      CHECK(promote.empty());
      (void)tracker.DrainSoftDirtyPages(soft_gen, soft_dirty);
    }
  }

  // Reset clears soft_pages_, soft_dirty_pages_, soft_dirty_gen_, and frame counter.
  {
    CHECK(tracker.MarkWatchedRange(kPageP, 4096u));
    tracker.NoteSoftWatchedRange(kPageP, 4096u);
    tracker.EndSoftWatchFrame(promote);
    CHECK(tracker.SoftDirtyGen() > 0u);
    tracker.Reset();
    CHECK(tracker.SoftDirtyGen() == 0u);
    soft_gen = 0u;
    CHECK(!tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
    tracker.EndSoftWatchFrame(promote);
    CHECK(promote.empty());
    CHECK(tracker.SoftDirtyGen() == 0u);
  }

  // 1) NoteSoftWatchedRange ignores pages cleared by RecordWriteAndUnwatch (Race 2b guard).
  {
    tracker.Reset();
    soft_gen = 0u;
    hard_gen = 0u;
    constexpr uint32_t kPageA = 40u * 4096u;
    constexpr uint32_t kPageB = 41u * 4096u;
    CHECK(tracker.MarkWatchedRange(kPageA, 8192u));
    uint32_t u_addr = 0u;
    uint32_t u_len = 0u;
    CHECK(tracker.RecordWriteAndUnwatch(kPageA, 4096u, true, u_addr, u_len));
    CHECK(u_addr == kPageA && u_len == 4096u);
    CHECK(tracker.DrainDirtyPages(hard_gen, hard_dirty));
    CHECK(hard_dirty.size() == 1u && hard_dirty[0].first == kPageA);

    // Delayed NoteSoftWatchedRange across [kPageA, kPageB]: kPageA is no longer watched so it must
    // NOT be resurrected in soft_pages_, while still-watched kPageB enters soft_pages_[0].
    tracker.NoteSoftWatchedRange(kPageA, 8192u);
    CHECK(!tracker.HasSoftWatchedRange(kPageA, 4096u));
    CHECK(tracker.HasSoftWatchedRange(kPageB, 4096u));

    // Re-watching kPageA hard (without NoteSoftWatchedRange) must leave kPageA out of soft_dirty.
    CHECK(tracker.MarkWatchedRange(kPageA, 4096u));
    tracker.EndSoftWatchFrame(promote);
    CHECK(promote.empty());
    CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
    CHECK(soft_dirty.size() == 1u);
    CHECK(soft_dirty[0].first == kPageB && soft_dirty[0].second == kPageB + 4096u);
    // kPageA stayed hard-watched, whereas kPageB was unwatched by EndSoftWatchFrame.
    CHECK(!tracker.MarkWatchedRange(kPageA, 4096u));
    CHECK(tracker.MarkWatchedRange(kPageB, 4096u));
  }

  // 2) EndSoftWatchFrame(promote, /*advance_age=*/false) flushes still_soft pages to
  //    soft_dirty_pages_ and clears watched_pages_ WITHOUT advancing age or promoting.
  {
    tracker.Reset();
    soft_gen = 0u;
    constexpr uint32_t kPageDiscard = 48u * 4096u;

    // 20 consecutive advance_age=false flushes never age or promote, yet always flush soft_dirty
    // and clear watched_pages_.
    for (uint32_t i = 0u; i < 20u; ++i) {
      CHECK(tracker.MarkWatchedRange(kPageDiscard, 4096u));
      tracker.NoteSoftWatchedRange(kPageDiscard, 4096u);
      const uint64_t prev_soft_gen = tracker.SoftDirtyGen();
      tracker.EndSoftWatchFrame(promote, false);
      CHECK(promote.empty());
      CHECK(tracker.SoftDirtyGen() == prev_soft_gen + 1u);
      CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
      CHECK(soft_dirty.size() == 1u);
      CHECK(soft_dirty[0].first == kPageDiscard && soft_dirty[0].second == kPageDiscard + 4096u);
    }

    // Now run 15 accepted frames (advance_age=true): still no promotion (proves the 20 discard
    // flushes did not increment soft_watch_frames_).
    for (uint32_t frame = 1u; frame <= 15u; ++frame) {
      CHECK(tracker.MarkWatchedRange(kPageDiscard, 4096u));
      tracker.NoteSoftWatchedRange(kPageDiscard, 4096u);
      tracker.EndSoftWatchFrame(promote, true);
      CHECK(promote.empty());
      CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
      CHECK(soft_dirty.size() == 1u && soft_dirty[0].first == kPageDiscard);
    }

    // An advance_age=false flush right before frame 16 still flushes without promoting.
    CHECK(tracker.MarkWatchedRange(kPageDiscard, 4096u));
    tracker.NoteSoftWatchedRange(kPageDiscard, 4096u);
    tracker.EndSoftWatchFrame(promote, false);
    CHECK(promote.empty());
    CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
    CHECK(soft_dirty.size() == 1u && soft_dirty[0].first == kPageDiscard);

    // Accepted frame 16 promotes kPageDiscard to hard watch right on schedule.
    CHECK(tracker.MarkWatchedRange(kPageDiscard, 4096u));
    tracker.NoteSoftWatchedRange(kPageDiscard, 4096u);
    tracker.EndSoftWatchFrame(promote, true);
    CHECK(promote.size() == 1u);
    CHECK(promote[0].first == kPageDiscard && promote[0].second == 4096u);
  }

  // 3) RecordWriteAndUnwatch on a soft-watched page whose watched_pages_ bit was already cleared
  //    by EndSoftWatchFrame STILL returns overlapped==true, sets dirty_pages_, and clears
  //    soft_pages_[0|1] (covers both fresh soft_pages_[0] and aged soft_pages_[1]).
  {
    tracker.Reset();
    soft_gen = 0u;
    hard_gen = 0u;
    constexpr uint32_t kPageDyn0 = 52u * 4096u;
    constexpr uint32_t kPageDyn1 = 54u * 4096u;

    // Age kPageDyn1 into soft_pages_[1] over 8 frames.
    for (uint32_t frame = 1u; frame <= 8u; ++frame) {
      CHECK(tracker.MarkWatchedRange(kPageDyn1, 4096u));
      tracker.NoteSoftWatchedRange(kPageDyn1, 4096u);
      tracker.EndSoftWatchFrame(promote);
      CHECK(promote.empty());
      (void)tracker.DrainSoftDirtyPages(soft_gen, soft_dirty);
    }
    // Frame 9: put kPageDyn0 in soft_pages_[0] and flush via EndSoftWatchFrame (clears watched_pages_).
    CHECK(tracker.MarkWatchedRange(kPageDyn0, 4096u));
    tracker.NoteSoftWatchedRange(kPageDyn0, 4096u);
    tracker.EndSoftWatchFrame(promote);
    CHECK(promote.empty());
    (void)tracker.DrainSoftDirtyPages(soft_gen, soft_dirty);

    // Neither kPageDyn0 (soft_pages_[0]) nor kPageDyn1 (soft_pages_[1]) has watched_pages_ set now,
    // yet both are tracked in soft_pages_. A real write callback must record hard dirty_pages_!
    CHECK(tracker.HasSoftWatchedRange(kPageDyn0, 4096u));
    CHECK(tracker.HasSoftWatchedRange(kPageDyn1, 4096u));
    uint32_t u_addr = 0u;
    uint32_t u_len = 0u;
    CHECK(tracker.RecordWriteAndUnwatch(kPageDyn0, 4096u, true, u_addr, u_len));
    CHECK(u_addr == kPageDyn0 && u_len == 4096u);
    CHECK(!tracker.HasSoftWatchedRange(kPageDyn0, 4096u));
    CHECK(tracker.RecordWriteAndUnwatch(kPageDyn1, 4096u, true, u_addr, u_len));
    CHECK(u_addr == kPageDyn1 && u_len == 4096u);
    CHECK(!tracker.HasSoftWatchedRange(kPageDyn1, 4096u));

    CHECK(tracker.DrainDirtyPages(hard_gen, hard_dirty));
    CHECK(hard_dirty.size() == 2u);
    CHECK(hard_dirty[0].first == kPageDyn0 && hard_dirty[0].second == kPageDyn0 + 4096u);
    CHECK(hard_dirty[1].first == kPageDyn1 && hard_dirty[1].second == kPageDyn1 + 4096u);

    // Subsequent write with neither watched_pages_ nor soft_pages_ set returns false & no bump.
    const uint64_t gen_after = tracker.DirtyGen();
    CHECK(!tracker.RecordWriteAndUnwatch(kPageDyn0, 4096u, true, u_addr, u_len));
    CHECK(!tracker.RecordWriteAndUnwatch(kPageDyn1, 4096u, true, u_addr, u_len));
    CHECK(tracker.DirtyGen() == gen_after);
  }

  // 4) ForgetSoftWatchedRange clears both soft_pages_[0] and aged soft_pages_[1] cleanly.
  {
    tracker.Reset();
    soft_gen = 0u;
    constexpr uint32_t kPageTex0 = 70u * 4096u;
    constexpr uint32_t kPageTex1 = 71u * 4096u;
    constexpr uint32_t kPageKeep = 72u * 4096u;

    // Zero-length / OOB / never-soft calls are safe no-ops and do not bump SoftDirtyGen().
    const uint64_t gen_before_noop = tracker.SoftDirtyGen();
    tracker.ForgetSoftWatchedRange(kPageTex0, 0u);
    tracker.ForgetSoftWatchedRange(0x20000000u, 4096u);
    tracker.ForgetSoftWatchedRange(kPageTex0, 4096u);
    CHECK(tracker.SoftDirtyGen() == gen_before_noop);
    CHECK(!tracker.HasSoftWatchedRange(kPageTex0, 0u));
    CHECK(!tracker.HasSoftWatchedRange(0x20000000u, 4096u));

    // Age kPageTex1 into soft_pages_[1].
    for (uint32_t frame = 1u; frame <= 8u; ++frame) {
      CHECK(tracker.MarkWatchedRange(kPageTex1, 4096u));
      tracker.NoteSoftWatchedRange(kPageTex1, 4096u);
      tracker.EndSoftWatchFrame(promote);
      (void)tracker.DrainSoftDirtyPages(soft_gen, soft_dirty);
    }
    // Put kPageTex0 and kPageKeep into soft_pages_[0], and re-mark kPageTex1 watched.
    CHECK(tracker.MarkWatchedRange(kPageTex0, 4096u));
    tracker.NoteSoftWatchedRange(kPageTex0, 4096u);
    CHECK(tracker.MarkWatchedRange(kPageTex1, 4096u));
    CHECK(tracker.MarkWatchedRange(kPageKeep, 4096u));
    tracker.NoteSoftWatchedRange(kPageKeep, 4096u);

    CHECK(tracker.HasSoftWatchedRange(kPageTex0, 8192u));
    CHECK(tracker.HasSoftWatchedRange(kPageKeep, 4096u));

    // Forget soft-watch tracking on [kPageTex0, kPageTex1] (hard-watched textures):
    // both previously-soft pages (one from soft_pages_[0], one from soft_pages_[1]) are OR'd
    // into soft_dirty_pages_ and bump SoftDirtyGen() so same-frame soft->hard upgrades on a
    // shared 4 KiB page flush cleanly.
    const uint64_t gen_before_forget = tracker.SoftDirtyGen();
    tracker.ForgetSoftWatchedRange(kPageTex0, 8192u);
    CHECK(!tracker.HasSoftWatchedRange(kPageTex0, 4096u));
    CHECK(!tracker.HasSoftWatchedRange(kPageTex1, 4096u));
    CHECK(tracker.HasSoftWatchedRange(kPageKeep, 4096u));
    CHECK(tracker.SoftDirtyGen() == gen_before_forget + 1u);
    CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
    CHECK(soft_dirty.size() == 1u);
    CHECK(soft_dirty[0].first == kPageTex0 && soft_dirty[0].second == kPageTex1 + 4096u);

    // Repeating ForgetSoftWatchedRange on already-cleared pages must NOT bump SoftDirtyGen().
    const uint64_t gen_after_forget = tracker.SoftDirtyGen();
    tracker.ForgetSoftWatchedRange(kPageTex0, 8192u);
    CHECK(tracker.SoftDirtyGen() == gen_after_forget);
    CHECK(!tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));

    // EndSoftWatchFrame only flushes kPageKeep; hard-watched Tex0 & Tex1 stay watched and clean.
    tracker.EndSoftWatchFrame(promote);
    CHECK(promote.empty());
    CHECK(tracker.DrainSoftDirtyPages(soft_gen, soft_dirty));
    CHECK(soft_dirty.size() == 1u);
    CHECK(soft_dirty[0].first == kPageKeep && soft_dirty[0].second == kPageKeep + 4096u);
    CHECK(!tracker.MarkWatchedRange(kPageTex0, 4096u));
    CHECK(!tracker.MarkWatchedRange(kPageTex1, 4096u));
    CHECK(tracker.MarkWatchedRange(kPageKeep, 4096u));
  }
}

void TestApplyBufVersionAndFallbackKeyUniqueness() {
  static_assert(ApplyBufVersion(0x123456789ABCDEF0ULL, 0u) == 0x123456789ABCDEF0ULL);
  static_assert(ApplyBufVersion(0x123456789ABCDEF0ULL, 1u) != 0x123456789ABCDEF0ULL);
  static_assert(ApplyBufVersion(0x123456789ABCDEF0ULL, 1u) !=
                ApplyBufVersion(0x123456789ABCDEF0ULL, 2u));

  // Verify monotonic per-draw fallback keys never collide with base_key, 0, or each other.
  const uint64_t base_keys[] = {
      0u,
      1u,
      0xCBF29CE484222325ULL,
      0x0123456789ABCDEFULL,
      0xFFFFFFFFFFFFFFFFULL,
  };
  for (uint64_t base_key : base_keys) {
    CHECK(ApplyBufVersion(base_key, 0u) == base_key);
    std::unordered_set<uint64_t> seen;
    seen.reserve(256u);
    for (uint64_t ver = 1u; ver <= 256u; ++ver) {
      const uint64_t k = ApplyBufVersion(base_key, ver);
      CHECK(k != 0u);
      CHECK(k != base_key);
      CHECK(seen.insert(k).second);
    }
  }

  // Distinct base keys under the same version produce distinct keys.
  CHECK(ApplyBufVersion(0x1111u, 7u) != ApplyBufVersion(0x2222u, 7u));

  // Simulate multiple mid-frame mutations of the same streaming VB and IB hitting inline cap
  // fallback: each draw allocates ApplyBufVersion(base_key, next_ver++), so CoalesceBufferUploads
  // retains every draw's distinct snapshot instead of overwriting earlier draws.
  uint64_t next_ver = 1u;
  constexpr uint64_t kVbBase = 0xAABBCCDDEEFF0011ULL;
  constexpr uint64_t kIbBase = 0x1122334455667788ULL;
  std::vector<BufferUploadCmd> pending;
  std::vector<uint64_t> vb_keys;
  std::vector<uint64_t> ib_keys;
  for (uint32_t d = 0u; d < 24u; ++d) {
    const uint64_t vk = ApplyBufVersion(kVbBase, next_ver++);
    const uint64_t ik = ApplyBufVersion(kIbBase, next_ver++);
    vb_keys.push_back(vk);
    ib_keys.push_back(ik);
    std::vector<BufferUploadCmd> draw_in;
    draw_in.push_back(BufferUploadCmd{vk, 0x01000000u, false, {static_cast<uint8_t>(d), 0xAAu}});
    draw_in.push_back(BufferUploadCmd{ik, 0x02000000u, true, {static_cast<uint8_t>(d), 0xBBu}});
    CoalesceBufferUploads(pending, std::move(draw_in));
  }
  CHECK(pending.size() == 48u);
  for (uint32_t d = 0u; d < 24u; ++d) {
    const BufferUploadCmd& vb_cmd = pending[static_cast<size_t>(d) * 2u];
    const BufferUploadCmd& ib_cmd = pending[static_cast<size_t>(d) * 2u + 1u];
    CHECK(!vb_cmd.is_index && vb_cmd.key == vb_keys[d] && vb_cmd.phys_addr == 0x01000000u &&
          vb_cmd.data[0] == static_cast<uint8_t>(d));
    CHECK(ib_cmd.is_index && ib_cmd.key == ib_keys[d] && ib_cmd.phys_addr == 0x02000000u &&
          ib_cmd.data[0] == static_cast<uint8_t>(d));
  }
}

void TestResourcePoolAndUploadPolicies() {
  using namespace doa4::native_render;
  // 1. Soft-watch buffer size cap: small dynamic VBs/IBs <= 64 KiB use soft-watch;
  //    large static stage/character geometry buffers (> 64 KiB) arm hard watch directly.
  static_assert(kMaxSoftWatchBufBytes == 64u * 1024u);
  static_assert(!ShouldAllowSoftWatchForBuffer(0u));
  static_assert(ShouldAllowSoftWatchForBuffer(1u));
  static_assert(ShouldAllowSoftWatchForBuffer(4096u));
  static_assert(ShouldAllowSoftWatchForBuffer(64u * 1024u));
  static_assert(!ShouldAllowSoftWatchForBuffer(64u * 1024u + 1u));
  static_assert(!ShouldAllowSoftWatchForBuffer(1024u * 1024u));

  // 2. Steady vs burst transfer buffer split policy.
  static_assert(!ShouldUseBurstTransferBuffer(0u, 2u * 1024u * 1024u));
  static_assert(!ShouldUseBurstTransferBuffer(53u * 1024u, 2u * 1024u * 1024u));
  static_assert(!ShouldUseBurstTransferBuffer(2u * 1024u * 1024u, 2u * 1024u * 1024u));
  static_assert(ShouldUseBurstTransferBuffer(2u * 1024u * 1024u + 1u, 2u * 1024u * 1024u));
  static_assert(ShouldUseBurstTransferBuffer(24u * 1024u * 1024u, 2u * 1024u * 1024u));

  // 3. NativeResourcePool: FIFO per key, global oldest eviction on count/byte cap, DrainAll.
  std::vector<uint32_t> evicted;
  auto on_evict = [&](uint32_t h) { evicted.push_back(h); };

  NativeResourcePool<uint32_t, uint32_t> pool(3u, 1000u);
  CHECK(pool.Count() == 0u);
  CHECK(pool.Bytes() == 0u);
  CHECK(!pool.Acquire(10u).has_value());

  // FIFO ordering within the same key (oldest released handle is acquired first).
  pool.Recycle(10u, 101u, 300u, on_evict);
  pool.Recycle(10u, 102u, 300u, on_evict);
  pool.Recycle(20u, 201u, 300u, on_evict);
  CHECK(evicted.empty());
  CHECK(pool.Count() == 3u);
  CHECK(pool.Bytes() == 900u);

  auto a1 = pool.Acquire(10u);
  CHECK(a1.has_value() && *a1 == 101u);
  CHECK(pool.Count() == 2u);
  CHECK(pool.Bytes() == 600u);

  // Count-cap eviction: adding 2 more entries (total 4 > cap 3) evicts globally oldest (102u).
  pool.Recycle(30u, 301u, 100u, on_evict);
  pool.Recycle(30u, 302u, 100u, on_evict);
  CHECK(pool.Count() == 3u);
  CHECK(evicted.size() == 1u && evicted[0] == 102u);
  CHECK(!pool.Acquire(10u).has_value());

  // Byte-cap eviction: adding a 600-byte entry (current 500 + 600 = 1100 > 1000) evicts oldest (201u).
  pool.Recycle(40u, 401u, 600u, on_evict);
  CHECK(pool.Count() == 3u);
  CHECK(pool.Bytes() == 800u);
  CHECK(evicted.size() == 2u && evicted[1] == 201u);

  // Oversized item (> max_bytes) is immediately evicted without disturbing cached entries.
  pool.Recycle(50u, 501u, 1500u, on_evict);
  CHECK(pool.Count() == 3u);
  CHECK(pool.Bytes() == 800u);
  CHECK(evicted.size() == 3u && evicted[2] == 501u);

  // Acquire key 30 returns FIFO (301u then 302u).
  auto a2 = pool.Acquire(30u);
  CHECK(a2.has_value() && *a2 == 301u);
  auto a3 = pool.Acquire(30u);
  CHECK(a3.has_value() && *a3 == 302u);
  CHECK(!pool.Acquire(30u).has_value());
  CHECK(pool.Count() == 1u);
  CHECK(pool.Bytes() == 600u);

  // DrainAll releases remaining entries cleanly.
  pool.DrainAll(on_evict);
  CHECK(pool.Count() == 0u);
  CHECK(pool.Bytes() == 0u);
  CHECK(evicted.size() == 4u && evicted[3] == 401u);
}

void TestDeduplicateEvictionsAndPendingFrameQueue() {
  using namespace doa4::native_render;

  // 1. DeduplicateEvictions preserves first-seen FIFO order and drops duplicate (kind, addr).
  {
    std::vector<EvictResourceCmd> evs = {
        EvictResourceCmd{EvictResourceCmd::Kind::kRtAddr, 0x1000u, true},
        EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x2000u, true},
        EvictResourceCmd{EvictResourceCmd::Kind::kRtAddr, 0x1000u, false},
        EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x1000u, true},  // different kind
        EvictResourceCmd{EvictResourceCmd::Kind::kRtAddr, 0x3000u, true},
        EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x2000u, true},
    };
    DeduplicateEvictions(evs);
    CHECK(evs.size() == 4u);
    CHECK(evs[0].kind == EvictResourceCmd::Kind::kRtAddr && evs[0].addr_or_handle == 0x1000u);
    CHECK(evs[1].kind == EvictResourceCmd::Kind::kTextureAddr && evs[1].addr_or_handle == 0x2000u);
    CHECK(evs[2].kind == EvictResourceCmd::Kind::kTextureAddr && evs[2].addr_or_handle == 0x1000u);
    CHECK(evs[3].kind == EvictResourceCmd::Kind::kRtAddr && evs[3].addr_or_handle == 0x3000u);
  }

  auto make_resolve = [](NativeFrameBundle& b, uint32_t dest, uint32_t w, uint32_t h,
                         bool is_depth = false, bool partial = false) {
    ResolveCmd r{};
    r.dest_tex_addr = dest;
    r.dest_w = w;
    r.dest_h = h;
    r.is_depth = is_depth;
    if (partial) {
      r.has_src_rect = true;
      r.src_rect[0] = 0;
      r.src_rect[1] = 0;
      r.src_rect[2] = static_cast<int32_t>(w / 2u);
      r.src_rect[3] = static_cast<int32_t>(h / 2u);
      r.has_dest_point = true;
      r.dest_point[0] = 0;
      r.dest_point[1] = 0;
    }
    const uint32_t idx = static_cast<uint32_t>(b.cmds.resolves.size());
    b.cmds.resolves.push_back(r);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kResolve, idx});
  };

  auto make_sample_3d = [](NativeFrameBundle& b, uint32_t rt_alias, bool is_depth = false) {
    Draw3DCmd d{};
    d.ps_textures[0].rt_alias = rt_alias;
    d.ps_textures[0].is_depth_alias = is_depth;
    const uint32_t idx = static_cast<uint32_t>(b.d3d.draws_3d.size());
    b.d3d.draws_3d.push_back(d);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, idx});
  };

  // 2. Kyoto one-shot water RT preservation: Swaps 45 & 46 create 0x8319e920/8d0/880,
  //    then Swaps 47..100 only sample them and alternate double-buffered front buffers.
  //    Queue must compact Swaps 47..99 away while preserving Swap 46 (and Swap 45 if 46 reads it).
  {
    PendingNativeFrameQueue q;
    // Swap 45: creates 3 one-shot water RTs + live RT + front A.
    {
      NativeFrameBundle b{};
      make_resolve(b, 0x8319e920u, 256u, 256u);
      make_resolve(b, 0x8319e8d0u, 256u, 256u);
      make_resolve(b, 0x8319e880u, 256u, 256u);
      make_resolve(b, 0x40076410u, 256u, 256u);
      make_resolve(b, 0x400e6f60u, 1280u, 720u);
      b.cmds.front_buffer_addr = 0x400e6f60u;
      q.Enqueue(std::move(b), {}, {}, {}, false);
    }
    // Swap 46: samples 0x8319e920 BEFORE re-resolving it (multi-step init), resolves all 3 + front B.
    {
      NativeFrameBundle b{};
      make_sample_3d(b, 0x8319e920u);
      make_resolve(b, 0x8319e920u, 256u, 256u);
      make_resolve(b, 0x8319e8d0u, 256u, 256u);
      make_resolve(b, 0x8319e880u, 256u, 256u);
      make_resolve(b, 0x40076410u, 256u, 256u);
      make_resolve(b, 0x400e92d0u, 1280u, 720u);
      b.cmds.front_buffer_addr = 0x400e92d0u;
      q.Enqueue(std::move(b), {}, {}, {}, false);
    }
    // Swaps 47..100: sample the 3 water RTs, resolve only live RTs + alternating front buffers.
    for (uint32_t s = 47u; s <= 100u; ++s) {
      NativeFrameBundle b{};
      make_resolve(b, 0x40076410u, 256u, 256u);
      make_sample_3d(b, 0x8319e920u);
      make_sample_3d(b, 0x8319e8d0u);
      make_sample_3d(b, 0x8319e880u);
      const uint32_t fb = (s & 1u) ? 0x400e6f60u : 0x400e92d0u;
      make_resolve(b, fb, 1280u, 720u);
      b.cmds.front_buffer_addr = fb;
      std::vector<EvictResourceCmd> evs = {
          EvictResourceCmd{EvictResourceCmd::Kind::kRtAddr, 0x40099990u, false},
      };
      q.Enqueue(std::move(b), {}, {}, std::move(evs), false);
    }

    // Must hold strictly [Swap 45, Swap 46, Swap 100] (3 frames, NOT 56 frames and NOT 1 frame!).
    CHECK(q.FrameCount() == 3u);
    std::vector<PendingNativeFrame> drained;
    std::vector<EvictResourceCmd> orphans;
    q.DrainAll(drained, orphans);
    CHECK(orphans.empty());
    CHECK(drained.size() == 3u);
    CHECK(drained[0].bundle.cmds.resolves[0].dest_tex_addr == 0x8319e920u);
    CHECK(drained[1].bundle.cmds.resolves[0].dest_tex_addr == 0x8319e920u);
    CHECK(drained[2].bundle.cmds.front_buffer_addr == 0x400e92d0u);
    // Repeated post-evictions from Swaps 47..99 were deduplicated into a single pre_eviction on Swap 100.
    CHECK(drained[2].pre_evictions.size() == 1u);
    CHECK(drained[2].pre_evictions[0].addr_or_handle == 0x40099990u);
  }

  // 3. Gambler's Paradise temporal ping-pong RT (0x8343ba30) preserved within kMaxPendingFrames
  //    and bounded cleanly under long minimize while STILL preserving an earlier one-shot RT!
  {
    PendingNativeFrameQueue q;
    // Frame 0: one-shot stage RT 0x8319e880.
    {
      NativeFrameBundle b{};
      make_resolve(b, 0x8319e880u, 256u, 256u);
      make_resolve(b, 0x400e6f60u, 1280u, 720u);
      b.cmds.front_buffer_addr = 0x400e6f60u;
      q.Enqueue(std::move(b), {}, {}, {}, false);
    }
    // Frames 1..3: sample 0x8343ba30 BEFORE resolving 0x8343ba30 (ping-pong chain).
    for (uint32_t i = 1u; i <= 3u; ++i) {
      NativeFrameBundle b{};
      make_sample_3d(b, 0x8343ba30u);
      make_resolve(b, 0x8343ba30u, 160u, 90u);
      make_resolve(b, 0x400e6f60u, 1280u, 720u);
      b.cmds.front_buffer_addr = 0x400e6f60u;
      q.Enqueue(std::move(b), {}, {}, {}, false);
    }
    // Under kMaxPendingFrames, all 4 frames (one-shot + 3 ping-pong steps) stay intact.
    CHECK(q.FrameCount() == 4u);

    // Push 200 more ping-pong frames (simulating a long minimize): queue stays bounded at
    // kMaxPendingFrames AND Frame 0 (one-shot 0x8319e880) is STILL preserved!
    for (uint32_t i = 4u; i <= 203u; ++i) {
      NativeFrameBundle b{};
      make_sample_3d(b, 0x8343ba30u);
      make_resolve(b, 0x8343ba30u, 160u, 90u);
      make_resolve(b, 0x400e6f60u, 1280u, 720u);
      b.cmds.front_buffer_addr = 0x400e6f60u;
      q.Enqueue(std::move(b), {}, {}, {}, false);
    }
    CHECK(q.FrameCount() <= PendingNativeFrameQueue::kMaxPendingFrames);
    std::vector<PendingNativeFrame> drained;
    std::vector<EvictResourceCmd> orphans;
    q.DrainAll(drained, orphans);
    CHECK(!drained.empty());
    CHECK(drained[0].bundle.cmds.resolves[0].dest_tex_addr == 0x8319e880u);
  }

  // 4. Upload coalescing, obsolete upload pruning, and discard eviction routing.
  {
    PendingNativeFrameQueue q;
    // Discard eviction when queue is empty goes to orphan_evictions_ (deduplicated).
    q.Enqueue(NativeFrameBundle{}, {}, {},
              {EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x5000u, true},
               EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x5000u, false}},
              true);
    CHECK(q.FrameCount() == 0u);
    CHECK(q.HasPendingWork());

    // Frame A uploads tex key 1 (phys 0x1000) and tex key 2 (phys 0x2000), post-evicts phys 0x1000.
    TextureUploadCmd u1{};
    u1.key = 1u;
    u1.phys_addr = 0x1000u;
    u1.width = 4u;
    u1.height = 4u;
    TextureUploadCmd u2{};
    u2.key = 2u;
    u2.phys_addr = 0x2000u;
    u2.width = 8u;
    u2.height = 8u;
    NativeFrameBundle ba{};
    make_resolve(ba, 0x400e6f60u, 1280u, 720u);
    ba.cmds.front_buffer_addr = 0x400e6f60u;
    q.Enqueue(std::move(ba), {u1, u2}, {},
              {EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x1000u, false}}, false);

    // Frame B supersedes Frame A, uploads updated tex key 2 (width=16) and tex key 3 (phys 0x3000).
    TextureUploadCmd u2b{};
    u2b.key = 2u;
    u2b.phys_addr = 0x2000u;
    u2b.width = 16u;
    u2b.height = 16u;
    TextureUploadCmd u3{};
    u3.key = 3u;
    u3.phys_addr = 0x3000u;
    u3.width = 4u;
    u3.height = 4u;
    NativeFrameBundle bb{};
    make_resolve(bb, 0x400e6f60u, 1280u, 720u);
    bb.cmds.front_buffer_addr = 0x400e6f60u;
    q.Enqueue(std::move(bb), {u2b, u3}, {}, {}, false);

    // Frame A compacted into Frame B: u1 pruned (evicted by A's post-eviction), u2 overwritten by u2b.
    CHECK(q.FrameCount() == 1u);
    std::vector<PendingNativeFrame> drained;
    std::vector<EvictResourceCmd> orphans;
    q.DrainAll(drained, orphans);
    CHECK(orphans.size() == 1u && orphans[0].addr_or_handle == 0x5000u);
    CHECK(drained.size() == 1u);
    CHECK(drained[0].tex_uploads.size() == 2u);
    CHECK(drained[0].tex_uploads[0].key == 2u && drained[0].tex_uploads[0].width == 16u);
    CHECK(drained[0].tex_uploads[1].key == 3u);
    CHECK(drained[0].pre_evictions.size() == 1u && drained[0].pre_evictions[0].addr_or_handle == 0x1000u);
  }

  // 5. RestoreUnconsumedFront must keep unconsumed stub strictly ahead of remaining_frames and
  //    newly arrived frames (preserving chronological upload/eviction order).
  {
    PendingNativeFrameQueue q;
    NativeFrameBundle newly_arrived{};
    make_resolve(newly_arrived, 0x8319e880u, 256u, 256u);
    newly_arrived.cmds.front_buffer_addr = 0x400e6f60u;
    q.Enqueue(std::move(newly_arrived), {}, {}, {}, false);

    PendingNativeFrame rem{};
    make_resolve(rem.bundle, 0x8319e8d0u, 256u, 256u);
    rem.bundle.cmds.front_buffer_addr = 0x400e92d0u;
    std::vector<PendingNativeFrame> remaining;
    remaining.push_back(std::move(rem));

    TextureUploadCmd stub_tex{};
    stub_tex.key = 77u;
    stub_tex.phys_addr = 0x7700u;
    stub_tex.width = 4u;
    stub_tex.height = 4u;
    q.RestoreUnconsumedFront(
        std::move(remaining), {stub_tex}, {},
        {EvictResourceCmd{EvictResourceCmd::Kind::kTextureAddr, 0x6600u, true}}, {});

    std::vector<PendingNativeFrame> drained;
    std::vector<EvictResourceCmd> orphans;
    q.DrainAll(drained, orphans);
    // Stub compacts into remaining[0] (ahead of newly_arrived), so remaining[0] gets stub's
    // pre_eviction and texture upload, and stays ahead of newly_arrived.
    CHECK(drained.size() == 2u);
    CHECK(drained[0].bundle.cmds.resolves[0].dest_tex_addr == 0x8319e8d0u);
    CHECK(drained[0].pre_evictions.size() == 1u &&
          drained[0].pre_evictions[0].addr_or_handle == 0x6600u);
    CHECK(drained[0].tex_uploads.size() == 1u && drained[0].tex_uploads[0].key == 77u);
    CHECK(drained[1].bundle.cmds.resolves[0].dest_tex_addr == 0x8319e880u);
    CHECK(drained[1].tex_uploads.empty());
  }
}

void TestPhysSpanMask512() {
  PhysSpanMask512 mask;
  CHECK(mask.Empty());
  CHECK(!mask.Overlaps(0u, 0x20000000u));

  // Empty, zero-size, inverted, and out-of-window spans are safe no-ops / false.
  mask.AddSpan(0x1000u, 0x1000u);
  mask.AddSpan(0x2000u, 0x1000u);
  mask.AddSpan(0x20000000u, 0x20100000u);
  CHECK(mask.Empty());
  CHECK(!mask.Overlaps(0x1000u, 0x1000u));
  CHECK(!mask.Overlaps(0x2000u, 0x1000u));
  CHECK(!mask.Overlaps(0x20000000u, 0x20100000u));

  // Single-MiB span sets only bucket 1.
  mask.AddSpan(0x00100000u, 0x00101000u);
  CHECK(!mask.Empty());
  CHECK(!mask.Overlaps(0x00000000u, 0x00100000u));
  CHECK(mask.Overlaps(0x00100000u, 0x00200000u));
  CHECK(mask.Overlaps(0x00150000u, 0x00150004u));
  CHECK(!mask.Overlaps(0x00200000u, 0x00300000u));
  mask.RemoveSpan(0x00100000u, 0x00101000u);
  CHECK(mask.Empty());
  CHECK(!mask.Overlaps(0x00100000u, 0x00200000u));

  // Extra RemoveSpan saturates at 0 without underflowing.
  mask.RemoveSpan(0x00100000u, 0x00200000u);
  CHECK(mask.Empty());
  mask.AddSpan(0x00100000u, 0x00100004u);
  CHECK(mask.Overlaps(0x00100000u, 0x00200000u));
  mask.RemoveSpan(0x00100000u, 0x00100004u);
  CHECK(mask.Empty());

  // Multi-MiB span crossing a 64-bit word boundary (buckets 62..66).
  const uint32_t w_start = 62u << 20u;
  const uint32_t w_end = (66u << 20u) + 128u;
  mask.AddSpan(w_start, w_end);
  CHECK(!mask.Overlaps(61u << 20u, 62u << 20u));
  CHECK(mask.Overlaps(62u << 20u, 63u << 20u));
  CHECK(mask.Overlaps(63u << 20u, 64u << 20u));
  CHECK(mask.Overlaps(64u << 20u, 65u << 20u));
  CHECK(mask.Overlaps(66u << 20u, 67u << 20u));
  CHECK(!mask.Overlaps(67u << 20u, 68u << 20u));
  mask.RemoveSpan(w_start, w_end);
  CHECK(mask.Empty());

  // Overlapping refcounts keep bucket 17 lit until both spans are removed.
  mask.AddSpan(0x01000000u, 0x01300000u);  // buckets 16, 17, 18
  mask.AddSpan(0x01100000u, 0x01200000u);  // bucket 17 (refcount 2)
  mask.RemoveSpan(0x01000000u, 0x01300000u);
  CHECK(!mask.Empty());
  CHECK(!mask.Overlaps(0x01000000u, 0x01100000u));
  CHECK(mask.Overlaps(0x01100000u, 0x01200000u));
  CHECK(!mask.Overlaps(0x01200000u, 0x01300000u));
  mask.RemoveSpan(0x01100000u, 0x01200000u);
  CHECK(mask.Empty());
  CHECK(!mask.Overlaps(0x01100000u, 0x01200000u));

  // Boundary clamping at 512 MiB (bucket 511).
  mask.AddSpan(0x1FF80000u, 0x20500000u);
  CHECK(!mask.Overlaps(0x1FE00000u, 0x1FF00000u));
  CHECK(mask.Overlaps(0x1FF00000u, 0x20000000u));
  CHECK(mask.Overlaps(0x1FF80000u, 0x21000000u));
  mask.RemoveSpan(0x1FF80000u, 0x20500000u);
  CHECK(mask.Empty());

  // Clear resets all words and refcounts.
  mask.AddSpan(0x00000000u, 0x00200000u);
  mask.AddSpan(0x00000000u, 0x00100000u);
  mask.AddSpan(0x1F000000u, 0x20000000u);
  mask.Clear();
  CHECK(mask.Empty());
  CHECK(!mask.Overlaps(0u, 0x20000000u));
  mask.AddSpan(0x00000000u, 0x00100000u);
  mask.RemoveSpan(0x00000000u, 0x00100000u);
  CHECK(mask.Empty());
}

void TestGuestPageValidationCache() {
  GuestPageValidationCache cache;
  CHECK(!cache.IsPageValid(0u, 1u));
  CHECK(!cache.IsPageValid(42u, 1u));

  // Page index 0 is stored as page_plus_one = 1 and distinguished from empty slot.
  cache.MarkPageValid(0u, 1u);
  CHECK(cache.IsPageValid(0u, 1u));
  CHECK(!cache.IsPageValid(0u, 2u));

  // Non-colliding entries coexist at same epoch.
  cache.MarkPageValid(1u, 1u);
  cache.MarkPageValid(511u, 1u);
  CHECK(cache.IsPageValid(0u, 1u));
  CHECK(cache.IsPageValid(1u, 1u));
  CHECK(cache.IsPageValid(511u, 1u));

  // Direct-mapped collision evicts older page in the same slot.
  const uint32_t colliding_page = GuestPageValidationCache::kSlots;
  cache.MarkPageValid(colliding_page, 1u);
  CHECK(!cache.IsPageValid(0u, 1u));
  CHECK(cache.IsPageValid(colliding_page, 1u));
  CHECK(cache.IsPageValid(1u, 1u));

  // Epoch bump invalidates all prior entries in O(1).
  CHECK(!cache.IsPageValid(colliding_page, 2u));
  CHECK(!cache.IsPageValid(1u, 2u));
  CHECK(!cache.IsPageValid(511u, 2u));
  cache.MarkPageValid(0u, 2u);
  CHECK(cache.IsPageValid(0u, 2u));
  CHECK(!cache.IsPageValid(colliding_page, 2u));

  // Guard max uint32_t page index against +1 wraparound to 0.
  cache.Clear();
  cache.MarkPageValid(std::numeric_limits<uint32_t>::max(), 2u);
  CHECK(!cache.IsPageValid(std::numeric_limits<uint32_t>::max(), 2u));
  CHECK(!cache.IsPageValid(0u, 2u));

  // Clear invalidates everything.
  cache.MarkPageValid(7u, 5u);
  CHECK(cache.IsPageValid(7u, 5u));
  cache.Clear();
  CHECK(!cache.IsPageValid(7u, 5u));

  // Epoch 0 means uncacheable (pre-load / teardown): never marks or hits.
  cache.MarkPageValid(3u, 0u);
  CHECK(!cache.IsPageValid(3u, 0u));
  cache.MarkPageValid(3u, 10u);
  CHECK(cache.IsPageValid(3u, 10u));
  CHECK(!cache.IsPageValid(3u, 0u));
  cache.MarkPageValid(3u, 0u);
  CHECK(cache.IsPageValid(3u, 10u));

  // Monotonic large epochs (e.g. combined SDK + local epoch) distinguish cleanly.
  const uint64_t e1 = (1ull << 40u) + 1u;
  const uint64_t e2 = e1 + 1u;
  cache.MarkPageValid(9u, e1);
  CHECK(cache.IsPageValid(9u, e1));
  CHECK(!cache.IsPageValid(9u, e2));
  cache.MarkPageValid(9u, e2);
  CHECK(!cache.IsPageValid(9u, e1));
  CHECK(cache.IsPageValid(9u, e2));
}

void TestSnapshotBeFloatsIfChanged() {
  // Zero-count is a safe no-op even with null pointers.
  CHECK(!SnapshotBeFloatsIfChanged(nullptr, nullptr, nullptr, 0u));

  // Test multiple-of-4 and non-multiple-of-4 counts including NaN, -0.0f, inf, and subnormals.
  const uint32_t patterns[14] = {
      0x3F800000u,  // +1.0f
      0x80000000u,  // -0.0f
      0x7FC12345u,  // quiet NaN payload
      0x7F800001u,  // signaling NaN payload
      0x7F800000u,  // +inf
      0xFF800000u,  // -inf
      0x00000001u,  // min positive subnormal
      0xBF000000u,  // -0.5f
      0x40490FDBu,  // ~pi
      0x12345678u,  // arbitrary pattern
      0xAABBCCDDu,  // arbitrary pattern
      0x00000000u,  // +0.0f
      0xDEAD1337u,  // tail odd index
      0xC0DEFACEu,  // sentinel guard
  };

  for (uint32_t count : {1u, 3u, 4u, 5u, 7u, 8u, 13u}) {
    std::vector<uint8_t> guest_be;
    guest_be.reserve(static_cast<size_t>(count) * 4u);
    for (uint32_t i = 0u; i < count; ++i) {
      AppendBeU32(guest_be, std::bit_cast<uint32_t>(std::bit_cast<float>(patterns[i])));
    }
    std::vector<uint32_t> last_raw_be(count + 1u, 0x11223344u);
    std::vector<float> dst_le(count + 1u, std::bit_cast<float>(0xDEADBEEFu));

    // First call must detect change, copy raw BE and swapped LE floats, preserve sentinel.
    CHECK(SnapshotBeFloatsIfChanged(guest_be.data(), last_raw_be.data(), dst_le.data(), count));
    for (uint32_t i = 0u; i < count; ++i) {
      const uint32_t expected_raw_be = std::byteswap(patterns[i]);
      CHECK(last_raw_be[i] == expected_raw_be);
      CHECK(std::bit_cast<uint32_t>(dst_le[i]) == patterns[i]);
    }
    CHECK(last_raw_be[count] == 0x11223344u);
    CHECK(std::bit_cast<uint32_t>(dst_le[count]) == 0xDEADBEEFu);

    // Unchanged fast-path must return false and leave dst_le untouched.
    std::vector<float> sentinel_dst(count + 1u, std::bit_cast<float>(0xCAFEBABEu));
    CHECK(!SnapshotBeFloatsIfChanged(guest_be.data(), last_raw_be.data(), sentinel_dst.data(),
                                     count));
    for (uint32_t i = 0u; i <= count; ++i) {
      CHECK(std::bit_cast<uint32_t>(sentinel_dst[i]) == 0xCAFEBABEu);
    }

    // Mutating only the last float must trigger true and update both outputs.
    const uint32_t new_last = 0x55AA33CCu;
    const uint32_t new_last_be = std::byteswap(new_last);
    std::memcpy(guest_be.data() + static_cast<size_t>(count - 1u) * 4u, &new_last_be,
                sizeof(new_last_be));
    CHECK(SnapshotBeFloatsIfChanged(guest_be.data(), last_raw_be.data(), dst_le.data(), count));
    CHECK(last_raw_be[count - 1u] == new_last_be);
    CHECK(std::bit_cast<uint32_t>(dst_le[count - 1u]) == new_last);
    CHECK(last_raw_be[count] == 0x11223344u);
    CHECK(std::bit_cast<uint32_t>(dst_le[count]) == 0xDEADBEEFu);

    // Unaligned guest_be pointer (data() + 1) must produce identical results.
    std::vector<uint8_t> unaligned_buf(1u + guest_be.size(), 0xAAu);
    std::memcpy(unaligned_buf.data() + 1u, guest_be.data(), guest_be.size());
    const uint8_t* unaligned_src = unaligned_buf.data() + 1u;
    std::vector<uint32_t> unaligned_raw(count + 1u, 0x22334455u);
    std::vector<float> unaligned_dst(count + 1u, std::bit_cast<float>(0xBADDCAFEu));
    CHECK(SnapshotBeFloatsIfChanged(unaligned_src, unaligned_raw.data(), unaligned_dst.data(),
                                    count));
    for (uint32_t i = 0u; i < count; ++i) {
      CHECK(unaligned_raw[i] == last_raw_be[i]);
      CHECK(std::bit_cast<uint32_t>(unaligned_dst[i]) == std::bit_cast<uint32_t>(dst_le[i]));
    }
    CHECK(unaligned_raw[count] == 0x22334455u);
    CHECK(std::bit_cast<uint32_t>(unaligned_dst[count]) == 0xBADDCAFEu);
    std::vector<float> unaligned_sentinel(count + 1u, std::bit_cast<float>(0xFEEDFACEu));
    CHECK(!SnapshotBeFloatsIfChanged(unaligned_src, unaligned_raw.data(),
                                     unaligned_sentinel.data(), count));
    for (uint32_t i = 0u; i <= count; ++i) {
      CHECK(std::bit_cast<uint32_t>(unaligned_sentinel[i]) == 0xFEEDFACEu);
    }
  }
}

void TestPendingNativeFrameQueueSwapOrdinal() {
  using doa4::native_render::PendingNativeFrame;
  using doa4::native_render::PendingNativeFrameQueue;

  PendingNativeFrameQueue q;
  // Two purely redundant frames compact into one while preserving the newer frame's swap_ordinal.
  NativeFrameBundle b1{};
  b1.cmds.front_buffer_addr = 0x10000000u;
  NativeFrameBundle b2{};
  b2.cmds.front_buffer_addr = 0x10000000u;
  q.Enqueue(std::move(b1), {}, {}, {}, false, 41u);
  q.Enqueue(std::move(b2), {}, {}, {}, false, 42u);
  std::vector<PendingNativeFrame> drained;
  std::vector<EvictResourceCmd> orphans;
  q.DrainAll(drained, orphans);
  CHECK(drained.size() == 1u);
  CHECK(drained[0].swap_ordinal == 42u);

  // RestoreUnconsumedFront preserves original ordinals on remaining frames while stub has 0.
  PendingNativeFrame f_rem{};
  f_rem.swap_ordinal = 77u;
  std::vector<PendingNativeFrame> rem;
  rem.push_back(std::move(f_rem));
  std::vector<TextureUploadCmd> stub_tex(1u);
  q.RestoreUnconsumedFront(std::move(rem), std::move(stub_tex), {}, {}, {});
  q.DrainAll(drained, orphans);
  CHECK(drained.size() == 1u || drained.size() == 2u);
  CHECK(drained.back().swap_ordinal == 77u);
}

void TestDepthFormatFallbackAndSwizzleFastPath() {
  using doa4::native_render::ChooseNativeDepthFormat;
  using doa4::native_render::IsIdentityUnsignedTexSwizzle;
  using doa4::native_render::kIdentityTexSwizzleMask;
  using doa4::native_render::kXenosDepthBiasFloat32Factor;
  using doa4::native_render::NativeDepthFormatKind;
  using doa4::native_render::PackPsTexExpAdjustBits;
  using doa4::native_render::ScaleXenosDepthBiasConstantForFormat;

  CHECK(ChooseNativeDepthFormat(true, true) == NativeDepthFormatKind::kD24UnormS8);
  CHECK(ChooseNativeDepthFormat(true, false) == NativeDepthFormatKind::kD24UnormS8);
  CHECK(ChooseNativeDepthFormat(false, true) == NativeDepthFormatKind::kD32FloatS8);
  CHECK(ChooseNativeDepthFormat(false, false) == NativeDepthFormatKind::kD24UnormS8);

  CHECK(kXenosDepthBiasFloat32Factor == kXenosDepthBiasUnorm24Factor);
  CHECK(ScaleXenosDepthBiasConstantForFormat(0.0f, NativeDepthFormatKind::kD24UnormS8) == 0.0f);
  CHECK(ScaleXenosDepthBiasConstantForFormat(0.0f, NativeDepthFormatKind::kD32FloatS8) == 0.0f);
  const float d24_bias =
      ScaleXenosDepthBiasConstantForFormat(-1.0e-5f, NativeDepthFormatKind::kD24UnormS8);
  const float d32_bias =
      ScaleXenosDepthBiasConstantForFormat(-1.0e-5f, NativeDepthFormatKind::kD32FloatS8);
  CHECK(d24_bias < 0.0f && d32_bias < 0.0f);
  CHECK(d32_bias == d24_bias);
  CHECK(ScaleXenosDepthBiasConstantForFormat(2.0f, NativeDepthFormatKind::kD32FloatS8) ==
        kXenosDepthBiasUnorm24Factor);

  CHECK(kIdentityTexSwizzleMask == (0u | (1u << 3u) | (2u << 6u) | (3u << 9u)));
  const uint8_t id_swiz[4] = {0u, 1u, 2u, 3u};
  const uint8_t alt_swiz[4] = {2u, 1u, 0u, 3u};
  const uint8_t no_sign[4] = {0u, 0u, 0u, 0u};
  const uint8_t gamma_sign[4] = {3u, 3u, 3u, 0u};
  CHECK(IsIdentityUnsignedTexSwizzle(id_swiz, no_sign));
  CHECK(!IsIdentityUnsignedTexSwizzle(alt_swiz, no_sign));
  CHECK(!IsIdentityUnsignedTexSwizzle(id_swiz, gamma_sign));

  CHECK(PackPsTexExpAdjustBits(0.0f) == 0u);
  CHECK(PackPsTexExpAdjustBits(1.0f) == 0u);
  CHECK(PackPsTexExpAdjustBits(2.0f) == std::bit_cast<uint32_t>(2.0f));
  CHECK(PackPsTexExpAdjustBits(0.5f) == std::bit_cast<uint32_t>(0.5f));
}

void TestCompactedConstPoolBundlePoolAndPartialChunks() {
  using doa4::native_render::CompactedBeFloatsMatchRaw;
  using doa4::native_render::CopyCompactedBeFloatsToLeAndSaveRaw;
  using doa4::native_render::Draw3DCmd;
  using doa4::native_render::EvictResourceCmd;
  using doa4::native_render::HashConstSlotRanges;
  using doa4::native_render::NativeCmdEntry;
  using doa4::native_render::NativeCmdType;
  using doa4::native_render::NativeFrameBundle;
  using doa4::native_render::NativeFrameBundlePool;
  using doa4::native_render::PendingNativeFrame;
  using doa4::native_render::PendingNativeFrameQueue;
  using doa4::native_render::ResolveCmd;
  using doa4::native_render::XenosConstSlotRange;

  // 1) HashConstSlotRanges: empty -> 0, distinct non-empty -> distinct non-zero hashes.
  CHECK(HashConstSlotRanges({}) == 0u);
  const XenosConstSlotRange r_a[2] = {{21u, 4u}, {50u, 4u}};
  const XenosConstSlotRange r_b[2] = {{21u, 4u}, {50u, 8u}};
  const uint64_t ha = HashConstSlotRanges(r_a);
  const uint64_t hb = HashConstSlotRanges(r_b);
  CHECK(ha != 0u);
  CHECK(hb != 0u);
  CHECK(ha != hb);

  // 2) CompactedBeFloatsMatchRaw + CopyCompactedBeFloatsToLeAndSaveRaw.
  std::vector<uint8_t> guest_be(256u * 16u, 0u);
  auto put_be_u32 = [&](uint32_t reg, uint32_t comp, uint32_t host_bits) {
    const size_t off = static_cast<size_t>(reg) * 16u + static_cast<size_t>(comp) * 4u;
    guest_be[off + 0u] = static_cast<uint8_t>((host_bits >> 24u) & 0xFFu);
    guest_be[off + 1u] = static_cast<uint8_t>((host_bits >> 16u) & 0xFFu);
    guest_be[off + 2u] = static_cast<uint8_t>((host_bits >> 8u) & 0xFFu);
    guest_be[off + 3u] = static_cast<uint8_t>(host_bits & 0xFFu);
  };
  const uint32_t neg_zero = 0x80000000u;
  const uint32_t quiet_nan = 0x7FC01234u;
  put_be_u32(21u, 0u, std::bit_cast<uint32_t>(1.5f));
  put_be_u32(21u, 1u, neg_zero);
  put_be_u32(24u, 3u, quiet_nan);
  put_be_u32(50u, 0u, std::bit_cast<uint32_t>(-42.25f));
  put_be_u32(53u, 2u, std::bit_cast<uint32_t>(3.75f));

  // Packed layout is 16 vec4s = 64 floats (8 active vec4s + 8 trailing zero-padded vec4s).
  uint32_t last_raw[64]{};
  float dst_le[64]{};
  std::fill(dst_le, dst_le + 64, 99.0f);
  CopyCompactedBeFloatsToLeAndSaveRaw(guest_be.data(), r_a, last_raw, dst_le, 64u);
  CHECK(std::bit_cast<uint32_t>(dst_le[0]) == std::bit_cast<uint32_t>(1.5f));
  CHECK(std::bit_cast<uint32_t>(dst_le[1]) == neg_zero);
  CHECK(std::bit_cast<uint32_t>(dst_le[15]) == quiet_nan);
  CHECK(std::bit_cast<uint32_t>(dst_le[16]) == std::bit_cast<uint32_t>(-42.25f));
  CHECK(std::bit_cast<uint32_t>(dst_le[30]) == std::bit_cast<uint32_t>(3.75f));
  for (uint32_t i = 32u; i < 64u; ++i) {
    CHECK(std::bit_cast<uint32_t>(dst_le[i]) == 0u);
  }
  CHECK(CompactedBeFloatsMatchRaw(guest_be.data(), r_a, last_raw, 64u));
  // Mutating an UNREFERENCED register (c10) must still match!
  put_be_u32(10u, 0u, 0x3F800000u);
  CHECK(CompactedBeFloatsMatchRaw(guest_be.data(), r_a, last_raw, 64u));
  // Mutating a referenced register (c53.z) must trigger mismatch.
  put_be_u32(53u, 2u, std::bit_cast<uint32_t>(4.0f));
  CHECK(!CompactedBeFloatsMatchRaw(guest_be.data(), r_a, last_raw, 64u));

  // 3) NativeFrameBundlePool: warm capacity reuse, runaway capacity trim, bounded 4-slot cap.
  NativeFrameBundlePool pool;
  CHECK(pool.Size() == 0u);
  {
    NativeFrameBundle b{};
    b.d3d.draws_3d.reserve(512u);
    b.d3d.const_pool.reserve(65536u);
    b.d3d.draws_3d.emplace_back();
    pool.Recycle(std::move(b));
    CHECK(pool.Size() == 1u);
    NativeFrameBundle warm = pool.Acquire();
    CHECK(pool.Size() == 0u);
    CHECK(warm.Empty());
    CHECK(warm.d3d.draws_3d.capacity() >= 512u);
    CHECK(warm.d3d.const_pool.capacity() >= 65536u);
  }
  {
    NativeFrameBundle huge{};
    huge.d3d.draws_3d.reserve(NativeFrameBundlePool::kMaxRetainedDraws3D + 64u);
    huge.d3d.const_pool.reserve(NativeFrameBundlePool::kMaxRetainedConstFloats + 64u);
    pool.Recycle(std::move(huge));
    NativeFrameBundle trimmed = pool.Acquire();
    CHECK(trimmed.d3d.draws_3d.capacity() == 0u);
    CHECK(trimmed.d3d.const_pool.capacity() == 0u);
  }
  for (size_t i = 0u; i < 8u; ++i) {
    pool.Recycle(NativeFrameBundle{});
  }
  CHECK(pool.Size() == NativeFrameBundlePool::kMaxPooledBundles);

  // 4) PendingNativeFrameQueue: partial chunk ordering, non-dropping in Compact(), leading drain.
  PendingNativeFrameQueue q;
  auto make_resolve_bundle = [](uint32_t rt_addr, uint32_t front_addr) {
    NativeFrameBundle b{};
    b.cmds.front_buffer_addr = front_addr;
    ResolveCmd r{};
    r.dest_tex_addr = rt_addr;
    r.dest_w = 1280u;
    r.dest_h = 720u;
    b.cmds.resolves.push_back(r);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kResolve, 0u});
    return b;
  };
  q.Enqueue(make_resolve_bundle(0x1000u, 0u), {}, {}, {}, false, 0u, /*is_partial_chunk=*/true);
  CHECK(q.HasLeadingPartialChunk());
  CHECK(!q.HasCompletedFrames());

  // Enqueue completing Chunk 1 with same RT resolve: Compact() must NOT drop Chunk 0!
  q.Enqueue(make_resolve_bundle(0x1000u, 0x1000u), {}, {}, {}, false, 11u, /*is_partial_chunk=*/false);
  CHECK(q.HasLeadingPartialChunk());
  CHECK(q.HasCompletedFrames());
  CHECK(q.FrameCount() == 2u);

  // DrainLeadingPartialChunks pulls ONLY Chunk 0, leaving Chunk 1 queued.
  std::vector<PendingNativeFrame> chunks;
  std::vector<EvictResourceCmd> orphans;
  q.DrainLeadingPartialChunks(chunks, orphans);
  CHECK(chunks.size() == 1u);
  CHECK(chunks[0].is_partial_chunk);
  CHECK(!q.HasLeadingPartialChunk());
  CHECK(q.HasCompletedFrames());
  CHECK(q.FrameCount() == 1u);

  std::vector<PendingNativeFrame> rest;
  q.DrainAll(rest, orphans);
  CHECK(rest.size() == 1u);
  CHECK(!rest[0].is_partial_chunk);
  CHECK(rest[0].swap_ordinal == 11u);

  // 5) H1 regression: one-shot RT frame followed by 25 stalled frames attempting chunk streaming.
  //    TryEnqueueChunk must refuse whenever the queue is non-empty (leaving bundle intact),
  //    so stalled frames submit whole and compact cleanly without evicting the one-shot RT.
  {
    PendingNativeFrameQueue stalled_q;
    stalled_q.Enqueue(make_resolve_bundle(0x2000u, 0x1000u), {}, {}, {}, false, 1u, false);
    CHECK(!stalled_q.CanEnqueuePartialChunk());
    for (uint32_t ord = 2u; ord <= 26u; ++ord) {
      NativeFrameBundle chunk_try = make_resolve_bundle(0x1000u, 0u);
      std::vector<TextureUploadCmd> empty_tex;
      std::vector<BufferUploadCmd> empty_buf;
      std::vector<EvictResourceCmd> empty_ev;
      CHECK(!stalled_q.TryEnqueueChunk(chunk_try, empty_tex, empty_buf, empty_ev));
      CHECK(!chunk_try.Empty());  // Refusal must preserve caller's bundle.
      stalled_q.Enqueue(make_resolve_bundle(0x1000u, 0x1000u), {}, {}, {}, false, ord, false);
    }
    CHECK(stalled_q.FrameCount() == 2u);
    std::vector<PendingNativeFrame> out_frames;
    std::vector<EvictResourceCmd> out_orphans;
    stalled_q.DrainAll(out_frames, out_orphans);
    CHECK(out_frames.size() == 2u);
    CHECK(out_frames[0].swap_ordinal == 1u);
    CHECK(out_frames[0].bundle.cmds.resolves.size() == 1u);
    CHECK(out_frames[0].bundle.cmds.resolves[0].dest_tex_addr == 0x2000u);
    CHECK(out_frames[1].swap_ordinal == 26u);
  }

  // Also verify: an initial chunk on an empty queue + completing frame, followed by 25 stalled
  // frames, never accumulates multiple partial chunks or overflows kHardMaxPendingFrames.
  {
    PendingNativeFrameQueue stalled_q2;
    NativeFrameBundle first_chunk = make_resolve_bundle(0x2000u, 0u);
    std::vector<TextureUploadCmd> empty_tex;
    std::vector<BufferUploadCmd> empty_buf;
    std::vector<EvictResourceCmd> empty_ev;
    CHECK(stalled_q2.CanEnqueuePartialChunk());
    CHECK(stalled_q2.TryEnqueueChunk(first_chunk, empty_tex, empty_buf, empty_ev));
    stalled_q2.Enqueue(make_resolve_bundle(0x1000u, 0x1000u), {}, {}, {}, false, 1u, false, 1000LL);
    for (uint32_t ord = 2u; ord <= 26u; ++ord) {
      NativeFrameBundle chunk_try = make_resolve_bundle(0x1000u, 0u);
      CHECK(!stalled_q2.TryEnqueueChunk(chunk_try, empty_tex, empty_buf, empty_ev));
      stalled_q2.Enqueue(make_resolve_bundle(0x1000u, 0x1000u), {}, {}, {}, false, ord, false,
                         static_cast<int64_t>(ord) * 1000LL);
    }
    CHECK(stalled_q2.FrameCount() == 2u);
    std::vector<PendingNativeFrame> out_frames;
    std::vector<EvictResourceCmd> out_orphans;
    stalled_q2.DrainAll(out_frames, out_orphans);
    CHECK(out_frames.size() == 2u);
    CHECK(out_frames[0].is_partial_chunk);
    CHECK(out_frames[0].guest_wake_ns == 0LL);
    CHECK(out_frames[0].bundle.cmds.resolves[0].dest_tex_addr == 0x2000u);
    CHECK(out_frames[1].swap_ordinal == 26u);
    CHECK(out_frames[1].guest_wake_ns == 26000LL);
  }
}

}  // namespace

int main() {
  TestGuestVaToPhys();
  TestDecodeDepthStencilState();
  TestDecodeRasterizerState();
  TestExpandTristripWith0xffffRestartAndWinding();
  TestExpandRectlistRawVertices();
  TestDecodeXenosSurfaceFormat();
  TestVertexDeclHashAndBufferCoalescingAndPods();
  TestResolveGuestTextureSwizzleAndSigns();
  TestDecodeTextureExpAdjustScale();
  TestEnqueueFrameEvictionsCrossFrameOverwrite();
  TestEnqueueFrameEvictionsRunBeforeCopySplit();
  TestSelectLruEvictionsAndFeedback();
  TestPhysicalDirtyPageTracker();
  TestNativeBufferArena();
  TestPhysicalDirtyPageTrackerUnwatchAndWidening();
  TestResolveRtAliasSwizzleAndSigns();
  TestPackTexBorderFlags();
  TestNativeFrameTimingWindowAndTelemetryHelpers();
  TestPhysicalDirtyPageTrackerSoftWatch();
  TestApplyBufVersionAndFallbackKeyUniqueness();
  TestResourcePoolAndUploadPolicies();
  TestDeduplicateEvictionsAndPendingFrameQueue();
  TestPhysSpanMask512();
  TestGuestPageValidationCache();
  TestSnapshotBeFloatsIfChanged();
  TestPendingNativeFrameQueueSwapOrdinal();
  TestDepthFormatFallbackAndSwizzleFastPath();
  TestCompactedConstPoolBundlePoolAndPartialChunks();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
