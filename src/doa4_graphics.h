// The Game tab's graphics choices: what each row shows and the cvar value it
// saves. No SDK headers, so a host test can check the values against the
// SDK's accepted ones.

#pragma once

#include <array>
#include <cstdint>
#include <string_view>

namespace doa4::graphics {

struct Choice {
  const char* label;
  const char* value;  // as saved to dead_or_alive_4.toml
};

// gpu_driver (gpu.driver), read once at start.
// "any" maps to "d3d12" on Windows and "vulkan" on Linux/macOS (SDK graphics_system.cpp),
// so saving "any" works cleanly across every platform and portable TOML copies.
inline constexpr std::array<Choice, 2> kRenderers = {{
    {"Native (SDL_GPU)", "doa4_native"},
#if defined(_WIN32)
    {"Xenos (D3D12)", "any"},
#else
    {"Xenos (Vulkan)", "any"},
#endif
}};

// swap_post_effect (rexglue-sdk src/graphics/graphics_system.cpp:44-46).
inline constexpr std::array<Choice, 3> kAntiAliasing = {{
    {"Off", "none"},
    {"FXAA", "fxaa"},
    {"FXAA Extreme", "fxaa_extreme"},
}};

// anisotropic_override (src/graphics/pipeline/texture/cache.cpp:52-64): the
// SDK numbers it by enum, not sample count (3 = 4x, 5 = 16x).
inline constexpr std::array<Choice, 5> kTextureFiltering = {{
    {"Off", "0"},
    {"2x", "2"},
    {"4x", "3"},
    {"8x", "4"},
    {"16x", "5"},
}};

// resolution_scale 1-5, read once at start.
inline constexpr std::array<const char*, 5> kRenderScales = {
    "x1 (1280x720)", "x2 (2560x1440)", "x3 (3840x2160)", "x4 (5120x2880, supersampling)",
    "x5 (6400x3600, supersampling)"};

// doa4_native_scale_pct (50-400; 0 follows resolution_scale), read once at start.
inline constexpr std::array<Choice, 6> kNativeRenderScales = {{
    {"50% (640x360, Low-Spec)", "50"},
    {"75% (960x540, Low-Spec)", "75"},
    {"100% (1280x720, Native)", "100"},
    {"200% (2560x1440)", "200"},
    {"300% (3840x2160)", "300"},
    {"400% (5120x2880)", "400"},
}};

// doa4_native_fur (0 = Off, 1 = Half, 2 = Full), applied live on the host side.
inline constexpr std::array<Choice, 3> kNativeFurChoices = {{
    {"Off", "0"},
    {"Half (4 shells)", "1"},
    {"Full (8 shells)", "2"},
}};

// doa4_native_reflections (0 = Off, 1 = Half, 2 = Full), applied live on the host side.
inline constexpr std::array<Choice, 3> kNativeReflectionChoices = {{
    {"Off", "0"},
    {"Half", "1"},
    {"Full", "2"},
}};

// doa4_native_shadow_scale (50 = Low, 100 = Native, 200 = High), applied live on the host side.
inline constexpr std::array<Choice, 3> kNativeShadowScaleChoices = {{
    {"Low (50%)", "50"},
    {"Native (100%)", "100"},
    {"High (200%)", "200"},
}};

// doa4_native_frame_delay (-1 = Auto, 0 = Off, 1..12 = manual ms), applied live on the host side.
inline constexpr std::array<Choice, 6> kNativeFrameDelayChoices = {{
    {"Auto (60 Hz VSync)", "-1"},
    {"Off", "0"},
    {"4 ms", "4"},
    {"6 ms", "6"},
    {"8 ms", "8"},
    {"10 ms", "10"},
}};

// unlocked_frame_rate (60 / 120 / 240 / 0 = unlocked), read once at start.
inline constexpr std::array<Choice, 4> kFrameRates = {{
    {"60 FPS (Default)", "60"},
    {"120 FPS (Experimental)", "120"},
    {"240 FPS (Experimental)", "240"},
    {"Unlocked (Experimental)", "0"},
}};

// Platform-specific label for the Xenos menu entry.
const char* XenosRendererLabel(bool is_windows) noexcept;

// True for any recognised Xenos gpu_driver value ("any", "d3d12", "vulkan").
bool IsKnownXenosDriverName(std::string_view value) noexcept;

// Maps a gpu_driver setting to a valid driver for the target platform (unknown values fall back
// to "doa4_native"; "d3d12" off Windows falls back to "vulkan").
std::string_view ResolveGpuDriverFallback(std::string_view value, bool is_windows) noexcept;

// The kRenderers row for a gpu_driver value; 1 for Xenos ("any", "d3d12", "vulkan"),
// 0 ("doa4_native") otherwise.
int RendererIndex(std::string_view value);

// The kNativeRenderScales row for (resolution_scale, doa4_native_scale_pct).
// When scale_pct <= 0, falls back to resolution_scale (1->100%, 2->200%, 3->300%, >=4->400%).
int NativeScaleIndex(int32_t resolution_scale, int32_t scale_pct);

// Percentage (50..400) for a kNativeRenderScales row; 100 when out of range.
int32_t NativeScalePercentForIndex(int idx);

// Short display name ("50% (640x360)" .. "400% (5120x2880)") for a kNativeRenderScales row.
const char* NativeScaleShortName(int idx);

// The kNativeFurChoices row for a doa4_native_fur value, clamped to [0, 2].
int NativeFurIndex(int32_t value);

// The kNativeReflectionChoices row for a doa4_native_reflections value, clamped to [0, 2].
int NativeReflectionsIndex(int32_t value);

// The kNativeShadowScaleChoices row for a doa4_native_shadow_scale value (50/100/200).
int NativeShadowScaleIndex(int32_t value);

// The kNativeFrameDelayChoices row for a doa4_native_frame_delay value (-1/0/4/6/8/10),
// or -1 for any custom manual millisecond value (e.g. 1..3, 5, 7, 9, 11..12) set in TOML.
int NativeFrameDelayIndex(int32_t value);

// The kFrameRates row for an unlocked_frame_rate value; 0 (60 FPS) when unknown.
int FrameRateIndex(int32_t value);

// Short display name for a latched unlocked_frame_rate ("60", "120", "240", "Unlocked").
const char* FrameRateShortName(int32_t value);

// The kAntiAliasing row for a swap_post_effect value; 0 (Off) when unknown.
int AntiAliasingIndex(std::string_view value);

// The kTextureFiltering row for an anisotropic_override value, or -1 when the
// menu does not offer it (-1 "no override", 1 "1x": only a hand-edited toml).
int TextureFilteringIndex(int32_t value);

}  // namespace doa4::graphics
