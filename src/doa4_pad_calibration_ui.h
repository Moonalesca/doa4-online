// Pure C++ state machine for the 2-step Full Stick Calibration wizard in Esc -> Controls.
// No SDK or ImGui dependencies so it can be host-tested standalone (tests/host/pad_calibration_ui_host_test.cpp).
#pragma once

#include <cstdint>
#include <string>

namespace doa4::pad_cal_ui {

inline constexpr int16_t kMaxCenterOffset = 16384;
inline constexpr int32_t kMinSweepSpan = 8192;
inline constexpr uint16_t kButtonA = 0x1000;
inline constexpr uint16_t kButtonB = 0x2000;

enum class Step : uint8_t {
  kIdle,
  kHoldCenter,
  kSweepRim,
};

struct RawSample {
  uint16_t buttons = 0;
  int16_t lx = 0;
  int16_t ly = 0;
  int16_t rx = 0;
  int16_t ry = 0;
};

struct StickSweep {
  int16_t center_x = 0;
  int16_t center_y = 0;
  int16_t min_x = 0;
  int16_t max_x = 0;
  int16_t min_y = 0;
  int16_t max_y = 0;
  bool left_ok = false;
  bool right_ok = false;
  bool up_ok = false;
  bool down_ok = false;

  constexpr bool Ready() const { return left_ok && right_ok && up_ok && down_ok; }
};

struct Result {
  bool finished = false;
  bool cancelled = false;
  std::string error;
  StickSweep left{};
  StickSweep right{};
};

class Wizard {
 public:
  void Start(uint16_t initial_buttons);
  void Cancel();

  bool Active() const { return step_ != Step::kIdle; }
  Step CurrentStep() const { return step_; }
  const std::string& Warning() const { return warning_; }
  const StickSweep& Left() const { return left_; }
  const StickSweep& Right() const { return right_; }

  // Advances the current step (Next on Step 1, Save on Step 2).
  Result Advance(const RawSample& sample);

  // Called once per frame while Active(): tracks rim bounds on Step 2, cancels on disconnect,
  // and handles fresh gamepad A (Advance) and B (Cancel) press edges.
  Result Poll(const RawSample& sample, bool connected);

 private:
  static bool CenterValid(int16_t x, int16_t y);
  static void ObserveStick(StickSweep& s, int16_t x, int16_t y);

  Step step_ = Step::kIdle;
  uint16_t held_buttons_ = 0;
  uint16_t prev_buttons_ = 0;
  std::string warning_;
  StickSweep left_{};
  StickSweep right_{};
};

}  // namespace doa4::pad_cal_ui
