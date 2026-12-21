// Thread-safe runtime bridge between DOA4's 60 Hz sim-frame tap (sub_824F4878)
// and the local-only ImGui Frame Data HUD overlay (doa4_frame_data_overlay).

#pragma once

#include <cstdint>

#include "doa4_frame_data.h"

namespace doa4::frame_data::runtime {

// Updates the active display mode (kOff disables the sim tap and clears cached state).
void SetMode(DisplayMode mode);
DisplayMode GetMode();

// Resets tracker state and published snapshot (e.g. on shutdown or mode off).
void Reset();

// Called read-only on the guest main thread at the end of sub_824F4878 (60 Hz sim tick).
void OnSimFrame(uint8_t* base);

// Called on the UI thread by FrameDataOverlayDialog::OnDraw.
HudSnapshot ReadSnapshot();

}  // namespace doa4::frame_data::runtime
