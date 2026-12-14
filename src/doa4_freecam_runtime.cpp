#include "doa4_freecam_runtime.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <mutex>
#include <string>

#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_freecam.h"
#include "doa4_sdk.h"
#include "doa4_stage_tiers_hooks.h"
#include "net/np_session.h"

extern "C" {
REX_EXTERN(__imp__sub_8231A4D8);
REX_EXTERN(__imp__sub_823886D8);
REX_EXTERN(__imp__sub_8251B2D8);
REX_EXTERN(__imp__sub_823E8378);
REX_EXTERN(__imp__sub_823F0118);
}

namespace doa4::freecam::runtime {

namespace {

using Clock = std::chrono::steady_clock;

// Guest addresses verified against re/ (Ghidra decompiles & state map).
constexpr uint32_t kCameraBase = 0x8320D110u;
constexpr uint32_t kCameraStride = 0x10F0u;
constexpr uint32_t kCameraCount = 5u;
constexpr uint32_t kCameraActiveOffset = 0xEFCu;  // 0x8320E00C + n * 0x10F0
constexpr uint32_t kCameraEyeOffset = 0xA8u;
constexpr uint32_t kCameraTargetOffset = 0xB8u;
constexpr uint32_t kCameraFovOffset = 0xD8u;
constexpr uint32_t kCameraRollOffset = 0xDCu;
constexpr uint32_t kActiveViewIndexAddr = 0x8321AF6Du;

constexpr uint32_t kSceneStateAddr = 0x830AD1B2u;
constexpr uint32_t kPauseFlagAddr = 0x82FCCC3Fu;
constexpr uint32_t kReplayFlagAddr = 0x83036A30u;
constexpr uint32_t kRetailOnlineAddr = 0x8310B784u;
constexpr uint32_t kTimeScaleAddr = 0x830B8CBCu;
constexpr uint32_t kHudEnableAddr = 0x8303B574u;

constexpr float kRadToDeg = 57.29577951308232f;
constexpr auto kStepRepeatDelay = std::chrono::milliseconds(400);
constexpr auto kStepRepeatPeriod = std::chrono::milliseconds(100);

struct PadLive {
  bool valid = false;
  uint16_t buttons = 0;
  uint8_t lt = 0;
  uint8_t rt = 0;
  int16_t lx = 0;
  int16_t ly = 0;
  int16_t rx = 0;
  int16_t ry = 0;
  std::array<bool, size_t(PadAction::kCount)> prev_down{};
  bool toggle_armed = false;  // requires release before re-triggering
};

struct RuntimeState {
  std::mutex mu;
  SessionState session;
  SceneSnapshot last_scene{};
  PadBindTable pad_binds = DefaultPadBinds();
  KeyBindTable key_binds = DefaultKeyBinds();
  bool feature_enabled = true;
  bool pause_on_enter = false;
  bool session_locked = false;
  float look_sensitivity = 1.0f;

  std::function<void()> photo_cb;

  // Input state (UI thread writes, guest thread reads under mu).
  std::array<PadLive, 4> pads{};
  std::array<bool, size_t(KeyAction::kCount)> key_down{};
  float pending_mouse_yaw = 0.0f;
  float pending_mouse_pitch = 0.0f;

  // Step-frame hold-to-repeat timer (UI thread).
  bool step_held = false;
  Clock::time_point step_next_at{};

  // Camera runtime state (guest thread under mu).
  bool cam_initialized = false;
  bool reset_pending = false;
  uint32_t flown_view = 0;
  float saved_game_roll = 0.0f;
  CameraState cam{};
  uint64_t last_stepped_frame = 0;
  bool has_step_time = false;
  Clock::time_point last_step_time{};
};

RuntimeState g_rt;
std::atomic<bool> g_active{false};
std::atomic<bool> g_double_step{false};
std::atomic<bool> g_freeze_timers{false};
std::atomic<bool> g_hide_game_hud{false};
std::atomic<uint64_t> g_render_frame{0};
std::atomic<int> g_driving_slot{0};

float LoadBeF32(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<float>(base + addr);
}

void StoreBeF32(uint8_t* base, uint32_t addr, float v) {
  rex::memory::store_and_swap<float>(base + addr, v);
}

SceneSnapshot ReadSceneSnapshotLocked(const uint8_t* base, bool session_locked) {
  SceneSnapshot s{};
  s.scene_state = base[kSceneStateAddr];
  s.replay_flag = base[kReplayFlagAddr];
  s.retail_online = rex::memory::load_and_swap<uint32_t>(base + kRetailOnlineAddr);
  s.np_active = doa4::np::Active();
  s.session_locked = session_locked;
  for (uint32_t i = 0; i < kCameraCount; ++i) {
    if (base[kCameraBase + i * kCameraStride + kCameraActiveOffset] != 0u) {
      s.any_view_active = true;
      break;
    }
  }
  return s;
}

CameraInput BuildCombinedInputLocked() {
  CameraInput in{};
  if (g_rt.session.menu_suspended()) {
    g_rt.pending_mouse_yaw = 0.0f;
    g_rt.pending_mouse_pitch = 0.0f;
    return in;
  }

  // Controller axes from active driving pad slot.
  const int slot = g_rt.session.pad_slot();
  if (slot >= 0 && slot < 4 && g_rt.pads[slot].valid) {
    const PadLive& p = g_rt.pads[slot];
    auto A = [&](PadAction act) {
      return EvalPadTokenAnalog(g_rt.pad_binds.bind[size_t(act)], p.buttons, p.lt, p.rt);
    };
    auto D = [&](PadAction act) {
      return EvalPadTokenDigital(g_rt.pad_binds.bind[size_t(act)], p.buttons, p.lt, p.rt);
    };
    in.move[0] += NormalizeStick(p.lx);
    in.move[2] += NormalizeStick(p.ly);
    in.move[1] += A(PadAction::kMoveUp) - A(PadAction::kMoveDown);
    in.look[0] += NormalizeStick(p.rx);
    in.look[1] += NormalizeStick(p.ry);
    in.roll += A(PadAction::kRollRight) - A(PadAction::kRollLeft);
    in.zoom += A(PadAction::kZoomIn) - A(PadAction::kZoomOut);
    if (D(PadAction::kBoost)) in.fast = true;
  }

  // Keyboard axes.
  auto K = [&](KeyAction act) -> float { return g_rt.key_down[size_t(act)] ? 1.0f : 0.0f; };
  in.move[0] += K(KeyAction::kMoveRight) - K(KeyAction::kMoveLeft);
  in.move[1] += K(KeyAction::kMoveUp) - K(KeyAction::kMoveDown);
  in.move[2] += K(KeyAction::kMoveForward) - K(KeyAction::kMoveBack);
  in.look[0] += K(KeyAction::kLookRight) - K(KeyAction::kLookLeft);
  in.look[1] += K(KeyAction::kLookUp) - K(KeyAction::kLookDown);
  in.roll += K(KeyAction::kRollRight) - K(KeyAction::kRollLeft);
  in.zoom += K(KeyAction::kZoomIn) - K(KeyAction::kZoomOut);
  if (g_rt.key_down[size_t(KeyAction::kBoost)]) in.fast = true;

  for (float& m : in.move) m = std::clamp(m, -1.0f, 1.0f);
  for (float& l : in.look) l = std::clamp(l, -1.0f, 1.0f);
  in.roll = std::clamp(in.roll, -1.0f, 1.0f);
  in.zoom = std::clamp(in.zoom, -1.0f, 1.0f);

  in.turn[0] = g_rt.pending_mouse_yaw;
  in.turn[1] = g_rt.pending_mouse_pitch;
  in.look_sensitivity = g_rt.look_sensitivity;
  g_rt.pending_mouse_yaw = 0.0f;
  g_rt.pending_mouse_pitch = 0.0f;
  return in;
}

void ClearHeldInputsLocked() {
  g_rt.key_down.fill(false);
  g_rt.pending_mouse_yaw = 0.0f;
  g_rt.pending_mouse_pitch = 0.0f;
  g_rt.step_held = false;
}

bool TryToggleLocked(int slot, InputDevice dev) {
  if (g_rt.session.active()) {
    g_rt.session.RequestExit();
    ClearHeldInputsLocked();
    REXLOG_INFO("[doa4][FREECAM] exit requested");
    return false;
  }
  if (!g_rt.feature_enabled) return false;
  if (!g_rt.session.TryEnter(g_rt.last_scene, g_rt.feature_enabled, slot, dev, g_rt.pause_on_enter)) {
    REXLOG_INFO("[doa4][FREECAM] toggle ignored (scene={} replay={} online={} np={} locked={} views={})",
                g_rt.last_scene.scene_state, g_rt.last_scene.replay_flag, g_rt.last_scene.retail_online,
                g_rt.last_scene.np_active, g_rt.last_scene.session_locked, g_rt.last_scene.any_view_active);
    return false;
  }
  g_rt.cam_initialized = false;
  g_rt.reset_pending = false;
  g_rt.has_step_time = false;
  ClearHeldInputsLocked();
  g_driving_slot.store(g_rt.session.pad_slot(), std::memory_order_release);
  g_freeze_timers.store(g_rt.session.paused(), std::memory_order_release);
  g_active.store(true, std::memory_order_release);
  REXLOG_INFO("[doa4][FREECAM] entered (slot={}, device={}, paused={})", g_rt.session.pad_slot(),
              dev == InputDevice::kController ? "pad" : "kbd", g_rt.session.paused());
  return true;
}

bool KeyNameMatches(std::string_view event_key, std::string_view bound_key) {
  if (bound_key.empty()) return false;
  if (event_key == bound_key) return true;
  if ((bound_key == "LShift" || bound_key == "RShift" || bound_key == "Shift") &&
      (event_key == "LShift" || event_key == "RShift" || event_key == "Shift")) {
    return true;
  }
  if ((bound_key == "Plus" || bound_key == "Equal") &&
      (event_key == "Plus" || event_key == "Equal")) {
    return true;
  }
  return false;
}

}  // namespace

void SetPhotoCallback(std::function<void()> cb) {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  g_rt.photo_cb = std::move(cb);
}

void SetSessionLocked(bool locked) {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  g_rt.session_locked = locked;
}

void SetMenuSuspended(bool suspended) {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  g_rt.session.SetMenuSuspended(suspended);
  if (suspended) ClearHeldInputsLocked();
}

void ReloadSettingsFromCvars() {
  const bool enabled = rex::cvar::Query<bool>("doa4_freecam_enabled");
  const bool pause_on_enter = rex::cvar::Query<bool>("doa4_freecam_pause_on_enter");
  const int32_t sens_pct = rex::cvar::Query<int32_t>("doa4_freecam_look_sens");
  const std::string pad_str = rex::cvar::Query<std::string>("doa4_freecam_pad_binds");
  const std::string key_str = rex::cvar::Query<std::string>("doa4_freecam_key_binds");
  std::lock_guard<std::mutex> lk(g_rt.mu);
  g_rt.feature_enabled = enabled;
  g_rt.pause_on_enter = pause_on_enter;
  g_rt.look_sensitivity = std::clamp(float(sens_pct) / 100.0f, kLookSensMin, kLookSensMax);
  g_rt.pad_binds = ParsePadBinds(pad_str);
  g_rt.key_binds = ParseKeyBinds(key_str);
  if (!enabled && g_rt.session.active()) {
    g_rt.session.RequestExit();
  }
}

bool FeatureEnabled() {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  return g_rt.feature_enabled;
}

bool ToggleFromHotkey() {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  return TryToggleLocked(0, InputDevice::kKeyboard);
}

void ClearPadSample(int slot, bool disconnected) {
  if (slot < 0 || slot >= 4) return;
  std::lock_guard<std::mutex> lk(g_rt.mu);
  PadLive& p = g_rt.pads[slot];
  p.lx = 0;
  p.ly = 0;
  p.rx = 0;
  p.ry = 0;
  p.lt = 0;
  p.rt = 0;
  if (disconnected) {
    p.valid = false;
    p.buttons = 0;
    p.toggle_armed = true;
    p.prev_down.fill(false);
    if (g_rt.session.active() && g_rt.session.pad_slot() == slot) {
      g_rt.step_held = false;
    }
  }
}

void FeedPadSample(int slot, uint16_t buttons, uint8_t lt, uint8_t rt,
                   int16_t lx, int16_t ly, int16_t rx, int16_t ry, bool has_focus) {
  if (slot < 0 || slot >= 4) return;
  std::function<void()> fire_photo;
  {
    std::lock_guard<std::mutex> lk(g_rt.mu);
    PadLive& p = g_rt.pads[slot];
    p.valid = true;
    p.buttons = buttons;
    p.lt = lt;
    p.rt = rt;
    p.lx = lx;
    p.ly = ly;
    p.rx = rx;
    p.ry = ry;

    const bool menu_open = g_rt.session.menu_suspended();
    const bool toggle_down = EvalPadTokenDigital(
        g_rt.pad_binds.bind[size_t(PadAction::kToggleFreeCam)], buttons, lt, rt);
    if (!toggle_down) {
      p.toggle_armed = true;
    } else if (p.toggle_armed && has_focus && !menu_open) {
      p.toggle_armed = false;
      TryToggleLocked(slot, InputDevice::kController);
      // Seed prev_down so the toggle press doesn't immediately trigger another action.
      for (size_t i = 0; i < size_t(PadAction::kCount); ++i) {
        p.prev_down[i] = EvalPadTokenDigital(g_rt.pad_binds.bind[i], buttons, lt, rt);
      }
      return;
    }

    if (!g_rt.session.active() || menu_open || !has_focus || slot != g_rt.session.pad_slot()) {
      for (size_t i = 0; i < size_t(PadAction::kCount); ++i) {
        p.prev_down[i] = EvalPadTokenDigital(g_rt.pad_binds.bind[i], buttons, lt, rt);
      }
      return;
    }

    // Switch HUD hints to controller if any stick/button moved.
    if (buttons != 0u || lt > 30u || rt > 30u ||
        std::abs(lx) > 6000 || std::abs(ly) > 6000 ||
        std::abs(rx) > 6000 || std::abs(ry) > 6000) {
      g_rt.session.NoteDevice(InputDevice::kController);
    }

    auto Edge = [&](PadAction a) -> bool {
      const size_t idx = size_t(a);
      const bool now = EvalPadTokenDigital(g_rt.pad_binds.bind[idx], buttons, lt, rt);
      const bool edge = now && !p.prev_down[idx];
      p.prev_down[idx] = now;
      return edge;
    };

    if (Edge(PadAction::kPhoto)) fire_photo = g_rt.photo_cb;
    if (Edge(PadAction::kPause)) g_rt.session.TogglePause();
    if (Edge(PadAction::kSpeedDown)) g_rt.session.StepSpeed(-1);
    if (Edge(PadAction::kSpeedUp)) g_rt.session.StepSpeed(+1);
    if (Edge(PadAction::kToggleHud)) g_rt.session.ToggleHud();
    if (Edge(PadAction::kToggleGameHud)) g_rt.session.ToggleGameHud();
    if (Edge(PadAction::kResetCam)) g_rt.reset_pending = true;

    // Step +1 frame with hold-to-repeat.
    const size_t step_idx = size_t(PadAction::kStepFrame);
    const bool step_now = EvalPadTokenDigital(g_rt.pad_binds.bind[step_idx], buttons, lt, rt);
    const bool step_edge = step_now && !p.prev_down[step_idx];
    p.prev_down[step_idx] = step_now;
    const auto now_tp = Clock::now();
    if (step_edge) {
      g_rt.session.RequestStepFrame();
      g_rt.step_held = true;
      g_rt.step_next_at = now_tp + kStepRepeatDelay;
    } else if (step_now && g_rt.step_held && now_tp >= g_rt.step_next_at) {
      g_rt.session.RequestStepFrame();
      g_rt.step_next_at = now_tp + kStepRepeatPeriod;
    } else if (!step_now) {
      g_rt.step_held = false;
    }
  }
  if (fire_photo) fire_photo();
}

bool HandleKeyEvent(std::string_view key_name, bool down, bool repeat) {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  if (!g_rt.session.active() || g_rt.session.menu_suspended()) return false;
  if (down) g_rt.session.NoteDevice(InputDevice::kKeyboard);

  for (size_t i = 0; i < size_t(KeyAction::kCount); ++i) {
    if (!KeyNameMatches(key_name, g_rt.key_binds.bind[i])) continue;
    g_rt.key_down[i] = down;
    const auto act = static_cast<KeyAction>(i);
    if (down && !repeat) {
      if (act == KeyAction::kPause) g_rt.session.TogglePause();
      if (act == KeyAction::kStepFrame) g_rt.session.RequestStepFrame();
      if (act == KeyAction::kSpeedDown) g_rt.session.StepSpeed(-1);
      if (act == KeyAction::kSpeedUp) g_rt.session.StepSpeed(+1);
      if (act == KeyAction::kToggleHud) g_rt.session.ToggleHud();
      if (act == KeyAction::kToggleGameHud) g_rt.session.ToggleGameHud();
      if (act == KeyAction::kResetCam) g_rt.reset_pending = true;
    } else if (down && repeat && act == KeyAction::kStepFrame) {
      g_rt.session.RequestStepFrame();
    }
  }
  return true;  // Consume non-global keys while Free Camera is active so guest stays still.
}

bool HandleMouseDrag(float dx, float dy, bool rmb_down) {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  if (!g_rt.session.active() || g_rt.session.menu_suspended() || !rmb_down) return false;
  g_rt.session.NoteDevice(InputDevice::kKeyboard);
  g_rt.pending_mouse_yaw += dx * kMouseRadiansPerPixel;
  g_rt.pending_mouse_pitch -= dy * kMouseRadiansPerPixel;
  return true;
}

bool Active() {
  return g_active.load(std::memory_order_acquire);
}

int DrivingPadSlot() {
  return g_driving_slot.load(std::memory_order_acquire);
}

LiveHudSnapshot GetHudSnapshot() {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  LiveHudSnapshot s{};
  s.active = g_rt.session.active();
  s.hud_visible = g_rt.session.hud_visible();
  s.paused = g_rt.session.paused();
  s.game_hud_hidden = g_rt.session.game_hud_hidden();
  s.speed = g_rt.session.speed();
  s.fov_deg = g_rt.cam.fov * kRadToDeg;
  s.roll_deg = g_rt.cam.roll * kRadToDeg;
  s.last_device = g_rt.session.last_device();
  return s;
}

PadBindTable GetPadBinds() {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  return g_rt.pad_binds;
}

KeyBindTable GetKeyBinds() {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  return g_rt.key_binds;
}

void OnFrameHead(uint8_t* base) {
  if (!base) return;
  g_render_frame.fetch_add(1, std::memory_order_relaxed);

  std::lock_guard<std::mutex> lk(g_rt.mu);
  g_rt.last_scene = ReadSceneSnapshotLocked(base, g_rt.session_locked);

  const uint8_t pause_now = base[kPauseFlagAddr];
  const float scale_now = LoadBeF32(base, kTimeScaleAddr);
  const FrameActions act = g_rt.session.StepFrame(g_rt.last_scene, g_rt.feature_enabled, pause_now, scale_now);

  if (act.write_pause) base[kPauseFlagAddr] = act.pause_value;
  if (act.write_time_scale) StoreBeF32(base, kTimeScaleAddr, act.time_scale);

  if (act.exited_now) {
    if (g_rt.cam_initialized && g_rt.flown_view != 0u) {
      StoreBeF32(base, g_rt.flown_view + kCameraRollOffset, g_rt.saved_game_roll);
    }
    g_rt.cam_initialized = false;
    g_rt.flown_view = 0u;
    g_rt.reset_pending = false;
    ClearHeldInputsLocked();
    REXLOG_INFO("[doa4][FREECAM] exited and restored guest state (pause={} scale={:.2f})",
                base[kPauseFlagAddr], LoadBeF32(base, kTimeScaleAddr));
  }

  g_double_step.store(act.double_step, std::memory_order_release);
  g_freeze_timers.store(act.freeze_timers, std::memory_order_release);
  g_hide_game_hud.store(act.hide_game_hud, std::memory_order_release);
  g_active.store(act.active, std::memory_order_release);
}

bool ShouldDoubleStep() {
  return g_double_step.load(std::memory_order_acquire);
}

bool ShouldFreezeTimers() {
  return g_freeze_timers.load(std::memory_order_acquire);
}

void Shutdown() {
  std::lock_guard<std::mutex> lk(g_rt.mu);
  g_rt.session.RequestExit();
  g_rt.photo_cb = nullptr;
  g_active.store(false, std::memory_order_release);
  g_double_step.store(false, std::memory_order_release);
  g_freeze_timers.store(false, std::memory_order_release);
  g_hide_game_hud.store(false, std::memory_order_release);
}

void OnBuildViewProjection(PPCContext& ctx, uint8_t* base) {
  if (!g_active.load(std::memory_order_acquire)) {
    doa4::stage_tiers::hooks::ApplyStageSelectPreviewCamera(base, ctx.r3.u32);
    __imp__sub_8231A4D8(ctx, base);
    return;
  }

  const uint32_t view_ptr = ctx.r3.u32;
  const bool is_slot = view_ptr >= kCameraBase &&
                       view_ptr < kCameraBase + kCameraCount * kCameraStride &&
                       ((view_ptr - kCameraBase) % kCameraStride) == 0u;
  if (is_slot) {
    const uint32_t slot_idx = (view_ptr - kCameraBase) / kCameraStride;
    const uint8_t active_idx = base[kActiveViewIndexAddr];
    const bool active_slot_valid =
        active_idx < kCameraCount &&
        base[kCameraBase + uint32_t(active_idx) * kCameraStride + kCameraActiveOffset] != 0u;

    std::lock_guard<std::mutex> lk(g_rt.mu);
    bool is_target_slot = false;
    if (active_slot_valid) {
      is_target_slot = (slot_idx == active_idx);
    } else if (g_rt.cam_initialized && g_rt.flown_view >= kCameraBase &&
               g_rt.flown_view < kCameraBase + kCameraCount * kCameraStride &&
               base[g_rt.flown_view + kCameraActiveOffset] != 0u) {
      is_target_slot = (view_ptr == g_rt.flown_view);
    } else {
      uint32_t first_active = kCameraCount;
      for (uint32_t i = 0; i < kCameraCount; ++i) {
        if (base[kCameraBase + i * kCameraStride + kCameraActiveOffset] != 0u) {
          first_active = i;
          break;
        }
      }
      is_target_slot = (slot_idx == first_active);
    }

    if (g_rt.session.active() && is_target_slot) {
      // Handle view-slot changes (e.g. stage-tier transitions) without resetting camera pose.
      if (g_rt.cam_initialized && g_rt.flown_view != 0u && g_rt.flown_view != view_ptr) {
        StoreBeF32(base, g_rt.flown_view + kCameraRollOffset, g_rt.saved_game_roll);
        g_rt.flown_view = view_ptr;
        g_rt.saved_game_roll = LoadBeF32(base, view_ptr + kCameraRollOffset);
      }

      if (!g_rt.cam_initialized || g_rt.reset_pending) {
        const float eye[3] = {LoadBeF32(base, view_ptr + kCameraEyeOffset),
                              LoadBeF32(base, view_ptr + kCameraEyeOffset + 4u),
                              LoadBeF32(base, view_ptr + kCameraEyeOffset + 8u)};
        const float tgt[3] = {LoadBeF32(base, view_ptr + kCameraTargetOffset),
                              LoadBeF32(base, view_ptr + kCameraTargetOffset + 4u),
                              LoadBeF32(base, view_ptr + kCameraTargetOffset + 8u)};
        const float fov = LoadBeF32(base, view_ptr + kCameraFovOffset);
        const float roll = g_rt.cam_initialized ? g_rt.saved_game_roll
                                                : LoadBeF32(base, view_ptr + kCameraRollOffset);
        if (BeginFromView(&g_rt.cam, eye, tgt, fov, roll)) {
          if (!g_rt.cam_initialized) g_rt.saved_game_roll = roll;
          g_rt.cam_initialized = true;
          g_rt.flown_view = view_ptr;
          g_rt.reset_pending = false;
          g_rt.has_step_time = true;
          g_rt.last_step_time = Clock::now();
          g_rt.last_stepped_frame = g_render_frame.load(std::memory_order_relaxed);
        }
      }

      if (g_rt.cam_initialized) {
        const uint64_t frame = g_render_frame.load(std::memory_order_relaxed);
        if (frame != g_rt.last_stepped_frame) {
          g_rt.last_stepped_frame = frame;
          const auto now = Clock::now();
          float dt = 1.0f / 60.0f;
          if (g_rt.has_step_time) {
            dt = std::chrono::duration<float>(now - g_rt.last_step_time).count();
          }
          g_rt.last_step_time = now;
          g_rt.has_step_time = true;
          const CameraInput in = BuildCombinedInputLocked();
          StepCamera(&g_rt.cam, in, dt);
        }

        float tgt[3] = {};
        ComputeTarget(g_rt.cam, tgt);
        StoreBeF32(base, view_ptr + kCameraEyeOffset, g_rt.cam.position[0]);
        StoreBeF32(base, view_ptr + kCameraEyeOffset + 4u, g_rt.cam.position[1]);
        StoreBeF32(base, view_ptr + kCameraEyeOffset + 8u, g_rt.cam.position[2]);
        StoreBeF32(base, view_ptr + kCameraTargetOffset, tgt[0]);
        StoreBeF32(base, view_ptr + kCameraTargetOffset + 4u, tgt[1]);
        StoreBeF32(base, view_ptr + kCameraTargetOffset + 8u, tgt[2]);
        StoreBeF32(base, view_ptr + kCameraFovOffset, g_rt.cam.fov);
        StoreBeF32(base, view_ptr + kCameraRollOffset, g_rt.cam.roll);
      }
    }
  }

  __imp__sub_8231A4D8(ctx, base);
}

void OnRenderHudFrame(PPCContext& ctx, uint8_t* base) {
  if (!g_hide_game_hud.load(std::memory_order_acquire)) {
    __imp__sub_823886D8(ctx, base);
    return;
  }
  const uint8_t prev = base[kHudEnableAddr];
  base[kHudEnableAddr] = 0u;
  __imp__sub_823886D8(ctx, base);
  base[kHudEnableAddr] = prev;
}

}  // namespace doa4::freecam::runtime

// Hook 1: cam_BuildViewProjectionForSlot (0x8231A4D8, r3 = view_ptr).
// Runs AFTER cam_PostProcessViewPosition (0x82319CC0), so writing eye/target
// here guarantees full noclip through walls, floors, ceilings, and stage tiers.
REX_HOOK_RAW(sub_8231A4D8) {
  doa4::freecam::runtime::OnBuildViewProjection(ctx, base);
}

// Hook 2: ui_RenderHudFrame (0x823886D8).
// Clean-view toggle: temporarily gates 0x8303B574 = 0 around the HUD draw so
// DOA4 executes its normal UI render-state reset without drawing 2D fight HUDs.
REX_HOOK_RAW(sub_823886D8) {
  doa4::freecam::runtime::OnRenderHudFrame(ctx, base);
}

// Hook 3: fight_IsTimerAndDamageFrozen (0x8251B2D8).
// While Free Camera is paused, returning 1 stops sub_8251A888 (round countdown
// timer 0x83033B0A / 0x830366DA and elapsed clock), Survival score tick, and
// pending damage drain so matches never time out or reset while frozen.
REX_HOOK_RAW(sub_8251B2D8) {
  if (doa4::freecam::runtime::ShouldFreezeTimers()) {
    ctx.r3.u64 = 1u;
    return;
  }
  __imp__sub_8251B2D8(ctx, base);
}

// Hook 4: fight_IsOnlineHoldActive (0x823E8378).
// While Free Camera is paused, returning 1 holds fight-flow wait loops (KO
// slow-mo, victory pose, round transition countdowns on 0x830ACF94, and
// Battle Viewer's outer loop sub_823E10B0) so rounds/replays stay frozen.
REX_HOOK_RAW(sub_823E8378) {
  if (doa4::freecam::runtime::ShouldFreezeTimers()) {
    ctx.r3.u64 = 1u;
    return;
  }
  __imp__sub_823E8378(ctx, base);
}

// Hook 5: replay_StepController (0x823F0118).
// In Battle Viewer replays, this advances the replay timeline cursor
// (0x830AD428 -> 0x830366DC) and overwrites 0x82FCCC3F = 0 whenever the cursor
// moves, which previously undid Free Camera's pause flag every frame. If
// reached while Free Camera is paused, zeroing the frame delta and playback
// mode makes it take its own native paused branch (cursor unchanged,
// 0x82FCCC3F = 1, audio clock paused) and restores both on return.
REX_HOOK_RAW(sub_823F0118) {
  if (!doa4::freecam::runtime::ShouldFreezeTimers()) {
    __imp__sub_823F0118(ctx, base);
    return;
  }
  constexpr uint32_t kReplayFrameDeltaAddr = 0x83033A10u;
  constexpr uint32_t kReplayPlaybackModeAddr = 0x830AD438u;
  constexpr uint32_t kReplayCameraModeAddr = 0x82FCC953u;
  const float saved_dt = rex::memory::load_and_swap<float>(base + kReplayFrameDeltaAddr);
  const uint8_t saved_mode = base[kReplayPlaybackModeAddr];
  const uint8_t saved_cam = base[kReplayCameraModeAddr];
  rex::memory::store_and_swap<float>(base + kReplayFrameDeltaAddr, 0.0f);
  base[kReplayPlaybackModeAddr] = 0u;
  base[kReplayCameraModeAddr] = 0u;
  __imp__sub_823F0118(ctx, base);
  rex::memory::store_and_swap<float>(base + kReplayFrameDeltaAddr, saved_dt);
  base[kReplayPlaybackModeAddr] = saved_mode;
  base[kReplayCameraModeAddr] = saved_cam;
}
