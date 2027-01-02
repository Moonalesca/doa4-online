// Internal runtime bridge between freecam's sub_8231A4D8 hook and Stage Select lower-tier preview camera.
#pragma once

#include <cstdint>

namespace doa4::stage_tiers::hooks {

void ApplyStageSelectPreviewCamera(uint8_t* base, uint32_t view_ptr);
void ClearStageSelectPreviewCamera();

}  // namespace doa4::stage_tiers::hooks
