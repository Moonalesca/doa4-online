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
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
