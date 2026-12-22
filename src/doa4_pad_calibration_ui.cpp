#include "doa4_pad_calibration_ui.h"

#include <algorithm>
#include <cstdlib>

namespace doa4::pad_cal_ui {

bool Wizard::CenterValid(int16_t x, int16_t y) {
  return std::abs(static_cast<int32_t>(x)) <= kMaxCenterOffset &&
         std::abs(static_cast<int32_t>(y)) <= kMaxCenterOffset;
}

void Wizard::ObserveStick(StickSweep& s, int16_t x, int16_t y) {
  s.min_x = std::min(s.min_x, x);
  s.max_x = std::max(s.max_x, x);
  s.min_y = std::min(s.min_y, y);
  s.max_y = std::max(s.max_y, y);
  s.left_ok = (static_cast<int32_t>(s.center_x) - static_cast<int32_t>(s.min_x)) >= kMinSweepSpan;
  s.right_ok = (static_cast<int32_t>(s.max_x) - static_cast<int32_t>(s.center_x)) >= kMinSweepSpan;
  s.down_ok = (static_cast<int32_t>(s.center_y) - static_cast<int32_t>(s.min_y)) >= kMinSweepSpan;
  s.up_ok = (static_cast<int32_t>(s.max_y) - static_cast<int32_t>(s.center_y)) >= kMinSweepSpan;
}

void Wizard::Start(uint16_t initial_buttons) {
  step_ = Step::kHoldCenter;
  held_buttons_ = initial_buttons;
  prev_buttons_ = initial_buttons;
  warning_.clear();
  left_ = {};
  right_ = {};
}

void Wizard::Cancel() {
  step_ = Step::kIdle;
  held_buttons_ = 0;
  prev_buttons_ = 0;
  warning_.clear();
  left_ = {};
  right_ = {};
}

Result Wizard::Advance(const RawSample& sample) {
  Result out{};
  if (step_ == Step::kHoldCenter) {
    if (!CenterValid(sample.lx, sample.ly) || !CenterValid(sample.rx, sample.ry)) {
      warning_ = "Release both sticks to neutral before continuing.";
      out.error = warning_;
      return out;
    }
    warning_.clear();
    left_ = StickSweep{sample.lx, sample.ly, sample.lx, sample.lx, sample.ly, sample.ly};
    right_ = StickSweep{sample.rx, sample.ry, sample.rx, sample.rx, sample.ry, sample.ry};
    step_ = Step::kSweepRim;
    return out;
  }
  if (step_ == Step::kSweepRim) {
    ObserveStick(left_, sample.lx, sample.ly);
    ObserveStick(right_, sample.rx, sample.ry);
    out.finished = true;
    out.left = left_;
    out.right = right_;
    Cancel();
    return out;
  }
  return out;
}

Result Wizard::Poll(const RawSample& sample, bool connected) {
  Result out{};
  if (step_ == Step::kIdle) {
    return out;
  }
  if (!connected) {
    Cancel();
    out.cancelled = true;
    return out;
  }

  if (step_ == Step::kSweepRim) {
    ObserveStick(left_, sample.lx, sample.ly);
    ObserveStick(right_, sample.rx, sample.ry);
  }

  // Mask any button that was already held when the wizard started until it is released.
  held_buttons_ &= sample.buttons;
  const uint16_t unmasked = static_cast<uint16_t>(sample.buttons & ~held_buttons_);
  const uint16_t fresh = static_cast<uint16_t>(unmasked & ~prev_buttons_);
  prev_buttons_ = sample.buttons;

  if (fresh & kButtonB) {
    Cancel();
    out.cancelled = true;
    return out;
  }
  if (fresh & kButtonA) {
    return Advance(sample);
  }
  return out;
}

}  // namespace doa4::pad_cal_ui
