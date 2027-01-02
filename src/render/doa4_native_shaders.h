// Build-time compiled Tier 1 DXBC (SM5_1), SPIR-V (GLSL 450), and MSL (Metal 2.2) shader accessors
// and uniform layouts for SDL_GPU.
#pragma once

#include <cstddef>
#include <cstdint>

#include "render/doa4_native_2d.h"
#include "render/doa4_native_config.h"

#if defined(_WIN32) && defined(__has_include) && __has_include("doa4_native_shaders_dxbc.h")
#include "doa4_native_shaders_dxbc.h"
#define DOA4_NATIVE_HAVE_DXBC_SHADERS 1
#else
#define DOA4_NATIVE_HAVE_DXBC_SHADERS 0
#endif

#if defined(DOA4_HAS_NATIVE_SPIRV_SHADERS) || \
    (defined(__has_include) && __has_include("doa4_native_shaders_spirv.h"))
#include "doa4_native_shaders_spirv.h"
#define DOA4_NATIVE_HAVE_SPIRV_SHADERS 1
#else
#define DOA4_NATIVE_HAVE_SPIRV_SHADERS 0
#endif

#if defined(DOA4_HAS_NATIVE_MSL_SHADERS) || \
    (defined(__has_include) && __has_include("doa4_native_shaders_msl.h"))
#include "doa4_native_shaders_msl.h"
#define DOA4_NATIVE_HAVE_MSL_SHADERS 1
#else
#define DOA4_NATIVE_HAVE_MSL_SHADERS 0
#endif

namespace doa4::native_render {

// SDL3 SDL_GPUShaderFormat bit values mirrored as uint32_t so standalone host tests that do not
// carry thirdparty/sdl3/include on their include path can include and test this header directly.
// Verified against SDL_GPU_SHADERFORMAT_* whenever <SDL3/SDL_gpu.h> is included before this header.
inline constexpr uint32_t kSdlShaderFormatSpirv = 1u << 1u;
inline constexpr uint32_t kSdlShaderFormatDxbc = 1u << 2u;
inline constexpr uint32_t kSdlShaderFormatMsl = 1u << 4u;
inline constexpr uint32_t kSdlShaderFormatMetallib = 1u << 5u;

#if defined(SDL_gpu_h_)
static_assert(sizeof(SDL_GPUShaderFormat) == sizeof(uint32_t));
static_assert(kSdlShaderFormatSpirv == SDL_GPU_SHADERFORMAT_SPIRV);
static_assert(kSdlShaderFormatDxbc == SDL_GPU_SHADERFORMAT_DXBC);
static_assert(kSdlShaderFormatMsl == SDL_GPU_SHADERFORMAT_MSL);
static_assert(kSdlShaderFormatMetallib == SDL_GPU_SHADERFORMAT_METALLIB);
#endif

constexpr uint32_t ToSdlShaderFormat(ShaderFormatKind kind) noexcept {
  switch (kind) {
    case ShaderFormatKind::kSpirv:
      return kSdlShaderFormatSpirv;
    case ShaderFormatKind::kMsl:
      return kSdlShaderFormatMsl;
    case ShaderFormatKind::kDxbc:
    default:
      return kSdlShaderFormatDxbc;
  }
}

constexpr uint32_t ToSdlDeviceShaderFormats(ShaderFormatKind kind) noexcept {
  // imgui_impl_sdlgpu3 loads precompiled METALLIB shaders on macOS Metal.
  if (kind == ShaderFormatKind::kMsl) {
    return kSdlShaderFormatMsl | kSdlShaderFormatMetallib;
  }
  return ToSdlShaderFormat(kind);
}

// SDL3 GPU shader entry point name: SPIRV-Cross renames GLSL `main` to `main0` in MSL
// (matching SDL_gpu_metal.m:856), whereas DXBC and SPIR-V use `main`.
constexpr const char* ShaderEntrypointName(ShaderFormatKind kind) noexcept {
  return (kind == ShaderFormatKind::kMsl) ? "main0" : "main";
}

struct ShaderBytecode {
  const uint8_t* data = nullptr;
  size_t size = 0;
  uint32_t num_samplers = 0;
  uint32_t num_uniform_buffers = 0;
};

struct Blit2DVsUniforms {
  float mvp_rows[16];  // row0..row3 matching D3dDevice::vsConstants[21..24]
  float uv_scale[4];   // xy = UV0 scale from vsConstants[200].xy
};
static_assert(sizeof(Blit2DVsUniforms) == 80);

struct Blit2DPsUniforms {
  uint32_t swizzle0[4];   // 0=R,1=G,2=B,3=A,4=0.0,5=1.0 for tex0
  uint32_t swizzle1[4];   // 0=R,1=G,2=B,3=A,4=0.0,5=1.0 for tex1
  float alpha_test[4];    // [0]=enable (>0.5), [1]=Xenos CompareFunction (0..7), [2]=ref, [3]=0
  uint32_t mode_flags[4]; // [0]=is_8bit_font, [1]=is_screen_copy, [2]=0, [3]=0
};
static_assert(sizeof(Blit2DPsUniforms) == 64);

struct ClearRectVsUniforms {
  float rect_ndc[4];   // {left_x, top_y, right_x, bottom_y} in D3D12/Vulkan NDC
  float depth_val[4];  // [0]=clear depth Z (0.0f for depth-resolve)
};
static_assert(sizeof(ClearRectVsUniforms) == 32);

struct ClearRectPsUniforms {
  float clear_color[4];
};
static_assert(sizeof(ClearRectPsUniforms) == 16);

struct FxaaPresentPsUniforms {
  float inv_size_and_mode[4];
};
static_assert(sizeof(FxaaPresentPsUniforms) == 16);

inline ShaderBytecode GetTier1VertexShader(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kBlit2dVsSpv, sizeof(spirv::kBlit2dVsSpv), 0u, 1u};
#else
    return {nullptr, 0u, 0u, 1u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kBlit2dVsMsl, sizeof(msl::kBlit2dVsMsl), 0u, 1u};
#else
    return {nullptr, 0u, 0u, 1u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kBlit2dVsDxbc, sizeof(dxbc::kBlit2dVsDxbc), 0u, 1u};
#else
    return {nullptr, 0u, 0u, 1u};
#endif
  }
  return {nullptr, 0u, 0u, 0u};
}

inline ShaderBytecode GetTier1PixelShader(NativeShaderKind kind,
                                          ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    switch (kind) {
      case NativeShaderKind::kBlitUntextured:
        return {spirv::kBlitUntexturedPsSpv, sizeof(spirv::kBlitUntexturedPsSpv), 0u, 1u};
      case NativeShaderKind::kBlitTextured:
      case NativeShaderKind::kBlit8Bit:
      case NativeShaderKind::kBlit8BitScreen:
        return {spirv::kBlitTexturedPsSpv, sizeof(spirv::kBlitTexturedPsSpv), 2u, 1u};
      case NativeShaderKind::kBlitPaletted:
        return {spirv::kBlitPalettedPsSpv, sizeof(spirv::kBlitPalettedPsSpv), 2u, 1u};
      case NativeShaderKind::kYuvVideo:
        return {spirv::kYuvVideoPsSpv, sizeof(spirv::kYuvVideoPsSpv), 3u, 0u};
      case NativeShaderKind::kUnknown:
      default:
        return {nullptr, 0u, 0u, 0u};
    }
#else
    (void)kind;
    return {nullptr, 0u, 0u, 0u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    switch (kind) {
      case NativeShaderKind::kBlitUntextured:
        return {msl::kBlitUntexturedPsMsl, sizeof(msl::kBlitUntexturedPsMsl), 0u, 1u};
      case NativeShaderKind::kBlitTextured:
      case NativeShaderKind::kBlit8Bit:
      case NativeShaderKind::kBlit8BitScreen:
        return {msl::kBlitTexturedPsMsl, sizeof(msl::kBlitTexturedPsMsl), 2u, 1u};
      case NativeShaderKind::kBlitPaletted:
        return {msl::kBlitPalettedPsMsl, sizeof(msl::kBlitPalettedPsMsl), 2u, 1u};
      case NativeShaderKind::kYuvVideo:
        return {msl::kYuvVideoPsMsl, sizeof(msl::kYuvVideoPsMsl), 3u, 0u};
      case NativeShaderKind::kUnknown:
      default:
        return {nullptr, 0u, 0u, 0u};
    }
#else
    (void)kind;
    return {nullptr, 0u, 0u, 0u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    switch (kind) {
      case NativeShaderKind::kBlitUntextured:
        return {dxbc::kBlitUntexturedPsDxbc, sizeof(dxbc::kBlitUntexturedPsDxbc), 0u, 1u};
      case NativeShaderKind::kBlitTextured:
      case NativeShaderKind::kBlit8Bit:
      case NativeShaderKind::kBlit8BitScreen:
        return {dxbc::kBlitTexturedPsDxbc, sizeof(dxbc::kBlitTexturedPsDxbc), 2u, 1u};
      case NativeShaderKind::kBlitPaletted:
        return {dxbc::kBlitPalettedPsDxbc, sizeof(dxbc::kBlitPalettedPsDxbc), 2u, 1u};
      case NativeShaderKind::kYuvVideo:
        return {dxbc::kYuvVideoPsDxbc, sizeof(dxbc::kYuvVideoPsDxbc), 3u, 0u};
      case NativeShaderKind::kUnknown:
      default:
        return {nullptr, 0u, 0u, 0u};
    }
#else
    (void)kind;
    return {nullptr, 0u, 0u, 0u};
#endif
  }
  (void)kind;
  return {nullptr, 0u, 0u, 0u};
}

inline ShaderBytecode GetTier1DummyDepthPixelShader(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kDummyDepthPsSpv, sizeof(spirv::kDummyDepthPsSpv), 0u, 0u};
#else
    return {nullptr, 0u, 0u, 0u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kDummyDepthPsMsl, sizeof(msl::kDummyDepthPsMsl), 0u, 0u};
#else
    return {nullptr, 0u, 0u, 0u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kDummyDepthPsDxbc, sizeof(dxbc::kDummyDepthPsDxbc), 0u, 0u};
#else
    return {nullptr, 0u, 0u, 0u};
#endif
  }
  return {nullptr, 0u, 0u, 0u};
}

inline ShaderBytecode GetTier1DepthResolvePixelShader(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kDepthResolvePsSpv, sizeof(spirv::kDepthResolvePsSpv), 1u, 0u};
#else
    return {nullptr, 0u, 1u, 0u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kDepthResolvePsMsl, sizeof(msl::kDepthResolvePsMsl), 1u, 0u};
#else
    return {nullptr, 0u, 1u, 0u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kDepthResolvePsDxbc, sizeof(dxbc::kDepthResolvePsDxbc), 1u, 0u};
#else
    return {nullptr, 0u, 1u, 0u};
#endif
  }
  return {nullptr, 0u, 0u, 0u};
}

inline ShaderBytecode GetTier1ClearRectVertexShader(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kClearRectVsSpv, sizeof(spirv::kClearRectVsSpv), 0u, 1u};
#else
    return {nullptr, 0u, 0u, 1u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kClearRectVsMsl, sizeof(msl::kClearRectVsMsl), 0u, 1u};
#else
    return {nullptr, 0u, 0u, 1u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kClearRectVsDxbc, sizeof(dxbc::kClearRectVsDxbc), 0u, 1u};
#else
    return {nullptr, 0u, 0u, 1u};
#endif
  }
  return {nullptr, 0u, 0u, 0u};
}

inline ShaderBytecode GetTier1ClearRectPixelShader(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kClearRectPsSpv, sizeof(spirv::kClearRectPsSpv), 0u, 1u};
#else
    return {nullptr, 0u, 0u, 1u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kClearRectPsMsl, sizeof(msl::kClearRectPsMsl), 0u, 1u};
#else
    return {nullptr, 0u, 0u, 1u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kClearRectPsDxbc, sizeof(dxbc::kClearRectPsDxbc), 0u, 1u};
#else
    return {nullptr, 0u, 0u, 1u};
#endif
  }
  return {nullptr, 0u, 0u, 0u};
}

inline ShaderBytecode GetTier1FxaaPresentPixelShader(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kFxaaPresentPsSpv, sizeof(spirv::kFxaaPresentPsSpv), 2u, 1u};
#else
    return {nullptr, 0u, 2u, 1u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kFxaaPresentPsMsl, sizeof(msl::kFxaaPresentPsMsl), 2u, 1u};
#else
    return {nullptr, 0u, 2u, 1u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kFxaaPresentPsDxbc, sizeof(dxbc::kFxaaPresentPsDxbc), 2u, 1u};
#else
    return {nullptr, 0u, 2u, 1u};
#endif
  }
  return {nullptr, 0u, 0u, 0u};
}

inline ShaderBytecode GetTier1Blur12Ps(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kTier1Blur12PsSpv, sizeof(spirv::kTier1Blur12PsSpv), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kTier1Blur12PsMsl, sizeof(msl::kTier1Blur12PsMsl), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kTier1Blur12PsDxbc, sizeof(dxbc::kTier1Blur12PsDxbc), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  return {nullptr, 0u, 1u, 2u};
}

inline ShaderBytecode GetTier1Blur4Ps(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kTier1Blur4PsSpv, sizeof(spirv::kTier1Blur4PsSpv), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kTier1Blur4PsMsl, sizeof(msl::kTier1Blur4PsMsl), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kTier1Blur4PsDxbc, sizeof(dxbc::kTier1Blur4PsDxbc), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  return {nullptr, 0u, 1u, 2u};
}

inline ShaderBytecode GetTier1DofCompositePs(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kTier1DofCompositePsSpv, sizeof(spirv::kTier1DofCompositePsSpv), 3u, 2u};
#else
    return {nullptr, 0u, 3u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kTier1DofCompositePsMsl, sizeof(msl::kTier1DofCompositePsMsl), 3u, 2u};
#else
    return {nullptr, 0u, 3u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kTier1DofCompositePsDxbc, sizeof(dxbc::kTier1DofCompositePsDxbc), 3u, 2u};
#else
    return {nullptr, 0u, 3u, 2u};
#endif
  }
  return {nullptr, 0u, 3u, 2u};
}

inline ShaderBytecode GetTier1CopyRgbaPs(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kTier1CopyRgbaPsSpv, sizeof(spirv::kTier1CopyRgbaPsSpv), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kTier1CopyRgbaPsMsl, sizeof(msl::kTier1CopyRgbaPsMsl), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kTier1CopyRgbaPsDxbc, sizeof(dxbc::kTier1CopyRgbaPsDxbc), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  return {nullptr, 0u, 1u, 2u};
}

inline ShaderBytecode GetTier1BrightpassPs(ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kSpirv) {
#if DOA4_NATIVE_HAVE_SPIRV_SHADERS
    return {spirv::kTier1BrightpassPsSpv, sizeof(spirv::kTier1BrightpassPsSpv), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kMsl) {
#if DOA4_NATIVE_HAVE_MSL_SHADERS
    return {msl::kTier1BrightpassPsMsl, sizeof(msl::kTier1BrightpassPsMsl), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  if (format == ShaderFormatKind::kDxbc) {
#if DOA4_NATIVE_HAVE_DXBC_SHADERS
    return {dxbc::kTier1BrightpassPsDxbc, sizeof(dxbc::kTier1BrightpassPsDxbc), 1u, 2u};
#else
    return {nullptr, 0u, 1u, 2u};
#endif
  }
  return {nullptr, 0u, 1u, 2u};
}

// Backward-compatible DXBC wrappers.
inline ShaderBytecode GetTier1VertexShaderDxbc() noexcept {
  return GetTier1VertexShader(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1PixelShaderDxbc(NativeShaderKind kind) noexcept {
  return GetTier1PixelShader(kind, ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1DummyDepthPixelShaderDxbc() noexcept {
  return GetTier1DummyDepthPixelShader(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1DepthResolvePixelShaderDxbc() noexcept {
  return GetTier1DepthResolvePixelShader(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1ClearRectVertexShaderDxbc() noexcept {
  return GetTier1ClearRectVertexShader(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1ClearRectPixelShaderDxbc() noexcept {
  return GetTier1ClearRectPixelShader(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1FxaaPresentPixelShaderDxbc() noexcept {
  return GetTier1FxaaPresentPixelShader(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1Blur12PsDxbc() noexcept {
  return GetTier1Blur12Ps(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1Blur4PsDxbc() noexcept {
  return GetTier1Blur4Ps(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1DofCompositePsDxbc() noexcept {
  return GetTier1DofCompositePs(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1CopyRgbaPsDxbc() noexcept {
  return GetTier1CopyRgbaPs(ShaderFormatKind::kDxbc);
}
inline ShaderBytecode GetTier1BrightpassPsDxbc() noexcept {
  return GetTier1BrightpassPs(ShaderFormatKind::kDxbc);
}

}  // namespace doa4::native_render
