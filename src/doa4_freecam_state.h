// Pure Free Camera pause, single-frame step, time-speed, HUD, and scene
// eligibility state machine (no SDK, no ImGui); host-tested by
// tests/host/freecam_state_host_test.cpp.
#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

namespace doa4::freecam {

inline constexpr size_t kFiberTaskSlotCount = 24u;
inline constexpr uint32_t kFiberFlagActive = 0x1u;
inline constexpr uint32_t kFiberFlagHeld = 0x2u;
inline constexpr uint8_t kFiberHoldPrioNone = 0xFFu;
inline constexpr size_t kBgmSourceSlotCount = 3u;
inline constexpr uint32_t kMaxPauseSettleFrames = 2u;

// XInput thumbstick click bits and grace window for the L3+R3 Free Camera chord filter.
inline constexpr uint16_t kPadButtonL3 = 0x0040u;
inline constexpr uint16_t kPadButtonR3 = 0x0080u;
inline constexpr uint16_t kPadL3R3Mask = kPadButtonL3 | kPadButtonR3;
inline constexpr uint32_t kL3R3ChordGraceFrames = 5u;

// Synchronous guest-pad exit-release guard (sub_82792040): keeps a slot zeroed
// after leaving Free Camera flying mode until any held button/trigger is released
// (or kExitReleaseMaxFrames elapse), preventing Back/custom binds from leaking
// into DOA4 (e.g. Sparring reset) between OnFrameHead and PadTick.
inline constexpr uint32_t kExitReleaseMaxFrames = 30u;
inline constexpr uint8_t kExitReleaseTriggerThreshold = 30u;

class PadExitReleaseGuard {
 public:
  static constexpr size_t kPadSlotCount = 4u;

  void ArmAll();
  void ClearSlot(uint32_t user);
  void ClearAll();
  bool ShouldZeroPad(uint32_t user, uint16_t buttons, uint8_t lt, uint8_t rt, uint32_t frame);

 private:
  struct Slot {
    bool armed = false;
    bool has_frame = false;
    uint32_t last_frame = 0u;
    uint32_t frames_held = 0u;
    bool last_zeroed = false;
  };
  std::array<Slot, kPadSlotCount> slots_{};
};

struct FreeCamHoldTransition {
  bool publish_hold = false;
  bool exited_flying = false;
  bool hold_keys_down = false;
  bool release_mouse_lock = false;
};

// Synchronizes UI-thread Free Camera active transitions across ToggleFreeCam() and PadTick()
// so a fast F1 -> L (Set Camera & Play) within one 16 ms PadTick still detects flying -> non-flying,
// releases SetUserNeutralHold, unlocks RMB, and calls HoldKeysDownNow() for mnk_mode.
class FreeCamHoldSync {
 public:
  FreeCamHoldTransition OnHotkeyToggle(bool active_now);
  FreeCamHoldTransition OnPadTick(bool active_now, bool exit_hold_changed = false);
  bool was_active() const { return was_active_; }

 private:
  bool was_active_ = false;
};

struct PadChordFilterResult {
  uint16_t buttons = 0u;
  bool trigger_toggle = false;
  bool zero_pad = false;
};

// Filters guest pad reads (sub_82792040) when Free Camera's toggle bind is L3+R3.
// Holds a standalone L3/R3 rising edge for up to kL3R3ChordGraceFrames frames so a staggered
// L3+R3 press never leaks R3 (Sparring position reset) or L3 into DOA4 before Free Camera opens.
// Quick single-stick taps flush a 1-frame press on release; holds pass through after the window.
class PadToggleChordFilter {
 public:
  static constexpr size_t kPadSlotCount = 4u;

  void ClearSlot(uint32_t user);
  void ClearAll();
  PadChordFilterResult Filter(uint32_t user, uint16_t buttons, uint32_t frame,
                              bool eligible, bool toggle_armed);

 private:
  struct Slot {
    bool has_frame = false;
    uint32_t last_frame = 0u;
    uint16_t prev_raw = 0u;
    uint16_t pending_bit = 0u;
    uint32_t pending_frames = 0u;
    bool swallow_until_release = false;
    PadChordFilterResult last_result{};
  };
  std::array<Slot, kPadSlotCount> slots_{};
};

// Bitmask of fiber task table slots (0x83100F28) to transiently hold while Free Camera is paused.
// Always matches DOA4's native pause list (0x82C65CA0: {2,3,5,6,7,8,9,10} = fight state machine,
// cutscene script VM, round judgement, AI/stage, fighter step, airborne/fall physics, animation/root
// motion, hit spheres), plus slot 1 (flow_StepStateMachine) in attract/demo mode (scene_state == 1).
// Never holds slot 0 (game_SessionMainTask) or slot 11 (cam_UpdateAllViews / Free Camera).
uint32_t PauseHoldSlotMask(uint8_t scene_state);

// Sets kFiberFlagHeld on active, currently unheld slots in target_mask; returns bitmask of slots held.
uint32_t ApplyTransientFiberHold(uint32_t flags[kFiberTaskSlotCount], uint32_t target_mask);

// Clears kFiberFlagHeld on slots in held_mask unless the guest newly held the slot during the pass
// (post_hold_prio[slot] != kFiberHoldPrioNone && post_hold_prio[slot] != pre_hold_prio[slot]) or
// deactivated the slot. Comparing against pre_hold_prio avoids mistaking a stale non-0xFF priority
// left on an inactive slot by an earlier fiber_HoldTasks call for a new guest hold.
void RestoreTransientFiberHold(uint32_t flags[kFiberTaskSlotCount],
                               const uint8_t pre_hold_prio[kFiberTaskSlotCount],
                               const uint8_t post_hold_prio[kFiberTaskSlotCount],
                               uint32_t held_mask);

// Returns true when an unguarded per-frame emitter spawner (such as Stage 0x1A's
// scene 24 frame 2211 Hayate teleport spawn in sub_825AB130, which omits the
// DAT_83101f3b == 0 check present in sibling scenes 27/28) must be suppressed
// because fx_UpdateEffectNodeLists is paused and new nodes would accumulate in
// liveNodes until g_gfx_FrameArena overflows (std::bad_alloc 0xE06D7363).
bool ShouldSuppressPausedFxSpawn(bool freeze_timers, uint8_t stage_pause_byte);

// Tracks paused PPC timebase ticks per BGM stream source slot (0..2) so cutscene wait-on-audio
// synchronization (snd_GetElapsedTimeOfActiveSource, 0x82778868) does not jump ahead after unpausing.
class StreamClockCompensator {
 public:
  void Reset();
  void OnPauseBegin(uint64_t now_tb);
  void OnStepOneFrame(uint64_t frame_ticks);
  void OnPauseEnd(uint64_t now_tb, const uint64_t active_start_times[kBgmSourceSlotCount],
                  const bool active_mask[kBgmSourceSlotCount]);
  uint64_t AdjustElapsed(size_t slot, uint64_t start_time, uint64_t raw_elapsed, uint64_t now_tb);
  bool paused() const { return paused_; }

 private:
  struct Slot {
    bool valid = false;
    uint64_t start_time = 0;
    uint64_t accumulated = 0;
  };
  Slot slots_[kBgmSourceSlotCount]{};
  bool paused_ = false;
  uint64_t pause_start_tb_ = 0;
};

enum class SpeedTier : uint8_t {
  kQuarter = 0,  // 0.25x (via 0x830B8CBC)
  kHalf = 1,     // 0.50x (via 0x830B8CBC)
  kNormal = 2,   // 1x
  kDouble = 3,   // 2x (via double fiber-scheduler step)
};

float SpeedScale(SpeedTier t);
const char* SpeedLabel(SpeedTier t);

enum class InputDevice : uint8_t {
  kController = 0,
  kKeyboard = 1,
};

struct SceneSnapshot {
  uint8_t scene_state = 0;           // 0x830AD1B2 (4 = fight/training/victory/fullscreen spectate, 1 = replay, 2 = 3D lobby)
  uint8_t replay_flag = 0;           // 0x83036A30
  uint32_t retail_online = 0;        // 0x8310B784
  uint8_t fight_state = 0;           // 0x830ACF85 (2 = active fight round, 6 = online spectator playback 823EA4E8)
  uint32_t spectator_stream_state = 0;  // 0x833F9F00 (5 = active spectator chunk ring)
  int32_t leader_state = 0;          // sub_8243C3B0() (-1 = spectator, 0 = fighter, 1 = leader fighter)
  bool np_active = false;            // doa4::np::Active()
  bool session_locked = false;
  bool rpo_rollback_active = false;  // doa4::rpo::rollback::Active()
  bool any_view_active = false;
};

enum class ScenePolicy : uint8_t {
  kBlocked = 0,
  kOfflineFull = 1,
  kOnlineSpectator = 2,
};

// Returns kOfflineFull for eligible offline 3D scenes, kOnlineSpectator for fullscreen DOA ONLINE
// spectating (camera-only, no pause/step/speed), or kBlocked otherwise.
ScenePolicy SceneFreeCamPolicy(const SceneSnapshot& s);

// Eligible offline 3D scene or fullscreen DOA ONLINE spectating with an active camera view.
bool SceneAllowsFreeCam(const SceneSnapshot& s);

// Suppresses Clean-view 2D HUD hiding while DOA4's native pause/quit menu (0x83033A7B != 0) is open
// so players and online spectators can always see the pause/leave-match menu.
bool ShouldHideGameHudNow(bool hide_game_hud, uint8_t pause_menu_active);

// Returns true only when calling DOA4's sub_8243C3B0 (room_GetLocalLeaderState) is both
// needed (fast RAM checks indicate fullscreen online spectating) and safe (g_net_OnlineManager
// pointer at 0x82E6EC10 is a valid guest pointer and neither PC netplay nor RPO rollback is active).
bool ShouldQueryOnlineLeaderState(uint8_t scene_state, uint8_t fight_state,
                                  uint32_t retail_online, uint32_t spectator_stream_state,
                                  bool np_active, bool rpo_rollback_active,
                                  uint32_t online_mgr_ptr);

// Returns true when the Free Camera Controls HUD overlay should be visible (hidden whenever
// the Esc menu or online chat typing suspends Free Camera input).
bool ShouldShowFreeCamHudOverlay(bool active, bool hud_visible, bool menu_open, bool chat_typing);

enum class SessionMode : uint8_t {
  kOff = 0,
  kFlying = 1,
  kPinned = 2,
};

struct FrameActions {
  bool active = false;
  bool camera_override = false;
  bool pinned = false;
  bool pinned_now = false;
  bool write_pause = false;
  uint8_t pause_value = 0;
  bool freeze_timers = false;
  bool audio_paused = false;
  bool step_frame_now = false;
  bool write_time_scale = false;
  float time_scale = 1.0f;
  bool double_step = false;
  bool hide_game_hud = false;
  bool exited_now = false;
  bool exited_from_pinned = false;
};

class SessionState {
 public:
  bool TryEnter(const SceneSnapshot& s, bool feature_enabled, int pad_slot, InputDevice dev,
                bool pause_on_enter = false);
  void RequestPinAndPlay();
  void RequestExit();
  void TogglePause();
  void RequestStepFrame();
  void StepSpeed(int delta);
  void ToggleHud();
  void ToggleGameHud();
  void SetMenuSuspended(bool suspended);
  void SetChatSuspended(bool suspended);
  void NoteDevice(InputDevice dev);

  FrameActions StepFrame(const SceneSnapshot& s, bool feature_enabled,
                         uint8_t guest_pause_now, float guest_time_scale_now,
                         bool fighter_moved_now = false);

  SessionMode mode() const { return mode_; }
  bool active() const { return mode_ == SessionMode::kFlying; }
  bool pinned() const { return mode_ == SessionMode::kPinned; }
  bool camera_override() const { return mode_ != SessionMode::kOff; }
  bool time_controls_allowed() const { return time_controls_allowed_; }
  bool paused() const { return paused_; }
  SpeedTier speed() const { return speed_; }
  bool hud_visible() const { return hud_visible_; }
  bool game_hud_hidden() const { return game_hud_hidden_; }
  bool menu_suspended() const { return menu_suspended_; }
  bool chat_suspended() const { return chat_suspended_; }
  bool input_suspended() const { return menu_suspended_ || chat_suspended_; }
  int pad_slot() const { return pad_slot_; }
  InputDevice last_device() const { return last_device_; }

 private:
  SessionMode mode_ = SessionMode::kOff;
  bool was_override_ = false;
  bool exit_requested_ = false;
  bool pin_requested_ = false;
  bool time_controls_allowed_ = true;
  bool paused_ = false;
  bool step_pending_ = false;
  bool pause_written_ = false;
  uint8_t saved_guest_pause_ = 0u;
  uint32_t pause_settle_frames_ = 0u;
  bool time_scale_modified_ = false;
  SpeedTier speed_ = SpeedTier::kNormal;
  bool hud_visible_ = true;
  bool game_hud_hidden_ = false;
  bool menu_suspended_ = false;
  bool chat_suspended_ = false;
  int pad_slot_ = 0;
  InputDevice last_device_ = InputDevice::kController;
};

// Coordinates deterministic cloth vertex-buffer writes across DOA4's 12 cloth slots
// (g_cloth_Slots at 0x83301940, stride 0xC0) and 47-entry worker job queue (0x83302240).
//
// DOA4's ayaAA.cat (Ayane's head: sheets 0&1 share 32 verts, sheets 4&5 share 20 verts) and
// chrthree.afs[165..177] (Helena's heads: sheets 0&1 and 2&3 each share 7 verts) contain
// overlapping GRID_WRITE offsets within one MULTI_CLOTH. While paused (g_fight_PauseHoldByte != 0),
// cloth_StepSlotSync skips physics but cloth_WriteSlotVerticesSync still queues all sheets every
// frame to the 5 cloth workers, causing parallel cloth_WriteGridToVertexBuffers races (and
// mid-loop vertex tears) that make hair visibly flicker even when frozen.
//
// Two-part fix:
// 1. Paused slots with frozen inputs (do_step == 0 && do_reset == 0) write their sheets in strict
//    ascending order 0..clothCount-1 synchronously once per double-buffer parity (0 and 1), then
//    skip redundant VB writes until unpaused, stepped, or inputs change.
// 2. Live multi-sheet slots (>= 2 sheets writing the same modelObject) keep cloth_StepCloth fully
//    parallel across the 5 cloth workers, deferring cloth_WriteSlotVerticesSync(slot, 0) to the
//    worker that finishes the final step for that slot so overlapping writes always run in
//    deterministic sheet order 0..clothCount-1 with zero data race.
inline constexpr size_t kClothSlotCount = 12u;
inline constexpr size_t kClothJobQueueCapacity = 47u;

enum class PausedClothWriteAction : uint8_t {
  kDeferToGame = 0,
  kWriteSyncNow,
  kSkipClean,
};

struct ClothSlotSnapshot {
  uint32_t multi_cloth = 0u;
  uint32_t model_object = 0u;
  int32_t cloth_count = 0;
  uint32_t do_reset = 0u;
  uint32_t do_step = 0u;
  uint32_t do_write_vb = 0u;
  uint8_t parity = 0u;
  uint64_t input_hash = 0u;
};

struct QueuedClothJobRef {
  uint32_t cloth_ptr = 0u;
  uint32_t model_object = 0u;
  int32_t slot = -1;
  bool has_step = false;
  bool has_write_vb = false;
};

class ClothWriteCoordinator {
 public:
  void Reset();

  PausedClothWriteAction PlanPausedSlot(size_t slot, bool paused, const ClothSlotSnapshot& snap);

  uint32_t BeginLiveFrame(const QueuedClothJobRef* jobs, size_t count);

  int OnWorkerClothStepped(uint32_t cloth_ptr);

 private:
  struct PausedCache {
    bool valid = false;
    uint8_t clean_parity_mask = 0u;
    uint32_t multi_cloth = 0u;
    uint32_t model_object = 0u;
    int32_t cloth_count = 0;
    uint64_t input_hash = 0u;
  };
  struct DeferredEntry {
    uint32_t cloth_ptr = 0u;
    int32_t slot = -1;
  };
  std::array<PausedCache, kClothSlotCount> paused_cache_{};
  std::array<DeferredEntry, kClothJobQueueCapacity> deferred_entries_{};
  size_t deferred_entry_count_ = 0u;
  std::array<std::atomic<int>, kClothSlotCount> pending_steps_{};
};

}  // namespace doa4::freecam
