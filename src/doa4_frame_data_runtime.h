// Thread-safe runtime bridge between DOA4's 60 Hz sim-frame tap (sub_824F4878)
// and the local-only ImGui Frame Data HUD overlay (doa4_frame_data_overlay).

#pragma once

#include <cstdint>

#include "doa4_frame_data.h"

namespace doa4::frame_data::runtime {

// Updates the active display mode (kOff disables the sim tap and clears cached state).
void SetMode(DisplayMode mode);
DisplayMode GetMode();

// Enables/disables local-only 3D character frame advantage tint (blue = actionable/plus, red = recovering/minus).
void SetTintEnabled(bool enabled);
bool GetTintEnabled();

// Resets tracker state and published snapshot (e.g. on shutdown or mode off).
void Reset();

// Called read-only on the guest main thread at the end of sub_824F4878 (60 Hz sim tick).
void OnSimFrame(uint8_t* base);

// Called on the guest render pass (sub_82354160) to substitute a local-only tinted light pool slot
// on pass 1 (main color pass) for fighter 0/1 without touching gameplay or netplay-hashed memory.
uint32_t TintLightSlot(uint8_t* base, uint32_t fighter_index, uint32_t pass_id,
                       uint32_t orig_light_slot);

// Called on the UI thread by FrameDataOverlayDialog::OnDraw.
HudSnapshot ReadSnapshot();

}  // namespace doa4::frame_data::runtime
