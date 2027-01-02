#include <cmath>
#include <cstdio>
#include <cstring>

#include "../../src/doa4_freecam_state.h"

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

bool Near(float a, float b, float eps = 1e-5f) {
  return std::fabs(a - b) <= eps;
}

#define CHECK(x) Check((x), #x, __LINE__)

using namespace doa4::freecam;

SceneSnapshot OfflineFight() {
  SceneSnapshot s{};
  s.scene_state = 4;
  s.any_view_active = true;
  return s;
}

SceneSnapshot OnlineSpectator() {
  SceneSnapshot s{};
  s.scene_state = 4;
  s.retail_online = 1;
  s.fight_state = 6;
  s.spectator_stream_state = 5;
  s.leader_state = -1;
  s.any_view_active = true;
  return s;
}

void TestSceneEligibility() {
  SceneSnapshot s = OfflineFight();
  CHECK(SceneAllowsFreeCam(s));

  SceneSnapshot replay{};
  replay.scene_state = 1;
  replay.any_view_active = true;
  CHECK(SceneAllowsFreeCam(replay));

  SceneSnapshot replay_flag{};
  replay_flag.scene_state = 0;
  replay_flag.replay_flag = 1;
  replay_flag.any_view_active = true;
  CHECK(SceneAllowsFreeCam(replay_flag));

  SceneSnapshot menu{};
  menu.scene_state = 3;
  menu.any_view_active = true;
  CHECK(!SceneAllowsFreeCam(menu));

  SceneSnapshot no_view = OfflineFight();
  no_view.any_view_active = false;
  CHECK(!SceneAllowsFreeCam(no_view));

  SceneSnapshot np = OfflineFight();
  np.np_active = true;
  CHECK(!SceneAllowsFreeCam(np));

  SceneSnapshot locked = OfflineFight();
  locked.session_locked = true;
  CHECK(!SceneAllowsFreeCam(locked));

  SceneSnapshot retail_online = OfflineFight();
  retail_online.retail_online = 1;
  CHECK(!SceneAllowsFreeCam(retail_online));
}

void TestEnterLivePauseAndSingleFrameStep() {
  SessionState st;
  const SceneSnapshot fight = OfflineFight();

  CHECK(!st.TryEnter(fight, /*feature_enabled=*/false, 0, InputDevice::kController));
  CHECK(!st.active());

  CHECK(st.TryEnter(fight, /*feature_enabled=*/true, 1, InputDevice::kController));
  CHECK(st.active());
  CHECK(!st.paused());
  CHECK(st.hud_visible());
  CHECK(!st.game_hud_hidden());
  CHECK(st.pad_slot() == 1);

  // RequestStepFrame while unpaused is a no-op.
  st.RequestStepFrame();
  FrameActions a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.active);
  CHECK(!a.write_pause);
  CHECK(!a.freeze_timers);

  // Pause writes pause=1 and freezes round/transition timers.
  st.TogglePause();
  CHECK(st.paused());
  a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.active);
  CHECK(a.write_pause && a.pause_value == 1);
  CHECK(a.freeze_timers);

  // Single-frame step clears pause and unfreezes timers for exactly one tick, then re-freezes.
  st.RequestStepFrame();
  a = st.StepFrame(fight, true, 1, 1.0f);
  CHECK(a.active);
  CHECK(a.write_pause && a.pause_value == 0);
  CHECK(!a.freeze_timers);

  a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.active);
  CHECK(a.write_pause && a.pause_value == 1);
  CHECK(a.freeze_timers);

  // Resume writes pause=0 and unfreezes timers.
  st.TogglePause();
  CHECK(!st.paused());
  a = st.StepFrame(fight, true, 1, 1.0f);
  CHECK(a.active);
  CHECK(a.write_pause && a.pause_value == 0);
  CHECK(!a.freeze_timers);
}

void TestSpeedTiersAndDoubleStep() {
  CHECK(Near(SpeedScale(SpeedTier::kQuarter), 0.25f));
  CHECK(Near(SpeedScale(SpeedTier::kHalf), 0.50f));
  CHECK(Near(SpeedScale(SpeedTier::kNormal), 1.0f));
  CHECK(Near(SpeedScale(SpeedTier::kDouble), 2.0f));
  CHECK(std::strcmp(SpeedLabel(SpeedTier::kQuarter), "0.25x") == 0);
  CHECK(std::strcmp(SpeedLabel(SpeedTier::kHalf), "0.50x") == 0);
  CHECK(std::strcmp(SpeedLabel(SpeedTier::kNormal), "1x") == 0);
  CHECK(std::strcmp(SpeedLabel(SpeedTier::kDouble), "2x") == 0);

  SessionState st;
  const SceneSnapshot fight = OfflineFight();
  CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard));

  st.StepSpeed(-1);
  CHECK(st.speed() == SpeedTier::kHalf);
  FrameActions a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.write_time_scale && Near(a.time_scale, 0.50f));
  CHECK(!a.double_step);

  st.StepSpeed(-1);
  CHECK(st.speed() == SpeedTier::kQuarter);
  a = st.StepFrame(fight, true, 0, 0.50f);
  CHECK(a.write_time_scale && Near(a.time_scale, 0.25f));
  CHECK(!a.double_step);

  // Clamps at minimum.
  st.StepSpeed(-1);
  CHECK(st.speed() == SpeedTier::kQuarter);

  // Jump up to 2x.
  st.StepSpeed(+1);
  st.StepSpeed(+1);
  st.StepSpeed(+1);
  CHECK(st.speed() == SpeedTier::kDouble);
  a = st.StepFrame(fight, true, 0, 0.25f);
  CHECK(a.write_time_scale && Near(a.time_scale, 1.0f));
  CHECK(a.double_step);

  // Clamps at maximum.
  st.StepSpeed(+1);
  CHECK(st.speed() == SpeedTier::kDouble);

  // Double step is suppressed while paused.
  st.TogglePause();
  a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.write_pause && a.pause_value == 1);
  CHECK(!a.double_step);
}

void TestRoundResetReassertsSlowMo() {
  SessionState st;
  const SceneSnapshot fight = OfflineFight();
  CHECK(st.TryEnter(fight, true, 0, InputDevice::kController));
  st.StepSpeed(-1);  // 0.50x

  // First frame sets 0.50x.
  FrameActions a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.write_time_scale && Near(a.time_scale, 0.50f));

  // Steady state at 0.50x needs no redundant write.
  a = st.StepFrame(fight, true, 0, 0.50f);
  CHECK(!a.write_time_scale);

  // Round transition resets guest 0x830B8CBC back to 1.0f -> must re-assert 0.50x!
  a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.active);
  CHECK(a.write_time_scale && Near(a.time_scale, 0.50f));
}

void TestSceneExitAndOnlineForceRestore() {
  // 1. Scene exit to menu (scene_state = 3) forces full restore.
  {
    SessionState st;
    const SceneSnapshot fight = OfflineFight();
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kController));
    st.TogglePause();
    st.StepSpeed(-2);  // 0.25x
    st.ToggleGameHud();
    FrameActions a = st.StepFrame(fight, true, 0, 1.0f);
    CHECK(a.active && a.hide_game_hud);

    SceneSnapshot menu = fight;
    menu.scene_state = 3;
    a = st.StepFrame(menu, true, 1, 0.25f);
    CHECK(!a.active);
    CHECK(a.exited_now);
    CHECK(a.write_pause && a.pause_value == 0);
    CHECK(a.write_time_scale && Near(a.time_scale, 1.0f));
    CHECK(!a.hide_game_hud);
    CHECK(!a.double_step);
    CHECK(!a.freeze_timers);
    CHECK(!st.active());
  }

  // 2. Online lock forces full restore.
  {
    SessionState st;
    const SceneSnapshot fight = OfflineFight();
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kController));
    st.TogglePause();
    st.StepSpeed(-1);  // 0.50x
    st.ToggleGameHud();
    (void)st.StepFrame(fight, true, 0, 1.0f);

    SceneSnapshot online = fight;
    online.np_active = true;
    const FrameActions a = st.StepFrame(online, true, 1, 0.50f);
    CHECK(!a.active && a.exited_now);
    CHECK(a.write_pause && a.pause_value == 0);
    CHECK(a.write_time_scale && Near(a.time_scale, 1.0f));
    CHECK(!a.hide_game_hud);
    CHECK(!a.freeze_timers);
  }
}

void TestMenuSuspendPreservesShotAndDisableRestores() {
  SessionState st;
  const SceneSnapshot fight = OfflineFight();
  CHECK(st.TryEnter(fight, true, 0, InputDevice::kController));
  st.TogglePause();
  st.StepSpeed(-1);  // 0.50x
  st.ToggleGameHud();
  (void)st.StepFrame(fight, true, 0, 1.0f);

  // Opening Esc menu preserves paused/slow-mo/2D-HUD state behind the menu.
  st.SetMenuSuspended(true);
  CHECK(st.menu_suspended());
  FrameActions a = st.StepFrame(fight, true, 1, 0.50f);
  CHECK(a.active);
  CHECK(!a.exited_now);
  CHECK(a.hide_game_hud);
  CHECK(a.freeze_timers);

  // Unchecking "Enable Free Camera" while Esc is open immediately exits & restores.
  a = st.StepFrame(fight, /*feature_enabled=*/false, 1, 0.50f);
  CHECK(!a.active);
  CHECK(a.exited_now);
  CHECK(a.write_pause && a.pause_value == 0);
  CHECK(a.write_time_scale && Near(a.time_scale, 1.0f));
  CHECK(!a.hide_game_hud);
  CHECK(!a.freeze_timers);
}

void TestPausedStepAt2xDoesNotDoubleStep() {
  SessionState st;
  const SceneSnapshot fight = OfflineFight();
  CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard));
  st.StepSpeed(+1);  // 2x
  CHECK(st.speed() == SpeedTier::kDouble);
  st.TogglePause();
  FrameActions a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.write_pause && a.pause_value == 1);
  CHECK(!a.double_step);

  // Stepping +1 frame while paused at 2x must run exactly 1 tick (double_step == false).
  st.RequestStepFrame();
  a = st.StepFrame(fight, true, 1, 1.0f);
  CHECK(a.write_pause && a.pause_value == 0);
  CHECK(!a.double_step);

  // Next tick re-pauses without double_step.
  a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.write_pause && a.pause_value == 1);
  CHECK(!a.double_step);

  // Resuming at 2x re-enables double_step.
  st.TogglePause();
  a = st.StepFrame(fight, true, 1, 1.0f);
  CHECK(a.write_pause && a.pause_value == 0);
  CHECK(a.double_step);
}

void TestPauseOnEnter() {
  SessionState st;
  const SceneSnapshot fight = OfflineFight();

  // Entering with pause_on_enter = true starts paused and freezes immediately on the first frame.
  CHECK(st.TryEnter(fight, /*feature_enabled=*/true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
  CHECK(st.active());
  CHECK(st.paused());
  FrameActions a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.active);
  CHECK(a.write_pause && a.pause_value == 1);
  CHECK(a.freeze_timers);

  // Subsequent frame while paused does not redundantly rewrite pause=1.
  a = st.StepFrame(fight, true, 1, 1.0f);
  CHECK(a.active);
  CHECK(!a.write_pause);
  CHECK(a.freeze_timers);

  // Single-frame step works immediately from the auto-paused entry state.
  st.RequestStepFrame();
  a = st.StepFrame(fight, true, 1, 1.0f);
  CHECK(a.active);
  CHECK(a.write_pause && a.pause_value == 0);
  CHECK(!a.freeze_timers);
  a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.active);
  CHECK(a.write_pause && a.pause_value == 1);
  CHECK(a.freeze_timers);

  // Exiting while auto-paused cleanly unpauses the match.
  st.RequestExit();
  a = st.StepFrame(fight, true, 1, 1.0f);
  CHECK(!a.active);
  CHECK(a.exited_now);
  CHECK(a.write_pause && a.pause_value == 0);
  CHECK(!a.freeze_timers);

  // Re-entering with pause_on_enter = false starts live (unpaused).
  CHECK(st.TryEnter(fight, /*feature_enabled=*/true, 0, InputDevice::kController, /*pause_on_enter=*/false));
  CHECK(st.active());
  CHECK(!st.paused());
  a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.active);
  CHECK(!a.write_pause);
  CHECK(!a.freeze_timers);
}

void TestGuestOwnedPausePreserved() {
  const SceneSnapshot fight = OfflineFight();

  // 1. Entering live when the game already owns pause=1 (e.g., native pause menu or cutscene script)
  // must NOT clobber 0x82FCCC3F to 0 during Free Cam or on exit.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/false));
    FrameActions a = st.StepFrame(fight, true, /*guest_pause_now=*/1, 1.0f);
    CHECK(a.active);
    CHECK(!a.write_pause);
    CHECK(!a.freeze_timers);
    CHECK(!a.audio_paused);

    st.RequestExit();
    a = st.StepFrame(fight, true, /*guest_pause_now=*/1, 1.0f);
    CHECK(!a.active && a.exited_now);
    CHECK(!a.write_pause);
  }

  // 2. Pausing and unpausing when the game already owned pause=1 preserves 1 (does not clear it to 0).
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    FrameActions a = st.StepFrame(fight, true, /*guest_pause_now=*/1, 1.0f);
    CHECK(a.active && a.freeze_timers && a.audio_paused);
    CHECK(!a.write_pause);

    st.TogglePause();
    a = st.StepFrame(fight, true, /*guest_pause_now=*/1, 1.0f);
    CHECK(a.active && !a.freeze_timers && !a.audio_paused);
    CHECK(!a.write_pause);
  }

  // 3. Guest owns pause=1 on Free Cam pause, then clears it to 0 while Free Cam is still paused:
  //    Free Cam re-asserts 1 while paused, and restores 0 (never stale 1) on unpause or exit.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    FrameActions a = st.StepFrame(fight, true, /*guest_pause_now=*/1, 1.0f);
    CHECK(!a.write_pause);

    // Guest clears its own pause to 0 while Free Cam remains paused.
    a = st.StepFrame(fight, true, /*guest_pause_now=*/0, 1.0f);
    CHECK(a.write_pause && a.pause_value == 1);

    // Unpausing restores 0 instead of stale 1.
    st.TogglePause();
    a = st.StepFrame(fight, true, /*guest_pause_now=*/1, 1.0f);
    CHECK(a.write_pause && a.pause_value == 0);
  }

  // 4. Guest owns pause=1 on Free Cam pause, then clears it to 0 on the exact exit/unpause frame:
  //    Free Cam must NOT write stale 1 back over the guest's 0.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    FrameActions a = st.StepFrame(fight, true, /*guest_pause_now=*/1, 1.0f);
    CHECK(!a.write_pause);

    st.RequestExit();
    a = st.StepFrame(fight, true, /*guest_pause_now=*/0, 1.0f);
    CHECK(!a.active && a.exited_now);
    CHECK(!a.write_pause);
  }
}

void TestAudioPausedAndStepFrameActions() {
  SessionState st;
  const SceneSnapshot fight = OfflineFight();
  CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));

  FrameActions a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.active && a.freeze_timers && a.audio_paused && !a.step_frame_now);

  // +1 frame step keeps audio_paused=true (no clicks/pops) while unfreezing timers for 1 tick.
  st.RequestStepFrame();
  a = st.StepFrame(fight, true, 1, 1.0f);
  CHECK(a.active && !a.freeze_timers && a.audio_paused && a.step_frame_now);
  CHECK(a.write_pause && a.pause_value == 0);

  // Next tick re-freezes timers, clears step_frame_now, keeps audio_paused=true.
  a = st.StepFrame(fight, true, 0, 1.0f);
  CHECK(a.active && a.freeze_timers && a.audio_paused && !a.step_frame_now);

  // Exit clears audio_paused.
  st.RequestExit();
  a = st.StepFrame(fight, true, 1, 1.0f);
  CHECK(!a.active && a.exited_now && !a.audio_paused && !a.step_frame_now);
}

void TestTransientFiberHold() {
  // Fight scene holds DOA4's native pause list {2, 3, 5, 6, 7, 8, 9, 10} = 0x07EC.
  const uint32_t fight_mask = PauseHoldSlotMask(4);
  CHECK(fight_mask == 0x07ECu);
  // Attract/demo scene (state 1) additionally holds slot 1 (flow_StepStateMachine) = 0x07EE.
  const uint32_t demo_mask = PauseHoldSlotMask(1);
  CHECK(demo_mask == 0x07EEu);
  // Camera (11), main session (0), and pad (16) are never held.
  CHECK((demo_mask & (1u << 0)) == 0u);
  CHECK((demo_mask & (1u << 11)) == 0u);
  CHECK((demo_mask & (1u << 16)) == 0u);

  uint32_t flags[kFiberTaskSlotCount]{};
  uint8_t pre_hold_prio[kFiberTaskSlotCount]{};
  uint8_t post_hold_prio[kFiberTaskSlotCount]{};
  for (size_t i = 0; i < kFiberTaskSlotCount; ++i) {
    pre_hold_prio[i] = kFiberHoldPrioNone;
    post_hold_prio[i] = kFiberHoldPrioNone;
  }

  // Active unheld slots: 0, 2, 3, 8, 11. Slot 5 inactive (0). Slot 9 already held by guest (1|2).
  // Slot 8 has a stale non-0xFF hold priority left over from before it became active.
  flags[0] = kFiberFlagActive;
  flags[2] = kFiberFlagActive;
  flags[3] = kFiberFlagActive;
  flags[5] = 0u;
  flags[8] = kFiberFlagActive;
  flags[9] = kFiberFlagActive | kFiberFlagHeld;
  flags[11] = kFiberFlagActive;
  pre_hold_prio[8] = 3u;
  post_hold_prio[8] = 3u;

  const uint32_t held = ApplyTransientFiberHold(flags, fight_mask);
  CHECK(held == ((1u << 2) | (1u << 3) | (1u << 8)));
  CHECK(flags[0] == kFiberFlagActive);
  CHECK(flags[2] == (kFiberFlagActive | kFiberFlagHeld));
  CHECK(flags[3] == (kFiberFlagActive | kFiberFlagHeld));
  CHECK(flags[5] == 0u);
  CHECK(flags[8] == (kFiberFlagActive | kFiberFlagHeld));
  CHECK(flags[9] == (kFiberFlagActive | kFiberFlagHeld));
  CHECK(flags[11] == kFiberFlagActive);

  // Simulate Slot 0 legitimately holding Slot 2 during the pass (0xFF -> 1).
  // Slot 8's priority stayed unchanged at stale 3, so its transient hold must still be cleared.
  post_hold_prio[2] = 1u;
  RestoreTransientFiberHold(flags, pre_hold_prio, post_hold_prio, held);
  CHECK(flags[2] == (kFiberFlagActive | kFiberFlagHeld));  // new guest hold preserved!
  CHECK(flags[3] == kFiberFlagActive);                      // transient hold cleared
  CHECK(flags[8] == kFiberFlagActive);                      // stale pre-pass prio cleared!
  CHECK(flags[9] == (kFiberFlagActive | kFiberFlagHeld));  // pre-existing guest hold preserved!
  CHECK(flags[11] == kFiberFlagActive);
}

void TestStreamClockCompensator() {
  StreamClockCompensator comp;
  CHECK(!comp.paused());
  // Unpaused passthrough.
  CHECK(comp.AdjustElapsed(0, 1000u, 500u, 1500u) == 500u);

  // Pause at t=1500, step 1 frame (frame_ticks=100) at t=2500, then unpause at t=3500.
  comp.OnPauseBegin(1500u);
  CHECK(comp.paused());
  comp.OnStepOneFrame(100u);
  // At t=2500, raw elapsed = 2500 - 1000 = 1500; paused subtraction = 2500 - 1600 = 900 -> 600.
  CHECK(comp.AdjustElapsed(0, 1000u, 1500u, 2500u) == 600u);

  const uint64_t starts[kBgmSourceSlotCount] = {1000u, 0u, 0u};
  const bool active[kBgmSourceSlotCount] = {true, false, false};
  comp.OnPauseEnd(3500u, starts, active);
  CHECK(!comp.paused());
  // At t=3500, raw elapsed = 2500; accumulated = 3500 - 1600 = 1900 -> 600.
  CHECK(comp.AdjustElapsed(0, 1000u, 2500u, 3500u) == 600u);

  // Second pause at t=4000..5000 accumulates +1000 -> total 2900.
  comp.OnPauseBegin(4000u);
  comp.OnPauseEnd(5000u, starts, active);
  CHECK(comp.AdjustElapsed(0, 1000u, 4500u, 5500u) == 1600u);

  // New stream with a different start_time resets offset for that slot cleanly.
  CHECK(comp.AdjustElapsed(0, 6000u, 200u, 6200u) == 200u);

  // Underflow clamps cleanly at 0.
  comp.OnPauseBegin(6200u);
  comp.OnPauseEnd(8200u, starts, active);  // slot 0 has start_time 1000 in starts
  CHECK(comp.AdjustElapsed(0, 1000u, 500u, 8500u) == 0u);

  // Reset clears all accumulated offsets.
  comp.Reset();
  CHECK(!comp.paused());
  CHECK(comp.AdjustElapsed(0, 1000u, 500u, 8500u) == 500u);
}

void TestSuppressPausedFxSpawn() {
  // Unpaused frame (normal playback or single-frame step tick): allow spawning.
  CHECK(!ShouldSuppressPausedFxSpawn(/*freeze_timers=*/false, /*stage_pause_byte=*/0u));

  // Paused in Free Cam (either freeze_timers or stage pause byte 0x83101F3B set): suppress.
  CHECK(ShouldSuppressPausedFxSpawn(/*freeze_timers=*/true, /*stage_pause_byte=*/1u));
  CHECK(ShouldSuppressPausedFxSpawn(/*freeze_timers=*/true, /*stage_pause_byte=*/0u));
  CHECK(ShouldSuppressPausedFxSpawn(/*freeze_timers=*/false, /*stage_pause_byte=*/1u));

  // Verify frame-stepping cadence in a cutscene: stepping onto frame 2211 allows a single spawn,
  // and subsequent paused frames on frame 2211 suppress re-spawning.
  SessionState st;
  SceneSnapshot cutscene{};
  cutscene.scene_state = 0;
  cutscene.replay_flag = 1;
  cutscene.any_view_active = true;
  CHECK(st.TryEnter(cutscene, /*feature_enabled=*/true, 0, InputDevice::kController, /*pause_on_enter=*/true));

  FrameActions a = st.StepFrame(cutscene, true, 0u, 1.0f);
  CHECK(a.freeze_timers);
  CHECK(ShouldSuppressPausedFxSpawn(a.freeze_timers, a.pause_value));

  st.RequestStepFrame();
  a = st.StepFrame(cutscene, true, 1u, 1.0f);
  CHECK(!a.freeze_timers);
  CHECK(a.step_frame_now);
  CHECK(a.write_pause && a.pause_value == 0u);
  CHECK(!ShouldSuppressPausedFxSpawn(a.freeze_timers, a.pause_value));

  a = st.StepFrame(cutscene, true, 0u, 1.0f);
  CHECK(a.freeze_timers);
  CHECK(!a.step_frame_now);
  CHECK(ShouldSuppressPausedFxSpawn(a.freeze_timers, a.pause_value));
}

void TestPauseDefersSettleFrameWhenFighterMoved() {
  const SceneSnapshot fight = OfflineFight();

  // 1. Entering with pause_on_enter=true right after a fighter teleport/reset (movedFlag=1)
  //    defers pause by 1 settle frame so DOA4 clears movedFlag and syncs both physics buffers.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kController, /*pause_on_enter=*/true));
    FrameActions a = st.StepFrame(fight, true, /*guest_pause_now=*/0u, 1.0f, /*fighter_moved_now=*/true);
    CHECK(a.active);
    CHECK(!a.write_pause);
    CHECK(!a.freeze_timers);
    CHECK(!a.audio_paused);
    CHECK(!a.double_step);

    // Next frame: movedFlag cleared by guest on the settle frame -> Free Cam pauses cleanly.
    a = st.StepFrame(fight, true, /*guest_pause_now=*/0u, 1.0f, /*fighter_moved_now=*/false);
    CHECK(a.active);
    CHECK(a.write_pause && a.pause_value == 1u);
    CHECK(a.freeze_timers);
    CHECK(a.audio_paused);
    CHECK(!a.step_frame_now);
  }

  // 2. Single-frame step onto a teleport/reset (movedFlag=1 on the frame after step) runs 1
  //    settle frame without unpausing audio (keeping step_frame_now=true for stream clock).
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    FrameActions a = st.StepFrame(fight, true, 0u, 1.0f, false);
    CHECK(a.write_pause && a.pause_value == 1u);

    st.RequestStepFrame();
    a = st.StepFrame(fight, true, 1u, 1.0f, false);
    CHECK(a.write_pause && a.pause_value == 0u);
    CHECK(!a.freeze_timers && a.audio_paused && a.step_frame_now);

    // Stepped frame triggered a fighter teleport -> movedFlag is 1 at next frame head.
    a = st.StepFrame(fight, true, 0u, 1.0f, /*fighter_moved_now=*/true);
    CHECK(a.active);
    CHECK(!a.write_pause);
    CHECK(!a.freeze_timers);
    CHECK(a.audio_paused);
    CHECK(a.step_frame_now);

    // Next frame: movedFlag cleared -> re-freeze cleanly.
    a = st.StepFrame(fight, true, 0u, 1.0f, /*fighter_moved_now=*/false);
    CHECK(a.active);
    CHECK(a.write_pause && a.pause_value == 1u);
    CHECK(a.freeze_timers);
    CHECK(a.audio_paused);
    CHECK(!a.step_frame_now);
  }

  // 3. Already paused with Free Cam owning pause (saved_guest_pause=0) and movedFlag becomes 1:
  //    briefly clears pause to 0 for 1 settle frame, then re-pauses when movedFlag clears.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    (void)st.StepFrame(fight, true, 0u, 1.0f, false);

    FrameActions a = st.StepFrame(fight, true, 1u, 1.0f, /*fighter_moved_now=*/true);
    CHECK(a.active);
    CHECK(a.write_pause && a.pause_value == 0u);
    CHECK(!a.freeze_timers);
    CHECK(a.audio_paused);
    CHECK(a.step_frame_now);

    a = st.StepFrame(fight, true, 0u, 1.0f, /*fighter_moved_now=*/false);
    CHECK(a.write_pause && a.pause_value == 1u);
    CHECK(a.freeze_timers);
    CHECK(!a.step_frame_now);
  }

  // 4. Guest-owned pause (native pause menu already holding 0x82FCCC3F=1) is NEVER cleared by settle.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    FrameActions a = st.StepFrame(fight, true, /*guest_pause_now=*/1u, 1.0f, /*fighter_moved_now=*/true);
    CHECK(a.active);
    CHECK(!a.write_pause);
    CHECK(a.freeze_timers);
    CHECK(a.audio_paused);
  }

  // 5. Persistent movedFlag is bounded by kMaxPauseSettleFrames so pause can never starve.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    for (uint32_t i = 0; i < kMaxPauseSettleFrames; ++i) {
      FrameActions a = st.StepFrame(fight, true, 0u, 1.0f, /*fighter_moved_now=*/true);
      CHECK(!a.write_pause && !a.freeze_timers);
    }
    FrameActions a = st.StepFrame(fight, true, 0u, 1.0f, /*fighter_moved_now=*/true);
    CHECK(a.write_pause && a.pause_value == 1u);
    CHECK(a.freeze_timers);
  }

  // 6. At 2x speed, a pause settle frame never double-steps.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/false));
    st.StepSpeed(+1);  // 2x
    st.TogglePause();
    FrameActions a = st.StepFrame(fight, true, 0u, 1.0f, /*fighter_moved_now=*/true);
    CHECK(!a.write_pause && !a.freeze_timers && !a.double_step);
  }
}

void TestPadToggleChordFilter() {
  constexpr uint16_t kA = 0x1000u;

  // 1. Simultaneous L3+R3 triggers immediately, zeroes pad, and ignores duplicate same-frame reads.
  {
    PadToggleChordFilter f;
    PadChordFilterResult r = f.Filter(0, kPadL3R3Mask | kA, 10, /*eligible=*/true, /*toggle_armed=*/true);
    CHECK(r.trigger_toggle);
    CHECK(r.zero_pad);
    CHECK(r.buttons == 0u);

    // Same-frame duplicate poll returns consistent zero_pad without re-triggering.
    r = f.Filter(0, kPadL3R3Mask | kA, 10, true, false);
    CHECK(!r.trigger_toggle);
    CHECK(r.zero_pad);
    CHECK(r.buttons == 0u);

    // Releasing L3 while R3 still held keeps swallowing R3 until both sticks are released.
    r = f.Filter(0, kPadButtonR3 | kA, 11, true, true);
    CHECK(!r.trigger_toggle);
    CHECK(!r.zero_pad);
    CHECK(r.buttons == kA);

    // Both released returns to clean idle.
    r = f.Filter(0, kA, 12, true, true);
    CHECK(!r.trigger_toggle);
    CHECK(r.buttons == kA);
  }

  // 2. Staggered R3 first, L3 3 frames later (within grace window): R3 never leaks to DOA4.
  {
    PadToggleChordFilter f;
    for (uint32_t frame = 20; frame < 23; ++frame) {
      PadChordFilterResult r = f.Filter(0, kPadButtonR3 | kA, frame, true, true);
      CHECK(!r.trigger_toggle);
      CHECK(!r.zero_pad);
      CHECK(r.buttons == kA);  // R3 withheld, other buttons pass through untouched
    }
    PadChordFilterResult r = f.Filter(0, kPadL3R3Mask | kA, 23, true, true);
    CHECK(r.trigger_toggle);
    CHECK(r.zero_pad);
    CHECK(r.buttons == 0u);
  }

  // 3. Staggered L3 first, R3 right on the grace-window boundary frame (+kL3R3ChordGraceFrames).
  {
    PadToggleChordFilter f;
    for (uint32_t i = 0; i < kL3R3ChordGraceFrames; ++i) {
      PadChordFilterResult r = f.Filter(0, kPadButtonL3, 30 + i, true, true);
      CHECK(!r.trigger_toggle && !r.zero_pad && r.buttons == 0u);
    }
    PadChordFilterResult r = f.Filter(0, kPadL3R3Mask, 30 + kL3R3ChordGraceFrames, true, true);
    CHECK(r.trigger_toggle && r.zero_pad && r.buttons == 0u);
  }

  // 4. Quick solo R3 tap (2 frames down then released) flushes a 1-frame R3 press on release.
  {
    PadToggleChordFilter f;
    PadChordFilterResult r = f.Filter(0, kPadButtonR3, 40, true, true);
    CHECK(!r.trigger_toggle && r.buttons == 0u);
    r = f.Filter(0, kPadButtonR3, 41, true, true);
    CHECK(!r.trigger_toggle && r.buttons == 0u);
    r = f.Filter(0, 0u, 42, true, true);
    CHECK(!r.trigger_toggle && !r.zero_pad && r.buttons == kPadButtonR3);
    r = f.Filter(0, 0u, 43, true, true);
    CHECK(!r.trigger_toggle && r.buttons == 0u);
  }

  // 5. Long solo R3 hold passes R3 through after grace window; adding L3 later still triggers chord.
  {
    PadToggleChordFilter f;
    for (uint32_t i = 0; i < kL3R3ChordGraceFrames; ++i) {
      PadChordFilterResult r = f.Filter(0, kPadButtonR3, 50 + i, true, true);
      CHECK(!r.trigger_toggle && r.buttons == 0u);
    }
    PadChordFilterResult r = f.Filter(0, kPadButtonR3, 50 + kL3R3ChordGraceFrames, true, true);
    CHECK(!r.trigger_toggle && !r.zero_pad && r.buttons == kPadButtonR3);
    r = f.Filter(0, kPadButtonR3, 51 + kL3R3ChordGraceFrames, true, true);
    CHECK(!r.trigger_toggle && r.buttons == kPadButtonR3);
    r = f.Filter(0, kPadL3R3Mask, 52 + kL3R3ChordGraceFrames, true, true);
    CHECK(r.trigger_toggle && r.zero_pad && r.buttons == 0u);
  }

  // 6. ClearSlot while R3 is pending (e.g. Free Cam entered via PadTick/keyboard) never flushes R3.
  {
    PadToggleChordFilter f;
    PadChordFilterResult r = f.Filter(0, kPadButtonR3, 60, true, true);
    CHECK(r.buttons == 0u);
    f.ClearSlot(0);
    r = f.Filter(0, 0u, 61, true, true);
    CHECK(!r.trigger_toggle && r.buttons == 0u);
  }

  // 7. Ineligible state (menu/online/disabled) passes everything through and clears pending without flushing.
  {
    PadToggleChordFilter f;
    PadChordFilterResult r = f.Filter(0, kPadButtonR3, 70, true, true);
    CHECK(r.buttons == 0u);
    r = f.Filter(0, 0u, 71, /*eligible=*/false, true);
    CHECK(!r.trigger_toggle && r.buttons == 0u);
    r = f.Filter(0, kPadL3R3Mask, 72, /*eligible=*/false, true);
    CHECK(!r.trigger_toggle && !r.zero_pad && r.buttons == kPadL3R3Mask);
  }

  // 8. Disarmed toggle does not trigger and strips chord bits while held.
  {
    PadToggleChordFilter f;
    PadChordFilterResult r = f.Filter(0, kPadL3R3Mask | kA, 80, true, /*toggle_armed=*/false);
    CHECK(!r.trigger_toggle && !r.zero_pad && r.buttons == kA);
  }

  // 9. Pad slots are tracked independently; quick R3 release + L3 press on same frame handles both.
  {
    PadToggleChordFilter f;
    PadChordFilterResult r0 = f.Filter(0, kPadButtonR3, 90, true, true);
    PadChordFilterResult r1 = f.Filter(1, kPadButtonL3, 90, true, true);
    CHECK(!r0.trigger_toggle && r0.buttons == 0u);
    CHECK(!r1.trigger_toggle && r1.buttons == 0u);

    // Slot 0 releases R3 and presses L3 on frame 91: R3 flushes, L3 enters grace window.
    r0 = f.Filter(0, kPadButtonL3, 91, true, true);
    CHECK(!r0.trigger_toggle && r0.buttons == kPadButtonR3);
    r0 = f.Filter(0, 0u, 92, true, true);
    CHECK(!r0.trigger_toggle && r0.buttons == kPadButtonL3);
  }
}

void TestPinAndPlayStateTransitions() {
  const SceneSnapshot fight = OfflineFight();

  // 1. Flying (paused + 0.50x + clean HUD) -> RequestPinAndPlay -> Pinned (unpaused, 1x, HUD preserved)
  //    -> steady Pinned (ignores native pause/KO slow-mo) -> re-enter Flying -> normal Exit -> Off.
  {
    SessionState st;
    CHECK(st.mode() == SessionMode::kOff);
    CHECK(!st.pinned());
    CHECK(!st.camera_override());
    // RequestPinAndPlay while Off is a no-op.
    st.RequestPinAndPlay();
    CHECK(st.mode() == SessionMode::kOff);

    CHECK(st.TryEnter(fight, true, 1, InputDevice::kController, /*pause_on_enter=*/true));
    CHECK(st.mode() == SessionMode::kFlying);
    CHECK(st.active() && !st.pinned() && st.camera_override());
    st.StepSpeed(-1);  // 0.50x
    st.ToggleGameHud();

    FrameActions a = st.StepFrame(fight, true, /*guest_pause_now=*/0u, /*guest_time_scale_now=*/1.0f);
    CHECK(a.active && a.camera_override && !a.pinned && !a.pinned_now);
    CHECK(a.write_pause && a.pause_value == 1u);
    CHECK(a.write_time_scale && Near(a.time_scale, 0.50f));
    CHECK(a.freeze_timers && a.audio_paused && a.hide_game_hud);

    // Pin camera and resume fighting: unpauses, resets speed to 1x, preserves game_hud_hidden.
    st.RequestPinAndPlay();
    a = st.StepFrame(fight, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.50f);
    CHECK(!a.active);
    CHECK(a.camera_override);
    CHECK(a.pinned);
    CHECK(a.pinned_now);
    CHECK(!a.exited_now);
    CHECK(!a.exited_from_pinned);
    CHECK(a.write_pause && a.pause_value == 0u);
    CHECK(a.write_time_scale && Near(a.time_scale, 1.0f));
    CHECK(!a.freeze_timers && !a.audio_paused && !a.step_frame_now && !a.double_step);
    CHECK(a.hide_game_hud);
    CHECK(!st.active() && st.pinned() && st.camera_override() && st.mode() == SessionMode::kPinned);
    CHECK(!st.paused() && st.speed() == SpeedTier::kNormal && st.game_hud_hidden());

    // RequestPinAndPlay while already Pinned is a no-op.
    st.RequestPinAndPlay();

    // Steady-state Pinned tick writes neither pause nor time_scale and keeps camera_override + hide_game_hud.
    a = st.StepFrame(fight, true, 0u, 1.0f);
    CHECK(!a.active && a.camera_override && a.pinned && !a.pinned_now && !a.exited_now);
    CHECK(!a.write_pause && !a.write_time_scale && !a.freeze_timers && !a.audio_paused && !a.double_step);
    CHECK(a.hide_game_hud);

    // Native pause menu and KO slow-motion during Pinned are left completely untouched.
    a = st.StepFrame(fight, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.25f);
    CHECK(!a.active && a.camera_override && a.pinned && !a.pinned_now && !a.exited_now);
    CHECK(!a.write_pause && !a.write_time_scale && !a.freeze_timers && !a.audio_paused);

    // Re-entering Free Camera from Pinned preserves game_hud_hidden_, shows Controls HUD, resets speed to 1x.
    CHECK(st.TryEnter(fight, true, 2, InputDevice::kKeyboard, /*pause_on_enter=*/false));
    CHECK(st.active() && !st.pinned() && st.camera_override() && st.mode() == SessionMode::kFlying);
    CHECK(st.game_hud_hidden());
    CHECK(st.hud_visible());
    CHECK(st.speed() == SpeedTier::kNormal);
    CHECK(st.pad_slot() == 2);
    CHECK(st.last_device() == InputDevice::kKeyboard);

    a = st.StepFrame(fight, true, 0u, 1.0f);
    CHECK(a.active && a.camera_override && !a.pinned && a.hide_game_hud);

    // Normal Exit from Flying clears everything back to Off (exited_from_pinned = false).
    st.RequestExit();
    a = st.StepFrame(fight, true, 0u, 1.0f);
    CHECK(!a.active && !a.camera_override && !a.pinned && !a.pinned_now);
    CHECK(a.exited_now && !a.exited_from_pinned);
    CHECK(!a.hide_game_hud);
    CHECK(st.mode() == SessionMode::kOff && !st.game_hud_hidden());
  }

  // 2. Guest-owned pause (native pause menu already holding 0x82FCCC3F=1) is NOT clobbered on Pin.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kController, /*pause_on_enter=*/true));
    FrameActions a = st.StepFrame(fight, true, /*guest_pause_now=*/1u, 1.0f);
    CHECK(a.active && a.freeze_timers && a.audio_paused && !a.write_pause);

    st.RequestPinAndPlay();
    a = st.StepFrame(fight, true, /*guest_pause_now=*/1u, 1.0f);
    CHECK(!a.active && a.camera_override && a.pinned && a.pinned_now);
    CHECK(!a.write_pause);
    CHECK(!a.freeze_timers && !a.audio_paused);
  }

  // 3. 2x speed while Flying is reset to 1x (double_step=false) on Pin.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/false));
    st.StepSpeed(+1);  // 2x
    FrameActions a = st.StepFrame(fight, true, 0u, 1.0f);
    CHECK(a.active && a.double_step);

    st.RequestPinAndPlay();
    a = st.StepFrame(fight, true, 0u, 1.0f);
    CHECK(!a.active && a.camera_override && a.pinned && a.pinned_now);
    CHECK(!a.double_step);
    CHECK(st.speed() == SpeedTier::kNormal);
  }

  // 4. RequestPinAndPlay followed by RequestExit before StepFrame honors Exit over Pin.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    (void)st.StepFrame(fight, true, 0u, 1.0f);

    st.RequestPinAndPlay();
    st.RequestExit();
    FrameActions a = st.StepFrame(fight, true, 1u, 1.0f);
    CHECK(!a.active && !a.camera_override && !a.pinned && !a.pinned_now);
    CHECK(a.exited_now && !a.exited_from_pinned);
    CHECK(a.write_pause && a.pause_value == 0u);
    CHECK(st.mode() == SessionMode::kOff);
  }
}

void TestPinnedForcedClearAndDiscontinuity() {
  const SceneSnapshot fight = OfflineFight();
  auto EnterAndPin = [&]() {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kController, /*pause_on_enter=*/false));
    st.ToggleGameHud();
    (void)st.StepFrame(fight, true, 0u, 1.0f);
    st.RequestPinAndPlay();
    const FrameActions pinned = st.StepFrame(fight, true, 0u, 1.0f);
    CHECK(pinned.pinned_now && pinned.camera_override && pinned.hide_game_hud);
    return st;
  };

  auto CheckClearedFromPinned = [&](SessionState& st, const FrameActions& a, const SceneSnapshot& next_scene,
                                    bool next_enabled) {
    CHECK(!a.active && !a.camera_override && !a.pinned && !a.pinned_now);
    CHECK(a.exited_now && a.exited_from_pinned);
    CHECK(!a.hide_game_hud && !a.write_pause && !a.write_time_scale);
    CHECK(st.mode() == SessionMode::kOff && !st.pinned() && !st.camera_override() && !st.game_hud_hidden());
    // Subsequent idle tick does not re-emit exited_now / exited_from_pinned.
    const FrameActions idle = st.StepFrame(next_scene, next_enabled, 0u, 1.0f);
    CHECK(!idle.active && !idle.camera_override && !idle.exited_now && !idle.exited_from_pinned);
  };

  // 1. Scene exit to menu (scene_state = 3).
  {
    SessionState st = EnterAndPin();
    SceneSnapshot menu = fight;
    menu.scene_state = 3u;
    CheckClearedFromPinned(st, st.StepFrame(menu, true, 0u, 1.0f), menu, true);
  }

  // 2. Loading / no active camera view (any_view_active = false).
  {
    SessionState st = EnterAndPin();
    SceneSnapshot loading = fight;
    loading.any_view_active = false;
    CheckClearedFromPinned(st, st.StepFrame(loading, true, 0u, 1.0f), loading, true);
  }

  // 3. Online session lock (np_active, session_locked, retail_online).
  {
    SessionState st = EnterAndPin();
    SceneSnapshot online = fight;
    online.np_active = true;
    CheckClearedFromPinned(st, st.StepFrame(online, true, 0u, 1.0f), online, true);
  }
  {
    SessionState st = EnterAndPin();
    SceneSnapshot online = fight;
    online.session_locked = true;
    CheckClearedFromPinned(st, st.StepFrame(online, true, 0u, 1.0f), online, true);
  }
  {
    SessionState st = EnterAndPin();
    SceneSnapshot online = fight;
    online.retail_online = 1u;
    CheckClearedFromPinned(st, st.StepFrame(online, true, 0u, 1.0f), online, true);
  }

  // 4. Disabling Free Camera in Esc menu while Pinned.
  {
    SessionState st = EnterAndPin();
    CheckClearedFromPinned(st, st.StepFrame(fight, /*feature_enabled=*/false, 0u, 1.0f), fight, false);
  }

  // 5. Explicit RequestExit while Pinned (e.g. Shutdown / settings reload).
  {
    SessionState st = EnterAndPin();
    st.RequestExit();
    CheckClearedFromPinned(st, st.StepFrame(fight, true, 0u, 1.0f), fight, true);
  }
}

void TestPadExitReleaseGuard() {
  constexpr uint16_t kBack = 0x0020u;

  // 1. Unarmed slot never zeroes even when buttons/triggers are held.
  {
    PadExitReleaseGuard g;
    CHECK(!g.ShouldZeroPad(0u, kBack, 255u, 255u, 1u));
    CHECK(!g.ShouldZeroPad(4u, kBack, 255u, 255u, 1u));  // out-of-range user safe
  }

  // 2. ArmAll zeroes held slot across frames, caches same-frame duplicate polls, immediately disarms idle slots,
  //    and disarms the held slot once released.
  {
    PadExitReleaseGuard g;
    g.ArmAll();

    // Idle slot 2 disarms immediately with zero latency.
    CHECK(!g.ShouldZeroPad(2u, 0u, 0u, 0u, 10u));
    CHECK(!g.ShouldZeroPad(2u, kBack, 0u, 0u, 11u));

    // Slot 0 holds Back across frames 10..12; duplicate frame-10 poll stays zeroed without double counting.
    CHECK(g.ShouldZeroPad(0u, kBack, 0u, 0u, 10u));
    CHECK(g.ShouldZeroPad(0u, kBack, 0u, 0u, 10u));
    CHECK(g.ShouldZeroPad(0u, kBack, 0u, 0u, 11u));
    CHECK(g.ShouldZeroPad(0u, kBack, 0u, 0u, 12u));

    // Released on frame 13 -> disarms; pressing Back again on frame 14 passes through to DOA4.
    CHECK(!g.ShouldZeroPad(0u, 0u, 0u, 0u, 13u));
    CHECK(!g.ShouldZeroPad(0u, kBack, 0u, 0u, 14u));
  }

  // 3. Analog trigger (> kExitReleaseTriggerThreshold) stays zeroed until released <= threshold.
  {
    PadExitReleaseGuard g;
    g.ArmAll();
    CHECK(g.ShouldZeroPad(1u, 0u, 128u, 0u, 20u));
    CHECK(g.ShouldZeroPad(1u, 0u, 40u, 0u, 21u));
    CHECK(!g.ShouldZeroPad(1u, 0u, kExitReleaseTriggerThreshold, 0u, 22u));
    CHECK(!g.ShouldZeroPad(1u, 0u, 200u, 0u, 23u));
  }

  // 4. Safety cap: continuously held button expires after kExitReleaseMaxFrames distinct frames.
  {
    PadExitReleaseGuard g;
    g.ArmAll();
    for (uint32_t i = 0; i < kExitReleaseMaxFrames; ++i) {
      CHECK(g.ShouldZeroPad(0u, kBack, 0u, 0u, 100u + i));
      // Duplicate same-frame poll must not consume extra budget.
      CHECK(g.ShouldZeroPad(0u, kBack, 0u, 0u, 100u + i));
    }
    CHECK(!g.ShouldZeroPad(0u, kBack, 0u, 0u, 100u + kExitReleaseMaxFrames));
  }

  // 5. ClearSlot and ClearAll disarm immediately.
  {
    PadExitReleaseGuard g;
    g.ArmAll();
    g.ClearSlot(0u);
    CHECK(!g.ShouldZeroPad(0u, kBack, 0u, 0u, 200u));
    CHECK(g.ShouldZeroPad(1u, kBack, 0u, 0u, 200u));
    g.ClearAll();
    CHECK(!g.ShouldZeroPad(1u, kBack, 0u, 0u, 201u));
  }
}

void TestNativeKoSlowMoPreservedOnPinAndExit() {
  const SceneSnapshot fight = OfflineFight();

  // 1. Entering during DOA4's native KO slow-motion (0.25f) without touching Free Cam speed
  //    and pressing Set Camera & Play must NOT overwrite 0x830B8CBC to 1.0f.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/false));
    FrameActions a = st.StepFrame(fight, true, 0u, /*guest_time_scale_now=*/0.25f);
    CHECK(a.active && !a.write_time_scale);

    st.RequestPinAndPlay();
    a = st.StepFrame(fight, true, 0u, /*guest_time_scale_now=*/0.25f);
    CHECK(!a.active && a.camera_override && a.pinned && a.pinned_now);
    CHECK(!a.write_time_scale);
  }

  // 2. Same for normal Exit when Free Cam never modified speed.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/false));
    FrameActions a = st.StepFrame(fight, true, 0u, /*guest_time_scale_now=*/0.25f);
    CHECK(a.active && !a.write_time_scale);

    st.RequestExit();
    a = st.StepFrame(fight, true, 0u, /*guest_time_scale_now=*/0.25f);
    CHECK(!a.active && !a.camera_override && a.exited_now);
    CHECK(!a.write_time_scale);
  }

  // 3. When Free Cam DID modify speed (0.50x), Pin MUST restore 1.0f.
  {
    SessionState st;
    CHECK(st.TryEnter(fight, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/false));
    st.StepSpeed(-1);  // 0.50x
    FrameActions a = st.StepFrame(fight, true, 0u, 1.0f);
    CHECK(a.write_time_scale && Near(a.time_scale, 0.50f));

    st.RequestPinAndPlay();
    a = st.StepFrame(fight, true, 0u, 0.50f);
    CHECK(a.pinned_now && a.write_time_scale && Near(a.time_scale, 1.0f));
  }
}

void TestFreeCamHoldSyncFastHotkeyPin() {
  // 1. Fast F1 -> L within a single 16 ms PadTick: ToggleFreeCam activates (active_now=true),
  //    then OnFrameHead pins (active_now=false) before the next PadTick runs.
  //    PadTick MUST still see exited_flying, release neutral hold, unlock RMB, and hold down mnk keys.
  {
    FreeCamHoldSync sync;
    CHECK(!sync.was_active());

    const FreeCamHoldTransition t_enter = sync.OnHotkeyToggle(/*active_now=*/true);
    CHECK(t_enter.publish_hold);
    CHECK(!t_enter.exited_flying);
    CHECK(!t_enter.hold_keys_down);
    CHECK(!t_enter.release_mouse_lock);
    CHECK(sync.was_active());

    const FreeCamHoldTransition t_tick = sync.OnPadTick(/*active_now=*/false, /*exit_hold_changed=*/false);
    CHECK(t_tick.publish_hold);
    CHECK(t_tick.exited_flying);
    CHECK(t_tick.hold_keys_down);
    CHECK(t_tick.release_mouse_lock);
    CHECK(!sync.was_active());

    // Subsequent idle tick does nothing unless exit_hold_changed.
    const FreeCamHoldTransition t_idle = sync.OnPadTick(/*active_now=*/false, /*exit_hold_changed=*/false);
    CHECK(!t_idle.publish_hold && !t_idle.exited_flying && !t_idle.hold_keys_down && !t_idle.release_mouse_lock);

    const FreeCamHoldTransition t_hold_done = sync.OnPadTick(/*active_now=*/false, /*exit_hold_changed=*/true);
    CHECK(t_hold_done.publish_hold && !t_hold_done.exited_flying && !t_hold_done.hold_keys_down);
  }

  // 2. Pad entry & exit/pin through PadTick.
  {
    FreeCamHoldSync sync;
    const FreeCamHoldTransition t_pad_enter = sync.OnPadTick(/*active_now=*/true, false);
    CHECK(t_pad_enter.publish_hold && !t_pad_enter.exited_flying && !t_pad_enter.hold_keys_down);
    CHECK(sync.was_active());

    const FreeCamHoldTransition t_pad_pin = sync.OnPadTick(/*active_now=*/false, false);
    CHECK(t_pad_pin.publish_hold && t_pad_pin.exited_flying && t_pad_pin.hold_keys_down && t_pad_pin.release_mouse_lock);
    CHECK(!sync.was_active());
  }

  // 3. Hotkey toggle while inactive (e.g. ignored on menu) keeps was_active=false and releases mouse lock safely.
  {
    FreeCamHoldSync sync;
    const FreeCamHoldTransition t_noop = sync.OnHotkeyToggle(/*active_now=*/false);
    CHECK(t_noop.publish_hold && !t_noop.exited_flying && !t_noop.hold_keys_down && t_noop.release_mouse_lock);
    CHECK(!sync.was_active());
  }
}

void TestOnlineSpectatorEligibilityAndLockout() {
  CHECK(SceneFreeCamPolicy(OfflineFight()) == ScenePolicy::kOfflineFull);
  CHECK(SceneAllowsFreeCam(OfflineFight()));

  const SceneSnapshot spec = OnlineSpectator();
  CHECK(SceneFreeCamPolicy(spec) == ScenePolicy::kOnlineSpectator);
  CHECK(SceneAllowsFreeCam(spec));

  // Mutating any single online-spectator requirement must strictly block Free Camera.
  auto CheckBlocked = [](SceneSnapshot s) {
    CHECK(SceneFreeCamPolicy(s) == ScenePolicy::kBlocked);
    CHECK(!SceneAllowsFreeCam(s));
  };

  { SceneSnapshot s = spec; s.scene_state = 2; CheckBlocked(s); }             // 3D lobby PIP TV
  { SceneSnapshot s = spec; s.scene_state = 3; CheckBlocked(s); }             // menus / select
  { SceneSnapshot s = spec; s.fight_state = 2; CheckBlocked(s); }             // active fight round (fighter)
  { SceneSnapshot s = spec; s.spectator_stream_state = 0; CheckBlocked(s); }  // match ended / stream closed
  { SceneSnapshot s = spec; s.leader_state = 0; CheckBlocked(s); }            // non-leader fighter
  { SceneSnapshot s = spec; s.leader_state = 1; CheckBlocked(s); }            // leader fighter
  { SceneSnapshot s = spec; s.rpo_rollback_active = true; CheckBlocked(s); }  // fighter rollback active
  { SceneSnapshot s = spec; s.np_active = true; CheckBlocked(s); }            // PC netplay
  { SceneSnapshot s = spec; s.session_locked = true; CheckBlocked(s); }       // PC netplay session lock
  { SceneSnapshot s = spec; s.any_view_active = false; CheckBlocked(s); }     // loading / no active view
}

void TestOnlineSpectatorTimeControlsBlockedAndPin() {
  const SceneSnapshot spec = OnlineSpectator();

  // 1. Entering with pause_on_enter=true ignores pause online; pause/step/speed are no-ops;
  //    StepFrame never touches pause/time_scale/audio/timers/double_step even under guest stalls/KO slow-mo;
  //    Pinning works cleanly and preserves Game HUD hidden state; match end auto-clears from Pinned.
  {
    SessionState st;
    CHECK(st.TryEnter(spec, true, 0, InputDevice::kController, /*pause_on_enter=*/true));
    CHECK(st.active() && !st.time_controls_allowed());
    CHECK(!st.paused());
    CHECK(st.speed() == SpeedTier::kNormal);

    st.TogglePause();
    st.RequestStepFrame();
    st.StepSpeed(-1);
    st.StepSpeed(+1);
    CHECK(!st.paused());
    CHECK(st.speed() == SpeedTier::kNormal);

    FrameActions a = st.StepFrame(spec, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.25f);
    CHECK(a.active && a.camera_override && !a.pinned);
    CHECK(!a.write_pause && !a.write_time_scale);
    CHECK(!a.freeze_timers && !a.audio_paused && !a.step_frame_now && !a.double_step);

    // Toggle Game HUD and pin camera while spectating online.
    st.ToggleGameHud();
    st.RequestPinAndPlay();
    a = st.StepFrame(spec, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.25f);
    CHECK(!a.active && a.camera_override && a.pinned && a.pinned_now);
    CHECK(a.hide_game_hud);
    CHECK(!a.write_pause && !a.write_time_scale);
    CHECK(!a.freeze_timers && !a.audio_paused && !a.step_frame_now && !a.double_step);

    // Re-enter from Pinned with pause_on_enter=true still ignores pause and preserves game_hud_hidden.
    CHECK(st.TryEnter(spec, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    CHECK(st.active() && !st.paused() && !st.time_controls_allowed() && st.game_hud_hidden());

    // Pin again, then stream closes (match ends) -> forced clear from Pinned without touching pause/scale.
    st.RequestPinAndPlay();
    (void)st.StepFrame(spec, true, 0u, 1.0f);
    SceneSnapshot ended = spec;
    ended.spectator_stream_state = 0u;
    a = st.StepFrame(ended, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.25f);
    CHECK(!a.active && !a.camera_override && !a.pinned);
    CHECK(a.exited_now && a.exited_from_pinned);
    CHECK(!a.hide_game_hud && !a.write_pause && !a.write_time_scale);
    CHECK(st.mode() == SessionMode::kOff);
  }

  // 2. Spectator becomes a fighter (leader_state=0, fight_state=2) while Pinned -> forced clear.
  {
    SessionState st;
    CHECK(st.TryEnter(spec, true, 0, InputDevice::kController, false));
    (void)st.StepFrame(spec, true, 0u, 1.0f);
    st.RequestPinAndPlay();
    (void)st.StepFrame(spec, true, 0u, 1.0f);

    SceneSnapshot fighter = spec;
    fighter.fight_state = 2u;
    fighter.leader_state = 0;
    const FrameActions a = st.StepFrame(fighter, true, 0u, 1.0f);
    CHECK(!a.active && !a.camera_override && a.exited_now && a.exited_from_pinned);
    CHECK(st.mode() == SessionMode::kOff);
  }

  // 3. Direct policy mismatch (kOfflineFull -> kOnlineSpectator without intermediate kBlocked) forces clean exit.
  {
    SessionState st;
    const SceneSnapshot off = OfflineFight();
    CHECK(st.TryEnter(off, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    st.StepSpeed(-1);
    (void)st.StepFrame(off, true, 0u, 1.0f);
    CHECK(st.time_controls_allowed());

    const FrameActions a = st.StepFrame(spec, true, 1u, 0.50f);
    CHECK(!a.active && !a.camera_override && a.exited_now);
    CHECK(a.write_pause && a.pause_value == 0u);
    CHECK(a.write_time_scale && Near(a.time_scale, 1.0f));
    CHECK(st.mode() == SessionMode::kOff);
  }

  // 4. Exiting directly from kFlying in kOnlineSpectator (explicit exit and forced stream close)
  //    never touches pause or time_scale even under guest stall (pause=1) and KO slow-mo (0.25x).
  {
    SessionState st;
    CHECK(st.TryEnter(spec, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    (void)st.StepFrame(spec, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.25f);
    st.RequestExit();
    const FrameActions a = st.StepFrame(spec, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.25f);
    CHECK(!a.active && !a.camera_override && a.exited_now && !a.exited_from_pinned);
    CHECK(!a.write_pause && !a.write_time_scale && !a.freeze_timers && !a.audio_paused && !a.double_step);
    CHECK(st.mode() == SessionMode::kOff);
  }
  {
    SessionState st;
    CHECK(st.TryEnter(spec, true, 0, InputDevice::kController, /*pause_on_enter=*/true));
    (void)st.StepFrame(spec, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.25f);
    SceneSnapshot ended = spec;
    ended.spectator_stream_state = 0u;
    const FrameActions a = st.StepFrame(ended, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.25f);
    CHECK(!a.active && !a.camera_override && a.exited_now && !a.exited_from_pinned);
    CHECK(!a.write_pause && !a.write_time_scale && !a.freeze_timers && !a.audio_paused && !a.double_step);
    CHECK(st.mode() == SessionMode::kOff);
  }

  // 5. Reverse direct policy mismatch (kOnlineSpectator -> kOfflineFull while kFlying) forces clean exit without mutating pause/scale.
  {
    SessionState st;
    CHECK(st.TryEnter(spec, true, 0, InputDevice::kKeyboard, /*pause_on_enter=*/true));
    (void)st.StepFrame(spec, true, 1u, 0.25f);
    const FrameActions a = st.StepFrame(OfflineFight(), true, 1u, 0.25f);
    CHECK(!a.active && !a.camera_override && a.exited_now && !a.exited_from_pinned);
    CHECK(!a.write_pause && !a.write_time_scale && st.mode() == SessionMode::kOff);
  }
}

void TestChatAndMenuSuspendIndependent() {
  SessionState st;
  CHECK(!st.menu_suspended() && !st.chat_suspended() && !st.input_suspended());

  st.SetMenuSuspended(true);
  CHECK(st.menu_suspended() && !st.chat_suspended() && st.input_suspended());

  st.SetChatSuspended(true);
  CHECK(st.menu_suspended() && st.chat_suspended() && st.input_suspended());

  // Closing chat while Esc menu is still open keeps input_suspended true.
  st.SetChatSuspended(false);
  CHECK(st.menu_suspended() && !st.chat_suspended() && st.input_suspended());

  // Closing menu while chat is open keeps input_suspended true.
  st.SetChatSuspended(true);
  st.SetMenuSuspended(false);
  CHECK(!st.menu_suspended() && st.chat_suspended() && st.input_suspended());

  st.SetChatSuspended(false);
  CHECK(!st.menu_suspended() && !st.chat_suspended() && !st.input_suspended());
}

void TestShouldHideGameHudNowRespectsPauseMenu() {
  CHECK(!ShouldHideGameHudNow(false, 0u));
  CHECK(ShouldHideGameHudNow(true, 0u));
  CHECK(!ShouldHideGameHudNow(true, 1u));
  CHECK(!ShouldHideGameHudNow(true, 2u));
}

void TestOnlineLeaderQueryAndHudOverlayGuards() {
  constexpr uint32_t kValidMgr = 0x83001000u;
  CHECK(ShouldQueryOnlineLeaderState(4u, 6u, 1u, 5u, false, false, kValidMgr));
  // Null or out-of-range g_net_OnlineManager pointer must block calling sub_8243C3B0.
  CHECK(!ShouldQueryOnlineLeaderState(4u, 6u, 1u, 5u, false, false, 0u));
  CHECK(!ShouldQueryOnlineLeaderState(4u, 6u, 1u, 5u, false, false, 0x0000FFFFu));
  CHECK(!ShouldQueryOnlineLeaderState(4u, 6u, 1u, 5u, false, false, 0xFFFFF000u));
  CHECK(!ShouldQueryOnlineLeaderState(4u, 6u, 1u, 5u, false, false, 0xFFFFFFFFu));
  // PC netplay or RPO rollback active must skip calling sub_8243C3B0.
  CHECK(!ShouldQueryOnlineLeaderState(4u, 6u, 1u, 5u, true, false, kValidMgr));
  CHECK(!ShouldQueryOnlineLeaderState(4u, 6u, 1u, 5u, false, true, kValidMgr));
  // Non-spectator scene/fight/retail/stream values skip the guest call.
  CHECK(!ShouldQueryOnlineLeaderState(2u, 6u, 1u, 5u, false, false, kValidMgr));
  CHECK(!ShouldQueryOnlineLeaderState(4u, 2u, 1u, 5u, false, false, kValidMgr));
  CHECK(!ShouldQueryOnlineLeaderState(4u, 6u, 0u, 5u, false, false, kValidMgr));
  CHECK(!ShouldQueryOnlineLeaderState(4u, 6u, 1u, 0u, false, false, kValidMgr));

  // Controls HUD overlay hides whenever Esc menu OR online chat typing suspends Free Camera.
  CHECK(ShouldShowFreeCamHudOverlay(true, true, false, false));
  CHECK(!ShouldShowFreeCamHudOverlay(false, true, false, false));
  CHECK(!ShouldShowFreeCamHudOverlay(true, false, false, false));
  CHECK(!ShouldShowFreeCamHudOverlay(true, true, true, false));
  CHECK(!ShouldShowFreeCamHudOverlay(true, true, false, true));
  CHECK(!ShouldShowFreeCamHudOverlay(true, true, true, true));
}

void TestClothWriteCoordinatorPausedSyncAndSkip() {
  ClothWriteCoordinator coord;
  ClothSlotSnapshot snap{};
  snap.multi_cloth = 0x10245750u;
  snap.model_object = 0x830B5350u;
  snap.cloth_count = 6;
  snap.do_reset = 0u;
  snap.do_step = 0u;
  snap.do_write_vb = 1u;
  snap.input_hash = 0x1122334455667788ull;

  // Unpaused frame: defer to normal worker queue and keep cache invalidated.
  snap.parity = 0u;
  CHECK(coord.PlanPausedSlot(4u, false, snap) == PausedClothWriteAction::kDeferToGame);

  // Paused frame 1 (parity 1): must write synchronously in deterministic order.
  snap.parity = 1u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kWriteSyncNow);

  // Paused frame 2 (parity 0): second double buffer must also sync once deterministically.
  snap.parity = 0u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kWriteSyncNow);

  // Paused frames 3..N (alternating parity 1, 0, 1, 0): both double buffers are clean -> skip!
  for (int f = 0; f < 10; ++f) {
    snap.parity = static_cast<uint8_t>((f + 1) & 1);
    CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kSkipClean);
  }

  // If frozen inputs change (e.g. bonePalette/fighterMatrix/grid changed), both parities re-sync.
  snap.input_hash = 0x99AABBCCDDEEFF00ull;
  snap.parity = 1u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kWriteSyncNow);
  snap.parity = 0u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kWriteSyncNow);
  snap.parity = 1u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kSkipClean);

  // Step +1 frame (paused=false, do_step=1): invalidates paused cache so re-pausing re-syncs both parities.
  snap.do_step = 1u;
  snap.parity = 0u;
  CHECK(coord.PlanPausedSlot(4u, false, snap) == PausedClothWriteAction::kDeferToGame);

  snap.do_step = 0u;
  snap.parity = 1u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kWriteSyncNow);
  snap.parity = 0u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kWriteSyncNow);
  snap.parity = 1u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kSkipClean);

  // Reset request while paused must defer and invalidate cache.
  snap.do_reset = 1u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kDeferToGame);
  snap.do_reset = 0u;
  CHECK(coord.PlanPausedSlot(4u, true, snap) == PausedClothWriteAction::kWriteSyncNow);

  // Out-of-range slot, null multi_cloth, or no write requested defers safely.
  CHECK(coord.PlanPausedSlot(kClothSlotCount, true, snap) == PausedClothWriteAction::kDeferToGame);
  ClothSlotSnapshot no_write = snap;
  no_write.do_write_vb = 0u;
  CHECK(coord.PlanPausedSlot(4u, true, no_write) == PausedClothWriteAction::kDeferToGame);
  ClothSlotSnapshot no_mc = snap;
  no_mc.multi_cloth = 0u;
  CHECK(coord.PlanPausedSlot(4u, true, no_mc) == PausedClothWriteAction::kDeferToGame);
}

void TestClothWriteCoordinatorLiveMultiSheetOrdering() {
  ClothWriteCoordinator coord;

  // Slot 0: 1-sheet body skirt (not deferred).
  // Slot 4: 6-sheet Ayane head hair (deferred so overlapping sheets 0&1 and 4&5 never race).
  // Slot 5: 4-sheet Helena head hair (deferred independently).
  QueuedClothJobRef jobs[11]{};
  jobs[0] = {0x10000000u, 0x830B5340u, 0, true, true};
  for (int i = 0; i < 6; ++i) {
    jobs[1 + i] = {0x20000000u + uint32_t(i) * 0x1000u, 0x830B5350u, 4, true, true};
  }
  for (int i = 0; i < 4; ++i) {
    jobs[7 + i] = {0x30000000u + uint32_t(i) * 0x1000u, 0x830B5354u, 5, true, true};
  }

  const uint32_t mask = coord.BeginLiveFrame(jobs, 11u);
  CHECK((mask & (1u << 0)) == 0u);  // single-sheet slot 0 left alone
  CHECK((mask & (1u << 4)) != 0u);  // multi-sheet slot 4 deferred
  CHECK((mask & (1u << 5)) != 0u);  // multi-sheet slot 5 deferred

  // Unknown or non-deferred cloth pointer never triggers a deferred write.
  CHECK(coord.OnWorkerClothStepped(0x10000000u) == -1);
  CHECK(coord.OnWorkerClothStepped(0xDEADBEEFu) == -1);

  // Workers complete slot 4 and slot 5 in scrambled out-of-order sequence:
  // only the FINAL completion for each slot returns that slot index.
  CHECK(coord.OnWorkerClothStepped(0x20001000u) == -1);  // slot 4 (1/6)
  CHECK(coord.OnWorkerClothStepped(0x30002000u) == -1);  // slot 5 (1/4)
  CHECK(coord.OnWorkerClothStepped(0x20005000u) == -1);  // slot 4 (2/6)
  CHECK(coord.OnWorkerClothStepped(0x20000000u) == -1);  // slot 4 (3/6)
  CHECK(coord.OnWorkerClothStepped(0x30000000u) == -1);  // slot 5 (2/4)
  CHECK(coord.OnWorkerClothStepped(0x20003000u) == -1);  // slot 4 (4/6)
  CHECK(coord.OnWorkerClothStepped(0x30003000u) == -1);  // slot 5 (3/4)
  CHECK(coord.OnWorkerClothStepped(0x20004000u) == -1);  // slot 4 (5/6)
  CHECK(coord.OnWorkerClothStepped(0x30001000u) == 5);   // slot 5 (4/4 -> triggers sync write!)
  CHECK(coord.OnWorkerClothStepped(0x20002000u) == 4);   // slot 4 (6/6 -> triggers sync write!)

  // Extra calls after completion do not double-trigger.
  CHECK(coord.OnWorkerClothStepped(0x20002000u) == -1);
  CHECK(coord.OnWorkerClothStepped(0x30001000u) == -1);

  // Queue-cap truncation: only 3 of a slot's sheets fit in queue -> triggers on 3rd completion.
  QueuedClothJobRef trunc[3]{
      {0x40000000u, 0x830B5350u, 4, true, true},
      {0x40001000u, 0x830B5350u, 4, true, true},
      {0x40002000u, 0x830B5350u, 4, true, true},
  };
  CHECK(coord.BeginLiveFrame(trunc, 3u) == (1u << 4));
  CHECK(coord.OnWorkerClothStepped(0x40002000u) == -1);
  CHECK(coord.OnWorkerClothStepped(0x40000000u) == -1);
  CHECK(coord.OnWorkerClothStepped(0x40001000u) == 4);

  // Reset clears paused cache and deferred tracking cleanly.
  coord.Reset();
  CHECK(coord.OnWorkerClothStepped(0x40001000u) == -1);
}

}  // namespace

int main() {
  TestSceneEligibility();
  TestEnterLivePauseAndSingleFrameStep();
  TestSpeedTiersAndDoubleStep();
  TestRoundResetReassertsSlowMo();
  TestSceneExitAndOnlineForceRestore();
  TestMenuSuspendPreservesShotAndDisableRestores();
  TestPausedStepAt2xDoesNotDoubleStep();
  TestPauseOnEnter();
  TestGuestOwnedPausePreserved();
  TestAudioPausedAndStepFrameActions();
  TestTransientFiberHold();
  TestStreamClockCompensator();
  TestSuppressPausedFxSpawn();
  TestPauseDefersSettleFrameWhenFighterMoved();
  TestPadToggleChordFilter();
  TestPinAndPlayStateTransitions();
  TestPinnedForcedClearAndDiscontinuity();
  TestPadExitReleaseGuard();
  TestNativeKoSlowMoPreservedOnPinAndExit();
  TestFreeCamHoldSyncFastHotkeyPin();
  TestOnlineSpectatorEligibilityAndLockout();
  TestOnlineSpectatorTimeControlsBlockedAndPin();
  TestChatAndMenuSuspendIndependent();
  TestShouldHideGameHudNowRespectsPauseMenu();
  TestOnlineLeaderQueryAndHudOverlayGuards();
  TestClothWriteCoordinatorPausedSyncAndSkip();
  TestClothWriteCoordinatorLiveMultiSheetOrdering();
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
