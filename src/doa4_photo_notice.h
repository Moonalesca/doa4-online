// A small "Photo saved" notice in the corner for a few seconds. The app
// creates it when a photo result arrives and destroys it (through `close`)
// once it has been shown long enough; while any ImGui dialog exists the
// presenter paints from the UI thread, so it exists only while shown.

#pragma once

#include <chrono>
#include <functional>
#include <string>

#include "doa4_sdk.h"

namespace doa4 {

class PhotoNotice : public doa4::ui::ImGuiDialog {
 public:
  static constexpr std::chrono::milliseconds kShowFor{2000};

  // `close` is called once, from OnDraw or CheckExpiry, when the notice has been shown for
  // kShowFor; it must destroy the notice later (not from inside OnDraw).
  PhotoNotice(rex::ui::IUISystem* ui, std::string text, bool error,
              std::function<void()> close);

  // Display-only toast: repainted by guest frames rather than re-presenting at UI tick rate (~225 Hz).
  bool NeedsContinuousPaint() const override { return false; }

  // Called from UiTick so the toast still dismisses on time even when no guest frame arrives.
  void CheckExpiry();

 protected:
  void OnDraw(ImGuiIO& io) override;

 private:
  std::string text_;
  bool error_;
  std::function<void()> close_;
  std::chrono::steady_clock::time_point shown_;
  bool closing_ = false;
};

}  // namespace doa4
