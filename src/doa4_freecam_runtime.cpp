#include "doa4_freecam_runtime.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <mutex>
#include <string>

#include <rex/chrono.h>
#include <rex/logging/log_category.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_freecam.h"
#include "doa4_sdk.h"
#include "doa4_stage_tiers_hooks.h"
#include "net/np_session.h"
#include "rollback/rb_render_skip_hooks.h"
#if defined(DOA4_ROLLBACK)
#include <rex/savestate.h>
#endif

extern "C" {
REX_EXTERN(__imp__sub_8231A4D8);
REX_EXTERN(__imp__sub_823886D8);
REX_EXTERN(__imp__sub_8251B2D8);
REX_EXTERN(__imp__sub_823E8378);
REX_EXTERN(__imp__sub_823F0118);
REX_EXTERN(__imp__sub_82778868);
REX_EXTERN(__imp__sub_823C5BC8);
REX_EXTERN(__imp__sub_8237C4D0);
REX_EXTERN(__imp__sub_8237CAE8);
REX_EXTERN(sub_82986C98);
REX_EXTERN(sub_82986C70);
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
constexpr uint32_t kPauseMenuActiveAddr = 0x83033A7Bu;
constexpr uint32_t kStagePauseByteAddr = 0x83101F3Bu;  // stage_BeginFrame copy of 0x82FCCC3F

// Fiber task scheduler table (frame_RunFiberTaskTable 0x824F31E8) and hold-priority table.
constexpr uint32_t kFiberTaskTableAddr = 0x83100F28u;
constexpr uint32_t kFiberTaskStride = 0x1Cu;
constexpr uint32_t kTaskHoldPriorityAddr = 0x830B8CC0u;

// Audio engine & XACT category pause (snd_PauseNamedCategories 0x8276D610 / 0x8277C198).
constexpr uint32_t kSndEnginePtrAddr = 0x831A7AC8u;
constexpr uint32_t kSndEngineCuesPausedOff = 0x10u;
constexpr uint32_t kSndEngineBgmMgrOff = 0x64u;
constexpr uint32_t kBgmSourcesOff = 0x08u;
constexpr uint32_t kBgmSourceStride = 0xA0u;
constexpr uint32_t kBgmSourceInUseOff = 0x08u;
constexpr uint32_t kBgmSourceFadeKindOff = 0x10u;
constexpr uint32_t kBgmSourceStartTimeOff = 0x68u;
constexpr uint32_t kXactGlobalEnginePtrAddr = 0x82F6C838u;
constexpr uint32_t kXactCatVoiceAddr = 0x822BAF10u;
constexpr uint32_t kXactCatStageAddr = 0x822BAF18u;
constexpr uint32_t kXactCatFightAddr = 0x822BAF20u;
constexpr uint32_t kXactCatMusicAddr = 0x822BAF44u;
constexpr uint32_t kGuestFlatEnd = 0xFFFFF000u;

// Cutscene subtitle tween & remaining duration (ui_StepSubtitleTweenAndDraw 0x823C5BC8).
constexpr uint32_t kSubtitleTweenLenBaseAddr = 0x830AABF4u;
constexpr uint32_t kSubtitleTweenStride = 20u;
constexpr size_t kSubtitleTweenCount = 7u;
constexpr uint32_t kSubtitleRemainingAddr = 0x830AB55Cu;
constexpr uint32_t kSubtitleActiveAddr = 0x830AB560u;

constexpr double kStreamFrameSeconds = 0.016683351;  // snd_GetStreamPositionInFrames 0x82384CF0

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

  // Audio pause & cutscene stream-sync compensation (guest thread under mu).
  bool audio_paused_by_freecam = false;
  bool music_paused_by_freecam = false;
  bool was_pause_menu_open = false;
  uint32_t saved_cues_paused = 0u;
  StreamClockCompensator stream_clock{};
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

uint32_t LoadBeU32(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint32_t>(base + addr);
}

void StoreBeU32(uint8_t* base, uint32_t addr, uint32_t v) {
  rex::memory::store_and_swap<uint32_t>(base + addr, v);
}

uint64_t LoadBeU64(const uint8_t* base, uint32_t addr) {
  return rex::memory::load_and_swap<uint64_t>(base + addr);
}

bool ValidGuestPtr(uint32_t addr) {
  return addr >= 0x00010000u && addr < kGuestFlatEnd;
}

void SnapshotActiveBgmSources(const uint8_t* base, uint64_t starts[kBgmSourceSlotCount],
                              bool active[kBgmSourceSlotCount]) {
  for (size_t i = 0; i < kBgmSourceSlotCount; ++i) {
    starts[i] = 0u;
    active[i] = false;
  }
  const uint32_t eng = LoadBeU32(base, kSndEnginePtrAddr);
  if (!ValidGuestPtr(eng)) return;
  const uint32_t mgr = LoadBeU32(base, eng + kSndEngineBgmMgrOff);
  if (!ValidGuestPtr(mgr)) return;
  for (size_t i = 0; i < kBgmSourceSlotCount; ++i) {
    const uint32_t src = mgr + kBgmSourcesOff + uint32_t(i) * kBgmSourceStride;
    if (LoadBeU32(base, src + kBgmSourceInUseOff) == 1u) {
      active[i] = true;
      starts[i] = LoadBeU64(base, src + kBgmSourceStartTimeOff);
    }
  }
}

uint32_t GetSndEngineCuesPaused(const uint8_t* base) {
  const uint32_t eng = LoadBeU32(base, kSndEnginePtrAddr);
  return ValidGuestPtr(eng) ? LoadBeU32(base, eng + kSndEngineCuesPausedOff) : 0u;
}

void SetSndEngineCuesPaused(uint8_t* base, uint32_t paused) {
  const uint32_t eng = LoadBeU32(base, kSndEnginePtrAddr);
  if (ValidGuestPtr(eng)) {
    StoreBeU32(base, eng + kSndEngineCuesPausedOff, paused);
  }
}

void SetXactCategoryPaused(PPCContext& ctx, uint8_t* base, uint32_t cat_name_addr, bool pause) {
  if (!ValidGuestPtr(LoadBeU32(base, kXactGlobalEnginePtrAddr))) return;
  const uint64_t saved_r3 = ctx.r3.u64;
  const uint64_t saved_r4 = ctx.r4.u64;
  const uint64_t saved_r5 = ctx.r5.u64;
  const uint64_t saved_r6 = ctx.r6.u64;
  const uint64_t saved_r7 = ctx.r7.u64;
  const uint64_t saved_r8 = ctx.r8.u64;
  const uint64_t saved_r9 = ctx.r9.u64;
  const uint64_t saved_r10 = ctx.r10.u64;
  const uint64_t saved_r11 = ctx.r11.u64;
  const uint64_t saved_r12 = ctx.r12.u64;
  const uint64_t saved_lr = ctx.lr;

  ctx.r3.u64 = cat_name_addr;
  sub_82986C98(ctx, base);
  const uint16_t cat = ctx.r3.u16;
  if (cat != 0xFFFFu) {
    ctx.r3.u64 = cat;
    ctx.r4.u64 = pause ? 1u : 0u;
    sub_82986C70(ctx, base);
  }

  ctx.r3.u64 = saved_r3;
  ctx.r4.u64 = saved_r4;
  ctx.r5.u64 = saved_r5;
  ctx.r6.u64 = saved_r6;
  ctx.r7.u64 = saved_r7;
  ctx.r8.u64 = saved_r8;
  ctx.r9.u64 = saved_r9;
  ctx.r10.u64 = saved_r10;
  ctx.r11.u64 = saved_r11;
  ctx.r12.u64 = saved_r12;
  ctx.lr = saved_lr;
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

void OnFrameHead(PPCContext& ctx, uint8_t* base) {
  if (!base) return;
  g_render_frame.fetch_add(1, std::memory_order_relaxed);

  bool do_pause_sfx = false;
  bool do_resume_sfx = false;
  bool do_pause_music = false;
  bool do_resume_music = false;
  uint32_t restore_cues_paused = 0u;

  {
    std::lock_guard<std::mutex> lk(g_rt.mu);
    g_rt.last_scene = ReadSceneSnapshotLocked(base, g_rt.session_locked);

    const uint8_t pause_now = base[kPauseFlagAddr];
    const float scale_now = LoadBeF32(base, kTimeScaleAddr);
    const FrameActions act = g_rt.session.StepFrame(g_rt.last_scene, g_rt.feature_enabled, pause_now, scale_now);

    if (act.write_pause) base[kPauseFlagAddr] = act.pause_value;
    if (act.write_time_scale) StoreBeF32(base, kTimeScaleAddr, act.time_scale);

    if (g_rt.last_scene.replay_flag == 0u && !act.audio_paused) {
      g_rt.stream_clock.Reset();
    }

    const bool pause_menu_open = base[kPauseMenuActiveAddr] != 0u;
    const bool pause_menu_just_closed = g_rt.was_pause_menu_open && !pause_menu_open;
    g_rt.was_pause_menu_open = pause_menu_open;

    if (act.audio_paused) {
      if (!pause_menu_open && (!g_rt.audio_paused_by_freecam || pause_menu_just_closed)) {
        if (!g_rt.audio_paused_by_freecam) {
          g_rt.saved_cues_paused = GetSndEngineCuesPaused(base);
        } else {
          // Native pause menu just closed and unpaused cues; resume should return to unpaused.
          g_rt.saved_cues_paused = 0u;
        }
        do_pause_sfx = true;
        g_rt.audio_paused_by_freecam = true;
      }
      if (!pause_menu_open && g_rt.last_scene.replay_flag != 0u &&
          (!g_rt.music_paused_by_freecam || pause_menu_just_closed)) {
        do_pause_music = true;
        g_rt.music_paused_by_freecam = true;
      }
      // Only compensate cutscene stream elapsed time while Free Cam actually holds Music paused.
      if (g_rt.music_paused_by_freecam) {
        if (!g_rt.stream_clock.paused()) {
          g_rt.stream_clock.OnPauseBegin(rex::Clock::QueryGuestTickCount());
        } else if (act.step_frame_now) {
          const uint64_t frame_ticks =
              static_cast<uint64_t>(double(rex::Clock::GetGuestTickFrequency()) * kStreamFrameSeconds);
          g_rt.stream_clock.OnStepOneFrame(frame_ticks);
        }
      }
    } else if (g_rt.stream_clock.paused() || g_rt.audio_paused_by_freecam || g_rt.music_paused_by_freecam) {
      if (g_rt.stream_clock.paused()) {
        uint64_t starts[kBgmSourceSlotCount]{};
        bool active[kBgmSourceSlotCount]{};
        SnapshotActiveBgmSources(base, starts, active);
        g_rt.stream_clock.OnPauseEnd(rex::Clock::QueryGuestTickCount(), starts, active);
      }
      if (g_rt.audio_paused_by_freecam) {
        do_resume_sfx = !pause_menu_open;
        restore_cues_paused = g_rt.saved_cues_paused;
        g_rt.audio_paused_by_freecam = false;
        g_rt.saved_cues_paused = 0u;
      }
      if (g_rt.music_paused_by_freecam) {
        do_resume_music = !pause_menu_open;
        g_rt.music_paused_by_freecam = false;
      }
    }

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

  // Call XACT guest wrappers outside g_rt.mu.
  if (do_pause_sfx) {
    SetSndEngineCuesPaused(base, 1u);
    SetXactCategoryPaused(ctx, base, kXactCatVoiceAddr, true);
    SetXactCategoryPaused(ctx, base, kXactCatStageAddr, true);
    SetXactCategoryPaused(ctx, base, kXactCatFightAddr, true);
  }
  if (do_pause_music) {
    SetXactCategoryPaused(ctx, base, kXactCatMusicAddr, true);
  }
  if (do_resume_sfx) {
    SetSndEngineCuesPaused(base, restore_cues_paused);
    SetXactCategoryPaused(ctx, base, kXactCatVoiceAddr, false);
    SetXactCategoryPaused(ctx, base, kXactCatStageAddr, false);
    SetXactCategoryPaused(ctx, base, kXactCatFightAddr, false);
  }
  if (do_resume_music) {
    SetXactCategoryPaused(ctx, base, kXactCatMusicAddr, false);
  }
}

FiberPassState BeginFiberSchedulerPass(uint8_t* base) {
  FiberPassState pass{};
  if (!base || !g_freeze_timers.load(std::memory_order_acquire)) return pass;
  const uint32_t target_mask = PauseHoldSlotMask(base[kSceneStateAddr]);
  uint32_t flags[kFiberTaskSlotCount]{};
  for (size_t s = 0; s < kFiberTaskSlotCount; ++s) {
    flags[s] = LoadBeU32(base, kFiberTaskTableAddr + uint32_t(s) * kFiberTaskStride);
    pass.pre_hold_prio[s] = base[kTaskHoldPriorityAddr + uint32_t(s)];
  }
  pass.held_mask = ApplyTransientFiberHold(flags, target_mask);
  if (pass.held_mask != 0u) {
    for (size_t s = 0; s < kFiberTaskSlotCount; ++s) {
      if ((pass.held_mask & (1u << s)) != 0u) {
        StoreBeU32(base, kFiberTaskTableAddr + uint32_t(s) * kFiberTaskStride, flags[s]);
      }
    }
  }
  return pass;
}

void EndFiberSchedulerPass(uint8_t* base, const FiberPassState& pass) {
  if (!base || pass.held_mask == 0u) return;
  uint32_t flags[kFiberTaskSlotCount]{};
  uint8_t post_hold_prio[kFiberTaskSlotCount]{};
  for (size_t s = 0; s < kFiberTaskSlotCount; ++s) {
    if ((pass.held_mask & (1u << s)) != 0u) {
      flags[s] = LoadBeU32(base, kFiberTaskTableAddr + uint32_t(s) * kFiberTaskStride);
      post_hold_prio[s] = base[kTaskHoldPriorityAddr + uint32_t(s)];
    } else {
      post_hold_prio[s] = kFiberHoldPrioNone;
    }
  }
  RestoreTransientFiberHold(flags, pass.pre_hold_prio, post_hold_prio, pass.held_mask);
  for (size_t s = 0; s < kFiberTaskSlotCount; ++s) {
    if ((pass.held_mask & (1u << s)) != 0u) {
      StoreBeU32(base, kFiberTaskTableAddr + uint32_t(s) * kFiberTaskStride, flags[s]);
    }
  }
}

void OnGetElapsedTimeOfActiveSource(PPCContext& ctx, uint8_t* base) {
  const uint32_t mgr = ctx.r3.u32;
  __imp__sub_82778868(ctx, base);
  if (!base || ctx.r3.u64 == 0u || !ValidGuestPtr(mgr)) return;

  // Match sub_82778868's exact fade-kind priority order: 2 (steady), 3 (fading up), 4 (fading down).
  static constexpr uint32_t kFadeKinds[3] = {2u, 3u, 4u};
  size_t found_slot = kBgmSourceSlotCount;
  uint64_t found_start = 0u;
  for (uint32_t kind : kFadeKinds) {
    for (size_t i = 0; i < kBgmSourceSlotCount; ++i) {
      const uint32_t src = mgr + kBgmSourcesOff + uint32_t(i) * kBgmSourceStride;
      if (LoadBeU32(base, src + kBgmSourceInUseOff) == 1u &&
          LoadBeU32(base, src + kBgmSourceFadeKindOff) == kind) {
        found_slot = i;
        found_start = LoadBeU64(base, src + kBgmSourceStartTimeOff);
        break;
      }
    }
    if (found_slot < kBgmSourceSlotCount) break;
  }
  if (found_slot >= kBgmSourceSlotCount) return;

  const uint64_t now_tb = rex::Clock::QueryGuestTickCount();
  std::lock_guard<std::mutex> lk(g_rt.mu);
  ctx.r3.u64 = g_rt.stream_clock.AdjustElapsed(found_slot, found_start, ctx.r3.u64, now_tb);
}

void OnStepSubtitleTweenAndDraw(PPCContext& ctx, uint8_t* base) {
  if (!base || !g_freeze_timers.load(std::memory_order_acquire) ||
      LoadBeU32(base, kSubtitleActiveAddr) == 0u) {
    __imp__sub_823C5BC8(ctx, base);
    return;
  }
  uint32_t saved_len[kSubtitleTweenCount]{};
  for (size_t i = 0; i < kSubtitleTweenCount; ++i) {
    const uint32_t addr = kSubtitleTweenLenBaseAddr + uint32_t(i) * kSubtitleTweenStride;
    saved_len[i] = LoadBeU32(base, addr);
    StoreBeU32(base, addr, 0xFFFFFFFFu);
  }
  const uint32_t saved_rem = LoadBeU32(base, kSubtitleRemainingAddr);
  const uint32_t saved_act = LoadBeU32(base, kSubtitleActiveAddr);
  __imp__sub_823C5BC8(ctx, base);
  for (size_t i = 0; i < kSubtitleTweenCount; ++i) {
    const uint32_t addr = kSubtitleTweenLenBaseAddr + uint32_t(i) * kSubtitleTweenStride;
    StoreBeU32(base, addr, saved_len[i]);
  }
  StoreBeU32(base, kSubtitleRemainingAddr, saved_rem);
  StoreBeU32(base, kSubtitleActiveAddr, saved_act);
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
  g_rt.audio_paused_by_freecam = false;
  g_rt.music_paused_by_freecam = false;
  g_rt.stream_clock.Reset();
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
#if defined(DOA4_ROLLBACK)
  const bool discard = rex::savestate::IsGpuDiscardActive();
#else
  const bool discard = false;
#endif
  doa4::rb::render_skip::hooks::ScopedPhase prof(doa4::rb::render_skip::Phase::kHudDraw, discard);
  const bool skip_hud = g_hide_game_hud.load(std::memory_order_acquire) ||
                        doa4::rb::render_skip::hooks::ShouldSkipNow(doa4::rb::render_skip::kHudDraw);
  if (!skip_hud) {
    __imp__sub_823886D8(ctx, base);
    return;
  }
  const uint8_t prev = base[kHudEnableAddr];
  base[kHudEnableAddr] = 0u;
  __imp__sub_823886D8(ctx, base);
  base[kHudEnableAddr] = prev;
}

bool TrySuppressPausedFxSpawn(PPCContext& ctx, uint8_t* base) {
  if (!base) return false;
  if (!ShouldSuppressPausedFxSpawn(ShouldFreezeTimers(), base[kStagePauseByteAddr])) {
    return false;
  }
  const uint32_t out_ref = ctx.r3.u32;
  if (ValidGuestPtr(out_ref)) {
    StoreBeU32(base, out_ref + 0u, 0u);
    StoreBeU32(base, out_ref + 4u, 0u);
  }
  return true;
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

// Hook 6: snd_GetElapsedTimeOfActiveSource (0x82778868).
// Subtracts time spent paused in Free Camera so Story Mode cutscene audio-wait
// synchronization (snd_GetStreamPositionInFrames -> script_StepFightScript)
// does not jump ahead and skip the cutscene after unpausing.
REX_HOOK_RAW(sub_82778868) {
  doa4::freecam::runtime::OnGetElapsedTimeOfActiveSource(ctx, base);
}

// Hook 7: ui_StepSubtitleTweenAndDraw (0x823C5BC8).
// Keeps cutscene subtitles drawn at their exact frozen state while Free Camera
// is paused instead of letting their tweens and duration timer count down to 0.
REX_HOOK_RAW(sub_823C5BC8) {
  doa4::freecam::runtime::OnStepSubtitleTweenAndDraw(ctx, base);
}

// Hooks 8 & 9: fx_SpawnEmitterC (0x8237C4D0) and fx_CreateRotatingEmitterNodeA (0x8237CAE8).
// In Stage 0x1A (Kasumi's Waterfall Bridge cutscene, scene 24 frame 2211 Hayate teleport),
// stageobj_Stage1AStepParticlesAndSpawns (0x825AB130) calls both without checking the stage
// pause byte DAT_83101f3b == 0 (unlike sibling teleport cutscenes 27/28 in 0x82588438 and
// 0x826D0D38). While Free Camera stays paused on frame 2211, fx_UpdateEffectNodeLists is
// paused so 120 emitters/sec pile up in liveNodes until g_gfx_FrameArena overflows and
// gfx_FrameArenaAlloc (0x827819A0) throws std::bad_alloc (0xE06D7363). Suppressing spawns
// on paused frames using the functions' native null-outRef contract fixes the crash while
// preserving the single spawn on the stepped/live frame 2211.
REX_HOOK_RAW(sub_8237C4D0) {
  if (doa4::freecam::runtime::TrySuppressPausedFxSpawn(ctx, base)) return;
  __imp__sub_8237C4D0(ctx, base);
}

REX_HOOK_RAW(sub_8237CAE8) {
  if (doa4::freecam::runtime::TrySuppressPausedFxSpawn(ctx, base)) return;
  __imp__sub_8237CAE8(ctx, base);
}
