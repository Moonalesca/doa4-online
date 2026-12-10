// Ultrawide aspect ratios (21:9 and 32:9) and skippable story endings: ports of the Xenia Rev 1 patches
// "21:9 Ultrawide (All-in-One)", "32:9 Ultrawide (All-in-One)" (ryu_highabusa's aspect patch plus a local
// reverse-engineering analysis) and "Skippable Story Endings on First Playthrough".
//
// The Xenia patches rewrite instructions; this port copies the generated bodies of the functions they touch and adds the
// patch's behaviour as marked lines (src/doa4_ultrawide_copies.cpp, made by tools/make_ultrawide_copies.py; the drift test
// tests/tools/test_ultrawide_copies.py). The game still renders a 16:9 picture (1280 x 720); the camera is narrowed to the
// chosen ratio and the presenter stretches the picture over the whole display (present_letterbox off), so the 3D view is
// wide and undistorted. Everything the game draws in 2D through its 2D dispatcher (HUD, menus) is narrowed by the scale
// below, so after the stretch it keeps 16:9 proportions, centred. Fades and cutscene transitions (the dispatcher's effect
// callbacks) stay full width. Sphere culling is switched off at any ratio other than 16:9.
//
// The ratio is doa4_aspect_ratio ("16:9", "21:9", "32:9"), latched once at start-up (Latch): a change applies at the next
// start. A match process (an online session, a record or replay run) always runs 16:9 whatever is saved, so the two PCs
// of a session draw and cull the same way. The story-ending skip is doa4_skippable_endings, read live, lobby only.
#pragma once

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <optional>
#include <string_view>

namespace doa4::ultrawide {

enum class Aspect : uint8_t { k16x9 = 0, k21x9 = 1, k32x9 = 2 };

// The menu's choices, in order, and the saved text of each.
inline constexpr const char* kAspectLabels[] = {"16:9", "21:9", "32:9"};
inline constexpr int kAspectCount = 3;

// "21:9" -> k21x9, "32:9" -> k32x9, anything else (the default "16:9", a typo) -> k16x9.
inline Aspect AspectFromText(std::string_view text) {
  if (text == "21:9") return Aspect::k21x9;
  if (text == "32:9") return Aspect::k32x9;
  return Aspect::k16x9;
}
inline const char* AspectText(Aspect a) { return kAspectLabels[int(a)]; }

// What a process runs: the saved ratio in a lobby process, 16:9 in a match process.
inline Aspect LatchValue(bool lobby, Aspect saved) { return lobby ? saved : Aspect::k16x9; }

// The patch's values for one ratio. Bit patterns are the Xenia patch's own (its constants at 0x822E5000 and the camera
// constant at 0x822BD124), so every float the copies compute is the one the patched game computes.
struct Constants {
  uint32_t camera_aspect;   // be32 at kCameraAspect: height / width of the 3D view (16:9 retail 0x3F100000 = 9/16)
  uint32_t scale;           // the 2D narrowing: 16:9 width / chosen width (0.75, 0.5)
  uint32_t one_minus;       // 1 - scale
  uint32_t effect_43;       // the effect cameras' aspect where the game loads 0x822BCA40
  uint32_t effect_169;      // the effect cameras' aspect where the game loads 0x822BCAAC
  uint32_t inverse;         // 1 / scale
  uint32_t portrait_depth;  // 0.99999994: the max depth that marks a character-select portrait viewport
  uint32_t offset;          // 640 * (1 - scale): the left edge of the centred 16:9 area, in the game's 2D units
};
inline constexpr Constants kConstants21x9 = {0x3ED80000, 0x3F400000, 0x3E800000, 0x3FE38E39,
                                             0x4017B426, 0x3FAAAAAB, 0x3F7FFFFF, 0x43200000};
inline constexpr Constants kConstants32x9 = {0x3E900000, 0x3F000000, 0x3F000000, 0x402AAAAB,
                                             0x40638E39, 0x40000000, 0x3F7FFFFF, 0x43A00000};
inline constexpr uint32_t kCameraAspect = 0x822BD124;        // READONLY_DATA: patched at load
inline constexpr uint32_t kCameraAspectRetail = 0x3F100000;  // 9/16

namespace detail {
inline std::atomic<bool> g_latched{false};
inline std::atomic<uint8_t> g_running{0};
inline std::atomic<bool> g_lobby{false};
}  // namespace detail

// The FIRST call sets the running ratio (and whether this is a lobby process); later calls change nothing.
inline void Latch(Aspect running, bool lobby) {
  bool expected = false;
  if (detail::g_latched.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
    detail::g_running.store(uint8_t(running), std::memory_order_release);
    detail::g_lobby.store(lobby, std::memory_order_release);
  }
}
// Back to 16:9 after the latch, when the camera constant could not be written (SetUpUltrawide). Only before any guest code
// runs, so no copy has read the wide ratio yet.
inline void FallBackTo16x9() { detail::g_running.store(uint8_t(Aspect::k16x9), std::memory_order_release); }
inline Aspect Running() { return Aspect(detail::g_running.load(std::memory_order_acquire)); }
inline bool Lobby() { return detail::g_lobby.load(std::memory_order_acquire); }
// Whether the ultrawide copies run (any latched ratio but 16:9).
inline bool Active() { return Running() != Aspect::k16x9; }
inline const Constants& Values() { return Running() == Aspect::k32x9 ? kConstants32x9 : kConstants21x9; }

// Full-width untextured HUD backdrop quad widening (sub_823B9CC8 -> sub_823BDA38, ops 0x12 / 0x13).
// Training HUD top/bottom vertical gradients (0x13, x=0..1280, horizontally uniform colors) and full-screen
// 1-color dimmers/fades (0x12, full width and height) are widened past the centered 16:9 edges so they run
// edge-to-edge without vertical seams across 21:9 / 32:9. Partial-width UI panels, gauges, horizontal fades,
// and Photo-mode letterbox bars stay untouched inside the 16:9 area.
struct BackdropQuad {
  uint8_t op = 0;  // 0x12 (1-color) or 0x13 (4-corner gradient)
  float left = 0.0f;
  float top = 0.0f;
  float width = 0.0f;
  float height = 0.0f;
  uint32_t c_tl = 0, c_tr = 0, c_bl = 0, c_br = 0;
};

struct WidenedX {
  float delta_x = 0.0f;    // shift to add to cmd.x
  float new_width = 0.0f;  // replacement cmd.w
};

inline std::optional<WidenedX> WidenBackdropQuad(const BackdropQuad& q, float half_w, float full_h, float inverse) {
  if (half_w <= 0.0f || full_h <= 0.0f || inverse <= 1.0f) return std::nullopt;
  const float full_w = half_w * 2.0f;
  constexpr float kEdgeTol = 1.0f;
  const bool full_width = q.left <= kEdgeTol && (q.left + q.width) >= (full_w - kEdgeTol);
  if (!full_width) return std::nullopt;

  bool eligible = false;
  if (q.op == 0x13u) {
    // Pure vertical gradient or solid 4-corner quad: horizontally uniform colors stretch with zero distortion.
    eligible = (q.c_tl == q.c_tr) && (q.c_bl == q.c_br);
  } else if (q.op == 0x12u) {
    // 1-color flat quad: only widen full-screen dimmers/fades (leaves partial-height crop/frame bars untouched).
    eligible = q.top <= kEdgeTol && (q.top + q.height) >= (full_h - kEdgeTol);
  }
  if (!eligible) return std::nullopt;

  const float margin = half_w * (inverse - 1.0f);
  const float target_left = std::min(q.left, -margin);
  const float target_right = std::max(q.left + q.width, full_w + margin);
  return WidenedX{target_left - q.left, target_right - target_left};
}

}  // namespace doa4::ultrawide

namespace doa4::story_skip {
// doa4_skippable_endings, in a lobby process only (story mode never runs in a match process).
bool Active();
}  // namespace doa4::story_skip
